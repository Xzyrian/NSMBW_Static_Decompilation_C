/* gm_nw4r_ut_math.c - nw4r ut and nw4r math in the main program: what was not native yet of ut
 * (0x80228DD0-0x802331A0: the lists, the binary-file check, the character stream readers, the tag
 * processor, the file streams (IOStream / FileStream / DvdFileStream / DvdLockedFileStream /
 * NandFileStream), the locked cache, the fonts (Font / RomFont / ResFontBase / ResFont), CharWriter
 * and TextWriterBase<char> / <wchar_t> with their printf variants) and of math
 * (0x80237A60-0x80239E30: FExp / FLog, the matrix and vector helpers, the geometry: AABB, frustum,
 * intersections) (track B, gm.h, docs/DECOMP.md; STOCK.md stage 7; HANDOFF_lib-ut-math.md). nw4r db
 * between them (0x802331A0-0x80237A60: DirectPrint, Console, Exception, MapFile) is left out:
 * STOCK.md stage 7 skips the debug library. The older natives of the range stay where they are
 * (gm_nw4r_g3d.c, gm_nw4r_ut.c: SinFIdx / CosFIdx, the lists, the font cache ...).
 *
 * Names: the symbol map's (config/symbols.txt) where it has them (few: most of nw4r has no symbol
 * in this DOL); the rest by address (utm_<5 hex>), each with what it calls, and the class of each
 * block by use (vtables, callers; NSMBW-Decomp's source/lib/nw4r as a reference for names only).
 * Data addresses are #defines named from the symbol map, the vtables by their functions' class, the
 * strings by their text, the rest D_<address> with their section; float constants from the DOL as
 * F_<value> (D_ for doubles). Field offsets stay numbers.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos: if / else, switch for the jump tables, for (;;) loops with GM_LOOP() on
 * every edge the PowerPC code branches back on, do { } while (0) blocks for merge points, a skip
 * flag where a jump leaves two constructs at once). The printf variants (CharWriter /
 * TextWriterBase Printf, VPrintf, the format-string widths and rects) take a dynamic stack buffer
 * (alloca: r1 moved by the buffer's size, r31 the frame pointer): their natives move R(1) as the
 * PowerPC code does and put it back to the frame before the return (R(10) = the caller's stack
 * pointer, as the epilogue leaves it). FExp and an AABB / frustum test make their frame after a few
 * loads: GM_FRAME. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */

/* ---- addresses: functions, vtables, strings, data */
#define FN_80229ED0                          0x80229ED0u /* fn_80229ED0 (a function) */
#define FN_80229F00                          0x80229F00u /* fn_80229F00 (a function) */
#define FN_8022A9C0                          0x8022A9C0u /* fn_8022A9C0 (a function) */
#define VT_8034CC40                          0x8034CC40u /* a vtable (its functions unnamed) */
#define VT_8034CCA8                          0x8034CCA8u /* a vtable (its functions unnamed) */
#define VT_8034CD10                          0x8034CD10u /* a vtable (its functions unnamed) */
#define D_8034D538                           0x8034D538u /* (.data) */
#define D_8034D640                           0x8034D640u /* (.data) */
#define STR_8034DF50                         0x8034DF50u /* "<%f, %f, %f>" */
#define D_803DA0C0                           0x803DA0C0u /* (.bss) */
#define D_803DA0D8                           0x803DA0D8u /* (.bss) */
#define D_80429990                           0x80429990u /* (.sdata) */
#define D_80429998                           0x80429998u /* (.sdata) */
#define D_8042999C                           0x8042999Cu /* (.sdata) */
#define STR_804299E8                         0x804299E8u /* "%s" */
#define D_804299EC                           0x804299ECu /* (.sdata) */
#define STR_804299F0                         0x804299F0u /* "VEC3" */
#define D_8042AC18                           0x8042AC18u /* (.sbss) */
#define D_8042AC20                           0x8042AC20u /* (.sbss) */
#define D_8042AC30                           0x8042AC30u /* (.sbss) */
#define D_8042AC38                           0x8042AC38u /* (.sbss) */
#define D_8042AC40                           0x8042AC40u /* (.sbss) */
#define D_8042AC50                           0x8042AC50u /* (.sbss) */
#define D_8042AC54                           0x8042AC54u /* (.sbss) */
#define D_8042AC58                           0x8042AC58u /* (.sbss) */
#define D_8042AC5C                           0x8042AC5Cu /* (.sbss) */
#define STR_8042E420                         0x8042E420u /* "C0" */
#define STR_8042E430                         0x8042E430u /* "C0" */
#define STR_8042E450                         0x8042E450u /* "C0" */

/* ---- float constants (.sdata2) */
#define F_3_40282E38                         0x8042E448u /* 3.4028234663852886e+38 */
#define F_0_E44C                             0x8042E44Cu /* 0.0 */
#define F_0_5_E458                           0x8042E458u /* 0.5 */
#define F_1_4427                             0x8042E480u /* 1.4426950216293335 */
#define F_0_693147                           0x8042E484u /* 0.6931471824645996 */
#define F_23_0831                            0x8042E488u /* 23.083120346069336 */
#define F_256                                0x8042E48Cu /* 256.0 */
#define F_1_E490                             0x8042E490u /* 1.0 */
#define F_0_5_E4E0                           0x8042E4E0u /* 0.5 */
#define F_0_E4E4                             0x8042E4E4u /* 0.0 */
#define F_1_E4F0                             0x8042E4F0u /* 1.0 */
#define F_2                                  0x8042E500u /* 2.0 */
#define F_4                                  0x8042E504u /* 4.0 */
#define F_M0_5                               0x8042E508u /* -0.5 */

/* ================================================================== ut::CharStrmReader (by use: the ReadNextChar variants - SJIS, UTF-16, CP1252, UTF-8) */

/* 0x80229240: a leaf */
static void utm_29240(GM_CTX) {
    R(7) = gm_u32(R(3) + 0);
    R(6) = gm_u8(R(7) + 0);
    R(0) = R(6) & 0x80u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(6) & 0xE0u;
        if (CMPS(R(0), 192) != 0) {
            R(4) = gm_u32(R(3) + 0);
            R(5) = rotl32(R(6), 12) & 0x1F000u;
            R(6) = gm_u8(R(7) + 1);
            R(7) = gm_u8(R(7) + 2);
            R(0) = R(4) + 3;
            R(5) = (rotl32(R(6), 6) & 0xFC0u) | (R(5) & ~0xFC0u);
            R(5) = (rotl32(R(7), 0) & 0x3Fu) | (R(5) & ~0x3Fu);
            gm_set_u32(R(3) + 0, R(0));
            R(6) = R(5) & 0xFFFFu;
        } else {
            R(0) = gm_u8(R(7) + 1);
            R(4) = gm_u32(R(3) + 0);
            R(5) = R(0) & 0x3Fu;
            R(5) = (rotl32(R(6), 6) & 0x7C0u) | (R(5) & ~0x7C0u);
            R(0) = R(4) + 2;
            gm_set_u32(R(3) + 0, R(0));
            R(6) = R(5);
        }
    } else {
        R(4) = gm_u32(R(3) + 0);
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 0, R(0));
    }
    R(3) = R(6);
}

/* 0x802292E0: a leaf */
static void utm_292e0(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(6) = R(3);
    R(4) = gm_u32(R(3) + 0);
    R(3) = gm_u8(R(5) + 0);
    R(0) = R(4) + 1;
    gm_set_u32(R(6) + 0, R(0));
}

/* 0x80229300: a leaf */
static void utm_29300(GM_CTX) {
    int brk_80229328 = 0;
    do {
        do {
            R(4) = gm_u32(R(3) + 0);
            R(0) = 0;
            R(5) = gm_u8(R(4) + 0);
            if (CMPU(R(5), 0x81u) >= 0) {
                if (CMPU(R(5), 0xA0u) < 0) {
                    break;
                }
            }
            if (CMPU(R(5), 0xE0u) < 0) {
                brk_80229328 = 1;
                break;
            }
        } while (0);
        if (brk_80229328) break;
        R(0) = 1;
    } while (0);
    brk_80229328 = 0;
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(3) + 0);
        R(6) = R(5);
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 0, R(0));
    } else {
        R(6) = gm_u8(R(4) + 1);
        R(6) = (rotl32(R(5), 8) & 0xFF00u) | (R(6) & ~0xFF00u);
        R(4) = gm_u32(R(3) + 0);
        R(0) = R(4) + 2;
        gm_set_u32(R(3) + 0, R(0));
    }
    R(3) = R(6);
}

/* ================================================================== ut::TagProcessorBase<char> (by use: its vtable, the dtor; the tab / newline processing) */

/* 0x80229370: calls __dl__FPv; a 16-byte frame */
static void utm_29370(GM_CTX) {
    I2_FN(0x80229370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80229398u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x802293B0: calls fn_8022DF30, fn_8022D440; a 80-byte frame */
static void utm_293b0(GM_CTX) {
    I2_FN(0x802293B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 10);
    NV_R(29, R(5));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(5) + 0));
        LFS(31, R(5) + 8);
        LFS(30, R(31) + 48);
        R(3) = R(31);
        BL(0x80229404u, hle_fn_8022DF30);
        STFS(R(31) + 44, 31);
        FS(0, F(30) + F(1));
        R(3) = 3;
        STFS(R(31) + 48, 0);
    } else {
        if (CMPS(R(4), 9) == 0) {
            NV_R(31, gm_u32(R(5) + 0));
            NV_R(30, gm_u32(R(31) + 88));
            if (CMPS(R(30), 0) > 0) {
                R(0) = gm_u8(R(31) + 67);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(31);
                    BL(0x80229444u, hle_fn_8022D440);
                } else {
                    LFS(1, R(31) + 68);
                }
                R(0) = 0x43300000u;
                R(3) = R(30) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(3));
                { uint32_t ea_ = STR_8042E420; ctx->f[2].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 8, R(0));
                LFS(4, R(31) + 44);
                { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                LFS(3, R(29) + 8);
                FS(0, F(0) - F(2));
                gm_set_u32(R(1) + 24, R(0));
                FS(4, F(4) - F(3));
                FS(1, F(0) * F(1));
                FS(0, F(4) / F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
                R(3) = gm_u32(R(1) + 20);
                R(0) = R(3) + 1;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 28, R(0));
                { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(0, F(1) * F(0));
                FS(0, F(3) + F(0));
                STFS(R(31) + 44, 0);
            }
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x802294E0: calls fn_8022DF30, fn_8022D4A0, fn_8022D440; a 96-byte frame */
static void utm_294e0(GM_CTX) {
    I2_FN(0x802294E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 10);
    NV_R(27, R(4));
    NV_R(28, R(6));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, gm_u32(R(6) + 0));
        LFS(0, R(30) + 44);
        STFS(R(4) + 8, 0);
        LFS(0, R(30) + 48);
        STFS(R(4) + 4, 0);
        NV_R(31, gm_u32(R(6) + 0));
        LFS(31, R(6) + 8);
        LFS(30, R(31) + 48);
        R(3) = R(31);
        BL(0x80229548u, hle_fn_8022DF30);
        STFS(R(31) + 44, 31);
        FS(0, F(30) + F(1));
        STFS(R(31) + 48, 0);
        LFS(0, R(30) + 44);
        STFS(R(27) + 0, 0);
        LFS(30, R(30) + 48);
        R(3) = gm_u32(R(28) + 0);
        BL(0x80229568u, hle_fn_8022D4A0);
        FS(0, F(30) + F(1));
        LFS(6, R(27) + 4);
        LFS(7, R(27) + 0);
        R(3) = 3;
        LFS(5, R(27) + 8);
        FS(2, F(0) - F(6));
        FS(3, F(5) - F(7));
        F(1) = (F(2) >= 0.0) ? F(6) : F(0);
        F(4) = (F(3) >= 0.0) ? F(7) : F(5);
        F(3) = (F(3) >= 0.0) ? F(5) : F(7);
        STFS(R(27) + 4, 1);
        F(0) = (F(2) >= 0.0) ? F(0) : F(6);
        STFS(R(27) + 0, 4);
        STFS(R(27) + 8, 3);
        STFS(R(27) + 12, 0);
    } else {
        if (CMPS(R(5), 9) == 0) {
            NV_R(29, gm_u32(R(6) + 0));
            LFS(0, R(29) + 44);
            STFS(R(4) + 0, 0);
            NV_R(31, gm_u32(R(6) + 0));
            NV_R(30, gm_u32(R(31) + 88));
            if (CMPS(R(30), 0) > 0) {
                R(0) = gm_u8(R(31) + 67);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(31);
                    BL(0x802295E0u, hle_fn_8022D440);
                } else {
                    LFS(1, R(31) + 68);
                }
                R(0) = 0x43300000u;
                R(3) = R(30) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(3));
                { uint32_t ea_ = STR_8042E420; ctx->f[2].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 8, R(0));
                LFS(4, R(31) + 44);
                { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                LFS(3, R(28) + 8);
                FS(0, F(0) - F(2));
                gm_set_u32(R(1) + 24, R(0));
                FS(4, F(4) - F(3));
                FS(1, F(0) * F(1));
                FS(0, F(4) / F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
                R(3) = gm_u32(R(1) + 20);
                R(0) = R(3) + 1;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 28, R(0));
                { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(0, F(1) * F(0));
                FS(0, F(3) + F(0));
                STFS(R(31) + 44, 0);
            }
            LFS(0, R(29) + 44);
            R(3) = R(29);
            STFS(R(27) + 8, 0);
            LFS(0, R(29) + 48);
            STFS(R(27) + 4, 0);
            BL(0x80229658u, hle_fn_8022D4A0);
            LFS(2, R(27) + 4);
            R(3) = 1;
            LFS(6, R(27) + 0);
            FS(0, F(2) + F(1));
            LFS(4, R(27) + 8);
            FS(1, F(4) - F(6));
            FS(3, F(0) - F(2));
            F(5) = (F(1) >= 0.0) ? F(6) : F(4);
            F(4) = (F(1) >= 0.0) ? F(4) : F(6);
            F(1) = (F(3) >= 0.0) ? F(2) : F(0);
            STFS(R(27) + 0, 5);
            F(0) = (F(3) >= 0.0) ? F(0) : F(2);
            STFS(R(27) + 8, 4);
            STFS(R(27) + 4, 1);
            STFS(R(27) + 12, 0);
        } else {
            R(3) = 0;
        }
    }
    R(11) = R(1) + 64;
    BL(0x802296B4u, __restore_gpr_entry_802DCDC0);
}

/* 0x802296D0: calls fn_8022DF30; a 48-byte frame */
static void utm_296d0(GM_CTX) {
    I2_FN(0x802296D0u);
    NV_R(31, gm_u32(R(4) + 0));
    LFS(30, R(4) + 8);
    LFS(31, R(31) + 48);
    R(3) = R(31);
    BL(0x80229704u, hle_fn_8022DF30);
    STFS(R(31) + 44, 30);
    FS(0, F(31) + F(1));
    STFS(R(31) + 48, 0);
}

/* 0x80229740: calls fn_8022D440; a 48-byte frame */
static void utm_29740(GM_CTX) {
    I2_FN(0x80229740u);
    NV_R(29, R(4));
    NV_R(30, gm_u32(R(4) + 0));
    NV_R(31, gm_u32(R(30) + 88));
    if (CMPS(R(31), 0) > 0) {
        R(0) = gm_u8(R(30) + 67);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x80229788u, hle_fn_8022D440);
        } else {
            LFS(1, R(30) + 68);
        }
        R(0) = 0x43300000u;
        R(3) = R(31) ^ 0x80000000u;
        gm_set_u32(R(1) + 12, R(3));
        { uint32_t ea_ = STR_8042E420; ctx->f[2].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 8, R(0));
        LFS(4, R(30) + 44);
        { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        LFS(3, R(29) + 8);
        FS(0, F(0) - F(2));
        gm_set_u32(R(1) + 24, R(0));
        FS(4, F(4) - F(3));
        FS(1, F(0) * F(1));
        FS(0, F(4) / F(1));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
        R(3) = gm_u32(R(1) + 20);
        R(0) = R(3) + 1;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 28, R(0));
        { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
        FS(0, F(3) + F(0));
        STFS(R(30) + 44, 0);
    }
}

/* ================================================================== ut::TagProcessorBase<wchar_t> (by use: the same functions for wide text) */

/* 0x80229820: calls __dl__FPv; a 16-byte frame */
static void utm_29820(GM_CTX) {
    I2_FN(0x80229820u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80229848u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80229B80: calls fn_802308D0; a 48-byte frame */
static void utm_29b80(GM_CTX) {
    I2_FN(0x80229B80u);
    NV_R(31, gm_u32(R(4) + 0));
    LFS(30, R(4) + 8);
    LFS(31, R(31) + 48);
    R(3) = R(31);
    BL(0x80229BB4u, hle_fn_802308D0);
    STFS(R(31) + 44, 30);
    FS(0, F(31) + F(1));
    STFS(R(31) + 48, 0);
}

/* 0x80229BF0: calls fn_8022D440; a 48-byte frame */
static void utm_29bf0(GM_CTX) {
    I2_FN(0x80229BF0u);
    NV_R(29, R(4));
    NV_R(30, gm_u32(R(4) + 0));
    NV_R(31, gm_u32(R(30) + 88));
    if (CMPS(R(31), 0) > 0) {
        R(0) = gm_u8(R(30) + 67);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x80229C38u, hle_fn_8022D440);
        } else {
            LFS(1, R(30) + 68);
        }
        R(0) = 0x43300000u;
        R(3) = R(31) ^ 0x80000000u;
        gm_set_u32(R(1) + 12, R(3));
        { uint32_t ea_ = STR_8042E420; ctx->f[2].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 8, R(0));
        LFS(4, R(30) + 44);
        { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        LFS(3, R(29) + 8);
        FS(0, F(0) - F(2));
        gm_set_u32(R(1) + 24, R(0));
        FS(4, F(4) - F(3));
        FS(1, F(0) * F(1));
        FS(0, F(4) / F(1));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
        R(3) = gm_u32(R(1) + 20);
        R(0) = R(3) + 1;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 28, R(0));
        { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
        FS(0, F(3) + F(0));
        STFS(R(30) + 44, 0);
    }
}

/* ================================================================== ut::IOStream / ut::FileStream (by use: the base classes' small virtuals, the file position) */

/* 0x80229CC0: a leaf */
static void utm_29cc0(GM_CTX) {
    R(3) = 0;
}

/* 0x80229CD0: a leaf */
static void utm_29cd0(GM_CTX) {
    R(3) = 0;
}

/* 0x80229CE0: a leaf */
static void utm_29ce0(GM_CTX) {
    R(3) = 0;
}

/* 0x80229CF0: a leaf */
static void utm_29cf0(GM_CTX) {
    R(3) = 0;
}

/* 0x80229D00: a leaf */
static void utm_29d00(GM_CTX) {
    R(3) = 1;
}

/* 0x80229D10: a leaf */
static void utm_29d10(GM_CTX) {
    R(3) = 1;
}

/* 0x80229D20: a leaf */
static void utm_29d20(GM_CTX) {
    R(3) = 1;
}

/* 0x80229D40: a leaf */
static void utm_29d40(GM_CTX) {

}

/* 0x80229D50: a leaf */
static void utm_29d50(GM_CTX) {
    R(3) = 1;
}

/* 0x80229DD0: a leaf */
static void utm_29dd0(GM_CTX) {
    R(5) = gm_u32(R(3) + 4);
    R(6) = 0;
    R(0) = R(6) ^ 0x80000000u;
    R(5) = R(5) + R(4);
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(5)) + 1; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(0)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(0)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(4) = (uint32_t)-(int32_t)R(4);
    CR0(ctx, R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(3) + 4, R(5));
        if (CMPU(R(5), R(0)) < 0) {
            R(5) = R(0);
        }
        gm_set_u32(R(3) + 0, R(5));
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 4, R(0));
    }
    R(3) = gm_u32(R(3) + 4);
}

/* 0x80229EB0: a leaf */
static void utm_29eb0(GM_CTX) {
    R(3) = D_8042AC18;
}

