/* gm_sdk_av.c - the Wii SDK's audio and video libraries, the functions of them that run under the port
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 7): AI, ARC, AX and AXFX (0x8019F0B0-0x801A9B20, after the
 * game's sound - gm_snd.c - and before the OS library) and SI, DB and VI (0x801B8A30-0x801C04D0, after the OS
 * library and before MTX / GX).
 *
 * The port's own replacements in these ranges stay where they are and are not repeated here: AIInit,
 * AIInitDMA, AIStartDMA and the AI / ARAM interrupt (rt_audio.c), AXServiceVPBs (rt_sdk_lib.c: the SDK's
 * code with its memory asked for ahead), the reverb HiExp's callback (gm_ax.c) and the delay's
 * (rt_sdk_axfx.c), the EXI bus (rt_exi.c), the SI transfers and SIInit (rt_si.c), VIInit, the retrace
 * interrupt, VIGetCurrentLine / VIGetNextField / VIGetDTVStatus and the encoder's I2C write and delay
 * (rt_vi.c). What is here calls them through their entries as the original does.
 *
 * What is not here: the functions of the ranges nothing reaches under the port (the EXI / SI / VI
 * interrupt handlers the port replaced, the AI / ARAM hardware paths, the reverbs Hi and Std, the chorus and
 * the delay the game never creates, the debugger's exception hooks) stay recompiled.
 *
 * Names: the symbol map's (config/symbols.txt) where it has them (av_<name>); the rest by address
 * (<library>_<5 hex>), with what calls them. The SDK's globals are D_<address> with their section.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (if /
 * else, for (;;) loops with GM_LOOP() on every edge the PowerPC code branches back on - the polls of the
 * deterministic clock stay where they were -, no gotos), checked against the PowerPC control flow
 * (the same statements, conditions, polls and returns in the same order on every path). The
 * interrupt-disabled sections keep their OSDisableInterrupts / OSRestoreInterrupts calls where the
 * original makes them. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (SDK code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */


/* ---- addresses: the symbol map's names (config/symbols.txt) where it has them, the rest D_<address>
   with its section (by use); float constants F_<value>, doubles D_<value> */
#define D_80000040                       0x80000040u /* (by use) */
#define D_80000048                       0x80000048u /* (by use) */
#define D_800000CC                       0x800000CCu /* (by use) */
#define D_800000F8                       0x800000F8u /* (by use) */
#define FN_801A1BA0                      0x801A1BA0u /* hle_fn_801A1BA0 (a function pointer) */
#define FN_801A1C50                      0x801A1C50u /* hle_fn_801A1C50 (a function pointer) */
#define FN_801A1C60                      0x801A1C60u /* hle_fn_801A1C60 (a function pointer) */
#define FN_801A1CC0                      0x801A1CC0u /* fn_801A1CC0 (a function pointer) */
#define FN_801A1CD0                      0x801A1CD0u /* fn_801A1CD0 (a function pointer) */
#define FN_GETTYPECALLBACK               0x801BB3C0u /* GetTypeCallback (a function pointer) */
#define FN___DBEXCEPTIONDESTINATION      0x801BB9B0u /* __DBExceptionDestination (a function pointer) */
#define D_8032E2E0                       0x8032E2E0u /* (data, by use) */
#define D_8032E304                       0x8032E304u /* (data, by use) */
#define D_8032E440                       0x8032E440u /* (data, by use) */
#define D_8032F400                       0x8032F400u /* (data, by use) */
#define D_80331400                       0x80331400u /* (data, by use) */
#define D_80331400_5C                    0x8033145Cu /* D_80331400 + 0x5C */
#define D_80331400_60                    0x80331460u /* D_80331400 + 0x60 */
#define D_803314C0                       0x803314C0u /* (data, by use) */
#define D_803314C0_C0                    0x80331580u /* D_803314C0 + 0xC0 */
#define D_803314C0_C4                    0x80331584u /* D_803314C0 + 0xC4 */
#define D_803314C0_C8                    0x80331588u /* D_803314C0 + 0xC8 */
#define D_803314C0_CC                    0x8033158Cu /* D_803314C0 + 0xCC */
#define D_803314C0_D0                    0x80331590u /* D_803314C0 + 0xD0 */
#define D_803314C0_D4                    0x80331594u /* D_803314C0 + 0xD4 */
#define D_803314C0_D8                    0x80331598u /* D_803314C0 + 0xD8 */
#define D_803314C0_DC                    0x8033159Cu /* D_803314C0 + 0xDC */
#define SI                               0x8033FF90u /* Si */
#define SI_4                             0x8033FF94u /* SI + 0x4 */
#define TYPE                             0x8033FFA8u /* Type */
#define D_80340068                       0x80340068u /* (data, by use) */
#define D_803400B0                       0x803400B0u /* (data, by use) */
#define D_803400B0_26                    0x803400D6u /* D_803400B0 + 0x26 */
#define D_803400B0_4C                    0x803400FCu /* D_803400B0 + 0x4C */
#define D_803400B0_72                    0x80340122u /* D_803400B0 + 0x72 */
#define D_803400B0_98                    0x80340148u /* D_803400B0 + 0x98 */
#define D_803400B0_BE                    0x8034016Eu /* D_803400B0 + 0xBE */
#define D_803400B0_E4                    0x80340194u /* D_803400B0 + 0xE4 */
#define D_803400B0_10A                   0x803401BAu /* D_803400B0 + 0x10A */
#define D_803400B0_130                   0x803401E0u /* D_803400B0 + 0x130 */
#define D_803400B0_156                   0x80340206u /* D_803400B0 + 0x156 */
#define D_803400B0_17C                   0x8034022Cu /* D_803400B0 + 0x17C */
#define JUMPTABLE_80340374               0x80340374u /* a jump table */
#define D_80340424                       0x80340424u /* (data, by use) */
#define D_80340424_2C                    0x80340450u /* D_80340424 + 0x2C */
#define D_80340424_58                    0x8034047Cu /* D_80340424 + 0x58 */
#define D_80340424_84                    0x803404A8u /* D_80340424 + 0x84 */
#define D_80340424_B0                    0x803404D4u /* D_80340424 + 0xB0 */
#define D_80340424_DC                    0x80340500u /* D_80340424 + 0xDC */
#define D_80340424_108                   0x8034052Cu /* D_80340424 + 0x108 */
#define D_80340578                       0x80340578u /* (data, by use) */
#define D_803405C0                       0x803405C0u /* (data, by use) */
#define D_803405C0_154                   0x80340714u /* D_803405C0 + 0x154 */
#define D_80350E30                       0x80350E30u /* (data, by use) */
#define D_80350E30_38                    0x80350E68u /* D_80350E30 + 0x38 */
#define D_80378C10                       0x80378C10u /* (bss, by use) */
#define D_80378C10_4                     0x80378C14u /* D_80378C10 + 0x4 */
#define D_80378C90                       0x80378C90u /* (bss, by use) */
#define D_80378C90_4                     0x80378C94u /* D_80378C90 + 0x4 */
#define D_80378D20                       0x80378D20u /* (bss, by use) */
#define D_80379F20                       0x80379F20u /* (bss, by use) */
#define D_8037B120                       0x8037B120u /* (bss, by use) */
#define D_8037BEA0                       0x8037BEA0u /* (bss, by use) */
#define D_8037BFA0                       0x8037BFA0u /* (bss, by use) */
#define D_8037BFE0                       0x8037BFE0u /* (bss, by use) */
#define D_8037BFE0_5A0                   0x8037C580u /* D_8037BFE0 + 0x5A0 */
#define D_8037C880                       0x8037C880u /* (bss, by use) */
#define D_8037CD00                       0x8037CD00u /* (bss, by use) */
#define D_8037CD00_4                     0x8037CD04u /* D_8037CD00 + 0x4 */
#define D_8037CD00_C                     0x8037CD0Cu /* D_8037CD00 + 0xC */
#define D_8037CD00_10                    0x8037CD10u /* D_8037CD00 + 0x10 */
#define D_8037CD00_14                    0x8037CD14u /* D_8037CD00 + 0x14 */
#define D_8037CD00_18                    0x8037CD18u /* D_8037CD00 + 0x18 */
#define D_8037CD00_1C                    0x8037CD1Cu /* D_8037CD00 + 0x1C */
#define D_8037CD00_20                    0x8037CD20u /* D_8037CD00 + 0x20 */
#define D_8037CD00_24                    0x8037CD24u /* D_8037CD00 + 0x24 */
#define D_8037CD00_26                    0x8037CD26u /* D_8037CD00 + 0x26 */
#define D_8037CD00_28                    0x8037CD28u /* D_8037CD00 + 0x28 */
#define D_8037CD00_2C                    0x8037CD2Cu /* D_8037CD00 + 0x2C */
#define D_8037CD00_30                    0x8037CD30u /* D_8037CD00 + 0x30 */
#define D_8037CD00_34                    0x8037CD34u /* D_8037CD00 + 0x34 */
#define D_8037CD60                       0x8037CD60u /* (bss, by use) */
#define D_8037CDA0                       0x8037CDA0u /* (bss, by use) */
#define D_8037CDA0_6                     0x8037CDA6u /* D_8037CDA0 + 0x6 */
#define D_8037CDA0_A                     0x8037CDAAu /* D_8037CDA0 + 0xA */
#define D_8037CDA0_C                     0x8037CDACu /* D_8037CDA0 + 0xC */
#define D_8037CDA0_10                    0x8037CDB0u /* D_8037CDA0 + 0x10 */
#define D_8037CDA0_12                    0x8037CDB2u /* D_8037CDA0 + 0x12 */
#define D_8037CDA0_16                    0x8037CDB6u /* D_8037CDA0 + 0x16 */
#define D_8037CDA0_18                    0x8037CDB8u /* D_8037CDA0 + 0x18 */
#define D_8037CDA0_1C                    0x8037CDBCu /* D_8037CDA0 + 0x1C */
#define D_8037CDA0_1E                    0x8037CDBEu /* D_8037CDA0 + 0x1E */
#define D_8037CDA0_22                    0x8037CDC2u /* D_8037CDA0 + 0x22 */
#define D_8037CDA0_24                    0x8037CDC4u /* D_8037CDA0 + 0x24 */
#define D_8037CDA0_28                    0x8037CDC8u /* D_8037CDA0 + 0x28 */
#define D_8037CDA0_2A                    0x8037CDCAu /* D_8037CDA0 + 0x2A */
#define D_8037CDA0_2E                    0x8037CDCEu /* D_8037CDA0 + 0x2E */
#define D_8037CDA0_30                    0x8037CDD0u /* D_8037CDA0 + 0x30 */
#define D_8037CDA0_34                    0x8037CDD4u /* D_8037CDA0 + 0x34 */
#define D_8037CDA0_36                    0x8037CDD6u /* D_8037CDA0 + 0x36 */
#define D_8037CDA0_3A                    0x8037CDDAu /* D_8037CDA0 + 0x3A */
#define D_8037CDA0_3C                    0x8037CDDCu /* D_8037CDA0 + 0x3C */
#define D_8037CDA0_40                    0x8037CDE0u /* D_8037CDA0 + 0x40 */
#define D_8037CDA0_42                    0x8037CDE2u /* D_8037CDA0 + 0x42 */
#define D_8037CDA0_46                    0x8037CDE6u /* D_8037CDA0 + 0x46 */
#define D_8037CDA0_48                    0x8037CDE8u /* D_8037CDA0 + 0x48 */
#define D_8037CDA0_4C                    0x8037CDECu /* D_8037CDA0 + 0x4C */
#define D_8037CDA0_4E                    0x8037CDEEu /* D_8037CDA0 + 0x4E */
#define D_8037CDA0_52                    0x8037CDF2u /* D_8037CDA0 + 0x52 */
#define D_8037CDA0_54                    0x8037CDF4u /* D_8037CDA0 + 0x54 */
#define D_8037CDA0_58                    0x8037CDF8u /* D_8037CDA0 + 0x58 */
#define D_8037CDA0_5A                    0x8037CDFAu /* D_8037CDA0 + 0x5A */
#define D_8037CDA0_5E                    0x8037CDFEu /* D_8037CDA0 + 0x5E */
#define D_8037CDA0_60                    0x8037CE00u /* D_8037CDA0 + 0x60 */
#define D_8037CDA0_64                    0x8037CE04u /* D_8037CDA0 + 0x64 */
#define D_8037CDA0_66                    0x8037CE06u /* D_8037CDA0 + 0x66 */
#define D_8037CDA0_6A                    0x8037CE0Au /* D_8037CDA0 + 0x6A */
#define D_8037CDA0_6C                    0x8037CE0Cu /* D_8037CDA0 + 0x6C */
#define D_8037CDA0_70                    0x8037CE10u /* D_8037CDA0 + 0x70 */
#define D_8037CDA0_72                    0x8037CE12u /* D_8037CDA0 + 0x72 */
#define D_8037CDA0_76                    0x8037CE16u /* D_8037CDA0 + 0x76 */
#define D_8037CE20                       0x8037CE20u /* (bss, by use) */
#define D_80384620                       0x80384620u /* (bss, by use) */
#define D_80385E20                       0x80385E20u /* (bss, by use) */
#define PACKET                           0x8038F7D0u /* Packet */
#define TYPETIME                         0x8038F870u /* TypeTime */
#define D_8038F890                       0x8038F890u /* (bss, by use) */
#define D_8038F890_110                   0x8038F9A0u /* D_8038F890 + 0x110 */
#define D_8038F890_120                   0x8038F9B0u /* D_8038F890 + 0x120 */
#define D_8038F9F0                       0x8038F9F0u /* (bss, by use) */
#define D_8038FA68                       0x8038FA68u /* (bss, by use) */
#define D_8038FA68_2                     0x8038FA6Au /* D_8038FA68 + 0x2 */
#define D_8038FA68_4                     0x8038FA6Cu /* D_8038FA68 + 0x4 */
#define D_8038FA68_6                     0x8038FA6Eu /* D_8038FA68 + 0x6 */
#define D_8038FA68_8                     0x8038FA70u /* D_8038FA68 + 0x8 */
#define D_8038FA68_A                     0x8038FA72u /* D_8038FA68 + 0xA */
#define D_8038FA68_14                    0x8038FA7Cu /* D_8038FA68 + 0x14 */
#define D_8038FA68_16                    0x8038FA7Eu /* D_8038FA68 + 0x16 */
#define D_8038FA68_18                    0x8038FA80u /* D_8038FA68 + 0x18 */
#define D_8038FA68_1A                    0x8038FA82u /* D_8038FA68 + 0x1A */
#define D_8038FA68_1C                    0x8038FA84u /* D_8038FA68 + 0x1C */
#define D_8038FA68_1E                    0x8038FA86u /* D_8038FA68 + 0x1E */
#define D_8038FA68_20                    0x8038FA88u /* D_8038FA68 + 0x20 */
#define D_8038FA68_22                    0x8038FA8Au /* D_8038FA68 + 0x22 */
#define D_8038FA68_24                    0x8038FA8Cu /* D_8038FA68 + 0x24 */
#define D_8038FA68_26                    0x8038FA8Eu /* D_8038FA68 + 0x26 */
#define D_8038FA68_28                    0x8038FA90u /* D_8038FA68 + 0x28 */
#define D_8038FA68_2A                    0x8038FA92u /* D_8038FA68 + 0x2A */
#define D_8038FA68_30                    0x8038FA98u /* D_8038FA68 + 0x30 */
#define D_8038FA68_32                    0x8038FA9Au /* D_8038FA68 + 0x32 */
#define D_8038FA68_48                    0x8038FAB0u /* D_8038FA68 + 0x48 */
#define D_8038FA68_4A                    0x8038FAB2u /* D_8038FA68 + 0x4A */
#define D_8038FA68_6C                    0x8038FAD4u /* D_8038FA68 + 0x6C */
#define D_8038FA68_70                    0x8038FAD8u /* D_8038FA68 + 0x70 */
#define D_8038FAE0                       0x8038FAE0u /* (bss, by use) */
#define D_8038FAE0_2                     0x8038FAE2u /* D_8038FAE0 + 0x2 */
#define D_8038FAE0_4                     0x8038FAE4u /* D_8038FAE0 + 0x4 */
#define D_8038FAE0_6                     0x8038FAE6u /* D_8038FAE0 + 0x6 */
#define D_8038FAE0_8                     0x8038FAE8u /* D_8038FAE0 + 0x8 */
#define D_8038FAE0_A                     0x8038FAEAu /* D_8038FAE0 + 0xA */
#define D_8038FAE0_C                     0x8038FAECu /* D_8038FAE0 + 0xC */
#define D_8038FAE0_E                     0x8038FAEEu /* D_8038FAE0 + 0xE */
#define D_8038FAE0_10                    0x8038FAF0u /* D_8038FAE0 + 0x10 */
#define D_8038FAE0_12                    0x8038FAF2u /* D_8038FAE0 + 0x12 */
#define D_8038FAE0_14                    0x8038FAF4u /* D_8038FAE0 + 0x14 */
#define D_8038FAE0_16                    0x8038FAF6u /* D_8038FAE0 + 0x16 */
#define D_8038FAE0_18                    0x8038FAF8u /* D_8038FAE0 + 0x18 */
#define D_8038FAE0_1A                    0x8038FAFAu /* D_8038FAE0 + 0x1A */
#define D_8038FAE0_1C                    0x8038FAFCu /* D_8038FAE0 + 0x1C */
#define D_8038FAE0_20                    0x8038FB00u /* D_8038FAE0 + 0x20 */
#define D_8038FAE0_24                    0x8038FB04u /* D_8038FAE0 + 0x24 */
#define D_8038FAE0_28                    0x8038FB08u /* D_8038FAE0 + 0x28 */
#define D_8038FAE0_2C                    0x8038FB0Cu /* D_8038FAE0 + 0x2C */
#define D_8038FAE0_2D                    0x8038FB0Du /* D_8038FAE0 + 0x2D */
#define D_8038FAE0_2E                    0x8038FB0Eu /* D_8038FAE0 + 0x2E */
#define D_8038FAE0_30                    0x8038FB10u /* D_8038FAE0 + 0x30 */
#define D_8038FAE0_34                    0x8038FB14u /* D_8038FAE0 + 0x34 */
#define D_8038FAE0_38                    0x8038FB18u /* D_8038FAE0 + 0x38 */
#define D_8038FAE0_3C                    0x8038FB1Cu /* D_8038FAE0 + 0x3C */
#define D_8038FAE0_40                    0x8038FB20u /* D_8038FAE0 + 0x40 */
#define D_8038FAE0_44                    0x8038FB24u /* D_8038FAE0 + 0x44 */
#define D_8038FAE0_4C                    0x8038FB2Cu /* D_8038FAE0 + 0x4C */
#define D_8038FAE0_50                    0x8038FB30u /* D_8038FAE0 + 0x50 */
#define D_8038FAE0_54                    0x8038FB34u /* D_8038FAE0 + 0x54 */
#define D_8038FB60                       0x8038FB60u /* (bss, by use) */
#define D_8038FB60_1                     0x8038FB61u /* D_8038FB60 + 0x1 */
#define D_8038FB60_2                     0x8038FB62u /* D_8038FB60 + 0x2 */
#define D_8038FB60_3                     0x8038FB63u /* D_8038FB60 + 0x3 */
#define D_8038FB60_4                     0x8038FB64u /* D_8038FB60 + 0x4 */
#define D_8038FB60_5                     0x8038FB65u /* D_8038FB60 + 0x5 */
#define D_8038FB60_6                     0x8038FB66u /* D_8038FB60 + 0x6 */
#define D_8038FB60_7                     0x8038FB67u /* D_8038FB60 + 0x7 */
#define D_8038FB60_8                     0x8038FB68u /* D_8038FB60 + 0x8 */
#define D_8038FB60_9                     0x8038FB69u /* D_8038FB60 + 0x9 */
#define D_8038FB60_A                     0x8038FB6Au /* D_8038FB60 + 0xA */
#define D_8038FB60_B                     0x8038FB6Bu /* D_8038FB60 + 0xB */
#define D_8038FB60_C                     0x8038FB6Cu /* D_8038FB60 + 0xC */
#define D_8038FB60_D                     0x8038FB6Du /* D_8038FB60 + 0xD */
#define D_8038FB60_E                     0x8038FB6Eu /* D_8038FB60 + 0xE */
#define D_8038FB60_F                     0x8038FB6Fu /* D_8038FB60 + 0xF */
#define D_8038FB60_10                    0x8038FB70u /* D_8038FB60 + 0x10 */
#define D_8038FB60_11                    0x8038FB71u /* D_8038FB60 + 0x11 */
#define D_8038FB60_12                    0x8038FB72u /* D_8038FB60 + 0x12 */
#define D_8038FB60_13                    0x8038FB73u /* D_8038FB60 + 0x13 */
#define D_8038FB60_14                    0x8038FB74u /* D_8038FB60 + 0x14 */
#define D_8038FB60_15                    0x8038FB75u /* D_8038FB60 + 0x15 */
#define D_8038FB60_16                    0x8038FB76u /* D_8038FB60 + 0x16 */
#define D_8038FB60_17                    0x8038FB77u /* D_8038FB60 + 0x17 */
#define D_8038FB60_18                    0x8038FB78u /* D_8038FB60 + 0x18 */
#define D_8038FB60_19                    0x8038FB79u /* D_8038FB60 + 0x19 */
#define D_804294A8                       0x804294A8u /* (sdata, by use) */
#define D_804294B0                       0x804294B0u /* (sdata, by use) */
#define D_804294B8                       0x804294B8u /* (sdata, by use) */
#define D_804294BA                       0x804294BAu /* (sdata, by use) */
#define D_804294BC                       0x804294BCu /* (sdata, by use) */
#define D_804294C0                       0x804294C0u /* (sdata, by use) */
#define D_804294C4                       0x804294C4u /* (sdata, by use) */
#define D_80429580                       0x80429580u /* (sdata, by use) */
#define D_80429594                       0x80429594u /* (sdata, by use) */
#define D_80429595                       0x80429595u /* (sdata, by use) */
#define D_80429596                       0x80429596u /* (sdata, by use) */
#define D_80429597                       0x80429597u /* (sdata, by use) */
#define D_80429598                       0x80429598u /* (sdata, by use) */
#define D_80429599                       0x80429599u /* (sdata, by use) */
#define D_8042959A                       0x8042959Au /* (sdata, by use) */
#define D_8042959B                       0x8042959Bu /* (sdata, by use) */
#define D_8042959C                       0x8042959Cu /* (sdata, by use) */
#define D_8042959D                       0x8042959Du /* (sdata, by use) */
#define D_8042959E                       0x8042959Eu /* (sdata, by use) */
#define D_8042A4B8                       0x8042A4B8u /* (sbss, by use) */
#define D_8042A4F0                       0x8042A4F0u /* (sbss, by use) */
#define D_8042A4F8                       0x8042A4F8u /* (sbss, by use) */
#define D_8042A500                       0x8042A500u /* (sbss, by use) */
#define D_8042A508                       0x8042A508u /* (sbss, by use) */
#define D_8042A50C                       0x8042A50Cu /* (sbss, by use) */
#define D_8042A510                       0x8042A510u /* (sbss, by use) */
#define D_8042A514                       0x8042A514u /* (sbss, by use) */
#define D_8042A518                       0x8042A518u /* (sbss, by use) */
#define D_8042A51C                       0x8042A51Cu /* (sbss, by use) */
#define D_8042A520                       0x8042A520u /* (sbss, by use) */
#define D_8042A524                       0x8042A524u /* (sbss, by use) */
#define D_8042A528                       0x8042A528u /* (sbss, by use) */
#define D_8042A52C                       0x8042A52Cu /* (sbss, by use) */
#define D_8042A530                       0x8042A530u /* (sbss, by use) */
#define D_8042A534                       0x8042A534u /* (sbss, by use) */
#define D_8042A538                       0x8042A538u /* (sbss, by use) */
#define D_8042A53C                       0x8042A53Cu /* (sbss, by use) */
#define D_8042A540                       0x8042A540u /* (sbss, by use) */
#define D_8042A544                       0x8042A544u /* (sbss, by use) */
#define D_8042A548                       0x8042A548u /* (sbss, by use) */
#define D_8042A54C                       0x8042A54Cu /* (sbss, by use) */
#define D_8042A550                       0x8042A550u /* (sbss, by use) */
#define D_8042A552                       0x8042A552u /* (sbss, by use) */
#define D_8042A554                       0x8042A554u /* (sbss, by use) */
#define D_8042A556                       0x8042A556u /* (sbss, by use) */
#define D_8042A558                       0x8042A558u /* (sbss, by use) */
#define D_8042A55C                       0x8042A55Cu /* (sbss, by use) */
#define D_8042A560                       0x8042A560u /* (sbss, by use) */
#define D_8042A564                       0x8042A564u /* (sbss, by use) */
#define D_8042A568                       0x8042A568u /* (sbss, by use) */
#define D_8042A56C                       0x8042A56Cu /* (sbss, by use) */
#define D_8042A570                       0x8042A570u /* (sbss, by use) */
#define D_8042A578                       0x8042A578u /* (sbss, by use) */
#define D_8042A57C                       0x8042A57Cu /* (sbss, by use) */
#define D_8042A580                       0x8042A580u /* (sbss, by use) */
#define D_8042A584                       0x8042A584u /* (sbss, by use) */
#define D_8042A588                       0x8042A588u /* (sbss, by use) */
#define D_8042A590                       0x8042A590u /* (sbss, by use) */
#define D_8042A598                       0x8042A598u /* (sbss, by use) */
#define D_8042A59C                       0x8042A59Cu /* (sbss, by use) */
#define D_8042A5A0                       0x8042A5A0u /* (sbss, by use) */
#define D_8042A5A4                       0x8042A5A4u /* (sbss, by use) */
#define D_8042A5A8                       0x8042A5A8u /* (sbss, by use) */
#define D_8042A5AC                       0x8042A5ACu /* (sbss, by use) */
#define D_8042A5B0                       0x8042A5B0u /* (sbss, by use) */
#define D_8042A5B8                       0x8042A5B8u /* (sbss, by use) */
#define D_8042A5BC                       0x8042A5BCu /* (sbss, by use) */
#define D_8042A5C0                       0x8042A5C0u /* (sbss, by use) */
#define D_8042A5C4                       0x8042A5C4u /* (sbss, by use) */
#define D_8042A5C8                       0x8042A5C8u /* (sbss, by use) */
#define D_8042A5CC                       0x8042A5CCu /* (sbss, by use) */
#define D_8042A5D0                       0x8042A5D0u /* (sbss, by use) */
#define D_8042A5D4                       0x8042A5D4u /* (sbss, by use) */
#define D_8042A5D8                       0x8042A5D8u /* (sbss, by use) */
#define D_8042A5DC                       0x8042A5DCu /* (sbss, by use) */
#define D_8042A5E0                       0x8042A5E0u /* (sbss, by use) */
#define D_8042A5E4                       0x8042A5E4u /* (sbss, by use) */
#define D_8042A5E8                       0x8042A5E8u /* (sbss, by use) */
#define D_8042A5EC                       0x8042A5ECu /* (sbss, by use) */
#define D_8042A5F0                       0x8042A5F0u /* (sbss, by use) */
#define D_8042A5F4                       0x8042A5F4u /* (sbss, by use) */
#define D_8042A5F8                       0x8042A5F8u /* (sbss, by use) */
#define D_8042A5FC                       0x8042A5FCu /* (sbss, by use) */
#define D_8042A600                       0x8042A600u /* (sbss, by use) */
#define D_8042A604                       0x8042A604u /* (sbss, by use) */
#define D_8042A608                       0x8042A608u /* (sbss, by use) */
#define D_8042A60C                       0x8042A60Cu /* (sbss, by use) */
#define D_8042A610                       0x8042A610u /* (sbss, by use) */
#define D_8042A614                       0x8042A614u /* (sbss, by use) */
#define D_8042A618                       0x8042A618u /* (sbss, by use) */
#define D_8042A61C                       0x8042A61Cu /* (sbss, by use) */
#define D_8042A620                       0x8042A620u /* (sbss, by use) */
#define D_8042A628                       0x8042A628u /* (sbss, by use) */
#define D_8042A62C                       0x8042A62Cu /* (sbss, by use) */
#define D_8042A630                       0x8042A630u /* (sbss, by use) */
#define D_8042A634                       0x8042A634u /* (sbss, by use) */
#define D_8042A7A8                       0x8042A7A8u /* (sbss, by use) */
#define D_8042A7AC                       0x8042A7ACu /* (sbss, by use) */
#define SAMPLINGRATE                     0x8042A7B0u /* SamplingRate */
#define __DBINTERFACE                    0x8042A7B8u /* __DBInterface */
#define DBVERBOSE                        0x8042A7BCu /* DBVerbose */
#define D_8042A7EC                       0x8042A7ECu /* (sbss, by use) */
#define D_8042A7EE                       0x8042A7EEu /* (sbss, by use) */
#define D_8042A7F0                       0x8042A7F0u /* (sbss, by use) */
#define D_8042A7F8                       0x8042A7F8u /* (sbss, by use) */
#define D_8042A7FC                       0x8042A7FCu /* (sbss, by use) */
#define D_8042A800                       0x8042A800u /* (sbss, by use) */
#define D_8042A808                       0x8042A808u /* (sbss, by use) */
#define D_8042A80C                       0x8042A80Cu /* (sbss, by use) */
#define D_8042A810                       0x8042A810u /* (sbss, by use) */
#define D_8042A814                       0x8042A814u /* (sbss, by use) */
#define D_8042A824                       0x8042A824u /* (sbss, by use) */
#define D_8042A82C                       0x8042A82Cu /* (sbss, by use) */
#define CURRTVMODE                       0x8042A830u /* CurrTvMode */
#define D_8042A840                       0x8042A840u /* (sbss, by use) */
#define D_8042A848                       0x8042A848u /* (sbss, by use) */
#define D_8042A854                       0x8042A854u /* (sbss, by use) */
#define D_8042A860                       0x8042A860u /* (sbss, by use) */
#define D_8042A864                       0x8042A864u /* (sbss, by use) */
#define D_8042A868                       0x8042A868u /* (sbss, by use) */
#define D_8042A86C                       0x8042A86Cu /* (sbss, by use) */
#define D_8042A878                       0x8042A878u /* (sbss, by use) */
#define D_8042A87C                       0x8042A87Cu /* (sbss, by use) */
#define D_8042A880                       0x8042A880u /* (sbss, by use) */
#define D_8042A88C                       0x8042A88Cu /* (sbss, by use) */
#define F_2                              0x8042DF10u /* 2f */
#define F_6_28319                        0x8042DF14u /* 6.28318548f */
#define F_32000                          0x8042DF18u /* 32000f */
#define F_1                              0x8042DF1Cu /* 1f */
#define F_32768                          0x8042DF20u /* 32768f */
#define D_U2F                            0x8042DF28u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define F_0                              0x8042DF30u /* 0f */
#define F_1_DF34                         0x8042DF34u /* 1f */
#define F_32000_DF38                     0x8042DF38u /* 32000f */
#define F_0_DF3C                         0x8042DF3Cu /* 0f */
#define F_1_DF40                         0x8042DF40u /* 1f */
#define F_0_6                            0x8042DF44u /* 0.600000024f */
#define F_M3                             0x8042DF58u /* -3f */
#define D_10                             0x8042DF60u /* 10 (double) */
#define F_0_95                           0x8042DF68u /* 0.949999988f */
#define D_U2F_DF70                       0x8042DF70u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define F_32                             0x8042DFB8u /* 32f */
#define F_0_DFBC                         0x8042DFBCu /* 0f */
#define F_1_DFC0                         0x8042DFC0u /* 1f */
#define F_128                            0x8042DFC4u /* 128f */
#define D_0_0046875                      0x8042DFC8u /* 0.0046874992549419403 (double) */

/* ================================================================== AI
   AI, the audio interface (the DMA callback; AIInit / the DMA itself are rt_audio.c's) */

