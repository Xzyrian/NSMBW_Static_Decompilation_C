/* gm_nw4r_g3d_core.c - nw4r g3d, the 3D library (models and animation) in the main program
 * (0x80239930-0x80260950): what was not native yet of the resources (ResFile / ResMdl / ResNode /
 * ResMat / ResShp / ResTex / ResPltt / ResVtx and the animation resources: their lookups, binds and
 * the BP / XF / CP display-list writers), the animation objects (AnmObj and its Chr / Vis / MatClr /
 * TexPat / TexSrt / Shp kinds: Res, Blend, Override), the calculators (world, view, material, the
 * envelope and texture matrices), the drawing of materials and shapes, the GPU state cache
 * (G3DState), the camera, the fog and the lights (LightObj / LightSetting / LightSet), the scene
 * objects (ScnObj, ScnLeaf, ScnGroup, ScnRoot, ScnMdlSimple, ScnMdl, ScnMdlExpand, ScnProc) and
 * G3dInit's unit (track B, gm.h, docs/DECOMP.md; STOCK.md stage 7; HANDOFF_lib-g3d.md). The other
 * functions of the range stay where they are: the older natives (gm_nw4r_g3d.c and the port's
 * hooks, rt_aspect.c ...).
 *
 * Names: the symbol map's (config/symbols.txt) where it has them, the rest by address
 * (g3d_<5 hex>), each with what it calls. The section headers are the class of the last named
 * function at or before each block (nw4r's objects are linked file by file; NSMBW-Decomp has no
 * g3d source or slices), so an unnamed function's class is by address, not proven. Data
 * addresses are #defines named from the symbol map, the vtables by their functions' class, the
 * strings by their text, the rest D_<address> with their section; float constants from the DOL
 * as F_<value> (D_ for doubles). Field offsets stay numbers.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos: if / else, switch for the jump tables, for (;;) loops with GM_LOOP() on
 * every edge the PowerPC code branches back on, do { } while (0) blocks for merge points, a skip
 * flag where a jump leaves two constructs at once); one function (0x80249DD0, its frame made
 * after its first loads) by hand. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */

/* ---- addresses: functions, vtables, strings, data */
#define D_2AAAAAAB                           0x2AAAAAABu /* (by use) */
#define D_66666667                           0x66666667u /* (by use) */
#define FN_80259FC0                          0x80259FC0u /* fn_80259FC0 (a function) */
#define FN_8025A050                          0x8025A050u /* fn_8025A050 (a function) */
#define FN_80260800                          0x80260800u /* fn_80260800 (a function) */
#define D_802F8530                           0x802F8530u /* (.rodata) */
#define D_802F8540                           0x802F8540u /* (.rodata) */
#define D_802F8558                           0x802F8558u /* (.rodata) */
#define D_802F8570                           0x802F8570u /* (.rodata) */
#define NW4R_G3D_ANM_OBJ_MAT_CLR_OVERRIDE_TYPE_NAME 0x802F8588u /* nw4r::g3d::AnmObjMatClrOverride::TYPE_NAME */
#define NW4R_G3D_ANM_OBJ_MAT_CLR_RES_TYPE_NAME 0x802F85A8u /* nw4r::g3d::AnmObjMatClrRes::TYPE_NAME */
#define D_802F85C0                           0x802F85C0u /* (.rodata) */
#define D_802F85D8                           0x802F85D8u /* (.rodata) */
#define NW4R_G3D_ANM_OBJ_TEX_PAT_OVERRIDE_TYPE_NAME 0x802F85F0u /* nw4r::g3d::AnmObjTexPatOverride::TYPE_NAME */
#define NW4R_G3D_ANM_OBJ_TEX_PAT_RES_TYPE_NAME 0x802F8610u /* nw4r::g3d::AnmObjTexPatRes::TYPE_NAME */
#define D_802F8628                           0x802F8628u /* (.rodata) */
#define D_802F8640                           0x802F8640u /* (.rodata) */
#define NW4R_G3D_ANM_OBJ_TEX_SRT_OVERRIDE_TYPE_NAME 0x802F8658u /* nw4r::g3d::AnmObjTexSrtOverride::TYPE_NAME */
#define NW4R_G3D_ANM_OBJ_TEX_SRT_RES_TYPE_NAME 0x802F8678u /* nw4r::g3d::AnmObjTexSrtRes::TYPE_NAME */
#define D_802F8690                           0x802F8690u /* (.rodata) */
#define NW4R_G3D_ANM_OBJ_CHR_NODE_TYPE_NAME  0x802F86A0u /* nw4r::g3d::AnmObjChrNode::TYPE_NAME */
#define NW4R_G3D_ANM_OBJ_CHR_BLEND_TYPE_NAME 0x802F86B4u /* nw4r::g3d::AnmObjChrBlend::TYPE_NAME */
#define NW4R_G3D_ANM_OBJ_CHR_RES_TYPE_NAME   0x802F86C8u /* nw4r::g3d::AnmObjChrRes::TYPE_NAME */
#define D_802F86F0                           0x802F86F0u /* (.rodata) */
#define D_802F8700                           0x802F8700u /* (.rodata) */
#define D_802F8ED0                           0x802F8ED0u /* (.rodata) */
#define D_802F8F28                           0x802F8F28u /* (.rodata) */
#define D_802F8F44                           0x802F8F44u /* (.rodata) */
#define D_802F8F60                           0x802F8F60u /* (.rodata) */
#define D_802F8F7C                           0x802F8F7Cu /* (.rodata) */
#define D_802F8F98                           0x802F8F98u /* (.rodata) */
#define D_802F8FA8                           0x802F8FA8u /* (.rodata) */
#define D_802F8FB8                           0x802F8FB8u /* (.rodata) */
#define D_802F8FC8                           0x802F8FC8u /* (.rodata) */
#define NW4R_G3D_SCN_MDL_SIMPLE_TYPE_NAME    0x802F8FD8u /* nw4r::g3d::ScnMdlSimple::TYPE_NAME */
#define NW4R_G3D_SCN_MDL_TYPE_NAME           0x802F8FF0u /* nw4r::g3d::ScnMdl::TYPE_NAME */
#define NW4R_G3D_SCN_PROC_TYPE_NAME          0x802F9018u /* nw4r::g3d::ScnProc::TYPE_NAME */
#define D_8034DF80                           0x8034DF80u /* (.data) */
#define D_8034E0C0                           0x8034E0C0u /* (.data) */
#define VT_8034E2B8                          0x8034E2B8u /* a vtable (its functions unnamed) */
#define VT_8034E3D8                          0x8034E3D8u /* a vtable (its functions unnamed) */
#define VT_8034E4F8                          0x8034E4F8u /* a vtable (its functions unnamed) */
#define VT_8034E638                          0x8034E638u /* a vtable (its functions unnamed) */
#define VT_8034E780                          0x8034E780u /* a vtable (its functions unnamed) */
#define VT_8034E7F4                          0x8034E7F4u /* a vtable (its functions unnamed) */
#define VT_8034E858                          0x8034E858u /* a vtable (its functions unnamed) */
#define D_803DEE00                           0x803DEE00u /* (.bss) */
#define D_803DEF40                           0x803DEF40u /* (.bss) */
#define D_803DF170                           0x803DF170u /* (.bss) */
#define D_803DFF88                           0x803DFF88u /* (.bss) */
#define D_803E29B4                           0x803E29B4u /* (.bss) */
#define D_803E44C0                           0x803E44C0u /* (.bss) */
#define D_80429A14                           0x80429A14u /* (.sdata) */
#define D_80429A24                           0x80429A24u /* (.sdata) */
#define D_8042ACA4                           0x8042ACA4u /* (.sbss) */
#define D_8042ACB0                           0x8042ACB0u /* (.sbss) */
#define D_8042ACC0                           0x8042ACC0u /* (.sbss) */
#define D_8042E5E8                           0x8042E5E8u /* (.sdata2) */
#define D_8042E660                           0x8042E660u /* (.sdata2) */
#define D_8042E680                           0x8042E680u /* (.sdata2) */
#define D_8042E6D0                           0x8042E6D0u /* (.sdata2) */
#define D_CC008000                           0xCC008000u /* (by use) */
#define D_FE00C000                           0xFE00C000u /* (by use) */
#define D_FE07FC3F                           0xFE07FC3Fu /* (by use) */

/* ---- float constants (.sdata2) */
#define F_1_9A08                             0x80429A08u /* 1.0 */
#define F_0_E510                             0x8042E510u /* 0.0 */
#define F_1_E514                             0x8042E514u /* 1.0 */
#define F_2                                  0x8042E528u /* 2.0 */
#define F_0_5_E52C                           0x8042E52Cu /* 0.5 */
#define F_0_000976562                        0x8042E530u /* 0.0009765625 */
#define F_1024                               0x8042E540u /* 1024.0 */
#define F_1_E548                             0x8042E548u /* 1.0 */
#define F_0_711111_E54C                      0x8042E54Cu /* 0.7111111283302307 */
#define F_0_E550                             0x8042E550u /* 0.0 */
#define F_0_E598                             0x8042E598u /* 0.0 */
#define F_1_E59C                             0x8042E59Cu /* 1.0 */
#define F_0_E5F0                             0x8042E5F0u /* 0.0 */
#define F_0_E600                             0x8042E600u /* 0.0 */
#define F_1_E604                             0x8042E604u /* 1.0 */
#define F_0_E610                             0x8042E610u /* 0.0 */
#define F_1_E614                             0x8042E614u /* 1.0 */
#define F_0_E620                             0x8042E620u /* 0.0 */
#define F_1_E624                             0x8042E624u /* 1.0 */
#define F_0_E640                             0x8042E640u /* 0.0 */
#define F_1_E644                             0x8042E644u /* 1.0 */
#define F_0_E684                             0x8042E684u /* 0.0 */
#define F_M1                                 0x8042E688u /* -1.0 */
#define F_1EM06                              0x8042E68Cu /* 9.999999974752427e-07 */
#define F_1_E690                             0x8042E690u /* 1.0 */
#define F_0_5_E694                           0x8042E694u /* 0.5 */
#define F_0_E6C8                             0x8042E6C8u /* 0.0 */
#define F_1EM18                              0x8042E6CCu /* 1.000000045813705e-18 */
#define F_0_711111_E728                      0x8042E728u /* 0.7111111283302307 */
#define F_0_E72C                             0x8042E72Cu /* 0.0 */
#define F_1_E730                             0x8042E730u /* 1.0 */
#define F_1_E73C                             0x8042E73Cu /* 1.0 */
#define F_0_711111_E740                      0x8042E740u /* 0.7111111283302307 */
#define F_0_5_E744                           0x8042E744u /* 0.5 */
#define F_M0_5_E748                          0x8042E748u /* -0.5 */
#define F_0_E750                             0x8042E750u /* 0.0 */
#define F_1_E754                             0x8042E754u /* 1.0 */
#define F_0_711111_E758                      0x8042E758u /* 0.7111111283302307 */
#define F_0_E760                             0x8042E760u /* 0.0 */
#define F_0_5_E764                           0x8042E764u /* 0.5 */
#define F_1_E768                             0x8042E768u /* 1.0 */
#define F_0_711111_E76C                      0x8042E76Cu /* 0.7111111283302307 */
#define F_M0_5_E770                          0x8042E770u /* -0.5 */
#define F_0_E7A0                             0x8042E7A0u /* 0.0 */
#define F_1_E7A4                             0x8042E7A4u /* 1.0 */
#define F_0_5_E7A8                           0x8042E7A8u /* 0.5 */
#define F_0_E7D0                             0x8042E7D0u /* 0.0 */

/* ---- double constants (.sdata2) */
#define D_0_6                                0x8042E518u /* 0.6000000238418579 */
#define D_I2F_UNSIGNED                       0x8042E520u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED                         0x8042E538u /* the int -> double magic (0x4330000080000000) */

/* ================================================================== nw4r::g3d (the resources' common helpers: ResName, the display-list writers) */

/* 0x802399B0: a leaf */
static void g3d_399b0(GM_CTX) {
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

/* ================================================================== nw4r::g3d::ResFile */

/* 0x80239EA0: calls fn_80239CC0; a 32-byte frame */
static void g3d_39ea0(GM_CTX) {
    I2_FN(0x80239EA0u);
    R(5) = gm_u32(R(3) + 0);
    R(3) = GM_HA(D_8034DF80);
    R(3) = D_8034DF80;
    R(0) = R(5) + 24;
    NV_R(31, R(4));
    R(4) = R(1) + 16;
    gm_set_u32(R(1) + 16, R(3));
    R(3) = R(1) + 20;
    gm_set_u32(R(1) + 20, R(0));
    BL(0x80239ED8u, hle_fn_80239CC0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(31) + 0);
        R(4) = R(1) + 8;
        gm_set_u32(R(1) + 12, R(3));
        R(3) = R(1) + 12;
        gm_set_u32(R(1) + 8, R(0));
        BL(0x80239EF8u, hle_fn_80239CC0);
    }
}

/* ================================================================== nw4r::g3d::ResMdl */

/* 0x8023B700: a leaf */
static void g3d_3b700(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
    } else {
        R(0) = R(3) + R(0);
    }
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(4) + 1;
        R(3) = rotl32(R(3), 4) & 0xFFFFFFF0u;
        R(3) = R(0) + R(3);
        R(3) = gm_u32(R(3) + 20);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(0) + R(3);
        }
    }
}

/* 0x8023B900: calls fn_80239C40; a 16-byte frame */
static void g3d_3b900(GM_CTX) {
    I2_FN(0x8023B900u);
    R(3) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(3) + 56);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
    } else {
        R(0) = R(3) + R(0);
    }
    gm_set_u32(R(1) + 8, R(0));
    R(3) = R(1) + 8;
    BL(0x8023B934u, hle_fn_80239C40);
}

/* 0x8023C220: calls fn_8023B700; a 16-byte frame */
static void g3d_3c220(GM_CTX) {
    I2_FN(0x8023C220u);
    R(4) = gm_u32(R(3) + 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 98);
    if (CMPS(R(0), -1) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(4) + 4);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 0;
        } else {
            R(0) = R(4) + R(0);
        }
        gm_set_u32(R(1) + 8, R(0));
        R(3) = R(1) + 8;
        R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 98);
        BL(0x8023C264u, hle_fn_8023B700);
    }
}

/* 0x8023C830: calls fn_8023C760, fn_802399B0; a 48-byte frame */
static void g3d_3c830(GM_CTX) {
    I2_FN(0x8023C830u);
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    NV_R(28, R(3));
    NV_R(27, R(4));
    R(5) = R(1) + 12;
    R(6) = R(1) + 8;
    R(7) = 0;
    BL(0x8023C868u, hle_fn_8023C760);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(1) + 12);
        if (CMPS(R(3), 255) != 0) {
            R(0) = gm_u32(R(1) + 8);
            if (CMPS(R(0), 255) != 0) {
                R(0) = gm_u32(R(28) + 0);
                R(4) = 255;
                R(3) = R(0) + R(3);
                gm_set_u8(R(3) + 16, R(4));
            }
        }
    }
    if (CMPS(R(29), 255) != 0) {
        R(0) = gm_u32(R(28) + 0);
        R(3) = R(0) + R(29);
        gm_set_u8(R(3) + 16, R(30));
    }
    R(3) = rotl32(R(27), 1) & 0x1u;
    R(0) = R(27) & 0x1u;
    R(4) = R(3) + R(27);
    R(6) = gm_u32(R(28) + 0);
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(8) = (uint32_t)(v_ >> 1); }
    R(3) = GM_HA(D_8034E0C0);
    R(5) = (int32_t)R(8) * 48;
    R(4) = (uint32_t)-(int32_t)R(0);
    R(0) = R(31) & 0xFu;
    R(3) = D_8034E0C0;
    R(0) = gm_u8(R(3) + R(0));
    R(5) = R(6) + R(5);
    R(6) = rotl32(R(29), 3) & 0x38u;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 255);
    R(9) = R(4) & 0xCu;
    R(3) = 1023;
    { uint32_t s_ = R(9) & 63; R(4) = s_ > 31 ? 0 : R(3) << s_; }
    R(7) = rotl32(R(0), 7) & 0xFFFFFF80u;
    R(3) = R(5) + 138;
    R(6) = (rotl32(R(30), 0) & 0x7u) | (R(6) & ~0x7u);
    R(5) = R(4) | 0xFF000000u;
    R(4) = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(30) & 0x100u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = 1;
        }
    }
    R(4) = rotl32(R(4), 6) & 0xFFFFFFC0u;
    R(0) = R(8) + 40;
    R(4) = R(6) |R(4);
    R(4) = R(7) |R(4);
    R(0) = rotl32(R(0), 24) & 0xFF000000u;
    { uint32_t s_ = R(9) & 63; R(4) = s_ > 31 ? 0 : R(4) << s_; }
    R(4) = R(4) |R(0);
    BL(0x8023C934u, hle_fn_802399B0);
    R(11) = R(1) + 48;
}

/* 0x8023CA40: a leaf */
static void g3d_3ca40(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(3) + R(0);
    }
}

/* 0x8023CA60: calls DCStoreRange, DCStoreRangeNoSync */
static void g3d_3ca60(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(3) = gm_u32(R(3) + 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 32;
        hle_DCStoreRangeNoSync(ctx, base);
    } else {
        R(4) = 32;
        hle_DCStoreRange(ctx, base);
    }
}

/* ================================================================== nw4r::g3d::ResMatTevColor */

/* 0x8023CB60: calls fn_8024A530; a 16-byte frame */
static void g3d_3cb60(GM_CTX) {
    I2_FN(0x8023CB60u);
    R(5) = 32;
    NV_R(31, R(4));
    R(4) = gm_u32(R(3) + 0);
    R(3) = R(31);
    BL(0x8023CB84u, hle_fn_8024A530);
    R(3) = R(31);
}

/* 0x8023CC20: calls fn_8024A530; a 16-byte frame */
static void g3d_3cc20(GM_CTX) {
    I2_FN(0x8023CC20u);
    R(5) = 160;
    NV_R(31, R(4));
    R(4) = gm_u32(R(3) + 0);
    R(3) = R(31);
    BL(0x8023CC44u, hle_fn_8024A530);
    R(3) = R(31);
}

/* 0x8023CD90: a leaf */
static void g3d_3cd90(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    if (CMPS(R(3), 0) != 0) {
        if (CMPU(R(4), 0x7u) <= 0) {
            R(0) = (int32_t)R(4) * 12;
            R(3) = R(3) + R(0);
            R(3) = R(3) + 4;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8023CDC0: a leaf */
static void g3d_3cdc0(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    if (CMPS(R(3), 0) != 0) {
        if (CMPU(R(4), 0x7u) <= 0) {
            R(0) = (int32_t)R(4) * 12;
            R(3) = R(3) + R(0);
            R(3) = R(3) + 4;
            return;
        }
    }
    R(3) = 0;
}

/* ================================================================== nw4r::g3d::ResMatMisc */

/* 0x8023D170: a leaf */
static void g3d_3d170(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u8(R(3) + 2, R(4));
    }
}

/* 0x8023D240: calls fn_802E861C; a 32-byte frame */
static void g3d_3d240(GM_CTX) {
    I2_FN(0x8023D240u);
    R(3) = gm_u32(R(3) + 0);
    R(0) = 0x43300000u;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(1) + 8, R(0));
    gm_set_u32(R(1) + 16, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, F_0_E510);
    } else {
        R(0) = gm_u32(R(3) + 8);
        R(3) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) == 0) {
            gm_set_u32(R(1) + 20, R(3));
            R(0) = R(4) + 1;
            { uint32_t ea_ = D_I2F_UNSIGNED; ctx->f[2].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 12, R(0));
            { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
            FS(0, F(0) - F(2));
            FS(1, F(1) - F(2));
            FS(1, F(1) / F(0));
        } else {
            if (CMPS(R(0), 1) == 0) {
                gm_set_u32(R(1) + 20, R(3));
                R(0) = R(4) + 1;
                { uint32_t ea_ = D_I2F_UNSIGNED; ctx->f[3].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 12, R(0));
                { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                FS(0, F(0) - F(3));
                { uint32_t ea_ = D_0_6; ctx->f[2].u = ld64(base, ea_); }
                FS(1, F(1) - F(3));
                FS(1, F(1) / F(0));
                BL(0x8023D2D4u, fn_802E861C);
                F(1) = frsp(F(1));
            } else {
                LFS(1, F_0_E510);
            }
        }
    }
}

/* ================================================================== nw4r::g3d::ResMatTevColor */

/* 0x8023D5F0: a leaf; a 32-byte frame */
static void g3d_3d5f0(GM_CTX) {
    GM_FN(0x8023D5F0u); GM_NV_KEEP;
    R(0) = 0x43300000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(3) = gm_u32(R(3) + 0);
    gm_set_u32(R(1) + 8, R(0));
    gm_set_u32(R(1) + 16, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = R(3) + 10;
    } else {
        if (CMPS(R(4), 2) == 0) {
            R(11) = R(3) + 32;
        } else {
            if (CMPS(R(4), 3) == 0) {
                R(11) = R(3) + 47;
            } else {
                R(3) = 0;
                return;
            }
        }
    }
    R(0) = gm_u8(R(11) + 0);
    if (CMPS(R(0), 0) != 0) {
        do {
            R(0) = gm_u8(R(11) + 2);
            R(4) = gm_u8(R(11) + 3);
            R(3) = gm_u8(R(11) + 7);
            R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
            R(8) = gm_u8(R(11) + 1);
            R(10) = rotl32(R(4), 8) & 0xFFFFFF00u;
            R(6) = gm_u8(R(11) + 8);
            R(3) = rotl32(R(3), 16) & 0xFFFF0000u;
            R(0) = (rotl32(R(8), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
            R(7) = gm_u8(R(11) + 6);
            R(4) = gm_u8(R(11) + 12);
            R(9) = rotl32(R(6), 8) & 0xFFFFFF00u;
            R(3) = (rotl32(R(7), 24) & 0xFF000000u) | (R(3) & ~0xFF000000u);
            R(6) = gm_u8(R(11) + 13);
            R(7) = gm_u8(R(11) + 11);
            R(4) = rotl32(R(4), 16) & 0xFFFF0000u;
            R(8) = gm_u8(R(11) + 4);
            R(0) = R(0) |R(10);
            R(4) = (rotl32(R(7), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
            R(6) = rotl32(R(6), 8) & 0xFFFFFF00u;
            R(0) = R(0) |R(8);
            R(8) = gm_u8(R(11) + 9);
            R(3) = R(3) |R(9);
            R(4) = R(4) |R(6);
            R(7) = gm_u8(R(11) + 14);
            R(3) = R(3) |R(8);
            R(6) = rotl32(R(0), 10) & 0x3u;
            LFS(10, F_1_E514);
            R(4) = R(4) |R(7);
            R(6) = (rotl32(R(3), 12) & 0xCu) | (R(6) & ~0xCu);
            R(6) = (rotl32(R(4), 14) & 0x30u) | (R(6) & ~0x30u);
            R(6) = R(6) - 17;
            R(8) = (uint32_t)(int8_t)R(6);
            CR0(ctx, R(8));
            if (!CR_BIT(ctx, 1)) {
                if (CR_BIT(ctx, 0)) {
                    LFS(0, F_0_5_E52C);
                    R(7) = (uint32_t)-(int32_t)R(8);
                    if (!CR_BIT(ctx, 2)) {
                        R(6) = rotl32(R(7), 29) & 0x1FFFFFFFu;
                        CR0(ctx, R(6));
                        ctx->ctr = R(6);
                        if (!CR_BIT(ctx, 2)) {
                            for (;;) {
                                FS(10, F(10) * F(0));
                                R(8) = R(8) + 8;
                                FS(10, F(10) * F(0));
                                FS(10, F(10) * F(0));
                                FS(10, F(10) * F(0));
                                FS(10, F(10) * F(0));
                                FS(10, F(10) * F(0));
                                FS(10, F(10) * F(0));
                                FS(10, F(10) * F(0));
                                ctx->ctr--;
                                if (ctx->ctr != 0) {
                                    GM_LOOP();
                                } else {
                                    break;
                                }
                            }
                            R(7) = R(7) & 0x7u;
                            CR0(ctx, R(7));
                            if (CR_BIT(ctx, 2)) {
                                break;
                            }
                        }
                        ctx->ctr = R(7);
                        for (;;) {
                            FS(10, F(10) * F(0));
                            R(8) = R(8) + 1;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        }
                    }
                }
            } else {
                LFS(0, F_2);
                R(7) = R(8);
                if (!CR_BIT(ctx, 2)) {
                    R(6) = rotl32(R(8), 29) & 0x1FFFFFFFu;
                    CR0(ctx, R(6));
                    ctx->ctr = R(6);
                    if (!CR_BIT(ctx, 2)) {
                        for (;;) {
                            FS(10, F(10) * F(0));
                            R(8) = R(8) - 8;
                            FS(10, F(10) * F(0));
                            FS(10, F(10) * F(0));
                            FS(10, F(10) * F(0));
                            FS(10, F(10) * F(0));
                            FS(10, F(10) * F(0));
                            FS(10, F(10) * F(0));
                            FS(10, F(10) * F(0));
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        }
                        R(7) = R(7) & 0x7u;
                        CR0(ctx, R(7));
                        if (CR_BIT(ctx, 2)) {
                            break;
                        }
                    }
                    ctx->ctr = R(7);
                    for (;;) {
                        FS(10, F(10) * F(0));
                        R(8) = R(8) - 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                }
            }
        } while (0);
        if (CMPS(R(5), 0) != 0) {
            R(6) = rotl32(R(0), 21) & 0xFFE00000u;
            LFS(4, F_0_E510);
            { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(8) = (uint32_t)(v_ >> 21); }
            R(0) = rotl32(R(0), 10) & 0xFFE00000u;
            R(6) = rotl32(R(3), 21) & 0xFFE00000u;
            R(3) = rotl32(R(3), 10) & 0xFFE00000u;
            { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(7) = (uint32_t)(v_ >> 21); }
            R(8) = R(8) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(8));
            R(7) = R(7) ^ 0x80000000u;
            R(6) = rotl32(R(4), 21) & 0xFFE00000u;
            { uint32_t ea_ = D_I2F_SIGNED; ctx->f[9].u = ld64(base, ea_); }
            { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(6) = (uint32_t)(v_ >> 21); }
            gm_set_u32(R(1) + 20, R(7));
            { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(0) = (uint32_t)(v_ >> 21); }
            { uint32_t ea_ = (R(1) + 16); ctx->f[2].u = ld64(base, ea_); }
            R(6) = R(6) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(6));
            R(6) = R(0) ^ 0x80000000u;
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(3) = (uint32_t)(v_ >> 21); }
            R(0) = rotl32(R(4), 10) & 0xFFE00000u;
            gm_set_u32(R(1) + 20, R(6));
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(0) = (uint32_t)(v_ >> 21); }
            { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
            R(3) = R(3) ^ 0x80000000u;
            { uint32_t ea_ = (R(1) + 16); ctx->f[3].u = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            FS(6, F(2) - F(9));
            gm_set_u32(R(1) + 12, R(3));
            FS(7, F(0) - F(9));
            LFS(0, F_1_E514);
            { uint32_t ea_ = (R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
            FS(5, F(1) - F(9));
            gm_set_u32(R(1) + 20, R(0));
            FS(3, F(3) - F(9));
            FS(2, F(2) - F(9));
            LFS(8, F_0_000976562);
            { uint32_t ea_ = (R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
            FS(7, F(10) * F(7));
            FS(6, F(10) * F(6));
            FS(1, F(1) - F(9));
            FS(5, F(10) * F(5));
            STFS(R(5) + 12, 4);
            FS(3, F(10) * F(3));
            FS(2, F(10) * F(2));
            STFS(R(5) + 28, 4);
            FS(1, F(10) * F(1));
            FS(7, F(8) * F(7));
            STFS(R(5) + 32, 4);
            FS(6, F(8) * F(6));
            FS(5, F(8) * F(5));
            STFS(R(5) + 36, 4);
            FS(3, F(8) * F(3));
            FS(2, F(8) * F(2));
            STFS(R(5) + 0, 7);
            FS(1, F(8) * F(1));
            STFS(R(5) + 4, 6);
            STFS(R(5) + 8, 5);
            STFS(R(5) + 16, 3);
            STFS(R(5) + 20, 2);
            STFS(R(5) + 24, 1);
            STFS(R(5) + 40, 0);
            STFS(R(5) + 44, 4);
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8023D8B0: a leaf; a 32-byte frame */
static void g3d_3d8b0(GM_CTX) {
    GM_FN(0x8023D8B0u); GM_NV_KEEP;
    R(0) = 0x43300000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(3) = gm_u32(R(3) + 0);
    gm_set_u32(R(1) + 8, R(0));
    gm_set_u32(R(1) + 16, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = R(3) + 10;
    } else {
        if (CMPS(R(4), 2) == 0) {
            R(12) = R(3) + 32;
        } else {
            if (CMPS(R(4), 3) == 0) {
                R(12) = R(3) + 47;
            } else {
                R(3) = 0;
                return;
            }
        }
    }
    R(0) = gm_u8(R(12) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u8(R(12) + 2);
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        R(3) = gm_u8(R(12) + 3);
        R(10) = rotl32(R(4), 16) & 0xFFFF0000u;
        R(4) = gm_u8(R(12) + 1);
        R(9) = rotl32(R(3), 8) & 0xFFFFFF00u;
        R(3) = gm_u8(R(12) + 8);
        R(10) = (rotl32(R(4), 24) & 0xFF000000u) | (R(10) & ~0xFF000000u);
        R(0) = gm_u8(R(12) + 7);
        R(4) = gm_u8(R(12) + 12);
        R(8) = rotl32(R(3), 8) & 0xFFFFFF00u;
        R(7) = gm_u8(R(12) + 6);
        R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
        R(3) = gm_u8(R(12) + 13);
        R(11) = rotl32(R(4), 16) & 0xFFFF0000u;
        R(0) = (rotl32(R(7), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
        R(7) = gm_u8(R(12) + 11);
        R(4) = rotl32(R(3), 8) & 0xFFFFFF00u;
        R(3) = gm_u8(R(12) + 4);
        R(11) = (rotl32(R(7), 24) & 0xFF000000u) | (R(11) & ~0xFF000000u);
        R(10) = R(10) |R(9);
        R(10) = R(10) |R(3);
        R(7) = gm_u8(R(12) + 9);
        R(0) = R(0) |R(8);
        R(11) = R(11) |R(4);
        R(3) = gm_u8(R(12) + 14);
        R(0) = R(0) |R(7);
        R(4) = rotl32(R(10), 10) & 0x3u;
        R(11) = R(11) |R(3);
        R(4) = (rotl32(R(0), 12) & 0xCu) | (R(4) & ~0xCu);
        R(4) = (rotl32(R(11), 14) & 0x30u) | (R(4) & ~0x30u);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(4) - 17;
            gm_set_u8(R(6) + 0, R(3));
        }
        if (CMPS(R(5), 0) != 0) {
            R(3) = rotl32(R(10), 21) & 0xFFE00000u;
            LFS(4, F_0_E510);
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(6) = (uint32_t)(v_ >> 21); }
            { uint32_t ea_ = D_I2F_SIGNED; ctx->f[9].u = ld64(base, ea_); }
            R(3) = rotl32(R(0), 21) & 0xFFE00000u;
            LFS(8, F_0_000976562);
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(4) = (uint32_t)(v_ >> 21); }
            R(6) = R(6) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(6));
            R(6) = R(4) ^ 0x80000000u;
            R(3) = rotl32(R(11), 21) & 0xFFE00000u;
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(4) = (uint32_t)(v_ >> 21); }
            gm_set_u32(R(1) + 20, R(6));
            R(3) = rotl32(R(10), 10) & 0xFFE00000u;
            { uint32_t ea_ = (R(1) + 8); ctx->f[3].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
            R(4) = R(4) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(4));
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(3) = (uint32_t)(v_ >> 21); }
            R(4) = R(3) ^ 0x80000000u;
            FS(6, F(0) - F(9));
            R(3) = rotl32(R(0), 10) & 0xFFE00000u;
            gm_set_u32(R(1) + 20, R(4));
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(3) = (uint32_t)(v_ >> 21); }
            R(0) = rotl32(R(11), 10) & 0xFFE00000u;
            { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFFFu) != 0; R(0) = (uint32_t)(v_ >> 21); }
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(3));
            FS(5, F(1) - F(9));
            FS(7, F(3) - F(9));
            { uint32_t ea_ = (R(1) + 16); ctx->f[2].u = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
            FS(3, F(2) - F(9));
            FS(2, F(0) - F(9));
            gm_set_u32(R(1) + 20, R(0));
            FS(7, F(8) * F(7));
            FS(6, F(8) * F(6));
            LFS(0, F_1_E514);
            { uint32_t ea_ = (R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
            FS(5, F(8) * F(5));
            STFS(R(5) + 12, 4);
            FS(1, F(1) - F(9));
            FS(3, F(8) * F(3));
            STFS(R(5) + 0, 7);
            FS(2, F(8) * F(2));
            FS(1, F(8) * F(1));
            STFS(R(5) + 4, 6);
            STFS(R(5) + 8, 5);
            STFS(R(5) + 16, 3);
            STFS(R(5) + 20, 2);
            STFS(R(5) + 24, 1);
            STFS(R(5) + 28, 4);
            STFS(R(5) + 32, 4);
            STFS(R(5) + 36, 4);
            STFS(R(5) + 40, 0);
            STFS(R(5) + 44, 4);
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8023DAA0: calls fn_80239980; a 80-byte frame */
static void g3d_3daa0(GM_CTX) {
    I2_FN(0x8023DAA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    NV_R(28, R(5));
    R(3) = gm_u32(R(3) + 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, R(3) + 10);
        NV_R(31, 0);
    } else {
        if (CMPS(R(4), 2) == 0) {
            NV_R(30, R(3) + 32);
            NV_R(31, 3);
        } else {
            if (CMPS(R(4), 3) == 0) {
                NV_R(30, R(3) + 47);
                NV_R(31, 6);
            } else {
                return;
            }
        }
    }
    LFS(2, F_1024);
    NV_R(29, R(6) + 17);
    LFS(1, R(5) + 0);
    R(6) = R(31) + 6;
    LFS(0, R(5) + 16);
    R(3) = R(30);
    FS(1, F(2) * F(1));
    FS(0, F(2) * F(0));
    ctx->f[1].u = fctiw_bits(F(1), 1);
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(4) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 20);
    R(4) = R(4) & 0x7FFu;
    R(4) = (rotl32(R(29), 22) & 0xC00000u) | (R(4) & ~0xC00000u);
    R(4) = (rotl32(R(0), 11) & 0x3FF800u) | (R(4) & ~0x3FF800u);
    R(4) = (rotl32(R(6), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
    BL(0x8023DB54u, hle_fn_80239980);
    LFS(2, F_1024);
    R(0) = R(31) + 7;
    LFS(1, R(28) + 4);
    R(5) = rotl32(R(29), 20) & 0xC00000u;
    LFS(0, R(28) + 20);
    R(5) = (rotl32(R(0), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    FS(1, F(2) * F(1));
    R(3) = R(30) + 5;
    FS(0, F(2) * F(0));
    ctx->f[1].u = fctiw_bits(F(1), 1);
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 24); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (R(1) + 32); st64(base, ea_, ctx->f[0].u); }
    R(4) = gm_u32(R(1) + 28);
    R(0) = gm_u32(R(1) + 36);
    R(0) = rotl32(R(0), 11) & 0x3FF800u;
    R(0) = (rotl32(R(4), 0) & 0x7FFu) | (R(0) & ~0x7FFu);
    R(4) = R(5) |R(0);
    BL(0x8023DBA0u, hle_fn_80239980);
    LFS(2, F_1024);
    R(0) = R(31) + 8;
    LFS(1, R(28) + 8);
    R(5) = rotl32(R(29), 18) & 0xC00000u;
    LFS(0, R(28) + 24);
    R(5) = (rotl32(R(0), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    FS(1, F(2) * F(1));
    R(3) = R(30) + 10;
    FS(0, F(2) * F(0));
    ctx->f[1].u = fctiw_bits(F(1), 1);
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 40); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (R(1) + 48); st64(base, ea_, ctx->f[0].u); }
    R(4) = gm_u32(R(1) + 44);
    R(0) = gm_u32(R(1) + 52);
    R(0) = rotl32(R(0), 11) & 0x3FF800u;
    R(0) = (rotl32(R(4), 0) & 0x7FFu) | (R(0) & ~0x7FFu);
    R(4) = R(5) |R(0);
    BL(0x8023DBECu, hle_fn_80239980);
}

/* 0x8023DC10: a leaf */
static void g3d_3dc10(GM_CTX) {
    R(6) = R(4) & 0x1u;
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    R(0) = (int32_t)R(6) * 20;
    R(3) = gm_u32(R(3) + 0);
    R(6) = R(3) + R(0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(5) + 3);
        gm_set_u8(R(6) + 11, R(0));
    } else {
        R(3) = gm_u8(R(5) + 0);
        R(0) = R(4) - 4;
        gm_set_u8(R(6) + 8, R(3));
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        R(0) = gm_u8(R(5) + 1);
        gm_set_u8(R(6) + 9, R(0));
        R(0) = gm_u8(R(5) + 2);
        gm_set_u8(R(6) + 10, R(0));
        if (!CR_BIT(ctx, 1)) {
            R(0) = gm_u8(R(5) + 3);
            gm_set_u8(R(6) + 11, R(0));
        }
    }
}

/* 0x8023DC70: a leaf */
static void g3d_3dc70(GM_CTX) {
    R(0) = R(4) & 0x1u;
    R(4) = gm_u32(R(3) + 0);
    R(0) = (int32_t)R(0) * 20;
    R(3) = 1;
    R(4) = R(4) + R(0);
    R(0) = gm_u8(R(4) + 4);
    gm_set_u8(R(5) + 0, R(0));
    R(0) = gm_u8(R(4) + 5);
    gm_set_u8(R(5) + 1, R(0));
    R(0) = gm_u8(R(4) + 6);
    gm_set_u8(R(5) + 2, R(0));
    R(0) = gm_u8(R(4) + 7);
    gm_set_u8(R(5) + 3, R(0));
}

/* 0x8023DCB0: a leaf */
static void g3d_3dcb0(GM_CTX) {
    R(11) = R(4) & 0x1u;
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    R(0) = (int32_t)R(11) * 20;
    R(3) = gm_u32(R(3) + 0);
    R(3) = R(3) + R(0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 16);
    } else {
        R(3) = gm_u32(R(3) + 12);
    }
    if (CMPS(R(5), 0) != 0) {
        R(0) = rotl32(R(3), 31) & 0x1u;
        gm_set_u8(R(5) + 0, R(0));
    }
    if (CMPS(R(6), 0) != 0) {
        R(0) = rotl32(R(3), 26) & 0x1u;
        gm_set_u32(R(6) + 0, R(0));
    }
    if (CMPS(R(7), 0) != 0) {
        R(0) = R(3) & 0x1u;
        gm_set_u32(R(7) + 0, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
    R(4) = rotl32(R(3), 30) & 0xFu;
    R(0) = rotl32(R(3), 21) & 0xFu;
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
        R(0) = R(4) |R(0);
        gm_set_u32(R(8) + 0, R(0));
    }
    R(0) = rotl32(R(3), 22) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(3), 23) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 1;
            R(0) = rotl32(R(3), 25) & 0x3u;
        } else {
            R(0) = rotl32(R(3), 25) & 0x3u;
            R(4) = 2;
        }
    } else {
        R(4) = 0;
        R(0) = 0;
    }
    if (CMPS(R(9), 0) != 0) {
        gm_set_u32(R(9) + 0, R(0));
    }
    if (CMPS(R(10), 0) != 0) {
        gm_set_u32(R(10) + 0, R(4));
    }
    R(3) = 1;
}

/* 0x8023E6C0: calls GXSetArray */
static void g3d_3e6c0(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u32(R(5) + 8);
        R(3) = 9;
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(5) + R(0);
        }
        R(5) = gm_u8(R(5) + 29);
        GXSetArray_801C4780(ctx, base);
    }
}

/* 0x8023E7A0: calls GXSetArray */
static void g3d_3e7a0(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u32(R(5) + 8);
        R(3) = 10;
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(5) + R(0);
        }
        R(5) = gm_u8(R(5) + 29);
        GXSetArray_801C4780(ctx, base);
    }
}

/* 0x8023E880: calls GXSetArray */
static void g3d_3e880(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    if (CMPS(R(5), 0) != 0) {
        R(0) = R(4) - 11;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(0) = gm_u32(R(5) + 8);
            R(3) = R(4);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 0;
            } else {
                R(4) = R(5) + R(0);
            }
            R(5) = gm_u8(R(5) + 28);
            GXSetArray_801C4780(ctx, base);
        }
    }
}

/* 0x8023E9A0: calls GXSetArray */
static void g3d_3e9a0(GM_CTX) {
    R(6) = gm_u32(R(3) + 0);
    if (CMPS(R(6), 0) != 0) {
        R(7) = gm_u32(R(6) + 8);
        R(3) = 0;
        R(5) = 0;
        if (CMPS(R(7), 0) != 0) {
            R(0) = gm_u32(R(6) + 32);
            if (CMPS(R(4), R(0)) < 0) {
                R(5) = 1;
            }
        }
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 0) >= 0) {
                R(3) = 1;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(3) = 9;
        if (CR_BIT(ctx, 2)) {
            R(4) = 0;
        } else {
            R(5) = gm_u32(R(6) + 36);
            R(0) = R(6) + R(7);
            R(4) = (int32_t)R(4) * (int32_t)R(5);
            R(4) = R(4) + R(0);
        }
        R(5) = gm_u8(R(6) + 29);
        GXSetArray_801C4780(ctx, base);
    }
}

/* 0x8023EAA0: calls DCStoreRange, DCStoreRangeNoSync */
static void g3d_3eaa0(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = gm_u32(R(3) + 0);
    if (CR_BIT(ctx, 2)) {
        hle_DCStoreRangeNoSync(ctx, base);
    } else {
        hle_DCStoreRange(ctx, base);
    }
}

/* 0x8023EAC0: calls DCStoreRange, DCStoreRangeNoSync */
static void g3d_3eac0(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = gm_u32(R(3) + 0);
    if (CR_BIT(ctx, 2)) {
        hle_DCStoreRangeNoSync(ctx, base);
    } else {
        hle_DCStoreRange(ctx, base);
    }
}

/* 0x8023EAE0: calls DCStoreRange, DCStoreRangeNoSync */
static void g3d_3eae0(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = gm_u32(R(3) + 4);
    if (CR_BIT(ctx, 2)) {
        hle_DCStoreRangeNoSync(ctx, base);
    } else {
        hle_DCStoreRange(ctx, base);
    }
}

/* 0x8023EB00: a leaf */
static void g3d_3eb00(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    R(3) = 0;
    R(0) = gm_u32(R(4) + 8);
    if (CMPU(R(0), 0x3u) != 0) {
        if (CMPU(R(0), 0x1u) != 0) {
            return;
        }
    }
    R(3) = 1;
}

/* 0x8023EBF0: a leaf */
static void g3d_3ebf0(GM_CTX) {
    R(11) = gm_u32(R(3) + 0);
    R(0) = gm_u32(R(11) + 24);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) != 0) {
            R(0) = gm_u32(R(11) + 16);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 0;
            } else {
                R(0) = R(11) + R(0);
            }
            gm_set_u32(R(4) + 0, R(0));
        }
        if (CMPS(R(5), 0) != 0) {
            R(4) = gm_u32(R(3) + 0);
            R(0) = gm_u16(R(4) + 28);
            gm_set_u16(R(5) + 0, R(0));
        }
        if (CMPS(R(6), 0) != 0) {
            R(3) = gm_u32(R(3) + 0);
            R(0) = gm_u16(R(3) + 30);
            gm_set_u16(R(6) + 0, R(0));
        }
        if (CMPS(R(7), 0) != 0) {
            R(0) = gm_u32(R(11) + 32);
            gm_set_u32(R(7) + 0, R(0));
        }
        if (CMPS(R(8), 0) != 0) {
            LFS(0, R(11) + 40);
            STFS(R(8) + 0, 0);
        }
        if (CMPS(R(9), 0) != 0) {
            LFS(0, R(11) + 44);
            STFS(R(9) + 0, 0);
        }
        if (CMPS(R(10), 0) != 0) {
            R(3) = gm_u32(R(11) + 36);
            R(0) = R(3) ^ 0x1u;
            R(0) = cntlzw(R(0));
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
            R(0) = rotl32(R(0), 1) & 0x1u;
            gm_set_u8(R(10) + 0, R(0));
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8023ECF0: calls PSMTXIdentity, fn_802382B0; a 48-byte frame */
static void g3d_3ecf0(GM_CTX) {
    I2_FN(0x8023ECF0u);
    NV_R(30, R(4));
    NV_R(29, gm_u32(R(3) + 0));
    if (CMPS(R(29), 0) != 0) {
        NV_R(31, gm_u32(R(4) + 0));
        R(0) = R(31) & 0x80u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(29) + 20);
            R(0) = R(3) & 0x8u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x10u;
                CR0(ctx, R(0));
                R(3) = R(31) & 0xFFFFFFEFu;
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31) | 0x10u;
                }
                LFS(0, R(29) + 32);
                R(0) = -11;
                STFS(R(4) + 4, 0);
                NV_R(31, R(3) &R(0));
                LFS(0, R(29) + 36);
                STFS(R(4) + 8, 0);
                LFS(0, R(29) + 40);
                STFS(R(4) + 12, 0);
            } else {
                LFS(0, F_1_E548);
                NV_R(31, R(31) | 0x18u);
                STFS(R(4) + 12, 0);
                STFS(R(4) + 8, 0);
                STFS(R(4) + 4, 0);
            }
        }
        R(0) = R(31) & 0x100u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 20);
            LFS(2, R(4) + 72);
            LFS(1, R(4) + 56);
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            LFS(0, R(4) + 40);
            STFS(R(1) + 8, 0);
            STFS(R(1) + 12, 1);
            STFS(R(1) + 16, 2);
            if (CR_BIT(ctx, 2)) {
                LFS(3, R(29) + 52);
                R(3) = R(4) + 28;
                LFS(0, F_0_711111_E54C);
                LFS(2, R(29) + 48);
                LFS(1, R(29) + 44);
                FS(3, F(0) * F(3));
                FS(2, F(0) * F(2));
                FS(1, F(0) * F(1));
                BL(0x8023EDD8u, hle_fn_802382B0);
                R(0) = -39;
                NV_R(31, R(31) &R(0));
            } else {
                R(3) = R(4) + 28;
                BL(0x8023EDACu, PSMTXIdentity_801C04D0);
                NV_R(31, R(31) | 0x20u);
            }
            LFS(2, R(1) + 8);
            NV_R(31, R(31) | 0x80000000u);
            LFS(1, R(1) + 12);
            LFS(0, R(1) + 16);
            STFS(R(30) + 40, 2);
            STFS(R(30) + 56, 1);
            STFS(R(30) + 72, 0);
        }
        R(0) = R(31) & 0x200u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 20);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(29) + 56);
                R(0) = -71;
                STFS(R(30) + 40, 0);
                NV_R(31, R(31) &R(0));
                LFS(0, R(29) + 60);
                STFS(R(30) + 56, 0);
                LFS(0, R(29) + 64);
                STFS(R(30) + 72, 0);
            } else {
                LFS(0, F_0_E550);
                NV_R(31, R(31) | 0x40u);
                STFS(R(30) + 72, 0);
                STFS(R(30) + 56, 0);
                STFS(R(30) + 40, 0);
            }
        }
        R(0) = R(31) & 0x20u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(31) & 0x40u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, R(31) | 0x4u);
                R(0) = R(31) & 0x8u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, R(31) | 0x2u);
                }
            }
        }
        R(0) = R(31) & 0xFFFFFC7Fu;
        gm_set_u32(R(30) + 0, R(0));
    }
}

/* ================================================================== nw4r::g3d::ResAnmChr */

/* 0x802418F0: calls PSMTXIdentity, PSMTXCopy; a 16-byte frame */
static void g3d_418f0(GM_CTX) {
    I2_FN(0x802418F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 0);
    R(0) = R(5) & 0x20u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(5) & 0x40u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(3) + 28;
            BL(0x8024197Cu, PSMTXCopy_801C0500);
        } else {
            R(3) = R(3) + 28;
            BL(0x80241960u, PSMTXCopy_801C0500);
            LFS(0, F_0_E598);
            STFS(R(31) + 12, 0);
            STFS(R(31) + 28, 0);
            STFS(R(31) + 44, 0);
        }
    } else {
        R(0) = R(5) & 0x40u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80241934u, PSMTXIdentity_801C04D0);
            LFS(0, R(30) + 40);
            STFS(R(31) + 12, 0);
            LFS(0, R(30) + 56);
            STFS(R(31) + 28, 0);
            LFS(0, R(30) + 72);
            STFS(R(31) + 44, 0);
        } else {
            R(3) = R(31);
            BL(0x80241928u, PSMTXIdentity_801C04D0);
        }
    }
}

/* 0x802419A0: calls fn_802418F0, fn_802381A0; a 16-byte frame */
static void g3d_419a0(GM_CTX) {
    I2_FN(0x802419A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x802419C0u, hle_fn_802418F0);
    R(0) = gm_u32(R(30) + 0);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = R(31);
        R(5) = R(30) + 4;
        BL(0x802419DCu, hle_fn_802381A0);
    }
}

/* 0x80241A00: a leaf */
static void g3d_41a00(GM_CTX) {
    do {
        LFS(1, F_1_E59C);
        LFS(0, R(4) + 0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(4) + 4);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(4) + 8);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(3) + 0);
                    R(5) = R(0) | 0x18u;
                    gm_set_u32(R(3) + 0, R(5));
                    R(0) = R(5) & 0x4u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        break;
                    } else {
                        R(0) = R(5) | 0x2u;
                        gm_set_u32(R(3) + 0, R(0));
                        break;
                    }
                }
            }
        }
        LFS(0, R(4) + 0);
        R(0) = -27;
        LFS(1, R(4) + 4);
        R(5) = gm_u32(R(3) + 0);
        cr_fcmp(ctx, 0, F(0), F(1));
        R(0) = R(5) &R(0);
        gm_set_u32(R(3) + 0, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(4) + 8);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(0) | 0x10u;
                gm_set_u32(R(3) + 0, R(0));
            }
        }
    } while (0);
    LFS(2, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 8);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
}

/* ================================================================== BindAnmScn */

/* 0x80242A40: a leaf */
static void g3d_42a40(GM_CTX) {
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 0, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 16); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = ctx->ps1[1], b_ = F(0); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (R(4) + 20); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 32); psq_l(ctx, base, 4, ea_, 1, 0); }
    { double a_ = ctx->ps1[3], b_ = F(2); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (R(4) + 36); psq_l(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(3) * F(6)), b_ = frsp(ctx->ps1[3] * ctx->ps1[6]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = ctx->ps1[5], b_ = F(4); F(8) = a_; ctx->ps1[8] = b_; }
    { double a_ = frsp(F(5) * F(7)), b_ = frsp(ctx->ps1[5] * ctx->ps1[7]); F(13) = a_; ctx->ps1[13] = b_; }
    { double a_ = frsp(F(1) * F(7) - F(11)), b_ = frsp(ctx->ps1[1] * ctx->ps1[7] - ctx->ps1[11]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(1) * F(8)), b_ = frsp(ctx->ps1[1] * ctx->ps1[8]); F(12) = a_; ctx->ps1[12] = b_; }
    { double a_ = frsp(F(3) * F(8) - F(13)), b_ = frsp(ctx->ps1[3] * ctx->ps1[8] - ctx->ps1[13]); F(13) = a_; ctx->ps1[13] = b_; }
    R(12) = GM_HA(D_8042E5E8);
    { double a_ = frsp(F(5) * F(6) - F(12)), b_ = frsp(ctx->ps1[5] * ctx->ps1[6] - ctx->ps1[12]); F(12) = a_; ctx->ps1[12] = b_; }
    { double a_ = frsp(F(0) * F(13)), b_ = frsp(ctx->ps1[0] * ctx->ps1[13]); F(7) = a_; ctx->ps1[7] = b_; }
    R(12) = D_8042E5E8;
    { double a_ = frsp(F(3) * F(4)), b_ = frsp(ctx->ps1[3] * ctx->ps1[4]); F(10) = a_; ctx->ps1[10] = b_; }
    { double a_ = frsp(F(2) * F(12) + F(7)), b_ = frsp(ctx->ps1[2] * ctx->ps1[12] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (R(12) + 0); psq_l(ctx, base, 6, ea_, 1, 0); }
    { double a_ = frsp(F(0) * F(5)), b_ = frsp(ctx->ps1[0] * ctx->ps1[5]); F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = frsp(F(4) * F(11) + F(7)), b_ = frsp(ctx->ps1[4] * ctx->ps1[11] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(2) * F(5) - F(10)), b_ = frsp(ctx->ps1[2] * ctx->ps1[5] - ctx->ps1[10]); F(10) = a_; ctx->ps1[10] = b_; }
    { double a_ = frsp(F(1) * F(4) - F(9)), b_ = frsp(ctx->ps1[1] * ctx->ps1[4] - ctx->ps1[9]); F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = fabs(F(7)), b_ = fabs(ctx->ps1[7]); F(8) = a_; ctx->ps1[8] = b_; }
    cr_fcmp(ctx, 0, F(8), F(6));
    if (!CR_BIT(ctx, 0)) {
        FS(6, fres(F(7)));
        { double a_ = frsp(F(1) * F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[2]); F(8) = a_; ctx->ps1[8] = b_; }
        { double a_ = frsp(F(6) + F(6)), b_ = frsp(ctx->ps1[6] + ctx->ps1[6]); F(5) = a_; ctx->ps1[5] = b_; }
        { double a_ = frsp(F(7) * F(6)), b_ = frsp(ctx->ps1[7] * ctx->ps1[6]); F(4) = a_; ctx->ps1[4] = b_; }
        { double a_ = frsp(F(0) * F(3) - F(8)), b_ = frsp(ctx->ps1[0] * ctx->ps1[3] - ctx->ps1[8]); F(8) = a_; ctx->ps1[8] = b_; }
        { double a_ = frsp(-(F(6) * F(4) - F(5))), b_ = frsp(-(ctx->ps1[6] * ctx->ps1[4] - ctx->ps1[5])); F(0) = a_; ctx->ps1[0] = b_; }
        LFS(1, R(4) + 12);
        { double a_ = frsp(F(13) * F(0)), b_ = frsp(ctx->ps1[13] * F(0)); F(13) = a_; ctx->ps1[13] = b_; }
        LFS(2, R(4) + 28);
        { double a_ = frsp(F(12) * F(0)), b_ = frsp(ctx->ps1[12] * F(0)); F(12) = a_; ctx->ps1[12] = b_; }
        LFS(3, R(4) + 44);
        { double a_ = frsp(F(11) * F(0)), b_ = frsp(ctx->ps1[11] * F(0)); F(11) = a_; ctx->ps1[11] = b_; }
        { double a_ = F(13), b_ = F(12); F(5) = a_; ctx->ps1[5] = b_; }
        { double a_ = ctx->ps1[13], b_ = ctx->ps1[12]; F(4) = a_; ctx->ps1[4] = b_; }
        { double a_ = frsp(F(13) * F(1)), b_ = frsp(ctx->ps1[13] * ctx->ps1[1]); F(6) = a_; ctx->ps1[6] = b_; }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 5, ea_, 0, 0); }
        { uint32_t ea_ = (R(3) + 16); psq_st(ctx, base, 4, ea_, 0, 0); }
        { double a_ = frsp(F(10) * F(0)), b_ = frsp(ctx->ps1[10] * F(0)); F(10) = a_; ctx->ps1[10] = b_; }
        { double a_ = frsp(F(9) * F(0)), b_ = frsp(ctx->ps1[9] * F(0)); F(9) = a_; ctx->ps1[9] = b_; }
        { double a_ = frsp(F(12) * F(2) + F(6)), b_ = frsp(ctx->ps1[12] * ctx->ps1[2] + ctx->ps1[6]); F(6) = a_; ctx->ps1[6] = b_; }
        { uint32_t ea_ = (R(3) + 32); psq_st(ctx, base, 10, ea_, 1, 0); }
        { double a_ = frsp(F(8) * F(0)), b_ = frsp(ctx->ps1[8] * F(0)); F(8) = a_; ctx->ps1[8] = b_; }
        { double a_ = frsp(-(F(11) * F(3) + F(6))), b_ = frsp(-(ctx->ps1[11] * ctx->ps1[3] + ctx->ps1[6])); F(6) = a_; ctx->ps1[6] = b_; }
        { uint32_t ea_ = (R(3) + 36); psq_st(ctx, base, 9, ea_, 1, 0); }
        { double a_ = frsp(F(10) * F(1)), b_ = frsp(ctx->ps1[10] * ctx->ps1[1]); F(7) = a_; ctx->ps1[7] = b_; }
        { double a_ = F(11), b_ = F(6); F(5) = a_; ctx->ps1[5] = b_; }
        { uint32_t ea_ = (R(3) + 40); psq_st(ctx, base, 8, ea_, 1, 0); }
        { double a_ = frsp(F(9) * F(2) + F(7)), b_ = frsp(ctx->ps1[9] * ctx->ps1[2] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
        { double a_ = ctx->ps1[11], b_ = ctx->ps1[6]; F(4) = a_; ctx->ps1[4] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 5, ea_, 0, 0); }
        { double a_ = frsp(-(F(8) * F(3) + F(7))), b_ = frsp(-(ctx->ps1[8] * ctx->ps1[3] + ctx->ps1[7])); F(7) = a_; ctx->ps1[7] = b_; }
        { uint32_t ea_ = (R(3) + 24); psq_st(ctx, base, 4, ea_, 0, 0); }
        { uint32_t ea_ = (R(3) + 44); psq_st(ctx, base, 7, ea_, 1, 0); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80242B90: a leaf */
static void g3d_42b90(GM_CTX) {
    R(3) = 0;
}

/* 0x80242BA0: a leaf */
static void g3d_42ba0(GM_CTX) {
    R(3) = 0;
}

/* 0x80242BF0: calls fn_80249A70; a 16-byte frame */
static void g3d_42bf0(GM_CTX) {
    I2_FN(0x80242BF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80242C18u, hle_fn_80249A70);
        }
    }
    R(3) = R(31);
}

/* ================================================================== nw4r::g3d::AnmObjVisRes */

/* 0x80242E20: virtual calls; a 16-byte frame */
static void g3d_42e20(GM_CTX) {
    I2_FN(0x80242E20u);
    LFS(0, F_0_E5F0);
    NV_R(31, R(3));
    LFS(1, R(3) + 28);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 28);
        LFS(1, F_1_9A08);
        LFS(0, R(3) + 24);
        FS(3, F(2) * F(1));
        R(12) = gm_u32(R(3) + 40);
        LFS(1, R(3) + 32);
        LFS(2, R(3) + 36);
        FS(3, F(0) + F(3));
        ctx->ctr = R(12);
        ctx->lr = 0x80242E6Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        STFS(R(31) + 24, 1);
        R(3) = R(31);
        R(4) = 8;
        R(5) = 0;
        R(12) = gm_u32(R(31) + 0);
        R(6) = 0;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x80242E90u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80243000: calls nw4r::g3d::ResMdl::GetResNodeNumEntries, nw4r::g3d::ResMdl::GetResNode; virtual
 * calls; a 32-byte frame */
static void g3d_43000(GM_CTX) {
    I2_FN(0x80243000u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    BL(0x80243020u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
    NV_R(30, R(3));
    NV_R(28, 0);
    NV_R(29, 0);
    for (;;) {
        if (CMPU(R(28), R(30)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(27) + 20);
            R(0) = gm_u16(R(3) + R(29));
            R(0) = R(0) & 0xC000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(26);
                R(4) = R(28);
                BL(0x8024304Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
                R(12) = gm_u32(R(27) + 0);
                NV_R(31, R(3));
                R(3) = R(27);
                R(4) = R(28);
                R(12) = gm_u32(R(12) + 56);
                ctx->ctr = R(12);
                ctx->lr = 0x80243068u; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(31), 0) != 0) {
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u32(R(31) + 20);
                        R(0) = R(0) & 0xFFFFFEFFu;
                        gm_set_u32(R(31) + 20, R(0));
                    } else {
                        R(0) = gm_u32(R(31) + 20);
                        R(0) = R(0) | 0x100u;
                        gm_set_u32(R(31) + 20, R(0));
                    }
                }
            }
            NV_R(29, R(29) + 2);
            NV_R(28, R(28) + 1);
        } else {
            R(11) = R(1) + 32;
            return;
        }
    }
}

/* 0x802431C0: a leaf */
static void g3d_431c0(GM_CTX) {
    R(3) = GM_HA(D_802F8530);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8530;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8700);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8700;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F86F0);
            R(3) = D_802F86F0;
            R(0) = R(3) - R(0);
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80243210: virtual calls; a 16-byte frame */
static void g3d_43210(GM_CTX) {
    I2_FN(0x80243210u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8024322Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80243240: a leaf */
static void g3d_43240(GM_CTX) {
    R(3) = GM_HA(D_802F8540);
    R(3) = D_802F8540;
}

/* 0x802432A0: virtual calls; a 16-byte frame */
static void g3d_432a0(GM_CTX) {
    I2_FN(0x802432A0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802432BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x802432D0: a leaf */
static void g3d_432d0(GM_CTX) {
    R(3) = GM_HA(D_802F8530);
    R(3) = D_802F8530;
}

/* 0x80243340: a leaf */
static void g3d_43340(GM_CTX) {
    R(3) = 0;
}

/* 0x80243350: a leaf */
static void g3d_43350(GM_CTX) {
    R(3) = 0;
}

/* 0x80243360: a leaf */
static void g3d_43360(GM_CTX) {

}

/* 0x80243370: calls fn_80249A70; a 16-byte frame */
static void g3d_43370(GM_CTX) {
    I2_FN(0x80243370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80243398u, hle_fn_80249A70);
        }
    }
    R(3) = R(31);
}

/* 0x802433B0: calls fn_80249A70; virtual calls; a 16-byte frame */
static void g3d_433b0(GM_CTX) {
    I2_FN(0x802433B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034E2B8);
        R(12) = VT_8034E2B8;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 68);
        ctx->ctr = R(12);
        ctx->lr = 0x802433E4u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x802433FCu, hle_fn_80249A70);
            }
        }
    }
    R(3) = R(31);
}

/* 0x80243690: virtual calls; a 32-byte frame */
static void g3d_43690(GM_CTX) {
    I2_FN(0x80243690u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                ctx->lr = 0x802436D8u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80243710: virtual calls; a 32-byte frame */
static void g3d_43710(GM_CTX) {
    I2_FN(0x80243710u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                ctx->f[1].u = ctx->f[31].u;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                ctx->lr = 0x80243764u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x802437A0: virtual calls */
static void g3d_437a0(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(6) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(4) = gm_u32(R(3) + 28);
            R(0) = gm_u32(R(4) + R(5));
            if (CMPS(R(0), 0) == 0) {
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    LFS(1, F_0_E600);
                    return;
                }
            } else {
                R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(4) + R(0));
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            }
        }
    }
    LFS(1, F_0_E600);
}

/* 0x80243800: virtual calls; a 32-byte frame */
static void g3d_43800(GM_CTX) {
    I2_FN(0x80243800u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                ctx->f[1].u = ctx->f[31].u;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80243854u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80243890: virtual calls */
static void g3d_43890(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(6) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(4) = gm_u32(R(3) + 28);
            R(0) = gm_u32(R(4) + R(5));
            if (CMPS(R(0), 0) == 0) {
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    LFS(1, F_1_E604);
                    return;
                }
            } else {
                R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(4) + R(0));
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 44);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            }
        }
    }
    LFS(1, F_1_E604);
}

/* 0x802438F0: calls fn_80249C60; virtual calls; a 48-byte frame */
static void g3d_438f0(GM_CTX) {
    I2_FN(0x802438F0u);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(25) + 24);
        if (CMPS(R(28), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(25) + 28);
            NV_R(27, gm_u32(R(3) + R(30)));
            if (CMPS(R(27), 0) != 0) {
                do {
                    R(0) = gm_u32(R(26) + 0);
                    R(3) = R(27);
                    gm_set_u32(R(1) + 8, R(0));
                    R(4) = R(1) + 8;
                    R(12) = gm_u32(R(27) + 0);
                    R(12) = gm_u32(R(12) + 48);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80243950u; ppc_call_indirect(ctx, base, ctx->ctr);
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    NV_R(29, 0);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(3), 0) == 0) {
                            break;
                        }
                    }
                    NV_R(29, 1);
                } while (0);
                R(5) = 0;
                R(4) = 0;
                for (;;) {
                    R(0) = gm_u32(R(25) + 16);
                    if (CMPU(R(5), R(0)) < 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(27) + 20);
                        R(0) = gm_u16(R(3) + R(4));
                        R(0) = R(0) & 0x8000u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(25) + 20);
                            gm_set_u16(R(3) + R(4), R(31));
                        }
                        R(4) = R(4) + 2;
                        R(5) = R(5) + 1;
                    } else {
                        break;
                    }
                }
            }
            NV_R(30, R(30) + 4);
            NV_R(28, R(28) + 1);
        } else {
            break;
        }
    }
    R(3) = R(25);
    R(4) = 4;
    R(5) = 1;
    BL(0x802439C8u, hle_fn_80249C60);
    R(11) = R(1) + 48;
    R(3) = R(29);
    BL(0x802439D4u, __restore_gpr_entry_802DCDB8);
}

/* 0x802439F0: calls fn_80249C60; virtual calls; a 32-byte frame */
static void g3d_439f0(GM_CTX) {
    I2_FN(0x802439F0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 52);
                ctx->ctr = R(12);
                ctx->lr = 0x80243A38u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            break;
        }
    }
    R(3) = 0x10000u;
    R(5) = 0;
    R(4) = R(3) - 32768;
    R(6) = 0;
    for (;;) {
        R(0) = gm_u32(R(29) + 16);
        if (CMPS(R(5), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 20);
            R(5) = R(5) + 1;
            gm_set_u16(R(3) + R(6), R(4));
            R(6) = R(6) + 2;
        } else {
            break;
        }
    }
    R(3) = R(29);
    R(4) = 4;
    R(5) = 0;
    BL(0x80243A8Cu, hle_fn_80249C60);
}

/* ================================================================== nw4r::g3d::AnmObjMatClrRes */

/* 0x802440B0: calls fn_8023F370; virtual calls; a 48-byte frame */
static void g3d_440b0(GM_CTX) {
    I2_FN(0x802440B0u);
    LFS(0, F_0_E600);
    NV_R(29, R(3));
    LFS(1, R(3) + 28);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 28);
        LFS(1, F_1_9A08);
        LFS(0, R(3) + 24);
        FS(3, F(2) * F(1));
        R(12) = gm_u32(R(3) + 40);
        LFS(1, R(3) + 32);
        LFS(2, R(3) + 36);
        FS(3, F(0) + F(3));
        ctx->ctr = R(12);
        ctx->lr = 0x8024410Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(R(29) + 48);
        STFS(R(29) + 24, 1);
        if (CMPS(R(0), 0) != 0) {
            F(31) = frsp(F(1));
            NV_R(31, 0);
            NV_R(30, 0);
            for (;;) {
                R(0) = gm_u32(R(29) + 16);
                if (CMPU(R(31), R(0)) < 0) {
                    GM_LOOP();
                    R(3) = gm_u32(R(29) + 20);
                    R(3) = gm_u16(R(3) + R(30));
                    R(0) = R(3) & 0x8000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(5) = R(3) & 0x3FFFu;
                        ctx->f[1].u = ctx->f[31].u;
                        R(0) = (int32_t)R(5) * 92;
                        R(4) = gm_u32(R(29) + 48);
                        R(3) = R(29) + 44;
                        R(4) = R(4) + R(0);
                        BL(0x80244158u, hle_fn_8023F370);
                    }
                    NV_R(30, R(30) + 2);
                    NV_R(31, R(31) + 1);
                } else {
                    return;
                }
            }
        }
    }
}

/* 0x802447B0: a leaf */
static void g3d_447b0(GM_CTX) {
    R(3) = GM_HA(D_802F8558);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8558;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8700);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8700;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F86F0);
            R(3) = D_802F86F0;
            R(0) = R(3) - R(0);
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80244800: virtual calls; a 16-byte frame */
static void g3d_44800(GM_CTX) {
    I2_FN(0x80244800u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8024481Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80244830: a leaf */
static void g3d_44830(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_MAT_CLR_RES_TYPE_NAME);
    R(3) = NW4R_G3D_ANM_OBJ_MAT_CLR_RES_TYPE_NAME;
}

/* 0x80244910: a leaf */
static void g3d_44910(GM_CTX) {
    R(3) = GM_HA(D_802F8570);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8570;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8558);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8558;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F8700);
            R(3) = D_802F8700;
            if (CMPU(R(0), R(3)) != 0) {
                R(3) = GM_HA(D_802F86F0);
                R(3) = D_802F86F0;
                R(0) = R(3) - R(0);
                R(0) = cntlzw(R(0));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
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

/* 0x80244980: virtual calls; a 16-byte frame */
static void g3d_44980(GM_CTX) {
    I2_FN(0x80244980u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8024499Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x802449B0: a leaf */
static void g3d_449b0(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_MAT_CLR_OVERRIDE_TYPE_NAME);
    R(3) = NW4R_G3D_ANM_OBJ_MAT_CLR_OVERRIDE_TYPE_NAME;
}

/* 0x80244A30: virtual calls; a 16-byte frame */
static void g3d_44a30(GM_CTX) {
    I2_FN(0x80244A30u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80244A4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80244A60: a leaf */
static void g3d_44a60(GM_CTX) {
    R(3) = GM_HA(D_802F8570);
    R(3) = D_802F8570;
}

/* 0x80244A70: virtual calls; a 16-byte frame */
static void g3d_44a70(GM_CTX) {
    I2_FN(0x80244A70u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80244A8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80244AA0: a leaf */
static void g3d_44aa0(GM_CTX) {
    R(3) = GM_HA(D_802F8558);
    R(3) = D_802F8558;
}

/* 0x80244B10: a leaf */
static void g3d_44b10(GM_CTX) {
    R(3) = 0;
}

/* 0x80244B20: a leaf */
static void g3d_44b20(GM_CTX) {
    R(3) = 0;
}

/* 0x80244B30: a leaf */
static void g3d_44b30(GM_CTX) {

}

/* 0x80244B40: calls fn_80249A70; a 16-byte frame */
static void g3d_44b40(GM_CTX) {
    I2_FN(0x80244B40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80244B68u, hle_fn_80249A70);
        }
    }
    R(3) = R(31);
}

/* 0x80244B80: calls fn_80249A70; virtual calls; a 16-byte frame */
static void g3d_44b80(GM_CTX) {
    I2_FN(0x80244B80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034E3D8);
        R(12) = VT_8034E3D8;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 68);
        ctx->ctr = R(12);
        ctx->lr = 0x80244BB4u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80244BCCu, hle_fn_80249A70);
            }
        }
    }
    R(3) = R(31);
}

/* 0x80244E60: virtual calls; a 32-byte frame */
static void g3d_44e60(GM_CTX) {
    I2_FN(0x80244E60u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                ctx->lr = 0x80244EA8u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80244EE0: virtual calls; a 32-byte frame */
static void g3d_44ee0(GM_CTX) {
    I2_FN(0x80244EE0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                ctx->f[1].u = ctx->f[31].u;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                ctx->lr = 0x80244F34u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80244F70: virtual calls */
static void g3d_44f70(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(6) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(4) = gm_u32(R(3) + 28);
            R(0) = gm_u32(R(4) + R(5));
            if (CMPS(R(0), 0) == 0) {
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    LFS(1, F_0_E610);
                    return;
                }
            } else {
                R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(4) + R(0));
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            }
        }
    }
    LFS(1, F_0_E610);
}

/* 0x80244FD0: virtual calls; a 32-byte frame */
static void g3d_44fd0(GM_CTX) {
    I2_FN(0x80244FD0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                ctx->f[1].u = ctx->f[31].u;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80245024u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80245060: virtual calls */
static void g3d_45060(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(6) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(4) = gm_u32(R(3) + 28);
            R(0) = gm_u32(R(4) + R(5));
            if (CMPS(R(0), 0) == 0) {
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    LFS(1, F_1_E614);
                    return;
                }
            } else {
                R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(4) + R(0));
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 44);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            }
        }
    }
    LFS(1, F_1_E614);
}

/* 0x802450C0: calls fn_80249C60; virtual calls; a 48-byte frame */
static void g3d_450c0(GM_CTX) {
    I2_FN(0x802450C0u);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(25) + 24);
        if (CMPS(R(28), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(25) + 28);
            NV_R(27, gm_u32(R(3) + R(30)));
            if (CMPS(R(27), 0) != 0) {
                do {
                    R(0) = gm_u32(R(26) + 0);
                    R(3) = R(27);
                    gm_set_u32(R(1) + 8, R(0));
                    R(4) = R(1) + 8;
                    R(12) = gm_u32(R(27) + 0);
                    R(12) = gm_u32(R(12) + 48);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80245120u; ppc_call_indirect(ctx, base, ctx->ctr);
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    NV_R(29, 0);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(3), 0) == 0) {
                            break;
                        }
                    }
                    NV_R(29, 1);
                } while (0);
                R(5) = 0;
                R(4) = 0;
                for (;;) {
                    R(0) = gm_u32(R(25) + 16);
                    if (CMPU(R(5), R(0)) < 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(27) + 20);
                        R(0) = gm_u16(R(3) + R(4));
                        R(0) = R(0) & 0x8000u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(25) + 20);
                            gm_set_u16(R(3) + R(4), R(31));
                        }
                        R(4) = R(4) + 2;
                        R(5) = R(5) + 1;
                    } else {
                        break;
                    }
                }
            }
            NV_R(30, R(30) + 4);
            NV_R(28, R(28) + 1);
        } else {
            break;
        }
    }
    R(3) = R(25);
    R(4) = 4;
    R(5) = 1;
    BL(0x80245198u, hle_fn_80249C60);
    R(11) = R(1) + 48;
    R(3) = R(29);
    BL(0x802451A4u, __restore_gpr_entry_802DCDB8);
}

/* 0x802451C0: calls fn_80249C60; virtual calls; a 32-byte frame */
static void g3d_451c0(GM_CTX) {
    I2_FN(0x802451C0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 52);
                ctx->ctr = R(12);
                ctx->lr = 0x80245208u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            break;
        }
    }
    R(3) = 0x10000u;
    R(5) = 0;
    R(4) = R(3) - 32768;
    R(6) = 0;
    for (;;) {
        R(0) = gm_u32(R(29) + 16);
        if (CMPS(R(5), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 20);
            R(5) = R(5) + 1;
            gm_set_u16(R(3) + R(6), R(4));
            R(6) = R(6) + 2;
        } else {
            break;
        }
    }
    R(3) = R(29);
    R(4) = 4;
    R(5) = 0;
    BL(0x8024525Cu, hle_fn_80249C60);
}

/* ================================================================== nw4r::g3d::AnmObjTexPatRes */

/* 0x80245890: calls fn_8023F5A0; virtual calls; a 48-byte frame */
static void g3d_45890(GM_CTX) {
    I2_FN(0x80245890u);
    LFS(0, F_0_E610);
    NV_R(29, R(3));
    LFS(1, R(3) + 28);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 28);
        LFS(1, F_1_9A08);
        LFS(0, R(3) + 24);
        FS(3, F(2) * F(1));
        R(12) = gm_u32(R(3) + 40);
        LFS(1, R(3) + 32);
        LFS(2, R(3) + 36);
        FS(3, F(0) + F(3));
        ctx->ctr = R(12);
        ctx->lr = 0x802458ECu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(R(29) + 48);
        STFS(R(29) + 24, 1);
        if (CMPS(R(0), 0) != 0) {
            F(31) = frsp(F(1));
            NV_R(31, 0);
            NV_R(30, 0);
            for (;;) {
                R(0) = gm_u32(R(29) + 16);
                if (CMPU(R(31), R(0)) < 0) {
                    GM_LOOP();
                    R(3) = gm_u32(R(29) + 20);
                    R(3) = gm_u16(R(3) + R(30));
                    R(0) = R(3) & 0x8000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(5) = R(3) & 0x3FFFu;
                        ctx->f[1].u = ctx->f[31].u;
                        R(0) = (int32_t)R(5) * 68;
                        R(4) = gm_u32(R(29) + 48);
                        R(3) = R(29) + 44;
                        R(4) = R(4) + R(0);
                        BL(0x80245938u, hle_fn_8023F5A0);
                    }
                    NV_R(30, R(30) + 2);
                    NV_R(31, R(31) + 1);
                } else {
                    return;
                }
            }
        }
    }
}

/* 0x80245DB0: a leaf */
static void g3d_45db0(GM_CTX) {
    R(3) = GM_HA(D_802F85C0);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F85C0;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8700);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8700;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F86F0);
            R(3) = D_802F86F0;
            R(0) = R(3) - R(0);
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80245E00: virtual calls; a 16-byte frame */
static void g3d_45e00(GM_CTX) {
    I2_FN(0x80245E00u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80245E1Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80245E30: a leaf */
static void g3d_45e30(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_TEX_PAT_RES_TYPE_NAME);
    R(3) = NW4R_G3D_ANM_OBJ_TEX_PAT_RES_TYPE_NAME;
}

/* 0x80245F10: a leaf */
static void g3d_45f10(GM_CTX) {
    R(3) = GM_HA(D_802F85D8);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F85D8;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F85C0);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F85C0;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F8700);
            R(3) = D_802F8700;
            if (CMPU(R(0), R(3)) != 0) {
                R(3) = GM_HA(D_802F86F0);
                R(3) = D_802F86F0;
                R(0) = R(3) - R(0);
                R(0) = cntlzw(R(0));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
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

/* 0x80245F80: virtual calls; a 16-byte frame */
static void g3d_45f80(GM_CTX) {
    I2_FN(0x80245F80u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80245F9Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80245FB0: a leaf */
static void g3d_45fb0(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_TEX_PAT_OVERRIDE_TYPE_NAME);
    R(3) = NW4R_G3D_ANM_OBJ_TEX_PAT_OVERRIDE_TYPE_NAME;
}

/* 0x80246030: virtual calls; a 16-byte frame */
static void g3d_46030(GM_CTX) {
    I2_FN(0x80246030u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8024604Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80246060: a leaf */
static void g3d_46060(GM_CTX) {
    R(3) = GM_HA(D_802F85D8);
    R(3) = D_802F85D8;
}

/* 0x80246070: virtual calls; a 16-byte frame */
static void g3d_46070(GM_CTX) {
    I2_FN(0x80246070u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8024608Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x802460A0: a leaf */
static void g3d_460a0(GM_CTX) {
    R(3) = GM_HA(D_802F85C0);
    R(3) = D_802F85C0;
}

/* 0x80246110: a leaf */
static void g3d_46110(GM_CTX) {
    R(3) = 0;
}

/* 0x80246120: a leaf */
static void g3d_46120(GM_CTX) {
    R(3) = 0;
}

/* 0x80246130: a leaf */
static void g3d_46130(GM_CTX) {

}

/* 0x80246140: calls fn_80249A70; a 16-byte frame */
static void g3d_46140(GM_CTX) {
    I2_FN(0x80246140u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80246168u, hle_fn_80249A70);
        }
    }
    R(3) = R(31);
}

/* 0x80246180: calls fn_80249A70; virtual calls; a 16-byte frame */
static void g3d_46180(GM_CTX) {
    I2_FN(0x80246180u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034E4F8);
        R(12) = VT_8034E4F8;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 68);
        ctx->ctr = R(12);
        ctx->lr = 0x802461B4u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x802461CCu, hle_fn_80249A70);
            }
        }
    }
    R(3) = R(31);
}

/* 0x80246460: virtual calls; a 32-byte frame */
static void g3d_46460(GM_CTX) {
    I2_FN(0x80246460u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                ctx->lr = 0x802464A8u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x802464E0: virtual calls; a 32-byte frame */
static void g3d_464e0(GM_CTX) {
    I2_FN(0x802464E0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                ctx->f[1].u = ctx->f[31].u;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                ctx->lr = 0x80246534u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80246570: virtual calls */
static void g3d_46570(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(6) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(4) = gm_u32(R(3) + 28);
            R(0) = gm_u32(R(4) + R(5));
            if (CMPS(R(0), 0) == 0) {
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    LFS(1, F_0_E620);
                    return;
                }
            } else {
                R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(4) + R(0));
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            }
        }
    }
    LFS(1, F_0_E620);
}

/* 0x802465D0: virtual calls; a 32-byte frame */
static void g3d_465d0(GM_CTX) {
    I2_FN(0x802465D0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                ctx->f[1].u = ctx->f[31].u;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80246624u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80246660: virtual calls */
static void g3d_46660(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(6) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(4) = gm_u32(R(3) + 28);
            R(0) = gm_u32(R(4) + R(5));
            if (CMPS(R(0), 0) == 0) {
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    LFS(1, F_1_E624);
                    return;
                }
            } else {
                R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(4) + R(0));
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 44);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            }
        }
    }
    LFS(1, F_1_E624);
}

/* 0x802466C0: calls fn_80249C60; virtual calls; a 48-byte frame */
static void g3d_466c0(GM_CTX) {
    I2_FN(0x802466C0u);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(25) + 24);
        if (CMPS(R(28), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(25) + 28);
            NV_R(27, gm_u32(R(3) + R(30)));
            if (CMPS(R(27), 0) != 0) {
                do {
                    R(0) = gm_u32(R(26) + 0);
                    R(3) = R(27);
                    gm_set_u32(R(1) + 8, R(0));
                    R(4) = R(1) + 8;
                    R(12) = gm_u32(R(27) + 0);
                    R(12) = gm_u32(R(12) + 48);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80246720u; ppc_call_indirect(ctx, base, ctx->ctr);
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    NV_R(29, 0);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(3), 0) == 0) {
                            break;
                        }
                    }
                    NV_R(29, 1);
                } while (0);
                R(5) = 0;
                R(4) = 0;
                for (;;) {
                    R(0) = gm_u32(R(25) + 16);
                    if (CMPU(R(5), R(0)) < 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(27) + 20);
                        R(0) = gm_u16(R(3) + R(4));
                        R(0) = R(0) & 0x8000u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(25) + 20);
                            gm_set_u16(R(3) + R(4), R(31));
                        }
                        R(4) = R(4) + 2;
                        R(5) = R(5) + 1;
                    } else {
                        break;
                    }
                }
            }
            NV_R(30, R(30) + 4);
            NV_R(28, R(28) + 1);
        } else {
            break;
        }
    }
    R(3) = R(25);
    R(4) = 4;
    R(5) = 1;
    BL(0x80246798u, hle_fn_80249C60);
    R(11) = R(1) + 48;
    R(3) = R(29);
    BL(0x802467A4u, __restore_gpr_entry_802DCDB8);
}

/* 0x802467C0: calls fn_80249C60; virtual calls; a 32-byte frame */
static void g3d_467c0(GM_CTX) {
    I2_FN(0x802467C0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 52);
                ctx->ctr = R(12);
                ctx->lr = 0x80246808u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            break;
        }
    }
    R(3) = 0x10000u;
    R(5) = 0;
    R(4) = R(3) - 32768;
    R(6) = 0;
    for (;;) {
        R(0) = gm_u32(R(29) + 16);
        if (CMPS(R(5), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 20);
            R(5) = R(5) + 1;
            gm_set_u16(R(3) + R(6), R(4));
            R(6) = R(6) + 2;
        } else {
            break;
        }
    }
    R(3) = R(29);
    R(4) = 4;
    R(5) = 0;
    BL(0x8024685Cu, hle_fn_80249C60);
}

/* ================================================================== nw4r::g3d::AnmObjTexSrtRes */

/* 0x80246E90: calls fn_8023FA30; virtual calls; a 48-byte frame */
static void g3d_46e90(GM_CTX) {
    I2_FN(0x80246E90u);
    LFS(0, F_0_E620);
    NV_R(29, R(3));
    LFS(1, R(3) + 28);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 28);
        LFS(1, F_1_9A08);
        LFS(0, R(3) + 24);
        FS(3, F(2) * F(1));
        R(12) = gm_u32(R(3) + 40);
        LFS(1, R(3) + 32);
        LFS(2, R(3) + 36);
        FS(3, F(0) + F(3));
        ctx->ctr = R(12);
        ctx->lr = 0x80246EECu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(R(29) + 48);
        STFS(R(29) + 24, 1);
        if (CMPS(R(0), 0) != 0) {
            F(31) = frsp(F(1));
            NV_R(31, 0);
            NV_R(30, 0);
            for (;;) {
                R(0) = gm_u32(R(29) + 16);
                if (CMPU(R(31), R(0)) < 0) {
                    GM_LOOP();
                    R(3) = gm_u32(R(29) + 20);
                    R(3) = gm_u16(R(3) + R(30));
                    R(0) = R(3) & 0x8000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(5) = R(3) & 0x3FFFu;
                        ctx->f[1].u = ctx->f[31].u;
                        R(0) = (int32_t)R(5) * 232;
                        R(4) = gm_u32(R(29) + 48);
                        R(3) = R(29) + 44;
                        R(4) = R(4) + R(0);
                        BL(0x80246F38u, hle_fn_8023FA30);
                    }
                    NV_R(30, R(30) + 2);
                    NV_R(31, R(31) + 1);
                } else {
                    return;
                }
            }
        }
    }
}

/* 0x80247400: a leaf */
static void g3d_47400(GM_CTX) {
    R(3) = GM_HA(D_802F8628);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8628;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8700);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8700;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F86F0);
            R(3) = D_802F86F0;
            R(0) = R(3) - R(0);
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80247450: virtual calls; a 16-byte frame */
static void g3d_47450(GM_CTX) {
    I2_FN(0x80247450u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8024746Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80247480: a leaf */
static void g3d_47480(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_TEX_SRT_RES_TYPE_NAME);
    R(3) = NW4R_G3D_ANM_OBJ_TEX_SRT_RES_TYPE_NAME;
}

/* 0x80247560: a leaf */
static void g3d_47560(GM_CTX) {
    R(3) = GM_HA(D_802F8640);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8640;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8628);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8628;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F8700);
            R(3) = D_802F8700;
            if (CMPU(R(0), R(3)) != 0) {
                R(3) = GM_HA(D_802F86F0);
                R(3) = D_802F86F0;
                R(0) = R(3) - R(0);
                R(0) = cntlzw(R(0));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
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

/* 0x802475D0: virtual calls; a 16-byte frame */
static void g3d_475d0(GM_CTX) {
    I2_FN(0x802475D0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802475ECu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80247600: a leaf */
static void g3d_47600(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_TEX_SRT_OVERRIDE_TYPE_NAME);
    R(3) = NW4R_G3D_ANM_OBJ_TEX_SRT_OVERRIDE_TYPE_NAME;
}

/* 0x80247680: virtual calls; a 16-byte frame */
static void g3d_47680(GM_CTX) {
    I2_FN(0x80247680u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8024769Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x802476B0: a leaf */
static void g3d_476b0(GM_CTX) {
    R(3) = GM_HA(D_802F8640);
    R(3) = D_802F8640;
}

/* 0x802476C0: virtual calls; a 16-byte frame */
static void g3d_476c0(GM_CTX) {
    I2_FN(0x802476C0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802476DCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x802476F0: a leaf */
static void g3d_476f0(GM_CTX) {
    R(3) = GM_HA(D_802F8628);
    R(3) = D_802F8628;
}

/* 0x80247740: a leaf */
static void g3d_47740(GM_CTX) {
    R(3) = 0;
}

/* 0x80247750: a leaf */
static void g3d_47750(GM_CTX) {
    R(3) = 0;
}

/* 0x80247760: a leaf */
static void g3d_47760(GM_CTX) {

}

/* 0x80247770: a leaf */
static void g3d_47770(GM_CTX) {
    LFS(1, F_0_E640);
}

/* 0x80247780: a leaf */
static void g3d_47780(GM_CTX) {

}

/* 0x80247790: calls fn_80249A70; a 16-byte frame */
static void g3d_47790(GM_CTX) {
    I2_FN(0x80247790u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x802477B8u, hle_fn_80249A70);
        }
    }
    R(3) = R(31);
}

/* 0x802477D0: calls fn_80249A70; virtual calls; a 16-byte frame */
static void g3d_477d0(GM_CTX) {
    I2_FN(0x802477D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_8034E638);
        R(12) = VT_8034E638;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 68);
        ctx->ctr = R(12);
        ctx->lr = 0x80247804u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8024781Cu, hle_fn_80249A70);
            }
        }
    }
    R(3) = R(31);
}

/* 0x80247AB0: virtual calls; a 32-byte frame */
static void g3d_47ab0(GM_CTX) {
    I2_FN(0x80247AB0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                ctx->lr = 0x80247AF8u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80247B30: virtual calls; a 32-byte frame */
static void g3d_47b30(GM_CTX) {
    I2_FN(0x80247B30u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                ctx->f[1].u = ctx->f[31].u;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                ctx->lr = 0x80247B84u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80247BC0: virtual calls */
static void g3d_47bc0(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(6) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(4) = gm_u32(R(3) + 28);
            R(0) = gm_u32(R(4) + R(5));
            if (CMPS(R(0), 0) == 0) {
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    LFS(1, F_0_E640);
                    return;
                }
            } else {
                R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(4) + R(0));
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            }
        }
    }
    LFS(1, F_0_E640);
}

/* 0x80247C20: virtual calls; a 32-byte frame */
static void g3d_47c20(GM_CTX) {
    I2_FN(0x80247C20u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                ctx->f[1].u = ctx->f[31].u;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80247C74u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            return;
        }
    }
}

/* 0x80247CB0: virtual calls */
static void g3d_47cb0(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(6) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(4) = gm_u32(R(3) + 28);
            R(0) = gm_u32(R(4) + R(5));
            if (CMPS(R(0), 0) == 0) {
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    LFS(1, F_1_E644);
                    return;
                }
            } else {
                R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(4) + R(0));
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 44);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            }
        }
    }
    LFS(1, F_1_E644);
}

/* 0x80247D10: calls fn_80249C60; virtual calls; a 48-byte frame */
static void g3d_47d10(GM_CTX) {
    I2_FN(0x80247D10u);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(25) + 24);
        if (CMPS(R(28), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(25) + 28);
            NV_R(27, gm_u32(R(3) + R(30)));
            if (CMPS(R(27), 0) != 0) {
                do {
                    R(0) = gm_u32(R(26) + 0);
                    R(3) = R(27);
                    gm_set_u32(R(1) + 8, R(0));
                    R(4) = R(1) + 8;
                    R(12) = gm_u32(R(27) + 0);
                    R(12) = gm_u32(R(12) + 48);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80247D70u; ppc_call_indirect(ctx, base, ctx->ctr);
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    NV_R(29, 0);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(3), 0) == 0) {
                            break;
                        }
                    }
                    NV_R(29, 1);
                } while (0);
                R(5) = 0;
                R(4) = 0;
                for (;;) {
                    R(0) = gm_u32(R(25) + 16);
                    if (CMPU(R(5), R(0)) < 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(27) + 20);
                        R(0) = gm_u16(R(3) + R(4));
                        R(0) = R(0) & 0x8000u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(25) + 20);
                            gm_set_u16(R(3) + R(4), R(31));
                        }
                        R(4) = R(4) + 2;
                        R(5) = R(5) + 1;
                    } else {
                        break;
                    }
                }
            }
            NV_R(30, R(30) + 4);
            NV_R(28, R(28) + 1);
        } else {
            break;
        }
    }
    R(3) = R(25);
    R(4) = 4;
    R(5) = 1;
    BL(0x80247DE8u, hle_fn_80249C60);
    R(11) = R(1) + 48;
    R(3) = R(29);
    BL(0x80247DF4u, __restore_gpr_entry_802DCDB8);
}

/* 0x80247E10: calls fn_80249C60; virtual calls; a 64-byte frame */
static void g3d_47e10(GM_CTX) {
    I2_FN(0x80247E10u);
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(5));
    NV_R(31, R(6));
    NV_R(25, 0);
    NV_R(24, 0);
    NV_R(26, 0);
    NV_R(27, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 24);
        if (CMPS(R(24), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(28) + 28);
            NV_R(23, gm_u32(R(3) + R(26)));
            if (CMPS(R(23), 0) != 0) {
                do {
                    R(0) = gm_u32(R(29) + 0);
                    R(3) = R(23);
                    gm_set_u32(R(1) + 8, R(0));
                    R(5) = R(30);
                    R(6) = R(31);
                    R(4) = R(1) + 8;
                    R(12) = gm_u32(R(23) + 0);
                    R(12) = gm_u32(R(12) + 80);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80247E80u; ppc_call_indirect(ctx, base, ctx->ctr);
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                    NV_R(25, 0);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(3), 0) == 0) {
                            break;
                        }
                    }
                    NV_R(25, 1);
                } while (0);
                R(5) = 0;
                R(4) = 0;
                for (;;) {
                    R(0) = gm_u32(R(28) + 16);
                    if (CMPU(R(5), R(0)) < 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(23) + 20);
                        R(0) = gm_u16(R(3) + R(4));
                        R(0) = R(0) & 0x8000u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(28) + 20);
                            gm_set_u16(R(3) + R(4), R(27));
                        }
                        R(4) = R(4) + 2;
                        R(5) = R(5) + 1;
                    } else {
                        break;
                    }
                }
            }
            NV_R(26, R(26) + 4);
            NV_R(24, R(24) + 1);
        } else {
            break;
        }
    }
    R(3) = R(28);
    R(4) = 4;
    R(5) = 1;
    BL(0x80247EF8u, hle_fn_80249C60);
    R(11) = R(1) + 64;
    R(3) = R(25);
    BL(0x80247F04u, __restore_gpr_entry_802DCDB0);
}

/* 0x80247F20: calls fn_80249C60; virtual calls; a 32-byte frame */
static void g3d_47f20(GM_CTX) {
    I2_FN(0x80247F20u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 24);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 28);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 52);
                ctx->ctr = R(12);
                ctx->lr = 0x80247F68u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(31, R(31) + 4);
            NV_R(30, R(30) + 1);
        } else {
            break;
        }
    }
    R(3) = 0x10000u;
    R(5) = 0;
    R(4) = R(3) - 32768;
    R(6) = 0;
    for (;;) {
        R(0) = gm_u32(R(29) + 16);
        if (CMPS(R(5), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(29) + 20);
            R(5) = R(5) + 1;
            gm_set_u16(R(3) + R(6), R(4));
            R(6) = R(6) + 2;
        } else {
            break;
        }
    }
    R(3) = R(29);
    R(4) = 4;
    R(5) = 0;
    BL(0x80247FBCu, hle_fn_80249C60);
}

/* 0x80247FE0: calls fn_80249C60; virtual calls; a 48-byte frame */
static void g3d_47fe0(GM_CTX) {
    I2_FN(0x80247FE0u);
    NV_R(31, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 24);
        if (CMPS(R(29), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(31) + 28);
            R(3) = gm_u32(R(3) + R(30));
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(26) + 0);
                R(5) = R(27);
                gm_set_u32(R(1) + 8, R(0));
                R(6) = R(28);
                R(4) = R(1) + 8;
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 84);
                ctx->ctr = R(12);
                ctx->lr = 0x80248044u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            NV_R(30, R(30) + 4);
            NV_R(29, R(29) + 1);
        } else {
            break;
        }
    }
    R(3) = 0x10000u;
    R(5) = 0;
    R(4) = R(3) - 32768;
    R(6) = 0;
    for (;;) {
        R(0) = gm_u32(R(31) + 16);
        if (CMPS(R(5), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(31) + 20);
            R(5) = R(5) + 1;
            gm_set_u16(R(3) + R(6), R(4));
            R(6) = R(6) + 2;
        } else {
            break;
        }
    }
    R(3) = R(31);
    R(4) = 4;
    R(5) = 0;
    BL(0x8024809Cu, hle_fn_80249C60);
    R(7) = 0;
    R(5) = 0;
    R(4) = 0;
    for (;;) {
        R(0) = gm_u32(R(31) + 24);
        if (CMPS(R(7), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(31) + 28);
            R(8) = gm_u32(R(3) + R(5));
            if (CMPS(R(8), 0) != 0) {
                R(9) = 0;
                R(6) = 0;
                for (;;) {
                    R(0) = gm_u32(R(31) + 16);
                    if (CMPU(R(9), R(0)) < 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(8) + 20);
                        R(0) = gm_u16(R(3) + R(6));
                        R(0) = R(0) & 0x8000u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(31) + 20);
                            gm_set_u16(R(3) + R(6), R(4));
                        }
                        R(6) = R(6) + 2;
                        R(9) = R(9) + 1;
                    } else {
                        break;
                    }
                }
            }
            R(5) = R(5) + 4;
            R(7) = R(7) + 1;
        } else {
            R(11) = R(1) + 48;
            return;
        }
    }
}

/* ================================================================== nw4r::g3d::AnmObjChrRes */

/* 0x80248D20: calls nw4r::g3d::ResAnmChr::GetAnmResult; virtual calls; a 48-byte frame */
static void g3d_48d20(GM_CTX) {
    I2_FN(0x80248D20u);
    LFS(0, F_0_E640);
    NV_R(29, R(3));
    LFS(1, R(3) + 28);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 28);
        LFS(1, F_1_9A08);
        LFS(0, R(3) + 24);
        FS(3, F(2) * F(1));
        R(12) = gm_u32(R(3) + 40);
        LFS(1, R(3) + 32);
        LFS(2, R(3) + 36);
        FS(3, F(0) + F(3));
        ctx->ctr = R(12);
        ctx->lr = 0x80248D7Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(R(29) + 48);
        STFS(R(29) + 24, 1);
        if (CMPS(R(0), 0) != 0) {
            F(31) = frsp(F(1));
            NV_R(31, 0);
            NV_R(30, 0);
            for (;;) {
                R(0) = gm_u32(R(29) + 16);
                if (CMPU(R(31), R(0)) < 0) {
                    GM_LOOP();
                    R(3) = gm_u32(R(29) + 20);
                    R(3) = gm_u16(R(3) + R(30));
                    R(0) = R(3) & 0x8000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(5) = R(3) & 0x3FFFu;
                        ctx->f[1].u = ctx->f[31].u;
                        R(0) = (int32_t)R(5) * 76;
                        R(4) = gm_u32(R(29) + 48);
                        R(3) = R(29) + 44;
                        R(4) = R(4) + R(0);
                        BL(0x80248DC8u, hle_GetAnmResult__Q34nw4r3g3d9ResAnmChrCFPQ34nw4r3g3d12ChrAnmResultUlf);
                    }
                    NV_R(30, R(30) + 2);
                    NV_R(31, R(31) + 1);
                } else {
                    return;
                }
            }
        }
    }
}

/* 0x80249110: calls nw4r::g3d::ResMdl::GetResNode, nw4r::g3d::ResMdl::GetResNodeNumEntries; a
 * 32-byte frame */
static void g3d_49110(GM_CTX) {
    I2_FN(0x80249110u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(4) + 0);
        R(4) = R(31);
        gm_set_u32(R(1) + 8, R(0));
        R(3) = R(1) + 8;
        BL(0x80249154u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
        R(0) = gm_u32(R(3) + 100);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(3) + R(0);
        }
        for (;;) {
            if (CMPS(R(4), 0) == 0) {
                GM_LOOP();
                R(0) = gm_u32(R(3) + 92);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = 0;
                } else {
                    R(3) = R(3) + R(0);
                }
                if (CMPS(R(3), 0) == 0) {
                    break;
                } else {
                    R(0) = gm_u32(R(3) + 100);
                    if (CMPS(R(0), 0) == 0) {
                        R(4) = 0;
                    } else {
                        R(4) = R(3) + R(0);
                    }
                }
            } else {
                break;
            }
        }
        if (CMPS(R(4), 0) == 0) {
            R(3) = R(1) + 8;
            BL(0x802491D4u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        } else {
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(3) = gm_u32(R(4) + 12);
            }
        }
        cr_cmp_u(ctx, 1, R(31), R(3));
        if (CR_BIT(ctx, 4)) {
            R(0) = R(3) - R(31);
            R(6) = R(3) - 8;
            if (CMPU(R(0), 0x8u) > 0) {
                if (!CR_BIT(ctx, 5)) {
                    R(0) = R(6) + 7;
                    R(4) = 0x10000u;
                    R(0) = R(0) - R(31);
                    R(7) = rotl32(R(31), 1) & 0xFFFFFFFEu;
                    R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                    R(5) = R(4) - 32768;
                    ctx->ctr = R(0);
                    if (CMPU(R(31), R(6)) < 0) {
                        for (;;) {
                            R(4) = gm_u32(R(30) + 20);
                            NV_R(31, R(31) + 8);
                            gm_set_u16(R(4) + R(7), R(5));
                            R(0) = gm_u32(R(30) + 20);
                            R(4) = R(0) + R(7);
                            gm_set_u16(R(4) + 2, R(5));
                            R(0) = gm_u32(R(30) + 20);
                            R(4) = R(0) + R(7);
                            gm_set_u16(R(4) + 4, R(5));
                            R(0) = gm_u32(R(30) + 20);
                            R(4) = R(0) + R(7);
                            gm_set_u16(R(4) + 6, R(5));
                            R(0) = gm_u32(R(30) + 20);
                            R(4) = R(0) + R(7);
                            gm_set_u16(R(4) + 8, R(5));
                            R(0) = gm_u32(R(30) + 20);
                            R(4) = R(0) + R(7);
                            gm_set_u16(R(4) + 10, R(5));
                            R(0) = gm_u32(R(30) + 20);
                            R(4) = R(0) + R(7);
                            gm_set_u16(R(4) + 12, R(5));
                            R(0) = gm_u32(R(30) + 20);
                            R(4) = R(0) + R(7);
                            R(7) = R(7) + 16;
                            gm_set_u16(R(4) + 14, R(5));
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            R(4) = 0x10000u;
            R(0) = R(3) - R(31);
            R(5) = rotl32(R(31), 1) & 0xFFFFFFFEu;
            R(4) = R(4) - 32768;
            ctx->ctr = R(0);
            if (CMPU(R(31), R(3)) < 0) {
                for (;;) {
                    R(3) = gm_u32(R(30) + 20);
                    gm_set_u16(R(3) + R(5), R(4));
                    R(5) = R(5) + 2;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        return;
                    }
                }
            }
        }
    } else {
        if (CMPS(R(6), 0) == 0) {
            R(3) = gm_u32(R(3) + 20);
            R(4) = 0x10000u;
            R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
            R(4) = R(4) - 32768;
            gm_set_u16(R(3) + R(0), R(4));
        }
    }
}

/* 0x80249420: a leaf */
static void g3d_49420(GM_CTX) {
    R(3) = GM_HA(D_802F8690);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8690;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8700);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8700;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F86F0);
            R(3) = D_802F86F0;
            R(0) = R(3) - R(0);
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80249470: virtual calls; a 16-byte frame */
static void g3d_49470(GM_CTX) {
    I2_FN(0x80249470u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8024948Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x802494A0: a leaf */
static void g3d_494a0(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_CHR_RES_TYPE_NAME);
    R(3) = NW4R_G3D_ANM_OBJ_CHR_RES_TYPE_NAME;
}

/* 0x80249580: a leaf */
static void g3d_49580(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_CHR_NODE_TYPE_NAME);
    R(0) = gm_u32(R(4) + 0);
    R(3) = NW4R_G3D_ANM_OBJ_CHR_NODE_TYPE_NAME;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8690);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8690;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F8700);
            R(3) = D_802F8700;
            if (CMPU(R(0), R(3)) != 0) {
                R(3) = GM_HA(D_802F86F0);
                R(3) = D_802F86F0;
                R(0) = R(3) - R(0);
                R(0) = cntlzw(R(0));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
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

/* 0x802495F0: virtual calls; a 16-byte frame */
static void g3d_495f0(GM_CTX) {
    I2_FN(0x802495F0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8024960Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80249620: a leaf */
static void g3d_49620(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_CHR_BLEND_TYPE_NAME);
    R(3) = NW4R_G3D_ANM_OBJ_CHR_BLEND_TYPE_NAME;
}

/* 0x802496A0: virtual calls; a 16-byte frame */
static void g3d_496a0(GM_CTX) {
    I2_FN(0x802496A0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802496BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x802496D0: a leaf */
static void g3d_496d0(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_ANM_OBJ_CHR_NODE_TYPE_NAME);
    R(3) = NW4R_G3D_ANM_OBJ_CHR_NODE_TYPE_NAME;
}

/* 0x802496E0: virtual calls; a 16-byte frame */
static void g3d_496e0(GM_CTX) {
    I2_FN(0x802496E0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802496FCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80249710: a leaf */
static void g3d_49710(GM_CTX) {
    R(3) = GM_HA(D_802F8690);
    R(3) = D_802F8690;
}

/* 0x80249720: a leaf */
static void g3d_49720(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(0) = gm_u16(R(3) + R(0));
    R(0) = R(0) & 0xC000u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80249740: virtual calls; a 80-byte frame */
static void g3d_49740(GM_CTX) {
    I2_FN(0x80249740u);
    R(12) = gm_u32(R(3) + 0);
    NV_R(28, R(3));
    NV_R(29, R(4));
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x8024976Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 36, R(3));
    R(3) = R(28);
    R(12) = gm_u32(R(28) + 0);
    R(12) = gm_u32(R(12) + 84);
    ctx->ctr = R(12);
    ctx->lr = 0x80249784u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 32, R(3));
    R(3) = R(28);
    R(12) = gm_u32(R(28) + 0);
    R(12) = gm_u32(R(12) + 88);
    ctx->ctr = R(12);
    ctx->lr = 0x8024979Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u32(R(1) + 36);
    gm_set_u32(R(1) + 28, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u16(R(29) + 2);
        R(3) = R(1) + 36;
        gm_set_u32(R(1) + 24, R(4));
        if (CMPU(R(4), R(0)) < 0) {
            R(3) = R(1) + 24;
        }
        NV_R(27, gm_u32(R(3) + 0));
        NV_R(31, 0);
        NV_R(30, 0);
        for (;;) {
            if (CMPU(R(31), R(27)) < 0) {
                GM_LOOP();
                do {
                    R(0) = gm_u16(R(29) + 2);
                    if (CMPS(R(31), R(0)) < 0) {
                        if (CMPS(R(31), 0) >= 0) {
                            R(0) = gm_u32(R(29) + 12);
                            R(0) = R(0) + R(30);
                            break;
                        }
                    }
                    R(0) = 0;
                } while (0);
                gm_set_u32(R(1) + 40, R(29));
                R(3) = R(28);
                R(5) = R(31);
                R(4) = R(1) + 40;
                gm_set_u32(R(1) + 44, R(0));
                R(12) = gm_u32(R(28) + 0);
                R(12) = gm_u32(R(12) + 100);
                ctx->ctr = R(12);
                ctx->lr = 0x8024981Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                NV_R(31, R(31) + 1);
                NV_R(30, R(30) + 12);
            } else {
                break;
            }
        }
    }
    R(0) = gm_u32(R(1) + 32);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u16(R(29) + 0);
        R(3) = R(1) + 32;
        NV_R(27, gm_u32(R(29) + 8));
        cr_cmp_u(ctx, 0, R(4), R(0));
        gm_set_u32(R(1) + 20, R(4));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(1) + 20;
        }
        NV_R(30, gm_u32(R(3) + 0));
        NV_R(31, 0);
        for (;;) {
            if (CMPU(R(31), R(30)) < 0) {
                GM_LOOP();
                R(12) = gm_u32(R(28) + 0);
                R(4) = R(28);
                R(5) = R(31);
                R(3) = R(1) + 8;
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                ctx->lr = 0x8024987Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = gm_u32(R(1) + 8);
                NV_R(31, R(31) + 1);
                gm_set_u32(R(27) + 0, R(0));
                NV_R(27, R(27) + 4);
            } else {
                break;
            }
        }
    }
    NV_R(27, gm_u32(R(1) + 28));
    if (CMPS(R(27), 0) != 0) {
        NV_R(31, gm_u32(R(29) + 4));
        R(3) = R(28);
        NV_R(29, gm_u16(R(29) + 0));
        gm_set_u32(R(1) + 16, R(29));
        R(12) = gm_u32(R(28) + 0);
        R(12) = gm_u32(R(12) + 68);
        ctx->ctr = R(12);
        ctx->lr = 0x802498C0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(4) = gm_u32(R(1) + 28);
        R(0) = R(27) + R(3);
        gm_set_u32(R(1) + 12, R(0));
        R(3) = R(1) + 28;
        if (CMPU(R(29), R(4)) < 0) {
            R(3) = R(1) + 16;
        }
        cr_cmp_u(ctx, 0, R(29), R(0));
        NV_R(30, gm_u32(R(3) + 0));
        R(3) = R(1) + 12;
        if (CR_BIT(ctx, 0)) {
            R(3) = R(1) + 16;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        NV_R(29, gm_u32(R(3) + 0));
        R(5) = 0;
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(30), 0x8u);
            R(3) = R(30) - 8;
            if (CR_BIT(ctx, 1)) {
                R(0) = R(3) + 7;
                R(4) = R(31);
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                ctx->ctr = R(0);
                if (CMPU(R(3), 0x0u) > 0) {
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        R(5) = R(5) + 8;
                        R(0) = R(0) & 0xFFFFFFFBu;
                        gm_set_u32(R(4) + 0, R(0));
                        R(0) = gm_u32(R(4) + 68);
                        R(0) = R(0) & 0xFFFFFFFBu;
                        gm_set_u32(R(4) + 68, R(0));
                        R(0) = gm_u32(R(4) + 136);
                        R(0) = R(0) & 0xFFFFFFFBu;
                        gm_set_u32(R(4) + 136, R(0));
                        R(0) = gm_u32(R(4) + 204);
                        R(0) = R(0) & 0xFFFFFFFBu;
                        gm_set_u32(R(4) + 204, R(0));
                        R(0) = gm_u32(R(4) + 272);
                        R(0) = R(0) & 0xFFFFFFFBu;
                        gm_set_u32(R(4) + 272, R(0));
                        R(0) = gm_u32(R(4) + 340);
                        R(0) = R(0) & 0xFFFFFFFBu;
                        gm_set_u32(R(4) + 340, R(0));
                        R(0) = gm_u32(R(4) + 408);
                        R(0) = R(0) & 0xFFFFFFFBu;
                        gm_set_u32(R(4) + 408, R(0));
                        R(0) = gm_u32(R(4) + 476);
                        R(0) = R(0) & 0xFFFFFFFBu;
                        gm_set_u32(R(4) + 476, R(0));
                        R(4) = R(4) + 544;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                }
            }
            R(3) = (int32_t)R(5) * 68;
            R(0) = R(30) - R(5);
            R(3) = R(31) + R(3);
            ctx->ctr = R(0);
            if (CMPU(R(5), R(30)) < 0) {
                for (;;) {
                    R(0) = gm_u32(R(3) + 0);
                    R(0) = R(0) & 0xFFFFFFFBu;
                    gm_set_u32(R(3) + 0, R(0));
                    R(3) = R(3) + 68;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                }
            }
        }
        NV_R(27, R(31));
        NV_R(26, 0);
        for (;;) {
            if (CMPU(R(26), R(30)) < 0) {
                GM_LOOP();
                R(0) = gm_u32(R(27) + 0);
                NV_R(25, 0);
                R(0) = R(0) & 0x4u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(28) + 0);
                    R(3) = R(28);
                    R(4) = R(26);
                    R(12) = gm_u32(R(12) + 124);
                    ctx->ctr = R(12);
                    ctx->lr = 0x802499F0u; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 0) != 0) {
                        R(12) = gm_u32(R(28) + 0);
                        R(3) = R(28);
                        R(4) = R(26);
                        R(12) = gm_u32(R(12) + 120);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80249A10u; ppc_call_indirect(ctx, base, ctx->ctr);
                        if (CMPU(R(3), R(29)) < 0) {
                            R(0) = (int32_t)R(3) * 68;
                            NV_R(25, R(31) + R(0));
                        }
                    }
                    R(12) = gm_u32(R(28) + 0);
                    R(3) = R(28);
                    R(4) = R(27);
                    R(5) = R(25);
                    R(12) = gm_u32(R(12) + 108);
                    R(6) = R(26);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80249A40u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
                NV_R(27, R(27) + 68);
                NV_R(26, R(26) + 1);
            } else {
                R(11) = R(1) + 80;
                return;
            }
        }
    }
    R(11) = R(1) + 80;
}

/* ================================================================== nw4r::g3d::G3dObj */

/* 0x80249BA0: virtual calls; a 16-byte frame */
static void g3d_49ba0(GM_CTX) {
    I2_FN(0x80249BA0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80249BBCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80249BD0: a leaf */
static void g3d_49bd0(GM_CTX) {
    R(3) = GM_HA(D_802F86F0);
    R(3) = D_802F86F0;
}

/* ================================================================== nw4r::g3d::AnmObj */

/* 0x80249D30: a leaf */
static void g3d_49d30(GM_CTX) {
    R(5) = GM_HA(D_CC008000);
    R(6) = 97;
    gm_set_u8(D_CC008000, R(6));
    R(4) = GM_HA(D_FE00C000);
    R(0) = D_FE00C000;
    gm_set_u32(D_CC008000, R(0));
    R(4) = D_8042E660;
    R(0) = gm_u8(R(4) + R(3));
    gm_set_u8(D_CC008000, R(6));
    R(0) = rotl32(R(0), 14) & 0xFFFFC000u;
    gm_set_u32(D_CC008000, R(0));
}

/* 0x80249DD0: a leaf (by use: an indirect texture matrix - the 2x3 floats at r4 - scaled by powers of
 * two until its largest entry is in [0.5, 1) or the exponent reaches its limit (46 up, -17 down),
 * then written into the GX FIFO as the three BP registers of matrix r3 (0x61 commands: s1.10 fixed
 * point, two bits of the exponent in each) - what GXSetIndTexMtx does, inlined for the display
 * list); a 64-byte frame for the fctiw conversions, made after its first loads - written by hand
 * (the converter refuses the late frame; the frame is made first here: the loads before it don't
 * touch the stack) */
#define G3D_IND_F_ONE        0x8042E664u   /* 1.0 (the upper bound: scale down while an entry is >= it) */
#define G3D_IND_F_HALF       0x8042E668u   /* 0.5 (the lower bound: scale up while every entry is below it) */
#define G3D_IND_F_TWO        0x8042E66Cu   /* 2.0 */
#define G3D_IND_F_FIXED      0x8042E670u   /* 1024.0 (s1.10) */
#define G3D_IND_EXP_MAX      46            /* (the exponent's bounds, by use: biased by 17 in the command) */
#define G3D_IND_EXP_MIN      (-17)
#define G3D_IND_EXP_BIAS     17
#define G3D_IND_BP_MTXA      6             /* (BP 0x06 + 3 * matrix: the matrix's first register) */
#define G3D_IND_BP_MTXB      7
#define G3D_IND_BP_MTXC      8
#define G3D_GX_FIFO          0xCC008000u   /* (the write-gather pipe) */
#define G3D_GX_CMD_BP        0x61          /* (a BP register load) */
/* any of |m00| (f4) and |m01..m12| (f9-f13) >= f[thr]: cror eq = gt | eq per compare, CR0 as the
   original leaves it */
static int g3d_ind_any_ge(GM_CTX, int thr) {
    static const int regs[6] = { 4, 9, 10, 11, 12, 13 };
    for (int i = 0; i < 6; i++) {
        cr_fcmp(ctx, 0, F(regs[i]), F(thr));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) return 1;
    }
    return 0;
}
/* every one of them < f[thr] (CR0 from the last compare made) */
static int g3d_ind_all_lt(GM_CTX, int thr) {
    static const int regs[6] = { 4, 9, 10, 11, 12, 13 };
    for (int i = 0; i < 6; i++) {
        cr_fcmp(ctx, 0, F(regs[i]), F(thr));
        if (!CR_BIT(ctx, 0)) return 0;
    }
    return 1;
}
/* the six entries (f2, f3, f5, f6, f7, f8) and their magnitudes (f4, f9-f13) times f[k] */
static void g3d_ind_scale(GM_CTX, int k) {
    static const int regs[12] = { 4, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13 };
    for (int i = 0; i < 12; i++) FS(regs[i], F(regs[i]) * F(k));
}
static void g3d_49dd0(GM_CTX) {
    GM_FRAME(64);
    LFS(2, R(4) + 0);
    R(5) = 0;
    LFS(3, R(4) + 4);
    ctx->f[4].u = ctx->f[2].u & ~0x8000000000000000ull;       /* fabs */
    LFS(0, G3D_IND_F_ONE);
    LFS(5, R(4) + 8);
    ctx->f[9].u = ctx->f[3].u & ~0x8000000000000000ull;
    LFS(6, R(4) + 16);
    LFS(7, R(4) + 20);
    LFS(8, R(4) + 24);
    ctx->f[10].u = ctx->f[5].u & ~0x8000000000000000ull;
    ctx->f[11].u = ctx->f[6].u & ~0x8000000000000000ull;
    ctx->f[12].u = ctx->f[7].u & ~0x8000000000000000ull;
    ctx->f[13].u = ctx->f[8].u & ~0x8000000000000000ull;
    if (g3d_ind_any_ge(GM_PASS, 0)) {
        /* too big: halve while the exponent is below its maximum */
        LFS(1, G3D_IND_F_HALF);
        LFS(0, G3D_IND_F_ONE);
        for (;;) {
            R(0) = (uint32_t)(int8_t)R(5);
            cr_cmp_s(ctx, 0, (int32_t)R(0), G3D_IND_EXP_MAX);
            if (!CR_BIT(ctx, 0)) break;
            g3d_ind_scale(GM_PASS, 1);
            R(5) = R(5) + 1;
            if (!g3d_ind_any_ge(GM_PASS, 0)) break;
            GM_LOOP();
        }
    } else {
        /* small: double while every entry stays below 0.5 */
        LFS(1, G3D_IND_F_HALF);
        if (g3d_ind_all_lt(GM_PASS, 1)) {
            LFS(0, G3D_IND_F_TWO);
            for (;;) {
                g3d_ind_scale(GM_PASS, 0);
                R(5) = R(5) - 1;
                if (!g3d_ind_all_lt(GM_PASS, 1)) break;
                R(0) = (uint32_t)(int8_t)R(5);
                cr_cmp_s(ctx, 0, (int32_t)R(0), G3D_IND_EXP_MIN);
                if (!CR_BIT(ctx, 1)) break;
                GM_LOOP();
            }
        }
    }
    /* the three commands: each column pair as s1.10 through the frame (fctiw, stfd, lwz) */
    LFS(4, G3D_IND_F_FIXED);
    R(9) = R(5) + G3D_IND_EXP_BIAS;
    R(0) = R(3) + G3D_IND_BP_MTXA;
    R(4) = R(3) + G3D_IND_BP_MTXB;
    FS(2, F(4) * F(2));
    R(6) = rotl32(R(9), 22) & 0xC00000u;
    FS(0, F(4) * F(6));
    R(7) = GM_HA(G3D_GX_FIFO);
    FS(1, F(4) * F(3));
    R(8) = G3D_GX_CMD_BP;
    ctx->f[3].u = fctiw_bits(F(2), 1);
    R(6) = (rotl32(R(0), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    ctx->f[2].u = fctiw_bits(F(0), 1);
    gm_set_u8(G3D_GX_FIFO, R(8));
    FS(0, F(4) * F(7));
    R(3) = R(3) + G3D_IND_BP_MTXC;
    st64(base, R(1) + 8, ctx->f[3].u);
    ctx->f[3].u = fctiw_bits(F(1), 1);
    FS(1, F(4) * F(5));
    st64(base, R(1) + 16, ctx->f[2].u);
    ctx->f[2].u = fctiw_bits(F(0), 1);
    FS(0, F(4) * F(8));
    R(5) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 20);
    ctx->f[1].u = fctiw_bits(F(1), 1);
    st64(base, R(1) + 24, ctx->f[3].u);
    R(0) = rotl32(R(0), 11) & 0x3FF800u;
    R(0) = (R(5) & 0x7FFu) | (R(0) & ~0x7FFu);
    ctx->f[0].u = fctiw_bits(F(0), 1);
    R(0) = R(6) | R(0);
    gm_set_u32(G3D_GX_FIFO, R(0));                             /* matrix column A: m00, m10 */
    R(6) = rotl32(R(9), 20) & 0xC00000u;
    R(6) = (rotl32(R(4), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    R(4) = gm_u32(R(1) + 28);
    st64(base, R(1) + 32, ctx->f[2].u);
    R(0) = gm_u32(R(1) + 36);
    gm_set_u8(G3D_GX_FIFO, R(8));
    R(5) = rotl32(R(0), 11) & 0x3FF800u;
    R(5) = (R(4) & 0x7FFu) | (R(5) & ~0x7FFu);
    st64(base, R(1) + 48, ctx->f[0].u);
    R(5) = R(6) | R(5);
    R(4) = rotl32(R(9), 18) & 0xC00000u;
    gm_set_u32(G3D_GX_FIFO, R(5));                             /* column B: m01, m11 */
    R(4) = (rotl32(R(3), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
    R(0) = gm_u32(R(1) + 52);
    st64(base, R(1) + 40, ctx->f[1].u);
    R(0) = rotl32(R(0), 11) & 0x3FF800u;
    R(3) = gm_u32(R(1) + 44);
    gm_set_u8(G3D_GX_FIFO, R(8));
    R(0) = (R(3) & 0x7FFu) | (R(0) & ~0x7FFu);
    R(0) = R(4) | R(0);
    gm_set_u32(G3D_GX_FIFO, R(0));                             /* column C: m02, m12 */
}

/* 0x8024A3A0: a leaf */
static void g3d_4a3a0(GM_CTX) {
    R(0) = gm_u32(D_8042ACA4);
    R(4) = 0;
    if (CMPU(R(3), R(0)) < 0) {
        R(4) = GM_HA(D_803DEE00);
        R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
        R(4) = D_803DEE00;
        R(4) = R(4) + R(0);
    }
    R(3) = R(4);
}

/* 0x8024ABD0: calls PSMTXInverse, fn_8025F6B0, fn_8025F690, fn_80238420, PSVECSquareDistance,
 * PSMTXCopy, PSVECNormalize, PSVECCrossProduct, PSMTXConcat; a 144-byte frame */
static void g3d_4abd0(GM_CTX) {
    I2_FN(0x8024ABD0u);
    int brk_8024adb8 = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, GM_HA(D_803E29B4));
        R(4) = D_803E29B4;
        R(0) = gm_u16(D_803E29B4);
        R(3) = gm_u16(R(4) + 2);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        R(0) = (int32_t)R(3) * 48;
        R(3) = R(4) + R(0);
        R(3) = R(3) + 52;
        LFS(2, R(3) + 32);
        LFS(1, R(3) + 36);
        LFS(0, R(3) + 40);
        ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(1) + 80, 2);
        STFS(R(1) + 84, 1);
        STFS(R(1) + 88, 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = R(4) + 4;
            BL(0x8024AC50u, PSMTXInverse_801C07A0);
            R(0) = gm_u16(R(31) + 10676);
            R(0) = R(0) | 0x1u;
            gm_set_u16(R(31) + 10676, R(0));
        }
        do {
            R(0) = R(30) & 0xFFu;
            R(3) = GM_HA(D_803E29B4);
            cr_cmp_u(ctx, 0, R(0), 0x7Fu);
            R(3) = D_803E29B4;
            NV_R(31, R(3) + 4);
            if (!CR_BIT(ctx, 1)) {
                R(4) = (uint32_t)(int8_t)R(30);
                if (CMPU(R(4), 0x7Fu) > 0) {
                    R(3) = 0;
                } else {
                    R(0) = (int32_t)R(4) * 68;
                    R(3) = GM_HA(D_803DFF88);
                    R(3) = D_803DFF88;
                    R(3) = R(3) + R(0);
                    R(3) = R(3) + 44;
                }
                R(0) = gm_u32(R(3) + 0);
                R(0) = R(0) & 0x4u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (CMPU(R(4), 0x7Fu) > 0) {
                        NV_R(29, 0);
                    } else {
                        R(0) = (uint32_t)(int8_t)R(30);
                        R(3) = GM_HA(D_803DFF88);
                        R(0) = (int32_t)R(0) * 68;
                        R(3) = D_803DFF88;
                        R(3) = R(3) + R(0);
                        NV_R(29, R(3) + 44);
                    }
                    R(3) = R(29);
                    R(4) = R(1) + 68;
                    BL(0x8024ACDCu, hle_fn_8025F6B0);
                    R(4) = gm_u32(R(29) + 0);
                    R(3) = 0;
                    R(0) = R(4) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = R(4) & 0x2u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 1;
                        }
                    }
                    do {
                        do {
                            if (CMPS(R(3), 0) == 0) {
                                LFS(1, F_0_E684);
                                LFS(0, R(1) + 68);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 2)) {
                                    LFS(0, R(1) + 72);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (CR_BIT(ctx, 2)) {
                                        LFS(0, R(1) + 76);
                                        cr_fcmp(ctx, 0, F(1), F(0));
                                        if (CR_BIT(ctx, 2)) {
                                            break;
                                        }
                                    }
                                }
                                R(3) = R(1) + 68;
                                R(4) = R(31);
                                R(5) = R(3);
                                BL(0x8024ADB8u, hle_fn_80238420);
                                brk_8024adb8 = 1;
                                break;
                            }
                        } while (0);
                        if (brk_8024adb8) break;
                        R(3) = R(29);
                        R(4) = R(1) + 68;
                        BL(0x8024AD34u, hle_fn_8025F690);
                        R(3) = R(1) + 68;
                        R(4) = R(31);
                        R(5) = R(3);
                        BL(0x8024AD44u, hle_fn_80238420);
                        LFS(0, R(1) + 68);
                        LFS(2, R(1) + 76);
                        ctx->f[3].u = ctx->f[0].u ^ 0x8000000000000000ull;
                        LFS(1, R(1) + 72);
                        ctx->f[4].u = ctx->f[2].u ^ 0x8000000000000000ull;
                        LFS(0, F_0_E684);
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        STFS(R(1) + 20, 3);
                        F(3) = frsp(F(3));
                        STFS(R(1) + 24, 1);
                        F(2) = frsp(F(1));
                        F(1) = frsp(F(4));
                        STFS(R(1) + 28, 4);
                        cr_fcmp(ctx, 0, F(0), F(3));
                        STFS(R(1) + 68, 3);
                        STFS(R(1) + 72, 2);
                        STFS(R(1) + 76, 1);
                        if (CR_BIT(ctx, 2)) {
                            cr_fcmp(ctx, 0, F(0), F(2));
                            if (CR_BIT(ctx, 2)) {
                                cr_fcmp(ctx, 0, F(0), F(1));
                                if (CR_BIT(ctx, 2)) {
                                    LFS(0, F_M1);
                                    STFS(R(1) + 72, 0);
                                }
                            }
                        }
                    } while (0);
                    brk_8024adb8 = 0;
                    R(0) = gm_u32(R(29) + 0);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, R(1) + 76);
                        LFS(1, R(1) + 72);
                        ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
                        LFS(0, R(1) + 68);
                        ctx->f[3].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        ctx->f[4].u = ctx->f[0].u ^ 0x8000000000000000ull;
                        STFS(R(1) + 16, 2);
                        F(0) = frsp(F(2));
                        F(1) = frsp(F(3));
                        STFS(R(1) + 8, 4);
                        F(2) = frsp(F(4));
                        STFS(R(1) + 12, 3);
                        STFS(R(1) + 104, 2);
                        STFS(R(1) + 108, 1);
                        STFS(R(1) + 112, 0);
                    } else {
                        R(3) = R(1) + 80;
                        R(4) = R(1) + 68;
                        R(5) = R(1) + 104;
                        BL(0x8024ADD4u, PSVECSquareDistance_801C1570);
                    }
                    LFS(1, R(1) + 104);
                    LFS(0, F_1EM06);
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, R(1) + 112);
                        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            LFS(1, F_0_E684);
                            LFS(0, R(1) + 108);
                            STFS(R(1) + 96, 1);
                            cr_fcmp(ctx, 0, F(0), F(1));
                            STFS(R(1) + 92, 1);
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (!CR_BIT(ctx, 2)) {
                                LFS(0, F_1_E690);
                                STFS(R(1) + 100, 0);
                                break;
                            } else {
                                LFS(0, F_M1);
                                STFS(R(1) + 100, 0);
                                break;
                            }
                        }
                    }
                    LFS(1, F_0_E684);
                    LFS(0, F_1_E690);
                    STFS(R(1) + 100, 1);
                    STFS(R(1) + 92, 1);
                    STFS(R(1) + 96, 0);
                    break;
                }
            }
            R(0) = R(29) & 0xFFu;
            if (CMPU(R(0), 0x1Fu) > 0) {
                R(3) = GM_HA(D_803E29B4);
                R(4) = R(28);
                R(3) = D_803E29B4;
                R(0) = gm_u16(R(3) + 2);
                R(0) = (int32_t)R(0) * 48;
                R(3) = R(3) + R(0);
                R(3) = R(3) + 5172;
                BL(0x8024AF28u, PSMTXCopy_801C0500);
                return;
            } else {
                R(0) = (uint32_t)(int8_t)R(29);
                if (CMPU(R(0), 0x1Fu) > 0) {
                    R(6) = 0;
                } else {
                    R(0) = (int32_t)R(0) * 48;
                    R(3) = GM_HA(D_803E29B4);
                    R(3) = D_803E29B4;
                    R(3) = R(3) + R(0);
                    R(6) = R(3) + 52;
                }
                LFS(0, R(6) + 16);
                R(3) = R(1) + 80;
                STFS(R(1) + 92, 0);
                R(4) = R(1) + 56;
                R(5) = R(1) + 104;
                LFS(0, R(6) + 20);
                STFS(R(1) + 96, 0);
                LFS(0, R(6) + 24);
                STFS(R(1) + 100, 0);
                LFS(2, R(6) + 40);
                LFS(1, R(6) + 36);
                LFS(0, R(6) + 32);
                ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                STFS(R(1) + 64, 2);
                STFS(R(1) + 56, 0);
                STFS(R(1) + 60, 1);
                BL(0x8024AF04u, PSVECSquareDistance_801C1570);
            }
        } while (0);
        R(3) = R(1) + 104;
        R(4) = R(3);
        BL(0x8024AF38u, PSVECNormalize_801C1470);
        R(3) = R(1) + 92;
        R(4) = R(1) + 104;
        R(5) = R(1) + 44;
        BL(0x8024AF48u, PSVECCrossProduct_801C1530);
        R(3) = R(1) + 44;
        R(4) = R(3);
        BL(0x8024AF54u, PSVECNormalize_801C1470);
        R(3) = R(1) + 104;
        R(4) = R(1) + 44;
        R(5) = R(1) + 32;
        BL(0x8024AF64u, PSVECCrossProduct_801C1530);
        LFS(0, R(1) + 44);
        R(3) = R(28);
        STFS(R(28) + 0, 0);
        R(4) = R(31);
        R(5) = R(28);
        LFS(0, R(1) + 48);
        STFS(R(28) + 4, 0);
        LFS(0, R(1) + 52);
        STFS(R(28) + 8, 0);
        LFS(0, R(1) + 32);
        STFS(R(28) + 16, 0);
        LFS(0, R(1) + 36);
        STFS(R(28) + 20, 0);
        LFS(0, R(1) + 40);
        STFS(R(28) + 24, 0);
        LFS(0, R(1) + 104);
        STFS(R(28) + 32, 0);
        LFS(0, R(1) + 108);
        STFS(R(28) + 36, 0);
        LFS(0, R(1) + 112);
        STFS(R(28) + 40, 0);
        BL(0x8024AFBCu, PSMTXConcat_801C0540);
        LFS(0, F_0_E684);
        R(3) = GM_HA(D_803E29B4);
        STFS(R(28) + 44, 0);
        R(3) = D_803E29B4;
        R(4) = R(28);
        R(5) = R(28);
        STFS(R(28) + 28, 0);
        STFS(R(28) + 12, 0);
        R(0) = gm_u16(R(3) + 2);
        R(0) = (int32_t)R(0) * 48;
        R(3) = R(3) + R(0);
        R(3) = R(3) + 5172;
        BL(0x8024AFF0u, PSMTXConcat_801C0540);
    }
}

/* 0x8024B010: calls PSMTXIdentity */
static void g3d_4b010(GM_CTX) {
    if (CMPS(R(3), 0) != 0) {
        PSMTXIdentity_801C04D0(ctx, base);
    }
}

/* 0x8024B020: calls fn_80249DD0; a 16-byte frame */
static void g3d_4b020(GM_CTX) {
    I2_FN(0x8024B020u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 0);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31) + 4;
        R(3) = 0;
        BL(0x8024B04Cu, hle_fn_80249DD0);
    }
    R(0) = gm_u32(R(31) + 0);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31) + 52;
        R(3) = 3;
        BL(0x8024B064u, hle_fn_80249DD0);
    }
    R(0) = gm_u32(R(31) + 0);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31) + 100;
        R(3) = 6;
        BL(0x8024B07Cu, hle_fn_80249DD0);
    }
}

/* 0x8024B090: calls __dl__FPv; a 16-byte frame */
static void g3d_4b090(GM_CTX) {
    I2_FN(0x8024B090u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8024B0B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8024C0E0: calls fn_8023D5B0, fn_8023D5F0, fn_80249DD0; virtual calls; a 176-byte frame */
static void g3d_4c0e0(GM_CTX) {
    I2_FN(0x8024C0E0u);
    R(0) = gm_u32(R(3) + 0);
    NV_R(31, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(1) + 12, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(9) = GM_HA(D_803DEF40);
            R(8) = D_803DEF40;
            R(3) = gm_u32(R(8) + 8);
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x3u;
                if (CMPU(R(0), 0x2u) == 0) {
                    R(5) = gm_u32(R(8) + 4);
                    R(3) = GM_HA(D_FE07FC3F);
                    R(7) = GM_HA(D_CC008000);
                    R(4) = 97;
                    gm_set_u8(D_CC008000, R(4));
                    R(0) = D_FE07FC3F;
                    R(3) = D_8042E680;
                    gm_set_u32(D_CC008000, R(0));
                    R(0) = gm_u8(R(3) + R(5));
                    gm_set_u8(D_CC008000, R(4));
                    R(5) = rotl32(R(0), 14) & 0xFFFFC000u;
                    R(3) = gm_u8(R(8) + 2);
                    R(0) = gm_u8(R(8) + 1);
                    R(4) = R(3) - 1;
                    R(6) = gm_u8(R(8) + 3);
                    R(3) = gm_u8(R(9) - 4288);
                    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                    R(6) = rotl32(R(6), 16) & 0xFFFF0000u;
                    R(4) = rotl32(R(4), 10) & 0xFFFFFC00u;
                    R(0) = R(3) |R(0);
                    R(3) = R(6) |R(5);
                    R(0) = R(4) |R(0);
                    R(0) = R(3) |R(0);
                    gm_set_u32(D_CC008000, R(0));
                    R(0) = gm_u32(R(8) + 8);
                    R(0) = R(0) | 0x1u;
                    gm_set_u32(R(8) + 8, R(0));
                }
            }
            R(4) = GM_HA(D_803DEF40);
            R(5) = gm_u8(D_8042ACB0);
            R(4) = D_803DEF40;
            R(0) = 0;
            gm_set_u8(D_8042ACB0, R(0));
            R(3) = R(1) + 12;
            R(4) = gm_u8(R(4) + 3);
            BL(0x8024C1BCu, hle_fn_8023D5B0);
        }
        R(3) = gm_u32(R(30) + 0);
        R(0) = 0;
        gm_set_u32(R(1) + 8, R(3));
        R(3) = R(1) + 8;
        R(5) = R(1) + 20;
        R(4) = 1;
        gm_set_u32(R(1) + 16, R(0));
        BL(0x8024C1DCu, hle_fn_8023D5F0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(1) + 16);
            R(0) = R(0) | 0x1u;
            gm_set_u32(R(1) + 16, R(0));
        }
        R(3) = R(1) + 8;
        R(5) = R(1) + 68;
        R(4) = 2;
        BL(0x8024C200u, hle_fn_8023D5F0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(1) + 16);
            R(0) = R(0) | 0x2u;
            gm_set_u32(R(1) + 16, R(0));
        }
        R(3) = R(1) + 8;
        R(5) = R(1) + 116;
        R(4) = 3;
        BL(0x8024C224u, hle_fn_8023D5F0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(1) + 16);
            R(0) = R(0) | 0x4u;
            gm_set_u32(R(1) + 16, R(0));
        }
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(4) = R(1) + 16;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x8024C250u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(R(1) + 16);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(1) + 20;
            R(3) = 0;
            BL(0x8024C268u, hle_fn_80249DD0);
        }
        R(0) = gm_u32(R(1) + 16);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(1) + 68;
            R(3) = 3;
            BL(0x8024C280u, hle_fn_80249DD0);
        }
        R(0) = gm_u32(R(1) + 16);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(1) + 116;
            R(3) = 6;
            BL(0x8024C298u, hle_fn_80249DD0);
        }
    }
}

/* 0x8024D140: calls fn_80242840; a 16-byte frame */
static void g3d_4d140(GM_CTX) {
    I2_FN(0x8024D140u);
    R(4) = GM_HA(D_803DF170);
    R(5) = R(3);
    R(4) = D_803DF170;
    R(4) = gm_u32(R(4) + 4);
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u8(D_8042ACC0);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(D_8042ACC0, R(0));
        }
        R(4) = GM_HA(D_803DF170);
        R(3) = GM_HA(D_803E44C0);
        R(4) = gm_u32(D_803DF170);
        R(3) = D_803E44C0;
        if (CMPS(R(4), 0) == 0) {
            R(4) = 0;
        } else {
            R(0) = (int32_t)R(5) * 48;
            R(4) = R(4) + R(0);
        }
        BL(0x8024D1B0u, hle_fn_80242840);
        R(3) = GM_HA(D_803E44C0);
        R(3) = D_803E44C0;
    } else {
        R(0) = (int32_t)R(3) * 36;
        R(3) = R(4) + R(0);
    }
}

/* 0x8024D1D0: calls __dl__FPv; a 16-byte frame */
static void g3d_4d1d0(GM_CTX) {
    I2_FN(0x8024D1D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8024D1F8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8024D210: a leaf */
static void g3d_4d210(GM_CTX) {
    R(3) = gm_u32(D_80429A14);
}

/* 0x8024D390: a leaf */
static void g3d_4d390(GM_CTX) {
    if (CMPU(R(3), 0x7Fu) > 0) {
        R(3) = 0;
    } else {
        R(0) = (int32_t)R(3) * 68;
        R(3) = GM_HA(D_803DFF88);
        R(3) = D_803DFF88;
        R(3) = R(3) + R(0);
        R(3) = R(3) + 44;
    }
}

/* 0x8024D4D0: a leaf */
static void g3d_4d4d0(GM_CTX) {
    R(3) = GM_HA(D_803E29B4);
    R(3) = D_803E29B4;
    R(0) = gm_u16(R(3) + 2);
    R(0) = (int32_t)R(0) * 48;
    R(3) = R(3) + R(0);
    R(3) = R(3) + 52;
}

/* ================================================================== nw4r::g3d::G3DState */

/* 0x8024D750: calls PSVECNormalize, PSMTXConcat, fn_80238110; a 48-byte frame */
static void g3d_4d750(GM_CTX) {
    I2_FN(0x8024D750u);
    R(8) = R(4) - 1;
    cr_cmp_u(ctx, 0, R(8), 0x2u);
    NV_R(29, R(6));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 1)) {
        if (CMPS(R(7), 0) != 0) {
            if (CMPS(R(7), 3) != 0) {
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                R(4) = R(3) + R(8);
                R(0) = 1;
                gm_set_u8(R(4) + 4, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = (int32_t)R(8) * 48;
                    R(3) = R(3) + R(0);
                    R(3) = R(3) + 8;
                    BL(0x8024D88Cu, hle_fn_80238110);
                } else {
                    LFS(0, R(5) + 0);
                    NV_R(30, (int32_t)R(8) * 48);
                    LFS(1, F_0_5_E694);
                    cr_cmp_s(ctx, 0, (int32_t)R(7), 2);
                    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                    R(3) = R(3) + R(30);
                    NV_R(31, R(3) + 8);
                    FS(0, F(1) * F(0));
                    STFS(R(3) + 8, 0);
                    LFS(0, R(5) + 4);
                    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                    FS(0, F(1) * F(0));
                    STFS(R(3) + 12, 0);
                    LFS(0, R(5) + 8);
                    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                    FS(0, F(1) * F(0));
                    STFS(R(3) + 16, 0);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, F_0_E684);
                        STFS(R(3) + 32, 0);
                        STFS(R(3) + 28, 0);
                        STFS(R(3) + 24, 0);
                    } else {
                        LFS(1, R(5) + 8);
                        R(3) = R(1) + 8;
                        LFS(0, F_1_E690);
                        R(4) = R(3);
                        LFS(3, R(5) + 4);
                        LFS(2, R(5) + 0);
                        FS(0, F(1) - F(0));
                        STFS(R(1) + 8, 2);
                        STFS(R(1) + 12, 3);
                        STFS(R(1) + 16, 0);
                        BL(0x8024D818u, PSVECNormalize_801C1470);
                        LFS(0, R(1) + 8);
                        R(3) = R(28) + R(30);
                        LFS(1, F_0_5_E694);
                        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                        FS(0, F(1) * F(0));
                        STFS(R(3) + 24, 0);
                        LFS(0, R(1) + 12);
                        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                        FS(0, F(1) * F(0));
                        STFS(R(3) + 28, 0);
                        LFS(0, R(1) + 16);
                        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                        FS(0, F(1) * F(0));
                        STFS(R(3) + 32, 0);
                    }
                    R(3) = R(28) + R(30);
                    R(4) = R(29);
                    R(5) = R(31);
                    R(3) = R(3) + 8;
                    BL(0x8024D878u, PSMTXConcat_801C0540);
                }
            }
        }
    }
}

/* 0x8024D8B0: calls PSMTXIdentity; a 16-byte frame */
static void g3d_4d8b0(GM_CTX) {
    I2_FN(0x8024D8B0u);
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x8024D8CCu, PSMTXIdentity_801C04D0);
    R(3) = R(31) + 56;
    BL(0x8024D8D4u, PSMTXIdentity_801C04D0);
    R(3) = R(31) + 104;
    BL(0x8024D8DCu, PSMTXIdentity_801C04D0);
    R(0) = 0;
    gm_set_u8(R(31) + 6, R(0));
    gm_set_u8(R(31) + 5, R(0));
    gm_set_u8(R(31) + 4, R(0));
}

/* 0x8024D900: a leaf */
static void g3d_4d900(GM_CTX) {
    R(0) = gm_u8(R(3) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(3) + 8);
        R(0) = gm_u32(R(3) + 12);
        gm_set_u32(R(4) + 8, R(0));
        R(0) = gm_u32(R(4) + 0);
        gm_set_u32(R(4) + 4, R(5));
        R(0) = R(0) | 0x1u;
        R(6) = gm_u32(R(3) + 16);
        R(5) = gm_u32(R(3) + 20);
        gm_set_u32(R(4) + 16, R(5));
        gm_set_u32(R(4) + 12, R(6));
        R(6) = gm_u32(R(3) + 24);
        R(5) = gm_u32(R(3) + 28);
        gm_set_u32(R(4) + 24, R(5));
        gm_set_u32(R(4) + 20, R(6));
        R(6) = gm_u32(R(3) + 32);
        R(5) = gm_u32(R(3) + 36);
        gm_set_u32(R(4) + 32, R(5));
        gm_set_u32(R(4) + 28, R(6));
        R(6) = gm_u32(R(3) + 40);
        R(5) = gm_u32(R(3) + 44);
        gm_set_u32(R(4) + 40, R(5));
        gm_set_u32(R(4) + 36, R(6));
        R(6) = gm_u32(R(3) + 48);
        R(5) = gm_u32(R(3) + 52);
        gm_set_u32(R(4) + 48, R(5));
        gm_set_u32(R(4) + 44, R(6));
        gm_set_u32(R(4) + 0, R(0));
    }
    R(0) = gm_u8(R(3) + 5);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(3) + 56);
        R(0) = gm_u32(R(3) + 60);
        gm_set_u32(R(4) + 56, R(0));
        R(0) = gm_u32(R(4) + 0);
        gm_set_u32(R(4) + 52, R(5));
        R(0) = R(0) | 0x2u;
        R(6) = gm_u32(R(3) + 64);
        R(5) = gm_u32(R(3) + 68);
        gm_set_u32(R(4) + 64, R(5));
        gm_set_u32(R(4) + 60, R(6));
        R(6) = gm_u32(R(3) + 72);
        R(5) = gm_u32(R(3) + 76);
        gm_set_u32(R(4) + 72, R(5));
        gm_set_u32(R(4) + 68, R(6));
        R(6) = gm_u32(R(3) + 80);
        R(5) = gm_u32(R(3) + 84);
        gm_set_u32(R(4) + 80, R(5));
        gm_set_u32(R(4) + 76, R(6));
        R(6) = gm_u32(R(3) + 88);
        R(5) = gm_u32(R(3) + 92);
        gm_set_u32(R(4) + 88, R(5));
        gm_set_u32(R(4) + 84, R(6));
        R(6) = gm_u32(R(3) + 96);
        R(5) = gm_u32(R(3) + 100);
        gm_set_u32(R(4) + 96, R(5));
        gm_set_u32(R(4) + 92, R(6));
        gm_set_u32(R(4) + 0, R(0));
    }
    R(0) = gm_u8(R(3) + 6);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(3) + 104);
        R(0) = gm_u32(R(3) + 108);
        gm_set_u32(R(4) + 104, R(0));
        R(0) = gm_u32(R(4) + 0);
        gm_set_u32(R(4) + 100, R(5));
        R(0) = R(0) | 0x4u;
        R(6) = gm_u32(R(3) + 112);
        R(5) = gm_u32(R(3) + 116);
        gm_set_u32(R(4) + 112, R(5));
        gm_set_u32(R(4) + 108, R(6));
        R(6) = gm_u32(R(3) + 120);
        R(5) = gm_u32(R(3) + 124);
        gm_set_u32(R(4) + 120, R(5));
        gm_set_u32(R(4) + 116, R(6));
        R(6) = gm_u32(R(3) + 128);
        R(5) = gm_u32(R(3) + 132);
        gm_set_u32(R(4) + 128, R(5));
        gm_set_u32(R(4) + 124, R(6));
        R(6) = gm_u32(R(3) + 136);
        R(5) = gm_u32(R(3) + 140);
        gm_set_u32(R(4) + 136, R(5));
        gm_set_u32(R(4) + 132, R(6));
        R(5) = gm_u32(R(3) + 144);
        R(3) = gm_u32(R(3) + 148);
        gm_set_u32(R(4) + 144, R(3));
        gm_set_u32(R(4) + 140, R(5));
        gm_set_u32(R(4) + 0, R(0));
    }
}

/* 0x8024EA30: a leaf */
static void g3d_4ea30(GM_CTX) {
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 0, ea_, 1, 0); }
    { uint32_t ea_ = (R(5) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 16); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = ctx->ps1[1], b_ = F(0); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (R(5) + 20); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 32); psq_l(ctx, base, 4, ea_, 1, 0); }
    { double a_ = ctx->ps1[3], b_ = F(2); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (R(5) + 36); psq_l(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(3) * F(6)), b_ = frsp(ctx->ps1[3] * ctx->ps1[6]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(5) * F(7)), b_ = frsp(ctx->ps1[5] * ctx->ps1[7]); F(13) = a_; ctx->ps1[13] = b_; }
    { double a_ = ctx->ps1[5], b_ = F(4); F(8) = a_; ctx->ps1[8] = b_; }
    { double a_ = frsp(F(1) * F(7) - F(11)), b_ = frsp(ctx->ps1[1] * ctx->ps1[7] - ctx->ps1[11]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(1) * F(8)), b_ = frsp(ctx->ps1[1] * ctx->ps1[8]); F(12) = a_; ctx->ps1[12] = b_; }
    { double a_ = frsp(F(3) * F(8) - F(13)), b_ = frsp(ctx->ps1[3] * ctx->ps1[8] - ctx->ps1[13]); F(13) = a_; ctx->ps1[13] = b_; }
    R(12) = GM_HA(D_8042E6D0);
    { uint32_t ea_ = (R(4) + 24); psq_l(ctx, base, 3, ea_, 1, 0); }
    { double a_ = frsp(F(5) * F(6) - F(12)), b_ = frsp(ctx->ps1[5] * ctx->ps1[6] - ctx->ps1[12]); F(12) = a_; ctx->ps1[12] = b_; }
    R(12) = D_8042E6D0;
    { double a_ = frsp(F(0) * F(13)), b_ = frsp(ctx->ps1[0] * ctx->ps1[13]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(0) * F(5)), b_ = frsp(ctx->ps1[0] * ctx->ps1[5]); F(9) = a_; ctx->ps1[9] = b_; }
    { uint32_t ea_ = (R(12) + 0); psq_l(ctx, base, 6, ea_, 1, 0); }
    { double a_ = frsp(F(2) * F(12) + F(7)), b_ = frsp(ctx->ps1[2] * ctx->ps1[12] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(13) - F(13)), b_ = frsp(ctx->ps1[13] - ctx->ps1[13]); F(13) = a_; ctx->ps1[13] = b_; }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(4) * F(11) + F(7)), b_ = frsp(ctx->ps1[4] * ctx->ps1[11] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(1) * F(4) - F(9)), b_ = frsp(ctx->ps1[1] * ctx->ps1[4] - ctx->ps1[9]); F(9) = a_; ctx->ps1[9] = b_; }
    { uint32_t ea_ = (R(4) + 16); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = fabs(F(7)), b_ = fabs(ctx->ps1[7]); F(8) = a_; ctx->ps1[8] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 13, ea_, 1, 0); }
    cr_fcmp(ctx, 0, F(8), F(6));
    if (!CR_BIT(ctx, 0)) {
        FS(8, fres(F(7)));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(8) + F(8)), b_ = frsp(ctx->ps1[8] + ctx->ps1[8]); F(11) = a_; ctx->ps1[11] = b_; }
        { double a_ = frsp(F(7) * F(8)), b_ = frsp(ctx->ps1[7] * ctx->ps1[8]); F(10) = a_; ctx->ps1[10] = b_; }
        { double a_ = F(0), b_ = F(1); F(4) = a_; ctx->ps1[4] = b_; }
        { double a_ = frsp(-(F(8) * F(10) - F(11))), b_ = frsp(-(ctx->ps1[8] * ctx->ps1[10] - ctx->ps1[11])); F(8) = a_; ctx->ps1[8] = b_; }
        { double a_ = ctx->ps1[0], b_ = ctx->ps1[1]; F(5) = a_; ctx->ps1[5] = b_; }
        { double a_ = F(2), b_ = F(3); F(6) = a_; ctx->ps1[6] = b_; }
        { double a_ = frsp(F(12) * F(8)), b_ = frsp(ctx->ps1[12] * F(8)); F(12) = a_; ctx->ps1[12] = b_; }
        { double a_ = frsp(F(9) * F(8)), b_ = frsp(ctx->ps1[9] * F(8)); F(9) = a_; ctx->ps1[9] = b_; }
        { double a_ = frsp(F(4) * F(12)), b_ = frsp(ctx->ps1[4] * F(12)); F(0) = a_; ctx->ps1[0] = b_; }
        { double a_ = frsp(F(5) * ctx->ps1[12] + F(0)), b_ = frsp(ctx->ps1[5] * ctx->ps1[12] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { double a_ = frsp(F(6) * F(9) + F(0)), b_ = frsp(ctx->ps1[6] * F(9) + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    } else {
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 13, ea_, 0, 0); }
    }
}

/* 0x8024EAF0: a leaf */
static void g3d_4eaf0(GM_CTX) {
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 0, ea_, 1, 0); }
    { uint32_t ea_ = (R(5) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 16); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = ctx->ps1[1], b_ = F(0); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (R(5) + 20); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 32); psq_l(ctx, base, 4, ea_, 1, 0); }
    { double a_ = ctx->ps1[3], b_ = F(2); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (R(5) + 36); psq_l(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(3) * F(6)), b_ = frsp(ctx->ps1[3] * ctx->ps1[6]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(5) * F(7)), b_ = frsp(ctx->ps1[5] * ctx->ps1[7]); F(13) = a_; ctx->ps1[13] = b_; }
    { double a_ = ctx->ps1[5], b_ = F(4); F(8) = a_; ctx->ps1[8] = b_; }
    { double a_ = frsp(F(1) * F(7) - F(11)), b_ = frsp(ctx->ps1[1] * ctx->ps1[7] - ctx->ps1[11]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(1) * F(8)), b_ = frsp(ctx->ps1[1] * ctx->ps1[8]); F(12) = a_; ctx->ps1[12] = b_; }
    { double a_ = frsp(F(3) * F(8) - F(13)), b_ = frsp(ctx->ps1[3] * ctx->ps1[8] - ctx->ps1[13]); F(13) = a_; ctx->ps1[13] = b_; }
    R(12) = GM_HA(D_8042E6D0);
    { uint32_t ea_ = (R(4) + 24); psq_l(ctx, base, 3, ea_, 1, 0); }
    { double a_ = frsp(F(5) * F(6) - F(12)), b_ = frsp(ctx->ps1[5] * ctx->ps1[6] - ctx->ps1[12]); F(12) = a_; ctx->ps1[12] = b_; }
    R(12) = D_8042E6D0;
    { double a_ = frsp(F(0) * F(13)), b_ = frsp(ctx->ps1[0] * ctx->ps1[13]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(0) * F(5)), b_ = frsp(ctx->ps1[0] * ctx->ps1[5]); F(9) = a_; ctx->ps1[9] = b_; }
    { uint32_t ea_ = (R(12) + 0); psq_l(ctx, base, 6, ea_, 1, 0); }
    { double a_ = frsp(F(2) * F(12) + F(7)), b_ = frsp(ctx->ps1[2] * ctx->ps1[12] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(13) - F(13)), b_ = frsp(ctx->ps1[13] - ctx->ps1[13]); F(13) = a_; ctx->ps1[13] = b_; }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(4) * F(11) + F(7)), b_ = frsp(ctx->ps1[4] * ctx->ps1[11] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(1) * F(4) - F(9)), b_ = frsp(ctx->ps1[1] * ctx->ps1[4] - ctx->ps1[9]); F(9) = a_; ctx->ps1[9] = b_; }
    { uint32_t ea_ = (R(4) + 16); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = fabs(F(7)), b_ = fabs(ctx->ps1[7]); F(8) = a_; ctx->ps1[8] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 13, ea_, 1, 0); }
    cr_fcmp(ctx, 0, F(8), F(6));
    if (!CR_BIT(ctx, 0)) {
        FS(8, fres(F(7)));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(8) + F(8)), b_ = frsp(ctx->ps1[8] + ctx->ps1[8]); F(11) = a_; ctx->ps1[11] = b_; }
        { double a_ = frsp(F(7) * F(8)), b_ = frsp(ctx->ps1[7] * ctx->ps1[8]); F(10) = a_; ctx->ps1[10] = b_; }
        { double a_ = F(0), b_ = F(1); F(4) = a_; ctx->ps1[4] = b_; }
        { double a_ = frsp(-(F(8) * F(10) - F(11))), b_ = frsp(-(ctx->ps1[8] * ctx->ps1[10] - ctx->ps1[11])); F(8) = a_; ctx->ps1[8] = b_; }
        { double a_ = ctx->ps1[0], b_ = ctx->ps1[1]; F(5) = a_; ctx->ps1[5] = b_; }
        { double a_ = F(2), b_ = F(3); F(6) = a_; ctx->ps1[6] = b_; }
        { double a_ = frsp(F(12) * F(8)), b_ = frsp(ctx->ps1[12] * F(8)); F(12) = a_; ctx->ps1[12] = b_; }
        { uint32_t ea_ = (R(4) + 32); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(9) * F(8)), b_ = frsp(ctx->ps1[9] * F(8)); F(9) = a_; ctx->ps1[9] = b_; }
        { uint32_t ea_ = (R(4) + 40); psq_l(ctx, base, 2, ea_, 1, 0); }
        { double a_ = frsp(F(4) * F(12)), b_ = frsp(ctx->ps1[4] * F(12)); F(0) = a_; ctx->ps1[0] = b_; }
        { double a_ = frsp(F(1) * F(9)), b_ = frsp(ctx->ps1[1] * ctx->ps1[9]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(5) * ctx->ps1[12] + F(0)), b_ = frsp(ctx->ps1[5] * ctx->ps1[12] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { double a_ = frsp(F(1) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(6) * F(9) + F(0)), b_ = frsp(ctx->ps1[6] * F(9) + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        FS(1, F(2) * F(9) + F(1));
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
    } else {
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 13, ea_, 0, 0); }
    }
}

/* 0x8024EE30: calls PSVECNormalize, PSVECCrossProduct, nw4r::math::FrSqrt, fn_80238110; a 112-byte
 * frame */
static void g3d_4ee30(GM_CTX) {
    I2_FN(0x8024EE30u);
    do {
        NV_R(31, R(8));
        NV_R(30, R(5));
        NV_R(29, R(4));
        NV_R(28, R(3));
        LFS(2, R(3) + 36);
        LFS(1, R(3) + 20);
        LFS(0, R(3) + 4);
        STFS(R(1) + 20, 0);
        LFS(0, F_1EM18);
        STFS(R(1) + 24, 1);
        STFS(R(1) + 28, 2);
        LFS(1, R(3) + 12);
        LFS(2, R(3) + 44);
        ctx->f[3].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(1, R(3) + 28);
        ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
        STFS(R(1) + 8, 3);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        F(3) = frsp(F(3));
        STFS(R(1) + 12, 1);
        ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
        STFS(R(1) + 16, 2);
        cr_fcmp(ctx, 0, F(3), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            F(1) = frsp(F(1));
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                F(1) = frsp(F(2));
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    break;
                }
            }
        }
        R(3) = R(1) + 8;
        R(4) = R(3);
        BL(0x8024EEFCu, PSVECNormalize_801C1470);
        R(3) = R(1) + 20;
        R(4) = R(1) + 8;
        R(5) = R(1) + 32;
        BL(0x8024EF0Cu, PSVECCrossProduct_801C1530);
        LFS(1, R(1) + 32);
        LFS(0, F_1EM18);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(1) + 36);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 40);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    break;
                }
            }
        }
        R(3) = R(1) + 32;
        R(4) = R(3);
        BL(0x8024EF58u, PSVECNormalize_801C1470);
        R(3) = R(1) + 8;
        R(4) = R(1) + 32;
        R(5) = R(1) + 20;
        BL(0x8024EF68u, PSVECCrossProduct_801C1530);
        if (CMPS(R(30), 0) == 0) {
            NV_R(31, (int32_t)R(31) * 48);
            LFS(30, F_0_E6C8);
            R(3) = R(29) + R(31);
            LFS(1, R(29) + R(31));
            LFS(0, R(3) + 16);
            LFS(2, R(3) + 32);
            FS(1, F(1) * F(1));
            FS(0, F(0) * F(0));
            FS(2, F(2) * F(2));
            FS(0, F(1) + F(0));
            FS(31, F(2) + F(0));
            cr_fcmp(ctx, 0, F(31), F(30));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[31].u;
                BL(0x8024F064u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(30, F(31) * F(1));
            }
            R(3) = R(29) + R(31);
            LFS(31, F_0_E6C8);
            LFS(1, R(3) + 4);
            LFS(0, R(3) + 20);
            FS(1, F(1) * F(1));
            LFS(2, R(3) + 36);
            FS(0, F(0) * F(0));
            FS(2, F(2) * F(2));
            FS(0, F(1) + F(0));
            FS(29, F(2) + F(0));
            cr_fcmp(ctx, 0, F(29), F(31));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[29].u;
                BL(0x8024F0A8u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(31, F(29) * F(1));
            }
            R(3) = R(29) + R(31);
            LFS(0, F_0_E6C8);
            LFS(2, R(3) + 8);
            LFS(1, R(3) + 24);
            FS(2, F(2) * F(2));
            LFS(3, R(3) + 40);
            FS(1, F(1) * F(1));
            FS(3, F(3) * F(3));
            FS(1, F(2) + F(1));
            FS(29, F(3) + F(1));
            cr_fcmp(ctx, 0, F(29), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[29].u;
                BL(0x8024F0ECu, hle_FrSqrt__Q24nw4r4mathFf);
                FS(0, F(29) * F(1));
            }
            R(4) = R(1) + 20;
            R(3) = R(1) + 32;
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(3) = R(1) + 8;
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(30)), b_ = frsp(ctx->ps1[3] * F(30)); F(3) = a_; ctx->ps1[3] = b_; }
            { double a_ = frsp(F(1) * F(31)), b_ = frsp(ctx->ps1[1] * F(31)); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = F(3), b_ = F(1); F(2) = a_; ctx->ps1[2] = b_; }
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[1]; F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
            { uint32_t ea_ = (R(28) + 16); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(28) + 8, 3);
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[3]; F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(28) + 24, 3);
            LFS(3, R(1) + 40);
            FS(3, F(3) * F(30));
            STFS(R(28) + 32, 3);
            LFS(3, R(1) + 28);
            FS(3, F(3) * F(31));
            STFS(R(28) + 36, 3);
            LFS(3, R(1) + 16);
            FS(3, F(3) * F(0));
            STFS(R(28) + 40, 3);
            return;
        } else {
            R(0) = (int32_t)R(31) * 48;
            LFS(0, F_0_E6C8);
            R(3) = R(29) + R(0);
            LFS(2, R(29) + R(0));
            LFS(1, R(3) + 16);
            LFS(3, R(3) + 32);
            FS(2, F(2) * F(2));
            FS(1, F(1) * F(1));
            FS(3, F(3) * F(3));
            FS(1, F(2) + F(1));
            FS(30, F(3) + F(1));
            cr_fcmp(ctx, 0, F(30), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[30].u;
                BL(0x8024EFB4u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(0, F(30) * F(1));
            }
            R(4) = R(1) + 20;
            R(3) = R(1) + 32;
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(3) = R(1) + 8;
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(3) = a_; ctx->ps1[3] = b_; }
            { double a_ = frsp(F(1) * F(0)), b_ = frsp(ctx->ps1[1] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = F(3), b_ = F(1); F(2) = a_; ctx->ps1[2] = b_; }
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[1]; F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
            { uint32_t ea_ = (R(28) + 16); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(28) + 8, 3);
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[3]; F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(28) + 24, 3);
            LFS(3, R(1) + 40);
            FS(3, F(3) * F(0));
            STFS(R(28) + 32, 3);
            LFS(3, R(1) + 28);
            FS(3, F(3) * F(0));
            STFS(R(28) + 36, 3);
            LFS(3, R(1) + 16);
            FS(3, F(3) * F(0));
            STFS(R(28) + 40, 3);
            return;
        }
    } while (0);
    R(3) = R(28);
    BL(0x8024F160u, hle_fn_80238110);
}

/* 0x8024F1A0: calls nw4r::g3d::ResMdl::GetResNode, fn_8024EA30, PSVECNormalize, nw4r::math::FrSqrt,
 * fn_80238110; a 96-byte frame */
static void g3d_4f1a0(GM_CTX) {
    I2_FN(0x8024F1A0u);
    R(0) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    NV_R(31, R(4));
    NV_R(30, R(3));
    NV_R(29, R(8));
    NV_R(28, R(5));
    R(6) = gm_u32(R(7) + 0);
    R(6) = R(6) + 76;
    R(3) = gm_u32(R(6) + 36);
    R(3) = R(6) + R(3);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) < 0) {
        NV_R(29, (int32_t)R(8) * 48);
        LFS(0, F_0_E6C8);
        R(3) = R(4) + R(29);
        LFS(1, R(3) + 4);
        STFS(R(1) + 8, 1);
        LFS(1, R(3) + 20);
        STFS(R(1) + 12, 1);
        STFS(R(1) + 16, 0);
    } else {
        R(3) = R(7);
        R(4) = R(0);
        BL(0x8024F214u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        R(0) = gm_u32(R(3) + 92);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, (int32_t)R(29) * 48);
            LFS(0, F_0_E6C8);
            R(3) = R(31) + R(29);
            LFS(1, R(3) + 4);
            STFS(R(1) + 8, 1);
            LFS(1, R(3) + 20);
            STFS(R(1) + 12, 1);
            STFS(R(1) + 16, 0);
        } else {
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
            } else {
                R(0) = gm_u32(R(3) + 16);
            }
            NV_R(29, (int32_t)R(29) * 48);
            R(3) = R(1) + 8;
            R(0) = (int32_t)R(0) * 48;
            R(4) = R(31) + R(29);
            R(5) = R(31) + R(0);
            BL(0x8024F25Cu, hle_fn_8024EA30);
        }
    }
    LFS(1, R(1) + 8);
    LFS(0, F_1EM18);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(1) + 12);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x8024F474u, hle_fn_80238110);
            return;
        }
    }
    R(3) = R(1) + 8;
    R(4) = R(3);
    BL(0x8024F2DCu, PSVECNormalize_801C1470);
    if (CMPS(R(28), 0) == 0) {
        R(3) = R(31) + R(29);
        LFS(1, R(31) + R(29));
        LFS(0, R(3) + 16);
        LFS(2, R(3) + 32);
        FS(1, F(1) * F(1));
        FS(0, F(0) * F(0));
        LFS(30, F_0_E6C8);
        FS(2, F(2) * F(2));
        FS(0, F(1) + F(0));
        FS(31, F(2) + F(0));
        cr_fcmp(ctx, 0, F(31), F(30));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[31].u;
            BL(0x8024F3A0u, hle_FrSqrt__Q24nw4r4mathFf);
            FS(30, F(31) * F(1));
        }
        R(3) = R(31) + R(29);
        LFS(31, F_0_E6C8);
        LFS(1, R(3) + 4);
        LFS(0, R(3) + 20);
        FS(1, F(1) * F(1));
        LFS(2, R(3) + 36);
        FS(0, F(0) * F(0));
        FS(2, F(2) * F(2));
        FS(0, F(1) + F(0));
        FS(29, F(2) + F(0));
        cr_fcmp(ctx, 0, F(29), F(31));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[29].u;
            BL(0x8024F3E4u, hle_FrSqrt__Q24nw4r4mathFf);
            FS(31, F(29) * F(1));
        }
        R(3) = R(31) + R(29);
        LFS(0, F_0_E6C8);
        LFS(2, R(3) + 8);
        LFS(1, R(3) + 24);
        FS(2, F(2) * F(2));
        LFS(3, R(3) + 40);
        FS(1, F(1) * F(1));
        FS(3, F(3) * F(3));
        FS(1, F(2) + F(1));
        FS(29, F(3) + F(1));
        cr_fcmp(ctx, 0, F(29), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[29].u;
            BL(0x8024F428u, hle_FrSqrt__Q24nw4r4mathFf);
            FS(0, F(29) * F(1));
        }
        R(3) = R(1) + 8;
        { double a_ = F(30), b_ = F(31); F(5) = a_; ctx->ps1[5] = b_; }
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
        LFS(1, F_0_E6C8);
        { double a_ = ctx->ps1[4], b_ = F(4); F(2) = a_; ctx->ps1[2] = b_; }
        STFS(R(30) + 8, 1);
        { double a_ = -F(4), b_ = -ctx->ps1[4]; F(3) = a_; ctx->ps1[3] = b_; }
        STFS(R(30) + 24, 1);
        { double a_ = frsp(F(2) * F(5)), b_ = frsp(ctx->ps1[2] * ctx->ps1[5]); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(30) + 32); psq_st(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
        { double a_ = F(3), b_ = ctx->ps1[4]; F(2) = a_; ctx->ps1[2] = b_; }
        STFS(R(30) + 40, 0);
        { double a_ = frsp(F(2) * F(5)), b_ = frsp(ctx->ps1[2] * ctx->ps1[5]); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(30) + 16); psq_st(ctx, base, 2, ea_, 0, 0); }
    } else {
        R(3) = R(31) + R(29);
        LFS(2, R(31) + R(29));
        LFS(1, R(3) + 16);
        LFS(3, R(3) + 32);
        FS(2, F(2) * F(2));
        FS(1, F(1) * F(1));
        LFS(0, F_0_E6C8);
        FS(3, F(3) * F(3));
        FS(1, F(2) + F(1));
        FS(30, F(3) + F(1));
        cr_fcmp(ctx, 0, F(30), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[30].u;
            BL(0x8024F324u, hle_FrSqrt__Q24nw4r4mathFf);
            FS(0, F(30) * F(1));
        }
        R(3) = R(1) + 8;
        LFS(1, F_0_E6C8);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
        { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(3) = a_; ctx->ps1[3] = b_; }
        STFS(R(30) + 8, 1);
        STFS(R(30) + 24, 1);
        { double a_ = ctx->ps1[3], b_ = F(3); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(30) + 32); psq_st(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
        { double a_ = -F(3), b_ = -ctx->ps1[3]; F(2) = a_; ctx->ps1[2] = b_; }
        STFS(R(30) + 40, 0);
        { double a_ = F(2), b_ = ctx->ps1[3]; F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(30) + 16); psq_st(ctx, base, 2, ea_, 0, 0); }
    }
}

/* 0x8024F4B0: calls nw4r::g3d::ResMdl::GetResNode, fn_8024EAF0, PSVECNormalize, PSVECCrossProduct,
 * nw4r::math::FrSqrt, fn_80238110; a 112-byte frame */
static void g3d_4f4b0(GM_CTX) {
    I2_FN(0x8024F4B0u);
    R(0) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(28, R(8));
    LFS(2, R(3) + 44);
    LFS(1, R(3) + 28);
    LFS(0, R(3) + 12);
    ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(1) + 16, 2);
    STFS(R(1) + 8, 0);
    STFS(R(1) + 12, 1);
    R(3) = gm_u32(R(7) + 0);
    R(5) = R(3) + 76;
    R(3) = gm_u32(R(3) + 112);
    R(3) = R(5) + R(3);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) < 0) {
        NV_R(28, (int32_t)R(8) * 48);
        R(3) = R(4) + R(28);
        LFS(0, R(3) + 4);
        STFS(R(1) + 20, 0);
        LFS(0, R(3) + 20);
        STFS(R(1) + 24, 0);
        LFS(0, R(3) + 36);
        STFS(R(1) + 28, 0);
    } else {
        R(3) = R(7);
        R(4) = R(0);
        BL(0x8024F548u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        R(0) = gm_u32(R(3) + 92);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        if (CMPS(R(3), 0) == 0) {
            NV_R(28, (int32_t)R(28) * 48);
            R(3) = R(30) + R(28);
            LFS(0, R(3) + 4);
            STFS(R(1) + 20, 0);
            LFS(0, R(3) + 20);
            STFS(R(1) + 24, 0);
            LFS(0, R(3) + 36);
            STFS(R(1) + 28, 0);
        } else {
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
            } else {
                R(0) = gm_u32(R(3) + 16);
            }
            NV_R(28, (int32_t)R(28) * 48);
            R(3) = R(1) + 20;
            R(0) = (int32_t)R(0) * 48;
            R(4) = R(30) + R(28);
            R(5) = R(30) + R(0);
            BL(0x8024F590u, hle_fn_8024EAF0);
        }
    }
    do {
        LFS(1, R(1) + 8);
        LFS(0, F_1EM18);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(1) + 12);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 16);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    break;
                }
            }
        }
        R(3) = R(1) + 8;
        R(4) = R(3);
        BL(0x8024F624u, PSVECNormalize_801C1470);
        R(3) = R(1) + 20;
        R(4) = R(1) + 8;
        R(5) = R(1) + 32;
        BL(0x8024F634u, PSVECCrossProduct_801C1530);
        LFS(1, R(1) + 32);
        LFS(0, F_1EM18);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(1) + 36);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 40);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    break;
                }
            }
        }
        R(3) = R(1) + 32;
        R(4) = R(3);
        BL(0x8024F680u, PSVECNormalize_801C1470);
        R(3) = R(1) + 8;
        R(4) = R(1) + 32;
        R(5) = R(1) + 20;
        BL(0x8024F690u, PSVECCrossProduct_801C1530);
        if (CMPS(R(31), 0) == 0) {
            R(3) = R(30) + R(28);
            LFS(1, R(30) + R(28));
            LFS(0, R(3) + 16);
            LFS(2, R(3) + 32);
            FS(1, F(1) * F(1));
            FS(0, F(0) * F(0));
            LFS(30, F_0_E6C8);
            FS(2, F(2) * F(2));
            FS(0, F(1) + F(0));
            FS(31, F(2) + F(0));
            cr_fcmp(ctx, 0, F(31), F(30));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[31].u;
                BL(0x8024F784u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(30, F(31) * F(1));
            }
            R(3) = R(30) + R(28);
            LFS(31, F_0_E6C8);
            LFS(1, R(3) + 4);
            LFS(0, R(3) + 20);
            FS(1, F(1) * F(1));
            LFS(2, R(3) + 36);
            FS(0, F(0) * F(0));
            FS(2, F(2) * F(2));
            FS(0, F(1) + F(0));
            FS(29, F(2) + F(0));
            cr_fcmp(ctx, 0, F(29), F(31));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[29].u;
                BL(0x8024F7C8u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(31, F(29) * F(1));
            }
            R(3) = R(30) + R(28);
            LFS(0, F_0_E6C8);
            LFS(2, R(3) + 8);
            LFS(1, R(3) + 24);
            FS(2, F(2) * F(2));
            LFS(3, R(3) + 40);
            FS(1, F(1) * F(1));
            FS(3, F(3) * F(3));
            FS(1, F(2) + F(1));
            FS(29, F(3) + F(1));
            cr_fcmp(ctx, 0, F(29), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[29].u;
                BL(0x8024F80Cu, hle_FrSqrt__Q24nw4r4mathFf);
                FS(0, F(29) * F(1));
            }
            R(4) = R(1) + 20;
            R(3) = R(1) + 32;
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(3) = R(1) + 8;
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(30)), b_ = frsp(ctx->ps1[3] * F(30)); F(3) = a_; ctx->ps1[3] = b_; }
            { double a_ = frsp(F(1) * F(31)), b_ = frsp(ctx->ps1[1] * F(31)); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = F(3), b_ = F(1); F(2) = a_; ctx->ps1[2] = b_; }
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[1]; F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
            { uint32_t ea_ = (R(29) + 16); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(29) + 8, 3);
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[3]; F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(29) + 24, 3);
            LFS(3, R(1) + 40);
            FS(3, F(3) * F(30));
            STFS(R(29) + 32, 3);
            LFS(3, R(1) + 28);
            FS(3, F(3) * F(31));
            STFS(R(29) + 36, 3);
            LFS(3, R(1) + 16);
            FS(3, F(3) * F(0));
            STFS(R(29) + 40, 3);
            return;
        } else {
            R(3) = R(30) + R(28);
            LFS(2, R(30) + R(28));
            LFS(1, R(3) + 16);
            LFS(3, R(3) + 32);
            FS(2, F(2) * F(2));
            FS(1, F(1) * F(1));
            LFS(0, F_0_E6C8);
            FS(3, F(3) * F(3));
            FS(1, F(2) + F(1));
            FS(30, F(3) + F(1));
            cr_fcmp(ctx, 0, F(30), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[30].u;
                BL(0x8024F6D8u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(0, F(30) * F(1));
            }
            R(4) = R(1) + 20;
            R(3) = R(1) + 32;
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(3) = R(1) + 8;
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(3) = a_; ctx->ps1[3] = b_; }
            { double a_ = frsp(F(1) * F(0)), b_ = frsp(ctx->ps1[1] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = F(3), b_ = F(1); F(2) = a_; ctx->ps1[2] = b_; }
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[1]; F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
            { uint32_t ea_ = (R(29) + 16); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(29) + 8, 3);
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[3]; F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(29) + 24, 3);
            LFS(3, R(1) + 40);
            FS(3, F(3) * F(0));
            STFS(R(29) + 32, 3);
            LFS(3, R(1) + 28);
            FS(3, F(3) * F(0));
            STFS(R(29) + 36, 3);
            LFS(3, R(1) + 16);
            FS(3, F(3) * F(0));
            STFS(R(29) + 40, 3);
            return;
        }
    } while (0);
    R(3) = R(29);
    BL(0x8024F880u, hle_fn_80238110);
}

/* 0x8024F8C0: calls nw4r::math::FrSqrt, PSVECNormalize, PSVECCrossProduct, fn_80238110; a 112-byte
 * frame */
static void g3d_4f8c0(GM_CTX) {
    I2_FN(0x8024F8C0u);
    do {
        LFS(0, F_1EM18);
        LFS(1, F_0_E6C8);
        NV_R(30, R(5));
        NV_R(29, R(4));
        NV_R(28, R(3));
        LFS(2, R(3) + 4);
        LFS(4, R(3) + 36);
        LFS(3, R(3) + 20);
        ctx->f[6].u = ctx->f[2].u & ~0x8000000000000000ull;
        ctx->f[5].u = ctx->f[2].u ^ 0x8000000000000000ull;
        STFS(R(1) + 24, 3);
        cr_fcmp(ctx, 0, F(6), F(0));
        STFS(R(1) + 20, 2);
        STFS(R(1) + 28, 4);
        STFS(R(1) + 8, 3);
        STFS(R(1) + 12, 5);
        STFS(R(1) + 16, 1);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[3].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[4].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    break;
                }
            }
        }
        NV_R(31, (int32_t)R(8) * 48);
        LFS(30, F_0_E6C8);
        R(3) = R(4) + R(31);
        LFS(1, R(3) + 4);
        LFS(0, R(3) + 20);
        FS(1, F(1) * F(1));
        LFS(2, R(3) + 36);
        FS(0, F(0) * F(0));
        FS(2, F(2) * F(2));
        FS(0, F(1) + F(0));
        FS(31, F(2) + F(0));
        cr_fcmp(ctx, 0, F(31), F(30));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[31].u;
            BL(0x8024F9A4u, hle_FrSqrt__Q24nw4r4mathFf);
            FS(30, F(31) * F(1));
        }
        FS(1, fres(F(30)));
        R(3) = R(1) + 20;
        LFS(4, R(1) + 8);
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
        LFS(0, F_1EM18);
        { double a_ = frsp(F(1) + F(1)), b_ = frsp(ctx->ps1[1] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        ctx->f[4].u = ctx->f[4].u & ~0x8000000000000000ull;
        { double a_ = frsp(-(F(30) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[30] * ctx->ps1[1] - ctx->ps1[2])); F(1) = a_; ctx->ps1[1] = b_; }
        cr_fcmp(ctx, 0, F(4), F(0));
        { double a_ = frsp(F(3) * F(1)), b_ = frsp(ctx->ps1[3] * F(1)); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
        { double a_ = frsp(F(3) * F(1)), b_ = frsp(ctx->ps1[3] * F(1)); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(1) + 12);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                break;
            }
        }
        R(3) = R(1) + 8;
        R(4) = R(3);
        BL(0x8024FA0Cu, PSVECNormalize_801C1470);
        R(3) = R(1) + 8;
        R(4) = R(1) + 20;
        R(5) = R(1) + 32;
        BL(0x8024FA1Cu, PSVECCrossProduct_801C1530);
        if (CMPS(R(30), 0) == 0) {
            R(3) = R(29) + R(31);
            LFS(1, R(29) + R(31));
            LFS(0, R(3) + 16);
            LFS(2, R(3) + 32);
            FS(1, F(1) * F(1));
            FS(0, F(0) * F(0));
            LFS(31, F_0_E6C8);
            FS(2, F(2) * F(2));
            FS(0, F(1) + F(0));
            FS(29, F(2) + F(0));
            cr_fcmp(ctx, 0, F(29), F(31));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[29].u;
                BL(0x8024FACCu, hle_FrSqrt__Q24nw4r4mathFf);
                FS(31, F(29) * F(1));
            }
            R(3) = R(29) + R(31);
            LFS(0, F_0_E6C8);
            LFS(2, R(3) + 8);
            LFS(1, R(3) + 24);
            FS(2, F(2) * F(2));
            LFS(3, R(3) + 40);
            FS(1, F(1) * F(1));
            FS(3, F(3) * F(3));
            FS(1, F(2) + F(1));
            FS(29, F(3) + F(1));
            cr_fcmp(ctx, 0, F(29), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[29].u;
                BL(0x8024FB10u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(0, F(29) * F(1));
            }
            R(4) = R(1) + 20;
            R(3) = R(1) + 8;
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(3) = R(1) + 32;
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(31)), b_ = frsp(ctx->ps1[3] * F(31)); F(3) = a_; ctx->ps1[3] = b_; }
            { double a_ = frsp(F(1) * F(30)), b_ = frsp(ctx->ps1[1] * F(30)); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = F(3), b_ = F(1); F(2) = a_; ctx->ps1[2] = b_; }
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[1]; F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
            { uint32_t ea_ = (R(28) + 16); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(28) + 8, 3);
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[3]; F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(28) + 24, 3);
            LFS(3, R(1) + 16);
            FS(3, F(3) * F(31));
            STFS(R(28) + 32, 3);
            LFS(3, R(1) + 28);
            FS(3, F(3) * F(30));
            STFS(R(28) + 36, 3);
            LFS(3, R(1) + 40);
            FS(3, F(3) * F(0));
            STFS(R(28) + 40, 3);
            return;
        } else {
            R(4) = R(1) + 20;
            R(3) = R(1) + 8;
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            R(3) = R(1) + 32;
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(30)), b_ = frsp(ctx->ps1[2] * F(30)); F(2) = a_; ctx->ps1[2] = b_; }
            { double a_ = frsp(F(0) * F(30)), b_ = frsp(ctx->ps1[0] * F(30)); F(0) = a_; ctx->ps1[0] = b_; }
            { double a_ = F(2), b_ = F(0); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = ctx->ps1[2], b_ = ctx->ps1[0]; F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(28) + 16); psq_st(ctx, base, 0, ea_, 0, 0); }
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(30)), b_ = frsp(ctx->ps1[2] * F(30)); F(2) = a_; ctx->ps1[2] = b_; }
            STFS(R(28) + 8, 2);
            { double a_ = ctx->ps1[2], b_ = ctx->ps1[2]; F(2) = a_; ctx->ps1[2] = b_; }
            STFS(R(28) + 24, 2);
            LFS(2, R(1) + 16);
            FS(2, F(2) * F(30));
            STFS(R(28) + 32, 2);
            LFS(2, R(1) + 28);
            FS(2, F(2) * F(30));
            STFS(R(28) + 36, 2);
            LFS(2, R(1) + 40);
            FS(2, F(2) * F(30));
            STFS(R(28) + 40, 2);
            return;
        }
    } while (0);
    R(3) = R(28);
    BL(0x8024FB84u, hle_fn_80238110);
}

/* 0x8024FBC0: calls nw4r::math::FrSqrt, PSVECCrossProduct, PSVECNormalize, fn_80238110; a 112-byte
 * frame */
static void g3d_4fbc0(GM_CTX) {
    I2_FN(0x8024FBC0u);
    do {
        LFS(0, F_1EM18);
        NV_R(30, R(5));
        NV_R(29, R(4));
        NV_R(28, R(3));
        LFS(1, R(3) + 4);
        LFS(5, R(3) + 36);
        LFS(4, R(3) + 20);
        ctx->f[2].u = ctx->f[1].u & ~0x8000000000000000ull;
        STFS(R(1) + 24, 4);
        STFS(R(1) + 20, 1);
        cr_fcmp(ctx, 0, F(2), F(0));
        STFS(R(1) + 28, 5);
        LFS(3, R(3) + 44);
        LFS(2, R(3) + 28);
        LFS(1, R(3) + 12);
        ctx->f[3].u = ctx->f[3].u ^ 0x8000000000000000ull;
        ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        STFS(R(1) + 16, 3);
        STFS(R(1) + 8, 1);
        STFS(R(1) + 12, 2);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[4].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[5].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    break;
                }
            }
        }
        NV_R(31, (int32_t)R(8) * 48);
        LFS(30, F_0_E6C8);
        R(3) = R(4) + R(31);
        LFS(1, R(3) + 4);
        LFS(0, R(3) + 20);
        FS(1, F(1) * F(1));
        LFS(2, R(3) + 36);
        FS(0, F(0) * F(0));
        FS(2, F(2) * F(2));
        FS(0, F(1) + F(0));
        FS(31, F(2) + F(0));
        cr_fcmp(ctx, 0, F(31), F(30));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[31].u;
            BL(0x8024FCB4u, hle_FrSqrt__Q24nw4r4mathFf);
            FS(30, F(31) * F(1));
        }
        FS(0, fres(F(30)));
        R(3) = R(1) + 20;
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(4) = R(1) + 8;
        R(5) = R(1) + 32;
        { double a_ = frsp(F(0) + F(0)), b_ = frsp(ctx->ps1[0] + ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(0) * F(0)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { double a_ = frsp(-(F(30) * F(0) - F(1))), b_ = frsp(-(ctx->ps1[30] * ctx->ps1[0] - ctx->ps1[1])); F(0) = a_; ctx->ps1[0] = b_; }
        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
        BL(0x8024FCF0u, PSVECCrossProduct_801C1530);
        LFS(1, R(1) + 32);
        LFS(0, F_1EM18);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(1) + 36);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 40);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    break;
                }
            }
        }
        R(3) = R(1) + 32;
        R(4) = R(3);
        BL(0x8024FD3Cu, PSVECNormalize_801C1470);
        R(3) = R(1) + 32;
        R(4) = R(1) + 20;
        R(5) = R(1) + 8;
        BL(0x8024FD4Cu, PSVECCrossProduct_801C1530);
        if (CMPS(R(30), 0) == 0) {
            R(3) = R(29) + R(31);
            LFS(1, R(29) + R(31));
            LFS(0, R(3) + 16);
            LFS(2, R(3) + 32);
            FS(1, F(1) * F(1));
            FS(0, F(0) * F(0));
            LFS(31, F_0_E6C8);
            FS(2, F(2) * F(2));
            FS(0, F(1) + F(0));
            FS(29, F(2) + F(0));
            cr_fcmp(ctx, 0, F(29), F(31));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[29].u;
                BL(0x8024FDFCu, hle_FrSqrt__Q24nw4r4mathFf);
                FS(31, F(29) * F(1));
            }
            R(3) = R(29) + R(31);
            LFS(0, F_0_E6C8);
            LFS(2, R(3) + 8);
            LFS(1, R(3) + 24);
            FS(2, F(2) * F(2));
            LFS(3, R(3) + 40);
            FS(1, F(1) * F(1));
            FS(3, F(3) * F(3));
            FS(1, F(2) + F(1));
            FS(29, F(3) + F(1));
            cr_fcmp(ctx, 0, F(29), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[29].u;
                BL(0x8024FE40u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(0, F(29) * F(1));
            }
            R(4) = R(1) + 20;
            R(3) = R(1) + 32;
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(3) = R(1) + 8;
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(31)), b_ = frsp(ctx->ps1[3] * F(31)); F(3) = a_; ctx->ps1[3] = b_; }
            { double a_ = frsp(F(1) * F(30)), b_ = frsp(ctx->ps1[1] * F(30)); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = F(3), b_ = F(1); F(2) = a_; ctx->ps1[2] = b_; }
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[1]; F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
            { uint32_t ea_ = (R(28) + 16); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(28) + 8, 3);
            { double a_ = ctx->ps1[3], b_ = ctx->ps1[3]; F(3) = a_; ctx->ps1[3] = b_; }
            STFS(R(28) + 24, 3);
            LFS(3, R(1) + 40);
            FS(3, F(3) * F(31));
            STFS(R(28) + 32, 3);
            LFS(3, R(1) + 28);
            FS(3, F(3) * F(30));
            STFS(R(28) + 36, 3);
            LFS(3, R(1) + 16);
            FS(3, F(3) * F(0));
            STFS(R(28) + 40, 3);
            return;
        } else {
            R(4) = R(1) + 20;
            R(3) = R(1) + 32;
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            R(3) = R(1) + 8;
            { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(30)), b_ = frsp(ctx->ps1[2] * F(30)); F(2) = a_; ctx->ps1[2] = b_; }
            { double a_ = frsp(F(0) * F(30)), b_ = frsp(ctx->ps1[0] * F(30)); F(0) = a_; ctx->ps1[0] = b_; }
            { double a_ = F(2), b_ = F(0); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = ctx->ps1[2], b_ = ctx->ps1[0]; F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(28) + 16); psq_st(ctx, base, 0, ea_, 0, 0); }
            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(30)), b_ = frsp(ctx->ps1[2] * F(30)); F(2) = a_; ctx->ps1[2] = b_; }
            STFS(R(28) + 8, 2);
            { double a_ = ctx->ps1[2], b_ = ctx->ps1[2]; F(2) = a_; ctx->ps1[2] = b_; }
            STFS(R(28) + 24, 2);
            LFS(2, R(1) + 40);
            FS(2, F(2) * F(30));
            STFS(R(28) + 32, 2);
            LFS(2, R(1) + 28);
            FS(2, F(2) * F(30));
            STFS(R(28) + 36, 2);
            LFS(2, R(1) + 16);
            FS(2, F(2) * F(30));
            STFS(R(28) + 40, 2);
            return;
        }
    } while (0);
    R(3) = R(28);
    BL(0x8024FEB4u, hle_fn_80238110);
}

/* 0x8024FEF0: calls fn_801C0610, PSMTXConcat, fn_80250DE0, nw4r::g3d::ResMdl::GetResNode,
 * fn_80242A40, PSMTXIdentity, PSMTXCopy, fn_802380D0, fn_80242930, fn_80242840, DCFlushRangeNoSync;
 * virtual calls; a 160-byte frame */
static void g3d_4fef0(GM_CTX) {
    I2_FN(0x8024FEF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    NV_R(15, R(3));
    NV_R(16, R(4));
    NV_R(17, R(5));
    NV_R(18, R(6));
    NV_R(19, R(7));
    NV_R(20, R(8));
    NV_R(21, R(9));
    NV_R(22, R(10));
    if (!CR_BIT(ctx, 2)) {
        R(3) = (int32_t)R(7) * 36;
        cr_cmp_u(ctx, 0, R(7), 0x1u);
        R(4) = (int32_t)R(7) * 48;
        R(0) = R(3) + 31;
        R(4) = R(4) + 31;
        R(0) = R(0) & 0xFFFFFFE0u;
        gm_set_u32(R(1) + 64, R(0));
        NV_R(14, R(4) & 0xFFFFFFE0u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(20);
            R(4) = R(17);
            R(5) = R(15);
            BL(0x8024FF80u, PSMTXConcat_801C0540);
        } else {
            R(3) = R(20);
            R(4) = R(17);
            R(5) = R(15);
            R(6) = R(19);
            BL(0x8024FF6Cu, fn_801C0610);
        }
        BL(0x8024FF84u, hle_fn_80250DE0);
        NV_R(24, R(3));
        NV_R(31, GM_HA(D_802F8ED0));
        NV_R(30, R(18));
        NV_R(29, R(15));
        NV_R(27, R(17));
        NV_R(26, R(24));
        NV_R(25, R(15));
        NV_R(31, D_802F8ED0);
        NV_R(23, 0);
        NV_R(28, 0);
        for (;;) {
            if (CMPU(R(23), R(19)) < 0) {
                GM_LOOP();
                R(9) = gm_u32(R(30) + 0);
                R(0) = R(9) & 0xFFu;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(21) + 0);
                    R(3) = R(3) + 76;
                    R(0) = gm_u32(R(3) + 36);
                    R(0) = R(3) + R(0);
                    R(3) = R(0) + R(28);
                    R(4) = gm_u32(R(3) + 4);
                    if (CMPS(R(4), 0) >= 0) {
                        R(3) = R(21);
                        BL(0x802500BCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u32(R(3) + 20);
                            R(0) = R(0) & 0x400u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = gm_u32(R(3) + 28);
                                R(3) = R(21);
                                BL(0x802500DCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
                                if (CMPS(R(3), 0) == 0) {
                                    R(0) = 0;
                                } else {
                                    R(0) = gm_u32(R(3) + 16);
                                }
                                R(0) = (int32_t)R(0) * 48;
                                R(4) = R(27);
                                R(5) = R(29);
                                R(3) = R(24) + R(0);
                                BL(0x80250104u, PSMTXConcat_801C0540);
                            }
                        }
                    }
                } else {
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(5) = gm_u32(R(21) + 0);
                    R(12) = gm_u32(R(31) + R(0));
                    R(3) = R(29);
                    gm_set_u32(R(1) + 8, R(5));
                    R(4) = R(17);
                    R(6) = R(20);
                    R(8) = R(23);
                    R(7) = R(1) + 8;
                    R(5) = rotl32(R(9), 3) & 0x1u;
                    ctx->ctr = R(12);
                    ctx->lr = 0x8024FFECu; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(4) = gm_u32(R(21) + 0);
                    R(3) = R(21);
                    R(4) = R(4) + 76;
                    R(0) = gm_u32(R(4) + 36);
                    R(0) = R(4) + R(0);
                    R(4) = R(0) + R(28);
                    R(4) = gm_u32(R(4) + 4);
                    BL(0x8025000Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) |R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(3) + 96);
                        if (CMPS(R(0), 0) == 0) {
                            R(0) = 0;
                        } else {
                            R(0) = R(3) + R(0);
                        }
                        R(3) = (uint32_t)-(int32_t)R(0);
                        R(0) = R(3) |R(0);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = R(27);
                        R(3) = R(1) + 16;
                        BL(0x80250054u, hle_fn_80242A40);
                        if (CMPU(R(3), 0x1u) != 0) {
                            R(3) = R(26);
                            BL(0x80250078u, PSMTXIdentity_801C04D0);
                            LFS(0, R(20) + 12);
                            STFS(R(26) + 12, 0);
                            LFS(0, R(20) + 28);
                            STFS(R(26) + 28, 0);
                            LFS(0, R(20) + 44);
                            STFS(R(26) + 44, 0);
                        } else {
                            R(3) = R(25);
                            R(5) = R(26);
                            R(4) = R(1) + 16;
                            BL(0x8025006Cu, PSMTXConcat_801C0540);
                        }
                    }
                }
                NV_R(30, R(30) + 4);
                NV_R(29, R(29) + 48);
                NV_R(28, R(28) + 4);
                NV_R(27, R(27) + 48);
                NV_R(26, R(26) + 48);
                NV_R(25, R(25) + 48);
                NV_R(23, R(23) + 1);
            } else {
                break;
            }
        }
        if (CMPS(R(16), 0) != 0) {
            LFS(31, F_0_E6C8);
            NV_R(17, R(15));
            NV_R(20, R(16));
            NV_R(21, R(22));
            NV_R(23, R(22));
            NV_R(24, 0);
            for (;;) {
                if (CMPU(R(24), R(19)) < 0) {
                    GM_LOOP();
                    R(0) = gm_u32(R(18) + 0);
                    R(0) = R(0) & 0x20000000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(22), 0) == 0) {
                            R(3) = R(20);
                            R(4) = R(17);
                            BL(0x802501B8u, hle_fn_80242840);
                        } else {
                            R(3) = R(21);
                            R(4) = R(17);
                            BL(0x8025019Cu, hle_fn_80242930);
                            R(3) = R(20);
                            R(4) = R(23);
                            BL(0x802501A8u, hle_fn_802380D0);
                        }
                    } else {
                        if (CMPS(R(22), 0) != 0) {
                            R(3) = R(17);
                            R(4) = R(21);
                            BL(0x8025016Cu, PSMTXCopy_801C0500);
                            STFS(R(21) + 44, 31);
                            STFS(R(21) + 28, 31);
                            STFS(R(21) + 12, 31);
                        }
                        R(3) = R(20);
                        R(4) = R(17);
                        BL(0x80250184u, hle_fn_802380D0);
                    }
                    NV_R(17, R(17) + 48);
                    NV_R(20, R(20) + 36);
                    NV_R(18, R(18) + 4);
                    NV_R(21, R(21) + 48);
                    NV_R(23, R(23) + 48);
                    NV_R(24, R(24) + 1);
                } else {
                    break;
                }
            }
        }
        R(3) = R(15);
        R(4) = R(14);
        BL(0x802501E4u, hle_DCFlushRangeNoSync);
        if (CMPS(R(16), 0) != 0) {
            R(4) = gm_u32(R(1) + 64);
            R(3) = R(16);
            BL(0x802501F8u, hle_DCFlushRangeNoSync);
            if (CMPS(R(22), 0) != 0) {
                R(3) = R(22);
                R(4) = R(14);
                BL(0x8025020Cu, hle_DCFlushRangeNoSync);
            }
        }
    }
    R(11) = R(1) + 144;
    BL(0x8025021Cu, __restore_gpr_802DCD8C);
}

/* 0x80250710: calls DCInvalidateRange, fn_80250DE0, LCQueueWait, fn_8022B3C0, OSYieldThread,
 * fn_801AC810, fn_801C0610, PSMTXConcat, nw4r::g3d::ResMdl::GetResNode, fn_80242A40, PSMTXIdentity,
 * fn_8022B3D0, PSMTXCopy, fn_802380D0, fn_80242930, fn_80242840; virtual calls; a 224-byte frame */
static void g3d_50710(GM_CTX) {
    I2_FN(0x80250710u);
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    gm_set_u32(R(1) + 8, R(3));
    NV_R(15, R(5));
    NV_R(16, R(8));
    gm_set_u32(R(1) + 12, R(4));
    NV_R(17, R(9));
    NV_R(18, R(10));
    gm_set_u32(R(1) + 16, R(6));
    gm_set_u32(R(1) + 20, R(7));
    if (!CR_BIT(ctx, 2)) {
        R(5) = (int32_t)R(7) * 48;
        R(0) = 0xE0000000u;
        gm_set_u32(R(1) + 116, R(0));
        R(4) = R(0);
        R(5) = R(5) + 31;
        R(0) = R(4) + 4096;
        NV_R(14, R(4) + 2048);
        NV_R(19, R(5) & 0xFFFFFFE0u);
        R(4) = gm_u32(R(1) + 116);
        gm_set_u32(R(1) + 112, R(0));
        R(0) = R(4) + 6144;
        R(5) = gm_u32(R(1) + 116);
        gm_set_u32(R(1) + 108, R(0));
        R(4) = R(19);
        R(0) = R(5) + 8192;
        gm_set_u32(R(1) + 104, R(0));
        R(0) = R(5) + 10240;
        gm_set_u32(R(1) + 100, R(0));
        R(0) = R(5) + 12288;
        gm_set_u32(R(1) + 96, R(0));
        R(0) = R(5) + 14336;
        gm_set_u32(R(1) + 92, R(0));
        BL(0x802507B0u, DCInvalidateRange_801AC440);
        R(0) = gm_u32(R(1) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = 1;
        gm_set_u32(R(1) + 88, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(1) + 20);
            R(3) = gm_u32(R(1) + 12);
            R(4) = (int32_t)R(0) * 36;
            R(0) = 2;
            gm_set_u32(R(1) + 88, R(0));
            R(0) = R(4) + 31;
            R(4) = R(0) & 0xFFFFFFE0u;
            BL(0x802507E4u, DCInvalidateRange_801AC440);
            if (CMPS(R(18), 0) != 0) {
                R(0) = 3;
                gm_set_u32(R(1) + 88, R(0));
                R(3) = R(18);
                R(4) = R(19);
                BL(0x80250800u, DCInvalidateRange_801AC440);
            }
        }
        BL(0x80250804u, hle_fn_80250DE0);
        NV_R(29, R(3));
        R(3) = 0;
        BL(0x80250810u, LCQueueWait_801AC820);
        R(0) = gm_u32(R(1) + 20);
        R(4) = R(15);
        R(3) = 0xE0000000u;
        R(5) = 60;
        if (CMPU(R(0), 0x28u) <= 0) {
            R(5) = rotl32(R(19), 27) & 0x7FFFFFFu;
        }
        BL(0x80250830u, hle_fn_8022B3C0);
        R(0) = gm_u32(R(1) + 20);
        if (CMPU(R(0), 0x14u) <= 0) {
            R(3) = 0;
            BL(0x8025085Cu, LCQueueWait_801AC820);
        } else {
            for (;;) {
                BL(0x80250848u, fn_801AC810);
                if (CMPS(R(3), 0) != 0) {
                    GM_LOOP();
                    BL(0x80250844u, OSYieldThread_801B50F0);
                } else {
                    break;
                }
            }
        }
        R(0) = gm_u32(R(1) + 12);
        NV_R(30, GM_HA(D_802F8ED0));
        gm_set_u32(R(1) + 124, R(0));
        R(0) = 0;
        LFS(31, F_0_E6C8);
        NV_R(30, D_802F8ED0);
        gm_set_u32(R(1) + 132, R(0));
        R(0) = 0;
        NV_R(21, 0);
        NV_R(31, 0);
        gm_set_u32(R(1) + 120, R(18));
        gm_set_u32(R(1) + 128, R(0));
        for (;;) {
            R(0) = gm_u32(R(1) + 20);
            if (CMPU(R(21), R(0)) < 0) {
                GM_LOOP();
                R(0) = gm_u32(R(1) + 20);
                NV_R(19, R(0) - R(21));
                cr_cmp_u(ctx, 0, R(19), 0x28u);
                NV_R(20, R(19));
                if (!CR_BIT(ctx, 1)) {
                    R(4) = (int32_t)R(19) * 48;
                    R(3) = (int32_t)R(19) * 36;
                    R(0) = R(4) + 31;
                    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                    gm_set_u32(R(1) + 84, R(0));
                    R(3) = R(3) + 31;
                    R(0) = rotl32(R(3), 27) & 0x7FFFFFFu;
                    gm_set_u32(R(1) + 80, R(0));
                } else {
                    R(0) = 60;
                    gm_set_u32(R(1) + 84, R(0));
                    R(0) = 45;
                    NV_R(20, 40);
                    gm_set_u32(R(1) + 80, R(0));
                }
                R(3) = gm_u32(R(1) + 88);
                BL(0x802508E4u, LCQueueWait_801AC820);
                R(0) = gm_u32(R(1) + 20);
                R(3) = R(21) + 40;
                if (CMPU(R(3), R(0)) < 0) {
                    R(5) = R(19) - 40;
                    R(0) = gm_u32(R(1) + 128);
                    cr_cmp_u(ctx, 0, R(5), 0x28u);
                    R(3) = gm_u32(R(1) + 104);
                    R(4) = R(0) + R(15);
                    R(4) = R(4) + 1920;
                    if (!CR_BIT(ctx, 1)) {
                        R(5) = (int32_t)R(5) * 48;
                        R(0) = R(5) + 31;
                        R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
                    } else {
                        R(5) = 60;
                    }
                    BL(0x80250928u, hle_fn_8022B3C0);
                }
                if (CMPU(R(20), 0x1u) <= 0) {
                    R(4) = gm_u32(R(1) + 116);
                    R(3) = R(16);
                    R(5) = R(14);
                    BL(0x80250958u, PSMTXConcat_801C0540);
                } else {
                    R(4) = gm_u32(R(1) + 116);
                    R(3) = R(16);
                    R(5) = R(14);
                    R(6) = R(20);
                    BL(0x80250944u, fn_801C0610);
                }
                R(0) = gm_u32(R(1) + 16);
                NV_R(27, R(14));
                NV_R(25, R(14));
                NV_R(19, 0);
                NV_R(22, R(0) + R(31));
                R(0) = gm_u32(R(1) + 132);
                NV_R(28, R(22));
                NV_R(26, 0);
                NV_R(24, R(29) + R(0));
                for (;;) {
                    if (CMPU(R(19), R(20)) < 0) {
                        GM_LOOP();
                        R(8) = gm_u32(R(28) + 0);
                        R(0) = R(8) & 0xFFu;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(17) + 0);
                            R(3) = R(3) + 76;
                            R(0) = gm_u32(R(3) + 36);
                            R(0) = R(3) + R(0);
                            R(0) = R(0) + R(31);
                            R(3) = R(0) + R(26);
                            R(4) = gm_u32(R(3) + 4);
                            if (CMPS(R(4), 0) >= 0) {
                                R(3) = R(17);
                                BL(0x80250A9Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
                                if (CMPS(R(3), 0) != 0) {
                                    R(0) = gm_u32(R(3) + 20);
                                    R(0) = R(0) & 0x400u;
                                    CR0(ctx, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(4) = gm_u32(R(3) + 28);
                                        R(3) = R(17);
                                        BL(0x80250ABCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
                                        if (CMPS(R(3), 0) == 0) {
                                            R(3) = 0;
                                        } else {
                                            R(3) = gm_u32(R(3) + 16);
                                        }
                                        R(0) = R(21) + R(19);
                                        R(5) = R(27);
                                        R(3) = (int32_t)R(3) * 48;
                                        R(0) = (int32_t)R(0) * 48;
                                        R(3) = R(29) + R(3);
                                        R(4) = R(15) + R(0);
                                        BL(0x80250AECu, PSMTXConcat_801C0540);
                                    }
                                }
                            }
                        } else {
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(5) = gm_u32(R(17) + 0);
                            R(12) = gm_u32(R(30) + R(0));
                            R(3) = R(27);
                            gm_set_u32(R(1) + 24, R(5));
                            R(5) = rotl32(R(8), 3) & 0x1u;
                            R(4) = R(15);
                            R(6) = R(16);
                            R(7) = R(1) + 24;
                            R(8) = R(21) + R(19);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802509BCu; ppc_call_indirect(ctx, base, ctx->ctr);
                            R(4) = gm_u32(R(17) + 0);
                            R(3) = R(17);
                            R(4) = R(4) + 76;
                            R(0) = gm_u32(R(4) + 36);
                            R(0) = R(4) + R(0);
                            R(0) = R(0) + R(31);
                            R(4) = R(0) + R(26);
                            R(4) = gm_u32(R(4) + 4);
                            BL(0x802509E0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
                            R(0) = (uint32_t)-(int32_t)R(3);
                            R(0) = R(0) |R(3);
                            R(0) = rotl32(R(0), 1) & 0x1u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(3) + 96);
                                if (CMPS(R(0), 0) == 0) {
                                    R(0) = 0;
                                } else {
                                    R(0) = R(3) + R(0);
                                }
                                R(3) = (uint32_t)-(int32_t)R(0);
                                R(0) = R(3) |R(0);
                                R(0) = rotl32(R(0), 1) & 0x1u;
                            }
                            if (CMPS(R(0), 0) != 0) {
                                R(0) = R(21) + R(19);
                                R(3) = R(1) + 32;
                                NV_R(23, (int32_t)R(0) * 48);
                                R(4) = R(15) + R(23);
                                BL(0x80250A30u, hle_fn_80242A40);
                                if (CMPU(R(3), 0x1u) != 0) {
                                    R(3) = R(29) + R(23);
                                    BL(0x80250A54u, PSMTXIdentity_801C04D0);
                                    LFS(0, R(16) + 12);
                                    STFS(R(24) + 12, 0);
                                    LFS(0, R(16) + 28);
                                    STFS(R(24) + 28, 0);
                                    LFS(0, R(16) + 44);
                                    STFS(R(24) + 44, 0);
                                } else {
                                    R(3) = R(25);
                                    R(4) = R(1) + 32;
                                    R(5) = R(29) + R(23);
                                    BL(0x80250A48u, PSMTXConcat_801C0540);
                                }
                            }
                        }
                        NV_R(28, R(28) + 4);
                        NV_R(27, R(27) + 48);
                        NV_R(26, R(26) + 4);
                        NV_R(25, R(25) + 48);
                        NV_R(24, R(24) + 48);
                        NV_R(19, R(19) + 1);
                    } else {
                        break;
                    }
                }
                R(3) = gm_u32(R(1) + 8);
                R(4) = R(14);
                R(5) = gm_u32(R(1) + 84);
                BL(0x80250B1Cu, hle_fn_8022B3D0);
                R(0) = gm_u32(R(1) + 12);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(24, gm_u32(R(1) + 108));
                    NV_R(19, R(14));
                    NV_R(23, gm_u32(R(1) + 112));
                    NV_R(26, 0);
                    NV_R(25, R(24));
                    for (;;) {
                        if (CMPU(R(26), R(20)) < 0) {
                            GM_LOOP();
                            R(0) = gm_u32(R(22) + 0);
                            R(0) = R(0) & 0x20000000u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                if (CMPS(R(18), 0) == 0) {
                                    R(3) = R(23);
                                    R(4) = R(19);
                                    BL(0x80250BACu, hle_fn_80242840);
                                } else {
                                    R(3) = R(24);
                                    R(4) = R(19);
                                    BL(0x80250B90u, hle_fn_80242930);
                                    R(3) = R(23);
                                    R(4) = R(25);
                                    BL(0x80250B9Cu, hle_fn_802380D0);
                                }
                            } else {
                                if (CMPS(R(18), 0) != 0) {
                                    R(3) = R(19);
                                    R(4) = R(24);
                                    BL(0x80250B60u, PSMTXCopy_801C0500);
                                    STFS(R(24) + 44, 31);
                                    STFS(R(24) + 28, 31);
                                    STFS(R(24) + 12, 31);
                                }
                                R(3) = R(23);
                                R(4) = R(19);
                                BL(0x80250B78u, hle_fn_802380D0);
                            }
                            NV_R(19, R(19) + 48);
                            NV_R(23, R(23) + 36);
                            NV_R(22, R(22) + 4);
                            NV_R(24, R(24) + 48);
                            NV_R(25, R(25) + 48);
                            NV_R(26, R(26) + 1);
                        } else {
                            break;
                        }
                    }
                }
                R(0) = gm_u32(R(1) + 12);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(1) + 124);
                    R(4) = gm_u32(R(1) + 112);
                    R(5) = gm_u32(R(1) + 80);
                    BL(0x80250BE8u, hle_fn_8022B3D0);
                    if (CMPS(R(18), 0) != 0) {
                        R(3) = gm_u32(R(1) + 120);
                        R(4) = gm_u32(R(1) + 108);
                        R(5) = gm_u32(R(1) + 84);
                        BL(0x80250C00u, hle_fn_8022B3D0);
                    }
                }
                R(0) = gm_u32(R(1) + 104);
                R(4) = R(14);
                R(3) = gm_u32(R(1) + 116);
                NV_R(21, R(21) + 40);
                gm_set_u32(R(1) + 104, R(3));
                NV_R(31, R(31) + 160);
                R(3) = gm_u32(R(1) + 128);
                gm_set_u32(R(1) + 116, R(0));
                R(3) = R(3) + 1920;
                NV_R(14, gm_u32(R(1) + 100));
                gm_set_u32(R(1) + 128, R(3));
                R(3) = gm_u32(R(1) + 8);
                R(5) = gm_u32(R(1) + 112);
                R(0) = gm_u32(R(1) + 96);
                R(3) = R(3) + 1920;
                gm_set_u32(R(1) + 8, R(3));
                R(3) = gm_u32(R(1) + 124);
                gm_set_u32(R(1) + 112, R(0));
                R(3) = R(3) + 1440;
                R(6) = gm_u32(R(1) + 108);
                R(0) = gm_u32(R(1) + 92);
                gm_set_u32(R(1) + 124, R(3));
                R(3) = gm_u32(R(1) + 120);
                gm_set_u32(R(1) + 108, R(0));
                R(3) = R(3) + 1920;
                gm_set_u32(R(1) + 120, R(3));
                R(3) = gm_u32(R(1) + 132);
                gm_set_u32(R(1) + 100, R(4));
                R(3) = R(3) + 1920;
                gm_set_u32(R(1) + 96, R(5));
                gm_set_u32(R(1) + 92, R(6));
                gm_set_u32(R(1) + 132, R(3));
            } else {
                break;
            }
        }
    }
    R(11) = R(1) + 208;
    BL(0x80250C9Cu, __restore_gpr_802DCD8C);
}

/* 0x80250D40: calls fn_80254910, PSMTXIdentity; a 16-byte frame */
static void g3d_50d40(GM_CTX) {
    I2_FN(0x80250D40u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80250D60u, hle_fn_80254910);
    R(0) = cntlzw(R(3));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(30);
            BL(0x80250D7Cu, PSMTXIdentity_801C04D0);
        }
    }
}

/* 0x80252020: calls nw4r::g3d::ResMdl::GetResNode, fn_8023B950, fn_8023B800, fn_80251930,
 * fn_8024E180; a 80-byte frame */
static void g3d_52020(GM_CTX) {
    I2_FN(0x80252020u);
    R(0) = R(5) & 0x8u;
    CR0(ctx, R(0));
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(27, 0);
    NV_R(26, 1);
    if (!CR_BIT(ctx, 2)) {
        NV_R(26, R(26) | 0x8u);
    }
    R(0) = R(5) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(26, R(26) | 0x10u);
    }
    NV_R(28, R(26) | 0x10u);
    NV_R(31, R(1) + 8);
    NV_R(30, R(1) + 12);
    NV_R(29, R(1) + 16);
    for (;;) {
        R(0) = gm_u8(R(25) + 0);
        if (CMPU(R(0), 0x1u) != 0) {
            GM_LOOP();
            R(0) = gm_u8(R(25) + 5);
            R(3) = R(24);
            R(4) = gm_u8(R(25) + 6);
            R(4) = (rotl32(R(0), 8) & 0xFF00u) | (R(4) & ~0xFF00u);
            BL(0x80252084u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            R(0) = gm_u8(R(25) + 3);
            NV_R(21, R(3));
            R(4) = gm_u8(R(25) + 4);
            R(3) = R(24);
            R(4) = (rotl32(R(0), 8) & 0xFF00u) | (R(4) & ~0xFF00u);
            BL(0x8025209Cu, hle_fn_8023B950);
            cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
            NV_R(22, R(3));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
            } else {
                R(0) = gm_u32(R(21) + 20);
                R(0) = rotl32(R(0), 24) & 0x1u;
            }
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(22) + 52);
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(25) + 1);
                    R(3) = R(24);
                    R(4) = gm_u8(R(25) + 2);
                    R(4) = (rotl32(R(0), 8) & 0xFF00u) | (R(4) & ~0xFF00u);
                    BL(0x802520E0u, hle_fn_8023B800);
                    cr_cmp_u(ctx, 0, R(3), R(27));
                    gm_set_u32(R(1) + 8, R(22));
                    NV_R(27, R(3));
                    NV_R(23, R(26));
                    gm_set_u32(R(1) + 12, R(21));
                    gm_set_u32(R(1) + 16, R(3));
                    if (CR_BIT(ctx, 2)) {
                        NV_R(23, R(28));
                    }
                    gm_set_u32(R(1) + 20, R(22));
                    R(3) = R(29);
                    R(4) = R(30);
                    R(5) = R(31);
                    gm_set_u32(R(1) + 24, R(27));
                    BL(0x80252118u, hle_fn_80251930);
                    R(9) = R(3);
                    R(7) = R(23);
                    R(3) = R(1) + 24;
                    R(4) = R(1) + 20;
                    R(5) = 0;
                    R(6) = 0;
                    R(8) = 0;
                    BL(0x80252138u, hle_fn_8024E180);
                }
            }
            NV_R(25, R(25) + 8);
        } else {
            R(11) = R(1) + 80;
            return;
        }
    }
}

/* 0x80252330: calls fn_8023B950, fn_8023B800, nw4r::g3d::ResMdl::GetResNode, fn_80251930,
 * fn_8024E180; a 80-byte frame */
static void g3d_52330(GM_CTX) {
    I2_FN(0x80252330u);
    R(0) = R(6) & 0x8u;
    CR0(ctx, R(0));
    NV_R(20, R(3));
    NV_R(21, R(5));
    NV_R(31, 0);
    NV_R(22, 1);
    if (!CR_BIT(ctx, 2)) {
        NV_R(22, R(22) | 0x8u);
    }
    R(0) = R(6) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(22, R(22) | 0x10u);
    }
    NV_R(25, R(4));
    NV_R(24, R(22) | 0x10u);
    NV_R(28, R(1) + 8);
    NV_R(27, R(1) + 12);
    NV_R(26, R(1) + 16);
    NV_R(23, 0);
    for (;;) {
        if (CMPU(R(23), R(21)) < 0) {
            GM_LOOP();
            R(4) = gm_u16(R(25) + 10);
            R(3) = R(20);
            BL(0x80252394u, hle_fn_8023B950);
            R(0) = gm_u32(R(3) + 52);
            NV_R(29, R(3));
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u16(R(25) + 8);
                R(3) = R(20);
                BL(0x802523B0u, hle_fn_8023B800);
                R(4) = gm_u16(R(25) + 6);
                NV_R(30, R(3));
                R(3) = R(20);
                BL(0x802523C0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
                cr_cmp_u(ctx, 0, R(30), R(31));
                gm_set_u32(R(1) + 8, R(29));
                NV_R(31, R(22));
                gm_set_u32(R(1) + 12, R(3));
                gm_set_u32(R(1) + 16, R(30));
                if (CR_BIT(ctx, 2)) {
                    NV_R(31, R(24));
                }
                gm_set_u32(R(1) + 20, R(29));
                R(3) = R(26);
                R(4) = R(27);
                R(5) = R(28);
                gm_set_u32(R(1) + 24, R(30));
                BL(0x802523F4u, hle_fn_80251930);
                R(9) = R(3);
                R(7) = R(31);
                R(3) = R(1) + 24;
                R(4) = R(1) + 20;
                R(5) = 0;
                R(6) = 0;
                R(8) = 0;
                BL(0x80252414u, hle_fn_8024E180);
                NV_R(31, R(30));
            }
            NV_R(25, R(25) + 12);
            NV_R(23, R(23) + 1);
        } else {
            R(11) = R(1) + 80;
            return;
        }
    }
}

/* 0x80252940: a leaf */
static void g3d_52940(GM_CTX) {
    R(0) = gm_u16(R(4) + 4);
    R(5) = gm_u16(R(3) + 4);
    if (CMPU(R(5), R(0)) >= 0) {
        if (!CR_BIT(ctx, 1)) {
            LFS(1, R(3) + 0);
            LFS(0, R(4) + 0);
            cr_fcmp(ctx, 0, F(1), F(0));
            R(3) = ctx->cr;
            R(3) = rotl32(R(3), 2) & 0x1u;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80252FB0: calls fn_80253570, fn_80252FB0; virtual calls; a 128-byte frame */
static void g3d_52fb0(GM_CTX) {
    I2_FN(0x80252FB0u);
    NV_R(23, GM_HA(D_2AAAAAAB));
    R(6) = GM_HA(D_66666667);
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(31, D_66666667);
    NV_R(30, D_2AAAAAAB);
    for (;;) {
        R(0) = R(25) - R(24);
        R(0) = ((int64_t)(int32_t)R(30) * (int32_t)R(0)) >> 32;
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        R(3) = rotl32(R(0), 1) & 0x1u;
        R(7) = R(0) + R(3);
        if (CMPS(R(7), 1) <= 0) {
            R(11) = R(1) + 128;
            return;
        } else {
            if (CMPS(R(7), 20) > 0) {
                R(4) = gm_u32(D_80429A24);
                { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
                { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(5) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                R(0) = ((int64_t)(int32_t)R(31) * (int32_t)R(4)) >> 32;
                R(6) = R(4) + 1;
                cr_cmp_s(ctx, 0, (int32_t)R(6), 5);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
                R(3) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(3);
                R(0) = (int32_t)R(0) * 5;
                R(0) = R(4) - R(0);
                R(0) = R(5) + R(0);
                R(0) = (int32_t)R(0) * 12;
                R(3) = R(24) + R(0);
                if (!CR_BIT(ctx, 0)) {
                    R(6) = -4;
                }
                R(4) = ((int64_t)(int32_t)R(31) * (int32_t)R(6)) >> 32;
                R(0) = R(6) + 1;
                R(5) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                gm_set_u32(D_80429A24, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                R(0) = R(5) - R(7);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
                { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(5) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
                R(4) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(4);
                R(0) = (int32_t)R(0) * 5;
                R(0) = R(6) - R(0);
                R(0) = R(5) + R(0);
                R(0) = (int32_t)R(0) * 12;
                R(4) = R(24) + R(0);
                if (!CR_BIT(ctx, 0)) {
                    R(6) = -4;
                    gm_set_u32(D_80429A24, R(6));
                }
                NV_R(27, R(25) - 12);
                R(6) = R(26);
                R(5) = R(27);
                BL(0x80253170u, hle_fn_80253570);
                NV_R(29, R(24));
                NV_R(28, R(27));
                for (;;) {
                    R(12) = gm_u32(R(26) + 0);
                    R(3) = R(29);
                    R(4) = R(27);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80253194u; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 0) != 0) {
                        GM_LOOP();
                        NV_R(29, R(29) + 12);
                    } else {
                        break;
                    }
                }
                for (;;) {
                    NV_R(28, R(28) - 12);
                    if (CMPU(R(29), R(28)) == 0) {
                        break;
                    } else {
                        R(12) = gm_u32(R(26) + 0);
                        R(3) = R(28);
                        R(4) = R(27);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802531BCu; ppc_call_indirect(ctx, base, ctx->ctr);
                        if (CMPS(R(3), 0) == 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                }
                if (CMPU(R(29), R(28)) < 0) {
                    R(5) = gm_u32(R(29) + 0);
                    R(3) = gm_u32(R(29) + 4);
                    R(4) = gm_u32(R(29) + 8);
                    LFS(0, R(28) + 0);
                    STFS(R(29) + 0, 0);
                    R(0) = gm_u16(R(28) + 4);
                    gm_set_u16(R(29) + 4, R(0));
                    R(0) = gm_u16(R(28) + 6);
                    gm_set_u16(R(29) + 6, R(0));
                    R(0) = gm_u16(R(28) + 8);
                    gm_set_u32(R(1) + 56, R(5));
                    gm_set_u16(R(29) + 8, R(0));
                    LFS(0, R(1) + 56);
                    gm_set_u32(R(1) + 60, R(3));
                    R(3) = gm_u16(R(28) + 10);
                    gm_set_u16(R(29) + 10, R(3));
                    NV_R(29, R(29) + 12);
                    R(0) = gm_u16(R(1) + 60);
                    gm_set_u32(R(1) + 64, R(4));
                    R(4) = gm_u16(R(1) + 62);
                    STFS(R(28) + 0, 0);
                    R(3) = gm_u16(R(1) + 64);
                    gm_set_u16(R(28) + 4, R(0));
                    R(0) = gm_u16(R(1) + 66);
                    gm_set_u16(R(28) + 6, R(4));
                    gm_set_u16(R(28) + 8, R(3));
                    gm_set_u16(R(28) + 10, R(0));
                    for (;;) {
                        R(12) = gm_u32(R(26) + 0);
                        R(3) = R(29);
                        R(4) = R(27);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80253254u; ppc_call_indirect(ctx, base, ctx->ctr);
                        if (CMPS(R(3), 0) != 0) {
                            GM_LOOP();
                            NV_R(29, R(29) + 12);
                        } else {
                            for (;;) {
                                R(12) = gm_u32(R(26) + 0);
                                NV_R(28, R(28) - 12);
                                R(3) = R(28);
                                R(4) = R(27);
                                ctx->ctr = R(12);
                                ctx->lr = 0x80253274u; ppc_call_indirect(ctx, base, ctx->ctr);
                                if (CMPS(R(3), 0) == 0) {
                                    GM_LOOP();
                                } else {
                                    break;
                                }
                            }
                            if (CMPU(R(29), R(28)) >= 0) {
                                break;
                            } else {
                                R(5) = gm_u32(R(29) + 0);
                                R(3) = gm_u32(R(29) + 4);
                                R(4) = gm_u32(R(29) + 8);
                                LFS(0, R(28) + 0);
                                STFS(R(29) + 0, 0);
                                R(0) = gm_u16(R(28) + 4);
                                gm_set_u16(R(29) + 4, R(0));
                                R(0) = gm_u16(R(28) + 6);
                                gm_set_u16(R(29) + 6, R(0));
                                R(0) = gm_u16(R(28) + 8);
                                gm_set_u32(R(1) + 44, R(5));
                                gm_set_u16(R(29) + 8, R(0));
                                LFS(0, R(1) + 44);
                                gm_set_u32(R(1) + 48, R(3));
                                R(3) = gm_u16(R(28) + 10);
                                gm_set_u16(R(29) + 10, R(3));
                                NV_R(29, R(29) + 12);
                                R(0) = gm_u16(R(1) + 48);
                                gm_set_u32(R(1) + 52, R(4));
                                R(4) = gm_u16(R(1) + 50);
                                STFS(R(28) + 0, 0);
                                R(3) = gm_u16(R(1) + 52);
                                gm_set_u16(R(28) + 4, R(0));
                                R(0) = gm_u16(R(1) + 54);
                                gm_set_u16(R(28) + 6, R(4));
                                gm_set_u16(R(28) + 8, R(3));
                                gm_set_u16(R(28) + 10, R(0));
                                GM_LOOP();
                            }
                        }
                    }
                }
                if (CMPU(R(29), R(24)) != 0) {
                    R(0) = R(29) - R(24);
                    R(4) = R(23) - 21845;
                    R(3) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
                    R(0) = R(25) - R(29);
                    R(0) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
                    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
                    R(4) = rotl32(R(3), 1) & 0x1u;
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
                    R(4) = R(3) + R(4);
                    R(3) = rotl32(R(0), 1) & 0x1u;
                    R(0) = R(0) + R(3);
                    if (CMPS(R(4), R(0)) >= 0) {
                        R(3) = R(29);
                        R(4) = R(25);
                        R(5) = R(26);
                        BL(0x8025354Cu, hle_fn_80252FB0);
                        NV_R(25, R(29));
                        GM_LOOP();
                    } else {
                        R(3) = R(24);
                        R(4) = R(29);
                        R(5) = R(26);
                        BL(0x80253534u, hle_fn_80252FB0);
                        NV_R(24, R(29));
                        GM_LOOP();
                    }
                } else {
                    R(7) = gm_u32(R(29) + 0);
                    NV_R(28, R(25) - 12);
                    R(5) = gm_u32(R(29) + 4);
                    R(3) = R(24);
                    R(6) = gm_u32(R(29) + 8);
                    R(4) = R(28);
                    LFS(0, R(27) + 0);
                    STFS(R(29) + 0, 0);
                    R(0) = gm_u16(R(27) + 4);
                    gm_set_u16(R(29) + 4, R(0));
                    R(0) = gm_u16(R(27) + 6);
                    gm_set_u16(R(29) + 6, R(0));
                    R(0) = gm_u16(R(27) + 8);
                    gm_set_u32(R(1) + 32, R(7));
                    gm_set_u16(R(29) + 8, R(0));
                    LFS(0, R(1) + 32);
                    gm_set_u32(R(1) + 36, R(5));
                    R(5) = gm_u16(R(27) + 10);
                    gm_set_u16(R(29) + 10, R(5));
                    R(0) = gm_u16(R(1) + 36);
                    gm_set_u32(R(1) + 40, R(6));
                    R(6) = gm_u16(R(1) + 38);
                    STFS(R(27) + 0, 0);
                    R(5) = gm_u16(R(1) + 40);
                    gm_set_u16(R(27) + 4, R(0));
                    R(0) = gm_u16(R(1) + 42);
                    gm_set_u16(R(27) + 6, R(6));
                    gm_set_u16(R(27) + 8, R(5));
                    gm_set_u16(R(27) + 10, R(0));
                    R(12) = gm_u32(R(26) + 0);
                    ctx->ctr = R(12);
                    NV_R(29, R(29) + 12);
                    ctx->lr = 0x80253380u; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 0) == 0) {
                        for (;;) {
                            if (CMPU(R(29), R(25)) == 0) {
                                break;
                            } else {
                                R(12) = gm_u32(R(26) + 0);
                                R(3) = R(24);
                                R(4) = R(29);
                                ctx->ctr = R(12);
                                ctx->lr = 0x802533ACu; ppc_call_indirect(ctx, base, ctx->ctr);
                                if (CMPS(R(3), 0) == 0) {
                                    GM_LOOP();
                                    NV_R(29, R(29) + 12);
                                } else {
                                    break;
                                }
                            }
                        }
                        if (CMPU(R(29), R(28)) < 0) {
                            R(5) = gm_u32(R(29) + 0);
                            R(3) = gm_u32(R(29) + 4);
                            R(4) = gm_u32(R(29) + 8);
                            LFS(0, R(28) + 0);
                            STFS(R(29) + 0, 0);
                            R(0) = gm_u16(R(28) + 4);
                            gm_set_u16(R(29) + 4, R(0));
                            R(0) = gm_u16(R(28) + 6);
                            gm_set_u16(R(29) + 6, R(0));
                            R(0) = gm_u16(R(28) + 8);
                            gm_set_u32(R(1) + 20, R(5));
                            gm_set_u16(R(29) + 8, R(0));
                            LFS(0, R(1) + 20);
                            gm_set_u32(R(1) + 24, R(3));
                            R(3) = gm_u16(R(28) + 10);
                            gm_set_u16(R(29) + 10, R(3));
                            R(0) = gm_u16(R(1) + 24);
                            gm_set_u32(R(1) + 28, R(4));
                            R(4) = gm_u16(R(1) + 26);
                            STFS(R(28) + 0, 0);
                            R(3) = gm_u16(R(1) + 28);
                            gm_set_u16(R(28) + 4, R(0));
                            R(0) = gm_u16(R(1) + 30);
                            gm_set_u16(R(28) + 6, R(4));
                            gm_set_u16(R(28) + 8, R(3));
                            gm_set_u16(R(28) + 10, R(0));
                        }
                    }
                    if (CMPU(R(29), R(28)) < 0) {
                        for (;;) {
                            R(12) = gm_u32(R(26) + 0);
                            R(3) = R(24);
                            R(4) = R(29);
                            ctx->ctr = R(12);
                            ctx->lr = 0x80253448u; ppc_call_indirect(ctx, base, ctx->ctr);
                            if (CMPS(R(3), 0) == 0) {
                                GM_LOOP();
                                NV_R(29, R(29) + 12);
                            } else {
                                for (;;) {
                                    R(12) = gm_u32(R(26) + 0);
                                    NV_R(28, R(28) - 12);
                                    R(3) = R(24);
                                    R(4) = R(28);
                                    ctx->ctr = R(12);
                                    ctx->lr = 0x80253468u; ppc_call_indirect(ctx, base, ctx->ctr);
                                    if (CMPS(R(3), 0) != 0) {
                                        GM_LOOP();
                                    } else {
                                        break;
                                    }
                                }
                                if (CMPU(R(29), R(28)) >= 0) {
                                    break;
                                } else {
                                    R(5) = gm_u32(R(29) + 0);
                                    R(3) = gm_u32(R(29) + 4);
                                    R(4) = gm_u32(R(29) + 8);
                                    LFS(0, R(28) + 0);
                                    STFS(R(29) + 0, 0);
                                    R(0) = gm_u16(R(28) + 4);
                                    gm_set_u16(R(29) + 4, R(0));
                                    R(0) = gm_u16(R(28) + 6);
                                    gm_set_u16(R(29) + 6, R(0));
                                    R(0) = gm_u16(R(28) + 8);
                                    gm_set_u32(R(1) + 8, R(5));
                                    gm_set_u16(R(29) + 8, R(0));
                                    LFS(0, R(1) + 8);
                                    gm_set_u32(R(1) + 12, R(3));
                                    R(3) = gm_u16(R(28) + 10);
                                    gm_set_u16(R(29) + 10, R(3));
                                    NV_R(29, R(29) + 12);
                                    R(0) = gm_u16(R(1) + 12);
                                    gm_set_u32(R(1) + 16, R(4));
                                    R(4) = gm_u16(R(1) + 14);
                                    STFS(R(28) + 0, 0);
                                    R(3) = gm_u16(R(1) + 16);
                                    gm_set_u16(R(28) + 4, R(0));
                                    R(0) = gm_u16(R(1) + 18);
                                    gm_set_u16(R(28) + 6, R(4));
                                    gm_set_u16(R(28) + 8, R(3));
                                    gm_set_u16(R(28) + 10, R(0));
                                    GM_LOOP();
                                }
                            }
                        }
                    }
                    NV_R(24, R(29));
                    GM_LOOP();
                }
            } else {
                if (CMPU(R(24), R(25)) == 0) {
                    R(11) = R(1) + 128;
                    return;
                } else {
                    NV_R(23, R(25) - 12);
                    for (;;) {
                        if (CMPU(R(24), R(23)) != 0) {
                            GM_LOOP();
                            cr_cmp_u(ctx, 0, R(24), R(25));
                            NV_R(27, R(24));
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(28, R(24) + 12);
                                for (;;) {
                                    if (CMPU(R(28), R(25)) != 0) {
                                        GM_LOOP();
                                        R(12) = gm_u32(R(26) + 0);
                                        R(3) = R(28);
                                        R(4) = R(27);
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x8025303Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                                        if (CMPS(R(3), 0) != 0) {
                                            NV_R(27, R(28));
                                        }
                                        NV_R(28, R(28) + 12);
                                    } else {
                                        break;
                                    }
                                }
                            }
                            if (CMPU(R(27), R(24)) != 0) {
                                R(5) = gm_u32(R(27) + 0);
                                R(3) = gm_u32(R(27) + 4);
                                R(4) = gm_u32(R(27) + 8);
                                LFS(0, R(24) + 0);
                                STFS(R(27) + 0, 0);
                                R(0) = gm_u16(R(24) + 4);
                                gm_set_u16(R(27) + 4, R(0));
                                R(0) = gm_u16(R(24) + 6);
                                gm_set_u16(R(27) + 6, R(0));
                                R(0) = gm_u16(R(24) + 8);
                                gm_set_u32(R(1) + 68, R(5));
                                gm_set_u16(R(27) + 8, R(0));
                                LFS(0, R(1) + 68);
                                gm_set_u32(R(1) + 72, R(3));
                                R(3) = gm_u16(R(24) + 10);
                                gm_set_u16(R(27) + 10, R(3));
                                R(0) = gm_u16(R(1) + 72);
                                gm_set_u32(R(1) + 76, R(4));
                                R(4) = gm_u16(R(1) + 74);
                                STFS(R(24) + 0, 0);
                                R(3) = gm_u16(R(1) + 76);
                                gm_set_u16(R(24) + 4, R(0));
                                R(0) = gm_u16(R(1) + 78);
                                gm_set_u16(R(24) + 6, R(4));
                                gm_set_u16(R(24) + 8, R(3));
                                gm_set_u16(R(24) + 10, R(0));
                            }
                            NV_R(24, R(24) + 12);
                        } else {
                            break;
                        }
                    }
                    R(11) = R(1) + 128;
                    return;
                }
            }
        }
    }
}

/* 0x80253570: virtual calls; a 80-byte frame */
static void g3d_53570(GM_CTX) {
    I2_FN(0x80253570u);
    R(12) = gm_u32(R(6) + 0);
    NV_R(29, R(3));
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(27, R(6));
    R(4) = R(29);
    R(3) = R(31);
    ctx->ctr = R(12);
    ctx->lr = 0x802535A8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(27) + 0);
    R(0) = cntlzw(R(3));
    R(3) = R(30);
    R(4) = R(31);
    NV_R(28, rotl32(R(0), 27) & 0x7FFFFFFu);
    ctx->ctr = R(12);
    ctx->lr = 0x802535C4u; ppc_call_indirect(ctx, base, ctx->ctr);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    R(0) = cntlzw(R(3));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 0) != 0) {
            R(11) = R(1) + 80;
            return;
        }
    }
    if (CMPS(R(28), 0) == 0) {
        if (CMPS(R(0), 0) == 0) {
            R(6) = gm_u32(R(29) + 0);
            LFS(0, R(30) + 0);
            STFS(R(29) + 0, 0);
            R(4) = gm_u32(R(29) + 4);
            R(0) = gm_u16(R(30) + 4);
            gm_set_u16(R(29) + 4, R(0));
            R(3) = gm_u32(R(29) + 8);
            R(0) = gm_u16(R(30) + 6);
            gm_set_u16(R(29) + 6, R(0));
            R(0) = gm_u16(R(30) + 8);
            gm_set_u16(R(29) + 8, R(0));
            gm_set_u32(R(1) + 48, R(4));
            R(0) = gm_u16(R(30) + 10);
            gm_set_u32(R(1) + 52, R(3));
            R(5) = gm_u16(R(1) + 48);
            gm_set_u16(R(29) + 10, R(0));
            R(4) = gm_u16(R(1) + 50);
            gm_set_u32(R(1) + 44, R(6));
            R(3) = gm_u16(R(1) + 52);
            LFS(0, R(1) + 44);
            R(0) = gm_u16(R(1) + 54);
            STFS(R(30) + 0, 0);
            gm_set_u16(R(30) + 4, R(5));
            gm_set_u16(R(30) + 6, R(4));
            gm_set_u16(R(30) + 8, R(3));
            gm_set_u16(R(30) + 10, R(0));
            R(11) = R(1) + 80;
            return;
        }
    }
    R(12) = gm_u32(R(27) + 0);
    R(3) = R(30);
    R(4) = R(29);
    ctx->ctr = R(12);
    ctx->lr = 0x8025366Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(6) = gm_u32(R(29) + 0);
        LFS(0, R(30) + 0);
        STFS(R(29) + 0, 0);
        R(4) = gm_u32(R(29) + 4);
        R(0) = gm_u16(R(30) + 4);
        gm_set_u16(R(29) + 4, R(0));
        R(3) = gm_u32(R(29) + 8);
        R(0) = gm_u16(R(30) + 6);
        gm_set_u16(R(29) + 6, R(0));
        R(0) = gm_u16(R(30) + 8);
        gm_set_u16(R(29) + 8, R(0));
        gm_set_u32(R(1) + 36, R(4));
        R(0) = gm_u16(R(30) + 10);
        gm_set_u32(R(1) + 40, R(3));
        R(5) = gm_u16(R(1) + 36);
        gm_set_u16(R(29) + 10, R(0));
        R(4) = gm_u16(R(1) + 38);
        gm_set_u32(R(1) + 32, R(6));
        R(3) = gm_u16(R(1) + 40);
        LFS(0, R(1) + 32);
        R(0) = gm_u16(R(1) + 42);
        STFS(R(30) + 0, 0);
        gm_set_u16(R(30) + 4, R(5));
        gm_set_u16(R(30) + 6, R(4));
        gm_set_u16(R(30) + 8, R(3));
        gm_set_u16(R(30) + 10, R(0));
    }
    if (CMPS(R(28), 0) == 0) {
        R(6) = gm_u32(R(29) + 0);
        LFS(0, R(31) + 0);
        STFS(R(29) + 0, 0);
        R(4) = gm_u32(R(29) + 4);
        R(0) = gm_u16(R(31) + 4);
        gm_set_u16(R(29) + 4, R(0));
        R(3) = gm_u32(R(29) + 8);
        R(0) = gm_u16(R(31) + 6);
        gm_set_u16(R(29) + 6, R(0));
        R(0) = gm_u16(R(31) + 8);
        gm_set_u16(R(29) + 8, R(0));
        gm_set_u32(R(1) + 12, R(4));
        R(0) = gm_u16(R(31) + 10);
        gm_set_u32(R(1) + 16, R(3));
        R(5) = gm_u16(R(1) + 12);
        gm_set_u16(R(29) + 10, R(0));
        R(4) = gm_u16(R(1) + 14);
        gm_set_u32(R(1) + 8, R(6));
        R(3) = gm_u16(R(1) + 16);
        LFS(0, R(1) + 8);
        R(0) = gm_u16(R(1) + 18);
        STFS(R(31) + 0, 0);
        gm_set_u16(R(31) + 4, R(5));
        gm_set_u16(R(31) + 6, R(4));
        gm_set_u16(R(31) + 8, R(3));
        gm_set_u16(R(31) + 10, R(0));
    } else {
        R(6) = gm_u32(R(30) + 0);
        LFS(0, R(31) + 0);
        STFS(R(30) + 0, 0);
        R(4) = gm_u32(R(30) + 4);
        R(0) = gm_u16(R(31) + 4);
        gm_set_u16(R(30) + 4, R(0));
        R(3) = gm_u32(R(30) + 8);
        R(0) = gm_u16(R(31) + 6);
        gm_set_u16(R(30) + 6, R(0));
        R(0) = gm_u16(R(31) + 8);
        gm_set_u16(R(30) + 8, R(0));
        gm_set_u32(R(1) + 24, R(4));
        R(0) = gm_u16(R(31) + 10);
        gm_set_u32(R(1) + 28, R(3));
        R(5) = gm_u16(R(1) + 24);
        gm_set_u16(R(30) + 10, R(0));
        R(4) = gm_u16(R(1) + 26);
        gm_set_u32(R(1) + 20, R(6));
        R(3) = gm_u16(R(1) + 28);
        LFS(0, R(1) + 20);
        R(0) = gm_u16(R(1) + 30);
        STFS(R(31) + 0, 0);
        gm_set_u16(R(31) + 4, R(5));
        gm_set_u16(R(31) + 6, R(4));
        gm_set_u16(R(31) + 8, R(3));
        gm_set_u16(R(31) + 10, R(0));
    }
    R(11) = R(1) + 80;
}

/* ================================================================== nw4r::g3d::Camera */

/* 0x80253E20 nw4r::g3d::Camera::SetViewportJitter: a leaf */
static void g3d_nw4r_g3d_Camera_SetViewportJitter(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    if (CMPS(R(3), 0) != 0) {
        if (CMPU(R(4), 0x1u) != 0) {
            R(0) = gm_u32(R(3) + 112);
            R(0) = R(0) & 0xFFFFFEFFu;
            gm_set_u32(R(3) + 112, R(0));
        } else {
            R(0) = gm_u32(R(3) + 112);
            R(0) = R(0) | 0x100u;
            gm_set_u32(R(3) + 112, R(0));
        }
    }
}

/* 0x80254910: calls nw4r::math::SinCosFIdx, PSMTXConcat; a 80-byte frame */
static void g3d_54910(GM_CTX) {
    I2_FN(0x80254910u);
    R(0) = rotl32(R(6), 31) & 0x7u;
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(5) + 8);
        R(3) = R(1) + 12;
        LFS(0, F_0_711111_E728);
        R(4) = R(1) + 8;
        FS(1, F(0) * F(1));
        BL(0x80254960u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
        if (CMPS(R(30), 0) == 0) {
            LFS(2, R(31) + 4);
            R(4) = R(29);
            LFS(5, F_0_E72C);
            R(5) = R(29);
            ctx->f[1].u = ctx->f[2].u ^ 0x8000000000000000ull;
            LFS(3, R(1) + 8);
            LFS(8, R(31) + 0);
            R(3) = R(1) + 16;
            LFS(0, R(1) + 12);
            FS(2, F(2) * F(3));
            FS(7, F(8) * F(3));
            LFS(4, R(31) + 12);
            FS(6, F(1) * F(0));
            LFS(1, R(31) + 16);
            FS(3, F(8) * F(0));
            LFS(0, F_1_E730);
            STFS(R(1) + 16, 7);
            STFS(R(1) + 20, 6);
            STFS(R(1) + 24, 5);
            STFS(R(1) + 28, 4);
            STFS(R(1) + 32, 3);
            STFS(R(1) + 36, 2);
            STFS(R(1) + 40, 5);
            STFS(R(1) + 44, 1);
            STFS(R(1) + 48, 5);
            STFS(R(1) + 52, 5);
            STFS(R(1) + 56, 0);
            STFS(R(1) + 60, 5);
            BL(0x80254A4Cu, PSMTXConcat_801C0540);
        } else {
            LFS(7, R(31) + 0);
            LFS(0, R(1) + 8);
            LFS(6, R(31) + 4);
            FS(0, F(7) * F(0));
            LFS(3, F_0_E72C);
            ctx->f[5].u = ctx->f[6].u ^ 0x8000000000000000ull;
            LFS(2, R(31) + 12);
            STFS(R(29) + 0, 0);
            LFS(1, R(31) + 16);
            LFS(4, R(1) + 12);
            LFS(0, F_1_E730);
            FS(4, F(5) * F(4));
            STFS(R(29) + 8, 3);
            STFS(R(29) + 4, 4);
            STFS(R(29) + 12, 2);
            LFS(2, R(1) + 12);
            FS(2, F(7) * F(2));
            STFS(R(29) + 16, 2);
            LFS(2, R(1) + 8);
            FS(2, F(6) * F(2));
            STFS(R(29) + 24, 3);
            STFS(R(29) + 20, 2);
            STFS(R(29) + 28, 1);
            STFS(R(29) + 32, 3);
            STFS(R(29) + 36, 3);
            STFS(R(29) + 40, 0);
            STFS(R(29) + 44, 3);
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80255020: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_55020(GM_CTX) {
    I2_FN(0x80255020u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E740);
    R(4) = R(1) + 8;
    FS(1, F(0) * F(1));
    NV_R(31, R(3));
    R(3) = R(1) + 12;
    BL(0x8025504Cu, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(10, R(1) + 12);
    LFS(0, R(31) + 16);
    ctx->f[1].u = ctx->f[10].u ^ 0x8000000000000000ull;
    LFS(4, R(31) + 0);
    LFS(5, R(1) + 8);
    FS(2, F(10) * F(0));
    LFS(12, F_0_5_E744);
    FS(3, F(5) * F(4));
    FS(1, F(1) * F(4));
    LFS(11, R(31) + 4);
    FS(0, F(5) * F(0));
    LFS(8, R(31) + 20);
    FS(2, F(3) + F(2));
    FS(4, F(12) * F(5));
    FS(0, F(1) + F(0));
    STFS(R(31) + 0, 2);
    LFS(9, R(31) + 8);
    STFS(R(31) + 16, 0);
    FS(1, F(12) - F(4));
    FS(0, F(12) * F(10));
    LFS(3, R(1) + 12);
    LFS(12, R(1) + 8);
    ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
    LFS(6, R(31) + 24);
    FS(4, F(3) * F(8));
    LFS(7, R(31) + 12);
    FS(10, F(12) * F(11));
    LFS(5, R(31) + 28);
    FS(3, F(2) * F(11));
    FS(2, F(12) * F(8));
    FS(4, F(10) + F(4));
    FS(2, F(3) + F(2));
    STFS(R(31) + 4, 4);
    STFS(R(31) + 20, 2);
    LFS(3, R(1) + 12);
    LFS(10, R(1) + 8);
    ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
    FS(4, F(3) * F(6));
    FS(8, F(10) * F(9));
    FS(3, F(2) * F(9));
    FS(2, F(10) * F(6));
    FS(4, F(8) + F(4));
    FS(2, F(3) + F(2));
    STFS(R(31) + 8, 4);
    STFS(R(31) + 24, 2);
    LFS(3, R(1) + 12);
    LFS(8, R(1) + 8);
    ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
    FS(4, F(3) * F(5));
    FS(6, F(8) * F(7));
    FS(3, F(2) * F(7));
    FS(2, F(8) * F(5));
    FS(4, F(6) + F(4));
    FS(2, F(3) + F(2));
    FS(3, F(1) + F(4));
    FS(1, F(1) + F(2));
    FS(2, F(3) - F(0));
    FS(0, F(0) + F(1));
    STFS(R(31) + 12, 2);
    STFS(R(31) + 28, 0);
}

/* 0x80255150: a leaf */
static void g3d_55150(GM_CTX) {
    LFS(0, R(4) + 12);
    LFS(2, R(3) + 12);
    ctx->f[3].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(1, R(3) + 28);
    LFS(0, R(4) + 16);
    FS(2, F(2) + F(3));
    FS(0, F(1) + F(0));
    STFS(R(3) + 12, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80255180: calls nw4r::math::SinCosFIdx; a 128-byte frame */
static void g3d_55180(GM_CTX) {
    I2_FN(0x80255180u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E740);
    FS(1, F(0) * F(1));
    NV_R(31, R(4));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x802551E4u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(6, R(1) + 12);
    LFS(0, R(31) + 4);
    LFS(7, R(1) + 8);
    FS(8, F(0) * F(6));
    LFS(10, F_0_5_E744);
    LFS(1, R(30) + 28);
    FS(3, F(0) * F(7));
    LFS(2, R(30) + 12);
    FS(5, F(10) * F(0));
    ctx->f[30].u = ctx->f[8].u ^ 0x8000000000000000ull;
    LFS(0, R(31) + 0);
    FS(4, F(1) - F(10));
    LFS(26, R(30) + 0);
    FS(8, F(2) - F(10));
    LFS(28, R(30) + 16);
    FS(1, F(0) * F(7));
    LFS(31, R(30) + 4);
    FS(2, F(0) * F(6));
    LFS(13, R(30) + 20);
    FS(7, F(30) * F(8));
    LFS(12, R(30) + 8);
    FS(6, F(3) * F(4));
    LFS(11, R(30) + 24);
    FS(9, F(1) * F(8));
    FS(8, F(2) * F(4));
    LFS(4, F_1_E73C);
    FS(6, F(7) + F(6));
    FS(7, F(30) * F(26));
    FS(27, F(1) * F(26));
    FS(5, F(6) - F(5));
    FS(6, F(3) * F(28));
    FS(29, F(2) * F(28));
    FS(26, F(4) + F(5));
    FS(4, F(7) + F(6));
    FS(27, F(27) + F(29));
    STFS(R(30) + 28, 26);
    FS(7, F(1) * F(31));
    FS(5, F(2) * F(13));
    STFS(R(30) + 16, 4);
    FS(6, F(30) * F(31));
    FS(4, F(3) * F(13));
    STFS(R(30) + 0, 27);
    FS(7, F(7) + F(5));
    FS(5, F(1) * F(12));
    FS(6, F(6) + F(4));
    STFS(R(30) + 4, 7);
    FS(1, F(2) * F(11));
    FS(2, F(3) * F(11));
    STFS(R(30) + 20, 6);
    FS(4, F(30) * F(12));
    FS(3, F(5) + F(1));
    FS(1, F(10) * F(0));
    FS(0, F(9) + F(8));
    STFS(R(30) + 8, 3);
    FS(2, F(4) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(30) + 24, 2);
    STFS(R(30) + 12, 0);
}

/* 0x80255320: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_55320(GM_CTX) {
    I2_FN(0x80255320u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E740);
    NV_R(31, R(4));
    FS(1, F(0) * F(1));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80255354u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(7, R(1) + 12);
    LFS(0, R(30) + 16);
    ctx->f[1].u = ctx->f[7].u ^ 0x8000000000000000ull;
    LFS(4, R(30) + 0);
    LFS(5, R(1) + 8);
    FS(2, F(7) * F(0));
    LFS(9, F_0_5_E744);
    FS(3, F(5) * F(4));
    FS(1, F(1) * F(4));
    LFS(6, F_M0_5_E748);
    FS(0, F(5) * F(0));
    LFS(4, R(30) + 4);
    FS(2, F(3) + F(2));
    LFS(10, R(30) + 20);
    FS(0, F(1) + F(0));
    STFS(R(30) + 0, 2);
    FS(1, F(6) * F(5));
    LFS(11, R(30) + 8);
    STFS(R(30) + 16, 0);
    FS(7, F(9) * F(7));
    LFS(2, R(1) + 12);
    LFS(13, R(1) + 8);
    FS(0, F(7) - F(9));
    ctx->f[3].u = ctx->f[2].u ^ 0x8000000000000000ull;
    LFS(8, R(30) + 24);
    FS(12, F(13) * F(4));
    LFS(9, R(30) + 12);
    FS(6, F(2) * F(10));
    FS(4, F(3) * F(4));
    FS(3, F(13) * F(10));
    LFS(7, R(30) + 28);
    FS(6, F(12) + F(6));
    LFS(5, R(31) + 12);
    LFS(2, R(31) + 16);
    FS(3, F(4) + F(3));
    STFS(R(30) + 4, 6);
    STFS(R(30) + 20, 3);
    LFS(4, R(1) + 12);
    LFS(12, R(1) + 8);
    ctx->f[3].u = ctx->f[4].u ^ 0x8000000000000000ull;
    FS(6, F(4) * F(8));
    FS(10, F(12) * F(11));
    FS(4, F(3) * F(11));
    FS(3, F(12) * F(8));
    FS(6, F(10) + F(6));
    FS(3, F(4) + F(3));
    STFS(R(30) + 8, 6);
    STFS(R(30) + 24, 3);
    LFS(4, R(1) + 12);
    LFS(10, R(1) + 8);
    ctx->f[3].u = ctx->f[4].u ^ 0x8000000000000000ull;
    FS(6, F(4) * F(7));
    FS(8, F(10) * F(9));
    FS(4, F(3) * F(9));
    FS(3, F(10) * F(7));
    FS(6, F(8) + F(6));
    FS(3, F(4) + F(3));
    FS(4, F(1) + F(6));
    FS(1, F(1) + F(3));
    FS(3, F(4) - F(0));
    FS(0, F(0) + F(1));
    FS(1, F(3) - F(5));
    FS(0, F(2) + F(0));
    STFS(R(30) + 12, 1);
    STFS(R(30) + 28, 0);
}

/* 0x80255470: a leaf */
static void g3d_55470(GM_CTX) {
    LFS(2, R(3) + 28);
    LFS(0, R(4) + 16);
    LFS(1, F_1_E73C);
    FS(0, F(2) + F(0));
    LFS(6, R(3) + 12);
    LFS(4, R(4) + 12);
    LFS(5, R(4) + 4);
    FS(0, F(0) - F(1));
    LFS(2, R(3) + 16);
    FS(6, F(6) - F(4));
    LFS(10, R(4) + 0);
    FS(4, F(2) * F(5));
    LFS(2, R(3) + 0);
    FS(9, F(2) * F(10));
    LFS(3, R(3) + 20);
    FS(0, F(5) * F(0));
    LFS(8, R(3) + 4);
    LFS(7, R(3) + 8);
    FS(6, F(10) * F(6));
    LFS(2, R(3) + 24);
    FS(8, F(8) * F(10));
    FS(7, F(7) * F(10));
    STFS(R(3) + 0, 9);
    FS(3, F(3) * F(5));
    FS(2, F(2) * F(5));
    STFS(R(3) + 4, 8);
    FS(0, F(1) + F(0));
    STFS(R(3) + 8, 7);
    STFS(R(3) + 12, 6);
    STFS(R(3) + 16, 4);
    STFS(R(3) + 20, 3);
    STFS(R(3) + 24, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80255500: calls nw4r::math::SinCosFIdx; a 128-byte frame */
static void g3d_55500(GM_CTX) {
    I2_FN(0x80255500u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E740);
    FS(1, F(0) * F(1));
    NV_R(31, R(4));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80255564u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(2, R(1) + 12);
    LFS(27, R(31) + 4);
    LFS(7, F_0_5_E744);
    FS(4, F(27) * F(2));
    LFS(1, R(30) + 28);
    LFS(9, R(1) + 8);
    FS(8, F(1) - F(7));
    LFS(1, R(31) + 16);
    LFS(0, R(31) + 0);
    FS(5, F(7) - F(1));
    LFS(1, R(31) + 12);
    LFS(6, R(30) + 12);
    ctx->f[30].u = ctx->f[4].u ^ 0x8000000000000000ull;
    LFS(28, R(30) + 16);
    FS(10, F(7) - F(1));
    FS(3, F(27) * F(9));
    LFS(26, R(30) + 0);
    FS(1, F(0) * F(9));
    FS(9, F(6) - F(7));
    LFS(13, R(30) + 20);
    FS(4, F(7) + F(6));
    FS(5, F(5) * F(27));
    LFS(31, R(30) + 4);
    FS(2, F(0) * F(2));
    FS(7, F(30) * F(4));
    LFS(4, F_1_E73C);
    FS(6, F(3) * F(8));
    FS(27, F(1) * F(26));
    LFS(11, R(30) + 24);
    LFS(12, R(30) + 8);
    FS(6, F(7) + F(6));
    FS(7, F(30) * F(26));
    FS(29, F(2) * F(28));
    FS(5, F(6) - F(5));
    FS(6, F(3) * F(28));
    FS(27, F(27) + F(29));
    FS(26, F(4) + F(5));
    FS(4, F(7) + F(6));
    STFS(R(30) + 0, 27);
    FS(7, F(1) * F(31));
    FS(5, F(2) * F(13));
    STFS(R(30) + 16, 4);
    FS(9, F(1) * F(9));
    FS(8, F(2) * F(8));
    STFS(R(30) + 28, 26);
    FS(7, F(7) + F(5));
    FS(5, F(1) * F(12));
    FS(1, F(2) * F(11));
    STFS(R(30) + 4, 7);
    FS(6, F(30) * F(31));
    FS(4, F(3) * F(13));
    FS(2, F(3) * F(11));
    FS(3, F(5) + F(1));
    FS(6, F(6) + F(4));
    FS(4, F(30) * F(12));
    STFS(R(30) + 8, 3);
    FS(1, F(10) * F(0));
    FS(0, F(9) + F(8));
    STFS(R(30) + 20, 6);
    FS(2, F(4) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(30) + 24, 2);
    STFS(R(30) + 12, 0);
}

/* 0x802558F0: a leaf */
static void g3d_558f0(GM_CTX) {
    LFS(1, R(4) + 4);
    LFS(0, F_1_E754);
    LFS(2, F_0_E750);
    FS(0, F(0) - F(1));
    LFS(3, R(4) + 0);
    STFS(R(3) + 0, 3);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 2);
    STFS(R(3) + 12, 2);
    STFS(R(3) + 16, 2);
    STFS(R(3) + 20, 1);
    STFS(R(3) + 24, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80255930: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_55930(GM_CTX) {
    I2_FN(0x80255930u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E758);
    R(4) = R(1) + 8;
    FS(1, F(0) * F(1));
    NV_R(31, R(3));
    R(3) = R(1) + 12;
    BL(0x8025595Cu, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(0, R(1) + 8);
    STFS(R(31) + 0, 0);
    LFS(2, F_0_E750);
    LFS(0, R(1) + 12);
    LFS(1, F_1_E754);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(31) + 8, 2);
    STFS(R(31) + 4, 0);
    LFS(0, R(1) + 12);
    STFS(R(31) + 12, 0);
    LFS(0, R(1) + 12);
    STFS(R(31) + 16, 0);
    LFS(0, R(1) + 8);
    STFS(R(31) + 20, 0);
    STFS(R(31) + 24, 2);
    LFS(0, R(1) + 8);
    FS(0, F(1) - F(0));
    STFS(R(31) + 28, 0);
}

/* 0x802559C0: a leaf */
static void g3d_559c0(GM_CTX) {
    LFS(0, R(4) + 12);
    LFS(2, F_0_E750);
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(3, F_1_E754);
    LFS(0, R(4) + 16);
    STFS(R(3) + 0, 3);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 2);
    STFS(R(3) + 12, 1);
    STFS(R(3) + 16, 2);
    STFS(R(3) + 20, 3);
    STFS(R(3) + 24, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80255A00: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_55a00(GM_CTX) {
    I2_FN(0x80255A00u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E758);
    NV_R(31, R(4));
    FS(1, F(0) * F(1));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80255A34u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(0, R(1) + 8);
    LFS(3, R(31) + 4);
    LFS(1, R(31) + 0);
    LFS(4, R(1) + 12);
    FS(7, F(3) * F(0));
    FS(5, F(1) * F(0));
    LFS(2, F_0_E750);
    FS(6, F(1) * F(4));
    LFS(0, F_1_E754);
    ctx->f[1].u = ctx->f[7].u ^ 0x8000000000000000ull;
    FS(4, F(3) * F(4));
    ctx->f[3].u = ctx->f[6].u ^ 0x8000000000000000ull;
    STFS(R(30) + 0, 5);
    FS(0, F(0) + F(1));
    STFS(R(30) + 8, 2);
    STFS(R(30) + 4, 3);
    STFS(R(30) + 12, 6);
    STFS(R(30) + 16, 4);
    STFS(R(30) + 20, 7);
    STFS(R(30) + 24, 2);
    STFS(R(30) + 28, 0);
}

/* 0x80255AA0: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_55aa0(GM_CTX) {
    I2_FN(0x80255AA0u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E758);
    NV_R(31, R(4));
    FS(1, F(0) * F(1));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80255AD4u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(0, R(1) + 8);
    STFS(R(30) + 0, 0);
    LFS(4, F_0_E750);
    LFS(0, R(1) + 12);
    LFS(6, R(31) + 12);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(30) + 8, 4);
    LFS(5, R(31) + 16);
    STFS(R(30) + 4, 0);
    LFS(0, F_1_E754);
    LFS(1, R(1) + 8);
    LFS(2, R(1) + 12);
    FS(3, F(1) * F(6));
    FS(1, F(2) * F(5));
    FS(2, F(2) - F(3));
    FS(1, F(2) - F(1));
    STFS(R(30) + 12, 1);
    LFS(1, R(1) + 12);
    STFS(R(30) + 16, 1);
    LFS(1, R(1) + 8);
    STFS(R(30) + 20, 1);
    STFS(R(30) + 24, 4);
    LFS(4, R(1) + 8);
    LFS(1, R(1) + 12);
    ctx->f[3].u = ctx->f[4].u ^ 0x8000000000000000ull;
    FS(2, F(1) * F(6));
    FS(1, F(4) * F(5));
    FS(2, F(3) - F(2));
    FS(1, F(2) + F(1));
    FS(0, F(0) + F(1));
    STFS(R(30) + 28, 0);
}

/* 0x80255B70: a leaf */
static void g3d_55b70(GM_CTX) {
    LFS(0, R(4) + 16);
    LFS(1, F_1_E754);
    LFS(5, F_0_E750);
    LFS(6, R(4) + 0);
    FS(0, F(0) - F(1));
    LFS(2, R(4) + 4);
    ctx->f[4].u = ctx->f[6].u ^ 0x8000000000000000ull;
    LFS(3, R(4) + 12);
    FS(0, F(2) * F(0));
    STFS(R(3) + 0, 6);
    FS(3, F(4) * F(3));
    STFS(R(3) + 4, 5);
    FS(0, F(1) + F(0));
    STFS(R(3) + 8, 5);
    STFS(R(3) + 12, 3);
    STFS(R(3) + 16, 5);
    STFS(R(3) + 20, 2);
    STFS(R(3) + 24, 5);
    STFS(R(3) + 28, 0);
}

/* 0x80255BC0: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_55bc0(GM_CTX) {
    I2_FN(0x80255BC0u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E758);
    NV_R(31, R(4));
    FS(1, F(0) * F(1));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80255BF4u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(3, R(1) + 8);
    LFS(0, R(31) + 4);
    LFS(2, R(1) + 12);
    LFS(5, R(31) + 0);
    FS(9, F(0) * F(3));
    FS(10, F(0) * F(2));
    LFS(1, R(31) + 12);
    FS(7, F(5) * F(3));
    LFS(6, F_0_E750);
    FS(8, F(5) * F(2));
    ctx->f[3].u = ctx->f[9].u ^ 0x8000000000000000ull;
    FS(2, F(10) * F(1));
    LFS(4, R(31) + 16);
    FS(5, F(7) * F(1));
    LFS(0, F_1_E754);
    FS(1, F(9) * F(4));
    FS(2, F(3) - F(2));
    FS(3, F(8) * F(4));
    STFS(R(30) + 0, 7);
    FS(5, F(8) - F(5));
    FS(1, F(2) + F(1));
    STFS(R(30) + 8, 6);
    ctx->f[4].u = ctx->f[8].u ^ 0x8000000000000000ull;
    FS(2, F(5) - F(3));
    STFS(R(30) + 16, 10);
    FS(0, F(0) + F(1));
    STFS(R(30) + 20, 9);
    STFS(R(30) + 4, 4);
    STFS(R(30) + 12, 2);
    STFS(R(30) + 24, 6);
    STFS(R(30) + 28, 0);
}

/* 0x80255C90: a leaf */
static void g3d_55c90(GM_CTX) {
    LFS(0, R(3) + 28);
    LFS(1, F_1_E754);
    LFS(5, R(4) + 4);
    FS(0, F(0) - F(1));
    LFS(4, R(3) + 16);
    LFS(3, R(3) + 20);
    LFS(2, R(3) + 24);
    FS(4, F(4) * F(5));
    FS(0, F(5) * F(0));
    FS(3, F(3) * F(5));
    LFS(8, R(3) + 0);
    FS(2, F(2) * F(5));
    LFS(9, R(4) + 0);
    LFS(7, R(3) + 4);
    LFS(6, R(3) + 8);
    LFS(5, R(3) + 12);
    FS(8, F(8) * F(9));
    FS(7, F(7) * F(9));
    STFS(R(3) + 16, 4);
    FS(6, F(6) * F(9));
    FS(5, F(5) * F(9));
    STFS(R(3) + 0, 8);
    FS(0, F(1) + F(0));
    STFS(R(3) + 4, 7);
    STFS(R(3) + 8, 6);
    STFS(R(3) + 12, 5);
    STFS(R(3) + 20, 3);
    STFS(R(3) + 24, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80255D10: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_55d10(GM_CTX) {
    I2_FN(0x80255D10u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E758);
    R(4) = R(1) + 8;
    FS(1, F(0) * F(1));
    NV_R(31, R(3));
    R(3) = R(1) + 12;
    BL(0x80255D3Cu, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(5, R(1) + 8);
    LFS(2, R(31) + 0);
    LFS(1, R(1) + 12);
    LFS(0, R(31) + 16);
    FS(4, F(5) * F(2));
    FS(3, F(1) * F(2));
    LFS(9, R(31) + 4);
    FS(1, F(1) * F(0));
    LFS(2, R(31) + 20);
    FS(0, F(5) * F(0));
    LFS(7, R(31) + 8);
    FS(4, F(4) - F(1));
    LFS(1, R(31) + 24);
    FS(0, F(3) + F(0));
    LFS(5, R(31) + 12);
    STFS(R(31) + 0, 4);
    LFS(3, R(31) + 28);
    STFS(R(31) + 16, 0);
    LFS(0, F_1_E754);
    LFS(10, R(1) + 8);
    LFS(4, R(1) + 12);
    FS(8, F(10) * F(9));
    FS(6, F(4) * F(2));
    FS(4, F(4) * F(9));
    FS(2, F(10) * F(2));
    FS(6, F(8) - F(6));
    FS(2, F(4) + F(2));
    STFS(R(31) + 4, 6);
    STFS(R(31) + 20, 2);
    LFS(8, R(1) + 8);
    LFS(2, R(1) + 12);
    FS(6, F(8) * F(7));
    FS(4, F(2) * F(1));
    FS(2, F(2) * F(7));
    FS(1, F(8) * F(1));
    FS(4, F(6) - F(4));
    FS(1, F(2) + F(1));
    STFS(R(31) + 8, 4);
    STFS(R(31) + 24, 1);
    LFS(6, R(1) + 8);
    LFS(4, R(1) + 12);
    FS(1, F(6) * F(3));
    FS(2, F(4) * F(5));
    FS(5, F(6) * F(5));
    FS(3, F(4) * F(3));
    FS(1, F(2) + F(1));
    FS(2, F(5) - F(3));
    FS(1, F(1) - F(6));
    FS(2, F(4) + F(2));
    FS(0, F(0) + F(1));
    STFS(R(31) + 12, 2);
    STFS(R(31) + 28, 0);
}

/* 0x80255E20: a leaf */
static void g3d_55e20(GM_CTX) {
    LFS(3, R(3) + 12);
    LFS(2, R(4) + 12);
    LFS(1, R(3) + 28);
    LFS(0, R(4) + 16);
    FS(2, F(3) - F(2));
    FS(0, F(1) + F(0));
    STFS(R(3) + 12, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80255E50: calls nw4r::math::SinCosFIdx; a 64-byte frame */
static void g3d_55e50(GM_CTX) {
    I2_FN(0x80255E50u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E758);
    FS(1, F(0) * F(1));
    NV_R(31, R(4));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80255E94u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(4, R(1) + 8);
    LFS(0, R(31) + 4);
    LFS(1, R(1) + 12);
    FS(2, F(0) * F(4));
    LFS(5, R(31) + 0);
    FS(3, F(0) * F(1));
    LFS(6, R(30) + 28);
    FS(0, F(5) * F(4));
    LFS(7, R(30) + 12);
    FS(1, F(5) * F(1));
    LFS(30, R(30) + 0);
    FS(5, F(3) * F(7));
    LFS(13, R(30) + 16);
    FS(4, F(2) * F(6));
    LFS(11, R(30) + 4);
    FS(7, F(0) * F(7));
    LFS(10, R(30) + 20);
    FS(5, F(5) + F(4));
    LFS(4, F_1_E754);
    FS(6, F(1) * F(6));
    LFS(9, R(30) + 8);
    FS(5, F(5) - F(2));
    LFS(8, R(30) + 24);
    FS(6, F(7) - F(6));
    FS(31, F(0) * F(30));
    FS(4, F(4) + F(5));
    FS(12, F(1) * F(13));
    STFS(R(30) + 28, 4);
    FS(7, F(3) * F(30));
    FS(4, F(1) * F(10));
    FS(5, F(31) - F(12));
    FS(12, F(1) + F(6));
    STFS(R(30) + 0, 5);
    FS(6, F(2) * F(13));
    FS(5, F(0) * F(11));
    STFS(R(30) + 12, 12);
    FS(12, F(7) + F(6));
    FS(6, F(2) * F(10));
    FS(10, F(5) - F(4));
    STFS(R(30) + 16, 12);
    FS(7, F(3) * F(11));
    FS(5, F(0) * F(9));
    STFS(R(30) + 4, 10);
    FS(4, F(1) * F(8));
    FS(0, F(2) * F(8));
    FS(1, F(3) * F(9));
    FS(6, F(7) + F(6));
    FS(2, F(5) - F(4));
    FS(0, F(1) + F(0));
    STFS(R(30) + 20, 6);
    STFS(R(30) + 8, 2);
    STFS(R(30) + 24, 0);
}

/* 0x80255F90: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_55f90(GM_CTX) {
    I2_FN(0x80255F90u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E758);
    NV_R(31, R(4));
    FS(1, F(0) * F(1));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80255FC4u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(5, R(1) + 8);
    LFS(1, R(30) + 0);
    LFS(2, R(1) + 12);
    FS(3, F(5) * F(1));
    LFS(0, R(30) + 16);
    FS(1, F(2) * F(1));
    LFS(10, R(30) + 4);
    FS(2, F(2) * F(0));
    LFS(4, R(30) + 20);
    FS(0, F(5) * F(0));
    LFS(8, R(30) + 8);
    FS(2, F(3) - F(2));
    LFS(6, R(30) + 24);
    FS(3, F(1) + F(0));
    STFS(R(30) + 0, 2);
    LFS(1, R(30) + 12);
    STFS(R(30) + 16, 3);
    LFS(0, R(31) + 12);
    LFS(11, R(1) + 8);
    FS(5, F(1) - F(0));
    LFS(7, R(1) + 12);
    FS(9, F(11) * F(10));
    LFS(2, R(30) + 28);
    FS(3, F(7) * F(4));
    LFS(1, R(31) + 16);
    FS(7, F(7) * F(10));
    LFS(0, F_1_E754);
    FS(9, F(9) - F(3));
    FS(4, F(11) * F(4));
    FS(3, F(2) + F(1));
    STFS(R(30) + 4, 9);
    FS(1, F(7) + F(4));
    STFS(R(30) + 20, 1);
    LFS(1, R(1) + 12);
    LFS(9, R(1) + 8);
    FS(4, F(1) * F(6));
    FS(7, F(9) * F(8));
    FS(2, F(1) * F(8));
    FS(1, F(9) * F(6));
    FS(4, F(7) - F(4));
    FS(1, F(2) + F(1));
    STFS(R(30) + 8, 4);
    STFS(R(30) + 24, 1);
    LFS(6, R(1) + 8);
    LFS(4, R(1) + 12);
    FS(1, F(6) * F(3));
    FS(2, F(4) * F(5));
    FS(5, F(6) * F(5));
    FS(3, F(4) * F(3));
    FS(1, F(2) + F(1));
    FS(2, F(5) - F(3));
    FS(1, F(1) - F(6));
    FS(2, F(4) + F(2));
    FS(0, F(0) + F(1));
    STFS(R(30) + 12, 2);
    STFS(R(30) + 28, 0);
}

/* 0x802560C0: a leaf */
static void g3d_560c0(GM_CTX) {
    LFS(2, R(3) + 28);
    LFS(0, R(4) + 16);
    LFS(1, F_1_E754);
    FS(0, F(2) + F(0));
    LFS(6, R(3) + 12);
    LFS(4, R(4) + 12);
    LFS(5, R(4) + 4);
    FS(0, F(0) - F(1));
    LFS(2, R(3) + 16);
    FS(6, F(6) - F(4));
    LFS(10, R(4) + 0);
    FS(4, F(2) * F(5));
    LFS(2, R(3) + 0);
    FS(9, F(2) * F(10));
    LFS(3, R(3) + 20);
    FS(0, F(5) * F(0));
    LFS(8, R(3) + 4);
    LFS(7, R(3) + 8);
    FS(6, F(10) * F(6));
    LFS(2, R(3) + 24);
    FS(8, F(8) * F(10));
    FS(7, F(7) * F(10));
    STFS(R(3) + 0, 9);
    FS(3, F(3) * F(5));
    FS(2, F(2) * F(5));
    STFS(R(3) + 4, 8);
    FS(0, F(1) + F(0));
    STFS(R(3) + 8, 7);
    STFS(R(3) + 12, 6);
    STFS(R(3) + 16, 4);
    STFS(R(3) + 20, 3);
    STFS(R(3) + 24, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80256150: calls nw4r::math::SinCosFIdx; a 80-byte frame */
static void g3d_56150(GM_CTX) {
    I2_FN(0x80256150u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E758);
    FS(1, F(0) * F(1));
    NV_R(31, R(4));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x8025619Cu, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(5, R(1) + 8);
    LFS(0, R(31) + 4);
    LFS(6, R(1) + 12);
    LFS(8, R(31) + 0);
    FS(2, F(0) * F(5));
    FS(3, F(0) * F(6));
    LFS(4, R(30) + 12);
    LFS(1, R(31) + 12);
    FS(0, F(8) * F(5));
    LFS(5, R(30) + 28);
    FS(7, F(4) - F(1));
    FS(1, F(8) * F(6));
    LFS(4, R(31) + 16);
    LFS(29, R(30) + 0);
    FS(4, F(5) + F(4));
    LFS(31, R(30) + 16);
    FS(6, F(3) * F(7));
    FS(8, F(0) * F(7));
    LFS(12, R(30) + 4);
    FS(5, F(2) * F(4));
    FS(7, F(1) * F(4));
    LFS(11, R(30) + 20);
    FS(30, F(0) * F(29));
    FS(5, F(6) + F(5));
    LFS(4, F_1_E754);
    FS(6, F(8) - F(7));
    FS(13, F(1) * F(31));
    LFS(10, R(30) + 8);
    FS(5, F(5) - F(2));
    FS(8, F(1) + F(6));
    LFS(9, R(30) + 24);
    FS(7, F(30) - F(13));
    FS(13, F(4) + F(5));
    STFS(R(30) + 12, 8);
    FS(6, F(2) * F(31));
    STFS(R(30) + 0, 7);
    FS(7, F(3) * F(29));
    FS(5, F(0) * F(12));
    FS(4, F(1) * F(11));
    STFS(R(30) + 28, 13);
    FS(8, F(7) + F(6));
    FS(7, F(3) * F(12));
    FS(6, F(2) * F(11));
    STFS(R(30) + 16, 8);
    FS(8, F(5) - F(4));
    FS(5, F(0) * F(10));
    FS(4, F(1) * F(9));
    STFS(R(30) + 4, 8);
    FS(0, F(2) * F(9));
    FS(1, F(3) * F(10));
    FS(6, F(7) + F(6));
    FS(2, F(5) - F(4));
    FS(0, F(1) + F(0));
    STFS(R(30) + 20, 6);
    STFS(R(30) + 8, 2);
    STFS(R(30) + 24, 0);
}

/* 0x802562B0: virtual calls; a 16-byte frame */
static void g3d_562b0(GM_CTX) {
    I2_FN(0x802562B0u);
    R(0) = rotl32(R(6), 31) & 0x7u;
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) == 0) {
            R(6) = GM_HA(D_802F8F44);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = D_802F8F44;
            R(4) = R(5);
            R(12) = gm_u32(R(6) + R(0));
            ctx->ctr = R(12);
            ctx->lr = 0x8025631Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(6) = GM_HA(D_802F8F28);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = D_802F8F28;
            R(4) = R(5);
            R(12) = gm_u32(R(6) + R(0));
            ctx->ctr = R(12);
            ctx->lr = 0x802562FCu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        LFS(1, F_0_E750);
        R(3) = 1;
        LFS(0, F_1_E754);
        STFS(R(31) + 32, 1);
        STFS(R(31) + 36, 1);
        STFS(R(31) + 40, 0);
        STFS(R(31) + 44, 1);
    } else {
        R(3) = 0;
    }
}

/* 0x80256350: calls PSMTXCopy, fn_80238200, PSMTXConcat; a 112-byte frame */
static void g3d_56350(GM_CTX) {
    I2_FN(0x80256350u);
    do {
        NV_R(31, gm_u32(R(8) + 0));
        NV_R(25, R(3));
        NV_R(26, R(4));
        NV_R(27, R(5));
        R(0) = R(31) & 0x2u;
        CR0(ctx, R(0));
        NV_R(28, R(6));
        NV_R(29, R(7));
        NV_R(30, R(8));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(31) & 0x4u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(31) & 0x20u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(7) & 0x80000000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(8) + 28;
                        R(4) = R(1) + 32;
                        BL(0x80256440u, PSMTXCopy_801C0500);
                        LFS(1, R(1) + 44);
                        R(3) = R(27);
                        LFS(0, R(28) + 0);
                        R(5) = R(25);
                        LFS(3, R(1) + 60);
                        R(4) = R(1) + 32;
                        FS(4, F(1) * F(0));
                        LFS(2, R(28) + 4);
                        LFS(1, R(1) + 76);
                        LFS(0, R(28) + 8);
                        FS(2, F(3) * F(2));
                        STFS(R(1) + 44, 4);
                        FS(0, F(1) * F(0));
                        STFS(R(1) + 60, 2);
                        STFS(R(1) + 76, 0);
                        BL(0x80256480u, PSMTXConcat_801C0540);
                        break;
                    } else {
                        R(3) = R(27);
                        R(5) = R(25);
                        R(4) = R(8) + 28;
                        BL(0x80256430u, PSMTXConcat_801C0540);
                        break;
                    }
                } else {
                    R(0) = R(7) & 0x80000000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, R(6) + 8);
                        R(4) = R(27);
                        LFS(0, R(8) + 72);
                        R(5) = R(1) + 8;
                        LFS(3, R(6) + 4);
                        FS(4, F(1) * F(0));
                        LFS(2, R(8) + 56);
                        LFS(0, R(8) + 40);
                        LFS(1, R(6) + 0);
                        FS(2, F(3) * F(2));
                        STFS(R(1) + 16, 4);
                        FS(0, F(1) * F(0));
                        STFS(R(1) + 12, 2);
                        STFS(R(1) + 8, 0);
                        BL(0x80256414u, hle_fn_80238200);
                        break;
                    } else {
                        LFS(2, R(8) + 72);
                        R(4) = R(27);
                        LFS(1, R(8) + 56);
                        R(5) = R(1) + 20;
                        LFS(0, R(8) + 40);
                        STFS(R(1) + 20, 0);
                        STFS(R(1) + 24, 1);
                        STFS(R(1) + 28, 2);
                        BL(0x802563D4u, hle_fn_80238200);
                        break;
                    }
                }
            }
        }
        R(3) = R(27);
        R(4) = R(25);
        BL(0x8025639Cu, PSMTXCopy_801C0500);
    } while (0);
    R(0) = R(31) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(28) + 0);
        R(4) = R(29) & 0x3FFFFFFFu;
        LFS(0, R(30) + 4);
        LFS(2, R(28) + 4);
        FS(0, F(1) * F(0));
        LFS(1, R(28) + 8);
        STFS(R(26) + 0, 0);
        LFS(0, R(30) + 8);
        FS(0, F(2) * F(0));
        STFS(R(26) + 4, 0);
        LFS(0, R(30) + 12);
        FS(0, F(1) * F(0));
        STFS(R(26) + 8, 0);
    } else {
        LFS(2, R(28) + 0);
        R(4) = R(29) | 0x40000000u;
        LFS(1, R(28) + 4);
        LFS(0, R(28) + 8);
        STFS(R(26) + 0, 2);
        STFS(R(26) + 4, 1);
        STFS(R(26) + 8, 0);
    }
    R(0) = R(31) & 0x10u;
    CR0(ctx, R(0));
    R(3) = R(4) & 0xFFFFFFFu;
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(4) | 0x10000000u;
    }
    R(11) = R(1) + 112;
}

/* 0x80256510: a leaf */
static void g3d_56510(GM_CTX) {
    LFS(5, R(4) + 0);
    LFS(0, F_1_E768);
    LFS(1, R(4) + 4);
    FS(2, F(0) - F(5));
    LFS(3, F_0_5_E764);
    FS(0, F(0) - F(1));
    LFS(4, F_0_E760);
    STFS(R(3) + 0, 5);
    FS(2, F(3) * F(2));
    FS(0, F(3) * F(0));
    STFS(R(3) + 4, 4);
    STFS(R(3) + 8, 4);
    STFS(R(3) + 12, 2);
    STFS(R(3) + 16, 4);
    STFS(R(3) + 20, 1);
    STFS(R(3) + 24, 4);
    STFS(R(3) + 28, 0);
}

/* 0x80256560: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_56560(GM_CTX) {
    I2_FN(0x80256560u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E76C);
    R(4) = R(1) + 8;
    FS(1, F(0) * F(1));
    NV_R(31, R(3));
    R(3) = R(1) + 12;
    BL(0x8025658Cu, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(0, R(1) + 8);
    STFS(R(31) + 0, 0);
    LFS(4, F_0_E760);
    LFS(0, R(1) + 12);
    STFS(R(31) + 4, 0);
    LFS(3, F_1_E768);
    STFS(R(31) + 8, 4);
    LFS(2, F_M0_5_E770);
    LFS(1, R(1) + 8);
    LFS(0, R(1) + 12);
    FS(0, F(1) + F(0));
    FS(0, F(0) - F(3));
    FS(0, F(2) * F(0));
    STFS(R(31) + 12, 0);
    LFS(0, R(1) + 12);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(31) + 16, 0);
    LFS(0, R(1) + 8);
    STFS(R(31) + 20, 0);
    STFS(R(31) + 24, 4);
    LFS(1, R(1) + 12);
    LFS(0, R(1) + 8);
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    FS(0, F(1) + F(0));
    FS(0, F(0) - F(3));
    FS(0, F(2) * F(0));
    STFS(R(31) + 28, 0);
}

/* 0x80256610: a leaf */
static void g3d_56610(GM_CTX) {
    LFS(0, R(4) + 12);
    LFS(2, F_0_E760);
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(3, F_1_E768);
    LFS(0, R(4) + 16);
    STFS(R(3) + 0, 3);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 2);
    STFS(R(3) + 12, 1);
    STFS(R(3) + 16, 2);
    STFS(R(3) + 20, 3);
    STFS(R(3) + 24, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80256650: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_56650(GM_CTX) {
    I2_FN(0x80256650u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E76C);
    NV_R(31, R(4));
    FS(1, F(0) * F(1));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80256684u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(1, R(1) + 12);
    LFS(0, R(31) + 4);
    LFS(3, R(31) + 0);
    LFS(2, R(1) + 8);
    FS(9, F(0) * F(1));
    FS(7, F(3) * F(1));
    LFS(5, F_0_E760);
    FS(6, F(3) * F(2));
    LFS(4, F_1_E768);
    FS(8, F(0) * F(2));
    ctx->f[1].u = ctx->f[9].u ^ 0x8000000000000000ull;
    FS(2, F(6) + F(7));
    LFS(3, F_M0_5_E770);
    STFS(R(30) + 0, 6);
    FS(0, F(1) + F(8));
    FS(2, F(2) - F(4));
    STFS(R(30) + 4, 7);
    FS(0, F(0) - F(4));
    STFS(R(30) + 8, 5);
    FS(2, F(3) * F(2));
    STFS(R(30) + 16, 1);
    FS(0, F(3) * F(0));
    STFS(R(30) + 12, 2);
    STFS(R(30) + 20, 8);
    STFS(R(30) + 24, 5);
    STFS(R(30) + 28, 0);
}

/* 0x80256710: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_56710(GM_CTX) {
    I2_FN(0x80256710u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E76C);
    NV_R(31, R(4));
    FS(1, F(0) * F(1));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80256744u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(0, R(1) + 8);
    STFS(R(30) + 0, 0);
    LFS(6, F_0_E760);
    LFS(0, R(1) + 12);
    STFS(R(30) + 4, 0);
    LFS(4, F_0_5_E764);
    STFS(R(30) + 8, 6);
    LFS(0, R(31) + 12);
    LFS(2, R(1) + 8);
    FS(3, F(4) + F(0));
    LFS(1, R(31) + 16);
    ctx->f[5].u = ctx->f[2].u ^ 0x8000000000000000ull;
    LFS(0, R(1) + 12);
    FS(2, F(1) - F(4));
    FS(1, F(5) * F(3));
    FS(0, F(0) * F(2));
    FS(0, F(1) + F(0));
    FS(0, F(4) + F(0));
    STFS(R(30) + 12, 0);
    LFS(0, R(1) + 12);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(30) + 16, 0);
    LFS(0, R(1) + 8);
    STFS(R(30) + 20, 0);
    STFS(R(30) + 24, 6);
    LFS(1, R(1) + 12);
    LFS(0, R(1) + 8);
    FS(1, F(1) * F(3));
    FS(0, F(0) * F(2));
    FS(0, F(1) + F(0));
    FS(0, F(4) + F(0));
    STFS(R(30) + 28, 0);
}

/* 0x802567E0: a leaf */
static void g3d_567e0(GM_CTX) {
    LFS(6, R(4) + 0);
    LFS(3, F_0_5_E764);
    LFS(1, R(4) + 12);
    ctx->f[4].u = ctx->f[6].u ^ 0x8000000000000000ull;
    LFS(0, R(4) + 16);
    FS(2, F(3) + F(1));
    LFS(1, R(4) + 4);
    FS(0, F(0) - F(3));
    LFS(5, F_0_E760);
    STFS(R(3) + 0, 6);
    FS(2, F(4) * F(2));
    FS(0, F(1) * F(0));
    STFS(R(3) + 4, 5);
    FS(2, F(3) + F(2));
    STFS(R(3) + 8, 5);
    FS(0, F(3) + F(0));
    STFS(R(3) + 12, 2);
    STFS(R(3) + 16, 5);
    STFS(R(3) + 20, 1);
    STFS(R(3) + 24, 5);
    STFS(R(3) + 28, 0);
}

/* 0x80256840: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_56840(GM_CTX) {
    I2_FN(0x80256840u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E76C);
    NV_R(31, R(4));
    FS(1, F(0) * F(1));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80256874u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(1, R(31) + 0);
    LFS(0, R(1) + 8);
    LFS(3, R(1) + 12);
    LFS(2, R(31) + 4);
    FS(5, F(1) * F(0));
    FS(7, F(1) * F(3));
    LFS(4, F_0_5_E764);
    FS(8, F(2) * F(0));
    STFS(R(30) + 0, 5);
    LFS(1, R(31) + 12);
    FS(9, F(2) * F(3));
    LFS(0, R(31) + 16);
    FS(3, F(4) + F(1));
    ctx->f[5].u = ctx->f[5].u ^ 0x8000000000000000ull;
    LFS(6, F_0_E760);
    FS(2, F(0) - F(4));
    FS(1, F(9) * F(3));
    STFS(R(30) + 4, 7);
    FS(3, F(5) * F(3));
    FS(0, F(8) * F(2));
    STFS(R(30) + 8, 6);
    FS(2, F(7) * F(2));
    STFS(R(30) + 20, 8);
    FS(0, F(1) + F(0));
    ctx->f[1].u = ctx->f[9].u ^ 0x8000000000000000ull;
    STFS(R(30) + 24, 6);
    FS(2, F(3) + F(2));
    FS(0, F(4) + F(0));
    STFS(R(30) + 16, 1);
    FS(1, F(4) + F(2));
    STFS(R(30) + 28, 0);
    STFS(R(30) + 12, 1);
}

/* 0x80256910: a leaf */
static void g3d_56910(GM_CTX) {
    LFS(1, R(3) + 12);
    LFS(6, F_0_5_E764);
    LFS(0, R(3) + 28);
    FS(1, F(1) - F(6));
    LFS(10, R(4) + 0);
    LFS(2, R(3) + 0);
    FS(0, F(0) - F(6));
    LFS(4, R(4) + 4);
    FS(5, F(10) * F(1));
    FS(9, F(2) * F(10));
    LFS(8, R(3) + 4);
    FS(0, F(4) * F(0));
    LFS(7, R(3) + 8);
    LFS(3, R(3) + 16);
    LFS(2, R(3) + 20);
    LFS(1, R(3) + 24);
    FS(8, F(8) * F(10));
    FS(7, F(7) * F(10));
    STFS(R(3) + 0, 9);
    FS(5, F(6) + F(5));
    FS(3, F(3) * F(4));
    STFS(R(3) + 4, 8);
    FS(2, F(2) * F(4));
    FS(1, F(1) * F(4));
    STFS(R(3) + 8, 7);
    FS(0, F(6) + F(0));
    STFS(R(3) + 12, 5);
    STFS(R(3) + 16, 3);
    STFS(R(3) + 20, 2);
    STFS(R(3) + 24, 1);
    STFS(R(3) + 28, 0);
}

/* 0x80256990: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_56990(GM_CTX) {
    I2_FN(0x80256990u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E76C);
    R(4) = R(1) + 8;
    FS(1, F(0) * F(1));
    NV_R(31, R(3));
    R(3) = R(1) + 12;
    BL(0x802569BCu, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(2, R(1) + 12);
    LFS(0, R(31) + 16);
    ctx->f[1].u = ctx->f[2].u ^ 0x8000000000000000ull;
    LFS(4, R(31) + 0);
    LFS(3, R(1) + 8);
    FS(2, F(2) * F(0));
    LFS(7, F_0_5_E764);
    FS(0, F(3) * F(0));
    FS(3, F(3) * F(4));
    LFS(10, R(31) + 4);
    FS(1, F(1) * F(4));
    LFS(5, R(31) + 20);
    LFS(8, R(31) + 8);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    LFS(1, R(31) + 12);
    STFS(R(31) + 0, 2);
    FS(6, F(1) - F(7));
    LFS(4, R(31) + 24);
    STFS(R(31) + 16, 0);
    LFS(0, R(31) + 28);
    LFS(1, R(1) + 12);
    FS(3, F(0) - F(7));
    LFS(11, R(1) + 8);
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    FS(2, F(1) * F(5));
    FS(9, F(11) * F(10));
    FS(1, F(0) * F(10));
    FS(0, F(11) * F(5));
    FS(2, F(9) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(31) + 4, 2);
    STFS(R(31) + 20, 0);
    LFS(1, R(1) + 12);
    LFS(9, R(1) + 8);
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    FS(2, F(1) * F(4));
    FS(5, F(9) * F(8));
    FS(1, F(0) * F(8));
    FS(0, F(9) * F(4));
    FS(2, F(5) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(31) + 8, 2);
    STFS(R(31) + 24, 0);
    LFS(1, R(1) + 12);
    LFS(5, R(1) + 8);
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    FS(2, F(1) * F(3));
    FS(4, F(5) * F(6));
    FS(1, F(0) * F(6));
    FS(0, F(5) * F(3));
    FS(2, F(4) + F(2));
    FS(0, F(1) + F(0));
    FS(1, F(7) + F(2));
    FS(0, F(7) + F(0));
    STFS(R(31) + 12, 1);
    STFS(R(31) + 28, 0);
}

/* 0x80256AC0: a leaf */
static void g3d_56ac0(GM_CTX) {
    LFS(3, R(3) + 12);
    LFS(2, R(4) + 12);
    LFS(1, R(3) + 28);
    LFS(0, R(4) + 16);
    FS(2, F(3) - F(2));
    FS(0, F(1) + F(0));
    STFS(R(3) + 12, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80256AF0: calls nw4r::math::SinCosFIdx; a 64-byte frame */
static void g3d_56af0(GM_CTX) {
    I2_FN(0x80256AF0u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E76C);
    FS(1, F(0) * F(1));
    NV_R(31, R(4));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80256B34u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(0, R(1) + 12);
    LFS(5, R(31) + 4);
    LFS(2, R(31) + 0);
    FS(8, F(5) * F(0));
    LFS(6, R(1) + 8);
    FS(1, F(2) * F(0));
    LFS(3, R(30) + 12);
    LFS(7, F_0_5_E764);
    FS(0, F(2) * F(6));
    ctx->f[12].u = ctx->f[8].u ^ 0x8000000000000000ull;
    LFS(2, R(30) + 28);
    FS(4, F(3) - F(7));
    LFS(30, R(30) + 0);
    FS(3, F(2) - F(7));
    LFS(13, R(30) + 16);
    FS(2, F(5) * F(6));
    LFS(11, R(30) + 4);
    FS(6, F(0) * F(4));
    LFS(10, R(30) + 20);
    FS(5, F(1) * F(3));
    LFS(9, R(30) + 8);
    FS(4, F(12) * F(4));
    LFS(8, R(30) + 24);
    FS(3, F(2) * F(3));
    FS(5, F(6) + F(5));
    FS(31, F(0) * F(30));
    FS(6, F(1) * F(13));
    FS(3, F(4) + F(3));
    FS(4, F(7) + F(5));
    FS(31, F(31) + F(6));
    FS(7, F(7) + F(3));
    STFS(R(30) + 12, 4);
    FS(6, F(12) * F(30));
    FS(5, F(2) * F(13));
    STFS(R(30) + 28, 7);
    FS(4, F(0) * F(11));
    FS(3, F(1) * F(10));
    STFS(R(30) + 0, 31);
    FS(7, F(6) + F(5));
    FS(6, F(12) * F(11));
    FS(5, F(2) * F(10));
    STFS(R(30) + 16, 7);
    FS(7, F(4) + F(3));
    FS(4, F(0) * F(9));
    FS(3, F(1) * F(8));
    STFS(R(30) + 4, 7);
    FS(0, F(2) * F(8));
    FS(1, F(12) * F(9));
    FS(5, F(6) + F(5));
    FS(2, F(4) + F(3));
    FS(0, F(1) + F(0));
    STFS(R(30) + 20, 5);
    STFS(R(30) + 8, 2);
    STFS(R(30) + 24, 0);
}

/* 0x80256C40: calls nw4r::math::SinCosFIdx; a 32-byte frame */
static void g3d_56c40(GM_CTX) {
    I2_FN(0x80256C40u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E76C);
    NV_R(31, R(4));
    FS(1, F(0) * F(1));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80256C74u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(2, R(1) + 12);
    LFS(0, R(30) + 16);
    ctx->f[1].u = ctx->f[2].u ^ 0x8000000000000000ull;
    LFS(4, R(30) + 0);
    LFS(3, R(1) + 8);
    FS(2, F(2) * F(0));
    LFS(11, R(30) + 4);
    FS(0, F(3) * F(0));
    FS(3, F(3) * F(4));
    LFS(9, R(30) + 20);
    FS(1, F(1) * F(4));
    LFS(7, F_0_5_E764);
    LFS(8, R(30) + 8);
    FS(3, F(3) + F(2));
    FS(1, F(1) + F(0));
    LFS(2, R(30) + 12);
    STFS(R(30) + 0, 3);
    LFS(0, R(31) + 12);
    STFS(R(30) + 16, 1);
    FS(2, F(2) - F(0));
    LFS(1, R(30) + 28);
    LFS(5, R(1) + 12);
    LFS(12, R(1) + 8);
    ctx->f[3].u = ctx->f[5].u ^ 0x8000000000000000ull;
    LFS(0, R(31) + 16);
    FS(6, F(5) * F(9));
    LFS(4, R(30) + 24);
    FS(10, F(12) * F(11));
    FS(5, F(3) * F(11));
    FS(3, F(12) * F(9));
    FS(6, F(10) + F(6));
    FS(0, F(1) + F(0));
    FS(1, F(5) + F(3));
    STFS(R(30) + 4, 6);
    FS(6, F(2) - F(7));
    STFS(R(30) + 20, 1);
    FS(3, F(0) - F(7));
    LFS(1, R(1) + 12);
    LFS(9, R(1) + 8);
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    FS(2, F(1) * F(4));
    FS(5, F(9) * F(8));
    FS(1, F(0) * F(8));
    FS(0, F(9) * F(4));
    FS(2, F(5) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(30) + 8, 2);
    STFS(R(30) + 24, 0);
    LFS(1, R(1) + 12);
    LFS(5, R(1) + 8);
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    FS(2, F(1) * F(3));
    FS(4, F(5) * F(6));
    FS(1, F(0) * F(6));
    FS(0, F(5) * F(3));
    FS(2, F(4) + F(2));
    FS(0, F(1) + F(0));
    FS(1, F(7) + F(2));
    FS(0, F(7) + F(0));
    STFS(R(30) + 12, 1);
    STFS(R(30) + 28, 0);
}

/* 0x80256D80: a leaf */
static void g3d_56d80(GM_CTX) {
    LFS(1, R(3) + 28);
    LFS(0, R(4) + 16);
    LFS(3, R(3) + 12);
    LFS(2, R(4) + 12);
    FS(0, F(1) + F(0));
    LFS(7, F_0_5_E764);
    FS(4, F(3) - F(2));
    LFS(5, R(4) + 4);
    FS(0, F(0) - F(7));
    LFS(3, R(3) + 20);
    LFS(2, R(3) + 16);
    FS(6, F(4) - F(7));
    FS(0, F(5) * F(0));
    LFS(11, R(4) + 0);
    FS(4, F(2) * F(5));
    LFS(8, R(3) + 0);
    FS(2, F(11) * F(6));
    FS(10, F(8) * F(11));
    FS(0, F(7) + F(0));
    LFS(9, R(3) + 4);
    FS(6, F(7) + F(2));
    LFS(8, R(3) + 8);
    LFS(2, R(3) + 24);
    FS(9, F(9) * F(11));
    FS(7, F(8) * F(11));
    STFS(R(3) + 0, 10);
    FS(3, F(3) * F(5));
    FS(2, F(2) * F(5));
    STFS(R(3) + 4, 9);
    FS(0, F(1) * F(0));
    STFS(R(3) + 8, 7);
    STFS(R(3) + 12, 6);
    STFS(R(3) + 16, 4);
    STFS(R(3) + 20, 3);
    STFS(R(3) + 24, 2);
    STFS(R(3) + 28, 0);
}

/* 0x80256E20: calls nw4r::math::SinCosFIdx; a 80-byte frame */
static void g3d_56e20(GM_CTX) {
    I2_FN(0x80256E20u);
    LFS(1, R(4) + 8);
    LFS(0, F_0_711111_E76C);
    FS(1, F(0) * F(1));
    NV_R(31, R(4));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(1) + 12;
    BL(0x80256E6Cu, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
    LFS(2, R(1) + 12);
    LFS(5, R(31) + 4);
    LFS(1, R(30) + 12);
    LFS(0, R(31) + 12);
    FS(9, F(5) * F(2));
    LFS(8, R(31) + 0);
    FS(4, F(1) - F(0));
    LFS(6, R(1) + 8);
    FS(1, F(8) * F(2));
    LFS(7, F_0_5_E764);
    FS(0, F(8) * F(6));
    LFS(3, R(30) + 28);
    LFS(2, R(31) + 16);
    ctx->f[12].u = ctx->f[9].u ^ 0x8000000000000000ull;
    LFS(29, R(30) + 0);
    FS(4, F(4) - F(7));
    FS(3, F(3) + F(2));
    LFS(31, R(30) + 16);
    FS(2, F(5) * F(6));
    FS(6, F(0) * F(4));
    LFS(11, R(30) + 4);
    FS(3, F(3) - F(7));
    FS(4, F(12) * F(4));
    LFS(10, R(30) + 20);
    FS(30, F(0) * F(29));
    FS(5, F(1) * F(3));
    LFS(9, R(30) + 8);
    FS(3, F(2) * F(3));
    FS(13, F(1) * F(31));
    LFS(8, R(30) + 24);
    FS(5, F(6) + F(5));
    FS(3, F(4) + F(3));
    FS(6, F(30) + F(13));
    FS(4, F(7) + F(5));
    FS(7, F(7) + F(3));
    STFS(R(30) + 0, 6);
    FS(6, F(12) * F(29));
    STFS(R(30) + 12, 4);
    FS(5, F(2) * F(31));
    FS(4, F(0) * F(11));
    STFS(R(30) + 28, 7);
    FS(3, F(1) * F(10));
    FS(7, F(6) + F(5));
    FS(6, F(12) * F(11));
    FS(5, F(2) * F(10));
    STFS(R(30) + 16, 7);
    FS(7, F(4) + F(3));
    FS(4, F(0) * F(9));
    FS(3, F(1) * F(8));
    STFS(R(30) + 4, 7);
    FS(0, F(2) * F(8));
    FS(1, F(12) * F(9));
    FS(5, F(6) + F(5));
    FS(2, F(4) + F(3));
    FS(0, F(1) + F(0));
    STFS(R(30) + 20, 5);
    STFS(R(30) + 8, 2);
    STFS(R(30) + 24, 0);
}

/* 0x80256F90: virtual calls; a 16-byte frame */
static void g3d_56f90(GM_CTX) {
    I2_FN(0x80256F90u);
    R(0) = rotl32(R(6), 31) & 0x7u;
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) == 0) {
            R(6) = GM_HA(D_802F8F7C);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = D_802F8F7C;
            R(4) = R(5);
            R(12) = gm_u32(R(6) + R(0));
            ctx->ctr = R(12);
            ctx->lr = 0x80256FFCu; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(6) = GM_HA(D_802F8F60);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = D_802F8F60;
            R(4) = R(5);
            R(12) = gm_u32(R(6) + R(0));
            ctx->ctr = R(12);
            ctx->lr = 0x80256FDCu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        LFS(1, F_0_E760);
        R(3) = 1;
        LFS(0, F_1_E768);
        STFS(R(31) + 32, 1);
        STFS(R(31) + 36, 1);
        STFS(R(31) + 40, 0);
        STFS(R(31) + 44, 1);
    } else {
        R(3) = 0;
    }
}

/* ================================================================== nw4r::g3d::ScnObj */

/* 0x80257620: a leaf */
static void g3d_57620(GM_CTX) {
    LFS(0, R(3) + 152);
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
}

/* 0x80257630: a leaf */
static void g3d_57630(GM_CTX) {
    LFS(1, R(3) + 152);
}

/* 0x80257740: virtual calls */
static void g3d_57740(GM_CTX) {
    if (CMPS(R(5), 0) == 0) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = 9;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        if (CMPS(R(4), 2) >= 0) {
            R(3) = 0;
        } else {
            R(7) = (int32_t)R(4) * 24;
            R(0) = gm_u32(R(5) + 4);
            R(6) = gm_u32(R(5) + 0);
            R(4) = 9;
            R(7) = R(3) + R(7);
            gm_set_u32(R(7) + 156, R(6));
            gm_set_u32(R(7) + 160, R(0));
            R(0) = gm_u32(R(5) + 8);
            gm_set_u32(R(7) + 164, R(0));
            R(0) = gm_u32(R(5) + 16);
            R(6) = gm_u32(R(5) + 12);
            gm_set_u32(R(7) + 168, R(6));
            gm_set_u32(R(7) + 172, R(0));
            R(0) = gm_u32(R(5) + 20);
            R(5) = 1;
            gm_set_u32(R(7) + 176, R(0));
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x802577C0: a leaf */
static void g3d_577c0(GM_CTX) {

}

/* 0x802577D0: a leaf */
static void g3d_577d0(GM_CTX) {
    if (CMPS(R(5), 0) == 0) {
        R(3) = 0;
    } else {
        if (CMPS(R(4), 2) >= 0) {
            R(3) = 0;
        } else {
            R(0) = (int32_t)R(4) * 24;
            R(10) = R(3) + R(0);
            R(3) = 1;
            R(9) = gm_u32(R(10) + 156);
            R(8) = gm_u32(R(10) + 160);
            R(7) = gm_u32(R(10) + 164);
            R(6) = gm_u32(R(10) + 168);
            R(4) = gm_u32(R(10) + 172);
            R(0) = gm_u32(R(10) + 176);
            gm_set_u32(R(5) + 0, R(9));
            gm_set_u32(R(5) + 4, R(8));
            gm_set_u32(R(5) + 8, R(7));
            gm_set_u32(R(5) + 12, R(6));
            gm_set_u32(R(5) + 16, R(4));
            gm_set_u32(R(5) + 20, R(0));
        }
    }
}

/* 0x80257830: virtual calls; a 16-byte frame */
static void g3d_57830(GM_CTX) {
    I2_FN(0x80257830u);
    R(12) = R(4);
    R(4) = R(5);
    ctx->ctr = R(12);
    ctx->lr = 0x8025784Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80257D20: virtual calls; a 32-byte frame */
static void g3d_57d20(GM_CTX) {
    I2_FN(0x80257D20u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    if (CR_BIT(ctx, 2)) {
        R(12) = R(28);
        R(4) = R(29);
        ctx->ctr = R(12);
        ctx->lr = 0x80257DD0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        } else {
            NV_R(30, 0);
            NV_R(31, 0);
            for (;;) {
                R(0) = gm_u32(R(27) + 228);
                if (CMPU(R(30), R(0)) < 0) {
                    GM_LOOP();
                    R(3) = gm_u32(R(27) + 220);
                    R(4) = R(28);
                    R(5) = R(29);
                    R(6) = 0;
                    R(3) = gm_u32(R(3) + R(31));
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 28);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80257E08u; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 1) != 0) {
                        NV_R(31, R(31) + 4);
                        NV_R(30, R(30) + 1);
                    } else {
                        R(3) = 1;
                        R(11) = R(1) + 32;
                        return;
                    }
                } else {
                    R(3) = 0;
                    R(11) = R(1) + 32;
                    return;
                }
            }
        }
    } else {
        NV_R(30, 0);
        NV_R(31, 0);
        for (;;) {
            R(0) = gm_u32(R(27) + 228);
            if (CMPU(R(30), R(0)) < 0) {
                GM_LOOP();
                R(3) = gm_u32(R(27) + 220);
                R(4) = R(28);
                R(5) = R(29);
                R(6) = 0;
                R(3) = gm_u32(R(3) + R(31));
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                ctx->lr = 0x80257D78u; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(3), 1) != 0) {
                    NV_R(31, R(31) + 4);
                    NV_R(30, R(30) + 1);
                } else {
                    R(3) = 1;
                    R(11) = R(1) + 32;
                    return;
                }
            } else {
                R(12) = R(28);
                R(3) = R(27);
                R(4) = R(29);
                ctx->ctr = R(12);
                ctx->lr = 0x80257DB0u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = R(3) - 1;
                R(0) = cntlzw(R(0));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(11) = R(1) + 32;
                return;
            }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x80257F80: calls fn_80257FC0 */
static void g3d_57f80(GM_CTX) {
    do {
        if (CMPU(R(4), 0x9u) < 0) {
            R(7) = R(4) - 1;
            R(8) = 1;
            R(0) = gm_u32(R(3) + 204);
            { uint32_t s_ = R(7) & 63; R(7) = s_ > 31 ? 0 : R(8) << s_; }
            R(0) = R(7) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                break;
            }
        }
        R(0) = 0;
    } while (0);
    if (CMPS(R(0), 0) == 0) {
        hle_fn_80257FC0(ctx, base);
    }
}

/* 0x80258680: virtual calls; a 16-byte frame */
static void g3d_58680(GM_CTX) {
    I2_FN(0x80258680u);
    R(0) = gm_u32(R(3) + 228);
    R(6) = gm_u32(R(3) + 220);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(6);
    R(7) = R(6) + R(0);
    for (;;) {
        if (CMPU(R(5), R(7)) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(5) + 0);
            if (CMPU(R(0), R(4)) != 0) {
                GM_LOOP();
                R(5) = R(5) + 4;
            } else {
                break;
            }
        }
    }
    if (CMPU(R(5), R(7)) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(0) = R(5) - R(6);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
        R(12) = gm_u32(R(12) + 56);
        { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        ctx->ctr = R(12);
        ctx->lr = 0x802586E4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    }
}

/* 0x80258780: calls fn_80249A70; virtual calls; a 16-byte frame */
static void g3d_58780(GM_CTX) {
    I2_FN(0x80258780u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034E780);
        R(4) = VT_8034E780;
        gm_set_u32(R(3) + 0, R(4));
        for (;;) {
            R(4) = gm_u32(R(31) + 228);
            if (CMPS(R(4), 0) != 0) {
                GM_LOOP();
                R(12) = gm_u32(R(31) + 0);
                R(3) = R(31);
                R(4) = R(4) - 1;
                R(12) = gm_u32(R(12) + 56);
                ctx->ctr = R(12);
                ctx->lr = 0x802587C4u; ppc_call_indirect(ctx, base, ctx->ctr);
            } else {
                break;
            }
        }
        if (CMPS(R(31), 0) != 0) {
            R(3) = gm_u32(R(31) + 212);
            R(4) = GM_HA(VT_8034E7F4);
            R(4) = VT_8034E7F4;
            gm_set_u32(R(31) + 0, R(4));
            cr_cmp_s(ctx, 1, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 6)) {
                R(0) = gm_u8(R(31) + 217);
                if (CMPS(R(0), 1) == 0) {
                    if (!CR_BIT(ctx, 6)) {
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = 1;
                        R(12) = gm_u32(R(12) + 8);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80258814u; ppc_call_indirect(ctx, base, ctx->ctr);
                    }
                }
            }
            R(3) = R(31);
            R(4) = 0;
            BL(0x80258820u, hle_fn_80249A70);
        }
    }
    R(3) = R(31);
}

/* 0x80258840: a leaf */
static void g3d_58840(GM_CTX) {
    R(3) = GM_HA(D_802F8F98);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8F98;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F86F0);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F86F0;
        R(0) = R(3) - R(0);
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    } else {
        R(3) = 1;
    }
}

/* 0x80258880: a leaf */
static void g3d_58880(GM_CTX) {
    R(3) = GM_HA(D_802F8FA8);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8FA8;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8F98);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8F98;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F86F0);
            R(3) = D_802F86F0;
            R(0) = R(3) - R(0);
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x802588D0: virtual calls; a 16-byte frame */
static void g3d_588d0(GM_CTX) {
    I2_FN(0x802588D0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802588ECu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x80258900: a leaf */
static void g3d_58900(GM_CTX) {
    R(3) = GM_HA(D_802F8FA8);
    R(3) = D_802F8FA8;
}

/* 0x80258910: calls fn_80249A70; virtual calls; a 16-byte frame */
static void g3d_58910(GM_CTX) {
    I2_FN(0x80258910u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(3) + 212);
            R(4) = GM_HA(VT_8034E7F4);
            R(4) = VT_8034E7F4;
            gm_set_u32(R(3) + 0, R(4));
            cr_cmp_s(ctx, 1, (int32_t)R(5), 0);
            if (!CR_BIT(ctx, 6)) {
                R(0) = gm_u8(R(3) + 217);
                if (CMPS(R(0), 1) == 0) {
                    if (!CR_BIT(ctx, 6)) {
                        R(12) = gm_u32(R(5) + 0);
                        R(3) = R(5);
                        R(4) = 1;
                        R(12) = gm_u32(R(12) + 8);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80258970u; ppc_call_indirect(ctx, base, ctx->ctr);
                    }
                }
            }
            R(3) = R(31);
            R(4) = 0;
            BL(0x8025897Cu, hle_fn_80249A70);
        }
    }
    R(3) = R(31);
}

/* 0x802589A0: virtual calls; a 16-byte frame */
static void g3d_589a0(GM_CTX) {
    I2_FN(0x802589A0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802589BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x802589D0: a leaf */
static void g3d_589d0(GM_CTX) {
    R(3) = GM_HA(D_802F8F98);
    R(3) = D_802F8F98;
}

/* ================================================================== nw4r::g3d::ScnRoot */

/* 0x802594E0: calls fn_80258780; virtual calls; a 16-byte frame */
static void g3d_594e0(GM_CTX) {
    I2_FN(0x802594E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 10376);
        R(4) = GM_HA(VT_8034E858);
        R(4) = VT_8034E858;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(0);
            R(4) = 0x10000u;
            R(12) = gm_u32(R(3) + 0);
            R(6) = R(31);
            R(4) = R(4) + 3;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x80259538u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = R(31);
        R(4) = 0;
        BL(0x80259544u, hle_fn_80258780);
    }
    R(3) = R(31);
}

/* 0x80259F60: calls fn_80259760; a 16-byte frame */
static void g3d_59f60(GM_CTX) {
    I2_FN(0x80259F60u);
    R(5) = GM_HA(FN_80259FC0);
    R(5) = FN_80259FC0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(31) + 16);
    R(3) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    BL(0x80259F90u, hle_fn_80259760);
    R(0) = gm_u32(R(31) + 20);
    R(5) = GM_HA(FN_8025A050);
    R(3) = gm_u32(R(31) + 8);
    R(5) = FN_8025A050;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    BL(0x80259FACu, hle_fn_80259760);
}

/* 0x80259FC0: virtual calls; a 32-byte frame */
static void g3d_59fc0(GM_CTX) {
    I2_FN(0x80259FC0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 208);
    R(5) = gm_u8(R(4) + 208);
    if (CMPS(R(0), R(5)) != 0) {
        R(0) = R(5) ^R(0);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
        R(0) = R(0) &R(5);
        R(0) = R(3) - R(0);
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(12) = gm_u32(R(4) + 0);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x80259FFCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 0);
        ctx->f[31].u = ctx->f[1].u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8025A014u; ppc_call_indirect(ctx, base, ctx->ctr);
        cr_fcmp(ctx, 0, F(1), F(31));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 1) & 0x1u;
    }
}

/* 0x8025A050: virtual calls; a 32-byte frame */
static void g3d_5a050(GM_CTX) {
    I2_FN(0x8025A050u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 209);
    R(5) = gm_u8(R(4) + 209);
    if (CMPS(R(0), R(5)) != 0) {
        R(0) = R(5) ^R(0);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
        R(0) = R(0) &R(5);
        R(0) = R(3) - R(0);
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(12) = gm_u32(R(4) + 0);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        ctx->lr = 0x8025A08Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 0);
        ctx->f[31].u = ctx->f[1].u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        ctx->lr = 0x8025A0A4u; ppc_call_indirect(ctx, base, ctx->ctr);
        cr_fcmp(ctx, 0, F(1), F(31));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 1) & 0x1u;
    }
}

/* 0x8025A0E0: calls fn_80259760; a 16-byte frame */
static void g3d_5a0e0(GM_CTX) {
    I2_FN(0x8025A0E0u);
    NV_R(31, R(5));
    R(5) = R(4);
    NV_R(30, R(3));
    R(0) = gm_u32(R(30) + 16);
    R(3) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    BL(0x8025A114u, hle_fn_80259760);
    R(0) = gm_u32(R(30) + 20);
    R(5) = R(31);
    R(3) = gm_u32(R(30) + 8);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    BL(0x8025A12Cu, hle_fn_80259760);
}

/* 0x8025A270: a leaf */
static void g3d_5a270(GM_CTX) {
    R(3) = 0;
}

/* 0x8025A290: calls __dl__FPv; a 16-byte frame */
static void g3d_5a290(GM_CTX) {
    I2_FN(0x8025A290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8025A2B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8025A2D0: a leaf */
static void g3d_5a2d0(GM_CTX) {
    R(3) = GM_HA(D_802F8FC8);
    R(0) = gm_u32(R(4) + 0);
    R(3) = D_802F8FC8;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8FB8);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8FB8;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F8F98);
            R(3) = D_802F8F98;
            if (CMPU(R(0), R(3)) != 0) {
                R(3) = GM_HA(D_802F86F0);
                R(3) = D_802F86F0;
                R(0) = R(3) - R(0);
                R(0) = cntlzw(R(0));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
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

/* 0x8025A340: virtual calls; a 16-byte frame */
static void g3d_5a340(GM_CTX) {
    I2_FN(0x8025A340u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8025A35Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x8025A370: a leaf */
static void g3d_5a370(GM_CTX) {
    R(3) = GM_HA(D_802F8FC8);
    R(3) = D_802F8FC8;
}

/* ================================================================== nw4r::g3d::ScnMdlSimple */

/* 0x8025A380 nw4r::g3d::ScnMdlSimple::Construct: calls MEMAllocFromAllocator, fn_8025C030; a
 * 64-byte frame */
static void g3d_nw4r_g3d_ScnMdlSimple_Construct(GM_CTX) {
    I2_FN(0x8025A380u);
    R(9) = gm_u32(R(5) + 0);
    NV_R(25, R(3));
    NV_R(26, R(5));
    NV_R(27, R(6));
    if (CMPS(R(9), 0) != 0) {
        if (CMPS(R(6), 0) != 0) {
            if (CMPS(R(6), 16) > 0) {
                NV_R(27, 16);
            }
        } else {
            NV_R(27, 1);
        }
        NV_R(31, gm_u32(R(9) + 104));
        R(8) = R(9) + 76;
        R(5) = gm_u8(R(9) + 108);
        R(0) = 0;
        R(6) = (int32_t)R(31) * 48;
        R(7) = gm_u32(R(9) + 112);
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        R(7) = gm_u32(R(8) + R(7));
        R(5) = R(6) + 31;
        R(5) = R(5) & 0xFFFFFFE0u;
        R(10) = rotl32(R(7), 2) & 0xFFFFFFFCu;
        R(8) = (int32_t)R(27) * (int32_t)R(5);
        R(6) = (int32_t)R(7) * 48;
        R(5) = (int32_t)R(31) * 36;
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 0);
        } else {
            R(5) = R(5) + 31;
            R(5) = R(5) & 0xFFFFFFE0u;
            NV_R(30, (int32_t)R(27) * (int32_t)R(5));
        }
        R(5) = R(6) + 351;
        R(7) = gm_u8(R(9) + 109);
        NV_R(29, R(5) & 0xFFFFFFE0u);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(5) = R(29) + R(10);
        R(6) = (uint32_t)-(int32_t)R(7);
        R(5) = R(5) + 31;
        NV_R(28, R(5) & 0xFFFFFFE0u);
        R(6) = R(6) |R(7);
        R(5) = R(28) + R(8);
        R(5) = R(5) + 31;
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(6) = (uint32_t)(v_ >> 31); }
        NV_R(23, R(5) & 0xFFFFFFE0u);
        R(5) = R(23) + R(30);
        NV_R(24, R(8) &R(6));
        R(5) = R(5) + 31;
        NV_R(22, R(5) & 0xFFFFFFE0u);
        R(5) = R(22) + R(24);
        R(5) = R(5) + 31;
        R(5) = R(5) & 0xFFFFFFE0u;
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(4) + 0, R(5));
        }
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(25);
            R(4) = R(5);
            BL(0x8025A48Cu, MEMAllocFromAllocator_801D5540);
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3);
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(24), 0) == 0) {
                        R(10) = 0;
                    } else {
                        R(10) = R(3) + R(22);
                    }
                    if (CMPS(R(30), 0) == 0) {
                        R(9) = 0;
                    } else {
                        R(9) = R(3) + R(23);
                    }
                    R(0) = gm_u32(R(26) + 0);
                    R(4) = R(25);
                    gm_set_u32(R(1) + 16, R(0));
                    R(5) = R(1) + 16;
                    R(6) = R(3) + 320;
                    R(7) = R(3) + R(29);
                    gm_set_u32(R(1) + 8, R(27));
                    R(8) = R(3) + R(28);
                    gm_set_u32(R(1) + 12, R(31));
                    BL(0x8025A4F4u, hle_fn_8025C030);
                    R(0) = R(3);
                }
            } else {
                R(3) = 0;
                R(11) = R(1) + 64;
                return;
            }
        }
        R(3) = R(0);
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 64;
}

/* 0x8025AB10: calls fn_8025A520, fn_80243000, fn_8025EC70, fn_802570E0, fn_8022B310, DCStoreRange,
 * fn_80250710, fn_80250230, fn_8022B380, fn_8024FEF0, fn_80252710, fn_80257A40; virtual calls; a
 * 64-byte frame */
static void g3d_5ab10(GM_CTX) {
    I2_FN(0x8025AB10u);
    do {
        cr_cmp_u(ctx, 0, R(4), 0x9u);
        NV_R(31, R(6));
        NV_R(30, R(5));
        NV_R(29, R(3));
        if (CR_BIT(ctx, 0)) {
            R(5) = R(4) - 1;
            R(6) = 1;
            R(0) = gm_u32(R(3) + 204);
            { uint32_t s_ = R(5) & 63; R(5) = s_ > 31 ? 0 : R(6) << s_; }
            R(0) = R(5) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                break;
            }
        }
        R(0) = 0;
    } while (0);
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(4), 6) == 0) {
            R(4) = gm_u32(R(3) + 212);
            if (CMPS(R(4), 0) != 0) {
                R(0) = gm_u16(R(3) + 218);
                R(0) = R(0) & 0x10u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(3) + 216);
                    R(0) = R(0) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(4) + 0);
                        R(3) = R(4);
                        R(5) = R(29);
                        R(6) = R(30);
                        R(12) = gm_u32(R(12) + 24);
                        R(7) = R(31);
                        R(4) = 1;
                        ctx->ctr = R(12);
                        ctx->lr = 0x8025B090u; ppc_call_indirect(ctx, base, ctx->ctr);
                    }
                }
            }
            if (CMPS(R(31), 0) == 0) {
                R(10) = gm_u32(R(29) + 280);
            } else {
                R(10) = gm_u32(R(31) + 0);
            }
            R(5) = gm_u32(R(29) + 248);
            if (CMPS(R(5), 0) == 0) {
                R(5) = 0;
            } else {
                R(0) = gm_u16(R(29) + 258);
                R(4) = gm_u8(R(29) + 257);
                R(3) = (int32_t)R(0) * 36;
                R(0) = R(3) + 31;
                R(0) = R(0) & 0xFFFFFFE0u;
                R(0) = (int32_t)R(4) * (int32_t)R(0);
                R(5) = R(5) + R(0);
            }
            R(6) = gm_u32(R(29) + 252);
            if (CMPS(R(6), 0) == 0) {
                R(6) = 0;
            } else {
                R(0) = gm_u16(R(29) + 258);
                R(4) = gm_u8(R(29) + 257);
                R(3) = (int32_t)R(0) * 48;
                R(0) = R(3) + 31;
                R(0) = R(0) & 0xFFFFFFE0u;
                R(0) = (int32_t)R(4) * (int32_t)R(0);
                R(6) = R(6) + R(0);
            }
            R(0) = gm_u16(R(29) + 258);
            R(3) = R(1) + 12;
            R(9) = gm_u8(R(29) + 257);
            R(8) = 0;
            R(4) = (int32_t)R(0) * 48;
            R(7) = gm_u32(R(29) + 272);
            R(11) = gm_u32(R(29) + 244);
            R(0) = gm_u32(R(29) + 232);
            R(4) = R(4) + 31;
            gm_set_u32(R(1) + 12, R(0));
            R(0) = R(4) & 0xFFFFFFE0u;
            R(0) = (int32_t)R(9) * (int32_t)R(0);
            R(9) = 0;
            R(4) = R(11) + R(0);
            BL(0x8025B140u, hle_fn_80252710);
            R(3) = gm_u32(R(29) + 212);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u16(R(29) + 218);
                R(0) = R(0) & 0x10u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(29) + 216);
                    R(0) = R(0) & 0x4u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(3) + 0);
                        R(5) = R(29);
                        R(6) = R(30);
                        R(7) = R(31);
                        R(12) = gm_u32(R(12) + 24);
                        R(4) = 4;
                        ctx->ctr = R(12);
                        ctx->lr = 0x8025B184u; ppc_call_indirect(ctx, base, ctx->ctr);
                    }
                }
            }
        } else {
            if (!CR_BIT(ctx, 0)) {
                R(5) = 0x10000u;
                R(0) = R(5) + 1;
                if (CMPS(R(4), R(0)) == 0) {
                    R(12) = gm_u32(R(29) + 0);
                    R(3) = R(29);
                    R(4) = R(31);
                    R(12) = gm_u32(R(12) + 56);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8025B370u; ppc_call_indirect(ctx, base, ctx->ctr);
                    return;
                } else {
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(4), 8) == 0) {
                            R(3) = gm_u32(R(3) + 292);
                            if (CMPS(R(3), 0) != 0) {
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 36);
                                ctx->ctr = R(12);
                                ctx->lr = 0x8025B2E4u; ppc_call_indirect(ctx, base, ctx->ctr);
                            }
                            R(3) = gm_u32(R(29) + 296);
                            if (CMPS(R(3), 0) != 0) {
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 36);
                                ctx->ctr = R(12);
                                ctx->lr = 0x8025B300u; ppc_call_indirect(ctx, base, ctx->ctr);
                            }
                            R(3) = gm_u32(R(29) + 300);
                            if (CMPS(R(3), 0) != 0) {
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 36);
                                ctx->ctr = R(12);
                                ctx->lr = 0x8025B31Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                            }
                            R(3) = gm_u32(R(29) + 304);
                            if (CMPS(R(3), 0) != 0) {
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 36);
                                ctx->ctr = R(12);
                                ctx->lr = 0x8025B338u; ppc_call_indirect(ctx, base, ctx->ctr);
                            }
                            R(3) = gm_u32(R(29) + 308);
                            if (CMPS(R(3), 0) == 0) {
                                return;
                            } else {
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 36);
                                ctx->ctr = R(12);
                                ctx->lr = 0x8025B354u; ppc_call_indirect(ctx, base, ctx->ctr);
                                return;
                            }
                        } else {
                            if (CR_BIT(ctx, 0)) {
                                R(4) = gm_u32(R(3) + 212);
                                if (CMPS(R(4), 0) != 0) {
                                    R(0) = gm_u16(R(3) + 218);
                                    R(0) = R(0) & 0x20u;
                                    CR0(ctx, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(0) = gm_u8(R(3) + 216);
                                        R(0) = R(0) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (!CR_BIT(ctx, 2)) {
                                            R(12) = gm_u32(R(4) + 0);
                                            R(3) = R(4);
                                            R(5) = R(29);
                                            R(6) = R(30);
                                            R(12) = gm_u32(R(12) + 28);
                                            R(7) = R(31);
                                            R(4) = 1;
                                            ctx->ctr = R(12);
                                            ctx->lr = 0x8025B1D0u; ppc_call_indirect(ctx, base, ctx->ctr);
                                        }
                                    }
                                }
                                if (CMPS(R(31), 0) == 0) {
                                    R(10) = gm_u32(R(29) + 280);
                                } else {
                                    R(10) = gm_u32(R(31) + 0);
                                }
                                R(5) = gm_u32(R(29) + 248);
                                if (CMPS(R(5), 0) == 0) {
                                    R(5) = 0;
                                } else {
                                    R(0) = gm_u16(R(29) + 258);
                                    R(4) = gm_u8(R(29) + 257);
                                    R(3) = (int32_t)R(0) * 36;
                                    R(0) = R(3) + 31;
                                    R(0) = R(0) & 0xFFFFFFE0u;
                                    R(0) = (int32_t)R(4) * (int32_t)R(0);
                                    R(5) = R(5) + R(0);
                                }
                                R(6) = gm_u32(R(29) + 252);
                                if (CMPS(R(6), 0) == 0) {
                                    R(6) = 0;
                                } else {
                                    R(0) = gm_u16(R(29) + 258);
                                    R(4) = gm_u8(R(29) + 257);
                                    R(3) = (int32_t)R(0) * 48;
                                    R(0) = R(3) + 31;
                                    R(0) = R(0) & 0xFFFFFFE0u;
                                    R(0) = (int32_t)R(4) * (int32_t)R(0);
                                    R(6) = R(6) + R(0);
                                }
                                R(0) = gm_u16(R(29) + 258);
                                R(3) = R(1) + 8;
                                R(9) = gm_u8(R(29) + 257);
                                R(7) = 0;
                                R(4) = (int32_t)R(0) * 48;
                                R(8) = gm_u32(R(29) + 276);
                                R(11) = gm_u32(R(29) + 244);
                                R(0) = gm_u32(R(29) + 232);
                                R(4) = R(4) + 31;
                                gm_set_u32(R(1) + 8, R(0));
                                R(0) = R(4) & 0xFFFFFFE0u;
                                R(0) = (int32_t)R(9) * (int32_t)R(0);
                                R(9) = 0;
                                R(4) = R(11) + R(0);
                                BL(0x8025B280u, hle_fn_80252710);
                                R(3) = gm_u32(R(29) + 212);
                                if (CMPS(R(3), 0) == 0) {
                                    return;
                                } else {
                                    R(0) = gm_u16(R(29) + 218);
                                    R(0) = R(0) & 0x20u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        return;
                                    } else {
                                        R(0) = gm_u8(R(29) + 216);
                                        R(0) = R(0) & 0x4u;
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) {
                                            return;
                                        } else {
                                            R(12) = gm_u32(R(3) + 0);
                                            R(5) = R(29);
                                            R(6) = R(30);
                                            R(7) = R(31);
                                            R(12) = gm_u32(R(12) + 28);
                                            R(4) = 4;
                                            ctx->ctr = R(12);
                                            ctx->lr = 0x8025B2C4u; ppc_call_indirect(ctx, base, ctx->ctr);
                                            return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (CMPS(R(4), 3) != 0) {
                    if (!CR_BIT(ctx, 0)) {
                        if (CMPS(R(4), 5) >= 0) {
                            R(0) = gm_u32(R(3) + 204);
                            R(3) = R(31);
                            R(12) = gm_u32(R(31) + 0);
                            R(4) = R(29);
                            R(5) = R(0) & 0x20000000u;
                            R(0) = R(0) & 0x40000000u;
                            R(5) = cntlzw(R(5));
                            R(12) = gm_u32(R(12) + 12);
                            R(0) = cntlzw(R(0));
                            R(5) = rotl32(R(5), 27) & 0x7FFFFFFu;
                            R(6) = rotl32(R(0), 27) & 0x7FFFFFFu;
                            ctx->ctr = R(12);
                            ctx->lr = 0x8025ABF4u; ppc_call_indirect(ctx, base, ctx->ctr);
                            return;
                        } else {
                            R(5) = gm_u8(R(3) + 257);
                            R(4) = gm_u8(R(3) + 256);
                            R(5) = R(5) + 1;
                            R(6) = gm_u32(R(3) + 212);
                            R(0) = divw((int32_t)R(5), (int32_t)R(4));
                            cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                            R(0) = (int32_t)R(0) * (int32_t)R(4);
                            R(0) = R(5) - R(0);
                            gm_set_u8(R(3) + 257, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u16(R(3) + 218);
                                R(0) = R(0) & 0x4u;
                                CR0(ctx, R(0));
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = gm_u8(R(3) + 216);
                                    R(0) = R(0) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(6) + 0);
                                        R(3) = R(6);
                                        R(5) = R(29);
                                        R(6) = R(30);
                                        R(12) = gm_u32(R(12) + 20);
                                        R(7) = R(31);
                                        R(4) = 1;
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x8025AD9Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                }
                            }
                            R(3) = R(29);
                            R(4) = R(31);
                            BL(0x8025ADA8u, hle_fn_802570E0);
                            R(3) = gm_u32(R(29) + 212);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = gm_u16(R(29) + 218);
                                R(0) = R(0) & 0x4u;
                                CR0(ctx, R(0));
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = gm_u8(R(29) + 216);
                                    R(0) = R(0) & 0x2u;
                                    CR0(ctx, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(3) + 0);
                                        R(5) = R(29);
                                        R(6) = R(30);
                                        R(7) = R(31);
                                        R(12) = gm_u32(R(12) + 20);
                                        R(4) = 2;
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x8025ADECu; ppc_call_indirect(ctx, base, ctx->ctr);
                                    }
                                }
                            }
                            BL(0x8025ADF0u, hle_fn_8022B310);
                            if (CMPS(R(3), 0) == 0) {
                                R(5) = gm_u32(R(29) + 248);
                                if (CMPS(R(5), 0) == 0) {
                                    R(4) = 0;
                                } else {
                                    R(0) = gm_u16(R(29) + 258);
                                    R(4) = gm_u8(R(29) + 257);
                                    R(3) = (int32_t)R(0) * 36;
                                    R(0) = R(3) + 31;
                                    R(0) = R(0) & 0xFFFFFFE0u;
                                    R(0) = (int32_t)R(4) * (int32_t)R(0);
                                    R(4) = R(5) + R(0);
                                }
                                R(6) = gm_u32(R(29) + 252);
                                if (CMPS(R(6), 0) == 0) {
                                    R(10) = 0;
                                } else {
                                    R(0) = gm_u16(R(29) + 258);
                                    R(5) = gm_u8(R(29) + 257);
                                    R(3) = (int32_t)R(0) * 48;
                                    R(0) = R(3) + 31;
                                    R(0) = R(0) & 0xFFFFFFE0u;
                                    R(0) = (int32_t)R(5) * (int32_t)R(0);
                                    R(10) = R(6) + R(0);
                                }
                                R(0) = gm_u32(R(29) + 232);
                                R(8) = R(31);
                                gm_set_u32(R(1) + 24, R(0));
                                R(9) = R(1) + 24;
                                R(0) = gm_u16(R(29) + 258);
                                R(11) = gm_u8(R(29) + 257);
                                R(3) = (int32_t)R(0) * 48;
                                R(12) = gm_u32(R(29) + 244);
                                R(5) = gm_u32(R(29) + 236);
                                R(6) = gm_u32(R(29) + 240);
                                R(0) = R(3) + 31;
                                R(7) = gm_u16(R(29) + 258);
                                R(0) = R(0) & 0xFFFFFFE0u;
                                R(0) = (int32_t)R(11) * (int32_t)R(0);
                                R(3) = R(12) + R(0);
                                BL(0x8025B000u, hle_fn_8024FEF0);
                            } else {
                                R(0) = gm_u32(R(29) + 260);
                                R(0) = R(0) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(5) = gm_u32(R(29) + 248);
                                    if (CMPS(R(5), 0) == 0) {
                                        R(4) = 0;
                                    } else {
                                        R(0) = gm_u16(R(29) + 258);
                                        R(4) = gm_u8(R(29) + 257);
                                        R(3) = (int32_t)R(0) * 36;
                                        R(0) = R(3) + 31;
                                        R(0) = R(0) & 0xFFFFFFE0u;
                                        R(0) = (int32_t)R(4) * (int32_t)R(0);
                                        R(4) = R(5) + R(0);
                                    }
                                    R(6) = gm_u32(R(29) + 252);
                                    if (CMPS(R(6), 0) == 0) {
                                        R(10) = 0;
                                    } else {
                                        R(0) = gm_u16(R(29) + 258);
                                        R(5) = gm_u8(R(29) + 257);
                                        R(3) = (int32_t)R(0) * 48;
                                        R(0) = R(3) + 31;
                                        R(0) = R(0) & 0xFFFFFFE0u;
                                        R(0) = (int32_t)R(5) * (int32_t)R(0);
                                        R(10) = R(6) + R(0);
                                    }
                                    R(0) = gm_u32(R(29) + 232);
                                    R(8) = R(31);
                                    gm_set_u32(R(1) + 20, R(0));
                                    R(9) = R(1) + 20;
                                    R(0) = gm_u16(R(29) + 258);
                                    R(11) = gm_u8(R(29) + 257);
                                    R(3) = (int32_t)R(0) * 48;
                                    R(12) = gm_u32(R(29) + 244);
                                    R(5) = gm_u32(R(29) + 236);
                                    R(6) = gm_u32(R(29) + 240);
                                    R(0) = R(3) + 31;
                                    R(7) = gm_u16(R(29) + 258);
                                    R(0) = R(0) & 0xFFFFFFE0u;
                                    R(0) = (int32_t)R(11) * (int32_t)R(0);
                                    R(3) = R(12) + R(0);
                                    BL(0x8025AF58u, hle_fn_80250230);
                                } else {
                                    R(0) = gm_u16(R(29) + 258);
                                    R(3) = gm_u32(R(29) + 236);
                                    R(4) = (int32_t)R(0) * 48;
                                    BL(0x8025AE14u, hle_DCStoreRange);
                                    R(5) = gm_u32(R(29) + 248);
                                    if (CMPS(R(5), 0) == 0) {
                                        R(4) = 0;
                                    } else {
                                        R(0) = gm_u16(R(29) + 258);
                                        R(4) = gm_u8(R(29) + 257);
                                        R(3) = (int32_t)R(0) * 36;
                                        R(0) = R(3) + 31;
                                        R(0) = R(0) & 0xFFFFFFE0u;
                                        R(0) = (int32_t)R(4) * (int32_t)R(0);
                                        R(4) = R(5) + R(0);
                                    }
                                    R(6) = gm_u32(R(29) + 252);
                                    if (CMPS(R(6), 0) == 0) {
                                        R(10) = 0;
                                    } else {
                                        R(0) = gm_u16(R(29) + 258);
                                        R(5) = gm_u8(R(29) + 257);
                                        R(3) = (int32_t)R(0) * 48;
                                        R(0) = R(3) + 31;
                                        R(0) = R(0) & 0xFFFFFFE0u;
                                        R(0) = (int32_t)R(5) * (int32_t)R(0);
                                        R(10) = R(6) + R(0);
                                    }
                                    R(0) = gm_u32(R(29) + 232);
                                    R(8) = R(31);
                                    gm_set_u32(R(1) + 16, R(0));
                                    R(9) = R(1) + 16;
                                    R(0) = gm_u16(R(29) + 258);
                                    R(11) = gm_u8(R(29) + 257);
                                    R(3) = (int32_t)R(0) * 48;
                                    R(12) = gm_u32(R(29) + 244);
                                    R(5) = gm_u32(R(29) + 236);
                                    R(6) = gm_u32(R(29) + 240);
                                    R(0) = R(3) + 31;
                                    R(7) = gm_u16(R(29) + 258);
                                    R(0) = R(0) & 0xFFFFFFE0u;
                                    R(0) = (int32_t)R(11) * (int32_t)R(0);
                                    R(3) = R(12) + R(0);
                                    BL(0x8025AEB4u, hle_fn_80250710);
                                }
                                BL(0x8025AF5Cu, hle_fn_8022B380);
                            }
                            R(3) = gm_u32(R(29) + 212);
                            if (CMPS(R(3), 0) == 0) {
                                return;
                            } else {
                                R(0) = gm_u16(R(29) + 218);
                                R(0) = R(0) & 0x4u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    return;
                                } else {
                                    R(0) = gm_u8(R(29) + 216);
                                    R(0) = R(0) & 0x4u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        return;
                                    } else {
                                        R(12) = gm_u32(R(3) + 0);
                                        R(5) = R(29);
                                        R(6) = R(30);
                                        R(7) = R(31);
                                        R(12) = gm_u32(R(12) + 20);
                                        R(4) = 4;
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x8025B044u; ppc_call_indirect(ctx, base, ctx->ctr);
                                        return;
                                    }
                                }
                            }
                        }
                    } else {
                        if (CMPS(R(4), 1) == 0) {
                            R(3) = R(29);
                            R(4) = R(30);
                            R(5) = R(31);
                            BL(0x8025AC08u, hle_fn_8025A520);
                            R(4) = gm_u32(R(29) + 296);
                            if (CMPS(R(4), 0) != 0) {
                                R(0) = gm_u32(R(29) + 232);
                                R(3) = R(1) + 32;
                                gm_set_u32(R(1) + 32, R(0));
                                BL(0x8025AC24u, hle_fn_80243000);
                            }
                            R(3) = gm_u32(R(29) + 212);
                            if (CMPS(R(3), 0) == 0) {
                                return;
                            } else {
                                R(0) = gm_u16(R(29) + 218);
                                R(0) = R(0) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    return;
                                } else {
                                    R(0) = gm_u8(R(29) + 216);
                                    R(0) = R(0) & 0x4u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        return;
                                    } else {
                                        R(12) = gm_u32(R(3) + 0);
                                        R(5) = R(29);
                                        R(6) = R(30);
                                        R(7) = R(31);
                                        R(12) = gm_u32(R(12) + 12);
                                        R(4) = 4;
                                        ctx->ctr = R(12);
                                        ctx->lr = 0x8025AC68u; ppc_call_indirect(ctx, base, ctx->ctr);
                                        return;
                                    }
                                }
                            }
                        } else {
                            if (!CR_BIT(ctx, 0)) {
                                R(4) = gm_u32(R(3) + 212);
                                if (CMPS(R(4), 0) != 0) {
                                    R(0) = gm_u16(R(3) + 218);
                                    R(0) = R(0) & 0x2u;
                                    CR0(ctx, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(0) = gm_u8(R(3) + 216);
                                        R(0) = R(0) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (!CR_BIT(ctx, 2)) {
                                            R(12) = gm_u32(R(4) + 0);
                                            R(3) = R(4);
                                            R(5) = R(29);
                                            R(6) = R(30);
                                            R(12) = gm_u32(R(12) + 16);
                                            R(7) = R(31);
                                            R(4) = 1;
                                            ctx->ctr = R(12);
                                            ctx->lr = 0x8025ACB4u; ppc_call_indirect(ctx, base, ctx->ctr);
                                        }
                                    }
                                }
                                do {
                                    R(4) = gm_u32(R(29) + 304);
                                    if (CMPS(R(4), 0) == 0) {
                                        R(0) = gm_u32(R(29) + 308);
                                        if (CMPS(R(0), 0) == 0) {
                                            R(0) = gm_u32(R(29) + 300);
                                            if (CMPS(R(0), 0) == 0) {
                                                break;
                                            }
                                        }
                                    }
                                    R(6) = gm_u32(R(29) + 300);
                                    R(3) = R(1) + 28;
                                    R(5) = gm_u32(R(29) + 308);
                                    R(0) = gm_u32(R(29) + 232);
                                    gm_set_u32(R(1) + 28, R(0));
                                    BL(0x8025ACF0u, hle_fn_8025EC70);
                                } while (0);
                                R(3) = gm_u32(R(29) + 212);
                                if (CMPS(R(3), 0) == 0) {
                                    return;
                                } else {
                                    R(0) = gm_u16(R(29) + 218);
                                    R(0) = R(0) & 0x2u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        return;
                                    } else {
                                        R(0) = gm_u8(R(29) + 216);
                                        R(0) = R(0) & 0x4u;
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) {
                                            return;
                                        } else {
                                            R(12) = gm_u32(R(3) + 0);
                                            R(5) = R(29);
                                            R(6) = R(30);
                                            R(7) = R(31);
                                            R(12) = gm_u32(R(12) + 16);
                                            R(4) = 4;
                                            ctx->ctr = R(12);
                                            ctx->lr = 0x8025AD34u; ppc_call_indirect(ctx, base, ctx->ctr);
                                            return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            R(3) = R(29);
            R(5) = R(30);
            R(6) = R(31);
            BL(0x8025B384u, hle_fn_80257A40);
        }
    }
}

/* 0x8025BD70: a leaf */
static void g3d_5bd70(GM_CTX) {
    if (CMPS(R(4), 0) == 0) {
        R(3) = gm_u32(R(3) + 292);
    } else {
        if (CMPS(R(4), 1) == 0) {
            R(3) = gm_u32(R(3) + 296);
        } else {
            if (CMPS(R(4), 2) == 0) {
                R(3) = gm_u32(R(3) + 300);
            } else {
                if (CMPS(R(4), 3) == 0) {
                    R(3) = gm_u32(R(3) + 304);
                } else {
                    if (CMPS(R(4), 4) == 0) {
                        R(3) = gm_u32(R(3) + 308);
                    } else {
                        R(3) = 0;
                    }
                }
            }
        }
    }
}

/* 0x8025BDD0: a leaf */
static void g3d_5bdd0(GM_CTX) {
    if (CMPS(R(4), 0) == 0) {
        R(3) = gm_u32(R(3) + 292);
    } else {
        if (CMPS(R(4), 1) == 0) {
            R(3) = gm_u32(R(3) + 296);
        } else {
            if (CMPS(R(4), 2) == 0) {
                R(3) = gm_u32(R(3) + 300);
            } else {
                if (CMPS(R(4), 3) == 0) {
                    R(3) = gm_u32(R(3) + 304);
                } else {
                    if (CMPS(R(4), 4) == 0) {
                        R(3) = gm_u32(R(3) + 308);
                    } else {
                        R(3) = 0;
                    }
                }
            }
        }
    }
}

/* 0x8025BE30: virtual calls; a 16-byte frame */
static void g3d_5be30(GM_CTX) {
    I2_FN(0x8025BE30u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 292);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        ctx->lr = 0x8025BE64u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = gm_u32(R(31) + 296);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        ctx->lr = 0x8025BE80u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = gm_u32(R(31) + 300);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        ctx->lr = 0x8025BE9Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = gm_u32(R(31) + 304);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        ctx->lr = 0x8025BEB8u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = gm_u32(R(31) + 308);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        ctx->lr = 0x8025BED4u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8025BFE0: a leaf */
static void g3d_5bfe0(GM_CTX) {
    if (CMPS(R(4), 0) == 0) {
        R(3) = gm_u32(R(3) + 264);
    } else {
        if (CMPS(R(4), 1) == 0) {
            R(3) = gm_u32(R(3) + 268);
        } else {
            if (CMPS(R(4), 2) == 0) {
                R(3) = gm_u32(R(3) + 272);
            } else {
                if (CMPS(R(4), 3) == 0) {
                    R(3) = gm_u32(R(3) + 276);
                } else {
                    R(3) = 0;
                }
            }
        }
    }
}

/* 0x8025C370: a leaf */
static void g3d_5c370(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_SCN_MDL_SIMPLE_TYPE_NAME);
    R(0) = gm_u32(R(4) + 0);
    R(3) = NW4R_G3D_SCN_MDL_SIMPLE_TYPE_NAME;
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = GM_HA(D_802F8FA8);
        R(0) = gm_u32(R(4) + 0);
        R(3) = D_802F8FA8;
        if (CMPU(R(0), R(3)) != 0) {
            R(3) = GM_HA(D_802F8F98);
            R(3) = D_802F8F98;
            if (CMPU(R(0), R(3)) != 0) {
                R(3) = GM_HA(D_802F86F0);
                R(3) = D_802F86F0;
                R(0) = R(3) - R(0);
                R(0) = cntlzw(R(0));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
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

/* 0x8025C3E0: virtual calls; a 16-byte frame */
static void g3d_5c3e0(GM_CTX) {
    I2_FN(0x8025C3E0u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8025C3FCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x8025C410: a leaf */
static void g3d_5c410(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_SCN_MDL_SIMPLE_TYPE_NAME);
    R(3) = NW4R_G3D_SCN_MDL_SIMPLE_TYPE_NAME;
}

/* ================================================================== nw4r::g3d::ScnMdl::CopiedMatAccess */

/* 0x8025C5B0: a leaf */
static void g3d_5c5b0(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u32(R(3) + 48);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(4), 0) != 0) {
                R(0) = gm_u32(R(3) + 4);
                R(5) = gm_u32(R(5) + 320);
                R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = gm_u32(R(5) + R(4));
                R(0) = R(0) | 0x800u;
                gm_set_u32(R(5) + R(4), R(0));
            }
            R(3) = gm_u32(R(3) + 48);
            return;
        }
    }
    R(3) = 0;
}

/* 0x8025C600: calls nw4r::g3d::ResMdl::GetResMat; a 16-byte frame */
static void g3d_5c600(GM_CTX) {
    I2_FN(0x8025C600u);
    R(5) = R(3);
    R(4) = gm_u32(R(3) + 0);
    if (CMPS(R(4), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(4) + 232);
            R(3) = R(1) + 8;
            gm_set_u32(R(1) + 8, R(0));
            R(4) = gm_u32(R(5) + 4);
            BL(0x8025C644u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
            R(3) = R(3) + 64;
        } else {
            R(3) = gm_u32(R(3) + 8);
        }
    }
}

/* ================================================================== nw4r::g3d::ScnMdl */

/* 0x8025EB00: calls fn_8025BD70 */
static void g3d_5eb00(GM_CTX) {
    if (CMPS(R(4), 5) != 0) {
        hle_fn_8025BD70(ctx, base);
    } else {
        R(3) = gm_u32(R(3) + 312);
    }
}

/* 0x8025EB20: calls fn_8025BDD0 */
static void g3d_5eb20(GM_CTX) {
    if (CMPS(R(4), 5) != 0) {
        hle_fn_8025BDD0(ctx, base);
    } else {
        R(3) = gm_u32(R(3) + 312);
    }
}

/* 0x8025EC30: virtual calls; a 16-byte frame */
static void g3d_5ec30(GM_CTX) {
    I2_FN(0x8025EC30u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8025EC4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x8025EC60: a leaf */
static void g3d_5ec60(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_SCN_MDL_TYPE_NAME);
    R(3) = NW4R_G3D_SCN_MDL_TYPE_NAME;
}

/* 0x8025EC70: calls nw4r::g3d::ResMdl::GetResMatNumEntries, nw4r::g3d::ResMdl::GetResMat,
 * fn_80244AB0, fn_80245B40, fn_802460B0, fn_802471E0, fn_8023CAA0, fn_802432E0, fn_80244360,
 * nw4r::g3d::ResMatTevColor::DCStore; virtual calls; a 480-byte frame */
static void g3d_5ec70(GM_CTX) {
    I2_FN(0x8025EC70u);
    NV_R(23, R(3));
    NV_R(24, R(4));
    NV_R(25, R(5));
    NV_R(26, R(6));
    BL(0x8025EC98u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
    NV_R(28, R(3));
    NV_R(31, R(1) + 200);
    NV_R(29, R(1) + 168);
    NV_R(27, 0);
    NV_R(30, 0);
    for (;;) {
        if (CMPU(R(27), R(28)) < 0) {
            GM_LOOP();
            R(3) = R(23);
            R(4) = R(27);
            BL(0x8025ECBCu, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
            NV_R(22, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(24);
                R(4) = R(27);
                BL(0x8025ECD4u, hle_fn_80244AB0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(1) + 140;
                    gm_set_u32(R(1) + 136, R(30));
                    if (CMPU(R(3), R(29)) < 0) {
                        R(0) = R(29) + 3;
                        R(0) = R(0) - R(3);
                        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                        ctx->ctr = R(0);
                        if (CR_BIT(ctx, 0)) {
                            for (;;) {
                                gm_set_u32(R(3) + 0, R(30));
                                R(3) = R(3) + 4;
                                ctx->ctr--;
                                if (ctx->ctr != 0) {
                                    GM_LOOP();
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    R(3) = R(1) + 172;
                    gm_set_u32(R(1) + 168, R(30));
                    if (CMPU(R(3), R(31)) < 0) {
                        R(0) = R(31) + 3;
                        R(0) = R(0) - R(3);
                        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                        ctx->ctr = R(0);
                        if (CR_BIT(ctx, 0)) {
                            for (;;) {
                                gm_set_u32(R(3) + 0, R(30));
                                R(3) = R(3) + 4;
                                ctx->ctr--;
                                if (ctx->ctr != 0) {
                                    GM_LOOP();
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    R(12) = gm_u32(R(24) + 0);
                    R(3) = R(24);
                    R(5) = R(27);
                    R(4) = R(1) + 132;
                    R(12) = gm_u32(R(12) + 56);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8025ED58u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(4) = R(22) + 324;
                    R(0) = R(22) + 64;
                    gm_set_u32(R(1) + 24, R(4));
                    R(5) = R(3);
                    R(3) = R(1) + 28;
                    R(4) = R(1) + 24;
                    gm_set_u32(R(1) + 28, R(0));
                    BL(0x8025ED78u, hle_fn_80245B40);
                }
            }
            if (CMPS(R(25), 0) != 0) {
                R(3) = R(25);
                R(4) = R(27);
                BL(0x8025ED8Cu, hle_fn_802460B0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(22) + 60);
                    NV_R(21, R(22) + 424);
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = 0;
                    } else {
                        R(3) = R(22) + R(0);
                    }
                    R(0) = R(3) + 160;
                    gm_set_u32(R(1) + 36, R(0));
                    R(3) = R(25);
                    R(5) = R(27);
                    R(12) = gm_u32(R(25) + 0);
                    R(4) = R(1) + 200;
                    R(12) = gm_u32(R(12) + 56);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8025EDD4u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(0) = gm_u32(R(1) + 36);
                    R(5) = R(3);
                    gm_set_u32(R(1) + 16, R(0));
                    R(3) = R(1) + 20;
                    R(4) = R(1) + 16;
                    gm_set_u32(R(1) + 20, R(21));
                    BL(0x8025EDF0u, hle_fn_802471E0);
                    R(3) = R(1) + 36;
                    R(4) = 0;
                    BL(0x8025EDFCu, hle_fn_8023CAA0);
                }
            }
            if (CMPS(R(26), 0) != 0) {
                R(3) = R(26);
                R(4) = R(27);
                BL(0x8025EE10u, hle_fn_802432E0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(22) + 60);
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = 0;
                    } else {
                        R(3) = R(22) + R(0);
                    }
                    R(0) = R(3) + 32;
                    gm_set_u32(R(1) + 32, R(0));
                    R(3) = R(26);
                    R(5) = R(27);
                    R(12) = gm_u32(R(26) + 0);
                    NV_R(22, R(22) + 1008);
                    R(4) = R(1) + 40;
                    R(12) = gm_u32(R(12) + 56);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8025EE58u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(0) = gm_u32(R(1) + 32);
                    R(5) = R(3);
                    gm_set_u32(R(1) + 8, R(0));
                    R(3) = R(1) + 12;
                    R(4) = R(1) + 8;
                    gm_set_u32(R(1) + 12, R(22));
                    BL(0x8025EE74u, hle_fn_80244360);
                    R(3) = R(1) + 32;
                    R(4) = 0;
                    BL(0x8025EE80u, hle_DCStore__Q34nw4r3g3d14ResMatTevColorFb);
                }
            }
            NV_R(27, R(27) + 1);
        } else {
            R(11) = R(1) + 480;
            return;
        }
    }
}

/* ================================================================== nw4r::g3d::ScnProc */

/* 0x8025F230: virtual calls; a 16-byte frame */
static void g3d_5f230(GM_CTX) {
    I2_FN(0x8025F230u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8025F24Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(3) + 4;
}

/* 0x8025F260: a leaf */
static void g3d_5f260(GM_CTX) {
    R(3) = GM_HA(NW4R_G3D_SCN_PROC_TYPE_NAME);
    R(3) = NW4R_G3D_SCN_PROC_TYPE_NAME;
}

/* 0x8025F390: calls fn_801C8B50 */
static void g3d_5f390(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u16(R(3) + 26, R(5));
        R(5) = R(6);
        R(3) = R(3) + 28;
        fn_801C8B50(ctx, base);
    }
}

/* 0x8025F4F0: calls GXInitLightSpot; a 16-byte frame */
static void g3d_5f4f0(GM_CTX) {
    I2_FN(0x8025F4F0u);
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x8025F50Cu, GXInitLightSpot_801C6470);
    R(0) = gm_u32(R(31) + 0);
    R(0) = R(0) & 0xFFFFFFFDu;
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(31) + 0, R(0));
}

/* 0x8025F570: calls GXInitLightDistAttn; a 16-byte frame */
static void g3d_5f570(GM_CTX) {
    I2_FN(0x8025F570u);
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x8025F58Cu, GXInitLightDistAttn_801C6610);
    R(0) = gm_u32(R(31) + 0);
    R(0) = R(0) & 0xFFFFFFFDu;
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(31) + 0, R(0));
}

/* 0x8025F5F0: calls GXInitLightDir; a 16-byte frame */
static void g3d_5f5f0(GM_CTX) {
    I2_FN(0x8025F5F0u);
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x8025F60Cu, GXInitLightDir_801C6710);
    R(0) = gm_u32(R(31) + 0);
    R(0) = R(0) & 0xFFFFFFFEu;
    R(0) = R(0) | 0xAu;
    gm_set_u32(R(31) + 0, R(0));
}

/* 0x8025F630: calls GXInitLightAttn; a 16-byte frame */
static void g3d_5f630(GM_CTX) {
    I2_FN(0x8025F630u);
    ctx->f[4].u = ctx->f[1].u;
    LFS(0, F_0_5_E7A8);
    LFS(1, F_0_E7A0);
    FS(4, F(4) * F(0));
    LFS(3, F_1_E7A4);
    NV_R(31, R(3));
    ctx->f[2].u = ctx->f[1].u;
    R(3) = R(3) + 4;
    ctx->f[5].u = ctx->f[1].u;
    FS(6, F(3) - F(4));
    BL(0x8025F66Cu, GXInitLightAttn_801C6430);
    R(0) = gm_u32(R(31) + 0);
    R(0) = R(0) & 0xFFFFFFFEu;
    R(0) = R(0) | 0x2u;
    gm_set_u32(R(31) + 0, R(0));
}

/* 0x8025F690: calls fn_801C66F0 */
static void g3d_5f690(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 4;
        R(5) = R(4) + 4;
        R(6) = R(4) + 8;
        fn_801C66F0(ctx, base);
    }
}

/* 0x8025F6B0: calls fn_801C6730 */
static void g3d_5f6b0(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 4;
        R(5) = R(4) + 4;
        R(6) = R(4) + 8;
        fn_801C6730(ctx, base);
    }
}

/* 0x8025FE30: calls fn_8023B460, fn_80249720, fn_8023E700, DCStoreRange, fn_8023E7E0, fn_8023E8C0;
 * virtual calls; a 1440-byte frame */
static void g3d_5fe30(GM_CTX) {
    I2_FN(0x8025FE30u);
    NV_R(19, R(4));
    NV_R(20, R(5));
    NV_R(21, R(6));
    NV_R(22, R(7));
    BL(0x8025FE60u, hle_fn_8023B460);
    LFS(31, F_0_E7D0);
    NV_R(28, R(3));
    NV_R(27, R(1) + 1240);
    NV_R(31, R(1) + 1368);
    NV_R(29, R(1) + 872);
    NV_R(25, 0);
    NV_R(30, 0);
    for (;;) {
        if (CMPU(R(25), R(28)) < 0) {
            GM_LOOP();
            R(3) = R(19);
            R(4) = R(25);
            BL(0x8025FE8Cu, hle_fn_80249720);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(1) + 872;
                gm_set_u32(R(1) + 840, R(30));
                cr_cmp_u(ctx, 0, R(3), R(31));
                gm_set_u32(R(1) + 844, R(30));
                gm_set_u32(R(1) + 848, R(30));
                gm_set_u32(R(1) + 856, R(30));
                gm_set_u32(R(1) + 860, R(30));
                gm_set_u32(R(1) + 864, R(30));
                if (CR_BIT(ctx, 0)) {
                    cr_cmp_u(ctx, 0, R(29), R(31));
                    R(0) = 0;
                    R(4) = 0;
                    if (!CR_BIT(ctx, 1)) {
                        R(4) = 1;
                    }
                    if (CMPS(R(4), 0) != 0) {
                        R(0) = 1;
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = R(27) + 127;
                        R(0) = R(0) - R(3);
                        R(0) = rotl32(R(0), 25) & 0x1FFFFFFu;
                        ctx->ctr = R(0);
                        if (CMPU(R(3), R(27)) < 0) {
                            for (;;) {
                                gm_set_u32(R(3) + 0, R(30));
                                gm_set_u32(R(3) + 4, R(30));
                                gm_set_u32(R(3) + 8, R(30));
                                gm_set_u32(R(3) + 16, R(30));
                                gm_set_u32(R(3) + 20, R(30));
                                gm_set_u32(R(3) + 24, R(30));
                                gm_set_u32(R(3) + 32, R(30));
                                gm_set_u32(R(3) + 36, R(30));
                                gm_set_u32(R(3) + 40, R(30));
                                gm_set_u32(R(3) + 48, R(30));
                                gm_set_u32(R(3) + 52, R(30));
                                gm_set_u32(R(3) + 56, R(30));
                                gm_set_u32(R(3) + 64, R(30));
                                gm_set_u32(R(3) + 68, R(30));
                                gm_set_u32(R(3) + 72, R(30));
                                gm_set_u32(R(3) + 80, R(30));
                                gm_set_u32(R(3) + 84, R(30));
                                gm_set_u32(R(3) + 88, R(30));
                                gm_set_u32(R(3) + 96, R(30));
                                gm_set_u32(R(3) + 100, R(30));
                                gm_set_u32(R(3) + 104, R(30));
                                gm_set_u32(R(3) + 112, R(30));
                                gm_set_u32(R(3) + 116, R(30));
                                gm_set_u32(R(3) + 120, R(30));
                                R(3) = R(3) + 128;
                                ctx->ctr--;
                                if (ctx->ctr != 0) {
                                    GM_LOOP();
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                    R(0) = R(31) + 15;
                    R(0) = R(0) - R(3);
                    R(0) = rotl32(R(0), 28) & 0xFFFFFFFu;
                    ctx->ctr = R(0);
                    if (CMPU(R(3), R(31)) < 0) {
                        for (;;) {
                            gm_set_u32(R(3) + 0, R(30));
                            gm_set_u32(R(3) + 4, R(30));
                            gm_set_u32(R(3) + 8, R(30));
                            R(3) = R(3) + 16;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        }
                    }
                }
                R(12) = gm_u32(R(19) + 0);
                R(3) = R(19);
                R(5) = R(25);
                R(4) = R(1) + 832;
                R(12) = gm_u32(R(12) + 56);
                ctx->ctr = R(12);
                ctx->lr = 0x8025FFA8u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(4) = gm_u32(R(3) + 0);
                NV_R(24, R(3));
                R(0) = R(4) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(4) & 0x2u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(3) + 8);
                        R(7) = 0;
                        gm_set_u32(R(1) + 32, R(0));
                        NV_R(26, gm_u32(R(20) + 0));
                        R(0) = gm_u32(R(26) + 8);
                        if (CMPS(R(0), 0) == 0) {
                            NV_R(23, 0);
                        } else {
                            NV_R(23, R(26) + R(0));
                        }
                        LFS(0, R(3) + 20);
                        cr_fcmp(ctx, 0, F(31), F(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(1) + 32;
                            R(4) = R(1) + 28;
                            R(5) = R(1) + 10;
                            BL(0x80260004u, hle_fn_8023E700);
                            R(0) = gm_u32(R(1) + 28);
                            R(7) = 1;
                            gm_set_u32(R(1) + 568, R(0));
                            LFS(0, R(24) + 20);
                            STFS(R(1) + 572, 0);
                        }
                        R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
                        R(5) = R(1) + 568;
                        R(3) = R(24);
                        R(4) = R(24) + 24;
                        R(5) = R(5) + R(0);
                        R(8) = 0;
                        for (;;) {
                            R(0) = gm_u32(R(24) + 4);
                            if (CMPS(R(8), R(0)) < 0) {
                                GM_LOOP();
                                LFS(0, R(3) + 36);
                                cr_fcmp(ctx, 0, F(31), F(0));
                                if (!CR_BIT(ctx, 2)) {
                                    R(6) = gm_u32(R(4) + 0);
                                    R(0) = gm_u32(R(6) + 8);
                                    if (CMPS(R(0), 0) == 0) {
                                        R(0) = 0;
                                    } else {
                                        R(0) = R(6) + R(0);
                                    }
                                    gm_set_u32(R(5) + 0, R(0));
                                    R(7) = R(7) + 1;
                                    LFS(0, R(3) + 36);
                                    STFS(R(5) + 4, 0);
                                    R(5) = R(5) + 8;
                                }
                                R(3) = R(3) + 16;
                                R(4) = R(4) + 16;
                                R(8) = R(8) + 1;
                            } else {
                                break;
                            }
                        }
                        R(3) = gm_u32(R(1) + 32);
                        R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
                        R(7) = R(1) + 568;
                        R(3) = gm_u16(R(3) + 30);
                        R(7) = R(7) + R(0);
                        R(4) = (int32_t)R(3) * 12;
                        R(6) = R(23) + R(4);
                        for (;;) {
                            if (CMPU(R(23), R(6)) < 0) {
                                GM_LOOP();
                                do {
                                    R(5) = gm_u32(R(1) + 568);
                                    R(8) = R(1) + 576;
                                    R(3) = R(7) + 7;
                                    LFS(2, R(1) + 572);
                                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                                    R(3) = R(3) - R(8);
                                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                                    R(0) = R(5) + 12;
                                    cr_cmp_u(ctx, 0, R(8), R(7));
                                    { double a_ = frsp(F(0) * F(2)), b_ = frsp(ctx->ps1[0] * ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                                    { double a_ = frsp(F(1) * F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                                    gm_set_u32(R(1) + 568, R(0));
                                    R(3) = rotl32(R(3), 29) & 0x1FFFFFFFu;
                                    if (CR_BIT(ctx, 0)) {
                                        R(0) = rotl32(R(3), 30) & 0x3FFFFFFFu;
                                        CR0(ctx, R(0));
                                        ctx->ctr = R(0);
                                        if (!CR_BIT(ctx, 2)) {
                                            for (;;) {
                                                R(5) = gm_u32(R(8) + 0);
                                                LFS(2, R(8) + 4);
                                                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                                R(0) = R(5) + 12;
                                                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                                { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                                gm_set_u32(R(8) + 0, R(0));
                                                { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                                R(5) = gm_u32(R(8) + 8);
                                                LFS(2, R(8) + 12);
                                                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                                R(0) = R(5) + 12;
                                                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                                { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                                gm_set_u32(R(8) + 8, R(0));
                                                { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                                R(5) = gm_u32(R(8) + 16);
                                                LFS(2, R(8) + 20);
                                                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                                R(0) = R(5) + 12;
                                                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                                { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                                gm_set_u32(R(8) + 16, R(0));
                                                { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                                R(5) = gm_u32(R(8) + 24);
                                                LFS(2, R(8) + 28);
                                                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                                R(0) = R(5) + 12;
                                                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                                { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                                gm_set_u32(R(8) + 24, R(0));
                                                { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                                R(8) = R(8) + 32;
                                                ctx->ctr--;
                                                if (ctx->ctr != 0) {
                                                    GM_LOOP();
                                                } else {
                                                    break;
                                                }
                                            }
                                            R(3) = R(3) & 0x3u;
                                            CR0(ctx, R(3));
                                            if (CR_BIT(ctx, 2)) {
                                                break;
                                            }
                                        }
                                        ctx->ctr = R(3);
                                        for (;;) {
                                            R(5) = gm_u32(R(8) + 0);
                                            LFS(2, R(8) + 4);
                                            { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                            R(0) = R(5) + 12;
                                            { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                            { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                            gm_set_u32(R(8) + 0, R(0));
                                            { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                            R(8) = R(8) + 8;
                                            ctx->ctr--;
                                            if (ctx->ctr != 0) {
                                                GM_LOOP();
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                } while (0);
                                { uint32_t ea_ = (R(23) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                                { uint32_t ea_ = (R(23) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                                NV_R(23, R(23) + 12);
                            } else {
                                break;
                            }
                        }
                        R(0) = gm_u32(R(26) + 8);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = 0;
                        } else {
                            R(3) = R(26) + R(0);
                        }
                        BL(0x802601DCu, hle_DCStoreRange);
                    }
                    R(0) = gm_u32(R(24) + 0);
                    R(0) = R(0) & 0x4u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(21), 0) != 0) {
                            R(3) = gm_u32(R(24) + 12);
                            R(6) = 0;
                            gm_set_u32(R(1) + 24, R(3));
                            R(0) = gm_u32(R(3) + 16);
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            NV_R(26, gm_u32(R(21) + R(0)));
                            R(0) = gm_u32(R(26) + 8);
                            if (CMPS(R(0), 0) == 0) {
                                NV_R(23, 0);
                            } else {
                                NV_R(23, R(26) + R(0));
                            }
                            LFS(0, R(24) + 20);
                            cr_fcmp(ctx, 0, F(31), F(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = R(1) + 24;
                                R(4) = R(1) + 20;
                                R(5) = R(1) + 9;
                                BL(0x8026023Cu, hle_fn_8023E7E0);
                                R(0) = gm_u32(R(1) + 20);
                                R(6) = 1;
                                gm_set_u32(R(1) + 304, R(0));
                                LFS(0, R(24) + 20);
                                STFS(R(1) + 308, 0);
                            }
                            R(0) = rotl32(R(6), 3) & 0xFFFFFFF8u;
                            R(4) = R(1) + 304;
                            R(3) = R(24);
                            R(7) = 0;
                            R(4) = R(4) + R(0);
                            for (;;) {
                                R(0) = gm_u32(R(24) + 4);
                                if (CMPS(R(7), R(0)) < 0) {
                                    GM_LOOP();
                                    LFS(0, R(3) + 36);
                                    cr_fcmp(ctx, 0, F(31), F(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(5) = gm_u32(R(3) + 28);
                                        R(0) = gm_u32(R(5) + 8);
                                        if (CMPS(R(0), 0) == 0) {
                                            R(0) = 0;
                                        } else {
                                            R(0) = R(5) + R(0);
                                        }
                                        gm_set_u32(R(4) + 0, R(0));
                                        R(6) = R(6) + 1;
                                        LFS(0, R(3) + 36);
                                        STFS(R(4) + 4, 0);
                                        R(4) = R(4) + 8;
                                    }
                                    R(3) = R(3) + 16;
                                    R(7) = R(7) + 1;
                                } else {
                                    break;
                                }
                            }
                            R(3) = gm_u32(R(1) + 24);
                            R(0) = rotl32(R(6), 3) & 0xFFFFFFF8u;
                            R(7) = R(1) + 304;
                            R(3) = gm_u16(R(3) + 30);
                            R(7) = R(7) + R(0);
                            R(4) = (int32_t)R(3) * 12;
                            R(6) = R(23) + R(4);
                            for (;;) {
                                if (CMPU(R(23), R(6)) < 0) {
                                    GM_LOOP();
                                    do {
                                        R(5) = gm_u32(R(1) + 304);
                                        R(8) = R(1) + 312;
                                        R(3) = R(7) + 7;
                                        LFS(2, R(1) + 308);
                                        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                                        R(3) = R(3) - R(8);
                                        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                                        R(0) = R(5) + 12;
                                        cr_cmp_u(ctx, 0, R(8), R(7));
                                        { double a_ = frsp(F(0) * F(2)), b_ = frsp(ctx->ps1[0] * ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                                        { double a_ = frsp(F(1) * F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                                        gm_set_u32(R(1) + 304, R(0));
                                        R(3) = rotl32(R(3), 29) & 0x1FFFFFFFu;
                                        if (CR_BIT(ctx, 0)) {
                                            R(0) = rotl32(R(3), 30) & 0x3FFFFFFFu;
                                            CR0(ctx, R(0));
                                            ctx->ctr = R(0);
                                            if (!CR_BIT(ctx, 2)) {
                                                for (;;) {
                                                    R(5) = gm_u32(R(8) + 0);
                                                    LFS(2, R(8) + 4);
                                                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                                    R(0) = R(5) + 12;
                                                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                                    { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                                    gm_set_u32(R(8) + 0, R(0));
                                                    { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                                    R(5) = gm_u32(R(8) + 8);
                                                    LFS(2, R(8) + 12);
                                                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                                    R(0) = R(5) + 12;
                                                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                                    { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                                    gm_set_u32(R(8) + 8, R(0));
                                                    { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                                    R(5) = gm_u32(R(8) + 16);
                                                    LFS(2, R(8) + 20);
                                                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                                    R(0) = R(5) + 12;
                                                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                                    { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                                    gm_set_u32(R(8) + 16, R(0));
                                                    { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                                    R(5) = gm_u32(R(8) + 24);
                                                    LFS(2, R(8) + 28);
                                                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                                    R(0) = R(5) + 12;
                                                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                                    { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                                    gm_set_u32(R(8) + 24, R(0));
                                                    { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                                    R(8) = R(8) + 32;
                                                    ctx->ctr--;
                                                    if (ctx->ctr != 0) {
                                                        GM_LOOP();
                                                    } else {
                                                        break;
                                                    }
                                                }
                                                R(3) = R(3) & 0x3u;
                                                CR0(ctx, R(3));
                                                if (CR_BIT(ctx, 2)) {
                                                    break;
                                                }
                                            }
                                            ctx->ctr = R(3);
                                            for (;;) {
                                                R(5) = gm_u32(R(8) + 0);
                                                LFS(2, R(8) + 4);
                                                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                                                R(0) = R(5) + 12;
                                                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                                                { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                                gm_set_u32(R(8) + 0, R(0));
                                                { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                                R(8) = R(8) + 8;
                                                ctx->ctr--;
                                                if (ctx->ctr != 0) {
                                                    GM_LOOP();
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                    } while (0);
                                    { uint32_t ea_ = (R(23) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                                    { uint32_t ea_ = (R(23) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                                    NV_R(23, R(23) + 12);
                                } else {
                                    break;
                                }
                            }
                            R(0) = gm_u32(R(26) + 8);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = 0;
                            } else {
                                R(3) = R(26) + R(0);
                            }
                            BL(0x80260408u, hle_DCStoreRange);
                        }
                    }
                    R(0) = gm_u32(R(24) + 0);
                    R(0) = R(0) & 0x8u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(22), 0) != 0) {
                            R(3) = gm_u32(R(24) + 16);
                            R(6) = 0;
                            gm_set_u32(R(1) + 16, R(3));
                            R(0) = gm_u32(R(3) + 16);
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            NV_R(26, gm_u32(R(22) + R(0)));
                            R(0) = gm_u32(R(26) + 8);
                            if (CMPS(R(0), 0) == 0) {
                                NV_R(23, 0);
                            } else {
                                NV_R(23, R(26) + R(0));
                            }
                            LFS(0, R(24) + 20);
                            cr_fcmp(ctx, 0, F(31), F(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = R(1) + 16;
                                R(4) = R(1) + 12;
                                R(5) = R(1) + 8;
                                BL(0x80260468u, hle_fn_8023E8C0);
                                R(0) = gm_u32(R(1) + 12);
                                R(6) = 1;
                                gm_set_u32(R(1) + 40, R(0));
                                LFS(0, R(24) + 20);
                                STFS(R(1) + 44, 0);
                            }
                            R(0) = rotl32(R(6), 3) & 0xFFFFFFF8u;
                            R(4) = R(1) + 40;
                            R(3) = R(24);
                            R(7) = 0;
                            R(4) = R(4) + R(0);
                            for (;;) {
                                R(0) = gm_u32(R(24) + 4);
                                if (CMPS(R(7), R(0)) < 0) {
                                    GM_LOOP();
                                    LFS(0, R(3) + 36);
                                    cr_fcmp(ctx, 0, F(31), F(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(5) = gm_u32(R(3) + 32);
                                        R(0) = gm_u32(R(5) + 8);
                                        if (CMPS(R(0), 0) == 0) {
                                            R(0) = 0;
                                        } else {
                                            R(0) = R(5) + R(0);
                                        }
                                        gm_set_u32(R(4) + 0, R(0));
                                        R(6) = R(6) + 1;
                                        LFS(0, R(3) + 36);
                                        STFS(R(4) + 4, 0);
                                        R(4) = R(4) + 8;
                                    }
                                    R(3) = R(3) + 16;
                                    R(7) = R(7) + 1;
                                } else {
                                    break;
                                }
                            }
                            R(3) = gm_u32(R(1) + 16);
                            R(0) = rotl32(R(6), 3) & 0xFFFFFFF8u;
                            R(6) = R(1) + 40;
                            R(3) = gm_u16(R(3) + 30);
                            R(6) = R(6) + R(0);
                            R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(5) = R(23) + R(4);
                            for (;;) {
                                if (CMPU(R(23), R(5)) < 0) {
                                    GM_LOOP();
                                    R(3) = gm_u32(R(1) + 40);
                                    LFS(2, R(1) + 44);
                                    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 0, 2); }
                                    { uint32_t ea_ = (R(3) + 2); psq_l(ctx, base, 1, ea_, 0, 2); }
                                    R(7) = R(1) + 48;
                                    R(0) = R(6) + 7;
                                    R(3) = R(3) + 4;
                                    R(0) = R(0) - R(7);
                                    gm_set_u32(R(1) + 40, R(3));
                                    R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                                    { double a_ = frsp(F(0) * F(2)), b_ = frsp(ctx->ps1[0] * ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                                    { double a_ = frsp(F(1) * F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                                    ctx->ctr = R(0);
                                    if (CMPU(R(7), R(6)) < 0) {
                                        for (;;) {
                                            R(3) = gm_u32(R(7) + 0);
                                            LFS(2, R(7) + 4);
                                            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 2); }
                                            { uint32_t ea_ = (R(3) + 2); psq_l(ctx, base, 4, ea_, 0, 2); }
                                            R(0) = R(3) + 4;
                                            { double a_ = frsp(F(3) * F(2) + F(0)), b_ = frsp(ctx->ps1[3] * ctx->ps1[2] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                                            gm_set_u32(R(7) + 0, R(0));
                                            { double a_ = frsp(F(4) * F(2) + F(1)), b_ = frsp(ctx->ps1[4] * ctx->ps1[2] + ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                                            R(7) = R(7) + 8;
                                            ctx->ctr--;
                                            if (ctx->ctr != 0) {
                                                GM_LOOP();
                                            } else {
                                                break;
                                            }
                                        }
                                    }
                                    { uint32_t ea_ = (R(23) + 0); psq_st(ctx, base, 0, ea_, 0, 2); }
                                    { uint32_t ea_ = (R(23) + 2); psq_st(ctx, base, 1, ea_, 0, 2); }
                                    NV_R(23, R(23) + 4);
                                } else {
                                    break;
                                }
                            }
                            R(0) = gm_u32(R(26) + 8);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = 0;
                            } else {
                                R(3) = R(26) + R(0);
                            }
                            BL(0x8026059Cu, hle_DCStoreRange);
                        }
                    }
                }
            }
            NV_R(20, R(20) + 4);
            NV_R(25, R(25) + 1);
        } else {
            break;
        }
    }
    R(11) = R(1) + 1424;
    BL(0x802605BCu, __restore_gpr_entry_802DCDA0);
}

/* 0x80260800: calls nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame */
static void g3d_60800(GM_CTX) {
    I2_FN(0x80260800u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8026082Cu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8026083Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x802608D0: calls __destroy_arr, nw4r::ut::detail::LinkListImpl::__dt, __dl__FPv; a 16-byte frame
 * */
static void g3d_608d0(GM_CTX) {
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
            BL(0x8026092Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void g3d_selftest(GM_CTX);
GM_HLE_INT (fn_802399B0, A(0), 5) { g3d_399b0(GM_PASS); }
GM_HLE_INT (fn_80239EA0, A(0), 4) { g3d_39ea0(GM_PASS); }
GM_HLE_INT (fn_8023B700, A(0), 4) { g3d_3b700(GM_PASS); }
GM_HLE_INT (fn_8023B900, A(0), 4) { g3d_3b900(GM_PASS); }
GM_HLE_INT (fn_8023C220, A(0), 4) { g3d_3c220(GM_PASS); }
GM_HLE_INT (fn_8023C830, A(0), 4) { g3d_3c830(GM_PASS); }
GM_HLE_INT (fn_8023CA40, A(0), 4) { g3d_3ca40(GM_PASS); }
GM_HLE_INT (fn_8023CA60, A(0), 4) { g3d_3ca60(GM_PASS); }
GM_HLE_INT (fn_8023CB60, A(0), 4) { g3d_3cb60(GM_PASS); }
GM_HLE_INT (fn_8023CC20, A(0), 4) { g3d_3cc20(GM_PASS); }
GM_HLE_INT (fn_8023CD90, A(0), 4) { g3d_3cd90(GM_PASS); }
GM_HLE_INT (fn_8023CDC0, A(0), 4) { g3d_3cdc0(GM_PASS); }
GM_HLE_INT (fn_8023D170, A(0), 4) { g3d_3d170(GM_PASS); }
GM_HLE_INT (fn_8023D240, A(0), 4) { g3d_3d240(GM_PASS); }
GM_HLE_INT (fn_8023D5F0, A(0), 4) { g3d_3d5f0(GM_PASS); }
GM_HLE_INT (fn_8023D8B0, A(0), 4) { g3d_3d8b0(GM_PASS); }
GM_HLE_INT (fn_8023DAA0, A(0), 4) { g3d_3daa0(GM_PASS); }
GM_HLE_INT (fn_8023DC10, A(0), 4) { g3d_3dc10(GM_PASS); }
GM_HLE_INT (fn_8023DC70, A(0), 4) { g3d_3dc70(GM_PASS); }
GM_HLE_INT (fn_8023DCB0, A(0), 4) { g3d_3dcb0(GM_PASS); }
GM_HLE_INT (fn_8023E6C0, A(0), 4) { g3d_3e6c0(GM_PASS); }
GM_HLE_INT (fn_8023E7A0, A(0), 4) { g3d_3e7a0(GM_PASS); }
GM_HLE_INT (fn_8023E880, A(0), 4) { g3d_3e880(GM_PASS); }
GM_HLE_INT (fn_8023E9A0, A(0), 4) { g3d_3e9a0(GM_PASS); }
GM_HLE_INT (fn_8023EAA0, A(0), 4) { g3d_3eaa0(GM_PASS); }
GM_HLE_INT (fn_8023EAC0, A(0), 4) { g3d_3eac0(GM_PASS); }
GM_HLE_INT (fn_8023EAE0, A(0), 4) { g3d_3eae0(GM_PASS); }
GM_HLE_INT (fn_8023EB00, A(0), 4) { g3d_3eb00(GM_PASS); }
GM_HLE_INT (fn_8023EBF0, A(0), 4) { g3d_3ebf0(GM_PASS); }
GM_HLE_INT (fn_8023ECF0, A(0), 4) { g3d_3ecf0(GM_PASS); }
GM_HLE_INT (fn_802418F0, A(0), 4) { g3d_418f0(GM_PASS); }
GM_HLE_INT (fn_802419A0, A(0), 4) { g3d_419a0(GM_PASS); }
GM_HLE_INT (fn_80241A00, A(0), 16) { g3d_41a00(GM_PASS); }
GM_HLE_INT (fn_80242A40, A(0), 4) { g3d_42a40(GM_PASS); }
GM_HLE_INT (fn_80242B90, A(0), 4) { g3d_42b90(GM_PASS); }
GM_HLE_INT (fn_80242BA0, A(0), 4) { g3d_42ba0(GM_PASS); }
GM_HLE_INT (fn_80242BF0, A(0), 4) { g3d_42bf0(GM_PASS); }
GM_HLE_INT (fn_80242E20, A(0), 28) { g3d_42e20(GM_PASS); }
GM_HLE_INT (fn_80243000, A(0), 4) { g3d_43000(GM_PASS); }
GM_HLE_INT (fn_802431C0, A(0), 4) { g3d_431c0(GM_PASS); }
GM_HLE_INT (fn_80243210, A(0), 4) { g3d_43210(GM_PASS); }
GM_HLE_INT (fn_80243240, A(0), 4) { g3d_43240(GM_PASS); }
GM_HLE_INT (fn_802432A0, A(0), 4) { g3d_432a0(GM_PASS); }
GM_HLE_INT (fn_802432D0, A(0), 4) { g3d_432d0(GM_PASS); }
GM_HLE_INT (fn_80243340, A(0), 4) { g3d_43340(GM_PASS); }
GM_HLE_INT (fn_80243350, A(0), 4) { g3d_43350(GM_PASS); }
GM_HLE_INT (fn_80243360, A(0), 4) { g3d_43360(GM_PASS); }
GM_HLE_INT (fn_80243370, A(0), 4) { g3d_43370(GM_PASS); }
GM_HLE_INT (fn_802433B0, A(0), 4) { g3d_433b0(GM_PASS); }
GM_HLE_INT (fn_80243690, A(0), 4) { g3d_43690(GM_PASS); }
GM_HLE_INT (fn_80243710, A(0), 4) { g3d_43710(GM_PASS); }
GM_HLE_INT (fn_802437A0, A(0), 4) { g3d_437a0(GM_PASS); }
GM_HLE_INT (fn_80243800, A(0), 4) { g3d_43800(GM_PASS); }
GM_HLE_INT (fn_80243890, A(0), 4) { g3d_43890(GM_PASS); }
GM_HLE_INT (fn_802438F0, A(0), 4) { g3d_438f0(GM_PASS); }
GM_HLE_INT (fn_802439F0, A(0), 4) { g3d_439f0(GM_PASS); }
GM_HLE_INT (fn_802440B0, A(0), 28) { g3d_440b0(GM_PASS); }
GM_HLE_INT (fn_802447B0, A(0), 4) { g3d_447b0(GM_PASS); }
GM_HLE_INT (fn_80244800, A(0), 4) { g3d_44800(GM_PASS); }
GM_HLE_INT (fn_80244830, A(0), 4) { g3d_44830(GM_PASS); }
GM_HLE_INT (fn_80244910, A(0), 4) { g3d_44910(GM_PASS); }
GM_HLE_INT (fn_80244980, A(0), 4) { g3d_44980(GM_PASS); }
GM_HLE_INT (fn_802449B0, A(0), 4) { g3d_449b0(GM_PASS); }
GM_HLE_INT (fn_80244A30, A(0), 4) { g3d_44a30(GM_PASS); }
GM_HLE_INT (fn_80244A60, A(0), 4) { g3d_44a60(GM_PASS); }
GM_HLE_INT (fn_80244A70, A(0), 4) { g3d_44a70(GM_PASS); }
GM_HLE_INT (fn_80244AA0, A(0), 4) { g3d_44aa0(GM_PASS); }
GM_HLE_INT (fn_80244B10, A(0), 4) { g3d_44b10(GM_PASS); }
GM_HLE_INT (fn_80244B20, A(0), 4) { g3d_44b20(GM_PASS); }
GM_HLE_INT (fn_80244B30, A(0), 4) { g3d_44b30(GM_PASS); }
GM_HLE_INT (fn_80244B40, A(0), 4) { g3d_44b40(GM_PASS); }
GM_HLE_INT (fn_80244B80, A(0), 4) { g3d_44b80(GM_PASS); }
GM_HLE_INT (fn_80244E60, A(0), 4) { g3d_44e60(GM_PASS); }
GM_HLE_INT (fn_80244EE0, A(0), 4) { g3d_44ee0(GM_PASS); }
GM_HLE_INT (fn_80244F70, A(0), 4) { g3d_44f70(GM_PASS); }
GM_HLE_INT (fn_80244FD0, A(0), 4) { g3d_44fd0(GM_PASS); }
GM_HLE_INT (fn_80245060, A(0), 4) { g3d_45060(GM_PASS); }
GM_HLE_INT (fn_802450C0, A(0), 4) { g3d_450c0(GM_PASS); }
GM_HLE_INT (fn_802451C0, A(0), 4) { g3d_451c0(GM_PASS); }
GM_HLE_INT (fn_80245890, A(0), 28) { g3d_45890(GM_PASS); }
GM_HLE_INT (fn_80245DB0, A(0), 4) { g3d_45db0(GM_PASS); }
GM_HLE_INT (fn_80245E00, A(0), 4) { g3d_45e00(GM_PASS); }
GM_HLE_INT (fn_80245E30, A(0), 4) { g3d_45e30(GM_PASS); }
GM_HLE_INT (fn_80245F10, A(0), 4) { g3d_45f10(GM_PASS); }
GM_HLE_INT (fn_80245F80, A(0), 4) { g3d_45f80(GM_PASS); }
GM_HLE_INT (fn_80245FB0, A(0), 4) { g3d_45fb0(GM_PASS); }
GM_HLE_INT (fn_80246030, A(0), 4) { g3d_46030(GM_PASS); }
GM_HLE_INT (fn_80246060, A(0), 4) { g3d_46060(GM_PASS); }
GM_HLE_INT (fn_80246070, A(0), 4) { g3d_46070(GM_PASS); }
GM_HLE_INT (fn_802460A0, A(0), 4) { g3d_460a0(GM_PASS); }
GM_HLE_INT (fn_80246110, A(0), 4) { g3d_46110(GM_PASS); }
GM_HLE_INT (fn_80246120, A(0), 4) { g3d_46120(GM_PASS); }
GM_HLE_INT (fn_80246130, A(0), 4) { g3d_46130(GM_PASS); }
GM_HLE_INT (fn_80246140, A(0), 4) { g3d_46140(GM_PASS); }
GM_HLE_INT (fn_80246180, A(0), 4) { g3d_46180(GM_PASS); }
GM_HLE_INT (fn_80246460, A(0), 4) { g3d_46460(GM_PASS); }
GM_HLE_INT (fn_802464E0, A(0), 4) { g3d_464e0(GM_PASS); }
GM_HLE_INT (fn_80246570, A(0), 4) { g3d_46570(GM_PASS); }
GM_HLE_INT (fn_802465D0, A(0), 4) { g3d_465d0(GM_PASS); }
GM_HLE_INT (fn_80246660, A(0), 4) { g3d_46660(GM_PASS); }
GM_HLE_INT (fn_802466C0, A(0), 4) { g3d_466c0(GM_PASS); }
GM_HLE_INT (fn_802467C0, A(0), 4) { g3d_467c0(GM_PASS); }
GM_HLE_INT (fn_80246E90, A(0), 28) { g3d_46e90(GM_PASS); }
GM_HLE_INT (fn_80247400, A(0), 4) { g3d_47400(GM_PASS); }
GM_HLE_INT (fn_80247450, A(0), 4) { g3d_47450(GM_PASS); }
GM_HLE_INT (fn_80247480, A(0), 4) { g3d_47480(GM_PASS); }
GM_HLE_INT (fn_80247560, A(0), 4) { g3d_47560(GM_PASS); }
GM_HLE_INT (fn_802475D0, A(0), 4) { g3d_475d0(GM_PASS); }
GM_HLE_INT (fn_80247600, A(0), 4) { g3d_47600(GM_PASS); }
GM_HLE_INT (fn_80247680, A(0), 4) { g3d_47680(GM_PASS); }
GM_HLE_INT (fn_802476B0, A(0), 4) { g3d_476b0(GM_PASS); }
GM_HLE_INT (fn_802476C0, A(0), 4) { g3d_476c0(GM_PASS); }
GM_HLE_INT (fn_802476F0, A(0), 4) { g3d_476f0(GM_PASS); }
GM_HLE_INT (fn_80247740, A(0), 4) { g3d_47740(GM_PASS); }
GM_HLE_INT (fn_80247750, A(0), 4) { g3d_47750(GM_PASS); }
GM_HLE_INT (fn_80247760, A(0), 4) { g3d_47760(GM_PASS); }
GM_HLE_INT (fn_80247770, A(0), 4) { g3d_47770(GM_PASS); }
GM_HLE_INT (fn_80247780, A(0), 4) { g3d_47780(GM_PASS); }
GM_HLE_INT (fn_80247790, A(0), 4) { g3d_47790(GM_PASS); }
GM_HLE_INT (fn_802477D0, A(0), 4) { g3d_477d0(GM_PASS); }
GM_HLE_INT (fn_80247AB0, A(0), 4) { g3d_47ab0(GM_PASS); }
GM_HLE_INT (fn_80247B30, A(0), 4) { g3d_47b30(GM_PASS); }
GM_HLE_INT (fn_80247BC0, A(0), 4) { g3d_47bc0(GM_PASS); }
GM_HLE_INT (fn_80247C20, A(0), 4) { g3d_47c20(GM_PASS); }
GM_HLE_INT (fn_80247CB0, A(0), 4) { g3d_47cb0(GM_PASS); }
GM_HLE_INT (fn_80247D10, A(0), 4) { g3d_47d10(GM_PASS); }
GM_HLE_INT (fn_80247E10, A(0), 4) { g3d_47e10(GM_PASS); }
GM_HLE_INT (fn_80247F20, A(0), 4) { g3d_47f20(GM_PASS); }
GM_HLE_INT (fn_80247FE0, A(0), 4) { g3d_47fe0(GM_PASS); }
GM_HLE_INT (fn_80248D20, A(0), 28) { g3d_48d20(GM_PASS); }
GM_HLE_INT (fn_80249110, A(0), 4) { g3d_49110(GM_PASS); }
GM_HLE_INT (fn_80249420, A(0), 4) { g3d_49420(GM_PASS); }
GM_HLE_INT (fn_80249470, A(0), 4) { g3d_49470(GM_PASS); }
GM_HLE_INT (fn_802494A0, A(0), 4) { g3d_494a0(GM_PASS); }
GM_HLE_INT (fn_80249580, A(0), 4) { g3d_49580(GM_PASS); }
GM_HLE_INT (fn_802495F0, A(0), 4) { g3d_495f0(GM_PASS); }
GM_HLE_INT (fn_80249620, A(0), 4) { g3d_49620(GM_PASS); }
GM_HLE_INT (fn_802496A0, A(0), 4) { g3d_496a0(GM_PASS); }
GM_HLE_INT (fn_802496D0, A(0), 4) { g3d_496d0(GM_PASS); }
GM_HLE_INT (fn_802496E0, A(0), 4) { g3d_496e0(GM_PASS); }
GM_HLE_INT (fn_80249710, A(0), 4) { g3d_49710(GM_PASS); }
GM_HLE_INT (fn_80249720, A(0), 4) { g3d_49720(GM_PASS); }
GM_HLE_INT (fn_80249740, A(0), 4) { g3d_49740(GM_PASS); }
GM_HLE_INT (fn_80249BA0, A(0), 4) { g3d_49ba0(GM_PASS); }
GM_HLE_INT (fn_80249BD0, A(0), 4) { g3d_49bd0(GM_PASS); }
GM_HLE_INT (fn_80249D30, A(0), 4) { g3d_49d30(GM_PASS); }
GM_HLE_INT (fn_80249DD0, A(0), 4) { g3d_49dd0(GM_PASS); }
GM_HLE_INT (fn_8024A3A0, A(0), 4) { g3d_4a3a0(GM_PASS); }
GM_HLE_INT (fn_8024ABD0, A(0), 48) { g3d_4abd0(GM_PASS); }
GM_HLE_INT (fn_8024B010, A(0), 4) { g3d_4b010(GM_PASS); }
GM_HLE_INT (fn_8024B020, A(0), 4) { g3d_4b020(GM_PASS); }
GM_HLE_INT (fn_8024B090, A(0), 4) { g3d_4b090(GM_PASS); }
GM_HLE_INT (fn_8024C0E0, A(0), 4, 0x8042ACB0u, 4) { g3d_4c0e0(GM_PASS); }
GM_HLE_INT (fn_8024D140, A(0), 4, 0x8042ACC0u, 4) { g3d_4d140(GM_PASS); }
GM_HLE_INT (fn_8024D1D0, A(0), 4) { g3d_4d1d0(GM_PASS); }
GM_HLE_INT (fn_8024D210, A(0), 4) { g3d_4d210(GM_PASS); }
GM_HLE_INT (fn_8024D390, A(0), 4) { g3d_4d390(GM_PASS); }
GM_HLE_INT (fn_8024D4D0, A(0), 4) { g3d_4d4d0(GM_PASS); }
GM_HLE_INT (fn_8024D750, A(0), 4) { g3d_4d750(GM_PASS); }
GM_HLE_INT (fn_8024D8B0, A(0), 7) { g3d_4d8b0(GM_PASS); }
GM_HLE_INT (fn_8024D900, A(0), 4) { g3d_4d900(GM_PASS); }
GM_HLE_INT (fn_8024EA30, A(0), 12) { g3d_4ea30(GM_PASS); }
GM_HLE_INT (fn_8024EAF0, A(0), 12) { g3d_4eaf0(GM_PASS); }
GM_HLE_INT (fn_8024EE30, A(0), 44) { g3d_4ee30(GM_PASS); }
GM_HLE_INT (fn_8024F1A0, A(0), 44) { g3d_4f1a0(GM_PASS); }
GM_HLE_INT (fn_8024F4B0, A(0), 44) { g3d_4f4b0(GM_PASS); }
GM_HLE_INT (fn_8024F8C0, A(0), 44) { g3d_4f8c0(GM_PASS); }
GM_HLE_INT (fn_8024FBC0, A(0), 44) { g3d_4fbc0(GM_PASS); }
GM_HLE_INT (fn_8024FEF0, A(0), 4) { g3d_4fef0(GM_PASS); }
GM_HLE_INT (fn_80250710, A(0), 4) { g3d_selftest(GM_PASS); g3d_50710(GM_PASS); }
GM_HLE_INT (fn_80250D40, A(0), 4) { g3d_50d40(GM_PASS); }
GM_HLE_INT (fn_80252020, A(0), 4) { g3d_52020(GM_PASS); }
GM_HLE_INT (fn_80252330, A(0), 4) { g3d_52330(GM_PASS); }
GM_HLE_INT (fn_80252940, A(0), 4) { g3d_52940(GM_PASS); }
GM_HLE_INT (fn_80252FB0, A(0), 4, 0x80429A24u, 4) { g3d_52fb0(GM_PASS); }
GM_HLE_INT (fn_80253570, A(0), 4) { g3d_53570(GM_PASS); }
GM_HLE_INT (SetViewportJitter__Q34nw4r3g3d6CameraFUi, A(0), 4) { g3d_nw4r_g3d_Camera_SetViewportJitter(GM_PASS); }
GM_HLE_INT (fn_80254910, A(0), 48) { g3d_54910(GM_PASS); }
GM_HLE_INT (fn_80255020, A(0), 32) { g3d_55020(GM_PASS); }
GM_HLE_INT (fn_80255150, A(0), 32) { g3d_55150(GM_PASS); }
GM_HLE_INT (fn_80255180, A(0), 32) { g3d_55180(GM_PASS); }
GM_HLE_INT (fn_80255320, A(0), 32) { g3d_55320(GM_PASS); }
GM_HLE_INT (fn_80255470, A(0), 32) { g3d_55470(GM_PASS); }
GM_HLE_INT (fn_80255500, A(0), 32) { g3d_55500(GM_PASS); }
GM_HLE_INT (fn_802558F0, A(0), 32) { g3d_558f0(GM_PASS); }
GM_HLE_INT (fn_80255930, A(0), 32) { g3d_55930(GM_PASS); }
GM_HLE_INT (fn_802559C0, A(0), 32) { g3d_559c0(GM_PASS); }
GM_HLE_INT (fn_80255A00, A(0), 32) { g3d_55a00(GM_PASS); }
GM_HLE_INT (fn_80255AA0, A(0), 32) { g3d_55aa0(GM_PASS); }
GM_HLE_INT (fn_80255B70, A(0), 32) { g3d_55b70(GM_PASS); }
GM_HLE_INT (fn_80255BC0, A(0), 32) { g3d_55bc0(GM_PASS); }
GM_HLE_INT (fn_80255C90, A(0), 32) { g3d_55c90(GM_PASS); }
GM_HLE_INT (fn_80255D10, A(0), 32) { g3d_55d10(GM_PASS); }
GM_HLE_INT (fn_80255E20, A(0), 32) { g3d_55e20(GM_PASS); }
GM_HLE_INT (fn_80255E50, A(0), 32) { g3d_55e50(GM_PASS); }
GM_HLE_INT (fn_80255F90, A(0), 32) { g3d_55f90(GM_PASS); }
GM_HLE_INT (fn_802560C0, A(0), 32) { g3d_560c0(GM_PASS); }
GM_HLE_INT (fn_80256150, A(0), 32) { g3d_56150(GM_PASS); }
GM_HLE_INT (fn_802562B0, A(0), 48) { g3d_562b0(GM_PASS); }
GM_HLE_INT (fn_80256350, A(0), 4) { g3d_56350(GM_PASS); }
GM_HLE_INT (fn_80256510, A(0), 32) { g3d_56510(GM_PASS); }
GM_HLE_INT (fn_80256560, A(0), 32) { g3d_56560(GM_PASS); }
GM_HLE_INT (fn_80256610, A(0), 32) { g3d_56610(GM_PASS); }
GM_HLE_INT (fn_80256650, A(0), 32) { g3d_56650(GM_PASS); }
GM_HLE_INT (fn_80256710, A(0), 32) { g3d_56710(GM_PASS); }
GM_HLE_INT (fn_802567E0, A(0), 32) { g3d_567e0(GM_PASS); }
GM_HLE_INT (fn_80256840, A(0), 32) { g3d_56840(GM_PASS); }
GM_HLE_INT (fn_80256910, A(0), 32) { g3d_56910(GM_PASS); }
GM_HLE_INT (fn_80256990, A(0), 32) { g3d_56990(GM_PASS); }
GM_HLE_INT (fn_80256AC0, A(0), 32) { g3d_56ac0(GM_PASS); }
GM_HLE_INT (fn_80256AF0, A(0), 32) { g3d_56af0(GM_PASS); }
GM_HLE_INT (fn_80256C40, A(0), 32) { g3d_56c40(GM_PASS); }
GM_HLE_INT (fn_80256D80, A(0), 32) { g3d_56d80(GM_PASS); }
GM_HLE_INT (fn_80256E20, A(0), 32) { g3d_56e20(GM_PASS); }
GM_HLE_INT (fn_80256F90, A(0), 48) { g3d_56f90(GM_PASS); }
GM_HLE_INT (fn_80257620, A(0), 4) { g3d_57620(GM_PASS); }
GM_HLE_INT (fn_80257630, A(0), 4) { g3d_57630(GM_PASS); }
GM_HLE_INT (fn_80257740, A(0), 4) { g3d_57740(GM_PASS); }
GM_HLE_INT (fn_802577C0, A(0), 4) { g3d_577c0(GM_PASS); }
GM_HLE_INT (fn_802577D0, A(0), 4) { g3d_577d0(GM_PASS); }
GM_HLE_INT (fn_80257830, A(0), 4) { g3d_57830(GM_PASS); }
GM_HLE_INT (fn_80257D20, A(0), 4) { g3d_57d20(GM_PASS); }
GM_HLE_INT (fn_80257F80, A(0), 4) { g3d_57f80(GM_PASS); }
GM_HLE_INT (fn_80258680, A(0), 4) { g3d_58680(GM_PASS); }
GM_HLE_INT (fn_80258780, A(0), 4) { g3d_58780(GM_PASS); }
GM_HLE_INT (fn_80258840, A(0), 4) { g3d_58840(GM_PASS); }
GM_HLE_INT (fn_80258880, A(0), 4) { g3d_58880(GM_PASS); }
GM_HLE_INT (fn_802588D0, A(0), 4) { g3d_588d0(GM_PASS); }
GM_HLE_INT (fn_80258900, A(0), 4) { g3d_58900(GM_PASS); }
GM_HLE_INT (fn_80258910, A(0), 4) { g3d_58910(GM_PASS); }
GM_HLE_INT (fn_802589A0, A(0), 4) { g3d_589a0(GM_PASS); }
GM_HLE_INT (fn_802589D0, A(0), 4) { g3d_589d0(GM_PASS); }
GM_HLE_INT (fn_802594E0, A(0), 4) { g3d_594e0(GM_PASS); }
GM_HLE_INT (fn_80259F60, A(0), 4) { g3d_59f60(GM_PASS); }
GM_HLE_INT (fn_80259FC0, A(0), 4) { g3d_59fc0(GM_PASS); }
GM_HLE_INT (fn_8025A050, A(0), 4) { g3d_5a050(GM_PASS); }
GM_HLE_INT (fn_8025A0E0, A(0), 4) { g3d_5a0e0(GM_PASS); }
GM_HLE_INT (fn_8025A270, A(0), 4) { g3d_5a270(GM_PASS); }
GM_HLE_INT (fn_8025A290, A(0), 4) { g3d_5a290(GM_PASS); }
GM_HLE_INT (fn_8025A2D0, A(0), 4) { g3d_5a2d0(GM_PASS); }
GM_HLE_INT (fn_8025A340, A(0), 4) { g3d_5a340(GM_PASS); }
GM_HLE_INT (fn_8025A370, A(0), 4) { g3d_5a370(GM_PASS); }
GM_HLE_INT (Construct__Q34nw4r3g3d12ScnMdlSimpleFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli, A(0), 4) { g3d_nw4r_g3d_ScnMdlSimple_Construct(GM_PASS); }
GM_HLE_INT (fn_8025AB10, A(0), 4) { g3d_5ab10(GM_PASS); }
GM_HLE_INT (fn_8025BD70, A(0), 4) { g3d_5bd70(GM_PASS); }
GM_HLE_INT (fn_8025BDD0, A(0), 4) { g3d_5bdd0(GM_PASS); }
GM_HLE_INT (fn_8025BE30, A(0), 4) { g3d_5be30(GM_PASS); }
GM_HLE_INT (fn_8025BFE0, A(0), 4) { g3d_5bfe0(GM_PASS); }
GM_HLE_INT (fn_8025C370, A(0), 4) { g3d_5c370(GM_PASS); }
GM_HLE_INT (fn_8025C3E0, A(0), 4) { g3d_5c3e0(GM_PASS); }
GM_HLE_INT (fn_8025C410, A(0), 4) { g3d_5c410(GM_PASS); }
GM_HLE_INT (fn_8025C5B0, A(0), 4) { g3d_5c5b0(GM_PASS); }
GM_HLE_INT (fn_8025C600, A(0), 4) { g3d_5c600(GM_PASS); }
GM_HLE_INT (fn_8025EB00, A(0), 4) { g3d_5eb00(GM_PASS); }
GM_HLE_INT (fn_8025EB20, A(0), 4) { g3d_5eb20(GM_PASS); }
GM_HLE_INT (fn_8025EC30, A(0), 4) { g3d_5ec30(GM_PASS); }
GM_HLE_INT (fn_8025EC60, A(0), 4) { g3d_5ec60(GM_PASS); }
GM_HLE_INT (fn_8025EC70, A(0), 4) { g3d_5ec70(GM_PASS); }
GM_HLE_INT (fn_8025F230, A(0), 4) { g3d_5f230(GM_PASS); }
GM_HLE_INT (fn_8025F260, A(0), 4) { g3d_5f260(GM_PASS); }
GM_HLE_INT (fn_8025F390, A(0), 4) { g3d_5f390(GM_PASS); }
GM_HLE_INT (fn_8025F4F0, A(0), 4) { g3d_5f4f0(GM_PASS); }
GM_HLE_INT (fn_8025F570, A(0), 4) { g3d_5f570(GM_PASS); }
GM_HLE_INT (fn_8025F5F0, A(0), 4) { g3d_5f5f0(GM_PASS); }
GM_HLE_INT (fn_8025F630, A(0), 4) { g3d_5f630(GM_PASS); }
GM_HLE_INT (fn_8025F690, A(0), 4) { g3d_5f690(GM_PASS); }
GM_HLE_INT (fn_8025F6B0, A(0), 4) { g3d_5f6b0(GM_PASS); }
GM_HLE_INT (fn_8025FE30, A(0), 4) { g3d_5fe30(GM_PASS); }
GM_HLE_INT (fn_80260800, A(0), 4) { g3d_60800(GM_PASS); }
GM_HLE_INT (fn_802608D0, A(0), 4) { g3d_608d0(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=g3dcore)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses stored, no
   float arguments) over a scratch object whose words are small numbers or pointers into the scratch
   (the low 128 KB, where a small number used as a pointer lands, compared and put back too); run once,
   from fn_80250710. */
#define G3D_SCRATCH          0x80380000u
#define G3D_SCRATCH_LEN      0x2000
#define G3D_S_PTR            (G3D_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define G3D_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define G3D_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define G3D_LOWMEM_LEN       0x20000
static const gm_test_t g3d_tests[] = {
    GM_TEST(fn_802399B0, 0, "ii"), GM_TEST(fn_8023B700, 0, "i"), GM_TEST(fn_8023CA40, 0, ""),
    GM_TEST(fn_8023CD90, 0, "i"), GM_TEST(fn_8023CDC0, 0, "i"), GM_TEST(fn_8023D170, 0, "i"),
    GM_TEST(fn_8023D8B0, 0, "iii"), GM_TEST(fn_8023DC10, 0, "ii"), GM_TEST(fn_8023DC70, 0, "ii"),
    GM_TEST(fn_8023DCB0, 0, "iiiiiii"), GM_TEST(fn_8023EB00, 0, ""),
    GM_TEST(fn_8023EBF0, 0, "iiiiiii"), GM_TEST(fn_80241A00, 0, "i"), GM_TEST(fn_80242B90, 0, "!"),
    GM_TEST(fn_80242BA0, 0, "!"), GM_TEST(fn_802431C0, 0, "!ii"), GM_TEST(fn_80243240, 0, "!"),
    GM_TEST(fn_802432D0, 0, "!"), GM_TEST(fn_80243340, 0, "!"), GM_TEST(fn_80243350, 0, "!"),
    GM_TEST(fn_80243360, 0, "!"), GM_TEST(fn_802447B0, 0, "!ii"), GM_TEST(fn_80244830, 0, "!"),
    GM_TEST(fn_80244910, 0, "!ii"), GM_TEST(fn_802449B0, 0, "!"), GM_TEST(fn_80244A60, 0, "!"),
    GM_TEST(fn_80244AA0, 0, "!"), GM_TEST(fn_80244B10, 0, "!"), GM_TEST(fn_80244B20, 0, "!"),
    GM_TEST(fn_80244B30, 0, "!"), GM_TEST(fn_80245DB0, 0, "!ii"), GM_TEST(fn_80245E30, 0, "!"),
    GM_TEST(fn_80245F10, 0, "!ii"), GM_TEST(fn_80245FB0, 0, "!"), GM_TEST(fn_80246060, 0, "!"),
    GM_TEST(fn_802460A0, 0, "!"), GM_TEST(fn_80246110, 0, "!"), GM_TEST(fn_80246120, 0, "!"),
    GM_TEST(fn_80246130, 0, "!"), GM_TEST(fn_80247400, 0, "!ii"), GM_TEST(fn_80247480, 0, "!"),
    GM_TEST(fn_80247560, 0, "!ii"), GM_TEST(fn_80247600, 0, "!"), GM_TEST(fn_802476B0, 0, "!"),
    GM_TEST(fn_802476F0, 0, "!"), GM_TEST(fn_80247740, 0, "!"), GM_TEST(fn_80247750, 0, "!"),
    GM_TEST(fn_80247760, 0, "!"), GM_TEST(fn_80247770, 0, "!"), GM_TEST(fn_80247780, 0, "!"),
    GM_TEST(fn_80249420, 0, "!ii"), GM_TEST(fn_802494A0, 0, "!"), GM_TEST(fn_80249580, 0, "!ii"),
    GM_TEST(fn_80249620, 0, "!"), GM_TEST(fn_802496D0, 0, "!"), GM_TEST(fn_80249710, 0, "!"),
    GM_TEST(fn_80249720, 0, "i"), GM_TEST(fn_80249BD0, 0, "!"), GM_TEST(fn_80249D30, 0, "!i"),
    GM_TEST(fn_8024A3A0, 0, "!i"), GM_TEST(fn_8024D210, 0, "!"), GM_TEST(fn_8024D390, 0, "!i"),
    GM_TEST(fn_8024D4D0, 0, ""), GM_TEST(fn_8024D900, 0, "i"), GM_TEST(fn_80252940, 0, "i"),
    GM_TEST(SetViewportJitter__Q34nw4r3g3d6CameraFUi, 0, "i"), GM_TEST(fn_80255150, 0, "i"),
    GM_TEST(fn_80255470, 0, "i"), GM_TEST(fn_802558F0, 0, "!ii"), GM_TEST(fn_802559C0, 0, "!ii"),
    GM_TEST(fn_80255B70, 0, "!ii"), GM_TEST(fn_80255C90, 0, "i"), GM_TEST(fn_80255E20, 0, "i"),
    GM_TEST(fn_802560C0, 0, "i"), GM_TEST(fn_80256510, 0, "!ii"), GM_TEST(fn_80256610, 0, "!ii"),
    GM_TEST(fn_802567E0, 0, "!ii"), GM_TEST(fn_80256910, 0, "i"), GM_TEST(fn_80256AC0, 0, "i"),
    GM_TEST(fn_80256D80, 0, "i"), GM_TEST(fn_80257620, 0, ""), GM_TEST(fn_80257630, 0, ""),
    GM_TEST(fn_802577C0, 0, "!"), GM_TEST(fn_802577D0, 0, "!iii"), GM_TEST(fn_80258840, 0, "!ii"),
    GM_TEST(fn_80258880, 0, "!ii"), GM_TEST(fn_80258900, 0, "!"), GM_TEST(fn_802589D0, 0, "!"),
    GM_TEST(fn_8025A270, 0, "!"), GM_TEST(fn_8025A2D0, 0, "!ii"), GM_TEST(fn_8025A370, 0, "!"),
    GM_TEST(fn_8025BD70, 0, "i"), GM_TEST(fn_8025BDD0, 0, "i"), GM_TEST(fn_8025BFE0, 0, "i"),
    GM_TEST(fn_8025C370, 0, "!ii"), GM_TEST(fn_8025C410, 0, "!"), GM_TEST(fn_8025C5B0, 0, "i"),
    GM_TEST(fn_8025EC60, 0, "!"), GM_TEST(fn_8025F260, 0, "!"),
};
static void g3d_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < G3D_SCRATCH_LEN; a += 4)
        gm_set_u32(G3D_SCRATCH + a, gm_rand() % 2 ? G3D_SCRATCH + (gm_rand() % G3D_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t g3d_arg(char k) {
    if (k == 'P') return G3D_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void g3d_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("g3dcore")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { G3D_S_PTR, G3D_SCRATCH_LEN - 0x1000, G3D_SCRATCH, 0x1000, G3D_LOWMEM, G3D_LOWMEM_LEN };
    const gm_selftest_t t = { "g3dcore", g3d_tests, (int)(sizeof g3d_tests / sizeof *g3d_tests), 300, r, 3, g3d_randomize, g3d_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
