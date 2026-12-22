/* gm_msl.c - the C library and the compiler's runtime, the functions of them that run under the port (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 7): .init (the program entry __start and the start-up before the runtime:
 * the registers, the init data, the hardware, memset) and Metrowerks' MSL - the CodeWarrior runtime (va_arg,
 * arrays of objects, pointers to member functions, the double-to-unsigned conversion,
 * 64-bit division, the exception tables), MSL C (memchr, printf's formatter and sprintf / snprintf, the string
 * functions, strtol's scanner and atoi, the wide strings) and libm (fdlibm: acos, fmod, pow, the argument
 * reduction, tan's kernel, atan, ceil, floor, ldexp, modf): 0x80004000-0x80006780 and 0x802DC69C-0x802E890C.
 *
 * Already native elsewhere and not repeated here: memcpy and __ieee754_sqrt (rt_sdk_lib.c), strcmp, strncmp,
 * memcmp, sin / cos / tan and their kernels, fmod, __shl2i (instance 1). They are called through their entries
 * as the original does. __register_global_object stays recompiled: the REL modules have functions of the
 * same name (their own copies), and hle_funcs.txt names a function by its name.
 *
 * Left recompiled on purpose: the __save_gpr / __restore_gpr / __save_fpr / __restore_fpr entries. The recompiler
 * makes every entry point of these multi-entry helpers a function of its own ("<name>_entry_<address>": they share
 * one name), and the prologue replay (tools/gm_prologues.py) and the natives' frames (GM_FN) recognise the
 * recompiled code's calls to them by those names; the natives never call them.
 * What is not here: the rest of MSL that no input reaches (the file stubs, wide-character conversion, the rest
 * of stdlib, float2str / round_decimal / double2hex - the game prints no floating-point number -, the other fdlibm
 * functions) stays recompiled; from 0x802E890C on it is the debugger's communication layer (gdev_cc_*, MetroTRK's).
 *
 * Names: the symbol map's (config/symbols.txt) where it has them (init_ / cw_ / msl_ / m_ by library); the rest
 * by what they do, marked "(by use)", with what calls them. Globals are D_<address> with their section.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (if / else,
 * for (;;) loops with GM_LOOP() on every edge the PowerPC code branches back on, switch over the jump tables -
 * a case that leaves the enclosing loop sets a flag and the loop breaks after the switch -, no gotos), checked
 * against the PowerPC control flow (the same statements, conditions, polls and returns in the same order on
 * every path). libm keeps the PowerPC code's floating-point operations one for one, in its order (bit-exact; the
 * build has -ffp-contract=off). Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (library code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */

/* ---- addresses: the symbol map's names (config/symbols.txt) where it has them, the rest D_<address>
   with its section (by use); doubles D_<value> */
#define D_80000034                       0x80000034u /* (by use) */
#define D_80000044                       0x80000044u /* (by use) */
#define D_800000F4                       0x800000F4u /* (by use) */
#define D_800030E6                       0x800030E6u /* (by use) */
#define D_800030E8                       0x800030E8u /* (by use) */
#define D_80003110                       0x80003110u /* (by use) */
#define _ROM_COPY_INFO                   0x80006618u /* _rom_copy_info */
#define _BSS_INIT_INFO                   0x8000669Cu /* _bss_init_info */
#define D_8000675C                       0x8000675Cu /* (init, by use) */
#define FN___STRINGWRITE                 0x802E14F4u /* __StringWrite (a function pointer) */
#define FN_802E18B0                      0x802E18B0u /* hle_fn_802E18B0 (a function pointer) */
#define FN_INITMETROTRK                  0x802E9300u /* InitMetroTRK (a function pointer) */
#define D_802FD338                       0x802FD338u /* (rodata, by use) */
#define D_802FD338_8                     0x802FD340u /* D_802FD338 + 0x8 */
#define D_802FD338_10                    0x802FD348u /* D_802FD338 + 0x10 */
#define D_802FD9C0                       0x802FD9C0u /* (rodata, by use) */
#define D_802FD9C0_24                    0x802FD9E4u /* D_802FD9C0 + 0x24 */
#define D_802FDFF0                       0x802FDFF0u /* (rodata, by use) */
#define D_802FE000                       0x802FE000u /* (rodata, by use) */
#define D_802FE000_10                    0x802FE010u /* D_802FE000 + 0x10 */
#define D_802FE000_20                    0x802FE020u /* D_802FE000 + 0x20 */
#define D_802FE030                       0x802FE030u /* (rodata, by use) */
#define D_802FE138                       0x802FE138u /* (rodata, by use) */
#define D_802FE208                       0x802FE208u /* (rodata, by use) */
#define D_802FE270                       0x802FE270u /* (rodata, by use) */
#define D_802FE270_20                    0x802FE290u /* D_802FE270 + 0x20 */
#define D_802FE270_40                    0x802FE2B0u /* D_802FE270 + 0x40 */
#define D_80350E30                       0x80350E30u /* (data, by use) */
#define D_80350E30_38                    0x80350E68u /* D_80350E30 + 0x38 */
#define JUMPTABLE_80350E78               0x80350E78u /* a jump table */
#define D_80350F58                       0x80350F58u /* (data, by use) */
#define FRAGMENTINFO                     0x80424CF8u /* fragmentinfo */
#define FRAGMENTID                       0x80429BA8u /* fragmentID */
#define D_80429BB0                       0x80429BB0u /* (sdata, by use) */
#define D_80429BB8                       0x80429BB8u /* (sdata, by use) */
#define DEBUG_BBA                        0x8042A738u /* Debug_BBA */
#define __GLOBAL_DESTRUCTOR_CHAIN        0x8042AFD8u /* __global_destructor_chain */
#define D_8042AFE8                       0x8042AFE8u /* (sbss, by use) */
#define D_0                              0x8042F6B0u /* 0 (double) */
#define D_3_14159                        0x8042F6B8u /* 3.1415926535897931 (double) */
#define D_1_5708                         0x8042F6C0u /* 1.5707963267948966 (double) */
#define D_0_166667                       0x8042F6C8u /* 0.16666666666666666 (double) */
#define D_M0_325566                      0x8042F6D0u /* -0.32556581862240092 (double) */
#define D_0_201213                       0x8042F6D8u /* 0.20121253213486293 (double) */
#define D_M0_0400555                     0x8042F6E0u /* -0.040055534500679411 (double) */
#define D_0_000791535                    0x8042F6E8u /* 0.00079153499428981453 (double) */
#define D_3_47933eM05                    0x8042F6F0u /* 3.4793310759602117e-05 (double) */
#define D_1                              0x8042F6F8u /* 1 (double) */
#define D_M2_40339                       0x8042F700u /* -2.4033949117344142 (double) */
#define D_2_02095                        0x8042F708u /* 2.0209457602335057 (double) */
#define D_M0_688284                      0x8042F710u /* -0.68828397160545329 (double) */
#define D_0_0770382                      0x8042F718u /* 0.077038150555901935 (double) */
#define D_6_12323eM17                    0x8042F720u /* 6.123233995736766e-17 (double) */
#define D_0_5                            0x8042F728u /* 0.5 (double) */
#define D_2                              0x8042F730u /* 2 (double) */
#define D_1_F8C8                         0x8042F8C8u /* 1 (double) */
#define D_0_F8D0                         0x8042F8D0u /* 0 (double) */
#define D_INF                            0x8042F8D8u /* inf (double) */
#define D_0_5_F8E0                       0x8042F8E0u /* 0.5 (double) */
#define D_0_333333_F8E8                  0x8042F8E8u /* 0.33333333333333331 (double) */
#define D_0_25                           0x8042F8F0u /* 0.25 (double) */
#define D_1_4427                         0x8042F8F8u /* 1.4426950216293335 (double) */
#define D_1_92596eM08                    0x8042F900u /* 1.9259629911266175e-08 (double) */
#define D_1_4427_F908                    0x8042F908u /* 1.4426950408889634 (double) */
#define D_9_0072e15                      0x8042F910u /* 9007199254740992 (double) */
#define D_0_6                            0x8042F918u /* 0.59999999999999465 (double) */
#define D_0_428571                       0x8042F920u /* 0.42857142857855018 (double) */
#define D_0_333333                       0x8042F928u /* 0.33333332981837743 (double) */
#define D_0_272728                       0x8042F930u /* 0.27272812380853401 (double) */
#define D_0_230661                       0x8042F938u /* 0.23066074577556175 (double) */
#define D_0_206975                       0x8042F940u /* 0.20697501780033842 (double) */
#define D_3                              0x8042F948u /* 3 (double) */
#define D_0_961797_F950                  0x8042F950u /* 0.96179670095443726 (double) */
#define D_M7_02846eM09                   0x8042F958u /* -7.0284616509527583e-09 (double) */
#define D_0_961797                       0x8042F960u /* 0.96179669392597555 (double) */
#define D_M1                             0x8042F968u /* -1 (double) */
#define D_1e300                          0x8042F970u /* 1.0000000000000001e+300 (double) */
#define D_8_00857eM17                    0x8042F978u /* 8.0085662595372941e-17 (double) */
#define D_1eM300                         0x8042F980u /* 1e-300 (double) */
#define D_0_693147_F988                  0x8042F988u /* 0.69314718246459961 (double) */
#define D_0_693147                       0x8042F990u /* 0.69314718055994529 (double) */
#define D_M1_90465eM09                   0x8042F998u /* -1.904654299957768e-09 (double) */
#define D_0_166667_F9A0                  0x8042F9A0u /* 0.16666666666666602 (double) */
#define D_M0_00277778                    0x8042F9A8u /* -0.0027777777777015593 (double) */
#define D_6_61376eM05                    0x8042F9B0u /* 6.6137563214379344e-05 (double) */
#define D_M1_65339eM06                   0x8042F9B8u /* -1.6533902205465252e-06 (double) */
#define D_4_13814eM08                    0x8042F9C0u /* 4.1381367970572385e-08 (double) */
#define D_2_F9C8                         0x8042F9C8u /* 2 (double) */
#define D_I2F                            0x8042F9D0u /* the int-to-float magic (double 0x4330000080000000) */
#define D_0_F9D8                         0x8042F9D8u /* 0 (double) */
#define D_1_5708_F9E0                    0x8042F9E0u /* 1.5707963267341256 (double) */
#define D_6_0771eM11                     0x8042F9E8u /* 6.0771005065061922e-11 (double) */
#define D_6_0771eM11_F9F0                0x8042F9F0u /* 6.077100506303966e-11 (double) */
#define D_2_02227eM21                    0x8042F9F8u /* 2.0222662487959506e-21 (double) */
#define D_0_5_FA00                       0x8042FA00u /* 0.5 (double) */
#define D_0_63662                        0x8042FA08u /* 0.63661977236758138 (double) */
#define D_2_02227eM21_FA10               0x8042FA10u /* 2.0222662487111665e-21 (double) */
#define D_8_47843eM32                    0x8042FA18u /* 8.4784276603688996e-32 (double) */
#define D_1_67772e07                     0x8042FA20u /* 16777216 (double) */
#define D_I2F_FA28                       0x8042FA28u /* the int-to-float magic (double 0x4330000080000000) */
#define D_1_FAF0                         0x8042FAF0u /* 1 (double) */
#define D_M1_FAF8                        0x8042FAF8u /* -1 (double) */
#define D_0_785398                       0x8042FB00u /* 0.78539816339744828 (double) */
#define D_3_06162eM17                    0x8042FB08u /* 3.061616997868383e-17 (double) */
#define D_0_FB10                         0x8042FB10u /* 0 (double) */
#define D_2_FB18                         0x8042FB18u /* 2 (double) */
#define D_I2F_FB20                       0x8042FB20u /* the int-to-float magic (double 0x4330000080000000) */
#define D_1e300_FB28                     0x8042FB28u /* 1.0000000000000001e+300 (double) */
#define D_1_FB30                         0x8042FB30u /* 1 (double) */
#define D_2_FB38                         0x8042FB38u /* 2 (double) */
#define D_1_5                            0x8042FB40u /* 1.5 (double) */
#define D_M1_FB48                        0x8042FB48u /* -1 (double) */
#define D_1e300_FB50                     0x8042FB50u /* 1.0000000000000001e+300 (double) */
#define D_0_FB58                         0x8042FB58u /* 0 (double) */
#define D_1e300_FB68                     0x8042FB68u /* 1.0000000000000001e+300 (double) */
#define D_0_FB70                         0x8042FB70u /* 0 (double) */
#define D_0_FB80                         0x8042FB80u /* 0 (double) */
#define D_1_80144e16                     0x8042FB88u /* 18014398509481984 (double) */
#define D_1eM300_FB90                    0x8042FB90u /* 1e-300 (double) */
#define D_1e300_FB98                     0x8042FB98u /* 1.0000000000000001e+300 (double) */
#define D_5_55112eM17                    0x8042FBA0u /* 5.5511151231257827e-17 (double) */
#define D_80808080                       0x80808080u /* (sbss2, by use) */
#define START_FRAME                      8   /* __start's frame */


/* ================================================================== .init: the program entry and the start-up before the runtime (0x80004000-0x80006780) */

/* 0x80004040 __get_debug_bba - __get_debug_bba: the Debug_BBA flag (whether the debugger runs over the broadband adapter)
   called by: __start */
static void init_get_debug_bba(GM_CTX) {
    R(3) = gm_u8(DEBUG_BBA);
}

/* 0x80004050 __start - __start: the program entry - registers, hardware, the init data, the boot info (arguments, the debugger), DBInit, OSInit, the user init, main, exit; never returns
   called by: rt_core.c */
static void init_start(GM_CTX) {
    BL(0x80004054u, hle___init_registers);
    BL(0x80004058u, hle___init_hardware);
    R(0) = 0xFFFFFFFFu;
    { gptr sp_ = R(1) - START_FRAME; gm_set_u32(sp_, R(1)); R(1) = sp_; }   /* (its frame, made on the new stack) */
    gm_set_u32(R(1) + 4, R(0));                                            /* (the back chain and LR word: -1, the end of the chain) */
    gm_set_u32(R(1) + 0, R(0));
    BL(0x8000406Cu, hle___init_data);
    R(0) = 0;
    R(6) = D_80000044;
    gm_set_u32(D_80000044, R(0));
    R(6) = D_800000F4;
    R(6) = gm_u32(D_800000F4);
    cr_cmp_u(ctx, 0, R(6), 0x0u);
    int go1 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = D_80000034;
        R(5) = gm_u32(D_80000034);
        cr_cmp_u(ctx, 0, R(5), 0x0u);
        if (!CR_BIT(ctx, 2)) {
            R(7) = D_800030E8;
            R(7) = gm_u32(D_800030E8);
            go1 = 1;
        }
    } else {
        R(7) = gm_u32(R(6) + 12);
        go1 = 1;
    }
    if (go1) {
        R(5) = 0;
        cr_cmp_u(ctx, 0, R(7), 0x2u);
        int go2 = 0;
        if (CR_BIT(ctx, 2)) {
            go2 = 1;
        } else {
            cr_cmp_u(ctx, 0, R(7), 0x3u);
            R(5) = 1;
            if (CR_BIT(ctx, 2)) {
                go2 = 1;
            } else {
                cr_cmp_u(ctx, 0, R(7), 0x4u);
                if (CR_BIT(ctx, 2)) {
                    R(5) = 2;
                    BL(0x800040E0u, __set_debug_bba_80004030);
                }
            }
        }
        if (go2) {
            R(6) = FN_INITMETROTRK;
            ctx->lr = R(6);
            { uint32_t t_ = ctx->lr; ctx->lr = 0x800040F4u; ppc_call_indirect(ctx, base, t_); }
        }
    }
    R(6) = D_800000F4;
    R(5) = gm_u32(D_800000F4);
    cr_cmp_u(ctx, 0, R(5), 0x0u);
    if (CR_BIT(ctx, 2)) {
        NV_R(14, 0);
        NV_R(15, 0);
    } else {
        R(6) = gm_u32(R(5) + 8);
        cr_cmp_u(ctx, 0, R(6), 0x0u);
        if (CR_BIT(ctx, 2)) {
            NV_R(14, 0);
            NV_R(15, 0);
        } else {
            R(6) = R(5) + R(6);
            NV_R(14, gm_u32(R(6) + 0));
            cr_cmp_u(ctx, 0, R(14), 0x0u);
            if (CR_BIT(ctx, 2)) {
                NV_R(14, 0);
                NV_R(15, 0);
            } else {
                NV_R(15, R(6) + 4);
                ctx->ctr = R(14);
                for (;;) {
                    R(6) = R(6) + 4;
                    R(7) = gm_u32(R(6) + 0);
                    R(7) = R(7) + R(5);
                    gm_set_u32(R(6) + 0, R(7));
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
                R(5) = D_80000034;
                R(7) = R(15) & 0xFFFFFFE0u;
                gm_set_u32(D_80000034, R(7));
                R(5) = D_80003110;
                R(7) = R(15) & 0xFFFFFFE0u;
                gm_set_u32(D_80003110, R(7));
            }
        }
    }
    BL(0x80004170u, hle_DBInit);
    BL(0x80004174u, hle_OSInit);
    R(4) = D_800030E6;
    R(3) = gm_u16(D_800030E6);
    R(5) = R(3) & 0x8000u;
    CR0(ctx, R(5));
    if (CR_BIT(ctx, 2)) {
        BL(0x80004198u, __check_pad3_80004000);
    } else {
        R(3) = R(3) & 0x7FFFu;
        CR0(ctx, R(3));
        cr_cmp_u(ctx, 0, R(3), 0x1u);
        if (CR_BIT(ctx, 2)) BL(0x80004198u, __check_pad3_80004000);
    }
    BL(0x8000419Cu, hle___get_debug_bba);
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    if (CR_BIT(ctx, 2)) BL(0x800041A8u, InitMetroTRK_BBA_802E9398);
    BL(0x800041ACu, hle___init_user);
    R(3) = R(14);
    R(4) = R(15);
    BL(0x800041B8u, hle_main);
    hle_exit(ctx, base);
}

/* 0x800041C0 __init_registers - __init_registers: r0 / r3-r31 cleared, the stack pointer and the two small-data bases set
   called by: __start */
static void init_registers(GM_CTX) {
    R(0) = 0;
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    R(9) = 0;
    R(10) = 0;
    R(11) = 0;
    R(12) = 0;
    NV_R(14, 0);
    NV_R(15, 0);
    NV_R(16, 0);
    NV_R(17, 0);
    NV_R(18, 0);
    NV_R(19, 0);
    NV_R(20, 0);
    NV_R(21, 0);
    NV_R(22, 0);
    NV_R(23, 0);
    NV_R(24, 0);
    NV_R(25, 0);
    NV_R(26, 0);
    NV_R(27, 0);
    NV_R(28, 0);
    NV_R(29, 0);
    NV_R(30, 0);
    NV_R(31, 0);
    R(1) = 0x80430000u;
    R(1) = R(1) | 0xFC40u;
    R(2) = 0x80430000u;
    R(2) = R(2) | 0x3080u;
    R(13) = 0x80420000u;
    R(13) = R(13) | 0xF680u;
}

/* 0x80004250 __init_data - __init_data: _rom_copy_info's sections copied where they run (and their cache flushed), _bss_init_info's cleared
   called by: __start */
static void init_data(GM_CTX) {
    I2_FN(0x80004250u);
    NV_R(29, 0x80000000u);
    NV_R(29, _ROM_COPY_INFO);
    for (;;) {
        NV_R(30, gm_u32(R(29) + 8));
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 2)) break;
        R(4) = gm_u32(R(29) + 0);
        NV_R(31, gm_u32(R(29) + 4));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(31), R(4));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(5) = R(30);
                BL(0x8000429Cu, hle_memcpy);
                R(3) = R(31);
                R(4) = R(30);
                BL(0x800042A8u, __flush_cache_80004330);
            }
        }
        NV_R(29, R(29) + 12);
        GM_LOOP();
    }
    NV_R(29, 0x80000000u);
    NV_R(29, _BSS_INIT_INFO);
    for (;;) {
        R(5) = gm_u32(R(29) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (CR_BIT(ctx, 2)) return;
        R(3) = gm_u32(R(29) + 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800042D4u, hle_memset);
        }
        NV_R(29, R(29) + 8);
        GM_LOOP();
    }
}

/* 0x80004300 __init_hardware - __init_hardware: MSR[FP] set, __OSPSInit, __OSFPRInit, __OSCacheInit
   called by: __start */
static void init_hardware(GM_CTX) {
    R(0) = ctx->msr;
    R(0) = R(0) | 0x2000u;
    ctx->msr = R(0);
    NV_R(31, ctx->lr);
    BL(0x80004314u, hle___OSPSInit);
    BL(0x80004318u, hle___OSFPRInit);
    BL(0x8000431Cu, hle___OSCacheInit);
    ctx->lr = R(31);
}

/* 0x80004600 __fill_mem - __fill_mem(dst, value, n): byte stores to a word boundary, then 32-byte blocks, words, bytes
   called by: memset, rt_core.c, rt_sdk_lib.c */