/* 0x8019F0B0 AIRegisterDMACallback; called from fn_801A1DD0, fn_801B8160, fn_80261B20 */
static void av_AIRegisterDMACallback(GM_CTX) {
    I2_FN(0x8019F0B0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(D_8042A4F0));
    BL(0x8019F0D0u, hle_OSDisableInterrupts);
    gm_set_u32(D_8042A4F0, R(30));
    BL(0x8019F0D8u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x8019F1E0 (by use); called from fn_801748E0 */
static void ai_9f1e0(GM_CTX) {
    R(3) = gm_u32(D_8042A4B8);
}

/* ================================================================== ARC
   ARC, the archives (U8 .arc): handles, paths to entries, directories */

/* 0x8019F660 ARCInitHandle; called from fn_80173CD0, fn_801748E0, fn_8017E270,
 * Attach__Q34nw4r3lyt19ArcResourceAccessorFPvPCc, fn_802B7460 */
static void av_ARCInitHandle(GM_CTX) {
    I2_FN(0x8019F660u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 0);
    R(0) = R(5) + 0xAA560000u;
    if (CMPU(R(0), 0x382Du) != 0) {
        R(3) = D_804294A8;
        R(5) = D_8032E2E0;
        R(4) = 74;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8019F6A4u, hle_OSPanic);
    }
    gm_set_u32(R(31) + 0, R(30));
    R(0) = 0;
    R(3) = 1;
    R(4) = gm_u32(R(30) + 4);
    R(5) = R(30) + R(4);
    gm_set_u32(R(31) + 4, R(5));
    R(4) = gm_u32(R(30) + 12);
    R(4) = R(30) + R(4);
    gm_set_u32(R(31) + 8, R(4));
    R(4) = gm_u32(R(5) + 8);
    gm_set_u32(R(31) + 12, R(4));
    R(4) = (int32_t)R(4) * 12;
    R(4) = R(5) + R(4);
    gm_set_u32(R(31) + 16, R(4));
    R(4) = gm_u32(R(30) + 8);
    gm_set_u32(R(31) + 20, R(4));
    gm_set_u32(R(31) + 24, R(0));
}

/* 0x8019F700 ARCOpen; called from fn_801747A0, fn_801748E0,
 * getFile__Q23EGG7ArchiveFPCcPQ33EGG7Archive8FileInfo */
static void av_ARCOpen(GM_CTX) {
    I2_FN(0x8019F700u);
    NV_R(28, gm_u32(R(3) + 4));
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(29, R(5));
    BL(0x8019F728u, hle_ARCConvertPathToEntrynum);
    if (CMPS(R(3), 0) >= 0) {
        R(3) = (int32_t)R(3) * 12;
        R(0) = gm_u32(R(28) + R(3));
        R(0) = R(0) & 0xFF000000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(29) + 0, R(26));
            R(4) = R(28) + R(3);
            R(3) = 1;
            R(0) = gm_u32(R(4) + 4);
            gm_set_u32(R(29) + 4, R(0));
            R(0) = gm_u32(R(4) + 8);
            gm_set_u32(R(29) + 8, R(0));
        } else {
            R(3) = 0;
        }
    } else {
        NV_R(29, gm_u32(R(26) + 24));
        NV_R(28, gm_u32(R(26) + 4));
        if (CMPS(R(29), 0) != 0) {
            R(0) = (int32_t)R(29) * 12;
            R(7) = gm_u32(R(26) + 16);
            R(3) = R(28) + R(0);
            R(0) = gm_u32(R(28) + R(0));
            R(3) = gm_u32(R(3) + 4);
            R(0) = R(0) & 0xFFFFFFu;
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(7) + R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = (int32_t)R(3) * 12;
                R(3) = R(28) + R(0);
                R(0) = gm_u32(R(28) + R(0));
                R(3) = gm_u32(R(3) + 4);
                R(0) = R(0) & 0xFFFFFFu;
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(31, R(7) + R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = (int32_t)R(3) * 12;
                    R(3) = R(26);
                    R(5) = R(1) + 8;
                    R(6) = 128;
                    R(0) = gm_u32(R(28) + R(4));
                    R(4) = R(28) + R(4);
                    R(4) = gm_u32(R(4) + 4);
                    R(0) = R(0) & 0xFFFFFFu;
                    NV_R(26, R(7) + R(0));
                    BL(0x8019F7C4u, fn_8019FC80);
                    cr_cmp_u(ctx, 0, R(3), 0x80u);
                    R(4) = R(3);
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = R(3) + 1;
                        R(5) = R(1) + 8;
                        R(0) = 47;
                        gm_set_u8(R(5) + R(3), R(0));
                        { uint32_t a_ = R(4); R(6) = 0x80u - a_; ctx->xer_ca = 0x80u >= a_; }
                        R(5) = R(5) + R(4);
                        R(3) = R(6);
                        for (;;) {
                            if (CMPS(R(3), 0) == 0) break;
                            R(0) = gm_u8(R(26) + 0);
                            R(0) = (uint32_t)(int8_t)R(0);
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) break;
                            GM_LOOP();
                            R(0) = gm_u8(R(26) + 0);
                            NV_R(26, R(26) + 1);
                            gm_set_u8(R(5) + 0, R(0));
                            R(5) = R(5) + 1;
                            R(3) = R(3) - 1;
                        }
                        R(0) = R(6) - R(3);
                        R(4) = R(4) + R(0);
                    }
                } else {
                    R(4) = 0;
                }
                if (CMPU(R(4), 0x80u) != 0) {
                    R(5) = R(4) + 1;
                    R(3) = R(1) + 8;
                    R(0) = 47;
                    gm_set_u8(R(3) + R(4), R(0));
                    { uint32_t a_ = R(5); R(6) = 0x80u - a_; ctx->xer_ca = 0x80u >= a_; }
                    R(3) = R(3) + R(5);
                    R(4) = R(6);
                    for (;;) {
                        if (CMPS(R(4), 0) == 0) break;
                        R(0) = gm_u8(R(31) + 0);
                        R(0) = (uint32_t)(int8_t)R(0);
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) break;
                        GM_LOOP();
                        R(0) = gm_u8(R(31) + 0);
                        NV_R(31, R(31) + 1);
                        gm_set_u8(R(3) + 0, R(0));
                        R(3) = R(3) + 1;
                        R(4) = R(4) - 1;
                    }
                    R(0) = R(6) - R(4);
                    R(4) = R(5) + R(0);
                }
            } else {
                R(4) = 0;
            }
            if (CMPU(R(4), 0x80u) != 0) {
                R(5) = R(4) + 1;
                R(3) = R(1) + 8;
                R(0) = 47;
                gm_set_u8(R(3) + R(4), R(0));
                { uint32_t a_ = R(5); R(6) = 0x80u - a_; ctx->xer_ca = 0x80u >= a_; }
                R(3) = R(3) + R(5);
                R(4) = R(6);
                for (;;) {
                    if (CMPS(R(4), 0) == 0) break;
                    R(0) = gm_u8(R(30) + 0);
                    R(0) = (uint32_t)(int8_t)R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                    R(0) = gm_u8(R(30) + 0);
                    NV_R(30, R(30) + 1);
                    gm_set_u8(R(3) + 0, R(0));
                    R(3) = R(3) + 1;
                    R(4) = R(4) - 1;
                }
                R(0) = R(6) - R(4);
                R(4) = R(5) + R(0);
            }
        } else {
            R(4) = 0;
        }
        if (CMPU(R(4), 0x80u) != 0) {
            R(0) = (int32_t)R(29) * 12;
            R(0) = gm_u32(R(28) + R(0));
            R(0) = R(0) & 0xFF000000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(1) + 8;
                R(0) = 0;
                gm_set_u8(R(3) + R(4), R(0));
            } else {
                if (CMPU(R(4), 0x7Fu) != 0) {
                    R(3) = R(1) + 8;
                    R(0) = 47;
                    gm_set_u8(R(3) + R(4), R(0));
                    R(4) = R(4) + 1;
                    R(3) = R(1) + 8;
                    R(0) = 0;
                    gm_set_u8(R(3) + R(4), R(0));
                } else {
                    R(3) = R(1) + 8;
                    R(0) = 0;
                    gm_set_u8(R(3) + R(4), R(0));
                }
            }
        } else {
            R(0) = 0;
            gm_set_u8(R(1) + 135, R(0));
        }
        R(4) = R(27);
        R(3) = D_8032E304;
        R(5) = R(1) + 8;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8019F958u, hle_OSReport);
        R(3) = 0;
    }
    R(11) = R(1) + 160;
}

/* 0x8019F9B0 ARCFastOpen; called from fn_80174240, fn_8017E0C0, fn_802B64E0,
 * getFileFast__Q23EGG7ArchiveFlPQ33EGG7Archive8FileInfo */
static void av_ARCFastOpen(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(6) = gm_u32(R(3) + 4);
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(3) + 12);
        if (CMPU(R(4), R(0)) < 0) {
            R(4) = (int32_t)R(4) * 12;
            R(0) = gm_u32(R(6) + R(4));
            R(0) = R(0) & 0xFF000000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(5) + 0, R(3));
                R(4) = R(6) + R(4);
                R(3) = 1;
                R(0) = gm_u32(R(4) + 4);
                gm_set_u32(R(5) + 4, R(0));
                R(0) = gm_u32(R(4) + 8);
                gm_set_u32(R(5) + 8, R(0));
                return;
            }
        }
    }
    R(3) = 0;
}

/* The entries of the directory (up to entry `end`) from e on whose names aren't the path's next part (path, up to a / or
   the end), passed over with plain host code and the back-edges the loop below makes for them: one an entry, one a
   character compared. -> the first entry it doesn't pass: the one that matches, one whose name begins with a dot, or end.
   dir_only: the part ends in /, files don't count. lower: the C library's table */
static uint32_t arc_skip(GM_CTX, gptr fst, gptr names, gptr path, gptr lower, uint32_t e, uint32_t end, int dir_only) {
#define ARC_LOWER(c) ((c) < 0x80 ? (int32_t)gm_u8(lower + (c)) : (int32_t)(int8_t)(c))
    const uint8_t *p = G(path); int32_t p0 = ARC_LOWER(p[0]);
    while (e < end) {
        uint32_t w = gm_u32(fst + e * 12), polls = 1;
        int dir = (w & 0xFF000000u) != 0;
        if (dir || !dir_only) {
            const uint8_t *s = G(names + (w & 0xFFFFFFu));
            if (s[0] == '.') break;
            uint32_t k = 0; int same;
            if (s[0] && ARC_LOWER(s[0]) != p0) { polls++; same = 0; }
            else for (;; k++) {
                if (!s[k]) { same = p[k] == '/' || p[k] == 0; break; }
                polls++;
                if (ARC_LOWER(s[k]) != ARC_LOWER(p[k])) { same = 0; break; }
            }
            if (same) break;
        }
        GM_LOOPS(polls);
        e = dir ? gm_u32(fst + e * 12 + 8) : e + 1;
    }
    return e;
#undef ARC_LOWER
}

/* 0x8019FA00 ARCConvertPathToEntrynum; called from fn_8017E0C0, ARCOpen, ARCChangeDir, ARCOpenDir,
 * fn_802B64E0, convertPathToEntryID__Q23EGG7ArchiveFPCc */
static void av_ARCConvertPathToEntrynum(GM_CTX) {
    GM_FN(0x8019FA00u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(6) = D_80350E30;
    R(9) = gm_u32(R(3) + 24);
    R(10) = gm_u32(R(3) + 4);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u8(R(4) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(9);
            return;
        }
        if (CMPS(R(0), 47) != 0) {
            if (CMPS(R(0), 46) == 0) {
                R(0) = gm_u8(R(4) + 1);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(0), 46) != 0) {
                    if (CMPS(R(0), 47) == 0) {
                        R(4) = R(4) + 2;
                        GM_LOOP();
                        continue;
                    }
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = R(9);
                        return;
                    }
                } else {
                    R(0) = gm_u8(R(4) + 2);
                    R(0) = (uint32_t)(int8_t)R(0);
                    if (CMPS(R(0), 47) == 0) {
                        R(0) = (int32_t)R(9) * 12;
                        R(4) = R(4) + 3;
                        R(5) = R(10) + R(0);
                        R(9) = gm_u32(R(5) + 4);
                        GM_LOOP();
                        continue;
                    }
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = (int32_t)R(9) * 12;
                        R(3) = R(10) + R(0);
                        R(3) = gm_u32(R(3) + 4);
                        return;
                    }
                }
            }
            R(8) = R(4);
            for (;;) {
                R(0) = gm_u8(R(8) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    break;
                }
                if (CMPS(R(0), 47) == 0) {
                    R(0) = 1;
                    break;
                }
                GM_LOOP();
                R(8) = R(8) + 1;
            }
            R(7) = (int32_t)R(9) * 12;
            R(5) = gm_u32(D_80350E30_38);
            R(8) = R(8) - R(4);
            R(9) = R(9) + 1;
            R(7) = R(10) + R(7);
            R(7) = gm_u32(R(7) + 8);
            R(9) = arc_skip(GM_PASS, R(10), gm_u32(R(3) + 16), R(4), gm_u32(R(5) + 16), R(9), R(7), R(0) == 1);
            for (;;) {
                if (CMPU(R(9), R(7)) >= 0) {
                    R(3) = 0 - 1;
                    return;
                }
                GM_LOOP();
                R(11) = (int32_t)R(9) * 12;
                NV_R(29, R(10) + R(11));
                int out1 = 0;
                for (;;) {
                    NV_R(30, gm_u32(R(29) + 0));
                    R(11) = R(30) & 0xFF000000u;
                    CR0(ctx, R(11));
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(0), 1) == 0) break;
                    }
                    R(12) = gm_u32(R(3) + 16);
                    R(11) = R(30) & 0xFFFFFFu;
                    NV_R(28, R(12) + R(11));
                    R(11) = gm_u8(R(12) + R(11));
                    if (CMPS(R(11), 46) != 0) {
                        out1 = 1;
                        break;
                    }
                    R(11) = gm_u8(R(28) + 1);
                    R(11) = (uint32_t)(int8_t)R(11);
                    CR0(ctx, R(11));
                    if (!CR_BIT(ctx, 2)) {
                        out1 = 1;
                        break;
                    }
                    NV_R(29, R(29) + 12);
                    R(9) = R(9) + 1;
                    GM_LOOP();
                }
                if (out1) {
                    R(12) = R(4);
                    for (;;) {
                        R(11) = gm_u8(R(28) + 0);
                        R(11) = (uint32_t)(int8_t)R(11);
                        CR0(ctx, R(11));
                        if (CR_BIT(ctx, 2)) {
                            R(11) = gm_u8(R(12) + 0);
                            R(11) = (uint32_t)(int8_t)R(11);
                            if (CMPS(R(11), 47) == 0) {
                                R(11) = 1;
                            } else {
                                if (CMPS(R(11), 0) != 0) {
                                    R(11) = 0;
                                } else {
                                    R(11) = 1;
                                }
                            }
                            break;
                        }
                        GM_LOOP();
                        R(11) = gm_u8(R(28) + 0);
                        NV_R(31, 1);
                        NV_R(28, R(28) + 1);
                        NV_R(30, (uint32_t)(int8_t)R(11));
                        if (CMPU(R(30), 0xFFu) <= 0) NV_R(31, 0);
                        if (CMPS(R(31), 0) == 0) {
                            R(11) = gm_u32(R(5) + 16);
                            NV_R(30, gm_u8(R(11) + R(30)));
                        }
                        R(11) = gm_u8(R(12) + 0);
                        NV_R(29, 1);
                        R(12) = R(12) + 1;
                        NV_R(31, (uint32_t)(int8_t)R(11));
                        if (CMPU(R(31), 0xFFu) <= 0) NV_R(29, 0);
                        if (CMPS(R(29), 0) == 0) {
                            R(11) = gm_u32(R(5) + 16);
                            NV_R(31, gm_u8(R(11) + R(31)));
                        }
                        if (CMPS(R(31), (int32_t)R(30)) != 0) {
                            R(11) = 0;
                            break;
                        }
                    }
                    if (CMPS(R(11), 1) == 0) break;
                }
                R(11) = (int32_t)R(9) * 12;
                R(12) = R(10) + R(11);
                R(11) = gm_u32(R(10) + R(11));
                R(11) = R(11) & 0xFF000000u;
                CR0(ctx, R(11));
                if (CR_BIT(ctx, 2)) {
                    R(9) = R(9) + 1;
                } else {
                    R(9) = gm_u32(R(12) + 8);
                }
            }
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(9);
                return;
            }
            R(4) = R(8) + R(4);
            R(4) = R(4) + 1;
            GM_LOOP();
        } else {
            R(9) = 0;
            R(4) = R(4) + 1;
            GM_LOOP();
        }
    }
}

/* 0x8019FE50 ARCGetStartAddrInMem; called from fn_80174240, fn_801747A0, fn_801748E0, fn_8017E0C0,
 * fn_802B64E0, getFile__Q23EGG7ArchiveFPCcPQ33EGG7Archive8FileInfo,
 * getFileFast__Q23EGG7ArchiveFlPQ33EGG7Archive8FileInfo */
static void av_ARCGetStartAddrInMem(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(3) + 4);
    R(3) = gm_u32(R(4) + 0);
    R(3) = R(3) + R(0);
}

/* 0x8019FE70 ARCGetStartOffset; called from getFile__Q23EGG7ArchiveFPCcPQ33EGG7Archive8FileInfo,
 * getFileFast__Q23EGG7ArchiveFlPQ33EGG7Archive8FileInfo */
static void av_ARCGetStartOffset(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
}

/* 0x8019FE80 ARCGetLength; called from fn_80174240, fn_8017E0C0, fn_802B64E0,
 * getFile__Q23EGG7ArchiveFPCcPQ33EGG7Archive8FileInfo, getFileFast__Q23EGG7ArchiveFlPQ33EGG7Archive8FileInfo
 * */
static void av_ARCGetLength(GM_CTX) {
    R(3) = gm_u32(R(3) + 8);
}

/* 0x8019FE90 ARCClose; called from fn_80174240, fn_8017E0C0, fn_802B64E0,
 * getFile__Q23EGG7ArchiveFPCcPQ33EGG7Archive8FileInfo, getFileFast__Q23EGG7ArchiveFlPQ33EGG7Archive8FileInfo
 * */
static void av_ARCClose(GM_CTX) {
    R(3) = 1;
}

/* 0x8019FEA0 ARCChangeDir; called from fn_8017DFE0, fn_8017E0C0, fn_802B6410, fn_802B64E0 */
static void av_ARCChangeDir(GM_CTX) {
    I2_FN(0x8019FEA0u);
    NV_R(31, R(3));
    BL(0x8019FEB8u, hle_ARCConvertPathToEntrynum);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = gm_u32(R(31) + 4);
    if (!CR_BIT(ctx, 0)) {
        R(0) = (int32_t)R(3) * 12;
        R(0) = gm_u32(R(4) + R(0));
        R(0) = R(0) & 0xFF000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(31) + 24, R(3));
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8019FF00 ARCOpenDir; called from fn_8017DFE0, fn_802B6410, fn_802B78F0 */
static void av_ARCOpenDir(GM_CTX) {
    I2_FN(0x8019FF00u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    BL(0x8019FF20u, hle_ARCConvertPathToEntrynum);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = gm_u32(R(30) + 4);
    if (!CR_BIT(ctx, 0)) {
        R(4) = (int32_t)R(3) * 12;
        R(0) = gm_u32(R(5) + R(4));
        R(0) = R(0) & 0xFF000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 4, R(3));
            R(4) = R(5) + R(4);
            R(3) = 1;
            gm_set_u32(R(31) + 0, R(30));
            gm_set_u32(R(31) + 8, R(0));
            R(0) = gm_u32(R(4) + 8);
            gm_set_u32(R(31) + 12, R(0));
            return;
        }
    }
    R(3) = 0;
}

/* 0x8019FF80 ARCReadDir; called from fn_8017DFE0, fn_802B6410, fn_802B78F0 */
static void av_ARCReadDir(GM_CTX) {
    R(7) = gm_u32(R(3) + 8);
    R(9) = gm_u32(R(3) + 0);
    R(0) = (int32_t)R(7) * 12;
    R(8) = gm_u32(R(9) + 4);
    R(6) = R(8) + R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u32(R(3) + 4);
        if (CMPU(R(7), R(0)) <= 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(3) + 12);
        if (CMPU(R(0), R(7)) <= 0) {
            R(3) = 0;
            return;
        }
        gm_set_u32(R(4) + 0, R(9));
        gm_set_u32(R(4) + 4, R(7));
        R(0) = gm_u32(R(6) + 0);
        R(5) = R(0) & 0xFF000000u;
        R(0) = (uint32_t)-(int32_t)R(5);
        R(0) = R(0) |R(5);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u32(R(4) + 8, R(0));
        R(0) = gm_u32(R(6) + 0);
        R(5) = gm_u32(R(9) + 16);
        R(0) = R(0) & 0xFFFFFFu;
        R(5) = R(5) + R(0);
        gm_set_u32(R(4) + 12, R(5));
        R(0) = gm_u8(R(5) + 0);
        if (CMPS(R(0), 46) != 0) break;
        R(0) = gm_u8(R(5) + 1);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) break;
        R(6) = R(6) + 12;
        R(7) = R(7) + 1;
        GM_LOOP();
    }
    R(4) = (int32_t)R(7) * 12;
    R(0) = gm_u32(R(8) + R(4));
    R(0) = R(0) & 0xFF000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(7) + 1;
    } else {
        R(4) = R(8) + R(4);
        R(0) = gm_u32(R(4) + 8);
    }
    gm_set_u32(R(3) + 8, R(0));
    R(3) = 1;
}

/* 0x801A0040 ARCCloseDir; called from fn_8017DFE0, fn_802B6410, fn_802B78F0 */
static void av_ARCCloseDir(GM_CTX) {
    R(3) = 1;
}

/* ================================================================== AX
   AX, the voices and the mixer: the voice parameter blocks, their allocation and priorities, the aux
   callbacks, the frame callback, the profile and the DSP's command list (AXServiceVPBs itself is
   sdk-hot's) */

/* 0x801A0050 (by use); called from fn_801748E0, fn_802D6400 */
static void ax_a0050(GM_CTX) {
    I2_FN(0x801A0050u);
    R(0) = gm_u32(D_8042A4F8);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(D_804294B0);
        BL(0x801A0070u, hle_OSRegisterVersion);
        BL(0x801A0074u, hle_fn_801A0190);
        BL(0x801A0078u, hle_fn_801A2E70);
        BL(0x801A007Cu, hle_fn_801A23F0);
        BL(0x801A0080u, hle_fn_801A05B0);
        BL(0x801A0084u, hle_fn_801A1850);
        R(3) = 0;
        BL(0x801A008Cu, hle_fn_801A1DD0);
        R(0) = 1;
        gm_set_u32(D_8042A4F8, R(0));
    }
}

/* 0x801A00B0 (by use); called from fn_80191050, fn_80192990 */
static void ax_a00b0(GM_CTX) {
    R(3) = gm_u32(D_8042A4F8);
}

/* 0x801A00C0 (by use); called from fn_801A2B10 */
static void ax_a00c0(GM_CTX) {
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_80378C10;
    R(3) = gm_u32(R(4) + R(0));
}

/* 0x801A00E0 (by use); called from fn_801A1940 */
static void ax_a00e0(GM_CTX) {
    I2_FN(0x801A00E0u);
    NV_R(29, gm_u32(D_8042A500));
    if (CMPS(R(29), 0) != 0) {
        R(0) = gm_u32(R(29) + 8);
        gm_set_u32(D_8042A500, R(0));
    }
    NV_R(30, GM_HA(D_80378C10));
    NV_R(31, 0);
    for (;;) {
        if (CMPS(R(29), 0) == 0) return;
        GM_LOOP();
        R(0) = gm_u32(R(29) + 12);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(29) + 16);
            if (CMPS(R(12), 0) != 0) {
                R(3) = R(29);
                ctx->ctr = R(12);
                { ctx->lr = 0x801A013Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(29);
            BL(0x801A0144u, hle_fn_801A0270);
            R(0) = gm_u32(D_80378C10);
            gm_set_u32(R(29) + 0, R(0));
            gm_set_u32(D_80378C10, R(29));
            gm_set_u32(R(29) + 12, R(31));
        }
        NV_R(29, gm_u32(D_8042A500));
        if (CMPS(R(29), 0) == 0) continue;
        R(0) = gm_u32(R(29) + 8);
        gm_set_u32(D_8042A500, R(0));
    }
}

/* 0x801A0190 (by use); called from fn_801A0050 */
static void ax_a0190(GM_CTX) {
    R(3) = 0;
    R(0) = 2;
    gm_set_u32(D_8042A500, R(3));
    R(4) = D_80378C90;
    R(5) = D_80378C10;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(4) + 0, R(3));
        gm_set_u32(R(5) + 0, R(3));
        gm_set_u32(R(4) + 4, R(3));
        gm_set_u32(R(5) + 4, R(3));
        gm_set_u32(R(4) + 8, R(3));
        gm_set_u32(R(5) + 8, R(3));
        gm_set_u32(R(4) + 12, R(3));
        gm_set_u32(R(5) + 12, R(3));
        gm_set_u32(R(4) + 16, R(3));
        gm_set_u32(R(5) + 16, R(3));
        gm_set_u32(R(4) + 20, R(3));
        gm_set_u32(R(5) + 20, R(3));
        gm_set_u32(R(4) + 24, R(3));
        gm_set_u32(R(5) + 24, R(3));
        gm_set_u32(R(4) + 28, R(3));
        gm_set_u32(R(5) + 28, R(3));
        gm_set_u32(R(4) + 32, R(3));
        gm_set_u32(R(5) + 32, R(3));
        gm_set_u32(R(4) + 36, R(3));
        gm_set_u32(R(5) + 36, R(3));
        gm_set_u32(R(4) + 40, R(3));
        gm_set_u32(R(5) + 40, R(3));
        gm_set_u32(R(4) + 44, R(3));
        gm_set_u32(R(5) + 44, R(3));
        gm_set_u32(R(4) + 48, R(3));
        gm_set_u32(R(5) + 48, R(3));
        gm_set_u32(R(4) + 52, R(3));
        gm_set_u32(R(5) + 52, R(3));
        gm_set_u32(R(4) + 56, R(3));
        gm_set_u32(R(5) + 56, R(3));
        gm_set_u32(R(4) + 60, R(3));
        R(4) = R(4) + 64;
        gm_set_u32(R(5) + 60, R(3));
        R(5) = R(5) + 64;
        ctx->ctr--;
        if (ctx->ctr == 0) return;
        GM_LOOP();
    }
}

/* 0x801A0240 (by use); called from fn_801A2EA0 */
static void ax_a0240(GM_CTX) {
    R(5) = GM_HA(D_80378C10);
    R(0) = 0;
    R(4) = gm_u32(D_80378C10);
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(D_80378C10, R(3));
    gm_set_u32(R(3) + 12, R(0));
}

/* 0x801A0270 (by use); called from fn_801A00E0, fn_801A0300, fn_801A0510 */
static void ax_a0270(GM_CTX) {
    R(0) = gm_u32(R(3) + 12);
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = D_80378C10;
    R(4) = D_80378C90;
    R(0) = gm_u32(R(5) + R(6));
    R(7) = gm_u32(R(4) + R(6));
    if (CMPU(R(0), R(7)) != 0) {
        if (CMPU(R(3), R(0)) != 0) {
            if (CMPU(R(3), R(7)) != 0) {
                R(4) = gm_u32(R(3) + 4);
                R(3) = gm_u32(R(3) + 0);
                gm_set_u32(R(4) + 0, R(3));
                gm_set_u32(R(3) + 4, R(4));
            } else {
                R(3) = gm_u32(R(3) + 4);
                R(0) = 0;
                gm_set_u32(R(4) + R(6), R(3));
                gm_set_u32(R(3) + 0, R(0));
            }
        } else {
            R(3) = gm_u32(R(3) + 0);
            R(0) = 0;
            gm_set_u32(R(5) + R(6), R(3));
            gm_set_u32(R(3) + 4, R(0));
        }
    } else {
        R(0) = 0;
        gm_set_u32(R(4) + R(6), R(0));
        gm_set_u32(R(5) + R(6), R(0));
    }
}

/* 0x801A0300 (by use); called from fn_80192C70, fn_80192E60, fn_80193F00, fn_80264CD0, fn_80264F90,
 * fn_80265100 */
static void ax_a0300(GM_CTX) {
    I2_FN(0x801A0300u);
    NV_R(30, R(3));
    BL(0x801A031Cu, hle_OSDisableInterrupts);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x801A0328u, hle_fn_801A0270);
    R(0) = gm_u16(R(30) + 56);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = 1;
        gm_set_u32(R(30) + 32, R(0));
    }
    R(3) = R(30);
    BL(0x801A0344u, hle_fn_801A2E30);
    R(5) = GM_HA(D_80378C10);
    R(0) = 0;
    R(4) = gm_u32(D_80378C10);
    R(3) = R(31);
    gm_set_u32(R(30) + 0, R(4));
    gm_set_u32(D_80378C10, R(30));
    gm_set_u32(R(30) + 12, R(0));
    BL(0x801A0364u, hle_OSRestoreInterrupts);
}

/* 0x801A0380 (by use); called from fn_80192E60, fn_80264CD0 */
static void ax_a0380(GM_CTX) {
    I2_FN(0x801A0380u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    BL(0x801A03A4u, hle_OSDisableInterrupts);
    R(4) = GM_HA(D_80378C10);
    NV_R(31, R(3));
    NV_R(30, gm_u32(D_80378C10));
    if (CMPS(R(30), 0) != 0) {
        R(0) = gm_u32(R(30) + 0);
        gm_set_u32(D_80378C10, R(0));
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = D_80378C10;
        R(0) = R(27) - 1;
        R(4) = D_80378C90;
        R(5) = D_80378C10_4;
        R(3) = 0;
        R(6) = D_80378C90_4;
        ctx->ctr = R(0);
        if (CMPU(R(27), 0x1u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(5) + 0);
                NV_R(30, 0);
                if (CMPS(R(0), 0) != 0) {
                    R(7) = gm_u32(R(6) + 0);
                    if (CMPU(R(0), R(7)) != 0) {
                        if (CMPS(R(7), 0) != 0) {
                            R(4) = gm_u32(R(7) + 4);
                            NV_R(30, R(7));
                            gm_set_u32(R(6) + 0, R(4));
                            gm_set_u32(R(4) + 0, R(3));
                        }
                    } else {
                        gm_set_u32(R(6) + 0, R(3));
                        NV_R(30, R(0));
                        gm_set_u32(R(5) + 0, R(3));
                    }
                }
                if (CMPS(R(30), 0) != 0) {
                    R(0) = gm_u16(R(30) + 56);
                    if (CMPU(R(0), 0x1u) == 0) {
                        R(0) = 1;
                        gm_set_u32(R(30) + 32, R(0));
                    }
                    R(12) = gm_u32(R(30) + 16);
                    if (CMPS(R(12), 0) != 0) {
                        R(3) = R(30);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x801A0470u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    break;
                }
                R(5) = R(5) + 4;
                R(6) = R(6) + 4;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(5) = rotl32(R(27), 2) & 0xFFFFFFFCu;
        R(4) = D_80378C10;
        R(0) = 0;
        R(3) = gm_u32(R(4) + R(5));
        gm_set_u32(R(30) + 0, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 4, R(0));
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(4) + R(5), R(30));
            R(3) = D_80378C90;
            gm_set_u32(R(3) + R(5), R(30));
        } else {
            R(3) = gm_u32(R(4) + R(5));
            gm_set_u32(R(3) + 4, R(30));
            gm_set_u32(R(4) + R(5), R(30));
        }
        gm_set_u32(R(30) + 12, R(27));
        R(3) = R(30);
        gm_set_u32(R(30) + 16, R(28));
        gm_set_u32(R(30) + 20, R(29));
        BL(0x801A04E0u, hle_fn_801A2E30);
    }
    R(3) = R(31);
    BL(0x801A04E8u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 32;
    R(3) = R(30);
}

/* 0x801A0510 (by use); called from fn_802627C0 */
static void ax_a0510(GM_CTX) {
    I2_FN(0x801A0510u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x801A0534u, hle_OSDisableInterrupts);
    NV_R(31, R(3));
    R(3) = R(29);
    BL(0x801A0540u, hle_fn_801A0270);
    R(5) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = D_80378C10;
    R(0) = 0;
    R(3) = gm_u32(R(4) + R(5));
    gm_set_u32(R(29) + 0, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(29) + 4, R(0));
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(4) + R(5), R(29));
        R(3) = D_80378C90;
        gm_set_u32(R(3) + R(5), R(29));
    } else {
        R(3) = gm_u32(R(4) + R(5));
        gm_set_u32(R(3) + 4, R(29));
        gm_set_u32(R(4) + R(5), R(29));
    }
    gm_set_u32(R(29) + 12, R(30));
    R(3) = R(31);
    BL(0x801A0590u, hle_OSRestoreInterrupts);
}

/* 0x801A05B0 (by use); called from fn_801A0050 */
static void ax_a05b0(GM_CTX) {
    I2_FN(0x801A05B0u);
    R(5) = 0;
    R(6) = D_80378D20;
    R(0) = 32;
    R(4) = 1;
    R(3) = 2;
    gm_set_u32(D_8042A540, R(5));
    R(7) = D_80378D20;
    R(8) = D_80379F20;
    gm_set_u32(D_8042A53C, R(5));
    R(6) = D_8037B120;
    gm_set_u32(D_8042A538, R(5));
    gm_set_u32(D_8042A534, R(5));
    gm_set_u32(D_8042A530, R(5));
    gm_set_u32(D_8042A52C, R(5));
    gm_set_u32(D_8042A510, R(5));
    gm_set_u32(D_8042A50C, R(4));
    gm_set_u32(D_8042A508, R(3));
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(7) + 0, R(5));
        gm_set_u32(R(8) + 0, R(5));
        gm_set_u32(R(6) + 0, R(5));
        gm_set_u32(R(7) + 4, R(5));
        gm_set_u32(R(8) + 4, R(5));
        gm_set_u32(R(6) + 4, R(5));
        gm_set_u32(R(7) + 8, R(5));
        gm_set_u32(R(8) + 8, R(5));
        gm_set_u32(R(6) + 8, R(5));
        gm_set_u32(R(7) + 12, R(5));
        gm_set_u32(R(8) + 12, R(5));
        gm_set_u32(R(6) + 12, R(5));
        gm_set_u32(R(7) + 16, R(5));
        gm_set_u32(R(8) + 16, R(5));
        gm_set_u32(R(6) + 16, R(5));
        gm_set_u32(R(7) + 20, R(5));
        gm_set_u32(R(8) + 20, R(5));
        gm_set_u32(R(6) + 20, R(5));
        gm_set_u32(R(7) + 24, R(5));
        gm_set_u32(R(8) + 24, R(5));
        gm_set_u32(R(6) + 24, R(5));
        gm_set_u32(R(7) + 28, R(5));
        gm_set_u32(R(8) + 28, R(5));
        gm_set_u32(R(6) + 28, R(5));
        gm_set_u32(R(7) + 32, R(5));
        R(7) = R(7) + 36;
        gm_set_u32(R(8) + 32, R(5));
        R(8) = R(8) + 36;
        gm_set_u32(R(6) + 32, R(5));
        R(6) = R(6) + 36;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = D_8042A54C;
    R(4) = 0;
    R(5) = 3;
    BL(0x801A0694u, hle_memset);
    R(3) = D_8042A548;
    R(4) = 0;
    R(5) = 3;
    BL(0x801A06A4u, hle_memset);
    R(3) = D_8042A544;
    R(4) = 0;
    R(5) = 3;
    BL(0x801A06B4u, hle_memset);
}

/* 0x801A06D0 (by use); called from fn_801A0E90 */
static void ax_a06d0(GM_CTX) {
    R(0) = gm_u32(D_8042A540);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 0, R(0));
    } else {
        R(0) = gm_u32(D_8042A510);
        R(4) = D_80378D20;
        R(0) = (int32_t)R(0) * 1536;
        R(0) = R(4) + R(0);
        gm_set_u32(R(3) + 0, R(0));
    }
}

/* 0x801A0710 (by use); called from fn_801A0E90 */
static void ax_a0710(GM_CTX) {
    R(0) = gm_u32(D_8042A50C);
    R(4) = D_80378D20;
    R(0) = (int32_t)R(0) * 1536;
    R(0) = R(4) + R(0);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x801A07B0 (by use); called from fn_801A0E90 */
static void ax_a07b0(GM_CTX) {
    R(0) = gm_u32(D_8042A53C);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 0, R(0));
    } else {
        R(0) = gm_u32(D_8042A510);
        R(4) = D_80379F20;
        R(0) = (int32_t)R(0) * 1536;
        R(0) = R(4) + R(0);
        gm_set_u32(R(3) + 0, R(0));
    }
}

/* 0x801A07F0 (by use); called from fn_801A0E90 */
static void ax_a07f0(GM_CTX) {
    R(0) = gm_u32(D_8042A50C);
    R(4) = D_80379F20;
    R(0) = (int32_t)R(0) * 1536;
    R(0) = R(4) + R(0);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x801A0890 (by use); called from fn_801A0E90 */
static void ax_a0890(GM_CTX) {
    R(0) = gm_u32(D_8042A538);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 0, R(0));
    } else {
        R(0) = gm_u32(D_8042A510);
        R(4) = D_8037B120;
        R(0) = (int32_t)R(0) * 1152;
        R(0) = R(4) + R(0);
        gm_set_u32(R(3) + 0, R(0));
    }
}