/* 0x80229ED0: virtual calls */
static void utm_29ed0(GM_CTX) {
    R(4) = gm_u32(R(4) + 60);
    R(0) = 0;
    gm_set_u8(R(4) + 108, R(0));
    gm_set_u32(R(4) + 8, R(3));
    R(12) = gm_u32(R(4) + 12);
    if (CMPS(R(12), 0) != 0) {
        R(5) = gm_u32(R(4) + 16);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80229F00: virtual calls */
static void utm_29f00(GM_CTX) {
    R(4) = gm_u32(R(4) + 60);
    R(0) = 0;
    gm_set_u8(R(4) + 36, R(0));
    R(12) = gm_u32(R(4) + 28);
    if (CMPS(R(12), 0) != 0) {
        R(5) = gm_u32(R(4) + 32);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* ================================================================== ut::DvdFileStream (by use: DVDFastOpen / DVDReadPrio / DVDReadAsyncPrio / DVDCancel) */

/* 0x8022A120: calls __dl__FPv; virtual calls; a 16-byte frame */
static void utm_2a120(GM_CTX) {
    I2_FN(0x8022A120u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 109);
        R(4) = GM_HA(VT_8034CC40);
        R(4) = VT_8034CC40;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x8022A16Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8022A17Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8022A280: calls DVDReadAsyncPrio, fn_80229D60; a 32-byte frame */
static void utm_2a280(GM_CTX) {
    I2_FN(0x8022A280u);
    NV_R(31, R(3));
    NV_R(30, R(5));
    R(8) = gm_u32(R(3) + 24);
    R(9) = gm_u32(R(3) + 20);
    R(5) = R(8) + R(5);
    R(5) = R(5) + 31;
    R(0) = R(9) + 31;
    R(5) = R(5) & 0xFFFFFFE0u;
    R(0) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(5), R(0)) > 0) {
        R(5) = R(9) - R(8);
        R(0) = R(5) + 31;
        NV_R(30, R(0) & 0xFFFFFFE0u);
    }
    R(11) = gm_u32(R(3) + 24);
    R(9) = 1;
    R(10) = gm_u32(R(3) + 20);
    R(5) = R(30);
    R(8) = R(11) + R(30);
    gm_set_u32(R(3) + 12, R(6));
    R(6) = R(8) + 31;
    R(0) = R(10) + 31;
    R(6) = R(6) & 0xFFFFFFE0u;
    gm_set_u32(R(3) + 16, R(7));
    R(0) = R(0) & 0xFFFFFFE0u;
    cr_cmp_u(ctx, 0, R(6), R(0));
    gm_set_u8(R(3) + 108, R(9));
    if (CR_BIT(ctx, 1)) {
        R(5) = R(10) - R(11);
        R(0) = R(5) + 31;
        R(5) = R(0) & 0xFFFFFFE0u;
    }
    R(8) = gm_u32(R(3) + 104);
    R(7) = GM_HA(FN_80229ED0);
    R(6) = R(11);
    R(3) = R(3) + 40;
    R(7) = FN_80229ED0;
    BL(0x8022A32Cu, DVDReadAsyncPrio_801CAA30);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    NV_R(29, rotl32(R(0), 1) & 0x1u);
    CR0(ctx, R(29));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 108, R(0));
    } else {
        R(4) = R(30);
        R(3) = R(31) + 20;
        BL(0x8022A348u, hle_fn_80229D60);
    }
    R(3) = R(29);
}

/* 0x8022A380: calls _Z11DVDReadPrioP9DVDHandlePviii */
static void utm_2a380(GM_CTX) {
    R(6) = gm_u32(R(3) + 24);
    R(8) = gm_u32(R(3) + 20);
    R(7) = R(6) + R(5);
    R(7) = R(7) + 31;
    R(0) = R(8) + 31;
    R(7) = R(7) & 0xFFFFFFE0u;
    R(0) = R(0) & 0xFFFFFFE0u;
    if (CMPU(R(7), R(0)) > 0) {
        R(5) = R(8) - R(6);
        R(0) = R(5) + 31;
        R(5) = R(0) & 0xFFFFFFE0u;
    }
    R(7) = gm_u32(R(3) + 104);
    R(3) = R(3) + 40;
    hle__Z11DVDReadPrioP9DVDHandlePviii(ctx, base);
}

/* 0x8022A3C0: calls DVDReadAsyncPrio; a 16-byte frame */
static void utm_2a3c0(GM_CTX) {
    I2_FN(0x8022A3C0u);
    R(9) = 1;
    R(11) = gm_u32(R(3) + 24);
    R(10) = gm_u32(R(3) + 20);
    R(8) = R(11) + R(5);
    gm_set_u32(R(3) + 12, R(6));
    R(6) = R(8) + 31;
    R(0) = R(10) + 31;
    R(6) = R(6) & 0xFFFFFFE0u;
    gm_set_u32(R(3) + 16, R(7));
    R(0) = R(0) & 0xFFFFFFE0u;
    cr_cmp_u(ctx, 0, R(6), R(0));
    gm_set_u8(R(3) + 108, R(9));
    if (CR_BIT(ctx, 1)) {
        R(5) = R(10) - R(11);
        R(0) = R(5) + 31;
        R(5) = R(0) & 0xFFFFFFE0u;
    }
    R(8) = gm_u32(R(3) + 104);
    R(7) = GM_HA(FN_80229ED0);
    R(6) = R(11);
    R(3) = R(3) + 40;
    R(7) = FN_80229ED0;
    BL(0x8022A424u, DVDReadAsyncPrio_801CAA30);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8022A450: calls DVDCancel */
static void utm_2a450(GM_CTX) {
    R(3) = R(3) + 40;
    hle_DVDCancel(ctx, base);
}

/* 0x8022A460: calls fn_801CF060; a 16-byte frame */
static void utm_2a460(GM_CTX) {
    I2_FN(0x8022A460u);
    NV_R(31, R(3));
    gm_set_u32(R(3) + 28, R(4));
    R(4) = GM_HA(FN_80229F00);
    R(4) = FN_80229F00;
    gm_set_u32(R(3) + 32, R(5));
    R(3) = R(3) + 40;
    BL(0x8022A48Cu, fn_801CF060);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 36, R(0));
    }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* ================================================================== ut::DvdLockedFileStream (by use: a DvdFileStream behind a mutex and a thread queue) */

/* 0x8022A4C0: a leaf */
static void utm_2a4c0(GM_CTX) {
    R(3) = 32;
}

/* 0x8022A4D0: a leaf */
static void utm_2a4d0(GM_CTX) {
    R(3) = 32;
}

/* 0x8022A4E0: a leaf */
static void utm_2a4e0(GM_CTX) {
    R(3) = 4;
}

/* 0x8022A4F0: a leaf */
static void utm_2a4f0(GM_CTX) {
    R(3) = 1;
}

/* 0x8022A500: a leaf */
static void utm_2a500(GM_CTX) {
    R(3) = 0;
}

/* 0x8022A530: a leaf */
static void utm_2a530(GM_CTX) {
    R(3) = 1;
}

/* 0x8022A540: a leaf */
static void utm_2a540(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
}

/* 0x8022A550: a leaf */
static void utm_2a550(GM_CTX) {
    R(3) = gm_u32(R(3) + 24);
}

/* 0x8022A560: a leaf */
static void utm_2a560(GM_CTX) {
    R(3) = gm_u8(R(3) + 108);
}

/* 0x8022A570: a leaf */
static void utm_2a570(GM_CTX) {
    R(3) = D_8042AC20;
}

/* 0x8022A590: calls fn_80229F30, OSDisableInterrupts, OSInitMutex, OSInitThreadQueue,
 * OSRestoreInterrupts; a 16-byte frame */
static void utm_2a590(GM_CTX) {
    I2_FN(0x8022A590u);
    NV_R(30, R(3));
    BL(0x8022A5ACu, hle_fn_80229F30);
    R(3) = GM_HA(VT_8034CCA8);
    R(0) = 0;
    R(3) = VT_8034CCA8;
    gm_set_u32(R(30) + 0, R(3));
    gm_set_u8(R(30) + 111, R(0));
    BL(0x8022A5C4u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(D_8042AC38);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(3) = GM_HA(D_803DA0C0);
        R(3) = D_803DA0C0;
        BL(0x8022A5E0u, OSInitMutex_801B2E20);
        R(3) = D_8042AC30;
        BL(0x8022A5E8u, hle_OSInitThreadQueue);
        R(0) = 1;
        gm_set_u8(D_8042AC38, R(0));
    }
    R(3) = R(31);
    BL(0x8022A5F8u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x8022A620: calls fn_80229FF0, OSDisableInterrupts, OSInitMutex, OSInitThreadQueue,
 * OSRestoreInterrupts; a 16-byte frame */
static void utm_2a620(GM_CTX) {
    I2_FN(0x8022A620u);
    NV_R(30, R(3));
    BL(0x8022A63Cu, hle_fn_80229FF0);
    R(3) = GM_HA(VT_8034CCA8);
    R(0) = 0;
    R(3) = VT_8034CCA8;
    gm_set_u32(R(30) + 0, R(3));
    gm_set_u8(R(30) + 111, R(0));
    BL(0x8022A654u, OSDisableInterrupts_801B1140);
    R(0) = gm_u8(D_8042AC38);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(3) = GM_HA(D_803DA0C0);
        R(3) = D_803DA0C0;
        BL(0x8022A670u, OSInitMutex_801B2E20);
        R(3) = D_8042AC30;
        BL(0x8022A678u, hle_OSInitThreadQueue);
        R(0) = 1;
        gm_set_u8(D_8042AC38, R(0));
    }
    R(3) = R(31);
    BL(0x8022A688u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x8022A6B0: calls fn_8022A120, __dl__FPv; a 16-byte frame */
static void utm_2a6b0(GM_CTX) {
    I2_FN(0x8022A6B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8022A6DCu, hle_fn_8022A120);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8022A6ECu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8022A750: calls OSDisableInterrupts, OSSleepThread, OSRestoreInterrupts, OSTryLockMutex,
 * fn_8022A1F0, OSUnlockMutex, fn_801B5D80; a 32-byte frame */
static void utm_2a750(GM_CTX) {
    I2_FN(0x8022A750u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    BL(0x8022A774u, OSDisableInterrupts_801B1140);
    NV_R(30, R(3));
    NV_R(31, 0x803E0000u);
    for (;;) {
        R(3) = R(31) - 24384;
        BL(0x8022A7ACu, OSTryLockMutex_801B3080);
        if (CMPS(R(3), 0) == 0) {
            GM_LOOP();
            R(3) = D_8042AC30;
            BL(0x8022A788u, OSSleepThread_801B5C90);
            R(0) = gm_u8(R(27) + 111);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(30);
                BL(0x8022A79Cu, hle_OSRestoreInterrupts);
                R(0) = 0;
                break;
            }
        } else {
            R(3) = R(30);
            BL(0x8022A7BCu, hle_OSRestoreInterrupts);
            R(0) = 1;
            break;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x8022A7E0u, hle_fn_8022A1F0);
        NV_R(31, R(3));
        BL(0x8022A7E8u, OSDisableInterrupts_801B1140);
        R(4) = GM_HA(D_803DA0C0);
        NV_R(30, R(3));
        R(3) = D_803DA0C0;
        BL(0x8022A7F8u, OSUnlockMutex_801B2F40);
        R(3) = D_8042AC30;
        BL(0x8022A800u, fn_801B5D80);
        R(3) = R(30);
        BL(0x8022A808u, hle_OSRestoreInterrupts);
        R(3) = R(31);
    } else {
        R(3) = -3;
    }
    R(11) = R(1) + 32;
}

/* 0x8022A830: calls OSDisableInterrupts, OSSleepThread, OSRestoreInterrupts, OSTryLockMutex,
 * fn_8022A380, OSUnlockMutex, fn_801B5D80; a 32-byte frame */
static void utm_2a830(GM_CTX) {
    I2_FN(0x8022A830u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    BL(0x8022A854u, OSDisableInterrupts_801B1140);
    NV_R(30, R(3));
    NV_R(31, 0x803E0000u);
    for (;;) {
        R(3) = R(31) - 24384;
        BL(0x8022A88Cu, OSTryLockMutex_801B3080);
        if (CMPS(R(3), 0) == 0) {
            GM_LOOP();
            R(3) = D_8042AC30;
            BL(0x8022A868u, OSSleepThread_801B5C90);
            R(0) = gm_u8(R(27) + 111);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(30);
                BL(0x8022A87Cu, hle_OSRestoreInterrupts);
                R(0) = 0;
                break;
            }
        } else {
            R(3) = R(30);
            BL(0x8022A89Cu, hle_OSRestoreInterrupts);
            R(0) = 1;
            break;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x8022A8C0u, hle_fn_8022A380);
        NV_R(31, R(3));
        BL(0x8022A8C8u, OSDisableInterrupts_801B1140);
        R(4) = GM_HA(D_803DA0C0);
        NV_R(30, R(3));
        R(3) = D_803DA0C0;
        BL(0x8022A8D8u, OSUnlockMutex_801B2F40);
        R(3) = D_8042AC30;
        BL(0x8022A8E0u, fn_801B5D80);
        R(3) = R(30);
        BL(0x8022A8E8u, hle_OSRestoreInterrupts);
        R(3) = R(31);
    } else {
        R(3) = -3;
    }
    R(11) = R(1) + 32;
}

/* 0x8022A910: calls OSDisableInterrupts, fn_801B5D80, OSRestoreInterrupts, fn_8022A450; a 16-byte
 * frame */
static void utm_2a910(GM_CTX) {
    I2_FN(0x8022A910u);
    NV_R(30, R(3));
    BL(0x8022A92Cu, OSDisableInterrupts_801B1140);
    R(0) = 1;
    gm_set_u8(R(30) + 111, R(0));
    NV_R(31, R(3));
    R(3) = D_8042AC30;
    BL(0x8022A940u, fn_801B5D80);
    R(3) = R(31);
    BL(0x8022A948u, hle_OSRestoreInterrupts);
    R(3) = R(30);
    BL(0x8022A950u, hle_fn_8022A450);
}

/* ================================================================== ut::NandFileStream (by use: NANDOpen / NANDRead / NANDWrite and the async forms) */

/* 0x8022A970: a leaf */
static void utm_2a970(GM_CTX) {
    R(3) = 0;
}

/* 0x8022A980: a leaf */
static void utm_2a980(GM_CTX) {
    R(3) = 0;
}

/* 0x8022A990: a leaf */
static void utm_2a990(GM_CTX) {
    R(3) = 0;
}

/* 0x8022A9C0: virtual calls */
static void utm_2a9c0(GM_CTX) {
    R(4) = gm_u32(R(4) + 328);
    R(0) = 0;
    gm_set_u8(R(4) + 362, R(0));
    gm_set_u32(R(4) + 8, R(3));
    R(12) = gm_u32(R(4) + 12);
    if (CMPS(R(12), 0) != 0) {
        R(5) = gm_u32(R(4) + 16);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8022A9F0: calls fn_8022AB50; a 16-byte frame */
static void utm_2a9f0(GM_CTX) {
    I2_FN(0x8022A9F0u);
    R(6) = GM_HA(VT_8034CD10);
    R(0) = 0;
    R(6) = VT_8034CD10;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(6));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u8(R(3) + 360, R(0));
    gm_set_u8(R(3) + 361, R(0));
    gm_set_u8(R(3) + 363, R(0));
    gm_set_u8(R(3) + 364, R(0));
    gm_set_u8(R(3) + 4, R(0));
    gm_set_u8(R(3) + 362, R(0));
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 356, R(3));
    BL(0x8022AA48u, hle_fn_8022AB50);
    R(3) = R(31);
}

/* 0x8022AA60: calls fn_8022AC40; a 16-byte frame */
static void utm_2aa60(GM_CTX) {
    I2_FN(0x8022AA60u);
    R(7) = GM_HA(VT_8034CD10);
    R(0) = 0;
    R(7) = VT_8034CD10;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(7));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u8(R(3) + 360, R(0));
    gm_set_u8(R(3) + 361, R(0));
    gm_set_u8(R(3) + 363, R(0));
    gm_set_u8(R(3) + 364, R(0));
    gm_set_u8(R(3) + 4, R(0));
    gm_set_u8(R(3) + 362, R(0));
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 356, R(3));
    BL(0x8022AAB8u, hle_fn_8022AC40);
    R(3) = R(31);
}

/* 0x8022AAD0: calls __dl__FPv; virtual calls; a 16-byte frame */
static void utm_2aad0(GM_CTX) {
    I2_FN(0x8022AAD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 363);
        R(4) = GM_HA(VT_8034CD10);
        R(4) = VT_8034CD10;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x8022AB1Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8022AB2Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8022AB50: calls fn_801D95B0, fn_801D9040, fn_801D9850, fn_80229E20; virtual calls; a 32-byte
 * frame */
static void utm_2ab50(GM_CTX) {
    I2_FN(0x8022AB50u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 363);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8022AB90u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(31) & 0x1u;
    R(0) = rotl32(R(31), 31) & 0x1u;
    gm_set_u8(R(29) + 360, R(3));
    R(3) = R(30);
    R(4) = R(29) + 216;
    R(5) = R(31) & 0xFFu;
    gm_set_u8(R(29) + 361, R(0));
    BL(0x8022ABB0u, fn_801D95B0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(29) + 360);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29) + 216;
            R(4) = R(1) + 8;
            BL(0x8022ABD8u, fn_801D9040);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u32(R(1) + 8);
                gm_set_u32(R(29) + 20, R(0));
            } else {
                R(3) = R(29) + 216;
                BL(0x8022ABE8u, fn_801D9850);
                R(3) = 0;
                return;
            }
        }
        R(3) = R(29) + 20;
        R(4) = 0;
        R(5) = 0;
        BL(0x8022AC08u, hle_fn_80229E20);
        R(0) = 1;
        gm_set_u8(R(29) + 363, R(0));
        R(3) = 1;
        gm_set_u8(R(29) + 364, R(0));
        gm_set_u8(R(29) + 4, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x8022AC40: calls fn_801D9040, fn_801D9850, fn_80229E20; virtual calls; a 144-byte frame */
static void utm_2ac40(GM_CTX) {
    I2_FN(0x8022AC40u);
    R(0) = gm_u8(R(3) + 363);
    NV_R(29, R(3));
    NV_R(30, R(4));
    NV_R(14, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, R(6));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8022AC80u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    NV_R(15, gm_u32(R(30) + 92));
    NV_R(16, R(14) & 0x1u);
    CR0(ctx, R(16));
    gm_set_u32(R(1) + 60, R(15));
    NV_R(17, rotl32(R(14), 31) & 0x1u);
    NV_R(15, gm_u32(R(30) + 96));
    R(0) = gm_u32(R(30) + 84);
    gm_set_u32(R(1) + 12, R(15));
    NV_R(15, gm_u32(R(30) + 100));
    gm_set_u32(R(1) + 16, R(15));
    NV_R(15, gm_u32(R(30) + 104));
    gm_set_u32(R(29) + 300, R(0));
    R(0) = gm_u32(R(1) + 60);
    gm_set_u32(R(1) + 20, R(15));
    NV_R(15, gm_u32(R(30) + 108));
    gm_set_u32(R(29) + 308, R(0));
    R(0) = gm_u32(R(1) + 12);
    gm_set_u32(R(1) + 24, R(15));
    NV_R(15, gm_u32(R(30) + 112));
    gm_set_u32(R(29) + 312, R(0));
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(R(1) + 28, R(15));
    NV_R(15, gm_u32(R(30) + 116));
    gm_set_u32(R(29) + 316, R(0));
    R(0) = gm_u32(R(1) + 20);
    gm_set_u32(R(1) + 32, R(15));
    NV_R(15, gm_u32(R(30) + 120));
    gm_set_u32(R(29) + 320, R(0));
    R(0) = gm_u32(R(1) + 24);
    gm_set_u32(R(1) + 36, R(15));
    NV_R(15, gm_u32(R(30) + 124));
    gm_set_u32(R(29) + 324, R(0));
    R(0) = gm_u32(R(1) + 28);
    gm_set_u32(R(1) + 40, R(15));
    NV_R(15, gm_u32(R(30) + 128));
    gm_set_u32(R(29) + 328, R(0));
    R(0) = gm_u32(R(1) + 32);
    gm_set_u32(R(1) + 44, R(15));
    NV_R(15, gm_u32(R(30) + 132));
    gm_set_u32(R(29) + 332, R(0));
    R(0) = gm_u32(R(1) + 36);
    gm_set_u32(R(1) + 48, R(15));
    NV_R(15, gm_u8(R(30) + 136));
    gm_set_u32(R(29) + 336, R(0));
    R(0) = gm_u32(R(1) + 40);
    gm_set_u32(R(1) + 52, R(15));
    NV_R(15, gm_u8(R(30) + 137));
    gm_set_u32(R(29) + 340, R(0));
    R(0) = gm_u32(R(1) + 44);
    gm_set_u32(R(1) + 56, R(15));
    NV_R(18, gm_u32(R(30) + 0));
    gm_set_u32(R(29) + 344, R(0));
    R(0) = gm_u32(R(1) + 48);
    gm_set_u32(R(29) + 348, R(0));
    R(0) = gm_u32(R(1) + 52);
    NV_R(19, gm_u32(R(30) + 4));
    NV_R(20, gm_u32(R(30) + 8));
    NV_R(21, gm_u32(R(30) + 12));
    NV_R(22, gm_u32(R(30) + 16));
    NV_R(23, gm_u32(R(30) + 20));
    NV_R(24, gm_u32(R(30) + 24));
    NV_R(25, gm_u32(R(30) + 28));
    NV_R(26, gm_u32(R(30) + 32));
    NV_R(27, gm_u32(R(30) + 36));
    NV_R(28, gm_u32(R(30) + 40));
    R(12) = gm_u32(R(30) + 44);
    R(11) = gm_u32(R(30) + 48);
    R(10) = gm_u32(R(30) + 52);
    R(9) = gm_u32(R(30) + 56);
    R(8) = gm_u32(R(30) + 60);
    R(7) = gm_u32(R(30) + 64);
    R(6) = gm_u32(R(30) + 68);
    R(5) = gm_u32(R(30) + 72);
    R(4) = gm_u32(R(30) + 76);
    R(3) = gm_u32(R(30) + 80);
    NV_R(14, gm_u32(R(30) + 88));
    NV_R(15, gm_u8(R(30) + 138));
    gm_set_u8(R(29) + 352, R(0));
    R(0) = gm_u32(R(1) + 56);
    gm_set_u8(R(29) + 360, R(16));
    gm_set_u8(R(29) + 361, R(17));
    gm_set_u32(R(29) + 216, R(18));
    gm_set_u32(R(29) + 220, R(19));
    gm_set_u32(R(29) + 224, R(20));
    gm_set_u32(R(29) + 228, R(21));
    gm_set_u32(R(29) + 232, R(22));
    gm_set_u32(R(29) + 236, R(23));
    gm_set_u32(R(29) + 240, R(24));
    gm_set_u32(R(29) + 244, R(25));
    gm_set_u32(R(29) + 248, R(26));
    gm_set_u32(R(29) + 252, R(27));
    gm_set_u32(R(29) + 256, R(28));
    gm_set_u32(R(29) + 260, R(12));
    gm_set_u32(R(29) + 264, R(11));
    gm_set_u32(R(29) + 268, R(10));
    gm_set_u32(R(29) + 272, R(9));
    gm_set_u32(R(29) + 276, R(8));
    gm_set_u32(R(29) + 280, R(7));
    gm_set_u32(R(29) + 284, R(6));
    gm_set_u32(R(29) + 288, R(5));
    gm_set_u32(R(29) + 292, R(4));
    gm_set_u32(R(29) + 296, R(3));
    gm_set_u32(R(29) + 304, R(14));
    gm_set_u8(R(29) + 353, R(0));
    gm_set_u8(R(29) + 354, R(15));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 216;
        R(4) = R(1) + 8;
        BL(0x8022AE30u, fn_801D9040);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(1) + 8);
            gm_set_u32(R(29) + 20, R(0));
        } else {
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(29) + 216;
                BL(0x8022AE48u, fn_801D9850);
            }
            R(3) = 0;
            R(11) = R(1) + 144;
            return;
        }
    }
    R(3) = R(29) + 20;
    R(4) = 0;
    R(5) = 0;
    BL(0x8022AE68u, hle_fn_80229E20);
    R(3) = 0;
    R(0) = 1;
    gm_set_u8(R(29) + 363, R(3));
    R(3) = 1;
    gm_set_u8(R(29) + 364, R(31));
    gm_set_u8(R(29) + 4, R(0));
    R(11) = R(1) + 144;
}

/* 0x8022AEA0: calls fn_801D9850; a 16-byte frame */
static void utm_2aea0(GM_CTX) {
    I2_FN(0x8022AEA0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 364);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 4);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 216;
            BL(0x8022AED4u, fn_801D9850);
            R(0) = 0;
            gm_set_u8(R(31) + 4, R(0));
        }
    }
}

/* 0x8022AEF0: calls fn_801D8BD0, NANDWrite, fn_80229D60; a 32-byte frame */
static void utm_2aef0(GM_CTX) {
    I2_FN(0x8022AEF0u);
    NV_R(31, R(5));
    R(5) = 0;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 24);
    R(3) = R(3) + 216;
    BL(0x8022AF24u, fn_801D8BD0);
    R(4) = R(30);
    R(5) = R(31);
    R(3) = R(29) + 216;
    BL(0x8022AF34u, NANDWrite_801D89F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 1)) {
        R(4) = R(31);
        R(3) = R(29) + 20;
        BL(0x8022AF4Cu, hle_fn_80229D60);
    }
    R(3) = R(31);
}

/* 0x8022AF70: calls fn_801D8BD0, NANDWriteAsync, fn_80229D60; a 32-byte frame */
static void utm_2af70(GM_CTX) {
    I2_FN(0x8022AF70u);
    R(0) = 1;
    NV_R(31, R(4));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(3));
    gm_set_u32(R(3) + 12, R(6));
    R(4) = gm_u32(R(3) + 24);
    gm_set_u32(R(3) + 16, R(7));
    gm_set_u8(R(3) + 362, R(0));
    R(3) = R(3) + 216;
    BL(0x8022AFB4u, fn_801D8BD0);
    R(6) = GM_HA(FN_8022A9C0);
    R(4) = R(31);
    R(5) = R(30);
    R(3) = R(29) + 216;
    R(6) = FN_8022A9C0;
    R(7) = R(29) + 28;
    BL(0x8022AFD0u, NANDWriteAsync_801D8A60);
    R(0) = cntlzw(R(3));
    NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
    CR0(ctx, R(31));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(29) + 362, R(0));
    } else {
        R(4) = R(30);
        R(3) = R(29) + 20;
        BL(0x8022AFE8u, hle_fn_80229D60);
    }
    R(3) = R(31);
}

/* 0x8022B020: calls fn_801D8BD0, fn_801D8AE0, fn_80229DD0; a 32-byte frame */
static void utm_2b020(GM_CTX) {
    I2_FN(0x8022B020u);
    NV_R(31, R(5));
    R(5) = 0;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 24);
    R(3) = R(3) + 216;
    BL(0x8022B054u, fn_801D8BD0);
    R(4) = R(30);
    R(5) = R(31);
    R(3) = R(29) + 216;
    BL(0x8022B064u, fn_801D8AE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 1)) {
        R(4) = R(31);
        R(3) = R(29) + 20;
        BL(0x8022B07Cu, hle_fn_80229DD0);
    }
    R(3) = R(31);
}

/* 0x8022B0A0: calls fn_801D8BD0, fn_801D8B50, fn_80229DD0; a 32-byte frame */
static void utm_2b0a0(GM_CTX) {
    I2_FN(0x8022B0A0u);
    R(0) = 1;
    NV_R(31, R(4));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(3));
    gm_set_u32(R(3) + 12, R(6));
    R(4) = gm_u32(R(3) + 24);
    gm_set_u32(R(3) + 16, R(7));
    gm_set_u8(R(3) + 362, R(0));
    R(3) = R(3) + 216;
    BL(0x8022B0E4u, fn_801D8BD0);
    R(6) = GM_HA(FN_8022A9C0);
    R(4) = R(31);
    R(5) = R(30);
    R(3) = R(29) + 216;
    R(6) = FN_8022A9C0;
    R(7) = R(29) + 28;
    BL(0x8022B100u, fn_801D8B50);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(29) + 362, R(0));
    } else {
        R(4) = R(30);
        R(3) = R(29) + 20;
        BL(0x8022B118u, hle_fn_80229DD0);
    }
    R(0) = cntlzw(R(31));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8022B150: calls fn_80229E20 */
static void utm_2b150(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_80229E20(ctx, base);
}

/* 0x8022B160: a leaf */
static void utm_2b160(GM_CTX) {
    R(3) = 32;
}

/* 0x8022B170: a leaf */
static void utm_2b170(GM_CTX) {
    R(3) = 32;
}

/* 0x8022B180: a leaf */
static void utm_2b180(GM_CTX) {
    R(3) = 1;
}

/* 0x8022B190: a leaf */
static void utm_2b190(GM_CTX) {
    R(3) = 0;
}

/* 0x8022B1A0: a leaf */
static void utm_2b1a0(GM_CTX) {
    R(3) = gm_u8(R(3) + 361);
}

/* 0x8022B1B0: a leaf */
static void utm_2b1b0(GM_CTX) {
    R(3) = gm_u8(R(3) + 360);
}

/* 0x8022B1C0: a leaf */
static void utm_2b1c0(GM_CTX) {
    R(3) = 1;
}

/* 0x8022B1D0: a leaf */
static void utm_2b1d0(GM_CTX) {
    R(3) = 1;
}

/* 0x8022B1E0: a leaf */
static void utm_2b1e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
}

/* 0x8022B1F0: a leaf */
static void utm_2b1f0(GM_CTX) {
    R(3) = gm_u32(R(3) + 24);
}

/* 0x8022B200: a leaf */
static void utm_2b200(GM_CTX) {
    R(3) = gm_u8(R(3) + 362);
}

/* 0x8022B210: a leaf */
static void utm_2b210(GM_CTX) {
    R(3) = D_8042AC40;
}

/* ================================================================== ut::LockedCache (by use: LCEnable / LCDisable / LCStoreBlocks under a mutex) */

/* 0x8022B230: calls OSLockMutex, LCEnable, OSUnlockMutex; a 16-byte frame */
static void utm_2b230(GM_CTX) {
    I2_FN(0x8022B230u);
    NV_R(30, GM_HA(D_803DA0D8));
    R(3) = D_803DA0D8;
    NV_R(31, R(3) + 4);
    R(3) = R(31);
    BL(0x8022B258u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(30) - 24360);
    if (CMPS(R(0), 0) == 0) {
        BL(0x8022B268u, LCEnable_801AC6A0);
        R(0) = 1;
        gm_set_u8(R(30) - 24360, R(0));
    }
    R(3) = R(31);
    BL(0x8022B278u, OSUnlockMutex_801B2F40);
}

/* 0x8022B290: calls OSLockMutex, OSYieldThread, fn_801AC810, LCDisable, OSUnlockMutex; a 16-byte
 * frame */
static void utm_2b290(GM_CTX) {
    I2_FN(0x8022B290u);
    NV_R(30, GM_HA(D_803DA0D8));
    R(3) = D_803DA0D8;
    NV_R(31, R(3) + 4);
    R(3) = R(31);
    BL(0x8022B2B8u, OSLockMutex_801B2E60);
    R(0) = gm_u8(R(30) - 24360);
    if (CMPS(R(0), 0) != 0) {
        for (;;) {
            BL(0x8022B2D0u, fn_801AC810);
            if (CMPS(R(3), 0) != 0) {
                GM_LOOP();
                BL(0x8022B2CCu, OSYieldThread_801B50F0);
            } else {
                break;
            }
        }
        BL(0x8022B2DCu, LCDisable_801AC6E0);
        R(3) = GM_HA(D_803DA0D8);
        R(0) = 0;
        gm_set_u8(D_803DA0D8, R(0));
    }
    R(3) = R(31);
    BL(0x8022B2F0u, OSUnlockMutex_801B2F40);
}

/* ================================================================== ut::Font / ut::RomFont / ut::ResFontBase / ut::ResFont (by use: the glyph lookup, widths, the RFNT blocks) */

/* 0x8022B520: calls __dl__FPv; a 16-byte frame */
static void utm_2b520(GM_CTX) {
    I2_FN(0x8022B520u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8022B548u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8022B560: calls __dl__FPv; a 16-byte frame */
static void utm_2b560(GM_CTX) {
    I2_FN(0x8022B560u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8022B588u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8022B6D0: a leaf */
static void utm_2b6d0(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    R(3) = gm_u16(R(3) + 12);
}

/* 0x8022B6E0: virtual calls; a 16-byte frame */
static void utm_2b6e0(GM_CTX) {
    I2_FN(0x8022B6E0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x8022B708u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(30) + 0);
    NV_R(31, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8022B720u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + R(31);
}

/* 0x8022B740: a leaf */
static void utm_2b740(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    R(3) = gm_u16(R(3) + 8);
}

/* 0x8022B750: a leaf */
static void utm_2b750(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    R(3) = gm_u16(R(3) + 10);
}

/* 0x8022B760: a leaf */
static void utm_2b760(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    R(3) = gm_u16(R(3) + 8);
}

/* 0x8022B770: a leaf */
static void utm_2b770(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    R(3) = gm_u16(R(3) + 18);
}

/* 0x8022B780: a leaf */
static void utm_2b780(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    R(3) = gm_u16(R(3) + 16);
}

/* 0x8022B790: a leaf */
static void utm_2b790(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    R(3) = gm_u16(R(3) + 12);
}

/* 0x8022B7A0: a leaf */
static void utm_2b7a0(GM_CTX) {
    R(3) = 1;
}

/* 0x8022B7B0: a leaf */
static void utm_2b7b0(GM_CTX) {
    R(3) = 0;
}

/* 0x8022B7C0: a leaf */
static void utm_2b7c0(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    R(3) = gm_u16(R(3) + 14);
}

/* 0x8022B7D0: a leaf */
static void utm_2b7d0(GM_CTX) {
    R(0) = gm_u16(R(3) + 20);
    R(4) = R(3);
    R(3) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(0) = gm_u8(R(4) + 22);
    R(3) = (rotl32(R(0), 8) & 0xFF00u) | (R(3) & ~0xFF00u);
}

/* 0x8022B7F0: a leaf */
static void utm_2b7f0(GM_CTX) {
    R(6) = gm_u8(R(4) + 0);
    R(5) = gm_u8(R(4) + 1);
    R(0) = gm_u8(R(4) + 2);
    gm_set_u8(R(3) + 20, R(6));
    gm_set_u8(R(3) + 21, R(5));
    gm_set_u8(R(3) + 22, R(0));
}

/* 0x8022B810: virtual calls; a 32-byte frame */
static void utm_2b810(GM_CTX) {
    I2_FN(0x8022B810u);
    R(5) = 0x10000u;
    R(0) = R(5) - 1;
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(31, gm_u16(R(3) + 24));
    gm_set_u16(R(3) + 24, R(0));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 84);
    ctx->ctr = R(12);
    ctx->lr = 0x8022B850u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u16(R(29) + 24);
    } else {
        R(0) = R(30);
    }
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0xFFFFu) == 0) {
        gm_set_u16(R(29) + 24, R(31));
        R(3) = 0;
    } else {
        gm_set_u16(R(29) + 24, R(30));
        R(3) = 1;
    }
}

/* 0x8022B8A0: a leaf */
static void utm_2b8a0(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    gm_set_u16(R(3) + 14, R(4));
}

/* 0x8022B8B0: calls fn_801B1090; virtual calls; a 32-byte frame */
static void utm_2b8b0(GM_CTX) {
    I2_FN(0x8022B8B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 84);
    ctx->ctr = R(12);
    ctx->lr = 0x8022B8DCu; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, gm_u16(R(30) + 24));
    }
    R(3) = rotl32(R(31), 24) & 0xFFu;
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(1) + 8, R(3));
        gm_set_u8(R(1) + 9, R(31));
        gm_set_u8(R(1) + 10, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(1) + 8, R(31));
        gm_set_u8(R(1) + 9, R(0));
    }
    R(3) = R(1) + 8;
    R(4) = R(1) + 12;
    BL(0x8022B920u, fn_801B1090);
    R(3) = gm_u32(R(1) + 12);
}

/* 0x8022B940: virtual calls; a 16-byte frame */
static void utm_2b940(GM_CTX) {
    I2_FN(0x8022B940u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 72);
    ctx->ctr = R(12);
    ctx->lr = 0x8022B95Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = 0;
    gm_set_u8(R(1) + 8, R(0));
    R(4) = R(3);
    gm_set_u8(R(1) + 9, R(3));
    R(0) = gm_u16(R(1) + 8);
    gm_set_u8(R(1) + 10, R(3));
    R(3) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(3) = (rotl32(R(4), 8) & 0xFF00u) | (R(3) & ~0xFF00u);
}

/* 0x8022B990: calls fn_801B0F40; virtual calls; a 48-byte frame */
static void utm_2b990(GM_CTX) {
    I2_FN(0x8022B990u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = R(31);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 84);
    ctx->ctr = R(12);
    ctx->lr = 0x8022B9C8u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, gm_u16(R(29) + 24));
    }
    R(3) = rotl32(R(31), 24) & 0xFFu;
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(1) + 8, R(3));
        gm_set_u8(R(1) + 9, R(31));
        gm_set_u8(R(1) + 10, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(1) + 8, R(31));
        gm_set_u8(R(1) + 9, R(0));
    }
    R(3) = R(1) + 8;
    R(4) = R(1) + 24;
    R(5) = R(1) + 20;
    R(6) = R(1) + 16;
    R(7) = R(1) + 12;
    BL(0x8022BA18u, fn_801B0F40);
    R(0) = gm_u32(R(1) + 24);
    R(4) = 0;
    gm_set_u32(R(30) + 0, R(0));
    gm_set_u8(R(30) + 4, R(4));
    R(0) = gm_u32(R(1) + 12);
    gm_set_u8(R(30) + 5, R(0));
    R(0) = gm_u32(R(1) + 12);
    gm_set_u8(R(30) + 6, R(0));
    R(3) = gm_u32(R(29) + 16);
    R(0) = gm_u16(R(3) + 18);
    gm_set_u8(R(30) + 7, R(0));
    gm_set_u32(R(30) + 8, R(4));
    R(3) = gm_u32(R(29) + 16);
    R(0) = gm_u16(R(3) + 30);
    gm_set_u16(R(30) + 12, R(0));
    R(3) = gm_u32(R(29) + 16);
    R(0) = gm_u16(R(3) + 32);
    gm_set_u16(R(30) + 14, R(0));
    R(0) = gm_u32(R(1) + 20);
    gm_set_u16(R(30) + 16, R(0));
    R(0) = gm_u32(R(1) + 16);
    gm_set_u16(R(30) + 18, R(0));
}