static void init_fill_mem(GM_CTX) {
    cr_cmp_u(ctx, 0, R(5), 0x20u);
    R(7) = R(4) & 0xFFu;
    R(6) = R(3) - 1;
    if (!CR_BIT(ctx, 0)) {
        R(0) = ~(R(6) | R(6));
        R(0) = R(0) & 0x3u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) - R(0);
            for (;;) {
                { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                { uint32_t ea_ = R(6) + 1; st8(base, ea_, R(7)); R(6) = ea_; }
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = rotl32(R(7), 8) & 0xFFFFFF00u;
            R(3) = rotl32(R(7), 24) & 0xFF000000u;
            R(0) = rotl32(R(7), 16) & 0xFFFF0000u;
            R(4) = R(7) |R(4);
            R(0) = R(3) |R(0);
            R(7) = R(4) |R(0);
        }
        R(0) = rotl32(R(5), 27) & 0x7FFFFFFu;
        CR0(ctx, R(0));
        R(3) = R(6) - 3;
        if (!CR_BIT(ctx, 2)) {
            for (;;) {
                gm_set_u32(R(3) + 4, R(7));
                { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(3) + 8, R(7));
                gm_set_u32(R(3) + 12, R(7));
                gm_set_u32(R(3) + 16, R(7));
                gm_set_u32(R(3) + 20, R(7));
                gm_set_u32(R(3) + 24, R(7));
                gm_set_u32(R(3) + 28, R(7));
                { uint32_t ea_ = R(3) + 32; st32(base, ea_, R(7)); R(3) = ea_; }
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
            }
        }
        R(0) = rotl32(R(5), 30) & 0x7u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            for (;;) {
                { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                { uint32_t ea_ = R(3) + 4; st32(base, ea_, R(7)); R(3) = ea_; }
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
            }
        }
        R(6) = R(3) + 3;
        R(5) = R(5) & 0x3u;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        for (;;) {
            { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            { uint32_t ea_ = R(6) + 1; st8(base, ea_, R(7)); R(6) = ea_; }
            if (CR_BIT(ctx, 2)) return;
            GM_LOOP();
        }
    }
}

/* 0x800046B4 memset - memset(dst, value, n): __fill_mem; returns dst
   called by: AllocateMemoryBlock, AreaLanguageFolder__8dGameComFPCcPc, AxVoice_SetADPCM, BTA_DmAddDevice, BTA_EnableBluetooth, BTA_HhAddDev, ... (244 in all) */
static void init_memset(GM_CTX) {
    I2_FN(0x800046B4u);
    NV_R(31, R(3));
    BL(0x800046CCu, hle___fill_mem);
    R(3) = R(31);
}


/* ================================================================== the CodeWarrior runtime: va_arg, the global destructor chain, arrays of objects, pointers to members, conversions, 64-bit division, the exception tables (0x802DC69C-0x802DD3C4) */

/* 0x802DC6B8 __va_arg - __va_arg(list, type): the next argument's address from a va_list (gpr / fpr save area or the overflow area); for type 0 the word itself
   called by: __pformatter, fn_80264950, fn_802E21FC, fn_802E3998, parse_format, preProcess__14TagProcessor_cFPCwPwUlPilP16__va_list_structP8MsgRes_c[hooked], ... (7 in all) */
static void cw_va_arg(GM_CTX) {
    R(7) = gm_u8(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
    R(6) = R(3);
    R(0) = 8;
    R(7) = (uint32_t)(int8_t)R(7);
    R(8) = 4;
    R(9) = 1;
    R(5) = 0;
    R(10) = 0;
    R(11) = 4;
    if (CR_BIT(ctx, 2)) {
        R(7) = gm_u8(R(3) + 1);
        R(6) = R(3) + 1;
        R(8) = 8;
        R(10) = 32;
        R(7) = (uint32_t)(int8_t)R(7);
        R(11) = 8;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if (CR_BIT(ctx, 2)) {
        R(0) = R(7) & 0x1u;
        CR0(ctx, R(0));
        R(8) = 8;
        R(0) = 7;
        if (!CR_BIT(ctx, 2)) R(5) = 1;
        R(9) = 2;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
    if (!CR_BIT(ctx, 0)) {
        R(0) = 8;
        gm_set_u8(R(6) + 0, R(0));
        R(0) = R(8) - 1;
        R(5) = gm_u32(R(3) + 4);
        R(6) = ~(R(0) | R(0));
        R(5) = R(8) + R(5);
        R(0) = R(5) - 1;
        R(5) = R(6) &R(0);
        R(0) = R(5) + R(8);
        gm_set_u32(R(3) + 4, R(0));
    } else {
        R(7) = R(7) + R(5);
        R(0) = gm_u32(R(3) + 8);
        R(5) = (int32_t)R(7) * (int32_t)R(11);
        R(3) = R(0) + R(10);
        R(0) = R(7) + R(9);
        gm_set_u8(R(6) + 0, R(0));
        R(5) = R(5) + R(3);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 2)) R(5) = gm_u32(R(5) + 0);
    R(3) = R(5);
}

/* 0x802DC7E0 __construct_new_array - __construct_new_array(block, ctor, dtor, size, n): the 16-byte header (size, n), then the constructor on each element; returns the first element
   called by: __ct__Q23EGG10FogManagerFUs, __ct__Q23EGG12LightManagerFUlUlUc, the table at 80006720, the table at 80006764, fn_8007E430, fn_800DEFF0, ... (30 in all) */
static void cw_construct_new_array(GM_CTX) {
    I2_FN(0x802DC7E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    { uint32_t ea_ = (uint32_t)(R(1) + 44); for (int i_ = 27; i_ < 32; i_++, ea_ += 4) st32(base, ea_, ctx->r[i_]); }
    NV_R(30, R(3));
    NV_R(27, R(4));
    NV_R(28, R(6));
    NV_R(29, R(7));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        gm_set_u32(R(3) + 0, R(6));
        NV_R(30, R(3) + 16);
        gm_set_u32(R(3) + 4, R(7));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(1) + 8, R(30));
            NV_R(31, R(30));
            gm_set_u32(R(1) + 12, R(6));
            gm_set_u32(R(1) + 16, R(7));
            gm_set_u32(R(1) + 20, R(5));
            gm_set_u32(R(1) + 24, R(0));
            for (;;) {
                R(4) = gm_u32(R(1) + 24);
                cr_cmp_u(ctx, 0, R(4), R(29));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(12) = R(27);
                R(3) = R(31);
                R(4) = 1;
                ctx->ctr = R(12);
                { ctx->lr = 0x802DC850u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u32(R(1) + 24);
                NV_R(31, R(31) + R(28));
                R(0) = R(3) + 1;
                gm_set_u32(R(1) + 24, R(0));
            }
            R(0) = gm_u32(R(1) + 16);
            cr_cmp_u(ctx, 0, R(4), R(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(1) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(1) + 12);
                    R(3) = gm_u32(R(1) + 8);
                    R(0) = (int32_t)R(0) * (int32_t)R(4);
                    NV_R(31, R(3) + R(0));
                    for (;;) {
                        R(0) = gm_u32(R(1) + 24);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(30);
                            { uint32_t ea_ = (uint32_t)(R(1) + 44); for (int i_ = 27; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                            return;
                        }
                        GM_LOOP();
                        R(0) = gm_u32(R(1) + 12);
                        R(4) = 0xFFFFFFFFu;
                        R(12) = gm_u32(R(1) + 20);
                        NV_R(31, R(31) - R(0));
                        R(3) = R(31);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802DC8B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = gm_u32(R(1) + 24);
                        R(0) = R(3) - 1;
                        gm_set_u32(R(1) + 24, R(0));
                    }
                }
            }
        }
    }
    R(3) = R(30);
    { uint32_t ea_ = (uint32_t)(R(1) + 44); for (int i_ = 27; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
}

/* 0x802DC9A0 __construct_array - __construct_array(array, ctor, dtor, size, n): the constructor on each element (the destructors back over the built ones if one throws)
   called by: __ct__9dBg_ctr_cFv, createSndObjctCmn__6dAudioFv, the table at 80006738, fn_80015D60, fn_800207A0, fn_800460D0, ... (479 in all) */
static void cw_construct_array(GM_CTX) {
    I2_FN(0x802DC9A0u);
    R(0) = 0;
    NV_R(31, R(3));
    NV_R(30, R(7));
    NV_R(29, R(6));
    NV_R(28, R(4));
    gm_set_u32(R(1) + 8, R(3));
    gm_set_u32(R(1) + 12, R(6));
    gm_set_u32(R(1) + 16, R(7));
    gm_set_u32(R(1) + 20, R(5));
    gm_set_u32(R(1) + 24, R(0));
    for (;;) {
        R(4) = gm_u32(R(1) + 24);
        cr_cmp_u(ctx, 0, R(4), R(30));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(12) = R(28);
        R(3) = R(31);
        R(4) = 1;
        ctx->ctr = R(12);
        { ctx->lr = 0x802DC9FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(1) + 24);
        NV_R(31, R(31) + R(29));
        R(0) = R(3) + 1;
        gm_set_u32(R(1) + 24, R(0));
    }
    R(0) = gm_u32(R(1) + 16);
    cr_cmp_u(ctx, 0, R(4), R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(1) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(1) + 12);
            R(3) = gm_u32(R(1) + 8);
            R(0) = (int32_t)R(0) * (int32_t)R(4);
            NV_R(31, R(3) + R(0));
            for (;;) {
                R(0) = gm_u32(R(1) + 24);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) return;
                GM_LOOP();
                R(0) = gm_u32(R(1) + 12);
                R(4) = 0xFFFFFFFFu;
                R(12) = gm_u32(R(1) + 20);
                NV_R(31, R(31) - R(0));
                R(3) = R(31);
                ctx->ctr = R(12);
                { ctx->lr = 0x802DCA60u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u32(R(1) + 24);
                R(0) = R(3) - 1;
                gm_set_u32(R(1) + 24, R(0));
            }
        }
    }
}

/* 0x802DCA98 __destroy_arr - __destroy_arr(array, dtor, size, n): the destructor on each element, last first
   called by: CreateIceActors__5dEn_cFv, __dt__9dBg_ctr_cFv, the table at 80006744, fn_800141E0, fn_80015F90, fn_8001D690, ... (725 in all) */
static void cw_destroy_arr(GM_CTX) {
    I2_FN(0x802DCA98u);
    R(0) = (int32_t)R(5) * (int32_t)R(6);
    NV_R(30, R(6));
    NV_R(31, R(3) + R(0));
    NV_R(29, R(5));
    NV_R(28, R(4));
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        NV_R(31, R(31) - R(29));
        R(12) = R(28);
        R(3) = R(31);
        R(4) = 0xFFFFFFFFu;
        ctx->ctr = R(12);
        { ctx->lr = 0x802DCAE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, R(30) - 1);
    }
}

/* 0x802DCB10 __destroy_new_array - __destroy_new_array(array, dtor): the destructor on each element (count from the header), last first, then delete[] of the block
   called by: the table at 80006750, fn_800DEF70[hooked], fn_80106190, fn_80106200, fn_802C65D0, fn_802C8450, ... (13 in all) */
static void cw_destroy_new_array(GM_CTX) {
    I2_FN(0x802DCB10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); for (int i_ = 26; i_ < 32; i_++, ea_ += 4) st32(base, ea_, ctx->r[i_]); }
    NV_R(26, R(3));
    NV_R(27, R(4));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, gm_u32(R(3) - 16));
            NV_R(31, 0);
            NV_R(30, gm_u32(R(3) - 12));
            R(0) = (int32_t)R(29) * (int32_t)R(30);
            NV_R(28, R(3) + R(0));
            for (;;) {
                cr_cmp_u(ctx, 0, R(31), R(30));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = R(26) - 16;
                    BL(0x802DCB7Cu, hle___dla__FPv);
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); for (int i_ = 26; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                    return;
                }
                GM_LOOP();
                NV_R(28, R(28) - R(29));
                R(12) = R(27);
                R(3) = R(28);
                R(4) = 0xFFFFFFFFu;
                ctx->ctr = R(12);
                { ctx->lr = 0x802DCB68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                NV_R(31, R(31) + 1);
            }
        }
        R(3) = R(26) - 16;
        BL(0x802DCB7Cu, hle___dla__FPv);
    }
    { uint32_t ea_ = (uint32_t)(R(1) + 8); for (int i_ = 26; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
}

/* 0x802DCB90 __ptmf_test - __ptmf_test(ptmf): whether a pointer to member function is not null
   called by: fn_80034060, fn_80086B20, fn_800D0A70, fn_80162BB0, fn_80163000, rel:d_enemiesNP@80A3DED8, ... (10 in all) */
static void cw_ptmf_test(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(6) = gm_u32(R(3) + 4);
    R(7) = gm_u32(R(3) + 8);
    R(3) = 1;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    cr_cmp_s(ctx, 6, (int32_t)R(6), 0);
    cr_cmp_s(ctx, 7, (int32_t)R(7), 0);
    if (CR_BIT(ctx, 2)) {
        if (CR_BIT(ctx, 26)) {
            if (CR_BIT(ctx, 30)) R(3) = 0;
        }
    }
}

/* 0x802DCBFC __ptmf_scall - __ptmf_scall: a call through a pointer to member function in r12 (this adjusted, the vtable slot when it is virtual), a tail call
   called by: check2__5dRc_cFUlUlUl[hooked], checkFoot__5dBc_cFv, checkHead__5dBc_cFUl, check__5dRc_cFUlUlUl[hooked], continueFromMpPauseFix2, doBegin__12dStateBase_cFPv, ... (1573 in all) */
static void cw_ptmf_scall(GM_CTX) {
    R(0) = gm_u32(R(12) + 0);
    R(11) = gm_u32(R(12) + 4);
    R(12) = gm_u32(R(12) + 8);
    R(3) = R(3) + R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
    if (!CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(3) + R(12));
        R(12) = gm_u32(R(12) + R(11));
    }
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802DCC4C __cvt_fp2unsigned - __cvt_fp2unsigned(f1): a double to an unsigned word (0 below 0, all ones from 2^32)
   called by: DrawIcon__Q24dHbm8Manage_cFv, GXSetFog, OSDumpContext, fn_80007010, fn_8000E060, fn_8000F950, ... (81 in all) */
static void cw_cvt_fp2unsigned(GM_CTX) {
    GM_FN(0x802DCC4Cu);   /* (no LR saved: r0 stays as the body leaves it) */
    R(4) = D_802FD338;
    R(3) = 0;
    { uint32_t ea_ = (uint32_t)(D_802FD338); ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(D_802FD338_8); ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(D_802FD338_10); ctx->f[4].u = ld64(base, ea_); }
    cr_fcmp(ctx, 0, F(1), F(0));
    cr_fcmp(ctx, 6, F(1), F(3));
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(3) - 1;
        if (CR_BIT(ctx, 24)) {
            cr_fcmp(ctx, 7, F(1), F(4));
            FMR(2, 1);
            if (!CR_BIT(ctx, 28)) F(2) = F(1) - F(4);
            ctx->f[2].u = fctiw_bits(F(2), 1);
            { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[2].u); }
            R(3) = gm_u32(R(1) + 12);
            if (!CR_BIT(ctx, 28)) R(3) = R(3) + 0x80000000u;
        }
    }
}

/* 0x802DCDD8 __div2u - __div2u: the 64-bit unsigned quotient (r3:r4 / r5:r6)
   called by: __ull2dec, fn_80196B30, fn_802E29D0, longlong2str, gm_snd.c */
static void cw_div2u(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = cntlzw(R(3));
    R(9) = cntlzw(R(4));
    if (CR_BIT(ctx, 2)) R(0) = R(9) + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(9) = cntlzw(R(5));
    R(10) = cntlzw(R(6));
    if (CR_BIT(ctx, 2)) R(9) = R(10) + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(9));
    { uint32_t a_ = R(0); R(10) = 0x40u - a_; ctx->xer_ca = 0x40u >= a_; }
    if (CR_BIT(ctx, 1)) {
        R(4) = 0;
        R(3) = 0;
    } else {
        R(9) = R(9) + 1;
        { uint32_t a_ = R(9); R(9) = 0x40u - a_; ctx->xer_ca = 0x40u >= a_; }
        R(0) = R(0) + R(9);
        R(9) = R(10) - R(9);
        ctx->ctr = R(9);
        cr_cmp_s(ctx, 0, (int32_t)R(9), 32);
        R(7) = R(9) - 32;
        if (CR_BIT(ctx, 0)) {
            { uint32_t s_ = R(9) & 63; R(8) = s_ > 31 ? 0 : R(4) >> s_; }
            { uint32_t a_ = R(9); R(7) = 0x20u - a_; ctx->xer_ca = 0x20u >= a_; }
            { uint32_t s_ = R(7) & 63; R(7) = s_ > 31 ? 0 : R(3) << s_; }
            R(8) = R(8) |R(7);
            { uint32_t s_ = R(9) & 63; R(7) = s_ > 31 ? 0 : R(3) >> s_; }
        } else {
            { uint32_t s_ = R(7) & 63; R(8) = s_ > 31 ? 0 : R(3) >> s_; }
            R(7) = 0;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
        { uint32_t a_ = R(0); R(9) = a_ + 0xFFFFFFE0u; ctx->xer_ca = R(9) < a_; }
        if (CR_BIT(ctx, 0)) {
            { uint32_t s_ = R(0) & 63; R(3) = s_ > 31 ? 0 : R(3) << s_; }
            { uint32_t a_ = R(0); R(9) = 0x20u - a_; ctx->xer_ca = 0x20u >= a_; }
            { uint32_t s_ = R(9) & 63; R(9) = s_ > 31 ? 0 : R(4) >> s_; }
            R(3) = R(3) |R(9);
            { uint32_t s_ = R(0) & 63; R(4) = s_ > 31 ? 0 : R(4) << s_; }
        } else {
            { uint32_t s_ = R(9) & 63; R(3) = s_ > 31 ? 0 : R(4) << s_; }
            R(4) = 0;
        }
        R(10) = 0 - 1;
        { uint32_t a_ = R(7); R(7) = a_ + 0x0u; ctx->xer_ca = R(7) < a_; }
        for (;;) {
            { uint64_t t_ = (uint64_t)(uint32_t)(R(4)) + (uint32_t)(R(4)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(R(3)) + (uint32_t)(R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(R(8)) + (uint32_t)(R(8)) + ctx->xer_ca; R(8) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(R(7)) + (uint32_t)(R(7)) + ctx->xer_ca; R(7) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(8)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(5)) + (uint32_t)(R(7)) + ctx->xer_ca; R(9) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            CR0(ctx, R(9));
            if (!CR_BIT(ctx, 0)) {
                R(8) = R(0);
                R(7) = R(9);
                { uint32_t a_ = R(10); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
            }
            ctx->ctr--;
            if (ctx->ctr == 0) {
                { uint64_t t_ = (uint64_t)(uint32_t)(R(4)) + (uint32_t)(R(4)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                { uint64_t t_ = (uint64_t)(uint32_t)(R(3)) + (uint32_t)(R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                return;
            }
            GM_LOOP();
        }
    }
}

/* 0x802DCEC4 __div2i - __div2i: the 64-bit signed quotient (r3:r4 / r5:r6)
   called by: InsertAlarm[hooked], NWC24iSynchronizeRtcCounter, OSTicksToCalendarTime[hooked], __EXIProbe[hooked], fn_801BE480[hooked], fn_801BE510, ... (17 in all) */
static void cw_div2i(GM_CTX) {
    GM_FN(0x802DCEC4u);   /* (no LR saved: r0 stays as the body leaves it) */
    R(9) = R(3) & 0x80000000u;
    CR0(ctx, R(9));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(4); R(4) = 0x0u - a_; ctx->xer_ca = 0x0u >= a_; }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(3)) + (uint32_t)(0) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    }
    gm_set_u32(R(1) + 8, R(9));
    R(10) = R(5) & 0x80000000u;
    CR0(ctx, R(10));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(6); R(6) = 0x0u - a_; ctx->xer_ca = 0x0u >= a_; }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(5)) + (uint32_t)(0) + ctx->xer_ca; R(5) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    }
    gm_set_u32(R(1) + 12, R(10));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = cntlzw(R(3));
    R(9) = cntlzw(R(4));
    if (CR_BIT(ctx, 2)) R(0) = R(9) + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(9) = cntlzw(R(5));
    R(10) = cntlzw(R(6));
    if (CR_BIT(ctx, 2)) R(9) = R(10) + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(9));
    { uint32_t a_ = R(0); R(10) = 0x40u - a_; ctx->xer_ca = 0x40u >= a_; }
    if (CR_BIT(ctx, 1)) {
        R(4) = 0;
        R(3) = 0;
    } else {
        R(9) = R(9) + 1;
        { uint32_t a_ = R(9); R(9) = 0x40u - a_; ctx->xer_ca = 0x40u >= a_; }
        R(0) = R(0) + R(9);
        R(9) = R(10) - R(9);
        ctx->ctr = R(9);
        cr_cmp_s(ctx, 0, (int32_t)R(9), 32);
        R(7) = R(9) - 32;
        if (CR_BIT(ctx, 0)) {
            { uint32_t s_ = R(9) & 63; R(8) = s_ > 31 ? 0 : R(4) >> s_; }
            { uint32_t a_ = R(9); R(7) = 0x20u - a_; ctx->xer_ca = 0x20u >= a_; }
            { uint32_t s_ = R(7) & 63; R(7) = s_ > 31 ? 0 : R(3) << s_; }
            R(8) = R(8) |R(7);
            { uint32_t s_ = R(9) & 63; R(7) = s_ > 31 ? 0 : R(3) >> s_; }
        } else {
            { uint32_t s_ = R(7) & 63; R(8) = s_ > 31 ? 0 : R(3) >> s_; }
            R(7) = 0;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
        { uint32_t a_ = R(0); R(9) = a_ + 0xFFFFFFE0u; ctx->xer_ca = R(9) < a_; }
        if (CR_BIT(ctx, 0)) {
            { uint32_t s_ = R(0) & 63; R(3) = s_ > 31 ? 0 : R(3) << s_; }
            { uint32_t a_ = R(0); R(9) = 0x20u - a_; ctx->xer_ca = 0x20u >= a_; }
            { uint32_t s_ = R(9) & 63; R(9) = s_ > 31 ? 0 : R(4) >> s_; }
            R(3) = R(3) |R(9);
            { uint32_t s_ = R(0) & 63; R(4) = s_ > 31 ? 0 : R(4) << s_; }
        } else {
            { uint32_t s_ = R(9) & 63; R(3) = s_ > 31 ? 0 : R(4) << s_; }
            R(4) = 0;
        }
        R(10) = 0 - 1;
        { uint32_t a_ = R(7); R(7) = a_ + 0x0u; ctx->xer_ca = R(7) < a_; }
        for (;;) {
            { uint64_t t_ = (uint64_t)(uint32_t)(R(4)) + (uint32_t)(R(4)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(R(3)) + (uint32_t)(R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(R(8)) + (uint32_t)(R(8)) + ctx->xer_ca; R(8) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(R(7)) + (uint32_t)(R(7)) + ctx->xer_ca; R(7) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(8)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(5)) + (uint32_t)(R(7)) + ctx->xer_ca; R(9) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            CR0(ctx, R(9));
            if (!CR_BIT(ctx, 0)) {
                R(8) = R(0);
                R(7) = R(9);
                { uint32_t a_ = R(10); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
            }
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
        { uint64_t t_ = (uint64_t)(uint32_t)(R(4)) + (uint32_t)(R(4)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(R(3)) + (uint32_t)(R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(9) = gm_u32(R(1) + 8);
        R(10) = gm_u32(R(1) + 12);
        R(7) = R(9) ^R(10);
        CR0(ctx, R(7));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
            { uint32_t a_ = R(4); R(4) = 0x0u - a_; ctx->xer_ca = 0x0u >= a_; }
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(3)) + (uint32_t)(0) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        }
    }
}

/* 0x802DD2E0 __init_cpp_exceptions - __init_cpp_exceptions: the exception tables of the main program registered under fragment 0 (r2 as its TOC)
   called by: the table at 802ED9E0 */
static void cw_init_cpp_exceptions(GM_CTX) {
    I2_FN(0x802DD2E0u);
    R(0) = gm_u32(FRAGMENTID);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -2);
    if (CR_BIT(ctx, 2)) {
        R(4) = R(2);
        R(3) = D_8000675C;
        BL(0x802DD308u, hle___register_fragment);
        gm_set_u32(FRAGMENTID, R(3));
    }
}

/* 0x802DD350 __register_fragment - __register_fragment(info, toc): the first free slot of fragmentinfo; its index, -1 if full
   called by: __init_cpp_exceptions */
static void cw_register_fragment(GM_CTX) {
    R(0) = 32;
    R(5) = FRAGMENTINFO;
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) break;
        R(6) = R(6) + 1;
        R(5) = R(5) + 12;
        ctx->ctr--;
        if (ctx->ctr == 0) {
            R(3) = 0 - 1;
            return;
        }
        GM_LOOP();
    }
    gm_set_u32(R(5) + 0, R(3));
    R(0) = 1;
    R(3) = R(6);
    gm_set_u32(R(5) + 4, R(4));
    gm_set_u32(R(5) + 8, R(0));
}


/* ================================================================== MSL C: memory, printf's formatter, strings, strtol / atoi, wide strings (0x802DD3C4-0x802E4660) */

/* 0x802DE514 abs - abs(n)
   called by: fn_80024C60, fn_8003E530, fn_8003E850, fn_800583A0, fn_80068320, fn_80073290, ... (110 in all) */
static void msl_abs(GM_CTX) {
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
    R(0) = R(4) ^R(3);
    R(3) = R(0) - R(4);
}

/* 0x802DE524 labs - labs(n)
   called by: fn_802D6F20, rel:d_basesNP@80874BC4, rel:d_basesNP@80874DC4, rel:d_basesNP@80874EFC, gm_nw4r_g3d.c */
static void msl_labs(GM_CTX) {
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
    R(0) = R(4) ^R(3);
    R(3) = R(0) - R(4);
}

/* 0x802DF040 memchr - memchr(s, c, n): the first byte equal to c, or 0
   called by: __pformatter, fn_802E3998 */
static void msl_memchr(GM_CTX) {
    R(4) = R(4) & 0xFFu;
    R(3) = R(3) - 1;
    R(5) = R(5) + 1;
    for (;;) {
        { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
        CR0(ctx, R(5));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        { uint32_t ea_ = R(3) + 1; R(0) = ld8(base, ea_); R(3) = ea_; }
        cr_cmp_u(ctx, 0, R(0), R(4));
        if (CR_BIT(ctx, 2)) return;
    }
}

/* 0x802DF3B4 fn_802DF3B4 - __fpclassifyf(f1) (by use): 1 NaN, 2 infinite, 3 zero, 4 normal, 5 subnormal
   called by: hle_fn_802352A0, fn_80292C90, gm_nw4r_g3d.c */
static void msl_fpclassifyf(GM_CTX) {
    GM_FN(0x802DF3B4u);   /* (no LR saved: r0 stays as the body leaves it) */
    STFS(R(1) + 8, 1);
    R(3) = gm_u32(R(1) + 8);
    R(4) = R(3) & 0x7F800000u;
    R(0) = R(4) + 0x80800000u;
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) & 0x7FFFFFu;
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (uint32_t)(v_ >> 31); }
        R(3) = R(3) + 2;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0x7FFFFFu;
            CR0(ctx, R(0));
            R(3) = 3;
            if (!CR_BIT(ctx, 2)) R(3) = 5;
        } else {
            R(3) = 4;
        }
    }
}

/* 0x802DF42C fn_802DF42C - __fpclassifyd(f1) (by use): the same for a double
   called by: fn_802DE20C, ldexp */
static void msl_fpclassifyd(GM_CTX) {
    GM_FN(0x802DF42Cu);   /* (no LR saved: r0 stays as the body leaves it) */
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(3) = gm_u32(R(1) + 8);
    R(4) = R(3) & 0x7FF00000u;
    R(0) = R(4) + 0x80100000u;
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0xFFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(1) + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 2;
                return;
            }
        }
        R(3) = 1;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0xFFFFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(1) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 3;
                    return;
                }
            }
            R(3) = 5;
        } else {
            R(3) = 4;
        }
    }
}

/* 0x802DF4B8 parse_format - parse_format(format, args, spec): one conversion specification (flags, width, precision, size, conversion) into spec; returns the character after it
   called by: __pformatter */