/* 0x801A08D0 (by use); called from fn_801A0E90 */
static void ax_a08d0(GM_CTX) {
    R(0) = gm_u32(D_8042A50C);
    R(4) = D_8037B120;
    R(0) = (int32_t)R(0) * 1152;
    R(0) = R(4) + R(0);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x801A08F0 (by use); called from fn_801A1940 */
static void ax_a08f0(GM_CTX) {
    I2_FN(0x801A08F0u);
    NV_R(31, D_80378D20);
    R(8) = D_80378D20;
    R(3) = D_80379F20;
    R(9) = gm_u32(D_8042A510);
    R(7) = gm_u32(D_8042A50C);
    R(5) = (int32_t)R(9) * 1536;
    R(0) = gm_u32(D_8042A540);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(4) = (int32_t)R(7) * 1536;
    R(0) = R(8) + R(5);
    gm_set_u32(D_8042A528, R(0));
    R(0) = R(3) + R(5);
    gm_set_u32(D_8042A520, R(0));
    R(5) = R(3) + R(4);
    R(6) = R(8) + R(4);
    R(3) = (int32_t)R(9) * 1152;
    R(4) = D_8037B120;
    gm_set_u32(D_8042A524, R(6));
    R(0) = (int32_t)R(7) * 1152;
    gm_set_u32(D_8042A51C, R(5));
    R(3) = R(4) + R(3);
    gm_set_u32(D_8042A518, R(3));
    R(0) = R(4) + R(0);
    gm_set_u32(D_8042A514, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_8042A508);
        NV_R(30, D_8042A54C);
        R(0) = gm_u8(R(30) + R(3));
        if (CMPS(R(0), 0) != 0) {
            R(0) = (int32_t)R(3) * 1536;
            R(4) = 0;
            R(5) = 1536;
            NV_R(29, R(8) + R(0));
            R(3) = R(29);
            BL(0x801A0A48u, hle_memset);
            R(3) = R(29);
            R(4) = 1536;
            BL(0x801A0A54u, hle_DCFlushRange);
            R(0) = gm_u32(D_8042A508);
            R(3) = 0;
            gm_set_u8(R(30) + R(0), R(3));
        }
    } else {
        R(0) = gm_u32(D_8042A568);
        if (CMPU(R(0), 0x2u) != 0) {
            R(0) = gm_u32(D_8042A508);
            R(4) = 1152;
            R(0) = (int32_t)R(0) * 1536;
            R(3) = R(8) + R(0);
            gm_set_u32(R(1) + 48, R(3));
            R(5) = R(3) + 384;
            R(0) = R(3) + 768;
            gm_set_u32(R(1) + 52, R(5));
            gm_set_u32(R(1) + 56, R(0));
            BL(0x801A09F8u, hle_DCInvalidateRange);
            R(12) = gm_u32(D_8042A540);
            R(3) = R(1) + 48;
            R(4) = gm_u32(D_8042A534);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A0A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(1) + 48);
            R(4) = 1152;
            BL(0x801A0A18u, hle_DCFlushRangeNoSync);
        } else {
            R(0) = gm_u32(D_8042A508);
            R(4) = 1536;
            R(0) = (int32_t)R(0) * 1536;
            R(3) = R(8) + R(0);
            gm_set_u32(R(1) + 64, R(3));
            R(6) = R(3) + 384;
            R(5) = R(3) + 768;
            R(0) = R(3) + 1152;
            gm_set_u32(R(1) + 68, R(6));
            gm_set_u32(R(1) + 72, R(5));
            gm_set_u32(R(1) + 76, R(0));
            BL(0x801A09ACu, hle_DCInvalidateRange);
            R(12) = gm_u32(D_8042A540);
            R(3) = R(1) + 64;
            R(4) = gm_u32(D_8042A534);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A09C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(1) + 64);
            R(4) = 1536;
            BL(0x801A09CCu, hle_DCFlushRangeNoSync);
        }
    }
    R(0) = gm_u32(D_8042A53C);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(D_8042A508);
        NV_R(30, D_8042A548);
        R(0) = gm_u8(R(30) + R(3));
        if (CMPS(R(0), 0) != 0) {
            R(3) = (int32_t)R(3) * 1536;
            R(0) = D_80379F20;
            R(4) = 0;
            R(5) = 1536;
            NV_R(29, R(0) + R(3));
            R(3) = R(29);
            BL(0x801A0B50u, hle_memset);
            R(3) = R(29);
            R(4) = 1536;
            BL(0x801A0B5Cu, hle_DCFlushRange);
            R(0) = gm_u32(D_8042A508);
            R(3) = 0;
            gm_set_u8(R(30) + R(0), R(3));
        }
    } else {
        R(0) = gm_u32(D_8042A568);
        if (CMPU(R(0), 0x2u) != 0) {
            R(3) = gm_u32(D_8042A508);
            R(0) = D_80379F20;
            R(4) = 1152;
            R(3) = (int32_t)R(3) * 1536;
            R(3) = R(0) + R(3);
            gm_set_u32(R(1) + 20, R(3));
            R(5) = R(3) + 384;
            R(0) = R(3) + 768;
            gm_set_u32(R(1) + 24, R(5));
            gm_set_u32(R(1) + 28, R(0));
            BL(0x801A0AFCu, hle_DCInvalidateRange);
            R(12) = gm_u32(D_8042A53C);
            R(3) = R(1) + 20;
            R(4) = gm_u32(D_8042A530);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A0B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(1) + 20);
            R(4) = 1152;
            BL(0x801A0B1Cu, hle_DCFlushRangeNoSync);
        } else {
            R(3) = gm_u32(D_8042A508);
            R(0) = D_80379F20;
            R(4) = 1536;
            R(3) = (int32_t)R(3) * 1536;
            R(3) = R(0) + R(3);
            gm_set_u32(R(1) + 32, R(3));
            R(6) = R(3) + 384;
            R(5) = R(3) + 768;
            R(0) = R(3) + 1152;
            gm_set_u32(R(1) + 36, R(6));
            gm_set_u32(R(1) + 40, R(5));
            gm_set_u32(R(1) + 44, R(0));
            BL(0x801A0AACu, hle_DCInvalidateRange);
            R(12) = gm_u32(D_8042A53C);
            R(3) = R(1) + 32;
            R(4) = gm_u32(D_8042A530);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A0AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(1) + 32);
            R(4) = 1536;
            BL(0x801A0ACCu, hle_DCFlushRangeNoSync);
        }
    }
    R(0) = gm_u32(D_8042A538);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int go1 = 0;
    if (CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        R(0) = gm_u32(D_8042A568);
        if (CMPU(R(0), 0x2u) == 0) {
            go1 = 1;
        } else {
            R(3) = gm_u32(D_8042A508);
            R(0) = D_8037B120;
            R(4) = 1152;
            R(3) = (int32_t)R(3) * 1152;
            R(3) = R(0) + R(3);
            gm_set_u32(R(1) + 8, R(3));
            R(5) = R(3) + 384;
            R(0) = R(3) + 768;
            gm_set_u32(R(1) + 12, R(5));
            gm_set_u32(R(1) + 16, R(0));
            BL(0x801A0BACu, hle_DCInvalidateRange);
            R(12) = gm_u32(D_8042A538);
            R(3) = R(1) + 8;
            R(4) = gm_u32(D_8042A52C);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A0BC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(1) + 8);
            R(4) = 1152;
            BL(0x801A0BCCu, hle_DCFlushRangeNoSync);
        }
    }
    if (go1) {
        R(0) = gm_u32(D_8042A538);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(D_8042A508);
            NV_R(30, D_8042A544);
            R(0) = gm_u8(R(30) + R(3));
            if (CMPS(R(0), 0) != 0) {
                R(3) = (int32_t)R(3) * 1152;
                R(0) = D_8037B120;
                R(4) = 0;
                R(5) = 1152;
                NV_R(29, R(0) + R(3));
                R(3) = R(29);
                BL(0x801A0C0Cu, hle_memset);
                R(3) = R(29);
                R(4) = 1152;
                BL(0x801A0C18u, hle_DCFlushRange);
                R(0) = gm_u32(D_8042A508);
                R(3) = 0;
                gm_set_u8(R(30) + R(0), R(3));
            }
        }
    }
    R(3) = 0xAAAB0000u;
    R(5) = gm_u32(D_8042A510);
    R(0) = R(3) - 21845;
    R(3) = gm_u32(D_8042A508);
    R(4) = gm_u32(D_8042A50C);
    R(7) = R(5) + 1;
    R(3) = R(3) + 1;
    R(5) = R(4) + 1;
    R(6) = ((uint64_t)R(0) * R(7)) >> 32;
    R(4) = ((uint64_t)R(0) * R(5)) >> 32;
    R(6) = rotl32(R(6), 31) & 0x7FFFFFFFu;
    R(0) = ((uint64_t)R(0) * R(3)) >> 32;
    R(4) = rotl32(R(4), 31) & 0x7FFFFFFFu;
    R(6) = (int32_t)R(6) * 3;
    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
    R(4) = (int32_t)R(4) * 3;
    R(6) = R(7) - R(6);
    gm_set_u32(D_8042A510, R(6));
    R(0) = (int32_t)R(0) * 3;
    R(4) = R(5) - R(4);
    gm_set_u32(D_8042A50C, R(4));
    R(0) = R(3) - R(0);
    gm_set_u32(D_8042A508, R(0));
}

/* 0x801A0CA0 (by use); called from fn_80175F70, fn_80176610, fn_801769B0, fn_80260950, fn_802612F0,
 * fn_80261640 */
static void ax_a0ca0(GM_CTX) {
    I2_FN(0x801A0CA0u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x801A0CC0u, hle_OSDisableInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    gm_set_u32(D_8042A540, R(31));
    NV_R(31, R(3));
    gm_set_u32(D_8042A534, R(30));
    if (CR_BIT(ctx, 2)) {
        R(3) = D_8042A54C;
        R(4) = 1;
        R(5) = 3;
        BL(0x801A0CE4u, hle_memset);
    }
    R(3) = R(31);
    BL(0x801A0CECu, hle_OSRestoreInterrupts);
}

/* 0x801A0D10 (by use); called from fn_80260950, fn_802612F0, fn_80261640 */
static void ax_a0d10(GM_CTX) {
    I2_FN(0x801A0D10u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x801A0D30u, hle_OSDisableInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    gm_set_u32(D_8042A53C, R(31));
    NV_R(31, R(3));
    gm_set_u32(D_8042A530, R(30));
    if (CR_BIT(ctx, 2)) {
        R(3) = D_8042A548;
        R(4) = 1;
        R(5) = 3;
        BL(0x801A0D54u, hle_memset);
    }
    R(3) = R(31);
    BL(0x801A0D5Cu, hle_OSRestoreInterrupts);
}

/* 0x801A0D80 (by use); called from fn_80260950, fn_802612F0, fn_80261640 */
static void ax_a0d80(GM_CTX) {
    I2_FN(0x801A0D80u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x801A0DA0u, hle_OSDisableInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    gm_set_u32(D_8042A538, R(31));
    NV_R(31, R(3));
    gm_set_u32(D_8042A52C, R(30));
    if (CR_BIT(ctx, 2)) {
        R(3) = D_8042A544;
        R(4) = 1;
        R(5) = 3;
        BL(0x801A0DC4u, hle_memset);
    }
    R(3) = R(31);
    BL(0x801A0DCCu, hle_OSRestoreInterrupts);
}

/* 0x801A0DF0 AXFXGetHooks; called from fn_80176610, fn_80260950 */
static void av_AXFXGetHooks(GM_CTX) {
    R(0) = gm_u32(D_8042A540);
    gm_set_u32(R(3) + 0, R(0));
    R(0) = gm_u32(D_8042A534);
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x801A0E10 (by use); called from fn_80260950 */
static void ax_a0e10(GM_CTX) {
    R(0) = gm_u32(D_8042A53C);
    gm_set_u32(R(3) + 0, R(0));
    R(0) = gm_u32(D_8042A530);
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x801A0E30 (by use); called from fn_80260950 */
static void ax_a0e30(GM_CTX) {
    R(0) = gm_u32(D_8042A538);
    gm_set_u32(R(3) + 0, R(0));
    R(0) = gm_u32(D_8042A52C);
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x801A0E50 (by use); called from fn_801A2B10 */
static void ax_a0e50(GM_CTX) {
    R(3) = gm_u32(D_8042A564);
}

/* 0x801A0E60 (by use); called from fn_801A1940 */
static void ax_a0e60(GM_CTX) {
    R(5) = gm_u32(D_8042A570);
    R(4) = D_8037BEA0;
    R(3) = R(5) + 1;
    R(5) = rotl32(R(5), 7) & 0xFFFFFF80u;
    R(0) = rotl32(R(3), 7) & 0x80u;
    R(3) = R(3) & 0x1u;
    gm_set_u32(D_8042A570, R(3));
    R(0) = R(4) + R(0);
    gm_set_u32(D_8042A56C, R(0));
    R(3) = R(4) + R(5);
}

/* 0x801A0E90 (by use); called from fn_801A1940, fn_801A1DD0 */
static void ax_a0e90(GM_CTX) {
    I2_FN(0x801A0E90u);
    R(0) = 7811;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    gm_set_u32(D_8042A564, R(0));
    NV_R(31, gm_u32(D_8042A56C));
    BL(0x801A0EC8u, hle_fn_801A2180);
    gm_set_u32(R(1) + 8, R(3));
    R(0) = 0;
    R(3) = gm_u32(D_8042A56C);
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(0) = gm_u32(R(1) + 8);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(0) = gm_u32(R(1) + 8);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    gm_set_u16(R(3) + 0, R(0));
    R(5) = gm_u32(D_8042A568);
    R(4) = gm_u32(D_8042A56C);
    R(3) = gm_u32(D_8042A564);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(4) = R(4) + 2;
    gm_set_u32(D_8042A56C, R(4));
    R(0) = R(3) + 4126;
    gm_set_u32(D_8042A564, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u16(R(4) + 0, R(0));
        R(0) = rotl32(R(28), 16) & 0xFFFFu;
        R(3) = gm_u32(D_8042A56C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(0));
        R(3) = gm_u32(D_8042A56C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(28));
        R(4) = gm_u32(D_8042A56C);
        R(3) = gm_u32(D_8042A564);
        R(5) = R(4) + 2;
        gm_set_u32(D_8042A56C, R(5));
        R(0) = R(3) + 733;
        gm_set_u32(D_8042A564, R(0));
    } else {
        if (CMPU(R(5), 0x1u) == 0) {
            R(0) = 2;
            gm_set_u16(R(4) + 0, R(0));
            R(0) = rotl32(R(28), 16) & 0xFFFFu;
            R(3) = gm_u32(D_8042A56C);
            R(3) = R(3) + 2;
            gm_set_u32(D_8042A56C, R(3));
            gm_set_u16(R(3) + 0, R(0));
            R(3) = gm_u32(D_8042A56C);
            R(3) = R(3) + 2;
            gm_set_u32(D_8042A56C, R(3));
            gm_set_u16(R(3) + 0, R(28));
            R(4) = gm_u32(D_8042A56C);
            R(3) = gm_u32(D_8042A564);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            R(0) = R(3) + 829;
            gm_set_u32(D_8042A564, R(0));
        } else {
            if (CMPU(R(5), 0x2u) == 0) {
                R(0) = 3;
                gm_set_u16(R(4) + 0, R(0));
                R(0) = rotl32(R(28), 16) & 0xFFFFu;
                R(3) = gm_u32(D_8042A56C);
                R(3) = R(3) + 2;
                gm_set_u32(D_8042A56C, R(3));
                gm_set_u16(R(3) + 0, R(0));
                R(3) = gm_u32(D_8042A56C);
                R(3) = R(3) + 2;
                gm_set_u32(D_8042A56C, R(3));
                gm_set_u16(R(3) + 0, R(28));
                R(4) = gm_u32(D_8042A56C);
                R(3) = gm_u32(D_8042A564);
                R(5) = R(4) + 2;
                gm_set_u32(D_8042A56C, R(5));
                R(0) = R(3) + 925;
                gm_set_u32(D_8042A564, R(0));
            }
        }
    }
    BL(0x801A1014u, hle_fn_801A2E20);
    gm_set_u32(R(1) + 8, R(3));
    R(0) = 4;
    R(3) = gm_u32(D_8042A56C);
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(0) = gm_u32(R(1) + 8);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(0) = gm_u32(R(1) + 8);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    gm_set_u16(R(3) + 0, R(0));
    R(0) = gm_u32(D_8042A568);
    R(3) = gm_u32(D_8042A56C);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    R(5) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(1) + 8;
        BL(0x801A1394u, hle_fn_801A06D0);
        R(0) = gm_u32(R(1) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(D_8042A56C);
            R(0) = 5;
            R(3) = R(1) + 8;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u16(D_8042A554);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A1400u, hle_fn_801A0710);
            R(0) = gm_u32(R(1) + 8);
            R(3) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(3) + 0, R(0));
            R(3) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(3) + 2;
            gm_set_u32(D_8042A56C, R(3));
            gm_set_u16(R(3) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(3) = gm_u32(D_8042A564);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            R(0) = R(3) + 2235;
            gm_set_u32(D_8042A564, R(0));
        }
        R(3) = R(1) + 8;
        BL(0x801A1444u, hle_fn_801A07B0);
        R(0) = gm_u32(R(1) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(D_8042A56C);
            R(0) = 6;
            R(3) = R(1) + 8;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u16(D_8042A552);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A14B0u, hle_fn_801A07F0);
            R(0) = gm_u32(R(1) + 8);
            R(3) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(3) + 0, R(0));
            R(3) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(3) + 2;
            gm_set_u32(D_8042A56C, R(3));
            gm_set_u16(R(3) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(3) = gm_u32(D_8042A564);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            R(0) = R(3) + 2235;
            gm_set_u32(D_8042A564, R(0));
        }
        R(3) = R(1) + 8;
        BL(0x801A14F4u, hle_fn_801A0890);
        R(0) = gm_u32(R(1) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(D_8042A56C);
            R(0) = 7;
            R(3) = R(1) + 8;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u16(D_8042A550);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A1560u, hle_fn_801A08D0);
            R(0) = gm_u32(R(1) + 8);
            R(3) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(3) + 0, R(0));
            R(3) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(3) + 2;
            gm_set_u32(D_8042A56C, R(3));
            gm_set_u16(R(3) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(3) = gm_u32(D_8042A564);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            R(0) = R(3) + 2235;
            gm_set_u32(D_8042A564, R(0));
        }
    } else {
        R(3) = R(1) + 8;
        BL(0x801A1070u, hle_fn_801A06D0);
        R(0) = gm_u32(R(1) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(D_8042A56C);
            R(0) = 8;
            R(3) = R(1) + 8;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u16(D_8042A554);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A10DCu, fn_801A0730);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(1) + 8;
            R(4) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A1114u, hle_fn_801A0710);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(1) + 8;
            R(4) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A114Cu, fn_801A0750);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(1) + 8;
            R(4) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A1184u, fn_801A0770);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(1) + 8;
            R(4) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A11BCu, fn_801A0790);
            R(0) = gm_u32(R(1) + 8);
            R(3) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(3) + 0, R(0));
            R(3) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(3) + 2;
            gm_set_u32(D_8042A56C, R(3));
            gm_set_u16(R(3) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(3) = gm_u32(D_8042A564);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            R(0) = R(3) + 3036;
            gm_set_u32(D_8042A564, R(0));
        }
        R(3) = R(1) + 8;
        BL(0x801A1200u, hle_fn_801A07B0);
        R(0) = gm_u32(R(1) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(D_8042A56C);
            R(0) = 9;
            R(3) = R(1) + 8;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u16(D_8042A552);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A126Cu, fn_801A0810);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(1) + 8;
            R(4) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A12A4u, hle_fn_801A07F0);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(1) + 8;
            R(4) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A12DCu, fn_801A0830);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(1) + 8;
            R(4) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A1314u, fn_801A0850);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(1) + 8;
            R(4) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(4) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(4));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            BL(0x801A134Cu, fn_801A0870);
            R(0) = gm_u32(R(1) + 8);
            R(3) = gm_u32(D_8042A56C);
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(3) + 0, R(0));
            R(3) = gm_u32(D_8042A56C);
            R(0) = gm_u32(R(1) + 8);
            R(3) = R(3) + 2;
            gm_set_u32(D_8042A56C, R(3));
            gm_set_u16(R(3) + 0, R(0));
            R(4) = gm_u32(D_8042A56C);
            R(3) = gm_u32(D_8042A564);
            R(5) = R(4) + 2;
            gm_set_u32(D_8042A56C, R(5));
            R(0) = R(3) + 3036;
            gm_set_u32(D_8042A564, R(0));
        }
    }
    R(0) = gm_u32(D_8042A560);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(D_8042A56C);
        R(0) = 10;
        R(3) = 0x10000u;
        gm_set_u16(R(4) + 0, R(0));
        R(0) = R(3) - 32768;
        R(3) = gm_u32(D_8042A56C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(0));
        R(3) = gm_u32(D_8042A56C);
        R(0) = gm_u16(D_8042A558);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(0));
        R(3) = gm_u32(D_8042A56C);
        R(0) = gm_u32(D_8042A55C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        R(0) = rotl32(R(0), 16) & 0xFFFFu;
        gm_set_u16(R(3) + 0, R(0));
        R(3) = gm_u32(D_8042A56C);
        R(0) = gm_u32(D_8042A55C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(0));
        R(4) = gm_u32(D_8042A56C);
        R(3) = gm_u32(D_8042A564);
        R(5) = R(4) + 2;
        gm_set_u32(D_8042A56C, R(5));
        R(0) = R(3) + 1850;
        gm_set_u32(D_8042A564, R(0));
    }
    R(3) = gm_u32(D_8042A56C);
    R(0) = 13;
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = gm_u32(R(30) + 0);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = gm_u32(R(30) + 0);
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = gm_u32(R(30) + 4);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = gm_u32(R(30) + 4);
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = gm_u32(R(30) + 8);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = gm_u32(R(30) + 8);
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = gm_u32(R(30) + 12);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    gm_set_u16(R(3) + 0, R(0));
    R(3) = gm_u32(D_8042A56C);
    R(3) = R(3) + 2;
    gm_set_u32(D_8042A56C, R(3));
    R(0) = gm_u32(R(30) + 12);
    gm_set_u16(R(3) + 0, R(0));
    R(0) = gm_u32(D_8042A568);
    R(4) = gm_u32(D_8042A56C);
    R(3) = gm_u32(D_8042A564);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    R(4) = R(4) + 2;
    gm_set_u32(D_8042A56C, R(4));
    R(0) = R(3) + 409;
    gm_set_u32(D_8042A564, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 11;
        gm_set_u16(R(4) + 0, R(0));
        R(3) = rotl32(R(28), 16) & 0xFFFFu;
        R(5) = gm_u32(D_8042A56C);
        R(0) = rotl32(R(29), 16) & 0xFFFFu;
        R(4) = gm_u16(D_8042A556);
        R(5) = R(5) + 2;
        gm_set_u32(D_8042A56C, R(5));
        gm_set_u16(R(5) + 0, R(4));
        R(4) = gm_u32(D_8042A56C);
        R(4) = R(4) + 2;
        gm_set_u32(D_8042A56C, R(4));
        gm_set_u16(R(4) + 0, R(3));
        R(3) = gm_u32(D_8042A56C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(28));
        R(3) = gm_u32(D_8042A56C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(0));
        R(3) = gm_u32(D_8042A56C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(29));
        R(4) = gm_u32(D_8042A56C);
        R(3) = gm_u32(D_8042A564);
        R(5) = R(4) + 2;
        gm_set_u32(D_8042A56C, R(5));
        R(0) = R(3) + 1172;
        gm_set_u32(D_8042A564, R(0));
    } else {
        R(0) = 12;
        gm_set_u16(R(4) + 0, R(0));
        R(3) = rotl32(R(28), 16) & 0xFFFFu;
        R(5) = gm_u32(D_8042A56C);
        R(0) = rotl32(R(29), 16) & 0xFFFFu;
        R(4) = gm_u16(D_8042A556);
        R(5) = R(5) + 2;
        gm_set_u32(D_8042A56C, R(5));
        gm_set_u16(R(5) + 0, R(4));
        R(4) = gm_u32(D_8042A56C);
        R(4) = R(4) + 2;
        gm_set_u32(D_8042A56C, R(4));
        gm_set_u16(R(4) + 0, R(3));
        R(3) = gm_u32(D_8042A56C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(28));
        R(3) = gm_u32(D_8042A56C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(0));
        R(3) = gm_u32(D_8042A56C);
        R(3) = R(3) + 2;
        gm_set_u32(D_8042A56C, R(3));
        gm_set_u16(R(3) + 0, R(29));
        R(4) = gm_u32(D_8042A56C);
        R(3) = gm_u32(D_8042A564);
        R(5) = R(4) + 2;
        gm_set_u32(D_8042A56C, R(5));
        R(0) = R(3) + 1195;
        gm_set_u32(D_8042A564, R(0));
    }
    R(0) = 14;
    gm_set_u16(R(5) + 0, R(0));
    R(3) = R(31);
    R(4) = 128;
    R(5) = gm_u32(D_8042A56C);
    R(6) = gm_u32(D_8042A564);
    R(5) = R(5) + 2;
    gm_set_u32(D_8042A56C, R(5));
    R(0) = R(6) + 30;
    gm_set_u32(D_8042A564, R(0));
    BL(0x801A182Cu, hle_DCFlushRange);
}

/* 0x801A1850 (by use); called from fn_801A0050 */
static void ax_a1850(GM_CTX) {
    R(7) = 0;
    R(3) = 0x10000u;
    R(0) = R(3) - 32768;
    R(6) = D_8037BEA0;
    R(4) = D_8032E440;
    R(5) = 1;
    R(3) = 10;
    gm_set_u32(D_8042A568, R(7));
    gm_set_u32(D_8042A570, R(7));
    gm_set_u32(D_8042A56C, R(6));
    gm_set_u32(D_8042A560, R(5));
    gm_set_u32(D_8042A55C, R(4));
    gm_set_u16(D_8042A558, R(3));
    gm_set_u16(D_8042A556, R(0));
    gm_set_u16(D_8042A554, R(0));
    gm_set_u16(D_8042A552, R(0));
    gm_set_u16(D_8042A550, R(0));
}

/* 0x801A18C0 (by use); called from fn_80176610 */
static void ax_a18c0(GM_CTX) {
    R(3) = gm_u16(D_8042A554);
}

/* 0x801A18D0 (by use); called from fn_80176610 */
static void ax_a18d0(GM_CTX) {
    R(3) = gm_u16(D_8042A552);
}

/* 0x801A18E0 (by use); called from fn_80176610 */
static void ax_a18e0(GM_CTX) {
    R(3) = gm_u16(D_8042A550);
}

/* 0x801A18F0 (by use); called from fn_80260AF0 */
static void ax_a18f0(GM_CTX) {
    if (CMPU(R(3), 0x8000u) > 0) {
        R(3) = 0x10000u;
        R(3) = R(3) - 32768;
    }
    gm_set_u16(D_8042A556, R(3));
}

/* 0x801A1910 (by use); called from fn_80175F70, fn_80176610, fn_801769B0, fn_80260AF0, fn_802612F0 */
static void ax_a1910(GM_CTX) {
    gm_set_u16(D_8042A554, R(3));
}

/* 0x801A1920 (by use); called from fn_80175F70, fn_80176610, fn_801769B0, fn_80260AF0, fn_802612F0 */
static void ax_a1920(GM_CTX) {
    gm_set_u16(D_8042A552, R(3));
}

/* 0x801A1930 (by use); called from fn_80175F70, fn_80176610, fn_801769B0, fn_80260AF0, fn_802612F0 */
static void ax_a1930(GM_CTX) {
    gm_set_u16(D_8042A550, R(3));
}