/* 0x8022BA90: a leaf */
static void utm_2ba90(GM_CTX) {
    int brk_8022bafc = 0;
    R(0) = gm_u16(D_80429990);
    if (CMPS(R(0), 0) == 0) {
        cr_cmp_u(ctx, 0, R(4), 0x20u);
        R(3) = 0;
        if (!CR_BIT(ctx, 0)) {
            if (CMPU(R(4), 0xFFu) <= 0) {
                R(3) = 1;
            }
        }
    } else {
        if (CMPS(R(0), 1) == 0) {
            do {
                if (CMPU(R(4), 0xFFu) <= 0) {
                    do {
                        cr_cmp_u(ctx, 0, R(4), 0x20u);
                        R(0) = 0;
                        if (!CR_BIT(ctx, 0)) {
                            if (CMPU(R(4), 0x7Eu) <= 0) {
                                break;
                            }
                        }
                        if (CMPU(R(4), 0xA1u) < 0) {
                            brk_8022bafc = 1;
                            break;
                        } else {
                            if (CMPU(R(4), 0xDFu) > 0) {
                                brk_8022bafc = 1;
                                break;
                            }
                        }
                    } while (0);
                    if (brk_8022bafc) break;
                    if (brk_8022bafc) break;
                    R(0) = 1;
                } else {
                    R(0) = 0;
                }
            } while (0);
            brk_8022bafc = 0;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(3) = 1;
            if (CR_BIT(ctx, 2)) {
                R(5) = rotl32(R(4), 24) & 0xFFu;
                R(4) = R(4) & 0xFFu;
                cr_cmp_u(ctx, 0, R(5), 0x81u);
                R(0) = 0;
                if (!CR_BIT(ctx, 0)) {
                    if (CMPU(R(5), 0x98u) <= 0) {
                        if (CMPU(R(4), 0x40u) >= 0) {
                            if (CMPU(R(4), 0xFCu) <= 0) {
                                R(0) = 1;
                            }
                        }
                    }
                }
                if (CMPS(R(0), 0) == 0) {
                    R(3) = 0;
                }
            }
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8022BB50: a leaf */
static void utm_2bb50(GM_CTX) {
    R(0) = gm_u16(D_80429990);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 3;
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(3) = 2;
        } else {
            R(3) = 3;
        }
    }
}

/* 0x8022BBE0: calls __dl__FPv; a 16-byte frame */
static void utm_2bbe0(GM_CTX) {
    I2_FN(0x8022BBE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8022BC08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8022BCA0: a leaf */
static void utm_2bca0(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u32(R(3) + 8);
    R(3) = gm_u8(R(3) + 1);
}

/* 0x8022BCB0: a leaf */
static void utm_2bcb0(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u32(R(3) + 8);
    R(3) = gm_u8(R(3) + 0);
}

/* 0x8022BCC0: a leaf */
static void utm_2bcc0(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u32(R(3) + 8);
    R(3) = gm_u8(R(3) + 3);
}

/* 0x8022BCD0: a leaf */
static void utm_2bcd0(GM_CTX) {
    R(3) = 2;
}

/* 0x8022BD00: a leaf */
static void utm_2bd00(GM_CTX) {
    R(4) = gm_u32(R(3) + 20);
    R(0) = gm_u16(R(4) + 4);
    R(3) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(0) = gm_u8(R(4) + 6);
    R(3) = (rotl32(R(0), 8) & 0xFF00u) | (R(3) & ~0xFF00u);
}

/* 0x8022BD20: a leaf */
static void utm_2bd20(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(0) = gm_u8(R(4) + 0);
    gm_set_u8(R(3) + 4, R(0));
    R(0) = gm_u8(R(4) + 1);
    gm_set_u8(R(3) + 5, R(0));
    R(0) = gm_u8(R(4) + 2);
    gm_set_u8(R(3) + 6, R(0));
}

/* 0x8022BD40: calls fn_8022C120; a 16-byte frame */
static void utm_2bd40(GM_CTX) {
    I2_FN(0x8022BD40u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 24);
    if (CMPU(R(4), R(0)) != 0) {
        gm_set_u16(R(3) + 24, R(4));
        R(5) = R(4);
        R(6) = gm_u32(R(3) + 20);
        R(6) = gm_u32(R(6) + 16);
        for (;;) {
            if (CMPS(R(6), 0) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(6) + 0);
                if (CMPU(R(0), R(4)) <= 0) {
                    R(0) = gm_u16(R(6) + 2);
                    if (CMPU(R(4), R(0)) <= 0) {
                        R(3) = R(31);
                        R(4) = R(6);
                        BL(0x8022BDA4u, hle_fn_8022C120);
                        gm_set_u16(R(31) + 26, R(3));
                        R(0) = R(3) & 0xFFFFu;
                        break;
                    }
                }
                R(6) = gm_u32(R(6) + 8);
            } else {
                R(4) = 0x10000u;
                R(0) = R(4) - 1;
                gm_set_u16(R(3) + 26, R(0));
                R(0) = R(0) & 0xFFFFu;
                break;
            }
        }
    } else {
        R(0) = gm_u16(R(3) + 26);
    }
    if (CMPU(R(0), 0xFFFFu) == 0) {
        R(3) = 0;
    } else {
        R(4) = gm_u32(R(31) + 20);
        R(3) = 1;
        gm_set_u16(R(4) + 2, R(0));
    }
}

/* 0x8022BE00: a leaf */
static void utm_2be00(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    gm_set_u8(R(3) + 1, R(4));
}

/* 0x8022C050: calls fn_8022C120; a 16-byte frame */
static void utm_2c050(GM_CTX) {
    I2_FN(0x8022C050u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 24);
    if (CMPU(R(4), R(0)) != 0) {
        gm_set_u16(R(3) + 24, R(4));
        R(5) = R(4);
        R(6) = gm_u32(R(3) + 20);
        R(6) = gm_u32(R(6) + 16);
        for (;;) {
            if (CMPS(R(6), 0) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(6) + 0);
                if (CMPU(R(0), R(4)) <= 0) {
                    R(0) = gm_u16(R(6) + 2);
                    if (CMPU(R(4), R(0)) <= 0) {
                        R(3) = R(31);
                        R(4) = R(6);
                        BL(0x8022C0B4u, hle_fn_8022C120);
                        gm_set_u16(R(31) + 26, R(3));
                        R(4) = R(3) & 0xFFFFu;
                        break;
                    }
                }
                R(6) = gm_u32(R(6) + 8);
            } else {
                R(4) = 0x10000u;
                R(0) = R(4) - 1;
                gm_set_u16(R(3) + 26, R(0));
                R(4) = R(0) & 0xFFFFu;
                break;
            }
        }
    } else {
        R(4) = gm_u16(R(3) + 26);
    }
    R(3) = 0x10000u;
    R(0) = R(3) - 1;
    R(0) = R(0) & 0xFFFFu;
    R(3) = R(0) - R(4);
    R(0) = R(4) - R(0);
    R(0) = R(3) |R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8022C340: calls fn_8022BBE0, __dl__FPv; a 16-byte frame */
static void utm_2c340(GM_CTX) {
    I2_FN(0x8022C340u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8022C36Cu, hle_fn_8022BBE0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8022C37Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* ================================================================== ut::CharWriter (by use: the colors, the font size, the GX setup, a glyph drawn) */

/* 0x8022D440: virtual calls; a 32-byte frame */
static void utm_2d440(GM_CTX) {
    I2_FN(0x8022D440u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 72);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ctx->lr = 0x8022D468u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = STR_8042E430; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    LFS(0, R(31) + 36);
    { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(0) * F(1));
}

/* 0x8022D5C0: a leaf */
static void utm_2d5c0(GM_CTX) {
    R(6) = (uint32_t)-(int32_t)R(4);
    R(0) = (uint32_t)-(int32_t)R(5);
    R(4) = R(6) |R(4);
    R(0) = R(0) |R(5);
    R(4) = rotl32(R(4), 1) & 0x1u;
    gm_set_u32(R(3) + 56, R(4));
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u32(R(3) + 60, R(0));
}

/* ================================================================== ut::TextWriterBase<char> (by use: the line / string widths and rects, Printf / VPrintf, Print) */

/* 0x8022DDE0: calls fn_8022C600; a 16-byte frame */
static void utm_2dde0(GM_CTX) {
    I2_FN(0x8022DDE0u);
    NV_R(31, R(3));
    BL(0x8022DDF8u, hle_fn_8022C600);
    LFS(0, F_0_E44C);
    R(5) = 4;
    LFS(1, F_3_40282E38);
    R(4) = 0;
    R(0) = D_8042AC54;
    STFS(R(31) + 76, 1);
    R(3) = R(31);
    STFS(R(31) + 80, 0);
    STFS(R(31) + 84, 0);
    gm_set_u32(R(31) + 88, R(5));
    gm_set_u32(R(31) + 92, R(4));
    gm_set_u32(R(31) + 96, R(0));
}

/* 0x8022DE40: calls fn_8022C980, __dl__FPv; a 16-byte frame */
static void utm_2de40(GM_CTX) {
    I2_FN(0x8022DE40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8022DE6Cu, hle_fn_8022C980);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8022DE7Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8022DEA0: virtual calls; a 48-byte frame */
static void utm_2dea0(GM_CTX) {
    I2_FN(0x8022DEA0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 72);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        ctx->lr = 0x8022DEE0u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = STR_8042E450; ctx->f[1].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    LFS(2, R(31) + 40);
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    FS(0, F(0) * F(2));
    FS(0, F(31) - F(0));
    STFS(R(31) + 84, 0);
}

/* 0x8022DF30: virtual calls; a 32-byte frame */
static void utm_2df30(GM_CTX) {
    I2_FN(0x8022DF30u);
    R(0) = gm_u32(R(3) + 72);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        ctx->lr = 0x8022DF64u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = STR_8042E450; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    LFS(3, R(31) + 40);
    { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    LFS(0, R(31) + 84);
    FS(1, F(1) - F(2));
    FS(1, F(1) * F(3));
    FS(1, F(0) + F(1));
}

/* 0x8022DFB0: calls vsnprintf, fn_8022F960, fn_8022C980; a 320-byte frame */
static void utm_2dfb0(GM_CTX) {
    I2_FN(0x8022DFB0u);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(16, R(4));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(15, gm_u32(D_8042AC50));
    R(11) = R(31) + 328;
    LFS(0, F_0_E44C);
    R(0) = R(31) + 8;
    cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
    R(12) = 0x2000000u;
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    STFS(R(31) + 120, 0);
    STFS(R(31) + 124, 0);
    STFS(R(31) + 128, 0);
    STFS(R(31) + 132, 0);
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_80429998);
        R(0) = gm_u32(R(1) + 0);
        NV_R(15, (uint32_t)-(int32_t)R(3));
        NV_R(15, R(15) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(15); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(15, R(1) + 8);
    }
    R(4) = gm_u32(D_80429998);
    R(3) = R(15);
    R(5) = R(16);
    R(6) = R(31) + 104;
    BL(0x8022E07Cu, vsnprintf_802E15DC);
    R(4) = gm_u32(D_80429998);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    NV_R(16, gm_u32(R(30) + 0));
    R(5) = R(15);
    NV_R(17, gm_u32(R(30) + 4));
    R(6) = R(3);
    NV_R(18, gm_u32(R(30) + 8));
    R(3) = R(31) + 136;
    NV_R(19, gm_u32(R(30) + 12));
    R(4) = R(31) + 120;
    NV_R(20, gm_u32(R(30) + 16));
    NV_R(21, gm_u32(R(30) + 20));
    NV_R(22, gm_u32(R(30) + 24));
    NV_R(23, gm_u32(R(30) + 28));
    NV_R(24, gm_u32(R(30) + 32));
    NV_R(25, gm_u32(R(30) + 36));
    NV_R(26, gm_u32(R(30) + 40));
    NV_R(27, gm_u32(R(30) + 44));
    NV_R(28, gm_u32(R(30) + 48));
    NV_R(29, gm_u32(R(30) + 52));
    R(12) = gm_u32(R(30) + 56);
    R(11) = gm_u32(R(30) + 60);
    R(10) = gm_u16(R(30) + 64);
    R(9) = gm_u8(R(30) + 66);
    R(8) = gm_u8(R(30) + 67);
    LFS(3, R(30) + 68);
    R(7) = gm_u32(R(30) + 72);
    LFS(2, R(30) + 76);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 84);
    R(0) = gm_u32(R(30) + 88);
    NV_R(15, gm_u32(R(30) + 92));
    NV_R(30, gm_u32(R(30) + 96));
    gm_set_u32(R(31) + 136, R(16));
    gm_set_u32(R(31) + 140, R(17));
    gm_set_u32(R(31) + 144, R(18));
    gm_set_u32(R(31) + 148, R(19));
    gm_set_u32(R(31) + 152, R(20));
    gm_set_u32(R(31) + 156, R(21));
    gm_set_u32(R(31) + 160, R(22));
    gm_set_u32(R(31) + 164, R(23));
    gm_set_u32(R(31) + 168, R(24));
    gm_set_u32(R(31) + 172, R(25));
    gm_set_u32(R(31) + 176, R(26));
    gm_set_u32(R(31) + 180, R(27));
    gm_set_u32(R(31) + 184, R(28));
    gm_set_u32(R(31) + 188, R(29));
    gm_set_u32(R(31) + 192, R(12));
    gm_set_u32(R(31) + 196, R(11));
    gm_set_u16(R(31) + 200, R(10));
    gm_set_u8(R(31) + 202, R(9));
    gm_set_u8(R(31) + 203, R(8));
    STFS(R(31) + 204, 3);
    gm_set_u32(R(31) + 208, R(7));
    STFS(R(31) + 212, 2);
    STFS(R(31) + 216, 1);
    STFS(R(31) + 220, 0);
    gm_set_u32(R(31) + 224, R(0));
    gm_set_u32(R(31) + 228, R(15));
    gm_set_u32(R(31) + 232, R(30));
    BL(0x8022E17Cu, hle_fn_8022F960);
    R(3) = R(31) + 136;
    R(4) = 0;
    BL(0x8022E188u, hle_fn_8022C980);
    LFS(1, R(31) + 128);
    LFS(0, R(31) + 120);
    FS(1, F(1) - F(0));
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 320);
    R(11) = (uint32_t)(gm_frame_sp + 320);
}

/* 0x8022E1C0: calls vsnprintf, fn_8022F960, fn_8022C980; a 320-byte frame */
static void utm_2e1c0(GM_CTX) {
    I2_FN(0x8022E1C0u);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(16, R(4));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(15, gm_u32(D_8042AC50));
    R(11) = R(31) + 328;
    LFS(0, F_0_E44C);
    R(0) = R(31) + 8;
    cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
    R(12) = 0x2000000u;
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    STFS(R(31) + 120, 0);
    STFS(R(31) + 124, 0);
    STFS(R(31) + 128, 0);
    STFS(R(31) + 132, 0);
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_80429998);
        R(0) = gm_u32(R(1) + 0);
        NV_R(15, (uint32_t)-(int32_t)R(3));
        NV_R(15, R(15) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(15); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(15, R(1) + 8);
    }
    R(4) = gm_u32(D_80429998);
    R(3) = R(15);
    R(5) = R(16);
    R(6) = R(31) + 104;
    BL(0x8022E28Cu, vsnprintf_802E15DC);
    R(4) = gm_u32(D_80429998);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    NV_R(16, gm_u32(R(30) + 0));
    R(5) = R(15);
    NV_R(17, gm_u32(R(30) + 4));
    R(6) = R(3);
    NV_R(18, gm_u32(R(30) + 8));
    R(3) = R(31) + 136;
    NV_R(19, gm_u32(R(30) + 12));
    R(4) = R(31) + 120;
    NV_R(20, gm_u32(R(30) + 16));
    NV_R(21, gm_u32(R(30) + 20));
    NV_R(22, gm_u32(R(30) + 24));
    NV_R(23, gm_u32(R(30) + 28));
    NV_R(24, gm_u32(R(30) + 32));
    NV_R(25, gm_u32(R(30) + 36));
    NV_R(26, gm_u32(R(30) + 40));
    NV_R(27, gm_u32(R(30) + 44));
    NV_R(28, gm_u32(R(30) + 48));
    NV_R(29, gm_u32(R(30) + 52));
    R(12) = gm_u32(R(30) + 56);
    R(11) = gm_u32(R(30) + 60);
    R(10) = gm_u16(R(30) + 64);
    R(9) = gm_u8(R(30) + 66);
    R(8) = gm_u8(R(30) + 67);
    LFS(3, R(30) + 68);
    R(7) = gm_u32(R(30) + 72);
    LFS(2, R(30) + 76);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 84);
    R(0) = gm_u32(R(30) + 88);
    NV_R(15, gm_u32(R(30) + 92));
    NV_R(30, gm_u32(R(30) + 96));
    gm_set_u32(R(31) + 136, R(16));
    gm_set_u32(R(31) + 140, R(17));
    gm_set_u32(R(31) + 144, R(18));
    gm_set_u32(R(31) + 148, R(19));
    gm_set_u32(R(31) + 152, R(20));
    gm_set_u32(R(31) + 156, R(21));
    gm_set_u32(R(31) + 160, R(22));
    gm_set_u32(R(31) + 164, R(23));
    gm_set_u32(R(31) + 168, R(24));
    gm_set_u32(R(31) + 172, R(25));
    gm_set_u32(R(31) + 176, R(26));
    gm_set_u32(R(31) + 180, R(27));
    gm_set_u32(R(31) + 184, R(28));
    gm_set_u32(R(31) + 188, R(29));
    gm_set_u32(R(31) + 192, R(12));
    gm_set_u32(R(31) + 196, R(11));
    gm_set_u16(R(31) + 200, R(10));
    gm_set_u8(R(31) + 202, R(9));
    gm_set_u8(R(31) + 203, R(8));
    STFS(R(31) + 204, 3);
    gm_set_u32(R(31) + 208, R(7));
    STFS(R(31) + 212, 2);
    STFS(R(31) + 216, 1);
    STFS(R(31) + 220, 0);
    gm_set_u32(R(31) + 224, R(0));
    gm_set_u32(R(31) + 228, R(15));
    gm_set_u32(R(31) + 232, R(30));
    BL(0x8022E38Cu, hle_fn_8022F960);
    R(3) = R(31) + 136;
    R(4) = 0;
    BL(0x8022E398u, hle_fn_8022C980);
    LFS(1, R(31) + 132);
    LFS(0, R(31) + 124);
    FS(1, F(1) - F(0));
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 320);
    R(11) = (uint32_t)(gm_frame_sp + 320);
}

/* 0x8022E3D0: calls vsnprintf, fn_8022F960, fn_8022C980; a 288-byte frame */
static void utm_2e3d0(GM_CTX) {
    I2_FN(0x8022E3D0u);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(18, R(4));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(15, gm_u32(D_8042AC50));
    R(11) = R(31) + 296;
    R(0) = R(31) + 8;
    R(12) = 0x3000000u;
    cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_80429998);
        R(0) = gm_u32(R(1) + 0);
        NV_R(15, (uint32_t)-(int32_t)R(3));
        NV_R(15, R(15) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(15); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(15, R(1) + 8);
    }
    R(4) = gm_u32(D_80429998);
    R(3) = R(15);
    R(6) = R(31) + 104;
    BL(0x8022E484u, vsnprintf_802E15DC);
    R(4) = gm_u32(D_80429998);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    NV_R(16, gm_u32(R(30) + 0));
    R(4) = R(18);
    NV_R(17, gm_u32(R(30) + 4));
    R(5) = R(15);
    NV_R(18, gm_u32(R(30) + 8));
    R(6) = R(3);
    NV_R(19, gm_u32(R(30) + 12));
    R(3) = R(31) + 116;
    NV_R(20, gm_u32(R(30) + 16));
    NV_R(21, gm_u32(R(30) + 20));
    NV_R(22, gm_u32(R(30) + 24));
    NV_R(23, gm_u32(R(30) + 28));
    NV_R(24, gm_u32(R(30) + 32));
    NV_R(25, gm_u32(R(30) + 36));
    NV_R(26, gm_u32(R(30) + 40));
    NV_R(27, gm_u32(R(30) + 44));
    NV_R(28, gm_u32(R(30) + 48));
    NV_R(29, gm_u32(R(30) + 52));
    R(12) = gm_u32(R(30) + 56);
    R(11) = gm_u32(R(30) + 60);
    R(10) = gm_u16(R(30) + 64);
    R(9) = gm_u8(R(30) + 66);
    R(8) = gm_u8(R(30) + 67);
    LFS(3, R(30) + 68);
    R(7) = gm_u32(R(30) + 72);
    LFS(2, R(30) + 76);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 84);
    R(0) = gm_u32(R(30) + 88);
    NV_R(15, gm_u32(R(30) + 92));
    NV_R(30, gm_u32(R(30) + 96));
    gm_set_u32(R(31) + 116, R(16));
    gm_set_u32(R(31) + 120, R(17));
    gm_set_u32(R(31) + 124, R(18));
    gm_set_u32(R(31) + 128, R(19));
    gm_set_u32(R(31) + 132, R(20));
    gm_set_u32(R(31) + 136, R(21));
    gm_set_u32(R(31) + 140, R(22));
    gm_set_u32(R(31) + 144, R(23));
    gm_set_u32(R(31) + 148, R(24));
    gm_set_u32(R(31) + 152, R(25));
    gm_set_u32(R(31) + 156, R(26));
    gm_set_u32(R(31) + 160, R(27));
    gm_set_u32(R(31) + 164, R(28));
    gm_set_u32(R(31) + 168, R(29));
    gm_set_u32(R(31) + 172, R(12));
    gm_set_u32(R(31) + 176, R(11));
    gm_set_u16(R(31) + 180, R(10));
    gm_set_u8(R(31) + 182, R(9));
    gm_set_u8(R(31) + 183, R(8));
    STFS(R(31) + 184, 3);
    gm_set_u32(R(31) + 188, R(7));
    STFS(R(31) + 192, 2);
    STFS(R(31) + 196, 1);
    STFS(R(31) + 200, 0);
    gm_set_u32(R(31) + 204, R(0));
    gm_set_u32(R(31) + 208, R(15));
    gm_set_u32(R(31) + 212, R(30));
    BL(0x8022E584u, hle_fn_8022F960);
    R(3) = R(31) + 116;
    R(4) = 0;
    BL(0x8022E590u, hle_fn_8022C980);
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 288);
    R(11) = (uint32_t)(gm_frame_sp + 288);
}

/* 0x8022E5B0: calls vsnprintf, fn_8022F960, fn_8022C980; a 192-byte frame */
static void utm_2e5b0(GM_CTX) {
    I2_FN(0x8022E5B0u);
    NV_R(31, R(1));
    NV_R(15, gm_u32(D_8042AC50));
    NV_R(30, R(3));
    NV_R(18, R(4));
    if (CMPS(R(15), 0) == 0) {
        R(3) = gm_u32(D_80429998);
        R(0) = gm_u32(R(1) + 0);
        NV_R(15, (uint32_t)-(int32_t)R(3));
        NV_R(15, R(15) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(15); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(15, R(1) + 8);
    }
    R(4) = gm_u32(D_80429998);
    R(3) = R(15);
    BL(0x8022E604u, vsnprintf_802E15DC);
    R(4) = gm_u32(D_80429998);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    NV_R(16, gm_u32(R(30) + 0));
    R(4) = R(18);
    NV_R(17, gm_u32(R(30) + 4));
    R(5) = R(15);
    NV_R(18, gm_u32(R(30) + 8));
    R(6) = R(3);
    NV_R(19, gm_u32(R(30) + 12));
    R(3) = R(31) + 8;
    NV_R(20, gm_u32(R(30) + 16));
    NV_R(21, gm_u32(R(30) + 20));
    NV_R(22, gm_u32(R(30) + 24));
    NV_R(23, gm_u32(R(30) + 28));
    NV_R(24, gm_u32(R(30) + 32));
    NV_R(25, gm_u32(R(30) + 36));
    NV_R(26, gm_u32(R(30) + 40));
    NV_R(27, gm_u32(R(30) + 44));
    NV_R(28, gm_u32(R(30) + 48));
    NV_R(29, gm_u32(R(30) + 52));
    R(12) = gm_u32(R(30) + 56);
    R(11) = gm_u32(R(30) + 60);
    R(10) = gm_u16(R(30) + 64);
    R(9) = gm_u8(R(30) + 66);
    R(8) = gm_u8(R(30) + 67);
    LFS(3, R(30) + 68);
    R(7) = gm_u32(R(30) + 72);
    LFS(2, R(30) + 76);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 84);
    R(0) = gm_u32(R(30) + 88);
    NV_R(15, gm_u32(R(30) + 92));
    NV_R(30, gm_u32(R(30) + 96));
    gm_set_u32(R(31) + 8, R(16));
    gm_set_u32(R(31) + 12, R(17));
    gm_set_u32(R(31) + 16, R(18));
    gm_set_u32(R(31) + 20, R(19));
    gm_set_u32(R(31) + 24, R(20));
    gm_set_u32(R(31) + 28, R(21));
    gm_set_u32(R(31) + 32, R(22));
    gm_set_u32(R(31) + 36, R(23));
    gm_set_u32(R(31) + 40, R(24));
    gm_set_u32(R(31) + 44, R(25));
    gm_set_u32(R(31) + 48, R(26));
    gm_set_u32(R(31) + 52, R(27));
    gm_set_u32(R(31) + 56, R(28));
    gm_set_u32(R(31) + 60, R(29));
    gm_set_u32(R(31) + 64, R(12));
    gm_set_u32(R(31) + 68, R(11));
    gm_set_u16(R(31) + 72, R(10));
    gm_set_u8(R(31) + 74, R(9));
    gm_set_u8(R(31) + 75, R(8));
    STFS(R(31) + 76, 3);
    gm_set_u32(R(31) + 80, R(7));
    STFS(R(31) + 84, 2);
    STFS(R(31) + 88, 1);
    STFS(R(31) + 92, 0);
    gm_set_u32(R(31) + 96, R(0));
    gm_set_u32(R(31) + 100, R(15));
    gm_set_u32(R(31) + 104, R(30));
    BL(0x8022E704u, hle_fn_8022F960);
    R(3) = R(31) + 8;
    R(4) = 0;
    BL(0x8022E710u, hle_fn_8022C980);
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 192);
    R(11) = (uint32_t)(gm_frame_sp + 192);
}

/* 0x8022E730: calls fn_8022F960, fn_8022C980; a 192-byte frame */
static void utm_2e730(GM_CTX) {
    I2_FN(0x8022E730u);
    LFS(4, F_0_E44C);
    R(6) = R(5);
    NV_R(16, gm_u32(R(3) + 0));
    R(5) = R(4);
    NV_R(17, gm_u32(R(3) + 4));
    R(4) = R(1) + 8;
    NV_R(18, gm_u32(R(3) + 8));
    NV_R(19, gm_u32(R(3) + 12));
    NV_R(20, gm_u32(R(3) + 16));
    NV_R(21, gm_u32(R(3) + 20));
    NV_R(22, gm_u32(R(3) + 24));
    NV_R(23, gm_u32(R(3) + 28));
    NV_R(24, gm_u32(R(3) + 32));
    NV_R(25, gm_u32(R(3) + 36));
    NV_R(26, gm_u32(R(3) + 40));
    NV_R(27, gm_u32(R(3) + 44));
    NV_R(28, gm_u32(R(3) + 48));
    NV_R(29, gm_u32(R(3) + 52));
    NV_R(30, gm_u32(R(3) + 56));
    NV_R(31, gm_u32(R(3) + 60));
    R(12) = gm_u16(R(3) + 64);
    R(11) = gm_u8(R(3) + 66);
    R(10) = gm_u8(R(3) + 67);
    LFS(3, R(3) + 68);
    R(9) = gm_u32(R(3) + 72);
    LFS(2, R(3) + 76);
    LFS(1, R(3) + 80);
    LFS(0, R(3) + 84);
    R(8) = gm_u32(R(3) + 88);
    R(7) = gm_u32(R(3) + 92);
    R(0) = gm_u32(R(3) + 96);
    R(3) = R(1) + 24;
    STFS(R(1) + 8, 4);
    STFS(R(1) + 12, 4);
    STFS(R(1) + 16, 4);
    STFS(R(1) + 20, 4);
    gm_set_u32(R(1) + 24, R(16));
    gm_set_u32(R(1) + 28, R(17));
    gm_set_u32(R(1) + 32, R(18));
    gm_set_u32(R(1) + 36, R(19));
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
    gm_set_u32(R(1) + 84, R(31));
    gm_set_u16(R(1) + 88, R(12));
    gm_set_u8(R(1) + 90, R(11));
    gm_set_u8(R(1) + 91, R(10));
    STFS(R(1) + 92, 3);
    gm_set_u32(R(1) + 96, R(9));
    STFS(R(1) + 100, 2);
    STFS(R(1) + 104, 1);
    STFS(R(1) + 108, 0);
    gm_set_u32(R(1) + 112, R(8));
    gm_set_u32(R(1) + 116, R(7));
    gm_set_u32(R(1) + 120, R(0));
    BL(0x8022E844u, hle_fn_8022F960);
    R(3) = R(1) + 24;
    R(4) = 0;
    BL(0x8022E850u, hle_fn_8022C980);
    LFS(1, R(1) + 16);
    R(11) = R(1) + 192;
    LFS(0, R(1) + 8);
    FS(1, F(1) - F(0));
    BL(0x8022E864u, __restore_gpr_entry_802DCD94);
}

/* 0x8022E880: calls fn_8022F960, fn_8022C980; a 192-byte frame */
static void utm_2e880(GM_CTX) {
    I2_FN(0x8022E880u);
    LFS(4, F_0_E44C);
    R(6) = R(5);
    NV_R(16, gm_u32(R(3) + 0));
    R(5) = R(4);
    NV_R(17, gm_u32(R(3) + 4));
    R(4) = R(1) + 8;
    NV_R(18, gm_u32(R(3) + 8));
    NV_R(19, gm_u32(R(3) + 12));
    NV_R(20, gm_u32(R(3) + 16));
    NV_R(21, gm_u32(R(3) + 20));
    NV_R(22, gm_u32(R(3) + 24));
    NV_R(23, gm_u32(R(3) + 28));
    NV_R(24, gm_u32(R(3) + 32));
    NV_R(25, gm_u32(R(3) + 36));
    NV_R(26, gm_u32(R(3) + 40));
    NV_R(27, gm_u32(R(3) + 44));
    NV_R(28, gm_u32(R(3) + 48));
    NV_R(29, gm_u32(R(3) + 52));
    NV_R(30, gm_u32(R(3) + 56));
    NV_R(31, gm_u32(R(3) + 60));
    R(12) = gm_u16(R(3) + 64);
    R(11) = gm_u8(R(3) + 66);
    R(10) = gm_u8(R(3) + 67);
    LFS(3, R(3) + 68);
    R(9) = gm_u32(R(3) + 72);
    LFS(2, R(3) + 76);
    LFS(1, R(3) + 80);
    LFS(0, R(3) + 84);
    R(8) = gm_u32(R(3) + 88);
    R(7) = gm_u32(R(3) + 92);
    R(0) = gm_u32(R(3) + 96);
    R(3) = R(1) + 24;
    STFS(R(1) + 8, 4);
    STFS(R(1) + 12, 4);
    STFS(R(1) + 16, 4);
    STFS(R(1) + 20, 4);
    gm_set_u32(R(1) + 24, R(16));
    gm_set_u32(R(1) + 28, R(17));
    gm_set_u32(R(1) + 32, R(18));
    gm_set_u32(R(1) + 36, R(19));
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
    gm_set_u32(R(1) + 84, R(31));
    gm_set_u16(R(1) + 88, R(12));
    gm_set_u8(R(1) + 90, R(11));
    gm_set_u8(R(1) + 91, R(10));
    STFS(R(1) + 92, 3);
    gm_set_u32(R(1) + 96, R(9));
    STFS(R(1) + 100, 2);
    STFS(R(1) + 104, 1);
    STFS(R(1) + 108, 0);
    gm_set_u32(R(1) + 112, R(8));
    gm_set_u32(R(1) + 116, R(7));
    gm_set_u32(R(1) + 120, R(0));
    BL(0x8022E994u, hle_fn_8022F960);
    R(3) = R(1) + 24;
    R(4) = 0;
    BL(0x8022E9A0u, hle_fn_8022C980);
    LFS(1, R(1) + 20);
    R(11) = R(1) + 192;
    LFS(0, R(1) + 12);
    FS(1, F(1) - F(0));
    BL(0x8022E9B4u, __restore_gpr_entry_802DCD94);
}