static void msl_parse_format(GM_CTX) {
    I2_FN(0x802DF4B8u);
    R(7) = 0;
    R(6) = gm_u8(R(3) + 1);
    R(8) = 1;
    R(6) = (uint32_t)(int8_t)R(6);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 37);
    NV_R(31, R(3) + 1);
    NV_R(30, R(5));
    NV_R(29, R(4));
    gm_set_u8(R(1) + 8, R(8));
    gm_set_u8(R(1) + 9, R(7));
    gm_set_u8(R(1) + 10, R(7));
    gm_set_u8(R(1) + 11, R(7));
    gm_set_u8(R(1) + 12, R(7));
    gm_set_u32(R(1) + 16, R(7));
    gm_set_u32(R(1) + 20, R(7));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 2;
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(6), 45);
            R(4) = 1;
            if (CR_BIT(ctx, 2)) {
                gm_set_u8(R(1) + 8, R(7));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(6), 43);
                if (CR_BIT(ctx, 2)) {
                    gm_set_u8(R(1) + 9, R(8));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(6), 32);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u8(R(1) + 9);
                        cr_cmp_u(ctx, 0, R(3), 0x1u);
                        if (!CR_BIT(ctx, 2)) gm_set_u8(R(1) + 9, R(0));
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 35);
                        if (CR_BIT(ctx, 2)) {
                            gm_set_u8(R(1) + 11, R(8));
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(6), 48);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = gm_u8(R(1) + 8);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (!CR_BIT(ctx, 2)) gm_set_u8(R(1) + 8, R(0));
                            } else {
                                R(4) = 0;
                            }
                        }
                    }
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 2)) break;
            { uint32_t ea_ = R(31) + 1; R(6) = ld8(base, ea_); R(31) = ea_; }
            R(6) = (uint32_t)(int8_t)R(6);
            GM_LOOP();
        }
        cr_cmp_s(ctx, 0, (int32_t)R(6), 42);
        if (!CR_BIT(ctx, 2)) {
            R(3) = D_80350E30;
            R(4) = gm_u32(D_80350E30_38);
            for (;;) {
                cr_cmp_u(ctx, 0, R(6), 0xFFu);
                R(0) = 1;
                if (!CR_BIT(ctx, 1)) R(0) = 0;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(4) + 8);
                    R(0) = rotl32(R(6), 1) & 0xFFFFFFFEu;
                    R(0) = gm_u16(R(3) + R(0));
                    R(0) = R(0) & 0x8u;
                } else {
                    R(0) = 0;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(0) = gm_u32(R(1) + 16);
                R(0) = (int32_t)R(0) * 10;
                R(3) = R(6) + R(0);
                { uint32_t ea_ = R(31) + 1; R(6) = ld8(base, ea_); R(31) = ea_; }
                R(0) = R(3) - 48;
                gm_set_u32(R(1) + 16, R(0));
                R(6) = (uint32_t)(int8_t)R(6);
            }
        } else {
            R(3) = R(29);
            R(4) = 1;
            BL(0x802DF5D4u, hle___va_arg);
            R(0) = gm_u32(R(3) + 0);
            gm_set_u32(R(1) + 16, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 0)) {
                R(0) = (uint32_t)-(int32_t)R(0);
                R(3) = 0;
                gm_set_u8(R(1) + 8, R(3));
                gm_set_u32(R(1) + 16, R(0));
            }
            { uint32_t ea_ = R(31) + 1; R(6) = ld8(base, ea_); R(31) = ea_; }
            R(6) = (uint32_t)(int8_t)R(6);
        }
        R(7) = gm_u32(R(1) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(7), 509);
        if (!CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(6), 46);
            if (CR_BIT(ctx, 2)) {
                { uint32_t ea_ = R(31) + 1; R(6) = ld8(base, ea_); R(31) = ea_; }
                R(0) = 1;
                gm_set_u8(R(1) + 10, R(0));
                R(6) = (uint32_t)(int8_t)R(6);
                cr_cmp_s(ctx, 0, (int32_t)R(6), 42);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = D_80350E30;
                    R(4) = gm_u32(D_80350E30_38);
                    for (;;) {
                        cr_cmp_u(ctx, 0, R(6), 0xFFu);
                        R(0) = 1;
                        if (!CR_BIT(ctx, 1)) R(0) = 0;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(4) + 8);
                            R(0) = rotl32(R(6), 1) & 0xFFFFFFFEu;
                            R(0) = gm_u16(R(3) + R(0));
                            R(0) = R(0) & 0x8u;
                        } else {
                            R(0) = 0;
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) break;
                        GM_LOOP();
                        R(0) = gm_u32(R(1) + 20);
                        R(0) = (int32_t)R(0) * 10;
                        R(3) = R(6) + R(0);
                        { uint32_t ea_ = R(31) + 1; R(6) = ld8(base, ea_); R(31) = ea_; }
                        R(0) = R(3) - 48;
                        gm_set_u32(R(1) + 20, R(0));
                        R(6) = (uint32_t)(int8_t)R(6);
                    }
                } else {
                    R(3) = R(29);
                    R(4) = 1;
                    BL(0x802DF6C8u, hle___va_arg);
                    R(0) = gm_u32(R(3) + 0);
                    gm_set_u32(R(1) + 20, R(0));
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = 0;
                        gm_set_u8(R(1) + 10, R(0));
                    }
                    { uint32_t ea_ = R(31) + 1; R(6) = ld8(base, ea_); R(31) = ea_; }
                    R(6) = (uint32_t)(int8_t)R(6);
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(6), 104);
            R(4) = 1;
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 1);
                R(3) = 2;
                gm_set_u8(R(1) + 12, R(3));
                R(3) = (uint32_t)(int8_t)R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 104);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(R(1) + 12, R(0));
                    R(6) = R(3);
                    NV_R(31, R(31) + 1);
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(6), 108);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(31) + 1);
                    R(3) = 3;
                    gm_set_u8(R(1) + 12, R(3));
                    R(3) = (uint32_t)(int8_t)R(0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 108);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 4;
                        gm_set_u8(R(1) + 12, R(0));
                        R(6) = R(3);
                        NV_R(31, R(31) + 1);
                    }
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(6), 76);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 9;
                        gm_set_u8(R(1) + 12, R(0));
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 106);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 6;
                            gm_set_u8(R(1) + 12, R(0));
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(6), 116);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 8;
                                gm_set_u8(R(1) + 12, R(0));
                            } else {
                                cr_cmp_s(ctx, 0, (int32_t)R(6), 122);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = 7;
                                    gm_set_u8(R(1) + 12, R(0));
                                } else {
                                    R(4) = 0;
                                }
                            }
                        }
                    }
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                { uint32_t ea_ = R(31) + 1; R(6) = ld8(base, ea_); R(31) = ea_; }
                R(6) = (uint32_t)(int8_t)R(6);
            }
            R(0) = R(6) - 65;
            gm_set_u8(R(1) + 13, R(6));
            cr_cmp_u(ctx, 0, R(0), 0x37u);
            if (CR_BIT(ctx, 1)) {
                R(0) = 255;
                gm_set_u8(R(1) + 13, R(0));
            } else {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = JUMPTABLE_80350E78;
                R(3) = gm_u32(R(3) + R(0));
                ctx->ctr = R(3);
                switch (ctx->ctr) {
                case 0x802DF84Cu: {
                    R(0) = gm_u8(R(1) + 12);
                    cr_cmp_u(ctx, 0, R(0), 0x9u);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(1) + 10);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(1) + 8);
                            cr_cmp_u(ctx, 0, R(0), 0x2u);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 1;
                                gm_set_u8(R(1) + 8, R(0));
                            }
                        } else {
                            R(0) = 1;
                            gm_set_u32(R(1) + 20, R(0));
                        }
                    } else {
                        R(0) = 255;
                        gm_set_u8(R(1) + 13, R(0));
                    }
                    break;
                }
                case 0x802DF894u: {
                    R(3) = gm_u8(R(1) + 12);
                    R(0) = R(3) + 250;
                    R(0) = R(0) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = 255;
                        gm_set_u8(R(1) + 13, R(0));
                    } else {
                        cr_cmp_u(ctx, 0, R(3), 0x2u);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 255;
                            gm_set_u8(R(1) + 13, R(0));
                        } else {
                            cr_cmp_u(ctx, 0, R(3), 0x4u);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u8(R(1) + 10);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = 6;
                                    gm_set_u32(R(1) + 20, R(0));
                                }
                            } else {
                                R(0) = 255;
                                gm_set_u8(R(1) + 13, R(0));
                            }
                        }
                    }
                    break;
                }
                case 0x802DF8DCu: {
                    R(0) = gm_u8(R(1) + 10);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 13;
                        gm_set_u32(R(1) + 20, R(0));
                    }
                    R(3) = gm_u8(R(1) + 12);
                    R(0) = R(3) + 250;
                    R(0) = R(0) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = 255;
                        gm_set_u8(R(1) + 13, R(0));
                    } else {
                        R(0) = R(3) + 255;
                        R(0) = R(0) & 0xFFu;
                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                        if (!CR_BIT(ctx, 1)) {
                            R(0) = 255;
                            gm_set_u8(R(1) + 13, R(0));
                        } else {
                            cr_cmp_u(ctx, 0, R(3), 0x4u);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 255;
                                gm_set_u8(R(1) + 13, R(0));
                            }
                        }
                    }
                    break;
                }
                case 0x802DF928u: {
                    R(0) = gm_u32(R(1) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                        gm_set_u32(R(1) + 20, R(0));
                    }
                    R(3) = gm_u8(R(1) + 12);
                    R(0) = R(3) + 250;
                    R(0) = R(0) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = 255;
                        gm_set_u8(R(1) + 13, R(0));
                    } else {
                        R(0) = R(3) + 255;
                        R(0) = R(0) & 0xFFu;
                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                        if (!CR_BIT(ctx, 1)) {
                            R(0) = 255;
                            gm_set_u8(R(1) + 13, R(0));
                        } else {
                            cr_cmp_u(ctx, 0, R(3), 0x4u);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u8(R(1) + 10);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = 6;
                                    gm_set_u32(R(1) + 20, R(0));
                                }
                            } else {
                                R(0) = 255;
                                gm_set_u8(R(1) + 13, R(0));
                            }
                        }
                    }
                    break;
                }
                case 0x802DF93Cu: {
                    R(3) = gm_u8(R(1) + 12);
                    R(0) = R(3) + 250;
                    R(0) = R(0) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = 255;
                        gm_set_u8(R(1) + 13, R(0));
                    } else {
                        R(0) = R(3) + 255;
                        R(0) = R(0) & 0xFFu;
                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                        if (!CR_BIT(ctx, 1)) {
                            R(0) = 255;
                            gm_set_u8(R(1) + 13, R(0));
                        } else {
                            cr_cmp_u(ctx, 0, R(3), 0x4u);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u8(R(1) + 10);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = 6;
                                    gm_set_u32(R(1) + 20, R(0));
                                }
                            } else {
                                R(0) = 255;
                                gm_set_u8(R(1) + 13, R(0));
                            }
                        }
                    }
                    break;
                }
                case 0x802DF98Cu: {
                    R(5) = 120;
                    R(4) = 1;
                    R(3) = 3;
                    R(0) = 8;
                    gm_set_u8(R(1) + 13, R(5));
                    gm_set_u8(R(1) + 11, R(4));
                    gm_set_u8(R(1) + 12, R(3));
                    gm_set_u32(R(1) + 20, R(0));
                    break;
                }
                case 0x802DF9B0u: {
                    R(3) = gm_u8(R(1) + 12);
                    cr_cmp_u(ctx, 0, R(3), 0x3u);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(1) + 10);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 255;
                            gm_set_u8(R(1) + 13, R(0));
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = 255;
                                gm_set_u8(R(1) + 13, R(0));
                            }
                        }
                    } else {
                        R(0) = 5;
                        gm_set_u8(R(1) + 12, R(0));
                    }
                    break;
                }
                case 0x802DF9E8u: {
                    R(0) = gm_u8(R(1) + 12);
                    cr_cmp_u(ctx, 0, R(0), 0x3u);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 255;
                            gm_set_u8(R(1) + 13, R(0));
                        }
                    } else {
                        R(0) = 5;
                        gm_set_u8(R(1) + 12, R(0));
                    }
                    break;
                }
                case 0x802DFA14u: {
                    R(0) = gm_u8(R(1) + 12);
                    cr_cmp_u(ctx, 0, R(0), 0x9u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 255;
                        gm_set_u8(R(1) + 13, R(0));
                    }
                    break;
                }
                case 0x802DFA2Cu: {
                    R(0) = 255;
                    gm_set_u8(R(1) + 13, R(0));
                    break;
                }
                default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
                }
            }
            R(6) = gm_u32(R(1) + 8);
            R(3) = R(31) + 1;
            R(5) = gm_u32(R(1) + 12);
            R(4) = gm_u32(R(1) + 16);
            R(0) = gm_u32(R(1) + 20);
            gm_set_u32(R(30) + 0, R(6));
            gm_set_u32(R(30) + 4, R(5));
            gm_set_u32(R(30) + 8, R(4));
            gm_set_u32(R(30) + 12, R(0));
        } else {
            R(0) = 255;
            gm_set_u8(R(1) + 13, R(0));
            R(5) = gm_u32(R(1) + 8);
            R(3) = R(31) + 1;
            R(4) = gm_u32(R(1) + 12);
            R(0) = gm_u32(R(1) + 20);
            gm_set_u32(R(30) + 0, R(5));
            gm_set_u32(R(30) + 4, R(4));
            gm_set_u32(R(30) + 8, R(7));
            gm_set_u32(R(30) + 12, R(0));
        }
    } else {
        gm_set_u8(R(1) + 13, R(6));
        R(3) = R(31) + 1;
        R(4) = gm_u32(R(1) + 8);
        R(0) = gm_u32(R(1) + 12);
        gm_set_u32(R(5) + 0, R(4));
        gm_set_u32(R(5) + 4, R(0));
        gm_set_u32(R(5) + 8, R(7));
        gm_set_u32(R(5) + 12, R(7));
    }
}

/* 0x802DFA74 long2str - long2str(value, buffer end, spec): the digits of a 32-bit integer by the spec (base, sign, padding), written backwards; returns where they start
   called by: __pformatter, double2hex */
static void msl_long2str(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(8) = 0;
    gm_set_u8(R(4) - 1, R(8));
    R(6) = R(4) - 1;
    R(7) = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(5) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(5) + 3);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(6);
                return;
            }
            R(0) = gm_u8(R(5) + 5);
            cr_cmp_u(ctx, 0, R(0), 0x6Fu);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(6);
                return;
            }
        }
    }
    R(9) = gm_u8(R(5) + 5);
    cr_cmp_s(ctx, 0, (int32_t)R(9), 100);
    int go1 = 0;
    if (CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(9), 105);
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(9), 111);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(5) + 1, R(0));
                R(0) = 8;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(9), 117);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    gm_set_u8(R(5) + 1, R(0));
                    R(0) = 10;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(9), 120);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 0;
                        gm_set_u8(R(5) + 1, R(0));
                        R(0) = 16;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(9), 88);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 0;
                            gm_set_u8(R(5) + 1, R(0));
                            R(0) = 16;
                        }
                    }
                }
            }
        }
    }
    if (go1) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = 10;
        if (CR_BIT(ctx, 0)) {
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(9) = (uint32_t)(v_ >> 31); }
            R(8) = 0x80000000u;
            R(8) = R(9) ^R(8);
            R(8) = R(3) |R(8);
            CR0(ctx, R(8));
            if (!CR_BIT(ctx, 2)) R(3) = (uint32_t)-(int32_t)R(3);
            R(8) = 1;
        }
    }
    for (;;) {
        R(9) = divwu(R(3), R(0));
        R(9) = (int32_t)R(9) * (int32_t)R(0);
        R(11) = R(3) - R(9);
        R(3) = divwu(R(3), R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(11), 10);
        if (!CR_BIT(ctx, 0)) {
            R(9) = gm_u8(R(5) + 5);
            R(10) = R(11) + 55;
            cr_cmp_u(ctx, 0, R(9), 0x78u);
            if (CR_BIT(ctx, 2)) R(10) = R(11) + 87;
            R(11) = R(10);
        } else {
            R(11) = R(11) + 48;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u8(R(6) - 1, R(11));
        R(6) = R(6) - 1;
        R(7) = R(7) + 1;
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(5) + 3);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(6) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 48);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 48;
                { uint32_t ea_ = R(6) - 1; st8(base, ea_, R(3)); R(6) = ea_; }
                R(7) = R(7) + 1;
            }
        }
    }
    R(3) = gm_u8(R(5) + 0);
    cr_cmp_u(ctx, 0, R(3), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(5) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
        gm_set_u32(R(5) + 12, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 12);
            R(3) = R(3) - 1;
            gm_set_u32(R(5) + 12, R(3));
        } else {
            R(3) = gm_u8(R(5) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(5) + 12);
                R(3) = R(3) - 1;
                gm_set_u32(R(5) + 12, R(3));
            }
        }
        cr_cmp_u(ctx, 0, R(0), 0x10u);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(5) + 3);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(5) + 12);
                R(3) = R(3) - 2;
                gm_set_u32(R(5) + 12, R(3));
            }
        }
    }
    R(9) = gm_u32(R(5) + 12);
    R(3) = R(4) - R(6);
    R(3) = R(9) + R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 509);
    if (!CR_BIT(ctx, 1)) {
        R(4) = 48;
        for (;;) {
            R(3) = gm_u32(R(5) + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(3));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            { uint32_t ea_ = R(6) - 1; st8(base, ea_, R(4)); R(6) = ea_; }
            R(7) = R(7) + 1;
        }
        cr_cmp_u(ctx, 0, R(0), 0x10u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(5) + 3);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(5) + 5);
                R(0) = 48;
                gm_set_u8(R(6) - 1, R(3));
                { uint32_t ea_ = R(6) - 2; st8(base, ea_, R(0)); R(6) = ea_; }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(5) + 1);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 32;
                    { uint32_t ea_ = R(6) - 1; st8(base, ea_, R(0)); R(6) = ea_; }
                }
            } else {
                R(0) = 43;
                { uint32_t ea_ = R(6) - 1; st8(base, ea_, R(0)); R(6) = ea_; }
            }
        } else {
            R(0) = 45;
            { uint32_t ea_ = R(6) - 1; st8(base, ea_, R(0)); R(6) = ea_; }
        }
        R(3) = R(6);
    } else {
        R(3) = 0;
    }
}

/* 0x802E0BF0 __pformatter - __pformatter(write, ctx, format, args): printf's formatter - text and each conversion handed to the write callback; returns the count, -1 on an error
   called by: fn_802E1560, fn_802E1664, snprintf, sprintf, vsnprintf */
