/* gm_nw4r_snd_core.c - nw4r snd, the sound engine (0x802605D0-0x802856F0): what was not native yet
 * of the AX manager and the AX voices (the DSP voices, ADPCM, the aux effects' hooks), the effects
 * (FxReverb / FxDelay / FxChorus), the sounds (BasicSound and its SeqSound / StrmSound / WaveSound),
 * the players (SoundPlayer, SoundArchivePlayer, SeqPlayer and its tracks, the MML parser,
 * StrmPlayer, WsdPlayer), the sound archive and its files (SoundArchive, the archive / bank / wave /
 * sequence / stream file readers, the DVD / memory / NAND archives and the loader), the heaps and
 * instance pools, the 3D sound (Sound3DActor / Manager / Listener / Calculator), the remote
 * speakers, the task thread and the sound thread, the channels and voices, the LFO, the envelope
 * and the biquad filter (track B, gm.h, docs/DECOMP.md; STOCK.md stage 7; HANDOFF_lib-snd.md). The
 * other functions of the range stay where they are: the older natives in gm_nw4r_g3d.c (its bulk
 * conversion of the library: 432 of the range's 849 functions).
 *
 * Names: the symbol map's (config/symbols.txt) where it has them; the rest by address
 * (nsnd_<5 hex>), each with what it calls. NSMBW-Decomp has no nw4r snd source and the symbol map
 * names few of these, so the section headers are the class of the last named function at or before
 * each block (nw4r snd's objects are linked file by file, in the order of their source files'
 * names): an unnamed function's class is by address, not proven. Data addresses are #defines named
 * from the symbol map, the vtables by their functions' class, the strings by their text, the rest
 * D_<address> with their section; float constants from the DOL as F_<value> (D_ for doubles). Field
 * offsets stay numbers.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos: if / else, switch for the jump tables, for (;;) loops with GM_LOOP() on
 * every edge the PowerPC code branches back on, do { } while (0) blocks for merge points, a skip
 * flag where a jump leaves two constructs at once). Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1),
 * as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */

/* ---- addresses: functions, vtables, strings, data */
#define D_10624DD3                           0x10624DD3u /* (by use) */
#define D_24924925                           0x24924925u /* (by use) */
#define D_2AAAAAAB                           0x2AAAAAABu /* (by use) */
#define D_431BDE83                           0x431BDE83u /* (by use) */
#define D_7FFFFFFF                           0x7FFFFFFFu /* (by use) */
#define D_800000F8                           0x800000F8u /* (by use) */
#define FN_80260800                          0x80260800u /* fn_80260800 (a function) */
#define FN_802608D0                          0x802608D0u /* fn_802608D0 (a function) */
#define FN_80261190                          0x80261190u /* fn_80261190 (a function) */
#define FN_80261740                          0x80261740u /* fn_80261740 (a function) */
#define FN_80261BF0                          0x80261BF0u /* fn_80261BF0 (a function) */
#define FN_802626F0                          0x802626F0u /* fn_802626F0 (a function) */
#define FN_80267CC0                          0x80267CC0u /* fn_80267CC0 (a function) */
#define FN_80268CF0                          0x80268CF0u /* fn_80268CF0 (a function) */
#define FN_80270A10                          0x80270A10u /* fn_80270A10 (a function) */
#define FN_80270A60                          0x80270A60u /* fn_80270A60 (a function) */
#define FN_80270C20                          0x80270C20u /* fn_80270C20 (a function) */
#define FN_802726D0                          0x802726D0u /* fn_802726D0 (a function) */
#define FN_80277850                          0x80277850u /* fn_80277850 (a function) */
#define FN_80277870                          0x80277870u /* fn_80277870 (a function) */
#define FN_802778D0                          0x802778D0u /* fn_802778D0 (a function) */
#define FN_802778F0                          0x802778F0u /* fn_802778F0 (a function) */
#define FN_80277950                          0x80277950u /* fn_80277950 (a function) */
#define FN_80277970                          0x80277970u /* fn_80277970 (a function) */
#define FN_8027A4F0                          0x8027A4F0u /* fn_8027A4F0 (a function) */
#define FN_8027A5F0                          0x8027A5F0u /* fn_8027A5F0 (a function) */
#define FN_8027A610                          0x8027A610u /* fn_8027A610 (a function) */
#define FN_8027AB90                          0x8027AB90u /* fn_8027AB90 (a function) */
#define FN_8027B6B0                          0x8027B6B0u /* fn_8027B6B0 (a function) */
#define FN_8027B850                          0x8027B850u /* fn_8027B850 (a function) */
#define FN_8027B960                          0x8027B960u /* fn_8027B960 (a function) */
#define FN_8027C910                          0x8027C910u /* fn_8027C910 (a function) */
#define FN_8027FEE0                          0x8027FEE0u /* fn_8027FEE0 (a function) */
#define FN_80280600                          0x80280600u /* fn_80280600 (a function) */
#define FN_80285500                          0x80285500u /* fn_80285500 (a function) */
#define D_802F9028                           0x802F9028u /* (.rodata) */
#define D_802F9854                           0x802F9854u /* (.rodata) */
#define D_802F9D18                           0x802F9D18u /* (.rodata) */
#define STR_802FA0BC                         0x802FA0BCu /* "?B" */
#define D_802FA788                           0x802FA788u /* (.rodata) */
#define D_802FC700                           0x802FC700u /* (.rodata) */
#define VT_8034EAD0                          0x8034EAD0u /* a vtable (its functions unnamed) */
#define VT_8034EAF0                          0x8034EAF0u /* a vtable (its functions unnamed) */
#define VT_8034EB18                          0x8034EB18u /* a vtable (its functions unnamed) */
#define VT_8034EB40                          0x8034EB40u /* a vtable (its functions unnamed) */
#define VT_8034EB68                          0x8034EB68u /* a vtable (its functions unnamed) */
#define VT_8034EB90                          0x8034EB90u /* a vtable (its functions unnamed) */
#define VT_8034EBB8                          0x8034EBB8u /* a vtable (its functions unnamed) */
#define VT_8034EBE0                          0x8034EBE0u /* a vtable (its functions unnamed) */
#define VT_8034EC08                          0x8034EC08u /* a vtable (its functions unnamed) */
#define VT_8034EC30                          0x8034EC30u /* a vtable (its functions unnamed) */
#define VT_8034EF08                          0x8034EF08u /* a vtable (its functions unnamed) */
#define VT_8034EF68                          0x8034EF68u /* a vtable (its functions unnamed) */
#define VT_8034EF88                          0x8034EF88u /* a vtable (its functions unnamed) */
#define VT_8034EF98                          0x8034EF98u /* a vtable (its functions unnamed) */
#define VT_8034F050                          0x8034F050u /* a vtable (its functions unnamed) */
#define VT_8034F0F8                          0x8034F0F8u /* a vtable (its functions unnamed) */
#define VT_8034F148                          0x8034F148u /* a vtable (its functions unnamed) */
#define VT_8034F1A0                          0x8034F1A0u /* a vtable (its functions unnamed) */
#define VT_8034F1E8                          0x8034F1E8u /* a vtable (its functions unnamed) */
#define VT_8034F274                          0x8034F274u /* a vtable (its functions unnamed) */
#define D_803FC500                           0x803FC500u /* (.bss) */
#define D_803FC600                           0x803FC600u /* (.bss) */
#define D_803FC800                           0x803FC800u /* (.bss) */
#define D_803FC810                           0x803FC810u /* (.bss) */
#define D_803FC91C                           0x803FC91Cu /* (.bss) */
#define D_803FC948                           0x803FC948u /* (.bss) */
#define D_803FC958                           0x803FC958u /* (.bss) */
#define D_803FC978                           0x803FC978u /* (.bss) */
#define D_803FC984                           0x803FC984u /* (.bss) */
#define D_803FCC68                           0x803FCC68u /* (.bss) */
#define D_803FCCA0                           0x803FCCA0u /* (.bss) */
#define D_803FCCB0                           0x803FCCB0u /* (.bss) */
#define D_80412BE0                           0x80412BE0u /* (.bss) */
#define D_80412BF0                           0x80412BF0u /* (.bss) */
#define D_8042ACD8                           0x8042ACD8u /* (.sbss) */
#define D_8042ACDC                           0x8042ACDCu /* (.sbss) */
#define D_8042ACE0                           0x8042ACE0u /* (.sbss) */
#define D_8042ACE4                           0x8042ACE4u /* (.sbss) */
#define D_8042ACE8                           0x8042ACE8u /* (.sbss) */
#define D_8042ACEC                           0x8042ACECu /* (.sbss) */
#define D_8042ACED                           0x8042ACEDu /* (.sbss) */
#define D_8042ACF0                           0x8042ACF0u /* (.sbss) */
#define D_8042AD00                           0x8042AD00u /* (.sbss) */
#define D_8042AD08                           0x8042AD08u /* (.sbss) */
#define D_8042AD10                           0x8042AD10u /* (.sbss) */
#define D_8042AD20                           0x8042AD20u /* (.sbss) */
#define D_8042AD24                           0x8042AD24u /* (.sbss) */
#define D_8042AD38                           0x8042AD38u /* (.sbss) */
#define D_8042AD40                           0x8042AD40u /* (.sbss) */
#define D_8042AD48                           0x8042AD48u /* (.sbss) */
#define D_8042AD70                           0x8042AD70u /* (.sbss) */
#define D_81020409                           0x81020409u /* (by use) */

/* ---- float constants (.sdata2) */
#define F_0_E7D8                             0x8042E7D8u /* 0.0 */
#define F_1_E7DC                             0x8042E7DCu /* 1.0 */
#define F_32000                              0x8042E7F0u /* 32000.0 */
#define F_1_33333                            0x8042E7F4u /* 1.3333333730697632 */
#define F_1_E7F8                             0x8042E7F8u /* 1.0 */
#define F_65535_E808                         0x8042E808u /* 65535.0 */
#define F_0_E80C                             0x8042E80Cu /* 0.0 */
#define F_65536                              0x8042E810u /* 65536.0 */
#define F_32767                              0x8042E814u /* 32767.0 */
#define F_0_E84C                             0x8042E84Cu /* 0.0 */
#define F_2_E860                             0x8042E860u /* 2.0 */
#define F_10_E8C0                            0x8042E8C0u /* 10.0 */
#define F_0_5_E8C4                           0x8042E8C4u /* 0.5 */
#define F_1_E8C8                             0x8042E8C8u /* 1.0 */
#define F_0_E8CC                             0x8042E8CCu /* 0.0 */
#define F_50_E8D0                            0x8042E8D0u /* 50.0 */
#define F_0_1_E8D4                           0x8042E8D4u /* 0.10000000149011612 */
#define F_2_E8D8                             0x8042E8D8u /* 2.0 */
#define F_0_99_E8DC                          0x8042E8DCu /* 0.9900000095367432 */
#define F_10_E8E0                            0x8042E8E0u /* 10.0 */
#define F_0_5_E8E4                           0x8042E8E4u /* 0.5 */
#define F_1_E8E8                             0x8042E8E8u /* 1.0 */
#define F_0_E8EC                             0x8042E8ECu /* 0.0 */
#define F_50_E8F0                            0x8042E8F0u /* 50.0 */
#define F_0_1_E8F4                           0x8042E8F4u /* 0.10000000149011612 */
#define F_2_E8F8                             0x8042E8F8u /* 2.0 */
#define F_0_99_E8FC                          0x8042E8FCu /* 0.9900000095367432 */
#define F_160                                0x8042E918u /* 160.0 */
#define F_0_4_E91C                           0x8042E91Cu /* 0.4000000059604645 */
#define F_1_E920                             0x8042E920u /* 1.0 */
#define F_0_04                               0x8042E924u /* 0.03999999910593033 */
#define F_0_99_E928                          0x8042E928u /* 0.9900000095367432 */
#define F_0_E92C                             0x8042E92Cu /* 0.0 */
#define F_0_02_E950                          0x8042E950u /* 0.019999999552965164 */
#define F_3_E954                             0x8042E954u /* 3.0 */
#define F_0_6_E958                           0x8042E958u /* 0.6000000238418579 */
#define F_0_4_E95C                           0x8042E95Cu /* 0.4000000059604645 */
#define F_0_1_E960                           0x8042E960u /* 0.10000000149011612 */
#define F_1_E964                             0x8042E964u /* 1.0 */
#define F_0_E968                             0x8042E968u /* 0.0 */
#define F_0_02_E970                          0x8042E970u /* 0.019999999552965164 */
#define F_3_E974                             0x8042E974u /* 3.0 */
#define F_0_6_E978                           0x8042E978u /* 0.6000000238418579 */
#define F_0_4_E97C                           0x8042E97Cu /* 0.4000000059604645 */
#define F_1_E980                             0x8042E980u /* 1.0 */
#define F_0_E984                             0x8042E984u /* 0.0 */
#define F_0_02_E988                          0x8042E988u /* 0.019999999552965164 */
#define F_3_E98C                             0x8042E98Cu /* 3.0 */
#define F_0_6_E990                           0x8042E990u /* 0.6000000238418579 */
#define F_0_4_E994                           0x8042E994u /* 0.4000000059604645 */
#define F_1_E998                             0x8042E998u /* 1.0 */
#define F_0_E99C                             0x8042E99Cu /* 0.0 */
#define F_1_E9F0                             0x8042E9F0u /* 1.0 */
#define F_0_E9F4                             0x8042E9F4u /* 0.0 */
#define F_60000                              0x8042EA00u /* 60000.0 */
#define F_1_EA08                             0x8042EA08u /* 1.0 */
#define F_0_EA0C                             0x8042EA0Cu /* 0.0 */
#define F_127_EA10                           0x8042EA10u /* 127.0 */
#define F_0_0078125                          0x8042EA14u /* 0.0078125 */
#define F_63_EA18                            0x8042EA18u /* 63.0 */
#define F_M1_EA1C                            0x8042EA1Cu /* -1.0 */
#define F_2_EA20                             0x8042EA20u /* 2.0 */
#define F_0_00390625                         0x8042EA38u /* 0.00390625 */
#define F_1_EA3C                             0x8042EA3Cu /* 1.0 */
#define F_0_EA40                             0x8042EA40u /* 0.0 */
#define F_0_03125                            0x8042EA58u /* 0.03125 */
#define F_65535_EA5C                         0x8042EA5Cu /* 65535.0 */
#define F_M3_14159                           0x8042EA60u /* -3.1415927410125732 */
#define F_M0_5                               0x8042EA64u /* -0.5 */
#define F_3_14159                            0x8042EA68u /* 3.1415927410125732 */
#define F_M1_5708                            0x8042EA6Cu /* -1.5707963705062866 */
#define F_M1_EA70                            0x8042EA70u /* -1.0 */
#define F_0_5_EA74                           0x8042EA74u /* 0.5 */
#define F_1_5708                             0x8042EA78u /* 1.5707963705062866 */
#define F_M2                                 0x8042EA7Cu /* -2.0 */
#define F_0_EA8C                             0x8042EA8Cu /* 0.0 */
#define F_1_EA90                             0x8042EA90u /* 1.0 */
#define F_0_EAD0                             0x8042EAD0u /* 0.0 */
#define F_1_EAE8                             0x8042EAE8u /* 1.0 */
#define F_127_EAEC                           0x8042EAECu /* 127.0 */
#define F_63_EAF0                            0x8042EAF0u /* 63.0 */
#define F_0_EAF8                             0x8042EAF8u /* 0.0 */
#define F_1_EB08                             0x8042EB08u /* 1.0 */
#define F_0_EB0C                             0x8042EB0Cu /* 0.0 */
#define F_M0_12                              0x8042EB10u /* -0.11999999731779099 */
#define F_0_88                               0x8042EB14u /* 0.8799999952316284 */
#define F_0_5_EB18                           0x8042EB18u /* 0.5 */
#define F_1_12                               0x8042EB1Cu /* 1.1200000047683716 */
#define F_0_85                               0x8042EB20u /* 0.8500000238418579 */
#define F_0_15                               0x8042EB24u /* 0.1499999761581421 */
#define F_2_EB28                             0x8042EB28u /* 2.0 */
#define F_0_35                               0x8042EB2Cu /* 0.3500000238418579 */
#define F_1_EB78                             0x8042EB78u /* 1.0 */
#define F_0_EB7C                             0x8042EB7Cu /* 0.0 */
#define F_63_EB80                            0x8042EB80u /* 63.0 */
#define F_0_015625                           0x8042EB84u /* 0.015625 */
#define F_127_EB88                           0x8042EB88u /* 127.0 */

/* ---- double constants (.sdata2) */
#define D_I2F_SIGNED_E7E0                    0x8042E7E0u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_E800                    0x8042E800u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_E850                    0x8042E850u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_E858                    0x8042E858u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_E9F8                    0x8042E9F8u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_EA28                  0x8042EA28u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_EA30                    0x8042EA30u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_EA48                  0x8042EA48u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_EA50                    0x8042EA50u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_EAD8                    0x8042EAD8u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_EAE0                  0x8042EAE0u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_EB00                    0x8042EB00u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_EB90                    0x8042EB90u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_EB98                  0x8042EB98u /* the uint -> double magic (0x4330000000000000) */

/* ================================================================== nw4r snd before AxVoice_SetADPCM (by address: the AX manager and the effects, by use) */

/* 0x80260800: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void nsnd_60800(GM_CTX) {
    I2_FN(0x80260800u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8026082Cu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026083Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802608D0: calls __destroy_arr, nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame
 * */
static void nsnd_608d0(GM_CTX) {
    I2_FN(0x802608D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(FN_80260800);
        R(5) = 12;
        R(4) = FN_80260800;
        R(6) = 3;
        R(3) = R(3) + 180;
        BL(0x8026090Cu, __destroy_arr_802DCA98);
        { uint32_t a_ = R(30); R(3) = a_ + 0x8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8026091Cu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026092Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80260950: calls memset, DCFlushRange, OSDisableInterrupts, AXFXGetHooks, fn_801A0E10,
 * fn_801A0E30, fn_801A0CA0, fn_801A0D10, fn_801A0D80, fn_801A1FD0, OSRestoreInterrupts; a 32-byte
 * frame */
static void nsnd_60950(GM_CTX) {
    I2_FN(0x80260950u);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 24);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, GM_HA(D_803FC500));
        R(4) = 0;
        R(3) = D_803FC500;
        R(5) = 256;
        BL(0x8026098Cu, memset_800046B4);
        R(3) = R(31) - 15104;
        R(4) = 256;
        BL(0x80260998u, hle_DCFlushRange);
        R(0) = R(31) - 15104;
        gm_set_u32(R(29) + 4, R(0));
        NV_R(30, R(1) + 8);
        BL(0x802609A8u, OSDisableInterrupts_801B1140);
        gm_set_u32(R(1) + 8, R(3));
        R(3) = R(29) + 216;
        R(4) = R(29) + 228;
        BL(0x802609B8u, AXFXGetHooks_801A0DF0);
        R(3) = R(29) + 220;
        R(4) = R(29) + 232;
        BL(0x802609C4u, fn_801A0E10);
        R(3) = R(29) + 224;
        R(4) = R(29) + 236;
        BL(0x802609D0u, fn_801A0E30);
        R(3) = 0;
        R(4) = 0;
        BL(0x802609DCu, fn_801A0CA0);
        R(3) = 0;
        R(4) = 0;
        BL(0x802609E8u, fn_801A0D10);
        R(3) = 0;
        R(4) = 0;
        BL(0x802609F4u, fn_801A0D80);
        R(3) = GM_HA(FN_80261190);
        R(3) = FN_80261190;
        BL(0x80260A00u, fn_801A1FD0);
        gm_set_u32(R(29) + 20, R(3));
        NV_R(31, GM_HA(D_803FC600));
        R(3) = D_803FC600;
        R(4) = 0;
        R(5) = 512;
        BL(0x80260A18u, memset_800046B4);
        R(7) = R(31) - 14848;
        R(6) = D_8042ACDC;
        R(5) = D_8042ACE0;
        R(4) = D_8042ACE4;
        R(3) = D_8042ACE8;
        R(0) = D_8042ACD8;
        gm_set_u32(R(7) + 4, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        R(0) = 1;
        gm_set_u32(R(7) + 8, R(6));
        gm_set_u32(R(7) + 12, R(5));
        gm_set_u32(R(7) + 16, R(4));
        gm_set_u32(R(7) + 20, R(3));
        gm_set_u8(R(29) + 24, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(1) + 8);
            BL(0x80260A5Cu, hle_OSRestoreInterrupts);
        }
    }
}

/* 0x80260ED0: calls OSDisableInterrupts, fn_80229160, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_60ed0(GM_CTX) {
    I2_FN(0x80260ED0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80260EF8u, OSDisableInterrupts_801B1140);
    gm_set_u32(R(30) + 8, R(31));
    R(0) = R(29) + 12;
    NV_R(31, R(3));
    R(5) = R(30);
    gm_set_u32(R(1) + 8, R(0));
    R(3) = R(29) + 8;
    R(4) = R(1) + 8;
    BL(0x80260F18u, hle_fn_80229160);
    R(3) = R(31);
    BL(0x80260F20u, hle_OSRestoreInterrupts);
}

/* 0x80260F40: calls OSDisableInterrupts, nw4r::ut::detail::LinkListImpl::Erase,
 * OSRestoreInterrupts; a 32-byte frame */
static void nsnd_60f40(GM_CTX) {
    I2_FN(0x80260F40u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80260F64u, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    R(4) = R(30);
    R(3) = R(29) + 8;
    BL(0x80260F74u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(3) = R(31);
    BL(0x80260F7Cu, hle_OSRestoreInterrupts);
}

/* 0x80260FA0: calls OSDisableInterrupts, fn_801A18A0, fn_80282EF0, fn_80283530,
 * OSRestoreInterrupts; virtual calls; a 48-byte frame */
static void nsnd_60fa0(GM_CTX) {
    I2_FN(0x80260FA0u);
    R(0) = gm_u32(R(3) + 0);
    NV_R(25, R(3));
    NV_R(26, R(4));
    if (CMPS(R(0), R(4)) != 0) {
        BL(0x80260FCCu, OSDisableInterrupts_801B1140);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        gm_set_u32(R(25) + 0, R(26));
        NV_R(31, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            BL(0x80261000u, fn_801A18A0);
        } else {
            if (CMPS(R(26), 1) == 0) {
                R(3) = 1;
                BL(0x8026100Cu, fn_801A18A0);
            } else {
                if (CMPS(R(26), 2) == 0) {
                    R(3) = 2;
                    BL(0x80261018u, fn_801A18A0);
                } else {
                    if (CMPS(R(26), 3) == 0) {
                        R(3) = 0;
                        BL(0x80261024u, fn_801A18A0);
                    }
                }
            }
        }
        BL(0x80261028u, hle_fn_80282EF0);
        R(4) = 16;
        BL(0x80261030u, hle_fn_80283530);
        NV_R(28, R(25) + 180);
        NV_R(27, 0);
        for (;;) {
            NV_R(30, gm_u32(R(28) + 4));
            NV_R(29, R(28) + 4);
            for (;;) {
                if (CMPU(R(30), R(29)) != 0) {
                    GM_LOOP();
                    R(12) = gm_u32(R(30) - 4);
                    R(3) = R(30) - 4;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80261058u; ppc_call_indirect(ctx, base, ctx->ctr);
                    NV_R(30, gm_u32(R(30) + 0));
                } else {
                    break;
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(28, R(28) + 12);
            if (CMPS(R(27), 3) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        if (CMPS(R(26), 2) == 0) {
            R(0) = 0;
            gm_set_u32(R(25) + 252, R(0));
        }
        R(3) = R(31);
        BL(0x8026108Cu, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 48;
}

/* 0x802612F0: calls fn_80261640, fn_801A1910, fn_801A1920, fn_801A1930, OSDisableInterrupts,
 * fn_801A0CA0, fn_801A0D10, fn_801A0D80, fn_80229160, OSRestoreInterrupts; virtual calls; a 64-byte
 * frame */
static void nsnd_612f0(GM_CTX) {
    I2_FN(0x802612F0u);
    NV_R(27, rotl32(R(4), 4) & 0xFFFFFFF0u);
    NV_R(29, R(3));
    NV_R(28, R(3) + R(27));
    NV_R(30, R(4));
    R(6) = gm_u32(R(28) + 96);
    NV_R(31, R(5));
    R(0) = gm_u32(R(28) + 92);
    if (CMPS(R(6), R(0)) < 0) {
        BL(0x8026132Cu, hle_fn_80261640);
    }
    R(5) = gm_u32(R(28) + 92);
    R(0) = gm_u32(R(28) + 96);
    if (CMPS(R(0), R(5)) < 0) {
        R(3) = 0x43300000u;
        R(0) = R(0) ^ 0x80000000u;
        R(4) = R(29) + R(27);
        gm_set_u32(R(1) + 20, R(0));
        { uint32_t ea_ = D_I2F_SIGNED_E7E0; ctx->f[4].u = ld64(base, ea_); }
        R(0) = R(5) ^ 0x80000000u;
        gm_set_u32(R(1) + 16, R(3));
        LFS(0, R(4) + 88);
        { uint32_t ea_ = (R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
        LFS(2, R(4) + 84);
        FS(3, F(1) - F(4));
        gm_set_u32(R(1) + 28, R(0));
        FS(1, F(0) - F(2));
        gm_set_u32(R(1) + 24, R(3));
        { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
        FS(1, F(3) * F(1));
        FS(0, F(0) - F(4));
        FS(0, F(1) / F(0));
        FS(1, F(2) + F(0));
    } else {
        R(3) = R(29) + R(27);
        LFS(1, R(3) + 88);
    }
    R(3) = R(29) + R(27);
    LFS(0, F_1_E7DC);
    STFS(R(3) + 84, 1);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(0) = 0;
    STFS(R(3) + 88, 0);
    gm_set_u32(R(3) + 92, R(0));
    gm_set_u32(R(3) + 96, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x10000u;
        R(0) = R(3) - 32768;
        R(3) = R(0) & 0xFFFFu;
        BL(0x802613DCu, fn_801A1910);
    } else {
        if (CMPS(R(30), 1) == 0) {
            R(3) = 0x10000u;
            R(0) = R(3) - 32768;
            R(3) = R(0) & 0xFFFFu;
            BL(0x802613F0u, fn_801A1920);
        } else {
            if (CMPS(R(30), 2) == 0) {
                R(3) = 0x10000u;
                R(0) = R(3) - 32768;
                R(3) = R(0) & 0xFFFFu;
                BL(0x80261404u, fn_801A1930);
            }
        }
    }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ctx->lr = 0x80261418u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8026142Cu, OSDisableInterrupts_801B1140);
        R(0) = (int32_t)R(30) * 12;
        NV_R(28, R(3));
        NV_R(27, R(29) + R(0));
        { uint32_t ea_ = R(27) + 180; R(0) = ld32(base, ea_); R(27) = ea_; }
        if (CMPS(R(0), 0) == 0) {
            if (CMPS(R(30), 0) == 0) {
                R(3) = GM_HA(FN_80261740);
                R(4) = R(30);
                R(3) = FN_80261740;
                BL(0x80261470u, fn_801A0CA0);
            } else {
                if (CMPS(R(30), 1) == 0) {
                    R(3) = GM_HA(FN_80261740);
                    R(4) = R(30);
                    R(3) = FN_80261740;
                    BL(0x80261484u, fn_801A0D10);
                } else {
                    if (CMPS(R(30), 2) == 0) {
                        R(3) = GM_HA(FN_80261740);
                        R(4) = R(30);
                        R(3) = FN_80261740;
                        BL(0x80261498u, fn_801A0D80);
                    }
                }
            }
            R(3) = R(29) + R(30);
            R(0) = 2;
            gm_set_u8(R(3) + 240, R(0));
        }
        R(0) = R(27) + 4;
        gm_set_u32(R(1) + 8, R(0));
        R(3) = R(27);
        R(4) = R(1) + 8;
        R(5) = R(31) + 4;
        BL(0x802614BCu, hle_fn_80229160);
        R(3) = R(28);
        BL(0x802614C4u, hle_OSRestoreInterrupts);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 64;
}

/* 0x80261640: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80229110, fn_801A0CA0,
 * fn_801A0D10, fn_801A0D80; virtual calls; a 32-byte frame */
static void nsnd_61640(GM_CTX) {
    I2_FN(0x80261640u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    BL(0x80261660u, OSDisableInterrupts_801B1140);
    R(0) = (int32_t)R(27) * 12;
    NV_R(31, R(3));
    NV_R(28, R(26) + R(0));
    { uint32_t ea_ = R(28) + 180; R(0) = ld32(base, ea_); R(28) = ea_; }
    if (CMPS(R(0), 0) != 0) {
        NV_R(30, gm_u32(R(28) + 4));
        NV_R(29, R(28) + 4);
        for (;;) {
            if (CMPU(R(30), R(29)) != 0) {
                GM_LOOP();
                R(12) = gm_u32(R(30) - 4);
                R(3) = R(30) - 4;
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                ctx->lr = 0x802616A0u; ppc_call_indirect(ctx, base, ctx->ctr);
                NV_R(30, gm_u32(R(30) + 0));
            } else {
                break;
            }
        }
        R(3) = R(28);
        BL(0x802616B4u, hle_fn_80229110);
        if (CMPS(R(27), 0) == 0) {
            R(3) = 0;
            R(4) = 0;
            BL(0x802616DCu, fn_801A0CA0);
            R(0) = 0;
            gm_set_u32(R(26) + 244, R(0));
        } else {
            if (CMPS(R(27), 1) == 0) {
                R(3) = 0;
                R(4) = 0;
                BL(0x802616F4u, fn_801A0D10);
                R(0) = 0;
                gm_set_u32(R(26) + 248, R(0));
            } else {
                if (CMPS(R(27), 2) == 0) {
                    R(3) = 0;
                    R(4) = 0;
                    BL(0x8026170Cu, fn_801A0D80);
                    R(0) = 0;
                    gm_set_u32(R(26) + 252, R(0));
                }
            }
        }
        R(3) = R(31);
        BL(0x8026171Cu, hle_OSRestoreInterrupts);
    } else {
        BL(0x8026167Cu, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 32;
}

/* 0x80261B20: calls AIRegisterDMACallback; a 32-byte frame */
static void nsnd_61b20(GM_CTX) {
    I2_FN(0x80261B20u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 76);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(3) + 68);
        R(0) = gm_u32(R(3) + 72);
        if (CMPS(R(0), R(5)) < 0) {
            R(4) = 0x43300000u;
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(0));
            R(0) = R(5) ^ 0x80000000u;
            { uint32_t ea_ = D_I2F_SIGNED_E7E0; ctx->f[4].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 8, R(4));
            LFS(0, R(3) + 64);
            { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
            LFS(2, R(3) + 60);
            FS(3, F(1) - F(4));
            gm_set_u32(R(1) + 20, R(0));
            FS(1, F(0) - F(2));
            gm_set_u32(R(1) + 16, R(4));
            { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
            FS(1, F(3) * F(1));
            FS(0, F(0) - F(4));
            FS(0, F(1) / F(0));
            FS(1, F(2) + F(0));
        } else {
            LFS(1, R(3) + 64);
        }
        LFS(0, F_0_E7D8);
        R(6) = 3;
        R(5) = 0;
        R(0) = -1;
        STFS(R(3) + 60, 1);
        R(4) = GM_HA(FN_80261BF0);
        STFS(R(3) + 64, 0);
        gm_set_u32(R(3) + 68, R(6));
        gm_set_u32(R(3) + 72, R(5));
        gm_set_u32(R(3) + 80, R(0));
        R(3) = FN_80261BF0;
        BL(0x80261BD0u, AIRegisterDMACallback_8019F0B0);
        gm_set_u32(R(31) + 76, R(3));
    }
}

/* 0x80261BF0: calls fn_802605D0, __register_global_object, fn_801A3350; virtual calls; a 32-byte
 * frame */
static void nsnd_61bf0(GM_CTX) {
    I2_FN(0x80261BF0u);
    R(0) = gm_u8(D_8042ACEC);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, GM_HA(D_803FC810));
        R(3) = D_803FC810;
        BL(0x80261C18u, hle_fn_802605D0);
        R(4) = GM_HA(FN_802608D0);
        R(5) = GM_HA(D_803FC800);
        R(3) = R(31) - 14320;
        R(4) = FN_802608D0;
        R(5) = D_803FC800;
        BL(0x80261C30u, __register_global_object_802DC780);
        R(0) = 1;
        gm_set_u8(D_8042ACEC, R(0));
    }
    NV_R(31, GM_HA(D_803FC810));
    NV_R(31, D_803FC810);
    R(12) = gm_u32(R(31) + 76);
    ctx->ctr = R(12);
    ctx->lr = 0x80261C4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(D_8042ACED);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(31) + 68);
        R(0) = gm_u32(R(31) + 72);
        if (CMPS(R(0), R(4)) < 0) {
            R(3) = 0x43300000u;
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(0));
            R(0) = R(4) ^ 0x80000000u;
            { uint32_t ea_ = D_I2F_SIGNED_E7E0; ctx->f[4].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 8, R(3));
            LFS(0, R(31) + 64);
            { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
            LFS(2, R(31) + 60);
            FS(3, F(1) - F(4));
            gm_set_u32(R(1) + 20, R(0));
            FS(1, F(0) - F(2));
            gm_set_u32(R(1) + 16, R(3));
            { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
            FS(1, F(3) * F(1));
            FS(0, F(0) - F(4));
            FS(0, F(1) / F(0));
            FS(1, F(2) + F(0));
        } else {
            LFS(1, R(31) + 64);
        }
        LFS(0, F_0_E7D8);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(D_8042ACED, R(0));
        }
    } else {
        R(0) = gm_u32(R(31) + 80);
        if (CMPS(R(0), 0) < 0) {
            R(3) = 0;
            BL(0x80261C6Cu, fn_801A3350);
            R(0) = 6;
            gm_set_u32(R(31) + 80, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 80);
    if (CMPS(R(0), 0) > 0) {
        R(3) = gm_u32(R(31) + 80);
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 80, R(0));
    }
}

/* 0x80261DF0: calls OSDisableInterrupts, memset, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_61df0(GM_CTX) {
    I2_FN(0x80261DF0u);
    NV_R(31, R(4));
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(3));
    BL(0x80261E20u, OSDisableInterrupts_801B1140);
    gm_set_u32(R(28) + 16, R(31));
    NV_R(31, R(3));
    R(3) = R(28) + 30;
    R(4) = 0;
    gm_set_u32(R(28) + 20, R(29));
    R(5) = 24;
    gm_set_u32(R(28) + 24, R(30));
    BL(0x80261E40u, memset_800046B4);
    R(0) = 1;
    gm_set_u8(R(28) + 28, R(0));
    R(3) = R(31);
    BL(0x80261E50u, hle_OSRestoreInterrupts);
}

/* 0x80261E70: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80260860, fn_80260EC0; a 32-byte
 * frame */
static void nsnd_61e70(GM_CTX) {
    I2_FN(0x80261E70u);
    NV_R(29, R(3));
    BL(0x80261E90u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(29) + 16);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(29) + 0);
        if (CMPS(R(4), 0) == 0) {
            NV_R(30, 0);
        } else {
            R(3) = gm_u16(R(4) + 162);
            R(0) = gm_u16(R(4) + 164);
            R(3) = rotl32(R(3), 16) & 0xFFFF0000u;
            NV_R(30, R(3) + R(0));
        }
        BL(0x80261ED4u, hle_fn_80260860);
        BL(0x80261ED8u, hle_fn_80260EC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = gm_u32(R(29) + 20);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 0x80000000u;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        R(4) = 0;
        if (CR_BIT(ctx, 2)) {
            R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
            R(4) = R(3) + 2;
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(4) = R(3);
            } else {
                if (CMPS(R(0), 1) == 0) {
                    R(4) = rotl32(R(3), 31) & 0x7FFFFFFFu;
                }
            }
        }
        R(0) = gm_u32(R(29) + 20);
        if (CMPS(R(0), 3) == 0) {
            R(0) = R(4) + 512;
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(0) = R(4) + 256;
            } else {
                if (CMPS(R(0), 1) == 0) {
                    R(0) = R(4) + 128;
                } else {
                    R(3) = R(31);
                    BL(0x80261F60u, hle_OSRestoreInterrupts);
                    R(3) = 0;
                    return;
                }
            }
        }
        if (CMPU(R(4), R(30)) <= 0) {
            if (CMPU(R(30), R(0)) < 0) {
                R(3) = R(31);
                BL(0x80261F80u, hle_OSRestoreInterrupts);
                R(3) = 1;
                return;
            }
        }
        R(3) = R(31);
        BL(0x80261F90u, hle_OSRestoreInterrupts);
        R(3) = 0;
    } else {
        BL(0x80261EA4u, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x80261FB0: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_61fb0(GM_CTX) {
    I2_FN(0x80261FB0u);
    NV_R(31, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    BL(0x80261FD4u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 0);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        R(0) = gm_u32(R(31) + 20);
        if (!CR_BIT(ctx, 2)) {
            NV_R(27, R(27) + 0x80000000u);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        NV_R(29, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = GM_HA(D_24924925);
            R(0) = rotl32(R(27), 1) & 0xFFFFFFFEu;
            R(3) = D_24924925;
            R(4) = ((uint64_t)R(3) * R(28)) >> 32;
            R(3) = R(28) - R(4);
            R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
            R(4) = R(3) + R(4);
            R(3) = rotl32(R(4), 29) & 0x1FFFFFFFu;
            R(5) = (int32_t)R(3) * 14;
            R(3) = rotl32(R(4), 1) & 0xFFFFFFF0u;
            R(4) = R(28) - R(5);
            R(0) = R(4) + R(0);
            NV_R(29, R(0) + R(3));
            NV_R(29, R(29) + 2);
        } else {
            if (CMPS(R(0), 2) == 0) {
                NV_R(29, R(27) + R(28));
            } else {
                if (CMPS(R(0), 1) == 0) {
                    R(0) = rotl32(R(27), 31) & 0x7FFFFFFFu;
                    NV_R(29, R(0) + R(28));
                }
            }
        }
        BL(0x8026206Cu, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(31) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(0) = rotl32(R(29), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 154, R(0));
            R(4) = gm_u32(R(31) + 0);
            gm_set_u16(R(4) + 156, R(29));
            R(5) = gm_u32(R(31) + 0);
            R(4) = gm_u32(R(5) + 28);
            R(0) = R(4) & 0x400u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) | 0x1000u;
                gm_set_u32(R(5) + 28, R(0));
            }
            BL(0x802620ACu, hle_OSRestoreInterrupts);
        } else {
            BL(0x8026207Cu, hle_OSRestoreInterrupts);
        }
        R(3) = R(30);
        BL(0x802620B4u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80261FE8u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 32;
}

/* 0x802620D0: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_620d0(GM_CTX) {
    I2_FN(0x802620D0u);
    NV_R(31, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    BL(0x802620F4u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 0);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        R(0) = gm_u32(R(31) + 20);
        if (!CR_BIT(ctx, 2)) {
            NV_R(27, R(27) + 0x80000000u);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        NV_R(29, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = GM_HA(D_24924925);
            R(6) = R(28) - 1;
            R(3) = D_24924925;
            R(0) = rotl32(R(27), 1) & 0xFFFFFFFEu;
            R(4) = ((uint64_t)R(3) * R(6)) >> 32;
            R(3) = R(6) - R(4);
            R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
            R(4) = R(3) + R(4);
            R(3) = rotl32(R(4), 29) & 0x1FFFFFFFu;
            R(5) = (int32_t)R(3) * 14;
            R(3) = rotl32(R(4), 1) & 0xFFFFFFF0u;
            R(4) = R(6) - R(5);
            R(0) = R(4) + R(0);
            NV_R(29, R(0) + R(3));
            NV_R(29, R(29) + 2);
        } else {
            if (CMPS(R(0), 2) == 0) {
                NV_R(29, R(27) + R(28));
                NV_R(29, R(29) - 1);
            } else {
                if (CMPS(R(0), 1) == 0) {
                    R(0) = rotl32(R(27), 31) & 0x7FFFFFFFu;
                    R(3) = R(28) + R(0);
                    NV_R(29, R(3) - 1);
                }
            }
        }
        BL(0x80262198u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(31) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(0) = rotl32(R(29), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 158, R(0));
            R(4) = gm_u32(R(31) + 0);
            gm_set_u16(R(4) + 160, R(29));
            R(5) = gm_u32(R(31) + 0);
            R(4) = gm_u32(R(5) + 28);
            R(0) = R(4) & 0x400u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) | 0x2000u;
                gm_set_u32(R(5) + 28, R(0));
            }
            BL(0x802621D8u, hle_OSRestoreInterrupts);
        } else {
            BL(0x802621A8u, hle_OSRestoreInterrupts);
        }
        R(3) = R(30);
        BL(0x802621E0u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80262108u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 32;
}

/* 0x80262200: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_62200(GM_CTX) {
    I2_FN(0x80262200u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80262224u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(29) + 0);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        BL(0x80262240u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(29) + 0);
        if (CMPS(R(4), 0) != 0) {
            gm_set_u16(R(4) + 150, R(30));
            R(5) = gm_u32(R(29) + 0);
            R(4) = gm_u32(R(5) + 28);
            R(0) = R(4) & 0x400u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) | 0x800u;
                gm_set_u32(R(5) + 28, R(0));
            }
            BL(0x80262274u, hle_OSRestoreInterrupts);
        } else {
            BL(0x80262250u, hle_OSRestoreInterrupts);
        }
        R(3) = R(31);
        BL(0x8026227Cu, hle_OSRestoreInterrupts);
    } else {
        BL(0x80262238u, hle_OSRestoreInterrupts);
    }
}

/* 0x802622A0: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80260860, fn_80260EC0; a 32-byte
 * frame */
static void nsnd_622a0(GM_CTX) {
    I2_FN(0x802622A0u);
    NV_R(30, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    BL(0x802622C4u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(30) + 0);
    NV_R(29, R(3));
    if (CMPS(R(0), 0) != 0) {
        BL(0x802622E0u, hle_fn_80260860);
        BL(0x802622E4u, hle_fn_80260EC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = gm_u32(R(30) + 20);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 0x80000000u;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        NV_R(31, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
            NV_R(31, R(3) + 2);
        } else {
            if (CMPS(R(0), 2) == 0) {
                NV_R(31, R(3));
            } else {
                if (CMPS(R(0), 1) == 0) {
                    NV_R(31, rotl32(R(3), 31) & 0x7FFFFFFFu);
                }
            }
        }
        if (CMPS(R(26), 0) != 0) {
            NV_R(26, R(26) + 0x80000000u);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        NV_R(28, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = GM_HA(D_24924925);
            R(6) = R(27) - 1;
            R(3) = D_24924925;
            R(0) = rotl32(R(26), 1) & 0xFFFFFFFEu;
            R(4) = ((uint64_t)R(3) * R(6)) >> 32;
            R(3) = R(6) - R(4);
            R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
            R(4) = R(3) + R(4);
            R(3) = rotl32(R(4), 29) & 0x1FFFFFFFu;
            R(5) = (int32_t)R(3) * 14;
            R(3) = rotl32(R(4), 1) & 0xFFFFFFF0u;
            R(4) = R(6) - R(5);
            R(0) = R(4) + R(0);
            NV_R(28, R(0) + R(3));
            NV_R(28, R(28) + 2);
        } else {
            if (CMPS(R(0), 2) == 0) {
                NV_R(28, R(26) + R(27));
                NV_R(28, R(28) - 1);
            } else {
                if (CMPS(R(0), 1) == 0) {
                    R(0) = rotl32(R(26), 31) & 0x7FFFFFFFu;
                    R(3) = R(27) + R(0);
                    NV_R(28, R(3) - 1);
                }
            }
        }
        BL(0x802623B4u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(30) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(0) = rotl32(R(31), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 154, R(0));
            R(4) = gm_u32(R(30) + 0);
            gm_set_u16(R(4) + 156, R(31));
            R(5) = gm_u32(R(30) + 0);
            R(4) = gm_u32(R(5) + 28);
            R(0) = R(4) & 0x400u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) | 0x1000u;
                gm_set_u32(R(5) + 28, R(0));
            }
            BL(0x802623F4u, hle_OSRestoreInterrupts);
        } else {
            BL(0x802623C4u, hle_OSRestoreInterrupts);
        }
        BL(0x802623F8u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(30) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(0) = rotl32(R(28), 16) & 0xFFFFu;
            gm_set_u16(R(4) + 158, R(0));
            R(4) = gm_u32(R(30) + 0);
            gm_set_u16(R(4) + 160, R(28));
            R(5) = gm_u32(R(30) + 0);
            R(4) = gm_u32(R(5) + 28);
            R(0) = R(4) & 0x400u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) | 0x2000u;
                gm_set_u32(R(5) + 28, R(0));
            }
            BL(0x80262438u, hle_OSRestoreInterrupts);
        } else {
            BL(0x80262408u, hle_OSRestoreInterrupts);
        }
        BL(0x8026243Cu, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(30) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(0) = 0;
            gm_set_u16(R(4) + 150, R(0));
            R(5) = gm_u32(R(30) + 0);
            R(4) = gm_u32(R(5) + 28);
            R(0) = R(4) & 0x400u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) | 0x800u;
                gm_set_u32(R(5) + 28, R(0));
            }
            BL(0x80262474u, hle_OSRestoreInterrupts);
        } else {
            BL(0x8026244Cu, hle_OSRestoreInterrupts);
        }
        R(3) = R(29);
        BL(0x8026247Cu, hle_OSRestoreInterrupts);
    } else {
        BL(0x802622D8u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 32;
}

/* 0x802624A0: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_624a0(GM_CTX) {
    I2_FN(0x802624A0u);
    NV_R(31, R(3));
    NV_R(30, R(5));
    NV_R(29, R(4));
    BL(0x802624C8u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(31) + 16);
        NV_R(31, 0);
        if (CMPS(R(4), 0) != 0) {
            cr_cmp_u(ctx, 0, R(29), R(4));
            R(0) = 0;
            if (!CR_BIT(ctx, 1)) {
                if (CMPU(R(4), R(30)) <= 0) {
                    R(0) = 1;
                }
            }
            if (CMPS(R(0), 0) != 0) {
                NV_R(31, 1);
            }
        }
        BL(0x80262518u, hle_OSRestoreInterrupts);
        R(3) = R(31);
    } else {
        BL(0x802624D8u, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x80262540: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80261E70; a 16-byte frame */
static void nsnd_62540(GM_CTX) {
    I2_FN(0x80262540u);
    NV_R(30, R(3));
    BL(0x8026255Cu, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(30) + 0);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + 16);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30);
            BL(0x80262598u, hle_fn_80261E70);
            if (CMPS(R(3), 0) == 0) {
                R(4) = gm_u32(R(30) + 0);
                if (CMPS(R(4), 0) == 0) {
                    R(3) = 0;
                } else {
                    R(3) = gm_u16(R(4) + 162);
                    R(0) = gm_u16(R(4) + 164);
                    R(3) = rotl32(R(3), 16) & 0xFFFF0000u;
                    R(3) = R(3) + R(0);
                }
                R(4) = gm_u32(R(30) + 16);
                R(0) = gm_u32(R(30) + 20);
                if (CMPS(R(4), 0) != 0) {
                    R(4) = R(4) + 0x80000000u;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                NV_R(30, 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                    R(4) = R(3) - R(0);
                    R(0) = rotl32(R(4), 28) & 0xFFFFFFFu;
                    R(3) = (int32_t)R(0) * 14;
                    R(0) = R(4) & 0xFu;
                    R(3) = R(0) + R(3);
                    NV_R(30, R(3) - 2);
                } else {
                    if (CMPS(R(0), 2) == 0) {
                        NV_R(30, R(3) - R(4));
                    } else {
                        if (CMPS(R(0), 1) == 0) {
                            R(0) = rotl32(R(4), 31) & 0x7FFFFFFFu;
                            NV_R(30, R(3) - R(0));
                        }
                    }
                }
                R(3) = R(31);
                BL(0x802626CCu, hle_OSRestoreInterrupts);
                R(3) = R(30);
            } else {
                R(4) = gm_u32(R(30) + 0);
                if (CMPS(R(4), 0) == 0) {
                    R(3) = 0;
                } else {
                    R(3) = gm_u16(R(4) + 158);
                    R(0) = gm_u16(R(4) + 160);
                    R(3) = rotl32(R(3), 16) & 0xFFFF0000u;
                    R(3) = R(3) + R(0);
                }
                R(4) = gm_u32(R(30) + 16);
                R(0) = gm_u32(R(30) + 20);
                if (CMPS(R(4), 0) != 0) {
                    R(4) = R(4) + 0x80000000u;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                R(5) = 0;
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                    R(4) = R(3) - R(0);
                    R(0) = rotl32(R(4), 28) & 0xFFFFFFFu;
                    R(3) = (int32_t)R(0) * 14;
                    R(0) = R(4) & 0xFu;
                    R(3) = R(0) + R(3);
                    R(5) = R(3) - 2;
                } else {
                    if (CMPS(R(0), 2) == 0) {
                        R(5) = R(3) - R(4);
                    } else {
                        if (CMPS(R(0), 1) == 0) {
                            R(0) = rotl32(R(4), 31) & 0x7FFFFFFFu;
                            R(5) = R(3) - R(0);
                        }
                    }
                }
                R(3) = R(31);
                NV_R(31, R(5) + 1);
                BL(0x80262634u, hle_OSRestoreInterrupts);
                R(3) = R(31);
            }
        } else {
            BL(0x80262588u, hle_OSRestoreInterrupts);
            R(3) = 0;
        }
    } else {
        BL(0x80262570u, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x802626F0: calls OSDisableInterrupts, fn_80264AE0, fn_80265060, OSRestoreInterrupts; a 16-byte
 * frame */
static void nsnd_626f0(GM_CTX) {
    I2_FN(0x802626F0u);
    NV_R(30, R(3));
    BL(0x8026270Cu, OSDisableInterrupts_801B1140);
    NV_R(30, gm_u32(R(30) + 20));
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(30) + 0, R(0));
    gm_set_u32(R(30) + 4, R(0));
    BL(0x80262724u, hle_fn_80264AE0);
    R(4) = R(30);
    BL(0x8026272Cu, hle_fn_80265060);
    R(3) = R(31);
    BL(0x80262734u, hle_OSRestoreInterrupts);
}

/* 0x802627E0: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_627e0(GM_CTX) {
    I2_FN(0x802627E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80262800u, OSDisableInterrupts_801B1140);
    R(4) = gm_u32(R(30) + 0);
    if (CMPS(R(4), 0) != 0) {
        gm_set_u16(R(4) + 58, R(31));
        R(0) = gm_u32(R(30) + 4);
        R(0) = R(0) | 0x8u;
        gm_set_u32(R(30) + 4, R(0));
        BL(0x80262828u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80262810u, hle_OSRestoreInterrupts);
    }
}

/* 0x802628A0: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80264400; a 64-byte frame */
static void nsnd_628a0(GM_CTX) {
    I2_FN(0x802628A0u);
    NV_R(31, R(3));
    BL(0x802628BCu, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 0);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        BL(0x802628D8u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(31) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 148);
            R(0) = 0;
            R(6) = gm_u16(R(31) + 8);
            R(5) = (int32_t)R(4) * 96;
            R(4) = gm_u32(R(31) + 0);
            R(5) = R(6) + R(5);
            gm_set_u16(R(31) + 8, R(5));
            R(5) = gm_u16(R(31) + 8);
            gm_set_u16(R(4) + 146, R(5));
            R(4) = gm_u32(R(31) + 0);
            gm_set_u16(R(4) + 148, R(0));
            R(4) = gm_u32(R(31) + 0);
            R(0) = gm_u32(R(4) + 28);
            R(0) = R(0) | 0x100u;
            gm_set_u32(R(4) + 28, R(0));
            BL(0x8026292Cu, hle_OSRestoreInterrupts);
        } else {
            BL(0x802628E8u, hle_OSRestoreInterrupts);
        }
        R(0) = gm_u16(R(31) + 30);
        R(6) = 0;
        gm_set_u16(R(1) + 8, R(0));
        R(3) = R(31);
        R(4) = R(1) + 8;
        R(5) = 1;
        gm_set_u16(R(1) + 10, R(6));
        R(0) = gm_u16(R(31) + 32);
        gm_set_u16(R(1) + 12, R(0));
        gm_set_u16(R(1) + 14, R(6));
        R(0) = gm_u16(R(31) + 36);
        gm_set_u16(R(1) + 16, R(0));
        gm_set_u16(R(1) + 18, R(6));
        R(0) = gm_u16(R(31) + 38);
        gm_set_u16(R(1) + 20, R(0));
        gm_set_u16(R(1) + 22, R(6));
        R(0) = gm_u16(R(31) + 42);
        gm_set_u16(R(1) + 24, R(0));
        gm_set_u16(R(1) + 26, R(6));
        R(0) = gm_u16(R(31) + 44);
        gm_set_u16(R(1) + 28, R(0));
        gm_set_u16(R(1) + 30, R(6));
        R(0) = gm_u16(R(31) + 48);
        gm_set_u16(R(1) + 32, R(0));
        gm_set_u16(R(1) + 34, R(6));
        R(0) = gm_u16(R(31) + 50);
        gm_set_u16(R(1) + 36, R(0));
        gm_set_u16(R(1) + 38, R(6));
        R(0) = gm_u16(R(31) + 34);
        gm_set_u16(R(1) + 40, R(0));
        gm_set_u16(R(1) + 42, R(6));
        R(0) = gm_u16(R(31) + 40);
        gm_set_u16(R(1) + 44, R(0));
        gm_set_u16(R(1) + 46, R(6));
        R(0) = gm_u16(R(31) + 46);
        gm_set_u16(R(1) + 48, R(0));
        gm_set_u16(R(1) + 50, R(6));
        R(0) = gm_u16(R(31) + 52);
        gm_set_u16(R(1) + 52, R(0));
        gm_set_u16(R(1) + 54, R(6));
        BL(0x802629D0u, hle_fn_80264400);
        R(3) = R(30);
        BL(0x802629D8u, hle_OSRestoreInterrupts);
    } else {
        BL(0x802628D0u, hle_OSRestoreInterrupts);
    }
}

/* 0x802629F0: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80260860, fn_80260EC0,
 * fn_801A31A0; a 64-byte frame */
static void nsnd_629f0(GM_CTX) {
    I2_FN(0x802629F0u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    BL(0x80262A20u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(26) + 0);
    NV_R(25, R(3));
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(29), R(31)) <= 0) {
            if (CMPS(R(27), 0) == 0) {
                BL(0x80262BBCu, hle_fn_80260860);
                BL(0x80262BC0u, hle_fn_80260EC0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(0) = gm_u32(R(26) + 20);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(3) + 0x80000000u;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                R(5) = 0;
                if (CR_BIT(ctx, 2)) {
                    R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                    R(5) = R(3) + 2;
                } else {
                    if (CMPS(R(0), 2) == 0) {
                        R(5) = R(3);
                    } else {
                        if (CMPS(R(0), 1) == 0) {
                            R(5) = rotl32(R(3), 31) & 0x7FFFFFFFu;
                        }
                    }
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                R(0) = gm_u32(R(26) + 20);
                R(3) = R(28);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(28) + 0x80000000u;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                R(5) = 0;
                if (CR_BIT(ctx, 2)) {
                    R(4) = GM_HA(D_24924925);
                    R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                    R(4) = D_24924925;
                    R(5) = ((uint64_t)R(4) * R(30)) >> 32;
                    R(4) = R(30) - R(5);
                    R(4) = rotl32(R(4), 31) & 0x7FFFFFFFu;
                    R(5) = R(4) + R(5);
                    R(4) = rotl32(R(5), 29) & 0x1FFFFFFFu;
                    R(6) = (int32_t)R(4) * 14;
                    R(4) = rotl32(R(5), 1) & 0xFFFFFFF0u;
                    R(5) = R(30) - R(6);
                    R(3) = R(5) + R(3);
                    R(5) = R(3) + R(4);
                    R(5) = R(5) + 2;
                } else {
                    if (CMPS(R(0), 2) == 0) {
                        R(5) = R(3) + R(30);
                    } else {
                        if (CMPS(R(0), 1) == 0) {
                            R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
                            R(5) = R(3) + R(30);
                        }
                    }
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            R(3) = R(28);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28) + 0x80000000u;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            R(4) = 0;
            if (CR_BIT(ctx, 2)) {
                R(4) = GM_HA(D_24924925);
                R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                R(4) = D_24924925;
                R(6) = ((uint64_t)R(4) * R(29)) >> 32;
                R(4) = R(29) - R(6);
                R(4) = rotl32(R(4), 31) & 0x7FFFFFFFu;
                R(6) = R(4) + R(6);
                R(4) = rotl32(R(6), 29) & 0x1FFFFFFFu;
                R(7) = (int32_t)R(4) * 14;
                R(4) = rotl32(R(6), 1) & 0xFFFFFFF0u;
                R(6) = R(29) - R(7);
                R(3) = R(6) + R(3);
                R(4) = R(3) + R(4);
                R(4) = R(4) + 2;
            } else {
                if (CMPS(R(0), 2) == 0) {
                    R(4) = R(3) + R(29);
                } else {
                    if (CMPS(R(0), 1) == 0) {
                        R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
                        R(4) = R(3) + R(29);
                    }
                }
            }
            if (CMPS(R(28), 0) != 0) {
                NV_R(28, R(28) + 0x80000000u);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            R(8) = 0;
            if (CR_BIT(ctx, 2)) {
                R(3) = GM_HA(D_24924925);
                R(8) = R(31) - 1;
                R(3) = D_24924925;
                R(0) = rotl32(R(28), 1) & 0xFFFFFFFEu;
                R(6) = ((uint64_t)R(3) * R(8)) >> 32;
                R(3) = R(8) - R(6);
                R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
                R(6) = R(3) + R(6);
                R(3) = rotl32(R(6), 29) & 0x1FFFFFFFu;
                R(7) = (int32_t)R(3) * 14;
                R(3) = rotl32(R(6), 1) & 0xFFFFFFF0u;
                R(6) = R(8) - R(7);
                R(0) = R(6) + R(0);
                R(8) = R(0) + R(3);
                R(8) = R(8) + 2;
            } else {
                if (CMPS(R(0), 2) == 0) {
                    R(8) = R(28) + R(31);
                    R(8) = R(8) - 1;
                } else {
                    if (CMPS(R(0), 1) == 0) {
                        R(0) = rotl32(R(28), 31) & 0x7FFFFFFFu;
                        R(3) = R(31) + R(0);
                        R(8) = R(3) - 1;
                    }
                }
            }
        } else {
            BL(0x80262A44u, hle_fn_80260860);
            BL(0x80262A48u, hle_fn_80260EC0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(6) = gm_u32(R(26) + 20);
            R(0) = R(3);
            NV_R(27, 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) + 0x80000000u;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(6), 3);
            R(4) = 0;
            if (CR_BIT(ctx, 2)) {
                R(4) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(4) = R(4) + 2;
            } else {
                if (CMPS(R(6), 2) == 0) {
                    R(4) = R(0);
                } else {
                    if (CMPS(R(6), 1) == 0) {
                        R(4) = rotl32(R(0), 31) & 0x7FFFFFFFu;
                    }
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(0) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) + 0x80000000u;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(6), 3);
            R(5) = 0;
            if (CR_BIT(ctx, 2)) {
                R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(5) = R(5) + 2;
            } else {
                if (CMPS(R(6), 2) == 0) {
                    R(5) = R(0);
                } else {
                    if (CMPS(R(6), 1) == 0) {
                        R(5) = rotl32(R(0), 31) & 0x7FFFFFFFu;
                    }
                }
            }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(3) + 0x80000000u;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(6), 3);
            R(8) = 0;
            if (CR_BIT(ctx, 2)) {
                R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                R(8) = R(3) + 3;
            } else {
                if (CMPS(R(6), 2) == 0) {
                    R(8) = R(3) + 1;
                } else {
                    if (CMPS(R(6), 1) == 0) {
                        R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
                        R(8) = R(3) + 1;
                    }
                }
            }
        }
        gm_set_u16(R(1) + 8, R(27));
        R(0) = gm_u32(R(26) + 20);
        if (CMPS(R(0), 3) == 0) {
            R(7) = 0;
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(7) = 25;
            } else {
                if (CMPS(R(0), 1) == 0) {
                    R(7) = 10;
                } else {
                    R(7) = 0;
                }
            }
        }
        R(6) = rotl32(R(5), 16) & 0xFFFFu;
        R(3) = rotl32(R(8), 16) & 0xFFFFu;
        R(0) = rotl32(R(4), 16) & 0xFFFFu;
        gm_set_u16(R(1) + 10, R(7));
        gm_set_u16(R(1) + 12, R(6));
        gm_set_u16(R(1) + 14, R(5));
        gm_set_u16(R(1) + 16, R(3));
        gm_set_u16(R(1) + 18, R(8));
        gm_set_u16(R(1) + 20, R(0));
        gm_set_u16(R(1) + 22, R(4));
        R(3) = gm_u32(R(26) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(1) + 8;
            BL(0x80262D84u, fn_801A31A0);
        }
        R(3) = R(25);
        BL(0x80262D8Cu, hle_OSRestoreInterrupts);
    } else {
        BL(0x80262A34u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 64;
}

/* 0x80262DB0: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80264680; a 48-byte frame */
static void nsnd_62db0(GM_CTX) {
    I2_FN(0x80262DB0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80262DE0u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(29) + 0);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(30), 5) == 0) {
            R(3) = gm_u32(R(29) + 24);
            R(0) = 0x43300000u;
            gm_set_u32(R(1) + 8, R(0));
            R(0) = R(3) ^ 0x80000000u;
            { uint32_t ea_ = D_I2F_SIGNED_E800; ctx->f[3].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 12, R(0));
            LFS(1, F_32000);
            { uint32_t ea_ = (R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
            LFS(0, F_1_33333);
            FS(2, F(2) - F(3));
            FS(2, F(31) * F(2));
            FS(1, F(2) / F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                LFS(0, F_1_E7F8);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 1)) {
                    NV_R(30, 4);
                } else {
                    NV_R(30, 3);
                }
            } else {
                NV_R(30, 2);
            }
        }
        R(3) = R(29);
        R(4) = R(30);
        BL(0x80262E64u, hle_fn_80264680);
        R(3) = R(31);
        BL(0x80262E6Cu, hle_OSRestoreInterrupts);
    } else {
        BL(0x80262DF4u, hle_OSRestoreInterrupts);
    }
}

/* ================================================================== nw4r::snd::detail::AxVoice (by address: the last named function at or before) */

/* 0x80262E90 AxVoice_SetADPCM: calls OSDisableInterrupts, OSRestoreInterrupts, memcpy, memset; a
 * 64-byte frame */
static void nsnd_AxVoice_SetADPCM(GM_CTX) {
    I2_FN(0x80262E90u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80262EB4u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(29) + 0);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(29) + 20);
        if (CMPS(R(0), 3) == 0) {
            R(4) = R(30);
            R(3) = R(1) + 8;
            R(5) = 32;
            BL(0x80262EFCu, hle_memcpy);
            R(5) = gm_u16(R(30) + 32);
            R(4) = gm_u16(R(30) + 34);
            R(3) = gm_u16(R(30) + 36);
            R(0) = gm_u16(R(30) + 38);
            gm_set_u16(R(1) + 40, R(5));
            gm_set_u16(R(1) + 42, R(4));
            gm_set_u16(R(1) + 44, R(3));
            gm_set_u16(R(1) + 46, R(0));
        } else {
            if (CMPS(R(0), 1) == 0) {
                R(3) = R(1) + 8;
                R(4) = 0;
                R(5) = 32;
                BL(0x80262F30u, memset_800046B4);
                R(0) = 0;
                R(3) = 2048;
                gm_set_u16(R(1) + 40, R(3));
                gm_set_u16(R(1) + 42, R(0));
                gm_set_u16(R(1) + 44, R(0));
                gm_set_u16(R(1) + 46, R(0));
            } else {
                if (CMPS(R(0), 2) == 0) {
                    R(3) = R(1) + 8;
                    R(4) = 0;
                    R(5) = 32;
                    BL(0x80262F5Cu, memset_800046B4);
                    R(0) = 0;
                    R(3) = 256;
                    gm_set_u16(R(1) + 40, R(3));
                    gm_set_u16(R(1) + 42, R(0));
                    gm_set_u16(R(1) + 44, R(0));
                    gm_set_u16(R(1) + 46, R(0));
                }
            }
        }
        BL(0x80262F78u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(29) + 0);
        NV_R(30, R(3));
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(4) + 166;
            R(4) = R(1) + 8;
            R(5) = 40;
            BL(0x80262FA0u, hle_memcpy);
            R(0) = gm_u32(R(29) + 4);
            R(3) = R(30);
            R(0) = R(0) | 0x8000u;
            gm_set_u32(R(29) + 4, R(0));
            BL(0x80262FB4u, hle_OSRestoreInterrupts);
        } else {
            BL(0x80262F8Cu, hle_OSRestoreInterrupts);
        }
        R(3) = R(31);
        BL(0x80262FBCu, hle_OSRestoreInterrupts);
    } else {
        BL(0x80262EC8u, hle_OSRestoreInterrupts);
    }
}

/* 0x80263110: calls OSDisableInterrupts, OSRestoreInterrupts, memcpy; a 32-byte frame */
static void nsnd_63110(GM_CTX) {
    I2_FN(0x80263110u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80263134u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(29) + 0);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(29) + 20);
        if (CMPS(R(0), 3) != 0) {
            R(0) = 0;
            gm_set_u16(R(1) + 8, R(0));
            gm_set_u16(R(1) + 10, R(0));
            gm_set_u16(R(1) + 12, R(0));
        } else {
            R(4) = gm_u16(R(30) + 0);
            R(3) = gm_u16(R(30) + 2);
            R(0) = gm_u16(R(30) + 4);
            gm_set_u16(R(1) + 8, R(4));
            gm_set_u16(R(1) + 10, R(3));
            gm_set_u16(R(1) + 12, R(0));
        }
        BL(0x80263188u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(29) + 0);
        NV_R(30, R(3));
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(4) + 220;
            R(4) = R(1) + 8;
            R(5) = 6;
            BL(0x802631B0u, hle_memcpy);
            R(0) = gm_u32(R(29) + 4);
            R(3) = R(30);
            R(0) = R(0) | 0x40000u;
            gm_set_u32(R(29) + 4, R(0));
            BL(0x802631C4u, hle_OSRestoreInterrupts);
        } else {
            BL(0x8026319Cu, hle_OSRestoreInterrupts);
        }
        R(3) = R(31);
        BL(0x802631CCu, hle_OSRestoreInterrupts);
    } else {
        BL(0x80263148u, hle_OSRestoreInterrupts);
    }
}

/* 0x802631F0: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80262FE0, fn_80264400; a 128-byte
 * frame */
static void nsnd_631f0(GM_CTX) {
    I2_FN(0x802631F0u);
    NV_R(17, R(3));
    NV_R(18, R(4));
    BL(0x80263210u, OSDisableInterrupts_801B1140);
    R(4) = gm_u32(R(17) + 0);
    NV_R(16, R(3));
    cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 6)) {
        do {
            R(0) = gm_u8(R(17) + 28);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0;
                if (!CR_BIT(ctx, 6)) {
                    R(0) = gm_u16(R(4) + 56);
                    if (CMPU(R(0), 0x1u) == 0) {
                        R(3) = 1;
                    }
                }
                if (CMPS(R(3), 0) != 0) {
                    break;
                }
            }
            NV_R(20, gm_u16(R(18) + 0));
            R(0) = 0;
            NV_R(19, gm_u16(R(18) + 2));
            R(12) = gm_u16(R(18) + 4);
            R(11) = gm_u16(R(18) + 6);
            R(10) = gm_u16(R(18) + 8);
            R(9) = gm_u16(R(18) + 10);
            R(8) = gm_u16(R(18) + 12);
            R(7) = gm_u16(R(18) + 14);
            R(6) = gm_u16(R(18) + 16);
            R(5) = gm_u16(R(18) + 18);
            R(4) = gm_u16(R(18) + 20);
            R(3) = gm_u16(R(18) + 22);
            gm_set_u16(R(17) + 30, R(20));
            gm_set_u16(R(17) + 32, R(19));
            gm_set_u16(R(17) + 34, R(12));
            gm_set_u16(R(17) + 36, R(11));
            gm_set_u16(R(17) + 38, R(10));
            gm_set_u16(R(17) + 40, R(9));
            gm_set_u16(R(17) + 42, R(8));
            gm_set_u16(R(17) + 44, R(7));
            gm_set_u16(R(17) + 46, R(6));
            gm_set_u16(R(17) + 48, R(5));
            gm_set_u16(R(17) + 50, R(4));
            gm_set_u16(R(17) + 52, R(3));
            gm_set_u8(R(17) + 28, R(0));
        } while (0);
        R(3) = R(17);
        R(4) = R(18);
        BL(0x802632CCu, hle_fn_80262FE0);
        R(4) = gm_u16(R(17) + 30);
        NV_R(19, R(3));
        gm_set_u16(R(1) + 8, R(4));
        R(5) = gm_u16(R(18) + 0);
        R(0) = gm_u16(R(17) + 32);
        gm_set_u16(R(1) + 12, R(0));
        cr_cmp_u(ctx, 0, R(4), R(5));
        R(0) = gm_u16(R(17) + 34);
        gm_set_u16(R(1) + 40, R(0));
        R(0) = gm_u16(R(17) + 36);
        gm_set_u16(R(1) + 16, R(0));
        R(0) = gm_u16(R(17) + 38);
        gm_set_u16(R(1) + 20, R(0));
        R(0) = gm_u16(R(17) + 40);
        gm_set_u16(R(1) + 44, R(0));
        R(0) = gm_u16(R(17) + 42);
        gm_set_u16(R(1) + 24, R(0));
        R(0) = gm_u16(R(17) + 44);
        gm_set_u16(R(1) + 28, R(0));
        R(0) = gm_u16(R(17) + 46);
        gm_set_u16(R(1) + 48, R(0));
        R(0) = gm_u16(R(17) + 48);
        gm_set_u16(R(1) + 32, R(0));
        R(0) = gm_u16(R(17) + 50);
        gm_set_u16(R(1) + 36, R(0));
        R(0) = gm_u16(R(17) + 52);
        gm_set_u16(R(1) + 52, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(5) - R(4);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(31, R(0) + R(3));
        } else {
            NV_R(31, 0);
        }
        R(4) = gm_u16(R(18) + 2);
        R(0) = gm_u16(R(17) + 32);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(30, R(0) + R(3));
        } else {
            NV_R(30, 0);
        }
        R(4) = gm_u16(R(18) + 4);
        R(0) = gm_u16(R(17) + 34);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(29, R(0) + R(3));
        } else {
            NV_R(29, 0);
        }
        R(4) = gm_u16(R(18) + 6);
        R(0) = gm_u16(R(17) + 36);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(28, R(0) + R(3));
        } else {
            NV_R(28, 0);
        }
        R(4) = gm_u16(R(18) + 8);
        R(0) = gm_u16(R(17) + 38);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(27, R(0) + R(3));
        } else {
            NV_R(27, 0);
        }
        R(4) = gm_u16(R(18) + 10);
        R(0) = gm_u16(R(17) + 40);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(26, R(0) + R(3));
        } else {
            NV_R(26, 0);
        }
        R(4) = gm_u16(R(18) + 12);
        R(0) = gm_u16(R(17) + 42);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(25, R(0) + R(3));
        } else {
            NV_R(25, 0);
        }
        R(4) = gm_u16(R(18) + 14);
        R(0) = gm_u16(R(17) + 44);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(24, R(0) + R(3));
        } else {
            NV_R(24, 0);
        }
        R(4) = gm_u16(R(18) + 16);
        R(0) = gm_u16(R(17) + 46);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(23, R(0) + R(3));
        } else {
            NV_R(23, 0);
        }
        R(4) = gm_u16(R(18) + 18);
        R(0) = gm_u16(R(17) + 48);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(22, R(0) + R(3));
        } else {
            NV_R(22, 0);
        }
        R(4) = gm_u16(R(18) + 20);
        R(0) = gm_u16(R(17) + 50);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(21, R(0) + R(3));
        } else {
            NV_R(21, 0);
        }
        R(4) = gm_u16(R(18) + 22);
        R(0) = gm_u16(R(17) + 52);
        if (CMPU(R(0), R(4)) != 0) {
            R(3) = GM_HA(D_2AAAAAAB);
            R(0) = R(4) - R(0);
            R(3) = D_2AAAAAAB;
            R(0) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(3) = rotl32(R(0), 1) & 0x1u;
            NV_R(20, R(0) + R(3));
        } else {
            NV_R(20, 0);
        }
        do {
            gm_set_u16(R(1) + 10, R(31));
            R(3) = R(17);
            R(4) = R(1) + 8;
            R(5) = 0;
            gm_set_u16(R(1) + 14, R(30));
            gm_set_u16(R(1) + 42, R(29));
            gm_set_u16(R(1) + 18, R(28));
            gm_set_u16(R(1) + 22, R(27));
            gm_set_u16(R(1) + 46, R(26));
            gm_set_u16(R(1) + 26, R(25));
            gm_set_u16(R(1) + 30, R(24));
            gm_set_u16(R(1) + 50, R(23));
            gm_set_u16(R(1) + 34, R(22));
            gm_set_u16(R(1) + 38, R(21));
            gm_set_u16(R(1) + 54, R(20));
            BL(0x802635DCu, hle_fn_80264400);
            R(0) = gm_u16(R(18) + 0);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(31), 0) != 0) {
                    R(0) = (int32_t)R(31) * 96;
                    R(3) = gm_u16(R(17) + 30);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 30, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 30, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 2);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(30), 0) != 0) {
                    R(0) = (int32_t)R(30) * 96;
                    R(3) = gm_u16(R(17) + 32);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 32, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 32, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 4);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(29), 0) != 0) {
                    R(0) = (int32_t)R(29) * 96;
                    R(3) = gm_u16(R(17) + 34);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 34, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 34, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 6);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(28), 0) != 0) {
                    R(0) = (int32_t)R(28) * 96;
                    R(3) = gm_u16(R(17) + 36);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 36, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 36, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 8);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(27), 0) != 0) {
                    R(0) = (int32_t)R(27) * 96;
                    R(3) = gm_u16(R(17) + 38);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 38, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 38, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 10);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(26), 0) != 0) {
                    R(0) = (int32_t)R(26) * 96;
                    R(3) = gm_u16(R(17) + 40);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 40, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 40, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 12);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(25), 0) != 0) {
                    R(0) = (int32_t)R(25) * 96;
                    R(3) = gm_u16(R(17) + 42);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 42, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 42, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 14);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(24), 0) != 0) {
                    R(0) = (int32_t)R(24) * 96;
                    R(3) = gm_u16(R(17) + 44);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 44, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 44, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 16);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(23), 0) != 0) {
                    R(0) = (int32_t)R(23) * 96;
                    R(3) = gm_u16(R(17) + 46);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 46, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 46, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 18);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(22), 0) != 0) {
                    R(0) = (int32_t)R(22) * 96;
                    R(3) = gm_u16(R(17) + 48);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 48, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 48, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 20);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(21), 0) != 0) {
                    R(0) = (int32_t)R(21) * 96;
                    R(3) = gm_u16(R(17) + 50);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 50, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 50, R(0));
        } while (0);
        do {
            R(0) = gm_u16(R(18) + 22);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(20), 0) != 0) {
                    R(0) = (int32_t)R(20) * 96;
                    R(3) = gm_u16(R(17) + 52);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(17) + 52, R(0));
                    break;
                }
            }
            gm_set_u16(R(17) + 52, R(0));
        } while (0);
        R(3) = R(16);
        BL(0x802637F4u, hle_OSRestoreInterrupts);
        R(3) = R(19);
    } else {
        BL(0x80263224u, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
    R(11) = R(1) + 128;
}

/* 0x802638A0: calls OSDisableInterrupts, OSRestoreInterrupts, __cvt_fp2unsigned, memcpy; a 64-byte
 * frame */
static void nsnd_638a0(GM_CTX) {
    I2_FN(0x802638A0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    NV_R(28, R(4));
    BL(0x802638D4u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 0);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(28), 0) == 0) {
            R(3) = gm_u32(R(31) + 24);
            R(0) = 0x43300000u;
            gm_set_u32(R(1) + 24, R(0));
            R(0) = R(3) ^ 0x80000000u;
            { uint32_t ea_ = D_I2F_SIGNED_E800; ctx->f[2].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 28, R(0));
            LFS(0, F_32000);
            { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(1, F(31) * F(1));
            FS(31, F(1) / F(0));
            BL(0x802639ECu, OSDisableInterrupts_801B1140);
            NV_R(28, gm_u32(R(31) + 0));
            NV_R(29, R(3));
            if (CMPS(R(28), 0) != 0) {
                LFS(0, F_65536);
                FS(1, F(0) * F(31));
                BL(0x80263A10u, __cvt_fp2unsigned_802DCC4C);
                R(0) = rotl32(R(3), 16) & 0xFFFFu;
                gm_set_u16(R(28) + 206, R(0));
                R(4) = gm_u32(R(31) + 0);
                gm_set_u16(R(4) + 208, R(3));
                R(3) = gm_u32(R(31) + 4);
                R(0) = R(3) & 0x10000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(3) | 0x20000u;
                    gm_set_u32(R(31) + 4, R(0));
                }
                R(3) = R(29);
                BL(0x80263A3Cu, hle_OSRestoreInterrupts);
            } else {
                BL(0x80263A00u, hle_OSRestoreInterrupts);
            }
        } else {
            R(3) = gm_u32(R(31) + 24);
            R(0) = 0x43300000u;
            gm_set_u32(R(1) + 24, R(0));
            R(0) = R(3) ^ 0x80000000u;
            { uint32_t ea_ = D_I2F_SIGNED_E800; ctx->f[2].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 28, R(0));
            LFS(0, F_32000);
            { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
            LFS(3, F_65535_E808);
            FS(1, F(1) - F(2));
            FS(1, F(31) * F(1));
            FS(0, F(1) / F(0));
            cr_fcmp(ctx, 0, F(0), F(3));
            if (!CR_BIT(ctx, 1)) {
                LFS(3, F_0_E80C);
                cr_fcmp(ctx, 0, F(0), F(3));
                if (!CR_BIT(ctx, 0)) {
                    ctx->f[3].u = ctx->f[0].u;
                }
            }
            LFS(0, F_65536);
            FS(1, F(0) * F(3));
            BL(0x80263950u, __cvt_fp2unsigned_802DCC4C);
            R(0) = 0;
            R(4) = rotl32(R(3), 16) & 0xFFFFu;
            gm_set_u16(R(1) + 8, R(4));
            gm_set_u16(R(1) + 10, R(3));
            gm_set_u16(R(1) + 12, R(0));
            gm_set_u16(R(1) + 14, R(0));
            gm_set_u16(R(1) + 16, R(0));
            gm_set_u16(R(1) + 18, R(0));
            gm_set_u16(R(1) + 20, R(0));
            BL(0x80263978u, OSDisableInterrupts_801B1140);
            R(4) = gm_u32(R(31) + 0);
            NV_R(29, R(3));
            if (CMPS(R(4), 0) != 0) {
                R(3) = R(4) + 206;
                R(4) = R(1) + 8;
                R(5) = 14;
                BL(0x802639A0u, hle_memcpy);
                R(0) = gm_u32(R(31) + 4);
                R(3) = R(29);
                R(0) = R(0) & 0xFFFDFFFFu;
                R(0) = R(0) | 0x10000u;
                gm_set_u32(R(31) + 4, R(0));
                BL(0x802639B8u, hle_OSRestoreInterrupts);
            } else {
                BL(0x8026398Cu, hle_OSRestoreInterrupts);
            }
        }
        R(3) = R(30);
        BL(0x80263A44u, hle_OSRestoreInterrupts);
    } else {
        BL(0x802638E8u, hle_OSRestoreInterrupts);
    }
}

/* 0x80263A70: calls OSDisableInterrupts, OSRestoreInterrupts; a 80-byte frame */
static void nsnd_63a70(GM_CTX) {
    I2_FN(0x80263A70u);
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(28, R(3));
    BL(0x80263AACu, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(28) + 0);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        LFS(0, F_32767);
        R(3) = 0x10000u;
        NV_R(30, R(3) - 1);
        FS(1, F(0) * F(30));
        FS(0, F(0) * F(31));
        ctx->f[1].u = fctiw_bits(F(1), 1);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 8); st64(base, ea_, ctx->f[1].u); }
        R(3) = gm_u32(R(1) + 12);
        { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(30));
        R(4) = gm_u32(R(1) + 20);
        if (!CR_BIT(ctx, 1)) {
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
            NV_R(30, R(3) & ~R(0));
        }
        R(3) = 0x10000u;
        NV_R(29, R(3) - 1);
        if (CMPS(R(4), R(29)) <= 0) {
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
            NV_R(29, R(4) & ~R(0));
        }
        BL(0x80263B24u, OSDisableInterrupts_801B1140);
        R(0) = gm_u32(R(28) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(28) + 12);
            if (CMPS(R(0), 0) != 0) {
                R(0) = 0;
                gm_set_u16(R(28) + 8, R(29));
                gm_set_u8(R(28) + 12, R(0));
            }
            gm_set_u16(R(28) + 14, R(30));
            BL(0x80263B58u, hle_OSRestoreInterrupts);
        } else {
            BL(0x80263B34u, hle_OSRestoreInterrupts);
        }
        R(3) = R(31);
        BL(0x80263B60u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80263AC0u, hle_OSRestoreInterrupts);
    }
}

/* 0x80263B90: calls OSDisableInterrupts, OSRestoreInterrupts, memcpy, fn_801A3290; a 48-byte frame
 * */
static void nsnd_63b90(GM_CTX) {
    I2_FN(0x80263B90u);
    NV_R(31, R(3));
    NV_R(28, R(4));
    BL(0x80263BB8u, OSDisableInterrupts_801B1140);
    R(4) = gm_u32(R(31) + 0);
    NV_R(30, R(3));
    cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 6)) {
        if (CMPU(R(28), 0x3E80u) < 0) {
            R(3) = 0;
            if (!CR_BIT(ctx, 6)) {
                R(0) = gm_u16(R(4) + 226);
                if (CMPU(R(0), 0x1u) == 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(3) = 1;
                R(0) = 0;
                gm_set_u16(R(1) + 16, R(3));
                R(3) = R(28);
                R(4) = R(1) + 20;
                R(5) = R(1) + 22;
                gm_set_u16(R(1) + 18, R(0));
                BL(0x80263CB8u, fn_801A3290);
                BL(0x80263CBCu, OSDisableInterrupts_801B1140);
                R(4) = gm_u32(R(31) + 0);
                NV_R(29, R(3));
                if (CMPS(R(4), 0) != 0) {
                    R(3) = R(4) + 226;
                    R(4) = R(1) + 16;
                    R(5) = 8;
                    BL(0x80263CE4u, hle_memcpy);
                    R(0) = gm_u32(R(31) + 4);
                    R(3) = R(29);
                    R(0) = R(0) | 0x80000u;
                    gm_set_u32(R(31) + 4, R(0));
                    BL(0x80263CF8u, hle_OSRestoreInterrupts);
                } else {
                    BL(0x80263CD0u, hle_OSRestoreInterrupts);
                }
            } else {
                R(3) = R(28);
                R(4) = R(1) + 10;
                R(5) = R(1) + 8;
                BL(0x80263C58u, fn_801A3290);
                NV_R(28, gm_u16(R(1) + 8));
                NV_R(29, gm_u16(R(1) + 10));
                BL(0x80263C64u, OSDisableInterrupts_801B1140);
                R(4) = gm_u32(R(31) + 0);
                if (CMPS(R(4), 0) != 0) {
                    gm_set_u16(R(4) + 230, R(29));
                    R(4) = gm_u32(R(31) + 0);
                    gm_set_u16(R(4) + 232, R(28));
                    R(0) = gm_u32(R(31) + 4);
                    R(0) = R(0) | 0x100000u;
                    gm_set_u32(R(31) + 4, R(0));
                    BL(0x80263C94u, hle_OSRestoreInterrupts);
                } else {
                    BL(0x80263C74u, hle_OSRestoreInterrupts);
                }
            }
        } else {
            R(0) = 0;
            gm_set_u16(R(1) + 24, R(0));
            gm_set_u16(R(1) + 26, R(0));
            BL(0x80263BE8u, OSDisableInterrupts_801B1140);
            R(4) = gm_u32(R(31) + 0);
            NV_R(29, R(3));
            if (CMPS(R(4), 0) != 0) {
                R(3) = R(4) + 226;
                R(4) = R(1) + 24;
                R(5) = 8;
                BL(0x80263C10u, hle_memcpy);
                R(0) = gm_u32(R(31) + 4);
                R(3) = R(29);
                R(0) = R(0) | 0x80000u;
                gm_set_u32(R(31) + 4, R(0));
                BL(0x80263C24u, hle_OSRestoreInterrupts);
            } else {
                BL(0x80263BFCu, hle_OSRestoreInterrupts);
            }
        }
        R(3) = R(30);
        BL(0x80263D00u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80263BCCu, hle_OSRestoreInterrupts);
    }
}

/* 0x80263D20: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80260860, memcpy; virtual calls; a
 * 112-byte frame */
static void nsnd_63d20(GM_CTX) {
    I2_FN(0x80263D20u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    NV_R(25, R(4));
    BL(0x80263D48u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 0);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        BL(0x80263D64u, hle_fn_80260860);
        R(3) = GM_HA(D_803FC600);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
        R(0) = rotl32(R(25), 2) & 0x3FCu;
        R(4) = 1;
        R(3) = D_803FC600;
        R(3) = gm_u32(R(3) + R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0;
        }
        if (CMPS(R(3), 0) == 0) {
            R(4) = 0;
        }
        if (CMPS(R(4), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            ctx->f[1].u = ctx->f[31].u;
            R(4) = R(25);
            R(5) = R(1) + 8;
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x80263E10u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(4) = gm_u32(R(31) + 0);
            R(3) = 0;
            if (CMPS(R(4), 0) != 0) {
                R(0) = gm_u16(R(4) + 234);
                if (CMPU(R(0), 0x2u) == 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(6) = gm_u16(R(1) + 8);
                R(7) = 0;
                R(5) = gm_u16(R(1) + 10);
                R(8) = 2;
                R(4) = gm_u16(R(1) + 12);
                R(3) = gm_u16(R(1) + 14);
                R(0) = gm_u16(R(1) + 16);
                gm_set_u16(R(1) + 20, R(8));
                gm_set_u16(R(1) + 22, R(7));
                gm_set_u16(R(1) + 24, R(7));
                gm_set_u16(R(1) + 26, R(7));
                gm_set_u16(R(1) + 28, R(7));
                gm_set_u16(R(1) + 30, R(6));
                gm_set_u16(R(1) + 32, R(5));
                gm_set_u16(R(1) + 34, R(4));
                gm_set_u16(R(1) + 36, R(3));
                gm_set_u16(R(1) + 38, R(0));
                BL(0x80263EE4u, OSDisableInterrupts_801B1140);
                R(4) = gm_u32(R(31) + 0);
                NV_R(29, R(3));
                if (CMPS(R(4), 0) != 0) {
                    R(3) = R(4) + 234;
                    R(4) = R(1) + 20;
                    R(5) = 20;
                    BL(0x80263F0Cu, hle_memcpy);
                    R(0) = gm_u32(R(31) + 4);
                    R(3) = R(29);
                    R(0) = R(0) | 0x200000u;
                    gm_set_u32(R(31) + 4, R(0));
                    BL(0x80263F20u, hle_OSRestoreInterrupts);
                } else {
                    BL(0x80263EF8u, hle_OSRestoreInterrupts);
                }
            } else {
                NV_R(25, gm_u16(R(1) + 16));
                NV_R(26, gm_u16(R(1) + 14));
                NV_R(27, gm_u16(R(1) + 12));
                NV_R(28, gm_u16(R(1) + 10));
                NV_R(29, gm_u16(R(1) + 8));
                BL(0x80263E50u, OSDisableInterrupts_801B1140);
                R(4) = gm_u32(R(31) + 0);
                if (CMPS(R(4), 0) != 0) {
                    gm_set_u16(R(4) + 244, R(29));
                    R(4) = gm_u32(R(31) + 0);
                    gm_set_u16(R(4) + 246, R(28));
                    R(4) = gm_u32(R(31) + 0);
                    gm_set_u16(R(4) + 248, R(27));
                    R(4) = gm_u32(R(31) + 0);
                    gm_set_u16(R(4) + 250, R(26));
                    R(4) = gm_u32(R(31) + 0);
                    gm_set_u16(R(4) + 252, R(25));
                    R(0) = gm_u32(R(31) + 4);
                    R(0) = R(0) | 0x400000u;
                    gm_set_u32(R(31) + 4, R(0));
                    BL(0x80263E98u, hle_OSRestoreInterrupts);
                } else {
                    BL(0x80263E60u, hle_OSRestoreInterrupts);
                }
            }
        } else {
            R(0) = 0;
            gm_set_u16(R(1) + 40, R(0));
            gm_set_u16(R(1) + 42, R(0));
            gm_set_u16(R(1) + 44, R(0));
            gm_set_u16(R(1) + 46, R(0));
            gm_set_u16(R(1) + 48, R(0));
            BL(0x80263DB4u, OSDisableInterrupts_801B1140);
            R(4) = gm_u32(R(31) + 0);
            NV_R(29, R(3));
            if (CMPS(R(4), 0) != 0) {
                R(3) = R(4) + 234;
                R(4) = R(1) + 40;
                R(5) = 20;
                BL(0x80263DDCu, hle_memcpy);
                R(0) = gm_u32(R(31) + 4);
                R(3) = R(29);
                R(0) = R(0) | 0x200000u;
                gm_set_u32(R(31) + 4, R(0));
                BL(0x80263DF0u, hle_OSRestoreInterrupts);
            } else {
                BL(0x80263DC8u, hle_OSRestoreInterrupts);
            }
        }
        R(3) = R(30);
        BL(0x80263F28u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80263D5Cu, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 104;
    BL(0x80263F34u, __restore_gpr_entry_802DCDB8);
}

/* 0x80263F50: calls OSDisableInterrupts, OSRestoreInterrupts, memcpy, fn_802839D0, fn_80264950; a
 * 80-byte frame */
static void nsnd_63f50(GM_CTX) {
    I2_FN(0x80263F50u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80263F74u, OSDisableInterrupts_801B1140);
    R(4) = gm_u32(R(29) + 0);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 6)) {
        if (CMPS(R(30), 0) != 0) {
            R(3) = 0;
            if (!CR_BIT(ctx, 6)) {
                R(0) = gm_u16(R(4) + 316);
                if (CMPU(R(0), 0x2u) == 0) {
                    R(3) = 1;
                }
            }
            if (CMPS(R(3), 0) == 0) {
                R(0) = 0;
                R(3) = 2;
                gm_set_u16(R(1) + 20, R(3));
                R(3) = R(30);
                R(4) = R(1) + 30;
                R(5) = R(1) + 32;
                gm_set_u16(R(1) + 22, R(0));
                R(6) = R(1) + 34;
                R(7) = R(1) + 36;
                R(8) = R(1) + 38;
                gm_set_u16(R(1) + 24, R(0));
                gm_set_u16(R(1) + 26, R(0));
                gm_set_u16(R(1) + 28, R(0));
                BL(0x8026407Cu, hle_fn_802839D0);
                BL(0x80264080u, OSDisableInterrupts_801B1140);
                R(4) = gm_u32(R(29) + 0);
                NV_R(30, R(3));
                if (CMPS(R(4), 0) != 0) {
                    R(3) = R(4) + 316;
                    R(4) = R(1) + 20;
                    R(5) = 20;
                    BL(0x802640A8u, hle_memcpy);
                    R(0) = gm_u32(R(29) + 4);
                    R(3) = R(30);
                    R(0) = R(0) | 0x10000000u;
                    gm_set_u32(R(29) + 4, R(0));
                    BL(0x802640BCu, hle_OSRestoreInterrupts);
                } else {
                    BL(0x80264094u, hle_OSRestoreInterrupts);
                }
            } else {
                R(3) = R(30);
                R(4) = R(1) + 16;
                R(5) = R(1) + 14;
                R(6) = R(1) + 12;
                R(7) = R(1) + 10;
                R(8) = R(1) + 8;
                BL(0x8026401Cu, hle_fn_802839D0);
                R(5) = gm_u16(R(1) + 16);
                R(3) = R(29);
                R(6) = gm_u16(R(1) + 14);
                R(4) = 2;
                R(7) = gm_u16(R(1) + 12);
                R(8) = gm_u16(R(1) + 10);
                R(9) = gm_u16(R(1) + 8);
                CR_SETBIT(ctx, 6, 0);       /* (crclr 6: no float arguments for the variadic callee) */
                BL(0x80264040u, hle_fn_80264950);
            }
        } else {
            R(0) = 0;
            gm_set_u16(R(1) + 40, R(0));
            BL(0x80263FA0u, OSDisableInterrupts_801B1140);
            R(4) = gm_u32(R(29) + 0);
            NV_R(30, R(3));
            if (CMPS(R(4), 0) != 0) {
                R(3) = R(4) + 316;
                R(4) = R(1) + 40;
                R(5) = 20;
                BL(0x80263FC8u, hle_memcpy);
                R(0) = gm_u32(R(29) + 4);
                R(3) = R(30);
                R(0) = R(0) | 0x10000000u;
                gm_set_u32(R(29) + 4, R(0));
                BL(0x80263FDCu, hle_OSRestoreInterrupts);
            } else {
                BL(0x80263FB4u, hle_OSRestoreInterrupts);
            }
        }
        R(3) = R(31);
        BL(0x802640C4u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80263F88u, hle_OSRestoreInterrupts);
    }
}

/* 0x80264220: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_64220(GM_CTX) {
    I2_FN(0x80264220u);
    NV_R(31, R(3));
    BL(0x80264238u, OSDisableInterrupts_801B1140);
    R(5) = gm_u32(R(31) + 0);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u16(R(31) + 8);
        R(4) = GM_HA(D_2AAAAAAB);
        gm_set_u16(R(5) + 146, R(0));
        R(4) = D_2AAAAAAB;
        R(6) = -1;
        R(7) = gm_u16(R(31) + 14);
        R(0) = gm_u16(R(31) + 8);
        R(0) = R(7) - R(0);
        R(0) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
        R(4) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) + R(4);
        R(8) = (uint32_t)(int16_t)R(0);
        R(0) = (uint32_t)-(int32_t)R(8);
        R(0) = R(0) & ~R(8);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(8) + R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(6) = 1;
        }
        R(0) = (int32_t)R(6) * 96;
        R(5) = gm_u16(R(31) + 8);
        R(4) = gm_u16(R(31) + 8);
        R(0) = R(4) + R(0);
        R(4) = R(7) - R(0);
        CR0(ctx, R(4));
        R(0) = (int32_t)R(8) * 96;
        R(0) = R(5) + R(0);
        if (CR_BIT(ctx, 0)) {
            R(4) = (uint32_t)-(int32_t)R(4);
        }
        R(0) = R(7) - R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = (uint32_t)-(int32_t)R(0);
        }
        if (CMPS(R(0), R(4)) >= 0) {
            R(4) = gm_u32(R(31) + 0);
            gm_set_u16(R(4) + 148, R(6));
        } else {
            R(4) = gm_u32(R(31) + 0);
            gm_set_u16(R(4) + 148, R(8));
        }
        R(6) = gm_u32(R(31) + 0);
        R(4) = gm_u16(R(31) + 8);
        R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 148);
        R(0) = (int32_t)R(0) * 96;
        R(0) = R(4) + R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(4) = 0x10000u;
            R(5) = R(4) - 1;
            if (CMPS(R(0), R(5)) > 0) {
                R(0) = gm_u16(R(31) + 8);
                R(4) = GM_HA(D_2AAAAAAB);
                R(4) = D_2AAAAAAB;
                R(0) = R(5) - R(0);
                R(0) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
                R(4) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(4);
                gm_set_u16(R(6) + 148, R(0));
            }
        } else {
            R(0) = gm_u16(R(31) + 8);
            R(4) = GM_HA(D_2AAAAAAB);
            R(4) = D_2AAAAAAB;
            R(0) = (uint32_t)-(int32_t)R(0);
            R(0) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
            R(4) = rotl32(R(0), 1) & 0x1u;
            R(0) = R(0) + R(4);
            gm_set_u16(R(6) + 148, R(0));
        }
        R(4) = gm_u32(R(31) + 0);
        R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 148);
        if (CMPS(R(0), 0) == 0) {
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 10);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u16(R(31) + 14);
                gm_set_u16(R(4) + 146, R(0));
            }
        }
        R(4) = gm_u32(R(31) + 4);
        R(0) = 0;
        R(5) = gm_u32(R(31) + 0);
        R(4) = R(4) & 0xFFFFFDFFu;
        R(6) = R(4) | 0x100u;
        gm_set_u32(R(31) + 4, R(6));
        R(4) = gm_u16(R(5) + 146);
        gm_set_u16(R(31) + 8, R(4));
        R(4) = (uint32_t)(int16_t)gm_u16(R(5) + 148);
        gm_set_u16(R(31) + 10, R(4));
        R(4) = gm_u32(R(5) + 28);
        R(4) = R(4) |R(6);
        gm_set_u32(R(5) + 28, R(4));
        gm_set_u32(R(31) + 4, R(0));
        BL(0x802643B8u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80264248u, hle_OSRestoreInterrupts);
    }
}

/* 0x80264400: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_64400(GM_CTX) {
    I2_FN(0x80264400u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    NV_R(29, R(4));
    BL(0x80264428u, OSDisableInterrupts_801B1140);
    R(6) = gm_u32(R(30) + 0);
    if (CMPS(R(6), 0) != 0) {
        R(4) = gm_u16(R(29) + 0);
        R(5) = R(6) + 62;
        gm_set_u16(R(6) + 60, R(4));
        R(0) = 0;
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(0) | 0x1u;
        }
        R(6) = gm_u16(R(29) + 2);
        R(4) = R(29) + 4;
        gm_set_u16(R(5) + 0, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x5u;
        }
        R(6) = gm_u16(R(4) + 0);
        gm_set_u16(R(5) + 2, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x2u;
        }
        R(6) = gm_u16(R(4) + 2);
        gm_set_u16(R(5) + 4, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x6u;
        }
        R(6) = gm_u16(R(4) + 4);
        gm_set_u16(R(5) + 6, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x10000u;
        }
        R(6) = gm_u16(R(4) + 6);
        gm_set_u16(R(5) + 8, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x50000u;
        }
        R(6) = gm_u16(R(4) + 8);
        gm_set_u16(R(5) + 10, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x20000u;
        }
        R(6) = gm_u16(R(4) + 10);
        gm_set_u16(R(5) + 12, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x60000u;
        }
        R(6) = gm_u16(R(4) + 12);
        gm_set_u16(R(5) + 14, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x200000u;
        }
        R(6) = gm_u16(R(4) + 14);
        gm_set_u16(R(5) + 16, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0xA00000u;
        }
        R(6) = gm_u16(R(4) + 16);
        gm_set_u16(R(5) + 18, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x400000u;
        }
        R(6) = gm_u16(R(4) + 18);
        gm_set_u16(R(5) + 20, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0xC00000u;
        }
        R(6) = gm_u16(R(4) + 20);
        gm_set_u16(R(5) + 22, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x4000000u;
        }
        R(6) = gm_u16(R(4) + 22);
        gm_set_u16(R(5) + 24, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x14000000u;
        }
        R(6) = gm_u16(R(4) + 24);
        gm_set_u16(R(5) + 26, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x8000000u;
        }
        R(6) = gm_u16(R(4) + 26);
        gm_set_u16(R(5) + 28, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x18000000u;
        }
        R(6) = gm_u16(R(4) + 28);
        gm_set_u16(R(5) + 30, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x8u;
        }
        R(6) = gm_u16(R(4) + 30);
        gm_set_u16(R(5) + 32, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x18u;
        }
        R(6) = gm_u16(R(4) + 32);
        gm_set_u16(R(5) + 34, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x80000u;
        }
        R(6) = gm_u16(R(4) + 34);
        gm_set_u16(R(5) + 36, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x180000u;
        }
        R(6) = gm_u16(R(4) + 36);
        gm_set_u16(R(5) + 38, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x1000000u;
        }
        R(6) = gm_u16(R(4) + 38);
        gm_set_u16(R(5) + 40, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x3000000u;
        }
        R(6) = gm_u16(R(4) + 40);
        gm_set_u16(R(5) + 42, R(6));
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(0) | 0x20000000u;
        }
        R(4) = gm_u16(R(4) + 42);
        gm_set_u16(R(5) + 44, R(4));
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(0) | 0x60000000u;
        }
        R(4) = gm_u32(R(30) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        gm_set_u32(R(4) + 52, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 4);
            R(0) = R(0) | 0x12u;
            gm_set_u32(R(30) + 4, R(0));
        } else {
            R(4) = gm_u32(R(30) + 0);
            R(0) = gm_u32(R(4) + 28);
            R(0) = R(0) | 0x12u;
            gm_set_u32(R(4) + 28, R(0));
        }
        BL(0x8026465Cu, hle_OSRestoreInterrupts);
    } else {
        BL(0x80264438u, hle_OSRestoreInterrupts);
    }
}

/* 0x80264680: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_64680(GM_CTX) {
    I2_FN(0x80264680u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x802646A0u, OSDisableInterrupts_801B1140);
    R(4) = gm_u32(R(30) + 0);
    if (CMPS(R(4), 0) != 0) {
        if (CMPS(R(31), 0) == 0) {
            R(0) = 2;
            gm_set_u16(R(4) + 48, R(0));
        } else {
            if (CMPU(R(31), 0x1u) == 0) {
                R(0) = 1;
                gm_set_u16(R(4) + 48, R(0));
            } else {
                if (CMPU(R(31), 0x2u) == 0) {
                    R(0) = 0;
                    gm_set_u16(R(4) + 48, R(0));
                    R(4) = gm_u32(R(30) + 0);
                    gm_set_u16(R(4) + 50, R(0));
                } else {
                    if (CMPU(R(31), 0x3u) == 0) {
                        R(0) = 0;
                        gm_set_u16(R(4) + 48, R(0));
                        R(0) = 1;
                        R(4) = gm_u32(R(30) + 0);
                        gm_set_u16(R(4) + 50, R(0));
                    } else {
                        if (CMPU(R(31), 0x4u) == 0) {
                            R(0) = 0;
                            gm_set_u16(R(4) + 48, R(0));
                            R(0) = 2;
                            R(4) = gm_u32(R(30) + 0);
                            gm_set_u16(R(4) + 50, R(0));
                        }
                    }
                }
            }
        }
        R(0) = gm_u32(R(30) + 4);
        R(0) = R(0) | 0x1u;
        gm_set_u32(R(30) + 4, R(0));
        BL(0x80264748u, hle_OSRestoreInterrupts);
    } else {
        BL(0x802646B0u, hle_OSRestoreInterrupts);
    }
}

/* 0x80264760: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_64760(GM_CTX) {
    I2_FN(0x80264760u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x80264780u, OSDisableInterrupts_801B1140);
    R(5) = gm_u32(R(31) + 0);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u16(R(30) + 0);
        R(4) = R(5) + 260;
        gm_set_u16(R(5) + 258, R(0));
        R(6) = 0;
        if (CMPS(R(0), 0) != 0) {
            R(6) = R(6) | 0x1u;
        }
        R(0) = gm_u16(R(30) + 2);
        R(5) = R(30) + 4;
        gm_set_u16(R(4) + 0, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x2u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 0);
        gm_set_u16(R(4) + 2, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x4u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 2);
        gm_set_u16(R(4) + 4, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x8u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 4);
        gm_set_u16(R(4) + 6, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x10u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 6);
        gm_set_u16(R(4) + 8, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x20u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 8);
        gm_set_u16(R(4) + 10, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x40u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 10);
        gm_set_u16(R(4) + 12, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x80u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 12);
        gm_set_u16(R(4) + 14, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x100u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 14);
        gm_set_u16(R(4) + 16, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x200u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 16);
        gm_set_u16(R(4) + 18, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x400u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 18);
        gm_set_u16(R(4) + 20, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x800u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 20);
        gm_set_u16(R(4) + 22, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x1000u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 22);
        gm_set_u16(R(4) + 24, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x2000u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 24);
        gm_set_u16(R(4) + 26, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x4000u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(0) = gm_u16(R(5) + 26);
        gm_set_u16(R(4) + 28, R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(6) | 0x8000u;
            R(6) = R(0) & 0xFFFFu;
        }
        R(4) = gm_u32(R(31) + 0);
        gm_set_u16(R(4) + 256, R(6));
        R(0) = gm_u32(R(31) + 4);
        R(0) = R(0) | 0x3000000u;
        gm_set_u32(R(31) + 4, R(0));
        BL(0x80264934u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80264790u, hle_OSRestoreInterrupts);
    }
}

/* 0x80264950: calls OSDisableInterrupts, OSRestoreInterrupts, __va_arg; a 160-byte frame */
static void nsnd_64950(GM_CTX) {
    I2_FN(0x80264950u);
    NV_R(31, R(3));
    NV_R(26, R(4));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(1) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(1) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(1) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(1) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(1) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(1) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(1) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(1) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    gm_set_u32(R(1) + 8, R(3));
    gm_set_u32(R(1) + 12, R(4));
    gm_set_u32(R(1) + 16, R(5));
    gm_set_u32(R(1) + 20, R(6));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(10));
    BL(0x802649B4u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 0);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(26), 0x1u) != 0) {
            if (CMPU(R(26), 0x2u) != 0) {
                BL(0x802649F0u, hle_OSRestoreInterrupts);
                R(11) = R(1) + 160;
                return;
            } else {
                NV_R(27, 5);
            }
        } else {
            NV_R(27, 2);
        }
        R(3) = R(1) + 168;
        R(0) = R(1) + 8;
        R(4) = 0x2000000u;
        gm_set_u32(R(1) + 116, R(4));
        NV_R(29, R(1) + 104);
        NV_R(28, 0);
        gm_set_u32(R(1) + 120, R(3));
        gm_set_u32(R(1) + 124, R(0));
        for (;;) {
            if (CMPS(R(28), R(27)) < 0) {
                GM_LOOP();
                R(3) = R(1) + 116;
                R(4) = 1;
                BL(0x80264A24u, __va_arg_802DC6B8);
                R(0) = gm_u32(R(3) + 0);
                NV_R(28, R(28) + 1);
                gm_set_u16(R(29) + 0, R(0));
                NV_R(29, R(29) + 2);
            } else {
                break;
            }
        }
        if (CMPU(R(26), 0x1u) != 0) {
            R(3) = gm_u32(R(31) + 0);
            R(0) = gm_u16(R(1) + 104);
            gm_set_u16(R(3) + 326, R(0));
            R(0) = gm_u16(R(1) + 106);
            R(3) = gm_u32(R(31) + 0);
            R(5) = gm_u16(R(1) + 108);
            gm_set_u16(R(3) + 328, R(0));
            R(4) = gm_u16(R(1) + 110);
            R(3) = gm_u32(R(31) + 0);
            R(0) = gm_u16(R(1) + 112);
            gm_set_u16(R(3) + 330, R(5));
            R(3) = gm_u32(R(31) + 0);
            gm_set_u16(R(3) + 332, R(4));
            R(3) = gm_u32(R(31) + 0);
            gm_set_u16(R(3) + 334, R(0));
            R(0) = gm_u32(R(31) + 4);
            R(0) = R(0) | 0x40000000u;
            gm_set_u32(R(31) + 4, R(0));
        } else {
            R(3) = gm_u32(R(31) + 0);
            R(0) = gm_u16(R(1) + 104);
            gm_set_u16(R(3) + 320, R(0));
            R(0) = gm_u16(R(1) + 106);
            R(3) = gm_u32(R(31) + 0);
            gm_set_u16(R(3) + 322, R(0));
            R(0) = gm_u32(R(31) + 4);
            R(0) = R(0) | 0x20000000u;
            gm_set_u32(R(31) + 4, R(0));
        }
        R(3) = R(30);
        BL(0x80264ABCu, hle_OSRestoreInterrupts);
    } else {
        BL(0x802649C8u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 160;
}

/* 0x80264B70: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void nsnd_64b70(GM_CTX) {
    I2_FN(0x80264B70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80264BA4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0xCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80264BB4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80264BC8u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80264BD8u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80264CD0: calls OSDisableInterrupts, __register_global_object, fn_801A0300, fn_80261DB0,
 * nw4r::ut::detail::LinkListImpl::Erase, fn_80229160, OSRestoreInterrupts, fn_802290C0,
 * fn_80261D60, fn_801A0380, fn_802643D0; virtual calls; a 96-byte frame */
static void nsnd_64cd0(GM_CTX) {
    I2_FN(0x80264CD0u);
    NV_R(22, R(3));
    NV_R(23, R(4));
    NV_R(24, R(5));
    NV_R(25, R(6));
    BL(0x80264CF8u, OSDisableInterrupts_801B1140);
    NV_R(21, R(3));
    BL(0x80264D00u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(22) + 24);
    NV_R(20, R(3));
    if (CMPS(R(0), 0) != 0) {
        NV_R(27, GM_HA(D_803FC91C));
        NV_R(28, 0);
        NV_R(27, D_803FC91C);
        NV_R(29, 0x80260000u);
        NV_R(30, 0x80400000u);
        NV_R(31, 1);
        NV_R(17, R(27) + 16);
        for (;;) {
            R(0) = gm_u32(R(22) + 24);
            if (CMPS(R(0), 0) != 0) {
                GM_LOOP();
                R(3) = gm_u32(R(22) + 28);
                R(12) = gm_u32(R(3) - 8);
                NV_R(26, R(3) - 64);
                if (CMPS(R(12), 0) != 0) {
                    R(3) = R(26);
                    R(5) = gm_u32(R(26) + 60);
                    R(4) = 1;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80264D58u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
                R(0) = gm_u8(D_8042ACF0);
                R(0) = (uint32_t)(int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(27) + 4;
                    R(6) = R(27) + 16;
                    R(7) = R(27) + 28;
                    gm_set_u32(R(27) + 0, R(28));
                    R(3) = R(27);
                    R(4) = R(29) + 19312;
                    gm_set_u32(R(27) + 4, R(0));
                    R(5) = R(30) - 14064;
                    gm_set_u32(R(27) + 8, R(0));
                    gm_set_u32(R(27) + 12, R(28));
                    gm_set_u32(R(27) + 16, R(6));
                    gm_set_u32(R(27) + 20, R(6));
                    gm_set_u32(R(27) + 24, R(28));
                    gm_set_u32(R(27) + 28, R(7));
                    gm_set_u32(R(27) + 32, R(7));
                    gm_set_u8(R(27) + 36, R(28));
                    BL(0x80264DA8u, __register_global_object_802DC780);
                    gm_set_u8(D_8042ACF0, R(31));
                }
                BL(0x80264DB0u, OSDisableInterrupts_801B1140);
                R(0) = gm_u32(R(26) + 0);
                NV_R(19, R(3));
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(26) + 0);
                    BL(0x80264DC8u, fn_801A0300);
                }
                R(3) = R(26);
                R(4) = -1;
                BL(0x80264DD4u, hle_fn_80261DB0);
                BL(0x80264DD8u, OSDisableInterrupts_801B1140);
                R(0) = gm_u8(R(26) + 29);
                NV_R(18, R(3));
                if (CMPS(R(0), 0) == 0) {
                    NV_R(26, R(26) + 64);
                    R(3) = R(27);
                    R(4) = R(26);
                    BL(0x80264E0Cu, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
                } else {
                    NV_R(26, R(26) + 64);
                    R(3) = R(27) + 24;
                    R(4) = R(26);
                    BL(0x80264DF8u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
                }
                gm_set_u32(R(1) + 12, R(17));
                R(5) = R(26);
                R(3) = R(27) + 12;
                R(4) = R(1) + 12;
                BL(0x80264E20u, hle_fn_80229160);
                R(3) = R(18);
                BL(0x80264E28u, hle_OSRestoreInterrupts);
                R(3) = R(19);
                BL(0x80264E30u, hle_OSRestoreInterrupts);
            } else {
                break;
            }
        }
    }
    R(0) = gm_u32(R(22) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(22) + 16);
        R(3) = R(22) + 12;
        gm_set_u32(R(1) + 16, R(5));
        R(4) = R(1) + 16;
        NV_R(17, R(5) - 64);
        BL(0x80264E70u, hle_fn_802290C0);
        cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
        NV_R(19, R(17));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(17);
            BL(0x80264E84u, hle_fn_80261D60);
            NV_R(19, R(3));
        }
        R(0) = R(22) + 4;
        gm_set_u32(R(1) + 20, R(0));
        R(3) = R(22);
        R(4) = R(1) + 20;
        R(5) = R(17) + 64;
        BL(0x80264EA0u, hle_fn_80229160);
        R(3) = R(20);
        BL(0x80264EA8u, hle_OSRestoreInterrupts);
    } else {
        R(3) = R(20);
        BL(0x80264E50u, hle_OSRestoreInterrupts);
        NV_R(19, 0);
    }
    if (CMPS(R(19), 0) != 0) {
        R(4) = GM_HA(FN_802626F0);
        R(3) = R(23);
        R(5) = R(19);
        R(4) = FN_802626F0;
        BL(0x80264ED4u, fn_801A0380);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(19);
            BL(0x80264F5Cu, hle_fn_802643D0);
            gm_set_u32(R(19) + 56, R(24));
            R(3) = R(21);
            gm_set_u32(R(19) + 60, R(25));
            BL(0x80264F6Cu, hle_OSRestoreInterrupts);
            R(3) = R(19);
        } else {
            R(3) = R(19);
            R(4) = -1;
            BL(0x80264EECu, hle_fn_80261DB0);
            BL(0x80264EF0u, OSDisableInterrupts_801B1140);
            R(0) = gm_u8(R(19) + 29);
            NV_R(18, R(3));
            if (CMPS(R(0), 0) == 0) {
                NV_R(17, R(19) + 64);
                R(3) = R(22);
                R(4) = R(17);
                BL(0x80264F24u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
            } else {
                NV_R(17, R(19) + 64);
                R(3) = R(22) + 24;
                R(4) = R(17);
                BL(0x80264F10u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
            }
            R(0) = R(22) + 16;
            gm_set_u32(R(1) + 8, R(0));
            R(5) = R(17);
            R(3) = R(22) + 12;
            R(4) = R(1) + 8;
            BL(0x80264F3Cu, hle_fn_80229160);
            R(3) = R(18);
            BL(0x80264F44u, hle_OSRestoreInterrupts);
            R(3) = R(21);
            BL(0x80264F4Cu, hle_OSRestoreInterrupts);
            R(3) = 0;
        }
    } else {
        R(3) = R(21);
        BL(0x80264EB8u, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
    R(11) = R(1) + 96;
}

/* 0x80264F90: calls OSDisableInterrupts, fn_801A0300, fn_80261DB0,
 * nw4r::ut::detail::LinkListImpl::Erase, fn_80229160, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_64f90(GM_CTX) {
    I2_FN(0x80264F90u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80264FB8u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(29) + 0);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(29) + 0);
        BL(0x80264FD0u, fn_801A0300);
    }
    R(3) = R(29);
    R(4) = -1;
    BL(0x80264FDCu, hle_fn_80261DB0);
    BL(0x80264FE0u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(29) + 29);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) == 0) {
        NV_R(29, R(29) + 64);
        R(3) = R(28);
        R(4) = R(29);
        BL(0x80265014u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    } else {
        NV_R(29, R(29) + 64);
        R(3) = R(28) + 24;
        R(4) = R(29);
        BL(0x80265000u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    }
    R(0) = R(28) + 16;
    gm_set_u32(R(1) + 8, R(0));
    R(5) = R(29);
    R(3) = R(28) + 12;
    R(4) = R(1) + 8;
    BL(0x8026502Cu, hle_fn_80229160);
    R(3) = R(30);
    BL(0x80265034u, hle_OSRestoreInterrupts);
    R(3) = R(31);
    BL(0x8026503Cu, hle_OSRestoreInterrupts);
}

/* 0x80265060: calls OSDisableInterrupts, nw4r::ut::detail::LinkListImpl::Erase, fn_80229160,
 * OSRestoreInterrupts; a 32-byte frame */
static void nsnd_65060(GM_CTX) {
    I2_FN(0x80265060u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80265088u, OSDisableInterrupts_801B1140);
    R(0) = 1;
    gm_set_u8(R(29) + 29, R(0));
    NV_R(31, R(3));
    BL(0x80265098u, OSDisableInterrupts_801B1140);
    NV_R(29, R(29) + 64);
    NV_R(30, R(3));
    R(3) = R(28);
    R(4) = R(29);
    BL(0x802650ACu, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(0) = R(28) + 28;
    gm_set_u32(R(1) + 8, R(0));
    R(5) = R(29);
    R(3) = R(28) + 24;
    R(4) = R(1) + 8;
    BL(0x802650C4u, hle_fn_80229160);
    R(3) = R(30);
    BL(0x802650CCu, hle_OSRestoreInterrupts);
    R(3) = R(31);
    BL(0x802650D4u, hle_OSRestoreInterrupts);
}

/* 0x80265100: calls __register_global_object, OSDisableInterrupts, fn_801A0300, fn_80261DB0,
 * nw4r::ut::detail::LinkListImpl::Erase, fn_80229160, OSRestoreInterrupts; virtual calls; a 64-byte
 * frame */
static void nsnd_65100(GM_CTX) {
    I2_FN(0x80265100u);
    R(0) = gm_u32(R(3) + 24);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        NV_R(23, GM_HA(D_803FC91C));
        NV_R(24, 0);
        NV_R(23, D_803FC91C);
        NV_R(25, 0x80260000u);
        NV_R(26, 0x80400000u);
        NV_R(27, 1);
        NV_R(28, R(23) + 16);
        for (;;) {
            R(0) = gm_u32(R(31) + 24);
            if (CMPS(R(0), 0) != 0) {
                GM_LOOP();
                R(3) = gm_u32(R(31) + 28);
                R(12) = gm_u32(R(3) - 8);
                NV_R(22, R(3) - 64);
                if (CMPS(R(12), 0) != 0) {
                    R(3) = R(22);
                    R(5) = gm_u32(R(22) + 60);
                    R(4) = 1;
                    ctx->ctr = R(12);
                    ctx->lr = 0x8026516Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                }
                R(0) = gm_u8(D_8042ACF0);
                R(0) = (uint32_t)(int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(23) + 4;
                    R(6) = R(23) + 16;
                    R(7) = R(23) + 28;
                    gm_set_u32(R(23) + 0, R(24));
                    R(3) = R(23);
                    R(4) = R(25) + 19312;
                    gm_set_u32(R(23) + 4, R(0));
                    R(5) = R(26) - 14064;
                    gm_set_u32(R(23) + 8, R(0));
                    gm_set_u32(R(23) + 12, R(24));
                    gm_set_u32(R(23) + 16, R(6));
                    gm_set_u32(R(23) + 20, R(6));
                    gm_set_u32(R(23) + 24, R(24));
                    gm_set_u32(R(23) + 28, R(7));
                    gm_set_u32(R(23) + 32, R(7));
                    gm_set_u8(R(23) + 36, R(24));
                    BL(0x802651BCu, __register_global_object_802DC780);
                    gm_set_u8(D_8042ACF0, R(27));
                }
                BL(0x802651C4u, OSDisableInterrupts_801B1140);
                R(0) = gm_u32(R(22) + 0);
                NV_R(30, R(3));
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(22) + 0);
                    BL(0x802651DCu, fn_801A0300);
                }
                R(3) = R(22);
                R(4) = -1;
                BL(0x802651E8u, hle_fn_80261DB0);
                BL(0x802651ECu, OSDisableInterrupts_801B1140);
                R(0) = gm_u8(R(22) + 29);
                NV_R(29, R(3));
                if (CMPS(R(0), 0) == 0) {
                    NV_R(22, R(22) + 64);
                    R(3) = R(23);
                    R(4) = R(22);
                    BL(0x80265220u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
                } else {
                    NV_R(22, R(22) + 64);
                    R(3) = R(23) + 24;
                    R(4) = R(22);
                    BL(0x8026520Cu, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
                }
                gm_set_u32(R(1) + 8, R(28));
                R(5) = R(22);
                R(3) = R(23) + 12;
                R(4) = R(1) + 8;
                BL(0x80265234u, hle_fn_80229160);
                R(3) = R(29);
                BL(0x8026523Cu, hle_OSRestoreInterrupts);
                R(3) = R(30);
                BL(0x80265244u, hle_OSRestoreInterrupts);
            } else {
                R(11) = R(1) + 64;
                return;
            }
        }
    }
    R(11) = R(1) + 64;
}

/* 0x80265FB0: calls __dl__FPv; a 16-byte frame */
static void nsnd_65fb0(GM_CTX) {
    I2_FN(0x80265FB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80265FD8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* ================================================================== nw4r::snd::detail::BasicSound (by address: the last named function at or before) */

/* 0x80267300: a leaf */
static void nsnd_67300(GM_CTX) {
    gm_set_u32(R(3) + 4, R(4));
}

/* 0x80267310: a leaf */
static void nsnd_67310(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x80267390 nw4r::snd::detail::BasicSound::SetPlayerPriority: calls fn_8027A900; virtual calls; a
 * 16-byte frame */
static void nsnd_nw4r_snd_detail_BasicSound_SetPlayerPriority(GM_CTX) {
    I2_FN(0x80267390u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 16);
    gm_set_u8(R(3) + 152, R(4));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(31);
        BL(0x802673C0u, hle_fn_8027A900);
    }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ctx->lr = 0x802673D4u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802673F0: a leaf */
static void nsnd_673f0(GM_CTX) {

}

/* 0x80267420 nw4r::snd::detail::BasicSound::SetVolume: a leaf; a 32-byte frame */
static void nsnd_nw4r_snd_detail_BasicSound_SetVolume(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions) */
    LFS(0, F_0_E84C);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        ctx->f[1].u = ctx->f[0].u;
    }
    R(6) = gm_u32(R(3) + 168);
    R(0) = gm_u32(R(3) + 172);
    if (CMPS(R(0), R(6)) < 0) {
        R(5) = 0x43300000u;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 12, R(0));
        R(0) = R(6) ^ 0x80000000u;
        { uint32_t ea_ = D_I2F_SIGNED_E850; ctx->f[5].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 8, R(5));
        LFS(0, R(3) + 164);
        { uint32_t ea_ = (R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
        LFS(3, R(3) + 160);
        FS(4, F(2) - F(5));
        gm_set_u32(R(1) + 20, R(0));
        FS(2, F(0) - F(3));
        gm_set_u32(R(1) + 16, R(5));
        { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
        FS(2, F(4) * F(2));
        FS(0, F(0) - F(5));
        FS(0, F(2) / F(0));
        FS(0, F(3) + F(0));
    } else {
        LFS(0, R(3) + 164);
    }
    R(0) = 0;
    STFS(R(3) + 160, 0);
    STFS(R(3) + 164, 1);
    gm_set_u32(R(3) + 168, R(4));
    gm_set_u32(R(3) + 172, R(0));
}

/* 0x802674C0 nw4r::snd::detail::BasicSound::SetPan: a leaf */
static void nsnd_nw4r_snd_detail_BasicSound_SetPan(GM_CTX) {
    STFS(R(3) + 180, 1);
}

/* 0x802675F0: calls memcpy; virtual calls; a 32-byte frame */
static void nsnd_675f0(GM_CTX) {
    I2_FN(0x802675F0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u32(R(4) + 8);
    R(4) = gm_u32(R(4) + 16);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ctx->lr = 0x80267628u; ppc_call_indirect(ctx, base, ctx->ctr);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(30) + 12);
        R(5) = gm_u32(R(30) + 16);
        BL(0x80267640u, hle_memcpy);
        R(0) = gm_u32(R(30) + 0);
        R(3) = gm_u32(R(30) + 0);
        R(5) = gm_u32(R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(4) = gm_u32(R(30) + 8);
        R(0) = gm_u32(R(30) + 16);
        gm_set_u32(R(29) + 28, R(3));
        gm_set_u32(R(29) + 32, R(5));
        gm_set_u32(R(29) + 36, R(4));
        gm_set_u32(R(29) + 44, R(0));
        gm_set_u32(R(29) + 40, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31);
            R(5) = gm_u32(R(29) + 156);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x80267688u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 4) > 0) {
                R(3) = 4;
            }
            gm_set_u8(R(29) + 153, R(3));
        }
    }
}

/* 0x802676C0: virtual calls */
static void nsnd_676c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    R(6) = R(3);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(5) = R(4);
        R(12) = gm_u32(R(3) + 0);
        R(4) = gm_u32(R(6) + 12);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        R(3) = 0;
    }
}

/* 0x802676F4: a leaf */
static void nsnd_676f4(GM_CTX) {

}

/* 0x80267740: calls nw4r::snd::SoundHandle::DetachSound */
static void nsnd_67740(GM_CTX) {
    R(3) = gm_u32(R(3) + 8);
    hle_DetachSound__Q34nw4r3snd11SoundHandleFv(ctx, base);
}

/* 0x80267750: calls nw4r::snd::SoundHandle::DetachSound */
static void nsnd_67750(GM_CTX) {
    R(3) = gm_u32(R(3) + 12);
    hle_DetachSound__Q34nw4r3snd11SoundHandleFv(ctx, base);
}

/* 0x802677A0: calls __dl__FPv; a 16-byte frame */
static void nsnd_677a0(GM_CTX) {
    I2_FN(0x802677A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802677C8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802677E0: a leaf */
static void nsnd_677e0(GM_CTX) {
    R(3) = D_8042AD00;
}

/* 0x80267800: a leaf; a 32-byte frame */
static void nsnd_67800(GM_CTX) {
    GM_FN(0x80267800u); GM_NV_KEEP;
    R(4) = 111;
    R(0) = 0x43300000u;
    { uint32_t ea_ = D_I2F_SIGNED_E858; ctx->f[2].u = ld64(base, ea_); }
    R(3) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 12, R(3));
    gm_set_u32(R(1) + 8, R(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(3) = gm_u32(R(1) + 20);
    if (CMPS(R(3), 111) <= 0) {
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(4) = R(3) & ~R(0);
    }
    R(0) = (int32_t)R(4) * 10;
    R(3) = GM_HA(D_802F9028);
    R(3) = D_802F9028;
    R(7) = R(3) + R(0);
    R(8) = gm_u16(R(3) + R(0));
    R(6) = gm_u16(R(7) + 2);
    R(4) = gm_u16(R(7) + 4);
    R(3) = gm_u16(R(7) + 6);
    R(0) = gm_u16(R(7) + 8);
    gm_set_u16(R(5) + 0, R(8));
    gm_set_u16(R(5) + 2, R(6));
    gm_set_u16(R(5) + 4, R(4));
    gm_set_u16(R(5) + 6, R(3));
    gm_set_u16(R(5) + 8, R(0));
}

/* 0x80267920: a leaf; a 32-byte frame */
static void nsnd_67920(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions) */
    LFS(0, F_2_E860);
    R(4) = 121;
    R(3) = R(4) ^ 0x80000000u;
    FS(0, F(0) - F(1));
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_E858; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    FS(1, F(1) * F(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(3) = gm_u32(R(1) + 20);
    if (CMPS(R(3), 121) <= 0) {
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(4) = R(3) & ~R(0);
    }
    R(0) = (int32_t)R(4) * 10;
    R(3) = GM_HA(D_802F9854);
    R(3) = D_802F9854;
    R(7) = R(3) + R(0);
    R(8) = gm_u16(R(3) + R(0));
    R(6) = gm_u16(R(7) + 2);
    R(4) = gm_u16(R(7) + 4);
    R(3) = gm_u16(R(7) + 6);
    R(0) = gm_u16(R(7) + 8);
    gm_set_u16(R(5) + 0, R(8));
    gm_set_u16(R(5) + 2, R(6));
    gm_set_u16(R(5) + 4, R(4));
    gm_set_u16(R(5) + 6, R(3));
    gm_set_u16(R(5) + 8, R(0));
}

/* 0x802679C0: a leaf; a 32-byte frame */
static void nsnd_679c0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions) */
    LFS(0, F_2_E860);
    R(4) = 92;
    R(3) = R(4) ^ 0x80000000u;
    FS(0, F(0) - F(1));
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_E858; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    FS(1, F(1) * F(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(3) = gm_u32(R(1) + 20);
    if (CMPS(R(3), 92) <= 0) {
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(4) = R(3) & ~R(0);
    }
    R(0) = (int32_t)R(4) * 10;
    R(3) = GM_HA(D_802F9D18);
    R(3) = D_802F9D18;
    R(7) = R(3) + R(0);
    R(8) = gm_u16(R(3) + R(0));
    R(6) = gm_u16(R(7) + 2);
    R(4) = gm_u16(R(7) + 4);
    R(3) = gm_u16(R(7) + 6);
    R(0) = gm_u16(R(7) + 8);
    gm_set_u16(R(5) + 0, R(8));
    gm_set_u16(R(5) + 2, R(6));
    gm_set_u16(R(5) + 4, R(4));
    gm_set_u16(R(5) + 6, R(3));
    gm_set_u16(R(5) + 8, R(0));
}

/* 0x80267A60: a leaf; a 32-byte frame */
static void nsnd_67a60(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions) */
    LFS(0, F_2_E860);
    R(4) = 92;
    R(3) = R(4) ^ 0x80000000u;
    FS(0, F(0) - F(1));
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_E858; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    FS(1, F(1) * F(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(3) = gm_u32(R(1) + 20);
    if (CMPS(R(3), 92) <= 0) {
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(4) = R(3) & ~R(0);
    }
    R(0) = (int32_t)R(4) * 10;
    R(3) = GM_HA(STR_802FA0BC);
    R(3) = STR_802FA0BC;
    R(7) = R(3) + R(0);
    R(8) = gm_u16(R(3) + R(0));
    R(6) = gm_u16(R(7) + 2);
    R(4) = gm_u16(R(7) + 4);
    R(3) = gm_u16(R(7) + 6);
    R(0) = gm_u16(R(7) + 8);
    gm_set_u16(R(5) + 0, R(8));
    gm_set_u16(R(5) + 2, R(6));
    gm_set_u16(R(5) + 4, R(4));
    gm_set_u16(R(5) + 6, R(3));
    gm_set_u16(R(5) + 8, R(0));
}

/* 0x80267B00: calls __dl__FPv; a 16-byte frame */
static void nsnd_67b00(GM_CTX) {
    I2_FN(0x80267B00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80267B28u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80267B40: calls __dl__FPv; a 16-byte frame */
static void nsnd_67b40(GM_CTX) {
    I2_FN(0x80267B40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80267B68u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80267B80: calls __dl__FPv; a 16-byte frame */
static void nsnd_67b80(GM_CTX) {
    I2_FN(0x80267B80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80267BA8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80267BC0: calls __dl__FPv; a 16-byte frame */
static void nsnd_67bc0(GM_CTX) {
    I2_FN(0x80267BC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80267BE8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80267C00: calls __dl__FPv; a 16-byte frame */
static void nsnd_67c00(GM_CTX) {
    I2_FN(0x80267C00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80267C28u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80267CC0: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void nsnd_67cc0(GM_CTX) {
    I2_FN(0x80267CC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80267CF4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80267D04u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80267D30: calls OSDisableInterrupts, OSRestoreInterrupts, fn_8026D860; a 32-byte frame */
static void nsnd_67d30(GM_CTX) {
    I2_FN(0x80267D30u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80267D5Cu, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(28) + 16);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        R(6) = 224;
        BL(0x80267D88u, hle_fn_8026D860);
        gm_set_u32(R(28) + 20, R(3));
        R(0) = 1;
        R(3) = R(31);
        gm_set_u32(R(28) + 24, R(29));
        gm_set_u32(R(28) + 28, R(30));
        gm_set_u8(R(28) + 16, R(0));
        BL(0x80267DA4u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80267D70u, hle_OSRestoreInterrupts);
    }
}

/* 0x80268790: calls fn_80281390, fn_802810A0, __register_global_object,
 * nw4r::ut::detail::LinkListImpl::Erase, fn_8026DB00; virtual calls; a 16-byte frame */
static void nsnd_68790(GM_CTX) {
    I2_FN(0x80268790u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 208);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x802687BCu, hle_fn_80281390);
        R(3) = gm_u32(R(30) + 208);
        BL(0x802687C4u, hle_fn_802810A0);
        R(12) = gm_u32(R(30) + 192);
        R(0) = 0;
        gm_set_u32(R(30) + 208, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
        gm_set_u8(R(30) + 53, R(0));
        gm_set_u8(R(30) + 54, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(5) = gm_u32(R(30) + 196);
            R(4) = 0;
            ctx->ctr = R(12);
            ctx->lr = 0x802687F4u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = gm_u32(R(30) + 200);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = gm_u32(R(30) + 204);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x80268814u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(0) = gm_u8(R(30) + 55);
        if (CMPS(R(0), 0) != 0) {
            R(7) = 0;
            gm_set_u8(R(30) + 55, R(7));
            R(0) = gm_u8(D_8042AD08);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(6) = GM_HA(D_803FC958);
                R(4) = GM_HA(FN_80267CC0);
                R(3) = D_803FC958;
                R(5) = GM_HA(D_803FC948);
                R(0) = R(3) + 8;
                gm_set_u32(D_803FC958, R(7));
                R(4) = FN_80267CC0;
                R(5) = D_803FC948;
                gm_set_u32(R(3) + 4, R(7));
                gm_set_u32(R(3) + 8, R(0));
                gm_set_u32(R(3) + 12, R(0));
                gm_set_u8(R(3) + 16, R(7));
                gm_set_u32(R(3) + 20, R(7));
                BL(0x8026886Cu, __register_global_object_802DC780);
                R(0) = 1;
                gm_set_u8(D_8042AD08, R(0));
            }
            NV_R(31, GM_HA(D_803FC958));
            R(4) = R(30) + 216;
            NV_R(31, D_803FC958);
            R(3) = R(31) + 4;
            BL(0x80268888u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(31);
                R(4) = R(30);
                BL(0x8026889Cu, hle_fn_8026DB00);
            }
        }
    }
}

/* 0x80268C60: calls OSDisableInterrupts, __register_global_object, OSRestoreInterrupts; a 16-byte
 * frame */
static void nsnd_68c60(GM_CTX) {
    I2_FN(0x80268C60u);
    BL(0x80268C78u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(D_8042AD10);
    NV_R(31, R(3));
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = GM_HA(D_803FC984);
        R(4) = GM_HA(FN_80268CF0);
        R(3) = D_803FC984;
        R(0) = 0;
        R(6) = R(3) + 4;
        R(5) = GM_HA(D_803FC978);
        gm_set_u32(R(3) + 0, R(0));
        R(4) = FN_80268CF0;
        R(5) = D_803FC978;
        gm_set_u32(R(3) + 4, R(6));
        gm_set_u32(R(3) + 8, R(6));
        BL(0x80268CB8u, __register_global_object_802DC780);
        R(0) = 1;
        gm_set_u8(D_8042AD10, R(0));
    }
    NV_R(30, GM_HA(D_803FC984));
    R(3) = R(31);
    NV_R(30, D_803FC984);
    BL(0x80268CD0u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x80268CF0: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void nsnd_68cf0(GM_CTX) {
    I2_FN(0x80268CF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80268D20u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80268D30u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80268D90: calls fn_8027B5F0, OSLockMutex, OSDisableInterrupts, __register_global_object,
 * OSRestoreInterrupts, OSUnlockMutex; virtual calls; a 48-byte frame */
static void nsnd_68d90(GM_CTX) {
    I2_FN(0x80268D90u);
    NV_R(31, R(4));
    NV_R(30, R(4) + R(5));
    BL(0x80268DB0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80268DB8u, OSLockMutex_801B2E60);
    BL(0x80268DBCu, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(D_8042AD10);
    NV_R(29, R(3));
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = GM_HA(D_803FC984);
        R(4) = GM_HA(FN_80268CF0);
        R(3) = D_803FC984;
        R(0) = 0;
        R(6) = R(3) + 4;
        R(5) = GM_HA(D_803FC978);
        gm_set_u32(R(3) + 0, R(0));
        R(4) = FN_80268CF0;
        R(5) = D_803FC978;
        gm_set_u32(R(3) + 4, R(6));
        gm_set_u32(R(3) + 8, R(6));
        BL(0x80268DFCu, __register_global_object_802DC780);
        R(0) = 1;
        gm_set_u8(D_8042AD10, R(0));
    }
    R(4) = GM_HA(D_803FC984);
    R(3) = R(29);
    NV_R(22, D_803FC984);
    BL(0x80268E14u, hle_OSRestoreInterrupts);
    NV_R(29, gm_u32(R(22) + 4));
    NV_R(27, R(22) + 4);
    NV_R(23, 0);
    NV_R(24, 0x80270000u);
    NV_R(25, 0x80400000u);
    NV_R(26, 1);
    for (;;) {
        BL(0x80268E54u, OSDisableInterrupts_801B1140);
        R(0) = gm_u8(D_8042AD10);
        NV_R(28, R(3));
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(22) + 4;
            gm_set_u32(R(22) + 0, R(23));
            R(3) = R(22);
            R(4) = R(24) - 29456;
            gm_set_u32(R(22) + 4, R(0));
            R(5) = R(25) - 13960;
            gm_set_u32(R(22) + 8, R(0));
            BL(0x80268E84u, __register_global_object_802DC780);
            gm_set_u8(D_8042AD10, R(26));
        }
        R(3) = R(28);
        BL(0x80268E90u, hle_OSRestoreInterrupts);
        if (CMPU(R(29), R(27)) != 0) {
            GM_LOOP();
            R(12) = gm_u32(R(29) + 8);
            R(3) = R(29);
            R(4) = R(31);
            R(5) = R(30);
            R(12) = gm_u32(R(12) + 12);
            NV_R(29, gm_u32(R(29) + 0));
            ctx->ctr = R(12);
            ctx->lr = 0x80268E50u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            break;
        }
    }
    BL(0x80268E9Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80268EA4u, OSUnlockMutex_801B2F40);
    R(11) = R(1) + 48;
}

/* 0x80268EC0: calls fn_8027B5F0, OSLockMutex, OSDisableInterrupts, __register_global_object,
 * OSRestoreInterrupts, OSUnlockMutex; virtual calls; a 48-byte frame */
static void nsnd_68ec0(GM_CTX) {
    I2_FN(0x80268EC0u);
    NV_R(31, R(4));
    NV_R(30, R(4) + R(5));
    BL(0x80268EE0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80268EE8u, OSLockMutex_801B2E60);
    BL(0x80268EECu, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(D_8042AD10);
    NV_R(29, R(3));
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = GM_HA(D_803FC984);
        R(4) = GM_HA(FN_80268CF0);
        R(3) = D_803FC984;
        R(0) = 0;
        R(6) = R(3) + 4;
        R(5) = GM_HA(D_803FC978);
        gm_set_u32(R(3) + 0, R(0));
        R(4) = FN_80268CF0;
        R(5) = D_803FC978;
        gm_set_u32(R(3) + 4, R(6));
        gm_set_u32(R(3) + 8, R(6));
        BL(0x80268F2Cu, __register_global_object_802DC780);
        R(0) = 1;
        gm_set_u8(D_8042AD10, R(0));
    }
    R(4) = GM_HA(D_803FC984);
    R(3) = R(29);
    NV_R(22, D_803FC984);
    BL(0x80268F44u, hle_OSRestoreInterrupts);
    NV_R(29, gm_u32(R(22) + 4));
    NV_R(27, R(22) + 4);
    NV_R(23, 0);
    NV_R(24, 0x80270000u);
    NV_R(25, 0x80400000u);
    NV_R(26, 1);
    for (;;) {
        BL(0x80268F84u, OSDisableInterrupts_801B1140);
        R(0) = gm_u8(D_8042AD10);
        NV_R(28, R(3));
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(22) + 4;
            gm_set_u32(R(22) + 0, R(23));
            R(3) = R(22);
            R(4) = R(24) - 29456;
            gm_set_u32(R(22) + 4, R(0));
            R(5) = R(25) - 13960;
            gm_set_u32(R(22) + 8, R(0));
            BL(0x80268FB4u, __register_global_object_802DC780);
            gm_set_u8(D_8042AD10, R(26));
        }
        R(3) = R(28);
        BL(0x80268FC0u, hle_OSRestoreInterrupts);
        if (CMPU(R(29), R(27)) != 0) {
            GM_LOOP();
            R(12) = gm_u32(R(29) + 8);
            R(3) = R(29);
            R(4) = R(31);
            R(5) = R(30);
            R(12) = gm_u32(R(12) + 16);
            NV_R(29, gm_u32(R(29) + 0));
            ctx->ctr = R(12);
            ctx->lr = 0x80268F80u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            break;
        }
    }
    BL(0x80268FCCu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80268FD4u, OSUnlockMutex_801B2F40);
    R(11) = R(1) + 48;
}

/* 0x80269040: calls _Z8DVDCloseP9DVDHandle, fn_802756E0, fn_80275670, __dl__FPv; a 16-byte frame */
static void nsnd_69040(GM_CTX) {
    I2_FN(0x80269040u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 392);
        R(4) = GM_HA(VT_8034EAD0);
        R(4) = VT_8034EAD0;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 332;
            BL(0x80269084u, _Z8DVDCloseP9DVDHandle_801CAA00);
            R(0) = 0;
            gm_set_u8(R(30) + 392, R(0));
        }
        R(3) = R(30);
        BL(0x80269094u, hle_fn_802756E0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x802690A0u, hle_fn_80275670);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802690B0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80269220: calls _Z8DVDCloseP9DVDHandle, fn_802756E0; a 16-byte frame */
static void nsnd_69220(GM_CTX) {
    I2_FN(0x80269220u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 392);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 332;
        BL(0x80269248u, _Z8DVDCloseP9DVDHandle_801CAA00);
        R(0) = 0;
        gm_set_u8(R(31) + 392, R(0));
    }
    R(3) = R(31);
    BL(0x80269258u, hle_fn_802756E0);
}

/* 0x802693E0: a leaf */
static void nsnd_693e0(GM_CTX) {
    R(3) = 120;
}

/* 0x802695D0: a leaf */
static void nsnd_695d0(GM_CTX) {
    R(4) = gm_u32(R(3) + 112);
    R(0) = gm_u32(R(3) + 24);
    R(3) = R(0) - R(4);
}

/* 0x802695E0: a leaf */
static void nsnd_695e0(GM_CTX) {
    R(3) = 0;
}

/* 0x802695F0: a leaf */
static void nsnd_695f0(GM_CTX) {
    R(3) = 0;
}

/* 0x80269600: calls hle_fn_8022A6B0, __dl__FPv; a 16-byte frame */
static void nsnd_69600(GM_CTX) {
    I2_FN(0x80269600u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8026962Cu, hle_fn_8022A6B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026963Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80269B50: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_80229160, fn_80267360; virtual
 * calls; a 32-byte frame */
static void nsnd_69b50(GM_CTX) {
    I2_FN(0x80269B50u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80269B78u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80269B80u, OSLockMutex_801B2E60);
    R(3) = gm_u8(R(30) + 152);
    R(0) = gm_u32(R(30) + 80);
    R(3) = R(3) + R(0);
    if (CMPS(R(3), 127) <= 0) {
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        NV_R(31, R(3) & ~R(0));
    } else {
        NV_R(31, 127);
    }
    R(0) = gm_u32(R(29) + 12);
    if (CMPS(R(0), 0) != 0) {
        NV_R(28, R(29) + 4);
        for (;;) {
            R(3) = gm_u32(R(29) + 0);
            R(0) = gm_u32(R(29) + 12);
            if (CMPS(R(3), R(0)) >= 0) {
                GM_LOOP();
                R(4) = gm_u32(R(29) + 4);
                R(6) = 128;
                R(3) = 0;
                for (;;) {
                    if (CMPU(R(4), R(28)) != 0) {
                        GM_LOOP();
                        R(5) = gm_u8(R(4) - 112);
                        R(7) = R(4) - 264;
                        R(0) = gm_u32(R(4) - 184);
                        R(5) = R(5) + R(0);
                        if (CMPS(R(5), 127) <= 0) {
                            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                            R(0) = R(5) & ~R(0);
                        } else {
                            R(0) = 127;
                        }
                        if (CMPS(R(6), R(0)) > 0) {
                            R(3) = R(7);
                            R(6) = R(0);
                        }
                        R(4) = gm_u32(R(4) + 0);
                    } else {
                        break;
                    }
                }
                if (CMPS(R(3), 0) != 0) {
                    R(4) = gm_u8(R(3) + 152);
                    R(0) = gm_u32(R(3) + 80);
                    R(4) = R(4) + R(0);
                    if (CMPS(R(4), 127) <= 0) {
                        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                        R(0) = R(4) & ~R(0);
                    } else {
                        R(0) = 127;
                    }
                    if (CMPS(R(31), R(0)) >= 0) {
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80269C90u; ppc_call_indirect(ctx, base, ctx->ctr);
                    } else {
                        BL(0x80269C70u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80269C78u, OSUnlockMutex_801B2F40);
                        R(3) = 0;
                        return;
                    }
                } else {
                    BL(0x80269C30u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x80269C38u, OSUnlockMutex_801B2F40);
                    R(3) = 0;
                    return;
                }
            } else {
                R(0) = R(29) + 4;
                gm_set_u32(R(1) + 8, R(0));
                R(3) = R(29);
                R(4) = R(1) + 8;
                R(5) = R(30) + 264;
                BL(0x80269CB8u, hle_fn_80229160);
                R(3) = R(30);
                R(4) = R(29);
                BL(0x80269CC4u, hle_fn_80267360);
                BL(0x80269CC8u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80269CD0u, OSUnlockMutex_801B2F40);
                R(3) = 1;
                return;
            }
        }
    } else {
        BL(0x80269BB4u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80269BBCu, OSUnlockMutex_801B2F40);
        R(3) = 0;
    }
}

/* 0x80269F00: calls nw4r::ut::detail::LinkListImpl::__dt, nw4r::ut::detail::LinkListImpl::Erase,
 * fn_801D4D60, fn_801D4C10, __dl__FPv; virtual calls; a 32-byte frame */
static void nsnd_69f00(GM_CTX) {
    I2_FN(0x80269F00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 0);
        if (CMPS(R(0), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, R(3) + 8);
                for (;;) {
                    R(0) = gm_u32(R(27) + 4);
                    if (CMPS(R(0), 0) != 0) {
                        GM_LOOP();
                        NV_R(29, gm_u32(R(30) + 4));
                        if (CMPS(R(29), 0) != 0) {
                            NV_R(31, R(29) + 12);
                            for (;;) {
                                R(0) = gm_u32(R(29) + 12);
                                if (CMPU(R(31), R(0)) != 0) {
                                    GM_LOOP();
                                    NV_R(31, gm_u32(R(31) + 4));
                                    if (CMPS(R(31), 0) != 0) {
                                        R(12) = gm_u32(R(31) + 16);
                                        if (CMPS(R(12), 0) != 0) {
                                            R(3) = gm_u32(R(31) + 8);
                                            R(4) = gm_u32(R(31) + 12);
                                            R(5) = gm_u32(R(31) + 20);
                                            ctx->ctr = R(12);
                                            ctx->lr = 0x80269F7Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                                        }
                                    }
                                } else {
                                    break;
                                }
                            }
                            { uint32_t a_ = R(29); R(3) = a_ + 0x8u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80269F98u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
                            }
                        }
                        R(4) = R(29);
                        R(3) = R(27) + 4;
                        BL(0x80269FA4u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
                    } else {
                        break;
                    }
                }
                R(3) = gm_u32(R(27) + 0);
                R(4) = 3;
                BL(0x80269FBCu, fn_801D4D60);
                R(3) = gm_u32(R(27) + 0);
                BL(0x80269FC4u, fn_801D4C10);
                R(0) = 0;
                gm_set_u32(R(27) + 0, R(0));
            }
        }
        { uint32_t a_ = R(27); R(3) = a_ + 0x4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80269FDCu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(28), 0) > 0) {
            R(3) = R(27);
            BL(0x80269FECu, hle___dl__FPv);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(27);
    BL(0x80269FF8u, __restore_gpr_entry_802DCDC0);
}

/* 0x8026A1B0: calls nw4r::ut::detail::LinkListImpl::__dt, nw4r::ut::detail::LinkListImpl::Erase,
 * fn_801D4D60, fn_801D4C10; virtual calls; a 32-byte frame */
static void nsnd_6a1b0(GM_CTX) {
    I2_FN(0x8026A1B0u);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, R(3) + 8);
            for (;;) {
                R(0) = gm_u32(R(28) + 4);
                if (CMPS(R(0), 0) != 0) {
                    GM_LOOP();
                    NV_R(29, gm_u32(R(31) + 4));
                    if (CMPS(R(29), 0) != 0) {
                        NV_R(30, R(29) + 12);
                        for (;;) {
                            R(0) = gm_u32(R(29) + 12);
                            if (CMPU(R(30), R(0)) != 0) {
                                GM_LOOP();
                                NV_R(30, gm_u32(R(30) + 4));
                                if (CMPS(R(30), 0) != 0) {
                                    R(12) = gm_u32(R(30) + 16);
                                    if (CMPS(R(12), 0) != 0) {
                                        R(3) = gm_u32(R(30) + 8);
                                        R(4) = gm_u32(R(30) + 12);
                                        R(5) = gm_u32(R(30) + 20);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x8026A230u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                }
                            } else {
                                break;
                            }
                        }
                        { uint32_t a_ = R(29); R(3) = a_ + 0x8u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x8026A24Cu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
                        }
                    }
                    R(4) = R(29);
                    R(3) = R(28) + 4;
                    BL(0x8026A258u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
                } else {
                    break;
                }
            }
        }
        R(3) = gm_u32(R(28) + 0);
        R(4) = 3;
        BL(0x8026A270u, fn_801D4D60);
        R(3) = gm_u32(R(28) + 0);
        BL(0x8026A278u, fn_801D4C10);
        R(0) = 0;
        gm_set_u32(R(28) + 0, R(0));
    }
}

/* 0x8026A420: calls nw4r::ut::detail::LinkListImpl::__dt, nw4r::ut::detail::LinkListImpl::Erase,
 * fn_801D4D60, fn_801D4C40, fn_80229160, fn_801D4F60, fn_801D4E80; virtual calls; a 48-byte frame
 * */
static void nsnd_6a420(GM_CTX) {
    I2_FN(0x8026A420u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(3));
    NV_R(27, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(4), R(0)) < 0) {
            NV_R(30, R(3) + 8);
            for (;;) {
                R(0) = gm_u32(R(31) + 4);
                if (CMPS(R(27), R(0)) < 0) {
                    GM_LOOP();
                    NV_R(28, gm_u32(R(30) + 4));
                    if (CMPS(R(28), 0) != 0) {
                        NV_R(29, R(28) + 12);
                        for (;;) {
                            R(0) = gm_u32(R(28) + 12);
                            if (CMPU(R(29), R(0)) != 0) {
                                GM_LOOP();
                                NV_R(29, gm_u32(R(29) + 4));
                                if (CMPS(R(29), 0) != 0) {
                                    R(12) = gm_u32(R(29) + 16);
                                    if (CMPS(R(12), 0) != 0) {
                                        R(3) = gm_u32(R(29) + 8);
                                        R(4) = gm_u32(R(29) + 12);
                                        R(5) = gm_u32(R(29) + 20);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x8026A588u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                }
                            } else {
                                break;
                            }
                        }
                        { uint32_t a_ = R(28); R(3) = a_ + 0x8u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x8026A5A4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
                        }
                    }
                    R(4) = R(28);
                    R(3) = R(31) + 4;
                    BL(0x8026A5B0u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
                } else {
                    break;
                }
            }
        }
        R(3) = gm_u32(R(31) + 0);
        R(4) = R(27);
        BL(0x8026A5C8u, fn_801D4F60);
        R(3) = gm_u32(R(31) + 0);
        R(4) = gm_u32(R(31) + 4);
        BL(0x8026A5D4u, fn_801D4E80);
        R(3) = gm_u32(R(31) + 0);
        R(4) = 20;
        R(5) = 4;
        BL(0x8026A5E4u, fn_801D4C40);
        if (CMPS(R(3), 0) != 0) {
            R(5) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(3) + 0, R(0));
                R(4) = R(3) + 12;
                gm_set_u32(R(3) + 4, R(0));
                gm_set_u32(R(3) + 12, R(0));
                gm_set_u32(R(3) + 16, R(0));
                gm_set_u32(R(3) + 8, R(0));
                gm_set_u32(R(3) + 12, R(4));
                gm_set_u32(R(3) + 16, R(4));
            }
            R(0) = R(31) + 8;
            gm_set_u32(R(1) + 8, R(0));
            R(3) = R(31) + 4;
            R(4) = R(1) + 8;
            BL(0x8026A62Cu, hle_fn_80229160);
        }
    } else {
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) != 0) {
            NV_R(30, R(3) + 8);
            for (;;) {
                R(0) = gm_u32(R(31) + 4);
                if (CMPS(R(0), 0) != 0) {
                    GM_LOOP();
                    NV_R(28, gm_u32(R(30) + 4));
                    if (CMPS(R(28), 0) != 0) {
                        NV_R(29, R(28) + 12);
                        for (;;) {
                            R(0) = gm_u32(R(28) + 12);
                            if (CMPU(R(29), R(0)) != 0) {
                                GM_LOOP();
                                NV_R(29, gm_u32(R(29) + 4));
                                if (CMPS(R(29), 0) != 0) {
                                    R(12) = gm_u32(R(29) + 16);
                                    if (CMPS(R(12), 0) != 0) {
                                        R(3) = gm_u32(R(29) + 8);
                                        R(4) = gm_u32(R(29) + 12);
                                        R(5) = gm_u32(R(29) + 20);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x8026A498u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                }
                            } else {
                                break;
                            }
                        }
                        { uint32_t a_ = R(28); R(3) = a_ + 0x8u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x8026A4B4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
                        }
                    }
                    R(4) = R(28);
                    R(3) = R(31) + 4;
                    BL(0x8026A4C0u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
                } else {
                    break;
                }
            }
        }
        R(3) = gm_u32(R(31) + 0);
        R(4) = 3;
        BL(0x8026A4D8u, fn_801D4D60);
        R(3) = gm_u32(R(31) + 0);
        R(4) = 20;
        R(5) = 4;
        BL(0x8026A4E8u, fn_801D4C40);
        if (CMPS(R(3), 0) != 0) {
            R(5) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(3) + 0, R(0));
                R(4) = R(3) + 12;
                gm_set_u32(R(3) + 4, R(0));
                gm_set_u32(R(3) + 12, R(0));
                gm_set_u32(R(3) + 16, R(0));
                gm_set_u32(R(3) + 8, R(0));
                gm_set_u32(R(3) + 12, R(4));
                gm_set_u32(R(3) + 16, R(4));
            }
            R(0) = R(31) + 8;
            gm_set_u32(R(1) + 12, R(0));
            R(3) = R(31) + 4;
            R(4) = R(1) + 12;
            BL(0x8026A530u, hle_fn_80229160);
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8026A650: a leaf */
static void nsnd_6a650(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    R(3) = R(3) - 1;
}

/* 0x8026A660: a leaf */
static void nsnd_6a660(GM_CTX) {

}

/* 0x8026A670: calls fn_8026A880; a 48-byte frame */
static void nsnd_6a670(GM_CTX) {
    I2_FN(0x8026A670u);
    R(5) = GM_HA(VT_8034EAF0);
    LFS(1, F_1_E8C8);
    R(0) = 0;
    LFS(3, F_10_E8C0);
    R(5) = VT_8034EAF0;
    NV_R(31, R(3));
    LFS(2, F_0_5_E8C4);
    R(4) = R(1) + 8;
    LFS(0, F_0_E8CC);
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 0, R(5));
    gm_set_u8(R(3) + 12, R(0));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(0));
    STFS(R(3) + 24, 3);
    STFS(R(3) + 28, 2);
    STFS(R(3) + 32, 1);
    STFS(R(3) + 36, 0);
    STFS(R(3) + 40, 1);
    STFS(R(1) + 8, 3);
    STFS(R(1) + 12, 2);
    STFS(R(1) + 16, 1);
    STFS(R(1) + 20, 0);
    STFS(R(1) + 24, 1);
    BL(0x8026A6E8u, hle_fn_8026A880);
    R(3) = R(31);
}

/* 0x8026A700: calls fn_801A8400; a 16-byte frame */
static void nsnd_6a700(GM_CTX) {
    I2_FN(0x8026A700u);
    R(3) = R(3) + 44;
    BL(0x8026A714u, fn_801A8400);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
}

/* 0x8026A730: calls fn_80265270 */
static void nsnd_6a730(GM_CTX) {
    R(3) = R(3) + 16;
    hle_fn_80265270(ctx, base);
}

/* 0x8026A740: calls fn_802652E0 */
static void nsnd_6a740(GM_CTX) {
    R(3) = R(3) + 16;
    hle_fn_802652E0(ctx, base);
}

/* 0x8026A750: calls fn_801A8400, fn_80265330, fn_801A8410, fn_80265390; a 32-byte frame */
static void nsnd_6a750(GM_CTX) {
    I2_FN(0x8026A750u);
    NV_R(30, R(3));
    R(3) = R(3) + 44;
    BL(0x8026A770u, fn_801A8400);
    R(4) = gm_u32(R(30) + 16);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) - R(4);
    } else {
        R(0) = 0;
    }
    if (CMPU(R(3), R(0)) <= 0) {
        R(3) = R(30) + 16;
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        BL(0x8026A7B4u, hle_fn_80265330);
        R(3) = R(30) + 44;
        BL(0x8026A7BCu, fn_801A8410);
        R(4) = gm_u32(R(1) + 12);
        NV_R(31, R(3));
        R(5) = gm_u32(R(1) + 8);
        R(3) = R(30) + 16;
        BL(0x8026A7D0u, hle_fn_80265390);
        R(3) = R(30) + 44;
        BL(0x8026A7D8u, fn_801A8400);
        R(0) = (uint32_t)-(int32_t)R(31);
        R(3) = 1;
        R(0) = R(0) |R(31);
        gm_set_u8(R(30) + 12, R(3));
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x8026A810: calls fn_80265330, fn_801A8820, fn_80265390; a 32-byte frame */
static void nsnd_6a810(GM_CTX) {
    I2_FN(0x8026A810u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 12, R(0));
        R(3) = R(3) + 16;
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        BL(0x8026A848u, hle_fn_80265330);
        R(3) = R(31) + 44;
        BL(0x8026A850u, fn_801A8820);
        R(4) = gm_u32(R(1) + 12);
        R(3) = R(31) + 16;
        R(5) = gm_u32(R(1) + 8);
        BL(0x8026A860u, hle_fn_80265390);
    }
}

/* 0x8026A880: calls fn_801A8400, fn_801A8670; a 16-byte frame */
static void nsnd_6a880(GM_CTX) {
    I2_FN(0x8026A880u);
    LFS(4, R(4) + 0);
    LFS(5, F_50_E8D0);
    LFS(3, R(4) + 4);
    cr_fcmp(ctx, 0, F(4), F(5));
    NV_R(30, R(3));
    LFS(2, R(4) + 8);
    LFS(1, R(4) + 12);
    LFS(0, R(4) + 16);
    STFS(R(3) + 24, 4);
    STFS(R(3) + 28, 3);
    STFS(R(3) + 32, 2);
    STFS(R(3) + 36, 1);
    STFS(R(3) + 40, 0);
    if (!CR_BIT(ctx, 1)) {
        LFS(5, F_0_1_E8D4);
        cr_fcmp(ctx, 0, F(4), F(5));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[5].u = ctx->f[4].u;
        }
    }
    LFS(0, R(4) + 4);
    LFS(1, F_1_E8C8);
    STFS(R(3) + 172, 5);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E8CC);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 8);
    LFS(2, F_2_E8D8);
    STFS(R(3) + 176, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_1_E8D4);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 12);
    LFS(1, F_0_99_E8DC);
    STFS(R(3) + 180, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E8CC);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 16);
    LFS(2, F_1_E8C8);
    STFS(R(3) + 184, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E8CC);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    R(0) = gm_u8(R(3) + 12);
    NV_R(31, 0);
    LFS(0, F_0_E8CC);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + 196, 2);
    gm_set_u32(R(3) + 188, R(31));
    gm_set_u32(R(3) + 192, R(31));
    STFS(R(3) + 200, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 44;
        BL(0x8026A9C8u, fn_801A8400);
        R(4) = gm_u32(R(30) + 16);
        R(0) = R(3) + 135;
        R(3) = R(0) & 0xFFFFFFE0u;
        if (CMPS(R(4), 0) != 0) {
            R(0) = gm_u32(R(4) + 28);
            NV_R(31, R(0) - R(4));
        }
        if (CMPU(R(3), R(31)) <= 0) {
            R(3) = R(30) + 44;
            BL(0x8026AA00u, fn_801A8670);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(3) = rotl32(R(0), 1) & 0x1u;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8026AA30: calls fn_801A88B0; a 32-byte frame */
static void nsnd_6aa30(GM_CTX) {
    I2_FN(0x8026AA30u);
    R(4) = R(3);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(8), 2) != 0) {
            R(0) = gm_u32(R(5) + 0);
            R(3) = R(1) + 8;
            gm_set_u32(R(1) + 8, R(0));
            R(4) = R(4) + 44;
            R(0) = gm_u32(R(5) + 4);
            gm_set_u32(R(1) + 12, R(0));
            R(0) = gm_u32(R(5) + 8);
            gm_set_u32(R(1) + 16, R(0));
            BL(0x8026AA78u, fn_801A88B0);
        }
    }
}

/* 0x8026AA90: calls __dl__FPv; virtual calls; a 16-byte frame */
static void nsnd_6aa90(GM_CTX) {
    I2_FN(0x8026AA90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034EAF0);
        R(12) = VT_8034EAF0;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026AACCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x8026AAE0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026AAF0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026AB10: calls fn_8026ADD0; a 48-byte frame */
static void nsnd_6ab10(GM_CTX) {
    I2_FN(0x8026AB10u);
    R(5) = GM_HA(VT_8034EB18);
    LFS(1, F_1_E8E8);
    R(0) = 0;
    LFS(3, F_10_E8E0);
    R(5) = VT_8034EB18;
    NV_R(31, R(3));
    LFS(2, F_0_5_E8E4);
    R(4) = R(1) + 8;
    LFS(0, F_0_E8EC);
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 0, R(5));
    gm_set_u8(R(3) + 12, R(0));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(0));
    STFS(R(3) + 28, 3);
    STFS(R(3) + 32, 2);
    STFS(R(3) + 36, 1);
    STFS(R(3) + 40, 0);
    STFS(R(3) + 44, 1);
    STFS(R(1) + 8, 3);
    STFS(R(1) + 12, 2);
    STFS(R(1) + 16, 1);
    STFS(R(1) + 20, 0);
    STFS(R(1) + 24, 1);
    BL(0x8026AB88u, hle_fn_8026ADD0);
    R(3) = R(31);
}

/* 0x8026ABA0: calls fn_801A8400, fn_801A8F20; a 16-byte frame */
static void nsnd_6aba0(GM_CTX) {
    I2_FN(0x8026ABA0u);
    NV_R(31, R(3));
    R(3) = R(3) + 48;
    BL(0x8026ABBCu, fn_801A8400);
    R(0) = R(3) + 135;
    R(3) = R(31) + 208;
    NV_R(31, R(0) & 0xFFFFFFE0u);
    BL(0x8026ABCCu, fn_801A8F20);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(3), R(31)) < 0) {
        R(3) = R(31);
    }
}

/* 0x8026AC00: calls fn_80265270 */
static void nsnd_6ac00(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_80265270(ctx, base);
}

/* 0x8026AC10: calls fn_802652E0 */
static void nsnd_6ac10(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_802652E0(ctx, base);
}

/* 0x8026AC20: calls fn_801A8400, fn_801A8F20, fn_80260860, fn_802610B0, fn_80265330, fn_801A8F30,
 * fn_80265390, fn_801A8410; a 32-byte frame */
static void nsnd_6ac20(GM_CTX) {
    I2_FN(0x8026AC20u);
    NV_R(30, R(3));
    R(3) = R(3) + 48;
    BL(0x8026AC40u, fn_801A8400);
    R(0) = R(3) + 135;
    R(3) = R(30) + 208;
    NV_R(31, R(0) & 0xFFFFFFE0u);
    BL(0x8026AC50u, fn_801A8F20);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(3), R(31)) < 0) {
        R(3) = R(31);
    }
    R(4) = gm_u32(R(30) + 20);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) - R(4);
    } else {
        R(0) = 0;
    }
    if (CMPU(R(3), R(0)) <= 0) {
        BL(0x8026AC94u, hle_fn_80260860);
        BL(0x8026AC98u, hle_fn_802610B0);
        if (CMPS(R(3), 2) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 16, R(0));
            R(3) = R(30) + 20;
            R(4) = R(1) + 12;
            R(5) = R(1) + 8;
            BL(0x8026ACF8u, hle_fn_80265330);
            R(3) = R(30) + 48;
            BL(0x8026AD00u, fn_801A8410);
            R(4) = gm_u32(R(1) + 12);
            NV_R(31, R(3));
            R(5) = gm_u32(R(1) + 8);
            R(3) = R(30) + 20;
            BL(0x8026AD14u, hle_fn_80265390);
            R(3) = R(30) + 48;
            BL(0x8026AD1Cu, fn_801A8400);
        } else {
            R(0) = 1;
            gm_set_u32(R(30) + 16, R(0));
            R(3) = R(30) + 20;
            R(4) = R(1) + 12;
            R(5) = R(1) + 8;
            BL(0x8026ACB8u, hle_fn_80265330);
            R(3) = R(30) + 208;
            BL(0x8026ACC0u, fn_801A8F30);
            R(4) = gm_u32(R(1) + 12);
            NV_R(31, R(3));
            R(5) = gm_u32(R(1) + 8);
            R(3) = R(30) + 20;
            BL(0x8026ACD4u, hle_fn_80265390);
            R(3) = R(30) + 208;
            BL(0x8026ACDCu, fn_801A8F20);
        }
        R(0) = (uint32_t)-(int32_t)R(31);
        R(3) = 1;
        R(0) = R(0) |R(31);
        gm_set_u8(R(30) + 12, R(3));
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x8026AD50: calls fn_80265330, fn_801A9360, fn_801A8820, fn_80265390; a 32-byte frame */
static void nsnd_6ad50(GM_CTX) {
    I2_FN(0x8026AD50u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 12, R(0));
        R(3) = R(3) + 20;
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        BL(0x8026AD88u, hle_fn_80265330);
        R(0) = gm_u32(R(31) + 16);
        if (CMPS(R(0), 1) != 0) {
            R(3) = R(31) + 48;
            BL(0x8026ADA8u, fn_801A8820);
        } else {
            R(3) = R(31) + 208;
            BL(0x8026AD9Cu, fn_801A9360);
        }
        R(4) = gm_u32(R(1) + 12);
        R(3) = R(31) + 20;
        R(5) = gm_u32(R(1) + 8);
        BL(0x8026ADB8u, hle_fn_80265390);
    }
}

/* 0x8026ADD0: calls fn_801A8400, fn_801A8F20, fn_801A91B0, fn_801A8670; a 16-byte frame */
static void nsnd_6add0(GM_CTX) {
    I2_FN(0x8026ADD0u);
    LFS(4, R(4) + 0);
    LFS(5, F_50_E8F0);
    LFS(3, R(4) + 4);
    cr_fcmp(ctx, 0, F(4), F(5));
    NV_R(30, R(3));
    LFS(2, R(4) + 8);
    LFS(1, R(4) + 12);
    LFS(0, R(4) + 16);
    STFS(R(3) + 28, 4);
    STFS(R(3) + 32, 3);
    STFS(R(3) + 36, 2);
    STFS(R(3) + 40, 1);
    STFS(R(3) + 44, 0);
    if (!CR_BIT(ctx, 1)) {
        LFS(5, F_0_1_E8F4);
        cr_fcmp(ctx, 0, F(4), F(5));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[5].u = ctx->f[4].u;
        }
    }
    LFS(0, R(4) + 4);
    LFS(1, F_1_E8E8);
    STFS(R(3) + 356, 5);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 176, 5);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E8EC);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 8);
    LFS(2, F_2_E8F8);
    STFS(R(3) + 360, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 180, 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_1_E8F4);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 12);
    LFS(1, F_0_99_E8FC);
    STFS(R(3) + 364, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 184, 2);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E8EC);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 16);
    LFS(2, F_1_E8E8);
    STFS(R(3) + 368, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 188, 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E8EC);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    R(0) = gm_u8(R(3) + 12);
    R(4) = 0;
    LFS(0, F_0_E8EC);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + 380, 2);
    STFS(R(3) + 200, 2);
    gm_set_u32(R(3) + 192, R(4));
    gm_set_u32(R(3) + 196, R(4));
    STFS(R(3) + 204, 0);
    gm_set_u32(R(3) + 372, R(4));
    gm_set_u32(R(3) + 376, R(4));
    STFS(R(3) + 384, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 48;
        BL(0x8026AF38u, fn_801A8400);
        R(0) = R(3) + 135;
        R(3) = R(30) + 208;
        NV_R(31, R(0) & 0xFFFFFFE0u);
        BL(0x8026AF48u, fn_801A8F20);
        R(0) = R(3) + 135;
        R(3) = R(0) & 0xFFFFFFE0u;
        if (CMPU(R(3), R(31)) < 0) {
            R(3) = R(31);
        }
        R(4) = gm_u32(R(30) + 20);
        if (CMPS(R(4), 0) != 0) {
            R(0) = gm_u32(R(4) + 28);
            R(0) = R(0) - R(4);
        } else {
            R(0) = 0;
        }
        if (CMPU(R(3), R(0)) <= 0) {
            R(0) = gm_u32(R(30) + 16);
            if (CMPS(R(0), 1) != 0) {
                R(3) = R(30) + 48;
                BL(0x8026AFA8u, fn_801A8670);
            } else {
                R(3) = R(30) + 208;
                BL(0x8026AF9Cu, fn_801A91B0);
            }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(3) = rotl32(R(0), 1) & 0x1u;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8026AFD0: calls fn_801A93F0, fn_801A88B0; a 48-byte frame */
static void nsnd_6afd0(GM_CTX) {
    I2_FN(0x8026AFD0u);
    R(4) = R(3);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(8) - 2;
        R(3) = gm_u32(R(3) + 16);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        if (CMPS(R(0), R(3)) == 0) {
            if (CMPS(R(3), 1) != 0) {
                R(0) = gm_u32(R(5) + 0);
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(0));
                R(4) = R(4) + 48;
                R(0) = gm_u32(R(5) + 4);
                gm_set_u32(R(1) + 12, R(0));
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(R(1) + 16, R(0));
                BL(0x8026B060u, fn_801A88B0);
            } else {
                R(0) = gm_u32(R(5) + 0);
                R(3) = R(1) + 24;
                gm_set_u32(R(1) + 24, R(0));
                R(4) = R(4) + 208;
                R(0) = gm_u32(R(5) + 4);
                gm_set_u32(R(1) + 28, R(0));
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(R(1) + 32, R(0));
                R(0) = gm_u32(R(5) + 12);
                gm_set_u32(R(1) + 36, R(0));
                BL(0x8026B038u, fn_801A93F0);
            }
        }
    }
}

/* 0x8026B070: calls fn_80260860, fn_802610B0; virtual calls; a 16-byte frame */
static void nsnd_6b070(GM_CTX) {
    I2_FN(0x8026B070u);
    NV_R(31, R(3));
    BL(0x8026B088u, hle_fn_80260860);
    BL(0x8026B08Cu, hle_fn_802610B0);
    R(3) = R(3) - 2;
    R(0) = gm_u32(R(31) + 16);
    R(3) = cntlzw(R(3));
    R(3) = rotl32(R(3), 27) & 0x7FFFFFFu;
    if (CMPS(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026B0B8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x8026B0CCu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8026B0E0: calls __dl__FPv; virtual calls; a 16-byte frame */
static void nsnd_6b0e0(GM_CTX) {
    I2_FN(0x8026B0E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034EB18);
        R(12) = VT_8034EB18;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026B11Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x8026B130u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026B140u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026B5C0: calls __dl__FPv; virtual calls; a 16-byte frame */
static void nsnd_6b5c0(GM_CTX) {
    I2_FN(0x8026B5C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034EB40);
        R(12) = VT_8034EB40;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026B5FCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x8026B610u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026B620u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026B640: calls fn_8026B900; a 48-byte frame */
static void nsnd_6b640(GM_CTX) {
    I2_FN(0x8026B640u);
    R(5) = GM_HA(VT_8034EB68);
    LFS(2, F_160);
    R(0) = 0;
    LFS(0, F_1_E920);
    R(5) = VT_8034EB68;
    NV_R(31, R(3));
    LFS(1, F_0_4_E91C);
    R(4) = R(1) + 8;
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 0, R(5));
    gm_set_u8(R(3) + 12, R(0));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(0));
    STFS(R(3) + 28, 2);
    STFS(R(3) + 32, 1);
    STFS(R(3) + 36, 0);
    STFS(R(3) + 40, 2);
    STFS(R(3) + 44, 0);
    STFS(R(1) + 8, 2);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 0);
    STFS(R(1) + 20, 2);
    STFS(R(1) + 24, 0);
    BL(0x8026B6B4u, hle_fn_8026B900);
    R(3) = R(31);
}

/* 0x8026B6D0: calls fn_801A55C0, fn_801A6090; a 16-byte frame */
static void nsnd_6b6d0(GM_CTX) {
    I2_FN(0x8026B6D0u);
    NV_R(31, R(3));
    R(3) = R(3) + 48;
    BL(0x8026B6ECu, fn_801A55C0);
    R(0) = R(3) + 135;
    R(3) = R(31) + 136;
    NV_R(31, R(0) & 0xFFFFFFE0u);
    BL(0x8026B6FCu, fn_801A6090);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(3), R(31)) < 0) {
        R(3) = R(31);
    }
}

/* 0x8026B730: calls fn_80265270 */
static void nsnd_6b730(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_80265270(ctx, base);
}

/* 0x8026B740: calls fn_802652E0 */
static void nsnd_6b740(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_802652E0(ctx, base);
}

/* 0x8026B750: calls fn_801A55C0, fn_801A6090, fn_80260860, fn_802610B0, fn_80265330, fn_801A60C0,
 * fn_80265390, fn_801A55F0; a 32-byte frame */
static void nsnd_6b750(GM_CTX) {
    I2_FN(0x8026B750u);
    NV_R(30, R(3));
    R(3) = R(3) + 48;
    BL(0x8026B770u, fn_801A55C0);
    R(0) = R(3) + 135;
    R(3) = R(30) + 136;
    NV_R(31, R(0) & 0xFFFFFFE0u);
    BL(0x8026B780u, fn_801A6090);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(3), R(31)) < 0) {
        R(3) = R(31);
    }
    R(4) = gm_u32(R(30) + 20);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) - R(4);
    } else {
        R(0) = 0;
    }
    if (CMPU(R(3), R(0)) <= 0) {
        BL(0x8026B7C4u, hle_fn_80260860);
        BL(0x8026B7C8u, hle_fn_802610B0);
        if (CMPS(R(3), 2) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 16, R(0));
            R(3) = R(30) + 20;
            R(4) = R(1) + 12;
            R(5) = R(1) + 8;
            BL(0x8026B828u, hle_fn_80265330);
            R(3) = R(30) + 48;
            BL(0x8026B830u, fn_801A55F0);
            R(4) = gm_u32(R(1) + 12);
            NV_R(31, R(3));
            R(5) = gm_u32(R(1) + 8);
            R(3) = R(30) + 20;
            BL(0x8026B844u, hle_fn_80265390);
            R(3) = R(30) + 48;
            BL(0x8026B84Cu, fn_801A55C0);
        } else {
            R(0) = 1;
            gm_set_u32(R(30) + 16, R(0));
            R(3) = R(30) + 20;
            R(4) = R(1) + 12;
            R(5) = R(1) + 8;
            BL(0x8026B7E8u, hle_fn_80265330);
            R(3) = R(30) + 136;
            BL(0x8026B7F0u, fn_801A60C0);
            R(4) = gm_u32(R(1) + 12);
            NV_R(31, R(3));
            R(5) = gm_u32(R(1) + 8);
            R(3) = R(30) + 20;
            BL(0x8026B804u, hle_fn_80265390);
            R(3) = R(30) + 136;
            BL(0x8026B80Cu, fn_801A6090);
        }
        R(0) = (uint32_t)-(int32_t)R(31);
        R(3) = 1;
        R(0) = R(0) |R(31);
        gm_set_u8(R(30) + 12, R(3));
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x8026B880: calls fn_80265330, fn_801A64F0, fn_801A5B60, fn_80265390; a 32-byte frame */
static void nsnd_6b880(GM_CTX) {
    I2_FN(0x8026B880u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 12, R(0));
        R(3) = R(3) + 20;
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        BL(0x8026B8B8u, hle_fn_80265330);
        R(0) = gm_u32(R(31) + 16);
        if (CMPS(R(0), 1) != 0) {
            R(3) = R(31) + 48;
            BL(0x8026B8D8u, fn_801A5B60);
        } else {
            R(3) = R(31) + 136;
            BL(0x8026B8CCu, fn_801A64F0);
        }
        R(4) = gm_u32(R(1) + 12);
        R(3) = R(31) + 20;
        R(5) = gm_u32(R(1) + 8);
        BL(0x8026B8E8u, hle_fn_80265390);
    }
}

/* 0x8026B900: calls fn_801A55C0, fn_801A6090, fn_80265330, fn_801A62F0, fn_801A58C0, fn_80265390,
 * fn_801A6420, fn_801A5A50; a 32-byte frame */
static void nsnd_6b900(GM_CTX) {
    I2_FN(0x8026B900u);
    LFS(1, R(4) + 12);
    LFS(5, F_0_04);
    LFS(4, R(4) + 0);
    cr_fcmp(ctx, 0, F(1), F(5));
    LFS(3, R(4) + 4);
    NV_R(29, R(3));
    LFS(2, R(4) + 8);
    LFS(0, R(4) + 16);
    STFS(R(3) + 28, 4);
    STFS(R(3) + 32, 3);
    STFS(R(3) + 36, 2);
    STFS(R(3) + 40, 1);
    STFS(R(3) + 44, 0);
    if (!CR_BIT(ctx, 0)) {
        ctx->f[5].u = ctx->f[1].u;
    }
    LFS(0, R(3) + 104);
    cr_fcmp(ctx, 0, F(5), F(0));
    R(0) = ctx->cr;
    LFS(1, R(4) + 12);
    LFS(0, R(4) + 0);
    R(0) = rotl32(R(0), 3) & 0x1u;
    STFS(R(3) + 200, 5);
    NV_R(30, R(0) ^ 0x1u);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 104, 5);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_04);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 4);
    LFS(2, F_0_99_E928);
    STFS(R(3) + 204, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 108, 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E92C);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 16);
    LFS(1, F_1_E920);
    STFS(R(3) + 208, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 112, 2);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E92C);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 8);
    LFS(2, F_1_E920);
    STFS(R(3) + 212, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 116, 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E92C);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    R(0) = gm_u8(R(3) + 12);
    R(4) = 0;
    LFS(0, F_0_E92C);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + 224, 2);
    STFS(R(3) + 128, 2);
    gm_set_u32(R(3) + 120, R(4));
    gm_set_u32(R(3) + 124, R(4));
    STFS(R(3) + 132, 0);
    gm_set_u32(R(3) + 216, R(4));
    gm_set_u32(R(3) + 220, R(4));
    STFS(R(3) + 228, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 48;
        BL(0x8026BA70u, fn_801A55C0);
        R(0) = R(3) + 135;
        R(3) = R(29) + 136;
        NV_R(31, R(0) & 0xFFFFFFE0u);
        BL(0x8026BA80u, fn_801A6090);
        R(0) = R(3) + 135;
        R(3) = R(0) & 0xFFFFFFE0u;
        if (CMPU(R(3), R(31)) < 0) {
            R(3) = R(31);
        }
        R(4) = gm_u32(R(29) + 20);
        if (CMPS(R(4), 0) != 0) {
            R(0) = gm_u32(R(4) + 28);
            R(0) = R(0) - R(4);
        } else {
            R(0) = 0;
        }
        if (CMPU(R(3), R(0)) <= 0) {
            if (CMPS(R(30), 0) == 0) {
                R(0) = gm_u32(R(29) + 16);
                if (CMPS(R(0), 1) != 0) {
                    R(3) = R(29) + 48;
                    BL(0x8026BB30u, fn_801A5A50);
                } else {
                    R(3) = R(29) + 136;
                    BL(0x8026BB24u, fn_801A6420);
                }
                NV_R(30, R(3));
            } else {
                R(3) = R(29) + 20;
                R(4) = R(1) + 12;
                R(5) = R(1) + 8;
                BL(0x8026BAD8u, hle_fn_80265330);
                R(0) = gm_u32(R(29) + 16);
                if (CMPS(R(0), 1) != 0) {
                    R(3) = R(29) + 48;
                    BL(0x8026BAF8u, fn_801A58C0);
                } else {
                    R(3) = R(29) + 136;
                    BL(0x8026BAECu, fn_801A62F0);
                }
                R(4) = gm_u32(R(1) + 12);
                NV_R(30, R(3));
                R(5) = gm_u32(R(1) + 8);
                R(3) = R(29) + 20;
                BL(0x8026BB0Cu, hle_fn_80265390);
            }
            R(0) = (uint32_t)-(int32_t)R(30);
            R(0) = R(0) |R(30);
            R(3) = rotl32(R(0), 1) & 0x1u;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8026BB60: calls fn_801A6580, fn_801A5C10; a 48-byte frame */
static void nsnd_6bb60(GM_CTX) {
    I2_FN(0x8026BB60u);
    R(4) = R(3);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(8) - 2;
        R(3) = gm_u32(R(3) + 16);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        if (CMPS(R(0), R(3)) == 0) {
            if (CMPS(R(3), 1) != 0) {
                R(0) = gm_u32(R(5) + 0);
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(0));
                R(4) = R(4) + 48;
                R(0) = gm_u32(R(5) + 4);
                gm_set_u32(R(1) + 12, R(0));
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(R(1) + 16, R(0));
                BL(0x8026BBF0u, hle_fn_801A5C10);
            } else {
                R(0) = gm_u32(R(5) + 0);
                R(3) = R(1) + 24;
                gm_set_u32(R(1) + 24, R(0));
                R(4) = R(4) + 136;
                R(0) = gm_u32(R(5) + 4);
                gm_set_u32(R(1) + 28, R(0));
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(R(1) + 32, R(0));
                R(0) = gm_u32(R(5) + 12);
                gm_set_u32(R(1) + 36, R(0));
                BL(0x8026BBC8u, fn_801A6580);
            }
        }
    }
}

/* 0x8026BC00: calls fn_80260860, fn_802610B0; virtual calls; a 16-byte frame */
static void nsnd_6bc00(GM_CTX) {
    I2_FN(0x8026BC00u);
    NV_R(31, R(3));
    BL(0x8026BC18u, hle_fn_80260860);
    BL(0x8026BC1Cu, hle_fn_802610B0);
    R(3) = R(3) - 2;
    R(0) = gm_u32(R(31) + 16);
    R(3) = cntlzw(R(3));
    R(3) = rotl32(R(3), 27) & 0x7FFFFFFu;
    if (CMPS(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026BC48u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x8026BC5Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8026BC70: calls __dl__FPv; virtual calls; a 16-byte frame */
static void nsnd_6bc70(GM_CTX) {
    I2_FN(0x8026BC70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034EB68);
        R(12) = VT_8034EB68;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026BCACu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x8026BCC0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026BCD0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026C270: calls __dl__FPv; virtual calls; a 16-byte frame */
static void nsnd_6c270(GM_CTX) {
    I2_FN(0x8026C270u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034EB90);
        R(12) = VT_8034EB90;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026C2ACu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x8026C2C0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026C2D0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026C2F0: calls fn_8026C5F0; a 64-byte frame */
static void nsnd_6c2f0(GM_CTX) {
    I2_FN(0x8026C2F0u);
    R(5) = GM_HA(VT_8034EBB8);
    LFS(6, F_0_02_E950);
    R(6) = 0;
    LFS(1, F_1_E964);
    R(5) = VT_8034EBB8;
    R(0) = 5;
    LFS(5, F_3_E954);
    NV_R(31, R(3));
    LFS(4, F_0_6_E958);
    R(4) = R(1) + 8;
    LFS(3, F_0_4_E95C);
    LFS(2, F_0_1_E960);
    LFS(0, F_0_E968);
    gm_set_u32(R(3) + 4, R(6));
    gm_set_u32(R(3) + 8, R(6));
    gm_set_u32(R(3) + 0, R(5));
    gm_set_u8(R(3) + 12, R(6));
    gm_set_u32(R(3) + 20, R(6));
    gm_set_u32(R(3) + 24, R(6));
    STFS(R(3) + 28, 6);
    STFS(R(3) + 32, 5);
    STFS(R(3) + 36, 4);
    STFS(R(3) + 40, 3);
    STFS(R(3) + 44, 2);
    STFS(R(3) + 48, 1);
    gm_set_u32(R(3) + 52, R(0));
    STFS(R(3) + 56, 6);
    gm_set_u32(R(3) + 60, R(6));
    STFS(R(3) + 64, 0);
    STFS(R(3) + 68, 1);
    STFS(R(1) + 8, 6);
    STFS(R(1) + 12, 5);
    STFS(R(1) + 16, 4);
    STFS(R(1) + 20, 3);
    STFS(R(1) + 24, 2);
    STFS(R(1) + 28, 1);
    gm_set_u32(R(1) + 32, R(0));
    STFS(R(1) + 36, 6);
    gm_set_u32(R(1) + 40, R(6));
    STFS(R(1) + 44, 0);
    STFS(R(1) + 48, 1);
    BL(0x8026C3A8u, hle_fn_8026C5F0);
    R(3) = R(31);
}

/* 0x8026C3C0: calls fn_801A3460, fn_801A44B0; a 16-byte frame */
static void nsnd_6c3c0(GM_CTX) {
    I2_FN(0x8026C3C0u);
    NV_R(31, R(3));
    R(3) = R(3) + 72;
    BL(0x8026C3DCu, fn_801A3460);
    R(0) = R(3) + 135;
    R(3) = R(31) + 400;
    NV_R(31, R(0) & 0xFFFFFFE0u);
    BL(0x8026C3ECu, fn_801A44B0);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(3), R(31)) < 0) {
        R(3) = R(31);
    }
}

/* 0x8026C420: calls fn_80265270 */
static void nsnd_6c420(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_80265270(ctx, base);
}

/* 0x8026C430: calls fn_802652E0 */
static void nsnd_6c430(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_802652E0(ctx, base);
}

/* 0x8026C440: calls fn_801A3460, fn_801A44B0, fn_80260860, fn_802610B0, fn_80265330, fn_801A4540,
 * fn_80265390, fn_801A34F0; a 32-byte frame */
static void nsnd_6c440(GM_CTX) {
    I2_FN(0x8026C440u);
    NV_R(30, R(3));
    R(3) = R(3) + 72;
    BL(0x8026C460u, fn_801A3460);
    R(0) = R(3) + 135;
    R(3) = R(30) + 400;
    NV_R(31, R(0) & 0xFFFFFFE0u);
    BL(0x8026C470u, fn_801A44B0);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(3), R(31)) < 0) {
        R(3) = R(31);
    }
    R(4) = gm_u32(R(30) + 20);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) - R(4);
    } else {
        R(0) = 0;
    }
    if (CMPU(R(3), R(0)) <= 0) {
        BL(0x8026C4B4u, hle_fn_80260860);
        BL(0x8026C4B8u, hle_fn_802610B0);
        if (CMPS(R(3), 2) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 16, R(0));
            R(3) = R(30) + 20;
            R(4) = R(1) + 12;
            R(5) = R(1) + 8;
            BL(0x8026C518u, hle_fn_80265330);
            R(3) = R(30) + 72;
            BL(0x8026C520u, fn_801A34F0);
            R(4) = gm_u32(R(1) + 12);
            NV_R(31, R(3));
            R(5) = gm_u32(R(1) + 8);
            R(3) = R(30) + 20;
            BL(0x8026C534u, hle_fn_80265390);
            R(3) = R(30) + 72;
            BL(0x8026C53Cu, fn_801A3460);
        } else {
            R(0) = 1;
            gm_set_u32(R(30) + 16, R(0));
            R(3) = R(30) + 20;
            R(4) = R(1) + 12;
            R(5) = R(1) + 8;
            BL(0x8026C4D8u, hle_fn_80265330);
            R(3) = R(30) + 400;
            BL(0x8026C4E0u, fn_801A4540);
            R(4) = gm_u32(R(1) + 12);
            NV_R(31, R(3));
            R(5) = gm_u32(R(1) + 8);
            R(3) = R(30) + 20;
            BL(0x8026C4F4u, hle_fn_80265390);
            R(3) = R(30) + 400;
            BL(0x8026C4FCu, fn_801A44B0);
        }
        R(0) = (uint32_t)-(int32_t)R(31);
        R(3) = 1;
        R(0) = R(0) |R(31);
        gm_set_u8(R(30) + 12, R(3));
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x8026C570: calls fn_80265330, fn_801A4890, AXFXReverbHiExpShutdown, fn_80265390; a 32-byte frame
 * */
static void nsnd_6c570(GM_CTX) {
    I2_FN(0x8026C570u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 12, R(0));
        R(3) = R(3) + 20;
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        BL(0x8026C5A8u, hle_fn_80265330);
        R(0) = gm_u32(R(31) + 16);
        if (CMPS(R(0), 1) != 0) {
            R(3) = R(31) + 72;
            BL(0x8026C5C8u, AXFXReverbHiExpShutdown_801A3820);
        } else {
            R(3) = R(31) + 400;
            BL(0x8026C5BCu, fn_801A4890);
        }
        R(4) = gm_u32(R(1) + 12);
        R(3) = R(31) + 20;
        R(5) = gm_u32(R(1) + 8);
        BL(0x8026C5D8u, hle_fn_80265390);
    }
}

/* 0x8026C5F0: calls fn_801A3460, fn_801A44B0, fn_80265330, fn_801A4700, fn_801A3690, fn_80265390,
 * fn_801A47D0, fn_801A3760; a 32-byte frame */
static void nsnd_6c5f0(GM_CTX) {
    I2_FN(0x8026C5F0u);
    LFS(2, R(4) + 28);
    LFS(9, F_0_E968);
    NV_R(31, R(3));
    LFS(8, R(4) + 0);
    cr_fcmp(ctx, 0, F(2), F(9));
    LFS(7, R(4) + 4);
    LFS(6, R(4) + 8);
    LFS(5, R(4) + 12);
    LFS(4, R(4) + 16);
    LFS(3, R(4) + 20);
    R(5) = gm_u32(R(4) + 24);
    R(0) = gm_u32(R(4) + 32);
    LFS(1, R(4) + 36);
    LFS(0, R(4) + 40);
    STFS(R(3) + 28, 8);
    STFS(R(3) + 32, 7);
    STFS(R(3) + 36, 6);
    STFS(R(3) + 40, 5);
    STFS(R(3) + 44, 4);
    STFS(R(3) + 48, 3);
    gm_set_u32(R(3) + 52, R(5));
    STFS(R(3) + 56, 2);
    gm_set_u32(R(3) + 60, R(0));
    STFS(R(3) + 64, 1);
    STFS(R(3) + 68, 0);
    if (!CR_BIT(ctx, 0)) {
        ctx->f[9].u = ctx->f[2].u;
    }
    LFS(0, R(3) + 348);
    cr_fcmp(ctx, 0, F(9), F(0));
    R(0) = ctx->cr;
    LFS(1, R(4) + 28);
    LFS(0, R(4) + 0);
    R(0) = rotl32(R(0), 3) & 0x1u;
    NV_R(29, R(0) ^ 0x1u);
    R(0) = gm_u32(R(4) + 24);
    cr_fcmp(ctx, 0, F(0), F(1));
    gm_set_u32(R(3) + 720, R(0));
    gm_set_u32(R(3) + 344, R(0));
    STFS(R(3) + 724, 9);
    STFS(R(3) + 348, 9);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E968);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 4);
    LFS(2, F_0_E968);
    R(0) = gm_u32(R(4) + 32);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 728, 1);
    STFS(R(3) + 352, 1);
    gm_set_u32(R(3) + 732, R(0));
    gm_set_u32(R(3) + 356, R(0));
    if (!CR_BIT(ctx, 0)) {
        ctx->f[2].u = ctx->f[0].u;
    }
    LFS(0, R(4) + 8);
    LFS(1, F_1_E964);
    STFS(R(3) + 736, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 360, 2);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E968);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 12);
    LFS(2, F_1_E964);
    STFS(R(3) + 740, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 364, 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E968);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 16);
    LFS(1, F_1_E964);
    STFS(R(3) + 744, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 368, 2);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E968);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 36);
    LFS(2, F_1_E964);
    STFS(R(3) + 748, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 372, 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E968);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 40);
    LFS(1, F_1_E964);
    STFS(R(3) + 752, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 376, 2);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E968);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 20);
    LFS(2, F_1_E964);
    STFS(R(3) + 756, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 380, 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E968);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    R(0) = gm_u8(R(3) + 12);
    R(4) = 0;
    LFS(0, F_0_E968);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + 768, 2);
    STFS(R(3) + 392, 2);
    gm_set_u32(R(3) + 384, R(4));
    gm_set_u32(R(3) + 388, R(4));
    STFS(R(3) + 396, 0);
    gm_set_u32(R(3) + 760, R(4));
    gm_set_u32(R(3) + 764, R(4));
    STFS(R(3) + 772, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 72;
        BL(0x8026C858u, fn_801A3460);
        R(0) = R(3) + 135;
        R(3) = R(31) + 400;
        NV_R(30, R(0) & 0xFFFFFFE0u);
        BL(0x8026C868u, fn_801A44B0);
        R(0) = R(3) + 135;
        R(3) = R(0) & 0xFFFFFFE0u;
        if (CMPU(R(3), R(30)) < 0) {
            R(3) = R(30);
        }
        R(4) = gm_u32(R(31) + 20);
        if (CMPS(R(4), 0) != 0) {
            R(0) = gm_u32(R(4) + 28);
            R(0) = R(0) - R(4);
        } else {
            R(0) = 0;
        }
        if (CMPU(R(3), R(0)) <= 0) {
            if (CMPS(R(29), 0) == 0) {
                R(0) = gm_u32(R(31) + 16);
                if (CMPS(R(0), 1) != 0) {
                    R(3) = R(31) + 72;
                    BL(0x8026C918u, fn_801A3760);
                } else {
                    R(3) = R(31) + 400;
                    BL(0x8026C90Cu, fn_801A47D0);
                }
                NV_R(29, R(3));
            } else {
                R(3) = R(31) + 20;
                R(4) = R(1) + 12;
                R(5) = R(1) + 8;
                BL(0x8026C8C0u, hle_fn_80265330);
                R(0) = gm_u32(R(31) + 16);
                if (CMPS(R(0), 1) != 0) {
                    R(3) = R(31) + 72;
                    BL(0x8026C8E0u, fn_801A3690);
                } else {
                    R(3) = R(31) + 400;
                    BL(0x8026C8D4u, fn_801A4700);
                }
                R(4) = gm_u32(R(1) + 12);
                NV_R(29, R(3));
                R(5) = gm_u32(R(1) + 8);
                R(3) = R(31) + 20;
                BL(0x8026C8F4u, hle_fn_80265390);
            }
            R(0) = (uint32_t)-(int32_t)R(29);
            R(0) = R(0) |R(29);
            R(3) = rotl32(R(0), 1) & 0x1u;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8026C950: calls fn_801A48F0, fn_801A3880; a 48-byte frame */
static void nsnd_6c950(GM_CTX) {
    I2_FN(0x8026C950u);
    R(4) = R(3);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(8) - 2;
        R(3) = gm_u32(R(3) + 16);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        if (CMPS(R(0), R(3)) == 0) {
            if (CMPS(R(3), 1) != 0) {
                R(0) = gm_u32(R(5) + 0);
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(0));
                R(4) = R(4) + 72;
                R(0) = gm_u32(R(5) + 4);
                gm_set_u32(R(1) + 12, R(0));
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(R(1) + 16, R(0));
                BL(0x8026C9E0u, hle_fn_801A3880);
            } else {
                R(0) = gm_u32(R(5) + 0);
                R(3) = R(1) + 24;
                gm_set_u32(R(1) + 24, R(0));
                R(4) = R(4) + 400;
                R(0) = gm_u32(R(5) + 4);
                gm_set_u32(R(1) + 28, R(0));
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(R(1) + 32, R(0));
                R(0) = gm_u32(R(5) + 12);
                gm_set_u32(R(1) + 36, R(0));
                BL(0x8026C9B8u, fn_801A48F0);
            }
        }
    }
}

/* 0x8026C9F0: calls fn_80260860, fn_802610B0; virtual calls; a 16-byte frame */
static void nsnd_6c9f0(GM_CTX) {
    I2_FN(0x8026C9F0u);
    NV_R(31, R(3));
    BL(0x8026CA08u, hle_fn_80260860);
    BL(0x8026CA0Cu, hle_fn_802610B0);
    R(3) = R(3) - 2;
    R(0) = gm_u32(R(31) + 16);
    R(3) = cntlzw(R(3));
    R(3) = rotl32(R(3), 27) & 0x7FFFFFFu;
    if (CMPS(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026CA38u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x8026CA4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8026CA60: calls __dl__FPv; virtual calls; a 16-byte frame */
static void nsnd_6ca60(GM_CTX) {
    I2_FN(0x8026CA60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034EBB8);
        R(12) = VT_8034EBB8;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026CA9Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x8026CAB0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026CAC0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026CAE0: calls fn_8026CD30; a 64-byte frame */
static void nsnd_6cae0(GM_CTX) {
    I2_FN(0x8026CAE0u);
    R(5) = GM_HA(VT_8034EBE0);
    LFS(5, F_0_02_E970);
    R(6) = 0;
    LFS(1, F_1_E980);
    R(5) = VT_8034EBE0;
    R(0) = 5;
    LFS(4, F_3_E974);
    NV_R(31, R(3));
    LFS(3, F_0_6_E978);
    R(4) = R(1) + 8;
    LFS(2, F_0_4_E97C);
    LFS(0, F_0_E984);
    gm_set_u32(R(3) + 4, R(6));
    gm_set_u32(R(3) + 8, R(6));
    gm_set_u32(R(3) + 0, R(5));
    gm_set_u8(R(3) + 12, R(6));
    gm_set_u32(R(3) + 16, R(6));
    gm_set_u32(R(3) + 20, R(6));
    STFS(R(3) + 24, 5);
    STFS(R(3) + 28, 4);
    STFS(R(3) + 32, 3);
    STFS(R(3) + 36, 2);
    STFS(R(3) + 40, 1);
    gm_set_u32(R(3) + 44, R(0));
    STFS(R(3) + 48, 5);
    gm_set_u32(R(3) + 52, R(6));
    STFS(R(3) + 56, 0);
    STFS(R(3) + 60, 1);
    STFS(R(1) + 8, 5);
    STFS(R(1) + 12, 4);
    STFS(R(1) + 16, 3);
    STFS(R(1) + 20, 2);
    STFS(R(1) + 24, 1);
    gm_set_u32(R(1) + 28, R(0));
    STFS(R(1) + 32, 5);
    gm_set_u32(R(1) + 36, R(6));
    STFS(R(1) + 40, 0);
    STFS(R(1) + 44, 1);
    BL(0x8026CB8Cu, hle_fn_8026CD30);
    R(3) = R(31);
}

/* 0x8026CBB0: calls fn_801A6960; a 16-byte frame */
static void nsnd_6cbb0(GM_CTX) {
    I2_FN(0x8026CBB0u);
    R(3) = R(3) + 64;
    BL(0x8026CBC4u, fn_801A6960);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
}

/* 0x8026CBE0: calls fn_80265270 */
static void nsnd_6cbe0(GM_CTX) {
    R(3) = R(3) + 16;
    hle_fn_80265270(ctx, base);
}

/* 0x8026CBF0: calls fn_802652E0 */
static void nsnd_6cbf0(GM_CTX) {
    R(3) = R(3) + 16;
    hle_fn_802652E0(ctx, base);
}

/* 0x8026CC00: calls fn_801A6960, fn_80265330, fn_801A69C0, fn_80265390; a 32-byte frame */
static void nsnd_6cc00(GM_CTX) {
    I2_FN(0x8026CC00u);
    NV_R(30, R(3));
    R(3) = R(3) + 64;
    BL(0x8026CC20u, fn_801A6960);
    R(4) = gm_u32(R(30) + 16);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) - R(4);
    } else {
        R(0) = 0;
    }
    if (CMPU(R(3), R(0)) <= 0) {
        R(3) = R(30) + 16;
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        BL(0x8026CC64u, hle_fn_80265330);
        R(3) = R(30) + 64;
        BL(0x8026CC6Cu, fn_801A69C0);
        R(4) = gm_u32(R(1) + 12);
        NV_R(31, R(3));
        R(5) = gm_u32(R(1) + 8);
        R(3) = R(30) + 16;
        BL(0x8026CC80u, hle_fn_80265390);
        R(3) = R(30) + 64;
        BL(0x8026CC88u, fn_801A6960);
        R(0) = (uint32_t)-(int32_t)R(31);
        R(3) = 1;
        R(0) = R(0) |R(31);
        gm_set_u8(R(30) + 12, R(3));
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x8026CCC0: calls fn_80265330, fn_801A6CD0, fn_80265390; a 32-byte frame */
static void nsnd_6ccc0(GM_CTX) {
    I2_FN(0x8026CCC0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 12, R(0));
        R(3) = R(3) + 16;
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        BL(0x8026CCF8u, hle_fn_80265330);
        R(3) = R(31) + 64;
        BL(0x8026CD00u, fn_801A6CD0);
        R(4) = gm_u32(R(1) + 12);
        R(3) = R(31) + 16;
        R(5) = gm_u32(R(1) + 8);
        BL(0x8026CD10u, hle_fn_80265390);
    }
}

/* 0x8026CD30: calls fn_801A6960, fn_80265330, fn_801A6B40, fn_80265390, fn_801A6C10; a 32-byte
 * frame */
static void nsnd_6cd30(GM_CTX) {
    I2_FN(0x8026CD30u);
    LFS(2, R(4) + 24);
    LFS(8, F_0_E984);
    LFS(7, R(4) + 0);
    cr_fcmp(ctx, 0, F(2), F(8));
    LFS(6, R(4) + 4);
    NV_R(29, R(3));
    LFS(5, R(4) + 8);
    LFS(4, R(4) + 12);
    LFS(3, R(4) + 16);
    R(5) = gm_u32(R(4) + 20);
    R(0) = gm_u32(R(4) + 28);
    LFS(1, R(4) + 32);
    LFS(0, R(4) + 36);
    STFS(R(3) + 24, 7);
    STFS(R(3) + 28, 6);
    STFS(R(3) + 32, 5);
    STFS(R(3) + 36, 4);
    STFS(R(3) + 40, 3);
    gm_set_u32(R(3) + 44, R(5));
    STFS(R(3) + 48, 2);
    gm_set_u32(R(3) + 52, R(0));
    STFS(R(3) + 56, 1);
    STFS(R(3) + 60, 0);
    if (!CR_BIT(ctx, 0)) {
        ctx->f[8].u = ctx->f[2].u;
    }
    LFS(0, R(3) + 248);
    cr_fcmp(ctx, 0, F(8), F(0));
    R(0) = ctx->cr;
    LFS(1, R(4) + 24);
    LFS(0, R(4) + 0);
    R(0) = rotl32(R(0), 3) & 0x1u;
    NV_R(30, R(0) ^ 0x1u);
    R(0) = gm_u32(R(4) + 20);
    cr_fcmp(ctx, 0, F(0), F(1));
    gm_set_u32(R(3) + 244, R(0));
    STFS(R(3) + 248, 8);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E984);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 4);
    LFS(2, F_0_E984);
    R(0) = gm_u32(R(4) + 28);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 252, 1);
    gm_set_u32(R(3) + 256, R(0));
    if (!CR_BIT(ctx, 0)) {
        ctx->f[2].u = ctx->f[0].u;
    }
    LFS(0, R(4) + 8);
    LFS(1, F_1_E980);
    STFS(R(3) + 260, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E984);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 12);
    LFS(2, F_1_E980);
    STFS(R(3) + 264, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E984);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 32);
    LFS(1, F_1_E980);
    STFS(R(3) + 268, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E984);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 36);
    LFS(2, F_1_E980);
    STFS(R(3) + 272, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E984);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 16);
    LFS(1, F_1_E980);
    STFS(R(3) + 276, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E984);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    R(0) = gm_u8(R(3) + 12);
    NV_R(31, 0);
    LFS(0, F_0_E984);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + 288, 1);
    gm_set_u32(R(3) + 280, R(31));
    gm_set_u32(R(3) + 284, R(31));
    STFS(R(3) + 292, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 64;
        BL(0x8026CF2Cu, fn_801A6960);
        R(4) = gm_u32(R(29) + 16);
        R(0) = R(3) + 135;
        R(3) = R(0) & 0xFFFFFFE0u;
        if (CMPS(R(4), 0) != 0) {
            R(0) = gm_u32(R(4) + 28);
            NV_R(31, R(0) - R(4));
        }
        if (CMPU(R(3), R(31)) <= 0) {
            if (CMPS(R(30), 0) == 0) {
                R(3) = R(29) + 64;
                BL(0x8026CF9Cu, fn_801A6C10);
                NV_R(30, R(3));
            } else {
                R(3) = R(29) + 16;
                R(4) = R(1) + 12;
                R(5) = R(1) + 8;
                BL(0x8026CF74u, hle_fn_80265330);
                R(3) = R(29) + 64;
                BL(0x8026CF7Cu, fn_801A6B40);
                R(4) = gm_u32(R(1) + 12);
                NV_R(30, R(3));
                R(5) = gm_u32(R(1) + 8);
                R(3) = R(29) + 16;
                BL(0x8026CF90u, hle_fn_80265390);
            }
            R(0) = (uint32_t)-(int32_t)R(30);
            R(0) = R(0) |R(30);
            R(3) = rotl32(R(0), 1) & 0x1u;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8026CFD0: calls fn_801A6D30; a 32-byte frame */
static void nsnd_6cfd0(GM_CTX) {
    I2_FN(0x8026CFD0u);
    R(4) = R(3);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(8), 2) != 0) {
            R(0) = gm_u32(R(5) + 0);
            R(3) = R(1) + 8;
            gm_set_u32(R(1) + 8, R(0));
            R(4) = R(4) + 64;
            R(0) = gm_u32(R(5) + 4);
            gm_set_u32(R(1) + 12, R(0));
            R(0) = gm_u32(R(5) + 8);
            gm_set_u32(R(1) + 16, R(0));
            BL(0x8026D018u, fn_801A6D30);
        }
    }
}

/* 0x8026D030: calls __dl__FPv; virtual calls; a 16-byte frame */
static void nsnd_6d030(GM_CTX) {
    I2_FN(0x8026D030u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034EBE0);
        R(12) = VT_8034EBE0;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026D06Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x8026D080u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026D090u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026D0B0: calls fn_8026D3B0; a 64-byte frame */
static void nsnd_6d0b0(GM_CTX) {
    I2_FN(0x8026D0B0u);
    R(5) = GM_HA(VT_8034EC08);
    LFS(5, F_0_02_E988);
    R(6) = 0;
    LFS(1, F_1_E998);
    R(5) = VT_8034EC08;
    R(0) = 5;
    LFS(4, F_3_E98C);
    NV_R(31, R(3));
    LFS(3, F_0_6_E990);
    R(4) = R(1) + 8;
    LFS(2, F_0_4_E994);
    LFS(0, F_0_E99C);
    gm_set_u32(R(3) + 4, R(6));
    gm_set_u32(R(3) + 8, R(6));
    gm_set_u32(R(3) + 0, R(5));
    gm_set_u8(R(3) + 12, R(6));
    gm_set_u32(R(3) + 20, R(6));
    gm_set_u32(R(3) + 24, R(6));
    STFS(R(3) + 28, 5);
    STFS(R(3) + 32, 4);
    STFS(R(3) + 36, 3);
    STFS(R(3) + 40, 2);
    STFS(R(3) + 44, 1);
    gm_set_u32(R(3) + 48, R(0));
    STFS(R(3) + 52, 5);
    gm_set_u32(R(3) + 56, R(6));
    STFS(R(3) + 60, 0);
    STFS(R(3) + 64, 1);
    STFS(R(1) + 8, 5);
    STFS(R(1) + 12, 4);
    STFS(R(1) + 16, 3);
    STFS(R(1) + 20, 2);
    STFS(R(1) + 24, 1);
    gm_set_u32(R(1) + 28, R(0));
    STFS(R(1) + 32, 5);
    gm_set_u32(R(1) + 36, R(6));
    STFS(R(1) + 40, 0);
    STFS(R(1) + 44, 1);
    BL(0x8026D15Cu, hle_fn_8026D3B0);
    R(3) = R(31);
}

/* 0x8026D180: calls fn_801A6960, fn_801A7690; a 16-byte frame */
static void nsnd_6d180(GM_CTX) {
    I2_FN(0x8026D180u);
    NV_R(31, R(3));
    R(3) = R(3) + 68;
    BL(0x8026D19Cu, fn_801A6960);
    R(0) = R(3) + 135;
    R(3) = R(31) + 300;
    NV_R(31, R(0) & 0xFFFFFFE0u);
    BL(0x8026D1ACu, fn_801A7690);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(3), R(31)) < 0) {
        R(3) = R(31);
    }
}

/* 0x8026D1E0: calls fn_80265270 */
static void nsnd_6d1e0(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_80265270(ctx, base);
}

/* 0x8026D1F0: calls fn_802652E0 */
static void nsnd_6d1f0(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_802652E0(ctx, base);
}

/* 0x8026D200: calls fn_801A6960, fn_801A7690, fn_80260860, fn_802610B0, fn_80265330, fn_801A76F0,
 * fn_80265390, fn_801A69C0; a 32-byte frame */
static void nsnd_6d200(GM_CTX) {
    I2_FN(0x8026D200u);
    NV_R(30, R(3));
    R(3) = R(3) + 68;
    BL(0x8026D220u, fn_801A6960);
    R(0) = R(3) + 135;
    R(3) = R(30) + 300;
    NV_R(31, R(0) & 0xFFFFFFE0u);
    BL(0x8026D230u, fn_801A7690);
    R(0) = R(3) + 135;
    R(3) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(3), R(31)) < 0) {
        R(3) = R(31);
    }
    R(4) = gm_u32(R(30) + 20);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) - R(4);
    } else {
        R(0) = 0;
    }
    if (CMPU(R(3), R(0)) <= 0) {
        BL(0x8026D274u, hle_fn_80260860);
        BL(0x8026D278u, hle_fn_802610B0);
        if (CMPS(R(3), 2) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 16, R(0));
            R(3) = R(30) + 20;
            R(4) = R(1) + 12;
            R(5) = R(1) + 8;
            BL(0x8026D2D8u, hle_fn_80265330);
            R(3) = R(30) + 68;
            BL(0x8026D2E0u, fn_801A69C0);
            R(4) = gm_u32(R(1) + 12);
            NV_R(31, R(3));
            R(5) = gm_u32(R(1) + 8);
            R(3) = R(30) + 20;
            BL(0x8026D2F4u, hle_fn_80265390);
            R(3) = R(30) + 68;
            BL(0x8026D2FCu, fn_801A6960);
        } else {
            R(0) = 1;
            gm_set_u32(R(30) + 16, R(0));
            R(3) = R(30) + 20;
            R(4) = R(1) + 12;
            R(5) = R(1) + 8;
            BL(0x8026D298u, hle_fn_80265330);
            R(3) = R(30) + 300;
            BL(0x8026D2A0u, fn_801A76F0);
            R(4) = gm_u32(R(1) + 12);
            NV_R(31, R(3));
            R(5) = gm_u32(R(1) + 8);
            R(3) = R(30) + 20;
            BL(0x8026D2B4u, hle_fn_80265390);
            R(3) = R(30) + 300;
            BL(0x8026D2BCu, fn_801A7690);
        }
        R(0) = (uint32_t)-(int32_t)R(31);
        R(3) = 1;
        R(0) = R(0) |R(31);
        gm_set_u8(R(30) + 12, R(3));
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x8026D330: calls fn_80265330, fn_801A7A20, fn_801A6CD0, fn_80265390; a 32-byte frame */
static void nsnd_6d330(GM_CTX) {
    I2_FN(0x8026D330u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 12, R(0));
        R(3) = R(3) + 20;
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        BL(0x8026D368u, hle_fn_80265330);
        R(0) = gm_u32(R(31) + 16);
        if (CMPS(R(0), 1) != 0) {
            R(3) = R(31) + 68;
            BL(0x8026D388u, fn_801A6CD0);
        } else {
            R(3) = R(31) + 300;
            BL(0x8026D37Cu, fn_801A7A20);
        }
        R(4) = gm_u32(R(1) + 12);
        R(3) = R(31) + 20;
        R(5) = gm_u32(R(1) + 8);
        BL(0x8026D398u, hle_fn_80265390);
    }
}

/* 0x8026D3B0: calls fn_801A6960, fn_801A7690, fn_80265330, fn_801A7890, fn_801A6B40, fn_80265390,
 * fn_801A7960, fn_801A6C10; a 32-byte frame */
static void nsnd_6d3b0(GM_CTX) {
    I2_FN(0x8026D3B0u);
    LFS(2, R(4) + 24);
    LFS(8, F_0_E99C);
    NV_R(31, R(3));
    LFS(7, R(4) + 0);
    cr_fcmp(ctx, 0, F(2), F(8));
    LFS(6, R(4) + 4);
    LFS(5, R(4) + 8);
    LFS(4, R(4) + 12);
    LFS(3, R(4) + 16);
    R(5) = gm_u32(R(4) + 20);
    R(0) = gm_u32(R(4) + 28);
    LFS(1, R(4) + 32);
    LFS(0, R(4) + 36);
    STFS(R(3) + 28, 7);
    STFS(R(3) + 32, 6);
    STFS(R(3) + 36, 5);
    STFS(R(3) + 40, 4);
    STFS(R(3) + 44, 3);
    gm_set_u32(R(3) + 48, R(5));
    STFS(R(3) + 52, 2);
    gm_set_u32(R(3) + 56, R(0));
    STFS(R(3) + 60, 1);
    STFS(R(3) + 64, 0);
    if (!CR_BIT(ctx, 0)) {
        ctx->f[8].u = ctx->f[2].u;
    }
    LFS(0, R(3) + 252);
    cr_fcmp(ctx, 0, F(8), F(0));
    R(0) = ctx->cr;
    LFS(1, R(4) + 24);
    LFS(0, R(4) + 0);
    R(0) = rotl32(R(0), 3) & 0x1u;
    NV_R(29, R(0) ^ 0x1u);
    R(0) = gm_u32(R(4) + 20);
    cr_fcmp(ctx, 0, F(0), F(1));
    gm_set_u32(R(3) + 508, R(0));
    gm_set_u32(R(3) + 248, R(0));
    STFS(R(3) + 512, 8);
    STFS(R(3) + 252, 8);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E99C);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 4);
    LFS(2, F_0_E99C);
    R(0) = gm_u32(R(4) + 28);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 516, 1);
    STFS(R(3) + 256, 1);
    gm_set_u32(R(3) + 520, R(0));
    gm_set_u32(R(3) + 260, R(0));
    if (!CR_BIT(ctx, 0)) {
        ctx->f[2].u = ctx->f[0].u;
    }
    LFS(0, R(4) + 8);
    LFS(1, F_1_E998);
    STFS(R(3) + 524, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 264, 2);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E99C);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 12);
    LFS(2, F_1_E998);
    STFS(R(3) + 528, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 268, 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E99C);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 32);
    LFS(1, F_1_E998);
    STFS(R(3) + 532, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 272, 2);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E99C);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 36);
    LFS(2, F_1_E998);
    STFS(R(3) + 536, 1);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + 276, 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_E99C);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[0].u;
        }
    }
    LFS(0, R(4) + 16);
    LFS(1, F_1_E998);
    STFS(R(3) + 540, 2);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(3) + 280, 2);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_0_E99C);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
    }
    R(0) = gm_u8(R(3) + 12);
    R(4) = 0;
    LFS(0, F_0_E99C);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + 552, 1);
    STFS(R(3) + 292, 1);
    gm_set_u32(R(3) + 284, R(4));
    gm_set_u32(R(3) + 288, R(4));
    STFS(R(3) + 296, 0);
    gm_set_u32(R(3) + 544, R(4));
    gm_set_u32(R(3) + 548, R(4));
    STFS(R(3) + 556, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 68;
        BL(0x8026D5E0u, fn_801A6960);
        R(0) = R(3) + 135;
        R(3) = R(31) + 300;
        NV_R(30, R(0) & 0xFFFFFFE0u);
        BL(0x8026D5F0u, fn_801A7690);
        R(0) = R(3) + 135;
        R(3) = R(0) & 0xFFFFFFE0u;
        if (CMPU(R(3), R(30)) < 0) {
            R(3) = R(30);
        }
        R(4) = gm_u32(R(31) + 20);
        if (CMPS(R(4), 0) != 0) {
            R(0) = gm_u32(R(4) + 28);
            R(0) = R(0) - R(4);
        } else {
            R(0) = 0;
        }
        if (CMPU(R(3), R(0)) <= 0) {
            if (CMPS(R(29), 0) == 0) {
                R(0) = gm_u32(R(31) + 16);
                if (CMPS(R(0), 1) != 0) {
                    R(3) = R(31) + 68;
                    BL(0x8026D6A0u, fn_801A6C10);
                } else {
                    R(3) = R(31) + 300;
                    BL(0x8026D694u, fn_801A7960);
                }
                NV_R(29, R(3));
            } else {
                R(3) = R(31) + 20;
                R(4) = R(1) + 12;
                R(5) = R(1) + 8;
                BL(0x8026D648u, hle_fn_80265330);
                R(0) = gm_u32(R(31) + 16);
                if (CMPS(R(0), 1) != 0) {
                    R(3) = R(31) + 68;
                    BL(0x8026D668u, fn_801A6B40);
                } else {
                    R(3) = R(31) + 300;
                    BL(0x8026D65Cu, fn_801A7890);
                }
                R(4) = gm_u32(R(1) + 12);
                NV_R(29, R(3));
                R(5) = gm_u32(R(1) + 8);
                R(3) = R(31) + 20;
                BL(0x8026D67Cu, hle_fn_80265390);
            }
            R(0) = (uint32_t)-(int32_t)R(29);
            R(0) = R(0) |R(29);
            R(3) = rotl32(R(0), 1) & 0x1u;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8026D6D0: calls fn_801A7A80, fn_801A6D30; a 48-byte frame */
static void nsnd_6d6d0(GM_CTX) {
    I2_FN(0x8026D6D0u);
    R(4) = R(3);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(8) - 2;
        R(3) = gm_u32(R(3) + 16);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        if (CMPS(R(0), R(3)) == 0) {
            if (CMPS(R(3), 1) != 0) {
                R(0) = gm_u32(R(5) + 0);
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(0));
                R(4) = R(4) + 68;
                R(0) = gm_u32(R(5) + 4);
                gm_set_u32(R(1) + 12, R(0));
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(R(1) + 16, R(0));
                BL(0x8026D760u, fn_801A6D30);
            } else {
                R(0) = gm_u32(R(5) + 0);
                R(3) = R(1) + 24;
                gm_set_u32(R(1) + 24, R(0));
                R(4) = R(4) + 300;
                R(0) = gm_u32(R(5) + 4);
                gm_set_u32(R(1) + 28, R(0));
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(R(1) + 32, R(0));
                R(0) = gm_u32(R(5) + 12);
                gm_set_u32(R(1) + 36, R(0));
                BL(0x8026D738u, fn_801A7A80);
            }
        }
    }
}

/* 0x8026D770: calls fn_80260860, fn_802610B0; virtual calls; a 16-byte frame */
static void nsnd_6d770(GM_CTX) {
    I2_FN(0x8026D770u);
    NV_R(31, R(3));
    BL(0x8026D788u, hle_fn_80260860);
    BL(0x8026D78Cu, hle_fn_802610B0);
    R(3) = R(3) - 2;
    R(0) = gm_u32(R(31) + 16);
    R(3) = cntlzw(R(3));
    R(3) = rotl32(R(3), 27) & 0x7FFFFFFu;
    if (CMPS(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026D7B8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x8026D7CCu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8026D7E0: calls __dl__FPv; virtual calls; a 16-byte frame */
static void nsnd_6d7e0(GM_CTX) {
    I2_FN(0x8026D7E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034EC08);
        R(12) = VT_8034EC08;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8026D81Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x8026D830u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026D840u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026D860: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_6d860(GM_CTX) {
    I2_FN(0x8026D860u);
    NV_R(31, R(3));
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    BL(0x8026D890u, OSDisableInterrupts_801B1140);
    R(0) = R(28) + 3;
    R(4) = R(30) + 3;
    R(6) = R(0) & 0xFFFFFFFCu;
    R(7) = 0;
    R(0) = R(6) - R(28);
    R(4) = R(4) & 0xFFFFFFFCu;
    R(0) = R(29) - R(0);
    NV_R(30, divwu(R(0), R(4)));
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(30), 0x8u);
        R(5) = R(30) - 8;
        if (CR_BIT(ctx, 1)) {
            R(0) = R(5) + 7;
            R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
            ctx->ctr = R(0);
            if (CMPU(R(5), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(31) + 0);
                    R(8) = R(6);
                    gm_set_u32(R(6) + 0, R(0));
                    R(7) = R(7) + 8;
                    gm_set_u32(R(31) + 0, R(6));
                    R(6) = R(6) + R(4);
                    R(5) = R(6);
                    gm_set_u32(R(6) + 0, R(8));
                    gm_set_u32(R(31) + 0, R(6));
                    R(6) = R(6) + R(4);
                    R(0) = R(6);
                    gm_set_u32(R(6) + 0, R(5));
                    gm_set_u32(R(31) + 0, R(6));
                    R(6) = R(6) + R(4);
                    R(5) = R(6);
                    gm_set_u32(R(6) + 0, R(0));
                    gm_set_u32(R(31) + 0, R(6));
                    R(6) = R(6) + R(4);
                    R(0) = R(6);
                    gm_set_u32(R(6) + 0, R(5));
                    gm_set_u32(R(31) + 0, R(6));
                    R(6) = R(6) + R(4);
                    R(5) = R(6);
                    gm_set_u32(R(6) + 0, R(0));
                    gm_set_u32(R(31) + 0, R(6));
                    R(6) = R(6) + R(4);
                    R(0) = R(6);
                    gm_set_u32(R(6) + 0, R(5));
                    gm_set_u32(R(31) + 0, R(6));
                    { uint32_t ea_ = R(6) + R(4); st32(base, ea_, R(0)); R(6) = ea_; }
                    gm_set_u32(R(31) + 0, R(6));
                    R(6) = R(6) + R(4);
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                }
            }
        }
        R(0) = R(30) - R(7);
        ctx->ctr = R(0);
        if (CMPU(R(7), R(30)) < 0) {
            for (;;) {
                R(0) = gm_u32(R(31) + 0);
                gm_set_u32(R(6) + 0, R(0));
                gm_set_u32(R(31) + 0, R(6));
                R(6) = R(6) + R(4);
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
        }
    }
    BL(0x8026D980u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x8026D9B0: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_6d9b0(GM_CTX) {
    I2_FN(0x8026D9B0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8026D9D8u, OSDisableInterrupts_801B1140);
    R(5) = gm_u32(R(29) + 0);
    R(4) = R(30) + R(31);
    for (;;) {
        if (CMPS(R(5), 0) != 0) {
            GM_LOOP();
            do {
                if (CMPU(R(30), R(5)) <= 0) {
                    if (CMPU(R(5), R(4)) < 0) {
                        R(0) = gm_u32(R(5) + 0);
                        gm_set_u32(R(29) + 0, R(0));
                        break;
                    }
                }
                NV_R(29, R(5));
            } while (0);
            R(5) = gm_u32(R(5) + 0);
        } else {
            break;
        }
    }
    BL(0x8026DA18u, hle_OSRestoreInterrupts);
}

/* 0x8026DA40: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_6da40(GM_CTX) {
    I2_FN(0x8026DA40u);
    NV_R(31, R(3));
    BL(0x8026DA58u, OSDisableInterrupts_801B1140);
    R(4) = gm_u32(R(31) + 0);
    NV_R(31, 0);
    for (;;) {
        if (CMPS(R(4), 0) != 0) {
            GM_LOOP();
            R(4) = gm_u32(R(4) + 0);
            NV_R(31, R(31) + 1);
        } else {
            break;
        }
    }
    BL(0x8026DA7Cu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x8026DAA0: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_6daa0(GM_CTX) {
    I2_FN(0x8026DAA0u);
    NV_R(30, R(3));
    BL(0x8026DABCu, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u32(R(30) + 0));
    if (CMPS(R(31), 0) != 0) {
        R(0) = gm_u32(R(31) + 0);
        gm_set_u32(R(30) + 0, R(0));
        BL(0x8026DAE0u, hle_OSRestoreInterrupts);
        R(3) = R(31);
    } else {
        BL(0x8026DACCu, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x8026DB00: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_6db00(GM_CTX) {
    I2_FN(0x8026DB00u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8026DB20u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(30) + 0);
    gm_set_u32(R(31) + 0, R(0));
    gm_set_u32(R(30) + 0, R(31));
    BL(0x8026DB30u, hle_OSRestoreInterrupts);
}

/* 0x8026DDB0: calls fn_80275670, __dl__FPv; a 16-byte frame */
static void nsnd_6ddb0(GM_CTX) {
    I2_FN(0x8026DDB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8026DDDCu, hle_fn_80275670);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026DDECu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026DE10: calls fn_80275D70, fn_802756D0, fn_80275ED0, fn_80275E20; a 16-byte frame */
static void nsnd_6de10(GM_CTX) {
    I2_FN(0x8026DE10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 268;
    BL(0x8026DE34u, hle_fn_80275D70);
    R(3) = R(30);
    R(4) = R(30) + 268;
    BL(0x8026DE40u, hle_fn_802756D0);
    R(0) = gm_u32(R(30) + 292);
    R(3) = R(30) + 268;
    R(5) = gm_u32(R(30) + 296);
    R(4) = R(0) + R(31);
    BL(0x8026DE54u, hle_fn_80275ED0);
    R(0) = gm_u32(R(30) + 284);
    R(3) = R(30) + 268;
    R(5) = gm_u32(R(30) + 288);
    R(4) = R(0) + R(31);
    BL(0x8026DE68u, hle_fn_80275E20);
    gm_set_u32(R(30) + 264, R(31));
    R(3) = 1;
}

/* 0x8026DE90: calls fn_802756E0 */
static void nsnd_6de90(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 264, R(0));
    hle_fn_802756E0(ctx, base);
}

/* 0x8026DEA0: calls fn_80275840, fn_80275800, fn_80275810; a 80-byte frame */
static void nsnd_6dea0(GM_CTX) {
    I2_FN(0x8026DEA0u);
    R(5) = 0;
    R(6) = R(1) + 8;
    NV_R(31, R(3));
    BL(0x8026DEC0u, hle_fn_80275840);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(1) + 8);
        R(3) = R(31);
        R(5) = R(1) + 40;
        BL(0x8026DEE0u, hle_fn_80275800);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(1) + 8);
            R(3) = R(31);
            R(5) = gm_u32(R(1) + 12);
            R(6) = R(1) + 16;
            BL(0x8026DF04u, hle_fn_80275810);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(1) + 44);
                if (CMPS(R(0), 0) == 0) {
                    R(4) = gm_u32(R(1) + 48);
                    R(0) = gm_u32(R(1) + 20);
                    R(3) = gm_u32(R(31) + 264);
                    R(0) = R(4) + R(0);
                    R(3) = R(3) + R(0);
                } else {
                    R(3) = 0;
                }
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

/* 0x8026DF50: calls fn_80275840, fn_80275800, fn_80275810; a 80-byte frame */
static void nsnd_6df50(GM_CTX) {
    I2_FN(0x8026DF50u);
    R(5) = 0;
    R(6) = R(1) + 8;
    NV_R(31, R(3));
    BL(0x8026DF70u, hle_fn_80275840);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(1) + 8);
        R(3) = R(31);
        R(5) = R(1) + 40;
        BL(0x8026DF90u, hle_fn_80275800);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(1) + 8);
            R(3) = R(31);
            R(5) = gm_u32(R(1) + 12);
            R(6) = R(1) + 16;
            BL(0x8026DFB4u, hle_fn_80275810);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(1) + 44);
                if (CMPS(R(0), 0) == 0) {
                    R(4) = gm_u32(R(1) + 56);
                    R(0) = gm_u32(R(1) + 28);
                    R(3) = gm_u32(R(31) + 264);
                    R(0) = R(4) + R(0);
                    R(3) = R(3) + R(0);
                } else {
                    R(3) = 0;
                }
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

/* 0x8026E000: a leaf */
static void nsnd_6e000(GM_CTX) {
    R(0) = gm_u32(R(3) + 264);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(5), 0x20u) >= 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(3) = R(4);
            if (!CR_BIT(ctx, 2)) {
                R(5) = GM_HA(VT_8034EC30);
                R(8) = 0;
                R(5) = VT_8034EC30;
                R(0) = R(6) + R(0);
                gm_set_u8(R(4) + 4, R(8));
                gm_set_u32(R(4) + 12, R(8));
                gm_set_u32(R(4) + 16, R(8));
                gm_set_u32(R(4) + 0, R(5));
                gm_set_u32(R(4) + 20, R(0));
                gm_set_u32(R(4) + 24, R(7));
                gm_set_u32(R(4) + 28, R(8));
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x8026E060: a leaf */
static void nsnd_6e060(GM_CTX) {
    R(3) = 0;
}

/* 0x8026E070: a leaf */
static void nsnd_6e070(GM_CTX) {
    R(3) = 32;
}

/* 0x8026E080: a leaf */
static void nsnd_6e080(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 28, R(0));
}

/* 0x8026E0A0: calls memcpy; a 16-byte frame */
static void nsnd_6e0a0(GM_CTX) {
    I2_FN(0x8026E0A0u);
    NV_R(31, R(5));
    R(6) = gm_u32(R(3) + 28);
    R(0) = gm_u32(R(3) + 24);
    R(0) = R(0) - R(6);
    if (CMPU(R(5), R(0)) > 0) {
        NV_R(31, R(0));
    }
    R(0) = gm_u32(R(3) + 20);
    R(3) = R(4);
    R(5) = R(31);
    R(4) = R(6) + R(0);
    BL(0x8026E0E0u, hle_memcpy);
    R(3) = R(31);
}

/* 0x8026E100: a leaf */
static void nsnd_6e100(GM_CTX) {
    if (CMPS(R(5), 0) == 0) {
        gm_set_u32(R(3) + 28, R(4));
    } else {
        if (CMPU(R(5), 0x1u) == 0) {
            R(0) = gm_u32(R(3) + 28);
            R(0) = R(0) + R(4);
            gm_set_u32(R(3) + 28, R(0));
        } else {
            if (CMPU(R(5), 0x2u) == 0) {
                R(0) = gm_u32(R(3) + 24);
                R(0) = R(0) - R(4);
                gm_set_u32(R(3) + 28, R(0));
            }
        }
    }
}

/* 0x8026E144: a leaf */
static void nsnd_6e144(GM_CTX) {

}

/* 0x8026E150: a leaf */
static void nsnd_6e150(GM_CTX) {
    R(3) = gm_u32(R(3) + 24);
}

/* 0x8026E160: a leaf */
static void nsnd_6e160(GM_CTX) {
    R(3) = gm_u32(R(3) + 28);
}

/* 0x8026E170: a leaf */
static void nsnd_6e170(GM_CTX) {
    R(3) = 0;
}

/* 0x8026E180: a leaf */
static void nsnd_6e180(GM_CTX) {
    R(3) = 1;
}

/* 0x8026E190: a leaf */
static void nsnd_6e190(GM_CTX) {
    R(3) = 0;
}

/* 0x8026E1A0: a leaf */
static void nsnd_6e1a0(GM_CTX) {
    R(3) = 1;
}

/* 0x8026E1B0: a leaf */
static void nsnd_6e1b0(GM_CTX) {
    R(3) = 1;
}

/* 0x8026E1C0: calls __dl__FPv; a 16-byte frame */
static void nsnd_6e1c0(GM_CTX) {
    I2_FN(0x8026E1C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8026E1E8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8026E210: virtual calls */
static void nsnd_6e210(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8026E220: a leaf */
static void nsnd_6e220(GM_CTX) {

}

/* 0x8026E270: calls fn_8026E220 */
static void nsnd_6e270(GM_CTX) {
    R(3) = R(3) - 180;
    hle_fn_8026E220(ctx, base);
}

/* 0x8026E280: calls fn_802719D0 */
static void nsnd_6e280(GM_CTX) {
    R(3) = R(3) - 180;
    hle_fn_802719D0(ctx, base);
}

/* 0x8026E290: calls fn_8026E210 */
static void nsnd_6e290(GM_CTX) {
    R(3) = R(3) - 192;
    hle_fn_8026E210(ctx, base);
}

/* 0x8026F440: a leaf */
static void nsnd_6f440(GM_CTX) {
    R(0) = gm_u8(R(4) + R(3));
    R(6) = R(4) + R(3);
    if (CMPU(R(0), 0xFEu) == 0) {
        R(7) = gm_u8(R(6) + 1);
        R(3) = R(4) + 3;
        R(0) = gm_u8(R(6) + 2);
        R(7) = rotl32(R(7), 8) & 0xFFFFFF00u;
        R(7) = R(7) |R(0);
        gm_set_u32(R(5) + 0, R(7));
    } else {
        R(0) = 1;
        gm_set_u32(R(5) + 0, R(0));
        R(3) = R(4);
    }
}

/* 0x8026F630: calls fn_8026D9B0 */
static void nsnd_6f630(GM_CTX) {
    R(3) = R(3) + 8;
    hle_fn_8026D9B0(ctx, base);
}

/* 0x8026F650: calls __dl__FPv; a 16-byte frame */
static void nsnd_6f650(GM_CTX) {
    I2_FN(0x8026F650u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8026F678u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8026F6E0: calls fn_801D9850, fn_802756E0, fn_80275670, __dl__FPv; a 16-byte frame */
static void nsnd_6f6e0(GM_CTX) {
    I2_FN(0x8026F6E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 472);
        R(4) = GM_HA(VT_8034EF68);
        R(4) = VT_8034EF68;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 332;
            BL(0x8026F724u, fn_801D9850);
            R(0) = 0;
            gm_set_u8(R(30) + 472, R(0));
        }
        R(3) = R(30);
        BL(0x8026F734u, hle_fn_802756E0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8026F740u, hle_fn_80275670);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026F750u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026F770: calls fn_801D9850, fn_802756E0, fn_801D95B0, fn_8026FB90, fn_801DAA70, fn_80275CC0; a
 * 352-byte frame */
static void nsnd_6f770(GM_CTX) {
    I2_FN(0x8026F770u);
    int brk_8026f8d4 = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 472);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 332;
        BL(0x8026F7A8u, fn_801D9850);
        R(0) = 0;
        gm_set_u8(R(30) + 472, R(0));
        R(3) = R(30);
        BL(0x8026F7B8u, hle_fn_802756E0);
    }
    R(3) = R(31);
    R(4) = R(30) + 332;
    R(5) = 1;
    BL(0x8026F7C8u, fn_801D95B0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(30) + 472, R(0));
        R(3) = R(30);
        BL(0x8026F7E8u, hle_fn_8026FB90);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 0);
            NV_R(29, R(1) + 72);
            NV_R(28, R(1) + 328);
            R(0) = (uint32_t)(int8_t)R(0);
            if (CMPS(R(0), 47) != 0) {
                if (CMPS(R(0), 92) != 0) {
                    R(3) = R(1) + 8;
                    BL(0x8026F820u, fn_801DAA70);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(1) + 8;
                        for (;;) {
                            R(0) = gm_u8(R(3) + 0);
                            R(0) = (uint32_t)(int8_t)R(0);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                GM_LOOP();
                                if (CMPU(R(29), R(28)) < 0) {
                                    R(0) = gm_u8(R(3) + 0);
                                    R(3) = R(3) + 1;
                                    gm_set_u8(R(29) + 0, R(0));
                                    NV_R(29, R(29) + 1);
                                } else {
                                    R(3) = 0;
                                    return;
                                }
                            } else {
                                if (CMPU(R(29), R(28)) < 0) {
                                    R(0) = 47;
                                    gm_set_u8(R(29) + 0, R(0));
                                    NV_R(29, R(29) + 1);
                                    break;
                                } else {
                                    R(3) = 0;
                                    return;
                                }
                            }
                        }
                    } else {
                        R(3) = 0;
                        return;
                    }
                }
            }
            R(4) = R(31);
            for (;;) {
                R(3) = gm_u8(R(31) + 0);
                R(0) = (uint32_t)(int8_t)R(3);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    GM_LOOP();
                    do {
                        R(0) = (uint32_t)(int8_t)R(3);
                        if (CMPS(R(0), 47) != 0) {
                            if (CMPS(R(0), 92) != 0) {
                                break;
                            }
                        }
                        R(0) = R(31) - R(4);
                        ctx->ctr = R(0);
                        if (CMPU(R(4), R(31)) < 0) {
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                if (CMPU(R(29), R(28)) < 0) {
                                    R(0) = gm_u8(R(4) + 0);
                                    R(4) = R(4) + 1;
                                    gm_set_u8(R(29) + 0, R(0));
                                    NV_R(29, R(29) + 1);
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                    } else {
                                        brk_8026f8d4 = 1;
                                        break;
                                    }
                                } else {
                                    R(3) = 0;
                                    return;
                                }
                            }
                            if (brk_8026f8d4) break;
                        }
                    } while (0);
                    brk_8026f8d4 = 0;
                    NV_R(31, R(31) + 1);
                } else {
                    if (CMPU(R(29), R(28)) < 0) {
                        R(0) = 0;
                        gm_set_u8(R(29) + 0, R(0));
                        R(3) = R(30);
                        R(4) = R(1) + 72;
                        BL(0x8026F908u, hle_fn_80275CC0);
                        R(3) = 1;
                        return;
                    } else {
                        R(3) = 0;
                        return;
                    }
                }
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x8026F930: calls fn_801D9850, fn_802756E0; a 16-byte frame */
static void nsnd_6f930(GM_CTX) {
    I2_FN(0x8026F930u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 472);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 332;
        BL(0x8026F958u, fn_801D9850);
        R(0) = 0;
        gm_set_u8(R(31) + 472, R(0));
    }
    R(3) = R(31);
    BL(0x8026F968u, hle_fn_802756E0);
}

/* 0x8026F980: calls hle_fn_8022AA60, hle_fn_8022B150; a 32-byte frame */
static void nsnd_6f980(GM_CTX) {
    I2_FN(0x8026F980u);
    R(8) = R(3);
    NV_R(31, R(7));
    NV_R(30, R(6));
    NV_R(29, R(4));
    R(0) = gm_u8(R(3) + 472);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(5), 0x178u) >= 0) {
            if (CMPS(R(4), 0) != 0) {
                R(3) = R(29);
                R(4) = R(8) + 332;
                R(5) = 1;
                R(6) = 0;
                BL(0x8026F9E8u, hle_fn_8022AA60);
                R(0) = gm_u8(R(29) + 4);
                R(3) = GM_HA(VT_8034EF08);
                R(3) = VT_8034EF08;
                gm_set_u32(R(29) + 0, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                gm_set_u32(R(29) + 368, R(30));
                gm_set_u32(R(29) + 372, R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = R(30);
                    R(5) = 0;
                    BL(0x8026FA18u, hle_fn_8022B150);
                }
            }
            R(3) = R(29);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x8026FA40: calls hle_fn_8022A9F0, hle_fn_8022B150; virtual calls; a 32-byte frame */
static void nsnd_6fa40(GM_CTX) {
    I2_FN(0x8026FA40u);
    R(0) = gm_u8(R(3) + 472);
    NV_R(31, R(8));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, R(7));
    NV_R(29, R(4));
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(5), 0x178u) >= 0) {
            if (CMPS(R(4), 0) != 0) {
                R(3) = R(29);
                R(4) = R(6);
                R(5) = 1;
                BL(0x8026FAA0u, hle_fn_8022A9F0);
                R(0) = gm_u8(R(29) + 4);
                R(3) = GM_HA(VT_8034EF08);
                R(3) = VT_8034EF08;
                gm_set_u32(R(29) + 0, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                gm_set_u32(R(29) + 368, R(30));
                gm_set_u32(R(29) + 372, R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = R(30);
                    R(5) = 0;
                    BL(0x8026FAD0u, hle_fn_8022B150);
                }
            }
            R(0) = gm_u8(R(29) + 4);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(29);
            } else {
                R(12) = gm_u32(R(29) + 0);
                R(3) = R(29);
                R(4) = -1;
                R(12) = gm_u32(R(12) + 12);
                ctx->ctr = R(12);
                ctx->lr = 0x8026FAF4u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x8026FB20: calls hle_fn_8022AAD0, __dl__FPv; a 16-byte frame */
static void nsnd_6fb20(GM_CTX) {
    I2_FN(0x8026FB20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8026FB4Cu, hle_fn_8022AAD0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026FB5Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8026FB80: a leaf */
static void nsnd_6fb80(GM_CTX) {
    R(3) = 376;
}

/* 0x8026FB90: calls fn_801D8BD0, NANDWrite, fn_80275D70, fn_802756D0; a 128-byte frame */
static void nsnd_6fb90(GM_CTX) {
    I2_FN(0x8026FB90u);
    NV_R(29, R(3));
    R(0) = gm_u8(D_8042AD24);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 64;
        R(0) = 1;
        gm_set_u32(D_8042AD20, R(4));
        gm_set_u8(D_8042AD24, R(0));
    }
    R(0) = R(1) + 39;
    R(4) = 0;
    NV_R(31, R(0) & 0xFFFFFFE0u);
    R(5) = 0;
    R(3) = R(3) + 332;
    BL(0x8026FBE0u, fn_801D8BD0);
    if (CMPS(R(3), 0) == 0) {
        NV_R(30, gm_u32(D_8042AD20));
        R(4) = R(31);
        R(3) = R(29) + 332;
        R(5) = R(30);
        BL(0x8026FC04u, NANDWrite_801D89F0);
        if (CMPU(R(3), R(30)) == 0) {
            R(4) = R(31);
            R(3) = R(29) + 264;
            BL(0x8026FC20u, hle_fn_80275D70);
            R(3) = R(29);
            R(4) = R(29) + 264;
            BL(0x8026FC2Cu, hle_fn_802756D0);
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x8026FC50: calls fn_801D8BD0, NANDWrite, fn_80275ED0; a 32-byte frame */
static void nsnd_6fc50(GM_CTX) {
    I2_FN(0x8026FC50u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(3) + 292));
    NV_R(31, gm_u32(R(3) + 288));
    if (CMPU(R(5), R(30)) >= 0) {
        R(4) = R(31);
        R(5) = 0;
        R(3) = R(3) + 332;
        BL(0x8026FC9Cu, fn_801D8BD0);
        if (CMPS(R(3), R(31)) == 0) {
            R(4) = R(29);
            R(5) = R(30);
            R(3) = R(28) + 332;
            BL(0x8026FCBCu, NANDWrite_801D89F0);
            if (CMPU(R(3), R(30)) == 0) {
                R(4) = R(29);
                R(5) = R(30);
                R(3) = R(28) + 264;
                BL(0x8026FCDCu, hle_fn_80275ED0);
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

/* 0x8026FD00: calls fn_801D8BD0, NANDWrite, fn_80275E20; a 32-byte frame */
static void nsnd_6fd00(GM_CTX) {
    I2_FN(0x8026FD00u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(3) + 284));
    NV_R(31, gm_u32(R(3) + 280));
    if (CMPU(R(5), R(30)) >= 0) {
        R(4) = R(31);
        R(5) = 0;
        R(3) = R(3) + 332;
        BL(0x8026FD4Cu, fn_801D8BD0);
        if (CMPS(R(3), R(31)) == 0) {
            R(4) = R(29);
            R(5) = R(30);
            R(3) = R(28) + 332;
            BL(0x8026FD6Cu, NANDWrite_801D89F0);
            if (CMPU(R(3), R(30)) == 0) {
                R(4) = R(29);
                R(5) = R(30);
                R(3) = R(28) + 264;
                BL(0x8026FD8Cu, hle_fn_80275E20);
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

/* 0x8026FDB0: calls hle_fn_8022AEF0, DCStoreRange; a 32-byte frame */
static void nsnd_6fdb0(GM_CTX) {
    I2_FN(0x8026FDB0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(7) = gm_u32(R(3) + 24);
    R(6) = gm_u32(R(3) + 368);
    R(4) = gm_u32(R(3) + 372);
    R(0) = R(7) + R(5);
    R(4) = R(6) + R(4);
    if (CMPU(R(0), R(4)) > 0) {
        R(4) = R(4) - R(7);
        R(0) = R(4) + 31;
        NV_R(30, R(0) & 0xFFFFFFE0u);
    }
    R(4) = R(29);
    R(5) = R(30);
    BL(0x8026FE04u, hle_fn_8022AEF0);
    NV_R(31, R(3));
    R(3) = R(29);
    R(4) = R(30);
    BL(0x8026FE14u, hle_DCStoreRange);
    R(3) = R(31);
}

/* 0x8026FE40: calls hle_fn_8022B150 */
static void nsnd_6fe40(GM_CTX) {
    if (CMPS(R(5), 0) == 0) {
        R(0) = gm_u32(R(3) + 368);
        R(4) = R(4) + R(0);
    } else {
        if (CMPU(R(5), 0x1u) == 0) {
            R(0) = gm_u32(R(3) + 24);
            R(4) = R(4) + R(0);
        } else {
            if (CMPU(R(5), 0x2u) == 0) {
                R(5) = gm_u32(R(3) + 368);
                R(0) = gm_u32(R(3) + 372);
                R(0) = R(5) + R(0);
                R(4) = R(0) - R(4);
            } else {
                return;
            }
        }
    }
    R(5) = gm_u32(R(3) + 368);
    if (CMPS(R(4), R(5)) >= 0) {
        R(0) = gm_u32(R(3) + 372);
        R(0) = R(5) + R(0);
        if (CMPS(R(4), R(0)) > 0) {
            R(4) = R(0);
        }
    } else {
        R(4) = R(5);
    }
    R(5) = 0;
    hle_fn_8022B150(ctx, base);
}

/* 0x8026FEC0: a leaf */
static void nsnd_6fec0(GM_CTX) {
    R(3) = gm_u32(R(3) + 372);
}

/* 0x8026FED0: a leaf */
static void nsnd_6fed0(GM_CTX) {
    R(4) = gm_u32(R(3) + 368);
    R(0) = gm_u32(R(3) + 24);
    R(3) = R(0) - R(4);
}

/* 0x8026FEE0: a leaf */
static void nsnd_6fee0(GM_CTX) {
    R(3) = 0;
}

/* 0x8026FEF0: a leaf */
static void nsnd_6fef0(GM_CTX) {
    R(3) = 0;
}

/* 0x8026FF00: a leaf */
static void nsnd_6ff00(GM_CTX) {
    R(4) = GM_HA(VT_8034EF88);
    R(0) = 0;
    R(4) = VT_8034EF88;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 28, R(0));
}

/* 0x8026FF30: calls fn_8027B5F0, OSLockMutex, fn_80268C60, fn_80268D90, fn_80268EC0, OSUnlockMutex,
 * __dl__FPv; a 32-byte frame */
static void nsnd_6ff30(GM_CTX) {
    I2_FN(0x8026FF30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034EF88);
        R(4) = VT_8034EF88;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x8026FF68u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8026FF70u, OSLockMutex_801B2E60);
        NV_R(31, gm_u32(R(29) + 12));
        BL(0x8026FF78u, hle_fn_80268C60);
        R(0) = gm_u32(R(29) + 20);
        R(4) = R(31);
        R(6) = 0;
        R(5) = R(0) - R(31);
        BL(0x8026FF8Cu, hle_fn_80268D90);
        NV_R(31, gm_u32(R(29) + 12));
        BL(0x8026FF94u, hle_fn_80268C60);
        R(0) = gm_u32(R(29) + 20);
        R(4) = R(31);
        R(6) = 0;
        R(5) = R(0) - R(31);
        BL(0x8026FFA8u, hle_fn_80268EC0);
        R(0) = gm_u32(R(29) + 12);
        gm_set_u32(R(29) + 20, R(0));
        BL(0x8026FFB4u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8026FFBCu, OSUnlockMutex_801B2F40);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        R(0) = 0;
        gm_set_u32(R(29) + 20, R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x8026FFD4u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x80270000: a leaf */
static void nsnd_70000(GM_CTX) {
    R(0) = R(4) + 31;
    R(4) = R(5) + R(4);
    R(0) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(0), R(4)) <= 0) {
        gm_set_u32(R(3) + 12, R(0));
        gm_set_u32(R(3) + 16, R(4));
        gm_set_u32(R(3) + 20, R(0));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80270030: a leaf */
static void nsnd_70030(GM_CTX) {
    R(5) = gm_u32(R(3) + 20);
    R(0) = gm_u32(R(3) + 16);
    R(4) = R(4) + R(5);
    if (CMPU(R(4), R(0)) <= 0) {
        R(0) = R(4) + 31;
        R(0) = R(0) & 0xFFFFFFE0u;
        gm_set_u32(R(3) + 20, R(0));
        R(3) = R(5);
    } else {
        R(3) = 0;
    }
}

/* 0x80270060: calls fn_8027B5F0, OSLockMutex, fn_80268C60, fn_80268D90, fn_80268EC0, OSUnlockMutex;
 * a 16-byte frame */
static void nsnd_70060(GM_CTX) {
    I2_FN(0x80270060u);
    NV_R(30, R(3));
    BL(0x8027007Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80270084u, OSLockMutex_801B2E60);
    NV_R(31, gm_u32(R(30) + 12));
    BL(0x8027008Cu, hle_fn_80268C60);
    R(0) = gm_u32(R(30) + 20);
    R(4) = R(31);
    R(6) = 0;
    R(5) = R(0) - R(31);
    BL(0x802700A0u, hle_fn_80268D90);
    NV_R(31, gm_u32(R(30) + 12));
    BL(0x802700A8u, hle_fn_80268C60);
    R(0) = gm_u32(R(30) + 20);
    R(4) = R(31);
    R(6) = 0;
    R(5) = R(0) - R(31);
    BL(0x802700BCu, hle_fn_80268EC0);
    R(0) = gm_u32(R(30) + 12);
    gm_set_u32(R(30) + 20, R(0));
    BL(0x802700C8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802700D0u, OSUnlockMutex_801B2F40);
}

/* 0x802700F0: a leaf */
static void nsnd_700f0(GM_CTX) {
    R(4) = gm_u32(R(3) + 20);
    R(0) = gm_u32(R(3) + 16);
    R(3) = R(0) - R(4);
}

/* 0x80270100: a leaf */
static void nsnd_70100(GM_CTX) {
    gm_set_u32(R(3) + 4, R(4));
}

/* 0x80270110: a leaf */
static void nsnd_70110(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x802701A0: calls OSDisableInterrupts, fn_801AB640, OSRestoreInterrupts; virtual calls; a 32-byte
 * frame */
static void nsnd_701a0(GM_CTX) {
    I2_FN(0x802701A0u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x802701C8u, OSDisableInterrupts_801B1140);
    NV_R(30, 0);
    gm_set_u8(R(28) + 1, R(30));
    NV_R(31, R(3));
    R(3) = R(28) + 64;
    gm_set_u8(R(28) + 2, R(30));
    BL(0x802701E0u, hle_fn_801AB640);
    gm_set_u8(R(28) + 6, R(30));
    R(3) = R(28) + 112;
    BL(0x802701ECu, hle_fn_801AB640);
    R(12) = gm_u32(R(28) + 56);
    R(0) = 1;
    gm_set_u8(R(28) + 7, R(30));
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    gm_set_u8(R(28) + 6, R(30));
    gm_set_u8(R(28) + 1, R(30));
    gm_set_u8(R(28) + 2, R(0));
    gm_set_u8(R(28) + 7, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(28) + 52);
        R(4) = 0;
        ctx->ctr = R(12);
        ctx->lr = 0x80270220u; ppc_call_indirect(ctx, base, ctx->ctr);
        gm_set_u8(R(28) + 4, R(30));
    }
    R(0) = 1;
    gm_set_u32(R(28) + 12, R(0));
    R(3) = R(31);
    gm_set_u32(R(28) + 56, R(29));
    gm_set_u8(R(28) + 0, R(0));
    BL(0x8027023Cu, hle_OSRestoreInterrupts);
    R(3) = 1;
}

/* 0x80270260: calls OSDisableInterrupts, fn_801AB640, OSRestoreInterrupts; virtual calls; a 32-byte
 * frame */
static void nsnd_70260(GM_CTX) {
    I2_FN(0x80270260u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80270288u, OSDisableInterrupts_801B1140);
    NV_R(30, 0);
    gm_set_u8(R(28) + 1, R(30));
    NV_R(31, R(3));
    R(3) = R(28) + 64;
    gm_set_u8(R(28) + 2, R(30));
    BL(0x802702A0u, hle_fn_801AB640);
    gm_set_u8(R(28) + 6, R(30));
    R(3) = R(28) + 112;
    BL(0x802702ACu, hle_fn_801AB640);
    R(12) = gm_u32(R(28) + 56);
    gm_set_u8(R(28) + 7, R(30));
    if (CMPS(R(12), 0) != 0) {
        R(3) = gm_u32(R(28) + 52);
        R(4) = 0;
        ctx->ctr = R(12);
        ctx->lr = 0x802702CCu; ppc_call_indirect(ctx, base, ctx->ctr);
        gm_set_u8(R(28) + 4, R(30));
    }
    R(3) = 3;
    R(0) = 0;
    gm_set_u32(R(28) + 12, R(3));
    R(3) = R(31);
    gm_set_u32(R(28) + 56, R(29));
    gm_set_u8(R(28) + 0, R(0));
    BL(0x802702ECu, hle_OSRestoreInterrupts);
}

/* 0x80270310: a leaf */
static void nsnd_70310(GM_CTX) {
    R(0) = gm_u8(R(3) + 0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u8(R(3) + 2);
    }
}

/* 0x80270410: calls OSDisableInterrupts, WPADCanSendStreamData, OSRestoreInterrupts,
 * WENCGetEncodeData, fn_801E3680, fn_801AB640, OSSetAlarm, OSGetTime; a 64-byte frame */
static void nsnd_70410(GM_CTX) {
    I2_FN(0x80270410u);
    R(0) = gm_u32(R(3) + 8);
    NV_R(29, R(3));
    NV_R(25, R(4));
    if (CMPS(R(0), 4) == 0) {
        R(0) = gm_u8(R(3) + 2);
        NV_R(30, 1);
        if (CMPS(R(0), 0) == 0) {
            R(5) = 1;
        } else {
            R(0) = 2;
            R(6) = R(25);
            R(5) = 1;
            R(4) = 0;
            ctx->ctr = R(0);
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(6) + 0);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u32(R(6) + 4);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = gm_u32(R(6) + 8);
                        if (CMPS(R(0), 0) == 0) {
                            R(0) = gm_u32(R(6) + 12);
                            if (CMPS(R(0), 0) == 0) {
                                R(0) = gm_u32(R(6) + 16);
                                if (CMPS(R(0), 0) == 0) {
                                    R(0) = gm_u32(R(6) + 20);
                                    if (CMPS(R(0), 0) == 0) {
                                        R(0) = gm_u32(R(6) + 24);
                                        if (CMPS(R(0), 0) == 0) {
                                            R(0) = gm_u32(R(6) + 28);
                                            if (CMPS(R(0), 0) == 0) {
                                                R(0) = gm_u32(R(6) + 32);
                                                if (CMPS(R(0), 0) == 0) {
                                                    R(0) = gm_u32(R(6) + 36);
                                                    if (CMPS(R(0), 0) == 0) {
                                                        R(6) = R(6) + 40;
                                                        R(4) = R(4) + 9;
                                                        ctx->ctr--;
                                                        if (ctx->ctr != 0) {
                                                            GM_LOOP();
                                                        } else {
                                                            break;
                                                        }
                                                    } else {
                                                        R(5) = 0;
                                                        break;
                                                    }
                                                } else {
                                                    R(5) = 0;
                                                    break;
                                                }
                                            } else {
                                                R(5) = 0;
                                                break;
                                            }
                                        } else {
                                            R(5) = 0;
                                            break;
                                        }
                                    } else {
                                        R(5) = 0;
                                        break;
                                    }
                                } else {
                                    R(5) = 0;
                                    break;
                                }
                            } else {
                                R(5) = 0;
                                break;
                            }
                        } else {
                            R(5) = 0;
                            break;
                        }
                    } else {
                        R(5) = 0;
                        break;
                    }
                } else {
                    R(5) = 0;
                    break;
                }
            }
        }
        if (CMPS(R(5), 0) != 0) {
            NV_R(30, 0);
        }
        R(0) = gm_u8(R(3) + 1);
        NV_R(26, 0);
        if (CMPS(R(0), 0) == 0) {
            if (CMPS(R(30), 0) != 0) {
                NV_R(26, 1);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        NV_R(31, 0);
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(30), 0) == 0) {
                NV_R(31, 1);
            }
        }
        if (CMPS(R(30), 0) != 0) {
            BL(0x80270588u, OSDisableInterrupts_801B1140);
            NV_R(28, R(3));
            R(3) = gm_u32(R(29) + 52);
            BL(0x80270594u, WPADCanSendStreamData_801E35F0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(29) + 3);
                NV_R(27, 0);
                R(5) = R(25);
                R(3) = R(29) + 20;
                R(0) = cntlzw(R(0));
                gm_set_u8(R(29) + 3, R(27));
                R(4) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(7) = R(1) + 8;
                R(6) = 40;
                BL(0x802705D0u, WENCGetEncodeData_80227EF0);
                R(3) = gm_u32(R(29) + 52);
                R(4) = R(1) + 8;
                R(5) = 20;
                BL(0x802705E0u, fn_801E3680);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(28);
                    BL(0x80270638u, hle_OSRestoreInterrupts);
                } else {
                    NV_R(30, 1);
                    gm_set_u32(R(29) + 16, R(30));
                    R(3) = R(29) + 64;
                    gm_set_u32(R(29) + 8, R(27));
                    gm_set_u8(R(29) + 1, R(27));
                    gm_set_u8(R(29) + 2, R(27));
                    BL(0x80270604u, hle_fn_801AB640);
                    gm_set_u8(R(29) + 6, R(27));
                    R(3) = R(29) + 112;
                    BL(0x80270610u, hle_fn_801AB640);
                    gm_set_u8(R(29) + 7, R(27));
                    R(3) = R(28);
                    gm_set_u8(R(29) + 6, R(27));
                    gm_set_u8(R(29) + 1, R(27));
                    gm_set_u8(R(29) + 2, R(30));
                    gm_set_u8(R(29) + 7, R(27));
                    BL(0x8027062Cu, hle_OSRestoreInterrupts);
                    R(11) = R(1) + 64;
                    return;
                }
            } else {
                R(3) = R(28);
                BL(0x802705A4u, hle_OSRestoreInterrupts);
                R(11) = R(1) + 64;
                return;
            }
        }
        if (CMPS(R(26), 0) != 0) {
            BL(0x80270644u, OSDisableInterrupts_801B1140);
            R(0) = gm_u8(R(29) + 6);
            NV_R(28, R(3));
            if (CMPS(R(0), 0) == 0) {
                R(3) = GM_HA(D_800000F8);
                R(7) = GM_HA(FN_80270A10);
                R(0) = gm_u32(D_800000F8);
                R(4) = 480;
                R(5) = 0;
                R(3) = R(29) + 64;
                R(6) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                R(7) = FN_80270A10;
                R(0) = ((uint64_t)R(6) * R(4)) >> 32;
                R(4) = (int32_t)R(5) * (int32_t)R(4);
                R(6) = (int32_t)R(6) * 480;
                R(5) = R(0) + R(4);
                BL(0x80270688u, OSSetAlarm_801AB540);
                BL(0x8027068Cu, hle_OSGetTime);
                R(0) = 1;
                gm_set_u32(R(29) + 164, R(4));
                gm_set_u32(R(29) + 160, R(3));
                gm_set_u8(R(29) + 6, R(0));
            }
            R(3) = R(29) + 112;
            BL(0x802706A4u, hle_fn_801AB640);
            R(0) = 0;
            gm_set_u8(R(29) + 7, R(0));
            R(3) = R(28);
            BL(0x802706B4u, hle_OSRestoreInterrupts);
        }
        if (CMPS(R(31), 0) != 0) {
            BL(0x802706C0u, OSDisableInterrupts_801B1140);
            R(0) = 1;
            gm_set_u8(R(29) + 7, R(0));
            NV_R(28, R(3));
            R(3) = R(29) + 112;
            BL(0x802706D4u, hle_fn_801AB640);
            R(3) = GM_HA(D_800000F8);
            R(7) = GM_HA(FN_80270A60);
            R(0) = gm_u32(D_800000F8);
            R(3) = R(29) + 112;
            R(7) = FN_80270A60;
            R(5) = 0;
            R(6) = rotl32(R(0), 30) & 0x3FFFFFFFu;
            BL(0x802706F4u, OSSetAlarm_801AB540);
            R(3) = R(28);
            BL(0x802706FCu, hle_OSRestoreInterrupts);
        }
        gm_set_u8(R(29) + 1, R(30));
    }
    R(11) = R(1) + 64;
}

/* 0x80270A10: calls OSDisableInterrupts, fn_801ABA80, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_70a10(GM_CTX) {
    I2_FN(0x80270A10u);
    NV_R(30, R(3));
    BL(0x80270A2Cu, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80270A38u, hle_fn_801ABA80);
    R(3) = R(31);
    BL(0x80270A40u, hle_OSRestoreInterrupts);
}

/* 0x80270A60: calls OSDisableInterrupts, fn_801ABA80, fn_801AB640, OSRestoreInterrupts; a 16-byte
 * frame */
static void nsnd_70a60(GM_CTX) {
    I2_FN(0x80270A60u);
    NV_R(30, R(3));
    BL(0x80270A7Cu, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80270A88u, hle_fn_801ABA80);
    R(0) = gm_u8(R(3) + 7);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 64;
        BL(0x80270AA0u, hle_fn_801AB640);
        R(0) = 0;
        gm_set_u8(R(30) + 6, R(0));
    }
    R(0) = 0;
    gm_set_u8(R(30) + 7, R(0));
    R(3) = R(31);
    BL(0x80270AB8u, hle_OSRestoreInterrupts);
}

/* 0x80270B80: calls OSCreateAlarm, OSGetTime, OSSetPeriodicAlarm; a 16-byte frame */
static void nsnd_70b80(GM_CTX) {
    I2_FN(0x80270B80u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 8;
        BL(0x80270BA8u, hle_OSCreateAlarm);
        BL(0x80270BACu, hle_OSGetTime);
        R(6) = GM_HA(D_800000F8);
        R(5) = GM_HA(D_431BDE83);
        R(0) = gm_u32(D_800000F8);
        R(6) = GM_HA(D_10624DD3);
        R(10) = D_10624DD3;
        R(9) = GM_HA(FN_80270C20);
        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
        R(5) = D_431BDE83;
        R(8) = ((uint64_t)R(5) * R(0)) >> 32;
        R(7) = 0x660000u;
        R(6) = R(4);
        R(0) = R(7) - 18005;
        R(5) = R(3);
        R(3) = R(31) + 8;
        R(4) = rotl32(R(8), 17) & 0x1FFFFu;
        R(9) = FN_80270C20;
        R(0) = (int32_t)R(4) * (int32_t)R(0);
        R(7) = 0;
        R(0) = ((uint64_t)R(10) * R(0)) >> 32;
        R(8) = rotl32(R(0), 23) & 0x7FFFFFu;
        BL(0x80270C00u, OSSetPeriodicAlarm_801AB5B0);
        R(0) = 1;
        gm_set_u8(R(31) + 0, R(0));
    }
}

/* 0x80270DA0: calls strlen, strncmp; a 48-byte frame */
static void nsnd_70da0(GM_CTX) {
    I2_FN(0x80270DA0u);
    R(3) = gm_u32(R(3) + 0);
    NV_R(24, R(4));
    NV_R(25, R(5));
    R(0) = gm_u32(R(3) + 24);
    NV_R(28, R(0) + R(3));
    CR0(ctx, R(28));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(24);
        BL(0x80270DDCu, strlen_802DC69C);
        NV_R(30, gm_u32(R(28) + 8));
        NV_R(27, R(3));
        NV_R(29, R(28));
        NV_R(26, 0);
        for (;;) {
            if (CMPU(R(26), R(30)) < 0) {
                GM_LOOP();
                R(0) = gm_u32(R(29) + 12);
                NV_R(31, R(28) + R(0));
                R(0) = gm_u32(R(31) + 12);
                if (CMPU(R(27), R(0)) == 0) {
                    R(3) = R(24);
                    R(5) = R(27);
                    R(4) = R(31) + 16;
                    BL(0x80270E14u, hle_strncmp);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u32(R(31) + 8);
                        R(3) = 1;
                        gm_set_u32(R(25) + 0, R(0));
                        R(11) = R(1) + 48;
                        return;
                    }
                }
                NV_R(29, R(29) + 4);
                NV_R(26, R(26) + 1);
            } else {
                R(3) = 0;
                R(11) = R(1) + 48;
                return;
            }
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 48;
}

/* 0x80271000: calls fn_8027B5F0, OSLockMutex, fn_8027BA90, fn_80268C60, fn_80268D80, OSUnlockMutex,
 * fn_80273100, __dl__FPv; virtual calls; a 32-byte frame */
static void nsnd_71000(GM_CTX) {
    I2_FN(0x80271000u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(5) = GM_HA(VT_8034EF98);
        R(5) = VT_8034EF98;
        gm_set_u32(R(3) + 0, R(5));
        R(4) = R(5) + 36;
        R(0) = R(5) + 56;
        gm_set_u32(R(3) + 188, R(4));
        gm_set_u32(R(3) + 200, R(0));
        BL(0x80271044u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027104Cu, OSLockMutex_801B2E60);
        BL(0x80271050u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80271058u, OSLockMutex_801B2E60);
        R(0) = gm_u8(R(27) + 205);
        if (CMPS(R(0), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            NV_R(30, R(27));
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, R(27) + 192);
            }
            BL(0x80271078u, hle_fn_8027B5F0);
            R(4) = R(30);
            BL(0x80271080u, hle_fn_8027BA90);
            R(0) = 0;
            gm_set_u8(R(27) + 205, R(0));
        }
        R(0) = gm_u8(R(27) + 204);
        if (CMPS(R(0), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            NV_R(30, R(27));
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, R(27) + 180);
            }
            BL(0x802710A8u, hle_fn_80268C60);
            R(4) = R(30);
            BL(0x802710B0u, hle_fn_80268D80);
            R(0) = 0;
            gm_set_u8(R(27) + 204, R(0));
        }
        NV_R(30, 0);
        NV_R(29, 0);
        NV_R(31, 0);
        for (;;) {
            BL(0x802710C8u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x802710D0u, OSLockMutex_801B2E60);
            if (CMPS(R(30), 15) <= 0) {
                R(3) = R(27) + R(29);
                R(3) = gm_u32(R(3) + 256);
            } else {
                R(3) = 0;
            }
            if (CMPS(R(3), 0) != 0) {
                BL(0x80271104u, hle_fn_80273100);
                R(3) = gm_u32(R(27) + 244);
                R(4) = R(27) + R(29);
                R(4) = gm_u32(R(4) + 256);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                ctx->lr = 0x80271120u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(3) = R(27) + R(29);
                gm_set_u32(R(3) + 256, R(31));
                BL(0x8027112Cu, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80271134u, OSUnlockMutex_801B2F40);
            } else {
                BL(0x802710F4u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x802710FCu, OSUnlockMutex_801B2F40);
            }
            NV_R(30, R(30) + 1);
            NV_R(29, R(29) + 4);
            if (CMPS(R(30), 16) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        BL(0x80271148u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80271150u, OSUnlockMutex_801B2F40);
        BL(0x80271154u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027115Cu, OSUnlockMutex_801B2F40);
        if (CMPS(R(28), 0) > 0) {
            R(3) = R(27);
            BL(0x8027116Cu, hle___dl__FPv);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(27);
    BL(0x80271178u, __restore_gpr_entry_802DCDC0);
}

/* 0x802712B0: calls fn_8027B5F0, OSLockMutex, fn_8027BA90, fn_80268C60, fn_80268D80, OSUnlockMutex,
 * fn_80273100, fn_80271190, OSDisableInterrupts, OSRestoreInterrupts, fn_80272D80, fn_80268D50;
 * virtual calls; a 48-byte frame */
static void nsnd_712b0(GM_CTX) {
    I2_FN(0x802712B0u);
    NV_R(29, R(3));
    NV_R(30, R(4));
    NV_R(31, R(5));
    NV_R(24, R(6));
    NV_R(25, R(7));
    BL(0x802712DCu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802712E4u, OSLockMutex_801B2E60);
    BL(0x802712E8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802712F0u, OSLockMutex_801B2E60);
    BL(0x802712F4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802712FCu, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(29) + 205);
    if (CMPS(R(0), 0) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        NV_R(27, R(29));
        if (!CR_BIT(ctx, 2)) {
            NV_R(27, R(29) + 192);
        }
        BL(0x8027131Cu, hle_fn_8027B5F0);
        R(4) = R(27);
        BL(0x80271324u, hle_fn_8027BA90);
        R(0) = 0;
        gm_set_u8(R(29) + 205, R(0));
    }
    R(0) = gm_u8(R(29) + 204);
    if (CMPS(R(0), 0) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        NV_R(27, R(29));
        if (!CR_BIT(ctx, 2)) {
            NV_R(27, R(29) + 180);
        }
        BL(0x8027134Cu, hle_fn_80268C60);
        R(4) = R(27);
        BL(0x80271354u, hle_fn_80268D80);
        R(0) = 0;
        gm_set_u8(R(29) + 204, R(0));
    }
    NV_R(26, R(29));
    NV_R(27, 0);
    NV_R(28, 0);
    for (;;) {
        BL(0x8027136Cu, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80271374u, OSLockMutex_801B2E60);
        if (CMPS(R(27), 15) <= 0) {
            R(3) = gm_u32(R(26) + 256);
        } else {
            R(3) = 0;
        }
        if (CMPS(R(3), 0) != 0) {
            BL(0x802713A4u, hle_fn_80273100);
            R(3) = gm_u32(R(29) + 244);
            R(4) = gm_u32(R(26) + 256);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x802713BCu; ppc_call_indirect(ctx, base, ctx->ctr);
            gm_set_u32(R(26) + 256, R(28));
            BL(0x802713C4u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x802713CCu, OSUnlockMutex_801B2F40);
        } else {
            BL(0x80271394u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x8027139Cu, OSUnlockMutex_801B2F40);
        }
        NV_R(27, R(27) + 1);
        NV_R(26, R(26) + 4);
        if (CMPS(R(27), 16) < 0) {
            GM_LOOP();
        } else {
            break;
        }
    }
    BL(0x802713E0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802713E8u, OSUnlockMutex_801B2F40);
    BL(0x802713ECu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802713F4u, OSUnlockMutex_801B2F40);
    R(3) = R(29);
    R(4) = R(24);
    R(5) = R(25);
    BL(0x80271404u, hle_fn_80271190);
    BL(0x80271408u, OSDisableInterrupts_801B1140);
    NV_R(28, R(3));
    R(3) = R(31);
    NV_R(26, 0);
    for (;;) {
        if (CMPS(R(3), 0) != 0) {
            GM_LOOP();
            R(0) = R(3) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(26, R(26) + 1);
            }
            R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
        } else {
            break;
        }
    }
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80271444u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(26), R(3)) <= 0) {
        NV_R(27, R(29));
        NV_R(26, 0);
        for (;;) {
            if (CMPS(R(31), 0) != 0) {
                GM_LOOP();
                R(0) = R(31) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + 0);
                    R(3) = R(30);
                    R(4) = R(29);
                    R(12) = gm_u32(R(12) + 12);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80271494u; ppc_call_indirect(ctx, base, ctx->ctr);
                    NV_R(25, R(3));
                    BL(0x8027149Cu, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x802714A4u, OSLockMutex_801B2E60);
                    if (CMPS(R(26), 15) <= 0) {
                        gm_set_u32(R(27) + 256, R(25));
                        R(3) = R(25);
                        R(4) = R(26);
                        BL(0x802714CCu, hle_fn_80272D80);
                        BL(0x802714D0u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x802714D8u, OSUnlockMutex_801B2F40);
                    } else {
                        BL(0x802714B0u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x802714B8u, OSUnlockMutex_801B2F40);
                    }
                }
                NV_R(31, rotl32(R(31), 31) & 0x7FFFFFFFu);
                NV_R(27, R(27) + 4);
                NV_R(26, R(26) + 1);
            } else {
                break;
            }
        }
        R(3) = R(28);
        BL(0x802714F4u, hle_OSRestoreInterrupts);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        NV_R(27, R(29));
        if (!CR_BIT(ctx, 2)) {
            NV_R(27, R(29) + 180);
        }
        BL(0x80271508u, hle_fn_80268C60);
        R(4) = R(27);
        BL(0x80271510u, hle_fn_80268D50);
        R(0) = 1;
        gm_set_u32(R(29) + 244, R(30));
        gm_set_u8(R(29) + 204, R(0));
        BL(0x80271520u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80271528u, OSUnlockMutex_801B2F40);
        R(3) = 0;
    } else {
        R(3) = R(28);
        BL(0x80271454u, hle_OSRestoreInterrupts);
        BL(0x80271458u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80271460u, OSUnlockMutex_801B2F40);
        R(3) = 1;
    }
    R(11) = R(1) + 48;
}

/* 0x80271550: calls fn_8027B5F0, OSLockMutex, fn_802730D0, fn_802730E0, OSUnlockMutex; a 32-byte
 * frame */
static void nsnd_71550(GM_CTX) {
    I2_FN(0x80271550u);
    NV_R(31, R(3));
    NV_R(30, R(5));
    NV_R(29, R(4));
    BL(0x80271578u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271580u, OSLockMutex_801B2E60);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(31, gm_u32(R(31) + 256));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x8027159Cu, hle_fn_802730D0);
        R(3) = R(31);
        BL(0x802715A4u, hle_fn_802730E0);
    }
    BL(0x802715A8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802715B0u, OSUnlockMutex_801B2F40);
}

/* 0x802715D0: calls fn_8027B5F0, OSLockMutex, fn_8027BA20, OSUnlockMutex; a 16-byte frame */
static void nsnd_715d0(GM_CTX) {
    I2_FN(0x802715D0u);
    NV_R(30, R(3));
    BL(0x802715ECu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802715F4u, OSLockMutex_801B2E60);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    NV_R(31, R(30));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(30) + 192);
    }
    BL(0x80271608u, hle_fn_8027B5F0);
    R(4) = R(31);
    BL(0x80271610u, hle_fn_8027BA20);
    R(0) = 1;
    gm_set_u8(R(30) + 205, R(0));
    BL(0x8027161Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271624u, OSUnlockMutex_801B2F40);
    R(3) = 1;
}

/* 0x80271640: calls fn_8027B5F0, OSLockMutex, fn_8027BA90, fn_80268C60, fn_80268D80, OSUnlockMutex,
 * fn_80273100; virtual calls; a 32-byte frame */
static void nsnd_71640(GM_CTX) {
    I2_FN(0x80271640u);
    NV_R(28, R(3));
    BL(0x80271664u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027166Cu, OSLockMutex_801B2E60);
    BL(0x80271670u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271678u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(28) + 205);
    if (CMPS(R(0), 0) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        NV_R(30, R(28));
        if (!CR_BIT(ctx, 2)) {
            NV_R(30, R(28) + 192);
        }
        BL(0x80271698u, hle_fn_8027B5F0);
        R(4) = R(30);
        BL(0x802716A0u, hle_fn_8027BA90);
        R(0) = 0;
        gm_set_u8(R(28) + 205, R(0));
    }
    R(0) = gm_u8(R(28) + 204);
    if (CMPS(R(0), 0) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        NV_R(30, R(28));
        if (!CR_BIT(ctx, 2)) {
            NV_R(30, R(28) + 180);
        }
        BL(0x802716C8u, hle_fn_80268C60);
        R(4) = R(30);
        BL(0x802716D0u, hle_fn_80268D80);
        R(0) = 0;
        gm_set_u8(R(28) + 204, R(0));
    }
    NV_R(29, R(28));
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        BL(0x802716E8u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x802716F0u, OSLockMutex_801B2E60);
        if (CMPS(R(30), 15) <= 0) {
            R(3) = gm_u32(R(29) + 256);
        } else {
            R(3) = 0;
        }
        if (CMPS(R(3), 0) != 0) {
            BL(0x80271720u, hle_fn_80273100);
            R(3) = gm_u32(R(28) + 244);
            R(4) = gm_u32(R(29) + 256);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x80271738u; ppc_call_indirect(ctx, base, ctx->ctr);
            gm_set_u32(R(29) + 256, R(31));
            BL(0x80271740u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80271748u, OSUnlockMutex_801B2F40);
        } else {
            BL(0x80271710u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80271718u, OSUnlockMutex_801B2F40);
        }
        NV_R(30, R(30) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(30), 16) < 0) {
            GM_LOOP();
        } else {
            break;
        }
    }
    BL(0x8027175Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271764u, OSUnlockMutex_801B2F40);
    BL(0x80271768u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271770u, OSUnlockMutex_801B2F40);
}

/* 0x80271790: calls fn_8027B5F0, OSLockMutex, fn_802734C0, OSUnlockMutex; a 32-byte frame */
static void nsnd_71790(GM_CTX) {
    I2_FN(0x80271790u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x802717B8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802717C0u, OSLockMutex_801B2E60);
    gm_set_u8(R(28) + 206, R(29));
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(28) + R(31);
        R(3) = gm_u32(R(3) + 256);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(29);
            BL(0x802717E4u, hle_fn_802734C0);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 16) < 0) {
            GM_LOOP();
        } else {
            break;
        }
    }
    BL(0x802717F8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271800u, OSUnlockMutex_801B2F40);
}

/* 0x80271820: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex; a 32-byte frame */
static void nsnd_71820(GM_CTX) {
    I2_FN(0x80271820u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80271848u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271850u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(29) + 204);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(30), 0) == 0) {
            R(0) = gm_u32(R(29) + 220);
            R(0) = R(0) + R(31);
            gm_set_u32(R(29) + 220, R(0));
        } else {
            if (CMPS(R(30), 1) == 0) {
                R(3) = R(31) ^ 0x80000000u;
                R(0) = 0x43300000u;
                gm_set_u32(R(1) + 12, R(3));
                { uint32_t ea_ = D_I2F_SIGNED_E9F8; ctx->f[2].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 8, R(0));
                LFS(0, R(29) + 224);
                { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) + F(1));
                STFS(R(29) + 224, 0);
            }
        }
        BL(0x802718BCu, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x802718C4u, OSUnlockMutex_801B2F40);
    } else {
        BL(0x80271860u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80271868u, OSUnlockMutex_801B2F40);
    }
}

/* 0x80271910: calls fn_80273DB0; virtual calls; a 48-byte frame */
static void nsnd_71910(GM_CTX) {
    I2_FN(0x80271910u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 248);
    if (CMPS(R(0), 0) != 0) {
        R(5) = GM_HA(D_803FCC68);
        R(0) = R(3) + 320;
        R(5) = D_803FCC68;
        gm_set_u32(R(1) + 8, R(0));
        R(3) = R(31);
        R(4) = 0;
        gm_set_u32(R(1) + 12, R(5));
        BL(0x80271960u, hle_fn_80273DB0);
        gm_set_u32(R(1) + 16, R(3));
        R(3) = R(30);
        R(4) = R(1) + 8;
        R(0) = gm_u8(R(31) + 36);
        gm_set_u8(R(1) + 20, R(0));
        R(12) = gm_u32(R(29) + 248);
        R(5) = gm_u32(R(29) + 252);
        ctx->ctr = R(12);
        ctx->lr = 0x80271984u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u8(R(1) + 20);
        gm_set_u8(R(31) + 36, R(0));
    }
}

/* 0x802719D0: calls fn_8027B5F0, OSLockMutex, fn_8027BA90, fn_80268C60, fn_80268D80, OSUnlockMutex,
 * fn_80273100; virtual calls; a 32-byte frame */
static void nsnd_719d0(GM_CTX) {
    I2_FN(0x802719D0u);
    NV_R(31, R(3));
    NV_R(29, R(4));
    NV_R(28, R(5));
    BL(0x802719FCu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271A04u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(31) + 204);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 16;
        R(3) = 0;
        ctx->ctr = R(0);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(4) = R(31) + R(3);
            R(4) = gm_u32(R(4) + 256);
            if (CMPS(R(4), 0) != 0) {
                R(0) = gm_u32(R(4) + 28);
                if (CMPU(R(29), R(0)) <= 0) {
                    if (CMPU(R(0), R(28)) <= 0) {
                        BL(0x80271A48u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80271A50u, OSLockMutex_801B2E60);
                        BL(0x80271A54u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80271A5Cu, OSLockMutex_801B2E60);
                        R(0) = gm_u8(R(31) + 205);
                        if (CMPS(R(0), 0) != 0) {
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            NV_R(29, R(31));
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(29, R(31) + 192);
                            }
                            BL(0x80271A7Cu, hle_fn_8027B5F0);
                            R(4) = R(29);
                            BL(0x80271A84u, hle_fn_8027BA90);
                            R(0) = 0;
                            gm_set_u8(R(31) + 205, R(0));
                        }
                        R(0) = gm_u8(R(31) + 204);
                        if (CMPS(R(0), 0) != 0) {
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            NV_R(29, R(31));
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(29, R(31) + 180);
                            }
                            BL(0x80271AACu, hle_fn_80268C60);
                            R(4) = R(29);
                            BL(0x80271AB4u, hle_fn_80268D80);
                            R(0) = 0;
                            gm_set_u8(R(31) + 204, R(0));
                        }
                        NV_R(28, R(31));
                        NV_R(29, 0);
                        NV_R(30, 0);
                        for (;;) {
                            BL(0x80271ACCu, hle_fn_8027B5F0);
                            R(3) = R(3) + 852;
                            BL(0x80271AD4u, OSLockMutex_801B2E60);
                            if (CMPS(R(29), 15) <= 0) {
                                R(3) = gm_u32(R(28) + 256);
                            } else {
                                R(3) = 0;
                            }
                            if (CMPS(R(3), 0) != 0) {
                                BL(0x80271B04u, hle_fn_80273100);
                                R(3) = gm_u32(R(31) + 244);
                                R(4) = gm_u32(R(28) + 256);
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 16);
                                ctx->ctr = R(12);
                                ctx->lr = 0x80271B1Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                                gm_set_u32(R(28) + 256, R(30));
                                BL(0x80271B24u, hle_fn_8027B5F0);
                                R(3) = R(3) + 852;
                                BL(0x80271B2Cu, OSUnlockMutex_801B2F40);
                            } else {
                                BL(0x80271AF4u, hle_fn_8027B5F0);
                                R(3) = R(3) + 852;
                                BL(0x80271AFCu, OSUnlockMutex_801B2F40);
                            }
                            NV_R(29, R(29) + 1);
                            NV_R(28, R(28) + 4);
                            if (CMPS(R(29), 16) < 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        }
                        BL(0x80271B40u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80271B48u, OSUnlockMutex_801B2F40);
                        BL(0x80271B4Cu, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80271B54u, OSUnlockMutex_801B2F40);
                        break;
                    }
                }
            }
            R(3) = R(3) + 4;
            ctx->ctr--;
            if (ctx->ctr != 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
    }
    BL(0x80271B64u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271B6Cu, OSUnlockMutex_801B2F40);
}

/* 0x80271BB0: calls fn_8027B5F0, OSLockMutex, fn_802731D0, fn_802732A0, OSUnlockMutex, fn_80273100;
 * virtual calls; a 48-byte frame */
static void nsnd_71bb0(GM_CTX) {
    I2_FN(0x80271BB0u);
    NV_R(24, R(3));
    NV_R(25, R(4));
    BL(0x80271BD0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271BD8u, OSLockMutex_801B2E60);
    NV_R(27, 0);
    NV_R(26, 0);
    NV_R(30, R(27));
    NV_R(31, 0);
    for (;;) {
        NV_R(29, R(24) + R(31));
        NV_R(28, gm_u32(R(29) + 256));
        if (CMPS(R(28), 0) != 0) {
            R(3) = R(28);
            BL(0x80271C00u, hle_fn_802731D0);
            R(3) = R(28);
            R(4) = R(25);
            BL(0x80271C0Cu, hle_fn_802732A0);
            if (CMPS(R(3), 0) < 0) {
                BL(0x80271C18u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80271C20u, OSLockMutex_801B2E60);
                if (CMPS(R(26), 15) <= 0) {
                    R(3) = gm_u32(R(29) + 256);
                } else {
                    R(3) = 0;
                }
                if (CMPS(R(3), 0) != 0) {
                    BL(0x80271C50u, hle_fn_80273100);
                    R(3) = gm_u32(R(24) + 244);
                    R(4) = gm_u32(R(29) + 256);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 16);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80271C68u; ppc_call_indirect(ctx, base, ctx->ctr);
                    gm_set_u32(R(29) + 256, R(30));
                    BL(0x80271C70u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x80271C78u, OSUnlockMutex_801B2F40);
                } else {
                    BL(0x80271C40u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x80271C48u, OSUnlockMutex_801B2F40);
                }
            }
            R(0) = gm_u8(R(28) + 5);
            if (CMPS(R(0), 0) != 0) {
                NV_R(27, 1);
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(26), 16) < 0) {
            GM_LOOP();
        } else {
            break;
        }
    }
    if (CMPS(R(27), 0) != 0) {
        BL(0x80271CB8u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80271CC0u, OSUnlockMutex_801B2F40);
        R(3) = 0;
    } else {
        BL(0x80271CA4u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80271CACu, OSUnlockMutex_801B2F40);
        R(3) = 1;
    }
    R(11) = R(1) + 48;
}

/* 0x80271D20: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_802720A0, fn_80271E30, fn_80273560;
 * a 16-byte frame */
static void nsnd_71d20(GM_CTX) {
    I2_FN(0x80271D20u);
    NV_R(30, R(3));
    BL(0x80271D3Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80271D44u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(30) + 204);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 205);
        if (CMPS(R(0), 0) != 0) {
            do {
                R(0) = gm_u32(R(30) + 220);
                if (CMPS(R(0), 0) == 0) {
                    LFS(1, R(30) + 224);
                    LFS(0, F_0_E9F4);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = gm_u8(R(30) + 206);
                        if (CMPS(R(0), 0) != 0) {
                            break;
                        } else {
                            R(3) = R(30);
                            R(4) = 3;
                            BL(0x80271DBCu, hle_fn_80271E30);
                            break;
                        }
                    }
                }
                R(3) = R(30);
                BL(0x80271DA0u, hle_fn_802720A0);
            } while (0);
            BL(0x80271DC0u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80271DC8u, OSLockMutex_801B2E60);
            NV_R(31, 0);
            for (;;) {
                if (CMPS(R(31), 15) <= 0) {
                    R(3) = gm_u32(R(30) + 256);
                } else {
                    R(3) = 0;
                }
                if (CMPS(R(3), 0) != 0) {
                    BL(0x80271DECu, hle_fn_80273560);
                }
                NV_R(31, R(31) + 1);
                NV_R(30, R(30) + 4);
                if (CMPS(R(31), 16) < 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            BL(0x80271E00u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80271E08u, OSUnlockMutex_801B2F40);
            BL(0x80271E0Cu, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80271E14u, OSUnlockMutex_801B2F40);
        } else {
            BL(0x80271D70u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80271D78u, OSUnlockMutex_801B2F40);
        }
    } else {
        BL(0x80271D54u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80271D5Cu, OSUnlockMutex_801B2F40);
    }
}

/* 0x80271E30: calls fn_80271BB0, fn_8027B5F0, OSLockMutex, fn_8027BA90, fn_80268C60, fn_80268D80,
 * OSUnlockMutex, fn_80273100; virtual calls; a 112-byte frame */
static void nsnd_71e30(GM_CTX) {
    I2_FN(0x80271E30u);
    LFS(30, F_0_E9F4);
    LFS(29, F_60000);
    { uint32_t ea_ = D_I2F_SIGNED_E9F8; ctx->f[28].u = ld64(base, ea_); }
    NV_R(31, R(3));
    NV_R(30, 0x43300000u);
    R(5) = gm_u8(R(3) + 234);
    R(0) = gm_u16(R(3) + 236);
    gm_set_u32(R(1) + 8, R(30));
    R(0) = (int32_t)R(5) * (int32_t)R(0);
    LFS(0, R(3) + 212);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 12, R(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    FS(1, F(1) - F(28));
    FS(0, F(0) * F(1));
    FS(1, F(0) / F(29));
    cr_fcmp(ctx, 0, F(30), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 216);
        R(0) = R(4) ^ 0x80000000u;
        gm_set_u32(R(1) + 12, R(0));
        FS(2, F(0) / F(1));
        LFS(31, F_1_E9F0);
        gm_set_u32(R(1) + 8, R(30));
        { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        FS(27, F(0) - F(28));
        for (;;) {
            cr_fcmp(ctx, 0, F(2), F(27));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                FS(27, F(27) - F(2));
                R(3) = R(31);
                R(4) = 1;
                BL(0x80271EF0u, hle_fn_80271BB0);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u8(R(31) + 234);
                    R(0) = gm_u16(R(31) + 236);
                    gm_set_u32(R(1) + 8, R(30));
                    R(0) = (int32_t)R(3) * (int32_t)R(0);
                    R(4) = gm_u32(R(31) + 352);
                    LFS(0, R(31) + 212);
                    R(3) = R(4) + 1;
                    gm_set_u32(R(31) + 352, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(R(1) + 12, R(0));
                    { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    FS(1, F(1) - F(28));
                    FS(0, F(0) * F(1));
                    FS(1, F(0) / F(29));
                    cr_fcmp(ctx, 0, F(30), F(1));
                    if (CR_BIT(ctx, 2)) {
                        return;
                    } else {
                        FS(2, F(31) / F(1));
                    }
                } else {
                    BL(0x80271EFCu, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x80271F04u, OSLockMutex_801B2E60);
                    R(0) = gm_u8(R(31) + 205);
                    if (CMPS(R(0), 0) != 0) {
                        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                        NV_R(29, R(31));
                        if (!CR_BIT(ctx, 2)) {
                            NV_R(29, R(31) + 192);
                        }
                        BL(0x80271F24u, hle_fn_8027B5F0);
                        R(4) = R(29);
                        BL(0x80271F2Cu, hle_fn_8027BA90);
                        R(0) = 0;
                        gm_set_u8(R(31) + 205, R(0));
                    }
                    R(0) = gm_u8(R(31) + 204);
                    if (CMPS(R(0), 0) != 0) {
                        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                        NV_R(29, R(31));
                        if (!CR_BIT(ctx, 2)) {
                            NV_R(29, R(31) + 180);
                        }
                        BL(0x80271F54u, hle_fn_80268C60);
                        R(4) = R(29);
                        BL(0x80271F5Cu, hle_fn_80268D80);
                        R(0) = 0;
                        gm_set_u8(R(31) + 204, R(0));
                    }
                    NV_R(28, R(31));
                    NV_R(29, 0);
                    NV_R(30, 0);
                    for (;;) {
                        BL(0x80271F74u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80271F7Cu, OSLockMutex_801B2E60);
                        if (CMPS(R(29), 15) <= 0) {
                            R(3) = gm_u32(R(28) + 256);
                        } else {
                            R(3) = 0;
                        }
                        if (CMPS(R(3), 0) != 0) {
                            BL(0x80271FACu, hle_fn_80273100);
                            R(3) = gm_u32(R(31) + 244);
                            R(4) = gm_u32(R(28) + 256);
                            R(12) = gm_u32(R(3) + 0);
                            R(12) = gm_u32(R(12) + 16);
                            ctx->ctr = R(12);
                            ctx->lr = 0x80271FC4u; ppc_call_indirect(ctx, base, ctx->ctr);
                            gm_set_u32(R(28) + 256, R(30));
                            BL(0x80271FCCu, hle_fn_8027B5F0);
                            R(3) = R(3) + 852;
                            BL(0x80271FD4u, OSUnlockMutex_801B2F40);
                        } else {
                            BL(0x80271F9Cu, hle_fn_8027B5F0);
                            R(3) = R(3) + 852;
                            BL(0x80271FA4u, OSUnlockMutex_801B2F40);
                        }
                        NV_R(29, R(29) + 1);
                        NV_R(28, R(28) + 4);
                        if (CMPS(R(29), 16) < 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                    BL(0x80271FE8u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x80271FF0u, OSUnlockMutex_801B2F40);
                    return;
                }
            } else {
                FS(2, F(2) - F(27));
                FS(0, F(2) * F(1));
                STFS(R(31) + 216, 0);
                return;
            }
        }
    }
}

/* 0x802720A0: calls fn_80273430, fn_80273AE0, fn_80271BB0, fn_8027B5F0, OSLockMutex, fn_8027BA90,
 * fn_80268C60, fn_80268D80, OSUnlockMutex, fn_80273100; virtual calls; a 80-byte frame */
static void nsnd_720a0(GM_CTX) {
    I2_FN(0x802720A0u);
    NV_R(31, R(3));
    NV_R(30, 0);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(31) + R(30);
        NV_R(29, gm_u32(R(3) + 256));
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 127;
            BL(0x802720FCu, hle_fn_80273430);
            R(3) = R(29);
            BL(0x80272104u, hle_fn_80273AE0);
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(28), 16) < 0) {
            GM_LOOP();
        } else {
            break;
        }
    }
    { uint32_t ea_ = D_I2F_SIGNED_E9F8; ctx->f[29].u = ld64(base, ea_); }
    NV_R(28, 0);
    LFS(30, F_60000);
    NV_R(30, 0x43300000u);
    LFS(31, F_1_E9F0);
    for (;;) {
        R(4) = gm_u32(R(31) + 220);
        if (CMPS(R(4), 0) != 0) {
            GM_LOOP();
        } else {
            R(3) = gm_u8(R(31) + 234);
            R(0) = gm_u16(R(31) + 236);
            gm_set_u32(R(1) + 8, R(30));
            R(0) = (int32_t)R(3) * (int32_t)R(0);
            LFS(1, R(31) + 212);
            LFS(0, R(31) + 224);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(0));
            { uint32_t ea_ = (R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
            FS(2, F(2) - F(29));
            FS(1, F(1) * F(2));
            FS(1, F(1) / F(30));
            FS(0, F(0) * F(1));
            cr_fcmp(ctx, 0, F(0), F(31));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                GM_LOOP();
            } else {
                LFS(0, F_0_E9F4);
                STFS(R(31) + 224, 0);
                return;
            }
        }
        if (CMPS(R(28), 768) >= 0) {
            return;
        } else {
            if (CMPS(R(4), 0) == 0) {
                R(3) = gm_u8(R(31) + 234);
                R(0) = gm_u16(R(31) + 236);
                gm_set_u32(R(1) + 8, R(30));
                R(0) = (int32_t)R(3) * (int32_t)R(0);
                LFS(1, R(31) + 212);
                LFS(0, R(31) + 224);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(0));
                { uint32_t ea_ = (R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
                FS(2, F(2) - F(29));
                FS(1, F(1) * F(2));
                FS(1, F(1) / F(30));
                FS(1, F(31) / F(1));
                FS(0, F(0) - F(1));
                STFS(R(31) + 224, 0);
            } else {
                R(3) = gm_u32(R(31) + 220);
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 220, R(0));
            }
            R(3) = R(31);
            R(4) = 0;
            BL(0x80272194u, hle_fn_80271BB0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(31) + 352);
                NV_R(28, R(28) + 1);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 352, R(0));
            } else {
                BL(0x802721A0u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x802721A8u, OSLockMutex_801B2E60);
                R(0) = gm_u8(R(31) + 205);
                if (CMPS(R(0), 0) != 0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    NV_R(29, R(31));
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(29, R(31) + 192);
                    }
                    BL(0x802721C8u, hle_fn_8027B5F0);
                    R(4) = R(29);
                    BL(0x802721D0u, hle_fn_8027BA90);
                    R(0) = 0;
                    gm_set_u8(R(31) + 205, R(0));
                }
                R(0) = gm_u8(R(31) + 204);
                if (CMPS(R(0), 0) != 0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    NV_R(29, R(31));
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(29, R(31) + 180);
                    }
                    BL(0x802721F8u, hle_fn_80268C60);
                    R(4) = R(29);
                    BL(0x80272200u, hle_fn_80268D80);
                    R(0) = 0;
                    gm_set_u8(R(31) + 204, R(0));
                }
                NV_R(28, R(31));
                NV_R(29, 0);
                NV_R(30, 0);
                for (;;) {
                    BL(0x80272218u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x80272220u, OSLockMutex_801B2E60);
                    if (CMPS(R(29), 15) <= 0) {
                        R(3) = gm_u32(R(28) + 256);
                    } else {
                        R(3) = 0;
                    }
                    if (CMPS(R(3), 0) != 0) {
                        BL(0x80272250u, hle_fn_80273100);
                        R(3) = gm_u32(R(31) + 244);
                        R(4) = gm_u32(R(28) + 256);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80272268u; ppc_call_indirect(ctx, base, ctx->ctr);
                        gm_set_u32(R(28) + 256, R(30));
                        BL(0x80272270u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80272278u, OSUnlockMutex_801B2F40);
                    } else {
                        BL(0x80272240u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80272248u, OSUnlockMutex_801B2F40);
                    }
                    NV_R(29, R(29) + 1);
                    NV_R(28, R(28) + 4);
                    if (CMPS(R(29), 16) < 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                }
                BL(0x8027228Cu, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80272294u, OSUnlockMutex_801B2F40);
                return;
            }
        }
    }
}

/* 0x80272380: calls fn_80271000 */
static void nsnd_72380(GM_CTX) {
    R(3) = R(3) - 180;
    hle_fn_80271000(ctx, base);
}

/* 0x80272390: calls fn_80271000 */
static void nsnd_72390(GM_CTX) {
    R(3) = R(3) - 192;
    hle_fn_80271000(ctx, base);
}

/* 0x80272440: calls fn_8027FD90, __dl__FPv; a 16-byte frame */
static void nsnd_72440(GM_CTX) {
    I2_FN(0x80272440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8027246Cu, hle_fn_8027FD90);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8027247Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802725D0: calls fn_8027FDD0, fn_8027FF60; virtual calls; a 32-byte frame */
static void nsnd_725d0(GM_CTX) {
    I2_FN(0x802725D0u);
    R(0) = 1;
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(3) + 4));
    gm_set_u32(R(3) + 652, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    gm_set_u32(R(3) + 636, R(5));
    gm_set_u32(R(3) + 640, R(6));
    gm_set_u32(R(3) + 644, R(7));
    gm_set_u8(R(3) + 648, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(4) + 0);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 64);
        ctx->ctr = R(12);
        ctx->lr = 0x8027262Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        NV_R(31, R(3));
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 12);
        R(4) = R(31);
        ctx->ctr = R(12);
        ctx->lr = 0x80272648u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 652);
            R(4) = GM_HA(FN_802726D0);
            R(4) = FN_802726D0;
            gm_set_u32(R(29) + 1184, R(0));
            gm_set_u32(R(29) + 1188, R(3));
            gm_set_u32(R(29) + 1192, R(31));
            gm_set_u32(R(29) + 1196, R(4));
            gm_set_u32(R(29) + 1200, R(29));
            BL(0x8027267Cu, hle_fn_8027FDD0);
            R(4) = R(29) + 1168;
            R(5) = 1;
            BL(0x80272688u, hle_fn_8027FF60);
            R(0) = 1;
        } else {
            R(0) = 0;
        }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(29) + 0);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802726A8u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x802726D0: calls nw4r::snd::detail::BasicSound::Stop, fn_80271550, fn_80271820; a 16-byte frame
 * */
static void nsnd_726d0(GM_CTX) {
    I2_FN(0x802726D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = 0;
    NV_R(31, R(5));
    gm_set_u8(R(5) + 648, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(5) + 272;
        R(5) = gm_u32(R(5) + 636);
        BL(0x80272710u, hle_fn_80271550);
        R(5) = gm_u32(R(31) + 644);
        if (CMPS(R(5), 0) > 0) {
            R(4) = gm_u32(R(31) + 640);
            R(3) = R(31) + 272;
            BL(0x80272728u, hle_fn_80271820);
        }
        R(0) = 1;
        gm_set_u8(R(31) + 649, R(0));
    } else {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80272700u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
    }
}

/* 0x80272750: calls fn_8027FDD0, fn_802802D0, fn_80267190, OSLockMutex, OSUnlockMutex,
 * nw4r::ut::detail::LinkListImpl::Erase, fn_8026DB00; virtual calls; a 32-byte frame */
static void nsnd_72750(GM_CTX) {
    I2_FN(0x80272750u);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 648);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8027277Cu, hle_fn_8027FDD0);
        R(4) = R(29) + 1168;
        BL(0x80272784u, hle_fn_802802D0);
    }
    R(3) = gm_u32(R(29) + 652);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802727A0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = 0;
        gm_set_u32(R(29) + 652, R(0));
    }
    R(3) = R(29);
    BL(0x802727B0u, hle_fn_80267190);
    NV_R(30, gm_u32(R(29) + 632));
    NV_R(31, R(30) + 16);
    R(3) = R(31);
    BL(0x802727C0u, OSLockMutex_801B2E60);
    R(0) = gm_u32(R(30) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 4;
        R(4) = R(29) + 240;
        BL(0x802727E4u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
        R(12) = gm_u32(R(29) + 0);
        R(3) = R(29);
        R(4) = -1;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802727FCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(30);
        R(4) = R(29);
        BL(0x80272808u, hle_fn_8026DB00);
        R(3) = R(31);
        BL(0x80272810u, OSUnlockMutex_801B2F40);
    } else {
        R(3) = R(31);
        BL(0x802727D4u, OSUnlockMutex_801B2F40);
    }
}

/* 0x802728D0: calls OSLockMutex, nw4r::ut::detail::LinkListImpl::Erase, fn_80229160, OSUnlockMutex;
 * a 32-byte frame */
static void nsnd_728d0(GM_CTX) {
    I2_FN(0x802728D0u);
    NV_R(28, R(3));
    R(4) = gm_u8(R(3) + 152);
    R(0) = gm_u32(R(3) + 80);
    R(4) = R(4) + R(0);
    if (CMPS(R(4), 127) <= 0) {
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        NV_R(29, R(4) & ~R(0));
    } else {
        NV_R(29, 127);
    }
    NV_R(30, gm_u32(R(3) + 632));
    NV_R(31, R(30) + 16);
    R(3) = R(31);
    BL(0x80272924u, OSLockMutex_801B2E60);
    NV_R(28, R(28) + 240);
    R(3) = R(30) + 4;
    R(4) = R(28);
    BL(0x80272934u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(3) = gm_u32(R(30) + 8);
    R(0) = R(30) + 8;
    for (;;) {
        if (CMPU(R(3), R(0)) != 0) {
            GM_LOOP();
            R(5) = gm_u8(R(3) - 88);
            R(4) = gm_u32(R(3) - 160);
            R(5) = R(5) + R(4);
            if (CMPS(R(5), 127) <= 0) {
                { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                R(4) = R(5) & ~R(4);
            } else {
                R(4) = 127;
            }
            if (CMPS(R(29), R(4)) < 0) {
                break;
            } else {
                R(3) = gm_u32(R(3) + 0);
            }
        } else {
            break;
        }
    }
    gm_set_u32(R(1) + 8, R(3));
    R(5) = R(28);
    R(3) = R(30) + 4;
    R(4) = R(1) + 8;
    BL(0x8027298Cu, hle_fn_80229160);
    R(3) = R(31);
    BL(0x80272994u, OSUnlockMutex_801B2F40);
}

/* ================================================================== nw4r::snd::detail::SeqSound (by address: the last named function at or before) */

/* 0x80272A80: calls nw4r::snd::SeqSoundHandle::DetachSound */
static void nsnd_72a80(GM_CTX) {
    R(3) = gm_u32(R(3) + 628);
    hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv(ctx, base);
}

/* 0x80272A90: calls fn_80270D20, fn_80270D90; virtual calls; a 32-byte frame */
static void nsnd_72a90(GM_CTX) {
    I2_FN(0x80272A90u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 16);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 68);
    ctx->ctr = R(12);
    ctx->lr = 0x80272AC0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(R(31) + 16);
    R(4) = gm_u32(R(31) + 20);
    R(12) = gm_u32(R(3) + 0);
    R(5) = gm_u32(R(31) + 24);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80272ADCu; ppc_call_indirect(ctx, base, ctx->ctr);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -3);
    R(0) = 0;
    gm_set_u32(R(31) + 16, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 24);
        if (CMPS(R(3), R(0)) == 0) {
            R(4) = gm_u32(R(31) + 20);
            R(3) = R(1) + 8;
            BL(0x80272B4Cu, hle_fn_80270D20);
            R(3) = R(1) + 8;
            BL(0x80272B54u, hle_fn_80270D90);
            R(12) = gm_u32(R(31) + 28);
            if (CMPS(R(12), 0) != 0) {
                R(4) = R(3);
                R(5) = gm_u32(R(31) + 32);
                R(3) = 1;
                ctx->ctr = R(12);
                ctx->lr = 0x80272B74u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
        } else {
            R(12) = gm_u32(R(31) + 28);
            if (CMPS(R(12), 0) != 0) {
                R(5) = gm_u32(R(31) + 32);
                R(3) = 0;
                R(4) = 0;
                ctx->ctr = R(12);
                ctx->lr = 0x80272B3Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            }
        }
    } else {
        R(12) = gm_u32(R(31) + 28);
        if (CMPS(R(12), 0) != 0) {
            R(5) = gm_u32(R(31) + 32);
            R(3) = 0;
            R(4) = 0;
            ctx->ctr = R(12);
            ctx->lr = 0x80272B0Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x80272B90: virtual calls */
static void nsnd_72b90(GM_CTX) {
    R(12) = gm_u32(R(3) + 28);
    if (CMPS(R(12), 0) != 0) {
        R(5) = gm_u32(R(3) + 32);
        R(3) = 0;
        R(4) = 0;
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80272BC0: virtual calls */
static void nsnd_72bc0(GM_CTX) {
    R(4) = gm_u32(R(3) + 16);
    R(0) = 0;
    gm_set_u32(R(3) + 28, R(0));
    if (CMPS(R(4), 0) != 0) {
        R(12) = gm_u32(R(4) + 0);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 72);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80272C00: a leaf */
static void nsnd_72c00(GM_CTX) {
    R(3) = R(3) + 272;
}

/* ================================================================== nw4r::snd::SeqSoundHandle (by address: the last named function at or before) */

/* 0x80272E30: calls fn_8027B5F0, OSLockMutex, fn_80273560, fn_802686A0, OSUnlockMutex, fn_80268C40,
 * __dl__FPv; a 32-byte frame */
static void nsnd_72e30(GM_CTX) {
    I2_FN(0x80272E30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034F050);
        R(4) = VT_8034F050;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x80272E68u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80272E70u, OSLockMutex_801B2E60);
        BL(0x80272E74u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80272E7Cu, OSLockMutex_801B2E60);
        R(3) = R(29);
        BL(0x80272E84u, hle_fn_80273560);
        NV_R(31, gm_u32(R(29) + 200));
        for (;;) {
            if (CMPS(R(31), 0) != 0) {
                GM_LOOP();
                R(0) = gm_u8(R(31) + 54);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(31);
                    BL(0x80272EA0u, hle_fn_802686A0);
                }
                NV_R(31, gm_u32(R(31) + 212));
            } else {
                break;
            }
        }
        BL(0x80272EB0u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80272EB8u, OSUnlockMutex_801B2F40);
        BL(0x80272EBCu, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80272EC4u, OSLockMutex_801B2E60);
        NV_R(31, gm_u32(R(29) + 200));
        for (;;) {
            if (CMPS(R(31), 0) != 0) {
                GM_LOOP();
                R(3) = R(31);
                BL(0x80272ED4u, hle_fn_80268C40);
                NV_R(31, gm_u32(R(31) + 212));
            } else {
                break;
            }
        }
        NV_R(31, 0);
        gm_set_u32(R(29) + 200, R(31));
        BL(0x80272EECu, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80272EF4u, OSUnlockMutex_801B2F40);
        gm_set_u8(R(29) + 5, R(31));
        BL(0x80272EFCu, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80272F04u, OSUnlockMutex_801B2F40);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80272F14u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x80273100: calls fn_8027B5F0, OSLockMutex, fn_80273560, fn_802686A0, OSUnlockMutex, fn_80268C40;
 * a 16-byte frame */
static void nsnd_73100(GM_CTX) {
    I2_FN(0x80273100u);
    NV_R(30, R(3));
    BL(0x8027311Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80273124u, OSLockMutex_801B2E60);
    BL(0x80273128u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80273130u, OSLockMutex_801B2E60);
    R(3) = R(30);
    BL(0x80273138u, hle_fn_80273560);
    NV_R(31, gm_u32(R(30) + 200));
    for (;;) {
        if (CMPS(R(31), 0) != 0) {
            GM_LOOP();
            R(0) = gm_u8(R(31) + 54);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(31);
                BL(0x80273154u, hle_fn_802686A0);
            }
            NV_R(31, gm_u32(R(31) + 212));
        } else {
            break;
        }
    }
    BL(0x80273164u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027316Cu, OSUnlockMutex_801B2F40);
    BL(0x80273170u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80273178u, OSLockMutex_801B2E60);
    NV_R(31, gm_u32(R(30) + 200));
    for (;;) {
        if (CMPS(R(31), 0) != 0) {
            GM_LOOP();
            R(3) = R(31);
            BL(0x80273188u, hle_fn_80268C40);
            NV_R(31, gm_u32(R(31) + 212));
        } else {
            break;
        }
    }
    NV_R(31, 0);
    gm_set_u32(R(30) + 200, R(31));
    BL(0x802731A0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802731A8u, OSUnlockMutex_801B2F40);
    gm_set_u8(R(30) + 5, R(31));
    BL(0x802731B0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802731B8u, OSUnlockMutex_801B2F40);
}

/* 0x802731D0: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_80268710, fn_802688C0; a 16-byte
 * frame */
static void nsnd_731d0(GM_CTX) {
    I2_FN(0x802731D0u);
    NV_R(30, R(3));
    BL(0x802731ECu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802731F4u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(30) + 5);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, gm_u32(R(30) + 200));
        for (;;) {
            if (CMPS(R(31), 0) != 0) {
                GM_LOOP();
                R(3) = gm_u32(R(31) + 176);
                if (CMPS(R(3), 0) > 0) {
                    R(0) = R(3) - 1;
                    gm_set_u32(R(31) + 176, R(0));
                }
                R(0) = gm_u32(R(31) + 176);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u32(R(31) + 0);
                    if (CMPS(R(0), 4) != 0) {
                        R(0) = gm_u8(R(30) + 76);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = R(31);
                            BL(0x80273258u, hle_fn_80268710);
                        }
                    }
                }
                R(0) = gm_u8(R(31) + 56);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(31);
                    R(4) = 1;
                    BL(0x80273270u, hle_fn_802688C0);
                }
                NV_R(31, gm_u32(R(31) + 212));
            } else {
                break;
            }
        }
        BL(0x80273280u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80273288u, OSUnlockMutex_801B2F40);
    } else {
        BL(0x80273204u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027320Cu, OSUnlockMutex_801B2F40);
    }
}

/* 0x802732A0: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex; virtual calls; a 16-byte frame */
static void nsnd_732a0(GM_CTX) {
    I2_FN(0x802732A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x802732C0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802732C8u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(30) + 5);
    if (CMPS(R(0), 0) != 0) {
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 116);
        R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 114);
        if (CMPS(R(3), R(0)) < 0) {
            R(0) = R(3) + 1;
            gm_set_u16(R(30) + 116, R(0));
        }
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 122);
        R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 120);
        if (CMPS(R(3), R(0)) < 0) {
            R(0) = R(3) + 1;
            gm_set_u16(R(30) + 122, R(0));
        }
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 128);
        R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 126);
        if (CMPS(R(3), R(0)) < 0) {
            R(0) = R(3) + 1;
            gm_set_u16(R(30) + 128, R(0));
        }
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 134);
        R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 132);
        if (CMPS(R(3), R(0)) < 0) {
            R(0) = R(3) + 1;
            gm_set_u16(R(30) + 134, R(0));
        }
        R(0) = gm_u8(R(30) + 74);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(30) + 200);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 0;
                gm_set_u8(R(30) + 74, R(0));
            } else {
                BL(0x80273364u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x8027336Cu, OSUnlockMutex_801B2F40);
                R(3) = 1;
                return;
            }
        }
        R(3) = gm_u32(R(30) + 68);
        if (CMPS(R(3), 0) > 0) {
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(30) + 68, R(0));
            if (CR_BIT(ctx, 1)) {
                BL(0x80273398u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x802733A0u, OSUnlockMutex_801B2F40);
                R(3) = 1;
                return;
            }
        }
        R(0) = gm_u32(R(30) + 32);
        if (CMPS(R(0), 0) != 0) {
            for (;;) {
                R(0) = gm_u32(R(30) + 68);
                if (CMPS(R(0), 0) != 0) {
                    break;
                } else {
                    R(0) = gm_u8(R(30) + 74);
                    if (CMPS(R(0), 0) == 0) {
                        GM_LOOP();
                        R(12) = gm_u32(R(30) + 0);
                        R(3) = R(30);
                        R(4) = R(31);
                        R(12) = gm_u32(R(12) + 12);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802733D0u; ppc_call_indirect(ctx, base, ctx->ctr);
                        if (CMPS(R(3), 1) == 0) {
                            BL(0x802733DCu, hle_fn_8027B5F0);
                            R(3) = R(3) + 852;
                            BL(0x802733E4u, OSUnlockMutex_801B2F40);
                            R(3) = -1;
                            return;
                        }
                    } else {
                        break;
                    }
                }
            }
        }
        BL(0x80273408u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80273410u, OSUnlockMutex_801B2F40);
        R(3) = 1;
    } else {
        BL(0x802732D8u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x802732E0u, OSUnlockMutex_801B2F40);
        R(3) = 0;
    }
}

/* 0x80273430: calls fn_8027B5F0, OSLockMutex, fn_80273560, fn_80269990, fn_802686A0, OSUnlockMutex;
 * a 16-byte frame */
static void nsnd_73430(GM_CTX) {
    I2_FN(0x80273430u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x80273450u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80273458u, OSLockMutex_801B2E60);
    R(3) = R(31);
    BL(0x80273460u, hle_fn_80273560);
    NV_R(31, gm_u32(R(31) + 200));
    for (;;) {
        if (CMPS(R(31), 0) != 0) {
            GM_LOOP();
            R(0) = gm_u8(R(31) + 54);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(30), 0) >= 0) {
                    R(3) = R(31);
                    R(4) = R(30) & 0xFFu;
                    BL(0x80273488u, hle_fn_80269990);
                }
                R(3) = R(31);
                BL(0x80273490u, hle_fn_802686A0);
            }
            NV_R(31, gm_u32(R(31) + 212));
        } else {
            break;
        }
    }
    BL(0x802734A0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802734A8u, OSUnlockMutex_801B2F40);
}

/* 0x802734C0: calls fn_8027B5F0, OSLockMutex, fn_80281460, OSUnlockMutex; a 16-byte frame */
static void nsnd_734c0(GM_CTX) {
    I2_FN(0x802734C0u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x802734E0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802734E8u, OSLockMutex_801B2E60);
    NV_R(31, gm_u32(R(31) + 200));
    for (;;) {
        if (CMPS(R(31), 0) != 0) {
            GM_LOOP();
            R(0) = gm_u8(R(31) + 54);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u8(R(31) + 53);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                if (CMPU(R(30), R(0)) != 0) {
                    gm_set_u8(R(31) + 53, R(30));
                    R(4) = R(30);
                    R(3) = gm_u32(R(31) + 208);
                    BL(0x80273524u, hle_fn_80281460);
                }
            }
            NV_R(31, gm_u32(R(31) + 212));
        } else {
            break;
        }
    }
    BL(0x80273534u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027353Cu, OSUnlockMutex_801B2F40);
}

/* 0x80273560: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_80265F60, fn_80268900, fn_80265FA0,
 * fn_802817D0; a 240-byte frame */
static void nsnd_73560(GM_CTX) {
    I2_FN(0x80273560u);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 24, R(0));
    NV_R(30, R(3));
    gm_set_u32(R(1) + 32, R(0));
    BL(0x802735E0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802735E8u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(30) + 5);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + 200);
        if (CMPS(R(0), 0) != 0) {
            R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 114);
            R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 116);
            LFS(29, F_1_EA08);
            if (CMPS(R(3), R(4)) < 0) {
                R(5) = gm_u8(R(30) + 112);
                R(0) = gm_u8(R(30) + 113);
                R(0) = R(0) - R(5);
                R(0) = (int32_t)R(3) * (int32_t)R(0);
                R(0) = divw((int32_t)R(0), (int32_t)R(4));
                R(0) = R(5) + R(0);
                R(0) = R(0) & 0xFFu;
            } else {
                R(0) = gm_u8(R(30) + 113);
            }
            gm_set_u32(R(1) + 28, R(0));
            R(0) = gm_u8(R(30) + 136);
            { uint32_t ea_ = D_I2F_UNSIGNED_EA28; ctx->f[3].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
            R(3) = gm_u32(R(30) + 196);
            gm_set_u32(R(1) + 36, R(0));
            FS(1, F(1) - F(3));
            R(0) = gm_u8(R(3) + 232);
            { uint32_t ea_ = (R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
            LFS(4, F_127_EA10);
            FS(2, F(0) - F(3));
            gm_set_u32(R(1) + 28, R(0));
            FS(6, F(1) / F(4));
            LFS(0, R(30) + 8);
            { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
            LFS(5, R(3) + 4);
            R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 132);
            R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 134);
            FS(3, F(1) - F(3));
            cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(6));
            FS(2, F(2) / F(4));
            FS(1, F(6) * F(6));
            FS(3, F(3) / F(4));
            FS(29, F(29) * F(1));
            FS(2, F(2) * F(2));
            FS(1, F(3) * F(3));
            FS(29, F(29) * F(2));
            FS(29, F(29) * F(1));
            FS(29, F(29) * F(0));
            FS(29, F(29) * F(5));
            if (CR_BIT(ctx, 0)) {
                R(7) = gm_u8(R(30) + 130);
                R(0) = gm_u8(R(30) + 131);
                R(4) = (uint32_t)(int8_t)R(7);
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = R(0) - R(4);
                R(0) = (int32_t)R(5) * (int32_t)R(0);
                R(0) = divw((int32_t)R(0), (int32_t)R(6));
                R(0) = R(7) + R(0);
                R(0) = (uint32_t)(int8_t)R(0);
            } else {
                R(0) = gm_u8(R(30) + 131);
                R(0) = (uint32_t)(int8_t)R(0);
            }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 28, R(0));
            R(0) = gm_u8(R(30) + 138);
            { uint32_t ea_ = D_I2F_SIGNED_EA30; ctx->f[1].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 36, R(0));
            FS(1, F(0) - F(1));
            LFS(0, F_0_0078125);
            { uint32_t ea_ = D_I2F_UNSIGNED_EA28; ctx->f[3].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 32); ctx->f[2].u = ld64(base, ea_); }
            FS(1, F(1) * F(0));
            LFS(27, F_1_EA08);
            LFS(4, R(3) + 8);
            FS(2, F(2) - F(3));
            LFS(0, R(30) + 12);
            FS(27, F(27) * F(4));
            R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 120);
            FS(28, F(2) * F(1));
            R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 122);
            FS(27, F(27) * F(0));
            LFS(26, F_0_EA0C);
            if (CMPS(R(5), R(6)) < 0) {
                R(7) = gm_u8(R(30) + 118);
                R(0) = gm_u8(R(30) + 119);
                R(4) = (uint32_t)(int8_t)R(7);
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = R(0) - R(4);
                R(0) = (int32_t)R(5) * (int32_t)R(0);
                R(0) = divw((int32_t)R(0), (int32_t)R(6));
                R(0) = R(7) + R(0);
                R(0) = (uint32_t)(int8_t)R(0);
            } else {
                R(0) = gm_u8(R(30) + 119);
                R(0) = (uint32_t)(int8_t)R(0);
            }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 36, R(0));
            { uint32_t ea_ = D_I2F_SIGNED_EA30; ctx->f[2].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 32); ctx->f[1].u = ld64(base, ea_); }
            LFS(0, F_63_EA18);
            FS(1, F(1) - F(2));
            LFS(2, F_1_EA08);
            FS(0, F(1) / F(0));
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 1)) {
                LFS(2, F_M1_EA1C);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (!CR_BIT(ctx, 0)) {
                    ctx->f[2].u = ctx->f[0].u;
                }
            }
            FS(26, F(26) + F(2));
            LFS(1, R(30) + 24);
            LFS(2, R(3) + 208);
            LFS(0, R(30) + 16);
            FS(26, F(26) * F(1));
            LFS(1, R(3) + 12);
            R(6) = (uint32_t)(int16_t)gm_u16(R(30) + 126);
            R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 128);
            FS(26, F(26) * F(2));
            LFS(25, F_0_EA0C);
            cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(6));
            FS(26, F(26) + F(0));
            FS(26, F(26) + F(1));
            if (CR_BIT(ctx, 0)) {
                R(7) = gm_u8(R(30) + 124);
                R(0) = gm_u8(R(30) + 125);
                R(4) = (uint32_t)(int8_t)R(7);
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = R(0) - R(4);
                R(0) = (int32_t)R(5) * (int32_t)R(0);
                R(0) = divw((int32_t)R(0), (int32_t)R(6));
                R(0) = R(7) + R(0);
                R(0) = (uint32_t)(int8_t)R(0);
            } else {
                R(0) = gm_u8(R(30) + 125);
                R(0) = (uint32_t)(int8_t)R(0);
            }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 28, R(0));
            { uint32_t ea_ = D_I2F_SIGNED_EA30; ctx->f[2].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
            LFS(0, F_63_EA18);
            FS(1, F(1) - F(2));
            LFS(2, F_2_EA20);
            FS(0, F(1) / F(0));
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 1)) {
                LFS(2, F_0_EA0C);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (!CR_BIT(ctx, 0)) {
                    ctx->f[2].u = ctx->f[0].u;
                }
            }
            FS(25, F(25) + F(2));
            LFS(1, R(30) + 20);
            LFS(24, F_0_EA0C);
            LFS(0, R(30) + 156);
            FS(25, F(25) + F(1));
            LFS(1, R(3) + 16);
            FS(24, F(24) + F(0));
            R(0) = gm_u8(R(3) + 28);
            LFS(0, R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            FS(25, F(25) + F(1));
            NV_R(31, gm_u8(R(30) + 154));
            FS(24, F(24) + F(0));
            LFS(23, R(30) + 160);
            if (!CR_BIT(ctx, 2)) {
                LFS(23, R(3) + 24);
                NV_R(31, R(0));
            }
            R(0) = gm_u8(R(30) + 150);
            NV_R(28, R(1) + 8);
            gm_set_u32(R(1) + 36, R(0));
            NV_R(27, 0);
            LFS(22, F_0_EA0C);
            { uint32_t ea_ = D_I2F_UNSIGNED_EA28; ctx->f[30].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
            ctx->f[21].u = ctx->f[22].u;
            LFS(31, F_127_EA10);
            FS(1, F(0) - F(30));
            LFS(0, F_1_EA08);
            LFS(2, R(3) + 40);
            NV_R(29, gm_u8(R(3) + 29));
            FS(1, F(1) / F(31));
            FS(0, F(1) - F(0));
            FS(22, F(22) + F(0));
            FS(22, F(22) + F(2));
            for (;;) {
                R(3) = R(30) + R(27);
                STFS(R(28) + 0, 21);
                R(0) = gm_u8(R(3) + 151);
                R(4) = R(27);
                gm_set_u32(R(1) + 28, R(0));
                LFS(0, R(28) + 0);
                { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
                R(3) = gm_u32(R(30) + 196);
                FS(1, F(1) - F(30));
                FS(1, F(1) / F(31));
                FS(0, F(0) + F(1));
                STFS(R(28) + 0, 0);
                BL(0x80273934u, hle_fn_80265F60);
                LFS(0, R(28) + 0);
                NV_R(27, R(27) + 1);
                cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
                FS(0, F(0) + F(1));
                STFS(R(28) + 0, 0);
                NV_R(28, R(28) + 4);
                if (CR_BIT(ctx, 0)) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            NV_R(27, gm_u32(R(30) + 200));
            LFS(21, R(1) + 8);
            LFS(31, R(1) + 12);
            LFS(30, R(1) + 16);
            for (;;) {
                if (CMPS(R(27), 0) != 0) {
                    GM_LOOP();
                    STFS(R(27) + 64, 29);
                    ctx->f[1].u = ctx->f[23].u;
                    R(3) = R(27);
                    R(4) = R(31);
                    STFS(R(27) + 128, 28);
                    STFS(R(27) + 68, 27);
                    STFS(R(27) + 72, 26);
                    STFS(R(27) + 76, 25);
                    STFS(R(27) + 80, 24);
                    BL(0x8027398Cu, hle_fn_80268900);
                    gm_set_u8(R(27) + 60, R(29));
                    NV_R(28, R(27));
                    NV_R(26, 0);
                    R(3) = gm_u32(R(30) + 196);
                    R(0) = gm_u32(R(3) + 32);
                    gm_set_u32(R(27) + 88, R(0));
                    R(3) = gm_u32(R(30) + 196);
                    LFS(0, R(3) + 36);
                    STFS(R(27) + 92, 0);
                    STFS(R(27) + 96, 22);
                    STFS(R(27) + 100, 21);
                    STFS(R(27) + 104, 31);
                    STFS(R(27) + 108, 30);
                    for (;;) {
                        R(3) = gm_u32(R(30) + 196);
                        R(4) = R(26);
                        BL(0x802739CCu, hle_fn_80265FA0);
                        NV_R(26, R(26) + 1);
                        STFS(R(28) + 112, 1);
                        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
                        NV_R(28, R(28) + 4);
                        if (CR_BIT(ctx, 0)) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                    NV_R(26, 0);
                    NV_R(28, 0);
                    for (;;) {
                        R(3) = gm_u32(R(30) + 196);
                        R(0) = gm_u32(R(3) + 228);
                        if (CMPS(R(26), R(0)) < 0) {
                            GM_LOOP();
                            R(5) = R(3) + R(28);
                            R(3) = gm_u32(R(27) + 208);
                            R(4) = R(26);
                            R(5) = R(5) + 80;
                            BL(0x80273A00u, hle_fn_802817D0);
                            NV_R(28, R(28) + 24);
                            NV_R(26, R(26) + 1);
                        } else {
                            break;
                        }
                    }
                    LFS(0, R(30) + 88);
                    STFS(R(27) + 28, 0);
                    LFS(0, R(30) + 92);
                    STFS(R(27) + 32, 0);
                    R(0) = gm_u32(R(30) + 96);
                    gm_set_u32(R(27) + 36, R(0));
                    R(0) = gm_u8(R(30) + 100);
                    gm_set_u8(R(27) + 40, R(0));
                    R(0) = gm_u16(R(30) + 101);
                    gm_set_u16(R(27) + 41, R(0));
                    R(0) = gm_u8(R(30) + 103);
                    gm_set_u8(R(27) + 43, R(0));
                    R(0) = gm_u8(R(30) + 104);
                    gm_set_u8(R(27) + 52, R(0));
                    NV_R(27, gm_u32(R(27) + 212));
                } else {
                    break;
                }
            }
            BL(0x80273A60u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80273A68u, OSUnlockMutex_801B2F40);
        } else {
            BL(0x80273614u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x8027361Cu, OSUnlockMutex_801B2F40);
        }
    } else {
        BL(0x802735F8u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80273600u, OSUnlockMutex_801B2F40);
    }
    R(11) = R(1) + 64;
    BL(0x80273AC8u, __restore_gpr_entry_802DCDBC);
}

/* 0x80273AE0: calls fn_8027B5F0, OSLockMutex, fn_80268C40, OSUnlockMutex; a 16-byte frame */
static void nsnd_73ae0(GM_CTX) {
    I2_FN(0x80273AE0u);
    NV_R(30, R(3));
    BL(0x80273AFCu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80273B04u, OSLockMutex_801B2E60);
    NV_R(31, gm_u32(R(30) + 200));
    for (;;) {
        if (CMPS(R(31), 0) != 0) {
            GM_LOOP();
            R(3) = R(31);
            BL(0x80273B14u, hle_fn_80268C40);
            NV_R(31, gm_u32(R(31) + 212));
        } else {
            break;
        }
    }
    R(0) = 0;
    gm_set_u32(R(30) + 200, R(0));
    BL(0x80273B2Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80273B34u, OSUnlockMutex_801B2F40);
}

/* 0x80273B50: calls fn_8027B5F0, OSLockMutex, fn_80268C40, OSUnlockMutex; virtual calls; a 32-byte
 * frame */
static void nsnd_73b50(GM_CTX) {
    I2_FN(0x80273B50u);
    do {
        NV_R(31, R(5));
        NV_R(30, R(4));
        NV_R(29, R(3));
        BL(0x80273B78u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80273B80u, OSLockMutex_801B2E60);
        if (CMPS(R(30), 0) != 0) {
            if (CMPS(R(30), 2) != 0) {
                break;
            }
        }
        R(3) = R(29);
        BL(0x80273B98u, hle_fn_80268C40);
    } while (0);
    R(3) = gm_u32(R(31) + 196);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(29);
        R(12) = gm_u32(R(12) + 88);
        ctx->ctr = R(12);
        ctx->lr = 0x80273BB8u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = gm_u32(R(31) + 200);
    if (CMPU(R(3), R(29)) != 0) {
        for (;;) {
            R(0) = gm_u32(R(3) + 212);
            if (CMPS(R(0), 0) != 0) {
                GM_LOOP();
                if (CMPU(R(0), R(29)) != 0) {
                    R(3) = R(0);
                } else {
                    R(0) = gm_u32(R(29) + 212);
                    gm_set_u32(R(3) + 212, R(0));
                    BL(0x80273BF4u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x80273BFCu, OSUnlockMutex_801B2F40);
                    return;
                }
            } else {
                BL(0x80273C14u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80273C1Cu, OSUnlockMutex_801B2F40);
                return;
            }
        }
    } else {
        R(0) = gm_u32(R(29) + 212);
        gm_set_u32(R(31) + 200, R(0));
        BL(0x80273BD0u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80273BD8u, OSUnlockMutex_801B2F40);
    }
}

/* 0x80273C40: calls fn_8027B5F0, OSLockMutex, fn_80268C40, fn_80268790, OSUnlockMutex, fn_80273560,
 * fn_802686A0; a 16-byte frame */
static void nsnd_73c40(GM_CTX) {
    I2_FN(0x80273C40u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80273C60u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80273C68u, OSLockMutex_801B2E60);
    if (CMPS(R(31), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(30) + 72, R(0));
    } else {
        if (CMPS(R(31), 3) == 0) {
            BL(0x80273C9Cu, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80273CA4u, OSLockMutex_801B2E60);
            NV_R(31, gm_u32(R(30) + 200));
            for (;;) {
                if (CMPS(R(31), 0) != 0) {
                    GM_LOOP();
                    R(3) = R(31);
                    BL(0x80273CB4u, hle_fn_80268C40);
                    R(3) = R(31);
                    BL(0x80273CBCu, hle_fn_80268790);
                    NV_R(31, gm_u32(R(31) + 212));
                } else {
                    break;
                }
            }
            R(0) = 0;
            gm_set_u32(R(30) + 200, R(0));
            BL(0x80273CD4u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80273CDCu, OSUnlockMutex_801B2F40);
            R(0) = 1;
            gm_set_u8(R(30) + 72, R(0));
        } else {
            if (CMPS(R(31), 2) == 0) {
                BL(0x80273CECu, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80273CF4u, OSLockMutex_801B2E60);
                R(3) = R(30);
                BL(0x80273CFCu, hle_fn_80273560);
                NV_R(31, gm_u32(R(30) + 200));
                for (;;) {
                    if (CMPS(R(31), 0) != 0) {
                        GM_LOOP();
                        R(0) = gm_u8(R(31) + 54);
                        if (CMPS(R(0), 0) != 0) {
                            R(3) = R(31);
                            BL(0x80273D18u, hle_fn_802686A0);
                        }
                        NV_R(31, gm_u32(R(31) + 212));
                    } else {
                        break;
                    }
                }
                BL(0x80273D28u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80273D30u, OSUnlockMutex_801B2F40);
                BL(0x80273D34u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80273D3Cu, OSLockMutex_801B2E60);
                NV_R(31, gm_u32(R(30) + 200));
                for (;;) {
                    if (CMPS(R(31), 0) != 0) {
                        GM_LOOP();
                        R(3) = R(31);
                        BL(0x80273D4Cu, hle_fn_80268C40);
                        NV_R(31, gm_u32(R(31) + 212));
                    } else {
                        break;
                    }
                }
                R(0) = 0;
                gm_set_u32(R(30) + 200, R(0));
                BL(0x80273D64u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80273D6Cu, OSUnlockMutex_801B2F40);
                R(0) = 1;
                gm_set_u8(R(30) + 72, R(0));
            } else {
                if (CMPS(R(31), 1) == 0) {
                    R(0) = 1;
                    gm_set_u8(R(30) + 72, R(0));
                }
            }
        }
    }
    BL(0x80273D84u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80273D8Cu, OSUnlockMutex_801B2F40);
}

/* 0x80273DD0: calls fn_8027B5F0, OSLockMutex, fn_80268790, fn_80272340, OSUnlockMutex, fn_802686A0,
 * fn_802698A0, fn_802698E0, fn_80269980, fn_80269990, fn_802698C0, fn_802688E0; a 112-byte frame */
static void nsnd_73dd0(GM_CTX) {
    I2_FN(0x80273DD0u);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 48, R(0));
    NV_R(25, R(3));
    NV_R(26, R(4));
    gm_set_u32(R(1) + 56, R(0));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    BL(0x80273E08u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80273E10u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(25) + 137);
    R(3) = GM_HA(D_81020409);
    R(3) = D_81020409;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(0) = (int32_t)R(27) * (int32_t)R(0);
    NV_R(31, gm_u32(R(25) + 196));
    NV_R(30, 0);
    R(3) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
    R(0) = R(3) + R(0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3Fu) != 0; R(0) = (uint32_t)(v_ >> 6); }
    R(3) = rotl32(R(0), 1) & 0x1u;
    NV_R(27, R(0) + R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, gm_u32(R(25) + 200));
        if (CMPS(R(30), 0) != 0) {
            R(0) = R(27) ^ 0x80000000u;
            gm_set_u32(R(1) + 52, R(0));
            R(0) = R(26) & 0xFFu;
            { uint32_t ea_ = D_I2F_SIGNED_EA30; ctx->f[2].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 48); ctx->f[1].u = ld64(base, ea_); }
            LFS(0, F_127_EA10);
            FS(1, F(1) - F(2));
            gm_set_u32(R(30) + 168, R(0));
            FS(0, F(1) / F(0));
            FS(0, F(0) * F(0));
            STFS(R(30) + 144, 0);
        }
    }
    R(0) = gm_u8(R(25) + 39);
    if (CMPS(R(0), 0) != 0) {
        NV_R(30, gm_u32(R(25) + 200));
        if (CMPS(R(30), 0) != 0) {
            R(0) = gm_u32(R(30) + 0);
            if (CMPS(R(0), 4) != 0) {
                R(0) = R(27) ^ 0x80000000u;
                gm_set_u32(R(1) + 60, R(0));
                R(0) = R(26) & 0xFFu;
                { uint32_t ea_ = D_I2F_SIGNED_EA30; ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (R(1) + 56); ctx->f[1].u = ld64(base, ea_); }
                LFS(0, F_127_EA10);
                FS(1, F(1) - F(2));
                gm_set_u32(R(30) + 168, R(0));
                FS(0, F(1) / F(0));
                FS(0, F(0) * F(0));
                STFS(R(30) + 144, 0);
                gm_set_u32(R(30) + 176, R(28));
            } else {
                R(3) = R(30);
                BL(0x80273EA8u, hle_fn_80268790);
                NV_R(30, 0);
            }
        }
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = GM_HA(D_802FA788);
        { uint32_t ea_ = D_802FA788; R(11) = ld32(base, ea_); R(3) = ea_; }
        gm_set_u32(R(1) + 8, R(11));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(10) = gm_u32(R(3) + 4);
        R(0) = -1;
        R(9) = gm_u32(R(3) + 8);
        R(8) = gm_u32(R(3) + 12);
        R(7) = gm_u32(R(3) + 16);
        R(6) = gm_u32(R(3) + 20);
        R(5) = gm_u32(R(3) + 24);
        R(4) = gm_u32(R(3) + 28);
        R(3) = gm_u32(R(3) + 32);
        gm_set_u32(R(1) + 12, R(10));
        gm_set_u32(R(1) + 16, R(9));
        gm_set_u32(R(1) + 20, R(8));
        gm_set_u32(R(1) + 24, R(7));
        gm_set_u32(R(1) + 28, R(6));
        gm_set_u32(R(1) + 32, R(5));
        gm_set_u32(R(1) + 36, R(4));
        gm_set_u32(R(1) + 40, R(3));
        R(3) = gm_u32(R(25) + 84);
        gm_set_u32(R(1) + 8, R(3));
        gm_set_u32(R(1) + 12, R(26));
        gm_set_u32(R(1) + 16, R(27));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(28);
        }
        gm_set_u32(R(1) + 20, R(0));
        R(5) = R(1) + 8;
        R(0) = gm_u8(R(25) + 139);
        R(0) = (uint32_t)(int8_t)R(0);
        gm_set_u32(R(1) + 24, R(0));
        R(3) = gm_u8(R(31) + 233);
        R(0) = gm_u8(R(25) + 141);
        R(0) = R(3) + R(0);
        gm_set_u32(R(1) + 28, R(0));
        R(3) = gm_u32(R(25) + 196);
        R(0) = gm_u32(R(3) + 228);
        gm_set_u32(R(1) + 32, R(0));
        gm_set_u32(R(1) + 40, R(25));
        R(4) = gm_u32(R(25) + 80);
        BL(0x80273F90u, hle_fn_80272340);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 188);
            if (CMPS(R(0), 0) > 0) {
                NV_R(27, gm_u32(R(25) + 200));
                for (;;) {
                    if (CMPS(R(27), 0) != 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(27) + 188);
                        R(0) = gm_u32(R(30) + 188);
                        if (CMPS(R(3), R(0)) == 0) {
                            R(3) = R(27);
                            BL(0x80273FDCu, hle_fn_802686A0);
                        }
                        NV_R(27, gm_u32(R(27) + 212));
                    } else {
                        break;
                    }
                }
            }
            BL(0x80273FECu, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80273FF4u, OSLockMutex_801B2E60);
            R(0) = gm_u32(R(25) + 200);
            gm_set_u32(R(30) + 212, R(0));
            gm_set_u32(R(25) + 200, R(30));
            BL(0x80274004u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x8027400Cu, OSUnlockMutex_801B2F40);
        } else {
            BL(0x80273FA0u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80273FA8u, OSUnlockMutex_801B2F40);
            R(3) = 0;
            R(11) = R(1) + 112;
            return;
        }
    }
    R(4) = gm_u8(R(25) + 144);
    if (CMPU(R(4), 0x7Fu) <= 0) {
        R(3) = R(30);
        BL(0x80274020u, hle_fn_802698A0);
    }
    R(4) = gm_u8(R(25) + 145);
    if (CMPU(R(4), 0x7Fu) <= 0) {
        R(3) = R(30);
        BL(0x80274034u, hle_fn_802698E0);
    }
    R(4) = gm_u8(R(25) + 146);
    if (CMPU(R(4), 0x7Fu) <= 0) {
        R(3) = R(30);
        BL(0x80274048u, hle_fn_80269980);
    }
    R(4) = gm_u8(R(25) + 147);
    if (CMPU(R(4), 0x7Fu) <= 0) {
        R(3) = R(30);
        BL(0x8027405Cu, hle_fn_80269990);
    }
    R(4) = (uint32_t)(int16_t)gm_u16(R(25) + 148);
    if (CMPS(R(4), 127) <= 0) {
        R(3) = R(30);
        BL(0x80274070u, hle_fn_802698C0);
    }
    R(0) = gm_u8(R(25) + 75);
    LFS(1, R(25) + 108);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(25) + 142);
        { uint32_t ea_ = D_I2F_SIGNED_EA30; ctx->f[2].u = ld64(base, ea_); }
        R(0) = R(0) - R(26);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 52, R(0));
        { uint32_t ea_ = (R(1) + 48); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(1, F(1) + F(0));
    }
    R(0) = gm_u8(R(25) + 143);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, F_0_EA0C);
        R(0) = (int32_t)R(0) * (int32_t)R(0);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[3].u = ctx->f[1].u ^ 0x8000000000000000ull;
        } else {
            ctx->f[3].u = ctx->f[1].u;
        }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 60, R(0));
        { uint32_t ea_ = D_I2F_SIGNED_EA30; ctx->f[2].u = ld64(base, ea_); }
        R(3) = R(30);
        { uint32_t ea_ = (R(1) + 56); ctx->f[0].u = ld64(base, ea_); }
        R(5) = 1;
        FS(0, F(0) - F(2));
        FS(0, F(0) * F(3));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 64); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 68);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(4) = (uint32_t)(v_ >> 5); }
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = R(0) + R(4);
        BL(0x8027411Cu, hle_fn_802688E0);
    } else {
        R(3) = R(30);
        R(4) = R(28);
        R(5) = 0;
        BL(0x802740BCu, hle_fn_802688E0);
    }
    gm_set_u8(R(25) + 142, R(26));
    R(3) = gm_u8(R(25) + 73);
    R(5) = gm_u16(R(30) + 162);
    R(4) = gm_u16(R(30) + 164);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    cr_cmp_u(ctx, 0, R(4), R(5));
    R(3) = rotl32(R(0), 1) & 0x1u;
    if (CR_BIT(ctx, 0)) {
        R(6) = gm_u8(R(30) + 160);
        R(0) = gm_u8(R(30) + 161);
        R(0) = R(0) - R(6);
        R(0) = (int32_t)R(4) * (int32_t)R(0);
        R(0) = divw((int32_t)R(0), (int32_t)R(5));
        R(0) = R(6) + R(0);
        R(4) = R(0) & 0xFFu;
    } else {
        R(4) = gm_u8(R(30) + 161);
    }
    R(0) = (uint32_t)-(int32_t)R(3);
    gm_set_u8(R(30) + 160, R(4));
    R(0) = R(0) |R(3);
    R(3) = 255;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
    R(3) = R(3) & ~R(4);
    gm_set_u8(R(30) + 161, R(3));
    R(0) = 0;
    gm_set_u16(R(30) + 162, R(0));
    gm_set_u16(R(30) + 164, R(0));
    R(3) = gm_u32(R(25) + 196);
    R(0) = gm_u8(R(3) + 207);
    gm_set_u8(R(30) + 57, R(0));
    R(3) = gm_u32(R(25) + 196);
    R(0) = gm_u32(R(3) + 44);
    gm_set_u32(R(30) + 180, R(0));
    R(3) = gm_u32(R(25) + 196);
    R(0) = gm_u32(R(3) + 48);
    gm_set_u32(R(30) + 184, R(0));
    BL(0x802741B4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802741BCu, OSUnlockMutex_801B2F40);
    R(3) = R(30);
    R(11) = R(1) + 112;
}

/* 0x802741E0: calls PSVECMag, fn_802E861C; a 64-byte frame */
static void nsnd_741e0(GM_CTX) {
    I2_FN(0x802741E0u);
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    R(8) = R(1) + 8;
    { uint32_t ea_ = (R(4) + 48); psq_l(ctx, base, 1, ea_, 0, 0); }
    NV_R(27, R(3));
    NV_R(31, R(4));
    NV_R(28, R(5));
    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 56); psq_l(ctx, base, 1, ea_, 1, 0); }
    NV_R(29, R(6));
    { uint32_t ea_ = (R(8) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    NV_R(30, R(7));
    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    R(3) = R(8);
    { uint32_t ea_ = (R(8) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    BL(0x80274234u, PSVECMag_801C14C0);
    R(3) = gm_u8(R(28) + 29);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 24, R(0));
    LFS(4, R(31) + 76);
    gm_set_u32(R(1) + 28, R(3));
    { uint32_t ea_ = D_I2F_UNSIGNED_EA48; ctx->f[3].u = ld64(base, ea_); }
    cr_fcmp(ctx, 0, F(1), F(4));
    { uint32_t ea_ = (R(1) + 24); ctx->f[2].u = ld64(base, ea_); }
    LFS(0, F_0_00390625);
    FS(2, F(2) - F(3));
    LFS(3, R(31) + 80);
    NV_R(31, gm_u32(R(27) + 28));
    R(0) = gm_u8(R(28) + 28);
    FS(2, F(2) * F(0));
    LFS(5, F_1_EA3C);
    if (CR_BIT(ctx, 1)) {
        if (CMPS(R(0), 1) == 0) {
            FS(0, F(1) - F(4));
            ctx->f[1].u = ctx->f[2].u;
            FS(2, F(0) / F(3));
            BL(0x80274298u, fn_802E861C);
            F(5) = frsp(F(1));
        } else {
            if (CMPS(R(0), 2) == 0) {
                FS(1, F(1) - F(4));
                LFS(0, F_0_EA40);
                FS(2, F(5) - F(2));
                FS(1, F(1) / F(3));
                FS(1, F(2) * F(1));
                FS(5, F(5) - F(1));
                cr_fcmp(ctx, 0, F(5), F(0));
                if (CR_BIT(ctx, 0)) {
                    ctx->f[5].u = ctx->f[0].u;
                }
            }
        }
    }
    R(3) = R(31) ^ 0x80000000u;
    R(0) = 0x43300000u;
    LFS(0, F_1_EA3C);
    R(11) = R(1) + 64;
    gm_set_u32(R(1) + 28, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_EA50; ctx->f[1].u = ld64(base, ea_); }
    FS(2, F(0) - F(5));
    gm_set_u32(R(1) + 24, R(0));
    { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
    STFS(R(29) + 0, 5);
    FS(0, F(0) - F(1));
    FS(0, F(2) * F(0));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 32); st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(R(1) + 36);
    R(0) = (uint32_t)-(int32_t)R(0);
    gm_set_u32(R(30) + 0, R(0));
    BL(0x8027430Cu, __restore_gpr_entry_802DCDC0);
}

/* 0x80274320: calls PSMTXMultVec, PSVECMag, fn_80260860, fn_802610B0, fn_802746D0, fn_80274A10; a
 * 160-byte frame */
static void nsnd_74320(GM_CTX) {
    I2_FN(0x80274320u);
    NV_R(28, R(4));
    NV_R(27, R(3));
    R(4) = R(5);
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    R(3) = R(28);
    R(5) = R(1) + 8;
    BL(0x80274390u, PSMTXMultVec_801C1160);
    R(3) = R(1) + 8;
    BL(0x80274398u, PSVECMag_801C14C0);
    ctx->f[25].u = ctx->f[1].u;
    LFS(27, R(27) + 32);
    LFS(26, R(28) + 72);
    LFS(28, R(29) + 12);
    LFS(29, R(29) + 8);
    LFS(30, R(29) + 4);
    LFS(31, R(29) + 0);
    BL(0x802743B8u, hle_fn_80260860);
    BL(0x802743BCu, hle_fn_802610B0);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 0x1u) <= 0) {
        ctx->f[1].u = ctx->f[26].u;
        R(4) = R(30);
        ctx->f[2].u = ctx->f[25].u;
        R(5) = R(31);
        ctx->f[3].u = ctx->f[27].u;
        R(3) = R(1) + 8;
        ctx->f[4].u = ctx->f[30].u;
        ctx->f[5].u = ctx->f[29].u;
        ctx->f[6].u = ctx->f[28].u;
        BL(0x802743FCu, hle_fn_802746D0);
    } else {
        if (CMPS(R(3), 0) == 0) {
            ctx->f[1].u = ctx->f[26].u;
            R(4) = R(30);
            ctx->f[2].u = ctx->f[25].u;
            R(5) = R(31);
            ctx->f[3].u = ctx->f[27].u;
            R(3) = R(1) + 8;
            ctx->f[4].u = ctx->f[31].u;
            BL(0x80274420u, hle_fn_80274A10);
        } else {
            LFS(0, F_0_EA40);
            STFS(R(30) + 0, 0);
            STFS(R(31) + 0, 0);
        }
    }
    R(11) = R(1) + 48;
    BL(0x80274470u, __restore_gpr_entry_802DCDC0);
}

/* 0x80274480: calls PSVECMag; a 96-byte frame */
static void nsnd_74480(GM_CTX) {
    I2_FN(0x80274480u);
    LFS(0, F_0_EA40);
    LFS(31, R(3) + 36);
    cr_fcmp(ctx, 0, F(0), F(31));
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
        NV_R(31, R(1) + 8);
        { uint32_t ea_ = (R(4) + 48); psq_l(ctx, base, 0, ea_, 0, 0); }
        R(3) = R(31);
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(31) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(4) + 56); psq_l(ctx, base, 0, ea_, 1, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(31) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
        BL(0x80274508u, PSVECMag_801C14C0);
        LFS(0, F_0_EA40);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, F_1_EA3C);
            { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            FS(3, F(0) / F(1));
            { double a_ = frsp(F(2) * F(3)), b_ = frsp(ctx->ps1[2] * F(3)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(31) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { uint32_t ea_ = (R(31) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(3)), b_ = frsp(ctx->ps1[2] * F(3)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(31) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
        }
        R(3) = gm_u8(R(29) + 30);
        R(0) = 0x43300000u;
        LFS(0, F_0_EA40);
        gm_set_u32(R(1) + 28, R(3));
        cr_fcmp(ctx, 0, F(1), F(0));
        { uint32_t ea_ = D_I2F_UNSIGNED_EA48; ctx->f[2].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 24, R(0));
        LFS(0, F_0_03125);
        { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(30, F(1) * F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(29) + 12;
            BL(0x802745B0u, PSVECMag_801C14C0);
            ctx->f[29].u = ctx->f[1].u ^ 0x8000000000000000ull;
            R(3) = R(28) + 60;
            BL(0x802745BCu, PSVECMag_801C14C0);
        } else {
            R(3) = R(1) + 8;
            { uint32_t ea_ = (R(29) + 16); psq_l(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(3) + 4); psq_l(ctx, base, 2, ea_, 0, 0); }
            { uint32_t ea_ = (R(28) + 64); psq_l(ctx, base, 3, ea_, 0, 0); }
            { double a_ = F(2), b_ = ctx->ps1[2]; F(4) = a_; ctx->ps1[4] = b_; }
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 0); }
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
            { uint32_t ea_ = (R(29) + 12); psq_l(ctx, base, 1, ea_, 1, 0); }
            { double a_ = frsp(F(4) * F(3)), b_ = frsp(ctx->ps1[4] * ctx->ps1[3]); F(4) = a_; ctx->ps1[4] = b_; }
            { uint32_t ea_ = (R(28) + 60); psq_l(ctx, base, 3, ea_, 1, 0); }
            { double a_ = frsp(F(0) * F(1) + F(2)), b_ = frsp(ctx->ps1[0] * ctx->ps1[1] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = frsp(F(0) * F(3) + F(4)), b_ = frsp(ctx->ps1[0] * ctx->ps1[3] + ctx->ps1[4]); F(3) = a_; ctx->ps1[3] = b_; }
            { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
            { double a_ = frsp(F(3) + ctx->ps1[4]), b_ = frsp(ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
            ctx->f[29].u = ctx->f[0].u ^ 0x8000000000000000ull;
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        }
        FS(1, F(1) * F(30));
        FS(29, F(29) * F(30));
        cr_fcmp(ctx, 0, F(1), F(31));
        if (!CR_BIT(ctx, 1)) {
            cr_fcmp(ctx, 0, F(29), F(31));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                FS(1, F(31) - F(1));
                FS(0, F(31) - F(29));
                FS(0, F(1) / F(0));
            } else {
                LFS(0, F_65535_EA5C);
            }
        } else {
            LFS(0, F_0_EA40);
        }
        STFS(R(30) + 0, 0);
    } else {
        LFS(0, F_1_EA3C);
        STFS(R(6) + 0, 0);
    }
}

/* 0x80274630: calls PSVECMag; a 32-byte frame */
static void nsnd_74630(GM_CTX) {
    I2_FN(0x80274630u);
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    R(3) = R(1) + 8;
    { uint32_t ea_ = (R(4) + 48); psq_l(ctx, base, 1, ea_, 0, 0); }
    NV_R(31, R(6));
    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    NV_R(30, R(4));
    { uint32_t ea_ = (R(4) + 56); psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    BL(0x80274674u, PSVECMag_801C14C0);
    LFS(0, R(30) + 76);
    LFS(3, F_0_EA40);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(2, R(30) + 96);
    if (CR_BIT(ctx, 1)) {
        FS(0, F(1) - F(0));
        LFS(1, R(30) + 80);
        LFS(3, R(30) + 92);
        FS(0, F(0) / F(1));
        FS(3, F(0) * F(3));
        cr_fcmp(ctx, 0, F(3), F(2));
        if (CR_BIT(ctx, 1)) {
            ctx->f[3].u = ctx->f[2].u;
        }
    }
    STFS(R(31) + 0, 3);
}

/* 0x802746D0: calls fn_80274B90, cos; a 144-byte frame */
static void nsnd_746d0(GM_CTX) {
    I2_FN(0x802746D0u);
    ctx->f[0].u = ctx->f[1].u;
    ctx->f[1].u = ctx->f[2].u;
    ctx->f[2].u = ctx->f[0].u;
    ctx->f[30].u = ctx->f[6].u;
    ctx->f[29].u = ctx->f[5].u;
    ctx->f[28].u = ctx->f[4].u;
    ctx->f[27].u = ctx->f[3].u;
    NV_R(31, R(5));
    R(5) = R(1) + 8;
    NV_R(30, R(4));
    R(4) = R(1) + 12;
    BL(0x8027474Cu, hle_fn_80274B90);
    ctx->f[5].u = ctx->f[29].u ^ 0x8000000000000000ull;
    LFS(0, R(1) + 12);
    ctx->f[6].u = ctx->f[28].u ^ 0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(0), F(5));
    if (!CR_BIT(ctx, 0)) {
        LFS(4, F_M1_5708);
        cr_fcmp(ctx, 0, F(0), F(4));
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(0), F(6));
            if (!CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(0), F(28));
                if (!CR_BIT(ctx, 0)) {
                    LFS(3, F_1_5708);
                    cr_fcmp(ctx, 0, F(0), F(3));
                    if (!CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(0), F(29));
                        if (!CR_BIT(ctx, 0)) {
                            LFS(3, F_3_14159);
                            cr_fcmp(ctx, 0, F(29), F(3));
                            if (!CR_BIT(ctx, 2)) {
                                LFS(1, F_0_EA40);
                                FS(4, F(29) - F(3));
                                LFS(2, F_1_EA3C);
                                FS(1, F(29) * F(1));
                                FS(2, F(0) * F(2));
                                FS(0, F(1) - F(3));
                                FS(1, F(2) / F(4));
                                FS(0, F(0) / F(4));
                                FS(31, F(1) + F(0));
                            } else {
                                LFS(31, F_0_5_EA74);
                            }
                            LFS(25, F_1_EA3C);
                        } else {
                            cr_fcmp(ctx, 0, F(3), F(29));
                            LFS(31, F_1_EA3C);
                            if (!CR_BIT(ctx, 2)) {
                                LFS(1, F_0_EA40);
                                FS(4, F(3) - F(29));
                                LFS(2, F_M1_EA70);
                                FS(1, F(29) * F(1));
                                FS(2, F(0) * F(2));
                                FS(0, F(3) - F(1));
                                FS(1, F(2) / F(4));
                                FS(0, F(0) / F(4));
                                FS(25, F(1) + F(0));
                            } else {
                                LFS(25, F_0_5_EA74);
                            }
                        }
                    } else {
                        cr_fcmp(ctx, 0, F(28), F(3));
                        LFS(31, F_1_EA3C);
                        if (!CR_BIT(ctx, 2)) {
                            LFS(1, F_0_EA40);
                            FS(3, F(28) - F(3));
                            LFS(2, F_M1_EA70);
                            FS(1, F(28) * F(1));
                            FS(2, F(0) * F(2));
                            FS(0, F(1) - F(4));
                            FS(1, F(2) / F(3));
                            FS(0, F(0) / F(3));
                            FS(25, F(1) + F(0));
                        } else {
                            LFS(25, F_M0_5);
                        }
                    }
                } else {
                    cr_fcmp(ctx, 0, F(6), F(28));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(2, F_1_EA3C);
                        FS(4, F(6) - F(28));
                        LFS(1, F_M1_EA70);
                        FS(2, F(6) * F(2));
                        LFS(3, F_M2);
                        FS(1, F(28) * F(1));
                        FS(3, F(0) * F(3));
                        FS(0, F(2) - F(1));
                        FS(1, F(3) / F(4));
                        FS(0, F(0) / F(4));
                        FS(31, F(1) + F(0));
                    } else {
                        LFS(31, F_0_EA40);
                    }
                    LFS(25, F_M1_EA70);
                }
            } else {
                cr_fcmp(ctx, 0, F(4), F(6));
                LFS(31, F_M1_EA70);
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, F_0_EA40);
                    FS(4, F(4) - F(6));
                    LFS(3, F_1_EA3C);
                    FS(2, F(6) * F(1));
                    LFS(1, F_1_5708);
                    FS(3, F(0) * F(3));
                    FS(0, F(1) - F(2));
                    FS(1, F(3) / F(4));
                    FS(0, F(0) / F(4));
                    FS(25, F(1) + F(0));
                } else {
                    LFS(25, F_M0_5);
                }
            }
        } else {
            cr_fcmp(ctx, 0, F(5), F(4));
            LFS(31, F_M1_EA70);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, F_0_EA40);
                FS(3, F(5) - F(4));
                LFS(2, F_1_EA3C);
                FS(1, F(5) * F(1));
                FS(2, F(0) * F(2));
                FS(0, F(1) - F(4));
                FS(1, F(2) / F(3));
                FS(0, F(0) / F(3));
                FS(25, F(1) + F(0));
            } else {
                LFS(25, F_0_5_EA74);
            }
        }
    } else {
        LFS(2, F_M3_14159);
        cr_fcmp(ctx, 0, F(2), F(5));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, F_0_EA40);
            FS(4, F(2) - F(5));
            LFS(3, F_1_EA3C);
            FS(2, F(5) * F(1));
            LFS(1, F_3_14159);
            FS(3, F(0) * F(3));
            FS(0, F(1) - F(2));
            FS(1, F(3) / F(4));
            FS(0, F(0) / F(4));
            FS(31, F(1) + F(0));
        } else {
            LFS(31, F_M0_5);
        }
        LFS(25, F_1_EA3C);
    }
    ctx->f[1].u = ctx->f[29].u;
    BL(0x80274950u, hle_cos);
    F(26) = frsp(F(1));
    ctx->f[1].u = ctx->f[28].u;
    BL(0x8027495Cu, hle_cos);
    F(2) = frsp(F(1));
    LFS(0, F_0_5_EA74);
    ctx->f[1].u = ctx->f[29].u;
    FS(2, F(2) + F(26));
    FS(26, F(2) * F(0));
    BL(0x80274974u, hle_cos);
    F(2) = frsp(F(1));
    LFS(0, R(1) + 8);
    FS(31, F(31) * F(27));
    LFS(1, F_1_EA3C);
    FS(25, F(25) * F(27));
    ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
    FS(0, F(31) * F(0));
    FS(3, F(26) + F(2));
    STFS(R(30) + 0, 0);
    LFS(2, R(1) + 8);
    FS(3, F(26) / F(3));
    FS(0, F(1) - F(2));
    FS(2, F(25) * F(2));
    FS(0, F(3) * F(0));
    FS(0, F(2) + F(0));
    FS(0, F(1) + F(0));
    FS(0, F(30) + F(0));
    STFS(R(31) + 0, 0);
}

/* 0x80274A10: calls fn_80274B90; a 64-byte frame */
static void nsnd_74a10(GM_CTX) {
    I2_FN(0x80274A10u);
    ctx->f[0].u = ctx->f[1].u;
    ctx->f[1].u = ctx->f[2].u;
    ctx->f[2].u = ctx->f[0].u;
    ctx->f[31].u = ctx->f[3].u;
    ctx->f[30].u = ctx->f[4].u;
    NV_R(31, R(5));
    R(5) = R(1) + 8;
    NV_R(30, R(4));
    R(4) = R(1) + 12;
    BL(0x80274A5Cu, hle_fn_80274B90);
    LFS(1, F_M3_14159);
    ctx->f[6].u = ctx->f[30].u ^ 0x8000000000000000ull;
    LFS(2, F_3_14159);
    FS(5, F(1) + F(30));
    LFS(3, R(1) + 12);
    FS(7, F(2) - F(30));
    cr_fcmp(ctx, 0, F(3), F(5));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(3), F(6));
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(3), F(30));
            if (!CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(3), F(7));
                if (!CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(7), F(2));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, F_0_EA40);
                        FS(4, F(7) - F(2));
                        LFS(1, F_1_EA3C);
                        FS(0, F(7) * F(0));
                        FS(1, F(3) * F(1));
                        FS(0, F(0) - F(2));
                        FS(1, F(1) / F(4));
                        FS(0, F(0) / F(4));
                        FS(2, F(1) + F(0));
                    } else {
                        LFS(2, F_0_5_EA74);
                    }
                } else {
                    LFS(2, F_1_EA3C);
                }
            } else {
                cr_fcmp(ctx, 0, F(6), F(30));
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, F_1_EA3C);
                    FS(4, F(6) - F(30));
                    LFS(0, F_M1_EA70);
                    FS(1, F(6) * F(1));
                    LFS(2, F_M2);
                    FS(0, F(30) * F(0));
                    FS(2, F(3) * F(2));
                    FS(0, F(1) - F(0));
                    FS(1, F(2) / F(4));
                    FS(0, F(0) / F(4));
                    FS(2, F(1) + F(0));
                } else {
                    LFS(2, F_0_EA40);
                }
            }
        } else {
            LFS(2, F_M1_EA70);
        }
    } else {
        cr_fcmp(ctx, 0, F(1), F(5));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, F_0_EA40);
            FS(4, F(1) - F(5));
            LFS(1, F_1_EA3C);
            FS(0, F(5) * F(0));
            FS(1, F(3) * F(1));
            FS(0, F(2) - F(0));
            FS(1, F(1) / F(4));
            FS(0, F(0) / F(4));
            FS(2, F(1) + F(0));
        } else {
            LFS(2, F_M0_5);
        }
    }
    FS(2, F(2) * F(31));
    LFS(1, R(1) + 8);
    LFS(0, F_0_EA40);
    FS(1, F(2) * F(1));
    STFS(R(30) + 0, 1);
    STFS(R(31) + 0, 0);
}

/* 0x80274B90: calls PSVECMag, atan2; a 80-byte frame */
static void nsnd_74b90(GM_CTX) {
    I2_FN(0x80274B90u);
    LFS(0, F_0_EA40);
    cr_fcmp(ctx, 0, F(0), F(1));
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 8);
        LFS(1, R(3) + 0);
        R(3) = R(1) + 8;
        STFS(R(1) + 8, 1);
        STFS(R(1) + 12, 0);
        STFS(R(1) + 16, 2);
        BL(0x80274C04u, PSVECMag_801C14C0);
        cr_fcmp(ctx, 0, F(1), F(31));
        if (CR_BIT(ctx, 1)) {
            FS(2, F(31) / F(1));
            LFS(1, R(1) + 8);
            LFS(0, R(1) + 16);
            FS(1, F(1) * F(2));
            FS(0, F(0) * F(2));
            STFS(R(1) + 8, 1);
            STFS(R(1) + 16, 0);
        }
        R(3) = R(1) + 8;
        BL(0x80274C30u, PSVECMag_801C14C0);
        LFS(2, R(29) + 0);
        LFS(0, R(29) + 8);
        FS(3, F(2) * F(1));
        LFS(2, F_0_EA40);
        FS(0, F(0) * F(1));
        STFS(R(1) + 24, 2);
        FS(1, F(3) / F(30));
        STFS(R(1) + 20, 1);
        FS(0, F(0) / F(30));
        STFS(R(1) + 28, 0);
    } else {
        STFS(R(1) + 28, 0);
        STFS(R(1) + 24, 0);
        STFS(R(1) + 20, 0);
    }
    LFS(0, R(1) + 28);
    LFS(1, R(1) + 20);
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    BL(0x80274C68u, atan2_802E8610);
    F(0) = frsp(F(1));
    R(3) = R(1) + 20;
    STFS(R(30) + 0, 0);
    BL(0x80274C78u, PSVECMag_801C14C0);
    FS(0, F(1) / F(31));
    STFS(R(31) + 0, 0);
}

/* 0x80274CE0: calls fn_802741E0, fn_80274320, fn_80274480, fn_80274630; a 96-byte frame */
static void nsnd_74ce0(GM_CTX) {
    I2_FN(0x80274CE0u);
    R(0) = R(7) & 0x1u;
    CR0(ctx, R(0));
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(5));
    NV_R(31, R(8));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_EA8C);
        STFS(R(8) + 0, 0);
    }
    R(0) = R(7) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(4) + 28);
        R(0) = (uint32_t)-(int32_t)R(0);
        gm_set_u32(R(8) + 32, R(0));
    }
    R(0) = gm_u32(R(4) + 12);
    if (CMPU(R(0), 0x1u) > 0) {
        R(0) = -23;
        R(7) = R(7) &R(0);
    }
    NV_R(25, R(7) & 0x9u);
    CR0(ctx, R(25));
    NV_R(27, gm_u32(R(4) + 16));
    NV_R(17, R(4) + 16);
    NV_R(24, R(7) & 0x1u);
    NV_R(23, R(7) & 0x8u);
    NV_R(22, R(7) & 0x6u);
    NV_R(21, R(7) & 0x2u);
    NV_R(20, R(7) & 0x4u);
    NV_R(19, R(7) & 0x10u);
    NV_R(18, R(7) & 0x20u);
    for (;;) {
        if (CMPU(R(27), R(17)) != 0) {
            GM_LOOP();
            cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
            NV_R(26, R(27) - 100);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29);
                R(4) = R(26);
                R(5) = R(30);
                R(6) = R(1) + 28;
                R(7) = R(1) + 24;
                BL(0x80274D8Cu, hle_fn_802741E0);
                if (CMPS(R(24), 0) != 0) {
                    LFS(1, R(31) + 0);
                    LFS(0, R(1) + 28);
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 0)) {
                        ctx->f[1].u = ctx->f[0].u;
                    }
                    STFS(R(31) + 0, 1);
                }
                if (CMPS(R(23), 0) != 0) {
                    R(3) = gm_u32(R(1) + 24);
                    R(0) = gm_u32(R(31) + 32);
                    if (CMPS(R(3), R(0)) < 0) {
                        R(3) = R(0);
                    }
                    gm_set_u32(R(31) + 32, R(3));
                }
            }
            if (CMPS(R(22), 0) != 0) {
                R(3) = R(29);
                R(4) = R(26);
                R(5) = R(30);
                R(6) = R(28) + 4;
                R(7) = R(1) + 20;
                R(8) = R(1) + 16;
                BL(0x80274DF4u, hle_fn_80274320);
                if (CMPS(R(21), 0) != 0) {
                    LFS(0, R(1) + 20);
                    STFS(R(31) + 8, 0);
                }
                if (CMPS(R(20), 0) != 0) {
                    LFS(0, R(1) + 16);
                    STFS(R(31) + 12, 0);
                }
            }
            if (CMPS(R(19), 0) != 0) {
                R(3) = R(29);
                R(4) = R(26);
                R(5) = R(30);
                R(6) = R(1) + 12;
                BL(0x80274E30u, hle_fn_80274480);
                LFS(0, R(1) + 12);
                STFS(R(31) + 4, 0);
            }
            if (CMPS(R(18), 0) != 0) {
                R(3) = R(29);
                R(4) = R(26);
                R(5) = R(30);
                R(6) = R(1) + 8;
                BL(0x80274E54u, hle_fn_80274630);
                R(0) = gm_u32(R(29) + 40);
                gm_set_u32(R(31) + 28, R(0));
                LFS(1, R(31) + 24);
                LFS(0, R(1) + 8);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 1)) {
                    ctx->f[1].u = ctx->f[0].u;
                }
                STFS(R(31) + 24, 1);
            }
            NV_R(27, gm_u32(R(27) + 0));
        } else {
            R(11) = R(1) + 96;
            return;
        }
    }
}

/* 0x80274EA0: virtual calls */
static void nsnd_74ea0(GM_CTX) {
    R(9) = gm_u32(R(5) + 24);
    R(7) = 31;
    R(0) = R(9) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(7) = 30;
    }
    R(0) = R(9) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(7) = R(7) & 0xFFFFFFFDu;
    }
    R(0) = R(9) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(7) = R(7) & 0xFFFFFFFBu;
    }
    R(0) = R(9) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(7) = R(7) & 0xFFFFFFF7u;
    }
    R(0) = gm_u8(R(5) + 30);
    if (CMPS(R(0), 0) == 0) {
        R(7) = R(7) & 0xFFFFFFEFu;
    }
    R(0) = R(9) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(7) = R(7) | 0x20u;
    }
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80274F10: virtual calls; a 144-byte frame */
static void nsnd_74f10(GM_CTX) {
    I2_FN(0x80274F10u);
    R(7) = 0x1000000u;
    R(7) = R(7) + 8;
    R(0) = gm_u32(R(5) + 24);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(7) = R(7) & 0xFFFFFFF7u;
    }
    R(9) = R(1) + 72;
    R(8) = R(1) + 144;
    LFS(0, F_0_EA8C);
    cr_cmp_u(ctx, 0, R(9), R(8));
    LFS(1, F_1_EA90);
    R(0) = 0;
    STFS(R(1) + 8, 1);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 0);
    STFS(R(1) + 20, 0);
    STFS(R(1) + 24, 0);
    STFS(R(1) + 28, 0);
    STFS(R(1) + 32, 0);
    gm_set_u32(R(1) + 36, R(0));
    gm_set_u32(R(1) + 40, R(0));
    gm_set_u32(R(1) + 44, R(0));
    STFS(R(1) + 48, 1);
    STFS(R(1) + 52, 1);
    STFS(R(1) + 56, 0);
    STFS(R(1) + 60, 0);
    STFS(R(1) + 64, 0);
    STFS(R(1) + 68, 0);
    if (CR_BIT(ctx, 0)) {
        R(8) = R(8) + 23;
        R(0) = 24;
        R(8) = R(8) - R(9);
        R(8) = divwu(R(8), R(0));
        ctx->ctr = R(8);
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                STFS(R(9) + 0, 1);
                STFS(R(9) + 4, 1);
                STFS(R(9) + 8, 0);
                STFS(R(9) + 12, 0);
                STFS(R(9) + 16, 0);
                STFS(R(9) + 20, 0);
                R(9) = R(9) + 24;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
        }
    }
    R(12) = gm_u32(R(3) + 0);
    R(8) = R(1) + 8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x80274FDCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(R(1) + 40);
}

/* 0x80274FF0: a leaf */
static void nsnd_74ff0(GM_CTX) {
    R(3) = 1;
}

/* 0x80275000: calls __dl__FPv; a 16-byte frame */
static void nsnd_75000(GM_CTX) {
    I2_FN(0x80275000u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80275028u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802751F0: virtual calls */
static void nsnd_751f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(12) = R(3);
    R(9) = R(4);
    R(11) = R(5);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(10) = R(6);
    R(8) = R(7);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        R(4) = R(12);
        R(12) = gm_u32(R(3) + 0);
        R(5) = R(9);
        R(6) = R(11);
        R(7) = R(10);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80275240: virtual calls */
static void nsnd_75240(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(8) = R(3);
    R(7) = R(4);
    R(6) = R(5);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        R(4) = R(8);
        R(12) = gm_u32(R(3) + 0);
        R(5) = R(7);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80275280: virtual calls */
static void nsnd_75280(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(8) = R(3);
    R(7) = R(4);
    R(6) = R(5);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = 1;
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        R(4) = R(8);
        R(12) = gm_u32(R(3) + 0);
        R(5) = R(7);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x802752C0: calls fn_8026DAA0; a 16-byte frame */
static void nsnd_752c0(GM_CTX) {
    I2_FN(0x802752C0u);
    if (CMPU(R(4), 0x28u) == 0) {
        R(3) = R(3) + 8;
        BL(0x802752E4u, hle_fn_8026DAA0);
        if (CMPS(R(3), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(5) = 0;
                gm_set_u32(R(3) + 24, R(5));
                R(4) = 1;
                R(0) = 128;
                gm_set_u8(R(3) + 28, R(4));
                gm_set_u8(R(3) + 29, R(0));
                gm_set_u8(R(3) + 30, R(5));
                gm_set_u32(R(3) + 32, R(5));
                gm_set_u32(R(3) + 36, R(5));
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80275330: calls fn_8026DB00 */
static void nsnd_75330(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 8;
        hle_fn_8026DB00(ctx, base);
    }
}

/* 0x80275350: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void nsnd_75350(GM_CTX) {
    I2_FN(0x80275350u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0xCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80275384u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80275394u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802753C0: calls fn_80275330 */
static void nsnd_753c0(GM_CTX) {
    R(3) = R(3) - 4;
    hle_fn_80275330(ctx, base);
}

/* 0x802753D0: calls fn_802752C0 */
static void nsnd_753d0(GM_CTX) {
    R(3) = R(3) - 4;
    hle_fn_802752C0(ctx, base);
}

/* 0x802753E0: calls fn_80275350 */
static void nsnd_753e0(GM_CTX) {
    R(3) = R(3) - 4;
    hle_fn_80275350(ctx, base);
}

/* ================================================================== nw4r::snd::SoundActor (by address: the last named function at or before) */

/* 0x80275560 nw4r::snd::SoundActor::GetPlayingSoundCount: a leaf */
static void nsnd_nw4r_snd_SoundActor_GetPlayingSoundCount(GM_CTX) {
    R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 8);
}

/* 0x802755B0 nw4r::snd::SoundActor::detail_SetupSoundWithAmbientInfo: calls fn_80278AD0 */
static void nsnd_nw4r_snd_SoundActor_detail_SetupSoundWithAmbientInfo(GM_CTX) {
    R(0) = R(3);
    R(3) = gm_u32(R(3) + 4);
    R(9) = R(6);
    R(6) = R(7);
    R(8) = gm_u8(R(8) + 0);
    R(7) = R(0);
    hle_fn_80278AD0(ctx, base);
}

/* 0x80275610 nw4r::snd::SoundActor::detail_ConvertLabelStringToSoundId: virtual calls */
static void nsnd_nw4r_snd_SoundActor_detail_ConvertLabelStringToSoundId(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 8);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80275630: calls fn_80275730 */
static void nsnd_75630(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    hle_fn_80275730(ctx, base);
}

/* 0x80275670: calls __dl__FPv; a 16-byte frame */
static void nsnd_75670(GM_CTX) {
    I2_FN(0x80275670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80275698u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802756E0: a leaf */
static void nsnd_756e0(GM_CTX) {
    R(4) = 0;
    R(0) = 47;
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u8(R(3) + 8, R(0));
    gm_set_u8(R(3) + 9, R(4));
}

/* 0x80275730: calls fn_80276E00 */
static void nsnd_75730(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    R(5) = R(4);
    R(4) = gm_u32(R(3) + 52);
    hle_fn_80276E00(ctx, base);
}

/* 0x80275750: calls fn_80276E00 */
static void nsnd_75750(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    R(5) = R(4);
    R(4) = gm_u32(R(3) + 60);
    hle_fn_80276E00(ctx, base);
}

/* ================================================================== nw4r::snd::SoundArchive (by address: the last named function at or before) */

/* 0x80275780 nw4r::snd::SoundArchive::ReadSoundInfo: calls fn_80275FD0 */
static void nsnd_nw4r_snd_SoundArchive_ReadSoundInfo(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    hle_fn_80275FD0(ctx, base);
}

/* 0x80275EE0: calls fn_80283A60; a 16-byte frame */
static void nsnd_75ee0(GM_CTX) {
    I2_FN(0x80275EE0u);
    R(5) = gm_u32(R(3) + 40);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = gm_u8(R(5) + 0);
    R(4) = gm_u32(R(5) + 4);
    BL(0x80275F0Cu, hle_fn_80283A60);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        if (CMPU(R(31), R(0)) < 0) {
            R(0) = gm_u16(R(30) + 6);
            if (CMPU(R(0), 0x101u) < 0) {
                R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
                R(3) = R(3) + R(0);
                R(0) = gm_u8(R(3) + 5);
            } else {
                R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
                R(5) = gm_u32(R(30) + 40);
                R(4) = R(3) + R(0);
                R(3) = gm_u8(R(4) + 4);
                R(4) = gm_u32(R(4) + 8);
                BL(0x80275F54u, hle_fn_80283A60);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(3) + 22);
                } else {
                    R(3) = 0;
                    return;
                }
            }
            if (CMPS(R(0), 1) == 0) {
                R(3) = 1;
            } else {
                if (CMPS(R(0), 2) == 0) {
                    R(3) = 2;
                } else {
                    if (CMPS(R(0), 3) == 0) {
                        R(3) = 3;
                    } else {
                        R(3) = 0;
                    }
                }
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80275FD0: calls fn_80283A60; a 32-byte frame */
static void nsnd_75fd0(GM_CTX) {
    I2_FN(0x80275FD0u);
    R(6) = gm_u32(R(3) + 40);
    NV_R(31, R(5));
    R(5) = R(6);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u8(R(6) + 0);
    R(4) = gm_u32(R(6) + 4);
    BL(0x80276008u, hle_fn_80283A60);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        if (CMPU(R(30), R(0)) < 0) {
            R(0) = gm_u16(R(29) + 6);
            if (CMPU(R(0), 0x101u) < 0) {
                R(4) = rotl32(R(30), 3) & 0xFFFFFFF8u;
                R(0) = gm_u32(R(29) + 40);
                R(3) = R(3) + R(4);
                R(3) = gm_u32(R(3) + 8);
                R(3) = R(3) + R(0);
            } else {
                R(0) = rotl32(R(30), 3) & 0xFFFFFFF8u;
                R(5) = gm_u32(R(29) + 40);
                R(4) = R(3) + R(0);
                R(3) = gm_u8(R(4) + 4);
                R(4) = gm_u32(R(4) + 8);
                BL(0x80276050u, hle_fn_80283A60);
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 4);
        gm_set_u32(R(31) + 0, R(0));
        R(0) = gm_u16(R(29) + 6);
        R(4) = gm_u32(R(3) + 8);
        gm_set_u32(R(31) + 4, R(4));
        cr_cmp_u(ctx, 0, R(0), 0x102u);
        R(0) = gm_u8(R(3) + 42);
        gm_set_u32(R(31) + 8, R(0));
        R(0) = gm_u8(R(3) + 21);
        gm_set_u32(R(31) + 12, R(0));
        R(0) = gm_u8(R(3) + 20);
        gm_set_u32(R(31) + 16, R(0));
        R(0) = gm_u8(R(3) + 23);
        gm_set_u32(R(31) + 20, R(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            R(0) = 0;
            gm_set_u32(R(31) + 24, R(3));
            gm_set_u32(R(31) + 28, R(0));
        } else {
            R(0) = gm_u8(R(3) + 40);
            gm_set_u32(R(31) + 24, R(0));
            R(0) = gm_u8(R(3) + 41);
            gm_set_u32(R(31) + 28, R(0));
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80276210: calls fn_80275EE0, fn_80276F50, fn_80283A60; a 32-byte frame */
static void nsnd_76210(GM_CTX) {
    I2_FN(0x80276210u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80276238u, hle_fn_80275EE0);
    if (CMPS(R(3), 1) == 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(1) + 8;
        BL(0x80276258u, hle_fn_80276F50);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u8(R(1) + 8);
            R(4) = gm_u32(R(1) + 12);
            R(5) = gm_u32(R(29) + 40);
            BL(0x80276278u, hle_fn_80283A60);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 0, R(0));
        R(0) = gm_u32(R(3) + 4);
        gm_set_u32(R(31) + 4, R(0));
        R(0) = gm_u8(R(3) + 12);
        gm_set_u32(R(31) + 12, R(0));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(31) + 8, R(0));
        R(0) = gm_u16(R(29) + 6);
        if (CMPU(R(0), 0x103u) < 0) {
            R(0) = 0;
            gm_set_u8(R(31) + 16, R(0));
        } else {
            R(3) = gm_u8(R(3) + 13);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            gm_set_u8(R(31) + 16, R(0));
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x802764F0: calls fn_80283A60; a 32-byte frame */
static void nsnd_764f0(GM_CTX) {
    I2_FN(0x802764F0u);
    R(6) = gm_u32(R(3) + 40);
    NV_R(31, R(5));
    R(5) = R(6);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u8(R(6) + 8);
    R(4) = gm_u32(R(6) + 12);
    BL(0x80276528u, hle_fn_80283A60);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        if (CMPU(R(30), R(0)) < 0) {
            R(0) = rotl32(R(30), 3) & 0xFFFFFFF8u;
            R(5) = gm_u32(R(29) + 40);
            R(4) = R(3) + R(0);
            R(3) = gm_u8(R(4) + 4);
            R(4) = gm_u32(R(4) + 8);
            BL(0x80276564u, hle_fn_80283A60);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 4);
        R(3) = 1;
        gm_set_u32(R(31) + 0, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x802770D0: calls OSLockMutex, fn_80275A80, OSUnlockMutex, fn_80275800, fn_80275BA0; virtual
 * calls; a 80-byte frame */
static void nsnd_770d0(GM_CTX) {
    I2_FN(0x802770D0u);
    NV_R(31, R(3));
    NV_R(26, R(4));
    NV_R(25, R(5));
    NV_R(23, R(6));
    NV_R(24, R(7));
    BL(0x802770FCu, OSLockMutex_801B2E60);
    R(3) = gm_u32(R(31) + 24);
    R(4) = R(26);
    R(5) = R(31) + 28;
    R(6) = 512;
    BL(0x80277110u, hle_fn_80275A80);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 80);
        ctx->ctr = R(12);
        ctx->lr = 0x80277150u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            ctx->lr = 0x8027716Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(29) + 0);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 64);
                ctx->ctr = R(12);
                ctx->lr = 0x802771B4u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(25) + 0);
                R(4) = R(3);
                R(3) = R(25);
                R(12) = gm_u32(R(12) + 12);
                ctx->ctr = R(12);
                ctx->lr = 0x802771CCu; ppc_call_indirect(ctx, base, ctx->ctr);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(27, R(3));
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                    gm_set_u32(R(31) + 540, R(29));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(29) + 0);
                        R(3) = R(29);
                        NV_R(28, R(27));
                        R(12) = gm_u32(R(12) + 64);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80277294u; ppc_call_indirect(ctx, base, ctx->ctr);
                        NV_R(30, R(3));
                        for (;;) {
                            if (CMPS(R(30), 0) != 0) {
                                GM_LOOP();
                                cr_cmp_u(ctx, 0, R(24), R(30));
                                R(3) = R(29);
                                R(4) = R(28);
                                R(5) = R(24);
                                if (CR_BIT(ctx, 1)) {
                                    R(5) = R(30);
                                }
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 20);
                                ctx->ctr = R(12);
                                ctx->lr = 0x802772C4u; ppc_call_indirect(ctx, base, ctx->ctr);
                                if (CMPS(R(3), 0) >= 0) {
                                    if (CMPU(R(30), R(3)) <= 0) {
                                        NV_R(30, 0);
                                    } else {
                                        NV_R(30, R(30) - R(3));
                                        NV_R(28, R(28) + R(3));
                                    }
                                } else {
                                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                                    R(0) = 0;
                                    gm_set_u32(R(31) + 540, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(29) + 0);
                                        R(3) = R(29);
                                        R(12) = gm_u32(R(12) + 16);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x802772F0u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                    R(3) = R(31);
                                    BL(0x802772F8u, OSUnlockMutex_801B2F40);
                                    R(3) = 0;
                                    R(11) = R(1) + 80;
                                    return;
                                }
                            } else {
                                break;
                            }
                        }
                    } else {
                        R(12) = gm_u32(R(29) + 0);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 64);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80277224u; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(12) = gm_u32(R(29) + 0);
                        R(5) = R(3);
                        R(3) = R(29);
                        R(4) = R(27);
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80277240u; ppc_call_indirect(ctx, base, ctx->ctr);
                        if (CMPS(R(3), 0) < 0) {
                            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                            R(0) = 0;
                            gm_set_u32(R(31) + 540, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(12) = gm_u32(R(29) + 0);
                                R(3) = R(29);
                                R(12) = gm_u32(R(12) + 16);
                                ctx->ctr = R(12);
                                ctx->lr = 0x8027726Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                            }
                            R(3) = R(31);
                            BL(0x80277274u, OSUnlockMutex_801B2F40);
                            R(3) = 0;
                            R(11) = R(1) + 80;
                            return;
                        }
                    }
                    NV_R(30, 0);
                    gm_set_u32(R(31) + 540, R(30));
                    R(3) = gm_u32(R(31) + 24);
                    R(4) = R(26);
                    R(5) = R(1) + 8;
                    BL(0x80277338u, hle_fn_80275800);
                    if (CMPS(R(3), 0) != 0) {
                        do {
                            R(0) = gm_u32(R(1) + 28);
                            if (CMPS(R(0), 0) == 0) {
                                if (CMPS(R(23), 0) != 0) {
                                    gm_set_u32(R(23) + 0, R(30));
                                }
                            } else {
                                R(3) = gm_u32(R(31) + 24);
                                R(4) = R(26);
                                R(5) = R(31) + 28;
                                R(6) = 512;
                                BL(0x8027738Cu, hle_fn_80275BA0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                NV_R(28, R(3));
                                if (!CR_BIT(ctx, 2)) {
                                    R(12) = gm_u32(R(3) + 0);
                                    R(12) = gm_u32(R(12) + 80);
                                    ctx->ctr = R(12);
                                    ctx->lr = 0x802773E8u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(12) = gm_u32(R(28) + 0);
                                        R(3) = R(28);
                                        R(12) = gm_u32(R(12) + 44);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x80277404u; ppc_call_indirect(ctx, base, ctx->ctr);
                                        if (CMPS(R(3), 0) != 0) {
                                            R(12) = gm_u32(R(28) + 0);
                                            R(3) = R(28);
                                            R(12) = gm_u32(R(12) + 64);
                                            ctx->ctr = R(12);
                                            ctx->lr = 0x80277468u; ppc_call_indirect(ctx, base, ctx->ctr);
                                            R(12) = gm_u32(R(25) + 0);
                                            R(4) = R(3);
                                            R(3) = R(25);
                                            R(12) = gm_u32(R(12) + 12);
                                            ctx->ctr = R(12);
                                            ctx->lr = 0x80277480u; ppc_call_indirect(ctx, base, ctx->ctr);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                            NV_R(26, R(3));
                                            if (!CR_BIT(ctx, 2)) {
                                                cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                                                gm_set_u32(R(31) + 540, R(28));
                                                if (!CR_BIT(ctx, 2)) {
                                                    R(12) = gm_u32(R(28) + 0);
                                                    R(3) = R(28);
                                                    NV_R(30, R(26));
                                                    R(12) = gm_u32(R(12) + 64);
                                                    ctx->ctr = R(12);
                                                    ctx->lr = 0x8027757Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                                                    NV_R(25, R(3));
                                                    for (;;) {
                                                        if (CMPS(R(25), 0) != 0) {
                                                            GM_LOOP();
                                                            cr_cmp_u(ctx, 0, R(24), R(25));
                                                            R(3) = R(28);
                                                            R(4) = R(30);
                                                            R(5) = R(24);
                                                            if (CR_BIT(ctx, 1)) {
                                                                R(5) = R(25);
                                                            }
                                                            R(12) = gm_u32(R(3) + 0);
                                                            R(12) = gm_u32(R(12) + 20);
                                                            ctx->ctr = R(12);
                                                            ctx->lr = 0x802775ACu; ppc_call_indirect(ctx, base, ctx->ctr);
                                                            if (CMPS(R(3), 0) >= 0) {
                                                                if (CMPU(R(25), R(3)) <= 0) {
                                                                    NV_R(25, 0);
                                                                } else {
                                                                    NV_R(25, R(25) - R(3));
                                                                    NV_R(30, R(30) + R(3));
                                                                }
                                                            } else {
                                                                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                                                                R(0) = 0;
                                                                gm_set_u32(R(31) + 540, R(0));
                                                                if (!CR_BIT(ctx, 2)) {
                                                                    R(12) = gm_u32(R(28) + 0);
                                                                    R(3) = R(28);
                                                                    R(12) = gm_u32(R(12) + 16);
                                                                    ctx->ctr = R(12);
                                                                    ctx->lr = 0x802775D8u; ppc_call_indirect(ctx, base, ctx->ctr);
                                                                }
                                                                if (CMPS(R(29), 0) != 0) {
                                                                    R(12) = gm_u32(R(29) + 0);
                                                                    R(3) = R(29);
                                                                    R(12) = gm_u32(R(12) + 16);
                                                                    ctx->ctr = R(12);
                                                                    ctx->lr = 0x802775F4u; ppc_call_indirect(ctx, base, ctx->ctr);
                                                                }
                                                                R(3) = R(31);
                                                                BL(0x802775FCu, OSUnlockMutex_801B2F40);
                                                                R(3) = 0;
                                                                R(11) = R(1) + 80;
                                                                return;
                                                            }
                                                        } else {
                                                            break;
                                                        }
                                                    }
                                                } else {
                                                    R(12) = gm_u32(R(28) + 0);
                                                    R(3) = R(28);
                                                    R(12) = gm_u32(R(12) + 64);
                                                    ctx->ctr = R(12);
                                                    ctx->lr = 0x802774F4u; ppc_call_indirect(ctx, base, ctx->ctr);
                                                    R(12) = gm_u32(R(28) + 0);
                                                    R(5) = R(3);
                                                    R(3) = R(28);
                                                    R(4) = R(26);
                                                    R(12) = gm_u32(R(12) + 20);
                                                    ctx->ctr = R(12);
                                                    ctx->lr = 0x80277510u; ppc_call_indirect(ctx, base, ctx->ctr);
                                                    if (CMPS(R(3), 0) < 0) {
                                                        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                                                        gm_set_u32(R(31) + 540, R(30));
                                                        if (!CR_BIT(ctx, 2)) {
                                                            R(12) = gm_u32(R(28) + 0);
                                                            R(3) = R(28);
                                                            R(12) = gm_u32(R(12) + 16);
                                                            ctx->ctr = R(12);
                                                            ctx->lr = 0x80277538u; ppc_call_indirect(ctx, base, ctx->ctr);
                                                        }
                                                        if (CMPS(R(29), 0) != 0) {
                                                            R(12) = gm_u32(R(29) + 0);
                                                            R(3) = R(29);
                                                            R(12) = gm_u32(R(12) + 16);
                                                            ctx->ctr = R(12);
                                                            ctx->lr = 0x80277554u; ppc_call_indirect(ctx, base, ctx->ctr);
                                                        }
                                                        R(3) = R(31);
                                                        BL(0x8027755Cu, OSUnlockMutex_801B2F40);
                                                        R(3) = 0;
                                                        R(11) = R(1) + 80;
                                                        return;
                                                    }
                                                }
                                                cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
                                                R(0) = 0;
                                                gm_set_u32(R(31) + 540, R(0));
                                                if (!CR_BIT(ctx, 2)) {
                                                    gm_set_u32(R(23) + 0, R(26));
                                                }
                                                if (CMPS(R(28), 0) == 0) {
                                                    break;
                                                } else {
                                                    R(12) = gm_u32(R(28) + 0);
                                                    R(3) = R(28);
                                                    R(12) = gm_u32(R(12) + 16);
                                                    ctx->ctr = R(12);
                                                    ctx->lr = 0x80277654u; ppc_call_indirect(ctx, base, ctx->ctr);
                                                    break;
                                                }
                                            } else {
                                                if (CMPS(R(28), 0) != 0) {
                                                    R(12) = gm_u32(R(28) + 0);
                                                    R(3) = R(28);
                                                    R(12) = gm_u32(R(12) + 16);
                                                    ctx->ctr = R(12);
                                                    ctx->lr = 0x802774A8u; ppc_call_indirect(ctx, base, ctx->ctr);
                                                }
                                                if (CMPS(R(29), 0) != 0) {
                                                    R(12) = gm_u32(R(29) + 0);
                                                    R(3) = R(29);
                                                    R(12) = gm_u32(R(12) + 16);
                                                    ctx->ctr = R(12);
                                                    ctx->lr = 0x802774C4u; ppc_call_indirect(ctx, base, ctx->ctr);
                                                }
                                                R(3) = R(31);
                                                BL(0x802774CCu, OSUnlockMutex_801B2F40);
                                                R(3) = 0;
                                                R(11) = R(1) + 80;
                                                return;
                                            }
                                        }
                                    }
                                    if (CMPS(R(28), 0) != 0) {
                                        R(12) = gm_u32(R(28) + 0);
                                        R(3) = R(28);
                                        R(12) = gm_u32(R(12) + 16);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x80277428u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                    if (CMPS(R(29), 0) != 0) {
                                        R(12) = gm_u32(R(29) + 0);
                                        R(3) = R(29);
                                        R(12) = gm_u32(R(12) + 16);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x80277444u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                    R(3) = R(31);
                                    BL(0x8027744Cu, OSUnlockMutex_801B2F40);
                                    R(3) = 0;
                                    R(11) = R(1) + 80;
                                    return;
                                } else {
                                    if (!CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(3) + 0);
                                        R(12) = gm_u32(R(12) + 16);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x802773ACu; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                    if (CMPS(R(29), 0) != 0) {
                                        R(12) = gm_u32(R(29) + 0);
                                        R(3) = R(29);
                                        R(12) = gm_u32(R(12) + 16);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x802773C8u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                    R(3) = R(31);
                                    BL(0x802773D0u, OSUnlockMutex_801B2F40);
                                    R(3) = 0;
                                    R(11) = R(1) + 80;
                                    return;
                                }
                            }
                        } while (0);
                        if (CMPS(R(29), 0) != 0) {
                            R(12) = gm_u32(R(29) + 0);
                            R(3) = R(29);
                            R(12) = gm_u32(R(12) + 16);
                            ctx->ctr = R(12);
                            ctx->lr = 0x80277680u; ppc_call_indirect(ctx, base, ctx->ctr);
                        }
                        R(3) = R(31);
                        BL(0x80277688u, OSUnlockMutex_801B2F40);
                        R(3) = R(27);
                        R(11) = R(1) + 80;
                        return;
                    } else {
                        if (CMPS(R(29), 0) != 0) {
                            R(12) = gm_u32(R(29) + 0);
                            R(3) = R(29);
                            R(12) = gm_u32(R(12) + 16);
                            ctx->ctr = R(12);
                            ctx->lr = 0x8027735Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                        }
                        R(3) = R(31);
                        BL(0x80277364u, OSUnlockMutex_801B2F40);
                        R(3) = 0;
                        R(11) = R(1) + 80;
                        return;
                    }
                } else {
                    if (CMPS(R(29), 0) != 0) {
                        R(12) = gm_u32(R(29) + 0);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802771F4u; ppc_call_indirect(ctx, base, ctx->ctr);
                    }
                    R(3) = R(31);
                    BL(0x802771FCu, OSUnlockMutex_801B2F40);
                    R(3) = 0;
                    R(11) = R(1) + 80;
                    return;
                }
            }
        }
        if (CMPS(R(29), 0) != 0) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x80277190u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = R(31);
        BL(0x80277198u, OSUnlockMutex_801B2F40);
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x80277130u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = R(31);
        BL(0x80277138u, OSUnlockMutex_801B2F40);
        R(3) = 0;
    }
    R(11) = R(1) + 80;
}

/* 0x802777D0: calls __dl__FPv; a 16-byte frame */
static void nsnd_777d0(GM_CTX) {
    I2_FN(0x802777D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802777F8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80277810: calls __dl__FPv; a 16-byte frame */
static void nsnd_77810(GM_CTX) {
    I2_FN(0x80277810u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80277838u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802779D0: calls fn_80268C60, fn_80268D80, nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a
 * 16-byte frame */
static void nsnd_779d0(GM_CTX) {
    I2_FN(0x802779D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034F0F8);
        R(4) = VT_8034F0F8;
        gm_set_u32(R(3) + 8, R(4));
        R(0) = R(4) + 20;
        gm_set_u32(R(3) + 12, R(0));
        BL(0x80277A0Cu, hle_fn_80268C60);
        R(4) = R(30);
        BL(0x80277A14u, hle_fn_80268D80);
        { uint32_t a_ = R(30); R(0) = a_ + 0x94u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x4u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80277A2Cu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
            }
        }
        { uint32_t a_ = R(30); R(0) = a_ + 0x6Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x4u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80277A44u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
            }
        }
        { uint32_t a_ = R(30); R(0) = a_ + 0x44u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x4u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80277A5Cu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80277A6Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80277BC0: calls fn_8027A670, fn_8027BC70, OSLockMutex, fn_8026D9B0, OSUnlockMutex, fn_8026F630;
 * a 32-byte frame */
static void nsnd_77bc0(GM_CTX) {
    I2_FN(0x80277BC0u);
    R(0) = 0;
    gm_set_u32(R(3) + 16, R(0));
    NV_R(27, R(3));
    NV_R(29, 0);
    gm_set_u32(R(3) + 20, R(0));
    NV_R(28, 0);
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 28, R(0));
    gm_set_u32(R(3) + 48, R(0));
    for (;;) {
        R(0) = gm_u32(R(27) + 60);
        if (CMPU(R(29), R(0)) < 0) {
            GM_LOOP();
            R(0) = gm_u32(R(27) + 64);
            R(4) = -1;
            R(3) = R(0) + R(28);
            BL(0x80277C0Cu, hle_fn_8027A670);
            NV_R(28, R(28) + 100);
            NV_R(29, R(29) + 1);
        } else {
            break;
        }
    }
    NV_R(30, 0);
    gm_set_u32(R(27) + 60, R(30));
    R(3) = R(27) + 200;
    gm_set_u32(R(27) + 64, R(30));
    BL(0x80277C34u, hle_fn_8027BC70);
    NV_R(28, gm_u32(R(27) + 228));
    if (CMPS(R(28), 0) != 0) {
        NV_R(31, R(27) + 84);
        NV_R(29, gm_u32(R(27) + 232));
        R(3) = R(31);
        BL(0x80277C50u, OSLockMutex_801B2E60);
        R(4) = R(28);
        R(5) = R(29);
        R(3) = R(27) + 68;
        BL(0x80277C60u, hle_fn_8026D9B0);
        R(3) = R(31);
        BL(0x80277C68u, OSUnlockMutex_801B2F40);
        NV_R(31, R(27) + 124);
        NV_R(28, gm_u32(R(27) + 232));
        NV_R(29, gm_u32(R(27) + 228));
        R(3) = R(31);
        BL(0x80277C7Cu, OSLockMutex_801B2E60);
        R(4) = R(29);
        R(5) = R(28);
        R(3) = R(27) + 108;
        BL(0x80277C8Cu, hle_fn_8026D9B0);
        R(3) = R(31);
        BL(0x80277C94u, OSUnlockMutex_801B2F40);
        NV_R(31, R(27) + 164);
        NV_R(29, gm_u32(R(27) + 232));
        NV_R(28, gm_u32(R(27) + 228));
        R(3) = R(31);
        BL(0x80277CA8u, OSLockMutex_801B2E60);
        R(4) = R(28);
        R(5) = R(29);
        R(3) = R(27) + 148;
        BL(0x80277CB8u, hle_fn_8026D9B0);
        R(3) = R(31);
        BL(0x80277CC0u, OSUnlockMutex_801B2F40);
        R(4) = gm_u32(R(27) + 228);
        R(3) = R(27) + 188;
        R(5) = gm_u32(R(27) + 232);
        BL(0x80277CD0u, hle_fn_8026F630);
        gm_set_u32(R(27) + 228, R(30));
        gm_set_u32(R(27) + 232, R(30));
    }
    R(11) = R(1) + 32;
}

/* 0x80277E90: calls fn_80278290, fn_80275710, fn_80275820, fn_802757D0, OSLockMutex, fn_8026D860,
 * OSUnlockMutex, fn_8026F620; a 80-byte frame */
static void nsnd_77e90(GM_CTX) {
    I2_FN(0x80277E90u);
    gm_set_u32(R(1) + 8, R(5));
    NV_R(31, R(5) + R(6));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(27, R(3));
    NV_R(28, R(4));
    R(6) = R(31);
    R(5) = R(1) + 8;
    BL(0x80277EC8u, hle_fn_80278290);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(28);
        BL(0x80277EE0u, hle_fn_80275710);
        R(3) = rotl32(R(3), 3) & 0xFFFFFFF8u;
        R(5) = gm_u32(R(1) + 8);
        R(0) = R(3) + 4;
        R(3) = R(0) + R(5);
        R(0) = R(3) + 3;
        R(4) = R(0) & 0xFFFFFFFCu;
        R(0) = R(4) - R(31);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 1)) {
            gm_set_u32(R(27) + 20, R(5));
            R(3) = R(28);
            gm_set_u32(R(1) + 8, R(4));
            BL(0x80277F18u, hle_fn_80275710);
            R(5) = gm_u32(R(27) + 20);
            R(6) = 0;
            R(7) = 0;
            R(4) = 0;
            gm_set_u32(R(5) + 0, R(3));
            for (;;) {
                R(3) = gm_u32(R(27) + 20);
                R(0) = gm_u32(R(3) + 0);
                if (CMPU(R(6), R(0)) < 0) {
                    GM_LOOP();
                    R(3) = R(3) + R(7);
                    R(6) = R(6) + 1;
                    gm_set_u32(R(3) + 4, R(4));
                    R(0) = gm_u32(R(27) + 20);
                    R(3) = R(0) + R(7);
                    R(7) = R(7) + 8;
                    gm_set_u32(R(3) + 8, R(4));
                } else {
                    break;
                }
            }
            R(0) = 1;
        } else {
            R(0) = 0;
        }
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            BL(0x80277F78u, hle_fn_80275820);
            R(3) = rotl32(R(3), 3) & 0xFFFFFFF8u;
            R(5) = gm_u32(R(1) + 8);
            R(0) = R(3) + 4;
            R(3) = R(0) + R(5);
            R(0) = R(3) + 3;
            R(4) = R(0) & 0xFFFFFFFCu;
            R(0) = R(4) - R(31);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 1)) {
                gm_set_u32(R(27) + 24, R(5));
                R(3) = R(28);
                gm_set_u32(R(1) + 8, R(4));
                BL(0x80277FB0u, hle_fn_80275820);
                R(5) = gm_u32(R(27) + 24);
                R(6) = 0;
                R(7) = 0;
                R(4) = 0;
                gm_set_u32(R(5) + 0, R(3));
                for (;;) {
                    R(3) = gm_u32(R(27) + 24);
                    R(0) = gm_u32(R(3) + 0);
                    if (CMPU(R(6), R(0)) < 0) {
                        GM_LOOP();
                        R(3) = R(3) + R(7);
                        R(6) = R(6) + 1;
                        gm_set_u32(R(3) + 4, R(4));
                        R(0) = gm_u32(R(27) + 24);
                        R(3) = R(0) + R(7);
                        R(7) = R(7) + 8;
                        gm_set_u32(R(3) + 8, R(4));
                    } else {
                        break;
                    }
                }
                R(0) = 1;
            } else {
                R(0) = 0;
            }
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(28);
                R(4) = R(1) + 12;
                BL(0x80278014u, hle_fn_802757D0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(1) + 12);
                    NV_R(23, gm_u32(R(1) + 8));
                    NV_R(25, (int32_t)R(0) * 1204);
                    R(3) = R(25) + R(23);
                    R(0) = R(3) + 3;
                    NV_R(24, R(0) & 0xFFFFFFFCu);
                    R(0) = R(24) - R(31);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 1)) {
                        NV_R(26, R(27) + 84);
                        R(3) = R(26);
                        BL(0x80278050u, OSLockMutex_801B2E60);
                        R(4) = R(23);
                        R(5) = R(25);
                        R(3) = R(27) + 68;
                        R(6) = 1204;
                        BL(0x80278064u, hle_fn_8026D860);
                        R(3) = R(26);
                        BL(0x8027806Cu, OSUnlockMutex_801B2F40);
                        gm_set_u32(R(1) + 8, R(24));
                        R(0) = 1;
                    } else {
                        R(0) = 0;
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u32(R(1) + 20);
                        NV_R(23, gm_u32(R(1) + 8));
                        NV_R(25, (int32_t)R(0) * 4276);
                        R(3) = R(25) + R(23);
                        R(0) = R(3) + 3;
                        NV_R(24, R(0) & 0xFFFFFFFCu);
                        R(0) = R(24) - R(31);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 1)) {
                            NV_R(26, R(27) + 124);
                            R(3) = R(26);
                            BL(0x802780B8u, OSLockMutex_801B2E60);
                            R(4) = R(23);
                            R(5) = R(25);
                            R(3) = R(27) + 108;
                            R(6) = 4276;
                            BL(0x802780CCu, hle_fn_8026D860);
                            R(3) = R(26);
                            BL(0x802780D4u, OSUnlockMutex_801B2F40);
                            gm_set_u32(R(1) + 8, R(24));
                            R(0) = 1;
                        } else {
                            R(0) = 0;
                        }
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = gm_u32(R(1) + 32);
                            NV_R(23, gm_u32(R(1) + 8));
                            NV_R(25, (int32_t)R(0) * 564);
                            R(3) = R(25) + R(23);
                            R(0) = R(3) + 3;
                            NV_R(24, R(0) & 0xFFFFFFFCu);
                            R(0) = R(24) - R(31);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 1)) {
                                NV_R(26, R(27) + 164);
                                R(3) = R(26);
                                BL(0x80278120u, OSLockMutex_801B2E60);
                                R(4) = R(23);
                                R(5) = R(25);
                                R(3) = R(27) + 148;
                                R(6) = 564;
                                BL(0x80278134u, hle_fn_8026D860);
                                R(3) = R(26);
                                BL(0x8027813Cu, OSUnlockMutex_801B2F40);
                                gm_set_u32(R(1) + 8, R(24));
                                R(0) = 1;
                            } else {
                                R(0) = 0;
                            }
                            if (CMPS(R(0), 0) != 0) {
                                R(0) = gm_u32(R(1) + 16);
                                R(4) = gm_u32(R(1) + 8);
                                R(5) = (int32_t)R(0) * 208;
                                R(3) = R(5) + R(4);
                                R(0) = R(3) + 3;
                                R(0) = R(0) & 0xFFFFFFFCu;
                                R(0) = R(0) - R(31);
                                CR0(ctx, R(0));
                                if (!CR_BIT(ctx, 1)) {
                                    R(3) = R(27) + 188;
                                    BL(0x80278184u, hle_fn_8026F620);
                                    R(0) = 1;
                                } else {
                                    R(0) = 0;
                                }
                                if (CMPS(R(0), 0) == 0) {
                                    R(3) = 0;
                                    R(11) = R(1) + 80;
                                    return;
                                }
                            } else {
                                R(3) = 0;
                                R(11) = R(1) + 80;
                                return;
                            }
                        } else {
                            R(3) = 0;
                            R(11) = R(1) + 80;
                            return;
                        }
                    } else {
                        R(3) = 0;
                        R(11) = R(1) + 80;
                        return;
                    }
                }
                gm_set_u32(R(27) + 16, R(28));
                R(3) = 1;
                gm_set_u32(R(27) + 228, R(29));
                gm_set_u32(R(27) + 232, R(30));
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 80;
}

/* 0x802781C0: calls fn_8026FF00, fn_80270000; a 32-byte frame */
static void nsnd_781c0(GM_CTX) {
    I2_FN(0x802781C0u);
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    NV_R(31, gm_u32(R(4) + 0));
    R(0) = R(31) + 35;
    R(3) = R(0) & 0xFFFFFFFCu;
    R(0) = R(3) - R(5);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 1)) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        gm_set_u32(R(4) + 0, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80278218u, hle_fn_8026FF00);
            NV_R(31, R(3));
        }
        R(3) = gm_u32(R(28) + 0);
        R(0) = R(3) + 31;
        R(4) = R(0) & 0xFFFFFFE0u;
        gm_set_u32(R(28) + 0, R(4));
        R(3) = R(30) + R(4);
        R(0) = R(3) + 3;
        R(3) = R(0) & 0xFFFFFFFCu;
        R(0) = R(3) - R(29);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 1)) {
            gm_set_u32(R(28) + 0, R(3));
            R(3) = R(31);
            R(5) = R(30);
            BL(0x80278258u, hle_fn_80270000);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
            } else {
                R(3) = R(31);
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x802783C0: calls fn_8027A750, OSLockMutex, __construct_array, fn_802290C0, fn_80229160,
 * __destroy_arr, OSUnlockMutex; a 4688-byte frame */
static void nsnd_783c0(GM_CTX) {
    I2_FN(0x802783C0u);
    NV_R(31, R(3));
    NV_R(26, 0);
    NV_R(27, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 60);
        if (CMPU(R(26), R(0)) < 0) {
            GM_LOOP();
            R(0) = gm_u32(R(31) + 64);
            R(3) = R(0) + R(27);
            BL(0x802783F0u, hle_fn_8027A750);
            NV_R(27, R(27) + 100);
            NV_R(26, R(26) + 1);
        } else {
            break;
        }
    }
    R(0) = gm_u32(R(31) + 72);
    if (CMPU(R(0), 0x2u) >= 0) {
        NV_R(29, R(31) + 84);
        R(3) = R(29);
        BL(0x8027841Cu, OSLockMutex_801B2E60);
        R(4) = GM_HA(FN_80277850);
        R(5) = GM_HA(FN_80277870);
        R(3) = R(1) + 3128;
        R(6) = 12;
        R(4) = FN_80277850;
        R(5) = FN_80277870;
        R(7) = 128;
        BL(0x8027843Cu, __construct_array_802DC9A0);
        for (;;) {
            R(0) = gm_u32(R(31) + 72);
            if (CMPS(R(0), 0) != 0) {
                GM_LOOP();
                NV_R(27, gm_u32(R(31) + 76));
                R(3) = R(31) + 72;
                gm_set_u32(R(1) + 40, R(27));
                R(4) = R(1) + 40;
                BL(0x80278454u, hle_fn_802290C0);
                R(3) = gm_u8(R(27) - 88);
                R(0) = gm_u32(R(27) - 160);
                R(3) = R(3) + R(0);
                if (CMPS(R(3), 127) <= 0) {
                    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                    R(0) = R(3) & ~R(0);
                } else {
                    R(0) = 127;
                }
                R(0) = (int32_t)R(0) * 12;
                R(3) = R(1) + 3128;
                R(5) = R(27);
                R(4) = R(1) + 44;
                R(3) = R(3) + R(0);
                R(0) = R(3) + 4;
                gm_set_u32(R(1) + 44, R(0));
                BL(0x80278498u, hle_fn_80229160);
            } else {
                break;
            }
        }
        NV_R(27, R(1) + 3128);
        NV_R(30, R(31) + 76);
        NV_R(28, 0);
        for (;;) {
            R(0) = gm_u32(R(27) + 0);
            if (CMPS(R(0), 0) != 0) {
                for (;;) {
                    R(0) = gm_u32(R(27) + 0);
                    if (CMPS(R(0), 0) != 0) {
                        GM_LOOP();
                        NV_R(26, gm_u32(R(27) + 4));
                        R(3) = R(27);
                        gm_set_u32(R(1) + 48, R(26));
                        R(4) = R(1) + 48;
                        BL(0x802784D4u, hle_fn_802290C0);
                        gm_set_u32(R(1) + 52, R(30));
                        R(5) = R(26);
                        R(3) = R(31) + 72;
                        R(4) = R(1) + 52;
                        BL(0x802784E8u, hle_fn_80229160);
                    } else {
                        break;
                    }
                }
            }
            NV_R(28, R(28) + 1);
            NV_R(27, R(27) + 12);
            if (CMPS(R(28), 128) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        R(4) = GM_HA(FN_80277870);
        R(3) = R(1) + 3128;
        R(4) = FN_80277870;
        R(5) = 12;
        R(6) = 128;
        BL(0x8027851Cu, __destroy_arr_802DCA98);
        R(3) = R(29);
        BL(0x80278524u, OSUnlockMutex_801B2F40);
    }
    R(0) = gm_u32(R(31) + 112);
    if (CMPU(R(0), 0x2u) >= 0) {
        NV_R(29, R(31) + 124);
        R(3) = R(29);
        BL(0x8027853Cu, OSLockMutex_801B2E60);
        R(4) = GM_HA(FN_802778D0);
        R(5) = GM_HA(FN_802778F0);
        R(3) = R(1) + 1592;
        R(6) = 12;
        R(4) = FN_802778D0;
        R(5) = FN_802778F0;
        R(7) = 128;
        BL(0x8027855Cu, __construct_array_802DC9A0);
        for (;;) {
            R(0) = gm_u32(R(31) + 112);
            if (CMPS(R(0), 0) != 0) {
                GM_LOOP();
                NV_R(26, gm_u32(R(31) + 116));
                R(3) = R(31) + 112;
                gm_set_u32(R(1) + 24, R(26));
                R(4) = R(1) + 24;
                BL(0x80278574u, hle_fn_802290C0);
                R(3) = gm_u8(R(26) - 88);
                R(0) = gm_u32(R(26) - 160);
                R(3) = R(3) + R(0);
                if (CMPS(R(3), 127) <= 0) {
                    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                    R(0) = R(3) & ~R(0);
                } else {
                    R(0) = 127;
                }
                R(0) = (int32_t)R(0) * 12;
                R(3) = R(1) + 1592;
                R(5) = R(26);
                R(4) = R(1) + 28;
                R(3) = R(3) + R(0);
                R(0) = R(3) + 4;
                gm_set_u32(R(1) + 28, R(0));
                BL(0x802785B8u, hle_fn_80229160);
            } else {
                break;
            }
        }
        NV_R(27, R(1) + 1592);
        NV_R(30, R(31) + 116);
        NV_R(28, 0);
        for (;;) {
            R(0) = gm_u32(R(27) + 0);
            if (CMPS(R(0), 0) != 0) {
                for (;;) {
                    R(0) = gm_u32(R(27) + 0);
                    if (CMPS(R(0), 0) != 0) {
                        GM_LOOP();
                        NV_R(26, gm_u32(R(27) + 4));
                        R(3) = R(27);
                        gm_set_u32(R(1) + 32, R(26));
                        R(4) = R(1) + 32;
                        BL(0x802785F4u, hle_fn_802290C0);
                        gm_set_u32(R(1) + 36, R(30));
                        R(5) = R(26);
                        R(3) = R(31) + 112;
                        R(4) = R(1) + 36;
                        BL(0x80278608u, hle_fn_80229160);
                    } else {
                        break;
                    }
                }
            }
            NV_R(28, R(28) + 1);
            NV_R(27, R(27) + 12);
            if (CMPS(R(28), 128) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        R(4) = GM_HA(FN_802778F0);
        R(3) = R(1) + 1592;
        R(4) = FN_802778F0;
        R(5) = 12;
        R(6) = 128;
        BL(0x8027863Cu, __destroy_arr_802DCA98);
        R(3) = R(29);
        BL(0x80278644u, OSUnlockMutex_801B2F40);
    }
    R(0) = gm_u32(R(31) + 152);
    if (CMPU(R(0), 0x2u) >= 0) {
        NV_R(29, R(31) + 164);
        R(3) = R(29);
        BL(0x8027865Cu, OSLockMutex_801B2E60);
        R(4) = GM_HA(FN_80277950);
        R(5) = GM_HA(FN_80277970);
        R(3) = R(1) + 56;
        R(6) = 12;
        R(4) = FN_80277950;
        R(5) = FN_80277970;
        R(7) = 128;
        BL(0x8027867Cu, __construct_array_802DC9A0);
        for (;;) {
            R(0) = gm_u32(R(31) + 152);
            if (CMPS(R(0), 0) != 0) {
                GM_LOOP();
                NV_R(26, gm_u32(R(31) + 156));
                R(3) = R(31) + 152;
                gm_set_u32(R(1) + 8, R(26));
                R(4) = R(1) + 8;
                BL(0x80278694u, hle_fn_802290C0);
                R(3) = gm_u8(R(26) - 88);
                R(0) = gm_u32(R(26) - 160);
                R(3) = R(3) + R(0);
                if (CMPS(R(3), 127) <= 0) {
                    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                    R(0) = R(3) & ~R(0);
                } else {
                    R(0) = 127;
                }
                R(0) = (int32_t)R(0) * 12;
                R(3) = R(1) + 56;
                R(5) = R(26);
                R(4) = R(1) + 12;
                R(3) = R(3) + R(0);
                R(0) = R(3) + 4;
                gm_set_u32(R(1) + 12, R(0));
                BL(0x802786D8u, hle_fn_80229160);
            } else {
                break;
            }
        }
        NV_R(27, R(1) + 56);
        NV_R(30, R(31) + 156);
        NV_R(28, 0);
        for (;;) {
            R(0) = gm_u32(R(27) + 0);
            if (CMPS(R(0), 0) != 0) {
                for (;;) {
                    R(0) = gm_u32(R(27) + 0);
                    if (CMPS(R(0), 0) != 0) {
                        GM_LOOP();
                        NV_R(26, gm_u32(R(27) + 4));
                        R(3) = R(27);
                        gm_set_u32(R(1) + 16, R(26));
                        R(4) = R(1) + 16;
                        BL(0x80278714u, hle_fn_802290C0);
                        gm_set_u32(R(1) + 20, R(30));
                        R(5) = R(26);
                        R(3) = R(31) + 152;
                        R(4) = R(1) + 20;
                        BL(0x80278728u, hle_fn_80229160);
                    } else {
                        break;
                    }
                }
            }
            NV_R(28, R(28) + 1);
            NV_R(27, R(27) + 12);
            if (CMPS(R(28), 128) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        R(4) = GM_HA(FN_80277970);
        R(3) = R(1) + 56;
        R(4) = FN_80277970;
        R(5) = 12;
        R(6) = 128;
        BL(0x8027875Cu, __destroy_arr_802DCA98);
        R(3) = R(29);
        BL(0x80278764u, OSUnlockMutex_801B2F40);
    }
    R(11) = R(1) + 4688;
}

/* 0x80278AD0: calls fn_802756B0, nw4r::snd::SoundHandle::DetachSound,
 * nw4r::snd::SoundArchive::ReadSoundInfo, fn_802676C0, fn_8027B5F0, OSLockMutex, fn_8027AEC0,
 * OSUnlockMutex, fn_80269E10, nw4r::snd::SoundArchive::GetSoundType, fn_8026DAA0, fn_802723A0,
 * nw4r::snd::detail::BasicSound::Stop, fn_80229160, fn_80267760, fn_802675F0, fn_8027F450,
 * fn_80283E10, fn_8027ABB0, fn_8027B010, fn_80275790, fn_80279510, fn_802757A0, fn_80279880,
 * fn_802757B0, fn_80279A30, fn_80269B50, fn_80267340,
 * nw4r::snd::detail::BasicSound::SetPlayerPriority, fn_8027A1B0; virtual calls; a 176-byte frame */
static void nsnd_78ad0(GM_CTX) {
    I2_FN(0x80278AD0u);
    R(0) = gm_u32(R(3) + 16);
    NV_R(18, R(3));
    gm_set_u8(R(1) + 8, R(8));
    NV_R(19, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(20, R(5));
    NV_R(21, R(6));
    NV_R(22, R(7));
    NV_R(15, R(9));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        BL(0x80278B1Cu, hle_fn_802756B0);
    } else {
        R(3) = 0;
    }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(19) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(19);
            BL(0x80278B40u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        }
        R(3) = gm_u32(R(18) + 16);
        R(4) = R(20);
        R(5) = R(1) + 64;
        BL(0x80278B50u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
        if (CMPS(R(3), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
            R(0) = 0;
            gm_set_u32(R(1) + 100, R(0));
            R(0) = 0;
            NV_R(29, gm_u32(R(1) + 76));
            NV_R(31, 0);
            NV_R(14, gm_u32(R(1) + 68));
            NV_R(30, 0);
            NV_R(17, gm_u32(R(1) + 72));
            gm_set_u32(R(1) + 96, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(15) + 0);
                R(0) = R(3) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, gm_u32(R(15) + 4));
                    NV_R(30, gm_u32(R(15) + 8));
                }
                R(0) = R(3) & 0x4u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(29, gm_u32(R(15) + 16));
                }
                R(0) = R(3) & 0x2u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(14, gm_u32(R(15) + 12));
                }
                R(0) = R(3) & 0x8u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(17, gm_u32(R(15) + 20));
                }
                R(0) = R(3) & 0x10u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(15) + 24);
                    gm_set_u32(R(1) + 100, R(0));
                    R(0) = gm_u32(R(15) + 28);
                    gm_set_u32(R(1) + 96, R(0));
                }
            }
            R(0) = gm_u8(R(1) + 8);
            NV_R(28, R(29));
            if (CMPS(R(0), 0) != 0) {
                NV_R(28, R(29) - 1);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
            NV_R(27, 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(21);
                R(4) = R(20);
                BL(0x80278C08u, hle_fn_802676C0);
                NV_R(27, R(3));
            }
            NV_R(16, R(28) + R(27));
            if (CMPS(R(16), 127) <= 0) {
                { int32_t v_ = (int32_t)R(16); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                NV_R(15, R(16) & ~R(0));
            } else {
                NV_R(15, 127);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(22), 0);
            NV_R(26, 0);
            if (!CR_BIT(ctx, 2)) {
                do {
                    if (CMPS(R(17), 0) >= 0) {
                        if (CMPS(R(17), 4) < 0) {
                            R(0) = rotl32(R(17), 4) & 0xFFFFFFF0u;
                            R(3) = R(22) + R(0);
                            NV_R(26, R(3) + 8);
                            break;
                        }
                    }
                    NV_R(26, 0);
                } while (0);
                if (CMPS(R(26), 0) == 0) {
                    R(3) = 10;
                    R(11) = R(1) + 176;
                    return;
                }
            }
            BL(0x80278C6Cu, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80278C74u, OSLockMutex_801B2E60);
            R(0) = (int32_t)R(14) * 100;
            R(3) = gm_u32(R(18) + 64);
            R(4) = R(15);
            NV_R(14, R(3) + R(0));
            R(3) = R(14);
            BL(0x80278C8Cu, hle_fn_8027AEC0);
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(26), 0) != 0) {
                    R(3) = R(26);
                    R(4) = R(15);
                    BL(0x80278CBCu, hle_fn_80269E10);
                    if (CMPS(R(3), 0) == 0) {
                        BL(0x80278CC8u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80278CD0u, OSUnlockMutex_801B2F40);
                        R(3) = 1;
                        R(11) = R(1) + 176;
                        return;
                    }
                }
                R(3) = gm_u32(R(18) + 16);
                R(4) = R(20);
                NV_R(25, 0);
                NV_R(24, 0);
                NV_R(23, 0);
                BL(0x80278CF0u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                if (CMPS(R(3), 1) == 0) {
                    if (CMPS(R(16), 127) <= 0) {
                        { int32_t v_ = (int32_t)R(16); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                        NV_R(16, R(16) & ~R(0));
                    } else {
                        NV_R(16, 127);
                    }
                    NV_R(17, R(18) + 84);
                    R(3) = R(17);
                    BL(0x80278D30u, OSLockMutex_801B2E60);
                    NV_R(25, 0);
                    for (;;) {
                        if (CMPS(R(25), 0) == 0) {
                            GM_LOOP();
                            R(3) = R(18) + 68;
                            BL(0x80278D40u, hle_fn_8026DAA0);
                            if (CMPS(R(3), 0) == 0) {
                                R(0) = gm_u32(R(18) + 72);
                                if (CMPS(R(0), 0) != 0) {
                                    R(3) = gm_u32(R(18) + 76);
                                    NV_R(15, R(3) - 240);
                                } else {
                                    NV_R(15, 0);
                                }
                                if (CMPS(R(15), 0) != 0) {
                                    R(3) = gm_u8(R(15) + 152);
                                    R(0) = gm_u32(R(15) + 80);
                                    R(3) = R(3) + R(0);
                                    if (CMPS(R(3), 127) <= 0) {
                                        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                                        R(0) = R(3) & ~R(0);
                                    } else {
                                        R(0) = 127;
                                    }
                                    if (CMPS(R(16), R(0)) >= 0) {
                                        R(3) = R(18) + 84;
                                        BL(0x80278DE0u, OSUnlockMutex_801B2F40);
                                        R(3) = R(15);
                                        R(4) = 0;
                                        BL(0x80278DECu, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                                        R(3) = R(18) + 84;
                                        BL(0x80278DF4u, OSLockMutex_801B2E60);
                                    } else {
                                        R(3) = R(17);
                                        BL(0x80278DD0u, OSUnlockMutex_801B2F40);
                                        NV_R(25, 0);
                                        break;
                                    }
                                } else {
                                    R(3) = R(17);
                                    BL(0x80278D94u, OSUnlockMutex_801B2F40);
                                    NV_R(25, 0);
                                    break;
                                }
                            } else {
                                NV_R(25, R(3));
                                if (!CR_BIT(ctx, 2)) {
                                    R(5) = R(28);
                                    R(6) = R(27);
                                    R(4) = R(18) + 68;
                                    BL(0x80278D60u, hle_fn_802723A0);
                                    NV_R(25, R(3));
                                }
                            }
                        } else {
                            R(3) = gm_u32(R(18) + 76);
                            R(0) = R(18) + 76;
                            for (;;) {
                                if (CMPU(R(3), R(0)) != 0) {
                                    GM_LOOP();
                                    R(5) = gm_u8(R(3) - 88);
                                    R(4) = gm_u32(R(3) - 160);
                                    R(5) = R(5) + R(4);
                                    if (CMPS(R(5), 127) <= 0) {
                                        { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                                        R(4) = R(5) & ~R(4);
                                    } else {
                                        R(4) = 127;
                                    }
                                    if (CMPS(R(16), R(4)) < 0) {
                                        break;
                                    } else {
                                        R(3) = gm_u32(R(3) + 0);
                                    }
                                } else {
                                    break;
                                }
                            }
                            gm_set_u32(R(1) + 20, R(3));
                            R(3) = R(18) + 72;
                            R(4) = R(1) + 20;
                            R(5) = R(25) + 240;
                            BL(0x80278E54u, hle_fn_80229160);
                            R(3) = R(17);
                            BL(0x80278E5Cu, OSUnlockMutex_801B2F40);
                            break;
                        }
                    }
                    if (CMPS(R(25), 0) != 0) {
                        R(3) = R(25);
                        R(4) = R(20);
                        BL(0x80278E78u, hle_fn_80267760);
                        if (CMPS(R(21), 0) != 0) {
                            R(3) = R(25);
                            R(4) = R(21);
                            BL(0x80278E8Cu, hle_fn_802675F0);
                        }
                    } else {
                        NV_R(25, 0);
                    }
                    if (CMPS(R(25), 0) != 0) {
                        NV_R(15, R(25));
                    } else {
                        BL(0x80278E98u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80278EA0u, OSUnlockMutex_801B2F40);
                        R(3) = 9;
                        R(11) = R(1) + 176;
                        return;
                    }
                } else {
                    if (CMPS(R(3), 2) == 0) {
                        if (CMPS(R(16), 127) <= 0) {
                            { int32_t v_ = (int32_t)R(16); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                            NV_R(15, R(16) & ~R(0));
                        } else {
                            NV_R(15, 127);
                        }
                        NV_R(17, R(18) + 124);
                        R(3) = R(17);
                        BL(0x80278ED4u, OSLockMutex_801B2E60);
                        NV_R(24, 0);
                        for (;;) {
                            if (CMPS(R(24), 0) == 0) {
                                GM_LOOP();
                                R(3) = R(18) + 108;
                                BL(0x80278EE4u, hle_fn_8026DAA0);
                                if (CMPS(R(3), 0) == 0) {
                                    R(0) = gm_u32(R(18) + 112);
                                    if (CMPS(R(0), 0) != 0) {
                                        R(3) = gm_u32(R(18) + 116);
                                        NV_R(16, R(3) - 240);
                                    } else {
                                        NV_R(16, 0);
                                    }
                                    if (CMPS(R(16), 0) != 0) {
                                        R(3) = gm_u8(R(16) + 152);
                                        R(0) = gm_u32(R(16) + 80);
                                        R(3) = R(3) + R(0);
                                        if (CMPS(R(3), 127) <= 0) {
                                            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                                            R(0) = R(3) & ~R(0);
                                        } else {
                                            R(0) = 127;
                                        }
                                        if (CMPS(R(15), R(0)) >= 0) {
                                            R(3) = R(18) + 124;
                                            BL(0x80278F84u, OSUnlockMutex_801B2F40);
                                            R(3) = R(16);
                                            R(4) = 0;
                                            BL(0x80278F90u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                                            R(3) = R(18) + 124;
                                            BL(0x80278F98u, OSLockMutex_801B2E60);
                                        } else {
                                            R(3) = R(17);
                                            BL(0x80278F74u, OSUnlockMutex_801B2F40);
                                            NV_R(24, 0);
                                            break;
                                        }
                                    } else {
                                        R(3) = R(17);
                                        BL(0x80278F38u, OSUnlockMutex_801B2F40);
                                        NV_R(24, 0);
                                        break;
                                    }
                                } else {
                                    NV_R(24, R(3));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(5) = R(28);
                                        R(6) = R(27);
                                        R(4) = R(18) + 108;
                                        BL(0x80278F04u, hle_fn_8027F450);
                                        NV_R(24, R(3));
                                    }
                                }
                            } else {
                                R(3) = gm_u32(R(18) + 116);
                                R(0) = R(18) + 116;
                                for (;;) {
                                    if (CMPU(R(3), R(0)) != 0) {
                                        GM_LOOP();
                                        R(5) = gm_u8(R(3) - 88);
                                        R(4) = gm_u32(R(3) - 160);
                                        R(5) = R(5) + R(4);
                                        if (CMPS(R(5), 127) <= 0) {
                                            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                                            R(4) = R(5) & ~R(4);
                                        } else {
                                            R(4) = 127;
                                        }
                                        if (CMPS(R(15), R(4)) < 0) {
                                            break;
                                        } else {
                                            R(3) = gm_u32(R(3) + 0);
                                        }
                                    } else {
                                        break;
                                    }
                                }
                                gm_set_u32(R(1) + 16, R(3));
                                R(3) = R(18) + 112;
                                R(4) = R(1) + 16;
                                R(5) = R(24) + 240;
                                BL(0x80278FFCu, hle_fn_80229160);
                                R(3) = R(17);
                                BL(0x80279004u, OSUnlockMutex_801B2F40);
                                break;
                            }
                        }
                        if (CMPS(R(24), 0) != 0) {
                            R(3) = R(24);
                            R(4) = R(20);
                            BL(0x80279020u, hle_fn_80267760);
                            if (CMPS(R(21), 0) != 0) {
                                R(3) = R(24);
                                R(4) = R(21);
                                BL(0x80279034u, hle_fn_802675F0);
                            }
                        } else {
                            NV_R(24, 0);
                        }
                        if (CMPS(R(24), 0) != 0) {
                            NV_R(15, R(24));
                        } else {
                            BL(0x80279040u, hle_fn_8027B5F0);
                            R(3) = R(3) + 852;
                            BL(0x80279048u, OSUnlockMutex_801B2F40);
                            R(3) = 9;
                            R(11) = R(1) + 176;
                            return;
                        }
                    } else {
                        if (CMPS(R(3), 3) == 0) {
                            if (CMPS(R(16), 127) <= 0) {
                                { int32_t v_ = (int32_t)R(16); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                                NV_R(15, R(16) & ~R(0));
                            } else {
                                NV_R(15, 127);
                            }
                            NV_R(17, R(18) + 164);
                            R(3) = R(17);
                            BL(0x8027907Cu, OSLockMutex_801B2E60);
                            NV_R(23, 0);
                            for (;;) {
                                if (CMPS(R(23), 0) == 0) {
                                    GM_LOOP();
                                    R(3) = R(18) + 148;
                                    BL(0x8027908Cu, hle_fn_8026DAA0);
                                    if (CMPS(R(3), 0) == 0) {
                                        R(0) = gm_u32(R(18) + 152);
                                        if (CMPS(R(0), 0) != 0) {
                                            R(3) = gm_u32(R(18) + 156);
                                            NV_R(16, R(3) - 240);
                                        } else {
                                            NV_R(16, 0);
                                        }
                                        if (CMPS(R(16), 0) != 0) {
                                            R(3) = gm_u8(R(16) + 152);
                                            R(0) = gm_u32(R(16) + 80);
                                            R(3) = R(3) + R(0);
                                            if (CMPS(R(3), 127) <= 0) {
                                                { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                                                R(0) = R(3) & ~R(0);
                                            } else {
                                                R(0) = 127;
                                            }
                                            if (CMPS(R(15), R(0)) >= 0) {
                                                R(3) = R(18) + 164;
                                                BL(0x8027912Cu, OSUnlockMutex_801B2F40);
                                                R(3) = R(16);
                                                R(4) = 0;
                                                BL(0x80279138u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                                                R(3) = R(18) + 164;
                                                BL(0x80279140u, OSLockMutex_801B2E60);
                                            } else {
                                                R(3) = R(17);
                                                BL(0x8027911Cu, OSUnlockMutex_801B2F40);
                                                NV_R(23, 0);
                                                break;
                                            }
                                        } else {
                                            R(3) = R(17);
                                            BL(0x802790E0u, OSUnlockMutex_801B2F40);
                                            NV_R(23, 0);
                                            break;
                                        }
                                    } else {
                                        NV_R(23, R(3));
                                        if (!CR_BIT(ctx, 2)) {
                                            R(5) = R(28);
                                            R(6) = R(27);
                                            R(4) = R(18) + 148;
                                            BL(0x802790ACu, hle_fn_80283E10);
                                            NV_R(23, R(3));
                                        }
                                    }
                                } else {
                                    R(3) = gm_u32(R(18) + 156);
                                    R(0) = R(18) + 156;
                                    for (;;) {
                                        if (CMPU(R(3), R(0)) != 0) {
                                            GM_LOOP();
                                            R(5) = gm_u8(R(3) - 88);
                                            R(4) = gm_u32(R(3) - 160);
                                            R(5) = R(5) + R(4);
                                            if (CMPS(R(5), 127) <= 0) {
                                                { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                                                R(4) = R(5) & ~R(4);
                                            } else {
                                                R(4) = 127;
                                            }
                                            if (CMPS(R(15), R(4)) < 0) {
                                                break;
                                            } else {
                                                R(3) = gm_u32(R(3) + 0);
                                            }
                                        } else {
                                            break;
                                        }
                                    }
                                    gm_set_u32(R(1) + 12, R(3));
                                    R(3) = R(18) + 152;
                                    R(4) = R(1) + 12;
                                    R(5) = R(23) + 240;
                                    BL(0x802791A4u, hle_fn_80229160);
                                    R(3) = R(17);
                                    BL(0x802791ACu, OSUnlockMutex_801B2F40);
                                    break;
                                }
                            }
                            if (CMPS(R(23), 0) != 0) {
                                R(3) = R(23);
                                R(4) = R(20);
                                BL(0x802791C8u, hle_fn_80267760);
                                if (CMPS(R(21), 0) != 0) {
                                    R(3) = R(23);
                                    R(4) = R(21);
                                    BL(0x802791DCu, hle_fn_802675F0);
                                }
                            } else {
                                NV_R(23, 0);
                            }
                            if (CMPS(R(23), 0) != 0) {
                                NV_R(15, R(23));
                            } else {
                                BL(0x802791E8u, hle_fn_8027B5F0);
                                R(3) = R(3) + 852;
                                BL(0x802791F0u, OSUnlockMutex_801B2F40);
                                R(3) = 9;
                                R(11) = R(1) + 176;
                                return;
                            }
                        } else {
                            BL(0x80279204u, hle_fn_8027B5F0);
                            R(3) = R(3) + 852;
                            BL(0x8027920Cu, OSUnlockMutex_801B2F40);
                            R(3) = 3;
                            R(11) = R(1) + 176;
                            return;
                        }
                    }
                }
                R(3) = R(14);
                R(4) = R(15);
                BL(0x80279220u, hle_fn_8027ABB0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(18) + 16);
                    R(4) = R(20);
                    BL(0x8027925Cu, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                    if (CMPS(R(3), 1) == 0) {
                        R(3) = R(14);
                        R(4) = R(25);
                        BL(0x80279284u, hle_fn_8027B010);
                        R(3) = gm_u32(R(18) + 16);
                        R(4) = R(20);
                        R(5) = R(1) + 44;
                        BL(0x80279294u, hle_fn_80275790);
                        if (CMPS(R(3), 0) != 0) {
                            R(9) = gm_u32(R(1) + 100);
                            R(3) = R(18);
                            R(10) = gm_u32(R(1) + 96);
                            R(4) = R(25);
                            R(7) = R(31);
                            R(8) = R(30);
                            R(5) = R(1) + 64;
                            R(6) = R(1) + 44;
                            BL(0x802792E8u, hle_fn_80279510);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            NV_R(14, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(12) = gm_u32(R(25) + 0);
                                R(3) = R(25);
                                R(12) = gm_u32(R(12) + 16);
                                ctx->ctr = R(12);
                                ctx->lr = 0x80279308u; ppc_call_indirect(ctx, base, ctx->ctr);
                                BL(0x8027930Cu, hle_fn_8027B5F0);
                                R(3) = R(3) + 852;
                                BL(0x80279314u, OSUnlockMutex_801B2F40);
                                R(3) = R(14);
                                R(11) = R(1) + 176;
                                return;
                            }
                        } else {
                            R(12) = gm_u32(R(25) + 0);
                            R(3) = R(25);
                            R(12) = gm_u32(R(12) + 16);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802792B0u; ppc_call_indirect(ctx, base, ctx->ctr);
                            BL(0x802792B4u, hle_fn_8027B5F0);
                            R(3) = R(3) + 852;
                            BL(0x802792BCu, OSUnlockMutex_801B2F40);
                            R(3) = 3;
                            R(11) = R(1) + 176;
                            return;
                        }
                    } else {
                        if (CMPS(R(3), 2) == 0) {
                            R(3) = gm_u32(R(18) + 16);
                            R(4) = R(20);
                            R(5) = R(1) + 24;
                            BL(0x8027932Cu, hle_fn_802757A0);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = R(18);
                                R(4) = R(24);
                                R(7) = R(31);
                                R(8) = R(30);
                                R(5) = R(1) + 64;
                                R(6) = R(1) + 24;
                                BL(0x80279378u, hle_fn_80279880);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                NV_R(14, R(3));
                                if (!CR_BIT(ctx, 2)) {
                                    R(12) = gm_u32(R(24) + 0);
                                    R(3) = R(24);
                                    R(12) = gm_u32(R(12) + 16);
                                    ctx->ctr = R(12);
                                    ctx->lr = 0x80279398u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    BL(0x8027939Cu, hle_fn_8027B5F0);
                                    R(3) = R(3) + 852;
                                    BL(0x802793A4u, OSUnlockMutex_801B2F40);
                                    R(3) = R(14);
                                    R(11) = R(1) + 176;
                                    return;
                                }
                            } else {
                                R(12) = gm_u32(R(24) + 0);
                                R(3) = R(24);
                                R(12) = gm_u32(R(12) + 16);
                                ctx->ctr = R(12);
                                ctx->lr = 0x80279348u; ppc_call_indirect(ctx, base, ctx->ctr);
                                BL(0x8027934Cu, hle_fn_8027B5F0);
                                R(3) = R(3) + 852;
                                BL(0x80279354u, OSUnlockMutex_801B2F40);
                                R(3) = 3;
                                R(11) = R(1) + 176;
                                return;
                            }
                        } else {
                            if (CMPS(R(3), 3) == 0) {
                                R(3) = gm_u32(R(18) + 16);
                                R(4) = R(20);
                                R(5) = R(1) + 32;
                                BL(0x802793BCu, hle_fn_802757B0);
                                if (CMPS(R(3), 0) != 0) {
                                    R(3) = R(18);
                                    R(4) = R(23);
                                    R(7) = R(31);
                                    R(8) = R(30);
                                    R(5) = R(1) + 64;
                                    R(6) = R(1) + 32;
                                    BL(0x80279408u, hle_fn_80279A30);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    NV_R(14, R(3));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(23) + 0);
                                        R(3) = R(23);
                                        R(12) = gm_u32(R(12) + 16);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x80279428u; ppc_call_indirect(ctx, base, ctx->ctr);
                                        BL(0x8027942Cu, hle_fn_8027B5F0);
                                        R(3) = R(3) + 852;
                                        BL(0x80279434u, OSUnlockMutex_801B2F40);
                                        R(3) = R(14);
                                        R(11) = R(1) + 176;
                                        return;
                                    }
                                } else {
                                    R(12) = gm_u32(R(23) + 0);
                                    R(3) = R(23);
                                    R(12) = gm_u32(R(12) + 16);
                                    ctx->ctr = R(12);
                                    ctx->lr = 0x802793D8u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    BL(0x802793DCu, hle_fn_8027B5F0);
                                    R(3) = R(3) + 852;
                                    BL(0x802793E4u, OSUnlockMutex_801B2F40);
                                    R(3) = 3;
                                    R(11) = R(1) + 176;
                                    return;
                                }
                            } else {
                                R(12) = gm_u32(R(15) + 0);
                                R(3) = R(15);
                                R(12) = gm_u32(R(12) + 16);
                                ctx->ctr = R(12);
                                ctx->lr = 0x80279450u; ppc_call_indirect(ctx, base, ctx->ctr);
                                BL(0x80279454u, hle_fn_8027B5F0);
                                R(3) = R(3) + 852;
                                BL(0x8027945Cu, OSUnlockMutex_801B2F40);
                                R(3) = 3;
                                R(11) = R(1) + 176;
                                return;
                            }
                        }
                    }
                    if (CMPS(R(26), 0) != 0) {
                        R(3) = R(26);
                        R(4) = R(15);
                        BL(0x80279478u, hle_fn_80269B50);
                        if (CMPS(R(3), 0) == 0) {
                            R(12) = gm_u32(R(15) + 0);
                            R(3) = R(15);
                            R(12) = gm_u32(R(12) + 16);
                            ctx->ctr = R(12);
                            ctx->lr = 0x80279494u; ppc_call_indirect(ctx, base, ctx->ctr);
                            BL(0x80279498u, hle_fn_8027B5F0);
                            R(3) = R(3) + 852;
                            BL(0x802794A0u, OSUnlockMutex_801B2F40);
                            R(3) = 255;
                            R(11) = R(1) + 176;
                            return;
                        }
                    }
                    if (CMPS(R(22), 0) != 0) {
                        R(3) = R(15);
                        R(4) = R(22);
                        BL(0x802794BCu, hle_fn_80267340);
                    }
                    R(0) = gm_u8(R(1) + 8);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = R(15);
                        R(4) = R(29);
                        BL(0x802794D4u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                    R(3) = R(19);
                    R(4) = R(15);
                    BL(0x802794E0u, hle_fn_8027A1B0);
                    BL(0x802794E4u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x802794ECu, OSUnlockMutex_801B2F40);
                    R(3) = 0;
                } else {
                    R(12) = gm_u32(R(15) + 0);
                    R(3) = R(15);
                    R(12) = gm_u32(R(12) + 16);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8027923Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                    BL(0x80279240u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x80279248u, OSUnlockMutex_801B2F40);
                    R(3) = 255;
                }
            } else {
                BL(0x80278C98u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80278CA0u, OSUnlockMutex_801B2F40);
                R(3) = 1;
            }
        } else {
            R(3) = 3;
        }
    } else {
        R(3) = 7;
    }
    R(11) = R(1) + 176;
}

/* 0x80279CE0: calls fn_80275750, fn_80279B70; a 32-byte frame */
static void nsnd_79ce0(GM_CTX) {
    I2_FN(0x80279CE0u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 16);
    BL(0x80279D0Cu, hle_fn_80275750);
    R(0) = R(3) + 0x10000u;
    R(4) = R(3);
    if (CMPU(R(0), 0xFFFFu) != 0) {
        R(3) = R(29);
        R(5) = R(30);
        R(6) = R(31);
        BL(0x80279D34u, hle_fn_80279B70);
    } else {
        R(3) = 0;
    }
}

/* 0x80279DA0: a leaf */
static void nsnd_79da0(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    if (CMPS(R(0), 0) != 0) {
        R(9) = 0;
        R(7) = 0;
        R(6) = 0;
        for (;;) {
            R(8) = gm_u32(R(3) + 24);
            R(0) = gm_u32(R(8) + 0);
            if (CMPU(R(9), R(0)) < 0) {
                GM_LOOP();
                R(8) = R(8) + R(7);
                R(0) = gm_u32(R(8) + 4);
                if (CMPU(R(4), R(0)) <= 0) {
                    if (CMPU(R(0), R(5)) <= 0) {
                        gm_set_u32(R(8) + 4, R(6));
                    }
                }
                R(7) = R(7) + 8;
                R(9) = R(9) + 1;
            } else {
                break;
            }
        }
    }
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 0) != 0) {
        R(9) = 0;
        R(7) = 0;
        R(6) = 0;
        for (;;) {
            R(8) = gm_u32(R(3) + 20);
            R(0) = gm_u32(R(8) + 0);
            if (CMPU(R(9), R(0)) < 0) {
                GM_LOOP();
                R(8) = R(8) + R(7);
                R(0) = gm_u32(R(8) + 4);
                if (CMPU(R(4), R(0)) <= 0) {
                    if (CMPU(R(0), R(5)) <= 0) {
                        gm_set_u32(R(8) + 4, R(6));
                    }
                }
                R(7) = R(7) + 8;
                R(9) = R(9) + 1;
            } else {
                return;
            }
        }
    }
}

/* 0x80279E50: a leaf */
static void nsnd_79e50(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    if (CMPS(R(0), 0) != 0) {
        R(9) = 0;
        R(7) = 0;
        R(6) = 0;
        for (;;) {
            R(8) = gm_u32(R(3) + 24);
            R(0) = gm_u32(R(8) + 0);
            if (CMPU(R(9), R(0)) < 0) {
                GM_LOOP();
                R(8) = R(8) + R(7);
                R(0) = gm_u32(R(8) + 8);
                if (CMPU(R(4), R(0)) <= 0) {
                    if (CMPU(R(0), R(5)) <= 0) {
                        gm_set_u32(R(8) + 8, R(6));
                    }
                }
                R(7) = R(7) + 8;
                R(9) = R(9) + 1;
            } else {
                break;
            }
        }
    }
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 0) != 0) {
        R(9) = 0;
        R(7) = 0;
        R(6) = 0;
        for (;;) {
            R(8) = gm_u32(R(3) + 20);
            R(0) = gm_u32(R(8) + 0);
            if (CMPU(R(9), R(0)) < 0) {
                GM_LOOP();
                R(8) = R(8) + R(7);
                R(0) = gm_u32(R(8) + 8);
                if (CMPU(R(4), R(0)) <= 0) {
                    if (CMPU(R(0), R(5)) <= 0) {
                        gm_set_u32(R(8) + 8, R(6));
                    }
                }
                R(7) = R(7) + 8;
                R(9) = R(9) + 1;
            } else {
                return;
            }
        }
    }
}

/* 0x8027A130: calls fn_80275630 */
static void nsnd_7a130(GM_CTX) {
    R(3) = R(3) - 12;
    hle_fn_80275630(ctx, base);
}

/* 0x8027A140: calls fn_80278AB0 */
static void nsnd_7a140(GM_CTX) {
    R(3) = R(3) - 12;
    hle_fn_80278AB0(ctx, base);
}

/* 0x8027A150: calls fn_802779D0 */
static void nsnd_7a150(GM_CTX) {
    R(3) = R(3) - 12;
    hle_fn_802779D0(ctx, base);
}

/* ================================================================== nw4r::snd::SoundHandle (by address: the last named function at or before) */

/* 0x8027A200 nw4r::snd::SoundHandle::DetachSound: a leaf */
static void nsnd_nw4r_snd_SoundHandle_DetachSound(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 8);
        if (CMPU(R(0), R(3)) == 0) {
            R(0) = 0;
            gm_set_u32(R(4) + 8, R(0));
        }
        R(4) = gm_u32(R(3) + 0);
        R(0) = gm_u32(R(4) + 12);
        if (CMPU(R(0), R(3)) == 0) {
            R(0) = 0;
            gm_set_u32(R(4) + 12, R(0));
        }
    }
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 0, R(0));
    }
}

/* 0x8027A2A0: calls fn_8026A1B0, fn_80269F00, __dl__FPv; a 16-byte frame */
static void nsnd_7a2a0(GM_CTX) {
    I2_FN(0x8027A2A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034F148);
        R(4) = VT_8034F148;
        gm_set_u32(R(3) + 0, R(4));
        R(3) = R(3) + 28;
        BL(0x8027A2D8u, hle_fn_8026A1B0);
        R(3) = R(30) + 28;
        R(4) = -1;
        BL(0x8027A2E4u, hle_fn_80269F00);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8027A2F4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8027A320: calls fn_8026A1B0 */
static void nsnd_7a320(GM_CTX) {
    R(3) = R(3) + 28;
    hle_fn_8026A1B0(ctx, base);
}

/* 0x8027A330: calls OSLockMutex, fn_8026A2A0, OSUnlockMutex; a 32-byte frame */
static void nsnd_7a330(GM_CTX) {
    I2_FN(0x8027A330u);
    NV_R(31, R(3) + 4);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(31);
    BL(0x8027A35Cu, OSLockMutex_801B2E60);
    R(5) = GM_HA(FN_8027A4F0);
    R(4) = R(30);
    R(3) = R(29) + 28;
    R(6) = 0;
    R(5) = FN_8027A4F0;
    BL(0x8027A374u, hle_fn_8026A2A0);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x8027A380u, OSUnlockMutex_801B2F40);
    R(3) = R(30);
}

/* 0x8027A3A0: calls OSLockMutex, fn_8026A2A0, OSUnlockMutex; a 32-byte frame */
static void nsnd_7a3a0(GM_CTX) {
    I2_FN(0x8027A3A0u);
    NV_R(31, R(3) + 4);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(3) = R(31);
    BL(0x8027A3D0u, OSLockMutex_801B2E60);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(30);
    R(3) = R(27) + 28;
    BL(0x8027A3E4u, hle_fn_8026A2A0);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x8027A3F0u, OSUnlockMutex_801B2F40);
    R(11) = R(1) + 32;
    R(3) = R(30);
    BL(0x8027A3FCu, __restore_gpr_entry_802DCDC0);
}

/* 0x8027A410: calls OSLockMutex, fn_8026A350, OSUnlockMutex; a 16-byte frame */
static void nsnd_7a410(GM_CTX) {
    I2_FN(0x8027A410u);
    NV_R(31, R(3) + 4);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x8027A434u, OSLockMutex_801B2E60);
    R(3) = R(30) + 28;
    BL(0x8027A43Cu, hle_fn_8026A350);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x8027A448u, OSUnlockMutex_801B2F40);
    R(3) = R(30);
}

/* 0x8027A470: calls OSLockMutex, fn_8027B5F0, fn_8026A420, OSUnlockMutex; a 32-byte frame */
static void nsnd_7a470(GM_CTX) {
    I2_FN(0x8027A470u);
    NV_R(31, R(3) + 4);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(31);
    BL(0x8027A49Cu, OSLockMutex_801B2E60);
    BL(0x8027A4A0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A4A8u, OSLockMutex_801B2E60);
    R(4) = R(30);
    R(3) = R(29) + 28;
    BL(0x8027A4B4u, hle_fn_8026A420);
    BL(0x8027A4B8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A4C0u, OSUnlockMutex_801B2F40);
    R(3) = R(31);
    BL(0x8027A4C8u, OSUnlockMutex_801B2F40);
}

/* 0x8027A4F0: calls fn_80268C60, fn_80268D90, fn_80268EC0; a 32-byte frame */
static void nsnd_7a4f0(GM_CTX) {
    I2_FN(0x8027A4F0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8027A518u, hle_fn_80268C60);
    R(4) = R(29);
    R(5) = R(30);
    R(6) = R(31);
    BL(0x8027A528u, hle_fn_80268D90);
    BL(0x8027A52Cu, hle_fn_80268C60);
    R(4) = R(29);
    R(5) = R(30);
    R(6) = R(31);
    BL(0x8027A53Cu, hle_fn_80268EC0);
}

/* 0x8027A610: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void nsnd_7a610(GM_CTX) {
    I2_FN(0x8027A610u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8027A63Cu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8027A64Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8027A670: calls fn_8027B5F0, OSLockMutex, nw4r::snd::detail::BasicSound::Stop, OSUnlockMutex,
 * nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 32-byte frame */
static void nsnd_7a670(GM_CTX) {
    I2_FN(0x8027A670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8027A6A0u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027A6A8u, OSLockMutex_801B2E60);
        NV_R(31, gm_u32(R(28) + 4));
        NV_R(30, R(28) + 4);
        for (;;) {
            if (CMPU(R(31), R(30)) != 0) {
                GM_LOOP();
                R(3) = R(31);
                NV_R(31, gm_u32(R(31) + 0));
                R(3) = R(3) - 248;
                R(4) = 0;
                BL(0x8027A6C8u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
            } else {
                break;
            }
        }
        BL(0x8027A6D4u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027A6DCu, OSUnlockMutex_801B2F40);
        { uint32_t a_ = R(28); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8027A6ECu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        { uint32_t a_ = R(28); R(3) = a_ + 0xCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8027A6FCu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(28), 0) != 0) {
            R(3) = R(28);
            R(4) = 0;
            BL(0x8027A710u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(29), 0) > 0) {
            R(3) = R(28);
            BL(0x8027A720u, hle___dl__FPv);
        }
    }
    R(3) = R(28);
}

/* 0x8027A750: calls fn_8027B5F0, OSLockMutex, fn_802667F0, fn_8027AA00, OSUnlockMutex; a 32-byte
 * frame */
static void nsnd_7a750(GM_CTX) {
    I2_FN(0x8027A750u);
    NV_R(29, R(3));
    BL(0x8027A770u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A778u, OSLockMutex_801B2E60);
    NV_R(31, gm_u32(R(29) + 4));
    NV_R(30, R(29) + 4);
    for (;;) {
        if (CMPU(R(31), R(30)) != 0) {
            GM_LOOP();
            R(3) = R(31);
            NV_R(31, gm_u32(R(31) + 0));
            R(3) = R(3) - 248;
            BL(0x8027A794u, hle_fn_802667F0);
        } else {
            break;
        }
    }
    R(3) = R(29);
    BL(0x8027A7A4u, hle_fn_8027AA00);
    BL(0x8027A7A8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A7B0u, OSUnlockMutex_801B2F40);
}

/* 0x8027A7D0: calls fn_8027B5F0, OSLockMutex, nw4r::snd::detail::BasicSound::Stop, OSUnlockMutex; a
 * 32-byte frame */
static void nsnd_7a7d0(GM_CTX) {
    I2_FN(0x8027A7D0u);
    NV_R(30, R(3));
    NV_R(29, R(4));
    BL(0x8027A7F4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A7FCu, OSLockMutex_801B2E60);
    { uint32_t ea_ = R(30) + 4; R(31) = ld32(base, ea_); R(30) = ea_; }
    for (;;) {
        if (CMPU(R(31), R(30)) != 0) {
            GM_LOOP();
            R(3) = R(31);
            NV_R(31, gm_u32(R(31) + 0));
            R(4) = R(29);
            R(3) = R(3) - 248;
            BL(0x8027A818u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
        } else {
            break;
        }
    }
    BL(0x8027A824u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A82Cu, OSUnlockMutex_801B2F40);
}

/* 0x8027A850: calls fn_8027B5F0, OSLockMutex, nw4r::snd::detail::BasicSound::Pause, OSUnlockMutex;
 * a 32-byte frame */
static void nsnd_7a850(GM_CTX) {
    I2_FN(0x8027A850u);
    NV_R(30, R(3));
    NV_R(29, R(5));
    NV_R(28, R(4));
    BL(0x8027A87Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A884u, OSLockMutex_801B2E60);
    { uint32_t ea_ = R(30) + 4; R(31) = ld32(base, ea_); R(30) = ea_; }
    for (;;) {
        if (CMPU(R(31), R(30)) != 0) {
            GM_LOOP();
            R(3) = R(31);
            NV_R(31, gm_u32(R(31) + 0));
            R(4) = R(28);
            R(5) = R(29);
            R(3) = R(3) - 248;
            BL(0x8027A8A4u, hle_Pause__Q44nw4r3snd6detail10BasicSoundFbi);
        } else {
            break;
        }
    }
    BL(0x8027A8B0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A8B8u, OSUnlockMutex_801B2F40);
}

/* 0x8027A900: calls fn_8027B5F0, OSLockMutex, nw4r::ut::detail::LinkListImpl::Erase, OSUnlockMutex,
 * fn_80229160; a 32-byte frame */
static void nsnd_7a900(GM_CTX) {
    I2_FN(0x8027A900u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8027A924u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A92Cu, OSLockMutex_801B2E60);
    NV_R(31, R(30) + 256);
    R(3) = R(29) + 12;
    R(4) = R(31);
    BL(0x8027A93Cu, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    BL(0x8027A940u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A948u, OSUnlockMutex_801B2F40);
    BL(0x8027A94Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A954u, OSLockMutex_801B2E60);
    R(3) = gm_u32(R(29) + 16);
    R(0) = R(29) + 16;
    for (;;) {
        if (CMPU(R(3), R(0)) != 0) {
            GM_LOOP();
            R(5) = gm_u8(R(3) - 104);
            R(4) = gm_u32(R(3) - 176);
            R(5) = R(5) + R(4);
            if (CMPS(R(5), 127) <= 0) {
                { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                R(6) = R(5) & ~R(4);
            } else {
                R(6) = 127;
            }
            R(5) = gm_u8(R(30) + 152);
            R(4) = gm_u32(R(30) + 80);
            R(5) = R(5) + R(4);
            if (CMPS(R(5), 127) <= 0) {
                { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                R(4) = R(5) & ~R(4);
            } else {
                R(4) = 127;
            }
            if (CMPS(R(4), R(6)) < 0) {
                break;
            } else {
                R(3) = gm_u32(R(3) + 0);
            }
        } else {
            break;
        }
    }
    gm_set_u32(R(1) + 8, R(3));
    R(5) = R(31);
    R(3) = R(29) + 12;
    R(4) = R(1) + 8;
    BL(0x8027A9D0u, hle_fn_80229160);
    BL(0x8027A9D4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027A9DCu, OSUnlockMutex_801B2F40);
}

/* 0x8027AA00: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, __construct_array,
 * __register_global_object, fn_802290C0, fn_80229160; a 48-byte frame */
static void nsnd_7aa00(GM_CTX) {
    I2_FN(0x8027AA00u);
    NV_R(31, R(3));
    BL(0x8027AA1Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027AA24u, OSLockMutex_801B2E60);
    R(0) = gm_u32(R(31) + 12);
    if (CMPU(R(0), 0x2u) >= 0) {
        R(0) = gm_u8(D_8042AD38);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = GM_HA(D_803FCCB0);
            R(4) = GM_HA(FN_8027A5F0);
            R(5) = GM_HA(FN_8027A610);
            R(6) = 12;
            R(3) = D_803FCCB0;
            R(4) = FN_8027A5F0;
            R(5) = FN_8027A610;
            R(7) = 128;
            BL(0x8027AA70u, __construct_array_802DC9A0);
            R(4) = GM_HA(FN_8027AB90);
            R(5) = GM_HA(D_803FCCA0);
            R(4) = FN_8027AB90;
            R(3) = 0;
            R(5) = D_803FCCA0;
            BL(0x8027AA88u, __register_global_object_802DC780);
            R(0) = 1;
            gm_set_u8(D_8042AD38, R(0));
        }
        NV_R(30, GM_HA(D_803FCCB0));
        NV_R(30, D_803FCCB0);
        for (;;) {
            R(0) = gm_u32(R(31) + 12);
            if (CMPS(R(0), 0) != 0) {
                GM_LOOP();
                NV_R(29, gm_u32(R(31) + 16));
                R(3) = R(31) + 12;
                gm_set_u32(R(1) + 20, R(29));
                R(4) = R(1) + 20;
                BL(0x8027AAB0u, hle_fn_802290C0);
                R(3) = gm_u8(R(29) - 104);
                R(0) = gm_u32(R(29) - 176);
                R(3) = R(3) + R(0);
                if (CMPS(R(3), 127) <= 0) {
                    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                    R(0) = R(3) & ~R(0);
                } else {
                    R(0) = 127;
                }
                R(0) = (int32_t)R(0) * 12;
                R(5) = R(29);
                R(4) = R(1) + 16;
                R(3) = R(30) + R(0);
                R(0) = R(3) + 4;
                gm_set_u32(R(1) + 16, R(0));
                BL(0x8027AAF0u, hle_fn_80229160);
            } else {
                break;
            }
        }
        NV_R(29, GM_HA(D_803FCCB0));
        NV_R(30, R(31) + 16);
        NV_R(29, D_803FCCB0);
        NV_R(27, 0);
        for (;;) {
            R(0) = gm_u32(R(29) + 0);
            if (CMPS(R(0), 0) != 0) {
                for (;;) {
                    R(0) = gm_u32(R(29) + 0);
                    if (CMPS(R(0), 0) != 0) {
                        GM_LOOP();
                        NV_R(28, gm_u32(R(29) + 4));
                        R(3) = R(29);
                        gm_set_u32(R(1) + 12, R(28));
                        R(4) = R(1) + 12;
                        BL(0x8027AB30u, hle_fn_802290C0);
                        gm_set_u32(R(1) + 8, R(30));
                        R(5) = R(28);
                        R(3) = R(31) + 12;
                        R(4) = R(1) + 8;
                        BL(0x8027AB44u, hle_fn_80229160);
                    } else {
                        break;
                    }
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(29, R(29) + 12);
            if (CMPS(R(27), 128) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        BL(0x8027AB64u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027AB6Cu, OSUnlockMutex_801B2F40);
    } else {
        BL(0x8027AA34u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027AA3Cu, OSUnlockMutex_801B2F40);
    }
    R(11) = R(1) + 48;
}

/* 0x8027AB90: calls __destroy_arr */
static void nsnd_7ab90(GM_CTX) {
    R(3) = GM_HA(D_803FCCB0);
    R(4) = GM_HA(FN_8027A610);
    R(3) = D_803FCCB0;
    R(5) = 12;
    R(4) = FN_8027A610;
    R(6) = 128;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x8027ABB0: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_80229160, fn_80267320; virtual
 * calls; a 32-byte frame */
static void nsnd_7abb0(GM_CTX) {
    I2_FN(0x8027ABB0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8027ABD4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027ABDCu, OSLockMutex_801B2E60);
    R(3) = gm_u8(R(31) + 152);
    R(0) = gm_u32(R(31) + 80);
    R(3) = R(3) + R(0);
    if (CMPS(R(3), 127) <= 0) {
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        NV_R(29, R(3) & ~R(0));
    } else {
        NV_R(29, 127);
    }
    R(0) = gm_u32(R(30) + 36);
    if (CMPS(R(0), 0) != 0) {
        for (;;) {
            R(3) = gm_u32(R(30) + 0);
            R(0) = gm_u32(R(30) + 36);
            if (CMPS(R(3), R(0)) >= 0) {
                GM_LOOP();
                R(0) = gm_u32(R(30) + 16);
                { uint32_t a_ = R(0); R(3) = a_ + 0xFFFFFF00u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = gm_u8(R(3) + 152);
                    R(0) = gm_u32(R(3) + 80);
                    R(4) = R(4) + R(0);
                    if (CMPS(R(4), 127) <= 0) {
                        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                        R(0) = R(4) & ~R(0);
                    } else {
                        R(0) = 127;
                    }
                    if (CMPS(R(29), R(0)) >= 0) {
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        ctx->lr = 0x8027AC94u; ppc_call_indirect(ctx, base, ctx->ctr);
                    } else {
                        BL(0x8027AC74u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x8027AC7Cu, OSUnlockMutex_801B2F40);
                        R(3) = 0;
                        return;
                    }
                } else {
                    BL(0x8027AC34u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x8027AC3Cu, OSUnlockMutex_801B2F40);
                    R(3) = 0;
                    return;
                }
            } else {
                R(0) = R(30) + 4;
                gm_set_u32(R(1) + 12, R(0));
                R(3) = R(30);
                R(4) = R(1) + 12;
                R(5) = R(31) + 248;
                BL(0x8027ACBCu, hle_fn_80229160);
                BL(0x8027ACC0u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x8027ACC8u, OSLockMutex_801B2E60);
                R(3) = gm_u32(R(30) + 16);
                R(0) = R(30) + 16;
                for (;;) {
                    if (CMPU(R(3), R(0)) != 0) {
                        GM_LOOP();
                        R(5) = gm_u8(R(3) - 104);
                        R(4) = gm_u32(R(3) - 176);
                        R(5) = R(5) + R(4);
                        if (CMPS(R(5), 127) <= 0) {
                            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(6) = R(5) & ~R(4);
                        } else {
                            R(6) = 127;
                        }
                        R(5) = gm_u8(R(31) + 152);
                        R(4) = gm_u32(R(31) + 80);
                        R(5) = R(5) + R(4);
                        if (CMPS(R(5), 127) <= 0) {
                            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                            R(4) = R(5) & ~R(4);
                        } else {
                            R(4) = 127;
                        }
                        if (CMPS(R(4), R(6)) < 0) {
                            break;
                        } else {
                            R(3) = gm_u32(R(3) + 0);
                        }
                    } else {
                        break;
                    }
                }
                gm_set_u32(R(1) + 8, R(3));
                R(3) = R(30) + 12;
                R(4) = R(1) + 8;
                R(5) = R(31) + 256;
                BL(0x8027AD48u, hle_fn_80229160);
                BL(0x8027AD4Cu, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x8027AD54u, OSUnlockMutex_801B2F40);
                R(3) = R(31);
                R(4) = R(30);
                BL(0x8027AD60u, hle_fn_80267320);
                BL(0x8027AD64u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x8027AD6Cu, OSUnlockMutex_801B2F40);
                R(3) = 1;
                return;
            }
        }
    } else {
        BL(0x8027AC10u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027AC18u, OSUnlockMutex_801B2F40);
        R(3) = 0;
    }
}

/* 0x8027AD90: calls fn_8027B5F0, OSLockMutex, nw4r::ut::detail::LinkListImpl::Erase, OSUnlockMutex,
 * fn_80267330; a 16-byte frame */
static void nsnd_7ad90(GM_CTX) {
    I2_FN(0x8027AD90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8027ADB0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027ADB8u, OSLockMutex_801B2E60);
    R(3) = R(30) + 12;
    R(4) = R(31) + 256;
    BL(0x8027ADC4u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    BL(0x8027ADC8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027ADD0u, OSUnlockMutex_801B2F40);
    BL(0x8027ADD4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027ADDCu, OSLockMutex_801B2E60);
    R(3) = R(30);
    R(4) = R(31) + 248;
    BL(0x8027ADE8u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(3) = R(31);
    R(4) = R(30);
    BL(0x8027ADF4u, hle_fn_80267330);
    BL(0x8027ADF8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027AE00u, OSUnlockMutex_801B2F40);
}

/* 0x8027AE20: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex; virtual calls; a 16-byte frame */
static void nsnd_7ae20(GM_CTX) {
    I2_FN(0x8027AE20u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8027AE40u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027AE48u, OSLockMutex_801B2E60);
    R(0) = gm_u32(R(30) + 40);
    if (CMPS(R(31), R(0)) <= 0) {
        { int32_t v_ = (int32_t)R(31); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(0) = R(31) & ~R(0);
    }
    gm_set_u32(R(30) + 36, R(0));
    for (;;) {
        R(3) = gm_u32(R(30) + 0);
        R(0) = gm_u32(R(30) + 36);
        if (CMPS(R(3), R(0)) > 0) {
            GM_LOOP();
            R(3) = gm_u32(R(30) + 16);
            { uint32_t ea_ = R(3) - 256; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x8027AE7Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            break;
        }
    }
    BL(0x8027AE90u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027AE98u, OSUnlockMutex_801B2F40);
}

/* 0x8027AEB0: a leaf */
static void nsnd_7aeb0(GM_CTX) {
    gm_set_u32(R(3) + 40, R(4));
}

/* 0x8027AEC0: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex; a 16-byte frame */
static void nsnd_7aec0(GM_CTX) {
    I2_FN(0x8027AEC0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8027AEE0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027AEE8u, OSLockMutex_801B2E60);
    R(3) = gm_u32(R(30) + 36);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 0);
        if (CMPS(R(0), R(3)) >= 0) {
            R(0) = gm_u32(R(30) + 16);
            { uint32_t a_ = R(0); R(4) = a_ + 0xFFFFFF00u; ctx->xer_ca = R(4) < a_; }
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(4) + 152);
                R(0) = gm_u32(R(4) + 80);
                R(3) = R(3) + R(0);
                if (CMPS(R(3), 127) <= 0) {
                    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                    R(0) = R(3) & ~R(0);
                } else {
                    R(0) = 127;
                }
                if (CMPS(R(31), R(0)) < 0) {
                    BL(0x8027AF64u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x8027AF6Cu, OSUnlockMutex_801B2F40);
                    R(3) = 0;
                    return;
                }
            } else {
                BL(0x8027AF24u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x8027AF2Cu, OSUnlockMutex_801B2F40);
                R(3) = 0;
                return;
            }
        }
        BL(0x8027AF78u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027AF80u, OSUnlockMutex_801B2F40);
        R(3) = 1;
    } else {
        BL(0x8027AEF8u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027AF00u, OSUnlockMutex_801B2F40);
        R(3) = 0;
    }
}

/* 0x8027AFA0: calls fn_8027B5F0, OSLockMutex, fn_80229160, OSUnlockMutex; a 32-byte frame */
static void nsnd_7afa0(GM_CTX) {
    I2_FN(0x8027AFA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8027AFC0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027AFC8u, OSLockMutex_801B2E60);
    gm_set_u32(R(31) + 8, R(30));
    R(0) = R(30) + 28;
    R(3) = R(30) + 24;
    R(4) = R(1) + 8;
    gm_set_u32(R(1) + 8, R(0));
    R(5) = R(31) + 24;
    BL(0x8027AFE4u, hle_fn_80229160);
    BL(0x8027AFE8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027AFF0u, OSUnlockMutex_801B2F40);
}

/* 0x8027B010: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_802290C0, fn_80270100, fn_80267300,
 * fn_80270060; a 32-byte frame */
static void nsnd_7b010(GM_CTX) {
    I2_FN(0x8027B010u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x8027B030u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027B038u, OSLockMutex_801B2E60);
    R(0) = gm_u32(R(31) + 24);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(31) + 28);
        R(3) = R(31) + 24;
        gm_set_u32(R(1) + 8, R(5));
        R(4) = R(1) + 8;
        NV_R(31, R(5) - 24);
        BL(0x8027B070u, hle_fn_802290C0);
        R(3) = R(31);
        R(4) = R(30);
        BL(0x8027B07Cu, hle_fn_80270100);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8027B088u, hle_fn_80267300);
        R(3) = R(31);
        BL(0x8027B090u, hle_fn_80270060);
        BL(0x8027B094u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027B09Cu, OSUnlockMutex_801B2F40);
        R(3) = R(31);
    } else {
        BL(0x8027B048u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027B050u, OSUnlockMutex_801B2F40);
        R(3) = 0;
    }
}

/* 0x8027B0C0: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_80270110, fn_80267310, fn_80229160;
 * a 32-byte frame */
static void nsnd_7b0c0(GM_CTX) {
    I2_FN(0x8027B0C0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8027B0E4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027B0ECu, OSLockMutex_801B2E60);
    NV_R(31, gm_u32(R(30) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x8027B114u, hle_fn_80270110);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8027B120u, hle_fn_80267310);
        R(0) = R(29) + 28;
        gm_set_u32(R(1) + 8, R(0));
        R(3) = R(29) + 24;
        R(4) = R(1) + 8;
        R(5) = R(31) + 24;
        BL(0x8027B138u, hle_fn_80229160);
        BL(0x8027B13Cu, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027B144u, OSUnlockMutex_801B2F40);
    } else {
        BL(0x8027B0FCu, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027B104u, OSUnlockMutex_801B2F40);
    }
}

/* ================================================================== nw4r::snd::SoundStartable (by address: the last named function at or before) */

/* 0x8027B160 nw4r::snd::SoundStartable::detail_StartSound(handle, id, startInfo): the sound set up
 * (the virtual detail_SetupSound, not held) and started; its result (0: started) */
#define SS_VT_SETUP_SOUND       12      /* SoundStartable::detail_SetupSound(handle, id, hold, startInfo) */
#define SH_SOUND                0       /* SoundHandle: BasicSound * (0: none attached) */
#define BS_ID                   156     /* BasicSound: u32 the sound's id */
static void nsnd_StartSound(GM_CTX) {
    I2_FN(0x8027B160u);
    R(7) = R(6);
    R(6) = 0;
    NV_R(31, R(4));
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + SS_VT_SETUP_SOUND);
    ctx->ctr = R(12);
    ctx->lr = 0x8027B18Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0)
        return;
    R(3) = gm_u32(R(31) + SH_SOUND);
    if (CMPS(R(3), 0) != 0)
        BL(0x8027B1A8u, hle_fn_80266230);       /* (by use) BasicSound::StartPrepared */
    R(3) = 0;
}

/* 0x8027B1C0 nw4r::snd::SoundStartable::detail_HoldSound(handle, id, startInfo): the same sound already
 * on the handle is only kept playing one more frame (its auto-stop counter 1); otherwise it is set up
 * (held), started and given the counter */
static void nsnd_HoldSound(GM_CTX) {
    I2_FN(0x8027B1C0u);
    NV_R(31, R(4));
    R(7) = gm_u32(R(4) + SH_SOUND);
    if (CMPS(R(7), 0) != 0) {
        R(0) = gm_u32(R(7) + BS_ID);           /* (the handle's id; -1 without a sound: not this branch) */
        if (CMPU(R(5), R(0)) == 0) {
            R(3) = R(7);
            R(4) = 1;
            BL(0x8027B204u, hle_fn_802666A0);   /* (by use) BasicSound::SetAutoStopCounter */
            R(3) = 0;
            return;
        }
    }
    R(12) = gm_u32(R(3));
    R(7) = R(6);
    R(4) = R(31);
    R(6) = 1;
    R(12) = gm_u32(R(12) + SS_VT_SETUP_SOUND);
    ctx->ctr = R(12);
    ctx->lr = 0x8027B228u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0)
        return;
    R(3) = gm_u32(R(31) + SH_SOUND);
    if (CMPS(R(3), 0) != 0)
        BL(0x8027B244u, hle_fn_80266230);
    R(3) = gm_u32(R(31) + SH_SOUND);
    R(4) = 1;
    BL(0x8027B250u, hle_fn_802666A0);
    R(3) = 0;
}

/* 0x8027B2E0: calls fn_801A3360, fn_80282EF0, fn_80282FE0, fn_80264AE0, fn_80264C00, fn_80267C40,
 * fn_80267D20; a 32-byte frame */
static void nsnd_7b2e0(GM_CTX) {
    I2_FN(0x8027B2E0u);
    NV_R(30, R(3));
    BL(0x8027B300u, fn_801A3360);
    NV_R(29, R(3));
    BL(0x8027B308u, hle_fn_80282EF0);
    R(4) = R(29);
    BL(0x8027B310u, hle_fn_80282FE0);
    NV_R(31, R(3));
    BL(0x8027B318u, hle_fn_80264AE0);
    R(4) = R(29);
    BL(0x8027B320u, hle_fn_80264C00);
    R(0) = gm_u32(R(30) + 12);
    R(4) = gm_u32(R(30) + 4);
    NV_R(31, R(31) + R(0));
    NV_R(30, R(3) + R(4));
    BL(0x8027B334u, hle_fn_80267C40);
    R(4) = R(29);
    BL(0x8027B33Cu, hle_fn_80267D20);
    R(0) = R(30) + R(31);
    R(3) = R(3) + R(0);
}

/* 0x8027B520: calls OSGetTick, fn_80260860; a 16-byte frame */
static void nsnd_7b520(GM_CTX) {
    I2_FN(0x8027B520u);
    R(0) = gm_u8(D_8042AD40);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8027B544u, hle_OSGetTick);
        NV_R(30, R(3));
        NV_R(31, 0x80000000u);
        for (;;) {
            BL(0x8027B56Cu, hle_fn_80260860);
            R(0) = gm_u32(R(3) + 80);
            R(0) = cntlzw(R(0));
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                GM_LOOP();
                BL(0x8027B554u, hle_OSGetTick);
                R(0) = gm_u32(R(31) + 248);
                R(3) = R(3) - R(30);
                R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                R(0) = divwu(R(3), R(0));
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    return;
                }
            } else {
                return;
            }
        }
    }
}

/* 0x8027B6B0: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void nsnd_7b6b0(GM_CTX) {
    I2_FN(0x8027B6B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x384u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8027B6E4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x378u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8027B6F4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8027B704u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8027B720: calls OSInitMessageQueue, OSInitThreadQueue, OSInitMutex, __register_global_object,
 * OSCreateThread, OSResumeThread; a 32-byte frame */
static void nsnd_7b720(GM_CTX) {
    I2_FN(0x8027B720u);
    R(0) = gm_u8(R(3) + 916);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(29, R(6));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 1);
        gm_set_u8(R(3) + 916, R(31));
        gm_set_u32(R(3) + 848, R(5));
        R(0) = gm_u8(D_8042AD48);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(30, GM_HA(D_80412BF0));
            R(0) = 0;
            NV_R(30, D_80412BF0);
            R(5) = 4;
            R(6) = R(30) + 892;
            gm_set_u32(R(30) + 848, R(0));
            R(7) = R(30) + 904;
            R(3) = R(30) + 800;
            gm_set_u32(R(30) + 876, R(0));
            R(4) = R(30) + 832;
            gm_set_u32(R(30) + 880, R(0));
            gm_set_u32(R(30) + 888, R(0));
            gm_set_u32(R(30) + 892, R(6));
            gm_set_u32(R(30) + 896, R(6));
            gm_set_u32(R(30) + 900, R(0));
            gm_set_u32(R(30) + 904, R(7));
            gm_set_u32(R(30) + 908, R(7));
            gm_set_u8(R(30) + 916, R(0));
            gm_set_u8(R(30) + 917, R(0));
            BL(0x8027B7C0u, OSInitMessageQueue_801B2390);
            R(3) = R(30) + 792;
            BL(0x8027B7C8u, hle_OSInitThreadQueue);
            R(3) = R(30) + 852;
            BL(0x8027B7D0u, OSInitMutex_801B2E20);
            R(4) = GM_HA(FN_8027B6B0);
            R(5) = GM_HA(D_80412BE0);
            R(3) = R(30);
            R(4) = FN_8027B6B0;
            R(5) = D_80412BE0;
            BL(0x8027B7E8u, __register_global_object_802DC780);
            gm_set_u8(D_8042AD48, R(31));
        }
        R(4) = GM_HA(FN_8027B960);
        R(5) = GM_HA(D_80412BF0);
        R(3) = R(26);
        R(7) = R(29);
        R(8) = R(27);
        R(4) = FN_8027B960;
        R(5) = D_80412BF0;
        R(6) = R(28) + R(29);
        R(9) = 0;
        BL(0x8027B814u, OSCreateThread_801B5130);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(26);
            BL(0x8027B828u, OSResumeThread_801B5860);
        }
        R(0) = (uint32_t)-(int32_t)R(31);
        R(0) = R(0) |R(31);
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 1;
    }
    R(11) = R(1) + 32;
}

/* 0x8027B850: calls OSInitMessageQueue, OSInitThreadQueue, OSInitMutex, __register_global_object,
 * OSSendMessage, fn_80282EF0, fn_802833B0; virtual calls; a 16-byte frame */
static void nsnd_7b850(GM_CTX) {
    I2_FN(0x8027B850u);
    R(0) = gm_u8(D_8042AD48);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, GM_HA(D_80412BF0));
        R(0) = 0;
        NV_R(30, D_80412BF0);
        R(5) = 4;
        R(6) = R(30) + 892;
        gm_set_u32(R(30) + 848, R(0));
        R(7) = R(30) + 904;
        R(3) = R(30) + 800;
        gm_set_u32(R(30) + 876, R(0));
        R(4) = R(30) + 832;
        gm_set_u32(R(30) + 880, R(0));
        gm_set_u32(R(30) + 888, R(0));
        gm_set_u32(R(30) + 892, R(6));
        gm_set_u32(R(30) + 896, R(6));
        gm_set_u32(R(30) + 900, R(0));
        gm_set_u32(R(30) + 904, R(7));
        gm_set_u32(R(30) + 908, R(7));
        gm_set_u8(R(30) + 916, R(0));
        gm_set_u8(R(30) + 917, R(0));
        BL(0x8027B8C0u, OSInitMessageQueue_801B2390);
        R(3) = R(30) + 792;
        BL(0x8027B8C8u, hle_OSInitThreadQueue);
        R(3) = R(30) + 852;
        BL(0x8027B8D0u, OSInitMutex_801B2E20);
        R(4) = GM_HA(FN_8027B6B0);
        R(5) = GM_HA(D_80412BE0);
        R(3) = R(30);
        R(4) = FN_8027B6B0;
        R(5) = D_80412BE0;
        BL(0x8027B8E8u, __register_global_object_802DC780);
        R(0) = 1;
        gm_set_u8(D_8042AD48, R(0));
    }
    NV_R(30, GM_HA(D_80412BF0));
    NV_R(30, D_80412BF0);
    R(0) = gm_u8(R(30) + 917);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30) + 800;
        R(4) = 1;
        R(5) = 0;
        BL(0x8027B914u, OSSendMessage_801B23F0);
    }
    { uint32_t ea_ = R(30) + 904; R(31) = ld32(base, ea_); R(30) = ea_; }
    for (;;) {
        if (CMPU(R(31), R(30)) != 0) {
            GM_LOOP();
            R(3) = R(31);
            NV_R(31, gm_u32(R(31) + 0));
            R(12) = gm_u32(R(3) + 8);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x8027B934u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            break;
        }
    }
    BL(0x8027B940u, hle_fn_80282EF0);
    BL(0x8027B944u, hle_fn_802833B0);
}

/* 0x8027B960: calls fn_80260860, fn_80260ED0, OSReceiveMessage, fn_8027BAF0, fn_80260F40; virtual
 * calls; a 32-byte frame */
static void nsnd_7b960(GM_CTX) {
    I2_FN(0x8027B960u);
    NV_R(29, R(3));
    BL(0x8027B980u, hle_fn_80260860);
    R(5) = GM_HA(FN_8027B850);
    R(4) = R(29) + 876;
    R(5) = FN_8027B850;
    BL(0x8027B990u, hle_fn_80260ED0);
    for (;;) {
        R(3) = R(29) + 800;
        R(4) = R(1) + 8;
        R(5) = 1;
        BL(0x8027B9A0u, OSReceiveMessage_801B24C0);
        R(0) = gm_u32(R(1) + 8);
        if (CMPU(R(0), 0x1u) != 0) {
            if (CMPU(R(0), 0x2u) != 0) {
                GM_LOOP();
            } else {
                break;
            }
        } else {
            R(3) = R(29);
            BL(0x8027B9B4u, hle_fn_8027BAF0);
            GM_LOOP();
        }
    }
    NV_R(31, gm_u32(R(29) + 904));
    NV_R(30, R(29) + 904);
    for (;;) {
        if (CMPU(R(31), R(30)) != 0) {
            GM_LOOP();
            R(3) = R(31);
            NV_R(31, gm_u32(R(31) + 0));
            R(12) = gm_u32(R(3) + 8);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x8027B9E4u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            break;
        }
    }
    BL(0x8027B9F0u, hle_fn_80260860);
    R(4) = R(29) + 876;
    BL(0x8027B9F8u, hle_fn_80260F40);
    R(3) = 0;
}

/* 0x8027BA20: calls OSLockMutex, fn_80229160, OSUnlockMutex; a 32-byte frame */
static void nsnd_7ba20(GM_CTX) {
    I2_FN(0x8027BA20u);
    NV_R(31, R(3) + 852);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(31);
    BL(0x8027BA4Cu, OSLockMutex_801B2E60);
    R(0) = R(29) + 904;
    gm_set_u32(R(1) + 8, R(0));
    R(5) = R(30);
    R(3) = R(29) + 900;
    R(4) = R(1) + 8;
    BL(0x8027BA64u, hle_fn_80229160);
    R(3) = R(31);
    BL(0x8027BA6Cu, OSUnlockMutex_801B2F40);
}

/* 0x8027BA90: calls OSLockMutex, nw4r::ut::detail::LinkListImpl::Erase, OSUnlockMutex; a 32-byte
 * frame */
static void nsnd_7ba90(GM_CTX) {
    I2_FN(0x8027BA90u);
    NV_R(31, R(3) + 852);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(31);
    BL(0x8027BABCu, OSLockMutex_801B2E60);
    R(4) = R(30);
    R(3) = R(29) + 900;
    BL(0x8027BAC8u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(3) = R(31);
    BL(0x8027BAD0u, OSUnlockMutex_801B2F40);
}

/* 0x8027BAF0: calls OSLockMutex, OSGetTick, fn_80264AE0, fn_80265100, fn_80260860, fn_80260AF0,
 * fn_80267C40, fn_80267DD0, fn_80283A30, fn_80282EF0, fn_80283300, OSUnlockMutex; virtual calls; a
 * 32-byte frame */
static void nsnd_7baf0(GM_CTX) {
    I2_FN(0x8027BAF0u);
    NV_R(28, R(3) + 852);
    NV_R(27, R(3));
    R(3) = R(28);
    BL(0x8027BB14u, OSLockMutex_801B2E60);
    NV_R(31, gm_u32(R(27) + 892));
    NV_R(30, R(27) + 892);
    for (;;) {
        if (CMPU(R(31), R(30)) != 0) {
            GM_LOOP();
            R(3) = R(31);
            NV_R(31, gm_u32(R(31) + 0));
            R(12) = gm_u32(R(3) + 8);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x8027BB38u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            break;
        }
    }
    BL(0x8027BB44u, hle_OSGetTick);
    NV_R(29, R(3));
    BL(0x8027BB4Cu, hle_fn_80264AE0);
    BL(0x8027BB50u, hle_fn_80265100);
    BL(0x8027BB54u, hle_fn_80260860);
    BL(0x8027BB58u, hle_fn_80260AF0);
    NV_R(30, gm_u32(R(27) + 904));
    NV_R(31, R(27) + 904);
    for (;;) {
        if (CMPU(R(30), R(31)) != 0) {
            GM_LOOP();
            R(3) = R(30);
            NV_R(30, gm_u32(R(30) + 0));
            R(12) = gm_u32(R(3) + 8);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x8027BB7Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            break;
        }
    }
    BL(0x8027BB88u, hle_fn_80267C40);
    BL(0x8027BB8Cu, hle_fn_80267DD0);
    BL(0x8027BB90u, hle_fn_80283A30);
    BL(0x8027BB94u, hle_fn_80282EF0);
    BL(0x8027BB98u, hle_fn_80283300);
    BL(0x8027BB9Cu, hle_OSGetTick);
    R(0) = R(3) - R(29);
    NV_R(30, gm_u32(R(27) + 892));
    gm_set_u32(R(27) + 912, R(0));
    NV_R(31, R(27) + 892);
    for (;;) {
        if (CMPU(R(30), R(31)) != 0) {
            GM_LOOP();
            R(3) = R(30);
            NV_R(30, gm_u32(R(30) + 0));
            R(12) = gm_u32(R(3) + 8);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x8027BBC8u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            break;
        }
    }
    R(3) = R(28);
    BL(0x8027BBD8u, OSUnlockMutex_801B2F40);
    R(11) = R(1) + 32;
}

/* 0x8027BBF0: calls OSDisableInterrupts, memset, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_7bbf0(GM_CTX) {
    I2_FN(0x8027BBF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8027BC20u, OSDisableInterrupts_801B1140);
        R(4) = divwu(R(29), R(30));
        R(0) = 0;
        NV_R(31, R(3));
        gm_set_u32(R(27) + 0, R(28));
        R(3) = R(27) + 20;
        gm_set_u32(R(27) + 4, R(29));
        gm_set_u32(R(27) + 8, R(4));
        R(4) = 0;
        R(5) = 4;
        gm_set_u32(R(27) + 12, R(30));
        gm_set_u32(R(27) + 16, R(0));
        BL(0x8027BC50u, memset_800046B4);
        R(3) = R(31);
        BL(0x8027BC58u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 32;
}

/* 0x8027BC70: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_7bc70(GM_CTX) {
    I2_FN(0x8027BC70u);
    NV_R(31, R(3));
    BL(0x8027BC88u, OSDisableInterrupts_801B1140);
    R(0) = 0;
    gm_set_u32(R(31) + 0, R(0));
    gm_set_u32(R(31) + 4, R(0));
    gm_set_u32(R(31) + 8, R(0));
    gm_set_u32(R(31) + 12, R(0));
    BL(0x8027BCA0u, hle_OSRestoreInterrupts);
}

/* 0x8027BCC0: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_7bcc0(GM_CTX) {
    I2_FN(0x8027BCC0u);
    NV_R(31, R(3));
    BL(0x8027BCD8u, OSDisableInterrupts_801B1140);
    R(4) = gm_u32(R(31) + 12);
    R(0) = gm_u32(R(31) + 16);
    if (CMPS(R(0), R(4)) < 0) {
        R(0) = R(4) + 7;
        R(8) = 0;
        R(4) = R(0) & 0xFFFFFFF8u;
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7u) != 0; R(4) = (uint32_t)(v_ >> 3); }
        R(0) = 8;
        { uint64_t t_ = (uint64_t)(uint32_t)(R(4)) + (uint32_t)(0) + ctx->xer_ca; R(7) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        for (;;) {
            if (CMPS(R(8), R(7)) < 0) {
                GM_LOOP();
                R(6) = R(31) + R(8);
                R(5) = gm_u8(R(6) + 20);
                if (CMPU(R(5), 0xFFu) != 0) {
                    R(9) = 1;
                    R(10) = 0;
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(4) = R(5) &R(9);
                        CR0(ctx, R(4));
                        if (!CR_BIT(ctx, 2)) {
                            R(9) = rotl32(R(9), 1) & 0xFEu;
                            R(10) = R(10) + 1;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        } else {
                            R(4) = gm_u8(R(6) + 20);
                            R(0) = rotl32(R(8), 3) & 0xFFFFFFF8u;
                            R(0) = R(10) + R(0);
                            R(4) = R(4) |R(9);
                            gm_set_u8(R(6) + 20, R(4));
                            R(4) = gm_u32(R(31) + 8);
                            R(5) = gm_u32(R(31) + 16);
                            R(4) = (int32_t)R(4) * (int32_t)R(0);
                            R(0) = gm_u32(R(31) + 0);
                            R(5) = R(5) + 1;
                            gm_set_u32(R(31) + 16, R(5));
                            NV_R(31, R(4) + R(0));
                            BL(0x8027BD6Cu, hle_OSRestoreInterrupts);
                            R(3) = R(31);
                            return;
                        }
                    }
                }
                R(8) = R(8) + 1;
            } else {
                BL(0x8027BD90u, hle_OSRestoreInterrupts);
                R(3) = 0;
                return;
            }
        }
    } else {
        BL(0x8027BCECu, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
}

/* 0x8027BDB0: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_7bdb0(GM_CTX) {
    I2_FN(0x8027BDB0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8027BDD0u, OSDisableInterrupts_801B1140);
    R(5) = gm_u32(R(30) + 0);
    R(4) = 1;
    R(0) = gm_u32(R(30) + 8);
    R(5) = R(31) - R(5);
    R(5) = divwu(R(5), R(0));
    R(0) = rotl32(R(5), 29) & 0x1FFFFFFFu;
    R(6) = R(30) + R(0);
    R(0) = R(5) & 0x7u;
    R(5) = gm_u8(R(6) + 20);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(5) & ~R(0);
    gm_set_u8(R(6) + 20, R(0));
    R(4) = gm_u32(R(30) + 16);
    R(0) = R(4) - 1;
    gm_set_u32(R(30) + 16, R(0));
    BL(0x8027BE10u, hle_OSRestoreInterrupts);
}

/* 0x8027C3E0: calls fn_80283A60; a 16-byte frame */
static void nsnd_7c3e0(GM_CTX) {
    I2_FN(0x8027C3E0u);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 8);
        R(3) = gm_u8(R(4) + 24);
        R(5) = R(4) + 8;
        R(4) = gm_u32(R(4) + 28);
        BL(0x8027C414u, hle_fn_80283A60);
        R(3) = gm_u8(R(3) + 0);
    } else {
        R(3) = 0;
    }
}

/* 0x8027C8B0: calls fn_8027FD90, __dl__FPv; a 16-byte frame */
static void nsnd_7c8b0(GM_CTX) {
    I2_FN(0x8027C8B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8027C8DCu, hle_fn_8027FD90);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8027C8ECu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8027C970: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_8026D9B0, __destroy_arr,
 * nw4r::ut::detail::LinkListImpl::__dt, fn_8027FD90, __dl__FPv; virtual calls; a 32-byte frame */
static void nsnd_7c970(GM_CTX) {
    I2_FN(0x8027C970u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034F1A0);
        R(12) = VT_8034F1A0;
        gm_set_u32(R(3) + 0, R(12));
        R(0) = R(12) + 36;
        gm_set_u32(R(3) + 188, R(0));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8027C9B8u; ppc_call_indirect(ctx, base, ctx->ctr);
        BL(0x8027C9BCu, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027C9C4u, OSLockMutex_801B2E60);
        R(0) = gm_u8(R(29) + 256);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, 0);
            gm_set_u32(R(29) + 2052, R(31));
            R(3) = R(29) + 384;
            R(4) = R(29) + 388;
            R(5) = 1664;
            BL(0x8027C9F8u, hle_fn_8026D9B0);
            gm_set_u8(R(29) + 256, R(31));
            BL(0x8027CA00u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x8027CA08u, OSUnlockMutex_801B2F40);
        } else {
            BL(0x8027C9D4u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x8027C9DCu, OSUnlockMutex_801B2F40);
        }
        R(4) = GM_HA(FN_8027C910);
        R(3) = R(29) + 388;
        R(4) = FN_8027C910;
        R(5) = 52;
        R(6) = 32;
        BL(0x8027CA20u, __destroy_arr_802DCA98);
        { uint32_t a_ = R(29); R(3) = a_ + 0x174u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8027CA30u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x154u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8027CA40u, hle_fn_8027FD90);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x8027CA50u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x8027CA70: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_8026D9B0, fn_8027D520,
 * OSDisableInterrupts, fn_8027BCC0, fn_8027BDB0, OSRestoreInterrupts; virtual calls; a 32-byte
 * frame */
static void nsnd_7ca70(GM_CTX) {
    I2_FN(0x8027CA70u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    NV_R(28, R(5));
    NV_R(27, R(6));
    NV_R(26, R(7));
    BL(0x8027CA9Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027CAA4u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(31) + 256);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8027CAC4u; ppc_call_indirect(ctx, base, ctx->ctr);
        BL(0x8027CAC8u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027CAD0u, OSLockMutex_801B2E60);
        R(0) = gm_u8(R(31) + 256);
        if (CMPS(R(0), 0) != 0) {
            NV_R(29, 0);
            gm_set_u32(R(31) + 2052, R(29));
            R(3) = R(31) + 384;
            R(4) = R(31) + 388;
            R(5) = 1664;
            BL(0x8027CB04u, hle_fn_8026D9B0);
            gm_set_u8(R(31) + 256, R(29));
            BL(0x8027CB0Cu, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x8027CB14u, OSUnlockMutex_801B2F40);
        } else {
            BL(0x8027CAE0u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x8027CAE8u, OSUnlockMutex_801B2F40);
        }
    }
    R(3) = R(31);
    BL(0x8027CB1Cu, hle_fn_8027D520);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 16);
    R(0) = 16;
    if (!CR_BIT(ctx, 1)) {
        R(0) = R(28);
    }
    gm_set_u32(R(31) + 2064, R(0));
    R(4) = R(31);
    R(5) = 0;
    R(0) = 1;
    for (;;) {
        if (CMPS(R(27), 0) != 0) {
            GM_LOOP();
            R(3) = R(27) & 0x1u;
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(5), 8) >= 0) {
                    break;
                } else {
                    gm_set_u8(R(4) + 2904, R(0));
                }
            }
            NV_R(27, rotl32(R(27), 31) & 0x7FFFFFFFu);
            R(4) = R(4) + 56;
            R(5) = R(5) + 1;
        } else {
            break;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 8);
    R(0) = 8;
    if (!CR_BIT(ctx, 1)) {
        R(0) = R(5);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(31) + 2060, R(0));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(31) + 2068, R(26));
        gm_set_u32(R(31) + 2052, R(30));
        BL(0x8027CBA4u, OSDisableInterrupts_801B1140);
        R(0) = gm_u32(R(31) + 2064);
        NV_R(30, R(3));
        if (CMPS(R(0), 0) > 0) {
            NV_R(28, R(31));
            NV_R(27, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 2064);
                if (CMPS(R(27), R(0)) < 0) {
                    GM_LOOP();
                    R(3) = gm_u32(R(31) + 2052);
                    BL(0x8027CBC8u, hle_fn_8027BCC0);
                    if (CMPS(R(3), 0) != 0) {
                        gm_set_u32(R(28) + 2072, R(3));
                        NV_R(28, R(28) + 52);
                        NV_R(27, R(27) + 1);
                    } else {
                        NV_R(26, R(31));
                        NV_R(28, 0);
                        NV_R(29, 0);
                        for (;;) {
                            if (CMPS(R(28), R(27)) < 0) {
                                GM_LOOP();
                                R(3) = gm_u32(R(31) + 2052);
                                R(4) = gm_u32(R(26) + 2072);
                                BL(0x8027CBECu, hle_fn_8027BDB0);
                                gm_set_u32(R(26) + 2072, R(29));
                                NV_R(26, R(26) + 52);
                                NV_R(28, R(28) + 1);
                            } else {
                                break;
                            }
                        }
                        R(0) = 0;
                        break;
                    }
                } else {
                    R(0) = 1;
                    break;
                }
            }
            if (CMPS(R(0), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(31) + 271, R(0));
            } else {
                R(3) = R(30);
                BL(0x8027CC34u, hle_OSRestoreInterrupts);
                BL(0x8027CC38u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x8027CC40u, OSUnlockMutex_801B2F40);
                R(3) = 1;
                R(11) = R(1) + 32;
                return;
            }
        }
        R(3) = R(30);
        BL(0x8027CC58u, hle_OSRestoreInterrupts);
        R(0) = 1;
        gm_set_u8(R(31) + 256, R(0));
        BL(0x8027CC64u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027CC6Cu, OSUnlockMutex_801B2F40);
        R(3) = 0;
    } else {
        BL(0x8027CB88u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027CB90u, OSUnlockMutex_801B2F40);
        R(3) = 2;
    }
    R(11) = R(1) + 32;
}

/* 0x8027CC90: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_8026D9B0; virtual calls; a 16-byte
 * frame */
static void nsnd_7cc90(GM_CTX) {
    I2_FN(0x8027CC90u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x8027CCB8u; ppc_call_indirect(ctx, base, ctx->ctr);
    BL(0x8027CCBCu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027CCC4u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(30) + 256);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, 0);
        gm_set_u32(R(30) + 2052, R(31));
        R(3) = R(30) + 384;
        R(4) = R(30) + 388;
        R(5) = 1664;
        BL(0x8027CCF8u, hle_fn_8026D9B0);
        gm_set_u8(R(30) + 256, R(31));
        BL(0x8027CD00u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027CD08u, OSUnlockMutex_801B2F40);
    } else {
        BL(0x8027CCD4u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027CCDCu, OSUnlockMutex_801B2F40);
    }
}

/* 0x8027CD20: calls fn_8027B5F0, OSLockMutex, fn_8027BA20, fn_8027FDD0, fn_8027FF60, OSUnlockMutex;
 * a 32-byte frame */
static void nsnd_7cd20(GM_CTX) {
    I2_FN(0x8027CD20u);
    NV_R(31, R(4));
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(3));
    BL(0x8027CD50u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027CD58u, OSLockMutex_801B2E60);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    R(3) = 0;
    R(0) = 1;
    gm_set_u32(R(28) + 2056, R(31));
    NV_R(31, R(28));
    gm_set_u32(R(28) + 332, R(29));
    gm_set_u32(R(28) + 336, R(30));
    gm_set_u8(R(28) + 260, R(3));
    gm_set_u8(R(28) + 261, R(3));
    gm_set_u8(R(28) + 262, R(3));
    gm_set_u8(R(28) + 257, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(28) + 180);
    }
    BL(0x8027CD90u, hle_fn_8027B5F0);
    R(4) = R(31);
    BL(0x8027CD98u, hle_fn_8027BA20);
    R(4) = gm_u32(R(28) + 2056);
    NV_R(31, R(28) + 340);
    R(3) = gm_u32(R(28) + 332);
    R(0) = gm_u32(R(28) + 336);
    gm_set_u32(R(28) + 356, R(28));
    gm_set_u32(R(28) + 360, R(4));
    gm_set_u32(R(28) + 364, R(3));
    gm_set_u32(R(28) + 368, R(0));
    BL(0x8027CDBCu, hle_fn_8027FDD0);
    R(4) = R(31);
    R(5) = 1;
    BL(0x8027CDC8u, hle_fn_8027FF60);
    BL(0x8027CDCCu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027CDD4u, OSUnlockMutex_801B2F40);
    R(3) = 1;
}

/* 0x8027CE00: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_8027DDD0, fn_8027BDB0, fn_8027EDE0,
 * OSDisableInterrupts, fn_80281170, fn_80281C00, fn_80281370, OSRestoreInterrupts, fn_8027E8A0,
 * fn_8027ED20; a 192-byte frame */
static void nsnd_7ce00(GM_CTX) {
    I2_FN(0x8027CE00u);
    NV_R(26, R(3));
    BL(0x8027CE1Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027CE24u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(26) + 259);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(26) + 258);
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u32(R(26) + 2068);
            R(3) = R(26);
            BL(0x8027CE5Cu, hle_fn_8027DDD0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                gm_set_u32(R(1) + 16, R(0));
                R(3) = R(26);
                R(4) = R(1) + 16;
                gm_set_u32(R(1) + 12, R(0));
                R(5) = R(1) + 12;
                R(6) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(0));
                BL(0x8027CED8u, hle_fn_8027EDE0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(26) + 284);
                    NV_R(29, 0);
                    R(0) = gm_u32(R(26) + 308);
                    R(4) = gm_u32(R(26) + 192);
                    R(5) = (int32_t)R(3) * (int32_t)R(0);
                    R(3) = gm_u32(R(26) + 272);
                    R(0) = gm_u32(R(1) + 8);
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
                    R(0) = R(3) + R(0);
                    gm_set_u32(R(26) + 272, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = rotl32(R(5), 29) & 0x1FFFFFFFu;
                        R(3) = R(5) & 0x7u;
                        CR0(ctx, R(3));
                        NV_R(29, (int32_t)R(0) * 14);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = R(3) - 1;
                            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                            NV_R(29, R(29) + R(0));
                        }
                    } else {
                        if (CMPS(R(4), 2) == 0) {
                            NV_R(29, R(5));
                        } else {
                            if (CMPS(R(4), 1) == 0) {
                                NV_R(29, rotl32(R(5), 31) & 0x7FFFFFFFu);
                            }
                        }
                    }
                    NV_R(28, R(26) + 2904);
                    NV_R(27, 0);
                    NV_R(30, 1);
                    NV_R(31, 0);
                    for (;;) {
                        R(0) = gm_u32(R(26) + 2060);
                        if (CMPS(R(27), R(0)) < 0) {
                            GM_LOOP();
                            R(0) = gm_u8(R(28) + 0);
                            if (CMPS(R(0), 0) != 0) {
                                R(0) = gm_u32(R(26) + 192);
                                R(3) = R(1) + 48;
                                gm_set_u32(R(1) + 24, R(0));
                                R(4) = 0;
                                gm_set_u8(R(1) + 28, R(30));
                                R(0) = gm_u32(R(28) + 12);
                                gm_set_u32(R(1) + 32, R(0));
                                R(0) = gm_u32(R(26) + 204);
                                gm_set_u32(R(1) + 36, R(0));
                                gm_set_u32(R(1) + 40, R(31));
                                gm_set_u32(R(1) + 44, R(29));
                                for (;;) {
                                    R(0) = gm_u32(R(28) + 12);
                                    if (CMPS(R(4), R(0)) < 0) {
                                        GM_LOOP();
                                        if (CMPS(R(4), 2) < 0) {
                                            R(5) = R(28) + R(4);
                                            R(0) = gm_u8(R(5) + 16);
                                            if (CMPS(R(0), 16) < 0) {
                                                R(0) = (int32_t)R(0) * 52;
                                                R(5) = R(26) + R(0);
                                                R(6) = R(5) + 2072;
                                            } else {
                                                R(6) = 0;
                                            }
                                        } else {
                                            R(6) = 0;
                                        }
                                        if (CMPS(R(6), 0) != 0) {
                                            R(0) = gm_u32(R(6) + 0);
                                            gm_set_u32(R(3) + 0, R(0));
                                            R(0) = gm_u32(R(6) + 8);
                                            R(5) = gm_u32(R(6) + 4);
                                            gm_set_u32(R(3) + 4, R(5));
                                            gm_set_u32(R(3) + 8, R(0));
                                            R(0) = gm_u32(R(6) + 16);
                                            R(5) = gm_u32(R(6) + 12);
                                            gm_set_u32(R(3) + 12, R(5));
                                            gm_set_u32(R(3) + 16, R(0));
                                            R(0) = gm_u32(R(6) + 24);
                                            R(5) = gm_u32(R(6) + 20);
                                            gm_set_u32(R(3) + 20, R(5));
                                            gm_set_u32(R(3) + 24, R(0));
                                            R(0) = gm_u32(R(6) + 32);
                                            R(5) = gm_u32(R(6) + 28);
                                            gm_set_u32(R(3) + 28, R(5));
                                            gm_set_u32(R(3) + 32, R(0));
                                            R(0) = gm_u16(R(6) + 36);
                                            gm_set_u16(R(3) + 36, R(0));
                                            R(0) = gm_u16(R(6) + 38);
                                            gm_set_u16(R(3) + 38, R(0));
                                            R(0) = gm_u16(R(6) + 40);
                                            gm_set_u16(R(3) + 40, R(0));
                                            R(0) = gm_u16(R(6) + 42);
                                            gm_set_u16(R(3) + 42, R(0));
                                            R(0) = gm_u16(R(6) + 44);
                                            gm_set_u16(R(3) + 44, R(0));
                                            R(0) = gm_u16(R(6) + 46);
                                            gm_set_u16(R(3) + 46, R(0));
                                            R(0) = gm_u16(R(6) + 48);
                                            gm_set_u16(R(3) + 48, R(0));
                                            R(5) = gm_u32(R(6) + 0);
                                            R(0) = gm_u8(R(5) + 0);
                                            gm_set_u16(R(3) + 38, R(0));
                                        }
                                        R(3) = R(3) + 52;
                                        R(4) = R(4) + 1;
                                    } else {
                                        break;
                                    }
                                }
                                BL(0x8027D090u, OSDisableInterrupts_801B1140);
                                R(0) = gm_u32(R(28) + 4);
                                NV_R(25, R(3));
                                if (CMPS(R(0), 0) != 0) {
                                    R(5) = gm_u32(R(1) + 12);
                                    R(3) = R(0);
                                    R(4) = R(1) + 24;
                                    BL(0x8027D0B0u, hle_fn_80281170);
                                    R(3) = gm_u32(R(28) + 4);
                                    R(4) = 1;
                                    BL(0x8027D0BCu, hle_fn_80281C00);
                                    R(3) = gm_u32(R(28) + 4);
                                    BL(0x8027D0C4u, hle_fn_80281370);
                                }
                                R(3) = R(25);
                                BL(0x8027D0CCu, hle_OSRestoreInterrupts);
                            }
                            NV_R(28, R(28) + 56);
                            NV_R(27, R(27) + 1);
                        } else {
                            break;
                        }
                    }
                    R(3) = gm_u32(R(26) + 224);
                    R(4) = gm_u32(R(1) + 16);
                    R(0) = R(3) - 2;
                    if (CMPU(R(4), R(0)) != 0) {
                        R(0) = R(3) - 1;
                        if (CMPU(R(4), R(0)) == 0) {
                            R(3) = R(26);
                            R(4) = 0;
                            BL(0x8027D11Cu, hle_fn_8027E8A0);
                        }
                    } else {
                        R(3) = R(26);
                        R(4) = 1;
                        BL(0x8027D100u, hle_fn_8027E8A0);
                    }
                    R(3) = R(26);
                    BL(0x8027D124u, hle_fn_8027ED20);
                    R(0) = 1;
                    gm_set_u8(R(26) + 258, R(0));
                } else {
                    BL(0x8027CEE4u, hle_fn_8027B5F0);
                    R(3) = R(3) + 852;
                    BL(0x8027CEECu, OSUnlockMutex_801B2F40);
                    R(3) = 0;
                    R(11) = R(1) + 192;
                    return;
                }
            } else {
                NV_R(28, R(26));
                NV_R(27, 0);
                NV_R(25, 0);
                for (;;) {
                    R(0) = gm_u32(R(26) + 2064);
                    if (CMPS(R(27), R(0)) < 0) {
                        GM_LOOP();
                        R(4) = gm_u32(R(28) + 2072);
                        if (CMPS(R(4), 0) != 0) {
                            R(3) = gm_u32(R(26) + 2052);
                            BL(0x8027CE88u, hle_fn_8027BDB0);
                            gm_set_u32(R(28) + 2072, R(25));
                        }
                        NV_R(28, R(28) + 52);
                        NV_R(27, R(27) + 1);
                    } else {
                        break;
                    }
                }
                BL(0x8027CEA4u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x8027CEACu, OSUnlockMutex_801B2F40);
                R(3) = 0;
                R(11) = R(1) + 192;
                return;
            }
        }
        BL(0x8027D130u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027D138u, OSUnlockMutex_801B2F40);
        R(3) = 1;
    } else {
        BL(0x8027CE34u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027CE3Cu, OSUnlockMutex_801B2F40);
        R(3) = 0;
    }
    R(11) = R(1) + 192;
}

/* 0x8027D160: calls fn_8027B5F0, OSLockMutex, fn_80281390, fn_8027BA90, OSUnlockMutex, fn_8027FDD0,
 * fn_802802D0, OSDisableInterrupts, OSRestoreInterrupts, fn_8027BDB0, fn_802810A0; virtual calls; a
 * 32-byte frame */
static void nsnd_7d160(GM_CTX) {
    I2_FN(0x8027D160u);
    NV_R(31, R(3));
    BL(0x8027D17Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027D184u, OSLockMutex_801B2E60);
    NV_R(27, R(31));
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u8(R(27) + 2904);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(27) + 2908);
            if (CMPS(R(3), 0) != 0) {
                BL(0x8027D1A8u, hle_fn_80281390);
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(27, R(27) + 56);
        if (CMPS(R(28), 8) < 0) {
            GM_LOOP();
        } else {
            break;
        }
    }
    R(0) = gm_u8(R(31) + 257);
    if (CMPS(R(0), 0) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        NV_R(28, R(31));
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, R(31) + 180);
        }
        BL(0x8027D1D8u, hle_fn_8027B5F0);
        R(4) = R(28);
        BL(0x8027D1E0u, hle_fn_8027BA90);
    }
    BL(0x8027D1E4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027D1ECu, OSUnlockMutex_801B2F40);
    BL(0x8027D1F0u, hle_fn_8027FDD0);
    R(4) = R(31) + 340;
    BL(0x8027D1F8u, hle_fn_802802D0);
    BL(0x8027D1FCu, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 372);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        for (;;) {
            R(0) = gm_u32(R(31) + 372);
            if (CMPS(R(0), 0) != 0) {
                GM_LOOP();
                NV_R(29, gm_u32(R(31) + 380));
                BL(0x8027D218u, hle_fn_8027FDD0);
                R(4) = R(29) - 44;
                BL(0x8027D220u, hle_fn_802802D0);
            } else {
                break;
            }
        }
    }
    R(3) = R(30);
    BL(0x8027D234u, hle_OSRestoreInterrupts);
    NV_R(27, R(31));
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 2064);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(4) = gm_u32(R(27) + 2072);
            if (CMPS(R(4), 0) != 0) {
                R(3) = gm_u32(R(31) + 2052);
                BL(0x8027D258u, hle_fn_8027BDB0);
                gm_set_u32(R(27) + 2072, R(29));
            }
            NV_R(27, R(27) + 52);
            NV_R(30, R(30) + 1);
        } else {
            break;
        }
    }
    BL(0x8027D274u, OSDisableInterrupts_801B1140);
    NV_R(29, R(3));
    NV_R(27, R(31) + 2904);
    NV_R(28, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 2060);
        if (CMPS(R(28), R(0)) < 0) {
            GM_LOOP();
            R(0) = gm_u8(R(27) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(27) + 4);
                if (CMPS(R(3), 0) != 0) {
                    BL(0x8027D2A4u, hle_fn_802810A0);
                    gm_set_u32(R(27) + 4, R(30));
                }
            }
            NV_R(27, R(27) + 56);
            NV_R(28, R(28) + 1);
        } else {
            break;
        }
    }
    R(3) = R(29);
    BL(0x8027D2C4u, hle_OSRestoreInterrupts);
    BL(0x8027D2C8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027D2D0u, OSLockMutex_801B2E60);
    R(3) = gm_u32(R(31) + 2056);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8027D2ECu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = 0;
        gm_set_u32(R(31) + 2056, R(0));
    }
    BL(0x8027D2F8u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027D300u, OSUnlockMutex_801B2F40);
    R(0) = 0;
    gm_set_u8(R(31) + 258, R(0));
    R(11) = R(1) + 32;
    gm_set_u8(R(31) + 259, R(0));
    gm_set_u8(R(31) + 257, R(0));
    BL(0x8027D318u, __restore_gpr_entry_802DCDC0);
}

/* 0x8027D330: calls fn_8027B5F0, OSLockMutex, fn_8027ED20, OSUnlockMutex; a 16-byte frame */
static void nsnd_7d330(GM_CTX) {
    I2_FN(0x8027D330u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8027D350u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027D358u, OSLockMutex_801B2E60);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    gm_set_u8(R(30) + 263, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(30) + 265, R(0));
    }
    R(3) = R(30);
    BL(0x8027D374u, hle_fn_8027ED20);
    BL(0x8027D378u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027D380u, OSUnlockMutex_801B2F40);
}

/* 0x8027D3A0: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex; a 16-byte frame */
static void nsnd_7d3a0(GM_CTX) {
    I2_FN(0x8027D3A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8027D3C0u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027D3C8u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(30) + 259);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u8(R(30) + 196);
        R(4) = gm_u32(R(30) + 204);
        R(0) = (uint32_t)-(int32_t)R(5);
        R(3) = gm_u32(R(30) + 212);
        R(5) = R(0) |R(5);
        R(0) = gm_u32(R(30) + 216);
        R(5) = rotl32(R(5), 1) & 0x1u;
        gm_set_u8(R(31) + 0, R(5));
        gm_set_u32(R(31) + 4, R(4));
        gm_set_u32(R(31) + 8, R(3));
        gm_set_u32(R(31) + 12, R(0));
        BL(0x8027D418u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027D420u, OSUnlockMutex_801B2F40);
        R(3) = 1;
    } else {
        BL(0x8027D3D8u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027D3E0u, OSUnlockMutex_801B2F40);
        R(3) = 0;
    }
}

/* 0x8027D440: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_802819D0; a 16-byte frame */
static void nsnd_7d440(GM_CTX) {
    I2_FN(0x8027D440u);
    NV_R(31, R(3));
    BL(0x8027D458u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x8027D460u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(31) + 257);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 2904);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(31) + 259);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(31) + 2908);
                R(5) = 0;
                if (CMPS(R(3), 0) != 0) {
                    BL(0x8027D4D4u, hle_fn_802819D0);
                    R(5) = R(3);
                }
                R(3) = gm_u32(R(31) + 312);
                R(0) = gm_u32(R(31) + 316);
                R(4) = gm_u32(R(31) + 232);
                R(0) = R(0) - R(3);
                R(0) = (int32_t)R(4) * (int32_t)R(0);
                NV_R(31, R(0) + R(5));
                BL(0x8027D4F4u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x8027D4FCu, OSUnlockMutex_801B2F40);
                R(3) = R(31);
            } else {
                BL(0x8027D4B0u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x8027D4B8u, OSUnlockMutex_801B2F40);
                R(3) = 0;
            }
        } else {
            BL(0x8027D490u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x8027D498u, OSUnlockMutex_801B2F40);
            R(3) = -1;
        }
    } else {
        BL(0x8027D470u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8027D478u, OSUnlockMutex_801B2F40);
        R(3) = -1;
    }
}

/* 0x8027DBD0: calls fn_8027EDE0, OSDisableInterrupts, fn_8027BCC0, fn_8027BDB0,
 * OSRestoreInterrupts; a 48-byte frame */
static void nsnd_7dbd0(GM_CTX) {
    I2_FN(0x8027DBD0u);
    R(5) = gm_u32(R(3) + 2052);
    R(0) = 0;
    NV_R(31, R(3));
    R(4) = R(1) + 16;
    NV_R(27, gm_u32(R(5) + 8));
    R(5) = R(1) + 12;
    R(6) = R(1) + 8;
    gm_set_u32(R(1) + 16, R(0));
    gm_set_u32(R(1) + 12, R(0));
    gm_set_u32(R(1) + 8, R(0));
    BL(0x8027DC10u, hle_fn_8027EDE0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(31) + 212);
        R(3) = gm_u32(R(31) + 232);
        R(0) = gm_u32(R(31) + 228);
        R(4) = divwu(R(4), R(3));
        R(3) = gm_u32(R(31) + 224);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 8192);
        gm_set_u32(R(31) + 284, R(0));
        R(3) = R(3) - 1;
        gm_set_u32(R(31) + 324, R(3));
        gm_set_u32(R(31) + 320, R(4));
        if (!CR_BIT(ctx, 1)) {
            R(0) = divwu(R(27), R(0));
            gm_set_u32(R(31) + 288, R(0));
            if (CMPS(R(0), 4) >= 0) {
                if (CMPS(R(0), 32) > 0) {
                    R(0) = 32;
                    gm_set_u32(R(31) + 288, R(0));
                }
                R(4) = gm_u32(R(31) + 288);
                R(3) = 0;
                R(0) = gm_u8(R(31) + 266);
                R(5) = R(4) - 1;
                gm_set_u32(R(31) + 292, R(5));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                gm_set_u32(R(31) + 280, R(5));
                R(0) = gm_u32(R(1) + 16);
                gm_set_u32(R(31) + 316, R(0));
                R(4) = gm_u32(R(1) + 16);
                gm_set_u32(R(31) + 304, R(4));
                gm_set_u32(R(31) + 300, R(3));
                gm_set_u32(R(31) + 312, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(31) + 324);
                    R(7) = R(5) + 1;
                    R(0) = gm_u32(R(31) + 320);
                    R(3) = R(6) - R(4);
                    R(4) = R(3) + 1;
                    R(3) = R(6) - R(0);
                    R(4) = R(7) - R(4);
                    R(3) = R(3) + 1;
                    R(0) = divw((int32_t)R(4), (int32_t)R(3));
                    R(0) = (int32_t)R(0) * (int32_t)R(3);
                    R(0) = R(4) - R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(5) = R(7);
                    }
                    gm_set_u32(R(31) + 296, R(5));
                } else {
                    R(0) = gm_u32(R(31) + 224);
                    gm_set_u32(R(31) + 296, R(0));
                }
                R(0) = gm_u32(R(31) + 296);
                gm_set_u32(R(31) + 308, R(0));
                BL(0x8027DD04u, OSDisableInterrupts_801B1140);
                R(0) = gm_u8(R(31) + 271);
                NV_R(30, R(3));
                if (CMPS(R(0), 0) == 0) {
                    NV_R(28, R(31));
                    NV_R(27, 0);
                    for (;;) {
                        R(0) = gm_u32(R(31) + 2064);
                        if (CMPS(R(27), R(0)) < 0) {
                            GM_LOOP();
                            R(3) = gm_u32(R(31) + 2052);
                            BL(0x8027DD28u, hle_fn_8027BCC0);
                            if (CMPS(R(3), 0) != 0) {
                                gm_set_u32(R(28) + 2072, R(3));
                                NV_R(28, R(28) + 52);
                                NV_R(27, R(27) + 1);
                            } else {
                                NV_R(26, R(31));
                                NV_R(28, 0);
                                NV_R(29, 0);
                                for (;;) {
                                    if (CMPS(R(28), R(27)) < 0) {
                                        GM_LOOP();
                                        R(3) = gm_u32(R(31) + 2052);
                                        R(4) = gm_u32(R(26) + 2072);
                                        BL(0x8027DD4Cu, hle_fn_8027BDB0);
                                        gm_set_u32(R(26) + 2072, R(29));
                                        NV_R(26, R(26) + 52);
                                        NV_R(28, R(28) + 1);
                                    } else {
                                        break;
                                    }
                                }
                                R(0) = 0;
                                break;
                            }
                        } else {
                            R(0) = 1;
                            break;
                        }
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(31) + 271, R(0));
                    } else {
                        R(3) = R(30);
                        BL(0x8027DD94u, hle_OSRestoreInterrupts);
                        R(3) = 0;
                        R(11) = R(1) + 48;
                        return;
                    }
                }
                R(3) = R(30);
                BL(0x8027DDACu, hle_OSRestoreInterrupts);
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
    R(11) = R(1) + 48;
}

/* 0x8027DDD0: calls OSDisableInterrupts, fn_80282EF0, fn_802830A0, fn_802810A0,
 * OSRestoreInterrupts; a 48-byte frame */
static void nsnd_7ddd0(GM_CTX) {
    I2_FN(0x8027DDD0u);
    NV_R(24, R(3));
    NV_R(25, R(4));
    BL(0x8027DDF0u, OSDisableInterrupts_801B1140);
    NV_R(27, R(24) + 2904);
    NV_R(31, R(3));
    NV_R(28, R(27));
    NV_R(26, 0);
    NV_R(29, 0x80280000u);
    NV_R(30, 1);
    for (;;) {
        R(0) = gm_u32(R(24) + 2060);
        if (CMPS(R(26), R(0)) < 0) {
            GM_LOOP();
            R(0) = gm_u8(R(28) + 0);
            if (CMPS(R(0), 0) != 0) {
                BL(0x8027DE1Cu, hle_fn_80282EF0);
                R(4) = gm_u32(R(28) + 12);
                R(5) = R(25);
                R(8) = R(28);
                R(7) = R(29) - 4368;
                R(6) = 255;
                BL(0x8027DE34u, hle_fn_802830A0);
                if (CMPS(R(3), 0) != 0) {
                    gm_set_u32(R(28) + 4, R(3));
                    gm_set_u8(R(3) + 161, R(30));
                } else {
                    NV_R(28, 0);
                    NV_R(30, 0);
                    for (;;) {
                        if (CMPS(R(28), R(26)) < 0) {
                            GM_LOOP();
                            R(3) = gm_u32(R(27) + 4);
                            if (CMPS(R(3), 0) != 0) {
                                BL(0x8027DE58u, hle_fn_802810A0);
                                gm_set_u32(R(27) + 4, R(30));
                            }
                            NV_R(27, R(27) + 56);
                            NV_R(28, R(28) + 1);
                        } else {
                            break;
                        }
                    }
                    R(3) = R(31);
                    BL(0x8027DE74u, hle_OSRestoreInterrupts);
                    R(3) = 0;
                    R(11) = R(1) + 48;
                    return;
                }
            }
            NV_R(28, R(28) + 56);
            NV_R(26, R(26) + 1);
        } else {
            R(3) = R(31);
            BL(0x8027DEA0u, hle_OSRestoreInterrupts);
            R(3) = 1;
            R(11) = R(1) + 48;
            return;
        }
    }
}

/* 0x8027E080: calls fn_80265F60, fn_80265FA0, OSDisableInterrupts, fn_802814A0, fn_80281550,
 * fn_802815B0, fn_802815D0, fn_802815F0, fn_80281610, fn_80281680, fn_802816C0, fn_802816E0,
 * fn_80281710, fn_80281750, fn_80281790, fn_802817D0, OSRestoreInterrupts; a 208-byte frame */
static void nsnd_7e080(GM_CTX) {
    I2_FN(0x8027E080u);
    R(0) = gm_u8(R(4) + 0);
    NV_R(31, R(3));
    NV_R(26, R(4));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(4) + 8);
        R(5) = 0x43300000u;
        gm_set_u32(R(1) + 44, R(0));
        LFS(31, F_1_EAE8);
        gm_set_u32(R(1) + 40, R(5));
        { uint32_t ea_ = D_I2F_UNSIGNED_EAE0; ctx->f[2].u = ld64(base, ea_); }
        ctx->f[30].u = ctx->f[31].u;
        { uint32_t ea_ = (R(1) + 40); ctx->f[0].u = ld64(base, ea_); }
        LFS(1, F_127_EAEC);
        FS(2, F(0) - F(2));
        LFS(3, R(3) + 4);
        R(6) = gm_u8(R(4) + 9);
        FS(31, F(31) * F(3));
        LFS(0, R(4) + 48);
        FS(1, F(2) / F(1));
        LFS(2, R(3) + 8);
        cr_cmp_u(ctx, 0, R(6), 0x1u);
        LFS(29, F_0_EAD0);
        LFS(4, R(3) + 12);
        FS(31, F(31) * F(1));
        FS(30, F(30) * F(2));
        FS(29, F(29) + F(4));
        FS(31, F(31) * F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = R(6) - 64;
            gm_set_u32(R(1) + 40, R(5));
            R(0) = R(0) ^ 0x80000000u;
            { uint32_t ea_ = D_I2F_SIGNED_EAD8; ctx->f[2].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 44, R(0));
            LFS(0, F_63_EAF0);
            { uint32_t ea_ = (R(1) + 40); ctx->f[1].u = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            FS(29, F(29) + F(0));
        } else {
            R(0) = R(6) - 63;
            gm_set_u32(R(1) + 40, R(5));
            R(0) = R(0) ^ 0x80000000u;
            { uint32_t ea_ = D_I2F_SIGNED_EAD8; ctx->f[2].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 44, R(0));
            LFS(0, F_63_EAF0);
            { uint32_t ea_ = (R(1) + 40); ctx->f[1].u = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            FS(29, F(29) + F(0));
        }
        LFS(0, R(4) + 52);
        NV_R(30, R(1) + 24);
        LFS(27, F_0_EAD0);
        NV_R(27, 0);
        FS(29, F(29) + F(0));
        LFS(0, R(3) + 16);
        LFS(26, F_1_EAE8);
        LFS(1, R(3) + 20);
        FS(27, F(27) + F(0));
        LFS(24, F_0_EAD0);
        LFS(0, R(3) + 40);
        FS(26, F(26) + F(1));
        LFS(25, R(3) + 24);
        FS(24, F(24) + F(0));
        NV_R(28, gm_u8(R(3) + 29));
        NV_R(29, gm_u8(R(3) + 28));
        LFS(28, F_0_EAD0);
        for (;;) {
            STFS(R(30) + 0, 28);
            R(3) = R(31);
            R(4) = R(27);
            BL(0x8027E1F0u, hle_fn_80265F60);
            LFS(0, R(30) + 0);
            NV_R(27, R(27) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
            FS(0, F(0) + F(1));
            STFS(R(30) + 0, 0);
            NV_R(30, R(30) + 4);
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
            } else {
                break;
            }
        }
        NV_R(30, R(1) + 8);
        NV_R(27, 0);
        for (;;) {
            R(3) = R(31);
            R(4) = R(27);
            BL(0x8027E220u, hle_fn_80265FA0);
            NV_R(27, R(27) + 1);
            STFS(R(30) + 0, 1);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
            NV_R(30, R(30) + 4);
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
            } else {
                break;
            }
        }
        BL(0x8027E238u, OSDisableInterrupts_801B1140);
        NV_R(27, gm_u32(R(26) + 4));
        NV_R(30, R(3));
        if (CMPS(R(27), 0) != 0) {
            ctx->f[1].u = ctx->f[31].u;
            R(3) = R(27);
            BL(0x8027E254u, hle_fn_802814A0);
            ctx->f[1].u = ctx->f[30].u;
            R(3) = R(27);
            BL(0x8027E260u, hle_fn_80281550);
            ctx->f[1].u = ctx->f[29].u;
            R(3) = R(27);
            BL(0x8027E26Cu, hle_fn_802815B0);
            ctx->f[1].u = ctx->f[27].u;
            R(3) = R(27);
            BL(0x8027E278u, hle_fn_802815D0);
            ctx->f[1].u = ctx->f[26].u;
            R(3) = R(27);
            BL(0x8027E284u, hle_fn_802815F0);
            ctx->f[1].u = ctx->f[25].u;
            R(3) = R(27);
            R(4) = R(29);
            BL(0x8027E294u, hle_fn_80281610);
            R(3) = R(27);
            R(4) = R(28);
            BL(0x8027E2A0u, hle_fn_80281680);
            R(4) = gm_u32(R(31) + 32);
            R(3) = R(27);
            BL(0x8027E2ACu, hle_fn_802816C0);
            LFS(1, R(31) + 36);
            R(3) = R(27);
            BL(0x8027E2B8u, hle_fn_802816E0);
            ctx->f[1].u = ctx->f[24].u;
            R(3) = R(27);
            BL(0x8027E2C4u, hle_fn_80281710);
            NV_R(29, R(1) + 24);
            NV_R(28, 0);
            for (;;) {
                LFS(1, R(29) + 0);
                R(3) = R(27);
                R(4) = R(28);
                BL(0x8027E2DCu, hle_fn_80281750);
                NV_R(28, R(28) + 1);
                NV_R(29, R(29) + 4);
                if (CMPS(R(28), 3) < 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            NV_R(29, R(1) + 8);
            NV_R(28, 0);
            for (;;) {
                LFS(1, R(29) + 0);
                R(3) = R(27);
                R(4) = R(28);
                BL(0x8027E304u, hle_fn_80281790);
                NV_R(28, R(28) + 1);
                NV_R(29, R(29) + 4);
                if (CMPS(R(28), 4) < 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            NV_R(29, R(31) + 80);
            NV_R(28, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 2068);
                if (CMPS(R(28), R(0)) < 0) {
                    GM_LOOP();
                    R(3) = R(27);
                    R(4) = R(28);
                    R(5) = R(29);
                    BL(0x8027E330u, hle_fn_802817D0);
                    NV_R(29, R(29) + 24);
                    NV_R(28, R(28) + 1);
                } else {
                    break;
                }
            }
        }
        R(3) = R(30);
        BL(0x8027E34Cu, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 80;
    BL(0x8027E394u, __restore_gpr_entry_802DCDBC);
}

/* 0x8027E590: calls OSDisableInterrupts, fn_802819F0, fn_80281A70, fn_80281AF0,
 * OSRestoreInterrupts; a 48-byte frame */
static void nsnd_7e590(GM_CTX) {
    I2_FN(0x8027E590u);
    NV_R(22, R(3));
    NV_R(23, R(4));
    NV_R(24, R(5));
    BL(0x8027E5B4u, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    NV_R(28, R(22));
    NV_R(29, R(22) + 2904);
    NV_R(27, 0);
    for (;;) {
        R(0) = gm_u32(R(22) + 2060);
        if (CMPS(R(27), R(0)) < 0) {
            GM_LOOP();
            R(0) = gm_u8(R(29) + 0);
            if (CMPS(R(0), 0) != 0) {
                NV_R(26, gm_u32(R(29) + 4));
                if (CMPS(R(26), 0) != 0) {
                    NV_R(25, 0);
                    for (;;) {
                        R(0) = gm_u32(R(29) + 12);
                        if (CMPS(R(25), R(0)) < 0) {
                            GM_LOOP();
                            if (CMPS(R(25), 2) < 0) {
                                R(3) = R(28) + R(25);
                                R(0) = gm_u8(R(3) + 2920);
                                if (CMPS(R(0), 16) < 0) {
                                    R(0) = (int32_t)R(0) * 52;
                                    R(3) = R(22) + R(0);
                                    NV_R(30, R(3) + 2072);
                                } else {
                                    NV_R(30, 0);
                                }
                            } else {
                                NV_R(30, 0);
                            }
                            R(5) = gm_u32(R(30) + 0);
                            R(3) = R(26);
                            R(4) = R(25);
                            R(6) = R(23);
                            BL(0x8027E630u, hle_fn_802819F0);
                            R(5) = gm_u32(R(30) + 0);
                            R(3) = R(26);
                            R(4) = R(25);
                            R(6) = R(24);
                            BL(0x8027E644u, hle_fn_80281A70);
                            NV_R(25, R(25) + 1);
                        } else {
                            break;
                        }
                    }
                    R(3) = R(26);
                    R(4) = 1;
                    BL(0x8027E660u, hle_fn_80281AF0);
                }
            }
            NV_R(29, R(29) + 56);
            NV_R(28, R(28) + 56);
            NV_R(27, R(27) + 1);
        } else {
            break;
        }
    }
    R(3) = R(31);
    BL(0x8027E680u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 48;
}

/* 0x8027E6A0: calls fn_8027E590, fn_80281480, OSDisableInterrupts, Voice_SetADPCMLoop, fn_80281C00,
 * OSRestoreInterrupts, fn_8027E8A0; a 48-byte frame */
static void nsnd_7e6a0(GM_CTX) {
    I2_FN(0x8027E6A0u);
    R(4) = gm_u32(R(3) + 316);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 324);
    R(4) = R(4) + 1;
    gm_set_u32(R(3) + 316, R(4));
    if (CMPS(R(4), R(0)) > 0) {
        R(0) = gm_u8(R(3) + 196);
        if (CMPS(R(0), 0) != 0) {
            R(4) = GM_HA(D_7FFFFFFF);
            R(5) = gm_u32(R(3) + 272);
            R(0) = D_7FFFFFFF;
            R(4) = gm_u32(R(3) + 320);
            cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
            gm_set_u32(R(3) + 316, R(4));
            if (CR_BIT(ctx, 0)) {
                R(0) = R(5) + 1;
                gm_set_u32(R(3) + 272, R(0));
            }
            R(5) = gm_u32(R(31) + 308);
            R(3) = R(31);
            R(0) = gm_u32(R(31) + 232);
            R(4) = 0;
            R(5) = (int32_t)R(5) * (int32_t)R(0);
            BL(0x8027E718u, hle_fn_8027E590);
        }
    }
    R(3) = gm_u32(R(31) + 312);
    R(0) = gm_u32(R(31) + 308);
    R(3) = R(3) + 1;
    gm_set_u32(R(31) + 312, R(3));
    if (CMPS(R(3), R(0)) >= 0) {
        R(6) = gm_u32(R(31) + 296);
        R(4) = 0;
        R(0) = gm_u32(R(31) + 232);
        R(3) = R(31);
        gm_set_u32(R(31) + 312, R(4));
        R(4) = 0;
        R(5) = (int32_t)R(6) * (int32_t)R(0);
        gm_set_u32(R(31) + 308, R(6));
        BL(0x8027E754u, hle_fn_8027E590);
    }
    R(3) = gm_u32(R(31) + 308);
    R(4) = gm_u32(R(31) + 312);
    R(0) = R(3) - 1;
    if (CMPS(R(4), R(0)) == 0) {
        R(0) = gm_u8(R(31) + 267);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(31) + 268);
            if (CMPS(R(0), 0) != 0) {
                NV_R(28, R(31) + 2904);
                NV_R(27, 0);
                NV_R(29, 0);
                for (;;) {
                    R(0) = gm_u32(R(31) + 2060);
                    if (CMPS(R(27), R(0)) < 0) {
                        GM_LOOP();
                        R(0) = gm_u8(R(28) + 0);
                        if (CMPS(R(0), 0) != 0) {
                            NV_R(26, gm_u32(R(28) + 4));
                            if (CMPS(R(26), 0) != 0) {
                                R(3) = R(26);
                                BL(0x8027E7B0u, hle_fn_80281480);
                                if (CMPS(R(3), 3) == 0) {
                                    BL(0x8027E7BCu, OSDisableInterrupts_801B1140);
                                    NV_R(30, R(3));
                                    NV_R(25, 0);
                                    for (;;) {
                                        R(0) = gm_u32(R(28) + 12);
                                        if (CMPS(R(25), R(0)) < 0) {
                                            GM_LOOP();
                                            if (CMPS(R(25), 2) < 0) {
                                                R(3) = R(28) + R(25);
                                                R(0) = gm_u8(R(3) + 16);
                                                if (CMPS(R(0), 16) < 0) {
                                                    R(0) = (int32_t)R(0) * 52;
                                                    R(3) = R(31) + R(0);
                                                    R(3) = R(3) + 2072;
                                                } else {
                                                    R(3) = 0;
                                                }
                                            } else {
                                                R(3) = 0;
                                            }
                                            R(0) = gm_u16(R(3) + 50);
                                            R(3) = R(26);
                                            gm_set_u16(R(1) + 8, R(0));
                                            R(4) = R(25);
                                            R(5) = R(1) + 8;
                                            gm_set_u16(R(1) + 10, R(29));
                                            gm_set_u16(R(1) + 12, R(29));
                                            BL(0x8027E81Cu, hle_Voice_SetADPCMLoop);
                                            NV_R(25, R(25) + 1);
                                        } else {
                                            break;
                                        }
                                    }
                                    R(3) = R(26);
                                    R(4) = 1;
                                    BL(0x8027E838u, hle_fn_80281C00);
                                    R(3) = R(30);
                                    BL(0x8027E840u, hle_OSRestoreInterrupts);
                                }
                            }
                        }
                        NV_R(28, R(28) + 56);
                        NV_R(27, R(27) + 1);
                    } else {
                        break;
                    }
                }
            }
        }
        R(0) = 0;
        gm_set_u8(R(31) + 268, R(0));
        gm_set_u8(R(31) + 267, R(0));
    }
    R(3) = gm_u32(R(31) + 324);
    R(4) = gm_u32(R(31) + 316);
    R(0) = R(3) - 1;
    if (CMPS(R(4), R(0)) == 0) {
        R(4) = gm_u32(R(31) + 312);
        R(3) = R(31);
        R(4) = R(4) + 1;
        BL(0x8027E884u, hle_fn_8027E8A0);
    }
    R(11) = R(1) + 48;
}

/* 0x8027E8A0: calls OSDisableInterrupts, fn_8027E590, fn_80281480, fn_80281C00, Voice_SetADPCMLoop,
 * OSRestoreInterrupts, fn_8027EA00; a 48-byte frame */
static void nsnd_7e8a0(GM_CTX) {
    I2_FN(0x8027E8A0u);
    R(0) = gm_u8(R(3) + 196);
    NV_R(30, R(3));
    NV_R(31, R(4));
    if (CMPS(R(0), 0) == 0) {
        BL(0x8027E9E4u, hle_fn_8027EA00);
    } else {
        R(0) = gm_u32(R(3) + 308);
        NV_R(28, R(4) + 1);
        if (CMPS(R(28), R(0)) >= 0) {
            NV_R(28, R(28) - R(0));
        }
        BL(0x8027E8E0u, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(30) + 232);
        NV_R(29, R(3));
        R(5) = gm_u32(R(30) + 240);
        R(3) = R(30);
        R(0) = (int32_t)R(31) * (int32_t)R(4);
        R(4) = (int32_t)R(28) * (int32_t)R(4);
        R(5) = R(5) + R(0);
        BL(0x8027E900u, hle_fn_8027E590);
        R(0) = gm_u32(R(30) + 192);
        if (CMPS(R(0), 3) == 0) {
            NV_R(28, R(30) + 2904);
            NV_R(27, 0);
            for (;;) {
                R(0) = gm_u32(R(30) + 2060);
                if (CMPS(R(27), R(0)) < 0) {
                    GM_LOOP();
                    R(0) = gm_u8(R(28) + 0);
                    if (CMPS(R(0), 0) != 0) {
                        NV_R(26, gm_u32(R(28) + 4));
                        if (CMPS(R(26), 0) != 0) {
                            R(3) = R(26);
                            BL(0x8027E938u, hle_fn_80281480);
                            if (CMPS(R(3), 3) == 0) {
                                R(3) = R(26);
                                R(4) = 0;
                                BL(0x8027E94Cu, hle_fn_80281C00);
                                NV_R(25, 0);
                                for (;;) {
                                    R(0) = gm_u32(R(28) + 12);
                                    if (CMPS(R(25), R(0)) < 0) {
                                        GM_LOOP();
                                        if (CMPS(R(25), 2) < 0) {
                                            R(3) = R(28) + R(25);
                                            R(0) = gm_u8(R(3) + 16);
                                            if (CMPS(R(0), 16) < 0) {
                                                R(0) = (int32_t)R(0) * 52;
                                                R(3) = R(30) + R(0);
                                                R(5) = R(3) + 2072;
                                            } else {
                                                R(5) = 0;
                                            }
                                        } else {
                                            R(5) = 0;
                                        }
                                        R(3) = R(26);
                                        R(4) = R(25);
                                        R(5) = R(5) + 44;
                                        BL(0x8027E998u, hle_Voice_SetADPCMLoop);
                                        NV_R(25, R(25) + 1);
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    NV_R(28, R(28) + 56);
                    NV_R(27, R(27) + 1);
                } else {
                    break;
                }
            }
            R(3) = gm_u32(R(30) + 308);
            R(0) = R(3) - 1;
            if (CMPS(R(31), R(0)) == 0) {
                R(0) = 1;
                gm_set_u8(R(30) + 267, R(0));
            }
        }
        R(3) = R(29);
        BL(0x8027E9DCu, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 48;
}

/* 0x8027EA00: calls OSDisableInterrupts, fn_80281B80, OSRestoreInterrupts; a 48-byte frame */
static void nsnd_7ea00(GM_CTX) {
    I2_FN(0x8027EA00u);
    NV_R(30, R(3));
    NV_R(31, R(4));
    BL(0x8027EA20u, OSDisableInterrupts_801B1140);
    NV_R(29, R(3));
    NV_R(28, R(30) + 2904);
    NV_R(27, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + 2060);
        if (CMPS(R(27), R(0)) < 0) {
            GM_LOOP();
            R(0) = gm_u8(R(28) + 0);
            if (CMPS(R(0), 0) != 0) {
                NV_R(26, gm_u32(R(28) + 4));
                if (CMPS(R(26), 0) != 0) {
                    NV_R(25, 0);
                    for (;;) {
                        R(0) = gm_u32(R(28) + 12);
                        if (CMPS(R(25), R(0)) < 0) {
                            GM_LOOP();
                            if (CMPS(R(25), 2) < 0) {
                                R(3) = R(28) + R(25);
                                R(0) = gm_u8(R(3) + 16);
                                if (CMPS(R(0), 16) < 0) {
                                    R(0) = (int32_t)R(0) * 52;
                                    R(3) = R(30) + R(0);
                                    R(5) = R(3) + 2072;
                                } else {
                                    R(5) = 0;
                                }
                            } else {
                                R(5) = 0;
                            }
                            R(0) = gm_u32(R(30) + 232);
                            R(3) = R(26);
                            R(6) = gm_u32(R(30) + 240);
                            R(4) = R(25);
                            R(0) = (int32_t)R(31) * (int32_t)R(0);
                            R(5) = gm_u32(R(5) + 0);
                            R(6) = R(6) + R(0);
                            BL(0x8027EAA4u, hle_fn_80281B80);
                            NV_R(25, R(25) + 1);
                        } else {
                            break;
                        }
                    }
                }
            }
            NV_R(28, R(28) + 56);
            NV_R(27, R(27) + 1);
        } else {
            break;
        }
    }
    R(3) = R(29);
    BL(0x8027EAD0u, hle_OSRestoreInterrupts);
    R(0) = 1;
    gm_set_u8(R(30) + 269, R(0));
    R(11) = R(1) + 48;
}

/* 0x8027EAF0: calls fn_8026DAA0, OSDisableInterrupts, fn_80229160, fn_8027FDD0, fn_8027FF60,
 * OSRestoreInterrupts; a 48-byte frame */
static void nsnd_7eaf0(GM_CTX) {
    I2_FN(0x8027EAF0u);
    R(0) = gm_u8(R(3) + 270);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 328);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 328, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 224);
        R(8) = gm_u32(R(3) + 304);
        R(0) = R(4) - 1;
        if (CMPS(R(8), R(0)) >= 0) {
            NV_R(31, gm_u32(R(3) + 244));
        } else {
            NV_R(31, gm_u32(R(3) + 228));
        }
        R(4) = gm_u32(R(3) + 228);
        NV_R(30, 0);
        R(0) = gm_u32(R(3) + 200);
        R(7) = gm_u16(R(3) + 208);
        R(4) = (int32_t)R(4) * (int32_t)R(0);
        R(0) = gm_u32(R(3) + 300);
        R(6) = gm_u32(R(3) + 2064);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(5) = gm_u32(R(3) + 220);
        R(0) = R(7) + R(4);
        R(4) = (int32_t)R(31) * (int32_t)R(6);
        R(0) = (int32_t)R(8) * (int32_t)R(0);
        NV_R(27, R(7) + R(4));
        NV_R(26, R(5) + R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 192);
            if (CMPS(R(0), 3) == 0) {
                NV_R(30, 1);
            }
        }
        R(3) = R(3) + 384;
        BL(0x8027EB94u, hle_fn_8026DAA0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(5) = 0;
                gm_set_u32(R(3) + 4, R(5));
                R(4) = GM_HA(VT_8034F1E8);
                R(0) = -1;
                gm_set_u32(R(3) + 8, R(5));
                R(4) = VT_8034F1E8;
                gm_set_u8(R(3) + 12, R(5));
                gm_set_u32(R(3) + 0, R(4));
                gm_set_u32(R(3) + 16, R(5));
                gm_set_u32(R(3) + 20, R(5));
                gm_set_u32(R(3) + 24, R(5));
                gm_set_u32(R(3) + 28, R(5));
                gm_set_u32(R(3) + 32, R(5));
                gm_set_u32(R(3) + 36, R(0));
                gm_set_u8(R(3) + 40, R(5));
                gm_set_u32(R(3) + 44, R(5));
                gm_set_u32(R(3) + 48, R(5));
            }
        } else {
            NV_R(28, 0);
        }
        gm_set_u32(R(28) + 16, R(29));
        R(0) = gm_u32(R(29) + 2056);
        gm_set_u32(R(28) + 20, R(0));
        gm_set_u32(R(28) + 24, R(27));
        gm_set_u32(R(28) + 28, R(26));
        gm_set_u32(R(28) + 32, R(31));
        R(0) = gm_u32(R(29) + 300);
        gm_set_u32(R(28) + 36, R(0));
        gm_set_u8(R(28) + 40, R(30));
        BL(0x8027EC18u, OSDisableInterrupts_801B1140);
        R(0) = R(29) + 376;
        gm_set_u32(R(1) + 8, R(0));
        NV_R(30, R(3));
        R(3) = R(29) + 372;
        R(4) = R(1) + 8;
        R(5) = R(28) + 44;
        BL(0x8027EC34u, hle_fn_80229160);
        R(0) = gm_u8(R(29) + 258);
        NV_R(31, 1);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, 2);
        }
        BL(0x8027EC4Cu, hle_fn_8027FDD0);
        R(4) = R(28);
        R(5) = R(31);
        BL(0x8027EC58u, hle_fn_8027FF60);
        R(3) = gm_u32(R(29) + 304);
        R(0) = gm_u32(R(29) + 324);
        R(3) = R(3) + 1;
        gm_set_u32(R(29) + 304, R(3));
        if (CMPS(R(3), R(0)) > 0) {
            R(0) = gm_u8(R(29) + 196);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 1;
                gm_set_u8(R(29) + 270, R(0));
                R(3) = R(30);
                BL(0x8027EC98u, hle_OSRestoreInterrupts);
                R(11) = R(1) + 48;
                return;
            } else {
                R(0) = gm_u32(R(29) + 320);
                gm_set_u32(R(29) + 304, R(0));
            }
        }
        R(3) = gm_u32(R(29) + 300);
        R(0) = gm_u32(R(29) + 296);
        R(3) = R(3) + 1;
        gm_set_u32(R(29) + 300, R(3));
        if (CMPS(R(3), R(0)) >= 0) {
            R(5) = gm_u32(R(29) + 324);
            R(4) = 0;
            R(3) = gm_u32(R(29) + 304);
            R(6) = gm_u32(R(29) + 292);
            R(0) = gm_u32(R(29) + 320);
            R(3) = R(5) - R(3);
            gm_set_u32(R(29) + 300, R(4));
            R(4) = R(3) + 1;
            R(7) = R(6) + 1;
            R(3) = R(5) - R(0);
            R(4) = R(7) - R(4);
            R(3) = R(3) + 1;
            R(0) = divw((int32_t)R(4), (int32_t)R(3));
            R(0) = (int32_t)R(0) * (int32_t)R(3);
            R(0) = R(4) - R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(6) = R(7);
            }
            gm_set_u32(R(29) + 296, R(6));
        }
        R(3) = R(30);
        BL(0x8027ED04u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 48;
}

/* 0x8027ED20: calls OSDisableInterrupts, fn_80281460, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_7ed20(GM_CTX) {
    I2_FN(0x8027ED20u);
    NV_R(27, R(3));
    BL(0x8027ED3Cu, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(27) + 263);
    NV_R(31, R(3));
    NV_R(29, 0);
    if (CMPS(R(0), 0) != 0) {
        NV_R(29, 1);
    }
    R(0) = gm_u8(R(27) + 265);
    if (CMPS(R(0), 0) != 0) {
        NV_R(29, 1);
    }
    R(0) = gm_u8(R(27) + 264);
    if (CMPU(R(29), R(0)) != 0) {
        NV_R(30, R(27));
        NV_R(28, 0);
        for (;;) {
            R(0) = gm_u32(R(27) + 2060);
            if (CMPS(R(28), R(0)) < 0) {
                GM_LOOP();
                R(0) = gm_u8(R(30) + 2904);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(30) + 2908);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = R(29);
                        BL(0x8027ED9Cu, hle_fn_80281460);
                    }
                }
                NV_R(30, R(30) + 56);
                NV_R(28, R(28) + 1);
            } else {
                break;
            }
        }
        gm_set_u8(R(27) + 264, R(29));
    }
    R(3) = R(31);
    BL(0x8027EDBCu, hle_OSRestoreInterrupts);
    R(11) = R(1) + 32;
}

/* 0x8027EEF0: calls OSDisableInterrupts, fn_802810A0, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_7eef0(GM_CTX) {
    I2_FN(0x8027EEF0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x8027EF1Cu, OSDisableInterrupts_801B1140);
    cr_cmp_u(ctx, 0, R(29), 0x1u);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(28);
        BL(0x8027EF40u, hle_fn_802810A0);
        R(0) = 0;
        gm_set_u32(R(30) + 4, R(0));
    } else {
        R(0) = R(29) - 2;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 4, R(0));
        } else {
            BL(0x8027EF5Cu, hle_OSRestoreInterrupts);
            return;
        }
    }
    R(3) = R(31);
    BL(0x8027EF68u, hle_OSRestoreInterrupts);
}

/* 0x8027EF90: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_7ef90(GM_CTX) {
    I2_FN(0x8027EF90u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8027EFB8u, OSDisableInterrupts_801B1140);
    R(4) = R(30);
    R(5) = 0;
    for (;;) {
        R(0) = gm_u32(R(30) + 2060);
        if (CMPS(R(5), R(0)) >= 0) {
            break;
        } else {
            if (CMPS(R(31), 0) != 0) {
                GM_LOOP();
                R(0) = R(31) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    STFS(R(4) + 2952, 31);
                }
                NV_R(31, rotl32(R(31), 31) & 0x7FFFFFFFu);
                R(4) = R(4) + 56;
                R(5) = R(5) + 1;
            } else {
                break;
            }
        }
    }
    BL(0x8027EFF8u, hle_OSRestoreInterrupts);
}

/* 0x8027F090: a leaf */
static void nsnd_7f090(GM_CTX) {

}

/* 0x8027F0A0: virtual calls; a 16-byte frame */
static void nsnd_7f0a0(GM_CTX) {
    I2_FN(0x8027F0A0u);
    R(0) = 1;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 16);
    gm_set_u8(R(4) + 261, R(0));
    R(3) = gm_u32(R(3) + 20);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 84);
        ctx->ctr = R(12);
        ctx->lr = 0x8027F0DCu; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 20);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x8027F0F8u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(31) + 20);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 72);
                ctx->ctr = R(12);
                ctx->lr = 0x8027F134u; ppc_call_indirect(ctx, base, ctx->ctr);
            } else {
                R(3) = gm_u32(R(31) + 20);
                R(4) = 0;
                R(5) = 0;
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 76);
                ctx->ctr = R(12);
                ctx->lr = 0x8027F11Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            }
        }
    }
}

/* 0x8027F1A0: calls fn_8027D960, OSDisableInterrupts, nw4r::ut::detail::LinkListImpl::Erase,
 * fn_8026DB00, OSRestoreInterrupts; virtual calls; a 32-byte frame */
static void nsnd_7f1a0(GM_CTX) {
    I2_FN(0x8027F1A0u);
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 16);
    R(4) = gm_u32(R(29) + 20);
    R(5) = gm_u32(R(29) + 28);
    R(6) = gm_u32(R(29) + 24);
    R(7) = gm_u32(R(29) + 32);
    R(8) = gm_u32(R(29) + 36);
    R(9) = gm_u8(R(29) + 40);
    BL(0x8027F1DCu, hle_fn_8027D960);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(29) + 16);
        R(0) = 1;
        gm_set_u8(R(3) + 260, R(0));
    }
    BL(0x8027F1F4u, OSDisableInterrupts_801B1140);
    R(5) = gm_u32(R(29) + 16);
    NV_R(31, R(3));
    R(4) = R(29) + 44;
    R(3) = R(5) + 372;
    BL(0x8027F208u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(3) = gm_u32(R(29) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(30, R(3) + 384);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 0);
        R(3) = R(29);
        R(4) = -1;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x8027F230u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(30);
        R(4) = R(29);
        BL(0x8027F23Cu, hle_fn_8026DB00);
    }
    R(5) = gm_u32(R(29) + 16);
    R(3) = R(31);
    R(4) = gm_u32(R(5) + 328);
    R(0) = R(4) - 1;
    gm_set_u32(R(5) + 328, R(0));
    BL(0x8027F254u, hle_OSRestoreInterrupts);
}

/* 0x8027F270: calls OSDisableInterrupts, nw4r::ut::detail::LinkListImpl::Erase, fn_8026DB00,
 * OSRestoreInterrupts; virtual calls; a 32-byte frame */
static void nsnd_7f270(GM_CTX) {
    I2_FN(0x8027F270u);
    NV_R(29, R(3));
    BL(0x8027F290u, OSDisableInterrupts_801B1140);
    R(5) = gm_u32(R(29) + 16);
    NV_R(31, R(3));
    R(4) = R(29) + 44;
    R(3) = R(5) + 372;
    BL(0x8027F2A4u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(3) = gm_u32(R(29) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(30, R(3) + 384);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 0);
        R(3) = R(29);
        R(4) = -1;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x8027F2CCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(30);
        R(4) = R(29);
        BL(0x8027F2D8u, hle_fn_8026DB00);
    }
    R(3) = R(31);
    BL(0x8027F2E0u, hle_OSRestoreInterrupts);
}

/* 0x8027F300: virtual calls; a 16-byte frame */
static void nsnd_7f300(GM_CTX) {
    I2_FN(0x8027F300u);
    R(0) = 1;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 16);
    gm_set_u8(R(4) + 261, R(0));
    R(3) = gm_u32(R(3) + 20);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 84);
        ctx->ctr = R(12);
        ctx->lr = 0x8027F33Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 20);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x8027F358u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(31) + 20);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 72);
                ctx->ctr = R(12);
                ctx->lr = 0x8027F394u; ppc_call_indirect(ctx, base, ctx->ctr);
            } else {
                R(3) = gm_u32(R(31) + 20);
                R(4) = 0;
                R(5) = 0;
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 76);
                ctx->ctr = R(12);
                ctx->lr = 0x8027F37Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            }
        }
    }
}

/* 0x8027F3D0: virtual calls */
static void nsnd_7f3d0(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8027F410: calls fn_8027F3D0 */
static void nsnd_7f410(GM_CTX) {
    R(3) = R(3) - 180;
    hle_fn_8027F3D0(ctx, base);
}

/* 0x8027F440: calls fn_8027C970 */
static void nsnd_7f440(GM_CTX) {
    R(3) = R(3) - 180;
    hle_fn_8027C970(ctx, base);
}

/* ================================================================== nw4r::snd::detail::StrmSound (by address: the last named function at or before) */

/* 0x8027F890 StrmSound_SetTrackVolume: calls OSDisableInterrupts, fn_8027F020, OSRestoreInterrupts;
 * a 112-byte frame */
static void nsnd_StrmSound_SetTrackVolume(GM_CTX) {
    I2_FN(0x8027F890u);
    ctx->f[29].u = ctx->f[1].u;
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    BL(0x8027F8D0u, OSDisableInterrupts_801B1140);
    LFS(30, F_0_EAF8);
    NV_R(31, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_EB00; ctx->f[31].u = ld64(base, ea_); }
    NV_R(28, R(24));
    NV_R(27, 0);
    NV_R(29, 0x43300000u);
    NV_R(30, 0);
    for (;;) {
        if (CMPS(R(27), 8) >= 0) {
            break;
        } else {
            if (CMPS(R(25), 0) != 0) {
                GM_LOOP();
                R(4) = R(27);
                R(3) = R(24) + 272;
                BL(0x8027F8FCu, hle_fn_8027F020);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = R(25) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        cr_fcmp(ctx, 0, F(29), F(30));
                        if (CR_BIT(ctx, 0)) {
                            ctx->f[29].u = ctx->f[30].u;
                        }
                        R(3) = gm_u32(R(28) + 3640);
                        R(0) = gm_u32(R(28) + 3644);
                        if (CMPS(R(0), R(3)) < 0) {
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(R(1) + 12, R(0));
                            R(0) = R(3) ^ 0x80000000u;
                            LFS(0, R(28) + 3636);
                            gm_set_u32(R(1) + 8, R(29));
                            LFS(2, R(28) + 3632);
                            { uint32_t ea_ = (R(1) + 8); ctx->f[3].u = ld64(base, ea_); }
                            gm_set_u32(R(1) + 20, R(0));
                            FS(1, F(0) - F(2));
                            FS(3, F(3) - F(31));
                            gm_set_u32(R(1) + 16, R(29));
                            { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                            FS(1, F(3) * F(1));
                            FS(0, F(0) - F(31));
                            FS(0, F(1) / F(0));
                            FS(0, F(2) + F(0));
                        } else {
                            LFS(0, R(28) + 3636);
                        }
                        STFS(R(28) + 3632, 0);
                        STFS(R(28) + 3636, 29);
                        gm_set_u32(R(28) + 3640, R(26));
                        gm_set_u32(R(28) + 3644, R(30));
                    }
                }
                NV_R(25, rotl32(R(25), 31) & 0x7FFFFFFFu);
                NV_R(28, R(28) + 16);
                NV_R(27, R(27) + 1);
            } else {
                break;
            }
        }
    }
    R(3) = R(31);
    BL(0x8027F9A4u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 64;
    BL(0x8027F9C4u, __restore_gpr_entry_802DCDB4);
}

/* 0x8027F9E0: calls fn_80267190, OSLockMutex, OSUnlockMutex, nw4r::ut::detail::LinkListImpl::Erase,
 * fn_8026DB00; virtual calls; a 32-byte frame */
static void nsnd_7f9e0(GM_CTX) {
    I2_FN(0x8027F9E0u);
    NV_R(29, R(3));
    BL(0x8027FA00u, hle_fn_80267190);
    NV_R(30, gm_u32(R(29) + 3628));
    NV_R(31, R(30) + 16);
    R(3) = R(31);
    BL(0x8027FA10u, OSLockMutex_801B2E60);
    R(0) = gm_u32(R(30) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 4;
        R(4) = R(29) + 240;
        BL(0x8027FA34u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
        R(12) = gm_u32(R(29) + 0);
        R(3) = R(29);
        R(4) = -1;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x8027FA4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(30);
        R(4) = R(29);
        BL(0x8027FA58u, hle_fn_8026DB00);
        R(3) = R(31);
        BL(0x8027FA60u, OSUnlockMutex_801B2F40);
    } else {
        R(3) = R(31);
        BL(0x8027FA24u, OSUnlockMutex_801B2F40);
    }
}

/* 0x8027FAE0: calls OSLockMutex, nw4r::ut::detail::LinkListImpl::Erase, fn_80229160, OSUnlockMutex;
 * a 32-byte frame */
static void nsnd_7fae0(GM_CTX) {
    I2_FN(0x8027FAE0u);
    NV_R(28, R(3));
    R(4) = gm_u8(R(3) + 152);
    R(0) = gm_u32(R(3) + 80);
    R(4) = R(4) + R(0);
    if (CMPS(R(4), 127) <= 0) {
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        NV_R(29, R(4) & ~R(0));
    } else {
        NV_R(29, 127);
    }
    NV_R(30, gm_u32(R(3) + 3628));
    NV_R(31, R(30) + 16);
    R(3) = R(31);
    BL(0x8027FB34u, OSLockMutex_801B2E60);
    NV_R(28, R(28) + 240);
    R(3) = R(30) + 4;
    R(4) = R(28);
    BL(0x8027FB44u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(3) = gm_u32(R(30) + 8);
    R(0) = R(30) + 8;
    for (;;) {
        if (CMPU(R(3), R(0)) != 0) {
            GM_LOOP();
            R(5) = gm_u8(R(3) - 88);
            R(4) = gm_u32(R(3) - 160);
            R(5) = R(5) + R(4);
            if (CMPS(R(5), 127) <= 0) {
                { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                R(4) = R(5) & ~R(4);
            } else {
                R(4) = 127;
            }
            if (CMPS(R(29), R(4)) < 0) {
                break;
            } else {
                R(3) = gm_u32(R(3) + 0);
            }
        } else {
            break;
        }
    }
    gm_set_u32(R(1) + 8, R(3));
    R(5) = R(28);
    R(3) = R(30) + 4;
    R(4) = R(1) + 8;
    BL(0x8027FB9Cu, hle_fn_80229160);
    R(3) = R(31);
    BL(0x8027FBA4u, OSUnlockMutex_801B2F40);
}

/* 0x8027FBF0: calls fn_8027FD50 */
static void nsnd_7fbf0(GM_CTX) {
    R(3) = gm_u32(R(3) + 3624);
    hle_fn_8027FD50(ctx, base);
}

/* 0x8027FC10: a leaf */
static void nsnd_7fc10(GM_CTX) {
    R(3) = R(3) + 272;
}

/* 0x8027FE70: calls __destroy_arr, __dl__FPv; a 16-byte frame */
static void nsnd_7fe70(GM_CTX) {
    I2_FN(0x8027FE70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(FN_8027FEE0);
        R(5) = 12;
        R(4) = FN_8027FEE0;
        R(6) = 3;
        BL(0x8027FEA8u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8027FEB8u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8027FEE0: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void nsnd_7fee0(GM_CTX) {
    I2_FN(0x8027FEE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8027FF0Cu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8027FF1Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8027FF60: calls OSDisableInterrupts, fn_80229160, fn_801B5D80, OSRestoreInterrupts; a 32-byte
 * frame */
static void nsnd_7ff60(GM_CTX) {
    I2_FN(0x8027FF60u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8027FF88u, OSDisableInterrupts_801B1140);
    R(0) = (int32_t)R(31) * 12;
    R(4) = 1;
    gm_set_u8(R(30) + 12, R(4));
    NV_R(31, R(3));
    R(4) = R(1) + 8;
    R(3) = R(29) + R(0);
    R(0) = R(3) + 4;
    gm_set_u32(R(1) + 8, R(0));
    R(5) = R(30) + 4;
    BL(0x8027FFB0u, hle_fn_80229160);
    R(3) = R(29) + 44;
    BL(0x8027FFB8u, fn_801B5D80);
    R(3) = R(31);
    BL(0x8027FFC0u, hle_OSRestoreInterrupts);
}

/* 0x8027FFE0: calls OSDisableInterrupts, OSRestoreInterrupts, fn_802290C0; a 48-byte frame */
static void nsnd_7ffe0(GM_CTX) {
    I2_FN(0x8027FFE0u);
    NV_R(28, R(3));
    BL(0x80280004u, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    BL(0x8028000Cu, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(28) + 24);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(28) + 28);
        R(3) = R(28) + 24;
        gm_set_u32(R(1) + 16, R(5));
        R(4) = R(1) + 16;
        NV_R(29, R(5) - 4);
        BL(0x80280040u, hle_fn_802290C0);
        R(3) = R(30);
        BL(0x80280048u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80280020u, hle_OSRestoreInterrupts);
        NV_R(29, 0);
    }
    if (CMPS(R(29), 0) == 0) {
        BL(0x80280064u, OSDisableInterrupts_801B1140);
        R(0) = gm_u32(R(28) + 12);
        NV_R(30, R(3));
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(28) + 16);
            R(3) = R(28) + 12;
            gm_set_u32(R(1) + 12, R(5));
            R(4) = R(1) + 12;
            NV_R(29, R(5) - 4);
            BL(0x80280098u, hle_fn_802290C0);
            R(3) = R(30);
            BL(0x802800A0u, hle_OSRestoreInterrupts);
        } else {
            BL(0x80280078u, hle_OSRestoreInterrupts);
            NV_R(29, 0);
        }
        if (CMPS(R(29), 0) == 0) {
            BL(0x802800BCu, OSDisableInterrupts_801B1140);
            R(0) = gm_u32(R(28) + 0);
            NV_R(30, R(3));
            if (CMPS(R(0), 0) != 0) {
                R(5) = gm_u32(R(28) + 4);
                R(3) = R(28);
                gm_set_u32(R(1) + 8, R(5));
                R(4) = R(1) + 8;
                NV_R(29, R(5) - 4);
                BL(0x802800F0u, hle_fn_802290C0);
                R(3) = R(30);
                BL(0x802800F8u, hle_OSRestoreInterrupts);
            } else {
                BL(0x802800D0u, hle_OSRestoreInterrupts);
                NV_R(29, 0);
            }
            if (CMPS(R(29), 0) == 0) {
                R(3) = R(31);
                BL(0x80280118u, hle_OSRestoreInterrupts);
                R(3) = 0;
            } else {
                R(3) = R(31);
                BL(0x80280108u, hle_OSRestoreInterrupts);
                R(3) = R(29);
            }
        } else {
            R(3) = R(31);
            BL(0x802800B0u, hle_OSRestoreInterrupts);
            R(3) = R(29);
        }
    } else {
        R(3) = R(31);
        BL(0x80280058u, hle_OSRestoreInterrupts);
        R(3) = R(29);
    }
}

/* 0x80280140: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_80140(GM_CTX) {
    I2_FN(0x80280140u);
    NV_R(29, R(3));
    BL(0x80280160u, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    BL(0x80280168u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(29) + 24);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(29) + 28);
        NV_R(30, R(4) - 4);
        BL(0x8028018Cu, hle_OSRestoreInterrupts);
    } else {
        BL(0x80280178u, hle_OSRestoreInterrupts);
        NV_R(30, 0);
    }
    if (CMPS(R(30), 0) == 0) {
        BL(0x802801A8u, OSDisableInterrupts_801B1140);
        R(0) = gm_u32(R(29) + 12);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(29) + 16);
            NV_R(30, R(4) - 4);
            BL(0x802801CCu, hle_OSRestoreInterrupts);
        } else {
            BL(0x802801B8u, hle_OSRestoreInterrupts);
            NV_R(30, 0);
        }
        if (CMPS(R(30), 0) == 0) {
            BL(0x802801E8u, OSDisableInterrupts_801B1140);
            R(0) = gm_u32(R(29) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(4) = gm_u32(R(29) + 4);
                NV_R(30, R(4) - 4);
                BL(0x8028020Cu, hle_OSRestoreInterrupts);
            } else {
                BL(0x802801F8u, hle_OSRestoreInterrupts);
                NV_R(30, 0);
            }
            if (CMPS(R(30), 0) == 0) {
                R(3) = R(31);
                BL(0x8028022Cu, hle_OSRestoreInterrupts);
                R(3) = 0;
            } else {
                R(3) = R(31);
                BL(0x8028021Cu, hle_OSRestoreInterrupts);
                R(3) = R(30);
            }
        } else {
            R(3) = R(31);
            BL(0x802801DCu, hle_OSRestoreInterrupts);
            R(3) = R(30);
        }
    } else {
        R(3) = R(31);
        BL(0x8028019Cu, hle_OSRestoreInterrupts);
        R(3) = R(30);
    }
}

/* 0x802802D0: calls OSDisableInterrupts, OSSleepThread, fn_802290C0, OSRestoreInterrupts; virtual
 * calls; a 48-byte frame */
static void nsnd_802d0(GM_CTX) {
    I2_FN(0x802802D0u);
    NV_R(25, R(3));
    NV_R(26, R(4));
    BL(0x802802F0u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(25) + 36);
    NV_R(30, R(3));
    if (CMPU(R(26), R(0)) != 0) {
        NV_R(27, 0);
        NV_R(31, 0);
        NV_R(29, 0);
        for (;;) {
            R(3) = R(25) + R(31);
            R(4) = gm_u32(R(3) + 4);
            R(0) = R(3) + 4;
            for (;;) {
                if (CMPU(R(4), R(0)) != 0) {
                    GM_LOOP();
                    R(5) = R(4);
                    R(4) = gm_u32(R(4) + 0);
                    NV_R(28, R(5) - 4);
                    if (CMPU(R(28), R(26)) == 0) {
                        gm_set_u32(R(1) + 8, R(5));
                        R(4) = R(1) + 8;
                        BL(0x80280370u, hle_fn_802290C0);
                        gm_set_u8(R(28) + 12, R(29));
                        R(3) = R(28);
                        R(12) = gm_u32(R(28) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80280388u; ppc_call_indirect(ctx, base, ctx->ctr);
                        break;
                    }
                } else {
                    break;
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(31, R(31) + 12);
            if (CMPS(R(27), 3) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
    } else {
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x80280314u; ppc_call_indirect(ctx, base, ctx->ctr);
        for (;;) {
            R(0) = gm_u32(R(25) + 36);
            if (CMPU(R(26), R(0)) == 0) {
                GM_LOOP();
                R(3) = R(25) + 52;
                BL(0x80280320u, OSSleepThread_801B5C90);
            } else {
                break;
            }
        }
    }
    R(3) = R(30);
    BL(0x802803ACu, hle_OSRestoreInterrupts);
    R(11) = R(1) + 48;
}

/* 0x802803D0: calls OSDisableInterrupts, OSSleepThread, fn_80280140, OSRestoreInterrupts; a 16-byte
 * frame */
static void nsnd_803d0(GM_CTX) {
    I2_FN(0x802803D0u);
    NV_R(30, R(3));
    BL(0x802803ECu, OSDisableInterrupts_801B1140);
    R(0) = 0;
    gm_set_u8(R(30) + 40, R(0));
    NV_R(31, R(3));
    for (;;) {
        R(3) = R(30);
        BL(0x8028040Cu, hle_fn_80280140);
        if (CMPS(R(3), 0) != 0) {
            break;
        } else {
            R(0) = gm_u8(R(30) + 40);
            if (CMPS(R(0), 0) == 0) {
                GM_LOOP();
                R(3) = R(30) + 44;
                BL(0x80280404u, OSSleepThread_801B5C90);
            } else {
                break;
            }
        }
    }
    R(3) = R(31);
    BL(0x80280428u, hle_OSRestoreInterrupts);
}

/* 0x80280440: calls OSDisableInterrupts, fn_801B5D80, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_80440(GM_CTX) {
    I2_FN(0x80280440u);
    NV_R(30, R(3));
    BL(0x8028045Cu, OSDisableInterrupts_801B1140);
    R(0) = 1;
    gm_set_u8(R(30) + 40, R(0));
    NV_R(31, R(3));
    R(3) = R(30) + 44;
    BL(0x80280470u, fn_801B5D80);
    R(3) = R(31);
    BL(0x80280478u, hle_OSRestoreInterrupts);
}

/* 0x802804B0: calls fn_8027FDD0, fn_80280440, fn_801B5670, __dl__FPv; a 16-byte frame */
static void nsnd_804b0(GM_CTX) {
    I2_FN(0x802804B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 797);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(3) + 796, R(0));
            BL(0x802804ECu, hle_fn_8027FDD0);
            BL(0x802804F0u, hle_fn_80280440);
            R(3) = R(30);
            R(4) = 0;
            BL(0x802804FCu, fn_801B5670);
            R(0) = 0;
            gm_set_u8(R(30) + 797, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80280514u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80280530: calls fn_8027FDD0, fn_80280440, fn_801B5670, OSCreateThread, OSResumeThread; a
 * 32-byte frame */
static void nsnd_80530(GM_CTX) {
    I2_FN(0x80280530u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 797);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 796, R(0));
        BL(0x80280574u, hle_fn_8027FDD0);
        BL(0x80280578u, hle_fn_80280440);
        R(3) = R(28);
        R(4) = 0;
        BL(0x80280584u, fn_801B5670);
        R(0) = 0;
        gm_set_u8(R(28) + 797, R(0));
    }
    R(4) = GM_HA(FN_80280600);
    R(3) = R(28);
    R(5) = R(28);
    R(7) = R(31);
    R(8) = R(29);
    R(4) = FN_80280600;
    R(6) = R(30) + R(31);
    R(9) = 0;
    BL(0x802805B0u, OSCreateThread_801B5130);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        R(0) = 1;
        gm_set_u32(R(28) + 792, R(30));
        R(3) = R(28);
        gm_set_u8(R(28) + 796, R(4));
        gm_set_u8(R(28) + 797, R(0));
        BL(0x802805DCu, OSResumeThread_801B5860);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80280730: calls fn_80264AE0, fn_80264F90, __dl__FPv; a 48-byte frame */
static void nsnd_80730(GM_CTX) {
    I2_FN(0x80280730u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(24, R(3));
    NV_R(25, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034F274);
        NV_R(28, 0);
        R(4) = VT_8034F274;
        gm_set_u32(R(3) + 8, R(4));
        NV_R(30, 0);
        for (;;) {
            NV_R(31, R(30) + R(24));
            NV_R(27, 0);
            NV_R(29, 0);
            for (;;) {
                R(3) = R(29) + R(31);
                NV_R(26, gm_u32(R(3) + 12));
                if (CMPS(R(26), 0) != 0) {
                    BL(0x80280788u, hle_fn_80264AE0);
                    R(4) = R(26);
                    BL(0x80280790u, hle_fn_80264F90);
                }
                NV_R(27, R(27) + 1);
                NV_R(29, R(29) + 4);
                if (CMPS(R(27), 4) < 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            NV_R(28, R(28) + 1);
            NV_R(30, R(30) + 16);
            if (CMPS(R(28), 2) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        if (CMPS(R(25), 0) > 0) {
            R(3) = R(24);
            BL(0x802807C0u, hle___dl__FPv);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(24);
    BL(0x802807CCu, __restore_gpr_entry_802DCDB4);
}

/* 0x80280BA0: calls OSDisableInterrupts, OSRestoreInterrupts, fn_802638A0, fn_80264220,
 * fn_801A3130; a 64-byte frame */
static void nsnd_80ba0(GM_CTX) {
    I2_FN(0x80280BA0u);
    NV_R(30, R(3));
    BL(0x80280BC4u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(30) + 156);
    NV_R(29, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u16(R(30) + 162);
        NV_R(31, 0);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 157);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(30) + 158);
                if (CMPS(R(0), 0) == 0) {
                    NV_R(25, R(30));
                    NV_R(28, 0);
                    NV_R(26, 0);
                    for (;;) {
                        R(0) = gm_u32(R(30) + 144);
                        if (CMPS(R(28), R(0)) < 0) {
                            GM_LOOP();
                            R(0) = gm_u8(R(30) + 161);
                            LFS(31, R(30) + 228);
                            if (CMPS(R(0), 0) == 0) {
                                LFS(0, R(25) + 48);
                                FS(31, F(31) * F(0));
                            }
                            NV_R(27, R(30) + R(26));
                            NV_R(31, 0);
                            for (;;) {
                                R(0) = gm_u32(R(30) + 140);
                                if (CMPS(R(31), R(0)) < 0) {
                                    GM_LOOP();
                                    R(3) = gm_u32(R(27) + 12);
                                    if (CMPS(R(3), 0) != 0) {
                                        ctx->f[1].u = ctx->f[31].u;
                                        R(4) = 1;
                                        BL(0x80280C50u, hle_fn_802638A0);
                                    }
                                    NV_R(27, R(27) + 16);
                                    NV_R(31, R(31) + 1);
                                } else {
                                    break;
                                }
                            }
                            NV_R(25, R(25) + 24);
                            NV_R(26, R(26) + 4);
                            NV_R(28, R(28) + 1);
                        } else {
                            break;
                        }
                    }
                    R(0) = gm_u16(R(30) + 162);
                    NV_R(31, 1);
                    gm_set_u8(R(30) + 158, R(31));
                    R(0) = R(0) & 0xFFFEu;
                    R(0) = R(0) & 0xFFFFFFFBu;
                    gm_set_u16(R(30) + 162, R(0));
                }
            }
        }
        R(0) = gm_u8(R(30) + 158);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u16(R(30) + 162);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(30) + 157);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u8(R(30) + 159);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = 0;
                        gm_set_u8(R(30) + 160, R(0));
                        NV_R(31, 1);
                    } else {
                        R(0) = 1;
                        gm_set_u8(R(30) + 160, R(0));
                        NV_R(31, 2);
                    }
                    R(0) = gm_u16(R(30) + 162);
                    R(0) = R(0) & 0xFFFFFFFDu;
                    gm_set_u16(R(30) + 162, R(0));
                }
            }
            NV_R(26, R(30));
            NV_R(27, 0);
            for (;;) {
                R(0) = gm_u32(R(30) + 140);
                if (CMPS(R(27), R(0)) < 0) {
                    GM_LOOP();
                    NV_R(25, R(26));
                    NV_R(28, 0);
                    for (;;) {
                        R(0) = gm_u32(R(30) + 144);
                        if (CMPS(R(28), R(0)) < 0) {
                            GM_LOOP();
                            R(3) = gm_u32(R(25) + 12);
                            if (CMPS(R(3), 0) != 0) {
                                BL(0x80280D14u, hle_fn_80264220);
                            }
                            NV_R(25, R(25) + 4);
                            NV_R(28, R(28) + 1);
                        } else {
                            break;
                        }
                    }
                    NV_R(26, R(26) + 16);
                    NV_R(27, R(27) + 1);
                } else {
                    break;
                }
            }
        }
        if (CMPS(R(31), 1) == 0) {
            NV_R(26, R(30));
            NV_R(28, 0);
            for (;;) {
                R(0) = gm_u32(R(30) + 140);
                if (CMPS(R(28), R(0)) < 0) {
                    GM_LOOP();
                    NV_R(31, R(26));
                    NV_R(27, 0);
                    for (;;) {
                        R(0) = gm_u32(R(30) + 144);
                        if (CMPS(R(27), R(0)) < 0) {
                            GM_LOOP();
                            R(3) = gm_u32(R(31) + 12);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = gm_u32(R(3) + 0);
                                if (CMPS(R(3), 0) != 0) {
                                    R(4) = 1;
                                    BL(0x80280D88u, fn_801A3130);
                                }
                            }
                            NV_R(31, R(31) + 4);
                            NV_R(27, R(27) + 1);
                        } else {
                            break;
                        }
                    }
                    NV_R(26, R(26) + 16);
                    NV_R(28, R(28) + 1);
                } else {
                    break;
                }
            }
        } else {
            if (CMPS(R(31), 2) == 0) {
                NV_R(31, R(30));
                NV_R(28, 0);
                for (;;) {
                    R(0) = gm_u32(R(30) + 140);
                    if (CMPS(R(28), R(0)) < 0) {
                        GM_LOOP();
                        NV_R(26, R(31));
                        NV_R(27, 0);
                        for (;;) {
                            R(0) = gm_u32(R(30) + 144);
                            if (CMPS(R(27), R(0)) < 0) {
                                GM_LOOP();
                                R(3) = gm_u32(R(26) + 12);
                                if (CMPS(R(3), 0) != 0) {
                                    R(3) = gm_u32(R(3) + 0);
                                    R(4) = 0;
                                    if (CMPS(R(3), 0) != 0) {
                                        R(0) = gm_u16(R(3) + 56);
                                        if (CMPU(R(0), 0x1u) == 0) {
                                            R(4) = 1;
                                        }
                                    }
                                    if (CMPS(R(4), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x80280E08u, fn_801A3130);
                                    }
                                }
                                NV_R(26, R(26) + 4);
                                NV_R(27, R(27) + 1);
                            } else {
                                break;
                            }
                        }
                        NV_R(31, R(31) + 16);
                        NV_R(28, R(28) + 1);
                    } else {
                        break;
                    }
                }
            }
        }
        R(3) = R(29);
        BL(0x80280E38u, hle_OSRestoreInterrupts);
    } else {
        BL(0x80280BD8u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 48;
    BL(0x80280E48u, __restore_gpr_entry_802DCDB8);
}

/* 0x80280E60: calls OSDisableInterrupts, fn_80264AE0, fn_80264CD0, fn_80282EF0, fn_80264F90,
 * OSRestoreInterrupts, fn_802627C0, fn_802807E0; a 96-byte frame */
static void nsnd_80e60(GM_CTX) {
    I2_FN(0x80280E60u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(20, R(3));
    NV_R(21, R(6));
    NV_R(22, R(7));
    NV_R(23, R(8));
    if (!CR_BIT(ctx, 1)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
        NV_R(30, 1);
        if (!CR_BIT(ctx, 0)) {
            NV_R(30, R(4));
        }
    } else {
        NV_R(30, 2);
    }
    if (CMPS(R(5), 4) <= 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
        NV_R(29, 1);
        if (!CR_BIT(ctx, 0)) {
            NV_R(29, R(5));
        }
    } else {
        NV_R(29, 4);
    }
    BL(0x80280EC8u, OSDisableInterrupts_801B1140);
    cr_cmp_s(ctx, 0, (int32_t)R(21), 255);
    NV_R(19, R(3));
    NV_R(27, 16);
    if (CR_BIT(ctx, 2)) {
        NV_R(27, 31);
    }
    NV_R(26, (int32_t)R(30) * (int32_t)R(29));
    NV_R(28, R(1) + 8);
    NV_R(25, 0);
    NV_R(31, 0x80280000u);
    for (;;) {
        if (CMPS(R(25), R(26)) < 0) {
            GM_LOOP();
            BL(0x80280EF4u, hle_fn_80264AE0);
            R(4) = R(27);
            R(6) = R(20);
            R(5) = R(31) + 7920;
            BL(0x80280F04u, hle_fn_80264CD0);
            if (CMPS(R(3), 0) == 0) {
                NV_R(24, R(26) - R(25));
                BL(0x80280F14u, hle_fn_80282EF0);
                R(5) = R(3) + 8;
                R(3) = gm_u32(R(3) + 8);
                for (;;) {
                    if (CMPU(R(3), R(5)) != 0) {
                        GM_LOOP();
                        R(0) = gm_u32(R(3) - 84);
                        if (CMPS(R(21), R(0)) < 0) {
                            break;
                        } else {
                            R(4) = gm_u32(R(3) - 112);
                            R(0) = gm_u32(R(3) - 108);
                            R(0) = (int32_t)R(4) * (int32_t)R(0);
                            NV_R(24, R(24) - R(0));
                            CR0(ctx, R(24));
                            if (!CR_BIT(ctx, 1)) {
                                break;
                            } else {
                                R(3) = gm_u32(R(3) + 0);
                            }
                        }
                    } else {
                        break;
                    }
                }
                if (CMPS(R(24), 0) <= 0) {
                    cr_cmp_u(ctx, 0, R(27), 0x1Fu);
                    NV_R(24, 17);
                    if (CR_BIT(ctx, 2)) {
                        NV_R(24, 31);
                    }
                    BL(0x80280FA0u, hle_fn_80264AE0);
                    R(4) = R(24);
                    R(6) = R(20);
                    R(5) = R(31) + 7920;
                    BL(0x80280FB0u, hle_fn_80264CD0);
                } else {
                    NV_R(20, R(1) + 8);
                    NV_R(21, 0);
                    for (;;) {
                        if (CMPS(R(21), R(25)) < 0) {
                            GM_LOOP();
                            BL(0x80280F64u, hle_fn_80264AE0);
                            R(4) = gm_u32(R(20) + 0);
                            BL(0x80280F6Cu, hle_fn_80264F90);
                            NV_R(20, R(20) + 4);
                            NV_R(21, R(21) + 1);
                        } else {
                            break;
                        }
                    }
                    R(3) = R(19);
                    BL(0x80280F84u, hle_OSRestoreInterrupts);
                    R(3) = 0;
                    R(11) = R(1) + 96;
                    return;
                }
            }
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(28) + 0, R(3));
                NV_R(28, R(28) + 4);
                NV_R(25, R(25) + 1);
            } else {
                NV_R(20, R(1) + 8);
                NV_R(21, 0);
                for (;;) {
                    if (CMPS(R(21), R(25)) < 0) {
                        GM_LOOP();
                        BL(0x80280FC8u, hle_fn_80264AE0);
                        R(4) = gm_u32(R(20) + 0);
                        BL(0x80280FD0u, hle_fn_80264F90);
                        NV_R(20, R(20) + 4);
                        NV_R(21, R(21) + 1);
                    } else {
                        break;
                    }
                }
                R(3) = R(19);
                BL(0x80280FE8u, hle_OSRestoreInterrupts);
                R(3) = 0;
                R(11) = R(1) + 96;
                return;
            }
        } else {
            NV_R(24, R(20));
            NV_R(21, R(1) + 8);
            NV_R(26, 0);
            for (;;) {
                if (CMPS(R(26), R(30)) < 0) {
                    GM_LOOP();
                    NV_R(25, R(24));
                    NV_R(28, 0);
                    for (;;) {
                        if (CMPS(R(28), R(29)) < 0) {
                            GM_LOOP();
                            R(3) = gm_u32(R(21) + 0);
                            R(4) = R(27);
                            BL(0x8028102Cu, hle_fn_802627C0);
                            R(0) = gm_u32(R(21) + 0);
                            NV_R(28, R(28) + 1);
                            gm_set_u32(R(25) + 12, R(0));
                            NV_R(25, R(25) + 4);
                            NV_R(21, R(21) + 4);
                        } else {
                            break;
                        }
                    }
                    NV_R(24, R(24) + 16);
                    NV_R(26, R(26) + 1);
                } else {
                    break;
                }
            }
            R(3) = R(20);
            R(4) = R(30);
            R(5) = R(29);
            R(6) = R(22);
            R(7) = R(23);
            BL(0x80281070u, hle_fn_802807E0);
            R(0) = 1;
            gm_set_u8(R(20) + 156, R(0));
            R(3) = R(19);
            BL(0x80281080u, hle_OSRestoreInterrupts);
            R(3) = 1;
            R(11) = R(1) + 96;
            return;
        }
    }
}

/* 0x802810A0: calls OSDisableInterrupts, OSRestoreInterrupts, fn_80264AE0, fn_80264F90,
 * fn_80282EF0, fn_80283260; a 48-byte frame */
static void nsnd_810a0(GM_CTX) {
    I2_FN(0x802810A0u);
    NV_R(24, R(3));
    BL(0x802810BCu, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(R(24) + 156);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) != 0) {
        NV_R(29, R(24));
        NV_R(27, 0);
        NV_R(30, 0);
        for (;;) {
            R(0) = gm_u32(R(24) + 140);
            if (CMPS(R(27), R(0)) < 0) {
                GM_LOOP();
                NV_R(28, R(29));
                NV_R(26, 0);
                for (;;) {
                    R(0) = gm_u32(R(24) + 144);
                    if (CMPS(R(26), R(0)) < 0) {
                        GM_LOOP();
                        NV_R(25, gm_u32(R(28) + 12));
                        if (CMPS(R(25), 0) != 0) {
                            BL(0x80281100u, hle_fn_80264AE0);
                            R(4) = R(25);
                            BL(0x80281108u, hle_fn_80264F90);
                            gm_set_u32(R(28) + 12, R(30));
                        }
                        NV_R(28, R(28) + 4);
                        NV_R(26, R(26) + 1);
                    } else {
                        break;
                    }
                }
                NV_R(29, R(29) + 16);
                NV_R(27, R(27) + 1);
            } else {
                break;
            }
        }
        NV_R(30, 0);
        gm_set_u32(R(24) + 140, R(30));
        BL(0x80281140u, hle_fn_80282EF0);
        R(4) = R(24);
        BL(0x80281148u, hle_fn_80283260);
        gm_set_u8(R(24) + 156, R(30));
        R(3) = R(31);
        BL(0x80281154u, hle_OSRestoreInterrupts);
    } else {
        BL(0x802810D0u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 48;
}

/* ================================================================== nw4r::snd::detail::Voice (by address: the last named function at or before) */

/* 0x80281EF0: calls fn_80264AE0, fn_80264F90, fn_801A3130, fn_802810A0; virtual calls; a 48-byte
 * frame */
static void nsnd_81ef0(GM_CTX) {
    I2_FN(0x80281EF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(22, R(3));
    NV_R(28, R(5));
    NV_R(26, 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(27, 1);
    } else {
        if (CMPS(R(4), 1) == 0) {
            NV_R(27, 3);
            NV_R(26, 1);
        }
    }
    NV_R(30, R(28));
    NV_R(25, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 140);
        if (CMPS(R(25), R(0)) < 0) {
            GM_LOOP();
            NV_R(29, R(30));
            NV_R(24, 0);
            for (;;) {
                R(0) = gm_u32(R(28) + 144);
                if (CMPS(R(24), R(0)) < 0) {
                    GM_LOOP();
                    NV_R(23, gm_u32(R(29) + 12));
                    if (CMPS(R(23), 0) != 0) {
                        if (CMPU(R(23), R(22)) != 0) {
                            R(3) = gm_u32(R(23) + 0);
                            R(4) = 0;
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = gm_u16(R(3) + 56);
                                if (CMPU(R(0), 0x1u) == 0) {
                                    R(4) = 1;
                                }
                            }
                            if (CMPS(R(4), 0) != 0) {
                                R(4) = 0;
                                BL(0x80281FACu, fn_801A3130);
                            }
                            BL(0x80281FB0u, hle_fn_80264AE0);
                            R(4) = R(23);
                            BL(0x80281FB8u, hle_fn_80264F90);
                        } else {
                            if (CMPS(R(26), 0) == 0) {
                                BL(0x80281F70u, hle_fn_80264AE0);
                                R(4) = R(23);
                                BL(0x80281F78u, hle_fn_80264F90);
                            }
                        }
                        gm_set_u32(R(29) + 12, R(31));
                    }
                    NV_R(29, R(29) + 4);
                    NV_R(24, R(24) + 1);
                } else {
                    break;
                }
            }
            NV_R(30, R(30) + 16);
            NV_R(25, R(25) + 1);
        } else {
            break;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    R(0) = 0;
    gm_set_u8(R(28) + 159, R(0));
    gm_set_u8(R(28) + 157, R(0));
    gm_set_u32(R(28) + 140, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x80282004u, hle_fn_802810A0);
    }
    R(12) = gm_u32(R(28) + 148);
    if (CMPS(R(12), 0) != 0) {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = gm_u32(R(28) + 152);
        ctx->ctr = R(12);
        ctx->lr = 0x80282024u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(11) = R(1) + 48;
}

/* 0x80282040: a leaf */
static void nsnd_82040(GM_CTX) {
    LFS(3, F_1_EB08);
    ctx->f[0].u = ctx->f[1].u & ~0x8000000000000000ull;
    FS(4, F(2) - F(3));
    ctx->f[2].u = ctx->f[4].u & ~0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(0), F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, F_0_EB0C);
        cr_fcmp(ctx, 0, F(1), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            cr_fcmp(ctx, 0, F(4), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[6].u = ctx->f[4].u ^ 0x8000000000000000ull;
                LFS(5, F_0_35);
                ctx->f[3].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(2, F_1_12);
                LFS(4, F_0_85);
                FS(6, F(6) / F(1));
                LFS(1, F_M0_12);
                FS(5, F(5) * F(6));
                FS(2, F(2) * F(3));
                FS(3, F(5) - F(4));
                FS(1, F(1) + F(2));
                FS(0, F(3) * F(0));
                STFS(R(4) + 0, 0);
                STFS(R(5) + 0, 1);
            } else {
                ctx->f[5].u = ctx->f[4].u ^ 0x8000000000000000ull;
                LFS(2, F_2_EB28);
                LFS(6, F_0_15);
                FS(4, F(2) * F(4));
                LFS(3, F_1_12);
                FS(7, F(5) / F(1));
                LFS(5, F_0_85);
                LFS(2, F_M0_12);
                FS(6, F(6) * F(7));
                FS(1, F(3) * F(1));
                FS(3, F(6) - F(5));
                FS(1, F(4) - F(1));
                FS(3, F(3) * F(0));
                FS(0, F(2) + F(1));
                STFS(R(4) + 0, 3);
                STFS(R(5) + 0, 0);
            }
        } else {
            cr_fcmp(ctx, 0, F(4), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[5].u = ctx->f[4].u ^ 0x8000000000000000ull;
                LFS(2, F_1_12);
                LFS(4, F_0_35);
                FS(2, F(2) * F(1));
                LFS(3, F_0_85);
                FS(5, F(5) / F(1));
                LFS(1, F_M0_12);
                FS(4, F(4) * F(5));
                FS(1, F(1) + F(2));
                FS(2, F(3) + F(4));
                FS(0, F(2) * F(0));
                STFS(R(4) + 0, 0);
                STFS(R(5) + 0, 1);
            } else {
                ctx->f[5].u = ctx->f[4].u ^ 0x8000000000000000ull;
                LFS(2, F_2_EB28);
                LFS(6, F_0_15);
                FS(4, F(2) * F(4));
                LFS(3, F_0_88);
                FS(7, F(5) / F(1));
                LFS(5, F_0_85);
                LFS(2, F_M0_12);
                FS(6, F(6) * F(7));
                FS(1, F(3) * F(1));
                FS(3, F(5) + F(6));
                FS(1, F(4) + F(1));
                FS(3, F(3) * F(0));
                FS(0, F(2) + F(1));
                STFS(R(4) + 0, 3);
                STFS(R(5) + 0, 0);
            }
        }
    } else {
        LFS(0, F_0_EB0C);
        cr_fcmp(ctx, 0, F(4), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, F_1_12);
            LFS(3, F_0_5_EB18);
            FS(2, F(0) * F(4));
            LFS(0, F_M0_12);
            FS(1, F(3) * F(1));
            STFS(R(4) + 0, 1);
            FS(0, F(0) + F(2));
            STFS(R(5) + 0, 0);
        } else {
            LFS(2, F_0_88);
            LFS(0, F_M0_12);
            FS(2, F(2) * F(4));
            STFS(R(4) + 0, 1);
            FS(0, F(0) + F(2));
            STFS(R(5) + 0, 0);
        }
    }
    LFS(1, R(5) + 0);
    LFS(0, F_1_EB08);
    FS(0, F(1) + F(0));
    STFS(R(5) + 0, 0);
}

/* 0x80282D90: calls fn_802624A0, fn_801A3130; virtual calls; a 32-byte frame */
static void nsnd_82d90(GM_CTX) {
    I2_FN(0x80282D90u);
    NV_R(31, R(3));
    NV_R(26, R(4));
    NV_R(30, R(5));
    NV_R(28, 0);
    NV_R(27, R(31));
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 140);
        if (CMPS(R(29), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(27) + 12);
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(26);
                R(5) = R(30);
                BL(0x80282DD8u, hle_fn_802624A0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(28, 1);
                    break;
                }
            }
            NV_R(27, R(27) + 16);
            NV_R(29, R(29) + 1);
        } else {
            break;
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(0) = gm_u8(R(31) + 158);
        if (CMPS(R(0), 0) != 0) {
            NV_R(28, R(31));
            NV_R(30, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 140);
                if (CMPS(R(30), R(0)) < 0) {
                    GM_LOOP();
                    NV_R(27, R(28));
                    NV_R(29, 0);
                    for (;;) {
                        R(0) = gm_u32(R(31) + 144);
                        if (CMPS(R(29), R(0)) < 0) {
                            GM_LOOP();
                            R(3) = gm_u32(R(27) + 12);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = gm_u32(R(3) + 0);
                                R(4) = 0;
                                if (CMPS(R(3), 0) != 0) {
                                    R(0) = gm_u16(R(3) + 56);
                                    if (CMPU(R(0), 0x1u) == 0) {
                                        R(4) = 1;
                                    }
                                }
                                if (CMPS(R(4), 0) != 0) {
                                    R(4) = 0;
                                    BL(0x80282E64u, fn_801A3130);
                                }
                            }
                            NV_R(27, R(27) + 4);
                            NV_R(29, R(29) + 1);
                        } else {
                            break;
                        }
                    }
                    NV_R(28, R(28) + 16);
                    NV_R(30, R(30) + 1);
                } else {
                    break;
                }
            }
            R(0) = 0;
            gm_set_u8(R(31) + 158, R(0));
        }
        R(12) = gm_u32(R(31) + 148);
        R(0) = 0;
        gm_set_u8(R(31) + 160, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
        gm_set_u8(R(31) + 159, R(0));
        gm_set_u8(R(31) + 157, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(5) = gm_u32(R(31) + 152);
            R(4) = 1;
            ctx->ctr = R(12);
            ctx->lr = 0x80282EC4u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
    R(11) = R(1) + 32;
}

/* 0x80282EE0: a leaf */
static void nsnd_82ee0(GM_CTX) {

}

/* 0x80282F70: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void nsnd_82f70(GM_CTX) {
    I2_FN(0x80282F70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80282FA4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80282FB4u, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80282FC4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802830A0: calls OSDisableInterrupts, fn_80281390, fn_802810A0, OSRestoreInterrupts,
 * fn_80280E60, nw4r::ut::detail::LinkListImpl::Erase, fn_80229160, fn_802818C0, fn_80268C60,
 * fn_80268D50; virtual calls; a 64-byte frame */
static void nsnd_830a0(GM_CTX) {
    I2_FN(0x802830A0u);
    NV_R(31, R(3));
    NV_R(23, R(4));
    NV_R(24, R(5));
    NV_R(25, R(6));
    NV_R(26, R(7));
    NV_R(27, R(8));
    BL(0x802830D0u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(31) + 16);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) == 0) {
        NV_R(29, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 8);
            R(0) = gm_u32(R(3) - 84);
            NV_R(28, R(3) - 252);
            if (CMPS(R(0), R(25)) <= 0) {
                R(4) = gm_u32(R(28) + 140);
                R(3) = R(28);
                R(0) = gm_u32(R(28) + 144);
                NV_R(29, (int32_t)R(4) * (int32_t)R(0));
                BL(0x80283118u, hle_fn_80281390);
                R(3) = R(28);
                BL(0x80283120u, hle_fn_802810A0);
                R(12) = gm_u32(R(28) + 148);
                if (CMPS(R(12), 0) != 0) {
                    R(3) = R(28);
                    R(5) = gm_u32(R(28) + 152);
                    R(4) = 2;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80283140u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
            } else {
                NV_R(29, 0);
            }
        }
        if (CMPS(R(29), 0) == 0) {
            R(3) = R(30);
            BL(0x80283150u, hle_OSRestoreInterrupts);
            R(3) = 0;
            R(11) = R(1) + 64;
            return;
        }
    }
    R(3) = gm_u32(R(31) + 20);
    R(4) = R(23);
    R(5) = R(24);
    R(6) = R(25);
    NV_R(28, R(3) - 252);
    R(7) = R(26);
    R(3) = R(28);
    R(8) = R(27);
    BL(0x8028317Cu, hle_fn_80280E60);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(25) & 0xFFu;
        gm_set_u32(R(28) + 168, R(0));
        BL(0x802831A0u, OSDisableInterrupts_801B1140);
        NV_R(27, R(28) + 252);
        NV_R(29, R(3));
        R(4) = R(27);
        R(3) = R(31) + 16;
        BL(0x802831B4u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
        R(3) = R(31) + 8;
        for (;;) {
            R(0) = gm_u32(R(31) + 8);
            if (CMPU(R(3), R(0)) != 0) {
                GM_LOOP();
                R(5) = gm_u32(R(3) + 4);
                R(0) = gm_u32(R(28) + 168);
                R(4) = gm_u32(R(5) - 84);
                if (CMPS(R(4), R(0)) <= 0) {
                    break;
                } else {
                    R(3) = R(5);
                }
            } else {
                break;
            }
        }
        gm_set_u32(R(1) + 8, R(3));
        R(5) = R(27);
        R(3) = R(31) + 4;
        R(4) = R(1) + 8;
        BL(0x802831F8u, hle_fn_80229160);
        R(3) = R(29);
        BL(0x80283200u, hle_OSRestoreInterrupts);
        NV_R(29, R(31) + 8);
        for (;;) {
            if (CMPU(R(27), R(29)) != 0) {
                GM_LOOP();
                R(0) = gm_u32(R(27) - 84);
                R(3) = R(27) - 252;
                if (CMPS(R(0), 1) <= 0) {
                    break;
                } else {
                    if (CMPS(R(0), 255) != 0) {
                        BL(0x80283224u, hle_fn_802818C0);
                    }
                    NV_R(27, gm_u32(R(27) + 0));
                }
            } else {
                break;
            }
        }
        BL(0x80283234u, hle_fn_80268C60);
        R(4) = R(28);
        BL(0x8028323Cu, hle_fn_80268D50);
        R(3) = R(30);
        BL(0x80283244u, hle_OSRestoreInterrupts);
        R(3) = R(28);
    } else {
        R(3) = R(30);
        BL(0x8028318Cu, hle_OSRestoreInterrupts);
        R(3) = 0;
    }
    R(11) = R(1) + 64;
}

/* 0x80283260: calls OSDisableInterrupts, fn_80268C60, fn_80268D80,
 * nw4r::ut::detail::LinkListImpl::Erase, fn_80229160, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_83260(GM_CTX) {
    I2_FN(0x80283260u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80283288u, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    BL(0x80283290u, hle_fn_80268C60);
    R(4) = R(29);
    BL(0x80283298u, hle_fn_80268D80);
    BL(0x8028329Cu, OSDisableInterrupts_801B1140);
    NV_R(29, R(29) + 252);
    NV_R(30, R(3));
    R(4) = R(29);
    R(3) = R(28) + 4;
    BL(0x802832B0u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(0) = R(28) + 20;
    gm_set_u32(R(1) + 8, R(0));
    R(5) = R(29);
    R(3) = R(28) + 16;
    R(4) = R(1) + 8;
    BL(0x802832C8u, hle_fn_80229160);
    R(3) = R(30);
    BL(0x802832D0u, hle_OSRestoreInterrupts);
    R(3) = R(31);
    BL(0x802832D8u, hle_OSRestoreInterrupts);
}

/* 0x80283300: calls fn_80280870, fn_80280910, OSDisableInterrupts, fn_80280BA0,
 * OSRestoreInterrupts; a 32-byte frame */
static void nsnd_83300(GM_CTX) {
    I2_FN(0x80283300u);
    NV_R(30, R(3) + 8);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 8));
    for (;;) {
        if (CMPU(R(31), R(30)) != 0) {
            GM_LOOP();
            R(3) = R(31);
            NV_R(31, gm_u32(R(31) + 0));
            R(3) = R(3) - 252;
            BL(0x80283338u, hle_fn_80280870);
        } else {
            break;
        }
    }
    NV_R(30, gm_u32(R(29) + 8));
    NV_R(31, R(29) + 8);
    for (;;) {
        if (CMPU(R(30), R(31)) != 0) {
            GM_LOOP();
            R(3) = R(30);
            NV_R(30, gm_u32(R(30) + 0));
            R(3) = R(3) - 252;
            BL(0x8028335Cu, hle_fn_80280910);
        } else {
            break;
        }
    }
    BL(0x80283368u, OSDisableInterrupts_801B1140);
    { uint32_t ea_ = R(29) + 8; R(31) = ld32(base, ea_); R(29) = ea_; }
    NV_R(30, R(3));
    for (;;) {
        if (CMPU(R(31), R(29)) != 0) {
            GM_LOOP();
            R(3) = R(31);
            NV_R(31, gm_u32(R(31) + 0));
            R(3) = R(3) - 252;
            BL(0x80283384u, hle_fn_80280BA0);
        } else {
            break;
        }
    }
    R(3) = R(30);
    BL(0x80283394u, hle_OSRestoreInterrupts);
}

/* 0x802833B0: calls OSDisableInterrupts, fn_80281E70, OSRestoreInterrupts; a 32-byte frame */
static void nsnd_833b0(GM_CTX) {
    I2_FN(0x802833B0u);
    NV_R(29, R(3));
    BL(0x802833D0u, OSDisableInterrupts_801B1140);
    { uint32_t ea_ = R(29) + 8; R(30) = ld32(base, ea_); R(29) = ea_; }
    NV_R(31, R(3));
    for (;;) {
        if (CMPU(R(30), R(29)) != 0) {
            GM_LOOP();
            R(3) = R(30);
            NV_R(30, gm_u32(R(30) + 0));
            R(3) = R(3) - 252;
            BL(0x802833ECu, hle_fn_80281E70);
        } else {
            break;
        }
    }
    R(3) = R(31);
    BL(0x802833FCu, hle_OSRestoreInterrupts);
}

/* 0x80283420: calls OSDisableInterrupts, nw4r::ut::detail::LinkListImpl::Erase, fn_80229160,
 * OSRestoreInterrupts, fn_802818C0; a 48-byte frame */
static void nsnd_83420(GM_CTX) {
    I2_FN(0x80283420u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x80283440u, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    BL(0x80283448u, OSDisableInterrupts_801B1140);
    NV_R(29, R(28) + 252);
    NV_R(30, R(3));
    R(4) = R(29);
    R(3) = R(27) + 4;
    BL(0x8028345Cu, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(0) = R(27) + 20;
    gm_set_u32(R(1) + 12, R(0));
    R(5) = R(29);
    R(3) = R(27) + 16;
    R(4) = R(1) + 12;
    BL(0x80283474u, hle_fn_80229160);
    R(3) = R(30);
    BL(0x8028347Cu, hle_OSRestoreInterrupts);
    BL(0x80283480u, OSDisableInterrupts_801B1140);
    NV_R(30, R(3));
    R(4) = R(29);
    R(3) = R(27) + 16;
    BL(0x80283490u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(3) = R(27) + 8;
    for (;;) {
        R(0) = gm_u32(R(27) + 8);
        if (CMPU(R(3), R(0)) != 0) {
            GM_LOOP();
            R(5) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(28) + 168);
            R(4) = gm_u32(R(5) - 84);
            if (CMPS(R(4), R(0)) <= 0) {
                break;
            } else {
                R(3) = R(5);
            }
        } else {
            break;
        }
    }
    gm_set_u32(R(1) + 8, R(3));
    R(5) = R(29);
    R(3) = R(27) + 4;
    R(4) = R(1) + 8;
    BL(0x802834D0u, hle_fn_80229160);
    R(3) = R(30);
    BL(0x802834D8u, hle_OSRestoreInterrupts);
    NV_R(30, R(27) + 8);
    for (;;) {
        if (CMPU(R(29), R(30)) != 0) {
            GM_LOOP();
            R(0) = gm_u32(R(29) - 84);
            R(3) = R(29) - 252;
            if (CMPS(R(0), 1) <= 0) {
                break;
            } else {
                if (CMPS(R(0), 255) != 0) {
                    BL(0x802834FCu, hle_fn_802818C0);
                }
                NV_R(29, gm_u32(R(29) + 0));
            }
        } else {
            break;
        }
    }
    R(3) = R(31);
    BL(0x80283510u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 48;
}

/* 0x80283530: calls OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void nsnd_83530(GM_CTX) {
    I2_FN(0x80283530u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80283550u, OSDisableInterrupts_801B1140);
    R(4) = gm_u32(R(30) + 8);
    R(0) = R(30) + 8;
    for (;;) {
        if (CMPU(R(4), R(0)) != 0) {
            GM_LOOP();
            R(6) = R(4);
            R(4) = gm_u32(R(4) + 0);
            R(5) = gm_u8(R(6) - 96);
            if (CMPS(R(5), 0) != 0) {
                R(5) = gm_u16(R(6) - 90);
                R(5) = R(5) |R(31);
                gm_set_u16(R(6) - 90, R(5));
            }
        } else {
            break;
        }
    }
    BL(0x8028358Cu, hle_OSRestoreInterrupts);
}

/* 0x802839D0: a leaf */
static void nsnd_839d0(GM_CTX) {
    if (CMPS(R(3), 127) <= 0) {
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(0) = R(3) & ~R(0);
    } else {
        R(0) = 127;
    }
    R(9) = (int32_t)R(0) * 10;
    R(3) = GM_HA(D_802FC700);
    R(3) = D_802FC700;
    R(0) = gm_u16(R(3) + R(9));
    R(3) = R(3) + R(9);
    gm_set_u16(R(4) + 0, R(0));
    R(0) = gm_u16(R(3) + 2);
    gm_set_u16(R(5) + 0, R(0));
    R(0) = gm_u16(R(3) + 4);
    gm_set_u16(R(6) + 0, R(0));
    R(0) = gm_u16(R(3) + 6);
    gm_set_u16(R(7) + 0, R(0));
    R(0) = gm_u16(R(3) + 8);
    gm_set_u16(R(8) + 0, R(0));
}

/* 0x80283BC0: a leaf */
static void nsnd_83bc0(GM_CTX) {
    gm_set_u32(R(3) + 0, R(4));
}

/* 0x80283E80: calls __dl__FPv; a 16-byte frame */
static void nsnd_83e80(GM_CTX) {
    I2_FN(0x80283E80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80283EA8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80283F60: calls fn_80267190, OSLockMutex, OSUnlockMutex, nw4r::ut::detail::LinkListImpl::Erase,
 * fn_8026DB00; virtual calls; a 32-byte frame */
static void nsnd_83f60(GM_CTX) {
    I2_FN(0x80283F60u);
    NV_R(29, R(3));
    BL(0x80283F80u, hle_fn_80267190);
    NV_R(30, gm_u32(R(29) + 556));
    NV_R(31, R(30) + 16);
    R(3) = R(31);
    BL(0x80283F90u, OSLockMutex_801B2E60);
    R(0) = gm_u32(R(30) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 4;
        R(4) = R(29) + 240;
        BL(0x80283FB4u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
        R(12) = gm_u32(R(29) + 0);
        R(3) = R(29);
        R(4) = -1;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x80283FCCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(30);
        R(4) = R(29);
        BL(0x80283FD8u, hle_fn_8026DB00);
        R(3) = R(31);
        BL(0x80283FE0u, OSUnlockMutex_801B2F40);
    } else {
        R(3) = R(31);
        BL(0x80283FA4u, OSUnlockMutex_801B2F40);
    }
}

/* 0x80284060: calls OSLockMutex, nw4r::ut::detail::LinkListImpl::Erase, fn_80229160, OSUnlockMutex;
 * a 32-byte frame */
static void nsnd_84060(GM_CTX) {
    I2_FN(0x80284060u);
    NV_R(28, R(3));
    R(4) = gm_u8(R(3) + 152);
    R(0) = gm_u32(R(3) + 80);
    R(4) = R(4) + R(0);
    if (CMPS(R(4), 127) <= 0) {
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        NV_R(29, R(4) & ~R(0));
    } else {
        NV_R(29, 127);
    }
    NV_R(30, gm_u32(R(3) + 556));
    NV_R(31, R(30) + 16);
    R(3) = R(31);
    BL(0x802840B4u, OSLockMutex_801B2E60);
    NV_R(28, R(28) + 240);
    R(3) = R(30) + 4;
    R(4) = R(28);
    BL(0x802840C4u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(3) = gm_u32(R(30) + 8);
    R(0) = R(30) + 8;
    for (;;) {
        if (CMPU(R(3), R(0)) != 0) {
            GM_LOOP();
            R(5) = gm_u8(R(3) - 88);
            R(4) = gm_u32(R(3) - 160);
            R(5) = R(5) + R(4);
            if (CMPS(R(5), 127) <= 0) {
                { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                R(4) = R(5) & ~R(4);
            } else {
                R(4) = 127;
            }
            if (CMPS(R(29), R(4)) < 0) {
                break;
            } else {
                R(3) = gm_u32(R(3) + 0);
            }
        } else {
            break;
        }
    }
    gm_set_u32(R(1) + 8, R(3));
    R(5) = R(28);
    R(3) = R(30) + 4;
    R(4) = R(1) + 8;
    BL(0x8028411Cu, hle_fn_80229160);
    R(3) = R(31);
    BL(0x80284124u, OSUnlockMutex_801B2F40);
}

/* 0x80284170: calls fn_802841D0 */
static void nsnd_84170(GM_CTX) {
    R(3) = gm_u32(R(3) + 552);
    hle_fn_802841D0(ctx, base);
}

/* 0x80284190: a leaf */
static void nsnd_84190(GM_CTX) {
    R(3) = R(3) + 272;
}

/* 0x802841B0: a leaf */
static void nsnd_841b0(GM_CTX) {
    R(3) = D_8042AD70;
}

/* 0x802841D0: a leaf */
static void nsnd_841d0(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 552);
        if (CMPU(R(0), R(3)) == 0) {
            R(0) = 0;
            gm_set_u32(R(4) + 552, R(0));
        }
    }
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 0, R(0));
    }
}

/* 0x80284700: calls fn_8027B5F0, OSLockMutex, fn_8027BA90, fn_80268C60, fn_80268D80, fn_802850F0,
 * fn_802686A0, fn_80268C40, OSUnlockMutex, fn_80284650, fn_80268D50; a 48-byte frame */
static void nsnd_84700(GM_CTX) {
    I2_FN(0x80284700u);
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(29, R(8));
    NV_R(30, R(9));
    NV_R(31, R(10));
    BL(0x80284738u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284740u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(24) + 204);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80284750u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80284758u, OSLockMutex_801B2E60);
        R(0) = gm_u8(R(24) + 205);
        if (CMPS(R(0), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
            NV_R(23, R(24));
            if (!CR_BIT(ctx, 2)) {
                NV_R(23, R(24) + 192);
            }
            BL(0x80284778u, hle_fn_8027B5F0);
            R(4) = R(23);
            BL(0x80284780u, hle_fn_8027BA90);
            R(0) = 0;
            gm_set_u8(R(24) + 205, R(0));
        }
        R(0) = gm_u8(R(24) + 204);
        if (CMPS(R(0), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
            NV_R(23, R(24));
            if (!CR_BIT(ctx, 2)) {
                NV_R(23, R(24) + 180);
            }
            BL(0x802847A8u, hle_fn_80268C60);
            R(4) = R(23);
            BL(0x802847B0u, hle_fn_80268D80);
            R(0) = 0;
            gm_set_u8(R(24) + 204, R(0));
        }
        BL(0x802847BCu, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x802847C4u, OSLockMutex_801B2E60);
        R(4) = gm_u32(R(24) + 276);
        R(3) = 0;
        if (CMPS(R(4), 0) != 0) {
            R(0) = gm_u8(R(4) + 54);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(24);
            BL(0x802847F4u, hle_fn_802850F0);
            R(3) = gm_u32(R(24) + 276);
            BL(0x802847FCu, hle_fn_802686A0);
        }
        R(3) = gm_u32(R(24) + 276);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8028480Cu, hle_fn_80268C40);
        }
        R(0) = 0;
        gm_set_u32(R(24) + 276, R(0));
        BL(0x80284818u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80284820u, OSUnlockMutex_801B2F40);
        BL(0x80284824u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8028482Cu, OSUnlockMutex_801B2F40);
    }
    R(3) = R(24);
    R(4) = R(29);
    R(5) = R(30);
    R(6) = R(31);
    BL(0x80284840u, hle_fn_80284650);
    cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
    gm_set_u32(R(24) + 232, R(25));
    NV_R(23, R(24));
    gm_set_u32(R(24) + 236, R(26));
    gm_set_u32(R(24) + 240, R(27));
    gm_set_u32(R(24) + 244, R(28));
    if (!CR_BIT(ctx, 2)) {
        NV_R(23, R(24) + 180);
    }
    BL(0x80284864u, hle_fn_80268C60);
    R(4) = R(23);
    BL(0x8028486Cu, hle_fn_80268D50);
    R(0) = 1;
    gm_set_u8(R(24) + 204, R(0));
    BL(0x80284878u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284880u, OSUnlockMutex_801B2F40);
    R(11) = R(1) + 48;
    R(3) = 1;
    BL(0x8028488Cu, __restore_gpr_entry_802DCDB0);
}

/* 0x802848A0: calls fn_8027B5F0, OSLockMutex, fn_8027BA20, OSUnlockMutex; a 16-byte frame */
static void nsnd_848a0(GM_CTX) {
    I2_FN(0x802848A0u);
    NV_R(30, R(3));
    BL(0x802848BCu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802848C4u, OSLockMutex_801B2E60);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    NV_R(31, R(30));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(30) + 192);
    }
    BL(0x802848D8u, hle_fn_8027B5F0);
    R(4) = R(31);
    BL(0x802848E0u, hle_fn_8027BA20);
    R(0) = 1;
    gm_set_u8(R(30) + 205, R(0));
    BL(0x802848ECu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802848F4u, OSUnlockMutex_801B2F40);
    R(3) = 1;
}

/* 0x80284910: calls fn_8027B5F0, OSLockMutex, fn_8027BA90, fn_80268C60, fn_80268D80, fn_802850F0,
 * fn_802686A0, fn_80268C40, OSUnlockMutex; a 16-byte frame */
static void nsnd_84910(GM_CTX) {
    I2_FN(0x80284910u);
    NV_R(30, R(3));
    BL(0x8028492Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284934u, OSLockMutex_801B2E60);
    BL(0x80284938u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284940u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(30) + 205);
    if (CMPS(R(0), 0) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        NV_R(31, R(30));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, R(30) + 192);
        }
        BL(0x80284960u, hle_fn_8027B5F0);
        R(4) = R(31);
        BL(0x80284968u, hle_fn_8027BA90);
        R(0) = 0;
        gm_set_u8(R(30) + 205, R(0));
    }
    R(0) = gm_u8(R(30) + 204);
    if (CMPS(R(0), 0) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        NV_R(31, R(30));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, R(30) + 180);
        }
        BL(0x80284990u, hle_fn_80268C60);
        R(4) = R(31);
        BL(0x80284998u, hle_fn_80268D80);
        R(0) = 0;
        gm_set_u8(R(30) + 204, R(0));
    }
    BL(0x802849A4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x802849ACu, OSLockMutex_801B2E60);
    R(4) = gm_u32(R(30) + 276);
    R(3) = 0;
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u8(R(4) + 54);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 1;
        }
    }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x802849DCu, hle_fn_802850F0);
        R(3) = gm_u32(R(30) + 276);
        BL(0x802849E4u, hle_fn_802686A0);
    }
    R(3) = gm_u32(R(30) + 276);
    if (CMPS(R(3), 0) != 0) {
        BL(0x802849F4u, hle_fn_80268C40);
    }
    R(0) = 0;
    gm_set_u32(R(30) + 276, R(0));
    BL(0x80284A00u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284A08u, OSUnlockMutex_801B2F40);
    BL(0x80284A0Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284A14u, OSUnlockMutex_801B2F40);
    BL(0x80284A18u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284A20u, OSUnlockMutex_801B2F40);
}

/* 0x80284A40: calls fn_8027B5F0, OSLockMutex, fn_80281460, OSUnlockMutex; a 16-byte frame */
static void nsnd_84a40(GM_CTX) {
    I2_FN(0x80284A40u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80284A60u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284A68u, OSLockMutex_801B2E60);
    R(3) = R(31) & 0xFFu;
    R(5) = gm_u32(R(30) + 276);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(4) = 0;
    R(0) = R(0) |R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(30) + 206, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(5) + 54);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(5) = gm_u32(R(30) + 276);
        R(3) = gm_u8(R(5) + 53);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPU(R(31), R(0)) != 0) {
            gm_set_u8(R(5) + 53, R(31));
            R(4) = R(31);
            R(3) = gm_u32(R(5) + 208);
            BL(0x80284AD0u, hle_fn_80281460);
        }
    }
    BL(0x80284AD4u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284ADCu, OSUnlockMutex_801B2F40);
}

/* 0x80284B20: calls fn_8027B5F0, OSLockMutex, fn_8027BA90, fn_80268C60, fn_80268D80, fn_802850F0,
 * fn_802686A0, fn_80268C40, OSUnlockMutex; a 32-byte frame */
static void nsnd_84b20(GM_CTX) {
    I2_FN(0x80284B20u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80284B48u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284B50u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(29) + 204);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(29) + 232);
        if (CMPU(R(30), R(0)) <= 0) {
            if (CMPU(R(0), R(31)) <= 0) {
                BL(0x80284B74u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80284B7Cu, OSLockMutex_801B2E60);
                R(0) = gm_u8(R(29) + 205);
                if (CMPS(R(0), 0) != 0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    NV_R(31, R(29));
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(31, R(29) + 192);
                    }
                    BL(0x80284B9Cu, hle_fn_8027B5F0);
                    R(4) = R(31);
                    BL(0x80284BA4u, hle_fn_8027BA90);
                    R(0) = 0;
                    gm_set_u8(R(29) + 205, R(0));
                }
                R(0) = gm_u8(R(29) + 204);
                if (CMPS(R(0), 0) != 0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    NV_R(31, R(29));
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(31, R(29) + 180);
                    }
                    BL(0x80284BCCu, hle_fn_80268C60);
                    R(4) = R(31);
                    BL(0x80284BD4u, hle_fn_80268D80);
                    R(0) = 0;
                    gm_set_u8(R(29) + 204, R(0));
                }
                BL(0x80284BE0u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80284BE8u, OSLockMutex_801B2E60);
                R(4) = gm_u32(R(29) + 276);
                R(3) = 0;
                if (CMPS(R(4), 0) != 0) {
                    R(0) = gm_u8(R(4) + 54);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = 1;
                    }
                }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(29);
                    BL(0x80284C18u, hle_fn_802850F0);
                    R(3) = gm_u32(R(29) + 276);
                    BL(0x80284C20u, hle_fn_802686A0);
                }
                R(3) = gm_u32(R(29) + 276);
                if (CMPS(R(3), 0) != 0) {
                    BL(0x80284C30u, hle_fn_80268C40);
                }
                R(0) = 0;
                gm_set_u32(R(29) + 276, R(0));
                BL(0x80284C3Cu, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80284C44u, OSUnlockMutex_801B2F40);
                BL(0x80284C48u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80284C50u, OSUnlockMutex_801B2F40);
            }
        }
    }
    BL(0x80284C54u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284C5Cu, OSUnlockMutex_801B2F40);
}

/* 0x80284C80: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_8027BA90, fn_80268C60, fn_80268D80,
 * fn_802850F0, fn_802686A0, fn_80268C40, fn_80284F30; a 16-byte frame */
static void nsnd_84c80(GM_CTX) {
    I2_FN(0x80284C80u);
    NV_R(31, R(3));
    BL(0x80284C9Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284CA4u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(31) + 204);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 205);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(31) + 206);
            if (CMPS(R(0), 0) == 0) {
                R(3) = gm_u8(R(31) + 207);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(31) + 276);
                    if (CMPS(R(0), 0) == 0) {
                        BL(0x80284D04u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284D0Cu, OSLockMutex_801B2E60);
                        R(0) = gm_u8(R(31) + 205);
                        if (CMPS(R(0), 0) != 0) {
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            NV_R(30, R(31));
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(30, R(31) + 192);
                            }
                            BL(0x80284D2Cu, hle_fn_8027B5F0);
                            R(4) = R(30);
                            BL(0x80284D34u, hle_fn_8027BA90);
                            R(0) = 0;
                            gm_set_u8(R(31) + 205, R(0));
                        }
                        R(0) = gm_u8(R(31) + 204);
                        if (CMPS(R(0), 0) != 0) {
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            NV_R(30, R(31));
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(30, R(31) + 180);
                            }
                            BL(0x80284D5Cu, hle_fn_80268C60);
                            R(4) = R(30);
                            BL(0x80284D64u, hle_fn_80268D80);
                            R(0) = 0;
                            gm_set_u8(R(31) + 204, R(0));
                        }
                        BL(0x80284D70u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284D78u, OSLockMutex_801B2E60);
                        R(4) = gm_u32(R(31) + 276);
                        R(3) = 0;
                        if (CMPS(R(4), 0) != 0) {
                            R(0) = gm_u8(R(4) + 54);
                            if (CMPS(R(0), 0) != 0) {
                                R(3) = 1;
                            }
                        }
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(31);
                            BL(0x80284DA8u, hle_fn_802850F0);
                            R(3) = gm_u32(R(31) + 276);
                            BL(0x80284DB0u, hle_fn_802686A0);
                        }
                        R(3) = gm_u32(R(31) + 276);
                        if (CMPS(R(3), 0) != 0) {
                            BL(0x80284DC0u, hle_fn_80268C40);
                        }
                        R(0) = 0;
                        gm_set_u32(R(31) + 276, R(0));
                        BL(0x80284DCCu, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284DD4u, OSUnlockMutex_801B2F40);
                        BL(0x80284DD8u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284DE0u, OSUnlockMutex_801B2F40);
                        BL(0x80284DE4u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284DECu, OSUnlockMutex_801B2F40);
                        return;
                    }
                }
                if (CMPS(R(3), 0) == 0) {
                    R(4) = gm_u32(R(31) + 224);
                    R(3) = R(31);
                    R(5) = gm_u32(R(31) + 228);
                    BL(0x80284E08u, hle_fn_80284F30);
                    if (CMPS(R(3), 0) == 0) {
                        BL(0x80284E14u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284E1Cu, OSLockMutex_801B2E60);
                        R(0) = gm_u8(R(31) + 205);
                        if (CMPS(R(0), 0) != 0) {
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            NV_R(30, R(31));
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(30, R(31) + 192);
                            }
                            BL(0x80284E3Cu, hle_fn_8027B5F0);
                            R(4) = R(30);
                            BL(0x80284E44u, hle_fn_8027BA90);
                            R(0) = 0;
                            gm_set_u8(R(31) + 205, R(0));
                        }
                        R(0) = gm_u8(R(31) + 204);
                        if (CMPS(R(0), 0) != 0) {
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            NV_R(30, R(31));
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(30, R(31) + 180);
                            }
                            BL(0x80284E6Cu, hle_fn_80268C60);
                            R(4) = R(30);
                            BL(0x80284E74u, hle_fn_80268D80);
                            R(0) = 0;
                            gm_set_u8(R(31) + 204, R(0));
                        }
                        BL(0x80284E80u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284E88u, OSLockMutex_801B2E60);
                        R(4) = gm_u32(R(31) + 276);
                        R(3) = 0;
                        if (CMPS(R(4), 0) != 0) {
                            R(0) = gm_u8(R(4) + 54);
                            if (CMPS(R(0), 0) != 0) {
                                R(3) = 1;
                            }
                        }
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(31);
                            BL(0x80284EB8u, hle_fn_802850F0);
                            R(3) = gm_u32(R(31) + 276);
                            BL(0x80284EC0u, hle_fn_802686A0);
                        }
                        R(3) = gm_u32(R(31) + 276);
                        if (CMPS(R(3), 0) != 0) {
                            BL(0x80284ED0u, hle_fn_80268C40);
                        }
                        R(0) = 0;
                        gm_set_u32(R(31) + 276, R(0));
                        BL(0x80284EDCu, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284EE4u, OSUnlockMutex_801B2F40);
                        BL(0x80284EE8u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284EF0u, OSUnlockMutex_801B2F40);
                        BL(0x80284EF4u, hle_fn_8027B5F0);
                        R(3) = R(3) + 852;
                        BL(0x80284EFCu, OSUnlockMutex_801B2F40);
                        return;
                    }
                }
            }
            R(3) = R(31);
            BL(0x80284F08u, hle_fn_802850F0);
            BL(0x80284F0Cu, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80284F14u, OSUnlockMutex_801B2F40);
        } else {
            BL(0x80284CD0u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80284CD8u, OSUnlockMutex_801B2F40);
        }
    } else {
        BL(0x80284CB4u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80284CBCu, OSUnlockMutex_801B2F40);
    }
}

/* 0x80284F30: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, __div2i, fn_80268A50, fn_802698A0,
 * fn_802698C0, fn_802698E0, fn_80269980, fn_80269990, fn_80268620; virtual calls; a 176-byte frame
 * */
static void nsnd_84f30(GM_CTX) {
    I2_FN(0x80284F30u);
    NV_R(31, R(4));
    NV_R(30, R(5));
    NV_R(29, R(3));
    BL(0x80284F58u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80284F60u, OSLockMutex_801B2E60);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(4) = gm_u8(R(29) + 220);
    R(10) = R(30);
    R(12) = gm_u32(R(12) + 12);
    R(5) = R(1) + 8;
    NV_R(31, R(4) + 64);
    R(4) = R(29) + 264;
    R(6) = R(1) + 32;
    R(7) = gm_u32(R(29) + 232);
    R(8) = gm_u32(R(29) + 236);
    R(9) = 0;
    ctx->ctr = R(12);
    ctx->lr = 0x80284F98u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(29) + 240);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 1) == 0) {
                R(3) = gm_u32(R(29) + 244);
                R(6) = 1000;
                R(0) = gm_u32(R(1) + 44);
                R(5) = 0;
                R(4) = (int32_t)R(3) * (int32_t)R(0);
                R(3) = ((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32;
                BL(0x80284FECu, __div2i_802DCEC4);
                NV_R(30, R(4));
            }
        } else {
            NV_R(30, gm_u32(R(29) + 244));
        }
        R(0) = gm_u32(R(1) + 52);
        if (CMPU(R(30), R(0)) <= 0) {
            R(0) = gm_u32(R(1) + 40);
            R(3) = 2;
            R(4) = gm_u32(R(29) + 216);
            if (CMPS(R(0), 2) <= 0) {
                R(3) = R(0);
            }
            R(6) = GM_HA(FN_80285500);
            R(5) = R(31);
            R(7) = R(29);
            R(6) = FN_80285500;
            BL(0x8028503Cu, hle_fn_80268A50);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u8(R(1) + 12);
                BL(0x80285064u, hle_fn_802698A0);
                R(4) = gm_u8(R(1) + 13);
                R(3) = R(31);
                BL(0x80285070u, hle_fn_802698C0);
                R(4) = gm_u8(R(1) + 14);
                R(3) = R(31);
                BL(0x8028507Cu, hle_fn_802698E0);
                R(4) = gm_u8(R(1) + 15);
                R(3) = R(31);
                BL(0x80285088u, hle_fn_80269980);
                R(4) = gm_u8(R(1) + 16);
                R(3) = R(31);
                BL(0x80285094u, hle_fn_80269990);
                R(0) = gm_u8(R(29) + 208);
                R(3) = R(31);
                gm_set_u8(R(31) + 57, R(0));
                R(6) = R(30);
                R(4) = R(1) + 32;
                R(5) = -1;
                BL(0x802850B0u, hle_fn_80268620);
                R(0) = 1;
                gm_set_u32(R(29) + 276, R(31));
                gm_set_u8(R(29) + 207, R(0));
                BL(0x802850C0u, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x802850C8u, OSUnlockMutex_801B2F40);
                R(3) = 1;
            } else {
                BL(0x8028504Cu, hle_fn_8027B5F0);
                R(3) = R(3) + 852;
                BL(0x80285054u, OSUnlockMutex_801B2F40);
                R(3) = 0;
            }
        } else {
            BL(0x80285000u, hle_fn_8027B5F0);
            R(3) = R(3) + 852;
            BL(0x80285008u, OSUnlockMutex_801B2F40);
            R(3) = 0;
        }
    } else {
        BL(0x80284FA4u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80284FACu, OSUnlockMutex_801B2F40);
        R(3) = 0;
    }
}

/* 0x802850F0: calls fn_8027B5F0, OSLockMutex, OSUnlockMutex, fn_80265F60, fn_80268900, fn_80265FA0,
 * fn_802817D0; a 224-byte frame */
static void nsnd_850f0(GM_CTX) {
    I2_FN(0x802850F0u);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 24, R(0));
    NV_R(31, R(3));
    gm_set_u32(R(1) + 32, R(0));
    BL(0x80285168u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80285170u, OSLockMutex_801B2E60);
    R(0) = gm_u32(R(31) + 276);
    if (CMPS(R(0), 0) != 0) {
        LFS(28, F_1_EB78);
        LFS(0, R(31) + 8);
        R(3) = gm_u8(R(31) + 268);
        FS(28, F(28) * F(0));
        LFS(0, R(31) + 264);
        LFS(29, F_1_EB78);
        cr_cmp_u(ctx, 0, R(3), 0x1u);
        LFS(1, R(31) + 4);
        FS(28, F(28) * F(0));
        FS(29, F(29) * F(1));
        LFS(27, F_0_EB7C);
        if (CR_BIT(ctx, 1)) {
            R(0) = R(3) - 64;
            { uint32_t ea_ = D_I2F_SIGNED_EB90; ctx->f[2].u = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 36, R(0));
            LFS(0, F_63_EB80);
            { uint32_t ea_ = (R(1) + 32); ctx->f[1].u = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            FS(27, F(27) + F(0));
        } else {
            R(0) = R(3) - 63;
            { uint32_t ea_ = D_I2F_SIGNED_EB90; ctx->f[2].u = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 28, R(0));
            LFS(0, F_63_EB80);
            { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            FS(27, F(27) + F(0));
        }
        LFS(0, R(31) + 212);
        R(3) = gm_u8(R(31) + 269);
        FS(27, F(27) * F(0));
        LFS(0, R(31) + 12);
        cr_cmp_u(ctx, 0, R(3), 0x1u);
        LFS(26, F_0_EB7C);
        FS(27, F(27) + F(0));
        if (CR_BIT(ctx, 1)) {
            gm_set_u32(R(1) + 36, R(3));
            { uint32_t ea_ = D_I2F_UNSIGNED_EB98; ctx->f[2].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 32); ctx->f[1].u = ld64(base, ea_); }
            LFS(0, F_63_EB80);
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            FS(26, F(26) + F(0));
        } else {
            R(0) = R(3) + 1;
            { uint32_t ea_ = D_I2F_SIGNED_EB90; ctx->f[2].u = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 28, R(0));
            LFS(0, F_63_EB80);
            { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            FS(26, F(26) + F(0));
        }
        R(0) = gm_u8(R(31) + 273);
        NV_R(28, R(1) + 12);
        gm_set_u32(R(1) + 36, R(0));
        NV_R(27, R(1) + 8);
        LFS(23, F_0_EB7C);
        NV_R(26, 0);
        { uint32_t ea_ = D_I2F_UNSIGNED_EB98; ctx->f[30].u = ld64(base, ea_); }
        { uint32_t ea_ = (R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
        ctx->f[25].u = ctx->f[23].u;
        gm_set_u32(R(1) + 28, R(3));
        FS(0, F(0) - F(30));
        LFS(31, F_127_EB88);
        { uint32_t ea_ = (R(1) + 24); ctx->f[3].u = ld64(base, ea_); }
        LFS(5, R(31) + 20);
        FS(1, F(0) / F(31));
        LFS(0, F_1_EB78);
        R(4) = gm_u8(R(31) + 270);
        R(3) = gm_u8(R(31) + 271);
        R(0) = gm_u8(R(31) + 272);
        LFS(2, F_0_015625);
        FS(0, F(1) - F(0));
        LFS(4, R(31) + 16);
        FS(3, F(3) - F(30));
        LFS(24, R(31) + 24);
        FS(25, F(25) + F(5));
        gm_set_u8(R(1) + 8, R(4));
        FS(1, F(3) * F(2));
        gm_set_u8(R(1) + 9, R(3));
        FS(23, F(23) + F(0));
        LFS(0, R(31) + 40);
        NV_R(29, gm_u8(R(31) + 28));
        FS(26, F(26) + F(1));
        FS(23, F(23) + F(0));
        gm_set_u8(R(1) + 10, R(0));
        NV_R(30, gm_u8(R(31) + 29));
        FS(26, F(26) + F(4));
        LFS(22, F_0_EB7C);
        for (;;) {
            R(0) = gm_u8(R(27) + 0);
            R(3) = R(31);
            gm_set_u32(R(1) + 28, R(0));
            R(4) = R(26);
            { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
            FS(1, F(0) - F(30));
            F(0) = frsp(F(22));
            FS(1, F(1) / F(31));
            FS(0, F(0) + F(1));
            STFS(R(28) + 0, 0);
            BL(0x8028532Cu, hle_fn_80265F60);
            LFS(0, R(28) + 0);
            NV_R(26, R(26) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 3);
            NV_R(27, R(27) + 1);
            FS(0, F(0) + F(1));
            STFS(R(28) + 0, 0);
            NV_R(28, R(28) + 4);
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
            } else {
                break;
            }
        }
        R(3) = gm_u32(R(31) + 276);
        ctx->f[1].u = ctx->f[24].u;
        R(0) = gm_u32(R(31) + 44);
        R(4) = R(29);
        gm_set_u32(R(3) + 180, R(0));
        R(3) = gm_u32(R(31) + 276);
        R(0) = gm_u32(R(31) + 48);
        gm_set_u32(R(3) + 184, R(0));
        R(3) = gm_u32(R(31) + 276);
        STFS(R(3) + 64, 29);
        R(3) = gm_u32(R(31) + 276);
        STFS(R(3) + 68, 28);
        R(3) = gm_u32(R(31) + 276);
        STFS(R(3) + 72, 27);
        R(3) = gm_u32(R(31) + 276);
        STFS(R(3) + 76, 26);
        R(3) = gm_u32(R(31) + 276);
        STFS(R(3) + 80, 25);
        R(3) = gm_u32(R(31) + 276);
        BL(0x8028539Cu, hle_fn_80268900);
        R(3) = gm_u32(R(31) + 276);
        NV_R(26, 0);
        LFS(0, R(1) + 12);
        NV_R(29, 0);
        gm_set_u8(R(3) + 60, R(30));
        LFS(3, R(1) + 16);
        R(3) = gm_u32(R(31) + 276);
        R(0) = gm_u32(R(31) + 32);
        gm_set_u32(R(3) + 88, R(0));
        LFS(2, R(1) + 20);
        R(3) = gm_u32(R(31) + 276);
        LFS(1, R(31) + 36);
        STFS(R(3) + 92, 1);
        R(3) = gm_u32(R(31) + 276);
        STFS(R(3) + 96, 23);
        R(3) = gm_u32(R(31) + 276);
        STFS(R(3) + 100, 0);
        R(3) = gm_u32(R(31) + 276);
        STFS(R(3) + 104, 3);
        R(3) = gm_u32(R(31) + 276);
        STFS(R(3) + 108, 2);
        for (;;) {
            R(3) = R(31);
            R(4) = R(26);
            BL(0x802853FCu, hle_fn_80265FA0);
            R(0) = gm_u32(R(31) + 276);
            NV_R(26, R(26) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
            R(3) = R(0) + R(29);
            NV_R(29, R(29) + 4);
            STFS(R(3) + 112, 1);
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
            } else {
                break;
            }
        }
        NV_R(29, R(31) + 80);
        NV_R(26, 0);
        for (;;) {
            R(0) = gm_u32(R(31) + 216);
            if (CMPS(R(26), R(0)) < 0) {
                GM_LOOP();
                R(3) = gm_u32(R(31) + 276);
                R(4) = R(26);
                R(5) = R(29);
                R(3) = gm_u32(R(3) + 208);
                BL(0x80285438u, hle_fn_802817D0);
                NV_R(29, R(29) + 24);
                NV_R(26, R(26) + 1);
            } else {
                break;
            }
        }
        R(3) = gm_u32(R(31) + 276);
        LFS(0, R(31) + 248);
        STFS(R(3) + 28, 0);
        LFS(0, R(31) + 252);
        STFS(R(3) + 32, 0);
        R(0) = gm_u32(R(31) + 256);
        gm_set_u32(R(3) + 36, R(0));
        R(0) = gm_u8(R(31) + 260);
        gm_set_u8(R(3) + 40, R(0));
        R(0) = gm_u16(R(31) + 261);
        gm_set_u16(R(3) + 41, R(0));
        R(0) = gm_u8(R(31) + 263);
        gm_set_u8(R(3) + 43, R(0));
        BL(0x80285484u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x8028548Cu, OSUnlockMutex_801B2F40);
    } else {
        BL(0x80285180u, hle_fn_8027B5F0);
        R(3) = R(3) + 852;
        BL(0x80285188u, OSUnlockMutex_801B2F40);
    }
    R(11) = R(1) + 64;
    BL(0x802854E4u, __restore_gpr_entry_802DCDBC);
}

/* 0x80285500: calls fn_8027B5F0, OSLockMutex, fn_80268C40, OSUnlockMutex; a 32-byte frame */
static void nsnd_85500(GM_CTX) {
    I2_FN(0x80285500u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80285528u, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80285530u, OSLockMutex_801B2E60);
    if (CMPS(R(30), 2) == 0) {
        R(3) = R(29);
        BL(0x80285540u, hle_fn_80268C40);
    }
    R(0) = 0;
    gm_set_u32(R(31) + 276, R(0));
    BL(0x8028554Cu, hle_fn_8027B5F0);
    R(3) = R(3) + 852;
    BL(0x80285554u, OSUnlockMutex_801B2F40);
}

/* 0x80285580: virtual calls */
static void nsnd_85580(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80285590: a leaf */
static void nsnd_85590(GM_CTX) {

}

/* 0x802855A0: a leaf */
static void nsnd_855a0(GM_CTX) {
    R(3) = gm_u8(R(3) + 206);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80285600: calls fn_80285590 */
static void nsnd_85600(GM_CTX) {
    R(3) = R(3) - 180;
    hle_fn_80285590(ctx, base);
}

/* 0x80285610: calls fn_80284B20 */
static void nsnd_85610(GM_CTX) {
    R(3) = R(3) - 180;
    hle_fn_80284B20(ctx, base);
}

/* 0x80285620: calls fn_80283E80 */
static void nsnd_85620(GM_CTX) {
    R(3) = R(3) - 180;
    hle_fn_80283E80(ctx, base);
}

/* 0x80285630: calls fn_80285580 */
static void nsnd_85630(GM_CTX) {
    R(3) = R(3) - 192;
    hle_fn_80285580(ctx, base);
}

/* 0x80285650: calls fn_80283E80 */
static void nsnd_85650(GM_CTX) {
    R(3) = R(3) - 192;
    hle_fn_80283E80(ctx, base);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void nsnd_selftest(GM_CTX);
GM_HLE_INT (fn_80260800, A(0), 4) { nsnd_60800(GM_PASS); }
GM_HLE_INT (fn_802608D0, A(0), 4) { nsnd_608d0(GM_PASS); }
GM_HLE_INT (fn_80260950, A(0), 25) { nsnd_60950(GM_PASS); }
GM_HLE_INT (fn_80260ED0, A(0), 4) { nsnd_60ed0(GM_PASS); }
GM_HLE_INT (fn_80260F40, A(0), 4) { nsnd_60f40(GM_PASS); }
GM_HLE_INT (fn_80260FA0, A(0), 4) { nsnd_60fa0(GM_PASS); }
GM_HLE_INT (fn_802612F0, A(0), 4) { nsnd_612f0(GM_PASS); }
GM_HLE_INT (fn_80261640, A(0), 4) { nsnd_61640(GM_PASS); }
GM_HLE_INT (fn_80261B20, A(0), 84) { nsnd_61b20(GM_PASS); }
GM_HLE_INT (fn_80261BF0, A(0), 4, 0x8042ACECu, 4, 0x8042ACEDu, 4) { nsnd_61bf0(GM_PASS); }
GM_HLE_INT (fn_80261DF0, A(0), 29) { nsnd_61df0(GM_PASS); }
GM_HLE_INT (fn_80261E70, A(0), 4) { nsnd_61e70(GM_PASS); }
GM_HLE_INT (fn_80261FB0, A(0), 4) { nsnd_61fb0(GM_PASS); }
GM_HLE_INT (fn_802620D0, A(0), 4) { nsnd_620d0(GM_PASS); }
GM_HLE_INT (fn_80262200, A(0), 4) { nsnd_62200(GM_PASS); }
GM_HLE_INT (fn_802622A0, A(0), 4) { nsnd_622a0(GM_PASS); }
GM_HLE_INT (fn_802624A0, A(0), 4) { nsnd_624a0(GM_PASS); }
GM_HLE_INT (fn_80262540, A(0), 4) { nsnd_62540(GM_PASS); }
GM_HLE_INT (fn_802626F0, A(0), 4) { nsnd_626f0(GM_PASS); }
GM_HLE_INT (fn_802627E0, A(0), 8) { nsnd_627e0(GM_PASS); }
GM_HLE_INT (fn_802628A0, A(0), 10) { nsnd_628a0(GM_PASS); }
GM_HLE_INT (fn_802629F0, A(0), 4) { nsnd_629f0(GM_PASS); }
GM_HLE_INT (fn_80262DB0, A(0), 4) { nsnd_62db0(GM_PASS); }
GM_HLE_INT (AxVoice_SetADPCM, A(0), 8) { nsnd_AxVoice_SetADPCM(GM_PASS); }
GM_HLE_INT (fn_80263110, A(0), 8) { nsnd_63110(GM_PASS); }
GM_HLE_INT (fn_802631F0, A(0), 4) { nsnd_631f0(GM_PASS); }
GM_HLE_INT (fn_802638A0, A(0), 8) { nsnd_638a0(GM_PASS); }
GM_HLE_INT (fn_80263A70, A(0), 16) { nsnd_63a70(GM_PASS); }
GM_HLE_INT (fn_80263B90, A(0), 8) { nsnd_63b90(GM_PASS); }
GM_HLE_INT (fn_80263D20, A(0), 4) { nsnd_63d20(GM_PASS); }
GM_HLE_INT (fn_80263F50, A(0), 8) { nsnd_63f50(GM_PASS); }
GM_HLE_INT (fn_80264220, A(0), 12) { nsnd_64220(GM_PASS); }
GM_HLE_INT (fn_80264400, A(0), 8) { nsnd_64400(GM_PASS); }
GM_HLE_INT (fn_80264680, A(0), 8) { nsnd_64680(GM_PASS); }
GM_HLE_INT (fn_80264760, A(0), 8) { nsnd_64760(GM_PASS); }
GM_HLE_INT (fn_80264950, A(0), 4) { nsnd_64950(GM_PASS); }
GM_HLE_INT (fn_80264B70, A(0), 4) { nsnd_64b70(GM_PASS); }
GM_HLE_INT (fn_80264CD0, A(0), 4, 0x8042ACF0u, 4) { nsnd_64cd0(GM_PASS); }
GM_HLE_INT (fn_80264F90, A(0), 4) { nsnd_64f90(GM_PASS); }
GM_HLE_INT (fn_80265060, A(0), 4) { nsnd_65060(GM_PASS); }
GM_HLE_INT (fn_80265100, A(0), 4, 0x8042ACF0u, 4) { nsnd_65100(GM_PASS); }
GM_HLE_INT (fn_80265FB0, A(0), 4) { nsnd_65fb0(GM_PASS); }
GM_HLE_INT (fn_80267300, A(0), 8) { nsnd_67300(GM_PASS); }
GM_HLE_INT (fn_80267310, A(0), 8) { nsnd_67310(GM_PASS); }
GM_HLE_INT (SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi, A(0), 153) { nsnd_nw4r_snd_detail_BasicSound_SetPlayerPriority(GM_PASS); }
GM_HLE_INT (fn_802673F0, A(0), 4) { nsnd_673f0(GM_PASS); }
GM_HLE_INT (SetVolume__Q44nw4r3snd6detail10BasicSoundFfi, A(0), 176) { nsnd_nw4r_snd_detail_BasicSound_SetVolume(GM_PASS); }
GM_HLE_INT (SetPan__Q44nw4r3snd6detail10BasicSoundFf, A(0), 184) { nsnd_nw4r_snd_detail_BasicSound_SetPan(GM_PASS); }
GM_HLE_INT (fn_802675F0, A(0), 154) { nsnd_675f0(GM_PASS); }
GM_HLE_INT (fn_802676C0, A(0), 4) { nsnd_676c0(GM_PASS); }
GM_HLE_INT (fn_802676F4, A(0), 4) { nsnd_676f4(GM_PASS); }
GM_HLE_INT (fn_80267740, A(0), 4) { nsnd_67740(GM_PASS); }
GM_HLE_INT (fn_80267750, A(0), 4) { nsnd_67750(GM_PASS); }
GM_HLE_INT (fn_802677A0, A(0), 4) { nsnd_677a0(GM_PASS); }
GM_HLE_INT (fn_802677E0, A(0), 4) { nsnd_677e0(GM_PASS); }
GM_HLE_INT (fn_80267800, A(0), 4) { nsnd_67800(GM_PASS); }
GM_HLE_INT (fn_80267920, A(0), 4) { nsnd_67920(GM_PASS); }
GM_HLE_INT (fn_802679C0, A(0), 4) { nsnd_679c0(GM_PASS); }
GM_HLE_INT (fn_80267A60, A(0), 4) { nsnd_67a60(GM_PASS); }
GM_HLE_INT (fn_80267B00, A(0), 4) { nsnd_67b00(GM_PASS); }
GM_HLE_INT (fn_80267B40, A(0), 4) { nsnd_67b40(GM_PASS); }
GM_HLE_INT (fn_80267B80, A(0), 4) { nsnd_67b80(GM_PASS); }
GM_HLE_INT (fn_80267BC0, A(0), 4) { nsnd_67bc0(GM_PASS); }
GM_HLE_INT (fn_80267C00, A(0), 4) { nsnd_67c00(GM_PASS); }
GM_HLE_INT (fn_80267CC0, A(0), 4) { nsnd_67cc0(GM_PASS); }
GM_HLE_INT (fn_80267D30, A(0), 32) { nsnd_67d30(GM_PASS); }
GM_HLE_INT (fn_80268790, A(0), 212, 0x8042AD08u, 4) { nsnd_68790(GM_PASS); }
GM_HLE_INT (fn_80268C60, A(0), 4, 0x8042AD10u, 4) { nsnd_68c60(GM_PASS); }
GM_HLE_INT (fn_80268CF0, A(0), 4) { nsnd_68cf0(GM_PASS); }
GM_HLE_INT (fn_80268D90, A(0), 4, 0x8042AD10u, 4) { nsnd_68d90(GM_PASS); }
GM_HLE_INT (fn_80268EC0, A(0), 4, 0x8042AD10u, 4) { nsnd_68ec0(GM_PASS); }
GM_HLE_INT (fn_80269040, A(0), 393) { nsnd_69040(GM_PASS); }
GM_HLE_INT (fn_80269220, A(0), 393) { nsnd_69220(GM_PASS); }
GM_HLE_INT (fn_802693E0, A(0), 4) { nsnd_693e0(GM_PASS); }
GM_HLE_INT (fn_802695D0, A(0), 4) { nsnd_695d0(GM_PASS); }
GM_HLE_INT (fn_802695E0, A(0), 4) { nsnd_695e0(GM_PASS); }
GM_HLE_INT (fn_802695F0, A(0), 4) { nsnd_695f0(GM_PASS); }
GM_HLE_INT (fn_80269600, A(0), 4) { nsnd_69600(GM_PASS); }
GM_HLE_INT (fn_80269B50, A(0), 4) { nsnd_69b50(GM_PASS); }
GM_HLE_INT (fn_80269F00, A(0), 4) { nsnd_69f00(GM_PASS); }
GM_HLE_INT (fn_8026A1B0, A(0), 4) { nsnd_6a1b0(GM_PASS); }
GM_HLE_INT (fn_8026A420, A(0), 4) { nsnd_6a420(GM_PASS); }
GM_HLE_INT (fn_8026A650, A(0), 4) { nsnd_6a650(GM_PASS); }
GM_HLE_INT (fn_8026A660, A(0), 4) { nsnd_6a660(GM_PASS); }
GM_HLE_INT (fn_8026A670, A(0), 44) { nsnd_6a670(GM_PASS); }
GM_HLE_INT (fn_8026A700, A(0), 4) { nsnd_6a700(GM_PASS); }
GM_HLE_INT (fn_8026A730, A(0), 4) { nsnd_6a730(GM_PASS); }
GM_HLE_INT (fn_8026A740, A(0), 4) { nsnd_6a740(GM_PASS); }
GM_HLE_INT (fn_8026A750, A(0), 13) { nsnd_6a750(GM_PASS); }
GM_HLE_INT (fn_8026A810, A(0), 13) { nsnd_6a810(GM_PASS); }
GM_HLE_INT (fn_8026A880, A(0), 204) { nsnd_6a880(GM_PASS); }
GM_HLE_INT (fn_8026AA30, A(0), 4) { nsnd_6aa30(GM_PASS); }
GM_HLE_INT (fn_8026AA90, A(0), 4) { nsnd_6aa90(GM_PASS); }
GM_HLE_INT (fn_8026AB10, A(0), 48) { nsnd_6ab10(GM_PASS); }
GM_HLE_INT (fn_8026ABA0, A(0), 4) { nsnd_6aba0(GM_PASS); }
GM_HLE_INT (fn_8026AC00, A(0), 4) { nsnd_6ac00(GM_PASS); }
GM_HLE_INT (fn_8026AC10, A(0), 4) { nsnd_6ac10(GM_PASS); }
GM_HLE_INT (fn_8026AC20, A(0), 20) { nsnd_6ac20(GM_PASS); }
GM_HLE_INT (fn_8026AD50, A(0), 13) { nsnd_6ad50(GM_PASS); }
GM_HLE_INT (fn_8026ADD0, A(0), 388) { nsnd_6add0(GM_PASS); }
GM_HLE_INT (fn_8026AFD0, A(0), 4) { nsnd_6afd0(GM_PASS); }
GM_HLE_INT (fn_8026B070, A(0), 4) { nsnd_6b070(GM_PASS); }
GM_HLE_INT (fn_8026B0E0, A(0), 4) { nsnd_6b0e0(GM_PASS); }
GM_HLE_INT (fn_8026B5C0, A(0), 4) { nsnd_6b5c0(GM_PASS); }
GM_HLE_INT (fn_8026B640, A(0), 48) { nsnd_6b640(GM_PASS); }
GM_HLE_INT (fn_8026B6D0, A(0), 4) { nsnd_6b6d0(GM_PASS); }
GM_HLE_INT (fn_8026B730, A(0), 4) { nsnd_6b730(GM_PASS); }
GM_HLE_INT (fn_8026B740, A(0), 4) { nsnd_6b740(GM_PASS); }
GM_HLE_INT (fn_8026B750, A(0), 20) { nsnd_6b750(GM_PASS); }
GM_HLE_INT (fn_8026B880, A(0), 13) { nsnd_6b880(GM_PASS); }
GM_HLE_INT (fn_8026B900, A(0), 232) { nsnd_6b900(GM_PASS); }
GM_HLE_INT (fn_8026BB60, A(0), 4) { nsnd_6bb60(GM_PASS); }
GM_HLE_INT (fn_8026BC00, A(0), 4) { nsnd_6bc00(GM_PASS); }
GM_HLE_INT (fn_8026BC70, A(0), 4) { nsnd_6bc70(GM_PASS); }
GM_HLE_INT (fn_8026C270, A(0), 4) { nsnd_6c270(GM_PASS); }
GM_HLE_INT (fn_8026C2F0, A(0), 72) { nsnd_6c2f0(GM_PASS); }
GM_HLE_INT (fn_8026C3C0, A(0), 4) { nsnd_6c3c0(GM_PASS); }
GM_HLE_INT (fn_8026C420, A(0), 4) { nsnd_6c420(GM_PASS); }
GM_HLE_INT (fn_8026C430, A(0), 4) { nsnd_6c430(GM_PASS); }
GM_HLE_INT (fn_8026C440, A(0), 20) { nsnd_6c440(GM_PASS); }
GM_HLE_INT (fn_8026C570, A(0), 13) { nsnd_6c570(GM_PASS); }
GM_HLE_INT (fn_8026C5F0, A(0), 776) { nsnd_6c5f0(GM_PASS); }
GM_HLE_INT (fn_8026C950, A(0), 4) { nsnd_6c950(GM_PASS); }
GM_HLE_INT (fn_8026C9F0, A(0), 4) { nsnd_6c9f0(GM_PASS); }
GM_HLE_INT (fn_8026CA60, A(0), 4) { nsnd_6ca60(GM_PASS); }
GM_HLE_INT (fn_8026CAE0, A(0), 64) { nsnd_6cae0(GM_PASS); }
GM_HLE_INT (fn_8026CBB0, A(0), 4) { nsnd_6cbb0(GM_PASS); }
GM_HLE_INT (fn_8026CBE0, A(0), 4) { nsnd_6cbe0(GM_PASS); }
GM_HLE_INT (fn_8026CBF0, A(0), 4) { nsnd_6cbf0(GM_PASS); }
GM_HLE_INT (fn_8026CC00, A(0), 13) { nsnd_6cc00(GM_PASS); }
GM_HLE_INT (fn_8026CCC0, A(0), 13) { nsnd_6ccc0(GM_PASS); }
GM_HLE_INT (fn_8026CD30, A(0), 296) { nsnd_6cd30(GM_PASS); }
GM_HLE_INT (fn_8026CFD0, A(0), 4) { nsnd_6cfd0(GM_PASS); }
GM_HLE_INT (fn_8026D030, A(0), 4) { nsnd_6d030(GM_PASS); }
GM_HLE_INT (fn_8026D0B0, A(0), 68) { nsnd_6d0b0(GM_PASS); }
GM_HLE_INT (fn_8026D180, A(0), 4) { nsnd_6d180(GM_PASS); }
GM_HLE_INT (fn_8026D1E0, A(0), 4) { nsnd_6d1e0(GM_PASS); }
GM_HLE_INT (fn_8026D1F0, A(0), 4) { nsnd_6d1f0(GM_PASS); }
GM_HLE_INT (fn_8026D200, A(0), 20) { nsnd_6d200(GM_PASS); }
GM_HLE_INT (fn_8026D330, A(0), 13) { nsnd_6d330(GM_PASS); }
GM_HLE_INT (fn_8026D3B0, A(0), 560) { nsnd_6d3b0(GM_PASS); }
GM_HLE_INT (fn_8026D6D0, A(0), 4) { nsnd_6d6d0(GM_PASS); }
GM_HLE_INT (fn_8026D770, A(0), 4) { nsnd_6d770(GM_PASS); }
GM_HLE_INT (fn_8026D7E0, A(0), 4) { nsnd_6d7e0(GM_PASS); }
GM_HLE_INT (fn_8026D860, A(0), 4) { nsnd_6d860(GM_PASS); }
GM_HLE_INT (fn_8026D9B0, A(0), 4) { nsnd_6d9b0(GM_PASS); }
GM_HLE_INT (fn_8026DA40, A(0), 4) { nsnd_6da40(GM_PASS); }
GM_HLE_INT (fn_8026DAA0, A(0), 4) { nsnd_6daa0(GM_PASS); }
GM_HLE_INT (fn_8026DB00, A(0), 4) { nsnd_6db00(GM_PASS); }
GM_HLE_INT (fn_8026DDB0, A(0), 4) { nsnd_6ddb0(GM_PASS); }
GM_HLE_INT (fn_8026DE10, A(0), 268) { nsnd_6de10(GM_PASS); }
GM_HLE_INT (fn_8026DE90, A(0), 268) { nsnd_6de90(GM_PASS); }
GM_HLE_INT (fn_8026DEA0, A(0), 4) { nsnd_6dea0(GM_PASS); }
GM_HLE_INT (fn_8026DF50, A(0), 4) { nsnd_6df50(GM_PASS); }
GM_HLE_INT (fn_8026E000, A(0), 4) { nsnd_6e000(GM_PASS); }
GM_HLE_INT (fn_8026E060, A(0), 4) { nsnd_6e060(GM_PASS); }
GM_HLE_INT (fn_8026E070, A(0), 4) { nsnd_6e070(GM_PASS); }
GM_HLE_INT (fn_8026E080, A(0), 32) { nsnd_6e080(GM_PASS); }
GM_HLE_INT (fn_8026E0A0, A(0), 4) { nsnd_6e0a0(GM_PASS); }
GM_HLE_INT (fn_8026E100, A(0), 32) { nsnd_6e100(GM_PASS); }
GM_HLE_INT (fn_8026E144, A(0), 4) { nsnd_6e144(GM_PASS); }
GM_HLE_INT (fn_8026E150, A(0), 4) { nsnd_6e150(GM_PASS); }
GM_HLE_INT (fn_8026E160, A(0), 4) { nsnd_6e160(GM_PASS); }
GM_HLE_INT (fn_8026E170, A(0), 4) { nsnd_6e170(GM_PASS); }
GM_HLE_INT (fn_8026E180, A(0), 4) { nsnd_6e180(GM_PASS); }
GM_HLE_INT (fn_8026E190, A(0), 4) { nsnd_6e190(GM_PASS); }
GM_HLE_INT (fn_8026E1A0, A(0), 4) { nsnd_6e1a0(GM_PASS); }
GM_HLE_INT (fn_8026E1B0, A(0), 4) { nsnd_6e1b0(GM_PASS); }
GM_HLE_INT (fn_8026E1C0, A(0), 4) { nsnd_6e1c0(GM_PASS); }
GM_HLE_INT (fn_8026E210, A(0), 4) { nsnd_6e210(GM_PASS); }
GM_HLE_INT (fn_8026E220, A(0), 4) { nsnd_6e220(GM_PASS); }
GM_HLE_INT (fn_8026E270, A(0), 4) { nsnd_6e270(GM_PASS); }
GM_HLE_INT (fn_8026E280, A(0), 4) { nsnd_6e280(GM_PASS); }
GM_HLE_INT (fn_8026E290, A(0), 4) { nsnd_6e290(GM_PASS); }
GM_HLE_INT (fn_8026F440, A(0), 4) { nsnd_6f440(GM_PASS); }
GM_HLE_INT (fn_8026F630, A(0), 4) { nsnd_6f630(GM_PASS); }
GM_HLE_INT (fn_8026F650, A(0), 4) { nsnd_6f650(GM_PASS); }
GM_HLE_INT (fn_8026F6E0, A(0), 473) { nsnd_6f6e0(GM_PASS); }
GM_HLE_INT (fn_8026F770, A(0), 473) { nsnd_6f770(GM_PASS); }
GM_HLE_INT (fn_8026F930, A(0), 473) { nsnd_6f930(GM_PASS); }
GM_HLE_INT (fn_8026F980, A(0), 4) { nsnd_6f980(GM_PASS); }
GM_HLE_INT (fn_8026FA40, A(0), 4) { nsnd_6fa40(GM_PASS); }
GM_HLE_INT (fn_8026FB20, A(0), 4) { nsnd_6fb20(GM_PASS); }
GM_HLE_INT (fn_8026FB80, A(0), 4) { nsnd_6fb80(GM_PASS); }
GM_HLE_INT (fn_8026FB90, A(0), 4, 0x8042AD20u, 4, 0x8042AD24u, 4) { nsnd_6fb90(GM_PASS); }
GM_HLE_INT (fn_8026FC50, A(0), 4) { nsnd_6fc50(GM_PASS); }
GM_HLE_INT (fn_8026FD00, A(0), 4) { nsnd_6fd00(GM_PASS); }
GM_HLE_INT (fn_8026FDB0, A(0), 4) { nsnd_6fdb0(GM_PASS); }
GM_HLE_INT (fn_8026FE40, A(0), 4) { nsnd_6fe40(GM_PASS); }
GM_HLE_INT (fn_8026FEC0, A(0), 4) { nsnd_6fec0(GM_PASS); }
GM_HLE_INT (fn_8026FED0, A(0), 4) { nsnd_6fed0(GM_PASS); }
GM_HLE_INT (fn_8026FEE0, A(0), 4) { nsnd_6fee0(GM_PASS); }
GM_HLE_INT (fn_8026FEF0, A(0), 4) { nsnd_6fef0(GM_PASS); }
GM_HLE_INT (fn_8026FF00, A(0), 32) { nsnd_6ff00(GM_PASS); }
GM_HLE_INT (fn_8026FF30, A(0), 24) { nsnd_6ff30(GM_PASS); }
GM_HLE_INT (fn_80270000, A(0), 4) { nsnd_70000(GM_PASS); }
GM_HLE_INT (fn_80270030, A(0), 4) { nsnd_70030(GM_PASS); }
GM_HLE_INT (fn_80270060, A(0), 24) { nsnd_70060(GM_PASS); }
GM_HLE_INT (fn_802700F0, A(0), 4) { nsnd_700f0(GM_PASS); }
GM_HLE_INT (fn_80270100, A(0), 8) { nsnd_70100(GM_PASS); }
GM_HLE_INT (fn_80270110, A(0), 8) { nsnd_70110(GM_PASS); }
GM_HLE_INT (fn_802701A0, A(0), 60) { nsnd_701a0(GM_PASS); }
GM_HLE_INT (fn_80270260, A(0), 60) { nsnd_70260(GM_PASS); }
GM_HLE_INT (fn_80270310, A(0), 4) { nsnd_70310(GM_PASS); }
GM_HLE_INT (fn_80270410, A(0), 4) { nsnd_70410(GM_PASS); }
GM_HLE_INT (fn_80270A10, A(0), 4) { nsnd_70a10(GM_PASS); }
GM_HLE_INT (fn_80270A60, A(0), 4) { nsnd_70a60(GM_PASS); }
GM_HLE_INT (fn_80270B80, A(0), 1) { nsnd_70b80(GM_PASS); }
GM_HLE_INT (fn_80270DA0, A(0), 4) { nsnd_70da0(GM_PASS); }
GM_HLE_INT (fn_80271000, A(0), 4) { nsnd_71000(GM_PASS); }
GM_HLE_INT (fn_802712B0, A(0), 4) { nsnd_712b0(GM_PASS); }
GM_HLE_INT (fn_80271550, A(0), 4) { nsnd_71550(GM_PASS); }
GM_HLE_INT (fn_802715D0, A(0), 206) { nsnd_715d0(GM_PASS); }
GM_HLE_INT (fn_80271640, A(0), 206) { nsnd_71640(GM_PASS); }
GM_HLE_INT (fn_80271790, A(0), 207) { nsnd_71790(GM_PASS); }
GM_HLE_INT (fn_80271820, A(0), 228) { nsnd_71820(GM_PASS); }
GM_HLE_INT (fn_80271910, A(0), 4) { nsnd_71910(GM_PASS); }
GM_HLE_INT (fn_802719D0, A(0), 206) { nsnd_719d0(GM_PASS); }
GM_HLE_INT (fn_80271BB0, A(0), 4) { nsnd_71bb0(GM_PASS); }
GM_HLE_INT (fn_80271D20, A(0), 4) { nsnd_71d20(GM_PASS); }
GM_HLE_INT (fn_80271E30, A(0), 356) { nsnd_71e30(GM_PASS); }
GM_HLE_INT (fn_802720A0, A(0), 356) { nsnd_720a0(GM_PASS); }
GM_HLE_INT (fn_80272380, A(0), 4) { nsnd_72380(GM_PASS); }
GM_HLE_INT (fn_80272390, A(0), 4) { nsnd_72390(GM_PASS); }
GM_HLE_INT (fn_80272440, A(0), 4) { nsnd_72440(GM_PASS); }
GM_HLE_INT (fn_802725D0, A(0), 1204) { nsnd_725d0(GM_PASS); }
GM_HLE_INT (fn_802726D0, A(0), 4) { nsnd_726d0(GM_PASS); }
GM_HLE_INT (fn_80272750, A(0), 656) { nsnd_72750(GM_PASS); }
GM_HLE_INT (fn_802728D0, A(0), 4) { nsnd_728d0(GM_PASS); }
GM_HLE_INT (fn_80272A80, A(0), 4) { nsnd_72a80(GM_PASS); }
GM_HLE_INT (fn_80272A90, A(0), 20) { nsnd_72a90(GM_PASS); }
GM_HLE_INT (fn_80272B90, A(0), 4) { nsnd_72b90(GM_PASS); }
GM_HLE_INT (fn_80272BC0, A(0), 32) { nsnd_72bc0(GM_PASS); }
GM_HLE_INT (fn_80272C00, A(0), 4) { nsnd_72c00(GM_PASS); }
GM_HLE_INT (fn_80272E30, A(0), 204) { nsnd_72e30(GM_PASS); }
GM_HLE_INT (fn_80273100, A(0), 204) { nsnd_73100(GM_PASS); }
GM_HLE_INT (fn_802731D0, A(0), 4) { nsnd_731d0(GM_PASS); }
GM_HLE_INT (fn_802732A0, A(0), 136) { nsnd_732a0(GM_PASS); }
GM_HLE_INT (fn_80273430, A(0), 4) { nsnd_73430(GM_PASS); }
GM_HLE_INT (fn_802734C0, A(0), 4) { nsnd_734c0(GM_PASS); }
GM_HLE_INT (fn_80273560, A(0), 4) { nsnd_73560(GM_PASS); }
GM_HLE_INT (fn_80273AE0, A(0), 204) { nsnd_73ae0(GM_PASS); }
GM_HLE_INT (fn_80273B50, A(0), 4) { nsnd_73b50(GM_PASS); }
GM_HLE_INT (fn_80273C40, A(0), 204) { nsnd_73c40(GM_PASS); }
GM_HLE_INT (fn_80273DD0, A(0), 4) { nsnd_73dd0(GM_PASS); }
GM_HLE_INT (fn_802741E0, A(0), 4) { nsnd_741e0(GM_PASS); }
GM_HLE_INT (fn_80274320, A(0), 4) { nsnd_74320(GM_PASS); }
GM_HLE_INT (fn_80274480, A(0), 4) { nsnd_74480(GM_PASS); }
GM_HLE_INT (fn_80274630, A(0), 4) { nsnd_74630(GM_PASS); }
GM_HLE_INT (fn_802746D0, A(0), 4) { nsnd_746d0(GM_PASS); }
GM_HLE_INT (fn_80274A10, A(0), 4) { nsnd_74a10(GM_PASS); }
GM_HLE_INT (fn_80274B90, A(0), 4) { nsnd_74b90(GM_PASS); }
GM_HLE_INT (fn_80274CE0, A(0), 4) { nsnd_74ce0(GM_PASS); }
GM_HLE_INT (fn_80274EA0, A(0), 4) { nsnd_74ea0(GM_PASS); }
GM_HLE_INT (fn_80274F10, A(0), 4) { nsnd_74f10(GM_PASS); }
GM_HLE_INT (fn_80274FF0, A(0), 4) { nsnd_74ff0(GM_PASS); }
GM_HLE_INT (fn_80275000, A(0), 4) { nsnd_75000(GM_PASS); }
GM_HLE_INT (fn_802751F0, A(0), 4) { nsnd_751f0(GM_PASS); }
GM_HLE_INT (fn_80275240, A(0), 4) { nsnd_75240(GM_PASS); }
GM_HLE_INT (fn_80275280, A(0), 4) { nsnd_75280(GM_PASS); }
GM_HLE_INT (fn_802752C0, A(0), 4) { nsnd_752c0(GM_PASS); }
GM_HLE_INT (fn_80275330, A(0), 4) { nsnd_75330(GM_PASS); }
GM_HLE_INT (fn_80275350, A(0), 4) { nsnd_75350(GM_PASS); }
GM_HLE_INT (fn_802753C0, A(0), 4) { nsnd_753c0(GM_PASS); }
GM_HLE_INT (fn_802753D0, A(0), 4) { nsnd_753d0(GM_PASS); }
GM_HLE_INT (fn_802753E0, A(0), 4) { nsnd_753e0(GM_PASS); }
GM_HLE_INT (GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi, A(0), 4) { nsnd_nw4r_snd_SoundActor_GetPlayingSoundCount(GM_PASS); }
GM_HLE_INT (detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv, A(0), 4) { nsnd_nw4r_snd_SoundActor_detail_SetupSoundWithAmbientInfo(GM_PASS); }
GM_HLE_INT (detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc, A(0), 4) { nsnd_nw4r_snd_SoundActor_detail_ConvertLabelStringToSoundId(GM_PASS); }
GM_HLE_INT (fn_80275630, A(0), 4) { nsnd_75630(GM_PASS); }
GM_HLE_INT (fn_80275670, A(0), 4) { nsnd_75670(GM_PASS); }
GM_HLE_INT (fn_802756E0, A(0), 10) { nsnd_756e0(GM_PASS); }
GM_HLE_INT (fn_80275730, A(0), 4) { nsnd_75730(GM_PASS); }
GM_HLE_INT (fn_80275750, A(0), 4) { nsnd_75750(GM_PASS); }
GM_HLE_INT (ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo, A(0), 4) { nsnd_selftest(GM_PASS); nsnd_nw4r_snd_SoundArchive_ReadSoundInfo(GM_PASS); }
GM_HLE_INT (fn_80275EE0, A(0), 4) { nsnd_75ee0(GM_PASS); }
GM_HLE_INT (fn_80275FD0, A(0), 4) { nsnd_75fd0(GM_PASS); }
GM_HLE_INT (fn_80276210, A(0), 4) { nsnd_76210(GM_PASS); }
GM_HLE_INT (fn_802764F0, A(0), 4) { nsnd_764f0(GM_PASS); }
GM_HLE_INT (fn_802770D0, A(0), 4) { nsnd_770d0(GM_PASS); }
GM_HLE_INT (fn_802777D0, A(0), 4) { nsnd_777d0(GM_PASS); }
GM_HLE_INT (fn_80277810, A(0), 4) { nsnd_77810(GM_PASS); }
GM_HLE_INT (fn_802779D0, A(0), 16) { nsnd_779d0(GM_PASS); }
GM_HLE_INT (fn_80277BC0, A(0), 4) { nsnd_77bc0(GM_PASS); }
GM_HLE_INT (fn_80277E90, A(0), 4) { nsnd_77e90(GM_PASS); }
GM_HLE_INT (fn_802781C0, A(0), 4) { nsnd_781c0(GM_PASS); }
GM_HLE_INT (fn_802783C0, A(0), 4) { nsnd_783c0(GM_PASS); }
GM_HLE_INT (fn_80278AD0, A(0), 4) { nsnd_78ad0(GM_PASS); }
GM_HLE_INT (fn_80279CE0, A(0), 4) { nsnd_79ce0(GM_PASS); }
GM_HLE_INT (fn_80279DA0, A(0), 4) { nsnd_79da0(GM_PASS); }
GM_HLE_INT (fn_80279E50, A(0), 4) { nsnd_79e50(GM_PASS); }
GM_HLE_INT (fn_8027A130, A(0), 4) { nsnd_7a130(GM_PASS); }
GM_HLE_INT (fn_8027A140, A(0), 4) { nsnd_7a140(GM_PASS); }
GM_HLE_INT (fn_8027A150, A(0), 4) { nsnd_7a150(GM_PASS); }
GM_HLE_INT (DetachSound__Q34nw4r3snd11SoundHandleFv, A(0), 4) { nsnd_nw4r_snd_SoundHandle_DetachSound(GM_PASS); }
GM_HLE_INT (fn_8027A2A0, A(0), 4) { nsnd_7a2a0(GM_PASS); }
GM_HLE_INT (fn_8027A320, A(0), 4) { nsnd_7a320(GM_PASS); }
GM_HLE_INT (fn_8027A330, A(0), 4) { nsnd_7a330(GM_PASS); }
GM_HLE_INT (fn_8027A3A0, A(0), 4) { nsnd_7a3a0(GM_PASS); }
GM_HLE_INT (fn_8027A410, A(0), 4) { nsnd_7a410(GM_PASS); }
GM_HLE_INT (fn_8027A470, A(0), 4) { nsnd_7a470(GM_PASS); }
GM_HLE_INT (fn_8027A4F0, A(0), 4) { nsnd_7a4f0(GM_PASS); }
GM_HLE_INT (fn_8027A610, A(0), 4) { nsnd_7a610(GM_PASS); }
GM_HLE_INT (fn_8027A670, A(0), 4) { nsnd_7a670(GM_PASS); }
GM_HLE_INT (fn_8027A750, A(0), 4) { nsnd_7a750(GM_PASS); }
GM_HLE_INT (fn_8027A7D0, A(0), 4) { nsnd_7a7d0(GM_PASS); }
GM_HLE_INT (fn_8027A850, A(0), 4) { nsnd_7a850(GM_PASS); }
GM_HLE_INT (fn_8027A900, A(0), 4) { nsnd_7a900(GM_PASS); }
GM_HLE_INT (fn_8027AA00, A(0), 4, 0x8042AD38u, 4) { nsnd_7aa00(GM_PASS); }
GM_HLE_INT (fn_8027AB90, A(0), 4) { nsnd_7ab90(GM_PASS); }
GM_HLE_INT (fn_8027ABB0, A(0), 4) { nsnd_7abb0(GM_PASS); }
GM_HLE_INT (fn_8027AD90, A(0), 4) { nsnd_7ad90(GM_PASS); }
GM_HLE_INT (fn_8027AE20, A(0), 40) { nsnd_7ae20(GM_PASS); }
GM_HLE_INT (fn_8027AEB0, A(0), 44) { nsnd_7aeb0(GM_PASS); }
GM_HLE_INT (fn_8027AEC0, A(0), 4) { nsnd_7aec0(GM_PASS); }
GM_HLE_INT (fn_8027AFA0, A(0), 4) { nsnd_7afa0(GM_PASS); }
GM_HLE_INT (fn_8027B010, A(0), 4) { nsnd_7b010(GM_PASS); }
GM_HLE_INT (fn_8027B0C0, A(0), 4) { nsnd_7b0c0(GM_PASS); }
GM_HLE_INT (detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, A(1), 4) { nsnd_StartSound(GM_PASS); }
GM_HLE_INT (detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo, A(1), 4) { nsnd_HoldSound(GM_PASS); }
GM_HLE_INT (fn_8027B2E0, A(0), 4) { nsnd_7b2e0(GM_PASS); }
GM_HLE_INT (fn_8027B520, A(0), 4) { nsnd_7b520(GM_PASS); }
GM_HLE_INT (fn_8027B6B0, A(0), 4) { nsnd_7b6b0(GM_PASS); }
GM_HLE_INT (fn_8027B720, A(0), 4, 0x8042AD48u, 4) { nsnd_7b720(GM_PASS); }
GM_HLE_INT (fn_8027B850, A(0), 4, 0x8042AD48u, 4) { nsnd_7b850(GM_PASS); }
GM_HLE_INT (fn_8027B960, A(0), 4) { nsnd_7b960(GM_PASS); }
GM_HLE_INT (fn_8027BA20, A(0), 4) { nsnd_7ba20(GM_PASS); }
GM_HLE_INT (fn_8027BA90, A(0), 4) { nsnd_7ba90(GM_PASS); }
GM_HLE_INT (fn_8027BAF0, A(0), 4) { nsnd_7baf0(GM_PASS); }
GM_HLE_INT (fn_8027BBF0, A(0), 4) { nsnd_7bbf0(GM_PASS); }
GM_HLE_INT (fn_8027BC70, A(0), 16) { nsnd_7bc70(GM_PASS); }
GM_HLE_INT (fn_8027BCC0, A(0), 20) { nsnd_7bcc0(GM_PASS); }
GM_HLE_INT (fn_8027BDB0, A(0), 20) { nsnd_7bdb0(GM_PASS); }
GM_HLE_INT (fn_8027C3E0, A(0), 4) { nsnd_7c3e0(GM_PASS); }
GM_HLE_INT (fn_8027C8B0, A(0), 4) { nsnd_7c8b0(GM_PASS); }
GM_HLE_INT (fn_8027C970, A(0), 2056) { nsnd_7c970(GM_PASS); }
GM_HLE_INT (fn_8027CA70, A(0), 4) { nsnd_7ca70(GM_PASS); }
GM_HLE_INT (fn_8027CC90, A(0), 2056) { nsnd_7cc90(GM_PASS); }
GM_HLE_INT (fn_8027CD20, A(0), 2060) { nsnd_7cd20(GM_PASS); }
GM_HLE_INT (fn_8027CE00, A(0), 4) { nsnd_7ce00(GM_PASS); }
GM_HLE_INT (fn_8027D160, A(0), 4) { nsnd_7d160(GM_PASS); }
GM_HLE_INT (fn_8027D330, A(0), 266) { nsnd_7d330(GM_PASS); }
GM_HLE_INT (fn_8027D3A0, A(0), 4) { nsnd_7d3a0(GM_PASS); }
GM_HLE_INT (fn_8027D440, A(0), 4) { nsnd_7d440(GM_PASS); }
GM_HLE_INT (fn_8027DBD0, A(0), 4) { nsnd_7dbd0(GM_PASS); }
GM_HLE_INT (fn_8027DDD0, A(0), 4) { nsnd_7ddd0(GM_PASS); }
GM_HLE_INT (fn_8027E080, A(0), 4) { nsnd_7e080(GM_PASS); }
GM_HLE_INT (fn_8027E590, A(0), 4) { nsnd_7e590(GM_PASS); }
GM_HLE_INT (fn_8027E6A0, A(0), 4) { nsnd_7e6a0(GM_PASS); }
GM_HLE_INT (fn_8027E8A0, A(0), 4) { nsnd_7e8a0(GM_PASS); }
GM_HLE_INT (fn_8027EA00, A(0), 4) { nsnd_7ea00(GM_PASS); }
GM_HLE_INT (fn_8027EAF0, A(0), 4) { nsnd_7eaf0(GM_PASS); }
GM_HLE_INT (fn_8027ED20, A(0), 4) { nsnd_7ed20(GM_PASS); }
GM_HLE_INT (fn_8027EEF0, A(0), 4) { nsnd_7eef0(GM_PASS); }
GM_HLE_INT (fn_8027EF90, A(0), 4) { nsnd_7ef90(GM_PASS); }
GM_HLE_INT (fn_8027F090, A(0), 4) { nsnd_7f090(GM_PASS); }
GM_HLE_INT (fn_8027F0A0, A(0), 4) { nsnd_7f0a0(GM_PASS); }
GM_HLE_INT (fn_8027F1A0, A(0), 4) { nsnd_7f1a0(GM_PASS); }
GM_HLE_INT (fn_8027F270, A(0), 4) { nsnd_7f270(GM_PASS); }
GM_HLE_INT (fn_8027F300, A(0), 4) { nsnd_7f300(GM_PASS); }
GM_HLE_INT (fn_8027F3D0, A(0), 4) { nsnd_7f3d0(GM_PASS); }
GM_HLE_INT (fn_8027F410, A(0), 4) { nsnd_7f410(GM_PASS); }
GM_HLE_INT (fn_8027F440, A(0), 4) { nsnd_7f440(GM_PASS); }
GM_HLE_INT (StrmSound_SetTrackVolume, A(0), 4) { nsnd_StrmSound_SetTrackVolume(GM_PASS); }
GM_HLE_INT (fn_8027F9E0, A(0), 4) { nsnd_7f9e0(GM_PASS); }
GM_HLE_INT (fn_8027FAE0, A(0), 4) { nsnd_7fae0(GM_PASS); }
GM_HLE_INT (fn_8027FBF0, A(0), 4) { nsnd_7fbf0(GM_PASS); }
GM_HLE_INT (fn_8027FC10, A(0), 4) { nsnd_7fc10(GM_PASS); }
GM_HLE_INT (fn_8027FE70, A(0), 4) { nsnd_7fe70(GM_PASS); }
GM_HLE_INT (fn_8027FEE0, A(0), 4) { nsnd_7fee0(GM_PASS); }
GM_HLE_INT (fn_8027FF60, A(0), 4) { nsnd_7ff60(GM_PASS); }
GM_HLE_INT (fn_8027FFE0, A(0), 4) { nsnd_7ffe0(GM_PASS); }
GM_HLE_INT (fn_80280140, A(0), 4) { nsnd_80140(GM_PASS); }
GM_HLE_INT (fn_802802D0, A(0), 4) { nsnd_802d0(GM_PASS); }
GM_HLE_INT (fn_802803D0, A(0), 41) { nsnd_803d0(GM_PASS); }
GM_HLE_INT (fn_80280440, A(0), 41) { nsnd_80440(GM_PASS); }
GM_HLE_INT (fn_802804B0, A(0), 798) { nsnd_804b0(GM_PASS); }
GM_HLE_INT (fn_80280530, A(0), 798) { nsnd_80530(GM_PASS); }
GM_HLE_INT (fn_80280730, A(0), 4) { nsnd_80730(GM_PASS); }
GM_HLE_INT (fn_80280BA0, A(0), 4) { nsnd_80ba0(GM_PASS); }
GM_HLE_INT (fn_80280E60, A(0), 4) { nsnd_80e60(GM_PASS); }
GM_HLE_INT (fn_802810A0, A(0), 4) { nsnd_810a0(GM_PASS); }
GM_HLE_INT (fn_80281EF0, A(0), 4) { nsnd_81ef0(GM_PASS); }
GM_HLE_INT (fn_80282040, A(0), 4) { nsnd_82040(GM_PASS); }
GM_HLE_INT (fn_80282D90, A(0), 4) { nsnd_82d90(GM_PASS); }
GM_HLE_INT (fn_80282EE0, A(0), 4) { nsnd_82ee0(GM_PASS); }
GM_HLE_INT (fn_80282F70, A(0), 4) { nsnd_82f70(GM_PASS); }
GM_HLE_INT (fn_802830A0, A(0), 4) { nsnd_830a0(GM_PASS); }
GM_HLE_INT (fn_80283260, A(0), 4) { nsnd_83260(GM_PASS); }
GM_HLE_INT (fn_80283300, A(0), 4) { nsnd_83300(GM_PASS); }
GM_HLE_INT (fn_802833B0, A(0), 4) { nsnd_833b0(GM_PASS); }
GM_HLE_INT (fn_80283420, A(0), 4) { nsnd_83420(GM_PASS); }
GM_HLE_INT (fn_80283530, A(0), 4) { nsnd_83530(GM_PASS); }
GM_HLE_INT (fn_802839D0, A(0), 4) { nsnd_839d0(GM_PASS); }
GM_HLE_INT (fn_80283BC0, A(0), 4) { nsnd_83bc0(GM_PASS); }
GM_HLE_INT (fn_80283E80, A(0), 4) { nsnd_83e80(GM_PASS); }
GM_HLE_INT (fn_80283F60, A(0), 4) { nsnd_83f60(GM_PASS); }
GM_HLE_INT (fn_80284060, A(0), 4) { nsnd_84060(GM_PASS); }
GM_HLE_INT (fn_80284170, A(0), 4) { nsnd_84170(GM_PASS); }
GM_HLE_INT (fn_80284190, A(0), 4) { nsnd_84190(GM_PASS); }
GM_HLE_INT (fn_802841B0, A(0), 4) { nsnd_841b0(GM_PASS); }
GM_HLE_INT (fn_802841D0, A(0), 4) { nsnd_841d0(GM_PASS); }
GM_HLE_INT (fn_80284700, A(0), 4) { nsnd_84700(GM_PASS); }
GM_HLE_INT (fn_802848A0, A(0), 206) { nsnd_848a0(GM_PASS); }
GM_HLE_INT (fn_80284910, A(0), 280) { nsnd_84910(GM_PASS); }
GM_HLE_INT (fn_80284A40, A(0), 207) { nsnd_84a40(GM_PASS); }
GM_HLE_INT (fn_80284B20, A(0), 280) { nsnd_84b20(GM_PASS); }
GM_HLE_INT (fn_80284C80, A(0), 280) { nsnd_84c80(GM_PASS); }
GM_HLE_INT (fn_80284F30, A(0), 280) { nsnd_84f30(GM_PASS); }
GM_HLE_INT (fn_802850F0, A(0), 4) { nsnd_850f0(GM_PASS); }
GM_HLE_INT (fn_80285500, A(0), 4) { nsnd_85500(GM_PASS); }
GM_HLE_INT (fn_80285580, A(0), 4) { nsnd_85580(GM_PASS); }
GM_HLE_INT (fn_80285590, A(0), 4) { nsnd_85590(GM_PASS); }
GM_HLE_INT (fn_802855A0, A(0), 4) { nsnd_855a0(GM_PASS); }
GM_HLE_INT (fn_80285600, A(0), 4) { nsnd_85600(GM_PASS); }
GM_HLE_INT (fn_80285610, A(0), 4) { nsnd_85610(GM_PASS); }
GM_HLE_INT (fn_80285620, A(0), 4) { nsnd_85620(GM_PASS); }
GM_HLE_INT (fn_80285630, A(0), 4) { nsnd_85630(GM_PASS); }
GM_HLE_INT (fn_80285650, A(0), 4) { nsnd_85650(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=nw4rsnd)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses stored, no
   float arguments) over a scratch object whose words are small numbers or pointers into the scratch
   (the low 128 KB, where a small number used as a pointer lands, compared and put back too); run once,
   from nw4r::snd::SoundArchive::ReadSoundInfo. */
#define NSND_SCRATCH          0x80380000u
#define NSND_SCRATCH_LEN      0x2000
#define NSND_S_PTR            (NSND_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define NSND_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define NSND_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define NSND_LOWMEM_LEN       0x20000
static const gm_test_t nsnd_tests[] = {
    GM_TEST(fn_80267300, 0, "!ii"), GM_TEST(fn_80267310, 0, "!i"), GM_TEST(fn_802673F0, 0, "!"),
    GM_TEST(fn_802676F4, 0, "!"), GM_TEST(fn_802677E0, 0, "!"), GM_TEST(fn_802693E0, 0, "!"),
    GM_TEST(fn_802695D0, 0, ""), GM_TEST(fn_802695E0, 0, "!"), GM_TEST(fn_802695F0, 0, "!"),
    GM_TEST(fn_8026A650, 0, ""), GM_TEST(fn_8026A660, 0, "!"), GM_TEST(fn_8026E000, 0, "iiii"),
    GM_TEST(fn_8026E060, 0, "!"), GM_TEST(fn_8026E070, 0, "!"), GM_TEST(fn_8026E080, 0, "!i"),
    GM_TEST(fn_8026E100, 0, "ii"), GM_TEST(fn_8026E144, 0, "!"), GM_TEST(fn_8026E150, 0, ""),
    GM_TEST(fn_8026E160, 0, ""), GM_TEST(fn_8026E170, 0, "!"), GM_TEST(fn_8026E180, 0, "!"),
    GM_TEST(fn_8026E190, 0, "!"), GM_TEST(fn_8026E1A0, 0, "!"), GM_TEST(fn_8026E1B0, 0, "!"),
    GM_TEST(fn_8026E220, 0, "!"), GM_TEST(fn_8026F440, 0, "!iii"), GM_TEST(fn_8026FB80, 0, "!"),
    GM_TEST(fn_8026FEC0, 0, ""), GM_TEST(fn_8026FED0, 0, ""), GM_TEST(fn_8026FEE0, 0, "!"),
    GM_TEST(fn_8026FEF0, 0, "!"), GM_TEST(fn_8026FF00, 0, "!i"), GM_TEST(fn_80270000, 0, "!iii"),
    GM_TEST(fn_80270030, 0, "i"), GM_TEST(fn_802700F0, 0, ""), GM_TEST(fn_80270100, 0, "!ii"),
    GM_TEST(fn_80270110, 0, "!i"), GM_TEST(fn_80270310, 0, ""), GM_TEST(fn_80272C00, 0, "!i"),
    GM_TEST(fn_80274FF0, 0, "!"), GM_TEST(GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi, 0, "i"),
    GM_TEST(fn_802756E0, 0, "!i"), GM_TEST(DetachSound__Q34nw4r3snd11SoundHandleFv, 0, ""),
    GM_TEST(fn_8027AEB0, 0, "!ii"), GM_TEST(fn_8027F090, 0, "!"), GM_TEST(fn_8027FC10, 0, "!i"),
    GM_TEST(fn_80282EE0, 0, "!"), GM_TEST(fn_802839D0, 0, "iiiii"), GM_TEST(fn_80283BC0, 0, "!ii"),
    GM_TEST(fn_80284190, 0, "!i"), GM_TEST(fn_802841B0, 0, "!"), GM_TEST(fn_802841D0, 0, ""),
    GM_TEST(fn_80285590, 0, "!"), GM_TEST(fn_802855A0, 0, ""),
};
static void nsnd_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < NSND_SCRATCH_LEN; a += 4)
        gm_set_u32(NSND_SCRATCH + a, gm_rand() % 2 ? NSND_SCRATCH + (gm_rand() % NSND_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t nsnd_arg(char k) {
    if (k == 'P') return NSND_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void nsnd_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("nw4rsnd")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { NSND_S_PTR, NSND_SCRATCH_LEN - 0x1000, NSND_SCRATCH, 0x1000, NSND_LOWMEM, NSND_LOWMEM_LEN };
    const gm_selftest_t t = { "nw4rsnd", nsnd_tests, (int)(sizeof nsnd_tests / sizeof *nsnd_tests), 300, r, 3, nsnd_randomize, nsnd_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