/* 0x8022E9D0: calls fn_8022F960, fn_8022C980; a 176-byte frame */
static void utm_2e9d0(GM_CTX) {
    I2_FN(0x8022E9D0u);
    NV_R(16, gm_u32(R(3) + 0));
    NV_R(17, gm_u32(R(3) + 4));
    NV_R(18, gm_u32(R(3) + 8));
    NV_R(19, gm_u32(R(3) + 12));
    NV_R(20, gm_u32(R(3) + 16));
    NV_R(21, gm_u32(R(3) + 20));
    NV_R(22, gm_u32(R(3) + 24));
    NV_R(23, gm_u32(R(3) + 28));
    NV_R(24, gm_u32(R(3) + 32));
    NV_R(25, gm_u32(R(3) + 36));
    NV_R(26, gm_u32(R(3) + 40));
    NV_R(27, gm_u32(R(3) + 44));
    NV_R(28, gm_u32(R(3) + 48));
    NV_R(29, gm_u32(R(3) + 52));
    NV_R(30, gm_u32(R(3) + 56));
    NV_R(31, gm_u32(R(3) + 60));
    R(12) = gm_u16(R(3) + 64);
    R(11) = gm_u8(R(3) + 66);
    R(10) = gm_u8(R(3) + 67);
    LFS(3, R(3) + 68);
    R(9) = gm_u32(R(3) + 72);
    LFS(2, R(3) + 76);
    LFS(1, R(3) + 80);
    LFS(0, R(3) + 84);
    R(8) = gm_u32(R(3) + 88);
    R(7) = gm_u32(R(3) + 92);
    R(0) = gm_u32(R(3) + 96);
    R(3) = R(1) + 8;
    gm_set_u32(R(1) + 8, R(16));
    gm_set_u32(R(1) + 12, R(17));
    gm_set_u32(R(1) + 16, R(18));
    gm_set_u32(R(1) + 20, R(19));
    gm_set_u32(R(1) + 24, R(20));
    gm_set_u32(R(1) + 28, R(21));
    gm_set_u32(R(1) + 32, R(22));
    gm_set_u32(R(1) + 36, R(23));
    gm_set_u32(R(1) + 40, R(24));
    gm_set_u32(R(1) + 44, R(25));
    gm_set_u32(R(1) + 48, R(26));
    gm_set_u32(R(1) + 52, R(27));
    gm_set_u32(R(1) + 56, R(28));
    gm_set_u32(R(1) + 60, R(29));
    gm_set_u32(R(1) + 64, R(30));
    gm_set_u32(R(1) + 68, R(31));
    gm_set_u16(R(1) + 72, R(12));
    gm_set_u8(R(1) + 74, R(11));
    gm_set_u8(R(1) + 75, R(10));
    STFS(R(1) + 76, 3);
    gm_set_u32(R(1) + 80, R(9));
    STFS(R(1) + 84, 2);
    STFS(R(1) + 88, 1);
    STFS(R(1) + 92, 0);
    gm_set_u32(R(1) + 96, R(8));
    gm_set_u32(R(1) + 100, R(7));
    gm_set_u32(R(1) + 104, R(0));
    BL(0x8022EAC4u, hle_fn_8022F960);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x8022EAD0u, hle_fn_8022C980);
    R(11) = R(1) + 176;
}

/* 0x8022EAF0: calls vsnprintf, fn_8022FA70, fn_8022C980; a 256-byte frame */
static void utm_2eaf0(GM_CTX) {
    I2_FN(0x8022EAF0u);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(28, R(4));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(29, gm_u32(D_8042AC50));
    R(11) = R(31) + 264;
    R(0) = R(31) + 8;
    R(12) = 0x2000000u;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_80429998);
        R(0) = gm_u32(R(1) + 0);
        NV_R(29, (uint32_t)-(int32_t)R(3));
        NV_R(29, R(29) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(29); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(29, R(1) + 8);
    }
    R(4) = gm_u32(D_80429998);
    R(3) = R(29);
    R(5) = R(28);
    R(6) = R(31) + 104;
    BL(0x8022EBB8u, vsnprintf_802E15DC);
    R(4) = gm_u32(D_80429998);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    R(0) = gm_u32(R(30) + 0);
    R(5) = R(3);
    gm_set_u32(R(31) + 116, R(0));
    R(4) = R(29);
    R(3) = R(31) + 116;
    R(6) = 0;
    R(0) = gm_u32(R(30) + 4);
    gm_set_u32(R(31) + 120, R(0));
    R(0) = gm_u32(R(30) + 8);
    gm_set_u32(R(31) + 124, R(0));
    R(0) = gm_u32(R(30) + 12);
    gm_set_u32(R(31) + 128, R(0));
    R(0) = gm_u32(R(30) + 16);
    gm_set_u32(R(31) + 132, R(0));
    R(0) = gm_u32(R(30) + 20);
    gm_set_u32(R(31) + 136, R(0));
    R(0) = gm_u32(R(30) + 24);
    gm_set_u32(R(31) + 140, R(0));
    R(0) = gm_u32(R(30) + 28);
    gm_set_u32(R(31) + 144, R(0));
    R(0) = gm_u32(R(30) + 32);
    gm_set_u32(R(31) + 148, R(0));
    R(7) = gm_u32(R(30) + 36);
    R(0) = gm_u32(R(30) + 40);
    gm_set_u32(R(31) + 156, R(0));
    gm_set_u32(R(31) + 152, R(7));
    R(7) = gm_u32(R(30) + 44);
    R(0) = gm_u32(R(30) + 48);
    gm_set_u32(R(31) + 164, R(0));
    gm_set_u32(R(31) + 160, R(7));
    R(0) = gm_u32(R(30) + 52);
    gm_set_u32(R(31) + 168, R(0));
    R(7) = gm_u32(R(30) + 56);
    R(0) = gm_u32(R(30) + 60);
    gm_set_u32(R(31) + 176, R(0));
    gm_set_u32(R(31) + 172, R(7));
    R(0) = gm_u16(R(30) + 64);
    gm_set_u16(R(31) + 180, R(0));
    R(0) = gm_u8(R(30) + 66);
    gm_set_u8(R(31) + 182, R(0));
    R(0) = gm_u8(R(30) + 67);
    gm_set_u8(R(31) + 183, R(0));
    LFS(0, R(30) + 68);
    STFS(R(31) + 184, 0);
    R(0) = gm_u32(R(30) + 72);
    gm_set_u32(R(31) + 188, R(0));
    LFS(0, R(30) + 76);
    STFS(R(31) + 192, 0);
    LFS(0, R(30) + 80);
    STFS(R(31) + 196, 0);
    LFS(0, R(30) + 84);
    STFS(R(31) + 200, 0);
    R(0) = gm_u32(R(30) + 88);
    gm_set_u32(R(31) + 204, R(0));
    R(0) = gm_u32(R(30) + 92);
    gm_set_u32(R(31) + 208, R(0));
    R(0) = gm_u32(R(30) + 96);
    gm_set_u32(R(31) + 212, R(0));
    BL(0x8022ECB8u, hle_fn_8022FA70);
    LFS(0, R(31) + 164);
    ctx->f[31].u = ctx->f[1].u;
    LFS(2, R(31) + 160);
    R(3) = R(31) + 116;
    STFS(R(30) + 44, 2);
    R(4) = 0;
    STFS(R(30) + 48, 0);
    BL(0x8022ECD8u, hle_fn_8022C980);
    ctx->f[1].u = ctx->f[31].u;
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 256);
}

/* 0x8022ED10: calls vsnprintf, fn_8022FA70, fn_8022C980; a 144-byte frame */
static void utm_2ed10(GM_CTX) {
    I2_FN(0x8022ED10u);
    R(7) = R(4);
    R(6) = R(5);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(29, gm_u32(D_8042AC50));
    if (CMPS(R(29), 0) == 0) {
        R(3) = gm_u32(D_80429998);
        R(0) = gm_u32(R(1) + 0);
        NV_R(29, (uint32_t)-(int32_t)R(3));
        NV_R(29, R(29) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(29); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(29, R(1) + 8);
    }
    R(4) = gm_u32(D_80429998);
    R(3) = R(29);
    R(5) = R(7);
    BL(0x8022ED78u, vsnprintf_802E15DC);
    R(4) = gm_u32(D_80429998);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    R(0) = gm_u32(R(30) + 0);
    R(5) = R(3);
    gm_set_u32(R(31) + 8, R(0));
    R(4) = R(29);
    R(3) = R(31) + 8;
    R(6) = 0;
    R(0) = gm_u32(R(30) + 4);
    gm_set_u32(R(31) + 12, R(0));
    R(0) = gm_u32(R(30) + 8);
    gm_set_u32(R(31) + 16, R(0));
    R(0) = gm_u32(R(30) + 12);
    gm_set_u32(R(31) + 20, R(0));
    R(0) = gm_u32(R(30) + 16);
    gm_set_u32(R(31) + 24, R(0));
    R(0) = gm_u32(R(30) + 20);
    gm_set_u32(R(31) + 28, R(0));
    R(0) = gm_u32(R(30) + 24);
    gm_set_u32(R(31) + 32, R(0));
    R(0) = gm_u32(R(30) + 28);
    gm_set_u32(R(31) + 36, R(0));
    R(0) = gm_u32(R(30) + 32);
    gm_set_u32(R(31) + 40, R(0));
    R(7) = gm_u32(R(30) + 36);
    R(0) = gm_u32(R(30) + 40);
    gm_set_u32(R(31) + 48, R(0));
    gm_set_u32(R(31) + 44, R(7));
    R(7) = gm_u32(R(30) + 44);
    R(0) = gm_u32(R(30) + 48);
    gm_set_u32(R(31) + 56, R(0));
    gm_set_u32(R(31) + 52, R(7));
    R(0) = gm_u32(R(30) + 52);
    gm_set_u32(R(31) + 60, R(0));
    R(7) = gm_u32(R(30) + 56);
    R(0) = gm_u32(R(30) + 60);
    gm_set_u32(R(31) + 68, R(0));
    gm_set_u32(R(31) + 64, R(7));
    R(0) = gm_u16(R(30) + 64);
    gm_set_u16(R(31) + 72, R(0));
    R(0) = gm_u8(R(30) + 66);
    gm_set_u8(R(31) + 74, R(0));
    R(0) = gm_u8(R(30) + 67);
    gm_set_u8(R(31) + 75, R(0));
    LFS(0, R(30) + 68);
    STFS(R(31) + 76, 0);
    R(0) = gm_u32(R(30) + 72);
    gm_set_u32(R(31) + 80, R(0));
    LFS(0, R(30) + 76);
    STFS(R(31) + 84, 0);
    LFS(0, R(30) + 80);
    STFS(R(31) + 88, 0);
    LFS(0, R(30) + 84);
    STFS(R(31) + 92, 0);
    R(0) = gm_u32(R(30) + 88);
    gm_set_u32(R(31) + 96, R(0));
    R(0) = gm_u32(R(30) + 92);
    gm_set_u32(R(31) + 100, R(0));
    R(0) = gm_u32(R(30) + 96);
    gm_set_u32(R(31) + 104, R(0));
    BL(0x8022EE78u, hle_fn_8022FA70);
    LFS(0, R(31) + 56);
    ctx->f[31].u = ctx->f[1].u;
    LFS(2, R(31) + 52);
    R(3) = R(31) + 8;
    STFS(R(30) + 44, 2);
    R(4) = 0;
    STFS(R(30) + 48, 0);
    BL(0x8022EE98u, hle_fn_8022C980);
    ctx->f[1].u = ctx->f[31].u;
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 144);
}

/* 0x8022EED0: calls fn_8022FA70, fn_8022C980; a 144-byte frame */
static void utm_2eed0(GM_CTX) {
    I2_FN(0x8022EED0u);
    R(6) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 0);
    gm_set_u32(R(1) + 8, R(0));
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(R(1) + 12, R(0));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 16, R(0));
    R(0) = gm_u32(R(3) + 12);
    gm_set_u32(R(1) + 20, R(0));
    R(0) = gm_u32(R(3) + 16);
    gm_set_u32(R(1) + 24, R(0));
    R(0) = gm_u32(R(3) + 20);
    gm_set_u32(R(1) + 28, R(0));
    R(0) = gm_u32(R(3) + 24);
    gm_set_u32(R(1) + 32, R(0));
    R(0) = gm_u32(R(3) + 28);
    gm_set_u32(R(1) + 36, R(0));
    R(0) = gm_u32(R(3) + 32);
    gm_set_u32(R(1) + 40, R(0));
    R(7) = gm_u32(R(3) + 36);
    R(0) = gm_u32(R(3) + 40);
    gm_set_u32(R(1) + 48, R(0));
    gm_set_u32(R(1) + 44, R(7));
    R(7) = gm_u32(R(3) + 44);
    R(0) = gm_u32(R(3) + 48);
    gm_set_u32(R(1) + 56, R(0));
    gm_set_u32(R(1) + 52, R(7));
    R(0) = gm_u32(R(3) + 52);
    gm_set_u32(R(1) + 60, R(0));
    R(7) = gm_u32(R(3) + 56);
    R(0) = gm_u32(R(3) + 60);
    gm_set_u32(R(1) + 68, R(0));
    gm_set_u32(R(1) + 64, R(7));
    R(0) = gm_u16(R(3) + 64);
    gm_set_u16(R(1) + 72, R(0));
    R(0) = gm_u8(R(3) + 66);
    gm_set_u8(R(1) + 74, R(0));
    R(0) = gm_u8(R(3) + 67);
    gm_set_u8(R(1) + 75, R(0));
    LFS(0, R(3) + 68);
    STFS(R(1) + 76, 0);
    R(0) = gm_u32(R(3) + 72);
    gm_set_u32(R(1) + 80, R(0));
    LFS(0, R(3) + 76);
    STFS(R(1) + 84, 0);
    LFS(0, R(3) + 80);
    STFS(R(1) + 88, 0);
    LFS(0, R(3) + 84);
    STFS(R(1) + 92, 0);
    R(0) = gm_u32(R(3) + 88);
    gm_set_u32(R(1) + 96, R(0));
    R(0) = gm_u32(R(3) + 92);
    gm_set_u32(R(1) + 100, R(0));
    R(0) = gm_u32(R(3) + 96);
    R(3) = R(1) + 8;
    gm_set_u32(R(1) + 104, R(0));
    BL(0x8022EFD0u, hle_fn_8022FA70);
    LFS(0, R(1) + 56);
    ctx->f[31].u = ctx->f[1].u;
    LFS(2, R(1) + 52);
    R(3) = R(1) + 8;
    STFS(R(31) + 44, 2);
    R(4) = 0;
    STFS(R(31) + 48, 0);
    BL(0x8022EFF0u, hle_fn_8022C980);
    ctx->f[1].u = ctx->f[31].u;
}

/* 0x8022F010: calls vsnprintf, fn_8022FA70; a 144-byte frame */
static void utm_2f010(GM_CTX) {
    I2_FN(0x8022F010u);
    NV_R(31, R(1));
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(30, gm_u32(D_8042AC50));
    R(11) = R(31) + 152;
    R(0) = R(31) + 8;
    R(12) = 0x2000000u;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_80429998);
        R(0) = gm_u32(R(1) + 0);
        NV_R(30, (uint32_t)-(int32_t)R(3));
        NV_R(30, R(30) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(30); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(30, R(1) + 8);
    }
    R(4) = gm_u32(D_80429998);
    R(3) = R(30);
    R(5) = R(29);
    R(6) = R(31) + 104;
    BL(0x8022F0D0u, vsnprintf_802E15DC);
    R(6) = gm_u32(D_80429998);
    R(5) = R(3);
    R(3) = R(28);
    R(4) = R(30);
    R(0) = R(6) - 1;
    if (CMPS(R(5), R(0)) > 0) {
        R(5) = R(0);
    }
    R(6) = 1;
    BL(0x8022F0F8u, hle_fn_8022FA70);
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 144);
}

/* 0x8022F120: calls vsnprintf, fn_8022FA70; a 32-byte frame */
static void utm_2f120(GM_CTX) {
    I2_FN(0x8022F120u);
    R(7) = R(4);
    R(6) = R(5);
    NV_R(31, R(1));
    NV_R(29, R(3));
    NV_R(30, gm_u32(D_8042AC50));
    if (CMPS(R(30), 0) == 0) {
        R(3) = gm_u32(D_80429998);
        R(0) = gm_u32(R(1) + 0);
        NV_R(30, (uint32_t)-(int32_t)R(3));
        NV_R(30, R(30) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(30); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(30, R(1) + 8);
    }
    R(4) = gm_u32(D_80429998);
    R(3) = R(30);
    R(5) = R(7);
    BL(0x8022F180u, vsnprintf_802E15DC);
    R(6) = gm_u32(D_80429998);
    R(5) = R(3);
    R(3) = R(29);
    R(4) = R(30);
    R(0) = R(6) - 1;
    if (CMPS(R(5), R(0)) > 0) {
        R(5) = R(0);
    }
    R(6) = 1;
    BL(0x8022F1A8u, hle_fn_8022FA70);
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 32);
}

/* 0x8022F1D0: calls fn_8022FA70 */
static void utm_2f1d0(GM_CTX) {
    R(6) = 1;
    hle_fn_8022FA70(ctx, base);
}

/* 0x8022F1E0: calls vsnprintf */
static void utm_2f1e0(GM_CTX) {
    vsnprintf_802E15DC(ctx, base);
}

/* 0x8022F1F0: calls fn_8022F350, fn_8022C980; a 160-byte frame */
static void utm_2f1f0(GM_CTX) {
    I2_FN(0x8022F1F0u);
    LFS(1, F_0_E44C);
    R(6) = R(5);
    gm_set_u32(R(1) + 8, R(4));
    R(4) = R(1) + 16;
    R(5) = R(1) + 8;
    STFS(R(1) + 16, 1);
    STFS(R(1) + 20, 1);
    STFS(R(1) + 24, 1);
    STFS(R(1) + 28, 1);
    R(0) = gm_u32(R(3) + 0);
    gm_set_u32(R(1) + 32, R(0));
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(R(1) + 36, R(0));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 40, R(0));
    R(0) = gm_u32(R(3) + 12);
    gm_set_u32(R(1) + 44, R(0));
    R(0) = gm_u32(R(3) + 16);
    gm_set_u32(R(1) + 48, R(0));
    R(0) = gm_u32(R(3) + 20);
    gm_set_u32(R(1) + 52, R(0));
    R(0) = gm_u32(R(3) + 24);
    gm_set_u32(R(1) + 56, R(0));
    R(0) = gm_u32(R(3) + 28);
    gm_set_u32(R(1) + 60, R(0));
    R(0) = gm_u32(R(3) + 32);
    gm_set_u32(R(1) + 64, R(0));
    R(7) = gm_u32(R(3) + 36);
    R(0) = gm_u32(R(3) + 40);
    gm_set_u32(R(1) + 72, R(0));
    gm_set_u32(R(1) + 68, R(7));
    R(7) = gm_u32(R(3) + 44);
    R(0) = gm_u32(R(3) + 48);
    gm_set_u32(R(1) + 80, R(0));
    gm_set_u32(R(1) + 76, R(7));
    R(0) = gm_u32(R(3) + 52);
    gm_set_u32(R(1) + 84, R(0));
    R(7) = gm_u32(R(3) + 56);
    R(0) = gm_u32(R(3) + 60);
    gm_set_u32(R(1) + 92, R(0));
    gm_set_u32(R(1) + 88, R(7));
    R(0) = gm_u16(R(3) + 64);
    gm_set_u16(R(1) + 96, R(0));
    R(0) = gm_u8(R(3) + 66);
    gm_set_u8(R(1) + 98, R(0));
    R(0) = gm_u8(R(3) + 67);
    gm_set_u8(R(1) + 99, R(0));
    LFS(0, R(3) + 68);
    STFS(R(1) + 100, 0);
    R(0) = gm_u32(R(3) + 72);
    gm_set_u32(R(1) + 104, R(0));
    LFS(0, R(3) + 76);
    STFS(R(1) + 108, 0);
    LFS(0, R(3) + 80);
    STFS(R(1) + 112, 0);
    LFS(0, R(3) + 84);
    STFS(R(1) + 116, 0);
    R(0) = gm_u32(R(3) + 88);
    gm_set_u32(R(1) + 120, R(0));
    R(0) = gm_u32(R(3) + 92);
    gm_set_u32(R(1) + 124, R(0));
    R(0) = gm_u32(R(3) + 96);
    R(3) = R(1) + 32;
    gm_set_u32(R(1) + 128, R(0));
    STFS(R(1) + 76, 1);
    STFS(R(1) + 80, 1);
    BL(0x8022F310u, hle_fn_8022F350);
    LFS(1, R(1) + 24);
    R(3) = R(1) + 32;
    LFS(0, R(1) + 16);
    R(4) = 0;
    FS(31, F(1) - F(0));
    BL(0x8022F328u, hle_fn_8022C980);
    ctx->f[1].u = ctx->f[31].u;
}

/* 0x8022F350: calls fn_8022F910, __ptmf_scall, fn_8022C980; virtual calls; a 480-byte frame */
static void utm_2f350(GM_CTX) {
    I2_FN(0x8022F350u);
    int brk_8022f8cc = 0;
    LFS(1, R(3) + 76);
    NV_R(22, R(3));
    LFS(0, F_3_40282E38);
    NV_R(23, R(4));
    NV_R(21, gm_u32(R(5) + 0));
    NV_R(24, R(5));
    cr_fcmp(ctx, 0, F(1), F(0));
    NV_R(25, R(6));
    NV_R(31, R(21) + R(6));
    NV_R(30, ctx->cr);
    LFS(31, F_0_E44C);
    NV_R(20, 0);
    gm_set_u32(R(1) + 204, R(3));
    NV_R(30, rotl32(R(30), 1) & 0x1u);
    R(3) = R(1) + 152;
    gm_set_u32(R(1) + 212, R(20));
    NV_R(29, 0);
    NV_R(28, 0);
    gm_set_u32(R(1) + 216, R(20));
    gm_set_u32(R(1) + 220, R(20));
    gm_set_u32(R(1) + 208, R(21));
    STFS(R(1) + 168, 31);
    R(4) = gm_u32(R(22) + 72);
    STFS(R(1) + 12, 31);
    STFS(R(1) + 32, 31);
    STFS(R(1) + 52, 31);
    BL(0x8022F3F8u, hle_fn_8022F910);
    LFS(0, F_0_E44C);
    STFS(R(23) + 0, 0);
    STFS(R(23) + 8, 0);
    R(3) = gm_u32(R(22) + 72);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(20);
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        ctx->lr = 0x8022F420u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 332, R(3));
    { uint32_t ea_ = STR_8042E450; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 328, R(0));
    LFS(3, R(22) + 40);
    { uint32_t ea_ = (R(1) + 328); ctx->f[0].u = ld64(base, ea_); }
    LFS(1, R(22) + 84);
    FS(2, F(0) - F(2));
    LFS(0, F_0_E44C);
    FS(2, F(2) * F(3));
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        ctx->f[1].u = ctx->f[0].u;
    }
    STFS(R(23) + 4, 1);
    R(3) = gm_u32(R(22) + 72);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        ctx->lr = 0x8022F488u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 340, R(3));
    { uint32_t ea_ = STR_8042E450; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 336, R(0));
    LFS(3, R(22) + 40);
    { uint32_t ea_ = (R(1) + 336); ctx->f[0].u = ld64(base, ea_); }
    LFS(1, R(22) + 84);
    FS(2, F(0) - F(2));
    LFS(0, F_0_E44C);
    FS(2, F(2) * F(3));
    FS(4, F(1) + F(2));
    cr_fcmp(ctx, 0, F(0), F(4));
    if (!CR_BIT(ctx, 0)) {
        ctx->f[4].u = ctx->f[0].u;
    }
    F(0) = frsp(F(4));
    LFS(3, R(23) + 0);
    LFS(2, R(23) + 4);
    R(3) = R(1) + 152;
    LFS(1, R(23) + 8);
    R(12) = R(1) + 156;
    STFS(R(23) + 12, 4);
    NV_R(27, 0);
    STFS(R(1) + 56, 3);
    STFS(R(1) + 76, 2);
    STFS(R(1) + 96, 1);
    STFS(R(1) + 116, 0);
    gm_set_u32(R(1) + 152, R(21));
    BL(0x8022F508u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    LFS(29, F_0_E44C);
    NV_R(26, R(3));
    { uint32_t ea_ = STR_8042E450; ctx->f[30].u = ld64(base, ea_); }
    NV_R(20, R(1) + 224);
    NV_R(21, 0x43300000u);
    do {
        for (;;) {
            R(3) = gm_u32(R(1) + 152);
            if (CMPU(R(3), R(31)) <= 0) {
                GM_LOOP();
                R(5) = R(26) & 0xFFFFu;
                if (CMPS(R(5), 32) >= 0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    LFS(27, F_0_E44C);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, R(22) + 80);
                        FS(27, F(27) + F(0));
                    }
                    R(0) = gm_u8(R(22) + 67);
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = gm_u32(R(22) + 72);
                        R(4) = R(26) & 0xFFFFu;
                        LFS(28, R(22) + 36);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 72);
                        ctx->ctr = R(12);
                        ctx->lr = 0x8022F818u; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(0) = R(3) ^ 0x80000000u;
                        gm_set_u32(R(1) + 340, R(0));
                        gm_set_u32(R(1) + 336, R(21));
                        { uint32_t ea_ = (R(1) + 336); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(30));
                        FS(0, F(0) * F(28));
                        FS(27, F(27) + F(0));
                    } else {
                        LFS(0, R(22) + 68);
                        FS(27, F(27) + F(0));
                    }
                    if (CMPS(R(30), 0) != 0) {
                        if (CMPS(R(27), 0) != 0) {
                            FS(1, F(31) + F(27));
                            LFS(0, R(22) + 76);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 1)) {
                                gm_set_u32(R(1) + 152, R(27));
                                NV_R(28, 1);
                                NV_R(26, 10);
                                continue;
                            }
                        }
                    }
                    FS(31, F(31) + F(27));
                    LFS(0, R(23) + 0);
                    cr_fcmp(ctx, 0, F(0), F(31));
                    if (CR_BIT(ctx, 1)) {
                        ctx->f[0].u = ctx->f[31].u;
                    }
                    LFS(1, R(23) + 8);
                    STFS(R(23) + 0, 0);
                    cr_fcmp(ctx, 0, F(1), F(31));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[1].u = ctx->f[31].u;
                    }
                    STFS(R(23) + 8, 1);
                    NV_R(29, 1);
                } else {
                    R(0) = cntlzw(R(29));
                    STFS(R(1) + 140, 29);
                    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                    STFS(R(1) + 144, 29);
                    STFS(R(1) + 148, 29);
                    gm_set_u32(R(1) + 208, R(3));
                    gm_set_u32(R(1) + 220, R(0));
                    STFS(R(1) + 136, 31);
                    STFS(R(22) + 44, 31);
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(5), 10) != 0) {
                            if (CMPS(R(27), 0) != 0) {
                                R(9) = gm_u32(R(1) + 204);
                                R(4) = R(1) + 120;
                                R(8) = gm_u32(R(1) + 208);
                                R(6) = R(1) + 184;
                                R(7) = gm_u32(R(1) + 212);
                                R(3) = gm_u32(R(1) + 216);
                                R(0) = gm_u32(R(1) + 220);
                                gm_set_u32(R(1) + 184, R(9));
                                gm_set_u32(R(1) + 188, R(8));
                                gm_set_u32(R(1) + 192, R(7));
                                gm_set_u32(R(1) + 196, R(3));
                                gm_set_u32(R(1) + 200, R(0));
                                R(0) = gm_u32(R(22) + 0);
                                gm_set_u32(R(1) + 224, R(0));
                                R(0) = gm_u32(R(22) + 4);
                                gm_set_u32(R(1) + 228, R(0));
                                R(0) = gm_u32(R(22) + 8);
                                gm_set_u32(R(1) + 232, R(0));
                                R(0) = gm_u32(R(22) + 12);
                                gm_set_u32(R(1) + 236, R(0));
                                R(0) = gm_u32(R(22) + 16);
                                gm_set_u32(R(1) + 240, R(0));
                                R(0) = gm_u32(R(22) + 20);
                                gm_set_u32(R(1) + 244, R(0));
                                R(0) = gm_u32(R(22) + 24);
                                gm_set_u32(R(1) + 248, R(0));
                                R(0) = gm_u32(R(22) + 28);
                                gm_set_u32(R(1) + 252, R(0));
                                R(0) = gm_u32(R(22) + 32);
                                gm_set_u32(R(1) + 256, R(0));
                                R(3) = gm_u32(R(22) + 36);
                                R(0) = gm_u32(R(22) + 40);
                                gm_set_u32(R(1) + 264, R(0));
                                gm_set_u32(R(1) + 260, R(3));
                                R(3) = gm_u32(R(22) + 44);
                                R(0) = gm_u32(R(22) + 48);
                                gm_set_u32(R(1) + 272, R(0));
                                gm_set_u32(R(1) + 268, R(3));
                                R(0) = gm_u32(R(22) + 52);
                                gm_set_u32(R(1) + 276, R(0));
                                R(3) = gm_u32(R(22) + 56);
                                R(0) = gm_u32(R(22) + 60);
                                gm_set_u32(R(1) + 284, R(0));
                                gm_set_u32(R(1) + 280, R(3));
                                R(0) = gm_u16(R(22) + 64);
                                gm_set_u16(R(1) + 288, R(0));
                                R(0) = gm_u8(R(22) + 66);
                                gm_set_u8(R(1) + 290, R(0));
                                R(0) = gm_u8(R(22) + 67);
                                gm_set_u8(R(1) + 291, R(0));
                                LFS(0, R(22) + 68);
                                STFS(R(1) + 292, 0);
                                R(0) = gm_u32(R(22) + 72);
                                gm_set_u32(R(1) + 296, R(0));
                                LFS(0, R(22) + 76);
                                STFS(R(1) + 300, 0);
                                LFS(0, R(22) + 80);
                                STFS(R(1) + 304, 0);
                                LFS(0, R(22) + 84);
                                STFS(R(1) + 308, 0);
                                R(0) = gm_u32(R(22) + 88);
                                gm_set_u32(R(1) + 312, R(0));
                                R(0) = gm_u32(R(22) + 92);
                                gm_set_u32(R(1) + 316, R(0));
                                R(3) = gm_u32(R(22) + 96);
                                gm_set_u32(R(1) + 320, R(3));
                                STFS(R(1) + 120, 29);
                                STFS(R(1) + 124, 29);
                                STFS(R(1) + 128, 29);
                                STFS(R(1) + 132, 29);
                                gm_set_u32(R(1) + 184, R(20));
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 16);
                                ctx->ctr = R(12);
                                ctx->lr = 0x8022F698u; ppc_call_indirect(ctx, base, ctx->ctr);
                                LFS(1, R(1) + 128);
                                LFS(0, R(1) + 120);
                                FS(0, F(1) - F(0));
                                cr_fcmp(ctx, 0, F(0), F(29));
                                if (CR_BIT(ctx, 1)) {
                                    LFS(2, R(1) + 268);
                                    LFS(1, R(1) + 212);
                                    LFS(0, R(22) + 76);
                                    FS(1, F(2) - F(1));
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (CR_BIT(ctx, 1)) {
                                        gm_set_u32(R(1) + 152, R(27));
                                        R(3) = R(20);
                                        NV_R(28, 1);
                                        NV_R(26, 10);
                                        R(4) = 0;
                                        BL(0x8022F6DCu, hle_fn_8022C980);
                                        continue;
                                    }
                                }
                                R(3) = R(1) + 224;
                                R(4) = 0;
                                BL(0x8022F6ECu, hle_fn_8022C980);
                            }
                        }
                    }
                    R(3) = gm_u32(R(22) + 96);
                    R(4) = R(1) + 136;
                    R(5) = R(26) & 0xFFFFu;
                    R(6) = R(1) + 204;
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 16);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8022F70Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(0) = gm_u32(R(1) + 208);
                    gm_set_u32(R(1) + 152, R(0));
                    LFS(1, R(1) + 136);
                    LFS(0, R(23) + 0);
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 1)) {
                        ctx->f[1].u = ctx->f[0].u;
                    }
                    STFS(R(23) + 0, 1);
                    LFS(0, R(23) + 4);
                    LFS(1, R(1) + 140);
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 1)) {
                        ctx->f[1].u = ctx->f[0].u;
                    }
                    STFS(R(23) + 4, 1);
                    LFS(0, R(23) + 8);
                    LFS(1, R(1) + 144);
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 0)) {
                        ctx->f[1].u = ctx->f[0].u;
                    }
                    STFS(R(23) + 8, 1);
                    LFS(0, R(23) + 12);
                    LFS(1, R(1) + 148);
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 0)) {
                        ctx->f[1].u = ctx->f[0].u;
                    }
                    STFS(R(23) + 12, 1);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                    LFS(31, R(22) + 44);
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(3), 1) != 0) {
                            if (CMPS(R(3), 2) != 0) {
                                if (CMPS(R(3), 3) == 0) {
                                    break;
                                }
                            } else {
                                NV_R(29, 1);
                            }
                        } else {
                            NV_R(29, 0);
                        }
                    } else {
                        R(0) = gm_u32(R(24) + 0);
                        R(3) = 0;
                        R(0) = R(0) + R(25);
                        gm_set_u32(R(24) + 0, R(0));
                        brk_8022f8cc = 1;
                        break;
                    }
                }
                if (CMPS(R(30), 0) != 0) {
                    NV_R(27, gm_u32(R(1) + 152));
                }
                R(3) = R(1) + 152;
                R(12) = R(1) + 156;
                BL(0x8022F8ACu, __ptmf_scall_802DCBFC);
                R(0) = R(0) | 0x0u;
                NV_R(26, R(3));
            } else {
                break;
            }
        }
        if (brk_8022f8cc) break;
        R(0) = gm_u32(R(1) + 152);
        R(3) = R(28);
        gm_set_u32(R(24) + 0, R(0));
    } while (0);
    brk_8022f8cc = 0;
    R(11) = R(1) + 400;
    BL(0x8022F8FCu, __restore_gpr_entry_802DCDA4);
}