static void msl_pformatter(GM_CTX) {
    I2_FN(0x802E0BF0u);
    { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) st32(base, ea_, ctx->r[i_]); }
    NV_R(24, 32);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(15, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(22, D_802FD9C0);
    NV_R(21, R(1) + 639);
    NV_R(17, 0);
    NV_R(20, 0x80350000u);
    NV_R(23, 37);
    gm_set_u8(R(1) + 9, R(24));
    for (;;) {
        R(0) = gm_u8(R(15) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(17);
            break;
        }
        GM_LOOP();
        R(3) = R(15);
        R(4) = 37;
        BL(0x802E0C44u, hle_strchr);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(16, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(15);
            BL(0x802E0C58u, strlen_802DC69C);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(5) = R(3);
            NV_R(17, R(17) + R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(15);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E0C7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                    return;
                }
            }
            R(3) = R(17);
            break;
        }
        R(5) = R(3) - R(15);
        CR0(ctx, R(5));
        NV_R(17, R(17) + R(5));
        if (!CR_BIT(ctx, 2)) {
            R(12) = R(25);
            R(3) = R(26);
            R(4) = R(15);
            ctx->ctr = R(12);
            { ctx->lr = 0x802E0CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0 - 1;
                break;
            }
        }
        R(3) = R(16);
        R(4) = R(27);
        R(5) = R(1) + 112;
        BL(0x802E0CCCu, hle_parse_format);
        R(4) = gm_u8(R(1) + 117);
        NV_R(15, R(3));
        R(0) = R(4) - 37;
        cr_cmp_u(ctx, 0, R(0), 0x53u);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(16);
            BL(0x802E12A0u, strlen_802DC69C);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(5) = R(3);
            NV_R(17, R(17) + R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(16);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E12C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                    return;
                }
            }
            R(3) = R(17);
            break;
        }
        R(3) = D_80350F58;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        int brk38 = 0;
        switch (ctx->ctr) {
        case 0x802E0CF4u: {
            R(0) = gm_u8(R(1) + 116);
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x4u);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(0), 0x6u);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_u(ctx, 0, R(0), 0x7u);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_u(ctx, 0, R(0), 0x8u);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = R(27);
                                R(4) = 1;
                                BL(0x802E0D98u, hle___va_arg);
                                NV_R(31, gm_u32(R(3) + 0));
                            } else {
                                R(3) = R(27);
                                R(4) = 1;
                                BL(0x802E0D84u, hle___va_arg);
                                NV_R(31, gm_u32(R(3) + 0));
                            }
                        } else {
                            R(3) = R(27);
                            R(4) = 1;
                            BL(0x802E0D68u, hle___va_arg);
                            NV_R(31, gm_u32(R(3) + 0));
                        }
                    } else {
                        R(3) = R(27);
                        R(4) = 2;
                        BL(0x802E0D48u, hle___va_arg);
                        NV_R(30, gm_u32(R(3) + 0));
                        NV_R(29, gm_u32(R(3) + 4));
                    }
                } else {
                    R(3) = R(27);
                    R(4) = 2;
                    BL(0x802E0D28u, hle___va_arg);
                    NV_R(30, gm_u32(R(3) + 0));
                    NV_R(29, gm_u32(R(3) + 4));
                }
            } else {
                R(3) = R(27);
                R(4) = 1;
                BL(0x802E0D0Cu, hle___va_arg);
                NV_R(31, gm_u32(R(3) + 0));
            }
            R(0) = gm_u8(R(1) + 116);
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) NV_R(31, (uint32_t)(int16_t)R(31));
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) NV_R(31, (uint32_t)(int8_t)R(31));
            cr_cmp_u(ctx, 0, R(0), 0x4u);
            int go1 = 0;
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x6u);
                if (!CR_BIT(ctx, 2)) {
                    R(8) = gm_u32(R(1) + 112);
                    R(3) = R(31);
                    R(7) = gm_u32(R(1) + 116);
                    R(4) = R(1) + 640;
                    R(6) = gm_u32(R(1) + 120);
                    R(5) = R(1) + 80;
                    R(0) = gm_u32(R(1) + 124);
                    gm_set_u32(R(1) + 80, R(8));
                    gm_set_u32(R(1) + 84, R(7));
                    gm_set_u32(R(1) + 88, R(6));
                    gm_set_u32(R(1) + 92, R(0));
                    BL(0x802E0E3Cu, hle_long2str);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    NV_R(18, R(3));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(16);
                        BL(0x802E12A0u, strlen_802DC69C);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        R(5) = R(3);
                        NV_R(17, R(17) + R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(12) = R(25);
                            R(3) = R(26);
                            R(4) = R(16);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x802E12C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 0 - 1;
                                { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                                return;
                            }
                        }
                        R(3) = R(17);
                        brk38 = 1;
                        break;
                    }
                } else {
                    go1 = 1;
                }
            }
            if (go1) {
                R(9) = gm_u32(R(1) + 112);
                R(4) = R(29);
                R(8) = gm_u32(R(1) + 116);
                R(3) = R(30);
                R(7) = gm_u32(R(1) + 120);
                R(5) = R(1) + 640;
                R(0) = gm_u32(R(1) + 124);
                R(6) = R(1) + 96;
                gm_set_u32(R(1) + 96, R(9));
                gm_set_u32(R(1) + 100, R(8));
                gm_set_u32(R(1) + 104, R(7));
                gm_set_u32(R(1) + 108, R(0));
                BL(0x802E0DFCu, longlong2str_802DFCB4);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(18, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(16);
                    BL(0x802E12A0u, strlen_802DC69C);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(5) = R(3);
                    NV_R(17, R(17) + R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E12C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                            return;
                        }
                    }
                    R(3) = R(17);
                    brk38 = 1;
                    break;
                }
            }
            NV_R(19, R(21) - R(18));
            R(0) = gm_u8(R(1) + 112);
            NV_R(16, R(19));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                R(3) = 32;
                if (CR_BIT(ctx, 2)) R(3) = 48;
                gm_set_u8(R(1) + 9, R(3));
                R(0) = gm_u8(R(18) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 43);
                int go2 = 0;
                if (CR_BIT(ctx, 2)) {
                    go2 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 45);
                    if (CR_BIT(ctx, 2)) {
                        go2 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
                        if (CR_BIT(ctx, 2)) go2 = 1;
                    }
                }
                if (go2) {
                    R(0) = (uint32_t)(int8_t)R(3);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 48);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 1;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E1344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(18, R(18) + 1);
                        NV_R(19, R(19) - 1);
                    }
                }
                R(0) = gm_u8(R(1) + 112);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(1) + 117);
                    cr_cmp_u(ctx, 0, R(0), 0x61u);
                    int go4 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go4 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x41u);
                        if (CR_BIT(ctx, 2)) go4 = 1;
                    }
                    if (go4) {
                        cr_cmp_s(ctx, 0, (int32_t)R(19), 2);
                        if (CR_BIT(ctx, 0)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 2;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E13A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(19, R(19) - 2);
                        NV_R(18, R(18) + 2);
                    }
                }
                int out5 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    R(4) = R(1) + 9;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E13D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out5 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out5) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(19), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(18);
                R(5) = R(19);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E1418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            R(0) = gm_u8(R(1) + 112);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                int out6 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    gm_set_u8(R(1) + 8, R(24));
                    R(4) = R(1) + 8;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E1454u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out6 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out6) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            NV_R(17, R(17) + R(16));
            continue;
            break;
        }
        case 0x802E0E50u: {
            R(0) = gm_u8(R(1) + 116);
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x4u);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(0), 0x6u);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_u(ctx, 0, R(0), 0x7u);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_u(ctx, 0, R(0), 0x8u);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = R(27);
                                R(4) = 1;
                                BL(0x802E0EF4u, hle___va_arg);
                                NV_R(31, gm_u32(R(3) + 0));
                            } else {
                                R(3) = R(27);
                                R(4) = 1;
                                BL(0x802E0EE0u, hle___va_arg);
                                NV_R(31, gm_u32(R(3) + 0));
                            }
                        } else {
                            R(3) = R(27);
                            R(4) = 1;
                            BL(0x802E0EC4u, hle___va_arg);
                            NV_R(31, gm_u32(R(3) + 0));
                        }
                    } else {
                        R(3) = R(27);
                        R(4) = 2;
                        BL(0x802E0EA4u, hle___va_arg);
                        NV_R(30, gm_u32(R(3) + 0));
                        NV_R(29, gm_u32(R(3) + 4));
                    }
                } else {
                    R(3) = R(27);
                    R(4) = 2;
                    BL(0x802E0E84u, hle___va_arg);
                    NV_R(30, gm_u32(R(3) + 0));
                    NV_R(29, gm_u32(R(3) + 4));
                }
            } else {
                R(3) = R(27);
                R(4) = 1;
                BL(0x802E0E68u, hle___va_arg);
                NV_R(31, gm_u32(R(3) + 0));
            }
            R(0) = gm_u8(R(1) + 116);
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) NV_R(31, R(31) & 0xFFFFu);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) NV_R(31, R(31) & 0xFFu);
            cr_cmp_u(ctx, 0, R(0), 0x4u);
            int go7 = 0;
            if (CR_BIT(ctx, 2)) {
                go7 = 1;
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x6u);
                if (!CR_BIT(ctx, 2)) {
                    R(8) = gm_u32(R(1) + 112);
                    R(3) = R(31);
                    R(7) = gm_u32(R(1) + 116);
                    R(4) = R(1) + 640;
                    R(6) = gm_u32(R(1) + 120);
                    R(5) = R(1) + 48;
                    R(0) = gm_u32(R(1) + 124);
                    gm_set_u32(R(1) + 48, R(8));
                    gm_set_u32(R(1) + 52, R(7));
                    gm_set_u32(R(1) + 56, R(6));
                    gm_set_u32(R(1) + 60, R(0));
                    BL(0x802E0F98u, hle_long2str);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    NV_R(18, R(3));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(16);
                        BL(0x802E12A0u, strlen_802DC69C);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        R(5) = R(3);
                        NV_R(17, R(17) + R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(12) = R(25);
                            R(3) = R(26);
                            R(4) = R(16);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x802E12C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 0 - 1;
                                { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                                return;
                            }
                        }
                        R(3) = R(17);
                        brk38 = 1;
                        break;
                    }
                } else {
                    go7 = 1;
                }
            }
            if (go7) {
                R(9) = gm_u32(R(1) + 112);
                R(4) = R(29);
                R(8) = gm_u32(R(1) + 116);
                R(3) = R(30);
                R(7) = gm_u32(R(1) + 120);
                R(5) = R(1) + 640;
                R(0) = gm_u32(R(1) + 124);
                R(6) = R(1) + 64;
                gm_set_u32(R(1) + 64, R(9));
                gm_set_u32(R(1) + 68, R(8));
                gm_set_u32(R(1) + 72, R(7));
                gm_set_u32(R(1) + 76, R(0));
                BL(0x802E0F58u, longlong2str_802DFCB4);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(18, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(16);
                    BL(0x802E12A0u, strlen_802DC69C);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(5) = R(3);
                    NV_R(17, R(17) + R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E12C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                            return;
                        }
                    }
                    R(3) = R(17);
                    brk38 = 1;
                    break;
                }
            }
            NV_R(19, R(21) - R(18));
            R(0) = gm_u8(R(1) + 112);
            NV_R(16, R(19));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                R(3) = 32;
                if (CR_BIT(ctx, 2)) R(3) = 48;
                gm_set_u8(R(1) + 9, R(3));
                R(0) = gm_u8(R(18) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 43);
                int go8 = 0;
                if (CR_BIT(ctx, 2)) {
                    go8 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 45);
                    if (CR_BIT(ctx, 2)) {
                        go8 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
                        if (CR_BIT(ctx, 2)) go8 = 1;
                    }
                }
                if (go8) {
                    R(0) = (uint32_t)(int8_t)R(3);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 48);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 1;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E1344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(18, R(18) + 1);
                        NV_R(19, R(19) - 1);
                    }
                }
                R(0) = gm_u8(R(1) + 112);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(1) + 117);
                    cr_cmp_u(ctx, 0, R(0), 0x61u);
                    int go10 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go10 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x41u);
                        if (CR_BIT(ctx, 2)) go10 = 1;
                    }
                    if (go10) {
                        cr_cmp_s(ctx, 0, (int32_t)R(19), 2);
                        if (CR_BIT(ctx, 0)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 2;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E13A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(19, R(19) - 2);
                        NV_R(18, R(18) + 2);
                    }
                }
                int out11 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    R(4) = R(1) + 9;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E13D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out11 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out11) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(19), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(18);
                R(5) = R(19);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E1418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            R(0) = gm_u8(R(1) + 112);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                int out12 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    gm_set_u8(R(1) + 8, R(24));
                    R(4) = R(1) + 8;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E1454u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out12 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out12) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            NV_R(17, R(17) + R(16));
            continue;
            break;
        }
        case 0x802E0FACu: {
            R(0) = gm_u8(R(1) + 116);
            cr_cmp_u(ctx, 0, R(0), 0x9u);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(27);
                R(4) = 3;
                BL(0x802E0FD8u, hle___va_arg);
                { uint32_t ea_ = (uint32_t)(R(3) + 0); ctx->f[1].u = ld64(base, ea_); }
            } else {
                R(3) = R(27);
                R(4) = 3;
                BL(0x802E0FC4u, hle___va_arg);
                { uint32_t ea_ = (uint32_t)(R(3) + 0); ctx->f[1].u = ld64(base, ea_); }
            }
            R(7) = gm_u32(R(1) + 112);
            R(3) = R(1) + 640;
            R(6) = gm_u32(R(1) + 116);
            R(4) = R(1) + 32;
            R(5) = gm_u32(R(1) + 120);
            R(0) = gm_u32(R(1) + 124);
            gm_set_u32(R(1) + 32, R(7));
            gm_set_u32(R(1) + 36, R(6));
            gm_set_u32(R(1) + 40, R(5));
            gm_set_u32(R(1) + 44, R(0));
            BL(0x802E1008u, float2str_802E0454);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(18, R(3));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(16);
                BL(0x802E12A0u, strlen_802DC69C);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(5) = R(3);
                NV_R(17, R(17) + R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = R(25);
                    R(3) = R(26);
                    R(4) = R(16);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E12C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0 - 1;
                        { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                        return;
                    }
                }
                R(3) = R(17);
                brk38 = 1;
                break;
            }
            NV_R(19, R(21) - R(3));
            R(0) = gm_u8(R(1) + 112);
            NV_R(16, R(19));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                R(3) = 32;
                if (CR_BIT(ctx, 2)) R(3) = 48;
                gm_set_u8(R(1) + 9, R(3));
                R(0) = gm_u8(R(18) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 43);
                int go13 = 0;
                if (CR_BIT(ctx, 2)) {
                    go13 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 45);
                    if (CR_BIT(ctx, 2)) {
                        go13 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
                        if (CR_BIT(ctx, 2)) go13 = 1;
                    }
                }
                if (go13) {
                    R(0) = (uint32_t)(int8_t)R(3);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 48);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 1;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E1344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(18, R(18) + 1);
                        NV_R(19, R(19) - 1);
                    }
                }
                R(0) = gm_u8(R(1) + 112);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(1) + 117);
                    cr_cmp_u(ctx, 0, R(0), 0x61u);
                    int go15 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go15 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x41u);
                        if (CR_BIT(ctx, 2)) go15 = 1;
                    }
                    if (go15) {
                        cr_cmp_s(ctx, 0, (int32_t)R(19), 2);
                        if (CR_BIT(ctx, 0)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 2;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E13A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(19, R(19) - 2);
                        NV_R(18, R(18) + 2);
                    }
                }
                int out16 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    R(4) = R(1) + 9;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E13D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out16 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out16) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(19), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(18);
                R(5) = R(19);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E1418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            R(0) = gm_u8(R(1) + 112);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                int out17 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    gm_set_u8(R(1) + 8, R(24));
                    R(4) = R(1) + 8;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E1454u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out17 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out17) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            NV_R(17, R(17) + R(16));
            continue;
            break;
        }
        case 0x802E101Cu: {
            R(0) = gm_u8(R(1) + 116);
            cr_cmp_u(ctx, 0, R(0), 0x9u);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(27);
                R(4) = 3;
                BL(0x802E1048u, hle___va_arg);
                { uint32_t ea_ = (uint32_t)(R(3) + 0); ctx->f[1].u = ld64(base, ea_); }
            } else {
                R(3) = R(27);
                R(4) = 3;
                BL(0x802E1034u, hle___va_arg);
                { uint32_t ea_ = (uint32_t)(R(3) + 0); ctx->f[1].u = ld64(base, ea_); }
            }
            R(7) = gm_u32(R(1) + 112);
            R(3) = R(1) + 640;
            R(6) = gm_u32(R(1) + 116);
            R(4) = R(1) + 16;
            R(5) = gm_u32(R(1) + 120);
            R(0) = gm_u32(R(1) + 124);
            gm_set_u32(R(1) + 16, R(7));
            gm_set_u32(R(1) + 20, R(6));
            gm_set_u32(R(1) + 24, R(5));
            gm_set_u32(R(1) + 28, R(0));
            BL(0x802E1078u, double2hex_802DFF64);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(18, R(3));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(16);
                BL(0x802E12A0u, strlen_802DC69C);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(5) = R(3);
                NV_R(17, R(17) + R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = R(25);
                    R(3) = R(26);
                    R(4) = R(16);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E12C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0 - 1;
                        { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                        return;
                    }
                }
                R(3) = R(17);
                brk38 = 1;
                break;
            }
            NV_R(19, R(21) - R(3));
            R(0) = gm_u8(R(1) + 112);
            NV_R(16, R(19));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                R(3) = 32;
                if (CR_BIT(ctx, 2)) R(3) = 48;
                gm_set_u8(R(1) + 9, R(3));
                R(0) = gm_u8(R(18) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 43);
                int go18 = 0;
                if (CR_BIT(ctx, 2)) {
                    go18 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 45);
                    if (CR_BIT(ctx, 2)) {
                        go18 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
                        if (CR_BIT(ctx, 2)) go18 = 1;
                    }
                }
                if (go18) {
                    R(0) = (uint32_t)(int8_t)R(3);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 48);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 1;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E1344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(18, R(18) + 1);
                        NV_R(19, R(19) - 1);
                    }
                }
                R(0) = gm_u8(R(1) + 112);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(1) + 117);
                    cr_cmp_u(ctx, 0, R(0), 0x61u);
                    int go20 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go20 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x41u);
                        if (CR_BIT(ctx, 2)) go20 = 1;
                    }
                    if (go20) {
                        cr_cmp_s(ctx, 0, (int32_t)R(19), 2);
                        if (CR_BIT(ctx, 0)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 2;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E13A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(19, R(19) - 2);
                        NV_R(18, R(18) + 2);
                    }
                }
                int out21 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    R(4) = R(1) + 9;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E13D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out21 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out21) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(19), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(18);
                R(5) = R(19);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E1418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            R(0) = gm_u8(R(1) + 112);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                int out22 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    gm_set_u8(R(1) + 8, R(24));
                    R(4) = R(1) + 8;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E1454u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out22 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out22) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            NV_R(17, R(17) + R(16));
            continue;
            break;
        }
        case 0x802E108Cu: {
            R(0) = gm_u8(R(1) + 116);
            cr_cmp_u(ctx, 0, R(0), 0x5u);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(27);
                R(4) = 1;
                BL(0x802E1104u, hle___va_arg);
                NV_R(18, gm_u32(R(3) + 0));
            } else {
                R(3) = R(27);
                R(4) = 1;
                BL(0x802E10A4u, hle___va_arg);
                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                R(4) = gm_u32(R(3) + 0);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0;
                        R(4) = 0;
                        R(5) = 0 - 1;
                        BL(0x802E10C8u, __msl_runtime_constraint_violation_s_802E4648);
                        R(3) = 0 - 1;
                        brk38 = 1;
                        break;
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (CR_BIT(ctx, 2)) R(4) = D_80429BB0;
                R(3) = R(1) + 128;
                R(5) = 512;
                BL(0x802E10E8u, wcstombs_802DEEBC);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(16);
                    BL(0x802E12A0u, strlen_802DC69C);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(5) = R(3);
                    NV_R(17, R(17) + R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E12C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                            return;
                        }
                    }
                    R(3) = R(17);
                    brk38 = 1;
                    break;
                }
                NV_R(18, R(1) + 128);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(18), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    R(4) = 0;
                    R(5) = 0 - 1;
                    BL(0x802E1128u, __msl_runtime_constraint_violation_s_802E4648);
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(18), 0);
            if (CR_BIT(ctx, 2)) NV_R(18, D_802FD9C0_24);
            R(0) = gm_u8(R(1) + 115);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(1) + 114);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(18);
                    BL(0x802E11A8u, strlen_802DC69C);
                    NV_R(19, R(3));
                } else {
                    NV_R(19, gm_u32(R(1) + 124));
                    R(3) = R(18);
                    R(4) = 0;
                    R(5) = R(19);
                    BL(0x802E1190u, hle_memchr);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) NV_R(19, R(3) - R(18));
                }
            } else {
                R(0) = gm_u8(R(1) + 114);
                NV_R(19, gm_u8(R(18) + 0));
                NV_R(18, R(18) + 1);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(1) + 124);
                    cr_cmp_s(ctx, 0, (int32_t)R(19), (int32_t)R(0));
                    if (CR_BIT(ctx, 1)) NV_R(19, R(0));
                }
            }
            R(0) = gm_u8(R(1) + 112);
            NV_R(16, R(19));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                R(3) = 32;
                if (CR_BIT(ctx, 2)) R(3) = 48;
                gm_set_u8(R(1) + 9, R(3));
                R(0) = gm_u8(R(18) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 43);
                int go23 = 0;
                if (CR_BIT(ctx, 2)) {
                    go23 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 45);
                    if (CR_BIT(ctx, 2)) {
                        go23 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
                        if (CR_BIT(ctx, 2)) go23 = 1;
                    }
                }
                if (go23) {
                    R(0) = (uint32_t)(int8_t)R(3);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 48);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 1;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E1344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(18, R(18) + 1);
                        NV_R(19, R(19) - 1);
                    }
                }
                R(0) = gm_u8(R(1) + 112);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(1) + 117);
                    cr_cmp_u(ctx, 0, R(0), 0x61u);
                    int go25 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go25 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x41u);
                        if (CR_BIT(ctx, 2)) go25 = 1;
                    }
                    if (go25) {
                        cr_cmp_s(ctx, 0, (int32_t)R(19), 2);
                        if (CR_BIT(ctx, 0)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 2;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E13A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(19, R(19) - 2);
                        NV_R(18, R(18) + 2);
                    }
                }
                int out26 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    R(4) = R(1) + 9;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E13D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out26 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out26) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(19), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(18);
                R(5) = R(19);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E1418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            R(0) = gm_u8(R(1) + 112);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                int out27 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    gm_set_u8(R(1) + 8, R(24));
                    R(4) = R(1) + 8;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E1454u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out27 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out27) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            NV_R(17, R(17) + R(16));
            continue;
            break;
        }
        case 0x802E11B0u: {
            R(3) = R(27);
            R(4) = 1;
            BL(0x802E11BCu, hle___va_arg);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            R(3) = gm_u32(R(3) + 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(4) = 0;
                R(5) = 0 - 1;
                BL(0x802E11D8u, __msl_runtime_constraint_violation_s_802E4648);
                R(3) = 0 - 1;
                brk38 = 1;
                break;
            }
            R(0) = gm_u8(R(1) + 116);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 0, R(17));
                continue;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                gm_set_u16(R(3) + 0, R(17));
                continue;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 0, R(17));
                continue;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 4, R(17));
                { int32_t v_ = (int32_t)R(17); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                gm_set_u32(R(3) + 0, R(0));
                continue;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 0, R(17));
                continue;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 0, R(17));
                continue;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            if (!CR_BIT(ctx, 2)) continue;
            gm_set_u32(R(3) + 4, R(17));
            { int32_t v_ = (int32_t)R(17); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
            gm_set_u32(R(3) + 0, R(0));
            continue;
            break;
        }
        case 0x802E1268u: {
            R(3) = R(27);
            NV_R(18, R(1) + 128);
            R(4) = 1;
            BL(0x802E1278u, hle___va_arg);
            R(0) = gm_u32(R(3) + 0);
            NV_R(19, 1);
            gm_set_u8(R(1) + 128, R(0));
            R(0) = gm_u8(R(1) + 112);
            NV_R(16, R(19));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                R(3) = 32;
                if (CR_BIT(ctx, 2)) R(3) = 48;
                gm_set_u8(R(1) + 9, R(3));
                R(0) = gm_u8(R(18) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 43);
                int go28 = 0;
                if (CR_BIT(ctx, 2)) {
                    go28 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 45);
                    if (CR_BIT(ctx, 2)) {
                        go28 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
                        if (CR_BIT(ctx, 2)) go28 = 1;
                    }
                }
                if (go28) {
                    R(0) = (uint32_t)(int8_t)R(3);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 48);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 1;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E1344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(18, R(18) + 1);
                        NV_R(19, R(19) - 1);
                    }
                }
                R(0) = gm_u8(R(1) + 112);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(1) + 117);
                    cr_cmp_u(ctx, 0, R(0), 0x61u);
                    int go30 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go30 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x41u);
                        if (CR_BIT(ctx, 2)) go30 = 1;
                    }
                    if (go30) {
                        cr_cmp_s(ctx, 0, (int32_t)R(19), 2);
                        if (CR_BIT(ctx, 0)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 2;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E13A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(19, R(19) - 2);
                        NV_R(18, R(18) + 2);
                    }
                }
                int out31 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    R(4) = R(1) + 9;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E13D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out31 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out31) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(19), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(18);
                R(5) = R(19);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E1418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            R(0) = gm_u8(R(1) + 112);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                int out32 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    gm_set_u8(R(1) + 8, R(24));
                    R(4) = R(1) + 8;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E1454u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out32 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out32) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            NV_R(17, R(17) + R(16));
            continue;
            break;
        }
        case 0x802E1288u: {
            gm_set_u8(R(1) + 128, R(23));
            NV_R(18, R(1) + 128);
            NV_R(19, 1);
            R(0) = gm_u8(R(1) + 112);
            NV_R(16, R(19));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                R(3) = 32;
                if (CR_BIT(ctx, 2)) R(3) = 48;
                gm_set_u8(R(1) + 9, R(3));
                R(0) = gm_u8(R(18) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 43);
                int go33 = 0;
                if (CR_BIT(ctx, 2)) {
                    go33 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 45);
                    if (CR_BIT(ctx, 2)) {
                        go33 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
                        if (CR_BIT(ctx, 2)) go33 = 1;
                    }
                }
                if (go33) {
                    R(0) = (uint32_t)(int8_t)R(3);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 48);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 1;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E1344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(18, R(18) + 1);
                        NV_R(19, R(19) - 1);
                    }
                }
                R(0) = gm_u8(R(1) + 112);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(1) + 117);
                    cr_cmp_u(ctx, 0, R(0), 0x61u);
                    int go35 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go35 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x41u);
                        if (CR_BIT(ctx, 2)) go35 = 1;
                    }
                    if (go35) {
                        cr_cmp_s(ctx, 0, (int32_t)R(19), 2);
                        if (CR_BIT(ctx, 0)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        R(12) = R(25);
                        R(3) = R(26);
                        R(4) = R(18);
                        R(5) = 2;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x802E13A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0 - 1;
                            brk38 = 1;
                            break;
                        }
                        NV_R(19, R(19) - 2);
                        NV_R(18, R(18) + 2);
                    }
                }
                int out36 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    R(4) = R(1) + 9;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E13D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out36 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out36) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(19), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(18);
                R(5) = R(19);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E1418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            R(0) = gm_u8(R(1) + 112);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                int out37 = 0;
                for (;;) {
                    R(0) = gm_u32(R(1) + 120);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(12) = R(25);
                    R(3) = R(26);
                    gm_set_u8(R(1) + 8, R(24));
                    R(4) = R(1) + 8;
                    R(5) = 1;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x802E1454u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        out37 = 1;
                        break;
                    }
                    NV_R(16, R(16) + 1);
                }
                if (out37) {
                    R(3) = 0 - 1;
                    brk38 = 1;
                    break;
                }
            }
            NV_R(17, R(17) + R(16));
            continue;
            break;
        }
        case 0x802E1298u: {
            R(3) = R(16);
            BL(0x802E12A0u, strlen_802DC69C);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(5) = R(3);
            NV_R(17, R(17) + R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = R(25);
                R(3) = R(26);
                R(4) = R(16);
                ctx->ctr = R(12);
                { ctx->lr = 0x802E12C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0 - 1;
                    { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
                    return;
                }
            }
            R(3) = R(17);
            brk38 = 1;
            break;
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
        if (brk38) {
            break;
        }
    }
    { uint32_t ea_ = (uint32_t)(R(1) + 652); for (int i_ = 15; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
}

/* 0x802E14F4 __StringWrite - __StringWrite(ctx, text, n): sprintf's write callback - up to the space left copied into the buffer
   called by: fn_802E1664, snprintf, sprintf, vsnprintf */
static void msl_string_write(GM_CTX) {
    I2_FN(0x802E14F4u);
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 8);
    R(7) = gm_u32(R(3) + 4);
    R(0) = R(6) + R(5);
    cr_cmp_u(ctx, 0, R(0), R(7));
    NV_R(31, R(7) - R(6));
    if (!CR_BIT(ctx, 1)) NV_R(31, R(5));
    R(0) = gm_u32(R(3) + 0);
    R(5) = R(31);
    R(3) = R(0) + R(6);
    BL(0x802E1538u, hle_memcpy);
    R(0) = gm_u32(R(30) + 8);
    R(3) = 1;
    R(0) = R(0) + R(31);
    gm_set_u32(R(30) + 8, R(0));
}

/* 0x802E16E8 snprintf - snprintf(buffer, n, format, ...): __pformatter with __StringWrite, the string terminated within n
   called by: GetNodeCount__9daWmMap_cFi, asyncRoutine, fn_80087510, fn_800DEAD0, fn_800DF270, fn_800EE610, ... (60 in all) */
static void msl_snprintf(GM_CTX) {
    I2_FN(0x802E16E8u);
    NV_R(29, R(4));
    NV_R(28, R(3));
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
    R(12) = R(1) + 152;
    R(0) = R(1) + 8;
    NV_R(30, 0x3000000u);
    gm_set_u32(R(1) + 24, R(7));
    NV_R(31, 0);
    R(7) = R(1) + 116;
    gm_set_u32(R(1) + 20, R(6));
    R(6) = R(7);
    R(11) = 0x802E0000u;
    R(7) = 0;
    gm_set_u32(R(1) + 16, R(5));
    gm_set_u32(R(1) + 8, R(3));
    gm_set_u32(R(1) + 104, R(3));
    R(3) = FN___STRINGWRITE;
    gm_set_u32(R(1) + 12, R(4));
    gm_set_u32(R(1) + 108, R(4));
    R(4) = R(1) + 104;
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(10));
    gm_set_u32(R(1) + 116, R(30));
    gm_set_u32(R(1) + 120, R(12));
    gm_set_u32(R(1) + 124, R(0));
    gm_set_u32(R(1) + 112, R(31));
    BL(0x802E1794u, hle___pformatter);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(3), R(29));
        if (!CR_BIT(ctx, 0)) {
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(28) + R(29);
                gm_set_u8(R(4) - 1, R(31));
            }
        } else {
            gm_set_u8(R(28) + R(3), R(31));
        }
    }
}

/* 0x802E17DC sprintf - sprintf(buffer, format, ...): the same with no limit
   called by: __OSBootDol, fn_80077A00, fn_800814D0, fn_80087510, fn_8008DFF0, fn_8008EC90, ... (33 in all) */
static void msl_sprintf(GM_CTX) {
    I2_FN(0x802E17DCu);
    { uint32_t ea_ = (uint32_t)(R(1) + 140); for (int i_ = 27; i_ < 32; i_++, ea_ += 4) st32(base, ea_, ctx->r[i_]); }
    NV_R(27, R(3));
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
    R(12) = R(1) + 168;
    R(0) = R(1) + 8;
    NV_R(29, 0x2000000u);
    gm_set_u32(R(1) + 16, R(5));
    NV_R(30, 0 - 1);
    NV_R(31, 0);
    gm_set_u32(R(1) + 24, R(7));
    NV_R(28, R(1) + 116);
    R(11) = 0x802E0000u;
    R(5) = R(4);
    gm_set_u32(R(1) + 12, R(4));
    R(4) = R(1) + 104;
    R(7) = 0;
    gm_set_u32(R(1) + 20, R(6));
    R(6) = R(28);
    gm_set_u32(R(1) + 8, R(3));
    gm_set_u32(R(1) + 104, R(3));
    R(3) = FN___STRINGWRITE;
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(10));
    gm_set_u32(R(1) + 116, R(29));
    gm_set_u32(R(1) + 120, R(12));
    gm_set_u32(R(1) + 124, R(0));
    gm_set_u32(R(1) + 108, R(30));
    gm_set_u32(R(1) + 112, R(31));
    BL(0x802E1880u, hle___pformatter);
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(3), R(30));
        if (!CR_BIT(ctx, 0)) {
            gm_set_u8(R(27) - 2, R(31));
        } else {
            gm_set_u8(R(27) + R(3), R(31));
        }
    }
    { uint32_t ea_ = (uint32_t)(R(1) + 140); for (int i_ = 27; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
}

/* 0x802E18B0 fn_802E18B0 - __StringRead(ctx, c, action) (by use): strtol's character source over a string - next, unget, end
   called by: atoi */
static void msl_string_read(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 0);
        R(5) = gm_u8(R(4) + 0);
        R(0) = (uint32_t)(int8_t)R(5);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 0, R(0));
            R(3) = R(5);
        } else {
            R(0) = 1;
            gm_set_u32(R(3) + 4, R(0));
            R(3) = 0 - 1;
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(3) + 4, R(0));
            } else {
                R(5) = gm_u32(R(3) + 0);
                R(0) = R(5) - 1;
                gm_set_u32(R(3) + 0, R(0));
            }
            R(3) = R(4);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(3) + 4);
            } else {
                R(3) = 0;
            }
        }
    }
}

/* 0x802E1938 strcpy - strcpy(dst, src): word at a time when both are aligned alike
   called by: HideSelectCursor, ISFS_OpenLib, NANDInit, createEffect__Q23mEf8effect_cFPCci, double2hex, float2str, ... (29 in all) */
static void msl_strcpy(GM_CTX) {
    R(0) = R(3) & 0x3u;
    R(5) = R(4) & 0x3u;
    cr_cmp_u(ctx, 0, R(0), R(5));
    R(7) = R(3);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(4) + 0);
            gm_set_u8(R(3) + 0, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) return;
            { uint32_t a_ = R(5); R(0) = 0x3u - a_; ctx->xer_ca = 0x3u >= a_; }
            ctx->ctr = R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                for (;;) {
                    { uint32_t ea_ = R(4) + 1; R(0) = ld8(base, ea_); R(4) = ea_; }
                    { uint32_t ea_ = R(7) + 1; st8(base, ea_, R(0)); R(7) = ea_; }
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) return;
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
            R(7) = R(7) + 1;
            R(4) = R(4) + 1;
        }
        R(8) = gm_u32(R(4) + 0);
        R(5) = D_80808080;
        R(6) = R(8) + 0xFEFF0000u;
        R(6) = R(6) - 257;
        R(6) = R(6) & ~R(8);
        R(0) = R(6) &R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(7) = R(7) - 4;
            for (;;) {
                { uint32_t ea_ = R(7) + 4; st32(base, ea_, R(8)); R(7) = ea_; }
                { uint32_t ea_ = R(4) + 4; R(8) = ld32(base, ea_); R(4) = ea_; }
                R(6) = R(8) + 0xFEFF0000u;
                R(6) = R(6) - 257;
                R(6) = R(6) & ~R(8);
                R(0) = R(6) &R(5);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) break;
                GM_LOOP();
            }
            R(7) = R(7) + 4;
        }
    }
    R(0) = gm_u8(R(4) + 0);
    gm_set_u8(R(7) + 0, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        for (;;) {
            { uint32_t ea_ = R(4) + 1; R(0) = ld8(base, ea_); R(4) = ea_; }
            { uint32_t ea_ = R(7) + 1; st8(base, ea_, R(0)); R(7) = ea_; }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) return;
            GM_LOOP();
        }
    }
}

/* 0x802E19F8 strncpy - strncpy(dst, src, n): zero-padded to n
   called by: Attach__Q34nw4r3lyt19ArcResourceAccessorFPvPCc, BTA_DmSetDeviceName, BTM_SecAddDevice, BTM_SetLocalDeviceName, BTM_SetSecurityLevel, DVDLowInit, ... (82 in all) */
