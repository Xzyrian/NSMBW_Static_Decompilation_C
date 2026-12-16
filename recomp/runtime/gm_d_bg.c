/* gm_d_bg.c - dBg_c, the background manager (scroll limits, loop / auto scroll, dBgParameter_c,
 * water and wave levels, the coin bitfield, the zoom) and dBg_ctr_c, the background collision
 * objects (NSMBW-Decomp's d_bg.hpp, d_bg_ctr.hpp, d_bg_parameter.hpp), with the tileset loaders
 * after them: E2 0x800768D0-0x80084000, the game's own code (track B, gm.h, docs/DECOMP.md;
 * STOCK.md stage 6; HANDOFF_dol-bg.md). The functions that were in gm_bg_scroll.c (170) and the
 * ones that were recompiled only (43) moved here; the tile lookups in the range (getPointerToTile
 * and its helpers) stay in gm_bg.c.
 *
 * The extents, by use (the symbol map names few of the functions): 0x800768D0-0x80077060 small
 * helpers the actors call (the collision list Physics::globalListHead, a random pick); dBg_c
 * 0x80077060 (its constructor: dBase_c's, then its arrays) - 0x8007E170 (41 of them take dBg_c as
 * this and reach its fields past 0x89000: the scroll, zoom and auto-scroll state NSMBW-Decomp's
 * header places from 0x8FE70 on); the BG actor manager (dBgActorManager, BgActorDefs)
 * 0x8007E180-0x8007EC20, its static init 0x8007EC20 and the destructors that registers
 * 0x8007F6E0-0x8007F780; dBg_ctr_c (the symbols' Physics) 0x8007F7A0-0x80080900 (0xE4 bytes; the
 * collision list after its methods); dBgParameter_c::getLoopScrollDispPosX 0x80082240; the tileset
 * and BG data loaders (BGDatClass, GetTilesetName, OriginalTilesetLoadingThing) 0x80080D00-0x80084000.
 *
 * Names: the symbol map's (config/symbols.txt), NSMBW-Decomp's where its headers have them; the
 * rest are by address, with what they call and use ("not read further" lists a function's calls
 * and the globals it reads, not a reading of every branch). Field offsets the headers do not name
 * stay numbers.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */

/* the objects' sizes and what RT_GM_VERIFY compares of them */
#define DBG_VERIFY_LOW   0x1000      /* dBg_c: its first fields (the tile / actor tables) */
#define DBG_VERIFY_LO    0x89000     /* dBg_c: the fields its methods reach past 0x90000 - 0x7000 .. */
#define DBG_VERIFY_LEN   0x7B00      /* .. to 0x90B00 */
#define DBG_CTR_SIZE     0xE4        /* sizeof(dBg_ctr_c) (NSMBW-Decomp's d_bg_ctr.hpp) */
#define DBGP_SIZE        0x84        /* dBgParameter_c: its fields to mScrollDirY (d_bg_parameter.hpp) */

/* ---- addresses (config/symbols.txt names; the rest by use) */
#define BGACTORDEFS                  0x80429DDCu /* BgActorDefs */
#define BGDATCLASS                   0x80429DF0u /* BGDatClass */
#define DAPYDEMOMNG_C_MSPINSTANCE    0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAPYMNG_C_MCTRLPLRNO         0x80429CA4u /* daPyMng_c::mCtrlPlrNo */
#define DAUDIO_G_PSNDOBJMAP          0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGACTORMANAGER              0x80429DD8u /* dBgActorManager */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P                 0x80429DD0u /* dBg_c::m_bg_p */
#define DCD_C_M_INSTANCE             0x80429E98u /* dCd_c::m_instance */
#define DINFO_C_MGAMEFLAG            0x80429F80u /* dInfo_c::mGameFlag */
#define DINFO_C_M_INSTANCE           0x80429F7Cu /* dInfo_c::m_instance */
#define DQUAKE_C_M_INSTANCE          0x8042A008u /* dQuake_c::m_instance */
#define DSCSTAGE_C_MCDARCNAME        0x80373D7Cu /* dScStage_c::mCdArcName */
#define DSCSTAGE_C_M_EXEFRAME        0x8042A200u /* dScStage_c::m_exeFrame */
#define DSCSTAGE_C_M_INSTANCE        0x8042A1C8u /* dScStage_c::m_instance */
#define DSCSTAGE_C_M_LOOPTYPE        0x8042A208u /* dScStage_c::m_loopType */
#define DVDCLASS                     0x8042A038u /* DVDClass */
#define D_0                          0x8042BE98u /* 0 (double) */
#define D_1                          0x8042BD60u /* 1 (double) */
#define D_1100                       0x8042BDB8u /* 1100 (double) */
#define D_2280                       0x8042BDC0u /* 2280 (double) */
#define D_2700                       0x8042BDC8u /* 2700 (double) */
#define D_3820                       0x8042BDD0u /* 3820 (double) */
#define D_4300                       0x8042BDD8u /* 4300 (double) */
#define D_512                        0x8042BEE8u /* 512 (double) */
#define D_5420                       0x8042BDE0u /* 5420 (double) */
#define D_5900                       0x8042BDE8u /* 5900 (double) */
#define D_675                        0x8042BDB0u /* 675 (double) */
#define D_802EF658                   0x802EF658u /* (rodata, by use) */
#define D_802EF658_30                0x802EF688u /* D_802EF658 + 0x30 */
#define D_802EF658_58                0x802EF6B0u /* D_802EF658 + 0x58 */
#define D_802EF6D0                   0x802EF6D0u /* (rodata, by use) */
#define D_802EF6D0_10                0x802EF6E0u /* D_802EF6D0 + 0x10 */
#define D_802EF6D0_14                0x802EF6E4u /* D_802EF6D0 + 0x14 */
#define D_802EF6D0_18                0x802EF6E8u /* D_802EF6D0 + 0x18 */
#define D_802EF6D0_1C                0x802EF6ECu /* D_802EF6D0 + 0x1C */
#define D_802EF6D0_20                0x802EF6F0u /* D_802EF6D0 + 0x20 */
#define D_802EF6D0_24                0x802EF6F4u /* D_802EF6D0 + 0x24 */
#define D_802EF6D0_28                0x802EF6F8u /* D_802EF6D0 + 0x28 */
#define D_802EF6D0_4                 0x802EF6D4u /* D_802EF6D0 + 0x4 */
#define D_802EF6D0_8                 0x802EF6D8u /* D_802EF6D0 + 0x8 */
#define D_802EF6D0_C                 0x802EF6DCu /* D_802EF6D0 + 0xC */
#define D_802EF700                   0x802EF700u /* (rodata, by use) */
#define D_802EF700_10                0x802EF710u /* D_802EF700 + 0x10 */
#define D_802EF700_14                0x802EF714u /* D_802EF700 + 0x14 */
#define D_802EF700_18                0x802EF718u /* D_802EF700 + 0x18 */
#define D_802EF700_1C                0x802EF71Cu /* D_802EF700 + 0x1C */
#define D_802EF700_4                 0x802EF704u /* D_802EF700 + 0x4 */
#define D_802EF700_8                 0x802EF708u /* D_802EF700 + 0x8 */
#define D_802EF700_C                 0x802EF70Cu /* D_802EF700 + 0xC */
#define D_802EF720                   0x802EF720u /* (rodata, by use) */
#define D_802EF720_10                0x802EF730u /* D_802EF720 + 0x10 */
#define D_802EF720_14                0x802EF734u /* D_802EF720 + 0x14 */
#define D_802EF720_18                0x802EF738u /* D_802EF720 + 0x18 */
#define D_802EF720_1C                0x802EF73Cu /* D_802EF720 + 0x1C */
#define D_802EF720_20                0x802EF740u /* D_802EF720 + 0x20 */
#define D_802EF720_24                0x802EF744u /* D_802EF720 + 0x24 */
#define D_802EF720_28                0x802EF748u /* D_802EF720 + 0x28 */
#define D_802EF720_4                 0x802EF724u /* D_802EF720 + 0x4 */
#define D_802EF720_8                 0x802EF728u /* D_802EF720 + 0x8 */
#define D_802EF720_C                 0x802EF72Cu /* D_802EF720 + 0xC */
#define D_802EF750                   0x802EF750u /* (rodata, by use) */
#define D_802EF750_10                0x802EF760u /* D_802EF750 + 0x10 */
#define D_802EF750_14                0x802EF764u /* D_802EF750 + 0x14 */
#define D_802EF750_18                0x802EF768u /* D_802EF750 + 0x18 */
#define D_802EF750_1C                0x802EF76Cu /* D_802EF750 + 0x1C */
#define D_802EF750_4                 0x802EF754u /* D_802EF750 + 0x4 */
#define D_802EF750_8                 0x802EF758u /* D_802EF750 + 0x8 */
#define D_802EF750_C                 0x802EF75Cu /* D_802EF750 + 0xC */
#define D_802EF770                   0x802EF770u /* (rodata, by use) */
#define D_802EF770_10                0x802EF780u /* D_802EF770 + 0x10 */
#define D_802EF770_14                0x802EF784u /* D_802EF770 + 0x14 */
#define D_802EF770_18                0x802EF788u /* D_802EF770 + 0x18 */
#define D_802EF770_1C                0x802EF78Cu /* D_802EF770 + 0x1C */
#define D_802EF770_20                0x802EF790u /* D_802EF770 + 0x20 */
#define D_802EF770_24                0x802EF794u /* D_802EF770 + 0x24 */
#define D_802EF770_28                0x802EF798u /* D_802EF770 + 0x28 */
#define D_802EF770_4                 0x802EF774u /* D_802EF770 + 0x4 */
#define D_802EF770_8                 0x802EF778u /* D_802EF770 + 0x8 */
#define D_802EF770_C                 0x802EF77Cu /* D_802EF770 + 0xC */
#define D_802EF7A0                   0x802EF7A0u /* (rodata, by use) */
#define D_802EF7A0_10                0x802EF7B0u /* D_802EF7A0 + 0x10 */
#define D_802EF7A0_14                0x802EF7B4u /* D_802EF7A0 + 0x14 */
#define D_802EF7A0_18                0x802EF7B8u /* D_802EF7A0 + 0x18 */
#define D_802EF7A0_1C                0x802EF7BCu /* D_802EF7A0 + 0x1C */
#define D_802EF7A0_4                 0x802EF7A4u /* D_802EF7A0 + 0x4 */
#define D_802EF7A0_8                 0x802EF7A8u /* D_802EF7A0 + 0x8 */
#define D_802EF7A0_C                 0x802EF7ACu /* D_802EF7A0 + 0xC */
#define D_802EF7C0                   0x802EF7C0u /* (rodata, by use) */
#define D_802EF7C0_10                0x802EF7D0u /* D_802EF7C0 + 0x10 */
#define D_802EF7C0_14                0x802EF7D4u /* D_802EF7C0 + 0x14 */
#define D_802EF7C0_18                0x802EF7D8u /* D_802EF7C0 + 0x18 */
#define D_802EF7C0_1C                0x802EF7DCu /* D_802EF7C0 + 0x1C */
#define D_802EF7C0_20                0x802EF7E0u /* D_802EF7C0 + 0x20 */
#define D_802EF7C0_24                0x802EF7E4u /* D_802EF7C0 + 0x24 */
#define D_802EF7C0_28                0x802EF7E8u /* D_802EF7C0 + 0x28 */
#define D_802EF7C0_4                 0x802EF7C4u /* D_802EF7C0 + 0x4 */
#define D_802EF7C0_8                 0x802EF7C8u /* D_802EF7C0 + 0x8 */
#define D_802EF7C0_C                 0x802EF7CCu /* D_802EF7C0 + 0xC */
#define D_802EF7F0                   0x802EF7F0u /* (rodata, by use) */
#define D_802EF7F0_10                0x802EF800u /* D_802EF7F0 + 0x10 */
#define D_802EF7F0_14                0x802EF804u /* D_802EF7F0 + 0x14 */
#define D_802EF7F0_18                0x802EF808u /* D_802EF7F0 + 0x18 */
#define D_802EF7F0_1C                0x802EF80Cu /* D_802EF7F0 + 0x1C */
#define D_802EF7F0_4                 0x802EF7F4u /* D_802EF7F0 + 0x4 */
#define D_802EF7F0_8                 0x802EF7F8u /* D_802EF7F0 + 0x8 */
#define D_802EF7F0_C                 0x802EF7FCu /* D_802EF7F0 + 0xC */
#define D_802EF810                   0x802EF810u /* (rodata, by use) */
#define D_802EF810_10                0x802EF820u /* D_802EF810 + 0x10 */
#define D_802EF810_14                0x802EF824u /* D_802EF810 + 0x14 */
#define D_802EF810_18                0x802EF828u /* D_802EF810 + 0x18 */
#define D_802EF810_1C                0x802EF82Cu /* D_802EF810 + 0x1C */
#define D_802EF810_20                0x802EF830u /* D_802EF810 + 0x20 */
#define D_802EF810_24                0x802EF834u /* D_802EF810 + 0x24 */
#define D_802EF810_28                0x802EF838u /* D_802EF810 + 0x28 */
#define D_802EF810_4                 0x802EF814u /* D_802EF810 + 0x4 */
#define D_802EF810_8                 0x802EF818u /* D_802EF810 + 0x8 */
#define D_802EF810_C                 0x802EF81Cu /* D_802EF810 + 0xC */
#define D_802EF840                   0x802EF840u /* (rodata, by use) */
#define D_802EF840_10                0x802EF850u /* D_802EF840 + 0x10 */
#define D_802EF840_14                0x802EF854u /* D_802EF840 + 0x14 */
#define D_802EF840_18                0x802EF858u /* D_802EF840 + 0x18 */
#define D_802EF840_1C                0x802EF85Cu /* D_802EF840 + 0x1C */
#define D_802EF840_4                 0x802EF844u /* D_802EF840 + 0x4 */
#define D_802EF840_8                 0x802EF848u /* D_802EF840 + 0x8 */
#define D_802EF840_C                 0x802EF84Cu /* D_802EF840 + 0xC */
#define D_802EF860                   0x802EF860u /* (rodata, by use) */
#define D_802EF860_10                0x802EF870u /* D_802EF860 + 0x10 */
#define D_802EF860_14                0x802EF874u /* D_802EF860 + 0x14 */
#define D_802EF860_18                0x802EF878u /* D_802EF860 + 0x18 */
#define D_802EF860_1C                0x802EF87Cu /* D_802EF860 + 0x1C */
#define D_802EF860_20                0x802EF880u /* D_802EF860 + 0x20 */
#define D_802EF860_24                0x802EF884u /* D_802EF860 + 0x24 */
#define D_802EF860_28                0x802EF888u /* D_802EF860 + 0x28 */
#define D_802EF860_4                 0x802EF864u /* D_802EF860 + 0x4 */
#define D_802EF860_8                 0x802EF868u /* D_802EF860 + 0x8 */
#define D_802EF860_C                 0x802EF86Cu /* D_802EF860 + 0xC */
#define D_802EF890                   0x802EF890u /* (rodata, by use) */
#define D_802EF890_10                0x802EF8A0u /* D_802EF890 + 0x10 */
#define D_802EF890_14                0x802EF8A4u /* D_802EF890 + 0x14 */
#define D_802EF890_18                0x802EF8A8u /* D_802EF890 + 0x18 */
#define D_802EF890_1C                0x802EF8ACu /* D_802EF890 + 0x1C */
#define D_802EF890_4                 0x802EF894u /* D_802EF890 + 0x4 */
#define D_802EF890_8                 0x802EF898u /* D_802EF890 + 0x8 */
#define D_802EF890_C                 0x802EF89Cu /* D_802EF890 + 0xC */
#define D_802EF8B0                   0x802EF8B0u /* (rodata, by use) */
#define D_802EF8C0                   0x802EF8C0u /* (rodata, by use) */
#define D_802EF8D0                   0x802EF8D0u /* (rodata, by use) */
#define D_802EF8E0                   0x802EF8E0u /* (rodata, by use) */
#define D_802EF8F0                   0x802EF8F0u /* (rodata, by use) */
#define D_802EF900                   0x802EF900u /* (rodata, by use) */
#define D_802EF934                   0x802EF934u /* (rodata, by use) */
#define D_802EF968                   0x802EF968u /* (rodata, by use) */
#define D_802EF968_10                0x802EF978u /* D_802EF968 + 0x10 */
#define D_802EF968_14                0x802EF97Cu /* D_802EF968 + 0x14 */
#define D_802EF968_18                0x802EF980u /* D_802EF968 + 0x18 */
#define D_802EF968_1C                0x802EF984u /* D_802EF968 + 0x1C */
#define D_802EF968_20                0x802EF988u /* D_802EF968 + 0x20 */
#define D_802EF968_24                0x802EF98Cu /* D_802EF968 + 0x24 */
#define D_802EF968_28                0x802EF990u /* D_802EF968 + 0x28 */
#define D_802EF968_2C                0x802EF994u /* D_802EF968 + 0x2C */
#define D_802EF968_4                 0x802EF96Cu /* D_802EF968 + 0x4 */
#define D_802EF968_8                 0x802EF970u /* D_802EF968 + 0x8 */
#define D_802EF968_C                 0x802EF974u /* D_802EF968 + 0xC */
#define D_802EF998                   0x802EF998u /* (rodata, by use) */
#define D_802FE488                   0x802FE488u /* (data, by use) */
#define D_8030F3E0                   0x8030F3E0u /* (data, by use) */
#define D_8030F3E0_4                 0x8030F3E4u /* D_8030F3E0 + 0x4 */
#define D_8030F3E0_8                 0x8030F3E8u /* D_8030F3E0 + 0x8 */
#define D_8030F3EC                   0x8030F3ECu /* (data, by use) */
#define D_8030F3EC_18                0x8030F404u /* D_8030F3EC + 0x18 */
#define D_8030F3EC_24                0x8030F410u /* D_8030F3EC + 0x24 */
#define D_8030F3EC_30                0x8030F41Cu /* D_8030F3EC + 0x30 */
#define D_8030F490                   0x8030F490u /* (data, by use) */
#define D_8030F520                   0x8030F520u /* (data, by use) */
#define D_8030F560                   0x8030F560u /* (data, by use) */
#define D_8030F8E0                   0x8030F8E0u /* (data, by use) */
#define D_8030FB40                   0x8030FB40u /* (data, by use) */
#define D_8030FB40_1A0               0x8030FCE0u /* D_8030FB40 + 0x1A0 */
#define D_8030FB40_1B4               0x8030FCF4u /* D_8030FB40 + 0x1B4 */
#define D_8030FB40_1C0               0x8030FD00u /* D_8030FB40 + 0x1C0 */
#define D_8030FB40_1D0               0x8030FD10u /* D_8030FB40 + 0x1D0 */
#define D_8030FB40_1E0               0x8030FD20u /* D_8030FB40 + 0x1E0 */
#define D_8030FD38                   0x8030FD38u /* (data, by use) */
#define D_8030FD58                   0x8030FD58u /* (data, by use) */
#define D_8030FD68                   0x8030FD68u /* (data, by use) */
#define D_8030FD68_1C                0x8030FD84u /* D_8030FD68 + 0x1C */
#define D_8030FD68_38                0x8030FDA0u /* D_8030FD68 + 0x38 */
#define D_8030FD68_54                0x8030FDBCu /* D_8030FD68 + 0x54 */
#define D_8030FD68_68                0x8030FDD0u /* D_8030FD68 + 0x68 */
#define D_8030FDE0                   0x8030FDE0u /* (data, by use) */
#define D_8030FDFC                   0x8030FDFCu /* (data, by use) */
#define D_8030FE08                   0x8030FE08u /* (data, by use) */
#define D_8030FE14                   0x8030FE14u /* (data, by use) */
#define D_8030FE20                   0x8030FE20u /* (data, by use) */
#define D_8030FE40                   0x8030FE40u /* (data, by use) */
#define D_8030FE40_10                0x8030FE50u /* D_8030FE40 + 0x10 */
#define D_8030FE60                   0x8030FE60u /* (data, by use) */
#define D_803100E8                   0x803100E8u /* (data, by use) */
#define D_803100E8_10                0x803100F8u /* D_803100E8 + 0x10 */
#define D_80310278                   0x80310278u /* (data, by use) */
#define D_80310278_10                0x80310288u /* D_80310278 + 0x10 */
#define D_80310320                   0x80310320u /* (data, by use) */
#define D_80310320_10                0x80310330u /* D_80310320 + 0x10 */
#define D_80310910                   0x80310910u /* (data, by use) */
#define D_80355F30                   0x80355F30u /* (bss, by use) */
#define D_80355F30_18                0x80355F48u /* D_80355F30 + 0x18 */
#define D_80355F30_24                0x80355F54u /* D_80355F30 + 0x24 */
#define D_80355F30_C                 0x80355F3Cu /* D_80355F30 + 0xC */
#define D_80427950                   0x80427950u /* (sdata, by use) */
#define D_80429DC8                   0x80429DC8u /* (sbss, by use) */
#define D_80429DCC                   0x80429DCCu /* (sbss, by use) */
#define D_80429DE4                   0x80429DE4u /* (sbss, by use) */
#define D_80429DE8                   0x80429DE8u /* (sbss, by use) */
#define D_80429DEC                   0x80429DECu /* (sbss, by use) */
#define D_80429DF4                   0x80429DF4u /* (sbss, by use) */
#define D_80429DF8                   0x80429DF8u /* (sbss, by use) */
#define D_80429E04                   0x80429E04u /* (sbss, by use) */
#define D_80429E08                   0x80429E08u /* (sbss, by use) */
#define D_80429E10                   0x80429E10u /* (sbss, by use) */
#define D_8042A000                   0x8042A000u /* (sbss, by use) */
#define D_I2F                        0x8042BD30u /* the int-to-float magic (double 0x4330000080000000) */
#define D_I2F_BE60                   0x8042BE60u /* the int-to-float magic (double 0x4330000080000000) */
#define D_I2F_BED8                   0x8042BED8u /* the int-to-float magic (double 0x4330000080000000) */
#define D_I2F_BF00                   0x8042BF00u /* the int-to-float magic (double 0x4330000080000000) */
#define D_U2F                        0x8042BD20u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define EGG_HEAP_SCURRENTHEAP        0x8042AE10u /* EGG::Heap::sCurrentHeap */
#define FN_80006DF0                  0x80006DF0u /* fn_80006DF0 (a function pointer) */
#define FN_80077390                  0x80077390u /* fn_80077390 (a function pointer) */
#define FN_800773A0                  0x800773A0u /* fn_800773A0 (a function pointer) */
#define FN_8007F6E0                  0x8007F6E0u /* fn_8007F6E0 (a function pointer) */
#define FN_8007F700                  0x8007F700u /* fn_8007F700 (a function pointer) */
#define FN_8007F740                  0x8007F740u /* fn_8007F740 (a function pointer) */
#define FN_8007F760                  0x8007F760u /* fn_8007F760 (a function pointer) */
#define FN_8007F780                  0x8007F780u /* fn_8007F780 (a function pointer) */
#define FN_8007F800                  0x8007F800u /* fn_8007F800 (a function pointer) */
#define FN_80080DC0                  0x80080DC0u /* fn_80080DC0 (a function pointer) */
#define FN_80080DE0                  0x80080DE0u /* fn_80080DE0 (a function pointer) */
#define FN_80080E00                  0x80080E00u /* fn_80080E00 (a function pointer) */
#define F_0                          0x8042BC40u /* 0f */
#define F_0_0001                     0x8042BE00u /* 9.99999975e-05f */
#define F_0_001                      0x8042BD80u /* 0.00100000005f */
#define F_0_0015                     0x8042BE1Cu /* 0.00150000001f */
#define F_0_001_BEAC                 0x8042BEACu /* 0.00100000005f */
#define F_0_003                      0x8042BE18u /* 0.00300000003f */
#define F_0_00390625                 0x8042BE04u /* 0.00390625f */
#define F_0_00390625_BE90            0x8042BE90u /* 0.00390625f */
#define F_0_005                      0x8042BE4Cu /* 0.00499999989f */
#define F_0_01                       0x8042BDFCu /* 0.00999999978f */
#define F_0_02                       0x8042BDF4u /* 0.0199999996f */
#define F_0_03                       0x8042BDF8u /* 0.0299999993f */
#define F_0_04                       0x8042BD88u /* 0.0399999991f */
#define F_0_0625                     0x8042BD28u /* 0.0625f */
#define F_0_0625_BE54                0x8042BE54u /* 0.0625f */
#define F_0_0625_BEC8                0x8042BEC8u /* 0.0625f */
#define F_0_1                        0x8042BD78u /* 0.100000001f */
#define F_0_2                        0x8042BE48u /* 0.200000003f */
#define F_0_25                       0x8042BE14u /* 0.25f */
#define F_0_333                      0x8042BD84u /* 0.333000004f */
#define F_0_5                        0x8042BD5Cu /* 0.5f */
#define F_0_5_BE58                   0x8042BE58u /* 0.5f */
#define F_0_5_BE94                   0x8042BE94u /* 0.5f */
#define F_0_5_BEA4                   0x8042BEA4u /* 0.5f */
#define F_0_5_BEB8                   0x8042BEB8u /* 0.5f */
#define F_0_6                        0x8042BD98u /* 0.600000024f */
#define F_0_7                        0x8042BD3Cu /* 0.699999988f */
#define F_0_75                       0x8042BD58u /* 0.75f */
#define F_0_9                        0x8042BE10u /* 0.899999976f */
#define F_0_999                      0x8042BEC0u /* 0.999000013f */
#define F_0_BD10                     0x8042BD10u /* 0f */
#define F_0_BE50                     0x8042BE50u /* 0f */
#define F_0_BE88                     0x8042BE88u /* 0f */
#define F_0_BEA0                     0x8042BEA0u /* 0f */
#define F_0_BEB4                     0x8042BEB4u /* 0f */
#define F_0_BEF8                     0x8042BEF8u /* 0f */
#define F_1                          0x8042BD18u /* 1f */
#define F_10                         0x8042BD7Cu /* 10f */
#define F_1000000                    0x8042BE30u /* 1000000f */
#define F_112                        0x8042BE24u /* 112f */
#define F_12                         0x8042BE44u /* 12f */
#define F_16                         0x8042BE08u /* 16f */
#define F_160                        0x8042BD38u /* 160f */
#define F_16_BE80                    0x8042BE80u /* 16f */
#define F_16_BEB0                    0x8042BEB0u /* 16f */
#define F_16_BEF0                    0x8042BEF0u /* 16f */
#define F_1_2                        0x8042BE0Cu /* 1.20000005f */
#define F_1_21429                    0x8042BD54u /* 1.21428573f */
#define F_1_35714                    0x8042BD44u /* 1.35714281f */
#define F_1_42857                    0x8042BD48u /* 1.42857146f */
#define F_1_6                        0x8042BD90u /* 1.60000002f */
#define F_1_71429                    0x8042BD4Cu /* 1.71428573f */
#define F_1_BE8C                     0x8042BE8Cu /* 1f */
#define F_1_BEBC                     0x8042BEBCu /* 1f */
#define F_1_BEF4                     0x8042BEF4u /* 1f */
#define F_2                          0x8042BD50u /* 2f */
#define F_2290                       0x8042BDA0u /* 2290f */
#define F_24                         0x8042BE78u /* 24f */
#define F_28                         0x8042BEC4u /* 28f */
#define F_32                         0x8042BD68u /* 32f */
#define F_32_BE74                    0x8042BE74u /* 32f */
#define F_3790                       0x8042BDA4u /* 3790f */
#define F_4                          0x8042BE38u /* 4f */
#define F_400                        0x8042BEE0u /* 400f */
#define F_48                         0x8042BD40u /* 48f */
#define F_48_BE7C                    0x8042BE7Cu /* 48f */
#define F_4_8                        0x8042BDF0u /* 4.80000019f */
#define F_5420                       0x8042BDA8u /* 5420f */
#define F_6                          0x8042BE20u /* 6f */
#define F_6000                       0x8042BD9Cu /* 6000f */
#define F_64                         0x8042BE2Cu /* 64f */
#define F_65536                      0x8042BED0u /* 65536f */
#define F_72                         0x8042BD70u /* 72f */
#define F_8                          0x8042BE40u /* 8f */
#define F_80                         0x8042BD6Cu /* 80f */
#define F_88                         0x8042BD74u /* 88f */
#define F_8_BE6C                     0x8042BE6Cu /* 8f */
#define F_8_BEE4                     0x8042BEE4u /* 8f */
#define F_M0_04                      0x8042BD8Cu /* -0.0399999991f */
#define F_M1                         0x8042BE3Cu /* -1f */
#define F_M1000000                   0x8042BE34u /* -1000000f */
#define F_M16                        0x8042BE84u /* -16f */
#define F_M16_BECC                   0x8042BECCu /* -16f */
#define F_M1_6                       0x8042BD94u /* -1.60000002f */
#define F_M1e06                      0x8042BEA8u /* -999999.875f */
#define F_M3500                      0x8042BE68u /* -3500f */
#define F_M6                         0x8042BE28u /* -6f */
#define F_M8                         0x8042BE70u /* -8f */
#define F_M999999                    0x8042BD14u /* -999999f */
#define GLOBALSCREENHEIGHT           0x8042A0F0u /* GlobalScreenHeight */
#define GLOBALSCREENWIDTH            0x8042A0ECu /* GlobalScreenWidth */
#define JUMPTABLE_8030F42C           0x8030F42Cu /* a jump table */
#define MHEAP_GAMEHEAPS              0x80377C48u /* mHeap::gameHeaps */
#define MHEAP_GAMEHEAPS_8            0x80377C50u /* MHEAP_GAMEHEAPS + 0x8 */
#define PHYSICS_GLOBALLISTHEAD       0x80429DE0u /* Physics::globalListHead */
#define TILETABLE                    0x802EF9B8u /* TileTable */
#define TIMESTOPFLAG                 0x80429CFAu /* TimeStopFlag */

/* 0x800768D0: not read further: calls fn_8006D770, fn_8006D120, fn_80080900; uses
 * Physics::globalListHead; virtual calls */
static void bg_768d0(GM_CTX) {
    I2_FN(0x800768D0u);
    NV_R(30, R(3));
    NV_R(27, R(4));
    NV_R(26, R(5));
    for (;;) {
        LFS(0, R(27) + 0);
        STFS(R(1) + 8, 0);
        for (;;) {
            LFS(1, R(1) + 8);
            R(3) = 0x9000000u;
            LFS(2, R(27) + 4);
            R(4) = 2;
            R(5) = gm_u8(R(30) + 236);
            R(6) = 0 - 1;
            R(7) = 3;
            BL(0x80076918u, hle_fn_8006D770);
            LFS(1, R(26) + 0);
            R(3) = R(1) + 8;
            BL(0x80076924u, hle_fn_8006D120);
            if (CMPS(R(3), 0) != 0) break;
            GM_LOOP();
        }
        LFS(1, R(26) + 4);
        R(3) = R(27) + 4;
        BL(0x80076938u, hle_fn_8006D120);
        if (CMPS(R(3), 0) != 0) break;
        GM_LOOP();
    }
    LFS(1, R(27) + 0);
    NV_R(31, 1);
    LFS(0, R(26) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0);
    } else {
        LFS(1, R(27) + 4);
        LFS(0, R(26) + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) NV_R(31, 0);
    }
    if (CMPS(R(31), 1) != 0) {
        LFS(2, R(27) + 4);
        LFS(1, R(27) + 0);
        LFS(0, F_0);
        STFS(R(1) + 88, 1);
        STFS(R(1) + 92, 2);
        STFS(R(1) + 96, 0);
        LFS(4, R(26) + 4);
        LFS(3, R(26) + 0);
        STFS(R(1) + 24, 1);
        STFS(R(1) + 28, 2);
        STFS(R(1) + 32, 0);
        STFS(R(1) + 12, 3);
        STFS(R(1) + 16, 4);
        STFS(R(1) + 20, 0);
        STFS(R(1) + 100, 3);
        STFS(R(1) + 104, 4);
        STFS(R(1) + 108, 0);
    } else {
        LFS(0, F_0);
        R(0) = 2;
        LFS(2, R(27) + 4);
        R(4) = R(1) + 40;
        LFS(1, R(27) + 0);
        R(5) = R(1) + 88;
        LFS(3, R(26) + 4);
        R(7) = 0;
        LFS(4, R(26) + 0);
        STFS(R(1) + 40, 1);
        STFS(R(1) + 44, 2);
        STFS(R(1) + 48, 0);
        STFS(R(1) + 52, 1);
        STFS(R(1) + 56, 3);
        STFS(R(1) + 60, 0);
        STFS(R(1) + 64, 4);
        STFS(R(1) + 68, 3);
        STFS(R(1) + 72, 0);
        STFS(R(1) + 76, 4);
        STFS(R(1) + 80, 2);
        STFS(R(1) + 84, 0);
        ctx->ctr = R(0);
        for (;;) {
            R(3) = R(7) + 1;
            LFS(1, R(4) + 0);
            R(0) = R(3) & 0x3u;
            STFS(R(5) + 0, 1);
            LFS(0, R(4) + 4);
            R(0) = (int32_t)R(0) * 12;
            STFS(R(5) + 4, 0);
            R(6) = R(1) + 40;
            LFS(1, R(4) + 8);
            R(3) = R(7) + 2;
            R(6) = R(6) + R(0);
            STFS(R(5) + 8, 1);
            R(0) = R(3) & 0x3u;
            LFS(0, R(6) + 0);
            R(0) = (int32_t)R(0) * 12;
            STFS(R(5) + 12, 0);
            R(7) = R(7) + 2;
            LFS(1, R(6) + 4);
            STFS(R(5) + 16, 1);
            LFS(0, R(6) + 8);
            R(6) = R(1) + 40;
            STFS(R(5) + 20, 0);
            LFS(1, R(4) + 12);
            STFS(R(5) + 24, 1);
            LFS(0, R(4) + 16);
            STFS(R(5) + 28, 0);
            LFS(1, R(4) + 20);
            R(4) = R(4) + 24;
            STFS(R(5) + 32, 1);
            { uint32_t ea_ = R(6) + R(0); F(0) = ctx->ps1[0] = ldfs(base, ea_); R(6) = ea_; }
            STFS(R(5) + 36, 0);
            LFS(1, R(6) + 4);
            STFS(R(5) + 40, 1);
            LFS(0, R(6) + 8);
            STFS(R(5) + 44, 0);
            R(5) = R(5) + 48;
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    NV_R(27, gm_u32(PHYSICS_GLOBALLISTHEAD));
    for (;;) {
        if (CMPS(R(27), 0) == 0) {
            R(11) = R(1) + 208;
            return;
        }
        GM_LOOP();
        R(3) = gm_u8(R(30) + 229);
        R(0) = gm_u8(R(27) + 221);
        R(0) = R(3) &R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(30) + 236);
            R(0) = gm_u8(R(27) + 222);
            if (CMPU(R(3), R(0)) == 0) {
                R(0) = gm_u32(R(27) + 212);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u32(R(27) + 0);
                    if (CMPS(R(0), 0) != 0) {
                        cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
                        NV_R(28, 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(27);
                            R(4) = R(1) + 88;
                            R(5) = 0;
                            R(6) = 0;
                            BL(0x80076B44u, hle_fn_80080900);
                            if (CMPS(R(3), 0) != 0) NV_R(28, 1);
                        } else {
                            NV_R(29, R(1) + 88);
                            NV_R(26, 0);
                            for (;;) {
                                R(3) = R(27);
                                R(4) = R(29);
                                R(5) = 0;
                                R(6) = 0;
                                BL(0x80076B0Cu, hle_fn_80080900);
                                if (CMPS(R(3), 0) != 0) {
                                    NV_R(28, 1);
                                    break;
                                }
                                NV_R(26, R(26) + 1);
                                NV_R(29, R(29) + 24);
                                if (CMPS(R(26), 4) >= 0) break;
                                GM_LOOP();
                            }
                        }
                        if (CMPS(R(28), 0) != 0) {
                            R(0) = gm_u32(R(27) + 208);
                            R(0) = R(0) & 0x20u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(27) + 216);
                                R(0) = R(0) | 0x4u;
                                gm_set_u32(R(27) + 216, R(0));
                                R(12) = gm_u32(R(27) + 64);
                                if (CMPS(R(12), 0) != 0) {
                                    R(3) = gm_u32(R(27) + 0);
                                    R(4) = gm_u32(R(30) + 4);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80076B8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                }
                            }
                        }
                    }
                }
            }
        }
        NV_R(27, gm_u32(R(27) + 4));
    }
}

/* 0x80076BB0: not read further: a leaf */
static void bg_76bb0(GM_CTX) {

}

/* 0x80076BC0: not read further: a leaf (its arguments' fields only) */
static void bg_76bc0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 500, R(0));
    gm_set_u16(R(3) + 504, R(0));
    gm_set_u8(R(3) + 501, R(0));
    gm_set_u16(R(3) + 506, R(0));
    gm_set_u8(R(3) + 502, R(0));
    gm_set_u16(R(3) + 508, R(0));
    gm_set_u8(R(3) + 503, R(0));
    gm_set_u16(R(3) + 510, R(0));
}

/* 0x80076BF0: not read further: calls fn_80076BC0 */
static void bg_76bf0(GM_CTX) {
    R(0) = 4;
    R(10) = 0;
    R(5) = 0;
    R(4) = 0 - 1;
    ctx->ctr = R(0);
    for (;;) {
        R(7) = rotl32(R(10), 2) & 0x3FFFCu;
        R(0) = R(10) & 0xFFFFu;
        gm_set_u32(R(3) + R(7), R(5));
        R(9) = R(3) + R(0);
        R(10) = R(10) + 8;
        R(8) = R(3) + R(7);
        gm_set_u8(R(9) + 400, R(4));
        R(7) = rotl32(R(10), 2) & 0x3FFFCu;
        R(6) = R(10) & 0xFFFFu;
        R(10) = R(10) + 8;
        gm_set_u32(R(8) + 4, R(5));
        gm_set_u8(R(9) + 401, R(4));
        gm_set_u32(R(8) + 8, R(5));
        gm_set_u8(R(9) + 402, R(4));
        gm_set_u32(R(8) + 12, R(5));
        gm_set_u8(R(9) + 403, R(4));
        gm_set_u32(R(8) + 16, R(5));
        gm_set_u8(R(9) + 404, R(4));
        gm_set_u32(R(8) + 20, R(5));
        gm_set_u8(R(9) + 405, R(4));
        gm_set_u32(R(8) + 24, R(5));
        gm_set_u8(R(9) + 406, R(4));
        gm_set_u32(R(8) + 28, R(5));
        R(8) = R(3) + R(7);
        R(7) = rotl32(R(10), 2) & 0x3FFFCu;
        gm_set_u8(R(9) + 407, R(4));
        R(9) = R(3) + R(6);
        R(6) = R(10) & 0xFFFFu;
        R(10) = R(10) + 8;
        gm_set_u32(R(8) + 0, R(5));
        gm_set_u8(R(9) + 400, R(4));
        gm_set_u32(R(8) + 4, R(5));
        gm_set_u8(R(9) + 401, R(4));
        gm_set_u32(R(8) + 8, R(5));
        gm_set_u8(R(9) + 402, R(4));
        gm_set_u32(R(8) + 12, R(5));
        gm_set_u8(R(9) + 403, R(4));
        gm_set_u32(R(8) + 16, R(5));
        gm_set_u8(R(9) + 404, R(4));
        gm_set_u32(R(8) + 20, R(5));
        gm_set_u8(R(9) + 405, R(4));
        gm_set_u32(R(8) + 24, R(5));
        gm_set_u8(R(9) + 406, R(4));
        gm_set_u32(R(8) + 28, R(5));
        R(8) = R(3) + R(7);
        gm_set_u8(R(9) + 407, R(4));
        R(9) = R(3) + R(6);
        R(6) = R(10) & 0xFFFFu;
        gm_set_u32(R(3) + R(7), R(5));
        gm_set_u8(R(9) + 400, R(4));
        gm_set_u32(R(8) + 4, R(5));
        gm_set_u8(R(9) + 401, R(4));
        gm_set_u32(R(8) + 8, R(5));
        gm_set_u8(R(9) + 402, R(4));
        gm_set_u32(R(8) + 12, R(5));
        gm_set_u8(R(9) + 403, R(4));
        gm_set_u32(R(8) + 16, R(5));
        gm_set_u8(R(9) + 404, R(4));
        gm_set_u32(R(8) + 20, R(5));
        gm_set_u8(R(9) + 405, R(4));
        gm_set_u32(R(8) + 24, R(5));
        gm_set_u8(R(9) + 406, R(4));
        gm_set_u32(R(8) + 28, R(5));
        gm_set_u8(R(9) + 407, R(4));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(4) = rotl32(R(10), 2) & 0x3FFFCu;
    R(8) = 0;
    gm_set_u32(R(3) + R(4), R(8));
    R(9) = R(3) + R(4);
    R(4) = R(3) + R(6);
    R(7) = 0 - 1;
    gm_set_u8(R(4) + 400, R(7));
    R(0) = R(10) + 1;
    R(5) = R(0) & 0xFFFFu;
    gm_set_u32(R(9) + 4, R(8));
    R(6) = R(3) + R(5);
    R(0) = R(10) + 2;
    gm_set_u8(R(6) + 400, R(7));
    R(4) = R(0) & 0xFFFFu;
    R(0) = R(10) + 3;
    gm_set_u32(R(9) + 8, R(8));
    R(5) = R(3) + R(4);
    R(0) = R(0) & 0xFFFFu;
    gm_set_u8(R(5) + 400, R(7));
    R(4) = R(3) + R(0);
    gm_set_u32(R(9) + 12, R(8));
    gm_set_u8(R(4) + 400, R(7));
    hle_fn_80076BC0(ctx, base);
}

/* 0x80076D70: not read further: a leaf (its arguments' fields only) */
static void bg_76d70(GM_CTX) {
    R(0) = 100;
    R(7) = 0;
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = R(7) & 0xFFFFu;
        R(6) = R(3) + R(0);
        R(0) = gm_u8(R(6) + 400);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(0), -1) == 0) {
            R(0) = rotl32(R(7), 2) & 0x3FFFCu;
            gm_set_u32(R(3) + R(0), R(4));
            R(3) = R(7);
            gm_set_u8(R(6) + 400, R(5));
            return;
        }
        R(7) = R(7) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) {
            R(3) = 0x10000u;
            R(3) = R(3) - 1;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80076DC0: not read further: calls dGameCom::rndInt */
static void bg_76dc0(GM_CTX) {
    I2_FN(0x80076DC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 4);
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(28, R(7));
    if (!CR_BIT(ctx, 0)) {
        R(0) = (uint32_t)(int8_t)R(7);
        NV_R(31, R(3) + R(0));
        R(0) = gm_u8(R(31) + 500);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(5);
            BL(0x80076E14u, hle_rndInt__8dGameComFUl);
            R(4) = (uint32_t)(int8_t)R(28);
            R(0) = 1;
            R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
            R(4) = R(29) + R(4);
            gm_set_u16(R(4) + 504, R(3));
            gm_set_u8(R(31) + 500, R(0));
        }
        R(0) = gm_u8(R(31) + 500);
        if (CMPU(R(0), 0x1u) == 0) {
            R(4) = (uint32_t)(int8_t)R(28);
            R(0) = 25;
            R(3) = rotl32(R(4), 1) & 0xFFFFFFFEu;
            R(6) = 0;
            R(3) = R(29) + R(3);
            R(7) = 0;
            R(5) = gm_u16(R(3) + 504);
            ctx->ctr = R(0);
            for (;;) {
                R(0) = R(7) & 0xFFFFu;
                R(3) = R(29) + R(0);
                R(0) = gm_u8(R(3) + 400);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(4), (int32_t)R(0)) == 0) {
                    R(0) = R(6) & 0xFFFFu;
                    if (CMPU(R(0), R(5)) == 0) {
                        R(0) = rotl32(R(7), 2) & 0x3FFFCu;
                        R(0) = gm_u32(R(29) + R(0));
                        if (CMPS(R(30), (int32_t)R(0)) == 0) {
                            R(0) = 2;
                            gm_set_u8(R(31) + 500, R(0));
                            R(3) = 1;
                            return;
                        }
                    }
                    R(6) = R(6) + 1;
                }
                R(7) = R(7) + 1;
                R(0) = R(7) & 0xFFFFu;
                R(3) = R(29) + R(0);
                R(0) = gm_u8(R(3) + 400);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(4), (int32_t)R(0)) == 0) {
                    R(0) = R(6) & 0xFFFFu;
                    if (CMPU(R(0), R(5)) == 0) {
                        R(0) = rotl32(R(7), 2) & 0x3FFFCu;
                        R(0) = gm_u32(R(29) + R(0));
                        if (CMPS(R(30), (int32_t)R(0)) == 0) {
                            R(0) = 2;
                            gm_set_u8(R(31) + 500, R(0));
                            R(3) = 1;
                            return;
                        }
                    }
                    R(6) = R(6) + 1;
                }
                R(7) = R(7) + 1;
                R(0) = R(7) & 0xFFFFu;
                R(3) = R(29) + R(0);
                R(0) = gm_u8(R(3) + 400);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(4), (int32_t)R(0)) == 0) {
                    R(0) = R(6) & 0xFFFFu;
                    if (CMPU(R(0), R(5)) == 0) {
                        R(0) = rotl32(R(7), 2) & 0x3FFFCu;
                        R(0) = gm_u32(R(29) + R(0));
                        if (CMPS(R(30), (int32_t)R(0)) == 0) {
                            R(0) = 2;
                            gm_set_u8(R(31) + 500, R(0));
                            R(3) = 1;
                            return;
                        }
                    }
                    R(6) = R(6) + 1;
                }
                R(7) = R(7) + 1;
                R(0) = R(7) & 0xFFFFu;
                R(3) = R(29) + R(0);
                R(0) = gm_u8(R(3) + 400);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(4), (int32_t)R(0)) == 0) {
                    R(0) = R(6) & 0xFFFFu;
                    if (CMPU(R(0), R(5)) == 0) {
                        R(0) = rotl32(R(7), 2) & 0x3FFFCu;
                        R(0) = gm_u32(R(29) + R(0));
                        if (CMPS(R(30), (int32_t)R(0)) == 0) {
                            R(0) = 2;
                            gm_set_u8(R(31) + 500, R(0));
                            R(3) = 1;
                            return;
                        }
                    }
                    R(6) = R(6) + 1;
                }
                R(7) = R(7) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    R(3) = 0;
                    return;
                }
                GM_LOOP();
            }
        }
        R(3) = 0;
    } else {
        R(3) = 0;
    }
}

/* 0x80076FB0: not read further: a leaf (its arguments' fields only) */
static void bg_76fb0(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0x3FFFCu;
    R(5) = 0;
    gm_set_u32(R(3) + R(0), R(5));
    R(3) = R(3) + R(4);
    R(0) = 0 - 1;
    gm_set_u8(R(3) + 400, R(0));
}

/* 0x80076FD0: not read further: calls fn_8016E630; uses EGG::Heap::sCurrentHeap */
static void bg_76fd0(GM_CTX) {
    I2_FN(0x80076FD0u);
    R(0) = gm_u32(D_80429DCC);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(D_80429DC8);
        R(5) = 0;
        R(4) = gm_u32(EGG_HEAP_SCURRENTHEAP);
        R(6) = 32;
        R(7) = 0;
        BL(0x80077000u, hle_fn_8016E630);
        gm_set_u32(D_80429DCC, R(3));
    }
}

/* 0x80077020: not read further: virtual calls */
static void bg_77020(GM_CTX) {
    I2_FN(0x80077020u);
    R(3) = gm_u32(D_80429DCC);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80077048u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(D_80429DCC, R(0));
    }
}

/* 0x80077060: not read further: dBg_c (its fields past 0x90000, by use); calls dBase_c::dBase_c,
 * __construct_array_802DC9A0, hle_fn_80087380, fn_80079B60, fn_800784D0; uses fn_80077390 (a function
 * pointer), fn_800773A0 (a function pointer), dBg_c::m_bg_p */
static void bg_77060(GM_CTX) {
    I2_FN(0x80077060u);
    NV_R(30, R(3));
    BL(0x8007707Cu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + 0x90000u;
    R(6) = D_8030F490;
    gm_set_u32(R(30) + 96, R(6));
    R(4) = FN_80077390;
    R(6) = 28;
    R(5) = FN_800773A0;
    R(7) = 2;
    R(3) = R(3) + 172;
    BL(0x800770ACu, __construct_array_802DC9A0);
    R(3) = R(30) + 0x90000u;
    LFS(0, F_0_BD10);
    NV_R(31, 0);
    STFS(R(3) + 2520, 0);
    STFS(R(3) + 2524, 0);
    STFS(R(3) + 2528, 0);
    STFS(R(3) + 2532, 0);
    gm_set_u32(R(3) + 2536, R(31));
    gm_set_u32(R(3) + 2540, R(31));
    gm_set_u32(R(3) + 2544, R(31));
    gm_set_u32(R(3) + 2548, R(31));
    STFS(R(3) + 2572, 0);
    STFS(R(3) + 2576, 0);
    STFS(R(3) + 2580, 0);
    STFS(R(3) + 2584, 0);
    gm_set_u32(R(3) + 2588, R(31));
    gm_set_u32(R(3) + 2592, R(31));
    gm_set_u32(R(3) + 2596, R(31));
    gm_set_u32(R(3) + 2600, R(31));
    R(3) = R(3) + 2640;
    BL(0x80077100u, hle_fn_80087380);
    gm_set_u32(DBG_C_M_BG_P, R(30));
    R(3) = R(30) + 0x90000u;
    LFS(1, F_0_BD10);
    R(0) = 2;
    R(4) = R(30);
    gm_set_u32(R(30) + 112, R(31));
    LFS(0, F_M999999);
    STFS(R(3) - 444, 1);
    STFS(R(3) - 440, 1);
    STFS(R(3) - 436, 1);
    STFS(R(3) - 432, 1);
    STFS(R(3) - 428, 1);
    STFS(R(3) - 424, 1);
    STFS(R(3) - 420, 1);
    STFS(R(3) - 392, 1);
    STFS(R(3) - 388, 1);
    STFS(R(3) - 384, 1);
    STFS(R(3) - 380, 1);
    STFS(R(3) - 376, 1);
    STFS(R(3) - 372, 1);
    STFS(R(3) - 368, 1);
    STFS(R(3) - 364, 1);
    STFS(R(3) - 360, 1);
    STFS(R(3) - 356, 1);
    STFS(R(3) - 352, 1);
    STFS(R(3) - 348, 1);
    STFS(R(3) - 344, 1);
    STFS(R(3) - 340, 1);
    STFS(R(3) - 332, 1);
    STFS(R(3) - 328, 1);
    STFS(R(3) - 396, 1);
    STFS(R(3) - 324, 1);
    STFS(R(3) - 320, 1);
    STFS(R(3) - 316, 1);
    STFS(R(3) - 312, 1);
    ctx->ctr = R(0);
    for (;;) {
        R(3) = R(4) + 0x90000u;
        R(4) = R(4) + 32;
        STFS(R(3) - 308, 0);
        STFS(R(3) - 304, 0);
        STFS(R(3) - 300, 0);
        STFS(R(3) - 296, 0);
        STFS(R(3) - 292, 0);
        STFS(R(3) - 288, 0);
        STFS(R(3) - 284, 0);
        STFS(R(3) - 280, 0);
        R(3) = R(4) + 0x90000u;
        R(4) = R(4) + 32;
        STFS(R(3) - 308, 0);
        STFS(R(3) - 304, 0);
        STFS(R(3) - 300, 0);
        STFS(R(3) - 296, 0);
        STFS(R(3) - 292, 0);
        STFS(R(3) - 288, 0);
        STFS(R(3) - 284, 0);
        STFS(R(3) - 280, 0);
        R(3) = R(4) + 0x90000u;
        R(4) = R(4) + 32;
        STFS(R(3) - 308, 0);
        STFS(R(3) - 304, 0);
        STFS(R(3) - 300, 0);
        STFS(R(3) - 296, 0);
        STFS(R(3) - 292, 0);
        STFS(R(3) - 288, 0);
        STFS(R(3) - 284, 0);
        STFS(R(3) - 280, 0);
        R(3) = R(4) + 0x90000u;
        R(4) = R(4) + 32;
        STFS(R(3) - 308, 0);
        STFS(R(3) - 304, 0);
        STFS(R(3) - 300, 0);
        STFS(R(3) - 296, 0);
        STFS(R(3) - 292, 0);
        STFS(R(3) - 288, 0);
        STFS(R(3) - 284, 0);
        STFS(R(3) - 280, 0);
        R(3) = R(4) + 0x90000u;
        R(4) = R(4) + 32;
        STFS(R(3) - 308, 0);
        STFS(R(3) - 304, 0);
        STFS(R(3) - 300, 0);
        STFS(R(3) - 296, 0);
        STFS(R(3) - 292, 0);
        STFS(R(3) - 288, 0);
        STFS(R(3) - 284, 0);
        STFS(R(3) - 280, 0);
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(6) = R(30) + 0x90000u;
    LFS(1, F_0_BD10);
    NV_R(31, 0);
    LFS(2, F_1);
    LFS(0, F_M999999);
    R(5) = GM_HA(D_8030F490);
    STFS(R(6) + 12, 2);
    R(3) = R(30);
    STFS(R(6) + 16, 2);
    STFS(R(6) + 20, 2);
    STFS(R(6) + 24, 1);
    STFS(R(6) + 40, 2);
    STFS(R(6) + 28, 0);
    gm_set_u8(R(6) + 32, R(31));
    gm_set_u8(R(6) + 33, R(31));
    gm_set_u8(R(6) + 34, R(31));
    gm_set_u8(R(6) + 44, R(31));
    STFS(R(6) + 48, 1);
    STFS(R(6) + 52, 1);
    STFS(R(6) + 56, 1);
    STFS(R(6) + 60, 1);
    STFS(R(6) + 64, 1);
    STFS(R(6) + 68, 1);
    STFS(R(6) + 72, 1);
    STFS(R(6) + 76, 1);
    STFS(R(6) + 80, 1);
    STFS(R(6) + 84, 1);
    STFS(R(6) + 88, 1);
    STFS(R(6) + 92, 1);
    gm_set_u8(R(6) + 120, R(31));
    gm_set_u8(R(6) + 121, R(31));
    gm_set_u8(R(6) + 122, R(31));
    STFS(R(6) - 336, 1);
    STFS(R(6) + 136, 2);
    gm_set_u32(R(6) + 140, R(31));
    STFS(R(6) + 144, 1);
    gm_set_u8(R(6) + 148, R(31));
    STFS(R(6) + 152, 2);
    STFS(R(6) + 164, 1);
    STFS(R(6) + 168, 1);
    gm_set_u32(R(6) + 236, R(31));
    gm_set_u32(R(6) + 240, R(31));
    STFS(R(6) + 244, 1);
    gm_set_u16(R(6) + 248, R(31));
    gm_set_u16(R(6) + 250, R(31));
    gm_set_u8(R(6) + 254, R(31));
    gm_set_u8(R(6) + 255, R(31));
    gm_set_u8(R(6) + 256, R(31));
    gm_set_u8(R(6) + 257, R(31));
    gm_set_u8(R(6) + 258, R(31));
    gm_set_u8(R(6) + 259, R(31));
    gm_set_u16(R(6) + 294, R(31));
    gm_set_u8(R(6) + 292, R(31));
    { uint32_t ea_ = D_8030F3E0; R(4) = ld32(base, ea_); R(5) = ea_; }
    R(0) = gm_u32(D_8030F3E0_4);
    gm_set_u32(R(6) + 128, R(0));
    gm_set_u32(R(6) + 124, R(4));
    R(0) = gm_u32(D_8030F3E0_8);
    gm_set_u32(R(6) + 132, R(0));
    gm_set_u32(R(6) + 2624, R(31));
    gm_set_u32(R(6) + 2628, R(31));
    gm_set_u32(R(6) + 2632, R(31));
    gm_set_u32(R(6) + 2636, R(31));
    BL(0x8007735Cu, hle_fn_80079B60);
    R(3) = R(30) + 0x90000u;
    gm_set_u8(R(3) + 2508, R(31));
    R(3) = R(30);
    BL(0x8007736Cu, hle_fn_800784D0);
    R(3) = R(30);
}

/* 0x80077390: not read further: a leaf */
static void bg_77390(GM_CTX) {

}

/* 0x800773A0: not read further: calls __dl */
static void bg_773a0(GM_CTX) {
    I2_FN(0x800773A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) BL(0x800773C8u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x800773E0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80087410,
 * __destroy_arr_802DCA98, dBase_c::~dBase_c, _Z17FreeFromGameHeap1Pv; uses dBg_c::m_bg_p,
 * fn_800773A0 (a function pointer) */
static void bg_773e0(GM_CTX) {
    I2_FN(0x800773E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 0x90000u;
        R(0) = 0;
        gm_set_u32(DBG_C_M_BG_P, R(0));
        R(4) = 0 - 1;
        R(3) = R(3) + 2640;
        BL(0x8007741Cu, hle_fn_80087410);
        R(3) = R(30) + 0x90000u;
        R(4) = FN_800773A0;
        R(5) = 28;
        R(6) = 2;
        R(3) = R(3) + 172;
        BL(0x80077438u, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80077444u, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80077454u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80077490: not read further: a leaf (its arguments' fields only) */
static void bg_77490(GM_CTX) {
    R(3) = gm_u32(R(3) + 112);
    R(0) = rotl32(R(4), 3) & 0x7FFF8u;
    R(3) = R(3) + R(0);
}

/* 0x800775A0: not read further: calls BgGmBase::getPointerToTile, fn_80081AB0 */
static void bg_775a0(GM_CTX) {
    I2_FN(0x800775A0u);
    R(8) = 0;
    NV_R(31, R(7));
    R(7) = 0;
    BL(0x800775C0u, hle_getPointerToTile__8BgGmBaseFiiiPib);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = 0x10000u;
    R(0) = R(4) - 1;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(31), 0) == 0) {
            R(3) = gm_u16(R(3) + 0);
        } else {
            R(3) = gm_u16(R(3) + 0);
            BL(0x800775E0u, hle_fn_80081AB0);
        }
        R(0) = R(3);
    }
    R(3) = R(0);
}

/* 0x80077610: not read further: calls fn_800775A0 */
static void bg_77610(GM_CTX) {
    I2_FN(0x80077610u);
    R(7) = 1;
    BL(0x80077624u, hle_fn_800775A0);
    R(0) = R(3) & 0xFFFFu;
    if (CMPU(R(0), 0xFFFFu) != 0) R(3) = R(3) & 0x3FFu;
}

/* 0x80077730: not read further: calls fn_80082120, fn_800834B0; uses dScStage_c::m_instance,
 * dBgParameter_c::ms_Instance_p */
static void bg_77730(GM_CTX) {
    I2_FN(0x80077730u);
    NV_R(31, rotl32(R(5), 2) & 0x3C00u);
    R(0) = rotl32(R(5), 28) & 0xFu;
    NV_R(31, R(31) + R(0));
    R(5) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(0) = rotl32(R(4), 28) & 0x1F0u;
    NV_R(27, R(4));
    NV_R(31, R(31) + R(0));
    R(4) = gm_u8(R(5) + 4622);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    NV_R(28, R(7));
    NV_R(29, R(8));
    NV_R(30, R(9));
    R(5) = R(31) & 0xFFFFu;
    BL(0x8007777Cu, hle_fn_80082120);
    gm_set_u16(R(28) + 0, R(3));
    R(3) = rotl32(R(27), 28) & 0xFu;
    BL(0x80077788u, hle_fn_800834B0);
    gm_set_u16(R(29) + 0, R(3));
    R(11) = R(1) + 32;
    gm_set_u16(R(30) + 0, R(31));
}

/* 0x800777B0: dBg_c::CoinGetBitSet; not read further: calls fn_80077730, fn_80082140; uses
 * dScStage_c::m_instance, dBgParameter_c::ms_Instance_p */
static void dbg_CoinGetBitSet(GM_CTX) {
    I2_FN(0x800777B0u);
    R(7) = R(1) + 10;
    R(8) = R(1) + 8;
    R(9) = R(1) + 12;
    NV_R(31, R(6));
    BL(0x800777D4u, hle_fn_80077730);
    R(3) = gm_u16(R(1) + 10);
    R(6) = R(31);
    R(0) = gm_u16(R(1) + 8);
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(7) = R(3) |R(0);
    gm_set_u16(R(1) + 10, R(7));
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(4) = gm_u8(R(4) + 4622);
    R(5) = gm_u16(R(1) + 12);
    BL(0x800777FCu, hle_fn_80082140);
}

/* 0x80077810: dBg_c::CoinGetBitCheck; not read further: calls fn_80077730 */
static void dbg_CoinGetBitCheck(GM_CTX) {
    I2_FN(0x80077810u);
    R(7) = R(1) + 10;
    R(8) = R(1) + 8;
    R(9) = R(1) + 12;
    BL(0x8007782Cu, hle_fn_80077730);
    R(3) = gm_u16(R(1) + 10);
    R(0) = gm_u16(R(1) + 8);
    R(3) = R(3) &R(0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80077860: BgGmBase::placeTile; not read further: calls fn_800D87B0, BgGmBase::getPointerToTile,
 * fn_80081900, dBg_c::CoinGetBitSet, fn_80083490, fn_80083380 */
static void bggm_placeTile(GM_CTX) {
    I2_FN(0x80077860u);
    cr_cmp_u(ctx, 0, R(7), 0x2u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_8042A000);
        R(4) = 0;
        BL(0x8007789Cu, hle_fn_800D87B0);
        if (CMPS(R(3), 0) != 0) NV_R(30, 4);
    }
    R(3) = R(26);
    R(4) = R(27);
    R(5) = R(28);
    R(6) = R(29) & 0xFFu;
    R(7) = R(1) + 12;
    R(8) = 1;
    BL(0x800778C4u, hle_getPointerToTile__8BgGmBaseFiiiPib);
    R(0) = gm_u32(R(1) + 12);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u16(R(1) + 8, R(0));
        R(4) = R(1) + 8;
        R(3) = gm_u16(R(3) + 0);
        BL(0x800778E8u, hle_fn_80081900);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(26);
            R(4) = R(27);
            R(5) = R(28);
            R(6) = R(29);
            BL(0x80077904u, hle_CoinGetBitSet__5dBg_cFUsUsi);
        }
        R(3) = R(30);
        BL(0x8007790Cu, hle_fn_80083490);
        R(6) = R(3) & 0xFFFFu;
        if (CMPU(R(6), 0xFFFFu) != 0) {
            gm_set_u16(R(31) + 0, R(3));
            R(3) = R(26) + 0x90000u;
            R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
            R(4) = rotl32(R(27), 28) & 0xFFFu;
            R(3) = R(3) + R(0);
            R(5) = rotl32(R(28), 28) & 0xFFFu;
            R(3) = gm_u32(R(3) + 2624);
            BL(0x80077968u, hle_fn_80083380);
        } else {
            if (CMPU(R(30), 0x8Au) != 0) {
                if (CMPU(R(30), 0x8Bu) == 0) {
                    R(0) = gm_u16(R(31) + 0);
                    R(0) = R(0) | 0x400u;
                    gm_set_u16(R(31) + 0, R(0));
                }
            } else {
                R(0) = gm_u16(R(31) + 0);
                R(0) = R(0) & 0x3FFu;
                gm_set_u16(R(31) + 0, R(0));
            }
        }
    }
    R(11) = R(1) + 48;
}

/* 0x80077980: not read further: uses dScStage_c::m_instance, BGDatClass */
static void bg_77980(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(5) = gm_u32(BGDATCLASS);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        if (CMPS(R(4), 1) == 0) {
            R(0) = gm_u8(R(3) + 4622);
            R(0) = (int32_t)R(0) * 12;
            R(3) = R(5) + R(0);
            R(0) = gm_u32(R(3) + 8);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
                return;
            }
        } else {
            if (CMPS(R(4), 2) == 0) {
                R(0) = gm_u8(R(3) + 4622);
                R(0) = (int32_t)R(0) * 12;
                R(3) = R(5) + R(0);
                R(0) = gm_u32(R(3) + 12);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = 1;
                    return;
                }
            }
        }
        R(3) = 0;
    }
}

/* 0x80077A00: not read further: calls __nwa, GetTilesetName, sprintf_802E17DC,
 * _Z19RetrieveFileFromArcPvPcS0_, fn_80077490; uses dScStage_c::m_instance, BGDatClass, DVDClass */
static void bg_77a00(GM_CTX) {
    I2_FN(0x80077A00u);
    R(4) = gm_u32(D_80429DCC);
    NV_R(25, R(3));
    R(3) = 8192;
    R(5) = 4;
    BL(0x80077A28u, __nwa__FUlPQ23EGG4Heapi_802B9270);
    gm_set_u32(R(25) + 112, R(3));
    NV_R(27, 0);
    NV_R(30, 0);
    NV_R(31, GM_HA(D_8030F3EC));
    R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    NV_R(28, gm_u8(R(3) + 4622));
    for (;;) {
        R(3) = gm_u32(BGDATCLASS);
        R(4) = R(28);
        R(5) = R(27);
        BL(0x80077A50u, hle_GetTilesetName__FPvii);
        R(0) = gm_u8(R(3) + 0);
        NV_R(29, R(3));
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(29);
            R(3) = R(1) + 72;
            R(4) = D_8030F3EC;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80077A74u, sprintf_802E17DC);
            R(5) = R(29);
            R(3) = R(1) + 8;
            R(4) = D_80427950;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80077A88u, sprintf_802E17DC);
            R(3) = gm_u32(DVDCLASS);
            R(4) = R(1) + 8;
            R(5) = R(1) + 72;
            R(3) = R(3) + 4;
            BL(0x80077A9Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
            NV_R(29, R(3));
            NV_R(26, 0);
            for (;;) {
                R(0) = R(26) + R(30);
                R(3) = R(25);
                R(4) = R(0) & 0xFFFFu;
                BL(0x80077AB4u, hle_fn_80077490);
                R(0) = gm_u32(R(29) + 0);
                NV_R(26, R(26) + 1);
                R(4) = gm_u32(R(29) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(26), 256);
                gm_set_u32(R(3) + 4, R(4));
                NV_R(29, R(29) + 8);
                gm_set_u32(R(3) + 0, R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 256);
        if (CMPS(R(27), 4) >= 0) {
            R(11) = R(1) + 176;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80077B00: not read further: dBg_c (its fields past 0x90000, by use); uses GlobalScreenWidth,
 * dBgParameter_c::ms_Instance_p, GlobalScreenHeight */
static void bg_77b00(GM_CTX) {
    R(3) = R(3) + 0x90000u;
    LFS(0, F_0_BD10);
    LFS(1, R(3) + 12);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) LFS(1, F_1);
    LFS(0, GLOBALSCREENWIDTH);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    FS(0, F(0) / F(1));
    STFS(R(3) + 64, 0);
    LFS(0, GLOBALSCREENHEIGHT);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    FS(0, F(0) / F(1));
    STFS(R(3) + 68, 0);
}

/* 0x80077B40: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80087510,
 * fn_80077EB0, fn_80077980, __nw, __ct__Q23m3d9scnLeaf_cFv, mAllocator_c::mAllocator_c,
 * fn_800833E0; uses mHeap::gameHeaps, MHEAP_GAMEHEAPS + 0x8, dScStage_c::m_loopType */
static void bg_77b40(GM_CTX) {
    I2_FN(0x80077B40u);
    NV_R(31, R(3));
    R(4) = MHEAP_GAMEHEAPS;
    R(3) = R(3) + 0x90000u;
    R(4) = gm_u32(MHEAP_GAMEHEAPS_8);
    R(3) = R(3) + 2640;
    BL(0x80077B70u, hle_fn_80087510);
    R(3) = R(31) + 0x90000u;
    LFS(4, F_0_0625);
    LFS(0, R(3) - 412);
    LFS(5, R(3) - 404);
    LFS(1, R(3) - 408);
    FS(3, F(0) * F(4));
    ctx->f[2].u = ctx->f[5].u ^ 0x8000000000000000ull;
    LFS(6, R(3) - 400);
    FS(1, F(1) - F(0));
    FS(0, F(5) - F(6));
    FS(2, F(2) * F(4));
    ctx->f[1].u = fctiw_bits(F(1), 1);
    ctx->f[4].u = fctiw_bits(F(3), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 40); st64(base, ea_, ctx->f[1].u); }
    ctx->f[3].u = fctiw_bits(F(2), 1);
    ctx->f[2].u = fctiw_bits(F(5), 1);
    ctx->f[1].u = fctiw_bits(F(6), 1);
    NV_R(28, gm_u32(R(1) + 44));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[4].u); }
    R(0) = R(28) & 0xFu;
    CR0(ctx, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[3].u); }
    NV_R(30, gm_u32(R(1) + 12));
    { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[2].u); }
    NV_R(29, gm_u32(R(1) + 20));
    { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[1].u); }
    R(3) = gm_u32(R(1) + 28);
    { uint32_t ea_ = (uint32_t)(R(1) + 48); st64(base, ea_, ctx->f[0].u); }
    R(4) = gm_u32(R(1) + 36);
    NV_R(27, gm_u32(R(1) + 52));
    if (CR_BIT(ctx, 2)) {
        NV_R(28, rotl32(R(28), 28) & 0xFFFu);
    } else {
        NV_R(28, rotl32(R(28), 28) & 0xFFFu);
        NV_R(28, R(28) + 1);
    }
    R(0) = R(27) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0xFu;
        CR0(ctx, R(0));
        NV_R(27, rotl32(R(27), 28) & 0xFFFu);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(27) + 1;
            NV_R(27, R(0) & 0xFFFFu);
        }
        R(0) = R(4) & 0xFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27) & 0xFFFFu;
            R(0) = R(3) + 1;
            NV_R(27, R(0) & 0xFFFFu);
        }
    } else {
        NV_R(27, rotl32(R(27), 28) & 0xFFFu);
        NV_R(27, R(27) + 1);
    }
    R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    if (CMPS(R(0), 0) == 0) {
        NV_R(28, R(28) + 2);
        NV_R(30, R(30) - 1);
    }
    NV_R(29, R(29) - 1);
    NV_R(27, R(27) + 2);
    R(3) = R(31);
    R(5) = R(30) & 0xFFFFu;
    R(6) = R(29) & 0xFFFFu;
    R(7) = R(28) & 0xFFFFu;
    R(8) = R(27) & 0xFFFFu;
    R(4) = 0;
    R(9) = 0;
    R(10) = 4;
    BL(0x80077C78u, hle_fn_80077EB0);
    R(5) = R(31) + 0x90000u;
    R(4) = 1;
    gm_set_u32(R(5) + 2624, R(3));
    R(3) = R(31);
    BL(0x80077C8Cu, hle_fn_80077980);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(5) = R(30) & 0xFFFFu;
        R(6) = R(29) & 0xFFFFu;
        R(7) = R(28) & 0xFFFFu;
        R(8) = R(27) & 0xFFFFu;
        R(4) = 1;
        R(9) = 127;
        R(10) = 3;
        BL(0x80077CB8u, hle_fn_80077EB0);
        R(4) = R(31) + 0x90000u;
        gm_set_u32(R(4) + 2628, R(3));
    }
    R(3) = R(31);
    R(4) = 2;
    BL(0x80077CCCu, hle_fn_80077980);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(5) = R(30) & 0xFFFFu;
        R(6) = R(29) & 0xFFFFu;
        R(7) = R(28) & 0xFFFFu;
        R(8) = R(27) & 0xFFFFu;
        R(4) = 2;
        R(9) = 3;
        R(10) = 0 - 1;
        BL(0x80077CF8u, hle_fn_80077EB0);
        R(4) = R(31) + 0x90000u;
        R(5) = 4;
        gm_set_u32(R(4) + 2632, R(3));
        R(3) = 40;
        R(4) = gm_u32(D_80429DCC);
        BL(0x80077D10u, __nw__FUlPQ23EGG4Heapi_802B9240);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80077D20u, hle___ct__Q23m3d9scnLeaf_cFv);
            R(3) = R(30) + 8;
            R(4) = D_802FE488;
            gm_set_u32(R(30) + 0, R(4));
            BL(0x80077D34u, hle___ct__12mAllocator_cFv);
            R(0) = 0;
            gm_set_u32(R(30) + 36, R(0));
            R(3) = D_8030FE20;
            gm_set_u32(R(30) + 0, R(3));
        }
        R(4) = R(31) + 0x90000u;
        R(3) = R(30);
        gm_set_u32(R(4) + 2636, R(30));
        R(4) = gm_u32(R(4) + 2632);
        R(5) = gm_u32(D_80429DCC);
        BL(0x80077D60u, hle_fn_800833E0);
    }
    R(11) = R(1) + 80;
}

/* 0x80077D80: not read further: dBg_c (its fields past 0x90000, by use); virtual calls */
static void bg_77d80(GM_CTX) {
    I2_FN(0x80077D80u);
    R(4) = R(3) + 0x90000u;
    NV_R(29, R(3));
    R(3) = gm_u32(R(4) + 2636);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80077DC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29) + 0x90000u;
    NV_R(31, 0);
    gm_set_u32(R(3) + 2636, R(31));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(29) + 0x90000u;
        R(3) = gm_u32(R(3) + 2624);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80077DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(30, R(30) + 1);
        R(3) = R(29) + 0x90000u;
        cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
        gm_set_u32(R(3) + 2624, R(31));
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
    }
}

/* 0x80077E30: not read further: calls mAllocator_c::~mAllocator_c, __dt__Q23m3d9scnLeaf_cFv, __dl
 * */
static void bg_77e30(GM_CTX) {
    I2_FN(0x80077E30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0 - 1;
            R(3) = R(3) + 8;
            BL(0x80077E64u, hle___dt__12mAllocator_cFv);
            if (CMPS(R(30), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x80077E7Cu, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80077E8Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80077EB0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80081850, __nw,
 * fn_80082310, fn_80082410, GetTilesetName, strcmp, fn_800775A0, fn_800826C0; uses
 * dScStage_c::m_instance, BGDatClass, mHeap::gameHeaps */
static void bg_77eb0(GM_CTX) {
    I2_FN(0x80077EB0u);
    NV_R(26, gm_u32(DSCSTAGE_C_M_INSTANCE));
    NV_R(22, R(4));
    NV_R(27, gm_u32(BGDATCLASS));
    R(4) = gm_u8(R(26) + 4622);
    NV_R(21, R(3));
    NV_R(23, R(5));
    NV_R(24, R(6));
    NV_R(20, R(7));
    NV_R(31, R(8));
    NV_R(29, R(9));
    NV_R(28, R(10));
    R(3) = R(27);
    R(5) = R(22);
    NV_R(25, D_8030F3E0);
    NV_R(30, 0);
    BL(0x80077F10u, hle_fn_80081850);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(D_80429DCC);
        R(3) = 68;
        R(5) = 4;
        BL(0x80077F28u, __nw__FUlPQ23EGG4Heapi_802B9240);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80077F38u, hle_fn_80082310);
            NV_R(30, R(3));
        }
        R(0) = R(22) & 0xFFFFu;
        gm_set_u32(R(1) + 8, R(0));
        R(3) = GM_HA(MHEAP_GAMEHEAPS);
        R(4) = R(23);
        R(10) = gm_u32(MHEAP_GAMEHEAPS);
        R(3) = R(30);
        R(5) = R(24);
        R(6) = R(20);
        R(7) = R(31);
        R(8) = R(29);
        R(9) = R(28);
        BL(0x80077F6Cu, hle_fn_80082410);
        R(4) = gm_u8(R(26) + 4622);
        R(3) = R(27);
        NV_R(29, 0);
        R(5) = 1;
        BL(0x80077F80u, hle_GetTilesetName__FPvii);
        R(0) = gm_u8(R(3) + 0);
        NV_R(26, R(3));
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = D_8030F3EC_18;
            BL(0x80077F98u, hle_strcmp);
            if (CMPS(R(3), 0) == 0) {
                NV_R(29, 1);
            } else {
                R(3) = R(26);
                R(4) = D_8030F3EC_24;
                BL(0x80077FACu, hle_strcmp);
                if (CMPS(R(3), 0) == 0) {
                    NV_R(29, 1);
                } else {
                    R(3) = R(26);
                    R(4) = D_8030F3EC_30;
                    BL(0x80077FC0u, hle_strcmp);
                    if (CMPS(R(3), 0) == 0) NV_R(29, 1);
                }
            }
        }
        { uint32_t ea_ = (uint32_t)(D_U2F); ctx->f[31].u = ld64(base, ea_); }
        NV_R(28, 0);
        NV_R(31, 0x43300000u);
        for (;;) {
            R(0) = gm_u16(R(30) + 50);
            R(3) = R(28) & 0xFFFFu;
            if (CMPU(R(3), R(0)) >= 0) {
                R(3) = R(30);
                R(11) = R(1) + 128;
                return;
            }
            GM_LOOP();
            R(0) = gm_u16(R(30) + 48);
            NV_R(27, 0);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(28) & 0xFFFFu;
                R(0) = R(0) + R(24);
                NV_R(25, rotl32(R(0), 4) & 0xFFFFFFF0u);
                for (;;) {
                    R(0) = gm_u16(R(30) + 48);
                    R(3) = R(27) & 0xFFFFu;
                    if (CMPU(R(3), R(0)) >= 0) break;
                    GM_LOOP();
                    R(0) = R(27) & 0xFFFFu;
                    R(3) = R(21);
                    R(0) = R(0) + R(23);
                    R(5) = R(25) & 0xFFFFu;
                    NV_R(26, rotl32(R(0), 4) & 0xFFFFFFF0u);
                    R(6) = R(22) & 0xFFu;
                    R(4) = rotl32(R(0), 4) & 0xFFF0u;
                    R(7) = 0;
                    BL(0x80078020u, hle_fn_800775A0);
                    R(0) = R(3) & 0xFFFFu;
                    R(6) = R(3);
                    if (CMPU(R(0), 0xFFFFu) == 0) R(6) = 0;
                    if (CMPS(R(29), 0) != 0) {
                        R(3) = R(6) + 0x10000u;
                        R(0) = R(3) - 416;
                        R(0) = R(0) & 0xFFFFu;
                        cr_cmp_u(ctx, 0, R(0), 0x4u);
                        int go1 = 0;
                        if (!CR_BIT(ctx, 1)) {
                            go1 = 1;
                        } else {
                            R(0) = R(3) - 432;
                            R(0) = R(0) & 0xFFFFu;
                            cr_cmp_u(ctx, 0, R(0), 0x2u);
                            int go2 = 0;
                            if (!CR_BIT(ctx, 1)) {
                                go1 = 1;
                            } else {
                                R(0) = R(3) - 448;
                                R(0) = R(0) & 0xFFFFu;
                                if (CMPU(R(0), 0x2u) <= 0) go1 = 1;
                            }
                            if (go2) {
                                R(0) = R(5) - 448;
                                R(0) = R(0) & 0xFFFFu;
                                if (CMPU(R(0), 0x2u) <= 0) {
                                    R(5) = R(6) + 0x10000u;
                                    R(0) = R(5) - 416;
                                    R(0) = R(0) & 0xFFFFu;
                                    if (CMPU(R(0), 0x4u) > 0) {
                                        R(0) = R(6) - 447;
                                        gm_set_u8(R(1) + 48, R(0));
                                    } else {
                                        R(0) = R(6) - 416;
                                        gm_set_u8(R(1) + 48, R(0));
                                    }
                                    R(0) = (int32_t)R(3) * 12;
                                    R(5) = gm_u32(R(1) + 40);
                                    gm_set_u32(R(1) + 28, R(5));
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 100);
                                    R(5) = gm_u32(R(1) + 44);
                                    R(7) = R(21) + R(0);
                                    gm_set_u32(R(1) + 32, R(5));
                                    R(5) = R(7) + 0x90000u;
                                    LFS(1, R(1) + 28);
                                    R(0) = gm_u32(R(1) + 48);
                                    gm_set_u32(R(1) + 36, R(0));
                                    LFS(0, R(1) + 32);
                                    STFS(R(5) - 2944, 1);
                                    R(0) = gm_u8(R(1) + 36);
                                    STFS(R(5) - 2940, 0);
                                    gm_set_u8(R(5) - 2936, R(0));
                                    if (CR_BIT(ctx, 0)) R(3) = R(3) + 1;
                                    R(5) = R(21) + 0x90000u;
                                    gm_set_u32(R(5) - 2952, R(3));
                                }
                                R(5) = R(6) + 0x10000u;
                                R(0) = R(5) - 432;
                                R(0) = R(0) & 0xFFFFu;
                                cr_cmp_u(ctx, 0, R(0), 0x2u);
                                int go3 = 0;
                                if (!CR_BIT(ctx, 1)) {
                                    go3 = 1;
                                } else {
                                    R(0) = R(5) - 448;
                                    R(0) = R(0) & 0xFFFFu;
                                    if (CMPU(R(0), 0x2u) <= 0) go3 = 1;
                                }
                                if (go3) {
                                    R(5) = R(6) + 0x10000u;
                                    R(0) = R(5) - 432;
                                    R(0) = R(0) & 0xFFFFu;
                                    if (CMPU(R(0), 0x2u) > 0) {
                                        R(0) = R(6) - 448;
                                        gm_set_u8(R(1) + 48, R(0));
                                    } else {
                                        R(0) = R(6) - 432;
                                        gm_set_u8(R(1) + 48, R(0));
                                    }
                                    R(0) = (int32_t)R(4) * 12;
                                    R(5) = gm_u32(R(1) + 40);
                                    gm_set_u32(R(1) + 16, R(5));
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 100);
                                    R(3) = gm_u32(R(1) + 44);
                                    R(5) = R(21) + R(0);
                                    gm_set_u32(R(1) + 20, R(3));
                                    R(3) = R(5) + 0x90000u;
                                    LFS(1, R(1) + 16);
                                    R(0) = gm_u32(R(1) + 48);
                                    gm_set_u32(R(1) + 24, R(0));
                                    LFS(0, R(1) + 20);
                                    STFS(R(3) - 1744, 1);
                                    R(0) = gm_u8(R(1) + 24);
                                    STFS(R(3) - 1740, 0);
                                    gm_set_u8(R(3) - 1736, R(0));
                                    if (CR_BIT(ctx, 0)) R(4) = R(4) + 1;
                                    R(3) = R(21) + 0x90000u;
                                    gm_set_u32(R(3) - 2948, R(4));
                                }
                                R(6) = 0;
                            }
                        }
                        if (go1) {
                            R(0) = R(25) + 16;
                            gm_set_u32(R(1) + 68, R(0));
                            R(4) = R(26) + 8;
                            R(5) = R(6) + 0x10000u;
                            gm_set_u32(R(1) + 64, R(31));
                            R(0) = R(5) - 416;
                            R(0) = R(0) & 0xFFFFu;
                            R(7) = R(21) + 0x90000u;
                            { uint32_t ea_ = (uint32_t)(R(1) + 64); ctx->f[0].u = ld64(base, ea_); }
                            cr_cmp_u(ctx, 0, R(0), 0x4u);
                            gm_set_u32(R(1) + 60, R(4));
                            FS(0, F(0) - F(31));
                            R(3) = gm_u32(R(7) - 2952);
                            gm_set_u32(R(1) + 56, R(31));
                            R(4) = gm_u32(R(7) - 2948);
                            { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[1].u = ld64(base, ea_); }
                            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                            FS(1, F(1) - F(31));
                            STFS(R(1) + 44, 0);
                            STFS(R(1) + 40, 1);
                            int go4 = 0;
                            if (!CR_BIT(ctx, 1)) {
                                go4 = 1;
                            } else {
                                R(0) = R(5) - 448;
                                R(0) = R(0) & 0xFFFFu;
                                if (CMPU(R(0), 0x2u) <= 0) go4 = 1;
                            }
                            if (go4) {
                                R(5) = R(6) + 0x10000u;
                                R(0) = R(5) - 416;
                                R(0) = R(0) & 0xFFFFu;
                                if (CMPU(R(0), 0x4u) > 0) {
                                    R(0) = R(6) - 447;
                                    gm_set_u8(R(1) + 48, R(0));
                                } else {
                                    R(0) = R(6) - 416;
                                    gm_set_u8(R(1) + 48, R(0));
                                }
                                R(0) = (int32_t)R(3) * 12;
                                R(5) = gm_u32(R(1) + 40);
                                gm_set_u32(R(1) + 28, R(5));
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 100);
                                R(5) = gm_u32(R(1) + 44);
                                R(7) = R(21) + R(0);
                                gm_set_u32(R(1) + 32, R(5));
                                R(5) = R(7) + 0x90000u;
                                LFS(1, R(1) + 28);
                                R(0) = gm_u32(R(1) + 48);
                                gm_set_u32(R(1) + 36, R(0));
                                LFS(0, R(1) + 32);
                                STFS(R(5) - 2944, 1);
                                R(0) = gm_u8(R(1) + 36);
                                STFS(R(5) - 2940, 0);
                                gm_set_u8(R(5) - 2936, R(0));
                                if (CR_BIT(ctx, 0)) R(3) = R(3) + 1;
                                R(5) = R(21) + 0x90000u;
                                gm_set_u32(R(5) - 2952, R(3));
                            }
                            R(5) = R(6) + 0x10000u;
                            R(0) = R(5) - 432;
                            R(0) = R(0) & 0xFFFFu;
                            cr_cmp_u(ctx, 0, R(0), 0x2u);
                            int go5 = 0;
                            if (!CR_BIT(ctx, 1)) {
                                go5 = 1;
                            } else {
                                R(0) = R(5) - 448;
                                R(0) = R(0) & 0xFFFFu;
                                if (CMPU(R(0), 0x2u) <= 0) go5 = 1;
                            }
                            if (go5) {
                                R(5) = R(6) + 0x10000u;
                                R(0) = R(5) - 432;
                                R(0) = R(0) & 0xFFFFu;
                                if (CMPU(R(0), 0x2u) > 0) {
                                    R(0) = R(6) - 448;
                                    gm_set_u8(R(1) + 48, R(0));
                                } else {
                                    R(0) = R(6) - 432;
                                    gm_set_u8(R(1) + 48, R(0));
                                }
                                R(0) = (int32_t)R(4) * 12;
                                R(5) = gm_u32(R(1) + 40);
                                gm_set_u32(R(1) + 16, R(5));
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 100);
                                R(3) = gm_u32(R(1) + 44);
                                R(5) = R(21) + R(0);
                                gm_set_u32(R(1) + 20, R(3));
                                R(3) = R(5) + 0x90000u;
                                LFS(1, R(1) + 16);
                                R(0) = gm_u32(R(1) + 48);
                                gm_set_u32(R(1) + 24, R(0));
                                LFS(0, R(1) + 20);
                                STFS(R(3) - 1744, 1);
                                R(0) = gm_u8(R(1) + 24);
                                STFS(R(3) - 1740, 0);
                                gm_set_u8(R(3) - 1736, R(0));
                                if (CR_BIT(ctx, 0)) R(4) = R(4) + 1;
                                R(3) = R(21) + 0x90000u;
                                gm_set_u32(R(3) - 2948, R(4));
                            }
                            R(6) = 0;
                        }
                    }
                    R(3) = R(30);
                    R(4) = R(27) & 0xFFFFu;
                    R(5) = R(28) & 0xFFFFu;
                    R(6) = R(6) & 0xFFFFu;
                    BL(0x80078200u, hle_fn_800826C0);
                    NV_R(27, R(27) + 1);
                }
            }
            NV_R(28, R(28) + 1);
        }
    }
    R(3) = R(30);
    R(11) = R(1) + 128;
}

/* 0x80078250: not read further: calls BgGmBase::placeTile */
static void bg_78250(GM_CTX) {
    R(0) = gm_u32(R(3) + 116);
    if (CMPS(R(0), 255) <= 0) {
        R(0) = 256;
        R(8) = R(3);
        R(9) = 0;
        R(10) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(0) = gm_u32(R(8) + 128);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(10), 4) & 0xFFFFFFF0u;
                R(8) = R(3) + R(0);
                R(9) = R(8) + 120;
                break;
            }
            R(8) = R(8) + 16;
            R(10) = R(10) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
        gm_set_u16(R(9) + 0, R(5));
        cr_cmp_u(ctx, 0, R(4), 0x2Au);
        gm_set_u16(R(9) + 2, R(6));
        gm_set_u32(R(9) + 4, R(7));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(4), 0x28u);
            R(0) = 4;
            gm_set_u32(R(9) + 12, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 56;
                gm_set_u32(R(9) + 8, R(0));
            } else {
                R(0) = 32;
                gm_set_u32(R(9) + 8, R(0));
            }
        } else {
            R(0) = 28;
            gm_set_u32(R(9) + 8, R(0));
            R(0) = 4;
            gm_set_u32(R(9) + 12, R(0));
        }
        R(4) = R(5);
        R(5) = R(6);
        R(6) = R(7);
        R(7) = 0;
        hle_placeTile__8BgGmBaseFUsUsii(ctx, base);
    }
}

/* 0x80078300: not read further: calls BgGmBase::placeTile, dAudio::cvtSndObjctPos,
 * SndObjctCmnMap::startSound; uses dAudio::g_pSndObjMap */
static void bg_78300(GM_CTX) {
    I2_FN(0x80078300u);
    { uint32_t ea_ = (uint32_t)(D_U2F); ctx->f[30].u = ld64(base, ea_); }
    NV_R(27, R(3));
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[31].u = ld64(base, ea_); }
    NV_R(29, R(3) + 120);
    NV_R(28, 0);
    NV_R(31, 0x43300000u);
    for (;;) {
        R(0) = gm_u32(R(29) + 8);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(29) + 8, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + 12);
                R(3) = R(27);
                R(4) = gm_u16(R(29) + 0);
                R(5) = gm_u16(R(29) + 2);
                R(7) = R(0) & 0xFFFFu;
                R(6) = gm_u32(R(29) + 4);
                BL(0x80078370u, hle_placeTile__8BgGmBaseFUsUsii);
                R(5) = gm_u32(R(27) + 116);
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 24, R(31));
                R(4) = R(1) + 16;
                R(0) = R(5) - 1;
                gm_set_u32(R(27) + 116, R(0));
                R(0) = gm_u16(R(29) + 0);
                gm_set_u32(R(1) + 28, R(0));
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 32, R(31));
                FS(0, F(0) - F(30));
                STFS(R(1) + 16, 0);
                R(0) = gm_u16(R(29) + 2);
                R(0) = (uint32_t)-(int32_t)R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 36, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(31));
                STFS(R(1) + 20, 0);
                BL(0x800783C4u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
                R(3) = R(30);
                R(5) = R(1) + 8;
                R(4) = 569;
                R(6) = 0;
                BL(0x800783D8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 16);
        if (CMPS(R(28), 256) >= 0) {
            R(11) = R(1) + 64;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80078410: dBg_c::setWaterInWave; not read further: a leaf (its arguments' fields only) */
static void dbg_setWaterInWave(GM_CTX) {
    R(0) = 20;
    R(8) = 0;
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(5) = R(8) + 0x90000u;
        R(6) = R(5) + 484;
        R(0) = gm_u8(R(3) + R(6));
        if (CMPS(R(0), 0) == 0) break;
        R(8) = R(8) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) return;
        GM_LOOP();
    }
    R(5) = 1;
    R(0) = R(3) + 0x90000u;
    gm_set_u8(R(3) + R(6), R(5));
    R(7) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(5) = R(0) + R(7);
    R(3) = R(0) + R(8);
    STFS(R(5) + 304, 1);
    STFS(R(5) + 384, 2);
    gm_set_u8(R(3) + 464, R(4));
}

/* 0x80078470: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_78470(GM_CTX) {
    R(0) = 200;
    R(8) = 0;
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(6) = R(8) + 0x90000u;
        R(6) = R(6) + 2104;
        R(0) = gm_u8(R(3) + R(6));
        if (CMPS(R(0), 0) == 0) break;
        R(8) = R(8) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) return;
        GM_LOOP();
    }
    R(0) = R(3) + 0x90000u;
    gm_set_u8(R(3) + R(6), R(4));
    R(7) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(4) = R(0) + R(7);
    R(3) = R(0) + R(8);
    STFS(R(4) + 504, 1);
    STFS(R(4) + 1304, 2);
    gm_set_u8(R(3) + 2304, R(5));
}

/* 0x800784D0: not read further: dBg_c (its fields past 0x90000, by use); uses dInfo_c::m_instance,
 * dInfo_c::mGameFlag */
static void bg_784d0(GM_CTX) {
    R(5) = gm_u32(DINFO_C_M_INSTANCE);
    R(4) = R(3) + 0x90000u;
    R(0) = 0;
    gm_set_u8(R(4) + 2728, R(0));
    R(0) = gm_u8(R(5) + 896);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(4) + 2728, R(0));
    }
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 0x90000u;
        R(0) = 1;
        gm_set_u8(R(3) + 2728, R(0));
    }
}

/* 0x80078520: dBgGm_c::getTileRendererList; not read further: a leaf (its arguments' fields only)
 * */
static void bggm_getTileRendererList(GM_CTX) {
    R(3) = R(3) + 0x90000u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 2624);
    R(3) = R(3) + 56;
}

/* 0x80078540: not read further: calls fn_8005FC70, daPyMng_c::getPlayer */
static void bg_78540(GM_CTX) {
    I2_FN(0x80078540u);
    NV_R(29, 0);
    BL(0x80078564u, hle_fn_8005FC70);
    NV_R(30, R(3) & 0xFFu);
    NV_R(28, 0);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x80078578u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t s_ = R(28) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(30) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 5436);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(0), 2) == 0) {
                    NV_R(29, 1);
                } else {
                    if (CMPS(R(0), 6) == 0) NV_R(29, 1);
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) {
            R(3) = R(29);
            return;
        }
        GM_LOOP();
    }
}

/* 0x800785E0: not read further: calls fn_8005FC70, daPyMng_c::getPlayer */
static void bg_785e0(GM_CTX) {
    I2_FN(0x800785E0u);
    NV_R(29, 0);
    BL(0x80078604u, hle_fn_8005FC70);
    NV_R(30, R(3) & 0xFFu);
    NV_R(28, 0);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x80078618u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            { uint32_t s_ = R(28) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(30) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 5436);
                if (CMPS(R(0), 6) == 0) NV_R(29, 1);
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) {
            R(3) = R(29);
            return;
        }
        GM_LOOP();
    }
}

/* 0x80078670: not read further: dBg_c (its fields past 0x90000, by use); calls fn_8005FC70,
 * daPyMng_c::getPlayer; uses dBgParameter_c::ms_Instance_p */
static void bg_78670(GM_CTX) {
    I2_FN(0x80078670u);
    NV_R(27, R(3));
    NV_R(29, 0);
    BL(0x800786A8u, hle_fn_8005FC70);
    LFS(29, F_160);
    NV_R(30, R(3));
    LFS(30, F_0_7);
    NV_R(28, 0);
    LFS(31, F_48);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x800786C8u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(30) & 0xFFu;
            { uint32_t s_ = R(28) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 5436);
                if (CMPS(R(0), 6) == 0) {
                    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
                    LFS(1, R(3) + 5424);
                    LFS(0, R(5) + 60);
                    FS(0, F(0) - F(29));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    int go1 = 0;
                    if (!CR_BIT(ctx, 1)) {
                        go1 = 1;
                    } else {
                        R(4) = R(27) + 0x90000u;
                        LFS(0, R(4) + 12);
                        cr_fcmp(ctx, 0, F(0), F(30));
                        if (CR_BIT(ctx, 0)) {
                            NV_R(29, 1);
                        } else {
                            go1 = 1;
                        }
                    }
                    if (go1) {
                        R(4) = R(27) + 0x90000u;
                        LFS(0, R(4) + 12);
                        cr_fcmp(ctx, 0, F(0), F(30));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            LFS(0, R(5) + 60);
                            LFS(1, R(3) + 5424);
                            FS(0, F(0) - F(31));
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 1)) NV_R(29, 1);
                        }
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) {
            R(3) = R(29);
            R(11) = R(1) + 32;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80078780: not read further: calls fn_8008E4D0, fn_8008E500, fn_8008E310; uses
 * dScStage_c::m_instance, dCd_c::m_instance */
static void bg_78780(GM_CTX) {
    I2_FN(0x80078780u);
    R(4) = R(3);
    R(5) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(3) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(5) + 4622);
    R(0) = (int32_t)R(0) * 944;
    NV_R(31, R(3) + R(0));
    R(0) = gm_u32(R(31) + 44);
    if (CMPS(R(0), 0) == 0) NV_R(31, 0);
    R(3) = R(31);
    BL(0x800787C4u, hle_fn_8008E4D0);
    R(0) = R(3);
    R(3) = R(31);
    R(4) = R(0) & 0xFFu;
    BL(0x800787D4u, hle_fn_8008E500);
    R(0) = R(3);
    R(3) = R(31);
    R(4) = R(0) & 0xFFu;
    BL(0x800787E4u, hle_fn_8008E310);
    R(3) = gm_u16(R(3) + 18);
}

/* 0x80078800: not read further: uses dScStage_c::m_instance, dCd_c::m_instance */
static void bg_78800(GM_CTX) {
    R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(4) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(3) + 4622);
    R(0) = (int32_t)R(0) * 944;
    R(3) = R(4) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) R(3) = 0;
    R(3) = gm_u32(R(3) + 164);
}

/* 0x80078830: not read further: uses dScStage_c::m_instance, dCd_c::m_instance */
static void bg_78830(GM_CTX) {
    R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(5) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(3) + 4622);
    R(0) = (int32_t)R(0) * 944;
    R(3) = R(5) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) R(3) = 0;
    fn_8008EAF0(ctx, base);
}

/* 0x80078860: not read further: dBg_c (its fields past 0x90000, by use); uses a jump table; virtual
 * calls */
static void bg_78860(GM_CTX) {
    R(5) = R(3) + 0x90000u;
    FMR(0, 1);
    R(0) = gm_u8(R(5) + 276);
    if (CMPU(R(0), 0x17u) <= 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = JUMPTABLE_8030F42C;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x8007888Cu: {
            LFS(0, F_1_35714);
            break;
        }
        case 0x80078894u: {
            LFS(0, F_1_42857);
            break;
        }
        case 0x8007889Cu: {
            LFS(0, F_1_71429);
            break;
        }
        case 0x800788A4u: {
            LFS(0, F_2);
            break;
        }
        case 0x800788ACu: {
            LFS(2, R(5) + 40);
            LFS(0, F_1);
            FS(0, F(0) / F(2));
            break;
        }
        case 0x800788BCu: {
            LFS(1, F_1);
            LFS(0, F_0_7);
            break;
        }
        case 0x800788C8u: {
            LFS(0, F_1);
            break;
        }
        case 0x800788D0u: {
            LFS(1, F_0_7);
            LFS(0, F_1);
            break;
        }
        case 0x800788DCu: {
            LFS(0, F_1);
            break;
        }
        case 0x800788E4u: {
            LFS(0, F_1_21429);
            break;
        }
        case 0x800788ECu: {
            LFS(1, F_1);
            FMR(0, 1);
            break;
        }
        case 0x800788F8u: {
            LFS(1, F_1);
            LFS(0, F_1_21429);
            break;
        }
        case 0x80078904u: {
            LFS(1, F_1);
            LFS(0, F_1_35714);
            break;
        }
        case 0x80078910u: {
            LFS(1, F_1);
            LFS(0, F_1_42857);
            break;
        }
        case 0x8007891Cu: {
            LFS(1, F_1);
            LFS(0, F_1_71429);
            break;
        }
        case 0x80078928u: {
            LFS(1, F_1);
            LFS(0, F_2);
            break;
        }
        case 0x80078934u: {
            LFS(1, F_0_75);
            FMR(0, 1);
            break;
        }
        case 0x80078940u: {
            LFS(1, F_0_75);
            LFS(0, F_1);
            break;
        }
        case 0x8007894Cu: {
            LFS(1, F_0_75);
            LFS(0, F_1_21429);
            break;
        }
        case 0x80078958u: {
            LFS(1, F_0_75);
            LFS(0, F_1_35714);
            break;
        }
        case 0x80078964u: {
            LFS(1, F_0_75);
            LFS(0, F_1_42857);
            break;
        }
        case 0x80078970u: {
            LFS(1, F_0_75);
            LFS(0, F_1_71429);
            break;
        }
        case 0x8007897Cu: {
            LFS(1, F_0_75);
            LFS(0, F_2);
            break;
        }
        case 0x80078984u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(3) = R(3) + 0x90000u;
    FS(2, F(0) - F(1));
    LFS(0, R(3) + 272);
    FS(0, F(0) * F(2));
    FS(1, F(1) + F(0));
}

/* 0x800789A0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80079060; uses
 * GlobalScreenWidth */
static void bg_789a0(GM_CTX) {
    I2_FN(0x800789A0u);
    R(4) = R(3) + 0x90000u;
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 254);
    LFS(29, R(4) - 412);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x4u) != 0) {
            LFS(31, R(4) + 12);
            BL(0x800789F0u, hle_fn_80079060);
            LFS(0, F_1);
            FS(0, F(0) / F(31));
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                R(3) = R(31) + 0x90000u;
                LFS(30, GLOBALSCREENWIDTH);
                LFS(31, R(3) + 12);
                R(3) = R(31);
                BL(0x80078A14u, hle_fn_80079060);
                LFS(0, F_1);
                FS(1, F(1) * F(30));
                LFS(2, F_0_5);
                FS(0, F(0) / F(31));
                FS(0, F(0) * F(30));
                FS(1, F(2) * F(1));
                FS(0, F(2) * F(0));
                FS(0, F(1) - F(0));
                FS(29, F(29) + F(0));
            }
        }
    }
    FMR(1, 29);
}

/* 0x80078A70: dBg_c::getLeftLimit; not read further: calls fn_80079060; uses GlobalScreenWidth */
static void dbg_getLeftLimit(GM_CTX) {
    I2_FN(0x80078A70u);
    R(4) = R(3) + 0x90000u;
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 254);
    LFS(29, R(4) + 48);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x4u) != 0) {
            LFS(31, R(4) + 12);
            BL(0x80078AC0u, hle_fn_80079060);
            LFS(0, F_1);
            FS(0, F(0) / F(31));
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                R(3) = R(31) + 0x90000u;
                LFS(30, GLOBALSCREENWIDTH);
                LFS(31, R(3) + 12);
                R(3) = R(31);
                BL(0x80078AE4u, hle_fn_80079060);
                LFS(0, F_1);
                FS(1, F(1) * F(30));
                LFS(2, F_0_5);
                FS(0, F(0) / F(31));
                FS(0, F(0) * F(30));
                FS(1, F(2) * F(1));
                FS(0, F(2) * F(0));
                FS(0, F(1) - F(0));
                FS(29, F(29) + F(0));
            }
        }
    }
    FMR(1, 29);
}

/* 0x80078B40: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80079060; uses
 * GlobalScreenWidth */
static void bg_78b40(GM_CTX) {
    I2_FN(0x80078B40u);
    R(4) = R(3) + 0x90000u;
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 254);
    LFS(29, R(4) - 408);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x4u) != 0) {
            LFS(31, R(4) + 12);
            BL(0x80078B90u, hle_fn_80079060);
            LFS(0, F_1);
            FS(0, F(0) / F(31));
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                R(3) = R(31) + 0x90000u;
                LFS(30, GLOBALSCREENWIDTH);
                LFS(31, R(3) + 12);
                R(3) = R(31);
                BL(0x80078BB4u, hle_fn_80079060);
                LFS(0, F_1);
                FS(1, F(1) * F(30));
                LFS(2, F_0_5);
                FS(0, F(0) / F(31));
                FS(0, F(0) * F(30));
                FS(1, F(2) * F(1));
                FS(0, F(2) * F(0));
                FS(0, F(1) - F(0));
                FS(29, F(29) - F(0));
            }
        }
    }
    FMR(1, 29);
}

/* 0x80078C10: dBg_c::getRightLimit; not read further: calls fn_80079060; uses GlobalScreenWidth */
static void dbg_getRightLimit(GM_CTX) {
    I2_FN(0x80078C10u);
    R(4) = R(3) + 0x90000u;
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 254);
    LFS(29, R(4) + 52);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x4u) != 0) {
            LFS(31, R(4) + 12);
            BL(0x80078C60u, hle_fn_80079060);
            LFS(0, F_1);
            FS(0, F(0) / F(31));
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                R(3) = R(31) + 0x90000u;
                LFS(30, GLOBALSCREENWIDTH);
                LFS(31, R(3) + 12);
                R(3) = R(31);
                BL(0x80078C84u, hle_fn_80079060);
                LFS(0, F_1);
                FS(1, F(1) * F(30));
                LFS(2, F_0_5);
                FS(0, F(0) / F(31));
                FS(0, F(0) * F(30));
                FS(1, F(2) * F(1));
                FS(0, F(2) * F(0));
                FS(0, F(1) - F(0));
                FS(29, F(29) - F(0));
            }
        }
    }
    FMR(1, 29);
}

/* 0x80078CE0: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_78ce0(GM_CTX) {
    R(3) = R(3) + 0x90000u;
    LFS(1, R(3) + 64);
}

/* 0x80078CF0: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_78cf0(GM_CTX) {
    R(3) = R(3) + 0x90000u;
    LFS(1, R(3) + 80);
}

/* 0x80078D00: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_78d00(GM_CTX) {
    I2_FN(0x80078D00u);
    R(4) = R(3) + 0x90000u;
    R(6) = D_802EF658;
    NV_R(16, gm_u8(R(4) + 254));
    R(5) = D_802EF658_58;
    NV_R(17, gm_u32(D_802EF658));
    NV_R(15, gm_u32(R(5) + 12));
    R(8) = D_802EF658;
    gm_set_u32(R(1) + 136, R(15));
    R(7) = D_802EF658_30;
    NV_R(15, gm_u32(R(5) + 16));
    cr_cmp_u(ctx, 0, R(16), 0x1u);
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(1) + 124, R(15));
    NV_R(28, gm_u32(D_802EF658_30));
    NV_R(15, gm_u32(R(5) + 20));
    gm_set_u32(R(1) + 128, R(15));
    NV_R(15, gm_u32(R(5) + 24));
    NV_R(14, gm_u32(R(5) + 8));
    gm_set_u32(R(1) + 12, R(0));
    R(0) = gm_u32(R(1) + 136);
    gm_set_u32(R(1) + 20, R(0));
    R(0) = gm_u32(R(1) + 124);
    NV_R(18, gm_u32(R(8) + 4));
    NV_R(19, gm_u32(R(8) + 8));
    NV_R(20, gm_u32(R(8) + 12));
    NV_R(21, gm_u32(R(8) + 16));
    NV_R(22, gm_u32(R(8) + 20));
    NV_R(23, gm_u32(R(8) + 24));
    NV_R(24, gm_u32(R(8) + 28));
    NV_R(25, gm_u32(R(8) + 32));
    NV_R(26, gm_u32(R(8) + 36));
    NV_R(27, gm_u32(R(8) + 40));
    NV_R(29, gm_u32(R(7) + 4));
    NV_R(30, gm_u32(R(7) + 8));
    NV_R(31, gm_u32(R(7) + 12));
    R(12) = gm_u32(R(7) + 16);
    R(11) = gm_u32(R(7) + 20);
    R(10) = gm_u32(R(7) + 24);
    R(9) = gm_u32(R(7) + 28);
    R(8) = gm_u32(R(7) + 32);
    R(7) = gm_u32(R(7) + 36);
    R(6) = gm_u32(D_802EF658_58);
    R(5) = gm_u32(R(5) + 28);
    gm_set_u32(R(1) + 24, R(0));
    R(0) = gm_u32(R(1) + 128);
    gm_set_u32(R(1) + 28, R(0));
    R(0) = R(15);
    gm_set_u32(R(1) + 132, R(15));
    gm_set_u32(R(1) + 80, R(17));
    gm_set_u32(R(1) + 84, R(18));
    gm_set_u32(R(1) + 88, R(19));
    gm_set_u32(R(1) + 92, R(20));
    gm_set_u32(R(1) + 96, R(21));
    gm_set_u32(R(1) + 100, R(22));
    gm_set_u32(R(1) + 104, R(23));
    gm_set_u32(R(1) + 108, R(24));
    gm_set_u32(R(1) + 112, R(25));
    gm_set_u32(R(1) + 116, R(26));
    gm_set_u32(R(1) + 120, R(27));
    gm_set_u32(R(1) + 40, R(28));
    gm_set_u32(R(1) + 44, R(29));
    gm_set_u32(R(1) + 48, R(30));
    gm_set_u32(R(1) + 52, R(31));
    gm_set_u32(R(1) + 56, R(12));
    gm_set_u32(R(1) + 60, R(11));
    gm_set_u32(R(1) + 64, R(10));
    gm_set_u32(R(1) + 68, R(9));
    gm_set_u32(R(1) + 72, R(8));
    gm_set_u32(R(1) + 76, R(7));
    gm_set_u32(R(1) + 8, R(6));
    gm_set_u32(R(1) + 16, R(14));
    gm_set_u32(R(1) + 32, R(0));
    gm_set_u32(R(1) + 36, R(5));
    if (CR_BIT(ctx, 1)) {
        R(0) = R(16) + 250;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPU(R(16), 0x2u) == 0) {
                R(0) = gm_u8(R(4) + 255);
                R(3) = R(1) + 8;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(3) + R(0));
            } else {
                R(0) = gm_u8(R(4) + 255);
                R(3) = R(1) + 40;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(3) + R(0));
            }
            R(11) = R(1) + 224;
            return;
        }
    }
    R(4) = R(3) + 0x90000u;
    R(3) = R(1) + 80;
    R(0) = gm_u8(R(4) + 255);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + R(0));
    R(11) = R(1) + 224;
}

/* 0x80078EB0: not read further: calls fn_80078D00, fn_80078860 */
static void bg_78eb0(GM_CTX) {
    I2_FN(0x80078EB0u);
    NV_R(31, R(3));
    BL(0x80078EC8u, hle_fn_80078D00);
    R(3) = R(31);
    BL(0x80078ED0u, hle_fn_80078860);
}

/* 0x80078EF0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80078D00 */
static void bg_78ef0(GM_CTX) {
    I2_FN(0x80078EF0u);
    R(4) = R(3) + 0x90000u;
    R(5) = GM_HA(D_802EF6D0);
    { uint32_t ea_ = D_802EF6D0; R(21) = ld32(base, ea_); R(5) = ea_; }
    R(12) = GM_HA(D_802EF6D0);
    { uint32_t ea_ = D_802EF700; R(11) = ld32(base, ea_); R(12) = ea_; }
    NV_R(20, gm_u8(R(4) + 254));
    NV_R(22, gm_u32(D_802EF6D0_4));
    NV_R(23, gm_u32(D_802EF6D0_8));
    cr_cmp_u(ctx, 0, R(20), 0x1u);
    NV_R(24, gm_u32(D_802EF6D0_C));
    NV_R(25, gm_u32(D_802EF6D0_10));
    NV_R(26, gm_u32(D_802EF6D0_14));
    NV_R(27, gm_u32(D_802EF6D0_18));
    NV_R(28, gm_u32(D_802EF6D0_1C));
    NV_R(29, gm_u32(D_802EF6D0_20));
    NV_R(30, gm_u32(D_802EF6D0_24));
    NV_R(31, gm_u32(D_802EF6D0_28));
    R(10) = gm_u32(D_802EF700_4);
    R(9) = gm_u32(D_802EF700_8);
    R(8) = gm_u32(D_802EF700_C);
    R(7) = gm_u32(D_802EF700_10);
    R(6) = gm_u32(D_802EF700_14);
    R(5) = gm_u32(D_802EF700_18);
    R(0) = gm_u32(D_802EF700_1C);
    gm_set_u32(R(1) + 40, R(21));
    gm_set_u32(R(1) + 44, R(22));
    gm_set_u32(R(1) + 48, R(23));
    gm_set_u32(R(1) + 52, R(24));
    gm_set_u32(R(1) + 56, R(25));
    gm_set_u32(R(1) + 60, R(26));
    gm_set_u32(R(1) + 64, R(27));
    gm_set_u32(R(1) + 68, R(28));
    gm_set_u32(R(1) + 72, R(29));
    gm_set_u32(R(1) + 76, R(30));
    gm_set_u32(R(1) + 80, R(31));
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = R(20) + 250;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPU(R(20), 0x2u) == 0) {
                R(0) = gm_u8(R(4) + 255);
                R(3) = R(1) + 8;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(3) + R(0));
            } else {
                BL(0x80079000u, hle_fn_80078D00);
            }
            R(11) = R(1) + 144;
            return;
        }
    }
    R(4) = R(3) + 0x90000u;
    R(3) = R(1) + 40;
    R(0) = gm_u8(R(4) + 255);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + R(0));
    R(11) = R(1) + 144;
}

/* 0x80079020: not read further: calls fn_80078EF0, fn_80078860 */
static void bg_79020(GM_CTX) {
    I2_FN(0x80079020u);
    NV_R(31, R(3));
    BL(0x80079038u, hle_fn_80078EF0);
    R(3) = R(31);
    BL(0x80079040u, hle_fn_80078860);
}

/* 0x80079060: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80078D00; uses
 * GlobalScreenWidth, GlobalScreenHeight */
static void bg_79060(GM_CTX) {
    I2_FN(0x80079060u);
    R(4) = R(3) + 0x90000u;
    R(5) = GM_HA(D_802EF720);
    { uint32_t ea_ = D_802EF720; R(20) = ld32(base, ea_); R(5) = ea_; }
    R(12) = GM_HA(D_802EF720);
    { uint32_t ea_ = D_802EF750; R(11) = ld32(base, ea_); R(12) = ea_; }
    NV_R(31, R(3));
    NV_R(19, gm_u8(R(4) + 254));
    NV_R(21, gm_u32(D_802EF720_4));
    NV_R(22, gm_u32(D_802EF720_8));
    cr_cmp_u(ctx, 0, R(19), 0x1u);
    NV_R(23, gm_u32(D_802EF720_C));
    NV_R(24, gm_u32(D_802EF720_10));
    NV_R(25, gm_u32(D_802EF720_14));
    NV_R(26, gm_u32(D_802EF720_18));
    NV_R(27, gm_u32(D_802EF720_1C));
    NV_R(28, gm_u32(D_802EF720_20));
    NV_R(29, gm_u32(D_802EF720_24));
    NV_R(30, gm_u32(D_802EF720_28));
    R(10) = gm_u32(D_802EF750_4);
    R(9) = gm_u32(D_802EF750_8);
    R(8) = gm_u32(D_802EF750_C);
    R(7) = gm_u32(D_802EF750_10);
    R(6) = gm_u32(D_802EF750_14);
    R(5) = gm_u32(D_802EF750_18);
    R(0) = gm_u32(D_802EF750_1C);
    gm_set_u32(R(1) + 40, R(20));
    gm_set_u32(R(1) + 44, R(21));
    gm_set_u32(R(1) + 48, R(22));
    gm_set_u32(R(1) + 52, R(23));
    gm_set_u32(R(1) + 56, R(24));
    gm_set_u32(R(1) + 60, R(25));
    gm_set_u32(R(1) + 64, R(26));
    gm_set_u32(R(1) + 68, R(27));
    gm_set_u32(R(1) + 72, R(28));
    gm_set_u32(R(1) + 76, R(29));
    gm_set_u32(R(1) + 80, R(30));
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(0));
    int go1 = 0;
    if (!CR_BIT(ctx, 1)) {
        go1 = 1;
    } else {
        R(0) = R(19) + 250;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) <= 0) {
            go1 = 1;
        } else {
            if (CMPU(R(19), 0x2u) == 0) {
                R(0) = gm_u8(R(4) + 255);
                R(3) = R(1) + 8;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(3) + R(0));
            } else {
                BL(0x80079174u, hle_fn_80078D00);
            }
        }
    }
    if (go1) {
        R(4) = R(3) + 0x90000u;
        R(3) = R(1) + 40;
        R(0) = gm_u8(R(4) + 255);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(3) + R(0));
    }
    LFS(2, GLOBALSCREENWIDTH);
    R(3) = R(31) + 0x90000u;
    LFS(3, R(3) - 352);
    FS(0, F(1) * F(2));
    cr_fcmp(ctx, 0, F(0), F(3));
    if (CR_BIT(ctx, 1)) FS(1, F(3) / F(2));
    LFS(2, GLOBALSCREENHEIGHT);
    R(3) = R(31) + 0x90000u;
    LFS(3, R(3) - 348);
    FS(0, F(1) * F(2));
    cr_fcmp(ctx, 0, F(0), F(3));
    if (CR_BIT(ctx, 1)) FS(1, F(3) / F(2));
    R(11) = R(1) + 144;
}

/* 0x800791D0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80079060,
 * fn_80078860; uses GlobalScreenWidth, GlobalScreenHeight */
static void bg_791d0(GM_CTX) {
    I2_FN(0x800791D0u);
    NV_R(31, R(3));
    BL(0x800791E8u, hle_fn_80079060);
    R(3) = R(31);
    BL(0x800791F0u, hle_fn_80078860);
    LFS(2, GLOBALSCREENWIDTH);
    R(3) = R(31) + 0x90000u;
    LFS(3, R(3) - 352);
    FS(0, F(1) * F(2));
    cr_fcmp(ctx, 0, F(0), F(3));
    if (CR_BIT(ctx, 1)) FS(1, F(3) / F(2));
    LFS(2, GLOBALSCREENHEIGHT);
    R(3) = R(31) + 0x90000u;
    LFS(3, R(3) - 348);
    FS(0, F(1) * F(2));
    cr_fcmp(ctx, 0, F(0), F(3));
    if (CR_BIT(ctx, 1)) FS(1, F(3) / F(2));
    { uint32_t ea_ = (uint32_t)(D_1); ctx->f[0].u = ld64(base, ea_); }
    R(3) = R(31) + 0x90000u;
    F(0) = F(0) / F(1);
    F(0) = frsp(F(0));
    STFS(R(3) + 40, 0);
}

/* 0x80079250: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_79250(GM_CTX) {
    I2_FN(0x80079250u);
    R(4) = R(3) + 0x90000u;
    R(5) = GM_HA(D_802EF770);
    { uint32_t ea_ = D_802EF770; R(21) = ld32(base, ea_); R(5) = ea_; }
    R(12) = GM_HA(D_802EF770);
    { uint32_t ea_ = D_802EF7A0; R(11) = ld32(base, ea_); R(12) = ea_; }
    NV_R(20, gm_u8(R(4) + 254));
    NV_R(22, gm_u32(D_802EF770_4));
    NV_R(23, gm_u32(D_802EF770_8));
    cr_cmp_u(ctx, 0, R(20), 0x1u);
    NV_R(24, gm_u32(D_802EF770_C));
    NV_R(25, gm_u32(D_802EF770_10));
    NV_R(26, gm_u32(D_802EF770_14));
    NV_R(27, gm_u32(D_802EF770_18));
    NV_R(28, gm_u32(D_802EF770_1C));
    NV_R(29, gm_u32(D_802EF770_20));
    NV_R(30, gm_u32(D_802EF770_24));
    NV_R(31, gm_u32(D_802EF770_28));
    R(10) = gm_u32(D_802EF7A0_4);
    R(9) = gm_u32(D_802EF7A0_8);
    R(8) = gm_u32(D_802EF7A0_C);
    R(7) = gm_u32(D_802EF7A0_10);
    R(6) = gm_u32(D_802EF7A0_14);
    R(5) = gm_u32(D_802EF7A0_18);
    R(0) = gm_u32(D_802EF7A0_1C);
    LFS(1, F_0_BD10);
    gm_set_u32(R(1) + 40, R(21));
    gm_set_u32(R(1) + 44, R(22));
    gm_set_u32(R(1) + 48, R(23));
    gm_set_u32(R(1) + 52, R(24));
    gm_set_u32(R(1) + 56, R(25));
    gm_set_u32(R(1) + 60, R(26));
    gm_set_u32(R(1) + 64, R(27));
    gm_set_u32(R(1) + 68, R(28));
    gm_set_u32(R(1) + 72, R(29));
    gm_set_u32(R(1) + 76, R(30));
    gm_set_u32(R(1) + 80, R(31));
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = R(20) + 250;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPU(R(20), 0x2u) == 0) {
                R(0) = gm_u8(R(4) + 255);
                R(3) = R(1) + 8;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(3) + R(0));
            }
            R(11) = R(1) + 144;
            return;
        }
    }
    R(4) = R(3) + 0x90000u;
    R(3) = R(1) + 40;
    R(0) = gm_u8(R(4) + 255);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + R(0));
    R(11) = R(1) + 144;
}

/* 0x80079380: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_79380(GM_CTX) {
    I2_FN(0x80079380u);
    R(4) = R(3) + 0x90000u;
    R(5) = GM_HA(D_802EF7C0);
    { uint32_t ea_ = D_802EF7C0; R(21) = ld32(base, ea_); R(5) = ea_; }
    R(12) = GM_HA(D_802EF7C0);
    { uint32_t ea_ = D_802EF7F0; R(11) = ld32(base, ea_); R(12) = ea_; }
    NV_R(20, gm_u8(R(4) + 254));
    NV_R(22, gm_u32(D_802EF7C0_4));
    NV_R(23, gm_u32(D_802EF7C0_8));
    cr_cmp_u(ctx, 0, R(20), 0x1u);
    NV_R(24, gm_u32(D_802EF7C0_C));
    NV_R(25, gm_u32(D_802EF7C0_10));
    NV_R(26, gm_u32(D_802EF7C0_14));
    NV_R(27, gm_u32(D_802EF7C0_18));
    NV_R(28, gm_u32(D_802EF7C0_1C));
    NV_R(29, gm_u32(D_802EF7C0_20));
    NV_R(30, gm_u32(D_802EF7C0_24));
    NV_R(31, gm_u32(D_802EF7C0_28));
    R(10) = gm_u32(D_802EF7F0_4);
    R(9) = gm_u32(D_802EF7F0_8);
    R(8) = gm_u32(D_802EF7F0_C);
    R(7) = gm_u32(D_802EF7F0_10);
    R(6) = gm_u32(D_802EF7F0_14);
    R(5) = gm_u32(D_802EF7F0_18);
    R(0) = gm_u32(D_802EF7F0_1C);
    LFS(1, F_0_BD10);
    gm_set_u32(R(1) + 40, R(21));
    gm_set_u32(R(1) + 44, R(22));
    gm_set_u32(R(1) + 48, R(23));
    gm_set_u32(R(1) + 52, R(24));
    gm_set_u32(R(1) + 56, R(25));
    gm_set_u32(R(1) + 60, R(26));
    gm_set_u32(R(1) + 64, R(27));
    gm_set_u32(R(1) + 68, R(28));
    gm_set_u32(R(1) + 72, R(29));
    gm_set_u32(R(1) + 76, R(30));
    gm_set_u32(R(1) + 80, R(31));
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = R(20) + 250;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPU(R(20), 0x2u) == 0) {
                R(0) = gm_u8(R(4) + 255);
                R(3) = R(1) + 8;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(3) + R(0));
            }
            R(11) = R(1) + 144;
            return;
        }
    }
    R(4) = R(3) + 0x90000u;
    R(3) = R(1) + 40;
    R(0) = gm_u8(R(4) + 255);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + R(0));
    R(11) = R(1) + 144;
}

/* 0x800794B0: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_794b0(GM_CTX) {
    I2_FN(0x800794B0u);
    R(4) = R(3) + 0x90000u;
    R(5) = GM_HA(D_802EF810);
    { uint32_t ea_ = D_802EF810; R(21) = ld32(base, ea_); R(5) = ea_; }
    R(12) = GM_HA(D_802EF810);
    { uint32_t ea_ = D_802EF840; R(11) = ld32(base, ea_); R(12) = ea_; }
    NV_R(20, gm_u8(R(4) + 254));
    NV_R(22, gm_u32(D_802EF810_4));
    NV_R(23, gm_u32(D_802EF810_8));
    cr_cmp_u(ctx, 0, R(20), 0x1u);
    NV_R(24, gm_u32(D_802EF810_C));
    NV_R(25, gm_u32(D_802EF810_10));
    NV_R(26, gm_u32(D_802EF810_14));
    NV_R(27, gm_u32(D_802EF810_18));
    NV_R(28, gm_u32(D_802EF810_1C));
    NV_R(29, gm_u32(D_802EF810_20));
    NV_R(30, gm_u32(D_802EF810_24));
    NV_R(31, gm_u32(D_802EF810_28));
    R(10) = gm_u32(D_802EF840_4);
    R(9) = gm_u32(D_802EF840_8);
    R(8) = gm_u32(D_802EF840_C);
    R(7) = gm_u32(D_802EF840_10);
    R(6) = gm_u32(D_802EF840_14);
    R(5) = gm_u32(D_802EF840_18);
    R(0) = gm_u32(D_802EF840_1C);
    LFS(1, F_0_BD10);
    gm_set_u32(R(1) + 40, R(21));
    gm_set_u32(R(1) + 44, R(22));
    gm_set_u32(R(1) + 48, R(23));
    gm_set_u32(R(1) + 52, R(24));
    gm_set_u32(R(1) + 56, R(25));
    gm_set_u32(R(1) + 60, R(26));
    gm_set_u32(R(1) + 64, R(27));
    gm_set_u32(R(1) + 68, R(28));
    gm_set_u32(R(1) + 72, R(29));
    gm_set_u32(R(1) + 76, R(30));
    gm_set_u32(R(1) + 80, R(31));
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = R(20) + 250;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPU(R(20), 0x2u) == 0) {
                R(0) = gm_u8(R(4) + 255);
                R(3) = R(1) + 8;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(3) + R(0));
            }
            R(11) = R(1) + 144;
            return;
        }
    }
    R(4) = R(3) + 0x90000u;
    R(3) = R(1) + 40;
    R(0) = gm_u8(R(4) + 255);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + R(0));
    R(11) = R(1) + 144;
}

/* 0x800795E0: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_795e0(GM_CTX) {
    I2_FN(0x800795E0u);
    R(4) = R(3) + 0x90000u;
    R(5) = GM_HA(D_802EF860);
    { uint32_t ea_ = D_802EF860; R(21) = ld32(base, ea_); R(5) = ea_; }
    R(12) = GM_HA(D_802EF860);
    { uint32_t ea_ = D_802EF890; R(11) = ld32(base, ea_); R(12) = ea_; }
    NV_R(20, gm_u8(R(4) + 254));
    NV_R(22, gm_u32(D_802EF860_4));
    NV_R(23, gm_u32(D_802EF860_8));
    cr_cmp_u(ctx, 0, R(20), 0x1u);
    NV_R(24, gm_u32(D_802EF860_C));
    NV_R(25, gm_u32(D_802EF860_10));
    NV_R(26, gm_u32(D_802EF860_14));
    NV_R(27, gm_u32(D_802EF860_18));
    NV_R(28, gm_u32(D_802EF860_1C));
    NV_R(29, gm_u32(D_802EF860_20));
    NV_R(30, gm_u32(D_802EF860_24));
    NV_R(31, gm_u32(D_802EF860_28));
    R(10) = gm_u32(D_802EF890_4);
    R(9) = gm_u32(D_802EF890_8);
    R(8) = gm_u32(D_802EF890_C);
    R(7) = gm_u32(D_802EF890_10);
    R(6) = gm_u32(D_802EF890_14);
    R(5) = gm_u32(D_802EF890_18);
    R(0) = gm_u32(D_802EF890_1C);
    LFS(1, F_0_BD10);
    gm_set_u32(R(1) + 40, R(21));
    gm_set_u32(R(1) + 44, R(22));
    gm_set_u32(R(1) + 48, R(23));
    gm_set_u32(R(1) + 52, R(24));
    gm_set_u32(R(1) + 56, R(25));
    gm_set_u32(R(1) + 60, R(26));
    gm_set_u32(R(1) + 64, R(27));
    gm_set_u32(R(1) + 68, R(28));
    gm_set_u32(R(1) + 72, R(29));
    gm_set_u32(R(1) + 76, R(30));
    gm_set_u32(R(1) + 80, R(31));
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = R(20) + 250;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPU(R(20), 0x2u) == 0) {
                R(0) = gm_u8(R(4) + 255);
                R(3) = R(1) + 8;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(3) + R(0));
            }
            R(11) = R(1) + 144;
            return;
        }
    }
    R(4) = R(3) + 0x90000u;
    R(3) = R(1) + 40;
    R(0) = gm_u8(R(4) + 255);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + R(0));
    R(11) = R(1) + 144;
}

/* 0x80079710: not read further: calls daPyMng_c::getPlayer, fn_80077B00, fn_80079780, fn_800799E0,
 * fn_80079AA0; uses daPyMng_c::mCtrlPlrNo */
static void bg_79710(GM_CTX) {
    I2_FN(0x80079710u);
    NV_R(30, R(3));
    R(3) = gm_u32(DAPYMNG_C_MCTRLPLRNO);
    BL(0x80079730u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80079744u, hle_fn_80077B00);
        R(3) = R(30);
        BL(0x8007974Cu, hle_fn_80079780);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80079758u, hle_fn_800799E0);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80079764u, hle_fn_80079AA0);
    }
}

/* 0x80079780: not read further: dBg_c (its fields past 0x90000, by use); calls fn_800785E0,
 * fn_8008E310, fn_8015F140; uses dScStage_c::m_instance, dCd_c::m_instance */
static void bg_79780(GM_CTX) {
    I2_FN(0x80079780u);
    R(6) = 0x43300000u;
    NV_R(30, R(3));
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(5) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 4622);
    gm_set_u32(R(1) + 8, R(6));
    R(0) = (int32_t)R(0) * 944;
    gm_set_u32(R(1) + 16, R(6));
    NV_R(31, R(5) + R(0));
    R(0) = gm_u32(R(31) + 44);
    if (CMPS(R(0), 0) == 0) NV_R(31, 0);
    R(4) = R(3) + 0x90000u;
    LFS(0, F_0_BD10);
    LFS(1, R(4) + 12);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) LFS(1, F_1);
    LFS(0, F_32);
    R(4) = R(3) + 0x90000u;
    LFS(31, F_80);
    R(3) = R(30);
    FS(0, F(0) / F(1));
    LFS(30, F_72);
    STFS(R(4) - 436, 0);
    STFS(R(4) - 432, 0);
    BL(0x80079818u, hle_fn_800785E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    int go1 = 0;
    if (!CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        R(3) = R(30) + 0x90000u;
        R(0) = gm_u8(R(3) + 36);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int go2 = 0;
        if (CR_BIT(ctx, 2)) {
            go2 = 1;
        } else {
            R(0) = gm_u8(R(3) + 198);
            if (CMPS(R(0), 0) == 0) {
                go1 = 1;
            } else {
                go2 = 1;
            }
        }
        if (go2) {
            LFS(31, F_88);
            R(3) = R(30) + 0x90000u;
            R(4) = gm_u8(R(3) + 257);
            R(3) = R(31);
            FMR(30, 31);
            BL(0x80079854u, hle_fn_8008E310);
            R(0) = gm_u32(R(3) + 8);
            R(4) = R(30) + 0x90000u;
            { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
            R(3) = R(31);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(0));
            R(4) = gm_u8(R(4) + 257);
            { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
            FS(0, F(0) - F(1));
            FS(31, F(31) + F(0));
            BL(0x80079880u, hle_fn_8008E310);
            R(0) = gm_u32(R(3) + 12);
            { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 20, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
            FS(0, F(0) - F(1));
            FS(30, F(30) - F(0));
        }
    }
    if (go1) {
        R(4) = R(30) + 0x90000u;
        R(3) = R(31);
        R(4) = gm_u8(R(4) + 257);
        BL(0x800798B0u, hle_fn_8008E310);
        R(0) = gm_u32(R(3) + 0);
        R(4) = R(30) + 0x90000u;
        { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(31);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 12, R(0));
        R(4) = gm_u8(R(4) + 257);
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(31, F(31) + F(0));
        BL(0x800798DCu, hle_fn_8008E310);
        R(0) = gm_u32(R(3) + 4);
        { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 20, R(0));
        { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(30, F(30) - F(0));
    }
    R(3) = R(30) + 0x90000u;
    R(0) = gm_u8(R(3) + 36);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 198);
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u8(R(3) + 257);
            R(3) = R(31);
            BL(0x80079920u, hle_fn_8008E310);
            R(0) = gm_u16(R(3) + 20);
            R(4) = R(30) + 0x90000u;
            { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
            R(3) = R(31);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(0));
            R(4) = gm_u8(R(4) + 257);
            { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
            FS(0, F(0) - F(1));
            FS(31, F(31) + F(0));
            BL(0x8007994Cu, hle_fn_8008E310);
            R(0) = gm_u16(R(3) + 22);
            { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 20, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
            FS(0, F(0) - F(1));
            FS(30, F(30) - F(0));
        }
    }
    R(3) = R(30) + 0x90000u;
    LFS(2, F_0_1);
    LFS(0, R(3) - 416);
    R(3) = R(3) - 428;
    LFS(3, F_10);
    FS(31, F(31) + F(0));
    LFS(4, F_0_001);
    FS(30, F(30) - F(0));
    FMR(1, 31);
    BL(0x80079990u, hle_fn_8015F140);
    FMR(1, 30);
    R(3) = R(30) + 0x90000u;
    LFS(2, F_0_1);
    R(3) = R(3) - 424;
    LFS(3, F_10);
    LFS(4, F_0_001);
    BL(0x800799ACu, hle_fn_8015F140);
}

/* 0x800799E0: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_799e0(GM_CTX) {
    LFS(2, R(4) + 196);
    R(4) = R(3) + 0x90000u;
    LFS(1, F_0_333);
    LFS(0, F_0_BD10);
    FS(3, F(1) * F(2));
    LFS(2, R(4) - 488);
    cr_fcmp(ctx, 0, F(0), F(3));
    if (!CR_BIT(ctx, 2)) {
        FS(4, F(3) - F(2));
        LFS(1, F_0_04);
        cr_fcmp(ctx, 0, F(4), F(1));
        if (!CR_BIT(ctx, 1)) {
            LFS(0, F_M0_04);
            cr_fcmp(ctx, 0, F(4), F(0));
            if (CR_BIT(ctx, 0)) FS(3, F(2) - F(1));
        } else {
            FS(3, F(1) + F(2));
        }
        LFS(0, F_1_6);
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(0, F_M1_6);
            cr_fcmp(ctx, 0, F(3), F(0));
            if (CR_BIT(ctx, 0)) FMR(3, 0);
        } else {
            FMR(3, 0);
        }
        R(4) = R(3) + 0x90000u;
        LFS(4, R(4) - 444);
        LFS(0, R(4) - 436);
        FS(2, F(4) + F(3));
        STFS(R(4) - 444, 2);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(0, R(4) - 432);
            ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(2), F(1));
            if (CR_BIT(ctx, 0)) {
                F(0) = frsp(F(1));
                STFS(R(4) - 444, 1);
                FS(3, F(0) - F(4));
            }
        } else {
            FS(3, F(0) - F(4));
            STFS(R(4) - 444, 0);
        }
        R(3) = R(3) + 0x90000u;
        STFS(R(3) - 488, 3);
    }
}

/* 0x80079AA0: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_79aa0(GM_CTX) {
    R(5) = R(3) + 0x90000u;
    LFS(3, R(4) + 5424);
    LFS(0, R(5) + 96);
    LFS(2, R(5) - 388);
    FS(4, F(3) - F(0));
    LFS(1, F_0_5);
    LFS(0, F_0_BD10);
    FS(3, F(1) * F(2));
    LFS(2, R(5) - 428);
    LFS(1, R(5) - 424);
    cr_fcmp(ctx, 0, F(4), F(0));
    FS(2, F(3) - F(2));
    FS(3, F(3) - F(1));
    if (!CR_BIT(ctx, 1)) {
        if (!CR_BIT(ctx, 0)) {
            LFS(0, R(5) - 440);
            cr_fcmp(ctx, 0, F(0), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) STFS(R(5) - 440, 2);
            R(3) = R(3) + 0x90000u;
            ctx->f[0].u = ctx->f[3].u ^ 0x8000000000000000ull;
            LFS(1, R(3) - 440);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) STFS(R(3) - 440, 0);
        } else {
            LFS(1, R(5) - 440);
            ctx->f[0].u = ctx->f[3].u ^ 0x8000000000000000ull;
            FS(1, F(1) + F(4));
            STFS(R(5) - 440, 1);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) STFS(R(5) - 440, 0);
        }
    } else {
        LFS(0, R(5) - 440);
        FS(0, F(0) + F(4));
        STFS(R(5) - 440, 0);
        cr_fcmp(ctx, 0, F(0), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) STFS(R(5) - 440, 2);
    }
}

/* 0x80079B60: not read further: dBg_c (its fields past 0x90000, by use); uses
 * dBgParameter_c::ms_Instance_p, dScStage_c::m_instance */
static void bg_79b60(GM_CTX) {
    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(3) = R(3) + 0x90000u;
    R(6) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(4) = 0;
    LFS(0, F_0_BD10);
    R(0) = 1;
    gm_set_u8(R(3) + 198, R(4));
    LFS(1, R(5) + 56);
    STFS(R(3) + 172, 1);
    LFS(1, R(5) + 60);
    STFS(R(3) + 176, 1);
    STFS(R(3) + 184, 0);
    STFS(R(3) + 188, 0);
    gm_set_u8(R(3) + 192, R(4));
    gm_set_u8(R(3) + 193, R(4));
    gm_set_u8(R(3) + 194, R(4));
    gm_set_u8(R(3) + 195, R(4));
    gm_set_u8(R(3) + 196, R(4));
    gm_set_u8(R(3) + 197, R(4));
    gm_set_u32(R(3) + 236, R(4));
    gm_set_u32(R(3) + 240, R(4));
    STFS(R(3) + 244, 0);
    gm_set_u8(R(3) + 252, R(4));
    gm_set_u8(R(3) + 253, R(0));
    R(0) = gm_u8(R(6) + 4620);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u8(R(6) + 4621);
        if (CMPU(R(0), 0x17u) == 0) {
            R(0) = gm_u8(R(6) + 4622);
            if (CMPS(R(0), 0) == 0) {
                LFS(0, F_0_6);
                STFS(R(3) + 184, 0);
            }
        }
    }
}

/* 0x80079BF0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_8015F140,
 * fn_80078EB0; uses dBgParameter_c::ms_Instance_p, TimeStopFlag, GlobalScreenWidth,
 * GlobalScreenHeight, dBg_c::m_bg_p */
static void bg_79bf0(GM_CTX) {
    I2_FN(0x80079BF0u);
    LFS(4, F_1);
    R(4) = R(3) + 0x90000u;
    LFS(3, F_0_BD10);
    LFS(31, F_6000);
    NV_R(31, R(3));
    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 2504);
    LFS(0, R(5) + 68);
    LFS(1, R(5) + 56);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(4) - 344, 1);
    LFS(1, R(4) + 60);
    LFS(2, R(4) + 172);
    FS(6, F(0) + F(1));
    LFS(1, R(4) + 176);
    LFS(0, R(4) + 180);
    LFS(5, R(5) + 60);
    STFS(R(1) + 20, 4);
    STFS(R(1) + 24, 3);
    STFS(R(1) + 8, 2);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 0);
    STFS(R(4) - 340, 5);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 3) == 0) {
                LFS(1, R(5) + 56);
                LFS(0, F_5420);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, R(4) - 352);
                    FS(0, F(2) - F(0));
                    STFS(R(1) + 8, 0);
                }
            }
        } else {
            LFS(1, R(5) + 56);
            LFS(0, F_3790);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(4) - 352);
                FS(0, F(2) - F(0));
                STFS(R(1) + 8, 0);
            }
        }
    } else {
        LFS(1, R(5) + 56);
        LFS(0, F_2290);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(4) - 352);
            FS(0, F(2) - F(0));
            STFS(R(1) + 8, 0);
        }
    }
    LFS(2, R(5) + 56);
    { uint32_t ea_ = (uint32_t)(D_675); ctx->f[0].u = ld64(base, ea_); }
    STFS(R(1) + 12, 6);
    cr_fcmp(ctx, 0, F(2), F(0));
    LFS(1, F_0_6);
    int go1 = 0;
    if (!CR_BIT(ctx, 1)) {
        go1 = 1;
    } else {
        { uint32_t ea_ = (uint32_t)(D_1100); ctx->f[0].u = ld64(base, ea_); }
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, F_4_8);
        } else {
            go1 = 1;
        }
    }
    if (go1) {
        LFS(2, R(5) + 56);
        { uint32_t ea_ = (uint32_t)(D_2280); ctx->f[0].u = ld64(base, ea_); }
        cr_fcmp(ctx, 0, F(2), F(0));
        int go2 = 0;
        if (!CR_BIT(ctx, 1)) {
            go2 = 1;
        } else {
            { uint32_t ea_ = (uint32_t)(D_2700); ctx->f[0].u = ld64(base, ea_); }
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, F_4_8);
            } else {
                go2 = 1;
            }
        }
        if (go2) {
            LFS(2, R(5) + 56);
            { uint32_t ea_ = (uint32_t)(D_3820); ctx->f[0].u = ld64(base, ea_); }
            cr_fcmp(ctx, 0, F(2), F(0));
            int go3 = 0;
            if (!CR_BIT(ctx, 1)) {
                go3 = 1;
            } else {
                { uint32_t ea_ = (uint32_t)(D_4300); ctx->f[0].u = ld64(base, ea_); }
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, F_4_8);
                } else {
                    go3 = 1;
                }
            }
            if (go3) {
                LFS(2, R(5) + 56);
                { uint32_t ea_ = (uint32_t)(D_5420); ctx->f[0].u = ld64(base, ea_); }
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 1)) {
                    { uint32_t ea_ = (uint32_t)(D_5900); ctx->f[0].u = ld64(base, ea_); }
                    cr_fcmp(ctx, 0, F(2), F(0));
                    if (CR_BIT(ctx, 0)) LFS(1, F_4_8);
                }
            }
        }
    }
    R(0) = gm_u8(TIMESTOPFLAG);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_0_6);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(2, F_0_01);
            R(3) = R(3) + 0x90000u;
            LFS(4, F_0_0001);
            R(3) = R(3) + 184;
            FMR(3, 2);
            BL(0x80079DA8u, hle_fn_8015F140);
        } else {
            R(3) = R(3) + 0x90000u;
            LFS(2, F_0_02);
            LFS(3, F_0_03);
            R(3) = R(3) + 184;
            LFS(4, F_0_001);
            BL(0x80079D8Cu, hle_fn_8015F140);
        }
        R(3) = R(31) + 0x90000u;
        LFS(0, F_0_BD10);
        LFS(3, R(1) + 20);
        LFS(2, R(3) + 184);
        LFS(1, R(1) + 24);
        FS(4, F(3) * F(2));
        LFS(3, R(1) + 8);
        FS(2, F(1) * F(2));
        LFS(1, R(1) + 12);
        STFS(R(1) + 16, 0);
        FS(3, F(3) + F(4));
        FS(0, F(1) + F(2));
        STFS(R(1) + 8, 3);
        STFS(R(1) + 12, 0);
    }
    LFS(0, R(1) + 8);
    cr_fcmp(ctx, 0, F(0), F(31));
    if (CR_BIT(ctx, 1)) STFS(R(1) + 8, 31);
    R(3) = R(31) + 0x90000u;
    LFS(2, R(1) + 8);
    LFS(1, R(1) + 12);
    LFS(0, R(1) + 16);
    LFS(3, R(1) + 8);
    LFS(4, R(1) + 12);
    STFS(R(3) + 172, 2);
    STFS(R(3) + 176, 1);
    STFS(R(3) + 180, 0);
    STFS(R(3) - 376, 3);
    STFS(R(3) - 372, 4);
    LFS(31, GLOBALSCREENWIDTH);
    LFS(30, GLOBALSCREENHEIGHT);
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x80079E2Cu, hle_fn_80078EB0);
    LFS(2, F_1);
    R(3) = R(31) + 0x90000u;
    FS(0, F(2) / F(1));
    STFS(R(3) + 12, 0);
    FS(0, F(2) / F(0));
    FS(1, F(31) * F(0));
    FS(0, F(30) * F(0));
    STFS(R(3) - 392, 1);
    STFS(R(3) - 388, 0);
}

/* 0x80079E80: not read further: dBg_c (its fields past 0x90000, by use); calls GetRail,
 * dBg_c::getLeftLimit, dBg_c::getRightLimit, fn_80079BF0, fn_80170980,
 * sqrt__Q23EGG7Math_f_Ff_802BE470, fn_801611C0, fn_8015F200 ...; uses
 * dBgParameter_c::ms_Instance_p, dScStage_c::m_instance, dCd_c::m_instance, TimeStopFlag,
 * GlobalScreenWidth, GlobalScreenHeight ... */
static void bg_79e80(GM_CTX) {
    I2_FN(0x80079E80u);
    NV_R(30, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    R(0) = 0x43300000u;
    R(4) = R(3) + 0x90000u;
    NV_R(26, R(3));
    gm_set_u32(R(1) + 128, R(0));
    LFS(25, R(30) + 64);
    gm_set_u32(R(1) + 136, R(0));
    LFS(26, R(30) + 68);
    R(3) = gm_u8(R(4) + 192);
    BL(0x80079EF4u, hle_GetRail);
    NV_R(29, gm_u32(DSCSTAGE_C_M_INSTANCE));
    NV_R(31, R(3));
    R(3) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(29) + 4622);
    R(0) = (int32_t)R(0) * 944;
    NV_R(25, R(3) + R(0));
    R(0) = gm_u32(R(25) + 44);
    if (CMPS(R(0), 0) == 0) NV_R(25, 0);
    R(3) = R(26);
    BL(0x80079F28u, hle_getLeftLimit__5dBg_cFv);
    FMR(31, 1);
    R(3) = R(26);
    BL(0x80079F34u, hle_getRightLimit__5dBg_cFv);
    R(3) = R(26) + 0x90000u;
    R(0) = gm_u8(R(29) + 4620);
    LFS(0, R(3) + 60);
    FS(27, F(1) - F(25));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(30, R(3) + 56);
    FS(26, F(26) + F(0));
    NV_R(28, 1);
    NV_R(27, 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 4621);
        if (CMPU(R(0), 0x17u) == 0) {
            R(0) = gm_u8(R(29) + 4622);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(26);
                BL(0x80079F7Cu, hle_fn_80079BF0);
                R(11) = R(1) + 176;
                return;
            }
        }
    }
    R(0) = gm_u8(TIMESTOPFLAG);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(26) + 0x90000u;
        R(0) = gm_u8(R(5) + 252);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(5) + 253);
            R(3) = gm_u16(R(31) + 2);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(4) = gm_u32(R(25) + 60);
            R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
            NV_R(29, R(4) + R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 333;
                { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
                R(4) = 0;
                ctx->ctr = R(0);
                for (;;) {
                    R(0) = gm_u8(R(5) + 121);
                    R(3) = gm_u32(R(5) + 236);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
                        LFS(2, R(5) + 172);
                        R(0) = (uint32_t)(int16_t)gm_u16(R(29) + R(0));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(R(1) + 132, R(0));
                        { uint32_t ea_ = (uint32_t)(R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(1));
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (!CR_BIT(ctx, 1)) break;
                        R(0) = R(3) + 1;
                        gm_set_u32(R(5) + 236, R(0));
                    }
                    R(0) = gm_u8(R(5) + 121);
                    R(3) = gm_u32(R(5) + 236);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
                        LFS(2, R(5) + 172);
                        R(0) = (uint32_t)(int16_t)gm_u16(R(29) + R(0));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(R(1) + 132, R(0));
                        { uint32_t ea_ = (uint32_t)(R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(1));
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (!CR_BIT(ctx, 1)) break;
                        R(0) = R(3) + 1;
                        gm_set_u32(R(5) + 236, R(0));
                    }
                    R(0) = gm_u8(R(5) + 121);
                    R(3) = gm_u32(R(5) + 236);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
                        LFS(2, R(5) + 172);
                        R(0) = (uint32_t)(int16_t)gm_u16(R(29) + R(0));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(R(1) + 132, R(0));
                        { uint32_t ea_ = (uint32_t)(R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(1));
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (!CR_BIT(ctx, 1)) break;
                        R(0) = R(3) + 1;
                        gm_set_u32(R(5) + 236, R(0));
                    }
                    R(4) = R(4) + 2;
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
            R(3) = R(26) + 0x90000u;
            LFS(3, F_0_BD10);
            R(0) = gm_u32(R(3) + 240);
            R(4) = 0;
            LFS(4, R(3) + 172);
            LFS(1, R(3) + 176);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 999);
            gm_set_u8(R(3) + 253, R(4));
            R(4) = gm_u32(R(3) + 236);
            STFS(R(1) + 116, 4);
            STFS(R(1) + 120, 1);
            STFS(R(1) + 124, 3);
            if (CR_BIT(ctx, 0)) {
                NV_R(25, rotl32(R(4), 4) & 0xFFFFFFF0u);
                { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[2].u = ld64(base, ea_); }
                R(0) = (uint32_t)(int16_t)gm_u16(R(29) + R(25));
                R(3) = R(29) + R(25);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 140, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                STFS(R(1) + 104, 0);
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 2);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 132, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                STFS(R(1) + 112, 3);
                FS(0, F(0) - F(2));
                ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                STFS(R(1) + 108, 0);
                if (!CR_BIT(ctx, 1)) {
                    STFS(R(1) + 92, 4);
                    STFS(R(1) + 96, 1);
                    STFS(R(1) + 100, 3);
                } else {
                    R(0) = (uint32_t)(int16_t)gm_u16(R(3) - 14);
                    R(3) = (uint32_t)(int16_t)gm_u16(R(3) - 16);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(R(1) + 132, R(0));
                    R(0) = R(3) ^ 0x80000000u;
                    { uint32_t ea_ = (uint32_t)(R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 140, R(0));
                    FS(0, F(0) - F(2));
                    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[1].u = ld64(base, ea_); }
                    STFS(R(1) + 100, 3);
                    FS(1, F(1) - F(2));
                    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                    STFS(R(1) + 92, 1);
                    STFS(R(1) + 96, 0);
                }
                LFS(1, R(1) + 112);
                R(3) = R(1) + 56;
                LFS(0, R(1) + 100);
                LFS(2, R(1) + 108);
                FS(3, F(1) - F(0));
                LFS(0, R(1) + 96);
                LFS(1, R(1) + 104);
                FS(2, F(2) - F(0));
                LFS(0, R(1) + 92);
                STFS(R(1) + 40, 3);
                FS(0, F(1) - F(0));
                STFS(R(1) + 36, 2);
                STFS(R(1) + 32, 0);
                STFS(R(1) + 56, 0);
                STFS(R(1) + 60, 2);
                STFS(R(1) + 64, 3);
                BL(0x8007A190u, hle_fn_80170980);
                LFS(1, R(1) + 112);
                R(4) = R(29) + R(25);
                LFS(0, R(1) + 124);
                R(3) = R(1) + 80;
                LFS(3, R(1) + 108);
                FS(4, F(1) - F(0));
                LFS(2, R(1) + 120);
                LFS(1, R(1) + 104);
                LFS(0, R(1) + 116);
                FS(2, F(3) - F(2));
                LFS(29, R(4) + 4);
                LFS(28, R(4) + 8);
                FS(0, F(1) - F(0));
                STFS(R(1) + 24, 2);
                STFS(R(1) + 20, 0);
                STFS(R(1) + 28, 4);
                STFS(R(1) + 80, 0);
                STFS(R(1) + 84, 2);
                STFS(R(1) + 88, 4);
                BL(0x8007A1E0u, hle_fn_80170980);
                LFS(1, R(1) + 80);
                LFS(0, R(1) + 88);
                FS(1, F(1) * F(1));
                FS(0, F(0) * F(0));
                FS(1, F(1) + F(0));
                BL(0x8007A1F8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                FMR(2, 1);
                LFS(1, R(1) + 84);
                BL(0x8007A204u, hle_fn_801611C0);
                LFS(1, R(1) + 80);
                NV_R(25, R(3));
                LFS(2, R(1) + 88);
                BL(0x8007A214u, hle_fn_801611C0);
                R(4) = R(26) + 0x90000u;
                NV_R(29, R(3));
                R(0) = gm_u32(R(4) + 240);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                int go1 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    R(0) = gm_u32(R(4) + 236);
                    if (CMPS(R(0), 1) <= 0) {
                        R(4) = R(26) + 0x90000u;
                        gm_set_u16(R(4) + 248, R(25));
                        gm_set_u16(R(4) + 250, R(3));
                    } else {
                        go1 = 1;
                    }
                }
                if (go1) {
                    R(4) = R(26) + 0x90000u;
                    R(0) = gm_u8(R(4) + 193);
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = R(4);
                        R(4) = (uint32_t)(int16_t)R(25);
                        R(5) = 60;
                        R(6) = 250;
                        R(7) = 1;
                        R(3) = R(3) + 248;
                        BL(0x8007A270u, hle_fn_8015F200);
                        R(3) = R(26) + 0x90000u;
                        R(4) = (uint32_t)(int16_t)R(29);
                        R(5) = 60;
                        R(6) = 250;
                        R(7) = 1;
                        R(3) = R(3) + 250;
                        BL(0x8007A28Cu, hle_fn_8015F200);
                    } else {
                        R(4) = R(26) + 0x90000u;
                        gm_set_u16(R(4) + 248, R(25));
                        gm_set_u16(R(4) + 250, R(3));
                    }
                }
                R(3) = R(26) + 0x90000u;
                R(4) = R(1) + 16;
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 248);
                gm_set_u16(R(1) + 16, R(0));
                { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, F_0_00390625);
                FS(1, F(0) * F(1));
                BL(0x8007A2ACu, hle_CosFIdx__Q24nw4r4mathFf);
                R(3) = R(26) + 0x90000u;
                R(4) = R(1) + 14;
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 250);
                FMR(25, 1);
                gm_set_u16(R(1) + 14, R(0));
                { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, F_0_00390625);
                FS(1, F(0) * F(1));
                BL(0x8007A2D0u, hle_SinFIdx__Q24nw4r4mathFf);
                R(3) = R(26) + 0x90000u;
                FS(0, F(25) * F(1));
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 248);
                R(3) = R(1) + 12;
                gm_set_u16(R(1) + 12, R(0));
                STFS(R(1) + 68, 0);
                { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, F_0_00390625);
                FS(1, F(0) * F(1));
                BL(0x8007A2F8u, hle_SinFIdx__Q24nw4r4mathFf);
                R(3) = R(26) + 0x90000u;
                R(4) = R(1) + 10;
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 248);
                gm_set_u16(R(1) + 10, R(0));
                STFS(R(1) + 72, 1);
                { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, F_0_00390625);
                FS(1, F(0) * F(1));
                BL(0x8007A31Cu, hle_CosFIdx__Q24nw4r4mathFf);
                R(3) = R(26) + 0x90000u;
                R(4) = R(1) + 8;
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 250);
                FMR(25, 1);
                gm_set_u16(R(1) + 8, R(0));
                { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, F_0_00390625);
                FS(1, F(0) * F(1));
                BL(0x8007A340u, hle_CosFIdx__Q24nw4r4mathFf);
                FS(0, F(25) * F(1));
                R(3) = R(26) + 0x90000u;
                FMR(1, 29);
                LFS(2, F_1);
                FMR(3, 28);
                STFS(R(1) + 76, 0);
                LFS(4, F_0_0001);
                R(3) = R(3) + 184;
                BL(0x8007A364u, hle_fn_8015F140);
                R(3) = R(26) + 0x90000u;
                LFS(0, F_0_BD10);
                LFS(3, R(1) + 68);
                R(4) = R(1) + 104;
                LFS(2, R(3) + 184);
                LFS(1, R(1) + 72);
                FS(4, F(3) * F(2));
                LFS(3, R(3) + 172);
                FS(2, F(1) * F(2));
                LFS(1, R(3) + 176);
                STFS(R(3) + 180, 0);
                FS(3, F(3) + F(4));
                FS(0, F(1) + F(2));
                STFS(R(3) + 172, 3);
                STFS(R(3) + 176, 0);
                R(3) = R(3) + 172;
                BL(0x8007A3A8u, fn_801C1650);
                BL(0x8007A3ACu, sqrt__Q23EGG7Math_f_Ff_802BE470);
                R(3) = R(26) + 0x90000u;
                R(4) = 0;
                R(0) = gm_u8(R(3) + 196);
                R(3) = 0;
                if (CMPU(R(0), 0x1u) != 0) {
                    if (CMPU(R(0), 0x2u) == 0) R(3) = 1;
                } else {
                    R(4) = 1;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int go2 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go2 = 1;
                } else {
                    LFS(1, F_0_BD10);
                    LFS(0, R(1) + 56);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    int go3 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go2 = 1;
                    } else {
                        cr_fcmp(ctx, 0, F(0), F(1));
                        int go4 = 0;
                        if (!CR_BIT(ctx, 1)) {
                            go4 = 1;
                        } else {
                            R(3) = R(26) + 0x90000u;
                            LFS(0, R(1) + 104);
                            LFS(1, R(3) + 172);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            int go5 = 0;
                            if (CR_BIT(ctx, 2)) {
                                go2 = 1;
                            } else {
                                go4 = 1;
                            }
                            if (go5) {
                                cr_fcmp(ctx, 0, F(0), F(1));
                                int go6 = 0;
                                if (!CR_BIT(ctx, 1)) {
                                    go6 = 1;
                                } else {
                                    R(3) = R(26) + 0x90000u;
                                    LFS(0, R(1) + 108);
                                    LFS(1, R(3) + 176);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                    int go7 = 0;
                                    if (CR_BIT(ctx, 2)) {
                                        go7 = 1;
                                    } else {
                                        go6 = 1;
                                    }
                                    if (go7) {
                                        R(5) = R(26) + 0x90000u;
                                        R(3) = gm_u32(R(5) + 236);
                                        R(0) = R(3) + 1;
                                        gm_set_u32(R(5) + 236, R(0));
                                        R(3) = gm_u16(R(31) + 4);
                                        if (CMPS(R(0), (int32_t)R(3)) >= 0) {
                                            R(0) = gm_u8(R(5) + 195);
                                            if (CMPS(R(0), 0) == 0) {
                                                R(3) = R(26);
                                                BL(0x8007A4DCu, hle_fn_8007A6B0);
                                            } else {
                                                if (CMPS(R(0), 1) == 0) {
                                                    R(3) = gm_u32(R(5) + 240);
                                                    R(4) = gm_u8(R(5) + 194);
                                                    R(0) = R(3) + 1;
                                                    gm_set_u32(R(5) + 236, R(4));
                                                    gm_set_u32(R(5) + 240, R(0));
                                                } else {
                                                    R(3) = R(3) - 1;
                                                    R(0) = 999;
                                                    gm_set_u32(R(5) + 236, R(3));
                                                    gm_set_u32(R(5) + 240, R(0));
                                                }
                                            }
                                            R(11) = R(1) + 176;
                                            return;
                                        }
                                    }
                                }
                                if (go6) {
                                    LFS(1, R(1) + 60);
                                    LFS(0, F_0_BD10);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = R(26) + 0x90000u;
                                        LFS(0, R(1) + 108);
                                        LFS(1, R(3) + 176);
                                        cr_fcmp(ctx, 0, F(1), F(0));
                                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                        if (CR_BIT(ctx, 2)) {
                                            R(5) = R(26) + 0x90000u;
                                            R(3) = gm_u32(R(5) + 236);
                                            R(0) = R(3) + 1;
                                            gm_set_u32(R(5) + 236, R(0));
                                            R(3) = gm_u16(R(31) + 4);
                                            if (CMPS(R(0), (int32_t)R(3)) >= 0) {
                                                R(0) = gm_u8(R(5) + 195);
                                                if (CMPS(R(0), 0) == 0) {
                                                    R(3) = R(26);
                                                    BL(0x8007A4DCu, hle_fn_8007A6B0);
                                                } else {
                                                    if (CMPS(R(0), 1) == 0) {
                                                        R(3) = gm_u32(R(5) + 240);
                                                        R(4) = gm_u8(R(5) + 194);
                                                        R(0) = R(3) + 1;
                                                        gm_set_u32(R(5) + 236, R(4));
                                                        gm_set_u32(R(5) + 240, R(0));
                                                    } else {
                                                        R(3) = R(3) - 1;
                                                        R(0) = 999;
                                                        gm_set_u32(R(5) + 236, R(3));
                                                        gm_set_u32(R(5) + 240, R(0));
                                                    }
                                                }
                                                R(11) = R(1) + 176;
                                                return;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (go4) {
                            LFS(1, R(1) + 56);
                            LFS(0, F_0_BD10);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = R(26) + 0x90000u;
                                LFS(0, R(1) + 104);
                                LFS(1, R(3) + 172);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) go2 = 1;
                            }
                        }
                    }
                    if (go3) {
                        LFS(1, F_0_BD10);
                        LFS(0, R(1) + 60);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        int go8 = 0;
                        if (CR_BIT(ctx, 2)) {
                            go8 = 1;
                        } else {
                            cr_fcmp(ctx, 0, F(0), F(1));
                            int go9 = 0;
                            if (!CR_BIT(ctx, 1)) {
                                go9 = 1;
                            } else {
                                R(3) = R(26) + 0x90000u;
                                LFS(0, R(1) + 108);
                                LFS(1, R(3) + 176);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                int go10 = 0;
                                if (CR_BIT(ctx, 2)) {
                                    go8 = 1;
                                } else {
                                    go9 = 1;
                                }
                                if (go10) {
                                    R(0) = gm_u8(R(5) + 195);
                                    if (CMPS(R(0), 0) == 0) {
                                        R(3) = R(26);
                                        BL(0x8007A4DCu, hle_fn_8007A6B0);
                                    } else {
                                        if (CMPS(R(0), 1) == 0) {
                                            R(3) = gm_u32(R(5) + 240);
                                            R(4) = gm_u8(R(5) + 194);
                                            R(0) = R(3) + 1;
                                            gm_set_u32(R(5) + 236, R(4));
                                            gm_set_u32(R(5) + 240, R(0));
                                        } else {
                                            R(3) = R(3) - 1;
                                            R(0) = 999;
                                            gm_set_u32(R(5) + 236, R(3));
                                            gm_set_u32(R(5) + 240, R(0));
                                        }
                                    }
                                    R(11) = R(1) + 176;
                                    return;
                                }
                            }
                            if (go9) {
                                LFS(1, R(1) + 60);
                                LFS(0, F_0_BD10);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = R(26) + 0x90000u;
                                    LFS(0, R(1) + 108);
                                    LFS(1, R(3) + 176);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                    if (CR_BIT(ctx, 2)) go8 = 1;
                                }
                            }
                        }
                        if (go8) {
                            R(5) = R(26) + 0x90000u;
                            R(3) = gm_u32(R(5) + 236);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(5) + 236, R(0));
                            R(3) = gm_u16(R(31) + 4);
                            if (CMPS(R(0), (int32_t)R(3)) >= 0) {
                                R(0) = gm_u8(R(5) + 195);
                                if (CMPS(R(0), 0) == 0) {
                                    R(3) = R(26);
                                    BL(0x8007A4DCu, hle_fn_8007A6B0);
                                } else {
                                    if (CMPS(R(0), 1) == 0) {
                                        R(3) = gm_u32(R(5) + 240);
                                        R(4) = gm_u8(R(5) + 194);
                                        R(0) = R(3) + 1;
                                        gm_set_u32(R(5) + 236, R(4));
                                        gm_set_u32(R(5) + 240, R(0));
                                    } else {
                                        R(3) = R(3) - 1;
                                        R(0) = 999;
                                        gm_set_u32(R(5) + 236, R(3));
                                        gm_set_u32(R(5) + 240, R(0));
                                    }
                                }
                                R(11) = R(1) + 176;
                                return;
                            }
                        }
                    }
                }
                if (go2) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    int go11 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        go11 = 1;
                    } else {
                        LFS(1, F_0_BD10);
                        LFS(0, R(1) + 60);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        int go12 = 0;
                        if (CR_BIT(ctx, 2)) {
                            go11 = 1;
                        } else {
                            cr_fcmp(ctx, 0, F(0), F(1));
                            int go13 = 0;
                            if (!CR_BIT(ctx, 1)) {
                                go13 = 1;
                            } else {
                                R(3) = R(26) + 0x90000u;
                                LFS(0, R(1) + 108);
                                LFS(1, R(3) + 176);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                int go14 = 0;
                                if (CR_BIT(ctx, 2)) {
                                    go11 = 1;
                                } else {
                                    go13 = 1;
                                }
                                if (go14) {
                                    if (CMPS(R(0), 1) == 0) {
                                        R(3) = gm_u32(R(5) + 240);
                                        R(4) = gm_u8(R(5) + 194);
                                        R(0) = R(3) + 1;
                                        gm_set_u32(R(5) + 236, R(4));
                                        gm_set_u32(R(5) + 240, R(0));
                                    } else {
                                        R(3) = R(3) - 1;
                                        R(0) = 999;
                                        gm_set_u32(R(5) + 236, R(3));
                                        gm_set_u32(R(5) + 240, R(0));
                                    }
                                    R(11) = R(1) + 176;
                                    return;
                                }
                            }
                            if (go13) {
                                LFS(1, R(1) + 60);
                                LFS(0, F_0_BD10);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = R(26) + 0x90000u;
                                    LFS(0, R(1) + 108);
                                    LFS(1, R(3) + 176);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                    if (CR_BIT(ctx, 2)) go11 = 1;
                                }
                            }
                        }
                        if (go12) {
                            R(0) = gm_u8(R(5) + 195);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = R(26);
                                BL(0x8007A4DCu, hle_fn_8007A6B0);
                            } else {
                                if (CMPS(R(0), 1) == 0) {
                                    R(3) = gm_u32(R(5) + 240);
                                    R(4) = gm_u8(R(5) + 194);
                                    R(0) = R(3) + 1;
                                    gm_set_u32(R(5) + 236, R(4));
                                    gm_set_u32(R(5) + 240, R(0));
                                } else {
                                    R(3) = R(3) - 1;
                                    R(0) = 999;
                                    gm_set_u32(R(5) + 236, R(3));
                                    gm_set_u32(R(5) + 240, R(0));
                                }
                            }
                            R(11) = R(1) + 176;
                            return;
                        }
                    }
                    if (go11) {
                        R(5) = R(26) + 0x90000u;
                        R(3) = gm_u32(R(5) + 236);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(5) + 236, R(0));
                        R(3) = gm_u16(R(31) + 4);
                        if (CMPS(R(0), (int32_t)R(3)) >= 0) {
                            R(0) = gm_u8(R(5) + 195);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = R(26);
                                BL(0x8007A4DCu, hle_fn_8007A6B0);
                            } else {
                                if (CMPS(R(0), 1) == 0) {
                                    R(3) = gm_u32(R(5) + 240);
                                    R(4) = gm_u8(R(5) + 194);
                                    R(0) = R(3) + 1;
                                    gm_set_u32(R(5) + 236, R(4));
                                    gm_set_u32(R(5) + 240, R(0));
                                } else {
                                    R(3) = R(3) - 1;
                                    R(0) = 999;
                                    gm_set_u32(R(5) + 236, R(3));
                                    gm_set_u32(R(5) + 240, R(0));
                                }
                            }
                            R(11) = R(1) + 176;
                            return;
                        }
                    }
                }
                R(3) = R(26) + 0x90000u;
                LFS(0, R(30) + 56);
                LFS(2, R(3) + 172);
                STFS(R(3) - 344, 0);
                LFS(1, R(3) + 176);
                cr_fcmp(ctx, 0, F(2), F(31));
                LFS(3, R(30) + 60);
                LFS(0, R(3) + 180);
                STFS(R(3) - 340, 3);
                STFS(R(1) + 44, 2);
                STFS(R(1) + 48, 1);
                STFS(R(1) + 52, 0);
                if (!CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(2), F(27));
                    if (CR_BIT(ctx, 1)) STFS(R(1) + 44, 27);
                } else {
                    STFS(R(1) + 44, 31);
                }
                LFS(0, R(1) + 48);
                cr_fcmp(ctx, 0, F(0), F(26));
                if (!CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(0), F(30));
                    if (CR_BIT(ctx, 1)) STFS(R(1) + 48, 30);
                } else {
                    STFS(R(1) + 48, 26);
                }
                R(3) = R(26) + 0x90000u;
                R(0) = gm_u8(R(3) + 196);
                if (CMPS(R(0), 0) == 0) {
                    NV_R(28, 1);
                    NV_R(27, 1);
                } else {
                    if (CMPS(R(0), 1) == 0) {
                        NV_R(28, 1);
                        NV_R(27, 0);
                    } else {
                        if (CMPS(R(0), 2) == 0) {
                            NV_R(28, 0);
                            NV_R(27, 1);
                        }
                    }
                }
                if (CMPS(R(28), 0) != 0) {
                    LFS(25, F_M999999);
                    NV_R(25, 0);
                    for (;;) {
                        R(3) = R(25);
                        BL(0x8007A5D0u, hle_getPlayer__9daPyMng_cFi);
                        if (CMPS(R(3), 0) != 0) {
                            LFS(0, R(3) + 5420);
                            cr_fcmp(ctx, 0, F(0), F(25));
                            if (CR_BIT(ctx, 1)) FMR(25, 0);
                        }
                        NV_R(25, R(25) + 1);
                        if (CMPS(R(25), 4) >= 0) break;
                        GM_LOOP();
                    }
                    R(3) = R(26) + 0x90000u;
                    LFS(0, R(1) + 44);
                    STFS(R(3) - 376, 0);
                }
                if (CMPS(R(27), 0) != 0) {
                    R(3) = R(26) + 0x90000u;
                    LFS(0, R(1) + 48);
                    STFS(R(3) - 372, 0);
                }
                LFS(25, GLOBALSCREENWIDTH);
                LFS(26, GLOBALSCREENHEIGHT);
                R(3) = gm_u32(DBG_C_M_BG_P);
                BL(0x8007A624u, hle_fn_80078EB0);
                LFS(2, F_1);
                R(3) = R(26) + 0x90000u;
                FS(0, F(2) / F(1));
                STFS(R(3) + 12, 0);
                FS(0, F(2) / F(0));
                FS(1, F(25) * F(0));
                FS(0, F(26) * F(0));
                STFS(R(3) - 392, 1);
                STFS(R(3) - 388, 0);
            }
        }
    }
    R(11) = R(1) + 176;
}

/* 0x8007A6A0: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_7a6a0(GM_CTX) {
    R(3) = R(3) + 0x90000u;
    R(0) = 1;
    gm_set_u8(R(3) + 198, R(0));
}

/* 0x8007A6B0: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_7a6b0(GM_CTX) {
    R(3) = R(3) + 0x90000u;
    R(0) = 0;
    gm_set_u8(R(3) + 198, R(0));
}

/* 0x8007A6C0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_800791D0,
 * fn_80078EB0, dBg_c::getLeftLimit, dBg_c::getRightLimit, fn_800789A0, fn_8007E0E0, fn_80078540,
 * fn_8015F470 ...; uses dBg_c::m_bg_p, dBgParameter_c::ms_Instance_p, GlobalScreenWidth,
 * GlobalScreenHeight, dScStage_c::m_loopType, dScStage_c::m_instance */
static void bg_7a6c0(GM_CTX) {
    I2_FN(0x8007A6C0u);
    R(6) = gm_u32(DBG_C_M_BG_P);
    NV_R(30, R(3));
    NV_R(29, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    NV_R(26, R(4));
    R(3) = R(6) + 0x90000u;
    LFS(29, GLOBALSCREENWIDTH);
    R(0) = gm_u8(R(3) + 2506);
    NV_R(31, R(5));
    LFS(31, GLOBALSCREENHEIGHT);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(6);
        BL(0x8007A750u, hle_fn_800791D0);
        R(3) = R(30) + 0x90000u;
        LFS(0, F_0_BD10);
        LFS(30, R(3) + 16);
        cr_fcmp(ctx, 0, F(30), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            NV_R(28, gm_u32(DBG_C_M_BG_P));
            LFS(28, R(3) + 52);
            R(3) = R(28);
            BL(0x8007A778u, hle_fn_80078EB0);
            LFS(0, F_1);
            R(3) = R(28);
            FS(1, F(0) / F(1));
            FS(0, F(0) / F(30));
            FS(0, F(0) - F(1));
            FS(30, F(28) * F(0));
            BL(0x8007A794u, hle_fn_80078EB0);
            LFS(0, F_1);
            R(3) = R(30) + 0x90000u;
            FS(0, F(0) / F(1));
            FS(0, F(0) + F(30));
            STFS(R(3) + 12, 0);
        }
        R(4) = R(30) + 0x90000u;
        LFS(1, F_1);
        LFS(2, R(4) + 12);
        R(3) = R(30);
        LFS(0, F_0_5);
        FS(1, F(1) / F(2));
        STFS(R(4) + 136, 2);
        STFS(R(4) + 156, 2);
        FS(30, F(29) * F(1));
        FS(29, F(31) * F(1));
        STFS(R(4) - 392, 30);
        FS(27, F(0) * F(30));
        STFS(R(4) - 388, 29);
        BL(0x8007A7E0u, hle_getLeftLimit__5dBg_cFv);
        FMR(26, 1);
        R(3) = R(30);
        BL(0x8007A7ECu, hle_getRightLimit__5dBg_cFv);
        R(4) = R(30) + 0x90000u;
        FS(25, F(1) - F(30));
        LFS(0, R(4) + 60);
        R(3) = R(30);
        LFS(31, R(4) + 56);
        NV_R(28, 1);
        FS(24, F(29) + F(0));
        NV_R(27, 1);
        BL(0x8007A810u, hle_fn_800789A0);
        R(3) = R(30) + 0x90000u;
        LFS(2, R(29) + 56);
        STFS(R(3) - 344, 2);
        FMR(30, 1);
        LFS(3, R(3) - 388);
        LFS(0, F_0_5);
        LFS(1, R(26) + 4);
        FS(0, F(0) * F(3));
        LFS(3, R(29) + 60);
        LFS(2, R(26) + 0);
        LFS(28, R(3) - 444);
        STFS(R(3) - 340, 3);
        FS(0, F(1) + F(0));
        LFS(29, R(3) - 440);
        FS(2, F(2) + F(28));
        STFS(R(3) + 96, 1);
        FS(23, F(0) - F(29));
        R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
        FS(0, F(2) - F(27));
        if (CMPS(R(0), 2) == 0) {
            R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
            R(0) = gm_u8(R(4) + 4620);
            if (CMPU(R(0), 0x1u) == 0) {
                R(0) = gm_u8(R(4) + 4621);
                if (CMPU(R(0), 0x17u) == 0) {
                    R(0) = gm_u8(R(4) + 4622);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 2504);
                        if (CMPS(R(0), 0) == 0) {
                            cr_fcmp(ctx, 0, F(0), F(26));
                            if (!CR_BIT(ctx, 0)) {
                                cr_fcmp(ctx, 0, F(0), F(25));
                                if (CR_BIT(ctx, 1)) FMR(0, 25);
                            } else {
                                FMR(0, 26);
                            }
                        }
                    }
                }
            }
        } else {
            cr_fcmp(ctx, 0, F(0), F(26));
            if (!CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(0), F(25));
                if (CR_BIT(ctx, 1)) FMR(0, 25);
            } else {
                FMR(0, 26);
            }
        }
        cr_fcmp(ctx, 0, F(23), F(24));
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(23), F(31));
            if (CR_BIT(ctx, 1)) FMR(23, 31);
        } else {
            FMR(23, 24);
        }
        R(3) = R(30) + 0x90000u;
        R(0) = gm_u8(R(3) + 198);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(3) + 196);
            if (CMPS(R(0), 0) == 0) {
                NV_R(28, 0);
                NV_R(27, 0);
            } else {
                if (CMPS(R(0), 1) == 0) {
                    NV_R(28, 0);
                    NV_R(27, 1);
                } else {
                    if (CMPS(R(0), 2) == 0) {
                        NV_R(28, 1);
                        NV_R(27, 0);
                    }
                }
            }
        }
        if (CMPS(R(28), 0) != 0) {
            R(3) = R(30) + 0x90000u;
            STFS(R(3) - 376, 0);
        }
        if (CMPS(R(27), 0) != 0) {
            R(3) = R(30);
            BL(0x8007A960u, hle_fn_8007E0E0);
            LFS(0, F_M999999);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
                R(3) = R(30);
                LFS(31, R(4) + 60);
                BL(0x8007A97Cu, hle_fn_8007E0E0);
                cr_fcmp(ctx, 0, F(31), F(1));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x8007A990u, hle_fn_8007E0E0);
                    cr_fcmp(ctx, 0, F(23), F(1));
                    if (CR_BIT(ctx, 1)) {
                        R(3) = R(30);
                        BL(0x8007A9A0u, hle_fn_80078540);
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(30);
                            BL(0x8007A9B0u, hle_fn_8007E0E0);
                            FMR(23, 1);
                        }
                    }
                }
            }
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(30) + 0x90000u;
                STFS(R(3) - 372, 23);
            } else {
                R(3) = R(30);
                BL(0x8007A9C4u, hle_fn_8007E0E0);
                LFS(0, F_M999999);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    FMR(1, 23);
                    R(3) = R(30) + 0x90000u;
                    LFS(2, F_16);
                    R(3) = R(3) - 372;
                    BL(0x8007A9F4u, fn_8015F470);
                } else {
                    R(3) = R(30) + 0x90000u;
                    STFS(R(3) - 372, 23);
                }
            }
        }
        R(3) = R(30) + 0x90000u;
        R(0) = gm_u8(R(3) + 254);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int go1 = 0;
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            if (CMPU(R(0), 0x4u) == 0) go1 = 1;
        }
        if (go1) {
            R(3) = R(30) + 0x90000u;
            LFS(0, F_0_5);
            LFS(1, R(3) - 352);
            LFS(2, R(3) - 392);
            FS(1, F(0) * F(1));
            FS(0, F(0) * F(2));
            FS(1, F(30) + F(1));
            FS(1, F(1) - F(0));
            STFS(R(3) - 376, 1);
        }
        R(3) = R(30) + 0x90000u;
        R(0) = gm_u8(R(3) + 254);
        if (CMPU(R(0), 0x6u) == 0) {
            LFS(0, R(3) - 388);
            LFS(1, R(3) - 400);
            FS(0, F(1) + F(0));
            STFS(R(3) - 372, 0);
        }
        R(3) = R(30) + 0x90000u;
        R(0) = gm_u8(R(3) + 198);
        STFS(R(3) - 444, 28);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(3) - 440, 29);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(3) - 376);
            LFS(1, R(3) - 372);
            STFS(R(3) + 172, 0);
            STFS(R(3) + 176, 1);
        }
        R(3) = R(30) + 0x90000u;
        R(0) = gm_u8(R(3) + 279);
        if (CMPS(R(0), 0) != 0) {
            LFS(2, R(3) - 392);
            LFS(0, F_0_5);
            LFS(1, R(3) + 284);
            FS(0, F(0) * F(2));
            LFS(2, R(3) + 288);
            LFS(3, R(3) - 388);
            FS(0, F(1) - F(0));
            FS(1, F(2) + F(3));
            STFS(R(3) - 376, 0);
            STFS(R(3) - 372, 1);
        }
    }
    R(4) = R(30) + 0x90000u;
    R(3) = R(30);
    R(5) = gm_u8(R(4) + 121);
    R(6) = 1;
    R(4) = R(4) + 2520;
    BL(0x8007AAC8u, hle_fn_8007CA90);
    R(4) = R(30) + 0x90000u;
    R(3) = R(30);
    R(5) = gm_u8(R(4) + 122);
    R(6) = 1;
    R(4) = R(4) + 2520;
    BL(0x8007AAE0u, hle_fn_8007CA90);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    R(0) = gm_u8(R(3) + 2506);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(30) + 0x90000u;
        R(3) = R(30);
        R(5) = R(4);
        R(6) = 1;
        R(4) = R(4) + 2572;
        R(5) = R(5) + 2520;
        BL(0x8007AB10u, hle_fn_8007CD70);
    }
    R(11) = R(1) + 32;
}

/* 0x8007AB70: not read further: dBg_c (its fields past 0x90000, by use); calls fn_8005FD20,
 * fn_8007CA90, fn_8007CD70, __ptmf_scall_802DCBFC; uses dBg_c::m_bg_p */
static void bg_7ab70(GM_CTX) {
    I2_FN(0x8007AB70u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8007AB94u, hle_fn_8005FD20);
    R(4) = R(29) + 0x90000u;
    NV_R(31, R(3));
    R(5) = gm_u8(R(4) + 121);
    R(3) = R(29);
    R(6) = R(31);
    R(4) = R(4) + 2520;
    BL(0x8007ABB0u, hle_fn_8007CA90);
    R(4) = R(29) + 0x90000u;
    R(3) = R(29);
    R(5) = gm_u8(R(4) + 122);
    R(6) = R(31);
    R(4) = R(4) + 2520;
    BL(0x8007ABC8u, hle_fn_8007CA90);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    R(0) = gm_u8(R(3) + 2506);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(29) + 0x90000u;
        R(3) = R(29);
        R(5) = R(4);
        R(6) = R(30);
        R(4) = R(4) + 2572;
        R(5) = R(5) + 2520;
        BL(0x8007ABF8u, hle_fn_8007CD70);
        R(4) = R(29) + 0x90000u;
        R(3) = R(29);
        R(12) = R(4);
        R(5) = R(30);
        R(12) = R(12) + 124;
        R(4) = R(4) + 2572;
        BL(0x8007AC14u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
    }
}

/* 0x8007AC40: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80079250,
 * fn_80079380, fn_800794B0, fn_800795E0, fn_80078EB0, fn_80079020, fn_800791D0, fn_8007BD40 ...;
 * uses GlobalScreenWidth, GlobalScreenHeight, dBg_c::m_bg_p, dScStage_c::m_instance,
 * daPyDemoMng_c::mspInstance, dScStage_c::m_loopType ... */
static void bg_7ac40(GM_CTX) {
    I2_FN(0x8007AC40u);
    LFS(0, R(4) + 4);
    R(6) = R(3) + 0x90000u;
    LFS(1, R(4) + 0);
    NV_R(27, R(3));
    LFS(2, R(4) + 8);
    NV_R(28, R(4));
    LFS(3, R(4) + 12);
    FS(0, F(1) - F(0));
    LFS(26, GLOBALSCREENWIDTH);
    NV_R(29, R(5));
    FS(1, F(3) - F(2));
    LFS(2, R(6) + 12);
    ctx->f[3].u = ctx->f[0].u & ~0x8000000000000000ull;
    LFS(0, F_1);
    ctx->f[4].u = ctx->f[1].u & ~0x8000000000000000ull;
    LFS(1, R(6) + 40);
    F(3) = frsp(F(3));
    LFS(25, GLOBALSCREENHEIGHT);
    FS(24, F(0) / F(2));
    LFS(22, F_0_5);
    R(3) = gm_u32(DBG_C_M_BG_P);
    F(2) = frsp(F(4));
    FS(23, F(0) / F(1));
    FS(20, F(3) / F(26));
    FS(21, F(2) / F(25));
    BL(0x8007AD2Cu, hle_fn_80079250);
    FMR(19, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x8007AD38u, hle_fn_80079380);
    FMR(18, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x8007AD44u, hle_fn_800794B0);
    FMR(27, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x8007AD50u, hle_fn_800795E0);
    FMR(28, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x8007AD5Cu, hle_fn_80078EB0);
    FMR(29, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x8007AD68u, hle_fn_80079020);
    FMR(30, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x8007AD74u, hle_fn_800791D0);
    R(3) = R(27) + 0x90000u;
    FMR(31, 1);
    R(0) = gm_u8(R(3) + 254);
    NV_R(30, 0);
    NV_R(31, gm_u32(DSCSTAGE_C_M_INSTANCE));
    if (CMPU(R(0), 0x1u) != 0) {
        LFS(2, F_0_9);
    } else {
        LFS(2, F_1_2);
    }
    FMR(1, 23);
    R(4) = R(27);
    FS(21, F(21) * F(2));
    R(5) = R(28);
    R(3) = R(1) + 8;
    BL(0x8007ADB4u, hle_fn_8007BD40);
    R(3) = R(27) + 0x90000u;
    R(0) = gm_u8(R(3) + 254);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(0, R(1) + 12);
        FMR(20, 21);
        STFS(R(1) + 8, 0);
    }
    R(3) = R(27) + 0x90000u;
    R(3) = gm_u8(R(3) + 254);
    R(0) = R(3) + 250;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        LFS(1, R(1) + 8);
        FMR(21, 20);
        LFS(0, F_1);
        FS(0, F(1) - F(0));
        STFS(R(1) + 12, 0);
    }
    R(3) = R(27) + 0x90000u;
    R(0) = gm_u8(R(3) + 254);
    if (CMPU(R(0), 0x2u) == 0) {
        R(3) = gm_u8(R(3) + 255);
        R(0) = R(3) + 251;
        R(0) = R(0) & 0xFFu;
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        int go1 = 0;
        if (!CR_BIT(ctx, 1)) {
            go1 = 1;
        } else {
            R(0) = R(3) + 255;
            R(0) = R(0) & 0xFFu;
            if (CMPU(R(0), 0x1u) > 0) {
                R(3) = gm_u32(DBG_C_M_BG_P);
                BL(0x8007AE84u, hle_fn_80079020);
                cr_fcmp(ctx, 0, F(24), F(1));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    cr_fcmp(ctx, 0, F(20), F(19));
                    if (CR_BIT(ctx, 1)) FMR(20, 19);
                }
                R(3) = R(27);
                BL(0x8007AEA4u, hle_fn_80078540);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(27) + 0x90000u;
                    R(0) = gm_u8(R(3) + 34);
                    if (CMPS(R(0), 0) == 0) {
                        cr_fcmp(ctx, 0, F(21), F(19));
                        if (CR_BIT(ctx, 1)) FMR(21, 19);
                    }
                }
            } else {
                go1 = 1;
            }
        }
        if (go1) {
            R(3) = gm_u32(DBG_C_M_BG_P);
            BL(0x8007AE38u, hle_fn_800791D0);
            cr_fcmp(ctx, 0, F(24), F(1));
            if (CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(20), F(18));
                if (CR_BIT(ctx, 1)) FMR(20, 18);
            }
            R(3) = R(27);
            BL(0x8007AE54u, hle_fn_80078540);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(27) + 0x90000u;
                R(0) = gm_u8(R(3) + 34);
                if (CMPS(R(0), 0) == 0) {
                    cr_fcmp(ctx, 0, F(21), F(18));
                    if (CR_BIT(ctx, 1)) FMR(21, 18);
                }
            }
        }
    }
    R(3) = R(27) + 0x90000u;
    R(0) = gm_u8(R(3) + 254);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 255);
        if (CMPU(R(0), 0xAu) == 0) {
            R(3) = R(27);
            BL(0x8007AEECu, hle_fn_80078670);
            if (CMPS(R(3), 1) == 0) {
                LFS(0, F_0_01);
                FS(20, F(0) + F(18));
            } else {
                LFS(0, F_0_01);
                FS(0, F(28) - F(0));
                cr_fcmp(ctx, 0, F(20), F(0));
                if (CR_BIT(ctx, 1)) {
                    FMR(20, 0);
                } else {
                    R(3) = R(27) + 0x90000u;
                    R(0) = gm_u8(R(3) + 2507);
                    if (CMPS(R(0), 0) != 0) FMR(20, 0);
                }
            }
            LFS(0, F_1);
            FS(21, F(20) - F(0));
        }
    }
    cr_fcmp(ctx, 0, F(20), F(21));
    if (!CR_BIT(ctx, 1)) FMR(20, 21);
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    R(0) = gm_u32(R(3) + 16);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27) + 0x90000u;
        LFS(0, R(3) + 136);
        STFS(R(3) + 152, 0);
    } else {
        R(3) = R(27) + 0x90000u;
        R(0) = gm_u8(R(3) + 148);
        if (CMPS(R(0), 0) == 0) {
            cr_fcmp(ctx, 0, F(20), F(19));
            if (!CR_BIT(ctx, 1)) {
                STFS(R(3) + 152, 29);
            } else {
                R(0) = 1;
                STFS(R(3) + 152, 30);
                gm_set_u8(R(3) + 148, R(0));
            }
        } else {
            if (CMPS(R(0), 1) == 0) {
                cr_fcmp(ctx, 0, F(20), F(18));
                if (!CR_BIT(ctx, 1)) {
                    cr_fcmp(ctx, 0, F(20), F(27));
                    if (!CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(20), F(19));
                        if (!CR_BIT(ctx, 0)) STFS(R(3) + 152, 30);
                    } else {
                        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 294);
                        NV_R(30, 1);
                        if (CMPS(R(0), 120) > 0) {
                            R(0) = 0;
                            STFS(R(3) + 152, 29);
                            gm_set_u8(R(3) + 148, R(0));
                        }
                    }
                } else {
                    R(0) = 2;
                    STFS(R(3) + 152, 31);
                    gm_set_u8(R(3) + 148, R(0));
                }
            } else {
                if (CMPS(R(0), 2) == 0) {
                    cr_fcmp(ctx, 0, F(20), F(28));
                    if (!CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(20), F(18));
                        if (!CR_BIT(ctx, 0)) STFS(R(3) + 152, 31);
                    } else {
                        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 294);
                        NV_R(30, 1);
                        if (CMPS(R(0), 120) > 0) {
                            R(0) = 1;
                            STFS(R(3) + 152, 30);
                            gm_set_u8(R(3) + 148, R(0));
                        }
                    }
                }
            }
        }
        R(3) = R(27) + 0x90000u;
        LFS(0, R(3) + 152);
        cr_fcmp(ctx, 0, F(0), F(31));
        if (!CR_BIT(ctx, 2)) {
            STFS(R(3) + 160, 29);
        } else {
            LFS(0, R(3) + 160);
            cr_fcmp(ctx, 0, F(0), F(30));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(3) + 136);
                LFS(0, R(3) + 156);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) STFS(R(3) + 156, 1);
            }
            R(3) = R(27) + 0x90000u;
            STFS(R(3) + 160, 30);
        }
        if (CMPS(R(30), 0) == 0) {
            R(3) = R(27) + 0x90000u;
            R(0) = 0;
            gm_set_u16(R(3) + 294, R(0));
        } else {
            R(4) = R(27) + 0x90000u;
            R(3) = (uint32_t)(int16_t)gm_u16(R(4) + 294);
            R(0) = R(3) + 1;
            gm_set_u16(R(4) + 294, R(0));
        }
    }
    R(3) = R(27) + 0x90000u;
    LFS(27, R(3) + 152);
    LFS(0, R(3) + 136);
    cr_fcmp(ctx, 0, F(0), F(27));
    if (!CR_BIT(ctx, 0)) {
        if (!CR_BIT(ctx, 1)) {
            LFS(0, R(3) + 160);
            STFS(R(3) + 156, 0);
        } else {
            R(0) = gm_u8(R(3) + 276);
            LFS(2, F_0_5);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            LFS(5, F_0_003);
            LFS(4, F_0_0015);
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(0), 0x8u) != 0) {
                    LFS(2, F_1);
                    LFS(4, F_0_1);
                    FMR(5, 2);
                }
            }
            FS(0, F(20) * F(20));
            R(3) = R(27) + 0x90000u;
            R(0) = gm_u32(R(3) + 140);
            LFS(1, F_6);
            FS(3, F(20) * F(0));
            LFS(0, F_1);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            FS(3, F(3) * F(1));
            FS(3, F(3) + F(0));
            if (CR_BIT(ctx, 2)) {
                FMR(1, 27);
                R(3) = R(3) + 136;
                FS(3, F(5) * F(3));
                BL(0x8007B1A8u, hle_fn_8015F140);
            }
            R(3) = R(27) + 0x90000u;
            LFS(0, R(3) + 160);
            STFS(R(3) + 156, 0);
        }
    } else {
        R(0) = gm_u8(R(3) + 276);
        LFS(2, F_0_25);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        LFS(6, F_0_003);
        LFS(4, F_0_0015);
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x8u) != 0) {
                LFS(2, F_1);
                LFS(4, F_0_1);
                FMR(6, 2);
            }
        }
        FS(5, F(20) * F(20));
        R(3) = R(27) + 0x90000u;
        LFS(3, F_6);
        FMR(1, 27);
        LFS(0, F_1);
        R(3) = R(3) + 156;
        FS(5, F(20) * F(5));
        FS(5, F(5) * F(3));
        FS(5, F(5) + F(0));
        FS(3, F(6) * F(5));
        BL(0x8007B0FCu, hle_fn_8015F140);
        R(3) = R(27) + 0x90000u;
        LFS(1, R(3) + 156);
        LFS(0, R(3) + 136);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            FS(1, F(27) - F(0));
            LFS(0, F_0_1);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = 90;
                gm_set_u32(R(3) + 140, R(0));
            }
            R(3) = R(27) + 0x90000u;
            LFS(0, R(3) + 156);
            STFS(R(3) + 136, 0);
        }
    }
    R(4) = R(27) + 0x90000u;
    R(3) = gm_u32(R(4) + 140);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(4) + 140, R(0));
    }
    R(3) = R(27) + 0x90000u;
    LFS(0, R(3) + 136);
    cr_fcmp(ctx, 0, F(0), F(23));
    if (CR_BIT(ctx, 1)) STFS(R(3) + 136, 23);
    R(3) = R(27) + 0x90000u;
    LFS(0, R(3) + 136);
    cr_fcmp(ctx, 0, F(0), F(29));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 1)) STFS(R(3) + 136, 31);
    } else {
        STFS(R(3) + 136, 29);
    }
    R(3) = R(27) + 0x90000u;
    LFS(2, GLOBALSCREENHEIGHT);
    LFS(0, R(3) + 56);
    LFS(1, R(3) + 60);
    LFS(28, R(3) + 136);
    FS(1, F(1) - F(0));
    FS(0, F(28) * F(2));
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FS(28, F(1) / F(2));
        STFS(R(3) + 136, 28);
    }
    R(3) = R(27);
    BL(0x8007B248u, hle_fn_8007E0E0);
    LFS(0, F_M999999);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(27) + 0x90000u;
        LFS(19, GLOBALSCREENHEIGHT);
        LFS(18, R(3) - 400);
        R(3) = R(27);
        BL(0x8007B268u, hle_fn_8007E0E0);
        FS(0, F(18) - F(1));
        R(3) = R(27) + 0x90000u;
        R(0) = gm_u8(R(3) + 34);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        FS(18, F(0) / F(19));
        if (!CR_BIT(ctx, 2)) {
            LFS(3, F_0_01);
            R(3) = R(3) + 2516;
            LFS(1, F_0_BD10);
            FMR(4, 3);
            LFS(2, F_0_5);
            BL(0x8007B2A8u, hle_fn_8015F140);
        } else {
            LFS(0, F_1);
            STFS(R(3) + 2516, 0);
        }
        R(3) = R(27) + 0x90000u;
        FS(1, F(18) - F(28));
        LFS(0, R(3) + 2516);
        FS(0, F(0) * F(1));
        FS(28, F(28) + F(0));
    }
    LFS(0, F_1);
    FS(1, F(26) * F(28));
    FS(2, F(25) * F(28));
    R(4) = R(27) + 0x90000u;
    FS(0, F(0) / F(28));
    STFS(R(4) - 384, 1);
    R(3) = R(27);
    STFS(R(4) - 380, 2);
    STFS(R(4) + 12, 0);
    FS(18, F(1) * F(22));
    FS(19, F(2) * F(22));
    BL(0x8007B2ECu, hle_fn_800789A0);
    FMR(20, 1);
    R(3) = R(27);
    BL(0x8007B2F8u, hle_fn_80078B40);
    LFS(0, R(28) + 0);
    R(3) = R(27) + 0x90000u;
    LFS(2, R(28) + 4);
    R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    FS(0, F(2) + F(0));
    LFS(2, F_0_5);
    LFS(3, R(28) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    LFS(4, R(28) + 8);
    FS(5, F(2) * F(0));
    FS(0, F(4) + F(3));
    LFS(26, R(3) - 404);
    LFS(27, R(3) - 400);
    FS(21, F(2) * F(0));
    FS(0, F(5) - F(18));
    FS(2, F(5) + F(18));
    if (!CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(0), F(20));
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(2), F(1));
            if (CR_BIT(ctx, 1)) {
                FS(0, F(2) - F(1));
                FS(5, F(5) - F(0));
            }
        } else {
            FS(0, F(20) - F(0));
            FS(5, F(5) + F(0));
        }
    }
    R(3) = R(27) + 0x90000u;
    FS(23, F(5) - F(18));
    R(4) = gm_u8(R(3) + 254);
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    int go2 = 0;
    if (CR_BIT(ctx, 2)) {
        go2 = 1;
    } else {
        if (CMPU(R(4), 0x4u) == 0) go2 = 1;
    }
    if (go2) {
        R(3) = R(27) + 0x90000u;
        R(5) = gm_u32(DSCSTAGE_C_M_INSTANCE);
        LFS(1, R(3) - 352);
        LFS(0, F_0_5);
        R(0) = gm_u8(R(5) + 4620);
        FS(1, F(0) * F(1));
        LFS(2, R(3) - 384);
        cr_cmp_u(ctx, 0, R(0), 0xBu);
        FS(0, F(0) * F(2));
        FS(23, F(20) + F(1));
        FS(23, F(23) - F(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(5) + 4621);
            if (CMPU(R(0), 0x41u) == 0) {
                R(0) = gm_u8(R(5) + 4622);
                if (CMPU(R(0), 0x1u) == 0) {
                    LFS(0, F_48);
                    FS(23, F(23) - F(0));
                }
            }
        }
    }
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    NV_R(30, 0);
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(4), 0x4u) != 0) {
            FMR(1, 28);
            R(3) = R(27);
            R(4) = R(28);
            BL(0x8007B3F0u, hle_fn_8007BC40);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(27);
                R(4) = R(28);
                BL(0x8007B404u, hle_fn_8007BA70);
                NV_R(30, 1);
            }
        }
    }
    R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    if (CMPS(R(0), 2) != 0) {
        R(3) = R(27);
        BL(0x8007B41Cu, hle_getLeftLimit__5dBg_cFv);
        R(3) = R(27) + 0x90000u;
        FMR(20, 1);
        LFS(18, R(3) - 384);
        R(3) = R(27);
        BL(0x8007B430u, hle_getRightLimit__5dBg_cFv);
        cr_fcmp(ctx, 0, F(23), F(20));
        FS(0, F(1) - F(18));
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(23), F(0));
            if (CR_BIT(ctx, 1)) FMR(23, 0);
        } else {
            FMR(23, 20);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
        if (CMPS(R(0), 1) != 0) {
            R(3) = R(27) + 0x90000u;
            STFS(R(3) - 368, 23);
        }
    }
    FS(0, F(21) + F(19));
    FS(1, F(21) - F(19));
    cr_fcmp(ctx, 0, F(0), F(26));
    if (!CR_BIT(ctx, 1)) cr_fcmp(ctx, 0, F(1), F(27));
    R(3) = R(27);
    R(4) = R(28);
    NV_R(30, 0);
    BL(0x8007B494u, hle_fn_8007BBF0);
    R(3) = R(27) + 0x90000u;
    LFS(0, R(3) - 364);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(3) + 121);
        if (CMPU(R(0), 0x3u) == 0) {
            FMR(22, 1);
            NV_R(30, R(30) | 0x10u);
        } else {
            R(0) = gm_u8(R(3) + 122);
            if (CMPU(R(0), 0x3u) == 0) {
                FMR(22, 1);
                NV_R(30, R(30) | 0x10u);
            }
        }
    }
    R(3) = R(27);
    R(4) = R(28);
    BL(0x8007B4D0u, hle_fn_8007BBA0);
    R(3) = R(27) + 0x90000u;
    LFS(0, R(3) - 364);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(3) + 121);
        if (CMPU(R(0), 0x1u) == 0) {
            FMR(22, 1);
            NV_R(30, 1);
        } else {
            R(0) = gm_u8(R(3) + 122);
            if (CMPU(R(0), 0x1u) != 0) {
                if (CMPU(R(0), 0x3u) == 0) {
                    R(0) = R(30) & 0x10u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        FS(0, F(1) - F(0));
                        R(0) = 0x43300000u;
                        gm_set_u32(R(1) + 24, R(0));
                        { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[2].u = ld64(base, ea_); }
                        ctx->f[0].u = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
                        R(0) = gm_u32(R(1) + 20);
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(R(1) + 28, R(0));
                        { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(2));
                        STFS(R(3) - 416, 0);
                    }
                }
            } else {
                FMR(22, 1);
                NV_R(30, 1);
            }
        }
    }
    R(0) = R(30) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x11u) == 0) {
            R(3) = R(27) + 0x90000u;
            R(0) = gm_u8(R(3) + 121);
            if (CMPU(R(0), 0x1u) == 0) {
                FMR(22, 1);
            } else {
                R(0) = gm_u8(R(3) + 122);
                if (CMPU(R(0), 0x1u) == 0) FMR(22, 1);
            }
        } else {
            R(3) = R(27) + 0x90000u;
            R(0) = gm_u8(R(3) + 121);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int go3 = 0;
            if (CR_BIT(ctx, 2)) {
                go3 = 1;
            } else {
                R(0) = gm_u8(R(3) + 122);
                if (CMPU(R(0), 0x1u) != 0) {
                    R(0) = R(30) & 0x1u;
                    CR0(ctx, R(0));
                    /* (CR_BIT(ctx, 2): no code either way) */
                } else {
                    go3 = 1;
                }
            }
            if (go3) {
                R(0) = R(30) & 0x10u;
                CR0(ctx, R(0));
                /* (CR_BIT(ctx, 2): no code either way) */
            }
        }
    }
    R(0) = R(30) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(27) + 0x90000u;
        ctx->f[1].u = fctiw_bits(F(22), 1);
        LFS(2, R(4) - 364);
        { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[1].u); }
        ctx->f[0].u = fctiw_bits(F(2), 1);
        R(3) = gm_u32(R(1) + 28);
        { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 20);
        if (CMPS(R(3), (int32_t)R(0)) >= 0) {
            { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[1].u); }
            { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
            R(3) = gm_u32(R(1) + 28);
            R(0) = gm_u32(R(1) + 20);
            if (CMPS(R(3), (int32_t)R(0)) > 0) {
                FS(2, F(22) - F(2));
                LFS(1, F_16);
                cr_fcmp(ctx, 0, F(2), F(1));
                if (!CR_BIT(ctx, 0)) {
                    LFS(0, R(4) + 164);
                    FS(0, F(0) + F(1));
                    STFS(R(4) + 164, 0);
                } else {
                    LFS(0, R(4) + 164);
                    FS(0, F(0) + F(2));
                    STFS(R(4) + 164, 0);
                }
            }
        } else {
            FS(2, F(2) - F(22));
            LFS(1, F_16);
            cr_fcmp(ctx, 0, F(2), F(1));
            if (!CR_BIT(ctx, 0)) {
                LFS(0, R(4) + 164);
                FS(0, F(0) - F(1));
                STFS(R(4) + 164, 0);
            } else {
                LFS(0, R(4) + 164);
                FS(0, F(0) - F(2));
                STFS(R(4) + 164, 0);
            }
        }
    }
    R(3) = R(27) + 0x90000u;
    LFS(0, F_32);
    LFS(1, R(3) - 364);
    LFS(4, R(28) + 8);
    FS(0, F(0) + F(1));
    LFS(5, R(28) + 12);
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 1)) FMR(4, 0);
    R(3) = R(27) + 0x90000u;
    LFS(0, F_32);
    LFS(1, R(3) - 380);
    LFS(2, R(3) - 364);
    FS(1, F(2) - F(1));
    FS(0, F(1) - F(0));
    cr_fcmp(ctx, 0, F(5), F(0));
    if (CR_BIT(ctx, 0)) FMR(5, 0);
    LFS(3, F_0_5);
    R(3) = R(27) + 0x90000u;
    LFS(1, F_1);
    FS(4, F(4) + F(5));
    FS(2, F(3) * F(25));
    LFS(0, R(3) + 164);
    FS(1, F(28) - F(1));
    R(3) = R(27);
    FS(19, F(3) * F(4));
    FS(1, F(2) * F(1));
    FS(29, F(0) + F(1));
    FMR(18, 29);
    BL(0x8007B6C8u, hle_fn_80079780);
    R(4) = R(27) + 0x90000u;
    R(3) = gm_u32(DBG_C_M_BG_P);
    LFS(20, R(4) + 12);
    BL(0x8007B6D8u, hle_fn_80078EB0);
    LFS(7, F_1);
    R(3) = R(27) + 0x90000u;
    LFS(5, F_0_5);
    FS(2, F(7) / F(20));
    LFS(9, R(3) - 380);
    LFS(8, R(3) - 364);
    LFS(4, R(3) - 428);
    LFS(3, R(3) - 424);
    LFS(0, F_16);
    FS(6, F(2) - F(1));
    FS(1, F(5) * F(9));
    FS(2, F(8) - F(9));
    FS(5, F(5) * F(6));
    FS(1, F(8) - F(1));
    FS(5, F(7) + F(5));
    FS(0, F(0) + F(1));
    FS(4, F(4) * F(5));
    FS(1, F(3) * F(5));
    FS(3, F(8) - F(4));
    FS(4, F(1) + F(2));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 0)) FMR(3, 0);
    R(3) = R(27) + 0x90000u;
    LFS(0, F_0_5);
    LFS(1, R(3) - 380);
    LFS(2, R(3) - 364);
    FS(1, F(0) * F(1));
    LFS(0, F_16);
    FS(1, F(2) - F(1));
    FS(0, F(1) - F(0));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 1)) FMR(4, 0);
    cr_fcmp(ctx, 0, F(19), F(3));
    if (!CR_BIT(ctx, 1)) {
        cr_fcmp(ctx, 0, F(19), F(4));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(27) + 0x90000u;
            FS(1, F(4) - F(19));
            LFS(0, R(3) + 168);
            FS(0, F(0) - F(1));
            STFS(R(3) + 168, 0);
        }
    } else {
        R(3) = R(27) + 0x90000u;
        FS(1, F(19) - F(3));
        LFS(0, R(3) + 168);
        FS(0, F(0) + F(1));
        STFS(R(3) + 168, 0);
    }
    R(3) = R(27) + 0x90000u;
    FS(0, F(25) * F(28));
    LFS(2, R(3) + 168);
    FS(29, F(29) + F(2));
    STFS(R(3) - 360, 29);
    cr_fcmp(ctx, 0, F(29), F(26));
    FS(0, F(29) - F(0));
    if (!CR_BIT(ctx, 1)) {
        cr_fcmp(ctx, 0, F(0), F(27));
        if (CR_BIT(ctx, 0)) {
            FS(0, F(27) - F(0));
            FS(1, F(29) + F(0));
            FS(0, F(2) + F(0));
            STFS(R(3) - 360, 1);
            STFS(R(3) + 168, 0);
        }
    } else {
        FS(0, F(29) - F(26));
        FS(1, F(29) - F(0));
        FS(0, F(2) - F(0));
        STFS(R(3) - 360, 1);
        STFS(R(3) + 168, 0);
    }
    R(4) = R(27) + 0x90000u;
    R(0) = 0;
    gm_set_u8(R(4) + 34, R(0));
    R(3) = R(27);
    LFS(22, R(4) - 360);
    BL(0x8007B808u, hle_fn_8007E0E0);
    LFS(0, F_M999999);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(3) = R(27);
        LFS(19, R(4) + 60);
        BL(0x8007B824u, hle_fn_8007E0E0);
        cr_fcmp(ctx, 0, F(19), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27) + 0x90000u;
            R(0) = 1;
            gm_set_u8(R(3) + 34, R(0));
        } else {
            R(3) = R(27);
            BL(0x8007B838u, hle_fn_8007E0E0);
            cr_fcmp(ctx, 0, F(22), F(1));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(27) + 0x90000u;
                LFS(20, GLOBALSCREENHEIGHT);
                LFS(19, R(3) - 400);
                R(3) = R(27);
                BL(0x8007B854u, hle_fn_8007E0E0);
                FS(0, F(19) - F(1));
                R(3) = R(27);
                ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                FS(19, F(0) / F(20));
                BL(0x8007B868u, hle_fn_80078540);
                if (CMPS(R(3), 0) == 0) {
                    cr_fcmp(ctx, 0, F(19), F(28));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(27);
                        BL(0x8007B884u, hle_fn_8007E0E0);
                        FMR(22, 1);
                    }
                }
            }
        }
    }
    R(3) = R(27) + 0x90000u;
    LFS(0, R(3) - 380);
    LFS(1, R(3) + 60);
    LFS(2, R(3) + 56);
    FS(3, F(1) + F(0));
    cr_fcmp(ctx, 0, F(22), F(3));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(22), F(2));
        if (CR_BIT(ctx, 1)) {
            FS(1, F(22) - F(2));
            LFS(0, R(3) + 168);
            FMR(22, 2);
            FS(0, F(0) - F(1));
            STFS(R(3) + 168, 0);
        }
    } else {
        FS(1, F(3) - F(22));
        LFS(0, R(3) + 168);
        FMR(22, 3);
        FS(0, F(0) + F(1));
        STFS(R(3) + 168, 0);
    }
    R(3) = R(27) + 0x90000u;
    R(0) = gm_u8(R(3) + 254);
    if (CMPU(R(0), 0x6u) == 0) {
        LFS(0, F_0_BD10);
        FMR(22, 3);
        STFS(R(3) + 168, 0);
    }
    R(3) = R(27) + 0x90000u;
    R(0) = gm_u8(R(3) + 2508);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u8(R(31) + 4621);
        cr_cmp_u(ctx, 0, R(3), 0x25u);
        int go4 = 0;
        if (!CR_BIT(ctx, 2)) {
            go4 = 1;
        } else {
            R(0) = gm_u8(R(31) + 4625);
            if (CMPU(R(0), 0x2u) != 0) go4 = 1;
        }
        if (go4) {
            if (CMPU(R(3), 0x17u) != 0) {
                R(3) = R(27) + 0x90000u;
                LFS(22, R(3) + 2512);
                FS(0, F(22) - F(18));
                STFS(R(3) + 168, 0);
            }
        }
        R(3) = R(27) + 0x90000u;
        R(0) = 1;
        gm_set_u8(R(3) + 2508, R(0));
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(27) + 0x90000u;
        STFS(R(3) - 364, 22);
    } else {
        R(3) = R(27);
        BL(0x8007B960u, hle_fn_8007E0E0);
        LFS(0, F_M999999);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            FMR(1, 22);
            R(3) = R(27) + 0x90000u;
            LFS(2, F_16);
            R(3) = R(3) - 364;
            BL(0x8007B990u, fn_8015F470);
        } else {
            R(3) = R(27) + 0x90000u;
            STFS(R(3) - 364, 22);
        }
    }
    R(3) = R(27) + 0x90000u;
    R(0) = gm_u8(R(3) + 279);
    if (CMPS(R(0), 0) != 0) {
        LFS(2, R(3) - 384);
        LFS(0, F_0_5);
        LFS(1, R(3) + 284);
        FS(0, F(0) * F(2));
        LFS(2, R(3) + 288);
        LFS(3, R(3) - 380);
        FS(0, F(1) - F(0));
        FS(1, F(2) + F(3));
        STFS(R(3) - 368, 0);
        STFS(R(3) - 364, 1);
    }
    R(3) = R(27) + 0x90000u;
    R(0) = gm_u8(R(3) + 198);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(3) - 368);
        LFS(1, R(3) - 364);
        STFS(R(3) + 172, 0);
        STFS(R(3) + 176, 1);
    }
    R(11) = R(1) + 64;
}

/* 0x8007BA70: not read further: dBg_c (its fields past 0x90000, by use); calls dBg_c::getLeftLimit,
 * dBg_c::getRightLimit; uses dBgParameter_c::ms_Instance_p, dScStage_c::m_loopType */
static void bg_7ba70(GM_CTX) {
    I2_FN(0x8007BA70u);
    LFS(2, R(4) + 4);
    R(5) = R(3) + 0x90000u;
    LFS(0, R(4) + 0);
    NV_R(31, R(3));
    R(0) = gm_u8(R(5) + 121);
    STFS(R(1) + 20, 2);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    LFS(31, R(5) - 384);
    STFS(R(1) + 8, 0);
    int go1 = 0;
    if (CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        R(0) = gm_u8(R(5) + 122);
        if (CMPU(R(0), 0x2u) != 0) {
            R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            LFS(0, F_112);
            LFS(1, R(4) + 120);
            FS(0, F(0) - F(1));
            FS(0, F(31) - F(0));
        } else {
            go1 = 1;
        }
    }
    if (go1) {
        R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        LFS(0, F_112);
        LFS(1, R(4) + 120);
        LFS(2, R(1) + 8);
        FS(0, F(0) - F(1));
    }
    FS(30, F(2) - F(0));
    R(3) = R(3) + 0x90000u;
    LFS(2, R(3) - 368);
    LFS(1, F_6);
    FS(3, F(30) - F(2));
    cr_fcmp(ctx, 0, F(3), F(1));
    if (!CR_BIT(ctx, 1)) {
        LFS(0, F_M6);
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 0)) FS(30, F(2) - F(1));
    } else {
        FS(30, F(1) + F(2));
    }
    R(3) = R(31);
    BL(0x8007BB34u, hle_getLeftLimit__5dBg_cFv);
    FMR(29, 1);
    R(3) = R(31);
    BL(0x8007BB40u, hle_getRightLimit__5dBg_cFv);
    R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    FS(0, F(1) - F(31));
    if (CMPS(R(0), 2) != 0) {
        cr_fcmp(ctx, 0, F(30), F(29));
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(30), F(0));
            if (CR_BIT(ctx, 1)) FMR(30, 0);
        } else {
            FMR(30, 29);
        }
    }
    R(3) = R(31) + 0x90000u;
    STFS(R(3) - 368, 30);
}

/* 0x8007BBA0: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_7bba0(GM_CTX) {
    LFS(1, F_64);
    R(5) = R(3) + 0x90000u;
    LFS(0, R(4) + 8);
    LFS(2, R(5) - 364);
    FS(1, F(0) + F(1));
    LFS(0, F_M6);
    FS(3, F(1) - F(2));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, F_6);
        FS(1, F(2) - F(0));
    }
    R(3) = R(3) + 0x90000u;
    LFS(0, R(3) + 56);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) FMR(1, 0);
}

/* 0x8007BBF0: not read further: dBg_c (its fields past 0x90000, by use); uses
 * dBgParameter_c::ms_Instance_p */
static void bg_7bbf0(GM_CTX) {
    R(6) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(5) = R(3) + 0x90000u;
    LFS(0, F_32);
    LFS(2, R(6) + 68);
    LFS(1, R(4) + 12);
    FS(4, F(2) - F(0));
    LFS(3, R(5) - 364);
    LFS(0, F_6);
    FS(1, F(1) + F(4));
    FS(4, F(1) - F(3));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 1)) FS(1, F(0) + F(3));
    R(3) = R(3) + 0x90000u;
    LFS(0, R(3) + 60);
    FS(0, F(2) + F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) FMR(1, 0);
}

/* 0x8007BC40: not read further: calls dBg_c::getLeftLimit, dBg_c::getRightLimit; uses
 * dBgParameter_c::ms_Instance_p, GlobalScreenWidth */
static void bg_7bc40(GM_CTX) {
    I2_FN(0x8007BC40u);
    LFS(30, R(4) + 0);
    LFS(29, R(4) + 4);
    FMR(28, 1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8007BC8Cu, hle_getLeftLimit__5dBg_cFv);
    FMR(31, 1);
    R(3) = R(30);
    BL(0x8007BC98u, hle_getRightLimit__5dBg_cFv);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(0, F_112);
    LFS(2, R(3) + 120);
    FS(3, F(0) - F(2));
    FS(0, F(31) + F(3));
    FMR(4, 3);
    cr_fcmp(ctx, 0, F(30), F(0));
    if (CR_BIT(ctx, 0)) FS(3, F(30) - F(31));
    LFS(2, R(3) + 120);
    LFS(0, F_112);
    FS(0, F(0) - F(2));
    FS(0, F(1) - F(0));
    cr_fcmp(ctx, 0, F(29), F(0));
    if (CR_BIT(ctx, 1)) FS(4, F(1) - F(29));
    LFS(1, GLOBALSCREENWIDTH);
    FS(0, F(3) + F(4));
    LFS(2, R(31) + 0);
    FS(1, F(28) * F(1));
    LFS(3, R(31) + 4);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x8007BD40: not read further: dBg_c (its fields past 0x90000, by use); calls dBg_c::getLeftLimit,
 * dBg_c::getRightLimit; uses GlobalScreenWidth, GlobalScreenHeight */
static void bg_7bd40(GM_CTX) {
    I2_FN(0x8007BD40u);
    LFS(0, F_1);
    FMR(31, 2);
    FMR(30, 1);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 0);
    R(3) = R(30);
    LFS(28, GLOBALSCREENWIDTH);
    LFS(27, GLOBALSCREENHEIGHT);
    BL(0x8007BDB0u, hle_getLeftLimit__5dBg_cFv);
    FMR(29, 1);
    R(3) = R(30);
    BL(0x8007BDBCu, hle_getRightLimit__5dBg_cFv);
    LFS(6, F_112);
    R(3) = R(30) + 0x90000u;
    LFS(0, R(31) + 0);
    LFS(4, R(31) + 4);
    FMR(7, 6);
    FS(5, F(0) - F(6));
    LFS(2, R(3) + 56);
    FS(4, F(6) + F(4));
    LFS(3, R(3) + 60);
    cr_fcmp(ctx, 0, F(5), F(29));
    if (CR_BIT(ctx, 0)) FS(6, F(0) - F(29));
    cr_fcmp(ctx, 0, F(4), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + 4);
        FS(7, F(1) - F(0));
    }
    LFS(1, R(31) + 0);
    LFS(4, R(31) + 4);
    LFS(0, F_1);
    FS(1, F(4) - F(1));
    FS(1, F(6) + F(1));
    FS(1, F(7) + F(1));
    FS(4, F(1) / F(28));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(4), F(30));
        if (CR_BIT(ctx, 1)) FMR(4, 30);
    } else {
        FMR(4, 0);
    }
    LFS(6, F_88);
    LFS(0, R(31) + 8);
    LFS(7, F_80);
    FS(5, F(6) + F(0));
    LFS(1, R(31) + 12);
    FS(1, F(1) - F(7));
    cr_fcmp(ctx, 0, F(5), F(2));
    if (CR_BIT(ctx, 1)) FS(6, F(2) - F(0));
    cr_fcmp(ctx, 0, F(1), F(3));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + 12);
        FS(7, F(0) - F(3));
    }
    LFS(1, R(31) + 12);
    LFS(2, R(31) + 8);
    LFS(0, F_1);
    FS(1, F(2) - F(1));
    FS(1, F(6) + F(1));
    FS(1, F(7) + F(1));
    FS(1, F(1) * F(31));
    FS(1, F(1) / F(27));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(1), F(30));
        if (CR_BIT(ctx, 1)) FMR(1, 30);
    } else {
        FMR(1, 0);
    }
    STFS(R(29) + 0, 4);
    STFS(R(29) + 4, 1);
}

/* 0x8007BEF0: not read further: dBg_c (its fields past 0x90000, by use); calls
 * daPyMng_c::getPlayerSetPos, fn_80079710, fn_8007A6C0, fn_8005FD20; uses dScStage_c::m_instance,
 * dBgParameter_c::ms_Instance_p */
static void bg_7bef0(GM_CTX) {
    I2_FN(0x8007BEF0u);
    LFS(31, F_1000000);
    LFS(30, F_M1000000);
    FMR(29, 30);
    FMR(28, 31);
    NV_R(31, R(3));
    NV_R(28, 0);
    NV_R(29, gm_u32(DSCSTAGE_C_M_INSTANCE));
    NV_R(30, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    for (;;) {
        R(4) = gm_u8(R(29) + 4622);
        R(3) = R(1) + 32;
        R(5) = gm_u8(R(29) + 4625);
        BL(0x8007BF5Cu, hle_getPlayerSetPos__9daPyMng_cFUcUc);
        LFS(0, R(1) + 32);
        LFS(1, R(1) + 36);
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) FMR(31, 0);
        cr_fcmp(ctx, 0, F(0), F(30));
        if (CR_BIT(ctx, 1)) FMR(30, 0);
        cr_fcmp(ctx, 0, F(1), F(29));
        if (CR_BIT(ctx, 1)) FMR(29, 1);
        cr_fcmp(ctx, 0, F(1), F(28));
        if (CR_BIT(ctx, 0)) FMR(28, 1);
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(4) = R(31) + 0x90000u;
    LFS(0, F_0_BD10);
    R(0) = 0;
    STFS(R(4) + 2572, 31);
    R(3) = R(1) + 20;
    STFS(R(4) + 2576, 30);
    STFS(R(4) + 2580, 29);
    STFS(R(4) + 2584, 28);
    STFS(R(4) + 2520, 31);
    STFS(R(4) + 2524, 30);
    STFS(R(4) + 2528, 29);
    STFS(R(4) + 2532, 28);
    gm_set_u32(R(4) + 100, R(0));
    STFS(R(4) + 104, 0);
    STFS(R(4) + 108, 0);
    STFS(R(4) + 112, 0);
    STFS(R(4) + 116, 0);
    R(4) = gm_u8(R(29) + 4622);
    R(5) = gm_u8(R(29) + 4625);
    BL(0x8007BFF0u, hle_getPlayerSetPos__9daPyMng_cFUcUc);
    LFS(3, R(1) + 24);
    R(4) = R(31) + 0x90000u;
    LFS(2, F_80);
    R(3) = R(31);
    LFS(1, F_72);
    LFS(0, F_0_BD10);
    STFS(R(4) + 96, 3);
    STFS(R(4) - 428, 2);
    STFS(R(4) - 424, 1);
    STFS(R(4) - 416, 0);
    BL(0x8007C01Cu, hle_fn_80079710);
    R(0) = gm_u8(R(29) + 4620);
    if (CMPU(R(0), 0x7u) == 0) {
        R(0) = gm_u8(R(29) + 4621);
        if (CMPU(R(0), 0x6u) == 0) {
            R(3) = R(31) + 0x90000u;
            LFS(0, F_4);
            LFS(1, R(3) - 440);
            FS(0, F(1) + F(0));
            STFS(R(3) - 440, 0);
        }
    }
    R(3) = R(31);
    R(4) = R(1) + 20;
    R(5) = 1;
    BL(0x8007C058u, hle_fn_8007A6C0);
    R(3) = R(31) + 0x90000u;
    LFS(0, F_0_5);
    LFS(2, R(3) - 372);
    R(0) = 0;
    LFS(1, R(3) - 376);
    STFS(R(3) - 364, 2);
    STFS(R(3) - 368, 1);
    STFS(R(30) + 56, 1);
    LFS(1, R(3) - 372);
    STFS(R(30) + 60, 1);
    LFS(3, R(3) - 392);
    LFS(2, R(3) - 372);
    LFS(4, R(3) - 388);
    FS(1, F(0) * F(3));
    STFS(R(3) + 2512, 2);
    STFS(R(3) - 380, 4);
    STFS(R(3) - 384, 3);
    STFS(R(30) + 64, 3);
    LFS(2, R(3) - 388);
    STFS(R(30) + 68, 2);
    FS(0, F(0) * F(2));
    LFS(2, R(30) + 56);
    FS(1, F(2) + F(1));
    STFS(R(30) + 72, 1);
    LFS(1, R(30) + 60);
    FS(0, F(1) - F(0));
    STFS(R(30) + 76, 0);
    gm_set_u8(R(3) + 35, R(0));
    gm_set_u8(R(3) + 36, R(0));
    gm_set_u8(R(3) + 37, R(0));
    BL(0x8007C0D4u, hle_fn_8005FD20);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 0x90000u;
        LFS(0, R(3) - 372);
        STFS(R(3) + 164, 0);
    }
    LFS(1, F_0_BD10);
    R(4) = R(31) + 0x90000u;
    LFS(3, F_1);
    R(5) = 0;
    LFS(2, F_M1);
    F(0) = frsp(F(1));
    gm_set_u32(R(4) + 140, R(5));
    R(6) = R(31);
    R(7) = 0;
    R(0) = 8;
    STFS(R(4) + 136, 3);
    gm_set_u8(R(4) + 148, R(5));
    STFS(R(4) + 152, 2);
    STFS(R(4) + 156, 3);
    STFS(R(4) + 160, 3);
    STFS(R(4) + 168, 1);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(1) + 64, 1);
    LFS(2, R(3) + 56);
    STFS(R(4) - 344, 2);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(1) + 68, 1);
    LFS(2, R(3) + 60);
    STFS(R(4) - 340, 2);
    STFS(R(1) + 72, 1);
    STFS(R(1) + 76, 1);
    STFS(R(1) + 80, 1);
    STFS(R(1) + 84, 1);
    STFS(R(1) + 88, 1);
    STFS(R(1) + 92, 1);
    STFS(R(1) + 96, 1);
    STFS(R(1) + 100, 1);
    STFS(R(1) + 104, 1);
    STFS(R(1) + 108, 1);
    STFS(R(1) + 112, 1);
    STFS(R(1) + 116, 1);
    STFS(R(1) + 120, 1);
    STFS(R(1) + 124, 1);
    gm_set_u16(R(1) + 128, R(5));
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(3) = R(6);
        R(8) = 0;
        for (;;) {
            R(4) = R(3);
            ctx->ctr = R(0);
            for (;;) {
                STFS(R(4) + 4216, 0);
                STFS(R(4) + 4220, 0);
                STFS(R(4) + 4224, 0);
                STFS(R(4) + 4228, 0);
                STFS(R(4) + 4232, 0);
                STFS(R(4) + 4236, 0);
                STFS(R(4) + 4240, 0);
                STFS(R(4) + 4244, 0);
                STFS(R(4) + 4248, 0);
                STFS(R(4) + 4252, 0);
                STFS(R(4) + 4256, 0);
                STFS(R(4) + 4260, 0);
                STFS(R(4) + 4264, 0);
                STFS(R(4) + 4268, 0);
                STFS(R(4) + 4272, 0);
                STFS(R(4) + 4276, 0);
                gm_set_u16(R(4) + 4280, R(5));
                STFS(R(4) + 4284, 0);
                STFS(R(4) + 4288, 0);
                STFS(R(4) + 4292, 0);
                STFS(R(4) + 4296, 0);
                STFS(R(4) + 4300, 0);
                STFS(R(4) + 4304, 0);
                STFS(R(4) + 4308, 0);
                STFS(R(4) + 4312, 0);
                STFS(R(4) + 4316, 0);
                STFS(R(4) + 4320, 0);
                STFS(R(4) + 4324, 0);
                STFS(R(4) + 4328, 0);
                STFS(R(4) + 4332, 0);
                STFS(R(4) + 4336, 0);
                STFS(R(4) + 4340, 0);
                STFS(R(4) + 4344, 0);
                gm_set_u16(R(4) + 4348, R(5));
                R(4) = R(4) + 136;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
            R(8) = R(8) + 1;
            R(3) = R(3) + 1088;
            if (CMPS(R(8), 8) >= 0) break;
            GM_LOOP();
        }
        R(7) = R(7) + 1;
        R(6) = R(6) + 8704;
        if (CMPS(R(7), 64) >= 0) break;
        GM_LOOP();
    }
    LFS(1, F_0_BD10);
    R(4) = 0;
    R(5) = 99;
    STFS(R(1) + 44, 1);
    F(0) = frsp(F(1));
    R(6) = R(31);
    STFS(R(1) + 48, 1);
    R(8) = 0;
    R(0) = 4;
    STFS(R(1) + 52, 1);
    STFS(R(1) + 56, 1);
    gm_set_u8(R(1) + 60, R(5));
    gm_set_u8(R(1) + 61, R(4));
    gm_set_u8(R(1) + 62, R(4));
    for (;;) {
        R(7) = R(6);
        ctx->ctr = R(0);
        for (;;) {
            R(3) = R(7) + 0x90000u;
            R(7) = R(7) + 20;
            STFS(R(3) - 28552, 0);
            STFS(R(3) - 28548, 0);
            STFS(R(3) - 28544, 0);
            STFS(R(3) - 28540, 0);
            gm_set_u8(R(3) - 28536, R(5));
            gm_set_u8(R(3) - 28535, R(4));
            gm_set_u8(R(3) - 28534, R(4));
            R(3) = R(7) + 0x90000u;
            R(7) = R(7) + 20;
            STFS(R(3) - 28552, 0);
            STFS(R(3) - 28548, 0);
            STFS(R(3) - 28544, 0);
            STFS(R(3) - 28540, 0);
            gm_set_u8(R(3) - 28536, R(5));
            gm_set_u8(R(3) - 28535, R(4));
            gm_set_u8(R(3) - 28534, R(4));
            R(3) = R(7) + 0x90000u;
            R(7) = R(7) + 20;
            STFS(R(3) - 28552, 0);
            STFS(R(3) - 28548, 0);
            STFS(R(3) - 28544, 0);
            STFS(R(3) - 28540, 0);
            gm_set_u8(R(3) - 28536, R(5));
            gm_set_u8(R(3) - 28535, R(4));
            gm_set_u8(R(3) - 28534, R(4));
            R(3) = R(7) + 0x90000u;
            R(7) = R(7) + 20;
            STFS(R(3) - 28552, 0);
            STFS(R(3) - 28548, 0);
            STFS(R(3) - 28544, 0);
            STFS(R(3) - 28540, 0);
            gm_set_u8(R(3) - 28536, R(5));
            gm_set_u8(R(3) - 28535, R(4));
            gm_set_u8(R(3) - 28534, R(4));
            R(3) = R(7) + 0x90000u;
            R(7) = R(7) + 20;
            STFS(R(3) - 28552, 0);
            STFS(R(3) - 28548, 0);
            STFS(R(3) - 28544, 0);
            STFS(R(3) - 28540, 0);
            gm_set_u8(R(3) - 28536, R(5));
            gm_set_u8(R(3) - 28535, R(4));
            gm_set_u8(R(3) - 28534, R(4));
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
        R(8) = R(8) + 1;
        R(6) = R(6) + 400;
        if (CMPS(R(8), 64) >= 0) break;
        GM_LOOP();
    }
    LFS(1, F_0_BD10);
    R(5) = 255;
    R(3) = R(31) + 0x90000u;
    R(4) = 0;
    F(0) = frsp(F(1));
    R(0) = 6;
    R(6) = R(31);
    STFS(R(1) + 8, 1);
    R(8) = 0;
    R(7) = 255;
    STFS(R(1) + 12, 1);
    gm_set_u8(R(1) + 16, R(5));
    gm_set_u32(R(3) - 2952, R(4));
    gm_set_u32(R(3) - 2948, R(4));
    ctx->ctr = R(0);
    for (;;) {
        R(3) = R(6) + 0x90000u;
        R(6) = R(6) + 96;
        STFS(R(3) - 2944, 0);
        R(8) = R(8) + 16;
        STFS(R(3) - 2940, 0);
        gm_set_u8(R(3) - 2936, R(7));
        STFS(R(3) - 2932, 0);
        STFS(R(3) - 2928, 0);
        gm_set_u8(R(3) - 2924, R(7));
        STFS(R(3) - 2920, 0);
        STFS(R(3) - 2916, 0);
        gm_set_u8(R(3) - 2912, R(7));
        STFS(R(3) - 2908, 0);
        STFS(R(3) - 2904, 0);
        gm_set_u8(R(3) - 2900, R(7));
        STFS(R(3) - 2896, 0);
        STFS(R(3) - 2892, 0);
        gm_set_u8(R(3) - 2888, R(7));
        STFS(R(3) - 2884, 0);
        STFS(R(3) - 2880, 0);
        gm_set_u8(R(3) - 2876, R(7));
        STFS(R(3) - 2872, 0);
        STFS(R(3) - 2868, 0);
        gm_set_u8(R(3) - 2864, R(7));
        STFS(R(3) - 2860, 0);
        STFS(R(3) - 2856, 0);
        gm_set_u8(R(3) - 2852, R(7));
        R(3) = R(6) + 0x90000u;
        R(6) = R(6) + 96;
        STFS(R(3) - 2944, 0);
        STFS(R(3) - 2940, 0);
        gm_set_u8(R(3) - 2936, R(7));
        STFS(R(3) - 2932, 0);
        STFS(R(3) - 2928, 0);
        gm_set_u8(R(3) - 2924, R(7));
        STFS(R(3) - 2920, 0);
        STFS(R(3) - 2916, 0);
        gm_set_u8(R(3) - 2912, R(7));
        STFS(R(3) - 2908, 0);
        STFS(R(3) - 2904, 0);
        gm_set_u8(R(3) - 2900, R(7));
        STFS(R(3) - 2896, 0);
        STFS(R(3) - 2892, 0);
        gm_set_u8(R(3) - 2888, R(7));
        STFS(R(3) - 2884, 0);
        STFS(R(3) - 2880, 0);
        gm_set_u8(R(3) - 2876, R(7));
        STFS(R(3) - 2872, 0);
        STFS(R(3) - 2868, 0);
        gm_set_u8(R(3) - 2864, R(7));
        STFS(R(3) - 2860, 0);
        STFS(R(3) - 2856, 0);
        gm_set_u8(R(3) - 2852, R(7));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(5) = (int32_t)R(8) * 12;
    R(3) = R(31) + 0x90000u;
    LFS(1, R(1) + 8);
    R(0) = 6;
    LFS(0, R(1) + 12);
    R(4) = R(31);
    R(3) = R(3) + R(5);
    R(8) = gm_u8(R(1) + 16);
    STFS(R(3) - 2944, 1);
    R(5) = 0;
    STFS(R(3) - 2940, 0);
    gm_set_u8(R(3) - 2936, R(8));
    STFS(R(3) - 2932, 1);
    STFS(R(3) - 2928, 0);
    gm_set_u8(R(3) - 2924, R(8));
    STFS(R(3) - 2920, 1);
    STFS(R(3) - 2916, 0);
    gm_set_u8(R(3) - 2912, R(8));
    STFS(R(3) - 2908, 1);
    STFS(R(3) - 2904, 0);
    gm_set_u8(R(3) - 2900, R(8));
    ctx->ctr = R(0);
    for (;;) {
        R(3) = R(4) + 0x90000u;
        R(4) = R(4) + 96;
        STFS(R(3) - 1744, 1);
        R(5) = R(5) + 16;
        STFS(R(3) - 1740, 0);
        gm_set_u8(R(3) - 1736, R(7));
        STFS(R(3) - 1732, 1);
        STFS(R(3) - 1728, 0);
        gm_set_u8(R(3) - 1724, R(7));
        STFS(R(3) - 1720, 1);
        STFS(R(3) - 1716, 0);
        gm_set_u8(R(3) - 1712, R(7));
        STFS(R(3) - 1708, 1);
        STFS(R(3) - 1704, 0);
        gm_set_u8(R(3) - 1700, R(7));
        STFS(R(3) - 1696, 1);
        STFS(R(3) - 1692, 0);
        gm_set_u8(R(3) - 1688, R(7));
        STFS(R(3) - 1684, 1);
        STFS(R(3) - 1680, 0);
        gm_set_u8(R(3) - 1676, R(7));
        STFS(R(3) - 1672, 1);
        STFS(R(3) - 1668, 0);
        gm_set_u8(R(3) - 1664, R(7));
        STFS(R(3) - 1660, 1);
        STFS(R(3) - 1656, 0);
        gm_set_u8(R(3) - 1652, R(7));
        R(3) = R(4) + 0x90000u;
        R(4) = R(4) + 96;
        STFS(R(3) - 1744, 1);
        STFS(R(3) - 1740, 0);
        gm_set_u8(R(3) - 1736, R(7));
        STFS(R(3) - 1732, 1);
        STFS(R(3) - 1728, 0);
        gm_set_u8(R(3) - 1724, R(7));
        STFS(R(3) - 1720, 1);
        STFS(R(3) - 1716, 0);
        gm_set_u8(R(3) - 1712, R(7));
        STFS(R(3) - 1708, 1);
        STFS(R(3) - 1704, 0);
        gm_set_u8(R(3) - 1700, R(7));
        STFS(R(3) - 1696, 1);
        STFS(R(3) - 1692, 0);
        gm_set_u8(R(3) - 1688, R(7));
        STFS(R(3) - 1684, 1);
        STFS(R(3) - 1680, 0);
        gm_set_u8(R(3) - 1676, R(7));
        STFS(R(3) - 1672, 1);
        STFS(R(3) - 1668, 0);
        gm_set_u8(R(3) - 1664, R(7));
        STFS(R(3) - 1660, 1);
        STFS(R(3) - 1656, 0);
        gm_set_u8(R(3) - 1652, R(7));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = (int32_t)R(5) * 12;
    R(5) = R(31) + 0x90000u;
    LFS(2, R(1) + 8);
    R(0) = 2;
    LFS(1, R(1) + 12);
    R(6) = R(31);
    R(3) = R(5) + R(3);
    LFS(0, F_0_BD10);
    STFS(R(3) - 1744, 2);
    R(4) = 0;
    R(9) = 0;
    STFS(R(3) - 1740, 1);
    gm_set_u8(R(3) - 1736, R(8));
    STFS(R(3) - 1732, 2);
    STFS(R(3) - 1728, 1);
    gm_set_u8(R(3) - 1724, R(8));
    STFS(R(3) - 1720, 2);
    STFS(R(3) - 1716, 1);
    gm_set_u8(R(3) - 1712, R(8));
    STFS(R(3) - 1708, 2);
    STFS(R(3) - 1704, 1);
    gm_set_u8(R(3) - 1700, R(8));
    STFS(R(5) + 272, 0);
    gm_set_u8(R(5) + 276, R(4));
    gm_set_u8(R(5) + 277, R(4));
    gm_set_u8(R(5) + 278, R(4));
    gm_set_u8(R(5) + 279, R(4));
    gm_set_u8(R(5) + 280, R(4));
    STFS(R(5) + 284, 0);
    STFS(R(5) + 288, 0);
    STFS(R(5) + 296, 0);
    STFS(R(5) + 300, 0);
    ctx->ctr = R(0);
    for (;;) {
        R(3) = R(6) + 0x90000u;
        R(5) = R(31) + R(9);
        STFS(R(3) + 304, 0);
        R(7) = R(5) + 0x90000u;
        R(9) = R(9) + 5;
        R(6) = R(6) + 20;
        gm_set_u8(R(7) + 464, R(4));
        R(5) = R(31) + R(9);
        R(9) = R(9) + 5;
        gm_set_u8(R(7) + 484, R(4));
        STFS(R(3) + 308, 0);
        gm_set_u8(R(7) + 465, R(4));
        gm_set_u8(R(7) + 485, R(4));
        STFS(R(3) + 312, 0);
        gm_set_u8(R(7) + 466, R(4));
        gm_set_u8(R(7) + 486, R(4));
        STFS(R(3) + 316, 0);
        gm_set_u8(R(7) + 467, R(4));
        gm_set_u8(R(7) + 487, R(4));
        STFS(R(3) + 320, 0);
        R(3) = R(6) + 0x90000u;
        R(6) = R(6) + 20;
        gm_set_u8(R(7) + 468, R(4));
        gm_set_u8(R(7) + 488, R(4));
        R(7) = R(5) + 0x90000u;
        STFS(R(3) + 304, 0);
        gm_set_u8(R(7) + 464, R(4));
        gm_set_u8(R(7) + 484, R(4));
        STFS(R(3) + 308, 0);
        gm_set_u8(R(7) + 465, R(4));
        gm_set_u8(R(7) + 485, R(4));
        STFS(R(3) + 312, 0);
        gm_set_u8(R(7) + 466, R(4));
        gm_set_u8(R(7) + 486, R(4));
        STFS(R(3) + 316, 0);
        gm_set_u8(R(7) + 467, R(4));
        gm_set_u8(R(7) + 487, R(4));
        STFS(R(3) + 320, 0);
        gm_set_u8(R(7) + 468, R(4));
        gm_set_u8(R(7) + 488, R(4));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = 25;
    R(5) = R(31);
    LFS(0, F_0_BD10);
    R(7) = 0;
    R(3) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(4) = R(5) + 0x90000u;
        R(6) = R(31) + R(7);
        STFS(R(4) + 504, 0);
        R(6) = R(6) + 0x90000u;
        R(5) = R(5) + 32;
        R(7) = R(7) + 8;
        STFS(R(4) + 1304, 0);
        gm_set_u8(R(6) + 2104, R(3));
        gm_set_u8(R(6) + 2304, R(3));
        STFS(R(4) + 508, 0);
        STFS(R(4) + 1308, 0);
        gm_set_u8(R(6) + 2105, R(3));
        gm_set_u8(R(6) + 2305, R(3));
        STFS(R(4) + 512, 0);
        STFS(R(4) + 1312, 0);
        gm_set_u8(R(6) + 2106, R(3));
        gm_set_u8(R(6) + 2306, R(3));
        STFS(R(4) + 516, 0);
        STFS(R(4) + 1316, 0);
        gm_set_u8(R(6) + 2107, R(3));
        gm_set_u8(R(6) + 2307, R(3));
        STFS(R(4) + 520, 0);
        STFS(R(4) + 1320, 0);
        gm_set_u8(R(6) + 2108, R(3));
        gm_set_u8(R(6) + 2308, R(3));
        STFS(R(4) + 524, 0);
        STFS(R(4) + 1324, 0);
        gm_set_u8(R(6) + 2109, R(3));
        gm_set_u8(R(6) + 2309, R(3));
        STFS(R(4) + 528, 0);
        STFS(R(4) + 1328, 0);
        gm_set_u8(R(6) + 2110, R(3));
        gm_set_u8(R(6) + 2310, R(3));
        STFS(R(4) + 532, 0);
        STFS(R(4) + 1332, 0);
        gm_set_u8(R(6) + 2111, R(3));
        gm_set_u8(R(6) + 2311, R(3));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = R(31) + 0x90000u;
    LFS(0, F_1);
    R(0) = 0;
    gm_set_u16(R(3) + 2504, R(0));
    gm_set_u8(R(3) + 2506, R(0));
    gm_set_u8(R(3) + 2507, R(0));
    STFS(R(3) + 2516, 0);
}

/* 0x8007C7D0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_800789A0,
 * fn_80078B40; uses dScStage_c::m_loopType, dBgParameter_c::ms_Instance_p */
static void bg_7c7d0(GM_CTX) {
    I2_FN(0x8007C7D0u);
    R(4) = R(3) + 0x90000u;
    FMR(31, 1);
    NV_R(31, R(3));
    R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    LFS(29, R(4) - 352);
    if (CMPS(R(0), 2) == 0) {
        R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        LFS(30, R(4) + 56);
        BL(0x8007C830u, hle_fn_800789A0);
        cr_fcmp(ctx, 0, F(30), F(1));
        if (!CR_BIT(ctx, 0)) {
            R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            R(3) = R(31);
            LFS(28, R(4) + 64);
            LFS(30, R(4) + 56);
            BL(0x8007C8A8u, hle_fn_80078B40);
            FS(0, F(1) - F(28));
            cr_fcmp(ctx, 0, F(30), F(0));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(31);
                BL(0x8007C8BCu, hle_fn_800789A0);
                FMR(30, 1);
                R(3) = R(31);
                BL(0x8007C8C8u, hle_fn_80078B40);
                FS(1, F(1) - F(30));
                LFS(0, F_0_5);
                R(3) = R(31);
                FS(30, F(0) * F(1));
                BL(0x8007C8DCu, hle_fn_800789A0);
                R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
                FS(27, F(1) + F(30));
                R(3) = R(31);
                LFS(28, R(4) + 56);
                BL(0x8007C8F0u, hle_fn_80078B40);
                cr_fcmp(ctx, 0, F(28), F(1));
                if (CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(31), F(27));
                    if (CR_BIT(ctx, 0)) FS(31, F(31) + F(29));
                }
            }
        } else {
            R(3) = R(31);
            BL(0x8007C840u, hle_fn_800789A0);
            FMR(30, 1);
            R(3) = R(31);
            BL(0x8007C84Cu, hle_fn_80078B40);
            FS(1, F(1) - F(30));
            LFS(0, F_0_5);
            R(3) = R(31);
            FS(30, F(0) * F(1));
            BL(0x8007C860u, hle_fn_800789A0);
            R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            FS(27, F(1) + F(30));
            R(3) = R(31);
            LFS(30, R(4) + 64);
            LFS(28, R(4) + 56);
            BL(0x8007C878u, hle_fn_800789A0);
            FS(0, F(1) + F(30));
            cr_fcmp(ctx, 0, F(28), F(0));
            if (CR_BIT(ctx, 1)) {
                cr_fcmp(ctx, 0, F(31), F(27));
                if (CR_BIT(ctx, 1)) FS(31, F(31) - F(29));
            }
        }
    }
    FMR(1, 31);
}

/* 0x8007C950: not read further: calls fn_8007C7D0; uses dBg_c::m_bg_p */
static void bg_7c950(GM_CTX) {
    I2_FN(0x8007C950u);
    R(5) = R(3);
    NV_R(31, R(4));
    R(3) = gm_u32(DBG_C_M_BG_P);
    LFS(1, R(5) + 5420);
    BL(0x8007C97Cu, hle_fn_8007C7D0);
    FMR(31, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    LFS(1, R(31) + 5420);
    BL(0x8007C98Cu, hle_fn_8007C7D0);
    cr_fcmp(ctx, 0, F(31), F(1));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x8007C9C0: not read further: calls fn_8007C7D0; uses dBg_c::m_bg_p */
static void bg_7c9c0(GM_CTX) {
    I2_FN(0x8007C9C0u);
    R(5) = R(3);
    NV_R(31, R(4));
    R(3) = gm_u32(DBG_C_M_BG_P);
    LFS(1, R(5) + 5420);
    BL(0x8007C9ECu, hle_fn_8007C7D0);
    FMR(31, 1);
    R(3) = gm_u32(DBG_C_M_BG_P);
    LFS(1, R(31) + 5420);
    BL(0x8007C9FCu, hle_fn_8007C7D0);
    cr_fcmp(ctx, 0, F(31), F(1));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x8007CA30: not read further: a leaf (its arguments' fields only) */
static void bg_7ca30(GM_CTX) {
    LFS(1, R(3) + 5424);
    LFS(0, R(4) + 5424);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x8007CA50: not read further: a leaf (its arguments' fields only) */
static void bg_7ca50(GM_CTX) {
    LFS(1, R(3) + 5424);
    LFS(0, R(4) + 5424);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x8007CA70: not read further: a leaf (its arguments' fields only) */
static void bg_7ca70(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 0, R(0));
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x8007CA90: not read further: dBg_c (its fields past 0x90000, by use); calls
 * daPyMng_c::getPlayer, fn_8007CA70, fn_8007C7D0; uses dBg_c::m_bg_p; virtual calls */
static void bg_7ca90(GM_CTX) {
    I2_FN(0x8007CA90u);
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(31, R(1) + 8);
    NV_R(23, R(3) + 0x90000u);
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(22, 0);
    for (;;) {
        R(3) = R(28);
        BL(0x8007CAD4u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(31) + 0, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 5436);
            if (CMPS(R(0), 1) == 0) gm_set_u32(R(31) + 0, R(22));
            R(0) = gm_u8(R(3) + 5436);
            if (CMPS(R(0), 3) == 0) NV_R(29, R(29) + 1);
        }
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) NV_R(30, R(30) + 1);
        R(0) = gm_u8(R(23) + 121);
        if (CMPU(R(0), 0x1u) == 0) {
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 5436);
                if (CMPS(R(0), 3) == 0) gm_set_u32(R(31) + 0, R(22));
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(29));
    gm_set_u32(R(25) + 48, R(30));
    if (CR_BIT(ctx, 1)) {
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(0) = 0;
        NV_R(22, R(1) + 8);
        R(3) = R(3) + 0x90000u;
        NV_R(29, rotl32(R(26), 2) & 0x3FCu);
        gm_set_u8(R(3) + 2506, R(0));
        NV_R(28, D_802EF8B0);
        NV_R(30, 0);
        for (;;) {
            NV_R(31, R(30) + 1);
            NV_R(23, R(1) + 8);
            R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
            NV_R(23, R(23) + R(0));
            for (;;) {
                if (CMPS(R(31), 4) >= 0) break;
                GM_LOOP();
                R(3) = gm_u32(R(23) + 0);
                R(4) = gm_u32(R(22) + 0);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPS(R(4), 0) != 0) {
                        R(12) = gm_u32(R(28) + R(29));
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8007CBD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(22);
                            R(4) = R(23);
                            BL(0x8007CBE4u, hle_fn_8007CA70);
                        }
                    } else {
                        R(3) = R(22);
                        R(4) = R(23);
                        BL(0x8007CBC0u, hle_fn_8007CA70);
                    }
                }
                NV_R(23, R(23) + 4);
                NV_R(31, R(31) + 1);
            }
            NV_R(30, R(30) + 1);
            NV_R(22, R(22) + 4);
            if (CMPS(R(30), 3) >= 0) break;
            GM_LOOP();
        }
        R(0) = R(27) - 1;
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        NV_R(27, rotl32(R(0), 2) & 0xFFFFFFFCu);
        NV_R(22, R(1) + 8);
        NV_R(28, gm_u32(R(1) + 8));
        NV_R(23, gm_u32(R(22) + R(27)));
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(28), 0) != 0) {
                gm_set_u32(R(25) + 20, R(28));
                R(3) = R(24);
                LFS(1, R(28) + 5420);
                BL(0x8007CC54u, hle_fn_8007C7D0);
                STFS(R(25) + 4, 1);
                R(0) = gm_u32(R(28) + 5332);
                gm_set_u32(R(25) + 36, R(0));
            }
            R(0) = gm_u32(R(22) + R(27));
            if (CMPS(R(0), 0) != 0) {
                gm_set_u32(R(25) + 16, R(0));
                R(3) = R(24);
                LFS(1, R(23) + 5420);
                BL(0x8007CC7Cu, hle_fn_8007C7D0);
                STFS(R(25) + 0, 1);
                R(0) = gm_u32(R(23) + 5332);
                gm_set_u32(R(25) + 32, R(0));
            }
        } else {
            if (CMPS(R(26), 2) == 0) {
                if (CMPS(R(23), 0) != 0) {
                    gm_set_u32(R(25) + 20, R(23));
                    R(3) = R(24);
                    LFS(1, R(23) + 5420);
                    BL(0x8007CCA4u, hle_fn_8007C7D0);
                    STFS(R(25) + 4, 1);
                    R(0) = gm_u32(R(23) + 5332);
                    gm_set_u32(R(25) + 36, R(0));
                }
                R(0) = gm_u32(R(1) + 8);
                if (CMPS(R(0), 0) != 0) {
                    gm_set_u32(R(25) + 16, R(0));
                    R(3) = R(24);
                    LFS(1, R(28) + 5420);
                    BL(0x8007CCCCu, hle_fn_8007C7D0);
                    STFS(R(25) + 0, 1);
                    R(0) = gm_u32(R(28) + 5332);
                    gm_set_u32(R(25) + 32, R(0));
                }
            } else {
                if (CMPS(R(26), 1) == 0) {
                    if (CMPS(R(28), 0) != 0) {
                        gm_set_u32(R(25) + 24, R(28));
                        LFS(0, R(28) + 5424);
                        STFS(R(25) + 8, 0);
                        R(0) = gm_u32(R(28) + 5332);
                        gm_set_u32(R(25) + 40, R(0));
                    }
                    R(0) = gm_u32(R(22) + R(27));
                    if (CMPS(R(0), 0) != 0) {
                        gm_set_u32(R(25) + 28, R(0));
                        LFS(0, R(23) + 5424);
                        STFS(R(25) + 12, 0);
                        R(0) = gm_u32(R(23) + 5332);
                        gm_set_u32(R(25) + 44, R(0));
                    }
                } else {
                    if (CMPS(R(26), 3) == 0) {
                        if (CMPS(R(23), 0) != 0) {
                            gm_set_u32(R(25) + 24, R(23));
                            LFS(0, R(23) + 5424);
                            STFS(R(25) + 8, 0);
                            R(0) = gm_u32(R(23) + 5332);
                            gm_set_u32(R(25) + 40, R(0));
                        }
                        R(0) = gm_u32(R(1) + 8);
                        if (CMPS(R(0), 0) != 0) {
                            gm_set_u32(R(25) + 28, R(0));
                            LFS(0, R(28) + 5424);
                            STFS(R(25) + 12, 0);
                            R(0) = gm_u32(R(28) + 5332);
                            gm_set_u32(R(25) + 44, R(0));
                        }
                    }
                }
            }
        }
    } else {
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(0) = 1;
        R(3) = R(3) + 0x90000u;
        gm_set_u8(R(3) + 2506, R(0));
    }
    R(11) = R(1) + 64;
}

/* 0x8007CD70: not read further: dBg_c (its fields past 0x90000, by use); calls fn_802E8868,
 * fn_8015F140, dBg_c::getLeftLimit, dBg_c::getRightLimit; uses dBgParameter_c::ms_Instance_p,
 * TimeStopFlag, dScStage_c::m_exeFrame, dScStage_c::m_instance, dScStage_c::m_loopType,
 * dBg_c::m_bg_p */
static void bg_7cd70(GM_CTX) {
    I2_FN(0x8007CD70u);
    R(7) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    NV_R(29, R(3));
    R(0) = gm_u8(TIMESTOPFLAG);
    NV_R(30, R(4));
    LFS(0, R(7) + 64);
    NV_R(31, 0);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    LFS(30, R(7) + 56);
    LFS(29, R(7) + 60);
    STFS(R(1) + 32, 0);
    LFS(31, R(7) + 68);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        int go1 = 0;
        if (!CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
            if (CMPU(R(0), 0xAu) < 0) go1 = 1;
        }
        if (go1) {
            R(0) = gm_u32(R(5) + 32);
            gm_set_u32(R(4) + 32, R(0));
            R(0) = gm_u32(R(5) + 36);
            gm_set_u32(R(4) + 36, R(0));
            R(0) = gm_u32(R(5) + 40);
            gm_set_u32(R(4) + 40, R(0));
            R(0) = gm_u32(R(5) + 44);
            gm_set_u32(R(4) + 44, R(0));
            R(0) = gm_u32(R(5) + 48);
            gm_set_u32(R(4) + 48, R(0));
        }
        R(7) = gm_u32(R(4) + 48);
        R(0) = gm_u32(R(5) + 48);
        if (CMPS(R(7), (int32_t)R(0)) != 0) {
            R(7) = gm_u32(R(4) + 32);
            R(0) = gm_u32(R(5) + 32);
            if (CMPS(R(7), (int32_t)R(0)) != 0) {
                NV_R(31, 1);
            } else {
                R(7) = gm_u32(R(4) + 36);
                R(0) = gm_u32(R(5) + 36);
                if (CMPS(R(7), (int32_t)R(0)) != 0) {
                    NV_R(31, 1);
                } else {
                    R(7) = gm_u32(R(4) + 40);
                    R(0) = gm_u32(R(5) + 40);
                    if (CMPS(R(7), (int32_t)R(0)) != 0) {
                        NV_R(31, 1);
                    } else {
                        R(7) = gm_u32(R(4) + 44);
                        R(0) = gm_u32(R(5) + 44);
                        if (CMPS(R(7), (int32_t)R(0)) != 0) NV_R(31, 1);
                    }
                }
            }
        }
        R(0) = gm_u32(R(5) + 32);
        NV_R(26, 0);
        gm_set_u32(R(4) + 32, R(0));
        LFS(0, R(4) + 0);
        R(0) = gm_u32(R(5) + 36);
        gm_set_u32(R(4) + 36, R(0));
        LFS(1, F_0_5);
        R(0) = gm_u32(R(5) + 40);
        gm_set_u32(R(4) + 40, R(0));
        LFS(4, F_32);
        R(0) = gm_u32(R(5) + 44);
        gm_set_u32(R(4) + 44, R(0));
        R(0) = gm_u32(R(5) + 48);
        gm_set_u32(R(4) + 48, R(0));
        STFS(R(1) + 20, 0);
        NV_R(28, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
        LFS(28, R(5) + 0);
        LFS(2, R(4) + 4);
        STFS(R(1) + 16, 2);
        cr_fcmp(ctx, 0, F(28), F(30));
        FS(0, F(0) + F(2));
        NV_R(27, gm_u32(DSCSTAGE_C_M_INSTANCE));
        LFS(27, R(5) + 4);
        LFS(2, R(4) + 8);
        STFS(R(1) + 12, 2);
        FS(0, F(1) * F(0));
        LFS(3, R(4) + 12);
        STFS(R(1) + 28, 0);
        FS(0, F(2) + F(3));
        LFS(26, R(5) + 8);
        STFS(R(1) + 8, 3);
        FS(0, F(1) * F(0));
        LFS(25, R(5) + 12);
        STFS(R(1) + 24, 0);
        if (CR_BIT(ctx, 0)) FMR(28, 30);
        LFS(0, R(1) + 32);
        FS(0, F(30) + F(0));
        cr_fcmp(ctx, 0, F(27), F(0));
        if (CR_BIT(ctx, 1)) FMR(27, 0);
        cr_fcmp(ctx, 0, F(26), F(29));
        if (CR_BIT(ctx, 1)) FMR(26, 29);
        FS(0, F(29) - F(31));
        cr_fcmp(ctx, 0, F(25), F(0));
        if (CR_BIT(ctx, 0)) FMR(25, 0);
        R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        int go2 = 0;
        if (CR_BIT(ctx, 2)) {
            go2 = 1;
        } else {
            if (CMPS(R(6), 1) != 0) {
                R(3) = R(3) + 0x90000u;
                R(0) = gm_u8(R(3) + 121);
                if (CMPU(R(0), 0x3u) == 0) LFS(4, F_80);
                cr_fcmp(ctx, 0, F(26), F(2));
                int go3 = 0;
                if (!CR_BIT(ctx, 1)) {
                    go3 = 1;
                } else {
                    FS(0, F(29) - F(4));
                    cr_fcmp(ctx, 0, F(26), F(0));
                    if (CR_BIT(ctx, 1)) {
                        NV_R(26, 1);
                    } else {
                        go3 = 1;
                    }
                }
                if (go3) {
                    cr_fcmp(ctx, 0, F(25), F(3));
                    if (CR_BIT(ctx, 0)) {
                        FS(0, F(29) - F(31));
                        FS(0, F(4) + F(0));
                        cr_fcmp(ctx, 0, F(25), F(0));
                        if (CR_BIT(ctx, 0)) NV_R(26, 1);
                    }
                }
                LFS(0, R(4) + 0);
                LFS(1, R(4) + 4);
                LFS(2, R(4) + 12);
                FS(0, F(1) + F(0));
                LFS(4, R(4) + 8);
                LFS(3, F_0_5);
                FS(2, F(4) + F(2));
                LFS(1, R(5) + 0);
                LFS(4, R(5) + 4);
                FS(14, F(3) * F(0));
                LFS(0, R(5) + 12);
                LFS(5, R(5) + 8);
                FS(1, F(4) + F(1));
                FS(0, F(5) + F(0));
                FS(15, F(3) * F(2));
                FS(16, F(3) * F(1));
                FS(17, F(3) * F(0));
                FS(1, F(16) - F(14));
                FS(0, F(17) - F(15));
                FS(1, F(1) * F(1));
                FS(0, F(0) * F(0));
                FS(1, F(1) + F(0));
                BL(0x8007D064u, hle_fn_802E8868);
                F(2) = frsp(F(1));
                LFS(0, F_0_BD10);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, F_1);
                    FMR(0, 1);
                } else {
                    FS(1, F(16) - F(14));
                    FS(0, F(17) - F(15));
                    FS(1, F(1) / F(2));
                    FS(0, F(0) / F(2));
                }
                ctx->f[2].u = ctx->f[1].u & ~0x8000000000000000ull;
                R(0) = gm_u8(R(27) + 4620);
                ctx->f[3].u = ctx->f[0].u & ~0x8000000000000000ull;
                LFS(1, F_6);
                LFS(0, F_12);
                cr_cmp_u(ctx, 0, R(0), 0x7u);
                F(22) = frsp(F(2));
                LFS(20, F_0_5);
                F(2) = frsp(F(3));
                FS(19, F(1) * F(22));
                FS(18, F(0) * F(2));
                int go4 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go4 = 1;
                } else {
                    R(0) = gm_u8(R(27) + 4621);
                    cr_cmp_u(ctx, 0, R(0), 0x6u);
                    int go5 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go5 = 1;
                    } else {
                        go4 = 1;
                    }
                    if (go5) {
                        LFS(0, F_6);
                        LFS(24, F_0_5);
                        FS(22, F(0) * F(22));
                        FMR(23, 24);
                        FS(21, F(0) * F(2));
                    }
                }
                if (go4) {
                    if (CMPS(R(26), 0) == 0) {
                        LFS(0, F_2);
                        LFS(24, F_0_2);
                        FS(21, F(0) * F(2));
                        LFS(23, F_0_5);
                    } else {
                        LFS(0, F_6);
                        LFS(24, F_0_5);
                        FS(22, F(0) * F(22));
                        FMR(23, 24);
                        FS(21, F(0) * F(2));
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                LFS(17, F_0_BD10);
                LFS(16, F_0_1);
                LFS(15, F_0_005);
                LFS(14, F_0_0001);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29) + 0x90000u;
                    LFS(0, F_1);
                    R(0) = 120;
                    gm_set_u32(R(3) + 100, R(0));
                    STFS(R(3) + 104, 0);
                    STFS(R(3) + 108, 0);
                    STFS(R(3) + 112, 0);
                    STFS(R(3) + 116, 0);
                }
                R(4) = R(29) + 0x90000u;
                R(3) = gm_u32(R(4) + 100);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = R(3) - 1;
                    gm_set_u32(R(4) + 100, R(0));
                    LFS(17, F_1);
                }
                LFS(0, R(1) + 20);
                cr_fcmp(ctx, 0, F(28), F(0));
                if (!CR_BIT(ctx, 0)) {
                    LFS(1, R(28) + 64);
                    LFS(0, F_0_5);
                    LFS(2, R(28) + 56);
                    FS(0, F(0) * F(1));
                    FS(0, F(2) + F(0));
                    cr_fcmp(ctx, 0, F(28), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        FMR(1, 17);
                        R(3) = R(29) + 0x90000u;
                        FMR(2, 16);
                        R(3) = R(3) + 104;
                        FMR(3, 15);
                        FMR(4, 14);
                        BL(0x8007D1D4u, hle_fn_8015F140);
                    } else {
                        FMR(2, 16);
                        R(3) = R(29) + 0x90000u;
                        FMR(3, 15);
                        LFS(1, F_0_BD10);
                        FMR(4, 14);
                        R(3) = R(3) + 104;
                        BL(0x8007D1B4u, hle_fn_8015F140);
                    }
                } else {
                    FMR(2, 16);
                    R(3) = R(29) + 0x90000u;
                    FMR(3, 15);
                    LFS(1, F_0_BD10);
                    FMR(4, 14);
                    R(3) = R(3) + 104;
                    BL(0x8007D178u, hle_fn_8015F140);
                }
                R(3) = R(29) + 0x90000u;
                FS(2, F(24) - F(20));
                LFS(3, R(3) + 104);
                FS(0, F(22) - F(19));
                FMR(1, 28);
                LFS(4, F_0_1);
                FS(2, F(3) * F(2));
                FS(0, F(3) * F(0));
                R(3) = R(1) + 20;
                FS(2, F(20) + F(2));
                FS(3, F(19) + F(0));
                BL(0x8007D204u, hle_fn_8015F140);
                LFS(0, R(1) + 16);
                cr_fcmp(ctx, 0, F(27), F(0));
                if (!CR_BIT(ctx, 1)) {
                    LFS(1, R(28) + 64);
                    LFS(0, F_0_5);
                    LFS(2, R(28) + 56);
                    FS(0, F(0) * F(1));
                    FS(0, F(2) + F(0));
                    cr_fcmp(ctx, 0, F(27), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        FMR(1, 17);
                        R(3) = R(29) + 0x90000u;
                        FMR(2, 16);
                        R(3) = R(3) + 108;
                        FMR(3, 15);
                        FMR(4, 14);
                        BL(0x8007D288u, hle_fn_8015F140);
                    } else {
                        FMR(2, 16);
                        R(3) = R(29) + 0x90000u;
                        FMR(3, 15);
                        LFS(1, F_0_BD10);
                        FMR(4, 14);
                        R(3) = R(3) + 108;
                        BL(0x8007D268u, hle_fn_8015F140);
                    }
                } else {
                    FMR(2, 16);
                    R(3) = R(29) + 0x90000u;
                    FMR(3, 15);
                    LFS(1, F_0_BD10);
                    FMR(4, 14);
                    R(3) = R(3) + 108;
                    BL(0x8007D22Cu, hle_fn_8015F140);
                }
                R(3) = R(29) + 0x90000u;
                FS(2, F(24) - F(20));
                LFS(3, R(3) + 108);
                FS(0, F(22) - F(19));
                FMR(1, 27);
                LFS(4, F_0_1);
                FS(2, F(3) * F(2));
                FS(0, F(3) * F(0));
                R(3) = R(1) + 16;
                FS(2, F(20) + F(2));
                FS(3, F(19) + F(0));
                BL(0x8007D2B8u, hle_fn_8015F140);
                LFS(0, R(1) + 12);
                cr_fcmp(ctx, 0, F(26), F(0));
                if (!CR_BIT(ctx, 1)) {
                    LFS(1, R(28) + 68);
                    LFS(0, F_0_5);
                    LFS(2, R(28) + 60);
                    FS(0, F(0) * F(1));
                    FS(0, F(2) - F(0));
                    cr_fcmp(ctx, 0, F(26), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        FMR(1, 17);
                        R(3) = R(29) + 0x90000u;
                        FMR(2, 16);
                        R(3) = R(3) + 112;
                        FMR(3, 15);
                        FMR(4, 14);
                        BL(0x8007D33Cu, hle_fn_8015F140);
                    } else {
                        FMR(2, 16);
                        R(3) = R(29) + 0x90000u;
                        FMR(3, 15);
                        LFS(1, F_0_BD10);
                        FMR(4, 14);
                        R(3) = R(3) + 112;
                        BL(0x8007D31Cu, hle_fn_8015F140);
                    }
                } else {
                    FMR(2, 16);
                    R(3) = R(29) + 0x90000u;
                    FMR(3, 15);
                    LFS(1, F_0_BD10);
                    FMR(4, 14);
                    R(3) = R(3) + 112;
                    BL(0x8007D2E0u, hle_fn_8015F140);
                }
                R(3) = R(29) + 0x90000u;
                FS(2, F(23) - F(20));
                LFS(3, R(3) + 112);
                FS(0, F(21) - F(18));
                FMR(1, 26);
                LFS(4, F_0_1);
                FS(2, F(3) * F(2));
                FS(0, F(3) * F(0));
                R(3) = R(1) + 12;
                FS(2, F(20) + F(2));
                FS(3, F(18) + F(0));
                BL(0x8007D36Cu, hle_fn_8015F140);
                LFS(0, R(1) + 8);
                cr_fcmp(ctx, 0, F(25), F(0));
                if (!CR_BIT(ctx, 0)) {
                    LFS(1, R(28) + 68);
                    LFS(0, F_0_5);
                    LFS(2, R(28) + 60);
                    FS(0, F(0) * F(1));
                    FS(0, F(2) - F(0));
                    cr_fcmp(ctx, 0, F(25), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        FMR(1, 17);
                        R(3) = R(29) + 0x90000u;
                        FMR(2, 16);
                        R(3) = R(3) + 116;
                        FMR(3, 15);
                        FMR(4, 14);
                        BL(0x8007D3F0u, hle_fn_8015F140);
                    } else {
                        FMR(2, 16);
                        R(3) = R(29) + 0x90000u;
                        FMR(3, 15);
                        LFS(1, F_0_BD10);
                        FMR(4, 14);
                        R(3) = R(3) + 116;
                        BL(0x8007D3D0u, hle_fn_8015F140);
                    }
                } else {
                    FMR(2, 16);
                    R(3) = R(29) + 0x90000u;
                    FMR(3, 15);
                    LFS(1, F_0_BD10);
                    FMR(4, 14);
                    R(3) = R(3) + 116;
                    BL(0x8007D394u, hle_fn_8015F140);
                }
                R(3) = R(29) + 0x90000u;
                FS(2, F(23) - F(20));
                LFS(3, R(3) + 116);
                FS(0, F(21) - F(18));
                FMR(1, 25);
                LFS(4, F_0_1);
                FS(2, F(3) * F(2));
                FS(0, F(3) * F(0));
                R(3) = R(1) + 8;
                FS(2, F(20) + F(2));
                FS(3, F(18) + F(0));
                BL(0x8007D420u, hle_fn_8015F140);
                LFS(0, R(1) + 20);
                STFS(R(30) + 0, 0);
                LFS(0, R(1) + 16);
                STFS(R(30) + 4, 0);
                LFS(0, R(1) + 12);
                STFS(R(30) + 8, 0);
                LFS(0, R(1) + 8);
                STFS(R(30) + 12, 0);
            } else {
                go2 = 1;
            }
        }
        if (go2) {
            LFS(0, F_8);
            STFS(R(4) + 4, 27);
            FS(0, F(0) + F(28));
            STFS(R(4) + 8, 26);
            STFS(R(4) + 0, 0);
            STFS(R(4) + 12, 25);
        }
        LFS(0, R(30) + 4);
        LFS(1, R(30) + 0);
        LFS(3, R(30) + 12);
        FS(2, F(1) + F(0));
        LFS(4, R(30) + 8);
        LFS(1, F_0_5);
        FS(0, F(4) + F(3));
        R(3) = gm_u32(DBG_C_M_BG_P);
        FS(14, F(1) * F(2));
        FS(15, F(1) * F(0));
        BL(0x8007D46Cu, hle_getLeftLimit__5dBg_cFv);
        cr_fcmp(ctx, 0, F(30), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        int go6 = 0;
        if (CR_BIT(ctx, 2)) {
            go6 = 1;
        } else {
            R(3) = gm_u32(DBG_C_M_BG_P);
            BL(0x8007D480u, hle_getRightLimit__5dBg_cFv);
            LFS(0, R(1) + 32);
            FS(0, F(30) + F(0));
            cr_fcmp(ctx, 0, F(0), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(1) + 28);
                R(3) = gm_u32(DBG_C_M_BG_P);
                FS(0, F(14) - F(0));
                R(3) = R(3) + 0x90000u;
                STFS(R(3) + 296, 0);
            } else {
                go6 = 1;
            }
        }
        if (go6) {
            R(3) = gm_u32(DBG_C_M_BG_P);
            LFS(0, F_0_BD10);
            R(3) = R(3) + 0x90000u;
            STFS(R(3) + 296, 0);
        }
        R(4) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(4) + 0x90000u;
        LFS(0, R(3) + 56);
        cr_fcmp(ctx, 0, F(29), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            FS(0, F(29) - F(31));
            LFS(1, R(3) + 60);
            cr_fcmp(ctx, 0, F(0), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(1) + 24);
                FS(0, F(15) - F(0));
                STFS(R(3) + 300, 0);
                R(11) = R(1) + 64;
                return;
            }
        }
        R(3) = R(4) + 0x90000u;
        LFS(0, F_0_BD10);
        STFS(R(3) + 300, 0);
    }
    R(11) = R(1) + 64;
}

/* 0x8007D5B0: not read further: a leaf (its arguments' fields only) */
static void bg_7d5b0(GM_CTX) {
    R(6) = (int32_t)R(6) * 8704;
    R(0) = 4;
    R(7) = 0;
    R(3) = R(3) + R(6);
    R(5) = (int32_t)R(5) * 1088;
    R(3) = R(3) + 4216;
    R(5) = R(3) + R(5);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = R(7) & 0xFFu;
        LFS(0, R(4) + 20);
        R(0) = (int32_t)R(0) * 68;
        R(6) = R(5) + R(0);
        LFS(1, R(6) + 20);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) break;
        R(7) = R(7) + 1;
        R(0) = R(7) & 0xFFu;
        R(0) = (int32_t)R(0) * 68;
        R(6) = R(5) + R(0);
        LFS(1, R(6) + 20);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) break;
        R(7) = R(7) + 1;
        R(0) = R(7) & 0xFFu;
        R(0) = (int32_t)R(0) * 68;
        R(6) = R(5) + R(0);
        LFS(1, R(6) + 20);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) break;
        R(7) = R(7) + 1;
        R(0) = R(7) & 0xFFu;
        R(0) = (int32_t)R(0) * 68;
        R(6) = R(5) + R(0);
        LFS(1, R(6) + 20);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) break;
        R(7) = R(7) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = R(7) & 0xFFu;
    if (CMPU(R(0), 0x10u) >= 0) R(7) = 0;
    R(3) = R(7) & 0xFFu;
    R(4) = 15;
    { uint32_t a_ = R(3); R(0) = 0xFu - a_; ctx->xer_ca = 0xFu >= a_; }
    ctx->ctr = R(0);
    if (CMPU(R(3), 0xFu) != 0) {
        for (;;) {
            R(3) = R(4) & 0xFFu;
            R(4) = R(4) - 1;
            R(0) = R(4) & 0xFFu;
            R(0) = (int32_t)R(0) * 68;
            R(6) = R(5) + R(0);
            R(0) = (int32_t)R(3) * 68;
            LFS(0, R(6) + 0);
            STFS(R(5) + R(0), 0);
            R(3) = R(5) + R(0);
            LFS(0, R(6) + 4);
            STFS(R(3) + 4, 0);
            LFS(0, R(6) + 8);
            STFS(R(3) + 8, 0);
            LFS(0, R(6) + 12);
            STFS(R(3) + 12, 0);
            LFS(0, R(6) + 16);
            STFS(R(3) + 16, 0);
            LFS(0, R(6) + 20);
            STFS(R(3) + 20, 0);
            LFS(0, R(6) + 24);
            STFS(R(3) + 24, 0);
            LFS(0, R(6) + 28);
            STFS(R(3) + 28, 0);
            LFS(0, R(6) + 32);
            STFS(R(3) + 32, 0);
            LFS(0, R(6) + 36);
            STFS(R(3) + 36, 0);
            LFS(0, R(6) + 40);
            STFS(R(3) + 40, 0);
            LFS(0, R(6) + 44);
            STFS(R(3) + 44, 0);
            LFS(0, R(6) + 48);
            STFS(R(3) + 48, 0);
            LFS(0, R(6) + 52);
            STFS(R(3) + 52, 0);
            LFS(0, R(6) + 56);
            STFS(R(3) + 56, 0);
            LFS(0, R(6) + 60);
            STFS(R(3) + 60, 0);
            R(0) = gm_u16(R(6) + 64);
            gm_set_u16(R(3) + 64, R(0));
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    LFS(0, F_0_BD10);
    R(0) = 0;
    STFS(R(6) + 0, 0);
    R(3) = R(7);
    STFS(R(6) + 4, 0);
    STFS(R(6) + 8, 0);
    STFS(R(6) + 12, 0);
    STFS(R(6) + 16, 0);
    STFS(R(6) + 20, 0);
    STFS(R(6) + 24, 0);
    STFS(R(6) + 28, 0);
    STFS(R(6) + 32, 0);
    STFS(R(6) + 36, 0);
    STFS(R(6) + 40, 0);
    STFS(R(6) + 44, 0);
    gm_set_u16(R(6) + 64, R(0));
}

/* 0x8007D770: not read further: a leaf (its arguments' fields only) */
static void bg_7d770(GM_CTX) {
    R(6) = (int32_t)R(6) * 8704;
    R(0) = 4;
    R(7) = 0;
    R(3) = R(3) + R(6);
    R(5) = (int32_t)R(5) * 1088;
    R(3) = R(3) + 4216;
    R(5) = R(3) + R(5);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = R(7) & 0xFFu;
        LFS(0, R(4) + 44);
        R(0) = (int32_t)R(0) * 68;
        R(6) = R(5) + R(0);
        LFS(1, R(6) + 44);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) break;
        R(7) = R(7) + 1;
        R(0) = R(7) & 0xFFu;
        R(0) = (int32_t)R(0) * 68;
        R(6) = R(5) + R(0);
        LFS(1, R(6) + 44);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) break;
        R(7) = R(7) + 1;
        R(0) = R(7) & 0xFFu;
        R(0) = (int32_t)R(0) * 68;
        R(6) = R(5) + R(0);
        LFS(1, R(6) + 44);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) break;
        R(7) = R(7) + 1;
        R(0) = R(7) & 0xFFu;
        R(0) = (int32_t)R(0) * 68;
        R(6) = R(5) + R(0);
        LFS(1, R(6) + 44);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) break;
        R(7) = R(7) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = R(7) & 0xFFu;
    if (CMPU(R(0), 0x10u) >= 0) R(7) = 0;
    R(3) = R(7) & 0xFFu;
    R(4) = 15;
    { uint32_t a_ = R(3); R(0) = 0xFu - a_; ctx->xer_ca = 0xFu >= a_; }
    ctx->ctr = R(0);
    if (CMPU(R(3), 0xFu) != 0) {
        for (;;) {
            R(3) = R(4) & 0xFFu;
            R(4) = R(4) - 1;
            R(0) = R(4) & 0xFFu;
            R(0) = (int32_t)R(0) * 68;
            R(6) = R(5) + R(0);
            R(0) = (int32_t)R(3) * 68;
            LFS(0, R(6) + 0);
            STFS(R(5) + R(0), 0);
            R(3) = R(5) + R(0);
            LFS(0, R(6) + 4);
            STFS(R(3) + 4, 0);
            LFS(0, R(6) + 8);
            STFS(R(3) + 8, 0);
            LFS(0, R(6) + 12);
            STFS(R(3) + 12, 0);
            LFS(0, R(6) + 16);
            STFS(R(3) + 16, 0);
            LFS(0, R(6) + 20);
            STFS(R(3) + 20, 0);
            LFS(0, R(6) + 24);
            STFS(R(3) + 24, 0);
            LFS(0, R(6) + 28);
            STFS(R(3) + 28, 0);
            LFS(0, R(6) + 32);
            STFS(R(3) + 32, 0);
            LFS(0, R(6) + 36);
            STFS(R(3) + 36, 0);
            LFS(0, R(6) + 40);
            STFS(R(3) + 40, 0);
            LFS(0, R(6) + 44);
            STFS(R(3) + 44, 0);
            LFS(0, R(6) + 48);
            STFS(R(3) + 48, 0);
            LFS(0, R(6) + 52);
            STFS(R(3) + 52, 0);
            LFS(0, R(6) + 56);
            STFS(R(3) + 56, 0);
            LFS(0, R(6) + 60);
            STFS(R(3) + 60, 0);
            R(0) = gm_u16(R(6) + 64);
            gm_set_u16(R(3) + 64, R(0));
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    LFS(0, F_0_BD10);
    R(0) = 0;
    STFS(R(6) + 0, 0);
    R(3) = R(7);
    STFS(R(6) + 4, 0);
    STFS(R(6) + 8, 0);
    STFS(R(6) + 12, 0);
    STFS(R(6) + 16, 0);
    STFS(R(6) + 20, 0);
    STFS(R(6) + 24, 0);
    STFS(R(6) + 28, 0);
    STFS(R(6) + 32, 0);
    STFS(R(6) + 36, 0);
    STFS(R(6) + 40, 0);
    STFS(R(6) + 44, 0);
    gm_set_u16(R(6) + 64, R(0));
}

/* 0x8007D930: not read further: calls fn_8007D5B0, fn_8007D770 */
static void bg_7d930(GM_CTX) {
    I2_FN(0x8007D930u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(5));
    NV_R(31, R(7));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(6), 3) != 0) {
            if (CMPS(R(6), 1) == 0) {
                R(5) = (int32_t)R(5) * 8704;
                R(0) = 4;
                R(6) = 0;
                R(3) = R(3) + R(5);
                R(5) = (int32_t)R(7) * 1088;
                R(3) = R(3) + 4216;
                NV_R(27, R(3) + R(5));
                ctx->ctr = R(0);
                for (;;) {
                    R(0) = R(6) & 0xFFu;
                    R(0) = (int32_t)R(0) * 68;
                    R(3) = R(27) + R(0);
                    R(0) = gm_u16(R(3) + 64);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, R(3) + 20);
                        LFS(0, R(4) + 20);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(6) = R(6) + 1;
                    R(0) = R(6) & 0xFFu;
                    R(0) = (int32_t)R(0) * 68;
                    R(3) = R(27) + R(0);
                    R(0) = gm_u16(R(3) + 64);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, R(3) + 20);
                        LFS(0, R(4) + 20);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(6) = R(6) + 1;
                    R(0) = R(6) & 0xFFu;
                    R(0) = (int32_t)R(0) * 68;
                    R(3) = R(27) + R(0);
                    R(0) = gm_u16(R(3) + 64);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, R(3) + 20);
                        LFS(0, R(4) + 20);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(6) = R(6) + 1;
                    R(0) = R(6) & 0xFFu;
                    R(0) = (int32_t)R(0) * 68;
                    R(3) = R(27) + R(0);
                    R(0) = gm_u16(R(3) + 64);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, R(3) + 20);
                        LFS(0, R(4) + 20);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(6) = R(6) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
                R(0) = R(6) & 0xFFu;
                if (CMPU(R(0), 0x10u) >= 0) {
                    R(3) = R(28);
                    R(4) = R(29);
                    R(5) = R(31);
                    R(6) = R(30);
                    BL(0x8007DB3Cu, hle_fn_8007D5B0);
                    R(6) = R(3);
                }
                R(0) = R(6) & 0xFFu;
                LFS(0, R(29) + 0);
                R(0) = (int32_t)R(0) * 68;
                STFS(R(27) + R(0), 0);
                R(4) = R(27) + R(0);
                LFS(0, R(29) + 8);
                STFS(R(4) + 8, 0);
                LFS(0, R(29) + 12);
                STFS(R(4) + 12, 0);
                LFS(0, R(29) + 16);
                STFS(R(4) + 16, 0);
                LFS(0, R(29) + 20);
                STFS(R(4) + 20, 0);
                LFS(0, R(29) + 48);
                STFS(R(4) + 48, 0);
                LFS(0, R(29) + 52);
                STFS(R(4) + 52, 0);
                LFS(0, R(29) + 56);
                STFS(R(4) + 56, 0);
                LFS(0, R(29) + 60);
                STFS(R(4) + 60, 0);
                R(3) = gm_u16(R(4) + 64);
                R(0) = gm_u16(R(29) + 64);
                R(0) = R(3) |R(0);
                R(0) = R(0) | 0x2u;
                gm_set_u16(R(4) + 64, R(0));
            } else {
                if (CMPS(R(6), 2) == 0) {
                    R(5) = (int32_t)R(5) * 8704;
                    R(0) = 4;
                    R(6) = 0;
                    R(3) = R(3) + R(5);
                    R(5) = (int32_t)R(7) * 1088;
                    R(3) = R(3) + 4216;
                    NV_R(27, R(3) + R(5));
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = R(6) & 0xFFu;
                        R(0) = (int32_t)R(0) * 68;
                        R(3) = R(27) + R(0);
                        R(0) = gm_u16(R(3) + 64);
                        R(0) = R(0) & 0x1u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            LFS(1, R(3) + 20);
                            LFS(0, R(4) + 20);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(6) = R(6) + 1;
                        R(0) = R(6) & 0xFFu;
                        R(0) = (int32_t)R(0) * 68;
                        R(3) = R(27) + R(0);
                        R(0) = gm_u16(R(3) + 64);
                        R(0) = R(0) & 0x1u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            LFS(1, R(3) + 20);
                            LFS(0, R(4) + 20);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(6) = R(6) + 1;
                        R(0) = R(6) & 0xFFu;
                        R(0) = (int32_t)R(0) * 68;
                        R(3) = R(27) + R(0);
                        R(0) = gm_u16(R(3) + 64);
                        R(0) = R(0) & 0x1u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            LFS(1, R(3) + 20);
                            LFS(0, R(4) + 20);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(6) = R(6) + 1;
                        R(0) = R(6) & 0xFFu;
                        R(0) = (int32_t)R(0) * 68;
                        R(3) = R(27) + R(0);
                        R(0) = gm_u16(R(3) + 64);
                        R(0) = R(0) & 0x1u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            LFS(1, R(3) + 20);
                            LFS(0, R(4) + 20);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(6) = R(6) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                    R(0) = R(6) & 0xFFu;
                    if (CMPU(R(0), 0x10u) >= 0) {
                        R(3) = R(28);
                        R(4) = R(29);
                        R(5) = R(31);
                        R(6) = R(30);
                        BL(0x8007DCA4u, hle_fn_8007D5B0);
                        R(6) = R(3);
                    }
                    LFS(1, F_16);
                    R(0) = 0x43300000u;
                    LFS(0, R(29) + 4);
                    R(3) = R(6) & 0xFFu;
                    R(3) = (int32_t)R(3) * 68;
                    gm_set_u32(R(1) + 16, R(0));
                    FS(0, F(1) + F(0));
                    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
                    R(4) = R(27) + R(3);
                    ctx->f[0].u = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[0].u); }
                    R(0) = gm_u32(R(1) + 12);
                    R(0) = (uint32_t)(int16_t)R(0);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(R(1) + 20, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(0, F(0) - F(1));
                    STFS(R(4) + 4, 0);
                    LFS(0, R(29) + 8);
                    STFS(R(4) + 8, 0);
                    LFS(0, R(29) + 12);
                    STFS(R(4) + 12, 0);
                    LFS(0, R(29) + 16);
                    STFS(R(4) + 16, 0);
                    LFS(0, R(29) + 20);
                    STFS(R(4) + 20, 0);
                    LFS(0, R(29) + 48);
                    STFS(R(4) + 48, 0);
                    LFS(0, R(29) + 52);
                    STFS(R(4) + 52, 0);
                    LFS(0, R(29) + 56);
                    STFS(R(4) + 56, 0);
                    LFS(0, R(29) + 60);
                    STFS(R(4) + 60, 0);
                    R(3) = gm_u16(R(4) + 64);
                    R(0) = gm_u16(R(29) + 64);
                    R(0) = R(3) |R(0);
                    R(0) = R(0) | 0x1u;
                    gm_set_u16(R(4) + 64, R(0));
                } else {
                    if (CMPS(R(6), 4) == 0) {
                        R(5) = (int32_t)R(5) * 8704;
                        R(0) = 4;
                        R(6) = 0;
                        R(3) = R(3) + R(5);
                        R(5) = (int32_t)R(7) * 1088;
                        R(3) = R(3) + 4216;
                        NV_R(27, R(3) + R(5));
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = R(6) & 0xFFu;
                            R(0) = (int32_t)R(0) * 68;
                            R(3) = R(27) + R(0);
                            R(0) = gm_u16(R(3) + 64);
                            R(0) = R(0) & 0x2u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                LFS(1, R(3) + 44);
                                LFS(0, R(4) + 44);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(6) = R(6) + 1;
                            R(0) = R(6) & 0xFFu;
                            R(0) = (int32_t)R(0) * 68;
                            R(3) = R(27) + R(0);
                            R(0) = gm_u16(R(3) + 64);
                            R(0) = R(0) & 0x2u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                LFS(1, R(3) + 44);
                                LFS(0, R(4) + 44);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(6) = R(6) + 1;
                            R(0) = R(6) & 0xFFu;
                            R(0) = (int32_t)R(0) * 68;
                            R(3) = R(27) + R(0);
                            R(0) = gm_u16(R(3) + 64);
                            R(0) = R(0) & 0x2u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                LFS(1, R(3) + 44);
                                LFS(0, R(4) + 44);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(6) = R(6) + 1;
                            R(0) = R(6) & 0xFFu;
                            R(0) = (int32_t)R(0) * 68;
                            R(3) = R(27) + R(0);
                            R(0) = gm_u16(R(3) + 64);
                            R(0) = R(0) & 0x2u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                LFS(1, R(3) + 44);
                                LFS(0, R(4) + 44);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(6) = R(6) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                        R(0) = R(6) & 0xFFu;
                        if (CMPU(R(0), 0x10u) >= 0) {
                            R(3) = R(28);
                            R(4) = R(29);
                            R(5) = R(31);
                            R(6) = R(30);
                            BL(0x8007DE3Cu, hle_fn_8007D770);
                            R(6) = R(3);
                        }
                        R(0) = R(6) & 0xFFu;
                        LFS(0, R(29) + 24);
                        R(0) = (int32_t)R(0) * 68;
                        R(4) = R(27) + R(0);
                        STFS(R(4) + 24, 0);
                        LFS(0, R(29) + 32);
                        STFS(R(4) + 32, 0);
                        LFS(0, R(29) + 36);
                        STFS(R(4) + 36, 0);
                        LFS(0, R(29) + 40);
                        STFS(R(4) + 40, 0);
                        LFS(0, R(29) + 44);
                        STFS(R(4) + 44, 0);
                        LFS(0, R(29) + 48);
                        STFS(R(4) + 48, 0);
                        LFS(0, R(29) + 52);
                        STFS(R(4) + 52, 0);
                        LFS(0, R(29) + 56);
                        STFS(R(4) + 56, 0);
                        LFS(0, R(29) + 60);
                        STFS(R(4) + 60, 0);
                        R(3) = gm_u16(R(4) + 64);
                        R(0) = gm_u16(R(29) + 64);
                        R(0) = R(3) |R(0);
                        R(0) = R(0) | 0x2u;
                        gm_set_u16(R(4) + 64, R(0));
                    } else {
                        if (CMPS(R(6), 5) == 0) {
                            R(5) = (int32_t)R(5) * 8704;
                            R(0) = 4;
                            R(6) = 0;
                            R(3) = R(3) + R(5);
                            R(5) = (int32_t)R(7) * 1088;
                            R(3) = R(3) + 4216;
                            NV_R(27, R(3) + R(5));
                            ctx->ctr = R(0);
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                R(0) = R(6) & 0xFFu;
                                R(0) = (int32_t)R(0) * 68;
                                R(3) = R(27) + R(0);
                                R(0) = gm_u16(R(3) + 64);
                                R(0) = R(0) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    LFS(1, R(3) + 44);
                                    LFS(0, R(4) + 44);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(6) = R(6) + 1;
                                R(0) = R(6) & 0xFFu;
                                R(0) = (int32_t)R(0) * 68;
                                R(3) = R(27) + R(0);
                                R(0) = gm_u16(R(3) + 64);
                                R(0) = R(0) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    LFS(1, R(3) + 44);
                                    LFS(0, R(4) + 44);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(6) = R(6) + 1;
                                R(0) = R(6) & 0xFFu;
                                R(0) = (int32_t)R(0) * 68;
                                R(3) = R(27) + R(0);
                                R(0) = gm_u16(R(3) + 64);
                                R(0) = R(0) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    LFS(1, R(3) + 44);
                                    LFS(0, R(4) + 44);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(6) = R(6) + 1;
                                R(0) = R(6) & 0xFFu;
                                R(0) = (int32_t)R(0) * 68;
                                R(3) = R(27) + R(0);
                                R(0) = gm_u16(R(3) + 64);
                                R(0) = R(0) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    LFS(1, R(3) + 44);
                                    LFS(0, R(4) + 44);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(6) = R(6) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                            R(0) = R(6) & 0xFFu;
                            if (CMPU(R(0), 0x10u) >= 0) {
                                R(3) = R(28);
                                R(4) = R(29);
                                R(5) = R(31);
                                R(6) = R(30);
                                BL(0x8007DFA4u, hle_fn_8007D770);
                                R(6) = R(3);
                            }
                            LFS(1, F_16);
                            R(0) = 0x43300000u;
                            LFS(0, R(29) + 28);
                            R(3) = R(6) & 0xFFu;
                            R(3) = (int32_t)R(3) * 68;
                            gm_set_u32(R(1) + 8, R(0));
                            FS(0, F(1) + F(0));
                            { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
                            R(4) = R(27) + R(3);
                            ctx->f[0].u = fctiw_bits(F(0), 1);
                            { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
                            R(0) = gm_u32(R(1) + 20);
                            R(0) = (uint32_t)(int16_t)R(0);
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(R(1) + 12, R(0));
                            { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                            FS(0, F(0) - F(1));
                            STFS(R(4) + 28, 0);
                            LFS(0, R(29) + 32);
                            STFS(R(4) + 32, 0);
                            LFS(0, R(29) + 36);
                            STFS(R(4) + 36, 0);
                            LFS(0, R(29) + 40);
                            STFS(R(4) + 40, 0);
                            LFS(0, R(29) + 44);
                            STFS(R(4) + 44, 0);
                            LFS(0, R(29) + 48);
                            STFS(R(4) + 48, 0);
                            LFS(0, R(29) + 52);
                            STFS(R(4) + 52, 0);
                            LFS(0, R(29) + 56);
                            STFS(R(4) + 56, 0);
                            LFS(0, R(29) + 60);
                            STFS(R(4) + 60, 0);
                            R(3) = gm_u16(R(4) + 64);
                            R(0) = gm_u16(R(29) + 64);
                            R(0) = R(3) |R(0);
                            R(0) = R(0) | 0x1u;
                            gm_set_u16(R(4) + 64, R(0));
                        }
                    }
                }
            }
            R(11) = R(1) + 48;
            return;
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(31);
    R(6) = R(30);
    BL(0x8007D99Cu, hle_fn_8007D5B0);
    R(4) = (int32_t)R(30) * 8704;
    R(0) = R(3) & 0xFFu;
    LFS(0, R(29) + 0);
    R(3) = (int32_t)R(31) * 1088;
    R(4) = R(28) + R(4);
    R(0) = (int32_t)R(0) * 68;
    R(3) = R(4) + R(3);
    R(3) = R(3) + R(0);
    STFS(R(3) + 4216, 0);
    LFS(0, R(29) + 4);
    STFS(R(3) + 4220, 0);
    LFS(0, R(29) + 8);
    STFS(R(3) + 4224, 0);
    LFS(0, R(29) + 12);
    STFS(R(3) + 4228, 0);
    LFS(0, R(29) + 16);
    STFS(R(3) + 4232, 0);
    LFS(0, R(29) + 20);
    STFS(R(3) + 4236, 0);
    LFS(0, R(29) + 24);
    STFS(R(3) + 4240, 0);
    LFS(0, R(29) + 28);
    STFS(R(3) + 4244, 0);
    LFS(0, R(29) + 32);
    STFS(R(3) + 4248, 0);
    LFS(0, R(29) + 36);
    STFS(R(3) + 4252, 0);
    LFS(0, R(29) + 40);
    STFS(R(3) + 4256, 0);
    LFS(0, R(29) + 44);
    STFS(R(3) + 4260, 0);
    LFS(0, R(29) + 48);
    STFS(R(3) + 4264, 0);
    LFS(0, R(29) + 52);
    STFS(R(3) + 4268, 0);
    LFS(0, R(29) + 56);
    STFS(R(3) + 4272, 0);
    LFS(0, R(29) + 60);
    STFS(R(3) + 4276, 0);
    R(0) = gm_u16(R(29) + 64);
    R(0) = R(0) | 0x3u;
    gm_set_u16(R(3) + 4280, R(0));
    R(11) = R(1) + 48;
}

/* 0x8007E060: not read further: dBg_c (its fields past 0x90000, by use); a leaf (its arguments'
 * fields only) */
static void bg_7e060(GM_CTX) {
    R(5) = (int32_t)R(5) * 400;
    R(3) = R(3) + 0x90000u;
    R(0) = 20;
    R(6) = 0;
    R(3) = R(3) + R(5);
    R(5) = R(3) - 28552;
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = R(6) & 0xFFu;
        R(0) = (int32_t)R(0) * 20;
        R(3) = R(5) + R(0);
        R(0) = gm_u8(R(3) + 16);
        if (CMPU(R(0), 0x63u) >= 0) break;
        R(6) = R(6) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) return;
        GM_LOOP();
    }
    LFS(0, R(4) + 0);
    STFS(R(3) + 0, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 4, 0);
    LFS(0, R(4) + 8);
    STFS(R(3) + 8, 0);
    LFS(0, R(4) + 12);
    STFS(R(3) + 12, 0);
    R(0) = gm_u8(R(4) + 16);
    gm_set_u8(R(3) + 16, R(0));
    R(0) = gm_u8(R(4) + 17);
    gm_set_u8(R(3) + 17, R(0));
    R(0) = gm_u8(R(4) + 18);
    gm_set_u8(R(3) + 18, R(0));
}

/* 0x8007E0E0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80078EB0; uses
 * dBgParameter_c::ms_Instance_p, GlobalScreenHeight, dBg_c::m_bg_p */
static void bg_7e0e0(GM_CTX) {
    I2_FN(0x8007E0E0u);
    NV_R(31, R(3));
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(31, GLOBALSCREENHEIGHT);
    LFS(30, R(4) + 68);
    LFS(29, R(4) + 60);
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x8007E124u, hle_fn_80078EB0);
    FS(2, F(1) * F(31));
    R(3) = R(31) + 0x90000u;
    FS(1, F(29) - F(30));
    FS(1, F(1) + F(2));
    LFS(0, R(3) + 28);
    FS(1, F(0) + F(1));
}

/* 0x8007E170: not read further: a leaf */
static void bg_7e170(GM_CTX) {
    R(0) = 0x10000u;
    gm_set_u32(D_80429DC8, R(0));
}

/* 0x8007E180: not read further: calls dHeapAllocator_c::dHeapAllocator_c; uses dBgActorManager */
static void bg_7e180(GM_CTX) {
    I2_FN(0x8007E180u);
    R(4) = D_8030FD58;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 4;
    BL(0x8007E1A8u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 56, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + 60, R(0));
    gm_set_u32(DBGACTORMANAGER, R(31));
}

/* 0x8007E1D0: not read further: calls fn_8007EB70, fn_8007EA50, fn_8016A5D0, fn_8016A880,
 * dHeapAllocator_c::~dHeapAllocator_c, __dl; uses dBgActorManager, BgActorDefs */
static void bg_7e1d0(GM_CTX) {
    I2_FN(0x8007E1D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 0);
        R(4) = D_8030FD58;
        gm_set_u32(R(3) + 0, R(4));
        NV_R(31, 0);
        for (;;) {
            R(0) = gm_u32(R(28) + 60);
            if (CMPS(R(30), (int32_t)R(0)) >= 0) break;
            GM_LOOP();
            R(0) = gm_u32(R(28) + 56);
            R(3) = R(0) + R(31);
            R(0) = gm_u16(R(31) + R(0));
            if (CMPU(R(0), 0xFFFFu) != 0) {
                R(0) = gm_u32(R(3) + 8);
                if (CMPS(R(0), 0) != 0) BL(0x8007E238u, hle_fn_8007EB70);
                R(0) = gm_u32(R(28) + 56);
                R(3) = R(0) + R(31);
                BL(0x8007E244u, hle_fn_8007EA50);
            }
            NV_R(31, R(31) + 12);
            NV_R(30, R(30) + 1);
        }
        BL(0x8007E25Cu, hle_fn_8016A5D0);
        R(0) = gm_u32(R(28) + 24);
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = R(28) + 4;
            BL(0x8007E270u, hle_fn_8016A880);
        }
        R(0) = 0;
        gm_set_u32(DBGACTORMANAGER, R(0));
        R(3) = R(28) + 4;
        R(4) = 0 - 1;
        gm_set_u32(BGACTORDEFS, R(0));
        BL(0x8007E288u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(29), 0) > 0) {
            R(3) = R(28);
            BL(0x8007E298u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(28);
}

/* 0x8007E2C0: not read further: calls strcmp; uses dScStage_c::m_instance, dCd_c::m_instance,
 * BgActorDefs */
static void bg_7e2c0(GM_CTX) {
    I2_FN(0x8007E2C0u);
    NV_R(31, D_8030F520);
    NV_R(29, R(3));
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(5) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (int32_t)R(0) * 944;
    R(3) = R(5) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) R(3) = 0;
    NV_R(30, gm_u32(R(3) + 8));
    R(4) = D_8030FB40_1B4;
    R(3) = R(30) + 96;
    BL(0x8007E31Cu, hle_strcmp);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30) + 96;
        R(4) = D_8030FB40_1C0;
        BL(0x8007E33Cu, hle_strcmp);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30) + 96;
            R(4) = D_8030FB40_1D0;
            BL(0x8007E35Cu, hle_strcmp);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30) + 96;
                R(4) = D_8030FB40_1E0;
                BL(0x8007E37Cu, hle_strcmp);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 0;
                    gm_set_u32(R(29) + 64, R(0));
                } else {
                    R(0) = 4;
                    gm_set_u32(R(29) + 64, R(0));
                }
            } else {
                R(0) = 3;
                gm_set_u32(R(29) + 64, R(0));
            }
        } else {
            R(0) = 2;
            gm_set_u32(R(29) + 64, R(0));
        }
    } else {
        R(0) = 1;
        gm_set_u32(R(29) + 64, R(0));
    }
    R(0) = gm_u32(R(29) + 64);
    R(3) = D_8030FB40_1A0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    gm_set_u32(BGACTORDEFS, R(0));
}

/* 0x8007E3D0: not read further: calls fn_8016A960, fn_8007E430, fn_8016A9B0; uses
 * EGG::Heap::sCurrentHeap */
static void bg_7e3d0(GM_CTX) {
    I2_FN(0x8007E3D0u);
    R(4) = 0x10000u;
    R(6) = D_8030FD38;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    R(5) = gm_u32(EGG_HEAP_SCURRENTHEAP);
    BL(0x8007E404u, hle_fn_8016A960);
    R(3) = R(31);
    BL(0x8007E40Cu, hle_fn_8007E430);
    R(3) = R(31) + 4;
    BL(0x8007E414u, hle_fn_8016A9B0);
}

/* 0x8007E430: not read further: calls fn_8007E860, __nwa, __construct_new_array_802DC7E0,
 * fn_8007EA30 */
static void bg_7e430(GM_CTX) {
    I2_FN(0x8007E430u);
    R(4) = 0;
    NV_R(29, R(3));
    BL(0x8007E454u, hle_fn_8007E860);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(29) + 60, R(3));
    if (CR_BIT(ctx, 1)) {
        R(4) = (int32_t)R(3) * 12;
        NV_R(31, R(3));
        R(3) = R(4) + 16;
        BL(0x8007E470u, __nwa__FUl_802B9250);
        R(7) = R(31);
        R(4) = 0;
        R(5) = 0;
        R(6) = 12;
        BL(0x8007E484u, __construct_new_array_802DC7E0);
        gm_set_u32(R(29) + 56, R(3));
        NV_R(30, 0);
        NV_R(31, 0);
        for (;;) {
            R(0) = gm_u32(R(29) + 60);
            if (CMPS(R(30), (int32_t)R(0)) >= 0) {
                R(3) = R(29);
                R(4) = 1;
                BL(0x8007E4C0u, hle_fn_8007E860);
                R(3) = 1;
                return;
            }
            GM_LOOP();
            R(0) = gm_u32(R(29) + 56);
            R(3) = R(0) + R(31);
            BL(0x8007E4A0u, hle_fn_8007EA30);
            NV_R(31, R(31) + 12);
            NV_R(30, R(30) + 1);
        }
    }
    R(3) = 1;
}

/* 0x8007E4E0: not read further: calls fn_8007E520; uses dBgParameter_c::ms_Instance_p */
static void bg_7e4e0(GM_CTX) {
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, F_0_BE50);
    LFS(2, R(4) + 56);
    STFS(R(3) + 32, 2);
    LFS(0, R(4) + 68);
    LFS(3, R(4) + 60);
    FS(0, F(3) - F(0));
    STFS(R(3) + 40, 1);
    STFS(R(3) + 36, 0);
    LFS(0, R(4) + 64);
    FS(0, F(2) + F(0));
    STFS(R(3) + 44, 0);
    LFS(0, R(4) + 60);
    STFS(R(3) + 48, 0);
    STFS(R(3) + 52, 1);
    hle_fn_8007E520(ctx, base);
}

/* 0x8007E520: not read further: dBg_c (its fields past 0x90000, by use); calls fn_8007EBC0,
 * fn_8007EBF0, dGameCom::checkRectangleOverlap, fn_8007EA80, fn_8007EB70; uses dBg_c::m_bg_p */
static void bg_7e520(GM_CTX) {
    I2_FN(0x8007E520u);
    R(0) = gm_u32(R(3) + 56);
    NV_R(26, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(DBG_C_M_BG_P);
        NV_R(27, 0);
        R(4) = gm_u32(R(3) + 32);
        NV_R(30, 0);
        R(5) = R(5) + 0x90000u;
        R(0) = gm_u32(R(3) + 36);
        LFS(1, R(5) - 412);
        NV_R(31, 0x43300000u);
        LFS(2, R(5) - 404);
        LFS(0, F_0_0625_BE54);
        gm_set_u32(R(1) + 100, R(4));
        FS(1, F(1) * F(0));
        { uint32_t ea_ = (uint32_t)(D_I2F_BE60); ctx->f[29].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 104, R(0));
        FS(0, F(2) * F(0));
        LFS(30, F_0_BE50);
        R(0) = gm_u32(R(3) + 40);
        gm_set_u32(R(1) + 108, R(0));
        ctx->f[1].u = fctiw_bits(F(1), 1);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        LFS(31, F_0_5_BE58);
        { uint32_t ea_ = (uint32_t)(R(1) + 128); st64(base, ea_, ctx->f[1].u); }
        R(4) = gm_u32(R(3) + 44);
        R(0) = gm_u32(R(3) + 48);
        { uint32_t ea_ = (uint32_t)(R(1) + 136); st64(base, ea_, ctx->f[0].u); }
        NV_R(29, gm_u32(R(1) + 132));
        gm_set_u32(R(1) + 88, R(4));
        NV_R(28, gm_u32(R(1) + 140));
        gm_set_u32(R(1) + 92, R(0));
        R(0) = gm_u32(R(3) + 52);
        gm_set_u32(R(1) + 96, R(0));
        for (;;) {
            R(0) = gm_u32(R(26) + 60);
            if (CMPS(R(27), (int32_t)R(0)) >= 0) {
                R(11) = R(1) + 176;
                return;
            }
            GM_LOOP();
            R(0) = gm_u32(R(26) + 56);
            R(4) = R(0) + R(30);
            R(0) = gm_u16(R(30) + R(0));
            if (CMPU(R(0), 0xFFFFu) != 0) {
                R(0) = gm_u16(R(4) + 2);
                R(3) = R(1) + 52;
                gm_set_u32(R(1) + 136, R(31));
                R(0) = R(29) + R(0);
                R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                gm_set_u32(R(1) + 128, R(31));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 140, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(29));
                STFS(R(1) + 112, 0);
                R(0) = gm_u16(R(4) + 4);
                R(0) = (uint32_t)-(int32_t)R(0);
                R(0) = R(28) + R(0);
                R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 132, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(29));
                STFS(R(1) + 116, 0);
                BL(0x8007E644u, hle_fn_8007EBC0);
                LFS(1, R(1) + 112);
                R(3) = R(1) + 40;
                LFS(0, R(1) + 52);
                FS(0, F(1) + F(0));
                STFS(R(1) + 112, 0);
                R(0) = gm_u32(R(26) + 56);
                R(4) = R(0) + R(30);
                BL(0x8007E664u, hle_fn_8007EBC0);
                LFS(2, R(1) + 116);
                R(3) = R(1) + 32;
                LFS(1, R(1) + 44);
                LFS(0, R(1) + 112);
                FS(1, F(2) + F(1));
                STFS(R(1) + 120, 30);
                STFS(R(1) + 116, 1);
                STFS(R(1) + 76, 0);
                STFS(R(1) + 80, 1);
                STFS(R(1) + 84, 30);
                R(0) = gm_u32(R(26) + 56);
                R(4) = R(0) + R(30);
                BL(0x8007E698u, hle_fn_8007EBF0);
                LFS(1, R(1) + 32);
                R(3) = R(1) + 24;
                LFS(0, R(1) + 76);
                FS(1, F(31) * F(1));
                FS(0, F(0) - F(1));
                STFS(R(1) + 76, 0);
                R(0) = gm_u32(R(26) + 56);
                R(4) = R(0) + R(30);
                BL(0x8007E6BCu, hle_fn_8007EBF0);
                LFS(0, R(1) + 28);
                R(3) = R(1) + 16;
                LFS(2, R(1) + 112);
                FS(4, F(31) * F(0));
                LFS(3, R(1) + 80);
                LFS(1, R(1) + 116);
                LFS(0, R(1) + 120);
                FS(3, F(3) - F(4));
                STFS(R(1) + 64, 2);
                STFS(R(1) + 80, 3);
                STFS(R(1) + 68, 1);
                STFS(R(1) + 72, 0);
                R(0) = gm_u32(R(26) + 56);
                R(4) = R(0) + R(30);
                BL(0x8007E6F8u, hle_fn_8007EBF0);
                LFS(1, R(1) + 16);
                R(3) = R(1) + 8;
                LFS(0, R(1) + 64);
                FS(1, F(31) * F(1));
                FS(0, F(0) + F(1));
                STFS(R(1) + 64, 0);
                R(0) = gm_u32(R(26) + 56);
                R(4) = R(0) + R(30);
                BL(0x8007E71Cu, hle_fn_8007EBF0);
                LFS(1, R(1) + 12);
                LFS(0, R(1) + 68);
                FS(1, F(31) * F(1));
                FS(0, F(0) + F(1));
                STFS(R(1) + 68, 0);
                R(0) = gm_u32(R(26) + 56);
                R(3) = R(0) + R(30);
                R(0) = gm_u32(R(3) + 8);
                if (CMPS(R(0), 0) == 0) {
                    LFS(1, F_0_BE50);
                    R(3) = R(1) + 76;
                    R(4) = R(1) + 64;
                    R(5) = R(1) + 100;
                    R(6) = R(1) + 88;
                    BL(0x8007E78Cu, hle_checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = gm_u32(R(26) + 56);
                        R(5) = R(1) + 112;
                        R(4) = 0;
                        R(3) = R(0) + R(30);
                        BL(0x8007E7A8u, hle_fn_8007EA80);
                    }
                } else {
                    LFS(1, F_0_BE50);
                    R(3) = R(1) + 76;
                    R(4) = R(1) + 64;
                    R(5) = R(1) + 100;
                    R(6) = R(1) + 88;
                    BL(0x8007E75Cu, hle_checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u32(R(26) + 56);
                        R(3) = R(0) + R(30);
                        BL(0x8007E770u, hle_fn_8007EB70);
                    }
                }
            }
            NV_R(30, R(30) + 12);
            NV_R(27, R(27) + 1);
        }
    }
    R(11) = R(1) + 176;
}

/* 0x8007E7F0: not read further: calls fn_8007EA60 */
static void bg_7e7f0(GM_CTX) {
    I2_FN(0x8007E7F0u);
    R(10) = 0;
    R(8) = 0;
    R(0) = gm_u32(R(3) + 60);
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(9) = gm_u32(R(3) + 56);
            R(0) = gm_u16(R(9) + R(8));
            if (CMPU(R(0), 0xFFFFu) == 0) {
                R(0) = (int32_t)R(10) * 12;
                R(3) = R(9) + R(0);
                BL(0x8007E834u, hle_fn_8007EA60);
                R(3) = 1;
                return;
            }
            R(8) = R(8) + 12;
            R(10) = R(10) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                R(3) = 0;
                return;
            }
            GM_LOOP();
        }
    }
    R(3) = 0;
}

/* 0x8007E860: not read further: dBg_c (its fields past 0x90000, by use); calls
 * __cvt_fp2unsigned_802DCC4C, fn_80077980, fn_80077610, fn_8007E7F0; uses dBg_c::m_bg_p,
 * BgActorDefs */
static void bg_7e860(GM_CTX) {
    I2_FN(0x8007E860u);
    NV_R(28, gm_u32(DBG_C_M_BG_P));
    NV_R(19, R(3));
    LFS(0, F_0_0625_BE54);
    NV_R(20, R(4));
    NV_R(17, R(28) + 0x90000u);
    LFS(1, R(17) - 412);
    FS(1, F(1) * F(0));
    BL(0x8007E894u, __cvt_fp2unsigned_802DCC4C);
    LFS(1, R(17) - 404);
    NV_R(18, R(17));
    LFS(0, F_0_0625_BE54);
    NV_R(29, R(3));
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    FS(1, F(1) * F(0));
    BL(0x8007E8B0u, __cvt_fp2unsigned_802DCC4C);
    LFS(0, R(17) - 412);
    NV_R(30, R(3));
    LFS(1, R(17) - 408);
    LFS(2, R(17) - 400);
    FS(1, F(1) - F(0));
    LFS(0, R(18) - 404);
    FS(0, F(0) - F(2));
    ctx->f[1].u = fctiw_bits(F(1), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    ctx->f[0].u = fctiw_bits(F(0), 1);
    NV_R(27, gm_u32(R(1) + 12));
    { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(0) = R(27) & 0xFu;
    CR0(ctx, R(0));
    R(3) = gm_u32(R(1) + 20);
    if (CR_BIT(ctx, 2)) {
        NV_R(27, rotl32(R(27), 28) & 0xFFFu);
    } else {
        NV_R(27, rotl32(R(27), 28) & 0xFFFu);
        NV_R(27, R(27) + 1);
    }
    R(0) = R(3) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = rotl32(R(3), 28) & 0xFFFu;
    } else {
        R(3) = rotl32(R(3), 28) & 0xFFFu;
        R(3) = R(3) + 1;
    }
    NV_R(31, R(27) & 0xFFFFu);
    NV_R(18, R(3) & 0xFFFFu);
    NV_R(26, 0);
    NV_R(25, 0);
    for (;;) {
        R(0) = R(25) & 0xFFFFu;
        if (CMPU(R(0), R(18)) >= 0) {
            R(11) = R(1) + 96;
            R(3) = R(26);
            return;
        }
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        NV_R(24, 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(25) & 0xFFFFu;
            NV_R(17, R(27) & 0xFFFFu);
            R(0) = R(0) + R(30);
            NV_R(22, rotl32(R(0), 4) & 0xFFFFFFF0u);
            for (;;) {
                R(0) = R(24) & 0xFFFFu;
                if (CMPU(R(0), R(17)) >= 0) break;
                GM_LOOP();
                R(0) = R(24) & 0xFFFFu;
                NV_R(21, 0);
                R(0) = R(0) + R(29);
                NV_R(23, rotl32(R(0), 4) & 0xFFFFFFF0u);
                for (;;) {
                    R(3) = R(28);
                    R(4) = R(21) & 0xFFu;
                    BL(0x8007E964u, hle_fn_80077980);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(28);
                        R(4) = R(23) & 0xFFFFu;
                        R(5) = R(22) & 0xFFFFu;
                        R(6) = R(21) & 0xFFu;
                        BL(0x8007E980u, hle_fn_80077610);
                        R(0) = R(3) & 0xFFFFu;
                        if (CMPU(R(0), 0xFFFFu) == 0) R(3) = 0;
                        R(4) = gm_u32(BGACTORDEFS);
                        R(3) = R(3) & 0xFFFFu;
                        R(5) = 0;
                        for (;;) {
                            R(0) = gm_u16(R(4) + 4);
                            if (CMPU(R(0), 0x2EBu) == 0) break;
                            GM_LOOP();
                            R(0) = gm_u32(R(4) + 0);
                            if (CMPU(R(3), R(0)) == 0) {
                                if (CMPS(R(20), 0) != 0) {
                                    R(4) = R(5) & 0xFFFFu;
                                    R(3) = R(19);
                                    R(5) = R(24) & 0xFFFFu;
                                    R(6) = R(25) & 0xFFFFu;
                                    R(7) = R(21) & 0xFFu;
                                    BL(0x8007E9CCu, hle_fn_8007E7F0);
                                }
                                NV_R(26, R(26) + 1);
                                break;
                            }
                            R(4) = R(4) + 32;
                            R(5) = R(5) + 1;
                        }
                    }
                    NV_R(21, R(21) + 1);
                    if (CMPU(R(21), 0x3u) >= 0) break;
                    GM_LOOP();
                }
                NV_R(24, R(24) + 1);
            }
        }
        NV_R(25, R(25) + 1);
    }
}

/* 0x8007EA30: not read further: a leaf (its arguments' fields only) */
static void bg_7ea30(GM_CTX) {
    R(4) = 0x10000u;
    R(0) = 0;
    R(4) = R(4) - 1;
    gm_set_u16(R(3) + 0, R(4));
    gm_set_u16(R(3) + 2, R(0));
    gm_set_u16(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
}

/* 0x8007EA50: not read further: calls fn_8007EA30 */
static void bg_7ea50(GM_CTX) {
    hle_fn_8007EA30(ctx, base);
}

/* 0x8007EA60: not read further: a leaf (its arguments' fields only) */
static void bg_7ea60(GM_CTX) {
    gm_set_u16(R(3) + 0, R(4));
    gm_set_u16(R(3) + 2, R(5));
    gm_set_u16(R(3) + 4, R(6));
    gm_set_u8(R(3) + 6, R(7));
}

/* 0x8007EA80: not read further: calls fn_8007EBC0, fn_8006CA80; uses BgActorDefs */
static void bg_7ea80(GM_CTX) {
    I2_FN(0x8007EA80u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 6);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(30);
        R(3) = R(1) + 32;
        BL(0x8007EAC8u, hle_fn_8007EBC0);
        LFS(0, R(1) + 40);
        STFS(R(31) + 8, 0);
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(4) = R(30);
            R(3) = R(1) + 20;
            BL(0x8007EAE0u, hle_fn_8007EBC0);
            LFS(1, F_M3500);
            LFS(0, R(1) + 28);
            FS(0, F(1) + F(0));
            STFS(R(31) + 8, 0);
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(4) = R(30);
                R(3) = R(1) + 8;
                BL(0x8007EB00u, hle_fn_8007EBC0);
                LFS(0, R(1) + 16);
                STFS(R(31) + 8, 0);
            }
        }
    }
    R(0) = gm_u16(R(30) + 0);
    R(5) = R(31);
    R(4) = gm_u32(BGACTORDEFS);
    R(6) = 0;
    R(3) = rotl32(R(0), 5) & 0xFFFFFFE0u;
    R(0) = gm_u8(R(30) + 6);
    R(3) = R(4) + R(3);
    R(4) = gm_u32(R(3) + 28);
    R(0) = rotl32(R(0), 8) & 0xFFFFFF00u;
    R(3) = gm_u16(R(3) + 4);
    R(4) = R(4) |R(0);
    BL(0x8007EB38u, hle_fn_8006CA80);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(30) + 8, R(0));
    } else {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(30) + 8, R(0));
    }
    R(3) = gm_u32(R(30) + 8);
}

/* 0x8007EB70: not read further: calls fBase_c::search, fBase_c::Delete */
static void bg_7eb70(GM_CTX) {
    I2_FN(0x8007EB70u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 8);
    BL(0x8007EB8Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) BL(0x8007EB98u, hle_Delete__7fBase_cFv);
    R(0) = 0;
    gm_set_u32(R(31) + 8, R(0));
}

/* 0x8007EBC0: not read further: uses BgActorDefs */
static void bg_7ebc0(GM_CTX) {
    R(0) = gm_u16(R(4) + 0);
    R(4) = gm_u32(BGACTORDEFS);
    R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
    R(4) = R(4) + R(0);
    LFS(0, R(4) + 16);
    LFS(1, R(4) + 12);
    LFS(2, R(4) + 8);
    STFS(R(3) + 0, 2);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 0);
}

/* 0x8007EBF0: not read further: uses BgActorDefs */
static void bg_7ebf0(GM_CTX) {
    R(0) = gm_u16(R(4) + 0);
    R(4) = gm_u32(BGACTORDEFS);
    R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
    R(4) = R(4) + R(0);
    LFS(0, R(4) + 24);
    LFS(1, R(4) + 20);
    STFS(R(3) + 0, 1);
    STFS(R(3) + 4, 0);
}

/* 0x8007EC20: not read further: calls __register_global_object_802DC780; uses fn_8007F6E0 (a
 * function pointer), fn_8007F740 (a function pointer), fn_8007F760 (a function pointer),
 * fn_8007F780 (a function pointer) */
static void bg_7ec20(GM_CTX) {
    I2_FN(0x8007EC20u);
    LFS(1, F_0_BE50);
    R(4) = FN_8007F6E0;
    LFS(0, F_32_BE74);
    R(3) = 0;
    NV_R(31, D_8030F520);
    LFS(3, F_8_BE6C);
    R(6) = D_8030F520;
    LFS(2, F_M8);
    NV_R(30, D_80355F30);
    STFS(R(1) + 1236, 3);
    R(5) = D_80355F30;
    STFS(R(1) + 1240, 2);
    STFS(R(1) + 1244, 1);
    STFS(R(6) + 8, 3);
    STFS(R(6) + 12, 2);
    STFS(R(6) + 16, 1);
    STFS(R(1) + 496, 0);
    STFS(R(1) + 500, 0);
    STFS(R(6) + 20, 0);
    STFS(R(6) + 24, 0);
    STFS(R(1) + 1224, 1);
    STFS(R(1) + 1228, 1);
    STFS(R(1) + 1232, 1);
    STFS(R(6) + 40, 1);
    STFS(R(6) + 44, 1);
    STFS(R(6) + 48, 1);
    STFS(R(1) + 488, 1);
    STFS(R(1) + 492, 1);
    STFS(R(6) + 52, 1);
    STFS(R(6) + 56, 1);
    BL(0x8007ECBCu, __register_global_object_802DC780);
    LFS(3, F_32_BE74);
    R(6) = D_8030F560;
    LFS(4, F_0_BE50);
    LFS(6, F_8_BE6C);
    LFS(5, F_M8);
    LFS(2, F_48_BE7C);
    LFS(0, F_24);
    LFS(1, F_16_BE80);
    STFS(R(1) + 1212, 6);
    STFS(R(1) + 1216, 5);
    STFS(R(1) + 1220, 4);
    STFS(R(6) + 8, 6);
    STFS(R(6) + 12, 5);
    STFS(R(6) + 16, 4);
    STFS(R(1) + 480, 3);
    STFS(R(1) + 484, 3);
    STFS(R(6) + 20, 3);
    STFS(R(6) + 24, 3);
    STFS(R(1) + 1200, 6);
    STFS(R(1) + 1204, 5);
    STFS(R(1) + 1208, 4);
    STFS(R(6) + 40, 6);
    STFS(R(6) + 44, 5);
    STFS(R(6) + 48, 4);
    STFS(R(1) + 472, 3);
    STFS(R(1) + 476, 3);
    STFS(R(6) + 52, 3);
    STFS(R(6) + 56, 3);
    STFS(R(1) + 1188, 6);
    STFS(R(1) + 1192, 5);
    STFS(R(1) + 1196, 4);
    STFS(R(6) + 72, 6);
    STFS(R(6) + 76, 5);
    STFS(R(6) + 80, 4);
    STFS(R(1) + 464, 3);
    STFS(R(1) + 468, 3);
    STFS(R(6) + 84, 3);
    STFS(R(6) + 88, 3);
    STFS(R(1) + 1176, 6);
    STFS(R(1) + 1180, 5);
    STFS(R(1) + 1184, 4);
    STFS(R(6) + 104, 6);
    STFS(R(6) + 108, 5);
    STFS(R(6) + 112, 4);
    STFS(R(1) + 456, 3);
    STFS(R(1) + 460, 3);
    STFS(R(6) + 116, 3);
    STFS(R(6) + 120, 3);
    STFS(R(1) + 1164, 6);
    STFS(R(1) + 1168, 4);
    STFS(R(1) + 1172, 4);
    STFS(R(6) + 136, 6);
    STFS(R(6) + 140, 4);
    STFS(R(6) + 144, 4);
    STFS(R(1) + 448, 0);
    STFS(R(1) + 452, 2);
    STFS(R(6) + 148, 0);
    STFS(R(6) + 152, 2);
    STFS(R(1) + 1152, 6);
    STFS(R(1) + 1156, 4);
    STFS(R(1) + 1160, 4);
    STFS(R(6) + 168, 6);
    STFS(R(6) + 172, 4);
    STFS(R(6) + 176, 4);
    STFS(R(1) + 440, 3);
    STFS(R(1) + 444, 2);
    STFS(R(6) + 180, 3);
    STFS(R(6) + 184, 2);
    STFS(R(1) + 1140, 6);
    STFS(R(1) + 1144, 5);
    STFS(R(1) + 1148, 4);
    STFS(R(6) + 200, 6);
    STFS(R(6) + 204, 5);
    STFS(R(6) + 208, 4);
    STFS(R(1) + 432, 3);
    STFS(R(1) + 436, 3);
    STFS(R(6) + 212, 3);
    STFS(R(6) + 216, 3);
    STFS(R(1) + 1128, 6);
    STFS(R(1) + 1132, 5);
    STFS(R(1) + 1136, 4);
    STFS(R(6) + 232, 6);
    STFS(R(6) + 236, 5);
    STFS(R(6) + 240, 4);
    STFS(R(1) + 424, 3);
    STFS(R(1) + 428, 3);
    STFS(R(6) + 244, 3);
    STFS(R(6) + 248, 3);
    STFS(R(1) + 1116, 1);
    STFS(R(1) + 1120, 5);
    STFS(R(1) + 1124, 4);
    LFS(0, F_M16);
    STFS(R(6) + 264, 1);
    STFS(R(6) + 268, 5);
    STFS(R(6) + 272, 4);
    STFS(R(1) + 416, 2);
    STFS(R(1) + 420, 3);
    STFS(R(6) + 276, 2);
    STFS(R(6) + 280, 3);
    STFS(R(1) + 1104, 1);
    STFS(R(1) + 1108, 5);
    STFS(R(1) + 1112, 4);
    STFS(R(6) + 296, 1);
    STFS(R(6) + 300, 5);
    STFS(R(6) + 304, 4);
    STFS(R(1) + 408, 2);
    STFS(R(1) + 412, 3);
    STFS(R(6) + 308, 2);
    STFS(R(6) + 312, 3);
    STFS(R(1) + 1092, 6);
    STFS(R(1) + 1096, 5);
    STFS(R(1) + 1100, 4);
    STFS(R(6) + 328, 6);
    STFS(R(6) + 332, 5);
    STFS(R(6) + 336, 4);
    STFS(R(1) + 400, 3);
    STFS(R(1) + 404, 3);
    STFS(R(6) + 340, 3);
    STFS(R(6) + 344, 3);
    STFS(R(1) + 1080, 1);
    STFS(R(1) + 1084, 4);
    STFS(R(1) + 1088, 4);
    STFS(R(6) + 360, 1);
    STFS(R(6) + 364, 4);
    STFS(R(6) + 368, 4);
    STFS(R(1) + 392, 2);
    STFS(R(1) + 396, 2);
    STFS(R(6) + 372, 2);
    STFS(R(6) + 376, 2);
    STFS(R(1) + 1068, 1);
    STFS(R(1) + 1072, 4);
    STFS(R(1) + 1076, 4);
    STFS(R(6) + 392, 1);
    STFS(R(6) + 396, 4);
    STFS(R(6) + 400, 4);
    STFS(R(1) + 384, 2);
    STFS(R(1) + 388, 2);
    STFS(R(6) + 404, 2);
    STFS(R(6) + 408, 2);
    STFS(R(1) + 1056, 1);
    STFS(R(1) + 1060, 0);
    STFS(R(1) + 1064, 4);
    STFS(R(6) + 424, 1);
    STFS(R(6) + 428, 0);
    STFS(R(6) + 432, 4);
    STFS(R(1) + 376, 2);
    STFS(R(1) + 380, 2);
    STFS(R(6) + 436, 2);
    STFS(R(6) + 440, 2);
    STFS(R(1) + 1044, 4);
    STFS(R(1) + 1048, 0);
    STFS(R(1) + 1052, 4);
    STFS(R(6) + 456, 4);
    STFS(R(6) + 460, 0);
    STFS(R(6) + 464, 4);
    STFS(R(1) + 368, 2);
    STFS(R(1) + 372, 2);
    STFS(R(6) + 468, 2);
    STFS(R(6) + 472, 2);
    STFS(R(1) + 1032, 6);
    STFS(R(1) + 1036, 5);
    STFS(R(1) + 1040, 4);
    STFS(R(6) + 488, 6);
    STFS(R(6) + 492, 5);
    STFS(R(6) + 496, 4);
    STFS(R(1) + 360, 3);
    STFS(R(1) + 364, 3);
    STFS(R(6) + 500, 3);
    STFS(R(6) + 504, 3);
    STFS(R(1) + 1020, 6);
    STFS(R(1) + 1024, 5);
    STFS(R(1) + 1028, 4);
    STFS(R(6) + 520, 6);
    STFS(R(6) + 524, 5);
    STFS(R(6) + 528, 4);
    STFS(R(1) + 352, 3);
    STFS(R(1) + 356, 3);
    STFS(R(6) + 532, 3);
    STFS(R(6) + 536, 3);
    STFS(R(1) + 1008, 6);
    STFS(R(1) + 1012, 5);
    STFS(R(1) + 1016, 4);
    STFS(R(6) + 552, 6);
    STFS(R(6) + 556, 5);
    STFS(R(6) + 560, 4);
    STFS(R(1) + 344, 3);
    STFS(R(1) + 348, 3);
    STFS(R(6) + 564, 3);
    STFS(R(6) + 568, 3);
    STFS(R(1) + 996, 6);
    STFS(R(1) + 1000, 5);
    STFS(R(1) + 1004, 4);
    STFS(R(6) + 584, 6);
    STFS(R(6) + 588, 5);
    STFS(R(6) + 592, 4);
    STFS(R(1) + 336, 3);
    STFS(R(1) + 340, 3);
    STFS(R(6) + 596, 3);
    STFS(R(6) + 600, 3);
    STFS(R(1) + 984, 6);
    STFS(R(1) + 988, 0);
    STFS(R(1) + 992, 4);
    STFS(R(6) + 616, 6);
    STFS(R(6) + 620, 0);
    STFS(R(6) + 624, 4);
    STFS(R(1) + 328, 3);
    STFS(R(1) + 332, 2);
    STFS(R(6) + 628, 3);
    STFS(R(6) + 632, 2);
    STFS(R(1) + 972, 1);
    STFS(R(1) + 976, 5);
    STFS(R(1) + 980, 4);
    STFS(R(6) + 648, 1);
    STFS(R(6) + 652, 5);
    STFS(R(6) + 656, 4);
    STFS(R(1) + 320, 2);
    STFS(R(1) + 324, 3);
    STFS(R(6) + 660, 2);
    STFS(R(6) + 664, 3);
    STFS(R(1) + 960, 1);
    STFS(R(1) + 964, 5);
    STFS(R(1) + 968, 4);
    STFS(R(6) + 680, 1);
    STFS(R(6) + 684, 5);
    STFS(R(6) + 688, 4);
    STFS(R(1) + 312, 2);
    STFS(R(1) + 316, 3);
    STFS(R(6) + 692, 2);
    STFS(R(6) + 696, 3);
    STFS(R(1) + 948, 6);
    STFS(R(1) + 952, 0);
    STFS(R(1) + 956, 4);
    STFS(R(6) + 712, 6);
    STFS(R(6) + 716, 0);
    STFS(R(6) + 720, 4);
    STFS(R(1) + 304, 3);
    STFS(R(1) + 308, 2);
    STFS(R(6) + 724, 3);
    STFS(R(6) + 728, 2);
    STFS(R(1) + 936, 6);
    STFS(R(1) + 940, 5);
    STFS(R(1) + 944, 4);
    STFS(R(6) + 744, 6);
    STFS(R(6) + 748, 5);
    STFS(R(6) + 752, 4);
    STFS(R(1) + 296, 3);
    STFS(R(1) + 300, 3);
    STFS(R(6) + 756, 3);
    STFS(R(6) + 760, 3);
    STFS(R(1) + 924, 6);
    STFS(R(1) + 928, 5);
    STFS(R(1) + 932, 4);
    STFS(R(6) + 776, 6);
    STFS(R(6) + 780, 5);
    STFS(R(6) + 784, 4);
    STFS(R(1) + 288, 3);
    STFS(R(1) + 292, 3);
    STFS(R(6) + 788, 3);
    STFS(R(6) + 792, 3);
    STFS(R(1) + 912, 6);
    STFS(R(1) + 916, 5);
    STFS(R(1) + 920, 4);
    STFS(R(6) + 808, 6);
    R(4) = FN_8007F740;
    R(5) = D_80355F30_C;
    STFS(R(6) + 812, 5);
    R(3) = 0;
    STFS(R(6) + 816, 4);
    STFS(R(1) + 280, 3);
    STFS(R(1) + 284, 3);
    STFS(R(6) + 820, 3);
    STFS(R(6) + 824, 3);
    STFS(R(1) + 900, 6);
    STFS(R(1) + 904, 5);
    STFS(R(1) + 908, 4);
    STFS(R(6) + 840, 6);
    STFS(R(6) + 844, 5);
    STFS(R(6) + 848, 4);
    STFS(R(1) + 272, 3);
    STFS(R(1) + 276, 3);
    STFS(R(6) + 852, 3);
    STFS(R(6) + 856, 3);
    STFS(R(1) + 888, 4);
    STFS(R(1) + 892, 4);
    STFS(R(1) + 896, 4);
    STFS(R(6) + 872, 4);
    STFS(R(6) + 876, 4);
    STFS(R(6) + 880, 4);
    STFS(R(1) + 264, 4);
    STFS(R(1) + 268, 4);
    STFS(R(6) + 884, 4);
    STFS(R(6) + 888, 4);
    BL(0x8007F154u, __register_global_object_802DC780);
    LFS(3, F_32_BE74);
    R(6) = D_8030F8E0;
    LFS(4, F_0_BE50);
    LFS(5, F_M8);
    LFS(6, F_8_BE6C);
    LFS(1, F_48_BE7C);
    LFS(0, F_16_BE80);
    LFS(2, F_M16);
    STFS(R(1) + 876, 6);
    STFS(R(1) + 880, 5);
    STFS(R(1) + 884, 4);
    STFS(R(6) + 8, 6);
    STFS(R(6) + 12, 5);
    STFS(R(6) + 16, 4);
    STFS(R(1) + 256, 3);
    STFS(R(1) + 260, 3);
    STFS(R(6) + 20, 3);
    STFS(R(6) + 24, 3);
    STFS(R(1) + 864, 6);
    STFS(R(1) + 868, 5);
    STFS(R(1) + 872, 4);
    STFS(R(6) + 40, 6);
    STFS(R(6) + 44, 5);
    STFS(R(6) + 48, 4);
    STFS(R(1) + 248, 3);
    STFS(R(1) + 252, 3);
    STFS(R(6) + 52, 3);
    STFS(R(6) + 56, 3);
    STFS(R(1) + 852, 6);
    STFS(R(1) + 856, 5);
    STFS(R(1) + 860, 4);
    STFS(R(6) + 72, 6);
    STFS(R(6) + 76, 5);
    STFS(R(6) + 80, 4);
    STFS(R(1) + 240, 3);
    STFS(R(1) + 244, 3);
    STFS(R(6) + 84, 3);
    STFS(R(6) + 88, 3);
    STFS(R(1) + 840, 6);
    STFS(R(1) + 844, 5);
    STFS(R(1) + 848, 4);
    STFS(R(6) + 104, 6);
    STFS(R(6) + 108, 5);
    STFS(R(6) + 112, 4);
    STFS(R(1) + 232, 3);
    STFS(R(1) + 236, 3);
    STFS(R(6) + 116, 3);
    STFS(R(6) + 120, 3);
    STFS(R(1) + 828, 6);
    STFS(R(1) + 832, 5);
    STFS(R(1) + 836, 4);
    STFS(R(6) + 136, 6);
    STFS(R(6) + 140, 5);
    STFS(R(6) + 144, 4);
    STFS(R(1) + 224, 3);
    STFS(R(1) + 228, 3);
    STFS(R(6) + 148, 3);
    STFS(R(6) + 152, 3);
    STFS(R(1) + 816, 6);
    STFS(R(1) + 820, 5);
    STFS(R(1) + 824, 4);
    STFS(R(6) + 168, 6);
    STFS(R(6) + 172, 5);
    STFS(R(6) + 176, 4);
    STFS(R(1) + 216, 3);
    STFS(R(1) + 220, 3);
    STFS(R(6) + 180, 3);
    STFS(R(6) + 184, 3);
    STFS(R(1) + 804, 6);
    STFS(R(1) + 808, 2);
    STFS(R(1) + 812, 4);
    STFS(R(6) + 200, 6);
    STFS(R(6) + 204, 2);
    STFS(R(6) + 208, 4);
    STFS(R(1) + 208, 3);
    STFS(R(1) + 212, 1);
    STFS(R(6) + 212, 3);
    STFS(R(6) + 216, 1);
    STFS(R(1) + 792, 0);
    STFS(R(1) + 796, 5);
    STFS(R(1) + 800, 4);
    STFS(R(6) + 232, 0);
    STFS(R(6) + 236, 5);
    STFS(R(6) + 240, 4);
    STFS(R(1) + 200, 1);
    STFS(R(1) + 204, 3);
    STFS(R(6) + 244, 1);
    STFS(R(6) + 248, 3);
    STFS(R(1) + 780, 0);
    STFS(R(1) + 784, 5);
    STFS(R(1) + 788, 4);
    STFS(R(6) + 264, 0);
    STFS(R(6) + 268, 5);
    STFS(R(6) + 272, 4);
    STFS(R(1) + 192, 1);
    STFS(R(1) + 196, 3);
    STFS(R(6) + 276, 1);
    STFS(R(6) + 280, 3);
    STFS(R(1) + 768, 6);
    STFS(R(1) + 772, 2);
    STFS(R(1) + 776, 4);
    STFS(R(6) + 296, 6);
    STFS(R(6) + 300, 2);
    STFS(R(6) + 304, 4);
    STFS(R(1) + 184, 3);
    STFS(R(1) + 188, 1);
    STFS(R(6) + 308, 3);
    STFS(R(6) + 312, 1);
    STFS(R(1) + 756, 0);
    STFS(R(1) + 760, 4);
    STFS(R(1) + 764, 4);
    STFS(R(6) + 328, 0);
    STFS(R(6) + 332, 4);
    STFS(R(6) + 336, 4);
    STFS(R(1) + 176, 1);
    STFS(R(1) + 180, 1);
    STFS(R(6) + 340, 1);
    STFS(R(6) + 344, 1);
    STFS(R(1) + 744, 0);
    STFS(R(1) + 748, 4);
    STFS(R(1) + 752, 4);
    STFS(R(6) + 360, 0);
    STFS(R(6) + 364, 4);
    STFS(R(6) + 368, 4);
    STFS(R(1) + 168, 1);
    STFS(R(1) + 172, 1);
    STFS(R(6) + 372, 1);
    STFS(R(6) + 376, 1);
    STFS(R(1) + 732, 0);
    STFS(R(1) + 736, 2);
    STFS(R(1) + 740, 4);
    STFS(R(6) + 392, 0);
    STFS(R(6) + 396, 2);
    STFS(R(6) + 400, 4);
    STFS(R(1) + 160, 1);
    STFS(R(1) + 164, 1);
    STFS(R(6) + 404, 1);
    STFS(R(6) + 408, 1);
    STFS(R(1) + 720, 4);
    STFS(R(1) + 724, 2);
    STFS(R(1) + 728, 4);
    STFS(R(6) + 424, 4);
    STFS(R(6) + 428, 2);
    STFS(R(6) + 432, 4);
    STFS(R(1) + 152, 1);
    STFS(R(1) + 156, 1);
    STFS(R(6) + 436, 1);
    STFS(R(6) + 440, 1);
    STFS(R(1) + 708, 6);
    STFS(R(1) + 712, 5);
    STFS(R(1) + 716, 4);
    STFS(R(6) + 456, 6);
    STFS(R(6) + 460, 5);
    STFS(R(6) + 464, 4);
    STFS(R(1) + 144, 3);
    STFS(R(1) + 148, 3);
    STFS(R(6) + 468, 3);
    STFS(R(6) + 472, 3);
    STFS(R(1) + 696, 6);
    STFS(R(1) + 700, 5);
    STFS(R(1) + 704, 4);
    STFS(R(6) + 488, 6);
    STFS(R(6) + 492, 5);
    STFS(R(6) + 496, 4);
    STFS(R(1) + 136, 3);
    STFS(R(1) + 140, 3);
    STFS(R(6) + 500, 3);
    STFS(R(6) + 504, 3);
    STFS(R(1) + 684, 6);
    STFS(R(1) + 688, 5);
    STFS(R(1) + 692, 4);
    STFS(R(6) + 520, 6);
    STFS(R(6) + 524, 5);
    STFS(R(6) + 528, 4);
    STFS(R(1) + 128, 3);
    STFS(R(1) + 132, 3);
    STFS(R(6) + 532, 3);
    R(4) = FN_8007F760;
    R(5) = D_80355F30_18;
    STFS(R(6) + 536, 3);
    R(3) = 0;
    STFS(R(1) + 672, 6);
    STFS(R(1) + 676, 5);
    STFS(R(1) + 680, 4);
    STFS(R(6) + 552, 6);
    STFS(R(6) + 556, 5);
    STFS(R(6) + 560, 4);
    STFS(R(1) + 120, 3);
    STFS(R(1) + 124, 3);
    STFS(R(6) + 564, 3);
    STFS(R(6) + 568, 3);
    STFS(R(1) + 660, 4);
    STFS(R(1) + 664, 4);
    STFS(R(1) + 668, 4);
    STFS(R(6) + 584, 4);
    STFS(R(6) + 588, 4);
    STFS(R(6) + 592, 4);
    STFS(R(1) + 112, 4);
    STFS(R(1) + 116, 4);
    STFS(R(6) + 596, 4);
    STFS(R(6) + 600, 4);
    BL(0x8007F480u, __register_global_object_802DC780);
    LFS(3, F_32_BE74);
    R(6) = D_8030FB40;
    LFS(4, F_0_BE50);
    LFS(6, F_8_BE6C);
    LFS(5, F_M8);
    LFS(1, F_48_BE7C);
    LFS(2, F_M16);
    LFS(0, F_16_BE80);
    STFS(R(1) + 648, 6);
    STFS(R(1) + 652, 5);
    STFS(R(1) + 656, 4);
    STFS(R(6) + 8, 6);
    STFS(R(6) + 12, 5);
    STFS(R(6) + 16, 4);
    STFS(R(1) + 104, 3);
    STFS(R(1) + 108, 3);
    STFS(R(6) + 20, 3);
    STFS(R(6) + 24, 3);
    STFS(R(1) + 636, 6);
    STFS(R(1) + 640, 5);
    STFS(R(1) + 644, 4);
    STFS(R(6) + 40, 6);
    STFS(R(6) + 44, 5);
    STFS(R(6) + 48, 4);
    STFS(R(1) + 96, 3);
    STFS(R(1) + 100, 3);
    STFS(R(6) + 52, 3);
    STFS(R(6) + 56, 3);
    STFS(R(1) + 624, 6);
    STFS(R(1) + 628, 5);
    STFS(R(1) + 632, 4);
    STFS(R(6) + 72, 6);
    STFS(R(6) + 76, 5);
    STFS(R(6) + 80, 4);
    STFS(R(1) + 88, 3);
    STFS(R(1) + 92, 3);
    STFS(R(6) + 84, 3);
    STFS(R(6) + 88, 3);
    STFS(R(1) + 612, 6);
    STFS(R(1) + 616, 5);
    STFS(R(1) + 620, 4);
    STFS(R(6) + 104, 6);
    STFS(R(6) + 108, 5);
    STFS(R(6) + 112, 4);
    STFS(R(1) + 80, 3);
    STFS(R(1) + 84, 3);
    STFS(R(6) + 116, 3);
    STFS(R(6) + 120, 3);
    STFS(R(1) + 600, 6);
    STFS(R(1) + 604, 2);
    STFS(R(1) + 608, 4);
    STFS(R(6) + 136, 6);
    STFS(R(6) + 140, 2);
    STFS(R(6) + 144, 4);
    STFS(R(1) + 72, 3);
    STFS(R(1) + 76, 1);
    STFS(R(6) + 148, 3);
    STFS(R(6) + 152, 1);
    STFS(R(1) + 588, 0);
    STFS(R(1) + 592, 5);
    STFS(R(1) + 596, 4);
    STFS(R(6) + 168, 0);
    STFS(R(6) + 172, 5);
    STFS(R(6) + 176, 4);
    STFS(R(1) + 64, 1);
    STFS(R(1) + 68, 3);
    STFS(R(6) + 180, 1);
    STFS(R(6) + 184, 3);
    STFS(R(1) + 576, 0);
    STFS(R(1) + 580, 5);
    STFS(R(1) + 584, 4);
    STFS(R(6) + 200, 0);
    STFS(R(6) + 204, 5);
    STFS(R(6) + 208, 4);
    STFS(R(1) + 56, 1);
    STFS(R(1) + 60, 3);
    STFS(R(6) + 212, 1);
    STFS(R(6) + 216, 3);
    STFS(R(1) + 564, 6);
    STFS(R(1) + 568, 2);
    STFS(R(1) + 572, 4);
    STFS(R(6) + 232, 6);
    STFS(R(6) + 236, 2);
    STFS(R(6) + 240, 4);
    STFS(R(1) + 48, 3);
    STFS(R(1) + 52, 1);
    STFS(R(6) + 244, 3);
    STFS(R(6) + 248, 1);
    STFS(R(1) + 552, 6);
    STFS(R(1) + 556, 5);
    STFS(R(1) + 560, 4);
    STFS(R(6) + 264, 6);
    R(4) = FN_8007F780;
    R(5) = D_80355F30_24;
    STFS(R(6) + 268, 5);
    R(3) = 0;
    STFS(R(6) + 272, 4);
    STFS(R(1) + 40, 3);
    STFS(R(1) + 44, 3);
    STFS(R(6) + 276, 3);
    STFS(R(6) + 280, 3);
    STFS(R(1) + 540, 6);
    STFS(R(1) + 544, 5);
    STFS(R(1) + 548, 4);
    STFS(R(6) + 296, 6);
    STFS(R(6) + 300, 5);
    STFS(R(6) + 304, 4);
    STFS(R(1) + 32, 3);
    STFS(R(1) + 36, 3);
    STFS(R(6) + 308, 3);
    STFS(R(6) + 312, 3);
    STFS(R(1) + 528, 6);
    STFS(R(1) + 532, 5);
    STFS(R(1) + 536, 4);
    STFS(R(6) + 328, 6);
    STFS(R(6) + 332, 5);
    STFS(R(6) + 336, 4);
    STFS(R(1) + 24, 3);
    STFS(R(1) + 28, 3);
    STFS(R(6) + 340, 3);
    STFS(R(6) + 344, 3);
    STFS(R(1) + 516, 6);
    STFS(R(1) + 520, 5);
    STFS(R(1) + 524, 4);
    STFS(R(6) + 360, 6);
    STFS(R(6) + 364, 5);
    STFS(R(6) + 368, 4);
    STFS(R(1) + 16, 3);
    STFS(R(1) + 20, 3);
    STFS(R(6) + 372, 3);
    STFS(R(6) + 376, 3);
    STFS(R(1) + 504, 4);
    STFS(R(1) + 508, 4);
    STFS(R(1) + 512, 4);
    STFS(R(6) + 392, 4);
    STFS(R(6) + 396, 4);
    STFS(R(6) + 400, 4);
    STFS(R(1) + 8, 4);
    STFS(R(1) + 12, 4);
    STFS(R(6) + 404, 4);
    STFS(R(6) + 408, 4);
    BL(0x8007F6BCu, __register_global_object_802DC780);
}

/* 0x8007F6E0: not read further: uses fn_8007F700 (a function pointer) */
static void bg_7f6e0(GM_CTX) {
    R(3) = D_8030F520;
    R(5) = 32;
    R(4) = FN_8007F700;
    R(6) = 2;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x8007F700: not read further: calls __dl */
static void bg_7f700(GM_CTX) {
    I2_FN(0x8007F700u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) BL(0x8007F728u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x8007F740: not read further: uses fn_8007F700 (a function pointer) */
static void bg_7f740(GM_CTX) {
    R(3) = D_8030F560;
    R(5) = 32;
    R(4) = FN_8007F700;
    R(6) = 28;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x8007F760: not read further: uses fn_8007F700 (a function pointer) */
static void bg_7f760(GM_CTX) {
    R(3) = D_8030F8E0;
    R(5) = 32;
    R(4) = FN_8007F700;
    R(6) = 19;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x8007F780: not read further: uses fn_8007F700 (a function pointer) */
static void bg_7f780(GM_CTX) {
    R(3) = D_8030FB40;
    R(5) = 32;
    R(4) = FN_8007F700;
    R(6) = 13;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x8007F7A0: dBg_ctr_c::dBg_ctr_c; not read further: calls __construct_array_802DC9A0,
 * fn_8007F8A0; uses fn_8007F800 (a function pointer), fn_80006DF0 (a function pointer) */
static void ctr_ct(GM_CTX) {
    I2_FN(0x8007F7A0u);
    R(4) = FN_8007F800;
    R(5) = FN_80006DF0;
    R(6) = 8;
    NV_R(31, R(3));
    R(7) = 4;
    R(3) = R(3) + 96;
    BL(0x8007F7D4u, __construct_array_802DC9A0);
    R(3) = R(31);
    BL(0x8007F7DCu, hle_fn_8007F8A0);
    R(3) = R(31);
}

/* 0x8007F800: not read further: a leaf */
static void bg_7f800(GM_CTX) {

}

/* 0x8007F810: dBg_ctr_c::~dBg_ctr_c; not read further: calls dBg_ctr_c::release,
 * __destroy_arr_802DCA98, __dl; uses fn_80006DF0 (a function pointer) */
static void ctr_dt(GM_CTX) {
    I2_FN(0x8007F810u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8007F838u, hle_release__9dBg_ctr_cFv);
        R(3) = R(30) + 96;
        R(4) = FN_80006DF0;
        R(5) = 8;
        R(6) = 4;
        BL(0x8007F850u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8007F860u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8007F880: not read further: uses Physics::globalListHead */
static void bg_7f880(GM_CTX) {
    R(0) = 0;
    gm_set_u32(PHYSICS_GLOBALLISTHEAD, R(0));
    gm_set_u32(D_80429DE4, R(0));
    gm_set_u32(D_80429DE8, R(0));
    gm_set_u32(D_80429DEC, R(0));
}

/* 0x8007F8A0: not read further: a leaf (its arguments' fields only) */
static void bg_7f8a0(GM_CTX) {
    LFS(0, F_0_BE88);
    R(4) = 0;
    R(0) = 0 - 1;
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(4));
    gm_set_u32(R(3) + 12, R(4));
    gm_set_u32(R(3) + 16, R(4));
    gm_set_u32(R(3) + 20, R(4));
    gm_set_u32(R(3) + 24, R(4));
    gm_set_u32(R(3) + 40, R(4));
    gm_set_u32(R(3) + 28, R(4));
    gm_set_u32(R(3) + 44, R(4));
    gm_set_u32(R(3) + 32, R(4));
    gm_set_u32(R(3) + 48, R(4));
    gm_set_u32(R(3) + 36, R(4));
    gm_set_u32(R(3) + 52, R(4));
    gm_set_u8(R(3) + 220, R(4));
    gm_set_u32(R(3) + 224, R(0));
    STFS(R(3) + 176, 0);
    STFS(R(3) + 180, 0);
}

/* 0x8007F900: dBg_ctr_c::entry; not read further: uses Physics::globalListHead */
static void ctr_entry(GM_CTX) {
    R(0) = gm_u8(R(3) + 220);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(PHYSICS_GLOBALLISTHEAD);
        gm_set_u32(R(3) + 4, R(4));
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        gm_set_u32(PHYSICS_GLOBALLISTHEAD, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(4) + 8);
            gm_set_u32(R(3) + 8, R(0));
            gm_set_u32(R(4) + 8, R(3));
        } else {
            R(0) = gm_u32(D_80429DE4);
            gm_set_u32(R(3) + 8, R(0));
            gm_set_u32(D_80429DE4, R(3));
        }
        R(0) = 1;
        gm_set_u8(R(3) + 220, R(0));
    }
}

/* 0x8007F950: dBg_ctr_c::release; not read further: calls fn_8007F8A0; uses Physics::globalListHead
 * */
static void ctr_release(GM_CTX) {
    R(0) = gm_u8(R(3) + 220);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 4);
        if (CMPS(R(4), 0) == 0) {
            R(0) = gm_u32(R(3) + 8);
            gm_set_u32(D_80429DE4, R(0));
        } else {
            R(0) = gm_u32(R(3) + 8);
            gm_set_u32(R(4) + 8, R(0));
        }
        R(4) = gm_u32(R(3) + 8);
        if (CMPS(R(4), 0) == 0) {
            R(0) = gm_u32(R(3) + 4);
            gm_set_u32(PHYSICS_GLOBALLISTHEAD, R(0));
        } else {
            R(0) = gm_u32(R(3) + 4);
            gm_set_u32(R(4) + 4, R(0));
        }
        hle_fn_8007F8A0(ctx, base);
    }
}

/* 0x8007F9B0: Physics::baseSetup; not read further: uses fn_80080DC0 (a function pointer),
 * fn_80080DE0 (a function pointer), fn_80080E00 (a function pointer) */
static void phys_baseSetup(GM_CTX) {
    GM_FN(0x8007F9B0u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    NV_R(31, R(4) + 260);
    LFS(0, F_0_BE88);
    R(12) = FN_80080DC0;
    gm_set_u32(R(3) + 0, R(4));
    R(11) = FN_80080DE0;
    R(10) = FN_80080E00;
    gm_set_u32(R(3) + 188, R(31));
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 260);
    gm_set_u16(R(3) + 192, R(0));
    STFS(R(3) + 176, 0);
    STFS(R(3) + 180, 0);
    gm_set_u32(R(3) + 64, R(5));
    gm_set_u32(R(3) + 68, R(6));
    gm_set_u32(R(3) + 72, R(7));
    gm_set_u8(R(3) + 221, R(8));
    gm_set_u8(R(3) + 222, R(9));
    gm_set_u32(R(3) + 76, R(12));
    gm_set_u32(R(3) + 80, R(11));
    gm_set_u32(R(3) + 84, R(10));
    R(0) = gm_u32(D_80429DE8);
    if (CMPU(R(0), R(4)) != 0) {
        R(5) = gm_u32(D_80429DEC);
        gm_set_u32(D_80429DE8, R(4));
        R(0) = R(5) + 1;
        gm_set_u32(D_80429DEC, R(0));
    }
    R(0) = gm_u32(D_80429DEC);
    gm_set_u32(R(3) + 224, R(0));
}

/* 0x8007FA40: dBg_ctr_c::set; not read further: calls __save_fpr_entry_802DCCE0,
 * Physics::baseSetup, dBg_ctr_c::setOfs, dBg_ctr_c::calc, __restore_fpr_entry_802DCD2C */
static void ctr_set(GM_CTX) {
    I2_FN(0x8007FA40u);
    R(11) = R(1) + 48;
    BL(0x8007FA54u, __save_fpr_entry_802DCCE0);
    FMR(28, 1);
    NV_R(30, R(3));
    FMR(29, 2);
    NV_R(31, R(10));
    FMR(30, 3);
    FMR(31, 4);
    BL(0x8007FA78u, hle_baseSetup__7PhysicsFP8dActor_cPvPvPvUcUc);
    FMR(1, 28);
    R(3) = R(30);
    FMR(2, 29);
    R(4) = R(31);
    FMR(3, 30);
    FMR(4, 31);
    BL(0x8007FA94u, hle_setOfs__9dBg_ctr_cFffffP7mVec3_c);
    R(0) = 0;
    gm_set_u32(R(30) + 200, R(0));
    R(3) = R(30);
    BL(0x8007FAA4u, hle_calc__9dBg_ctr_cFv);
    R(11) = R(1) + 48;
    BL(0x8007FAACu, __restore_fpr_entry_802DCD2C);
}

/* 0x8007FAD0: not read further: calls dBg_ctr_c::set */
static void bg_7fad0(GM_CTX) {
    R(12) = R(5);
    R(11) = R(6);
    R(5) = R(7);
    R(6) = R(8);
    R(7) = R(9);
    R(8) = R(10);
    R(9) = gm_u8(R(1) + 11);
    R(10) = gm_u32(R(1) + 12);
    LFS(1, R(12) + 0);
    LFS(2, R(12) + 4);
    LFS(3, R(11) + 0);
    LFS(4, R(11) + 4);
    hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c(ctx, base);
}

/* 0x8007FB10: Physics::setup; not read further: calls fn_8007FAD0 */
static void phys_setup(GM_CTX) {
    I2_FN(0x8007FB10u);
    R(11) = R(5);
    R(10) = R(6);
    R(6) = R(1) + 16;
    LFS(0, R(5) + 4);
    LFS(1, R(5) + 0);
    LFS(2, R(5) + 12);
    LFS(3, R(5) + 8);
    R(5) = R(1) + 24;
    STFS(R(1) + 24, 1);
    R(9) = gm_u32(R(11) + 24);
    STFS(R(1) + 28, 0);
    STFS(R(1) + 16, 3);
    STFS(R(1) + 20, 2);
    gm_set_u32(R(1) + 8, R(7));
    R(7) = gm_u32(R(11) + 16);
    gm_set_u32(R(1) + 12, R(8));
    R(8) = gm_u32(R(11) + 20);
    BL(0x8007FB64u, hle_fn_8007FAD0);
}

/* 0x8007FB80: not read further: calls Physics::baseSetup, dBg_ctr_c::calc */
static void bg_7fb80(GM_CTX) {
    I2_FN(0x8007FB80u);
    FMR(31, 3);
    FMR(30, 2);
    FMR(29, 1);
    NV_R(31, R(3));
    BL(0x8007FBB0u, hle_baseSetup__7PhysicsFP8dActor_cPvPvPvUcUc);
    R(0) = 1;
    STFS(R(31) + 128, 29);
    R(3) = R(31);
    STFS(R(31) + 132, 30);
    STFS(R(31) + 144, 31);
    gm_set_u32(R(31) + 200, R(0));
    BL(0x8007FBCCu, hle_calc__9dBg_ctr_cFv);
}

/* 0x8007FBF0: dBg_ctr_c::setOfs; not read further: calls fn_8007FCE0, fn_8007FD10, fn_8007FD40,
 * fn_8007FD60 */
static void ctr_setOfs(GM_CTX) {
    I2_FN(0x8007FBF0u);
    LFS(0, F_1_BE8C);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    FMR(31, 4);
    FMR(30, 3);
    FMR(29, 2);
    NV_R(31, R(3));
    STFS(R(1) + 8, 0);
    STFS(R(1) + 12, 0);
    STFS(R(1) + 16, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(4) + 0);
        LFS(0, R(4) + 4);
        STFS(R(1) + 8, 2);
        STFS(R(1) + 12, 0);
    }
    LFS(0, R(1) + 8);
    R(3) = R(31);
    FS(1, F(1) * F(0));
    BL(0x8007FC60u, hle_fn_8007FCE0);
    LFS(0, R(1) + 12);
    R(3) = R(31);
    FS(1, F(29) * F(0));
    BL(0x8007FC70u, hle_fn_8007FD10);
    LFS(0, R(1) + 8);
    R(3) = R(31);
    FS(1, F(30) * F(0));
    BL(0x8007FC80u, hle_fn_8007FD40);
    LFS(0, R(1) + 12);
    R(3) = R(31);
    FS(1, F(31) * F(0));
    BL(0x8007FC90u, hle_fn_8007FD60);
}

/* 0x8007FCC0: not read further: calls dBg_ctr_c::setOfs */
static void bg_7fcc0(GM_CTX) {
    R(7) = R(4);
    LFS(1, R(4) + 0);
    LFS(3, R(5) + 0);
    R(4) = R(6);
    LFS(2, R(7) + 4);
    LFS(4, R(5) + 4);
    hle_setOfs__9dBg_ctr_cFffffP7mVec3_c(ctx, base);
}

/* 0x8007FCE0: not read further: a leaf (its arguments' fields only) */
static void bg_7fce0(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(3) + 208);
    LFS(0, R(4) + 208);
    LFS(2, R(3) + 128);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    FS(0, F(1) - F(0));
    STFS(R(3) + 128, 0);
    if (!CR_BIT(ctx, 2)) {
        FS(0, F(0) - F(2));
        STFS(R(3) + 176, 0);
    }
}

/* 0x8007FD10: not read further: a leaf (its arguments' fields only) */
static void bg_7fd10(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(3) + 208);
    LFS(0, R(4) + 212);
    LFS(2, R(3) + 132);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    FS(0, F(1) - F(0));
    STFS(R(3) + 132, 0);
    if (!CR_BIT(ctx, 2)) {
        FS(0, F(0) - F(2));
        STFS(R(3) + 180, 0);
    }
}

/* 0x8007FD40: not read further: a leaf (its arguments' fields only) */
static void bg_7fd40(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    LFS(0, R(4) + 208);
    FS(0, F(1) - F(0));
    STFS(R(3) + 136, 0);
}

/* 0x8007FD60: not read further: a leaf (its arguments' fields only) */
static void bg_7fd60(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    LFS(0, R(4) + 212);
    FS(0, F(1) - F(0));
    STFS(R(3) + 140, 0);
}

/* 0x8007FD80: Physics::setPtrToRotation; not read further: a leaf (its arguments' fields only) */
static void phys_setPtrToRotation(GM_CTX) {
    R(0) = gm_u32(R(3) + 188);
    if (CMPU(R(0), R(4)) != 0) {
        gm_set_u32(R(3) + 188, R(4));
        R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 0);
        gm_set_u16(R(3) + 192, R(0));
    }
}

/* 0x8007FDA0: dBg_ctr_c::calc; not read further: calls Actor_GetVec3WithValuesAdded,
 * dScStage_c::getLoopPosX, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, fn_80080170 */
static void ctr_calc(GM_CTX) {
    I2_FN(0x8007FDA0u);
    R(0) = 1;
    NV_R(30, R(3));
    gm_set_u32(R(3) + 60, R(0));
    R(3) = R(1) + 32;
    R(4) = gm_u32(R(30) + 0);
    BL(0x8007FDDCu, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, R(1) + 32);
    BL(0x8007FDE4u, hle_getLoopPosX__10dScStage_cFf);
    LFS(3, R(1) + 32);
    STFS(R(30) + 88, 3);
    R(0) = gm_u32(R(30) + 200);
    LFS(2, R(1) + 36);
    STFS(R(30) + 92, 2);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(3) = gm_u32(R(30) + 188);
    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 192);
    NV_R(31, (uint32_t)(int16_t)gm_u16(R(3) + 0));
    LFS(1, R(30) + 160);
    R(0) = R(31) - R(0);
    LFS(0, R(30) + 164);
    gm_set_u16(R(30) + 194, R(0));
    gm_set_u16(R(30) + 196, R(0));
    STFS(R(30) + 168, 1);
    STFS(R(30) + 172, 0);
    if (!CR_BIT(ctx, 2)) {
        gm_set_u16(R(1) + 10, R(31));
        R(3) = R(1) + 10;
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, F_0_00390625_BE90);
        FS(1, F(0) * F(1));
        BL(0x8007FE64u, hle_CosFIdx__Q24nw4r4mathFf);
        gm_set_u16(R(1) + 8, R(31));
        R(3) = R(1) + 8;
        FMR(31, 1);
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, F_0_00390625_BE90);
        FS(1, F(0) * F(1));
        BL(0x8007FE80u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(7, R(30) + 132);
        LFS(4, R(30) + 128);
        LFS(2, R(30) + 140);
        FS(13, F(7) * F(31));
        LFS(0, R(30) + 136);
        FS(12, F(4) * F(1));
        FS(9, F(4) * F(31));
        LFS(10, R(30) + 92);
        FS(8, F(7) * F(1));
        FS(11, F(13) + F(12));
        LFS(6, R(30) + 88);
        FS(5, F(2) * F(31));
        FS(4, F(2) * F(1));
        LFS(30, F_0_5_BE94);
        FS(3, F(0) * F(1));
        FS(2, F(0) * F(31));
        FS(11, F(10) + F(11));
        FS(1, F(5) + F(3));
        FS(0, F(2) - F(4));
        STFS(R(30) + 100, 11);
        FS(7, F(9) - F(8));
        FS(31, F(10) + F(1));
        FS(0, F(6) + F(0));
        FS(1, F(6) + F(7));
        STFS(R(30) + 116, 31);
        FS(7, F(11) + F(31));
        FS(5, F(5) + F(12));
        STFS(R(30) + 96, 1);
        FS(11, F(1) + F(0));
        FS(1, F(13) + F(3));
        STFS(R(30) + 112, 0);
        FS(12, F(7) * F(30));
        FS(4, F(9) - F(4));
        STFS(R(1) + 24, 11);
        FS(0, F(2) - F(8));
        FS(9, F(11) * F(30));
        STFS(R(1) + 28, 7);
        FS(3, F(10) + F(5));
        FS(2, F(6) + F(4));
        STFS(R(1) + 16, 9);
        FS(1, F(10) + F(1));
        FS(0, F(6) + F(0));
        STFS(R(30) + 108, 3);
        STFS(R(30) + 104, 2);
        STFS(R(30) + 120, 0);
        STFS(R(30) + 124, 1);
        STFS(R(1) + 20, 12);
        STFS(R(30) + 160, 9);
        STFS(R(30) + 164, 12);
    } else {
        LFS(1, R(30) + 128);
        LFS(0, R(30) + 132);
        FS(1, F(3) + F(1));
        FS(0, F(2) + F(0));
        STFS(R(30) + 88, 1);
        STFS(R(30) + 92, 0);
        STFS(R(30) + 160, 1);
        STFS(R(30) + 164, 0);
    }
    R(3) = R(30);
    BL(0x8007FF4Cu, hle_fn_80080170);
    R(3) = gm_u32(R(30) + 0);
    LFS(0, R(3) + 172);
    STFS(R(30) + 148, 0);
    LFS(0, R(3) + 176);
    STFS(R(30) + 152, 0);
    LFS(0, R(3) + 180);
    STFS(R(30) + 156, 0);
    gm_set_u16(R(30) + 192, R(31));
}

/* 0x8007FFA0: not read further: calls sqrt__Q23EGG7Math_f_Ff_802BE470, fn_80237ED0,
 * CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, dScStage_c::getLoopPosX */
static void bg_7ffa0(GM_CTX) {
    I2_FN(0x8007FFA0u);
    R(0) = gm_u32(R(3) + 208);
    NV_R(29, R(3));
    LFS(0, F_0_BE88);
    NV_R(27, R(4));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    STFS(R(1) + 24, 0);
    NV_R(31, gm_u32(R(4) + 20));
    NV_R(28, R(6));
    STFS(R(1) + 28, 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        LFS(2, R(5) + 0);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(4) + 216);
            FS(2, F(2) * F(0));
        }
        LFS(0, R(1) + 24);
        LFS(1, R(5) + 0);
        FS(0, F(0) + F(2));
        STFS(R(4) + 220, 1);
        STFS(R(1) + 24, 0);
    }
    LFS(1, R(1) + 28);
    LFS(0, R(5) + 4);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 194);
    FS(0, F(1) + F(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(1) + 28, 0);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(6), 2) == 0) {
            NV_R(30, R(4) + 60);
        } else {
            NV_R(30, R(4) + 52);
        }
        LFS(1, R(30) + 0);
        LFS(0, R(30) + 4);
        FS(1, F(1) * F(1));
        FS(0, F(0) * F(0));
        FS(1, F(1) + F(0));
        BL(0x80080054u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        FMR(31, 1);
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x80080064u, hle_fn_80237ED0);
        R(0) = (uint32_t)(int16_t)gm_u16(R(29) + 194);
        R(4) = R(1) + 10;
        R(0) = R(0) + R(3);
        gm_set_u16(R(1) + 10, R(0));
        NV_R(29, (uint32_t)(int16_t)R(0));
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, F_0_00390625_BE90);
        FS(1, F(0) * F(1));
        BL(0x80080088u, hle_CosFIdx__Q24nw4r4mathFf);
        FS(2, F(31) * F(1));
        LFS(1, R(30) + 0);
        LFS(0, R(1) + 24);
        R(3) = R(1) + 8;
        gm_set_u16(R(1) + 8, R(29));
        FS(1, F(2) - F(1));
        FS(0, F(0) + F(1));
        STFS(R(1) + 24, 0);
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, F_0_00390625_BE90);
        FS(1, F(0) * F(1));
        BL(0x800800B8u, hle_SinFIdx__Q24nw4r4mathFf);
        FS(2, F(31) * F(1));
        LFS(1, R(30) + 4);
        LFS(0, R(1) + 28);
        FS(1, F(2) - F(1));
        FS(0, F(0) + F(1));
        STFS(R(1) + 28, 0);
    }
    if (CMPS(R(28), 2) == 0) {
        LFS(1, F_0_BE88);
        LFS(0, R(1) + 24);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) STFS(R(1) + 28, 1);
    }
    LFS(1, R(31) + 0);
    LFS(0, R(1) + 24);
    FS(1, F(1) + F(0));
    BL(0x800800FCu, hle_getLoopPosX__10dScStage_cFf);
    STFS(R(31) + 0, 1);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    LFS(0, R(1) + 28);
    LFS(1, R(31) + 4);
    FS(0, F(1) + F(0));
    STFS(R(31) + 4, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(27) + 4);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(1) + 24);
            LFS(0, R(3) + 784);
            LFS(1, R(1) + 28);
            FS(0, F(0) + F(2));
            STFS(R(1) + 16, 2);
            STFS(R(3) + 784, 0);
            LFS(0, R(3) + 788);
            STFS(R(1) + 20, 1);
            FS(0, F(0) + F(1));
            STFS(R(3) + 788, 0);
        }
    }
    R(11) = R(1) + 64;
}

/* 0x80080170: not read further: calls fn_8007FFA0 */
static void bg_80170(GM_CTX) {
    I2_FN(0x80080170u);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 0);
    LFS(0, R(3) + 156);
    LFS(1, R(4) + 180);
    LFS(3, R(4) + 176);
    FS(4, F(1) - F(0));
    LFS(2, R(3) + 152);
    LFS(1, R(4) + 172);
    LFS(0, R(3) + 148);
    FS(2, F(3) - F(2));
    FS(1, F(1) - F(0));
    STFS(R(1) + 12, 2);
    STFS(R(1) + 8, 1);
    STFS(R(1) + 16, 4);
    LFS(0, R(3) + 176);
    FS(0, F(1) + F(0));
    STFS(R(1) + 8, 0);
    LFS(0, R(3) + 180);
    FS(0, F(2) + F(0));
    STFS(R(1) + 12, 0);
    NV_R(31, gm_u32(R(3) + 12));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(31);
        R(5) = R(1) + 8;
        R(6) = 0;
        BL(0x800801F4u, hle_fn_8007FFA0);
        NV_R(31, gm_u32(R(31) + 108));
    }
    NV_R(31, R(29));
    NV_R(30, 0);
    for (;;) {
        R(4) = gm_u32(R(31) + 24);
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(29);
            R(5) = R(1) + 8;
            R(6) = 1;
            BL(0x80080224u, hle_fn_8007FFA0);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, R(29));
    NV_R(30, 0);
    for (;;) {
        R(4) = gm_u32(R(31) + 40);
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(29);
            R(5) = R(1) + 8;
            R(6) = 2;
            BL(0x80080258u, hle_fn_8007FFA0);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) {
            LFS(0, F_0_BE88);
            STFS(R(29) + 176, 0);
            STFS(R(29) + 180, 0);
            return;
        }
        GM_LOOP();
    }
}

/* 0x80080290: dBg_ctr_c::addDokanMoveDiff; not read further: calls sqrt__Q23EGG7Math_f_Ff_802BE470,
 * fn_80237ED0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, dScStage_c::getLoopPosX */
static void ctr_addDokanMoveDiff(GM_CTX) {
    I2_FN(0x80080290u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 196);
    if (CMPS(R(0), 0) != 0) {
        LFS(2, R(4) + 4);
        LFS(0, R(3) + 92);
        LFS(1, R(4) + 0);
        FS(2, F(2) - F(0));
        LFS(0, R(3) + 88);
        FS(1, F(1) - F(0));
        STFS(R(1) + 36, 2);
        FS(0, F(2) * F(2));
        STFS(R(1) + 32, 1);
        FS(1, F(1) * F(1));
        FS(1, F(1) + F(0));
        BL(0x800802FCu, sqrt__Q23EGG7Math_f_Ff_802BE470);
        FMR(30, 1);
        LFS(1, R(1) + 36);
        LFS(2, R(1) + 32);
        BL(0x8008030Cu, hle_fn_80237ED0);
        R(0) = (uint32_t)(int16_t)gm_u16(R(29) + 196);
        R(4) = R(1) + 14;
        R(0) = R(0) + R(3);
        gm_set_u16(R(1) + 14, R(0));
        NV_R(31, (uint32_t)(int16_t)R(0));
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, F_0_00390625_BE90);
        FS(1, F(0) * F(1));
        BL(0x80080330u, hle_CosFIdx__Q24nw4r4mathFf);
        gm_set_u16(R(1) + 12, R(31));
        R(3) = R(1) + 12;
        FMR(31, 1);
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, F_0_00390625_BE90);
        FS(1, F(0) * F(1));
        BL(0x8008034Cu, hle_SinFIdx__Q24nw4r4mathFf);
        FS(3, F(30) * F(1));
        LFS(2, R(1) + 36);
        FS(1, F(30) * F(31));
        LFS(0, R(1) + 32);
        gm_set_u16(R(1) + 10, R(31));
        R(3) = R(1) + 10;
        FS(2, F(3) - F(2));
        FS(0, F(1) - F(0));
        STFS(R(1) + 20, 2);
        STFS(R(1) + 24, 0);
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, F_0_00390625_BE90);
        FS(1, F(0) * F(1));
        BL(0x80080384u, hle_CosFIdx__Q24nw4r4mathFf);
        FS(1, F(30) * F(1));
        LFS(0, R(29) + 88);
        FS(1, F(0) + F(1));
        BL(0x80080394u, hle_getLoopPosX__10dScStage_cFf);
        STFS(R(30) + 0, 1);
        R(3) = R(1) + 8;
        gm_set_u16(R(1) + 8, R(31));
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, F_0_00390625_BE90);
        FS(1, F(0) * F(1));
        BL(0x800803B0u, hle_SinFIdx__Q24nw4r4mathFf);
        FS(1, F(30) * F(1));
        LFS(0, R(29) + 92);
        FS(0, F(0) + F(1));
        STFS(R(30) + 4, 0);
    }
}

/* 0x800803F0: not read further: a leaf (its arguments' fields only) */
static void bg_803f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    if (CMPU(R(0), R(4)) != 0) {
        R(0) = gm_u32(R(3) + 28);
        if (CMPU(R(0), R(4)) != 0) {
            R(0) = gm_u32(R(3) + 32);
            R(5) = R(3) + 8;
            if (CMPU(R(0), R(4)) != 0) {
                R(0) = gm_u32(R(5) + 28);
                if (CMPU(R(0), R(4)) != 0) {
                    R(0) = 4;
                    R(5) = R(3);
                    R(6) = 0;
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(5) + 24);
                        if (CMPS(R(0), 0) == 0) {
                            R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                            R(5) = R(3) + R(0);
                            R(3) = 1;
                            gm_set_u32(R(5) + 24, R(4));
                            return;
                        }
                        R(5) = R(5) + 4;
                        R(6) = R(6) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0;
                            return;
                        }
                        GM_LOOP();
                    }
                } else {
                    R(3) = 1;
                }
            } else {
                R(3) = 1;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80080490: not read further: a leaf (its arguments' fields only) */
static void bg_80490(GM_CTX) {
    R(5) = gm_u32(R(3) + 24);
    R(4) = (uint32_t)(int8_t)R(4);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u8(R(5) + 152);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(4), (int32_t)R(0)) == 0) {
            R(3) = R(5);
            return;
        }
    }
    R(5) = gm_u32(R(3) + 28);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u8(R(5) + 152);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(4), (int32_t)R(0)) == 0) {
            R(3) = R(5);
            return;
        }
    }
    R(3) = R(3) + 8;
    R(5) = gm_u32(R(3) + 24);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u8(R(5) + 152);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(4), (int32_t)R(0)) == 0) {
            R(3) = R(5);
            return;
        }
    }
    R(5) = gm_u32(R(3) + 28);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u8(R(5) + 152);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(4), (int32_t)R(0)) == 0) {
            R(3) = R(5);
            return;
        }
    }
    R(3) = 0;
}

/* 0x80080530: not read further: a leaf (its arguments' fields only) */
static void bg_80530(GM_CTX) {
    R(0) = gm_u32(R(3) + 40);
    if (CMPU(R(0), R(4)) != 0) {
        R(0) = gm_u32(R(3) + 44);
        if (CMPU(R(0), R(4)) != 0) {
            R(0) = gm_u32(R(3) + 48);
            R(5) = R(3) + 8;
            if (CMPU(R(0), R(4)) != 0) {
                R(0) = gm_u32(R(5) + 44);
                if (CMPU(R(0), R(4)) != 0) {
                    R(0) = 4;
                    R(5) = R(3);
                    R(6) = 0;
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(5) + 40);
                        if (CMPS(R(0), 0) == 0) {
                            R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                            R(5) = R(3) + R(0);
                            R(3) = 1;
                            gm_set_u32(R(5) + 40, R(4));
                            return;
                        }
                        R(5) = R(5) + 4;
                        R(6) = R(6) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0;
                            return;
                        }
                        GM_LOOP();
                    }
                } else {
                    R(3) = 1;
                }
            } else {
                R(3) = 1;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x800805D0: not read further: a leaf (its arguments' fields only) */
static void bg_805d0(GM_CTX) {
    R(0) = gm_u32(R(3) + 60);
    R(5) = 0;
    R(4) = gm_u32(R(3) + 216);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(3) + 12, R(5));
    R(0) = R(4) & 0x1u;
    gm_set_u32(R(3) + 16, R(5));
    gm_set_u32(R(3) + 20, R(5));
    gm_set_u32(R(3) + 24, R(5));
    gm_set_u32(R(3) + 40, R(5));
    gm_set_u32(R(3) + 28, R(5));
    gm_set_u32(R(3) + 44, R(5));
    gm_set_u32(R(3) + 32, R(5));
    gm_set_u32(R(3) + 48, R(5));
    gm_set_u32(R(3) + 36, R(5));
    gm_set_u32(R(3) + 52, R(5));
    gm_set_u32(R(3) + 216, R(0));
    if (CR_BIT(ctx, 2)) {
        gm_set_u16(R(3) + 196, R(5));
    } else {
        gm_set_u32(R(3) + 60, R(5));
    }
}

/* 0x80080630: not read further: calls fn_800805D0; uses Physics::globalListHead */
static void bg_80630(GM_CTX) {
    I2_FN(0x80080630u);
    NV_R(31, gm_u32(PHYSICS_GLOBALLISTHEAD));
    for (;;) {
        if (CMPS(R(31), 0) == 0) return;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80080650u, hle_fn_800805D0);
        NV_R(31, gm_u32(R(31) + 4));
    }
}

/* 0x80080670: not read further: calls mMtx::rotationZ, PSMTXTrans_801C0BD0, PSMTXConcat_801C0540,
 * fn_8016F130, PSVECMag_801C14C0 */
static void bg_80670(GM_CTX) {
    I2_FN(0x80080670u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 200);
        if (CMPS(R(0), 1) != 0) {
            R(5) = gm_u32(R(3) + 188);
            R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 0);
            if (CMPS(R(0), 0) != 0) {
                LFS(0, R(3) + 96);
                R(0) = (uint32_t)-(int32_t)R(0);
                LFS(2, R(3) + 100);
                R(3) = R(1) + 120;
                FS(1, F(1) + F(0));
                LFS(0, F_0_BE88);
                STFS(R(1) + 52, 2);
                R(4) = R(1) + 8;
                STFS(R(1) + 48, 1);
                STFS(R(1) + 56, 0);
                gm_set_u16(R(1) + 8, R(0));
                BL(0x800807ACu, hle_rotationZ__4mMtxFPs);
                LFS(1, R(31) + 8);
                R(3) = R(1) + 72;
                LFS(0, R(1) + 56);
                LFS(2, R(31) + 4);
                FS(3, F(1) - F(0));
                LFS(0, R(1) + 52);
                LFS(1, R(31) + 0);
                FS(2, F(2) - F(0));
                LFS(0, R(1) + 48);
                STFS(R(1) + 20, 3);
                FS(1, F(1) - F(0));
                STFS(R(1) + 16, 2);
                STFS(R(1) + 12, 1);
                BL(0x800807E4u, PSMTXTrans_801C0BD0);
                R(3) = R(1) + 120;
                R(4) = R(1) + 72;
                R(5) = R(3);
                BL(0x800807F4u, PSMTXConcat_801C0540);
                R(3) = R(1) + 120;
                R(4) = R(1) + 36;
                BL(0x80080800u, hle_fn_8016F130);
                LFS(2, R(1) + 36);
                LFS(3, F_0_BE88);
                cr_fcmp(ctx, 0, F(2), F(3));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(30) + 136);
                    LFS(0, R(30) + 128);
                    FS(0, F(1) - F(0));
                    cr_fcmp(ctx, 0, F(2), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        LFS(2, R(1) + 40);
                        cr_fcmp(ctx, 0, F(2), F(3));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            LFS(1, R(30) + 140);
                            LFS(0, R(30) + 132);
                            FS(0, F(1) - F(0));
                            cr_fcmp(ctx, 0, F(2), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 1;
                                return;
                            }
                        }
                    }
                }
                R(3) = 0;
            } else {
                LFS(2, R(3) + 100);
                LFS(0, R(4) + 4);
                cr_fcmp(ctx, 0, F(0), F(2));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(2, R(3) + 116);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, R(3) + 112);
                        LFS(2, R(4) + 0);
                        FS(0, F(1) + F(0));
                        cr_fcmp(ctx, 0, F(2), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            LFS(0, R(3) + 96);
                            FS(0, F(1) + F(0));
                            cr_fcmp(ctx, 0, F(2), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 1;
                                return;
                            }
                        }
                    }
                }
                R(3) = 0;
            }
            return;
        }
        LFS(0, R(3) + 88);
        LFS(5, R(3) + 92);
        R(3) = R(1) + 24;
        FS(4, F(1) + F(0));
        LFS(3, F_0_BE88);
        LFS(2, R(4) + 8);
        LFS(1, R(4) + 4);
        LFS(0, R(4) + 0);
        FS(2, F(3) - F(2));
        FS(1, F(5) - F(1));
        STFS(R(1) + 60, 4);
        FS(0, F(4) - F(0));
        STFS(R(1) + 64, 5);
        STFS(R(1) + 68, 3);
        STFS(R(1) + 24, 0);
        STFS(R(1) + 28, 1);
        STFS(R(1) + 32, 2);
        BL(0x800806F4u, PSVECMag_801C14C0);
        LFS(0, R(30) + 144);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
        R(3) = 0;
    } else {
        R(3) = 0;
    }
}

/* 0x80080880: not read further: a leaf (its arguments' fields only) */
static void bg_80880(GM_CTX) {
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        FMR(0, 2);
        FMR(2, 1);
        FMR(1, 0);
    }
    R(5) = gm_u32(R(3) + 188);
    R(4) = D_802EF8C0;
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 0);
    R(5) = rotl32(R(0), 20) & 0xCu;
    R(0) = gm_u32(R(4) + R(5));
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(4) = R(3) + R(0);
    LFS(0, R(4) + 96);
    FS(0, F(3) + F(0));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) {
        R(4) = D_802EF8D0;
        R(0) = gm_u32(R(4) + R(5));
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        R(3) = R(3) + R(0);
        LFS(0, R(3) + 96);
        FS(0, F(3) + F(0));
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    } else {
        R(3) = 0;
    }
}

/* 0x80080900: not read further: calls fn_801611C0, fn_802390D0, fn_802394E0 */
static void bg_80900(GM_CTX) {
    I2_FN(0x80080900u);
    R(0) = gm_u32(R(3) + 0);
    NV_R(20, R(4));
    NV_R(21, R(5));
    NV_R(22, R(6));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 200);
        if (CMPS(R(0), 1) != 0) {
            LFS(1, R(4) + 0);
            LFS(0, R(4) + 12);
            LFS(2, R(4) + 8);
            cr_fcmp(ctx, 0, F(1), F(0));
            LFS(3, R(3) + 100);
            LFS(0, R(3) + 96);
            LFS(5, R(3) + 108);
            LFS(8, R(3) + 104);
            LFS(4, R(3) + 116);
            LFS(7, R(3) + 112);
            LFS(1, R(3) + 124);
            LFS(6, R(3) + 120);
            STFS(R(1) + 248, 0);
            STFS(R(1) + 252, 3);
            STFS(R(1) + 256, 2);
            STFS(R(1) + 260, 8);
            STFS(R(1) + 264, 5);
            STFS(R(1) + 268, 2);
            STFS(R(1) + 272, 7);
            STFS(R(1) + 276, 4);
            STFS(R(1) + 280, 2);
            STFS(R(1) + 284, 6);
            STFS(R(1) + 288, 1);
            STFS(R(1) + 292, 2);
            if (!CR_BIT(ctx, 2)) NV_R(22, 0);
            cr_cmp_s(ctx, 0, (int32_t)R(22), 1);
            NV_R(26, 0);
            NV_R(25, 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(3) + 188);
                LFS(1, R(4) + 4);
                LFS(0, R(4) + 16);
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
                cr_fcmp(ctx, 0, F(1), F(0));
                R(0) = (uint32_t)-(int32_t)R(0);
                NV_R(26, rotl32(R(0), 18) & 0x3u);
                if (CR_BIT(ctx, 0)) {
                    R(0) = R(26) + 2;
                    NV_R(26, R(0) & 0x3u);
                }
                R(0) = R(26) - 1;
                NV_R(25, R(0) & 0x3u);
            }
            LFS(31, F_1_BE8C);
            NV_R(27, R(1) + 248);
            NV_R(28, R(1) + 224);
            NV_R(29, R(1) + 236);
            NV_R(30, R(1) + 20);
            NV_R(31, R(1) + 68);
            NV_R(24, 0);
            NV_R(23, 0);
            for (;;) {
                cr_cmp_s(ctx, 0, (int32_t)R(22), 0);
                int go1 = 0;
                if (CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    R(0) = R(26) & 0xFFu;
                    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(23));
                    int go2 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        R(0) = R(25) & 0xFFu;
                        if (CMPS(R(0), (int32_t)R(23)) == 0) go1 = 1;
                    }
                    if (go2) {
                        { uint32_t ea_ = (uint32_t)(R(20) + 12); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
                        { uint32_t ea_ = (uint32_t)(R(20) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        LFS(6, R(20) + 8);
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (uint32_t)(R(20) + 20); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (uint32_t)(R(20) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (uint32_t)(R(31) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(7, R(20) + 4);
                        LFS(1, R(1) + 72);
                        { uint32_t ea_ = (uint32_t)(R(31) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        LFS(2, R(1) + 68);
                        LFS(3, R(1) + 8);
                        LFS(0, R(1) + 76);
                        FS(5, F(1) * F(3));
                        STFS(R(1) + 152, 2);
                        FS(4, F(0) * F(3));
                        LFS(8, R(20) + 0);
                        FS(2, F(2) * F(3));
                        STFS(R(1) + 156, 1);
                        FS(9, F(5) + F(7));
                        STFS(R(1) + 160, 0);
                        FS(3, F(4) + F(6));
                        FS(1, F(2) + F(8));
                        STFS(R(1) + 56, 2);
                        STFS(R(1) + 60, 5);
                        STFS(R(1) + 64, 4);
                        STFS(R(1) + 44, 8);
                        STFS(R(1) + 48, 7);
                        STFS(R(1) + 52, 6);
                        STFS(R(1) + 32, 1);
                        STFS(R(1) + 36, 9);
                        STFS(R(1) + 40, 3);
                        STFS(R(20) + 12, 1);
                        STFS(R(20) + 16, 9);
                        STFS(R(20) + 20, 3);
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t ea_ = (uint32_t)(R(29) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                            { uint32_t ea_ = (uint32_t)(R(28) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                            { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                            { uint32_t ea_ = (uint32_t)(R(29) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                            { uint32_t ea_ = (uint32_t)(R(28) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                            { uint32_t ea_ = (uint32_t)(R(30) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                            { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                            LFS(3, R(1) + 24);
                            { uint32_t ea_ = (uint32_t)(R(30) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                            LFS(1, R(1) + 20);
                            ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
                            LFS(0, R(1) + 28);
                            STFS(R(1) + 140, 1);
                            STFS(R(1) + 144, 3);
                            STFS(R(1) + 148, 0);
                            BL(0x80080CB0u, hle_fn_801611C0);
                            R(0) = R(3) + 16384;
                            gm_set_u16(R(21) + 0, R(0));
                        }
                        NV_R(24, 1);
                    }
                }
                if (go1) {
                    R(0) = R(23) + 1;
                    LFS(1, R(27) + 0);
                    R(0) = R(0) & 0x3u;
                    LFS(0, R(27) + 4);
                    R(0) = (int32_t)R(0) * 12;
                    R(7) = R(1) + 248;
                    LFS(3, R(27) + 8);
                    R(3) = R(20);
                    STFS(R(1) + 224, 1);
                    R(4) = R(1) + 224;
                    { uint32_t ea_ = R(7) + R(0); F(2) = ctx->ps1[2] = ldfs(base, ea_); R(7) = ea_; }
                    R(5) = R(1) + 8;
                    STFS(R(1) + 228, 0);
                    R(6) = 0;
                    LFS(1, R(7) + 4);
                    LFS(0, R(7) + 8);
                    STFS(R(1) + 232, 3);
                    STFS(R(1) + 236, 2);
                    STFS(R(1) + 240, 1);
                    STFS(R(1) + 244, 0);
                    BL(0x80080BD0u, hle_fn_802390D0);
                    cr_fcmp(ctx, 0, F(1), F(31));
                    if (CR_BIT(ctx, 0)) {
                        { uint32_t ea_ = (uint32_t)(R(20) + 12); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
                        { uint32_t ea_ = (uint32_t)(R(20) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        LFS(6, R(20) + 8);
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (uint32_t)(R(20) + 20); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (uint32_t)(R(20) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (uint32_t)(R(31) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(7, R(20) + 4);
                        LFS(1, R(1) + 72);
                        { uint32_t ea_ = (uint32_t)(R(31) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        LFS(2, R(1) + 68);
                        LFS(3, R(1) + 8);
                        LFS(0, R(1) + 76);
                        FS(5, F(1) * F(3));
                        STFS(R(1) + 152, 2);
                        FS(4, F(0) * F(3));
                        LFS(8, R(20) + 0);
                        FS(2, F(2) * F(3));
                        STFS(R(1) + 156, 1);
                        FS(9, F(5) + F(7));
                        STFS(R(1) + 160, 0);
                        FS(3, F(4) + F(6));
                        FS(1, F(2) + F(8));
                        STFS(R(1) + 56, 2);
                        STFS(R(1) + 60, 5);
                        STFS(R(1) + 64, 4);
                        STFS(R(1) + 44, 8);
                        STFS(R(1) + 48, 7);
                        STFS(R(1) + 52, 6);
                        STFS(R(1) + 32, 1);
                        STFS(R(1) + 36, 9);
                        STFS(R(1) + 40, 3);
                        STFS(R(20) + 12, 1);
                        STFS(R(20) + 16, 9);
                        STFS(R(20) + 20, 3);
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t ea_ = (uint32_t)(R(29) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                            { uint32_t ea_ = (uint32_t)(R(28) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                            { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                            { uint32_t ea_ = (uint32_t)(R(29) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                            { uint32_t ea_ = (uint32_t)(R(28) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                            { uint32_t ea_ = (uint32_t)(R(30) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                            { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                            LFS(3, R(1) + 24);
                            { uint32_t ea_ = (uint32_t)(R(30) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                            LFS(1, R(1) + 20);
                            ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
                            LFS(0, R(1) + 28);
                            STFS(R(1) + 140, 1);
                            STFS(R(1) + 144, 3);
                            STFS(R(1) + 148, 0);
                            BL(0x80080CB0u, hle_fn_801611C0);
                            R(0) = R(3) + 16384;
                            gm_set_u16(R(21) + 0, R(0));
                        }
                        NV_R(24, 1);
                    }
                }
                NV_R(23, R(23) + 1);
                NV_R(27, R(27) + 12);
                if (CMPS(R(23), 4) >= 0) {
                    R(0) = (uint32_t)-(int32_t)R(24);
                    R(0) = R(0) |R(24);
                    R(3) = rotl32(R(0), 1) & 0x1u;
                    R(11) = R(1) + 352;
                    return;
                }
                GM_LOOP();
            }
        } else {
            LFS(2, R(4) + 8);
            R(4) = R(1) + 192;
            LFS(1, R(3) + 92);
            R(5) = R(1) + 16;
            LFS(0, R(3) + 88);
            R(6) = R(1) + 12;
            LFS(3, R(3) + 144);
            R(3) = R(20);
            STFS(R(1) + 208, 0);
            STFS(R(1) + 212, 1);
            R(8) = gm_u32(R(1) + 208);
            STFS(R(1) + 216, 2);
            R(7) = gm_u32(R(1) + 212);
            R(0) = gm_u32(R(1) + 216);
            gm_set_u32(R(1) + 192, R(8));
            gm_set_u32(R(1) + 196, R(7));
            gm_set_u32(R(1) + 200, R(0));
            STFS(R(1) + 204, 3);
            BL(0x80080994u, fn_802394E0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
            } else {
                { uint32_t ea_ = (uint32_t)(R(20) + 12); psq_l(ctx, base, 0, ea_, 0, 0); }
                R(3) = R(1) + 128;
                { uint32_t ea_ = (uint32_t)(R(20) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
                LFS(6, R(20) + 8);
                { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                { uint32_t ea_ = (uint32_t)(R(20) + 20); psq_l(ctx, base, 0, ea_, 1, 0); }
                { uint32_t ea_ = (uint32_t)(R(20) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                LFS(7, R(20) + 4);
                LFS(1, R(1) + 132);
                { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                LFS(2, R(1) + 128);
                LFS(3, R(1) + 16);
                LFS(0, R(1) + 136);
                FS(5, F(1) * F(3));
                STFS(R(1) + 176, 2);
                FS(4, F(0) * F(3));
                LFS(8, R(20) + 0);
                FS(2, F(2) * F(3));
                STFS(R(1) + 180, 1);
                FS(9, F(5) + F(7));
                STFS(R(1) + 184, 0);
                FS(3, F(4) + F(6));
                FS(1, F(2) + F(8));
                STFS(R(1) + 116, 2);
                STFS(R(1) + 120, 5);
                STFS(R(1) + 124, 4);
                STFS(R(1) + 104, 8);
                STFS(R(1) + 108, 7);
                STFS(R(1) + 112, 6);
                STFS(R(1) + 92, 1);
                STFS(R(1) + 96, 9);
                STFS(R(1) + 100, 3);
                STFS(R(20) + 12, 1);
                STFS(R(20) + 16, 9);
                STFS(R(20) + 20, 3);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = R(1) + 208;
                    { uint32_t ea_ = (uint32_t)(R(20) + 12); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                    R(3) = R(1) + 80;
                    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (uint32_t)(R(20) + 20); psq_l(ctx, base, 0, ea_, 1, 0); }
                    { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                    LFS(3, R(1) + 84);
                    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                    LFS(1, R(1) + 80);
                    ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
                    LFS(0, R(1) + 88);
                    STFS(R(1) + 164, 1);
                    STFS(R(1) + 168, 3);
                    STFS(R(1) + 172, 0);
                    BL(0x80080A80u, hle_fn_801611C0);
                    R(3) = R(3) + 0x10000u;
                    R(0) = R(3) - 32768;
                    gm_set_u16(R(21) + 0, R(0));
                }
                R(3) = 1;
            }
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 352;
}

/* 0x80080D00: not read further: virtual calls */
static void bg_80d00(GM_CTX) {
    R(0) = gm_u32(R(3) + 208);
    R(0) = R(0) & 0x80000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 76);
        if (CMPS(R(12), 0) != 0) {
            R(3) = gm_u32(R(3) + 0);
            ctx->ctr = R(12);
            ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80080D34: not read further: a leaf */
static void bg_80d34(GM_CTX) {

}

/* 0x80080D40: not read further: virtual calls */
static void bg_80d40(GM_CTX) {
    R(0) = gm_u32(R(3) + 208);
    R(0) = R(0) & 0x100000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 80);
        if (CMPS(R(12), 0) != 0) {
            R(3) = gm_u32(R(3) + 0);
            ctx->ctr = R(12);
            ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80080D74: not read further: a leaf */
static void bg_80d74(GM_CTX) {

}

/* 0x80080D80: not read further: virtual calls */
static void bg_80d80(GM_CTX) {
    R(0) = gm_u32(R(3) + 208);
    R(0) = R(0) & 0x200000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 84);
        if (CMPS(R(12), 0) != 0) {
            R(3) = gm_u32(R(3) + 0);
            ctx->ctr = R(12);
            ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80080DB4: not read further: a leaf */
static void bg_80db4(GM_CTX) {

}

/* 0x80080DC0: not read further: a leaf (its arguments' fields only) */
static void bg_80dc0(GM_CTX) {
    LFS(1, R(3) + 236);
    LFS(0, F_0_BE88);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80080DE0: not read further: a leaf (its arguments' fields only) */
static void bg_80de0(GM_CTX) {
    LFS(1, R(3) + 236);
    LFS(0, F_0_BE88);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80080E00: not read further: a leaf (its arguments' fields only) */
static void bg_80e00(GM_CTX) {
    if (CMPS(R(5), 0) != 0) {
        LFS(1, R(3) + 232);
        LFS(0, F_0_BE88);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    } else {
        LFS(1, R(3) + 232);
        LFS(0, F_0_BE88);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80080E40: not read further: calls fn_80070C80 */
static void bg_80e40(GM_CTX) {
    I2_FN(0x80080E40u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 220);
    if (CMPS(R(0), 0) != 0) {
        R(7) = gm_u32(R(3) + 0);
        if (CMPS(R(7), 0) != 0) {
            R(0) = gm_u32(R(3) + 212);
            if (CMPS(R(0), 0) == 0) {
                R(5) = gm_u8(R(4) + 229);
                R(0) = gm_u8(R(3) + 221);
                R(0) = R(5) &R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = gm_u32(R(4) + 4);
                    if (CMPU(R(5), R(7)) != 0) {
                        R(0) = gm_u32(R(3) + 56);
                        if (CMPU(R(5), R(0)) != 0) {
                            R(0) = gm_u32(R(4) + 84);
                            if (CMPU(R(0), R(7)) != 0) {
                                R(4) = gm_u32(R(4) + 232);
                                R(0) = gm_u8(R(3) + 222);
                                R(4) = gm_u8(R(4) + 0);
                                if (CMPU(R(4), R(0)) == 0) {
                                    NV_R(28, rotl32(R(6), 2) & 0x3FCu);
                                    R(4) = D_802EF8E0;
                                    R(3) = gm_u32(R(3) + 208);
                                    R(0) = gm_u32(R(4) + R(28));
                                    R(0) = R(3) &R(0);
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = R(30);
                                        BL(0x80080F08u, hle_fn_80070C80);
                                        R(0) = R(3) & 0xFFu;
                                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                                        int go1 = 0;
                                        if (CR_BIT(ctx, 2)) {
                                            go1 = 1;
                                        } else {
                                            R(3) = R(30);
                                            BL(0x80080F1Cu, hle_fn_80070C80);
                                            R(0) = R(3) & 0xFFu;
                                            if (CMPU(R(0), 0x2u) != 0) {
                                                R(4) = gm_u32(R(29) + 208);
                                                R(0) = R(4) & 0x4000000u;
                                                CR0(ctx, R(0));
                                                if (!CR_BIT(ctx, 2)) {
                                                    R(3) = 0;
                                                    return;
                                                }
                                            } else {
                                                go1 = 1;
                                            }
                                        }
                                        if (go1) {
                                            R(4) = gm_u32(R(29) + 208);
                                            R(3) = D_802EF8F0;
                                            R(0) = gm_u32(R(3) + R(28));
                                            R(0) = R(4) &R(0);
                                            CR0(ctx, R(0));
                                            if (!CR_BIT(ctx, 2)) {
                                                R(3) = 0;
                                                return;
                                            }
                                        }
                                        R(0) = gm_u32(R(29) + 204);
                                        if (CMPS(R(0), 1) == 0) {
                                            R(0) = R(31) & 0x40u;
                                            CR0(ctx, R(0));
                                            if (!CR_BIT(ctx, 2)) {
                                                R(3) = 0;
                                                return;
                                            }
                                        } else {
                                            if (CMPS(R(0), 2) == 0) {
                                                R(0) = R(31) & 0x80u;
                                                CR0(ctx, R(0));
                                                if (!CR_BIT(ctx, 2)) {
                                                    R(3) = 0;
                                                    return;
                                                }
                                            } else {
                                                if (CMPS(R(0), 3) == 0) {
                                                    R(0) = R(31) & 0x10000000u;
                                                    R(0) = (rotl32(R(31), 0) & 0x100u) | (R(0) & ~0x100u);
                                                    CR0(ctx, R(0));
                                                    if (!CR_BIT(ctx, 2)) {
                                                        R(3) = 0;
                                                        return;
                                                    }
                                                } else {
                                                    if (CMPS(R(0), 4) == 0) {
                                                        R(0) = R(31) & 0x200u;
                                                        CR0(ctx, R(0));
                                                        if (!CR_BIT(ctx, 2)) {
                                                            R(3) = 0;
                                                            return;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        R(0) = R(4) & 0x800u;
                                        CR0(ctx, R(0));
                                        if (!CR_BIT(ctx, 2)) {
                                            R(0) = R(31) & 0x400u;
                                            CR0(ctx, R(0));
                                            if (!CR_BIT(ctx, 2)) {
                                                R(3) = 0;
                                                return;
                                            }
                                        }
                                        R(0) = R(4) & 0x1000u;
                                        CR0(ctx, R(0));
                                        if (!CR_BIT(ctx, 2)) {
                                            R(0) = R(31) & 0x800u;
                                            CR0(ctx, R(0));
                                            if (!CR_BIT(ctx, 2)) {
                                                R(3) = 0;
                                                return;
                                            }
                                        }
                                        R(3) = 1;
                                    } else {
                                        R(3) = 0;
                                    }
                                    return;
                                }
                            }
                        }
                    }
                }
            }
            R(3) = 0;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80081030: not read further: a leaf (its arguments' fields only) */
static void bg_81030(GM_CTX) {
    R(0) = R(4) & 0xA0000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x40000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 208);
            R(0) = R(0) & 0x800u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80081070: not read further: uses BGDatClass */
static void bg_81070(GM_CTX) {
    R(0) = 4;
    R(4) = D_8030FDFC;
    gm_set_u32(R(3) + 0, R(4));
    R(5) = R(3);
    R(6) = R(3);
    R(7) = R(3);
    gm_set_u32(BGDATCLASS, R(3));
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(5) + 4, R(4));
        R(8) = R(7) + 64;
        gm_set_u32(R(5) + 52, R(4));
        gm_set_u32(R(6) + 744, R(4));
        gm_set_u32(R(5) + 8, R(4));
        gm_set_u32(R(5) + 56, R(4));
        gm_set_u32(R(6) + 748, R(4));
        gm_set_u32(R(5) + 12, R(4));
        gm_set_u32(R(5) + 60, R(4));
        gm_set_u32(R(6) + 752, R(4));
        gm_set_u32(R(6) + 100, R(4));
        gm_set_u32(R(6) + 164, R(4));
        gm_set_u32(R(6) + 104, R(4));
        gm_set_u32(R(6) + 168, R(4));
        gm_set_u32(R(6) + 108, R(4));
        gm_set_u32(R(6) + 172, R(4));
        gm_set_u32(R(6) + 112, R(4));
        gm_set_u32(R(6) + 176, R(4));
        gm_set_u8(R(7) + 228, R(4));
        gm_set_u8(R(7) + 229, R(4));
        gm_set_u8(R(7) + 230, R(4));
        gm_set_u8(R(7) + 231, R(4));
        gm_set_u8(R(7) + 232, R(4));
        gm_set_u8(R(7) + 233, R(4));
        gm_set_u8(R(7) + 234, R(4));
        gm_set_u8(R(7) + 235, R(4));
        gm_set_u8(R(7) + 236, R(4));
        gm_set_u8(R(7) + 237, R(4));
        gm_set_u8(R(7) + 238, R(4));
        gm_set_u8(R(7) + 239, R(4));
        gm_set_u8(R(7) + 240, R(4));
        gm_set_u8(R(7) + 241, R(4));
        gm_set_u8(R(7) + 242, R(4));
        gm_set_u8(R(7) + 243, R(4));
        gm_set_u8(R(7) + 244, R(4));
        gm_set_u8(R(7) + 245, R(4));
        gm_set_u8(R(7) + 246, R(4));
        gm_set_u8(R(7) + 247, R(4));
        gm_set_u8(R(7) + 248, R(4));
        gm_set_u8(R(7) + 249, R(4));
        gm_set_u8(R(7) + 250, R(4));
        gm_set_u8(R(7) + 251, R(4));
        gm_set_u8(R(7) + 252, R(4));
        gm_set_u8(R(7) + 253, R(4));
        gm_set_u8(R(7) + 254, R(4));
        gm_set_u8(R(7) + 255, R(4));
        gm_set_u8(R(7) + 256, R(4));
        gm_set_u8(R(7) + 257, R(4));
        gm_set_u8(R(7) + 258, R(4));
        gm_set_u8(R(7) + 259, R(4));
        gm_set_u8(R(7) + 260, R(4));
        gm_set_u8(R(7) + 261, R(4));
        gm_set_u8(R(7) + 262, R(4));
        gm_set_u8(R(7) + 263, R(4));
        gm_set_u8(R(7) + 264, R(4));
        gm_set_u8(R(7) + 265, R(4));
        gm_set_u8(R(7) + 266, R(4));
        gm_set_u8(R(7) + 267, R(4));
        gm_set_u8(R(7) + 268, R(4));
        gm_set_u8(R(7) + 269, R(4));
        gm_set_u8(R(7) + 270, R(4));
        gm_set_u8(R(7) + 271, R(4));
        gm_set_u8(R(7) + 272, R(4));
        gm_set_u8(R(7) + 273, R(4));
        gm_set_u8(R(7) + 274, R(4));
        gm_set_u8(R(7) + 275, R(4));
        gm_set_u8(R(7) + 276, R(4));
        gm_set_u8(R(7) + 277, R(4));
        gm_set_u8(R(7) + 278, R(4));
        gm_set_u8(R(7) + 279, R(4));
        gm_set_u8(R(7) + 280, R(4));
        gm_set_u8(R(7) + 281, R(4));
        gm_set_u8(R(7) + 282, R(4));
        gm_set_u8(R(7) + 283, R(4));
        gm_set_u8(R(7) + 284, R(4));
        gm_set_u8(R(7) + 285, R(4));
        gm_set_u8(R(7) + 286, R(4));
        gm_set_u8(R(7) + 287, R(4));
        gm_set_u8(R(7) + 288, R(4));
        gm_set_u8(R(7) + 289, R(4));
        gm_set_u8(R(7) + 290, R(4));
        gm_set_u8(R(7) + 291, R(4));
        gm_set_u8(R(8) + 228, R(4));
        R(5) = R(5) + 12;
        R(6) = R(6) + 16;
        R(7) = R(7) + 128;
        gm_set_u8(R(8) + 229, R(4));
        gm_set_u8(R(8) + 230, R(4));
        gm_set_u8(R(8) + 231, R(4));
        gm_set_u8(R(8) + 232, R(4));
        gm_set_u8(R(8) + 233, R(4));
        gm_set_u8(R(8) + 234, R(4));
        gm_set_u8(R(8) + 235, R(4));
        gm_set_u8(R(8) + 236, R(4));
        gm_set_u8(R(8) + 237, R(4));
        gm_set_u8(R(8) + 238, R(4));
        gm_set_u8(R(8) + 239, R(4));
        gm_set_u8(R(8) + 240, R(4));
        gm_set_u8(R(8) + 241, R(4));
        gm_set_u8(R(8) + 242, R(4));
        gm_set_u8(R(8) + 243, R(4));
        gm_set_u8(R(8) + 244, R(4));
        gm_set_u8(R(8) + 245, R(4));
        gm_set_u8(R(8) + 246, R(4));
        gm_set_u8(R(8) + 247, R(4));
        gm_set_u8(R(8) + 248, R(4));
        gm_set_u8(R(8) + 249, R(4));
        gm_set_u8(R(8) + 250, R(4));
        gm_set_u8(R(8) + 251, R(4));
        gm_set_u8(R(8) + 252, R(4));
        gm_set_u8(R(8) + 253, R(4));
        gm_set_u8(R(8) + 254, R(4));
        gm_set_u8(R(8) + 255, R(4));
        gm_set_u8(R(8) + 256, R(4));
        gm_set_u8(R(8) + 257, R(4));
        gm_set_u8(R(8) + 258, R(4));
        gm_set_u8(R(8) + 259, R(4));
        gm_set_u8(R(8) + 260, R(4));
        gm_set_u8(R(8) + 261, R(4));
        gm_set_u8(R(8) + 262, R(4));
        gm_set_u8(R(8) + 263, R(4));
        gm_set_u8(R(8) + 264, R(4));
        gm_set_u8(R(8) + 265, R(4));
        gm_set_u8(R(8) + 266, R(4));
        gm_set_u8(R(8) + 267, R(4));
        gm_set_u8(R(8) + 268, R(4));
        gm_set_u8(R(8) + 269, R(4));
        gm_set_u8(R(8) + 270, R(4));
        gm_set_u8(R(8) + 271, R(4));
        gm_set_u8(R(8) + 272, R(4));
        gm_set_u8(R(8) + 273, R(4));
        gm_set_u8(R(8) + 274, R(4));
        gm_set_u8(R(8) + 275, R(4));
        gm_set_u8(R(8) + 276, R(4));
        gm_set_u8(R(8) + 277, R(4));
        gm_set_u8(R(8) + 278, R(4));
        gm_set_u8(R(8) + 279, R(4));
        gm_set_u8(R(8) + 280, R(4));
        gm_set_u8(R(8) + 281, R(4));
        gm_set_u8(R(8) + 282, R(4));
        gm_set_u8(R(8) + 283, R(4));
        gm_set_u8(R(8) + 284, R(4));
        gm_set_u8(R(8) + 285, R(4));
        gm_set_u8(R(8) + 286, R(4));
        gm_set_u8(R(8) + 287, R(4));
        gm_set_u8(R(8) + 288, R(4));
        gm_set_u8(R(8) + 289, R(4));
        gm_set_u8(R(8) + 290, R(4));
        gm_set_u8(R(8) + 291, R(4));
        ctx->ctr--;
        if (ctx->ctr == 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 740, R(0));
            return;
        }
        GM_LOOP();
    }
}

/* 0x80081300: not read further: calls __dl; uses BGDatClass; virtual calls */
static void bg_81300(GM_CTX) {
    I2_FN(0x80081300u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(23, R(3));
    NV_R(24, R(4));
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, R(23));
        R(4) = D_8030FDFC;
        gm_set_u32(R(3) + 0, R(4));
        NV_R(29, R(23));
        NV_R(26, 0);
        NV_R(31, 0);
        for (;;) {
            NV_R(28, R(30));
            NV_R(27, R(29));
            NV_R(25, 0);
            for (;;) {
                R(3) = gm_u32(R(28) + 52);
                if (CMPS(R(3), 0) != 0) {
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = 1;
                        R(12) = gm_u32(R(12) + 8);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80081370u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    gm_set_u32(R(28) + 52, R(31));
                }
                R(3) = gm_u32(R(27) + 744);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 28);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80081390u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    gm_set_u32(R(27) + 744, R(31));
                }
                NV_R(25, R(25) + 1);
                NV_R(27, R(27) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(25), 3);
                NV_R(28, R(28) + 4);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            NV_R(26, R(26) + 1);
            NV_R(29, R(29) + 16);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
            NV_R(30, R(30) + 12);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
        R(0) = 0;
        gm_set_u32(BGDATCLASS, R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(23);
            BL(0x800813D4u, __dl__FPv_802B9280);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(23);
}

/* 0x800813F0: GetTilesetName; not read further: a leaf */
static void GetTilesetName(GM_CTX) {
    R(4) = rotl32(R(4), 7) & 0xFFFFFF80u;
    R(0) = rotl32(R(5), 5) & 0xFFFFFFE0u;
    R(3) = R(3) + R(4);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 228;
}

/* 0x80081410: not read further: calls strncpy_802E19F8; uses dCd_c::m_instance */
static void bg_81410(GM_CTX) {
    I2_FN(0x80081410u);
    NV_R(30, R(3) + 228);
    NV_R(27, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(DCD_C_M_INSTANCE);
        R(3) = R(0) + R(31);
        R(0) = gm_u32(R(3) + 44);
        if (CMPS(R(0), 0) == 0) R(3) = 0;
        if (CMPS(R(3), 0) != 0) {
            R(5) = gm_u32(R(3) + 8);
            NV_R(28, R(30));
            gm_set_u32(R(1) + 8, R(5));
            NV_R(29, R(1) + 8);
            R(4) = R(5) + 32;
            R(3) = R(5) + 64;
            R(0) = R(5) + 96;
            gm_set_u32(R(1) + 12, R(4));
            NV_R(26, 0);
            gm_set_u32(R(1) + 16, R(3));
            gm_set_u32(R(1) + 20, R(0));
            for (;;) {
                R(4) = gm_u32(R(29) + 0);
                R(3) = R(28);
                R(5) = 32;
                BL(0x80081490u, strncpy_802E19F8);
                NV_R(26, R(26) + 1);
                NV_R(28, R(28) + 32);
                cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
                NV_R(29, R(29) + 4);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 128);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(31, R(31) + 944);
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
    }
}

/* 0x800814D0: not read further: calls sprintf_802E17DC, RetrieveFileFromArcAlt, GetTilesetName,
 * _Z19RetrieveFileFromArcPvPcS0_; uses dScStage_c::mCdArcName, DVDClass */
static void bg_814d0(GM_CTX) {
    I2_FN(0x800814D0u);
    R(0) = gm_u8(D_80429DF8);
    NV_R(23, R(3));
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    NV_R(30, D_8030FD68);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        R(3) = DSCSTAGE_C_MCDARCNAME;
        gm_set_u32(D_80429DF4, R(3));
        gm_set_u8(D_80429DF8, R(0));
    }
    NV_R(26, gm_u32(DVDCLASS));
    NV_R(29, R(23));
    NV_R(28, R(23));
    NV_R(25, 0);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(1) + 8;
        R(4) = D_8030FD68;
        R(5) = R(25) + 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80081538u, sprintf_802E17DC);
        R(4) = gm_u32(D_80429DF4);
        R(3) = R(26) + 4;
        R(5) = R(1) + 8;
        BL(0x80081548u, hle_RetrieveFileFromArcAlt);
        gm_set_u32(R(29) + 12, R(3));
        R(3) = R(1) + 8;
        R(4) = D_8030FD68_1C;
        R(5) = R(25) + 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80081560u, sprintf_802E17DC);
        R(4) = gm_u32(D_80429DF4);
        R(3) = R(26) + 4;
        R(5) = R(1) + 8;
        BL(0x80081570u, hle_RetrieveFileFromArcAlt);
        gm_set_u32(R(29) + 4, R(3));
        R(3) = R(1) + 8;
        R(4) = D_8030FD68_38;
        R(5) = R(25) + 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80081588u, sprintf_802E17DC);
        R(4) = gm_u32(D_80429DF4);
        R(3) = R(26) + 4;
        R(5) = R(1) + 8;
        BL(0x80081598u, hle_RetrieveFileFromArcAlt);
        gm_set_u32(R(29) + 8, R(3));
        NV_R(27, R(28));
        NV_R(24, 0);
        for (;;) {
            R(3) = R(23);
            R(4) = R(25);
            R(5) = R(24);
            BL(0x800815B4u, hle_GetTilesetName__FPvii);
            R(0) = gm_u8(R(3) + 0);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(23);
                R(4) = R(25);
                R(5) = R(24);
                BL(0x800815DCu, hle_GetTilesetName__FPvii);
                R(5) = R(3);
                R(3) = R(1) + 8;
                R(4) = D_8030FD68_54;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x800815F0u, sprintf_802E17DC);
                R(3) = R(23);
                R(4) = R(25);
                R(5) = R(24);
                BL(0x80081600u, hle_GetTilesetName__FPvii);
                R(4) = R(3);
                R(3) = R(26) + 4;
                R(5) = R(1) + 8;
                BL(0x80081610u, hle__Z19RetrieveFileFromArcPvPcS0_);
                gm_set_u32(R(27) + 100, R(3));
                R(3) = R(23);
                R(4) = R(25);
                R(5) = R(24);
                BL(0x80081624u, hle_GetTilesetName__FPvii);
                R(5) = R(3);
                R(3) = R(1) + 8;
                R(4) = D_8030FD68_68;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80081638u, sprintf_802E17DC);
                R(3) = R(23);
                R(4) = R(25);
                R(5) = R(24);
                BL(0x80081648u, hle_GetTilesetName__FPvii);
                R(4) = R(3);
                R(3) = R(26) + 4;
                R(5) = R(1) + 8;
                BL(0x80081658u, hle__Z19RetrieveFileFromArcPvPcS0_);
                gm_set_u32(R(27) + 164, R(3));
            } else {
                gm_set_u32(R(27) + 100, R(31));
                gm_set_u32(R(27) + 164, R(31));
            }
            NV_R(24, R(24) + 1);
            NV_R(27, R(27) + 4);
            if (CMPS(R(24), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(25, R(25) + 1);
        NV_R(28, R(28) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(29, R(29) + 12);
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 112;
            return;
        }
        GM_LOOP();
    }
}

/* 0x800816A0: not read further: calls fn_800818D0, fn_8016E630, OriginalTilesetLoadingThing */
static void bg_816a0(GM_CTX) {
    I2_FN(0x800816A0u);
    NV_R(21, R(3));
    NV_R(25, 0);
    NV_R(29, R(21));
    NV_R(30, GM_HA(D_8030FDE0));
    NV_R(28, R(21));
    NV_R(31, 0);
    for (;;) {
        BL(0x800816D0u, hle_fn_800818D0);
        NV_R(24, R(3));
        NV_R(27, R(29));
        NV_R(26, R(28));
        NV_R(22, 0);
        for (;;) {
            R(0) = gm_u32(R(27) + 4);
            if (CMPS(R(0), 0) == 0) {
                gm_set_u32(R(27) + 52, R(31));
                NV_R(23, 0);
            } else {
                R(4) = gm_u32(R(21) + 740);
                R(3) = R(24);
                R(5) = D_8030FDE0;
                R(6) = 32;
                R(7) = 0;
                BL(0x80081704u, hle_fn_8016E630);
                NV_R(23, R(3));
                R(5) = R(25);
                R(4) = R(23);
                R(6) = R(22);
                R(3) = 0;
                BL(0x8008171Cu, hle_OriginalTilesetLoadingThing);
                gm_set_u32(R(27) + 52, R(3));
            }
            NV_R(22, R(22) + 1);
            gm_set_u32(R(26) + 744, R(23));
            cr_cmp_s(ctx, 0, (int32_t)R(22), 3);
            NV_R(27, R(27) + 4);
            NV_R(26, R(26) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(25, R(25) + 1);
        NV_R(28, R(28) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(29, R(29) + 12);
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 64;
            R(3) = 1;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80081780: not read further: calls OriginalTilesetLoadingThing */
static void bg_81780(GM_CTX) {
    I2_FN(0x80081780u);
    R(0) = (int32_t)R(4) * 12;
    NV_R(31, R(3) + R(0));
    NV_R(30, 0);
    NV_R(29, R(4));
    for (;;) {
        R(0) = gm_u32(R(31) + 4);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(31) + 52);
            R(5) = R(29);
            R(6) = R(30);
            R(4) = 0;
            BL(0x800817C8u, hle_OriginalTilesetLoadingThing);
            gm_set_u32(R(31) + 52, R(3));
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 3) >= 0) return;
        GM_LOOP();
    }
}

/* 0x80081800: not read further: calls fn_80081410, fn_800814D0, fn_800816A0 */
static void bg_81800(GM_CTX) {
    I2_FN(0x80081800u);
    NV_R(31, R(3));
    gm_set_u32(R(3) + 740, R(4));
    BL(0x8008181Cu, hle_fn_80081410);
    R(3) = R(31);
    BL(0x80081824u, hle_fn_800814D0);
    R(3) = R(31);
    BL(0x8008182Cu, hle_fn_800816A0);
    R(3) = 1;
}

/* 0x80081870: not read further: a leaf (its arguments' fields only) */
static void bg_81870(GM_CTX) {
    R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = R(3) + R(4);
    R(0) = rotl32(R(6), 1) & 0x1FFFEu;
    R(3) = gm_u32(R(3) + 100);
    R(3) = gm_u16(R(3) + R(0));
}

/* 0x80081890: not read further: a leaf (its arguments' fields only) */
static void bg_81890(GM_CTX) {
    R(4) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(4);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 164);
    R(3) = R(0) + R(6);
}

/* 0x800818B0: not read further: a leaf (its arguments' fields only) */
static void bg_818b0(GM_CTX) {
    R(4) = (int32_t)R(4) * 12;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(4);
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 4);
}

/* 0x800818D0: not read further: a leaf */
static void bg_818d0(GM_CTX) {
    R(3) = 0x20000u;
    R(3) = R(3) + 3884;
}

/* 0x800818E0: not read further: a leaf (its arguments' fields only) */
static void bg_818e0(GM_CTX) {
    R(0) = rotl32(R(3), 1) & 0x1FFFEu;
    R(4) = D_802EF934;
    R(3) = gm_u16(R(4) + R(0));
}

/* 0x80081900: not read further: a leaf (its arguments' fields only) */
static void bg_81900(GM_CTX) {
    R(7) = 0;
    gm_set_u16(R(4) + 0, R(7));
    R(5) = D_802EF900;
    for (;;) {
        R(0) = gm_u16(R(4) + 0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = gm_u16(R(5) + R(0));
        if (CMPU(R(0), 0xFFFFu) == 0) {
            R(3) = R(7);
            return;
        }
        GM_LOOP();
        R(6) = gm_u16(R(4) + 0);
        R(0) = R(6) + 1;
        gm_set_u16(R(4) + 0, R(0));
        R(0) = rotl32(R(0), 1) & 0x1FFFEu;
        R(0) = gm_u16(R(5) + R(0));
        if (CMPU(R(3), R(0)) == 0) {
            R(7) = 1;
            R(3) = R(7);
            return;
        }
    }
}

/* 0x80081AB0: not read further: calls fn_800D87D0, fn_800D87B0, fn_80078510; uses dBg_c::m_bg_p */
static void bg_81ab0(GM_CTX) {
    I2_FN(0x80081AB0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(D_8042A000));
    R(3) = R(31);
    BL(0x80081AD4u, hle_fn_800D87D0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80081AE8u, hle_fn_800D87B0);
        if (CMPS(R(3), 0) != 0) {
            if (CMPU(R(30), 0x1Eu) == 0) {
                R(3) = 48;
                return;
            }
            if (CMPU(R(30), 0x30u) == 0) {
                R(3) = 30;
                return;
            }
            if (CMPU(R(30), 0x2Eu) == 0) {
                R(3) = 47;
                return;
            }
        }
        R(3) = R(31);
        R(4) = 1;
        BL(0x80081B2Cu, hle_fn_800D87B0);
        if (CMPS(R(3), 0) != 0) {
            if (CMPU(R(30), 0x3Bu) == 0) {
                R(3) = 55;
                return;
            }
            if (CMPU(R(30), 0x3Cu) == 0) {
                R(3) = 55;
                return;
            }
        }
    }
    R(3) = gm_u32(DBG_C_M_BG_P);
    BL(0x80081B5Cu, hle_fn_80078510);
    if (CMPS(R(3), 0) != 0) {
        if (CMPU(R(30), 0x3Bu) != 0) {
            if (CMPU(R(30), 0x3Cu) != 0) {
                R(3) = R(30);
            } else {
                R(3) = 55;
            }
        } else {
            R(3) = 55;
        }
        return;
    }
    R(3) = R(30);
}

/* 0x80081BA0: not read further: calls fn_80081AB0 */
static void bg_81ba0(GM_CTX) {
    I2_FN(0x80081BA0u);
    R(3) = 46;
    BL(0x80081BB4u, hle_fn_80081AB0);
    R(3) = R(3) & 0xFFFFu;
    R(0) = R(3) - 47;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80081BE0: not read further: uses dScStage_c::m_instance */
static void bg_81be0(GM_CTX) {
    R(6) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(3) = R(3) - 1;
    R(0) = gm_u8(R(6) + 4620);
    if (CMPS(R(3), (int32_t)R(0)) == 0) {
        R(0) = gm_u8(R(6) + 4621);
        R(3) = R(4) - 1;
        if (CMPS(R(3), (int32_t)R(0)) == 0) {
            if (CMPS(R(5), 0) < 0) {
                R(3) = 1;
                return;
            }
            R(0) = gm_u8(R(6) + 4622);
            R(3) = R(5) - 1;
            if (CMPS(R(3), (int32_t)R(0)) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80081C40: not read further: dBg_c (its fields past 0x90000, by use); calls fn_8008E770,
 * fn_8008E650, fn_8008E350, fn_8008E680, fn_8008E390; uses dScStage_c::m_instance,
 * dCd_c::m_instance, dBg_c::m_bg_p */
static void bg_81c40(GM_CTX) {
    I2_FN(0x80081C40u);
    NV_R(30, R(3));
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(3) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (int32_t)R(0) * 944;
    NV_R(31, R(3) + R(0));
    R(0) = gm_u32(R(31) + 44);
    if (CMPS(R(0), 0) == 0) NV_R(31, 0);
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(31);
    LFS(0, D_0);
    R(4) = R(1) + 8;
    R(5) = R(5) + 0x90000u;
    LFS(1, R(5) - 404);
    LFS(2, R(5) - 412);
    STFS(R(1) + 8, 2);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 0);
    BL(0x80081CACu, hle_fn_8008E770);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(0) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = R(0) & 0xFFu;
        BL(0x80081CD0u, hle_fn_8008E650);
        R(0) = R(3);
        R(3) = R(31);
        R(4) = R(0) & 0xFFu;
        BL(0x80081CE0u, hle_fn_8008E350);
    } else {
        if (CMPS(R(30), 1) == 0) {
            R(3) = R(31);
            R(4) = R(0) & 0xFFu;
            BL(0x80081CF0u, hle_fn_8008E680);
            R(0) = R(3);
            R(3) = R(31);
            R(4) = R(0) & 0xFFu;
            BL(0x80081D00u, hle_fn_8008E390);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x80081D20: not read further: calls fn_80081F40, fn_80082160, fn_800818D0, fn_8016E630, __nw,
 * fn_80081070, fn_80081800; uses dBgParameter_c::ms_Instance_p, GlobalScreenWidth,
 * GlobalScreenHeight, EGG::Heap::sCurrentHeap */
static void bg_81d20(GM_CTX) {
    I2_FN(0x80081D20u);
    R(4) = 0;
    R(5) = D_8030FE14;
    LFS(4, F_0_BEA0);
    R(0) = 2;
    NV_R(31, R(3));
    LFS(3, F_0_5_BEA4);
    gm_set_u32(R(3) + 0, R(5));
    LFS(0, F_M1e06);
    gm_set_u32(DBGPARAMETER_C_MS_INSTANCE_P, R(3));
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 16, R(4));
    gm_set_u32(R(3) + 28, R(4));
    gm_set_u32(R(3) + 40, R(4));
    gm_set_u32(R(3) + 8, R(4));
    gm_set_u32(R(3) + 20, R(4));
    gm_set_u32(R(3) + 32, R(4));
    gm_set_u32(R(3) + 44, R(4));
    gm_set_u32(R(3) + 12, R(4));
    gm_set_u32(R(3) + 24, R(4));
    gm_set_u32(R(3) + 36, R(4));
    gm_set_u32(R(3) + 48, R(4));
    STFS(R(3) + 52, 4);
    STFS(R(3) + 56, 4);
    STFS(R(3) + 60, 4);
    LFS(1, GLOBALSCREENWIDTH);
    STFS(R(3) + 64, 1);
    FS(1, F(3) * F(1));
    LFS(5, GLOBALSCREENHEIGHT);
    STFS(R(3) + 68, 5);
    FS(2, F(4) + F(1));
    FS(1, F(3) * F(5));
    STFS(R(3) + 88, 0);
    STFS(R(3) + 72, 2);
    FS(1, F(4) + F(1));
    STFS(R(3) + 80, 2);
    STFS(R(3) + 76, 1);
    STFS(R(3) + 84, 1);
    STFS(R(3) + 92, 0);
    STFS(R(3) + 96, 4);
    STFS(R(3) + 100, 4);
    STFS(R(3) + 104, 4);
    STFS(R(3) + 108, 4);
    LFS(0, GLOBALSCREENWIDTH);
    STFS(R(3) + 112, 0);
    LFS(0, GLOBALSCREENHEIGHT);
    STFS(R(3) + 116, 0);
    STFS(R(3) + 120, 4);
    STFS(R(3) + 124, 4);
    gm_set_u8(R(3) + 128, R(0));
    gm_set_u8(R(3) + 129, R(4));
    BL(0x80081E00u, hle_fn_80081F40);
    R(3) = R(31);
    BL(0x80081E08u, hle_fn_80082160);
    R(0) = gm_u8(D_80429E08);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x80081E18u, hle_fn_800818D0);
        R(3) = (int32_t)R(3) * 12;
        R(0) = 1;
        gm_set_u8(D_80429E08, R(0));
        R(0) = R(3) + 4096;
        gm_set_u32(D_80429E04, R(0));
    }
    R(3) = gm_u32(D_80429E04);
    R(4) = gm_u32(EGG_HEAP_SCURRENTHEAP);
    R(5) = D_8030FE08;
    R(6) = 32;
    R(7) = 0;
    BL(0x80081E48u, hle_fn_8016E630);
    gm_set_u32(R(31) + 148, R(3));
    R(4) = R(3);
    R(3) = 808;
    R(5) = 4;
    BL(0x80081E5Cu, __nw__FUlPQ23EGG4Heapi_802B9240);
    if (CMPS(R(3), 0) != 0) BL(0x80081E68u, hle_fn_80081070);
    R(4) = gm_u32(R(31) + 148);
    BL(0x80081E70u, hle_fn_80081800);
    R(3) = R(31);
}

/* 0x80081E90: not read further: calls fn_80082050, __dl; uses BGDatClass,
 * dBgParameter_c::ms_Instance_p; virtual calls */
static void bg_81e90(GM_CTX) {
    I2_FN(0x80081E90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = D_8030FE14;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x80081EC4u, hle_fn_80082050);
        R(3) = gm_u32(BGDATCLASS);
        if (CMPS(R(3), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 0);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x80081EE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(3) = gm_u32(R(30) + 148);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80081EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(30) + 148, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        gm_set_u32(DBGPARAMETER_C_MS_INSTANCE_P, R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80081F18u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80081F40: not read further: calls __nwa; uses mHeap::gameHeaps */
static void bg_81f40(GM_CTX) {
    I2_FN(0x80081F40u);
    NV_R(24, R(3));
    NV_R(25, 0);
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(29, GM_HA(MHEAP_GAMEHEAPS));
    NV_R(31, 1024);
    for (;;) {
        NV_R(27, R(24) + R(28));
        NV_R(26, 0);
        for (;;) {
            R(4) = gm_u32(MHEAP_GAMEHEAPS);
            R(3) = 0x10000u;
            R(5) = 4;
            BL(0x80081F84u, __nwa__FUlPQ23EGG4Heapi_802B9270);
            R(4) = R(3);
            ctx->ctr = R(31);
            for (;;) {
                gm_set_u16(R(4) + 0, R(30));
                gm_set_u16(R(4) + 2, R(30));
                gm_set_u16(R(4) + 4, R(30));
                gm_set_u16(R(4) + 6, R(30));
                gm_set_u16(R(4) + 8, R(30));
                gm_set_u16(R(4) + 10, R(30));
                gm_set_u16(R(4) + 12, R(30));
                gm_set_u16(R(4) + 14, R(30));
                gm_set_u16(R(4) + 16, R(30));
                gm_set_u16(R(4) + 18, R(30));
                gm_set_u16(R(4) + 20, R(30));
                gm_set_u16(R(4) + 22, R(30));
                gm_set_u16(R(4) + 24, R(30));
                gm_set_u16(R(4) + 26, R(30));
                gm_set_u16(R(4) + 28, R(30));
                gm_set_u16(R(4) + 30, R(30));
                gm_set_u16(R(4) + 32, R(30));
                gm_set_u16(R(4) + 34, R(30));
                gm_set_u16(R(4) + 36, R(30));
                gm_set_u16(R(4) + 38, R(30));
                gm_set_u16(R(4) + 40, R(30));
                gm_set_u16(R(4) + 42, R(30));
                gm_set_u16(R(4) + 44, R(30));
                gm_set_u16(R(4) + 46, R(30));
                gm_set_u16(R(4) + 48, R(30));
                gm_set_u16(R(4) + 50, R(30));
                gm_set_u16(R(4) + 52, R(30));
                gm_set_u16(R(4) + 54, R(30));
                gm_set_u16(R(4) + 56, R(30));
                gm_set_u16(R(4) + 58, R(30));
                gm_set_u16(R(4) + 60, R(30));
                gm_set_u16(R(4) + 62, R(30));
                R(4) = R(4) + 64;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
            NV_R(26, R(26) + 1);
            gm_set_u32(R(27) + 4, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
            NV_R(27, R(27) + 12);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(25, R(25) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(25), 3) >= 0) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80082050: not read further: calls fn_800820D0 */
static void bg_82050(GM_CTX) {
    I2_FN(0x80082050u);
    NV_R(27, R(3));
    NV_R(29, 0);
    NV_R(31, 0);
    for (;;) {
        NV_R(30, R(27) + R(31));
        NV_R(28, 0);
        for (;;) {
            R(0) = gm_u32(R(30) + 4);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(27);
                R(5) = R(29);
                R(4) = R(28) & 0xFFFFu;
                BL(0x80082094u, hle_fn_800820D0);
            }
            NV_R(28, R(28) + 1);
            NV_R(30, R(30) + 12);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 3) >= 0) {
            R(11) = R(1) + 32;
            return;
        }
        GM_LOOP();
    }
}

/* 0x800820D0: not read further: calls __dla */
static void bg_820d0(GM_CTX) {
    I2_FN(0x800820D0u);
    R(4) = (int32_t)R(4) * 12;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(4);
    NV_R(31, R(3) + R(0));
    R(3) = gm_u32(R(31) + 4);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80082100u, hle___dla__FPv);
        R(0) = 0;
        gm_set_u32(R(31) + 4, R(0));
    }
}

/* 0x80082120: not read further: a leaf (its arguments' fields only) */
static void bg_82120(GM_CTX) {
    R(7) = (int32_t)R(4) * 12;
    R(4) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(5), 1) & 0x1FFFEu;
    R(3) = R(3) + R(7);
    R(3) = R(3) + R(4);
    R(3) = gm_u32(R(3) + 4);
    R(3) = gm_u16(R(3) + R(0));
}

/* 0x80082140: not read further: a leaf (its arguments' fields only) */
static void bg_82140(GM_CTX) {
    R(8) = (int32_t)R(4) * 12;
    R(4) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(5), 1) & 0x1FFFEu;
    R(3) = R(3) + R(8);
    R(3) = R(3) + R(4);
    R(3) = gm_u32(R(3) + 4);
    gm_set_u16(R(3) + R(0), R(7));
}

/* 0x80082160: not read further: a leaf (its arguments' fields only) */
static void bg_82160(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 132, R(0));
    gm_set_u32(R(3) + 136, R(0));
    gm_set_u32(R(3) + 140, R(0));
    gm_set_u32(R(3) + 144, R(0));
}

/* 0x80082180: not read further: dBg_c (its fields past 0x90000, by use); uses dBg_c::m_bg_p */
static void bg_82180(GM_CTX) {
    R(4) = gm_u32(DBG_C_M_BG_P);
    LFS(3, R(3) + 56);
    R(4) = R(4) + 0x90000u;
    LFS(0, F_0_001_BEAC);
    LFS(2, R(4) - 344);
    FS(1, F(3) - F(2));
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(3), F(2));
        if (!CR_BIT(ctx, 1)) {
            R(0) = 1;
            gm_set_u8(R(3) + 128, R(0));
        } else {
            R(0) = 2;
            gm_set_u8(R(3) + 128, R(0));
        }
    } else {
        R(0) = 0;
        gm_set_u8(R(3) + 128, R(0));
    }
}

/* 0x800821E0: not read further: dBg_c (its fields past 0x90000, by use); uses dBg_c::m_bg_p */
static void bg_821e0(GM_CTX) {
    R(4) = gm_u32(DBG_C_M_BG_P);
    LFS(3, R(3) + 60);
    R(4) = R(4) + 0x90000u;
    LFS(0, F_0_001_BEAC);
    LFS(2, R(4) - 340);
    FS(1, F(3) - F(2));
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(3), F(2));
        if (!CR_BIT(ctx, 0)) {
            R(0) = 2;
            gm_set_u8(R(3) + 129, R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(3) + 129, R(0));
        }
    } else {
        R(0) = 0;
        gm_set_u8(R(3) + 129, R(0));
    }
}

/* 0x80082240: dBgParameter_c::getLoopScrollDispPosX; not read further: calls fn_800789A0,
 * fn_80078B40; uses dScStage_c::m_loopType, dBg_c::m_bg_p */
static void bgp_getLoopScrollDispPosX(GM_CTX) {
    I2_FN(0x80082240u);
    R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    FMR(29, 1);
    LFS(30, R(3) + 56);
    if (CMPS(R(0), 2) == 0) {
        R(3) = gm_u32(DBG_C_M_BG_P);
        BL(0x80082280u, hle_fn_800789A0);
        FMR(31, 1);
        R(3) = gm_u32(DBG_C_M_BG_P);
        BL(0x8008228Cu, hle_fn_80078B40);
        cr_fcmp(ctx, 0, F(30), F(31));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            FS(2, F(31) + F(1));
            LFS(0, F_0_5_BEA4);
            FS(0, F(2) * F(0));
            cr_fcmp(ctx, 0, F(29), F(0));
            if (CR_BIT(ctx, 1)) {
                FS(0, F(1) - F(31));
                FS(30, F(30) + F(0));
            }
        }
    }
    FMR(1, 30);
}

/* 0x800822E0: not read further: calls fn_80081AB0 */
static void bg_822e0(GM_CTX) {
    I2_FN(0x800822E0u);
    if (CMPS(R(4), 0) != 0) BL(0x800822F8u, hle_fn_80081AB0);
    R(3) = R(3) & 0x3FFu;
}

/* 0x80082310: not read further: calls __ct__Q23m3d9scnLeaf_cFv, mAllocator_c::mAllocator_c,
 * GKI_init_timer_list_800148F0 */
static void bg_82310(GM_CTX) {
    I2_FN(0x80082310u);
    NV_R(31, R(3));
    BL(0x80082328u, hle___ct__Q23m3d9scnLeaf_cFv);
    R(3) = R(31) + 8;
    R(4) = D_8030FE40;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x8008233Cu, hle___ct__12mAllocator_cFv);
    R(0) = 0;
    gm_set_u32(R(31) + 40, R(0));
    R(3) = R(31) + 56;
    gm_set_u32(R(31) + 44, R(0));
    BL(0x80082350u, hle_GKI_init_timer_list);
    R(3) = R(31);
}

/* 0x80082370: not read further: calls fn_80014910, mAllocator_c::~mAllocator_c,
 * __dt__Q23m3d9scnLeaf_cFv, __dl; virtual calls */
static void bg_82370(GM_CTX) {
    I2_FN(0x80082370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = D_8030FE40;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(D_8030FE40_10);
        ctx->ctr = R(12);
        { ctx->lr = 0x800823ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 56;
        R(4) = 0 - 1;
        BL(0x800823B8u, hle_fn_80014910);
        R(3) = R(30) + 8;
        R(4) = 0 - 1;
        BL(0x800823C4u, hle___dt__12mAllocator_cFv);
        if (CMPS(R(30), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x800823DCu, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800823ECu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80082410: not read further: calls mAllocator_c::setup, fn_80007510, fn_8016A0F0, fn_80160AD0,
 * fn_8016A2A0; virtual calls */
static void bg_82410(GM_CTX) {
    I2_FN(0x80082410u);
    R(0) = gm_u16(R(1) + 42);
    NV_R(30, R(10));
    gm_set_u16(R(3) + 36, R(4));
    NV_R(26, R(3));
    NV_R(27, R(6));
    NV_R(31, R(7));
    gm_set_u16(R(3) + 38, R(5));
    NV_R(28, R(8));
    NV_R(29, R(9));
    R(4) = R(30);
    gm_set_u16(R(3) + 52, R(0));
    R(5) = 32;
    gm_set_u16(R(3) + 48, R(6));
    gm_set_u16(R(3) + 50, R(7));
    R(3) = R(3) + 8;
    BL(0x80082464u, hle_setup__12mAllocator_cFPvi);
    R(3) = R(26);
    R(4) = R(26) + 8;
    R(5) = 0;
    BL(0x80082474u, hle_fn_80007510);
    R(0) = (int32_t)R(27) * (int32_t)R(31);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    NV_R(31, rotl32(R(0), 1) & 0xFFFFFFFEu);
    if (CR_BIT(ctx, 0)) {
        R(3) = R(26);
        R(4) = 6;
        R(5) = 1;
        BL(0x800824D4u, hle_fn_8016A0F0);
        NV_R(28, 0);
    } else {
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800824A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(R(26) + 40, R(3));
        R(5) = R(31);
        R(4) = 0;
        BL(0x800824B0u, fn_80160AD0);
        R(3) = R(26);
        R(4) = 6;
        R(5) = 0;
        BL(0x800824C0u, hle_fn_8016A0F0);
    }
    if (CMPS(R(29), 0) < 0) {
        R(3) = R(26);
        R(4) = 7;
        R(5) = 1;
        BL(0x80082530u, hle_fn_8016A0F0);
        NV_R(29, 0);
    } else {
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800824FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(R(26) + 44, R(3));
        R(5) = R(31);
        R(4) = 0;
        BL(0x8008250Cu, fn_80160AD0);
        R(3) = R(26);
        R(4) = 7;
        R(5) = 0;
        BL(0x8008251Cu, hle_fn_8016A0F0);
    }
    R(3) = R(26);
    R(4) = R(28);
    R(5) = R(29);
    BL(0x80082544u, hle_fn_8016A2A0);
    R(11) = R(1) + 32;
    R(3) = 1;
}

/* 0x80082560: not read further: calls fn_8016A5D0, free__Q23EGG4HeapFPvPQ23EGG4Heap,
 * free__Q23m3d9scnLeaf_cFv */
static void bg_82560(GM_CTX) {
    I2_FN(0x80082560u);
    NV_R(31, R(3));
    BL(0x80082578u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 28);
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = gm_u32(R(31) + 40);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x80082598u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
            R(0) = 0;
            gm_set_u32(R(31) + 40, R(0));
        }
        R(3) = gm_u32(R(31) + 44);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x800825B4u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
            R(0) = 0;
            gm_set_u32(R(31) + 44, R(0));
        }
        R(3) = R(31);
        BL(0x800825C4u, hle_free__Q23m3d9scnLeaf_cFv);
    }
}

/* 0x800825E0: not read further: calls fn_8016A110, fn_80082740, m3d::DisableIndirectTexturing,
 * ChangeAlphaUpdate, ChangeColorUpdate */
static void bg_825e0(GM_CTX) {
    I2_FN(0x800825E0u);
    R(4) = 6;
    R(5) = R(1) + 8;
    NV_R(31, R(3));
    BL(0x80082600u, hle_fn_8016A110);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(1) + 8);
        if (CMPS(R(0), 0) != 0) return;
    }
    R(0) = gm_u16(R(31) + 52);
    if (CMPU(R(0), 0x2u) == 0) {
        R(4) = gm_u32(R(31) + 40);
        R(3) = R(31);
        BL(0x8008262Cu, hle_fn_80082740);
        BL(0x80082630u, hle_DisableIndirectTexturing__3m3dFv);
        R(3) = 1;
        BL(0x80082638u, hle_ChangeAlphaUpdate__Fb);
        R(3) = 1;
        BL(0x80082640u, hle_ChangeColorUpdate__Fb);
    }
}

/* 0x80082660: not read further: calls fn_8016A110, fn_80082740 */
static void bg_82660(GM_CTX) {
    I2_FN(0x80082660u);
    R(4) = 7;
    R(5) = R(1) + 8;
    NV_R(31, R(3));
    BL(0x80082680u, hle_fn_8016A110);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(1) + 8);
        if (CMPS(R(0), 0) != 0) return;
    }
    R(0) = gm_u16(R(31) + 52);
    if (CMPU(R(0), 0x2u) != 0) {
        R(4) = gm_u32(R(31) + 40);
        R(3) = R(31);
        BL(0x800826ACu, hle_fn_80082740);
    }
}

/* 0x800826C0: not read further: a leaf (its arguments' fields only) */
static void bg_826c0(GM_CTX) {
    R(0) = gm_u16(R(3) + 48);
    R(3) = gm_u32(R(3) + 40);
    R(0) = (int32_t)R(5) * (int32_t)R(0);
    R(0) = R(4) + R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    gm_set_u16(R(3) + R(0), R(6));
}

/* 0x800826E0: not read further: dBg_c (its fields past 0x90000, by use); uses
 * dScStage_c::m_loopType, dBg_c::m_bg_p */
static void bg_826e0(GM_CTX) {
    GM_FN(0x800826E0u);   /* (no LR saved: r0 stays as the body leaves it) */
    R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    R(4) = gm_u32(DBG_C_M_BG_P);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(4) + 0x90000u;
        LFS(0, R(3) - 412);
        STFS(R(1) + 8, 0);
    } else {
        R(3) = R(4) + 0x90000u;
        LFS(0, F_16_BEB0);
        LFS(1, R(3) - 412);
        FS(0, F(1) - F(0));
        STFS(R(1) + 8, 0);
    }
    R(3) = R(4) + 0x90000u;
    LFS(0, F_16_BEB0);
    LFS(1, R(3) - 404);
    R(3) = gm_u32(R(1) + 8);
    FS(0, F(0) + F(1));
    STFS(R(1) + 12, 0);
    R(4) = gm_u32(R(1) + 12);
}

/* 0x80082740: not read further: dBg_c (its fields past 0x90000, by use); calls
 * __cvt_fp2unsigned_802DCC4C, fn_800826E0, GXSetCurrentMtx_801C9A60, fn_8010A9B0,
 * GXSetAlphaUpdate_801C8E40, GXSetColorUpdate_801C8E10, fn_80082BE0, fn_80082ED0 ...; uses
 * dBg_c::m_bg_p, dBgParameter_c::ms_Instance_p, dQuake_c::m_instance, dScStage_c::m_loopType */
static void bg_82740(GM_CTX) {
    I2_FN(0x80082740u);
    NV_R(21, gm_u32(DBG_C_M_BG_P));
    R(0) = 0x43300000u;
    NV_R(25, R(3));
    LFS(0, F_0_BEB4);
    R(3) = R(21) + 0x90000u;
    gm_set_u32(R(1) + 80, R(0));
    LFS(1, R(3) - 356);
    NV_R(26, R(4));
    LFS(28, R(3) + 12);
    cr_fcmp(ctx, 0, F(1), F(0));
    gm_set_u32(R(1) + 88, R(0));
    NV_R(31, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    if (CR_BIT(ctx, 1)) {
        LFS(0, F_1_BEBC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) LFS(28, F_0_5_BEB8);
    }
    LFS(1, F_28);
    LFS(0, F_0_999);
    FS(1, F(1) / F(28));
    FS(1, F(0) + F(1));
    BL(0x800827CCu, __cvt_fp2unsigned_802DCC4C);
    LFS(1, F_16_BEB0);
    NV_R(28, R(3) + 2);
    LFS(0, F_0_999);
    FS(1, F(1) / F(28));
    FS(1, F(0) + F(1));
    BL(0x800827E4u, __cvt_fp2unsigned_802DCC4C);
    R(0) = gm_u16(R(25) + 48);
    NV_R(27, R(3) + 2);
    if (CMPU(R(28), R(0)) > 0) NV_R(28, R(0));
    R(0) = gm_u16(R(25) + 50);
    if (CMPU(R(27), R(0)) > 0) NV_R(27, R(0));
    R(3) = R(25);
    BL(0x80082810u, hle_fn_800826E0);
    gm_set_u32(R(1) + 24, R(3));
    R(3) = R(25);
    gm_set_u32(R(1) + 28, R(4));
    BL(0x80082820u, hle_fn_800826E0);
    R(6) = R(21) + 0x90000u;
    R(5) = gm_u32(DQUAKE_C_M_INSTANCE);
    LFS(0, R(6) - 412);
    LFS(5, F_M16_BECC);
    LFS(2, R(6) - 404);
    FS(4, F(0) / F(5));
    R(6) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    gm_set_u32(R(1) + 16, R(3));
    LFS(7, R(31) + 56);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    LFS(1, R(5) + 40);
    FS(2, F(2) / F(5));
    LFS(8, R(31) + 60);
    LFS(0, R(5) + 44);
    { uint32_t ea_ = (uint32_t)(D_I2F_BED8); ctx->f[3].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 20, R(4));
    LFS(6, F_0_0625_BEC8);
    ctx->f[4].u = fctiw_bits(F(4), 1);
    ctx->f[2].u = fctiw_bits(F(2), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 96); st64(base, ea_, ctx->f[4].u); }
    FS(31, F(7) + F(1));
    FS(30, F(8) + F(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 104); st64(base, ea_, ctx->f[2].u); }
    R(3) = gm_u32(R(1) + 100);
    R(0) = gm_u32(R(1) + 108);
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(R(1) + 84, R(3));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 92, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 80); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 88); ctx->f[0].u = ld64(base, ea_); }
    FS(1, F(1) - F(3));
    FS(0, F(0) - F(3));
    FS(2, F(5) * F(1));
    FS(3, F(5) * F(0));
    if (!CR_BIT(ctx, 2)) {
        FS(1, F(31) - F(2));
        LFS(0, F_65536);
        FS(0, F(0) + F(1));
        FS(0, F(0) * F(6));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (uint32_t)(R(1) + 104); st64(base, ea_, ctx->f[0].u); }
        NV_R(30, gm_u32(R(1) + 108));
        NV_R(30, R(30) - 4096);
    } else {
        FS(0, F(31) - F(2));
        FS(0, F(0) * F(6));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (uint32_t)(R(1) + 104); st64(base, ea_, ctx->f[0].u); }
        NV_R(30, gm_u32(R(1) + 108));
        if (CMPS(R(30), 0) < 0) NV_R(30, 0);
    }
    FS(1, F(30) - F(3));
    LFS(0, F_0_0625_BEC8);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    FS(0, F(1) * F(0));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 104); st64(base, ea_, ctx->f[0].u); }
    NV_R(29, gm_u32(R(1) + 108));
    if (CMPS(R(29), 0) >= 0) {
        R(0) = gm_u16(R(25) + 50);
        R(0) = R(0) - R(27);
        if (CMPU(R(29), R(0)) > 0) NV_R(29, R(0));
    } else {
        NV_R(29, 0);
    }
    FS(0, F(30) - F(3));
    LFS(1, R(31) + 68);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    FS(29, F(31) - F(2));
    FS(28, F(0) - F(1));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(30) ^ 0x80000000u;
        gm_set_u32(R(1) + 92, R(0));
        { uint32_t ea_ = (uint32_t)(D_I2F_BED8); ctx->f[2].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(1) + 88); ctx->f[1].u = ld64(base, ea_); }
        LFS(0, F_16_BEB0);
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(29, F(29) - F(0));
    } else {
        R(0) = R(30) - 1;
        { uint32_t ea_ = (uint32_t)(D_I2F_BED8); ctx->f[2].u = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 84, R(0));
        LFS(0, F_16_BEB0);
        { uint32_t ea_ = (uint32_t)(R(1) + 80); ctx->f[1].u = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(29, F(29) - F(0));
    }
    R(0) = R(29) - 1;
    NV_R(22, GM_HA(D_802EF968));
    NV_R(21, R(0) ^ 0x80000000u);
    gm_set_u32(R(1) + 84, R(21));
    { uint32_t ea_ = D_802EF968; R(23) = ld32(base, ea_); R(22) = ea_; }
    R(3) = 27;
    { uint32_t ea_ = (uint32_t)(D_I2F_BED8); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 80); ctx->f[0].u = ld64(base, ea_); }
    NV_R(24, gm_u32(D_802EF968_4));
    FS(2, F(0) - F(2));
    LFS(0, F_16_BEB0);
    R(12) = gm_u32(D_802EF968_8);
    R(11) = gm_u32(D_802EF968_C);
    R(10) = gm_u32(D_802EF968_10);
    FS(0, F(0) * F(2));
    R(9) = gm_u32(D_802EF968_14);
    R(8) = gm_u32(D_802EF968_18);
    R(7) = gm_u32(D_802EF968_1C);
    FS(28, F(28) + F(0));
    R(6) = gm_u32(D_802EF968_20);
    R(5) = gm_u32(D_802EF968_24);
    R(4) = gm_u32(D_802EF968_28);
    R(0) = gm_u32(D_802EF968_2C);
    gm_set_u32(R(1) + 32, R(23));
    LFS(1, F_0_5_BEB8);
    gm_set_u32(R(1) + 36, R(24));
    gm_set_u32(R(1) + 40, R(12));
    gm_set_u32(R(1) + 44, R(11));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(9));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u32(R(1) + 60, R(7));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    LFS(0, R(31) + 64);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    FS(0, F(1) * F(0));
    STFS(R(1) + 44, 0);
    LFS(0, R(31) + 68);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    FS(0, F(1) * F(0));
    STFS(R(1) + 60, 0);
    BL(0x80082A4Cu, GXSetCurrentMtx_801C9A60);
    NV_R(21, gm_u32(D_80429E10));
    R(4) = 0;
    R(5) = 0;
    R(6) = 1;
    R(3) = gm_u32(R(21) + 36);
    BL(0x80082A64u, hle_fn_8010A9B0);
    R(0) = gm_u16(R(25) + 52);
    if (CMPU(R(0), 0x2u) == 0) {
        R(0) = gm_u8(R(25) + 54);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            BL(0x80082A90u, GXSetAlphaUpdate_801C8E40);
        } else {
            R(3) = 1;
            BL(0x80082A84u, GXSetAlphaUpdate_801C8E40);
        }
        R(3) = 1;
        BL(0x80082A98u, GXSetColorUpdate_801C8E10);
    }
    FMR(1, 29);
    gm_set_u32(R(1) + 8, R(29));
    FMR(2, 28);
    R(3) = R(25);
    R(7) = R(28);
    R(8) = R(27);
    R(9) = R(26);
    R(10) = R(30);
    R(6) = R(1) + 32;
    R(4) = 1;
    R(5) = 0;
    BL(0x80082AC8u, hle_fn_80082BE0);
    FMR(1, 31);
    R(3) = R(25);
    FMR(2, 30);
    R(5) = R(1) + 32;
    R(4) = 1;
    BL(0x80082AE0u, hle_fn_80082ED0);
    R(0) = gm_u8(R(21) + 84);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u16(R(25) + 52);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(21) + 36);
            R(4) = 0;
            R(5) = 0;
            R(6) = 0;
            BL(0x80082B0Cu, hle_fn_8010A9B0);
            R(0) = gm_u16(R(25) + 52);
            if (CMPU(R(0), 0x2u) == 0) {
                R(0) = gm_u8(R(25) + 54);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = 1;
                    BL(0x80082B2Cu, GXSetAlphaUpdate_801C8E40);
                }
            }
            FMR(1, 29);
            gm_set_u32(R(1) + 8, R(29));
            FMR(2, 28);
            R(3) = R(25);
            R(7) = R(28);
            R(8) = R(27);
            R(9) = R(26);
            R(10) = R(30);
            R(6) = R(1) + 32;
            R(4) = 0;
            R(5) = 1;
            BL(0x80082B5Cu, hle_fn_80082BE0);
            FMR(1, 31);
            R(3) = R(25);
            FMR(2, 30);
            R(5) = R(1) + 32;
            R(4) = 0;
            BL(0x80082B74u, hle_fn_80082ED0);
        }
    }
    BL(0x80082B78u, hle_fn_8010AA30);
    R(3) = 0;
    BL(0x80082B80u, GXSetCurrentMtx_801C9A60);
    R(3) = 0;
    BL(0x80082B88u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    BL(0x80082B90u, GXSetTevDirect_801C8130);
    R(3) = 1;
    BL(0x80082B98u, GXSetTevDirect_801C8130);
    R(0) = 0;
    gm_set_u8(R(25) + 54, R(0));
    R(11) = R(1) + 160;
}

/* 0x80082BE0: not read further: dBg_c (its fields past 0x90000, by use); calls fn_80087340,
 * hle_fn_80087360, PSMTXTrans_801C0BD0, PSMTXConcat_801C0540, GXLoadPosMtxImm_801C9940,
 * GXLoadNrmMtxImm_801C99C0, fn_800789A0, fn_80078B40 ...; uses dBg_c::m_bg_p */
static void bg_82be0(GM_CTX) {
    I2_FN(0x80082BE0u);
    R(0) = gm_u16(R(3) + 52);
    FMR(30, 1);
    FMR(31, 2);
    NV_R(23, gm_u32(R(1) + 248));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(17, R(3));
    NV_R(18, R(4));
    NV_R(24, R(6));
    NV_R(19, R(7));
    NV_R(20, R(8));
    NV_R(21, R(9));
    NV_R(22, R(10));
    if (CR_BIT(ctx, 2)) {
        BL(0x80082C50u, hle_fn_80087340);
    } else {
        if (CMPS(R(0), 1) == 0) {
            BL(0x80082C58u, hle_fn_80087360);
        } else {
            if (CMPS(R(0), 2) == 0) LFS(1, F_400);
        }
    }
    FMR(3, 1);
    R(3) = R(1) + 8;
    FMR(2, 31);
    ctx->f[1].u = ctx->f[30].u ^ 0x8000000000000000ull;
    BL(0x80082C74u, PSMTXTrans_801C0BD0);
    R(3) = R(24);
    R(4) = R(1) + 8;
    R(5) = R(1) + 56;
    BL(0x80082C84u, PSMTXConcat_801C0540);
    R(3) = R(1) + 56;
    R(4) = 27;
    BL(0x80082C90u, GXLoadPosMtxImm_801C9940);
    R(3) = R(1) + 56;
    R(4) = 27;
    BL(0x80082C9Cu, GXLoadNrmMtxImm_801C99C0);
    NV_R(26, gm_u32(DBG_C_M_BG_P));
    R(0) = 0x43300000u;
    LFS(0, F_M16_BECC);
    R(4) = R(26) + 0x90000u;
    gm_set_u32(R(1) + 112, R(0));
    LFS(1, R(4) - 412);
    R(3) = R(26);
    LFS(2, R(4) - 404);
    FS(1, F(1) / F(0));
    gm_set_u32(R(1) + 128, R(0));
    NV_R(24, gm_u32(D_80429E10));
    FS(0, F(2) / F(0));
    ctx->f[1].u = fctiw_bits(F(1), 1);
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 104); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (uint32_t)(R(1) + 120); st64(base, ea_, ctx->f[0].u); }
    R(4) = gm_u32(R(1) + 108);
    R(0) = gm_u32(R(1) + 124);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 116, R(4));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 132, R(0));
    BL(0x80082CF8u, hle_fn_800789A0);
    FMR(31, 1);
    R(3) = R(26);
    BL(0x80082D04u, hle_fn_80078B40);
    FS(0, F(1) - F(31));
    NV_R(30, gm_u8(R(24) + 84));
    NV_R(31, R(26) + 0x90000u);
    NV_R(27, 0);
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 136); st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(R(1) + 140);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
    { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(28) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    for (;;) {
        if (CMPU(R(27), R(20)) >= 0) {
            R(11) = R(1) + 208;
            return;
        }
        GM_LOOP();
        NV_R(29, R(22));
        NV_R(26, 0);
        for (;;) {
            if (CMPU(R(26), R(19)) >= 0) break;
            GM_LOOP();
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 2504);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(0), 1) != 0) {
                    if (CMPS(R(0), 2) != 0) {
                        if (CMPS(R(0), 3) == 0) {
                            R(4) = R(28) + R(29);
                            R(3) = gm_u16(R(17) + 48);
                            R(0) = divwu(R(4), R(28));
                            R(5) = (int32_t)R(3) * (int32_t)R(23);
                            R(3) = (int32_t)R(0) * (int32_t)R(28);
                            R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                            R(0) = R(21) + R(0);
                            R(3) = R(4) - R(3);
                            R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                            R(3) = R(3) + R(0);
                            NV_R(25, gm_u16(R(3) + 458));
                        }
                    } else {
                        R(4) = R(28) + R(29);
                        R(3) = gm_u16(R(17) + 48);
                        R(0) = divwu(R(4), R(28));
                        R(5) = (int32_t)R(3) * (int32_t)R(23);
                        R(3) = (int32_t)R(0) * (int32_t)R(28);
                        R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                        R(0) = R(21) + R(0);
                        R(3) = R(4) - R(3);
                        R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                        R(3) = R(3) + R(0);
                        NV_R(25, gm_u16(R(3) + 270));
                    }
                } else {
                    R(4) = R(28) + R(29);
                    R(3) = gm_u16(R(17) + 48);
                    R(0) = divwu(R(4), R(28));
                    R(5) = (int32_t)R(3) * (int32_t)R(23);
                    R(3) = (int32_t)R(0) * (int32_t)R(28);
                    R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                    R(0) = R(21) + R(0);
                    R(3) = R(4) - R(3);
                    R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                    R(3) = R(3) + R(0);
                    NV_R(25, gm_u16(R(3) + 78));
                }
            } else {
                R(3) = gm_u16(R(17) + 48);
                R(4) = R(3) + R(29);
                R(0) = divwu(R(4), R(3));
                R(5) = (int32_t)R(3) * (int32_t)R(23);
                R(3) = (int32_t)R(0) * (int32_t)R(3);
                R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                R(0) = R(21) + R(0);
                R(3) = R(4) - R(3);
                R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                NV_R(25, gm_u16(R(3) + R(0)));
            }
            NV_R(24, R(25) & 0x3FFu);
            CR0(ctx, R(24));
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(18), 0);
                int go1 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(24) + 0x10000u;
                    R(0) = R(3) - 704;
                    R(0) = R(0) & 0xFFFFu;
                    if (CMPU(R(0), 0x3Fu) <= 0) go1 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                    int go2 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(24), 0x2C0u);
                        int go3 = 0;
                        if (CR_BIT(ctx, 0)) {
                            go1 = 1;
                        } else {
                            if (CMPU(R(24), 0x2FFu) > 0) go1 = 1;
                        }
                        if (go3) {
                            R(3) = 1;
                            BL(0x80082E74u, hle_fn_8010AA40);
                            R(4) = R(26);
                            R(5) = R(27);
                            R(3) = R(24) & 0xFFFFu;
                            BL(0x80082E84u, hle_fn_8010AA60);
                            BL(0x80082E88u, hle_fn_8010AA90);
                        }
                    }
                    if (go2) {
                        R(3) = R(25);
                        R(4) = 1;
                        BL(0x80082E68u, hle_fn_800822E0);
                        NV_R(24, R(3));
                        R(3) = 1;
                        BL(0x80082E74u, hle_fn_8010AA40);
                        R(4) = R(26);
                        R(5) = R(27);
                        R(3) = R(24) & 0xFFFFu;
                        BL(0x80082E84u, hle_fn_8010AA60);
                        BL(0x80082E88u, hle_fn_8010AA90);
                    }
                }
                if (go1) {
                    if (CMPU(R(24), 0x100u) < 0) {
                        R(3) = R(25);
                        R(4) = 1;
                        BL(0x80082E68u, hle_fn_800822E0);
                        NV_R(24, R(3));
                    }
                    R(3) = 1;
                    BL(0x80082E74u, hle_fn_8010AA40);
                    R(4) = R(26);
                    R(5) = R(27);
                    R(3) = R(24) & 0xFFFFu;
                    BL(0x80082E84u, hle_fn_8010AA60);
                    BL(0x80082E88u, hle_fn_8010AA90);
                }
            }
            NV_R(29, R(29) + 1);
            NV_R(26, R(26) + 1);
        }
        NV_R(23, R(23) + 1);
        NV_R(27, R(27) + 1);
    }
}

/* 0x80082ED0: not read further: calls GXClearVtxDesc_801C4070, GXSetVtxDesc_801C37C0,
 * GXSetVtxAttrFmt_801C40B0, fn_80014630, fn_80014640, fn_800822E0, fn_800147E0, PSMTXTrans_801C0BD0
 * ...; uses dBgParameter_c::ms_Instance_p */
static void bg_82ed0(GM_CTX) {
    I2_FN(0x80082ED0u);
    R(7) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    FMR(27, 1);
    R(6) = gm_u32(D_80429E10);
    NV_R(28, R(3));
    LFS(0, R(7) + 68);
    NV_R(26, R(4));
    NV_R(30, gm_u8(R(6) + 84));
    FS(24, F(2) - F(0));
    NV_R(27, R(5));
    BL(0x80082F64u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x80082F70u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x80082F7Cu, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x80082F94u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x80082FACu, GXSetVtxAttrFmt_801C40B0);
    R(0) = gm_u32(R(28) + 56);
    if (CMPS(R(0), 0) != 0) {
        NV_R(29, gm_u32(R(28) + 60));
        LFS(31, F_16_BEB0);
        LFS(30, F_8_BEE4);
        LFS(29, D_512);
        LFS(28, F_0_BEB4);
        for (;;) {
            if (CMPS(R(29), 0) == 0) {
                R(11) = R(1) + 272;
                return;
            }
            GM_LOOP();
            R(3) = R(29);
            BL(0x80082FD8u, hle_fn_80014630);
            NV_R(31, R(3));
            R(3) = R(29);
            BL(0x80082FE4u, hle_fn_80014640);
            R(4) = R(3);
            R(3) = R(31) & 0xFFFFu;
            BL(0x80082FF0u, hle_fn_800822E0);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
            NV_R(28, R(3) & 0xFFFFu);
            int go1 = 0;
            if (CR_BIT(ctx, 2)) {
                R(0) = R(28) - 704;
                if (CMPU(R(0), 0x3Fu) <= 0) go1 = 1;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                int go2 = 0;
                if (CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    cr_cmp_u(ctx, 0, R(28), 0x2C0u);
                    int go3 = 0;
                    if (CR_BIT(ctx, 0)) {
                        go1 = 1;
                    } else {
                        if (CMPU(R(28), 0x2FFu) > 0) go1 = 1;
                    }
                    if (go3) {
                        if (CMPS(R(3), 3) == 0) {
                            FMR(22, 30);
                            R(3) = R(29);
                            FMR(21, 30);
                            BL(0x800831A4u, hle_fn_800147E0);
                            if (CMPS(R(3), 0) == 0) {
                                FS(22, F(30) - F(29));
                                FMR(21, 22);
                            } else {
                                if (CMPS(R(3), 1) == 0) {
                                    FS(22, F(30) + F(29));
                                    FS(21, F(30) - F(29));
                                } else {
                                    if (CMPS(R(3), 2) == 0) {
                                        FS(22, F(30) - F(29));
                                        FS(21, F(30) + F(29));
                                    } else {
                                        if (CMPS(R(3), 3) == 0) {
                                            FS(22, F(30) + F(29));
                                            FMR(21, 22);
                                        }
                                    }
                                }
                            }
                            ctx->f[1].u = ctx->f[27].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 152;
                            FS(0, F(24) + F(26));
                            FMR(3, 23);
                            FS(1, F(1) + F(25));
                            FS(2, F(21) + F(0));
                            FS(1, F(22) + F(1));
                            BL(0x80083214u, PSMTXTrans_801C0BD0);
                            R(3) = R(27);
                            R(4) = R(1) + 152;
                            R(5) = R(1) + 200;
                            BL(0x80083224u, PSMTXConcat_801C0540);
                            R(3) = R(29);
                            BL(0x8008322Cu, hle_fn_80014750);
                            R(3) = R(1) + 56;
                            R(4) = 122;
                            BL(0x80083238u, PSMTXRotRad_801C0970);
                            R(3) = R(1) + 200;
                            R(4) = R(1) + 56;
                            R(5) = R(3);
                            BL(0x80083248u, PSMTXConcat_801C0540);
                            ctx->f[1].u = ctx->f[22].u ^ 0x8000000000000000ull;
                            LFS(3, F_0_BEB4);
                            ctx->f[2].u = ctx->f[21].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 104;
                            BL(0x8008325Cu, PSMTXTrans_801C0BD0);
                            R(3) = R(1) + 200;
                            R(4) = R(1) + 104;
                            R(5) = R(3);
                            BL(0x8008326Cu, PSMTXConcat_801C0540);
                        } else {
                            ctx->f[0].u = ctx->f[27].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 152;
                            FMR(3, 23);
                            FS(2, F(24) + F(26));
                            FS(1, F(0) + F(25));
                            BL(0x80083288u, PSMTXTrans_801C0BD0);
                            R(3) = R(27);
                            R(4) = R(1) + 152;
                            R(5) = R(1) + 200;
                            BL(0x80083298u, PSMTXConcat_801C0540);
                        }
                        R(3) = R(1) + 200;
                        R(4) = 27;
                        BL(0x800832A4u, GXLoadPosMtxImm_801C9940);
                        R(3) = R(1) + 200;
                        R(4) = 27;
                        BL(0x800832B0u, GXLoadNrmMtxImm_801C99C0);
                        R(3) = 1;
                        BL(0x800832B8u, hle_fn_8010AA40);
                        if (CMPS(R(31), 3) != 0) {
                            FMR(1, 28);
                            LFS(3, F_0_BEB4);
                            FMR(2, 28);
                            R(3) = R(28);
                            BL(0x800832F8u, hle_fn_8010AA70);
                        } else {
                            R(3) = R(29);
                            BL(0x800832C8u, hle_fn_800147E0);
                            FMR(1, 28);
                            R(4) = R(3);
                            FMR(2, 28);
                            LFS(3, F_0_BEB4);
                            R(3) = R(28);
                            BL(0x800832E0u, hle_fn_8010AA80);
                        }
                        BL(0x800832FCu, hle_fn_8010AA90);
                    }
                }
                if (go2) {
                    if (CMPS(R(3), 2) == 0) {
                        ctx->f[1].u = ctx->f[27].u ^ 0x8000000000000000ull;
                        R(3) = R(1) + 152;
                        FS(0, F(24) + F(26));
                        FMR(3, 23);
                        FS(1, F(1) + F(25));
                        FS(2, F(30) + F(0));
                        FS(1, F(30) + F(1));
                        BL(0x80083110u, PSMTXTrans_801C0BD0);
                        R(3) = R(27);
                        R(4) = R(1) + 152;
                        R(5) = R(1) + 200;
                        BL(0x80083120u, PSMTXConcat_801C0540);
                        R(3) = R(29);
                        BL(0x80083128u, hle_fn_80014750);
                        R(3) = R(1) + 56;
                        R(4) = 122;
                        BL(0x80083134u, PSMTXRotRad_801C0970);
                        R(3) = R(1) + 200;
                        R(4) = R(1) + 56;
                        R(5) = R(3);
                        BL(0x80083144u, PSMTXConcat_801C0540);
                        R(3) = R(29);
                        BL(0x8008314Cu, hle_fn_80014710);
                        FMR(2, 1);
                        LFS(3, F_1_BEBC);
                        R(3) = R(1) + 8;
                        BL(0x8008315Cu, PSMTXScale_801C0C60);
                        R(3) = R(1) + 200;
                        R(4) = R(1) + 8;
                        R(5) = R(3);
                        BL(0x8008316Cu, PSMTXConcat_801C0540);
                        ctx->f[1].u = ctx->f[30].u ^ 0x8000000000000000ull;
                        LFS(3, F_0_BEB4);
                        R(3) = R(1) + 104;
                        FMR(2, 1);
                        BL(0x80083180u, PSMTXTrans_801C0BD0);
                        R(3) = R(1) + 200;
                        R(4) = R(1) + 104;
                        R(5) = R(3);
                        BL(0x80083190u, PSMTXConcat_801C0540);
                    } else {
                        if (CMPS(R(3), 3) == 0) {
                            FMR(22, 30);
                            R(3) = R(29);
                            FMR(21, 30);
                            BL(0x800831A4u, hle_fn_800147E0);
                            if (CMPS(R(3), 0) == 0) {
                                FS(22, F(30) - F(29));
                                FMR(21, 22);
                            } else {
                                if (CMPS(R(3), 1) == 0) {
                                    FS(22, F(30) + F(29));
                                    FS(21, F(30) - F(29));
                                } else {
                                    if (CMPS(R(3), 2) == 0) {
                                        FS(22, F(30) - F(29));
                                        FS(21, F(30) + F(29));
                                    } else {
                                        if (CMPS(R(3), 3) == 0) {
                                            FS(22, F(30) + F(29));
                                            FMR(21, 22);
                                        }
                                    }
                                }
                            }
                            ctx->f[1].u = ctx->f[27].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 152;
                            FS(0, F(24) + F(26));
                            FMR(3, 23);
                            FS(1, F(1) + F(25));
                            FS(2, F(21) + F(0));
                            FS(1, F(22) + F(1));
                            BL(0x80083214u, PSMTXTrans_801C0BD0);
                            R(3) = R(27);
                            R(4) = R(1) + 152;
                            R(5) = R(1) + 200;
                            BL(0x80083224u, PSMTXConcat_801C0540);
                            R(3) = R(29);
                            BL(0x8008322Cu, hle_fn_80014750);
                            R(3) = R(1) + 56;
                            R(4) = 122;
                            BL(0x80083238u, PSMTXRotRad_801C0970);
                            R(3) = R(1) + 200;
                            R(4) = R(1) + 56;
                            R(5) = R(3);
                            BL(0x80083248u, PSMTXConcat_801C0540);
                            ctx->f[1].u = ctx->f[22].u ^ 0x8000000000000000ull;
                            LFS(3, F_0_BEB4);
                            ctx->f[2].u = ctx->f[21].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 104;
                            BL(0x8008325Cu, PSMTXTrans_801C0BD0);
                            R(3) = R(1) + 200;
                            R(4) = R(1) + 104;
                            R(5) = R(3);
                            BL(0x8008326Cu, PSMTXConcat_801C0540);
                        } else {
                            ctx->f[0].u = ctx->f[27].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 152;
                            FMR(3, 23);
                            FS(2, F(24) + F(26));
                            FS(1, F(0) + F(25));
                            BL(0x80083288u, PSMTXTrans_801C0BD0);
                            R(3) = R(27);
                            R(4) = R(1) + 152;
                            R(5) = R(1) + 200;
                            BL(0x80083298u, PSMTXConcat_801C0540);
                        }
                    }
                    R(3) = R(1) + 200;
                    R(4) = 27;
                    BL(0x800832A4u, GXLoadPosMtxImm_801C9940);
                    R(3) = R(1) + 200;
                    R(4) = 27;
                    BL(0x800832B0u, GXLoadNrmMtxImm_801C99C0);
                    R(3) = 1;
                    BL(0x800832B8u, hle_fn_8010AA40);
                    if (CMPS(R(31), 3) != 0) {
                        FMR(1, 28);
                        LFS(3, F_0_BEB4);
                        FMR(2, 28);
                        R(3) = R(28);
                        BL(0x800832F8u, hle_fn_8010AA70);
                    } else {
                        R(3) = R(29);
                        BL(0x800832C8u, hle_fn_800147E0);
                        FMR(1, 28);
                        R(4) = R(3);
                        FMR(2, 28);
                        LFS(3, F_0_BEB4);
                        R(3) = R(28);
                        BL(0x800832E0u, hle_fn_8010AA80);
                    }
                    BL(0x800832FCu, hle_fn_8010AA90);
                }
            }
            if (go1) {
                R(3) = R(29);
                BL(0x8008302Cu, hle_fn_80014670);
                FMR(25, 1);
                R(3) = R(29);
                BL(0x80083038u, hle_fn_80014680);
                FMR(26, 1);
                R(3) = R(29);
                BL(0x80083044u, hle_fn_80014690);
                FMR(23, 1);
                R(3) = R(29);
                BL(0x80083050u, hle_fn_800146C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                NV_R(31, R(3));
                if (CR_BIT(ctx, 2)) {
                    ctx->f[1].u = ctx->f[27].u ^ 0x8000000000000000ull;
                    R(3) = R(1) + 152;
                    FS(0, F(24) + F(26));
                    FMR(3, 23);
                    FS(1, F(1) + F(25));
                    FS(2, F(31) + F(0));
                    FS(1, F(30) + F(1));
                    BL(0x80083090u, PSMTXTrans_801C0BD0);
                    R(3) = R(27);
                    R(4) = R(1) + 152;
                    R(5) = R(1) + 200;
                    BL(0x800830A0u, PSMTXConcat_801C0540);
                    R(3) = R(29);
                    BL(0x800830A8u, hle_fn_80014710);
                    FMR(2, 1);
                    LFS(3, F_1_BEBC);
                    R(3) = R(1) + 8;
                    BL(0x800830B8u, PSMTXScale_801C0C60);
                    R(3) = R(1) + 200;
                    R(4) = R(1) + 8;
                    R(5) = R(3);
                    BL(0x800830C8u, PSMTXConcat_801C0540);
                    ctx->f[1].u = ctx->f[30].u ^ 0x8000000000000000ull;
                    LFS(3, F_0_BEB4);
                    ctx->f[2].u = ctx->f[31].u ^ 0x8000000000000000ull;
                    R(3) = R(1) + 104;
                    BL(0x800830DCu, PSMTXTrans_801C0BD0);
                    R(3) = R(1) + 200;
                    R(4) = R(1) + 104;
                    R(5) = R(3);
                    BL(0x800830ECu, PSMTXConcat_801C0540);
                } else {
                    if (CMPS(R(3), 2) == 0) {
                        ctx->f[1].u = ctx->f[27].u ^ 0x8000000000000000ull;
                        R(3) = R(1) + 152;
                        FS(0, F(24) + F(26));
                        FMR(3, 23);
                        FS(1, F(1) + F(25));
                        FS(2, F(30) + F(0));
                        FS(1, F(30) + F(1));
                        BL(0x80083110u, PSMTXTrans_801C0BD0);
                        R(3) = R(27);
                        R(4) = R(1) + 152;
                        R(5) = R(1) + 200;
                        BL(0x80083120u, PSMTXConcat_801C0540);
                        R(3) = R(29);
                        BL(0x80083128u, hle_fn_80014750);
                        R(3) = R(1) + 56;
                        R(4) = 122;
                        BL(0x80083134u, PSMTXRotRad_801C0970);
                        R(3) = R(1) + 200;
                        R(4) = R(1) + 56;
                        R(5) = R(3);
                        BL(0x80083144u, PSMTXConcat_801C0540);
                        R(3) = R(29);
                        BL(0x8008314Cu, hle_fn_80014710);
                        FMR(2, 1);
                        LFS(3, F_1_BEBC);
                        R(3) = R(1) + 8;
                        BL(0x8008315Cu, PSMTXScale_801C0C60);
                        R(3) = R(1) + 200;
                        R(4) = R(1) + 8;
                        R(5) = R(3);
                        BL(0x8008316Cu, PSMTXConcat_801C0540);
                        ctx->f[1].u = ctx->f[30].u ^ 0x8000000000000000ull;
                        LFS(3, F_0_BEB4);
                        R(3) = R(1) + 104;
                        FMR(2, 1);
                        BL(0x80083180u, PSMTXTrans_801C0BD0);
                        R(3) = R(1) + 200;
                        R(4) = R(1) + 104;
                        R(5) = R(3);
                        BL(0x80083190u, PSMTXConcat_801C0540);
                    } else {
                        if (CMPS(R(3), 3) == 0) {
                            FMR(22, 30);
                            R(3) = R(29);
                            FMR(21, 30);
                            BL(0x800831A4u, hle_fn_800147E0);
                            if (CMPS(R(3), 0) == 0) {
                                FS(22, F(30) - F(29));
                                FMR(21, 22);
                            } else {
                                if (CMPS(R(3), 1) == 0) {
                                    FS(22, F(30) + F(29));
                                    FS(21, F(30) - F(29));
                                } else {
                                    if (CMPS(R(3), 2) == 0) {
                                        FS(22, F(30) - F(29));
                                        FS(21, F(30) + F(29));
                                    } else {
                                        if (CMPS(R(3), 3) == 0) {
                                            FS(22, F(30) + F(29));
                                            FMR(21, 22);
                                        }
                                    }
                                }
                            }
                            ctx->f[1].u = ctx->f[27].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 152;
                            FS(0, F(24) + F(26));
                            FMR(3, 23);
                            FS(1, F(1) + F(25));
                            FS(2, F(21) + F(0));
                            FS(1, F(22) + F(1));
                            BL(0x80083214u, PSMTXTrans_801C0BD0);
                            R(3) = R(27);
                            R(4) = R(1) + 152;
                            R(5) = R(1) + 200;
                            BL(0x80083224u, PSMTXConcat_801C0540);
                            R(3) = R(29);
                            BL(0x8008322Cu, hle_fn_80014750);
                            R(3) = R(1) + 56;
                            R(4) = 122;
                            BL(0x80083238u, PSMTXRotRad_801C0970);
                            R(3) = R(1) + 200;
                            R(4) = R(1) + 56;
                            R(5) = R(3);
                            BL(0x80083248u, PSMTXConcat_801C0540);
                            ctx->f[1].u = ctx->f[22].u ^ 0x8000000000000000ull;
                            LFS(3, F_0_BEB4);
                            ctx->f[2].u = ctx->f[21].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 104;
                            BL(0x8008325Cu, PSMTXTrans_801C0BD0);
                            R(3) = R(1) + 200;
                            R(4) = R(1) + 104;
                            R(5) = R(3);
                            BL(0x8008326Cu, PSMTXConcat_801C0540);
                        } else {
                            ctx->f[0].u = ctx->f[27].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 152;
                            FMR(3, 23);
                            FS(2, F(24) + F(26));
                            FS(1, F(0) + F(25));
                            BL(0x80083288u, PSMTXTrans_801C0BD0);
                            R(3) = R(27);
                            R(4) = R(1) + 152;
                            R(5) = R(1) + 200;
                            BL(0x80083298u, PSMTXConcat_801C0540);
                        }
                    }
                }
                R(3) = R(1) + 200;
                R(4) = 27;
                BL(0x800832A4u, GXLoadPosMtxImm_801C9940);
                R(3) = R(1) + 200;
                R(4) = 27;
                BL(0x800832B0u, GXLoadNrmMtxImm_801C99C0);
                R(3) = 1;
                BL(0x800832B8u, hle_fn_8010AA40);
                if (CMPS(R(31), 3) != 0) {
                    FMR(1, 28);
                    LFS(3, F_0_BEB4);
                    FMR(2, 28);
                    R(3) = R(28);
                    BL(0x800832F8u, hle_fn_8010AA70);
                } else {
                    R(3) = R(29);
                    BL(0x800832C8u, hle_fn_800147E0);
                    FMR(1, 28);
                    R(4) = R(3);
                    FMR(2, 28);
                    LFS(3, F_0_BEB4);
                    R(3) = R(28);
                    BL(0x800832E0u, hle_fn_8010AA80);
                }
                BL(0x800832FCu, hle_fn_8010AA90);
            }
            NV_R(29, gm_u32(R(29) + 4));
        }
    }
    R(11) = R(1) + 272;
}

/* 0x80083380: not read further: a leaf (its arguments' fields only) */
static void bg_83380(GM_CTX) {
    R(0) = gm_u16(R(3) + 36);
    R(7) = gm_u16(R(3) + 48);
    R(4) = R(4) - R(0);
    R(0) = gm_u16(R(3) + 38);
    cr_cmp_u(ctx, 0, R(4), R(7));
    R(5) = R(5) - R(0);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u16(R(3) + 50);
        if (CMPU(R(5), R(0)) < 0) {
            R(0) = (int32_t)R(7) * (int32_t)R(5);
            R(3) = gm_u32(R(3) + 40);
            R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(0) = R(3) + R(0);
            R(3) = gm_u16(R(4) + R(0));
            gm_set_u16(R(4) + R(0), R(6));
            return;
        }
    }
    R(3) = 0x10000u;
    R(3) = R(3) - 1;
}

/* 0x800833E0: not read further: calls fn_8000F270, fn_8016A2A0, fn_8016A0F0 */
static void bg_833e0(GM_CTX) {
    I2_FN(0x800833E0u);
    NV_R(31, R(3));
    BL(0x800833F8u, hle_fn_8000F270);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 6;
        R(5) = 0 - 1;
        BL(0x80083418u, hle_fn_8016A2A0);
        R(3) = R(31);
        R(4) = 7;
        R(5) = 1;
        BL(0x80083428u, hle_fn_8016A0F0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80083440: not read further: calls fn_8000F2E0, GXSetAlphaUpdate_801C8E40,
 * GXSetColorUpdate_801C8E10 */
static void bg_83440(GM_CTX) {
    I2_FN(0x80083440u);
    BL(0x80083450u, hle_fn_8000F2E0);
    R(3) = 0;
    BL(0x80083458u, GXSetAlphaUpdate_801C8E40);
    R(3) = 1;
    BL(0x80083460u, GXSetColorUpdate_801C8E10);
}

/* 0x80083470: not read further: a leaf */
static void bg_83470(GM_CTX) {

}

/* 0x80083480: not read further: a leaf */
static void bg_83480(GM_CTX) {
    hle_fn_8000F320(ctx, base);
}

/* 0x80083490: not read further: uses TileTable */
static void bg_83490(GM_CTX) {
    R(0) = rotl32(R(3), 1) & 0x1FFFEu;
    R(4) = TILETABLE;
    R(3) = gm_u16(R(4) + R(0));
}

/* 0x800834B0: not read further: a leaf (its arguments' fields only) */
static void bg_834b0(GM_CTX) {
    R(0) = rotl32(R(3), 1) & 0x1FFFEu;
    R(4) = D_802EF998;
    R(3) = gm_u16(R(4) + R(0));
}

/* 0x800834D0: not read further: calls __dl; virtual calls */
static void bg_834d0(GM_CTX) {
    I2_FN(0x800834D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 3108);
        R(4) = D_80310910;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(0);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80083520u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u32(R(30) + 3108, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80083538u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80083560: OriginalTilesetLoadingThing; not read further: calls __nw, fn_8016E630, fn_80083AD0,
 * fn_80083870, fn_800818B0, fn_80083D00, fn_80083B30; uses BGDatClass; virtual calls */
static void OriginalTilesetLoadingThing(GM_CTX) {
    I2_FN(0x80083560u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = 0;
    NV_R(31, R(3));
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    if (CR_BIT(ctx, 2)) {
        R(3) = 3116;
        R(5) = 4;
        BL(0x800835A4u, __nw__FUlPQ23EGG4Heapi_802B9240);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            R(4) = D_80310910;
            gm_set_u32(R(3) + 0, R(4));
            gm_set_u32(R(3) + 3100, R(30));
            gm_set_u32(R(3) + 3104, R(29));
            gm_set_u32(R(3) + 3108, R(0));
        }
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(4) = 4;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x800835E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(28);
        R(5) = 0;
        R(6) = 32;
        R(7) = 0;
        R(3) = R(3) - 256;
        BL(0x800835FCu, hle_fn_8016E630);
        R(0) = R(3);
    }
    R(3) = R(31);
    R(4) = R(0);
    BL(0x8008360Cu, hle_fn_80083AD0);
    R(3) = R(31);
    BL(0x80083614u, hle_fn_80083870);
    R(3) = gm_u32(BGDATCLASS);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x80083624u, hle_fn_800818B0);
    R(4) = R(3);
    R(3) = R(31);
    BL(0x80083630u, hle_fn_80083D00);
    R(3) = R(31);
    BL(0x80083638u, hle_fn_80083B30);
    R(3) = R(31);
}

/* 0x80083660: not read further: a leaf (its arguments' fields only) */
static void bg_83660(GM_CTX) {
    R(0) = 64;
    R(6) = 0;
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(5) = R(3) + R(6);
        R(6) = R(6) + 8;
        gm_set_u8(R(5) + 1032, R(4));
        gm_set_u8(R(5) + 1033, R(4));
        gm_set_u8(R(5) + 1034, R(4));
        gm_set_u8(R(5) + 1035, R(4));
        gm_set_u8(R(5) + 1036, R(4));
        gm_set_u8(R(5) + 1037, R(4));
        gm_set_u8(R(5) + 1038, R(4));
        gm_set_u8(R(5) + 1039, R(4));
        R(5) = R(3) + R(6);
        R(6) = R(6) + 8;
        gm_set_u8(R(5) + 1032, R(4));
        gm_set_u8(R(5) + 1033, R(4));
        gm_set_u8(R(5) + 1034, R(4));
        gm_set_u8(R(5) + 1035, R(4));
        gm_set_u8(R(5) + 1036, R(4));
        gm_set_u8(R(5) + 1037, R(4));
        gm_set_u8(R(5) + 1038, R(4));
        gm_set_u8(R(5) + 1039, R(4));
        R(5) = R(3) + R(6);
        R(6) = R(6) + 8;
        gm_set_u8(R(5) + 1032, R(4));
        gm_set_u8(R(5) + 1033, R(4));
        gm_set_u8(R(5) + 1034, R(4));
        gm_set_u8(R(5) + 1035, R(4));
        gm_set_u8(R(5) + 1036, R(4));
        gm_set_u8(R(5) + 1037, R(4));
        gm_set_u8(R(5) + 1038, R(4));
        gm_set_u8(R(5) + 1039, R(4));
        R(5) = R(3) + R(6);
        R(6) = R(6) + 8;
        gm_set_u8(R(5) + 1032, R(4));
        gm_set_u8(R(5) + 1033, R(4));
        gm_set_u8(R(5) + 1034, R(4));
        gm_set_u8(R(5) + 1035, R(4));
        gm_set_u8(R(5) + 1036, R(4));
        gm_set_u8(R(5) + 1037, R(4));
        gm_set_u8(R(5) + 1038, R(4));
        gm_set_u8(R(5) + 1039, R(4));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = 8;
    R(5) = R(3);
    R(6) = 0;
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(5) + 4, R(4));
        R(6) = R(6) + 32;
        gm_set_u32(R(5) + 8, R(4));
        gm_set_u32(R(5) + 12, R(4));
        gm_set_u32(R(5) + 16, R(4));
        gm_set_u32(R(5) + 20, R(4));
        gm_set_u32(R(5) + 24, R(4));
        gm_set_u32(R(5) + 28, R(4));
        gm_set_u32(R(5) + 32, R(4));
        gm_set_u32(R(5) + 36, R(4));
        gm_set_u32(R(5) + 40, R(4));
        gm_set_u32(R(5) + 44, R(4));
        gm_set_u32(R(5) + 48, R(4));
        gm_set_u32(R(5) + 52, R(4));
        gm_set_u32(R(5) + 56, R(4));
        gm_set_u32(R(5) + 60, R(4));
        gm_set_u32(R(5) + 64, R(4));
        gm_set_u32(R(5) + 68, R(4));
        gm_set_u32(R(5) + 72, R(4));
        gm_set_u32(R(5) + 76, R(4));
        gm_set_u32(R(5) + 80, R(4));
        gm_set_u32(R(5) + 84, R(4));
        gm_set_u32(R(5) + 88, R(4));
        gm_set_u32(R(5) + 92, R(4));
        gm_set_u32(R(5) + 96, R(4));
        gm_set_u32(R(5) + 100, R(4));
        gm_set_u32(R(5) + 104, R(4));
        gm_set_u32(R(5) + 108, R(4));
        gm_set_u32(R(5) + 112, R(4));
        gm_set_u32(R(5) + 116, R(4));
        gm_set_u32(R(5) + 120, R(4));
        gm_set_u32(R(5) + 124, R(4));
        { uint32_t ea_ = R(5) + 128; st32(base, ea_, R(4)); R(5) = ea_; }
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(5) = 0;
    R(4) = R(3) + R(0);
    gm_set_u32(R(4) + 4, R(5));
    gm_set_u16(R(3) + 3080, R(5));
}

/* 0x800837D0: not read further: calls __nwa, fn_80083490 */
static void bg_837d0(GM_CTX) {
    I2_FN(0x800837D0u);
    R(4) = R(3) + R(4);
    NV_R(28, R(3));
    R(0) = gm_u16(R(3) + 3080);
    R(3) = 512;
    gm_set_u8(R(4) + 1032, R(0));
    BL(0x80083804u, __nwa__FUl_802B9250);
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(31, R(30));
    for (;;) {
        R(3) = 10;
        BL(0x80083818u, hle_fn_80083490);
        NV_R(29, R(29) + 1);
        gm_set_u16(R(31) + 0, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 256);
        NV_R(31, R(31) + 2);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u16(R(28) + 3080);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(28) + R(0);
    gm_set_u32(R(3) + 4, R(30));
    R(3) = gm_u16(R(28) + 3080);
    R(0) = R(3) + 1;
    gm_set_u16(R(28) + 3080, R(0));
}

/* 0x80083870: not read further: calls fn_80083BD0, fn_80083660, fn_800837D0,
 * dGameCom::checkRectangleOverlap, fn_80081BE0; uses dCd_c::m_instance */
static void bg_83870(GM_CTX) {
    I2_FN(0x80083870u);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 56, R(0));
    NV_R(27, R(3));
    gm_set_u32(R(1) + 64, R(0));
    BL(0x800838B0u, hle_fn_80083BD0);
    R(3) = R(27);
    BL(0x800838B8u, hle_fn_80083660);
    R(3) = R(27);
    R(4) = 0;
    BL(0x800838C4u, hle_fn_800837D0);
    R(0) = gm_u32(R(27) + 3104);
    R(3) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = (int32_t)R(0) * 944;
    NV_R(31, R(3) + R(0));
    R(0) = gm_u32(R(31) + 44);
    if (CMPS(R(0), 0) == 0) NV_R(31, 0);
    LFS(31, F_1_BEF4);
    NV_R(30, 0);
    { uint32_t ea_ = (uint32_t)(D_I2F_BF00); ctx->f[30].u = ld64(base, ea_); }
    LFS(29, F_16_BEF0);
    for (;;) {
        R(0) = rotl32(R(30), 26) & 0xFC000000u;
        R(4) = rotl32(R(30), 1) & 0x1u;
        R(3) = R(0) - R(4);
        NV_R(28, 0);
        { int32_t v_ = (int32_t)R(30); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
        R(3) = rotl32(R(3), 6) & 0xFFFFFFFFu;
        R(3) = R(3) + R(4);
        { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(3) = rotl32(R(3), 4) & 0xFFFFFFF0u;
        R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 60, R(3));
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 68, R(0));
        { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(1) + 64); ctx->f[0].u = ld64(base, ea_); }
        FS(1, F(1) - F(30));
        FS(2, F(0) - F(30));
        STFS(R(1) + 44, 1);
        FS(1, F(29) + F(1));
        FS(0, F(29) + F(2));
        STFS(R(1) + 48, 2);
        STFS(R(1) + 32, 1);
        STFS(R(1) + 36, 0);
        NV_R(29, gm_u32(R(31) + 44));
        for (;;) {
            R(0) = gm_u32(R(31) + 156);
            if (CMPU(R(28), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = gm_u16(R(29) + 0);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 60, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[0].u = ld64(base, ea_); }
            FS(1, F(0) - F(30));
            STFS(R(1) + 20, 1);
            R(0) = gm_u16(R(29) + 2);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 68, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 64); ctx->f[0].u = ld64(base, ea_); }
            FS(2, F(0) - F(30));
            STFS(R(1) + 24, 2);
            R(0) = gm_u16(R(29) + 4);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 60, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[0].u = ld64(base, ea_); }
            FS(0, F(0) - F(30));
            FS(1, F(1) + F(0));
            STFS(R(1) + 8, 1);
            R(0) = gm_u16(R(29) + 6);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 68, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 64); ctx->f[0].u = ld64(base, ea_); }
            FS(0, F(0) - F(30));
            FS(0, F(2) + F(0));
            STFS(R(1) + 12, 0);
            R(3) = gm_u16(R(29) + 4);
            R(0) = rotl32(R(3), 28) & 0xF0000000u;
            R(3) = rotl32(R(3), 1) & 0x1u;
            R(0) = R(0) - R(3);
            R(0) = rotl32(R(0), 4) & 0xFFFFFFFFu;
            R(0) = R(0) + R(3);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                FS(0, F(1) + F(31));
                STFS(R(1) + 8, 0);
            }
            R(3) = gm_u16(R(29) + 6);
            R(0) = rotl32(R(3), 28) & 0xF0000000u;
            R(3) = rotl32(R(3), 1) & 0x1u;
            R(0) = R(0) - R(3);
            R(0) = rotl32(R(0), 4) & 0xFFFFFFFFu;
            R(0) = R(0) + R(3);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(1) + 12);
                FS(0, F(0) + F(31));
                STFS(R(1) + 12, 0);
            }
            LFS(1, F_0_BEF8);
            R(3) = R(1) + 44;
            R(4) = R(1) + 32;
            R(5) = R(1) + 20;
            R(6) = R(1) + 8;
            BL(0x80083A3Cu, hle_checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(27);
                R(4) = R(30);
                BL(0x80083A50u, hle_fn_800837D0);
                break;
            }
            NV_R(29, R(29) + 24);
            NV_R(28, R(28) + 1);
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 2048) >= 0) break;
        GM_LOOP();
    }
    R(3) = 2;
    R(4) = 24;
    R(5) = 1;
    BL(0x80083A84u, hle_fn_80081BE0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(27) + 3112, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(27) + 3112, R(0));
    }
    R(11) = R(1) + 96;
}

/* 0x80083AD0: not read further: calls free__Q23EGG7FrmHeapFl, fn_8016E970, fn_8016E4F0 */
static void bg_83ad0(GM_CTX) {
    I2_FN(0x80083AD0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3108);
    if (CMPS(R(0), 0) == 0) {
        gm_set_u32(R(3) + 3108, R(4));
    } else {
        R(3) = R(0);
        R(4) = 3;
        BL(0x80083AFCu, hle_free__Q23EGG7FrmHeapFl);
    }
    BL(0x80083B08u, hle_fn_8016E970);
    R(3) = gm_u32(R(31) + 3108);
    BL(0x80083B10u, hle_fn_8016E4F0);
}

/* 0x80083B30: not read further: calls fn_8016E980 */
static void bg_83b30(GM_CTX) {
    hle_fn_8016E980(ctx, base);
}

/* 0x80083BD0: not read further: calls GetTilesetName, strcmp; uses BGDatClass */
static void bg_83bd0(GM_CTX) {
    I2_FN(0x80083BD0u);
    NV_R(30, gm_u32(BGDATCLASS));
    R(0) = 0 - 1;
    R(4) = gm_u32(R(3) + 3104);
    gm_set_u32(R(3) + 3084, R(0));
    NV_R(26, R(3));
    NV_R(31, D_8030FE60);
    R(5) = 1;
    gm_set_u32(R(3) + 3088, R(0));
    gm_set_u32(R(3) + 3092, R(0));
    gm_set_u32(R(3) + 3096, R(0));
    R(3) = R(30);
    BL(0x80083C18u, hle_GetTilesetName__FPvii);
    NV_R(28, R(3));
    NV_R(29, D_803100E8_10);
    NV_R(27, 0);
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(28);
        BL(0x80083C30u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            gm_set_u32(R(26) + 3088, R(27));
            break;
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 4);
        if (CMPU(R(27), 0x28u) >= 0) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(26) + 3104);
    R(3) = R(30);
    R(5) = 2;
    BL(0x80083C60u, hle_GetTilesetName__FPvii);
    NV_R(28, R(3));
    NV_R(29, D_80310278_10);
    NV_R(27, 0);
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(28);
        BL(0x80083C78u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            gm_set_u32(R(26) + 3092, R(27));
            break;
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 4);
        if (CMPU(R(27), 0x10u) >= 0) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(26) + 3104);
    R(3) = R(30);
    R(5) = 3;
    BL(0x80083CA8u, hle_GetTilesetName__FPvii);
    NV_R(29, R(3));
    NV_R(30, D_80310320_10);
    NV_R(27, 0);
    for (;;) {
        R(4) = gm_u32(R(30) + 0);
        R(3) = R(29);
        BL(0x80083CC0u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            gm_set_u32(R(26) + 3096, R(27));
            R(11) = R(1) + 32;
            return;
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 4);
        if (CMPU(R(27), 0x6u) >= 0) {
            R(11) = R(1) + 32;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80083D00: not read further: calls fn_80081870, fn_80081890, fn_80085780, fn_800859F0; uses
 * BGDatClass */
static void bg_83d00(GM_CTX) {
    I2_FN(0x80083D00u);
    R(0) = gm_u32(R(3) + 3104);
    NV_R(29, R(3));
    gm_set_u16(R(1) + 3112, R(0));
    NV_R(30, R(4));
    NV_R(31, 0);
    for (;;) {
        R(0) = rotl32(R(31), 1) & 0x1FFFEu;
        R(0) = gm_u16(R(30) + R(0));
        if (CMPU(R(0), 0xFFFFu) == 0) {
            R(11) = R(1) + 3152;
            return;
        }
        GM_LOOP();
        R(0) = rotl32(R(31), 1) & 0x1FFFEu;
        R(3) = gm_u16(R(30) + R(0));
        R(4) = R(30) + R(0);
        gm_set_u16(R(1) + 3100, R(3));
        cr_cmp_u(ctx, 0, R(3), 0x7FFFu);
        NV_R(28, rotl32(R(3), 1) & 0xFFFEu);
        R(0) = gm_u16(R(4) + 2);
        gm_set_u16(R(1) + 3102, R(0));
        R(0) = gm_u16(R(4) + 4);
        gm_set_u16(R(1) + 3104, R(0));
        R(0) = gm_u16(R(4) + 6);
        gm_set_u16(R(1) + 3106, R(0));
        R(0) = gm_u16(R(4) + 8);
        gm_set_u16(R(1) + 3108, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(27, rotl32(R(3), 20) & 0xFu);
            NV_R(28, R(28) & 0x1FFFu);
            R(3) = gm_u32(BGDATCLASS);
            R(5) = R(27);
            R(4) = gm_u32(R(29) + 3104);
            R(6) = R(28);
            BL(0x80083D84u, hle_fn_80081870);
            gm_set_u16(R(1) + 3098, R(3));
            R(0) = R(28) + 1;
            R(3) = gm_u32(BGDATCLASS);
            R(5) = R(27);
            R(4) = gm_u32(R(29) + 3104);
            R(6) = R(0) & 0xFFFFu;
            BL(0x80083DA0u, hle_fn_80081870);
            NV_R(28, R(3));
            R(3) = gm_u32(BGDATCLASS);
            R(4) = gm_u32(R(29) + 3104);
            R(5) = R(27);
            R(6) = gm_u16(R(1) + 3098);
            BL(0x80083DB8u, hle_fn_80081890);
            R(0) = rotl32(R(28), 24) & 0xFFu;
            gm_set_u32(R(1) + 3080, R(3));
            gm_set_u8(R(1) + 3084, R(28));
            gm_set_u8(R(1) + 3085, R(0));
            R(0) = gm_u8(R(3) + 0);
            R(0) = R(0) & 0x80u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(29);
                R(4) = R(1) + 8;
                BL(0x80083DF0u, hle_fn_80085780);
            } else {
                R(3) = R(29);
                R(4) = R(1) + 8;
                BL(0x80083DE0u, hle_fn_800859F0);
            }
        }
        NV_R(31, R(31) + 5);
    }
}

/* 0x80083E20: not read further: calls fn_800837D0 */
static void bg_83e20(GM_CTX) {
    I2_FN(0x80083E20u);
    NV_R(30, R(4));
    R(5) = gm_u16(R(4) + 3084);
    if (CMPU(R(5), 0x400u) < 0) {
        R(0) = gm_u16(R(4) + 3086);
        if (CMPU(R(0), 0x200u) < 0) {
            R(4) = rotl32(R(0), 2) & 0xFFC0u;
            R(0) = rotl32(R(5), 28) & 0xFFFu;
            R(4) = R(4) + R(0);
            R(4) = R(4) & 0xFFFFu;
            NV_R(31, R(3) + R(4));
            R(0) = gm_u8(R(31) + 1032);
            if (CMPS(R(0), 0) == 0) BL(0x80083E84u, hle_fn_800837D0);
            R(4) = gm_u8(R(31) + 1032);
            R(0) = gm_u16(R(30) + 3084);
            R(3) = gm_u16(R(30) + 3086);
            R(0) = R(0) & 0xFu;
            gm_set_u16(R(30) + 3082, R(4));
            R(0) = (rotl32(R(3), 4) & 0xF0u) | (R(0) & ~0xF0u);
            gm_set_u16(R(30) + 3102, R(0));
            return;
        }
    }
    R(3) = 0x10000u;
    R(0) = R(3) - 1;
    gm_set_u16(R(4) + 3082, R(0));
}

/* 0x80083EC0: not read further: a leaf (its arguments' fields only) */
static void bg_83ec0(GM_CTX) {
    R(3) = gm_u32(R(4) + 3072);
    R(6) = gm_u8(R(3) + R(5));
    R(3) = R(5) + R(3);
    gm_set_u16(R(4) + 3088, R(6));
    R(0) = gm_u8(R(3) + 1);
    R(6) = (rotl32(R(0), 8) & 0xFF00u) | (R(6) & ~0xFF00u);
    gm_set_u16(R(4) + 3088, R(6));
}

/* 0x80083EE0: not read further: calls fn_80082120, fn_800818E0; uses dBgParameter_c::ms_Instance_p,
 * TileTable */
static void bg_83ee0(GM_CTX) {
    I2_FN(0x80083EE0u);
    R(8) = R(3);
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(6) = gm_u16(R(4) + 3086);
    R(0) = gm_u16(R(4) + 3084);
    R(7) = rotl32(R(6), 6) & 0x3C00u;
    R(3) = R(6) & 0xFu;
    R(7) = R(7) + R(3);
    R(0) = R(0) & 0x1F0u;
    R(7) = R(7) + R(0);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(4) = gm_u16(R(4) + 3104);
    R(5) = R(7) & 0xFFFFu;
    R(6) = gm_u32(R(8) + 3100);
    BL(0x80083F30u, hle_fn_80082120);
    R(0) = gm_u16(R(30) + 3084);
    R(4) = D_802EF998;
    R(3) = R(3) & 0xFFFFu;
    R(0) = rotl32(R(0), 1) & 0x1Eu;
    R(0) = gm_u16(R(4) + R(0));
    R(0) = R(3) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80083F58u, hle_fn_800818E0);
        R(0) = rotl32(R(3), 1) & 0x1FFFEu;
        R(4) = TILETABLE;
        R(0) = gm_u16(R(4) + R(0));
        gm_set_u16(R(30) + 3088, R(0));
    }
}

/* 0x80083FC0: not read further: calls fn_80083EC0, fn_80083E20, fn_80086B20 */
static void bg_83fc0(GM_CTX) {
    I2_FN(0x80083FC0u);
    NV_R(22, gm_u32(R(5) + 0));
    NV_R(28, R(5));
    R(7) = gm_u32(R(4) + 3072);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(29, R(6));
    R(5) = R(7) + R(22);
    NV_R(21, R(22));
    R(3) = R(5);
    for (;;) {
        R(0) = gm_u8(R(5) + 0);
        R(0) = R(0) & 0x1u;
        if (CMPS(R(0), 1) == 0) break;
        R(0) = gm_u8(R(3) + 0);
        if (CMPU(R(0), 0xFEu) == 0) break;
        R(5) = R(5) + 3;
        NV_R(21, R(21) + 3);
        R(3) = R(3) + 3;
        GM_LOOP();
    }
    R(5) = R(7) + R(21);
    NV_R(20, R(21));
    R(3) = R(5);
    for (;;) {
        R(0) = gm_u8(R(5) + 0);
        R(0) = R(0) & 0x1u;
        if (CMPS(R(0), 1) != 0) break;
        R(0) = gm_u8(R(3) + 0);
        if (CMPU(R(0), 0xFEu) == 0) break;
        R(5) = R(5) + 3;
        NV_R(20, R(20) + 3);
        R(3) = R(3) + 3;
        GM_LOOP();
    }
    NV_R(31, R(20));
    R(3) = R(7) + R(20);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPU(R(0), 0xFEu) == 0) break;
        R(3) = R(3) + 1;
        NV_R(31, R(31) + 1);
        GM_LOOP();
    }
    cr_cmp_s(ctx, 0, (int32_t)R(21), (int32_t)R(20));
    NV_R(30, gm_u16(R(4) + 3084));
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(21), (int32_t)R(31)) == 0) {
            if (CMPS(R(6), 0) >= 0) {
                NV_R(24, 0);
                for (;;) {
                    if (CMPS(R(24), (int32_t)R(29)) >= 0) break;
                    GM_LOOP();
                    R(3) = gm_u32(R(27) + 3072);
                    R(0) = gm_u8(R(3) + R(22));
                    if (CMPU(R(0), 0x4u) != 0) break;
                    R(3) = R(26);
                    R(4) = R(27);
                    R(5) = R(22) + 1;
                    BL(0x800842F0u, hle_fn_80083EC0);
                    R(3) = R(26);
                    R(4) = R(27);
                    BL(0x800842FCu, hle_fn_80083E20);
                    R(0) = gm_u16(R(27) + 3082);
                    if (CMPU(R(0), 0xFFFFu) != 0) {
                        R(3) = R(26);
                        R(4) = R(27);
                        BL(0x80084314u, hle_fn_80086B20);
                    }
                    R(3) = gm_u16(R(27) + 3084);
                    NV_R(22, R(22) + 3);
                    cr_cmp_s(ctx, 0, (int32_t)R(22), (int32_t)R(21));
                    R(0) = R(3) + 1;
                    gm_set_u16(R(27) + 3084, R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    NV_R(24, R(24) + 1);
                }
                if (CMPS(R(22), (int32_t)R(21)) < 0) {
                    R(3) = R(21) + 2;
                    R(0) = 3;
                    R(3) = R(3) - R(22);
                    NV_R(23, R(22));
                    R(3) = divwu(R(3), R(0));
                    ctx->ctr = R(3);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(0) | 0x0u;
                        for (;;) {
                            R(3) = gm_u32(R(27) + 3072);
                            R(0) = gm_u8(R(3) + R(23));
                            if (CMPU(R(0), 0x4u) == 0) break;
                            NV_R(23, R(23) + 3);
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                    }
                    R(3) = gm_u32(R(27) + 3072);
                    R(0) = gm_u8(R(3) + R(23));
                    if (CMPU(R(0), 0x4u) != 0) {
                        NV_R(19, R(22));
                        for (;;) {
                            if (CMPS(R(24), (int32_t)R(29)) >= 0) break;
                            GM_LOOP();
                            R(3) = R(26);
                            R(4) = R(27);
                            R(5) = R(19) + 1;
                            BL(0x80084488u, hle_fn_80083EC0);
                            R(3) = R(26);
                            R(4) = R(27);
                            BL(0x80084494u, hle_fn_80083E20);
                            R(0) = gm_u16(R(27) + 3082);
                            if (CMPU(R(0), 0xFFFFu) != 0) {
                                R(3) = R(26);
                                R(4) = R(27);
                                BL(0x800844ACu, hle_fn_80086B20);
                            }
                            R(3) = gm_u16(R(27) + 3084);
                            NV_R(19, R(19) + 3);
                            cr_cmp_s(ctx, 0, (int32_t)R(19), (int32_t)R(21));
                            R(0) = R(3) + 1;
                            gm_set_u16(R(27) + 3084, R(0));
                            if (!CR_BIT(ctx, 0)) NV_R(19, R(22));
                            NV_R(24, R(24) + 1);
                        }
                        R(3) = gm_u16(R(27) + 3086);
                        gm_set_u16(R(27) + 3084, R(30));
                        R(0) = R(3) + 1;
                        gm_set_u16(R(27) + 3086, R(0));
                    } else {
                        R(3) = 0x55550000u;
                        R(0) = R(21) - R(23);
                        R(3) = R(3) + 21846;
                        NV_R(25, R(22));
                        R(3) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
                        R(0) = rotl32(R(3), 1) & 0x1u;
                        R(0) = R(3) + R(0);
                        NV_R(19, R(29) - R(0));
                        for (;;) {
                            if (CMPS(R(24), (int32_t)R(19)) >= 0) break;
                            GM_LOOP();
                            R(3) = R(26);
                            R(4) = R(27);
                            R(5) = R(25) + 1;
                            BL(0x800843BCu, hle_fn_80083EC0);
                            R(3) = R(26);
                            R(4) = R(27);
                            BL(0x800843C8u, hle_fn_80083E20);
                            R(0) = gm_u16(R(27) + 3082);
                            if (CMPU(R(0), 0xFFFFu) != 0) {
                                R(3) = R(26);
                                R(4) = R(27);
                                BL(0x800843E0u, hle_fn_80086B20);
                            }
                            R(3) = gm_u16(R(27) + 3084);
                            NV_R(25, R(25) + 3);
                            cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(23));
                            R(0) = R(3) + 1;
                            gm_set_u16(R(27) + 3084, R(0));
                            if (!CR_BIT(ctx, 0)) NV_R(25, R(22));
                            NV_R(24, R(24) + 1);
                        }
                        for (;;) {
                            if (CMPS(R(24), (int32_t)R(29)) >= 0) break;
                            GM_LOOP();
                            R(3) = R(26);
                            R(4) = R(27);
                            R(5) = R(23) + 1;
                            BL(0x8008441Cu, hle_fn_80083EC0);
                            R(3) = R(26);
                            R(4) = R(27);
                            BL(0x80084428u, hle_fn_80083E20);
                            R(0) = gm_u16(R(27) + 3082);
                            if (CMPU(R(0), 0xFFFFu) != 0) {
                                R(3) = R(26);
                                R(4) = R(27);
                                BL(0x80084440u, hle_fn_80086B20);
                            }
                            R(3) = gm_u16(R(27) + 3084);
                            NV_R(23, R(23) + 3);
                            NV_R(24, R(24) + 1);
                            R(0) = R(3) + 1;
                            gm_set_u16(R(27) + 3084, R(0));
                        }
                        R(3) = gm_u16(R(27) + 3086);
                        gm_set_u16(R(27) + 3084, R(30));
                        R(0) = R(3) + 1;
                        gm_set_u16(R(27) + 3086, R(0));
                    }
                }
            } else {
                NV_R(29, (uint32_t)-(int32_t)R(6));
                NV_R(24, R(21) - 3);
                R(0) = R(29) - 1;
                NV_R(23, 0);
                R(0) = R(0) & 0xFFFFu;
                R(0) = R(30) + R(0);
                gm_set_u16(R(4) + 3084, R(0));
                for (;;) {
                    if (CMPS(R(23), (int32_t)R(29)) >= 0) break;
                    GM_LOOP();
                    R(3) = gm_u32(R(27) + 3072);
                    R(0) = gm_u8(R(3) + R(24));
                    if (CMPU(R(0), 0x4u) != 0) break;
                    R(3) = R(26);
                    R(4) = R(27);
                    R(5) = R(24) + 1;
                    BL(0x800840DCu, hle_fn_80083EC0);
                    R(3) = R(26);
                    R(4) = R(27);
                    BL(0x800840E8u, hle_fn_80083E20);
                    R(0) = gm_u16(R(27) + 3082);
                    if (CMPU(R(0), 0xFFFFu) != 0) {
                        R(3) = R(26);
                        R(4) = R(27);
                        BL(0x80084100u, hle_fn_80086B20);
                    }
                    R(3) = gm_u16(R(27) + 3084);
                    NV_R(24, R(24) - 3);
                    cr_cmp_s(ctx, 0, (int32_t)R(24), (int32_t)R(22));
                    R(0) = R(3) - 1;
                    gm_set_u16(R(27) + 3084, R(0));
                    if (CR_BIT(ctx, 0)) break;
                    NV_R(23, R(23) + 1);
                }
                if (CMPS(R(24), (int32_t)R(22)) >= 0) {
                    R(3) = R(24) + 3;
                    R(0) = 3;
                    R(3) = R(3) - R(22);
                    NV_R(21, R(24));
                    R(3) = divwu(R(3), R(0));
                    ctx->ctr = R(3);
                    if (!CR_BIT(ctx, 0)) {
                        for (;;) {
                            R(3) = gm_u32(R(27) + 3072);
                            R(0) = gm_u8(R(3) + R(21));
                            if (CMPU(R(0), 0x4u) == 0) break;
                            NV_R(21, R(21) - 3);
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(21), (int32_t)R(22));
                    int go1 = 0;
                    if (CR_BIT(ctx, 0)) {
                        go1 = 1;
                    } else {
                        R(3) = gm_u32(R(27) + 3072);
                        R(0) = gm_u8(R(3) + R(21));
                        if (CMPU(R(0), 0x4u) != 0) {
                            go1 = 1;
                        } else {
                            R(3) = 0x55550000u;
                            NV_R(25, R(24));
                            R(0) = R(3) + 21846;
                            R(3) = ((int64_t)(int32_t)R(0) * (int32_t)R(21)) >> 32;
                            R(0) = rotl32(R(3), 1) & 0x1u;
                            R(3) = R(3) + R(0);
                            R(0) = R(3) + 1;
                            NV_R(19, R(29) - R(0));
                            for (;;) {
                                if (CMPS(R(23), (int32_t)R(19)) >= 0) break;
                                GM_LOOP();
                                R(3) = R(26);
                                R(4) = R(27);
                                R(5) = R(25) + 1;
                                BL(0x800841ACu, hle_fn_80083EC0);
                                R(3) = R(26);
                                R(4) = R(27);
                                BL(0x800841B8u, hle_fn_80083E20);
                                R(0) = gm_u16(R(27) + 3082);
                                if (CMPU(R(0), 0xFFFFu) != 0) {
                                    R(3) = R(26);
                                    R(4) = R(27);
                                    BL(0x800841D0u, hle_fn_80086B20);
                                }
                                R(3) = gm_u16(R(27) + 3084);
                                NV_R(25, R(25) - 3);
                                cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(21));
                                R(0) = R(3) - 1;
                                gm_set_u16(R(27) + 3084, R(0));
                                if (!CR_BIT(ctx, 1)) NV_R(25, R(24));
                                NV_R(23, R(23) + 1);
                            }
                            for (;;) {
                                if (CMPS(R(23), (int32_t)R(29)) >= 0) break;
                                GM_LOOP();
                                R(3) = R(26);
                                R(4) = R(27);
                                R(5) = R(21) + 1;
                                BL(0x8008420Cu, hle_fn_80083EC0);
                                R(3) = R(26);
                                R(4) = R(27);
                                BL(0x80084218u, hle_fn_80083E20);
                                R(0) = gm_u16(R(27) + 3082);
                                if (CMPU(R(0), 0xFFFFu) != 0) {
                                    R(3) = R(26);
                                    R(4) = R(27);
                                    BL(0x80084230u, hle_fn_80086B20);
                                }
                                R(3) = gm_u16(R(27) + 3084);
                                NV_R(21, R(21) - 3);
                                NV_R(23, R(23) + 1);
                                R(0) = R(3) - 1;
                                gm_set_u16(R(27) + 3084, R(0));
                            }
                        }
                    }
                    if (go1) {
                        NV_R(19, R(24));
                        for (;;) {
                            if (CMPS(R(23), (int32_t)R(29)) >= 0) break;
                            GM_LOOP();
                            R(3) = R(26);
                            R(4) = R(27);
                            R(5) = R(19) + 1;
                            BL(0x80084268u, hle_fn_80083EC0);
                            R(3) = R(26);
                            R(4) = R(27);
                            BL(0x80084274u, hle_fn_80083E20);
                            R(0) = gm_u16(R(27) + 3082);
                            if (CMPU(R(0), 0xFFFFu) != 0) {
                                R(3) = R(26);
                                R(4) = R(27);
                                BL(0x8008428Cu, hle_fn_80086B20);
                            }
                            R(3) = gm_u16(R(27) + 3084);
                            NV_R(19, R(19) - 3);
                            cr_cmp_s(ctx, 0, (int32_t)R(19), (int32_t)R(22));
                            R(0) = R(3) - 1;
                            gm_set_u16(R(27) + 3084, R(0));
                            if (CR_BIT(ctx, 0)) NV_R(19, R(24));
                            NV_R(23, R(23) + 1);
                        }
                    }
                }
                R(3) = gm_u16(R(27) + 3086);
                gm_set_u16(R(27) + 3084, R(30));
                R(0) = R(3) + 1;
                gm_set_u16(R(27) + 3086, R(0));
            }
            gm_set_u32(R(28) + 0, R(31));
            R(11) = R(1) + 64;
            return;
        }
    }
    R(3) = 0x55550000u;
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    R(0) = R(31) - R(20);
    NV_R(23, R(22));
    R(3) = R(3) + 21846;
    R(4) = R(5) ^R(6);
    R(3) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
    NV_R(25, R(22));
    NV_R(29, R(4) - R(5));
    NV_R(24, 0);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(0) = R(3) + R(0);
    NV_R(19, R(29) - R(0));
    for (;;) {
        if (CMPS(R(24), (int32_t)R(29)) >= 0) break;
        GM_LOOP();
        if (CMPS(R(25), (int32_t)R(21)) >= 0) break;
        R(3) = R(26);
        R(4) = R(27);
        R(5) = R(23) + 1;
        BL(0x80084538u, hle_fn_80083EC0);
        R(3) = R(26);
        R(4) = R(27);
        BL(0x80084544u, hle_fn_80083E20);
        R(0) = gm_u16(R(27) + 3082);
        if (CMPU(R(0), 0xFFFFu) != 0) {
            R(3) = R(26);
            R(4) = R(27);
            BL(0x8008455Cu, hle_fn_80086B20);
        }
        R(3) = gm_u16(R(27) + 3084);
        NV_R(23, R(23) + 3);
        cr_cmp_s(ctx, 0, (int32_t)R(23), (int32_t)R(21));
        R(0) = R(3) + 1;
        gm_set_u16(R(27) + 3084, R(0));
        if (!CR_BIT(ctx, 0)) NV_R(23, R(22));
        NV_R(25, R(25) + 3);
        NV_R(24, R(24) + 1);
    }
    NV_R(22, R(21));
    for (;;) {
        if (CMPS(R(24), (int32_t)R(29)) >= 0) break;
        GM_LOOP();
        if (CMPS(R(24), (int32_t)R(19)) >= 0) break;
        R(3) = R(26);
        R(4) = R(27);
        R(5) = R(22) + 1;
        BL(0x800845A8u, hle_fn_80083EC0);
        R(3) = R(26);
        R(4) = R(27);
        BL(0x800845B4u, hle_fn_80083E20);
        R(0) = gm_u16(R(27) + 3082);
        if (CMPU(R(0), 0xFFFFu) != 0) {
            R(3) = R(26);
            R(4) = R(27);
            BL(0x800845CCu, hle_fn_80086B20);
        }
        R(3) = gm_u16(R(27) + 3084);
        NV_R(22, R(22) + 3);
        cr_cmp_s(ctx, 0, (int32_t)R(22), (int32_t)R(20));
        R(0) = R(3) + 1;
        gm_set_u16(R(27) + 3084, R(0));
        if (!CR_BIT(ctx, 0)) NV_R(22, R(21));
        NV_R(24, R(24) + 1);
    }
    NV_R(19, R(20));
    for (;;) {
        if (CMPS(R(24), (int32_t)R(29)) >= 0) break;
        GM_LOOP();
        R(3) = R(26);
        R(4) = R(27);
        R(5) = R(19) + 1;
        BL(0x8008460Cu, hle_fn_80083EC0);
        R(3) = R(26);
        R(4) = R(27);
        BL(0x80084618u, hle_fn_80083E20);
        R(0) = gm_u16(R(27) + 3082);
        if (CMPU(R(0), 0xFFFFu) != 0) {
            R(3) = R(26);
            R(4) = R(27);
            BL(0x80084630u, hle_fn_80086B20);
        }
        R(3) = gm_u16(R(27) + 3084);
        NV_R(19, R(19) + 3);
        cr_cmp_s(ctx, 0, (int32_t)R(19), (int32_t)R(31));
        R(0) = R(3) + 1;
        gm_set_u16(R(27) + 3084, R(0));
        if (!CR_BIT(ctx, 0)) NV_R(19, R(20));
        NV_R(24, R(24) + 1);
    }
    R(3) = gm_u16(R(27) + 3086);
    gm_set_u16(R(27) + 3084, R(30));
    R(0) = R(3) + 1;
    gm_set_u16(R(27) + 3086, R(0));
    gm_set_u32(R(28) + 0, R(31));
    R(11) = R(1) + 64;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void bg_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=dolbg) */
GM_HLE_INT (fn_800768D0, A(0), 4) { bg_768d0(GM_PASS); }
GM_HLE_INT (fn_80076BB0, A(0), 4) { bg_76bb0(GM_PASS); }
GM_HLE_INT (fn_80076BC0, A(0), 518) { bg_76bc0(GM_PASS); }
GM_HLE_INT (fn_80076BF0, A(0), 8) { bg_76bf0(GM_PASS); }
GM_HLE_INT (fn_80076D70, A(0), 8) { bg_76d70(GM_PASS); }
GM_HLE_INT (fn_80076DC0, A(0), 4) { bg_76dc0(GM_PASS); }
GM_HLE_INT (fn_80076FB0, A(0), 8) { bg_76fb0(GM_PASS); }
GM_HLE_INT (fn_80076FD0, A(0), 4) { bg_76fd0(GM_PASS); }
GM_HLE_INT (fn_80077020, A(0), 4) { bg_77020(GM_PASS); }
GM_HLE_INT (fn_80077060, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_77060(GM_PASS); }
GM_HLE_INT (fn_80077390, A(0), 4) { bg_77390(GM_PASS); }
GM_HLE_INT (fn_800773A0, A(0), 4) { bg_773a0(GM_PASS); }
GM_HLE_INT (fn_800773E0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_773e0(GM_PASS); }
GM_HLE_INT (fn_80077490, A(0), 4) { bg_77490(GM_PASS); }
GM_HLE_INT (fn_800775A0, A(0), 4) { bg_775a0(GM_PASS); }
GM_HLE_INT (fn_80077610, A(0), 4) { bg_77610(GM_PASS); }
GM_HLE_INT (fn_80077730, A(0), 4) { bg_77730(GM_PASS); }
GM_HLE_INT (CoinGetBitSet__5dBg_cFUsUsi, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { dbg_CoinGetBitSet(GM_PASS); }
GM_HLE_INT (CoinGetBitCheck__5dBg_cFUsUsi, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { dbg_CoinGetBitCheck(GM_PASS); }
GM_HLE_INT (placeTile__8BgGmBaseFUsUsii, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bggm_placeTile(GM_PASS); }
GM_HLE_INT (fn_80077980, A(0), 4) { bg_77980(GM_PASS); }
GM_HLE_INT (fn_80077A00, A(0), 120) { bg_77a00(GM_PASS); }
GM_HLE_INT (fn_80077B00, A(0), 4) { bg_77b00(GM_PASS); }
GM_HLE_INT (fn_80077B40, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_77b40(GM_PASS); }
GM_HLE_INT (fn_80077D80, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_77d80(GM_PASS); }
GM_HLE_INT (fn_80077E30, A(0), 4) { bg_77e30(GM_PASS); }
GM_HLE_INT (fn_80077EB0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_77eb0(GM_PASS); }
GM_HLE_INT (fn_80078250, A(0), 4) { bg_78250(GM_PASS); }
GM_HLE_INT (fn_80078300, A(0), 124) { bg_78300(GM_PASS); }
GM_HLE_INT (setWaterInWave__5dBg_cFffUc, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { dbg_setWaterInWave(GM_PASS); }
GM_HLE_INT (fn_80078470, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_78470(GM_PASS); }
GM_HLE_INT (fn_800784D0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_784d0(GM_PASS); }
GM_HLE_INT (getTileRendererList__7dBgGm_cFi, A(0), 4) { bggm_getTileRendererList(GM_PASS); }
GM_HLE_INT (fn_80078540, A(0), 4) { bg_78540(GM_PASS); }
GM_HLE_INT (fn_800785E0, A(0), 4) { bg_785e0(GM_PASS); }
GM_HLE_INT (fn_80078670, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_78670(GM_PASS); }
GM_HLE_INT (fn_80078780, A(0), 4) { bg_78780(GM_PASS); }
GM_HLE_INT (fn_80078800, A(0), 4) { bg_78800(GM_PASS); }
GM_HLE_INT (fn_80078830, A(0), 4) { bg_78830(GM_PASS); }
GM_HLE_INT (fn_80078860, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_78860(GM_PASS); }
GM_HLE_INT (fn_800789A0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_789a0(GM_PASS); }
GM_HLE_INT (getLeftLimit__5dBg_cFv, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { dbg_getLeftLimit(GM_PASS); }
GM_HLE_INT (fn_80078B40, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_78b40(GM_PASS); }
GM_HLE_INT (getRightLimit__5dBg_cFv, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { dbg_getRightLimit(GM_PASS); }
GM_HLE_INT (fn_80078CE0, A(0), 4) { bg_78ce0(GM_PASS); }
GM_HLE_INT (fn_80078CF0, A(0), 4) { bg_78cf0(GM_PASS); }
GM_HLE_INT (fn_80078D00, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_78d00(GM_PASS); }
GM_HLE_INT (fn_80078EB0, A(0), 4) { bg_78eb0(GM_PASS); }
GM_HLE_INT (fn_80078EF0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_78ef0(GM_PASS); }
GM_HLE_INT (fn_80079020, A(0), 4) { bg_79020(GM_PASS); }
GM_HLE_INT (fn_80079060, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_79060(GM_PASS); }
GM_HLE_INT (fn_800791D0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_791d0(GM_PASS); }
GM_HLE_INT (fn_80079250, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_79250(GM_PASS); }
GM_HLE_INT (fn_80079380, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_79380(GM_PASS); }
GM_HLE_INT (fn_800794B0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_794b0(GM_PASS); }
GM_HLE_INT (fn_800795E0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_795e0(GM_PASS); }
GM_HLE_INT (fn_80079710, A(0), 4) { bg_79710(GM_PASS); }
GM_HLE_INT (fn_80079780, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_79780(GM_PASS); }
GM_HLE_INT (fn_800799E0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_799e0(GM_PASS); }
GM_HLE_INT (fn_80079AA0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_79aa0(GM_PASS); }
GM_HLE_INT (fn_80079B60, A(0), 4) { bg_79b60(GM_PASS); }
GM_HLE_INT (fn_80079BF0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_79bf0(GM_PASS); }
GM_HLE_INT (fn_80079E80, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_79e80(GM_PASS); }
GM_HLE_INT (fn_8007A6A0, A(0), 4) { bg_7a6a0(GM_PASS); }
GM_HLE_INT (fn_8007A6B0, A(0), 4) { bg_7a6b0(GM_PASS); }
GM_HLE_INT (fn_8007A6C0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_7a6c0(GM_PASS); }
GM_HLE_INT (fn_8007AB70, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_selftest(GM_PASS); bg_7ab70(GM_PASS); }
GM_HLE_INT (fn_8007AC40, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_7ac40(GM_PASS); }
GM_HLE_INT (fn_8007BA70, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_7ba70(GM_PASS); }
GM_HLE_INT (fn_8007BBA0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_7bba0(GM_PASS); }
GM_HLE_INT (fn_8007BBF0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_7bbf0(GM_PASS); }
GM_HLE_INT (fn_8007BC40, A(0), 4) { bg_7bc40(GM_PASS); }
GM_HLE_INT (fn_8007BD40, A(0), 12) { bg_7bd40(GM_PASS); }
GM_HLE_INT (fn_8007BEF0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_7bef0(GM_PASS); }
GM_HLE_INT (fn_8007C7D0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_7c7d0(GM_PASS); }
GM_HLE_INT (fn_8007C950, A(0), 4) { bg_7c950(GM_PASS); }
GM_HLE_INT (fn_8007C9C0, A(0), 4) { bg_7c9c0(GM_PASS); }
GM_HLE_INT (fn_8007CA30, A(0), 4) { bg_7ca30(GM_PASS); }
GM_HLE_INT (fn_8007CA50, A(0), 4) { bg_7ca50(GM_PASS); }
GM_HLE_INT (fn_8007CA70, A(0), 8, A(1), 8) { bg_7ca70(GM_PASS); }
GM_HLE_INT (fn_8007CA90, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN, A(1), 56) { bg_7ca90(GM_PASS); }
GM_HLE_INT (fn_8007CD70, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN, A(1), 56) { bg_7cd70(GM_PASS); }
GM_HLE_INT (fn_8007D5B0, A(0), 4) { bg_7d5b0(GM_PASS); }
GM_HLE_INT (fn_8007D770, A(0), 4) { bg_7d770(GM_PASS); }
GM_HLE_INT (fn_8007D930, A(0), 4) { bg_7d930(GM_PASS); }
GM_HLE_INT (fn_8007E060, A(0), 4) { bg_7e060(GM_PASS); }
GM_HLE_INT (fn_8007E0E0, A(0), DBG_VERIFY_LOW, A(0) + DBG_VERIFY_LO, DBG_VERIFY_LEN) { bg_7e0e0(GM_PASS); }
GM_HLE_INT (fn_8007E170, A(0), 4) { bg_7e170(GM_PASS); }
GM_HLE_INT (fn_8007E180, A(0), 68) { bg_7e180(GM_PASS); }
GM_HLE_INT (fn_8007E1D0, A(0), 8) { bg_7e1d0(GM_PASS); }
GM_HLE_INT (fn_8007E2C0, A(0), 72) { bg_7e2c0(GM_PASS); }
GM_HLE_INT (fn_8007E3D0, A(0), 4) { bg_7e3d0(GM_PASS); }
GM_HLE_INT (fn_8007E430, A(0), 68) { bg_7e430(GM_PASS); }
GM_HLE_INT (fn_8007E4E0, A(0), 60) { bg_7e4e0(GM_PASS); }
GM_HLE_INT (fn_8007E520, A(0), 4) { bg_7e520(GM_PASS); }
GM_HLE_INT (fn_8007E7F0, A(0), 4) { bg_7e7f0(GM_PASS); }
GM_HLE_INT (fn_8007E860, A(0), 4) { bg_7e860(GM_PASS); }
GM_HLE_INT (fn_8007EA30, A(0), 16) { bg_7ea30(GM_PASS); }
GM_HLE_INT (fn_8007EA50, A(0), 4) { bg_7ea50(GM_PASS); }
GM_HLE_INT (fn_8007EA60, A(0), 14) { bg_7ea60(GM_PASS); }
GM_HLE_INT (fn_8007EA80, A(0), 16, A(2), 16) { bg_7ea80(GM_PASS); }
GM_HLE_INT (fn_8007EB70, A(0), 16) { bg_7eb70(GM_PASS); }
GM_HLE_INT (fn_8007EBC0, A(0), 16) { bg_7ebc0(GM_PASS); }
GM_HLE_INT (fn_8007EBF0, A(0), 12) { bg_7ebf0(GM_PASS); }
GM_HLE_INT (fn_8007EC20, A(0), 4) { bg_7ec20(GM_PASS); }
GM_HLE_INT (fn_8007F6E0, A(0), 4) { bg_7f6e0(GM_PASS); }
GM_HLE_INT (fn_8007F700, A(0), 4) { bg_7f700(GM_PASS); }
GM_HLE_INT (fn_8007F740, A(0), 4) { bg_7f740(GM_PASS); }
GM_HLE_INT (fn_8007F760, A(0), 4) { bg_7f760(GM_PASS); }
GM_HLE_INT (fn_8007F780, A(0), 4) { bg_7f780(GM_PASS); }
GM_HLE_INT (__ct__9dBg_ctr_cFv, A(0), DBG_CTR_SIZE) { ctr_ct(GM_PASS); }
GM_HLE_INT (fn_8007F800, A(0), DBG_CTR_SIZE) { bg_7f800(GM_PASS); }
GM_HLE_INT (__dt__9dBg_ctr_cFv, A(0), DBG_CTR_SIZE) { ctr_dt(GM_PASS); }
GM_HLE_INT (fn_8007F880, A(0), DBG_CTR_SIZE) { bg_7f880(GM_PASS); }
GM_HLE_INT (fn_8007F8A0, A(0), DBG_CTR_SIZE) { bg_7f8a0(GM_PASS); }
GM_HLE_INT (entry__9dBg_ctr_cFv, A(0), DBG_CTR_SIZE) { ctr_entry(GM_PASS); }
GM_HLE_INT (release__9dBg_ctr_cFv, A(0), DBG_CTR_SIZE) { ctr_release(GM_PASS); }
GM_HLE_INT (baseSetup__7PhysicsFP8dActor_cPvPvPvUcUc, A(0), DBG_CTR_SIZE) { phys_baseSetup(GM_PASS); }
GM_HLE_INT (set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c, A(0), DBG_CTR_SIZE) { ctr_set(GM_PASS); }
GM_HLE_INT (fn_8007FAD0, A(0), DBG_CTR_SIZE) { bg_7fad0(GM_PASS); }
GM_HLE_INT (setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, A(0), DBG_CTR_SIZE) { phys_setup(GM_PASS); }
GM_HLE_INT (fn_8007FB80, A(0), DBG_CTR_SIZE) { bg_7fb80(GM_PASS); }
GM_HLE_INT (setOfs__9dBg_ctr_cFffffP7mVec3_c, A(0), DBG_CTR_SIZE) { ctr_setOfs(GM_PASS); }
GM_HLE_INT (fn_8007FCC0, A(0), DBG_CTR_SIZE) { bg_7fcc0(GM_PASS); }
GM_HLE_INT (fn_8007FCE0, A(0), DBG_CTR_SIZE) { bg_7fce0(GM_PASS); }
GM_HLE_INT (fn_8007FD10, A(0), DBG_CTR_SIZE) { bg_7fd10(GM_PASS); }
GM_HLE_INT (fn_8007FD40, A(0), DBG_CTR_SIZE) { bg_7fd40(GM_PASS); }
GM_HLE_INT (fn_8007FD60, A(0), DBG_CTR_SIZE) { bg_7fd60(GM_PASS); }
GM_HLE_INT (setPtrToRotation__7PhysicsFPs, A(0), DBG_CTR_SIZE) { phys_setPtrToRotation(GM_PASS); }
GM_HLE_INT (calc__9dBg_ctr_cFv, A(0), DBG_CTR_SIZE) { ctr_calc(GM_PASS); }
GM_HLE_INT (fn_8007FFA0, A(0), DBG_CTR_SIZE, A(1), 228) { bg_7ffa0(GM_PASS); }
GM_HLE_INT (fn_80080170, A(0), DBG_CTR_SIZE) { bg_80170(GM_PASS); }
GM_HLE_INT (addDokanMoveDiff__9dBg_ctr_cFP7mVec3_c, A(0), DBG_CTR_SIZE, A(1), 12) { ctr_addDokanMoveDiff(GM_PASS); }
GM_HLE_INT (fn_800803F0, A(0), DBG_CTR_SIZE) { bg_803f0(GM_PASS); }
GM_HLE_INT (fn_80080490, A(0), 4) { bg_80490(GM_PASS); }
GM_HLE_INT (fn_80080530, A(0), 4) { bg_80530(GM_PASS); }
GM_HLE_INT (fn_800805D0, A(0), 224) { bg_805d0(GM_PASS); }
GM_HLE_INT (fn_80080630, A(0), 4) { bg_80630(GM_PASS); }
GM_HLE_INT (fn_80080670, A(0), 4) { bg_80670(GM_PASS); }
GM_HLE_INT (fn_80080880, A(0), 4) { bg_80880(GM_PASS); }
GM_HLE_INT (fn_80080900, A(0), 4, A(1), 28, A(2), 8) { bg_80900(GM_PASS); }
GM_HLE_INT (fn_80080D00, A(0), 4) { bg_80d00(GM_PASS); }
GM_HLE_INT (fn_80080D34, A(0), 4) { bg_80d34(GM_PASS); }
GM_HLE_INT (fn_80080D40, A(0), 4) { bg_80d40(GM_PASS); }
GM_HLE_INT (fn_80080D74, A(0), 4) { bg_80d74(GM_PASS); }
GM_HLE_INT (fn_80080D80, A(0), 4) { bg_80d80(GM_PASS); }
GM_HLE_INT (fn_80080DB4, A(0), 4) { bg_80db4(GM_PASS); }
GM_HLE_INT (fn_80080DC0, A(0), 4) { bg_80dc0(GM_PASS); }
GM_HLE_INT (fn_80080DE0, A(0), 4) { bg_80de0(GM_PASS); }
GM_HLE_INT (fn_80080E00, A(0), 4) { bg_80e00(GM_PASS); }
GM_HLE_INT (fn_80080E40, A(0), 4) { bg_80e40(GM_PASS); }
GM_HLE_INT (fn_80081030, A(0), 4) { bg_81030(GM_PASS); }
GM_HLE_INT (fn_80081070, A(0), 760) { bg_81070(GM_PASS); }
GM_HLE_INT (fn_80081300, A(0), 752) { bg_81300(GM_PASS); }
GM_HLE_INT (GetTilesetName__FPvii, A(0), 4) { GetTilesetName(GM_PASS); }
GM_HLE_INT (fn_80081410, A(0), 4) { bg_81410(GM_PASS); }
GM_HLE_INT (fn_800814D0, A(0), 172) { bg_814d0(GM_PASS); }
GM_HLE_INT (fn_800816A0, A(0), 752) { bg_816a0(GM_PASS); }
GM_HLE_INT (fn_80081780, A(0), 4) { bg_81780(GM_PASS); }
GM_HLE_INT (fn_80081800, A(0), 748) { bg_81800(GM_PASS); }
GM_HLE_INT (fn_80081870, A(0), 4) { bg_81870(GM_PASS); }
GM_HLE_INT (fn_80081890, A(0), 4) { bg_81890(GM_PASS); }
GM_HLE_INT (fn_800818B0, A(0), 4) { bg_818b0(GM_PASS); }
GM_HLE_INT (fn_800818D0, A(0), 4) { bg_818d0(GM_PASS); }
GM_HLE_INT (fn_800818E0, A(0), 4) { bg_818e0(GM_PASS); }
GM_HLE_INT (fn_80081900, A(0), 4, A(1), 8) { bg_81900(GM_PASS); }
GM_HLE_INT (fn_80081AB0, A(0), 4) { bg_81ab0(GM_PASS); }
GM_HLE_INT (fn_80081BA0, A(0), 4) { bg_81ba0(GM_PASS); }
GM_HLE_INT (fn_80081BE0, A(0), 4) { bg_81be0(GM_PASS); }
GM_HLE_INT (fn_80081C40, A(0), 4) { bg_81c40(GM_PASS); }
GM_HLE_INT (fn_80081D20, A(0), 156) { bg_81d20(GM_PASS); }
GM_HLE_INT (fn_80081E90, A(0), 156) { bg_81e90(GM_PASS); }
GM_HLE_INT (fn_80081F40, A(0), 4) { bg_81f40(GM_PASS); }
GM_HLE_INT (fn_80082050, A(0), 4) { bg_82050(GM_PASS); }
GM_HLE_INT (fn_800820D0, A(0), 4) { bg_820d0(GM_PASS); }
GM_HLE_INT (fn_80082120, A(0), 4) { bg_82120(GM_PASS); }
GM_HLE_INT (fn_80082140, A(0), 4) { bg_82140(GM_PASS); }
GM_HLE_INT (fn_80082160, A(0), 152) { bg_82160(GM_PASS); }
GM_HLE_INT (fn_80082180, A(0), 136) { bg_82180(GM_PASS); }
GM_HLE_INT (fn_800821E0, A(0), 137) { bg_821e0(GM_PASS); }
GM_HLE_INT (getLoopScrollDispPosX__14dBgParameter_cFf, A(0), DBGP_SIZE) { bgp_getLoopScrollDispPosX(GM_PASS); }
GM_HLE_INT (fn_800822E0, A(0), 4) { bg_822e0(GM_PASS); }
GM_HLE_INT (fn_80082310, A(0), 52) { bg_82310(GM_PASS); }
GM_HLE_INT (fn_80082370, A(0), 8) { bg_82370(GM_PASS); }
GM_HLE_INT (fn_80082410, A(0), 60) { bg_82410(GM_PASS); }
GM_HLE_INT (fn_80082560, A(0), 52) { bg_82560(GM_PASS); }
GM_HLE_INT (fn_800825E0, A(0), 4) { bg_825e0(GM_PASS); }
GM_HLE_INT (fn_80082660, A(0), 4) { bg_82660(GM_PASS); }
GM_HLE_INT (fn_800826C0, A(0), 4) { bg_826c0(GM_PASS); }
GM_HLE_INT (fn_800826E0, A(0), 4) { bg_826e0(GM_PASS); }
GM_HLE_INT (fn_80082740, A(0), 62) { bg_82740(GM_PASS); }
GM_HLE_INT (fn_80082BE0, A(0), 4) { bg_82be0(GM_PASS); }
GM_HLE_INT (fn_80082ED0, A(0), 4) { bg_82ed0(GM_PASS); }
GM_HLE_INT (fn_80083380, A(0), 4) { bg_83380(GM_PASS); }
GM_HLE_INT (fn_800833E0, A(0), 4) { bg_833e0(GM_PASS); }
GM_HLE_INT (fn_80083440, A(0), 4) { bg_83440(GM_PASS); }
GM_HLE_INT (fn_80083470, A(0), 4) { bg_83470(GM_PASS); }
GM_HLE_INT (fn_80083480, A(0), 4) { bg_83480(GM_PASS); }
GM_HLE_INT (fn_80083490, A(0), 4) { bg_83490(GM_PASS); }
GM_HLE_INT (fn_800834B0, A(0), 4) { bg_834b0(GM_PASS); }
GM_HLE_INT (fn_800834D0, A(0), 3116) { bg_834d0(GM_PASS); }
GM_HLE_INT (OriginalTilesetLoadingThing, A(0), 4) { OriginalTilesetLoadingThing(GM_PASS); }
GM_HLE_INT (fn_80083660, A(0), 3088) { bg_83660(GM_PASS); }
GM_HLE_INT (fn_800837D0, A(0), 3088) { bg_837d0(GM_PASS); }
GM_HLE_INT (fn_80083870, A(0), 3120) { bg_83870(GM_PASS); }
GM_HLE_INT (fn_80083AD0, A(0), 3116) { bg_83ad0(GM_PASS); }
GM_HLE_INT (fn_80083B30, A(0), 4) { bg_83b30(GM_PASS); }
GM_HLE_INT (fn_80083BD0, A(0), 3104) { bg_83bd0(GM_PASS); }
GM_HLE_INT (fn_80083D00, A(0), 4) { bg_83d00(GM_PASS); }
GM_HLE_INT (fn_80083E20, A(0), 4, A(1), 3110) { bg_83e20(GM_PASS); }
GM_HLE_INT (fn_80083EC0, A(0), 4, A(1), 3096) { bg_83ec0(GM_PASS); }
GM_HLE_INT (fn_80083EE0, A(0), 4, A(1), 3096) { bg_83ee0(GM_PASS); }
GM_HLE_INT (fn_80083FC0, A(0), 4, A(1), 3094, A(2), 8) { bg_83fc0(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=dolbg)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses, no float
   arguments, not dBg_c's fields past 0x90000) over a scratch object whose words are small numbers
   or pointers into the scratch (the low 128 KB, where a small number used as a pointer lands,
   compared and put back too); run once, from dBg_c's per-frame scroll update (fn_8007AB70). */
#define BG_SCRATCH          0x80380000u
#define BG_SCRATCH_LEN      0x2000
#define BG_S_PTR            (BG_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define BG_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define BG_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define BG_LOWMEM_LEN       0x20000
static const gm_test_t bg_tests[] = {
    GM_TEST(fn_80076BB0, 0, "!"), GM_TEST(fn_80076BC0, 0, ""), GM_TEST(fn_80076FB0, 0, "i"),
    GM_TEST(fn_80077390, 0, "!"), GM_TEST(fn_80077490, 0, "!ii"), GM_TEST(fn_8007CA70, 0, "Pi"),
    GM_TEST(fn_8007EA30, 0, "i"), GM_TEST(fn_8007EA60, 0, "iiii"), GM_TEST(fn_8007F800, 0, "!"),
    GM_TEST(setPtrToRotation__7PhysicsFPs, 0, "i"), GM_TEST(fn_80080490, 0, "!iii"),
    GM_TEST(fn_800805D0, 0, ""), GM_TEST(fn_80080D34, 0, "!"), GM_TEST(fn_80080D74, 0, "!"),
    GM_TEST(fn_80080DB4, 0, "!"), GM_TEST(fn_80081030, 0, "i"),
    GM_TEST(GetTilesetName__FPvii, 0, "!iii"), GM_TEST(fn_80081870, 0, "!iiii"),
    GM_TEST(fn_80081890, 0, "!iiii"), GM_TEST(fn_800818B0, 0, "!iii"),
    GM_TEST(fn_800818D0, 0, "!i"), GM_TEST(fn_80082120, 0, "!iiiii"),
    GM_TEST(fn_80082140, 0, "!iiiiii"), GM_TEST(fn_80082160, 0, ""), GM_TEST(fn_800826C0, 0, "iii"),
    GM_TEST(fn_80083470, 0, "!"), GM_TEST(fn_80083480, 0, "!"), GM_TEST(fn_80083EC0, 0, "Pi"),
};
static void bg_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < BG_SCRATCH_LEN; a += 4)
        gm_set_u32(BG_SCRATCH + a, gm_rand() % 2 ? BG_SCRATCH + (gm_rand() % BG_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t bg_arg(char k) {
    if (k == 'P') return BG_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void bg_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("dolbg")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { BG_SCRATCH, BG_SCRATCH_LEN, BG_LOWMEM, BG_LOWMEM_LEN };
    const gm_selftest_t t = { "dolbg", bg_tests, (int)(sizeof bg_tests / sizeof *bg_tests), 300, r, 2, bg_randomize, bg_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