/* 0x8022F950: a leaf */
static void utm_2f950(GM_CTX) {
    LFS(1, R(3) + 80);
}

/* 0x8022F960: calls fn_8022F350; a 64-byte frame */
static void utm_2f960(GM_CTX) {
    I2_FN(0x8022F960u);
    LFS(31, F_0_E44C);
    NV_R(31, R(5) + R(6));
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u32(R(1) + 8, R(5));
    STFS(R(4) + 0, 31);
    STFS(R(4) + 8, 31);
    STFS(R(4) + 4, 31);
    STFS(R(4) + 12, 31);
    STFS(R(3) + 44, 31);
    STFS(R(3) + 48, 31);
    for (;;) {
        STFS(R(1) + 16, 31);
        R(3) = R(29);
        R(4) = R(1) + 16;
        R(5) = R(1) + 8;
        STFS(R(1) + 20, 31);
        STFS(R(1) + 24, 31);
        STFS(R(1) + 28, 31);
        BL(0x8022F9CCu, hle_fn_8022F350);
        LFS(1, R(1) + 16);
        LFS(0, R(30) + 0);
        R(0) = gm_u32(R(1) + 8);
        cr_fcmp(ctx, 0, F(0), F(1));
        R(6) = R(31) - R(0);
        if (!CR_BIT(ctx, 1)) {
            ctx->f[1].u = ctx->f[0].u;
        }
        STFS(R(30) + 0, 1);
        LFS(0, R(30) + 4);
        LFS(1, R(1) + 20);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) {
            ctx->f[1].u = ctx->f[0].u;
        }
        STFS(R(30) + 4, 1);
        LFS(0, R(30) + 8);
        LFS(1, R(1) + 24);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
        STFS(R(30) + 8, 1);
        LFS(0, R(30) + 12);
        LFS(1, R(1) + 28);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        STFS(R(30) + 12, 1);
        if (CR_BIT(ctx, 1)) {
            GM_LOOP();
        } else {
            return;
        }
    }
}

/* 0x8022FA70: calls fn_80230280, fn_8022F910, __ptmf_scall, fn_8022C980, fn_8022F350, fn_8022D5F0,
 * fn_8022D500; virtual calls; a 656-byte frame */
static void utm_2fa70(GM_CTX) {
    I2_FN(0x8022FA70u);
    LFS(0, R(3) + 44);
    NV_R(23, R(4));
    STFS(R(1) + 20, 0);
    NV_R(24, R(5));
    LFS(0, F_3_40282E38);
    NV_R(22, R(3));
    LFS(28, R(3) + 48);
    NV_R(25, R(6));
    STFS(R(1) + 16, 28);
    LFS(1, R(3) + 76);
    cr_fcmp(ctx, 0, F(1), F(0));
    NV_R(30, ctx->cr);
    NV_R(28, R(23));
    NV_R(30, rotl32(R(30), 1) & 0x1u);
    NV_R(27, R(23));
    R(6) = R(23);
    R(7) = R(24);
    R(4) = R(1) + 20;
    R(5) = R(1) + 16;
    NV_R(29, 0);
    BL(0x8022FB28u, hle_fn_80230280);
    LFS(0, R(22) + 48);
    R(0) = 0;
    LFS(2, R(1) + 20);
    ctx->f[25].u = ctx->f[1].u;
    gm_set_u32(R(1) + 116, R(0));
    FS(26, F(28) - F(0));
    LFS(0, R(1) + 16);
    R(3) = R(1) + 72;
    gm_set_u32(R(1) + 120, R(0));
    gm_set_u32(R(1) + 124, R(0));
    gm_set_u32(R(1) + 108, R(22));
    gm_set_u32(R(1) + 112, R(23));
    STFS(R(1) + 116, 2);
    STFS(R(1) + 120, 0);
    R(4) = gm_u32(R(22) + 72);
    BL(0x8022FB68u, hle_fn_8022F910);
    gm_set_u32(R(1) + 72, R(23));
    R(3) = R(1) + 72;
    R(12) = R(1) + 76;
    BL(0x8022FB78u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    LFS(29, F_0_E44C);
    NV_R(26, R(3));
    LFS(30, F_0_5_E458);
    NV_R(31, R(1) + 328);
    { uint32_t ea_ = STR_8042E450; ctx->f[31].u = ld64(base, ea_); }
    NV_R(21, 0x43300000u);
    for (;;) {
        R(9) = gm_u32(R(1) + 72);
        R(0) = R(9) - R(23);
        if (CMPS(R(0), R(24)) <= 0) {
            GM_LOOP();
            R(5) = R(26) & 0xFFFFu;
            if (CMPS(R(5), 32) >= 0) {
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                LFS(27, R(22) + 48);
                if (!CR_BIT(ctx, 2)) {
                    if (CMPU(R(28), R(27)) != 0) {
                        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                        LFS(24, R(22) + 44);
                        if (CR_BIT(ctx, 2)) {
                            LFS(23, F_0_E44C);
                        } else {
                            LFS(23, R(22) + 80);
                        }
                        R(0) = gm_u8(R(22) + 67);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = gm_u32(R(22) + 72);
                            R(4) = R(26) & 0xFFFFu;
                            LFS(22, R(22) + 36);
                            R(12) = gm_u32(R(3) + 0);
                            R(12) = gm_u32(R(12) + 72);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802300BCu; ppc_call_indirect(ctx, base, ctx->ctr);
                            R(0) = R(3) ^ 0x80000000u;
                            gm_set_u32(R(1) + 436, R(0));
                            gm_set_u32(R(1) + 432, R(21));
                            { uint32_t ea_ = (R(1) + 432); ctx->f[0].u = ld64(base, ea_); }
                            FS(0, F(0) - F(31));
                            FS(2, F(0) * F(22));
                        } else {
                            LFS(2, R(22) + 68);
                        }
                        LFS(1, R(1) + 20);
                        LFS(0, R(22) + 76);
                        FS(1, F(24) - F(1));
                        FS(1, F(23) + F(1));
                        FS(1, F(2) + F(1));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            gm_set_u32(R(1) + 72, R(28));
                            NV_R(26, 10);
                            continue;
                        }
                    }
                }
                if (CMPS(R(29), 0) != 0) {
                    LFS(1, R(22) + 80);
                    LFS(0, R(22) + 44);
                    FS(0, F(0) + F(1));
                    STFS(R(22) + 44, 0);
                }
                R(3) = gm_u32(R(22) + 72);
                NV_R(29, 1);
                LFS(22, R(22) + 40);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                ctx->lr = 0x80230130u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                gm_set_u32(R(1) + 432, R(21));
                R(0) = R(0) ^ 0x80000000u;
                LFS(0, R(22) + 48);
                gm_set_u32(R(1) + 436, R(0));
                R(3) = R(22);
                R(4) = R(26) & 0xFFFFu;
                { uint32_t ea_ = (R(1) + 432); ctx->f[1].u = ld64(base, ea_); }
                FS(1, F(1) - F(31));
                FS(1, F(1) * F(22));
                FS(0, F(0) + F(1));
                STFS(R(22) + 48, 0);
                BL(0x80230164u, hle_fn_8022D5F0);
                STFS(R(22) + 48, 27);
            } else {
                R(0) = cntlzw(R(29));
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                R(8) = rotl32(R(0), 27) & 0x7FFFFFFu;
                gm_set_u32(R(1) + 112, R(9));
                gm_set_u32(R(1) + 124, R(8));
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(5), 10) != 0) {
                        if (CMPU(R(28), R(27)) != 0) {
                            R(7) = gm_u32(R(1) + 108);
                            R(4) = R(1) + 56;
                            R(3) = gm_u32(R(1) + 116);
                            R(6) = R(1) + 88;
                            R(0) = gm_u32(R(1) + 120);
                            gm_set_u32(R(1) + 88, R(7));
                            gm_set_u32(R(1) + 92, R(9));
                            gm_set_u32(R(1) + 96, R(3));
                            gm_set_u32(R(1) + 100, R(0));
                            gm_set_u32(R(1) + 104, R(8));
                            R(0) = gm_u32(R(22) + 0);
                            gm_set_u32(R(1) + 328, R(0));
                            R(0) = gm_u32(R(22) + 4);
                            gm_set_u32(R(1) + 332, R(0));
                            R(0) = gm_u32(R(22) + 8);
                            gm_set_u32(R(1) + 336, R(0));
                            R(0) = gm_u32(R(22) + 12);
                            gm_set_u32(R(1) + 340, R(0));
                            R(0) = gm_u32(R(22) + 16);
                            gm_set_u32(R(1) + 344, R(0));
                            R(0) = gm_u32(R(22) + 20);
                            gm_set_u32(R(1) + 348, R(0));
                            R(0) = gm_u32(R(22) + 24);
                            gm_set_u32(R(1) + 352, R(0));
                            R(0) = gm_u32(R(22) + 28);
                            gm_set_u32(R(1) + 356, R(0));
                            R(0) = gm_u32(R(22) + 32);
                            gm_set_u32(R(1) + 360, R(0));
                            R(3) = gm_u32(R(22) + 36);
                            R(0) = gm_u32(R(22) + 40);
                            gm_set_u32(R(1) + 368, R(0));
                            gm_set_u32(R(1) + 364, R(3));
                            R(3) = gm_u32(R(22) + 44);
                            R(0) = gm_u32(R(22) + 48);
                            gm_set_u32(R(1) + 376, R(0));
                            gm_set_u32(R(1) + 372, R(3));
                            R(0) = gm_u32(R(22) + 52);
                            gm_set_u32(R(1) + 380, R(0));
                            R(3) = gm_u32(R(22) + 56);
                            R(0) = gm_u32(R(22) + 60);
                            gm_set_u32(R(1) + 388, R(0));
                            gm_set_u32(R(1) + 384, R(3));
                            R(0) = gm_u16(R(22) + 64);
                            gm_set_u16(R(1) + 392, R(0));
                            R(0) = gm_u8(R(22) + 66);
                            gm_set_u8(R(1) + 394, R(0));
                            R(0) = gm_u8(R(22) + 67);
                            gm_set_u8(R(1) + 395, R(0));
                            LFS(0, R(22) + 68);
                            STFS(R(1) + 396, 0);
                            R(0) = gm_u32(R(22) + 72);
                            gm_set_u32(R(1) + 400, R(0));
                            LFS(0, R(22) + 76);
                            STFS(R(1) + 404, 0);
                            LFS(0, R(22) + 80);
                            STFS(R(1) + 408, 0);
                            LFS(0, R(22) + 84);
                            STFS(R(1) + 412, 0);
                            R(0) = gm_u32(R(22) + 88);
                            gm_set_u32(R(1) + 416, R(0));
                            R(0) = gm_u32(R(22) + 92);
                            gm_set_u32(R(1) + 420, R(0));
                            R(3) = gm_u32(R(22) + 96);
                            gm_set_u32(R(1) + 424, R(3));
                            STFS(R(1) + 56, 29);
                            STFS(R(1) + 60, 29);
                            STFS(R(1) + 64, 29);
                            STFS(R(1) + 68, 29);
                            gm_set_u32(R(1) + 88, R(31));
                            R(12) = gm_u32(R(3) + 0);
                            R(12) = gm_u32(R(12) + 16);
                            ctx->ctr = R(12);
                            ctx->lr = 0x8022FCF0u; ppc_call_indirect(ctx, base, ctx->ctr);
                            LFS(1, R(1) + 64);
                            LFS(0, R(1) + 56);
                            FS(0, F(1) - F(0));
                            cr_fcmp(ctx, 0, F(0), F(29));
                            if (CR_BIT(ctx, 1)) {
                                LFS(2, R(1) + 372);
                                LFS(1, R(1) + 116);
                                LFS(0, R(22) + 76);
                                FS(1, F(2) - F(1));
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 1)) {
                                    gm_set_u32(R(1) + 72, R(28));
                                    R(3) = R(31);
                                    NV_R(26, 10);
                                    R(4) = 0;
                                    BL(0x8022FD30u, hle_fn_8022C980);
                                    continue;
                                }
                            }
                            R(3) = R(1) + 328;
                            R(4) = 0;
                            BL(0x8022FD40u, hle_fn_8022C980);
                        }
                    }
                }
                R(3) = gm_u32(R(22) + 96);
                R(4) = R(26) & 0xFFFFu;
                R(5) = R(1) + 108;
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 12);
                ctx->ctr = R(12);
                ctx->lr = 0x8022FD5Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(3), 3) != 0) {
                    if (CMPS(R(3), 1) != 0) {
                        if (CMPS(R(3), 2) != 0) {
                            if (CMPS(R(3), 4) == 0) {
                                break;
                            }
                        } else {
                            NV_R(29, 1);
                        }
                    } else {
                        NV_R(29, 0);
                    }
                } else {
                    R(0) = gm_u32(R(22) + 92);
                    R(3) = R(0) & 0x3u;
                    if (CMPU(R(3), 0x1u) != 0) {
                        if (CMPU(R(3), 0x2u) != 0) {
                            LFS(1, R(22) + 44);
                            LFS(0, R(1) + 116);
                            FS(1, F(1) - F(0));
                            cr_fcmp(ctx, 0, F(25), F(1));
                            if (!CR_BIT(ctx, 0)) {
                                ctx->f[1].u = ctx->f[25].u;
                            }
                            LFS(0, R(1) + 116);
                            ctx->f[25].u = ctx->f[1].u;
                            STFS(R(22) + 44, 0);
                        } else {
                            R(5) = gm_u32(R(1) + 112);
                            R(3) = R(1) + 128;
                            gm_set_u32(R(1) + 8, R(5));
                            R(4) = R(1) + 24;
                            R(6) = R(5) - R(23);
                            R(5) = R(1) + 8;
                            STFS(R(1) + 24, 29);
                            R(6) = R(24) - R(6);
                            STFS(R(1) + 28, 29);
                            STFS(R(1) + 32, 29);
                            STFS(R(1) + 36, 29);
                            R(7) = gm_u32(R(22) + 0);
                            gm_set_u32(R(1) + 128, R(7));
                            R(7) = gm_u32(R(22) + 4);
                            gm_set_u32(R(1) + 132, R(7));
                            R(7) = gm_u32(R(22) + 8);
                            gm_set_u32(R(1) + 136, R(7));
                            R(7) = gm_u32(R(22) + 12);
                            gm_set_u32(R(1) + 140, R(7));
                            R(7) = gm_u32(R(22) + 16);
                            gm_set_u32(R(1) + 144, R(7));
                            R(7) = gm_u32(R(22) + 20);
                            gm_set_u32(R(1) + 148, R(7));
                            R(7) = gm_u32(R(22) + 24);
                            gm_set_u32(R(1) + 152, R(7));
                            R(7) = gm_u32(R(22) + 28);
                            gm_set_u32(R(1) + 156, R(7));
                            R(7) = gm_u32(R(22) + 32);
                            gm_set_u32(R(1) + 160, R(7));
                            R(8) = gm_u32(R(22) + 36);
                            R(7) = gm_u32(R(22) + 40);
                            gm_set_u32(R(1) + 168, R(7));
                            gm_set_u32(R(1) + 164, R(8));
                            R(8) = gm_u32(R(22) + 44);
                            R(7) = gm_u32(R(22) + 48);
                            gm_set_u32(R(1) + 176, R(7));
                            gm_set_u32(R(1) + 172, R(8));
                            R(7) = gm_u32(R(22) + 52);
                            gm_set_u32(R(1) + 180, R(7));
                            R(8) = gm_u32(R(22) + 56);
                            R(7) = gm_u32(R(22) + 60);
                            gm_set_u32(R(1) + 188, R(7));
                            gm_set_u32(R(1) + 184, R(8));
                            R(7) = gm_u16(R(22) + 64);
                            gm_set_u16(R(1) + 192, R(7));
                            R(7) = gm_u8(R(22) + 66);
                            gm_set_u8(R(1) + 194, R(7));
                            R(7) = gm_u8(R(22) + 67);
                            gm_set_u8(R(1) + 195, R(7));
                            LFS(0, R(22) + 68);
                            STFS(R(1) + 196, 0);
                            R(7) = gm_u32(R(22) + 72);
                            gm_set_u32(R(1) + 200, R(7));
                            LFS(0, R(22) + 76);
                            STFS(R(1) + 204, 0);
                            LFS(0, R(22) + 80);
                            STFS(R(1) + 208, 0);
                            LFS(0, R(22) + 84);
                            STFS(R(1) + 212, 0);
                            R(7) = gm_u32(R(22) + 88);
                            gm_set_u32(R(1) + 216, R(7));
                            gm_set_u32(R(1) + 220, R(0));
                            R(0) = gm_u32(R(22) + 96);
                            gm_set_u32(R(1) + 224, R(0));
                            STFS(R(1) + 172, 29);
                            STFS(R(1) + 176, 29);
                            BL(0x8022FFC4u, hle_fn_8022F350);
                            LFS(1, R(1) + 32);
                            R(3) = R(1) + 128;
                            LFS(0, R(1) + 24);
                            R(4) = 0;
                            FS(27, F(1) - F(0));
                            BL(0x8022FFDCu, hle_fn_8022C980);
                            FS(1, F(25) - F(27));
                            LFS(0, R(1) + 116);
                            FS(0, F(0) + F(1));
                            STFS(R(22) + 44, 0);
                        }
                    } else {
                        R(5) = gm_u32(R(1) + 112);
                        R(3) = R(1) + 228;
                        gm_set_u32(R(1) + 12, R(5));
                        R(4) = R(1) + 40;
                        R(6) = R(5) - R(23);
                        R(5) = R(1) + 12;
                        STFS(R(1) + 40, 29);
                        R(6) = R(24) - R(6);
                        STFS(R(1) + 44, 29);
                        STFS(R(1) + 48, 29);
                        STFS(R(1) + 52, 29);
                        R(7) = gm_u32(R(22) + 0);
                        gm_set_u32(R(1) + 228, R(7));
                        R(7) = gm_u32(R(22) + 4);
                        gm_set_u32(R(1) + 232, R(7));
                        R(7) = gm_u32(R(22) + 8);
                        gm_set_u32(R(1) + 236, R(7));
                        R(7) = gm_u32(R(22) + 12);
                        gm_set_u32(R(1) + 240, R(7));
                        R(7) = gm_u32(R(22) + 16);
                        gm_set_u32(R(1) + 244, R(7));
                        R(7) = gm_u32(R(22) + 20);
                        gm_set_u32(R(1) + 248, R(7));
                        R(7) = gm_u32(R(22) + 24);
                        gm_set_u32(R(1) + 252, R(7));
                        R(7) = gm_u32(R(22) + 28);
                        gm_set_u32(R(1) + 256, R(7));
                        R(7) = gm_u32(R(22) + 32);
                        gm_set_u32(R(1) + 260, R(7));
                        R(8) = gm_u32(R(22) + 36);
                        R(7) = gm_u32(R(22) + 40);
                        gm_set_u32(R(1) + 268, R(7));
                        gm_set_u32(R(1) + 264, R(8));
                        R(8) = gm_u32(R(22) + 44);
                        R(7) = gm_u32(R(22) + 48);
                        gm_set_u32(R(1) + 276, R(7));
                        gm_set_u32(R(1) + 272, R(8));
                        R(7) = gm_u32(R(22) + 52);
                        gm_set_u32(R(1) + 280, R(7));
                        R(8) = gm_u32(R(22) + 56);
                        R(7) = gm_u32(R(22) + 60);
                        gm_set_u32(R(1) + 288, R(7));
                        gm_set_u32(R(1) + 284, R(8));
                        R(7) = gm_u16(R(22) + 64);
                        gm_set_u16(R(1) + 292, R(7));
                        R(7) = gm_u8(R(22) + 66);
                        gm_set_u8(R(1) + 294, R(7));
                        R(7) = gm_u8(R(22) + 67);
                        gm_set_u8(R(1) + 295, R(7));
                        LFS(0, R(22) + 68);
                        STFS(R(1) + 296, 0);
                        R(7) = gm_u32(R(22) + 72);
                        gm_set_u32(R(1) + 300, R(7));
                        LFS(0, R(22) + 76);
                        STFS(R(1) + 304, 0);
                        LFS(0, R(22) + 80);
                        STFS(R(1) + 308, 0);
                        LFS(0, R(22) + 84);
                        STFS(R(1) + 312, 0);
                        R(7) = gm_u32(R(22) + 88);
                        gm_set_u32(R(1) + 316, R(7));
                        gm_set_u32(R(1) + 320, R(0));
                        R(0) = gm_u32(R(22) + 96);
                        gm_set_u32(R(1) + 324, R(0));
                        STFS(R(1) + 272, 29);
                        STFS(R(1) + 276, 29);
                        BL(0x8022FE80u, hle_fn_8022F350);
                        LFS(1, R(1) + 48);
                        R(3) = R(1) + 228;
                        LFS(0, R(1) + 40);
                        R(4) = 0;
                        FS(27, F(1) - F(0));
                        BL(0x8022FE98u, hle_fn_8022C980);
                        FS(1, F(25) - F(27));
                        LFS(0, R(1) + 116);
                        FS(1, F(1) * F(30));
                        FS(0, F(0) + F(1));
                        STFS(R(22) + 44, 0);
                    }
                    if (CMPS(R(30), 0) != 0) {
                        NV_R(27, gm_u32(R(1) + 72));
                    }
                    NV_R(29, 0);
                }
                R(0) = gm_u32(R(1) + 112);
                gm_set_u32(R(1) + 72, R(0));
            }
            if (CMPS(R(30), 0) != 0) {
                NV_R(28, gm_u32(R(1) + 72));
            }
            R(3) = R(1) + 72;
            R(12) = R(1) + 76;
            BL(0x80230180u, __ptmf_scall_802DCBFC);
            R(0) = R(0) | 0x0u;
            NV_R(26, R(3));
        } else {
            break;
        }
    }
    LFS(1, R(22) + 44);
    LFS(0, R(1) + 116);
    FS(23, F(1) - F(0));
    cr_fcmp(ctx, 0, F(25), F(23));
    if (!CR_BIT(ctx, 0)) {
        ctx->f[23].u = ctx->f[25].u;
    }
    R(0) = gm_u32(R(22) + 92);
    R(0) = R(0) & 0x300u;
    if (CMPU(R(0), 0x100u) != 0) {
        if (CMPU(R(0), 0x200u) != 0) {
            if (CMPS(R(25), 0) == 0) {
                LFS(0, R(22) + 48);
                FS(0, F(0) + F(26));
                STFS(R(22) + 48, 0);
                ctx->f[1].u = ctx->f[23].u;
                R(11) = R(1) + 496;
                return;
            } else {
                if (CMPS(R(0), 0) != 0) {
                    ctx->f[1].u = ctx->f[23].u;
                    R(11) = R(1) + 496;
                    return;
                } else {
                    LFS(22, R(22) + 48);
                    R(3) = R(22);
                    BL(0x802301F0u, hle_fn_8022D500);
                    FS(0, F(22) - F(1));
                    STFS(R(22) + 48, 0);
                    ctx->f[1].u = ctx->f[23].u;
                    R(11) = R(1) + 496;
                    return;
                }
            }
        }
    }
    STFS(R(22) + 48, 28);
    ctx->f[1].u = ctx->f[23].u;
    R(11) = R(1) + 496;
}