static void msl_strncpy(GM_CTX) {
    R(4) = R(4) - 1;
    R(6) = R(3) - 1;
    R(5) = R(5) + 1;
    for (;;) {
        { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
        CR0(ctx, R(5));
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        { uint32_t ea_ = R(4) + 1; R(0) = ld8(base, ea_); R(4) = ea_; }
        { uint32_t ea_ = R(6) + 1; st8(base, ea_, R(0)); R(6) = ea_; }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) break;
    }
    R(0) = 0;
    for (;;) {
        { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
        CR0(ctx, R(5));
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        { uint32_t ea_ = R(6) + 1; st8(base, ea_, R(0)); R(6) = ea_; }
    }
}

/* 0x802E1A3C _Z6strcatPKcS0_ - strcat(dst, src)
   called by: hle_fn_80175510, hle_fn_801D8E20, fn_802B78F0, gm_nw4r_g3d.c */
static void msl_strcat(GM_CTX) {
    R(4) = R(4) - 1;
    R(5) = R(3) - 1;
    for (;;) {
        { uint32_t ea_ = R(5) + 1; R(0) = ld8(base, ea_); R(5) = ea_; }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
    R(5) = R(5) - 1;
    for (;;) {
        { uint32_t ea_ = R(4) + 1; R(0) = ld8(base, ea_); R(4) = ea_; }
        { uint32_t ea_ = R(5) + 1; st8(base, ea_, R(0)); R(5) = ea_; }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
    }
}

/* 0x802E1A68 strncat - strncat(dst, src, n)
   called by: AreaLanguageFolder__8dGameComFPCcPc, fn_800C8BB0, fn_800C8CC0, fn_8010F0C0, fn_80275850, fn_80275A80, ... (33 in all) */
static void msl_strncat(GM_CTX) {
    R(4) = R(4) - 1;
    R(6) = R(3) - 1;
    for (;;) {
        { uint32_t ea_ = R(6) + 1; R(0) = ld8(base, ea_); R(6) = ea_; }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
    R(6) = R(6) - 1;
    R(5) = R(5) + 1;
    for (;;) {
        { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
        CR0(ctx, R(5));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(6) + 1, R(0));
            return;
        }
        GM_LOOP();
        { uint32_t ea_ = R(4) + 1; R(0) = ld8(base, ea_); R(4) = ea_; }
        { uint32_t ea_ = R(6) + 1; st8(base, ea_, R(0)); R(6) = ea_; }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(6) = R(6) - 1;
            R(0) = 0;
            gm_set_u8(R(6) + 1, R(0));
            return;
        }
    }
}

/* 0x802E1C10 strchr - strchr(s, c): the first c, or 0
   called by: __pformatter, hle_fn_80233570, gm_d_enemy_boss_effects.c, gm_d_koopalings.c, gm_d_player_parts.c, gm_da_wm_kinoko.c, ... (28 in all) */
static void msl_strchr(GM_CTX) {
    R(3) = R(3) - 1;
    R(0) = R(4) & 0xFFu;
    for (;;) {
        { uint32_t ea_ = R(3) + 1; R(4) = ld8(base, ea_); R(3) = ea_; }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (CR_BIT(ctx, 2)) return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) R(3) = 0;
}

/* 0x802E1CF4 fn_802E1CF4 - __strtoul(base, max width, read, ctx, count, negative, overflow) (by use): the scanner behind strtol / atoi
   called by: atoi */
static void msl_strtoul(GM_CTX) {
    I2_FN(0x802E1CF4u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    { uint32_t ea_ = (uint32_t)(R(1) + 20); for (int i_ = 17; i_ < 32; i_++, ea_ += 4) st32(base, ea_, ctx->r[i_]); }
    NV_R(27, 0);
    NV_R(17, R(3));
    NV_R(18, R(4));
    NV_R(19, R(5));
    NV_R(20, R(6));
    NV_R(21, R(7));
    NV_R(22, R(8));
    NV_R(23, R(9));
    NV_R(28, 1);
    NV_R(26, 0);
    NV_R(25, 0);
    NV_R(24, 0);
    gm_set_u32(R(9) + 0, R(27));
    gm_set_u32(R(8) + 0, R(27));
    if (CR_BIT(ctx, 0)) {
        NV_R(28, 64);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            NV_R(28, 64);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 36);
            if (CR_BIT(ctx, 1)) {
                NV_R(28, 64);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                if (!CR_BIT(ctx, 0)) {
                    R(12) = R(19);
                    R(3) = R(20);
                    R(4) = 0;
                    R(5) = 0;
                    ctx->ctr = R(12);
                    NV_R(27, 1);
                    { ctx->lr = 0x802E1D80u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = R(3);
                } else {
                    NV_R(28, 64);
                }
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0xFFFFFFFFu;
        NV_R(24, divwu(R(0), R(17)));
    }
    R(3) = 0x80350000u;
    NV_R(30, 1);
    NV_R(31, 0 - 1);
    NV_R(29, D_80350E30);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(18));
        if (CR_BIT(ctx, 1)) break;
        cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
        if (CR_BIT(ctx, 2)) break;
        R(0) = R(28) & 0x60u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(28), 1);
        if (CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(4), 0xFFu);
            R(0) = 1;
            if (!CR_BIT(ctx, 1)) R(0) = 0;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(29) + 56);
                R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                R(3) = gm_u32(R(3) + 8);
                R(0) = gm_u16(R(3) + R(0));
                R(0) = R(0) & 0x100u;
            } else {
                R(0) = 0;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 43);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 45);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = R(19);
                        R(3) = R(20);
                        R(4) = 0;
                        R(5) = 0;
                        ctx->ctr = R(12);
                        NV_R(27, R(27) + 1);
                        { ctx->lr = 0x802E1E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(4) = R(3);
                        gm_set_u32(R(22) + 0, R(30));
                    }
                } else {
                    R(12) = R(19);
                    R(3) = R(20);
                    R(4) = 0;
                    R(5) = 0;
                    ctx->ctr = R(12);
                    NV_R(27, R(27) + 1);
                    { ctx->lr = 0x802E1E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = R(3);
                }
                NV_R(28, 2);
            } else {
                R(12) = R(19);
                R(3) = R(20);
                R(4) = 0;
                R(5) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x802E1E28u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = R(3);
                NV_R(26, R(26) + 1);
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(28), 2);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                int go1 = 0;
                if (CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(17), 16);
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(28, 8);
                        continue;
                    }
                    go1 = 1;
                }
                if (go1) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 48);
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(28, 8);
                        continue;
                    }
                }
                R(12) = R(19);
                R(3) = R(20);
                NV_R(28, 4);
                R(4) = 0;
                R(5) = 0;
                ctx->ctr = R(12);
                NV_R(27, R(27) + 1);
                { ctx->lr = 0x802E1ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = R(3);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
                if (CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 88);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 120);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                            if (CR_BIT(ctx, 2)) NV_R(17, 8);
                            NV_R(28, 16);
                            continue;
                        }
                    }
                    R(12) = R(19);
                    R(3) = R(20);
                    NV_R(17, 16);
                    NV_R(28, 8);
                    R(4) = 0;
                    R(5) = 0;
                    ctx->ctr = R(12);
                    NV_R(27, R(27) + 1);
                    { ctx->lr = 0x802E1F10u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = R(3);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(28), 8);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(28), 16);
                        if (!CR_BIT(ctx, 2)) continue;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                    if (CR_BIT(ctx, 2)) NV_R(17, 10);
                    cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                    if (CR_BIT(ctx, 2)) NV_R(24, divwu(R(31), R(17)));
                    cr_cmp_u(ctx, 0, R(4), 0xFFu);
                    R(0) = 1;
                    if (!CR_BIT(ctx, 1)) R(0) = 0;
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(29) + 56);
                        R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                        R(3) = gm_u32(R(3) + 8);
                        R(0) = gm_u16(R(3) + R(0));
                        R(0) = R(0) & 0x8u;
                    } else {
                        R(0) = 0;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        cr_cmp_u(ctx, 0, R(4), 0xFFu);
                        R(0) = 1;
                        if (!CR_BIT(ctx, 1)) R(0) = 0;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(29) + 56);
                            R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                            R(3) = gm_u32(R(3) + 8);
                            R(0) = gm_u16(R(3) + R(0));
                            R(0) = R(0) & 0x1u;
                        } else {
                            R(0) = 0;
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        int go2 = 0;
                        if (CR_BIT(ctx, 2)) {
                            go2 = 1;
                        } else {
                            cr_cmp_u(ctx, 0, R(4), 0xFFu);
                            R(0) = 1;
                            if (!CR_BIT(ctx, 1)) R(0) = 0;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(29) + 56);
                                R(3) = gm_u32(R(3) + 12);
                                R(3) = gm_u8(R(3) + R(4));
                            } else {
                                R(3) = R(4);
                            }
                            R(0) = R(3) - 55;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(17));
                            if (CR_BIT(ctx, 0)) {
                                cr_cmp_u(ctx, 0, R(4), 0xFFu);
                                R(0) = 1;
                                if (!CR_BIT(ctx, 1)) R(0) = 0;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(R(29) + 56);
                                    R(3) = gm_u32(R(3) + 12);
                                    R(4) = gm_u8(R(3) + R(4));
                                }
                                R(4) = R(4) - 55;
                            } else {
                                go2 = 1;
                            }
                        }
                        if (go2) {
                            cr_cmp_s(ctx, 0, (int32_t)R(28), 16);
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(28, 64);
                                continue;
                            }
                            NV_R(28, 32);
                            continue;
                        }
                    } else {
                        R(4) = R(4) - 48;
                        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(17));
                        if (!CR_BIT(ctx, 0)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(28), 16);
                            NV_R(28, 64);
                            if (CR_BIT(ctx, 2)) NV_R(28, 32);
                            R(4) = R(4) + 48;
                            continue;
                        }
                    }
                    cr_cmp_u(ctx, 0, R(25), R(24));
                    if (CR_BIT(ctx, 1)) gm_set_u32(R(23) + 0, R(30));
                    NV_R(25, (int32_t)R(25) * (int32_t)R(17));
                    { uint32_t a_ = R(25); R(0) = 0xFFFFFFFFu - a_; ctx->xer_ca = 0xFFFFFFFFu >= a_; }
                    cr_cmp_u(ctx, 0, R(4), R(0));
                    if (CR_BIT(ctx, 1)) gm_set_u32(R(23) + 0, R(30));
                    R(12) = R(19);
                    NV_R(25, R(25) + R(4));
                    R(3) = R(20);
                    NV_R(28, 16);
                    R(4) = 0;
                    R(5) = 0;
                    ctx->ctr = R(12);
                    NV_R(27, R(27) + 1);
                    { ctx->lr = 0x802E20A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = R(3);
                }
            }
        }
    }
    R(0) = R(28) & 0x34u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27) + R(26);
        R(0) = R(3) - 1;
        gm_set_u32(R(21) + 0, R(0));
    } else {
        NV_R(25, 0);
        gm_set_u32(R(21) + 0, R(25));
    }
    R(12) = R(19);
    R(3) = R(20);
    R(5) = 1;
    ctx->ctr = R(12);
    { ctx->lr = 0x802E20F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(25);
    { uint32_t ea_ = (uint32_t)(R(1) + 20); for (int i_ = 17; i_ < 32; i_++, ea_ += 4) ctx->r[i_] = ld32(base, ea_); }
}

/* 0x802E2108 atoi - atoi(s): __strtoul over the string, the sign and the overflow clamp applied
   called by: GetCourseNoFromPointName__6dWmLibFPCc, asyncRoutine, fn_800F3E80, rel:d_basesNP@808DD6B4, rel:d_basesNP@808E1E94, rel:d_basesNP@808E21E8, ... (30 in all) */
static void msl_atoi(GM_CTX) {
    I2_FN(0x802E2108u);
    R(0) = 0;
    R(5) = FN_802E18B0;
    R(6) = R(1) + 24;
    NV_R(31, 0x80000000u);
    R(4) = R(31) - 1;
    R(7) = R(1) + 8;
    gm_set_u32(R(1) + 24, R(3));
    R(8) = R(1) + 12;
    R(9) = R(1) + 16;
    R(3) = 10;
    gm_set_u32(R(1) + 28, R(0));
    BL(0x802E214Cu, hle_fn_802E1CF4);
    R(0) = gm_u32(R(1) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(1) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        int go1 = 0;
        if (!CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            R(0) = R(31) - 1;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 1)) go1 = 1;
        }
        if (go1) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            int go2 = 0;
            if (CR_BIT(ctx, 2)) {
                go2 = 1;
            } else {
                R(0) = 0x80000000u;
                cr_cmp_u(ctx, 0, R(3), R(0));
                if (!CR_BIT(ctx, 1)) go2 = 1;
            }
            if (go2) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (!CR_BIT(ctx, 2)) R(3) = (uint32_t)-(int32_t)R(3);
                return;
            }
        }
    }
    R(5) = gm_u32(R(1) + 12);
    R(0) = 34;
    R(3) = 0x80000000u;
    gm_set_u32(D_8042AFE8, R(0));
    R(4) = (uint32_t)-(int32_t)R(5);
    R(0) = R(3) - 1;
    R(3) = R(4) |R(5);
    R(3) = rotl32(R(3), 1) & 0x1u;
    R(3) = R(3) + R(0);
}

/* 0x802E441C wcslen - wcslen(s)
   called by: fn_800CDDF0, fn_800E69C0[hooked], fn_800E6A90[hooked], fn_800E6B50[hooked], fn_800E6BE0[hooked], fn_800E6CE0[hooked], ... (25 in all) */
static void msl_wcslen(GM_CTX) {
    R(4) = R(3) - 2;
    R(3) = 0 - 1;
    for (;;) {
        { uint32_t ea_ = R(4) + 2; R(0) = ld16(base, ea_); R(4) = ea_; }
        R(3) = R(3) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
    }
}

/* 0x802E4454 fn_802E4454 - wcsncpy(dst, src, n) (by use): zero-padded to n
   called by: fn_801DAFA0 */
static void msl_wcsncpy(GM_CTX) {
    R(4) = R(4) - 2;
    R(6) = R(3) - 2;
    R(5) = R(5) + 1;
    for (;;) {
        { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
        CR0(ctx, R(5));
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        { uint32_t ea_ = R(4) + 2; R(0) = ld16(base, ea_); R(4) = ea_; }
        { uint32_t ea_ = R(6) + 2; st16(base, ea_, R(0)); R(6) = ea_; }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) break;
    }
    R(0) = 0;
    for (;;) {
        { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
        CR0(ctx, R(5));
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        { uint32_t ea_ = R(6) + 2; st16(base, ea_, R(0)); R(6) = ea_; }
    }
}

/* 0x802E4498 fn_802E4498 - wcscmp(a, b) (by use)
   called by: fn_801DAFA0 */
static void msl_wcscmp(GM_CTX) {
    R(5) = R(3) - 2;
    R(4) = R(4) - 2;
    for (;;) {
        { uint32_t ea_ = R(5) + 2; R(3) = ld16(base, ea_); R(5) = ea_; }
        { uint32_t ea_ = R(4) + 2; R(0) = ld16(base, ea_); R(4) = ea_; }
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) - R(0);
            return;
        }
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
}


/* ================================================================== MSL's libm (fdlibm): bit-exact - the PowerPC code's floating-point operations in its order, nothing from the PC's libm (0x802E4660-0x802E886C) */

/* 0x802E46A0 fn_802E46A0 - __ieee754_acos(x) (fdlibm e_acos, by use)
   called by: fn_802E8608 */
static void m_ieee754_acos(GM_CTX) {
    I2_FN(0x802E46A0u);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(0) = 0x3FF00000u;
    R(4) = gm_u32(R(1) + 8);
    R(3) = R(4) & 0x7FFFFFFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0x3FE00000u;
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 0)) {
                { uint32_t ea_ = (uint32_t)(D_1); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_5); ctx->f[0].u = ld64(base, ea_); }
                F(1) = F(2) - F(1);
                F(31) = F(0) * F(1);
                FMR(1, 31);
                BL(0x802E489Cu, hle_fn_802E8868);
                { uint32_t ea_ = (uint32_t)(D_3_47933eM05); ctx->f[2].u = ld64(base, ea_); }
                R(0) = 0;
                { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[1].u); }
                F(4) = F(2) * F(31);
                { uint32_t ea_ = (uint32_t)(D_0_0770382); ctx->f[0].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_000791535); ctx->f[3].u = ld64(base, ea_); }
                F(2) = F(0) * F(31);
                { uint32_t ea_ = (uint32_t)(D_M0_688284); ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 20, R(0));
                F(3) = F(3) + F(4);
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[11].u = ld64(base, ea_); }
                F(0) = F(0) + F(2);
                F(10) = F(11) * F(11);
                { uint32_t ea_ = (uint32_t)(D_M0_0400555); ctx->f[6].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_201213); ctx->f[8].u = ld64(base, ea_); }
                F(2) = F(31) * F(3);
                { uint32_t ea_ = (uint32_t)(D_2_02095); ctx->f[4].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_M0_325566); ctx->f[7].u = ld64(base, ea_); }
                F(5) = F(31) * F(0);
                { uint32_t ea_ = (uint32_t)(D_M2_40339); ctx->f[3].u = ld64(base, ea_); }
                F(0) = F(6) + F(2);
                { uint32_t ea_ = (uint32_t)(D_0_166667); ctx->f[6].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_1); ctx->f[2].u = ld64(base, ea_); }
                F(10) = F(31) - F(10);
                F(9) = F(31) * F(0);
                { uint32_t ea_ = (uint32_t)(D_2); ctx->f[0].u = ld64(base, ea_); }
                F(4) = F(4) + F(5);
                F(5) = F(8) + F(9);
                F(4) = F(31) * F(4);
                F(5) = F(31) * F(5);
                F(3) = F(3) + F(4);
                F(8) = F(1) + F(11);
                F(4) = F(7) + F(5);
                F(3) = F(31) * F(3);
                F(4) = F(31) * F(4);
                F(3) = F(2) + F(3);
                F(5) = F(10) / F(8);
                F(2) = F(6) + F(4);
                F(2) = F(31) * F(2);
                F(2) = F(2) / F(3);
                F(1) = F(2) * F(1);
                F(1) = F(5) + F(1);
                F(1) = F(11) + F(1);
                F(1) = F(0) * F(1);
            } else {
                { uint32_t ea_ = (uint32_t)(D_1); ctx->f[11].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_5); ctx->f[0].u = ld64(base, ea_); }
                F(1) = F(11) + F(1);
                { uint32_t ea_ = (uint32_t)(D_3_47933eM05); ctx->f[4].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_000791535); ctx->f[9].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_M0_688284); ctx->f[3].u = ld64(base, ea_); }
                F(1) = F(0) * F(1);
                { uint32_t ea_ = (uint32_t)(D_0_0770382); ctx->f[0].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_M0_0400555); ctx->f[8].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_2_02095); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_201213); ctx->f[7].u = ld64(base, ea_); }
                F(10) = F(4) * F(1);
                { uint32_t ea_ = (uint32_t)(D_M0_325566); ctx->f[6].u = ld64(base, ea_); }
                F(4) = F(0) * F(1);
                { uint32_t ea_ = (uint32_t)(D_M2_40339); ctx->f[0].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_166667); ctx->f[5].u = ld64(base, ea_); }
                F(9) = F(9) + F(10);
                F(3) = F(3) + F(4);
                F(4) = F(1) * F(9);
                F(3) = F(1) * F(3);
                F(4) = F(8) + F(4);
                F(2) = F(2) + F(3);
                F(3) = F(1) * F(4);
                F(2) = F(1) * F(2);
                F(3) = F(7) + F(3);
                F(0) = F(0) + F(2);
                F(2) = F(1) * F(3);
                F(0) = F(1) * F(0);
                F(2) = F(6) + F(2);
                F(30) = F(11) + F(0);
                F(0) = F(1) * F(2);
                F(0) = F(5) + F(0);
                F(31) = F(1) * F(0);
                BL(0x802E485Cu, hle_fn_802E8868);
                F(4) = F(31) / F(30);
                { uint32_t ea_ = (uint32_t)(D_6_12323eM17); ctx->f[3].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_2); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_3_14159); ctx->f[0].u = ld64(base, ea_); }
                F(4) = F(4) * F(1);
                F(3) = F(4) - F(3);
                F(1) = F(1) + F(3);
                F(1) = F(2) * F(1);
                F(1) = F(0) - F(1);
            }
        } else {
            R(0) = 0x3C600000u;
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
            if (CR_BIT(ctx, 1)) {
                F(12) = F(1) * F(1);
                { uint32_t ea_ = (uint32_t)(D_3_47933eM05); ctx->f[0].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_0770382); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_000791535); ctx->f[3].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_M0_0400555); ctx->f[10].u = ld64(base, ea_); }
                F(4) = F(0) * F(12);
                { uint32_t ea_ = (uint32_t)(D_M0_688284); ctx->f[0].u = ld64(base, ea_); }
                F(2) = F(2) * F(12);
                { uint32_t ea_ = (uint32_t)(D_2_02095); ctx->f[5].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_201213); ctx->f[9].u = ld64(base, ea_); }
                F(3) = F(3) + F(4);
                { uint32_t ea_ = (uint32_t)(D_M2_40339); ctx->f[4].u = ld64(base, ea_); }
                F(0) = F(0) + F(2);
                F(11) = F(12) * F(3);
                { uint32_t ea_ = (uint32_t)(D_M0_325566); ctx->f[8].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_1); ctx->f[3].u = ld64(base, ea_); }
                F(6) = F(12) * F(0);
                { uint32_t ea_ = (uint32_t)(D_0_166667); ctx->f[7].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_6_12323eM17); ctx->f[2].u = ld64(base, ea_); }
                F(10) = F(10) + F(11);
                { uint32_t ea_ = (uint32_t)(D_1_5708); ctx->f[0].u = ld64(base, ea_); }
                F(5) = F(5) + F(6);
                F(6) = F(12) * F(10);
                F(5) = F(12) * F(5);
                F(6) = F(9) + F(6);
                F(4) = F(4) + F(5);
                F(5) = F(12) * F(6);
                F(4) = F(12) * F(4);
                F(5) = F(8) + F(5);
                F(4) = F(3) + F(4);
                F(3) = F(12) * F(5);
                F(3) = F(7) + F(3);
                F(3) = F(12) * F(3);
                F(3) = F(3) / F(4);
                F(3) = F(1) * F(3);
                F(2) = F(2) - F(3);
                F(1) = F(1) - F(2);
                F(1) = F(0) - F(1);
            } else {
                { uint32_t ea_ = (uint32_t)(D_1_5708); ctx->f[1].u = ld64(base, ea_); }
            }
        }
    } else {
        R(0) = gm_u32(R(1) + 12);
        R(3) = R(3) + 0xC0100000u;
        R(0) = R(3) |R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(0) = 33;
            gm_set_u32(D_8042AFE8, R(0));
            LFS(1, D_80429BB8);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 1)) {
                { uint32_t ea_ = (uint32_t)(D_3_14159); ctx->f[1].u = ld64(base, ea_); }
            } else {
                { uint32_t ea_ = (uint32_t)(D_0); ctx->f[1].u = ld64(base, ea_); }
            }
        }
    }
}

/* 0x802E4E5C fn_802E4E5C - __ieee754_fmod(x, y) (fdlibm e_fmod, by use)
   called by: fmod, gm_nw4r_g3d.c */
static void m_ieee754_fmod(GM_CTX) {
    GM_FN(0x802E4E5Cu);   /* (no LR saved: r0 stays as the body leaves it) */
    { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[2].u); }
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(0) = gm_u32(R(1) + 16);
    R(7) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 20);
    R(0) = R(0) & 0x7FFFFFFFu;
    R(4) = R(7) & 0x80000000u;
    R(5) = gm_u32(R(1) + 12);
    R(3) = R(0) |R(6);
    CR0(ctx, R(3));
    R(8) = R(7) ^R(4);
    if (!CR_BIT(ctx, 2)) {
        R(7) = 0x7FF00000u;
        cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(7));
        if (CR_BIT(ctx, 0)) {
            R(3) = (uint32_t)-(int32_t)R(6);
            R(3) = R(6) |R(3);
            R(3) = rotl32(R(3), 1) & 0x1u;
            R(3) = R(0) |R(3);
            cr_cmp_u(ctx, 0, R(3), R(7));
            if (!CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(0));
                if (!CR_BIT(ctx, 1)) {
                    if (CR_BIT(ctx, 0)) return;
                    cr_cmp_u(ctx, 0, R(5), R(6));
                    if (CR_BIT(ctx, 0)) return;
                    if (CR_BIT(ctx, 2)) {
                        R(0) = rotl32(R(4), 4) & 0x8u;
                        R(3) = D_802FDFF0;
                        { uint32_t ea_ = (uint32_t)(R(3) + R(0)); ctx->f[1].u = ld64(base, ea_); }
                        return;
                    }
                }
                R(3) = 0x100000u;
                cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(3));
                if (!CR_BIT(ctx, 0)) {
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(3) = (uint32_t)(v_ >> 20); }
                    R(11) = R(3) - 1023;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = rotl32(R(8), 11) & 0xFFFFF800u;
                        R(11) = 0 - 1022;
                        for (;;) {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 1)) break;
                            GM_LOOP();
                            R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                            R(11) = R(11) - 1;
                        }
                    } else {
                        R(3) = R(5);
                        R(11) = 0 - 1043;
                        for (;;) {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 1)) break;
                            GM_LOOP();
                            R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                            R(11) = R(11) - 1;
                        }
                    }
                }
                R(3) = 0x100000u;
                cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
                if (!CR_BIT(ctx, 0)) {
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(3) = (uint32_t)(v_ >> 20); }
                    R(3) = R(3) - 1023;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(7) = rotl32(R(0), 11) & 0xFFFFF800u;
                        R(3) = 0 - 1022;
                        for (;;) {
                            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                            if (!CR_BIT(ctx, 1)) break;
                            GM_LOOP();
                            R(7) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                            R(3) = R(3) - 1;
                        }
                    } else {
                        R(7) = R(6);
                        R(3) = 0 - 1043;
                        for (;;) {
                            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                            if (!CR_BIT(ctx, 1)) break;
                            GM_LOOP();
                            R(7) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                            R(3) = R(3) - 1;
                        }
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(11), -1022);
                if (CR_BIT(ctx, 0)) {
                    { uint32_t a_ = R(11); R(9) = 0xFFFFFC02u - a_; ctx->xer_ca = 0xFFFFFC02u >= a_; }
                    cr_cmp_s(ctx, 0, (int32_t)R(9), 31);
                    if (CR_BIT(ctx, 1)) {
                        R(7) = R(9) - 32;
                        { uint32_t s_ = R(7) & 63; R(9) = s_ > 31 ? 0 : R(5) << s_; }
                        R(5) = 0;
                    } else {
                        { uint32_t a_ = R(9); R(7) = 0x20u - a_; ctx->xer_ca = 0x20u >= a_; }
                        { uint32_t s_ = R(9) & 63; R(8) = s_ > 31 ? 0 : R(8) << s_; }
                        { uint32_t s_ = R(7) & 63; R(7) = s_ > 31 ? 0 : R(5) >> s_; }
                        { uint32_t s_ = R(9) & 63; R(5) = s_ > 31 ? 0 : R(5) << s_; }
                        R(9) = R(8) |R(7);
                    }
                } else {
                    R(7) = R(8) & 0xFFFFFu;
                    R(9) = R(7) | 0x100000u;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(3), -1022);
                if (CR_BIT(ctx, 0)) {
                    { uint32_t a_ = R(3); R(10) = 0xFFFFFC02u - a_; ctx->xer_ca = 0xFFFFFC02u >= a_; }
                    cr_cmp_s(ctx, 0, (int32_t)R(10), 31);
                    if (CR_BIT(ctx, 1)) {
                        R(0) = R(10) - 32;
                        { uint32_t s_ = R(0) & 63; R(10) = s_ > 31 ? 0 : R(6) << s_; }
                        R(6) = 0;
                    } else {
                        { uint32_t a_ = R(10); R(7) = 0x20u - a_; ctx->xer_ca = 0x20u >= a_; }
                        { uint32_t s_ = R(10) & 63; R(8) = s_ > 31 ? 0 : R(0) << s_; }
                        { uint32_t s_ = R(7) & 63; R(0) = s_ > 31 ? 0 : R(6) >> s_; }
                        { uint32_t s_ = R(10) & 63; R(6) = s_ > 31 ? 0 : R(6) << s_; }
                        R(10) = R(8) |R(0);
                    }
                } else {
                    R(0) = R(0) & 0xFFFFFu;
                    R(10) = R(0) | 0x100000u;
                }
                R(7) = R(11) - R(3);
                CR0(ctx, R(7));
                R(11) = R(7) + 2;
                { uint32_t s_ = R(11) & 63; R(8) = s_ > 31 ? 0 : R(6) >> s_; }
                ctx->ctr = R(7);
                if (!CR_BIT(ctx, 2)) {
                    for (;;) {
                        R(7) = R(9) - R(10);
                        CR0(ctx, R(7));
                        R(12) = R(5) - R(6);
                        if (CR_BIT(ctx, 2)) {
                            { uint32_t s_ = R(11) & 63; R(0) = s_ > 31 ? 0 : R(5) >> s_; }
                            cr_cmp_u(ctx, 0, R(0), R(8));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = rotl32(R(4), 4) & 0x8u;
                                R(3) = D_802FDFF0;
                                { uint32_t ea_ = (uint32_t)(R(3) + R(0)); ctx->f[1].u = ld64(base, ea_); }
                                return;
                            }
                        }
                        cr_cmp_u(ctx, 0, R(5), R(6));
                        if (CR_BIT(ctx, 0)) R(7) = R(7) - 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                        if (!CR_BIT(ctx, 0)) {
                            R(0) = R(7) |R(12);
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = rotl32(R(4), 4) & 0x8u;
                                R(3) = D_802FDFF0;
                                { uint32_t ea_ = (uint32_t)(R(3) + R(0)); ctx->f[1].u = ld64(base, ea_); }
                                return;
                            }
                            R(5) = rotl32(R(12), 1) & 0x1u;
                            R(0) = rotl32(R(7), 1) & 0xFFFFFFFEu;
                            R(9) = R(5) + R(0);
                            R(5) = rotl32(R(12), 1) & 0xFFFFFFFEu;
                        } else {
                            R(7) = rotl32(R(5), 1) & 0x1u;
                            R(0) = rotl32(R(9), 1) & 0xFFFFFFFEu;
                            R(9) = R(7) + R(0);
                            R(5) = R(5) + R(5);
                        }
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
                R(7) = R(9) - R(10);
                CR0(ctx, R(7));
                R(10) = R(5) - R(6);
                if (CR_BIT(ctx, 2)) {
                    { uint32_t s_ = R(11) & 63; R(0) = s_ > 31 ? 0 : R(5) >> s_; }
                    cr_cmp_u(ctx, 0, R(0), R(8));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = rotl32(R(4), 4) & 0x8u;
                        R(3) = D_802FDFF0;
                        { uint32_t ea_ = (uint32_t)(R(3) + R(0)); ctx->f[1].u = ld64(base, ea_); }
                        return;
                    }
                }
                cr_cmp_u(ctx, 0, R(5), R(6));
                if (CR_BIT(ctx, 0)) R(7) = R(7) - 1;
                cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                if (!CR_BIT(ctx, 0)) {
                    R(9) = R(7);
                    R(5) = R(10);
                }
                R(0) = R(9) |R(5);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 0x100000u;
                    for (;;) {
                        cr_cmp_s(ctx, 0, (int32_t)R(9), (int32_t)R(0));
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                        R(7) = rotl32(R(5), 1) & 0x1u;
                        R(6) = rotl32(R(9), 1) & 0xFFFFFFFEu;
                        R(9) = R(7) + R(6);
                        R(5) = R(5) + R(5);
                        R(3) = R(3) - 1;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), -1022);
                    if (CR_BIT(ctx, 0)) {
                        { uint32_t a_ = R(3); R(6) = 0xFFFFFC02u - a_; ctx->xer_ca = 0xFFFFFC02u >= a_; }
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 20);
                        if (CR_BIT(ctx, 1)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(6), 31);
                            if (CR_BIT(ctx, 1)) {
                                R(0) = R(6) - 32;
                                { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(9); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(3) = res_; }
                                R(9) = R(4);
                            } else {
                                { uint32_t a_ = R(6); R(3) = 0x20u - a_; ctx->xer_ca = 0x20u >= a_; }
                                { uint32_t s_ = R(6) & 63; R(0) = s_ > 31 ? 0 : R(5) >> s_; }
                                { uint32_t s_ = R(3) & 63; R(3) = s_ > 31 ? 0 : R(9) << s_; }
                                R(9) = R(4);
                                R(3) = R(3) |R(0);
                            }
                        } else {
                            { uint32_t a_ = R(6); R(0) = 0x20u - a_; ctx->xer_ca = 0x20u >= a_; }
                            { uint32_t s_ = R(6) & 63; R(3) = s_ > 31 ? 0 : R(5) >> s_; }
                            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(9) << s_; }
                            { uint32_t s_ = R(6) & 63; int32_t v_ = (int32_t)R(9); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(9) = res_; }
                            R(3) = R(3) |R(0);
                        }
                        R(0) = R(9) |R(4);
                        gm_set_u32(R(1) + 8, R(0));
                        gm_set_u32(R(1) + 12, R(3));
                    } else {
                        R(0) = R(3) + 1023;
                        R(3) = R(9) + 0xFFF00000u;
                        R(0) = rotl32(R(0), 20) & 0xFFF00000u;
                        gm_set_u32(R(1) + 12, R(5));
                        R(0) = R(3) |R(0);
                        R(0) = R(0) |R(4);
                        gm_set_u32(R(1) + 8, R(0));
                    }
                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                } else {
                    R(0) = rotl32(R(4), 4) & 0x8u;
                    R(3) = D_802FDFF0;
                    { uint32_t ea_ = (uint32_t)(R(3) + R(0)); ctx->f[1].u = ld64(base, ea_); }
                }
                return;
            }
        }
    }
    F(0) = F(1) * F(2);
    F(1) = F(0) / F(0);
}