/* 0x801A1940 (by use); called from fn_801A1BA0, fn_801A1C60 */
static void ax_a1940(GM_CTX) {
    I2_FN(0x801A1940u);
    NV_R(31, D_8037BFA0);
    BL(0x801A1964u, hle_OSGetTime);
    R(5) = D_8037BFA0;
    gm_set_u32(D_8037BFA0, R(3));
    gm_set_u32(R(5) + 4, R(4));
    BL(0x801A1974u, hle___ARGetInterruptStatus);
    R(3) = rotl32(R(3), 30) & 0x3FFFFFFFu;
    R(0) = gm_u32(D_8042A588);
    { uint32_t a_ = R(3); R(3) = 0x60u - a_; ctx->xer_ca = 0x60u >= a_; }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    NV_R(30, (int32_t)R(3) * 3797);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 24400;
        BL(0x801A19A0u, hle_fn_801A2B10);
    } else {
        R(3) = 0;
        BL(0x801A1994u, hle_fn_801A2B10);
    }
    BL(0x801A19A4u, hle_fn_801A2270);
    BL(0x801A19A8u, hle_fn_801A0E60);
    R(4) = 0xBABE0000u;
    NV_R(29, R(3));
    R(3) = R(4) + 128;
    BL(0x801A19B8u, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801A19BCu, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = R(29);
    BL(0x801A19CCu, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801A19D0u, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    BL(0x801A19DCu, hle_fn_801A00E0);
    BL(0x801A19E0u, hle_OSGetTime);
    NV_R(29, D_8037BFA0);
    gm_set_u32(R(29) + 12, R(4));
    gm_set_u32(R(29) + 8, R(3));
    BL(0x801A19F0u, hle_fn_801A08F0);
    BL(0x801A19F4u, hle_OSGetTime);
    gm_set_u32(R(29) + 20, R(4));
    gm_set_u32(R(29) + 16, R(3));
    BL(0x801A1A00u, hle_OSGetTime);
    R(12) = gm_u32(D_8042A5A4);
    gm_set_u32(R(29) + 28, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    gm_set_u32(R(29) + 24, R(3));
    if (!CR_BIT(ctx, 2)) {
        ctx->ctr = R(12);
        { ctx->lr = 0x801A1A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    BL(0x801A1A20u, hle_OSGetTime);
    R(7) = gm_u32(D_8042A580);
    R(8) = D_8037BFA0;
    R(0) = gm_u32(D_8042A584);
    R(5) = D_8037BFE0;
    R(6) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    R(7) = R(7) + 18;
    R(6) = R(5) + R(6);
    gm_set_u32(R(8) + 36, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
    R(5) = R(6) + 360;
    R(4) = R(6) + 720;
    R(0) = R(6) + 1080;
    gm_set_u32(R(8) + 32, R(3));
    gm_set_u32(R(1) + 8, R(6));
    gm_set_u32(R(1) + 12, R(5));
    gm_set_u32(R(1) + 16, R(4));
    gm_set_u32(R(1) + 20, R(0));
    if (!CR_BIT(ctx, 0)) R(7) = 0;
    R(4) = gm_u32(D_8042A57C);
    R(3) = gm_u32(D_8042A580);
    if (CMPS(R(4), (int32_t)R(3)) >= 0) {
        R(0) = R(3) + 18;
        if (CMPS(R(4), (int32_t)R(0)) < 0) gm_set_u32(D_8042A57C, R(7));
    }
    R(0) = gm_u32(D_8042A5B0);
    NV_R(29, D_8037C880);
    gm_set_u32(D_8042A580, R(7));
    R(3) = D_8037BFE0_5A0;
    R(0) = (int32_t)R(0) * 384;
    R(5) = R(1) + 8;
    R(4) = R(29) + R(0);
    BL(0x801A1AACu, hle_fn_801A0E90);
    R(0) = gm_u32(D_8042A588);
    R(3) = gm_u32(D_8042A5B0);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(0) = R(3) + 1;
    gm_set_u32(D_8042A5B0, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(D_8042A5B0);
        R(4) = 384;
        R(0) = R(0) & 0x1u;
        gm_set_u32(D_8042A5B0, R(0));
        R(0) = gm_u32(D_8042A5B0);
        R(0) = (int32_t)R(0) * 384;
        R(3) = R(29) + R(0);
        BL(0x801A1B08u, hle_AIInitDMA);
    } else {
        R(3) = 0xAAAB0000u;
        R(4) = gm_u32(D_8042A5B0);
        R(0) = R(3) - 21845;
        R(0) = ((uint64_t)R(0) * R(4)) >> 32;
        R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
        R(0) = (int32_t)R(0) * 3;
        R(0) = R(4) - R(0);
        gm_set_u32(D_8042A5B0, R(0));
    }
    BL(0x801A1B0Cu, hle_OSGetTime);
    NV_R(29, D_8037BFA0);
    gm_set_u32(R(29) + 44, R(4));
    gm_set_u32(R(29) + 40, R(3));
    BL(0x801A1B1Cu, hle_fn_801A25B0);
    gm_set_u32(R(29) + 48, R(3));
    BL(0x801A1B24u, hle_fn_801A3370);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 7;
        ctx->ctr = R(0);
        for (;;) {
            R(0) = gm_u8(R(29) + 0);
            gm_set_u8(R(3) + 0, R(0));
            R(0) = gm_u8(R(29) + 1);
            gm_set_u8(R(3) + 1, R(0));
            R(0) = gm_u8(R(29) + 2);
            gm_set_u8(R(3) + 2, R(0));
            R(0) = gm_u8(R(29) + 3);
            gm_set_u8(R(3) + 3, R(0));
            R(0) = gm_u8(R(29) + 4);
            gm_set_u8(R(3) + 4, R(0));
            R(0) = gm_u8(R(29) + 5);
            gm_set_u8(R(3) + 5, R(0));
            R(0) = gm_u8(R(29) + 6);
            gm_set_u8(R(3) + 6, R(0));
            R(0) = gm_u8(R(29) + 7);
            NV_R(29, R(29) + 8);
            gm_set_u8(R(3) + 7, R(0));
            R(3) = R(3) + 8;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                R(3) = R(30);
                return;
            }
            GM_LOOP();
        }
    }
    R(3) = R(30);
}

/* 0x801A1BA0 (by use); its address taken by fn_801A1DD0 */
static void ax_a1ba0(GM_CTX) {
    I2_FN(0x801A1BA0u);
    R(0) = gm_u32(D_8042A59C);
    if (CMPS(R(0), 1) != 0) {
        R(0) = gm_u32(D_8042A5A8);
        if (CMPU(R(0), 0x1u) != 0) {
            R(0) = 2;
            gm_set_u32(D_8042A5A8, R(0));
            R(3) = D_8037CD00;
            BL(0x801A1BE8u, hle_fn_801D5880);
        } else {
            R(0) = 0;
            gm_set_u32(D_8042A5A8, R(0));
            BL(0x801A1BD0u, hle_fn_801A1940);
        }
        R(0) = gm_u32(D_8042A588);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u32(D_8042A5AC);
            R(3) = D_8037C880;
            R(4) = 384;
            R(0) = (int32_t)R(0) * 384;
            R(3) = R(3) + R(0);
            BL(0x801A1C10u, hle_AIInitDMA);
            R(4) = gm_u32(D_8042A5AC);
            R(3) = 0xAAAB0000u;
            R(3) = R(3) - 21845;
            R(0) = gm_u32(D_8042A5B0);
            R(4) = R(4) + 1;
            R(3) = ((uint64_t)R(3) * R(4)) >> 32;
            R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
            R(3) = (int32_t)R(3) * 3;
            R(4) = R(4) - R(3);
            if (CMPU(R(4), R(0)) != 0) gm_set_u32(D_8042A5AC, R(4));
        }
    }
}

/* 0x801A1C50 (by use); its address taken by fn_801A1CE0 */
static void ax_a1c50(GM_CTX) {
    R(0) = 1;
    gm_set_u32(D_8042A5A0, R(0));
}

/* 0x801A1C60 (by use); its address taken by fn_801A1CE0 */
static void ax_a1c60(GM_CTX) {
    I2_FN(0x801A1C60u);
    R(0) = gm_u32(D_8042A5A8);
    if (CMPU(R(0), 0x2u) != 0) {
        R(0) = 1;
        gm_set_u32(D_8042A5A8, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(D_8042A5A8, R(0));
        BL(0x801A1C84u, hle_fn_801A1940);
        R(12) = gm_u32(D_8042A578);
        if (CMPS(R(12), 0) != 0) {
            ctx->ctr = R(12);
            { ctx->lr = 0x801A1C98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x801A1CE0 (by use); called from fn_801A1DD0 */
static void ax_a1ce0(GM_CTX) {
    I2_FN(0x801A1CE0u);
    NV_R(31, D_8037CD00);
    R(12) = 0;
    NV_R(30, D_8032F400);
    R(11) = D_8037CD60;
    R(3) = gm_u16(D_804294BC);
    R(7) = FN_801A1C50;
    R(8) = gm_u16(D_804294B8);
    R(6) = FN_801A1C60;
    R(0) = gm_u16(D_804294BA);
    R(5) = FN_801A1CC0;
    gm_set_u32(D_8037CD00_4, R(12));
    R(4) = FN_801A1CD0;
    R(10) = 64;
    R(9) = 3282;
    gm_set_u32(D_8042A5A0, R(12));
    gm_set_u32(D_8037CD00_10, R(3));
    R(3) = D_8042A590;
    gm_set_u32(D_8037CD00_C, R(30));
    gm_set_u32(D_8037CD00_14, R(12));
    gm_set_u32(D_8037CD00_18, R(11));
    gm_set_u32(D_8037CD00_1C, R(10));
    gm_set_u32(D_8037CD00_20, R(9));
    gm_set_u16(D_8037CD00_24, R(8));
    gm_set_u16(D_8037CD00_26, R(0));
    gm_set_u32(D_8037CD00_28, R(7));
    gm_set_u32(D_8037CD00_2C, R(6));
    gm_set_u32(D_8037CD00_30, R(5));
    gm_set_u32(D_8037CD00_34, R(4));
    gm_set_u32(D_8042A59C, R(12));
    BL(0x801A1D88u, hle_OSInitThreadQueue);
    BL(0x801A1D8Cu, hle_fn_801D5800);
    if (CMPS(R(3), 0) == 0) BL(0x801A1D98u, hle_DSPInit);
    R(3) = D_8037CD00;
    BL(0x801A1DA4u, hle_fn_801D5810);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u32(D_8042A5A0);
        if (CMPS(R(0), 0) != 0) return;
        GM_LOOP();
    }
}

/* 0x801A1DD0 (by use); called from fn_801A0050 */
static void ax_a1dd0(GM_CTX) {
    I2_FN(0x801A1DD0u);
    R(4) = 0;
    R(0) = 32;
    NV_R(31, D_8037BFA0);
    gm_set_u32(D_8042A5B0, R(4));
    R(5) = D_8037C880;
    gm_set_u32(D_8042A5AC, R(4));
    gm_set_u32(D_8042A588, R(3));
    gm_set_u32(D_8042A598, R(4));
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(5) + 0, R(4));
        gm_set_u32(R(5) + 4, R(4));
        gm_set_u32(R(5) + 8, R(4));
        gm_set_u32(R(5) + 12, R(4));
        gm_set_u32(R(5) + 16, R(4));
        gm_set_u32(R(5) + 20, R(4));
        gm_set_u32(R(5) + 24, R(4));
        gm_set_u32(R(5) + 28, R(4));
        gm_set_u32(R(5) + 32, R(4));
        R(5) = R(5) + 36;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = D_8037C880;
    R(4) = 1152;
    BL(0x801A1E40u, hle_DCFlushRange);
    R(0) = 24;
    R(4) = D_8037BFE0_5A0;
    R(3) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(4) + 0, R(3));
        gm_set_u32(R(4) + 4, R(3));
        gm_set_u32(R(4) + 8, R(3));
        gm_set_u32(R(4) + 12, R(3));
        gm_set_u32(R(4) + 16, R(3));
        gm_set_u32(R(4) + 20, R(3));
        gm_set_u32(R(4) + 24, R(3));
        gm_set_u32(R(4) + 28, R(3));
        R(4) = R(4) + 32;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = D_8037BFE0_5A0;
    R(4) = 768;
    BL(0x801A1E84u, hle_DCFlushRange);
    R(0) = 36;
    R(4) = D_8037BFE0;
    R(3) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(4) + 0, R(3));
        gm_set_u32(R(4) + 4, R(3));
        gm_set_u32(R(4) + 8, R(3));
        gm_set_u32(R(4) + 12, R(3));
        gm_set_u32(R(4) + 16, R(3));
        gm_set_u32(R(4) + 20, R(3));
        gm_set_u32(R(4) + 24, R(3));
        gm_set_u32(R(4) + 28, R(3));
        gm_set_u32(R(4) + 32, R(3));
        gm_set_u32(R(4) + 36, R(3));
        R(4) = R(4) + 40;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = D_8037BFE0;
    R(4) = 1440;
    BL(0x801A1ED0u, hle_DCFlushRange);
    BL(0x801A1ED4u, hle_fn_801A1CE0);
    R(3) = FN_801A1BA0;
    BL(0x801A1EE0u, hle_AIRegisterDMACallback);
    R(0) = gm_u32(D_8042A588);
    R(7) = D_8037BFE0;
    R(4) = 18;
    R(3) = 180;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(6) = R(7) + 360;
    R(5) = R(7) + 720;
    R(0) = R(7) + 1080;
    gm_set_u32(R(1) + 8, R(7));
    gm_set_u32(R(1) + 12, R(6));
    gm_set_u32(R(1) + 16, R(5));
    gm_set_u32(R(1) + 20, R(0));
    gm_set_u32(D_8042A57C, R(4));
    gm_set_u32(D_8042A580, R(4));
    gm_set_u32(D_8042A584, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = D_8037C880;
        R(3) = D_8037BFE0_5A0;
        R(4) = R(4) + 384;
        R(5) = R(1) + 8;
        BL(0x801A1F4Cu, hle_fn_801A0E90);
    } else {
        R(4) = D_8037C880;
        R(3) = D_8037BFE0_5A0;
        R(4) = R(4) + 768;
        R(5) = R(1) + 8;
        BL(0x801A1F34u, hle_fn_801A0E90);
    }
    R(0) = gm_u32(D_8042A588);
    R(4) = 1;
    R(3) = 0;
    gm_set_u32(D_8042A5A8, R(4));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u32(D_8042A5A4, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_8042A5B0);
        R(0) = D_8037C880;
        R(4) = 384;
        R(3) = (int32_t)R(3) * 384;
        R(3) = R(0) + R(3);
        BL(0x801A1FA8u, hle_AIInitDMA);
    } else {
        R(3) = gm_u32(D_8042A5AC);
        R(0) = D_8037C880;
        R(4) = 384;
        R(3) = (int32_t)R(3) * 384;
        R(3) = R(0) + R(3);
        BL(0x801A1F80u, hle_AIInitDMA);
        R(3) = gm_u32(D_8042A5AC);
        R(0) = R(3) + 1;
        gm_set_u32(D_8042A5AC, R(0));
    }
    BL(0x801A1FACu, hle_AIStartDMA);
    R(0) = 0;
    gm_set_u32(D_8042A578, R(0));
}

/* 0x801A1FD0 (by use); called from fn_801748E0, fn_80260950 */
static void ax_a1fd0(GM_CTX) {
    I2_FN(0x801A1FD0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(D_8042A5A4));
    BL(0x801A1FF0u, hle_OSDisableInterrupts);
    gm_set_u32(D_8042A5A4, R(30));
    BL(0x801A1FF8u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801A2020 (by use); called from fn_80270C20 */
static void ax_a2020(GM_CTX) {
    R(3) = gm_u32(D_8042A580);
    { uint32_t a_ = R(3); R(3) = a_ + 0xFFFFFFDCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(D_8042A584);
        R(3) = R(3) + R(0);
    }
    R(0) = gm_u32(D_8042A57C);
    R(3) = R(3) - R(0);
    CR0(ctx, R(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(D_8042A584);
        R(3) = R(3) + R(0);
    }
}

/* 0x801A2050 (by use); called from fn_80270C20 */
static void ax_a2050(GM_CTX) {
    I2_FN(0x801A2050u);
    R(6) = gm_u32(D_8042A580);
    { uint32_t a_ = R(6); R(31) = a_ + 0xFFFFFFDCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(D_8042A584);
        NV_R(31, R(31) + R(0));
    }
    R(0) = gm_u32(D_8042A57C);
    NV_R(31, R(31) - R(0));
    CR0(ctx, R(31));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(D_8042A584);
        NV_R(31, R(31) + R(0));
    }
    if (CMPS(R(5), (int32_t)R(31)) <= 0) NV_R(31, R(5));
    R(0) = (int32_t)R(3) * 360;
    R(7) = gm_u32(D_8042A57C);
    R(5) = D_8037BFE0;
    R(5) = R(5) + R(0);
    ctx->ctr = R(31);
    if (CMPS(R(31), 0) > 0) {
        for (;;) {
            R(6) = rotl32(R(7), 1) & 0xFFFFFFFEu;
            R(7) = R(7) + 1;
            R(0) = (uint32_t)(int16_t)gm_u16(R(6) + R(5));
            gm_set_u16(R(4) + 0, R(0));
            R(4) = R(4) + 2;
            R(0) = gm_u32(D_8042A584);
            if (CMPS(R(7), (int32_t)R(0)) >= 0) R(7) = 0;
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    R(5) = (int32_t)R(3) * 360;
    R(0) = gm_u32(D_8042A584);
    R(4) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = D_8037BFE0;
    R(3) = R(3) + R(5);
    BL(0x801A20FCu, hle_DCInvalidateRange);
    R(3) = R(31);
}

/* 0x801A2120 (by use); called from fn_80270C20 */
static void ax_a2120(GM_CTX) {
    R(4) = gm_u32(D_8042A580);
    { uint32_t a_ = R(4); R(4) = a_ + 0xFFFFFFDCu; ctx->xer_ca = R(4) < a_; }
    CR0(ctx, R(4));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(D_8042A584);
        R(4) = R(4) + R(0);
    }
    R(0) = gm_u32(D_8042A57C);
    R(4) = R(4) - R(0);
    CR0(ctx, R(4));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(D_8042A584);
        R(4) = R(4) + R(0);
    }
    if (CMPS(R(3), (int32_t)R(4)) > 0) R(3) = R(4);
    R(0) = gm_u32(D_8042A57C);
    R(4) = gm_u32(D_8042A584);
    R(0) = R(0) + R(3);
    gm_set_u32(D_8042A57C, R(0));
    if (CMPS(R(0), (int32_t)R(4)) >= 0) {
        R(0) = R(0) - R(4);
        gm_set_u32(D_8042A57C, R(0));
    }
}

/* 0x801A2180 (by use); called from fn_801A0E90 */
static void ax_a2180(GM_CTX) {
    R(3) = D_8037CDA0;
}

/* 0x801A2190 (by use); called from fn_801A2270 */
static void ax_a2190(GM_CTX) {
    R(6) = 0x2AAB0000u;
    R(7) = gm_u32(R(3) + 0);
    R(0) = R(6) - 21845;
    R(0) = ((int64_t)(int32_t)R(0) * (int32_t)R(7)) >> 32;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
    R(6) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(0) + R(6);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 0, R(0));
        gm_set_u32(R(4) + 0, R(0));
        gm_set_u16(R(5) + 0, R(0));
    } else {
        if (CMPS(R(0), 20) > 0) R(0) = 20;
        if (CMPS(R(0), -20) < 0) R(0) = 0 - 20;
        gm_set_u32(R(4) + 0, R(7));
        R(6) = (int32_t)R(0) * 96;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(4) = gm_u32(R(3) + 0);
        R(4) = R(4) - R(6);
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u16(R(5) + 0, R(0));
    }
}

/* 0x801A2200 (by use); called from fn_801A2270 */
static void ax_a2200(GM_CTX) {
    R(6) = 0x38E40000u;
    R(7) = gm_u32(R(3) + 0);
    R(0) = R(6) - 29127;
    R(0) = ((int64_t)(int32_t)R(0) * (int32_t)R(7)) >> 32;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
    R(6) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(0) + R(6);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 0, R(0));
        gm_set_u32(R(4) + 0, R(0));
        gm_set_u16(R(5) + 0, R(0));
    } else {
        if (CMPS(R(0), 20) > 0) R(0) = 20;
        if (CMPS(R(0), -20) < 0) R(0) = 0 - 20;
        gm_set_u32(R(4) + 0, R(7));
        R(6) = (int32_t)R(0) * 18;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(4) = gm_u32(R(3) + 0);
        R(4) = R(4) - R(6);
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u16(R(5) + 0, R(0));
    }
}

/* 0x801A2270 (by use); called from fn_801A1940 */
static void ax_a2270(GM_CTX) {
    I2_FN(0x801A2270u);
    R(3) = D_8042A604;
    R(4) = D_8037CDA0;
    R(5) = R(4) + 4;
    BL(0x801A2294u, hle_fn_801A2190);
    NV_R(31, D_8037CDA0);
    R(3) = D_8042A600;
    R(4) = D_8037CDA0_6;
    R(5) = D_8037CDA0_A;
    BL(0x801A22A8u, hle_fn_801A2190);
    R(4) = D_8037CDA0_C;
    R(5) = D_8037CDA0_10;
    R(3) = D_8042A5FC;
    BL(0x801A22B8u, hle_fn_801A2190);
    R(4) = D_8037CDA0_12;
    R(5) = D_8037CDA0_16;
    R(3) = D_8042A5F8;
    BL(0x801A22C8u, hle_fn_801A2190);
    R(4) = D_8037CDA0_18;
    R(5) = D_8037CDA0_1C;
    R(3) = D_8042A5F4;
    BL(0x801A22D8u, hle_fn_801A2190);
    R(4) = D_8037CDA0_1E;
    R(5) = D_8037CDA0_22;
    R(3) = D_8042A5F0;
    BL(0x801A22E8u, hle_fn_801A2190);
    R(4) = D_8037CDA0_24;
    R(5) = D_8037CDA0_28;
    R(3) = D_8042A5EC;
    BL(0x801A22F8u, hle_fn_801A2190);
    R(4) = D_8037CDA0_2A;
    R(5) = D_8037CDA0_2E;
    R(3) = D_8042A5E8;
    BL(0x801A2308u, hle_fn_801A2190);
    R(4) = D_8037CDA0_30;
    R(5) = D_8037CDA0_34;
    R(3) = D_8042A5E4;
    BL(0x801A2318u, hle_fn_801A2190);
    R(4) = D_8037CDA0_36;
    R(5) = D_8037CDA0_3A;
    R(3) = D_8042A5E0;
    BL(0x801A2328u, hle_fn_801A2190);
    R(4) = D_8037CDA0_3C;
    R(5) = D_8037CDA0_40;
    R(3) = D_8042A5DC;
    BL(0x801A2338u, hle_fn_801A2190);
    R(4) = D_8037CDA0_42;
    R(5) = D_8037CDA0_46;
    R(3) = D_8042A5D8;
    BL(0x801A2348u, hle_fn_801A2190);
    R(4) = D_8037CDA0_48;
    R(5) = D_8037CDA0_4C;
    R(3) = D_8042A5D4;
    BL(0x801A2358u, hle_fn_801A2200);
    R(4) = D_8037CDA0_54;
    R(5) = D_8037CDA0_58;
    R(3) = D_8042A5D0;
    BL(0x801A2368u, hle_fn_801A2200);
    R(4) = D_8037CDA0_60;
    R(5) = D_8037CDA0_64;
    R(3) = D_8042A5CC;
    BL(0x801A2378u, hle_fn_801A2200);
    R(4) = D_8037CDA0_6C;
    R(5) = D_8037CDA0_70;
    R(3) = D_8042A5C8;
    BL(0x801A2388u, hle_fn_801A2200);
    R(4) = D_8037CDA0_4E;
    R(5) = D_8037CDA0_52;
    R(3) = D_8042A5C4;
    BL(0x801A2398u, hle_fn_801A2200);
    R(4) = D_8037CDA0_5A;
    R(5) = D_8037CDA0_5E;
    R(3) = D_8042A5C0;
    BL(0x801A23A8u, hle_fn_801A2200);
    R(4) = D_8037CDA0_66;
    R(5) = D_8037CDA0_6A;
    R(3) = D_8042A5BC;
    BL(0x801A23B8u, hle_fn_801A2200);
    R(4) = D_8037CDA0_72;
    R(5) = D_8037CDA0_76;
    R(3) = D_8042A5B8;
    BL(0x801A23C8u, hle_fn_801A2200);
    R(3) = R(31);
    R(4) = 120;
    BL(0x801A23D4u, hle_DCFlushRange);
}

/* 0x801A23F0 (by use); called from fn_801A0050 */
static void ax_a23f0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(D_8042A5B8, R(0));
    gm_set_u32(D_8042A5BC, R(0));
    gm_set_u32(D_8042A5C0, R(0));
    gm_set_u32(D_8042A5C4, R(0));
    gm_set_u32(D_8042A5C8, R(0));
    gm_set_u32(D_8042A5CC, R(0));
    gm_set_u32(D_8042A5D0, R(0));
    gm_set_u32(D_8042A5D4, R(0));
    gm_set_u32(D_8042A5D8, R(0));
    gm_set_u32(D_8042A5DC, R(0));
    gm_set_u32(D_8042A5E0, R(0));
    gm_set_u32(D_8042A5E4, R(0));
    gm_set_u32(D_8042A5E8, R(0));
    gm_set_u32(D_8042A5EC, R(0));
    gm_set_u32(D_8042A5F0, R(0));
    gm_set_u32(D_8042A5F4, R(0));
    gm_set_u32(D_8042A5F8, R(0));
    gm_set_u32(D_8042A5FC, R(0));
    gm_set_u32(D_8042A600, R(0));
    gm_set_u32(D_8042A604, R(0));
}

/* 0x801A2450 (by use); called from fn_801A2B10 */
static void ax_a2450(GM_CTX) {
    GM_FN(0x801A2450u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(4) = gm_u32(D_8042A604);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 82);
    R(6) = gm_u32(D_8042A5F8);
    R(0) = R(4) + R(0);
    gm_set_u32(D_8042A604, R(0));
    R(5) = gm_u32(D_8042A5EC);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 84);
    R(4) = gm_u32(D_8042A5E0);
    R(0) = R(6) + R(0);
    gm_set_u32(D_8042A5F8, R(0));
    R(8) = gm_u32(D_8042A600);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 86);
    R(7) = gm_u32(D_8042A5F4);
    R(0) = R(5) + R(0);
    gm_set_u32(D_8042A5EC, R(0));
    R(6) = gm_u32(D_8042A5E8);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 88);
    R(5) = gm_u32(D_8042A5DC);
    R(0) = R(4) + R(0);
    gm_set_u32(D_8042A5E0, R(0));
    R(4) = gm_u32(D_8042A5FC);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 90);
    NV_R(30, gm_u32(D_8042A5F0));
    R(0) = R(8) + R(0);
    gm_set_u32(D_8042A600, R(0));
    NV_R(31, gm_u32(D_8042A5E4));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 92);
    R(12) = gm_u32(D_8042A5D8);
    R(0) = R(7) + R(0);
    gm_set_u32(D_8042A5F4, R(0));
    R(11) = gm_u32(D_8042A5D4);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 94);
    R(10) = gm_u32(D_8042A5D0);
    R(0) = R(6) + R(0);
    gm_set_u32(D_8042A5E8, R(0));
    R(9) = gm_u32(D_8042A5CC);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 96);
    R(8) = gm_u32(D_8042A5C8);
    R(0) = R(5) + R(0);
    gm_set_u32(D_8042A5DC, R(0));
    R(7) = gm_u32(D_8042A5C4);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 98);
    R(6) = gm_u32(D_8042A5C0);
    R(0) = R(4) + R(0);
    gm_set_u32(D_8042A5FC, R(0));
    R(5) = gm_u32(D_8042A5BC);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 100);
    R(4) = gm_u32(D_8042A5B8);
    R(0) = R(30) + R(0);
    gm_set_u32(D_8042A5F0, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 102);
    R(0) = R(31) + R(0);
    gm_set_u32(D_8042A5E4, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 104);
    R(0) = R(12) + R(0);
    gm_set_u32(D_8042A5D8, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 250);
    R(0) = R(11) + R(0);
    gm_set_u32(D_8042A5D4, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 252);
    R(0) = R(10) + R(0);
    gm_set_u32(D_8042A5D0, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 254);
    R(0) = R(9) + R(0);
    gm_set_u32(D_8042A5CC, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(0) = R(8) + R(0);
    gm_set_u32(D_8042A5C8, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = R(7) + R(0);
    gm_set_u32(D_8042A5C4, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(0) = R(6) + R(0);
    gm_set_u32(D_8042A5C0, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 262);
    R(0) = R(5) + R(0);
    gm_set_u32(D_8042A5BC, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 264);
    R(0) = R(4) + R(0);
    gm_set_u32(D_8042A5B8, R(0));
}

/* 0x801A25B0 (by use); called from fn_801A1940 */
static void ax_a25b0(GM_CTX) {
    R(3) = gm_u32(D_8042A618);
}

/* 0x801A25C0 (by use); called from fn_801A2B10 */
static void ax_a25c0(GM_CTX) {
    I2_FN(0x801A25C0u);
    NV_R(30, R(3) + 40);
    NV_R(28, R(3));
    R(5) = gm_u32(D_8042A618);
    R(4) = gm_u32(D_8042A608);
    R(0) = R(5) + 1;
    gm_set_u32(D_8042A618, R(0));
    R(0) = gm_u32(R(3) + 24);
    NV_R(29, gm_u32(R(3) + 28));
    R(0) = (int32_t)R(0) * 320;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(31, R(4) + R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(29) & 0x80000000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(29) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(30) + 8);
                gm_set_u16(R(31) + 8, R(0));
                R(0) = gm_u16(R(30) + 10);
                gm_set_u16(R(31) + 10, R(0));
            }
            R(0) = R(29) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 12);
                gm_set_u32(R(31) + 12, R(0));
            }
            R(0) = R(29) & 0x4u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(31) + 16);
                gm_set_u16(R(30) + 16, R(0));
            } else {
                R(0) = gm_u16(R(30) + 16);
                gm_set_u16(R(31) + 16, R(0));
            }
            R(0) = R(29) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(30) + 18);
                gm_set_u16(R(31) + 18, R(0));
            }
            R(0) = R(29) & 0x10u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 20;
                R(4) = R(30) + 20;
                R(5) = 48;
                BL(0x801A26B8u, hle_memcpy);
            }
            R(0) = R(29) & 0x40u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(29) & 0x20u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u16(R(30) + 68);
                    R(0) = 0;
                    gm_set_u16(R(31) + 68, R(3));
                    R(3) = gm_u16(R(30) + 70);
                    gm_set_u16(R(31) + 70, R(3));
                    R(3) = gm_u16(R(30) + 72);
                    gm_set_u16(R(31) + 72, R(3));
                    R(3) = gm_u16(R(30) + 74);
                    gm_set_u16(R(31) + 74, R(3));
                    R(3) = gm_u16(R(30) + 76);
                    gm_set_u16(R(31) + 76, R(3));
                    R(3) = gm_u16(R(30) + 78);
                    gm_set_u16(R(31) + 78, R(3));
                    R(3) = gm_u16(R(30) + 80);
                    gm_set_u16(R(31) + 80, R(3));
                    R(3) = gm_u32(R(28) + 36);
                    gm_set_u32(R(3) + 0, R(0));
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
                    gm_set_u32(R(3) + 60, R(0));
                }
            } else {
                R(0) = gm_u16(R(30) + 78);
                gm_set_u16(R(31) + 78, R(0));
                R(0) = gm_u16(R(30) + 80);
                gm_set_u16(R(31) + 80, R(0));
            }
            R(0) = R(29) & 0x80u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 82;
                R(4) = R(30) + 82;
                R(5) = 24;
                BL(0x801A2774u, hle_memcpy);
            }
            R(0) = R(29) & 0x200u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(29) & 0x100u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u16(R(30) + 106);
                    gm_set_u16(R(31) + 106, R(0));
                    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 108);
                    gm_set_u16(R(31) + 108, R(0));
                }
            } else {
                R(0) = gm_u16(R(31) + 106);
                gm_set_u16(R(30) + 106, R(0));
                R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 108);
                gm_set_u16(R(31) + 108, R(0));
            }
            R(0) = R(29) & 0x7800u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(29) & 0x400u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u16(R(31) + 122);
                    gm_set_u16(R(30) + 122, R(0));
                    R(0) = gm_u16(R(31) + 124);
                    gm_set_u16(R(30) + 124, R(0));
                } else {
                    R(0) = gm_u32(R(30) + 110);
                    gm_set_u32(R(31) + 110, R(0));
                    R(0) = gm_u32(R(30) + 114);
                    gm_set_u32(R(31) + 114, R(0));
                    R(0) = gm_u32(R(30) + 118);
                    gm_set_u32(R(31) + 118, R(0));
                    R(0) = gm_u32(R(30) + 122);
                    gm_set_u32(R(31) + 122, R(0));
                }
            } else {
                R(0) = R(29) & 0x800u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u16(R(30) + 110);
                    gm_set_u16(R(31) + 110, R(0));
                }
                R(0) = R(29) & 0x1000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(30) + 114);
                    gm_set_u32(R(31) + 114, R(0));
                }
                R(0) = R(29) & 0x2000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(30) + 118);
                    gm_set_u32(R(31) + 118, R(0));
                }
                R(0) = R(29) & 0x4000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(31) + 122);
                    gm_set_u32(R(30) + 122, R(0));
                } else {
                    R(0) = gm_u32(R(30) + 122);
                    gm_set_u32(R(31) + 122, R(0));
                }
            }
            R(0) = R(29) & 0x8000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 126);
                gm_set_u32(R(31) + 126, R(0));
                R(0) = gm_u32(R(30) + 130);
                gm_set_u32(R(31) + 130, R(0));
                R(0) = gm_u32(R(30) + 134);
                gm_set_u32(R(31) + 134, R(0));
                R(0) = gm_u32(R(30) + 138);
                gm_set_u32(R(31) + 138, R(0));
                R(0) = gm_u32(R(30) + 142);
                gm_set_u32(R(31) + 142, R(0));
                R(0) = gm_u32(R(30) + 146);
                gm_set_u32(R(31) + 146, R(0));
                R(0) = gm_u32(R(30) + 150);
                gm_set_u32(R(31) + 150, R(0));
                R(0) = gm_u32(R(30) + 154);
                gm_set_u32(R(31) + 154, R(0));
                R(0) = gm_u32(R(30) + 158);
                gm_set_u32(R(31) + 158, R(0));
                R(0) = gm_u32(R(30) + 162);
                gm_set_u32(R(31) + 162, R(0));
            }
            R(0) = R(29) & 0x20000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(29) & 0x10000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u16(R(30) + 166);
                    gm_set_u16(R(31) + 166, R(0));
                    R(0) = gm_u16(R(30) + 168);
                    gm_set_u16(R(31) + 168, R(0));
                    R(0) = gm_u16(R(30) + 170);
                    gm_set_u16(R(31) + 170, R(0));
                    R(0) = gm_u16(R(30) + 172);
                    gm_set_u16(R(31) + 172, R(0));
                    R(0) = gm_u16(R(30) + 174);
                    gm_set_u16(R(31) + 174, R(0));
                    R(0) = gm_u16(R(30) + 176);
                    gm_set_u16(R(31) + 176, R(0));
                    R(0) = gm_u16(R(30) + 178);
                    gm_set_u16(R(31) + 178, R(0));
                }
            } else {
                R(0) = gm_u16(R(30) + 166);
                gm_set_u16(R(31) + 166, R(0));
                R(0) = gm_u16(R(30) + 168);
                gm_set_u16(R(31) + 168, R(0));
            }
            R(0) = R(29) & 0x40000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(30) + 180);
                gm_set_u16(R(31) + 180, R(0));
                R(0) = gm_u16(R(30) + 182);
                gm_set_u16(R(31) + 182, R(0));
                R(0) = gm_u16(R(30) + 184);
                gm_set_u16(R(31) + 184, R(0));
            }
            R(0) = R(29) & 0x100000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(29) & 0x80000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u16(R(30) + 186);
                    gm_set_u16(R(31) + 186, R(0));
                    R(0) = gm_u16(R(30) + 188);
                    gm_set_u16(R(31) + 188, R(0));
                    R(0) = gm_u16(R(30) + 190);
                    gm_set_u16(R(31) + 190, R(0));
                    R(0) = gm_u16(R(30) + 192);
                    gm_set_u16(R(31) + 192, R(0));
                }
            } else {
                R(0) = gm_u16(R(30) + 190);
                gm_set_u16(R(31) + 190, R(0));
                R(0) = gm_u16(R(30) + 192);
                gm_set_u16(R(31) + 192, R(0));
            }
            R(0) = R(29) & 0x400000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(29) & 0x200000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u16(R(30) + 194);
                    gm_set_u16(R(31) + 194, R(0));
                    R(0) = gm_u16(R(30) + 196);
                    gm_set_u16(R(31) + 196, R(0));
                    R(0) = gm_u16(R(30) + 198);
                    gm_set_u16(R(31) + 198, R(0));
                    R(0) = gm_u16(R(30) + 200);
                    gm_set_u16(R(31) + 200, R(0));
                    R(0) = gm_u16(R(30) + 202);
                    gm_set_u16(R(31) + 202, R(0));
                    R(0) = gm_u16(R(30) + 204);
                    gm_set_u16(R(31) + 204, R(0));
                    R(0) = gm_u16(R(30) + 206);
                    gm_set_u16(R(31) + 206, R(0));
                    R(0) = gm_u16(R(30) + 208);
                    gm_set_u16(R(31) + 208, R(0));
                    R(0) = gm_u16(R(30) + 210);
                    gm_set_u16(R(31) + 210, R(0));
                    R(0) = gm_u16(R(30) + 212);
                    gm_set_u16(R(31) + 212, R(0));
                }
            } else {
                R(0) = gm_u16(R(30) + 204);
                gm_set_u16(R(31) + 204, R(0));
                R(0) = gm_u16(R(30) + 206);
                gm_set_u16(R(31) + 206, R(0));
                R(0) = gm_u16(R(30) + 208);
                gm_set_u16(R(31) + 208, R(0));
                R(0) = gm_u16(R(30) + 210);
                gm_set_u16(R(31) + 210, R(0));
                R(0) = gm_u16(R(30) + 212);
                gm_set_u16(R(31) + 212, R(0));
            }
            R(0) = R(29) & 0x800000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(30) + 214);
                gm_set_u16(R(31) + 214, R(0));
            }
            R(0) = R(29) & 0x1000000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(30) + 216);
                gm_set_u16(R(31) + 216, R(0));
            }
            R(0) = R(29) & 0x2000000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 218;
                R(4) = R(30) + 218;
                R(5) = 32;
                BL(0x801A2A18u, hle_memcpy);
            }
            R(0) = R(29) & 0x4000000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 250;
                R(4) = R(30) + 250;
                R(5) = 16;
                BL(0x801A2A30u, hle_memcpy);
            }
            R(0) = R(29) & 0x8000000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 266;
                R(4) = R(30) + 266;
                R(5) = 10;
                BL(0x801A2A48u, hle_memcpy);
            }
            R(0) = R(29) & 0x20000000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(29) & 0x40000000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(29) & 0x10000000u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u16(R(30) + 276);
                        gm_set_u16(R(31) + 276, R(0));
                        R(0) = gm_u16(R(30) + 278);
                        gm_set_u16(R(31) + 278, R(0));
                        R(0) = gm_u16(R(30) + 280);
                        gm_set_u16(R(31) + 280, R(0));
                        R(0) = gm_u16(R(30) + 282);
                        gm_set_u16(R(31) + 282, R(0));
                        R(0) = gm_u16(R(30) + 284);
                        gm_set_u16(R(31) + 284, R(0));
                        R(0) = gm_u16(R(30) + 286);
                        gm_set_u16(R(31) + 286, R(0));
                        R(0) = gm_u16(R(30) + 288);
                        gm_set_u16(R(31) + 288, R(0));
                        R(0) = gm_u16(R(30) + 290);
                        gm_set_u16(R(31) + 290, R(0));
                        R(0) = gm_u16(R(30) + 292);
                        gm_set_u16(R(31) + 292, R(0));
                        R(0) = gm_u16(R(30) + 294);
                        gm_set_u16(R(31) + 294, R(0));
                    }
                } else {
                    R(0) = gm_u16(R(30) + 286);
                    gm_set_u16(R(31) + 286, R(0));
                    R(0) = gm_u16(R(30) + 288);
                    gm_set_u16(R(31) + 288, R(0));
                    R(0) = gm_u16(R(30) + 290);
                    gm_set_u16(R(31) + 290, R(0));
                    R(0) = gm_u16(R(30) + 292);
                    gm_set_u16(R(31) + 292, R(0));
                    R(0) = gm_u16(R(30) + 294);
                    gm_set_u16(R(31) + 294, R(0));
                }
            } else {
                R(0) = gm_u16(R(30) + 280);
                gm_set_u16(R(31) + 280, R(0));
                R(0) = gm_u16(R(30) + 282);
                gm_set_u16(R(31) + 282, R(0));
            }
        } else {
            R(3) = R(31);
            R(4) = R(30);
            R(5) = 320;
            BL(0x801A2648u, hle_memcpy);
        }
    } else {
        R(0) = gm_u16(R(31) + 16);
        gm_set_u16(R(30) + 16, R(0));
        R(0) = gm_u16(R(31) + 106);
        gm_set_u16(R(30) + 106, R(0));
        R(0) = gm_u16(R(31) + 122);
        gm_set_u16(R(30) + 122, R(0));
        R(0) = gm_u16(R(31) + 124);
        gm_set_u16(R(30) + 124, R(0));
    }
}