/* 0x80230280: calls fn_8022F960, fn_8022C980, fn_8022F350, fn_8022D500; a 432-byte frame */
static void utm_30280(GM_CTX) {
    I2_FN(0x80230280u);
    R(0) = gm_u32(R(3) + 92);
    NV_R(28, R(4));
    LFS(31, F_0_E44C);
    NV_R(27, R(3));
    R(4) = R(0) & 0x333u;
    CR0(ctx, R(4));
    NV_R(29, R(5));
    ctx->f[2].u = ctx->f[31].u;
    NV_R(30, R(6));
    NV_R(31, R(7));
    if (CMPU(R(4), 0x300u) != 0) {
        if (CMPS(R(4), 0) != 0) {
            STFS(R(1) + 48, 31);
            R(5) = R(30);
            R(6) = R(31);
            R(4) = R(1) + 48;
            STFS(R(1) + 52, 31);
            STFS(R(1) + 56, 31);
            STFS(R(1) + 60, 31);
            R(7) = gm_u32(R(3) + 0);
            gm_set_u32(R(1) + 264, R(7));
            R(7) = gm_u32(R(3) + 4);
            gm_set_u32(R(1) + 268, R(7));
            R(7) = gm_u32(R(3) + 8);
            gm_set_u32(R(1) + 272, R(7));
            R(7) = gm_u32(R(3) + 12);
            gm_set_u32(R(1) + 276, R(7));
            R(7) = gm_u32(R(3) + 16);
            gm_set_u32(R(1) + 280, R(7));
            R(7) = gm_u32(R(3) + 20);
            gm_set_u32(R(1) + 284, R(7));
            R(7) = gm_u32(R(3) + 24);
            gm_set_u32(R(1) + 288, R(7));
            R(7) = gm_u32(R(3) + 28);
            gm_set_u32(R(1) + 292, R(7));
            R(7) = gm_u32(R(3) + 32);
            gm_set_u32(R(1) + 296, R(7));
            R(8) = gm_u32(R(3) + 36);
            R(7) = gm_u32(R(3) + 40);
            gm_set_u32(R(1) + 304, R(7));
            gm_set_u32(R(1) + 300, R(8));
            R(8) = gm_u32(R(3) + 44);
            R(7) = gm_u32(R(3) + 48);
            gm_set_u32(R(1) + 312, R(7));
            gm_set_u32(R(1) + 308, R(8));
            R(7) = gm_u32(R(3) + 52);
            gm_set_u32(R(1) + 316, R(7));
            R(8) = gm_u32(R(3) + 56);
            R(7) = gm_u32(R(3) + 60);
            gm_set_u32(R(1) + 324, R(7));
            gm_set_u32(R(1) + 320, R(8));
            R(7) = gm_u16(R(3) + 64);
            gm_set_u16(R(1) + 328, R(7));
            R(7) = gm_u8(R(3) + 66);
            gm_set_u8(R(1) + 330, R(7));
            R(7) = gm_u8(R(3) + 67);
            gm_set_u8(R(1) + 331, R(7));
            LFS(0, R(3) + 68);
            STFS(R(1) + 332, 0);
            R(7) = gm_u32(R(3) + 72);
            gm_set_u32(R(1) + 336, R(7));
            LFS(0, R(3) + 76);
            STFS(R(1) + 340, 0);
            LFS(0, R(3) + 80);
            STFS(R(1) + 344, 0);
            LFS(0, R(3) + 84);
            STFS(R(1) + 348, 0);
            R(7) = gm_u32(R(3) + 88);
            gm_set_u32(R(1) + 352, R(7));
            gm_set_u32(R(1) + 356, R(0));
            R(0) = gm_u32(R(3) + 96);
            R(3) = R(1) + 264;
            gm_set_u32(R(1) + 360, R(0));
            BL(0x802303D0u, hle_fn_8022F960);
            R(3) = R(1) + 264;
            R(4) = 0;
            BL(0x802303DCu, hle_fn_8022C980);
            LFS(3, R(1) + 48);
            LFS(2, R(1) + 56);
            LFS(1, R(1) + 52);
            LFS(0, R(1) + 60);
            FS(31, F(3) + F(2));
            FS(2, F(1) + F(0));
        }
    }
    R(0) = gm_u32(R(27) + 92);
    R(0) = R(0) & 0x30u;
    if (CMPU(R(0), 0x10u) != 0) {
        if (CMPU(R(0), 0x20u) == 0) {
            LFS(0, R(28) + 0);
            FS(0, F(0) - F(31));
            STFS(R(28) + 0, 0);
        }
    } else {
        LFS(1, F_0_5_E458);
        LFS(0, R(28) + 0);
        FS(1, F(31) * F(1));
        FS(0, F(0) - F(1));
        STFS(R(28) + 0, 0);
    }
    R(0) = gm_u32(R(27) + 92);
    R(0) = R(0) & 0x300u;
    if (CMPU(R(0), 0x100u) != 0) {
        if (CMPU(R(0), 0x200u) == 0) {
            LFS(0, R(29) + 0);
            FS(0, F(0) - F(2));
            STFS(R(29) + 0, 0);
        }
    } else {
        LFS(1, F_0_5_E458);
        LFS(0, R(29) + 0);
        FS(1, F(2) * F(1));
        FS(0, F(0) - F(1));
        STFS(R(29) + 0, 0);
    }
    R(0) = gm_u32(R(27) + 92);
    R(3) = R(0) & 0x3u;
    if (CMPU(R(3), 0x1u) != 0) {
        if (CMPU(R(3), 0x2u) != 0) {
            LFS(0, R(28) + 0);
            STFS(R(27) + 44, 0);
        } else {
            LFS(1, F_0_E44C);
            R(6) = R(31);
            gm_set_u32(R(1) + 8, R(30));
            R(3) = R(1) + 64;
            R(4) = R(1) + 16;
            R(5) = R(1) + 8;
            STFS(R(1) + 16, 1);
            STFS(R(1) + 20, 1);
            STFS(R(1) + 24, 1);
            STFS(R(1) + 28, 1);
            R(7) = gm_u32(R(27) + 0);
            gm_set_u32(R(1) + 64, R(7));
            R(7) = gm_u32(R(27) + 4);
            gm_set_u32(R(1) + 68, R(7));
            R(7) = gm_u32(R(27) + 8);
            gm_set_u32(R(1) + 72, R(7));
            R(7) = gm_u32(R(27) + 12);
            gm_set_u32(R(1) + 76, R(7));
            R(7) = gm_u32(R(27) + 16);
            gm_set_u32(R(1) + 80, R(7));
            R(7) = gm_u32(R(27) + 20);
            gm_set_u32(R(1) + 84, R(7));
            R(7) = gm_u32(R(27) + 24);
            gm_set_u32(R(1) + 88, R(7));
            R(7) = gm_u32(R(27) + 28);
            gm_set_u32(R(1) + 92, R(7));
            R(7) = gm_u32(R(27) + 32);
            gm_set_u32(R(1) + 96, R(7));
            R(8) = gm_u32(R(27) + 36);
            R(7) = gm_u32(R(27) + 40);
            gm_set_u32(R(1) + 104, R(7));
            gm_set_u32(R(1) + 100, R(8));
            R(8) = gm_u32(R(27) + 44);
            R(7) = gm_u32(R(27) + 48);
            gm_set_u32(R(1) + 112, R(7));
            gm_set_u32(R(1) + 108, R(8));
            R(7) = gm_u32(R(27) + 52);
            gm_set_u32(R(1) + 116, R(7));
            R(8) = gm_u32(R(27) + 56);
            R(7) = gm_u32(R(27) + 60);
            gm_set_u32(R(1) + 124, R(7));
            gm_set_u32(R(1) + 120, R(8));
            R(7) = gm_u16(R(27) + 64);
            gm_set_u16(R(1) + 128, R(7));
            R(7) = gm_u8(R(27) + 66);
            gm_set_u8(R(1) + 130, R(7));
            R(7) = gm_u8(R(27) + 67);
            gm_set_u8(R(1) + 131, R(7));
            LFS(0, R(27) + 68);
            STFS(R(1) + 132, 0);
            R(7) = gm_u32(R(27) + 72);
            gm_set_u32(R(1) + 136, R(7));
            LFS(0, R(27) + 76);
            STFS(R(1) + 140, 0);
            LFS(0, R(27) + 80);
            STFS(R(1) + 144, 0);
            LFS(0, R(27) + 84);
            STFS(R(1) + 148, 0);
            R(7) = gm_u32(R(27) + 88);
            gm_set_u32(R(1) + 152, R(7));
            gm_set_u32(R(1) + 156, R(0));
            R(0) = gm_u32(R(27) + 96);
            gm_set_u32(R(1) + 160, R(0));
            STFS(R(1) + 108, 1);
            STFS(R(1) + 112, 1);
            BL(0x802306C8u, hle_fn_8022F350);
            LFS(1, R(1) + 24);
            R(3) = R(1) + 64;
            LFS(0, R(1) + 16);
            R(4) = 0;
            FS(30, F(1) - F(0));
            BL(0x802306E0u, hle_fn_8022C980);
            FS(1, F(31) - F(30));
            LFS(0, R(28) + 0);
            FS(0, F(0) + F(1));
            STFS(R(27) + 44, 0);
        }
    } else {
        LFS(1, F_0_E44C);
        R(6) = R(31);
        gm_set_u32(R(1) + 12, R(30));
        R(3) = R(1) + 164;
        R(4) = R(1) + 32;
        R(5) = R(1) + 12;
        STFS(R(1) + 32, 1);
        STFS(R(1) + 36, 1);
        STFS(R(1) + 40, 1);
        STFS(R(1) + 44, 1);
        R(7) = gm_u32(R(27) + 0);
        gm_set_u32(R(1) + 164, R(7));
        R(7) = gm_u32(R(27) + 4);
        gm_set_u32(R(1) + 168, R(7));
        R(7) = gm_u32(R(27) + 8);
        gm_set_u32(R(1) + 172, R(7));
        R(7) = gm_u32(R(27) + 12);
        gm_set_u32(R(1) + 176, R(7));
        R(7) = gm_u32(R(27) + 16);
        gm_set_u32(R(1) + 180, R(7));
        R(7) = gm_u32(R(27) + 20);
        gm_set_u32(R(1) + 184, R(7));
        R(7) = gm_u32(R(27) + 24);
        gm_set_u32(R(1) + 188, R(7));
        R(7) = gm_u32(R(27) + 28);
        gm_set_u32(R(1) + 192, R(7));
        R(7) = gm_u32(R(27) + 32);
        gm_set_u32(R(1) + 196, R(7));
        R(8) = gm_u32(R(27) + 36);
        R(7) = gm_u32(R(27) + 40);
        gm_set_u32(R(1) + 204, R(7));
        gm_set_u32(R(1) + 200, R(8));
        R(8) = gm_u32(R(27) + 44);
        R(7) = gm_u32(R(27) + 48);
        gm_set_u32(R(1) + 212, R(7));
        gm_set_u32(R(1) + 208, R(8));
        R(7) = gm_u32(R(27) + 52);
        gm_set_u32(R(1) + 216, R(7));
        R(8) = gm_u32(R(27) + 56);
        R(7) = gm_u32(R(27) + 60);
        gm_set_u32(R(1) + 224, R(7));
        gm_set_u32(R(1) + 220, R(8));
        R(7) = gm_u16(R(27) + 64);
        gm_set_u16(R(1) + 228, R(7));
        R(7) = gm_u8(R(27) + 66);
        gm_set_u8(R(1) + 230, R(7));
        R(7) = gm_u8(R(27) + 67);
        gm_set_u8(R(1) + 231, R(7));
        LFS(0, R(27) + 68);
        STFS(R(1) + 232, 0);
        R(7) = gm_u32(R(27) + 72);
        gm_set_u32(R(1) + 236, R(7));
        LFS(0, R(27) + 76);
        STFS(R(1) + 240, 0);
        LFS(0, R(27) + 80);
        STFS(R(1) + 244, 0);
        LFS(0, R(27) + 84);
        STFS(R(1) + 248, 0);
        R(7) = gm_u32(R(27) + 88);
        gm_set_u32(R(1) + 252, R(7));
        gm_set_u32(R(1) + 256, R(0));
        R(0) = gm_u32(R(27) + 96);
        gm_set_u32(R(1) + 260, R(0));
        STFS(R(1) + 208, 1);
        STFS(R(1) + 212, 1);
        BL(0x80230584u, hle_fn_8022F350);
        LFS(1, R(1) + 40);
        R(3) = R(1) + 164;
        LFS(0, R(1) + 32);
        R(4) = 0;
        FS(30, F(1) - F(0));
        BL(0x8023059Cu, hle_fn_8022C980);
        FS(2, F(31) - F(30));
        LFS(1, F_0_5_E458);
        LFS(0, R(28) + 0);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(27) + 44, 0);
    }
    R(0) = gm_u32(R(27) + 92);
    R(0) = R(0) & 0x300u;
    if (CMPU(R(0), 0x300u) != 0) {
        R(3) = R(27);
        BL(0x80230720u, hle_fn_8022D500);
        LFS(0, R(29) + 0);
        FS(0, F(0) + F(1));
        STFS(R(27) + 48, 0);
    } else {
        LFS(0, R(29) + 0);
        STFS(R(27) + 48, 0);
    }
    ctx->f[1].u = ctx->f[31].u;
    R(11) = R(1) + 400;
}

/* ================================================================== ut::TextWriterBase<wchar_t> (by use: the same for wide text) */

/* 0x80230760: a leaf */
static void utm_30760(GM_CTX) {
    R(0) = gm_u32(R(3) + 92);
    R(0) = R(0) &R(4);
    R(0) = R(0) - R(5);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80230780 nw4r::ut::TextWriterBase<w>::__ct: calls fn_8022C600; a 16-byte frame */
static void utm_nw4r_ut_TextWriterBase_w____ct(GM_CTX) {
    I2_FN(0x80230780u);
    NV_R(31, R(3));
    BL(0x80230798u, hle_fn_8022C600);
    LFS(0, F_0_E44C);
    R(5) = 4;
    LFS(1, F_3_40282E38);
    R(4) = 0;
    R(0) = D_8042AC5C;
    STFS(R(31) + 76, 1);
    R(3) = R(31);
    STFS(R(31) + 80, 0);
    STFS(R(31) + 84, 0);
    gm_set_u32(R(31) + 88, R(5));
    gm_set_u32(R(31) + 92, R(4));
    gm_set_u32(R(31) + 96, R(0));
}

/* 0x802307E0 nw4r::ut::TextWriterBase<w>::__dt: calls fn_8022C980, __dl__FPv; a 16-byte frame */
static void utm_nw4r_ut_TextWriterBase_w____dt(GM_CTX) {
    I2_FN(0x802307E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8023080Cu, hle_fn_8022C980);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8023081Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80230840: virtual calls; a 48-byte frame */
static void utm_30840(GM_CTX) {
    I2_FN(0x80230840u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 72);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        ctx->lr = 0x80230880u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = STR_8042E450; ctx->f[1].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    LFS(2, R(31) + 40);
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    FS(0, F(0) * F(2));
    FS(0, F(31) - F(0));
    STFS(R(31) + 84, 0);
}

/* 0x80230950: calls fn_802E4390, fn_802322C0, fn_8022C980; a 320-byte frame */
static void utm_30950(GM_CTX) {
    I2_FN(0x80230950u);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(16, R(4));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(15, gm_u32(D_8042AC58));
    R(11) = R(31) + 328;
    LFS(0, F_0_E44C);
    R(0) = R(31) + 8;
    cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
    R(12) = 0x2000000u;
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    STFS(R(31) + 120, 0);
    STFS(R(31) + 124, 0);
    STFS(R(31) + 128, 0);
    STFS(R(31) + 132, 0);
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_8042999C);
        R(0) = gm_u32(R(1) + 0);
        NV_R(15, (uint32_t)-(int32_t)R(3));
        NV_R(15, R(15) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(15); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(15, R(1) + 8);
    }
    R(4) = gm_u32(D_8042999C);
    R(3) = R(15);
    R(5) = R(16);
    R(6) = R(31) + 104;
    BL(0x80230A1Cu, fn_802E4390);
    R(4) = gm_u32(D_8042999C);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    NV_R(16, gm_u32(R(30) + 0));
    R(5) = R(15);
    NV_R(17, gm_u32(R(30) + 4));
    R(6) = R(3);
    NV_R(18, gm_u32(R(30) + 8));
    R(3) = R(31) + 136;
    NV_R(19, gm_u32(R(30) + 12));
    R(4) = R(31) + 120;
    NV_R(20, gm_u32(R(30) + 16));
    NV_R(21, gm_u32(R(30) + 20));
    NV_R(22, gm_u32(R(30) + 24));
    NV_R(23, gm_u32(R(30) + 28));
    NV_R(24, gm_u32(R(30) + 32));
    NV_R(25, gm_u32(R(30) + 36));
    NV_R(26, gm_u32(R(30) + 40));
    NV_R(27, gm_u32(R(30) + 44));
    NV_R(28, gm_u32(R(30) + 48));
    NV_R(29, gm_u32(R(30) + 52));
    R(12) = gm_u32(R(30) + 56);
    R(11) = gm_u32(R(30) + 60);
    R(10) = gm_u16(R(30) + 64);
    R(9) = gm_u8(R(30) + 66);
    R(8) = gm_u8(R(30) + 67);
    LFS(3, R(30) + 68);
    R(7) = gm_u32(R(30) + 72);
    LFS(2, R(30) + 76);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 84);
    R(0) = gm_u32(R(30) + 88);
    NV_R(15, gm_u32(R(30) + 92));
    NV_R(30, gm_u32(R(30) + 96));
    gm_set_u32(R(31) + 136, R(16));
    gm_set_u32(R(31) + 140, R(17));
    gm_set_u32(R(31) + 144, R(18));
    gm_set_u32(R(31) + 148, R(19));
    gm_set_u32(R(31) + 152, R(20));
    gm_set_u32(R(31) + 156, R(21));
    gm_set_u32(R(31) + 160, R(22));
    gm_set_u32(R(31) + 164, R(23));
    gm_set_u32(R(31) + 168, R(24));
    gm_set_u32(R(31) + 172, R(25));
    gm_set_u32(R(31) + 176, R(26));
    gm_set_u32(R(31) + 180, R(27));
    gm_set_u32(R(31) + 184, R(28));
    gm_set_u32(R(31) + 188, R(29));
    gm_set_u32(R(31) + 192, R(12));
    gm_set_u32(R(31) + 196, R(11));
    gm_set_u16(R(31) + 200, R(10));
    gm_set_u8(R(31) + 202, R(9));
    gm_set_u8(R(31) + 203, R(8));
    STFS(R(31) + 204, 3);
    gm_set_u32(R(31) + 208, R(7));
    STFS(R(31) + 212, 2);
    STFS(R(31) + 216, 1);
    STFS(R(31) + 220, 0);
    gm_set_u32(R(31) + 224, R(0));
    gm_set_u32(R(31) + 228, R(15));
    gm_set_u32(R(31) + 232, R(30));
    BL(0x80230B1Cu, hle_fn_802322C0);
    R(3) = R(31) + 136;
    R(4) = 0;
    BL(0x80230B28u, hle_fn_8022C980);
    LFS(1, R(31) + 128);
    LFS(0, R(31) + 120);
    FS(1, F(1) - F(0));
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 320);
    R(11) = (uint32_t)(gm_frame_sp + 320);
}

/* 0x80230B60: calls fn_802E4390, fn_802322C0, fn_8022C980; a 320-byte frame */
static void utm_30b60(GM_CTX) {
    I2_FN(0x80230B60u);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(16, R(4));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(15, gm_u32(D_8042AC58));
    R(11) = R(31) + 328;
    LFS(0, F_0_E44C);
    R(0) = R(31) + 8;
    cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
    R(12) = 0x2000000u;
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    STFS(R(31) + 120, 0);
    STFS(R(31) + 124, 0);
    STFS(R(31) + 128, 0);
    STFS(R(31) + 132, 0);
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_8042999C);
        R(0) = gm_u32(R(1) + 0);
        NV_R(15, (uint32_t)-(int32_t)R(3));
        NV_R(15, R(15) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(15); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(15, R(1) + 8);
    }
    R(4) = gm_u32(D_8042999C);
    R(3) = R(15);
    R(5) = R(16);
    R(6) = R(31) + 104;
    BL(0x80230C2Cu, fn_802E4390);
    R(4) = gm_u32(D_8042999C);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    NV_R(16, gm_u32(R(30) + 0));
    R(5) = R(15);
    NV_R(17, gm_u32(R(30) + 4));
    R(6) = R(3);
    NV_R(18, gm_u32(R(30) + 8));
    R(3) = R(31) + 136;
    NV_R(19, gm_u32(R(30) + 12));
    R(4) = R(31) + 120;
    NV_R(20, gm_u32(R(30) + 16));
    NV_R(21, gm_u32(R(30) + 20));
    NV_R(22, gm_u32(R(30) + 24));
    NV_R(23, gm_u32(R(30) + 28));
    NV_R(24, gm_u32(R(30) + 32));
    NV_R(25, gm_u32(R(30) + 36));
    NV_R(26, gm_u32(R(30) + 40));
    NV_R(27, gm_u32(R(30) + 44));
    NV_R(28, gm_u32(R(30) + 48));
    NV_R(29, gm_u32(R(30) + 52));
    R(12) = gm_u32(R(30) + 56);
    R(11) = gm_u32(R(30) + 60);
    R(10) = gm_u16(R(30) + 64);
    R(9) = gm_u8(R(30) + 66);
    R(8) = gm_u8(R(30) + 67);
    LFS(3, R(30) + 68);
    R(7) = gm_u32(R(30) + 72);
    LFS(2, R(30) + 76);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 84);
    R(0) = gm_u32(R(30) + 88);
    NV_R(15, gm_u32(R(30) + 92));
    NV_R(30, gm_u32(R(30) + 96));
    gm_set_u32(R(31) + 136, R(16));
    gm_set_u32(R(31) + 140, R(17));
    gm_set_u32(R(31) + 144, R(18));
    gm_set_u32(R(31) + 148, R(19));
    gm_set_u32(R(31) + 152, R(20));
    gm_set_u32(R(31) + 156, R(21));
    gm_set_u32(R(31) + 160, R(22));
    gm_set_u32(R(31) + 164, R(23));
    gm_set_u32(R(31) + 168, R(24));
    gm_set_u32(R(31) + 172, R(25));
    gm_set_u32(R(31) + 176, R(26));
    gm_set_u32(R(31) + 180, R(27));
    gm_set_u32(R(31) + 184, R(28));
    gm_set_u32(R(31) + 188, R(29));
    gm_set_u32(R(31) + 192, R(12));
    gm_set_u32(R(31) + 196, R(11));
    gm_set_u16(R(31) + 200, R(10));
    gm_set_u8(R(31) + 202, R(9));
    gm_set_u8(R(31) + 203, R(8));
    STFS(R(31) + 204, 3);
    gm_set_u32(R(31) + 208, R(7));
    STFS(R(31) + 212, 2);
    STFS(R(31) + 216, 1);
    STFS(R(31) + 220, 0);
    gm_set_u32(R(31) + 224, R(0));
    gm_set_u32(R(31) + 228, R(15));
    gm_set_u32(R(31) + 232, R(30));
    BL(0x80230D2Cu, hle_fn_802322C0);
    R(3) = R(31) + 136;
    R(4) = 0;
    BL(0x80230D38u, hle_fn_8022C980);
    LFS(1, R(31) + 132);
    LFS(0, R(31) + 124);
    FS(1, F(1) - F(0));
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 320);
    R(11) = (uint32_t)(gm_frame_sp + 320);
}

/* 0x80230D70: calls fn_802E4390, fn_802322C0, fn_8022C980; a 288-byte frame */
static void utm_30d70(GM_CTX) {
    I2_FN(0x80230D70u);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(18, R(4));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(15, gm_u32(D_8042AC58));
    R(11) = R(31) + 296;
    R(0) = R(31) + 8;
    R(12) = 0x3000000u;
    cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_8042999C);
        R(0) = gm_u32(R(1) + 0);
        NV_R(15, (uint32_t)-(int32_t)R(3));
        NV_R(15, R(15) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(15); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(15, R(1) + 8);
    }
    R(4) = gm_u32(D_8042999C);
    R(3) = R(15);
    R(6) = R(31) + 104;
    BL(0x80230E24u, fn_802E4390);
    R(4) = gm_u32(D_8042999C);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    NV_R(16, gm_u32(R(30) + 0));
    R(4) = R(18);
    NV_R(17, gm_u32(R(30) + 4));
    R(5) = R(15);
    NV_R(18, gm_u32(R(30) + 8));
    R(6) = R(3);
    NV_R(19, gm_u32(R(30) + 12));
    R(3) = R(31) + 116;
    NV_R(20, gm_u32(R(30) + 16));
    NV_R(21, gm_u32(R(30) + 20));
    NV_R(22, gm_u32(R(30) + 24));
    NV_R(23, gm_u32(R(30) + 28));
    NV_R(24, gm_u32(R(30) + 32));
    NV_R(25, gm_u32(R(30) + 36));
    NV_R(26, gm_u32(R(30) + 40));
    NV_R(27, gm_u32(R(30) + 44));
    NV_R(28, gm_u32(R(30) + 48));
    NV_R(29, gm_u32(R(30) + 52));
    R(12) = gm_u32(R(30) + 56);
    R(11) = gm_u32(R(30) + 60);
    R(10) = gm_u16(R(30) + 64);
    R(9) = gm_u8(R(30) + 66);
    R(8) = gm_u8(R(30) + 67);
    LFS(3, R(30) + 68);
    R(7) = gm_u32(R(30) + 72);
    LFS(2, R(30) + 76);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 84);
    R(0) = gm_u32(R(30) + 88);
    NV_R(15, gm_u32(R(30) + 92));
    NV_R(30, gm_u32(R(30) + 96));
    gm_set_u32(R(31) + 116, R(16));
    gm_set_u32(R(31) + 120, R(17));
    gm_set_u32(R(31) + 124, R(18));
    gm_set_u32(R(31) + 128, R(19));
    gm_set_u32(R(31) + 132, R(20));
    gm_set_u32(R(31) + 136, R(21));
    gm_set_u32(R(31) + 140, R(22));
    gm_set_u32(R(31) + 144, R(23));
    gm_set_u32(R(31) + 148, R(24));
    gm_set_u32(R(31) + 152, R(25));
    gm_set_u32(R(31) + 156, R(26));
    gm_set_u32(R(31) + 160, R(27));
    gm_set_u32(R(31) + 164, R(28));
    gm_set_u32(R(31) + 168, R(29));
    gm_set_u32(R(31) + 172, R(12));
    gm_set_u32(R(31) + 176, R(11));
    gm_set_u16(R(31) + 180, R(10));
    gm_set_u8(R(31) + 182, R(9));
    gm_set_u8(R(31) + 183, R(8));
    STFS(R(31) + 184, 3);
    gm_set_u32(R(31) + 188, R(7));
    STFS(R(31) + 192, 2);
    STFS(R(31) + 196, 1);
    STFS(R(31) + 200, 0);
    gm_set_u32(R(31) + 204, R(0));
    gm_set_u32(R(31) + 208, R(15));
    gm_set_u32(R(31) + 212, R(30));
    BL(0x80230F24u, hle_fn_802322C0);
    R(3) = R(31) + 116;
    R(4) = 0;
    BL(0x80230F30u, hle_fn_8022C980);
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 288);
    R(11) = (uint32_t)(gm_frame_sp + 288);
}

/* 0x80230F50: calls fn_802E4390, fn_802322C0, fn_8022C980; a 192-byte frame */
static void utm_30f50(GM_CTX) {
    I2_FN(0x80230F50u);
    NV_R(31, R(1));
    NV_R(15, gm_u32(D_8042AC58));
    NV_R(30, R(3));
    NV_R(18, R(4));
    if (CMPS(R(15), 0) == 0) {
        R(3) = gm_u32(D_8042999C);
        R(0) = gm_u32(R(1) + 0);
        NV_R(15, (uint32_t)-(int32_t)R(3));
        NV_R(15, R(15) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(15); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(15, R(1) + 8);
    }
    R(4) = gm_u32(D_8042999C);
    R(3) = R(15);
    BL(0x80230FA4u, fn_802E4390);
    R(4) = gm_u32(D_8042999C);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    NV_R(16, gm_u32(R(30) + 0));
    R(4) = R(18);
    NV_R(17, gm_u32(R(30) + 4));
    R(5) = R(15);
    NV_R(18, gm_u32(R(30) + 8));
    R(6) = R(3);
    NV_R(19, gm_u32(R(30) + 12));
    R(3) = R(31) + 8;
    NV_R(20, gm_u32(R(30) + 16));
    NV_R(21, gm_u32(R(30) + 20));
    NV_R(22, gm_u32(R(30) + 24));
    NV_R(23, gm_u32(R(30) + 28));
    NV_R(24, gm_u32(R(30) + 32));
    NV_R(25, gm_u32(R(30) + 36));
    NV_R(26, gm_u32(R(30) + 40));
    NV_R(27, gm_u32(R(30) + 44));
    NV_R(28, gm_u32(R(30) + 48));
    NV_R(29, gm_u32(R(30) + 52));
    R(12) = gm_u32(R(30) + 56);
    R(11) = gm_u32(R(30) + 60);
    R(10) = gm_u16(R(30) + 64);
    R(9) = gm_u8(R(30) + 66);
    R(8) = gm_u8(R(30) + 67);
    LFS(3, R(30) + 68);
    R(7) = gm_u32(R(30) + 72);
    LFS(2, R(30) + 76);
    LFS(1, R(30) + 80);
    LFS(0, R(30) + 84);
    R(0) = gm_u32(R(30) + 88);
    NV_R(15, gm_u32(R(30) + 92));
    NV_R(30, gm_u32(R(30) + 96));
    gm_set_u32(R(31) + 8, R(16));
    gm_set_u32(R(31) + 12, R(17));
    gm_set_u32(R(31) + 16, R(18));
    gm_set_u32(R(31) + 20, R(19));
    gm_set_u32(R(31) + 24, R(20));
    gm_set_u32(R(31) + 28, R(21));
    gm_set_u32(R(31) + 32, R(22));
    gm_set_u32(R(31) + 36, R(23));
    gm_set_u32(R(31) + 40, R(24));
    gm_set_u32(R(31) + 44, R(25));
    gm_set_u32(R(31) + 48, R(26));
    gm_set_u32(R(31) + 52, R(27));
    gm_set_u32(R(31) + 56, R(28));
    gm_set_u32(R(31) + 60, R(29));
    gm_set_u32(R(31) + 64, R(12));
    gm_set_u32(R(31) + 68, R(11));
    gm_set_u16(R(31) + 72, R(10));
    gm_set_u8(R(31) + 74, R(9));
    gm_set_u8(R(31) + 75, R(8));
    STFS(R(31) + 76, 3);
    gm_set_u32(R(31) + 80, R(7));
    STFS(R(31) + 84, 2);
    STFS(R(31) + 88, 1);
    STFS(R(31) + 92, 0);
    gm_set_u32(R(31) + 96, R(0));
    gm_set_u32(R(31) + 100, R(15));
    gm_set_u32(R(31) + 104, R(30));
    BL(0x802310A4u, hle_fn_802322C0);
    R(3) = R(31) + 8;
    R(4) = 0;
    BL(0x802310B0u, hle_fn_8022C980);
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 192);
    R(11) = (uint32_t)(gm_frame_sp + 192);
}

/* 0x80231220: calls fn_802322C0, fn_8022C980; a 192-byte frame */
static void utm_31220(GM_CTX) {
    I2_FN(0x80231220u);
    LFS(4, F_0_E44C);
    R(6) = R(5);
    NV_R(16, gm_u32(R(3) + 0));
    R(5) = R(4);
    NV_R(17, gm_u32(R(3) + 4));
    R(4) = R(1) + 8;
    NV_R(18, gm_u32(R(3) + 8));
    NV_R(19, gm_u32(R(3) + 12));
    NV_R(20, gm_u32(R(3) + 16));
    NV_R(21, gm_u32(R(3) + 20));
    NV_R(22, gm_u32(R(3) + 24));
    NV_R(23, gm_u32(R(3) + 28));
    NV_R(24, gm_u32(R(3) + 32));
    NV_R(25, gm_u32(R(3) + 36));
    NV_R(26, gm_u32(R(3) + 40));
    NV_R(27, gm_u32(R(3) + 44));
    NV_R(28, gm_u32(R(3) + 48));
    NV_R(29, gm_u32(R(3) + 52));
    NV_R(30, gm_u32(R(3) + 56));
    NV_R(31, gm_u32(R(3) + 60));
    R(12) = gm_u16(R(3) + 64);
    R(11) = gm_u8(R(3) + 66);
    R(10) = gm_u8(R(3) + 67);
    LFS(3, R(3) + 68);
    R(9) = gm_u32(R(3) + 72);
    LFS(2, R(3) + 76);
    LFS(1, R(3) + 80);
    LFS(0, R(3) + 84);
    R(8) = gm_u32(R(3) + 88);
    R(7) = gm_u32(R(3) + 92);
    R(0) = gm_u32(R(3) + 96);
    R(3) = R(1) + 24;
    STFS(R(1) + 8, 4);
    STFS(R(1) + 12, 4);
    STFS(R(1) + 16, 4);
    STFS(R(1) + 20, 4);
    gm_set_u32(R(1) + 24, R(16));
    gm_set_u32(R(1) + 28, R(17));
    gm_set_u32(R(1) + 32, R(18));
    gm_set_u32(R(1) + 36, R(19));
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
    gm_set_u32(R(1) + 84, R(31));
    gm_set_u16(R(1) + 88, R(12));
    gm_set_u8(R(1) + 90, R(11));
    gm_set_u8(R(1) + 91, R(10));
    STFS(R(1) + 92, 3);
    gm_set_u32(R(1) + 96, R(9));
    STFS(R(1) + 100, 2);
    STFS(R(1) + 104, 1);
    STFS(R(1) + 108, 0);
    gm_set_u32(R(1) + 112, R(8));
    gm_set_u32(R(1) + 116, R(7));
    gm_set_u32(R(1) + 120, R(0));
    BL(0x80231334u, hle_fn_802322C0);
    R(3) = R(1) + 24;
    R(4) = 0;
    BL(0x80231340u, hle_fn_8022C980);
    LFS(1, R(1) + 20);
    R(11) = R(1) + 192;
    LFS(0, R(1) + 12);
    FS(1, F(1) - F(0));
    BL(0x80231354u, __restore_gpr_entry_802DCD94);
}