/* 0x802E55A4 fn_802E55A4 - __ieee754_pow(x, y) (fdlibm e_pow, by use)
   called by: fn_802E861C */
static void m_ieee754_pow(GM_CTX) {
    I2_FN(0x802E55A4u);
    { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[2].u); }
    R(3) = D_802FE000;
    R(5) = gm_u32(R(1) + 16);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(11) = gm_u32(R(1) + 20);
    R(7) = R(5) & 0x7FFFFFFFu;
    R(9) = gm_u32(R(1) + 8);
    R(0) = R(7) |R(11);
    CR0(ctx, R(0));
    R(10) = gm_u32(R(1) + 12);
    R(6) = R(9) & 0x7FFFFFFFu;
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0x7FF00000u;
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
        if (!CR_BIT(ctx, 1)) {
            R(0) = R(6) + 0x80100000u;
            cr_cmp_u(ctx, 0, R(0), 0x0u);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(10), 0);
                if (!CR_BIT(ctx, 2)) {
                    F(1) = F(1) + F(2);
                    return;
                }
            }
            R(0) = 0x7FF00000u;
            cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
            if (!CR_BIT(ctx, 1)) {
                R(0) = R(7) + 0x80100000u;
                cr_cmp_u(ctx, 0, R(0), 0x0u);
                if (CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
                    if (!CR_BIT(ctx, 2)) {
                        F(1) = F(1) + F(2);
                        return;
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
                R(4) = 0;
                if (CR_BIT(ctx, 0)) {
                    R(0) = 0x43400000u;
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = 0x3FF00000u;
                        cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
                        if (!CR_BIT(ctx, 0)) {
                            { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(8) = (uint32_t)(v_ >> 20); }
                            R(0) = R(8) - 1023;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
                            if (!CR_BIT(ctx, 1)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
                                if (CR_BIT(ctx, 2)) {
                                    { uint32_t a_ = R(0); R(0) = 0x14u - a_; ctx->xer_ca = 0x14u >= a_; }
                                    { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(7); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(8) = res_; }
                                    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(8) << s_; }
                                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = R(8) & 0x1u;
                                        { uint32_t a_ = R(0); R(4) = 0x2u - a_; ctx->xer_ca = 0x2u >= a_; }
                                    }
                                }
                            } else {
                                { uint32_t a_ = R(0); R(0) = 0x34u - a_; ctx->xer_ca = 0x34u >= a_; }
                                { uint32_t s_ = R(0) & 63; R(8) = s_ > 31 ? 0 : R(11) >> s_; }
                                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(8) << s_; }
                                cr_cmp_u(ctx, 0, R(11), R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = R(8) & 0x1u;
                                    { uint32_t a_ = R(0); R(4) = 0x2u - a_; ctx->xer_ca = 0x2u >= a_; }
                                }
                            }
                        }
                    } else {
                        R(4) = 2;
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(7) + 0x80100000u;
                    cr_cmp_u(ctx, 0, R(0), 0x0u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = R(6) + 0xC0100000u;
                        R(0) = R(0) |R(10);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 0x3FF00000u;
                            cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                            if (CR_BIT(ctx, 0)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                                if (!CR_BIT(ctx, 0)) {
                                    { uint32_t ea_ = (uint32_t)(D_0_F8D0); ctx->f[1].u = ld64(base, ea_); }
                                } else {
                                    ctx->f[1].u = ctx->f[2].u ^ 0x8000000000000000ull;
                                }
                            } else {
                                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                                if (CR_BIT(ctx, 0)) {
                                    { uint32_t ea_ = (uint32_t)(D_0_F8D0); ctx->f[1].u = ld64(base, ea_); }
                                } else {
                                    FMR(1, 2);
                                }
                            }
                        } else {
                            F(1) = F(2) - F(2);
                        }
                        return;
                    }
                    R(0) = R(7) + 0xC0100000u;
                    cr_cmp_u(ctx, 0, R(0), 0x0u);
                    if (CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                        if (CR_BIT(ctx, 0)) {
                            { uint32_t ea_ = (uint32_t)(D_1_F8C8); ctx->f[0].u = ld64(base, ea_); }
                            F(1) = F(0) / F(1);
                        }
                        return;
                    }
                    R(0) = R(5) + 0xC0000000u;
                    cr_cmp_u(ctx, 0, R(0), 0x0u);
                    if (CR_BIT(ctx, 2)) {
                        F(1) = F(1) * F(1);
                        return;
                    }
                    R(0) = R(5) + 0xC0200000u;
                    cr_cmp_u(ctx, 0, R(0), 0x0u);
                    if (CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
                        if (!CR_BIT(ctx, 0)) {
                            BL(0x802E5790u, hle_fn_802E8868);
                            return;
                        }
                    }
                }
                ctx->f[0].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_cmp_s(ctx, 0, (int32_t)R(10), 0);
                { uint32_t ea_ = (uint32_t)(R(1) + 72); st64(base, ea_, ctx->f[0].u); }
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(6) + 0x80100000u;
                    cr_cmp_u(ctx, 0, R(0), 0x0u);
                    int go1 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                        if (CR_BIT(ctx, 2)) {
                            go1 = 1;
                        } else {
                            R(0) = R(6) + 0xC0100000u;
                            cr_cmp_u(ctx, 0, R(0), 0x0u);
                            if (CR_BIT(ctx, 2)) go1 = 1;
                        }
                    }
                    if (go1) {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                        if (CR_BIT(ctx, 0)) {
                            { uint32_t ea_ = (uint32_t)(D_1_F8C8); ctx->f[1].u = ld64(base, ea_); }
                            F(0) = F(1) / F(0);
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
                        if (CR_BIT(ctx, 0)) {
                            R(0) = R(6) + 0xC0100000u;
                            R(0) = R(0) |R(4);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                                if (CR_BIT(ctx, 2)) ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                            } else {
                                F(0) = F(0) - F(0);
                                F(0) = F(0) / F(0);
                            }
                        }
                        FMR(1, 0);
                        return;
                    }
                }
                { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(8) = (uint32_t)(v_ >> 31); }
                R(0) = R(8) + 1;
                R(8) = R(0) |R(4);
                CR0(ctx, R(8));
                if (!CR_BIT(ctx, 2)) {
                    R(8) = 0x41E00000u;
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(8));
                    if (!CR_BIT(ctx, 1)) {
                        R(5) = 0x100000u;
                        R(11) = 0;
                        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(5));
                        if (CR_BIT(ctx, 0)) {
                            { uint32_t ea_ = (uint32_t)(D_9_0072e15); ctx->f[1].u = ld64(base, ea_); }
                            R(11) = 0 - 53;
                            F(0) = F(0) * F(1);
                            { uint32_t ea_ = (uint32_t)(R(1) + 72); st64(base, ea_, ctx->f[0].u); }
                            R(6) = gm_u32(R(1) + 72);
                        }
                        R(5) = 0x40000u;
                        R(8) = R(6) & 0xFFFFFu;
                        R(5) = R(5) - 26482;
                        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(6) = (uint32_t)(v_ >> 20); }
                        cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(5));
                        R(7) = R(8) | 0x3FF00000u;
                        R(5) = R(11) + R(6);
                        R(11) = R(5) - 1023;
                        if (CR_BIT(ctx, 1)) {
                            R(5) = 0xC0000u;
                            R(5) = R(5) - 18822;
                            cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(5));
                            if (!CR_BIT(ctx, 0)) {
                                R(7) = R(7) + 0xFFF00000u;
                                R(6) = 0;
                                R(11) = R(11) + 1;
                            } else {
                                R(6) = 1;
                            }
                        } else {
                            R(6) = 0;
                        }
                        gm_set_u32(R(1) + 72, R(7));
                        { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(9) = (uint32_t)(v_ >> 1); }
                        R(10) = rotl32(R(6), 3) & 0xFFFFFFF8u;
                        R(5) = D_802FE000;
                        { uint32_t ea_ = (uint32_t)(R(5) + R(10)); ctx->f[8].u = ld64(base, ea_); }
                        R(8) = rotl32(R(6), 18) & 0xFFFC0000u;
                        { uint32_t ea_ = (uint32_t)(R(1) + 72); ctx->f[10].u = ld64(base, ea_); }
                        R(6) = R(11) ^ 0x80000000u;
                        { uint32_t ea_ = (uint32_t)(D_0_F8D0); ctx->f[0].u = ld64(base, ea_); }
                        R(5) = 0x43300000u;
                        F(3) = F(10) + F(8);
                        { uint32_t ea_ = (uint32_t)(D_1_F8C8); ctx->f[1].u = ld64(base, ea_); }
                        F(26) = F(10) - F(8);
                        { uint32_t ea_ = (uint32_t)(D_0_206975); ctx->f[7].u = ld64(base, ea_); }
                        { uint32_t ea_ = (uint32_t)(D_0_272728); ctx->f[6].u = ld64(base, ea_); }
                        R(9) = R(9) | 0x20000000u;
                        F(1) = F(1) / F(3);
                        R(8) = R(8) + 0x80000u;
                        R(8) = R(9) + R(8);
                        { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                        { uint32_t ea_ = (uint32_t)(D_0_230661); ctx->f[3].u = ld64(base, ea_); }
                        R(9) = 0;
                        F(4) = F(26) * F(1);
                        gm_set_u32(R(1) + 24, R(8));
                        { uint32_t ea_ = (uint32_t)(D_0_333333); ctx->f[13].u = ld64(base, ea_); }
                        R(7) = D_802FE000_20;
                        { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[9].u = ld64(base, ea_); }
                        { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[4].u); }
                        F(5) = F(4) * F(4);
                        gm_set_u32(R(1) + 36, R(9));
                        { uint32_t ea_ = (uint32_t)(D_0_428571); ctx->f[30].u = ld64(base, ea_); }
                        F(8) = F(9) - F(8);
                        { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
                        gm_set_u32(R(1) + 92, R(6));
                        F(7) = F(7) * F(5);
                        gm_set_u32(R(1) + 88, R(5));
                        { uint32_t ea_ = (uint32_t)(D_0_6); ctx->f[31].u = ld64(base, ea_); }
                        F(8) = F(10) - F(8);
                        { uint32_t ea_ = (uint32_t)(D_3); ctx->f[12].u = ld64(base, ea_); }
                        F(28) = F(0) * F(9);
                        F(7) = F(3) + F(7);
                        { uint32_t ea_ = (uint32_t)(D_M7_02846eM09); ctx->f[10].u = ld64(base, ea_); }
                        F(27) = F(0) * F(8);
                        { uint32_t ea_ = (uint32_t)(D_0_961797); ctx->f[9].u = ld64(base, ea_); }
                        { uint32_t ea_ = (uint32_t)(D_0_961797_F950); ctx->f[11].u = ld64(base, ea_); }
                        F(7) = F(5) * F(7);
                        { uint32_t ea_ = (uint32_t)(R(7) + R(10)); ctx->f[8].u = ld64(base, ea_); }
                        F(28) = F(26) - F(28);
                        F(3) = F(0) * F(0);
                        F(29) = F(6) + F(7);
                        { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[7].u = ld64(base, ea_); }
                        F(27) = F(28) - F(27);
                        { uint32_t ea_ = (uint32_t)(R(1) + 88); ctx->f[6].u = ld64(base, ea_); }
                        F(28) = F(5) * F(5);
                        F(29) = F(5) * F(29);
                        F(27) = F(1) * F(27);
                        F(13) = F(13) + F(29);
                        F(1) = F(12) + F(3);
                        F(29) = F(5) * F(13);
                        F(13) = F(0) + F(4);
                        F(30) = F(30) + F(29);
                        F(13) = F(27) * F(13);
                        F(30) = F(5) * F(30);
                        F(5) = F(6) - F(7);
                        F(6) = F(31) + F(30);
                        F(26) = F(28) * F(6);
                        F(26) = F(26) + F(13);
                        F(1) = F(1) + F(26);
                        { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[1].u); }
                        gm_set_u32(R(1) + 28, R(9));
                        { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[7].u = ld64(base, ea_); }
                        F(6) = F(7) - F(12);
                        F(1) = F(27) * F(7);
                        F(3) = F(6) - F(3);
                        F(6) = F(0) * F(7);
                        F(0) = F(26) - F(3);
                        F(0) = F(0) * F(4);
                        F(4) = F(1) + F(0);
                        F(3) = F(6) + F(4);
                        { uint32_t ea_ = (uint32_t)(R(1) + 64); st64(base, ea_, ctx->f[3].u); }
                        gm_set_u32(R(1) + 68, R(9));
                        { uint32_t ea_ = (uint32_t)(R(1) + 64); ctx->f[3].u = ld64(base, ea_); }
                        F(0) = F(3) - F(6);
                        F(1) = F(10) * F(3);
                        F(0) = F(4) - F(0);
                        F(3) = F(11) * F(3);
                        F(0) = F(9) * F(0);
                        F(0) = F(1) + F(0);
                        F(4) = F(8) + F(0);
                        R(3) = D_802FE000_10;
                        F(0) = F(3) + F(4);
                        { uint32_t ea_ = (uint32_t)(R(3) + R(10)); ctx->f[1].u = ld64(base, ea_); }
                        F(0) = F(0) + F(1);
                        F(0) = F(5) + F(0);
                        { uint32_t ea_ = (uint32_t)(R(1) + 48); st64(base, ea_, ctx->f[0].u); }
                        gm_set_u32(R(1) + 52, R(9));
                        { uint32_t ea_ = (uint32_t)(R(1) + 48); ctx->f[0].u = ld64(base, ea_); }
                        F(0) = F(0) - F(5);
                        F(0) = F(0) - F(1);
                        F(0) = F(0) - F(3);
                        F(0) = F(4) - F(0);
                    } else {
                        R(3) = 0x43F00000u;
                        cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(3));
                        if (CR_BIT(ctx, 1)) {
                            R(0) = 0x3FF00000u;
                            cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                            if (!CR_BIT(ctx, 0)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                                if (!CR_BIT(ctx, 1)) {
                                    { uint32_t ea_ = (uint32_t)(D_0_F8D0); ctx->f[1].u = ld64(base, ea_); }
                                } else {
                                    { uint32_t ea_ = (uint32_t)(D_INF); ctx->f[1].u = ld64(base, ea_); }
                                }
                            } else {
                                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                                if (!CR_BIT(ctx, 0)) {
                                    { uint32_t ea_ = (uint32_t)(D_0_F8D0); ctx->f[1].u = ld64(base, ea_); }
                                } else {
                                    { uint32_t ea_ = (uint32_t)(D_INF); ctx->f[1].u = ld64(base, ea_); }
                                }
                            }
                            return;
                        }
                        R(3) = 0x3FF00000u;
                        R(7) = R(3) - 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(7));
                        if (CR_BIT(ctx, 0)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                            if (!CR_BIT(ctx, 0)) {
                                { uint32_t ea_ = (uint32_t)(D_0_F8D0); ctx->f[1].u = ld64(base, ea_); }
                            } else {
                                { uint32_t ea_ = (uint32_t)(D_INF); ctx->f[1].u = ld64(base, ea_); }
                            }
                            return;
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(3));
                        if (CR_BIT(ctx, 1)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                            if (!CR_BIT(ctx, 1)) {
                                { uint32_t ea_ = (uint32_t)(D_0_F8D0); ctx->f[1].u = ld64(base, ea_); }
                            } else {
                                { uint32_t ea_ = (uint32_t)(D_INF); ctx->f[1].u = ld64(base, ea_); }
                            }
                            return;
                        }
                        { uint32_t ea_ = (uint32_t)(D_1_F8C8); ctx->f[3].u = ld64(base, ea_); }
                        R(3) = 0;
                        { uint32_t ea_ = (uint32_t)(D_0_25); ctx->f[0].u = ld64(base, ea_); }
                        F(8) = F(1) - F(3);
                        { uint32_t ea_ = (uint32_t)(D_1_92596eM08); ctx->f[1].u = ld64(base, ea_); }
                        { uint32_t ea_ = (uint32_t)(D_0_333333_F8E8); ctx->f[5].u = ld64(base, ea_); }
                        { uint32_t ea_ = (uint32_t)(D_1_4427); ctx->f[3].u = ld64(base, ea_); }
                        F(6) = F(0) * F(8);
                        { uint32_t ea_ = (uint32_t)(D_0_5_F8E0); ctx->f[4].u = ld64(base, ea_); }
                        { uint32_t ea_ = (uint32_t)(D_1_4427_F908); ctx->f[0].u = ld64(base, ea_); }
                        F(7) = F(8) * F(8);
                        F(5) = F(5) - F(6);
                        F(6) = F(3) * F(8);
                        F(5) = F(8) * F(5);
                        F(1) = F(1) * F(8);
                        F(3) = F(4) - F(5);
                        F(3) = F(7) * F(3);
                        F(0) = F(0) * F(3);
                        F(1) = F(1) - F(0);
                        F(0) = F(6) + F(1);
                        { uint32_t ea_ = (uint32_t)(R(1) + 48); st64(base, ea_, ctx->f[0].u); }
                        gm_set_u32(R(1) + 52, R(3));
                        { uint32_t ea_ = (uint32_t)(R(1) + 48); ctx->f[0].u = ld64(base, ea_); }
                        F(0) = F(0) - F(6);
                        F(0) = F(1) - F(0);
                    }
                    R(3) = R(4) - 1;
                    { uint32_t ea_ = (uint32_t)(D_1_F8C8); ctx->f[31].u = ld64(base, ea_); }
                    R(0) = R(0) |R(3);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) { uint32_t ea_ = (uint32_t)(D_M1); ctx->f[31].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 56); st64(base, ea_, ctx->f[2].u); }
                    R(0) = 0;
                    F(0) = F(2) * F(0);
                    { uint32_t ea_ = (uint32_t)(R(1) + 48); ctx->f[1].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 60, R(0));
                    R(0) = 0x40900000u;
                    { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[3].u = ld64(base, ea_); }
                    F(2) = F(2) - F(3);
                    F(3) = F(3) * F(1);
                    F(1) = F(1) * F(2);
                    F(10) = F(1) + F(0);
                    F(0) = F(10) + F(3);
                    { uint32_t ea_ = (uint32_t)(R(1) + 80); st64(base, ea_, ctx->f[0].u); }
                    R(6) = gm_u32(R(1) + 80);
                    R(5) = gm_u32(R(1) + 84);
                    cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = 0x40910000u;
                        R(4) = R(6) & 0x7FFFFFFFu;
                        R(0) = R(3) - 13312;
                        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
                        if (!CR_BIT(ctx, 0)) {
                            R(3) = R(6) + 0x3F6F0000u;
                            R(0) = R(3) + 13312;
                            R(0) = R(0) |R(5);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                { uint32_t ea_ = (uint32_t)(D_1eM300); ctx->f[1].u = ld64(base, ea_); }
                                F(0) = F(1) * F(31);
                                F(1) = F(1) * F(0);
                                return;
                            }
                            F(0) = F(0) - F(3);
                            cr_fcmp(ctx, 0, F(10), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                { uint32_t ea_ = (uint32_t)(D_1eM300); ctx->f[1].u = ld64(base, ea_); }
                                F(0) = F(1) * F(31);
                                F(1) = F(1) * F(0);
                                return;
                            }
                        }
                    } else {
                        R(0) = R(6) + 0xBF700000u;
                        R(0) = R(0) |R(5);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t ea_ = (uint32_t)(D_1e300); ctx->f[1].u = ld64(base, ea_); }
                            F(0) = F(1) * F(31);
                            F(1) = F(1) * F(0);
                            return;
                        }
                        { uint32_t ea_ = (uint32_t)(D_8_00857eM17); ctx->f[1].u = ld64(base, ea_); }
                        F(0) = F(0) - F(3);
                        F(1) = F(1) + F(10);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            { uint32_t ea_ = (uint32_t)(D_1e300); ctx->f[1].u = ld64(base, ea_); }
                            F(0) = F(1) * F(31);
                            F(1) = F(1) * F(0);
                            return;
                        }
                    }
                    R(3) = R(6) & 0x7FFFFFFFu;
                    R(0) = 0x3FE00000u;
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    R(4) = rotl32(R(6), 12) & 0x7FFu;
                    R(3) = 0;
                    if (CR_BIT(ctx, 1)) {
                        R(3) = 0x100000u;
                        R(0) = R(4) - 1022;
                        { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(3); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
                        { uint32_t ea_ = (uint32_t)(D_0_F8D0); ctx->f[0].u = ld64(base, ea_); }
                        R(7) = R(6) + R(0);
                        { uint32_t ea_ = (uint32_t)(R(1) + 40); st64(base, ea_, ctx->f[0].u); }
                        R(0) = R(7) & 0x7FFFFFFFu;
                        R(3) = R(3) - 1;
                        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 20); }
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                        R(5) = R(4) - 1023;
                        R(0) = R(7) & 0xFFFFFu;
                        { uint32_t s_ = R(5) & 63; int32_t v_ = (int32_t)R(3); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(4) = res_; }
                        R(3) = R(0) | 0x100000u;
                        { uint32_t a_ = R(5); R(0) = 0x14u - a_; ctx->xer_ca = 0x14u >= a_; }
                        R(4) = R(7) & ~R(4);
                        gm_set_u32(R(1) + 40, R(4));
                        { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(3); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(3) = res_; }
                        if (CR_BIT(ctx, 0)) R(3) = (uint32_t)-(int32_t)R(3);
                        { uint32_t ea_ = (uint32_t)(R(1) + 40); ctx->f[0].u = ld64(base, ea_); }
                        F(3) = F(3) - F(0);
                    }
                    F(0) = F(10) + F(3);
                    R(0) = 0;
                    { uint32_t ea_ = (uint32_t)(D_0_693147); ctx->f[2].u = ld64(base, ea_); }
                    R(4) = rotl32(R(3), 20) & 0xFFF00000u;
                    { uint32_t ea_ = (uint32_t)(R(1) + 40); st64(base, ea_, ctx->f[0].u); }
                    { uint32_t ea_ = (uint32_t)(D_M1_90465eM09); ctx->f[0].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 44, R(0));
                    { uint32_t ea_ = (uint32_t)(D_0_693147_F988); ctx->f[9].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(R(1) + 40); ctx->f[8].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(D_4_13814eM08); ctx->f[6].u = ld64(base, ea_); }
                    F(3) = F(8) - F(3);
                    { uint32_t ea_ = (uint32_t)(D_M1_65339eM06); ctx->f[1].u = ld64(base, ea_); }
                    F(7) = F(0) * F(8);
                    { uint32_t ea_ = (uint32_t)(D_6_61376eM05); ctx->f[5].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(D_M0_00277778); ctx->f[4].u = ld64(base, ea_); }
                    F(0) = F(10) - F(3);
                    F(10) = F(9) * F(8);
                    { uint32_t ea_ = (uint32_t)(D_0_166667_F9A0); ctx->f[3].u = ld64(base, ea_); }
                    F(8) = F(2) * F(0);
                    { uint32_t ea_ = (uint32_t)(D_2_F9C8); ctx->f[2].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(D_1_F8C8); ctx->f[0].u = ld64(base, ea_); }
                    F(11) = F(8) + F(7);
                    F(9) = F(10) + F(11);
                    F(7) = F(9) * F(9);
                    F(8) = F(9) - F(10);
                    F(6) = F(6) * F(7);
                    F(8) = F(11) - F(8);
                    F(6) = F(1) + F(6);
                    F(1) = F(9) * F(8);
                    F(6) = F(7) * F(6);
                    F(1) = F(8) + F(1);
                    F(5) = F(5) + F(6);
                    F(5) = F(7) * F(5);
                    F(4) = F(4) + F(5);
                    F(4) = F(7) * F(4);
                    F(3) = F(3) + F(4);
                    F(3) = F(7) * F(3);
                    F(4) = F(9) - F(3);
                    F(3) = F(9) * F(4);
                    F(2) = F(4) - F(2);
                    F(2) = F(3) / F(2);
                    F(1) = F(2) - F(1);
                    F(1) = F(1) - F(9);
                    F(1) = F(0) - F(1);
                    { uint32_t ea_ = (uint32_t)(R(1) + 80); st64(base, ea_, ctx->f[1].u); }
                    R(0) = gm_u32(R(1) + 80);
                    R(0) = R(0) + R(4);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 20); }
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 1)) {
                        R(0) = gm_u32(R(1) + 80);
                        R(0) = R(0) + R(4);
                        gm_set_u32(R(1) + 80, R(0));
                    } else {
                        BL(0x802E5D5Cu, scalbn_802E4660);
                        { uint32_t ea_ = (uint32_t)(R(1) + 80); st64(base, ea_, ctx->f[1].u); }
                    }
                    { uint32_t ea_ = (uint32_t)(R(1) + 80); ctx->f[0].u = ld64(base, ea_); }
                    F(1) = F(31) * F(0);
                } else {
                    R(3) = 0x80430000u;
                    R(0) = 33;
                    gm_set_u32(D_8042AFE8, R(0));
                    LFS(1, D_80429BB8);
                }
                return;
            }
        }
        F(1) = F(1) + F(2);
    } else {
        { uint32_t ea_ = (uint32_t)(D_1_F8C8); ctx->f[1].u = ld64(base, ea_); }
    }
}

/* 0x802E5DB8 fn_802E5DB8 - __ieee754_rem_pio2(x, y) (fdlibm e_rem_pio2, by use): x reduced by pi/2 into y[0] + y[1]; the quadrant
   called by: cos, gm_nw4r_g3d.c, sin, tan */