/* 0x801A2E20 (by use); called from fn_801A0E90 */
static void ax_a2e20(GM_CTX) {
    R(3) = gm_u32(D_8042A608);
}

/* 0x801A2E30 (by use); called from fn_801A0300, fn_801A0380 */
static void ax_a2e30(GM_CTX) {
    R(4) = 0x18A80000u;
    R(5) = 0;
    R(0) = R(4) + 36;
    gm_set_u16(R(3) + 56, R(5));
    gm_set_u16(R(3) + 108, R(5));
    gm_set_u32(R(3) + 28, R(0));
    gm_set_u16(R(3) + 226, R(5));
    gm_set_u16(R(3) + 234, R(5));
    gm_set_u16(R(3) + 254, R(5));
    gm_set_u16(R(3) + 316, R(5));
    gm_set_u16(R(3) + 306, R(5));
    gm_set_u16(R(3) + 308, R(5));
    gm_set_u16(R(3) + 310, R(5));
    gm_set_u16(R(3) + 312, R(5));
    gm_set_u16(R(3) + 314, R(5));
}

/* 0x801A2E70 (by use); called from fn_801A0050 */
static void ax_a2e70(GM_CTX) {
    R(0) = 96;
    R(5) = D_8037CE20;
    R(4) = D_80384620;
    R(3) = D_80385E20;
    gm_set_u32(D_8042A614, R(0));
    gm_set_u32(D_8042A608, R(5));
    gm_set_u32(D_8042A60C, R(4));
    gm_set_u32(D_8042A610, R(3));
    hle_fn_801A2EA0(ctx, base);
}

/* 0x801A2EA0 (by use); called from fn_801A2E70 */
static void ax_a2ea0(GM_CTX) {
    I2_FN(0x801A2EA0u);
    R(4) = GM_HA(D_800000F8);
    R(3) = 0x89050000u;
    R(4) = gm_u32(D_800000F8);
    R(5) = R(3) - 687;
    R(0) = gm_u32(D_8042A614);
    R(3) = 0;
    R(5) = ((uint64_t)R(5) * R(4)) >> 32;
    gm_set_u32(D_8042A61C, R(3));
    R(7) = gm_u32(D_8042A608);
    R(6) = (int32_t)R(0) * 80;
    R(0) = R(4) - R(5);
    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
    R(0) = R(0) + R(5);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    R(0) = rotl32(R(0), 23) & 0x7FFFFFu;
    gm_set_u32(D_8042A620, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(6), 29) & 0x1FFFFFFFu;
        CR0(ctx, R(0));
        ctx->ctr = R(0);
        int go1 = 0;
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            for (;;) {
                gm_set_u32(R(7) + 0, R(3));
                gm_set_u32(R(7) + 4, R(3));
                gm_set_u32(R(7) + 8, R(3));
                gm_set_u32(R(7) + 12, R(3));
                gm_set_u32(R(7) + 16, R(3));
                gm_set_u32(R(7) + 20, R(3));
                gm_set_u32(R(7) + 24, R(3));
                gm_set_u32(R(7) + 28, R(3));
                R(7) = R(7) + 32;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
            R(6) = R(6) & 0x7u;
            CR0(ctx, R(6));
            if (!CR_BIT(ctx, 2)) go1 = 1;
        }
        if (go1) {
            ctx->ctr = R(6);
            for (;;) {
                gm_set_u32(R(7) + 0, R(3));
                R(7) = R(7) + 4;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(0) = gm_u32(D_8042A614);
    R(3) = 0;
    R(4) = gm_u32(D_8042A60C);
    R(5) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    CR0(ctx, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(5), 29) & 0x1FFFFFFFu;
        CR0(ctx, R(0));
        ctx->ctr = R(0);
        int go2 = 0;
        if (CR_BIT(ctx, 2)) {
            go2 = 1;
        } else {
            for (;;) {
                gm_set_u32(R(4) + 0, R(3));
                gm_set_u32(R(4) + 4, R(3));
                gm_set_u32(R(4) + 8, R(3));
                gm_set_u32(R(4) + 12, R(3));
                gm_set_u32(R(4) + 16, R(3));
                gm_set_u32(R(4) + 20, R(3));
                gm_set_u32(R(4) + 24, R(3));
                gm_set_u32(R(4) + 28, R(3));
                R(4) = R(4) + 32;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
            R(5) = R(5) & 0x7u;
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) go2 = 1;
        }
        if (go2) {
            ctx->ctr = R(5);
            for (;;) {
                gm_set_u32(R(4) + 0, R(3));
                R(4) = R(4) + 4;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(0) = gm_u32(D_8042A614);
    R(3) = 0;
    R(4) = gm_u32(D_8042A610);
    R(5) = (int32_t)R(0) * 90;
    if (CMPS(R(5), 0) != 0) {
        R(0) = rotl32(R(5), 29) & 0x1FFFFFFFu;
        CR0(ctx, R(0));
        ctx->ctr = R(0);
        int go3 = 0;
        if (CR_BIT(ctx, 2)) {
            go3 = 1;
        } else {
            for (;;) {
                gm_set_u32(R(4) + 0, R(3));
                gm_set_u32(R(4) + 4, R(3));
                gm_set_u32(R(4) + 8, R(3));
                gm_set_u32(R(4) + 12, R(3));
                gm_set_u32(R(4) + 16, R(3));
                gm_set_u32(R(4) + 20, R(3));
                gm_set_u32(R(4) + 24, R(3));
                gm_set_u32(R(4) + 28, R(3));
                R(4) = R(4) + 32;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
            R(5) = R(5) & 0x7u;
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) go3 = 1;
        }
        if (go3) {
            ctx->ctr = R(5);
            R(0) = R(0) | 0x0u;
            for (;;) {
                gm_set_u32(R(4) + 0, R(3));
                R(4) = R(4) + 4;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(3) = 0x18A80000u;
    NV_R(31, 0);
    NV_R(29, R(3) + 36);
    NV_R(27, 0);
    NV_R(26, 0);
    NV_R(25, 0);
    NV_R(28, 0);
    NV_R(30, 1);
    for (;;) {
        R(0) = gm_u32(D_8042A614);
        if (CMPU(R(31), R(0)) >= 0) {
            R(4) = (int32_t)R(0) * 320;
            R(3) = gm_u32(D_8042A608);
            BL(0x801A3114u, hle_DCFlushRange);
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
        R(0) = gm_u32(D_8042A610);
        R(5) = gm_u32(D_8042A608);
        R(4) = gm_u32(D_8042A60C);
        R(3) = R(0) + R(25);
        R(5) = R(5) + R(27);
        gm_set_u32(R(3) + 24, R(31));
        R(6) = R(4) + R(26);
        gm_set_u32(R(3) + 36, R(6));
        gm_set_u16(R(3) + 56, R(28));
        gm_set_u16(R(3) + 108, R(28));
        gm_set_u32(R(3) + 28, R(29));
        gm_set_u16(R(3) + 226, R(28));
        gm_set_u16(R(3) + 234, R(28));
        gm_set_u16(R(3) + 254, R(28));
        gm_set_u16(R(3) + 316, R(28));
        gm_set_u16(R(3) + 306, R(28));
        gm_set_u16(R(3) + 308, R(28));
        gm_set_u16(R(3) + 310, R(28));
        gm_set_u16(R(3) + 312, R(28));
        gm_set_u16(R(3) + 314, R(28));
        R(4) = gm_u32(D_8042A614);
        R(0) = R(4) - 1;
        if (CMPU(R(31), R(0)) != 0) {
            R(0) = R(5) + 320;
            R(4) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(3) + 40, R(4));
            gm_set_u16(R(3) + 42, R(0));
            gm_set_u16(R(5) + 0, R(4));
            gm_set_u16(R(5) + 2, R(0));
        } else {
            gm_set_u16(R(5) + 2, R(28));
            gm_set_u16(R(5) + 0, R(28));
            gm_set_u16(R(3) + 42, R(28));
            gm_set_u16(R(3) + 40, R(28));
        }
        R(0) = rotl32(R(5), 16) & 0xFFFFu;
        gm_set_u16(R(3) + 44, R(0));
        R(4) = rotl32(R(6), 16) & 0xFFFFu;
        gm_set_u16(R(3) + 46, R(5));
        gm_set_u16(R(5) + 4, R(0));
        gm_set_u16(R(5) + 6, R(5));
        gm_set_u16(R(3) + 110, R(4));
        gm_set_u16(R(3) + 112, R(6));
        gm_set_u16(R(5) + 70, R(4));
        gm_set_u16(R(5) + 72, R(6));
        gm_set_u32(R(3) + 12, R(30));
        BL(0x801A30ECu, hle_fn_801A0240);
        NV_R(27, R(27) + 320);
        NV_R(26, R(26) + 64);
        NV_R(25, R(25) + 360);
        NV_R(31, R(31) + 1);
    }
}

/* 0x801A3130 (by use); called from fn_80280BA0, fn_80281390, fn_80281EF0, fn_80282D90 */
static void ax_a3130(GM_CTX) {
    I2_FN(0x801A3130u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x801A3150u, hle_OSDisableInterrupts);
    R(0) = gm_u16(R(30) + 56);
    if (CMPU(R(0), R(31)) != 0) {
        R(0) = gm_u32(R(30) + 28);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        gm_set_u16(R(30) + 56, R(31));
        R(0) = R(0) | 0x4u;
        gm_set_u32(R(30) + 28, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(30) + 32, R(0));
        }
        BL(0x801A3188u, hle_OSRestoreInterrupts);
    } else {
        BL(0x801A3160u, hle_OSRestoreInterrupts);
    }
}

/* 0x801A31A0 (by use); called from fn_802629F0 */
static void ax_a31a0(GM_CTX) {
    I2_FN(0x801A31A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x801A31C0u, hle_OSDisableInterrupts);
    R(0) = gm_u32(R(31) + 0);
    gm_set_u32(R(30) + 150, R(0));
    R(0) = gm_u32(R(31) + 4);
    gm_set_u32(R(30) + 154, R(0));
    R(0) = gm_u32(R(31) + 8);
    gm_set_u32(R(30) + 158, R(0));
    R(0) = gm_u32(R(31) + 12);
    gm_set_u32(R(30) + 162, R(0));
    R(0) = gm_u16(R(31) + 2);
    if (CMPS(R(0), 10) == 0) {
        R(4) = 0;
        R(0) = 0x8000000u;
        gm_set_u32(R(30) + 166, R(4));
        gm_set_u32(R(30) + 170, R(4));
        gm_set_u32(R(30) + 174, R(4));
        gm_set_u32(R(30) + 178, R(4));
        gm_set_u32(R(30) + 182, R(4));
        gm_set_u32(R(30) + 186, R(4));
        gm_set_u32(R(30) + 190, R(4));
        gm_set_u32(R(30) + 194, R(4));
        gm_set_u32(R(30) + 198, R(0));
        gm_set_u32(R(30) + 202, R(4));
    } else {
        if (CMPS(R(0), 25) == 0) {
            R(4) = 0;
            R(0) = 0x1000000u;
            gm_set_u32(R(30) + 166, R(4));
            gm_set_u32(R(30) + 170, R(4));
            gm_set_u32(R(30) + 174, R(4));
            gm_set_u32(R(30) + 178, R(4));
            gm_set_u32(R(30) + 182, R(4));
            gm_set_u32(R(30) + 186, R(4));
            gm_set_u32(R(30) + 190, R(4));
            gm_set_u32(R(30) + 194, R(4));
            gm_set_u32(R(30) + 198, R(0));
            gm_set_u32(R(30) + 202, R(4));
        }
    }
    R(0) = gm_u32(R(30) + 28);
    R(0) = R(0) & 0xFFFF87FFu;
    R(0) = R(0) | 0x8400u;
    gm_set_u32(R(30) + 28, R(0));
    BL(0x801A3270u, hle_OSRestoreInterrupts);
}

/* 0x801A3290 (by use); called from fn_80263B90 */
static void ax_a3290(GM_CTX) {
    I2_FN(0x801A3290u);
    { uint32_t ea_ = (uint32_t)(D_U2F); ctx->f[3].u = ld64(base, ea_); }
    R(0) = 0x43300000u;
    LFS(1, F_6_28319);
    gm_set_u32(R(1) + 12, R(3));
    LFS(0, F_32000);
    gm_set_u32(R(1) + 8, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    NV_R(31, R(5));
    NV_R(30, R(4));
    FS(1, F(1) / F(0));
    BL(0x801A32E0u, hle_cos);
    F(2) = frsp(F(1));
    LFS(1, F_2);
    LFS(0, F_1);
    FS(31, F(1) - F(2));
    FS(1, F(31) * F(31));
    FS(1, F(1) - F(0));
    BL(0x801A32FCu, hle_fn_802E8868);
    F(1) = frsp(F(1));
    LFS(0, F_32768);
    FS(1, F(1) - F(31));
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    FS(0, F(0) * F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(R(1) + 20);
    gm_set_u16(R(31) + 0, R(0));
    R(0) = R(0) & 0xFFFFu;
    { uint32_t a_ = R(0); R(0) = 0x7FFFu - a_; ctx->xer_ca = 0x7FFFu >= a_; }
    gm_set_u16(R(30) + 0, R(0));
}

/* 0x801A3360 (by use); called from fn_8027B2E0, fn_8027B360 */
static void ax_a3360(GM_CTX) {
    R(3) = gm_u32(D_8042A614);
}

/* 0x801A3370 (by use); called from fn_801A1940 */
static void ax_a3370(GM_CTX) {
    R(0) = gm_u32(D_8042A628);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(5) = gm_u32(D_8042A62C);
        R(3) = gm_u32(D_8042A630);
        R(4) = R(5) + 1;
        R(6) = gm_u32(D_8042A634);
        R(0) = divwu(R(4), R(3));
        R(0) = (int32_t)R(0) * (int32_t)R(3);
        R(3) = (int32_t)R(5) * 56;
        R(0) = R(4) - R(0);
        gm_set_u32(D_8042A62C, R(0));
        R(3) = R(6) + R(3);
    }
}

/* 0x801A33B0 (by use); called from fn_80176610 */
static void ax_a33b0(GM_CTX) {
    LFS(7, R(3) + 344);
    R(0) = 0;
    LFS(2, F_0);
    R(4) = 5;
    LFS(6, R(3) + 336);
    LFS(5, R(3) + 328);
    LFS(4, R(3) + 340);
    LFS(3, R(3) + 348);
    LFS(1, F_1_DF34);
    LFS(0, R(3) + 332);
    gm_set_u32(R(3) + 272, R(4));
    STFS(R(3) + 276, 7);
    STFS(R(3) + 280, 7);
    gm_set_u32(R(3) + 284, R(0));
    STFS(R(3) + 288, 6);
    STFS(R(3) + 292, 5);
    STFS(R(3) + 296, 4);
    STFS(R(3) + 300, 3);
    STFS(R(3) + 304, 2);
    STFS(R(3) + 308, 1);
    gm_set_u32(R(3) + 312, R(0));
    gm_set_u32(R(3) + 316, R(0));
    STFS(R(3) + 320, 0);
    STFS(R(3) + 324, 2);
    hle_fn_801A34F0(ctx, base);
}

/* 0x801A3420 (by use); called from fn_80175F70, fn_801769B0 */
static void ax_a3420(GM_CTX) {
    I2_FN(0x801A3420u);
    BL(0x801A3430u, hle_AXFXReverbHiExpShutdown);
    R(3) = 1;
}

/* 0x801A3450 (by use); its address taken by fn_80176610 */
static void ax_a3450(GM_CTX) {
    hle_fn_801A3880(ctx, base);
}

/* ================================================================== AXFX
   AXFX, the effects: the reverb HiExp's setup, its delay lines, the memory hooks (its callback is gm_ax.c's) */

/* 0x801A3460 (by use); called from fn_8026BDC0, fn_8026BE10, fn_8026BF40, fn_8026C3C0, fn_8026C440,
 * fn_8026C5F0 */
static void axfx_a3460(GM_CTX) {
    GM_FN(0x801A3460u);   /* (no LR saved: r0 stays as the body leaves it) */
    R(4) = D_80331400;
    LFS(1, F_32000_DF38);
    R(8) = D_803314C0;
    LFS(0, R(3) + 276);
    R(9) = gm_u32(D_80331400_5C);
    FS(0, F(1) * F(0));
    R(3) = gm_u32(D_803314C0_C0);
    R(0) = gm_u32(D_803314C0_C4);
    R(7) = gm_u32(D_803314C0_C8);
    ctx->f[0].u = fctiw_bits(F(0), 1);
    R(6) = gm_u32(D_803314C0_CC);
    R(5) = gm_u32(D_803314C0_D0);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[0].u); }
    R(4) = gm_u32(R(1) + 12);
    R(9) = R(9) + R(4);
    R(4) = gm_u32(D_803314C0_D4);
    R(9) = R(9) + R(3);
    R(3) = gm_u32(D_803314C0_D8);
    R(9) = R(9) + R(0);
    R(0) = gm_u32(D_803314C0_DC);
    R(9) = R(9) + R(7);
    R(9) = R(9) + R(6);
    R(9) = R(9) + R(5);
    R(5) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(9) = R(5) - R(9);
    R(9) = R(9) + R(4);
    R(9) = R(9) + R(3);
    R(9) = R(9) + R(0);
    R(3) = rotl32(R(9), 2) & 0xFFFFFFFCu;
}

/* 0x801A34F0 (by use); called from fn_801A33B0, fn_801A3690, fn_8026BE10, fn_8026C440 */
static void axfx_a34f0(GM_CTX) {
    I2_FN(0x801A34F0u);
    NV_R(30, R(3));
    BL(0x801A3510u, hle_OSDisableInterrupts);
    LFS(1, R(30) + 276);
    R(0) = 1;
    LFS(0, F_0_DF3C);
    NV_R(31, R(3));
    gm_set_u32(R(30) + 268, R(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_32000_DF38);
        R(3) = D_80331400;
        R(0) = gm_u32(D_80331400_5C);
        FS(1, F(0) * F(1));
        gm_set_u32(R(30) + 28, R(0));
        BL(0x801A357Cu, hle___cvt_fp2unsigned);
        gm_set_u32(R(30) + 64, R(3));
        R(4) = D_803314C0;
        R(3) = R(30);
        R(0) = gm_u32(D_803314C0_C0);
        gm_set_u32(R(30) + 128, R(0));
        R(0) = gm_u32(D_803314C0_C4);
        gm_set_u32(R(30) + 132, R(0));
        R(0) = gm_u32(D_803314C0_C8);
        gm_set_u32(R(30) + 136, R(0));
        R(0) = gm_u32(D_803314C0_CC);
        gm_set_u32(R(30) + 192, R(0));
        R(0) = gm_u32(D_803314C0_D0);
        gm_set_u32(R(30) + 196, R(0));
        R(0) = gm_u32(D_803314C0_D4);
        gm_set_u32(R(30) + 236, R(0));
        R(0) = gm_u32(D_803314C0_D8);
        gm_set_u32(R(30) + 240, R(0));
        R(0) = gm_u32(D_803314C0_DC);
        gm_set_u32(R(30) + 244, R(0));
        BL(0x801A35D0u, hle___AllocDelayLine);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x801A3614u, hle___BzeroDelayLines);
            R(3) = R(30);
            BL(0x801A361Cu, hle_fn_801A4180);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 268);
                R(3) = R(31);
                R(0) = R(0) & 0xFFFFFFFEu;
                gm_set_u32(R(30) + 268, R(0));
                BL(0x801A366Cu, hle_OSRestoreInterrupts);
                R(3) = 1;
            } else {
                BL(0x801A3628u, hle_OSDisableInterrupts);
                R(0) = gm_u32(R(30) + 268);
                NV_R(29, R(3));
                R(3) = R(30);
                R(0) = R(0) | 0x1u;
                gm_set_u32(R(30) + 268, R(0));
                BL(0x801A3640u, hle___FreeDelayLine);
                R(3) = R(29);
                BL(0x801A3648u, hle_OSRestoreInterrupts);
                R(3) = R(31);
                BL(0x801A3650u, hle_OSRestoreInterrupts);
                R(3) = 0;
            }
        } else {
            BL(0x801A35DCu, hle_OSDisableInterrupts);
            R(0) = gm_u32(R(30) + 268);
            NV_R(29, R(3));
            R(3) = R(30);
            R(0) = R(0) | 0x1u;
            gm_set_u32(R(30) + 268, R(0));
            BL(0x801A35F4u, hle___FreeDelayLine);
            R(3) = R(29);
            BL(0x801A35FCu, hle_OSRestoreInterrupts);
            R(3) = R(31);
            BL(0x801A3604u, hle_OSRestoreInterrupts);
            R(3) = 0;
        }
    } else {
        BL(0x801A3530u, hle_OSDisableInterrupts);
        R(0) = gm_u32(R(30) + 268);
        NV_R(29, R(3));
        R(3) = R(30);
        R(0) = R(0) | 0x1u;
        gm_set_u32(R(30) + 268, R(0));
        BL(0x801A3548u, hle___FreeDelayLine);
        R(3) = R(29);
        BL(0x801A3550u, hle_OSRestoreInterrupts);
        R(3) = R(31);
        BL(0x801A3558u, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x801A3820 AXFXReverbHiExpShutdown; called from fn_801A3420, fn_8026BED0, fn_8026C570 */
static void av_AXFXReverbHiExpShutdown(GM_CTX) {
    I2_FN(0x801A3820u);
    NV_R(30, R(3));
    BL(0x801A383Cu, hle_OSDisableInterrupts);
    R(0) = gm_u32(R(30) + 268);
    NV_R(31, R(3));
    R(3) = R(30);
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(30) + 268, R(0));
    BL(0x801A3854u, hle___FreeDelayLine);
    R(3) = R(31);
    BL(0x801A385Cu, hle_OSRestoreInterrupts);
}

/* 0x801A3DB0 __AllocDelayLine; called from fn_801A34F0 */
static void av_AllocDelayLine(GM_CTX) {
    I2_FN(0x801A3DB0u);
    NV_R(23, R(3));
    NV_R(24, 0);
    NV_R(30, R(23));
    NV_R(31, 0);
    NV_R(29, R(23));
    NV_R(28, R(23));
    for (;;) {
        R(0) = gm_u32(R(23) + 28);
        R(12) = gm_u32(D_804294C0);
        R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        ctx->ctr = R(12);
        { ctx->lr = 0x801A3DF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 0, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            R(11) = R(1) + 48;
            return;
        }
        R(0) = gm_u32(R(23) + 64);
        if (CMPS(R(0), 0) == 0) {
            gm_set_u32(R(30) + 44, R(31));
        } else {
            R(12) = gm_u32(D_804294C0);
            R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            ctx->ctr = R(12);
            { ctx->lr = 0x801A3E20u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(R(30) + 44, R(3));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(11) = R(1) + 48;
                return;
            }
        }
        NV_R(26, R(23));
        NV_R(27, R(29));
        NV_R(25, 0);
        for (;;) {
            R(0) = gm_u32(R(26) + 128);
            R(12) = gm_u32(D_804294C0);
            R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            ctx->ctr = R(12);
            { ctx->lr = 0x801A3E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(R(27) + 68, R(3));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(11) = R(1) + 48;
                return;
            }
            NV_R(25, R(25) + 1);
            NV_R(27, R(27) + 4);
            cr_cmp_u(ctx, 0, R(25), 0x3u);
            NV_R(26, R(26) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(27, R(23));
        NV_R(26, R(28));
        NV_R(25, 0);
        for (;;) {
            R(0) = gm_u32(R(27) + 192);
            R(12) = gm_u32(D_804294C0);
            R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            ctx->ctr = R(12);
            { ctx->lr = 0x801A3EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(R(26) + 152, R(3));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(11) = R(1) + 48;
                return;
            }
            NV_R(25, R(25) + 1);
            NV_R(26, R(26) + 4);
            cr_cmp_u(ctx, 0, R(25), 0x2u);
            NV_R(27, R(27) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(0) = gm_u32(R(30) + 236);
        R(12) = gm_u32(D_804294C0);
        R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        ctx->ctr = R(12);
        { ctx->lr = 0x801A3EDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 200, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            R(11) = R(1) + 48;
            return;
        }
        NV_R(24, R(24) + 1);
        NV_R(29, R(29) + 12);
        cr_cmp_u(ctx, 0, R(24), 0x3u);
        NV_R(28, R(28) + 8);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) {
            R(3) = 1;
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
    }
}

/* 0x801A3F30 __BzeroDelayLines; called from fn_801A34F0, fn_801A3760 */
static void av_BzeroDelayLines(GM_CTX) {
    I2_FN(0x801A3F30u);
    NV_R(24, R(3));
    NV_R(25, 0);
    NV_R(31, R(24));
    NV_R(30, R(24));
    NV_R(29, R(24));
    for (;;) {
        R(3) = gm_u32(R(31) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(24) + 28);
            R(4) = 0;
            R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            BL(0x801A3F74u, hle_memset);
        }
        R(3) = gm_u32(R(31) + 44);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(24) + 64);
            R(4) = 0;
            R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            BL(0x801A3F90u, hle_memset);
        }
        NV_R(27, R(30));
        NV_R(28, R(24));
        NV_R(26, 0);
        for (;;) {
            R(3) = gm_u32(R(27) + 68);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(28) + 128);
                R(4) = 0;
                R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                BL(0x801A3FB8u, hle_memset);
            }
            NV_R(26, R(26) + 1);
            NV_R(28, R(28) + 4);
            cr_cmp_u(ctx, 0, R(26), 0x3u);
            NV_R(27, R(27) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(28, R(29));
        NV_R(27, R(24));
        NV_R(26, 0);
        for (;;) {
            R(3) = gm_u32(R(28) + 152);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(27) + 192);
                R(4) = 0;
                R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                BL(0x801A3FF4u, hle_memset);
            }
            NV_R(26, R(26) + 1);
            NV_R(27, R(27) + 4);
            cr_cmp_u(ctx, 0, R(26), 0x2u);
            NV_R(28, R(28) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(31) + 200);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 236);
            R(4) = 0;
            R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            BL(0x801A4024u, hle_memset);
        }
        NV_R(25, R(25) + 1);
        NV_R(30, R(30) + 12);
        cr_cmp_u(ctx, 0, R(25), 0x3u);
        NV_R(29, R(29) + 8);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
    }
}

/* 0x801A4060 __FreeDelayLine; called from fn_801A34F0, fn_801A3690, fn_801A3760, AXFXReverbHiExpShutdown */
static void av_FreeDelayLine(GM_CTX) {
    I2_FN(0x801A4060u);
    NV_R(25, 0);
    NV_R(30, R(3));
    NV_R(31, 0);
    NV_R(29, R(3));
    NV_R(28, R(3));
    for (;;) {
        R(3) = gm_u32(R(30) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(D_804294C4);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A40A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(R(30) + 0, R(31));
        }
        R(3) = gm_u32(R(30) + 44);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(D_804294C4);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A40BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(R(30) + 44, R(31));
        }
        NV_R(27, R(29));
        NV_R(26, 0);
        for (;;) {
            R(3) = gm_u32(R(27) + 68);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(D_804294C4);
                ctx->ctr = R(12);
                { ctx->lr = 0x801A40E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                gm_set_u32(R(27) + 68, R(31));
            }
            NV_R(26, R(26) + 1);
            NV_R(27, R(27) + 4);
            if (CMPU(R(26), 0x3u) >= 0) break;
            GM_LOOP();
        }
        NV_R(27, R(28));
        NV_R(26, 0);
        for (;;) {
            R(3) = gm_u32(R(27) + 152);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(D_804294C4);
                ctx->ctr = R(12);
                { ctx->lr = 0x801A4114u; ppc_call_indirect(ctx, base, ctx->ctr); }
                gm_set_u32(R(27) + 152, R(31));
            }
            NV_R(26, R(26) + 1);
            NV_R(27, R(27) + 4);
            if (CMPU(R(26), 0x2u) >= 0) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(30) + 200);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(D_804294C4);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A4140u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(R(30) + 200, R(31));
        }
        NV_R(25, R(25) + 1);
        NV_R(29, R(29) + 12);
        cr_cmp_u(ctx, 0, R(25), 0x3u);
        NV_R(28, R(28) + 8);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
    }
}

