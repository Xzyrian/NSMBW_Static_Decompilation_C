/* gm_sdk_wpad.c - the Wii SDK's remote libraries, the functions of them that run under the port (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 7): WPAD (the controller state machine, the HID reports and their
 * parsers, the extensions, the speaker stream, the motor, DPD, the memory / register reads and writes), KPAD
 * (the processed input the game reads: pointer, acceleration, stick, DPD) and the part of WUD that WPAD calls
 * above the port's boundary (the device list, the allocator, the HID callbacks' registration):
 * 0x801DFB20-0x801F6A00, after the WPAD functions of the NAND / SC row and before the Bluetooth stack.
 *
 * The port's own replacements in this range stay where they are and are not repeated here (rt_wiimote.c,
 * track A4): WUDInit, WUDShutdown, WUDSetVisibility, WUDSetSniffMode, WUDGetBufferStatus, _WUDGetDevAddr,
 * _WUDGetQueuedSize (fn_801F61C0), _WUDGetNotAckedSize (fn_801F6220), _WUDGetLinkNumber,
 * WUDSetDisableChannel (fn_801F3AA0) and WUDStartSync (fn_801F36F0). The remotes hand their HID reports to
 * WPAD's receive callback directly; what is here calls the hooked functions through their entries as the
 * original does.
 *
 * What is not here: the USB library (IUSB_*: only the Bluetooth stack's USB transport calls it) and the
 * WUD functions under WUDInit / WUDShutdown / the pairing (sync) state machine and the Bluetooth stack's
 * device-status callbacks - nothing reaches them under the port, so they stay recompiled.
 *
 * Names: the symbol map's (config/symbols.txt) where it has them (<library>_<name>); the rest by address
 * (<library>_<5 hex>), with what calls them. The SDK's globals are D_<address> with their section.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (if / else,
 * for (;;) loops with GM_LOOP() on every edge the PowerPC code branches back on - the polls of the
 * deterministic clock stay where they were -, no gotos), checked against the PowerPC control flow (the same
 * statements, conditions, polls and returns in the same order on every path). The interrupt-disabled
 * sections keep their OSDisableInterrupts / OSRestoreInterrupts calls where the original makes them.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (SDK code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */

/* ---- addresses: the symbol map's names (config/symbols.txt) where it has them, the rest D_<address>
   with its section (by use); float constants F_<value>, doubles D_<value> */
#define D_800000F8                       0x800000F8u /* (by use) */
#define FN_801DFC40                      0x801DFC40u /* hle_fn_801DFC40 (a function pointer) */
#define FN_801DFD10                      0x801DFD10u /* hle_fn_801DFD10 (a function pointer) */
#define FN_801DFE00                      0x801DFE00u /* hle_fn_801DFE00 (a function pointer) */
#define FN_801E0E10                      0x801E0E10u /* hle_fn_801E0E10 (a function pointer) */
#define FN_801E1260                      0x801E1260u /* hle_fn_801E1260 (a function pointer) */
#define FN_801E3980                      0x801E3980u /* hle_fn_801E3980 (a function pointer) */
#define FN_801E5460                      0x801E5460u /* hle_fn_801E5460 (a function pointer) */
#define FN_801EC770                      0x801EC770u /* hle_fn_801EC770 (a function pointer) */
#define FN_801EC8A0                      0x801EC8A0u /* hle_fn_801EC8A0 (a function pointer) */
#define FN_801EDF40                      0x801EDF40u /* hle_fn_801EDF40 (a function pointer) */
#define FN_801EE110                      0x801EE110u /* hle_fn_801EE110 (a function pointer) */
#define FN_801EE130                      0x801EE130u /* hle_fn_801EE130 (a function pointer) */
#define FN_801EE190                      0x801EE190u /* hle_fn_801EE190 (a function pointer) */
#define FN_801EE230                      0x801EE230u /* hle_fn_801EE230 (a function pointer) */
#define FN_801F07B0                      0x801F07B0u /* hle_fn_801F07B0 (a function pointer) */
#define FN_801F0830                      0x801F0830u /* hle_fn_801F0830 (a function pointer) */
#define FN_801F08C0                      0x801F08C0u /* hle_fn_801F08C0 (a function pointer) */
#define FN_801F0940                      0x801F0940u /* hle_fn_801F0940 (a function pointer) */
#define FN_DELETEFLUSHCALLBACK           0x801F1620u /* DeleteFlushCallback (a function pointer) */
#define FN_801F1930                      0x801F1930u /* hle_fn_801F1930 (a function pointer) */
#define FN_801F1C80                      0x801F1C80u /* hle_fn_801F1C80 (a function pointer) */
#define D_802F6CD8                       0x802F6CD8u /* (rodata, by use) */
#define D_802F6D08                       0x802F6D08u /* (rodata, by use) */
#define D_802F6D18                       0x802F6D18u /* (rodata, by use) */
#define D_80343A68                       0x80343A68u /* (data, by use) */
#define D_80343BDC                       0x80343BDCu /* (data, by use) */
#define D_80343C14                       0x80343C14u /* (data, by use) */
#define D_80343C24                       0x80343C24u /* (data, by use) */
#define D_80343C24_14                    0x80343C38u /* D_80343C24 + 0x14 */
#define D_80343C24_28                    0x80343C4Cu /* D_80343C24 + 0x28 */
#define D_80343C24_3C                    0x80343C60u /* D_80343C24 + 0x3C */
#define D_80343C24_54                    0x80343C78u /* D_80343C24 + 0x54 */
#define D_80343CC0                       0x80343CC0u /* (data, by use) */
#define D_80343CD8                       0x80343CD8u /* (data, by use) */
#define D_80343D0C                       0x80343D0Cu /* (data, by use) */
#define D_80343D60                       0x80343D60u /* (data, by use) */
#define JUMPTABLE_80343DB0               0x80343DB0u /* a jump table */
#define JUMPTABLE_80343DE4               0x80343DE4u /* a jump table */
#define JUMPTABLE_80343E18               0x80343E18u /* a jump table */
#define JUMPTABLE_80343E4C               0x80343E4Cu /* a jump table */
#define D_80343E90                       0x80343E90u /* (data, by use) */
#define D_80343F10                       0x80343F10u /* (data, by use) */
#define D_80343F10_2C                    0x80343F3Cu /* D_80343F10 + 0x2C */
#define D_80343F10_40                    0x80343F50u /* D_80343F10 + 0x40 */
#define D_80343F10_58                    0x80343F68u /* D_80343F10 + 0x58 */
#define D_80343F10_9C                    0x80343FACu /* D_80343F10 + 0x9C */
#define D_80343F10_B0                    0x80343FC0u /* D_80343F10 + 0xB0 */
#define D_80343F10_D0                    0x80343FE0u /* D_80343F10 + 0xD0 */
#define D_80343F10_F0                    0x80344000u /* D_80343F10 + 0xF0 */
#define D_80343F10_124                   0x80344034u /* D_80343F10 + 0x124 */
#define D_80343F10_140                   0x80344050u /* D_80343F10 + 0x140 */
#define D_80343F10_154                   0x80344064u /* D_80343F10 + 0x154 */
#define D_80343F10_160                   0x80344070u /* D_80343F10 + 0x160 */
#define D_80343F10_170                   0x80344080u /* D_80343F10 + 0x170 */
#define D_80343F10_198                   0x803440A8u /* D_80343F10 + 0x198 */
#define D_80343F10_1C0                   0x803440D0u /* D_80343F10 + 0x1C0 */
#define D_80343F10_1DC                   0x803440ECu /* D_80343F10 + 0x1DC */
#define D_80343F10_1F0                   0x80344100u /* D_80343F10 + 0x1F0 */
#define D_80343F10_220                   0x80344130u /* D_80343F10 + 0x220 */
#define D_80343F10_250                   0x80344160u /* D_80343F10 + 0x250 */
#define D_80343F10_278                   0x80344188u /* D_80343F10 + 0x278 */
#define D_80343F10_2A0                   0x803441B0u /* D_80343F10 + 0x2A0 */
#define D_80343F10_2C8                   0x803441D8u /* D_80343F10 + 0x2C8 */
#define D_80343F10_2F0                   0x80344200u /* D_80343F10 + 0x2F0 */
#define D_80343F10_318                   0x80344228u /* D_80343F10 + 0x318 */
#define D_80343F10_340                   0x80344250u /* D_80343F10 + 0x340 */
#define D_80343F10_358                   0x80344268u /* D_80343F10 + 0x358 */
#define D_80343F10_370                   0x80344280u /* D_80343F10 + 0x370 */
#define D_80343F10_37C                   0x8034428Cu /* D_80343F10 + 0x37C */
#define D_80343F10_388                   0x80344298u /* D_80343F10 + 0x388 */
#define D_80343F10_394                   0x803442A4u /* D_80343F10 + 0x394 */
#define D_80343F10_3A8                   0x803442B8u /* D_80343F10 + 0x3A8 */
#define D_803442C8                       0x803442C8u /* (data, by use) */
#define D_803442DC                       0x803442DCu /* (data, by use) */
#define D_803442DC_18                    0x803442F4u /* D_803442DC + 0x18 */
#define D_803442DC_30                    0x8034430Cu /* D_803442DC + 0x30 */
#define D_803442DC_44                    0x80344320u /* D_803442DC + 0x44 */
#define D_803442DC_54                    0x80344330u /* D_803442DC + 0x54 */
#define D_803442DC_60                    0x8034433Cu /* D_803442DC + 0x60 */
#define D_803442DC_6C                    0x80344348u /* D_803442DC + 0x6C */
#define D_803442DC_8C                    0x80344368u /* D_803442DC + 0x8C */
#define D_803442DC_98                    0x80344374u /* D_803442DC + 0x98 */
#define D_803442DC_B4                    0x80344390u /* D_803442DC + 0xB4 */
#define D_803442DC_D4                    0x803443B0u /* D_803442DC + 0xD4 */
#define D_803442DC_E4                    0x803443C0u /* D_803442DC + 0xE4 */
#define D_803442DC_110                   0x803443ECu /* D_803442DC + 0x110 */
#define D_80344400                       0x80344400u /* (data, by use) */
#define D_80344400_30                    0x80344430u /* D_80344400 + 0x30 */
#define D_80344400_930                   0x80344D30u /* D_80344400 + 0x930 */
#define D_80344400_960                   0x80344D60u /* D_80344400 + 0x960 */
#define D_80344400_1260                  0x80345660u /* D_80344400 + 0x1260 */
#define D_80344400_127C                  0x8034567Cu /* D_80344400 + 0x127C */
#define D_80344400_12A4                  0x803456A4u /* D_80344400 + 0x12A4 */
#define D_80344400_12CC                  0x803456CCu /* D_80344400 + 0x12CC */
#define D_80344400_12E8                  0x803456E8u /* D_80344400 + 0x12E8 */
#define D_80344400_1308                  0x80345708u /* D_80344400 + 0x1308 */
#define D_80345770                       0x80345770u /* (data, by use) */
#define D_80345FB8                       0x80345FB8u /* (data, by use) */
#define D_80346220                       0x80346220u /* (data, by use) */
#define D_80346234                       0x80346234u /* (data, by use) */
#define D_803462C0                       0x803462C0u /* (data, by use) */
#define D_803462D0                       0x803462D0u /* (data, by use) */
#define D_803462E0                       0x803462E0u /* (data, by use) */
#define D_803462F4                       0x803462F4u /* (data, by use) */
#define D_80346308                       0x80346308u /* (data, by use) */
#define D_80346308_D8                    0x803463E0u /* D_80346308 + 0xD8 */
#define D_80346308_104                   0x8034640Cu /* D_80346308 + 0x104 */
#define D_80346308_118                   0x80346420u /* D_80346308 + 0x118 */
#define D_80346308_128                   0x80346430u /* D_80346308 + 0x128 */
#define D_80346308_148                   0x80346450u /* D_80346308 + 0x148 */
#define D_80346308_174                   0x8034647Cu /* D_80346308 + 0x174 */
#define D_803464AC                       0x803464ACu /* (data, by use) */
#define D_80346764                       0x80346764u /* (data, by use) */
#define D_80346780                       0x80346780u /* (data, by use) */
#define D_803467B8                       0x803467B8u /* (data, by use) */
#define D_80346804                       0x80346804u /* (data, by use) */
#define D_80346820                       0x80346820u /* (data, by use) */
#define D_8034691C                       0x8034691Cu /* (data, by use) */
#define D_8034691C_44                    0x80346960u /* D_8034691C + 0x44 */
#define D_8034691C_5C                    0x80346978u /* D_8034691C + 0x5C */
#define D_8034691C_94                    0x803469B0u /* D_8034691C + 0x94 */
#define D_8034691C_B8                    0x803469D4u /* D_8034691C + 0xB8 */
#define D_8034691C_CC                    0x803469E8u /* D_8034691C + 0xCC */
#define D_8034691C_DC                    0x803469F8u /* D_8034691C + 0xDC */
#define D_8039E330                       0x8039E330u /* (bss, by use) */
#define D_8039E330_C                     0x8039E33Cu /* D_8039E330 + 0xC */
#define D_8039F340                       0x8039F340u /* (bss, by use) */
#define D_803A1A60                       0x803A1A60u /* (bss, by use) */
#define D_803A1A60_10                    0x803A1A70u /* D_803A1A60 + 0x10 */
#define D_803A1A60_20                    0x803A1A80u /* D_803A1A60 + 0x20 */
#define D_803A1A60_30                    0x803A1A90u /* D_803A1A60 + 0x30 */
#define D_803A1A60_40                    0x803A1AA0u /* D_803A1A60 + 0x40 */
#define D_803A1AB0                       0x803A1AB0u /* (bss, by use) */
#define D_803A1AC8                       0x803A1AC8u /* (bss, by use) */
#define D_803A30A8                       0x803A30A8u /* (bss, by use) */
#define D_803A30D8                       0x803A30D8u /* (bss, by use) */
#define D_803A30F8                       0x803A30F8u /* (bss, by use) */
#define D_803A30F8_8                     0x803A3100u /* D_803A30F8 + 0x8 */
#define D_803A30F8_10                    0x803A3108u /* D_803A30F8 + 0x10 */
#define D_803A30F8_18                    0x803A3110u /* D_803A30F8 + 0x18 */
#define D_803A3120                       0x803A3120u /* (bss, by use) */
#define D_803A3120_4                     0x803A3124u /* D_803A3120 + 0x4 */
#define D_803A3120_8                     0x803A3128u /* D_803A3120 + 0x8 */
#define D_803A3120_C                     0x803A312Cu /* D_803A3120 + 0xC */
#define D_803A3120_D                     0x803A312Du /* D_803A3120 + 0xD */
#define D_803A3120_F                     0x803A312Fu /* D_803A3120 + 0xF */
#define D_803A3120_10                    0x803A3130u /* D_803A3120 + 0x10 */
#define D_803A3120_12                    0x803A3132u /* D_803A3120 + 0x12 */
#define D_803A3120_13                    0x803A3133u /* D_803A3120 + 0x13 */
#define D_803A3120_E4                    0x803A3204u /* D_803A3120 + 0xE4 */
#define D_803A3120_124                   0x803A3244u /* D_803A3120 + 0x124 */
#define D_803A3120_4A4                   0x803A35C4u /* D_803A3120 + 0x4A4 */
#define D_803A3120_4E4                   0x803A3604u /* D_803A3120 + 0x4E4 */
#define D_803A3120_6E5                   0x803A3805u /* D_803A3120 + 0x6E5 */
#define D_803A3120_6E8                   0x803A3808u /* D_803A3120 + 0x6E8 */
#define D_803A3120_6EC                   0x803A380Cu /* D_803A3120 + 0x6EC */
#define D_803A3120_6F0                   0x803A3810u /* D_803A3120 + 0x6F0 */
#define D_803A3120_6F4                   0x803A3814u /* D_803A3120 + 0x6F4 */
#define D_803A3120_6F8                   0x803A3818u /* D_803A3120 + 0x6F8 */
#define D_803A3120_708                   0x803A3828u /* D_803A3120 + 0x708 */
#define D_803A3120_710                   0x803A3830u /* D_803A3120 + 0x710 */
#define D_803A39D8                       0x803A39D8u /* (bss, by use) */
#define D_803A3E40                       0x803A3E40u /* (bss, by use) */
#define D_803A3E40_6                     0x803A3E46u /* D_803A3E40 + 0x6 */
#define D_803A3E40_80                    0x803A3EC0u /* D_803A3E40 + 0x80 */
#define D_803A3EE0                       0x803A3EE0u /* (bss, by use) */
#define D_803A3EE0_40                    0x803A3F20u /* D_803A3EE0 + 0x40 */
#define D_803A3EE0_CC                    0x803A3FACu /* D_803A3EE0 + 0xCC */
#define D_803A4080                       0x803A4080u /* (bss, by use) */
#define D_803A4080_1000                  0x803A5080u /* D_803A4080 + 0x1000 */
#define D_80429808                       0x80429808u /* (sdata, by use) */
#define D_8042980C                       0x8042980Cu /* (sdata, by use) */
#define D_80429814                       0x80429814u /* (sdata, by use) */
#define D_80429820                       0x80429820u /* (sdata, by use) */
#define D_80429824                       0x80429824u /* (sdata, by use) */
#define D_80429828                       0x80429828u /* (sdata, by use) */
#define D_8042982C                       0x8042982Cu /* (sdata, by use) */
#define D_80429830                       0x80429830u /* (sdata, by use) */
#define D_80429834                       0x80429834u /* (sdata, by use) */
#define D_80429838                       0x80429838u /* (sdata, by use) */
#define D_8042983C                       0x8042983Cu /* (sdata, by use) */
#define D_80429840                       0x80429840u /* (sdata, by use) */
#define D_80429844                       0x80429844u /* (sdata, by use) */
#define D_80429848                       0x80429848u /* (sdata, by use) */
#define D_8042984C                       0x8042984Cu /* (sdata, by use) */
#define D_80429850                       0x80429850u /* (sdata, by use) */
#define D_80429854                       0x80429854u /* (sdata, by use) */
#define D_80429858                       0x80429858u /* (sdata, by use) */
#define D_8042985C                       0x8042985Cu /* (sdata, by use) */
#define D_80429860                       0x80429860u /* (sdata, by use) */
#define D_80429864                       0x80429864u /* (sdata, by use) */
#define D_80429868                       0x80429868u /* (sdata, by use) */
#define D_8042986C                       0x8042986Cu /* (sdata, by use) */
#define D_80429870                       0x80429870u /* (sdata, by use) */
#define D_80429874                       0x80429874u /* (sdata, by use) */
#define D_80429878                       0x80429878u /* (sdata, by use) */
#define D_8042987C                       0x8042987Cu /* (sdata, by use) */
#define D_80429880                       0x80429880u /* (sdata, by use) */
#define D_80429884                       0x80429884u /* (sdata, by use) */
#define D_80429888                       0x80429888u /* (sdata, by use) */
#define D_8042988C                       0x8042988Cu /* (sdata, by use) */
#define D_80429890                       0x80429890u /* (sdata, by use) */
#define D_80429894                       0x80429894u /* (sdata, by use) */
#define D_80429898                       0x80429898u /* (sdata, by use) */
#define D_8042989C                       0x8042989Cu /* (sdata, by use) */
#define D_804298B0                       0x804298B0u /* (sdata, by use) */
#define __OSINIPL                        0x8042A638u /* __OSInIPL */
#define D_8042AAA8                       0x8042AAA8u /* (sbss, by use) */
#define D_8042AAB0                       0x8042AAB0u /* (sbss, by use) */
#define D_8042AAB7                       0x8042AAB7u /* (sbss, by use) */
#define D_8042AAB8                       0x8042AAB8u /* (sbss, by use) */
#define D_8042AABC                       0x8042AABCu /* (sbss, by use) */
#define D_8042AABD                       0x8042AABDu /* (sbss, by use) */
#define D_8042AABE                       0x8042AABEu /* (sbss, by use) */
#define D_8042AAC8                       0x8042AAC8u /* (sbss, by use) */
#define D_8042AACC                       0x8042AACCu /* (sbss, by use) */
#define D_8042AAD0                       0x8042AAD0u /* (sbss, by use) */
#define D_8042AAD4                       0x8042AAD4u /* (sbss, by use) */
#define D_8042AAD8                       0x8042AAD8u /* (sbss, by use) */
#define D_8042AADC                       0x8042AADCu /* (sbss, by use) */
#define D_8042AAE0                       0x8042AAE0u /* (sbss, by use) */
#define D_8042AAE1                       0x8042AAE1u /* (sbss, by use) */
#define D_8042AAE2                       0x8042AAE2u /* (sbss, by use) */
#define D_8042AAE3                       0x8042AAE3u /* (sbss, by use) */
#define D_8042AAE8                       0x8042AAE8u /* (sbss, by use) */
#define D_8042AAEC                       0x8042AAECu /* (sbss, by use) */
#define D_8042AAF0                       0x8042AAF0u /* (sbss, by use) */
#define D_8042AAF4                       0x8042AAF4u /* (sbss, by use) */
#define D_8042AAF8                       0x8042AAF8u /* (sbss, by use) */
#define D_8042AAFC                       0x8042AAFCu /* (sbss, by use) */
#define D_8042AB00                       0x8042AB00u /* (sbss, by use) */
#define D_8042AB04                       0x8042AB04u /* (sbss, by use) */
#define D_8042AB08                       0x8042AB08u /* (sbss, by use) */
#define D_8042AB10                       0x8042AB10u /* (sbss, by use) */
#define D_8042AB12                       0x8042AB12u /* (sbss, by use) */
#define D_8042AB13                       0x8042AB13u /* (sbss, by use) */
#define D_8042AB14                       0x8042AB14u /* (sbss, by use) */
#define D_8042AB15                       0x8042AB15u /* (sbss, by use) */
#define D_8042AB16                       0x8042AB16u /* (sbss, by use) */
#define D_8042AB18                       0x8042AB18u /* (sbss, by use) */
#define D_8042AB1C                       0x8042AB1Cu /* (sbss, by use) */
#define D_8042AB38                       0x8042AB38u /* (sbss, by use) */
#define D_8042AB48                       0x8042AB48u /* (sbss, by use) */
#define D_8042AB4C                       0x8042AB4Cu /* (sbss, by use) */
#define D_8042AB54                       0x8042AB54u /* (sbss, by use) */
#define D_8042AB64                       0x8042AB64u /* (sbss, by use) */
#define F_7_46261eM41                    0x8042E2E0u /* 7.46261497e-41f */
#define D_8042E2E4                       0x8042E2E4u /* (sdata2, by use) */
#define D_8042E2E6                       0x8042E2E6u /* (sdata2, by use) */
#define F_1_16644eM38                    0x8042E2E8u /* 1.16643636e-38f */
#define F_7_52328eM37                    0x8042E2ECu /* 7.52327774e-37f */
#define F_8_54083eM39                    0x8042E2F0u /* 8.54083146e-39f */
#define F_2_38053eM37                    0x8042E2F4u /* 2.38052718e-37f */
#define F_0                              0x8042E2F8u /* 0f */
#define F_0_25                           0x8042E2FCu /* 0.25f */
#define F_126_5                          0x8042E300u /* 126.5f */
#define F_1332_5                         0x8042E304u /* 1332.5f */
#define D_0_0949343                      0x8042E308u /* 0.094934336841106415 (double) */
#define F_93                             0x8042E310u /* 93f */
#define F_1337_4                         0x8042E314u /* 1337.40002f */
#define D_0_0695379                      0x8042E318u /* 0.069537907838821411 (double) */
#define F_M1                             0x8042E320u /* -1f */
#define F_383_5                          0x8042E324u /* 383.5f */
#define F_511_5                          0x8042E328u /* 511.5f */
#define D_I2F                            0x8042E330u /* the int-to-float magic (double 0x4330000080000000) */
#define F_3_14159                        0x8042E338u /* 3.14159203f */
#define D_U2F                            0x8042E340u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define F_0_E348                         0x8042E348u /* 0f */
#define F_0_5                            0x8042E34Cu /* 0.5f */
#define F_M1_E350                        0x8042E350u /* -1f */
#define F_1                              0x8042E354u /* 1f */
#define F_M0_75                          0x8042E358u /* -0.75f */
#define F_0_75                           0x8042E35Cu /* 0.75f */
#define F_2                              0x8042E360u /* 2f */
#define D_I2F_E368                       0x8042E368u /* the int-to-float magic (double 0x4330000080000000) */
#define F_0_00195312                     0x8042E370u /* 0.001953125f */
#define F_0_999023                       0x8042E374u /* 0.999023438f */
#define F_0_749023                       0x8042E378u /* 0.749023438f */
#define D_0                              0x8042E380u /* 0 (double) */
#define D_M0_5                           0x8042E388u /* -0.5 (double) */
#define D_U2F_E390                       0x8042E390u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define F_0_383864                       0x8042E398u /* 0.383863986f */
#define F_0_0174533                      0x8042E39Cu /* 0.0174532924f */
#define F_9_18369eM41                    0x8042E3A0u /* 9.18368975e-41f */
#define D_8042E3A4                       0x8042E3A4u /* (sdata2, by use) */
#define F_0_01                           0x8042E3A8u /* 0.00999999978f */
#define F_0_005                          0x8042E3ACu /* 0.00499999989f */
#define F_0_2                            0x8042E3B0u /* 0.200000003f */
#define F_M0_2                           0x8042E3B4u /* -0.200000003f */
#define D_80808081                       0x80808081u /* (sbss2, by use) */


/* ================================================================== WPAD: the remotes' controller state machine, reports, extensions, speaker, motor, DPD (0x801DFB20-0x801EA940) */

/* 0x801DFB20 WPADGetWorkMemorySize - called by: fn_800E4B60[hooked] */
static void wpad_WPADGetWorkMemorySize(GM_CTX) {
    hle_fn_801F3300(ctx, base);
}

/* 0x801DFB30 fn_801DFB30 - called by: fn_801ED3C0, fn_801EDAF0, rel:d_basesNP@80781034, gm_file_select.c */
static void wpad_dfb30(GM_CTX) {
    hle_WUDGetStatus(ctx, base);
}

/* 0x801DFB40 WPADGetRadioSensitivity - called by: fn_80173620 */
static void wpad_WPADGetRadioSensitivity(GM_CTX) {
    I2_FN(0x801DFB40u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(31, gm_u32(R(4) + R(0)));
    BL(0x801DFB64u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u8(R(31) + 2435));
    BL(0x801DFB6Cu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801DFB90 WPADGetSpeakerVolume - called by: fn_801EE230 */
static void wpad_WPADGetSpeakerVolume(GM_CTX) {
    I2_FN(0x801DFB90u);
    BL(0x801DFBA4u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u8(D_8042AABC));
    BL(0x801DFBACu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801DFBD0 fn_801DFBD0 - called by: execute__13dRemoconMng_cFv[hooked], gm_d_sys.c */
static void wpad_dfbd0(GM_CTX) {
    I2_FN(0x801DFBD0u);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    NV_R(30, 0);
    BL(0x801DFBF8u, hle_WUDGetStatus);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if (CR_BIT(ctx, 2)) {
        BL(0x801DFC04u, hle_fn_801F51A0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = R(31);
            R(3) = 0;
            BL(0x801DFC18u, hle_WUDSetVisibility);
            NV_R(30, 1);
        }
    }
    R(3) = R(30);
}

/* 0x801DFC40 fn_801DFC40 - called by: fn_801DFE00 */
static void wpad_dfc40(GM_CTX) {
    I2_FN(0x801DFC40u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, D_8039E330);
    NV_R(30, rotl32(R(3), 2) & 0xFFFFFFFCu);
    NV_R(29, gm_u32(R(31) + R(30)));
    if (!CR_BIT(ctx, 2)) {
        BL(0x801DFC94u, OSDisableInterrupts_801B1140);
        NV_R(29, gm_u32(R(29) + 2236));
        BL(0x801DFC9Cu, hle_OSRestoreInterrupts);
        cr_cmp_s(ctx, 0, (int32_t)R(29), -1);
        if (!CR_BIT(ctx, 2)) {
            NV_R(30, gm_u32(R(31) + R(30)));
            BL(0x801DFCACu, OSDisableInterrupts_801B1140);
            NV_R(30, gm_u8(R(30) + 2243));
            BL(0x801DFCB4u, hle_OSRestoreInterrupts);
            R(3) = R(30);
            BL(0x801DFCBCu, hle__WUDGetDevAddr);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(1) + 8;
                R(4) = 0;
                R(5) = 6;
                BL(0x801DFCE8u, memset_800046B4);
            } else {
                R(4) = R(3);
                R(3) = R(1) + 8;
                R(5) = 6;
                BL(0x801DFCD4u, hle_memcpy);
            }
            R(3) = R(1) + 8;
            BL(0x801DFCF0u, hle_btm_remove_acl);
        }
    } else {
        R(0) = 1;
        gm_set_u32(R(29) + 2268, R(0));
        R(12) = gm_u32(R(29) + 2212);
        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
        if (!CR_BIT(ctx, 2)) {
            ctx->ctr = R(12);
            { ctx->lr = 0x801DFC8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x801DFD10 fn_801DFD10 - called by: fn_801DFE00 */
static void wpad_dfd10(GM_CTX) {
    I2_FN(0x801DFD10u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, D_8039E330);
    NV_R(30, rotl32(R(3), 2) & 0xFFFFFFFCu);
    NV_R(28, gm_u32(R(31) + R(30)));
    if (!CR_BIT(ctx, 2)) {
        BL(0x801DFD48u, OSDisableInterrupts_801B1140);
        R(0) = 0;
        gm_set_u8(R(28) + 352, R(0));
        NV_R(29, R(3));
        R(4) = 0;
        gm_set_u8(R(28) + 353, R(0));
        R(0) = gm_u32(R(28) + 360);
        R(3) = gm_u32(R(28) + 356);
        R(5) = (int32_t)R(0) * 48;
        BL(0x801DFD6Cu, memset_800046B4);
        R(3) = R(29);
        BL(0x801DFD74u, hle_OSRestoreInterrupts);
        NV_R(29, gm_u32(R(31) + R(30)));
        BL(0x801DFD7Cu, OSDisableInterrupts_801B1140);
        NV_R(29, gm_u32(R(29) + 2236));
        BL(0x801DFD84u, hle_OSRestoreInterrupts);
        cr_cmp_s(ctx, 0, (int32_t)R(29), -1);
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, gm_u32(R(31) + R(30)));
            BL(0x801DFD94u, OSDisableInterrupts_801B1140);
            NV_R(29, gm_u8(R(29) + 2243));
            BL(0x801DFD9Cu, hle_OSRestoreInterrupts);
            R(3) = R(29);
            BL(0x801DFDA4u, hle__WUDGetDevAddr);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(1) + 8;
                R(4) = 0;
                R(5) = 6;
                BL(0x801DFDD0u, memset_800046B4);
            } else {
                R(4) = R(3);
                R(3) = R(1) + 8;
                R(5) = 6;
                BL(0x801DFDBCu, hle_memcpy);
            }
            R(3) = R(1) + 8;
            BL(0x801DFDD8u, hle_btm_remove_acl);
        }
    }
}

/* 0x801DFE00 fn_801DFE00 - called by: fn_801E0820 */
static void wpad_dfe00(GM_CTX) {
    I2_FN(0x801DFE00u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    NV_R(27, R(3));
    R(5) = D_8039E330;
    NV_R(26, R(4));
    NV_R(29, gm_u32(R(5) + R(0)));
    if (!CR_BIT(ctx, 2)) {
        BL(0x801DFE38u, OSDisableInterrupts_801B1140);
        R(4) = cntlzw(R(26));
        R(0) = 0;
        R(4) = rotl32(R(4), 27) & 0x7FFFFFFu;
        gm_set_u32(R(29) + 2272, R(4));
        gm_set_u32(R(29) + 2236, R(0));
        BL(0x801DFE50u, hle_OSRestoreInterrupts);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        NV_R(31, 42);
        if (CR_BIT(ctx, 2)) NV_R(31, 20);
        R(3) = cntlzw(R(26));
        R(0) = gm_u32(R(29) + 2272);
        R(4) = rotl32(R(3), 27) & 0x1u;
        R(5) = (uint32_t)-(int32_t)R(4);
        cr_cmp_s(ctx, 6, (int32_t)R(0), 0);
        NV_R(28, R(5) & 0x176Cu);
        CR0(ctx, R(28));
        R(3) = D_80343BDC;
        R(4) = D_80343C14;
        if (!CR_BIT(ctx, 26)) R(4) = D_80429808;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801DFE98u, hle_fn_801EA8F0);
        R(0) = gm_u8(R(29) + 2241);
        R(3) = 1;
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 2)) { uint32_t s_ = R(27) & 63; R(3) = s_ > 31 ? 0 : R(3) << s_; }
        NV_R(30, 0x801E0000u);
        R(5) = gm_u8(R(29) + 2446);
        NV_R(27, R(3) & 0xFFu);
        R(3) = R(29) + 352;
        R(6) = FN_801DFD10;
        R(4) = 0;
        BL(0x801DFEC8u, hle_fn_801E4C50);
        R(0) = 1;
        gm_set_u16(R(1) + 538, R(0));
        R(0) = 0;
        R(12) = FN_801DFD10;
        gm_set_u8(R(1) + 516, R(0));
        NV_R(30, 26);
        R(10) = gm_u32(R(1) + 520);
        R(11) = gm_u32(R(1) + 516);
        R(9) = gm_u32(R(1) + 524);
        R(8) = gm_u32(R(1) + 528);
        R(7) = gm_u32(R(1) + 532);
        R(6) = gm_u32(R(1) + 536);
        R(5) = gm_u32(R(1) + 540);
        R(4) = gm_u32(R(1) + 544);
        R(3) = gm_u32(R(1) + 548);
        R(0) = gm_u32(R(1) + 552);
        gm_set_u32(R(1) + 512, R(30));
        gm_set_u32(R(1) + 556, R(12));
        gm_set_u32(R(1) + 560, R(30));
        gm_set_u32(R(1) + 564, R(11));
        gm_set_u32(R(1) + 568, R(10));
        gm_set_u32(R(1) + 572, R(9));
        gm_set_u32(R(1) + 576, R(8));
        gm_set_u32(R(1) + 580, R(7));
        gm_set_u32(R(1) + 584, R(6));
        gm_set_u32(R(1) + 588, R(5));
        gm_set_u32(R(1) + 592, R(4));
        gm_set_u32(R(1) + 596, R(3));
        gm_set_u32(R(1) + 600, R(0));
        gm_set_u32(R(1) + 604, R(12));
        BL(0x801DFF44u, OSDisableInterrupts_801B1140);
        NV_R(30, R(3));
        BL(0x801DFF4Cu, OSDisableInterrupts_801B1140);
        R(4) = gm_u8(R(29) + 352);
        R(0) = gm_u8(R(29) + 353);
        R(0) = R(0) - R(4);
        NV_R(26, (uint32_t)(int8_t)R(0));
        CR0(ctx, R(26));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 360);
            R(0) = R(26) + R(0);
            NV_R(26, (uint32_t)(int8_t)R(0));
        }
        BL(0x801DFF70u, hle_OSRestoreInterrupts);
        R(3) = gm_u32(R(29) + 360);
        R(0) = R(3) - 1;
        cr_cmp_u(ctx, 0, R(0), R(26));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 353);
            R(4) = 0;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801DFFACu, memset_800046B4);
            R(0) = gm_u8(R(29) + 353);
            R(4) = R(1) + 560;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801DFFCCu, hle_memcpy);
            R(0) = gm_u8(R(29) + 353);
            R(3) = R(30);
            R(4) = gm_u32(R(29) + 360);
            R(6) = (uint32_t)(int8_t)R(0);
            R(4) = R(4) - 1;
            R(5) = R(6) - R(4);
            R(0) = R(6) + 1;
            R(4) = R(4) - R(6);
            R(4) = ~(R(5) | R(4));
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
            R(0) = R(0) & ~R(4);
            gm_set_u8(R(29) + 353, R(0));
            BL(0x801E0000u, hle_OSRestoreInterrupts);
        } else {
            R(3) = R(30);
            BL(0x801DFF88u, hle_OSRestoreInterrupts);
        }
        R(0) = rotl32(R(27), 4) & 0xF0u;
        gm_set_u8(R(1) + 420, R(0));
        R(0) = 1;
        NV_R(27, 17);
        gm_set_u16(R(1) + 442, R(0));
        R(12) = FN_801DFD10;
        R(11) = gm_u32(R(1) + 420);
        R(10) = gm_u32(R(1) + 424);
        R(9) = gm_u32(R(1) + 428);
        R(8) = gm_u32(R(1) + 432);
        R(7) = gm_u32(R(1) + 436);
        R(6) = gm_u32(R(1) + 440);
        R(5) = gm_u32(R(1) + 444);
        R(4) = gm_u32(R(1) + 448);
        R(3) = gm_u32(R(1) + 452);
        R(0) = gm_u32(R(1) + 456);
        gm_set_u32(R(1) + 416, R(27));
        gm_set_u32(R(1) + 460, R(12));
        gm_set_u32(R(1) + 464, R(27));
        gm_set_u32(R(1) + 468, R(11));
        gm_set_u32(R(1) + 472, R(10));
        gm_set_u32(R(1) + 476, R(9));
        gm_set_u32(R(1) + 480, R(8));
        gm_set_u32(R(1) + 484, R(7));
        gm_set_u32(R(1) + 488, R(6));
        gm_set_u32(R(1) + 492, R(5));
        gm_set_u32(R(1) + 496, R(4));
        gm_set_u32(R(1) + 500, R(3));
        gm_set_u32(R(1) + 504, R(0));
        gm_set_u32(R(1) + 508, R(12));
        BL(0x801E0080u, OSDisableInterrupts_801B1140);
        NV_R(30, R(3));
        BL(0x801E0088u, OSDisableInterrupts_801B1140);
        R(4) = gm_u8(R(29) + 352);
        R(0) = gm_u8(R(29) + 353);
        R(0) = R(0) - R(4);
        NV_R(26, (uint32_t)(int8_t)R(0));
        CR0(ctx, R(26));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 360);
            R(0) = R(26) + R(0);
            NV_R(26, (uint32_t)(int8_t)R(0));
        }
        BL(0x801E00ACu, hle_OSRestoreInterrupts);
        R(3) = gm_u32(R(29) + 360);
        R(0) = R(3) - 1;
        cr_cmp_u(ctx, 0, R(0), R(26));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 353);
            R(4) = 0;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E00E8u, memset_800046B4);
            R(0) = gm_u8(R(29) + 353);
            R(4) = R(1) + 464;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E0108u, hle_memcpy);
            R(0) = gm_u8(R(29) + 353);
            R(3) = R(30);
            R(4) = gm_u32(R(29) + 360);
            R(6) = (uint32_t)(int8_t)R(0);
            R(4) = R(4) - 1;
            R(5) = R(6) - R(4);
            R(0) = R(6) + 1;
            R(4) = R(4) - R(6);
            R(4) = ~(R(5) | R(4));
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
            R(0) = R(0) & ~R(4);
            gm_set_u8(R(29) + 353, R(0));
            BL(0x801E013Cu, hle_OSRestoreInterrupts);
        } else {
            R(3) = R(30);
            BL(0x801E00C4u, hle_OSRestoreInterrupts);
        }
        R(3) = 42;
        R(6) = FN_801DFD10;
        R(8) = 56;
        R(7) = 23;
        R(0) = 6;
        gm_set_u32(R(1) + 24, R(3));
        R(3) = R(1) + 324;
        R(4) = R(1) + 24;
        R(5) = 4;
        gm_set_u16(R(1) + 12, R(8));
        gm_set_u32(R(1) + 320, R(7));
        gm_set_u16(R(1) + 346, R(0));
        gm_set_u32(R(1) + 364, R(6));
        BL(0x801E0178u, hle_memcpy);
        R(3) = R(1) + 328;
        R(4) = R(1) + 12;
        R(5) = 2;
        BL(0x801E0188u, hle_memcpy);
        R(0) = gm_u16(R(1) + 12);
        NV_R(27, R(29) + 2356);
        gm_set_u16(R(1) + 352, R(0));
        R(12) = gm_u32(R(1) + 24);
        R(11) = gm_u32(R(1) + 320);
        R(10) = gm_u32(R(1) + 324);
        R(9) = gm_u32(R(1) + 328);
        R(8) = gm_u32(R(1) + 332);
        R(7) = gm_u32(R(1) + 336);
        R(6) = gm_u32(R(1) + 340);
        R(5) = gm_u32(R(1) + 344);
        R(4) = gm_u32(R(1) + 352);
        R(3) = gm_u32(R(1) + 360);
        R(0) = gm_u32(R(1) + 364);
        gm_set_u32(R(1) + 348, R(27));
        gm_set_u32(R(1) + 356, R(12));
        gm_set_u32(R(1) + 368, R(11));
        gm_set_u32(R(1) + 372, R(10));
        gm_set_u32(R(1) + 376, R(9));
        gm_set_u32(R(1) + 380, R(8));
        gm_set_u32(R(1) + 384, R(7));
        gm_set_u32(R(1) + 388, R(6));
        gm_set_u32(R(1) + 392, R(5));
        gm_set_u32(R(1) + 396, R(27));
        gm_set_u32(R(1) + 400, R(4));
        gm_set_u32(R(1) + 404, R(12));
        gm_set_u32(R(1) + 408, R(3));
        gm_set_u32(R(1) + 412, R(0));
        BL(0x801E01FCu, OSDisableInterrupts_801B1140);
        NV_R(30, R(3));
        BL(0x801E0204u, OSDisableInterrupts_801B1140);
        R(4) = gm_u8(R(29) + 352);
        R(0) = gm_u8(R(29) + 353);
        R(0) = R(0) - R(4);
        NV_R(26, (uint32_t)(int8_t)R(0));
        CR0(ctx, R(26));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 360);
            R(0) = R(26) + R(0);
            NV_R(26, (uint32_t)(int8_t)R(0));
        }
        BL(0x801E0228u, hle_OSRestoreInterrupts);
        R(3) = gm_u32(R(29) + 360);
        R(0) = R(3) - 1;
        cr_cmp_u(ctx, 0, R(0), R(26));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 353);
            R(4) = 0;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E0264u, memset_800046B4);
            R(0) = gm_u8(R(29) + 353);
            R(4) = R(1) + 368;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E0284u, hle_memcpy);
            R(0) = gm_u8(R(29) + 353);
            R(3) = R(30);
            R(4) = gm_u32(R(29) + 360);
            R(6) = (uint32_t)(int8_t)R(0);
            R(4) = R(4) - 1;
            R(5) = R(6) - R(4);
            R(0) = R(6) + 1;
            R(4) = R(4) - R(6);
            R(4) = ~(R(5) | R(4));
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
            R(0) = R(0) & ~R(4);
            gm_set_u8(R(29) + 353, R(0));
            BL(0x801E02B8u, hle_OSRestoreInterrupts);
        } else {
            R(3) = R(30);
            BL(0x801E0240u, hle_OSRestoreInterrupts);
        }
        R(3) = 98;
        R(6) = FN_801DFD10;
        R(8) = 56;
        R(7) = 23;
        R(0) = 6;
        gm_set_u32(R(1) + 20, R(3));
        R(3) = R(1) + 228;
        R(4) = R(1) + 20;
        R(5) = 4;
        gm_set_u16(R(1) + 10, R(8));
        gm_set_u32(R(1) + 224, R(7));
        gm_set_u16(R(1) + 250, R(0));
        gm_set_u32(R(1) + 268, R(6));
        BL(0x801E02F4u, hle_memcpy);
        R(3) = R(1) + 232;
        R(4) = R(1) + 10;
        R(5) = 2;
        BL(0x801E0304u, hle_memcpy);
        R(0) = gm_u16(R(1) + 10);
        NV_R(27, R(29) + 2356);
        gm_set_u16(R(1) + 256, R(0));
        R(12) = gm_u32(R(1) + 20);
        R(11) = gm_u32(R(1) + 224);
        R(10) = gm_u32(R(1) + 228);
        R(9) = gm_u32(R(1) + 232);
        R(8) = gm_u32(R(1) + 236);
        R(7) = gm_u32(R(1) + 240);
        R(6) = gm_u32(R(1) + 244);
        R(5) = gm_u32(R(1) + 248);
        R(4) = gm_u32(R(1) + 256);
        R(3) = gm_u32(R(1) + 264);
        R(0) = gm_u32(R(1) + 268);
        gm_set_u32(R(1) + 252, R(27));
        gm_set_u32(R(1) + 260, R(12));
        gm_set_u32(R(1) + 272, R(11));
        gm_set_u32(R(1) + 276, R(10));
        gm_set_u32(R(1) + 280, R(9));
        gm_set_u32(R(1) + 284, R(8));
        gm_set_u32(R(1) + 288, R(7));
        gm_set_u32(R(1) + 292, R(6));
        gm_set_u32(R(1) + 296, R(5));
        gm_set_u32(R(1) + 300, R(27));
        gm_set_u32(R(1) + 304, R(4));
        gm_set_u32(R(1) + 308, R(12));
        gm_set_u32(R(1) + 312, R(3));
        gm_set_u32(R(1) + 316, R(0));
        BL(0x801E0378u, OSDisableInterrupts_801B1140);
        NV_R(30, R(3));
        BL(0x801E0380u, OSDisableInterrupts_801B1140);
        R(4) = gm_u8(R(29) + 352);
        R(0) = gm_u8(R(29) + 353);
        R(0) = R(0) - R(4);
        NV_R(26, (uint32_t)(int8_t)R(0));
        CR0(ctx, R(26));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 360);
            R(0) = R(26) + R(0);
            NV_R(26, (uint32_t)(int8_t)R(0));
        }
        BL(0x801E03A4u, hle_OSRestoreInterrupts);
        R(3) = gm_u32(R(29) + 360);
        R(0) = R(3) - 1;
        cr_cmp_u(ctx, 0, R(0), R(26));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 353);
            R(4) = 0;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E03E0u, memset_800046B4);
            R(0) = gm_u8(R(29) + 353);
            R(4) = R(1) + 272;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E0400u, hle_memcpy);
            R(0) = gm_u8(R(29) + 353);
            R(3) = R(30);
            R(4) = gm_u32(R(29) + 360);
            R(6) = (uint32_t)(int8_t)R(0);
            R(4) = R(4) - 1;
            R(5) = R(6) - R(4);
            R(0) = R(6) + 1;
            R(4) = R(4) - R(6);
            R(4) = ~(R(5) | R(4));
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
            R(0) = R(0) & ~R(4);
            gm_set_u8(R(29) + 353, R(0));
            BL(0x801E0434u, hle_OSRestoreInterrupts);
        } else {
            R(3) = R(30);
            BL(0x801E03BCu, hle_OSRestoreInterrupts);
        }
        R(7) = 23;
        R(6) = FN_801DFC40;
        R(0) = 6;
        gm_set_u32(R(1) + 16, R(28));
        R(3) = R(1) + 132;
        R(4) = R(1) + 16;
        R(5) = 4;
        gm_set_u16(R(1) + 8, R(31));
        gm_set_u32(R(1) + 128, R(7));
        gm_set_u16(R(1) + 154, R(0));
        gm_set_u32(R(1) + 172, R(6));
        BL(0x801E0468u, hle_memcpy);
        R(3) = R(1) + 136;
        R(4) = R(1) + 8;
        R(5) = 2;
        BL(0x801E0478u, hle_memcpy);
        R(0) = gm_u16(R(1) + 8);
        NV_R(27, R(29) + 2356);
        gm_set_u16(R(1) + 160, R(0));
        R(12) = gm_u32(R(1) + 16);
        R(11) = gm_u32(R(1) + 128);
        R(10) = gm_u32(R(1) + 132);
        R(9) = gm_u32(R(1) + 136);
        R(8) = gm_u32(R(1) + 140);
        R(7) = gm_u32(R(1) + 144);
        R(6) = gm_u32(R(1) + 148);
        R(5) = gm_u32(R(1) + 152);
        R(4) = gm_u32(R(1) + 160);
        R(3) = gm_u32(R(1) + 168);
        R(0) = gm_u32(R(1) + 172);
        gm_set_u32(R(1) + 156, R(27));
        gm_set_u32(R(1) + 164, R(12));
        gm_set_u32(R(1) + 176, R(11));
        gm_set_u32(R(1) + 180, R(10));
        gm_set_u32(R(1) + 184, R(9));
        gm_set_u32(R(1) + 188, R(8));
        gm_set_u32(R(1) + 192, R(7));
        gm_set_u32(R(1) + 196, R(6));
        gm_set_u32(R(1) + 200, R(5));
        gm_set_u32(R(1) + 204, R(27));
        gm_set_u32(R(1) + 208, R(4));
        gm_set_u32(R(1) + 212, R(12));
        gm_set_u32(R(1) + 216, R(3));
        gm_set_u32(R(1) + 220, R(0));
        BL(0x801E04ECu, OSDisableInterrupts_801B1140);
        NV_R(26, R(3));
        BL(0x801E04F4u, OSDisableInterrupts_801B1140);
        R(4) = gm_u8(R(29) + 352);
        R(0) = gm_u8(R(29) + 353);
        R(0) = R(0) - R(4);
        NV_R(27, (uint32_t)(int8_t)R(0));
        CR0(ctx, R(27));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 360);
            R(0) = R(27) + R(0);
            NV_R(27, (uint32_t)(int8_t)R(0));
        }
        BL(0x801E0518u, hle_OSRestoreInterrupts);
        R(3) = gm_u32(R(29) + 360);
        R(0) = R(3) - 1;
        cr_cmp_u(ctx, 0, R(0), R(27));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 353);
            R(4) = 0;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E0554u, memset_800046B4);
            R(0) = gm_u8(R(29) + 353);
            R(4) = R(1) + 176;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E0574u, hle_memcpy);
            R(0) = gm_u8(R(29) + 353);
            R(3) = R(26);
            R(4) = gm_u32(R(29) + 360);
            R(6) = (uint32_t)(int8_t)R(0);
            R(4) = R(4) - 1;
            R(5) = R(6) - R(4);
            R(0) = R(6) + 1;
            R(4) = R(4) - R(6);
            R(4) = ~(R(5) | R(4));
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
            R(0) = R(0) & ~R(4);
            gm_set_u8(R(29) + 353, R(0));
            BL(0x801E05A8u, hle_OSRestoreInterrupts);
        } else {
            R(3) = R(26);
            BL(0x801E0530u, hle_OSRestoreInterrupts);
        }
        R(11) = 0;
        gm_set_u8(R(1) + 36, R(11));
        R(0) = 1;
        R(12) = 21;
        gm_set_u16(R(1) + 58, R(0));
        R(10) = gm_u32(R(1) + 36);
        R(9) = gm_u32(R(1) + 40);
        R(8) = gm_u32(R(1) + 44);
        R(7) = gm_u32(R(1) + 48);
        R(6) = gm_u32(R(1) + 52);
        R(5) = gm_u32(R(1) + 56);
        R(4) = gm_u32(R(1) + 60);
        R(3) = gm_u32(R(1) + 64);
        R(0) = gm_u32(R(1) + 68);
        gm_set_u32(R(1) + 32, R(12));
        gm_set_u32(R(1) + 76, R(11));
        gm_set_u32(R(1) + 72, R(11));
        gm_set_u32(R(1) + 80, R(12));
        gm_set_u32(R(1) + 84, R(10));
        gm_set_u32(R(1) + 88, R(9));
        gm_set_u32(R(1) + 92, R(8));
        gm_set_u32(R(1) + 96, R(7));
        gm_set_u32(R(1) + 100, R(6));
        gm_set_u32(R(1) + 104, R(5));
        gm_set_u32(R(1) + 108, R(4));
        gm_set_u32(R(1) + 112, R(3));
        gm_set_u32(R(1) + 116, R(0));
        gm_set_u32(R(1) + 120, R(11));
        gm_set_u32(R(1) + 124, R(11));
        BL(0x801E0620u, OSDisableInterrupts_801B1140);
        NV_R(26, R(3));
        BL(0x801E0628u, OSDisableInterrupts_801B1140);
        R(4) = gm_u8(R(29) + 352);
        R(0) = gm_u8(R(29) + 353);
        R(0) = R(0) - R(4);
        NV_R(27, (uint32_t)(int8_t)R(0));
        CR0(ctx, R(27));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 360);
            R(0) = R(27) + R(0);
            NV_R(27, (uint32_t)(int8_t)R(0));
        }
        BL(0x801E064Cu, hle_OSRestoreInterrupts);
        R(3) = gm_u32(R(29) + 360);
        R(0) = R(3) - 1;
        cr_cmp_u(ctx, 0, R(0), R(27));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 353);
            R(4) = 0;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E0688u, memset_800046B4);
            R(0) = gm_u8(R(29) + 353);
            R(4) = R(1) + 80;
            R(3) = gm_u32(R(29) + 356);
            R(5) = 48;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 48;
            R(3) = R(3) + R(0);
            BL(0x801E06A8u, hle_memcpy);
            R(0) = gm_u8(R(29) + 353);
            R(3) = R(26);
            R(4) = gm_u32(R(29) + 360);
            R(6) = (uint32_t)(int8_t)R(0);
            R(4) = R(4) - 1;
            R(5) = R(6) - R(4);
            R(0) = R(6) + 1;
            R(4) = R(4) - R(6);
            R(4) = ~(R(5) | R(4));
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
            R(0) = R(0) & ~R(4);
            gm_set_u8(R(29) + 353, R(0));
            BL(0x801E06DCu, hle_OSRestoreInterrupts);
        } else {
            R(3) = R(26);
            BL(0x801E0664u, hle_OSRestoreInterrupts);
        }
    }
    R(11) = R(1) + 640;
}

/* 0x801E0700 fn_801E0700 - called by: fn_801E0820 */
static void wpad_e0700(GM_CTX) {
    I2_FN(0x801E0700u);
    NV_R(29, R(3));
    NV_R(28, 0 - 1);
    R(3) = gm_u8(R(3) + 86);
    BL(0x801E072Cu, hle__WUDGetDevAddr);
    NV_R(30, R(3));
    R(3) = R(29);
    R(5) = 16;
    R(4) = D_80343C24;
    BL(0x801E0744u, hle_memcmp__FPCvPCvUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, 0);
        NV_R(31, D_8042AAB0);
        for (;;) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x801E078Cu, hle_fn_801F6350);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    NV_R(28, R(29));
                    break;
                }
            }
            R(0) = gm_u8(R(31) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                if (CR_BIT(ctx, 0)) NV_R(28, R(29));
            }
            NV_R(29, R(29) + 1);
            NV_R(31, R(31) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    } else {
        NV_R(28, 3);
        R(3) = D_8039E330;
        R(3) = gm_u32(D_8039E330_C);
        R(0) = gm_u32(R(3) + 2264);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x801E0770u, hle_btm_remove_acl);
            R(3) = 0 - 1;
            return;
        }
    }
    R(3) = R(28);
    R(4) = R(30);
    BL(0x801E07DCu, hle_fn_801F6350);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(30);
        BL(0x801E07F0u, hle_fn_801F62D0);
    }
    R(3) = D_8042AAB0;
    R(0) = 1;
    gm_set_u8(R(3) + R(28), R(0));
    R(3) = R(28);
}

/* 0x801E0820 fn_801E0820 - called by: fn_801DEB70, rt_wiimote.c */
static void wpad_e0820(GM_CTX) {
    I2_FN(0x801E0820u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, D_80343A68);
    NV_R(27, gm_u8(R(3) + 86));
    NV_R(30, R(3));
    NV_R(28, R(4));
    R(3) = D_80343C24_14;
    R(4) = D_80429814;
    if (!CR_BIT(ctx, 2)) R(4) = D_8042980C;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E0864u, hle_fn_801EA8F0);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0 - 1;
        R(3) = D_8039F340;
        NV_R(30, gm_u8(R(3) + R(27)));
        NV_R(30, (uint32_t)(int8_t)R(30));
        gm_set_u8(R(3) + R(27), R(4));
        cr_cmp_s(ctx, 0, (int32_t)R(30), -1);
        if (CR_BIT(ctx, 2)) {
            R(3) = D_80343C24_54;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801E0CBCu, hle_fn_801EA8F0);
        } else {
            R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
            R(3) = D_8039E330;
            NV_R(29, gm_u32(R(3) + R(0)));
            gm_set_u32(R(29) + 2236, R(4));
            R(12) = gm_u32(R(29) + 2204);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(29) + 2472);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = 0 - 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801E0B2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            } else {
                R(3) = R(30);
                R(4) = 0 - 1;
                ctx->ctr = R(12);
                { ctx->lr = 0x801E0B0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            for (;;) {
                BL(0x801E0BE8u, OSDisableInterrupts_801B1140);
                R(4) = gm_u8(R(29) + 352);
                R(0) = gm_u8(R(29) + 353);
                R(0) = R(0) - R(4);
                NV_R(27, (uint32_t)(int8_t)R(0));
                CR0(ctx, R(27));
                if (CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(29) + 360);
                    R(0) = R(27) + R(0);
                    NV_R(27, (uint32_t)(int8_t)R(0));
                }
                BL(0x801E0C0Cu, hle_OSRestoreInterrupts);
                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                if (!CR_BIT(ctx, 2)) {
                    BL(0x801E0C20u, OSDisableInterrupts_801B1140);
                    R(0) = gm_u8(R(29) + 352);
                    NV_R(27, R(3));
                    R(4) = gm_u32(R(29) + 356);
                    R(3) = R(1) + 112;
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(5) = 48;
                    R(0) = (int32_t)R(0) * 48;
                    R(4) = R(4) + R(0);
                    BL(0x801E0C44u, hle_memcpy);
                    R(3) = R(27);
                    BL(0x801E0C4Cu, hle_OSRestoreInterrupts);
                    R(0) = 1;
                } else {
                    R(0) = 0;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(12) = gm_u32(R(1) + 156);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = 0 - 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801E0B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                BL(0x801E0B50u, OSDisableInterrupts_801B1140);
                NV_R(27, R(3));
                BL(0x801E0B58u, OSDisableInterrupts_801B1140);
                R(4) = gm_u8(R(29) + 352);
                R(0) = gm_u8(R(29) + 353);
                R(0) = R(0) - R(4);
                NV_R(28, (uint32_t)(int8_t)R(0));
                CR0(ctx, R(28));
                if (CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(29) + 360);
                    R(0) = R(28) + R(0);
                    NV_R(28, (uint32_t)(int8_t)R(0));
                }
                BL(0x801E0B7Cu, hle_OSRestoreInterrupts);
                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(29) + 352);
                    R(4) = 0;
                    R(3) = gm_u32(R(29) + 356);
                    R(5) = 48;
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(0) = (int32_t)R(0) * 48;
                    R(3) = R(3) + R(0);
                    BL(0x801E0BB0u, memset_800046B4);
                    R(0) = gm_u8(R(29) + 352);
                    R(3) = R(27);
                    R(4) = gm_u32(R(29) + 360);
                    R(6) = (uint32_t)(int8_t)R(0);
                    R(4) = R(4) - 1;
                    R(5) = R(6) - R(4);
                    R(0) = R(6) + 1;
                    R(4) = R(4) - R(6);
                    R(4) = ~(R(5) | R(4));
                    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                    R(0) = R(0) & ~R(4);
                    gm_set_u8(R(29) + 352, R(0));
                    BL(0x801E0BE4u, hle_OSRestoreInterrupts);
                } else {
                    R(3) = R(27);
                    BL(0x801E0B8Cu, hle_OSRestoreInterrupts);
                }
            }
            R(3) = D_80343C24_3C;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801E0C64u, hle_fn_801EA8F0);
            R(4) = gm_u32(R(29) + 2220);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                R(5) = gm_u32(R(29) + 2228);
                R(3) = R(30);
                BL(0x801E0C7Cu, hle_fn_801E19C0);
            }
            R(3) = R(30);
            BL(0x801E0C84u, fn_801DF570);
            R(3) = D_8042AAB0;
            R(0) = 0;
            gm_set_u8(R(3) + R(30), R(0));
            R(12) = gm_u32(R(29) + 2212);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = 0 - 1;
                ctx->ctr = R(12);
                { ctx->lr = 0x801E0CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    } else {
        R(3) = R(30);
        BL(0x801E0874u, hle_fn_801E0700);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (!CR_BIT(ctx, 0)) {
            R(4) = D_8039F340;
            gm_set_u8(R(4) + R(27), R(3));
            BL(0x801E0890u, fn_801DF570);
            R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
            R(4) = D_8039E330;
            R(3) = R(30);
            NV_R(29, gm_u32(R(4) + R(0)));
            R(4) = D_80343C24_28;
            R(5) = 16;
            BL(0x801E08B0u, hle_memcmp__FPCvPCvUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = D_80343C24;
                R(5) = 16;
                BL(0x801E08D8u, hle_memcmp__FPCvPCvUi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int go1 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    BL(0x801E08E4u, hle_fn_801EFEF0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        R(0) = 3;
                        gm_set_u8(R(29) + 2241, R(0));
                        R(0) = 12;
                        gm_set_u32(R(29) + 2232, R(0));
                    }
                }
                if (go1) {
                    R(0) = 251;
                    gm_set_u8(R(29) + 2241, R(0));
                    R(0) = 0;
                    gm_set_u32(R(29) + 2232, R(0));
                }
            } else {
                R(0) = 0;
                gm_set_u8(R(29) + 2241, R(0));
                gm_set_u32(R(29) + 2232, R(0));
            }
            gm_set_u8(R(29) + 2243, R(27));
            R(10) = 1;
            R(9) = 0;
            gm_set_u32(R(29) + 2264, R(10));
            R(4) = 100;
            R(6) = FN_801DFE00;
            R(8) = 6000;
            gm_set_u32(R(29) + 2236, R(9));
            R(7) = 23;
            R(0) = 6;
            R(3) = R(1) + 20;
            gm_set_u8(R(29) + 2435, R(4));
            R(4) = R(1) + 12;
            R(5) = 4;
            gm_set_u8(R(29) + 2438, R(9));
            gm_set_u8(R(29) + 2445, R(9));
            R(9) = gm_u8(R(29) + 2241);
            gm_set_u8(R(29) + 2448, R(9));
            gm_set_u32(R(1) + 12, R(8));
            gm_set_u16(R(1) + 8, R(10));
            gm_set_u32(R(1) + 16, R(7));
            gm_set_u16(R(1) + 42, R(0));
            gm_set_u32(R(1) + 60, R(6));
            BL(0x801E0974u, hle_memcpy);
            R(3) = R(1) + 24;
            R(4) = R(1) + 8;
            R(5) = 2;
            BL(0x801E0984u, hle_memcpy);
            R(0) = gm_u16(R(1) + 8);
            NV_R(30, R(29) + 2356);
            gm_set_u16(R(1) + 48, R(0));
            R(12) = gm_u32(R(1) + 12);
            R(11) = gm_u32(R(1) + 16);
            R(10) = gm_u32(R(1) + 20);
            R(9) = gm_u32(R(1) + 24);
            R(8) = gm_u32(R(1) + 28);
            R(7) = gm_u32(R(1) + 32);
            R(6) = gm_u32(R(1) + 36);
            R(5) = gm_u32(R(1) + 40);
            R(4) = gm_u32(R(1) + 48);
            R(3) = gm_u32(R(1) + 56);
            R(0) = gm_u32(R(1) + 60);
            gm_set_u32(R(1) + 44, R(30));
            gm_set_u32(R(1) + 52, R(12));
            gm_set_u32(R(1) + 64, R(11));
            gm_set_u32(R(1) + 68, R(10));
            gm_set_u32(R(1) + 72, R(9));
            gm_set_u32(R(1) + 76, R(8));
            gm_set_u32(R(1) + 80, R(7));
            gm_set_u32(R(1) + 84, R(6));
            gm_set_u32(R(1) + 88, R(5));
            gm_set_u32(R(1) + 92, R(30));
            gm_set_u32(R(1) + 96, R(4));
            gm_set_u32(R(1) + 100, R(12));
            gm_set_u32(R(1) + 104, R(3));
            gm_set_u32(R(1) + 108, R(0));
            BL(0x801E09F8u, OSDisableInterrupts_801B1140);
            NV_R(30, R(3));
            BL(0x801E0A00u, OSDisableInterrupts_801B1140);
            R(4) = gm_u8(R(29) + 352);
            R(0) = gm_u8(R(29) + 353);
            R(0) = R(0) - R(4);
            NV_R(31, (uint32_t)(int8_t)R(0));
            CR0(ctx, R(31));
            if (CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(29) + 360);
                R(0) = R(31) + R(0);
                NV_R(31, (uint32_t)(int8_t)R(0));
            }
            BL(0x801E0A24u, hle_OSRestoreInterrupts);
            R(3) = gm_u32(R(29) + 360);
            R(0) = R(3) - 1;
            cr_cmp_u(ctx, 0, R(0), R(31));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(29) + 353);
                R(4) = 0;
                R(3) = gm_u32(R(29) + 356);
                R(5) = 48;
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = (int32_t)R(0) * 48;
                R(3) = R(3) + R(0);
                BL(0x801E0A60u, memset_800046B4);
                R(0) = gm_u8(R(29) + 353);
                R(4) = R(1) + 64;
                R(3) = gm_u32(R(29) + 356);
                R(5) = 48;
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = (int32_t)R(0) * 48;
                R(3) = R(3) + R(0);
                BL(0x801E0A80u, hle_memcpy);
                R(0) = gm_u8(R(29) + 353);
                R(3) = R(30);
                R(4) = gm_u32(R(29) + 360);
                R(6) = (uint32_t)(int8_t)R(0);
                R(4) = R(4) - 1;
                R(5) = R(6) - R(4);
                R(0) = R(6) + 1;
                R(4) = R(4) - R(6);
                R(4) = ~(R(5) | R(4));
                { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                R(0) = R(0) & ~R(4);
                gm_set_u8(R(29) + 353, R(0));
                BL(0x801E0AB4u, hle_OSRestoreInterrupts);
            } else {
                R(3) = R(30);
                BL(0x801E0A3Cu, hle_OSRestoreInterrupts);
            }
            BL(0x801E0AB8u, fn_801BE470);
        }
    }
    R(11) = R(1) + 192;
}

/* 0x801E0CE0 fn_801E0CE0 - called by: fn_801DEB70 */
static void wpad_e0ce0(GM_CTX) {
    I2_FN(0x801E0CE0u);
    R(5) = D_8039F340;
    R(3) = gm_u8(R(5) + R(3));
    cr_cmp_u(ctx, 0, R(3), 0x4u);
    if (CR_BIT(ctx, 0)) {
        BL(0x801E0D04u, hle_fn_801E6BE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(3) = D_80343CC0;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801E0D20u, hle_fn_801EA8F0);
        }
    }
}

/* 0x801E0D30 fn_801E0D30 - called by: fn_801EE230 */
static void wpad_e0d30(GM_CTX) {
    I2_FN(0x801E0D30u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_8039E330;
    NV_R(31, R(5));
    NV_R(29, R(4));
    NV_R(30, gm_u32(R(6) + R(0)));
    BL(0x801E0D64u, OSDisableInterrupts_801B1140);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2164);
            R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 2170);
            R(0) = R(0) - R(4);
            gm_set_u16(R(31) + 0, R(0));
            R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2166);
            R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 2172);
            R(0) = R(0) - R(4);
            gm_set_u16(R(31) + 2, R(0));
            R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2168);
            R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 2174);
            R(0) = R(0) - R(4);
            gm_set_u16(R(31) + 4, R(0));
        } else {
            cr_cmp_u(ctx, 0, R(29), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2190);
                R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 2196);
                R(0) = R(0) - R(4);
                gm_set_u16(R(31) + 0, R(0));
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2192);
                R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 2198);
                R(0) = R(0) - R(4);
                gm_set_u16(R(31) + 2, R(0));
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2194);
                R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 2200);
                R(0) = R(0) - R(4);
                gm_set_u16(R(31) + 4, R(0));
            }
        }
    }
    BL(0x801E0DE8u, hle_OSRestoreInterrupts);
}

/* 0x801E0E10 fn_801E0E10 - called by: fn_801E0E40 */
static void wpad_e0e10(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    R(3) = gm_u32(R(5) + R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(3) + 2243);
        BTA_HhClose_801FF660(ctx, base);
    }
}

/* 0x801E0E40 fn_801E0E40 - called by: fn_800DC6F0[hooked], fn_800DC8E0[hooked], fn_801769B0, gm_d_sys.c */
static void wpad_e0e40(GM_CTX) {
    I2_FN(0x801E0E40u);
    NV_R(31, D_8039E330);
    NV_R(29, rotl32(R(3), 2) & 0xFFFFFFFCu);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(31) + R(29)));
    BL(0x801E0E74u, OSDisableInterrupts_801B1140);
    NV_R(30, gm_u32(R(30) + 2236));
    BL(0x801E0E7Cu, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(30), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = 0;
        BL(0x801E0E90u, hle_fn_801F62D0);
        NV_R(31, gm_u32(R(31) + R(29)));
        BL(0x801E0E98u, OSDisableInterrupts_801B1140);
        NV_R(30, gm_u32(R(31) + 2236));
        BL(0x801E0EA0u, hle_OSRestoreInterrupts);
        cr_cmp_s(ctx, 0, (int32_t)R(30), -1);
        if (!CR_BIT(ctx, 2)) {
            BL(0x801E0EACu, OSDisableInterrupts_801B1140);
            R(0) = gm_u8(R(31) + 2438);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(31) + 2438, R(0));
                BL(0x801E0ECCu, hle_OSRestoreInterrupts);
                R(3) = R(28);
                R(5) = FN_801E0E10;
                R(4) = 0;
                BL(0x801E0EE0u, hle_fn_801E1630);
            } else {
                BL(0x801E0EBCu, hle_OSRestoreInterrupts);
            }
        }
    }
}

/* 0x801E0F00 WPADSetSpeakerVolume - called by: fn_800DBF50[hooked], gm_d_sys.c */
static void wpad_WPADSetSpeakerVolume(GM_CTX) {
    I2_FN(0x801E0F00u);
    NV_R(31, R(3));
    BL(0x801E0F18u, OSDisableInterrupts_801B1140);
    gm_set_u8(D_8042AABE, R(31));
    BL(0x801E0F20u, hle_OSRestoreInterrupts);
}

/* 0x801E0F40 WPADProbe - called by: fn_80109B20, fn_801731F0, fn_801769B0, fn_80178C50, fn_801ED3C0, fn_801EE230, fn_802BCDE0, fn_802BD970, fn_802D6A60, fn_802D6AC0, fn_802D6B40, fn_802D6BB0, gm_nw4r_g3d.c, gm_egg_core.c */
static void wpad_WPADProbe(GM_CTX) {
    I2_FN(0x801E0F40u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    NV_R(30, R(4));
    NV_R(31, gm_u32(R(5) + R(0)));
    BL(0x801E0F6Cu, OSDisableInterrupts_801B1140);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 2241);
        gm_set_u32(R(30) + 0, R(0));
    }
    NV_R(30, gm_u32(R(31) + 2236));
    cr_cmp_s(ctx, 0, (int32_t)R(30), -1);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 2241);
        cr_cmp_u(ctx, 0, R(0), 0xFDu);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 2268);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) NV_R(30, 0 - 2);
        } else {
            NV_R(30, 0 - 1);
        }
    }
    BL(0x801E0FB0u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801E0FD0 fn_801E0FD0 - called by: fn_801EDAF0, fn_801EDF40 */
static void wpad_e0fd0(GM_CTX) {
    I2_FN(0x801E0FD0u);
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    NV_R(29, R(4));
    R(0) = gm_u32(D_8042AAA8);
    NV_R(31, gm_u32(R(5) + R(3)));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_80343CD8;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E1018u, hle_OSReport);
        R(3) = D_80343D0C;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E1028u, hle_OSReport);
    }
    BL(0x801E102Cu, OSDisableInterrupts_801B1140);
    NV_R(30, gm_u32(R(31) + 2216));
    gm_set_u32(R(31) + 2216, R(29));
    BL(0x801E1038u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801E1060 fn_801E1060 - called by: fn_801731F0, fn_80173290, fn_801EDAF0 */
static void wpad_e1060(GM_CTX) {
    I2_FN(0x801E1060u);
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    NV_R(29, R(4));
    R(0) = gm_u32(D_8042AAA8);
    NV_R(31, gm_u32(R(5) + R(3)));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_80343CD8;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E10A8u, hle_OSReport);
        R(3) = D_80343D60;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E10B8u, hle_OSReport);
    }
    BL(0x801E10BCu, OSDisableInterrupts_801B1140);
    NV_R(30, gm_u32(R(31) + 2212));
    gm_set_u32(R(31) + 2212, R(29));
    BL(0x801E10C8u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801E10F0 fn_801E10F0 - called by: fn_80172EA0, fn_801731F0, fn_80173290 */
static void wpad_e10f0(GM_CTX) {
    I2_FN(0x801E10F0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    NV_R(29, R(4));
    NV_R(31, gm_u32(R(5) + R(0)));
    BL(0x801E1120u, OSDisableInterrupts_801B1140);
    NV_R(30, gm_u32(R(31) + 2208));
    gm_set_u32(R(31) + 2208, R(29));
    BL(0x801E112Cu, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801E1150 WPADIsDpdEnabled - called by: fn_801EE230 */
static void wpad_WPADIsDpdEnabled(GM_CTX) {
    I2_FN(0x801E1150u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(31, gm_u32(R(4) + R(0)));
    BL(0x801E1174u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u32(R(31) + 2232));
    BL(0x801E117Cu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801E11A0 fn_801E11A0 - called by: fn_801EE230 */
static void wpad_e11a0(GM_CTX) {
    I2_FN(0x801E11A0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    NV_R(27, R(4));
    NV_R(31, gm_u32(R(5) + R(0)));
    BL(0x801E11CCu, OSDisableInterrupts_801B1140);
    NV_R(29, gm_u32(R(31) + 2268));
    NV_R(30, gm_u32(R(31) + 2236));
    NV_R(28, gm_u32(R(31) + 2232));
    BL(0x801E11DCu, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(30), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(28), R(27));
            if (!CR_BIT(ctx, 2)) {
                R(5) = gm_u8(R(31) + 2446);
                R(4) = R(27);
                R(3) = R(31) + 352;
                R(6) = 0;
                BL(0x801E1220u, hle_fn_801E4C50);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 2;
                } else {
                    BL(0x801E122Cu, OSDisableInterrupts_801B1140);
                    gm_set_u32(R(31) + 2232, R(27));
                    BL(0x801E1234u, hle_OSRestoreInterrupts);
                    R(3) = 0;
                }
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 0 - 2;
        }
    } else {
        R(3) = 0 - 1;
    }
    R(11) = R(1) + 32;
}

/* 0x801E1260 fn_801E1260 - called by: fn_801E12C0 */
static void wpad_e1260(GM_CTX) {
    I2_FN(0x801E1260u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    NV_R(31, gm_u32(R(5) + R(0)));
    R(12) = gm_u32(R(31) + 2440);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        ctx->ctr = R(12);
        { ctx->lr = 0x801E1294u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 0;
    gm_set_u32(R(31) + 2440, R(0));
    gm_set_u8(R(31) + 2444, R(0));
}

/* 0x801E12C0 fn_801E12C0 - called by: fn_8016F5D0, fn_80173920, gm_ead_lib.c */
static void wpad_e12c0(GM_CTX) {
    I2_FN(0x801E12C0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_8039E330;
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(6) + R(0)));
    NV_R(31, R(4));
    NV_R(29, R(5));
    BL(0x801E12F4u, OSDisableInterrupts_801B1140);
    NV_R(27, gm_u32(R(30) + 2268));
    NV_R(26, gm_u32(R(30) + 2236));
    NV_R(25, gm_u8(R(30) + 2444));
    BL(0x801E1304u, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(26), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(26, 0 - 2);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
            if (CR_BIT(ctx, 2)) {
                BL(0x801E1328u, OSDisableInterrupts_801B1140);
                NV_R(27, 1);
                gm_set_u8(R(30) + 2444, R(27));
                gm_set_u32(R(30) + 2440, R(29));
                BL(0x801E1338u, hle_OSRestoreInterrupts);
                gm_set_u16(R(1) + 34, R(27));
                R(0) = 0;
                R(12) = 21;
                R(9) = gm_u32(R(1) + 16);
                gm_set_u8(R(1) + 12, R(0));
                R(11) = FN_801E1260;
                R(8) = gm_u32(R(1) + 20);
                R(10) = gm_u32(R(1) + 12);
                R(7) = gm_u32(R(1) + 24);
                R(6) = gm_u32(R(1) + 28);
                R(5) = gm_u32(R(1) + 32);
                R(4) = gm_u32(R(1) + 36);
                R(3) = gm_u32(R(1) + 40);
                R(0) = gm_u32(R(1) + 44);
                gm_set_u32(R(1) + 8, R(12));
                gm_set_u32(R(1) + 52, R(11));
                gm_set_u32(R(1) + 48, R(31));
                gm_set_u32(R(1) + 56, R(12));
                gm_set_u32(R(1) + 60, R(10));
                gm_set_u32(R(1) + 64, R(9));
                gm_set_u32(R(1) + 68, R(8));
                gm_set_u32(R(1) + 72, R(7));
                gm_set_u32(R(1) + 76, R(6));
                gm_set_u32(R(1) + 80, R(5));
                gm_set_u32(R(1) + 84, R(4));
                gm_set_u32(R(1) + 88, R(3));
                gm_set_u32(R(1) + 92, R(0));
                gm_set_u32(R(1) + 96, R(31));
                gm_set_u32(R(1) + 100, R(11));
                BL(0x801E13B4u, OSDisableInterrupts_801B1140);
                NV_R(31, R(3));
                BL(0x801E13BCu, OSDisableInterrupts_801B1140);
                R(4) = gm_u8(R(30) + 352);
                R(0) = gm_u8(R(30) + 353);
                R(0) = R(0) - R(4);
                NV_R(27, (uint32_t)(int8_t)R(0));
                CR0(ctx, R(27));
                if (CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(30) + 360);
                    R(0) = R(27) + R(0);
                    NV_R(27, (uint32_t)(int8_t)R(0));
                }
                BL(0x801E13E0u, hle_OSRestoreInterrupts);
                R(3) = gm_u32(R(30) + 360);
                R(0) = R(3) - 1;
                cr_cmp_u(ctx, 0, R(0), R(27));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(30) + 353);
                    R(4) = 0;
                    R(3) = gm_u32(R(30) + 356);
                    R(5) = 48;
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(0) = (int32_t)R(0) * 48;
                    R(3) = R(3) + R(0);
                    BL(0x801E1420u, memset_800046B4);
                    R(0) = gm_u8(R(30) + 353);
                    R(4) = R(1) + 56;
                    R(3) = gm_u32(R(30) + 356);
                    R(5) = 48;
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(0) = (int32_t)R(0) * 48;
                    R(3) = R(3) + R(0);
                    BL(0x801E1440u, hle_memcpy);
                    R(0) = gm_u8(R(30) + 353);
                    R(3) = R(31);
                    R(4) = gm_u32(R(30) + 360);
                    R(6) = (uint32_t)(int8_t)R(0);
                    R(4) = R(4) - 1;
                    R(5) = R(6) - R(4);
                    R(0) = R(6) + 1;
                    R(4) = R(4) - R(6);
                    R(4) = ~(R(5) | R(4));
                    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                    R(0) = R(0) & ~R(4);
                    gm_set_u8(R(30) + 353, R(0));
                    BL(0x801E1474u, hle_OSRestoreInterrupts);
                    R(0) = 1;
                } else {
                    R(3) = R(31);
                    BL(0x801E13F8u, hle_OSRestoreInterrupts);
                    R(0) = 0;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    NV_R(26, 0 - 2);
                    BL(0x801E1490u, OSDisableInterrupts_801B1140);
                    R(0) = 0;
                    gm_set_u8(R(30) + 2444, R(0));
                    gm_set_u32(R(30) + 2440, R(0));
                    BL(0x801E14A0u, hle_OSRestoreInterrupts);
                } else {
                    NV_R(26, 0);
                }
            } else {
                NV_R(26, 0 - 2);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = R(29);
            R(3) = R(28);
            R(4) = R(26);
            ctx->ctr = R(12);
            { ctx->lr = 0x801E14C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = R(1) + 144;
    R(3) = R(26);
}

/* 0x801E14E0 WPADControlMotor - called by: fn_80173880, fn_801738F0, fn_801EDAF0, fn_802BC900, fn_802BC910, gm_egg_core.c */
static void wpad_WPADControlMotor(GM_CTX) {
    I2_FN(0x801E14E0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    NV_R(30, R(4));
    NV_R(31, gm_u32(R(5) + R(0)));
    BL(0x801E150Cu, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 2236);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(D_8042AAB8);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (!CR_BIT(ctx, 2)) {
                BL(0x801E1544u, hle_OSRestoreInterrupts);
                return;
            }
            R(0) = gm_u32(R(31) + 2260);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                BL(0x801E1544u, hle_OSRestoreInterrupts);
                return;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 2260);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                BL(0x801E1574u, hle_OSRestoreInterrupts);
                return;
            }
        }
        cr_cmp_u(ctx, 0, R(30), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 2260);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                BL(0x801E1574u, hle_OSRestoreInterrupts);
                return;
            }
        }
        R(4) = (uint32_t)-(int32_t)R(30);
        R(0) = 1;
        R(4) = R(4) |R(30);
        R(4) = rotl32(R(4), 1) & 0x1u;
        gm_set_u32(R(31) + 2260, R(4));
        gm_set_u32(R(31) + 2256, R(0));
        BL(0x801E1594u, hle_OSRestoreInterrupts);
    } else {
        BL(0x801E151Cu, hle_OSRestoreInterrupts);
    }
}

/* 0x801E15B0 WPADEnableMotor - called by: fn_8017BA40 */
static void wpad_WPADEnableMotor(GM_CTX) {
    I2_FN(0x801E15B0u);
    NV_R(31, R(3));
    BL(0x801E15C8u, OSDisableInterrupts_801B1140);
    gm_set_u32(D_8042AAB8, R(31));
    BL(0x801E15D0u, hle_OSRestoreInterrupts);
}

/* 0x801E15F0 WPADIsMotorEnabled - called by: fn_801769B0 */
static void wpad_WPADIsMotorEnabled(GM_CTX) {
    I2_FN(0x801E15F0u);
    BL(0x801E1604u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u32(D_8042AAB8));
    BL(0x801E160Cu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801E1630 fn_801E1630 - called by: fn_801E0E40 */
static void wpad_e1630(GM_CTX) {
    I2_FN(0x801E1630u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_8039E330;
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(6) + R(0)));
    NV_R(26, R(4));
    NV_R(29, R(5));
    BL(0x801E1664u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u32(R(30) + 2236));
    NV_R(27, gm_u32(R(30) + 2268));
    BL(0x801E1670u, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(31), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(26), 4) & 0xF0u;
            gm_set_u8(R(1) + 12, R(0));
            R(0) = 1;
            R(12) = 17;
            gm_set_u16(R(1) + 34, R(0));
            R(11) = gm_u32(R(1) + 12);
            R(10) = gm_u32(R(1) + 16);
            R(9) = gm_u32(R(1) + 20);
            R(8) = gm_u32(R(1) + 24);
            R(7) = gm_u32(R(1) + 28);
            R(6) = gm_u32(R(1) + 32);
            R(5) = gm_u32(R(1) + 36);
            R(4) = gm_u32(R(1) + 40);
            R(3) = gm_u32(R(1) + 44);
            R(0) = gm_u32(R(1) + 48);
            gm_set_u32(R(1) + 8, R(12));
            gm_set_u32(R(1) + 52, R(29));
            gm_set_u32(R(1) + 56, R(12));
            gm_set_u32(R(1) + 60, R(11));
            gm_set_u32(R(1) + 64, R(10));
            gm_set_u32(R(1) + 68, R(9));
            gm_set_u32(R(1) + 72, R(8));
            gm_set_u32(R(1) + 76, R(7));
            gm_set_u32(R(1) + 80, R(6));
            gm_set_u32(R(1) + 84, R(5));
            gm_set_u32(R(1) + 88, R(4));
            gm_set_u32(R(1) + 92, R(3));
            gm_set_u32(R(1) + 96, R(0));
            gm_set_u32(R(1) + 100, R(29));
            BL(0x801E1700u, OSDisableInterrupts_801B1140);
            NV_R(31, R(3));
            BL(0x801E1708u, OSDisableInterrupts_801B1140);
            R(4) = gm_u8(R(30) + 352);
            R(0) = gm_u8(R(30) + 353);
            R(0) = R(0) - R(4);
            NV_R(27, (uint32_t)(int8_t)R(0));
            CR0(ctx, R(27));
            if (CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(30) + 360);
                R(0) = R(27) + R(0);
                NV_R(27, (uint32_t)(int8_t)R(0));
            }
            BL(0x801E172Cu, hle_OSRestoreInterrupts);
            R(3) = gm_u32(R(30) + 360);
            R(0) = R(3) - 1;
            cr_cmp_u(ctx, 0, R(0), R(27));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(30) + 353);
                R(4) = 0;
                R(3) = gm_u32(R(30) + 356);
                R(5) = 48;
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = (int32_t)R(0) * 48;
                R(3) = R(3) + R(0);
                BL(0x801E176Cu, memset_800046B4);
                R(0) = gm_u8(R(30) + 353);
                R(4) = R(1) + 56;
                R(3) = gm_u32(R(30) + 356);
                R(5) = 48;
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = (int32_t)R(0) * 48;
                R(3) = R(3) + R(0);
                BL(0x801E178Cu, hle_memcpy);
                R(0) = gm_u8(R(30) + 353);
                R(3) = R(31);
                R(4) = gm_u32(R(30) + 360);
                R(6) = (uint32_t)(int8_t)R(0);
                R(4) = R(4) - 1;
                R(5) = R(6) - R(4);
                R(0) = R(6) + 1;
                R(4) = R(4) - R(6);
                R(4) = ~(R(5) | R(4));
                { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                R(0) = R(0) & ~R(4);
                gm_set_u8(R(30) + 353, R(0));
                BL(0x801E17C0u, hle_OSRestoreInterrupts);
                R(4) = 1;
            } else {
                R(3) = R(31);
                BL(0x801E1744u, hle_OSRestoreInterrupts);
                R(4) = 0;
            }
            R(3) = (uint32_t)-(int32_t)R(4);
            R(0) = 0 - 2;
            R(3) = R(3) |R(4);
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (uint32_t)(v_ >> 31); }
            NV_R(31, R(0) & ~R(3));
        } else {
            NV_R(31, 0 - 2);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = R(29);
            R(3) = R(28);
            R(4) = R(31);
            ctx->ctr = R(12);
            { ctx->lr = 0x801E17FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = R(1) + 128;
    R(3) = R(31);
}

/* 0x801E1820 WPADSaveConfig - called by: fn_801769B0 */
static void wpad_WPADSaveConfig(GM_CTX) {
    I2_FN(0x801E1820u);
    NV_R(29, R(3));
    BL(0x801E1840u, SCCheckStatus_801DB8E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x801E1854u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(D_8042AAB8);
        NV_R(30, gm_u8(D_8042AAB7));
        R(0) = (uint32_t)-(int32_t)R(4);
        R(0) = R(0) |R(4);
        NV_R(31, rotl32(R(0), 1) & 0x1u);
        BL(0x801E186Cu, hle_OSRestoreInterrupts);
        R(3) = R(30);
        BL(0x801E1874u, fn_801DD6D0);
        NV_R(30, R(3) & 0x1u);
        R(3) = R(31);
        BL(0x801E1880u, fn_801DD600);
        NV_R(30, R(30) &R(3));
        CR0(ctx, R(30));
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(29);
                R(3) = 2;
                ctx->ctr = R(12);
                { ctx->lr = 0x801E18ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(3) = R(29);
            BL(0x801E1890u, fn_801DCC70);
        }
        R(3) = R(30);
    } else {
        R(3) = 0;
    }
}

/* 0x801E18D0 fn_801E18D0 - called by: fn_801EE230 */
static void wpad_e18d0(GM_CTX) {
    I2_FN(0x801E18D0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    NV_R(29, R(4));
    NV_R(31, gm_u32(R(5) + R(0)));
    BL(0x801E1900u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(31) + 2248);
    NV_R(30, R(3));
    R(3) = gm_u32(R(31) + 2232);
    R(0) = cntlzw(R(0));
    R(4) = rotl32(R(0), 27) & 0xFFu;
    R(0) = R(3) - 3;
    R(3) = (int32_t)R(4) * 96;
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    R(3) = R(31) + R(3);
    R(4) = R(3) + 160;
    if (CR_BIT(ctx, 1)) {
        R(5) = 42;
    } else {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = JUMPTABLE_80343DB0;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x801E1944u: {
            R(5) = 50;
            break;
        }
        case 0x801E194Cu: {
            R(5) = 54;
            break;
        }
        case 0x801E1954u: {
            R(5) = 46;
            break;
        }
        case 0x801E195Cu: {
            R(5) = 52;
            break;
        }
        case 0x801E1964u: {
            R(5) = 74;
            break;
        }
        case 0x801E196Cu: {
            R(5) = 90;
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(0) = gm_u8(R(4) + 41);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) R(5) = 42;
    R(3) = R(29);
    BL(0x801E1990u, hle_memcpy);
    R(3) = R(30);
    BL(0x801E1998u, hle_OSRestoreInterrupts);
}

/* 0x801E19C0 fn_801E19C0 - called by: fn_801E0820 */
static void wpad_e19c0(GM_CTX) {
    I2_FN(0x801E19C0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_8039E330;
    NV_R(31, R(4));
    NV_R(28, gm_u32(R(6) + R(0)));
    NV_R(26, R(5));
    BL(0x801E19F0u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(28) + 2236);
    NV_R(27, R(3));
    NV_R(30, 0 - 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    if (CR_BIT(ctx, 2)) NV_R(30, 0 - 1);
    R(3) = gm_u32(R(28) + 2232);
    R(0) = R(3) - 3;
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    if (CR_BIT(ctx, 1)) {
        NV_R(29, 42);
    } else {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = JUMPTABLE_80343DE4;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x801E1A30u: {
            NV_R(29, 50);
            break;
        }
        case 0x801E1A38u: {
            NV_R(29, 54);
            break;
        }
        case 0x801E1A40u: {
            NV_R(29, 46);
            break;
        }
        case 0x801E1A48u: {
            NV_R(29, 52);
            break;
        }
        case 0x801E1A50u: {
            NV_R(29, 74);
            break;
        }
        case 0x801E1A58u: {
            NV_R(29, 90);
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = (int32_t)R(29) * (int32_t)R(26);
        R(3) = R(31);
        R(4) = 0;
        BL(0x801E1A7Cu, memset_800046B4);
        cr_cmp_u(ctx, 0, R(26), 0x0u);
        R(3) = R(26);
        R(4) = 0;
        if (CR_BIT(ctx, 1)) {
            R(0) = rotl32(R(26), 29) & 0x1FFFFFFFu;
            CR0(ctx, R(0));
            ctx->ctr = R(0);
            int go1 = 0;
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                for (;;) {
                    R(0) = (int32_t)R(4) * (int32_t)R(29);
                    R(4) = R(4) + 1;
                    R(3) = R(31) + R(0);
                    R(0) = (int32_t)R(4) * (int32_t)R(29);
                    gm_set_u8(R(3) + 41, R(30));
                    R(4) = R(4) + 1;
                    R(3) = R(31) + R(0);
                    R(0) = (int32_t)R(4) * (int32_t)R(29);
                    gm_set_u8(R(3) + 41, R(30));
                    R(4) = R(4) + 1;
                    R(3) = R(31) + R(0);
                    R(0) = (int32_t)R(4) * (int32_t)R(29);
                    gm_set_u8(R(3) + 41, R(30));
                    R(4) = R(4) + 1;
                    R(3) = R(31) + R(0);
                    R(0) = (int32_t)R(4) * (int32_t)R(29);
                    R(4) = R(4) + 1;
                    gm_set_u8(R(3) + 41, R(30));
                    R(3) = R(31) + R(0);
                    R(0) = (int32_t)R(4) * (int32_t)R(29);
                    gm_set_u8(R(3) + 41, R(30));
                    R(4) = R(4) + 1;
                    R(3) = R(31) + R(0);
                    R(0) = (int32_t)R(4) * (int32_t)R(29);
                    gm_set_u8(R(3) + 41, R(30));
                    R(4) = R(4) + 1;
                    R(3) = R(31) + R(0);
                    R(0) = (int32_t)R(4) * (int32_t)R(29);
                    gm_set_u8(R(3) + 41, R(30));
                    R(4) = R(4) + 1;
                    R(3) = R(31) + R(0);
                    gm_set_u8(R(3) + 41, R(30));
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
                R(3) = R(26) & 0x7u;
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) go1 = 1;
            }
            if (go1) {
                ctx->ctr = R(3);
                for (;;) {
                    R(0) = (int32_t)R(4) * (int32_t)R(29);
                    R(4) = R(4) + 1;
                    R(3) = R(31) + R(0);
                    gm_set_u8(R(3) + 41, R(30));
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
        R(0) = 0 - 1;
        gm_set_u32(R(28) + 2224, R(0));
        gm_set_u32(R(28) + 2228, R(26));
    }
    gm_set_u32(R(28) + 2220, R(31));
    R(3) = R(27);
    BL(0x801E1B54u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 32;
}

/* 0x801E1B70 fn_801E1B70 - called by: fn_801E6BE0 */
static void wpad_e1b70(GM_CTX) {
    I2_FN(0x801E1B70u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(31, gm_u32(R(4) + R(0)));
    BL(0x801E1B94u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(31) + 2248);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0xFFu;
    R(0) = (int32_t)R(0) * 96;
    R(6) = R(31) + R(0);
    R(4) = gm_u16(R(6) + 160);
    R(0) = R(4) & 0x3u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0xFFFFFFFDu;
        gm_set_u16(R(6) + 160, R(0));
    }
    R(4) = gm_u16(R(6) + 160);
    R(0) = R(4) & 0xCu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0xFFFFFFFBu;
        gm_set_u16(R(6) + 160, R(0));
    }
    R(4) = gm_u32(R(31) + 2232);
    R(0) = R(4) - 6;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    int go1 = 0;
    if (!CR_BIT(ctx, 1)) {
        go1 = 1;
    } else {
        cr_cmp_u(ctx, 0, R(4), 0xBu);
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            cr_cmp_u(ctx, 0, R(4), 0xFu);
            if (CR_BIT(ctx, 2)) go1 = 1;
        }
    }
    if (go1) {
        R(5) = gm_u16(R(6) + 202);
        R(4) = R(5) & 0x8002u;
        CR0(ctx, R(4));
        R(0) = R(4) + 0x0u;
        cr_cmp_u(ctx, 0, R(0), 0x8002u);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(5) & 0x7FFFu;
            gm_set_u16(R(6) + 202, R(0));
        }
        R(4) = gm_u16(R(6) + 202);
        R(0) = R(4) & 0x4001u;
        CR0(ctx, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 16385);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(4) & 0xFFFFBFFFu;
            gm_set_u16(R(6) + 202, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 2232);
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u16(R(6) + 202);
        R(4) = R(5) & 0x8002u;
        CR0(ctx, R(4));
        R(0) = R(4) + 0x0u;
        cr_cmp_u(ctx, 0, R(0), 0x8002u);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(5) & 0x7FFFu;
            gm_set_u16(R(6) + 202, R(0));
        }
        R(4) = gm_u16(R(6) + 202);
        R(0) = R(4) & 0x4001u;
        CR0(ctx, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 16385);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(4) & 0xFFFFBFFFu;
            gm_set_u16(R(6) + 202, R(0));
        }
    }
    BL(0x801E1C70u, hle_OSRestoreInterrupts);
}

/* 0x801E1C90 fn_801E1C90 - called by: fn_801E6BE0 */
static void wpad_e1c90(GM_CTX) {
    I2_FN(0x801E1C90u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(4) + R(0)));
    BL(0x801E1CC0u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(31) + 2248);
    NV_R(30, R(3));
    R(3) = gm_u32(R(31) + 2232);
    R(0) = cntlzw(R(0));
    R(4) = rotl32(R(0), 27) & 0xFFu;
    R(0) = R(3) - 3;
    R(3) = (int32_t)R(4) * 96;
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    R(3) = R(31) + R(3);
    R(4) = R(3) + 160;
    if (CR_BIT(ctx, 1)) {
        R(5) = 42;
    } else {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = JUMPTABLE_80343E18;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x801E1D04u: {
            R(5) = 50;
            break;
        }
        case 0x801E1D0Cu: {
            R(5) = 54;
            break;
        }
        case 0x801E1D14u: {
            R(5) = 46;
            break;
        }
        case 0x801E1D1Cu: {
            R(5) = 52;
            break;
        }
        case 0x801E1D24u: {
            R(5) = 74;
            break;
        }
        case 0x801E1D2Cu: {
            R(5) = 90;
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(0) = gm_u32(R(31) + 2220);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 2224);
        R(3) = R(3) + 1;
        gm_set_u32(R(31) + 2224, R(3));
        R(0) = gm_u32(R(31) + 2228);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u32(R(31) + 2224, R(0));
        }
        R(3) = gm_u32(R(31) + 2224);
        R(0) = gm_u8(R(4) + 41);
        R(3) = (int32_t)R(3) * (int32_t)R(5);
        R(6) = gm_u32(R(31) + 2220);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        R(3) = R(6) + R(3);
        if (!CR_BIT(ctx, 2)) R(5) = 42;
        BL(0x801E1D88u, hle_memcpy);
    }
    R(12) = gm_u32(R(31) + 2216);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29);
        ctx->ctr = R(12);
        { ctx->lr = 0x801E1DA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = gm_u16(R(31) + 2436);
    R(3) = R(30);
    R(0) = R(4) + 1;
    gm_set_u16(R(31) + 2436, R(0));
    BL(0x801E1DB4u, hle_OSRestoreInterrupts);
}

/* 0x801E1DD0 fn_801E1DD0 - called by: fn_80172FB0, fn_801730C0, fn_80173510, fn_80173620, fn_80173A30, fn_80178A20 */
static void wpad_e1dd0(GM_CTX) {
    I2_FN(0x801E1DD0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(31, gm_u32(R(4) + R(0)));
    BL(0x801E1DF4u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u32(R(31) + 2108));
    BL(0x801E1DFCu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801E1E20 fn_801E1E20 - called by: fn_80172EA0, fn_80172FB0, fn_801730C0, fn_80173290, fn_80173620, fn_80173F80, fn_80173FB0, fn_80174090, fn_801741B0, fn_80270370, gm_nw4r_g3d.c */
static void wpad_e1e20(GM_CTX) {
    I2_FN(0x801E1E20u);
    R(9) = gm_u32(F_7_46261eM41);
    R(8) = gm_u16(D_8042E2E4);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_8039E330;
    R(7) = gm_u8(D_8042E2E6);
    gm_set_u32(R(1) + 44, R(9));
    NV_R(27, R(3));
    NV_R(31, gm_u32(R(6) + R(0)));
    NV_R(25, R(4));
    gm_set_u16(R(1) + 48, R(8));
    NV_R(28, R(5));
    gm_set_u8(R(1) + 50, R(7));
    BL(0x801E1E6Cu, OSDisableInterrupts_801B1140);
    NV_R(29, gm_u32(R(31) + 2108));
    NV_R(26, gm_u32(R(31) + 2236));
    NV_R(30, gm_u32(R(31) + 2268));
    BL(0x801E1E7Cu, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(26), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(25), 0x1u);
                int go1 = 0;
                if (CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    cr_cmp_u(ctx, 0, R(25), 0x5u);
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(25), 0x2u);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 1;
                            gm_set_u16(R(1) + 274, R(0));
                            R(0) = 4;
                            R(12) = 25;
                            gm_set_u8(R(1) + 252, R(0));
                            R(10) = gm_u32(R(1) + 256);
                            R(11) = gm_u32(R(1) + 252);
                            R(9) = gm_u32(R(1) + 260);
                            R(8) = gm_u32(R(1) + 264);
                            R(7) = gm_u32(R(1) + 268);
                            R(6) = gm_u32(R(1) + 272);
                            R(5) = gm_u32(R(1) + 276);
                            R(4) = gm_u32(R(1) + 280);
                            R(3) = gm_u32(R(1) + 284);
                            R(0) = gm_u32(R(1) + 288);
                            gm_set_u32(R(1) + 248, R(12));
                            gm_set_u32(R(1) + 292, R(28));
                            gm_set_u32(R(1) + 296, R(12));
                            gm_set_u32(R(1) + 300, R(11));
                            gm_set_u32(R(1) + 304, R(10));
                            gm_set_u32(R(1) + 308, R(9));
                            gm_set_u32(R(1) + 312, R(8));
                            gm_set_u32(R(1) + 316, R(7));
                            gm_set_u32(R(1) + 320, R(6));
                            gm_set_u32(R(1) + 324, R(5));
                            gm_set_u32(R(1) + 328, R(4));
                            gm_set_u32(R(1) + 332, R(3));
                            gm_set_u32(R(1) + 336, R(0));
                            gm_set_u32(R(1) + 340, R(28));
                            BL(0x801E3018u, OSDisableInterrupts_801B1140);
                            NV_R(30, R(3));
                            BL(0x801E3020u, OSDisableInterrupts_801B1140);
                            R(4) = gm_u8(R(31) + 352);
                            R(0) = gm_u8(R(31) + 353);
                            R(0) = R(0) - R(4);
                            NV_R(29, (uint32_t)(int8_t)R(0));
                            CR0(ctx, R(29));
                            if (CR_BIT(ctx, 0)) {
                                R(0) = gm_u32(R(31) + 360);
                                R(0) = R(29) + R(0);
                                NV_R(29, (uint32_t)(int8_t)R(0));
                            }
                            BL(0x801E3044u, hle_OSRestoreInterrupts);
                            R(3) = gm_u32(R(31) + 360);
                            R(0) = R(3) - 1;
                            cr_cmp_u(ctx, 0, R(0), R(29));
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u8(R(31) + 353);
                                R(4) = 0;
                                R(3) = gm_u32(R(31) + 356);
                                R(5) = 48;
                                R(0) = (uint32_t)(int8_t)R(0);
                                R(0) = (int32_t)R(0) * 48;
                                R(3) = R(3) + R(0);
                                BL(0x801E3084u, memset_800046B4);
                                R(0) = gm_u8(R(31) + 353);
                                R(4) = R(1) + 296;
                                R(3) = gm_u32(R(31) + 356);
                                R(5) = 48;
                                R(0) = (uint32_t)(int8_t)R(0);
                                R(0) = (int32_t)R(0) * 48;
                                R(3) = R(3) + R(0);
                                BL(0x801E30A4u, hle_memcpy);
                                R(0) = gm_u8(R(31) + 353);
                                R(3) = R(30);
                                R(4) = gm_u32(R(31) + 360);
                                R(6) = (uint32_t)(int8_t)R(0);
                                R(4) = R(4) - 1;
                                R(5) = R(6) - R(4);
                                R(0) = R(6) + 1;
                                R(4) = R(4) - R(6);
                                R(4) = ~(R(5) | R(4));
                                { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                                R(0) = R(0) & ~R(4);
                                gm_set_u8(R(31) + 353, R(0));
                                BL(0x801E30D8u, hle_OSRestoreInterrupts);
                                R(0) = 1;
                            } else {
                                R(3) = R(30);
                                BL(0x801E305Cu, hle_OSRestoreInterrupts);
                                R(0) = 0;
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 0;
                                R(11) = R(1) + 1536;
                                return;
                            }
                            NV_R(26, 0 - 2);
                        } else {
                            cr_cmp_u(ctx, 0, R(25), 0x3u);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 1;
                                gm_set_u16(R(1) + 178, R(0));
                                R(0) = 0;
                                R(12) = 25;
                                gm_set_u8(R(1) + 156, R(0));
                                R(10) = gm_u32(R(1) + 160);
                                R(11) = gm_u32(R(1) + 156);
                                R(9) = gm_u32(R(1) + 164);
                                R(8) = gm_u32(R(1) + 168);
                                R(7) = gm_u32(R(1) + 172);
                                R(6) = gm_u32(R(1) + 176);
                                R(5) = gm_u32(R(1) + 180);
                                R(4) = gm_u32(R(1) + 184);
                                R(3) = gm_u32(R(1) + 188);
                                R(0) = gm_u32(R(1) + 192);
                                gm_set_u32(R(1) + 152, R(12));
                                gm_set_u32(R(1) + 196, R(28));
                                gm_set_u32(R(1) + 200, R(12));
                                gm_set_u32(R(1) + 204, R(11));
                                gm_set_u32(R(1) + 208, R(10));
                                gm_set_u32(R(1) + 212, R(9));
                                gm_set_u32(R(1) + 216, R(8));
                                gm_set_u32(R(1) + 220, R(7));
                                gm_set_u32(R(1) + 224, R(6));
                                gm_set_u32(R(1) + 228, R(5));
                                gm_set_u32(R(1) + 232, R(4));
                                gm_set_u32(R(1) + 236, R(3));
                                gm_set_u32(R(1) + 240, R(0));
                                gm_set_u32(R(1) + 244, R(28));
                                BL(0x801E316Cu, OSDisableInterrupts_801B1140);
                                NV_R(30, R(3));
                                BL(0x801E3174u, OSDisableInterrupts_801B1140);
                                R(4) = gm_u8(R(31) + 352);
                                R(0) = gm_u8(R(31) + 353);
                                R(0) = R(0) - R(4);
                                NV_R(29, (uint32_t)(int8_t)R(0));
                                CR0(ctx, R(29));
                                if (CR_BIT(ctx, 0)) {
                                    R(0) = gm_u32(R(31) + 360);
                                    R(0) = R(29) + R(0);
                                    NV_R(29, (uint32_t)(int8_t)R(0));
                                }
                                BL(0x801E3198u, hle_OSRestoreInterrupts);
                                R(3) = gm_u32(R(31) + 360);
                                R(0) = R(3) - 1;
                                cr_cmp_u(ctx, 0, R(0), R(29));
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = gm_u8(R(31) + 353);
                                    R(4) = 0;
                                    R(3) = gm_u32(R(31) + 356);
                                    R(5) = 48;
                                    R(0) = (uint32_t)(int8_t)R(0);
                                    R(0) = (int32_t)R(0) * 48;
                                    R(3) = R(3) + R(0);
                                    BL(0x801E31D8u, memset_800046B4);
                                    R(0) = gm_u8(R(31) + 353);
                                    R(4) = R(1) + 200;
                                    R(3) = gm_u32(R(31) + 356);
                                    R(5) = 48;
                                    R(0) = (uint32_t)(int8_t)R(0);
                                    R(0) = (int32_t)R(0) * 48;
                                    R(3) = R(3) + R(0);
                                    BL(0x801E31F8u, hle_memcpy);
                                    R(0) = gm_u8(R(31) + 353);
                                    R(3) = R(30);
                                    R(4) = gm_u32(R(31) + 360);
                                    R(6) = (uint32_t)(int8_t)R(0);
                                    R(4) = R(4) - 1;
                                    R(5) = R(6) - R(4);
                                    R(0) = R(6) + 1;
                                    R(4) = R(4) - R(6);
                                    R(4) = ~(R(5) | R(4));
                                    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                                    R(0) = R(0) & ~R(4);
                                    gm_set_u8(R(31) + 353, R(0));
                                    BL(0x801E322Cu, hle_OSRestoreInterrupts);
                                    R(0) = 1;
                                } else {
                                    R(3) = R(30);
                                    BL(0x801E31B0u, hle_OSRestoreInterrupts);
                                    R(0) = 0;
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    R(3) = 0;
                                    R(11) = R(1) + 1536;
                                    return;
                                }
                                NV_R(26, 0 - 2);
                            } else {
                                cr_cmp_u(ctx, 0, R(25), 0x4u);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = 0x4A20000u;
                                    R(7) = 1;
                                    R(5) = R(3) + 8;
                                    R(6) = 22;
                                    R(0) = 21;
                                    gm_set_u32(R(1) + 20, R(5));
                                    R(3) = R(1) + 108;
                                    R(4) = R(1) + 20;
                                    gm_set_u8(R(1) + 9, R(7));
                                    R(5) = 4;
                                    gm_set_u8(R(1) + 8, R(7));
                                    gm_set_u32(R(1) + 104, R(6));
                                    gm_set_u16(R(1) + 130, R(0));
                                    gm_set_u32(R(1) + 148, R(28));
                                    BL(0x801E3284u, hle_memcpy);
                                    R(3) = R(1) + 112;
                                    R(4) = R(1) + 8;
                                    R(5) = 1;
                                    BL(0x801E3294u, hle_memcpy);
                                    R(3) = R(1) + 113;
                                    R(4) = R(1) + 9;
                                    R(5) = 1;
                                    BL(0x801E32A4u, hle_memcpy);
                                    NV_R(29, gm_u32(R(1) + 104));
                                    R(12) = gm_u32(R(1) + 108);
                                    R(11) = gm_u32(R(1) + 112);
                                    R(10) = gm_u32(R(1) + 116);
                                    R(9) = gm_u32(R(1) + 120);
                                    R(8) = gm_u32(R(1) + 124);
                                    R(7) = gm_u32(R(1) + 128);
                                    R(6) = gm_u32(R(1) + 132);
                                    R(5) = gm_u32(R(1) + 136);
                                    R(4) = gm_u32(R(1) + 140);
                                    R(3) = gm_u32(R(1) + 144);
                                    R(0) = gm_u32(R(1) + 148);
                                    gm_set_u32(R(1) + 56, R(29));
                                    gm_set_u32(R(1) + 60, R(12));
                                    gm_set_u32(R(1) + 64, R(11));
                                    gm_set_u32(R(1) + 68, R(10));
                                    gm_set_u32(R(1) + 72, R(9));
                                    gm_set_u32(R(1) + 76, R(8));
                                    gm_set_u32(R(1) + 80, R(7));
                                    gm_set_u32(R(1) + 84, R(6));
                                    gm_set_u32(R(1) + 88, R(5));
                                    gm_set_u32(R(1) + 92, R(4));
                                    gm_set_u32(R(1) + 96, R(3));
                                    gm_set_u32(R(1) + 100, R(0));
                                    BL(0x801E3308u, OSDisableInterrupts_801B1140);
                                    NV_R(30, R(3));
                                    BL(0x801E3310u, OSDisableInterrupts_801B1140);
                                    R(4) = gm_u8(R(31) + 352);
                                    R(0) = gm_u8(R(31) + 353);
                                    R(0) = R(0) - R(4);
                                    NV_R(29, (uint32_t)(int8_t)R(0));
                                    CR0(ctx, R(29));
                                    if (CR_BIT(ctx, 0)) {
                                        R(0) = gm_u32(R(31) + 360);
                                        R(0) = R(29) + R(0);
                                        NV_R(29, (uint32_t)(int8_t)R(0));
                                    }
                                    BL(0x801E3334u, hle_OSRestoreInterrupts);
                                    R(3) = gm_u32(R(31) + 360);
                                    R(0) = R(3) - 1;
                                    cr_cmp_u(ctx, 0, R(0), R(29));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(0) = gm_u8(R(31) + 353);
                                        R(4) = 0;
                                        R(3) = gm_u32(R(31) + 356);
                                        R(5) = 48;
                                        R(0) = (uint32_t)(int8_t)R(0);
                                        R(0) = (int32_t)R(0) * 48;
                                        R(3) = R(3) + R(0);
                                        BL(0x801E3374u, memset_800046B4);
                                        R(0) = gm_u8(R(31) + 353);
                                        R(4) = R(1) + 56;
                                        R(3) = gm_u32(R(31) + 356);
                                        R(5) = 48;
                                        R(0) = (uint32_t)(int8_t)R(0);
                                        R(0) = (int32_t)R(0) * 48;
                                        R(3) = R(3) + R(0);
                                        BL(0x801E3394u, hle_memcpy);
                                        R(0) = gm_u8(R(31) + 353);
                                        R(3) = R(30);
                                        R(4) = gm_u32(R(31) + 360);
                                        R(6) = (uint32_t)(int8_t)R(0);
                                        R(4) = R(4) - 1;
                                        R(5) = R(6) - R(4);
                                        R(0) = R(6) + 1;
                                        R(4) = R(4) - R(6);
                                        R(4) = ~(R(5) | R(4));
                                        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                                        R(0) = R(0) & ~R(4);
                                        gm_set_u8(R(31) + 353, R(0));
                                        BL(0x801E33C8u, hle_OSRestoreInterrupts);
                                        R(0) = 1;
                                    } else {
                                        R(3) = R(30);
                                        BL(0x801E334Cu, hle_OSRestoreInterrupts);
                                        R(0) = 0;
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = 0;
                                        R(11) = R(1) + 1536;
                                        return;
                                    }
                                    NV_R(26, 0 - 2);
                                }
                            }
                        }
                    }
                }
                if (go1) {
                    BL(0x801E25E0u, OSDisableInterrupts_801B1140);
                    NV_R(29, R(3));
                    BL(0x801E25E8u, OSDisableInterrupts_801B1140);
                    R(4) = gm_u8(R(31) + 352);
                    R(0) = gm_u8(R(31) + 353);
                    R(0) = R(0) - R(4);
                    NV_R(30, (uint32_t)(int8_t)R(0));
                    CR0(ctx, R(30));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u32(R(31) + 360);
                        R(0) = R(30) + R(0);
                        NV_R(30, (uint32_t)(int8_t)R(0));
                    }
                    BL(0x801E260Cu, hle_OSRestoreInterrupts);
                    R(3) = gm_u32(R(31) + 360);
                    R(4) = R(30) + 7;
                    R(0) = R(3) - 1;
                    cr_cmp_u(ctx, 0, R(4), R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = 1;
                        gm_set_u16(R(1) + 946, R(0));
                        R(0) = 4;
                        NV_R(27, 20);
                        gm_set_u8(R(1) + 924, R(0));
                        R(12) = 0;
                        R(10) = gm_u32(R(1) + 928);
                        R(11) = gm_u32(R(1) + 924);
                        R(9) = gm_u32(R(1) + 932);
                        R(8) = gm_u32(R(1) + 936);
                        R(7) = gm_u32(R(1) + 940);
                        R(6) = gm_u32(R(1) + 944);
                        R(5) = gm_u32(R(1) + 948);
                        R(4) = gm_u32(R(1) + 952);
                        R(3) = gm_u32(R(1) + 956);
                        R(0) = gm_u32(R(1) + 960);
                        gm_set_u32(R(1) + 920, R(27));
                        gm_set_u32(R(1) + 964, R(12));
                        gm_set_u32(R(1) + 968, R(27));
                        gm_set_u32(R(1) + 972, R(11));
                        gm_set_u32(R(1) + 976, R(10));
                        gm_set_u32(R(1) + 980, R(9));
                        gm_set_u32(R(1) + 984, R(8));
                        gm_set_u32(R(1) + 988, R(7));
                        gm_set_u32(R(1) + 992, R(6));
                        gm_set_u32(R(1) + 996, R(5));
                        gm_set_u32(R(1) + 1000, R(4));
                        gm_set_u32(R(1) + 1004, R(3));
                        gm_set_u32(R(1) + 1008, R(0));
                        gm_set_u32(R(1) + 1012, R(12));
                        BL(0x801E269Cu, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E26A4u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E26C8u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2704u, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 968;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2724u, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2758u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E26E0u, hle_OSRestoreInterrupts);
                        }
                        R(0) = 1;
                        gm_set_u16(R(1) + 850, R(0));
                        R(0) = 4;
                        NV_R(27, 25);
                        gm_set_u8(R(1) + 828, R(0));
                        R(12) = 0;
                        R(10) = gm_u32(R(1) + 832);
                        R(11) = gm_u32(R(1) + 828);
                        R(9) = gm_u32(R(1) + 836);
                        R(8) = gm_u32(R(1) + 840);
                        R(7) = gm_u32(R(1) + 844);
                        R(6) = gm_u32(R(1) + 848);
                        R(5) = gm_u32(R(1) + 852);
                        R(4) = gm_u32(R(1) + 856);
                        R(3) = gm_u32(R(1) + 860);
                        R(0) = gm_u32(R(1) + 864);
                        gm_set_u32(R(1) + 824, R(27));
                        gm_set_u32(R(1) + 868, R(12));
                        gm_set_u32(R(1) + 872, R(27));
                        gm_set_u32(R(1) + 876, R(11));
                        gm_set_u32(R(1) + 880, R(10));
                        gm_set_u32(R(1) + 884, R(9));
                        gm_set_u32(R(1) + 888, R(8));
                        gm_set_u32(R(1) + 892, R(7));
                        gm_set_u32(R(1) + 896, R(6));
                        gm_set_u32(R(1) + 900, R(5));
                        gm_set_u32(R(1) + 904, R(4));
                        gm_set_u32(R(1) + 908, R(3));
                        gm_set_u32(R(1) + 912, R(0));
                        gm_set_u32(R(1) + 916, R(12));
                        BL(0x801E27D4u, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E27DCu, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E2800u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E283Cu, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 872;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E285Cu, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2890u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E2818u, hle_OSRestoreInterrupts);
                        }
                        R(3) = 0x4A20000u;
                        R(9) = 1;
                        R(8) = R(3) + 9;
                        R(7) = 22;
                        R(6) = 21;
                        R(0) = 0;
                        gm_set_u8(R(1) + 14, R(9));
                        R(3) = R(1) + 780;
                        R(4) = R(1) + 32;
                        R(5) = 4;
                        gm_set_u32(R(1) + 32, R(8));
                        gm_set_u8(R(1) + 13, R(9));
                        gm_set_u32(R(1) + 776, R(7));
                        gm_set_u16(R(1) + 802, R(6));
                        gm_set_u32(R(1) + 820, R(0));
                        BL(0x801E28D0u, hle_memcpy);
                        R(3) = R(1) + 784;
                        R(4) = R(1) + 13;
                        R(5) = 1;
                        BL(0x801E28E0u, hle_memcpy);
                        R(3) = R(1) + 785;
                        R(4) = R(1) + 14;
                        R(5) = 1;
                        BL(0x801E28F0u, hle_memcpy);
                        NV_R(27, gm_u32(R(1) + 776));
                        R(12) = gm_u32(R(1) + 780);
                        R(11) = gm_u32(R(1) + 784);
                        R(10) = gm_u32(R(1) + 788);
                        R(9) = gm_u32(R(1) + 792);
                        R(8) = gm_u32(R(1) + 796);
                        R(7) = gm_u32(R(1) + 800);
                        R(6) = gm_u32(R(1) + 804);
                        R(5) = gm_u32(R(1) + 808);
                        R(4) = gm_u32(R(1) + 812);
                        R(3) = gm_u32(R(1) + 816);
                        R(0) = gm_u32(R(1) + 820);
                        gm_set_u32(R(1) + 728, R(27));
                        gm_set_u32(R(1) + 732, R(12));
                        gm_set_u32(R(1) + 736, R(11));
                        gm_set_u32(R(1) + 740, R(10));
                        gm_set_u32(R(1) + 744, R(9));
                        gm_set_u32(R(1) + 748, R(8));
                        gm_set_u32(R(1) + 752, R(7));
                        gm_set_u32(R(1) + 756, R(6));
                        gm_set_u32(R(1) + 760, R(5));
                        gm_set_u32(R(1) + 764, R(4));
                        gm_set_u32(R(1) + 768, R(3));
                        gm_set_u32(R(1) + 772, R(0));
                        BL(0x801E2954u, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E295Cu, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E2980u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E29BCu, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 728;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E29DCu, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2A10u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E2998u, hle_OSRestoreInterrupts);
                        }
                        R(3) = 0x4A20000u;
                        R(4) = 128;
                        R(5) = R(3) + 1;
                        R(8) = 1;
                        R(7) = 22;
                        R(6) = 21;
                        R(0) = 0;
                        gm_set_u8(R(1) + 12, R(4));
                        R(3) = R(1) + 684;
                        R(4) = R(1) + 28;
                        gm_set_u32(R(1) + 28, R(5));
                        R(5) = 4;
                        gm_set_u8(R(1) + 11, R(8));
                        gm_set_u32(R(1) + 680, R(7));
                        gm_set_u16(R(1) + 706, R(6));
                        gm_set_u32(R(1) + 724, R(0));
                        BL(0x801E2A54u, hle_memcpy);
                        R(3) = R(1) + 688;
                        R(4) = R(1) + 11;
                        R(5) = 1;
                        BL(0x801E2A64u, hle_memcpy);
                        R(3) = R(1) + 689;
                        R(4) = R(1) + 12;
                        R(5) = 1;
                        BL(0x801E2A74u, hle_memcpy);
                        NV_R(27, gm_u32(R(1) + 680));
                        R(12) = gm_u32(R(1) + 684);
                        R(11) = gm_u32(R(1) + 688);
                        R(10) = gm_u32(R(1) + 692);
                        R(9) = gm_u32(R(1) + 696);
                        R(8) = gm_u32(R(1) + 700);
                        R(7) = gm_u32(R(1) + 704);
                        R(6) = gm_u32(R(1) + 708);
                        R(5) = gm_u32(R(1) + 712);
                        R(4) = gm_u32(R(1) + 716);
                        R(3) = gm_u32(R(1) + 720);
                        R(0) = gm_u32(R(1) + 724);
                        gm_set_u32(R(1) + 632, R(27));
                        gm_set_u32(R(1) + 636, R(12));
                        gm_set_u32(R(1) + 640, R(11));
                        gm_set_u32(R(1) + 644, R(10));
                        gm_set_u32(R(1) + 648, R(9));
                        gm_set_u32(R(1) + 652, R(8));
                        gm_set_u32(R(1) + 656, R(7));
                        gm_set_u32(R(1) + 660, R(6));
                        gm_set_u32(R(1) + 664, R(5));
                        gm_set_u32(R(1) + 668, R(4));
                        gm_set_u32(R(1) + 672, R(3));
                        gm_set_u32(R(1) + 676, R(0));
                        BL(0x801E2AD8u, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E2AE0u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E2B04u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2B40u, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 632;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2B60u, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2B94u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E2B1Cu, hle_OSRestoreInterrupts);
                        }
                        R(4) = gm_u8(D_8042AAB7);
                        R(3) = 0x4A20000u;
                        R(5) = R(3) + 1;
                        R(8) = 7;
                        R(7) = 22;
                        R(6) = 21;
                        R(0) = 0;
                        gm_set_u8(R(1) + 48, R(4));
                        R(3) = R(1) + 540;
                        R(4) = R(1) + 24;
                        gm_set_u32(R(1) + 24, R(5));
                        R(5) = 4;
                        gm_set_u8(R(1) + 10, R(8));
                        gm_set_u32(R(1) + 536, R(7));
                        gm_set_u16(R(1) + 562, R(6));
                        gm_set_u32(R(1) + 580, R(0));
                        BL(0x801E2BD8u, hle_memcpy);
                        R(3) = R(1) + 544;
                        R(4) = R(1) + 10;
                        R(5) = 1;
                        BL(0x801E2BE8u, hle_memcpy);
                        R(3) = R(1) + 545;
                        R(4) = R(1) + 44;
                        R(5) = 7;
                        BL(0x801E2BF8u, hle_memcpy);
                        NV_R(27, gm_u32(R(1) + 536));
                        R(12) = gm_u32(R(1) + 540);
                        R(11) = gm_u32(R(1) + 544);
                        R(10) = gm_u32(R(1) + 548);
                        R(9) = gm_u32(R(1) + 552);
                        R(8) = gm_u32(R(1) + 556);
                        R(7) = gm_u32(R(1) + 560);
                        R(6) = gm_u32(R(1) + 564);
                        R(5) = gm_u32(R(1) + 568);
                        R(4) = gm_u32(R(1) + 572);
                        R(3) = gm_u32(R(1) + 576);
                        R(0) = gm_u32(R(1) + 580);
                        gm_set_u32(R(1) + 584, R(27));
                        gm_set_u32(R(1) + 588, R(12));
                        gm_set_u32(R(1) + 592, R(11));
                        gm_set_u32(R(1) + 596, R(10));
                        gm_set_u32(R(1) + 600, R(9));
                        gm_set_u32(R(1) + 604, R(8));
                        gm_set_u32(R(1) + 608, R(7));
                        gm_set_u32(R(1) + 612, R(6));
                        gm_set_u32(R(1) + 616, R(5));
                        gm_set_u32(R(1) + 620, R(4));
                        gm_set_u32(R(1) + 624, R(3));
                        gm_set_u32(R(1) + 628, R(0));
                        BL(0x801E2C5Cu, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E2C64u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E2C88u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2CC4u, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 584;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2CE4u, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2D18u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E2CA0u, hle_OSRestoreInterrupts);
                        }
                        R(12) = 0;
                        gm_set_u8(R(1) + 444, R(12));
                        R(0) = 1;
                        NV_R(27, 25);
                        gm_set_u16(R(1) + 466, R(0));
                        R(11) = gm_u32(R(1) + 444);
                        R(10) = gm_u32(R(1) + 448);
                        R(9) = gm_u32(R(1) + 452);
                        R(8) = gm_u32(R(1) + 456);
                        R(7) = gm_u32(R(1) + 460);
                        R(6) = gm_u32(R(1) + 464);
                        R(5) = gm_u32(R(1) + 468);
                        R(4) = gm_u32(R(1) + 472);
                        R(3) = gm_u32(R(1) + 476);
                        R(0) = gm_u32(R(1) + 480);
                        gm_set_u32(R(1) + 440, R(27));
                        gm_set_u32(R(1) + 484, R(12));
                        gm_set_u32(R(1) + 488, R(27));
                        gm_set_u32(R(1) + 492, R(11));
                        gm_set_u32(R(1) + 496, R(10));
                        gm_set_u32(R(1) + 500, R(9));
                        gm_set_u32(R(1) + 504, R(8));
                        gm_set_u32(R(1) + 508, R(7));
                        gm_set_u32(R(1) + 512, R(6));
                        gm_set_u32(R(1) + 516, R(5));
                        gm_set_u32(R(1) + 520, R(4));
                        gm_set_u32(R(1) + 524, R(3));
                        gm_set_u32(R(1) + 528, R(0));
                        gm_set_u32(R(1) + 532, R(12));
                        BL(0x801E2D90u, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E2D98u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E2DBCu, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2DF8u, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 488;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2E18u, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2E4Cu, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E2DD4u, hle_OSRestoreInterrupts);
                        }
                        R(11) = 0;
                        gm_set_u8(R(1) + 348, R(11));
                        R(0) = 1;
                        R(12) = 21;
                        gm_set_u16(R(1) + 370, R(0));
                        R(10) = gm_u32(R(1) + 348);
                        R(9) = gm_u32(R(1) + 352);
                        R(8) = gm_u32(R(1) + 356);
                        R(7) = gm_u32(R(1) + 360);
                        R(6) = gm_u32(R(1) + 364);
                        R(5) = gm_u32(R(1) + 368);
                        R(4) = gm_u32(R(1) + 372);
                        R(3) = gm_u32(R(1) + 376);
                        R(0) = gm_u32(R(1) + 380);
                        gm_set_u32(R(1) + 344, R(12));
                        gm_set_u32(R(1) + 388, R(28));
                        gm_set_u32(R(1) + 384, R(11));
                        gm_set_u32(R(1) + 392, R(12));
                        gm_set_u32(R(1) + 396, R(10));
                        gm_set_u32(R(1) + 400, R(9));
                        gm_set_u32(R(1) + 404, R(8));
                        gm_set_u32(R(1) + 408, R(7));
                        gm_set_u32(R(1) + 412, R(6));
                        gm_set_u32(R(1) + 416, R(5));
                        gm_set_u32(R(1) + 420, R(4));
                        gm_set_u32(R(1) + 424, R(3));
                        gm_set_u32(R(1) + 428, R(0));
                        gm_set_u32(R(1) + 432, R(11));
                        gm_set_u32(R(1) + 436, R(28));
                        BL(0x801E2EC4u, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E2ECCu, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E2EF0u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2F2Cu, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 392;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2F4Cu, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2F80u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E2F08u, hle_OSRestoreInterrupts);
                        }
                        R(3) = R(29);
                        BL(0x801E2F88u, hle_OSRestoreInterrupts);
                        R(3) = 0;
                        R(11) = R(1) + 1536;
                        return;
                    }
                    R(3) = R(29);
                    NV_R(26, 0 - 2);
                    BL(0x801E2F9Cu, hle_OSRestoreInterrupts);
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                if (!CR_BIT(ctx, 2)) {
                    BL(0x801E1EB0u, OSDisableInterrupts_801B1140);
                    NV_R(29, R(3));
                    BL(0x801E1EB8u, OSDisableInterrupts_801B1140);
                    R(4) = gm_u8(R(31) + 352);
                    R(0) = gm_u8(R(31) + 353);
                    R(0) = R(0) - R(4);
                    NV_R(30, (uint32_t)(int8_t)R(0));
                    CR0(ctx, R(30));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u32(R(31) + 360);
                        R(0) = R(30) + R(0);
                        NV_R(30, (uint32_t)(int8_t)R(0));
                    }
                    BL(0x801E1EDCu, hle_OSRestoreInterrupts);
                    R(3) = gm_u32(R(31) + 360);
                    R(4) = R(30) + 5;
                    R(0) = R(3) - 1;
                    cr_cmp_u(ctx, 0, R(4), R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = 1;
                        gm_set_u16(R(1) + 1426, R(0));
                        R(0) = 4;
                        NV_R(27, 25);
                        gm_set_u8(R(1) + 1404, R(0));
                        R(12) = 0;
                        R(10) = gm_u32(R(1) + 1408);
                        R(11) = gm_u32(R(1) + 1404);
                        R(9) = gm_u32(R(1) + 1412);
                        R(8) = gm_u32(R(1) + 1416);
                        R(7) = gm_u32(R(1) + 1420);
                        R(6) = gm_u32(R(1) + 1424);
                        R(5) = gm_u32(R(1) + 1428);
                        R(4) = gm_u32(R(1) + 1432);
                        R(3) = gm_u32(R(1) + 1436);
                        R(0) = gm_u32(R(1) + 1440);
                        gm_set_u32(R(1) + 1400, R(27));
                        gm_set_u32(R(1) + 1444, R(12));
                        gm_set_u32(R(1) + 1448, R(27));
                        gm_set_u32(R(1) + 1452, R(11));
                        gm_set_u32(R(1) + 1456, R(10));
                        gm_set_u32(R(1) + 1460, R(9));
                        gm_set_u32(R(1) + 1464, R(8));
                        gm_set_u32(R(1) + 1468, R(7));
                        gm_set_u32(R(1) + 1472, R(6));
                        gm_set_u32(R(1) + 1476, R(5));
                        gm_set_u32(R(1) + 1480, R(4));
                        gm_set_u32(R(1) + 1484, R(3));
                        gm_set_u32(R(1) + 1488, R(0));
                        gm_set_u32(R(1) + 1492, R(12));
                        BL(0x801E1F6Cu, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E1F74u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E1F98u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E1FD4u, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 1448;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E1FF4u, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2028u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E1FB0u, hle_OSRestoreInterrupts);
                        }
                        R(3) = 0x4A20000u;
                        R(9) = 1;
                        R(8) = R(3) + 1;
                        R(7) = 22;
                        R(6) = 21;
                        R(0) = 0;
                        gm_set_u8(R(1) + 18, R(9));
                        R(3) = R(1) + 1356;
                        R(4) = R(1) + 40;
                        R(5) = 4;
                        gm_set_u32(R(1) + 40, R(8));
                        gm_set_u8(R(1) + 17, R(9));
                        gm_set_u32(R(1) + 1352, R(7));
                        gm_set_u16(R(1) + 1378, R(6));
                        gm_set_u32(R(1) + 1396, R(0));
                        BL(0x801E2068u, hle_memcpy);
                        R(3) = R(1) + 1360;
                        R(4) = R(1) + 17;
                        R(5) = 1;
                        BL(0x801E2078u, hle_memcpy);
                        R(3) = R(1) + 1361;
                        R(4) = R(1) + 18;
                        R(5) = 1;
                        BL(0x801E2088u, hle_memcpy);
                        NV_R(27, gm_u32(R(1) + 1352));
                        R(12) = gm_u32(R(1) + 1356);
                        R(11) = gm_u32(R(1) + 1360);
                        R(10) = gm_u32(R(1) + 1364);
                        R(9) = gm_u32(R(1) + 1368);
                        R(8) = gm_u32(R(1) + 1372);
                        R(7) = gm_u32(R(1) + 1376);
                        R(6) = gm_u32(R(1) + 1380);
                        R(5) = gm_u32(R(1) + 1384);
                        R(4) = gm_u32(R(1) + 1388);
                        R(3) = gm_u32(R(1) + 1392);
                        R(0) = gm_u32(R(1) + 1396);
                        gm_set_u32(R(1) + 1304, R(27));
                        gm_set_u32(R(1) + 1308, R(12));
                        gm_set_u32(R(1) + 1312, R(11));
                        gm_set_u32(R(1) + 1316, R(10));
                        gm_set_u32(R(1) + 1320, R(9));
                        gm_set_u32(R(1) + 1324, R(8));
                        gm_set_u32(R(1) + 1328, R(7));
                        gm_set_u32(R(1) + 1332, R(6));
                        gm_set_u32(R(1) + 1336, R(5));
                        gm_set_u32(R(1) + 1340, R(4));
                        gm_set_u32(R(1) + 1344, R(3));
                        gm_set_u32(R(1) + 1348, R(0));
                        BL(0x801E20ECu, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E20F4u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E2118u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2154u, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 1304;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2174u, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E21A8u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E2130u, hle_OSRestoreInterrupts);
                        }
                        R(3) = 0x4A20000u;
                        R(9) = 0;
                        R(8) = R(3) + 9;
                        R(7) = 1;
                        R(6) = 22;
                        R(0) = 21;
                        gm_set_u8(R(1) + 16, R(9));
                        R(3) = R(1) + 1260;
                        R(4) = R(1) + 36;
                        R(5) = 4;
                        gm_set_u32(R(1) + 36, R(8));
                        gm_set_u8(R(1) + 15, R(7));
                        gm_set_u32(R(1) + 1256, R(6));
                        gm_set_u16(R(1) + 1282, R(0));
                        gm_set_u32(R(1) + 1300, R(9));
                        BL(0x801E21E8u, hle_memcpy);
                        R(3) = R(1) + 1264;
                        R(4) = R(1) + 15;
                        R(5) = 1;
                        BL(0x801E21F8u, hle_memcpy);
                        R(3) = R(1) + 1265;
                        R(4) = R(1) + 16;
                        R(5) = 1;
                        BL(0x801E2208u, hle_memcpy);
                        NV_R(27, gm_u32(R(1) + 1256));
                        R(12) = gm_u32(R(1) + 1260);
                        R(11) = gm_u32(R(1) + 1264);
                        R(10) = gm_u32(R(1) + 1268);
                        R(9) = gm_u32(R(1) + 1272);
                        R(8) = gm_u32(R(1) + 1276);
                        R(7) = gm_u32(R(1) + 1280);
                        R(6) = gm_u32(R(1) + 1284);
                        R(5) = gm_u32(R(1) + 1288);
                        R(4) = gm_u32(R(1) + 1292);
                        R(3) = gm_u32(R(1) + 1296);
                        R(0) = gm_u32(R(1) + 1300);
                        gm_set_u32(R(1) + 1208, R(27));
                        gm_set_u32(R(1) + 1212, R(12));
                        gm_set_u32(R(1) + 1216, R(11));
                        gm_set_u32(R(1) + 1220, R(10));
                        gm_set_u32(R(1) + 1224, R(9));
                        gm_set_u32(R(1) + 1228, R(8));
                        gm_set_u32(R(1) + 1232, R(7));
                        gm_set_u32(R(1) + 1236, R(6));
                        gm_set_u32(R(1) + 1240, R(5));
                        gm_set_u32(R(1) + 1244, R(4));
                        gm_set_u32(R(1) + 1248, R(3));
                        gm_set_u32(R(1) + 1252, R(0));
                        BL(0x801E226Cu, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E2274u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E2298u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E22D4u, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 1208;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E22F4u, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2328u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E22B0u, hle_OSRestoreInterrupts);
                        }
                        R(12) = 0;
                        gm_set_u8(R(1) + 1116, R(12));
                        R(0) = 1;
                        NV_R(27, 20);
                        gm_set_u16(R(1) + 1138, R(0));
                        R(11) = gm_u32(R(1) + 1116);
                        R(10) = gm_u32(R(1) + 1120);
                        R(9) = gm_u32(R(1) + 1124);
                        R(8) = gm_u32(R(1) + 1128);
                        R(7) = gm_u32(R(1) + 1132);
                        R(6) = gm_u32(R(1) + 1136);
                        R(5) = gm_u32(R(1) + 1140);
                        R(4) = gm_u32(R(1) + 1144);
                        R(3) = gm_u32(R(1) + 1148);
                        R(0) = gm_u32(R(1) + 1152);
                        gm_set_u32(R(1) + 1112, R(27));
                        gm_set_u32(R(1) + 1156, R(12));
                        gm_set_u32(R(1) + 1160, R(27));
                        gm_set_u32(R(1) + 1164, R(11));
                        gm_set_u32(R(1) + 1168, R(10));
                        gm_set_u32(R(1) + 1172, R(9));
                        gm_set_u32(R(1) + 1176, R(8));
                        gm_set_u32(R(1) + 1180, R(7));
                        gm_set_u32(R(1) + 1184, R(6));
                        gm_set_u32(R(1) + 1188, R(5));
                        gm_set_u32(R(1) + 1192, R(4));
                        gm_set_u32(R(1) + 1196, R(3));
                        gm_set_u32(R(1) + 1200, R(0));
                        gm_set_u32(R(1) + 1204, R(12));
                        BL(0x801E23A0u, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E23A8u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E23CCu, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2408u, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 1160;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E2428u, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E245Cu, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E23E4u, hle_OSRestoreInterrupts);
                        }
                        R(11) = 0;
                        gm_set_u8(R(1) + 1020, R(11));
                        R(0) = 1;
                        R(12) = 21;
                        gm_set_u16(R(1) + 1042, R(0));
                        R(10) = gm_u32(R(1) + 1020);
                        R(9) = gm_u32(R(1) + 1024);
                        R(8) = gm_u32(R(1) + 1028);
                        R(7) = gm_u32(R(1) + 1032);
                        R(6) = gm_u32(R(1) + 1036);
                        R(5) = gm_u32(R(1) + 1040);
                        R(4) = gm_u32(R(1) + 1044);
                        R(3) = gm_u32(R(1) + 1048);
                        R(0) = gm_u32(R(1) + 1052);
                        gm_set_u32(R(1) + 1016, R(12));
                        gm_set_u32(R(1) + 1060, R(28));
                        gm_set_u32(R(1) + 1056, R(11));
                        gm_set_u32(R(1) + 1064, R(12));
                        gm_set_u32(R(1) + 1068, R(10));
                        gm_set_u32(R(1) + 1072, R(9));
                        gm_set_u32(R(1) + 1076, R(8));
                        gm_set_u32(R(1) + 1080, R(7));
                        gm_set_u32(R(1) + 1084, R(6));
                        gm_set_u32(R(1) + 1088, R(5));
                        gm_set_u32(R(1) + 1092, R(4));
                        gm_set_u32(R(1) + 1096, R(3));
                        gm_set_u32(R(1) + 1100, R(0));
                        gm_set_u32(R(1) + 1104, R(11));
                        gm_set_u32(R(1) + 1108, R(28));
                        BL(0x801E24D4u, OSDisableInterrupts_801B1140);
                        NV_R(30, R(3));
                        BL(0x801E24DCu, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(31) + 352);
                        R(0) = gm_u8(R(31) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(27, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(27));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(31) + 360);
                            R(0) = R(27) + R(0);
                            NV_R(27, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E2500u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(31) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(27));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E253Cu, memset_800046B4);
                            R(0) = gm_u8(R(31) + 353);
                            R(4) = R(1) + 1064;
                            R(3) = gm_u32(R(31) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E255Cu, hle_memcpy);
                            R(0) = gm_u8(R(31) + 353);
                            R(3) = R(30);
                            R(4) = gm_u32(R(31) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(31) + 353, R(0));
                            BL(0x801E2590u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(30);
                            BL(0x801E2518u, hle_OSRestoreInterrupts);
                        }
                        R(3) = R(29);
                        BL(0x801E2598u, hle_OSRestoreInterrupts);
                        R(3) = 0;
                        R(11) = R(1) + 1536;
                        return;
                    }
                    R(3) = R(29);
                    NV_R(26, 0 - 2);
                    BL(0x801E25ACu, hle_OSRestoreInterrupts);
                } else {
                    NV_R(26, 0);
                }
            }
        } else {
            NV_R(26, 0 - 2);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = R(28);
        R(3) = R(27);
        R(4) = R(26);
        ctx->ctr = R(12);
        { ctx->lr = 0x801E3400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(26);
    R(11) = R(1) + 1536;
}

/* 0x801E3420 fn_801E3420 - called by: fn_80176410, fn_802D66B0, fn_802D6A00, gm_nw4r_g3d.c */
static void wpad_e3420(GM_CTX) {
    I2_FN(0x801E3420u);
    BL(0x801E3434u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u8(D_8042AAB7));
    BL(0x801E343Cu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801E3460 fn_801E3460 - called by: fn_80176410, fn_801769B0 */
static void wpad_e3460(GM_CTX) {
    I2_FN(0x801E3460u);
    NV_R(31, R(3));
    BL(0x801E3478u, OSDisableInterrupts_801B1140);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(0) = R(31);
    if (CR_BIT(ctx, 2)) R(0) = 0;
    cr_cmp_u(ctx, 0, R(31), 0x7Fu);
    if (!CR_BIT(ctx, 0)) R(0) = 127;
    gm_set_u8(D_8042AAB7, R(0));
    BL(0x801E349Cu, hle_OSRestoreInterrupts);
}

/* 0x801E34B0 IsBusyStream - called by: WPADCanSendStreamData, fn_801E3680 */
static void wpad_IsBusyStream(GM_CTX) {
    I2_FN(0x801E34B0u);
    NV_R(25, rotl32(R(3), 2) & 0xFFFFFFFCu);
    NV_R(27, D_8039E330);
    NV_R(30, gm_u32(R(27) + R(25)));
    BL(0x801E34D8u, OSDisableInterrupts_801B1140);
    NV_R(29, gm_u8(R(30) + 2253));
    NV_R(31, R(3));
    NV_R(28, gm_u8(R(30) + 2241));
    BL(0x801E34E8u, hle_WUDGetBufferStatus);
    NV_R(26, R(3));
    BL(0x801E34F0u, OSDisableInterrupts_801B1140);
    R(4) = gm_u8(R(30) + 352);
    R(0) = gm_u8(R(30) + 353);
    R(0) = R(0) - R(4);
    NV_R(24, (uint32_t)(int8_t)R(0));
    CR0(ctx, R(24));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(30) + 360);
        R(0) = R(24) + R(0);
        NV_R(24, (uint32_t)(int8_t)R(0));
    }
    BL(0x801E3514u, hle_OSRestoreInterrupts);
    NV_R(23, gm_u32(R(27) + R(25)));
    BL(0x801E351Cu, OSDisableInterrupts_801B1140);
    NV_R(22, gm_u32(R(23) + 2236));
    NV_R(23, gm_u8(R(23) + 2243));
    BL(0x801E3528u, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(22), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)(int8_t)R(23);
        BL(0x801E3538u, hle_fn_801F61C0);
    }
    NV_R(22, gm_u32(R(27) + R(25)));
    BL(0x801E3540u, OSDisableInterrupts_801B1140);
    NV_R(23, gm_u32(R(22) + 2236));
    NV_R(22, gm_u8(R(22) + 2243));
    BL(0x801E354Cu, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(23), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)(int8_t)R(22);
        BL(0x801E3564u, hle_fn_801F6220);
        NV_R(27, R(3));
    } else {
        NV_R(27, 0);
    }
    NV_R(22, gm_u8(R(30) + 2255));
    BL(0x801E3570u, hle__WUDGetLinkNumber);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x801E357Cu, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = R(27) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(4) = R(26) & 0xFFu;
            cr_cmp_u(ctx, 0, R(4), 0xAu);
            if (!CR_BIT(ctx, 2)) {
                R(3) = rotl32(R(30), 1) & 0x1FEu;
                R(0) = R(3) + 2;
                cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    cr_cmp_u(ctx, 0, R(28), 0xFFu);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(24), 21);
                        if (CR_BIT(ctx, 0)) {
                            cr_cmp_u(ctx, 0, R(22), 0x1u);
                            if (CR_BIT(ctx, 0)) {
                                R(3) = 0;
                                R(11) = R(1) + 48;
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
    R(3) = 1;
    R(11) = R(1) + 48;
}

/* 0x801E35F0 WPADCanSendStreamData - called by: fn_80173A30, fn_80270410, gm_nw4r_snd_core.c */
static void wpad_WPADCanSendStreamData(GM_CTX) {
    I2_FN(0x801E35F0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(4) + R(0)));
    BL(0x801E3620u, OSDisableInterrupts_801B1140);
    NV_R(30, gm_u32(R(31) + 2236));
    NV_R(31, gm_u32(R(31) + 2268));
    BL(0x801E362Cu, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(30), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x801E3644u, hle_IsBusyStream);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x801E3680 fn_801E3680 - called by: fn_80173A30, fn_80270410, gm_nw4r_snd_core.c */
static void wpad_e3680(GM_CTX) {
    I2_FN(0x801E3680u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_8039E330;
    NV_R(26, R(3));
    NV_R(31, gm_u32(R(6) + R(0)));
    NV_R(27, R(4));
    NV_R(28, R(5));
    BL(0x801E36B4u, OSDisableInterrupts_801B1140);
    NV_R(30, gm_u32(R(31) + 2236));
    NV_R(29, gm_u32(R(31) + 2268));
    BL(0x801E36C0u, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(30), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(26);
            BL(0x801E36E8u, hle_IsBusyStream);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(6) = rotl32(R(28), 3) & 0xF8u;
                R(3) = 24;
                R(7) = 21;
                R(0) = 0;
                gm_set_u32(R(1) + 8, R(3));
                R(4) = R(27);
                R(5) = R(28);
                R(3) = R(1) + 13;
                gm_set_u16(R(1) + 34, R(7));
                gm_set_u8(R(1) + 12, R(6));
                gm_set_u32(R(1) + 52, R(0));
                BL(0x801E3728u, hle_memcpy);
                NV_R(30, gm_u32(R(1) + 8));
                R(12) = gm_u32(R(1) + 12);
                R(11) = gm_u32(R(1) + 16);
                R(10) = gm_u32(R(1) + 20);
                R(9) = gm_u32(R(1) + 24);
                R(8) = gm_u32(R(1) + 28);
                R(7) = gm_u32(R(1) + 32);
                R(6) = gm_u32(R(1) + 36);
                R(5) = gm_u32(R(1) + 40);
                R(4) = gm_u32(R(1) + 44);
                R(3) = gm_u32(R(1) + 48);
                R(0) = gm_u32(R(1) + 52);
                gm_set_u32(R(1) + 56, R(30));
                gm_set_u32(R(1) + 60, R(12));
                gm_set_u32(R(1) + 64, R(11));
                gm_set_u32(R(1) + 68, R(10));
                gm_set_u32(R(1) + 72, R(9));
                gm_set_u32(R(1) + 76, R(8));
                gm_set_u32(R(1) + 80, R(7));
                gm_set_u32(R(1) + 84, R(6));
                gm_set_u32(R(1) + 88, R(5));
                gm_set_u32(R(1) + 92, R(4));
                gm_set_u32(R(1) + 96, R(3));
                gm_set_u32(R(1) + 100, R(0));
                BL(0x801E378Cu, OSDisableInterrupts_801B1140);
                NV_R(30, R(3));
                BL(0x801E3794u, OSDisableInterrupts_801B1140);
                R(4) = gm_u8(R(31) + 352);
                R(0) = gm_u8(R(31) + 353);
                R(0) = R(0) - R(4);
                NV_R(29, (uint32_t)(int8_t)R(0));
                CR0(ctx, R(29));
                if (CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(31) + 360);
                    R(0) = R(29) + R(0);
                    NV_R(29, (uint32_t)(int8_t)R(0));
                }
                BL(0x801E37B8u, hle_OSRestoreInterrupts);
                R(3) = gm_u32(R(31) + 360);
                R(0) = R(3) - 1;
                cr_cmp_u(ctx, 0, R(0), R(29));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(31) + 353);
                    R(4) = 0;
                    R(3) = gm_u32(R(31) + 356);
                    R(5) = 48;
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(0) = (int32_t)R(0) * 48;
                    R(3) = R(3) + R(0);
                    BL(0x801E37F8u, memset_800046B4);
                    R(0) = gm_u8(R(31) + 353);
                    R(4) = R(1) + 56;
                    R(3) = gm_u32(R(31) + 356);
                    R(5) = 48;
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(0) = (int32_t)R(0) * 48;
                    R(3) = R(3) + R(0);
                    BL(0x801E3818u, hle_memcpy);
                    R(0) = gm_u8(R(31) + 353);
                    R(3) = R(30);
                    R(4) = gm_u32(R(31) + 360);
                    R(6) = (uint32_t)(int8_t)R(0);
                    R(4) = R(4) - 1;
                    R(5) = R(6) - R(4);
                    R(0) = R(6) + 1;
                    R(4) = R(4) - R(6);
                    R(4) = ~(R(5) | R(4));
                    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                    R(0) = R(0) & ~R(4);
                    gm_set_u8(R(31) + 353, R(0));
                    BL(0x801E384Cu, hle_OSRestoreInterrupts);
                    R(0) = 1;
                } else {
                    R(3) = R(30);
                    BL(0x801E37D0u, hle_OSRestoreInterrupts);
                    R(0) = 0;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    BL(0x801E3864u, OSDisableInterrupts_801B1140);
                    R(4) = gm_u8(R(31) + 2255);
                    R(0) = R(4) + 1;
                    gm_set_u8(R(31) + 2255, R(0));
                    BL(0x801E3874u, hle_OSRestoreInterrupts);
                    R(3) = 0;
                } else {
                    R(3) = 0 - 2;
                }
            } else {
                R(3) = 0 - 2;
            }
        } else {
            R(3) = 0 - 2;
        }
    } else {
        R(3) = 0 - 1;
    }
    R(11) = R(1) + 128;
}

/* 0x801E3890 fn_801E3890 - called by: fn_801EDAF0 */
static void wpad_e3890(GM_CTX) {
    I2_FN(0x801E3890u);
    BL(0x801E38A4u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u8(D_8042AABD));
    BL(0x801E38ACu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801E38D0 fn_801E38D0 - called by: fn_801ED3C0, fn_801EE190, fn_801EE230 */
static void wpad_e38d0(GM_CTX) {
    I2_FN(0x801E38D0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(31, gm_u32(R(4) + R(0)));
    BL(0x801E38F4u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u32(R(31) + 2104));
    BL(0x801E38FCu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801E3920 fn_801E3920 - called by: fn_801EDAF0 */
static void wpad_e3920(GM_CTX) {
    I2_FN(0x801E3920u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(31, gm_u32(R(4) + R(0)));
    BL(0x801E3944u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 2104);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0);
    } else {
        NV_R(31, gm_u8(R(31) + 2251));
    }
    BL(0x801E3960u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801E3980 fn_801E3980 - called by: fn_801E39C0 */
static void wpad_e3980(GM_CTX) {
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    R(0) = 0;
    R(4) = gm_u32(R(4) + R(3));
    R(3) = gm_u8(R(4) + 2252);
    gm_set_u8(R(4) + 2251, R(3));
    gm_set_u8(R(4) + 2452, R(0));
    R(3) = gm_u8(R(4) + 2252);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u32(R(4) + 2104, R(0));
}

/* 0x801E39C0 fn_801E39C0 - called by: fn_801EE230 */
static void wpad_e39c0(GM_CTX) {
    I2_FN(0x801E39C0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_8039E330;
    NV_R(31, R(3));
    NV_R(29, gm_u32(R(6) + R(0)));
    NV_R(27, R(4));
    NV_R(28, R(5));
    BL(0x801E39F4u, OSDisableInterrupts_801B1140);
    NV_R(26, gm_u32(R(29) + 2104));
    NV_R(25, gm_u8(R(29) + 2252));
    NV_R(24, gm_u32(R(29) + 2236));
    NV_R(30, gm_u32(R(29) + 2268));
    BL(0x801E3A08u, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(24), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(27), R(25));
                if (!CR_BIT(ctx, 2)) {
                    BL(0x801E3E50u, OSDisableInterrupts_801B1140);
                    NV_R(30, R(3));
                    BL(0x801E3E58u, OSDisableInterrupts_801B1140);
                    R(4) = gm_u8(R(29) + 352);
                    R(0) = gm_u8(R(29) + 353);
                    R(0) = R(0) - R(4);
                    NV_R(26, (uint32_t)(int8_t)R(0));
                    CR0(ctx, R(26));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u32(R(29) + 360);
                        R(0) = R(26) + R(0);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                    }
                    BL(0x801E3E7Cu, hle_OSRestoreInterrupts);
                    R(3) = gm_u32(R(29) + 360);
                    R(4) = R(26) + 8;
                    R(0) = R(3) - 1;
                    cr_cmp_u(ctx, 0, R(4), R(0));
                    if (!CR_BIT(ctx, 1)) {
                        gm_set_u8(R(29) + 2252, R(27));
                        R(3) = 1;
                        R(0) = 4;
                        NV_R(31, 19);
                        gm_set_u8(R(1) + 716, R(0));
                        R(12) = 0;
                        R(10) = gm_u32(R(1) + 720);
                        gm_set_u8(R(29) + 2452, R(3));
                        R(9) = gm_u32(R(1) + 724);
                        gm_set_u16(R(1) + 738, R(3));
                        R(8) = gm_u32(R(1) + 728);
                        R(11) = gm_u32(R(1) + 716);
                        R(7) = gm_u32(R(1) + 732);
                        R(6) = gm_u32(R(1) + 736);
                        R(5) = gm_u32(R(1) + 740);
                        R(4) = gm_u32(R(1) + 744);
                        R(3) = gm_u32(R(1) + 748);
                        R(0) = gm_u32(R(1) + 752);
                        gm_set_u32(R(1) + 712, R(31));
                        gm_set_u32(R(1) + 756, R(12));
                        gm_set_u32(R(1) + 760, R(31));
                        gm_set_u32(R(1) + 764, R(11));
                        gm_set_u32(R(1) + 768, R(10));
                        gm_set_u32(R(1) + 772, R(9));
                        gm_set_u32(R(1) + 776, R(8));
                        gm_set_u32(R(1) + 780, R(7));
                        gm_set_u32(R(1) + 784, R(6));
                        gm_set_u32(R(1) + 788, R(5));
                        gm_set_u32(R(1) + 792, R(4));
                        gm_set_u32(R(1) + 796, R(3));
                        gm_set_u32(R(1) + 800, R(0));
                        gm_set_u32(R(1) + 804, R(12));
                        BL(0x801E3F14u, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E3F1Cu, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E3F40u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E3F7Cu, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 760;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E3F9Cu, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E3FD0u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E3F58u, hle_OSRestoreInterrupts);
                        }
                        R(0) = 1;
                        gm_set_u16(R(1) + 642, R(0));
                        R(0) = 4;
                        NV_R(31, 26);
                        gm_set_u8(R(1) + 620, R(0));
                        R(12) = 0;
                        R(10) = gm_u32(R(1) + 624);
                        R(11) = gm_u32(R(1) + 620);
                        R(9) = gm_u32(R(1) + 628);
                        R(8) = gm_u32(R(1) + 632);
                        R(7) = gm_u32(R(1) + 636);
                        R(6) = gm_u32(R(1) + 640);
                        R(5) = gm_u32(R(1) + 644);
                        R(4) = gm_u32(R(1) + 648);
                        R(3) = gm_u32(R(1) + 652);
                        R(0) = gm_u32(R(1) + 656);
                        gm_set_u32(R(1) + 616, R(31));
                        gm_set_u32(R(1) + 660, R(12));
                        gm_set_u32(R(1) + 664, R(31));
                        gm_set_u32(R(1) + 668, R(11));
                        gm_set_u32(R(1) + 672, R(10));
                        gm_set_u32(R(1) + 676, R(9));
                        gm_set_u32(R(1) + 680, R(8));
                        gm_set_u32(R(1) + 684, R(7));
                        gm_set_u32(R(1) + 688, R(6));
                        gm_set_u32(R(1) + 692, R(5));
                        gm_set_u32(R(1) + 696, R(4));
                        gm_set_u32(R(1) + 700, R(3));
                        gm_set_u32(R(1) + 704, R(0));
                        gm_set_u32(R(1) + 708, R(12));
                        BL(0x801E404Cu, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E4054u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E4078u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E40B4u, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 664;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E40D4u, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E4108u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E4090u, hle_OSRestoreInterrupts);
                        }
                        R(3) = 0x4B00000u;
                        R(9) = 1;
                        R(8) = R(3) + 48;
                        R(7) = 22;
                        R(6) = 21;
                        R(0) = 0;
                        gm_set_u8(R(1) + 15, R(9));
                        R(3) = R(1) + 572;
                        R(4) = R(1) + 32;
                        R(5) = 4;
                        gm_set_u32(R(1) + 32, R(8));
                        gm_set_u8(R(1) + 14, R(9));
                        gm_set_u32(R(1) + 568, R(7));
                        gm_set_u16(R(1) + 594, R(6));
                        gm_set_u32(R(1) + 612, R(0));
                        BL(0x801E4148u, hle_memcpy);
                        R(3) = R(1) + 576;
                        R(4) = R(1) + 14;
                        R(5) = 1;
                        BL(0x801E4158u, hle_memcpy);
                        R(3) = R(1) + 577;
                        R(4) = R(1) + 15;
                        R(5) = 1;
                        BL(0x801E4168u, hle_memcpy);
                        NV_R(31, gm_u32(R(1) + 568));
                        R(12) = gm_u32(R(1) + 572);
                        R(11) = gm_u32(R(1) + 576);
                        R(10) = gm_u32(R(1) + 580);
                        R(9) = gm_u32(R(1) + 584);
                        R(8) = gm_u32(R(1) + 588);
                        R(7) = gm_u32(R(1) + 592);
                        R(6) = gm_u32(R(1) + 596);
                        R(5) = gm_u32(R(1) + 600);
                        R(4) = gm_u32(R(1) + 604);
                        R(3) = gm_u32(R(1) + 608);
                        R(0) = gm_u32(R(1) + 612);
                        gm_set_u32(R(1) + 520, R(31));
                        gm_set_u32(R(1) + 524, R(12));
                        gm_set_u32(R(1) + 528, R(11));
                        gm_set_u32(R(1) + 532, R(10));
                        gm_set_u32(R(1) + 536, R(9));
                        gm_set_u32(R(1) + 540, R(8));
                        gm_set_u32(R(1) + 544, R(7));
                        gm_set_u32(R(1) + 548, R(6));
                        gm_set_u32(R(1) + 552, R(5));
                        gm_set_u32(R(1) + 556, R(4));
                        gm_set_u32(R(1) + 560, R(3));
                        gm_set_u32(R(1) + 564, R(0));
                        BL(0x801E41CCu, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E41D4u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E41F8u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E4234u, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 520;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E4254u, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E4288u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E4210u, hle_OSRestoreInterrupts);
                        }
                        R(5) = gm_u8(D_8042AABD);
                        R(9) = 0x4B00000u;
                        R(3) = 9;
                        R(8) = R(5) - 1;
                        R(5) = 22;
                        R(7) = rotl32(R(8), 3) & 0xFFFFFFF8u;
                        R(6) = 21;
                        R(0) = 0;
                        gm_set_u8(R(1) + 13, R(3));
                        R(7) = R(7) + R(8);
                        R(4) = D_802F6CD8;
                        gm_set_u32(R(1) + 424, R(5));
                        NV_R(26, R(4) + R(7));
                        R(3) = R(1) + 428;
                        R(4) = R(1) + 28;
                        gm_set_u32(R(1) + 28, R(9));
                        R(5) = 4;
                        gm_set_u16(R(1) + 450, R(6));
                        gm_set_u32(R(1) + 468, R(0));
                        BL(0x801E42DCu, hle_memcpy);
                        R(3) = R(1) + 432;
                        R(4) = R(1) + 13;
                        R(5) = 1;
                        BL(0x801E42ECu, hle_memcpy);
                        R(4) = R(26);
                        R(3) = R(1) + 433;
                        R(5) = 9;
                        BL(0x801E42FCu, hle_memcpy);
                        NV_R(31, gm_u32(R(1) + 424));
                        R(12) = gm_u32(R(1) + 428);
                        R(11) = gm_u32(R(1) + 432);
                        R(10) = gm_u32(R(1) + 436);
                        R(9) = gm_u32(R(1) + 440);
                        R(8) = gm_u32(R(1) + 444);
                        R(7) = gm_u32(R(1) + 448);
                        R(6) = gm_u32(R(1) + 452);
                        R(5) = gm_u32(R(1) + 456);
                        R(4) = gm_u32(R(1) + 460);
                        R(3) = gm_u32(R(1) + 464);
                        R(0) = gm_u32(R(1) + 468);
                        gm_set_u32(R(1) + 472, R(31));
                        gm_set_u32(R(1) + 476, R(12));
                        gm_set_u32(R(1) + 480, R(11));
                        gm_set_u32(R(1) + 484, R(10));
                        gm_set_u32(R(1) + 488, R(9));
                        gm_set_u32(R(1) + 492, R(8));
                        gm_set_u32(R(1) + 496, R(7));
                        gm_set_u32(R(1) + 500, R(6));
                        gm_set_u32(R(1) + 504, R(5));
                        gm_set_u32(R(1) + 508, R(4));
                        gm_set_u32(R(1) + 512, R(3));
                        gm_set_u32(R(1) + 516, R(0));
                        BL(0x801E4360u, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E4368u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E438Cu, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E43C8u, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 472;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E43E8u, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E441Cu, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E43A4u, hle_OSRestoreInterrupts);
                        }
                        R(5) = gm_u8(D_8042AABD);
                        R(6) = 0x4B00000u;
                        R(8) = R(6) + 26;
                        R(7) = R(5) - 1;
                        R(3) = 2;
                        R(5) = 22;
                        R(6) = 21;
                        R(0) = 0;
                        gm_set_u8(R(1) + 12, R(3));
                        R(7) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                        R(4) = D_802F6D08;
                        gm_set_u32(R(1) + 328, R(5));
                        NV_R(26, R(4) + R(7));
                        R(3) = R(1) + 332;
                        R(4) = R(1) + 24;
                        gm_set_u32(R(1) + 24, R(8));
                        R(5) = 4;
                        gm_set_u16(R(1) + 354, R(6));
                        gm_set_u32(R(1) + 372, R(0));
                        BL(0x801E4470u, hle_memcpy);
                        R(3) = R(1) + 336;
                        R(4) = R(1) + 12;
                        R(5) = 1;
                        BL(0x801E4480u, hle_memcpy);
                        R(4) = R(26);
                        R(3) = R(1) + 337;
                        R(5) = 2;
                        BL(0x801E4490u, hle_memcpy);
                        NV_R(31, gm_u32(R(1) + 328));
                        R(12) = gm_u32(R(1) + 332);
                        R(11) = gm_u32(R(1) + 336);
                        R(10) = gm_u32(R(1) + 340);
                        R(9) = gm_u32(R(1) + 344);
                        R(8) = gm_u32(R(1) + 348);
                        R(7) = gm_u32(R(1) + 352);
                        R(6) = gm_u32(R(1) + 356);
                        R(5) = gm_u32(R(1) + 360);
                        R(4) = gm_u32(R(1) + 364);
                        R(3) = gm_u32(R(1) + 368);
                        R(0) = gm_u32(R(1) + 372);
                        gm_set_u32(R(1) + 376, R(31));
                        gm_set_u32(R(1) + 380, R(12));
                        gm_set_u32(R(1) + 384, R(11));
                        gm_set_u32(R(1) + 388, R(10));
                        gm_set_u32(R(1) + 392, R(9));
                        gm_set_u32(R(1) + 396, R(8));
                        gm_set_u32(R(1) + 400, R(7));
                        gm_set_u32(R(1) + 404, R(6));
                        gm_set_u32(R(1) + 408, R(5));
                        gm_set_u32(R(1) + 412, R(4));
                        gm_set_u32(R(1) + 416, R(3));
                        gm_set_u32(R(1) + 420, R(0));
                        BL(0x801E44F4u, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E44FCu, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E4520u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E455Cu, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 376;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E457Cu, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E45B0u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E4538u, hle_OSRestoreInterrupts);
                        }
                        R(3) = 0x4B00000u;
                        R(8) = 1;
                        R(9) = R(3) + 51;
                        R(7) = 22;
                        R(6) = 21;
                        R(0) = 0;
                        gm_set_u8(R(1) + 11, R(27));
                        R(3) = R(1) + 284;
                        R(4) = R(1) + 20;
                        R(5) = 4;
                        gm_set_u32(R(1) + 20, R(9));
                        gm_set_u8(R(1) + 10, R(8));
                        gm_set_u32(R(1) + 280, R(7));
                        gm_set_u16(R(1) + 306, R(6));
                        gm_set_u32(R(1) + 324, R(0));
                        BL(0x801E45F0u, hle_memcpy);
                        R(3) = R(1) + 288;
                        R(4) = R(1) + 10;
                        R(5) = 1;
                        BL(0x801E4600u, hle_memcpy);
                        R(3) = R(1) + 289;
                        R(4) = R(1) + 11;
                        R(5) = 1;
                        BL(0x801E4610u, hle_memcpy);
                        NV_R(27, gm_u32(R(1) + 280));
                        R(12) = gm_u32(R(1) + 284);
                        R(11) = gm_u32(R(1) + 288);
                        R(10) = gm_u32(R(1) + 292);
                        R(9) = gm_u32(R(1) + 296);
                        R(8) = gm_u32(R(1) + 300);
                        R(7) = gm_u32(R(1) + 304);
                        R(6) = gm_u32(R(1) + 308);
                        R(5) = gm_u32(R(1) + 312);
                        R(4) = gm_u32(R(1) + 316);
                        R(3) = gm_u32(R(1) + 320);
                        R(0) = gm_u32(R(1) + 324);
                        gm_set_u32(R(1) + 232, R(27));
                        gm_set_u32(R(1) + 236, R(12));
                        gm_set_u32(R(1) + 240, R(11));
                        gm_set_u32(R(1) + 244, R(10));
                        gm_set_u32(R(1) + 248, R(9));
                        gm_set_u32(R(1) + 252, R(8));
                        gm_set_u32(R(1) + 256, R(7));
                        gm_set_u32(R(1) + 260, R(6));
                        gm_set_u32(R(1) + 264, R(5));
                        gm_set_u32(R(1) + 268, R(4));
                        gm_set_u32(R(1) + 272, R(3));
                        gm_set_u32(R(1) + 276, R(0));
                        BL(0x801E4674u, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E467Cu, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E46A0u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E46DCu, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 232;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E46FCu, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E4730u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E46B8u, hle_OSRestoreInterrupts);
                        }
                        R(3) = 0x4B00000u;
                        R(9) = R(3) + 48;
                        R(8) = 1;
                        R(3) = 8;
                        R(6) = FN_801E3980;
                        R(7) = 22;
                        R(0) = 21;
                        gm_set_u8(R(1) + 9, R(3));
                        R(3) = R(1) + 188;
                        R(4) = R(1) + 16;
                        R(5) = 4;
                        gm_set_u32(R(1) + 16, R(9));
                        gm_set_u8(R(1) + 8, R(8));
                        gm_set_u32(R(1) + 184, R(7));
                        gm_set_u16(R(1) + 210, R(0));
                        gm_set_u32(R(1) + 228, R(6));
                        BL(0x801E4778u, hle_memcpy);
                        R(3) = R(1) + 192;
                        R(4) = R(1) + 8;
                        R(5) = 1;
                        BL(0x801E4788u, hle_memcpy);
                        R(3) = R(1) + 193;
                        R(4) = R(1) + 9;
                        R(5) = 1;
                        BL(0x801E4798u, hle_memcpy);
                        NV_R(27, gm_u32(R(1) + 184));
                        R(12) = gm_u32(R(1) + 188);
                        R(11) = gm_u32(R(1) + 192);
                        R(10) = gm_u32(R(1) + 196);
                        R(9) = gm_u32(R(1) + 200);
                        R(8) = gm_u32(R(1) + 204);
                        R(7) = gm_u32(R(1) + 208);
                        R(6) = gm_u32(R(1) + 212);
                        R(5) = gm_u32(R(1) + 216);
                        R(4) = gm_u32(R(1) + 220);
                        R(3) = gm_u32(R(1) + 224);
                        R(0) = gm_u32(R(1) + 228);
                        gm_set_u32(R(1) + 136, R(27));
                        gm_set_u32(R(1) + 140, R(12));
                        gm_set_u32(R(1) + 144, R(11));
                        gm_set_u32(R(1) + 148, R(10));
                        gm_set_u32(R(1) + 152, R(9));
                        gm_set_u32(R(1) + 156, R(8));
                        gm_set_u32(R(1) + 160, R(7));
                        gm_set_u32(R(1) + 164, R(6));
                        gm_set_u32(R(1) + 168, R(5));
                        gm_set_u32(R(1) + 172, R(4));
                        gm_set_u32(R(1) + 176, R(3));
                        gm_set_u32(R(1) + 180, R(0));
                        BL(0x801E47FCu, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E4804u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E4828u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E4864u, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 136;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E4884u, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E48B8u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E4840u, hle_OSRestoreInterrupts);
                        }
                        R(11) = 0;
                        gm_set_u8(R(1) + 44, R(11));
                        R(0) = 1;
                        R(12) = 21;
                        gm_set_u16(R(1) + 66, R(0));
                        R(10) = gm_u32(R(1) + 44);
                        R(9) = gm_u32(R(1) + 48);
                        R(8) = gm_u32(R(1) + 52);
                        R(7) = gm_u32(R(1) + 56);
                        R(6) = gm_u32(R(1) + 60);
                        R(5) = gm_u32(R(1) + 64);
                        R(4) = gm_u32(R(1) + 68);
                        R(3) = gm_u32(R(1) + 72);
                        R(0) = gm_u32(R(1) + 76);
                        gm_set_u32(R(1) + 40, R(12));
                        gm_set_u32(R(1) + 84, R(28));
                        gm_set_u32(R(1) + 80, R(11));
                        gm_set_u32(R(1) + 88, R(12));
                        gm_set_u32(R(1) + 92, R(10));
                        gm_set_u32(R(1) + 96, R(9));
                        gm_set_u32(R(1) + 100, R(8));
                        gm_set_u32(R(1) + 104, R(7));
                        gm_set_u32(R(1) + 108, R(6));
                        gm_set_u32(R(1) + 112, R(5));
                        gm_set_u32(R(1) + 116, R(4));
                        gm_set_u32(R(1) + 120, R(3));
                        gm_set_u32(R(1) + 124, R(0));
                        gm_set_u32(R(1) + 128, R(11));
                        gm_set_u32(R(1) + 132, R(28));
                        BL(0x801E4930u, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E4938u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E495Cu, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E4998u, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 88;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E49B8u, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E49ECu, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E4974u, hle_OSRestoreInterrupts);
                        }
                        R(3) = R(30);
                        BL(0x801E49F4u, hle_OSRestoreInterrupts);
                        R(3) = 0;
                        R(11) = R(1) + 1136;
                        return;
                    }
                    R(3) = R(30);
                    NV_R(24, 0 - 2);
                    BL(0x801E4A08u, hle_OSRestoreInterrupts);
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                if (!CR_BIT(ctx, 2)) {
                    BL(0x801E3A3Cu, OSDisableInterrupts_801B1140);
                    NV_R(30, R(3));
                    BL(0x801E3A44u, OSDisableInterrupts_801B1140);
                    R(4) = gm_u8(R(29) + 352);
                    R(0) = gm_u8(R(29) + 353);
                    R(0) = R(0) - R(4);
                    NV_R(26, (uint32_t)(int8_t)R(0));
                    CR0(ctx, R(26));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u32(R(29) + 360);
                        R(0) = R(26) + R(0);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                    }
                    BL(0x801E3A68u, hle_OSRestoreInterrupts);
                    R(3) = gm_u32(R(29) + 360);
                    R(4) = R(26) + 3;
                    R(0) = R(3) - 1;
                    cr_cmp_u(ctx, 0, R(4), R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(12) = 0;
                        gm_set_u8(R(1) + 1004, R(12));
                        R(0) = 1;
                        NV_R(31, 19);
                        gm_set_u16(R(1) + 1026, R(0));
                        R(11) = gm_u32(R(1) + 1004);
                        gm_set_u8(R(29) + 2252, R(27));
                        R(10) = gm_u32(R(1) + 1008);
                        R(9) = gm_u32(R(1) + 1012);
                        R(8) = gm_u32(R(1) + 1016);
                        R(7) = gm_u32(R(1) + 1020);
                        R(6) = gm_u32(R(1) + 1024);
                        R(5) = gm_u32(R(1) + 1028);
                        R(4) = gm_u32(R(1) + 1032);
                        R(3) = gm_u32(R(1) + 1036);
                        R(0) = gm_u32(R(1) + 1040);
                        gm_set_u32(R(1) + 1000, R(31));
                        gm_set_u32(R(1) + 1044, R(12));
                        gm_set_u32(R(1) + 1048, R(31));
                        gm_set_u32(R(1) + 1052, R(11));
                        gm_set_u32(R(1) + 1056, R(10));
                        gm_set_u32(R(1) + 1060, R(9));
                        gm_set_u32(R(1) + 1064, R(8));
                        gm_set_u32(R(1) + 1068, R(7));
                        gm_set_u32(R(1) + 1072, R(6));
                        gm_set_u32(R(1) + 1076, R(5));
                        gm_set_u32(R(1) + 1080, R(4));
                        gm_set_u32(R(1) + 1084, R(3));
                        gm_set_u32(R(1) + 1088, R(0));
                        gm_set_u32(R(1) + 1092, R(12));
                        BL(0x801E3AF8u, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E3B00u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E3B24u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E3B60u, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 1048;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E3B80u, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E3BB4u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E3B3Cu, hle_OSRestoreInterrupts);
                        }
                        R(0) = 1;
                        gm_set_u16(R(1) + 930, R(0));
                        R(0) = 0;
                        NV_R(27, 26);
                        gm_set_u8(R(1) + 908, R(0));
                        R(12) = FN_801E3980;
                        R(10) = gm_u32(R(1) + 912);
                        R(11) = gm_u32(R(1) + 908);
                        R(9) = gm_u32(R(1) + 916);
                        R(8) = gm_u32(R(1) + 920);
                        R(7) = gm_u32(R(1) + 924);
                        R(6) = gm_u32(R(1) + 928);
                        R(5) = gm_u32(R(1) + 932);
                        R(4) = gm_u32(R(1) + 936);
                        R(3) = gm_u32(R(1) + 940);
                        R(0) = gm_u32(R(1) + 944);
                        gm_set_u32(R(1) + 904, R(27));
                        gm_set_u32(R(1) + 948, R(12));
                        gm_set_u32(R(1) + 952, R(27));
                        gm_set_u32(R(1) + 956, R(11));
                        gm_set_u32(R(1) + 960, R(10));
                        gm_set_u32(R(1) + 964, R(9));
                        gm_set_u32(R(1) + 968, R(8));
                        gm_set_u32(R(1) + 972, R(7));
                        gm_set_u32(R(1) + 976, R(6));
                        gm_set_u32(R(1) + 980, R(5));
                        gm_set_u32(R(1) + 984, R(4));
                        gm_set_u32(R(1) + 988, R(3));
                        gm_set_u32(R(1) + 992, R(0));
                        gm_set_u32(R(1) + 996, R(12));
                        BL(0x801E3C34u, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E3C3Cu, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E3C60u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E3C9Cu, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 952;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E3CBCu, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E3CF0u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E3C78u, hle_OSRestoreInterrupts);
                        }
                        R(11) = 0;
                        gm_set_u8(R(1) + 812, R(11));
                        R(0) = 1;
                        R(12) = 21;
                        gm_set_u16(R(1) + 834, R(0));
                        R(10) = gm_u32(R(1) + 812);
                        R(9) = gm_u32(R(1) + 816);
                        R(8) = gm_u32(R(1) + 820);
                        R(7) = gm_u32(R(1) + 824);
                        R(6) = gm_u32(R(1) + 828);
                        R(5) = gm_u32(R(1) + 832);
                        R(4) = gm_u32(R(1) + 836);
                        R(3) = gm_u32(R(1) + 840);
                        R(0) = gm_u32(R(1) + 844);
                        gm_set_u32(R(1) + 808, R(12));
                        gm_set_u32(R(1) + 852, R(28));
                        gm_set_u32(R(1) + 848, R(11));
                        gm_set_u32(R(1) + 856, R(12));
                        gm_set_u32(R(1) + 860, R(10));
                        gm_set_u32(R(1) + 864, R(9));
                        gm_set_u32(R(1) + 868, R(8));
                        gm_set_u32(R(1) + 872, R(7));
                        gm_set_u32(R(1) + 876, R(6));
                        gm_set_u32(R(1) + 880, R(5));
                        gm_set_u32(R(1) + 884, R(4));
                        gm_set_u32(R(1) + 888, R(3));
                        gm_set_u32(R(1) + 892, R(0));
                        gm_set_u32(R(1) + 896, R(11));
                        gm_set_u32(R(1) + 900, R(28));
                        BL(0x801E3D68u, OSDisableInterrupts_801B1140);
                        NV_R(31, R(3));
                        BL(0x801E3D70u, OSDisableInterrupts_801B1140);
                        R(4) = gm_u8(R(29) + 352);
                        R(0) = gm_u8(R(29) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(26, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(26));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(29) + 360);
                            R(0) = R(26) + R(0);
                            NV_R(26, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801E3D94u, hle_OSRestoreInterrupts);
                        R(3) = gm_u32(R(29) + 360);
                        R(0) = R(3) - 1;
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = 0;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E3DD0u, memset_800046B4);
                            R(0) = gm_u8(R(29) + 353);
                            R(4) = R(1) + 856;
                            R(3) = gm_u32(R(29) + 356);
                            R(5) = 48;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = (int32_t)R(0) * 48;
                            R(3) = R(3) + R(0);
                            BL(0x801E3DF0u, hle_memcpy);
                            R(0) = gm_u8(R(29) + 353);
                            R(3) = R(31);
                            R(4) = gm_u32(R(29) + 360);
                            R(6) = (uint32_t)(int8_t)R(0);
                            R(4) = R(4) - 1;
                            R(5) = R(6) - R(4);
                            R(0) = R(6) + 1;
                            R(4) = R(4) - R(6);
                            R(4) = ~(R(5) | R(4));
                            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(0) = R(0) & ~R(4);
                            gm_set_u8(R(29) + 353, R(0));
                            BL(0x801E3E24u, hle_OSRestoreInterrupts);
                        } else {
                            R(3) = R(31);
                            BL(0x801E3DACu, hle_OSRestoreInterrupts);
                        }
                        R(3) = R(30);
                        BL(0x801E3E2Cu, hle_OSRestoreInterrupts);
                        R(3) = 0;
                        R(11) = R(1) + 1136;
                        return;
                    }
                    R(3) = R(30);
                    NV_R(24, 0 - 2);
                    BL(0x801E3E40u, hle_OSRestoreInterrupts);
                } else {
                    NV_R(24, 0);
                }
            }
        } else {
            NV_R(24, 0 - 2);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = R(28);
        R(3) = R(31);
        R(4) = R(24);
        ctx->ctr = R(12);
        { ctx->lr = 0x801E4A24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(24);
    R(11) = R(1) + 1136;
}

/* 0x801E4A40 fn_801E4A40 - called by: fn_801EE230 */
static void wpad_e4a40(GM_CTX) {
    I2_FN(0x801E4A40u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_8039E330;
    NV_R(31, R(3));
    NV_R(28, gm_u32(R(6) + R(0)));
    NV_R(26, R(4));
    NV_R(27, R(5));
    BL(0x801E4A74u, OSDisableInterrupts_801B1140);
    NV_R(30, gm_u32(R(28) + 2236));
    NV_R(29, gm_u32(R(28) + 2268));
    BL(0x801E4A80u, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(30), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 0 - 2);
        } else {
            BL(0x801E4A94u, hle_fn_801EFEF0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 170;
                R(0) = 85;
                gm_set_u8(R(1) + 10, R(3));
                gm_set_u8(R(1) + 9, R(3));
                gm_set_u8(R(1) + 8, R(3));
                gm_set_u8(R(1) + 11, R(0));
                gm_set_u8(R(1) + 14, R(26));
                gm_set_u8(R(1) + 13, R(26));
                gm_set_u8(R(1) + 12, R(26));
                BL(0x801E4ACCu, OSDisableInterrupts_801B1140);
                cr_cmp_s(ctx, 0, (int32_t)R(26), 170);
                NV_R(29, R(3));
                if (CR_BIT(ctx, 2)) {
                    BL(0x801E4AF0u, OSDisableInterrupts_801B1140);
                    R(4) = gm_u8(R(28) + 352);
                    R(0) = gm_u8(R(28) + 353);
                    R(0) = R(0) - R(4);
                    NV_R(30, (uint32_t)(int8_t)R(0));
                    CR0(ctx, R(30));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u32(R(28) + 360);
                        R(0) = R(30) + R(0);
                        NV_R(30, (uint32_t)(int8_t)R(0));
                    }
                    BL(0x801E4B14u, hle_OSRestoreInterrupts);
                    R(3) = gm_u32(R(28) + 360);
                    R(4) = R(30) + 4;
                    R(0) = R(3) - 1;
                    cr_cmp_u(ctx, 0, R(4), R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = R(31);
                        R(4) = R(1) + 8;
                        R(5) = 7;
                        R(6) = 241;
                        R(7) = 0;
                        BL(0x801E4B40u, hle_fn_801EA820);
                        R(3) = R(31);
                        R(4) = R(1) + 8;
                        R(5) = 1;
                        R(6) = 241;
                        R(7) = 0;
                        BL(0x801E4B58u, hle_fn_801EA820);
                        R(3) = R(31);
                        R(4) = R(1) + 8;
                        R(5) = 1;
                        R(6) = 241;
                        R(7) = 0;
                        BL(0x801E4B70u, hle_fn_801EA820);
                        R(3) = R(31);
                        R(7) = R(27);
                        R(4) = R(1) + 8;
                        R(5) = 1;
                        R(6) = 241;
                        BL(0x801E4B88u, hle_fn_801EA820);
                        R(3) = R(29);
                        BL(0x801E4B90u, hle_OSRestoreInterrupts);
                        R(3) = 0;
                        R(11) = R(1) + 48;
                        return;
                    }
                    NV_R(30, 0 - 2);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(26), 85);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(31);
                        R(7) = R(27);
                        R(4) = R(1) + 8;
                        R(5) = 7;
                        R(6) = 241;
                        BL(0x801E4BB8u, hle_fn_801EA820);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(30, R(3));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(29);
                            BL(0x801E4BCCu, hle_OSRestoreInterrupts);
                            R(3) = 0;
                            R(11) = R(1) + 48;
                            return;
                        }
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(31);
                            R(7) = R(27);
                            R(4) = R(1) + 8;
                            R(5) = 1;
                            R(6) = 241;
                            BL(0x801E4BECu, hle_fn_801EA820);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            NV_R(30, R(3));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = R(29);
                                BL(0x801E4C00u, hle_OSRestoreInterrupts);
                                R(3) = 0;
                                R(11) = R(1) + 48;
                                return;
                            }
                        } else {
                            NV_R(30, 0 - 2);
                        }
                    }
                }
                R(3) = R(29);
                BL(0x801E4C14u, hle_OSRestoreInterrupts);
            } else {
                NV_R(30, 0 - 2);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = R(27);
        R(3) = R(31);
        R(4) = R(30);
        ctx->ctr = R(12);
        { ctx->lr = 0x801E4C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    R(11) = R(1) + 48;
}

/* 0x801E4C50 fn_801E4C50 - called by: fn_801DFE00, fn_801E11A0, fn_801E5460, fn_801E6D10 */
static void wpad_e4c50(GM_CTX) {
    I2_FN(0x801E4C50u);
    R(8) = 18;
    R(7) = 2;
    R(0) = (uint32_t)-(int32_t)R(5);
    R(5) = R(0) |R(5);
    cr_cmp_u(ctx, 0, R(4), 0xFu);
    R(0) = 4;
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    R(0) = R(0) & ~R(5);
    NV_R(30, R(3));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u16(R(1) + 82, R(7));
    gm_set_u8(R(1) + 60, R(0));
    gm_set_u32(R(1) + 100, R(6));
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = JUMPTABLE_80343E4C;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x801E4CB8u: {
            R(0) = 48;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4CC4u: {
            R(0) = 49;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4CD0u: {
            R(0) = 51;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4CDCu: {
            R(0) = 50;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4CE8u: {
            R(0) = 53;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4CF4u: {
            R(0) = 55;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D00u: {
            R(0) = 50;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D0Cu: {
            R(0) = 53;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D18u: {
            R(0) = 55;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D24u: {
            R(0) = 62;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D30u: {
            R(0) = 50;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D3Cu: {
            R(0) = 55;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D48u: {
            R(0) = 55;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D54u: {
            R(0) = 52;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D60u: {
            R(0) = 53;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        case 0x801E4D6Cu: {
            R(0) = 61;
            gm_set_u8(R(1) + 61, R(0));
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    NV_R(31, gm_u32(R(1) + 56));
    R(12) = gm_u32(R(1) + 60);
    R(11) = gm_u32(R(1) + 64);
    R(10) = gm_u32(R(1) + 68);
    R(9) = gm_u32(R(1) + 72);
    R(8) = gm_u32(R(1) + 76);
    R(7) = gm_u32(R(1) + 80);
    R(6) = gm_u32(R(1) + 84);
    R(5) = gm_u32(R(1) + 88);
    R(4) = gm_u32(R(1) + 92);
    R(3) = gm_u32(R(1) + 96);
    R(0) = gm_u32(R(1) + 100);
    gm_set_u32(R(1) + 8, R(31));
    gm_set_u32(R(1) + 12, R(12));
    gm_set_u32(R(1) + 16, R(11));
    gm_set_u32(R(1) + 20, R(10));
    gm_set_u32(R(1) + 24, R(9));
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(7));
    gm_set_u32(R(1) + 36, R(6));
    gm_set_u32(R(1) + 40, R(5));
    gm_set_u32(R(1) + 44, R(4));
    gm_set_u32(R(1) + 48, R(3));
    gm_set_u32(R(1) + 52, R(0));
    BL(0x801E4DD8u, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    BL(0x801E4DE0u, OSDisableInterrupts_801B1140);
    R(4) = gm_u8(R(30) + 0);
    R(0) = gm_u8(R(30) + 1);
    R(0) = R(0) - R(4);
    NV_R(29, (uint32_t)(int8_t)R(0));
    CR0(ctx, R(29));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(30) + 8);
        R(0) = R(29) + R(0);
        NV_R(29, (uint32_t)(int8_t)R(0));
    }
    BL(0x801E4E04u, hle_OSRestoreInterrupts);
    R(3) = gm_u32(R(30) + 8);
    R(0) = R(3) - 1;
    cr_cmp_u(ctx, 0, R(0), R(29));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1);
        R(4) = 0;
        R(3) = gm_u32(R(30) + 4);
        R(5) = 48;
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = (int32_t)R(0) * 48;
        R(3) = R(3) + R(0);
        BL(0x801E4E44u, memset_800046B4);
        R(0) = gm_u8(R(30) + 1);
        R(4) = R(1) + 8;
        R(3) = gm_u32(R(30) + 4);
        R(5) = 48;
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = (int32_t)R(0) * 48;
        R(3) = R(3) + R(0);
        BL(0x801E4E64u, hle_memcpy);
        R(0) = gm_u8(R(30) + 1);
        R(3) = R(31);
        R(4) = gm_u32(R(30) + 8);
        R(6) = (uint32_t)(int8_t)R(0);
        R(4) = R(4) - 1;
        R(5) = R(6) - R(4);
        R(0) = R(6) + 1;
        R(4) = R(4) - R(6);
        R(4) = ~(R(5) | R(4));
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
        R(0) = R(0) & ~R(4);
        gm_set_u8(R(30) + 1, R(0));
        BL(0x801E4E98u, hle_OSRestoreInterrupts);
        R(3) = 1;
    } else {
        R(3) = R(31);
        BL(0x801E4E1Cu, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x801E4EC0 fn_801E4EC0 - called by: fn_801E5460, fn_801E65F0, fn_801E6D10 */
static void wpad_e4ec0(GM_CTX) {
    I2_FN(0x801E4EC0u);
    R(8) = 1;
    R(7) = 22;
    R(0) = 21;
    NV_R(31, R(3));
    R(3) = R(1) + 20;
    gm_set_u8(R(1) + 8, R(4));
    R(4) = R(1) + 12;
    gm_set_u32(R(1) + 12, R(5));
    R(5) = 4;
    gm_set_u8(R(1) + 9, R(8));
    gm_set_u32(R(1) + 16, R(7));
    gm_set_u16(R(1) + 42, R(0));
    gm_set_u32(R(1) + 60, R(6));
    BL(0x801E4F10u, hle_memcpy);
    R(3) = R(1) + 24;
    R(4) = R(1) + 9;
    R(5) = 1;
    BL(0x801E4F20u, hle_memcpy);
    R(3) = R(1) + 25;
    R(4) = R(1) + 8;
    R(5) = 1;
    BL(0x801E4F30u, hle_memcpy);
    NV_R(30, gm_u32(R(1) + 16));
    R(12) = gm_u32(R(1) + 20);
    R(11) = gm_u32(R(1) + 24);
    R(10) = gm_u32(R(1) + 28);
    R(9) = gm_u32(R(1) + 32);
    R(8) = gm_u32(R(1) + 36);
    R(7) = gm_u32(R(1) + 40);
    R(6) = gm_u32(R(1) + 44);
    R(5) = gm_u32(R(1) + 48);
    R(4) = gm_u32(R(1) + 52);
    R(3) = gm_u32(R(1) + 56);
    R(0) = gm_u32(R(1) + 60);
    gm_set_u32(R(1) + 64, R(30));
    gm_set_u32(R(1) + 68, R(12));
    gm_set_u32(R(1) + 72, R(11));
    gm_set_u32(R(1) + 76, R(10));
    gm_set_u32(R(1) + 80, R(9));
    gm_set_u32(R(1) + 84, R(8));
    gm_set_u32(R(1) + 88, R(7));
    gm_set_u32(R(1) + 92, R(6));
    gm_set_u32(R(1) + 96, R(5));
    gm_set_u32(R(1) + 100, R(4));
    gm_set_u32(R(1) + 104, R(3));
    gm_set_u32(R(1) + 108, R(0));
    BL(0x801E4F94u, OSDisableInterrupts_801B1140);
    NV_R(30, R(3));
    BL(0x801E4F9Cu, OSDisableInterrupts_801B1140);
    R(4) = gm_u8(R(31) + 0);
    R(0) = gm_u8(R(31) + 1);
    R(0) = R(0) - R(4);
    NV_R(29, (uint32_t)(int8_t)R(0));
    CR0(ctx, R(29));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(31) + 8);
        R(0) = R(29) + R(0);
        NV_R(29, (uint32_t)(int8_t)R(0));
    }
    BL(0x801E4FC0u, hle_OSRestoreInterrupts);
    R(3) = gm_u32(R(31) + 8);
    R(0) = R(3) - 1;
    cr_cmp_u(ctx, 0, R(0), R(29));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 1);
        R(4) = 0;
        R(3) = gm_u32(R(31) + 4);
        R(5) = 48;
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = (int32_t)R(0) * 48;
        R(3) = R(3) + R(0);
        BL(0x801E5000u, memset_800046B4);
        R(0) = gm_u8(R(31) + 1);
        R(4) = R(1) + 64;
        R(3) = gm_u32(R(31) + 4);
        R(5) = 48;
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = (int32_t)R(0) * 48;
        R(3) = R(3) + R(0);
        BL(0x801E5020u, hle_memcpy);
        R(0) = gm_u8(R(31) + 1);
        R(3) = R(30);
        R(4) = gm_u32(R(31) + 8);
        R(6) = (uint32_t)(int8_t)R(0);
        R(4) = R(4) - 1;
        R(5) = R(6) - R(4);
        R(0) = R(6) + 1;
        R(4) = R(4) - R(6);
        R(4) = ~(R(5) | R(4));
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
        R(0) = R(0) & ~R(4);
        gm_set_u8(R(31) + 1, R(0));
        BL(0x801E5054u, hle_OSRestoreInterrupts);
        R(3) = 1;
    } else {
        R(3) = R(30);
        BL(0x801E4FD8u, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x801E5080 fn_801E5080 - called by: fn_801E65F0, fn_801EA820 */
static void wpad_e5080(GM_CTX) {
    I2_FN(0x801E5080u);
    R(9) = R(5) & 0x1Fu;
    R(8) = 22;
    R(0) = 21;
    NV_R(31, R(4));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 68;
    NV_R(29, R(5));
    R(5) = 4;
    gm_set_u32(R(1) + 8, R(6));
    gm_set_u8(R(1) + 12, R(9));
    gm_set_u32(R(1) + 64, R(8));
    gm_set_u16(R(1) + 90, R(0));
    gm_set_u32(R(1) + 108, R(7));
    BL(0x801E50D4u, hle_memcpy);
    R(3) = R(1) + 72;
    R(4) = R(1) + 12;
    R(5) = 1;
    BL(0x801E50E4u, hle_memcpy);
    R(4) = R(31);
    R(5) = R(29);
    R(3) = R(1) + 73;
    BL(0x801E50F4u, hle_memcpy);
    NV_R(31, gm_u32(R(1) + 64));
    R(12) = gm_u32(R(1) + 68);
    R(11) = gm_u32(R(1) + 72);
    R(10) = gm_u32(R(1) + 76);
    R(9) = gm_u32(R(1) + 80);
    R(8) = gm_u32(R(1) + 84);
    R(7) = gm_u32(R(1) + 88);
    R(6) = gm_u32(R(1) + 92);
    R(5) = gm_u32(R(1) + 96);
    R(4) = gm_u32(R(1) + 100);
    R(3) = gm_u32(R(1) + 104);
    R(0) = gm_u32(R(1) + 108);
    gm_set_u32(R(1) + 16, R(31));
    gm_set_u32(R(1) + 20, R(12));
    gm_set_u32(R(1) + 24, R(11));
    gm_set_u32(R(1) + 28, R(10));
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(8));
    gm_set_u32(R(1) + 40, R(7));
    gm_set_u32(R(1) + 44, R(6));
    gm_set_u32(R(1) + 48, R(5));
    gm_set_u32(R(1) + 52, R(4));
    gm_set_u32(R(1) + 56, R(3));
    gm_set_u32(R(1) + 60, R(0));
    BL(0x801E5158u, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    BL(0x801E5160u, OSDisableInterrupts_801B1140);
    R(4) = gm_u8(R(30) + 0);
    R(0) = gm_u8(R(30) + 1);
    R(0) = R(0) - R(4);
    NV_R(29, (uint32_t)(int8_t)R(0));
    CR0(ctx, R(29));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(30) + 8);
        R(0) = R(29) + R(0);
        NV_R(29, (uint32_t)(int8_t)R(0));
    }
    BL(0x801E5184u, hle_OSRestoreInterrupts);
    R(3) = gm_u32(R(30) + 8);
    R(0) = R(3) - 1;
    cr_cmp_u(ctx, 0, R(0), R(29));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1);
        R(4) = 0;
        R(3) = gm_u32(R(30) + 4);
        R(5) = 48;
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = (int32_t)R(0) * 48;
        R(3) = R(3) + R(0);
        BL(0x801E51C4u, memset_800046B4);
        R(0) = gm_u8(R(30) + 1);
        R(4) = R(1) + 16;
        R(3) = gm_u32(R(30) + 4);
        R(5) = 48;
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = (int32_t)R(0) * 48;
        R(3) = R(3) + R(0);
        BL(0x801E51E4u, hle_memcpy);
        R(0) = gm_u8(R(30) + 1);
        R(3) = R(31);
        R(4) = gm_u32(R(30) + 8);
        R(6) = (uint32_t)(int8_t)R(0);
        R(4) = R(4) - 1;
        R(5) = R(6) - R(4);
        R(0) = R(6) + 1;
        R(4) = R(4) - R(6);
        R(4) = ~(R(5) | R(4));
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
        R(0) = R(0) & ~R(4);
        gm_set_u8(R(30) + 1, R(0));
        BL(0x801E5218u, hle_OSRestoreInterrupts);
        R(3) = 1;
    } else {
        R(3) = R(31);
        BL(0x801E519Cu, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x801E5240 fn_801E5240 - called by: fn_801E5460, fn_801E65F0, fn_801E6D10 */
static void wpad_e5240(GM_CTX) {
    I2_FN(0x801E5240u);
    R(0) = 6;
    NV_R(30, R(3));
    R(3) = R(1) + 68;
    NV_R(29, R(4));
    R(4) = R(1) + 12;
    gm_set_u16(R(1) + 8, R(5));
    R(5) = 23;
    gm_set_u32(R(1) + 64, R(5));
    R(5) = 4;
    gm_set_u32(R(1) + 12, R(6));
    gm_set_u16(R(1) + 90, R(0));
    gm_set_u32(R(1) + 108, R(7));
    BL(0x801E528Cu, hle_memcpy);
    R(3) = R(1) + 72;
    R(4) = R(1) + 8;
    R(5) = 2;
    BL(0x801E529Cu, hle_memcpy);
    R(0) = gm_u16(R(1) + 8);
    gm_set_u16(R(1) + 96, R(0));
    R(12) = gm_u32(R(1) + 12);
    R(11) = gm_u32(R(1) + 64);
    R(10) = gm_u32(R(1) + 68);
    R(9) = gm_u32(R(1) + 72);
    R(8) = gm_u32(R(1) + 76);
    R(7) = gm_u32(R(1) + 80);
    R(6) = gm_u32(R(1) + 84);
    R(5) = gm_u32(R(1) + 88);
    R(4) = gm_u32(R(1) + 96);
    R(3) = gm_u32(R(1) + 104);
    R(0) = gm_u32(R(1) + 108);
    gm_set_u32(R(1) + 92, R(29));
    gm_set_u32(R(1) + 100, R(12));
    gm_set_u32(R(1) + 16, R(11));
    gm_set_u32(R(1) + 20, R(10));
    gm_set_u32(R(1) + 24, R(9));
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(7));
    gm_set_u32(R(1) + 36, R(6));
    gm_set_u32(R(1) + 40, R(5));
    gm_set_u32(R(1) + 44, R(29));
    gm_set_u32(R(1) + 48, R(4));
    gm_set_u32(R(1) + 52, R(12));
    gm_set_u32(R(1) + 56, R(3));
    gm_set_u32(R(1) + 60, R(0));
    BL(0x801E530Cu, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    BL(0x801E5314u, OSDisableInterrupts_801B1140);
    R(4) = gm_u8(R(30) + 0);
    R(0) = gm_u8(R(30) + 1);
    R(0) = R(0) - R(4);
    NV_R(29, (uint32_t)(int8_t)R(0));
    CR0(ctx, R(29));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(30) + 8);
        R(0) = R(29) + R(0);
        NV_R(29, (uint32_t)(int8_t)R(0));
    }
    BL(0x801E5338u, hle_OSRestoreInterrupts);
    R(3) = gm_u32(R(30) + 8);
    R(0) = R(3) - 1;
    cr_cmp_u(ctx, 0, R(0), R(29));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1);
        R(4) = 0;
        R(3) = gm_u32(R(30) + 4);
        R(5) = 48;
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = (int32_t)R(0) * 48;
        R(3) = R(3) + R(0);
        BL(0x801E5378u, memset_800046B4);
        R(0) = gm_u8(R(30) + 1);
        R(4) = R(1) + 16;
        R(3) = gm_u32(R(30) + 4);
        R(5) = 48;
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = (int32_t)R(0) * 48;
        R(3) = R(3) + R(0);
        BL(0x801E5398u, hle_memcpy);
        R(0) = gm_u8(R(30) + 1);
        R(3) = R(31);
        R(4) = gm_u32(R(30) + 8);
        R(6) = (uint32_t)(int8_t)R(0);
        R(4) = R(4) - 1;
        R(5) = R(6) - R(4);
        R(0) = R(6) + 1;
        R(4) = R(4) - R(6);
        R(4) = ~(R(5) | R(4));
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
        R(0) = R(0) & ~R(4);
        gm_set_u8(R(30) + 1, R(0));
        BL(0x801E53CCu, hle_OSRestoreInterrupts);
        R(3) = 1;
    } else {
        R(3) = R(31);
        BL(0x801E5350u, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x801E53F0 WPADiClearQueue - called by: fn_801E5460, fn_801E6D10 */
static void wpad_WPADiClearQueue(GM_CTX) {
    I2_FN(0x801E53F0u);
    NV_R(30, R(3));
    BL(0x801E540Cu, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(30) + 8);
    R(4) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(30) + 0, R(4));
    R(5) = (int32_t)R(0) * 48;
    R(3) = gm_u32(R(30) + 4);
    gm_set_u8(R(30) + 1, R(4));
    R(4) = 0;
    BL(0x801E5430u, memset_800046B4);
    R(3) = R(31);
    BL(0x801E5438u, hle_OSRestoreInterrupts);
}

/* 0x801E5450 fn_801E5450 - called by: fn_801731F0, fn_80173290, fn_801EDAF0, fn_801EDF40 */
static void wpad_e5450(GM_CTX) {
    gm_set_u32(D_8042AAA8, R(3));
}

/* 0x801E5460 fn_801E5460 - called by: fn_801E5460, fn_801E65F0, fn_801E6D10 */
static void wpad_e5460(GM_CTX) {
    I2_FN(0x801E5460u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, rotl32(R(3), 2) & 0xFFFFFFFCu);
    NV_R(27, R(3));
    NV_R(30, D_8039E330);
    NV_R(28, R(4));
    NV_R(29, gm_u32(R(30) + R(31)));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 1516;
        BL(0x801E549Cu, hle_WPADiClearQueue);
        cr_cmp_s(ctx, 0, (int32_t)R(28), -1);
        R(0) = 0;
        gm_set_u8(R(29) + 2445, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 2112);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = D_80343F10;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E5564u, hle_fn_801EA8F0);
                R(4) = gm_u32(R(29) + 2232);
                R(3) = R(29) + 1516;
                R(5) = gm_u8(R(29) + 2446);
                R(6) = 0;
                BL(0x801E5578u, hle_fn_801E4C50);
                R(11) = R(1) + 32;
                return;
            }
            R(4) = D_8042AAD0;
            R(3) = gm_u8(R(4) + R(27));
            cr_cmp_u(ctx, 0, R(3), 0x20u);
            R(0) = R(3) + 1;
            gm_set_u8(R(4) + R(27), R(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(29, gm_u32(R(30) + R(31)));
                R(3) = R(29) + 1516;
                BL(0x801E54E4u, hle_WPADiClearQueue);
                NV_R(30, 0x801E0000u);
                R(4) = gm_u32(R(29) + 2232);
                R(5) = gm_u8(R(29) + 2446);
                R(3) = R(29) + 1516;
                R(6) = FN_801E5460;
                BL(0x801E54FCu, hle_fn_801E4C50);
                R(0) = 1;
                NV_R(31, 0x4A40000u);
                gm_set_u8(R(29) + 2445, R(0));
                R(3) = R(29) + 1516;
                R(5) = R(31) + 240;
                R(6) = FN_801E5460;
                R(4) = 85;
                BL(0x801E551Cu, hle_fn_801E4EC0);
                R(3) = R(29) + 1516;
                R(5) = R(31) + 251;
                R(6) = FN_801E5460;
                R(4) = 0;
                BL(0x801E5530u, hle_fn_801E4EC0);
                R(3) = R(29) + 1516;
                R(4) = R(29) + 2356;
                R(6) = R(31) + 250;
                R(7) = FN_801E5460;
                R(5) = 6;
                BL(0x801E5548u, hle_fn_801E5240);
                R(11) = R(1) + 32;
                return;
            }
            R(4) = 252;
        } else {
            R(4) = 253;
        }
        gm_set_u8(R(29) + 2241, R(4));
        R(0) = 0;
        gm_set_u8(R(29) + 2448, R(4));
        gm_set_u8(R(29) + 2449, R(0));
        R(12) = gm_u32(R(29) + 2208);
        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            ctx->ctr = R(12);
            { ctx->lr = 0x801E55A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x801E55C0 fn_801E55C0 - called by: fn_801E7050 */
static void wpad_e55c0(GM_CTX) {
    I2_FN(0x801E55C0u);
    R(0) = 0x43300000u;
    NV_R(29, rotl32(R(3), 2) & 0xFFFFFFFCu);
    R(5) = gm_u32(F_1_16644eM38);
    R(6) = D_8039E330;
    gm_set_u32(R(1) + 16, R(5));
    NV_R(28, gm_u32(R(6) + R(29)));
    R(5) = gm_u32(F_8_54083eM39);
    gm_set_u32(R(1) + 8, R(5));
    NV_R(26, R(3));
    NV_R(27, gm_u32(R(28) + 2420));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = (uint32_t)(int16_t)gm_u16(R(1) + 16);
    R(11) = 0;
    gm_set_u16(R(28) + 2132, R(5));
    R(10) = 1;
    R(5) = (uint32_t)(int16_t)gm_u16(R(1) + 8);
    R(8) = 2;
    gm_set_u16(R(28) + 2134, R(5));
    R(7) = 3;
    R(12) = gm_u32(F_7_52328eM37);
    R(6) = 530;
    R(4) = gm_u8(R(28) + 2250);
    R(5) = 636;
    gm_set_u16(R(28) + 2136, R(4));
    NV_R(30, D_803A1A60);
    R(4) = (uint32_t)(int16_t)gm_u16(R(1) + 18);
    NV_R(31, D_80343E90);
    gm_set_u8(R(28) + 2138, R(11));
    R(3) = (uint32_t)(int16_t)gm_u16(R(1) + 10);
    gm_set_u16(R(28) + 2140, R(4));
    R(9) = gm_u32(F_2_38053eM37);
    gm_set_u16(R(28) + 2142, R(3));
    R(4) = gm_u8(R(28) + 2250);
    gm_set_u16(R(28) + 2144, R(4));
    gm_set_u32(R(1) + 20, R(12));
    gm_set_u32(R(1) + 12, R(9));
    R(3) = (uint32_t)(int16_t)gm_u16(R(1) + 20);
    gm_set_u8(R(28) + 2146, R(10));
    R(9) = (uint32_t)(int16_t)gm_u16(R(1) + 12);
    gm_set_u16(R(28) + 2148, R(3));
    R(4) = (uint32_t)(int16_t)gm_u16(R(1) + 22);
    gm_set_u16(R(28) + 2150, R(9));
    R(3) = (uint32_t)(int16_t)gm_u16(R(1) + 14);
    R(9) = gm_u8(R(28) + 2250);
    gm_set_u16(R(28) + 2152, R(9));
    gm_set_u8(R(28) + 2154, R(8));
    gm_set_u16(R(28) + 2156, R(4));
    gm_set_u16(R(28) + 2158, R(3));
    R(3) = gm_u8(R(28) + 2250);
    gm_set_u16(R(28) + 2160, R(3));
    gm_set_u8(R(28) + 2162, R(7));
    gm_set_u16(R(28) + 2164, R(6));
    gm_set_u16(R(28) + 2166, R(6));
    gm_set_u16(R(28) + 2168, R(6));
    gm_set_u16(R(28) + 2170, R(5));
    gm_set_u16(R(28) + 2172, R(5));
    gm_set_u16(R(28) + 2174, R(5));
    gm_set_u8(R(28) + 2177, R(11));
    gm_set_u32(R(1) + 120, R(0));
    gm_set_u32(R(1) + 128, R(0));
    gm_set_u8(R(28) + 2176, R(11));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 2272);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = D_80343F10_58;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801E5A74u, hle_fn_801EA8F0);
        } else {
            NV_R(15, 0);
            NV_R(20, 0x80000000u);
            for (;;) {
                R(0) = R(15) & 0xFFu;
                R(3) = 0;
                NV_R(16, (int32_t)R(0) * 11);
                R(5) = R(16) + 10;
                cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(5));
                R(4) = R(16);
                if (CR_BIT(ctx, 0)) {
                    R(6) = R(16) + 2;
                    R(7) = 0;
                    R(8) = 0;
                    R(9) = 0;
                    R(10) = 0;
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = R(20) - 2;
                        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
                        if (!CR_BIT(ctx, 1)) R(10) = 1;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(10), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(20) - 2;
                        cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                        if (!CR_BIT(ctx, 1)) R(9) = 1;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(16) + 0x80000000u;
                        cr_cmp_u(ctx, 0, R(0), 0x0u);
                        if (!CR_BIT(ctx, 2)) R(8) = 1;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(5) = R(16) + 10;
                        R(0) = (uint32_t)-(int32_t)R(16);
                        R(8) = R(5) & 0x80000000u;
                        R(0) = R(0) & 0x80000000u;
                        R(5) = 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(0));
                        if (CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                            if (!CR_BIT(ctx, 2)) R(5) = 0;
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                        if (!CR_BIT(ctx, 2)) R(7) = 1;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(6) + 7;
                        R(0) = R(0) - R(16);
                        R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                        ctx->ctr = R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(6));
                        if (CR_BIT(ctx, 0)) {
                            for (;;) {
                                R(6) = R(27) + R(4);
                                R(5) = gm_u8(R(27) + R(4));
                                R(0) = gm_u8(R(6) + 1);
                                R(4) = R(4) + 8;
                                R(3) = R(3) + R(5);
                                R(5) = gm_u8(R(6) + 2);
                                R(3) = R(3) + R(0);
                                R(0) = gm_u8(R(6) + 3);
                                R(3) = R(3) + R(5);
                                R(5) = gm_u8(R(6) + 4);
                                R(3) = R(3) + R(0);
                                R(0) = gm_u8(R(6) + 5);
                                R(3) = R(3) + R(5);
                                R(5) = gm_u8(R(6) + 6);
                                R(3) = R(3) + R(0);
                                R(0) = gm_u8(R(6) + 7);
                                R(3) = R(3) + R(5);
                                R(3) = R(3) + R(0);
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                    }
                    R(6) = R(16) + 10;
                    R(5) = R(27) + R(4);
                    R(0) = R(6) - R(4);
                    ctx->ctr = R(0);
                    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(6));
                    if (CR_BIT(ctx, 0)) {
                        for (;;) {
                            R(0) = gm_u8(R(5) + 0);
                            R(4) = R(4) + 1;
                            R(5) = R(5) + 1;
                            R(3) = R(3) + R(0);
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                    }
                }
                NV_R(21, R(27) + R(16));
                R(3) = R(3) + 85;
                R(0) = gm_u8(R(21) + 10);
                R(3) = R(3) & 0xFFu;
                cr_cmp_u(ctx, 0, R(3), R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = D_80343F10_2C;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x801E5878u, hle_fn_801EA8F0);
                    R(11) = gm_u8(R(21) + 2);
                    R(8) = 0;
                    R(7) = gm_u8(R(21) + 1);
                    R(5) = 1;
                    R(0) = gm_u8(R(21) + 4);
                    R(4) = rotl32(R(11), 2) & 0x300u;
                    R(7) = (uint32_t)(int16_t)R(7);
                    NV_R(17, gm_u8(R(21) + 6));
                    R(4) = R(7) |R(4);
                    NV_R(15, (uint32_t)(int16_t)R(0));
                    R(0) = rotl32(R(11), 6) & 0x300u;
                    R(12) = gm_u8(R(21) + 0);
                    R(0) = R(15) |R(0);
                    R(4) = (uint32_t)(int16_t)R(4);
                    { uint32_t a_ = R(4); R(10) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
                    R(7) = gm_u8(R(21) + 3);
                    R(9) = gm_u8(R(28) + 2250);
                    R(6) = (uint32_t)(int16_t)R(0);
                    { uint32_t a_ = R(6); R(6) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
                    NV_R(20, (uint32_t)(int16_t)R(7));
                    R(7) = rotl32(R(11), 8) & 0x300u;
                    R(0) = 2;
                    NV_R(15, 3);
                    R(3) = gm_u8(R(21) + 7);
                    NV_R(19, (uint32_t)(int16_t)R(17));
                    R(7) = R(20) |R(7);
                    NV_R(17, rotl32(R(3), 2) & 0x300u);
                    NV_R(16, gm_u8(R(21) + 9));
                    NV_R(19, R(19) |R(17));
                    R(4) = gm_u8(R(21) + 5);
                    NV_R(17, (uint32_t)(int16_t)R(16));
                    NV_R(16, rotl32(R(3), 6) & 0x300u);
                    NV_R(18, gm_u8(R(21) + 8));
                    NV_R(16, R(17) |R(16));
                    NV_R(19, (uint32_t)(int16_t)R(19));
                    R(12) = (uint32_t)(int16_t)R(12);
                    { uint32_t a_ = R(19); R(17) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
                    NV_R(21, rotl32(R(11), 4) & 0x300u);
                    NV_R(19, (uint32_t)(int16_t)R(4));
                    R(4) = rotl32(R(3), 4) & 0x300u;
                    NV_R(19, R(19) |R(4));
                    R(11) = R(12) |R(21);
                    NV_R(16, (uint32_t)(int16_t)R(16));
                    R(3) = rotl32(R(3), 8) & 0x300u;
                    { uint32_t a_ = R(16); R(12) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
                    R(4) = 4;
                    NV_R(16, (uint32_t)(int16_t)R(18));
                    gm_set_u16(R(1) + 88, R(11));
                    NV_R(16, R(16) |R(3));
                    R(3) = R(1) + 88;
                    gm_set_u16(R(1) + 90, R(10));
                    gm_set_u16(R(1) + 92, R(9));
                    gm_set_u8(R(1) + 94, R(8));
                    gm_set_u16(R(1) + 96, R(7));
                    gm_set_u16(R(1) + 98, R(6));
                    gm_set_u16(R(1) + 100, R(9));
                    gm_set_u8(R(1) + 102, R(5));
                    gm_set_u16(R(1) + 104, R(19));
                    gm_set_u16(R(1) + 106, R(17));
                    gm_set_u16(R(1) + 108, R(9));
                    gm_set_u8(R(1) + 110, R(0));
                    gm_set_u16(R(1) + 112, R(16));
                    gm_set_u16(R(1) + 114, R(12));
                    gm_set_u16(R(1) + 116, R(9));
                    gm_set_u8(R(1) + 118, R(15));
                    ctx->ctr = R(4);
                    for (;;) {
                        R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 512);
                        if (CR_BIT(ctx, 0)) {
                            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 2);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 384);
                            if (CR_BIT(ctx, 0)) {
                                gm_set_u16(R(28) + 2132, R(4));
                                R(4) = gm_u16(R(3) + 4);
                                gm_set_u16(R(28) + 2134, R(0));
                                R(0) = gm_u8(R(3) + 6);
                                gm_set_u16(R(28) + 2136, R(4));
                                gm_set_u8(R(28) + 2138, R(0));
                            }
                        }
                        R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 512);
                        if (CR_BIT(ctx, 1)) {
                            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 2);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 384);
                            if (CR_BIT(ctx, 0)) {
                                gm_set_u16(R(28) + 2140, R(4));
                                R(4) = gm_u16(R(3) + 4);
                                gm_set_u16(R(28) + 2142, R(0));
                                R(0) = gm_u8(R(3) + 6);
                                gm_set_u16(R(28) + 2144, R(4));
                                gm_set_u8(R(28) + 2146, R(0));
                            }
                        }
                        R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 512);
                        if (CR_BIT(ctx, 1)) {
                            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 2);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 384);
                            if (CR_BIT(ctx, 1)) {
                                gm_set_u16(R(28) + 2148, R(4));
                                R(4) = gm_u16(R(3) + 4);
                                gm_set_u16(R(28) + 2150, R(0));
                                R(0) = gm_u8(R(3) + 6);
                                gm_set_u16(R(28) + 2152, R(4));
                                gm_set_u8(R(28) + 2154, R(0));
                            }
                        }
                        R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 512);
                        if (CR_BIT(ctx, 0)) {
                            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 2);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 384);
                            if (CR_BIT(ctx, 1)) {
                                gm_set_u16(R(28) + 2156, R(4));
                                R(4) = gm_u16(R(3) + 4);
                                gm_set_u16(R(28) + 2158, R(0));
                                R(0) = gm_u8(R(3) + 6);
                                gm_set_u16(R(28) + 2160, R(4));
                                gm_set_u8(R(28) + 2162, R(0));
                            }
                        }
                        R(3) = R(3) + 8;
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                    break;
                }
                R(3) = D_80343F10_40;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E5A58u, hle_fn_801EA8F0);
                NV_R(15, R(15) + 1);
                cr_cmp_u(ctx, 0, R(15), 0x2u);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
        }
        LFS(31, F_0);
        NV_R(21, R(1) + 72);
        { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[29].u = ld64(base, ea_); }
        NV_R(20, R(1) + 56);
        FMR(30, 31);
        NV_R(17, R(1) + 16);
        NV_R(16, R(1) + 8);
        NV_R(15, 0);
        for (;;) {
            R(0) = rotl32(R(15), 3) & 0x7F8u;
            R(8) = rotl32(R(15), 1) & 0x1FEu;
            R(3) = R(28) + R(0);
            R(4) = (uint32_t)(int16_t)gm_u16(R(17) + R(8));
            R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 2132);
            R(6) = rotl32(R(15), 2) & 0x3FCu;
            R(9) = (uint32_t)(int16_t)gm_u16(R(3) + 2134);
            R(3) = D_80343F10_9C;
            R(0) = R(7) ^ 0x80000000u;
            gm_set_u32(R(1) + 124, R(0));
            R(5) = R(9) ^ 0x80000000u;
            R(0) = (uint32_t)(int16_t)gm_u16(R(16) + R(8));
            gm_set_u32(R(1) + 132, R(5));
            R(4) = R(7) - R(4);
            { uint32_t ea_ = (uint32_t)(R(1) + 120); ctx->f[1].u = ld64(base, ea_); }
            R(0) = R(9) - R(0);
            { uint32_t ea_ = (uint32_t)(R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
            R(4) = R(4) ^ 0x80000000u;
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 124, R(4));
            FS(3, F(1) - F(29));
            FS(2, F(0) - F(29));
            gm_set_u32(R(1) + 132, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 120); ctx->f[1].u = ld64(base, ea_); }
            { uint32_t ea_ = (uint32_t)(R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
            FS(1, F(1) - F(29));
            STFS(R(21) + R(6), 3);
            FS(0, F(0) - F(29));
            STFS(R(20) + R(6), 2);
            F(2) = frsp(F(2));
            FS(30, F(30) + F(1));
            FS(31, F(31) + F(0));
            LFS(1, R(21) + R(6));
            CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801E5B20u, hle_fn_801EA8F0);
            NV_R(15, R(15) + 1);
            cr_cmp_u(ctx, 0, R(15), 0x4u);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        LFS(0, F_0_25);
        { uint32_t ea_ = (uint32_t)(D_0_0949343); ctx->f[1].u = ld64(base, ea_); }
        FS(30, F(30) * F(0));
        FS(31, F(31) * F(0));
        BL(0x801E5B40u, atan_802E7C14);
        LFS(2, F_126_5);
        F(29) = frsp(F(1));
        LFS(0, F_1332_5);
        FS(1, F(2) + F(30));
        FS(1, F(1) / F(0));
        BL(0x801E5B58u, atan_802E7C14);
        F(0) = frsp(F(1));
        { uint32_t ea_ = (uint32_t)(D_0_0695379); ctx->f[1].u = ld64(base, ea_); }
        FS(28, F(0) - F(29));
        BL(0x801E5B68u, atan_802E7C14);
        LFS(2, F_93);
        F(29) = frsp(F(1));
        LFS(0, F_1337_4);
        FS(1, F(2) + F(31));
        FS(1, F(1) / F(0));
        BL(0x801E5B80u, atan_802E7C14);
        F(0) = frsp(F(1));
        NV_R(16, rotl32(R(26), 2) & 0xFFFFFFFCu);
        FMR(1, 28);
        NV_R(17, D_803A1A60);
        FS(29, F(0) - F(29));
        BL(0x801E5B98u, hle_tan);
        F(3) = frsp(F(1));
        LFS(2, F_M1);
        LFS(0, F_1332_5);
        FMR(1, 29);
        NV_R(15, D_803A1A60_10);
        FS(2, F(2) * F(3));
        FS(0, F(0) * F(2));
        STFS(R(17) + R(16), 0);
        BL(0x801E5BBCu, hle_tan);
        F(4) = frsp(F(1));
        LFS(3, F_M1);
        LFS(0, F_1337_4);
        FMR(1, 30);
        FMR(2, 31);
        R(3) = D_80343F10_B0;
        FS(3, F(3) * F(4));
        FS(0, F(0) * F(3));
        STFS(R(15) + R(16), 0);
        CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E5BE8u, hle_fn_801EA8F0);
        FMR(1, 28);
        R(3) = D_80343F10_D0;
        FMR(2, 29);
        CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E5BFCu, hle_fn_801EA8F0);
        LFS(1, R(17) + R(16));
        R(3) = D_80343F10_F0;
        LFS(2, R(15) + R(16));
        CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E5C10u, hle_fn_801EA8F0);
        LFS(1, F_0);
        NV_R(20, D_803A1A60_30);
        NV_R(21, D_803A1A60_20);
        LFS(0, R(1) + 72);
        LFS(5, R(17) + R(16));
        R(3) = D_80343F10_124;
        STFS(R(20) + R(16), 1);
        FS(12, F(0) + F(5));
        LFS(0, R(1) + 56);
        STFS(R(21) + R(16), 1);
        F(1) = frsp(F(1));
        LFS(11, R(15) + R(16));
        LFS(2, R(1) + 76);
        FS(4, F(1) + F(12));
        LFS(1, R(1) + 60);
        FS(0, F(0) + F(11));
        LFS(3, R(20) + R(16));
        FS(9, F(1) + F(11));
        LFS(1, R(1) + 80);
        FS(3, F(3) + F(0));
        STFS(R(21) + R(16), 4);
        FS(10, F(2) + F(5));
        FS(8, F(1) + F(5));
        LFS(2, R(21) + R(16));
        F(1) = frsp(F(3));
        FS(4, F(2) + F(10));
        STFS(R(20) + R(16), 3);
        LFS(2, R(1) + 64);
        FS(3, F(1) + F(9));
        LFS(1, R(1) + 84);
        FS(7, F(2) + F(11));
        FS(5, F(1) + F(5));
        STFS(R(21) + R(16), 4);
        F(2) = frsp(F(3));
        LFS(1, R(21) + R(16));
        STFS(R(20) + R(16), 3);
        FS(3, F(1) + F(8));
        LFS(1, R(1) + 68);
        FS(6, F(2) + F(7));
        LFS(2, F_0_25);
        FS(4, F(1) + F(11));
        STFS(R(21) + R(16), 3);
        LFS(3, R(21) + R(16));
        F(1) = frsp(F(6));
        STFS(R(20) + R(16), 6);
        FS(3, F(3) + F(5));
        FS(1, F(1) + F(4));
        STFS(R(1) + 72, 12);
        STFS(R(21) + R(16), 3);
        LFS(3, R(21) + R(16));
        STFS(R(20) + R(16), 1);
        F(1) = frsp(F(1));
        FS(3, F(3) * F(2));
        STFS(R(1) + 56, 0);
        FS(2, F(1) * F(2));
        STFS(R(21) + R(16), 3);
        STFS(R(1) + 76, 10);
        LFS(1, R(21) + R(16));
        STFS(R(1) + 60, 9);
        STFS(R(1) + 80, 8);
        STFS(R(1) + 64, 7);
        STFS(R(1) + 84, 5);
        STFS(R(1) + 68, 4);
        STFS(R(20) + R(16), 2);
        CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E5D18u, hle_fn_801EA8F0);
        NV_R(22, D_803A1A60_40);
        LFS(0, F_0);
        STFS(R(22) + R(16), 0);
        NV_R(17, R(1) + 40);
        { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[29].u = ld64(base, ea_); }
        NV_R(23, R(1) + 56);
        LFS(31, F_383_5);
        NV_R(24, R(1) + 72);
        LFS(30, F_511_5);
        NV_R(18, R(1) + 24);
        NV_R(25, R(1) + 8);
        NV_R(26, R(1) + 16);
        NV_R(15, 0);
        for (;;) {
            NV_R(19, rotl32(R(15), 2) & 0x3FCu);
            LFS(2, R(20) + R(16));
            LFS(3, R(23) + R(19));
            LFS(1, R(24) + R(19));
            LFS(0, R(21) + R(16));
            FS(2, F(3) - F(2));
            FS(0, F(1) - F(0));
            FS(1, F(2) / F(0));
            BL(0x801E5D70u, atan_802E7C14);
            R(0) = rotl32(R(15), 1) & 0x1FEu;
            F(2) = frsp(F(1));
            R(3) = (uint32_t)(int16_t)gm_u16(R(25) + R(0));
            R(0) = (uint32_t)(int16_t)gm_u16(R(26) + R(0));
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(R(1) + 124, R(3));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 132, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 120); ctx->f[1].u = ld64(base, ea_); }
            { uint32_t ea_ = (uint32_t)(R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
            FS(1, F(1) - F(29));
            STFS(R(17) + R(19), 2);
            FS(0, F(0) - F(29));
            FS(1, F(1) - F(31));
            FS(0, F(0) - F(30));
            FS(1, F(1) / F(0));
            BL(0x801E5DB4u, atan_802E7C14);
            F(2) = frsp(F(1));
            LFS(1, R(17) + R(19));
            NV_R(15, R(15) + 1);
            LFS(0, R(22) + R(16));
            cr_cmp_u(ctx, 0, R(15), 0x4u);
            STFS(R(18) + R(19), 2);
            FS(1, F(1) - F(2));
            FS(0, F(0) + F(1));
            STFS(R(22) + R(16), 0);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(4) = D_803A1A60_40;
        LFS(0, F_0_25);
        LFS(1, R(4) + R(29));
        R(3) = D_80343F10_140;
        FS(1, F(1) * F(0));
        STFS(R(4) + R(29), 1);
        CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E5DFCu, hle_fn_801EA8F0);
        NV_R(16, 0);
        NV_R(26, 0x80000000u);
        for (;;) {
            R(0) = gm_u32(R(28) + 2272);
            R(3) = R(16) & 0xFFu;
            NV_R(15, (int32_t)R(3) * 10);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(3) = 0;
            if (CR_BIT(ctx, 2)) NV_R(15, R(15) + 22);
            R(5) = R(15) + 9;
            R(4) = R(15);
            cr_cmp_s(ctx, 0, (int32_t)R(15), (int32_t)R(5));
            if (CR_BIT(ctx, 0)) {
                R(6) = R(15) + 1;
                R(7) = 0;
                R(8) = 0;
                R(9) = 0;
                R(10) = 0;
                if (!CR_BIT(ctx, 1)) {
                    R(0) = R(26) - 2;
                    cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
                    if (!CR_BIT(ctx, 1)) R(10) = 1;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(10), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(26) - 2;
                    cr_cmp_s(ctx, 0, (int32_t)R(15), (int32_t)R(0));
                    if (!CR_BIT(ctx, 1)) R(9) = 1;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(15) + 0x80000000u;
                    cr_cmp_u(ctx, 0, R(0), 0x0u);
                    if (!CR_BIT(ctx, 2)) R(8) = 1;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(15) + 9;
                    R(0) = (uint32_t)-(int32_t)R(15);
                    R(8) = R(5) & 0x80000000u;
                    R(0) = R(0) & 0x80000000u;
                    R(5) = 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                        if (!CR_BIT(ctx, 2)) R(5) = 0;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    if (!CR_BIT(ctx, 2)) R(7) = 1;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(6) + 7;
                    R(0) = R(0) - R(15);
                    R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                    ctx->ctr = R(0);
                    cr_cmp_s(ctx, 0, (int32_t)R(15), (int32_t)R(6));
                    if (CR_BIT(ctx, 0)) {
                        for (;;) {
                            R(6) = R(27) + R(4);
                            R(5) = gm_u8(R(27) + R(4));
                            R(0) = gm_u8(R(6) + 1);
                            R(4) = R(4) + 8;
                            R(3) = R(3) + R(5);
                            R(5) = gm_u8(R(6) + 2);
                            R(3) = R(3) + R(0);
                            R(0) = gm_u8(R(6) + 3);
                            R(3) = R(3) + R(5);
                            R(5) = gm_u8(R(6) + 4);
                            R(3) = R(3) + R(0);
                            R(0) = gm_u8(R(6) + 5);
                            R(3) = R(3) + R(5);
                            R(5) = gm_u8(R(6) + 6);
                            R(3) = R(3) + R(0);
                            R(0) = gm_u8(R(6) + 7);
                            R(3) = R(3) + R(5);
                            R(3) = R(3) + R(0);
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                    }
                }
                R(6) = R(15) + 9;
                R(5) = R(27) + R(4);
                R(0) = R(6) - R(4);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(6));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        R(0) = gm_u8(R(5) + 0);
                        R(4) = R(4) + 1;
                        R(5) = R(5) + 1;
                        R(3) = R(3) + R(0);
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
            NV_R(17, R(27) + R(15));
            R(3) = R(3) + 85;
            R(0) = gm_u8(R(17) + 9);
            R(3) = R(3) & 0xFFu;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = D_80343F10_154;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E5F80u, hle_fn_801EA8F0);
                R(0) = gm_u8(R(17) + 3);
                R(3) = gm_u8(R(17) + 0);
                R(0) = rotl32(R(0), 28) & 0x3u;
                R(0) = (rotl32(R(3), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(28) + 2164, R(0));
                R(0) = gm_u8(R(17) + 3);
                R(3) = gm_u8(R(17) + 1);
                R(0) = rotl32(R(0), 30) & 0x3u;
                R(0) = (rotl32(R(3), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(28) + 2166, R(0));
                R(0) = gm_u8(R(17) + 3);
                R(3) = gm_u8(R(17) + 2);
                R(0) = R(0) & 0x3u;
                R(0) = (rotl32(R(3), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(28) + 2168, R(0));
                R(0) = gm_u8(R(17) + 7);
                R(3) = gm_u8(R(17) + 4);
                R(0) = rotl32(R(0), 28) & 0x3u;
                R(0) = (rotl32(R(3), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(28) + 2170, R(0));
                R(0) = gm_u8(R(17) + 7);
                R(3) = gm_u8(R(17) + 5);
                R(0) = rotl32(R(0), 30) & 0x3u;
                R(0) = (rotl32(R(3), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(28) + 2172, R(0));
                R(0) = gm_u8(R(17) + 7);
                R(3) = gm_u8(R(17) + 6);
                R(0) = R(0) & 0x3u;
                R(0) = (rotl32(R(3), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(28) + 2174, R(0));
                R(0) = gm_u8(R(17) + 8);
                R(0) = R(0) & 0x7Fu;
                gm_set_u8(R(28) + 2177, R(0));
                R(0) = gm_u8(R(17) + 8);
                R(0) = R(0) & 0x80u;
                gm_set_u8(R(28) + 2176, R(0));
                break;
            }
            R(3) = D_80343F10_160;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801E6020u, hle_fn_801EA8F0);
            NV_R(16, R(16) + 1);
            cr_cmp_u(ctx, 0, R(16), 0x2u);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(4) = (uint32_t)(int16_t)gm_u16(R(28) + 2164);
        R(3) = D_80343F10_170;
        R(5) = (uint32_t)(int16_t)gm_u16(R(28) + 2166);
        R(6) = (uint32_t)(int16_t)gm_u16(R(28) + 2168);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E6044u, hle_fn_801EA8F0);
        R(4) = (uint32_t)(int16_t)gm_u16(R(28) + 2170);
        R(3) = D_80343F10_198;
        R(5) = (uint32_t)(int16_t)gm_u16(R(28) + 2172);
        R(6) = (uint32_t)(int16_t)gm_u16(R(28) + 2174);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E605Cu, hle_fn_801EA8F0);
        R(4) = gm_u8(R(28) + 2177);
        R(3) = D_80343F10_1C0;
        R(5) = gm_u8(R(28) + 2176);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E6070u, hle_fn_801EA8F0);
    }
    R(11) = R(1) + 208;
}

/* 0x801E60B0 fn_801E60B0 - called by: fn_801E7050 */
static void wpad_e60b0(GM_CTX) {
    I2_FN(0x801E60B0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    R(5) = D_8039E330;
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(5) + R(0)));
    NV_R(31, D_80343E90);
    R(0) = 0 - 1;
    R(5) = gm_u32(R(30) + 2420);
    if (CR_BIT(ctx, 2)) {
        R(6) = 253;
        gm_set_u8(R(30) + 2241, R(6));
        R(4) = 0;
        gm_set_u8(R(30) + 2448, R(6));
        gm_set_u8(R(30) + 2449, R(4));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = D_8042AADC;
            R(4) = gm_u8(R(4) + R(3));
            gm_set_u8(R(30) + 2241, R(4));
        } else {
            R(6) = 252;
            gm_set_u8(R(30) + 2241, R(6));
            R(4) = 0;
            gm_set_u8(R(30) + 2448, R(6));
            gm_set_u8(R(30) + 2449, R(4));
        }
    }
    R(4) = D_8042AAD8;
    R(3) = gm_u8(R(4) + R(3));
    gm_set_u8(R(30) + 2242, R(3));
    R(3) = gm_u8(R(30) + 2241);
    R(3) = R(3) + 255;
    R(3) = R(3) & 0xFFu;
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    if (!CR_BIT(ctx, 1)) {
        R(6) = 0;
        R(4) = 0;
        R(3) = 0x80000000u;
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(10) = R(4) + 14;
            R(7) = R(4);
            cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(10));
            R(8) = 0;
            if (CR_BIT(ctx, 0)) {
                R(11) = R(4) + 6;
                R(12) = 0;
                NV_R(28, 0);
                NV_R(27, 0);
                NV_R(26, 0);
                if (!CR_BIT(ctx, 1)) {
                    R(9) = R(3) - 2;
                    cr_cmp_s(ctx, 0, (int32_t)R(10), (int32_t)R(9));
                    if (!CR_BIT(ctx, 1)) NV_R(26, 1);
                }
                cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(9) = R(3) - 2;
                    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(9));
                    if (!CR_BIT(ctx, 1)) NV_R(27, 1);
                }
                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(9) = R(4) + 0x80000000u;
                    cr_cmp_u(ctx, 0, R(9), 0x0u);
                    if (!CR_BIT(ctx, 2)) NV_R(28, 1);
                }
                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(10) = R(4) + 14;
                    R(9) = (uint32_t)-(int32_t)R(4);
                    NV_R(26, R(10) & 0x80000000u);
                    R(9) = R(9) & 0x80000000u;
                    R(10) = 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(9));
                    if (CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                        if (!CR_BIT(ctx, 2)) R(10) = 0;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(10), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = 1;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(9) = R(11) + 7;
                    R(9) = R(9) - R(4);
                    R(9) = rotl32(R(9), 29) & 0x1FFFFFFFu;
                    ctx->ctr = R(9);
                    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(11));
                    if (CR_BIT(ctx, 0)) {
                        for (;;) {
                            R(11) = R(5) + R(7);
                            R(10) = gm_u8(R(5) + R(7));
                            R(9) = gm_u8(R(11) + 1);
                            R(7) = R(7) + 8;
                            R(8) = R(8) + R(10);
                            R(10) = gm_u8(R(11) + 2);
                            R(8) = R(8) + R(9);
                            R(9) = gm_u8(R(11) + 3);
                            R(8) = R(8) + R(10);
                            R(10) = gm_u8(R(11) + 4);
                            R(8) = R(8) + R(9);
                            R(9) = gm_u8(R(11) + 5);
                            R(8) = R(8) + R(10);
                            R(10) = gm_u8(R(11) + 6);
                            R(8) = R(8) + R(9);
                            R(9) = gm_u8(R(11) + 7);
                            R(8) = R(8) + R(10);
                            R(8) = R(8) + R(9);
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                    }
                }
                R(11) = R(4) + 14;
                R(10) = R(5) + R(7);
                R(9) = R(11) - R(7);
                ctx->ctr = R(9);
                cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(11));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        R(9) = gm_u8(R(10) + 0);
                        R(7) = R(7) + 1;
                        R(10) = R(10) + 1;
                        R(8) = R(8) + R(9);
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
            R(10) = R(5) + R(4);
            R(9) = R(8) + 85;
            R(7) = gm_u8(R(10) + 14);
            R(9) = R(9) & 0xFFu;
            cr_cmp_u(ctx, 0, R(9), R(7));
            if (CR_BIT(ctx, 2)) {
                R(8) = R(8) + 170;
                R(7) = gm_u8(R(10) + 15);
                R(8) = R(8) & 0xFFu;
                cr_cmp_u(ctx, 0, R(8), R(7));
                if (CR_BIT(ctx, 2)) R(0) = R(4);
            }
            R(6) = R(6) + 1;
            R(4) = R(4) + 16;
            cr_cmp_s(ctx, 0, (int32_t)R(6), 2);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = gm_u8(R(30) + 2241);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(0) + R(5);
                R(4) = gm_u8(R(5) + R(0));
                R(0) = gm_u8(R(3) + 3);
                R(0) = rotl32(R(0), 28) & 0x3u;
                R(0) = (rotl32(R(4), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(30) + 2190, R(0));
                R(0) = gm_u8(R(3) + 3);
                R(4) = gm_u8(R(3) + 1);
                R(0) = rotl32(R(0), 30) & 0x3u;
                R(0) = (rotl32(R(4), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(30) + 2192, R(0));
                R(0) = gm_u8(R(3) + 3);
                R(4) = gm_u8(R(3) + 2);
                R(0) = R(0) & 0x3u;
                R(0) = (rotl32(R(4), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(30) + 2194, R(0));
                R(0) = gm_u8(R(3) + 7);
                R(4) = gm_u8(R(3) + 4);
                R(0) = rotl32(R(0), 28) & 0x3u;
                R(0) = (rotl32(R(4), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(30) + 2196, R(0));
                R(0) = gm_u8(R(3) + 7);
                R(4) = gm_u8(R(3) + 5);
                R(0) = rotl32(R(0), 30) & 0x3u;
                R(0) = (rotl32(R(4), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(30) + 2198, R(0));
                R(0) = gm_u8(R(3) + 7);
                R(4) = gm_u8(R(3) + 6);
                R(0) = R(0) & 0x3u;
                R(0) = (rotl32(R(4), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
                gm_set_u16(R(30) + 2200, R(0));
                R(0) = gm_u8(R(3) + 8);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2182, R(0));
                R(0) = gm_u8(R(3) + 9);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2180, R(0));
                R(0) = gm_u8(R(3) + 11);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2188, R(0));
                R(0) = gm_u8(R(3) + 12);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2186, R(0));
                R(0) = gm_u8(R(30) + 2321);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(3) + 10);
                    R(0) = (uint32_t)(int8_t)R(0);
                    gm_set_u16(R(30) + 2178, R(0));
                    R(0) = gm_u8(R(3) + 13);
                    R(0) = (uint32_t)(int8_t)R(0);
                    gm_set_u16(R(30) + 2184, R(0));
                }
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2190);
                R(3) = D_80343F10_1F0;
                R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 2192);
                R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 2194);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E6420u, hle_fn_801EA8F0);
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2196);
                R(3) = D_80343F10_220;
                R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 2198);
                R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 2200);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E6438u, hle_fn_801EA8F0);
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2178);
                R(3) = D_80343F10_250;
                R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 2182);
                R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 2180);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E6450u, hle_fn_801EA8F0);
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2184);
                R(3) = D_80343F10_278;
                R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 2188);
                R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 2186);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E6468u, hle_fn_801EA8F0);
            } else {
                R(3) = D_80343F10_1DC;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E6314u, hle_fn_801EA8F0);
                R(3) = 512;
                gm_set_u16(R(30) + 2190, R(3));
                R(0) = 716;
                gm_set_u16(R(30) + 2192, R(3));
                gm_set_u16(R(30) + 2194, R(3));
                gm_set_u16(R(30) + 2196, R(0));
                gm_set_u16(R(30) + 2198, R(0));
                gm_set_u16(R(30) + 2200, R(0));
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u8(R(5) + R(0));
                R(3) = R(0) + R(5);
                R(0) = (uint32_t)(int8_t)R(4);
                gm_set_u16(R(30) + 2182, R(0));
                R(0) = gm_u8(R(3) + 1);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2180, R(0));
                R(0) = gm_u8(R(3) + 3);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2188, R(0));
                R(0) = gm_u8(R(3) + 4);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2186, R(0));
                R(0) = gm_u8(R(3) + 6);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2194, R(0));
                R(0) = gm_u8(R(3) + 7);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2192, R(0));
                R(0) = gm_u8(R(3) + 9);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2200, R(0));
                R(0) = gm_u8(R(3) + 10);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(30) + 2198, R(0));
                R(0) = gm_u8(R(30) + 2321);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(3) + 2);
                    R(0) = (uint32_t)(int8_t)R(0);
                    gm_set_u16(R(30) + 2178, R(0));
                    R(0) = gm_u8(R(3) + 5);
                    R(0) = (uint32_t)(int8_t)R(0);
                    gm_set_u16(R(30) + 2184, R(0));
                    R(0) = gm_u8(R(3) + 8);
                    R(0) = (uint32_t)(int8_t)R(0);
                    gm_set_u16(R(30) + 2190, R(0));
                    R(0) = gm_u8(R(3) + 11);
                    R(0) = (uint32_t)(int8_t)R(0);
                    gm_set_u16(R(30) + 2196, R(0));
                    R(0) = gm_u8(R(3) + 12);
                    gm_set_u8(R(30) + 2202, R(0));
                    R(0) = gm_u8(R(3) + 13);
                    gm_set_u8(R(30) + 2203, R(0));
                }
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2178);
                R(3) = D_80343F10_2A0;
                R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 2182);
                R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 2180);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E6534u, hle_fn_801EA8F0);
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2184);
                R(3) = D_80343F10_2C8;
                R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 2188);
                R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 2186);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E654Cu, hle_fn_801EA8F0);
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2190);
                R(3) = D_80343F10_2F0;
                R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 2194);
                R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 2192);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E6564u, hle_fn_801EA8F0);
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 2196);
                R(3) = D_80343F10_318;
                R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 2200);
                R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 2198);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E657Cu, hle_fn_801EA8F0);
                R(4) = gm_u8(R(30) + 2202);
                R(3) = D_80343F10_340;
                R(5) = gm_u8(R(30) + 2203);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E6590u, hle_fn_801EA8F0);
            }
        }
    }
    R(4) = gm_u8(R(30) + 2241);
    cr_cmp_u(ctx, 0, R(4), 0x3u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(30) + 2432);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 32;
            return;
        }
    }
    R(12) = gm_u32(R(30) + 2204);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 2208);
        cr_cmp_u(ctx, 0, R(12), R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            ctx->ctr = R(12);
            { ctx->lr = 0x801E65CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u32(R(30) + 2204, R(0));
        }
    }
    R(11) = R(1) + 32;
}

/* 0x801E65F0 fn_801E65F0 - called by: fn_801E7050 */
static void wpad_e65f0(GM_CTX) {
    I2_FN(0x801E65F0u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = D_8039E330;
    NV_R(26, R(3));
    NV_R(28, gm_u32(R(5) + R(0)));
    NV_R(30, D_80343E90);
    NV_R(29, gm_u32(R(28) + 2420));
    NV_R(27, R(28) + 1516);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 252;
        gm_set_u8(R(28) + 2241, R(3));
        R(0) = 0;
        gm_set_u8(R(28) + 2242, R(0));
        gm_set_u8(R(28) + 2448, R(3));
        gm_set_u8(R(28) + 2449, R(0));
    } else {
        R(4) = gm_u8(R(29) + 5);
        R(3) = D_80343F10_358;
        R(5) = gm_u8(R(29) + 0);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E6644u, hle_fn_801EA8F0);
        R(4) = D_8042AAD4;
        R(0) = 0;
        gm_set_u8(R(4) + R(26), R(0));
        NV_R(31, D_8042AAD8);
        R(0) = gm_u8(R(29) + 4);
        gm_set_u8(R(31) + R(26), R(0));
        R(0) = gm_u8(R(29) + 5);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = D_8042AADC;
            R(0) = 1;
            gm_set_u8(R(3) + R(26), R(0));
            NV_R(29, R(3) + R(26));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                R(3) = D_8042AADC;
                R(0) = 2;
                gm_set_u8(R(3) + R(26), R(0));
                NV_R(29, R(3) + R(26));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                if (CR_BIT(ctx, 2)) {
                    BL(0x801E66C0u, hle_fn_801EFEF0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(3) = 251;
                    if (!CR_BIT(ctx, 2)) R(3) = 3;
                    R(0) = D_8042AADC;
                    gm_set_u8(R(26) + R(0), R(3));
                    NV_R(29, R(0) + R(26));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                    if (CR_BIT(ctx, 2)) {
                        BL(0x801E66E4u, fn_801DDA50);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        R(3) = 251;
                        if (!CR_BIT(ctx, 2)) R(3) = 4;
                        R(0) = D_8042AADC;
                        gm_set_u8(R(26) + R(0), R(3));
                        NV_R(29, R(0) + R(26));
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
                        if (CR_BIT(ctx, 2)) {
                            BL(0x801E6708u, fn_801DDA60);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            R(3) = 251;
                            if (!CR_BIT(ctx, 2)) R(3) = 16;
                            R(0) = D_8042AADC;
                            gm_set_u8(R(26) + R(0), R(3));
                            NV_R(29, R(0) + R(26));
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(__OSINIPL);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u8(R(29) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        BL(0x801E6770u, fn_801DDA70);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                        R(3) = 251;
                                        if (!CR_BIT(ctx, 2)) R(3) = 17;
                                        R(0) = D_8042AADC;
                                        gm_set_u8(R(26) + R(0), R(3));
                                        NV_R(29, R(0) + R(26));
                                    } else {
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                                        if (CR_BIT(ctx, 2)) {
                                            BL(0x801E6794u, fn_801DDA80);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                            R(3) = 251;
                                            if (!CR_BIT(ctx, 2)) R(3) = 18;
                                            R(0) = D_8042AADC;
                                            gm_set_u8(R(26) + R(0), R(3));
                                            NV_R(29, R(0) + R(26));
                                        } else {
                                            R(3) = D_8042AADC;
                                            R(0) = 251;
                                            gm_set_u8(R(3) + R(26), R(0));
                                            NV_R(29, R(3) + R(26));
                                        }
                                    }
                                } else {
                                    R(3) = D_8042AADC;
                                    R(0) = 1;
                                    NV_R(29, R(3) + R(26));
                                    gm_set_u8(R(31) + R(26), R(0));
                                    R(3) = 2;
                                    gm_set_u8(R(29) + 0, R(3));
                                    gm_set_u8(R(4) + R(26), R(0));
                                }
                            } else {
                                R(3) = D_8042AADC;
                                R(0) = 251;
                                gm_set_u8(R(3) + R(26), R(0));
                                NV_R(29, R(3) + R(26));
                            }
                        }
                    }
                }
            }
        }
        R(0) = gm_u8(R(29) + 0);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(31) + R(26));
            R(0) = R(3) + 255;
            R(0) = R(0) & 0xFFu;
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 1)) {
                R(0) = 252;
                gm_set_u8(R(29) + 0, R(0));
            }
        }
        R(4) = gm_u8(R(29) + 0);
        R(3) = D_80343F10_370;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E6810u, hle_fn_801EA8F0);
        R(4) = gm_u8(R(31) + R(26));
        R(3) = D_80343F10_37C;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E6820u, hle_fn_801EA8F0);
        R(4) = gm_u8(R(28) + 2448);
        R(3) = D_80343F10_388;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E6830u, hle_fn_801EA8F0);
        R(0) = gm_u8(R(28) + 2449);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int go1 = 0;
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            R(3) = gm_u8(R(28) + 2448);
            R(0) = gm_u8(R(29) + 0);
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                R(0) = gm_u8(R(28) + 2321);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = D_80343F10_394;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x801E6864u, hle_fn_801EA8F0);
                    R(0) = 1;
                    gm_set_u8(R(28) + 2321, R(0));
                }
            }
        }
        if (go1) {
            R(3) = D_80343F10_3A8;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801E687Cu, hle_fn_801EA8F0);
            R(0) = 0;
            gm_set_u8(R(28) + 2321, R(0));
        }
        R(3) = gm_u8(R(29) + 0);
        R(0) = 0;
        gm_set_u8(R(28) + 2448, R(3));
        gm_set_u8(R(28) + 2449, R(0));
        R(3) = gm_u8(R(29) + 0);
        R(0) = R(3) + 5;
        R(0) = R(0) & 0xFFu;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 1)) {
            R(0) = R(3) + 255;
            R(0) = R(0) & 0xFFu;
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (!CR_BIT(ctx, 1)) {
                R(0) = 1;
            } else {
                R(0) = R(3) + 239;
                R(0) = R(0) & 0xFFu;
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 1)) {
                    R(0) = 0;
                } else {
                    R(0) = 1;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 3;
                gm_set_u8(R(28) + 2445, R(0));
                R(3) = R(26);
                BL(0x801E692Cu, hle_fn_801E9E20);
            } else {
                R(0) = 2;
                gm_set_u8(R(28) + 2445, R(0));
                R(3) = R(26);
                BL(0x801E6918u, hle_fn_801E9730);
            }
            NV_R(30, 0x4A40000u);
            NV_R(26, 0x801E0000u);
            R(3) = R(27);
            R(4) = 170;
            R(5) = R(30) + 240;
            R(6) = FN_801E5460;
            BL(0x801E6948u, hle_fn_801E4EC0);
            R(3) = R(27);
            R(4) = R(28) + 2324;
            R(6) = R(30) + 64;
            R(7) = FN_801E5460;
            R(5) = 6;
            BL(0x801E6960u, hle_fn_801E5080);
            R(3) = R(27);
            R(4) = R(28) + 2330;
            R(6) = R(30) + 70;
            R(7) = FN_801E5460;
            R(5) = 6;
            BL(0x801E6978u, hle_fn_801E5080);
            R(3) = R(27);
            R(4) = R(28) + 2336;
            R(6) = R(30) + 76;
            R(7) = FN_801E5460;
            R(5) = 4;
            BL(0x801E6990u, hle_fn_801E5080);
            R(0) = gm_u8(R(29) + 0);
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(27);
                R(5) = R(30) + 241;
                R(6) = FN_801E5460;
                R(4) = 170;
                BL(0x801E69B0u, hle_fn_801E4EC0);
                R(3) = R(27);
                R(5) = R(30) + 241;
                R(6) = FN_801E5460;
                R(4) = 170;
                BL(0x801E69C4u, hle_fn_801E4EC0);
                R(3) = R(27);
                R(5) = R(30) + 241;
                R(6) = FN_801E5460;
                R(4) = 170;
                BL(0x801E69D8u, hle_fn_801E4EC0);
            }
            R(5) = 0x4A40000u;
            R(7) = gm_u32(R(28) + 2208);
            R(6) = R(5) + 32;
            R(3) = R(27);
            R(4) = R(28) + 2356;
            R(5) = 32;
            BL(0x801E69F4u, hle_fn_801E5240);
        } else {
            gm_set_u8(R(28) + 2241, R(3));
            R(0) = gm_u8(R(31) + R(26));
            gm_set_u8(R(28) + 2242, R(0));
            R(12) = gm_u32(R(28) + 2208);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26);
                R(4) = gm_u8(R(28) + 2241);
                ctx->ctr = R(12);
                { ctx->lr = 0x801E68D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x801E6A30 fn_801E6A30 - called by: fn_801E7050 */
static void wpad_e6a30(GM_CTX) {
    I2_FN(0x801E6A30u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_8039E330;
    R(9) = 0;
    NV_R(30, R(5));
    NV_R(31, gm_u32(R(6) + R(0)));
    R(4) = gm_u32(R(31) + 2420);
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(5), 2) & 0x3FCu;
        R(4) = 0 - 4;
        R(3) = R(31) + R(0);
        gm_set_u32(R(3) + 56, R(4));
    } else {
        R(0) = 2;
        R(8) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(7) = R(4) + R(8);
            R(6) = gm_u8(R(4) + R(8));
            R(3) = gm_u8(R(7) + 1);
            R(8) = R(8) + 7;
            R(9) = R(9) + R(6);
            R(0) = gm_u8(R(7) + 2);
            R(9) = R(9) + R(3);
            R(3) = gm_u8(R(7) + 3);
            R(9) = R(9) + R(0);
            R(0) = gm_u8(R(7) + 4);
            R(9) = R(9) + R(3);
            R(3) = gm_u8(R(7) + 5);
            R(9) = R(9) + R(0);
            R(0) = gm_u8(R(7) + 6);
            R(9) = R(9) + R(3);
            R(7) = R(4) + R(8);
            R(6) = gm_u8(R(4) + R(8));
            R(9) = R(9) + R(0);
            R(3) = gm_u8(R(7) + 1);
            R(8) = R(8) + 7;
            R(9) = R(9) + R(6);
            R(0) = gm_u8(R(7) + 2);
            R(9) = R(9) + R(3);
            R(3) = gm_u8(R(7) + 3);
            R(9) = R(9) + R(0);
            R(0) = gm_u8(R(7) + 4);
            R(9) = R(9) + R(3);
            R(3) = gm_u8(R(7) + 5);
            R(9) = R(9) + R(0);
            R(0) = gm_u8(R(7) + 6);
            R(9) = R(9) + R(3);
            R(7) = R(4) + R(8);
            R(6) = gm_u8(R(4) + R(8));
            R(9) = R(9) + R(0);
            R(3) = gm_u8(R(7) + 1);
            R(8) = R(8) + 7;
            R(9) = R(9) + R(6);
            R(0) = gm_u8(R(7) + 2);
            R(9) = R(9) + R(3);
            R(3) = gm_u8(R(7) + 3);
            R(9) = R(9) + R(0);
            R(0) = gm_u8(R(7) + 4);
            R(9) = R(9) + R(3);
            R(3) = gm_u8(R(7) + 5);
            R(9) = R(9) + R(0);
            R(0) = gm_u8(R(7) + 6);
            R(9) = R(9) + R(3);
            R(9) = R(9) + R(0);
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
        R(6) = R(8) + R(4);
        R(0) = gm_u8(R(4) + R(8));
        R(3) = gm_u8(R(6) + 1);
        R(9) = R(9) + R(0);
        R(0) = gm_u8(R(6) + 2);
        R(9) = R(9) + R(3);
        R(3) = gm_u8(R(6) + 3);
        R(9) = R(9) + R(0);
        R(0) = gm_u8(R(6) + 4);
        R(9) = R(9) + R(3);
        R(3) = gm_u8(R(4) + 47);
        R(9) = R(9) + R(0);
        R(0) = R(9) + 85;
        R(0) = R(0) & 0xFFu;
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(5), 2) & 0x3FCu;
            R(4) = 0 - 4;
            R(3) = R(31) + R(0);
            gm_set_u32(R(3) + 56, R(4));
        } else {
            R(3) = R(31);
            R(5) = 56;
            BL(0x801E6B84u, hle_memcpy);
            R(0) = rotl32(R(30), 2) & 0x3FCu;
            R(4) = 0;
            R(3) = R(31) + R(0);
            gm_set_u32(R(3) + 56, R(4));
        }
    }
}

/* 0x801E6BE0 fn_801E6BE0 - called by: fn_801E0CE0 */
static void wpad_e6be0(GM_CTX) {
    I2_FN(0x801E6BE0u);
    R(5) = gm_u8(R(4) + 0);
    NV_R(30, rotl32(R(3), 2) & 0x3FCu);
    NV_R(25, R(3));
    R(0) = R(5) + 224;
    NV_R(31, D_8039E330);
    R(0) = R(0) & 0xFFu;
    NV_R(29, gm_u32(R(31) + R(30)));
    cr_cmp_u(ctx, 0, R(0), 0x1Fu);
    NV_R(26, R(4));
    NV_R(27, 0);
    if (CR_BIT(ctx, 1)) {
        NV_R(27, 0 - 1);
    } else {
        BL(0x801E6C28u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(31) + R(30));
        NV_R(28, R(3));
        R(5) = gm_u8(R(26) + 0);
        R(0) = gm_u8(R(4) + 2248);
        cr_cmp_u(ctx, 0, R(5), 0x3Eu);
        R(0) = (int32_t)R(0) * 96;
        R(3) = R(4) + R(0);
        NV_R(24, R(3) + 160);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(5), 0x3Fu);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(24);
                R(4) = 0;
                R(5) = 96;
                BL(0x801E6C64u, memset_800046B4);
            }
        }
        R(4) = gm_u8(R(26) + 0);
        R(6) = D_80343E90;
        R(3) = R(25);
        R(0) = R(4) - 32;
        R(4) = R(26);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = R(24);
        R(12) = gm_u32(R(6) + R(0));
        ctx->ctr = R(12);
        { ctx->lr = 0x801E6C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(29) + 2268);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0 - 4;
            gm_set_u8(R(24) + 41, R(0));
        }
        R(0) = gm_u8(R(26) + 0);
        cr_cmp_u(ctx, 0, R(0), 0x3Eu);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x3Fu);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + R(30));
                R(0) = gm_u8(R(3) + 2248);
                R(0) = cntlzw(R(0));
                R(0) = rotl32(R(0), 27) & 0xFFu;
                gm_set_u8(R(3) + 2248, R(0));
            }
        }
        R(3) = R(28);
        BL(0x801E6CD4u, hle_OSRestoreInterrupts);
        R(3) = R(25);
        BL(0x801E6CDCu, hle_fn_801E1B70);
        R(3) = R(25);
        BL(0x801E6CE4u, hle_fn_801E1C90);
    }
    R(11) = R(1) + 48;
    R(3) = R(27);
}

/* 0x801E6D10 fn_801E6D10 - called by: the table at 80343E90 */
static void wpad_e6d10(GM_CTX) {
    I2_FN(0x801E6D10u);
    NV_R(30, rotl32(R(3), 2) & 0x3FCu);
    NV_R(31, D_8039E330);
    R(6) = 0x80340000u;
    NV_R(29, gm_u32(R(31) + R(30)));
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, gm_u32(R(29) + 2112));
    R(3) = D_803442C8;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E6D54u, hle_fn_801EA8F0);
    BL(0x801E6D58u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(29) + 2268);
    NV_R(28, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(25) + 3);
        R(3) = 0;
        R(0) = R(0) & 0x2u;
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        gm_set_u32(R(29) + 2112, R(0));
        R(0) = gm_u8(R(25) + 3);
        R(0) = R(0) & 0x1u;
        gm_set_u32(R(29) + 2116, R(0));
        R(0) = gm_u8(R(25) + 3);
        R(0) = rotl32(R(0), 28) & 0xFu;
        gm_set_u8(R(29) + 2125, R(0));
        gm_set_u8(R(29) + 2126, R(3));
        R(0) = gm_u8(R(25) + 5);
        R(0) = R(0) & 0xF0u;
        gm_set_u8(R(29) + 2127, R(0));
        R(0) = gm_u8(R(25) + 1);
        R(0) = rotl32(R(0), 25) & 0x1u;
        gm_set_u32(R(29) + 2120, R(0));
        R(0) = gm_u8(R(25) + 3);
        R(0) = rotl32(R(0), 29) & 0x1u;
        gm_set_u32(R(29) + 2104, R(0));
        R(0) = gm_u8(R(25) + 3);
        R(0) = rotl32(R(0), 30) & 0x1u;
        gm_set_u32(R(29) + 2108, R(0));
        R(0) = gm_u8(R(29) + 2241);
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(25) + 6);
            cr_cmp_u(ctx, 0, R(0), 0x55u);
            if (CR_BIT(ctx, 0)) {
                cr_cmp_u(ctx, 0, R(0), 0x44u);
                if (CR_BIT(ctx, 0)) {
                    cr_cmp_u(ctx, 0, R(0), 0x33u);
                    if (CR_BIT(ctx, 0)) {
                        cr_cmp_u(ctx, 0, R(0), 0x3u);
                        if (CR_BIT(ctx, 0)) {
                            gm_set_u8(R(29) + 2124, R(3));
                        } else {
                            R(0) = 1;
                            gm_set_u8(R(29) + 2124, R(0));
                        }
                    } else {
                        R(0) = 2;
                        gm_set_u8(R(29) + 2124, R(0));
                    }
                } else {
                    R(0) = 3;
                    gm_set_u8(R(29) + 2124, R(0));
                }
            } else {
                R(0) = 4;
                gm_set_u8(R(29) + 2124, R(0));
            }
        } else {
            R(0) = gm_u8(R(29) + 2447);
            gm_set_u8(R(29) + 2124, R(0));
        }
        R(0) = gm_u32(R(29) + 2112);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(29) + 2241, R(0));
            R(3) = R(29) + 1516;
            gm_set_u8(R(29) + 2242, R(0));
            BL(0x801E6F30u, hle_WPADiClearQueue);
            R(4) = gm_u32(R(29) + 2232);
            R(3) = R(29) + 1516;
            R(5) = gm_u8(R(29) + 2446);
            R(6) = 0;
            BL(0x801E6F44u, hle_fn_801E4C50);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(29) + 2449, R(0));
                R(0) = 300;
                gm_set_u16(R(29) + 2450, R(0));
                R(12) = gm_u32(R(29) + 2208);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(24);
                    R(4) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801E6F78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = D_803442DC;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E6E64u, hle_fn_801EA8F0);
                R(4) = D_8042AAD0;
                NV_R(22, 0);
                gm_set_u8(R(4) + R(24), R(22));
                R(0) = rotl32(R(24), 2) & 0x3FCu;
                R(3) = D_8039E330;
                NV_R(21, gm_u32(R(3) + R(0)));
                NV_R(20, gm_u32(R(29) + 2208));
                R(3) = R(21) + 1516;
                BL(0x801E6E8Cu, hle_WPADiClearQueue);
                NV_R(23, 0x801E0000u);
                R(4) = gm_u32(R(21) + 2232);
                R(5) = gm_u8(R(21) + 2446);
                R(3) = R(21) + 1516;
                R(6) = FN_801E5460;
                BL(0x801E6EA4u, hle_fn_801E4C50);
                R(0) = 1;
                NV_R(27, 0x4A40000u);
                gm_set_u8(R(21) + 2445, R(0));
                R(3) = R(21) + 1516;
                R(5) = R(27) + 240;
                R(6) = FN_801E5460;
                R(4) = 85;
                BL(0x801E6EC4u, hle_fn_801E4EC0);
                R(3) = R(21) + 1516;
                R(5) = R(27) + 251;
                R(6) = FN_801E5460;
                R(4) = 0;
                BL(0x801E6ED8u, hle_fn_801E4EC0);
                R(3) = R(21) + 1516;
                R(4) = R(21) + 2356;
                R(6) = R(27) + 250;
                R(7) = FN_801E5460;
                R(5) = 6;
                BL(0x801E6EF0u, hle_fn_801E5240);
                R(0) = 255;
                gm_set_u8(R(29) + 2241, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(20), 0);
                gm_set_u8(R(29) + 2242, R(22));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = R(20);
                    R(3) = R(24);
                    R(4) = 255;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801E6F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        R(3) = gm_u32(R(29) + 2128);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(29) + 2104;
            R(5) = 24;
            BL(0x801E6F90u, hle_memcpy);
            R(0) = 0;
            gm_set_u32(R(29) + 2128, R(0));
        }
        R(4) = gm_u32(R(31) + R(30));
        R(3) = R(26);
        R(5) = 96;
        R(0) = gm_u8(R(4) + 2248);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        R(0) = (int32_t)R(0) * 96;
        R(4) = R(4) + R(0);
        R(4) = R(4) + 160;
        BL(0x801E6FC0u, hle_memcpy);
        R(0) = gm_u8(R(25) + 2);
        R(3) = gm_u8(R(25) + 1);
        R(3) = (rotl32(R(0), 8) & 0xFF00u) | (R(3) & ~0xFF00u);
        R(4) = gm_u16(R(26) + 0);
        R(3) = R(3) & 0x9F1Fu;
        CR0(ctx, R(3));
        R(0) = gm_u8(R(26) + 40);
        R(3) = (rotl32(R(4), 0) & 0x6000u) | (R(3) & ~0x6000u);
        gm_set_u16(R(26) + 0, R(3));
        R(3) = gm_u8(R(29) + 2241);
        cr_cmp_u(ctx, 0, R(0), R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0 - 4;
            gm_set_u8(R(26) + 40, R(3));
            gm_set_u8(R(26) + 41, R(0));
        }
        R(12) = gm_u32(R(29) + 2204);
        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 2240);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(24);
                R(4) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x801E7020u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                gm_set_u32(R(29) + 2204, R(0));
            }
        }
        R(0) = 0;
        gm_set_u8(R(29) + 2240, R(0));
        R(3) = R(28);
        BL(0x801E7038u, hle_OSRestoreInterrupts);
    } else {
        BL(0x801E6D6Cu, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 64;
}

/* 0x801E7050 fn_801E7050 - called by: the table at 80343E94 */
static void wpad_e7050(GM_CTX) {
    I2_FN(0x801E7050u);
    NV_R(28, rotl32(R(3), 2) & 0x3FCu);
    NV_R(20, R(3));
    NV_R(30, D_8039E330);
    NV_R(21, R(4));
    NV_R(27, gm_u32(R(30) + R(28)));
    NV_R(22, R(5));
    NV_R(29, D_80343E90);
    BL(0x801E708Cu, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(21) + 3);
    NV_R(26, R(3));
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_803442DC_18;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E70A8u, hle_fn_801EA8F0);
        R(0) = 0 - 1;
        gm_set_u32(R(27) + 2428, R(0));
        R(12) = gm_u32(R(27) + 2204);
        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(27) + 2208);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int go1 = 0;
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                cr_cmp_u(ctx, 0, R(0), R(12));
                if (!CR_BIT(ctx, 2)) go1 = 1;
            }
            if (go1) {
                R(3) = R(20);
                R(4) = 0 - 3;
                ctx->ctr = R(12);
                { ctx->lr = 0x801E70E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(0) = 0;
            gm_set_u32(R(27) + 2204, R(0));
        }
        R(0) = 0;
        gm_set_u32(R(27) + 2236, R(0));
    }
    R(4) = gm_u32(R(27) + 2424);
    R(3) = gm_u8(R(21) + 3);
    R(0) = gm_u8(R(21) + 4);
    NV_R(24, R(4) & 0xFFFFu);
    NV_R(25, gm_u8(R(21) + 5));
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(3) = (uint32_t)(v_ >> 4); }
    NV_R(25, (rotl32(R(0), 8) & 0xFF00u) | (R(25) & ~0xFF00u));
    NV_R(31, rotl32(R(4), 16) & 0xFFFFu);
    R(3) = R(3) + 1;
    R(0) = R(25) - R(24);
    cr_cmp_u(ctx, 0, R(25), R(24));
    NV_R(23, R(3) & 0xFFu);
    R(6) = (uint32_t)(int16_t)R(0);
    if (CR_BIT(ctx, 0)) {
        R(3) = D_803442DC_B4;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E72F8u, hle_fn_801EA8F0);
    } else {
        R(0) = gm_u16(R(27) + 2432);
        R(3) = R(25) & 0xFFFFu;
        R(0) = R(24) + R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = D_803442DC_B4;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801E72F8u, hle_fn_801EA8F0);
        } else {
            R(0) = gm_u32(R(27) + 2420);
            R(5) = R(23);
            R(4) = R(21) + 6;
            R(3) = R(0) + R(6);
            BL(0x801E7150u, hle_memcpy);
            R(3) = gm_u16(R(27) + 2432);
            R(0) = R(25) & 0xFFFFu;
            R(0) = R(0) + R(23);
            R(3) = R(24) + R(3);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(27) + 2424);
                R(3) = D_803442DC_30;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E7178u, hle_fn_801EA8F0);
                R(4) = gm_u16(R(27) + 2432);
                R(3) = D_803442DC_44;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E7188u, hle_fn_801EA8F0);
                R(5) = gm_u32(R(27) + 2428);
                R(0) = 0 - 3;
                R(4) = R(31);
                R(3) = D_803442DC_54;
                { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
                NV_R(25, R(0) &R(5));
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E71A8u, hle_fn_801EA8F0);
                R(4) = gm_u8(R(27) + 2445);
                R(3) = D_803442DC_60;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801E71B8u, hle_fn_801EA8F0);
                cr_cmp_u(ctx, 0, R(31), 0x4A4u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = D_803442DC_6C;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x801E71CCu, hle_fn_801EA8F0);
                    R(3) = gm_u8(R(27) + 2445);
                    R(0) = R(3) + 254;
                    R(0) = R(0) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = D_803442DC_8C;
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801E71ECu, hle_fn_801EA8F0);
                        R(4) = R(23);
                        R(5) = R(24);
                        R(3) = D_803442DC_98;
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801E7200u, hle_fn_801EA8F0);
                        R(4) = gm_u32(R(27) + 2420);
                        R(3) = R(20);
                        R(5) = R(23);
                        R(6) = R(24);
                        BL(0x801E7214u, hle_fn_801EA520);
                    }
                }
                R(3) = gm_u32(R(27) + 2424);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int go2 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go2 = 1;
                } else {
                    R(0) = gm_u32(R(27) + 2272);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(20);
                        R(4) = R(25);
                        BL(0x801E724Cu, hle_fn_801E55C0);
                    } else {
                        go2 = 1;
                    }
                }
                if (go2) {
                    cr_cmp_u(ctx, 0, R(3), 0x176Cu);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(27) + 2272);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(20);
                            R(4) = R(25);
                            BL(0x801E724Cu, hle_fn_801E55C0);
                        }
                    }
                }
                R(3) = gm_u32(R(27) + 2424);
                R(0) = R(3) + 0xFB5C0000u;
                cr_cmp_u(ctx, 0, R(0), 0x20u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(20);
                    R(4) = R(25);
                    BL(0x801E7268u, hle_fn_801E60B0);
                }
                R(3) = gm_u32(R(27) + 2424);
                R(0) = R(3) + 0xFB5C0000u;
                cr_cmp_u(ctx, 0, R(0), 0xFAu);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(20);
                    R(4) = R(25);
                    BL(0x801E7284u, hle_fn_801E65F0);
                }
                R(0) = gm_u32(R(27) + 2424);
                cr_cmp_u(ctx, 0, R(0), 0x2Au);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(20);
                    R(4) = R(25);
                    R(5) = 0;
                    BL(0x801E72A0u, hle_fn_801E6A30);
                }
                R(0) = gm_u32(R(27) + 2424);
                cr_cmp_u(ctx, 0, R(0), 0x62u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(20);
                    R(4) = R(25);
                    R(5) = 1;
                    BL(0x801E72BCu, hle_fn_801E6A30);
                }
                R(12) = gm_u32(R(27) + 2204);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(20);
                    R(4) = R(25);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801E72D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 0;
                    gm_set_u32(R(27) + 2204, R(0));
                }
                R(0) = 0;
                gm_set_u32(R(27) + 2236, R(0));
            }
        }
    }
    R(4) = gm_u32(R(30) + R(28));
    R(3) = R(22);
    R(5) = 96;
    R(0) = gm_u8(R(4) + 2248);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    R(0) = (int32_t)R(0) * 96;
    R(4) = R(4) + R(0);
    R(4) = R(4) + 160;
    BL(0x801E7320u, hle_memcpy);
    R(0) = gm_u8(R(21) + 2);
    R(3) = gm_u8(R(21) + 1);
    R(3) = (rotl32(R(0), 8) & 0xFF00u) | (R(3) & ~0xFF00u);
    R(4) = gm_u16(R(22) + 0);
    R(3) = R(3) & 0x9F1Fu;
    CR0(ctx, R(3));
    R(0) = gm_u8(R(22) + 40);
    R(3) = (rotl32(R(4), 0) & 0x6000u) | (R(3) & ~0x6000u);
    gm_set_u16(R(22) + 0, R(3));
    R(3) = gm_u8(R(27) + 2241);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0 - 4;
        gm_set_u8(R(22) + 40, R(3));
        gm_set_u8(R(22) + 41, R(0));
    }
    R(3) = R(26);
    BL(0x801E7360u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 64;
}

/* 0x801E7380 fn_801E7380 - called by: the table at 80343E98 */
static void wpad_e7380(GM_CTX) {
    I2_FN(0x801E7380u);
    NV_R(24, rotl32(R(3), 2) & 0x3FCu);
    NV_R(26, R(3));
    NV_R(25, D_8039E330);
    NV_R(27, R(4));
    NV_R(30, gm_u32(R(25) + R(24)));
    NV_R(28, R(5));
    NV_R(31, D_80343E90);
    BL(0x801E73BCu, OSDisableInterrupts_801B1140);
    NV_R(29, R(3));
    R(3) = D_803442DC_D4;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E73CCu, hle_fn_801EA8F0);
    R(4) = gm_u32(R(25) + R(24));
    R(3) = R(28);
    R(5) = 96;
    R(0) = gm_u8(R(4) + 2248);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    R(0) = (int32_t)R(0) * 96;
    R(4) = R(4) + R(0);
    R(4) = R(4) + 160;
    BL(0x801E73F4u, hle_memcpy);
    R(0) = gm_u8(R(27) + 2);
    R(3) = gm_u8(R(27) + 1);
    R(3) = (rotl32(R(0), 8) & 0xFF00u) | (R(3) & ~0xFF00u);
    R(4) = gm_u16(R(28) + 0);
    R(3) = R(3) & 0x9F1Fu;
    CR0(ctx, R(3));
    R(0) = gm_u8(R(28) + 40);
    R(3) = (rotl32(R(4), 0) & 0x6000u) | (R(3) & ~0x6000u);
    gm_set_u16(R(28) + 0, R(3));
    R(3) = gm_u8(R(30) + 2241);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0 - 4;
        gm_set_u8(R(28) + 40, R(3));
        gm_set_u8(R(28) + 41, R(0));
    }
    R(5) = gm_u8(R(27) + 4);
    R(0) = 0 - 3;
    NV_R(24, gm_u8(R(27) + 3));
    R(3) = D_803442DC_E4;
    R(4) = cntlzw(R(5));
    R(6) = rotl32(R(4), 27) & 0x1u;
    R(6) = (uint32_t)-(int32_t)R(6);
    R(4) = R(24);
    NV_R(25, R(0) & ~R(6));
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E7458u, hle_fn_801EA8F0);
    R(0) = gm_u8(R(30) + 2439);
    cr_cmp_u(ctx, 0, R(0), R(24));
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_803442DC_110;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801E74A0u, hle_fn_801EA8F0);
    } else {
        R(12) = gm_u32(R(30) + 2204);
        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(26);
            R(4) = R(25);
            ctx->ctr = R(12);
            { ctx->lr = 0x801E7480u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u32(R(30) + 2204, R(0));
        }
        R(0) = 0;
        gm_set_u32(R(30) + 2236, R(0));
    }
    R(3) = R(29);
    BL(0x801E74A8u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 48;
}

/* 0x801E74C0 fn_801E74C0 - called by: fn_801E8700, fn_801E8DD0, fn_801E8EE0 */
static void wpad_e74c0(GM_CTX) {
    I2_FN(0x801E74C0u);
    R(0) = 0x43300000u;
    NV_R(27, rotl32(R(3), 2) & 0xFFFFFFFCu);
    R(8) = D_8039E330;
    gm_set_u32(R(1) + 8, R(0));
    R(8) = gm_u32(R(8) + R(27));
    NV_R(24, R(4));
    gm_set_u32(R(1) + 16, R(0));
    R(3) = D_803A1A60;
    R(0) = gm_u8(R(8) + 2452);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(5), 0x3u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(5), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(0) = 4;
                R(5) = 0;
                R(8) = 12;
                R(10) = 0;
                R(9) = 767;
                ctx->ctr = R(0);
                for (;;) {
                    R(12) = R(5) & 0xFFu;
                    R(11) = rotl32(R(5), 2) & 0x3FCu;
                    R(7) = rotl32(R(12), 1) & 0x1u;
                    R(0) = R(5) & 0x1u;
                    R(12) = R(11) - R(12);
                    NV_R(23, rotl32(R(5), 31) & 0x7Fu);
                    R(11) = rotl32(R(5), 1) & 0x1FCu;
                    R(0) = R(0) ^R(7);
                    R(12) = R(6) + R(12);
                    R(11) = R(11) + R(23);
                    R(0) = R(0) - R(7);
                    CR0(ctx, R(0));
                    R(12) = R(12) - R(23);
                    R(7) = R(6) + R(11);
                    NV_R(23, gm_u8(R(12) + 0));
                    R(12) = gm_u8(R(12) + 1);
                    NV_R(22, gm_u8(R(7) + 2));
                    if (!CR_BIT(ctx, 2)) {
                        R(7) = gm_u32(R(4) + 0);
                        R(0) = rotl32(R(5), 3) & 0x7F8u;
                        NV_R(23, (uint32_t)(int16_t)R(23));
                        R(11) = rotl32(R(22), 8) & 0x300u;
                        R(7) = R(7) + R(0);
                        R(12) = (uint32_t)(int16_t)R(12);
                        R(11) = R(23) |R(11);
                        gm_set_u16(R(7) + 8, R(11));
                        R(11) = rotl32(R(22), 6) & 0x300u;
                        R(7) = gm_u32(R(4) + 0);
                        R(11) = R(12) |R(11);
                        R(11) = (uint32_t)(int16_t)R(11);
                        R(7) = R(7) + R(0);
                        { uint32_t a_ = R(11); R(11) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
                        gm_set_u16(R(7) + 10, R(11));
                    } else {
                        R(7) = gm_u32(R(4) + 0);
                        R(0) = rotl32(R(5), 3) & 0x7F8u;
                        NV_R(23, (uint32_t)(int16_t)R(23));
                        R(11) = rotl32(R(22), 4) & 0x300u;
                        R(7) = R(7) + R(0);
                        R(12) = (uint32_t)(int16_t)R(12);
                        R(11) = R(23) |R(11);
                        gm_set_u16(R(7) + 8, R(11));
                        R(11) = rotl32(R(22), 2) & 0x300u;
                        R(7) = gm_u32(R(4) + 0);
                        R(11) = R(12) |R(11);
                        R(11) = (uint32_t)(int16_t)R(11);
                        R(7) = R(7) + R(0);
                        { uint32_t a_ = R(11); R(11) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
                        gm_set_u16(R(7) + 10, R(11));
                    }
                    R(7) = gm_u32(R(4) + 0);
                    R(11) = R(7) + R(0);
                    R(7) = (uint32_t)(int16_t)gm_u16(R(11) + 8);
                    cr_cmp_s(ctx, 0, (int32_t)R(7), 1023);
                    int go1 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        R(7) = (uint32_t)(int16_t)gm_u16(R(11) + 10);
                        cr_cmp_s(ctx, 0, (int32_t)R(7), 767);
                        if (!CR_BIT(ctx, 2)) {
                            gm_set_u16(R(11) + 12, R(8));
                        } else {
                            go1 = 1;
                        }
                    }
                    if (go1) {
                        gm_set_u16(R(11) + 8, R(10));
                        R(7) = gm_u32(R(4) + 0);
                        R(7) = R(7) + R(0);
                        gm_set_u16(R(7) + 10, R(9));
                        R(7) = gm_u32(R(4) + 0);
                        R(7) = R(7) + R(0);
                        gm_set_u16(R(7) + 12, R(10));
                    }
                    R(7) = gm_u32(R(4) + 0);
                    R(7) = R(7) + R(0);
                    gm_set_u8(R(7) + 14, R(5));
                    R(5) = R(5) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        } else {
            R(0) = 4;
            { uint32_t ea_ = (uint32_t)(D_U2F); ctx->f[3].u = ld64(base, ea_); }
            LFS(1, F_3_14159);
            R(5) = 0;
            R(10) = 0;
            R(9) = 767;
            ctx->ctr = R(0);
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(8) = R(5) & 0xFFu;
                R(0) = rotl32(R(5), 2) & 0x3FCu;
                R(8) = R(0) - R(8);
                R(0) = R(8) + 2;
                cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(7));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(4) + 0);
                    R(11) = rotl32(R(5), 3) & 0x7F8u;
                    R(8) = R(0) + R(11);
                    gm_set_u16(R(8) + 8, R(10));
                    R(0) = gm_u32(R(4) + 0);
                    R(8) = R(0) + R(11);
                    gm_set_u16(R(8) + 10, R(9));
                    R(0) = gm_u32(R(4) + 0);
                    R(8) = R(0) + R(11);
                    gm_set_u16(R(8) + 12, R(10));
                    R(0) = gm_u32(R(4) + 0);
                    R(8) = R(0) + R(11);
                    gm_set_u8(R(8) + 14, R(5));
                } else {
                    NV_R(23, R(6) + R(8));
                    R(8) = gm_u32(R(4) + 0);
                    R(0) = rotl32(R(5), 3) & 0x7F8u;
                    R(12) = gm_u8(R(23) + 0);
                    R(11) = R(8) + R(0);
                    NV_R(22, gm_u8(R(23) + 2));
                    R(8) = gm_u8(R(23) + 1);
                    NV_R(25, (uint32_t)(int16_t)R(12));
                    NV_R(23, rotl32(R(22), 4) & 0x300u);
                    R(12) = rotl32(R(22), 2) & 0x300u;
                    NV_R(23, R(25) |R(23));
                    gm_set_u16(R(11) + 8, R(23));
                    NV_R(23, (uint32_t)(int16_t)R(8));
                    R(11) = R(22) & 0xFu;
                    R(8) = gm_u32(R(4) + 0);
                    R(12) = R(23) |R(12);
                    R(12) = (uint32_t)(int16_t)R(12);
                    R(8) = R(8) + R(0);
                    { uint32_t a_ = R(12); R(12) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
                    gm_set_u16(R(8) + 10, R(12));
                    R(8) = gm_u32(R(4) + 0);
                    R(8) = R(8) + R(0);
                    gm_set_u16(R(8) + 12, R(11));
                    R(8) = gm_u32(R(4) + 0);
                    R(11) = R(8) + R(0);
                    R(8) = gm_u16(R(11) + 12);
                    gm_set_u32(R(1) + 12, R(8));
                    gm_set_u32(R(1) + 20, R(8));
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(2, F(2) - F(3));
                    FS(0, F(0) - F(3));
                    FS(0, F(2) * F(0));
                    FS(0, F(1) * F(0));
                    ctx->f[0].u = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                    R(8) = gm_u32(R(1) + 28);
                    R(8) = R(8) & 0xFFu;
                    gm_set_u16(R(11) + 12, R(8));
                    R(8) = gm_u32(R(4) + 0);
                    R(11) = R(8) + R(0);
                    R(8) = gm_u16(R(11) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    int go2 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go2 = 1;
                    } else {
                        R(8) = (uint32_t)(int16_t)gm_u16(R(11) + 8);
                        cr_cmp_s(ctx, 0, (int32_t)R(8), 1023);
                        if (CR_BIT(ctx, 2)) {
                            go2 = 1;
                        } else {
                            R(8) = (uint32_t)(int16_t)gm_u16(R(11) + 10);
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 767);
                            if (CR_BIT(ctx, 2)) go2 = 1;
                        }
                    }
                    if (go2) {
                        gm_set_u16(R(11) + 8, R(10));
                        R(8) = gm_u32(R(4) + 0);
                        R(8) = R(8) + R(0);
                        gm_set_u16(R(8) + 10, R(9));
                        R(8) = gm_u32(R(4) + 0);
                        R(8) = R(8) + R(0);
                        gm_set_u16(R(8) + 12, R(10));
                    }
                    R(8) = gm_u32(R(4) + 0);
                    R(8) = R(8) + R(0);
                    gm_set_u8(R(8) + 14, R(5));
                }
                R(5) = R(5) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
        { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[30].u = ld64(base, ea_); }
        NV_R(28, D_803A1A60);
        LFS(31, F_M1);
        NV_R(29, D_803A1A60_20);
        NV_R(30, D_803A1A60_10);
        NV_R(31, D_803A1A60_30);
        NV_R(23, D_803A1A60_40);
        NV_R(25, 0);
        for (;;) {
            R(5) = gm_u32(R(24) + 0);
            NV_R(26, rotl32(R(25), 3) & 0x7F8u);
            R(3) = R(5) + R(26);
            R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 8);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            int go3 = 0;
            if (!CR_BIT(ctx, 2)) {
                go3 = 1;
            } else {
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 10);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 767);
                if (!CR_BIT(ctx, 2)) go3 = 1;
            }
            if (go3) {
                NV_R(22, R(5) + R(26));
                R(3) = R(4) ^ 0x80000000u;
                R(0) = (uint32_t)(int16_t)gm_u16(R(22) + 10);
                gm_set_u32(R(1) + 12, R(3));
                R(0) = R(0) ^ 0x80000000u;
                LFS(0, R(23) + R(27));
                gm_set_u32(R(1) + 20, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
                FS(1, F(31) * F(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                FS(5, F(2) - F(30));
                LFS(4, R(28) + R(27));
                FS(2, F(0) - F(30));
                LFS(0, R(30) + R(27));
                LFS(3, R(29) + R(27));
                FS(4, F(5) + F(4));
                FS(2, F(2) + F(0));
                LFS(0, R(31) + R(27));
                FS(29, F(4) - F(3));
                FS(27, F(2) - F(0));
                BL(0x801E7884u, hle_sin);
                F(2) = frsp(F(1));
                LFS(0, R(23) + R(27));
                FS(1, F(31) * F(0));
                FS(28, F(27) * F(2));
                BL(0x801E7898u, hle_cos);
                F(1) = frsp(F(1));
                LFS(0, R(29) + R(27));
                FS(1, F(29) * F(1));
                FS(1, F(1) - F(28));
                FS(0, F(0) + F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                R(0) = gm_u32(R(1) + 28);
                gm_set_u16(R(22) + 8, R(0));
                LFS(0, R(23) + R(27));
                FS(1, F(31) * F(0));
                BL(0x801E78C8u, hle_cos);
                F(2) = frsp(F(1));
                LFS(0, R(23) + R(27));
                FS(1, F(31) * F(0));
                FS(28, F(27) * F(2));
                BL(0x801E78DCu, hle_sin);
                F(1) = frsp(F(1));
                R(0) = gm_u32(R(24) + 0);
                LFS(0, R(31) + R(27));
                R(3) = R(0) + R(26);
                FS(1, F(29) * F(1));
                FS(1, F(1) + F(28));
                FS(0, F(0) + F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                R(0) = gm_u32(R(1) + 36);
                gm_set_u16(R(3) + 10, R(0));
            }
            NV_R(25, R(25) + 1);
            cr_cmp_u(ctx, 0, R(25), 0x4u);
            if (!CR_BIT(ctx, 0)) {
                R(11) = R(1) + 80;
                return;
            }
            GM_LOOP();
        }
    } else {
        R(3) = gm_u32(R(4) + 0);
        R(0) = 0 - 4;
        gm_set_u8(R(3) + 41, R(0));
    }
    R(11) = R(1) + 80;
}

/* 0x801E7960 fn_801E7960 - called by: fn_801E93B0, fn_801E9570 */
static void wpad_e7960(GM_CTX) {
    GM_FN(0x801E7960u);   /* (no LR saved: r0 stays as the body leaves it) */
    R(3) = rotl32(R(5), 3) & 0x7F8u;
    R(0) = (int32_t)R(5) * 12;
    R(9) = gm_u8(R(6) + 0);
    R(8) = gm_u8(R(6) + 2);
    R(7) = gm_u32(R(4) + 0);
    R(9) = (uint32_t)(int16_t)R(9);
    R(8) = rotl32(R(8), 4) & 0x300u;
    R(7) = R(7) + R(3);
    R(8) = R(9) |R(8);
    gm_set_u16(R(7) + 8, R(8));
    R(9) = gm_u8(R(6) + 1);
    R(8) = gm_u8(R(6) + 2);
    R(7) = gm_u32(R(4) + 0);
    R(9) = (uint32_t)(int16_t)R(9);
    R(8) = rotl32(R(8), 2) & 0x300u;
    R(8) = R(9) |R(8);
    R(7) = R(7) + R(3);
    R(8) = (uint32_t)(int16_t)R(8);
    { uint32_t a_ = R(8); R(8) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
    gm_set_u16(R(7) + 10, R(8));
    R(8) = gm_u8(R(6) + 7);
    R(7) = gm_u32(R(4) + 0);
    R(9) = rotl32(R(8), 8) & 0xFF00u;
    R(8) = gm_u8(R(6) + 8);
    R(9) = (uint32_t)(int16_t)R(9);
    R(7) = R(7) + R(0);
    R(8) = R(9) |R(8);
    R(8) = rotl32(R(8), 6) & 0xFFC0u;
    gm_set_u16(R(7) + 50, R(8));
    R(7) = gm_u32(R(4) + 0);
    R(8) = gm_u8(R(6) + 2);
    R(7) = R(7) + R(0);
    R(8) = R(8) & 0xFu;
    gm_set_u8(R(7) + 52, R(8));
    R(10) = gm_u8(R(6) + 3);
    R(7) = gm_u32(R(4) + 0);
    R(8) = (uint32_t)(int8_t)R(10);
    R(9) = R(8) + 1;
    R(7) = R(7) + R(0);
    { uint32_t a_ = R(8); R(8) = 0xFFFFFFFFu - a_; ctx->xer_ca = 0xFFFFFFFFu >= a_; }
    R(8) = ~(R(9) | R(8));
    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(8) = (uint32_t)(v_ >> 31); }
    R(8) = R(10) & ~R(8);
    gm_set_u16(R(7) + 42, R(8));
    R(10) = gm_u8(R(6) + 4);
    R(7) = gm_u32(R(4) + 0);
    R(8) = (uint32_t)(int8_t)R(10);
    R(9) = R(8) + 1;
    R(7) = R(7) + R(0);
    { uint32_t a_ = R(8); R(8) = 0xFFFFFFFFu - a_; ctx->xer_ca = 0xFFFFFFFFu >= a_; }
    R(8) = ~(R(9) | R(8));
    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(8) = (uint32_t)(v_ >> 31); }
    R(8) = R(10) & ~R(8);
    gm_set_u16(R(7) + 44, R(8));
    R(10) = gm_u8(R(6) + 5);
    R(7) = gm_u32(R(4) + 0);
    R(8) = (uint32_t)(int8_t)R(10);
    R(9) = R(8) + 1;
    R(7) = R(7) + R(0);
    { uint32_t a_ = R(8); R(8) = 0xFFFFFFFFu - a_; ctx->xer_ca = 0xFFFFFFFFu >= a_; }
    R(8) = ~(R(9) | R(8));
    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(8) = (uint32_t)(v_ >> 31); }
    R(8) = R(10) & ~R(8);
    gm_set_u16(R(7) + 46, R(8));
    R(9) = gm_u8(R(6) + 6);
    R(6) = gm_u32(R(4) + 0);
    R(7) = (uint32_t)(int8_t)R(9);
    R(8) = R(7) + 1;
    R(6) = R(6) + R(0);
    { uint32_t a_ = R(7); R(7) = 0xFFFFFFFFu - a_; ctx->xer_ca = 0xFFFFFFFFu >= a_; }
    R(7) = ~(R(8) | R(7));
    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(7) = (uint32_t)(v_ >> 31); }
    R(7) = R(9) & ~R(7);
    gm_set_u16(R(6) + 48, R(7));
    R(7) = gm_u32(R(4) + 0);
    R(6) = 0x43300000u;
    gm_set_u32(R(1) + 8, R(6));
    R(8) = R(7) + R(0);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[3].u = ld64(base, ea_); }
    R(7) = (uint32_t)(int16_t)gm_u16(R(8) + 42);
    gm_set_u32(R(1) + 16, R(6));
    R(6) = rotl32(R(7), 3) & 0xFFFFFFF8u;
    LFS(0, F_3_14159);
    gm_set_u16(R(8) + 42, R(6));
    R(6) = gm_u32(R(4) + 0);
    R(7) = R(6) + R(0);
    R(6) = (uint32_t)(int16_t)gm_u16(R(7) + 44);
    R(6) = rotl32(R(6), 3) & 0xFFFFFFF8u;
    R(6) = (uint32_t)(int16_t)R(6);
    { uint32_t a_ = R(6); R(6) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
    gm_set_u16(R(7) + 44, R(6));
    R(6) = gm_u32(R(4) + 0);
    R(7) = R(6) + R(0);
    R(6) = (uint32_t)(int16_t)gm_u16(R(7) + 46);
    R(6) = rotl32(R(6), 3) & 0xFFFFFFF8u;
    gm_set_u16(R(7) + 46, R(6));
    R(6) = gm_u32(R(4) + 0);
    R(7) = R(6) + R(0);
    R(6) = (uint32_t)(int16_t)gm_u16(R(7) + 48);
    R(6) = rotl32(R(6), 3) & 0xFFFFFFF8u;
    R(6) = (uint32_t)(int16_t)R(6);
    { uint32_t a_ = R(6); R(6) = 0x2FFu - a_; ctx->xer_ca = 0x2FFu >= a_; }
    gm_set_u16(R(7) + 48, R(6));
    R(6) = gm_u32(R(4) + 0);
    R(7) = R(6) + R(0);
    R(6) = R(6) + R(3);
    R(7) = gm_u8(R(7) + 52);
    R(7) = (uint32_t)(int8_t)R(7);
    R(7) = R(7) ^ 0x80000000u;
    gm_set_u32(R(1) + 12, R(7));
    gm_set_u32(R(1) + 20, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    FS(1, F(1) - F(3));
    FS(1, F(2) * F(1));
    FS(0, F(0) * F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
    R(7) = gm_u32(R(1) + 28);
    gm_set_u16(R(6) + 12, R(7));
    R(8) = gm_u32(R(4) + 0);
    R(7) = R(8) + R(3);
    R(6) = gm_u16(R(7) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if (!CR_BIT(ctx, 2)) {
        R(6) = (uint32_t)(int16_t)gm_u16(R(7) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(6), 1023);
        if (!CR_BIT(ctx, 2)) {
            R(6) = (uint32_t)(int16_t)gm_u16(R(7) + 10);
            cr_cmp_s(ctx, 0, (int32_t)R(6), 767);
            if (!CR_BIT(ctx, 2)) {
                R(6) = R(8) + R(0);
                R(6) = gm_u8(R(6) + 52);
                cr_cmp_s(ctx, 0, (int32_t)R(6), 15);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(4) + 0);
                    R(3) = R(0) + R(3);
                    gm_set_u8(R(3) + 14, R(5));
                    return;
                }
            }
        }
    }
    R(6) = R(8) + R(3);
    R(8) = 0;
    gm_set_u16(R(6) + 8, R(8));
    R(7) = 767;
    R(6) = gm_u32(R(4) + 0);
    R(6) = R(6) + R(3);
    gm_set_u16(R(6) + 10, R(7));
    R(6) = gm_u32(R(4) + 0);
    R(6) = R(6) + R(3);
    gm_set_u16(R(6) + 12, R(8));
    R(6) = gm_u32(R(4) + 0);
    R(6) = R(6) + R(0);
    gm_set_u16(R(6) + 50, R(8));
    R(6) = gm_u32(R(4) + 0);
    R(6) = R(6) + R(0);
    gm_set_u8(R(6) + 52, R(8));
    R(0) = gm_u32(R(4) + 0);
    R(3) = R(0) + R(3);
    gm_set_u8(R(3) + 14, R(5));
}

/* 0x801E7BE0 fn_801E7BE0 - called by: fn_801E83E0, fn_801E8A30, fn_801E8EE0 */
static void wpad_e7be0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(8) = D_8039E330;
    R(8) = gm_u32(R(8) + R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u8(R(6) + 0);
        cr_cmp_u(ctx, 0, R(7), 0x9u);
        R(0) = gm_u8(R(6) + 4);
        R(9) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(5) = gm_u32(R(4) + 0);
        R(9) = (uint32_t)(int16_t)R(9);
        R(0) = R(0) & 0x3u;
        R(9) = R(9) & 0xFFFFFFFCu;
        R(9) = (uint32_t)(int16_t)R(9);
        R(0) = R(9) |R(0);
        gm_set_u16(R(5) + 44, R(0));
        R(0) = gm_u8(R(6) + 1);
        R(9) = gm_u8(R(6) + 4);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = gm_u32(R(4) + 0);
        R(10) = (uint32_t)(int16_t)R(0);
        R(10) = R(10) & 0xFFFFFFFCu;
        R(0) = rotl32(R(9), 30) & 0x3u;
        { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(9) = (uint32_t)(v_ >> 2); }
        R(9) = (uint32_t)(int16_t)R(10);
        R(0) = R(9) |R(0);
        gm_set_u16(R(5) + 48, R(0));
        R(0) = gm_u8(R(6) + 2);
        R(9) = gm_u8(R(6) + 4);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = gm_u32(R(4) + 0);
        R(10) = (uint32_t)(int16_t)R(0);
        R(0) = rotl32(R(9), 28) & 0x3u;
        { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(9) = (uint32_t)(v_ >> 4); }
        R(10) = R(10) & 0xFFFFFFFCu;
        R(9) = (uint32_t)(int16_t)R(10);
        R(0) = R(9) |R(0);
        gm_set_u16(R(5) + 46, R(0));
        R(5) = gm_u8(R(6) + 3);
        R(0) = gm_u8(R(6) + 4);
        R(9) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(5) = gm_u32(R(4) + 0);
        R(9) = (uint32_t)(int16_t)R(9);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
        R(9) = R(9) & 0xFFFFFFFCu;
        R(9) = (uint32_t)(int16_t)R(9);
        R(0) = (uint32_t)(int16_t)R(0);
        R(0) = R(9) |R(0);
        gm_set_u16(R(5) + 50, R(0));
        R(5) = gm_u32(R(4) + 0);
        R(0) = gm_u8(R(6) + 5);
        gm_set_u8(R(5) + 52, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u8(R(6) + 6);
        } else {
            R(0) = 0;
        }
        R(5) = gm_u32(R(4) + 0);
        cr_cmp_u(ctx, 0, R(7), 0x9u);
        gm_set_u8(R(5) + 53, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(5) = gm_u8(R(6) + 7);
            R(0) = gm_u8(R(6) + 8);
            R(0) = (rotl32(R(5), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
            R(0) = R(0) ^ 0xFFFFu;
        } else {
            R(0) = 0;
        }
        R(5) = gm_u32(R(4) + 0);
        gm_set_u16(R(5) + 42, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 3);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(6) + 0);
            cr_cmp_u(ctx, 0, R(7), 0x8u);
            R(5) = gm_u32(R(4) + 0);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            gm_set_u16(R(5) + 44, R(0));
            R(0) = gm_u8(R(6) + 1);
            R(5) = gm_u32(R(4) + 0);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            gm_set_u16(R(5) + 48, R(0));
            R(0) = gm_u8(R(6) + 2);
            R(5) = gm_u32(R(4) + 0);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            gm_set_u16(R(5) + 46, R(0));
            R(0) = gm_u8(R(6) + 3);
            R(5) = gm_u32(R(4) + 0);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            gm_set_u16(R(5) + 50, R(0));
            R(5) = gm_u32(R(4) + 0);
            R(0) = gm_u8(R(6) + 4);
            gm_set_u8(R(5) + 52, R(0));
            R(5) = gm_u32(R(4) + 0);
            R(0) = gm_u8(R(6) + 5);
            gm_set_u8(R(5) + 53, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(5) = gm_u8(R(6) + 6);
                R(0) = gm_u8(R(6) + 7);
                R(0) = (rotl32(R(5), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
                R(0) = R(0) ^ 0xFFFFu;
            } else {
                R(0) = 0;
            }
            R(5) = gm_u32(R(4) + 0);
            gm_set_u16(R(5) + 42, R(0));
        } else {
            R(0) = gm_u8(R(6) + 0);
            R(5) = gm_u32(R(4) + 0);
            R(0) = rotl32(R(0), 4) & 0x3F0u;
            gm_set_u16(R(5) + 44, R(0));
            R(0) = gm_u8(R(6) + 1);
            R(5) = gm_u32(R(4) + 0);
            R(0) = rotl32(R(0), 4) & 0x3F0u;
            gm_set_u16(R(5) + 46, R(0));
            R(0) = gm_u8(R(6) + 2);
            R(7) = gm_u8(R(6) + 1);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(10) = (uint32_t)(v_ >> 7); }
            R(9) = gm_u8(R(6) + 0);
            R(0) = rotl32(R(7), 27) & 0x6u;
            R(5) = gm_u32(R(4) + 0);
            R(0) = (rotl32(R(9), 29) & 0x18u) | (R(0) & ~0x18u);
            R(10) = (uint32_t)(int16_t)R(10);
            R(0) = R(10) |R(0);
            { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7u) != 0; R(9) = (uint32_t)(v_ >> 3); }
            R(0) = (uint32_t)(int16_t)R(0);
            { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(7) = (uint32_t)(v_ >> 5); }
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            gm_set_u16(R(5) + 48, R(0));
            R(0) = gm_u8(R(6) + 2);
            R(5) = gm_u32(R(4) + 0);
            R(0) = rotl32(R(0), 5) & 0x3E0u;
            gm_set_u16(R(5) + 50, R(0));
            R(5) = gm_u8(R(6) + 2);
            R(0) = gm_u8(R(6) + 3);
            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(7) = (uint32_t)(v_ >> 2); }
            R(5) = gm_u32(R(4) + 0);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(0) = (uint32_t)(v_ >> 5); }
            R(0) = (rotl32(R(7), 0) & 0x18u) | (R(0) & ~0x18u);
            R(0) = rotl32(R(0), 3) & 0xF8u;
            gm_set_u8(R(5) + 52, R(0));
            R(0) = gm_u8(R(6) + 3);
            R(5) = gm_u32(R(4) + 0);
            R(0) = rotl32(R(0), 3) & 0xF8u;
            gm_set_u8(R(5) + 53, R(0));
            R(7) = gm_u8(R(6) + 4);
            R(0) = gm_u8(R(6) + 5);
            R(0) = (rotl32(R(7), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
            R(5) = gm_u32(R(4) + 0);
            R(0) = R(0) ^ 0xFFFFu;
            gm_set_u16(R(5) + 42, R(0));
        }
    }
    R(0) = gm_u8(R(8) + 2241);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 2)) {
        R(6) = gm_u32(R(4) + 0);
        R(5) = (uint32_t)(int16_t)gm_u16(R(6) + 44);
        R(0) = R(5) - 512;
        gm_set_u16(R(6) + 44, R(0));
        R(6) = gm_u32(R(4) + 0);
        R(5) = (uint32_t)(int16_t)gm_u16(R(6) + 46);
        R(0) = R(5) - 512;
        gm_set_u16(R(6) + 46, R(0));
    } else {
        R(6) = gm_u32(R(4) + 0);
        R(5) = (uint32_t)(int16_t)gm_u16(R(6) + 44);
        R(0) = R(5) - 512;
        gm_set_u16(R(6) + 44, R(0));
        R(6) = gm_u32(R(4) + 0);
        R(5) = (uint32_t)(int16_t)gm_u16(R(6) + 46);
        R(0) = R(5) - 512;
        gm_set_u16(R(6) + 46, R(0));
        R(6) = gm_u32(R(4) + 0);
        R(5) = (uint32_t)(int16_t)gm_u16(R(6) + 48);
        R(0) = R(5) - 512;
        gm_set_u16(R(6) + 48, R(0));
        R(6) = gm_u32(R(4) + 0);
        R(5) = (uint32_t)(int16_t)gm_u16(R(6) + 50);
        R(0) = R(5) - 512;
        gm_set_u16(R(6) + 50, R(0));
    }
    R(0) = gm_u8(R(8) + 2321);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(8) + 2321, R(0));
        R(5) = gm_u32(R(4) + 0);
        R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 44);
        gm_set_u16(R(8) + 2178, R(0));
        R(5) = gm_u32(R(4) + 0);
        R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 46);
        gm_set_u16(R(8) + 2184, R(0));
        R(0) = gm_u8(R(8) + 2241);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u16(R(8) + 2190, R(0));
            gm_set_u16(R(8) + 2196, R(0));
            gm_set_u8(R(8) + 2202, R(0));
            gm_set_u8(R(8) + 2203, R(0));
        } else {
            R(5) = gm_u32(R(4) + 0);
            R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 48);
            gm_set_u16(R(8) + 2190, R(0));
            R(5) = gm_u32(R(4) + 0);
            R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 50);
            gm_set_u16(R(8) + 2196, R(0));
            R(5) = gm_u32(R(4) + 0);
            R(0) = gm_u8(R(5) + 52);
            gm_set_u8(R(8) + 2202, R(0));
            R(5) = gm_u32(R(4) + 0);
            R(0) = gm_u8(R(5) + 53);
            gm_set_u8(R(8) + 2203, R(0));
        }
    }
    R(6) = gm_u32(R(4) + 0);
    R(5) = (uint32_t)(int16_t)gm_u16(R(8) + 2178);
    R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 44);
    R(0) = R(0) - R(5);
    R(0) = (uint32_t)(int16_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -512);
    R(5) = R(0);
    if (CR_BIT(ctx, 0)) R(5) = 0 - 512;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 511);
    if (CR_BIT(ctx, 1)) R(5) = 511;
    gm_set_u16(R(6) + 44, R(5));
    R(6) = gm_u32(R(4) + 0);
    R(5) = (uint32_t)(int16_t)gm_u16(R(8) + 2184);
    R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 46);
    R(0) = R(0) - R(5);
    R(0) = (uint32_t)(int16_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -512);
    R(5) = R(0);
    if (CR_BIT(ctx, 0)) R(5) = 0 - 512;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 511);
    if (CR_BIT(ctx, 1)) R(5) = 511;
    gm_set_u16(R(6) + 46, R(5));
    R(0) = gm_u8(R(8) + 2241);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(6) = gm_u32(R(4) + 0);
        R(5) = (uint32_t)(int16_t)gm_u16(R(8) + 2190);
        R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 48);
        R(0) = R(0) - R(5);
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -512);
        R(5) = R(0);
        if (CR_BIT(ctx, 0)) R(5) = 0 - 512;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 511);
        if (CR_BIT(ctx, 1)) R(5) = 511;
        gm_set_u16(R(6) + 48, R(5));
        R(6) = gm_u32(R(4) + 0);
        R(5) = (uint32_t)(int16_t)gm_u16(R(8) + 2196);
        R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 50);
        R(0) = R(0) - R(5);
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -512);
        R(5) = R(0);
        if (CR_BIT(ctx, 0)) R(5) = 0 - 512;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 511);
        if (CR_BIT(ctx, 1)) R(5) = 511;
        gm_set_u16(R(6) + 50, R(5));
        R(6) = gm_u32(R(4) + 0);
        R(5) = gm_u8(R(8) + 2202);
        R(0) = gm_u8(R(6) + 52);
        R(0) = R(0) - R(5);
        R(0) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(0));
        R(5) = R(0);
        if (CR_BIT(ctx, 0)) R(5) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
        if (CR_BIT(ctx, 1)) R(5) = 255;
        gm_set_u8(R(6) + 52, R(5));
        R(6) = gm_u32(R(4) + 0);
        R(5) = gm_u8(R(8) + 2203);
        R(0) = gm_u8(R(6) + 53);
        R(0) = R(0) - R(5);
        R(0) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(0));
        R(5) = R(0);
        if (CR_BIT(ctx, 0)) R(5) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
        if (CR_BIT(ctx, 1)) R(5) = 255;
        gm_set_u8(R(6) + 53, R(5));
    }
    R(5) = D_8042AAD4;
    R(0) = gm_u8(R(5) + R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(4) + 0);
        R(0) = 0;
        gm_set_u16(R(3) + 48, R(0));
        R(3) = gm_u32(R(4) + 0);
        gm_set_u16(R(3) + 50, R(0));
        R(3) = gm_u32(R(4) + 0);
        gm_set_u8(R(3) + 52, R(0));
        R(3) = gm_u32(R(4) + 0);
        gm_set_u8(R(3) + 53, R(0));
    }
}

/* 0x801E80B0 fn_801E80B0 - called by: fn_801E8A30, fn_801E9290 */
static void wpad_e80b0(GM_CTX) {
    R(3) = gm_u32(R(4) + 0);
    cr_cmp_u(ctx, 1, R(7), 0x15u);
    R(0) = gm_u8(R(6) + 0);
    gm_set_u8(R(3) + 64, R(0));
    R(0) = gm_u8(R(6) + 6);
    R(5) = gm_u8(R(6) + 1);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
    R(3) = gm_u32(R(4) + 0);
    R(0) = (rotl32(R(5), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
    gm_set_u16(R(3) + 54, R(0));
    R(0) = gm_u8(R(6) + 6);
    R(7) = gm_u8(R(6) + 2);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(5) = (uint32_t)(v_ >> 4); }
    R(3) = gm_u32(R(4) + 0);
    R(0) = rotl32(R(7), 2) & 0xFFFCu;
    R(0) = (rotl32(R(5), 0) & 0x3u) | (R(0) & ~0x3u);
    gm_set_u16(R(3) + 56, R(0));
    R(0) = gm_u8(R(6) + 6);
    R(7) = gm_u8(R(6) + 3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(5) = (uint32_t)(v_ >> 2); }
    R(3) = gm_u32(R(4) + 0);
    R(0) = rotl32(R(7), 2) & 0xFFFCu;
    R(0) = (rotl32(R(5), 0) & 0x3u) | (R(0) & ~0x3u);
    gm_set_u16(R(3) + 58, R(0));
    R(0) = gm_u8(R(6) + 4);
    R(5) = gm_u8(R(6) + 6);
    R(0) = rotl32(R(0), 2) & 0xFFFCu;
    R(3) = gm_u32(R(4) + 0);
    R(0) = (rotl32(R(5), 0) & 0x3u) | (R(0) & ~0x3u);
    gm_set_u16(R(3) + 60, R(0));
    R(0) = gm_u8(R(6) + 7);
    R(5) = gm_u8(R(6) + 5);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
    R(3) = gm_u32(R(4) + 0);
    R(0) = (rotl32(R(5), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
    gm_set_u16(R(3) + 62, R(0));
    R(3) = gm_u32(R(4) + 0);
    R(0) = gm_u8(R(6) + 8);
    gm_set_u8(R(3) + 52, R(0));
    R(0) = gm_u8(R(6) + 14);
    R(5) = gm_u8(R(6) + 9);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
    R(3) = gm_u32(R(4) + 0);
    R(0) = (rotl32(R(5), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
    gm_set_u16(R(3) + 42, R(0));
    R(0) = gm_u8(R(6) + 14);
    R(7) = gm_u8(R(6) + 10);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(5) = (uint32_t)(v_ >> 4); }
    R(3) = gm_u32(R(4) + 0);
    R(0) = rotl32(R(7), 2) & 0xFFFCu;
    R(0) = (rotl32(R(5), 0) & 0x3u) | (R(0) & ~0x3u);
    gm_set_u16(R(3) + 44, R(0));
    R(0) = gm_u8(R(6) + 14);
    R(7) = gm_u8(R(6) + 11);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(5) = (uint32_t)(v_ >> 2); }
    R(3) = gm_u32(R(4) + 0);
    R(0) = rotl32(R(7), 2) & 0xFFFCu;
    R(0) = (rotl32(R(5), 0) & 0x3u) | (R(0) & ~0x3u);
    gm_set_u16(R(3) + 46, R(0));
    R(0) = gm_u8(R(6) + 12);
    R(5) = gm_u8(R(6) + 14);
    R(0) = rotl32(R(0), 2) & 0xFFFCu;
    R(3) = gm_u32(R(4) + 0);
    R(0) = (rotl32(R(5), 0) & 0x3u) | (R(0) & ~0x3u);
    gm_set_u16(R(3) + 48, R(0));
    R(0) = gm_u8(R(6) + 15);
    R(5) = gm_u8(R(6) + 13);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
    R(3) = gm_u32(R(4) + 0);
    R(0) = (rotl32(R(5), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
    gm_set_u16(R(3) + 50, R(0));
    R(0) = gm_u8(R(6) + 7);
    R(5) = gm_u8(R(6) + 15);
    R(0) = rotl32(R(0), 4) & 0xFFF0u;
    R(3) = gm_u32(R(4) + 0);
    R(0) = R(0) & 0xF3F0u;
    CR0(ctx, R(0));
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(5) = (uint32_t)(v_ >> 2); }
    R(0) = (rotl32(R(5), 0) & 0xFu) | (R(0) & ~0xFu);
    gm_set_u16(R(3) + 66, R(0));
    R(0) = gm_u8(R(6) + 15);
    R(3) = gm_u32(R(4) + 0);
    R(0) = R(0) & 0x3u;
    gm_set_u8(R(3) + 70, R(0));
    if (!CR_BIT(ctx, 4)) {
        R(0) = gm_u8(R(6) + 17);
        R(5) = gm_u8(R(6) + 16);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
        R(3) = gm_u32(R(4) + 0);
        R(0) = (rotl32(R(5), 2) & 0x3FCu) | (R(0) & ~0x3FCu);
        gm_set_u16(R(3) + 68, R(0));
        R(0) = gm_u8(R(6) + 18);
        R(3) = gm_u32(R(4) + 0);
        R(0) = R(0) & 0x7u;
        gm_set_u8(R(3) + 71, R(0));
        R(3) = gm_u32(R(4) + 0);
        R(0) = gm_u8(R(6) + 19);
        gm_set_u8(R(3) + 72, R(0));
        R(3) = gm_u32(R(4) + 0);
        R(0) = gm_u8(R(6) + 20);
        gm_set_u8(R(3) + 73, R(0));
    } else {
        R(3) = gm_u32(R(4) + 0);
        R(0) = 0;
        gm_set_u16(R(3) + 68, R(0));
        R(3) = gm_u32(R(4) + 0);
        gm_set_u8(R(3) + 71, R(0));
        R(3) = gm_u32(R(4) + 0);
        gm_set_u8(R(3) + 72, R(0));
        R(3) = gm_u32(R(4) + 0);
        gm_set_u8(R(3) + 73, R(0));
    }
}

/* 0x801E8270 fn_801E8270 - called by: the table at 80343ED0 */
static void wpad_e8270(GM_CTX) {
    R(6) = gm_u8(R(4) + 2);
    R(0) = gm_u8(R(4) + 1);
    R(3) = rotl32(R(3), 2) & 0x3FCu;
    R(7) = D_8039E330;
    R(0) = (rotl32(R(6), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    R(3) = gm_u32(R(7) + R(3));
    R(0) = R(0) & 0x9F1Fu;
    CR0(ctx, R(0));
    gm_set_u16(R(5) + 0, R(0));
    R(0) = gm_u8(R(3) + 2241);
    gm_set_u8(R(5) + 40, R(0));
    R(0) = gm_u32(R(3) + 2232);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0 - 4;
        gm_set_u8(R(5) + 41, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(5) + 41, R(0));
    }
    R(0) = gm_u8(R(4) + 1);
    R(0) = rotl32(R(0), 25) & 0x1u;
    gm_set_u32(R(3) + 2120, R(0));
}

/* 0x801E82D0 fn_801E82D0 - called by: the table at 80343ED4 */
static void wpad_e82d0(GM_CTX) {
    R(6) = gm_u8(R(4) + 2);
    R(0) = gm_u8(R(4) + 1);
    R(8) = rotl32(R(3), 2) & 0x3FCu;
    R(0) = (rotl32(R(6), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    R(7) = D_8039E330;
    R(6) = gm_u32(R(7) + R(8));
    R(0) = R(0) & 0x9F1Fu;
    CR0(ctx, R(0));
    gm_set_u16(R(5) + 0, R(0));
    R(0) = gm_u8(R(6) + 2241);
    gm_set_u8(R(5) + 40, R(0));
    R(0) = gm_u32(R(6) + 2232);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 1)) {
        R(0) = 0 - 4;
        gm_set_u8(R(5) + 41, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(5) + 41, R(0));
    }
    R(0) = gm_u8(R(4) + 1);
    R(8) = rotl32(R(3), 2) & 0x3FCu;
    R(0) = rotl32(R(0), 25) & 0x1u;
    gm_set_u32(R(6) + 2120, R(0));
    R(7) = D_8039E330;
    R(3) = gm_u8(R(4) + 3);
    R(0) = gm_u8(R(4) + 1);
    R(6) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(7) + R(8));
    R(6) = (uint32_t)(int16_t)R(6);
    R(0) = rotl32(R(0), 27) & 0x3u;
    R(6) = R(6) & 0xFFFFFFFCu;
    R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 2164);
    R(6) = (uint32_t)(int16_t)R(6);
    R(0) = R(6) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(7);
    gm_set_u16(R(5) + 2, R(0));
    R(6) = gm_u8(R(4) + 4);
    R(0) = gm_u8(R(4) + 2);
    R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 2166);
    R(6) = (uint32_t)(int16_t)R(6);
    R(0) = rotl32(R(0), 28) & 0x2u;
    R(6) = R(6) & 0xFFFFFFFCu;
    R(6) = (uint32_t)(int16_t)R(6);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(6) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(7);
    gm_set_u16(R(5) + 4, R(0));
    R(6) = gm_u8(R(4) + 5);
    R(0) = gm_u8(R(4) + 2);
    R(4) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(6) = (uint32_t)(int16_t)gm_u16(R(3) + 2168);
    R(3) = (uint32_t)(int16_t)R(4);
    R(0) = rotl32(R(0), 27) & 0x2u;
    R(3) = R(3) & 0xFFFFFFFCu;
    R(3) = (uint32_t)(int16_t)R(3);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(3) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(6);
    gm_set_u16(R(5) + 6, R(0));
}

/* 0x801E83E0 fn_801E83E0 - called by: the table at 80343ED8 */
static void wpad_e83e0(GM_CTX) {
    I2_FN(0x801E83E0u);
    R(7) = rotl32(R(3), 2) & 0x3FCu;
    R(6) = D_8039E330;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u32(R(1) + 8, R(5));
    NV_R(28, gm_u32(R(6) + R(7)));
    R(3) = gm_u8(R(4) + 2);
    R(0) = gm_u8(R(4) + 1);
    R(0) = (rotl32(R(3), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    R(0) = R(0) & 0x9F1Fu;
    CR0(ctx, R(0));
    gm_set_u16(R(5) + 0, R(0));
    R(0) = gm_u32(R(28) + 2232);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(5) + 41, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(5) + 41, R(0));
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x6u);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(5) + 41, R(0));
            } else {
                cr_cmp_u(ctx, 0, R(0), 0xAu);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 0 - 4;
                    gm_set_u8(R(5) + 41, R(0));
                } else {
                    R(0) = 0;
                    gm_set_u8(R(5) + 41, R(0));
                }
            }
        }
    }
    R(0) = gm_u8(R(28) + 2241);
    gm_set_u8(R(5) + 40, R(0));
    R(3) = D_803A1AB0;
    R(5) = 8;
    R(0) = gm_u8(R(4) + 1);
    R(4) = R(4) + 3;
    R(0) = rotl32(R(0), 25) & 0x1u;
    gm_set_u32(R(28) + 2120, R(0));
    BL(0x801E8490u, hle_memcpy);
    R(3) = R(29);
    R(4) = R(30) + 3;
    R(5) = 8;
    R(6) = 0;
    BL(0x801E84A4u, hle_fn_801EA520);
    R(0) = gm_u32(R(28) + 2112);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 2241);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x10u);
                if (CR_BIT(ctx, 2)) {
                    R(4) = gm_u32(R(1) + 8);
                    R(0) = gm_u8(R(30) + 5);
                    gm_set_u8(R(4) + 44, R(0));
                    R(0) = gm_u8(R(30) + 6);
                    gm_set_u8(R(4) + 45, R(0));
                    R(3) = gm_u8(R(30) + 9);
                    R(0) = gm_u8(R(30) + 10);
                    R(0) = (rotl32(R(3), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
                    R(0) = R(0) ^ 0xFFFFu;
                    gm_set_u16(R(4) + 42, R(0));
                }
            } else {
                R(5) = gm_u8(R(28) + 2242);
                R(3) = R(29);
                R(4) = R(1) + 8;
                R(6) = R(30) + 3;
                R(7) = 8;
                BL(0x801E8670u, hle_fn_801E7BE0);
            }
        } else {
            R(0) = rotl32(R(29), 2) & 0x3FCu;
            R(3) = D_8039E330;
            R(4) = gm_u32(R(1) + 8);
            R(3) = gm_u32(R(3) + R(0));
            R(0) = gm_u8(R(30) + 3);
            gm_set_u8(R(4) + 48, R(0));
            R(4) = gm_u32(R(1) + 8);
            R(0) = gm_u8(R(30) + 4);
            gm_set_u8(R(4) + 49, R(0));
            R(0) = gm_u8(R(30) + 5);
            R(5) = gm_u8(R(30) + 8);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 2190);
            R(4) = (uint32_t)(int16_t)R(0);
            R(6) = R(4) & 0xFFFFFFFCu;
            R(0) = rotl32(R(5), 30) & 0x3u;
            R(6) = (uint32_t)(int16_t)R(6);
            R(4) = gm_u32(R(1) + 8);
            R(0) = R(6) |R(0);
            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(5) = (uint32_t)(v_ >> 2); }
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(0) - R(7);
            gm_set_u16(R(4) + 42, R(0));
            R(0) = gm_u8(R(30) + 6);
            R(5) = gm_u8(R(30) + 8);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 2192);
            R(4) = (uint32_t)(int16_t)R(0);
            R(6) = R(4) & 0xFFFFFFFCu;
            R(0) = rotl32(R(5), 28) & 0x3u;
            R(6) = (uint32_t)(int16_t)R(6);
            R(4) = gm_u32(R(1) + 8);
            R(0) = R(6) |R(0);
            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(5) = (uint32_t)(v_ >> 4); }
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(0) - R(7);
            gm_set_u16(R(4) + 44, R(0));
            R(4) = gm_u8(R(30) + 7);
            R(0) = gm_u8(R(30) + 8);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(6) = (uint32_t)(int16_t)gm_u16(R(3) + 2194);
            R(4) = (uint32_t)(int16_t)R(4);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
            R(5) = R(4) & 0xFFFFFFFCu;
            R(4) = gm_u32(R(1) + 8);
            R(5) = (uint32_t)(int16_t)R(5);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(5) |R(0);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(0) - R(6);
            gm_set_u16(R(4) + 46, R(0));
            R(5) = gm_u32(R(1) + 8);
            R(0) = gm_u8(R(30) + 8);
            R(4) = gm_u16(R(5) + 0);
            R(0) = ~(R(0) | R(0));
            R(0) = rotl32(R(0), 13) & 0x6000u;
            R(0) = R(4) |R(0);
            gm_set_u16(R(5) + 0, R(0));
            R(0) = gm_u8(R(3) + 2321);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(3) + 2321, R(0));
                R(4) = gm_u32(R(1) + 8);
                R(0) = gm_u8(R(4) + 48);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(3) + 2178, R(0));
                R(4) = gm_u32(R(1) + 8);
                R(0) = gm_u8(R(4) + 49);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(3) + 2184, R(0));
            }
            R(5) = gm_u32(R(1) + 8);
            R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 2178);
            R(0) = gm_u8(R(5) + 48);
            R(4) = R(4) & 0xFFu;
            R(0) = R(0) - R(4);
            R(4) = (uint32_t)(int16_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(4), -128);
            R(0) = R(4);
            if (CR_BIT(ctx, 0)) R(0) = 0 - 128;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 127);
            if (CR_BIT(ctx, 1)) R(0) = 127;
            gm_set_u8(R(5) + 48, R(0));
            R(4) = gm_u32(R(1) + 8);
            R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 2184);
            R(0) = gm_u8(R(4) + 49);
            R(3) = R(3) & 0xFFu;
            R(0) = R(0) - R(3);
            R(3) = (uint32_t)(int16_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), -128);
            R(0) = R(3);
            if (CR_BIT(ctx, 0)) R(0) = 0 - 128;
            cr_cmp_s(ctx, 0, (int32_t)R(3), 127);
            if (CR_BIT(ctx, 1)) R(0) = 127;
            gm_set_u8(R(4) + 49, R(0));
        }
        R(3) = D_803A1AB0;
        R(5) = 8;
        R(4) = D_802F6D18;
        BL(0x801E86BCu, hle_memcmp__FPCvPCvUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 41);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0 - 7;
                gm_set_u8(R(31) + 41, R(0));
            }
        }
    }
}

/* 0x801E8700 fn_801E8700 - called by: the table at 80343EDC */
static void wpad_e8700(GM_CTX) {
    I2_FN(0x801E8700u);
    R(8) = rotl32(R(3), 2) & 0x3FCu;
    R(7) = D_8039E330;
    gm_set_u32(R(1) + 8, R(5));
    R(8) = gm_u32(R(7) + R(8));
    R(6) = gm_u8(R(4) + 2);
    R(0) = gm_u8(R(4) + 1);
    R(0) = (rotl32(R(6), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    R(0) = R(0) & 0x9F1Fu;
    CR0(ctx, R(0));
    gm_set_u16(R(5) + 0, R(0));
    R(5) = gm_u32(R(1) + 8);
    R(0) = gm_u8(R(8) + 2241);
    gm_set_u8(R(5) + 40, R(0));
    R(0) = gm_u32(R(8) + 2232);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 1)) {
        R(5) = gm_u32(R(1) + 8);
        R(0) = 0 - 4;
        gm_set_u8(R(5) + 41, R(0));
    } else {
        R(5) = gm_u32(R(1) + 8);
        R(0) = 0;
        gm_set_u8(R(5) + 41, R(0));
    }
    R(0) = gm_u8(R(4) + 1);
    R(11) = rotl32(R(3), 2) & 0x3FCu;
    R(6) = R(4) + 6;
    R(0) = rotl32(R(0), 25) & 0x1u;
    gm_set_u32(R(8) + 2120, R(0));
    R(10) = D_8039E330;
    R(7) = 12;
    R(5) = gm_u8(R(4) + 3);
    R(0) = gm_u8(R(4) + 1);
    R(9) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(10) + R(11));
    R(9) = (uint32_t)(int16_t)R(9);
    R(0) = rotl32(R(0), 27) & 0x3u;
    R(9) = R(9) & 0xFFFFFFFCu;
    R(11) = (uint32_t)(int16_t)gm_u16(R(5) + 2164);
    R(10) = (uint32_t)(int16_t)R(9);
    R(9) = gm_u32(R(1) + 8);
    R(0) = R(10) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(11);
    gm_set_u16(R(9) + 2, R(0));
    R(9) = gm_u8(R(4) + 4);
    R(0) = gm_u8(R(4) + 2);
    R(9) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(11) = (uint32_t)(int16_t)gm_u16(R(5) + 2166);
    R(9) = (uint32_t)(int16_t)R(9);
    R(0) = rotl32(R(0), 28) & 0x2u;
    R(10) = R(9) & 0xFFFFFFFCu;
    R(9) = gm_u32(R(1) + 8);
    R(10) = (uint32_t)(int16_t)R(10);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(10) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(11);
    gm_set_u16(R(9) + 4, R(0));
    R(9) = gm_u8(R(4) + 5);
    R(0) = gm_u8(R(4) + 2);
    R(4) = R(1) + 8;
    R(9) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(10) = (uint32_t)(int16_t)gm_u16(R(5) + 2168);
    R(5) = (uint32_t)(int16_t)R(9);
    R(0) = rotl32(R(0), 27) & 0x2u;
    R(9) = R(5) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(1) + 8);
    R(9) = (uint32_t)(int16_t)R(9);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(9) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(10);
    gm_set_u16(R(5) + 6, R(0));
    R(5) = gm_u8(R(8) + 2251);
    BL(0x801E883Cu, hle_fn_801E74C0);
}

/* 0x801E8850 fn_801E8850 - called by: the table at 80343EE0 */
static void wpad_e8850(GM_CTX) {
    I2_FN(0x801E8850u);
    R(8) = rotl32(R(3), 2) & 0x3FCu;
    R(7) = D_8039E330;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(6) = gm_u8(R(4) + 2);
    R(0) = gm_u8(R(4) + 1);
    R(0) = (rotl32(R(6), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    NV_R(31, gm_u32(R(7) + R(8)));
    R(0) = R(0) & 0x9F1Fu;
    CR0(ctx, R(0));
    gm_set_u16(R(5) + 0, R(0));
    R(0) = gm_u32(R(31) + 2232);
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0 - 4;
        gm_set_u8(R(5) + 41, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(5) + 41, R(0));
    }
    R(0) = gm_u8(R(31) + 2241);
    gm_set_u8(R(5) + 40, R(0));
    R(3) = D_803A1AB0;
    R(5) = 19;
    R(0) = gm_u8(R(4) + 1);
    R(4) = R(4) + 3;
    R(0) = rotl32(R(0), 25) & 0x1u;
    gm_set_u32(R(31) + 2120, R(0));
    BL(0x801E88E4u, hle_memcpy);
    R(3) = R(28);
    R(4) = R(29) + 3;
    R(5) = 19;
    R(6) = 0;
    BL(0x801E88F8u, hle_fn_801EA520);
    R(0) = gm_u32(R(31) + 2112);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 2241);
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(29) + 3);
            R(0) = gm_u8(R(29) + 4);
            R(0) = (rotl32(R(3), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
            gm_set_u16(R(30) + 42, R(0));
            R(3) = gm_u8(R(29) + 5);
            R(0) = gm_u8(R(29) + 6);
            R(0) = (rotl32(R(3), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
            gm_set_u16(R(30) + 44, R(0));
            R(3) = gm_u8(R(29) + 7);
            R(0) = gm_u8(R(29) + 8);
            R(0) = (rotl32(R(3), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
            gm_set_u16(R(30) + 46, R(0));
            R(3) = gm_u8(R(29) + 9);
            R(0) = gm_u8(R(29) + 10);
            R(0) = (rotl32(R(3), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
            gm_set_u16(R(30) + 48, R(0));
            R(0) = gm_u8(R(29) + 11);
            gm_set_u8(R(30) + 50, R(0));
            R(0) = gm_u8(R(29) + 13);
            gm_set_u8(R(30) + 51, R(0));
            R(3) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            cr_cmp_s(ctx, 0, (int32_t)R(3), 260);
            if (CR_BIT(ctx, 0)) {
                R(0) = R(3) - 250;
                cr_cmp_u(ctx, 0, R(0), 0x9u);
                if (CR_BIT(ctx, 1)) {
                    R(0) = R(3) - 240;
                    cr_cmp_u(ctx, 0, R(0), 0x9u);
                    if (CR_BIT(ctx, 1)) {
                        R(0) = R(3) - 212;
                        cr_cmp_u(ctx, 0, R(0), 0x1Bu);
                        if (CR_BIT(ctx, 1)) {
                            R(0) = 0;
                            gm_set_u8(R(31) + 2447, R(0));
                        } else {
                            R(0) = 1;
                            gm_set_u8(R(31) + 2447, R(0));
                        }
                    } else {
                        R(0) = 2;
                        gm_set_u8(R(31) + 2447, R(0));
                    }
                } else {
                    R(0) = 3;
                    gm_set_u8(R(31) + 2447, R(0));
                }
            } else {
                R(0) = 4;
                gm_set_u8(R(31) + 2447, R(0));
            }
            R(0) = gm_u8(R(31) + 2321);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(31) + 2321, R(0));
            }
        }
        R(3) = D_803A1AB0;
        R(5) = 19;
        R(4) = D_802F6D18;
        BL(0x801E89F4u, hle_memcmp__FPCvPCvUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 41);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0 - 7;
                gm_set_u8(R(30) + 41, R(0));
            }
        }
    }
}

/* 0x801E8A30 fn_801E8A30 - called by: the table at 80343EE4 */
static void wpad_e8a30(GM_CTX) {
    I2_FN(0x801E8A30u);
    gm_set_u32(R(1) + 8, R(5));
    R(8) = rotl32(R(3), 2) & 0x3FCu;
    NV_R(26, R(3));
    R(6) = gm_u8(R(4) + 2);
    R(7) = D_8039E330;
    R(0) = gm_u8(R(4) + 1);
    NV_R(27, R(4));
    R(0) = (rotl32(R(6), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    NV_R(28, gm_u32(R(7) + R(8)));
    R(0) = R(0) & 0x9F1Fu;
    CR0(ctx, R(0));
    NV_R(30, R(5));
    gm_set_u16(R(5) + 0, R(0));
    R(6) = gm_u32(R(28) + 2232);
    cr_cmp_u(ctx, 0, R(6), 0x1u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u8(R(5) + 41, R(0));
    } else {
        R(0) = R(6) - 3;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 1)) {
            R(0) = 0;
            gm_set_u8(R(5) + 41, R(0));
        } else {
            R(0) = R(6) - 6;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 1)) {
                R(0) = 0;
                gm_set_u8(R(5) + 41, R(0));
            } else {
                cr_cmp_u(ctx, 0, R(6), 0xDu);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 0 - 4;
                    gm_set_u8(R(5) + 41, R(0));
                } else {
                    R(0) = 0;
                    gm_set_u8(R(5) + 41, R(0));
                }
            }
        }
    }
    R(0) = gm_u8(R(28) + 2241);
    gm_set_u8(R(5) + 40, R(0));
    NV_R(29, rotl32(R(3), 2) & 0x3FCu);
    NV_R(31, D_8039E330);
    R(0) = gm_u8(R(4) + 1);
    R(3) = D_803A1AB0;
    R(0) = rotl32(R(0), 25) & 0x1u;
    gm_set_u32(R(28) + 2120, R(0));
    R(6) = gm_u8(R(4) + 3);
    R(0) = gm_u8(R(4) + 1);
    R(7) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(6) = gm_u32(R(31) + R(29));
    R(7) = (uint32_t)(int16_t)R(7);
    R(0) = rotl32(R(0), 27) & 0x3u;
    R(7) = R(7) & 0xFFFFFFFCu;
    R(8) = (uint32_t)(int16_t)gm_u16(R(6) + 2164);
    R(7) = (uint32_t)(int16_t)R(7);
    R(0) = R(7) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(8);
    gm_set_u16(R(5) + 2, R(0));
    R(7) = gm_u8(R(4) + 4);
    R(0) = gm_u8(R(4) + 2);
    R(7) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    R(8) = (uint32_t)(int16_t)gm_u16(R(6) + 2166);
    R(7) = (uint32_t)(int16_t)R(7);
    R(0) = rotl32(R(0), 28) & 0x2u;
    R(7) = R(7) & 0xFFFFFFFCu;
    R(7) = (uint32_t)(int16_t)R(7);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(7) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(8);
    gm_set_u16(R(5) + 4, R(0));
    R(7) = gm_u8(R(4) + 5);
    R(0) = gm_u8(R(4) + 2);
    R(4) = R(4) + 6;
    R(7) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    R(8) = (uint32_t)(int16_t)gm_u16(R(6) + 2168);
    R(6) = (uint32_t)(int16_t)R(7);
    R(0) = rotl32(R(0), 27) & 0x2u;
    R(6) = R(6) & 0xFFFFFFFCu;
    R(6) = (uint32_t)(int16_t)R(6);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(6) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(8);
    gm_set_u16(R(5) + 6, R(0));
    R(5) = 16;
    BL(0x801E8B88u, hle_memcpy);
    R(3) = R(26);
    R(4) = R(27) + 6;
    R(5) = 16;
    R(6) = 0;
    BL(0x801E8B9Cu, hle_fn_801EA520);
    R(0) = gm_u32(R(28) + 2112);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 2241);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x4u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(28) + 2232);
                    R(3) = R(26);
                    R(4) = R(1) + 8;
                    R(6) = R(27) + 6;
                    R(5) = R(0) & 0xFFu;
                    R(7) = 16;
                    BL(0x801E8D84u, hle_fn_801E80B0);
                }
            } else {
                R(5) = gm_u8(R(28) + 2242);
                R(3) = R(26);
                R(4) = R(1) + 8;
                R(6) = R(27) + 6;
                R(7) = 16;
                BL(0x801E8D5Cu, hle_fn_801E7BE0);
            }
        } else {
            R(3) = gm_u32(R(31) + R(29));
            R(4) = gm_u32(R(1) + 8);
            R(0) = gm_u8(R(27) + 6);
            gm_set_u8(R(4) + 48, R(0));
            R(4) = gm_u32(R(1) + 8);
            R(0) = gm_u8(R(27) + 7);
            gm_set_u8(R(4) + 49, R(0));
            R(0) = gm_u8(R(27) + 8);
            R(5) = gm_u8(R(27) + 11);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 2190);
            R(4) = (uint32_t)(int16_t)R(0);
            R(6) = R(4) & 0xFFFFFFFCu;
            R(0) = rotl32(R(5), 30) & 0x3u;
            R(6) = (uint32_t)(int16_t)R(6);
            R(4) = gm_u32(R(1) + 8);
            R(0) = R(6) |R(0);
            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(5) = (uint32_t)(v_ >> 2); }
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(0) - R(7);
            gm_set_u16(R(4) + 42, R(0));
            R(0) = gm_u8(R(27) + 9);
            R(5) = gm_u8(R(27) + 11);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 2192);
            R(4) = (uint32_t)(int16_t)R(0);
            R(6) = R(4) & 0xFFFFFFFCu;
            R(0) = rotl32(R(5), 28) & 0x3u;
            R(6) = (uint32_t)(int16_t)R(6);
            R(4) = gm_u32(R(1) + 8);
            R(0) = R(6) |R(0);
            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(5) = (uint32_t)(v_ >> 4); }
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(0) - R(7);
            gm_set_u16(R(4) + 44, R(0));
            R(4) = gm_u8(R(27) + 10);
            R(0) = gm_u8(R(27) + 11);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(6) = (uint32_t)(int16_t)gm_u16(R(3) + 2194);
            R(4) = (uint32_t)(int16_t)R(4);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
            R(5) = R(4) & 0xFFFFFFFCu;
            R(4) = gm_u32(R(1) + 8);
            R(5) = (uint32_t)(int16_t)R(5);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(5) |R(0);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(0) - R(6);
            gm_set_u16(R(4) + 46, R(0));
            R(5) = gm_u32(R(1) + 8);
            R(0) = gm_u8(R(27) + 11);
            R(4) = gm_u16(R(5) + 0);
            R(0) = ~(R(0) | R(0));
            R(0) = rotl32(R(0), 13) & 0x6000u;
            R(0) = R(4) |R(0);
            gm_set_u16(R(5) + 0, R(0));
            R(0) = gm_u8(R(3) + 2321);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(3) + 2321, R(0));
                R(4) = gm_u32(R(1) + 8);
                R(0) = gm_u8(R(4) + 48);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(3) + 2178, R(0));
                R(4) = gm_u32(R(1) + 8);
                R(0) = gm_u8(R(4) + 49);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(3) + 2184, R(0));
            }
            R(5) = gm_u32(R(1) + 8);
            R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 2178);
            R(0) = gm_u8(R(5) + 48);
            R(4) = R(4) & 0xFFu;
            R(0) = R(0) - R(4);
            R(4) = (uint32_t)(int16_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(4), -128);
            R(0) = R(4);
            if (CR_BIT(ctx, 0)) R(0) = 0 - 128;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 127);
            if (CR_BIT(ctx, 1)) R(0) = 127;
            gm_set_u8(R(5) + 48, R(0));
            R(4) = gm_u32(R(1) + 8);
            R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 2184);
            R(0) = gm_u8(R(4) + 49);
            R(3) = R(3) & 0xFFu;
            R(0) = R(0) - R(3);
            R(3) = (uint32_t)(int16_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), -128);
            R(0) = R(3);
            if (CR_BIT(ctx, 0)) R(0) = 0 - 128;
            cr_cmp_s(ctx, 0, (int32_t)R(3), 127);
            if (CR_BIT(ctx, 1)) R(0) = 127;
            gm_set_u8(R(4) + 49, R(0));
        }
        R(3) = D_803A1AB0;
        R(5) = 16;
        R(4) = D_802F6D18;
        BL(0x801E8D9Cu, hle_memcmp__FPCvPCvUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 41);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0 - 7;
                gm_set_u8(R(30) + 41, R(0));
            }
        }
    }
    R(11) = R(1) + 48;
}

/* 0x801E8DD0 fn_801E8DD0 - called by: the table at 80343EE8 */
static void wpad_e8dd0(GM_CTX) {
    I2_FN(0x801E8DD0u);
    R(8) = rotl32(R(3), 2) & 0x3FCu;
    R(7) = D_8039E330;
    NV_R(29, R(4));
    NV_R(28, R(3));
    gm_set_u32(R(1) + 8, R(5));
    NV_R(30, gm_u32(R(7) + R(8)));
    R(0) = gm_u8(R(4) + 2);
    R(6) = gm_u8(R(4) + 1);
    R(6) = (rotl32(R(0), 8) & 0xFF00u) | (R(6) & ~0xFF00u);
    R(0) = 0 - 4;
    R(7) = R(6) & 0x9F1Fu;
    CR0(ctx, R(7));
    R(6) = R(29) + 3;
    gm_set_u16(R(5) + 0, R(7));
    R(7) = 10;
    R(5) = gm_u32(R(1) + 8);
    gm_set_u8(R(5) + 41, R(0));
    R(5) = gm_u32(R(1) + 8);
    R(0) = gm_u8(R(30) + 2241);
    gm_set_u8(R(5) + 40, R(0));
    R(0) = gm_u8(R(4) + 1);
    R(4) = R(1) + 8;
    R(0) = rotl32(R(0), 25) & 0x1u;
    gm_set_u32(R(30) + 2120, R(0));
    R(5) = gm_u8(R(30) + 2251);
    BL(0x801E8E54u, hle_fn_801E74C0);
    NV_R(31, 0x803A0000u);
    R(4) = R(29) + 13;
    R(3) = D_803A1AB0;
    R(5) = 9;
    BL(0x801E8E68u, hle_memcpy);
    R(3) = R(28);
    R(4) = R(29) + 13;
    R(5) = 9;
    R(6) = 0;
    BL(0x801E8E7Cu, hle_fn_801EA520);
    R(0) = gm_u32(R(30) + 2112);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_803A1AB0;
        R(4) = D_802F6D18;
        R(5) = 9;
        BL(0x801E8E9Cu, hle_memcmp__FPCvPCvUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(1) + 8);
            R(0) = gm_u8(R(3) + 41);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0 - 7;
                gm_set_u8(R(3) + 41, R(0));
            }
        }
    }
}

/* 0x801E8EE0 fn_801E8EE0 - called by: the table at 80343EEC */
static void wpad_e8ee0(GM_CTX) {
    I2_FN(0x801E8EE0u);
    gm_set_u32(R(1) + 8, R(5));
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    NV_R(27, R(3));
    R(6) = D_8039E330;
    gm_set_u32(R(1) + 12, R(5));
    NV_R(29, gm_u32(R(6) + R(0)));
    NV_R(28, R(4));
    R(6) = gm_u8(R(4) + 2);
    R(0) = gm_u8(R(4) + 1);
    R(0) = (rotl32(R(6), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    R(0) = R(0) & 0x9F1Fu;
    CR0(ctx, R(0));
    gm_set_u16(R(5) + 0, R(0));
    R(0) = gm_u32(R(29) + 2232);
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    if (!CR_BIT(ctx, 1)) {
        R(5) = gm_u32(R(1) + 12);
        R(0) = 0;
        gm_set_u8(R(5) + 41, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(0), 0xBu);
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(1) + 12);
            R(0) = 0;
            gm_set_u8(R(5) + 41, R(0));
        } else {
            cr_cmp_u(ctx, 0, R(0), 0xFu);
            if (!CR_BIT(ctx, 2)) {
                R(5) = gm_u32(R(1) + 12);
                R(0) = 0 - 4;
                gm_set_u8(R(5) + 41, R(0));
            } else {
                R(5) = gm_u32(R(1) + 12);
                R(0) = 0;
                gm_set_u8(R(5) + 41, R(0));
            }
        }
    }
    R(5) = gm_u32(R(1) + 12);
    R(0) = gm_u8(R(29) + 2241);
    NV_R(30, rotl32(R(3), 2) & 0x3FCu);
    gm_set_u8(R(5) + 40, R(0));
    NV_R(31, D_8039E330);
    R(3) = R(27);
    R(6) = R(28) + 6;
    R(0) = gm_u8(R(4) + 1);
    R(7) = 10;
    R(0) = rotl32(R(0), 25) & 0x1u;
    gm_set_u32(R(29) + 2120, R(0));
    R(5) = gm_u8(R(4) + 3);
    R(0) = gm_u8(R(4) + 1);
    R(8) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(31) + R(30));
    R(8) = (uint32_t)(int16_t)R(8);
    R(0) = rotl32(R(0), 27) & 0x3u;
    R(8) = R(8) & 0xFFFFFFFCu;
    R(10) = (uint32_t)(int16_t)gm_u16(R(5) + 2164);
    R(9) = (uint32_t)(int16_t)R(8);
    R(8) = gm_u32(R(1) + 12);
    R(0) = R(9) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(10);
    gm_set_u16(R(8) + 2, R(0));
    R(8) = gm_u8(R(4) + 4);
    R(0) = gm_u8(R(4) + 2);
    R(8) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(10) = (uint32_t)(int16_t)gm_u16(R(5) + 2166);
    R(8) = (uint32_t)(int16_t)R(8);
    R(0) = rotl32(R(0), 28) & 0x2u;
    R(9) = R(8) & 0xFFFFFFFCu;
    R(8) = gm_u32(R(1) + 12);
    R(9) = (uint32_t)(int16_t)R(9);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(9) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(10);
    gm_set_u16(R(8) + 4, R(0));
    R(8) = gm_u8(R(4) + 5);
    R(0) = gm_u8(R(4) + 2);
    R(4) = R(1) + 12;
    R(8) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(9) = (uint32_t)(int16_t)gm_u16(R(5) + 2168);
    R(5) = (uint32_t)(int16_t)R(8);
    R(0) = rotl32(R(0), 27) & 0x2u;
    R(8) = R(5) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(1) + 12);
    R(8) = (uint32_t)(int16_t)R(8);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(8) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(9);
    gm_set_u16(R(5) + 6, R(0));
    R(5) = gm_u8(R(29) + 2251);
    BL(0x801E9044u, hle_fn_801E74C0);
    R(4) = R(28) + 16;
    R(3) = D_803A1AB0;
    R(5) = 6;
    BL(0x801E9058u, hle_memcpy);
    R(3) = R(27);
    R(4) = R(28) + 16;
    R(5) = 6;
    R(6) = 0;
    BL(0x801E906Cu, hle_fn_801EA520);
    R(0) = gm_u32(R(29) + 2112);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(29) + 2241);
        cr_cmp_u(ctx, 0, R(3), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(3), 0x2u);
            int go1 = 0;
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                R(0) = R(3) + 239;
                R(0) = R(0) & 0xFFu;
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (!CR_BIT(ctx, 1)) go1 = 1;
            }
            if (go1) {
                R(5) = gm_u8(R(29) + 2242);
                R(3) = R(27);
                R(4) = R(1) + 8;
                R(6) = R(28) + 16;
                R(7) = 6;
                BL(0x801E923Cu, hle_fn_801E7BE0);
            }
        } else {
            R(3) = gm_u32(R(31) + R(30));
            R(4) = gm_u32(R(1) + 8);
            R(0) = gm_u8(R(28) + 16);
            gm_set_u8(R(4) + 48, R(0));
            R(4) = gm_u32(R(1) + 8);
            R(0) = gm_u8(R(28) + 17);
            gm_set_u8(R(4) + 49, R(0));
            R(0) = gm_u8(R(28) + 18);
            R(5) = gm_u8(R(28) + 21);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 2190);
            R(4) = (uint32_t)(int16_t)R(0);
            R(6) = R(4) & 0xFFFFFFFCu;
            R(0) = rotl32(R(5), 30) & 0x3u;
            R(6) = (uint32_t)(int16_t)R(6);
            R(4) = gm_u32(R(1) + 8);
            R(0) = R(6) |R(0);
            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(5) = (uint32_t)(v_ >> 2); }
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(0) - R(7);
            gm_set_u16(R(4) + 42, R(0));
            R(0) = gm_u8(R(28) + 19);
            R(5) = gm_u8(R(28) + 21);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 2192);
            R(4) = (uint32_t)(int16_t)R(0);
            R(6) = R(4) & 0xFFFFFFFCu;
            R(0) = rotl32(R(5), 28) & 0x3u;
            R(6) = (uint32_t)(int16_t)R(6);
            R(4) = gm_u32(R(1) + 8);
            R(0) = R(6) |R(0);
            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(5) = (uint32_t)(v_ >> 4); }
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(0) - R(7);
            gm_set_u16(R(4) + 44, R(0));
            R(4) = gm_u8(R(28) + 20);
            R(0) = gm_u8(R(28) + 21);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(6) = (uint32_t)(int16_t)gm_u16(R(3) + 2194);
            R(4) = (uint32_t)(int16_t)R(4);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
            R(5) = R(4) & 0xFFFFFFFCu;
            R(4) = gm_u32(R(1) + 8);
            R(5) = (uint32_t)(int16_t)R(5);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(5) |R(0);
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(0) - R(6);
            gm_set_u16(R(4) + 46, R(0));
            R(5) = gm_u32(R(1) + 8);
            R(0) = gm_u8(R(28) + 21);
            R(4) = gm_u16(R(5) + 0);
            R(0) = ~(R(0) | R(0));
            R(0) = rotl32(R(0), 13) & 0x6000u;
            R(0) = R(4) |R(0);
            gm_set_u16(R(5) + 0, R(0));
            R(0) = gm_u8(R(3) + 2321);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(3) + 2321, R(0));
                R(4) = gm_u32(R(1) + 8);
                R(0) = gm_u8(R(4) + 48);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(3) + 2178, R(0));
                R(4) = gm_u32(R(1) + 8);
                R(0) = gm_u8(R(4) + 49);
                R(0) = (uint32_t)(int8_t)R(0);
                gm_set_u16(R(3) + 2184, R(0));
            }
            R(5) = gm_u32(R(1) + 8);
            R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 2178);
            R(0) = gm_u8(R(5) + 48);
            R(4) = R(4) & 0xFFu;
            R(0) = R(0) - R(4);
            R(4) = (uint32_t)(int16_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(4), -128);
            R(0) = R(4);
            if (CR_BIT(ctx, 0)) R(0) = 0 - 128;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 127);
            if (CR_BIT(ctx, 1)) R(0) = 127;
            gm_set_u8(R(5) + 48, R(0));
            R(4) = gm_u32(R(1) + 8);
            R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 2184);
            R(0) = gm_u8(R(4) + 49);
            R(3) = R(3) & 0xFFu;
            R(0) = R(0) - R(3);
            R(3) = (uint32_t)(int16_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), -128);
            R(0) = R(3);
            if (CR_BIT(ctx, 0)) R(0) = 0 - 128;
            cr_cmp_s(ctx, 0, (int32_t)R(3), 127);
            if (CR_BIT(ctx, 1)) R(0) = 127;
            gm_set_u8(R(4) + 49, R(0));
        }
        R(3) = D_803A1AB0;
        R(5) = 6;
        R(4) = D_802F6D18;
        BL(0x801E9254u, hle_memcmp__FPCvPCvUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(1) + 12);
            R(0) = gm_u8(R(3) + 41);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0 - 7;
                gm_set_u8(R(3) + 41, R(0));
            }
        }
    }
    R(11) = R(1) + 48;
}

/* 0x801E9290 fn_801E9290 - called by: the table at 80343F04 */
static void wpad_e9290(GM_CTX) {
    I2_FN(0x801E9290u);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(6) = D_8039E330;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    gm_set_u32(R(1) + 8, R(5));
    NV_R(31, gm_u32(R(6) + R(0)));
    R(0) = gm_u32(R(31) + 2232);
    cr_cmp_u(ctx, 0, R(0), 0xEu);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0 - 4;
        gm_set_u8(R(5) + 41, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(5) + 41, R(0));
    }
    R(0) = gm_u8(R(31) + 2241);
    gm_set_u8(R(5) + 40, R(0));
    R(3) = D_803A1AB0;
    R(5) = 21;
    R(4) = R(4) + 1;
    BL(0x801E9308u, hle_memcpy);
    R(3) = R(28);
    R(4) = R(29) + 1;
    R(5) = 21;
    R(6) = 0;
    BL(0x801E931Cu, hle_fn_801EA520);
    R(0) = gm_u32(R(31) + 2112);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 2241);
        cr_cmp_u(ctx, 0, R(0), 0x4u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 2232);
            R(3) = R(28);
            R(4) = R(1) + 8;
            R(6) = R(29) + 1;
            R(5) = R(0) & 0xFFu;
            R(7) = 21;
            BL(0x801E9350u, hle_fn_801E80B0);
        }
        R(3) = D_803A1AB0;
        R(5) = 21;
        R(4) = D_802F6D18;
        BL(0x801E9368u, hle_memcmp__FPCvPCvUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 41);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0 - 7;
                gm_set_u8(R(30) + 41, R(0));
            }
        }
    }
}

/* 0x801E93B0 fn_801E93B0 - called by: the table at 80343F08 */
static void wpad_e93b0(GM_CTX) {
    I2_FN(0x801E93B0u);
    NV_R(30, D_8042AAC8);
    R(0) = gm_u8(R(30) + R(3));
    R(7) = rotl32(R(3), 2) & 0x3FCu;
    R(6) = D_8039E330;
    gm_set_u32(R(1) + 8, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(28, gm_u32(R(6) + R(7)));
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(29, R(5));
    if (CR_BIT(ctx, 2)) {
        R(4) = D_8042AACC;
        R(0) = gm_u8(R(4) + R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 0;
            R(5) = 96;
            BL(0x801E9414u, memset_800046B4);
        }
    }
    R(3) = gm_u8(R(27) + 2);
    R(0) = gm_u8(R(27) + 1);
    R(0) = (rotl32(R(3), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    R(0) = R(0) & 0x9F1Fu;
    CR0(ctx, R(0));
    gm_set_u16(R(29) + 0, R(0));
    R(0) = gm_u32(R(28) + 2232);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u8(R(29) + 41, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x9u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0 - 4;
            gm_set_u8(R(29) + 41, R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(29) + 41, R(0));
        }
    }
    R(0) = gm_u8(R(28) + 2241);
    gm_set_u8(R(29) + 40, R(0));
    NV_R(31, 0);
    R(10) = rotl32(R(26), 2) & 0x3FCu;
    R(9) = D_8039E330;
    gm_set_u32(R(28) + 2120, R(31));
    R(3) = R(26);
    R(4) = R(1) + 8;
    R(6) = R(27) + 4;
    R(8) = gm_u8(R(27) + 3);
    R(5) = 0;
    R(0) = gm_u8(R(27) + 1);
    R(7) = 0;
    R(8) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(9) = gm_u32(R(9) + R(10));
    R(8) = (uint32_t)(int16_t)R(8);
    R(0) = rotl32(R(0), 26) & 0x2u;
    R(8) = R(8) & 0xFFFFFFFCu;
    R(9) = (uint32_t)(int16_t)gm_u16(R(9) + 2164);
    R(8) = (uint32_t)(int16_t)R(8);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(8) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(9);
    gm_set_u16(R(29) + 2, R(0));
    R(8) = gm_u8(R(27) + 2);
    R(0) = gm_u8(R(27) + 1);
    R(8) = rotl32(R(8), 3) & 0xFFFFFFF8u;
    R(9) = (uint32_t)(int16_t)gm_u16(R(29) + 6);
    R(8) = (uint32_t)(int16_t)R(8);
    R(0) = rotl32(R(0), 1) & 0xC0u;
    R(8) = R(8) & 0xFFFFFF00u;
    R(8) = (uint32_t)(int16_t)R(8);
    R(0) = R(8) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(9) |R(0);
    gm_set_u16(R(29) + 6, R(0));
    BL(0x801E94ECu, hle_fn_801E7960);
    R(3) = R(26);
    R(4) = R(1) + 8;
    R(6) = R(27) + 13;
    R(5) = 1;
    R(7) = 0;
    BL(0x801E9504u, hle_fn_801E7960);
    BL(0x801E9508u, OSDisableInterrupts_801B1140);
    R(5) = D_8042AACC;
    R(0) = 1;
    gm_set_u8(R(30) + R(26), R(0));
    R(0) = gm_u8(R(5) + R(26));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = (uint32_t)(int16_t)gm_u16(R(28) + 2168);
        R(0) = (uint32_t)(int16_t)gm_u16(R(29) + 6);
        R(0) = R(0) - R(4);
        gm_set_u16(R(29) + 6, R(0));
        R(0) = gm_u8(R(28) + 2248);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0xFFu;
        gm_set_u8(R(28) + 2248, R(0));
        gm_set_u8(R(5) + R(26), R(31));
        gm_set_u8(R(30) + R(26), R(31));
    }
    BL(0x801E954Cu, hle_OSRestoreInterrupts);
    R(11) = R(1) + 48;
}

/* 0x801E9570 fn_801E9570 - called by: the table at 80343F0C */
static void wpad_e9570(GM_CTX) {
    I2_FN(0x801E9570u);
    NV_R(30, D_8042AAC8);
    R(0) = gm_u8(R(30) + R(3));
    R(7) = rotl32(R(3), 2) & 0x3FCu;
    R(6) = D_8039E330;
    gm_set_u32(R(1) + 8, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(28, gm_u32(R(6) + R(7)));
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(29, R(5));
    if (CR_BIT(ctx, 2)) {
        R(4) = D_8042AACC;
        R(0) = gm_u8(R(4) + R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 0;
            R(5) = 96;
            BL(0x801E95D4u, memset_800046B4);
        }
    }
    R(3) = gm_u8(R(27) + 2);
    R(0) = gm_u8(R(27) + 1);
    R(0) = (rotl32(R(3), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    R(0) = R(0) & 0x9F1Fu;
    CR0(ctx, R(0));
    gm_set_u16(R(29) + 0, R(0));
    R(0) = gm_u32(R(28) + 2232);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u8(R(29) + 41, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x9u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0 - 4;
            gm_set_u8(R(29) + 41, R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(29) + 41, R(0));
        }
    }
    R(0) = gm_u8(R(28) + 2241);
    gm_set_u8(R(29) + 40, R(0));
    NV_R(31, 0);
    R(10) = rotl32(R(26), 2) & 0x3FCu;
    R(9) = D_8039E330;
    gm_set_u32(R(28) + 2120, R(31));
    R(3) = R(26);
    R(4) = R(1) + 8;
    R(6) = R(27) + 4;
    R(8) = gm_u8(R(27) + 3);
    R(5) = 2;
    R(0) = gm_u8(R(27) + 1);
    R(7) = 0;
    R(8) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(9) = gm_u32(R(9) + R(10));
    R(8) = (uint32_t)(int16_t)R(8);
    R(0) = rotl32(R(0), 26) & 0x2u;
    R(8) = R(8) & 0xFFFFFFFCu;
    R(9) = (uint32_t)(int16_t)gm_u16(R(9) + 2166);
    R(8) = (uint32_t)(int16_t)R(8);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(8) |R(0);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(9);
    gm_set_u16(R(29) + 4, R(0));
    R(0) = gm_u8(R(27) + 1);
    R(8) = gm_u8(R(27) + 2);
    R(0) = rotl32(R(0), 29) & 0xCu;
    R(9) = (uint32_t)(int16_t)gm_u16(R(29) + 6);
    R(0) = (rotl32(R(8), 31) & 0x30u) | (R(0) & ~0x30u);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(9) |R(0);
    gm_set_u16(R(29) + 6, R(0));
    BL(0x801E969Cu, hle_fn_801E7960);
    R(3) = R(26);
    R(4) = R(1) + 8;
    R(6) = R(27) + 13;
    R(5) = 3;
    R(7) = 0;
    BL(0x801E96B4u, hle_fn_801E7960);
    BL(0x801E96B8u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(30) + R(26));
    R(5) = D_8042AACC;
    R(4) = 1;
    gm_set_u8(R(5) + R(26), R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(5) + R(26));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = (uint32_t)(int16_t)gm_u16(R(28) + 2168);
            R(0) = (uint32_t)(int16_t)gm_u16(R(29) + 6);
            R(0) = R(0) - R(4);
            gm_set_u16(R(29) + 6, R(0));
            R(0) = gm_u8(R(28) + 2248);
            R(0) = cntlzw(R(0));
            R(0) = rotl32(R(0), 27) & 0xFFu;
            gm_set_u8(R(28) + 2248, R(0));
            gm_set_u8(R(5) + R(26), R(31));
            gm_set_u8(R(30) + R(26), R(31));
        }
    }
    BL(0x801E9708u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 48;
}

/* 0x801E9720 fn_801E9720 - called by: the table at 80343E9C, the table at 80343EA0, the table at 80343EA4, the table at 80343EA8, the table at 80343EAC, the table at 80343EB0, the table at 80343EB4, the table at 80343EB8, the table at 80343EBC, the table at 80343EC0, the table at 80343EC4, the table at 80343EC8, the table at 80343ECC, the table at 80343EF0, the table at 80343EF4, the table at 80343EF8, the table at 80343EFC, the table at 80343F00 */
static void wpad_e9720(GM_CTX) {

}

/* 0x801E9730 fn_801E9730 - called by: fn_801E65F0 */
static void wpad_e9730(GM_CTX) {
    I2_FN(0x801E9730u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(30, D_80344400);
    NV_R(16, gm_u32(R(4) + R(0)));
    BL(0x801E9760u, hle_OSGetTick);
    R(0) = rotl32(R(3), 24) & 0xFFu;
    gm_set_u8(D_8042AAE3, R(0));
    BL(0x801E976Cu, hle_OSGetTick);
    R(0) = rotl32(R(3), 16) & 0x3Fu;
    gm_set_u8(D_8042AAE2, R(0));
    BL(0x801E9778u, hle_OSGetTick);
    R(6) = gm_u8(D_8042AAE2);
    R(3) = rotl32(R(3), 8) & 0xFFu;
    R(0) = gm_u8(D_8042AAE3);
    R(4) = R(3) & 0x4Cu;
    CR0(ctx, R(4));
    R(3) = 0x92490000u;
    R(11) = 255;
    R(7) = (int32_t)R(0) * (int32_t)R(6);
    R(5) = 0x80810000u;
    R(8) = R(3) + 9363;
    gm_set_u8(D_8042AAE1, R(4));
    R(0) = D_80808081;
    R(5) = 2;
    R(10) = R(4) + R(7);
    gm_set_u8(D_8042AAE0, R(11));
    R(9) = ((uint64_t)R(0) * R(10)) >> 32;
    R(3) = D_80344400_30;
    R(7) = 0;
    R(9) = rotl32(R(9), 25) & 0x1FFFFFFu;
    R(9) = (int32_t)R(9) * 255;
    R(9) = R(10) - R(9);
    R(10) = R(9) & 0xFFu;
    R(8) = ((int64_t)(int32_t)R(8) * (int32_t)R(10)) >> 32;
    R(8) = R(8) + R(10);
    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(8) = (uint32_t)(v_ >> 2); }
    R(9) = rotl32(R(8), 1) & 0x1u;
    R(8) = R(8) + R(9);
    R(8) = (int32_t)R(8) * 7;
    R(8) = R(10) - R(8);
    NV_R(15, R(8) & 0xFFu);
    R(8) = (int32_t)R(15) * 6;
    NV_R(14, R(8) & 0xFFu);
    ctx->ctr = R(5);
    for (;;) {
        R(5) = R(10) & 0xFFu;
        R(8) = R(7) & 0xFFu;
        R(9) = (int32_t)R(5) * (int32_t)R(6);
        R(7) = R(7) + 5;
        R(5) = R(1) + 40;
        R(5) = R(5) + R(8);
        R(9) = R(4) + R(9);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(9) = R(8) & 0xFFu;
        R(8) = (int32_t)R(9) * (int32_t)R(6);
        R(9) = gm_u8(R(3) + R(9));
        gm_set_u8(R(5) + 0, R(9));
        R(9) = R(4) + R(8);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(9) = R(8) & 0xFFu;
        R(8) = (int32_t)R(9) * (int32_t)R(6);
        R(9) = gm_u8(R(3) + R(9));
        gm_set_u8(R(5) + 1, R(9));
        R(9) = R(4) + R(8);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(9) = R(8) & 0xFFu;
        R(8) = (int32_t)R(9) * (int32_t)R(6);
        R(9) = gm_u8(R(3) + R(9));
        gm_set_u8(R(5) + 2, R(9));
        R(9) = R(4) + R(8);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(9) = R(8) & 0xFFu;
        R(8) = (int32_t)R(9) * (int32_t)R(6);
        R(9) = gm_u8(R(3) + R(9));
        gm_set_u8(R(5) + 3, R(9));
        R(9) = R(4) + R(8);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(10) = R(8) & 0xFFu;
        R(8) = gm_u8(R(3) + R(10));
        gm_set_u8(R(5) + 4, R(8));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    NV_R(19, D_80344400);
    gm_set_u8(D_8042AAE3, R(10));
    NV_R(17, R(14) + R(19));
    R(4) = gm_u8(R(19) + R(14));
    R(5) = gm_u8(R(17) + 1);
    R(3) = D_80344400_1260;
    R(6) = gm_u8(R(17) + 2);
    R(7) = gm_u8(R(17) + 3);
    R(8) = gm_u8(R(17) + 4);
    R(9) = gm_u8(R(17) + 5);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E98F4u, hle_fn_801EA8F0);
    NV_R(27, gm_u8(R(1) + 47));
    R(3) = D_80344400_127C;
    gm_set_u32(R(1) + 8, R(27));
    NV_R(28, gm_u8(R(1) + 48));
    gm_set_u32(R(1) + 12, R(28));
    NV_R(29, gm_u8(R(1) + 49));
    NV_R(26, gm_u8(R(1) + 46));
    NV_R(25, gm_u8(R(1) + 45));
    NV_R(24, gm_u8(R(1) + 44));
    R(10) = R(26);
    NV_R(23, gm_u8(R(1) + 43));
    R(9) = R(25);
    NV_R(22, gm_u8(R(1) + 42));
    R(8) = R(24);
    NV_R(21, gm_u8(R(1) + 41));
    R(7) = R(23);
    gm_set_u32(R(1) + 16, R(29));
    R(6) = R(22);
    R(4) = gm_u8(R(1) + 40);
    R(5) = R(21);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E994Cu, hle_fn_801EA8F0);
    NV_R(31, D_80344400_30);
    NV_R(18, gm_u8(R(1) + 40));
    R(0) = gm_u8(R(31) + R(27));
    R(3) = D_80344400_12A4;
    gm_set_u32(R(1) + 8, R(0));
    R(0) = gm_u8(R(31) + R(28));
    gm_set_u32(R(1) + 12, R(0));
    R(0) = gm_u8(R(31) + R(29));
    gm_set_u32(R(1) + 16, R(0));
    R(4) = gm_u8(R(31) + R(18));
    R(5) = gm_u8(R(31) + R(21));
    R(6) = gm_u8(R(31) + R(22));
    R(7) = gm_u8(R(31) + R(23));
    R(8) = gm_u8(R(31) + R(24));
    R(9) = gm_u8(R(31) + R(25));
    R(10) = gm_u8(R(31) + R(26));
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E9994u, hle_fn_801EA8F0);
    BL(0x801E9998u, OSDisableInterrupts_801B1140);
    R(4) = gm_u8(R(31) + R(22));
    R(5) = gm_u8(R(31) + R(18));
    R(0) = rotl32(R(4), 29) & 0xE0000000u;
    R(9) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(0) - R(9);
    gm_set_u32(R(1) + 52, R(3));
    R(7) = rotl32(R(0), 3) & 0xFFFFFFFFu;
    R(8) = rotl32(R(5), 1) & 0x1u;
    R(0) = rotl32(R(5), 29) & 0xE0000000u;
    R(10) = gm_u8(R(31) + R(25));
    R(11) = gm_u8(R(19) + R(14));
    R(0) = R(0) - R(8);
    R(9) = R(7) + R(9);
    R(3) = gm_u8(R(31) + R(28));
    R(7) = rotl32(R(0), 3) & 0xFFFFFFFFu;
    R(12) = R(11) ^R(10);
    R(0) = R(9) & 0xFFu;
    R(9) = rotl32(R(3), 29) & 0xE0000000u;
    NV_R(14, R(7) + R(8));
    R(3) = rotl32(R(3), 1) & 0x1u;
    NV_R(18, R(9) - R(3));
    { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(12); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(11) = res_; }
    { uint32_t a_ = R(0); R(9) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    R(7) = gm_u8(R(31) + R(21));
    R(8) = gm_u8(R(17) + 1);
    R(0) = R(14) & 0xFFu;
    R(6) = gm_u8(R(31) + R(27));
    { uint32_t s_ = R(9) & 63; R(9) = s_ > 31 ? 0 : R(12) << s_; }
    NV_R(14, R(8) ^R(7));
    NV_R(18, rotl32(R(18), 3) & 0xFFFFFFFFu);
    R(3) = R(18) + R(3);
    NV_R(18, gm_u8(R(17) + 3));
    { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(14); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(8) = res_; }
    { uint32_t a_ = R(0); R(0) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    R(3) = R(3) & 0xFFu;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(14) << s_; }
    NV_R(14, R(11) |R(9));
    R(8) = R(8) |R(0);
    R(0) = gm_u8(R(17) + 4);
    R(12) = R(8) & 0xFFu;
    gm_set_u32(R(1) + 64, R(0));
    R(8) = rotl32(R(6), 29) & 0xE0000000u;
    R(9) = rotl32(R(6), 1) & 0x1u;
    R(8) = R(8) - R(9);
    R(11) = gm_u8(R(31) + R(26));
    R(8) = rotl32(R(8), 3) & 0xFFFFFFFFu;
    R(0) = gm_u8(R(17) + 2);
    R(9) = R(8) + R(9);
    R(12) = R(12) - R(10);
    R(8) = R(0) ^R(11);
    NV_R(14, R(14) & 0xFFu);
    R(0) = R(6) ^R(12);
    gm_set_u32(R(1) + 60, R(0));
    { uint32_t s_ = R(3) & 63; int32_t v_ = (int32_t)R(8); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(12) = res_; }
    R(0) = gm_u8(R(31) + R(24));
    { uint32_t a_ = R(3); R(19) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    { uint32_t s_ = R(19) & 63; R(8) = s_ > 31 ? 0 : R(8) << s_; }
    NV_R(18, R(18) ^R(0));
    NV_R(19, R(9) & 0xFFu);
    R(9) = gm_u8(R(31) + R(29));
    R(8) = R(12) |R(8);
    { uint32_t s_ = R(19) & 63; int32_t v_ = (int32_t)R(18); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(20) = res_; }
    { uint32_t a_ = R(19); R(12) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    R(8) = R(8) & 0xFFu;
    { uint32_t s_ = R(12) & 63; R(12) = s_ > 31 ? 0 : R(18) << s_; }
    NV_R(18, R(14) - R(9));
    NV_R(14, R(8) - R(4));
    R(8) = gm_u8(R(31) + R(23));
    R(12) = R(20) |R(12);
    NV_R(19, R(12) & 0xFFu);
    R(5) = R(5) ^R(14);
    R(12) = R(0) ^R(18);
    NV_R(18, R(19) - R(8));
    NV_R(20, R(5) & 0xFFu);
    R(4) = R(4) ^R(18);
    R(12) = R(12) & 0xFFu;
    gm_set_u8(R(1) + 56, R(12));
    NV_R(19, R(4) & 0xFFu);
    R(12) = gm_u32(R(1) + 60);
    R(4) = gm_u32(R(1) + 64);
    NV_R(14, R(12) & 0xFFu);
    R(5) = R(4) ^R(7);
    R(7) = rotl32(R(11), 29) & 0xE0000000u;
    R(4) = rotl32(R(11), 1) & 0x1u;
    R(11) = R(7) - R(4);
    R(7) = gm_u8(R(17) + 5);
    R(11) = rotl32(R(11), 3) & 0xFFFFFFFFu;
    R(12) = R(5) & 0xFFu;
    R(4) = R(11) + R(4);
    R(5) = R(7) ^R(6);
    R(6) = R(4) & 0xFFu;
    R(4) = gm_u8(R(1) + 56);
    { uint32_t s_ = R(6) & 63; int32_t v_ = (int32_t)R(12); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(11) = res_; }
    NV_R(17, R(5) & 0xFFu);
    { uint32_t a_ = R(6); R(7) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    R(5) = R(14);
    { uint32_t s_ = R(3) & 63; int32_t v_ = (int32_t)R(17); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(18) = res_; }
    R(6) = R(20);
    { uint32_t a_ = R(3); R(3) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    { uint32_t s_ = R(7) & 63; R(12) = s_ > 31 ? 0 : R(12) << s_; }
    { uint32_t s_ = R(3) & 63; R(17) = s_ > 31 ? 0 : R(17) << s_; }
    R(7) = R(19);
    R(11) = R(11) |R(12);
    R(3) = D_80344400_12CC;
    R(12) = R(18) |R(17);
    NV_R(17, R(11) & 0xFFu);
    R(11) = R(12) & 0xFFu;
    R(12) = R(17) - R(8);
    R(8) = R(11) - R(10);
    R(10) = R(0) ^R(12);
    R(0) = R(9) ^R(8);
    NV_R(18, R(10) & 0xFFu);
    NV_R(17, R(0) & 0xFFu);
    R(8) = R(18);
    R(9) = R(17);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E9B6Cu, hle_fn_801EA8F0);
    R(0) = R(15) + 2;
    R(3) = R(15) + 1;
    R(0) = rotl32(R(0), 8) & 0xFFFFFF00u;
    R(11) = gm_u8(R(1) + 40);
    R(10) = rotl32(R(3), 8) & 0xFFFFFF00u;
    R(3) = D_80344400_12E8;
    R(4) = R(18) + R(10);
    gm_set_u32(R(1) + 68, R(4));
    R(7) = R(27) + R(0);
    R(5) = R(24) + R(0);
    NV_R(15, R(26) + R(0));
    R(4) = R(23) + R(0);
    gm_set_u32(R(1) + 72, R(4));
    R(6) = R(17) + R(10);
    R(4) = gm_u8(R(1) + 56);
    NV_R(27, R(28) + R(0));
    R(9) = R(25) + R(0);
    R(8) = R(20) + R(10);
    R(4) = R(4) + R(10);
    gm_set_u32(R(1) + 76, R(4));
    R(4) = R(22) + R(0);
    NV_R(24, R(19) + R(10));
    gm_set_u32(R(1) + 80, R(4));
    R(4) = R(14) + R(10);
    R(12) = R(11) + R(10);
    NV_R(28, R(11) + R(0));
    NV_R(26, R(21) + R(0));
    R(11) = R(23) + R(10);
    NV_R(22, R(22) + R(10));
    R(10) = R(21) + R(10);
    NV_R(21, gm_u32(R(1) + 68));
    NV_R(25, R(29) + R(0));
    R(7) = gm_u8(R(7) + R(31));
    R(0) = gm_u8(R(21) + R(31));
    NV_R(21, gm_u32(R(1) + 72));
    NV_R(23, R(0) ^R(7));
    R(6) = gm_u8(R(6) + R(31));
    NV_R(21, gm_u8(R(21) + R(31)));
    R(5) = gm_u8(R(5) + R(31));
    NV_R(21, R(0) ^R(21));
    R(0) = gm_u8(R(4) + R(31));
    R(4) = R(6) ^R(7);
    R(6) = R(6) ^R(5);
    R(7) = gm_u8(R(27) + R(31));
    R(5) = R(0) ^R(5);
    R(10) = gm_u8(R(10) + R(31));
    NV_R(27, R(0) ^R(7));
    R(0) = gm_u8(R(9) + R(31));
    R(7) = R(10) ^R(7);
    R(9) = gm_u8(R(8) + R(31));
    R(8) = gm_u8(R(25) + R(31));
    NV_R(25, gm_u8(R(24) + R(31)));
    NV_R(24, R(9) ^R(0));
    R(10) = gm_u8(R(28) + R(31));
    NV_R(28, R(9) ^R(8));
    R(9) = gm_u8(R(11) + R(31));
    R(8) = R(25) ^R(8);
    NV_R(25, R(25) ^R(10));
    R(10) = gm_u32(R(1) + 76);
    R(0) = R(9) ^R(0);
    R(11) = gm_u32(R(1) + 80);
    R(10) = gm_u8(R(10) + R(31));
    R(11) = gm_u8(R(11) + R(31));
    R(9) = gm_u8(R(26) + R(31));
    NV_R(26, R(10) ^R(11));
    NV_R(15, gm_u8(R(15) + R(31)));
    R(10) = R(10) ^R(9);
    R(11) = gm_u8(R(12) + R(31));
    R(9) = gm_u8(R(22) + R(31));
    R(11) = R(11) ^R(15);
    gm_set_u8(R(1) + 32, R(21));
    R(9) = R(9) ^R(15);
    gm_set_u8(R(1) + 33, R(24));
    gm_set_u8(R(1) + 34, R(4));
    gm_set_u8(R(1) + 35, R(26));
    gm_set_u8(R(1) + 36, R(5));
    gm_set_u8(R(1) + 37, R(8));
    gm_set_u8(R(1) + 38, R(11));
    gm_set_u8(R(1) + 24, R(10));
    gm_set_u8(R(1) + 25, R(6));
    gm_set_u8(R(1) + 26, R(25));
    gm_set_u8(R(1) + 27, R(28));
    gm_set_u8(R(1) + 28, R(23));
    gm_set_u8(R(1) + 29, R(27));
    gm_set_u8(R(1) + 30, R(0));
    gm_set_u8(R(1) + 31, R(9));
    gm_set_u8(R(1) + 39, R(7));
    gm_set_u32(R(1) + 8, R(7));
    R(4) = gm_u8(R(1) + 32);
    R(5) = gm_u8(R(1) + 33);
    R(6) = gm_u8(R(1) + 34);
    R(7) = gm_u8(R(1) + 35);
    R(8) = gm_u8(R(1) + 36);
    R(9) = gm_u8(R(1) + 37);
    R(10) = gm_u8(R(1) + 38);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E9CF0u, hle_fn_801EA8F0);
    R(0) = gm_u8(R(1) + 31);
    R(3) = D_80344400_1308;
    gm_set_u32(R(1) + 8, R(0));
    R(4) = gm_u8(R(1) + 24);
    R(5) = gm_u8(R(1) + 25);
    R(6) = gm_u8(R(1) + 26);
    R(7) = gm_u8(R(1) + 27);
    R(8) = gm_u8(R(1) + 28);
    R(9) = gm_u8(R(1) + 29);
    R(10) = gm_u8(R(1) + 30);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E9D20u, hle_fn_801EA8F0);
    R(3) = 0;
    R(5) = R(1) + 40;
    { uint32_t a_ = R(3); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    R(0) = 1;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2324, R(4));
    R(0) = 2;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2325, R(4));
    R(0) = 3;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    R(0) = 4;
    gm_set_u8(R(16) + 2326, R(4));
    R(3) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(0) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2327, R(3));
    R(3) = 5;
    R(0) = gm_u8(R(5) + R(0));
    { uint32_t a_ = R(3); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2328, R(0));
    R(0) = 6;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2329, R(4));
    R(0) = 7;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2330, R(4));
    R(0) = 8;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2331, R(4));
    R(0) = 9;
    R(3) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(0) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2332, R(3));
    R(3) = R(16) + 2340;
    R(0) = gm_u8(R(5) + R(0));
    R(4) = R(1) + 32;
    gm_set_u8(R(16) + 2333, R(0));
    R(5) = 8;
    R(0) = gm_u8(R(1) + 56);
    gm_set_u8(R(16) + 2334, R(17));
    gm_set_u8(R(16) + 2335, R(18));
    gm_set_u8(R(16) + 2336, R(19));
    gm_set_u8(R(16) + 2337, R(20));
    gm_set_u8(R(16) + 2338, R(14));
    gm_set_u8(R(16) + 2339, R(0));
    BL(0x801E9DF0u, hle_memcpy);
    R(3) = R(16) + 2348;
    R(4) = R(1) + 24;
    R(5) = 8;
    BL(0x801E9E00u, hle_memcpy);
    R(3) = gm_u32(R(1) + 52);
    BL(0x801E9E08u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 160;
}

/* 0x801E9E20 fn_801E9E20 - called by: fn_801E65F0 */
static void wpad_e9e20(GM_CTX) {
    I2_FN(0x801E9E20u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(30, D_80344400);
    NV_R(16, gm_u32(R(4) + R(0)));
    BL(0x801E9E50u, hle_OSGetTick);
    R(0) = rotl32(R(3), 24) & 0xFFu;
    gm_set_u8(D_8042AAE3, R(0));
    BL(0x801E9E5Cu, hle_OSGetTick);
    R(0) = rotl32(R(3), 16) & 0x3Fu;
    gm_set_u8(D_8042AAE2, R(0));
    BL(0x801E9E68u, hle_OSGetTick);
    R(6) = gm_u8(D_8042AAE2);
    R(3) = rotl32(R(3), 8) & 0xFFu;
    R(0) = gm_u8(D_8042AAE3);
    R(4) = R(3) & 0x4Cu;
    CR0(ctx, R(4));
    R(3) = 0x92490000u;
    R(11) = 255;
    R(7) = (int32_t)R(0) * (int32_t)R(6);
    R(5) = 0x80810000u;
    R(8) = R(3) + 9363;
    gm_set_u8(D_8042AAE1, R(4));
    R(0) = D_80808081;
    R(5) = 2;
    R(10) = R(4) + R(7);
    gm_set_u8(D_8042AAE0, R(11));
    R(9) = ((uint64_t)R(0) * R(10)) >> 32;
    R(3) = D_80344400_960;
    R(7) = 0;
    R(9) = rotl32(R(9), 25) & 0x1FFFFFFu;
    R(9) = (int32_t)R(9) * 255;
    R(9) = R(10) - R(9);
    R(10) = R(9) & 0xFFu;
    R(8) = ((int64_t)(int32_t)R(8) * (int32_t)R(10)) >> 32;
    R(8) = R(8) + R(10);
    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(8) = (uint32_t)(v_ >> 2); }
    R(9) = rotl32(R(8), 1) & 0x1u;
    R(8) = R(8) + R(9);
    R(8) = (int32_t)R(8) * 7;
    R(8) = R(10) - R(8);
    NV_R(15, R(8) & 0xFFu);
    R(8) = (int32_t)R(15) * 6;
    NV_R(14, R(8) & 0xFFu);
    ctx->ctr = R(5);
    for (;;) {
        R(5) = R(10) & 0xFFu;
        R(8) = R(7) & 0xFFu;
        R(9) = (int32_t)R(5) * (int32_t)R(6);
        R(7) = R(7) + 5;
        R(5) = R(1) + 40;
        R(5) = R(5) + R(8);
        R(9) = R(4) + R(9);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(9) = R(8) & 0xFFu;
        R(8) = (int32_t)R(9) * (int32_t)R(6);
        R(9) = gm_u8(R(3) + R(9));
        gm_set_u8(R(5) + 0, R(9));
        R(9) = R(4) + R(8);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(9) = R(8) & 0xFFu;
        R(8) = (int32_t)R(9) * (int32_t)R(6);
        R(9) = gm_u8(R(3) + R(9));
        gm_set_u8(R(5) + 1, R(9));
        R(9) = R(4) + R(8);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(9) = R(8) & 0xFFu;
        R(8) = (int32_t)R(9) * (int32_t)R(6);
        R(9) = gm_u8(R(3) + R(9));
        gm_set_u8(R(5) + 2, R(9));
        R(9) = R(4) + R(8);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(9) = R(8) & 0xFFu;
        R(8) = (int32_t)R(9) * (int32_t)R(6);
        R(9) = gm_u8(R(3) + R(9));
        gm_set_u8(R(5) + 3, R(9));
        R(9) = R(4) + R(8);
        R(8) = ((uint64_t)R(0) * R(9)) >> 32;
        R(8) = rotl32(R(8), 25) & 0x1FFFFFFu;
        R(8) = (int32_t)R(8) * 255;
        R(8) = R(9) - R(8);
        R(10) = R(8) & 0xFFu;
        R(8) = gm_u8(R(3) + R(10));
        gm_set_u8(R(5) + 4, R(8));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    NV_R(19, D_80344400_930);
    gm_set_u8(D_8042AAE3, R(10));
    NV_R(17, R(14) + R(19));
    R(4) = gm_u8(R(19) + R(14));
    R(5) = gm_u8(R(17) + 1);
    R(3) = D_80344400_1260;
    R(6) = gm_u8(R(17) + 2);
    R(7) = gm_u8(R(17) + 3);
    R(8) = gm_u8(R(17) + 4);
    R(9) = gm_u8(R(17) + 5);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801E9FE4u, hle_fn_801EA8F0);
    NV_R(27, gm_u8(R(1) + 47));
    R(3) = D_80344400_127C;
    gm_set_u32(R(1) + 8, R(27));
    NV_R(28, gm_u8(R(1) + 48));
    gm_set_u32(R(1) + 12, R(28));
    NV_R(29, gm_u8(R(1) + 49));
    NV_R(26, gm_u8(R(1) + 46));
    NV_R(25, gm_u8(R(1) + 45));
    NV_R(24, gm_u8(R(1) + 44));
    R(10) = R(26);
    NV_R(23, gm_u8(R(1) + 43));
    R(9) = R(25);
    NV_R(22, gm_u8(R(1) + 42));
    R(8) = R(24);
    NV_R(21, gm_u8(R(1) + 41));
    R(7) = R(23);
    gm_set_u32(R(1) + 16, R(29));
    R(6) = R(22);
    R(4) = gm_u8(R(1) + 40);
    R(5) = R(21);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801EA03Cu, hle_fn_801EA8F0);
    NV_R(31, D_80344400_960);
    NV_R(18, gm_u8(R(1) + 40));
    R(0) = gm_u8(R(31) + R(27));
    R(3) = D_80344400_12A4;
    gm_set_u32(R(1) + 8, R(0));
    R(0) = gm_u8(R(31) + R(28));
    gm_set_u32(R(1) + 12, R(0));
    R(0) = gm_u8(R(31) + R(29));
    gm_set_u32(R(1) + 16, R(0));
    R(4) = gm_u8(R(31) + R(18));
    R(5) = gm_u8(R(31) + R(21));
    R(6) = gm_u8(R(31) + R(22));
    R(7) = gm_u8(R(31) + R(23));
    R(8) = gm_u8(R(31) + R(24));
    R(9) = gm_u8(R(31) + R(25));
    R(10) = gm_u8(R(31) + R(26));
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801EA084u, hle_fn_801EA8F0);
    BL(0x801EA088u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(31) + R(21));
    R(11) = gm_u8(R(31) + R(22));
    gm_set_u32(R(1) + 52, R(3));
    R(3) = rotl32(R(0), 29) & 0xE0000000u;
    R(7) = rotl32(R(0), 1) & 0x1u;
    R(8) = gm_u8(R(31) + R(28));
    R(3) = R(3) - R(7);
    R(5) = rotl32(R(11), 29) & 0xE0000000u;
    R(6) = rotl32(R(3), 3) & 0xFFFFFFFFu;
    R(4) = rotl32(R(11), 1) & 0x1u;
    R(7) = R(6) + R(7);
    R(12) = rotl32(R(8), 1) & 0x1u;
    R(6) = R(5) - R(4);
    R(5) = rotl32(R(8), 29) & 0xE0000000u;
    R(10) = rotl32(R(6), 3) & 0xFFFFFFFFu;
    R(9) = R(7) & 0xFFu;
    R(10) = R(10) + R(4);
    R(4) = R(5) - R(12);
    R(5) = rotl32(R(4), 3) & 0xFFFFFFFFu;
    NV_R(18, gm_u8(R(31) + R(18)));
    NV_R(20, R(5) + R(12));
    NV_R(14, gm_u8(R(19) + R(14)));
    R(3) = gm_u8(R(31) + R(29));
    { uint32_t a_ = R(9); R(6) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    R(7) = R(14) ^R(18);
    R(4) = gm_u8(R(17) + 2);
    { uint32_t s_ = R(6) & 63; int32_t v_ = (int32_t)R(7); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(6) = res_; }
    R(12) = gm_u8(R(31) + R(24));
    { uint32_t s_ = R(9) & 63; R(7) = s_ > 31 ? 0 : R(7) << s_; }
    R(5) = gm_u8(R(17) + 1);
    R(6) = R(7) |R(6);
    R(10) = R(10) & 0xFFu;
    R(9) = R(5) ^R(12);
    NV_R(14, rotl32(R(3), 29) & 0xE0000000u);
    { uint32_t a_ = R(10); R(5) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    NV_R(19, rotl32(R(3), 1) & 0x1u);
    NV_R(14, R(14) - R(19));
    R(11) = R(4) ^R(11);
    R(7) = rotl32(R(14), 3) & 0xFFFFFFFFu;
    { uint32_t s_ = R(5) & 63; int32_t v_ = (int32_t)R(9); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(5) = res_; }
    { uint32_t s_ = R(10) & 63; R(10) = s_ > 31 ? 0 : R(9) << s_; }
    NV_R(14, R(20) & 0xFFu);
    { uint32_t a_ = R(14); R(4) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    NV_R(19, R(7) + R(19));
    R(5) = R(10) |R(5);
    R(7) = gm_u8(R(31) + R(26));
    R(9) = gm_u8(R(17) + 3);
    { uint32_t s_ = R(4) & 63; int32_t v_ = (int32_t)R(11); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(4) = res_; }
    R(10) = R(19) & 0xFFu;
    { uint32_t s_ = R(14) & 63; R(11) = s_ > 31 ? 0 : R(11) << s_; }
    R(9) = R(9) ^R(7);
    R(6) = R(6) & 0xFFu;
    R(4) = R(11) |R(4);
    { uint32_t a_ = R(10); R(19) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    { uint32_t s_ = R(10) & 63; R(11) = s_ > 31 ? 0 : R(9) << s_; }
    { uint32_t s_ = R(19) & 63; int32_t v_ = (int32_t)R(9); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(10) = res_; }
    R(9) = gm_u8(R(31) + R(27));
    R(11) = R(11) |R(10);
    R(10) = R(4) & 0xFFu;
    R(4) = R(11) & 0xFFu;
    R(11) = R(7) + R(6);
    R(6) = R(9) + R(4);
    R(7) = R(5) & 0xFFu;
    R(5) = R(9) ^R(11);
    R(4) = gm_u8(R(31) + R(23));
    R(5) = R(5) & 0xFFu;
    R(10) = R(12) + R(10);
    R(9) = R(4) + R(7);
    R(7) = R(18) ^R(6);
    R(11) = R(0) ^R(9);
    R(9) = gm_u8(R(31) + R(25));
    R(6) = gm_u8(R(17) + 4);
    NV_R(14, R(11) & 0xFFu);
    R(10) = R(9) ^R(10);
    gm_set_u8(R(1) + 56, R(5));
    NV_R(19, R(7) & 0xFFu);
    R(6) = R(6) ^R(9);
    NV_R(20, R(10) & 0xFFu);
    R(7) = rotl32(R(12), 29) & 0xE0000000u;
    R(5) = rotl32(R(12), 1) & 0x1u;
    R(7) = R(7) - R(5);
    R(11) = gm_u8(R(17) + 5);
    R(12) = rotl32(R(7), 3) & 0xFFFFFFFFu;
    R(10) = rotl32(R(4), 1) & 0x1u;
    R(11) = R(11) ^R(3);
    R(7) = rotl32(R(4), 29) & 0xE0000000u;
    R(3) = R(12) + R(5);
    R(5) = R(6) & 0xFFu;
    R(6) = R(3) & 0xFFu;
    R(3) = R(7) - R(10);
    R(7) = R(11) & 0xFFu;
    R(4) = rotl32(R(3), 3) & 0xFFFFFFFFu;
    { uint32_t a_ = R(6); R(11) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    { uint32_t s_ = R(6) & 63; R(3) = s_ > 31 ? 0 : R(5) << s_; }
    R(6) = R(4) + R(10);
    { uint32_t s_ = R(11) & 63; int32_t v_ = (int32_t)R(5); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(12) = res_; }
    R(10) = R(6) & 0xFFu;
    R(4) = gm_u8(R(1) + 56);
    R(3) = R(3) |R(12);
    R(5) = R(14);
    { uint32_t a_ = R(10); R(11) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    { uint32_t s_ = R(10) & 63; R(12) = s_ > 31 ? 0 : R(7) << s_; }
    { uint32_t s_ = R(11) & 63; int32_t v_ = (int32_t)R(7); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(10) = res_; }
    R(3) = R(3) & 0xFFu;
    R(10) = R(12) |R(10);
    R(6) = R(20);
    R(11) = R(8) + R(3);
    R(7) = R(19);
    R(10) = R(10) & 0xFFu;
    R(3) = D_80344400_12CC;
    R(8) = R(8) + R(10);
    R(10) = R(0) ^R(11);
    R(0) = R(9) ^R(8);
    NV_R(18, R(10) & 0xFFu);
    NV_R(17, R(0) & 0xFFu);
    R(8) = R(18);
    R(9) = R(17);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801EA264u, hle_fn_801EA8F0);
    R(0) = R(15) + 2;
    R(3) = R(15) + 1;
    R(0) = rotl32(R(0), 8) & 0xFFFFFF00u;
    R(11) = gm_u8(R(1) + 40);
    R(10) = rotl32(R(3), 8) & 0xFFFFFF00u;
    R(3) = D_80344400_12E8;
    R(4) = R(18) + R(10);
    gm_set_u32(R(1) + 60, R(4));
    R(7) = R(27) + R(0);
    R(5) = R(24) + R(0);
    NV_R(15, R(26) + R(0));
    R(4) = R(23) + R(0);
    gm_set_u32(R(1) + 64, R(4));
    R(6) = R(17) + R(10);
    R(4) = gm_u8(R(1) + 56);
    NV_R(27, R(28) + R(0));
    R(9) = R(25) + R(0);
    R(8) = R(20) + R(10);
    R(4) = R(4) + R(10);
    gm_set_u32(R(1) + 68, R(4));
    R(4) = R(22) + R(0);
    NV_R(24, R(19) + R(10));
    gm_set_u32(R(1) + 72, R(4));
    R(4) = R(14) + R(10);
    R(12) = R(11) + R(10);
    NV_R(28, R(11) + R(0));
    NV_R(26, R(21) + R(0));
    R(11) = R(23) + R(10);
    NV_R(22, R(22) + R(10));
    R(10) = R(21) + R(10);
    NV_R(21, gm_u32(R(1) + 60));
    NV_R(25, R(29) + R(0));
    R(7) = gm_u8(R(7) + R(31));
    R(0) = gm_u8(R(21) + R(31));
    NV_R(21, gm_u32(R(1) + 64));
    NV_R(23, R(0) ^R(7));
    R(6) = gm_u8(R(6) + R(31));
    NV_R(21, gm_u8(R(21) + R(31)));
    R(5) = gm_u8(R(5) + R(31));
    NV_R(21, R(0) ^R(21));
    R(0) = gm_u8(R(4) + R(31));
    R(4) = R(6) ^R(7);
    R(6) = R(6) ^R(5);
    R(7) = gm_u8(R(27) + R(31));
    R(5) = R(0) ^R(5);
    R(10) = gm_u8(R(10) + R(31));
    NV_R(27, R(0) ^R(7));
    R(0) = gm_u8(R(9) + R(31));
    R(7) = R(10) ^R(7);
    R(9) = gm_u8(R(8) + R(31));
    R(8) = gm_u8(R(25) + R(31));
    NV_R(25, gm_u8(R(24) + R(31)));
    NV_R(24, R(9) ^R(0));
    R(10) = gm_u8(R(28) + R(31));
    NV_R(28, R(9) ^R(8));
    R(9) = gm_u8(R(11) + R(31));
    R(8) = R(25) ^R(8);
    NV_R(25, R(25) ^R(10));
    R(10) = gm_u32(R(1) + 68);
    R(0) = R(9) ^R(0);
    R(11) = gm_u32(R(1) + 72);
    R(10) = gm_u8(R(10) + R(31));
    R(11) = gm_u8(R(11) + R(31));
    R(9) = gm_u8(R(26) + R(31));
    NV_R(26, R(10) ^R(11));
    NV_R(15, gm_u8(R(15) + R(31)));
    R(10) = R(10) ^R(9);
    R(11) = gm_u8(R(12) + R(31));
    R(9) = gm_u8(R(22) + R(31));
    R(11) = R(11) ^R(15);
    gm_set_u8(R(1) + 32, R(21));
    R(9) = R(9) ^R(15);
    gm_set_u8(R(1) + 33, R(24));
    gm_set_u8(R(1) + 34, R(4));
    gm_set_u8(R(1) + 35, R(26));
    gm_set_u8(R(1) + 36, R(5));
    gm_set_u8(R(1) + 37, R(8));
    gm_set_u8(R(1) + 38, R(11));
    gm_set_u8(R(1) + 24, R(10));
    gm_set_u8(R(1) + 25, R(6));
    gm_set_u8(R(1) + 26, R(25));
    gm_set_u8(R(1) + 27, R(28));
    gm_set_u8(R(1) + 28, R(23));
    gm_set_u8(R(1) + 29, R(27));
    gm_set_u8(R(1) + 30, R(0));
    gm_set_u8(R(1) + 31, R(9));
    gm_set_u8(R(1) + 39, R(7));
    gm_set_u32(R(1) + 8, R(7));
    R(4) = gm_u8(R(1) + 32);
    R(5) = gm_u8(R(1) + 33);
    R(6) = gm_u8(R(1) + 34);
    R(7) = gm_u8(R(1) + 35);
    R(8) = gm_u8(R(1) + 36);
    R(9) = gm_u8(R(1) + 37);
    R(10) = gm_u8(R(1) + 38);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801EA3E8u, hle_fn_801EA8F0);
    R(0) = gm_u8(R(1) + 31);
    R(3) = D_80344400_1308;
    gm_set_u32(R(1) + 8, R(0));
    R(4) = gm_u8(R(1) + 24);
    R(5) = gm_u8(R(1) + 25);
    R(6) = gm_u8(R(1) + 26);
    R(7) = gm_u8(R(1) + 27);
    R(8) = gm_u8(R(1) + 28);
    R(9) = gm_u8(R(1) + 29);
    R(10) = gm_u8(R(1) + 30);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801EA418u, hle_fn_801EA8F0);
    R(3) = 0;
    R(5) = R(1) + 40;
    { uint32_t a_ = R(3); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    R(0) = 1;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2324, R(4));
    R(0) = 2;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2325, R(4));
    R(0) = 3;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    R(0) = 4;
    gm_set_u8(R(16) + 2326, R(4));
    R(3) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(0) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2327, R(3));
    R(3) = 5;
    R(0) = gm_u8(R(5) + R(0));
    { uint32_t a_ = R(3); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2328, R(0));
    R(0) = 6;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2329, R(4));
    R(0) = 7;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2330, R(4));
    R(0) = 8;
    R(4) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2331, R(4));
    R(0) = 9;
    R(3) = gm_u8(R(5) + R(3));
    { uint32_t a_ = R(0); R(0) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    gm_set_u8(R(16) + 2332, R(3));
    R(3) = R(16) + 2340;
    R(0) = gm_u8(R(5) + R(0));
    R(4) = R(1) + 32;
    gm_set_u8(R(16) + 2333, R(0));
    R(5) = 8;
    R(0) = gm_u8(R(1) + 56);
    gm_set_u8(R(16) + 2334, R(17));
    gm_set_u8(R(16) + 2335, R(18));
    gm_set_u8(R(16) + 2336, R(19));
    gm_set_u8(R(16) + 2337, R(20));
    gm_set_u8(R(16) + 2338, R(14));
    gm_set_u8(R(16) + 2339, R(0));
    BL(0x801EA4E8u, hle_memcpy);
    R(3) = R(16) + 2348;
    R(4) = R(1) + 24;
    R(5) = 8;
    BL(0x801EA4F8u, hle_memcpy);
    R(3) = gm_u32(R(1) + 52);
    BL(0x801EA500u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 160;
}

/* 0x801EA520 fn_801EA520 - called by: fn_801E7050, fn_801E83E0, fn_801E8850, fn_801E8A30, fn_801E8DD0, fn_801E8EE0, fn_801E9290 */
static void wpad_ea520(GM_CTX) {
    GM_FN(0x801EA520u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(8) = D_8039E330;
    R(7) = 0;
    R(0) = gm_u32(R(8) + R(0));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(5), 0x8u);
        R(3) = R(5) + 0x10000u;
        R(3) = R(3) - 8;
        if (CR_BIT(ctx, 1)) {
            R(8) = R(3) & 0xFFFFu;
            R(3) = R(8) + 7;
            R(3) = rotl32(R(3), 29) & 0x1FFFFFFFu;
            ctx->ctr = R(3);
            cr_cmp_u(ctx, 0, R(8), 0x0u);
            if (CR_BIT(ctx, 1)) {
                for (;;) {
                    NV_R(29, R(7) & 0xFFFFu);
                    R(3) = R(7) + 1;
                    R(11) = R(6) + R(29);
                    R(8) = R(7) + 2;
                    R(10) = rotl32(R(11), 29) & 0xE0000000u;
                    R(9) = R(3) & 0xFFFFu;
                    R(12) = rotl32(R(11), 1) & 0x1u;
                    R(3) = R(4) + R(29);
                    R(10) = R(10) - R(12);
                    R(11) = R(6) + R(9);
                    R(10) = rotl32(R(10), 3) & 0xFFFFFFFFu;
                    R(9) = R(8) & 0xFFFFu;
                    R(10) = R(10) + R(12);
                    R(8) = R(7) + 3;
                    R(12) = R(10) & 0xFFu;
                    NV_R(31, gm_u8(R(3) + 0));
                    NV_R(29, R(0) + R(12));
                    R(10) = rotl32(R(11), 29) & 0xE0000000u;
                    NV_R(30, gm_u8(R(29) + 2348));
                    R(12) = rotl32(R(11), 1) & 0x1u;
                    R(10) = R(10) - R(12);
                    NV_R(29, gm_u8(R(29) + 2340));
                    R(11) = rotl32(R(10), 3) & 0xFFFFFFFFu;
                    NV_R(30, R(31) ^R(30));
                    R(10) = R(6) + R(9);
                    R(8) = R(8) & 0xFFFFu;
                    R(9) = R(11) + R(12);
                    R(11) = R(29) + R(30);
                    gm_set_u8(R(3) + 0, R(11));
                    R(11) = R(9) & 0xFFu;
                    NV_R(29, R(0) + R(11));
                    R(9) = rotl32(R(10), 29) & 0xE0000000u;
                    R(11) = rotl32(R(10), 1) & 0x1u;
                    NV_R(30, gm_u8(R(3) + 1));
                    R(10) = R(9) - R(11);
                    R(9) = R(6) + R(8);
                    R(8) = rotl32(R(10), 3) & 0xFFFFFFFFu;
                    R(12) = gm_u8(R(29) + 2348);
                    R(10) = R(8) + R(11);
                    NV_R(31, gm_u8(R(29) + 2340));
                    R(8) = R(7) + 4;
                    R(11) = R(30) ^R(12);
                    NV_R(28, R(10) & 0xFFu);
                    R(8) = R(8) & 0xFFFFu;
                    R(10) = R(6) + R(8);
                    NV_R(29, R(0) + R(28));
                    R(8) = R(31) + R(11);
                    gm_set_u8(R(3) + 1, R(8));
                    R(8) = rotl32(R(9), 29) & 0xE0000000u;
                    R(11) = rotl32(R(9), 1) & 0x1u;
                    R(9) = R(8) - R(11);
                    NV_R(30, gm_u8(R(3) + 2));
                    R(8) = R(7) + 5;
                    R(12) = gm_u8(R(29) + 2348);
                    R(9) = rotl32(R(9), 3) & 0xFFFFFFFFu;
                    R(9) = R(9) + R(11);
                    R(8) = R(8) & 0xFFFFu;
                    NV_R(31, R(9) & 0xFFu);
                    R(11) = gm_u8(R(29) + 2340);
                    R(9) = R(6) + R(8);
                    R(8) = R(30) ^R(12);
                    R(8) = R(11) + R(8);
                    gm_set_u8(R(3) + 2, R(8));
                    NV_R(29, R(0) + R(31));
                    R(8) = rotl32(R(10), 29) & 0xE0000000u;
                    R(10) = rotl32(R(10), 1) & 0x1u;
                    R(8) = R(8) - R(10);
                    R(12) = gm_u8(R(3) + 3);
                    R(11) = gm_u8(R(29) + 2348);
                    R(8) = rotl32(R(8), 3) & 0xFFFFFFFFu;
                    R(10) = R(8) + R(10);
                    NV_R(30, gm_u8(R(29) + 2340));
                    R(11) = R(12) ^R(11);
                    R(8) = rotl32(R(9), 29) & 0xE0000000u;
                    R(11) = R(30) + R(11);
                    gm_set_u8(R(3) + 3, R(11));
                    R(10) = R(10) & 0xFFu;
                    R(9) = rotl32(R(9), 1) & 0x1u;
                    R(12) = R(0) + R(10);
                    R(11) = gm_u8(R(3) + 4);
                    R(10) = gm_u8(R(12) + 2348);
                    R(8) = R(8) - R(9);
                    R(8) = rotl32(R(8), 3) & 0xFFFFFFFFu;
                    R(12) = gm_u8(R(12) + 2340);
                    R(10) = R(11) ^R(10);
                    R(10) = R(12) + R(10);
                    R(8) = R(8) + R(9);
                    gm_set_u8(R(3) + 4, R(10));
                    R(9) = R(8) & 0xFFu;
                    R(8) = R(7) + 6;
                    NV_R(29, R(0) + R(9));
                    R(9) = R(8) & 0xFFFFu;
                    NV_R(31, gm_u8(R(3) + 5));
                    R(10) = R(6) + R(9);
                    R(8) = R(7) + 7;
                    R(9) = rotl32(R(10), 29) & 0xE0000000u;
                    R(12) = gm_u8(R(29) + 2348);
                    R(11) = rotl32(R(10), 1) & 0x1u;
                    R(8) = R(8) & 0xFFFFu;
                    R(9) = R(9) - R(11);
                    NV_R(30, gm_u8(R(29) + 2340));
                    R(10) = rotl32(R(9), 3) & 0xFFFFFFFFu;
                    R(12) = R(31) ^R(12);
                    R(9) = R(6) + R(8);
                    R(7) = R(7) + 8;
                    R(8) = R(10) + R(11);
                    R(10) = R(30) + R(12);
                    gm_set_u8(R(3) + 5, R(10));
                    R(10) = R(8) & 0xFFu;
                    R(8) = rotl32(R(9), 29) & 0xE0000000u;
                    R(9) = rotl32(R(9), 1) & 0x1u;
                    R(12) = R(0) + R(10);
                    R(11) = gm_u8(R(3) + 6);
                    R(8) = R(8) - R(9);
                    R(10) = gm_u8(R(12) + 2348);
                    R(8) = rotl32(R(8), 3) & 0xFFFFFFFFu;
                    R(12) = gm_u8(R(12) + 2340);
                    R(8) = R(8) + R(9);
                    R(9) = R(11) ^R(10);
                    R(9) = R(12) + R(9);
                    gm_set_u8(R(3) + 6, R(9));
                    R(8) = R(8) & 0xFFu;
                    R(10) = R(0) + R(8);
                    R(9) = gm_u8(R(3) + 7);
                    R(8) = gm_u8(R(10) + 2348);
                    R(10) = gm_u8(R(10) + 2340);
                    R(8) = R(9) ^R(8);
                    R(8) = R(10) + R(8);
                    gm_set_u8(R(3) + 7, R(8));
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
        R(8) = R(7) & 0xFFFFu;
        R(3) = R(5) - R(8);
        ctx->ctr = R(3);
        cr_cmp_u(ctx, 0, R(8), R(5));
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                R(9) = R(7) & 0xFFFFu;
                R(7) = R(7) + 1;
                R(8) = R(6) + R(9);
                R(5) = gm_u8(R(4) + R(9));
                R(3) = rotl32(R(8), 29) & 0xE0000000u;
                R(8) = rotl32(R(8), 1) & 0x1u;
                R(3) = R(3) - R(8);
                R(3) = rotl32(R(3), 3) & 0xFFFFFFFFu;
                R(3) = R(3) + R(8);
                R(3) = R(3) & 0xFFu;
                R(8) = R(0) + R(3);
                R(3) = gm_u8(R(8) + 2348);
                R(8) = gm_u8(R(8) + 2340);
                R(3) = R(5) ^R(3);
                R(3) = R(8) + R(3);
                gm_set_u8(R(4) + R(9), R(3));
                ctx->ctr--;
                if (ctx->ctr == 0) return;
                GM_LOOP();
            }
        }
    }
}

/* 0x801EA7F0 fn_801EA7F0 - called by: fn_801DF570 */
static void wpad_ea7f0(GM_CTX) {
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    R(0) = 0;
    R(3) = gm_u32(R(4) + R(3));
    gm_set_u32(R(3) + 2456, R(0));
    gm_set_u32(R(3) + 2460, R(0));
    gm_set_u16(R(3) + 2464, R(0));
    gm_set_u32(R(3) + 2468, R(0));
    gm_set_u32(R(3) + 2472, R(0));
}

/* 0x801EA820 fn_801EA820 - called by: fn_801E4A40 */
static void wpad_ea820(GM_CTX) {
    I2_FN(0x801EA820u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(8) = D_8039E330;
    NV_R(24, R(3));
    NV_R(31, gm_u32(R(8) + R(0)));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    BL(0x801EA85Cu, OSDisableInterrupts_801B1140);
    NV_R(29, gm_u32(R(31) + 2236));
    NV_R(30, gm_u32(R(31) + 2268));
    BL(0x801EA868u, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(29), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(25);
            R(5) = R(26);
            R(7) = R(28);
            R(3) = R(31) + 352;
            R(6) = R(27) | 0x4A40000u;
            BL(0x801EA898u, hle_fn_801E5080);
            R(4) = (uint32_t)-(int32_t)R(3);
            R(0) = 0 - 2;
            R(3) = R(4) |R(3);
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (uint32_t)(v_ >> 31); }
            NV_R(29, R(0) & ~R(3));
        } else {
            NV_R(29, 0 - 2);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = R(28);
            R(3) = R(24);
            R(4) = R(29);
            ctx->ctr = R(12);
            { ctx->lr = 0x801EA8D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(29);
}

/* 0x801EA8F0 fn_801EA8F0 - called by: fn_801DDAC0, fn_801DDAF0, fn_801DDB20, fn_801DDB50, fn_801DDD20, fn_801DEB70, fn_801DF7F0[hooked], fn_801DFE00, fn_801E0820, fn_801E0CE0, fn_801E5460, fn_801E55C0, fn_801E60B0, fn_801E65F0, fn_801E6D10, fn_801E7050, fn_801E7380, fn_801E9730, fn_801E9E20 */
static void wpad_ea8f0(GM_CTX) {
    GM_FN(0x801EA8F0u);   /* (no LR saved: r0 stays as the body leaves it) */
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


/* ================================================================== KPAD: the processed input - pointer, acceleration, stick, DPD (0x801EA940-0x801EE9A0) */

/* 0x801EA940 KPADSetPosParam - called by: fn_800E4B50[hooked], gm_d_sys.c */
static void kpad_KPADSetPosParam(GM_CTX) {
    R(0) = (int32_t)R(3) * 1400;
    R(3) = D_803A1AC8;
    R(3) = R(3) + R(0);
    STFS(R(3) + 176, 1);
    STFS(R(3) + 180, 2);
}

/* 0x801EA960 fn_801EA960 - called by: fn_802BE200, gm_egg_core.c */
static void kpad_ea960(GM_CTX) {
    R(0) = (int32_t)R(3) * 1400;
    R(3) = D_803A1AC8;
    R(3) = R(3) + R(0);
    STFS(R(3) + 184, 1);
    STFS(R(3) + 188, 2);
}

/* 0x801EA980 fn_801EA980 - called by: fn_802BE1F0, gm_egg_core.c */
static void kpad_ea980(GM_CTX) {
    R(0) = (int32_t)R(3) * 1400;
    R(3) = D_803A1AC8;
    R(3) = R(3) + R(0);
    STFS(R(3) + 192, 1);
    STFS(R(3) + 196, 2);
}

/* 0x801EA9A0 fn_801EA9A0 - called by: fn_802BE1E0, gm_egg_core.c */
static void kpad_ea9a0(GM_CTX) {
    R(0) = (int32_t)R(3) * 1400;
    R(3) = D_803A1AC8;
    R(3) = R(3) + R(0);
    STFS(R(3) + 200, 1);
    STFS(R(3) + 204, 2);
}

/* 0x801EA9C0 fn_801EA9C0 - called by: fn_801ED3C0 */
static void kpad_ea9c0(GM_CTX) {
    GM_FN(0x801EA9C0u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(0) = R(3) + 240;
    LFS(6, F_M1_E350);
    R(4) = 0 - 1;
    NV_R(31, 0);
    LFS(5, F_1);
    NV_R(30, R(3) + 276);
    LFS(4, F_M0_75);
    gm_set_u8(R(3) + 1364, R(31));
    LFS(3, F_0_75);
    LFS(0, D_8042984C);
    LFS(1, R(3) + 208);
    FS(0, F(6) + F(0));
    R(5) = gm_u16(R(3) + 1284);
    LFS(2, F_0_E348);
    STFS(R(3) + 1320, 0);
    R(11) = gm_u32(R(3) + 220);
    LFS(0, D_8042984C);
    R(10) = gm_u32(R(3) + 224);
    FS(0, F(5) - F(0));
    STFS(R(3) + 1328, 0);
    LFS(0, D_8042984C);
    FS(0, F(4) + F(0));
    STFS(R(3) + 1324, 0);
    LFS(0, D_8042984C);
    FS(0, F(3) - F(0));
    STFS(R(3) + 1332, 0);
    LFS(0, D_80429854);
    FS(0, F(5) / F(0));
    STFS(R(3) + 1336, 0);
    LFS(0, D_80429854);
    FS(0, F(6) / F(0));
    STFS(R(3) + 1340, 0);
    LFS(0, D_80429840);
    FS(0, F(0) * F(0));
    STFS(R(3) + 1344, 0);
    LFS(0, D_8042AB1C);
    STFS(R(3) + 1352, 0);
    LFS(0, D_8042AB18);
    STFS(R(3) + 1348, 0);
    FS(0, F(0) / F(1));
    gm_set_u32(R(3) + 8, R(31));
    gm_set_u32(R(3) + 4, R(31));
    gm_set_u32(R(3) + 0, R(31));
    gm_set_u16(R(3) + 1280, R(31));
    gm_set_u16(R(3) + 1282, R(5));
    gm_set_u8(R(3) + 94, R(31));
    gm_set_u8(R(3) + 1278, R(31));
    R(8) = gm_u32(D_8042AB00);
    R(7) = gm_u32(D_8042AB04);
    gm_set_u32(R(3) + 44, R(7));
    STFS(R(3) + 1260, 5);
    STFS(R(3) + 1264, 2);
    R(6) = gm_u32(R(3) + 1260);
    gm_set_u32(R(3) + 40, R(8));
    R(5) = gm_u32(R(3) + 1264);
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    STFS(R(3) + 48, 2);
    STFS(R(3) + 1252, 5);
    STFS(R(3) + 52, 5);
    STFS(R(3) + 1256, 2);
    STFS(R(3) + 56, 2);
    R(12) = gm_u32(D_8042AB00);
    R(7) = gm_u32(D_8042AB04);
    gm_set_u32(R(3) + 64, R(7));
    STFS(R(3) + 20, 2);
    STFS(R(3) + 12, 2);
    R(7) = gm_u32(R(3) + 20);
    STFS(R(3) + 16, 6);
    R(9) = gm_u32(R(3) + 12);
    R(8) = gm_u32(R(3) + 16);
    gm_set_u32(R(3) + 60, R(12));
    STFS(R(3) + 68, 2);
    STFS(R(3) + 84, 5);
    STFS(R(3) + 88, 2);
    STFS(R(3) + 72, 1);
    STFS(R(3) + 80, 2);
    STFS(R(3) + 76, 2);
    STFS(R(3) + 1232, 1);
    STFS(R(3) + 1236, 0);
    STFS(R(3) + 1220, 0);
    gm_set_u32(R(3) + 1224, R(11));
    gm_set_u32(R(3) + 1228, R(10));
    STFS(R(3) + 24, 5);
    STFS(R(3) + 28, 2);
    gm_set_u32(R(3) + 1240, R(9));
    gm_set_u32(R(3) + 1244, R(8));
    gm_set_u32(R(3) + 1248, R(7));
    gm_set_u32(R(3) + 1268, R(6));
    gm_set_u32(R(3) + 1272, R(5));
    R(5) = gm_u16(D_80429848);
    gm_set_u16(R(3) + 1276, R(5));
    gm_set_u16(R(3) + 312, R(31));
    for (;;) {
        gm_set_u8(R(30) + 8, R(4));
        NV_R(30, R(30) - 12);
        cr_cmp_u(ctx, 0, R(30), R(0));
        if (CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(5) = R(3) + 300;
    R(0) = R(3) + 288;
    R(4) = 0 - 1;
    R(0) = R(0) | 0x0u;
    for (;;) {
        gm_set_u8(R(5) + 8, R(4));
        R(5) = R(5) - 12;
        cr_cmp_u(ctx, 0, R(5), R(0));
        if (CR_BIT(ctx, 0)) {
            R(4) = 0;
            R(0) = 1;
            gm_set_u8(R(3) + 315, R(4));
            gm_set_u8(R(3) + 1365, R(0));
            return;
        }
        GM_LOOP();
    }
}

/* 0x801EAB90 fn_801EAB90 - called by: fn_801EAD30 */
static void kpad_eab90(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int go1 = 0;
    if (!CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        R(0) = gm_u32(R(3) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(3) + 1280);
                R(0) = R(0) + R(5);
                gm_set_u16(R(3) + 1280, R(0));
                R(6) = R(0) & 0xFFFFu;
                cr_cmp_u(ctx, 0, R(6), 0x9C40u);
                if (!CR_BIT(ctx, 0)) {
                    R(6) = R(6) + 0xFFFF0000u;
                    R(0) = R(6) + 25536;
                    gm_set_u16(R(3) + 1280, R(0));
                }
                R(8) = gm_u16(R(3) + 1280);
                R(7) = gm_u16(R(3) + 1282);
                cr_cmp_u(ctx, 0, R(8), R(7));
                if (!CR_BIT(ctx, 0)) {
                    R(6) = gm_u32(R(3) + 0);
                    cr_cmp_u(ctx, 0, R(8), 0x4E20u);
                    R(0) = gm_u16(R(3) + 1286);
                    R(6) = R(6) | 0x80000000u;
                    gm_set_u32(R(3) + 0, R(6));
                    R(0) = R(7) + R(0);
                    gm_set_u16(R(3) + 1282, R(0));
                    if (!CR_BIT(ctx, 0)) {
                        R(6) = R(0) & 0xFFFFu;
                        R(7) = R(8) - 20000;
                        R(0) = R(6) - 20000;
                        gm_set_u16(R(3) + 1280, R(7));
                        gm_set_u16(R(3) + 1282, R(0));
                    }
                }
            }
        } else {
            go1 = 1;
        }
    }
    if (go1) {
        R(0) = gm_u32(R(3) + 4);
        R(7) = 0;
        R(6) = gm_u16(R(3) + 1284);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u16(R(3) + 1280, R(7));
        gm_set_u16(R(3) + 1282, R(6));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(3) + 1286);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 0);
                R(0) = R(0) | 0x80000000u;
                gm_set_u32(R(3) + 0, R(0));
            }
        }
    }
    cr_cmp_u(ctx, 0, R(4), 0x2u);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 16;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 1)) return;
    }
    R(0) = gm_u32(R(3) + 100);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 104);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 96);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) return;
            R(0) = gm_u16(R(3) + 1288);
            R(0) = R(0) + R(5);
            gm_set_u16(R(3) + 1288, R(0));
            R(4) = R(0) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(4), 0x9C40u);
            if (!CR_BIT(ctx, 0)) {
                R(4) = R(4) + 0xFFFF0000u;
                R(0) = R(4) + 25536;
                gm_set_u16(R(3) + 1288, R(0));
            }
            R(6) = gm_u16(R(3) + 1288);
            R(5) = gm_u16(R(3) + 1290);
            cr_cmp_u(ctx, 0, R(6), R(5));
            if (CR_BIT(ctx, 0)) return;
            R(4) = gm_u32(R(3) + 96);
            cr_cmp_u(ctx, 0, R(6), 0x4E20u);
            R(0) = gm_u16(R(3) + 1286);
            R(4) = R(4) | 0x80000000u;
            gm_set_u32(R(3) + 96, R(4));
            R(0) = R(5) + R(0);
            gm_set_u16(R(3) + 1290, R(0));
            if (CR_BIT(ctx, 0)) return;
            R(4) = R(0) & 0xFFFFu;
            R(5) = R(6) - 20000;
            R(0) = R(4) - 20000;
            gm_set_u16(R(3) + 1288, R(5));
            gm_set_u16(R(3) + 1290, R(0));
            return;
        }
    }
    R(0) = gm_u32(R(3) + 100);
    R(5) = 0;
    R(4) = gm_u16(R(3) + 1284);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u16(R(3) + 1288, R(5));
    gm_set_u16(R(3) + 1290, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 1286);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 96);
            R(0) = R(0) | 0x80000000u;
            gm_set_u32(R(3) + 96, R(0));
        }
    }
}

/* 0x801EAD30 fn_801EAD30 - called by: fn_801ED3C0 */
static void kpad_ead30(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    R(9) = R(6) & 0x9FFFu;
    CR0(ctx, R(9));
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    gm_set_u32(R(3) + 0, R(9));
    R(10) = R(0) & 0xFFFFu;
    if (CR_BIT(ctx, 2)) {
        R(6) = gm_u8(R(3) + 1365);
        R(0) = (uint32_t)-(int32_t)R(6);
        R(0) = R(0) |R(6);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(0) = R(7) & ~R(0);
        R(0) = R(0) & 0x6000u;
        R(0) = R(9) |R(0);
        gm_set_u32(R(3) + 0, R(0));
    }
    R(0) = gm_u32(R(3) + 0);
    cr_cmp_u(ctx, 0, R(4), 0x2u);
    R(6) = R(0) ^R(10);
    R(0) = R(6) &R(0);
    gm_set_u32(R(3) + 4, R(0));
    R(0) = R(6) &R(10);
    gm_set_u32(R(3) + 8, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 16;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 1)) {
            hle_fn_801EAB90(ctx, base);
            return;
        }
    }
    R(7) = gm_u8(R(3) + 1365);
    R(0) = gm_u32(R(3) + 96);
    R(6) = (uint32_t)-(int32_t)R(7);
    R(6) = R(6) |R(7);
    R(7) = R(0) & 0xFFFFu;
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    R(0) = R(8) & ~R(0);
    R(0) = R(0) & 0xFFFFu;
    gm_set_u32(R(3) + 96, R(0));
    R(6) = R(0) ^R(7);
    R(0) = R(6) &R(0);
    gm_set_u32(R(3) + 100, R(0));
    R(0) = R(6) &R(7);
    gm_set_u32(R(3) + 104, R(0));
    hle_fn_801EAB90(ctx, base);
}

/* 0x801EADD0 fn_801EADD0 - called by: fn_801EB160 */
static void kpad_eadd0(GM_CTX) {
    LFS(2, R(4) + 0);
    R(0) = gm_u32(R(3) + 1388);
    FS(3, F(1) - F(2));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 200);
        ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(3), F(1));
            if (CR_BIT(ctx, 1)) {
                FS(1, F(3) - F(1));
                LFS(0, R(3) + 204);
                FS(0, F(0) * F(1));
                FS(0, F(2) + F(0));
                STFS(R(4) + 0, 0);
            }
        } else {
            FS(1, F(3) + F(1));
            LFS(0, R(3) + 204);
            FS(0, F(0) * F(1));
            FS(0, F(2) + F(0));
            STFS(R(4) + 0, 0);
        }
    } else {
        LFS(0, F_0_E348);
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 0)) {
            FMR(2, 3);
        } else {
            ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
        }
        LFS(0, R(3) + 200);
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            FS(2, F(2) / F(0));
            FS(2, F(2) * F(2));
            FS(2, F(2) * F(2));
        } else {
            LFS(2, F_1);
        }
        LFS(1, R(3) + 204);
        LFS(0, R(4) + 0);
        FS(2, F(2) * F(1));
        FS(1, F(2) * F(3));
        FS(0, F(0) + F(1));
        STFS(R(4) + 0, 0);
    }
}

/* 0x801EAE90 fn_801EAE90 - called by: fn_801EB160 */
static void kpad_eae90(GM_CTX) {
    I2_FN(0x801EAE90u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1240);
    LFS(0, R(3) + 1244);
    FS(1, F(1) * F(1));
    FS(0, F(0) * F(0));
    FS(1, F(1) + F(0));
    BL(0x801EAECCu, hle_fn_802E8868);
    F(8) = frsp(F(1));
    LFS(0, F_0_E348);
    cr_fcmp(ctx, 0, F(0), F(8));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, F_2);
        cr_fcmp(ctx, 0, F(8), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 1240);
            LFS(1, R(31) + 1244);
            FS(9, F(0) / F(8));
            LFS(0, F_1);
            FS(10, F(1) / F(8));
            cr_fcmp(ctx, 0, F(8), F(0));
            if (CR_BIT(ctx, 1)) FS(8, F(2) - F(8));
            LFS(0, R(31) + 216);
            LFS(6, R(31) + 212);
            FS(4, F(0) * F(10));
            LFS(7, D_8042983C);
            FS(5, F(6) * F(9));
            LFS(3, R(31) + 1260);
            FS(2, F(0) * F(9));
            LFS(1, R(31) + 1264);
            FS(0, F(6) * F(10));
            FS(6, F(8) * F(7));
            FS(4, F(5) + F(4));
            FS(0, F(2) - F(0));
            FS(8, F(8) * F(6));
            FS(2, F(4) - F(3));
            FS(0, F(0) - F(1));
            FS(2, F(8) * F(2));
            FS(0, F(8) * F(0));
            FS(31, F(3) + F(2));
            FS(30, F(1) + F(0));
            FS(1, F(31) * F(31));
            FS(0, F(30) * F(30));
            FS(1, F(1) + F(0));
            BL(0x801EAF6Cu, hle_fn_802E8868);
            F(1) = frsp(F(1));
            LFS(0, F_0_E348);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 2)) {
                FS(7, F(31) / F(1));
                LFS(5, R(31) + 1268);
                LFS(3, R(31) + 1272);
                LFS(0, R(31) + 1344);
                STFS(R(31) + 1260, 7);
                FS(6, F(30) / F(1));
                STFS(R(31) + 1264, 6);
                FS(4, F(7) - F(5));
                LFS(1, D_80429844);
                FS(2, F(6) - F(3));
                FS(1, F(1) * F(4));
                FS(1, F(5) + F(1));
                STFS(R(31) + 1268, 1);
                FS(4, F(7) - F(1));
                LFS(1, D_80429844);
                FS(1, F(1) * F(2));
                FS(2, F(4) * F(4));
                FS(1, F(3) + F(1));
                STFS(R(31) + 1272, 1);
                FS(1, F(6) - F(1));
                FS(1, F(1) * F(1));
                FS(1, F(2) + F(1));
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u16(D_80429848);
                    gm_set_u16(R(31) + 1276, R(0));
                } else {
                    R(3) = gm_u16(R(31) + 1276);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(3) - 1;
                        gm_set_u16(R(31) + 1276, R(0));
                    }
                }
            }
        }
    }
}

/* 0x801EB030 fn_801EB030 - called by: fn_801EB160 */
static void kpad_eb030(GM_CTX) {
    I2_FN(0x801EB030u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1240);
    LFS(0, R(3) + 1244);
    FS(1, F(1) * F(1));
    FS(0, F(0) * F(0));
    FS(30, F(1) + F(0));
    FMR(1, 30);
    BL(0x801EB078u, hle_fn_802E8868);
    LFS(0, R(31) + 1248);
    F(31) = frsp(F(1));
    ctx->f[29].u = ctx->f[0].u ^ 0x8000000000000000ull;
    FS(0, F(29) * F(29));
    FS(1, F(30) + F(0));
    BL(0x801EB090u, hle_fn_802E8868);
    F(5) = frsp(F(1));
    LFS(0, F_0_E348);
    cr_fcmp(ctx, 0, F(0), F(5));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, F_2);
        cr_fcmp(ctx, 0, F(5), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            FS(2, F(31) / F(5));
            LFS(0, F_1);
            FS(29, F(29) / F(5));
            cr_fcmp(ctx, 0, F(5), F(0));
            if (CR_BIT(ctx, 1)) FS(5, F(1) - F(5));
            LFS(0, D_8042983C);
            LFS(3, R(31) + 84);
            FS(4, F(5) * F(0));
            LFS(1, R(31) + 88);
            FS(2, F(2) - F(3));
            FS(0, F(29) - F(1));
            FS(5, F(5) * F(4));
            FS(2, F(5) * F(2));
            FS(0, F(5) * F(0));
            FS(31, F(3) + F(2));
            FS(30, F(1) + F(0));
            FS(1, F(31) * F(31));
            FS(0, F(30) * F(30));
            FS(1, F(1) + F(0));
            BL(0x801EB108u, hle_fn_802E8868);
            F(1) = frsp(F(1));
            LFS(0, F_0_E348);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 2)) {
                FS(0, F(31) / F(1));
                STFS(R(31) + 84, 0);
                FS(0, F(30) / F(1));
                STFS(R(31) + 88, 0);
            }
        }
    }
}

/* 0x801EB160 fn_801EB160 - called by: fn_801ED3C0 */
static void kpad_eb160(GM_CTX) {
    I2_FN(0x801EB160u);
    R(5) = 0x43300000u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(6) = gm_u8(R(4) + 54);
    gm_set_u32(R(1) + 48, R(5));
    R(0) = R(6) - 1;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u32(R(1) + 56, R(5));
    if (CR_BIT(ctx, 1)) {
        R(0) = R(6) - 4;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 1)) {
            R(0) = R(6) - 7;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(6), 11);
                if (!CR_BIT(ctx, 2)) return;
            }
        }
    }
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 2);
    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[3].u = ld64(base, ea_); }
    R(0) = (uint32_t)-(int32_t)R(0);
    LFS(1, R(3) + 1296);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 52, R(0));
    LFS(0, F_0_E348);
    { uint32_t ea_ = (uint32_t)(R(1) + 48); ctx->f[2].u = ld64(base, ea_); }
    LFS(4, D_80429884);
    FS(2, F(2) - F(3));
    FS(1, F(2) * F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(1), F(4));
        if (!CR_BIT(ctx, 1)) FMR(4, 1);
    } else {
        ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(4));
        if (!CR_BIT(ctx, 0)) FMR(4, 1);
    }
    STFS(R(3) + 1240, 4);
    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[3].u = ld64(base, ea_); }
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 6);
    LFS(1, R(3) + 1304);
    R(0) = (uint32_t)-(int32_t)R(0);
    LFS(0, F_0_E348);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 60, R(0));
    LFS(4, D_80429884);
    { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[2].u = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    FS(1, F(2) * F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(1), F(4));
        if (!CR_BIT(ctx, 1)) FMR(4, 1);
    } else {
        ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(4));
        if (!CR_BIT(ctx, 0)) FMR(4, 1);
    }
    STFS(R(3) + 1244, 4);
    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[3].u = ld64(base, ea_); }
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 4);
    LFS(1, R(3) + 1300);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 52, R(0));
    LFS(0, F_0_E348);
    { uint32_t ea_ = (uint32_t)(R(1) + 48); ctx->f[2].u = ld64(base, ea_); }
    LFS(4, D_80429884);
    FS(2, F(2) - F(3));
    FS(1, F(2) * F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(1), F(4));
        if (!CR_BIT(ctx, 1)) FMR(4, 1);
    } else {
        ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(4));
        if (!CR_BIT(ctx, 0)) FMR(4, 1);
    }
    R(6) = gm_u32(R(3) + 12);
    R(4) = R(30) + 12;
    R(5) = gm_u32(R(3) + 16);
    R(0) = gm_u32(R(3) + 20);
    STFS(R(3) + 1248, 4);
    R(3) = R(30);
    LFS(1, R(30) + 1240);
    gm_set_u32(R(1) + 20, R(6));
    gm_set_u32(R(1) + 24, R(5));
    gm_set_u32(R(1) + 28, R(0));
    BL(0x801EB2E4u, hle_fn_801EADD0);
    LFS(1, R(30) + 1244);
    R(3) = R(30);
    R(4) = R(30) + 16;
    BL(0x801EB2F4u, hle_fn_801EADD0);
    LFS(1, R(30) + 1248);
    R(3) = R(30);
    R(4) = R(30) + 20;
    BL(0x801EB304u, hle_fn_801EADD0);
    LFS(1, R(30) + 12);
    LFS(0, R(30) + 16);
    FS(1, F(1) * F(1));
    LFS(2, R(30) + 20);
    FS(0, F(0) * F(0));
    FS(2, F(2) * F(2));
    FS(0, F(1) + F(0));
    FS(1, F(2) + F(0));
    BL(0x801EB328u, hle_fn_802E8868);
    LFS(2, R(1) + 20);
    F(6) = frsp(F(1));
    LFS(0, R(30) + 12);
    LFS(1, R(1) + 24);
    FS(5, F(2) - F(0));
    LFS(0, R(30) + 16);
    LFS(2, R(1) + 28);
    FS(4, F(1) - F(0));
    LFS(0, R(30) + 20);
    FS(1, F(5) * F(5));
    FS(3, F(2) - F(0));
    STFS(R(30) + 24, 6);
    FS(0, F(4) * F(4));
    STFS(R(1) + 20, 5);
    FS(2, F(3) * F(3));
    FS(0, F(1) + F(0));
    STFS(R(1) + 24, 4);
    STFS(R(1) + 28, 3);
    FS(1, F(2) + F(0));
    BL(0x801EB378u, hle_fn_802E8868);
    F(0) = frsp(F(1));
    R(3) = R(30);
    STFS(R(30) + 28, 0);
    BL(0x801EB388u, hle_fn_801EAE90);
    R(3) = R(30);
    BL(0x801EB390u, hle_fn_801EB030);
    R(0) = gm_u8(R(31) + 41);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 40);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 54);
            cr_cmp_u(ctx, 0, R(0), 0x4u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x5u);
                if (!CR_BIT(ctx, 2)) return;
            }
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 42);
            { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[3].u = ld64(base, ea_); }
            R(0) = (uint32_t)-(int32_t)R(0);
            LFS(1, R(30) + 1308);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 60, R(0));
            LFS(0, F_0_E348);
            { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[2].u = ld64(base, ea_); }
            LFS(4, D_80429888);
            FS(2, F(2) - F(3));
            FS(1, F(2) * F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(1), F(4));
                if (!CR_BIT(ctx, 1)) FMR(4, 1);
            } else {
                ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(4));
                if (!CR_BIT(ctx, 0)) FMR(4, 1);
            }
            STFS(R(1) + 32, 4);
            { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[3].u = ld64(base, ea_); }
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 46);
            LFS(1, R(30) + 1316);
            R(0) = (uint32_t)-(int32_t)R(0);
            LFS(0, F_0_E348);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 52, R(0));
            LFS(4, D_80429888);
            { uint32_t ea_ = (uint32_t)(R(1) + 48); ctx->f[2].u = ld64(base, ea_); }
            FS(2, F(2) - F(3));
            FS(1, F(2) * F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(1), F(4));
                if (!CR_BIT(ctx, 1)) FMR(4, 1);
            } else {
                ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(4));
                if (!CR_BIT(ctx, 0)) FMR(4, 1);
            }
            STFS(R(1) + 36, 4);
            { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[3].u = ld64(base, ea_); }
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 44);
            LFS(1, R(30) + 1312);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 60, R(0));
            LFS(0, F_0_E348);
            { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[2].u = ld64(base, ea_); }
            LFS(4, D_80429888);
            FS(2, F(2) - F(3));
            FS(1, F(2) * F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(1), F(4));
                if (!CR_BIT(ctx, 1)) FMR(4, 1);
            } else {
                ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(4));
                if (!CR_BIT(ctx, 0)) FMR(4, 1);
            }
            STFS(R(1) + 40, 4);
            R(0) = gm_u8(R(30) + 1374);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(1) + 32;
                R(5) = R(4);
                R(3) = D_803A30A8;
                BL(0x801EB4E4u, PSMTXMultVec_801C1160);
            }
            R(6) = gm_u32(R(30) + 104);
            R(3) = R(30);
            R(5) = gm_u32(R(30) + 108);
            R(4) = R(30) + 104;
            R(0) = gm_u32(R(30) + 112);
            gm_set_u32(R(1) + 8, R(6));
            LFS(1, R(1) + 32);
            gm_set_u32(R(1) + 12, R(5));
            gm_set_u32(R(1) + 16, R(0));
            BL(0x801EB50Cu, hle_fn_801EADD0);
            LFS(1, R(1) + 36);
            R(3) = R(30);
            R(4) = R(30) + 108;
            BL(0x801EB51Cu, hle_fn_801EADD0);
            LFS(1, R(1) + 40);
            R(3) = R(30);
            R(4) = R(30) + 112;
            BL(0x801EB52Cu, hle_fn_801EADD0);
            LFS(1, R(30) + 104);
            LFS(0, R(30) + 108);
            FS(1, F(1) * F(1));
            LFS(2, R(30) + 112);
            FS(0, F(0) * F(0));
            FS(2, F(2) * F(2));
            FS(0, F(1) + F(0));
            FS(1, F(2) + F(0));
            BL(0x801EB550u, hle_fn_802E8868);
            LFS(2, R(1) + 8);
            F(6) = frsp(F(1));
            LFS(0, R(30) + 104);
            LFS(1, R(1) + 12);
            FS(5, F(2) - F(0));
            LFS(0, R(30) + 108);
            LFS(2, R(1) + 16);
            FS(4, F(1) - F(0));
            LFS(0, R(30) + 112);
            FS(1, F(5) * F(5));
            FS(3, F(2) - F(0));
            STFS(R(30) + 116, 6);
            FS(0, F(4) * F(4));
            STFS(R(1) + 8, 5);
            FS(2, F(3) * F(3));
            FS(0, F(1) + F(0));
            STFS(R(1) + 12, 4);
            STFS(R(1) + 16, 3);
            FS(1, F(2) + F(0));
            BL(0x801EB5A0u, hle_fn_802E8868);
            F(0) = frsp(F(1));
            STFS(R(30) + 120, 0);
        }
    }
}

/* 0x801EB5C0 fn_801EB5C0 - called by: fn_801EC2F0 */
static void kpad_eb5c0(GM_CTX) {
    I2_FN(0x801EB5C0u);
    LFS(30, D_80429858);
    NV_R(25, R(3));
    LFS(29, F_0_E348);
    NV_R(29, R(3) + 240);
    LFS(31, F_1);
    NV_R(31, R(3) + 276);
    for (;;) {
        R(0) = gm_u8(R(29) + 8);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(28, R(29) + 12);
            NV_R(30, R(25) + 276);
            for (;;) {
                R(0) = gm_u8(R(28) + 8);
                R(0) = (uint32_t)(int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(3, R(28) + 0);
                    LFS(2, R(29) + 0);
                    LFS(1, R(28) + 4);
                    LFS(0, R(29) + 4);
                    FS(27, F(3) - F(2));
                    FS(28, F(1) - F(0));
                    FS(1, F(27) * F(27));
                    FS(0, F(28) * F(28));
                    FS(1, F(1) + F(0));
                    BL(0x801EB65Cu, hle_fn_802E8868);
                    F(0) = frsp(F(1));
                    LFS(5, R(25) + 220);
                    LFS(2, R(25) + 224);
                    LFS(1, R(25) + 1348);
                    FS(3, F(31) / F(0));
                    LFS(0, R(25) + 1352);
                    FS(27, F(27) * F(3));
                    FS(28, F(28) * F(3));
                    FS(6, F(1) * F(3));
                    FS(4, F(5) * F(27));
                    FS(3, F(2) * F(28));
                    FS(2, F(2) * F(27));
                    FS(1, F(5) * F(28));
                    FS(3, F(4) + F(3));
                    cr_fcmp(ctx, 0, F(6), F(0));
                    FS(2, F(2) - F(1));
                    STFS(R(1) + 8, 3);
                    STFS(R(1) + 12, 2);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, D_80429850);
                        cr_fcmp(ctx, 0, F(6), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (!CR_BIT(ctx, 2)) {
                            LFS(1, R(25) + 1260);
                            LFS(0, R(25) + 1264);
                            FS(1, F(1) * F(3));
                            FS(0, F(0) * F(2));
                            FS(0, F(1) + F(0));
                            cr_fcmp(ctx, 0, F(0), F(29));
                            if (!CR_BIT(ctx, 0)) {
                                cr_fcmp(ctx, 0, F(0), F(30));
                                if (CR_BIT(ctx, 1)) {
                                    FMR(30, 0);
                                    NV_R(27, R(29));
                                    NV_R(26, R(28));
                                }
                            } else {
                                ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                                cr_fcmp(ctx, 0, F(0), F(30));
                                if (CR_BIT(ctx, 1)) {
                                    FMR(30, 0);
                                    NV_R(27, R(28));
                                    NV_R(26, R(29));
                                }
                            }
                        }
                    }
                }
                NV_R(28, R(28) + 12);
                cr_cmp_u(ctx, 0, R(28), R(30));
                if (CR_BIT(ctx, 1)) break;
                GM_LOOP();
            }
        }
        NV_R(29, R(29) + 12);
        cr_cmp_u(ctx, 0, R(29), R(31));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(0, D_80429858);
    cr_fcmp(ctx, 0, F(30), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(27) + 0);
        R(3) = 2;
        R(0) = gm_u32(R(27) + 4);
        gm_set_u32(R(25) + 292, R(0));
        gm_set_u32(R(25) + 288, R(4));
        R(0) = gm_u32(R(27) + 8);
        gm_set_u32(R(25) + 296, R(0));
        R(4) = gm_u32(R(26) + 0);
        R(0) = gm_u32(R(26) + 4);
        gm_set_u32(R(25) + 304, R(0));
        gm_set_u32(R(25) + 300, R(4));
        R(0) = gm_u32(R(26) + 8);
        gm_set_u32(R(25) + 308, R(0));
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 48;
}

/* 0x801EB7B0 fn_801EB7B0 - called by: fn_801EC2F0 */
static void kpad_eb7b0(GM_CTX) {
    I2_FN(0x801EB7B0u);
    LFS(31, F_2);
    NV_R(31, R(3));
    LFS(29, F_0_E348);
    NV_R(28, R(3) + 240);
    LFS(30, F_1);
    NV_R(30, R(3) + 276);
    for (;;) {
        R(0) = gm_u8(R(28) + 8);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(27, R(28) + 12);
            NV_R(29, R(31) + 276);
            for (;;) {
                R(0) = gm_u8(R(27) + 8);
                R(0) = (uint32_t)(int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(3, R(27) + 0);
                    LFS(2, R(28) + 0);
                    LFS(1, R(27) + 4);
                    LFS(0, R(28) + 4);
                    FS(28, F(3) - F(2));
                    FS(27, F(1) - F(0));
                    FS(1, F(28) * F(28));
                    FS(0, F(27) * F(27));
                    FS(1, F(1) + F(0));
                    BL(0x801EB84Cu, hle_fn_802E8868);
                    F(2) = frsp(F(1));
                    LFS(1, R(31) + 1348);
                    LFS(0, R(31) + 1352);
                    FS(4, F(30) / F(2));
                    FS(3, F(28) * F(4));
                    FS(2, F(27) * F(4));
                    FS(4, F(4) * F(1));
                    STFS(R(1) + 8, 3);
                    STFS(R(1) + 12, 2);
                    cr_fcmp(ctx, 0, F(4), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, D_80429850);
                        cr_fcmp(ctx, 0, F(4), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, R(31) + 1232);
                            FS(4, F(4) - F(0));
                            cr_fcmp(ctx, 0, F(4), F(29));
                            if (!CR_BIT(ctx, 0)) {
                                LFS(0, R(31) + 1336);
                                FS(4, F(4) * F(0));
                            } else {
                                LFS(0, R(31) + 1340);
                                FS(4, F(4) * F(0));
                            }
                            cr_fcmp(ctx, 0, F(4), F(30));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (!CR_BIT(ctx, 2)) {
                                LFS(3, R(31) + 1224);
                                LFS(2, R(1) + 8);
                                LFS(1, R(31) + 1228);
                                LFS(0, R(1) + 12);
                                FS(2, F(3) * F(2));
                                FS(0, F(1) * F(0));
                                FS(1, F(2) + F(0));
                                cr_fcmp(ctx, 0, F(1), F(29));
                                if (!CR_BIT(ctx, 0)) {
                                    R(0) = 0;
                                } else {
                                    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                                    R(0) = 1;
                                }
                                LFS(0, D_8042985C);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                if (!CR_BIT(ctx, 2)) {
                                    FS(1, F(30) - F(1));
                                    FS(0, F(30) - F(0));
                                    FS(0, F(1) / F(0));
                                    FS(4, F(4) + F(0));
                                    cr_fcmp(ctx, 0, F(4), F(31));
                                    if (CR_BIT(ctx, 0)) {
                                        FMR(31, 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                        if (CR_BIT(ctx, 2)) {
                                            NV_R(26, R(28));
                                            NV_R(25, R(27));
                                        } else {
                                            NV_R(26, R(27));
                                            NV_R(25, R(28));
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                NV_R(27, R(27) + 12);
                cr_cmp_u(ctx, 0, R(27), R(29));
                if (CR_BIT(ctx, 1)) break;
                GM_LOOP();
            }
        }
        NV_R(28, R(28) + 12);
        cr_cmp_u(ctx, 0, R(28), R(30));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(0, F_2);
    cr_fcmp(ctx, 0, F(0), F(31));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(26) + 0);
        R(3) = 2;
        R(0) = gm_u32(R(26) + 4);
        gm_set_u32(R(31) + 292, R(0));
        gm_set_u32(R(31) + 288, R(4));
        R(0) = gm_u32(R(26) + 8);
        gm_set_u32(R(31) + 296, R(0));
        R(4) = gm_u32(R(25) + 0);
        R(0) = gm_u32(R(25) + 4);
        gm_set_u32(R(31) + 304, R(0));
        gm_set_u32(R(31) + 300, R(4));
        R(0) = gm_u32(R(25) + 8);
        gm_set_u32(R(31) + 308, R(0));
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 48;
}

/* 0x801EB9E0 fn_801EB9E0 - called by: fn_801EC2F0 */
static void kpad_eb9e0(GM_CTX) {
    GM_FN(0x801EB9E0u);   /* (no LR saved: r0 stays as the body leaves it) */
    R(8) = R(3) + 240;
    R(0) = R(3) + 288;
    LFS(5, R(3) + 220);
    LFS(0, R(3) + 1260);
    LFS(3, R(3) + 224);
    LFS(1, R(3) + 1264);
    FS(4, F(5) * F(0));
    FS(2, F(3) * F(0));
    LFS(0, R(3) + 1236);
    FS(3, F(3) * F(1));
    FS(1, F(5) * F(1));
    FS(7, F(4) + F(3));
    FS(8, F(2) - F(1));
    FS(7, F(7) * F(0));
    FS(8, F(8) * F(0));
    for (;;) {
        R(4) = gm_u8(R(8) + 8);
        R(4) = (uint32_t)(int8_t)R(4);
        CR0(ctx, R(4));
        if (CR_BIT(ctx, 2)) {
            LFS(2, R(8) + 0);
            LFS(0, R(8) + 4);
            FS(1, F(2) - F(7));
            LFS(3, R(3) + 1320);
            FS(6, F(0) - F(8));
            FS(5, F(2) + F(7));
            STFS(R(1) + 16, 1);
            FS(4, F(0) + F(8));
            cr_fcmp(ctx, 0, F(1), F(3));
            STFS(R(1) + 20, 6);
            STFS(R(1) + 8, 5);
            STFS(R(1) + 12, 4);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            int go1 = 0;
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                LFS(2, R(3) + 1328);
                cr_fcmp(ctx, 0, F(1), F(2));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    LFS(1, R(3) + 1324);
                    cr_fcmp(ctx, 0, F(6), F(1));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        LFS(0, R(3) + 1332);
                        cr_fcmp(ctx, 0, F(6), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (!CR_BIT(ctx, 2)) {
                            cr_fcmp(ctx, 0, F(5), F(3));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(7) = gm_u32(R(8) + 0);
                                R(4) = 0;
                                R(5) = gm_u32(R(8) + 4);
                                R(0) = 0 - 1;
                                gm_set_u32(R(3) + 292, R(5));
                                R(6) = gm_u32(R(1) + 8);
                                gm_set_u32(R(3) + 288, R(7));
                                R(5) = gm_u32(R(1) + 12);
                                R(7) = gm_u32(R(8) + 8);
                                gm_set_u32(R(3) + 296, R(7));
                                gm_set_u32(R(3) + 300, R(6));
                                gm_set_u32(R(3) + 304, R(5));
                                gm_set_u8(R(3) + 308, R(4));
                                gm_set_u8(R(3) + 309, R(0));
                                R(3) = 0 - 1;
                                break;
                            }
                            cr_fcmp(ctx, 0, F(5), F(2));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(7) = gm_u32(R(8) + 0);
                                R(4) = 0;
                                R(5) = gm_u32(R(8) + 4);
                                R(0) = 0 - 1;
                                gm_set_u32(R(3) + 292, R(5));
                                R(6) = gm_u32(R(1) + 8);
                                gm_set_u32(R(3) + 288, R(7));
                                R(5) = gm_u32(R(1) + 12);
                                R(7) = gm_u32(R(8) + 8);
                                gm_set_u32(R(3) + 296, R(7));
                                gm_set_u32(R(3) + 300, R(6));
                                gm_set_u32(R(3) + 304, R(5));
                                gm_set_u8(R(3) + 308, R(4));
                                gm_set_u8(R(3) + 309, R(0));
                                R(3) = 0 - 1;
                                break;
                            }
                            cr_fcmp(ctx, 0, F(4), F(1));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(7) = gm_u32(R(8) + 0);
                                R(4) = 0;
                                R(5) = gm_u32(R(8) + 4);
                                R(0) = 0 - 1;
                                gm_set_u32(R(3) + 292, R(5));
                                R(6) = gm_u32(R(1) + 8);
                                gm_set_u32(R(3) + 288, R(7));
                                R(5) = gm_u32(R(1) + 12);
                                R(7) = gm_u32(R(8) + 8);
                                gm_set_u32(R(3) + 296, R(7));
                                gm_set_u32(R(3) + 300, R(6));
                                gm_set_u32(R(3) + 304, R(5));
                                gm_set_u8(R(3) + 308, R(4));
                                gm_set_u8(R(3) + 309, R(0));
                                R(3) = 0 - 1;
                                break;
                            }
                            cr_fcmp(ctx, 0, F(4), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(7) = gm_u32(R(8) + 0);
                                R(4) = 0;
                                R(5) = gm_u32(R(8) + 4);
                                R(0) = 0 - 1;
                                gm_set_u32(R(3) + 292, R(5));
                                R(6) = gm_u32(R(1) + 8);
                                gm_set_u32(R(3) + 288, R(7));
                                R(5) = gm_u32(R(1) + 12);
                                R(7) = gm_u32(R(8) + 8);
                                gm_set_u32(R(3) + 296, R(7));
                                gm_set_u32(R(3) + 300, R(6));
                                gm_set_u32(R(3) + 304, R(5));
                                gm_set_u8(R(3) + 308, R(4));
                                gm_set_u8(R(3) + 309, R(0));
                                R(3) = 0 - 1;
                                break;
                            }
                        } else {
                            go1 = 1;
                        }
                    }
                }
            }
            if (go1) {
                LFS(1, R(1) + 8);
                LFS(0, R(3) + 1320);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, R(3) + 1328);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, R(1) + 12);
                        LFS(0, R(3) + 1324);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            LFS(0, R(3) + 1332);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(7) = gm_u32(R(8) + 0);
                                R(4) = 0;
                                R(5) = gm_u32(R(8) + 4);
                                R(0) = 0 - 1;
                                gm_set_u32(R(3) + 304, R(5));
                                R(6) = gm_u32(R(1) + 16);
                                gm_set_u32(R(3) + 300, R(7));
                                R(5) = gm_u32(R(1) + 20);
                                R(7) = gm_u32(R(8) + 8);
                                gm_set_u32(R(3) + 308, R(7));
                                gm_set_u32(R(3) + 288, R(6));
                                gm_set_u32(R(3) + 292, R(5));
                                gm_set_u8(R(3) + 296, R(4));
                                gm_set_u8(R(3) + 297, R(0));
                                R(3) = 0 - 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
        R(8) = R(8) + 12;
        cr_cmp_u(ctx, 0, R(8), R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
    }
}

/* 0x801EBBA0 fn_801EBBA0 - called by: fn_801EC2F0 */
static void kpad_ebba0(GM_CTX) {
    LFS(0, D_80429868);
    R(6) = R(3) + 288;
    R(0) = R(3) + 312;
    FS(4, F(0) * F(0));
    for (;;) {
        R(4) = gm_u8(R(6) + 8);
        R(4) = (uint32_t)(int8_t)R(4);
        CR0(ctx, R(4));
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(6) + 9);
            R(4) = (uint32_t)(int8_t)R(4);
            CR0(ctx, R(4));
            if (CR_BIT(ctx, 2)) {
                R(7) = R(3) + 240;
                R(4) = R(3) + 288;
                for (;;) {
                    R(5) = gm_u8(R(7) + 8);
                    R(5) = (uint32_t)(int8_t)R(5);
                    CR0(ctx, R(5));
                    if (CR_BIT(ctx, 2)) {
                        LFS(3, R(6) + 0);
                        LFS(2, R(7) + 0);
                        LFS(1, R(6) + 4);
                        LFS(0, R(7) + 4);
                        FS(2, F(3) - F(2));
                        FS(0, F(1) - F(0));
                        FS(1, F(2) * F(2));
                        FS(0, F(0) * F(0));
                        FS(0, F(1) + F(0));
                        cr_fcmp(ctx, 0, F(0), F(4));
                        if (CR_BIT(ctx, 0)) {
                            FMR(4, 0);
                            R(8) = R(6);
                            R(9) = R(7);
                        }
                    }
                    R(7) = R(7) + 12;
                    cr_cmp_u(ctx, 0, R(7), R(4));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                }
            }
        }
        R(6) = R(6) + 12;
        cr_cmp_u(ctx, 0, R(6), R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(0, D_80429868);
    FS(0, F(0) * F(0));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(9) + 4);
        R(0) = R(3) + 288;
        R(5) = gm_u32(R(9) + 0);
        cr_cmp_u(ctx, 0, R(8), R(0));
        gm_set_u32(R(8) + 0, R(5));
        gm_set_u32(R(8) + 4, R(4));
        R(0) = gm_u32(R(9) + 8);
        gm_set_u32(R(8) + 8, R(0));
        LFS(5, R(3) + 220);
        LFS(0, R(3) + 1260);
        LFS(3, R(3) + 224);
        LFS(1, R(3) + 1264);
        FS(4, F(5) * F(0));
        FS(2, F(3) * F(0));
        LFS(0, R(3) + 1220);
        FS(3, F(3) * F(1));
        FS(1, F(5) * F(1));
        FS(3, F(4) + F(3));
        FS(1, F(2) - F(1));
        STFS(R(3) + 1224, 3);
        FS(2, F(0) * F(3));
        FS(3, F(0) * F(1));
        STFS(R(3) + 1228, 1);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(8) + 0);
            R(4) = 0;
            R(0) = 0 - 1;
            FS(0, F(0) - F(2));
            STFS(R(3) + 288, 0);
            LFS(0, R(8) + 4);
            FS(0, F(0) - F(3));
            gm_set_u8(R(3) + 296, R(4));
            STFS(R(3) + 292, 0);
            gm_set_u8(R(3) + 297, R(0));
        } else {
            LFS(0, R(8) + 0);
            R(4) = 0;
            R(0) = 0 - 1;
            FS(0, F(0) + F(2));
            STFS(R(3) + 300, 0);
            LFS(0, R(8) + 4);
            FS(0, F(0) + F(3));
            gm_set_u8(R(3) + 308, R(4));
            STFS(R(3) + 304, 0);
            gm_set_u8(R(3) + 309, R(0));
        }
        R(0) = gm_u8(R(3) + 94);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 1;
        } else {
            R(3) = 0 - 1;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x801EBD20 fn_801EBD20 - called by: fn_801EC2F0 */
static void kpad_ebd20(GM_CTX) {
    I2_FN(0x801EBD20u);
    R(0) = (uint32_t)(int8_t)R(4);
    CR0(ctx, R(0));
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(4, R(3) + 220);
        LFS(1, R(3) + 1224);
        LFS(2, R(3) + 224);
        FS(3, F(4) * F(1));
        LFS(0, R(3) + 1228);
        FS(1, F(2) * F(1));
        R(0) = gm_u8(R(3) + 94);
        FS(2, F(2) * F(0));
        FS(0, F(4) * F(0));
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        FS(3, F(3) + F(2));
        FS(2, F(1) - F(0));
        STFS(R(1) + 16, 3);
        STFS(R(1) + 20, 2);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(3) + 52);
            LFS(0, R(3) + 56);
            FS(1, F(3) - F(1));
            FS(2, F(2) - F(0));
            STFS(R(1) + 8, 1);
            FS(1, F(1) * F(1));
            FS(0, F(2) * F(2));
            STFS(R(1) + 12, 2);
            FS(1, F(1) + F(0));
            BL(0x801EBDE0u, hle_fn_802E8868);
            R(0) = gm_u32(R(30) + 1380);
            F(2) = frsp(F(1));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 184);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (!CR_BIT(ctx, 1)) {
                    R(3) = gm_u32(D_8042AB00);
                    R(0) = gm_u32(D_8042AB04);
                    LFS(0, F_0_E348);
                    gm_set_u32(R(30) + 60, R(3));
                    gm_set_u32(R(30) + 64, R(0));
                    STFS(R(30) + 68, 0);
                } else {
                    FS(0, F(2) - F(0));
                    LFS(4, R(30) + 188);
                    LFS(3, R(1) + 8);
                    LFS(1, R(1) + 12);
                    FS(5, F(0) / F(2));
                    LFS(2, R(30) + 52);
                    LFS(0, R(30) + 56);
                    FS(4, F(4) * F(5));
                    FS(3, F(3) * F(4));
                    FS(1, F(1) * F(4));
                    FS(3, F(2) + F(3));
                    FS(2, F(0) + F(1));
                    STFS(R(1) + 8, 3);
                    FS(1, F(3) * F(3));
                    FS(0, F(2) * F(2));
                    STFS(R(1) + 12, 2);
                    FS(1, F(1) + F(0));
                    BL(0x801EBF08u, hle_fn_802E8868);
                    F(4) = frsp(F(1));
                    LFS(0, R(1) + 8);
                    LFS(2, R(1) + 12);
                    LFS(1, R(30) + 52);
                    FS(3, F(0) / F(4));
                    LFS(0, R(30) + 56);
                    STFS(R(1) + 8, 3);
                    FS(2, F(2) / F(4));
                    STFS(R(1) + 12, 2);
                    FS(2, F(2) - F(0));
                    FS(1, F(3) - F(1));
                    STFS(R(30) + 64, 2);
                    FS(0, F(2) * F(2));
                    STFS(R(30) + 60, 1);
                    FS(1, F(1) * F(1));
                    FS(1, F(1) + F(0));
                    BL(0x801EBF4Cu, hle_fn_802E8868);
                    F(0) = frsp(F(1));
                    R(3) = gm_u32(R(1) + 8);
                    R(0) = gm_u32(R(1) + 12);
                    STFS(R(30) + 68, 0);
                    gm_set_u32(R(30) + 52, R(3));
                    gm_set_u32(R(30) + 56, R(0));
                }
            } else {
                LFS(0, R(30) + 184);
                cr_fcmp(ctx, 0, F(2), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    FS(4, F(2) / F(0));
                    FS(4, F(4) * F(4));
                    FS(4, F(4) * F(4));
                } else {
                    LFS(4, F_1);
                }
                LFS(0, R(30) + 188);
                LFS(3, R(1) + 8);
                FS(4, F(4) * F(0));
                LFS(1, R(1) + 12);
                LFS(2, R(30) + 52);
                LFS(0, R(30) + 56);
                FS(3, F(4) * F(3));
                FS(1, F(4) * F(1));
                FS(3, F(2) + F(3));
                FS(2, F(0) + F(1));
                STFS(R(1) + 8, 3);
                FS(1, F(3) * F(3));
                FS(0, F(2) * F(2));
                STFS(R(1) + 12, 2);
                FS(1, F(1) + F(0));
                BL(0x801EBE54u, hle_fn_802E8868);
                F(4) = frsp(F(1));
                LFS(0, R(1) + 8);
                LFS(2, R(1) + 12);
                LFS(1, R(30) + 52);
                FS(3, F(0) / F(4));
                LFS(0, R(30) + 56);
                STFS(R(1) + 8, 3);
                FS(2, F(2) / F(4));
                STFS(R(1) + 12, 2);
                FS(2, F(2) - F(0));
                FS(1, F(3) - F(1));
                STFS(R(30) + 64, 2);
                FS(0, F(2) * F(2));
                STFS(R(30) + 60, 1);
                FS(1, F(1) * F(1));
                FS(1, F(1) + F(0));
                BL(0x801EBE98u, hle_fn_802E8868);
                F(0) = frsp(F(1));
                R(3) = gm_u32(R(1) + 8);
                R(0) = gm_u32(R(1) + 12);
                STFS(R(30) + 68, 0);
                gm_set_u32(R(30) + 52, R(3));
                gm_set_u32(R(30) + 56, R(0));
            }
        } else {
            R(4) = gm_u32(R(1) + 16);
            R(0) = gm_u32(R(1) + 20);
            gm_set_u32(R(3) + 52, R(4));
            LFS(0, F_0_E348);
            gm_set_u32(R(3) + 56, R(0));
            R(4) = gm_u32(D_8042AB00);
            R(0) = gm_u32(D_8042AB04);
            gm_set_u32(R(3) + 64, R(0));
            gm_set_u32(R(3) + 60, R(4));
            STFS(R(3) + 68, 0);
        }
        LFS(1, R(30) + 1348);
        LFS(0, R(30) + 1220);
        R(0) = gm_u8(R(30) + 94);
        FS(2, F(1) / F(0));
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 72);
            LFS(0, F_0_E348);
            FS(4, F(2) - F(1));
            cr_fcmp(ctx, 0, F(4), F(0));
            if (!CR_BIT(ctx, 0)) {
                FMR(3, 4);
            } else {
                ctx->f[3].u = ctx->f[4].u ^ 0x8000000000000000ull;
            }
            R(0) = gm_u32(R(30) + 1384);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 192);
                cr_fcmp(ctx, 0, F(3), F(0));
                if (!CR_BIT(ctx, 1)) {
                    LFS(0, F_0_E348);
                    STFS(R(30) + 76, 0);
                    STFS(R(30) + 80, 0);
                } else {
                    FS(2, F(3) - F(0));
                    LFS(1, R(30) + 196);
                    LFS(0, F_0_E348);
                    FS(2, F(2) / F(3));
                    FS(1, F(1) * F(2));
                    FS(1, F(1) * F(4));
                    STFS(R(30) + 76, 1);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        STFS(R(30) + 80, 1);
                    } else {
                        ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        STFS(R(30) + 80, 0);
                    }
                    LFS(1, R(30) + 72);
                    LFS(0, R(30) + 76);
                    FS(0, F(1) + F(0));
                    STFS(R(30) + 72, 0);
                }
            } else {
                LFS(0, R(30) + 192);
                cr_fcmp(ctx, 0, F(3), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    FS(3, F(3) / F(0));
                    FS(3, F(3) * F(3));
                    FS(3, F(3) * F(3));
                } else {
                    LFS(3, F_1);
                }
                LFS(1, R(30) + 196);
                LFS(0, F_0_E348);
                FS(3, F(3) * F(1));
                FS(1, F(3) * F(4));
                STFS(R(30) + 76, 1);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    STFS(R(30) + 80, 1);
                } else {
                    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    STFS(R(30) + 80, 0);
                }
                LFS(1, R(30) + 72);
                LFS(0, R(30) + 76);
                FS(0, F(1) + F(0));
                STFS(R(30) + 72, 0);
            }
        } else {
            LFS(0, F_0_E348);
            STFS(R(30) + 72, 2);
            STFS(R(30) + 76, 0);
            STFS(R(30) + 80, 0);
        }
        LFS(2, R(30) + 1228);
        LFS(0, R(30) + 224);
        ctx->f[1].u = ctx->f[2].u ^ 0x8000000000000000ull;
        R(0) = gm_u8(R(30) + 94);
        LFS(5, R(30) + 1224);
        FS(3, F(2) * F(0));
        LFS(4, R(30) + 220);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        FS(0, F(5) * F(0));
        LFS(7, R(30) + 288);
        FS(2, F(1) * F(4));
        LFS(6, R(30) + 300);
        FS(5, F(5) * F(4));
        LFS(4, R(30) + 292);
        LFS(1, R(30) + 304);
        FS(7, F(7) + F(6));
        LFS(8, F_0_5);
        FS(3, F(5) + F(3));
        FS(6, F(4) + F(1));
        LFS(4, R(30) + 216);
        FS(7, F(8) * F(7));
        FS(2, F(2) + F(0));
        LFS(1, R(30) + 212);
        FS(5, F(8) * F(6));
        FS(9, F(3) * F(7));
        LFS(6, R(30) + 228);
        FS(7, F(2) * F(7));
        FS(0, F(3) * F(5));
        LFS(3, R(30) + 232);
        FS(8, F(2) * F(5));
        LFS(5, R(30) + 236);
        ctx->f[2].u = ctx->f[4].u ^ 0x8000000000000000ull;
        FS(7, F(7) + F(0));
        FS(8, F(9) - F(8));
        ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
        FS(3, F(3) - F(7));
        FS(6, F(6) - F(8));
        FS(6, F(5) * F(6));
        FS(5, F(5) * F(3));
        STFS(R(1) + 8, 6);
        FS(3, F(2) * F(6));
        FS(2, F(1) * F(5));
        STFS(R(1) + 12, 5);
        FS(1, F(0) * F(6));
        FS(0, F(4) * F(5));
        FS(3, F(3) + F(2));
        FS(2, F(1) - F(0));
        STFS(R(1) + 16, 3);
        STFS(R(1) + 20, 2);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 32);
            LFS(0, R(30) + 36);
            FS(1, F(3) - F(1));
            FS(2, F(2) - F(0));
            STFS(R(1) + 8, 1);
            FS(1, F(1) * F(1));
            FS(0, F(2) * F(2));
            STFS(R(1) + 12, 2);
            FS(1, F(1) + F(0));
            BL(0x801EC1B8u, hle_fn_802E8868);
            R(0) = gm_u32(R(30) + 1376);
            F(4) = frsp(F(1));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 176);
                cr_fcmp(ctx, 0, F(4), F(0));
                if (!CR_BIT(ctx, 1)) {
                    R(3) = gm_u32(D_8042AB00);
                    R(0) = gm_u32(D_8042AB04);
                    LFS(0, F_0_E348);
                    gm_set_u32(R(30) + 40, R(3));
                    gm_set_u32(R(30) + 44, R(0));
                    STFS(R(30) + 48, 0);
                } else {
                    FS(3, F(4) - F(0));
                    LFS(2, R(30) + 180);
                    LFS(1, R(1) + 8);
                    LFS(0, R(1) + 12);
                    FS(3, F(3) / F(4));
                    FS(2, F(2) * F(3));
                    FS(1, F(2) * F(1));
                    FS(2, F(2) * F(0));
                    STFS(R(30) + 40, 1);
                    FS(1, F(1) * F(1));
                    FS(0, F(2) * F(2));
                    STFS(R(30) + 44, 2);
                    FS(1, F(1) + F(0));
                    BL(0x801EC28Cu, hle_fn_802E8868);
                    F(4) = frsp(F(1));
                    LFS(3, R(30) + 32);
                    LFS(2, R(30) + 40);
                    LFS(1, R(30) + 36);
                    LFS(0, R(30) + 44);
                    FS(2, F(3) + F(2));
                    STFS(R(30) + 48, 4);
                    FS(0, F(1) + F(0));
                    STFS(R(30) + 32, 2);
                    STFS(R(30) + 36, 0);
                }
            } else {
                LFS(0, R(30) + 176);
                cr_fcmp(ctx, 0, F(4), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    FS(2, F(4) / F(0));
                    FS(2, F(2) * F(2));
                    FS(2, F(2) * F(2));
                } else {
                    LFS(2, F_1);
                }
                LFS(0, R(30) + 180);
                LFS(1, R(1) + 8);
                FS(2, F(2) * F(0));
                LFS(0, R(1) + 12);
                FS(1, F(2) * F(1));
                FS(2, F(2) * F(0));
                STFS(R(30) + 40, 1);
                FS(1, F(1) * F(1));
                FS(0, F(2) * F(2));
                STFS(R(30) + 44, 2);
                FS(1, F(1) + F(0));
                BL(0x801EC21Cu, hle_fn_802E8868);
                F(4) = frsp(F(1));
                LFS(3, R(30) + 32);
                LFS(2, R(30) + 40);
                LFS(1, R(30) + 36);
                LFS(0, R(30) + 44);
                FS(2, F(3) + F(2));
                STFS(R(30) + 48, 4);
                FS(0, F(1) + F(0));
                STFS(R(30) + 32, 2);
                STFS(R(30) + 36, 0);
            }
        } else {
            R(3) = gm_u32(R(1) + 16);
            R(0) = gm_u32(R(1) + 20);
            gm_set_u32(R(30) + 32, R(3));
            LFS(0, F_0_E348);
            gm_set_u32(R(30) + 36, R(0));
            R(3) = gm_u32(D_8042AB00);
            R(0) = gm_u32(D_8042AB04);
            gm_set_u32(R(30) + 44, R(0));
            gm_set_u32(R(30) + 40, R(3));
            STFS(R(30) + 48, 0);
        }
        gm_set_u8(R(30) + 94, R(31));
    } else {
        R(0) = 0;
        gm_set_u8(R(3) + 94, R(0));
    }
}

/* 0x801EC2F0 fn_801EC2F0 - called by: fn_801ED3C0 */
static void kpad_ec2f0(GM_CTX) {
    I2_FN(0x801EC2F0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 54);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    int go1 = 0;
    if (CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x5u);
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x8u);
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                cr_cmp_u(ctx, 0, R(0), 0xBu);
                int go4 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go4 = 1;
                } else {
                    R(0) = gm_u8(R(3) + 1367);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        go4 = 1;
                    } else {
                        go1 = 1;
                    }
                }
                if (go4) {
                    R(5) = R(3) + 276;
                    R(0) = R(3) + 240;
                    R(4) = 0 - 1;
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        gm_set_u8(R(5) + 8, R(4));
                        R(5) = R(5) - 12;
                        cr_cmp_u(ctx, 0, R(5), R(0));
                        if (CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                    }
                }
            }
        }
    }
    if (go1) {
        { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[4].u = ld64(base, ea_); }
        R(8) = R(4) + 32;
        LFS(3, F_0_00195312);
        R(9) = R(3) + 276;
        LFS(2, F_0_999023);
        R(0) = R(3) + 240;
        LFS(1, F_0_749023);
        R(4) = 0 - 1;
        R(7) = 0x43300000u;
        R(5) = 0;
        for (;;) {
            R(6) = gm_u16(R(8) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
            if (CR_BIT(ctx, 2)) {
                gm_set_u8(R(9) + 8, R(4));
            } else {
                R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 0);
                gm_set_u32(R(1) + 8, R(7));
                R(6) = R(6) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(6));
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 16, R(7));
                FS(0, F(0) - F(4));
                FS(0, F(3) * F(0));
                FS(0, F(0) - F(2));
                STFS(R(9) + 0, 0);
                R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 2);
                R(6) = R(6) ^ 0x80000000u;
                gm_set_u32(R(1) + 20, R(6));
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(4));
                FS(0, F(3) * F(0));
                FS(0, F(0) - F(1));
                STFS(R(9) + 4, 0);
                gm_set_u8(R(9) + 8, R(5));
                gm_set_u8(R(9) + 9, R(5));
            }
            R(9) = R(9) - 12;
            R(8) = R(8) - 8;
            cr_cmp_u(ctx, 0, R(9), R(0));
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(7) = R(3) + 276;
    R(6) = R(3) + 240;
    R(4) = R(7);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u8(R(4) + 8);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            LFS(1, R(4) + 0);
            LFS(0, R(3) + 1320);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(4) + 8);
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(4) + 8, R(0));
            } else {
                LFS(0, R(3) + 1328);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(4) + 8);
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(4) + 8, R(0));
                } else {
                    LFS(1, R(4) + 4);
                    LFS(0, R(3) + 1324);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(4) + 8);
                        R(0) = R(0) | 0x1u;
                        gm_set_u8(R(4) + 8, R(0));
                    } else {
                        LFS(0, R(3) + 1332);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(4) + 8);
                            R(0) = R(0) | 0x1u;
                            gm_set_u8(R(4) + 8, R(0));
                        }
                    }
                }
            }
        }
        R(4) = R(4) - 12;
        cr_cmp_u(ctx, 0, R(4), R(6));
        if (CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u8(R(6) + 8);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(5) = R(6) + 12;
            for (;;) {
                R(4) = gm_u8(R(5) + 8);
                R(0) = (uint32_t)(int8_t)R(4);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(6) + 0);
                    LFS(0, R(5) + 0);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, R(6) + 4);
                        LFS(0, R(5) + 4);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = R(4) | 0x2u;
                            gm_set_u8(R(5) + 8, R(0));
                        }
                    }
                }
                R(5) = R(5) + 12;
                cr_cmp_u(ctx, 0, R(5), R(7));
                if (CR_BIT(ctx, 1)) break;
                GM_LOOP();
            }
        }
        R(6) = R(6) + 12;
        cr_cmp_u(ctx, 0, R(6), R(7));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u16(R(3) + 312, R(0));
    R(5) = R(3) + 276;
    R(0) = R(3) + 240;
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(4) = gm_u8(R(5) + 8);
        R(4) = (uint32_t)(int8_t)R(4);
        CR0(ctx, R(4));
        if (CR_BIT(ctx, 2)) {
            R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 312);
            R(4) = R(4) + 1;
            gm_set_u16(R(3) + 312, R(4));
        }
        R(5) = R(5) - 12;
        cr_cmp_u(ctx, 0, R(5), R(0));
        if (CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(3) + 84);
    LFS(0, D_80429864);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0);
    } else {
        R(0) = gm_u8(R(3) + 94);
        R(0) = (uint32_t)(int8_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        int go5 = 0;
        if (CR_BIT(ctx, 2)) {
            go5 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), -2);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                int go6 = 0;
                if (CR_BIT(ctx, 2)) {
                    go6 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 312);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                        int go7 = 0;
                        if (CR_BIT(ctx, 0)) {
                            go7 = 1;
                        } else {
                            R(3) = R(31);
                            BL(0x801EC5F4u, hle_fn_801EB5C0);
                            R(0) = (uint32_t)(int8_t)R(3);
                            CR0(ctx, R(0));
                            NV_R(30, R(3));
                            if (CR_BIT(ctx, 2)) go7 = 1;
                        }
                        if (go7) {
                            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 312);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(30, 0);
                            } else {
                                R(3) = R(31);
                                BL(0x801EC614u, hle_fn_801EB9E0);
                                R(0) = (uint32_t)(int8_t)R(3);
                                CR0(ctx, R(0));
                                NV_R(30, R(3));
                                if (CR_BIT(ctx, 2)) NV_R(30, 0);
                            }
                        }
                    } else {
                        go6 = 1;
                    }
                }
                if (go6) {
                    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 312);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                    int go8 = 0;
                    if (CR_BIT(ctx, 0)) {
                        go8 = 1;
                    } else {
                        R(3) = R(31);
                        BL(0x801EC5B0u, hle_fn_801EB5C0);
                        R(0) = (uint32_t)(int8_t)R(3);
                        CR0(ctx, R(0));
                        NV_R(30, R(3));
                        if (CR_BIT(ctx, 2)) go8 = 1;
                    }
                    if (go8) {
                        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 312);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        if (CR_BIT(ctx, 0)) {
                            NV_R(30, 0);
                        } else {
                            R(3) = R(31);
                            BL(0x801EC5D0u, hle_fn_801EBBA0);
                            R(0) = (uint32_t)(int8_t)R(3);
                            CR0(ctx, R(0));
                            NV_R(30, R(3));
                            if (CR_BIT(ctx, 2)) NV_R(30, 0);
                        }
                    }
                }
            } else {
                go5 = 1;
            }
        }
        if (go5) {
            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 312);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            int go9 = 0;
            if (CR_BIT(ctx, 0)) {
                go9 = 1;
            } else {
                R(3) = R(31);
                BL(0x801EC55Cu, hle_fn_801EB7B0);
                R(0) = (uint32_t)(int8_t)R(3);
                CR0(ctx, R(0));
                NV_R(30, R(3));
                if (CR_BIT(ctx, 2)) go9 = 1;
            }
            if (go9) {
                R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 312);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (CR_BIT(ctx, 0)) {
                    NV_R(30, 0);
                } else {
                    R(3) = R(31);
                    BL(0x801EC57Cu, hle_fn_801EBBA0);
                    R(0) = (uint32_t)(int8_t)R(3);
                    CR0(ctx, R(0));
                    NV_R(30, R(3));
                    if (CR_BIT(ctx, 2)) NV_R(30, 0);
                }
            }
        }
    }
    R(0) = (uint32_t)(int8_t)R(30);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 1278, R(0));
    } else {
        LFS(3, R(31) + 300);
        LFS(2, R(31) + 288);
        LFS(1, R(31) + 304);
        LFS(0, R(31) + 292);
        FS(30, F(3) - F(2));
        FS(31, F(1) - F(0));
        FS(1, F(30) * F(30));
        FS(0, F(31) * F(31));
        FS(1, F(1) + F(0));
        BL(0x801EC654u, hle_fn_802E8868);
        F(3) = frsp(F(1));
        LFS(0, F_1);
        R(0) = gm_u16(R(31) + 1276);
        LFS(1, R(31) + 1348);
        FS(2, F(0) / F(3));
        LFS(4, R(31) + 220);
        LFS(0, R(31) + 224);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(31) + 1220, 3);
        FS(30, F(30) * F(2));
        FS(31, F(31) * F(2));
        FS(1, F(1) * F(2));
        STFS(R(31) + 1224, 30);
        FS(3, F(4) * F(30));
        FS(2, F(0) * F(31));
        STFS(R(31) + 1232, 1);
        FS(1, F(0) * F(30));
        FS(0, F(4) * F(31));
        STFS(R(31) + 1228, 31);
        FS(2, F(3) + F(2));
        FS(3, F(1) - F(0));
        STFS(R(31) + 1252, 2);
        STFS(R(31) + 1256, 3);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 1260);
            LFS(1, R(31) + 1264);
            FS(2, F(2) * F(0));
            LFS(0, D_80429860);
            FS(1, F(3) * F(1));
            FS(1, F(2) + F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(31) + 308, R(0));
                NV_R(30, 0);
                gm_set_u8(R(31) + 296, R(0));
            }
        }
        R(0) = gm_u8(R(31) + 94);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            R(0) = (uint32_t)(int8_t)R(30);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(31) + 1278);
                cr_cmp_u(ctx, 0, R(3), 0xC8u);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(3) + 1;
                    gm_set_u8(R(31) + 1278, R(0));
                } else {
                    LFS(0, R(31) + 1220);
                    STFS(R(31) + 1236, 0);
                }
                R(3) = R(31);
                R(4) = (uint32_t)(int8_t)R(30);
                BL(0x801EC744u, hle_fn_801EBD20);
                return;
            }
        }
        R(0) = 0;
        gm_set_u8(R(31) + 1278, R(0));
    }
    R(3) = R(31);
    R(4) = (uint32_t)(int8_t)R(30);
    BL(0x801EC744u, hle_fn_801EBD20);
}

/* 0x801EC770 fn_801EC770 - called by: fn_801ECAD0 */
static void kpad_ec770(GM_CTX) {
    I2_FN(0x801EC770u);
    R(8) = 0x43300000u;
    R(5) = R(5) ^ 0x80000000u;
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[4].u = ld64(base, ea_); }
    R(4) = R(6) ^ 0x80000000u;
    gm_set_u32(R(1) + 12, R(0));
    R(0) = R(7) ^ 0x80000000u;
    gm_set_u32(R(1) + 8, R(8));
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(31, F(0) - F(4));
    FS(1, F(31) * F(31));
    gm_set_u32(R(1) + 12, R(4));
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[3].u = ld64(base, ea_); }
    FS(29, F(3) - F(4));
    NV_R(31, R(3));
    gm_set_u32(R(1) + 16, R(8));
    gm_set_u32(R(1) + 20, R(5));
    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    FS(30, F(0) - F(4));
    gm_set_u32(R(1) + 20, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[2].u = ld64(base, ea_); }
    FS(0, F(30) * F(30));
    FS(28, F(2) - F(4));
    FS(1, F(1) + F(0));
    BL(0x801EC804u, hle_fn_802E8868);
    F(2) = frsp(F(1));
    cr_fcmp(ctx, 0, F(2), F(29));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(2), F(28));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            FS(1, F(2) - F(29));
            FS(0, F(28) - F(29));
            FS(0, F(1) / F(0));
            FS(0, F(0) / F(2));
            FS(1, F(31) * F(0));
            FS(0, F(30) * F(0));
            STFS(R(31) + 0, 1);
            STFS(R(31) + 4, 0);
        } else {
            FS(0, F(31) / F(2));
            STFS(R(31) + 0, 0);
            FS(0, F(30) / F(2));
            STFS(R(31) + 4, 0);
        }
    } else {
        LFS(0, F_0_E348);
        STFS(R(31) + 4, 0);
        STFS(R(31) + 0, 0);
    }
}

/* 0x801EC8A0 fn_801EC8A0 - called by: fn_801ECAD0 */
static void kpad_ec8a0(GM_CTX) {
    I2_FN(0x801EC8A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    gm_set_u32(R(1) + 8, R(0));
    gm_set_u32(R(1) + 16, R(0));
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(6));
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(7));
            if (CR_BIT(ctx, 0)) {
                R(4) = R(4) - R(6);
                R(0) = R(7) - R(6);
                R(4) = R(4) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(4));
                R(0) = R(0) ^ 0x80000000u;
                { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 20, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) - F(2));
                FS(0, F(1) / F(0));
                STFS(R(3) + 0, 0);
            } else {
                LFS(0, F_1);
                STFS(R(3) + 0, 0);
            }
        } else {
            LFS(0, F_0_E348);
            STFS(R(3) + 0, 0);
        }
    } else {
        R(0) = (uint32_t)-(int32_t)R(4);
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(6));
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(7));
            if (CR_BIT(ctx, 0)) {
                R(4) = R(4) + R(6);
                R(0) = R(7) - R(6);
                R(4) = (uint32_t)-(int32_t)R(4);
                { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                R(4) = R(4) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(4));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 20, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) - F(2));
                FS(0, F(1) / F(0));
                STFS(R(3) + 0, 0);
            } else {
                LFS(0, F_1);
                STFS(R(3) + 0, 0);
            }
        } else {
            LFS(0, F_0_E348);
            STFS(R(3) + 0, 0);
        }
        LFS(0, R(3) + 0);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(3) + 0, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(6));
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(7));
            if (CR_BIT(ctx, 0)) {
                R(4) = R(5) - R(6);
                R(0) = R(7) - R(6);
                R(4) = R(4) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(4));
                R(0) = R(0) ^ 0x80000000u;
                { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 20, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) - F(2));
                FS(0, F(1) / F(0));
                STFS(R(3) + 4, 0);
            } else {
                LFS(0, F_1);
                STFS(R(3) + 4, 0);
            }
        } else {
            LFS(0, F_0_E348);
            STFS(R(3) + 4, 0);
        }
    } else {
        R(0) = (uint32_t)-(int32_t)R(5);
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(6));
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(7));
            if (CR_BIT(ctx, 0)) {
                R(4) = R(5) + R(6);
                R(0) = R(7) - R(6);
                R(4) = (uint32_t)-(int32_t)R(4);
                { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                R(4) = R(4) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(4));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 20, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) - F(2));
                FS(0, F(1) / F(0));
                STFS(R(3) + 4, 0);
            } else {
                LFS(0, F_1);
                STFS(R(3) + 4, 0);
            }
        } else {
            LFS(0, F_0_E348);
            STFS(R(3) + 4, 0);
        }
        LFS(0, R(3) + 4);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(3) + 4, 0);
    }
    LFS(0, R(3) + 0);
    LFS(1, R(3) + 4);
    FS(2, F(0) * F(0));
    LFS(0, F_1);
    FS(1, F(1) * F(1));
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        BL(0x801ECA94u, hle_fn_802E8868);
        F(2) = frsp(F(1));
        LFS(1, R(31) + 0);
        LFS(0, R(31) + 4);
        FS(1, F(1) / F(2));
        STFS(R(31) + 0, 1);
        FS(0, F(0) / F(2));
        STFS(R(31) + 4, 0);
    }
}

/* 0x801ECAD0 fn_801ECAD0 - called by: fn_801ED3C0 */
static void kpad_ecad0(GM_CTX) {
    I2_FN(0x801ECAD0u);
    R(5) = 0x43300000u;
    NV_R(31, FN_801EC770);
    NV_R(30, R(3) + 96);
    NV_R(29, R(4));
    R(0) = gm_u32(D_8042AAF0);
    gm_set_u32(R(1) + 8, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(1) + 16, R(5));
    if (!CR_BIT(ctx, 2)) NV_R(31, FN_801EC8A0);
    R(6) = gm_u8(R(4) + 40);
    cr_cmp_u(ctx, 0, R(6), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u8(R(4) + 54);
        R(0) = R(5) + 253;
        R(0) = R(0) & 0xFFu;
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 1)) {
            R(0) = gm_u8(R(3) + 1365);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(3) + 1365, R(0));
                LFS(2, F_0_E348);
                R(3) = gm_u32(D_8042AB00);
                R(0) = gm_u32(D_8042AB04);
                LFS(1, F_M1_E350);
                LFS(0, F_1);
                gm_set_u32(R(30) + 0, R(3));
                gm_set_u32(R(30) + 4, R(0));
                STFS(R(30) + 16, 2);
                STFS(R(30) + 8, 2);
                STFS(R(30) + 12, 1);
                STFS(R(30) + 20, 0);
                STFS(R(30) + 24, 2);
            }
            R(4) = gm_u8(R(4) + 48);
            R(12) = R(31);
            R(5) = gm_u8(R(29) + 49);
            R(3) = R(30);
            R(4) = (uint32_t)(int8_t)R(4);
            R(6) = gm_u32(D_8042986C);
            R(5) = (uint32_t)(int8_t)R(5);
            R(7) = gm_u32(D_80429870);
            ctx->ctr = R(12);
            { ctx->lr = 0x801ECBA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    cr_cmp_u(ctx, 0, R(6), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u8(R(4) + 54);
        R(0) = R(5) + 250;
        R(0) = R(0) & 0xFFu;
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 1)) {
            R(0) = gm_u8(R(3) + 1365);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(7) = 0;
                gm_set_u8(R(3) + 1365, R(7));
                LFS(0, F_0_E348);
                R(5) = gm_u32(D_8042AB00);
                R(0) = gm_u32(D_8042AB04);
                gm_set_u32(R(30) + 16, R(0));
                R(0) = gm_u16(R(3) + 1284);
                gm_set_u32(R(30) + 12, R(5));
                R(6) = gm_u32(D_8042AB00);
                R(5) = gm_u32(D_8042AB04);
                gm_set_u32(R(30) + 24, R(5));
                gm_set_u32(R(30) + 20, R(6));
                STFS(R(30) + 32, 0);
                STFS(R(30) + 28, 0);
                gm_set_u32(R(30) + 8, R(7));
                gm_set_u32(R(30) + 4, R(7));
                gm_set_u32(R(30) + 0, R(7));
                gm_set_u16(R(3) + 1288, R(7));
                gm_set_u16(R(3) + 1290, R(0));
            }
            R(12) = R(31);
            R(3) = R(30) + 12;
            R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 44);
            R(5) = (uint32_t)(int16_t)gm_u16(R(29) + 46);
            R(6) = gm_u32(D_80429874);
            R(7) = gm_u32(D_80429878);
            ctx->ctr = R(12);
            { ctx->lr = 0x801ECC3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = R(31);
            R(3) = R(30) + 20;
            R(4) = (uint32_t)(int16_t)gm_u16(R(29) + 48);
            R(5) = (uint32_t)(int16_t)gm_u16(R(29) + 50);
            R(6) = gm_u32(D_80429874);
            R(7) = gm_u32(D_80429878);
            ctx->ctr = R(12);
            { ctx->lr = 0x801ECC5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u32(D_8042987C);
            R(3) = gm_u8(R(29) + 52);
            R(0) = gm_u32(D_80429880);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(4));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(3) - R(4);
                    R(0) = R(0) - R(4);
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(R(1) + 12, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 20, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(0, F(0) - F(2));
                    FS(0, F(1) / F(0));
                    STFS(R(30) + 28, 0);
                } else {
                    LFS(0, F_1);
                    STFS(R(30) + 28, 0);
                }
            } else {
                LFS(0, F_0_E348);
                STFS(R(30) + 28, 0);
            }
            R(4) = gm_u32(D_8042987C);
            R(3) = gm_u8(R(29) + 53);
            R(0) = gm_u32(D_80429880);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(4));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(3) - R(4);
                    R(0) = R(0) - R(4);
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(R(1) + 12, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 20, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(0, F(0) - F(2));
                    FS(0, F(1) / F(0));
                    STFS(R(30) + 32, 0);
                } else {
                    LFS(0, F_1);
                    STFS(R(30) + 32, 0);
                }
            } else {
                LFS(0, F_0_E348);
                STFS(R(30) + 32, 0);
            }
            return;
        }
    }
    cr_cmp_u(ctx, 0, R(6), 0x11u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 54);
        cr_cmp_u(ctx, 0, R(0), 0xBu);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 1365);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(7) = 0;
                gm_set_u8(R(3) + 1365, R(7));
                LFS(0, F_0_E348);
                R(5) = gm_u32(D_8042AB00);
                R(0) = gm_u32(D_8042AB04);
                gm_set_u32(R(30) + 16, R(0));
                R(0) = gm_u16(R(3) + 1284);
                gm_set_u32(R(30) + 12, R(5));
                R(6) = gm_u32(D_8042AB00);
                R(5) = gm_u32(D_8042AB04);
                gm_set_u32(R(30) + 24, R(5));
                gm_set_u32(R(30) + 20, R(6));
                STFS(R(30) + 32, 0);
                STFS(R(30) + 28, 0);
                gm_set_u32(R(30) + 8, R(7));
                gm_set_u32(R(30) + 4, R(7));
                gm_set_u32(R(30) + 0, R(7));
                gm_set_u16(R(3) + 1288, R(7));
                gm_set_u16(R(3) + 1290, R(0));
            }
            R(12) = R(31);
            R(3) = R(30) + 12;
            R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 44);
            R(5) = (uint32_t)(int16_t)gm_u16(R(29) + 46);
            R(6) = gm_u32(D_80429874);
            R(7) = gm_u32(D_80429878);
            ctx->ctr = R(12);
            { ctx->lr = 0x801ECDBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u32(D_8042AAF8);
            R(3) = (uint32_t)(int16_t)gm_u16(R(29) + 48);
            R(0) = gm_u32(D_80429890);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(4));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(3) - R(4);
                    R(0) = R(0) - R(4);
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(R(1) + 12, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 20, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(0, F(0) - F(2));
                    FS(0, F(1) / F(0));
                    STFS(R(30) + 20, 0);
                } else {
                    LFS(0, F_1);
                    STFS(R(30) + 20, 0);
                }
            } else {
                LFS(0, F_0_E348);
                STFS(R(30) + 20, 0);
            }
            R(4) = gm_u32(D_8042AAF8);
            R(3) = (uint32_t)(int16_t)gm_u16(R(29) + 50);
            R(0) = gm_u32(D_80429890);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(4));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(3) - R(4);
                    R(0) = R(0) - R(4);
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(R(1) + 12, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 20, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(0, F(0) - F(2));
                    FS(0, F(1) / F(0));
                    STFS(R(30) + 24, 0);
                } else {
                    LFS(0, F_1);
                    STFS(R(30) + 24, 0);
                }
            } else {
                LFS(0, F_0_E348);
                STFS(R(30) + 24, 0);
            }
            R(4) = gm_u32(D_8042AAF4);
            R(3) = gm_u8(R(29) + 52);
            R(0) = gm_u32(D_8042988C);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(4));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(3) - R(4);
                    R(0) = R(0) - R(4);
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(R(1) + 12, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 20, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(0, F(0) - F(2));
                    FS(0, F(1) / F(0));
                    STFS(R(30) + 28, 0);
                } else {
                    LFS(0, F_1);
                    STFS(R(30) + 28, 0);
                }
            } else {
                LFS(0, F_0_E348);
                STFS(R(30) + 28, 0);
            }
            R(4) = gm_u32(D_8042AAF4);
            R(3) = gm_u8(R(29) + 53);
            R(0) = gm_u32(D_8042988C);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(4));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(3) - R(4);
                    R(0) = R(0) - R(4);
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(R(1) + 12, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 20, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(0, F(0) - F(2));
                    FS(0, F(1) / F(0));
                    STFS(R(30) + 32, 0);
                } else {
                    LFS(0, F_1);
                    STFS(R(30) + 32, 0);
                }
            } else {
                LFS(0, F_0_E348);
                STFS(R(30) + 32, 0);
            }
            return;
        }
    }
    cr_cmp_u(ctx, 0, R(6), 0x10u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 54);
        cr_cmp_u(ctx, 0, R(0), 0xAu);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 1365);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(7) = 0;
                gm_set_u8(R(3) + 1365, R(7));
                LFS(0, F_0_E348);
                R(5) = gm_u32(D_8042AB00);
                R(0) = gm_u32(D_8042AB04);
                gm_set_u32(R(30) + 16, R(0));
                R(0) = gm_u16(R(3) + 1284);
                gm_set_u32(R(30) + 12, R(5));
                R(6) = gm_u32(D_8042AB00);
                R(5) = gm_u32(D_8042AB04);
                gm_set_u32(R(30) + 24, R(5));
                gm_set_u32(R(30) + 20, R(6));
                STFS(R(30) + 32, 0);
                STFS(R(30) + 28, 0);
                gm_set_u32(R(30) + 8, R(7));
                gm_set_u32(R(30) + 4, R(7));
                gm_set_u32(R(30) + 0, R(7));
                gm_set_u16(R(3) + 1288, R(7));
                gm_set_u16(R(3) + 1290, R(0));
            }
            LFS(0, F_0_E348);
            STFS(R(30) + 16, 0);
            STFS(R(30) + 12, 0);
            STFS(R(30) + 24, 0);
            STFS(R(30) + 20, 0);
            R(5) = gm_u32(D_8042AAF4);
            R(3) = gm_u8(R(4) + 44);
            R(0) = gm_u32(D_8042988C);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(5));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(3) - R(5);
                    R(0) = R(0) - R(5);
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(R(1) + 12, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 20, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(0, F(0) - F(2));
                    FS(0, F(1) / F(0));
                    STFS(R(30) + 28, 0);
                } else {
                    LFS(0, F_1);
                    STFS(R(30) + 28, 0);
                }
            } else {
                STFS(R(30) + 28, 0);
            }
            R(5) = gm_u32(D_8042AAF4);
            R(3) = gm_u8(R(4) + 45);
            R(0) = gm_u32(D_8042988C);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(5));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(3) - R(5);
                    R(0) = R(0) - R(5);
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(R(1) + 12, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 20, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(0, F(0) - F(2));
                    FS(0, F(1) / F(0));
                    STFS(R(30) + 32, 0);
                } else {
                    LFS(0, F_1);
                    STFS(R(30) + 32, 0);
                }
            } else {
                LFS(0, F_0_E348);
                STFS(R(30) + 32, 0);
            }
            return;
        }
    }
    cr_cmp_u(ctx, 0, R(6), 0x3u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 54);
        cr_cmp_u(ctx, 0, R(0), 0xCu);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 1365);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(3) + 1365, R(0));
                R(7) = 0x803A0000u;
                R(6) = 0x803A0000u;
                { uint32_t ea_ = (uint32_t)(D_0); ctx->f[0].u = ld64(base, ea_); }
                R(5) = D_803A30D8;
                R(3) = D_803A30F8;
                gm_set_u8(D_8042AB12, R(0));
                gm_set_u16(D_8042AB10, R(0));
                gm_set_u8(D_8042AB13, R(0));
                { uint32_t ea_ = (uint32_t)(D_803A30D8); st64(base, ea_, ctx->f[0].u); }
                { uint32_t ea_ = (uint32_t)(D_803A30F8); st64(base, ea_, ctx->f[0].u); }
                { uint32_t ea_ = (uint32_t)(R(5) + 8); st64(base, ea_, ctx->f[0].u); }
                { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
                { uint32_t ea_ = (uint32_t)(R(5) + 16); st64(base, ea_, ctx->f[0].u); }
                { uint32_t ea_ = (uint32_t)(R(3) + 16); st64(base, ea_, ctx->f[0].u); }
                { uint32_t ea_ = (uint32_t)(R(5) + 24); st64(base, ea_, ctx->f[0].u); }
                { uint32_t ea_ = (uint32_t)(R(3) + 24); st64(base, ea_, ctx->f[0].u); }
            }
            R(3) = gm_u8(R(4) + 51);
            BL(0x801ED120u, fn_801DDAB0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(D_8042AB12);
                cr_cmp_u(ctx, 0, R(0), 0x3u);
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u8(R(29) + 50);
                    R(0) = (uint32_t)(int8_t)R(0);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 127);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), -128);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(29);
                            R(4) = R(30) + 8;
                            R(5) = 4;
                            BL(0x801ED180u, fn_801DDAC0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            gm_set_u32(R(30) + 72, R(3));
                            if (!CR_BIT(ctx, 0)) {
                                R(4) = 0x803A0000u;
                                R(0) = gm_u8(D_8042AB13);
                                LFS(1, D_80429898);
                                R(3) = D_803A30F8;
                                { uint32_t ea_ = (uint32_t)(D_803A30F8); ctx->f[0].u = ld64(base, ea_); }
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                LFS(2, F_1);
                                R(6) = R(30) + 16;
                                F(5) = F(1) * F(0);
                                { uint32_t ea_ = (uint32_t)(R(30) + 8); ctx->f[0].u = ld64(base, ea_); }
                                { uint32_t ea_ = (uint32_t)(R(3) + 8); ctx->f[4].u = ld64(base, ea_); }
                                R(7) = R(30) + 24;
                                FS(7, F(2) + F(1));
                                { uint32_t ea_ = (uint32_t)(R(3) + 16); ctx->f[3].u = ld64(base, ea_); }
                                F(5) = F(5) + F(0);
                                { uint32_t ea_ = (uint32_t)(R(3) + 24); ctx->f[2].u = ld64(base, ea_); }
                                F(6) = F(1) * F(4);
                                R(8) = R(30) + 32;
                                F(4) = F(5) / F(7);
                                { uint32_t ea_ = (uint32_t)(D_803A30F8); st64(base, ea_, ctx->f[4].u); }
                                F(4) = F(1) * F(3);
                                { uint32_t ea_ = (uint32_t)(R(30) + 16); ctx->f[5].u = ld64(base, ea_); }
                                F(3) = F(1) * F(2);
                                F(2) = F(6) + F(5);
                                F(2) = F(2) / F(7);
                                { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[2].u); }
                                { uint32_t ea_ = (uint32_t)(R(30) + 24); ctx->f[2].u = ld64(base, ea_); }
                                F(2) = F(4) + F(2);
                                F(2) = F(2) / F(7);
                                { uint32_t ea_ = (uint32_t)(R(3) + 16); st64(base, ea_, ctx->f[2].u); }
                                { uint32_t ea_ = (uint32_t)(R(30) + 32); ctx->f[2].u = ld64(base, ea_); }
                                F(2) = F(3) + F(2);
                                F(2) = F(2) / F(7);
                                { uint32_t ea_ = (uint32_t)(R(3) + 24); st64(base, ea_, ctx->f[2].u); }
                                if (!CR_BIT(ctx, 2)) {
                                    R(5) = gm_u16(D_8042AB10);
                                    R(4) = 0x803A0000u;
                                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[11].u = ld64(base, ea_); }
                                    R(3) = D_803A30D8;
                                    R(5) = R(5) + 1;
                                    { uint32_t ea_ = (uint32_t)(D_803A30D8); ctx->f[4].u = ld64(base, ea_); }
                                    R(9) = R(5) & 0xFFFFu;
                                    gm_set_u32(R(1) + 20, R(9));
                                    R(0) = R(9) - 1;
                                    { uint32_t ea_ = (uint32_t)(D_U2F_E390); ctx->f[10].u = ld64(base, ea_); }
                                    R(0) = R(0) ^ 0x80000000u;
                                    gm_set_u32(R(1) + 12, R(0));
                                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[2].u = ld64(base, ea_); }
                                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[3].u = ld64(base, ea_); }
                                    F(6) = F(2) - F(10);
                                    gm_set_u32(R(1) + 20, R(9));
                                    F(5) = F(3) - F(11);
                                    { uint32_t ea_ = (uint32_t)(R(3) + 8); ctx->f[3].u = ld64(base, ea_); }
                                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[2].u = ld64(base, ea_); }
                                    gm_set_u32(R(1) + 12, R(0));
                                    F(8) = F(5) * F(4);
                                    { uint32_t ea_ = (uint32_t)(R(3) + 16); ctx->f[5].u = ld64(base, ea_); }
                                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[4].u = ld64(base, ea_); }
                                    F(7) = F(2) - F(10);
                                    gm_set_u16(D_8042AB10, R(5));
                                    F(2) = F(4) - F(11);
                                    F(9) = F(8) + F(0);
                                    gm_set_u32(R(1) + 20, R(9));
                                    F(8) = F(2) * F(3);
                                    { uint32_t ea_ = (uint32_t)(R(3) + 24); ctx->f[0].u = ld64(base, ea_); }
                                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[4].u = ld64(base, ea_); }
                                    F(9) = F(9) / F(6);
                                    gm_set_u32(R(1) + 12, R(0));
                                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[6].u = ld64(base, ea_); }
                                    gm_set_u32(R(1) + 20, R(9));
                                    gm_set_u32(R(1) + 12, R(0));
                                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[2].u = ld64(base, ea_); }
                                    F(6) = F(6) - F(11);
                                    { uint32_t ea_ = (uint32_t)(D_803A30D8); st64(base, ea_, ctx->f[9].u); }
                                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[3].u = ld64(base, ea_); }
                                    F(4) = F(4) - F(10);
                                    F(2) = F(2) - F(10);
                                    F(5) = F(6) * F(5);
                                    { uint32_t ea_ = (uint32_t)(R(6) + 0); ctx->f[6].u = ld64(base, ea_); }
                                    F(3) = F(3) - F(11);
                                    gm_set_u32(R(1) + 12, R(9));
                                    F(6) = F(8) + F(6);
                                    F(3) = F(3) * F(0);
                                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                                    F(6) = F(6) / F(7);
                                    { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[6].u); }
                                    FS(0, F(0) - F(10));
                                    cr_fcmp(ctx, 0, F(0), F(1));
                                    { uint32_t ea_ = (uint32_t)(R(7) + 0); ctx->f[0].u = ld64(base, ea_); }
                                    F(0) = F(5) + F(0);
                                    F(4) = F(0) / F(4);
                                    { uint32_t ea_ = (uint32_t)(R(3) + 16); st64(base, ea_, ctx->f[4].u); }
                                    { uint32_t ea_ = (uint32_t)(R(8) + 0); ctx->f[0].u = ld64(base, ea_); }
                                    F(0) = F(3) + F(0);
                                    F(1) = F(0) / F(2);
                                    { uint32_t ea_ = (uint32_t)(R(3) + 24); st64(base, ea_, ctx->f[1].u); }
                                    if (CR_BIT(ctx, 2)) {
                                        F(0) = F(9) + F(6);
                                        R(0) = 0;
                                        gm_set_u8(D_8042AB13, R(0));
                                        R(4) = R(29);
                                        R(3) = D_8042AB08;
                                        F(0) = F(4) + F(0);
                                        F(1) = F(1) + F(0);
                                        BL(0x801ED330u, fn_801DDB20);
                                        gm_set_u32(R(30) + 72, R(3));
                                        { uint32_t ea_ = (uint32_t)(D_M0_5); ctx->f[0].u = ld64(base, ea_); }
                                        { uint32_t ea_ = (uint32_t)(D_8042AB08); ctx->f[1].u = ld64(base, ea_); }
                                        cr_fcmp(ctx, 0, F(1), F(0));
                                        if (CR_BIT(ctx, 0)) {
                                            R(0) = 0 - 4;
                                            gm_set_u32(R(30) + 72, R(0));
                                        }
                                    }
                                }
                            }
                            { uint32_t ea_ = (uint32_t)(D_803A30F8); ctx->f[0].u = ld64(base, ea_); }
                            R(3) = D_803A30F8;
                            { uint32_t ea_ = (uint32_t)(R(30) + 40); st64(base, ea_, ctx->f[0].u); }
                            { uint32_t ea_ = (uint32_t)(D_803A30F8_8); ctx->f[0].u = ld64(base, ea_); }
                            { uint32_t ea_ = (uint32_t)(R(30) + 48); st64(base, ea_, ctx->f[0].u); }
                            { uint32_t ea_ = (uint32_t)(D_803A30F8_10); ctx->f[0].u = ld64(base, ea_); }
                            { uint32_t ea_ = (uint32_t)(R(30) + 56); st64(base, ea_, ctx->f[0].u); }
                            { uint32_t ea_ = (uint32_t)(D_803A30F8_18); ctx->f[0].u = ld64(base, ea_); }
                            { uint32_t ea_ = (uint32_t)(R(30) + 64); st64(base, ea_, ctx->f[0].u); }
                            { uint32_t ea_ = (uint32_t)(D_8042AB08); ctx->f[0].u = ld64(base, ea_); }
                            { uint32_t ea_ = (uint32_t)(R(30) + 0); st64(base, ea_, ctx->f[0].u); }
                            R(0) = gm_u8(D_8042AB13);
                            gm_set_u32(R(30) + 76, R(0));
                            return;
                        }
                    }
                    R(0) = 0 - 3;
                    gm_set_u32(R(30) + 72, R(0));
                } else {
                    R(0) = 0 - 2;
                    gm_set_u32(R(30) + 72, R(0));
                }
            } else {
                R(0) = 0 - 1;
                gm_set_u32(R(30) + 72, R(0));
            }
        }
    }
}

/* 0x801ED3A0 fn_801ED3A0 - called by: fn_802D71F0, gm_egg_core.c */
static void kpad_ed3a0(GM_CTX) {
    R(6) = 0;
    R(7) = 0;
    hle_fn_801ED3C0(ctx, base);
}

/* 0x801ED3B0 fn_801ED3B0 - called by: fn_802BCDE0, gm_egg_core.c */
static void kpad_ed3b0(GM_CTX) {
    R(7) = 1;
    hle_fn_801ED3C0(ctx, base);
}

/* 0x801ED3C0 fn_801ED3C0 - called by: fn_801ED3A0, fn_801ED3B0, rt_wiimote.c */
static void kpad_ed3c0(GM_CTX) {
    I2_FN(0x801ED3C0u);
    R(0) = gm_u8(D_8042AAFC);
    R(9) = (int32_t)R(3) * 1400;
    NV_R(25, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(8) = D_803A1AC8;
    NV_R(29, R(4));
    NV_R(24, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    NV_R(26, R(8) + R(9));
    NV_R(23, 0);
    NV_R(22, 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x801ED418u, hle_fn_801DFB30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
        if (CR_BIT(ctx, 2)) {
            BL(0x801ED42Cu, OSDisableInterrupts_801B1140);
            R(0) = gm_u8(R(26) + 1279);
            NV_R(21, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                NV_R(20, 1);
                gm_set_u8(R(26) + 1279, R(20));
                R(3) = R(25);
                R(4) = 0;
                BL(0x801ED45Cu, hle_WPADProbe);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(21);
                    BL(0x801ED4ECu, hle_OSRestoreInterrupts);
                    R(0) = gm_u8(R(26) + 1364);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = 0 - 4;
                        gm_set_u8(R(26) + 93, R(0));
                        R(3) = R(26);
                        BL(0x801ED508u, hle_fn_801EA9C0);
                    }
                    R(0) = 22;
                    R(5) = R(1) + 4;
                    R(4) = R(29) - 4;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(3) = gm_u32(R(4) + 4);
                        { uint32_t ea_ = R(4) + 8; R(0) = ld32(base, ea_); R(4) = ea_; }
                        gm_set_u32(R(5) + 4, R(3));
                        { uint32_t ea_ = R(5) + 8; st32(base, ea_, R(0)); R(5) = ea_; }
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                    R(0) = gm_u8(R(26) + 315);
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (CR_BIT(ctx, 1)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                            if (!CR_BIT(ctx, 2)) {
                                BL(0x801ED54Cu, OSDisableInterrupts_801B1140);
                                R(6) = gm_u8(R(26) + 315);
                                cr_cmp_u(ctx, 0, R(6), R(24));
                                if (CR_BIT(ctx, 1)) R(6) = R(24);
                                R(4) = gm_u8(R(26) + 314);
                                R(5) = R(6);
                                R(0) = 0;
                                R(7) = 0;
                                { uint32_t a_ = R(4); R(4) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(4) < a_; }
                                CR0(ctx, R(4));
                                if (CR_BIT(ctx, 0)) {
                                    R(8) = gm_u32(R(26) + 1216);
                                    R(4) = R(4) + R(8);
                                    R(4) = R(4) + 16;
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 16);
                                if (CR_BIT(ctx, 0)) {
                                    R(8) = (int32_t)R(4) * 56;
                                    R(8) = R(26) + R(8);
                                    R(12) = R(8) + 316;
                                } else {
                                    R(8) = R(4) - 16;
                                    R(9) = gm_u32(R(26) + 1212);
                                    R(8) = (int32_t)R(8) * 56;
                                    R(12) = R(9) + R(8);
                                }
                                R(11) = 0 - 7;
                                R(10) = 0 - 4;
                                for (;;) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(8) = gm_u8(R(12) + 41);
                                        R(8) = (uint32_t)(int8_t)R(8);
                                        cr_cmp_s(ctx, 0, (int32_t)R(8), -7);
                                        if (CR_BIT(ctx, 2)) R(0) = 1;
                                    } else {
                                        R(8) = gm_u8(R(12) + 41);
                                        R(8) = (uint32_t)(int8_t)R(8);
                                        CR0(ctx, R(8));
                                        if (!CR_BIT(ctx, 2)) {
                                            cr_cmp_s(ctx, 0, (int32_t)R(8), -2);
                                            if (CR_BIT(ctx, 2)) R(0) = 0;
                                        } else {
                                            gm_set_u8(R(12) + 41, R(11));
                                            R(0) = 0;
                                        }
                                    }
                                    R(9) = gm_u8(R(26) + 92);
                                    R(8) = gm_u8(R(12) + 40);
                                    cr_cmp_u(ctx, 0, R(9), R(8));
                                    if (!CR_BIT(ctx, 2)) R(7) = 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                                    if (!CR_BIT(ctx, 2)) gm_set_u8(R(12) + 41, R(10));
                                    { uint32_t a_ = R(4); R(4) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(4) < a_; }
                                    CR0(ctx, R(4));
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = gm_u32(R(26) + 1216);
                                        R(4) = R(4) + R(8);
                                        R(4) = R(4) + 16;
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(4), 16);
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = (int32_t)R(4) * 56;
                                        R(8) = R(26) + R(8);
                                        R(12) = R(8) + 316;
                                    } else {
                                        R(8) = R(4) - 16;
                                        R(9) = gm_u32(R(26) + 1212);
                                        R(8) = (int32_t)R(8) * 56;
                                        R(12) = R(9) + R(8);
                                    }
                                    { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
                                    CR0(ctx, R(5));
                                    if (!CR_BIT(ctx, 1)) break;
                                    GM_LOOP();
                                }
                                cr_cmp_u(ctx, 0, R(6), 0x1u);
                                NV_R(22, 1);
                                gm_set_u8(R(26) + 315, R(22));
                                if (CR_BIT(ctx, 1)) NV_R(22, R(6) - 1);
                                R(0) = gm_u8(R(26) + 314);
                                R(6) = (int32_t)R(22) * 176;
                                R(4) = R(22);
                                R(5) = R(0) - R(22);
                                { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
                                CR0(ctx, R(5));
                                R(6) = R(29) + R(6);
                                if (CR_BIT(ctx, 0)) {
                                    R(0) = gm_u32(R(26) + 1216);
                                    R(5) = R(5) + R(0);
                                    R(5) = R(5) + 16;
                                    R(0) = R(0) | 0x0u;
                                }
                                for (;;) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(5), 16);
                                    if (CR_BIT(ctx, 0)) {
                                        R(0) = (int32_t)R(5) * 56;
                                        R(7) = R(26) + R(0);
                                        R(8) = R(7) + 316;
                                    } else {
                                        R(0) = R(5) - 16;
                                        R(7) = gm_u32(R(26) + 1212);
                                        R(0) = (int32_t)R(0) * 56;
                                        R(8) = R(7) + R(0);
                                    }
                                    R(0) = gm_u32(R(8) + 4);
                                    R(5) = R(5) + 1;
                                    R(7) = gm_u32(R(8) + 0);
                                    gm_set_u32(R(6) - 176, R(7));
                                    gm_set_u32(R(6) - 172, R(0));
                                    R(0) = gm_u32(R(8) + 12);
                                    R(7) = gm_u32(R(8) + 8);
                                    gm_set_u32(R(6) - 168, R(7));
                                    gm_set_u32(R(6) - 164, R(0));
                                    R(0) = gm_u32(R(8) + 20);
                                    R(7) = gm_u32(R(8) + 16);
                                    gm_set_u32(R(6) - 160, R(7));
                                    gm_set_u32(R(6) - 156, R(0));
                                    R(0) = gm_u32(R(8) + 28);
                                    R(7) = gm_u32(R(8) + 24);
                                    gm_set_u32(R(6) - 152, R(7));
                                    gm_set_u32(R(6) - 148, R(0));
                                    R(0) = gm_u32(R(8) + 36);
                                    R(7) = gm_u32(R(8) + 32);
                                    gm_set_u32(R(6) - 144, R(7));
                                    gm_set_u32(R(6) - 140, R(0));
                                    R(0) = gm_u32(R(8) + 44);
                                    R(7) = gm_u32(R(8) + 40);
                                    gm_set_u32(R(6) - 136, R(7));
                                    gm_set_u32(R(6) - 132, R(0));
                                    R(0) = gm_u32(R(8) + 52);
                                    R(7) = gm_u32(R(8) + 48);
                                    gm_set_u32(R(6) - 128, R(7));
                                    gm_set_u32(R(6) - 124, R(0));
                                    R(6) = R(6) - 176;
                                    R(7) = gm_u32(R(26) + 1216);
                                    R(0) = R(7) + 16;
                                    cr_cmp_u(ctx, 0, R(5), R(0));
                                    if (!CR_BIT(ctx, 0)) R(5) = 0;
                                    { uint32_t a_ = R(4); R(4) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(4) < a_; }
                                    CR0(ctx, R(4));
                                    if (!CR_BIT(ctx, 1)) break;
                                    GM_LOOP();
                                }
                                BL(0x801ED758u, hle_OSRestoreInterrupts);
                                R(3) = (int32_t)R(22) * 176;
                                R(0) = gm_u8(R(26) + 1375);
                                NV_R(25, R(22));
                                cr_cmp_u(ctx, 0, R(0), 0x1u);
                                NV_R(27, R(29) + R(3));
                                NV_R(24, R(27));
                                if (!CR_BIT(ctx, 2)) {
                                    R(4) = 0x10000u;
                                    R(3) = 1;
                                    R(8) = R(4) - 1;
                                    R(7) = R(8);
                                    R(6) = R(8);
                                    R(0) = R(0) | 0x0u;
                                    for (;;) {
                                        R(4) = gm_u8(R(24) - 136);
                                        NV_R(24, R(24) - 176);
                                        R(0) = gm_u8(R(26) + 92);
                                        cr_cmp_u(ctx, 0, R(0), R(4));
                                        if (!CR_BIT(ctx, 2)) {
                                            gm_set_u8(R(26) + 92, R(4));
                                            gm_set_u8(R(26) + 1365, R(3));
                                        }
                                        R(0) = gm_u8(R(24) + 41);
                                        R(4) = gm_u8(R(24) + 40);
                                        R(0) = (uint32_t)(int8_t)R(0);
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) {
                                            cr_cmp_u(ctx, 0, R(4), 0x1u);
                                            if (!CR_BIT(ctx, 2)) {
                                                cr_cmp_u(ctx, 0, R(4), 0x2u);
                                                if (CR_BIT(ctx, 2)) {
                                                    R(8) = gm_u16(R(24) + 42);
                                                    R(7) = 0;
                                                } else {
                                                    R(0) = R(4) - 16;
                                                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                                                    if (CR_BIT(ctx, 1)) {
                                                        R(8) = 0;
                                                        R(7) = 0;
                                                    } else {
                                                        R(8) = gm_u16(R(24) + 42);
                                                        R(7) = 0;
                                                    }
                                                }
                                            } else {
                                                R(7) = gm_u16(R(24) + 0);
                                                R(8) = 0;
                                            }
                                            R(0) = gm_u16(R(24) + 0);
                                            R(6) = R(0) & 0x9F1Fu;
                                            CR0(ctx, R(6));
                                        } else {
                                            cr_cmp_s(ctx, 0, (int32_t)R(0), -7);
                                            if (CR_BIT(ctx, 2)) {
                                                R(0) = gm_u16(R(24) + 0);
                                                R(6) = R(0) & 0x9F1Fu;
                                                CR0(ctx, R(6));
                                            } else {
                                                cr_cmp_s(ctx, 0, (int32_t)R(0), -2);
                                                if (CR_BIT(ctx, 2)) {
                                                    R(0) = gm_u16(R(24) + 0);
                                                    R(6) = R(0) & 0x9F1Fu;
                                                    CR0(ctx, R(6));
                                                }
                                            }
                                        }
                                        { uint32_t a_ = R(25); R(25) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(25) < a_; }
                                        CR0(ctx, R(25));
                                        if (!CR_BIT(ctx, 1)) break;
                                        GM_LOOP();
                                    }
                                    cr_cmp_u(ctx, 0, R(6), 0xFFFFu);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(26) + 0);
                                        R(6) = R(0) & 0x9F1Fu;
                                        CR0(ctx, R(6));
                                    }
                                    cr_cmp_u(ctx, 0, R(7), 0xFFFFu);
                                    if (CR_BIT(ctx, 2)) R(7) = gm_u32(R(26) + 0);
                                    cr_cmp_u(ctx, 0, R(8), 0xFFFFu);
                                    if (CR_BIT(ctx, 2)) R(8) = gm_u32(R(26) + 96);
                                    R(3) = R(26);
                                    R(5) = R(22);
                                    BL(0x801ED9B8u, hle_fn_801EAD30);
                                    NV_R(20, R(22));
                                    NV_R(25, 0);
                                    NV_R(24, 22);
                                    for (;;) {
                                        R(0) = gm_u8(R(27) - 135);
                                        NV_R(27, R(27) - 176);
                                        gm_set_u8(R(26) + 93, R(0));
                                        R(0) = (uint32_t)(int8_t)R(0);
                                        CR0(ctx, R(0));
                                        R(3) = gm_u8(R(27) + 54);
                                        gm_set_u8(R(26) + 95, R(3));
                                        int go1 = 0;
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = R(26);
                                            R(4) = R(27);
                                            BL(0x801ED9F8u, hle_fn_801ECAD0);
                                            go1 = 1;
                                        } else {
                                            cr_cmp_s(ctx, 0, (int32_t)R(0), -7);
                                            if (CR_BIT(ctx, 2)) {
                                                go1 = 1;
                                            } else {
                                                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                                                if (CR_BIT(ctx, 2)) gm_set_u8(R(26) + 94, R(25));
                                            }
                                        }
                                        if (go1) {
                                            R(3) = R(26);
                                            R(4) = R(27);
                                            BL(0x801EDA04u, hle_fn_801EB160);
                                            R(3) = R(26);
                                            R(4) = R(27);
                                            BL(0x801EDA10u, hle_fn_801EC2F0);
                                        }
                                        R(5) = R(27) - 4;
                                        R(4) = R(26) - 4;
                                        ctx->ctr = R(24);
                                        R(0) = R(0) | 0x0u;
                                        for (;;) {
                                            R(3) = gm_u32(R(4) + 4);
                                            { uint32_t ea_ = R(4) + 8; R(0) = ld32(base, ea_); R(4) = ea_; }
                                            gm_set_u32(R(5) + 4, R(3));
                                            { uint32_t ea_ = R(5) + 8; st32(base, ea_, R(0)); R(5) = ea_; }
                                            ctx->ctr--;
                                            if (ctx->ctr == 0) break;
                                            GM_LOOP();
                                        }
                                        { uint32_t a_ = R(20); R(20) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(20) < a_; }
                                        CR0(ctx, R(20));
                                        if (!CR_BIT(ctx, 1)) break;
                                        GM_LOOP();
                                    }
                                } else {
                                    NV_R(27, 1);
                                    NV_R(28, 0x10000u);
                                    NV_R(20, 0);
                                    NV_R(21, 22);
                                    for (;;) {
                                        R(3) = gm_u8(R(24) - 136);
                                        NV_R(24, R(24) - 176);
                                        R(0) = gm_u8(R(26) + 92);
                                        cr_cmp_u(ctx, 0, R(0), R(3));
                                        if (!CR_BIT(ctx, 2)) {
                                            gm_set_u8(R(26) + 92, R(3));
                                            gm_set_u8(R(26) + 1365, R(27));
                                        }
                                        R(0) = gm_u8(R(24) + 41);
                                        R(8) = R(28) - 1;
                                        gm_set_u8(R(26) + 93, R(0));
                                        R(7) = R(8);
                                        R(0) = (uint32_t)(int8_t)R(0);
                                        CR0(ctx, R(0));
                                        R(6) = R(8);
                                        R(3) = gm_u8(R(24) + 54);
                                        gm_set_u8(R(26) + 95, R(3));
                                        R(4) = gm_u8(R(26) + 92);
                                        if (CR_BIT(ctx, 2)) {
                                            cr_cmp_u(ctx, 0, R(4), 0x1u);
                                            if (!CR_BIT(ctx, 2)) {
                                                cr_cmp_u(ctx, 0, R(4), 0x2u);
                                                if (CR_BIT(ctx, 2)) {
                                                    R(8) = gm_u16(R(24) + 42);
                                                    R(7) = 0;
                                                } else {
                                                    R(0) = R(4) - 16;
                                                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                                                    if (CR_BIT(ctx, 1)) {
                                                        R(8) = 0;
                                                        R(7) = 0;
                                                    } else {
                                                        R(8) = gm_u16(R(24) + 42);
                                                        R(7) = 0;
                                                    }
                                                }
                                            } else {
                                                R(7) = gm_u16(R(24) + 0);
                                                R(8) = 0;
                                            }
                                            R(0) = gm_u16(R(24) + 0);
                                            R(6) = R(0) & 0x9F1Fu;
                                            CR0(ctx, R(6));
                                        } else {
                                            cr_cmp_s(ctx, 0, (int32_t)R(0), -7);
                                            if (CR_BIT(ctx, 2)) {
                                                R(8) = 0;
                                                R(7) = 0;
                                                R(0) = gm_u16(R(24) + 0);
                                                R(6) = R(0) & 0x9F1Fu;
                                                CR0(ctx, R(6));
                                            } else {
                                                cr_cmp_s(ctx, 0, (int32_t)R(0), -2);
                                                if (CR_BIT(ctx, 2)) {
                                                    R(0) = gm_u16(R(24) + 0);
                                                    R(6) = R(0) & 0x9F1Fu;
                                                    CR0(ctx, R(6));
                                                }
                                            }
                                        }
                                        cr_cmp_u(ctx, 0, R(6), 0xFFFFu);
                                        if (CR_BIT(ctx, 2)) {
                                            R(0) = gm_u32(R(26) + 0);
                                            R(6) = R(0) & 0x9F1Fu;
                                            CR0(ctx, R(6));
                                        }
                                        cr_cmp_u(ctx, 0, R(7), 0xFFFFu);
                                        if (CR_BIT(ctx, 2)) R(7) = gm_u32(R(26) + 0);
                                        cr_cmp_u(ctx, 0, R(8), 0xFFFFu);
                                        if (CR_BIT(ctx, 2)) R(8) = gm_u32(R(26) + 96);
                                        R(3) = R(26);
                                        R(5) = 1;
                                        BL(0x801ED868u, hle_fn_801EAD30);
                                        R(0) = gm_u8(R(24) + 41);
                                        R(0) = (uint32_t)(int8_t)R(0);
                                        CR0(ctx, R(0));
                                        int go2 = 0;
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = R(26);
                                            R(4) = R(24);
                                            BL(0x801ED88Cu, hle_fn_801ECAD0);
                                            go2 = 1;
                                        } else {
                                            cr_cmp_s(ctx, 0, (int32_t)R(0), -7);
                                            if (CR_BIT(ctx, 2)) {
                                                go2 = 1;
                                            } else {
                                                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                                                if (CR_BIT(ctx, 2)) gm_set_u8(R(26) + 94, R(20));
                                            }
                                        }
                                        if (go2) {
                                            R(3) = R(26);
                                            R(4) = R(24);
                                            BL(0x801ED898u, hle_fn_801EB160);
                                            R(3) = R(26);
                                            R(4) = R(24);
                                            BL(0x801ED8A4u, hle_fn_801EC2F0);
                                        }
                                        R(5) = R(24) - 4;
                                        R(4) = R(26) - 4;
                                        ctx->ctr = R(21);
                                        for (;;) {
                                            R(3) = gm_u32(R(4) + 4);
                                            { uint32_t ea_ = R(4) + 8; R(0) = ld32(base, ea_); R(4) = ea_; }
                                            gm_set_u32(R(5) + 4, R(3));
                                            { uint32_t ea_ = R(5) + 8; st32(base, ea_, R(0)); R(5) = ea_; }
                                            ctx->ctr--;
                                            if (ctx->ctr == 0) break;
                                            GM_LOOP();
                                        }
                                        { uint32_t a_ = R(25); R(25) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(25) < a_; }
                                        CR0(ctx, R(25));
                                        if (!CR_BIT(ctx, 1)) break;
                                        GM_LOOP();
                                    }
                                }
                            }
                        }
                    }
                    R(0) = 0;
                    gm_set_u8(R(26) + 1279, R(0));
                } else {
                    R(3) = R(26);
                    BL(0x801ED46Cu, hle_fn_801EA9C0);
                    R(0) = gm_u32(R(26) + 1292);
                    cr_cmp_s(ctx, 1, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 6)) {
                        R(0) = gm_u8(R(26) + 1370);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(26) + 1371);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (CR_BIT(ctx, 2)) {
                                if (!CR_BIT(ctx, 6)) {
                                    if (CR_BIT(ctx, 2)) {
                                        gm_set_u8(R(26) + 1371, R(20));
                                        R(3) = R(25);
                                        R(4) = 1;
                                        R(12) = gm_u32(R(26) + 1292);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x801ED4B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(0) = 0;
                                        gm_set_u8(R(26) + 1370, R(0));
                                    }
                                }
                                R(3) = R(25);
                                BL(0x801ED4C0u, hle_fn_801E38D0);
                                gm_set_u8(R(26) + 1367, R(3));
                                R(0) = 0;
                                gm_set_u8(R(26) + 1368, R(0));
                            }
                        }
                    }
                    R(0) = 0;
                    gm_set_u8(R(26) + 1279, R(0));
                    R(3) = R(21);
                    BL(0x801ED4DCu, hle_OSRestoreInterrupts);
                    NV_R(23, 0 - 2);
                }
            } else {
                BL(0x801ED440u, hle_OSRestoreInterrupts);
                NV_R(23, 0 - 4);
            }
        } else {
            NV_R(23, 0 - 3);
        }
    } else {
        NV_R(23, 0 - 5);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(22), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(23), -2);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 253;
                    R(3) = 0;
                    R(0) = 0 - 1;
                    gm_set_u8(R(29) + 92, R(4));
                    gm_set_u8(R(29) + 95, R(3));
                    gm_set_u8(R(29) + 93, R(0));
                }
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 22;
                R(5) = R(29) - 4;
                R(4) = R(1) + 4;
                ctx->ctr = R(0);
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(3) = gm_u32(R(4) + 4);
                    { uint32_t ea_ = R(4) + 8; R(0) = ld32(base, ea_); R(4) = ea_; }
                    gm_set_u32(R(5) + 4, R(3));
                    { uint32_t ea_ = R(5) + 8; st32(base, ea_, R(0)); R(5) = ea_; }
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
            NV_R(23, 0 - 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) gm_set_u32(R(30) + 0, R(23));
    R(11) = R(1) + 240;
    R(3) = R(22);
}

/* 0x801EDAF0 fn_801EDAF0 - called by: fn_802BD4A0, gm_nw4r_g3d.c */
static void kpad_edaf0(GM_CTX) {
    I2_FN(0x801EDAF0u);
    R(0) = gm_u8(D_8042AAFC);
    NV_R(15, R(3));
    NV_R(16, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(20, D_803A1AC8);
    if (CR_BIT(ctx, 2)) {
        BL(0x801EDB4Cu, fn_801DFA50);
        R(3) = D_803A1AC8;
        R(4) = 0;
        R(5) = 5600;
        BL(0x801EDB5Cu, memset_800046B4);
        BL(0x801EDB60u, hle_fn_801E3890);
        R(3) = R(3) & 0xFFu;
        R(0) = 0x43300000u;
        gm_set_u32(R(1) + 12, R(3));
        NV_R(17, 0);
        { uint32_t ea_ = (uint32_t)(D_U2F_E390); ctx->f[1].u = ld64(base, ea_); }
        R(3) = 0x10000u;
        gm_set_u32(R(1) + 8, R(0));
        NV_R(22, R(17));
        LFS(29, F_1);
        NV_R(26, R(17));
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        NV_R(27, R(17));
        { uint32_t ea_ = (uint32_t)(D_0); ctx->f[30].u = ld64(base, ea_); }
        NV_R(29, R(17));
        FS(0, F(0) - F(1));
        LFS(31, F_0_E348);
        NV_R(19, D_803A1AC8);
        NV_R(18, rotl32(R(16), 30) & 0x3FFFFFFFu);
        NV_R(23, D_803A30D8);
        NV_R(24, D_803A30F8);
        FS(0, F(29) + F(0));
        NV_R(28, R(3) - 25536);
        NV_R(31, 0);
        NV_R(30, 0 - 1);
        STFS(D_80429850, 0);
        NV_R(14, 0x801F0000u);
        NV_R(25, 1);
        NV_R(21, 0x801F0000u);
        for (;;) {
            R(3) = R(17);
            R(4) = FN_801EDF40;
            BL(0x801EDBDCu, hle_fn_801E1060);
            gm_set_u32(R(19) + 1360, R(3));
            R(3) = R(17);
            R(4) = FN_801EE230;
            BL(0x801EDBECu, hle_fn_801E0FD0);
            gm_set_u32(R(19) + 1356, R(3));
            R(3) = R(17);
            gm_set_u8(R(19) + 1367, R(22));
            gm_set_u8(D_8042AB16, R(22));
            gm_set_u8(D_8042AB15, R(22));
            gm_set_u8(D_8042AB14, R(22));
            gm_set_u8(D_8042AB12, R(22));
            gm_set_u16(D_8042AB10, R(22));
            gm_set_u8(D_8042AB13, R(22));
            { uint32_t ea_ = (uint32_t)(D_803A30D8); st64(base, ea_, ctx->f[30].u); }
            { uint32_t ea_ = (uint32_t)(D_803A30F8); st64(base, ea_, ctx->f[30].u); }
            { uint32_t ea_ = (uint32_t)(R(23) + 8); st64(base, ea_, ctx->f[30].u); }
            { uint32_t ea_ = (uint32_t)(R(24) + 8); st64(base, ea_, ctx->f[30].u); }
            { uint32_t ea_ = (uint32_t)(R(23) + 16); st64(base, ea_, ctx->f[30].u); }
            { uint32_t ea_ = (uint32_t)(R(24) + 16); st64(base, ea_, ctx->f[30].u); }
            { uint32_t ea_ = (uint32_t)(R(23) + 24); st64(base, ea_, ctx->f[30].u); }
            { uint32_t ea_ = (uint32_t)(R(24) + 24); st64(base, ea_, ctx->f[30].u); }
            gm_set_u8(R(19) + 1366, R(25));
            BL(0x801EDC38u, hle_fn_801E3920);
            gm_set_u8(R(19) + 1369, R(3));
            R(0) = 253;
            LFS(27, F_1);
            gm_set_u8(R(19) + 92, R(0));
            LFS(28, F_0_75);
            FS(1, F(27) * F(27));
            gm_set_u8(R(19) + 95, R(26));
            LFS(2, D_80429824);
            FS(0, F(28) * F(28));
            STFS(R(19) + 208, 2);
            R(0) = gm_u32(D_80429828);
            gm_set_u32(R(19) + 212, R(0));
            FS(1, F(1) + F(0));
            R(0) = gm_u32(D_8042982C);
            gm_set_u32(R(19) + 216, R(0));
            R(0) = gm_u32(D_80429830);
            gm_set_u32(R(19) + 220, R(0));
            R(0) = gm_u32(D_80429834);
            gm_set_u32(R(19) + 224, R(0));
            R(0) = gm_u32(D_8042AAE8);
            gm_set_u32(R(19) + 228, R(0));
            R(0) = gm_u32(D_8042AAEC);
            gm_set_u32(R(19) + 232, R(0));
            BL(0x801EDC98u, hle_fn_802E8868);
            LFS(0, R(19) + 228);
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(0), F(31));
            if (!CR_BIT(ctx, 0)) {
                FS(27, F(27) - F(0));
            } else {
                FS(27, F(27) + F(0));
            }
            LFS(0, R(19) + 232);
            cr_fcmp(ctx, 0, F(0), F(31));
            if (!CR_BIT(ctx, 0)) {
                FS(28, F(28) - F(0));
            } else {
                FS(28, F(28) + F(0));
            }
            cr_fcmp(ctx, 0, F(27), F(28));
            if (!CR_BIT(ctx, 0)) FMR(27, 28);
            FS(0, F(1) / F(27));
            cr_cmp_s(ctx, 0, (int32_t)R(16), 0);
            STFS(R(19) + 236, 0);
            STFS(R(19) + 200, 31);
            STFS(R(19) + 192, 31);
            STFS(R(19) + 184, 31);
            STFS(R(19) + 176, 31);
            STFS(R(19) + 204, 29);
            STFS(R(19) + 196, 29);
            STFS(R(19) + 188, 29);
            STFS(R(19) + 180, 29);
            gm_set_u32(R(19) + 1388, R(27));
            gm_set_u32(R(19) + 1384, R(27));
            gm_set_u32(R(19) + 1380, R(27));
            gm_set_u32(R(19) + 1376, R(27));
            gm_set_u16(R(19) + 1284, R(28));
            gm_set_u16(R(19) + 1286, R(27));
            gm_set_u16(R(19) + 1280, R(27));
            gm_set_u16(R(19) + 1282, R(28));
            gm_set_u16(R(19) + 1288, R(27));
            gm_set_u16(R(19) + 1290, R(28));
            gm_set_u8(R(19) + 1375, R(27));
            gm_set_u8(R(19) + 1372, R(25));
            gm_set_u8(R(19) + 1373, R(25));
            gm_set_u8(R(19) + 1396, R(25));
            gm_set_u8(R(19) + 1374, R(27));
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(19) + 1216, R(29));
                gm_set_u32(R(19) + 1212, R(29));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
                if (CR_BIT(ctx, 2)) {
                    gm_set_u32(R(19) + 1216, R(29));
                    gm_set_u32(R(19) + 1212, R(29));
                } else {
                    R(0) = (int32_t)R(18) * (int32_t)R(31);
                    gm_set_u32(R(19) + 1216, R(18));
                    R(0) = R(15) + R(0);
                    gm_set_u32(R(19) + 1212, R(0));
                }
            }
            gm_set_u8(R(19) + 357, R(30));
            R(5) = 0;
            R(4) = 0;
            gm_set_u8(R(19) + 413, R(30));
            gm_set_u8(R(19) + 469, R(30));
            gm_set_u8(R(19) + 525, R(30));
            gm_set_u8(R(19) + 581, R(30));
            gm_set_u8(R(19) + 637, R(30));
            gm_set_u8(R(19) + 693, R(30));
            gm_set_u8(R(19) + 749, R(30));
            gm_set_u8(R(19) + 805, R(30));
            gm_set_u8(R(19) + 861, R(30));
            gm_set_u8(R(19) + 917, R(30));
            gm_set_u8(R(19) + 973, R(30));
            gm_set_u8(R(19) + 1029, R(30));
            gm_set_u8(R(19) + 1085, R(30));
            gm_set_u8(R(19) + 1141, R(30));
            gm_set_u8(R(19) + 1197, R(30));
            for (;;) {
                R(0) = gm_u32(R(19) + 1216);
                cr_cmp_u(ctx, 0, R(5), R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(0) = gm_u32(R(19) + 1212);
                R(5) = R(5) + 1;
                R(3) = R(0) + R(4);
                R(4) = R(4) + 56;
                gm_set_u8(R(3) + 41, R(30));
            }
            NV_R(17, R(17) + 1);
            NV_R(31, R(31) + 56);
            cr_cmp_s(ctx, 0, (int32_t)R(17), 4);
            NV_R(19, R(19) + 1400);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = 1;
        BL(0x801EDDF4u, hle_fn_801E5450);
        LFS(28, D_80429838);
        BL(0x801EDDFCu, OSDisableInterrupts_801B1140);
        LFS(0, F_0_383864);
        STFS(D_80429838, 28);
        FS(0, F(28) / F(0));
        STFS(D_8042AB1C, 0);
        STFS(D_8042AB18, 0);
        BL(0x801EDE14u, hle_OSRestoreInterrupts);
        R(3) = D_803A1AC8;
        NV_R(15, 3);
        NV_R(16, R(3) + 4200);
        NV_R(14, 1);
        for (;;) {
            BL(0x801EDE28u, hle_fn_801DFB30);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(15);
                R(4) = 0;
                BL(0x801EDE3Cu, hle_WPADControlMotor);
            }
            { uint32_t a_ = R(15); R(15) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(15) < a_; }
            CR0(ctx, R(15));
            gm_set_u8(R(16) + 1364, R(14));
            NV_R(16, R(16) - 1400);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        LFS(1, F_0_0174533);
        NV_R(14, D_803A30A8);
        LFS(0, D_8042989C);
        LFS(2, F_0_E348);
        LFS(3, F_1);
        FS(1, F(1) * F(0));
        STFS(D_803A30A8, 3);
        STFS(R(14) + 4, 2);
        STFS(R(14) + 8, 2);
        STFS(R(14) + 12, 2);
        STFS(R(14) + 16, 2);
        BL(0x801EDE7Cu, hle_cos);
        F(1) = frsp(F(1));
        LFS(2, F_0_0174533);
        LFS(0, D_8042989C);
        STFS(R(14) + 20, 1);
        FS(1, F(2) * F(0));
        BL(0x801EDE94u, hle_sin);
        ctx->f[3].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(2, F_0_E348);
        LFS(1, F_0_0174533);
        LFS(0, D_8042989C);
        F(3) = frsp(F(3));
        STFS(R(14) + 28, 2);
        FS(1, F(1) * F(0));
        STFS(R(14) + 24, 3);
        STFS(R(14) + 32, 2);
        BL(0x801EDEBCu, hle_sin);
        F(1) = frsp(F(1));
        LFS(2, F_0_0174533);
        LFS(0, D_8042989C);
        STFS(R(14) + 36, 1);
        FS(1, F(2) * F(0));
        BL(0x801EDED4u, hle_cos);
        F(1) = frsp(F(1));
        LFS(0, F_0_E348);
        R(0) = 1;
        STFS(R(14) + 44, 0);
        R(3) = gm_u32(D_80429820);
        STFS(R(14) + 40, 1);
        gm_set_u8(D_8042AAFC, R(0));
        BL(0x801EDEF4u, OSRegisterVersion_801AB1C0);
    }
    R(11) = R(1) + 96;
}

/* 0x801EDF40 fn_801EDF40 - called by: fn_801EDAF0 */
static void kpad_edf40(GM_CTX) {
    I2_FN(0x801EDF40u);
    NV_R(27, R(3));
    NV_R(30, D_803A1AC8);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(3) = (int32_t)R(3) * 1400;
    NV_R(28, R(4));
    R(0) = D_803A1AC8;
    NV_R(29, R(0) + R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0 - 1;
        gm_set_u8(R(29) + 357, R(4));
        R(6) = 0;
        R(5) = 0;
        gm_set_u8(R(29) + 413, R(4));
        gm_set_u8(R(29) + 469, R(4));
        gm_set_u8(R(29) + 525, R(4));
        gm_set_u8(R(29) + 581, R(4));
        gm_set_u8(R(29) + 637, R(4));
        gm_set_u8(R(29) + 693, R(4));
        gm_set_u8(R(29) + 749, R(4));
        gm_set_u8(R(29) + 805, R(4));
        gm_set_u8(R(29) + 861, R(4));
        gm_set_u8(R(29) + 917, R(4));
        gm_set_u8(R(29) + 973, R(4));
        gm_set_u8(R(29) + 1029, R(4));
        gm_set_u8(R(29) + 1085, R(4));
        gm_set_u8(R(29) + 1141, R(4));
        gm_set_u8(R(29) + 1197, R(4));
        for (;;) {
            R(0) = gm_u32(R(29) + 1216);
            cr_cmp_u(ctx, 0, R(6), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(0) = gm_u32(R(29) + 1212);
            R(6) = R(6) + 1;
            R(3) = R(0) + R(5);
            R(5) = R(5) + 56;
            gm_set_u8(R(3) + 41, R(4));
        }
    } else {
        NV_R(31, 0);
        gm_set_u32(R(29) + 1392, R(31));
        R(0) = 1;
        R(3) = 0;
        gm_set_u8(R(29) + 1396, R(0));
        BL(0x801EDF90u, hle_fn_801E5450);
        R(3) = R(27);
        R(4) = FN_801EE230;
        BL(0x801EDFA0u, hle_fn_801E0FD0);
        R(3) = 1;
        BL(0x801EDFA8u, hle_fn_801E5450);
        gm_set_u8(R(29) + 1367, R(31));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
        gm_set_u8(R(29) + 1369, R(31));
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = (uint32_t)(D_0); ctx->f[0].u = ld64(base, ea_); }
            R(4) = D_803A30D8;
            R(3) = D_803A30F8;
            gm_set_u8(D_8042AB16, R(31));
            gm_set_u8(D_8042AB15, R(31));
            gm_set_u8(D_8042AB14, R(31));
            gm_set_u8(D_8042AB12, R(31));
            gm_set_u16(D_8042AB10, R(31));
            gm_set_u8(D_8042AB13, R(31));
            { uint32_t ea_ = (uint32_t)(D_803A30D8); st64(base, ea_, ctx->f[0].u); }
            { uint32_t ea_ = (uint32_t)(D_803A30F8); st64(base, ea_, ctx->f[0].u); }
            { uint32_t ea_ = (uint32_t)(R(4) + 8); st64(base, ea_, ctx->f[0].u); }
            { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
            { uint32_t ea_ = (uint32_t)(R(4) + 16); st64(base, ea_, ctx->f[0].u); }
            { uint32_t ea_ = (uint32_t)(R(3) + 16); st64(base, ea_, ctx->f[0].u); }
            { uint32_t ea_ = (uint32_t)(R(4) + 24); st64(base, ea_, ctx->f[0].u); }
            { uint32_t ea_ = (uint32_t)(R(3) + 24); st64(base, ea_, ctx->f[0].u); }
        }
    }
    R(12) = gm_u32(R(29) + 1360);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = R(28);
        ctx->ctr = R(12);
        { ctx->lr = 0x801EE08Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = R(1) + 32;
}

/* 0x801EE0B0 fn_801EE0B0 - called by: fn_802BD4A0, gm_nw4r_g3d.c */
static void kpad_ee0b0(GM_CTX) {
    I2_FN(0x801EE0B0u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x801EE0D0u, OSDisableInterrupts_801B1140);
    R(0) = (int32_t)R(31) * 1400;
    R(4) = D_803A1AC8;
    R(4) = R(4) + R(0);
    NV_R(31, gm_u32(R(4) + 1360));
    gm_set_u32(R(4) + 1360, R(30));
    BL(0x801EE0ECu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801EE110 fn_801EE110 - called by: fn_801EE230 */
static void kpad_ee110(GM_CTX) {
    R(3) = cntlzw(R(4));
    R(0) = 0;
    R(3) = rotl32(R(3), 27) & 0xFFu;
    gm_set_u8(D_8042AB15, R(3));
    gm_set_u8(D_8042AB16, R(0));
}

/* 0x801EE130 fn_801EE130 - called by: fn_801EE230 */
static void kpad_ee130(GM_CTX) {
    R(3) = cntlzw(R(4));
    R(0) = 0;
    R(3) = rotl32(R(3), 27) & 0xFFu;
    gm_set_u8(D_8042AB12, R(3));
    gm_set_u8(D_8042AB16, R(0));
}

/* 0x801EE150 KPADDisableDPD - called by: fn_800E48D0[hooked], fn_80109D10 */
static void kpad_KPADDisableDPD(GM_CTX) {
    R(0) = (int32_t)R(3) * 1400;
    R(4) = 0;
    R(3) = D_803A1AC8;
    R(3) = R(3) + R(0);
    gm_set_u8(R(3) + 1366, R(4));
}

/* 0x801EE170 fn_801EE170 - called by: fn_80109C80, gm_d_boot.c */
static void kpad_ee170(GM_CTX) {
    R(0) = (int32_t)R(3) * 1400;
    R(4) = 1;
    R(3) = D_803A1AC8;
    R(3) = R(3) + R(0);
    gm_set_u8(R(3) + 1366, R(4));
}

/* 0x801EE190 fn_801EE190 - called by: fn_801EE230 */
static void kpad_ee190(GM_CTX) {
    I2_FN(0x801EE190u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = (int32_t)R(3) * 1400;
    R(5) = D_803A1AC8;
    NV_R(31, R(5) + R(0));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1292);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 1371);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(31) + 1371, R(0));
                R(4) = 1;
                R(12) = gm_u32(R(31) + 1292);
                ctx->ctr = R(12);
                { ctx->lr = 0x801EE1F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                gm_set_u8(R(31) + 1370, R(0));
            }
        }
    }
    R(3) = R(30);
    BL(0x801EE200u, hle_fn_801E38D0);
    gm_set_u8(R(31) + 1367, R(3));
    R(0) = 0;
    gm_set_u8(R(31) + 1368, R(0));
}

/* 0x801EE230 fn_801EE230 - called by: fn_801EDAF0, fn_801EDF40 */
static void kpad_ee230(GM_CTX) {
    I2_FN(0x801EE230u);
    R(7) = 0x43300000u;
    NV_R(31, D_803A1AC8);
    R(5) = gm_u32(F_9_18369eM41);
    R(0) = gm_u16(D_8042E3A4);
    R(6) = (int32_t)R(3) * 1400;
    R(4) = D_803A1AC8;
    gm_set_u32(R(1) + 24, R(7));
    NV_R(28, R(3));
    NV_R(30, R(4) + R(6));
    gm_set_u32(R(1) + 32, R(7));
    R(4) = R(1) + 8;
    gm_set_u32(R(1) + 12, R(5));
    gm_set_u16(R(1) + 16, R(0));
    BL(0x801EE290u, hle_WPADProbe);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 1216);
        NV_R(27, gm_u8(R(30) + 314));
        R(0) = R(3) + 16;
        cr_cmp_u(ctx, 0, R(27), R(0));
        if (!CR_BIT(ctx, 0)) NV_R(27, 0);
        cr_cmp_u(ctx, 0, R(27), 0x10u);
        if (CR_BIT(ctx, 0)) {
            R(0) = (int32_t)R(27) * 56;
            R(3) = R(30) + R(0);
            NV_R(29, R(3) + 316);
        } else {
            R(0) = R(27) - 16;
            R(3) = gm_u32(R(30) + 1212);
            R(0) = (int32_t)R(0) * 56;
            NV_R(29, R(3) + R(0));
        }
        R(3) = R(28);
        R(4) = R(29);
        BL(0x801EE2E4u, hle_fn_801E18D0);
        R(3) = R(28);
        BL(0x801EE2ECu, hle_WPADIsDpdEnabled);
        gm_set_u8(R(29) + 54, R(3));
        R(0) = R(27) + 1;
        gm_set_u8(R(30) + 314, R(0));
        R(3) = gm_u32(R(30) + 1216);
        R(4) = gm_u8(R(30) + 315);
        R(0) = R(3) + 16;
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = R(4) + 1;
            gm_set_u8(R(30) + 315, R(0));
        }
        R(3) = gm_u32(R(1) + 8);
        R(0) = gm_u32(R(30) + 1392);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(3), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(30) + 1396, R(0));
            }
        }
        R(0) = gm_u8(R(30) + 1396);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(5) = R(1) + 12;
            R(4) = 0;
            BL(0x801EE350u, hle_fn_801E0D30);
            R(5) = (uint32_t)(int16_t)gm_u16(R(1) + 12);
            R(4) = (uint32_t)(int16_t)gm_u16(R(1) + 16);
            R(3) = (uint32_t)(int16_t)gm_u16(R(1) + 14);
            R(0) = (int32_t)R(4) * (int32_t)R(5);
            R(0) = (int32_t)R(0) * (int32_t)R(3);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_0_01);
                STFS(R(30) + 1296, 0);
                STFS(R(30) + 1300, 0);
                STFS(R(30) + 1304, 0);
            } else {
                R(0) = R(5) ^ 0x80000000u;
                gm_set_u32(R(1) + 28, R(0));
                R(0) = R(3) ^ 0x80000000u;
                { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[4].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 36, R(0));
                R(0) = R(4) ^ 0x80000000u;
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
                FS(2, F(1) - F(4));
                LFS(3, F_1);
                FS(1, F(0) - F(4));
                gm_set_u32(R(1) + 28, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                FS(2, F(3) / F(2));
                STFS(R(30) + 1296, 2);
                FS(0, F(0) - F(4));
                FS(1, F(3) / F(1));
                STFS(R(30) + 1300, 1);
                FS(0, F(3) / F(0));
                STFS(R(30) + 1304, 0);
            }
            R(3) = R(28);
            R(5) = R(1) + 12;
            R(4) = 1;
            BL(0x801EE3DCu, hle_fn_801E0D30);
            R(5) = (uint32_t)(int16_t)gm_u16(R(1) + 12);
            R(4) = (uint32_t)(int16_t)gm_u16(R(1) + 16);
            R(3) = (uint32_t)(int16_t)gm_u16(R(1) + 14);
            R(0) = (int32_t)R(4) * (int32_t)R(5);
            R(0) = (int32_t)R(0) * (int32_t)R(3);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_0_005);
                STFS(R(30) + 1308, 0);
                STFS(R(30) + 1312, 0);
                STFS(R(30) + 1316, 0);
            } else {
                R(0) = R(5) ^ 0x80000000u;
                gm_set_u32(R(1) + 36, R(0));
                R(0) = R(3) ^ 0x80000000u;
                { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[4].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 28, R(0));
                R(0) = R(4) ^ 0x80000000u;
                { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                FS(2, F(1) - F(4));
                LFS(3, F_1);
                FS(1, F(0) - F(4));
                gm_set_u32(R(1) + 36, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
                FS(2, F(3) / F(2));
                STFS(R(30) + 1308, 2);
                FS(0, F(0) - F(4));
                FS(1, F(3) / F(1));
                STFS(R(30) + 1312, 1);
                FS(0, F(3) / F(0));
                STFS(R(30) + 1316, 0);
            }
            R(0) = 0;
            gm_set_u8(R(30) + 1396, R(0));
        }
        R(0) = gm_u8(R(30) + 1372);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 1373);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_0_E348);
            } else {
                BL(0x801EE47Cu, hle_WPADGetSpeakerVolume);
                R(0) = R(3) & 0xFFu;
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, F_M0_2);
                } else {
                    LFS(0, F_0_2);
                }
            }
            LFS(30, F_1);
            ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
            LFS(31, F_0_75);
            FS(1, F(30) * F(30));
            LFS(3, F_0_E348);
            FS(0, F(31) * F(31));
            STFS(R(30) + 228, 3);
            STFS(R(30) + 232, 2);
            FS(1, F(1) + F(0));
            BL(0x801EE4C4u, hle_fn_802E8868);
            LFS(2, R(30) + 228);
            F(3) = frsp(F(1));
            LFS(0, F_0_E348);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (!CR_BIT(ctx, 0)) {
                FS(30, F(30) - F(2));
            } else {
                FS(30, F(30) + F(2));
            }
            LFS(1, R(30) + 232);
            LFS(0, F_0_E348);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                FS(31, F(31) - F(1));
            } else {
                FS(31, F(31) + F(1));
            }
            cr_fcmp(ctx, 0, F(30), F(31));
            if (!CR_BIT(ctx, 0)) FMR(30, 31);
            FS(0, F(3) / F(30));
            R(0) = 0;
            STFS(R(30) + 236, 0);
            gm_set_u8(R(30) + 1372, R(0));
        }
        R(0) = gm_u32(R(1) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
        int go1 = 0;
        if (CR_BIT(ctx, 2)) {
            NV_R(27, 10);
            go1 = 1;
        } else {
            int go2 = 0;
            if (!CR_BIT(ctx, 0)) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 253);
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
                    if (CR_BIT(ctx, 2)) go2 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 251);
                    if (!CR_BIT(ctx, 0)) {
                        go2 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                        if (CR_BIT(ctx, 0)) {
                            NV_R(27, 6);
                            go1 = 1;
                        }
                    }
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                if (CR_BIT(ctx, 2)) {
                    NV_R(27, 4);
                    go1 = 1;
                } else {
                    if (!CR_BIT(ctx, 0)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                        if (CR_BIT(ctx, 0)) {
                            NV_R(27, 8);
                            go1 = 1;
                        }
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            go2 = 1;
                        } else if (!CR_BIT(ctx, 0)) {
                            NV_R(27, 2);
                            go1 = 1;
                        }
                    }
                }
            }
            if (go2) {
                NV_R(27, 0);
                go1 = 1;
            }
        }
        if (go1) {
            R(0) = gm_u8(R(30) + 1366);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) NV_R(27, R(27) + 1);
            R(3) = R(28);
            BL(0x801EE5C4u, hle_fn_801E38D0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0;
            } else {
                R(4) = gm_u8(R(30) + 1369);
            }
            R(0) = rotl32(R(27), 1) & 0xFFFFFFFEu;
            R(3) = D_80345770;
            NV_R(27, R(3) + R(0));
            R(0) = gm_u8(R(3) + R(0));
            cr_cmp_u(ctx, 0, R(4), R(0));
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u8(R(27) + 1);
                R(0) = gm_u8(R(29) + 54);
                cr_cmp_u(ctx, 0, R(0), R(4));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(28);
                    BL(0x801EE684u, hle_fn_801E11A0);
                }
            } else {
                R(0) = gm_u32(R(30) + 1292);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(30) + 1370);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                        gm_set_u8(R(30) + 1370, R(0));
                        R(3) = R(28);
                        R(4) = 0;
                        R(12) = gm_u32(R(30) + 1292);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x801EE628u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = 0;
                        gm_set_u8(R(30) + 1371, R(0));
                    }
                }
                R(0) = gm_u8(R(30) + 1368);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(R(30) + 1368, R(0));
                    R(3) = R(28);
                    R(4) = gm_u8(R(27) + 0);
                    R(5) = FN_801EE190;
                    BL(0x801EE658u, hle_fn_801E39C0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(27) + 0);
                        gm_set_u8(R(30) + 1369, R(0));
                    }
                }
            }
            R(0) = gm_u32(R(1) + 8);
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u8(D_8042AB16);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int go23 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go23 = 1;
                } else {
                    R(0) = gm_u8(D_8042AB15);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        go23 = 1;
                    } else {
                        R(3) = R(28);
                        R(5) = FN_801EE110;
                        R(4) = 170;
                        BL(0x801EE6BCu, hle_fn_801E4A40);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 1;
                            gm_set_u8(D_8042AB16, R(0));
                        }
                    }
                }
                if (go23) {
                    R(0) = gm_u8(D_8042AB15);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    int go24 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go24 = 1;
                    } else {
                        R(0) = gm_u8(D_8042AB14);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            go24 = 1;
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                BL(0x801EE70Cu, fn_801DDAA0);
                                R(0) = R(3) & 0xFFu;
                                gm_set_u8(D_8042AB14, R(3));
                                R(0) = cntlzw(R(0));
                                R(0) = rotl32(R(0), 27) & 0xFFu;
                                gm_set_u8(D_8042AB16, R(0));
                            } else {
                                BL(0x801EE6F4u, fn_801DDA90);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = 1;
                                    gm_set_u8(D_8042AB16, R(0));
                                }
                            }
                        }
                    }
                    if (go24) {
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(D_8042AB14);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u8(D_8042AB12);
                                cr_cmp_u(ctx, 0, R(0), 0x3u);
                                if (CR_BIT(ctx, 0)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = R(28);
                                        R(5) = FN_801EE130;
                                        R(4) = 0;
                                        BL(0x801EE774u, hle_fn_801E4A40);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                        if (CR_BIT(ctx, 2)) {
                                            R(0) = 1;
                                            gm_set_u8(D_8042AB16, R(0));
                                        }
                                    } else {
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                                        if (CR_BIT(ctx, 2)) {
                                            R(0) = gm_u8(R(29) + 50);
                                            R(0) = (uint32_t)(int8_t)R(0);
                                            cr_cmp_s(ctx, 0, (int32_t)R(0), 127);
                                            int go25 = 0;
                                            if (CR_BIT(ctx, 2)) {
                                                go25 = 1;
                                            } else {
                                                cr_cmp_s(ctx, 0, (int32_t)R(0), -128);
                                                if (!CR_BIT(ctx, 2)) {
                                                    R(3) = gm_u16(D_8042AB10);
                                                    R(0) = gm_u8(D_80429894);
                                                    R(3) = R(3) + 1;
                                                    gm_set_u16(D_8042AB10, R(3));
                                                    R(3) = R(3) & 0xFFFFu;
                                                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                                    if (CR_BIT(ctx, 1)) {
                                                        R(3) = 2;
                                                        R(0) = 0;
                                                        gm_set_u8(D_8042AB12, R(3));
                                                        gm_set_u16(D_8042AB10, R(0));
                                                    }
                                                } else {
                                                    go25 = 1;
                                                }
                                            }
                                            if (go25) {
                                                { uint32_t ea_ = (uint32_t)(D_0); ctx->f[0].u = ld64(base, ea_); }
                                                R(4) = D_803A30D8;
                                                R(3) = D_803A30F8;
                                                R(0) = 0;
                                                gm_set_u8(D_8042AB12, R(0));
                                                gm_set_u16(D_8042AB10, R(0));
                                                gm_set_u8(D_8042AB13, R(0));
                                                { uint32_t ea_ = (uint32_t)(D_803A30D8); st64(base, ea_, ctx->f[0].u); }
                                                { uint32_t ea_ = (uint32_t)(D_803A30F8); st64(base, ea_, ctx->f[0].u); }
                                                { uint32_t ea_ = (uint32_t)(R(4) + 8); st64(base, ea_, ctx->f[0].u); }
                                                { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
                                                { uint32_t ea_ = (uint32_t)(R(4) + 16); st64(base, ea_, ctx->f[0].u); }
                                                { uint32_t ea_ = (uint32_t)(R(3) + 16); st64(base, ea_, ctx->f[0].u); }
                                                { uint32_t ea_ = (uint32_t)(R(4) + 24); st64(base, ea_, ctx->f[0].u); }
                                                { uint32_t ea_ = (uint32_t)(R(3) + 24); st64(base, ea_, ctx->f[0].u); }
                                            }
                                        } else {
                                            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                            if (CR_BIT(ctx, 2)) {
                                                R(0) = gm_u8(R(29) + 41);
                                                R(0) = (uint32_t)(int8_t)R(0);
                                                CR0(ctx, R(0));
                                                if (CR_BIT(ctx, 2)) {
                                                    R(4) = gm_u16(D_8042AB10);
                                                    R(3) = D_803A30D8;
                                                    { uint32_t ea_ = (uint32_t)(D_I2F_E368); ctx->f[1].u = ld64(base, ea_); }
                                                    R(0) = R(4) + 1;
                                                    gm_set_u16(D_8042AB10, R(0));
                                                    R(5) = R(0) & 0xFFFFu;
                                                    { uint32_t ea_ = (uint32_t)(D_803A30D8); ctx->f[2].u = ld64(base, ea_); }
                                                    R(4) = R(5) - 1;
                                                    R(0) = gm_u16(R(29) + 42);
                                                    R(4) = R(4) ^ 0x80000000u;
                                                    gm_set_u32(R(1) + 28, R(4));
                                                    { uint32_t ea_ = (uint32_t)(D_U2F_E390); ctx->f[0].u = ld64(base, ea_); }
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[3].u = ld64(base, ea_); }
                                                    gm_set_u32(R(1) + 36, R(0));
                                                    F(4) = F(3) - F(1);
                                                    { uint32_t ea_ = (uint32_t)(R(3) + 8); ctx->f[6].u = ld64(base, ea_); }
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[3].u = ld64(base, ea_); }
                                                    gm_set_u32(R(1) + 28, R(5));
                                                    F(7) = F(4) * F(2);
                                                    { uint32_t ea_ = (uint32_t)(R(3) + 16); ctx->f[5].u = ld64(base, ea_); }
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[2].u = ld64(base, ea_); }
                                                    F(3) = F(3) - F(0);
                                                    gm_set_u32(R(1) + 36, R(4));
                                                    F(4) = F(2) - F(0);
                                                    F(8) = F(7) + F(3);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[2].u = ld64(base, ea_); }
                                                    { uint32_t ea_ = (uint32_t)(R(3) + 24); ctx->f[3].u = ld64(base, ea_); }
                                                    F(7) = F(2) - F(1);
                                                    gm_set_u32(R(1) + 36, R(5));
                                                    F(8) = F(8) / F(4);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[4].u = ld64(base, ea_); }
                                                    LFS(2, D_80429898);
                                                    { uint32_t ea_ = (uint32_t)(D_803A30D8); st64(base, ea_, ctx->f[8].u); }
                                                    F(8) = F(7) * F(6);
                                                    R(0) = gm_u16(R(29) + 44);
                                                    gm_set_u32(R(1) + 28, R(0));
                                                    F(7) = F(4) - F(0);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[4].u = ld64(base, ea_); }
                                                    F(6) = F(4) - F(0);
                                                    gm_set_u32(R(1) + 28, R(4));
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[4].u = ld64(base, ea_); }
                                                    F(8) = F(8) + F(6);
                                                    gm_set_u32(R(1) + 28, R(5));
                                                    F(6) = F(4) - F(1);
                                                    F(7) = F(8) / F(7);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[4].u = ld64(base, ea_); }
                                                    { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[7].u); }
                                                    F(7) = F(6) * F(5);
                                                    R(0) = gm_u16(R(29) + 46);
                                                    gm_set_u32(R(1) + 36, R(0));
                                                    F(5) = F(4) - F(0);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[4].u = ld64(base, ea_); }
                                                    F(6) = F(4) - F(0);
                                                    gm_set_u32(R(1) + 36, R(4));
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[4].u = ld64(base, ea_); }
                                                    F(6) = F(7) + F(6);
                                                    gm_set_u32(R(1) + 36, R(5));
                                                    F(4) = F(4) - F(1);
                                                    F(5) = F(6) / F(5);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[1].u = ld64(base, ea_); }
                                                    { uint32_t ea_ = (uint32_t)(R(3) + 16); st64(base, ea_, ctx->f[5].u); }
                                                    F(5) = F(4) * F(3);
                                                    R(0) = gm_u16(R(29) + 48);
                                                    gm_set_u32(R(1) + 28, R(0));
                                                    F(3) = F(1) - F(0);
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
                                                    F(4) = F(1) - F(0);
                                                    gm_set_u32(R(1) + 28, R(5));
                                                    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
                                                    F(4) = F(5) + F(4);
                                                    FS(0, F(1) - F(0));
                                                    F(1) = F(4) / F(3);
                                                    { uint32_t ea_ = (uint32_t)(R(3) + 24); st64(base, ea_, ctx->f[1].u); }
                                                    cr_fcmp(ctx, 0, F(0), F(2));
                                                    if (CR_BIT(ctx, 1)) {
                                                        R(0) = 3;
                                                        gm_set_u8(D_8042AB12, R(0));
                                                        R(4) = 4;
                                                        BL(0x801EE958u, fn_801DDAF0);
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
            }
        }
    }
    R(12) = gm_u32(R(30) + 1356);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        ctx->ctr = R(12);
        { ctx->lr = 0x801EE970u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = R(1) + 64;
}


/* ================================================================== WUD above the port's boundary: the device list, allocator, link keys (0x801EFEF0-0x801F6A00) */

/* 0x801EFEF0 fn_801EFEF0 - called by: fn_801E0820, fn_801E4A40, fn_801E65F0, fn_801F6480 */
static void wud_efef0(GM_CTX) {
    R(3) = gm_u32(D_8042AB48);
}

/* 0x801F07B0 fn_801F07B0 - called by: fn_801F0B10, fn_801F1930 */
static void wud_f07b0(GM_CTX) {
    R(4) = R(3);
    R(5) = D_803A3120;
    R(0) = gm_u8(D_803A3120_C);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = 25;
        if (CR_BIT(ctx, 2)) R(0) = 101;
        R(5) = D_803A3120;
        gm_set_u8(D_803A3120_C, R(0));
    }
    R(5) = D_803A3120;
    R(0) = gm_u8(D_803A3120_D);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = 5;
        if (CR_BIT(ctx, 2)) R(0) = 101;
        R(3) = D_803A3120;
        gm_set_u8(D_803A3120_D, R(0));
    }
    R(0) = 0;
    gm_set_u8(D_8042AB54, R(0));
    R(3) = D_803462C0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    fn_801F6A70(ctx, base);
}

/* 0x801F0830 fn_801F0830 - called by: fn_801F0B10, fn_801F1930 */
static void wud_f0830(GM_CTX) {
    R(4) = R(3);
    R(5) = D_803A3120;
    R(0) = gm_u8(D_803A3120_C);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) + 0xFFFC0000u;
        R(6) = 25;
        cr_cmp_u(ctx, 0, R(0), 0xAF18u);
        if (CR_BIT(ctx, 2)) R(6) = 102;
        R(5) = D_803A3120;
        gm_set_u8(D_803A3120_C, R(6));
    }
    R(5) = D_803A3120;
    R(0) = gm_u8(D_803A3120_D);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) + 0xFFFC0000u;
        R(5) = 5;
        cr_cmp_u(ctx, 0, R(0), 0xAF18u);
        if (CR_BIT(ctx, 2)) R(5) = 102;
        R(3) = D_803A3120;
        gm_set_u8(D_803A3120_D, R(5));
    }
    R(0) = 0;
    gm_set_u8(D_8042AB54, R(0));
    R(3) = D_803462D0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    fn_801F6A70(ctx, base);
}

/* 0x801F08C0 fn_801F08C0 - called by: fn_801F0B10, fn_801F1930 */
static void wud_f08c0(GM_CTX) {
    R(4) = R(3);
    R(5) = D_803A3120;
    R(0) = gm_u8(D_803A3120_C);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 132);
        R(0) = 25;
        if (CR_BIT(ctx, 2)) R(0) = 103;
        R(5) = D_803A3120;
        gm_set_u8(D_803A3120_C, R(0));
    }
    R(5) = D_803A3120;
    R(0) = gm_u8(D_803A3120_D);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 132);
        R(0) = 5;
        if (CR_BIT(ctx, 2)) R(0) = 103;
        R(3) = D_803A3120;
        gm_set_u8(D_803A3120_D, R(0));
    }
    R(0) = 0;
    gm_set_u8(D_8042AB54, R(0));
    R(3) = D_803462E0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    fn_801F6A70(ctx, base);
}

/* 0x801F0940 fn_801F0940 - called by: fn_801F0B10, fn_801F1930 */
static void wud_f0940(GM_CTX) {
    R(4) = R(3);
    R(5) = D_803A3120;
    R(0) = gm_u8(D_803A3120_C);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 25;
        gm_set_u8(D_803A3120_C, R(0));
    }
    R(3) = D_803A3120;
    R(0) = gm_u8(D_803A3120_D);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 5;
        gm_set_u8(D_803A3120_D, R(0));
    }
    R(0) = 0;
    gm_set_u8(D_8042AB54, R(0));
    R(3) = D_803462F4;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    fn_801F6A70(ctx, base);
}

/* 0x801F1620 DeleteFlushCallback - called by: fn_801F1930 */
static void wud_DeleteFlushCallback(GM_CTX) {
    I2_FN(0x801F1620u);
    R(6) = 0x80340000u;
    R(4) = R(3);
    R(3) = D_803464AC;
    NV_R(31, D_803A3120);
    R(5) = gm_u8(D_803A3120_D);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801F1650u, fn_801F6A70);
    R(0) = gm_u8(D_803A3120_D);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 8;
        gm_set_u8(D_803A3120_D, R(0));
    }
}

/* 0x801F1680 WUDiTerminateDevice - called by: fn_801F1930 */
static void wud_WUDiTerminateDevice(GM_CTX) {
    I2_FN(0x801F1680u);
    NV_R(30, 0);
    NV_R(29, D_803A3120);
    NV_R(31, D_803A3120_E4);
    for (;;) {
        R(0) = gm_u8(R(31) + 89);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(31) + 64;
            BL(0x801F16BCu, hle_btm_remove_acl);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 96);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 10);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(31, D_803A3120_4A4);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u8(R(31) + 89);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(31) + 64;
            BL(0x801F16E8u, hle_btm_remove_acl);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 96);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 6);
        if (!CR_BIT(ctx, 0)) {
            R(3) = 3;
            return;
        }
        GM_LOOP();
    }
}

/* 0x801F1720 fn_801F1720 - called by: fn_801F1930 */
static void wud_f1720(GM_CTX) {
    I2_FN(0x801F1720u);
    NV_R(29, D_803A3120);
    BL(0x801F1744u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u8(D_803A3120_6E5));
    BL(0x801F174Cu, hle_OSRestoreInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0);
        NV_R(31, 0);
        for (;;) {
            R(3) = R(29) + R(31);
            R(0) = gm_u8(R(3) + 317);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(3) + 292;
                BL(0x801F177Cu, hle_fn_801F4620);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 96);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 10);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(30, 0);
        NV_R(31, 0);
        for (;;) {
            R(3) = R(29) + R(31);
            R(0) = gm_u8(R(3) + 1277);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(3) + 1252;
                BL(0x801F17ACu, hle_fn_801F4620);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 96);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 6);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(0) = gm_u32(D_8042AB48);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 5;
        } else {
            BL(0x801F17CCu, fn_801DD940);
            R(0) = (uint32_t)(int8_t)R(3);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 5;
            } else {
                R(0) = 0;
                gm_set_u32(R(1) + 16, R(0));
                gm_set_u32(R(1) + 20, R(0));
                gm_set_u32(R(1) + 24, R(0));
                gm_set_u32(R(1) + 28, R(0));
                R(4) = R(1) + 16;
                R(3) = D_803A3E40;
                R(5) = 16;
                R(3) = D_803A3E40_6;
                BL(0x801F1808u, hle_memcpy);
                R(3) = gm_u32(D_8042AB4C);
                R(0) = 8;
                R(4) = D_803A3E40;
                R(5) = rotl32(R(3), 16) & 0xFFFFu;
                R(6) = R(3) & 0xFFFFu;
                ctx->ctr = R(0);
                for (;;) {
                    R(3) = gm_u16(R(4) + 0);
                    R(0) = ~(R(3) | R(3));
                    R(5) = R(5) + R(3);
                    R(3) = gm_u16(R(4) + 2);
                    R(0) = R(6) + R(0);
                    R(6) = R(0) & 0xFFFFu;
                    R(0) = ~(R(3) | R(3));
                    R(5) = R(5) + R(3);
                    R(3) = gm_u16(R(4) + 4);
                    R(0) = R(6) + R(0);
                    R(6) = R(0) & 0xFFFFu;
                    R(0) = ~(R(3) | R(3));
                    R(5) = R(5) + R(3);
                    R(3) = gm_u16(R(4) + 6);
                    R(0) = R(6) + R(0);
                    R(6) = R(0) & 0xFFFFu;
                    R(0) = ~(R(3) | R(3));
                    R(5) = R(5) + R(3);
                    R(3) = gm_u16(R(4) + 8);
                    R(0) = R(6) + R(0);
                    R(6) = R(0) & 0xFFFFu;
                    R(0) = ~(R(3) | R(3));
                    R(5) = R(5) + R(3);
                    R(3) = gm_u16(R(4) + 10);
                    R(0) = R(6) + R(0);
                    R(6) = R(0) & 0xFFFFu;
                    R(0) = ~(R(3) | R(3));
                    R(5) = R(5) + R(3);
                    R(3) = gm_u16(R(4) + 12);
                    R(0) = R(6) + R(0);
                    R(6) = R(0) & 0xFFFFu;
                    R(0) = ~(R(3) | R(3));
                    R(5) = R(5) + R(3);
                    R(3) = gm_u16(R(4) + 14);
                    R(0) = R(6) + R(0);
                    R(6) = R(0) & 0xFFFFu;
                    R(4) = R(4) + 16;
                    R(0) = ~(R(3) | R(3));
                    R(5) = R(5) + R(3);
                    R(0) = R(6) + R(0);
                    R(6) = R(0) & 0xFFFFu;
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
                R(6) = (rotl32(R(5), 16) & 0xFFFF0000u) | (R(6) & ~0xFFFF0000u);
                R(3) = D_803A3E40;
                gm_set_u32(R(1) + 8, R(6));
                R(4) = R(1) + 8;
                R(5) = 4;
                R(3) = D_803A3E40_80;
                BL(0x801F18F4u, hle_memcpy);
                R(3) = 100;
            }
        }
    } else {
        R(3) = 3;
    }
}

/* 0x801F1930 fn_801F1930 - called by: fn_801F1C80 */
static void wud_f1930(GM_CTX) {
    I2_FN(0x801F1930u);
    NV_R(31, 0);
    NV_R(30, D_803A3120);
    NV_R(29, D_80345FB8);
    NV_R(28, D_803A3120);
    R(0) = gm_u8(R(28) + 13);
    gm_set_u8(R(28) + 12, R(31));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 0)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 101);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(D_8042AB54);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    R(4) = 0x50000u;
                    gm_set_u8(D_8042AB54, R(0));
                    R(3) = D_803A3EE0_40;
                    R(4) = R(4) - 20712;
                    R(6) = FN_801F0830;
                    R(7) = D_803A3EE0_CC;
                    R(5) = 0;
                    BL(0x801F1B40u, fn_801D8C70);
                }
            } else if (!CR_BIT(ctx, 0)) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 103);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(D_8042AB54);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                        gm_set_u8(D_8042AB54, R(0));
                        R(3) = D_803A3EE0_40;
                        R(4) = FN_801F0940;
                        R(5) = D_803A3EE0_CC;
                        BL(0x801F1C60u, fn_801D98C0);
                    }
                } else if (CR_BIT(ctx, 0)) {
                    R(0) = gm_u8(D_8042AB54);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = D_80346308_118;
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801F1B5Cu, fn_801F6A70);
                        NV_R(31, D_803A3E40);
                        R(4) = gm_u8(D_803A3E40);
                        R(5) = gm_u8(R(31) + 1);
                        R(3) = D_80346308_128;
                        R(6) = gm_u8(R(31) + 2);
                        R(7) = gm_u8(R(31) + 3);
                        R(8) = gm_u8(R(31) + 4);
                        R(9) = gm_u8(R(31) + 5);
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801F1B84u, fn_801F6A70);
                        R(0) = gm_u8(R(31) + 13);
                        R(3) = D_80346308_148;
                        gm_set_u32(R(1) + 8, R(0));
                        R(4) = gm_u8(R(31) + 6);
                        R(5) = gm_u8(R(31) + 7);
                        R(6) = gm_u8(R(31) + 8);
                        R(7) = gm_u8(R(31) + 9);
                        R(8) = gm_u8(R(31) + 10);
                        R(9) = gm_u8(R(31) + 11);
                        R(10) = gm_u8(R(31) + 12);
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801F1BB4u, fn_801F6A70);
                        R(0) = gm_u8(R(31) + 21);
                        R(3) = D_80346308_148;
                        gm_set_u32(R(1) + 8, R(0));
                        R(4) = gm_u8(R(31) + 14);
                        R(5) = gm_u8(R(31) + 15);
                        R(6) = gm_u8(R(31) + 16);
                        R(7) = gm_u8(R(31) + 17);
                        R(8) = gm_u8(R(31) + 18);
                        R(9) = gm_u8(R(31) + 19);
                        R(10) = gm_u8(R(31) + 20);
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801F1BE4u, fn_801F6A70);
                        R(4) = R(31) + 22;
                        R(3) = D_804298B0;
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801F1BF4u, fn_801F6A70);
                        R(4) = gm_u8(R(31) + 128);
                        R(3) = D_80346308_174;
                        R(5) = gm_u8(R(31) + 129);
                        R(6) = gm_u8(R(31) + 130);
                        R(7) = gm_u8(R(31) + 131);
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801F1C10u, fn_801F6A70);
                        R(0) = 1;
                        gm_set_u8(D_8042AB54, R(0));
                        R(4) = R(31);
                        R(3) = D_803A3EE0_40;
                        R(6) = FN_801F08C0;
                        R(7) = D_803A3EE0_CC;
                        R(5) = 132;
                        BL(0x801F1C34u, fn_801D8B50);
                    }
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 100);
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u8(D_8042AB54);
                    NV_R(31, D_80346308_D8);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(4) = R(31);
                        R(3) = D_80346308_104;
                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                        BL(0x801F1AE4u, fn_801F6A70);
                        R(0) = 1;
                        gm_set_u8(D_8042AB54, R(0));
                        R(3) = R(31);
                        R(4) = D_803A3EE0_40;
                        R(6) = FN_801F07B0;
                        R(7) = D_803A3EE0_CC;
                        R(5) = 2;
                        BL(0x801F1B08u, fn_801D96D0);
                    }
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                    if (CR_BIT(ctx, 0)) {
                        BL(0x801F1A70u, OSDisableInterrupts_801B1140);
                        NV_R(29, gm_u8(R(28) + 1770));
                        BL(0x801F1A78u, hle_OSRestoreInterrupts);
                        BL(0x801F1A7Cu, OSDisableInterrupts_801B1140);
                        gm_set_u8(R(28) + 1771, R(31));
                        gm_set_u8(R(28) + 1770, R(29));
                        BL(0x801F1A88u, hle_OSRestoreInterrupts);
                        R(4) = R(29);
                        R(3) = 0;
                        BL(0x801F1A94u, BTA_DmSetVisibility_801FCFCC);
                        R(3) = R(28) + 1808;
                        BL(0x801F1A9Cu, hle_fn_801AB640);
                        R(12) = gm_u32(R(28) + 8);
                        gm_set_u8(R(28) + 13, R(31));
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 1;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x801F1AB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        R(0) = 0;
                        gm_set_u8(R(28) + 13, R(0));
                    }
                }
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) {
                BL(0x801F19F8u, hle_fn_801F1720);
                gm_set_u8(R(28) + 13, R(3));
            } else if (!CR_BIT(ctx, 0)) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                if (CR_BIT(ctx, 2)) {
                    BL(0x801F1A04u, SCCheckStatus_801DB8E0);
                    cr_cmp_u(ctx, 0, R(3), 0x1u);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = D_803A39D8;
                        R(4) = 0;
                        R(5) = 1121;
                        BL(0x801F1A1Cu, memset_800046B4);
                        R(3) = D_803A4080_1000;
                        R(4) = 0;
                        R(5) = 517;
                        BL(0x801F1A2Cu, memset_800046B4);
                        R(3) = D_803A39D8;
                        BL(0x801F1A34u, fn_801DD500);
                        NV_R(31, R(3));
                        R(3) = D_803A4080_1000;
                        BL(0x801F1A40u, fn_801DD520);
                        R(0) = R(31) |R(3);
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 8;
                            gm_set_u8(R(28) + 13, R(0));
                        } else {
                            R(0) = 6;
                            gm_set_u8(R(28) + 13, R(0));
                            R(3) = FN_DELETEFLUSHCALLBACK;
                            BL(0x801F1A5Cu, fn_801DCC70);
                        }
                    }
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    R(4) = 0;
                    BL(0x801F19DCu, BTA_DmSetVisibility_801FCFCC);
                    R(0) = 2;
                    gm_set_u8(R(28) + 13, R(0));
                } else if (!CR_BIT(ctx, 0)) {
                    BL(0x801F19ECu, hle_WUDiTerminateDevice);
                    gm_set_u8(R(28) + 13, R(3));
                }
            }
        }
    }
}

/* 0x801F1C80 fn_801F1C80 - called by: fn_801F3980, fn_801F59D0 */
static void wud_f1c80(GM_CTX) {
    R(8) = D_803A4080;
    R(5) = 0;
    R(7) = FN_801F1930;
    R(6) = 0;
    R(8) = D_803A4080_1000;
    OSSwitchFiberEx_801ACF50(ctx, base);
}

/* 0x801F32B0 WUDRegisterAllocator - called by: fn_801DDB50, fn_801DFB10 */
static void wud_WUDRegisterAllocator(GM_CTX) {
    I2_FN(0x801F32B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x801F32D0u, OSDisableInterrupts_801B1140);
    R(4) = D_803A3120;
    gm_set_u32(D_803A3120_6F4, R(30));
    gm_set_u32(D_803A3120_6F8, R(31));
    BL(0x801F32E4u, hle_OSRestoreInterrupts);
}

/* 0x801F3300 fn_801F3300 - called by: WPADGetWorkMemorySize */
static void wud_f3300(GM_CTX) {
    fn_801F8EC0(ctx, base);
}

/* 0x801F3530 WUDGetStatus - called by: fn_801DDB50, fn_801DEB70, fn_801DFB30, fn_801DFBD0 */
static void wud_WUDGetStatus(GM_CTX) {
    I2_FN(0x801F3530u);
    BL(0x801F3544u, OSDisableInterrupts_801B1140);
    R(4) = D_803A3120;
    NV_R(31, gm_u8(D_803A3120_708));
    BL(0x801F3554u, hle_OSRestoreInterrupts);
    R(3) = (uint32_t)(int8_t)R(31);
}

/* 0x801F3630 WUDSetHidConnCallback - called by: fn_801DFAF0 */
static void wud_WUDSetHidConnCallback(GM_CTX) {
    I2_FN(0x801F3630u);
    R(4) = 0x80340000u;
    NV_R(30, R(3));
    R(3) = D_80346764;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801F3658u, fn_801F6A70);
    BL(0x801F365Cu, OSDisableInterrupts_801B1140);
    R(4) = D_803A3120;
    NV_R(31, gm_u32(D_803A3120_4));
    gm_set_u32(D_803A3120_4, R(30));
    BL(0x801F3670u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801F3690 fn_801F3690 - called by: fn_801DFB00 */
static void wud_f3690(GM_CTX) {
    I2_FN(0x801F3690u);
    R(4) = 0x80340000u;
    NV_R(30, R(3));
    R(3) = D_80346780;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801F36B8u, fn_801F6A70);
    BL(0x801F36BCu, OSDisableInterrupts_801B1140);
    R(4) = D_803A3120;
    NV_R(31, gm_u32(D_803A3120_8));
    gm_set_u32(D_803A3120_8, R(30));
    BL(0x801F36D0u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801F3840 fn_801F3840 - called by: fn_801DFAC0 */
static void wud_f3840(GM_CTX) {
    R(3) = 1;
    R(4) = 0 - 1;
    R(5) = 0;
    R(6) = 1;
    hle_fn_801F36F0(ctx, base);
}

/* 0x801F3860 fn_801F3860 - called by: fn_801DDB50 */
static void wud_f3860(GM_CTX) {
    I2_FN(0x801F3860u);
    R(0) = 1;
    NV_R(30, 0);
    NV_R(29, D_803A3120);
    gm_set_u32(D_8042AB38, R(0));
    BL(0x801F3890u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(D_803A3120_708);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(D_803A3120_6E8);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(D_803A3120_C);
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) BL(0x801F38BCu, fn_801FD0A8);
            R(0) = 0;
            gm_set_u8(D_803A3120_6E8, R(0));
        }
        NV_R(30, 1);
    }
    R(3) = R(31);
    BL(0x801F38D0u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801F38F0 fn_801F38F0 - called by: fn_801DFAD0 */
static void wud_f38f0(GM_CTX) {
    I2_FN(0x801F38F0u);
    NV_R(30, 0);
    NV_R(29, D_803A3120);
    BL(0x801F3918u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(D_803A3120_708);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(D_803A3120_6E8);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(D_803A3120_C);
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) BL(0x801F3944u, fn_801FD0A8);
            R(0) = 0;
            gm_set_u8(D_803A3120_6E8, R(0));
        }
        NV_R(30, 1);
    }
    R(3) = R(31);
    BL(0x801F3958u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801F3980 fn_801F3980 - called by: fn_801DFAE0 */
static void wud_f3980(GM_CTX) {
    I2_FN(0x801F3980u);
    R(3) = D_803467B8;
    NV_R(31, 0);
    NV_R(30, D_803A3120);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801F39B4u, fn_801F6A70);
    BL(0x801F39B8u, OSDisableInterrupts_801B1140);
    NV_R(29, gm_u8(D_803A3120_708));
    NV_R(29, (uint32_t)(int8_t)R(29));
    BL(0x801F39C4u, hle_OSRestoreInterrupts);
    cr_cmp_u(ctx, 0, R(29), 0x3u);
    if (CR_BIT(ctx, 2)) {
        BL(0x801F39D0u, OSDisableInterrupts_801B1140);
        R(0) = gm_u8(D_803A3120_C);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x801F3A10u, hle_OSRestoreInterrupts);
            R(0) = 1;
        } else {
            R(0) = gm_u8(D_803A3120_D);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                BL(0x801F3A10u, hle_OSRestoreInterrupts);
                R(0) = 1;
            } else {
                R(0) = gm_u8(D_803A3120_F);
                cr_cmp_u(ctx, 0, R(0), 0x4u);
                if (!CR_BIT(ctx, 2)) {
                    BL(0x801F3A10u, hle_OSRestoreInterrupts);
                    R(0) = 1;
                } else {
                    R(0) = gm_u8(D_803A3120_10);
                    cr_cmp_u(ctx, 0, R(0), 0x6u);
                    if (!CR_BIT(ctx, 2)) {
                        BL(0x801F3A10u, hle_OSRestoreInterrupts);
                        R(0) = 1;
                    } else {
                        BL(0x801F3A04u, hle_OSRestoreInterrupts);
                        R(0) = 0;
                    }
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            BL(0x801F3A20u, OSDisableInterrupts_801B1140);
            R(0) = 1;
            gm_set_u8(D_803A3120_D, R(0));
            NV_R(31, R(3));
            R(3) = D_803A3120_710;
            BL(0x801F3A34u, hle_OSCreateAlarm);
            BL(0x801F3A38u, hle_OSGetTime);
            R(5) = 0x80000000u;
            R(0) = gm_u32(D_800000F8);
            R(6) = 0x10620000u;
            R(5) = R(3);
            R(9) = FN_801F1C80;
            R(3) = R(6) + 19923;
            R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
            R(0) = ((uint64_t)R(3) * R(0)) >> 32;
            R(6) = R(4);
            R(3) = D_803A3120_710;
            R(7) = 0;
            R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
            R(8) = (int32_t)R(0) * 20;
            BL(0x801F3A74u, OSSetPeriodicAlarm_801AB5B0);
            R(3) = R(31);
            BL(0x801F3A7Cu, hle_OSRestoreInterrupts);
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x801F3B90 fn_801F3B90 - called by: fn_801DDB50, fn_801DEB70, rt_wiimote.c */
static void wud_f3b90(GM_CTX) {
    I2_FN(0x801F3B90u);
    R(4) = 0x80340000u;
    NV_R(30, R(3));
    R(3) = D_80346804;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801F3BB8u, fn_801F6A70);
    BL(0x801F3BBCu, OSDisableInterrupts_801B1140);
    R(4) = D_803A3120;
    NV_R(31, gm_u32(D_803A3120_6EC));
    gm_set_u32(D_803A3120_6EC, R(30));
    BL(0x801F3BD0u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801F3BF0 fn_801F3BF0 - called by: fn_801DEB70, rt_wiimote.c */
static void wud_f3bf0(GM_CTX) {
    I2_FN(0x801F3BF0u);
    R(4) = 0x80340000u;
    NV_R(30, R(3));
    R(3) = D_80346820;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801F3C18u, fn_801F6A70);
    BL(0x801F3C1Cu, OSDisableInterrupts_801B1140);
    R(4) = D_803A3120;
    NV_R(31, gm_u32(D_803A3120_6F0));
    gm_set_u32(D_803A3120_6F0, R(30));
    BL(0x801F3C30u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801F4620 fn_801F4620 - called by: fn_801F0180, fn_801F02F0, fn_801F0B10, fn_801F1720, fn_801F5260, fn_801F6480 */
static void wud_f4620(GM_CTX) {
    I2_FN(0x801F4620u);
    NV_R(31, D_80345FB8);
    NV_R(30, D_803A3120);
    NV_R(29, R(3));
    BL(0x801F4654u, OSDisableInterrupts_801B1140);
    NV_R(28, R(3));
    R(3) = D_8034691C_44;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801F4664u, fn_801F6A70);
    R(3) = R(29);
    BL(0x801F466Cu, hle_WUDiGetDevInfo);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(29) + 86);
        R(3) = D_8034691C_5C;
        R(5) = gm_u8(R(29) + 64);
        R(6) = gm_u8(R(29) + 65);
        R(7) = gm_u8(R(29) + 66);
        R(8) = gm_u8(R(29) + 67);
        R(9) = gm_u8(R(29) + 68);
        R(10) = gm_u8(R(29) + 69);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801F46A0u, fn_801F6A70);
        R(3) = D_8034691C_94;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801F46ACu, fn_801F6A70);
        R(3) = R(29);
        R(4) = D_80346220;
        R(5) = 16;
        BL(0x801F46BCu, hle_memcmp__FPCvPCvUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int go1 = 0;
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            R(3) = R(29);
            R(4) = D_80346234;
            R(5) = 16;
            BL(0x801F46D4u, hle_memcmp__FPCvPCvUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(D_8042AB48);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) go1 = 1;
            }
        }
        if (go1) {
            R(3) = D_8034691C_B8;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801F46F4u, fn_801F6A70);
            R(4) = gm_u8(R(29) + 86);
            R(3) = D_8034691C_CC;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801F4704u, fn_801F6A70);
            R(3) = gm_u8(R(29) + 86);
            BL(0x801F470Cu, BTA_HhRemoveDev_801FF8B0);
        }
        R(3) = R(29) + 64;
        BL(0x801F4714u, BTA_DmRemoveDevice_801FD25C);
        R(0) = R(3);
        R(3) = D_8034691C_DC;
        R(4) = R(0) & 0xFFu;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801F4728u, fn_801F6A70);
        R(3) = gm_u8(R(29) + 91);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u8(D_803A3120_12);
            R(0) = R(3) - 1;
            gm_set_u8(D_803A3120_12, R(0));
        } else {
            cr_cmp_u(ctx, 0, R(3), 0x2u);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u8(D_803A3120_12);
                R(0) = R(3) - 1;
                gm_set_u8(D_803A3120_12, R(0));
            } else {
                R(0) = R(3) + 252;
                R(0) = R(0) & 0xFFu;
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 1)) {
                    R(3) = gm_u8(D_803A3120_13);
                    R(0) = R(3) - 1;
                    gm_set_u8(D_803A3120_13, R(0));
                } else {
                    R(3) = gm_u8(D_803A3120_12);
                    R(0) = R(3) - 1;
                    gm_set_u8(D_803A3120_12, R(0));
                }
            }
        }
        R(3) = R(29);
        R(4) = 0;
        R(5) = 96;
        BL(0x801F4778u, memset_800046B4);
    }
    R(3) = R(28);
    BL(0x801F4780u, hle_OSRestoreInterrupts);
}

/* 0x801F47A0 WUDiGetDevInfo - called by: fn_801F0B10, fn_801F1CA0, fn_801F44C0, fn_801F4620, fn_801F5260, fn_801F5CD0, fn_801F6030, fn_801F6480 */
static void wud_WUDiGetDevInfo(GM_CTX) {
    I2_FN(0x801F47A0u);
    NV_R(26, R(3));
    NV_R(29, D_803A3120);
    NV_R(28, 0);
    BL(0x801F47C8u, OSDisableInterrupts_801B1140);
    NV_R(27, R(3));
    NV_R(31, D_803A3120_124);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(26);
        R(5) = 6;
        BL(0x801F47E4u, hle_memcmp__FPCvPCvUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = (int32_t)R(30) * 96;
            R(3) = R(29) + R(0);
            NV_R(28, R(3) + 228);
            break;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 96);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 10);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, D_803A3120_4E4);
        NV_R(30, 0);
        for (;;) {
            R(3) = R(31);
            R(4) = R(26);
            R(5) = 6;
            BL(0x801F482Cu, hle_memcmp__FPCvPCvUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) break;
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 96);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 6);
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(27);
                BL(0x801F485Cu, hle_OSRestoreInterrupts);
                R(11) = R(1) + 32;
                R(3) = R(28);
                return;
            }
            GM_LOOP();
        }
        R(0) = (int32_t)R(30) * 96;
        R(3) = R(29) + R(0);
        NV_R(28, R(3) + 1188);
    }
    R(3) = R(27);
    BL(0x801F485Cu, hle_OSRestoreInterrupts);
    R(11) = R(1) + 32;
    R(3) = R(28);
}

/* 0x801F51A0 fn_801F51A0 - called by: fn_801DDB50, fn_801DFBD0 */
static void wud_f51a0(GM_CTX) {
    I2_FN(0x801F51A0u);
    NV_R(31, D_803A3120);
    BL(0x801F51BCu, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(D_803A3120_C);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(D_803A3120_D);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(D_803A3120_F);
            cr_cmp_u(ctx, 0, R(0), 0x4u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(D_803A3120_10);
                cr_cmp_u(ctx, 0, R(0), 0x6u);
                if (CR_BIT(ctx, 2)) {
                    BL(0x801F51F0u, hle_OSRestoreInterrupts);
                    R(3) = 0;
                    return;
                }
            }
        }
    }
    BL(0x801F51FCu, hle_OSRestoreInterrupts);
    R(3) = 1;
}

/* 0x801F62D0 fn_801F62D0 - called by: fn_801DDB50, fn_801E0700, fn_801E0E40 */
static void wud_f62d0(GM_CTX) {
    I2_FN(0x801F62D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) + 10;
        R(0) = (int32_t)R(0) * 70;
        R(5) = 6;
        R(3) = D_803A39D8;
        R(3) = R(3) + R(0);
        R(3) = R(3) + 1;
        BL(0x801F632Cu, hle_memcpy);
    } else {
        R(0) = R(3) + 10;
        R(0) = (int32_t)R(0) * 70;
        R(4) = 0;
        R(3) = D_803A39D8;
        R(5) = 70;
        R(3) = R(3) + R(0);
        R(3) = R(3) + 1;
        BL(0x801F6308u, memset_800046B4);
    }
    R(0) = 1;
    gm_set_u8(D_8042AB64, R(0));
}

/* 0x801F6350 fn_801F6350 - called by: fn_801E0700 */
static void wud_f6350(GM_CTX) {
    I2_FN(0x801F6350u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) + 10;
        R(0) = (int32_t)R(0) * 70;
        R(5) = 6;
        R(3) = D_803A39D8;
        R(3) = R(3) + R(0);
        R(3) = R(3) + 1;
        BL(0x801F638Cu, hle_memcmp__FPCvPCvUi);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    } else {
        R(3) = 0;
    }
}

/* 0x801F63B0 fn_801F63B0 - called by: fn_801DEB70 */
static void wud_f63b0(GM_CTX) {
    I2_FN(0x801F63B0u);
    R(0) = gm_u8(D_8042AB64);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_803A39D8;
        BL(0x801F63D4u, fn_801DD500);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            BL(0x801F63E4u, fn_801DCC70);
            R(0) = 0;
            gm_set_u8(D_8042AB64, R(0));
        }
    }
}


/* ================================================================== entries (runtime/hle_funcs.txt) */
#define A(i) GM_ARG(i)
GM_HLE_INT (WPADGetWorkMemorySize, A(0), 4) { wpad_WPADGetWorkMemorySize(GM_PASS); }
GM_HLE_INT (fn_801DFB30, A(0), 4) { wpad_dfb30(GM_PASS); }
GM_HLE_INT (WPADGetRadioSensitivity, A(0), 4) { wpad_WPADGetRadioSensitivity(GM_PASS); }
GM_HLE_INT (WPADGetSpeakerVolume, A(0), 4) { wpad_WPADGetSpeakerVolume(GM_PASS); }
GM_HLE_INT (fn_801DFBD0, A(0), 4) { wpad_dfbd0(GM_PASS); }
GM_HLE_INT (fn_801DFC40, A(0), 4) { wpad_dfc40(GM_PASS); }
GM_HLE_INT (fn_801DFD10, A(0), 4) { wpad_dfd10(GM_PASS); }
GM_HLE_INT (fn_801DFE00, A(0), 4) { wpad_dfe00(GM_PASS); }
GM_HLE_INT (fn_801E0700, A(0), 4) { wpad_e0700(GM_PASS); }
GM_HLE_INT (fn_801E0820, A(0), 4) { wpad_e0820(GM_PASS); }
GM_HLE_INT (fn_801E0CE0, A(0), 4) { wpad_e0ce0(GM_PASS); }
GM_HLE_INT (fn_801E0D30, A(0), 4) { wpad_e0d30(GM_PASS); }
GM_HLE_INT (fn_801E0E10, A(0), 4) { wpad_e0e10(GM_PASS); }
GM_HLE_INT (fn_801E0E40, A(0), 4) { wpad_e0e40(GM_PASS); }
GM_HLE_INT (WPADSetSpeakerVolume, A(0), 4) { wpad_WPADSetSpeakerVolume(GM_PASS); }
GM_HLE_INT (WPADProbe, A(0), 4) { wpad_WPADProbe(GM_PASS); }
GM_HLE_INT (fn_801E0FD0, A(0), 4) { wpad_e0fd0(GM_PASS); }
GM_HLE_INT (fn_801E1060, A(0), 4) { wpad_e1060(GM_PASS); }
GM_HLE_INT (fn_801E10F0, A(0), 4) { wpad_e10f0(GM_PASS); }
GM_HLE_INT (WPADIsDpdEnabled, A(0), 4) { wpad_WPADIsDpdEnabled(GM_PASS); }
GM_HLE_INT (fn_801E11A0, A(0), 4) { wpad_e11a0(GM_PASS); }
GM_HLE_INT (fn_801E1260, A(0), 4) { wpad_e1260(GM_PASS); }
GM_HLE_INT (fn_801E12C0, A(0), 4) { wpad_e12c0(GM_PASS); }
GM_HLE_INT (WPADControlMotor, A(0), 4) { wpad_WPADControlMotor(GM_PASS); }
GM_HLE_INT (WPADEnableMotor, A(0), 4) { wpad_WPADEnableMotor(GM_PASS); }
GM_HLE_INT (WPADIsMotorEnabled, A(0), 4) { wpad_WPADIsMotorEnabled(GM_PASS); }
GM_HLE_INT (fn_801E1630, A(0), 4) { wpad_e1630(GM_PASS); }
GM_HLE_INT (WPADSaveConfig, A(0), 4) { wpad_WPADSaveConfig(GM_PASS); }
GM_HLE_INT (fn_801E18D0, A(0), 4) { wpad_e18d0(GM_PASS); }
GM_HLE_INT (fn_801E19C0, A(0), 4) { wpad_e19c0(GM_PASS); }
GM_HLE_INT (fn_801E1B70, A(0), 4) { wpad_e1b70(GM_PASS); }
GM_HLE_INT (fn_801E1C90, A(0), 4) { wpad_e1c90(GM_PASS); }
GM_HLE_INT (fn_801E1DD0, A(0), 4) { wpad_e1dd0(GM_PASS); }
GM_HLE_INT (fn_801E1E20, A(0), 4) { wpad_e1e20(GM_PASS); }
GM_HLE_INT (fn_801E3420, A(0), 4) { wpad_e3420(GM_PASS); }
GM_HLE_INT (fn_801E3460, A(0), 4) { wpad_e3460(GM_PASS); }
GM_HLE_INT (IsBusyStream, A(0), 4) { wpad_IsBusyStream(GM_PASS); }
GM_HLE_INT (WPADCanSendStreamData, A(0), 4) { wpad_WPADCanSendStreamData(GM_PASS); }
GM_HLE_INT (fn_801E3680, A(0), 4) { wpad_e3680(GM_PASS); }
GM_HLE_INT (fn_801E3890, A(0), 4) { wpad_e3890(GM_PASS); }
GM_HLE_INT (fn_801E38D0, A(0), 4) { wpad_e38d0(GM_PASS); }
GM_HLE_INT (fn_801E3920, A(0), 4) { wpad_e3920(GM_PASS); }
GM_HLE_INT (fn_801E3980, A(0), 4) { wpad_e3980(GM_PASS); }
GM_HLE_INT (fn_801E39C0, A(0), 4) { wpad_e39c0(GM_PASS); }
GM_HLE_INT (fn_801E4A40, A(0), 4) { wpad_e4a40(GM_PASS); }
GM_HLE_INT (fn_801E4C50, A(0), 4) { wpad_e4c50(GM_PASS); }
GM_HLE_INT (fn_801E4EC0, A(0), 4) { wpad_e4ec0(GM_PASS); }
GM_HLE_INT (fn_801E5080, A(0), 4) { wpad_e5080(GM_PASS); }
GM_HLE_INT (fn_801E5240, A(0), 4) { wpad_e5240(GM_PASS); }
GM_HLE_INT (WPADiClearQueue, A(0), 4) { wpad_WPADiClearQueue(GM_PASS); }
GM_HLE_INT (fn_801E5450, A(0), 4) { wpad_e5450(GM_PASS); }
GM_HLE_INT (fn_801E5460, A(0), 4) { wpad_e5460(GM_PASS); }
GM_HLE_INT (fn_801E55C0, A(0), 4) { wpad_e55c0(GM_PASS); }
GM_HLE_INT (fn_801E60B0, A(0), 4) { wpad_e60b0(GM_PASS); }
GM_HLE_INT (fn_801E65F0, A(0), 4) { wpad_e65f0(GM_PASS); }
GM_HLE_INT (fn_801E6A30, A(0), 4) { wpad_e6a30(GM_PASS); }
GM_HLE_INT (fn_801E6BE0, A(0), 4) { wpad_e6be0(GM_PASS); }
GM_HLE_INT (fn_801E6D10, A(0), 4) { wpad_e6d10(GM_PASS); }
GM_HLE_INT (fn_801E7050, A(0), 4) { wpad_e7050(GM_PASS); }
GM_HLE_INT (fn_801E7380, A(0), 4) { wpad_e7380(GM_PASS); }
GM_HLE_INT (fn_801E74C0, A(0), 4) { wpad_e74c0(GM_PASS); }
GM_HLE_INT (fn_801E7960, A(0), 4) { wpad_e7960(GM_PASS); }
GM_HLE_INT (fn_801E7BE0, A(0), 4) { wpad_e7be0(GM_PASS); }
GM_HLE_INT (fn_801E80B0, A(0), 4) { wpad_e80b0(GM_PASS); }
GM_HLE_INT (fn_801E8270, A(0), 4) { wpad_e8270(GM_PASS); }
GM_HLE_INT (fn_801E82D0, A(0), 4) { wpad_e82d0(GM_PASS); }
GM_HLE_INT (fn_801E83E0, A(0), 4) { wpad_e83e0(GM_PASS); }
GM_HLE_INT (fn_801E8700, A(0), 4) { wpad_e8700(GM_PASS); }
GM_HLE_INT (fn_801E8850, A(0), 4) { wpad_e8850(GM_PASS); }
GM_HLE_INT (fn_801E8A30, A(0), 4) { wpad_e8a30(GM_PASS); }
GM_HLE_INT (fn_801E8DD0, A(0), 4) { wpad_e8dd0(GM_PASS); }
GM_HLE_INT (fn_801E8EE0, A(0), 4) { wpad_e8ee0(GM_PASS); }
GM_HLE_INT (fn_801E9290, A(0), 4) { wpad_e9290(GM_PASS); }
GM_HLE_INT (fn_801E93B0, A(0), 4) { wpad_e93b0(GM_PASS); }
GM_HLE_INT (fn_801E9570, A(0), 4) { wpad_e9570(GM_PASS); }
GM_HLE_INT (fn_801E9720, A(0), 4) { wpad_e9720(GM_PASS); }
GM_HLE_INT (fn_801E9730, A(0), 4) { wpad_e9730(GM_PASS); }
GM_HLE_INT (fn_801E9E20, A(0), 4) { wpad_e9e20(GM_PASS); }
GM_HLE_INT (fn_801EA520, A(0), 4) { wpad_ea520(GM_PASS); }
GM_HLE_INT (fn_801EA7F0, A(0), 4) { wpad_ea7f0(GM_PASS); }
GM_HLE_INT (fn_801EA820, A(0), 4) { wpad_ea820(GM_PASS); }
GM_HLE_INT (fn_801EA8F0, A(0), 4) { wpad_ea8f0(GM_PASS); }
GM_HLE_INT (KPADSetPosParam, A(0), 4) { kpad_KPADSetPosParam(GM_PASS); }
GM_HLE_INT (fn_801EA960, A(0), 4) { kpad_ea960(GM_PASS); }
GM_HLE_INT (fn_801EA980, A(0), 4) { kpad_ea980(GM_PASS); }
GM_HLE_INT (fn_801EA9A0, A(0), 4) { kpad_ea9a0(GM_PASS); }
GM_HLE_INT (fn_801EA9C0, A(0), 4) { kpad_ea9c0(GM_PASS); }
GM_HLE_INT (fn_801EAB90, A(0), 4) { kpad_eab90(GM_PASS); }
GM_HLE_INT (fn_801EAD30, A(0), 4) { kpad_ead30(GM_PASS); }
GM_HLE_INT (fn_801EADD0, A(0), 4) { kpad_eadd0(GM_PASS); }
GM_HLE_INT (fn_801EAE90, A(0), 4) { kpad_eae90(GM_PASS); }
GM_HLE_INT (fn_801EB030, A(0), 4) { kpad_eb030(GM_PASS); }
GM_HLE_INT (fn_801EB160, A(0), 4) { kpad_eb160(GM_PASS); }
GM_HLE_INT (fn_801EB5C0, A(0), 4) { kpad_eb5c0(GM_PASS); }
GM_HLE_INT (fn_801EB7B0, A(0), 4) { kpad_eb7b0(GM_PASS); }
GM_HLE_INT (fn_801EB9E0, A(0), 4) { kpad_eb9e0(GM_PASS); }
GM_HLE_INT (fn_801EBBA0, A(0), 4) { kpad_ebba0(GM_PASS); }
GM_HLE_INT (fn_801EBD20, A(0), 4) { kpad_ebd20(GM_PASS); }
GM_HLE_INT (fn_801EC2F0, A(0), 4) { kpad_ec2f0(GM_PASS); }
GM_HLE_INT (fn_801EC770, A(0), 4) { kpad_ec770(GM_PASS); }
GM_HLE_INT (fn_801EC8A0, A(0), 4) { kpad_ec8a0(GM_PASS); }
GM_HLE_INT (fn_801ECAD0, A(0), 4) { kpad_ecad0(GM_PASS); }
GM_HLE_INT (fn_801ED3A0, A(0), 4) { kpad_ed3a0(GM_PASS); }
GM_HLE_INT (fn_801ED3B0, A(0), 4) { kpad_ed3b0(GM_PASS); }
GM_HLE_INT (fn_801ED3C0, A(0), 4) { kpad_ed3c0(GM_PASS); }
GM_HLE_INT (fn_801EDAF0, A(0), 4) { kpad_edaf0(GM_PASS); }
GM_HLE_INT (fn_801EDF40, A(0), 4) { kpad_edf40(GM_PASS); }
GM_HLE_INT (fn_801EE0B0, A(0), 4) { kpad_ee0b0(GM_PASS); }
GM_HLE_INT (fn_801EE110, A(0), 4) { kpad_ee110(GM_PASS); }
GM_HLE_INT (fn_801EE130, A(0), 4) { kpad_ee130(GM_PASS); }
GM_HLE_INT (KPADDisableDPD, A(0), 4) { kpad_KPADDisableDPD(GM_PASS); }
GM_HLE_INT (fn_801EE170, A(0), 4) { kpad_ee170(GM_PASS); }
GM_HLE_INT (fn_801EE190, A(0), 4) { kpad_ee190(GM_PASS); }
GM_HLE_INT (fn_801EE230, A(0), 4) { kpad_ee230(GM_PASS); }
GM_HLE_INT (fn_801EFEF0, A(0), 4) { wud_efef0(GM_PASS); }
GM_HLE_INT (fn_801F07B0, A(0), 4) { wud_f07b0(GM_PASS); }
GM_HLE_INT (fn_801F0830, A(0), 4) { wud_f0830(GM_PASS); }
GM_HLE_INT (fn_801F08C0, A(0), 4) { wud_f08c0(GM_PASS); }
GM_HLE_INT (fn_801F0940, A(0), 4) { wud_f0940(GM_PASS); }
GM_HLE_INT (DeleteFlushCallback, A(0), 4) { wud_DeleteFlushCallback(GM_PASS); }
GM_HLE_INT (WUDiTerminateDevice, A(0), 4) { wud_WUDiTerminateDevice(GM_PASS); }
GM_HLE_INT (fn_801F1720, A(0), 4) { wud_f1720(GM_PASS); }
GM_HLE_INT (fn_801F1930, A(0), 4) { wud_f1930(GM_PASS); }
GM_HLE_INT (fn_801F1C80, A(0), 4) { wud_f1c80(GM_PASS); }
GM_HLE_INT (WUDRegisterAllocator, A(0), 4) { wud_WUDRegisterAllocator(GM_PASS); }
GM_HLE_INT (fn_801F3300, A(0), 4) { wud_f3300(GM_PASS); }
GM_HLE_INT (WUDGetStatus, A(0), 4) { wud_WUDGetStatus(GM_PASS); }
GM_HLE_INT (WUDSetHidConnCallback, A(0), 4) { wud_WUDSetHidConnCallback(GM_PASS); }
GM_HLE_INT (fn_801F3690, A(0), 4) { wud_f3690(GM_PASS); }
GM_HLE_INT (fn_801F3840, A(0), 4) { wud_f3840(GM_PASS); }
GM_HLE_INT (fn_801F3860, A(0), 4) { wud_f3860(GM_PASS); }
GM_HLE_INT (fn_801F38F0, A(0), 4) { wud_f38f0(GM_PASS); }
GM_HLE_INT (fn_801F3980, A(0), 4) { wud_f3980(GM_PASS); }
GM_HLE_INT (fn_801F3B90, A(0), 4) { wud_f3b90(GM_PASS); }
GM_HLE_INT (fn_801F3BF0, A(0), 4) { wud_f3bf0(GM_PASS); }
GM_HLE_INT (fn_801F4620, A(0), 4) { wud_f4620(GM_PASS); }
GM_HLE_INT (WUDiGetDevInfo, A(0), 4) { wud_WUDiGetDevInfo(GM_PASS); }
GM_HLE_INT (fn_801F51A0, A(0), 4) { wud_f51a0(GM_PASS); }
GM_HLE_INT (fn_801F62D0, A(0), 4) { wud_f62d0(GM_PASS); }
GM_HLE_INT (fn_801F6350, A(0), 4) { wud_f6350(GM_PASS); }
GM_HLE_INT (fn_801F63B0, A(0), 4) { wud_f63b0(GM_PASS); }