static void m_ieee754_rem_pio2(GM_CTX) {
    I2_FN(0x802E5DB8u);
    R(4) = 0x3FE90000u;
    R(0) = R(4) + 8699;
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    NV_R(31, gm_u32(R(1) + 8));
    NV_R(30, R(3));
    R(6) = R(31) & 0x7FFFFFFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
    if (CR_BIT(ctx, 1)) {
        R(4) = 0x40030000u;
        R(0) = R(4) - 9860;
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(4) = 0x41390000u;
            R(0) = R(4) + 8699;
            cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = 0x7FF00000u;
                cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(3) = (uint32_t)(v_ >> 20); }
                    R(0) = 0x43300000u;
                    R(5) = R(3) - 1046;
                    R(4) = gm_u32(R(1) + 12);
                    R(3) = rotl32(R(5), 20) & 0xFFF00000u;
                    gm_set_u32(R(1) + 20, R(4));
                    R(3) = R(6) - R(3);
                    { uint32_t ea_ = (uint32_t)(D_I2F_FA28); ctx->f[4].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 16, R(3));
                    R(3) = R(1) + 48;
                    { uint32_t ea_ = (uint32_t)(D_1_67772e07); ctx->f[3].u = ld64(base, ea_); }
                    R(6) = 3;
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 48, R(0));
                    ctx->f[0].u = fctiw_bits(F(2), 1);
                    { uint32_t ea_ = (uint32_t)(D_0_F9D8); ctx->f[1].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 72, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 56); st64(base, ea_, ctx->f[0].u); }
                    R(0) = gm_u32(R(1) + 60);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(R(1) + 52, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 48); ctx->f[0].u = ld64(base, ea_); }
                    F(0) = F(0) - F(4);
                    { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                    F(0) = F(2) - F(0);
                    F(2) = F(3) * F(0);
                    ctx->f[0].u = fctiw_bits(F(2), 1);
                    { uint32_t ea_ = (uint32_t)(R(1) + 64); st64(base, ea_, ctx->f[0].u); }
                    R(0) = gm_u32(R(1) + 68);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(R(1) + 76, R(0));
                    { uint32_t ea_ = (uint32_t)(R(1) + 72); ctx->f[0].u = ld64(base, ea_); }
                    F(0) = F(0) - F(4);
                    { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                    F(0) = F(2) - F(0);
                    F(0) = F(3) * F(0);
                    { uint32_t ea_ = (uint32_t)(R(1) + 40); st64(base, ea_, ctx->f[0].u); }
                    for (;;) {
                        { uint32_t ea_ = (uint32_t)(R(3) - 8); ctx->f[0].u = ld64(base, ea_); }
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 2)) break;
                        GM_LOOP();
                        R(3) = R(3) - 8;
                        R(6) = R(6) - 1;
                    }
                    R(4) = R(30);
                    R(3) = R(1) + 24;
                    R(7) = 2;
                    R(8) = D_802FE030;
                    BL(0x802E6100u, fn_802E624C);
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (CR_BIT(ctx, 0)) {
                        { uint32_t ea_ = (uint32_t)(R(30) + 0); ctx->f[1].u = ld64(base, ea_); }
                        R(3) = (uint32_t)-(int32_t)R(3);
                        { uint32_t ea_ = (uint32_t)(R(30) + 8); ctx->f[0].u = ld64(base, ea_); }
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                        { uint32_t ea_ = (uint32_t)(R(30) + 0); st64(base, ea_, ctx->f[1].u); }
                        { uint32_t ea_ = (uint32_t)(R(30) + 8); st64(base, ea_, ctx->f[0].u); }
                    }
                } else {
                    F(0) = F(1) - F(1);
                    { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
                    { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[0].u); }
                    R(3) = 0;
                }
            } else {
                ctx->f[5].u = ctx->f[1].u & ~0x8000000000000000ull;
                { uint32_t ea_ = (uint32_t)(D_0_63662); ctx->f[0].u = ld64(base, ea_); }
                R(0) = 0x43300000u;
                { uint32_t ea_ = (uint32_t)(D_0_5_FA00); ctx->f[2].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 56, R(0));
                F(4) = F(0) * F(5);
                { uint32_t ea_ = (uint32_t)(D_I2F_FA28); ctx->f[3].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_1_5708_F9E0); ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_6_0771eM11); ctx->f[0].u = ld64(base, ea_); }
                F(2) = F(2) + F(4);
                ctx->f[2].u = fctiw_bits(F(2), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 48); st64(base, ea_, ctx->f[2].u); }
                R(5) = gm_u32(R(1) + 52);
                R(0) = R(5) ^ 0x80000000u;
                gm_set_u32(R(1) + 60, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(5), 32);
                { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[2].u = ld64(base, ea_); }
                F(6) = F(2) - F(3);
                F(1) = F(1) * F(6);
                F(2) = F(0) * F(6);
                F(4) = F(5) - F(1);
                int go1 = 0;
                if (!CR_BIT(ctx, 0)) {
                    go1 = 1;
                } else {
                    R(0) = R(5) - 1;
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(4) = D_802FE138;
                    R(0) = gm_u32(R(4) + R(0));
                    cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        F(0) = F(4) - F(2);
                        { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[0].u); }
                    }
                }
                if (go1) {
                    F(0) = F(4) - F(2);
                    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 20); }
                    { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[0].u); }
                    R(0) = gm_u32(R(3) + 0);
                    R(0) = rotl32(R(0), 12) & 0x7FFu;
                    R(0) = R(4) - R(0);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
                    if (CR_BIT(ctx, 1)) {
                        { uint32_t ea_ = (uint32_t)(D_6_0771eM11_F9F0); ctx->f[1].u = ld64(base, ea_); }
                        FMR(2, 4);
                        { uint32_t ea_ = (uint32_t)(D_2_02227eM21); ctx->f[0].u = ld64(base, ea_); }
                        F(3) = F(1) * F(6);
                        F(1) = F(0) * F(6);
                        F(4) = F(4) - F(3);
                        F(0) = F(2) - F(4);
                        F(0) = F(0) - F(3);
                        F(2) = F(1) - F(0);
                        F(0) = F(4) - F(2);
                        { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[0].u); }
                        R(0) = gm_u32(R(3) + 0);
                        R(0) = rotl32(R(0), 12) & 0x7FFu;
                        R(0) = R(4) - R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 49);
                        if (CR_BIT(ctx, 1)) {
                            { uint32_t ea_ = (uint32_t)(D_2_02227eM21_FA10); ctx->f[1].u = ld64(base, ea_); }
                            FMR(2, 4);
                            { uint32_t ea_ = (uint32_t)(D_8_47843eM32); ctx->f[0].u = ld64(base, ea_); }
                            F(3) = F(1) * F(6);
                            F(1) = F(0) * F(6);
                            F(4) = F(4) - F(3);
                            F(0) = F(2) - F(4);
                            F(0) = F(0) - F(3);
                            F(2) = F(1) - F(0);
                            F(0) = F(4) - F(2);
                            { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[0].u); }
                        }
                    }
                }
                { uint32_t ea_ = (uint32_t)(R(3) + 0); ctx->f[1].u = ld64(base, ea_); }
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                F(0) = F(4) - F(1);
                F(0) = F(0) - F(2);
                { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
                if (!CR_BIT(ctx, 0)) {
                    R(3) = R(5);
                } else {
                    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                    { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[1].u); }
                    { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
                    R(3) = (uint32_t)-(int32_t)R(5);
                }
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 1)) {
                { uint32_t ea_ = (uint32_t)(D_1_5708_F9E0); ctx->f[0].u = ld64(base, ea_); }
                R(0) = R(6) + 0xC0070000u;
                cr_cmp_u(ctx, 0, R(0), 0x21FBu);
                F(2) = F(0) + F(1);
                if (CR_BIT(ctx, 2)) {
                    { uint32_t ea_ = (uint32_t)(D_6_0771eM11_F9F0); ctx->f[0].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(D_2_02227eM21); ctx->f[1].u = ld64(base, ea_); }
                    F(2) = F(2) + F(0);
                    F(0) = F(1) + F(2);
                    { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[0].u); }
                    F(0) = F(2) - F(0);
                    F(0) = F(1) + F(0);
                    { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
                } else {
                    { uint32_t ea_ = (uint32_t)(D_6_0771eM11); ctx->f[1].u = ld64(base, ea_); }
                    F(0) = F(1) + F(2);
                    { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[0].u); }
                    F(0) = F(2) - F(0);
                    F(0) = F(1) + F(0);
                    { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
                }
                R(3) = 0 - 1;
            } else {
                { uint32_t ea_ = (uint32_t)(D_1_5708_F9E0); ctx->f[0].u = ld64(base, ea_); }
                R(0) = R(6) + 0xC0070000u;
                cr_cmp_u(ctx, 0, R(0), 0x21FBu);
                F(2) = F(1) - F(0);
                if (CR_BIT(ctx, 2)) {
                    { uint32_t ea_ = (uint32_t)(D_6_0771eM11_F9F0); ctx->f[0].u = ld64(base, ea_); }
                    { uint32_t ea_ = (uint32_t)(D_2_02227eM21); ctx->f[1].u = ld64(base, ea_); }
                    F(2) = F(2) - F(0);
                    F(0) = F(2) - F(1);
                    { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[0].u); }
                    F(0) = F(2) - F(0);
                    F(0) = F(0) - F(1);
                    { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
                } else {
                    { uint32_t ea_ = (uint32_t)(D_6_0771eM11); ctx->f[1].u = ld64(base, ea_); }
                    F(0) = F(2) - F(1);
                    { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[0].u); }
                    F(0) = F(2) - F(0);
                    F(0) = F(0) - F(1);
                    { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
                }
                R(3) = 1;
            }
        }
    } else {
        { uint32_t ea_ = (uint32_t)(D_0_F9D8); ctx->f[0].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (uint32_t)(R(3) + 8); st64(base, ea_, ctx->f[0].u); }
        R(3) = 0;
    }
}

/* 0x802E79C4 fn_802E79C4 - __kernel_tan(x, y, k) (fdlibm k_tan, by use)
   called by: gm_nw4r_g3d.c, tan */
static void m_kernel_tan(GM_CTX) {
    GM_FN(0x802E79C4u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(0) = 0x3E300000u;
    R(8) = gm_u32(R(1) + 8);
    R(7) = R(8) & 0x7FFFFFFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
    if (CR_BIT(ctx, 0)) {
        ctx->f[0].u = fctiw_bits(F(1), 1);
        { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 36);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = R(3) + 1;
            R(0) = gm_u32(R(1) + 12);
            R(4) = R(4) |R(7);
            R(0) = R(4) |R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t ea_ = (uint32_t)(D_M1_FAF8); ctx->f[0].u = ld64(base, ea_); }
                    F(1) = F(0) / F(1);
                }
            } else {
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                { uint32_t ea_ = (uint32_t)(D_1_FAF0); ctx->f[0].u = ld64(base, ea_); }
                F(1) = F(0) / F(1);
            }
            return;
        }
    }
    R(4) = 0x3FE60000u;
    R(0) = R(4) - 27608;
    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
        if (CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
        }
        { uint32_t ea_ = (uint32_t)(D_0_785398); ctx->f[3].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(D_3_06162eM17); ctx->f[0].u = ld64(base, ea_); }
        F(1) = F(3) - F(1);
        F(0) = F(0) - F(2);
        { uint32_t ea_ = (uint32_t)(D_0_FB10); ctx->f[2].u = ld64(base, ea_); }
        F(1) = F(1) + F(0);
    }
    F(0) = F(1) * F(1);
    R(6) = 0x80300000u;
    R(5) = D_802FE208;
    R(4) = 0x3FE60000u;
    R(0) = R(4) - 27608;
    { uint32_t ea_ = (uint32_t)(R(5) + 96); ctx->f[5].u = ld64(base, ea_); }
    F(3) = F(0) * F(0);
    { uint32_t ea_ = (uint32_t)(R(5) + 88); ctx->f[8].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(5) + 80); ctx->f[6].u = ld64(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
    { uint32_t ea_ = (uint32_t)(R(5) + 72); ctx->f[10].u = ld64(base, ea_); }
    F(4) = F(0) * F(1);
    F(7) = F(3) * F(5);
    { uint32_t ea_ = (uint32_t)(D_802FE208); ctx->f[5].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(5) + 64); ctx->f[9].u = ld64(base, ea_); }
    F(11) = F(3) * F(8);
    { uint32_t ea_ = (uint32_t)(R(5) + 56); ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(5) + 48); ctx->f[8].u = ld64(base, ea_); }
    F(6) = F(6) + F(7);
    { uint32_t ea_ = (uint32_t)(R(5) + 40); ctx->f[13].u = ld64(base, ea_); }
    F(30) = F(10) + F(11);
    { uint32_t ea_ = (uint32_t)(R(5) + 32); ctx->f[7].u = ld64(base, ea_); }
    F(5) = F(5) * F(4);
    { uint32_t ea_ = (uint32_t)(R(5) + 24); ctx->f[12].u = ld64(base, ea_); }
    F(10) = F(3) * F(6);
    { uint32_t ea_ = (uint32_t)(R(5) + 16); ctx->f[6].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(5) + 8); ctx->f[11].u = ld64(base, ea_); }
    F(30) = F(3) * F(30);
    F(9) = F(9) + F(10);
    F(10) = F(31) + F(30);
    F(9) = F(3) * F(9);
    F(10) = F(3) * F(10);
    F(8) = F(8) + F(9);
    F(9) = F(13) + F(10);
    F(8) = F(3) * F(8);
    F(9) = F(3) * F(9);
    F(7) = F(7) + F(8);
    F(8) = F(12) + F(9);
    F(7) = F(3) * F(7);
    F(8) = F(3) * F(8);
    F(3) = F(6) + F(7);
    F(6) = F(11) + F(8);
    F(3) = F(0) * F(3);
    F(3) = F(6) + F(3);
    F(3) = F(4) * F(3);
    F(3) = F(2) + F(3);
    F(0) = F(0) * F(3);
    F(6) = F(2) + F(0);
    F(6) = F(6) + F(5);
    F(4) = F(1) + F(6);
    if (CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t ea_ = (uint32_t)(D_M1_FAF8); ctx->f[0].u = ld64(base, ea_); }
            R(0) = 0;
            { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[4].u); }
            F(5) = F(0) / F(4);
            { uint32_t ea_ = (uint32_t)(D_1_FAF0); ctx->f[2].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 28, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[4].u = ld64(base, ea_); }
            { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[5].u); }
            F(0) = F(4) - F(1);
            gm_set_u32(R(1) + 20, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[3].u = ld64(base, ea_); }
            F(0) = F(6) - F(0);
            F(1) = F(3) * F(4);
            F(0) = F(3) * F(0);
            F(1) = F(2) + F(1);
            F(0) = F(1) + F(0);
            F(0) = F(5) * F(0);
            F(1) = F(3) + F(0);
        } else {
            FMR(1, 4);
        }
    } else {
        R(4) = 0x43300000u;
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 36, R(0));
        R(0) = rotl32(R(8), 2) & 0x2u;
        { uint32_t ea_ = (uint32_t)(D_I2F_FB20); ctx->f[5].u = ld64(base, ea_); }
        { uint32_t a_ = R(0); R(0) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
        gm_set_u32(R(1) + 32, R(4));
        R(0) = R(0) ^ 0x80000000u;
        F(3) = F(4) * F(4);
        { uint32_t ea_ = (uint32_t)(D_2_FB18); ctx->f[0].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[2].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 44, R(0));
        F(7) = F(2) - F(5);
        gm_set_u32(R(1) + 40, R(4));
        F(2) = F(4) + F(7);
        { uint32_t ea_ = (uint32_t)(R(1) + 40); ctx->f[4].u = ld64(base, ea_); }
        F(4) = F(4) - F(5);
        F(2) = F(3) / F(2);
        F(2) = F(2) - F(6);
        F(1) = F(1) - F(2);
        F(0) = F(0) * F(1);
        F(0) = F(7) - F(0);
        F(1) = F(4) * F(0);
    }
}

/* 0x802E7C14 atan - atan(x) (fdlibm s_atan)
   called by: hle_fn_801E55C0, fn_802E4C04 */
static void m_atan(GM_CTX) {
    GM_FN(0x802E7C14u);   /* (no LR saved: r0 stays as the body leaves it) */
    R(0) = 0x44100000u;
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(5) = D_802FE270;
    R(6) = gm_u32(R(1) + 8);
    R(4) = R(6) & 0x7FFFFFFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0x7FF00000u;
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(1) + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                F(1) = F(1) + F(1);
                return;
            }
        } else if (!CR_BIT(ctx, 0)) {
            F(1) = F(1) + F(1);
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        if (!CR_BIT(ctx, 1)) {
            R(4) = D_802FE270;
            R(3) = D_802FE270_20;
            { uint32_t ea_ = (uint32_t)(R(4) + 24); ctx->f[1].u = ld64(base, ea_); }
            { uint32_t ea_ = (uint32_t)(R(3) + 24); ctx->f[0].u = ld64(base, ea_); }
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            F(1) = F(1) - F(0);
        } else {
            R(4) = D_802FE270;
            R(3) = D_802FE270_20;
            { uint32_t ea_ = (uint32_t)(R(4) + 24); ctx->f[1].u = ld64(base, ea_); }
            { uint32_t ea_ = (uint32_t)(R(3) + 24); ctx->f[0].u = ld64(base, ea_); }
            F(1) = F(1) + F(0);
        }
    } else {
        R(0) = 0x3FDC0000u;
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0x3FF30000u;
            ctx->f[3].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = 0x40040000u;
                R(0) = R(3) - 32768;
                cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) {
                    { uint32_t ea_ = (uint32_t)(D_M1_FB48); ctx->f[0].u = ld64(base, ea_); }
                    R(0) = 3;
                    F(1) = F(0) / F(3);
                } else {
                    { uint32_t ea_ = (uint32_t)(D_1_5); ctx->f[2].u = ld64(base, ea_); }
                    R(0) = 2;
                    { uint32_t ea_ = (uint32_t)(D_1_FB30); ctx->f[0].u = ld64(base, ea_); }
                    F(1) = F(2) * F(3);
                    F(2) = F(3) - F(2);
                    F(0) = F(0) + F(1);
                    F(1) = F(2) / F(0);
                }
            } else {
                R(0) = 0x3FE60000u;
                cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) {
                    { uint32_t ea_ = (uint32_t)(D_1_FB30); ctx->f[0].u = ld64(base, ea_); }
                    R(0) = 1;
                    F(1) = F(3) - F(0);
                    F(0) = F(0) + F(3);
                    F(1) = F(1) / F(0);
                } else {
                    { uint32_t ea_ = (uint32_t)(D_2_FB38); ctx->f[0].u = ld64(base, ea_); }
                    R(0) = 0;
                    { uint32_t ea_ = (uint32_t)(D_1_FB30); ctx->f[1].u = ld64(base, ea_); }
                    F(2) = F(0) * F(3);
                    F(0) = F(0) + F(3);
                    F(1) = F(2) - F(1);
                    F(1) = F(1) / F(0);
                }
            }
        } else {
            R(0) = 0x3E200000u;
            cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
            if (CR_BIT(ctx, 0)) {
                { uint32_t ea_ = (uint32_t)(D_1e300_FB28); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_1_FB30); ctx->f[0].u = ld64(base, ea_); }
                F(2) = F(2) + F(1);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 1)) return;
            }
            R(0) = 0xFFFFFFFFu;
        }
        F(0) = F(1) * F(1);
        R(3) = D_802FE270_40;
        { uint32_t ea_ = (uint32_t)(R(3) + 80); ctx->f[3].u = ld64(base, ea_); }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        { uint32_t ea_ = (uint32_t)(R(3) + 72); ctx->f[2].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(3) + 64); ctx->f[11].u = ld64(base, ea_); }
        F(13) = F(0) * F(0);
        { uint32_t ea_ = (uint32_t)(R(3) + 56); ctx->f[5].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(3) + 48); ctx->f[10].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(3) + 40); ctx->f[4].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(3) + 32); ctx->f[9].u = ld64(base, ea_); }
        F(12) = F(13) * F(3);
        { uint32_t ea_ = (uint32_t)(R(3) + 24); ctx->f[3].u = ld64(base, ea_); }
        F(6) = F(13) * F(2);
        { uint32_t ea_ = (uint32_t)(R(3) + 16); ctx->f[8].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(3) + 8); ctx->f[2].u = ld64(base, ea_); }
        F(11) = F(11) + F(12);
        { uint32_t ea_ = (uint32_t)(D_802FE270_40); ctx->f[7].u = ld64(base, ea_); }
        F(5) = F(5) + F(6);
        F(6) = F(13) * F(11);
        F(5) = F(13) * F(5);
        F(6) = F(10) + F(6);
        F(4) = F(4) + F(5);
        F(5) = F(13) * F(6);
        F(4) = F(13) * F(4);
        F(5) = F(9) + F(5);
        F(3) = F(3) + F(4);
        F(4) = F(13) * F(5);
        F(3) = F(13) * F(3);
        F(4) = F(8) + F(4);
        F(2) = F(2) + F(3);
        F(3) = F(13) * F(4);
        F(4) = F(13) * F(2);
        F(2) = F(7) + F(3);
        F(0) = F(0) * F(2);
        if (!CR_BIT(ctx, 0)) {
            F(0) = F(0) + F(4);
            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(3) = D_802FE270_20;
            R(4) = D_802FE270;
            { uint32_t ea_ = (uint32_t)(R(3) + R(0)); ctx->f[2].u = ld64(base, ea_); }
            cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
            F(3) = F(1) * F(0);
            { uint32_t ea_ = (uint32_t)(R(4) + R(0)); ctx->f[0].u = ld64(base, ea_); }
            F(2) = F(3) - F(2);
            F(1) = F(2) - F(1);
            F(1) = F(0) - F(1);
            if (CR_BIT(ctx, 0)) ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        } else {
            F(0) = F(0) + F(4);
            F(0) = F(1) * F(0);
            F(1) = F(1) - F(0);
        }
    }
}

/* 0x802E7E44 ceil - ceil(x)
   called by: fn_80288490, fn_80291A10, fn_80291D30, gm_nw4r_g3d.c */
static void m_ceil(GM_CTX) {
    GM_FN(0x802E7E44u);   /* (no LR saved: r0 stays as the body leaves it) */
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(5) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(3) = rotl32(R(5), 12) & 0x7FFu;
    R(7) = R(3) - 1023;
    cr_cmp_s(ctx, 0, (int32_t)R(7), 52);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(7), 1024);
        if (CR_BIT(ctx, 2)) F(1) = F(1) + F(1);
    } else {
        cr_cmp_s(ctx, 1, (int32_t)R(7), 20);
        if (!CR_BIT(ctx, 4)) {
            R(0) = R(7) - 20;
            R(3) = 0 - 1;
            { uint32_t s_ = R(0) & 63; R(4) = s_ > 31 ? 0 : R(3) >> s_; }
            R(0) = R(6) &R(4);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) return;
            { uint32_t ea_ = (uint32_t)(D_1e300_FB50); ctx->f[2].u = ld64(base, ea_); }
            { uint32_t ea_ = (uint32_t)(D_0_FB58); ctx->f[0].u = ld64(base, ea_); }
            F(1) = F(2) + F(1);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                if (CR_BIT(ctx, 1)) {
                    if (!CR_BIT(ctx, 6)) {
                        { uint32_t a_ = R(7); R(0) = 0x34u - a_; ctx->xer_ca = 0x34u >= a_; }
                        R(3) = 1;
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
                        R(0) = R(6) + R(0);
                        cr_cmp_u(ctx, 0, R(0), R(6));
                        if (CR_BIT(ctx, 0)) R(5) = R(5) + 1;
                        R(6) = R(0);
                    } else {
                        R(5) = R(5) + 1;
                    }
                }
                R(6) = R(6) & ~R(4);
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
            if (!CR_BIT(ctx, 0)) {
                R(3) = 0x100000u;
                R(0) = R(3) - 1;
                { uint32_t s_ = R(7) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(4) = res_; }
                R(0) = R(5) &R(4);
                R(0) = R(6) |R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) return;
                { uint32_t ea_ = (uint32_t)(D_1e300_FB50); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_FB58); ctx->f[0].u = ld64(base, ea_); }
                F(1) = F(2) + F(1);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    if (CR_BIT(ctx, 1)) {
                        { uint32_t s_ = R(7) & 63; int32_t v_ = (int32_t)R(3); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
                        R(5) = R(5) + R(0);
                    }
                    R(5) = R(5) & ~R(4);
                    R(6) = 0;
                }
            } else {
                { uint32_t ea_ = (uint32_t)(D_1e300_FB50); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_FB58); ctx->f[0].u = ld64(base, ea_); }
                F(1) = F(2) + F(1);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    if (!CR_BIT(ctx, 0)) {
                        R(0) = R(5) |R(6);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = 0x3FF00000u;
                            R(6) = 0;
                        }
                    } else {
                        R(5) = 0x80000000u;
                        R(6) = 0;
                    }
                }
            }
        }
        gm_set_u32(R(1) + 8, R(5));
        gm_set_u32(R(1) + 12, R(6));
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    }
}

/* 0x802E8084 floor - floor(x)
   called by: fn_8023F250, fn_80241EB0, fn_802E624C, gm_nw4r_g3d.c, gm_d_acpy.c, gm_d_actor.c, ... (8 in all) */
static void m_floor(GM_CTX) {
    GM_FN(0x802E8084u);   /* (no LR saved: r0 stays as the body leaves it) */
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(5) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(3) = rotl32(R(5), 12) & 0x7FFu;
    R(7) = R(3) - 1023;
    cr_cmp_s(ctx, 0, (int32_t)R(7), 52);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(7), 1024);
        if (CR_BIT(ctx, 2)) F(1) = F(1) + F(1);
    } else {
        cr_cmp_s(ctx, 1, (int32_t)R(7), 20);
        if (!CR_BIT(ctx, 4)) {
            R(0) = R(7) - 20;
            R(3) = 0 - 1;
            { uint32_t s_ = R(0) & 63; R(4) = s_ > 31 ? 0 : R(3) >> s_; }
            R(0) = R(6) &R(4);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) return;
            { uint32_t ea_ = (uint32_t)(D_1e300_FB68); ctx->f[2].u = ld64(base, ea_); }
            { uint32_t ea_ = (uint32_t)(D_0_FB70); ctx->f[0].u = ld64(base, ea_); }
            F(1) = F(2) + F(1);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                if (CR_BIT(ctx, 0)) {
                    if (!CR_BIT(ctx, 6)) {
                        { uint32_t a_ = R(7); R(0) = 0x34u - a_; ctx->xer_ca = 0x34u >= a_; }
                        R(3) = 1;
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
                        R(0) = R(6) + R(0);
                        cr_cmp_u(ctx, 0, R(0), R(6));
                        if (CR_BIT(ctx, 0)) R(5) = R(5) + 1;
                        R(6) = R(0);
                    } else {
                        R(5) = R(5) + 1;
                    }
                }
                R(6) = R(6) & ~R(4);
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
            if (!CR_BIT(ctx, 0)) {
                R(3) = 0x100000u;
                R(0) = R(3) - 1;
                { uint32_t s_ = R(7) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(4) = res_; }
                R(0) = R(5) &R(4);
                R(0) = R(6) |R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) return;
                { uint32_t ea_ = (uint32_t)(D_1e300_FB68); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_FB70); ctx->f[0].u = ld64(base, ea_); }
                F(1) = F(2) + F(1);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    if (CR_BIT(ctx, 0)) {
                        { uint32_t s_ = R(7) & 63; int32_t v_ = (int32_t)R(3); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
                        R(5) = R(5) + R(0);
                    }
                    R(5) = R(5) & ~R(4);
                    R(6) = 0;
                }
            } else {
                { uint32_t ea_ = (uint32_t)(D_1e300_FB68); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(D_0_FB70); ctx->f[0].u = ld64(base, ea_); }
                F(1) = F(2) + F(1);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(5) & 0x7FFFFFFFu;
                        R(0) = R(0) |R(6);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = 0xBFF00000u;
                            R(6) = 0;
                        }
                    } else {
                        R(6) = 0;
                        R(5) = 0;
                    }
                }
            }
        }
        gm_set_u32(R(1) + 8, R(5));
        gm_set_u32(R(1) + 12, R(6));
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    }
}