/* 0x801A4180 (by use); called from fn_801A34F0, fn_801A3760 */
static void axfx_a4180(GM_CTX) {
    I2_FN(0x801A4180u);
    R(4) = gm_u32(R(3) + 272);
    NV_R(30, R(3));
    cr_cmp_u(ctx, 0, R(4), 0x8u);
    NV_R(31, D_80331400);
    if (CR_BIT(ctx, 0)) {
        LFS(4, R(3) + 280);
        LFS(2, F_0_DF3C);
        cr_fcmp(ctx, 0, F(4), F(2));
        if (!CR_BIT(ctx, 0)) {
            LFS(0, R(3) + 276);
            cr_fcmp(ctx, 0, F(4), F(0));
            if (!CR_BIT(ctx, 1)) {
                R(0) = gm_u32(R(3) + 284);
                if (CMPU(R(0), 0x6u) < 0) {
                    LFS(0, R(3) + 288);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (!CR_BIT(ctx, 0)) {
                        LFS(0, R(3) + 292);
                        cr_fcmp(ctx, 0, F(0), F(2));
                        if (!CR_BIT(ctx, 0)) {
                            LFS(1, F_1_DF40);
                            cr_fcmp(ctx, 0, F(0), F(1));
                            if (!CR_BIT(ctx, 1)) {
                                LFS(0, R(3) + 296);
                                cr_fcmp(ctx, 0, F(0), F(2));
                                if (!CR_BIT(ctx, 0)) {
                                    cr_fcmp(ctx, 0, F(0), F(1));
                                    if (!CR_BIT(ctx, 1)) {
                                        LFS(0, R(3) + 300);
                                        cr_fcmp(ctx, 0, F(0), F(2));
                                        if (!CR_BIT(ctx, 0)) {
                                            cr_fcmp(ctx, 0, F(0), F(1));
                                            if (!CR_BIT(ctx, 1)) {
                                                LFS(3, R(3) + 304);
                                                cr_fcmp(ctx, 0, F(3), F(2));
                                                if (!CR_BIT(ctx, 0)) {
                                                    cr_fcmp(ctx, 0, F(3), F(1));
                                                    if (!CR_BIT(ctx, 1)) {
                                                        LFS(0, R(3) + 308);
                                                        cr_fcmp(ctx, 0, F(0), F(2));
                                                        if (!CR_BIT(ctx, 0)) {
                                                            cr_fcmp(ctx, 0, F(0), F(1));
                                                            if (!CR_BIT(ctx, 1)) {
                                                                LFS(0, R(3) + 320);
                                                                cr_fcmp(ctx, 0, F(0), F(2));
                                                                if (!CR_BIT(ctx, 0)) {
                                                                    cr_fcmp(ctx, 0, F(0), F(1));
                                                                    if (!CR_BIT(ctx, 1)) {
                                                                        LFS(0, R(3) + 324);
                                                                        cr_fcmp(ctx, 0, F(0), F(2));
                                                                        if (!CR_BIT(ctx, 0)) {
                                                                            cr_fcmp(ctx, 0, F(0), F(1));
                                                                            if (!CR_BIT(ctx, 1)) {
                                                                                R(8) = (int32_t)R(4) * 12;
                                                                                R(9) = D_80331400;
                                                                                LFS(0, F_32000_DF38);
                                                                                R(5) = D_80331400_60;
                                                                                LFS(2, F_0_6);
                                                                                NV_R(27, 0);
                                                                                R(7) = R(9) + R(8);
                                                                                FS(1, F(0) * F(4));
                                                                                R(6) = gm_u32(R(7) + 8);
                                                                                R(4) = R(5) + R(8);
                                                                                gm_set_u32(R(3) + 24, R(6));
                                                                                R(0) = gm_u32(R(9) + R(8));
                                                                                R(0) = R(6) - R(0);
                                                                                gm_set_u32(R(3) + 12, R(0));
                                                                                LFS(0, R(5) + R(8));
                                                                                FS(0, F(3) * F(0));
                                                                                FS(0, F(2) * F(0));
                                                                                STFS(R(3) + 32, 0);
                                                                                R(0) = gm_u32(R(7) + 4);
                                                                                R(0) = R(6) - R(0);
                                                                                gm_set_u32(R(3) + 16, R(0));
                                                                                LFS(0, R(4) + 4);
                                                                                FS(0, F(3) * F(0));
                                                                                FS(0, F(2) * F(0));
                                                                                STFS(R(3) + 36, 0);
                                                                                R(0) = gm_u32(R(7) + 8);
                                                                                R(0) = R(6) - R(0);
                                                                                gm_set_u32(R(3) + 20, R(0));
                                                                                LFS(0, R(4) + 8);
                                                                                FS(0, F(3) * F(0));
                                                                                gm_set_u32(R(3) + 56, R(27));
                                                                                FS(0, F(2) * F(0));
                                                                                STFS(R(3) + 40, 0);
                                                                                BL(0x801A4368u, hle___cvt_fp2unsigned);
                                                                                gm_set_u32(R(30) + 60, R(3));
                                                                                NV_R(26, R(30));
                                                                                { uint32_t ea_ = (uint32_t)(D_U2F_DF70); ctx->f[29].u = ld64(base, ea_); }
                                                                                NV_R(28, D_803314C0);
                                                                                LFS(30, F_M3);
                                                                                NV_R(24, 0);
                                                                                LFS(31, F_32000_DF38);
                                                                                NV_R(25, 0);
                                                                                NV_R(29, 0x43300000u);
                                                                                for (;;) {
                                                                                    gm_set_u32(R(26) + 104, R(27));
                                                                                    { uint32_t ea_ = (uint32_t)(D_10); ctx->f[1].u = ld64(base, ea_); }
                                                                                    R(0) = gm_u32(R(30) + 284);
                                                                                    gm_set_u32(R(1) + 8, R(29));
                                                                                    R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
                                                                                    R(0) = R(25) + R(0);
                                                                                    R(0) = gm_u32(R(28) + R(0));
                                                                                    gm_set_u32(R(1) + 12, R(0));
                                                                                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                                                                                    gm_set_u32(R(26) + 116, R(0));
                                                                                    FS(2, F(0) - F(29));
                                                                                    LFS(0, R(30) + 288);
                                                                                    FS(2, F(30) * F(2));
                                                                                    FS(0, F(31) * F(0));
                                                                                    FS(2, F(2) / F(0));
                                                                                    BL(0x801A43CCu, hle_fn_802E861C);
                                                                                    F(0) = frsp(F(1));
                                                                                    NV_R(24, R(24) + 1);
                                                                                    cr_cmp_u(ctx, 0, R(24), 0x3u);
                                                                                    NV_R(25, R(25) + 4);
                                                                                    STFS(R(26) + 140, 0);
                                                                                    NV_R(26, R(26) + 4);
                                                                                    if (!CR_BIT(ctx, 0)) break;
                                                                                    GM_LOOP();
                                                                                }
                                                                                R(0) = gm_u32(R(30) + 284);
                                                                                R(4) = 0;
                                                                                gm_set_u32(R(30) + 176, R(4));
                                                                                R(3) = D_803314C0;
                                                                                R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
                                                                                LFS(1, F_1_DF40);
                                                                                R(3) = R(3) + R(0);
                                                                                LFS(0, R(30) + 296);
                                                                                R(0) = gm_u32(R(3) + 12);
                                                                                FS(1, F(1) - F(0));
                                                                                LFS(0, F_0_95);
                                                                                gm_set_u32(R(30) + 184, R(0));
                                                                                LFS(2, R(30) + 292);
                                                                                gm_set_u32(R(30) + 180, R(4));
                                                                                cr_fcmp(ctx, 0, F(1), F(0));
                                                                                R(0) = gm_u32(R(3) + 16);
                                                                                gm_set_u32(R(30) + 188, R(0));
                                                                                gm_set_u32(R(30) + 212, R(4));
                                                                                R(0) = gm_u32(R(3) + 20);
                                                                                gm_set_u32(R(30) + 224, R(0));
                                                                                gm_set_u32(R(30) + 216, R(4));
                                                                                R(0) = gm_u32(R(3) + 24);
                                                                                gm_set_u32(R(30) + 228, R(0));
                                                                                gm_set_u32(R(30) + 220, R(4));
                                                                                R(0) = gm_u32(R(3) + 28);
                                                                                gm_set_u32(R(30) + 232, R(0));
                                                                                STFS(R(30) + 248, 2);
                                                                                STFS(R(30) + 264, 1);
                                                                                if (CR_BIT(ctx, 1)) STFS(R(30) + 264, 0);
                                                                                LFS(0, F_0_DF3C);
                                                                                R(3) = 1;
                                                                                STFS(R(30) + 252, 0);
                                                                                STFS(R(30) + 256, 0);
                                                                                STFS(R(30) + 260, 0);
                                                                                R(11) = R(1) + 48;
                                                                                return;
                                                                            }
                                                                        }
                                                                        R(3) = 0;
                                                                        R(11) = R(1) + 48;
                                                                        return;
                                                                    }
                                                                }
                                                                R(3) = 0;
                                                                R(11) = R(1) + 48;
                                                                return;
                                                            }
                                                        }
                                                        R(3) = 0;
                                                        R(11) = R(1) + 48;
                                                        return;
                                                    }
                                                }
                                                R(3) = 0;
                                                R(11) = R(1) + 48;
                                                return;
                                            }
                                        }
                                        R(3) = 0;
                                        R(11) = R(1) + 48;
                                        return;
                                    }
                                }
                                R(3) = 0;
                                R(11) = R(1) + 48;
                                return;
                            }
                        }
                        R(3) = 0;
                    } else {
                        R(3) = 0;
                    }
                } else {
                    R(3) = 0;
                }
                R(11) = R(1) + 48;
                return;
            }
        }
        R(3) = 0;
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 48;
}

/* 0x801A55C0 (by use); called from fn_8026B1F0, fn_8026B240, fn_8026B370, fn_8026B6D0, fn_8026B750,
 * fn_8026B900 */
static void axfx_a55c0(GM_CTX) {
    GM_FN(0x801A55C0u);   /* (no LR saved: r0 stays as the body leaves it) */
    LFS(1, F_32);
    LFS(0, R(3) + 56);
    FS(0, F(1) * F(0));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(R(1) + 12);
    R(3) = (int32_t)R(0) * 12;
}

/* 0x801A55F0 (by use); called from fn_801A58C0, fn_8026B240, fn_8026B750 */
static void axfx_a55f0(GM_CTX) {
    I2_FN(0x801A55F0u);
    NV_R(30, R(3));
    BL(0x801A5610u, hle_OSDisableInterrupts);
    LFS(1, R(30) + 56);
    NV_R(29, 1);
    LFS(0, F_0_DFBC);
    NV_R(31, R(3));
    gm_set_u32(R(30) + 52, R(29));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_32);
        FS(1, F(0) * F(1));
        BL(0x801A56CCu, hle___cvt_fp2unsigned);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 20, R(3));
        if (CR_BIT(ctx, 2)) gm_set_u32(R(30) + 20, R(29));
        R(0) = gm_u32(R(30) + 20);
        R(12) = gm_u32(D_804294C0);
        R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        ctx->ctr = R(12);
        { ctx->lr = 0x801A56F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 0, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 20);
            R(12) = gm_u32(D_804294C0);
            R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            ctx->ctr = R(12);
            { ctx->lr = 0x801A5718u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(R(30) + 4, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 20);
                R(12) = gm_u32(D_804294C0);
                R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                ctx->ctr = R(12);
                { ctx->lr = 0x801A5740u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                gm_set_u32(R(30) + 8, R(3));
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
            } else {
                R(0) = 0;
            }
        } else {
            R(0) = 0;
        }
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30);
            BL(0x801A57F0u, hle_fn_801A5E90);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 52);
                R(3) = R(31);
                R(0) = R(0) | 0x2u;
                R(0) = R(0) & 0xFFFFFFFEu;
                gm_set_u32(R(30) + 52, R(0));
                BL(0x801A58A0u, hle_OSRestoreInterrupts);
                R(3) = 1;
            } else {
                BL(0x801A57FCu, hle_OSDisableInterrupts);
                R(4) = gm_u32(R(30) + 0);
                NV_R(29, R(3));
                R(0) = gm_u32(R(30) + 52);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                R(0) = R(0) | 0x1u;
                gm_set_u32(R(30) + 52, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(D_804294C4);
                    R(3) = R(4);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801A5828u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 0;
                    gm_set_u32(R(30) + 0, R(0));
                }
                R(3) = gm_u32(R(30) + 4);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(D_804294C4);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801A5848u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 0;
                    gm_set_u32(R(30) + 4, R(0));
                }
                R(3) = gm_u32(R(30) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(D_804294C4);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801A5868u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 0;
                    gm_set_u32(R(30) + 8, R(0));
                }
                R(3) = R(29);
                BL(0x801A5878u, hle_OSRestoreInterrupts);
                R(3) = R(31);
                BL(0x801A5880u, hle_OSRestoreInterrupts);
                R(3) = 0;
            }
        } else {
            BL(0x801A575Cu, hle_OSDisableInterrupts);
            R(4) = gm_u32(R(30) + 0);
            NV_R(29, R(3));
            R(0) = gm_u32(R(30) + 52);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(0) = R(0) | 0x1u;
            gm_set_u32(R(30) + 52, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(D_804294C4);
                R(3) = R(4);
                ctx->ctr = R(12);
                { ctx->lr = 0x801A5788u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                gm_set_u32(R(30) + 0, R(0));
            }
            R(3) = gm_u32(R(30) + 4);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(D_804294C4);
                ctx->ctr = R(12);
                { ctx->lr = 0x801A57A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                gm_set_u32(R(30) + 4, R(0));
            }
            R(3) = gm_u32(R(30) + 8);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(D_804294C4);
                ctx->ctr = R(12);
                { ctx->lr = 0x801A57C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                gm_set_u32(R(30) + 8, R(0));
            }
            R(3) = R(29);
            BL(0x801A57D8u, hle_OSRestoreInterrupts);
            R(3) = R(31);
            BL(0x801A57E0u, hle_OSRestoreInterrupts);
            R(3) = 0;
        }
    } else {
        BL(0x801A5634u, hle_OSDisableInterrupts);
        R(4) = gm_u32(R(30) + 0);
        NV_R(29, R(3));
        R(0) = gm_u32(R(30) + 52);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(0) = R(0) | 0x1u;
        gm_set_u32(R(30) + 52, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(D_804294C4);
            R(3) = R(4);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A5660u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u32(R(30) + 0, R(0));
        }
        R(3) = gm_u32(R(30) + 4);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(D_804294C4);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A5680u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u32(R(30) + 4, R(0));
        }
        R(3) = gm_u32(R(30) + 8);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(D_804294C4);
            ctx->ctr = R(12);
            { ctx->lr = 0x801A56A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u32(R(30) + 8, R(0));
        }
        R(3) = R(29);
        BL(0x801A56B0u, hle_OSRestoreInterrupts);
        R(3) = R(31);
        BL(0x801A56B8u, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x801A5B60 (by use); called from fn_8026B300, fn_8026B880 */
static void axfx_a5b60(GM_CTX) {
    I2_FN(0x801A5B60u);
    NV_R(30, R(3));
    BL(0x801A5B7Cu, hle_OSDisableInterrupts);
    R(4) = gm_u32(R(30) + 0);
    NV_R(31, R(3));
    R(0) = gm_u32(R(30) + 52);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(30) + 52, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(D_804294C4);
        R(3) = R(4);
        ctx->ctr = R(12);
        { ctx->lr = 0x801A5BA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(30) + 0, R(0));
    }
    R(3) = gm_u32(R(30) + 4);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(D_804294C4);
        ctx->ctr = R(12);
        { ctx->lr = 0x801A5BC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(30) + 4, R(0));
    }
    R(3) = gm_u32(R(30) + 8);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(D_804294C4);
        ctx->ctr = R(12);
        { ctx->lr = 0x801A5BE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(30) + 8, R(0));
    }
    R(3) = R(31);
    BL(0x801A5BF8u, hle_OSRestoreInterrupts);
}

/* 0x801A5E90 (by use); called from fn_801A55F0, fn_801A5A50 */
static void axfx_a5e90(GM_CTX) {
    I2_FN(0x801A5E90u);
    NV_R(31, R(3));
    LFS(1, R(3) + 60);
    LFS(0, R(3) + 56);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        LFS(0, R(3) + 64);
        LFS(2, F_0_DFBC);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            LFS(1, F_1_DFC0);
            cr_fcmp(ctx, 0, F(0), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(3) + 68);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (!CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 1)) {
                        LFS(0, R(3) + 80);
                        cr_fcmp(ctx, 0, F(0), F(2));
                        if (!CR_BIT(ctx, 0)) {
                            cr_fcmp(ctx, 0, F(0), F(1));
                            if (!CR_BIT(ctx, 1)) {
                                LFS(0, R(3) + 84);
                                cr_fcmp(ctx, 0, F(0), F(2));
                                if (!CR_BIT(ctx, 0)) {
                                    cr_fcmp(ctx, 0, F(0), F(1));
                                    if (!CR_BIT(ctx, 1)) {
                                        R(4) = gm_u32(R(3) + 0);
                                        if (CMPS(R(4), 0) != 0) {
                                            R(0) = gm_u32(R(3) + 4);
                                            if (CMPS(R(0), 0) != 0) {
                                                R(0) = gm_u32(R(3) + 8);
                                                if (CMPS(R(0), 0) != 0) {
                                                    R(0) = gm_u32(R(31) + 20);
                                                    R(3) = R(4);
                                                    R(4) = 0;
                                                    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                                                    BL(0x801A5F88u, hle_memset);
                                                    R(0) = gm_u32(R(31) + 20);
                                                    R(4) = 0;
                                                    R(3) = gm_u32(R(31) + 4);
                                                    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                                                    BL(0x801A5F9Cu, hle_memset);
                                                    R(0) = gm_u32(R(31) + 20);
                                                    R(4) = 0;
                                                    R(3) = gm_u32(R(31) + 8);
                                                    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                                                    BL(0x801A5FB0u, hle_memset);
                                                    LFS(1, F_32);
                                                    LFS(0, R(31) + 60);
                                                    FS(1, F(1) * F(0));
                                                    BL(0x801A5FC0u, hle___cvt_fp2unsigned);
                                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                                    gm_set_u32(R(31) + 16, R(3));
                                                    if (CR_BIT(ctx, 2)) {
                                                        R(0) = 1;
                                                        gm_set_u32(R(31) + 16, R(0));
                                                    }
                                                    LFS(1, F_128);
                                                    R(0) = 0;
                                                    LFS(0, R(31) + 64);
                                                    LFS(2, F_1_DFC0);
                                                    FS(3, F(1) * F(0));
                                                    LFS(1, R(31) + 68);
                                                    LFS(0, D_0_0046875);
                                                    FS(2, F(2) - F(1));
                                                    gm_set_u32(R(31) + 12, R(0));
                                                    ctx->f[1].u = fctiw_bits(F(3), 1);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
                                                    cr_fcmp(ctx, 0, F(2), F(0));
                                                    R(0) = gm_u32(R(1) + 12);
                                                    gm_set_u32(R(31) + 24, R(0));
                                                    if (CR_BIT(ctx, 1)) FMR(2, 0);
                                                    LFS(3, F_128);
                                                    R(5) = 0;
                                                    LFS(1, R(31) + 80);
                                                    R(3) = 1;
                                                    LFS(0, R(31) + 84);
                                                    FS(2, F(3) * F(2));
                                                    FS(1, F(3) * F(1));
                                                    gm_set_u32(R(31) + 28, R(5));
                                                    FS(0, F(3) * F(0));
                                                    ctx->f[2].u = fctiw_bits(F(2), 1);
                                                    gm_set_u32(R(31) + 32, R(5));
                                                    ctx->f[1].u = fctiw_bits(F(1), 1);
                                                    ctx->f[0].u = fctiw_bits(F(0), 1);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[2].u); }
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[1].u); }
                                                    R(6) = gm_u32(R(1) + 20);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                                                    R(4) = gm_u32(R(1) + 28);
                                                    R(0) = gm_u32(R(1) + 36);
                                                    gm_set_u32(R(31) + 40, R(6));
                                                    gm_set_u32(R(31) + 36, R(5));
                                                    gm_set_u32(R(31) + 44, R(4));
                                                    gm_set_u32(R(31) + 48, R(0));
                                                } else {
                                                    R(3) = 0;
                                                }
                                            } else {
                                                R(3) = 0;
                                            }
                                        } else {
                                            R(3) = 0;
                                        }
                                        return;
                                    }
                                }
                                R(3) = 0;
                                return;
                            }
                        }
                        R(3) = 0;
                        return;
                    }
                }
                R(3) = 0;
                return;
            }
        }
        R(3) = 0;
    } else {
        R(3) = 0;
    }
}

/* 0x801A9AF0 (by use); called from fn_80175F70, fn_80176610, fn_801769B0, fn_80265330, fn_80265390 */
static void axfx_a9af0(GM_CTX) {
    gm_set_u32(D_804294C0, R(3));
    gm_set_u32(D_804294C4, R(4));
}

/* 0x801A9B00 (by use); called from fn_80176610, fn_80265330 */
static void axfx_a9b00(GM_CTX) {
    R(0) = gm_u32(D_804294C0);
    gm_set_u32(R(3) + 0, R(0));
    R(0) = gm_u32(D_804294C4);
    gm_set_u32(R(4) + 0, R(0));
}

/* ================================================================== SI
   SI, the serial interface: the device type queries (the transfers are rt_si.c's) */

/* 0x801BB3C0 GetTypeCallback; its address taken by SIInterruptHandler, GetTypeCallback, SIGetType */
static void av_GetTypeCallback(GM_CTX) {
    I2_FN(0x801BB3C0u);
    NV_R(29, rotl32(R(3), 2) & 0xFFFFFFFCu);
    NV_R(26, R(3));
    NV_R(31, TYPE);
    NV_R(27, R(4));
    R(0) = gm_u32(R(31) + R(29));
    NV_R(30, PACKET);
    R(0) = R(0) & 0xFFFFFF7Fu;
    R(0) = R(0) |R(4);
    gm_set_u32(R(31) + R(29), R(0));
    BL(0x801BB404u, hle___OSGetSystemTime);
    R(5) = rotl32(R(26), 3) & 0xFFFFFFF8u;
    R(0) = TYPETIME;
    R(5) = R(0) + R(5);
    NV_R(28, gm_u32(R(31) + R(29)));
    R(0) = R(27) & 0xFu;
    CR0(ctx, R(0));
    gm_set_u32(R(5) + 4, R(4));
    R(0) = 0x80000000u;
    R(4) = gm_u32(D_8042A7AC);
    gm_set_u32(R(5) + 0, R(3));
    { uint32_t s_ = R(26) & 63; R(6) = s_ > 31 ? 0 : R(0) >> s_; }
    R(0) = R(4) & ~R(6);
    gm_set_u32(D_8042A7AC, R(0));
    NV_R(27, R(4) &R(6));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28) & 0x18000000u;
        R(0) = R(3) + 0xF8000000u;
        if (CMPU(R(0), 0x0u) == 0) {
            R(0) = R(28) & 0x80000000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(28) & 0x4000000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(26);
                    BL(0x801BB4BCu, hle_OSGetWirelessID);
                    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                    NV_R(27, rotl32(R(3), 8) & 0xFFFF00u);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(27) & 0x100000u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 0xD00000u;
                            R(0) = D_8038F890_110;
                            R(3) = R(3) - 256;
                            R(4) = R(0) + R(29);
                            R(0) = 128;
                            R(3) = R(27) &R(3);
                            gm_set_u32(R(31) + R(29), R(0));
                            R(3) = R(3) | 0x4E100000u;
                            R(6) = R(31) + R(29);
                            gm_set_u32(R(4) + 0, R(3));
                            R(3) = R(26);
                            R(8) = FN_GETTYPECALLBACK;
                            R(5) = 3;
                            R(7) = 3;
                            R(10) = 0;
                            R(9) = 0;
                            BL(0x801BB518u, hle_SITransfer);
                            R(11) = R(1) + 32;
                            return;
                        }
                    }
                    R(0) = R(28) & 0x100000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = R(28) & 0x40000000u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0xD00000u;
                            R(3) = R(26);
                            R(0) = R(4) - 256;
                            NV_R(27, R(28) &R(0));
                            NV_R(27, R(27) | 0x100000u);
                            R(4) = rotl32(R(27), 24) & 0xFFFFu;
                            BL(0x801BB5C0u, hle_OSSetWirelessID);
                            R(0) = D_8038F890_110;
                            R(3) = TYPE;
                            R(4) = R(0) + R(29);
                            R(5) = R(27) | 0x4E000000u;
                            R(6) = R(3) + R(29);
                            R(0) = 128;
                            gm_set_u32(R(4) + 0, R(5));
                            R(3) = R(26);
                            R(8) = FN_GETTYPECALLBACK;
                            R(5) = 3;
                            gm_set_u32(R(6) + 0, R(0));
                            R(7) = 3;
                            R(10) = 0;
                            R(9) = 0;
                            BL(0x801BB604u, hle_SITransfer);
                            R(11) = R(1) + 32;
                            return;
                        }
                        R(3) = R(26);
                        R(4) = 0;
                        BL(0x801BB614u, hle_OSSetWirelessID);
                    } else {
                        R(3) = 0xD00000u;
                        R(0) = R(3) - 256;
                        R(3) = R(28) &R(0);
                        R(0) = R(27) &R(0);
                        if (CMPU(R(0), R(3)) != 0) {
                            R(0) = R(27) & 0x100000u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                NV_R(27, R(3) | 0x100000u);
                                R(3) = R(26);
                                R(4) = rotl32(R(27), 24) & 0xFFFFu;
                                BL(0x801BB554u, hle_OSSetWirelessID);
                            }
                            R(0) = D_8038F890_110;
                            R(3) = TYPE;
                            R(4) = R(0) + R(29);
                            R(5) = R(27) | 0x4E000000u;
                            R(6) = R(3) + R(29);
                            R(0) = 128;
                            gm_set_u32(R(4) + 0, R(5));
                            R(3) = R(26);
                            R(8) = FN_GETTYPECALLBACK;
                            R(5) = 3;
                            gm_set_u32(R(6) + 0, R(0));
                            R(7) = 3;
                            R(10) = 0;
                            R(9) = 0;
                            BL(0x801BB598u, hle_SITransfer);
                            R(11) = R(1) + 32;
                            return;
                        }
                    }
                    NV_R(28, gm_u32(R(31) + R(29)));
                    R(3) = rotl32(R(26), 4) & 0xFFFFFFF0u;
                    R(0) = D_8038F890_120;
                    NV_R(29, 0);
                    NV_R(30, R(0) + R(3));
                    NV_R(27, 0);
                    for (;;) {
                        R(12) = gm_u32(R(30) + 0);
                        if (CMPS(R(12), 0) != 0) {
                            R(3) = R(26);
                            R(4) = R(28);
                            gm_set_u32(R(30) + 0, R(27));
                            ctx->ctr = R(12);
                            { ctx->lr = 0x801BB64Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        NV_R(29, R(29) + 1);
                        NV_R(30, R(30) + 4);
                        if (CMPS(R(29), 4) >= 0) {
                            R(11) = R(1) + 32;
                            return;
                        }
                        GM_LOOP();
                    }
                }
            }
        }
    }
    R(3) = R(26);
    R(4) = 0;
    BL(0x801BB468u, hle_OSSetWirelessID);
    NV_R(28, gm_u32(R(31) + R(29)));
    R(3) = rotl32(R(26), 4) & 0xFFFFFFF0u;
    R(0) = R(30) + 480;
    NV_R(29, 0);
    NV_R(30, R(0) + R(3));
    NV_R(27, 0);
    for (;;) {
        R(12) = gm_u32(R(30) + 0);
        if (CMPS(R(12), 0) != 0) {
            R(3) = R(26);
            R(4) = R(28);
            gm_set_u32(R(30) + 0, R(27));
            ctx->ctr = R(12);
            { ctx->lr = 0x801BB4A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 4) >= 0) {
            R(11) = R(1) + 32;
            return;
        }
        GM_LOOP();
    }
}

/* 0x801BB680 SIGetType; called from SIInit */
static void av_SIGetType(GM_CTX) {
    I2_FN(0x801BB680u);
    NV_R(27, R(3));
    BL(0x801BB69Cu, hle_OSDisableInterrupts);
    R(6) = rotl32(R(27), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(27), 3) & 0xFFFFFFF8u;
    R(5) = TYPE;
    R(4) = TYPETIME;
    NV_R(28, gm_u32(R(5) + R(6)));
    NV_R(30, R(5) + R(6));
    NV_R(29, R(3));
    NV_R(31, R(4) + R(0));
    BL(0x801BB6C8u, hle___OSGetSystemTime);
    R(6) = gm_u32(R(31) + 4);
    R(0) = gm_u32(R(31) + 0);
    R(5) = SI;
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(4)) + 1; R(8) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(4) = gm_u32(SI_4);
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(3)) + ctx->xer_ca; R(7) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(3) = 128;
    { uint32_t s_ = R(27) & 63; int32_t v_ = (int32_t)R(3); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = GM_HA(D_800000F8);
        R(3) = 0x10620000u;
        R(5) = gm_u32(D_800000F8);
        R(6) = R(3) + 19923;
        R(0) = 0;
        R(4) = R(7) ^ 0x80000000u;
        R(3) = rotl32(R(5), 30) & 0x3FFFFFFFu;
        R(3) = ((uint64_t)R(6) * R(3)) >> 32;
        R(0) = R(0) ^ 0x80000000u;
        R(5) = rotl32(R(3), 26) & 0x3FFFFFFu;
        R(3) = (int32_t)R(5) * 50;
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(8)) + (uint32_t)(R(3)) + 1; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(4)) + (uint32_t)(R(0)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(0)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(4) = (uint32_t)-(int32_t)R(4);
        CR0(ctx, R(4));
        if (CR_BIT(ctx, 2)) {
            if (CMPU(R(28), 0x8u) != 0) {
                R(3) = R(29);
                BL(0x801BB774u, hle_OSRestoreInterrupts);
                R(3) = R(28);
                R(11) = R(1) + 32;
                return;
            }
        }
        R(3) = (int32_t)R(5) * 75;
        R(0) = 0;
        R(4) = R(7) ^ 0x80000000u;
        R(0) = R(0) ^ 0x80000000u;
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(8)) + (uint32_t)(R(3)) + 1; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(4)) + (uint32_t)(R(0)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(0)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(4) = (uint32_t)-(int32_t)R(4);
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 128;
            gm_set_u32(R(30) + 0, R(0));
            NV_R(28, 128);
        } else {
            R(0) = 128;
            gm_set_u32(R(30) + 0, R(0));
        }
    } else {
        if (CMPU(R(28), 0x8u) != 0) {
            BL(0x801BB700u, hle___OSGetSystemTime);
            gm_set_u32(R(31) + 4, R(4));
            gm_set_u32(R(31) + 0, R(3));
            R(3) = R(29);
            BL(0x801BB710u, hle_OSRestoreInterrupts);
            R(3) = R(28);
            R(11) = R(1) + 32;
            return;
        }
        gm_set_u32(R(30) + 0, R(3));
        NV_R(28, 128);
    }
    BL(0x801BB7BCu, hle___OSGetSystemTime);
    gm_set_u32(R(31) + 4, R(4));
    R(4) = 0x431C0000u;
    R(9) = R(4) - 8573;
    gm_set_u32(R(31) + 0, R(3));
    R(5) = GM_HA(D_800000F8);
    R(3) = R(27);
    R(6) = R(30);
    R(0) = gm_u32(D_800000F8);
    R(8) = FN_GETTYPECALLBACK;
    R(4) = D_8042A7A8;
    R(5) = 1;
    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
    R(7) = 3;
    R(0) = ((uint64_t)R(9) * R(0)) >> 32;
    R(9) = 0;
    R(10) = rotl32(R(0), 17) & 0x1FFFFu;
    R(0) = rotl32(R(0), 23) & 0x7FFFC0u;
    R(0) = R(0) + R(10);
    R(10) = rotl32(R(0), 29) & 0x1FFFFFFFu;
    BL(0x801BB810u, hle_SITransfer);
    R(3) = R(29);
    BL(0x801BB818u, hle_OSRestoreInterrupts);
    R(3) = R(28);
    R(11) = R(1) + 32;
}

/* 0x801BB920 (by use); called from fn_801BBBD0 */
static void si_bb920(GM_CTX) {
    R(3) = gm_u32(SAMPLINGRATE);
    hle_SISetSamplingRate(ctx, base);
}

/* ================================================================== DB
   DB, the debugger interface: DBInit, the exception mark, DBPrintf */

/* 0x801BB930 DBInit; called from __start */
static void av_DBInit(GM_CTX) {
    R(4) = GM_HA(D_80000040);
    R(0) = D_80000040;
    gm_set_u32(__DBINTERFACE, R(0));
    R(3) = FN___DBEXCEPTIONDESTINATION;
    R(3) = R(3) + 0x80000000u;
    gm_set_u32(D_80000048, R(3));
    R(0) = 1;
    gm_set_u32(DBVERBOSE, R(0));
}

/* 0x801BB9C0 __DBIsExceptionMarked; called from OSExceptionInit */
static void av_DBIsExceptionMarked(GM_CTX) {
    R(4) = gm_u32(__DBINTERFACE);
    R(0) = 1;
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(3) = gm_u32(R(4) + 4);
    R(3) = R(3) &R(0);
}

/* 0x801BB9E0 DBPrintf; called from OSExceptionInit, __OSCacheInit, __OSContextInit */
static void av_DBPrintf(GM_CTX) {
    GM_FN(0x801BB9E0u);   /* (no LR saved: r0 stays as the body leaves it) */
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (uint32_t)(R(1) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    gm_set_u32(R(1) + 8, R(3));
    gm_set_u32(R(1) + 12, R(4));
    gm_set_u32(R(1) + 16, R(5));
    gm_set_u32(R(1) + 20, R(6));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(10));
}

/* ================================================================== VI
   VI, the video interface: the timing tables, the retrace wait, the frame buffers, the display position,
   dimming, the encoder settings (the retrace and the encoder's I2C are rt_vi.c's) */

/* 0x801BC3E0 (by use); called from OSFatal, fn_80234720, fn_80234860, fn_802BAC70 */
static void vi_bc3e0(GM_CTX) {
    I2_FN(0x801BC3E0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(D_8042A840));
    BL(0x801BC400u, hle_OSDisableInterrupts);
    gm_set_u32(D_8042A840, R(30));
    BL(0x801BC408u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801BC480 (by use); called from fn_801BC5A0, fn_801BC7A0, fn_801BD280 */
static void vi_bc480(GM_CTX) {
    if (CMPU(R(3), 0x22u) <= 0) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = JUMPTABLE_80340374;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x801BC4A0u: {
            R(3) = D_803400B0;
            return;
        }
        case 0x801BC4ACu: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_26;
            return;
        }
        case 0x801BC4BCu: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_4C;
            return;
        }
        case 0x801BC4CCu: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_72;
            return;
        }
        case 0x801BC4DCu: {
            R(3) = D_803400B0;
            return;
        }
        case 0x801BC4E8u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_26;
            return;
        }
        case 0x801BC4F8u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_98;
            return;
        }
        case 0x801BC508u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_BE;
            return;
        }
        case 0x801BC518u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_E4;
            return;
        }
        case 0x801BC528u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_10A;
            return;
        }
        case 0x801BC538u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_4C;
            return;
        }
        case 0x801BC548u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_72;
            return;
        }
        case 0x801BC558u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_130;
            return;
        }
        case 0x801BC568u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_156;
            return;
        }
        case 0x801BC578u: {
            R(3) = D_803400B0;
            R(3) = D_803400B0_17C;
            return;
        }
        case 0x801BC588u: {
            R(3) = gm_u32(D_8042A814);
            return;
        }
        case 0x801BC590u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(3) = 0;
}

/* 0x801BCCF0 VIWaitForRetrace; called from fn_800DE970, fn_80108C60, fn_801B8160, fn_802B7F80, fn_802BAD00,
 * fn_802BB660, fn_802BBE30, fn_802BD4A0 */
static void av_VIWaitForRetrace(GM_CTX) {
    I2_FN(0x801BCCF0u);
    BL(0x801BCD08u, hle_OSDisableInterrupts);
    NV_R(31, R(3));
    NV_R(30, gm_u32(D_8042A86C));
    for (;;) {
        R(3) = D_8042A848;
        BL(0x801BCD18u, hle_OSSleepThread);
        R(0) = gm_u32(D_8042A86C);
        if (CMPU(R(30), R(0)) != 0) {
            R(3) = R(31);
            BL(0x801BCD2Cu, hle_OSRestoreInterrupts);
            return;
        }
        GM_LOOP();
    }
}

/* 0x801BCD50 (by use); called from fn_801BD280, fn_801BD950, VISetNextFrameBuffer */
static void vi_bcd50(GM_CTX) {
    GM_FN(0x801BCD50u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(8) = gm_u8(R(3) + 44);
    R(0) = gm_u16(R(3) + 14);
    NV_R(31, rotl32(R(8), 5) & 0xFFFFFFE0u);
    R(11) = gm_u32(R(3) + 32);
    R(8) = (int32_t)R(31) * (int32_t)R(0);
    R(9) = gm_u16(R(3) + 22);
    R(10) = gm_u32(R(3) + 48);
    cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
    R(0) = rotl32(R(9), 1) & 0xFFFFFFE0u;
    R(12) = gm_u16(R(3) + 10);
    R(0) = R(10) + R(0);
    R(9) = R(8) + R(0);
    gm_set_u32(R(4) + 0, R(9));
    if (!CR_BIT(ctx, 2)) R(9) = R(9) + R(31);
    R(8) = rotl32(R(12), 1) & 0x1u;
    R(0) = R(12) & 0x1u;
    R(0) = R(0) ^R(8);
    gm_set_u32(R(5) + 0, R(9));
    R(0) = R(0) - R(8);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(4) + 0);
        gm_set_u32(R(4) + 0, R(9));
        gm_set_u32(R(5) + 0, R(0));
    }
    R(0) = gm_u32(R(4) + 0);
    R(0) = R(0) & 0x3FFFFFFFu;
    gm_set_u32(R(4) + 0, R(0));
    R(0) = gm_u32(R(5) + 0);
    R(0) = R(0) & 0x3FFFFFFFu;
    gm_set_u32(R(5) + 0, R(0));
    R(0) = gm_u32(R(3) + 68);
    if (CMPS(R(0), 0) != 0) {
        R(8) = gm_u8(R(3) + 44);
        R(0) = gm_u16(R(3) + 14);
        NV_R(31, rotl32(R(8), 5) & 0xFFFFFFE0u);
        R(11) = gm_u32(R(3) + 32);
        R(8) = (int32_t)R(31) * (int32_t)R(0);
        R(9) = gm_u16(R(3) + 22);
        R(10) = gm_u32(R(3) + 72);
        cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
        R(0) = rotl32(R(9), 1) & 0xFFFFFFE0u;
        R(12) = gm_u16(R(3) + 10);
        R(0) = R(10) + R(0);
        R(9) = R(8) + R(0);
        gm_set_u32(R(6) + 0, R(9));
        if (!CR_BIT(ctx, 2)) R(9) = R(9) + R(31);
        R(8) = rotl32(R(12), 1) & 0x1u;
        R(0) = R(12) & 0x1u;
        R(0) = R(0) ^R(8);
        gm_set_u32(R(7) + 0, R(9));
        R(0) = R(0) - R(8);
        if (CMPS(R(0), 1) == 0) {
            R(0) = gm_u32(R(6) + 0);
            gm_set_u32(R(6) + 0, R(9));
            gm_set_u32(R(7) + 0, R(0));
        }
        R(0) = gm_u32(R(6) + 0);
        R(0) = R(0) & 0x3FFFFFFFu;
        gm_set_u32(R(6) + 0, R(0));
        R(0) = gm_u32(R(7) + 0);
        R(0) = R(0) & 0x3FFFFFFFu;
        gm_set_u32(R(7) + 0, R(0));
    }
    R(0) = gm_u32(R(4) + 0);
    R(8) = 0x1000000u;
    if (CMPU(R(0), R(8)) >= 0) {
        R(10) = 1;
    } else {
        R(0) = gm_u32(R(5) + 0);
        if (CMPU(R(0), R(8)) >= 0) {
            R(10) = 1;
        } else {
            R(0) = gm_u32(R(6) + 0);
            if (CMPU(R(0), R(8)) >= 0) {
                R(10) = 1;
            } else {
                R(0) = gm_u32(R(7) + 0);
                if (CMPU(R(0), R(8)) >= 0) {
                    R(10) = 1;
                } else {
                    R(10) = 0;
                }
            }
        }
    }
    if (CMPS(R(10), 0) != 0) {
        R(0) = gm_u32(R(4) + 0);
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u32(R(4) + 0, R(0));
        R(0) = gm_u32(R(5) + 0);
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u32(R(5) + 0, R(0));
        R(0) = gm_u32(R(6) + 0);
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u32(R(6) + 0, R(0));
        R(0) = gm_u32(R(7) + 0);
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u32(R(7) + 0, R(0));
    }
    R(0) = gm_u32(D_8042A7F8);
    R(11) = gm_u32(R(4) + 0);
    R(8) = D_8038FA68;
    R(4) = gm_u32(D_8042A7FC);
    R(9) = R(0) | 0x10000u;
    gm_set_u32(D_8042A7FC, R(4));
    R(4) = rotl32(R(10), 12) & 0xFFFFF000u;
    R(0) = rotl32(R(11), 16) & 0xFFFFu;
    gm_set_u32(D_8042A7F8, R(9));
    R(10) = R(4) |R(0);
    R(0) = gm_u32(D_8042A7F8);
    gm_set_u16(D_8038FA68_1E, R(11));
    R(4) = gm_u32(D_8042A7FC);
    R(0) = R(0) | 0x20000u;
    R(9) = gm_u8(R(3) + 60);
    gm_set_u32(D_8042A7FC, R(4));
    R(9) = rotl32(R(9), 8) & 0xFFFFFF00u;
    R(4) = R(10) |R(9);
    gm_set_u32(D_8042A7F8, R(0));
    gm_set_u16(D_8038FA68_1C, R(4));
    R(0) = gm_u32(D_8042A7F8);
    R(5) = gm_u32(R(5) + 0);
    R(4) = gm_u32(D_8042A7FC);
    R(0) = R(0) | 0x1000u;
    gm_set_u32(D_8042A7FC, R(4));
    gm_set_u32(D_8042A7F8, R(0));
    R(0) = gm_u32(D_8042A7F8);
    R(4) = gm_u32(D_8042A7FC);
    gm_set_u16(D_8038FA68_26, R(5));
    R(5) = rotl32(R(5), 16) & 0xFFFFu;
    R(0) = R(0) | 0x2000u;
    gm_set_u32(D_8042A7FC, R(4));
    gm_set_u16(D_8038FA68_24, R(5));
    gm_set_u32(D_8042A7F8, R(0));
    R(0) = gm_u32(R(3) + 68);
    if (CMPS(R(0), 0) != 0) {
        R(6) = gm_u32(R(6) + 0);
        R(3) = 0x10000u;
        R(4) = gm_u32(D_8042A7F8);
        R(0) = R(3) - 32768;
        R(3) = gm_u32(D_8042A7FC);
        R(5) = rotl32(R(6), 16) & 0xFFFFu;
        gm_set_u32(D_8042A7FC, R(3));
        R(3) = R(4) | 0x4000u;
        gm_set_u32(D_8042A7F8, R(3));
        R(3) = gm_u32(D_8042A7F8);
        R(4) = gm_u32(D_8042A7FC);
        gm_set_u16(D_8038FA68_22, R(6));
        R(0) = R(3) |R(0);
        gm_set_u32(D_8042A7FC, R(4));
        gm_set_u32(D_8042A7F8, R(0));
        R(0) = gm_u32(D_8042A7F8);
        gm_set_u16(D_8038FA68_20, R(5));
        R(3) = gm_u32(D_8042A7FC);
        R(0) = R(0) | 0x400u;
        R(4) = gm_u32(R(7) + 0);
        gm_set_u16(D_8038FA68_2A, R(4));
        R(4) = rotl32(R(4), 16) & 0xFFFFu;
        gm_set_u32(D_8042A7FC, R(3));
        gm_set_u32(D_8042A7F8, R(0));
        R(0) = gm_u32(D_8042A7F8);
        R(3) = gm_u32(D_8042A7FC);
        gm_set_u16(D_8038FA68_28, R(4));
        R(0) = R(0) | 0x800u;
        gm_set_u32(D_8042A7FC, R(3));
        gm_set_u32(D_8042A7F8, R(0));
    }
}