/* 0x80231370: calls fn_802322C0, fn_8022C980; a 176-byte frame */
static void utm_31370(GM_CTX) {
    I2_FN(0x80231370u);
    NV_R(16, gm_u32(R(3) + 0));
    NV_R(17, gm_u32(R(3) + 4));
    NV_R(18, gm_u32(R(3) + 8));
    NV_R(19, gm_u32(R(3) + 12));
    NV_R(20, gm_u32(R(3) + 16));
    NV_R(21, gm_u32(R(3) + 20));
    NV_R(22, gm_u32(R(3) + 24));
    NV_R(23, gm_u32(R(3) + 28));
    NV_R(24, gm_u32(R(3) + 32));
    NV_R(25, gm_u32(R(3) + 36));
    NV_R(26, gm_u32(R(3) + 40));
    NV_R(27, gm_u32(R(3) + 44));
    NV_R(28, gm_u32(R(3) + 48));
    NV_R(29, gm_u32(R(3) + 52));
    NV_R(30, gm_u32(R(3) + 56));
    NV_R(31, gm_u32(R(3) + 60));
    R(12) = gm_u16(R(3) + 64);
    R(11) = gm_u8(R(3) + 66);
    R(10) = gm_u8(R(3) + 67);
    LFS(3, R(3) + 68);
    R(9) = gm_u32(R(3) + 72);
    LFS(2, R(3) + 76);
    LFS(1, R(3) + 80);
    LFS(0, R(3) + 84);
    R(8) = gm_u32(R(3) + 88);
    R(7) = gm_u32(R(3) + 92);
    R(0) = gm_u32(R(3) + 96);
    R(3) = R(1) + 8;
    gm_set_u32(R(1) + 8, R(16));
    gm_set_u32(R(1) + 12, R(17));
    gm_set_u32(R(1) + 16, R(18));
    gm_set_u32(R(1) + 20, R(19));
    gm_set_u32(R(1) + 24, R(20));
    gm_set_u32(R(1) + 28, R(21));
    gm_set_u32(R(1) + 32, R(22));
    gm_set_u32(R(1) + 36, R(23));
    gm_set_u32(R(1) + 40, R(24));
    gm_set_u32(R(1) + 44, R(25));
    gm_set_u32(R(1) + 48, R(26));
    gm_set_u32(R(1) + 52, R(27));
    gm_set_u32(R(1) + 56, R(28));
    gm_set_u32(R(1) + 60, R(29));
    gm_set_u32(R(1) + 64, R(30));
    gm_set_u32(R(1) + 68, R(31));
    gm_set_u16(R(1) + 72, R(12));
    gm_set_u8(R(1) + 74, R(11));
    gm_set_u8(R(1) + 75, R(10));
    STFS(R(1) + 76, 3);
    gm_set_u32(R(1) + 80, R(9));
    STFS(R(1) + 84, 2);
    STFS(R(1) + 88, 1);
    STFS(R(1) + 92, 0);
    gm_set_u32(R(1) + 96, R(8));
    gm_set_u32(R(1) + 100, R(7));
    gm_set_u32(R(1) + 104, R(0));
    BL(0x80231464u, hle_fn_802322C0);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x80231470u, hle_fn_8022C980);
    R(11) = R(1) + 176;
}

/* 0x80231490: calls fn_802E4390, fn_802323E0, fn_8022C980; a 256-byte frame */
static void utm_31490(GM_CTX) {
    I2_FN(0x80231490u);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(28, R(4));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(29, gm_u32(D_8042AC58));
    R(11) = R(31) + 264;
    R(0) = R(31) + 8;
    R(12) = 0x2000000u;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_8042999C);
        R(0) = gm_u32(R(1) + 0);
        NV_R(29, (uint32_t)-(int32_t)R(3));
        NV_R(29, R(29) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(29); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(29, R(1) + 8);
    }
    R(4) = gm_u32(D_8042999C);
    R(3) = R(29);
    R(5) = R(28);
    R(6) = R(31) + 104;
    BL(0x80231558u, fn_802E4390);
    R(4) = gm_u32(D_8042999C);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    R(0) = gm_u32(R(30) + 0);
    R(5) = R(3);
    gm_set_u32(R(31) + 116, R(0));
    R(4) = R(29);
    R(3) = R(31) + 116;
    R(6) = 0;
    R(0) = gm_u32(R(30) + 4);
    gm_set_u32(R(31) + 120, R(0));
    R(0) = gm_u32(R(30) + 8);
    gm_set_u32(R(31) + 124, R(0));
    R(0) = gm_u32(R(30) + 12);
    gm_set_u32(R(31) + 128, R(0));
    R(0) = gm_u32(R(30) + 16);
    gm_set_u32(R(31) + 132, R(0));
    R(0) = gm_u32(R(30) + 20);
    gm_set_u32(R(31) + 136, R(0));
    R(0) = gm_u32(R(30) + 24);
    gm_set_u32(R(31) + 140, R(0));
    R(0) = gm_u32(R(30) + 28);
    gm_set_u32(R(31) + 144, R(0));
    R(0) = gm_u32(R(30) + 32);
    gm_set_u32(R(31) + 148, R(0));
    R(7) = gm_u32(R(30) + 36);
    R(0) = gm_u32(R(30) + 40);
    gm_set_u32(R(31) + 156, R(0));
    gm_set_u32(R(31) + 152, R(7));
    R(7) = gm_u32(R(30) + 44);
    R(0) = gm_u32(R(30) + 48);
    gm_set_u32(R(31) + 164, R(0));
    gm_set_u32(R(31) + 160, R(7));
    R(0) = gm_u32(R(30) + 52);
    gm_set_u32(R(31) + 168, R(0));
    R(7) = gm_u32(R(30) + 56);
    R(0) = gm_u32(R(30) + 60);
    gm_set_u32(R(31) + 176, R(0));
    gm_set_u32(R(31) + 172, R(7));
    R(0) = gm_u16(R(30) + 64);
    gm_set_u16(R(31) + 180, R(0));
    R(0) = gm_u8(R(30) + 66);
    gm_set_u8(R(31) + 182, R(0));
    R(0) = gm_u8(R(30) + 67);
    gm_set_u8(R(31) + 183, R(0));
    LFS(0, R(30) + 68);
    STFS(R(31) + 184, 0);
    R(0) = gm_u32(R(30) + 72);
    gm_set_u32(R(31) + 188, R(0));
    LFS(0, R(30) + 76);
    STFS(R(31) + 192, 0);
    LFS(0, R(30) + 80);
    STFS(R(31) + 196, 0);
    LFS(0, R(30) + 84);
    STFS(R(31) + 200, 0);
    R(0) = gm_u32(R(30) + 88);
    gm_set_u32(R(31) + 204, R(0));
    R(0) = gm_u32(R(30) + 92);
    gm_set_u32(R(31) + 208, R(0));
    R(0) = gm_u32(R(30) + 96);
    gm_set_u32(R(31) + 212, R(0));
    BL(0x80231658u, hle_fn_802323E0);
    LFS(0, R(31) + 164);
    ctx->f[31].u = ctx->f[1].u;
    LFS(2, R(31) + 160);
    R(3) = R(31) + 116;
    STFS(R(30) + 44, 2);
    R(4) = 0;
    STFS(R(30) + 48, 0);
    BL(0x80231678u, hle_fn_8022C980);
    ctx->f[1].u = ctx->f[31].u;
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 256);
}

/* 0x802316B0: calls fn_802E4390, fn_802323E0, fn_8022C980; a 144-byte frame */
static void utm_316b0(GM_CTX) {
    I2_FN(0x802316B0u);
    R(7) = R(4);
    R(6) = R(5);
    NV_R(31, R(1));
    NV_R(30, R(3));
    NV_R(29, gm_u32(D_8042AC58));
    if (CMPS(R(29), 0) == 0) {
        R(3) = gm_u32(D_8042999C);
        R(0) = gm_u32(R(1) + 0);
        NV_R(29, (uint32_t)-(int32_t)R(3));
        NV_R(29, R(29) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(29); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(29, R(1) + 8);
    }
    R(4) = gm_u32(D_8042999C);
    R(3) = R(29);
    R(5) = R(7);
    BL(0x80231718u, fn_802E4390);
    R(4) = gm_u32(D_8042999C);
    R(0) = R(4) - 1;
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = R(0);
    }
    R(0) = gm_u32(R(30) + 0);
    R(5) = R(3);
    gm_set_u32(R(31) + 8, R(0));
    R(4) = R(29);
    R(3) = R(31) + 8;
    R(6) = 0;
    R(0) = gm_u32(R(30) + 4);
    gm_set_u32(R(31) + 12, R(0));
    R(0) = gm_u32(R(30) + 8);
    gm_set_u32(R(31) + 16, R(0));
    R(0) = gm_u32(R(30) + 12);
    gm_set_u32(R(31) + 20, R(0));
    R(0) = gm_u32(R(30) + 16);
    gm_set_u32(R(31) + 24, R(0));
    R(0) = gm_u32(R(30) + 20);
    gm_set_u32(R(31) + 28, R(0));
    R(0) = gm_u32(R(30) + 24);
    gm_set_u32(R(31) + 32, R(0));
    R(0) = gm_u32(R(30) + 28);
    gm_set_u32(R(31) + 36, R(0));
    R(0) = gm_u32(R(30) + 32);
    gm_set_u32(R(31) + 40, R(0));
    R(7) = gm_u32(R(30) + 36);
    R(0) = gm_u32(R(30) + 40);
    gm_set_u32(R(31) + 48, R(0));
    gm_set_u32(R(31) + 44, R(7));
    R(7) = gm_u32(R(30) + 44);
    R(0) = gm_u32(R(30) + 48);
    gm_set_u32(R(31) + 56, R(0));
    gm_set_u32(R(31) + 52, R(7));
    R(0) = gm_u32(R(30) + 52);
    gm_set_u32(R(31) + 60, R(0));
    R(7) = gm_u32(R(30) + 56);
    R(0) = gm_u32(R(30) + 60);
    gm_set_u32(R(31) + 68, R(0));
    gm_set_u32(R(31) + 64, R(7));
    R(0) = gm_u16(R(30) + 64);
    gm_set_u16(R(31) + 72, R(0));
    R(0) = gm_u8(R(30) + 66);
    gm_set_u8(R(31) + 74, R(0));
    R(0) = gm_u8(R(30) + 67);
    gm_set_u8(R(31) + 75, R(0));
    LFS(0, R(30) + 68);
    STFS(R(31) + 76, 0);
    R(0) = gm_u32(R(30) + 72);
    gm_set_u32(R(31) + 80, R(0));
    LFS(0, R(30) + 76);
    STFS(R(31) + 84, 0);
    LFS(0, R(30) + 80);
    STFS(R(31) + 88, 0);
    LFS(0, R(30) + 84);
    STFS(R(31) + 92, 0);
    R(0) = gm_u32(R(30) + 88);
    gm_set_u32(R(31) + 96, R(0));
    R(0) = gm_u32(R(30) + 92);
    gm_set_u32(R(31) + 100, R(0));
    R(0) = gm_u32(R(30) + 96);
    gm_set_u32(R(31) + 104, R(0));
    BL(0x80231818u, hle_fn_802323E0);
    LFS(0, R(31) + 56);
    ctx->f[31].u = ctx->f[1].u;
    LFS(2, R(31) + 52);
    R(3) = R(31) + 8;
    STFS(R(30) + 44, 2);
    R(4) = 0;
    STFS(R(30) + 48, 0);
    BL(0x80231838u, hle_fn_8022C980);
    ctx->f[1].u = ctx->f[31].u;
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 144);
}

/* 0x80231870: calls fn_802323E0, fn_8022C980; a 144-byte frame */
static void utm_31870(GM_CTX) {
    I2_FN(0x80231870u);
    R(6) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 0);
    gm_set_u32(R(1) + 8, R(0));
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(R(1) + 12, R(0));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 16, R(0));
    R(0) = gm_u32(R(3) + 12);
    gm_set_u32(R(1) + 20, R(0));
    R(0) = gm_u32(R(3) + 16);
    gm_set_u32(R(1) + 24, R(0));
    R(0) = gm_u32(R(3) + 20);
    gm_set_u32(R(1) + 28, R(0));
    R(0) = gm_u32(R(3) + 24);
    gm_set_u32(R(1) + 32, R(0));
    R(0) = gm_u32(R(3) + 28);
    gm_set_u32(R(1) + 36, R(0));
    R(0) = gm_u32(R(3) + 32);
    gm_set_u32(R(1) + 40, R(0));
    R(7) = gm_u32(R(3) + 36);
    R(0) = gm_u32(R(3) + 40);
    gm_set_u32(R(1) + 48, R(0));
    gm_set_u32(R(1) + 44, R(7));
    R(7) = gm_u32(R(3) + 44);
    R(0) = gm_u32(R(3) + 48);
    gm_set_u32(R(1) + 56, R(0));
    gm_set_u32(R(1) + 52, R(7));
    R(0) = gm_u32(R(3) + 52);
    gm_set_u32(R(1) + 60, R(0));
    R(7) = gm_u32(R(3) + 56);
    R(0) = gm_u32(R(3) + 60);
    gm_set_u32(R(1) + 68, R(0));
    gm_set_u32(R(1) + 64, R(7));
    R(0) = gm_u16(R(3) + 64);
    gm_set_u16(R(1) + 72, R(0));
    R(0) = gm_u8(R(3) + 66);
    gm_set_u8(R(1) + 74, R(0));
    R(0) = gm_u8(R(3) + 67);
    gm_set_u8(R(1) + 75, R(0));
    LFS(0, R(3) + 68);
    STFS(R(1) + 76, 0);
    R(0) = gm_u32(R(3) + 72);
    gm_set_u32(R(1) + 80, R(0));
    LFS(0, R(3) + 76);
    STFS(R(1) + 84, 0);
    LFS(0, R(3) + 80);
    STFS(R(1) + 88, 0);
    LFS(0, R(3) + 84);
    STFS(R(1) + 92, 0);
    R(0) = gm_u32(R(3) + 88);
    gm_set_u32(R(1) + 96, R(0));
    R(0) = gm_u32(R(3) + 92);
    gm_set_u32(R(1) + 100, R(0));
    R(0) = gm_u32(R(3) + 96);
    R(3) = R(1) + 8;
    gm_set_u32(R(1) + 104, R(0));
    BL(0x80231970u, hle_fn_802323E0);
    LFS(0, R(1) + 56);
    ctx->f[31].u = ctx->f[1].u;
    LFS(2, R(1) + 52);
    R(3) = R(1) + 8;
    STFS(R(31) + 44, 2);
    R(4) = 0;
    STFS(R(31) + 48, 0);
    BL(0x80231990u, hle_fn_8022C980);
    ctx->f[1].u = ctx->f[31].u;
}

/* 0x802319B0: calls fn_802E4390, fn_802323E0; a 144-byte frame */
static void utm_319b0(GM_CTX) {
    I2_FN(0x802319B0u);
    NV_R(31, R(1));
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (R(31) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(31) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (R(31) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (R(31) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (R(31) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (R(31) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (R(31) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (R(31) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    NV_R(30, gm_u32(D_8042AC58));
    R(11) = R(31) + 152;
    R(0) = R(31) + 8;
    R(12) = 0x2000000u;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    gm_set_u32(R(31) + 8, R(3));
    gm_set_u32(R(31) + 12, R(4));
    gm_set_u32(R(31) + 16, R(5));
    gm_set_u32(R(31) + 20, R(6));
    gm_set_u32(R(31) + 24, R(7));
    gm_set_u32(R(31) + 28, R(8));
    gm_set_u32(R(31) + 32, R(9));
    gm_set_u32(R(31) + 36, R(10));
    gm_set_u32(R(31) + 104, R(12));
    gm_set_u32(R(31) + 108, R(11));
    gm_set_u32(R(31) + 112, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(D_8042999C);
        R(0) = gm_u32(R(1) + 0);
        NV_R(30, (uint32_t)-(int32_t)R(3));
        NV_R(30, R(30) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(30); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(30, R(1) + 8);
    }
    R(4) = gm_u32(D_8042999C);
    R(3) = R(30);
    R(5) = R(29);
    R(6) = R(31) + 104;
    BL(0x80231A70u, fn_802E4390);
    R(6) = gm_u32(D_8042999C);
    R(5) = R(3);
    R(3) = R(28);
    R(4) = R(30);
    R(0) = R(6) - 1;
    if (CMPS(R(5), R(0)) > 0) {
        R(5) = R(0);
    }
    R(6) = 1;
    BL(0x80231A98u, hle_fn_802323E0);
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 144);
}

/* 0x80231AC0: calls fn_802E4390, fn_802323E0; a 32-byte frame */
static void utm_31ac0(GM_CTX) {
    I2_FN(0x80231AC0u);
    R(7) = R(4);
    R(6) = R(5);
    NV_R(31, R(1));
    NV_R(29, R(3));
    NV_R(30, gm_u32(D_8042AC58));
    if (CMPS(R(30), 0) == 0) {
        R(3) = gm_u32(D_8042999C);
        R(0) = gm_u32(R(1) + 0);
        NV_R(30, (uint32_t)-(int32_t)R(3));
        NV_R(30, R(30) & 0xFFFFFFF8u);
        { uint32_t ea_ = R(1) + R(30); st32(base, ea_, R(0)); R(1) = ea_; }
        NV_R(30, R(1) + 8);
    }
    R(4) = gm_u32(D_8042999C);
    R(3) = R(30);
    R(5) = R(7);
    BL(0x80231B20u, fn_802E4390);
    R(6) = gm_u32(D_8042999C);
    R(5) = R(3);
    R(3) = R(29);
    R(4) = R(30);
    R(0) = R(6) - 1;
    if (CMPS(R(5), R(0)) > 0) {
        R(5) = R(0);
    }
    R(6) = 1;
    BL(0x80231B48u, hle_fn_802323E0);
    R(1) = gm_frame_sp;
    R(10) = (uint32_t)(gm_frame_sp + 32);
}

/* 0x80231B80: calls fn_802E4390 */
static void utm_31b80(GM_CTX) {
    fn_802E4390(ctx, base);
}

/* 0x80231B90: calls fn_80231CF0, fn_8022C980; a 160-byte frame */
static void utm_31b90(GM_CTX) {
    I2_FN(0x80231B90u);
    LFS(1, F_0_E44C);
    R(6) = R(5);
    gm_set_u32(R(1) + 8, R(4));
    R(4) = R(1) + 16;
    R(5) = R(1) + 8;
    STFS(R(1) + 16, 1);
    STFS(R(1) + 20, 1);
    STFS(R(1) + 24, 1);
    STFS(R(1) + 28, 1);
    R(0) = gm_u32(R(3) + 0);
    gm_set_u32(R(1) + 32, R(0));
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(R(1) + 36, R(0));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 40, R(0));
    R(0) = gm_u32(R(3) + 12);
    gm_set_u32(R(1) + 44, R(0));
    R(0) = gm_u32(R(3) + 16);
    gm_set_u32(R(1) + 48, R(0));
    R(0) = gm_u32(R(3) + 20);
    gm_set_u32(R(1) + 52, R(0));
    R(0) = gm_u32(R(3) + 24);
    gm_set_u32(R(1) + 56, R(0));
    R(0) = gm_u32(R(3) + 28);
    gm_set_u32(R(1) + 60, R(0));
    R(0) = gm_u32(R(3) + 32);
    gm_set_u32(R(1) + 64, R(0));
    R(7) = gm_u32(R(3) + 36);
    R(0) = gm_u32(R(3) + 40);
    gm_set_u32(R(1) + 72, R(0));
    gm_set_u32(R(1) + 68, R(7));
    R(7) = gm_u32(R(3) + 44);
    R(0) = gm_u32(R(3) + 48);
    gm_set_u32(R(1) + 80, R(0));
    gm_set_u32(R(1) + 76, R(7));
    R(0) = gm_u32(R(3) + 52);
    gm_set_u32(R(1) + 84, R(0));
    R(7) = gm_u32(R(3) + 56);
    R(0) = gm_u32(R(3) + 60);
    gm_set_u32(R(1) + 92, R(0));
    gm_set_u32(R(1) + 88, R(7));
    R(0) = gm_u16(R(3) + 64);
    gm_set_u16(R(1) + 96, R(0));
    R(0) = gm_u8(R(3) + 66);
    gm_set_u8(R(1) + 98, R(0));
    R(0) = gm_u8(R(3) + 67);
    gm_set_u8(R(1) + 99, R(0));
    LFS(0, R(3) + 68);
    STFS(R(1) + 100, 0);
    R(0) = gm_u32(R(3) + 72);
    gm_set_u32(R(1) + 104, R(0));
    LFS(0, R(3) + 76);
    STFS(R(1) + 108, 0);
    LFS(0, R(3) + 80);
    STFS(R(1) + 112, 0);
    LFS(0, R(3) + 84);
    STFS(R(1) + 116, 0);
    R(0) = gm_u32(R(3) + 88);
    gm_set_u32(R(1) + 120, R(0));
    R(0) = gm_u32(R(3) + 92);
    gm_set_u32(R(1) + 124, R(0));
    R(0) = gm_u32(R(3) + 96);
    R(3) = R(1) + 32;
    gm_set_u32(R(1) + 128, R(0));
    STFS(R(1) + 76, 1);
    STFS(R(1) + 80, 1);
    BL(0x80231CB0u, hle_fn_80231CF0);
    LFS(1, R(1) + 24);
    R(3) = R(1) + 32;
    LFS(0, R(1) + 16);
    R(4) = 0;
    FS(31, F(1) - F(0));
    BL(0x80231CC8u, hle_fn_8022C980);
    ctx->f[1].u = ctx->f[31].u;
}

/* 0x802322B0: a leaf */
static void utm_322b0(GM_CTX) {
    LFS(1, R(3) + 80);
}

/* 0x802330F0: a leaf */
static void utm_330f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 92);
    R(0) = R(0) &R(4);
    R(0) = R(0) - R(5);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* ================================================================== math: arithmetic (by use: FExp / FLog from the exponent and the table at 0x8034D538) */

/* 0x80237A60: a leaf; a 32-byte frame */
static void utm_37a60(GM_CTX) {
    GM_FRAME(32);                           /* (the PowerPC code makes its frame after a few loads) */
    LFS(0, F_1_4427);
    FS(0, F(0) * F(1));
    R(3) = R(1) + 24;
    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 1, 5); }
    R(3) = R(1) + 10;
    R(0) = (uint32_t)(int16_t)gm_u16(R(1) + 24);
    gm_set_u16(R(1) + 10, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 1, 5); }
    R(3) = R(1) + 20;
    LFS(3, F_0_693147);
    LFS(0, F_23_0831);
    FS(2, F(3) * F(2));
    FS(1, F(1) - F(2));
    FS(1, F(3) + F(1));
    FS(1, F(0) * F(1));
    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 1, ea_, 1, 3); }
    R(3) = R(1) + 8;
    R(4) = gm_u16(R(1) + 20);
    gm_set_u16(R(1) + 8, R(4));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
    R(5) = GM_HA(D_8034D538);
    R(6) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    R(3) = rotl32(R(0), 23) & 0xFF800000u;
    R(5) = D_8034D538;
    FS(2, F(1) - F(0));
    R(4) = R(5) + R(6);
    LFS(0, R(5) + R(6));
    LFS(1, R(4) + 4);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(1) + 16, 0);
    R(0) = gm_u32(R(1) + 16);
    R(0) = R(3) + R(0);
    R(0) = R(0) & 0x7FFFFFFFu;
    gm_set_u32(R(1) + 12, R(0));
    LFS(1, R(1) + 12);
}

/* 0x80237B00: a leaf; a 32-byte frame */
static void utm_37b00(GM_CTX) {
    GM_FN(0x80237B00u); GM_NV_KEEP;
    STFS(R(1) + 24, 1);
    R(4) = R(1) + 10;
    STFS(R(1) + 16, 1);
    R(3) = gm_u32(R(1) + 24);
    R(0) = gm_u32(R(1) + 16);
    R(3) = rotl32(R(3), 9) & 0xFFu;
    R(0) = R(0) & 0x807FFFFFu;
    R(3) = R(3) - 127;
    gm_set_u16(R(1) + 10, R(3));
    R(0) = R(0) | 0x3F800000u;
    gm_set_u32(R(1) + 20, R(0));
    LFS(2, R(1) + 20);
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 3, ea_, 1, 5); }
    R(3) = R(1) + 12;
    LFS(1, F_1_E490);
    LFS(0, F_256);
    FS(1, F(2) - F(1));
    FS(2, F(0) * F(1));
    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 2, ea_, 1, 3); }
    R(3) = R(1) + 8;
    R(0) = gm_u16(R(1) + 12);
    gm_set_u16(R(1) + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(4) = GM_HA(D_8034D640);
    LFS(0, F_0_693147);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(4) = D_8034D640;
    FS(4, F(2) - F(1));
    R(3) = R(4) + R(0);
    LFS(1, R(4) + R(0));
    LFS(2, R(3) + 4);
    FS(0, F(0) * F(3));
    FS(2, F(4) * F(2));
    FS(1, F(1) + F(2));
    FS(1, F(1) + F(0));
}

/* ================================================================== math: geometry (by use: PLANE, AABB, the frustum, the intersection tests) */

/* 0x80238540: calls OSReport; a 16-byte frame */
static void utm_38540(GM_CTX) {
    I2_FN(0x80238540u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = STR_804299F0;
        CR_SETBIT(ctx, 6, 0);       /* (crclr 6: no float arguments for the variadic callee) */
        BL(0x80238584u, hle_OSReport);
    } else {
        R(4) = R(5);
        R(3) = STR_804299E8;
        CR_SETBIT(ctx, 6, 0);       /* (crclr 6: no float arguments for the variadic callee) */
        BL(0x80238574u, hle_OSReport);
    }
    R(3) = GM_HA(STR_8034DF50);
    LFS(1, R(30) + 0);
    LFS(2, R(30) + 4);
    R(3) = STR_8034DF50;
    LFS(3, R(30) + 8);
    CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x802385A0u, hle_OSReport);
    if (CMPS(R(31), 0) != 0) {
        R(3) = D_804299EC;
        CR_SETBIT(ctx, 6, 0);       /* (crclr 6: no float arguments for the variadic callee) */
        BL(0x802385B4u, hle_OSReport);
    }
}