/* 0x802E825C ldexp - ldexp(x, n)
   called by: fn_802471E0, fn_802DE20C, gm_nw4r_g3d.c, scalbn */
static void m_ldexp(GM_CTX) {
    I2_FN(0x802E825Cu);
    FMR(31, 1);
    NV_R(31, R(3));
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    BL(0x802E8280u, hle_fn_802DF42C);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if (CR_BIT(ctx, 1)) {
        { uint32_t ea_ = (uint32_t)(D_0_FB80); ctx->f[0].u = ld64(base, ea_); }
        cr_fcmp(ctx, 0, F(0), F(31));
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(1) + 8);
            R(3) = gm_u32(R(1) + 12);
            R(4) = rotl32(R(5), 12) & 0x7FFu;
            CR0(ctx, R(4));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(5) & 0x7FFFFFFFu;
                R(0) = R(3) |R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    FMR(1, 31);
                    return;
                }
                { uint32_t ea_ = (uint32_t)(D_1_80144e16); ctx->f[0].u = ld64(base, ea_); }
                R(3) = 0xFFFF0000u;
                R(0) = R(3) + 15536;
                F(31) = F(31) * F(0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[31].u); }
                R(5) = gm_u32(R(1) + 8);
                R(3) = rotl32(R(5), 12) & 0x7FFu;
                R(4) = R(3) - 54;
                if (CR_BIT(ctx, 0)) {
                    { uint32_t ea_ = (uint32_t)(D_1eM300_FB90); ctx->f[0].u = ld64(base, ea_); }
                    F(1) = F(0) * F(31);
                    return;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(4), 2047);
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(4) + R(31);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 2046);
                if (!CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    if (!CR_BIT(ctx, 1)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(4), -54);
                        if (CR_BIT(ctx, 1)) {
                            R(0) = R(4) + 54;
                            R(3) = R(5) & 0x800FFFFFu;
                            R(0) = rotl32(R(0), 20) & 0xFFF00000u;
                            { uint32_t ea_ = (uint32_t)(D_5_55112eM17); ctx->f[1].u = ld64(base, ea_); }
                            R(0) = R(3) |R(0);
                            gm_set_u32(R(1) + 8, R(0));
                            { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                            F(1) = F(1) * F(0);
                        } else {
                            R(3) = 0x10000u;
                            R(0) = R(3) - 15536;
                            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
                            if (!CR_BIT(ctx, 1)) {
                                FMR(2, 31);
                                { uint32_t ea_ = (uint32_t)(D_1eM300_FB90); ctx->f[1].u = ld64(base, ea_); }
                                BL(0x802E8384u, copysign_802E7F90);
                                { uint32_t ea_ = (uint32_t)(D_1eM300_FB90); ctx->f[0].u = ld64(base, ea_); }
                                F(1) = F(0) * F(1);
                            } else {
                                FMR(2, 31);
                                { uint32_t ea_ = (uint32_t)(D_1e300_FB98); ctx->f[1].u = ld64(base, ea_); }
                                BL(0x802E836Cu, copysign_802E7F90);
                                { uint32_t ea_ = (uint32_t)(D_1e300_FB98); ctx->f[0].u = ld64(base, ea_); }
                                F(1) = F(0) * F(1);
                            }
                        }
                    } else {
                        R(3) = R(5) & 0x800FFFFFu;
                        R(0) = rotl32(R(4), 20) & 0xFFF00000u;
                        R(0) = R(3) |R(0);
                        gm_set_u32(R(1) + 8, R(0));
                        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    }
                } else {
                    FMR(2, 31);
                    { uint32_t ea_ = (uint32_t)(D_1e300_FB98); ctx->f[1].u = ld64(base, ea_); }
                    BL(0x802E831Cu, copysign_802E7F90);
                    { uint32_t ea_ = (uint32_t)(D_1e300_FB98); ctx->f[0].u = ld64(base, ea_); }
                    F(1) = F(0) * F(1);
                }
            } else {
                F(1) = F(31) + F(31);
            }
            return;
        }
    }
    FMR(1, 31);
}

/* 0x802E83C8 fn_802E83C8 - modf(x, ip) (by use): the integral part into *ip, the fraction returned
   called by: fn_8023F140, gm_nw4r_g3d.c */
static void m_modf(GM_CTX) {
    GM_FN(0x802E83C8u);   /* (no LR saved: r0 stays as the body leaves it) */
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(5) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(4) = rotl32(R(5), 12) & 0x7FFu;
    R(7) = R(4) - 1023;
    cr_cmp_s(ctx, 0, (int32_t)R(7), 20);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(7), 51);
        if (!CR_BIT(ctx, 1)) {
            R(0) = R(7) - 20;
            R(4) = 0xFFFFFFFFu;
            { uint32_t s_ = R(0) & 63; R(4) = s_ > 31 ? 0 : R(4) >> s_; }
            R(0) = R(6) &R(4);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(6) & ~R(4);
                gm_set_u32(R(3) + 0, R(5));
                gm_set_u32(R(3) + 4, R(0));
                { uint32_t ea_ = (uint32_t)(R(3) + 0); ctx->f[0].u = ld64(base, ea_); }
                F(1) = F(1) - F(0);
            } else {
                R(4) = R(5) & 0x80000000u;
                R(0) = 0;
                gm_set_u32(R(1) + 8, R(4));
                gm_set_u32(R(1) + 12, R(0));
                { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[1].u); }
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
            }
        } else {
            R(4) = R(5) & 0x80000000u;
            R(0) = 0;
            gm_set_u32(R(1) + 8, R(4));
            gm_set_u32(R(1) + 12, R(0));
            { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[1].u); }
            { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
        if (!CR_BIT(ctx, 0)) {
            R(4) = 0x100000u;
            R(0) = R(4) - 1;
            { uint32_t s_ = R(7) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(4) = res_; }
            R(0) = R(5) &R(4);
            R(0) = R(6) |R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(5) & ~R(4);
                R(0) = 0;
                gm_set_u32(R(3) + 0, R(4));
                gm_set_u32(R(3) + 4, R(0));
                { uint32_t ea_ = (uint32_t)(R(3) + 0); ctx->f[0].u = ld64(base, ea_); }
                F(1) = F(1) - F(0);
            } else {
                R(4) = R(5) & 0x80000000u;
                R(0) = 0;
                gm_set_u32(R(1) + 8, R(4));
                gm_set_u32(R(1) + 12, R(0));
                { uint32_t ea_ = (uint32_t)(R(3) + 0); st64(base, ea_, ctx->f[1].u); }
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
            }
        } else {
            R(4) = R(5) & 0x80000000u;
            R(0) = 0;
            gm_set_u32(R(3) + 0, R(4));
            gm_set_u32(R(3) + 4, R(0));
        }
    }
}

/* 0x802E8608 fn_802E8608 - acos(x) (by use): __ieee754_acos, a tail call
   called by: C_QUATSlerp, fn_802DAD20, fn_802DADD0, rel:d_basesNP@808EEB80, rel:d_en_bossNP@80B40200, gm_boss_03.c, ... (8 in all) */
static void m_acos(GM_CTX) {
    hle_fn_802E46A0(ctx, base);
}

/* 0x802E861C fn_802E861C - pow(x, y) (by use): __ieee754_pow, a tail call
   called by: fn_80106620, hle_fn_80193220, hle_fn_801A4180, fn_801A5280, fn_801A73E0, fn_801A8150, ... (14 in all) */
static void m_pow(GM_CTX) {
    hle_fn_802E55A4(ctx, base);
}


/* ================================================================== MSL C after libm: the case-blind compare (0x802E886C-0x802E890C) */

/* 0x802E886C fn_802E886C - stricmp(a, b) (by use): compared through the C locale's lower-case map
   called by: hle_fn_8017DFE0, fn_802B6410, gm_nw4r_g3d.c */
static void msl_stricmp(GM_CTX) {
    R(5) = D_80350E30;
    R(6) = gm_u32(D_80350E30_38);
    for (;;) {
        R(0) = gm_u8(R(3) + 0);
        R(5) = 1;
        R(3) = R(3) + 1;
        R(7) = (uint32_t)(int8_t)R(0);
        cr_cmp_u(ctx, 0, R(7), 0xFFu);
        if (!CR_BIT(ctx, 1)) R(5) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(6) + 16);
            R(7) = gm_u8(R(5) + R(7));
        }
        R(0) = gm_u8(R(4) + 0);
        R(7) = (uint32_t)(int8_t)R(7);
        R(5) = 1;
        R(4) = R(4) + 1;
        R(0) = (uint32_t)(int8_t)R(0);
        cr_cmp_u(ctx, 0, R(0), 0xFFu);
        if (!CR_BIT(ctx, 1)) R(5) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(6) + 16);
            R(0) = gm_u8(R(5) + R(0));
        }
        R(0) = (uint32_t)(int8_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 0 - 1;
            return;
        }
        if (CR_BIT(ctx, 1)) {
            R(3) = 1;
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
    }
}


/* ================================================================== entries (runtime/hle_funcs.txt) */
#define A(i) GM_ARG(i)
static void msl_selftest(GM_CTX);   /* (below: RT_GM_SELFTEST=msl) */
GM_HLE_INT (__get_debug_bba, A(0), 4) { init_get_debug_bba(GM_PASS); }
GM_HLE_INT (__start, A(0), 4) { init_start(GM_PASS); }
GM_HLE_INT (__init_registers, A(0), 4) { init_registers(GM_PASS); }
GM_HLE_INT (__init_data, A(0), 4) { init_data(GM_PASS); }
GM_HLE_INT (__init_hardware, A(0), 4) { init_hardware(GM_PASS); }
GM_HLE_INT (__fill_mem, A(0), A(2)) { init_fill_mem(GM_PASS); }
GM_HLE_INT (memset, A(0), A(2)) { init_memset(GM_PASS); }
GM_HLE_INT (__va_arg, A(0), 12) { cw_va_arg(GM_PASS); }
GM_HLE_INT (__construct_new_array, ctx->r[1] - 0x200, 0x200) { cw_construct_new_array(GM_PASS); }
GM_HLE_INT (__construct_array, ctx->r[1] - 0x200, 0x200) { cw_construct_array(GM_PASS); }
GM_HLE_INT (__destroy_arr, ctx->r[1] - 0x200, 0x200) { cw_destroy_arr(GM_PASS); }
GM_HLE_INT (__destroy_new_array, ctx->r[1] - 0x200, 0x200) { cw_destroy_new_array(GM_PASS); }
GM_HLE_INT (__ptmf_test, A(0), 4) { cw_ptmf_test(GM_PASS); }
GM_HLE_INT (__ptmf_scall, A(0), 4) { cw_ptmf_scall(GM_PASS); }
GM_HLE_INT (__cvt_fp2unsigned, ctx->r[1] - 0x200, 0x200) { cw_cvt_fp2unsigned(GM_PASS); }
GM_HLE_INT (__div2u, A(0), 4) { cw_div2u(GM_PASS); }
GM_HLE_INT (__div2i, ctx->r[1] - 0x200, 0x200) { cw_div2i(GM_PASS); }
GM_HLE_INT (__init_cpp_exceptions, ctx->r[1] - 0x200, 0x200) { cw_init_cpp_exceptions(GM_PASS); }
GM_HLE_INT (__register_fragment, 0x80424CF8u, 0x20) { cw_register_fragment(GM_PASS); }
GM_HLE_INT (abs, A(0), 4) { msl_abs(GM_PASS); }
GM_HLE_INT (labs, A(0), 4) { msl_labs(GM_PASS); }
GM_HLE_INT (memchr, A(0), 4) { msl_memchr(GM_PASS); }
GM_HLE_INT (fn_802DF3B4, ctx->r[1] - 0x200, 0x200) { msl_fpclassifyf(GM_PASS); }
GM_HLE_INT (fn_802DF42C, ctx->r[1] - 0x200, 0x200) { msl_fpclassifyd(GM_PASS); }
GM_HLE_INT (parse_format, ctx->r[1] - 0x200, 0x200) { msl_parse_format(GM_PASS); }
GM_HLE_INT (long2str, ctx->r[1] - 0x200, 0x200) { msl_long2str(GM_PASS); }
GM_HLE_INT (__pformatter, ctx->r[1] - 0x200, 0x200, 0x80380000u, 0x4000) { msl_pformatter(GM_PASS); }
GM_HLE_INT (__StringWrite, A(0), 12) { msl_string_write(GM_PASS); }
GM_HLE_INT (snprintf, ctx->r[1] - 0x200, 0x200, A(0), A(1)) { msl_selftest(GM_PASS); msl_snprintf(GM_PASS); }
GM_HLE_INT (sprintf, ctx->r[1] - 0x200, 0x200, A(0), 0x100) { msl_sprintf(GM_PASS); }
GM_HLE_INT (fn_802E18B0, A(0), 12) { msl_string_read(GM_PASS); }
GM_HLE_INT (strcpy, A(0), 0x100) { msl_strcpy(GM_PASS); }
GM_HLE_INT (strncpy, A(0), A(2)) { msl_strncpy(GM_PASS); }
GM_HLE_INT (_Z6strcatPKcS0_, A(0), 0x100) { msl_strcat(GM_PASS); }
GM_HLE_INT (strncat, A(0), 0x100) { msl_strncat(GM_PASS); }
GM_HLE_INT (strchr, A(0), 4) { msl_strchr(GM_PASS); }
GM_HLE_INT (fn_802E1CF4, ctx->r[1] - 0x200, 0x200) { msl_strtoul(GM_PASS); }
GM_HLE_INT (atoi, ctx->r[1] - 0x200, 0x200) { msl_atoi(GM_PASS); }
GM_HLE_INT (wcslen, A(0), 4) { msl_wcslen(GM_PASS); }
GM_HLE_INT (fn_802E4454, A(0), A(2) * 2) { msl_wcsncpy(GM_PASS); }
GM_HLE_INT (fn_802E4498, A(0), 4) { msl_wcscmp(GM_PASS); }
GM_HLE_INT (fn_802E46A0, ctx->r[1] - 0x200, 0x200) { m_ieee754_acos(GM_PASS); }
GM_HLE_INT (fn_802E4E5C, ctx->r[1] - 0x200, 0x200) { m_ieee754_fmod(GM_PASS); }
GM_HLE_INT (fn_802E55A4, ctx->r[1] - 0x200, 0x200) { m_ieee754_pow(GM_PASS); }
GM_HLE_INT (fn_802E5DB8, ctx->r[1] - 0x200, 0x200, A(0), 16) { m_ieee754_rem_pio2(GM_PASS); }
GM_HLE_INT (fn_802E79C4, ctx->r[1] - 0x200, 0x200) { m_kernel_tan(GM_PASS); }
GM_HLE_INT (atan, ctx->r[1] - 0x200, 0x200) { m_atan(GM_PASS); }
GM_HLE_INT (ceil, ctx->r[1] - 0x200, 0x200) { m_ceil(GM_PASS); }
GM_HLE_INT (floor, ctx->r[1] - 0x200, 0x200) { m_floor(GM_PASS); }
GM_HLE_INT (ldexp, ctx->r[1] - 0x200, 0x200) { m_ldexp(GM_PASS); }
GM_HLE_INT (fn_802E83C8, ctx->r[1] - 0x200, 0x200, A(0), 8) { m_modf(GM_PASS); }
GM_HLE_INT (fn_802E8608, A(0), 4) { m_acos(GM_PASS); }
GM_HLE_INT (fn_802E861C, A(0), 4) { m_pow(GM_PASS); }
GM_HLE_INT (fn_802E886C, A(0), 4) { msl_stricmp(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=msl)
   Every native here that works on its arguments alone, against the PowerPC code, over a scratch area (strings,
   wide strings, digit strings, printf formats, an output buffer) rebuilt before each call, with random and
   special doubles in f1 / f2: the string and memory functions, atoi, the 64-bit division, the conversion, libm
   (the special values - zeros, infinities, NaNs, subnormals - among the arguments: bit-exact), and snprintf /
   sprintf over integer, string and floating-point formats (parse_format, long2str, __va_arg and __pformatter
   under them). Run once, from the first snprintf; the scratch area and the stack below sp put back after. */
#define MT_SCRATCH          0x80380000u
#define MT_SCRATCH_LEN      0x4000
#define MT_STRINGS          (MT_SCRATCH + 0x0000)   /* random text, NULs here and there (0x800) */
#define MT_STRINGS_LEN      0x800
#define MT_DIGITS           (MT_SCRATCH + 0x0800)   /* 8 strings for atoi: blanks, a sign, digits, junk (64 each) */
#define MT_DIGIT_SLOT       64
#define MT_DIGIT_SLOTS      8
#define MT_OUT              (MT_SCRATCH + 0x1000)   /* the output buffer (0x400) */
#define MT_OUT_LEN          0x400
#define MT_FORMATS          (MT_SCRATCH + 0x1800)   /* the format strings (64 each) */
#define MT_FORMAT_SLOT      64
#define MT_WIDE             (MT_SCRATCH + 0x2000)   /* wide strings (0x400 characters) */
#define MT_WIDE_LEN         0x400
#define MT_OUTPTR           (MT_SCRATCH + 0x3000)   /* an out pointer (modf, rem_pio2) */
#define MT_PTMF             (MT_SCRATCH + 0x3100)   /* a pointer to member function (12 bytes) */
#define MT_STACK_LEN        0x800                   /* (the stack below sp: compared and put back too) */
#define MT_ROUNDS           200
#define MT_MAX_COPY         0x300                   /* (lengths for memset / strncpy: inside the output buffer) */
#define CR_FLOAT_ARGS       6                       /* (CR bit 6: the caller passed floating-point arguments) */

static const char *const mt_int_formats[] = {
    "%d", "%5d|%-5d|", "%x %X %08x", "%u", "%o %#o %#x", "%+d % d", "%.3d %.0d", "%hd %hhd", "%ld %lu",
    "%c%c%c", "%%%d%%", "W%02d-%d", "%lld", "%i,%i,%i,%i", "%p", "[%3u] %-6x|", "%010d", "%-+8d|",
};
static const char *const mt_str_formats[] = {
    "%s", "%10s|%-10s|", "%.4s", "%s/%s/%s", "%5.2s", "file_%s.bin", "%s%s", "%.0s|%s",
};
static const char *const mt_float_formats[] = {
    "%f", "%.2f", "%10.3f", "%e", "%.0e", "%g", "%G %E", "%a", "%5.1f %f %e", "%-8.3g|", "%+.4f", "%#.0f", "%.10g",
};
#define MT_N(a) (int)(sizeof (a) / sizeof *(a))
#define MT_INT_FORMATS      0                       /* (the pools' first slots) */
#define MT_STR_FORMATS      MT_N(mt_int_formats)
#define MT_FLOAT_FORMATS    (MT_STR_FORMATS + MT_N(mt_str_formats))

static double mt_double(void) {
    static const uint64_t special[] = {
        0, 0x8000000000000000ull, 0x7FF0000000000000ull, 0xFFF0000000000000ull, 0x7FF8000000000000ull,
        0x0000000000000001ull, 0x000FFFFFFFFFFFFFull, 0x3FF0000000000000ull, 0xBFF0000000000000ull,
        0x3FE0000000000000ull, 0x7FEFFFFFFFFFFFFFull, 0x41F0000000000000ull, 0x400921FB54442D18ull,
    };
    uint32_t k = gm_rand() % 8; double d; uint64_t u;
    if (k == 0) u = special[gm_rand() % (sizeof special / sizeof *special)];
    else if (k == 1) u = (uint64_t)gm_rand() << 32 | gm_rand();
    else {   /* (a moderate value: most of what the game passes) */
        d = (double)(int32_t)gm_rand() / (double)(1 + gm_rand() % 100000);
        if (k == 2) d *= 1e-6; else if (k == 3) d *= 1e6;
        memcpy(&u, &d, 8);
    }
    memcpy(&d, &u, 8); return d;
}
static void mt_put_string(gptr a, const char *s) { for (; *s; s++) gm_set_u8(a++, (uint8_t)*s); gm_set_u8(a, 0); }
static void mt_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t i = 0; i < MT_STRINGS_LEN; i++)
        gm_set_u8(MT_STRINGS + i, gm_rand() % 16 ? (uint8_t)(' ' + gm_rand() % 95) : 0);
    gm_set_u8(MT_STRINGS + MT_STRINGS_LEN - 1, 0);
    for (int s = 0; s < MT_DIGIT_SLOTS; s++) {
        gptr p = MT_DIGITS + s * MT_DIGIT_SLOT; int n = 0;
        for (int b = gm_rand() % 3; b > 0; b--) gm_set_u8(p + n++, gm_rand() % 2 ? ' ' : '\t');
        if (gm_rand() % 2) gm_set_u8(p + n++, gm_rand() % 2 ? '-' : '+');
        for (int d = gm_rand() % (gm_rand() % 4 ? 8 : 24); d > 0; d--) gm_set_u8(p + n++, (uint8_t)('0' + gm_rand() % 10));
        if (gm_rand() % 2) gm_set_u8(p + n++, (uint8_t)(' ' + gm_rand() % 95));
        gm_set_u8(p + n, 0);
    }
    for (uint32_t i = 0; i < MT_OUT_LEN; i++) gm_set_u8(MT_OUT + i, (uint8_t)(' ' + gm_rand() % 95));
    gm_set_u8(MT_OUT + gm_rand() % 64, 0);   /* (a short string there, for strcat / strncat) */
    for (int i = 0; i < MT_N(mt_int_formats); i++) mt_put_string(MT_FORMATS + (MT_INT_FORMATS + i) * MT_FORMAT_SLOT, mt_int_formats[i]);
    for (int i = 0; i < MT_N(mt_str_formats); i++) mt_put_string(MT_FORMATS + (MT_STR_FORMATS + i) * MT_FORMAT_SLOT, mt_str_formats[i]);
    for (int i = 0; i < MT_N(mt_float_formats); i++) mt_put_string(MT_FORMATS + (MT_FLOAT_FORMATS + i) * MT_FORMAT_SLOT, mt_float_formats[i]);
    for (uint32_t i = 0; i < MT_WIDE_LEN; i++) gm_set_u16(MT_WIDE + 2 * i, gm_rand() % 12 ? (uint16_t)(1 + gm_rand() % 0x7F) : 0);
    gm_set_u16(MT_WIDE + 2 * (MT_WIDE_LEN - 1), 0);
    for (uint32_t i = 0; i < 16; i += 4) gm_set_u32(MT_OUTPTR + i, gm_rand());
    for (uint32_t i = 0; i < 12; i += 4) gm_set_u32(MT_PTMF + i, gm_rand() % 3 ? 0 : gm_rand());
    F(1) = mt_double(); F(2) = mt_double(); F(3) = mt_double();
    ctx->ps1[1] = F(1); ctx->ps1[2] = F(2); ctx->ps1[3] = F(3);
    CR_SETBIT(ctx, CR_FLOAT_ARGS, 1);
}
static uint32_t mt_arg(char k) {
    switch (k) {
    case 'B': return MT_OUT;
    case 'N': return gm_rand() % 8 ? gm_rand() % MT_MAX_COPY : 0;                          /* (a length, sometimes 0) */
    case 'S': return MT_STRINGS + gm_rand() % (MT_STRINGS_LEN - 0x100);
    case 'D': return MT_DIGITS + gm_rand() % MT_DIGIT_SLOTS * MT_DIGIT_SLOT;
    case 'Y': return MT_WIDE + 2 * (gm_rand() % (MT_WIDE_LEN / 2));
    case 'W': return gm_rand() % (MT_MAX_COPY / 2);                                         /* (a wide length) */
    case 'c': return gm_rand() % 4 ? (uint32_t)(' ' + gm_rand() % 95) : gm_rand();            /* (a character: in a string mostly) */
    case 'I': return MT_FORMATS + (MT_INT_FORMATS + gm_rand() % MT_N(mt_int_formats)) * MT_FORMAT_SLOT;
    case 'T': return MT_FORMATS + (MT_STR_FORMATS + gm_rand() % MT_N(mt_str_formats)) * MT_FORMAT_SLOT;
    case 'G': return MT_FORMATS + (MT_FLOAT_FORMATS + gm_rand() % MT_N(mt_float_formats)) * MT_FORMAT_SLOT;
    case 'O': return MT_OUTPTR;
    case 'M': return MT_PTMF;
    case 'e': return (uint32_t)((int32_t)(gm_rand() % 2200) - 1100);                       /* (an exponent for ldexp) */
    case 't': return gm_rand() % 2 ? 1 : 0xFFFFFFFFu;                                       /* (__kernel_tan's k) */
    }
    return 0xDEADBEEFu;
}
static const gm_test_t mt_tests[] = {
    GM_TEST(__fill_mem, 0, "!BcN"), GM_TEST(memset, 0, "!BcN"),
    GM_TEST(strcpy, 0, "!BS"), GM_TEST(strncpy, 0, "!BSN"), GM_TEST(_Z6strcatPKcS0_, 0, "!BS"), GM_TEST(strncat, 0, "!BSN"),
    GM_TEST(strchr, 0, "!Sc"), GM_TEST(memchr, 0, "!ScN"), GM_TEST(fn_802E886C, 0, "!SS"), GM_TEST(atoi, 0, "!D"),
    GM_TEST(wcslen, 0, "!Y"), GM_TEST(fn_802E4454, 0, "!BYW"), GM_TEST(fn_802E4498, 0, "!YY"),
    GM_TEST(abs, 0, "!v"), GM_TEST(labs, 0, "!v"), GM_TEST(__div2u, 0, "!vvvv"), GM_TEST(__div2i, 0, "!vvvv"),
    GM_TEST(__ptmf_test, 0, "!M"), GM_TEST(__cvt_fp2unsigned, 0, "!"),
    GM_TEST(fn_802DF3B4, 0, "!"), GM_TEST(fn_802DF42C, 0, "!"),
    GM_TEST(fn_802E8608, 0, "!"), GM_TEST(fn_802E46A0, 0, "!"), GM_TEST(fn_802E861C, 0, "!"), GM_TEST(fn_802E55A4, 0, "!"),
    GM_TEST(fn_802E4E5C, 0, "!"), GM_TEST(fn_802E5DB8, 0, "!O"), GM_TEST(fn_802E79C4, 0, "!t"), GM_TEST(atan, 0, "!"),
    GM_TEST(ceil, 0, "!"), GM_TEST(floor, 0, "!"), GM_TEST(ldexp, 0, "!e"), GM_TEST(fn_802E83C8, 0, "!O"),
    GM_TEST(snprintf, 0, "!BNIvvvvv"), GM_TEST(snprintf, 0, "!BNTSSS"), GM_TEST(snprintf, 0, "!BNG"),
    GM_TEST(sprintf, 0, "!BIvvvvvv"), GM_TEST(sprintf, 0, "!BTSSS"), GM_TEST(sprintf, 0, "!BG"),
};
static void msl_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("msl")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { MT_SCRATCH, MT_SCRATCH_LEN, ctx->r[1] - MT_STACK_LEN, MT_STACK_LEN };
    const gm_selftest_t t = { "msl", mt_tests, MT_N(mt_tests), MT_ROUNDS, r, 2, mt_randomize, mt_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