/* 0x801BD000 (by use); called from fn_801BD280 */
static void vi_bd000(GM_CTX) {
    R(7) = gm_u32(D_8042A7F8);
    R(0) = gm_u16(R(3) + 26);
    R(9) = D_8038FA68;
    R(8) = gm_u32(D_8042A7FC);
    R(6) = D_8038FAE0;
    gm_set_u16(D_8038FA68_6, R(0));
    R(0) = gm_u32(D_8038FAE0_28);
    R(6) = R(7) | 0x10000000u;
    gm_set_u32(D_8042A7FC, R(8));
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    gm_set_u32(D_8042A7F8, R(6));
    R(0) = gm_u32(D_8042A7F8);
    R(7) = gm_u8(R(3) + 30);
    R(8) = gm_u8(R(3) + 29);
    R(0) = R(0) | 0x20000000u;
    R(6) = gm_u32(D_8042A7FC);
    gm_set_u32(D_8042A7FC, R(6));
    R(7) = (rotl32(R(8), 8) & 0xFF00u) | (R(7) & ~0xFF00u);
    gm_set_u16(D_8038FA68_4, R(7));
    gm_set_u32(D_8042A7F8, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 32);
        { uint32_t a_ = R(5); R(6) = 0x2D0u - a_; ctx->xer_ca = 0x2D0u >= a_; }
        R(7) = gm_u8(R(3) + 31);
        R(5) = R(4) + R(0);
        R(4) = R(4) + R(7);
        R(0) = R(5) + 40;
        R(7) = R(4) - 40;
        R(8) = R(0) - R(6);
    } else {
        R(4) = gm_u8(R(3) + 31);
        R(8) = gm_u16(R(3) + 32);
        R(7) = R(4) + 172;
    }
    R(0) = gm_u32(D_8042A7F8);
    R(6) = gm_u8(R(3) + 28);
    R(4) = rotl32(R(7), 7) & 0xFF80u;
    R(3) = gm_u32(D_8042A7FC);
    R(0) = R(0) | 0x4000000u;
    gm_set_u32(D_8042A7FC, R(3));
    R(3) = rotl32(R(7), 23) & 0x7FFFFFu;
    R(6) = R(6) |R(4);
    R(5) = D_8038FA68;
    gm_set_u32(D_8042A7F8, R(0));
    R(0) = rotl32(R(8), 1) & 0xFFFFFFFEu;
    R(4) = R(3) |R(0);
    R(0) = gm_u32(D_8042A7F8);
    R(3) = gm_u32(D_8042A7FC);
    gm_set_u16(D_8038FA68_A, R(6));
    R(0) = R(0) | 0x8000000u;
    gm_set_u32(D_8042A7FC, R(3));
    gm_set_u16(D_8038FA68_8, R(4));
    gm_set_u32(D_8042A7F8, R(0));
}

/* 0x801BD0E0 (by use); called from fn_801BD280, fn_801BD950, fn_801BDE50 */
static void vi_bd0e0(GM_CTX) {
    GM_FN(0x801BD0E0u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(11) = D_8038FAE0;
    R(12) = gm_u32(R(1) + 24);
    R(11) = gm_u32(D_8038FAE0_24);
    R(0) = R(11) - 2;
    if (CMPU(R(0), 0x1u) > 0) {
        R(11) = 2;
        NV_R(30, 1);
    } else {
        R(11) = 1;
        NV_R(30, 2);
    }
    NV_R(31, rotl32(R(3), 1) & 0x1u);
    R(0) = R(3) & 0x1u;
    R(0) = R(0) ^R(31);
    R(0) = R(0) - R(31);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = (int32_t)R(11) * (int32_t)R(6);
        R(0) = R(0) - R(4);
        R(0) = R(0) - R(3);
        NV_R(31, (int32_t)R(30) * (int32_t)R(0));
        R(3) = (int32_t)R(30) * (int32_t)R(3);
        R(6) = R(10) + R(31);
        R(6) = R(6) & 0xFFFFu;
        R(0) = R(8) + R(3);
        R(3) = R(7) + R(3);
        R(7) = R(9) + R(31);
        R(0) = R(0) & 0xFFFFu;
        R(3) = R(3) & 0xFFFFu;
        R(7) = R(7) & 0xFFFFu;
    } else {
        R(0) = (int32_t)R(11) * (int32_t)R(6);
        R(0) = R(0) - R(4);
        R(0) = R(0) - R(3);
        NV_R(31, (int32_t)R(30) * (int32_t)R(0));
        R(3) = (int32_t)R(30) * (int32_t)R(3);
        R(6) = R(9) + R(31);
        R(6) = R(6) & 0xFFFFu;
        R(0) = R(7) + R(3);
        R(7) = R(10) + R(31);
        R(3) = R(8) + R(3);
        R(0) = R(0) & 0xFFFFu;
        R(7) = R(7) & 0xFFFFu;
        R(3) = R(3) & 0xFFFFu;
    }
    R(4) = divw((int32_t)R(4), (int32_t)R(11));
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    R(11) = R(4) & 0xFFFFu;
    if (!CR_BIT(ctx, 2)) {
        R(4) = rotl32(R(11), 1) & 0x1FFFEu;
        R(6) = R(6) + 2;
        R(8) = R(4) - 2;
        R(11) = 0;
        R(4) = R(7) + 2;
        R(6) = R(6) & 0xFFFFu;
        R(0) = R(0) + R(8);
        R(3) = R(3) + R(8);
        R(7) = R(4) & 0xFFFFu;
        R(0) = R(0) & 0xFFFFu;
        R(3) = R(3) & 0xFFFFu;
    }
    R(8) = gm_u32(D_8042A7F8);
    R(4) = 0x80000000u;
    R(9) = gm_u32(D_8042A7FC);
    R(10) = GM_HA(D_8038FAE0);
    gm_set_u32(D_8042A7FC, R(9));
    R(4) = R(8) |R(4);
    R(8) = D_8038FA68;
    R(9) = rotl32(R(11), 4) & 0xFFFF0u;
    gm_set_u32(D_8042A7F8, R(4));
    R(9) = R(5) |R(9);
    R(4) = gm_u32(D_8042A7F8);
    R(5) = gm_u32(D_8042A7FC);
    gm_set_u32(D_8042A7FC, R(5));
    R(4) = R(4) | 0x1000000u;
    gm_set_u32(D_8042A7F8, R(4));
    R(4) = gm_u32(D_8042A7F8);
    R(5) = gm_u32(D_8042A7FC);
    gm_set_u32(D_8042A7FC, R(5));
    R(4) = R(4) | 0x2000000u;
    gm_set_u32(D_8042A7F8, R(4));
    R(4) = gm_u32(D_8042A7F8);
    R(5) = gm_u32(D_8042A7FC);
    gm_set_u32(D_8042A7FC, R(5));
    R(4) = R(4) | 0x400000u;
    gm_set_u32(D_8042A7F8, R(4));
    R(4) = gm_u32(D_8042A7F8);
    R(5) = gm_u32(D_8042A7FC);
    gm_set_u16(D_8038FA68, R(9));
    R(4) = R(4) | 0x800000u;
    gm_set_u32(D_8042A7FC, R(5));
    gm_set_u16(R(8) + 14, R(0));
    gm_set_u16(R(8) + 12, R(6));
    gm_set_u16(R(8) + 18, R(3));
    gm_set_u16(R(8) + 16, R(7));
    gm_set_u32(D_8042A7F8, R(4));
}