/* 0x80239380: calls nw4r::math::FrSqrt; a 64-byte frame */
static void utm_39380(GM_CTX) {
    I2_FN(0x80239380u);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
    R(7) = R(1) + 8;
    LFS(0, R(4) + 12);
    { double a_ = frsp(F(4) - F(3)), b_ = frsp(ctx->ps1[4] - ctx->ps1[3]); F(2) = a_; ctx->ps1[2] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    FS(1, F(0) * F(0));
    { uint32_t ea_ = (R(7) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    { double a_ = frsp(F(4) - F(3)), b_ = frsp(ctx->ps1[4] - ctx->ps1[3]); F(2) = a_; ctx->ps1[2] = b_; }
    { uint32_t ea_ = (R(7) + 0); psq_l(ctx, base, 7, ea_, 0, 0); }
    { uint32_t ea_ = (R(7) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(3) + 16); psq_l(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(7) * F(7)), b_ = frsp(ctx->ps1[7] * ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (R(7) + 4); psq_l(ctx, base, 4, ea_, 0, 0); }
    LFS(3, R(1) + 16);
    { double a_ = frsp(F(5) * F(4)), b_ = frsp(ctx->ps1[5] * ctx->ps1[4]); F(5) = a_; ctx->ps1[5] = b_; }
    { uint32_t ea_ = (R(3) + 12); psq_l(ctx, base, 0, ea_, 1, 0); }
    { double a_ = frsp(F(3) * F(3) + F(7)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3] + ctx->ps1[7]); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (R(7) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(0) * F(2) + F(5)), b_ = frsp(ctx->ps1[0] * ctx->ps1[2] + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
    { double a_ = frsp(F(6) + ctx->ps1[7]), b_ = frsp(ctx->ps1[7]); F(6) = a_; ctx->ps1[6] = b_; }
    LFS(3, F_2);
    { double a_ = frsp(F(4) + ctx->ps1[5]), b_ = frsp(ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
    LFS(0, F_4);
    FS(1, F(6) - F(1));
    LFS(2, F_0_E4E4);
    FS(31, F(3) * F(4));
    FS(0, F(0) * F(1));
    FS(1, F(31) * F(31));
    NV_R(31, R(6));
    FS(30, F(1) - F(0));
    NV_R(30, R(5));
    cr_fcmp(ctx, 0, F(30), F(2));
    if (!CR_BIT(ctx, 1)) {
        cr_fcmp(ctx, 0, F(2), F(30));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            if (CMPS(R(5), 0) != 0) {
                LFS(0, F_M0_5);
                FS(0, F(0) * F(31));
                STFS(R(5) + 0, 0);
            }
            R(3) = 1;
        }
    } else {
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[30].u;
            BL(0x80239444u, hle_FrSqrt__Q24nw4r4mathFf);
            FS(2, F(30) * F(1));
        }
        if (CMPS(R(30), 0) != 0) {
            ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
            LFS(0, F_0_5_E4E0);
            FS(1, F(1) - F(2));
            FS(0, F(0) * F(1));
            STFS(R(30) + 0, 0);
        }
        if (CMPS(R(31), 0) != 0) {
            ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
            LFS(0, F_0_5_E4E0);
            FS(1, F(1) + F(2));
            FS(0, F(0) * F(1));
            STFS(R(31) + 0, 0);
        }
        R(3) = 2;
    }
}

/* 0x802394E0: calls nw4r::math::FrSqrt, PSVECNormalize, fn_80239380; a 112-byte frame */
static void utm_394e0(GM_CTX) {
    I2_FN(0x802394E0u);
    { uint32_t ea_ = (R(3) + 12); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
    R(7) = R(1) + 16;
    { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(2) = a_; ctx->ps1[2] = b_; }
    { uint32_t ea_ = (R(3) + 20); psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
    { uint32_t ea_ = (R(7) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(2) = a_; ctx->ps1[2] = b_; }
    LFS(1, R(1) + 16);
    LFS(0, R(1) + 20);
    FS(1, F(1) * F(1));
    FS(0, F(0) * F(0));
    LFS(31, F_0_E4E4);
    { uint32_t ea_ = (R(7) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
    FS(0, F(1) + F(0));
    LFS(2, R(1) + 24);
    FS(2, F(2) * F(2));
    FS(30, F(2) + F(0));
    NV_R(31, R(6));
    NV_R(30, R(5));
    cr_fcmp(ctx, 0, F(30), F(31));
    NV_R(29, R(4));
    NV_R(28, R(3));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        ctx->f[1].u = ctx->f[30].u;
        BL(0x8023957Cu, hle_FrSqrt__Q24nw4r4mathFf);
        FS(31, F(30) * F(1));
    }
    R(9) = gm_u32(R(28) + 0);
    R(3) = R(1) + 44;
    R(8) = gm_u32(R(28) + 4);
    R(4) = R(3);
    R(7) = gm_u32(R(28) + 8);
    R(6) = gm_u32(R(1) + 16);
    R(5) = gm_u32(R(1) + 20);
    R(0) = gm_u32(R(1) + 24);
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(8));
    gm_set_u32(R(1) + 40, R(7));
    gm_set_u32(R(1) + 44, R(6));
    gm_set_u32(R(1) + 48, R(5));
    gm_set_u32(R(1) + 52, R(0));
    BL(0x802395BCu, PSVECNormalize_801C1470);
    R(4) = R(29);
    R(3) = R(1) + 32;
    R(5) = R(1) + 12;
    R(6) = R(1) + 8;
    BL(0x802395D0u, hle_fn_80239380);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) != 0) {
            LFS(2, R(1) + 12);
            LFS(1, F_0_E4E4);
            cr_fcmp(ctx, 0, F(2), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(1) + 8);
                cr_fcmp(ctx, 0, F(0), F(1));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    cr_fcmp(ctx, 0, F(0), F(31));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(30), 0) != 0) {
                            FS(0, F(0) / F(31));
                            STFS(R(30) + 0, 0);
                        }
                        R(3) = 1;
                        return;
                    }
                }
                R(3) = 0;
            } else {
                LFS(0, R(1) + 8);
                cr_fcmp(ctx, 0, F(0), F(31));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    cr_fcmp(ctx, 0, F(2), F(31));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 0;
                    } else {
                        if (CMPS(R(30), 0) != 0) {
                            FS(0, F(2) / F(31));
                            STFS(R(30) + 0, 0);
                        }
                        R(3) = 1;
                    }
                } else {
                    LFS(0, F_1_E4F0);
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                    FS(1, F(0) / F(31));
                    if (!CR_BIT(ctx, 2)) {
                        FS(0, F(2) * F(1));
                        STFS(R(30) + 0, 0);
                    }
                    if (CMPS(R(31), 0) != 0) {
                        LFS(0, R(1) + 8);
                        FS(0, F(0) * F(1));
                        STFS(R(31) + 0, 0);
                    }
                }
            }
        } else {
            LFS(1, R(1) + 12);
            LFS(0, F_0_E4E4);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(1), F(31));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    if (CMPS(R(30), 0) == 0) {
                        return;
                    } else {
                        FS(0, F(1) / F(31));
                        STFS(R(30) + 0, 0);
                        return;
                    }
                }
            }
            R(3) = 0;
        }
    }
}

/* 0x80239780: a leaf; a 32-byte frame */
static void utm_39780(GM_CTX) {
    GM_FRAME(32);                           /* (the PowerPC code makes its frame after a few loads) */
    do {
        LFS(1, R(4) + 0);
        LFS(0, R(3) + 132);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(1, R(3) + 120);
            LFS(0, R(4) + 12);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                LFS(1, R(4) + 4);
                LFS(0, R(3) + 136);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 1)) {
                    LFS(1, R(3) + 124);
                    LFS(0, R(4) + 16);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        LFS(1, R(4) + 8);
                        LFS(0, R(3) + 140);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 1)) {
                            LFS(1, R(3) + 128);
                            LFS(0, R(4) + 20);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (!CR_BIT(ctx, 1)) {
                                R(0) = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
        R(0) = 0;
    } while (0);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 6;
        R(7) = R(3);
        R(8) = R(3) + 144;
        R(5) = R(1) + 20;
        R(6) = R(1) + 8;
        LFS(2, F_0_E4E4);
        R(3) = 1;
        ctx->ctr = R(0);
        for (;;) {
            LFS(0, R(7) + 144);
            cr_fcmp(ctx, 0, F(0), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(4) + 12);
                LFS(0, R(4) + 0);
                STFS(R(1) + 20, 1);
                STFS(R(1) + 8, 0);
            } else {
                LFS(1, R(4) + 0);
                LFS(0, R(4) + 12);
                STFS(R(1) + 20, 1);
                STFS(R(1) + 8, 0);
            }
            LFS(0, R(7) + 148);
            cr_fcmp(ctx, 0, F(0), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(4) + 16);
                LFS(0, R(4) + 4);
                STFS(R(1) + 24, 1);
                STFS(R(1) + 12, 0);
            } else {
                LFS(1, R(4) + 4);
                LFS(0, R(4) + 16);
                STFS(R(1) + 24, 1);
                STFS(R(1) + 12, 0);
            }
            LFS(0, R(7) + 152);
            cr_fcmp(ctx, 0, F(0), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(4) + 20);
                LFS(0, R(4) + 8);
                STFS(R(1) + 28, 1);
                STFS(R(1) + 16, 0);
            } else {
                LFS(1, R(4) + 8);
                LFS(0, R(4) + 20);
                STFS(R(1) + 28, 1);
                STFS(R(1) + 16, 0);
            }
            { uint32_t ea_ = (R(8) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(5) + 4); psq_l(ctx, base, 3, ea_, 0, 0); }
            { uint32_t ea_ = (R(8) + 0); psq_l(ctx, base, 4, ea_, 1, 0); }
            { double a_ = frsp(F(1) * F(3)), b_ = frsp(ctx->ps1[1] * ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 1, 0); }
            LFS(0, R(8) + 12);
            { double a_ = frsp(F(4) * F(3) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[3] + ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
            { double a_ = frsp(F(3) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
            FS(1, F(0) + F(1));
            cr_fcmp(ctx, 0, F(1), F(2));
            if (!CR_BIT(ctx, 1)) {
                { uint32_t ea_ = (R(8) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
                { uint32_t ea_ = (R(6) + 4); psq_l(ctx, base, 3, ea_, 0, 0); }
                { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 5, ea_, 1, 0); }
                { double a_ = frsp(F(1) * F(3)), b_ = frsp(ctx->ps1[1] * ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
                { double a_ = frsp(F(4) * F(5) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[5] + ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
                { double a_ = frsp(F(3) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                FS(0, F(0) + F(1));
                cr_fcmp(ctx, 0, F(0), F(2));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 2;
                }
                R(7) = R(7) + 16;
                R(8) = R(8) + 16;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    return;
                }
            } else {
                R(3) = 0;
                return;
            }
        }
    } else {
        R(3) = 0;
    }
}

/* 0x802399B0: a leaf */
static void utm_399b0(GM_CTX) {
    R(6) = gm_u8(R(3) + 2);
    R(8) = 97;
    R(0) = gm_u8(R(3) + 3);
    R(9) = R(4) &R(5);
    R(7) = gm_u8(R(3) + 1);
    R(6) = rotl32(R(6), 16) & 0xFFFF0000u;
    R(4) = rotl32(R(0), 8) & 0xFFFFFF00u;
    R(0) = gm_u8(R(3) + 4);
    R(6) = (rotl32(R(7), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    gm_set_u8(R(3) + 0, R(8));
    R(6) = R(6) |R(4);
    R(6) = R(6) |R(0);
    R(0) = R(6) & ~R(5);
    R(0) = R(9) |R(0);
    gm_set_u8(R(3) + 4, R(0));
    R(5) = rotl32(R(0), 8) & 0xFFu;
    R(4) = rotl32(R(0), 16) & 0xFFu;
    R(0) = rotl32(R(0), 24) & 0xFFu;
    gm_set_u8(R(3) + 1, R(5));
    gm_set_u8(R(3) + 2, R(4));
    gm_set_u8(R(3) + 3, R(0));
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void utm_selftest(GM_CTX);
GM_HLE_INT (fn_80229240, A(0), 4) { utm_29240(GM_PASS); }
GM_HLE_INT (fn_802292E0, A(0), 4) { utm_292e0(GM_PASS); }
GM_HLE_INT (fn_80229300, A(0), 4) { utm_29300(GM_PASS); }
GM_HLE_INT (fn_80229370, A(0), 4) { utm_29370(GM_PASS); }
GM_HLE_INT (fn_802293B0, A(0), 4) { utm_293b0(GM_PASS); }
GM_HLE_INT (fn_802294E0, A(0), 4) { utm_294e0(GM_PASS); }
GM_HLE_INT (fn_802296D0, A(0), 4) { utm_296d0(GM_PASS); }
GM_HLE_INT (fn_80229740, A(0), 4) { utm_29740(GM_PASS); }
GM_HLE_INT (fn_80229820, A(0), 4) { utm_29820(GM_PASS); }
GM_HLE_INT (fn_80229B80, A(0), 4) { utm_29b80(GM_PASS); }
GM_HLE_INT (fn_80229BF0, A(0), 4) { utm_29bf0(GM_PASS); }
GM_HLE_INT (fn_80229CC0, A(0), 4) { utm_29cc0(GM_PASS); }
GM_HLE_INT (fn_80229CD0, A(0), 4) { utm_29cd0(GM_PASS); }
GM_HLE_INT (fn_80229CE0, A(0), 4) { utm_29ce0(GM_PASS); }
GM_HLE_INT (fn_80229CF0, A(0), 4) { utm_29cf0(GM_PASS); }
GM_HLE_INT (fn_80229D00, A(0), 4) { utm_29d00(GM_PASS); }
GM_HLE_INT (fn_80229D10, A(0), 4) { utm_29d10(GM_PASS); }
GM_HLE_INT (fn_80229D20, A(0), 4) { utm_29d20(GM_PASS); }
GM_HLE_INT (fn_80229D40, A(0), 4) { utm_29d40(GM_PASS); }
GM_HLE_INT (fn_80229D50, A(0), 4) { utm_29d50(GM_PASS); }
GM_HLE_INT (fn_80229DD0, A(0), 8) { utm_29dd0(GM_PASS); }
GM_HLE_INT (fn_80229EB0, A(0), 4) { utm_29eb0(GM_PASS); }
GM_HLE_INT (fn_80229ED0, A(0), 4) { utm_29ed0(GM_PASS); }
GM_HLE_INT (fn_80229F00, A(0), 4) { utm_29f00(GM_PASS); }
GM_HLE_INT (fn_8022A120, A(0), 4) { utm_2a120(GM_PASS); }
GM_HLE_INT (fn_8022A280, A(0), 109) { utm_2a280(GM_PASS); }
GM_HLE_INT (fn_8022A380, A(0), 4) { utm_2a380(GM_PASS); }
GM_HLE_INT (fn_8022A3C0, A(0), 109) { utm_2a3c0(GM_PASS); }
GM_HLE_INT (fn_8022A450, A(0), 4) { utm_2a450(GM_PASS); }
GM_HLE_INT (fn_8022A460, A(0), 37) { utm_2a460(GM_PASS); }
GM_HLE_INT (fn_8022A4C0, A(0), 4) { utm_2a4c0(GM_PASS); }
GM_HLE_INT (fn_8022A4D0, A(0), 4) { utm_2a4d0(GM_PASS); }
GM_HLE_INT (fn_8022A4E0, A(0), 4) { utm_2a4e0(GM_PASS); }
GM_HLE_INT (fn_8022A4F0, A(0), 4) { utm_2a4f0(GM_PASS); }
GM_HLE_INT (fn_8022A500, A(0), 4) { utm_2a500(GM_PASS); }
GM_HLE_INT (fn_8022A530, A(0), 4) { utm_2a530(GM_PASS); }
GM_HLE_INT (fn_8022A540, A(0), 4) { utm_2a540(GM_PASS); }
GM_HLE_INT (fn_8022A550, A(0), 4) { utm_2a550(GM_PASS); }
GM_HLE_INT (fn_8022A560, A(0), 4) { utm_2a560(GM_PASS); }
GM_HLE_INT (fn_8022A570, A(0), 4) { utm_2a570(GM_PASS); }
GM_HLE_INT (fn_8022A590, A(0), 112, 0x8042AC38u, 4) { utm_2a590(GM_PASS); }
GM_HLE_INT (fn_8022A620, A(0), 112, 0x8042AC38u, 4) { utm_2a620(GM_PASS); }
GM_HLE_INT (fn_8022A6B0, A(0), 4) { utm_2a6b0(GM_PASS); }
GM_HLE_INT (fn_8022A750, A(0), 4) { utm_selftest(GM_PASS); utm_2a750(GM_PASS); }
GM_HLE_INT (fn_8022A830, A(0), 4) { utm_2a830(GM_PASS); }
GM_HLE_INT (fn_8022A910, A(0), 112) { utm_2a910(GM_PASS); }
GM_HLE_INT (fn_8022A970, A(0), 4) { utm_2a970(GM_PASS); }
GM_HLE_INT (fn_8022A980, A(0), 4) { utm_2a980(GM_PASS); }
GM_HLE_INT (fn_8022A990, A(0), 4) { utm_2a990(GM_PASS); }
GM_HLE_INT (fn_8022A9C0, A(0), 4) { utm_2a9c0(GM_PASS); }
GM_HLE_INT (fn_8022A9F0, A(0), 365) { utm_2a9f0(GM_PASS); }
GM_HLE_INT (fn_8022AA60, A(0), 365) { utm_2aa60(GM_PASS); }
GM_HLE_INT (fn_8022AAD0, A(0), 4) { utm_2aad0(GM_PASS); }
GM_HLE_INT (fn_8022AB50, A(0), 365) { utm_2ab50(GM_PASS); }
GM_HLE_INT (fn_8022AC40, A(0), 4) { utm_2ac40(GM_PASS); }
GM_HLE_INT (fn_8022AEA0, A(0), 5) { utm_2aea0(GM_PASS); }
GM_HLE_INT (fn_8022AEF0, A(0), 4) { utm_2aef0(GM_PASS); }
GM_HLE_INT (fn_8022AF70, A(0), 363) { utm_2af70(GM_PASS); }
GM_HLE_INT (fn_8022B020, A(0), 4) { utm_2b020(GM_PASS); }
GM_HLE_INT (fn_8022B0A0, A(0), 363) { utm_2b0a0(GM_PASS); }
GM_HLE_INT (fn_8022B150, A(0), 4) { utm_2b150(GM_PASS); }
GM_HLE_INT (fn_8022B160, A(0), 4) { utm_2b160(GM_PASS); }
GM_HLE_INT (fn_8022B170, A(0), 4) { utm_2b170(GM_PASS); }
GM_HLE_INT (fn_8022B180, A(0), 4) { utm_2b180(GM_PASS); }
GM_HLE_INT (fn_8022B190, A(0), 4) { utm_2b190(GM_PASS); }
GM_HLE_INT (fn_8022B1A0, A(0), 4) { utm_2b1a0(GM_PASS); }
GM_HLE_INT (fn_8022B1B0, A(0), 4) { utm_2b1b0(GM_PASS); }
GM_HLE_INT (fn_8022B1C0, A(0), 4) { utm_2b1c0(GM_PASS); }
GM_HLE_INT (fn_8022B1D0, A(0), 4) { utm_2b1d0(GM_PASS); }
GM_HLE_INT (fn_8022B1E0, A(0), 4) { utm_2b1e0(GM_PASS); }
GM_HLE_INT (fn_8022B1F0, A(0), 4) { utm_2b1f0(GM_PASS); }
GM_HLE_INT (fn_8022B200, A(0), 4) { utm_2b200(GM_PASS); }
GM_HLE_INT (fn_8022B210, A(0), 4) { utm_2b210(GM_PASS); }
GM_HLE_INT (fn_8022B230, A(0), 4) { utm_2b230(GM_PASS); }
GM_HLE_INT (fn_8022B290, A(0), 4) { utm_2b290(GM_PASS); }
GM_HLE_INT (fn_8022B520, A(0), 4) { utm_2b520(GM_PASS); }
GM_HLE_INT (fn_8022B560, A(0), 4) { utm_2b560(GM_PASS); }
GM_HLE_INT (fn_8022B6D0, A(0), 4) { utm_2b6d0(GM_PASS); }
GM_HLE_INT (fn_8022B6E0, A(0), 4) { utm_2b6e0(GM_PASS); }
GM_HLE_INT (fn_8022B740, A(0), 4) { utm_2b740(GM_PASS); }
GM_HLE_INT (fn_8022B750, A(0), 4) { utm_2b750(GM_PASS); }
GM_HLE_INT (fn_8022B760, A(0), 4) { utm_2b760(GM_PASS); }
GM_HLE_INT (fn_8022B770, A(0), 4) { utm_2b770(GM_PASS); }
GM_HLE_INT (fn_8022B780, A(0), 4) { utm_2b780(GM_PASS); }
GM_HLE_INT (fn_8022B790, A(0), 4) { utm_2b790(GM_PASS); }
GM_HLE_INT (fn_8022B7A0, A(0), 4) { utm_2b7a0(GM_PASS); }
GM_HLE_INT (fn_8022B7B0, A(0), 4) { utm_2b7b0(GM_PASS); }
GM_HLE_INT (fn_8022B7C0, A(0), 4) { utm_2b7c0(GM_PASS); }
GM_HLE_INT (fn_8022B7D0, A(0), 4) { utm_2b7d0(GM_PASS); }
GM_HLE_INT (fn_8022B7F0, A(0), 23) { utm_2b7f0(GM_PASS); }
GM_HLE_INT (fn_8022B810, A(0), 26) { utm_2b810(GM_PASS); }
GM_HLE_INT (fn_8022B8A0, A(0), 4) { utm_2b8a0(GM_PASS); }
GM_HLE_INT (fn_8022B8B0, A(0), 4) { utm_2b8b0(GM_PASS); }
GM_HLE_INT (fn_8022B940, A(0), 4) { utm_2b940(GM_PASS); }
GM_HLE_INT (fn_8022B990, A(0), 4) { utm_2b990(GM_PASS); }
GM_HLE_INT (fn_8022BA90, A(0), 4) { utm_2ba90(GM_PASS); }
GM_HLE_INT (fn_8022BB50, A(0), 4) { utm_2bb50(GM_PASS); }
GM_HLE_INT (fn_8022BBE0, A(0), 4) { utm_2bbe0(GM_PASS); }
GM_HLE_INT (fn_8022BCA0, A(0), 4) { utm_2bca0(GM_PASS); }
GM_HLE_INT (fn_8022BCB0, A(0), 4) { utm_2bcb0(GM_PASS); }
GM_HLE_INT (fn_8022BCC0, A(0), 4) { utm_2bcc0(GM_PASS); }
GM_HLE_INT (fn_8022BCD0, A(0), 4) { utm_2bcd0(GM_PASS); }
GM_HLE_INT (fn_8022BD00, A(0), 4) { utm_2bd00(GM_PASS); }
GM_HLE_INT (fn_8022BD20, A(0), 4) { utm_2bd20(GM_PASS); }
GM_HLE_INT (fn_8022BD40, A(0), 28) { utm_2bd40(GM_PASS); }
GM_HLE_INT (fn_8022BE00, A(0), 4) { utm_2be00(GM_PASS); }
GM_HLE_INT (fn_8022C050, A(0), 28) { utm_2c050(GM_PASS); }
GM_HLE_INT (fn_8022C340, A(0), 4) { utm_2c340(GM_PASS); }
GM_HLE_INT (fn_8022D440, A(0), 4) { utm_2d440(GM_PASS); }
GM_HLE_INT (fn_8022D5C0, A(0), 64) { utm_2d5c0(GM_PASS); }
GM_HLE_INT (fn_8022DDE0, A(0), 100) { utm_2dde0(GM_PASS); }
GM_HLE_INT (fn_8022DE40, A(0), 4) { utm_2de40(GM_PASS); }
GM_HLE_INT (fn_8022DEA0, A(0), 88) { utm_2dea0(GM_PASS); }
GM_HLE_INT (fn_8022DF30, A(0), 4) { utm_2df30(GM_PASS); }
GM_HLE_INT (fn_8022DFB0, A(0), 4) { utm_2dfb0(GM_PASS); }
GM_HLE_INT (fn_8022E1C0, A(0), 4) { utm_2e1c0(GM_PASS); }
GM_HLE_INT (fn_8022E3D0, A(0), 4) { utm_2e3d0(GM_PASS); }
GM_HLE_INT (fn_8022E5B0, A(0), 4) { utm_2e5b0(GM_PASS); }
GM_HLE_INT (fn_8022E730, A(0), 4) { utm_2e730(GM_PASS); }
GM_HLE_INT (fn_8022E880, A(0), 4) { utm_2e880(GM_PASS); }
GM_HLE_INT (fn_8022E9D0, A(0), 4) { utm_2e9d0(GM_PASS); }
GM_HLE_INT (fn_8022EAF0, A(0), 52) { utm_2eaf0(GM_PASS); }
GM_HLE_INT (fn_8022ED10, A(0), 52) { utm_2ed10(GM_PASS); }
GM_HLE_INT (fn_8022EED0, A(0), 52) { utm_2eed0(GM_PASS); }
GM_HLE_INT (fn_8022F010, A(0), 4) { utm_2f010(GM_PASS); }
GM_HLE_INT (fn_8022F120, A(0), 4) { utm_2f120(GM_PASS); }
GM_HLE_INT (fn_8022F1D0, A(0), 4) { utm_2f1d0(GM_PASS); }
GM_HLE_INT (fn_8022F1E0, A(0), 4) { utm_2f1e0(GM_PASS); }
GM_HLE_INT (fn_8022F1F0, A(0), 4) { utm_2f1f0(GM_PASS); }
GM_HLE_INT (fn_8022F350, A(0), 4) { utm_2f350(GM_PASS); }
GM_HLE_INT (fn_8022F950, A(0), 4) { utm_2f950(GM_PASS); }
GM_HLE_INT (fn_8022F960, A(0), 52) { utm_2f960(GM_PASS); }
GM_HLE_INT (fn_8022FA70, A(0), 4) { utm_2fa70(GM_PASS); }
GM_HLE_INT (fn_80230280, A(0), 4) { utm_30280(GM_PASS); }
GM_HLE_INT (fn_80230760, A(0), 4) { utm_30760(GM_PASS); }
GM_HLE_INT (__ct__Q34nw4r2ut17TextWriterBase_w_Fv, A(0), 100) { utm_nw4r_ut_TextWriterBase_w____ct(GM_PASS); }
GM_HLE_INT (__dt__Q34nw4r2ut17TextWriterBase_w_Fv, A(0), 4) { utm_nw4r_ut_TextWriterBase_w____dt(GM_PASS); }
GM_HLE_INT (fn_80230840, A(0), 88) { utm_30840(GM_PASS); }
GM_HLE_INT (fn_80230950, A(0), 4) { utm_30950(GM_PASS); }
GM_HLE_INT (fn_80230B60, A(0), 4) { utm_30b60(GM_PASS); }
GM_HLE_INT (fn_80230D70, A(0), 4) { utm_30d70(GM_PASS); }
GM_HLE_INT (fn_80230F50, A(0), 4) { utm_30f50(GM_PASS); }
GM_HLE_INT (fn_80231220, A(0), 4) { utm_31220(GM_PASS); }
GM_HLE_INT (fn_80231370, A(0), 4) { utm_31370(GM_PASS); }
GM_HLE_INT (fn_80231490, A(0), 52) { utm_31490(GM_PASS); }
GM_HLE_INT (fn_802316B0, A(0), 52) { utm_316b0(GM_PASS); }
GM_HLE_INT (fn_80231870, A(0), 52) { utm_31870(GM_PASS); }
GM_HLE_INT (fn_802319B0, A(0), 4) { utm_319b0(GM_PASS); }
GM_HLE_INT (fn_80231AC0, A(0), 4) { utm_31ac0(GM_PASS); }
GM_HLE_INT (fn_80231B80, A(0), 4) { utm_31b80(GM_PASS); }
GM_HLE_INT (fn_80231B90, A(0), 4) { utm_31b90(GM_PASS); }
GM_HLE_INT (fn_802322B0, A(0), 4) { utm_322b0(GM_PASS); }
GM_HLE_INT (fn_802330F0, A(0), 4) { utm_330f0(GM_PASS); }
GM_HLE_INT (fn_80237A60, A(0), 4) { utm_37a60(GM_PASS); }
GM_HLE_INT (fn_80237B00, A(0), 4) { utm_37b00(GM_PASS); }
GM_HLE_INT (fn_80238540, A(0), 4) { utm_38540(GM_PASS); }
GM_HLE_INT (fn_80239380, A(0), 4) { utm_39380(GM_PASS); }
GM_HLE_INT (fn_802394E0, A(0), 4) { utm_394e0(GM_PASS); }
GM_HLE_INT (fn_80239780, A(0), 4) { utm_39780(GM_PASS); }
GM_HLE_INT (fn_802399B0, A(0), 5) { utm_399b0(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=utmath)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses stored, no
   float arguments) over a scratch object whose words are small numbers or pointers into the scratch
   (the low 128 KB, where a small number used as a pointer lands, compared and put back too); run once,
   from fn_8022A750. */
#define UTM_SCRATCH          0x80380000u
#define UTM_SCRATCH_LEN      0x2000
#define UTM_S_PTR            (UTM_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define UTM_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define UTM_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define UTM_LOWMEM_LEN       0x20000
static const gm_test_t utm_tests[] = {
    GM_TEST(fn_80229240, 0, ""), GM_TEST(fn_802292E0, 0, ""), GM_TEST(fn_80229CC0, 0, "!"),
    GM_TEST(fn_80229CD0, 0, "!"), GM_TEST(fn_80229CE0, 0, "!"), GM_TEST(fn_80229CF0, 0, "!"),
    GM_TEST(fn_80229D00, 0, "!"), GM_TEST(fn_80229D10, 0, "!"), GM_TEST(fn_80229D20, 0, "!"),
    GM_TEST(fn_80229D40, 0, "!"), GM_TEST(fn_80229D50, 0, "!"), GM_TEST(fn_80229DD0, 0, "i"),
    GM_TEST(fn_80229EB0, 0, "!"), GM_TEST(fn_8022A4C0, 0, "!"), GM_TEST(fn_8022A4D0, 0, "!"),
    GM_TEST(fn_8022A4E0, 0, "!"), GM_TEST(fn_8022A4F0, 0, "!"), GM_TEST(fn_8022A500, 0, "!"),
    GM_TEST(fn_8022A530, 0, "!"), GM_TEST(fn_8022A540, 0, ""), GM_TEST(fn_8022A550, 0, ""),
    GM_TEST(fn_8022A560, 0, ""), GM_TEST(fn_8022A570, 0, "!"), GM_TEST(fn_8022A970, 0, "!"),
    GM_TEST(fn_8022A980, 0, "!"), GM_TEST(fn_8022A990, 0, "!"), GM_TEST(fn_8022B160, 0, "!"),
    GM_TEST(fn_8022B170, 0, "!"), GM_TEST(fn_8022B180, 0, "!"), GM_TEST(fn_8022B190, 0, "!"),
    GM_TEST(fn_8022B1A0, 0, ""), GM_TEST(fn_8022B1B0, 0, ""), GM_TEST(fn_8022B1C0, 0, "!"),
    GM_TEST(fn_8022B1D0, 0, "!"), GM_TEST(fn_8022B1E0, 0, ""), GM_TEST(fn_8022B1F0, 0, ""),
    GM_TEST(fn_8022B200, 0, ""), GM_TEST(fn_8022B210, 0, "!"), GM_TEST(fn_8022B6D0, 0, ""),
    GM_TEST(fn_8022B740, 0, ""), GM_TEST(fn_8022B750, 0, ""), GM_TEST(fn_8022B760, 0, ""),
    GM_TEST(fn_8022B770, 0, ""), GM_TEST(fn_8022B780, 0, ""), GM_TEST(fn_8022B790, 0, ""),
    GM_TEST(fn_8022B7A0, 0, "!"), GM_TEST(fn_8022B7B0, 0, "!"), GM_TEST(fn_8022B7C0, 0, ""),
    GM_TEST(fn_8022B7D0, 0, ""), GM_TEST(fn_8022B7F0, 0, "!ii"), GM_TEST(fn_8022B8A0, 0, "i"),
    GM_TEST(fn_8022BB50, 0, "!"), GM_TEST(fn_8022BCA0, 0, ""), GM_TEST(fn_8022BCB0, 0, ""),
    GM_TEST(fn_8022BCC0, 0, ""), GM_TEST(fn_8022BCD0, 0, "!"), GM_TEST(fn_8022BD00, 0, ""),
    GM_TEST(fn_8022BD20, 0, "i"), GM_TEST(fn_8022BE00, 0, "i"), GM_TEST(fn_8022D5C0, 0, "!iii"),
    GM_TEST(fn_8022F950, 0, ""), GM_TEST(fn_80230760, 0, "ii"), GM_TEST(fn_802322B0, 0, ""),
    GM_TEST(fn_802330F0, 0, "ii"), GM_TEST(fn_802399B0, 0, "ii"),
};
static void utm_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < UTM_SCRATCH_LEN; a += 4)
        gm_set_u32(UTM_SCRATCH + a, gm_rand() % 2 ? UTM_SCRATCH + (gm_rand() % UTM_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t utm_arg(char k) {
    if (k == 'P') return UTM_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void utm_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("utmath")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { UTM_S_PTR, UTM_SCRATCH_LEN - 0x1000, UTM_SCRATCH, 0x1000, UTM_LOWMEM, UTM_LOWMEM_LEN };
    const gm_selftest_t t = { "utmath", utm_tests, (int)(sizeof utm_tests / sizeof *utm_tests), 300, r, 3, utm_randomize, utm_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