/* 0x801BD280 (by use); called from fn_801AF4B0, fn_80233A70, fn_802BBE30 */
static void vi_bd280(GM_CTX) {
    I2_FN(0x801BD280u);
    NV_R(30, R(3));
    NV_R(31, D_80340068);
    BL(0x801BD2A4u, hle_OSDisableInterrupts);
    R(5) = gm_u32(R(30) + 0);
    R(4) = D_8038FAE0;
    NV_R(29, R(3));
    R(0) = gm_u32(D_8038FAE0_24);
    R(3) = R(5) & 0x3u;
    if (CMPU(R(0), R(3)) != 0) {
        R(0) = 1;
        gm_set_u32(D_8042A7F0, R(0));
        gm_set_u32(D_8038FAE0_24, R(3));
    }
    R(0) = gm_u32(R(30) + 0);
    R(3) = GM_HA(D_800000CC);
    NV_R(27, gm_u32(D_800000CC));
    NV_R(28, rotl32(R(0), 30) & 0x3FFFFFFFu);
    if (CMPU(R(28), 0x4u) == 0) {
        R(0) = gm_u32(D_8042A824);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u32(D_8042A824, R(0));
            R(3) = D_80340424;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801BD308u, hle_OSReport);
            R(3) = D_80340424_2C;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801BD314u, hle_OSReport);
            R(3) = D_80340424_58;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801BD320u, hle_OSReport);
            R(3) = D_80340424_84;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801BD32Cu, hle_OSReport);
            R(3) = D_80340424_B0;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801BD338u, hle_OSReport);
            R(3) = D_80340424_DC;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801BD344u, hle_OSReport);
            R(3) = D_80340424;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801BD350u, hle_OSReport);
        }
    }
    cr_cmp_u(ctx, 0, R(27), 0x1u);
    int go1 = 0;
    if (CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        cr_cmp_u(ctx, 0, R(27), 0x5u);
        int go2 = 0;
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            cr_cmp_u(ctx, 0, R(28), 0x1u);
            int go3 = 0;
            if (CR_BIT(ctx, 2)) {
                go3 = 1;
            } else {
                if (CMPU(R(28), 0x5u) == 0) {
                    go3 = 1;
                } else {
                    go1 = 1;
                }
            }
            if (go3) {
                R(6) = R(27);
                R(7) = R(28);
                R(5) = D_80340424_108;
                R(3) = D_80429580;
                R(4) = 2651;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801BD3ACu, hle_OSPanic);
            }
        }
        if (go2) {
            if (CMPU(R(27), 0x5u) == 0) {
                if (CMPU(R(28), 0x1u) != 0) {
                    if (CMPU(R(28), 0x5u) != 0) {
                        R(6) = R(27);
                        R(7) = R(28);
                        R(5) = D_80340424_108;
                        R(3) = D_80429580;
                        R(4) = 2651;
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801BD3ACu, hle_OSPanic);
                    }
                }
            }
        }
    }
    if (go1) {
        cr_cmp_u(ctx, 0, R(27), 0x1u);
        int go4 = 0;
        if (CR_BIT(ctx, 2)) {
            go4 = 1;
        } else {
            if (CMPU(R(27), 0x5u) == 0) go4 = 1;
        }
        if (go4) {
            if (CMPU(R(28), 0x1u) != 0) {
                if (CMPU(R(28), 0x5u) != 0) {
                    R(6) = R(27);
                    R(7) = R(28);
                    R(5) = D_80340424_108;
                    R(3) = D_80429580;
                    R(4) = 2651;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x801BD3ACu, hle_OSPanic);
                }
            }
        }
    }
    if (CMPS(R(28), 0) == 0) {
        R(3) = D_8038FAE0;
        gm_set_u32(D_8038FAE0_28, R(27));
    } else {
        if (CMPU(R(28), 0x2u) != 0) {
            R(3) = D_8038FAE0;
            gm_set_u32(D_8038FAE0_28, R(28));
        } else {
            R(3) = D_8038FAE0;
            gm_set_u32(D_8038FAE0_28, R(27));
        }
    }
    R(4) = GM_HA(D_8038FAE0);
    R(0) = gm_u16(R(30) + 10);
    R(3) = D_8038FAE0;
    gm_set_u16(D_8038FAE0, R(0));
    R(0) = gm_u32(R(3) + 36);
    if (CMPU(R(0), 0x1u) != 0) {
        R(8) = gm_u16(R(30) + 12);
    } else {
        R(0) = gm_u16(R(30) + 12);
        R(8) = rotl32(R(0), 1) & 0xFFFEu;
    }
    R(6) = gm_u16(R(30) + 14);
    R(7) = D_8038FAE0;
    R(4) = gm_u16(R(30) + 4);
    R(9) = gm_u32(D_8038FAE0_24);
    R(0) = 0;
    R(5) = gm_u16(R(30) + 8);
    R(3) = gm_u32(R(30) + 20);
    cr_cmp_u(ctx, 0, R(9), 0x2u);
    gm_set_u16(D_8038FAE0_2, R(8));
    gm_set_u16(D_8038FAE0_4, R(6));
    gm_set_u16(D_8038FAE0_12, R(4));
    gm_set_u16(D_8038FAE0_14, R(5));
    gm_set_u32(D_8038FAE0_20, R(3));
    gm_set_u16(D_8038FAE0_1A, R(4));
    gm_set_u16(D_8038FAE0_1C, R(5));
    gm_set_u16(D_8038FAE0_16, R(0));
    gm_set_u16(D_8038FAE0_18, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(9), 0x3u) != 0) {
            if (CMPS(R(3), 0) == 0) R(5) = rotl32(R(5), 1) & 0xFFFEu;
        }
    }
    NV_R(30, GM_HA(D_8038FAE0));
    NV_R(31, D_8038FAE0);
    R(4) = gm_u32(R(31) + 36);
    R(0) = gm_u32(R(31) + 40);
    R(3) = R(4) - 3;
    gm_set_u16(R(31) + 6, R(5));
    R(3) = cntlzw(R(3));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = rotl32(R(3), 27) & 0x7FFFFFFu;
    gm_set_u32(R(31) + 68, R(3));
    R(3) = R(0) + R(4);
    BL(0x801BD49Cu, hle_fn_801BC480);
    R(4) = gm_u16(D_8038FAE0);
    NV_R(30, R(3));
    R(5) = gm_u16(R(31) + 4);
    R(0) = (uint32_t)(int16_t)gm_u16(D_8042A7EC);
    R(4) = (uint32_t)(int16_t)R(4);
    gm_set_u32(R(31) + 84, R(3));
    { uint32_t a_ = R(5); R(8) = 0x2D0u - a_; ctx->xer_ca = 0x2D0u >= a_; }
    R(4) = R(4) + R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(8));
    R(6) = gm_u16(R(3) + 2);
    if (!CR_BIT(ctx, 1)) {
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(8) = R(4) & ~R(0);
    }
    R(10) = (uint32_t)(int16_t)gm_u16(D_8042A7EE);
    R(5) = D_8038FAE0;
    R(7) = gm_u16(D_8038FAE0_2);
    R(4) = gm_u32(D_8038FAE0_20);
    R(0) = (uint32_t)(int16_t)R(7);
    R(12) = R(7) & 0x1u;
    R(7) = R(0) + R(10);
    gm_set_u16(D_8038FAE0_8, R(8));
    R(0) = cntlzw(R(4));
    R(9) = R(12);
    R(4) = rotl32(R(0), 27) & 0x7FFFFFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(12));
    R(11) = R(4) + 1;
    if (CR_BIT(ctx, 1)) R(9) = R(7);
    R(5) = (uint32_t)(int16_t)R(6);
    R(4) = D_8038FAE0;
    R(7) = gm_u16(D_8038FAE0_2);
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(0) = gm_u16(D_8038FAE0_6);
    NV_R(28, R(5) - R(12));
    R(7) = (uint32_t)(int16_t)R(7);
    gm_set_u16(D_8038FAE0_A, R(9));
    R(5) = (uint32_t)(int16_t)R(0);
    R(6) = gm_u16(D_8038FAE0_1C);
    R(5) = R(7) + R(5);
    R(7) = R(7) + R(10);
    R(5) = R(10) + R(5);
    R(8) = gm_u16(D_8038FAE0_18);
    NV_R(28, R(5) - R(28));
    NV_R(31, R(7) - R(12));
    R(5) = (uint32_t)-(int32_t)R(28);
    R(7) = R(5) & ~R(28);
    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(10) = (uint32_t)(v_ >> 31); }
    { int32_t v_ = (int32_t)R(31); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    { int32_t v_ = (int32_t)R(31); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(9) = (uint32_t)(v_ >> 31); }
    R(12) = R(28) &R(10);
    R(10) = R(31) &R(5);
    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(7) = (uint32_t)(v_ >> 31); }
    { int32_t v_ = (int32_t)R(31); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    R(9) = R(31) &R(9);
    R(5) = R(31) &R(5);
    NV_R(31, R(28) &R(7));
    R(5) = divw((int32_t)R(5), (int32_t)R(11));
    R(0) = R(0) + R(10);
    R(0) = R(0) - R(12);
    gm_set_u16(D_8038FAE0_C, R(0));
    R(0) = R(6) + R(5);
    R(7) = divw((int32_t)R(9), (int32_t)R(11));
    R(5) = divw((int32_t)R(31), (int32_t)R(11));
    R(6) = R(8) - R(7);
    gm_set_u16(D_8038FAE0_E, R(6));
    R(0) = R(0) - R(5);
    gm_set_u16(D_8038FAE0_10, R(0));
    R(5) = gm_u16(R(3) + 24);
    R(4) = rotl32(R(5), 1) & 0x1u;
    R(0) = R(5) & 0x1u;
    R(0) = R(0) ^R(4);
    R(7) = rotl32(R(5), 31) & 0xFFFFu;
    R(0) = R(0) - R(4);
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = 0;
    } else {
        R(6) = gm_u16(R(3) + 26);
    }
    R(0) = gm_u32(D_8042A7F8);
    R(3) = D_8038FAE0;
    R(4) = gm_u32(D_8042A7FC);
    gm_set_u32(D_8042A7FC, R(4));
    R(5) = R(0) | 0x40u;
    R(9) = gm_u32(D_8038FAE0_24);
    R(4) = R(7) + 1;
    gm_set_u32(D_8042A7F8, R(5));
    R(0) = R(9) - 2;
    R(5) = R(4) & 0xFFFFu;
    R(8) = R(6) + 1;
    R(7) = D_8038FA68;
    R(6) = R(5) | 0x1000u;
    R(4) = gm_u32(D_8042A7F8);
    R(5) = gm_u32(D_8042A7FC);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(0) = R(4) | 0x80u;
    gm_set_u32(D_8042A7FC, R(5));
    R(4) = gm_u16(D_8038FA68_2);
    gm_set_u16(D_8038FA68_32, R(8));
    R(5) = gm_u16(D_8038FA68_6C);
    gm_set_u16(D_8038FA68_30, R(6));
    gm_set_u32(D_8042A7F8, R(0));
    if (CR_BIT(ctx, 1)) {
        R(4) = R(4) & 0xFFFFFFFBu;
        R(10) = R(5) & 0xFFFFFFFEu;
        R(4) = (rotl32(R(9), 2) & 0x4u) | (R(4) & ~0x4u);
    } else {
        R(0) = gm_u32(D_8038FAE0_28);
        R(3) = R(4) & 0xFFFFFFFBu;
        R(4) = R(3) | 0x4u;
        if (CMPU(R(0), 0x8u) != 0) {
            R(0) = R(5) & 0xFFFFFFFEu;
            R(10) = R(0) | 0x1u;
        } else {
            R(10) = R(5) & 0xFFFFFFFEu;
        }
    }
    R(4) = R(4) & 0xFFFFFFF7u;
    R(3) = D_8038FAE0;
    R(5) = gm_u32(D_8038FAE0_28);
    R(8) = gm_u32(D_8038FAE0_44);
    R(0) = R(5) - 1;
    R(3) = rotl32(R(8), 3) & 0xFFFFFFF8u;
    R(3) = R(4) |R(3);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    R(6) = R(3) & 0xFFFFFCFFu;
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(5), 8) & 0xFFFFFF00u;
        R(6) = R(6) |R(0);
    }
    R(0) = gm_u32(D_8042A7F8);
    R(4) = gm_u32(D_8042A7FC);
    R(3) = D_8038FAE0;
    gm_set_u32(D_8042A7FC, R(4));
    R(0) = R(0) | 0x40000000u;
    R(7) = gm_u16(D_8038FAE0_1A);
    gm_set_u32(D_8042A7F8, R(0));
    R(4) = D_8038FA68;
    R(5) = gm_u16(D_8038FAE0_4);
    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
    R(3) = gm_u32(D_8042A7F8);
    R(0) = gm_u32(D_8042A7FC);
    gm_set_u16(D_8038FA68_2, R(6));
    R(0) = R(0) | 0x200u;
    gm_set_u32(D_8042A7FC, R(0));
    gm_set_u16(D_8038FA68_6C, R(10));
    gm_set_u32(D_8042A7F8, R(3));
    if (!CR_BIT(ctx, 2)) R(7) = rotl32(R(7), 1) & 0x1FFFEu;
    R(7) = R(7) & 0xFFFFu;
    if (CMPU(R(7), R(5)) >= 0) {
        R(3) = gm_u32(D_8042A7F8);
        R(0) = gm_u32(D_8042A7FC);
        R(4) = D_8038FA68;
        R(6) = 256;
        gm_set_u16(D_8038FA68_4A, R(6));
        R(0) = R(0) | 0x4000000u;
        gm_set_u32(D_8042A7FC, R(0));
        gm_set_u32(D_8042A7F8, R(3));
    } else {
        R(0) = rotl32(R(7), 8) & 0xFFFF00u;
        R(3) = gm_u32(D_8042A7F8);
        R(4) = R(5) + R(0);
        R(0) = gm_u32(D_8042A7FC);
        R(6) = R(4) - 1;
        R(6) = divwu(R(6), R(5));
        R(0) = R(0) | 0x4000000u;
        gm_set_u32(D_8042A7FC, R(0));
        gm_set_u32(D_8042A7F8, R(3));
        R(4) = D_8038FA68;
        R(3) = gm_u32(D_8042A7F8);
        R(6) = R(6) | 0x1000u;
        R(0) = gm_u32(D_8042A7FC);
        gm_set_u16(D_8038FA68_4A, R(6));
        R(0) = R(0) | 0x80u;
        gm_set_u32(D_8042A7FC, R(0));
        gm_set_u16(D_8038FA68_70, R(7));
        gm_set_u32(D_8042A7F8, R(3));
    }
    R(3) = R(30);
    NV_R(31, D_8038FAE0);
    R(4) = gm_u16(D_8038FAE0_8);
    BL(0x801BD798u, hle_fn_801BD000);
    R(4) = gm_u16(R(30) + 16);
    R(0) = gm_u32(D_8042A7F8);
    R(3) = D_8038FA68;
    R(5) = rotl32(R(4), 5) & 0xFFFFFFE0u;
    R(6) = gm_u8(R(30) + 12);
    R(4) = gm_u32(D_8042A7FC);
    R(0) = R(0) | 0x100000u;
    gm_set_u32(D_8042A7FC, R(4));
    R(5) = R(6) |R(5);
    R(6) = gm_u32(D_8038FAE0_20);
    R(4) = gm_u16(D_8038FAE0_12);
    gm_set_u32(D_8042A7F8, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    R(0) = R(4) + 15;
    R(9) = gm_u16(D_8038FAE0_16);
    gm_set_u16(D_8038FA68_16, R(5));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
    R(5) = gm_u32(D_8042A7F8);
    { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(6) = gm_u16(R(30) + 20);
    R(7) = gm_u8(R(30) + 14);
    R(5) = R(5) | 0x200000u;
    R(6) = rotl32(R(6), 5) & 0xFFFFFFE0u;
    R(0) = gm_u32(D_8042A7FC);
    gm_set_u32(D_8042A7FC, R(0));
    R(6) = R(7) |R(6);
    R(0) = gm_u16(D_8038FAE0_1A);
    gm_set_u32(D_8042A7F8, R(5));
    gm_set_u16(D_8038FA68_14, R(6));
    R(5) = gm_u32(D_8042A7F8);
    R(6) = gm_u16(R(30) + 18);
    R(8) = gm_u8(R(30) + 13);
    R(5) = R(5) | 0x40000u;
    R(7) = rotl32(R(6), 5) & 0xFFFFFFE0u;
    R(6) = gm_u32(D_8042A7FC);
    gm_set_u32(D_8042A7FC, R(6));
    R(6) = R(8) |R(7);
    gm_set_u32(D_8042A7F8, R(5));
    gm_set_u16(D_8038FA68_1A, R(6));
    R(5) = gm_u32(D_8042A7F8);
    R(6) = gm_u16(R(30) + 22);
    R(8) = gm_u8(R(30) + 15);
    R(5) = R(5) | 0x80000u;
    R(7) = rotl32(R(6), 5) & 0xFFFFFFE0u;
    R(6) = gm_u32(D_8042A7FC);
    gm_set_u32(D_8042A7FC, R(6));
    R(6) = R(8) |R(7);
    gm_set_u16(D_8038FA68_18, R(6));
    gm_set_u32(D_8042A7F8, R(5));
    gm_set_u8(D_8038FAE0_2C, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(10) = rotl32(R(4), 1) & 0xFEu;
    } else {
        R(10) = R(4) & 0xFFu;
    }
    R(3) = rotl32(R(9), 28) & 0xF0000000u;
    R(6) = rotl32(R(9), 1) & 0x1u;
    R(3) = R(3) - R(6);
    R(4) = gm_u32(D_8042A810);
    R(3) = rotl32(R(3), 4) & 0xFFFFFFFFu;
    R(5) = gm_u32(D_8042A7F8);
    R(9) = R(3) + R(6);
    R(6) = gm_u32(D_8042A7FC);
    R(7) = R(9) & 0xFFu;
    R(8) = R(0) + R(7);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(8) + 15;
    R(3) = D_8038FAE0;
    gm_set_u8(D_8038FAE0_2D, R(10));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
    R(0) = R(6) | 0x8000000u;
    gm_set_u32(D_8042A7FC, R(0));
    { uint64_t t_ = (uint64_t)(uint32_t)(R(8)) + (uint32_t)(0) + ctx->xer_ca; R(6) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(0) = R(10);
    R(7) = D_8038FA68;
    R(0) = (rotl32(R(6), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    gm_set_u8(D_8038FAE0_3C, R(9));
    gm_set_u8(D_8038FAE0_2E, R(6));
    gm_set_u16(D_8038FA68_48, R(0));
    gm_set_u32(D_8042A7F8, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(4) = D_8038FAE0_34;
        R(5) = D_8038FAE0_38;
        R(6) = D_8038FAE0_4C;
        R(7) = D_8038FAE0_50;
        BL(0x801BD8F8u, hle_fn_801BCD50);
    }
    R(4) = D_8038FAE0;
    R(0) = gm_u32(D_8038FAE0_40);
    gm_set_u32(R(1) + 8, R(0));
    R(3) = gm_u16(D_8038FAE0_A);
    R(4) = gm_u16(D_8038FAE0_C);
    R(5) = gm_u8(R(30) + 0);
    R(6) = gm_u16(R(30) + 2);
    R(7) = gm_u16(R(30) + 4);
    R(8) = gm_u16(R(30) + 6);
    R(9) = gm_u16(R(30) + 8);
    R(10) = gm_u16(R(30) + 10);
    BL(0x801BD92Cu, hle_fn_801BD0E0);
    R(3) = R(29);
    BL(0x801BD934u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 48;
}

/* 0x801BDCB0 (by use); called from fn_80108C60, fn_801769B0, OSFatal, fn_801AF7C0, fn_801B8160, fn_80233A70,
 * fn_80234860, fn_802BBE30, fn_802BC440 */
static void vi_bdcb0(GM_CTX) {
    I2_FN(0x801BDCB0u);
    NV_R(31, D_8038F9F0);
    BL(0x801BDCD0u, hle_OSDisableInterrupts);
    R(5) = gm_u32(D_8042A800);
    R(0) = 0;
    R(4) = gm_u32(D_8042A7F0);
    NV_R(30, R(3));
    NV_R(28, D_8038FA68);
    NV_R(29, D_8038F9F0);
    R(3) = R(5) |R(4);
    gm_set_u32(D_8042A800, R(3));
    NV_R(27, 0 - 1);
    gm_set_u32(D_8042A7F0, R(0));
    R(4) = gm_u32(D_8042A808);
    R(5) = gm_u32(D_8042A80C);
    R(0) = gm_u32(D_8042A7F8);
    R(3) = gm_u32(D_8042A7FC);
    R(0) = R(4) |R(0);
    R(3) = R(5) |R(3);
    gm_set_u32(D_8042A80C, R(3));
    gm_set_u32(D_8042A808, R(0));
    for (;;) {
        R(0) = gm_u32(D_8042A7F8);
        R(3) = gm_u32(D_8042A7FC);
        R(0) = R(3) |R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u32(D_8042A7F8);
        R(3) = gm_u32(D_8042A7FC);
        R(0) = cntlzw(R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
        R(3) = R(3) &R(27);
        if (!CR_BIT(ctx, 0)) {
            R(3) = cntlzw(R(3));
            R(0) = R(3) + 32;
        }
        R(3) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        { uint32_t a_ = R(0); R(5) = 0x3Fu - a_; ctx->xer_ca = 0x3Fu >= a_; }
        R(0) = gm_u16(R(28) + R(3));
        R(4) = 1;
        gm_set_u16(R(29) + R(3), R(0));
        R(3) = 0;
        BL(0x801BDD5Cu, hle___shl2i);
        R(0) = gm_u32(D_8042A7F8);
        R(5) = ~(R(3) | R(3));
        R(3) = gm_u32(D_8042A7FC);
        R(4) = ~(R(4) | R(4));
        R(0) = R(0) &R(5);
        R(3) = R(3) &R(4);
        gm_set_u32(D_8042A7FC, R(3));
        gm_set_u32(D_8042A7F8, R(0));
    }
    R(3) = D_8038FAE0;
    R(4) = 1;
    R(0) = gm_u32(R(3) + 48);
    R(3) = R(30);
    gm_set_u32(D_8042A868, R(4));
    gm_set_u32(D_8042A864, R(4));
    gm_set_u32(D_8042A82C, R(0));
    BL(0x801BDDACu, hle_OSRestoreInterrupts);
    R(11) = R(1) + 32;
}

/* 0x801BDDD0 VISetNextFrameBuffer; called from fn_801AF7C0, fn_80233A70, fn_802BC440 */
static void av_VISetNextFrameBuffer(GM_CTX) {
    I2_FN(0x801BDDD0u);
    NV_R(30, R(3));
    BL(0x801BDDECu, hle_OSDisableInterrupts);
    R(0) = 1;
    R(7) = D_8038FAE0;
    NV_R(31, R(3));
    gm_set_u32(D_8038FAE0_30, R(30));
    R(3) = R(7);
    R(4) = D_8038FAE0_34;
    R(5) = D_8038FAE0_38;
    R(6) = D_8038FAE0_4C;
    gm_set_u32(D_8042A810, R(0));
    R(7) = D_8038FAE0_50;
    BL(0x801BDE1Cu, hle_fn_801BCD50);
    R(3) = R(31);
    BL(0x801BDE24u, hle_OSRestoreInterrupts);
}

/* 0x801BDE50 (by use); called from fn_801087F0, fn_80108C60, fn_801769B0, OSFatal, fn_801AF7C0, fn_801B8160,
 * fn_80233A70, fn_80234860, fn_802BADF0, fn_802BB840, fn_802BBE30 */
static void vi_bde50(GM_CTX) {
    I2_FN(0x801BDE50u);
    NV_R(30, R(3));
    BL(0x801BDE6Cu, hle_OSDisableInterrupts);
    NV_R(31, R(3));
    R(4) = D_8038FAE0;
    R(10) = gm_u32(D_8038FAE0_54);
    gm_set_u32(D_8038FAE0_40, R(30));
    gm_set_u32(R(1) + 8, R(30));
    R(3) = gm_u16(D_8038FAE0_A);
    R(4) = gm_u16(D_8038FAE0_6);
    R(5) = gm_u8(R(10) + 0);
    R(6) = gm_u16(R(10) + 2);
    R(7) = gm_u16(R(10) + 4);
    R(8) = gm_u16(R(10) + 6);
    R(9) = gm_u16(R(10) + 8);
    R(10) = gm_u16(R(10) + 10);
    BL(0x801BDEA8u, hle_fn_801BD0E0);
    R(3) = R(31);
    BL(0x801BDEB0u, hle_OSRestoreInterrupts);
}

/* 0x801BDED0 (by use); called from OSFatal, fn_801AF7C0, fn_80233A70, fn_802BADF0, fn_802BB840 */
static void vi_bded0(GM_CTX) {
    R(3) = gm_u32(D_8042A86C);
}

/* 0x801BE010 VIGetTvFormat; called from fn_801AF4B0, SISetSamplingRate, __GXInitGX, fn_80233A70,
 * G3dInit__Q24nw4r3g3dFb, getTickPerVRetrace__Q23EGG5VideoFv, fn_802BBFD0 */
static void av_VIGetTvFormat(GM_CTX) {
    I2_FN(0x801BE010u);
    BL(0x801BE024u, hle_OSDisableInterrupts);
    NV_R(31, gm_u32(CURRTVMODE));
    if (CMPU(R(31), 0x8u) <= 0) {
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(4) = D_80340578;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x801BE048u: {
            NV_R(31, 0);
            break;
        }
        case 0x801BE050u: {
            NV_R(31, 1);
            break;
        }
        case 0x801BE054u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    BL(0x801BE058u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801BE2F0 VIEnableDimming; called from fn_800D11F0, fn_800E4E40, fn_80109C80, fn_8015C410, fn_2_C2F80,
 * fn_2_1AAB90, fn_2_1AD1F0, fn_2_1AE920, fn_2_1AFBB0, fn_2_1B18D0, fn_2_1B3DE0, fn_2_1B5060, fn_2_1B7620,
 * fn_2_1B9E20 */
static void av_VIEnableDimming(GM_CTX) {
    I2_FN(0x801BE2F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    NV_R(30, R(3));
    NV_R(31, gm_u32(D_8042A860));
    if (CR_BIT(ctx, 2)) {
        BL(0x801BE318u, hle_fn_801DD3F0);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) NV_R(30, 0);
    }
    gm_set_u32(D_8042A860, R(30));
    R(3) = R(31);
}

/* 0x801BE470 (by use); called from hle_fn_801DE9D0, fn_801E0820 */
static void vi_be470(GM_CTX) {
    R(0) = 0;
    gm_set_u32(D_8042A854, R(0));
    R(3) = 1;
}

/* 0x801BEDA0 (by use); called from fn_801BBBD0 */
static void vi_beda0(GM_CTX) {
    I2_FN(0x801BEDA0u);
    R(4) = GM_HA(D_800000CC);
    R(0) = gm_u32(D_800000CC);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = 2;
        gm_set_u32(D_8042A88C, R(0));
    } else {
        if (CMPU(R(0), 0x5u) == 0) {
            R(0) = 2;
            gm_set_u32(D_8042A88C, R(0));
        } else {
            if (CMPU(R(0), 0x2u) == 0) {
                R(0) = 1;
                gm_set_u32(D_8042A88C, R(0));
            } else {
                if (CMPS(R(0), 0) == 0) {
                    R(0) = 0;
                    gm_set_u32(D_8042A88C, R(0));
                } else {
                    R(0) = 0;
                    gm_set_u32(D_8042A88C, R(0));
                }
            }
        }
    }
    R(3) = rotl32(R(3), 5) & 0x1FE0u;
    R(4) = 1;
    R(0) = R(3) |R(0);
    gm_set_u8(R(1) + 8, R(4));
    R(4) = R(1) + 8;
    R(3) = 224;
    gm_set_u8(R(1) + 9, R(0));
    R(5) = 2;
    BL(0x801BEE28u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801BEE30u, hle_fn_801BE480);
}

/* 0x801BEE40 __VISetFilter4EURGB60; called from fn_801BBBD0 */
static void av_VISetFilter4EURGB60(GM_CTX) {
    I2_FN(0x801BEE40u);
    R(5) = 2;
    R(0) = 110;
    R(4) = R(1) + 8;
    gm_set_u8(R(1) + 9, R(3));
    R(3) = 224;
    gm_set_u8(R(1) + 8, R(0));
    BL(0x801BEE68u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801BEE70u, hle_fn_801BE480);
}

/* 0x801BFD40 (by use); called from fn_801BFEA0, fn_801BFEB0, fn_801C0020 */
static void vi_bfd40(GM_CTX) {
    I2_FN(0x801BFD40u);
    R(5) = 34;
    R(0) = 16;
    R(4) = R(1) + 8;
    gm_set_u8(R(1) + 8, R(0));
    R(0) = gm_u16(R(3) + 0);
    gm_set_u8(R(1) + 10, R(0));
    R(0) = rotl32(R(0), 24) & 0xFFu;
    gm_set_u8(R(1) + 9, R(0));
    R(0) = gm_u16(R(3) + 2);
    gm_set_u8(R(1) + 12, R(0));
    R(0) = rotl32(R(0), 24) & 0xFFu;
    gm_set_u8(R(1) + 11, R(0));
    R(0) = gm_u16(R(3) + 4);
    gm_set_u8(R(1) + 14, R(0));
    R(0) = rotl32(R(0), 24) & 0xFFu;
    gm_set_u8(R(1) + 13, R(0));
    R(0) = gm_u16(R(3) + 6);
    gm_set_u8(R(1) + 16, R(0));
    R(0) = rotl32(R(0), 24) & 0xFFu;
    gm_set_u8(R(1) + 15, R(0));
    R(0) = gm_u16(R(3) + 8);
    gm_set_u8(R(1) + 18, R(0));
    R(0) = rotl32(R(0), 24) & 0xFFu;
    gm_set_u8(R(1) + 17, R(0));
    R(0) = gm_u16(R(3) + 10);
    gm_set_u8(R(1) + 20, R(0));
    R(0) = rotl32(R(0), 24) & 0xFFu;
    gm_set_u8(R(1) + 19, R(0));
    R(0) = gm_u8(R(3) + 12);
    gm_set_u8(R(1) + 21, R(0));
    R(0) = gm_u8(R(3) + 13);
    gm_set_u8(R(1) + 22, R(0));
    R(0) = gm_u8(R(3) + 14);
    gm_set_u8(R(1) + 23, R(0));
    R(0) = gm_u8(R(3) + 15);
    gm_set_u8(R(1) + 24, R(0));
    R(0) = gm_u8(R(3) + 16);
    gm_set_u8(R(1) + 25, R(0));
    R(0) = gm_u8(R(3) + 17);
    gm_set_u8(R(1) + 26, R(0));
    R(0) = gm_u8(R(3) + 18);
    gm_set_u8(R(1) + 27, R(0));
    R(0) = gm_u16(R(3) + 20);
    R(6) = rotl32(R(0), 24) & 0xFFu;
    R(0) = R(0) & 0xC0u;
    gm_set_u8(R(1) + 28, R(6));
    gm_set_u8(R(1) + 29, R(0));
    R(0) = gm_u16(R(3) + 22);
    R(6) = rotl32(R(0), 24) & 0xFFu;
    R(0) = R(0) & 0xC0u;
    gm_set_u8(R(1) + 30, R(6));
    gm_set_u8(R(1) + 31, R(0));
    R(0) = gm_u16(R(3) + 24);
    R(6) = rotl32(R(0), 24) & 0xFFu;
    R(0) = R(0) & 0xC0u;
    gm_set_u8(R(1) + 32, R(6));
    gm_set_u8(R(1) + 33, R(0));
    R(0) = gm_u16(R(3) + 26);
    R(6) = rotl32(R(0), 24) & 0xFFu;
    R(0) = R(0) & 0xC0u;
    gm_set_u8(R(1) + 34, R(6));
    gm_set_u8(R(1) + 35, R(0));
    R(0) = gm_u16(R(3) + 28);
    R(6) = rotl32(R(0), 24) & 0xFFu;
    R(0) = R(0) & 0xC0u;
    gm_set_u8(R(1) + 36, R(6));
    gm_set_u8(R(1) + 37, R(0));
    R(0) = gm_u16(R(3) + 30);
    R(6) = rotl32(R(0), 24) & 0xFFu;
    R(0) = R(0) & 0xC0u;
    gm_set_u8(R(1) + 38, R(6));
    gm_set_u8(R(1) + 39, R(0));
    R(0) = gm_u16(R(3) + 32);
    R(3) = 224;
    R(6) = rotl32(R(0), 24) & 0xFFu;
    R(0) = R(0) & 0xC0u;
    gm_set_u8(R(1) + 40, R(6));
    gm_set_u8(R(1) + 41, R(0));
    BL(0x801BFE88u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801BFE90u, hle_fn_801BE480);
}

/* 0x801C0020 (by use); called from fn_801BC7A0 */
static void vi_c0020(GM_CTX) {
    I2_FN(0x801C0020u);
    R(3) = 224;
    R(5) = 2;
    R(0) = 106;
    R(4) = R(1) + 32;
    NV_R(28, 1);
    gm_set_u8(R(1) + 32, R(0));
    gm_set_u8(R(1) + 33, R(28));
    BL(0x801C005Cu, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C0064u, hle_fn_801BE480);
    R(0) = 101;
    gm_set_u8(R(1) + 28, R(0));
    R(4) = R(1) + 28;
    R(3) = 224;
    gm_set_u8(R(1) + 29, R(28));
    R(5) = 2;
    BL(0x801C0080u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C0088u, hle_fn_801BE480);
    BL(0x801C008Cu, hle_VIGetDTVStatus);
    R(4) = GM_HA(D_800000CC);
    R(0) = gm_u32(D_800000CC);
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(28, 2);
        gm_set_u32(D_8042A88C, R(28));
    } else {
        if (CMPU(R(0), 0x5u) == 0) {
            NV_R(28, 2);
            gm_set_u32(D_8042A88C, R(28));
        } else {
            if (CMPU(R(0), 0x2u) == 0) {
                gm_set_u32(D_8042A88C, R(28));
            } else {
                if (CMPS(R(0), 0) == 0) {
                    NV_R(28, 0);
                    gm_set_u32(D_8042A88C, R(28));
                } else {
                    NV_R(28, 0);
                    gm_set_u32(D_8042A88C, R(28));
                }
            }
        }
    }
    R(0) = rotl32(R(3), 5) & 0x1FE0u;
    R(3) = 1;
    R(0) = R(0) |R(28);
    gm_set_u8(R(1) + 24, R(3));
    R(4) = R(1) + 24;
    R(3) = 224;
    gm_set_u8(R(1) + 25, R(0));
    R(5) = 2;
    BL(0x801C0104u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C010Cu, hle_fn_801BE480);
    NV_R(28, 0);
    gm_set_u8(R(1) + 20, R(28));
    R(4) = R(1) + 20;
    R(3) = 224;
    gm_set_u8(R(1) + 21, R(28));
    R(5) = 2;
    BL(0x801C0128u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C0130u, hle_fn_801BE480);
    R(0) = 142;
    R(3) = 113;
    gm_set_u8(R(1) + 44, R(3));
    R(4) = R(1) + 44;
    R(3) = 224;
    R(5) = 3;
    gm_set_u8(R(1) + 45, R(0));
    gm_set_u8(R(1) + 46, R(0));
    BL(0x801C0154u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C015Cu, hle_fn_801BE480);
    R(3) = 2;
    R(0) = 7;
    gm_set_u8(R(1) + 16, R(3));
    R(4) = R(1) + 16;
    R(3) = 224;
    R(5) = 2;
    gm_set_u8(R(1) + 17, R(0));
    BL(0x801C017Cu, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C0184u, hle_fn_801BE480);
    R(0) = 5;
    gm_set_u8(D_80429594, R(28));
    R(4) = R(1) + 40;
    R(3) = 224;
    gm_set_u8(D_80429595, R(28));
    R(5) = 3;
    gm_set_u8(D_80429596, R(28));
    gm_set_u8(R(1) + 40, R(0));
    gm_set_u8(R(1) + 41, R(28));
    gm_set_u8(R(1) + 42, R(28));
    BL(0x801C01B0u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C01B8u, hle_fn_801BE480);
    R(0) = gm_u8(D_80429597);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int go1 = 0;
    if (!CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        R(0) = gm_u8(D_80429598);
        if (CMPS(R(0), 0) != 0) {
            go1 = 1;
        } else {
            R(0) = gm_u8(D_80429599);
            if (CMPS(R(0), 0) != 0) {
                go1 = 1;
            } else {
                R(0) = gm_u8(D_8042959A);
                if (CMPS(R(0), 0) != 0) go1 = 1;
            }
        }
    }
    if (go1) {
        R(0) = gm_u32(D_8042A878);
        R(3) = 0;
        gm_set_u8(D_80429597, R(3));
        R(0) = R(0) | 0x2u;
        gm_set_u8(D_80429598, R(3));
        gm_set_u8(D_80429599, R(3));
        gm_set_u8(D_8042959A, R(3));
        gm_set_u32(D_8042A878, R(0));
    }
    R(3) = gm_u8(D_80429597);
    R(7) = 8;
    R(0) = gm_u8(D_80429599);
    R(4) = R(1) + 36;
    R(5) = R(3) & 0xFu;
    R(6) = gm_u8(D_80429598);
    R(3) = gm_u8(D_8042959A);
    R(0) = R(0) & 0x7u;
    R(5) = (rotl32(R(6), 4) & 0xF0u) | (R(5) & ~0xF0u);
    gm_set_u8(R(1) + 37, R(5));
    R(0) = (rotl32(R(3), 3) & 0x38u) | (R(0) & ~0x38u);
    R(3) = 224;
    gm_set_u8(R(1) + 36, R(7));
    R(5) = 3;
    gm_set_u8(R(1) + 38, R(0));
    BL(0x801C0248u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C0250u, hle_fn_801BE480);
    R(0) = gm_u8(D_8042959B);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int go2 = 0;
    if (!CR_BIT(ctx, 2)) {
        go2 = 1;
    } else {
        R(0) = gm_u8(D_8042959C);
        if (CMPS(R(0), 0) != 0) {
            go2 = 1;
        } else {
            R(0) = gm_u8(D_8042959D);
            if (CMPS(R(0), 0) != 0) {
                go2 = 1;
            } else {
                R(0) = gm_u8(D_8042959E);
                if (CMPS(R(0), 0) != 0) go2 = 1;
            }
        }
    }
    if (go2) {
        R(0) = gm_u32(D_8042A878);
        R(3) = 0;
        gm_set_u8(D_8042959B, R(3));
        R(0) = R(0) | 0x4u;
        gm_set_u8(D_8042959C, R(3));
        gm_set_u8(D_8042959D, R(3));
        gm_set_u8(D_8042959E, R(3));
        gm_set_u32(D_8042A878, R(0));
    }
    R(0) = gm_u8(D_8042959B);
    R(9) = 122;
    R(5) = gm_u8(D_8042959C);
    R(4) = R(1) + 48;
    R(8) = R(0) & 0x7Fu;
    R(3) = gm_u8(D_8042959D);
    R(0) = gm_u8(D_8042959E);
    R(7) = R(5) & 0x7Fu;
    R(6) = R(3) & 0x7Fu;
    gm_set_u8(R(1) + 48, R(9));
    R(0) = R(0) & 0x7Fu;
    R(3) = 224;
    gm_set_u8(R(1) + 49, R(8));
    R(5) = 5;
    gm_set_u8(R(1) + 50, R(7));
    gm_set_u8(R(1) + 51, R(6));
    gm_set_u8(R(1) + 52, R(0));
    BL(0x801C02E8u, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C02F0u, hle_fn_801BE480);
    NV_R(29, GM_HA(D_8038FB60));
    { uint32_t ea_ = D_8038FB60; R(30) = ld8(base, ea_); R(29) = ea_; }
    gm_set_u8(R(1) + 57, R(30));
    NV_R(28, 64);
    NV_R(31, gm_u8(D_8038FB60_1));
    R(4) = R(1) + 56;
    R(12) = gm_u8(D_8038FB60_2);
    R(3) = 224;
    R(11) = gm_u8(D_8038FB60_3);
    R(5) = 27;
    R(10) = gm_u8(D_8038FB60_4);
    R(9) = gm_u8(D_8038FB60_5);
    R(8) = gm_u8(D_8038FB60_6);
    R(7) = gm_u8(D_8038FB60_7);
    NV_R(30, gm_u8(D_8038FB60_8));
    gm_set_u8(R(1) + 58, R(31));
    NV_R(31, gm_u8(D_8038FB60_9));
    gm_set_u8(R(1) + 59, R(12));
    R(12) = gm_u8(D_8038FB60_A);
    gm_set_u8(R(1) + 60, R(11));
    R(11) = gm_u8(D_8038FB60_B);
    gm_set_u8(R(1) + 61, R(10));
    R(10) = gm_u8(D_8038FB60_C);
    gm_set_u8(R(1) + 62, R(9));
    R(9) = gm_u8(D_8038FB60_D);
    gm_set_u8(R(1) + 63, R(8));
    R(8) = gm_u8(D_8038FB60_E);
    gm_set_u8(R(1) + 64, R(7));
    R(7) = gm_u8(D_8038FB60_F);
    gm_set_u8(R(1) + 65, R(30));
    NV_R(30, gm_u8(D_8038FB60_10));
    gm_set_u8(R(1) + 66, R(31));
    NV_R(31, gm_u8(D_8038FB60_11));
    gm_set_u8(R(1) + 67, R(12));
    R(12) = gm_u8(D_8038FB60_12);
    gm_set_u8(R(1) + 68, R(11));
    R(11) = gm_u8(D_8038FB60_13);
    gm_set_u8(R(1) + 69, R(10));
    R(10) = gm_u8(D_8038FB60_14);
    gm_set_u8(R(1) + 70, R(9));
    R(9) = gm_u8(D_8038FB60_15);
    gm_set_u8(R(1) + 71, R(8));
    R(8) = gm_u8(D_8038FB60_16);
    gm_set_u8(R(1) + 72, R(7));
    R(7) = gm_u8(D_8038FB60_17);
    R(6) = gm_u8(D_8038FB60_18);
    R(0) = gm_u8(D_8038FB60_19);
    gm_set_u8(R(1) + 56, R(28));
    gm_set_u8(R(1) + 73, R(30));
    gm_set_u8(R(1) + 74, R(31));
    gm_set_u8(R(1) + 75, R(12));
    gm_set_u8(R(1) + 76, R(11));
    gm_set_u8(R(1) + 77, R(10));
    gm_set_u8(R(1) + 78, R(9));
    gm_set_u8(R(1) + 79, R(8));
    gm_set_u8(R(1) + 80, R(7));
    gm_set_u8(R(1) + 81, R(6));
    gm_set_u8(R(1) + 82, R(0));
    BL(0x801C03DCu, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C03E4u, hle_fn_801BE480);
    R(0) = gm_u32(D_8042A880);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(D_8042A878);
        R(3) = 0;
        gm_set_u32(D_8042A880, R(3));
        R(0) = R(0) | 0x40u;
        gm_set_u32(D_8042A878, R(0));
    }
    R(0) = gm_u32(D_8042A88C);
    if (CMPS(R(0), 3) != 0) {
        R(3) = 10;
        R(0) = 0;
        gm_set_u8(R(1) + 12, R(3));
        R(4) = R(1) + 12;
        R(3) = 224;
        R(5) = 2;
        gm_set_u8(R(1) + 13, R(0));
        BL(0x801C0464u, hle_fn_801BE860);
        R(3) = 2;
        BL(0x801C046Cu, hle_fn_801BE480);
    } else {
        R(0) = gm_u32(D_8042A880);
        R(3) = 10;
        gm_set_u8(R(1) + 12, R(3));
        R(4) = R(1) + 12;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = 224;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(1) + 13, R(0));
        R(5) = 2;
        BL(0x801C0438u, hle_fn_801BE860);
        R(3) = 2;
        BL(0x801C0440u, hle_fn_801BE480);
    }
    R(3) = 3;
    R(0) = 1;
    gm_set_u8(R(1) + 8, R(3));
    R(4) = R(1) + 8;
    R(3) = 224;
    R(5) = 2;
    gm_set_u8(R(1) + 9, R(0));
    BL(0x801C048Cu, hle_fn_801BE860);
    R(3) = 2;
    BL(0x801C0494u, hle_fn_801BE480);
    R(3) = D_803405C0;
    R(3) = D_803405C0_154;
    BL(0x801C04A4u, hle_fn_801BFD40);
    R(0) = 0;
    gm_set_u32(D_8042A87C, R(0));
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void av_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=sdkav) */
GM_HLE_INT (AIRegisterDMACallback, A(0), 4) { av_AIRegisterDMACallback(GM_PASS); }
GM_HLE_INT (fn_8019F1E0, A(0), 4) { ai_9f1e0(GM_PASS); }
GM_HLE_INT (ARCInitHandle, A(0), 4) { av_selftest(GM_PASS); av_ARCInitHandle(GM_PASS); }
GM_HLE_INT (ARCOpen, A(0), 4) { av_ARCOpen(GM_PASS); }
GM_HLE_INT (ARCFastOpen, A(0), 4) { av_ARCFastOpen(GM_PASS); }
GM_HLE_INT (ARCConvertPathToEntrynum, A(0), 4) { av_ARCConvertPathToEntrynum(GM_PASS); }
GM_HLE_INT (ARCGetStartAddrInMem, A(0), 4) { av_ARCGetStartAddrInMem(GM_PASS); }
GM_HLE_INT (ARCGetStartOffset, A(0), 4) { av_ARCGetStartOffset(GM_PASS); }
GM_HLE_INT (ARCGetLength, A(0), 4) { av_ARCGetLength(GM_PASS); }
GM_HLE_INT (ARCClose, A(0), 4) { av_ARCClose(GM_PASS); }
GM_HLE_INT (ARCChangeDir, A(0), 4) { av_ARCChangeDir(GM_PASS); }
GM_HLE_INT (ARCOpenDir, A(0), 4) { av_ARCOpenDir(GM_PASS); }
GM_HLE_INT (ARCReadDir, A(0), 4) { av_ARCReadDir(GM_PASS); }
GM_HLE_INT (ARCCloseDir, A(0), 4) { av_ARCCloseDir(GM_PASS); }
GM_HLE_INT (fn_801A0050, A(0), 4) { ax_a0050(GM_PASS); }
GM_HLE_INT (fn_801A00B0, A(0), 4) { ax_a00b0(GM_PASS); }
GM_HLE_INT (fn_801A00C0, A(0), 4) { ax_a00c0(GM_PASS); }
GM_HLE_INT (fn_801A00E0, A(0), 4) { ax_a00e0(GM_PASS); }
GM_HLE_INT (fn_801A0190, A(0), 4) { ax_a0190(GM_PASS); }
GM_HLE_INT (fn_801A0240, A(0), 4) { ax_a0240(GM_PASS); }
GM_HLE_INT (fn_801A0270, A(0), 4) { ax_a0270(GM_PASS); }
GM_HLE_INT (fn_801A0300, A(0), 4) { ax_a0300(GM_PASS); }
GM_HLE_INT (fn_801A0380, A(0), 4) { ax_a0380(GM_PASS); }
GM_HLE_INT (fn_801A0510, A(0), 4) { ax_a0510(GM_PASS); }
GM_HLE_INT (fn_801A05B0, A(0), 4) { ax_a05b0(GM_PASS); }
GM_HLE_INT (fn_801A06D0, A(0), 4) { ax_a06d0(GM_PASS); }
GM_HLE_INT (fn_801A0710, A(0), 4) { ax_a0710(GM_PASS); }
GM_HLE_INT (fn_801A07B0, A(0), 4) { ax_a07b0(GM_PASS); }
GM_HLE_INT (fn_801A07F0, A(0), 4) { ax_a07f0(GM_PASS); }
GM_HLE_INT (fn_801A0890, A(0), 4) { ax_a0890(GM_PASS); }
GM_HLE_INT (fn_801A08D0, A(0), 4) { ax_a08d0(GM_PASS); }
GM_HLE_INT (fn_801A08F0, A(0), 4) { ax_a08f0(GM_PASS); }
GM_HLE_INT (fn_801A0CA0, A(0), 4) { ax_a0ca0(GM_PASS); }
GM_HLE_INT (fn_801A0D10, A(0), 4) { ax_a0d10(GM_PASS); }
GM_HLE_INT (fn_801A0D80, A(0), 4) { ax_a0d80(GM_PASS); }
GM_HLE_INT (AXFXGetHooks, A(0), 4) { av_AXFXGetHooks(GM_PASS); }
GM_HLE_INT (fn_801A0E10, A(0), 4) { ax_a0e10(GM_PASS); }
GM_HLE_INT (fn_801A0E30, A(0), 4) { ax_a0e30(GM_PASS); }
GM_HLE_INT (fn_801A0E50, A(0), 4) { ax_a0e50(GM_PASS); }
GM_HLE_INT (fn_801A0E60, A(0), 4) { ax_a0e60(GM_PASS); }
GM_HLE_INT (fn_801A0E90, A(0), 4) { ax_a0e90(GM_PASS); }
GM_HLE_INT (fn_801A1850, A(0), 4) { ax_a1850(GM_PASS); }
GM_HLE_INT (fn_801A18C0, A(0), 4) { ax_a18c0(GM_PASS); }
GM_HLE_INT (fn_801A18D0, A(0), 4) { ax_a18d0(GM_PASS); }
GM_HLE_INT (fn_801A18E0, A(0), 4) { ax_a18e0(GM_PASS); }
GM_HLE_INT (fn_801A18F0, A(0), 4) { ax_a18f0(GM_PASS); }
GM_HLE_INT (fn_801A1910, A(0), 4) { ax_a1910(GM_PASS); }
GM_HLE_INT (fn_801A1920, A(0), 4) { ax_a1920(GM_PASS); }
GM_HLE_INT (fn_801A1930, A(0), 4) { ax_a1930(GM_PASS); }
GM_HLE_INT (fn_801A1940, A(0), 4) { ax_a1940(GM_PASS); }
GM_HLE_INT (fn_801A1BA0, A(0), 4) { ax_a1ba0(GM_PASS); }
GM_HLE_INT (fn_801A1C50, A(0), 4) { ax_a1c50(GM_PASS); }
GM_HLE_INT (fn_801A1C60, A(0), 4) { ax_a1c60(GM_PASS); }
GM_HLE_INT (fn_801A1CE0, A(0), 4) { ax_a1ce0(GM_PASS); }
GM_HLE_INT (fn_801A1DD0, A(0), 4) { ax_a1dd0(GM_PASS); }
GM_HLE_INT (fn_801A1FD0, A(0), 4) { ax_a1fd0(GM_PASS); }
GM_HLE_INT (fn_801A2020, A(0), 4) { ax_a2020(GM_PASS); }
GM_HLE_INT (fn_801A2050, A(0), 4) { ax_a2050(GM_PASS); }
GM_HLE_INT (fn_801A2120, A(0), 4) { ax_a2120(GM_PASS); }
GM_HLE_INT (fn_801A2180, A(0), 4) { ax_a2180(GM_PASS); }
GM_HLE_INT (fn_801A2190, A(0), 4) { ax_a2190(GM_PASS); }
GM_HLE_INT (fn_801A2200, A(0), 4) { ax_a2200(GM_PASS); }
GM_HLE_INT (fn_801A2270, A(0), 4) { ax_a2270(GM_PASS); }
GM_HLE_INT (fn_801A23F0, A(0), 4) { ax_a23f0(GM_PASS); }
GM_HLE_INT (fn_801A2450, A(0), 4) { ax_a2450(GM_PASS); }
GM_HLE_INT (fn_801A25B0, A(0), 4) { ax_a25b0(GM_PASS); }
GM_HLE_INT (fn_801A25C0, A(0), 4) { ax_a25c0(GM_PASS); }
GM_HLE_INT (fn_801A2E20, A(0), 4) { ax_a2e20(GM_PASS); }
GM_HLE_INT (fn_801A2E30, A(0), 4) { ax_a2e30(GM_PASS); }
GM_HLE_INT (fn_801A2E70, A(0), 4) { ax_a2e70(GM_PASS); }
GM_HLE_INT (fn_801A2EA0, A(0), 4) { ax_a2ea0(GM_PASS); }
GM_HLE_INT (fn_801A3130, A(0), 4) { ax_a3130(GM_PASS); }
GM_HLE_INT (fn_801A31A0, A(0), 4) { ax_a31a0(GM_PASS); }
GM_HLE_INT (fn_801A3290, A(0), 4) { ax_a3290(GM_PASS); }
GM_HLE_INT (fn_801A3360, A(0), 4) { ax_a3360(GM_PASS); }
GM_HLE_INT (fn_801A3370, A(0), 4) { ax_a3370(GM_PASS); }
GM_HLE_INT (fn_801A33B0, A(0), 4) { ax_a33b0(GM_PASS); }
GM_HLE_INT (fn_801A3420, A(0), 4) { ax_a3420(GM_PASS); }
GM_HLE_INT (fn_801A3450, A(0), 4) { ax_a3450(GM_PASS); }
GM_HLE_INT (fn_801A3460, A(0), 4) { axfx_a3460(GM_PASS); }
GM_HLE_INT (fn_801A34F0, A(0), 4) { axfx_a34f0(GM_PASS); }
GM_HLE_INT (AXFXReverbHiExpShutdown, A(0), 4) { av_AXFXReverbHiExpShutdown(GM_PASS); }
GM_HLE_INT (__AllocDelayLine, A(0), 4) { av_AllocDelayLine(GM_PASS); }
GM_HLE_INT (__BzeroDelayLines, A(0), 4) { av_BzeroDelayLines(GM_PASS); }
GM_HLE_INT (__FreeDelayLine, A(0), 4) { av_FreeDelayLine(GM_PASS); }
GM_HLE_INT (fn_801A4180, A(0), 4) { axfx_a4180(GM_PASS); }
GM_HLE_INT (fn_801A55C0, A(0), 4) { axfx_a55c0(GM_PASS); }
GM_HLE_INT (fn_801A55F0, A(0), 4) { axfx_a55f0(GM_PASS); }
GM_HLE_INT (fn_801A5B60, A(0), 4) { axfx_a5b60(GM_PASS); }
GM_HLE_INT (fn_801A5E90, A(0), 4) { axfx_a5e90(GM_PASS); }
GM_HLE_INT (fn_801A9AF0, A(0), 4) { axfx_a9af0(GM_PASS); }
GM_HLE_INT (fn_801A9B00, A(0), 4) { axfx_a9b00(GM_PASS); }
GM_HLE_INT (GetTypeCallback, A(0), 4) { av_GetTypeCallback(GM_PASS); }
GM_HLE_INT (SIGetType, A(0), 4) { av_SIGetType(GM_PASS); }
GM_HLE_INT (fn_801BB920, A(0), 4) { si_bb920(GM_PASS); }
GM_HLE_INT (DBInit, A(0), 4) { av_DBInit(GM_PASS); }
GM_HLE_INT (__DBIsExceptionMarked, A(0), 4) { av_DBIsExceptionMarked(GM_PASS); }
GM_HLE_INT (DBPrintf, A(0), 4) { av_DBPrintf(GM_PASS); }
GM_HLE_INT (fn_801BC3E0, A(0), 4) { vi_bc3e0(GM_PASS); }
GM_HLE_INT (fn_801BC480, A(0), 4) { vi_bc480(GM_PASS); }
GM_HLE_INT (VIWaitForRetrace, A(0), 4) { av_VIWaitForRetrace(GM_PASS); }
GM_HLE_INT (fn_801BCD50, A(0), 4) { vi_bcd50(GM_PASS); }
GM_HLE_INT (fn_801BD000, A(0), 4) { vi_bd000(GM_PASS); }
GM_HLE_INT (fn_801BD0E0, A(0), 4) { vi_bd0e0(GM_PASS); }
GM_HLE_INT (fn_801BD280, A(0), 4) { vi_bd280(GM_PASS); }
GM_HLE_INT (fn_801BDCB0, A(0), 4) { vi_bdcb0(GM_PASS); }
GM_HLE_INT (VISetNextFrameBuffer, A(0), 4) { av_VISetNextFrameBuffer(GM_PASS); }
GM_HLE_INT (fn_801BDE50, A(0), 4) { vi_bde50(GM_PASS); }
GM_HLE_INT (fn_801BDED0, A(0), 4) { vi_bded0(GM_PASS); }
GM_HLE_INT (VIGetTvFormat, A(0), 4) { av_VIGetTvFormat(GM_PASS); }
GM_HLE_INT (VIEnableDimming, A(0), 4) { av_VIEnableDimming(GM_PASS); }
GM_HLE_INT (fn_801BE470, A(0), 4) { vi_be470(GM_PASS); }
GM_HLE_INT (fn_801BEDA0, A(0), 4) { vi_beda0(GM_PASS); }
GM_HLE_INT (__VISetFilter4EURGB60, A(0), 4) { av_VISetFilter4EURGB60(GM_PASS); }
GM_HLE_INT (fn_801BFD40, A(0), 4) { vi_bfd40(GM_PASS); }
GM_HLE_INT (fn_801C0020, A(0), 4) { vi_c0020(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=sdkav)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses): ARC's handle and
   file-info accessors and AX's three voice-parameter helpers, over a scratch object whose words are small
   numbers or pointers into the scratch (the low 128 KB, where a small number used as a pointer lands,
   compared and put back too); run once, from ARCInitHandle's first call. */
#define AV_SCRATCH          0x80380000u
#define AV_SCRATCH_LEN      0x2000
#define AV_S_PTR            (AV_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define AV_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define AV_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define AV_LOWMEM_LEN       0x20000
#define AV_ROUNDS           300
static const gm_test_t av_tests[] = {
    GM_TEST(ARCFastOpen, 0, "iP"), GM_TEST(ARCGetStartAddrInMem, 0, ""), GM_TEST(ARCGetStartOffset, 0, ""),
    GM_TEST(ARCGetLength, 0, ""), GM_TEST(ARCClose, 0, ""), GM_TEST(ARCCloseDir, 0, ""),
    GM_TEST(fn_801A2190, 0, "PP"), GM_TEST(fn_801A2200, 0, "PP"), GM_TEST(fn_801A2E30, 0, ""),
};
static void av_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < AV_SCRATCH_LEN; a += 4)
        gm_set_u32(AV_SCRATCH + a, gm_rand() % 2 ? AV_SCRATCH + (gm_rand() % AV_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t av_arg(char k) {
    if (k == 'P') return AV_SCRATCH + (gm_rand() % AV_S_PTRS & ~3u);
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void av_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("sdkav")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { AV_S_PTR, AV_SCRATCH_LEN - 0x1000, AV_SCRATCH, 0x1000, AV_LOWMEM, AV_LOWMEM_LEN };
    const gm_selftest_t t = { "sdkav", av_tests, (int)(sizeof av_tests / sizeof *av_tests), AV_ROUNDS, r, 3, av_randomize, av_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
