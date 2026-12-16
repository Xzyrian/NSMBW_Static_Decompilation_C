/* gm_nw4r_lyt_ef.c - nw4r ef (the particle effects, 0x802856F0-0x802AB4EF) and nw4r lyt (the 2D
 * layouts, 0x802AB4F0-0x802B737F) in the main program: what was not native yet of the effect system
 * (the draw order, Effect, EffectSystem, Emitter and its animation curves, Particle, ParticleManager,
 * the resources, the emitter forms, the creation queue, the draw strategies: billboard, directional,
 * stripe, smooth stripe ...) and of the layouts (Pane, Group, Layout, TextBox, Window, Material,
 * TexMap, DrawInfo, AnimTransform / AnimResource, ResourceAccessor / ArcResourceAccessor and the
 * helpers) (track B, gm.h, docs/DECOMP.md; STOCK.md stage 7; HANDOFF_lib-lyt-ef.md). The other
 * functions of the ranges stay where they are: the older natives (gm_nw4r_g3d.c, which despite its
 * name holds most of ef and lyt) and the port's hooks (nw4r::lyt::Layout::CalculateMtx / Draw:
 * rt_lyt.c).
 *
 * Names: the symbol map's (config/symbols.txt) where it has them, the rest by address
 * (lyef_<5 hex>), each with what it calls. The section headers: for lyt the class of the last named
 * function at or before each block (the library is linked file by file: lyt_init, lyt_pane,
 * lyt_group, lyt_layout ...), for ef - which has almost no symbol names - the file of the older
 * natives around each block (by use: their names in gm_nw4r_g3d.c, NW4R's ef file order), so an
 * unnamed function's class is by address, not proven. Data addresses are #defines named from the
 * symbol map, the vtables by their functions' class, the strings by their text, the rest
 * D_<address> with their section; float constants from the DOL as F_<value> (D_ for doubles).
 * Field offsets stay numbers.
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
#define D_14A4299B                           0x14A4299Bu /* (by use) */
#define D_55555556                           0x55555556u /* (by use) */
#define FN_802892D0                          0x802892D0u /* fn_802892D0 (a function) */
#define FN_8029EEC0                          0x8029EEC0u /* fn_8029EEC0 (a function) */
#define FN_8029EFA0                          0x8029EFA0u /* fn_8029EFA0 (a function) */
#define FN_8029F060                          0x8029F060u /* fn_8029F060 (a function) */
#define FN_8029F080                          0x8029F080u /* fn_8029F080 (a function) */
#define FN_8029F1A0                          0x8029F1A0u /* fn_8029F1A0 (a function) */
#define VT_8034F348                          0x8034F348u /* a vtable (its functions unnamed) */
#define D_8034F9B8                           0x8034F9B8u /* (.data) */
#define VT_8034FA80                          0x8034FA80u /* a vtable (its functions unnamed) */
#define D_80417028                           0x80417028u /* (.bss) */
#define D_804237B0                           0x804237B0u /* (.bss) */
#define D_804237C8                           0x804237C8u /* (.bss) */
#define D_80423840                           0x80423840u /* (.bss) */
#define STR_80429AE8                         0x80429AE8u /* "B*" */
#define STR_80429AF0                         0x80429AF0u /* "B*" */
#define NW4R_LYT_TEXT_BOX_TYPE_INFO          0x8042ADD8u /* nw4r::lyt::TextBox::typeInfo */
#define D_8042ADE8                           0x8042ADE8u /* (.sbss) */
#define D_8042ADF0                           0x8042ADF0u /* (.sbss) */
#define D_8042ED2C                           0x8042ED2Cu /* (.sdata2) */

/* ---- float constants (.sdata2) */
#define F_0_EBA8                             0x8042EBA8u /* 0.0 */
#define F_0_EBB4                             0x8042EBB4u /* 0.0 */
#define F_1_EBD4                             0x8042EBD4u /* 1.0 */
#define F_M1_EC20                            0x8042EC20u /* -1.0 */
#define F_1_EC24                             0x8042EC24u /* 1.0 */
#define F_0_EC28                             0x8042EC28u /* 0.0 */
#define F_2_EC2C                             0x8042EC2Cu /* 2.0 */
#define F_1_19209EM07_EC30                   0x8042EC30u /* 1.1920928955078125e-07 */
#define F_1_EC34                             0x8042EC34u /* 1.0000001192092896 */
#define F_1_EC38                             0x8042EC38u /* 1.000000238418579 */
#define F_4                                  0x8042EC3Cu /* 4.0 */
#define F_M2                                 0x8042EC40u /* -2.0 */
#define F_M1_19209EM07                       0x8042EC44u /* -1.1920928955078125e-07 */
#define F_1_00001                            0x8042EC48u /* 1.0000100135803223 */
#define F_0_99999                            0x8042EC4Cu /* 0.9999899864196777 */
#define F_1_5                                0x8042EC50u /* 1.5 */
#define F_1_42109EM14                        0x8042EC54u /* 1.4210854715202004e-14 */
#define F_128                                0x8042EC68u /* 128.0 */
#define F_40_7437_ECA0                       0x8042ECA0u /* 40.7436637878418 */
#define F_6_28319_ECA4                       0x8042ECA4u /* 6.2831854820251465 */
#define F_40_7437_ECF8                       0x8042ECF8u /* 40.7436637878418 */
#define F_1_ECFC                             0x8042ECFCu /* 1.0 */
#define F_0_ED04                             0x8042ED04u /* 0.0 */
#define F_1_17549EM38                        0x8042ED08u /* 1.1754943508222875e-38 */
#define F_M1_ED0C                            0x8042ED0Cu /* -1.0 */
#define F_100000                             0x8042ED28u /* 100000.0 */
#define F_65536_EE50                         0x8042EE50u /* 65536.0 */
#define F_100_EE54                           0x8042EE54u /* 100.0 */
#define F_0_EE58                             0x8042EE58u /* 0.0 */
#define F_1_EE5C                             0x8042EE5Cu /* 1.0 */
#define F_2_EE60                             0x8042EE60u /* 2.0 */
#define F_0_01_EE64                          0x8042EE64u /* 0.009999999776482582 */
#define F_1_19209EM07_EE78                   0x8042EE78u /* 1.1920928955078125e-07 */
#define F_3_14159_EE7C                       0x8042EE7Cu /* 3.1415927410125732 */
#define F_0_000191748_EE88                   0x8042EE88u /* 0.0001917476038215682 */
#define F_6_28299_EE8C                       0x8042EE8Cu /* 6.282993793487549 */
#define F_0_5_EE90                           0x8042EE90u /* 0.5 */
#define F_1_19209EM07_EE98                   0x8042EE98u /* 1.1920928955078125e-07 */
#define F_0_EE9C                             0x8042EE9Cu /* 0.0 */
#define F_65536_EEA0                         0x8042EEA0u /* 65536.0 */
#define F_2_EEA4                             0x8042EEA4u /* 2.0 */
#define F_3_14159_EEA8                       0x8042EEA8u /* 3.1415927410125732 */
#define F_0_000191748_EEB8                   0x8042EEB8u /* 0.0001917476038215682 */
#define F_6_28299_EEBC                       0x8042EEBCu /* 6.282993793487549 */
#define F_100_EEC0                           0x8042EEC0u /* 100.0 */
#define F_1_EEC4                             0x8042EEC4u /* 1.0 */
#define F_0_01_EEC8                          0x8042EEC8u /* 0.009999999776482582 */
#define F_6_28319_EECC                       0x8042EECCu /* 6.2831854820251465 */
#define F_0_EF48                             0x8042EF48u /* 0.0 */
#define F_100_EF4C                           0x8042EF4Cu /* 100.0 */
#define F_1_EF50                             0x8042EF50u /* 1.0 */
#define F_1_19209EM07_EF54                   0x8042EF54u /* 1.1920928955078125e-07 */
#define F_0_0245437_EF58                     0x8042EF58u /* 0.02454369328916073 */
#define F_0_5_EF70                           0x8042EF70u /* 0.5 */
#define F_0_EF78                             0x8042EF78u /* 0.0 */
#define F_0_EFC8                             0x8042EFC8u /* 0.0 */
#define F_1_19209EM07_EFCC                   0x8042EFCCu /* 1.1920928955078125e-07 */
#define F_6_EFD0                             0x8042EFD0u /* 6.0 */
#define F_1_EFD4                             0x8042EFD4u /* 1.0 */
#define F_0_EFD8                             0x8042EFD8u /* 0.0 */
#define F_1_19209EM07_EFDC                   0x8042EFDCu /* 1.1920928955078125e-07 */
#define F_6_EFE0                             0x8042EFE0u /* 6.0 */
#define F_0_01_EFE8                          0x8042EFE8u /* 0.009999999776482582 */
#define F_1_EFEC                             0x8042EFECu /* 1.0 */
#define F_1_19209EM07_EFF8                   0x8042EFF8u /* 1.1920928955078125e-07 */
#define F_0_0245437_EFFC                     0x8042EFFCu /* 0.02454369328916073 */
#define F_0_F000                             0x8042F000u /* 0.0 */
#define F_1_19209EM07_F020                   0x8042F020u /* 1.1920928955078125e-07 */
#define F_0_F028                             0x8042F028u /* 0.0 */
#define F_1_F02C                             0x8042F02Cu /* 1.0 */
#define F_0_01_F048                          0x8042F048u /* 0.009999999776482582 */
#define F_0_F080                             0x8042F080u /* 0.0 */
#define F_0_F088                             0x8042F088u /* 0.0 */
#define F_0_5_F098                           0x8042F098u /* 0.5 */
#define F_1_F09C                             0x8042F09Cu /* 1.0 */
#define F_0_F0A0                             0x8042F0A0u /* 0.0 */
#define F_0_5_F0B8                           0x8042F0B8u /* 0.5 */
#define F_1_F0C4                             0x8042F0C4u /* 1.0 */
#define F_2_F0C8                             0x8042F0C8u /* 2.0 */
#define F_0_F110                             0x8042F110u /* 0.0 */
#define F_1_F114                             0x8042F114u /* 1.0 */

/* ---- double constants (.sdata2) */
#define D_I2F_UNSIGNED_EC78                  0x8042EC78u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_UNSIGNED_EE68                  0x8042EE68u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_EE70                    0x8042EE70u /* the int -> double magic (0x4330000080000000) */
#define D_6_28319_EE80                       0x8042EE80u /* 6.2831854820251465 */
#define D_6_28319_EEB0                       0x8042EEB0u /* 6.2831854820251465 */
#define D_I2F_UNSIGNED_EED0                  0x8042EED0u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_EED8                    0x8042EED8u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_EF60                    0x8042EF60u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_EF68                  0x8042EF68u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_EFF0                    0x8042EFF0u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_F008                  0x8042F008u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_F040                    0x8042F040u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_F0A8                  0x8042F0A8u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_F0B0                    0x8042F0B0u /* the int -> double magic (0x4330000080000000) */

/* ================================================================== nw4r::ef::Effect */

/* 0x80285880: calls fn_80285CE0, __dl__FPv; a 16-byte frame */
static void lyef_85880(GM_CTX) {
    I2_FN(0x80285880u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034F348);
        R(4) = VT_8034F348;
        gm_set_u32(R(3) + 28, R(4));
        BL(0x802858B4u, hle_fn_80285CE0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802858C4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80285A30: calls fn_80285CE0 */
static void lyef_85a30(GM_CTX) {
    hle_fn_80285CE0(ctx, base);
}

/* 0x802862B0: a leaf */
static void lyef_862b0(GM_CTX) {
    R(3) = gm_u16(R(3) + 44);
}

/* 0x802862C0: calls fn_80228FF0, fn_80289320; a 48-byte frame */
static void lyef_862c0(GM_CTX) {
    I2_FN(0x802862C0u);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(31, 0);
    R(4) = 0;
    R(3) = R(3) + 36;
    BL(0x802862F4u, hle_fn_80228FF0);
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            GM_LOOP();
            R(4) = R(30);
            R(3) = R(25) + 36;
            BL(0x80286308u, hle_fn_80228FF0);
            NV_R(29, R(3));
            R(3) = R(30);
            R(4) = R(26);
            R(5) = R(27);
            R(6) = R(28);
            R(7) = 0;
            BL(0x80286324u, hle_fn_80289320);
            NV_R(31, R(31) + R(3));
            NV_R(30, R(29));
        } else {
            break;
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(31);
    BL(0x80286340u, __restore_gpr_entry_802DCDB8);
}

/* 0x80286350: calls fn_80228FF0; virtual calls; a 48-byte frame */
static void lyef_86350(GM_CTX) {
    I2_FN(0x80286350u);
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(31, 0);
    R(4) = 0;
    R(3) = R(3) + 36;
    BL(0x80286388u, hle_fn_80228FF0);
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            GM_LOOP();
            do {
                R(4) = R(30);
                R(3) = R(24) + 36;
                BL(0x8028639Cu, hle_fn_80228FF0);
                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                NV_R(29, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(30) + 12);
                    if (CMPS(R(0), 1) != 0) {
                        break;
                    }
                }
                R(3) = R(30);
                R(0) = 0;
                for (;;) {
                    if (CMPS(R(0), 0) != 0) {
                        break;
                    } else {
                        R(3) = gm_u32(R(3) + 244);
                        if (CMPS(R(3), 0) != 0) {
                            GM_LOOP();
                            if (CMPU(R(3), R(28)) == 0) {
                                R(0) = 1;
                            }
                        } else {
                            break;
                        }
                    }
                }
                if (CMPS(R(0), 0) != 0) {
                    R(12) = R(25);
                    R(3) = R(30);
                    R(4) = R(26);
                    ctx->ctr = R(12);
                    ctx->lr = 0x802863FCu; ppc_call_indirect(ctx, base, ctx->ctr);
                    NV_R(31, R(31) + 1);
                }
            } while (0);
            NV_R(30, R(29));
        } else {
            break;
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(31);
    BL(0x80286418u, __restore_gpr_entry_802DCDB4);
}

/* 0x802864A0: calls fn_80228DF0; virtual calls; a 32-byte frame */
static void lyef_864a0(GM_CTX) {
    I2_FN(0x802864A0u);
    NV_R(30, gm_u32(R(4) + 0));
    NV_R(27, R(3));
    NV_R(28, R(5));
    NV_R(29, R(6));
    R(0) = gm_u32(R(30) + 8);
    R(0) = R(0) & 0x40000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 32);
        R(3) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        ctx->lr = 0x802864F0u; ppc_call_indirect(ctx, base, ctx->ctr);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 28);
            R(4) = R(27);
            R(5) = R(30);
            R(6) = R(28);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x80286520u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(31);
                R(3) = R(27) + 36;
                BL(0x80286558u, hle_fn_80228DF0);
                R(3) = gm_u16(R(27) + 60);
                R(0) = 1;
                R(3) = R(3) + 1;
                gm_set_u16(R(27) + 60, R(3));
                gm_set_u32(R(31) + 12, R(0));
                R(0) = gm_u16(R(31) + 232);
                R(0) = R(0) + R(29);
                gm_set_u16(R(31) + 232, R(0));
            } else {
                R(3) = gm_u32(R(27) + 32);
                R(4) = R(31);
                R(3) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80286544u; ppc_call_indirect(ctx, base, ctx->ctr);
                NV_R(31, 0);
            }
        } else {
            NV_R(31, 0);
        }
    } else {
        NV_R(31, 0);
    }
    R(11) = R(1) + 32;
    R(3) = R(31);
    BL(0x80286584u, __restore_gpr_entry_802DCDC0);
}

/* 0x802865A0: calls fn_80286940, __dl__FPv; a 32-byte frame */
static void lyef_865a0(GM_CTX) {
    I2_FN(0x802865A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(3) + 0x10000u);
        NV_R(30, 0);
        for (;;) {
            R(0) = gm_u32(R(31) - 16364);
            if (CMPU(R(30), R(0)) < 0) {
                GM_LOOP();
                R(3) = R(28);
                R(4) = R(30);
                BL(0x802865E4u, hle_fn_80286940);
                NV_R(30, R(30) + 1);
            } else {
                break;
            }
        }
        if (CMPS(R(29), 0) > 0) {
            R(3) = R(28);
            BL(0x80286604u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(28);
}

/* ================================================================== nw4r::ef::EffectSystem (by use) */

/* 0x80286940: calls fn_802957D0; virtual calls; a 4144-byte frame */
static void lyef_86940(GM_CTX) {
    I2_FN(0x80286940u);
    R(0) = (int32_t)R(4) * 28;
    R(5) = R(3) + 0x10000u;
    NV_R(30, R(3));
    R(3) = gm_u32(R(5) - 16360);
    R(4) = R(1) + 8;
    R(3) = R(3) + R(0);
    R(5) = gm_u16(R(3) + 8);
    NV_R(31, 0);
    BL(0x80286978u, hle_fn_802957D0);
    NV_R(27, R(1) + 8);
    NV_R(29, R(3) & 0xFFFFu);
    NV_R(26, 0);
    NV_R(28, 2);
    for (;;) {
        R(0) = R(26) & 0xFFFFu;
        if (CMPU(R(0), R(29)) < 0) {
            GM_LOOP();
            R(0) = rotl32(R(26), 2) & 0x3FFFCu;
            NV_R(25, gm_u32(R(27) + R(0)));
            R(0) = gm_u32(R(25) + 12);
            if (CMPS(R(0), 1) == 0) {
                R(0) = gm_u32(R(25) + 64);
                R(3) = R(30) + 0x10000u;
                R(4) = gm_u32(R(3) - 16360);
                R(3) = R(25);
                R(0) = (int32_t)R(0) * 28;
                R(5) = R(4) + R(0);
                R(4) = gm_u16(R(5) + 24);
                R(0) = R(4) - 1;
                gm_set_u16(R(5) + 24, R(0));
                R(12) = gm_u32(R(25) + 28);
                R(12) = gm_u32(R(12) + 12);
                ctx->ctr = R(12);
                ctx->lr = 0x802869D4u; ppc_call_indirect(ctx, base, ctx->ctr);
                gm_set_u32(R(25) + 12, R(28));
                R(0) = gm_u32(R(25) + 16);
                if (CMPS(R(0), 0) == 0) {
                    R(12) = gm_u32(R(25) + 28);
                    R(3) = R(25);
                    R(12) = gm_u32(R(12) + 8);
                    ctx->ctr = R(12);
                    ctx->lr = 0x802869F8u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
                NV_R(31, R(31) + 1);
            }
            NV_R(26, R(26) + 1);
        } else {
            break;
        }
    }
    R(11) = R(1) + 4144;
    R(3) = R(31);
    BL(0x80286A18u, __restore_gpr_entry_802DCDB8);
}

/* 0x80286D30: a leaf */
static void lyef_86d30(GM_CTX) {
    R(6) = gm_u32(R(4) + 20);
    R(7) = gm_u32(R(5) + 24);
    if (CMPS(R(6), 0) != 0) {
        gm_set_u32(R(6) + 24, R(5));
    } else {
        gm_set_u32(R(3) + 0, R(5));
    }
    gm_set_u32(R(5) + 20, R(6));
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    gm_set_u32(R(5) + 24, R(4));
    gm_set_u32(R(4) + 20, R(5));
    gm_set_u32(R(4) + 24, R(7));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(7) + 20, R(4));
    } else {
        gm_set_u32(R(3) + 4, R(4));
    }
}

/* 0x80286D80: calls fn_80228FF0, fn_80286D30, fn_80229010; virtual calls; a 48-byte frame */
static void lyef_86d80(GM_CTX) {
    I2_FN(0x80286D80u);
    R(3) = R(3) + 0x10000u;
    NV_R(28, R(4));
    R(0) = (int32_t)R(5) * 28;
    R(3) = gm_u32(R(3) - 16360);
    NV_R(23, R(3) + R(0));
    R(3) = gm_u16(R(23) + 8);
    if (CMPU(R(3), 0x1u) > 0) {
        R(0) = R(3) - 1;
        NV_R(24, 0);
        NV_R(22, R(0) & 0xFFFFu);
        NV_R(30, 0);
        NV_R(31, 0);
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            NV_R(29, R(24));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(23);
                R(4) = 0;
                BL(0x80286DE0u, hle_fn_80228FF0);
                NV_R(30, R(3));
            }
            NV_R(26, R(30));
            NV_R(25, R(24));
            NV_R(27, R(22) & 0xFFFFu);
            for (;;) {
                R(0) = R(25) & 0xFFFFu;
                if (CMPU(R(0), R(27)) < 0) {
                    GM_LOOP();
                    R(3) = R(23);
                    R(4) = R(26);
                    BL(0x80286E00u, hle_fn_80228FF0);
                    R(12) = R(28);
                    NV_R(22, R(3));
                    R(4) = R(26);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80286E14u; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 0) == 0) {
                        NV_R(26, R(22));
                    } else {
                        R(3) = R(23);
                        R(4) = R(26);
                        R(5) = R(22);
                        BL(0x80286E2Cu, hle_fn_80286D30);
                        NV_R(29, R(25));
                        NV_R(30, R(22));
                    }
                    NV_R(25, R(25) + 1);
                } else {
                    break;
                }
            }
            R(0) = R(29) & 0xFFFFu;
            NV_R(27, R(24) & 0xFFFFu);
            cr_cmp_u(ctx, 0, R(0), R(27));
            NV_R(22, R(29));
            if (CR_BIT(ctx, 2)) {
                R(11) = R(1) + 48;
                return;
            } else {
                NV_R(24, R(30));
                NV_R(25, R(29));
                for (;;) {
                    R(0) = R(25) & 0xFFFFu;
                    if (CMPU(R(0), R(27)) > 0) {
                        GM_LOOP();
                        R(3) = R(23);
                        R(4) = R(24);
                        BL(0x80286E78u, hle_fn_80229010);
                        NV_R(26, R(3));
                        R(12) = R(28);
                        R(3) = R(24);
                        R(4) = R(26);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80286E90u; ppc_call_indirect(ctx, base, ctx->ctr);
                        if (CMPS(R(3), 0) == 0) {
                            NV_R(24, R(26));
                        } else {
                            R(3) = R(23);
                            R(4) = R(26);
                            R(5) = R(24);
                            BL(0x80286EA8u, hle_fn_80286D30);
                            NV_R(29, R(25));
                            NV_R(30, R(26));
                        }
                        NV_R(25, R(25) - 1);
                    } else {
                        break;
                    }
                }
                R(3) = R(29) & 0xFFFFu;
                R(0) = R(22) & 0xFFFFu;
                cr_cmp_u(ctx, 0, R(3), R(0));
                NV_R(24, R(29));
                if (CR_BIT(ctx, 2)) {
                    R(11) = R(1) + 48;
                    return;
                } else {
                    NV_R(31, R(31) + 1);
                    if (CMPU(R(31), 0xFFFFu) < 0) {
                        GM_LOOP();
                    } else {
                        R(11) = R(1) + 48;
                        return;
                    }
                }
            }
        }
    }
    R(11) = R(1) + 48;
}

/* 0x80286F00: a leaf */
static void lyef_86f00(GM_CTX) {
    R(5) = GM_HA(D_80417028);
    LFS(0, R(3) + 96);
    R(5) = D_80417028;
    LFS(2, R(3) + 112);
    LFS(5, R(5) + 32);
    LFS(3, R(5) + 36);
    LFS(1, R(4) + 96);
    FS(4, F(5) * F(0));
    LFS(0, R(4) + 112);
    FS(2, F(3) * F(2));
    FS(1, F(5) * F(1));
    LFS(6, R(5) + 40);
    FS(0, F(3) * F(0));
    LFS(3, R(3) + 128);
    FS(4, F(4) + F(2));
    LFS(2, R(4) + 128);
    FS(5, F(6) * F(3));
    LFS(3, R(5) + 44);
    FS(0, F(1) + F(0));
    FS(2, F(6) * F(2));
    FS(1, F(5) + F(4));
    FS(0, F(2) + F(0));
    FS(1, F(3) + F(1));
    FS(2, F(3) + F(0));
    cr_fcmp(ctx, 0, F(1), F(2));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_EBA8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(2), F(0));
            if (!CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(1), F(2));
                R(3) = ctx->cr;
                R(3) = rotl32(R(3), 2) & 0x1u;
            } else {
                R(3) = 0;
            }
        } else {
            cr_fcmp(ctx, 0, F(2), F(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = 1;
            } else {
                cr_fcmp(ctx, 0, F(1), F(2));
                R(3) = ctx->cr;
                R(3) = rotl32(R(3), 1) & 0x1u;
            }
        }
        R(4) = GM_HA(D_80417028);
        LFS(1, F_0_EBA8);
        R(4) = D_80417028;
        LFS(0, R(4) + 56);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(4) + 88);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 1)) {
                R(0) = cntlzw(R(3));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
            }
        } else {
            LFS(0, R(4) + 92);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                R(0) = cntlzw(R(3));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
            }
        }
    } else {
        R(3) = 0;
    }
}

/* ================================================================== nw4r::ef::Emitter (by use) */

/* 0x80287190: calls __dl__FPv; a 16-byte frame */
static void lyef_87190(GM_CTX) {
    I2_FN(0x80287190u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802871B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80288390: calls fn_801C1650, nw4r::math::FrSqrt; a 96-byte frame */
static void lyef_88390(GM_CTX) {
    I2_FN(0x80288390u);
    ctx->f[27].u = ctx->f[2].u;
    R(0) = R(3);
    ctx->f[28].u = ctx->f[3].u;
    R(3) = R(4);
    ctx->f[29].u = ctx->f[4].u;
    R(4) = R(0);
    FS(30, F(1) - F(2));
    BL(0x802883E4u, fn_801C1650);
    LFS(0, F_0_EBB4);
    ctx->f[31].u = ctx->f[1].u;
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80288400u, hle_FrSqrt__Q24nw4r4mathFf);
        FS(0, F(31) * F(1));
    }
    FS(0, F(0) - F(27));
    FS(2, F(30) * F(29));
    FS(1, F(30) * F(28));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 1)) {
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            FS(3, F(1) - F(2));
            LFS(1, F_0_EBB4);
            cr_fcmp(ctx, 0, F(1), F(3));
            if (!CR_BIT(ctx, 2)) {
                FS(1, F(0) - F(2));
                LFS(0, F_1_EBD4);
                FS(1, F(1) / F(3));
                FS(1, F(0) - F(1));
            }
        } else {
            LFS(1, F_0_EBB4);
        }
    } else {
        LFS(1, F_1_EBD4);
    }
}

/* 0x802892D0: calls fn_80289320; a 16-byte frame */
static void lyef_892d0(GM_CTX) {
    I2_FN(0x802892D0u);
    R(7) = 0;
    NV_R(31, R(4));
    R(4) = gm_u32(R(4) + 4);
    R(5) = gm_u32(R(31) + 8);
    R(6) = gm_u8(R(31) + 12);
    BL(0x802892F8u, hle_fn_80289320);
    R(0) = gm_u32(R(31) + 0);
    R(0) = R(0) + R(3);
    gm_set_u32(R(31) + 0, R(0));
}

/* 0x80289320: calls fn_80228FF0, fn_80286350; virtual calls; a 64-byte frame */
static void lyef_89320(GM_CTX) {
    I2_FN(0x80289320u);
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(31, 0);
    R(4) = 0;
    R(3) = R(3) + 192;
    BL(0x80289358u, hle_fn_80228FF0);
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            GM_LOOP();
            do {
                R(4) = R(30);
                R(3) = R(24) + 192;
                BL(0x8028936Cu, hle_fn_80228FF0);
                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                NV_R(29, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(30) + 12);
                    if (CMPS(R(0), 1) != 0) {
                        break;
                    }
                }
                R(12) = R(25);
                R(3) = R(30);
                R(4) = R(26);
                ctx->ctr = R(12);
                ctx->lr = 0x80289398u; ppc_call_indirect(ctx, base, ctx->ctr);
                NV_R(31, R(31) + 1);
            } while (0);
            NV_R(30, R(29));
        } else {
            break;
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(1) + 8, R(0));
        R(4) = GM_HA(FN_802892D0);
        R(7) = R(24);
        gm_set_u32(R(1) + 12, R(25));
        R(4) = FN_802892D0;
        R(5) = R(1) + 8;
        R(6) = 1;
        gm_set_u32(R(1) + 16, R(26));
        gm_set_u8(R(1) + 20, R(27));
        R(3) = gm_u32(R(24) + 188);
        BL(0x802893E0u, hle_fn_80286350);
        R(0) = gm_u32(R(1) + 8);
        NV_R(31, R(31) + R(0));
    }
    R(11) = R(1) + 64;
    R(3) = R(31);
    BL(0x802893F4u, __restore_gpr_entry_802DCDB4);
}

/* ================================================================== nw4r::ef's animation curves (by use) */

/* 0x8028E310: a leaf; a 32-byte frame */
static void lyef_8e310(GM_CTX) {
    GM_FN(0x8028E310u); GM_NV_KEEP;
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(R(1) + 12, R(0));
    R(5) = gm_u32(R(3) + 0);
    LFS(1, R(1) + 12);
    LFS(0, F_M1_EC20);
    R(0) = gm_u32(R(3) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    gm_set_u32(R(1) + 8, R(5));
    gm_set_u32(R(1) + 16, R(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_EC24);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(0) = R(4) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, F_0_EC28);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = 3;
                    return;
                }
            }
            R(0) = R(4) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 12);
                LFS(0, F_0_EC28);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 3;
                    return;
                }
            }
            LFS(0, R(1) + 8);
            LFS(2, F_M1_EC20);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 0)) {
                LFS(1, F_1_EC24);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 1)) {
                    LFS(0, R(1) + 16);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (!CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(0), F(1));
                        if (!CR_BIT(ctx, 1)) {
                            R(3) = R(1) + 8;
                            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                            { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
                            { double a_ = frsp(F(0) * F(0) + F(2)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0] + ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                            { double a_ = frsp(F(0) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                            cr_fcmp(ctx, 0, F(0), F(1));
                            if (!CR_BIT(ctx, 1)) {
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (!CR_BIT(ctx, 2)) {
                                    if (CMPS(R(4), 0) != 0) {
                                        LFS(1, F_0_EC28);
                                        LFS(0, R(1) + 12);
                                        cr_fcmp(ctx, 0, F(1), F(0));
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = 1;
                                            return;
                                        }
                                    }
                                    R(3) = 2;
                                    return;
                                } else {
                                    R(3) = 1;
                                    return;
                                }
                            } else {
                                R(3) = 3;
                                return;
                            }
                        }
                    }
                    R(3) = 3;
                    return;
                }
            }
            R(3) = 3;
            return;
        }
    }
    R(3) = 3;
}

/* 0x8028E430: a leaf; a 32-byte frame */
static void lyef_8e430(GM_CTX) {
    GM_FN(0x8028E430u); GM_NV_KEEP;
    R(5) = 0;
    R(0) = gm_u32(R(3) + 0);
    gm_set_u32(R(1) + 8, R(0));
    R(4) = gm_u32(R(3) + 4);
    LFS(2, R(1) + 8);
    LFS(1, F_M1_EC20);
    R(0) = gm_u32(R(3) + 8);
    cr_fcmp(ctx, 0, F(2), F(1));
    gm_set_u32(R(1) + 12, R(4));
    gm_set_u32(R(1) + 16, R(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_EC24);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 1)) {
            do {
                cr_fcmp(ctx, 0, F(0), F(2));
                if (!CR_BIT(ctx, 2)) {
                    cr_fcmp(ctx, 0, F(1), F(2));
                    if (!CR_BIT(ctx, 2)) {
                        break;
                    }
                }
                R(5) = 1;
            } while (0);
            LFS(2, R(1) + 12);
            LFS(1, F_M1_EC20);
            cr_fcmp(ctx, 0, F(2), F(1));
            if (!CR_BIT(ctx, 0)) {
                LFS(0, F_1_EC24);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (!CR_BIT(ctx, 1)) {
                    do {
                        cr_fcmp(ctx, 0, F(0), F(2));
                        if (!CR_BIT(ctx, 2)) {
                            cr_fcmp(ctx, 0, F(1), F(2));
                            if (!CR_BIT(ctx, 2)) {
                                break;
                            }
                        }
                        R(5) = 1;
                    } while (0);
                    LFS(2, R(1) + 16);
                    LFS(1, F_M1_EC20);
                    cr_fcmp(ctx, 0, F(2), F(1));
                    if (!CR_BIT(ctx, 0)) {
                        LFS(0, F_1_EC24);
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (!CR_BIT(ctx, 1)) {
                            if (CMPS(R(5), 0) == 0) {
                                cr_fcmp(ctx, 0, F(0), F(2));
                                if (!CR_BIT(ctx, 2)) {
                                    cr_fcmp(ctx, 0, F(1), F(2));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = 2;
                                        return;
                                    }
                                }
                            }
                            R(3) = 1;
                            return;
                        }
                    }
                    R(3) = 3;
                    return;
                }
            }
            R(3) = 3;
            return;
        }
    }
    R(3) = 3;
}

/* 0x8028E510: a leaf; a 32-byte frame */
static void lyef_8e510(GM_CTX) {
    GM_FN(0x8028E510u); GM_NV_KEEP;
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(R(1) + 12, R(0));
    R(4) = gm_u32(R(3) + 0);
    LFS(4, R(1) + 12);
    LFS(3, F_M1_EC20);
    R(0) = gm_u32(R(3) + 8);
    cr_fcmp(ctx, 0, F(4), F(3));
    gm_set_u32(R(1) + 8, R(4));
    gm_set_u32(R(1) + 16, R(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(2, F_1_EC24);
        cr_fcmp(ctx, 0, F(4), F(2));
        if (!CR_BIT(ctx, 1)) {
            LFS(1, R(1) + 8);
            cr_fcmp(ctx, 0, F(1), F(3));
            if (!CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(1), F(2));
                if (!CR_BIT(ctx, 1)) {
                    LFS(0, R(1) + 16);
                    cr_fcmp(ctx, 0, F(0), F(3));
                    if (!CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(0), F(2));
                        if (!CR_BIT(ctx, 1)) {
                            FS(1, F(1) * F(1));
                            FS(0, F(0) * F(0));
                            FS(0, F(1) + F(0));
                            cr_fcmp(ctx, 0, F(0), F(2));
                            if (!CR_BIT(ctx, 1)) {
                                cr_fcmp(ctx, 0, F(2), F(0));
                                if (!CR_BIT(ctx, 2)) {
                                    cr_fcmp(ctx, 0, F(3), F(4));
                                    if (!CR_BIT(ctx, 2)) {
                                        cr_fcmp(ctx, 0, F(2), F(4));
                                        if (!CR_BIT(ctx, 2)) {
                                            R(3) = 2;
                                            return;
                                        }
                                    }
                                    R(3) = 1;
                                    return;
                                } else {
                                    R(3) = 1;
                                    return;
                                }
                            } else {
                                R(3) = 3;
                                return;
                            }
                        }
                    }
                    R(3) = 3;
                    return;
                }
            }
            R(3) = 3;
            return;
        }
    }
    R(3) = 3;
}

/* 0x8028E5E0: a leaf; a 32-byte frame */
static void lyef_8e5e0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions - tools/gm_check_frames.py) */
    if (CMPS(R(4), 0) == 0) {
        LFS(2, R(3) + 0);
        LFS(1, R(3) + 4);
        LFS(0, R(3) + 8);
        STFS(R(1) + 8, 2);
        STFS(R(1) + 12, 1);
        STFS(R(1) + 16, 0);
    } else {
        if (CMPS(R(4), 1) == 0) {
            LFS(0, R(3) + 4);
            LFS(2, R(3) + 0);
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            LFS(1, R(3) + 8);
            STFS(R(1) + 8, 2);
            STFS(R(1) + 12, 1);
            STFS(R(1) + 16, 0);
        } else {
            if (CMPS(R(4), 2) == 0) {
                LFS(0, R(3) + 4);
                LFS(1, R(3) + 0);
                ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
                LFS(0, R(3) + 8);
                STFS(R(1) + 12, 1);
                STFS(R(1) + 8, 2);
                STFS(R(1) + 16, 0);
            }
        }
    }
    LFS(1, R(1) + 12);
    LFS(0, F_0_EC28);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        if (!CR_BIT(ctx, 0)) {
            LFS(3, R(1) + 8);
            LFS(1, F_M1_EC20);
            cr_fcmp(ctx, 0, F(3), F(1));
            if (!CR_BIT(ctx, 0)) {
                LFS(2, F_1_EC24);
                cr_fcmp(ctx, 0, F(3), F(2));
                if (!CR_BIT(ctx, 1)) {
                    LFS(0, R(1) + 16);
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(0), F(2));
                        if (!CR_BIT(ctx, 1)) {
                            FS(1, F(3) * F(3));
                            FS(0, F(0) * F(0));
                            FS(0, F(1) + F(0));
                            cr_fcmp(ctx, 0, F(0), F(2));
                            if (!CR_BIT(ctx, 1)) {
                                R(3) = 1;
                                return;
                            } else {
                                R(3) = 4;
                                return;
                            }
                        }
                    }
                    R(3) = 4;
                    return;
                }
            }
            R(3) = 4;
        } else {
            R(3) = 3;
        }
    } else {
        R(3) = 3;
    }
}

/* 0x8028E6F0: a leaf; a 32-byte frame */
static void lyef_8e6f0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions - tools/gm_check_frames.py) */
    if (CMPS(R(4), 0) == 0) {
        LFS(2, R(3) + 0);
        LFS(1, R(3) + 4);
        LFS(0, R(3) + 8);
        STFS(R(1) + 8, 2);
        STFS(R(1) + 12, 1);
        STFS(R(1) + 16, 0);
    } else {
        if (CMPS(R(4), 1) == 0) {
            LFS(0, R(3) + 4);
            LFS(2, R(3) + 0);
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            LFS(1, R(3) + 8);
            STFS(R(1) + 8, 2);
            STFS(R(1) + 12, 1);
            STFS(R(1) + 16, 0);
        } else {
            if (CMPS(R(4), 2) == 0) {
                LFS(0, R(3) + 4);
                LFS(1, R(3) + 0);
                ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
                LFS(0, R(3) + 8);
                STFS(R(1) + 12, 1);
                STFS(R(1) + 8, 2);
                STFS(R(1) + 16, 0);
            }
        }
    }
    LFS(1, R(1) + 12);
    LFS(0, F_0_EC28);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        if (!CR_BIT(ctx, 0)) {
            LFS(0, R(1) + 8);
            LFS(2, F_M1_EC20);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 0)) {
                LFS(1, F_1_EC24);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 1)) {
                    LFS(0, R(1) + 16);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (!CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(0), F(1));
                        if (!CR_BIT(ctx, 1)) {
                            R(3) = 1;
                            return;
                        }
                    }
                    R(3) = 4;
                    return;
                }
            }
            R(3) = 4;
        } else {
            R(3) = 3;
        }
    } else {
        R(3) = 3;
    }
}

/* 0x8028E7E0: a leaf; a 32-byte frame */
static void lyef_8e7e0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions - tools/gm_check_frames.py) */
    if (CMPS(R(4), 0) == 0) {
        LFS(2, R(3) + 0);
        LFS(1, R(3) + 4);
        LFS(0, R(3) + 8);
        STFS(R(1) + 8, 2);
        STFS(R(1) + 12, 1);
        STFS(R(1) + 16, 0);
    } else {
        if (CMPS(R(4), 1) == 0) {
            LFS(0, R(3) + 4);
            LFS(2, R(3) + 0);
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            LFS(1, R(3) + 8);
            STFS(R(1) + 8, 2);
            STFS(R(1) + 12, 1);
            STFS(R(1) + 16, 0);
        } else {
            if (CMPS(R(4), 2) == 0) {
                LFS(0, R(3) + 4);
                LFS(1, R(3) + 0);
                ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
                LFS(0, R(3) + 8);
                STFS(R(1) + 12, 1);
                STFS(R(1) + 8, 2);
                STFS(R(1) + 16, 0);
            }
        }
    }
    LFS(1, R(1) + 12);
    LFS(0, F_0_EC28);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        if (!CR_BIT(ctx, 0)) {
            R(3) = 1;
        } else {
            R(3) = 3;
        }
    } else {
        R(3) = 2;
    }
}

/* 0x8028E890: calls PSMTXMultVec; a 32-byte frame */
static void lyef_8e890(GM_CTX) {
    I2_FN(0x8028E890u);
    R(0) = gm_u8(R(4) + 42);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(6) + 4);
        LFS(0, F_1_19209EM07_EC30);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, R(5) + 4);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, F_2_EC2C);
                return;
            }
        }
        LFS(1, R(6) + 4);
        LFS(0, F_0_EC28);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(5) + 4);
            LFS(2, F_1_19209EM07_EC30);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (CR_BIT(ctx, 0)) {
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(0, R(7) + 4);
                R(0) = gm_u16(R(4) + 44);
                { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                FS(31, F(1) / F(0));
                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, R(8) + 4);
                    LFS(1, F_M1_EC20);
                    FS(0, F(0) * F(1));
                    STFS(R(8) + 4, 0);
                    LFS(0, R(7) + 4);
                    FS(0, F(0) * F(1));
                    STFS(R(7) + 4, 0);
                    LFS(0, R(9) + 4);
                    FS(0, F(0) + F(2));
                    STFS(R(9) + 4, 0);
                }
                R(4) = R(9);
                R(5) = R(10);
                BL(0x8028E984u, PSMTXMultVec_801C1160);
                ctx->f[1].u = ctx->f[31].u;
                return;
            }
        }
        LFS(1, R(6) + 4);
        LFS(0, F_0_EC28);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(5) + 4);
            LFS(2, F_1_19209EM07_EC30);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (CR_BIT(ctx, 1)) {
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(0, R(7) + 4);
                R(0) = gm_u16(R(4) + 44);
                { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                FS(31, F(1) / F(0));
                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, R(8) + 4);
                    LFS(1, F_M1_EC20);
                    FS(0, F(0) * F(1));
                    STFS(R(8) + 4, 0);
                    LFS(0, R(7) + 4);
                    FS(0, F(0) * F(1));
                    STFS(R(7) + 4, 0);
                    LFS(0, R(9) + 4);
                    FS(0, F(0) - F(2));
                    STFS(R(9) + 4, 0);
                }
                R(4) = R(9);
                R(5) = R(10);
                BL(0x8028EA20u, PSMTXMultVec_801C1160);
                ctx->f[1].u = ctx->f[31].u;
                return;
            }
        }
        LFS(1, F_2_EC2C);
    } else {
        if (CMPS(R(0), 1) == 0) {
            LFS(1, R(6) + 8);
            LFS(0, F_1_19209EM07_EC30);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, R(5) + 8);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, F_2_EC2C);
                    return;
                }
            }
            LFS(1, R(6) + 8);
            LFS(0, F_0_EC28);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(5) + 8);
                LFS(2, F_1_19209EM07_EC30);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (CR_BIT(ctx, 0)) {
                    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    LFS(0, R(7) + 8);
                    R(0) = gm_u16(R(4) + 44);
                    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    FS(31, F(1) / F(0));
                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                    { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                    { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, R(8) + 8);
                        LFS(1, F_M1_EC20);
                        FS(0, F(0) * F(1));
                        STFS(R(8) + 8, 0);
                        LFS(0, R(7) + 8);
                        FS(0, F(0) * F(1));
                        STFS(R(7) + 8, 0);
                        LFS(0, R(9) + 8);
                        FS(0, F(0) + F(2));
                        STFS(R(9) + 8, 0);
                    }
                    R(4) = R(9);
                    R(5) = R(10);
                    BL(0x8028EAF0u, PSMTXMultVec_801C1160);
                    ctx->f[1].u = ctx->f[31].u;
                    return;
                }
            }
            LFS(1, R(6) + 8);
            LFS(0, F_0_EC28);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(5) + 8);
                LFS(2, F_1_19209EM07_EC30);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (CR_BIT(ctx, 1)) {
                    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    LFS(0, R(7) + 8);
                    R(0) = gm_u16(R(4) + 44);
                    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    FS(31, F(1) / F(0));
                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                    { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                    { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, R(8) + 8);
                        LFS(1, F_M1_EC20);
                        FS(0, F(0) * F(1));
                        STFS(R(8) + 8, 0);
                        LFS(0, R(7) + 8);
                        FS(0, F(0) * F(1));
                        STFS(R(7) + 8, 0);
                        LFS(0, R(9) + 8);
                        FS(0, F(0) - F(2));
                        STFS(R(9) + 8, 0);
                    }
                    R(4) = R(9);
                    R(5) = R(10);
                    BL(0x8028EB8Cu, PSMTXMultVec_801C1160);
                    ctx->f[1].u = ctx->f[31].u;
                    return;
                }
            }
            LFS(1, F_2_EC2C);
        } else {
            if (CMPS(R(0), 2) == 0) {
                LFS(1, R(6) + 0);
                LFS(0, F_1_19209EM07_EC30);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, R(5) + 0);
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, F_2_EC2C);
                        return;
                    }
                }
                LFS(1, R(6) + 0);
                LFS(0, F_0_EC28);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, R(5) + 0);
                    LFS(2, F_1_19209EM07_EC30);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        LFS(0, R(7) + 0);
                        R(0) = gm_u16(R(4) + 44);
                        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        R(0) = R(0) & 0x2u;
                        CR0(ctx, R(0));
                        { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                        { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                        { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                        { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, R(8) + 0);
                            LFS(1, F_M1_EC20);
                            FS(0, F(0) * F(1));
                            STFS(R(8) + 0, 0);
                            LFS(0, R(7) + 0);
                            FS(0, F(0) * F(1));
                            STFS(R(7) + 0, 0);
                            LFS(0, R(9) + 0);
                            FS(0, F(0) + F(2));
                            STFS(R(9) + 0, 0);
                        }
                        R(4) = R(9);
                        R(5) = R(10);
                        BL(0x8028EC5Cu, PSMTXMultVec_801C1160);
                        ctx->f[1].u = ctx->f[31].u;
                        return;
                    }
                }
                LFS(1, R(6) + 0);
                LFS(0, F_0_EC28);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, R(5) + 0);
                    LFS(2, F_1_19209EM07_EC30);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (CR_BIT(ctx, 1)) {
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        LFS(0, R(7) + 0);
                        R(0) = gm_u16(R(4) + 44);
                        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        R(0) = R(0) & 0x2u;
                        CR0(ctx, R(0));
                        { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                        { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                        { double a_ = frsp(F(1) - F(3)), b_ = frsp(ctx->ps1[1] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                        { double a_ = frsp(F(0) * F(31) + F(3)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, R(8) + 0);
                            LFS(1, F_M1_EC20);
                            FS(0, F(0) * F(1));
                            STFS(R(8) + 0, 0);
                            LFS(0, R(7) + 0);
                            FS(0, F(0) * F(1));
                            STFS(R(7) + 0, 0);
                            LFS(0, R(9) + 0);
                            FS(0, F(0) - F(2));
                            STFS(R(9) + 0, 0);
                        }
                        R(4) = R(9);
                        R(5) = R(10);
                        BL(0x8028ECF8u, PSMTXMultVec_801C1160);
                        ctx->f[1].u = ctx->f[31].u;
                        return;
                    }
                }
                LFS(1, F_2_EC2C);
            } else {
                LFS(1, F_2_EC2C);
            }
        }
    }
}

/* 0x8028ED30: calls PSMTXMultVec; a 32-byte frame */
static void lyef_8ed30(GM_CTX) {
    I2_FN(0x8028ED30u);
    R(0) = gm_u8(R(4) + 42);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(6) + 4);
        LFS(0, F_1_19209EM07_EC30);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, R(5) + 4);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, F_2_EC2C);
                return;
            }
        }
        LFS(1, R(6) + 4);
        LFS(0, F_0_EC28);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(5) + 4);
            LFS(2, F_1_19209EM07_EC30);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (CR_BIT(ctx, 0)) {
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(0, R(7) + 4);
                { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                FS(31, F(1) / F(0));
                LFS(0, F_1_EC34);
                { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                LFS(3, R(9) + 0);
                { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
                { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                cr_fcmp(ctx, 0, F(3), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, R(9) + 8);
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u16(R(4) + 44);
                        R(0) = R(0) & 0x2u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, R(8) + 4);
                            LFS(1, F_M1_EC20);
                            FS(0, F(0) * F(1));
                            STFS(R(8) + 4, 0);
                            LFS(0, R(7) + 4);
                            FS(0, F(0) * F(1));
                            STFS(R(7) + 4, 0);
                            LFS(0, R(9) + 4);
                            FS(0, F(0) + F(2));
                            STFS(R(9) + 4, 0);
                        }
                        R(4) = R(9);
                        R(5) = R(10);
                        BL(0x8028EE48u, PSMTXMultVec_801C1160);
                        ctx->f[1].u = ctx->f[31].u;
                        return;
                    }
                }
                LFS(1, F_2_EC2C);
                return;
            }
        }
        LFS(1, R(6) + 4);
        LFS(0, F_0_EC28);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(5) + 4);
            LFS(2, F_1_19209EM07_EC30);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (CR_BIT(ctx, 1)) {
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(0, R(7) + 4);
                { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                FS(31, F(1) / F(0));
                LFS(0, F_1_EC34);
                { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                LFS(3, R(9) + 0);
                { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
                { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                cr_fcmp(ctx, 0, F(3), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, R(9) + 8);
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u16(R(4) + 44);
                        R(0) = R(0) & 0x2u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, R(8) + 4);
                            LFS(1, F_M1_EC20);
                            FS(0, F(0) * F(1));
                            STFS(R(8) + 4, 0);
                            LFS(0, R(7) + 4);
                            FS(0, F(0) * F(1));
                            STFS(R(7) + 4, 0);
                            LFS(0, R(9) + 4);
                            FS(0, F(0) - F(2));
                            STFS(R(9) + 4, 0);
                        }
                        R(4) = R(9);
                        R(5) = R(10);
                        BL(0x8028EF10u, PSMTXMultVec_801C1160);
                        ctx->f[1].u = ctx->f[31].u;
                        return;
                    }
                }
                LFS(1, F_2_EC2C);
                return;
            }
        }
        LFS(1, F_2_EC2C);
    } else {
        if (CMPS(R(0), 1) == 0) {
            LFS(1, R(6) + 8);
            LFS(0, F_1_19209EM07_EC30);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, R(5) + 8);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, F_2_EC2C);
                    return;
                }
            }
            LFS(1, R(6) + 8);
            LFS(0, F_0_EC28);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(5) + 8);
                LFS(2, F_1_19209EM07_EC30);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (CR_BIT(ctx, 0)) {
                    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    LFS(0, R(7) + 8);
                    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    FS(31, F(1) / F(0));
                    LFS(0, F_1_EC34);
                    { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                    { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                    { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                    { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                    LFS(3, R(9) + 0);
                    { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                    ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
                    { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    cr_fcmp(ctx, 0, F(3), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, R(9) + 4);
                        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u16(R(4) + 44);
                            R(0) = R(0) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                LFS(0, R(8) + 8);
                                LFS(1, F_M1_EC20);
                                FS(0, F(0) * F(1));
                                STFS(R(8) + 8, 0);
                                LFS(0, R(7) + 8);
                                FS(0, F(0) * F(1));
                                STFS(R(7) + 8, 0);
                                LFS(0, R(9) + 8);
                                FS(0, F(0) + F(2));
                                STFS(R(9) + 8, 0);
                            }
                            R(4) = R(9);
                            R(5) = R(10);
                            BL(0x8028F00Cu, PSMTXMultVec_801C1160);
                            ctx->f[1].u = ctx->f[31].u;
                            return;
                        }
                    }
                    LFS(1, F_2_EC2C);
                    return;
                }
            }
            LFS(1, R(6) + 8);
            LFS(0, F_0_EC28);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(5) + 8);
                LFS(2, F_1_19209EM07_EC30);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (CR_BIT(ctx, 1)) {
                    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    LFS(0, R(7) + 8);
                    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    FS(31, F(1) / F(0));
                    LFS(0, F_1_EC34);
                    { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                    { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                    { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                    { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                    LFS(3, R(9) + 0);
                    { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                    ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
                    { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    cr_fcmp(ctx, 0, F(3), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, R(9) + 4);
                        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u16(R(4) + 44);
                            R(0) = R(0) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                LFS(0, R(8) + 8);
                                LFS(1, F_M1_EC20);
                                FS(0, F(0) * F(1));
                                STFS(R(8) + 8, 0);
                                LFS(0, R(7) + 8);
                                FS(0, F(0) * F(1));
                                STFS(R(7) + 8, 0);
                                LFS(0, R(9) + 8);
                                FS(0, F(0) - F(2));
                                STFS(R(9) + 8, 0);
                            }
                            R(4) = R(9);
                            R(5) = R(10);
                            BL(0x8028F0D4u, PSMTXMultVec_801C1160);
                            ctx->f[1].u = ctx->f[31].u;
                            return;
                        }
                    }
                    LFS(1, F_2_EC2C);
                    return;
                }
            }
            LFS(1, F_2_EC2C);
        } else {
            if (CMPS(R(0), 2) == 0) {
                LFS(1, R(6) + 0);
                LFS(0, F_1_19209EM07_EC30);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, R(5) + 0);
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, F_2_EC2C);
                        return;
                    }
                }
                LFS(1, R(6) + 0);
                LFS(0, F_0_EC28);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, R(5) + 0);
                    LFS(2, F_1_19209EM07_EC30);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        LFS(0, R(7) + 0);
                        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        LFS(0, F_1_EC34);
                        { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                        { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                        { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                        LFS(3, R(9) + 4);
                        { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                        ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
                        { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                        cr_fcmp(ctx, 0, F(3), F(0));
                        if (CR_BIT(ctx, 0)) {
                            LFS(1, R(9) + 8);
                            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(0) = gm_u16(R(4) + 44);
                                R(0) = R(0) & 0x2u;
                                CR0(ctx, R(0));
                                if (!CR_BIT(ctx, 2)) {
                                    LFS(0, R(8) + 0);
                                    LFS(1, F_M1_EC20);
                                    FS(0, F(0) * F(1));
                                    STFS(R(8) + 0, 0);
                                    LFS(0, R(7) + 0);
                                    FS(0, F(0) * F(1));
                                    STFS(R(7) + 0, 0);
                                    LFS(0, R(9) + 0);
                                    FS(0, F(0) + F(2));
                                    STFS(R(9) + 0, 0);
                                }
                                R(4) = R(9);
                                R(5) = R(10);
                                BL(0x8028F1D0u, PSMTXMultVec_801C1160);
                                ctx->f[1].u = ctx->f[31].u;
                                return;
                            }
                        }
                        LFS(1, F_2_EC2C);
                        return;
                    }
                }
                LFS(1, R(6) + 0);
                LFS(0, F_0_EC28);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, R(5) + 0);
                    LFS(2, F_1_19209EM07_EC30);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (CR_BIT(ctx, 1)) {
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        LFS(0, R(7) + 0);
                        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        LFS(0, F_1_EC34);
                        { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                        { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                        { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(3) - F(4)), b_ = frsp(ctx->ps1[3] - ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                        LFS(3, R(9) + 4);
                        { double a_ = frsp(F(1) * F(31) + F(4)), b_ = frsp(ctx->ps1[1] * F(31) + ctx->ps1[4]); F(1) = a_; ctx->ps1[1] = b_; }
                        ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
                        { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                        cr_fcmp(ctx, 0, F(3), F(0));
                        if (CR_BIT(ctx, 0)) {
                            LFS(1, R(9) + 8);
                            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(0) = gm_u16(R(4) + 44);
                                R(0) = R(0) & 0x2u;
                                CR0(ctx, R(0));
                                if (!CR_BIT(ctx, 2)) {
                                    LFS(0, R(8) + 0);
                                    LFS(1, F_M1_EC20);
                                    FS(0, F(0) * F(1));
                                    STFS(R(8) + 0, 0);
                                    LFS(0, R(7) + 0);
                                    FS(0, F(0) * F(1));
                                    STFS(R(7) + 0, 0);
                                    LFS(0, R(9) + 0);
                                    FS(0, F(0) - F(2));
                                    STFS(R(9) + 0, 0);
                                }
                                R(4) = R(9);
                                R(5) = R(10);
                                BL(0x8028F298u, PSMTXMultVec_801C1160);
                                ctx->f[1].u = ctx->f[31].u;
                                return;
                            }
                        }
                        LFS(1, F_2_EC2C);
                        return;
                    }
                }
                LFS(1, F_2_EC2C);
            } else {
                LFS(1, F_2_EC2C);
            }
        }
    }
}

/* 0x8028F2D0: calls PSMTXMultVec; a 32-byte frame */
static void lyef_8f2d0(GM_CTX) {
    I2_FN(0x8028F2D0u);
    R(0) = gm_u8(R(4) + 42);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(6) + 4);
        LFS(0, F_1_19209EM07_EC30);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, R(5) + 4);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, F_2_EC2C);
                return;
            }
        }
        LFS(1, R(6) + 4);
        LFS(0, F_0_EC28);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(5) + 4);
            LFS(3, F_1_19209EM07_EC30);
            cr_fcmp(ctx, 0, F(0), F(3));
            if (CR_BIT(ctx, 0)) {
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(0, R(7) + 4);
                { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                FS(31, F(1) / F(0));
                LFS(0, F_1_EC38);
                { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                LFS(1, R(9) + 0);
                { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                FS(2, F(1) * F(1));
                { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                LFS(1, R(9) + 8);
                FS(1, F(1) * F(1));
                FS(1, F(2) + F(1));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    LFS(1, F_2_EC2C);
                    return;
                } else {
                    R(0) = gm_u16(R(4) + 44);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, R(8) + 4);
                        LFS(1, F_M1_EC20);
                        FS(0, F(0) * F(1));
                        STFS(R(8) + 4, 0);
                        LFS(0, R(7) + 4);
                        FS(0, F(0) * F(1));
                        STFS(R(7) + 4, 0);
                        LFS(0, R(9) + 4);
                        FS(0, F(0) + F(3));
                        STFS(R(9) + 4, 0);
                    }
                    R(4) = R(9);
                    R(5) = R(10);
                    BL(0x8028F3E4u, PSMTXMultVec_801C1160);
                    ctx->f[1].u = ctx->f[31].u;
                    return;
                }
            }
        }
        LFS(1, R(6) + 4);
        LFS(0, F_0_EC28);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(5) + 4);
            LFS(3, F_1_19209EM07_EC30);
            cr_fcmp(ctx, 0, F(0), F(3));
            if (CR_BIT(ctx, 1)) {
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(0, R(7) + 4);
                { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                FS(31, F(1) / F(0));
                LFS(0, F_1_EC38);
                { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                LFS(1, R(9) + 0);
                { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                FS(2, F(1) * F(1));
                { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                LFS(1, R(9) + 8);
                FS(1, F(1) * F(1));
                FS(1, F(2) + F(1));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    LFS(1, F_2_EC2C);
                    return;
                } else {
                    R(0) = gm_u16(R(4) + 44);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, R(8) + 4);
                        LFS(1, F_M1_EC20);
                        FS(0, F(0) * F(1));
                        STFS(R(8) + 4, 0);
                        LFS(0, R(7) + 4);
                        FS(0, F(0) * F(1));
                        STFS(R(7) + 4, 0);
                        LFS(0, R(9) + 4);
                        FS(0, F(0) - F(3));
                        STFS(R(9) + 4, 0);
                    }
                    R(4) = R(9);
                    R(5) = R(10);
                    BL(0x8028F4A8u, PSMTXMultVec_801C1160);
                    ctx->f[1].u = ctx->f[31].u;
                    return;
                }
            }
        }
        LFS(1, F_2_EC2C);
    } else {
        if (CMPS(R(0), 1) == 0) {
            LFS(1, R(6) + 8);
            LFS(0, F_1_19209EM07_EC30);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, R(5) + 8);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, F_2_EC2C);
                    return;
                }
            }
            LFS(1, R(6) + 8);
            LFS(0, F_0_EC28);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(5) + 8);
                LFS(3, F_1_19209EM07_EC30);
                cr_fcmp(ctx, 0, F(0), F(3));
                if (CR_BIT(ctx, 0)) {
                    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    LFS(0, R(7) + 8);
                    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    FS(31, F(1) / F(0));
                    LFS(0, F_1_EC38);
                    { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                    { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                    { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                    { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                    LFS(2, R(9) + 0);
                    LFS(1, R(9) + 4);
                    { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                    FS(2, F(2) * F(2));
                    FS(1, F(1) * F(1));
                    { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                    FS(1, F(2) + F(1));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        LFS(1, F_2_EC2C);
                        return;
                    } else {
                        R(0) = gm_u16(R(4) + 44);
                        R(0) = R(0) & 0x2u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, R(8) + 8);
                            LFS(1, F_M1_EC20);
                            FS(0, F(0) * F(1));
                            STFS(R(8) + 8, 0);
                            LFS(0, R(7) + 8);
                            FS(0, F(0) * F(1));
                            STFS(R(7) + 8, 0);
                            LFS(0, R(9) + 8);
                            FS(0, F(0) + F(3));
                            STFS(R(9) + 8, 0);
                        }
                        R(4) = R(9);
                        R(5) = R(10);
                        BL(0x8028F5A0u, PSMTXMultVec_801C1160);
                        ctx->f[1].u = ctx->f[31].u;
                        return;
                    }
                }
            }
            LFS(1, R(6) + 8);
            LFS(0, F_0_EC28);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(5) + 8);
                LFS(3, F_1_19209EM07_EC30);
                cr_fcmp(ctx, 0, F(0), F(3));
                if (CR_BIT(ctx, 1)) {
                    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    LFS(0, R(7) + 8);
                    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    FS(31, F(1) / F(0));
                    LFS(0, F_1_EC38);
                    { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                    { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                    { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                    { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                    LFS(2, R(9) + 0);
                    LFS(1, R(9) + 4);
                    { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                    FS(2, F(2) * F(2));
                    FS(1, F(1) * F(1));
                    { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                    FS(1, F(2) + F(1));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        LFS(1, F_2_EC2C);
                        return;
                    } else {
                        R(0) = gm_u16(R(4) + 44);
                        R(0) = R(0) & 0x2u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, R(8) + 8);
                            LFS(1, F_M1_EC20);
                            FS(0, F(0) * F(1));
                            STFS(R(8) + 8, 0);
                            LFS(0, R(7) + 8);
                            FS(0, F(0) * F(1));
                            STFS(R(7) + 8, 0);
                            LFS(0, R(9) + 8);
                            FS(0, F(0) - F(3));
                            STFS(R(9) + 8, 0);
                        }
                        R(4) = R(9);
                        R(5) = R(10);
                        BL(0x8028F664u, PSMTXMultVec_801C1160);
                        ctx->f[1].u = ctx->f[31].u;
                        return;
                    }
                }
            }
            LFS(1, F_2_EC2C);
        } else {
            if (CMPS(R(0), 2) == 0) {
                LFS(1, R(6) + 0);
                LFS(0, F_1_19209EM07_EC30);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, R(5) + 0);
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, F_2_EC2C);
                        return;
                    }
                }
                LFS(1, R(6) + 0);
                LFS(0, F_0_EC28);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, R(5) + 0);
                    LFS(3, F_1_19209EM07_EC30);
                    cr_fcmp(ctx, 0, F(0), F(3));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        LFS(0, R(7) + 0);
                        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        LFS(0, F_1_EC38);
                        { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                        { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                        { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                        { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                        LFS(1, R(9) + 4);
                        { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                        FS(2, F(1) * F(1));
                        { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                        LFS(1, R(9) + 8);
                        FS(1, F(1) * F(1));
                        FS(1, F(2) + F(1));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            LFS(1, F_2_EC2C);
                            return;
                        } else {
                            R(0) = gm_u16(R(4) + 44);
                            R(0) = R(0) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                LFS(0, R(8) + 0);
                                LFS(1, F_M1_EC20);
                                FS(0, F(0) * F(1));
                                STFS(R(8) + 0, 0);
                                LFS(0, R(7) + 0);
                                FS(0, F(0) * F(1));
                                STFS(R(7) + 0, 0);
                                LFS(0, R(9) + 0);
                                FS(0, F(0) + F(3));
                                STFS(R(9) + 0, 0);
                            }
                            R(4) = R(9);
                            R(5) = R(10);
                            BL(0x8028F75Cu, PSMTXMultVec_801C1160);
                            ctx->f[1].u = ctx->f[31].u;
                            return;
                        }
                    }
                }
                LFS(1, R(6) + 0);
                LFS(0, F_0_EC28);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, R(5) + 0);
                    LFS(3, F_1_19209EM07_EC30);
                    cr_fcmp(ctx, 0, F(0), F(3));
                    if (CR_BIT(ctx, 1)) {
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        LFS(0, R(7) + 0);
                        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        LFS(0, F_1_EC38);
                        { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                        { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                        { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                        { double a_ = frsp(F(2) - F(5)), b_ = frsp(ctx->ps1[2] - ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                        LFS(1, R(9) + 4);
                        { double a_ = frsp(F(4) * F(31) + F(5)), b_ = frsp(ctx->ps1[4] * F(31) + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
                        FS(2, F(1) * F(1));
                        { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                        LFS(1, R(9) + 8);
                        FS(1, F(1) * F(1));
                        FS(1, F(2) + F(1));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            LFS(1, F_2_EC2C);
                            return;
                        } else {
                            R(0) = gm_u16(R(4) + 44);
                            R(0) = R(0) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                LFS(0, R(8) + 0);
                                LFS(1, F_M1_EC20);
                                FS(0, F(0) * F(1));
                                STFS(R(8) + 0, 0);
                                LFS(0, R(7) + 0);
                                FS(0, F(0) * F(1));
                                STFS(R(7) + 0, 0);
                                LFS(0, R(9) + 0);
                                FS(0, F(0) - F(3));
                                STFS(R(9) + 0, 0);
                            }
                            R(4) = R(9);
                            R(5) = R(10);
                            BL(0x8028F820u, PSMTXMultVec_801C1160);
                            ctx->f[1].u = ctx->f[31].u;
                            return;
                        }
                    }
                }
                LFS(1, F_2_EC2C);
            } else {
                LFS(1, F_2_EC2C);
            }
        }
    }
}

/* 0x8028F860: calls nw4r::math::FrSqrt, PSMTXMultVec, PSMTXInverse; a 240-byte frame */
static void lyef_8f860(GM_CTX) {
    I2_FN(0x8028F860u);
    int brk_8028fe60 = 0;
    do {
        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
        NV_R(27, R(3));
        { uint32_t ea_ = (R(7) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
        NV_R(24, R(4));
        { uint32_t ea_ = (R(6) + 4); psq_l(ctx, base, 7, ea_, 0, 0); }
        { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(7) + 4); psq_l(ctx, base, 6, ea_, 0, 0); }
        { double a_ = frsp(F(3) * F(3)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3]); F(3) = a_; ctx->ps1[3] = b_; }
        LFS(0, R(6) + 8);
        NV_R(25, R(5));
        LFS(2, R(7) + 8);
        { double a_ = frsp(F(0) * F(0) + F(1)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0] + ctx->ps1[1]); F(31) = a_; ctx->ps1[31] = b_; }
        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 4, ea_, 1, 0); }
        { double a_ = frsp(F(2) * F(2) + F(3)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[3]); F(30) = a_; ctx->ps1[30] = b_; }
        { uint32_t ea_ = (R(7) + 0); psq_l(ctx, base, 5, ea_, 1, 0); }
        { double a_ = frsp(F(7) * F(6)), b_ = frsp(ctx->ps1[7] * ctx->ps1[6]); F(7) = a_; ctx->ps1[7] = b_; }
        LFS(2, F_4);
        { double a_ = frsp(F(30) + ctx->ps1[3]), b_ = frsp(ctx->ps1[3]); F(30) = a_; ctx->ps1[30] = b_; }
        LFS(0, F_1_EC24);
        { double a_ = frsp(F(4) * F(5) + F(7)), b_ = frsp(ctx->ps1[4] * ctx->ps1[5] + ctx->ps1[7]); F(6) = a_; ctx->ps1[6] = b_; }
        LFS(5, F_0_EC28);
        { double a_ = frsp(F(31) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(31) = a_; ctx->ps1[31] = b_; }
        LFS(29, F_2_EC2C);
        { double a_ = frsp(F(6) + ctx->ps1[7]), b_ = frsp(ctx->ps1[7]); F(28) = a_; ctx->ps1[28] = b_; }
        NV_R(26, R(6));
        FS(1, F(2) * F(30));
        NV_R(28, R(7));
        FS(0, F(31) - F(0));
        NV_R(29, R(8));
        FS(2, F(2) * F(28));
        NV_R(30, R(9));
        FS(0, F(1) * F(0));
        NV_R(31, R(10));
        FS(1, F(2) * F(28));
        FS(27, F(1) - F(0));
        cr_fcmp(ctx, 0, F(27), F(5));
        if (!CR_BIT(ctx, 0)) {
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[27].u;
                BL(0x8028F94Cu, hle_FrSqrt__Q24nw4r4mathFf);
                FS(5, F(27) * F(1));
            }
            do {
                LFS(0, F_M2);
                LFS(1, F_2_EC2C);
                FS(4, F(0) * F(28));
                LFS(0, F_0_EC28);
                FS(2, F(1) * F(30));
                FS(3, F(4) - F(5));
                FS(1, F(4) + F(5));
                FS(3, F(3) / F(2));
                FS(4, F(1) / F(2));
                cr_fcmp(ctx, 0, F(3), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, F_1_EC34);
                    cr_fcmp(ctx, 0, F(3), F(0));
                    if (CR_BIT(ctx, 0)) {
                        { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        R(0) = gm_u8(R(24) + 42);
                        { double a_ = frsp(F(1) - F(2)), b_ = frsp(ctx->ps1[1] - ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                        { double a_ = frsp(F(0) * F(3) + F(2)), b_ = frsp(ctx->ps1[0] * F(3) + ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                        { double a_ = frsp(F(1) - F(2)), b_ = frsp(ctx->ps1[1] - ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                        { double a_ = frsp(F(0) * F(3) + F(2)), b_ = frsp(ctx->ps1[0] * F(3) + ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                        if (CR_BIT(ctx, 2)) {
                            LFS(1, R(30) + 4);
                            LFS(0, F_M1_19209EM07);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                break;
                            }
                        }
                        if (CMPU(R(0), 0x2u) == 0) {
                            LFS(1, R(30) + 4);
                            LFS(0, F_1_19209EM07_EC30);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 1)) {
                                break;
                            }
                        }
                        ctx->f[29].u = ctx->f[3].u;
                    }
                }
            } while (0);
            do {
                LFS(0, F_0_EC28);
                cr_fcmp(ctx, 0, F(4), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, F_1_EC34);
                    cr_fcmp(ctx, 0, F(4), F(0));
                    if (CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(4), F(29));
                        if (CR_BIT(ctx, 0)) {
                            { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                            R(3) = R(1) + 56;
                            { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                            R(0) = gm_u8(R(24) + 42);
                            { double a_ = frsp(F(1) - F(2)), b_ = frsp(ctx->ps1[1] - ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                            cr_cmp_u(ctx, 0, R(0), 0x1u);
                            { double a_ = frsp(F(0) * F(4) + F(2)), b_ = frsp(ctx->ps1[0] * F(4) + ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                            { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                            { double a_ = frsp(F(1) - F(2)), b_ = frsp(ctx->ps1[1] - ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                            { double a_ = frsp(F(0) * F(4) + F(2)), b_ = frsp(ctx->ps1[0] * F(4) + ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                            if (CR_BIT(ctx, 2)) {
                                LFS(1, R(1) + 60);
                                LFS(0, F_M1_19209EM07);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 0)) {
                                    break;
                                }
                            }
                            if (CMPU(R(0), 0x2u) == 0) {
                                LFS(1, R(1) + 60);
                                LFS(0, F_1_19209EM07_EC30);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 1)) {
                                    break;
                                }
                            }
                            LFS(2, R(1) + 56);
                            ctx->f[29].u = ctx->f[4].u;
                            LFS(1, R(1) + 60);
                            LFS(0, R(1) + 64);
                            STFS(R(30) + 0, 2);
                            STFS(R(30) + 4, 1);
                            STFS(R(30) + 8, 0);
                        }
                    }
                }
            } while (0);
            do {
                R(3) = gm_u8(R(24) + 42);
                R(0) = R(3) + 255;
                R(0) = R(0) & 0xFFu;
                if (CMPU(R(0), 0x1u) <= 0) {
                    LFS(1, R(26) + 4);
                    LFS(0, F_1_19209EM07_EC30);
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, R(25) + 4);
                        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            break;
                        }
                    }
                    LFS(1, R(26) + 4);
                    LFS(0, F_0_EC28);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 1)) {
                        LFS(0, R(25) + 4);
                        LFS(3, F_1_19209EM07_EC30);
                        cr_fcmp(ctx, 0, F(0), F(3));
                        if (CR_BIT(ctx, 0)) {
                            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                            LFS(0, R(28) + 4);
                            { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                            R(3) = R(1) + 44;
                            { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                            FS(30, F(1) / F(0));
                            { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                            cr_fcmp(ctx, 0, F(30), F(29));
                            { double a_ = frsp(F(0) * F(30) + F(4)), b_ = frsp(ctx->ps1[0] * F(30) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                            { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                            { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                            { double a_ = frsp(F(0) * F(30) + F(4)), b_ = frsp(ctx->ps1[0] * F(30) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                            if (!CR_BIT(ctx, 0)) {
                                break;
                            } else {
                                LFS(0, R(1) + 44);
                                LFS(1, R(1) + 52);
                                FS(2, F(0) * F(0));
                                LFS(0, F_1_EC38);
                                FS(1, F(1) * F(1));
                                FS(1, F(2) + F(1));
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (!CR_BIT(ctx, 0)) {
                                    break;
                                } else {
                                    R(0) = gm_u16(R(24) + 44);
                                    LFS(2, R(1) + 44);
                                    LFS(1, R(1) + 48);
                                    R(0) = R(0) & 0x2u;
                                    CR0(ctx, R(0));
                                    LFS(0, R(1) + 52);
                                    STFS(R(30) + 0, 2);
                                    STFS(R(30) + 4, 1);
                                    STFS(R(30) + 8, 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        LFS(0, R(29) + 4);
                                        LFS(1, F_M1_EC20);
                                        FS(0, F(0) * F(1));
                                        STFS(R(29) + 4, 0);
                                        LFS(0, R(28) + 4);
                                        FS(0, F(0) * F(1));
                                        STFS(R(28) + 4, 0);
                                        LFS(0, R(30) + 4);
                                        FS(0, F(0) + F(3));
                                        STFS(R(30) + 4, 0);
                                    }
                                    R(3) = R(27);
                                    R(4) = R(30);
                                    R(5) = R(31);
                                    BL(0x8028FB98u, PSMTXMultVec_801C1160);
                                    ctx->f[1].u = ctx->f[30].u;
                                    brk_8028fe60 = 1;
                                    break;
                                }
                            }
                        }
                    }
                    LFS(1, R(26) + 4);
                    LFS(0, F_0_EC28);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(0, R(25) + 4);
                        LFS(3, F_1_19209EM07_EC30);
                        cr_fcmp(ctx, 0, F(0), F(3));
                        if (CR_BIT(ctx, 1)) {
                            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                            LFS(0, R(28) + 4);
                            { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                            R(3) = R(1) + 32;
                            { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                            FS(30, F(1) / F(0));
                            { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                            cr_fcmp(ctx, 0, F(30), F(29));
                            { double a_ = frsp(F(0) * F(30) + F(4)), b_ = frsp(ctx->ps1[0] * F(30) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                            { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                            { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                            { double a_ = frsp(F(0) * F(30) + F(4)), b_ = frsp(ctx->ps1[0] * F(30) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                            if (CR_BIT(ctx, 0)) {
                                LFS(0, R(1) + 32);
                                LFS(1, R(1) + 40);
                                FS(2, F(0) * F(0));
                                LFS(0, F_1_EC38);
                                FS(1, F(1) * F(1));
                                FS(1, F(2) + F(1));
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 0)) {
                                    R(0) = gm_u16(R(24) + 44);
                                    LFS(2, R(1) + 32);
                                    LFS(1, R(1) + 36);
                                    R(0) = R(0) & 0x2u;
                                    CR0(ctx, R(0));
                                    LFS(0, R(1) + 40);
                                    STFS(R(30) + 0, 2);
                                    STFS(R(30) + 4, 1);
                                    STFS(R(30) + 8, 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        LFS(0, R(29) + 4);
                                        LFS(1, F_M1_EC20);
                                        FS(0, F(0) * F(1));
                                        STFS(R(29) + 4, 0);
                                        LFS(0, R(28) + 4);
                                        FS(0, F(0) * F(1));
                                        STFS(R(28) + 4, 0);
                                        LFS(0, R(30) + 4);
                                        FS(0, F(0) - F(3));
                                        STFS(R(30) + 4, 0);
                                    }
                                    R(3) = R(27);
                                    R(4) = R(30);
                                    R(5) = R(31);
                                    BL(0x8028FC7Cu, PSMTXMultVec_801C1160);
                                    ctx->f[1].u = ctx->f[30].u;
                                    brk_8028fe60 = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
            } while (0);
            if (brk_8028fe60) break;
            if (brk_8028fe60) break;
            LFS(0, F_2_EC2C);
            cr_fcmp(ctx, 0, F(29), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = gm_u16(R(24) + 44);
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, R(30) + 8);
                    LFS(0, F_1_EC24);
                    FS(1, F(1) * F(1));
                    LFS(4, F_0_EC28);
                    FS(28, F(0) - F(1));
                    cr_fcmp(ctx, 0, F(28), F(4));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        ctx->f[1].u = ctx->f[28].u;
                        BL(0x8028FCC8u, hle_FrSqrt__Q24nw4r4mathFf);
                        FS(4, F(28) * F(1));
                    }
                    LFS(0, F_1_19209EM07_EC30);
                    cr_fcmp(ctx, 0, F(4), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        LFS(1, F_1_EC24);
                        LFS(5, F_0_EC28);
                    } else {
                        LFS(0, R(30) + 0);
                        LFS(1, R(30) + 4);
                        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                        FS(1, F(1) / F(4));
                        FS(5, F(0) / F(4));
                    }
                    STFS(R(1) + 72, 1);
                    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    R(3) = R(1) + 72;
                    LFS(2, F_0_EC28);
                    LFS(1, R(30) + 0);
                    R(4) = R(3);
                    STFS(R(1) + 76, 1);
                    LFS(3, R(30) + 8);
                    FS(1, F(3) * F(5));
                    STFS(R(1) + 84, 2);
                    FS(0, F(0) * F(3));
                    STFS(R(1) + 80, 1);
                    STFS(R(1) + 88, 5);
                    LFS(1, R(30) + 4);
                    STFS(R(1) + 92, 1);
                    STFS(R(1) + 96, 0);
                    STFS(R(1) + 100, 2);
                    STFS(R(1) + 104, 2);
                    STFS(R(1) + 108, 3);
                    STFS(R(1) + 112, 4);
                    STFS(R(1) + 116, 2);
                    BL(0x8028FD50u, PSMTXInverse_801C07A0);
                    R(4) = R(28);
                    R(3) = R(1) + 72;
                    R(5) = R(1) + 20;
                    BL(0x8028FD60u, PSMTXMultVec_801C1160);
                    LFS(0, R(1) + 24);
                    NV_R(26, R(1) + 8);
                    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    R(4) = R(29);
                    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    R(3) = R(1) + 72;
                    { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                    R(5) = R(1) + 20;
                    { uint32_t ea_ = (R(26) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                    { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { uint32_t ea_ = (R(26) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    { double a_ = frsp(F(3) - F(0)), b_ = frsp(ctx->ps1[3] - ctx->ps1[0]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                    { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = frsp(F(3) - F(1)), b_ = frsp(ctx->ps1[3] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    { double a_ = frsp(F(3) - F(0)), b_ = frsp(ctx->ps1[3] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    BL(0x8028FDBCu, PSMTXMultVec_801C1160);
                    LFS(1, R(1) + 24);
                    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    LFS(0, F_1_EC24);
                    { double a_ = frsp(F(3) * F(1)), b_ = frsp(ctx->ps1[3] * F(1)); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                    { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                    cr_fcmp(ctx, 0, F(31), F(0));
                    { uint32_t ea_ = (R(26) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = frsp(F(3) * F(1)), b_ = frsp(ctx->ps1[3] * F(1)); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { uint32_t ea_ = (R(26) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                    { double a_ = frsp(F(4) - F(0)), b_ = frsp(ctx->ps1[4] - ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(29) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                    { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                    { double a_ = frsp(F(4) - F(2)), b_ = frsp(ctx->ps1[4] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    { double a_ = frsp(F(3) - F(0)), b_ = frsp(ctx->ps1[3] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(1) - F(2)), b_ = frsp(ctx->ps1[1] - ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    if (!CR_BIT(ctx, 1)) {
                        LFS(0, F_0_99999);
                        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    } else {
                        LFS(0, F_1_00001);
                        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    }
                }
                R(3) = R(27);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x8028FE5Cu, PSMTXMultVec_801C1160);
            }
            ctx->f[1].u = ctx->f[29].u;
        } else {
            ctx->f[1].u = ctx->f[29].u;
        }
    } while (0);
    brk_8028fe60 = 0;
    R(11) = R(1) + 160;
    BL(0x8028FE90u, __restore_gpr_entry_802DCDB4);
}

/* 0x8028FEA0: calls nw4r::math::FrSqrt, PSMTXMultVec, PSVECNormalize; a 192-byte frame */
static void lyef_8fea0(GM_CTX) {
    I2_FN(0x8028FEA0u);
    int brk_80290648 = 0;
    do {
        LFS(3, R(6) + 0);
        NV_R(27, R(3));
        LFS(0, R(7) + 0);
        NV_R(24, R(4));
        LFS(7, R(6) + 8);
        FS(8, F(3) * F(3));
        LFS(1, R(7) + 8);
        FS(6, F(0) * F(0));
        FS(5, F(7) * F(7));
        LFS(2, F_4);
        FS(4, F(1) * F(1));
        FS(3, F(3) * F(0));
        LFS(0, F_1_EC24);
        FS(29, F(8) + F(5));
        FS(1, F(7) * F(1));
        LFS(5, F_0_EC28);
        FS(31, F(6) + F(4));
        FS(0, F(29) - F(0));
        LFS(30, F_2_EC2C);
        FS(28, F(3) + F(1));
        FS(1, F(2) * F(31));
        NV_R(25, R(5));
        NV_R(26, R(6));
        FS(2, F(2) * F(28));
        NV_R(28, R(7));
        FS(0, F(1) * F(0));
        NV_R(29, R(8));
        NV_R(30, R(9));
        FS(1, F(2) * F(28));
        NV_R(31, R(10));
        FS(27, F(1) - F(0));
        cr_fcmp(ctx, 0, F(27), F(5));
        if (!CR_BIT(ctx, 0)) {
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                ctx->f[1].u = ctx->f[27].u;
                BL(0x8028FF7Cu, hle_FrSqrt__Q24nw4r4mathFf);
                FS(5, F(27) * F(1));
            }
            LFS(0, F_M2);
            LFS(1, F_2_EC2C);
            FS(4, F(0) * F(28));
            LFS(0, F_0_EC28);
            FS(2, F(1) * F(31));
            FS(3, F(4) - F(5));
            FS(1, F(4) + F(5));
            FS(4, F(3) / F(2));
            FS(5, F(1) / F(2));
            cr_fcmp(ctx, 0, F(4), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, F_1_EC34);
                cr_fcmp(ctx, 0, F(4), F(0));
                if (CR_BIT(ctx, 0)) {
                    { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                    { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                    { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                    { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
                    LFS(2, R(30) + 4);
                    { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
                    ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
                    { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    cr_fcmp(ctx, 0, F(2), F(0));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[30].u = ctx->f[4].u;
                    }
                }
            }
            LFS(0, F_0_EC28);
            cr_fcmp(ctx, 0, F(5), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, F_1_EC34);
                cr_fcmp(ctx, 0, F(5), F(0));
                if (CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(5), F(30));
                    if (CR_BIT(ctx, 0)) {
                        { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                        R(3) = R(1) + 68;
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        { double a_ = frsp(F(1) * F(5) + F(3)), b_ = frsp(ctx->ps1[1] * F(5) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
                        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
                        LFS(2, R(1) + 72);
                        { double a_ = frsp(F(1) * F(5) + F(3)), b_ = frsp(ctx->ps1[1] * F(5) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
                        ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
                        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (CR_BIT(ctx, 0)) {
                            LFS(2, R(1) + 68);
                            ctx->f[30].u = ctx->f[5].u;
                            LFS(1, R(1) + 72);
                            LFS(0, R(1) + 76);
                            STFS(R(30) + 0, 2);
                            STFS(R(30) + 4, 1);
                            STFS(R(30) + 8, 0);
                        }
                    }
                }
            }
            do {
                LFS(4, F_1_EC24);
                LFS(0, R(26) + 4);
                LFS(1, F_1_19209EM07_EC30);
                FS(0, F(0) - F(4));
                ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, R(25) + 4);
                    FS(0, F(0) - F(4));
                    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (CR_BIT(ctx, 0)) {
                        break;
                    }
                }
                LFS(2, R(26) + 4);
                cr_fcmp(ctx, 0, F(2), F(4));
                if (CR_BIT(ctx, 1)) {
                    LFS(3, F_1_19209EM07_EC30);
                    LFS(1, R(25) + 4);
                    FS(0, F(3) + F(4));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        FS(1, F(4) - F(2));
                        LFS(0, R(28) + 4);
                        { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                        R(3) = R(1) + 56;
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        cr_fcmp(ctx, 0, F(31), F(30));
                        { double a_ = frsp(F(0) * F(31) + F(4)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                        { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { double a_ = frsp(F(0) * F(31) + F(4)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                        if (!CR_BIT(ctx, 0)) {
                            break;
                        } else {
                            LFS(0, R(1) + 56);
                            LFS(1, R(1) + 64);
                            FS(2, F(0) * F(0));
                            LFS(0, F_1_EC38);
                            FS(1, F(1) * F(1));
                            FS(1, F(2) + F(1));
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (!CR_BIT(ctx, 0)) {
                                break;
                            } else {
                                R(0) = gm_u16(R(24) + 44);
                                LFS(2, R(1) + 56);
                                LFS(1, R(1) + 60);
                                R(0) = R(0) & 0x2u;
                                CR0(ctx, R(0));
                                LFS(0, R(1) + 64);
                                STFS(R(30) + 0, 2);
                                STFS(R(30) + 4, 1);
                                STFS(R(30) + 8, 0);
                                if (!CR_BIT(ctx, 2)) {
                                    LFS(0, R(29) + 4);
                                    LFS(1, F_M1_EC20);
                                    FS(0, F(0) * F(1));
                                    STFS(R(29) + 4, 0);
                                    LFS(0, R(28) + 4);
                                    FS(0, F(0) * F(1));
                                    STFS(R(28) + 4, 0);
                                    LFS(0, R(30) + 4);
                                    FS(0, F(0) + F(3));
                                    STFS(R(30) + 4, 0);
                                }
                                R(3) = R(27);
                                R(4) = R(30);
                                R(5) = R(31);
                                BL(0x80290178u, PSMTXMultVec_801C1160);
                                ctx->f[1].u = ctx->f[31].u;
                                brk_80290648 = 1;
                                break;
                            }
                        }
                    }
                }
                LFS(2, R(26) + 4);
                cr_fcmp(ctx, 0, F(2), F(4));
                if (CR_BIT(ctx, 0)) {
                    LFS(3, F_1_19209EM07_EC30);
                    LFS(1, R(25) + 4);
                    FS(0, F(3) + F(4));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 1)) {
                        FS(1, F(4) - F(2));
                        LFS(0, R(28) + 4);
                        { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                        R(3) = R(1) + 44;
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        cr_fcmp(ctx, 0, F(31), F(30));
                        { double a_ = frsp(F(0) * F(31) + F(4)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                        { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { double a_ = frsp(F(0) * F(31) + F(4)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                        if (CR_BIT(ctx, 0)) {
                            LFS(0, R(1) + 44);
                            LFS(1, R(1) + 52);
                            FS(2, F(0) * F(0));
                            LFS(0, F_1_EC38);
                            FS(1, F(1) * F(1));
                            FS(1, F(2) + F(1));
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(0) = gm_u16(R(24) + 44);
                                LFS(2, R(1) + 44);
                                LFS(1, R(1) + 48);
                                R(0) = R(0) & 0x2u;
                                CR0(ctx, R(0));
                                LFS(0, R(1) + 52);
                                STFS(R(30) + 0, 2);
                                STFS(R(30) + 4, 1);
                                STFS(R(30) + 8, 0);
                                if (!CR_BIT(ctx, 2)) {
                                    LFS(0, R(29) + 4);
                                    LFS(1, F_M1_EC20);
                                    FS(0, F(0) * F(1));
                                    STFS(R(29) + 4, 0);
                                    LFS(0, R(28) + 4);
                                    FS(0, F(0) * F(1));
                                    STFS(R(28) + 4, 0);
                                    LFS(0, R(30) + 4);
                                    FS(0, F(0) - F(3));
                                    STFS(R(30) + 4, 0);
                                }
                                R(3) = R(27);
                                R(4) = R(30);
                                R(5) = R(31);
                                BL(0x8029025Cu, PSMTXMultVec_801C1160);
                                ctx->f[1].u = ctx->f[31].u;
                                brk_80290648 = 1;
                                break;
                            }
                        }
                    }
                }
            } while (0);
            if (brk_80290648) break;
            if (brk_80290648) break;
            do {
                LFS(4, F_M1_EC20);
                LFS(0, R(26) + 4);
                LFS(1, F_1_19209EM07_EC30);
                FS(0, F(0) - F(4));
                ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, R(25) + 4);
                    FS(0, F(0) - F(4));
                    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (CR_BIT(ctx, 0)) {
                        break;
                    }
                }
                LFS(2, R(26) + 4);
                cr_fcmp(ctx, 0, F(2), F(4));
                if (CR_BIT(ctx, 1)) {
                    LFS(3, F_1_19209EM07_EC30);
                    LFS(1, R(25) + 4);
                    FS(0, F(3) + F(4));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        FS(1, F(4) - F(2));
                        LFS(0, R(28) + 4);
                        { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                        R(3) = R(1) + 32;
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        cr_fcmp(ctx, 0, F(31), F(30));
                        { double a_ = frsp(F(0) * F(31) + F(4)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                        { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { double a_ = frsp(F(0) * F(31) + F(4)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                        if (!CR_BIT(ctx, 0)) {
                            break;
                        } else {
                            LFS(0, R(1) + 32);
                            LFS(1, R(1) + 40);
                            FS(2, F(0) * F(0));
                            LFS(0, F_1_EC38);
                            FS(1, F(1) * F(1));
                            FS(1, F(2) + F(1));
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (!CR_BIT(ctx, 0)) {
                                break;
                            } else {
                                R(0) = gm_u16(R(24) + 44);
                                LFS(2, R(1) + 32);
                                LFS(1, R(1) + 36);
                                R(0) = R(0) & 0x2u;
                                CR0(ctx, R(0));
                                LFS(0, R(1) + 40);
                                STFS(R(30) + 0, 2);
                                STFS(R(30) + 4, 1);
                                STFS(R(30) + 8, 0);
                                if (!CR_BIT(ctx, 2)) {
                                    LFS(0, R(29) + 4);
                                    LFS(1, F_M1_EC20);
                                    FS(0, F(0) * F(1));
                                    STFS(R(29) + 4, 0);
                                    LFS(0, R(28) + 4);
                                    FS(0, F(0) * F(1));
                                    STFS(R(28) + 4, 0);
                                    LFS(0, R(30) + 4);
                                    FS(0, F(0) + F(3));
                                    STFS(R(30) + 4, 0);
                                }
                                R(3) = R(27);
                                R(4) = R(30);
                                R(5) = R(31);
                                BL(0x80290370u, PSMTXMultVec_801C1160);
                                ctx->f[1].u = ctx->f[31].u;
                                brk_80290648 = 1;
                                break;
                            }
                        }
                    }
                }
                LFS(2, R(26) + 4);
                cr_fcmp(ctx, 0, F(2), F(4));
                if (CR_BIT(ctx, 0)) {
                    LFS(3, F_1_19209EM07_EC30);
                    LFS(1, R(25) + 4);
                    FS(0, F(3) + F(4));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 1)) {
                        FS(1, F(4) - F(2));
                        LFS(0, R(28) + 4);
                        { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                        R(3) = R(1) + 20;
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        FS(31, F(1) / F(0));
                        { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        cr_fcmp(ctx, 0, F(31), F(30));
                        { double a_ = frsp(F(0) * F(31) + F(4)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(26) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                        { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { double a_ = frsp(F(0) * F(31) + F(4)), b_ = frsp(ctx->ps1[0] * F(31) + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                        if (CR_BIT(ctx, 0)) {
                            LFS(0, R(1) + 20);
                            LFS(1, R(1) + 28);
                            FS(2, F(0) * F(0));
                            LFS(0, F_1_EC38);
                            FS(1, F(1) * F(1));
                            FS(1, F(2) + F(1));
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                R(0) = gm_u16(R(24) + 44);
                                LFS(2, R(1) + 20);
                                LFS(1, R(1) + 24);
                                R(0) = R(0) & 0x2u;
                                CR0(ctx, R(0));
                                LFS(0, R(1) + 28);
                                STFS(R(30) + 0, 2);
                                STFS(R(30) + 4, 1);
                                STFS(R(30) + 8, 0);
                                if (!CR_BIT(ctx, 2)) {
                                    LFS(0, R(29) + 4);
                                    LFS(1, F_M1_EC20);
                                    FS(0, F(0) * F(1));
                                    STFS(R(29) + 4, 0);
                                    LFS(0, R(28) + 4);
                                    FS(0, F(0) * F(1));
                                    STFS(R(28) + 4, 0);
                                    LFS(0, R(30) + 4);
                                    FS(0, F(0) - F(3));
                                    STFS(R(30) + 4, 0);
                                }
                                R(3) = R(27);
                                R(4) = R(30);
                                R(5) = R(31);
                                BL(0x80290454u, PSMTXMultVec_801C1160);
                                ctx->f[1].u = ctx->f[31].u;
                                brk_80290648 = 1;
                                break;
                            }
                        }
                    }
                }
            } while (0);
            if (brk_80290648) break;
            if (brk_80290648) break;
            LFS(0, F_2_EC2C);
            cr_fcmp(ctx, 0, F(30), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = gm_u16(R(24) + 44);
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, R(28) + 0);
                    LFS(1, R(28) + 8);
                    FS(2, F(0) * F(0));
                    LFS(0, F_0_EC28);
                    FS(1, F(1) * F(1));
                    FS(1, F(2) + F(1));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        BL(0x802904A0u, hle_FrSqrt__Q24nw4r4mathFf);
                    }
                    LFS(0, R(28) + 0);
                    R(3) = R(1) + 8;
                    LFS(4, R(30) + 0);
                    R(4) = R(3);
                    LFS(1, R(28) + 8);
                    LFS(2, R(30) + 8);
                    FS(3, F(0) * F(4));
                    LFS(0, F_0_EC28);
                    FS(1, F(1) * F(2));
                    STFS(R(1) + 8, 4);
                    STFS(R(1) + 12, 0);
                    FS(27, F(3) + F(1));
                    STFS(R(1) + 16, 2);
                    BL(0x802904D8u, PSVECNormalize_801C1470);
                    R(3) = R(1) + 8;
                    LFS(0, F_0_EC28);
                    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = frsp(F(2) * F(27)), b_ = frsp(ctx->ps1[2] * F(27)); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                    { double a_ = frsp(F(2) * F(27)), b_ = frsp(ctx->ps1[2] * F(27)); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                    { double a_ = frsp(F(1) - F(2)), b_ = frsp(ctx->ps1[1] - ctx->ps1[2]); F(3) = a_; ctx->ps1[3] = b_; }
                    { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                    { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
                    { double a_ = F(3), b_ = ctx->ps1[3]; F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                    { double a_ = frsp(F(1) - F(2)), b_ = frsp(ctx->ps1[1] - ctx->ps1[2]); F(3) = a_; ctx->ps1[3] = b_; }
                    { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 3, ea_, 1, 0); }
                    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                    { double a_ = frsp(F(4) - F(1)), b_ = frsp(ctx->ps1[4] - ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                    { double a_ = frsp(F(3) - F(1)), b_ = frsp(ctx->ps1[3] - ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                    { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    LFS(2, R(29) + 0);
                    LFS(1, R(29) + 8);
                    FS(2, F(2) * F(2));
                    FS(1, F(1) * F(1));
                    FS(1, F(2) + F(1));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        BL(0x8029055Cu, hle_FrSqrt__Q24nw4r4mathFf);
                    }
                    LFS(0, R(29) + 0);
                    R(3) = R(1) + 8;
                    LFS(4, R(30) + 0);
                    R(4) = R(3);
                    LFS(1, R(29) + 8);
                    LFS(2, R(30) + 8);
                    FS(3, F(0) * F(4));
                    LFS(0, F_0_EC28);
                    FS(1, F(1) * F(2));
                    STFS(R(1) + 8, 4);
                    STFS(R(1) + 12, 0);
                    FS(31, F(3) + F(1));
                    STFS(R(1) + 16, 2);
                    BL(0x80290594u, PSVECNormalize_801C1470);
                    R(3) = R(1) + 8;
                    LFS(0, F_1_EC24);
                    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                    cr_fcmp(ctx, 0, F(29), F(0));
                    { double a_ = frsp(F(1) * F(31)), b_ = frsp(ctx->ps1[1] * F(31)); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(1) * F(31)), b_ = frsp(ctx->ps1[1] * F(31)); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                    { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(29) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                    { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = F(2), b_ = ctx->ps1[2]; F(3) = a_; ctx->ps1[3] = b_; }
                    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(3) - F(0)), b_ = frsp(ctx->ps1[3] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                    { double a_ = frsp(F(2) - F(0)), b_ = frsp(ctx->ps1[2] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    if (!CR_BIT(ctx, 1)) {
                        LFS(0, F_0_99999);
                        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    } else {
                        LFS(0, F_1_00001);
                        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                    }
                }
                R(3) = R(27);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x80290644u, PSMTXMultVec_801C1160);
            }
            ctx->f[1].u = ctx->f[30].u;
        } else {
            ctx->f[1].u = ctx->f[30].u;
        }
    } while (0);
    brk_80290648 = 0;
    R(11) = R(1) + 112;
    BL(0x80290678u, __restore_gpr_entry_802DCDB4);
}

/* 0x80290690: calls PSMTXMultVec; a 160-byte frame */
static void lyef_90690(GM_CTX) {
    I2_FN(0x80290690u);
    LFS(1, F_1_EC24);
    LFS(0, R(6) + 0);
    FS(2, F(1) - F(0));
    LFS(0, F_0_EC28);
    LFS(31, F_2_EC2C);
    ctx->f[30].u = ctx->f[31].u;
    ctx->f[29].u = ctx->f[31].u;
    ctx->f[28].u = ctx->f[31].u;
    ctx->f[27].u = ctx->f[31].u;
    ctx->f[26].u = ctx->f[31].u;
    ctx->f[25].u = ctx->f[31].u;
    NV_R(31, R(9));
    NV_R(30, R(8));
    NV_R(29, R(7));
    NV_R(28, R(4));
    LFS(1, R(7) + 0);
    FS(4, F(2) / F(1));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, F_1_EC34);
        cr_fcmp(ctx, 0, F(4), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(4) = R(1) + 8;
            { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
            { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            LFS(2, R(1) + 12);
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
            { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 16);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    ctx->f[30].u = ctx->f[4].u;
                    cr_fcmp(ctx, 0, F(4), F(31));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[31].u = ctx->f[4].u;
                    }
                }
            }
        }
    }
    LFS(2, F_M1_EC20);
    LFS(0, R(6) + 0);
    LFS(1, R(7) + 0);
    FS(2, F(2) - F(0));
    LFS(0, F_0_EC28);
    FS(4, F(2) / F(1));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, F_1_EC34);
        cr_fcmp(ctx, 0, F(4), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(4) = R(1) + 8;
            { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
            { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            LFS(2, R(1) + 12);
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
            { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 16);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    ctx->f[29].u = ctx->f[4].u;
                    cr_fcmp(ctx, 0, F(4), F(31));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[31].u = ctx->f[4].u;
                    }
                }
            }
        }
    }
    LFS(2, F_1_EC24);
    LFS(0, R(6) + 4);
    LFS(1, R(7) + 4);
    FS(2, F(2) - F(0));
    LFS(0, F_0_EC28);
    FS(4, F(2) / F(1));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, F_1_EC34);
        cr_fcmp(ctx, 0, F(4), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(4) = R(1) + 8;
            { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
            { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            LFS(2, R(1) + 8);
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
            { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 16);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    ctx->f[28].u = ctx->f[4].u;
                    cr_fcmp(ctx, 0, F(4), F(31));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[31].u = ctx->f[4].u;
                    }
                }
            }
        }
    }
    LFS(2, F_M1_EC20);
    LFS(0, R(6) + 4);
    LFS(1, R(7) + 4);
    FS(2, F(2) - F(0));
    LFS(0, F_0_EC28);
    FS(4, F(2) / F(1));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, F_1_EC34);
        cr_fcmp(ctx, 0, F(4), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(4) = R(1) + 8;
            { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
            { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            LFS(2, R(1) + 8);
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
            { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 16);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    ctx->f[27].u = ctx->f[4].u;
                    cr_fcmp(ctx, 0, F(4), F(31));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[31].u = ctx->f[4].u;
                    }
                }
            }
        }
    }
    LFS(2, F_1_EC24);
    LFS(0, R(6) + 8);
    LFS(1, R(7) + 8);
    FS(2, F(2) - F(0));
    LFS(0, F_0_EC28);
    FS(4, F(2) / F(1));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, F_1_EC34);
        cr_fcmp(ctx, 0, F(4), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(4) = R(1) + 8;
            { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
            { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            LFS(2, R(1) + 8);
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
            { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 12);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    ctx->f[26].u = ctx->f[4].u;
                    cr_fcmp(ctx, 0, F(4), F(31));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[31].u = ctx->f[4].u;
                    }
                }
            }
        }
    }
    LFS(2, F_M1_EC20);
    LFS(0, R(6) + 8);
    LFS(1, R(7) + 8);
    FS(2, F(2) - F(0));
    LFS(0, F_0_EC28);
    FS(4, F(2) / F(1));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, F_1_EC34);
        cr_fcmp(ctx, 0, F(4), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
            R(4) = R(1) + 8;
            { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
            { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(2) - F(3)), b_ = frsp(ctx->ps1[2] - ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            LFS(2, R(1) + 8);
            { double a_ = frsp(F(1) * F(4) + F(3)), b_ = frsp(ctx->ps1[1] * F(4) + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
            ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
            { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(1) + 12);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    ctx->f[25].u = ctx->f[4].u;
                    cr_fcmp(ctx, 0, F(4), F(31));
                    if (CR_BIT(ctx, 0)) {
                        ctx->f[31].u = ctx->f[4].u;
                    }
                }
            }
        }
    }
    LFS(1, F_2_EC2C);
    cr_fcmp(ctx, 0, F(1), F(31));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(5) + 0);
        R(4) = R(31);
        LFS(5, R(6) + 0);
        LFS(2, R(5) + 4);
        FS(4, F(0) - F(5));
        LFS(3, R(6) + 4);
        LFS(0, R(5) + 8);
        R(5) = R(10);
        LFS(1, R(6) + 8);
        FS(2, F(2) - F(3));
        FS(0, F(0) - F(1));
        FS(4, F(31) * F(4));
        FS(2, F(31) * F(2));
        FS(0, F(31) * F(0));
        FS(4, F(5) + F(4));
        FS(2, F(3) + F(2));
        FS(0, F(1) + F(0));
        STFS(R(9) + 0, 4);
        STFS(R(9) + 4, 2);
        STFS(R(9) + 8, 0);
        BL(0x80290AECu, PSMTXMultVec_801C1160);
        R(0) = gm_u16(R(28) + 44);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            do {
                FS(1, F(30) - F(31));
                LFS(0, F_1_19209EM07_EC30);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    FS(1, F(29) - F(31));
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        break;
                    }
                }
                LFS(0, R(30) + 0);
                LFS(1, F_M1_EC20);
                FS(0, F(0) * F(1));
                STFS(R(30) + 0, 0);
                LFS(0, R(29) + 0);
                FS(0, F(0) * F(1));
                STFS(R(29) + 0, 0);
            } while (0);
            do {
                FS(1, F(28) - F(31));
                LFS(0, F_1_19209EM07_EC30);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    FS(1, F(27) - F(31));
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        break;
                    }
                }
                LFS(0, R(30) + 4);
                LFS(1, F_M1_EC20);
                FS(0, F(0) * F(1));
                STFS(R(30) + 4, 0);
                LFS(0, R(29) + 4);
                FS(0, F(0) * F(1));
                STFS(R(29) + 4, 0);
            } while (0);
            do {
                FS(1, F(26) - F(31));
                LFS(0, F_1_19209EM07_EC30);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    FS(1, F(25) - F(31));
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        break;
                    }
                }
                LFS(0, R(30) + 8);
                LFS(1, F_M1_EC20);
                FS(0, F(0) * F(1));
                STFS(R(30) + 8, 0);
                LFS(0, R(29) + 8);
                FS(0, F(0) * F(1));
                STFS(R(29) + 8, 0);
            } while (0);
            FS(1, F(30) - F(31));
            LFS(0, F_1_19209EM07_EC30);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_1_EC24);
                STFS(R(31) + 0, 0);
            }
            FS(1, F(29) - F(31));
            LFS(0, F_1_19209EM07_EC30);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_M1_EC20);
                STFS(R(31) + 0, 0);
            }
            FS(1, F(28) - F(31));
            LFS(0, F_1_19209EM07_EC30);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_1_EC24);
                STFS(R(31) + 4, 0);
            }
            FS(1, F(27) - F(31));
            LFS(0, F_1_19209EM07_EC30);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_M1_EC20);
                STFS(R(31) + 4, 0);
            }
            FS(1, F(26) - F(31));
            LFS(0, F_1_19209EM07_EC30);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_1_EC24);
                STFS(R(31) + 8, 0);
            }
            FS(1, F(25) - F(31));
            LFS(0, F_1_19209EM07_EC30);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_M1_EC20);
                STFS(R(31) + 8, 0);
            }
        }
        ctx->f[1].u = ctx->f[31].u;
    }
}

/* 0x80290CF0: calls fn_8028E7E0, fn_8028E6F0, fn_8028E5E0, fn_8028E430, fn_8028E310, fn_8028E510,
 * fn_8028E890, fn_8028ED30, fn_8028F2D0, fn_80290690, fn_8028F860, fn_8028FEA0, PSMTXMultVec,
 * fn_80296DD0, fn_80296F50; a 112-byte frame */
static void lyef_90cf0(GM_CTX) {
    I2_FN(0x80290CF0u);
    R(0) = gm_u8(R(5) + 41);
    NV_R(25, R(4));
    NV_R(29, gm_u32(R(1) + 120));
    NV_R(24, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(22, gm_u32(R(1) + 124));
    NV_R(30, gm_u32(R(1) + 128));
    NV_R(26, R(5));
    NV_R(31, gm_u32(R(1) + 132));
    NV_R(27, R(6));
    NV_R(23, gm_u32(R(1) + 136));
    NV_R(28, R(7));
    R(4) = gm_u8(R(5) + 42);
    NV_R(19, R(8));
    NV_R(20, R(9));
    NV_R(21, R(10));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(20);
        BL(0x80290D84u, hle_fn_8028E7E0);
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(20);
            BL(0x80290D90u, hle_fn_8028E6F0);
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(3) = R(20);
                BL(0x80290D9Cu, hle_fn_8028E5E0);
            } else {
                if (CMPS(R(0), 3) == 0) {
                    R(3) = R(20);
                    BL(0x80290DA8u, hle_fn_8028E430);
                } else {
                    if (CMPS(R(0), 4) == 0) {
                        R(3) = R(20);
                        BL(0x80290DB4u, hle_fn_8028E310);
                    } else {
                        if (CMPS(R(0), 5) == 0) {
                            R(3) = R(20);
                            BL(0x80290DC0u, hle_fn_8028E510);
                        }
                    }
                }
            }
        }
    }
    { uint32_t ea_ = (R(20) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
    R(7) = R(1) + 20;
    { uint32_t ea_ = (R(19) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
    LFS(31, F_2_EC2C);
    { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(7) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (R(20) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(19) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
    { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(7) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    R(0) = gm_u8(R(26) + 41);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(24);
        R(4) = R(26);
        R(5) = R(20);
        R(6) = R(19);
        R(8) = R(21);
        R(9) = R(22);
        R(10) = R(30);
        BL(0x80290E40u, hle_fn_8028E890);
        ctx->f[31].u = ctx->f[1].u;
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(24);
            R(4) = R(26);
            R(5) = R(20);
            R(6) = R(19);
            R(8) = R(21);
            R(9) = R(22);
            R(10) = R(30);
            BL(0x80290E68u, hle_fn_8028ED30);
            ctx->f[31].u = ctx->f[1].u;
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(3) = R(24);
                R(4) = R(26);
                R(5) = R(20);
                R(6) = R(19);
                R(8) = R(21);
                R(9) = R(22);
                R(10) = R(30);
                BL(0x80290E90u, hle_fn_8028F2D0);
                ctx->f[31].u = ctx->f[1].u;
            } else {
                if (CMPS(R(0), 3) == 0) {
                    R(3) = R(24);
                    R(4) = R(26);
                    R(5) = R(20);
                    R(6) = R(19);
                    R(8) = R(21);
                    R(9) = R(22);
                    R(10) = R(30);
                    BL(0x80290EB8u, hle_fn_80290690);
                    ctx->f[31].u = ctx->f[1].u;
                } else {
                    if (CMPS(R(0), 4) == 0) {
                        R(3) = R(24);
                        R(4) = R(26);
                        R(5) = R(20);
                        R(6) = R(19);
                        R(8) = R(21);
                        R(9) = R(22);
                        R(10) = R(30);
                        BL(0x80290EE0u, hle_fn_8028F860);
                        ctx->f[31].u = ctx->f[1].u;
                    } else {
                        if (CMPS(R(0), 5) == 0) {
                            R(3) = R(24);
                            R(4) = R(26);
                            R(5) = R(20);
                            R(6) = R(19);
                            R(8) = R(21);
                            R(9) = R(22);
                            R(10) = R(30);
                            BL(0x80290F08u, hle_fn_8028FEA0);
                            ctx->f[31].u = ctx->f[1].u;
                        }
                    }
                }
            }
        }
    }
    LFS(0, F_1_5);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (!CR_BIT(ctx, 1)) {
        do {
            R(3) = gm_u16(R(26) + 44);
            R(0) = R(3) & 0x2u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x8u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(25);
                    R(4) = R(21);
                    R(5) = R(23);
                    BL(0x80291010u, PSMTXMultVec_801C1160);
                    R(3) = R(24);
                    R(4) = R(20);
                    R(5) = R(31);
                    BL(0x80291020u, PSMTXMultVec_801C1160);
                    break;
                }
            }
            R(3) = R(25);
            R(4) = R(21);
            R(5) = R(23);
            BL(0x80290F44u, PSMTXMultVec_801C1160);
            LFS(2, R(23) + 0);
            NV_R(24, R(1) + 8);
            LFS(1, R(26) + 48);
            R(6) = R(1) + 20;
            LFS(0, F_1_EC24);
            R(3) = R(25);
            FS(1, F(2) * F(1));
            R(4) = R(24);
            FS(2, F(0) - F(31));
            R(5) = R(24);
            STFS(R(23) + 0, 1);
            LFS(1, R(23) + 4);
            LFS(0, R(26) + 52);
            FS(0, F(1) * F(0));
            STFS(R(23) + 4, 0);
            LFS(1, R(23) + 8);
            LFS(0, R(26) + 56);
            FS(0, F(1) * F(0));
            STFS(R(23) + 8, 0);
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(1) * F(2)), b_ = frsp(ctx->ps1[1] * F(2)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
            { uint32_t ea_ = (R(24) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(1) * F(2)), b_ = frsp(ctx->ps1[1] * F(2)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(24) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
            BL(0x80290FACu, PSMTXMultVec_801C1160);
            LFS(1, R(1) + 8);
            LFS(0, R(26) + 48);
            LFS(2, R(1) + 12);
            FS(0, F(1) * F(0));
            LFS(1, R(1) + 16);
            STFS(R(1) + 8, 0);
            LFS(0, R(26) + 52);
            FS(0, F(2) * F(0));
            STFS(R(1) + 12, 0);
            LFS(0, R(26) + 56);
            { uint32_t ea_ = (R(24) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            FS(0, F(1) * F(0));
            STFS(R(1) + 16, 0);
            { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(0) + F(2)), b_ = frsp(ctx->ps1[0] + ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(31) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
            { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
            { uint32_t ea_ = (R(24) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { double a_ = frsp(F(0) + F(2)), b_ = frsp(ctx->ps1[0] + ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(31) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
        } while (0);
        R(0) = gm_u16(R(26) + 44);
        R(0) = R(0) & 0x40u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(29) + 0, R(0));
            LFS(0, R(30) + 0);
            STFS(R(31) + 0, 0);
            LFS(0, R(30) + 4);
            STFS(R(31) + 4, 0);
            LFS(0, R(30) + 8);
            STFS(R(31) + 8, 0);
        }
        R(0) = gm_u16(R(26) + 44);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(27), 0) != 0) {
                R(3) = gm_u32(R(28) + 200);
                R(5) = R(28);
                R(7) = gm_u16(R(28) + 226);
                R(6) = R(27);
                R(3) = gm_u32(R(3) + 32);
                R(8) = R(30);
                R(4) = R(26) + 60;
                R(9) = 0;
                R(3) = gm_u32(R(3) + 188);
                R(3) = gm_u32(R(3) + 32);
                R(3) = R(3) + 16;
                BL(0x80291090u, hle_fn_80296DD0);
            }
        }
        R(0) = gm_u16(R(26) + 44);
        R(0) = R(0) & 0x20u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(27), 0) != 0) {
                R(3) = gm_u32(R(28) + 200);
                R(5) = R(28);
                R(7) = gm_u16(R(28) + 226);
                R(6) = R(27);
                R(3) = gm_u32(R(3) + 32);
                R(8) = R(30);
                R(4) = R(26) + 60;
                R(9) = 0;
                R(3) = gm_u32(R(3) + 188);
                R(3) = gm_u32(R(3) + 32);
                R(3) = R(3) + 16;
                BL(0x802910D4u, hle_fn_80296F50);
            }
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 96;
    BL(0x802910E8u, __restore_gpr_entry_802DCDA0);
}

/* 0x80291100: calls PSMTXIdentity, fn_802965B0, fn_802963B0, PSMTXConcat, PSMTXTransApply,
 * PSMTXInverse, PSMTXMultVec, fn_8028E7E0, fn_8028E6F0, fn_8028E5E0, fn_8028E430, fn_8028E310,
 * fn_8028E510, fn_802960F0, fn_80296DD0, fn_80296F50, fn_801C1650, fn_80290CF0; a 464-byte frame */
static void lyef_91100(GM_CTX) {
    I2_FN(0x80291100u);
    int brk_80291978 = 0;
    int brk_802918bc = 0;
    NV_R(28, gm_u32(R(1) + 472));
    NV_R(23, R(3));
    NV_R(29, gm_u32(R(1) + 476));
    NV_R(30, R(4));
    NV_R(24, R(5));
    NV_R(25, R(6));
    NV_R(22, R(7));
    NV_R(21, R(8));
    NV_R(26, R(9));
    NV_R(27, R(10));
    R(3) = R(1) + 336;
    BL(0x80291154u, PSMTXIdentity_801C04D0);
    R(3) = R(1) + 336;
    R(4) = R(30);
    R(5) = R(3);
    BL(0x80291164u, hle_fn_802965B0);
    LFS(1, R(30) + 12);
    R(3) = R(1) + 288;
    LFS(2, R(30) + 16);
    LFS(3, R(30) + 20);
    BL(0x80291178u, hle_fn_802963B0);
    R(4) = R(1) + 336;
    R(3) = R(1) + 288;
    R(5) = R(4);
    BL(0x80291188u, PSMTXConcat_801C0540);
    R(3) = R(1) + 336;
    LFS(1, R(30) + 24);
    LFS(2, R(30) + 28);
    R(4) = R(3);
    LFS(3, R(30) + 32);
    BL(0x802911A0u, PSMTXTransApply_801C0C10);
    R(0) = gm_u16(R(24) + 44);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(22) + 44);
        R(3) = R(1) + 336;
        LFS(2, R(22) + 28);
        R(4) = R(3);
        LFS(1, R(22) + 12);
        STFS(R(1) + 128, 1);
        STFS(R(1) + 132, 2);
        STFS(R(1) + 136, 3);
        BL(0x802911D0u, PSMTXTransApply_801C0C10);
    }
    R(4) = R(1) + 336;
    R(3) = R(21);
    R(5) = R(4);
    BL(0x802911E0u, PSMTXConcat_801C0540);
    R(12) = gm_u32(R(1) + 348);
    R(3) = R(1) + 336;
    R(8) = gm_u32(R(1) + 364);
    R(4) = R(1) + 192;
    R(0) = gm_u32(R(1) + 380);
    NV_R(30, gm_u32(R(1) + 336));
    NV_R(22, gm_u32(R(1) + 340));
    NV_R(21, gm_u32(R(1) + 344));
    R(11) = gm_u32(R(1) + 352);
    R(10) = gm_u32(R(1) + 356);
    R(9) = gm_u32(R(1) + 360);
    R(7) = gm_u32(R(1) + 368);
    R(6) = gm_u32(R(1) + 372);
    R(5) = gm_u32(R(1) + 376);
    gm_set_u32(R(1) + 252, R(12));
    LFS(0, F_0_EC28);
    gm_set_u32(R(1) + 268, R(8));
    gm_set_u32(R(1) + 284, R(0));
    gm_set_u32(R(1) + 240, R(30));
    gm_set_u32(R(1) + 244, R(22));
    gm_set_u32(R(1) + 248, R(21));
    gm_set_u32(R(1) + 256, R(11));
    gm_set_u32(R(1) + 260, R(10));
    gm_set_u32(R(1) + 264, R(9));
    gm_set_u32(R(1) + 272, R(7));
    gm_set_u32(R(1) + 276, R(6));
    gm_set_u32(R(1) + 280, R(5));
    STFS(R(1) + 252, 0);
    STFS(R(1) + 268, 0);
    STFS(R(1) + 284, 0);
    BL(0x8029125Cu, PSMTXInverse_801C07A0);
    NV_R(22, gm_u32(R(1) + 204));
    R(4) = R(26);
    R(9) = gm_u32(R(1) + 220);
    R(3) = R(1) + 192;
    R(0) = gm_u32(R(1) + 236);
    R(5) = R(1) + 116;
    NV_R(21, gm_u32(R(1) + 192));
    NV_R(31, gm_u32(R(1) + 196));
    NV_R(30, gm_u32(R(1) + 200));
    R(12) = gm_u32(R(1) + 208);
    R(11) = gm_u32(R(1) + 212);
    R(10) = gm_u32(R(1) + 216);
    R(8) = gm_u32(R(1) + 224);
    R(7) = gm_u32(R(1) + 228);
    R(6) = gm_u32(R(1) + 232);
    gm_set_u32(R(1) + 156, R(22));
    LFS(0, F_0_EC28);
    gm_set_u32(R(1) + 172, R(9));
    gm_set_u32(R(1) + 188, R(0));
    gm_set_u32(R(1) + 144, R(21));
    gm_set_u32(R(1) + 148, R(31));
    gm_set_u32(R(1) + 152, R(30));
    gm_set_u32(R(1) + 160, R(12));
    gm_set_u32(R(1) + 164, R(11));
    gm_set_u32(R(1) + 168, R(10));
    gm_set_u32(R(1) + 176, R(8));
    gm_set_u32(R(1) + 180, R(7));
    gm_set_u32(R(1) + 184, R(6));
    STFS(R(1) + 156, 0);
    STFS(R(1) + 172, 0);
    STFS(R(1) + 188, 0);
    BL(0x802912DCu, PSMTXMultVec_801C1160);
    R(0) = gm_u8(R(24) + 41);
    R(4) = gm_u8(R(24) + 42);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(1) + 116;
        BL(0x80291320u, hle_fn_8028E7E0);
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(1) + 116;
            BL(0x8029132Cu, hle_fn_8028E6F0);
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(3) = R(1) + 116;
                BL(0x80291338u, hle_fn_8028E5E0);
            } else {
                if (CMPS(R(0), 3) == 0) {
                    R(3) = R(1) + 116;
                    BL(0x80291344u, hle_fn_8028E430);
                } else {
                    if (CMPS(R(0), 4) == 0) {
                        R(3) = R(1) + 116;
                        BL(0x80291350u, hle_fn_8028E310);
                    } else {
                        if (CMPS(R(0), 5) == 0) {
                            R(3) = R(1) + 116;
                            BL(0x8029135Cu, hle_fn_8028E510);
                        } else {
                            R(3) = 1;
                        }
                    }
                }
            }
        }
    }
    NV_R(30, gm_u8(R(23) + 157));
    NV_R(31, R(3) & 0xFFu);
    gm_set_u8(R(23) + 157, R(3));
    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    R(0) = gm_u8(R(24) + 40);
    { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
    LFS(0, R(28) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    { double a_ = frsp(F(0) * F(0) + F(2)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(24) + 36);
        FS(0, F(0) * F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(28);
            R(4) = R(28);
            BL(0x802913B8u, hle_fn_802960F0);
            LFS(0, R(24) + 36);
            { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            { double a_ = frsp(F(1) * F(0)), b_ = frsp(ctx->ps1[1] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
            { double a_ = frsp(F(1) * F(0)), b_ = frsp(ctx->ps1[1] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
        }
    } else {
        if (CMPS(R(0), 2) == 0) {
            LFS(0, R(24) + 36);
            FS(0, F(0) * F(0));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = 1;
                gm_set_u8(R(29) + 0, R(0));
            }
        }
    }
    do {
        R(0) = gm_u8(R(29) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u16(R(23) + 220);
            R(0) = gm_u16(R(24) + 46);
            if (CMPU(R(3), R(0)) >= 0) {
                R(3) = gm_u16(R(24) + 44);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(24) + 43);
                    if (CMPU(R(0), 0x1u) == 0) {
                        if (CMPU(R(31), 0x2u) != 0) {
                            R(3) = 1;
                            break;
                        }
                    } else {
                        if (CMPU(R(0), 0x2u) != 0) {
                            LFS(1, R(27) + 0);
                            R(4) = R(1) + 104;
                            LFS(0, R(28) + 0);
                            R(5) = R(4);
                            LFS(3, R(23) + 196);
                            R(3) = R(1) + 192;
                            FS(1, F(1) + F(0));
                            LFS(0, R(26) + 0);
                            FS(1, F(3) * F(1));
                            FS(0, F(0) + F(1));
                            STFS(R(1) + 104, 0);
                            LFS(2, R(27) + 4);
                            LFS(1, R(28) + 4);
                            LFS(0, R(26) + 4);
                            FS(1, F(2) + F(1));
                            FS(1, F(3) * F(1));
                            FS(0, F(0) + F(1));
                            STFS(R(1) + 108, 0);
                            LFS(2, R(27) + 8);
                            LFS(1, R(28) + 8);
                            LFS(0, R(26) + 8);
                            FS(1, F(2) + F(1));
                            FS(1, F(3) * F(1));
                            FS(0, F(0) + F(1));
                            STFS(R(1) + 112, 0);
                            BL(0x80291678u, PSMTXMultVec_801C1160);
                            R(4) = R(28);
                            R(3) = R(1) + 144;
                            R(5) = R(1) + 92;
                            BL(0x80291688u, PSMTXMultVec_801C1160);
                            LFS(30, F_0_EC28);
                            NV_R(22, R(1) + 80);
                            LFS(31, F_1_42109EM14);
                            NV_R(28, R(1) + 68);
                            NV_R(27, R(1) + 56);
                            NV_R(26, R(1) + 44);
                            NV_R(21, 0);
                            for (;;) {
                                STFS(R(1) + 80, 30);
                                R(3) = R(1) + 116;
                                R(4) = R(1) + 104;
                                STFS(R(1) + 84, 30);
                                STFS(R(1) + 88, 30);
                                STFS(R(1) + 68, 30);
                                STFS(R(1) + 72, 30);
                                STFS(R(1) + 76, 30);
                                STFS(R(1) + 56, 30);
                                STFS(R(1) + 60, 30);
                                STFS(R(1) + 64, 30);
                                STFS(R(1) + 44, 30);
                                STFS(R(1) + 48, 30);
                                STFS(R(1) + 52, 30);
                                BL(0x802916E0u, fn_801C1650);
                                cr_fcmp(ctx, 0, F(1), F(31));
                                if (!CR_BIT(ctx, 0)) {
                                    R(3) = gm_u32(R(1) + 92);
                                    R(5) = R(24);
                                    R(9) = gm_u32(R(1) + 96);
                                    R(6) = R(25);
                                    R(0) = gm_u32(R(1) + 100);
                                    R(7) = R(23);
                                    gm_set_u32(R(1) + 32, R(3));
                                    R(3) = R(1) + 336;
                                    R(4) = R(1) + 240;
                                    R(8) = R(1) + 116;
                                    gm_set_u32(R(1) + 36, R(9));
                                    R(9) = R(1) + 104;
                                    R(10) = R(1) + 32;
                                    gm_set_u32(R(1) + 40, R(0));
                                    gm_set_u32(R(1) + 8, R(29));
                                    gm_set_u32(R(1) + 12, R(22));
                                    gm_set_u32(R(1) + 16, R(28));
                                    gm_set_u32(R(1) + 20, R(27));
                                    gm_set_u32(R(1) + 24, R(26));
                                    BL(0x80291740u, hle_fn_80290CF0);
                                } else {
                                    R(3) = 0;
                                }
                                if (CMPS(R(3), 0) == 0) {
                                    if (CMPS(R(21), 0) != 0) {
                                        R(0) = gm_u8(R(24) + 40);
                                        if (CMPS(R(0), 1) == 0) {
                                            R(3) = R(23) + 160;
                                            LFS(0, R(24) + 36);
                                            { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                                            LFS(1, R(23) + 168);
                                            FS(0, F(0) * F(0));
                                            { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
                                            { double a_ = frsp(F(1) * F(1) + F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                                            { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                                            cr_fcmp(ctx, 0, F(1), F(0));
                                            if (CR_BIT(ctx, 1)) {
                                                R(4) = R(3);
                                                BL(0x8029190Cu, hle_fn_802960F0);
                                                LFS(0, R(24) + 36);
                                                { uint32_t ea_ = (R(23) + 160); psq_l(ctx, base, 2, ea_, 0, 0); }
                                                { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                                                { uint32_t ea_ = (R(23) + 168); psq_l(ctx, base, 2, ea_, 1, 0); }
                                                { uint32_t ea_ = (R(23) + 160); psq_st(ctx, base, 1, ea_, 0, 0); }
                                                { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                                                { uint32_t ea_ = (R(23) + 168); psq_st(ctx, base, 1, ea_, 1, 0); }
                                            }
                                        } else {
                                            if (CMPS(R(0), 2) == 0) {
                                                { uint32_t ea_ = (R(23) + 160); psq_l(ctx, base, 2, ea_, 0, 0); }
                                                LFS(0, R(24) + 36);
                                                { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
                                                LFS(1, R(23) + 168);
                                                FS(0, F(0) * F(0));
                                                { double a_ = frsp(F(1) * F(1) + F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                                                { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                                                cr_fcmp(ctx, 0, F(1), F(0));
                                                if (CR_BIT(ctx, 1)) {
                                                    R(0) = 1;
                                                    gm_set_u8(R(29) + 0, R(0));
                                                }
                                            }
                                        }
                                        R(3) = 0;
                                        brk_80291978 = 1;
                                        break;
                                    } else {
                                        do {
                                            R(3) = gm_u16(R(23) + 220);
                                            R(0) = gm_u16(R(24) + 46);
                                            if (CMPU(R(3), R(0)) > 0) {
                                                do {
                                                    if (CMPU(R(30), 0x2u) == 0) {
                                                        if (CMPU(R(31), 0x3u) == 0) {
                                                            break;
                                                        } else {
                                                            if (CMPU(R(31), 0x1u) == 0) {
                                                                break;
                                                            }
                                                        }
                                                    }
                                                    if (CMPU(R(30), 0x3u) != 0) {
                                                        brk_802918bc = 1;
                                                        break;
                                                    } else {
                                                        R(0) = R(31) + 255;
                                                        R(0) = R(0) & 0xFFu;
                                                        if (CMPU(R(0), 0x1u) > 0) {
                                                            brk_802918bc = 1;
                                                            break;
                                                        }
                                                    }
                                                } while (0);
                                                if (brk_802918bc) break;
                                                if (brk_802918bc) break;
                                                R(0) = gm_u16(R(24) + 44);
                                                R(0) = R(0) & 0x40u;
                                                CR0(ctx, R(0));
                                                if (!CR_BIT(ctx, 2)) {
                                                    R(0) = 1;
                                                    gm_set_u8(R(29) + 0, R(0));
                                                }
                                                R(0) = gm_u16(R(24) + 44);
                                                R(0) = R(0) & 0x10u;
                                                CR0(ctx, R(0));
                                                if (!CR_BIT(ctx, 2)) {
                                                    if (CMPS(R(25), 0) != 0) {
                                                        R(3) = gm_u32(R(23) + 200);
                                                        R(5) = R(23);
                                                        R(7) = gm_u16(R(23) + 226);
                                                        R(6) = R(25);
                                                        R(3) = gm_u32(R(3) + 32);
                                                        R(4) = R(24) + 60;
                                                        R(8) = 0;
                                                        R(9) = 0;
                                                        R(3) = gm_u32(R(3) + 188);
                                                        R(3) = gm_u32(R(3) + 32);
                                                        R(3) = R(3) + 16;
                                                        BL(0x80291878u, hle_fn_80296DD0);
                                                    }
                                                }
                                                R(0) = gm_u16(R(24) + 44);
                                                R(0) = R(0) & 0x20u;
                                                CR0(ctx, R(0));
                                                if (!CR_BIT(ctx, 2)) {
                                                    if (CMPS(R(25), 0) != 0) {
                                                        R(3) = gm_u32(R(23) + 200);
                                                        R(5) = R(23);
                                                        R(7) = gm_u16(R(23) + 226);
                                                        R(6) = R(25);
                                                        R(3) = gm_u32(R(3) + 32);
                                                        R(4) = R(24) + 60;
                                                        R(8) = 0;
                                                        R(9) = 0;
                                                        R(3) = gm_u32(R(3) + 188);
                                                        R(3) = gm_u32(R(3) + 32);
                                                        R(3) = R(3) + 16;
                                                        BL(0x802918BCu, hle_fn_80296F50);
                                                    }
                                                }
                                            }
                                        } while (0);
                                        brk_802918bc = 0;
                                        R(3) = 1;
                                        brk_80291978 = 1;
                                        break;
                                    }
                                } else {
                                    LFS(0, R(1) + 56);
                                    STFS(R(23) + 172, 0);
                                    R(0) = gm_u8(R(23) + 157);
                                    LFS(0, R(1) + 60);
                                    STFS(R(23) + 176, 0);
                                    R(0) = R(0) | 0x80u;
                                    LFS(0, R(1) + 64);
                                    STFS(R(23) + 180, 0);
                                    LFS(0, R(1) + 44);
                                    STFS(R(23) + 160, 0);
                                    LFS(0, R(1) + 48);
                                    STFS(R(23) + 164, 0);
                                    LFS(0, R(1) + 52);
                                    STFS(R(23) + 168, 0);
                                    gm_set_u8(R(23) + 157, R(0));
                                    R(0) = gm_u8(R(29) + 0);
                                    if (CMPS(R(0), 0) == 0) {
                                        LFS(2, R(1) + 80);
                                        R(3) = R(1) + 192;
                                        LFS(1, R(1) + 84);
                                        R(4) = R(1) + 56;
                                        LFS(0, R(1) + 88);
                                        R(5) = R(1) + 104;
                                        STFS(R(1) + 116, 2);
                                        NV_R(31, 1);
                                        STFS(R(1) + 120, 1);
                                        STFS(R(1) + 124, 0);
                                        BL(0x802917C4u, PSMTXMultVec_801C1160);
                                        R(3) = R(1) + 144;
                                        R(4) = R(1) + 44;
                                        R(5) = R(1) + 92;
                                        BL(0x802917D4u, PSMTXMultVec_801C1160);
                                        NV_R(21, R(21) + 1);
                                        if (CMPS(R(21), 5) < 0) {
                                            GM_LOOP();
                                        } else {
                                            R(0) = 1;
                                            gm_set_u8(R(29) + 0, R(0));
                                            R(3) = 0;
                                            brk_80291978 = 1;
                                            break;
                                        }
                                    } else {
                                        R(3) = 0;
                                        brk_80291978 = 1;
                                        break;
                                    }
                                }
                            }
                            if (brk_80291978) break;
                            if (brk_80291978) break;
                            if (brk_80291978) break;
                            if (brk_80291978) break;
                        }
                    }
                    if (CMPU(R(0), 0x2u) == 0) {
                        if (CMPU(R(31), 0x3u) != 0) {
                            R(3) = 1;
                            break;
                        }
                    }
                    R(0) = R(3) & 0x8u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        LFS(1, R(27) + 0);
                        LFS(0, R(24) + 48);
                        LFS(2, R(27) + 4);
                        FS(0, F(1) * F(0));
                        LFS(1, R(27) + 8);
                        STFS(R(27) + 0, 0);
                        LFS(0, R(24) + 52);
                        FS(0, F(2) * F(0));
                        STFS(R(27) + 4, 0);
                        LFS(0, R(24) + 56);
                        FS(0, F(1) * F(0));
                        STFS(R(27) + 8, 0);
                        LFS(1, R(28) + 0);
                        LFS(0, R(24) + 48);
                        FS(0, F(1) * F(0));
                        STFS(R(28) + 0, 0);
                        LFS(1, R(28) + 4);
                        LFS(0, R(24) + 52);
                        FS(0, F(1) * F(0));
                        STFS(R(28) + 4, 0);
                        LFS(1, R(28) + 8);
                        LFS(0, R(24) + 56);
                        FS(0, F(1) * F(0));
                        STFS(R(28) + 8, 0);
                        R(0) = gm_u8(R(24) + 40);
                        if (CMPS(R(0), 1) == 0) {
                            { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                            LFS(0, R(24) + 36);
                            { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
                            LFS(1, R(28) + 8);
                            FS(0, F(0) * F(0));
                            { double a_ = frsp(F(1) * F(1) + F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                            { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 1)) {
                                R(3) = R(28);
                                R(4) = R(28);
                                BL(0x80291520u, hle_fn_802960F0);
                                LFS(0, R(24) + 36);
                                { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                                { double a_ = frsp(F(1) * F(0)), b_ = frsp(ctx->ps1[1] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                                { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
                                { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                                { double a_ = frsp(F(1) * F(0)), b_ = frsp(ctx->ps1[1] * F(0)); F(1) = a_; ctx->ps1[1] = b_; }
                                { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
                            }
                        } else {
                            if (CMPS(R(0), 2) == 0) {
                                { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                                LFS(0, R(24) + 36);
                                { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
                                LFS(1, R(28) + 8);
                                FS(0, F(0) * F(0));
                                { double a_ = frsp(F(1) * F(1) + F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                                { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 1)) {
                                    R(0) = 1;
                                    gm_set_u8(R(29) + 0, R(0));
                                }
                            }
                        }
                    }
                    R(0) = gm_u16(R(24) + 44);
                    R(0) = R(0) & 0x40u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = 1;
                        gm_set_u8(R(29) + 0, R(0));
                    }
                    R(0) = gm_u16(R(24) + 44);
                    R(0) = R(0) & 0x10u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(25), 0) != 0) {
                            R(3) = gm_u32(R(23) + 200);
                            R(5) = R(23);
                            R(7) = gm_u16(R(23) + 226);
                            R(6) = R(25);
                            R(3) = gm_u32(R(3) + 32);
                            R(4) = R(24) + 60;
                            R(8) = 0;
                            R(9) = 0;
                            R(3) = gm_u32(R(3) + 188);
                            R(3) = gm_u32(R(3) + 32);
                            R(3) = R(3) + 16;
                            BL(0x802915C4u, hle_fn_80296DD0);
                        }
                    }
                    R(0) = gm_u16(R(24) + 44);
                    R(0) = R(0) & 0x20u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(25), 0) != 0) {
                            R(3) = gm_u32(R(23) + 200);
                            R(5) = R(23);
                            R(7) = gm_u16(R(23) + 226);
                            R(6) = R(25);
                            R(3) = gm_u32(R(3) + 32);
                            R(4) = R(24) + 60;
                            R(8) = 0;
                            R(9) = 0;
                            R(3) = gm_u32(R(3) + 188);
                            R(3) = gm_u32(R(3) + 32);
                            R(3) = R(3) + 16;
                            BL(0x80291608u, hle_fn_80296F50);
                        }
                    }
                    R(3) = 1;
                } else {
                    R(3) = 1;
                }
            } else {
                R(3) = 1;
            }
        } else {
            R(3) = 1;
        }
    } while (0);
    brk_80291978 = 0;
    R(11) = R(1) + 432;
    BL(0x80291990u, __restore_gpr_entry_802DCDA8);
}

/* ================================================================== nw4r::ef::Particle (by use) */

/* 0x802919B0: calls __dl__FPv; a 16-byte frame */
static void lyef_919b0(GM_CTX) {
    I2_FN(0x802919B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802919D8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x802925D0: calls nw4r::math::SinFIdx; a 48-byte frame */
static void lyef_925d0(GM_CTX) {
    I2_FN(0x802925D0u);
    R(4) = gm_u32(R(3) + 200);
    NV_R(31, gm_u32(R(4) + 36));
    R(9) = gm_u8(R(31) + 269);
    if (CMPS(R(9), 0) != 0) {
        R(8) = gm_u16(R(31) + 270);
        R(5) = GM_HA(D_14A4299B);
        R(0) = gm_u8(R(31) + 272);
        R(7) = D_14A4299B;
        R(6) = gm_u8(R(3) + 153);
        R(4) = 0x10000u;
        R(5) = (int32_t)R(0) * (int32_t)R(8);
        R(0) = R(4) - 1;
        R(4) = (uint32_t)(int8_t)R(6);
        R(4) = (int32_t)R(5) * (int32_t)R(4);
        R(4) = ((int64_t)(int32_t)R(7) * (int32_t)R(4)) >> 32;
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFu) != 0; R(4) = (uint32_t)(v_ >> 10); }
        R(5) = rotl32(R(4), 1) & 0x1u;
        R(4) = R(4) + R(5);
        R(4) = R(8) + R(4);
        if (CMPU(R(4), 0xFFFFu) <= 0) {
            R(0) = R(4) & 0xFFFFu;
        }
        R(3) = gm_u16(R(3) + 220);
        R(4) = R(0) & 0xFFFFu;
        cr_cmp_s(ctx, 0, (int32_t)R(9), 1);
        R(5) = 0;
        R(3) = R(3) - 1;
        R(0) = divw((int32_t)R(3), (int32_t)R(4));
        R(0) = (int32_t)R(0) * (int32_t)R(4);
        R(0) = R(3) - R(0);
        R(6) = R(0) & 0xFFFFu;
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(6), 1) & 0x1FFFEu;
            if (CMPS(R(0), R(4)) > 0) {
                R(5) = gm_u8(R(31) + 273);
                R(0) = (int32_t)R(5) * (int32_t)R(6);
                R(3) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                R(3) = R(3) - R(5);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = (uint32_t)-(int32_t)R(0);
                R(0) = divw((int32_t)R(0), (int32_t)R(4));
                R(3) = R(3) + R(0);
                R(0) = R(3) + 128;
                R(5) = (uint32_t)(int16_t)R(0);
            } else {
                R(3) = gm_u8(R(31) + 273);
                R(0) = rotl32(R(6), 2) & 0x3FFFCu;
                R(0) = (int32_t)R(3) * (int32_t)R(0);
                { uint32_t a_ = R(3); R(3) = 0x80u - a_; ctx->xer_ca = 0x80u >= a_; }
                R(0) = divw((int32_t)R(0), (int32_t)R(4));
                R(0) = R(3) + R(0);
                R(5) = (uint32_t)(int16_t)R(0);
            }
        } else {
            if (CMPS(R(9), 2) == 0) {
                R(3) = gm_u8(R(31) + 273);
                R(0) = (int32_t)R(3) * (int32_t)R(6);
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(0) = (uint32_t)-(int32_t)R(0);
                R(0) = divw((int32_t)R(0), (int32_t)R(4));
                R(3) = R(3) + R(0);
                R(0) = R(3) + 128;
                R(5) = (uint32_t)(int16_t)R(0);
            } else {
                if (CMPS(R(9), 3) == 0) {
                    R(3) = gm_u8(R(31) + 273);
                    R(0) = rotl32(R(6), 1) & 0x1FFFEu;
                    R(0) = (int32_t)R(3) * (int32_t)R(0);
                    { uint32_t a_ = R(3); R(3) = 0x80u - a_; ctx->xer_ca = 0x80u >= a_; }
                    R(0) = divw((int32_t)R(0), (int32_t)R(4));
                    R(0) = R(3) + R(0);
                    R(5) = (uint32_t)(int16_t)R(0);
                } else {
                    if (CMPS(R(9), 4) == 0) {
                        R(0) = rotl32(R(6), 1) & 0x1FFFEu;
                        if (CMPS(R(0), R(4)) > 0) {
                            R(0) = gm_u8(R(31) + 273);
                            { uint32_t a_ = R(0); R(0) = 0x80u - a_; ctx->xer_ca = 0x80u >= a_; }
                            R(5) = (uint32_t)(int16_t)R(0);
                        } else {
                            R(3) = gm_u8(R(31) + 273);
                            R(0) = R(3) + 128;
                            R(5) = (uint32_t)(int16_t)R(0);
                        }
                    } else {
                        if (CMPS(R(9), 5) == 0) {
                            NV_R(30, 0x43300000u);
                            gm_set_u32(R(1) + 12, R(6));
                            { uint32_t ea_ = D_I2F_UNSIGNED_EC78; ctx->f[4].u = ld64(base, ea_); }
                            gm_set_u32(R(1) + 8, R(30));
                            LFS(2, F_6_28319_ECA4);
                            { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                            gm_set_u32(R(1) + 20, R(4));
                            FS(3, F(0) - F(4));
                            LFS(0, F_40_7437_ECA0);
                            gm_set_u32(R(1) + 16, R(30));
                            { uint32_t ea_ = (R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
                            FS(2, F(2) * F(3));
                            FS(1, F(1) - F(4));
                            FS(1, F(2) / F(1));
                            FS(1, F(0) * F(1));
                            BL(0x8029279Cu, hle_SinFIdx__Q24nw4r4mathFf);
                            R(0) = gm_u8(R(31) + 273);
                            gm_set_u32(R(1) + 28, R(0));
                            { uint32_t ea_ = D_I2F_UNSIGNED_EC78; ctx->f[3].u = ld64(base, ea_); }
                            gm_set_u32(R(1) + 24, R(30));
                            LFS(0, F_128);
                            { uint32_t ea_ = (R(1) + 24); ctx->f[2].u = ld64(base, ea_); }
                            FS(2, F(2) - F(3));
                            FS(1, F(2) * F(1));
                            FS(0, F(0) + F(1));
                            ctx->f[0].u = fctiw_bits(F(0), 1);
                            { uint32_t ea_ = (R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                            R(5) = gm_u32(R(1) + 36);
                        }
                    }
                }
            }
        }
        R(0) = (uint32_t)(int16_t)R(5);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(5) = 0;
        }
        R(0) = (uint32_t)(int16_t)R(5);
        if (CMPS(R(0), 255) > 0) {
            R(5) = 255;
        }
        R(3) = R(5) & 0xFFu;
    } else {
        R(3) = 255;
    }
}

/* ================================================================== nw4r::ef::ParticleManager (by use) */

/* 0x80292B20: calls __dl__FPv; a 16-byte frame */
static void lyef_92b20(GM_CTX) {
    I2_FN(0x80292B20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80292B48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* ================================================================== nw4r::ef's matrix / vector utilities (by use) */

/* 0x80295970: calls fn_802960F0, PSVECCrossProduct; a 64-byte frame */
static void lyef_95970(GM_CTX) {
    I2_FN(0x80295970u);
    LFS(2, R(3) + 0);
    LFS(1, R(3) + 16);
    NV_R(31, R(4));
    LFS(0, R(3) + 32);
    NV_R(30, R(3));
    R(3) = R(1) + 32;
    STFS(R(1) + 32, 2);
    R(4) = R(3);
    STFS(R(1) + 36, 1);
    STFS(R(1) + 40, 0);
    BL(0x802959B0u, hle_fn_802960F0);
    if (CMPS(R(3), 0) == 0) {
        LFS(0, F_1_ECFC);
        STFS(R(1) + 32, 0);
    }
    LFS(2, R(30) + 4);
    R(3) = R(1) + 20;
    LFS(1, R(30) + 20);
    R(4) = R(3);
    LFS(0, R(30) + 36);
    STFS(R(1) + 20, 2);
    STFS(R(1) + 24, 1);
    STFS(R(1) + 28, 0);
    BL(0x802959E4u, hle_fn_802960F0);
    if (CMPS(R(3), 0) == 0) {
        LFS(0, F_1_ECFC);
        STFS(R(1) + 24, 0);
    }
    R(3) = R(1) + 32;
    R(4) = R(1) + 20;
    R(5) = R(1) + 8;
    BL(0x80295A04u, PSVECCrossProduct_801C1530);
    R(3) = R(1) + 8;
    R(4) = R(1) + 32;
    R(5) = R(1) + 20;
    BL(0x80295A14u, PSVECCrossProduct_801C1530);
    LFS(0, R(1) + 32);
    STFS(R(31) + 0, 0);
    LFS(0, F_0_ED04);
    LFS(1, R(1) + 36);
    STFS(R(31) + 16, 1);
    LFS(1, R(1) + 40);
    STFS(R(31) + 32, 1);
    LFS(1, R(1) + 20);
    STFS(R(31) + 4, 1);
    LFS(1, R(1) + 24);
    STFS(R(31) + 20, 1);
    LFS(1, R(1) + 28);
    STFS(R(31) + 36, 1);
    LFS(1, R(1) + 8);
    STFS(R(31) + 8, 1);
    LFS(1, R(1) + 12);
    STFS(R(31) + 24, 1);
    LFS(1, R(1) + 16);
    STFS(R(31) + 40, 1);
    STFS(R(31) + 12, 0);
    STFS(R(31) + 28, 0);
    STFS(R(31) + 44, 0);
}

/* 0x80295A90: calls fn_802966F0, fn_802E860C, nw4r::math::CosFIdx, atan2; a 64-byte frame */
static void lyef_95a90(GM_CTX) {
    I2_FN(0x80295A90u);
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    BL(0x80295ACCu, hle_fn_802966F0);
    LFS(0, F_1_17549EM38);
    ctx->f[29].u = ctx->f[1].u;
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(30);
        R(4) = 1;
        BL(0x80295AE8u, hle_fn_802966F0);
        LFS(0, F_1_17549EM38);
        ctx->f[30].u = ctx->f[1].u;
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(30);
            R(4) = 2;
            BL(0x80295B04u, hle_fn_802966F0);
            LFS(0, F_1_17549EM38);
            ctx->f[31].u = ctx->f[1].u;
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                LFS(1, R(30) + 32);
                LFS(0, F_1_ECFC);
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                FS(1, F(1) / F(29));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    ctx->f[1].u = ctx->f[0].u;
                }
                LFS(0, F_M1_ED0C);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    ctx->f[1].u = ctx->f[0].u;
                }
                BL(0x80295B44u, fn_802E860C);
                F(1) = frsp(F(1));
                LFS(0, F_40_7437_ECF8);
                STFS(R(31) + 4, 1);
                FS(1, F(0) * F(1));
                BL(0x80295B58u, hle_CosFIdx__Q24nw4r4mathFf);
                LFS(0, F_1_17549EM38);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    LFS(2, R(30) + 20);
                    LFS(1, R(30) + 4);
                    BL(0x80295BA8u, atan2_802E8610);
                    F(1) = frsp(F(1));
                    LFS(0, F_0_ED04);
                    STFS(R(31) + 8, 0);
                    STFS(R(31) + 0, 1);
                    return;
                } else {
                    LFS(1, R(30) + 40);
                    LFS(0, R(30) + 36);
                    FS(2, F(1) / F(31));
                    FS(1, F(0) / F(30));
                    BL(0x80295B7Cu, atan2_802E8610);
                    F(0) = frsp(F(1));
                    STFS(R(31) + 0, 0);
                    LFS(2, R(30) + 0);
                    LFS(1, R(30) + 16);
                    BL(0x80295B90u, atan2_802E8610);
                    F(0) = frsp(F(1));
                    STFS(R(31) + 8, 0);
                    return;
                }
            }
        }
    }
    LFS(0, F_0_ED04);
    STFS(R(31) + 0, 0);
    STFS(R(31) + 4, 0);
    STFS(R(31) + 8, 0);
}

/* 0x802965B0: a leaf */
static void lyef_965b0(GM_CTX) {
    R(6) = GM_HA(D_8042ED2C);
    LFS(9, R(4) + 0);
    LFS(12, D_8042ED2C);
    LFS(10, R(4) + 4);
    FS(13, F(12) - F(12));
    LFS(11, R(4) + 8);
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 5, ea_, 0, 0); }
    cr_fcmp(ctx, 0, F(9), F(13));
    if (CR_BIT(ctx, 2)) {
        ctx->f[9].u = ctx->f[12].u;
    }
    cr_fcmp(ctx, 0, F(10), F(13));
    { uint32_t ea_ = (R(5) + 16); psq_l(ctx, base, 6, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 24); psq_l(ctx, base, 7, ea_, 0, 0); }
    if (CR_BIT(ctx, 2)) {
        ctx->f[10].u = ctx->f[12].u;
    }
    cr_fcmp(ctx, 0, F(11), F(13));
    { uint32_t ea_ = (R(5) + 32); psq_l(ctx, base, 8, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 40); psq_l(ctx, base, 2, ea_, 0, 0); }
    if (CR_BIT(ctx, 2)) {
        ctx->f[11].u = ctx->f[12].u;
    }
    { double a_ = frsp(F(4) * F(9)), b_ = frsp(ctx->ps1[4] * F(9)); F(4) = a_; ctx->ps1[4] = b_; }
    { double a_ = frsp(F(5) * F(9)), b_ = frsp(ctx->ps1[5] * F(9)); F(5) = a_; ctx->ps1[5] = b_; }
    { double a_ = frsp(F(6) * F(10)), b_ = frsp(ctx->ps1[6] * F(10)); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
    { double a_ = frsp(F(7) * F(10)), b_ = frsp(ctx->ps1[7] * F(10)); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(8) * F(11)), b_ = frsp(ctx->ps1[8] * F(11)); F(8) = a_; ctx->ps1[8] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(2) * F(11)), b_ = frsp(ctx->ps1[2] * F(11)); F(2) = a_; ctx->ps1[2] = b_; }
    { uint32_t ea_ = (R(3) + 16); psq_st(ctx, base, 6, ea_, 0, 0); }
    { uint32_t ea_ = (R(3) + 24); psq_st(ctx, base, 7, ea_, 0, 0); }
    { uint32_t ea_ = (R(3) + 32); psq_st(ctx, base, 8, ea_, 0, 0); }
    { uint32_t ea_ = (R(3) + 40); psq_st(ctx, base, 2, ea_, 0, 0); }
}

/* 0x80296640: calls fn_802381A0; a 32-byte frame */
static void lyef_96640(GM_CTX) {
    I2_FN(0x80296640u);
    LFS(1, F_0_ED04);
    LFS(0, R(5) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, F_100000);
    } else {
        FS(3, fres(F(0)));
        { double a_ = frsp(F(3) + F(3)), b_ = frsp(ctx->ps1[3] + ctx->ps1[3]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(3) * F(3)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(-(F(0) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[1] - ctx->ps1[2])); F(3) = a_; ctx->ps1[3] = b_; }
    }
    LFS(1, F_0_ED04);
    LFS(0, R(5) + 4);
    STFS(R(1) + 8, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, F_100000);
    } else {
        FS(3, fres(F(0)));
        { double a_ = frsp(F(3) + F(3)), b_ = frsp(ctx->ps1[3] + ctx->ps1[3]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(3) * F(3)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(-(F(0) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[1] - ctx->ps1[2])); F(3) = a_; ctx->ps1[3] = b_; }
    }
    LFS(1, F_0_ED04);
    LFS(0, R(5) + 8);
    STFS(R(1) + 12, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, F_100000);
    } else {
        FS(1, fres(F(0)));
        { double a_ = frsp(F(1) + F(1)), b_ = frsp(ctx->ps1[1] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(-(F(0) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[1] - ctx->ps1[2])); F(1) = a_; ctx->ps1[1] = b_; }
    }
    STFS(R(1) + 16, 1);
    R(5) = R(1) + 8;
    BL(0x802966D8u, hle_fn_802381A0);
}

/* ================================================================== nw4r::ef's emitter forms (point, line, disc, cube ...; by use) */

/* 0x80298720: calls nw4r::math::FrSqrt, fn_802961E0, fn_802960F0, fn_80296820, fn_80296CE0; virtual
 * calls; a 464-byte frame */
static void lyef_98720(GM_CTX) {
    I2_FN(0x80298720u);
    ctx->f[24].u = ctx->f[1].u;
    R(0) = 0x43300000u;
    NV_R(31, 0x30000u);
    ctx->f[25].u = ctx->f[2].u;
    ctx->f[26].u = ctx->f[3].u;
    gm_set_u32(R(1) + 104, R(0));
    ctx->f[27].u = ctx->f[4].u;
    gm_set_u32(R(1) + 112, R(0));
    ctx->f[28].u = ctx->f[5].u;
    LFS(19, F_1_EE5C);
    ctx->f[29].u = ctx->f[6].u;
    LFS(20, F_0_EE58);
    ctx->f[30].u = ctx->f[7].u;
    { uint32_t ea_ = D_I2F_UNSIGNED_EE68; ctx->f[16].u = ld64(base, ea_); }
    ctx->f[31].u = ctx->f[8].u;
    LFS(17, F_65536_EE50);
    LFS(18, F_100_EE54);
    NV_R(20, R(3));
    LFS(21, F_2_EE60);
    NV_R(21, R(4));
    { uint32_t ea_ = D_I2F_SIGNED_EE70; ctx->f[22].u = ld64(base, ea_); }
    NV_R(22, R(5));
    LFS(23, F_0_01_EE64);
    NV_R(23, R(6));
    NV_R(24, R(8));
    NV_R(25, R(9));
    NV_R(26, R(10));
    NV_R(29, R(7) & 0x1000000u);
    NV_R(28, R(7) & 0x20000u);
    NV_R(30, R(31) + 17405);
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(27), R(23)) < 0) {
            GM_LOOP();
            R(0) = gm_u32(R(21) + 236);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            R(3) = (int32_t)R(0) * (int32_t)R(30);
            R(3) = R(3) + 0x270000u;
            R(0) = R(3) - 24893;
            gm_set_u32(R(21) + 236, R(0));
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u32(R(1) + 108, R(0));
            LFS(0, R(24) + 4);
            { uint32_t ea_ = (R(1) + 104); ctx->f[1].u = ld64(base, ea_); }
            FS(14, F(0) / F(18));
            FS(0, F(1) - F(16));
            FS(15, F(0) / F(17));
            if (CR_BIT(ctx, 2)) {
                FS(0, F(19) - F(15));
                FS(0, F(14) * F(0));
                FS(15, F(15) + F(0));
            } else {
                FS(1, F(19) - F(15));
                FS(0, F(14) * F(14));
                FS(0, F(1) * F(0));
                FS(1, F(15) + F(0));
                cr_fcmp(ctx, 0, F(1), F(20));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    BL(0x802988A4u, hle_FrSqrt__Q24nw4r4mathFf);
                    FS(2, F(19) - F(15));
                    FS(0, F(14) * F(14));
                    FS(0, F(2) * F(0));
                    FS(0, F(15) + F(0));
                    FS(15, F(0) * F(1));
                } else {
                    ctx->f[15].u = ctx->f[20].u;
                }
            }
            if (CMPS(R(28), 0) == 0) {
                R(3) = gm_u32(R(21) + 236);
                R(0) = R(31) + 17405;
                R(3) = (int32_t)R(3) * (int32_t)R(0);
                R(3) = R(3) + 0x270000u;
                R(0) = R(3) - 24893;
                gm_set_u32(R(21) + 236, R(0));
                R(0) = rotl32(R(0), 16) & 0xFFFFu;
                gm_set_u32(R(1) + 116, R(0));
                LFS(1, R(24) + 12);
                { uint32_t ea_ = (R(1) + 112); ctx->f[2].u = ld64(base, ea_); }
                LFS(0, R(24) + 8);
                FS(2, F(2) - F(16));
                FS(0, F(1) - F(0));
                FS(1, F(2) / F(17));
                FS(28, F(0) * F(1));
            }
            FS(1, F(30) + F(28));
            R(3) = R(1) + 12;
            R(4) = R(1) + 8;
            BL(0x8029891Cu, hle_fn_802961E0);
            LFS(2, R(1) + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            LFS(1, R(1) + 8);
            FS(0, F(2) * F(15));
            STFS(R(1) + 64, 2);
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            STFS(R(1) + 68, 20);
            FS(0, F(25) * F(0));
            STFS(R(1) + 72, 1);
            STFS(R(1) + 88, 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(21) + 236);
                R(0) = R(31) + 17405;
                R(3) = (int32_t)R(3) * (int32_t)R(0);
                R(3) = R(3) + 0x270000u;
                R(0) = R(3) - 24893;
                gm_set_u32(R(21) + 236, R(0));
                R(0) = rotl32(R(0), 16) & 0xFFFFu;
                gm_set_u32(R(1) + 108, R(0));
                { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(16));
                FS(0, F(0) / F(17));
                FS(0, F(21) * F(0));
                FS(0, F(0) - F(19));
                FS(0, F(26) * F(0));
                STFS(R(1) + 92, 0);
            } else {
                STFS(R(1) + 92, 31);
            }
            LFS(0, R(1) + 72);
            R(3) = R(1) + 52;
            LFS(1, R(1) + 88);
            R(4) = R(3);
            FS(0, F(0) * F(15));
            STFS(R(1) + 52, 1);
            STFS(R(1) + 56, 20);
            FS(0, F(27) * F(0));
            STFS(R(1) + 96, 0);
            STFS(R(1) + 60, 0);
            BL(0x802989B8u, hle_fn_802960F0);
            R(6) = gm_u32(R(1) + 88);
            R(3) = R(1) + 40;
            R(5) = gm_u32(R(1) + 92);
            R(4) = R(3);
            R(0) = gm_u32(R(1) + 96);
            gm_set_u32(R(1) + 40, R(6));
            gm_set_u32(R(1) + 44, R(5));
            gm_set_u32(R(1) + 48, R(0));
            BL(0x802989DCu, hle_fn_802960F0);
            R(3) = R(20);
            R(5) = R(21);
            R(4) = R(1) + 76;
            R(6) = R(1) + 88;
            R(7) = R(1) + 52;
            R(8) = R(1) + 40;
            R(9) = R(1) + 64;
            BL(0x802989FCu, hle_fn_80296820);
            R(0) = gm_u32(R(21) + 236);
            ctx->f[1].u = ctx->f[24].u;
            R(3) = R(20);
            R(4) = R(25);
            R(6) = (int32_t)R(0) * (int32_t)R(30);
            R(5) = R(21);
            R(6) = R(6) + 0x270000u;
            R(0) = R(6) - 24893;
            gm_set_u32(R(21) + 236, R(0));
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u32(R(1) + 116, R(0));
            R(10) = gm_u32(R(1) + 76);
            { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
            R(9) = gm_u32(R(1) + 80);
            FS(0, F(0) - F(16));
            R(8) = gm_u32(R(1) + 84);
            R(7) = gm_u32(R(1) + 88);
            R(6) = gm_u32(R(1) + 92);
            FS(15, F(0) / F(17));
            R(0) = gm_u32(R(1) + 96);
            gm_set_u32(R(1) + 16, R(10));
            gm_set_u32(R(1) + 20, R(9));
            gm_set_u32(R(1) + 24, R(8));
            gm_set_u32(R(1) + 28, R(7));
            gm_set_u32(R(1) + 32, R(6));
            gm_set_u32(R(1) + 36, R(0));
            BL(0x80298A68u, hle_fn_80296CE0);
            R(0) = gm_u8(R(21) + 103);
            R(4) = R(3);
            R(12) = gm_u32(R(22) + 28);
            R(3) = R(22);
            R(0) = (uint32_t)(int8_t)R(0);
            R(7) = R(26);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 108, R(0));
            R(12) = gm_u32(R(12) + 20);
            R(4) = R(4) & 0xFFFFu;
            { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
            R(5) = R(1) + 28;
            R(6) = R(1) + 16;
            R(8) = R(21) + 252;
            FS(0, F(0) - F(22));
            R(9) = gm_u32(R(21) + 248);
            R(10) = gm_u16(R(21) + 232);
            FS(0, F(23) * F(0));
            FS(0, F(0) * F(15));
            FS(1, F(19) + F(0));
            ctx->ctr = R(12);
            ctx->lr = 0x80298AC0u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(28), 0) != 0) {
                FS(28, F(28) + F(29));
            }
            NV_R(27, R(27) + 1);
        } else {
            break;
        }
    }
    R(11) = R(1) + 176;
    BL(0x80298B70u, __restore_gpr_entry_802DCDA4);
}

/* 0x80298B80: calls fmod, fn_80298720; a 224-byte frame */
static void lyef_98b80(GM_CTX) {
    I2_FN(0x80298B80u);
    ctx->f[26].u = ctx->f[1].u;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 1);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 8, R(0));
    NV_R(24, R(3));
    NV_R(25, R(4));
    gm_set_u32(R(1) + 16, R(0));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(29, R(8));
    NV_R(30, R(9));
    NV_R(31, R(10));
    if (!CR_BIT(ctx, 0)) {
        LFS(31, R(8) + 0);
        LFS(0, F_1_19209EM07_EE78);
        ctx->f[1].u = ctx->f[31].u & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            ctx->f[31].u = ctx->f[0].u;
        }
        LFS(30, R(8) + 16);
        LFS(0, F_1_19209EM07_EE78);
        ctx->f[1].u = ctx->f[30].u & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            ctx->f[30].u = ctx->f[0].u;
        }
        R(0) = R(7) & 0x2000000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(29, R(8) + 20);
            LFS(0, F_1_19209EM07_EE78);
            ctx->f[1].u = ctx->f[29].u & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                ctx->f[29].u = ctx->f[0].u;
            }
        } else {
            ctx->f[29].u = ctx->f[31].u;
        }
        R(0) = R(7) & 0x40000u;
        CR0(ctx, R(0));
        LFS(28, F_0_EE58);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x30000u;
            R(5) = gm_u32(R(4) + 236);
            R(0) = R(3) + 17405;
            { uint32_t ea_ = D_I2F_UNSIGNED_EE68; ctx->f[4].u = ld64(base, ea_); }
            R(3) = (int32_t)R(5) * (int32_t)R(0);
            LFS(2, F_65536_EE50);
            LFS(1, F_3_14159_EE7C);
            LFS(0, F_2_EE60);
            R(3) = R(3) + 0x270000u;
            R(0) = R(3) - 24893;
            gm_set_u32(R(4) + 236, R(0));
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u32(R(1) + 12, R(0));
            { uint32_t ea_ = (R(1) + 8); ctx->f[3].u = ld64(base, ea_); }
            FS(3, F(3) - F(4));
            FS(2, F(3) / F(2));
            FS(1, F(1) * F(2));
            FS(27, F(0) * F(1));
        } else {
            LFS(27, R(8) + 8);
        }
        R(0) = R(7) & 0x20000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[26].u;
            LFS(8, F_0_EE58);
            ctx->f[2].u = ctx->f[31].u;
            R(3) = R(24);
            ctx->f[3].u = ctx->f[30].u;
            R(4) = R(25);
            ctx->f[4].u = ctx->f[29].u;
            R(5) = R(26);
            ctx->f[5].u = ctx->f[28].u;
            R(6) = R(27);
            ctx->f[6].u = ctx->f[28].u;
            R(7) = R(28);
            ctx->f[7].u = ctx->f[27].u;
            R(8) = R(29);
            R(9) = R(30);
            R(10) = R(31);
            BL(0x80298E68u, hle_fn_80298720);
        } else {
            do {
                LFS(1, R(8) + 12);
                LFS(0, R(8) + 8);
                { uint32_t ea_ = D_6_28319_EE80; ctx->f[2].u = ld64(base, ea_); }
                FS(1, F(1) - F(0));
                BL(0x80298D04u, hle_fmod);
                F(1) = frsp(F(1));
                LFS(0, F_0_000191748_EE88);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    LFS(0, F_6_28299_EE8C);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = gm_u16(R(25) + 50);
                        if (CMPU(R(3), 0x1u) != 0) {
                            R(0) = R(3) - 1;
                            LFS(3, R(29) + 12);
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(R(1) + 12, R(0));
                            LFS(2, R(29) + 8);
                            { uint32_t ea_ = D_I2F_SIGNED_EE70; ctx->f[1].u = ld64(base, ea_); }
                            { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                            FS(2, F(3) - F(2));
                            FS(0, F(0) - F(1));
                            FS(22, F(2) / F(0));
                            break;
                        }
                    }
                }
                R(0) = gm_u16(R(25) + 50);
                gm_set_u32(R(1) + 20, R(0));
                LFS(3, R(29) + 12);
                LFS(2, R(29) + 8);
                { uint32_t ea_ = D_I2F_UNSIGNED_EE68; ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                FS(2, F(3) - F(2));
                FS(0, F(0) - F(1));
                FS(22, F(2) / F(0));
            } while (0);
            { uint32_t ea_ = D_I2F_SIGNED_EE70; ctx->f[23].u = ld64(base, ea_); }
            NV_R(23, 0);
            LFS(24, F_0_5_EE90);
            LFS(25, F_2_EE60);
            for (;;) {
                if (CMPS(R(23), R(27)) < 0) {
                    GM_LOOP();
                    if (CMPS(R(27), 1) > 0) {
                        R(0) = R(27) - 1;
                        R(3) = R(23) ^ 0x80000000u;
                        gm_set_u32(R(1) + 20, R(3));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(R(1) + 12, R(0));
                        { uint32_t ea_ = (R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
                        { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                        FS(1, F(1) - F(23));
                        FS(0, F(0) - F(23));
                        FS(0, F(1) / F(0));
                        FS(0, F(0) - F(24));
                        FS(0, F(30) * F(0));
                        FS(8, F(25) * F(0));
                    } else {
                        LFS(8, F_0_EE58);
                    }
                    ctx->f[1].u = ctx->f[26].u;
                    R(3) = R(24);
                    ctx->f[2].u = ctx->f[31].u;
                    R(4) = R(25);
                    ctx->f[3].u = ctx->f[30].u;
                    R(5) = R(26);
                    ctx->f[4].u = ctx->f[29].u;
                    R(6) = R(27);
                    ctx->f[5].u = ctx->f[28].u;
                    R(7) = R(28);
                    ctx->f[6].u = ctx->f[22].u;
                    R(8) = R(29);
                    ctx->f[7].u = ctx->f[27].u;
                    R(9) = R(30);
                    R(10) = R(31);
                    BL(0x80298E14u, hle_fn_80298720);
                    NV_R(23, R(23) + 1);
                } else {
                    break;
                }
            }
        }
    }
    R(11) = R(1) + 64;
    BL(0x80298EC0u, __restore_gpr_entry_802DCDB0);
}

/* 0x80298ED0: calls fmod, fn_802961E0, fn_802960F0, fn_80296820, fn_80296CE0; virtual calls; a
 * 480-byte frame */
static void lyef_98ed0(GM_CTX) {
    I2_FN(0x80298ED0u);
    ctx->f[31].u = ctx->f[1].u;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 1);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 112, R(0));
    NV_R(20, R(3));
    NV_R(21, R(4));
    gm_set_u32(R(1) + 120, R(0));
    NV_R(22, R(5));
    NV_R(23, R(6));
    NV_R(24, R(8));
    NV_R(25, R(9));
    NV_R(26, R(10));
    if (!CR_BIT(ctx, 0)) {
        LFS(19, R(8) + 0);
        LFS(0, F_1_19209EM07_EE98);
        ctx->f[1].u = ctx->f[19].u & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            ctx->f[19].u = ctx->f[0].u;
        }
        LFS(21, R(8) + 16);
        LFS(0, F_1_19209EM07_EE98);
        ctx->f[1].u = ctx->f[21].u & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            ctx->f[21].u = ctx->f[0].u;
        }
        R(0) = R(7) & 0x2000000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(18, R(8) + 20);
            LFS(0, F_1_19209EM07_EE98);
            ctx->f[1].u = ctx->f[18].u & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                ctx->f[18].u = ctx->f[0].u;
            }
        } else {
            ctx->f[18].u = ctx->f[19].u;
        }
        LFS(17, F_0_EE9C);
        R(0) = R(7) & 0x40000u;
        CR0(ctx, R(0));
        ctx->f[16].u = ctx->f[17].u;
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x30000u;
            R(5) = gm_u32(R(4) + 236);
            R(0) = R(3) + 17405;
            { uint32_t ea_ = D_I2F_UNSIGNED_EED0; ctx->f[4].u = ld64(base, ea_); }
            R(3) = (int32_t)R(5) * (int32_t)R(0);
            LFS(2, F_65536_EEA0);
            LFS(1, F_3_14159_EEA8);
            LFS(0, F_2_EEA4);
            R(3) = R(3) + 0x270000u;
            R(0) = R(3) - 24893;
            gm_set_u32(R(4) + 236, R(0));
            R(0) = rotl32(R(0), 16) & 0xFFFFu;
            gm_set_u32(R(1) + 116, R(0));
            { uint32_t ea_ = (R(1) + 112); ctx->f[3].u = ld64(base, ea_); }
            FS(3, F(3) - F(4));
            FS(2, F(3) / F(2));
            FS(1, F(1) * F(2));
            FS(15, F(0) * F(1));
        } else {
            LFS(15, R(8) + 8);
        }
        do {
            NV_R(28, R(7) & 0x20000u);
            CR0(ctx, R(28));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(8) + 12);
                LFS(0, R(8) + 8);
                { uint32_t ea_ = D_6_28319_EEB0; ctx->f[2].u = ld64(base, ea_); }
                FS(1, F(1) - F(0));
                BL(0x80299094u, hle_fmod);
                F(1) = frsp(F(1));
                LFS(0, F_0_000191748_EEB8);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    LFS(0, F_6_28299_EEBC);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = gm_u16(R(21) + 50);
                        if (CMPU(R(3), 0x1u) != 0) {
                            R(0) = R(3) - 1;
                            LFS(3, R(24) + 12);
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(R(1) + 116, R(0));
                            LFS(2, R(24) + 8);
                            { uint32_t ea_ = D_I2F_SIGNED_EED8; ctx->f[1].u = ld64(base, ea_); }
                            { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
                            FS(2, F(3) - F(2));
                            FS(0, F(0) - F(1));
                            FS(16, F(2) / F(0));
                            break;
                        }
                    }
                }
                R(0) = gm_u16(R(21) + 50);
                gm_set_u32(R(1) + 124, R(0));
                LFS(3, R(24) + 12);
                LFS(2, R(24) + 8);
                { uint32_t ea_ = D_I2F_UNSIGNED_EED0; ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = (R(1) + 120); ctx->f[0].u = ld64(base, ea_); }
                FS(2, F(3) - F(2));
                FS(0, F(0) - F(1));
                FS(16, F(2) / F(0));
            }
        } while (0);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        NV_R(29, R(23));
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, (int32_t)R(23) * (int32_t)R(23));
        }
        LFS(14, F_0_EE9C);
        NV_R(30, 0x30000u);
        LFS(0, F_0_01_EEC8);
        NV_R(31, R(30) + 17405);
        { uint32_t ea_ = (R(1) + 128); st64(base, ea_, ctx->f[0].u); }
        ctx->f[28].u = ctx->f[14].u;
        LFS(0, F_6_28319_EECC);
        ctx->f[29].u = ctx->f[14].u;
        { uint32_t ea_ = D_I2F_UNSIGNED_EED0; ctx->f[23].u = ld64(base, ea_); }
        NV_R(27, 0);
        LFS(24, F_65536_EEA0);
        LFS(25, F_3_14159_EEA8);
        LFS(26, F_2_EEA4);
        LFS(22, F_100_EEC0);
        LFS(27, F_1_EEC4);
        { uint32_t ea_ = D_I2F_SIGNED_EED8; ctx->f[30].u = ld64(base, ea_); }
        { uint32_t ea_ = (R(1) + 136); st64(base, ea_, ctx->f[0].u); }
        for (;;) {
            if (CMPS(R(27), R(29)) < 0) {
                GM_LOOP();
                LFS(0, R(24) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                FS(1, F(22) - F(0));
                FS(0, F(22) + F(0));
                FS(20, F(1) / F(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(21) + 236);
                    R(4) = R(30) + 17405;
                    R(3) = (int32_t)R(0) * (int32_t)R(4);
                    R(3) = R(3) + 0x270000u;
                    R(0) = R(3) - 24893;
                    gm_set_u32(R(21) + 236, R(0));
                    R(3) = (int32_t)R(0) * (int32_t)R(4);
                    R(0) = rotl32(R(0), 16) & 0xFFFFu;
                    gm_set_u32(R(1) + 124, R(0));
                    LFS(1, R(24) + 12);
                    LFS(0, R(24) + 8);
                    { uint32_t ea_ = (R(1) + 120); ctx->f[2].u = ld64(base, ea_); }
                    R(3) = R(3) + 0x270000u;
                    FS(2, F(2) - F(23));
                    R(3) = R(3) - 24893;
                    FS(1, F(1) - F(0));
                    R(0) = rotl32(R(3), 16) & 0xFFFFu;
                    gm_set_u32(R(1) + 116, R(0));
                    FS(2, F(2) / F(24));
                    { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
                    gm_set_u32(R(21) + 236, R(3));
                    FS(0, F(0) - F(23));
                    FS(17, F(1) * F(2));
                    FS(0, F(0) / F(24));
                    FS(0, F(25) * F(0));
                    FS(14, F(26) * F(0));
                }
                FS(1, F(15) + F(17));
                R(3) = R(1) + 20;
                R(4) = R(1) + 16;
                BL(0x802991F4u, hle_fn_802961E0);
                ctx->f[1].u = ctx->f[14].u;
                R(3) = R(1) + 12;
                R(4) = R(1) + 8;
                BL(0x80299204u, hle_fn_802961E0);
                LFS(1, R(1) + 8);
                ctx->f[0].u = ctx->f[20].u ^ 0x8000000000000000ull;
                LFS(2, R(1) + 12);
                R(3) = R(1) + 72;
                FS(3, F(20) * F(1));
                LFS(4, R(1) + 20);
                FS(0, F(0) * F(1));
                LFS(1, R(1) + 16);
                FS(2, F(21) * F(2));
                FS(3, F(4) * F(3));
                FS(0, F(1) * F(0));
                STFS(R(1) + 100, 2);
                FS(2, F(27) + F(20));
                R(4) = R(3);
                FS(3, F(4) + F(3));
                FS(0, F(0) - F(1));
                R(0) = gm_u32(R(1) + 100);
                FS(1, F(19) * F(3));
                gm_set_u32(R(1) + 76, R(0));
                FS(0, F(18) * F(0));
                FS(1, F(1) / F(2));
                STFS(R(1) + 96, 1);
                FS(0, F(0) / F(2));
                R(0) = gm_u32(R(1) + 96);
                gm_set_u32(R(1) + 72, R(0));
                STFS(R(1) + 104, 0);
                R(0) = gm_u32(R(1) + 104);
                gm_set_u32(R(1) + 80, R(0));
                BL(0x80299278u, hle_fn_802960F0);
                LFS(1, R(1) + 104);
                R(3) = R(1) + 60;
                LFS(0, R(1) + 96);
                R(4) = R(3);
                STFS(R(1) + 60, 0);
                STFS(R(1) + 64, 28);
                STFS(R(1) + 68, 1);
                BL(0x80299298u, hle_fn_802960F0);
                cr_fcmp(ctx, 0, F(29), F(20));
                if (!CR_BIT(ctx, 2)) {
                    ctx->f[0].u = ctx->f[20].u ^ 0x8000000000000000ull;
                    LFS(1, R(1) + 8);
                    LFS(2, R(1) + 12);
                    FS(3, F(27) + F(20));
                    FS(5, F(20) * F(1));
                    LFS(4, R(1) + 20);
                    FS(1, F(0) * F(1));
                    LFS(0, R(1) + 16);
                    FS(2, F(21) * F(2));
                    FS(4, F(4) * F(5));
                    FS(0, F(0) * F(1));
                    STFS(R(1) + 52, 2);
                    FS(1, F(19) * F(4));
                    FS(0, F(18) * F(0));
                    FS(1, F(1) / F(3));
                    STFS(R(1) + 48, 1);
                    FS(0, F(0) / F(3));
                    STFS(R(1) + 56, 0);
                } else {
                    ctx->f[0].u = ctx->f[18].u ^ 0x8000000000000000ull;
                    LFS(1, R(1) + 8);
                    LFS(2, R(1) + 12);
                    FS(4, F(19) * F(1));
                    LFS(3, R(1) + 20);
                    FS(1, F(0) * F(1));
                    LFS(0, R(1) + 16);
                    FS(2, F(21) * F(2));
                    FS(3, F(3) * F(4));
                    FS(0, F(0) * F(1));
                    STFS(R(1) + 52, 2);
                    STFS(R(1) + 48, 3);
                    STFS(R(1) + 56, 0);
                }
                R(3) = R(1) + 48;
                R(4) = R(3);
                BL(0x8029932Cu, hle_fn_802960F0);
                R(3) = R(20);
                R(5) = R(21);
                R(4) = R(1) + 84;
                R(6) = R(1) + 96;
                R(7) = R(1) + 48;
                R(8) = R(1) + 72;
                R(9) = R(1) + 60;
                BL(0x8029934Cu, hle_fn_80296820);
                R(0) = gm_u32(R(21) + 236);
                ctx->f[1].u = ctx->f[31].u;
                R(3) = R(20);
                R(4) = R(25);
                R(6) = (int32_t)R(0) * (int32_t)R(31);
                R(5) = R(21);
                R(6) = R(6) + 0x270000u;
                R(0) = R(6) - 24893;
                gm_set_u32(R(21) + 236, R(0));
                R(0) = rotl32(R(0), 16) & 0xFFFFu;
                gm_set_u32(R(1) + 124, R(0));
                R(10) = gm_u32(R(1) + 84);
                { uint32_t ea_ = (R(1) + 120); ctx->f[0].u = ld64(base, ea_); }
                R(9) = gm_u32(R(1) + 88);
                FS(0, F(0) - F(23));
                R(8) = gm_u32(R(1) + 92);
                R(7) = gm_u32(R(1) + 96);
                R(6) = gm_u32(R(1) + 100);
                FS(20, F(0) / F(24));
                R(0) = gm_u32(R(1) + 104);
                gm_set_u32(R(1) + 24, R(10));
                gm_set_u32(R(1) + 28, R(9));
                gm_set_u32(R(1) + 32, R(8));
                gm_set_u32(R(1) + 36, R(7));
                gm_set_u32(R(1) + 40, R(6));
                gm_set_u32(R(1) + 44, R(0));
                BL(0x802993B8u, hle_fn_80296CE0);
                R(0) = gm_u8(R(21) + 103);
                R(4) = R(3);
                R(12) = gm_u32(R(22) + 28);
                R(3) = R(22);
                R(0) = (uint32_t)(int8_t)R(0);
                R(7) = R(26);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 116, R(0));
                R(12) = gm_u32(R(12) + 20);
                R(4) = R(4) & 0xFFFFu;
                { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
                R(5) = R(1) + 36;
                R(6) = R(1) + 24;
                R(8) = R(21) + 252;
                FS(1, F(0) - F(30));
                { uint32_t ea_ = (R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                R(9) = gm_u32(R(21) + 248);
                R(10) = gm_u16(R(21) + 232);
                FS(0, F(0) * F(1));
                FS(0, F(0) * F(20));
                FS(1, F(27) + F(0));
                ctx->ctr = R(12);
                ctx->lr = 0x80299414u; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(28), 0) != 0) {
                    R(3) = R(27) + 1;
                    R(0) = divw((int32_t)R(3), (int32_t)R(23));
                    R(0) = (int32_t)R(0) * (int32_t)R(23);
                    R(0) = R(3) - R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(23) ^ 0x80000000u;
                        gm_set_u32(R(1) + 124, R(0));
                        { uint32_t ea_ = (R(1) + 120); ctx->f[0].u = ld64(base, ea_); }
                        FS(1, F(0) - F(30));
                        { uint32_t ea_ = (R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) / F(1));
                        FS(14, F(14) + F(0));
                    } else {
                        FS(17, F(17) + F(16));
                        LFS(14, F_0_EE9C);
                    }
                }
                NV_R(27, R(27) + 1);
            } else {
                break;
            }
        }
    }
    R(11) = R(1) + 192;
    BL(0x802994FCu, __restore_gpr_entry_802DCDA4);
}

/* ================================================================== nw4r::ef::DrawStrategyBuilder / DrawStrategyImpl (by use) */

/* 0x8029CEC0: a leaf */
static void lyef_9cec0(GM_CTX) {
    R(4) = gm_u32(R(3) + 56);
    for (;;) {
        if (CMPS(R(4), 0) == 0) {
            R(3) = R(4);
            return;
        } else {
            R(0) = gm_u32(R(4) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(3) + 66);
                R(4) = R(4) + R(0);
                R(4) = gm_u32(R(4) + 4);
            } else {
                R(3) = R(4);
                return;
            }
        }
    }
}

/* 0x8029CF40: a leaf */
static void lyef_9cf40(GM_CTX) {
    R(0) = gm_u16(R(3) + 66);
    R(4) = R(4) + R(0);
    R(4) = gm_u32(R(4) + 4);
    for (;;) {
        if (CMPS(R(4), 0) == 0) {
            R(3) = R(4);
            return;
        } else {
            R(0) = gm_u32(R(4) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(3) + 66);
                R(4) = R(4) + R(0);
                R(4) = gm_u32(R(4) + 4);
            } else {
                R(3) = R(4);
                return;
            }
        }
    }
}

/* 0x8029D1F0: calls __dl__FPv; a 16-byte frame */
static void lyef_9d1f0(GM_CTX) {
    I2_FN(0x8029D1F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8029D218u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* ================================================================== nw4r::ef::DrawBillboardStrategy (by use) */

/* 0x8029DD40: calls GXGetProjectionv, PSMTXMultVec, fn_802960F0, fn_8029ED70, fn_80294440,
 * PSMTXConcat, fn_802966F0, nw4r::math::FrSqrt, fn_8029BAB0, fn_802961E0, GXBegin; virtual calls; a
 * 592-byte frame */
static void lyef_9dd40(GM_CTX) {
    I2_FN(0x8029DD40u);
    R(6) = gm_u32(R(4) + 0);
    R(7) = 0x43300000u;
    R(0) = gm_u32(R(4) + 4);
    NV_R(15, R(3));
    gm_set_u32(R(1) + 228, R(0));
    NV_R(16, R(4));
    LFS(1, F_0_EF48);
    NV_R(17, R(5));
    gm_set_u32(R(1) + 224, R(6));
    R(3) = gm_u32(R(4) + 8);
    R(0) = gm_u32(R(4) + 12);
    gm_set_u32(R(1) + 236, R(0));
    gm_set_u32(R(1) + 232, R(3));
    R(3) = gm_u32(R(4) + 16);
    R(0) = gm_u32(R(4) + 20);
    gm_set_u32(R(1) + 244, R(0));
    gm_set_u32(R(1) + 240, R(3));
    R(3) = gm_u32(R(4) + 24);
    R(0) = gm_u32(R(4) + 28);
    gm_set_u32(R(1) + 252, R(0));
    gm_set_u32(R(1) + 248, R(3));
    R(3) = gm_u32(R(4) + 32);
    R(0) = gm_u32(R(4) + 36);
    gm_set_u32(R(1) + 260, R(0));
    gm_set_u32(R(1) + 256, R(3));
    R(3) = gm_u32(R(4) + 40);
    R(0) = gm_u32(R(4) + 44);
    gm_set_u32(R(1) + 268, R(0));
    gm_set_u32(R(1) + 264, R(3));
    LFS(0, R(4) + 136);
    gm_set_u32(R(1) + 272, R(7));
    cr_fcmp(ctx, 0, F(1), F(0));
    gm_set_u32(R(1) + 280, R(7));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(1) + 144;
        BL(0x8029DE54u, GXGetProjectionv_801C9900);
        LFS(0, R(1) + 144);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 288); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 292);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(16);
            R(4) = R(16) + 140;
            R(5) = R(1) + 132;
            BL(0x8029DE90u, PSMTXMultVec_801C1160);
            R(3) = R(1) + 132;
            R(4) = R(3);
            BL(0x8029DE9Cu, hle_fn_802960F0);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(1) + 268);
                LFS(0, R(16) + 136);
                FS(0, F(1) + F(0));
                STFS(R(1) + 268, 0);
            } else {
                LFS(1, R(1) + 140);
                LFS(0, F_0_EF48);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    LFS(3, R(16) + 136);
                    LFS(4, R(1) + 132);
                    LFS(2, R(1) + 136);
                    FS(1, F(1) * F(3));
                    FS(5, F(4) * F(3));
                    LFS(0, R(1) + 268);
                    FS(3, F(2) * F(3));
                    LFS(4, R(1) + 236);
                    LFS(2, R(1) + 252);
                    FS(4, F(4) - F(5));
                    FS(2, F(2) - F(3));
                    FS(0, F(0) - F(1));
                    STFS(R(1) + 236, 4);
                    STFS(R(1) + 252, 2);
                    STFS(R(1) + 268, 0);
                } else {
                    LFS(3, R(16) + 136);
                    LFS(4, R(1) + 132);
                    LFS(2, R(1) + 136);
                    FS(1, F(1) * F(3));
                    FS(5, F(4) * F(3));
                    LFS(0, R(1) + 268);
                    FS(3, F(2) * F(3));
                    LFS(4, R(1) + 236);
                    LFS(2, R(1) + 252);
                    FS(4, F(4) + F(5));
                    FS(2, F(2) + F(3));
                    FS(0, F(0) + F(1));
                    STFS(R(1) + 236, 4);
                    STFS(R(1) + 252, 2);
                    STFS(R(1) + 268, 0);
                }
            }
        } else {
            { uint32_t ea_ = (R(1) + 288); st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(R(1) + 292);
            if (CMPS(R(0), 1) == 0) {
                LFS(1, R(1) + 268);
                LFS(0, R(16) + 136);
                FS(0, F(1) + F(0));
                STFS(R(1) + 268, 0);
            }
        }
    }
    R(6) = gm_u32(R(17) + 36);
    R(3) = R(15);
    R(4) = R(16);
    R(5) = R(17);
    NV_R(22, R(6) + 156);
    BL(0x8029DF74u, hle_fn_8029ED70);
    R(5) = gm_u8(R(22) + 170);
    R(3) = R(17);
    R(0) = gm_u8(R(22) + 169);
    R(4) = R(1) + 176;
    R(5) = (uint32_t)(int8_t)R(5);
    { uint32_t ea_ = D_I2F_SIGNED_EF60; ctx->f[3].u = ld64(base, ea_); }
    R(0) = (uint32_t)(int8_t)R(0);
    R(6) = gm_u8(R(15) + 208);
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(R(1) + 276, R(5));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 284, R(0));
    R(5) = (uint32_t)-(int32_t)R(6);
    { uint32_t ea_ = (R(1) + 272); ctx->f[1].u = ld64(base, ea_); }
    R(0) = R(5) |R(6);
    { uint32_t ea_ = (R(1) + 280); ctx->f[0].u = ld64(base, ea_); }
    NV_R(21, rotl32(R(0), 1) & 0x1u);
    FS(2, F(1) - F(3));
    LFS(1, F_100_EF4C);
    FS(0, F(0) - F(3));
    FS(2, F(2) / F(1));
    STFS(R(1) + 20, 2);
    FS(0, F(0) / F(1));
    STFS(R(1) + 16, 0);
    BL(0x8029DFD8u, hle_fn_80294440);
    R(4) = R(1) + 176;
    R(3) = R(1) + 224;
    R(5) = R(4);
    BL(0x8029DFE8u, PSMTXConcat_801C0540);
    R(3) = R(1) + 176;
    R(4) = 0;
    BL(0x8029DFF4u, hle_fn_802966F0);
    ctx->f[26].u = ctx->f[1].u;
    R(3) = R(1) + 176;
    R(4) = 1;
    BL(0x8029E004u, hle_fn_802966F0);
    LFS(0, R(1) + 260);
    ctx->f[27].u = ctx->f[1].u;
    LFS(2, R(1) + 244);
    FS(0, F(0) * F(0));
    FS(1, F(2) * F(2));
    LFS(2, F_0_EF48);
    FS(18, F(1) + F(0));
    cr_fcmp(ctx, 0, F(18), F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        ctx->f[1].u = ctx->f[18].u;
        BL(0x8029E038u, hle_FrSqrt__Q24nw4r4mathFf);
        FS(2, F(18) * F(1));
    }
    LFS(19, F_0_EF48);
    cr_fcmp(ctx, 0, F(19), F(2));
    if (!CR_BIT(ctx, 2)) {
        FS(3, fres(F(2)));
        LFS(1, R(1) + 260);
        LFS(0, R(1) + 244);
        { double a_ = frsp(F(3) + F(3)), b_ = frsp(ctx->ps1[3] + ctx->ps1[3]); F(4) = a_; ctx->ps1[4] = b_; }
        { double a_ = frsp(F(3) * F(3)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3]); F(3) = a_; ctx->ps1[3] = b_; }
        { double a_ = frsp(-(F(2) * F(3) - F(4))), b_ = frsp(-(ctx->ps1[2] * ctx->ps1[3] - ctx->ps1[4])); F(3) = a_; ctx->ps1[3] = b_; }
        FS(18, F(1) * F(3));
        FS(19, F(0) * F(3));
    } else {
        LFS(18, F_1_EF50);
    }
    R(12) = gm_u32(R(15) + 0);
    R(3) = R(15);
    R(0) = gm_u16(R(22) + 0);
    R(12) = gm_u32(R(12) + 16);
    R(4) = R(0) & 0x800u;
    ctx->ctr = R(12);
    ctx->lr = 0x8029E08Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(15) + 0);
    NV_R(14, R(3));
    R(0) = gm_u16(R(22) + 0);
    R(3) = R(15);
    R(12) = gm_u32(R(12) + 20);
    R(4) = R(0) & 0x800u;
    ctx->ctr = R(12);
    ctx->lr = 0x8029E0ACu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = R(14);
    NV_R(20, R(3));
    R(3) = R(17);
    NV_R(19, 1);
    ctx->ctr = R(12);
    ctx->lr = 0x8029E0C4u; ppc_call_indirect(ctx, base, ctx->ctr);
    { uint32_t ea_ = D_I2F_UNSIGNED_EF68; ctx->f[29].u = ld64(base, ea_); }
    NV_R(18, R(3));
    LFS(30, F_0_0245437_EF58);
    NV_R(30, R(1) + 176);
    LFS(31, F_0_EF48);
    NV_R(25, R(1) + 72);
    LFS(28, F_1_19209EM07_EF54);
    NV_R(24, R(1) + 60);
    NV_R(23, R(1) + 48);
    NV_R(29, R(1) + 120);
    NV_R(28, R(1) + 108);
    NV_R(27, R(1) + 96);
    NV_R(26, R(1) + 84);
    NV_R(14, 0);
    NV_R(31, 0xCC010000u);
    for (;;) {
        if (CMPS(R(18), 0) != 0) {
            GM_LOOP();
            R(0) = gm_u32(R(18) + 12);
            if (CMPS(R(0), 1) == 0) {
                LFS(2, R(18) + 48);
                LFS(1, R(18) + 56);
                R(4) = gm_u32(R(18) + 200);
                FS(3, F(2) * F(1));
                LFS(0, R(4) + 88);
                FS(21, F(3) * F(0));
                cr_fcmp(ctx, 0, F(21), F(28));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = gm_u32(R(4) + 36);
                    R(0) = gm_u16(R(3) + 156);
                    R(0) = R(0) & 0x6000u;
                    if (CMPS(R(0), 16384) == 0) {
                        LFS(0, R(18) + 52);
                        FS(3, F(0) * F(1));
                    } else {
                        if (CMPS(R(0), 8192) == 0) {
                            LFS(0, R(18) + 60);
                            FS(3, F(2) * F(0));
                        } else {
                            if (CMPS(R(0), 24576) != 0) {
                                LFS(1, R(18) + 52);
                                LFS(0, R(18) + 60);
                                FS(3, F(1) * F(0));
                            }
                        }
                    }
                    LFS(0, R(4) + 92);
                    FS(20, F(3) * F(0));
                    cr_fcmp(ctx, 0, F(20), F(28));
                    if (!CR_BIT(ctx, 0)) {
                        R(3) = R(15);
                        R(4) = R(18);
                        R(5) = R(22);
                        R(6) = R(16);
                        R(7) = R(19);
                        R(8) = 0;
                        BL(0x8029E1ACu, hle_fn_8029BAB0);
                        R(0) = gm_u8(R(18) + 154);
                        NV_R(19, 0);
                        LFS(2, R(18) + 64);
                        LFS(1, R(18) + 68);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        LFS(0, R(18) + 72);
                        STFS(R(1) + 24, 2);
                        STFS(R(1) + 28, 1);
                        STFS(R(1) + 32, 0);
                        if (!CR_BIT(ctx, 2)) {
                            gm_set_u32(R(1) + 276, R(0));
                            { uint32_t ea_ = (R(1) + 272); ctx->f[0].u = ld64(base, ea_); }
                            FS(0, F(0) - F(29));
                            FS(0, F(30) * F(0));
                            FS(0, F(2) + F(0));
                            STFS(R(1) + 24, 0);
                        }
                        R(0) = gm_u8(R(18) + 155);
                        if (CMPS(R(0), 0) != 0) {
                            gm_set_u32(R(1) + 284, R(0));
                            LFS(0, R(1) + 28);
                            { uint32_t ea_ = (R(1) + 280); ctx->f[1].u = ld64(base, ea_); }
                            FS(1, F(1) - F(29));
                            FS(1, F(30) * F(1));
                            FS(0, F(0) + F(1));
                            STFS(R(1) + 28, 0);
                        }
                        R(0) = gm_u8(R(18) + 156);
                        if (CMPS(R(0), 0) != 0) {
                            gm_set_u32(R(1) + 276, R(0));
                            LFS(0, R(1) + 32);
                            { uint32_t ea_ = (R(1) + 272); ctx->f[1].u = ld64(base, ea_); }
                            FS(1, F(1) - F(29));
                            FS(1, F(30) * F(1));
                            FS(0, F(0) + F(1));
                            STFS(R(1) + 32, 0);
                        }
                        R(6) = gm_u32(R(18) + 200);
                        R(3) = R(30);
                        LFS(1, R(1) + 24);
                        R(4) = R(18) + 172;
                        LFS(0, R(6) + 96);
                        R(5) = R(1) + 36;
                        LFS(3, R(1) + 28);
                        FS(4, F(1) + F(0));
                        LFS(2, R(6) + 100);
                        LFS(1, R(1) + 32);
                        LFS(0, R(6) + 104);
                        FS(2, F(3) + F(2));
                        STFS(R(1) + 24, 4);
                        FS(0, F(1) + F(0));
                        STFS(R(1) + 28, 2);
                        STFS(R(1) + 32, 0);
                        BL(0x8029E280u, PSMTXMultVec_801C1160);
                        LFS(0, R(1) + 32);
                        FS(22, F(27) * F(19));
                        FS(23, F(27) * F(18));
                        LFS(24, R(1) + 16);
                        cr_fcmp(ctx, 0, F(31), F(0));
                        LFS(25, R(1) + 20);
                        if (CR_BIT(ctx, 2)) {
                            FS(5, F(24) * F(21));
                            LFS(6, R(1) + 36);
                            FS(1, F(25) * F(20));
                            LFS(4, R(1) + 40);
                            FS(0, F(26) * F(21));
                            LFS(2, R(1) + 44);
                            FS(3, F(1) - F(25));
                            STFS(R(1) + 60, 0);
                            FS(7, F(24) - F(5));
                            ctx->f[1].u = ctx->f[22].u ^ 0x8000000000000000ull;
                            STFS(R(1) + 72, 0);
                            FS(5, F(22) * F(3));
                            FS(7, F(26) * F(7));
                            ctx->f[0].u = ctx->f[23].u ^ 0x8000000000000000ull;
                            FS(5, F(4) + F(5));
                            FS(3, F(23) * F(3));
                            FS(6, F(6) + F(7));
                            STFS(R(1) + 52, 5);
                            FS(1, F(1) * F(20));
                            FS(4, F(2) + F(3));
                            STFS(R(1) + 48, 6);
                            FS(3, F(22) * F(20));
                            FS(2, F(23) * F(20));
                            STFS(R(1) + 56, 4);
                            FS(0, F(0) * F(20));
                            STFS(R(1) + 64, 3);
                            STFS(R(1) + 68, 2);
                            STFS(R(1) + 76, 1);
                            STFS(R(1) + 80, 0);
                        } else {
                            ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
                            R(3) = R(1) + 8;
                            R(4) = R(1) + 12;
                            BL(0x8029E2ACu, hle_fn_802961E0);
                            LFS(2, R(1) + 12);
                            ctx->f[5].u = ctx->f[25].u ^ 0x8000000000000000ull;
                            LFS(1, R(1) + 8);
                            FS(0, F(2) * F(21));
                            LFS(8, R(1) + 36);
                            FS(12, F(1) * F(21));
                            LFS(6, R(1) + 40);
                            FS(11, F(2) * F(20));
                            LFS(4, R(1) + 44);
                            FS(10, F(1) * F(20));
                            FS(3, F(12) * F(24));
                            FS(1, F(0) * F(24));
                            FS(2, F(11) * F(25));
                            FS(7, F(5) - F(3));
                            FS(5, F(24) - F(1));
                            FS(3, F(10) * F(25));
                            FS(9, F(7) + F(2));
                            FS(1, F(12) + F(11));
                            FS(3, F(5) - F(3));
                            FS(2, F(12) - F(11));
                            FS(7, F(22) * F(9));
                            FS(5, F(23) * F(9));
                            FS(9, F(26) * F(3));
                            FS(3, F(0) - F(10));
                            FS(0, F(0) + F(10));
                            FS(9, F(8) + F(9));
                            FS(8, F(6) + F(7));
                            FS(7, F(4) + F(5));
                            STFS(R(1) + 48, 9);
                            FS(6, F(26) * F(3));
                            FS(3, F(26) * F(0));
                            STFS(R(1) + 52, 8);
                            FS(5, F(22) * F(1));
                            FS(4, F(23) * F(1));
                            STFS(R(1) + 56, 7);
                            FS(1, F(22) * F(2));
                            FS(0, F(23) * F(2));
                            STFS(R(1) + 60, 6);
                            STFS(R(1) + 64, 5);
                            STFS(R(1) + 68, 4);
                            STFS(R(1) + 72, 3);
                            STFS(R(1) + 76, 1);
                            STFS(R(1) + 80, 0);
                        }
                        R(3) = 128;
                        R(4) = 0;
                        R(5) = 4;
                        BL(0x8029E3E0u, GXBegin_801C5570);
                        { uint32_t ea_ = (R(23) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
                        { uint32_t ea_ = (R(24) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (R(23) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (R(24) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(0, R(1) + 120);
                        STFS(R(31) - 32768, 0);
                        LFS(1, R(1) + 124);
                        { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        STFS(R(31) - 32768, 1);
                        LFS(0, R(1) + 128);
                        STFS(R(31) - 32768, 0);
                        if (!CR_BIT(ctx, 2)) {
                            gm_set_u8(R(31) - 32768, R(14));
                        }
                        { uint32_t ea_ = (R(23) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (R(23) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(0, R(1) + 108);
                        STFS(R(31) - 32768, 0);
                        LFS(1, R(1) + 112);
                        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        STFS(R(31) - 32768, 1);
                        LFS(0, R(1) + 116);
                        STFS(R(31) - 32768, 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 1;
                            gm_set_u8(R(31) - 32768, R(0));
                        }
                        { uint32_t ea_ = (R(23) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
                        { uint32_t ea_ = (R(24) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (R(23) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (R(24) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (R(27) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(0, R(1) + 96);
                        STFS(R(31) - 32768, 0);
                        LFS(1, R(1) + 100);
                        { uint32_t ea_ = (R(27) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        STFS(R(31) - 32768, 1);
                        LFS(0, R(1) + 104);
                        STFS(R(31) - 32768, 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 2;
                            gm_set_u8(R(31) - 32768, R(0));
                        }
                        { uint32_t ea_ = (R(23) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (R(23) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (R(26) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(0, R(1) + 84);
                        STFS(R(31) - 32768, 0);
                        LFS(1, R(1) + 88);
                        { uint32_t ea_ = (R(26) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        STFS(R(31) - 32768, 1);
                        LFS(0, R(1) + 92);
                        STFS(R(31) - 32768, 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 3;
                            gm_set_u8(R(31) - 32768, R(0));
                        }
                    }
                }
            }
            R(12) = R(20);
            R(3) = R(17);
            R(4) = R(18);
            ctx->ctr = R(12);
            ctx->lr = 0x8029E510u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(18, R(3));
        } else {
            break;
        }
    }
    R(11) = R(1) + 368;
    BL(0x8029E594u, __restore_gpr_802DCD8C);
}

/* 0x8029E5B0: calls GXGetProjectionv, PSMTXMultVec, fn_802960F0, fn_8029ED70, fn_80294440,
 * PSMTXConcat, fn_802966F0, fn_8029CFC0, fn_8029BAB0, fn_80238420, nw4r::math::FrSqrt, GXBegin;
 * virtual calls; a 768-byte frame */
static void lyef_9e5b0(GM_CTX) {
    I2_FN(0x8029E5B0u);
    R(6) = gm_u32(R(4) + 0);
    NV_R(15, R(3));
    R(0) = gm_u32(R(4) + 4);
    NV_R(16, R(4));
    gm_set_u32(R(1) + 244, R(0));
    NV_R(17, R(5));
    LFS(1, F_0_EF48);
    gm_set_u32(R(1) + 240, R(6));
    R(3) = gm_u32(R(4) + 8);
    R(0) = gm_u32(R(4) + 12);
    gm_set_u32(R(1) + 252, R(0));
    gm_set_u32(R(1) + 248, R(3));
    R(3) = gm_u32(R(4) + 16);
    R(0) = gm_u32(R(4) + 20);
    gm_set_u32(R(1) + 260, R(0));
    gm_set_u32(R(1) + 256, R(3));
    R(3) = gm_u32(R(4) + 24);
    R(0) = gm_u32(R(4) + 28);
    gm_set_u32(R(1) + 268, R(0));
    gm_set_u32(R(1) + 264, R(3));
    R(3) = gm_u32(R(4) + 32);
    R(0) = gm_u32(R(4) + 36);
    gm_set_u32(R(1) + 276, R(0));
    gm_set_u32(R(1) + 272, R(3));
    R(3) = gm_u32(R(4) + 40);
    R(0) = gm_u32(R(4) + 44);
    gm_set_u32(R(1) + 284, R(0));
    gm_set_u32(R(1) + 280, R(3));
    LFS(0, R(4) + 136);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(1) + 160;
        BL(0x8029E6A8u, GXGetProjectionv_801C9900);
        LFS(0, R(1) + 160);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 480); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 484);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(16);
            R(4) = R(16) + 140;
            R(5) = R(1) + 124;
            BL(0x8029E6E4u, PSMTXMultVec_801C1160);
            R(3) = R(1) + 124;
            R(4) = R(3);
            BL(0x8029E6F0u, hle_fn_802960F0);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(1) + 284);
                LFS(0, R(16) + 136);
                FS(0, F(1) + F(0));
                STFS(R(1) + 284, 0);
            } else {
                LFS(1, R(1) + 132);
                LFS(0, F_0_EF48);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    LFS(3, R(16) + 136);
                    LFS(4, R(1) + 124);
                    LFS(2, R(1) + 128);
                    FS(1, F(1) * F(3));
                    FS(5, F(4) * F(3));
                    LFS(0, R(1) + 284);
                    FS(3, F(2) * F(3));
                    LFS(4, R(1) + 252);
                    LFS(2, R(1) + 268);
                    FS(4, F(4) - F(5));
                    FS(2, F(2) - F(3));
                    FS(0, F(0) - F(1));
                    STFS(R(1) + 252, 4);
                    STFS(R(1) + 268, 2);
                    STFS(R(1) + 284, 0);
                } else {
                    LFS(3, R(16) + 136);
                    LFS(4, R(1) + 124);
                    LFS(2, R(1) + 128);
                    FS(1, F(1) * F(3));
                    FS(5, F(4) * F(3));
                    LFS(0, R(1) + 284);
                    FS(3, F(2) * F(3));
                    LFS(4, R(1) + 252);
                    LFS(2, R(1) + 268);
                    FS(4, F(4) + F(5));
                    FS(2, F(2) + F(3));
                    FS(0, F(0) + F(1));
                    STFS(R(1) + 252, 4);
                    STFS(R(1) + 268, 2);
                    STFS(R(1) + 284, 0);
                }
            }
        } else {
            { uint32_t ea_ = (R(1) + 480); st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(R(1) + 484);
            if (CMPS(R(0), 1) == 0) {
                LFS(1, R(1) + 284);
                LFS(0, R(16) + 136);
                FS(0, F(1) + F(0));
                STFS(R(1) + 284, 0);
            }
        }
    }
    R(6) = gm_u32(R(17) + 36);
    R(3) = R(15);
    R(4) = R(16);
    R(5) = R(17);
    NV_R(22, R(6) + 156);
    BL(0x8029E7C8u, hle_fn_8029ED70);
    R(4) = gm_u8(R(22) + 169);
    R(5) = 0x43300000u;
    R(0) = gm_u8(R(22) + 170);
    R(3) = R(17);
    R(4) = (uint32_t)(int8_t)R(4);
    R(7) = gm_u8(R(15) + 208);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 480, R(5));
    R(0) = (uint32_t)(int8_t)R(0);
    { uint32_t ea_ = D_I2F_SIGNED_EF60; ctx->f[3].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 484, R(4));
    R(0) = R(0) ^ 0x80000000u;
    R(6) = (uint32_t)-(int32_t)R(7);
    LFS(2, F_100_EF4C);
    { uint32_t ea_ = (R(1) + 480); ctx->f[0].u = ld64(base, ea_); }
    R(4) = R(6) |R(7);
    gm_set_u32(R(1) + 492, R(0));
    NV_R(30, rotl32(R(4), 1) & 0x1u);
    FS(1, F(0) - F(3));
    R(4) = R(1) + 192;
    gm_set_u32(R(1) + 488, R(5));
    { uint32_t ea_ = (R(1) + 488); ctx->f[0].u = ld64(base, ea_); }
    FS(1, F(1) / F(2));
    STFS(R(1) + 8, 1);
    FS(0, F(0) - F(3));
    FS(0, F(0) / F(2));
    STFS(R(1) + 12, 0);
    BL(0x8029E838u, hle_fn_80294440);
    R(4) = R(1) + 192;
    R(3) = R(1) + 240;
    R(5) = R(4);
    BL(0x8029E848u, PSMTXConcat_801C0540);
    R(3) = R(1) + 192;
    R(4) = 0;
    BL(0x8029E854u, hle_fn_802966F0);
    ctx->f[26].u = ctx->f[1].u;
    R(3) = R(1) + 192;
    R(4) = 1;
    BL(0x8029E864u, hle_fn_802966F0);
    ctx->f[27].u = ctx->f[1].u;
    R(5) = R(17);
    R(3) = R(1) + 288;
    R(4) = R(1) + 240;
    BL(0x8029E878u, hle_fn_8029CFC0);
    R(12) = gm_u32(R(15) + 0);
    R(3) = R(15);
    R(4) = R(17);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x8029E890u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(15) + 0);
    NV_R(21, R(3));
    R(0) = gm_u16(R(22) + 0);
    R(3) = R(15);
    R(12) = gm_u32(R(12) + 16);
    R(4) = R(0) & 0x800u;
    ctx->ctr = R(12);
    ctx->lr = 0x8029E8B0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(15) + 0);
    NV_R(14, R(3));
    R(0) = gm_u16(R(22) + 0);
    R(3) = R(15);
    R(12) = gm_u32(R(12) + 20);
    R(4) = R(0) & 0x800u;
    ctx->ctr = R(12);
    ctx->lr = 0x8029E8D0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = R(14);
    NV_R(20, R(3));
    R(3) = R(17);
    NV_R(19, 1);
    ctx->ctr = R(12);
    ctx->lr = 0x8029E8E8u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(29, F_0_EF48);
    NV_R(18, R(3));
    LFS(30, F_0_5_EF70);
    NV_R(14, R(1) + 136);
    LFS(31, F_1_EF50);
    NV_R(25, R(1) + 52);
    LFS(28, F_1_19209EM07_EF54);
    NV_R(24, R(1) + 40);
    NV_R(23, R(1) + 28);
    NV_R(29, R(1) + 100);
    NV_R(28, R(1) + 88);
    NV_R(27, R(1) + 76);
    NV_R(26, R(1) + 64);
    NV_R(31, 0xCC010000u);
    for (;;) {
        if (CMPS(R(18), 0) != 0) {
            GM_LOOP();
            R(0) = gm_u32(R(18) + 12);
            if (CMPS(R(0), 1) == 0) {
                LFS(2, R(18) + 48);
                LFS(1, R(18) + 56);
                R(4) = gm_u32(R(18) + 200);
                FS(3, F(2) * F(1));
                LFS(0, R(4) + 88);
                FS(25, F(3) * F(0));
                cr_fcmp(ctx, 0, F(25), F(28));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = gm_u32(R(4) + 36);
                    R(0) = gm_u16(R(3) + 156);
                    R(0) = R(0) & 0x6000u;
                    if (CMPS(R(0), 16384) == 0) {
                        LFS(0, R(18) + 52);
                        FS(3, F(0) * F(1));
                    } else {
                        if (CMPS(R(0), 8192) == 0) {
                            LFS(0, R(18) + 60);
                            FS(3, F(2) * F(0));
                        } else {
                            if (CMPS(R(0), 24576) != 0) {
                                LFS(1, R(18) + 52);
                                LFS(0, R(18) + 60);
                                FS(3, F(1) * F(0));
                            }
                        }
                    }
                    LFS(0, R(4) + 92);
                    FS(24, F(3) * F(0));
                    cr_fcmp(ctx, 0, F(24), F(28));
                    if (!CR_BIT(ctx, 0)) {
                        R(3) = R(15);
                        R(4) = R(18);
                        R(5) = R(22);
                        R(6) = R(16);
                        R(7) = R(19);
                        R(8) = 0;
                        BL(0x8029E9CCu, hle_fn_8029BAB0);
                        R(12) = R(21);
                        R(5) = R(18);
                        R(3) = R(1) + 148;
                        R(4) = R(1) + 288;
                        NV_R(19, 0);
                        ctx->ctr = R(12);
                        ctx->lr = 0x8029E9E8u; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(3) = R(1) + 148;
                        R(4) = R(1) + 192;
                        R(5) = R(3);
                        BL(0x8029E9F8u, hle_fn_80238420);
                        LFS(1, R(1) + 148);
                        LFS(0, R(1) + 152);
                        FS(1, F(1) * F(1));
                        FS(0, F(0) * F(0));
                        FS(21, F(1) + F(0));
                        cr_fcmp(ctx, 0, F(21), F(29));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (!CR_BIT(ctx, 2)) {
                            ctx->f[1].u = ctx->f[21].u;
                            BL(0x8029EA28u, hle_FrSqrt__Q24nw4r4mathFf);
                            FS(2, F(21) * F(1));
                        } else {
                            ctx->f[2].u = ctx->f[29].u;
                        }
                        cr_fcmp(ctx, 0, F(29), F(2));
                        if (!CR_BIT(ctx, 2)) {
                            FS(3, fres(F(2)));
                            LFS(1, R(1) + 148);
                            LFS(0, R(1) + 152);
                            { double a_ = frsp(F(3) + F(3)), b_ = frsp(ctx->ps1[3] + ctx->ps1[3]); F(4) = a_; ctx->ps1[4] = b_; }
                            { double a_ = frsp(F(3) * F(3)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3]); F(3) = a_; ctx->ps1[3] = b_; }
                            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                            { double a_ = frsp(-(F(2) * F(3) - F(4))), b_ = frsp(-(ctx->ps1[2] * ctx->ps1[3] - ctx->ps1[4])); F(3) = a_; ctx->ps1[3] = b_; }
                            FS(22, F(1) * F(3));
                            FS(23, F(0) * F(3));
                        } else {
                            ctx->f[22].u = ctx->f[29].u;
                            LFS(23, F_1_EF50);
                        }
                        R(0) = gm_u8(R(22) + 176);
                        LFS(21, F_1_EF50);
                        if (CMPS(R(0), 0) != 0) {
                            { uint32_t ea_ = (R(18) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
                            R(3) = R(1) + 112;
                            { uint32_t ea_ = (R(18) + 184); psq_l(ctx, base, 1, ea_, 0, 0); }
                            { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
                            { uint32_t ea_ = (R(18) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
                            { uint32_t ea_ = (R(18) + 192); psq_l(ctx, base, 1, ea_, 1, 0); }
                            { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                            { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
                            LFS(1, R(1) + 116);
                            { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                            LFS(2, R(1) + 112);
                            LFS(0, R(1) + 120);
                            STFS(R(1) + 140, 1);
                            STFS(R(1) + 144, 0);
                            { uint32_t ea_ = (R(14) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
                            STFS(R(1) + 136, 2);
                            { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                            { uint32_t ea_ = (R(14) + 0); psq_l(ctx, base, 0, ea_, 1, 0); }
                            { double a_ = frsp(F(0) * F(0) + F(1)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0] + ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
                            { double a_ = frsp(F(0) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(20) = a_; ctx->ps1[20] = b_; }
                            cr_fcmp(ctx, 0, F(20), F(29));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (!CR_BIT(ctx, 2)) {
                                ctx->f[1].u = ctx->f[20].u;
                                BL(0x8029EAE0u, hle_FrSqrt__Q24nw4r4mathFf);
                                FS(0, F(20) * F(1));
                            } else {
                                ctx->f[0].u = ctx->f[29].u;
                            }
                            FS(0, F(30) * F(0));
                            FS(0, F(0) / F(24));
                            FS(21, F(21) + F(0));
                        }
                        R(3) = R(1) + 192;
                        R(4) = R(18) + 172;
                        R(5) = R(1) + 16;
                        BL(0x8029EB00u, PSMTXMultVec_801C1160);
                        LFS(8, R(1) + 12);
                        FS(11, F(26) * F(23));
                        LFS(3, R(1) + 8);
                        FS(0, F(26) * F(22));
                        FS(1, F(21) + F(8));
                        LFS(5, R(1) + 24);
                        FS(2, F(25) * F(3));
                        FS(10, F(27) * F(23));
                        STFS(R(1) + 36, 5);
                        FS(1, F(1) - F(31));
                        FS(7, F(3) - F(2));
                        LFS(3, R(1) + 16);
                        FS(9, F(27) * F(22));
                        FS(4, F(24) * F(1));
                        LFS(6, R(1) + 20);
                        FS(5, F(11) * F(7));
                        FS(1, F(9) * F(24));
                        STFS(R(1) + 48, 29);
                        FS(4, F(4) - F(8));
                        FS(8, F(0) * F(7));
                        STFS(R(1) + 60, 29);
                        FS(2, F(10) * F(24));
                        FS(7, F(10) * F(4));
                        R(3) = 128;
                        FS(4, F(9) * F(4));
                        FS(10, F(11) * F(25));
                        R(4) = 0;
                        FS(9, F(21) * F(1));
                        FS(4, F(5) + F(4));
                        R(5) = 4;
                        FS(7, F(8) - F(7));
                        FS(1, F(10) - F(9));
                        FS(3, F(3) + F(4));
                        FS(4, F(0) * F(25));
                        STFS(R(1) + 40, 1);
                        FS(0, F(21) * F(2));
                        FS(5, F(6) + F(7));
                        STFS(R(1) + 28, 3);
                        FS(1, F(10) + F(9));
                        FS(2, F(4) + F(0));
                        STFS(R(1) + 32, 5);
                        FS(0, F(4) - F(0));
                        STFS(R(1) + 52, 1);
                        STFS(R(1) + 44, 2);
                        STFS(R(1) + 56, 0);
                        BL(0x8029EBB8u, GXBegin_801C5570);
                        { uint32_t ea_ = (R(23) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                        { uint32_t ea_ = (R(24) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (R(23) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (R(24) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(0, R(1) + 100);
                        STFS(R(31) - 32768, 0);
                        LFS(1, R(1) + 104);
                        { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        STFS(R(31) - 32768, 1);
                        LFS(0, R(1) + 108);
                        STFS(R(31) - 32768, 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 0;
                            gm_set_u8(R(31) - 32768, R(0));
                        }
                        { uint32_t ea_ = (R(23) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (R(23) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(0, R(1) + 88);
                        STFS(R(31) - 32768, 0);
                        LFS(1, R(1) + 92);
                        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        STFS(R(31) - 32768, 1);
                        LFS(0, R(1) + 96);
                        STFS(R(31) - 32768, 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 1;
                            gm_set_u8(R(31) - 32768, R(0));
                        }
                        { uint32_t ea_ = (R(23) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                        { uint32_t ea_ = (R(24) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (R(23) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (R(24) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (R(27) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(0, R(1) + 76);
                        STFS(R(31) - 32768, 0);
                        LFS(1, R(1) + 80);
                        { uint32_t ea_ = (R(27) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        STFS(R(31) - 32768, 1);
                        LFS(0, R(1) + 84);
                        STFS(R(31) - 32768, 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 2;
                            gm_set_u8(R(31) - 32768, R(0));
                        }
                        { uint32_t ea_ = (R(23) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                        { uint32_t ea_ = (R(25) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                        { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (R(23) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                        { uint32_t ea_ = (R(25) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
                        { uint32_t ea_ = (R(26) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(0, R(1) + 64);
                        STFS(R(31) - 32768, 0);
                        LFS(1, R(1) + 68);
                        { uint32_t ea_ = (R(26) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                        STFS(R(31) - 32768, 1);
                        LFS(0, R(1) + 72);
                        STFS(R(31) - 32768, 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 3;
                            gm_set_u8(R(31) - 32768, R(0));
                        }
                    }
                }
            }
            R(12) = R(20);
            R(3) = R(17);
            R(4) = R(18);
            ctx->ctr = R(12);
            ctx->lr = 0x8029ECECu; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(18, R(3));
        } else {
            break;
        }
    }
    R(11) = R(1) + 576;
    BL(0x8029ED60u, __restore_gpr_802DCD8C);
}

/* 0x8029EE40: a leaf */
static void lyef_9ee40(GM_CTX) {
    R(3) = gm_u32(R(4) + 36);
    R(0) = gm_u8(R(3) + 330);
    if (CMPS(R(0), 0) == 0) {
        R(3) = GM_HA(FN_8029EEC0);
        R(3) = FN_8029EEC0;
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(3) = GM_HA(FN_8029EFA0);
            R(3) = FN_8029EFA0;
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(3) = GM_HA(FN_8029F060);
                R(3) = FN_8029F060;
            } else {
                if (CMPS(R(0), 3) == 0) {
                    R(3) = GM_HA(FN_8029F080);
                    R(3) = FN_8029F080;
                } else {
                    if (CMPS(R(0), 4) == 0) {
                        R(3) = GM_HA(FN_8029F1A0);
                        R(3) = FN_8029F1A0;
                    } else {
                        R(3) = GM_HA(FN_8029EEC0);
                        R(3) = FN_8029EEC0;
                    }
                }
            }
        }
    }
}

/* 0x8029EFA0: calls nw4r::math::FrSqrt; a 16-byte frame */
static void lyef_9efa0(GM_CTX) {
    I2_FN(0x8029EFA0u);
    LFS(0, F_1_19209EM07_EF54);
    NV_R(31, R(4));
    NV_R(30, R(3));
    { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 164); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 172); psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 1, 0); }
    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(3) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(3) * F(3) + F(1)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x8029F008u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 152);
        STFS(R(30) + 0, 0);
        LFS(0, R(31) + 156);
        STFS(R(30) + 4, 0);
        LFS(0, R(31) + 160);
        STFS(R(30) + 8, 0);
    }
}

/* 0x8029F060: a leaf */
static void lyef_9f060(GM_CTX) {
    LFS(0, R(4) + 152);
    STFS(R(3) + 0, 0);
    LFS(0, R(4) + 156);
    STFS(R(3) + 4, 0);
    LFS(0, R(4) + 160);
    STFS(R(3) + 8, 0);
}

/* 0x8029F080: calls nw4r::math::FrSqrt; a 16-byte frame */
static void lyef_9f080(GM_CTX) {
    I2_FN(0x8029F080u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(6) = gm_u32(R(4) + 0);
    R(0) = gm_u16(R(6) + 66);
    R(7) = gm_u32(R(5) + R(0));
    for (;;) {
        if (CMPS(R(7), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(7) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(6) + 66);
                R(7) = gm_u32(R(7) + R(0));
            } else {
                break;
            }
        }
    }
    if (CMPS(R(7), 0) == 0) {
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (R(4) + 164); psq_l(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(4) + 172); psq_l(ctx, base, 0, ea_, 1, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        { uint32_t ea_ = (R(7) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (R(7) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 0, ea_, 1, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    }
    { uint32_t ea_ = (R(3) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    LFS(0, F_1_19209EM07_EF54);
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x8029F144u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 152);
        STFS(R(30) + 0, 0);
        LFS(0, R(31) + 156);
        STFS(R(30) + 4, 0);
        LFS(0, R(31) + 160);
        STFS(R(30) + 8, 0);
    }
}

/* 0x8029F1A0: calls nw4r::math::FrSqrt; a 80-byte frame */
static void lyef_9f1a0(GM_CTX) {
    I2_FN(0x8029F1A0u);
    R(6) = gm_u32(R(4) + 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    NV_R(27, R(5));
    R(0) = gm_u16(R(6) + 66);
    R(4) = gm_u32(R(5) + R(0));
    for (;;) {
        if (CMPS(R(4), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(4) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(6) + 66);
                R(4) = gm_u32(R(4) + R(0));
            } else {
                break;
            }
        }
    }
    R(0) = gm_u16(R(6) + 66);
    R(3) = R(5) + R(0);
    NV_R(29, gm_u32(R(3) + 4));
    for (;;) {
        if (CMPS(R(29), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(29) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(6) + 66);
                R(3) = R(29) + R(0);
                NV_R(29, gm_u32(R(3) + 4));
            } else {
                break;
            }
        }
    }
    LFS(0, F_0_EF48);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    STFS(R(1) + 44, 0);
    STFS(R(1) + 48, 0);
    STFS(R(1) + 52, 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = (R(4) + 172); psq_l(ctx, base, 3, ea_, 0, 0); }
        NV_R(28, R(1) + 44);
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
        LFS(0, F_1_19209EM07_EF54);
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(4) + 180); psq_l(ctx, base, 3, ea_, 1, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            BL(0x8029F288u, hle_FrSqrt__Q24nw4r4mathFf);
            { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            R(0) = 1;
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
        } else {
            R(0) = 0;
        }
        if (CMPS(R(0), 0) == 0) {
            LFS(0, F_0_EF48);
            STFS(R(1) + 20, 0);
            STFS(R(1) + 24, 0);
            STFS(R(1) + 28, 0);
            STFS(R(1) + 44, 0);
            STFS(R(1) + 48, 0);
            STFS(R(1) + 52, 0);
        }
    }
    LFS(0, F_0_EF48);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    STFS(R(1) + 32, 0);
    STFS(R(1) + 36, 0);
    STFS(R(1) + 40, 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = (R(29) + 172); psq_l(ctx, base, 3, ea_, 0, 0); }
        NV_R(28, R(1) + 32);
        { uint32_t ea_ = (R(27) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
        LFS(0, F_1_19209EM07_EF54);
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(29) + 180); psq_l(ctx, base, 3, ea_, 1, 0); }
        { uint32_t ea_ = (R(27) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            BL(0x8029F330u, hle_FrSqrt__Q24nw4r4mathFf);
            { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            R(0) = 1;
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
        } else {
            R(0) = 0;
        }
        if (CMPS(R(0), 0) == 0) {
            LFS(0, F_0_EF48);
            STFS(R(1) + 8, 0);
            STFS(R(1) + 12, 0);
            STFS(R(1) + 16, 0);
            STFS(R(1) + 32, 0);
            STFS(R(1) + 36, 0);
            STFS(R(1) + 40, 0);
        }
    }
    R(4) = R(1) + 32;
    R(3) = R(1) + 44;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    LFS(0, F_1_19209EM07_EF54);
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x8029F3C4u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 152);
        STFS(R(30) + 0, 0);
        LFS(0, R(31) + 156);
        STFS(R(30) + 4, 0);
        LFS(0, R(31) + 160);
        STFS(R(30) + 8, 0);
    }
    R(11) = R(1) + 80;
}

/* 0x8029F420: calls __dl__FPv; a 16-byte frame */
static void lyef_9f420(GM_CTX) {
    I2_FN(0x8029F420u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8029F448u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* ================================================================== nw4r::ef::DrawDirectionalStrategy (by use) */

/* 0x802A0910: a leaf */
static void lyef_a0910(GM_CTX) {
    { uint32_t ea_ = (R(3) + 4); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(0) * F(1)), b_ = frsp(ctx->ps1[0] * ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 0); }
    { double a_ = frsp(F(2) * F(1) + F(0)), b_ = frsp(ctx->ps1[2] * ctx->ps1[1] + ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(1) + ctx->ps1[0]), b_ = frsp(ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
}

/* 0x802A09F0: a leaf; a 32-byte frame */
static void lyef_a09f0(GM_CTX) {
    GM_FN(0x802A09F0u); GM_NV_KEEP;
    { uint32_t ea_ = (R(3) + 172); psq_l(ctx, base, 0, ea_, 0, 0); }
    R(5) = R(1) + 8;
    { uint32_t ea_ = (R(3) + 184); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
    { uint32_t ea_ = (R(3) + 180); psq_l(ctx, base, 0, ea_, 1, 0); }
    { uint32_t ea_ = (R(3) + 192); psq_l(ctx, base, 1, ea_, 1, 0); }
    R(3) = R(4);
    { uint32_t ea_ = (R(5) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
    LFS(2, R(1) + 8);
    { uint32_t ea_ = (R(5) + 8); psq_st(ctx, base, 3, ea_, 1, 0); }
    LFS(1, R(1) + 12);
    LFS(0, R(1) + 16);
    STFS(R(4) + 0, 2);
    STFS(R(4) + 4, 1);
    STFS(R(4) + 8, 0);
}

/* 0x802A0A40: calls nw4r::math::FrSqrt; a 32-byte frame */
static void lyef_a0a40(GM_CTX) {
    I2_FN(0x802A0A40u);
    LFS(0, F_0_EF78);
    ctx->f[31].u = ctx->f[1].u;
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        BL(0x802A0A70u, hle_FrSqrt__Q24nw4r4mathFf);
        FS(0, F(31) * F(1));
    }
    ctx->f[1].u = ctx->f[0].u;
}

/* 0x802A1050: calls PSVECCrossProduct; a 16-byte frame */
static void lyef_a1050(GM_CTX) {
    I2_FN(0x802A1050u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = R(5);
    R(5) = R(31);
    BL(0x802A1074u, PSVECCrossProduct_801C1530);
    R(3) = R(31);
}

/* 0x802A1830: a leaf; a 32-byte frame */
static void lyef_a1830(GM_CTX) {
    GM_FN(0x802A1830u); GM_NV_KEEP;
    LFS(2, R(4) + 176);
    LFS(1, R(4) + 180);
    LFS(0, R(4) + 184);
    STFS(R(1) + 8, 2);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 0);
    STFS(R(3) + 0, 2);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 0);
}

/* 0x802A1860: calls __dl__FPv; a 16-byte frame */
static void lyef_a1860(GM_CTX) {
    I2_FN(0x802A1860u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802A1888u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* ================================================================== nw4r::ef::DrawFreeStrategy / DrawLineStrategy / DrawPointStrategy / DrawStripeStrategy (by use) */

/* 0x802A2290: calls __dl__FPv; a 16-byte frame */
static void lyef_a2290(GM_CTX) {
    I2_FN(0x802A2290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802A22B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x802A2310: calls fn_8029B340, fn_801C5820, GXClearVtxDesc, GXSetVtxDesc, GXSetVtxAttrFmt,
 * GXSetCurrentMtx, fn_80294440, GXGetProjectionv, PSMTXMultVec, fn_802960F0, PSMTXConcat,
 * GXLoadPosMtxImm, nw4r::math::FrSqrt, GXSetLineWidth, fn_8029BAB0, GXBegin; virtual calls; a
 * 304-byte frame */
static void lyef_a2310(GM_CTX) {
    I2_FN(0x802A2310u);
    R(7) = gm_u32(R(5) + 36);
    NV_R(21, R(4));
    NV_R(22, R(5));
    NV_R(20, R(3));
    R(4) = R(22);
    R(6) = R(21);
    R(5) = R(7) + 156;
    BL(0x802A235Cu, hle_fn_8029B340);
    R(3) = 0;
    R(4) = 1;
    R(5) = 1;
    BL(0x802A236Cu, fn_801C5820);
    BL(0x802A2370u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x802A237Cu, GXSetVtxDesc_801C37C0);
    R(0) = gm_u8(R(20) + 208);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 13;
        R(4) = 1;
        BL(0x802A2394u, GXSetVtxDesc_801C37C0);
    }
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x802A23ACu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x802A23C4u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    BL(0x802A23CCu, GXSetCurrentMtx_801C9A60);
    R(5) = gm_u8(R(20) + 208);
    R(3) = R(22);
    R(6) = gm_u32(R(22) + 36);
    R(4) = R(1) + 136;
    R(0) = (uint32_t)-(int32_t)R(5);
    R(0) = R(0) |R(5);
    NV_R(27, R(6) + 156);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    BL(0x802A23F0u, hle_fn_80294440);
    R(3) = gm_u32(R(21) + 0);
    R(0) = gm_u32(R(21) + 4);
    gm_set_u32(R(1) + 92, R(0));
    LFS(1, F_0_EFC8);
    gm_set_u32(R(1) + 88, R(3));
    R(3) = gm_u32(R(21) + 8);
    R(0) = gm_u32(R(21) + 12);
    gm_set_u32(R(1) + 100, R(0));
    gm_set_u32(R(1) + 96, R(3));
    R(3) = gm_u32(R(21) + 16);
    R(0) = gm_u32(R(21) + 20);
    gm_set_u32(R(1) + 108, R(0));
    gm_set_u32(R(1) + 104, R(3));
    R(3) = gm_u32(R(21) + 24);
    R(0) = gm_u32(R(21) + 28);
    gm_set_u32(R(1) + 116, R(0));
    gm_set_u32(R(1) + 112, R(3));
    R(3) = gm_u32(R(21) + 32);
    R(0) = gm_u32(R(21) + 36);
    gm_set_u32(R(1) + 124, R(0));
    gm_set_u32(R(1) + 120, R(3));
    R(3) = gm_u32(R(21) + 40);
    R(0) = gm_u32(R(21) + 44);
    gm_set_u32(R(1) + 132, R(0));
    gm_set_u32(R(1) + 128, R(3));
    LFS(0, R(21) + 136);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(1) + 60;
        BL(0x802A2468u, GXGetProjectionv_801C9900);
        LFS(0, R(1) + 60);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 184); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 188);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(21);
            R(4) = R(21) + 140;
            R(5) = R(1) + 24;
            BL(0x802A24A4u, PSMTXMultVec_801C1160);
            R(3) = R(1) + 24;
            R(4) = R(3);
            BL(0x802A24B0u, hle_fn_802960F0);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(1) + 132);
                LFS(0, R(21) + 136);
                FS(0, F(1) + F(0));
                STFS(R(1) + 132, 0);
            } else {
                LFS(1, R(1) + 32);
                LFS(0, F_0_EFC8);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    LFS(3, R(21) + 136);
                    LFS(4, R(1) + 24);
                    LFS(2, R(1) + 28);
                    FS(1, F(1) * F(3));
                    FS(5, F(4) * F(3));
                    LFS(0, R(1) + 132);
                    FS(3, F(2) * F(3));
                    LFS(4, R(1) + 100);
                    LFS(2, R(1) + 116);
                    FS(4, F(4) - F(5));
                    FS(2, F(2) - F(3));
                    FS(0, F(0) - F(1));
                    STFS(R(1) + 100, 4);
                    STFS(R(1) + 116, 2);
                    STFS(R(1) + 132, 0);
                } else {
                    LFS(3, R(21) + 136);
                    LFS(4, R(1) + 24);
                    LFS(2, R(1) + 28);
                    FS(1, F(1) * F(3));
                    FS(5, F(4) * F(3));
                    LFS(0, R(1) + 132);
                    FS(3, F(2) * F(3));
                    LFS(4, R(1) + 100);
                    LFS(2, R(1) + 116);
                    FS(4, F(4) + F(5));
                    FS(2, F(2) + F(3));
                    FS(0, F(0) + F(1));
                    STFS(R(1) + 100, 4);
                    STFS(R(1) + 116, 2);
                    STFS(R(1) + 132, 0);
                }
            }
        } else {
            { uint32_t ea_ = (R(1) + 184); st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(R(1) + 188);
            if (CMPS(R(0), 1) == 0) {
                LFS(1, R(1) + 132);
                LFS(0, R(21) + 136);
                FS(0, F(1) + F(0));
                STFS(R(1) + 132, 0);
            }
        }
    }
    R(3) = R(1) + 88;
    R(4) = R(1) + 136;
    R(5) = R(3);
    BL(0x802A2580u, PSMTXConcat_801C0540);
    R(3) = R(1) + 88;
    R(4) = 0;
    BL(0x802A258Cu, GXLoadPosMtxImm_801C9940);
    R(12) = gm_u32(R(20) + 0);
    R(3) = R(20);
    R(0) = gm_u16(R(27) + 0);
    R(12) = gm_u32(R(12) + 16);
    R(4) = R(0) & 0x800u;
    ctx->ctr = R(12);
    ctx->lr = 0x802A25A8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(20) + 0);
    NV_R(19, R(3));
    R(0) = gm_u16(R(27) + 0);
    R(3) = R(20);
    R(12) = gm_u32(R(12) + 20);
    R(4) = R(0) & 0x800u;
    ctx->ctr = R(12);
    ctx->lr = 0x802A25C8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = R(19);
    NV_R(26, R(3));
    R(3) = R(22);
    NV_R(25, 0);
    NV_R(24, 1);
    ctx->ctr = R(12);
    ctx->lr = 0x802A25E4u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(31, F_6_EFD0);
    NV_R(23, R(3));
    LFS(30, F_1_19209EM07_EFCC);
    NV_R(30, R(1) + 12);
    NV_R(29, R(1) + 36);
    NV_R(28, R(1) + 48);
    NV_R(19, 0xCC010000u);
    for (;;) {
        if (CMPS(R(23), 0) != 0) {
            GM_LOOP();
            LFS(1, R(23) + 48);
            LFS(0, R(23) + 56);
            R(3) = gm_u32(R(23) + 200);
            FS(1, F(1) * F(0));
            LFS(0, R(3) + 88);
            FS(0, F(1) * F(0));
            STFS(R(1) + 8, 0);
            cr_fcmp(ctx, 0, F(0), F(30));
            if (!CR_BIT(ctx, 0)) {
                R(4) = gm_u32(R(23) + 200);
                R(3) = gm_u32(R(4) + 36);
                R(0) = gm_u16(R(3) + 156);
                R(0) = R(0) & 0x6000u;
                if (CMPS(R(0), 16384) == 0) {
                    LFS(1, R(23) + 52);
                    LFS(0, R(23) + 56);
                    FS(1, F(1) * F(0));
                } else {
                    if (CMPS(R(0), 8192) == 0) {
                        LFS(1, R(23) + 48);
                        LFS(0, R(23) + 60);
                        FS(1, F(1) * F(0));
                    } else {
                        if (CMPS(R(0), 24576) == 0) {
                            LFS(1, R(23) + 48);
                            LFS(0, R(23) + 56);
                            FS(1, F(1) * F(0));
                        } else {
                            LFS(1, R(23) + 52);
                            LFS(0, R(23) + 60);
                            FS(1, F(1) * F(0));
                        }
                    }
                }
                LFS(0, R(4) + 92);
                FS(29, F(1) * F(0));
                cr_fcmp(ctx, 0, F(29), F(30));
                if (!CR_BIT(ctx, 0)) {
                    { uint32_t ea_ = (R(23) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
                    { uint32_t ea_ = (R(23) + 184); psq_l(ctx, base, 1, ea_, 0, 0); }
                    R(4) = gm_u32(R(23) + 172);
                    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(23) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
                    { uint32_t ea_ = (R(23) + 192); psq_l(ctx, base, 1, ea_, 1, 0); }
                    { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
                    R(3) = gm_u32(R(23) + 176);
                    LFS(1, R(1) + 16);
                    { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    LFS(2, R(1) + 12);
                    LFS(0, R(1) + 20);
                    STFS(R(1) + 40, 1);
                    R(0) = gm_u32(R(23) + 180);
                    STFS(R(1) + 44, 0);
                    { uint32_t ea_ = (R(29) + 4); psq_l(ctx, base, 0, ea_, 0, 0); }
                    STFS(R(1) + 36, 2);
                    { double a_ = frsp(F(0) * F(0)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 1, ea_, 1, 0); }
                    gm_set_u32(R(1) + 48, R(4));
                    { double a_ = frsp(F(1) * F(1) + F(0)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
                    gm_set_u32(R(1) + 52, R(3));
                    { double a_ = frsp(F(1) + ctx->ps1[0]), b_ = frsp(ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
                    gm_set_u32(R(1) + 56, R(0));
                    cr_fcmp(ctx, 0, F(1), F(30));
                    if (!CR_BIT(ctx, 0)) {
                        BL(0x802A2718u, hle_FrSqrt__Q24nw4r4mathFf);
                        { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                        R(0) = 1;
                        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(29) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
                        { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    } else {
                        R(0) = 0;
                    }
                    if (CMPS(R(0), 0) != 0) {
                        { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
                        { double a_ = frsp(F(0) * F(29)), b_ = frsp(ctx->ps1[0] * F(29)); F(2) = a_; ctx->ps1[2] = b_; }
                        { uint32_t ea_ = (R(29) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
                        LFS(1, R(1) + 8);
                        { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                        { double a_ = frsp(F(0) * F(29)), b_ = frsp(ctx->ps1[0] * F(29)); F(2) = a_; ctx->ps1[2] = b_; }
                        LFS(0, STR_80429AE8);
                        { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                        cr_fcmp(ctx, 0, F(1), F(0));
                        { double a_ = frsp(F(4) - F(3)), b_ = frsp(ctx->ps1[4] - ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 4, ea_, 1, 0); }
                        { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                        { double a_ = frsp(F(4) - F(2)), b_ = frsp(ctx->ps1[4] - ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
                        { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                        if (!CR_BIT(ctx, 0)) {
                            R(3) = STR_80429AE8;
                        } else {
                            R(3) = R(1) + 8;
                        }
                        LFS(0, R(3) + 0);
                        FS(0, F(31) * F(0));
                        ctx->f[0].u = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = (R(1) + 184); st64(base, ea_, ctx->f[0].u); }
                        R(4) = gm_u32(R(1) + 188);
                        R(3) = R(4) & 0xFFu;
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = R(25) & 0xFFu;
                            if (CMPU(R(0), R(3)) == 0) {
                                R(3) = R(20);
                                R(4) = R(23);
                                R(5) = R(27);
                                R(6) = R(21);
                                R(7) = R(24);
                                R(8) = 0;
                                BL(0x802A27F8u, hle_fn_8029BAB0);
                            } else {
                                NV_R(25, R(4));
                                R(4) = 5;
                                BL(0x802A27BCu, GXSetLineWidth_801C57A0);
                                R(3) = R(20);
                                R(4) = R(23);
                                R(5) = R(27);
                                R(6) = R(21);
                                R(7) = R(24);
                                R(8) = 1;
                                BL(0x802A27D8u, hle_fn_8029BAB0);
                            }
                            NV_R(24, 0);
                            R(3) = 168;
                            R(4) = 0;
                            R(5) = 2;
                            BL(0x802A280Cu, GXBegin_801C5570);
                            LFS(0, R(1) + 48);
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            STFS(R(19) - 32768, 0);
                            LFS(0, R(1) + 52);
                            STFS(R(19) - 32768, 0);
                            LFS(0, R(1) + 56);
                            STFS(R(19) - 32768, 0);
                            if (!CR_BIT(ctx, 2)) {
                                LFS(0, F_0_EFC8);
                                STFS(R(19) - 32768, 0);
                                LFS(0, F_0_EFC8);
                                STFS(R(19) - 32768, 0);
                            }
                            LFS(0, R(1) + 36);
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            STFS(R(19) - 32768, 0);
                            LFS(0, R(1) + 40);
                            STFS(R(19) - 32768, 0);
                            LFS(0, R(1) + 44);
                            STFS(R(19) - 32768, 0);
                            if (!CR_BIT(ctx, 2)) {
                                LFS(0, F_0_EFC8);
                                STFS(R(19) - 32768, 0);
                                LFS(0, F_1_EFD4);
                                STFS(R(19) - 32768, 0);
                            }
                        }
                    }
                }
            }
            R(12) = R(26);
            R(3) = R(22);
            R(4) = R(23);
            ctx->ctr = R(12);
            ctx->lr = 0x802A2880u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(23, R(3));
        } else {
            break;
        }
    }
    R(11) = R(1) + 256;
    BL(0x802A28ACu, __restore_gpr_entry_802DCDA0);
}

/* 0x802A28C0: calls __dl__FPv; a 16-byte frame */
static void lyef_a28c0(GM_CTX) {
    I2_FN(0x802A28C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802A28E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x802A2940: calls fn_8029B340, fn_801C5820, GXClearVtxDesc, GXSetVtxDesc, GXSetVtxAttrFmt,
 * GXSetCurrentMtx, fn_80294440, GXGetProjectionv, PSMTXMultVec, fn_802960F0, PSMTXConcat,
 * GXLoadPosMtxImm, GXSetPointSize, fn_8029BAB0, GXBegin; virtual calls; a 240-byte frame */
static void lyef_a2940(GM_CTX) {
    I2_FN(0x802A2940u);
    R(7) = gm_u32(R(5) + 36);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(27, R(3));
    R(4) = R(29);
    R(6) = R(28);
    R(5) = R(7) + 156;
    BL(0x802A2984u, hle_fn_8029B340);
    R(3) = 0;
    R(4) = 1;
    R(5) = 1;
    BL(0x802A2994u, fn_801C5820);
    BL(0x802A2998u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x802A29A4u, GXSetVtxDesc_801C37C0);
    R(0) = gm_u8(R(27) + 208);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 13;
        R(4) = 1;
        BL(0x802A29BCu, GXSetVtxDesc_801C37C0);
    }
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x802A29D4u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x802A29ECu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    BL(0x802A29F4u, GXSetCurrentMtx_801C9A60);
    R(5) = gm_u8(R(27) + 208);
    R(3) = R(29);
    R(6) = gm_u32(R(29) + 36);
    R(4) = R(1) + 104;
    R(0) = (uint32_t)-(int32_t)R(5);
    R(0) = R(0) |R(5);
    NV_R(30, R(6) + 156);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    BL(0x802A2A18u, hle_fn_80294440);
    R(3) = gm_u32(R(28) + 0);
    R(0) = gm_u32(R(28) + 4);
    gm_set_u32(R(1) + 60, R(0));
    LFS(1, F_0_EFD8);
    gm_set_u32(R(1) + 56, R(3));
    R(3) = gm_u32(R(28) + 8);
    R(0) = gm_u32(R(28) + 12);
    gm_set_u32(R(1) + 68, R(0));
    gm_set_u32(R(1) + 64, R(3));
    R(3) = gm_u32(R(28) + 16);
    R(0) = gm_u32(R(28) + 20);
    gm_set_u32(R(1) + 76, R(0));
    gm_set_u32(R(1) + 72, R(3));
    R(3) = gm_u32(R(28) + 24);
    R(0) = gm_u32(R(28) + 28);
    gm_set_u32(R(1) + 84, R(0));
    gm_set_u32(R(1) + 80, R(3));
    R(3) = gm_u32(R(28) + 32);
    R(0) = gm_u32(R(28) + 36);
    gm_set_u32(R(1) + 92, R(0));
    gm_set_u32(R(1) + 88, R(3));
    R(3) = gm_u32(R(28) + 40);
    R(0) = gm_u32(R(28) + 44);
    gm_set_u32(R(1) + 100, R(0));
    gm_set_u32(R(1) + 96, R(3));
    LFS(0, R(28) + 136);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(1) + 24;
        BL(0x802A2A90u, GXGetProjectionv_801C9900);
        LFS(0, R(1) + 24);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 152); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 156);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(28);
            R(4) = R(28) + 140;
            R(5) = R(1) + 12;
            BL(0x802A2ACCu, PSMTXMultVec_801C1160);
            R(3) = R(1) + 12;
            R(4) = R(3);
            BL(0x802A2AD8u, hle_fn_802960F0);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(1) + 100);
                LFS(0, R(28) + 136);
                FS(0, F(1) + F(0));
                STFS(R(1) + 100, 0);
            } else {
                LFS(1, R(1) + 20);
                LFS(0, F_0_EFD8);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    LFS(3, R(28) + 136);
                    LFS(4, R(1) + 12);
                    LFS(2, R(1) + 16);
                    FS(1, F(1) * F(3));
                    FS(5, F(4) * F(3));
                    LFS(0, R(1) + 100);
                    FS(3, F(2) * F(3));
                    LFS(4, R(1) + 68);
                    LFS(2, R(1) + 84);
                    FS(4, F(4) - F(5));
                    FS(2, F(2) - F(3));
                    FS(0, F(0) - F(1));
                    STFS(R(1) + 68, 4);
                    STFS(R(1) + 84, 2);
                    STFS(R(1) + 100, 0);
                } else {
                    LFS(3, R(28) + 136);
                    LFS(4, R(1) + 12);
                    LFS(2, R(1) + 16);
                    FS(1, F(1) * F(3));
                    FS(5, F(4) * F(3));
                    LFS(0, R(1) + 100);
                    FS(3, F(2) * F(3));
                    LFS(4, R(1) + 68);
                    LFS(2, R(1) + 84);
                    FS(4, F(4) + F(5));
                    FS(2, F(2) + F(3));
                    FS(0, F(0) + F(1));
                    STFS(R(1) + 68, 4);
                    STFS(R(1) + 84, 2);
                    STFS(R(1) + 100, 0);
                }
            }
        } else {
            { uint32_t ea_ = (R(1) + 152); st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(R(1) + 156);
            if (CMPS(R(0), 1) == 0) {
                LFS(1, R(1) + 100);
                LFS(0, R(28) + 136);
                FS(0, F(1) + F(0));
                STFS(R(1) + 100, 0);
            }
        }
    }
    R(3) = R(1) + 56;
    R(4) = R(1) + 104;
    R(5) = R(3);
    BL(0x802A2BA8u, PSMTXConcat_801C0540);
    R(3) = R(1) + 56;
    R(4) = 0;
    BL(0x802A2BB4u, GXLoadPosMtxImm_801C9940);
    R(12) = gm_u32(R(27) + 0);
    R(3) = R(27);
    R(0) = gm_u16(R(30) + 0);
    R(12) = gm_u32(R(12) + 16);
    R(4) = R(0) & 0x800u;
    ctx->ctr = R(12);
    ctx->lr = 0x802A2BD0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(27) + 0);
    NV_R(26, R(3));
    R(0) = gm_u16(R(30) + 0);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 20);
    R(4) = R(0) & 0x800u;
    ctx->ctr = R(12);
    ctx->lr = 0x802A2BF0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = R(26);
    NV_R(25, R(3));
    R(3) = R(29);
    NV_R(24, 0);
    NV_R(23, 1);
    ctx->ctr = R(12);
    ctx->lr = 0x802A2C0Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(31, F_6_EFE0);
    NV_R(22, R(3));
    LFS(30, F_1_19209EM07_EFDC);
    NV_R(26, 0xCC010000u);
    for (;;) {
        if (CMPS(R(22), 0) != 0) {
            GM_LOOP();
            LFS(1, R(22) + 48);
            LFS(0, R(22) + 56);
            R(3) = gm_u32(R(22) + 200);
            FS(1, F(1) * F(0));
            LFS(0, R(3) + 88);
            FS(1, F(1) * F(0));
            STFS(R(1) + 8, 1);
            cr_fcmp(ctx, 0, F(1), F(30));
            if (!CR_BIT(ctx, 0)) {
                LFS(0, STR_80429AF0);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = STR_80429AF0;
                } else {
                    R(3) = R(1) + 8;
                }
                LFS(0, R(3) + 0);
                FS(0, F(31) * F(0));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (R(1) + 152); st64(base, ea_, ctx->f[0].u); }
                R(4) = gm_u32(R(1) + 156);
                R(3) = R(4) & 0xFFu;
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(24) & 0xFFu;
                    if (CMPU(R(0), R(3)) == 0) {
                        R(3) = R(27);
                        R(4) = R(22);
                        R(5) = R(30);
                        R(6) = R(28);
                        R(7) = R(23);
                        R(8) = 0;
                        BL(0x802A2CCCu, hle_fn_8029BAB0);
                    } else {
                        NV_R(24, R(4));
                        R(4) = 5;
                        BL(0x802A2C90u, GXSetPointSize_801C57E0);
                        R(3) = R(27);
                        R(4) = R(22);
                        R(5) = R(30);
                        R(6) = R(28);
                        R(7) = R(23);
                        R(8) = 1;
                        BL(0x802A2CACu, hle_fn_8029BAB0);
                    }
                    NV_R(23, 0);
                    R(3) = 184;
                    R(4) = 0;
                    R(5) = 1;
                    BL(0x802A2CE0u, GXBegin_801C5570);
                    LFS(2, R(22) + 180);
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    LFS(1, R(22) + 176);
                    LFS(0, R(22) + 172);
                    STFS(R(26) - 32768, 0);
                    STFS(R(26) - 32768, 1);
                    STFS(R(26) - 32768, 2);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, F_0_EFD8);
                        STFS(R(26) - 32768, 0);
                        LFS(0, F_0_EFD8);
                        STFS(R(26) - 32768, 0);
                    }
                }
            }
            R(12) = R(25);
            R(3) = R(29);
            R(4) = R(22);
            ctx->ctr = R(12);
            ctx->lr = 0x802A2D24u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(22, R(3));
        } else {
            break;
        }
    }
    R(11) = R(1) + 208;
    BL(0x802A2D48u, __restore_gpr_entry_802DCDAC);
}

/* 0x802A2D60: calls __dl__FPv; a 16-byte frame */
static void lyef_a2d60(GM_CTX) {
    I2_FN(0x802A2D60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802A2D88u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x802A35C0: calls PSVECCrossProduct, nw4r::math::FrSqrt, fn_802961E0, PSMTXConcat, fn_80238420;
 * virtual calls; a 336-byte frame */
static void lyef_a35c0(GM_CTX) {
    I2_FN(0x802A35C0u);
    NV_R(27, R(5));
    NV_R(28, R(7));
    NV_R(31, R(4));
    R(12) = R(8);
    ctx->f[28].u = ctx->f[1].u;
    NV_R(29, R(6));
    ctx->f[29].u = ctx->f[2].u;
    R(4) = R(27);
    ctx->f[30].u = ctx->f[3].u;
    R(5) = R(28);
    R(3) = R(1) + 64;
    ctx->ctr = R(12);
    ctx->lr = 0x802A3630u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = R(29) & 0x8u;
    CR0(ctx, R(0));
    NV_R(30, R(1) + 64);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(27) + 200;
        R(5) = R(1) + 16;
        BL(0x802A3660u, PSVECCrossProduct_801C1530);
    } else {
        R(3) = R(30);
        R(4) = R(28) + 204;
        R(5) = R(1) + 16;
        BL(0x802A364Cu, PSVECCrossProduct_801C1530);
    }
    NV_R(29, R(1) + 16);
    LFS(0, F_1_19209EM07_EFF8);
    { uint32_t ea_ = (R(29) + 4); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 1, ea_, 1, 0); }
    { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(1) * F(1) + F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802A3690u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(0) * F(1)), b_ = frsp(ctx->ps1[0] * F(1)); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(29) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
        { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
        { double a_ = frsp(F(0) * F(1)), b_ = frsp(ctx->ps1[0] * F(1)); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(27) + 188);
        STFS(R(1) + 16, 0);
        LFS(0, R(27) + 192);
        STFS(R(1) + 20, 0);
        LFS(0, R(27) + 196);
        STFS(R(1) + 24, 0);
    }
    R(4) = R(30);
    R(3) = R(1) + 16;
    R(5) = R(1) + 28;
    BL(0x802A36DCu, PSVECCrossProduct_801C1530);
    NV_R(30, R(1) + 28);
    LFS(0, F_1_19209EM07_EFF8);
    { uint32_t ea_ = (R(30) + 4); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 1, ea_, 1, 0); }
    { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(1) * F(1) + F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(1) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802A3704u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(0) * F(1)), b_ = frsp(ctx->ps1[0] * F(1)); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
        { double a_ = frsp(F(0) * F(1)), b_ = frsp(ctx->ps1[0] * F(1)); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
    }
    LFS(0, R(1) + 28);
    STFS(R(28) + 204, 0);
    LFS(1, R(28) + 180);
    LFS(0, R(1) + 32);
    STFS(R(28) + 208, 0);
    LFS(4, R(28) + 176);
    LFS(0, R(1) + 36);
    STFS(R(28) + 212, 0);
    LFS(8, R(28) + 172);
    LFS(0, R(1) + 36);
    LFS(2, R(1) + 72);
    LFS(3, R(1) + 24);
    LFS(5, R(1) + 32);
    LFS(6, R(1) + 68);
    LFS(7, R(1) + 20);
    LFS(9, R(1) + 28);
    LFS(10, R(1) + 64);
    LFS(11, R(1) + 16);
    STFS(R(1) + 176, 11);
    STFS(R(1) + 180, 10);
    STFS(R(1) + 184, 9);
    STFS(R(1) + 188, 8);
    STFS(R(1) + 192, 7);
    STFS(R(1) + 196, 6);
    STFS(R(1) + 200, 5);
    STFS(R(1) + 204, 4);
    STFS(R(1) + 208, 3);
    STFS(R(1) + 212, 2);
    STFS(R(1) + 216, 0);
    STFS(R(1) + 220, 1);
    R(3) = gm_u8(R(28) + 154);
    LFS(3, R(28) + 64);
    LFS(1, R(28) + 68);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(0, R(28) + 72);
    STFS(R(1) + 52, 3);
    STFS(R(1) + 56, 1);
    STFS(R(1) + 60, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0x43300000u;
        gm_set_u32(R(1) + 228, R(3));
        { uint32_t ea_ = D_I2F_UNSIGNED_F008; ctx->f[2].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 224, R(0));
        LFS(0, F_0_0245437_EFFC);
        { uint32_t ea_ = (R(1) + 224); ctx->f[1].u = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(0, F(3) + F(0));
        STFS(R(1) + 52, 0);
    }
    R(3) = gm_u8(R(28) + 155);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0x43300000u;
        gm_set_u32(R(1) + 228, R(3));
        { uint32_t ea_ = D_I2F_UNSIGNED_F008; ctx->f[3].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 224, R(0));
        LFS(1, F_0_0245437_EFFC);
        { uint32_t ea_ = (R(1) + 224); ctx->f[2].u = ld64(base, ea_); }
        LFS(0, R(1) + 56);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(1) + 56, 0);
    }
    R(3) = gm_u8(R(28) + 156);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0x43300000u;
        gm_set_u32(R(1) + 228, R(3));
        { uint32_t ea_ = D_I2F_UNSIGNED_F008; ctx->f[3].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 224, R(0));
        LFS(1, F_0_0245437_EFFC);
        { uint32_t ea_ = (R(1) + 224); ctx->f[2].u = ld64(base, ea_); }
        LFS(0, R(1) + 60);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(1) + 60, 0);
    }
    R(4) = gm_u32(R(28) + 200);
    LFS(2, R(28) + 48);
    LFS(1, R(28) + 56);
    R(3) = gm_u32(R(4) + 36);
    LFS(4, R(1) + 52);
    FS(8, F(2) * F(1));
    LFS(3, R(4) + 96);
    R(0) = gm_u16(R(3) + 156);
    FS(7, F(4) + F(3));
    LFS(0, R(4) + 88);
    R(0) = R(0) & 0x6000u;
    LFS(6, R(1) + 56);
    LFS(5, R(4) + 100);
    FS(31, F(8) * F(0));
    FS(5, F(6) + F(5));
    LFS(4, R(1) + 60);
    LFS(3, R(4) + 104);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 16384);
    STFS(R(1) + 52, 7);
    FS(0, F(4) + F(3));
    STFS(R(1) + 56, 5);
    STFS(R(1) + 60, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(28) + 52);
        FS(8, F(0) * F(1));
    } else {
        if (CMPS(R(0), 8192) == 0) {
            LFS(0, R(28) + 60);
            FS(8, F(2) * F(0));
        } else {
            if (CMPS(R(0), 24576) != 0) {
                LFS(1, R(28) + 52);
                LFS(0, R(28) + 60);
                FS(8, F(1) * F(0));
            }
        }
    }
    LFS(0, R(4) + 92);
    R(3) = R(1) + 12;
    LFS(1, R(1) + 56);
    R(4) = R(1) + 8;
    FS(27, F(8) * F(0));
    BL(0x802A3900u, hle_fn_802961E0);
    LFS(3, R(1) + 8);
    R(3) = R(1) + 176;
    LFS(7, R(1) + 12);
    R(4) = R(1) + 128;
    FS(2, F(3) * F(31));
    LFS(1, F_0_F000);
    FS(8, F(7) * F(31));
    LFS(0, F_1_EFEC);
    FS(6, F(3) * F(27));
    STFS(R(1) + 128, 2);
    FS(4, F(28) * F(2));
    STFS(R(1) + 148, 0);
    FS(3, F(7) * F(27));
    R(5) = R(1) + 80;
    ctx->f[2].u = ctx->f[7].u ^ 0x8000000000000000ull;
    STFS(R(1) + 132, 1);
    FS(5, F(28) * F(8));
    STFS(R(1) + 144, 1);
    FS(9, F(2) * F(27));
    FS(2, F(28) - F(4));
    STFS(R(1) + 152, 1);
    FS(7, F(29) - F(5));
    FS(0, F(29) * F(3));
    STFS(R(1) + 156, 1);
    FS(5, F(29) * F(6));
    STFS(R(1) + 136, 9);
    FS(0, F(2) + F(0));
    FS(3, F(7) - F(5));
    STFS(R(1) + 160, 8);
    STFS(R(1) + 140, 0);
    STFS(R(1) + 164, 1);
    STFS(R(1) + 168, 6);
    STFS(R(1) + 172, 3);
    BL(0x802A3988u, PSMTXConcat_801C0540);
    LFS(2, R(1) + 124);
    R(5) = GM_HA(D_804237B0);
    LFS(1, R(1) + 108);
    R(3) = R(31) + 12;
    LFS(0, R(1) + 92);
    R(4) = R(1) + 80;
    STFS(R(1) + 40, 0);
    R(5) = D_804237B0;
    STFS(R(1) + 44, 1);
    STFS(R(1) + 48, 2);
    STFS(R(31) + 0, 0);
    STFS(R(31) + 4, 1);
    STFS(R(31) + 8, 2);
    BL(0x802A39C0u, hle_fn_80238420);
    R(5) = GM_HA(D_804237C8);
    R(3) = R(31) + 24;
    R(4) = R(1) + 80;
    R(5) = D_804237C8;
    BL(0x802A39D4u, hle_fn_80238420);
    STFS(R(31) + 36, 30);
    R(11) = R(1) + 256;
}

/* 0x802A3A20: calls GXBegin; a 256-byte frame */
static void lyef_a3a20(GM_CTX) {
    I2_FN(0x802A3A20u);
    R(9) = 0x43300000u;
    R(0) = R(7) ^ 0x80000000u;
    gm_set_u32(R(1) + 200, R(9));
    NV_R(28, R(4));
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[1].u = ld64(base, ea_); }
    R(3) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    gm_set_u32(R(1) + 204, R(0));
    R(0) = R(3) + 2;
    NV_R(29, R(5));
    NV_R(30, R(6));
    { uint32_t ea_ = (R(1) + 200); ctx->f[0].u = ld64(base, ea_); }
    NV_R(26, R(7));
    gm_set_u32(R(1) + 208, R(9));
    NV_R(31, R(8));
    FS(0, F(0) - F(1));
    R(5) = R(0) & 0xFFFFu;
    R(3) = 152;
    R(4) = 0;
    FS(31, fres(F(0)));
    { double a_ = frsp(F(31) + F(31)), b_ = frsp(ctx->ps1[31] + ctx->ps1[31]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(31) * F(31)), b_ = frsp(ctx->ps1[31] * ctx->ps1[31]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(-(F(0) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[1] - ctx->ps1[2])); F(31) = a_; ctx->ps1[31] = b_; }
    BL(0x802A3A98u, GXBegin_801C5570);
    R(0) = R(30) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        NV_R(27, 0);
        if (!CR_BIT(ctx, 0)) {
            R(0) = R(26) + 1;
            R(4) = R(1) + 68;
            R(5) = R(1) + 56;
            R(6) = R(1) + 80;
            R(7) = R(1) + 92;
            R(8) = R(1) + 20;
            R(9) = R(1) + 8;
            R(10) = R(1) + 32;
            R(11) = R(1) + 44;
            R(12) = R(30) & 0x1u;
            { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[1].u = ld64(base, ea_); }
            R(3) = 0xCC010000u;
            ctx->ctr = R(0);
            if (!CR_BIT(ctx, 0)) {
                for (;;) {
                    LFS(6, R(31) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    { uint32_t ea_ = (R(29) + 24); psq_l(ctx, base, 2, ea_, 0, 0); }
                    LFS(7, R(31) + 4);
                    { double a_ = frsp(F(2) * F(6)), b_ = frsp(ctx->ps1[2] * F(6)); F(3) = a_; ctx->ps1[3] = b_; }
                    { uint32_t ea_ = (R(29) + 12); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { uint32_t ea_ = (R(29) + 32); psq_l(ctx, base, 2, ea_, 1, 0); }
                    { double a_ = frsp(F(0) * F(7)), b_ = frsp(ctx->ps1[0] * F(7)); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(5) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
                    { double a_ = frsp(F(2) * F(6)), b_ = frsp(ctx->ps1[2] * F(6)); F(3) = a_; ctx->ps1[3] = b_; }
                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    { uint32_t ea_ = (R(29) + 20); psq_l(ctx, base, 0, ea_, 1, 0); }
                    { double a_ = frsp(F(4) + F(2)), b_ = frsp(ctx->ps1[4] + ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                    { double a_ = frsp(F(0) * F(7)), b_ = frsp(ctx->ps1[0] * F(7)); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                    { uint32_t ea_ = (R(6) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(4) + F(3)), b_ = frsp(ctx->ps1[4] + ctx->ps1[3]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(5) + 8); psq_st(ctx, base, 3, ea_, 1, 0); }
                    { double a_ = frsp(F(0) + F(5)), b_ = frsp(ctx->ps1[0] + ctx->ps1[5]); F(3) = a_; ctx->ps1[3] = b_; }
                    { uint32_t ea_ = (R(29) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                    { uint32_t ea_ = (R(6) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                    { uint32_t ea_ = (R(7) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
                    { double a_ = frsp(F(2) + F(5)), b_ = frsp(ctx->ps1[2] + ctx->ps1[5]); F(3) = a_; ctx->ps1[3] = b_; }
                    LFS(0, R(1) + 92);
                    STFS(R(3) - 32768, 0);
                    LFS(2, R(1) + 96);
                    { uint32_t ea_ = (R(7) + 8); psq_st(ctx, base, 3, ea_, 1, 0); }
                    STFS(R(3) - 32768, 2);
                    LFS(0, R(1) + 100);
                    { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                    STFS(R(3) - 32768, 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(27) ^ 0x80000000u;
                        gm_set_u32(R(1) + 212, R(0));
                        LFS(2, R(29) + 36);
                        { uint32_t ea_ = (R(1) + 208); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(1));
                        FS(0, F(31) * F(0));
                        STFS(R(3) - 32768, 0);
                        STFS(R(3) - 32768, 2);
                    }
                    { uint32_t ea_ = (R(28) + 12); psq_l(ctx, base, 0, ea_, 0, 0); }
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    { uint32_t ea_ = (R(28) + 24); psq_l(ctx, base, 3, ea_, 0, 0); }
                    { double a_ = frsp(F(0) * F(7)), b_ = frsp(ctx->ps1[0] * F(7)); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(28) + 20); psq_l(ctx, base, 0, ea_, 1, 0); }
                    { double a_ = frsp(F(3) * F(6)), b_ = frsp(ctx->ps1[3] * F(6)); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(28) + 32); psq_l(ctx, base, 3, ea_, 1, 0); }
                    { uint32_t ea_ = (R(8) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = frsp(F(0) * F(7)), b_ = frsp(ctx->ps1[0] * F(7)); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                    { double a_ = frsp(F(3) * F(6)), b_ = frsp(ctx->ps1[3] * F(6)); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(8) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { uint32_t ea_ = (R(9) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                    { double a_ = frsp(F(0) + F(3)), b_ = frsp(ctx->ps1[0] + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(8) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                    { uint32_t ea_ = (R(10) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(2) + F(4)), b_ = frsp(ctx->ps1[2] + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(10) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    { uint32_t ea_ = (R(10) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    { double a_ = frsp(F(2) + F(5)), b_ = frsp(ctx->ps1[2] + ctx->ps1[5]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                    { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                    { uint32_t ea_ = (R(11) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = frsp(F(0) + F(5)), b_ = frsp(ctx->ps1[0] + ctx->ps1[5]); F(2) = a_; ctx->ps1[2] = b_; }
                    LFS(0, R(1) + 44);
                    { uint32_t ea_ = (R(11) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                    LFS(2, R(1) + 48);
                    STFS(R(3) - 32768, 0);
                    LFS(0, R(1) + 52);
                    STFS(R(3) - 32768, 2);
                    STFS(R(3) - 32768, 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(27) ^ 0x80000000u;
                        gm_set_u32(R(1) + 204, R(0));
                        LFS(2, R(28) + 36);
                        { uint32_t ea_ = (R(1) + 200); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(1));
                        FS(0, F(31) * F(0));
                        STFS(R(3) - 32768, 0);
                        STFS(R(3) - 32768, 2);
                    }
                    NV_R(31, R(31) + 8);
                    NV_R(27, R(27) + 1);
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
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        NV_R(27, 0);
        if (!CR_BIT(ctx, 0)) {
            R(0) = R(26) + 1;
            R(4) = R(1) + 164;
            R(5) = R(1) + 152;
            R(6) = R(1) + 176;
            R(7) = R(1) + 188;
            R(8) = R(1) + 116;
            R(9) = R(1) + 104;
            R(10) = R(1) + 128;
            R(11) = R(1) + 140;
            R(12) = R(30) & 0x1u;
            { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[1].u = ld64(base, ea_); }
            R(3) = 0xCC010000u;
            ctx->ctr = R(0);
            if (!CR_BIT(ctx, 0)) {
                for (;;) {
                    LFS(6, R(31) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    { uint32_t ea_ = (R(28) + 24); psq_l(ctx, base, 2, ea_, 0, 0); }
                    LFS(7, R(31) + 4);
                    { double a_ = frsp(F(2) * F(6)), b_ = frsp(ctx->ps1[2] * F(6)); F(3) = a_; ctx->ps1[3] = b_; }
                    { uint32_t ea_ = (R(28) + 12); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { uint32_t ea_ = (R(28) + 32); psq_l(ctx, base, 2, ea_, 1, 0); }
                    { double a_ = frsp(F(0) * F(7)), b_ = frsp(ctx->ps1[0] * F(7)); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(5) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
                    { double a_ = frsp(F(2) * F(6)), b_ = frsp(ctx->ps1[2] * F(6)); F(3) = a_; ctx->ps1[3] = b_; }
                    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    { uint32_t ea_ = (R(28) + 20); psq_l(ctx, base, 0, ea_, 1, 0); }
                    { double a_ = frsp(F(4) + F(2)), b_ = frsp(ctx->ps1[4] + ctx->ps1[2]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                    { double a_ = frsp(F(0) * F(7)), b_ = frsp(ctx->ps1[0] * F(7)); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                    { uint32_t ea_ = (R(6) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(4) + F(3)), b_ = frsp(ctx->ps1[4] + ctx->ps1[3]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(5) + 8); psq_st(ctx, base, 3, ea_, 1, 0); }
                    { double a_ = frsp(F(0) + F(5)), b_ = frsp(ctx->ps1[0] + ctx->ps1[5]); F(3) = a_; ctx->ps1[3] = b_; }
                    { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                    { uint32_t ea_ = (R(6) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                    { uint32_t ea_ = (R(7) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
                    { double a_ = frsp(F(2) + F(5)), b_ = frsp(ctx->ps1[2] + ctx->ps1[5]); F(3) = a_; ctx->ps1[3] = b_; }
                    LFS(0, R(1) + 188);
                    STFS(R(3) - 32768, 0);
                    LFS(2, R(1) + 192);
                    { uint32_t ea_ = (R(7) + 8); psq_st(ctx, base, 3, ea_, 1, 0); }
                    STFS(R(3) - 32768, 2);
                    LFS(0, R(1) + 196);
                    { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                    STFS(R(3) - 32768, 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(27) ^ 0x80000000u;
                        gm_set_u32(R(1) + 212, R(0));
                        LFS(2, R(28) + 36);
                        { uint32_t ea_ = (R(1) + 208); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(1));
                        FS(0, F(31) * F(0));
                        STFS(R(3) - 32768, 0);
                        STFS(R(3) - 32768, 2);
                    }
                    { uint32_t ea_ = (R(29) + 12); psq_l(ctx, base, 0, ea_, 0, 0); }
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    { uint32_t ea_ = (R(29) + 24); psq_l(ctx, base, 3, ea_, 0, 0); }
                    { double a_ = frsp(F(0) * F(7)), b_ = frsp(ctx->ps1[0] * F(7)); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(29) + 20); psq_l(ctx, base, 0, ea_, 1, 0); }
                    { double a_ = frsp(F(3) * F(6)), b_ = frsp(ctx->ps1[3] * F(6)); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(29) + 32); psq_l(ctx, base, 3, ea_, 1, 0); }
                    { uint32_t ea_ = (R(8) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = frsp(F(0) * F(7)), b_ = frsp(ctx->ps1[0] * F(7)); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(9) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
                    { double a_ = frsp(F(3) * F(6)), b_ = frsp(ctx->ps1[3] * F(6)); F(4) = a_; ctx->ps1[4] = b_; }
                    { uint32_t ea_ = (R(8) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
                    { uint32_t ea_ = (R(9) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
                    { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
                    { double a_ = frsp(F(0) + F(3)), b_ = frsp(ctx->ps1[0] + ctx->ps1[3]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(8) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                    { uint32_t ea_ = (R(10) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
                    { double a_ = frsp(F(2) + F(4)), b_ = frsp(ctx->ps1[2] + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
                    { uint32_t ea_ = (R(10) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
                    { uint32_t ea_ = (R(10) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
                    { double a_ = frsp(F(2) + F(5)), b_ = frsp(ctx->ps1[2] + ctx->ps1[5]); F(2) = a_; ctx->ps1[2] = b_; }
                    { uint32_t ea_ = (R(29) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
                    { uint32_t ea_ = (R(9) + 8); psq_st(ctx, base, 4, ea_, 1, 0); }
                    { uint32_t ea_ = (R(11) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                    { double a_ = frsp(F(0) + F(5)), b_ = frsp(ctx->ps1[0] + ctx->ps1[5]); F(2) = a_; ctx->ps1[2] = b_; }
                    LFS(0, R(1) + 140);
                    { uint32_t ea_ = (R(11) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
                    LFS(2, R(1) + 144);
                    STFS(R(3) - 32768, 0);
                    LFS(0, R(1) + 148);
                    STFS(R(3) - 32768, 2);
                    STFS(R(3) - 32768, 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(27) ^ 0x80000000u;
                        gm_set_u32(R(1) + 204, R(0));
                        LFS(2, R(29) + 36);
                        { uint32_t ea_ = (R(1) + 200); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(1));
                        FS(0, F(31) * F(0));
                        STFS(R(3) - 32768, 0);
                        STFS(R(3) - 32768, 2);
                    }
                    NV_R(31, R(31) + 8);
                    NV_R(27, R(27) + 1);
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
    R(11) = R(1) + 240;
    BL(0x802A3DECu, __restore_gpr_entry_802DCDBC);
}

/* 0x802A3E00: calls fn_802A35C0, fn_802A3A20; virtual calls; a 224-byte frame */
static void lyef_a3e00(GM_CTX) {
    I2_FN(0x802A3E00u);
    R(12) = gm_u32(R(3) + 0);
    R(0) = 0x43300000u;
    NV_R(29, gm_u32(R(4) + 0));
    NV_R(22, R(4));
    R(12) = gm_u32(R(12) + 24);
    NV_R(21, R(3));
    NV_R(23, R(5));
    R(4) = R(29);
    gm_set_u32(R(1) + 88, R(0));
    NV_R(31, gm_u32(R(29) + 36));
    gm_set_u32(R(1) + 96, R(0));
    ctx->ctr = R(12);
    ctx->lr = 0x802A3E68u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(21) + 0);
    NV_R(28, R(3));
    R(0) = gm_u16(R(31) + 156);
    R(3) = R(21);
    R(12) = gm_u32(R(12) + 16);
    NV_R(30, R(0) & 0x800u);
    R(4) = R(30);
    ctx->ctr = R(12);
    ctx->lr = 0x802A3E8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(21) + 0);
    NV_R(27, R(3));
    R(3) = R(21);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802A3EA8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(31) + 325);
    NV_R(26, R(3));
    R(3) = gm_u8(R(31) + 326);
    R(4) = (uint32_t)(int8_t)R(0);
    R(0) = gm_u8(R(31) + 334);
    R(3) = (uint32_t)(int8_t)R(3);
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[3].u = ld64(base, ea_); }
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 92, R(4));
    R(3) = R(3) ^ 0x80000000u;
    R(0) = R(0) & 0xC0u;
    gm_set_u32(R(1) + 100, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 64);
    { uint32_t ea_ = (R(1) + 88); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 96); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(1) - F(3));
    LFS(1, F_0_01_EFE8);
    FS(0, F(0) - F(3));
    R(3) = gm_u16(R(29) + 80);
    FS(30, F(1) * F(2));
    FS(29, F(1) * F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(28, F_1_EFEC);
    } else {
        R(0) = R(3) - 1;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 92, R(0));
        { uint32_t ea_ = (R(1) + 88); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(3));
        FS(28, fres(F(0)));
        { double a_ = frsp(F(28) + F(28)), b_ = frsp(ctx->ps1[28] + ctx->ps1[28]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(28) * F(28)), b_ = frsp(ctx->ps1[28] * ctx->ps1[28]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(-(F(0) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[1] - ctx->ps1[2])); F(28) = a_; ctx->ps1[28] = b_; }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    NV_R(25, 0);
    NV_R(24, 1);
    if (!CR_BIT(ctx, 2)) {
        NV_R(25, R(3) - 1);
        NV_R(24, -1);
    }
    R(12) = R(27);
    R(3) = R(29);
    ctx->ctr = R(12);
    ctx->lr = 0x802A3F54u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = R(25) ^ 0x80000000u;
    gm_set_u32(R(1) + 100, R(0));
    NV_R(18, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 96); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].u = ctx->f[30].u;
    ctx->f[2].u = ctx->f[29].u;
    R(3) = R(21);
    FS(0, F(0) - F(3));
    R(5) = R(22);
    R(6) = R(23);
    R(7) = R(18);
    FS(3, F(28) * F(0));
    R(8) = R(28);
    R(4) = R(1) + 48;
    BL(0x802A3F94u, hle_fn_802A35C0);
    R(12) = R(26);
    R(3) = R(29);
    R(4) = R(18);
    NV_R(25, R(25) + R(24));
    ctx->ctr = R(12);
    ctx->lr = 0x802A3FACu; ppc_call_indirect(ctx, base, ctx->ctr);
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[31].u = ld64(base, ea_); }
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            GM_LOOP();
            R(0) = R(25) ^ 0x80000000u;
            gm_set_u32(R(1) + 92, R(0));
            NV_R(18, gm_u32(R(1) + 48));
            ctx->f[1].u = ctx->f[30].u;
            { uint32_t ea_ = (R(1) + 88); ctx->f[0].u = ld64(base, ea_); }
            ctx->f[2].u = ctx->f[29].u;
            NV_R(19, gm_u32(R(1) + 52));
            R(3) = R(21);
            FS(0, F(0) - F(31));
            NV_R(20, gm_u32(R(1) + 56));
            R(5) = R(22);
            NV_R(27, gm_u32(R(1) + 60));
            R(6) = R(23);
            R(12) = gm_u32(R(1) + 64);
            R(11) = gm_u32(R(1) + 68);
            FS(3, F(28) * F(0));
            R(10) = gm_u32(R(1) + 72);
            R(7) = R(30);
            R(9) = gm_u32(R(1) + 76);
            R(8) = R(28);
            R(0) = gm_u32(R(1) + 80);
            LFS(0, R(1) + 84);
            R(4) = R(1) + 48;
            gm_set_u32(R(1) + 8, R(18));
            gm_set_u32(R(1) + 12, R(19));
            gm_set_u32(R(1) + 16, R(20));
            gm_set_u32(R(1) + 20, R(27));
            gm_set_u32(R(1) + 24, R(12));
            gm_set_u32(R(1) + 28, R(11));
            gm_set_u32(R(1) + 32, R(10));
            gm_set_u32(R(1) + 36, R(9));
            gm_set_u32(R(1) + 40, R(0));
            STFS(R(1) + 44, 0);
            BL(0x802A4040u, hle_fn_802A35C0);
            R(7) = gm_u8(R(31) + 332);
            R(3) = R(21);
            R(8) = gm_u32(R(22) + 212);
            R(6) = R(23);
            R(4) = R(1) + 8;
            R(5) = R(1) + 48;
            BL(0x802A405Cu, hle_fn_802A3A20);
            R(12) = R(26);
            R(3) = R(29);
            R(4) = R(30);
            ctx->ctr = R(12);
            ctx->lr = 0x802A4070u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(30, R(3));
            NV_R(25, R(25) + R(24));
        } else {
            break;
        }
    }
    R(11) = R(1) + 160;
    BL(0x802A40A8u, __restore_gpr_entry_802DCD9C);
}

/* 0x802A40C0: calls fn_802A35C0, fn_802A3A20; virtual calls; a 272-byte frame */
static void lyef_a40c0(GM_CTX) {
    I2_FN(0x802A40C0u);
    R(12) = gm_u32(R(3) + 0);
    R(0) = 0x43300000u;
    NV_R(29, gm_u32(R(4) + 0));
    NV_R(22, R(4));
    R(12) = gm_u32(R(12) + 24);
    NV_R(21, R(3));
    NV_R(23, R(5));
    R(4) = R(29);
    gm_set_u32(R(1) + 128, R(0));
    NV_R(31, gm_u32(R(29) + 36));
    gm_set_u32(R(1) + 136, R(0));
    ctx->ctr = R(12);
    ctx->lr = 0x802A4128u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(21) + 0);
    NV_R(28, R(3));
    R(0) = gm_u16(R(31) + 156);
    R(3) = R(21);
    R(12) = gm_u32(R(12) + 16);
    NV_R(30, R(0) & 0x800u);
    R(4) = R(30);
    ctx->ctr = R(12);
    ctx->lr = 0x802A414Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(21) + 0);
    NV_R(27, R(3));
    R(3) = R(21);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802A4168u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(31) + 325);
    NV_R(26, R(3));
    R(3) = gm_u8(R(31) + 326);
    R(4) = (uint32_t)(int8_t)R(0);
    R(0) = gm_u8(R(31) + 334);
    R(3) = (uint32_t)(int8_t)R(3);
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[3].u = ld64(base, ea_); }
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 132, R(4));
    R(3) = R(3) ^ 0x80000000u;
    R(0) = R(0) & 0xC0u;
    gm_set_u32(R(1) + 140, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 64);
    { uint32_t ea_ = (R(1) + 128); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(1) - F(3));
    LFS(1, F_0_01_EFE8);
    FS(0, F(0) - F(3));
    R(3) = gm_u16(R(29) + 80);
    FS(30, F(1) * F(2));
    FS(29, F(1) * F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(28, F_1_EFEC);
    } else {
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 132, R(0));
        { uint32_t ea_ = (R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(3));
        FS(28, fres(F(0)));
        { double a_ = frsp(F(28) + F(28)), b_ = frsp(ctx->ps1[28] + ctx->ps1[28]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(28) * F(28)), b_ = frsp(ctx->ps1[28] * ctx->ps1[28]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(-(F(0) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[1] - ctx->ps1[2])); F(28) = a_; ctx->ps1[28] = b_; }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    NV_R(25, 0);
    NV_R(24, 1);
    if (!CR_BIT(ctx, 2)) {
        NV_R(25, R(3));
        NV_R(24, -1);
    }
    R(12) = R(27);
    R(3) = R(29);
    ctx->ctr = R(12);
    ctx->lr = 0x802A4210u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = R(25) ^ 0x80000000u;
    gm_set_u32(R(1) + 140, R(0));
    NV_R(19, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].u = ctx->f[30].u;
    ctx->f[2].u = ctx->f[29].u;
    R(3) = R(21);
    FS(0, F(0) - F(3));
    R(5) = R(22);
    R(6) = R(23);
    R(7) = R(19);
    FS(3, F(28) * F(0));
    R(8) = R(28);
    R(4) = R(1) + 8;
    BL(0x802A4250u, hle_fn_802A35C0);
    NV_R(18, gm_u32(R(1) + 8));
    R(12) = R(26);
    R(11) = gm_u32(R(1) + 12);
    R(3) = R(29);
    R(10) = gm_u32(R(1) + 16);
    R(4) = R(19);
    R(9) = gm_u32(R(1) + 20);
    NV_R(25, R(25) + R(24));
    R(8) = gm_u32(R(1) + 24);
    R(7) = gm_u32(R(1) + 28);
    R(6) = gm_u32(R(1) + 32);
    R(5) = gm_u32(R(1) + 36);
    R(0) = gm_u32(R(1) + 40);
    LFS(0, R(1) + 44);
    gm_set_u32(R(1) + 88, R(18));
    gm_set_u32(R(1) + 92, R(11));
    gm_set_u32(R(1) + 96, R(10));
    gm_set_u32(R(1) + 100, R(9));
    gm_set_u32(R(1) + 104, R(8));
    gm_set_u32(R(1) + 108, R(7));
    gm_set_u32(R(1) + 112, R(6));
    gm_set_u32(R(1) + 116, R(5));
    gm_set_u32(R(1) + 120, R(0));
    STFS(R(1) + 124, 0);
    ctx->ctr = R(12);
    ctx->lr = 0x802A42B8u; ppc_call_indirect(ctx, base, ctx->ctr);
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[31].u = ld64(base, ea_); }
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            GM_LOOP();
            R(0) = R(25) ^ 0x80000000u;
            gm_set_u32(R(1) + 132, R(0));
            NV_R(18, gm_u32(R(1) + 88));
            ctx->f[1].u = ctx->f[30].u;
            { uint32_t ea_ = (R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
            ctx->f[2].u = ctx->f[29].u;
            NV_R(19, gm_u32(R(1) + 92));
            R(3) = R(21);
            FS(0, F(0) - F(31));
            NV_R(20, gm_u32(R(1) + 96));
            R(5) = R(22);
            NV_R(27, gm_u32(R(1) + 100));
            R(6) = R(23);
            R(12) = gm_u32(R(1) + 104);
            R(11) = gm_u32(R(1) + 108);
            FS(3, F(28) * F(0));
            R(10) = gm_u32(R(1) + 112);
            R(7) = R(30);
            R(9) = gm_u32(R(1) + 116);
            R(8) = R(28);
            R(0) = gm_u32(R(1) + 120);
            LFS(0, R(1) + 124);
            R(4) = R(1) + 88;
            gm_set_u32(R(1) + 48, R(18));
            gm_set_u32(R(1) + 52, R(19));
            gm_set_u32(R(1) + 56, R(20));
            gm_set_u32(R(1) + 60, R(27));
            gm_set_u32(R(1) + 64, R(12));
            gm_set_u32(R(1) + 68, R(11));
            gm_set_u32(R(1) + 72, R(10));
            gm_set_u32(R(1) + 76, R(9));
            gm_set_u32(R(1) + 80, R(0));
            STFS(R(1) + 84, 0);
            BL(0x802A434Cu, hle_fn_802A35C0);
            R(7) = gm_u8(R(31) + 332);
            R(3) = R(21);
            R(8) = gm_u32(R(22) + 212);
            R(6) = R(23);
            R(4) = R(1) + 48;
            R(5) = R(1) + 88;
            BL(0x802A4368u, hle_fn_802A3A20);
            R(12) = R(26);
            R(3) = R(29);
            R(4) = R(30);
            ctx->ctr = R(12);
            ctx->lr = 0x802A437Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(30, R(3));
            NV_R(25, R(25) + R(24));
        } else {
            break;
        }
    }
    R(0) = R(25) ^ 0x80000000u;
    gm_set_u32(R(1) + 140, R(0));
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[1].u = ld64(base, ea_); }
    R(3) = R(21);
    { uint32_t ea_ = (R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
    R(6) = R(23);
    R(4) = R(1) + 88;
    R(5) = R(1) + 8;
    FS(0, F(0) - F(1));
    FS(0, F(28) * F(0));
    STFS(R(1) + 44, 0);
    R(7) = gm_u8(R(31) + 332);
    R(8) = gm_u32(R(22) + 212);
    BL(0x802A43C4u, hle_fn_802A3A20);
    R(11) = R(1) + 208;
    BL(0x802A43ECu, __restore_gpr_entry_802DCD9C);
}

/* 0x802A4400: calls fn_802A35C0, fn_802A3A20; virtual calls; a 240-byte frame */
static void lyef_a4400(GM_CTX) {
    I2_FN(0x802A4400u);
    int cont_802a4628 = 0;
    R(12) = gm_u32(R(3) + 0);
    R(0) = 0x43300000u;
    NV_R(29, gm_u32(R(4) + 0));
    NV_R(22, R(4));
    R(12) = gm_u32(R(12) + 24);
    NV_R(21, R(3));
    NV_R(23, R(5));
    R(4) = R(29);
    gm_set_u32(R(1) + 104, R(0));
    NV_R(31, gm_u32(R(29) + 36));
    gm_set_u32(R(1) + 112, R(0));
    ctx->ctr = R(12);
    ctx->lr = 0x802A4468u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(21) + 0);
    NV_R(28, R(3));
    R(0) = gm_u16(R(31) + 156);
    R(3) = R(21);
    R(12) = gm_u32(R(12) + 16);
    NV_R(30, R(0) & 0x800u);
    R(4) = R(30);
    ctx->ctr = R(12);
    ctx->lr = 0x802A448Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(21) + 0);
    NV_R(27, R(3));
    R(3) = R(21);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802A44A8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(31) + 325);
    NV_R(26, R(3));
    R(3) = gm_u8(R(31) + 326);
    R(4) = (uint32_t)(int8_t)R(0);
    R(0) = gm_u8(R(31) + 334);
    R(3) = (uint32_t)(int8_t)R(3);
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[3].u = ld64(base, ea_); }
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 108, R(4));
    R(3) = R(3) ^ 0x80000000u;
    R(0) = R(0) & 0xC0u;
    gm_set_u32(R(1) + 116, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 64);
    { uint32_t ea_ = (R(1) + 104); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(1) - F(3));
    LFS(1, F_0_01_EFE8);
    FS(0, F(0) - F(3));
    R(3) = gm_u16(R(29) + 80);
    FS(31, F(1) * F(2));
    FS(30, F(1) * F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(29, F_1_EFEC);
    } else {
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 108, R(0));
        { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(3));
        FS(29, fres(F(0)));
        { double a_ = frsp(F(29) + F(29)), b_ = frsp(ctx->ps1[29] + ctx->ps1[29]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(29) * F(29)), b_ = frsp(ctx->ps1[29] * ctx->ps1[29]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(-(F(0) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[1] - ctx->ps1[2])); F(29) = a_; ctx->ps1[29] = b_; }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    NV_R(25, 0);
    NV_R(24, 1);
    if (!CR_BIT(ctx, 2)) {
        NV_R(25, R(3));
        NV_R(24, -1);
    }
    R(12) = R(27);
    R(3) = R(29);
    ctx->ctr = R(12);
    ctx->lr = 0x802A4550u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = R(25) ^ 0x80000000u;
    gm_set_u32(R(1) + 116, R(0));
    NV_R(27, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].u = ctx->f[31].u;
    ctx->f[2].u = ctx->f[30].u;
    R(3) = R(21);
    FS(0, F(0) - F(3));
    R(5) = R(22);
    R(6) = R(23);
    R(7) = R(27);
    FS(3, F(29) * F(0));
    R(8) = R(28);
    R(4) = R(1) + 24;
    BL(0x802A4590u, hle_fn_802A35C0);
    NV_R(25, R(25) + R(24));
    R(10) = gm_u32(R(1) + 24);
    R(0) = R(25) ^ 0x80000000u;
    gm_set_u32(R(1) + 108, R(0));
    R(9) = gm_u32(R(1) + 28);
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
    R(8) = gm_u32(R(1) + 32);
    FS(0, F(0) - F(1));
    R(7) = gm_u32(R(1) + 36);
    R(6) = gm_u32(R(1) + 40);
    R(5) = gm_u32(R(1) + 44);
    FS(0, F(29) * F(0));
    R(4) = gm_u32(R(1) + 48);
    R(3) = gm_u32(R(1) + 52);
    R(0) = gm_u32(R(1) + 56);
    gm_set_u32(R(1) + 64, R(10));
    gm_set_u32(R(1) + 68, R(9));
    gm_set_u32(R(1) + 72, R(8));
    gm_set_u32(R(1) + 76, R(7));
    gm_set_u32(R(1) + 80, R(6));
    gm_set_u32(R(1) + 84, R(5));
    gm_set_u32(R(1) + 88, R(4));
    gm_set_u32(R(1) + 92, R(3));
    gm_set_u32(R(1) + 96, R(0));
    STFS(R(1) + 100, 0);
    R(5) = gm_u32(R(29) + 60);
    for (;;) {
        if (CMPS(R(5), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(5) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(3) = gm_u16(R(29) + 66);
                R(5) = gm_u32(R(5) + R(3));
                for (;;) {
                    if (CMPS(R(5), 0) == 0) {
                        cont_802a4628 = 1;
                        break;
                    } else {
                        R(0) = gm_u32(R(5) + 12);
                        if (CMPS(R(0), 1) != 0) {
                            GM_LOOP();
                            R(5) = gm_u32(R(5) + R(3));
                        } else {
                            cont_802a4628 = 1;
                            break;
                        }
                    }
                }
                if (cont_802a4628) { cont_802a4628 = 0; continue; }
                if (cont_802a4628) { cont_802a4628 = 0; continue; }
            } else {
                break;
            }
        }
    }
    { uint32_t ea_ = (R(22) + 164); psq_l(ctx, base, 0, ea_, 0, 0); }
    R(4) = R(1) + 24;
    { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
    R(7) = R(1) + 8;
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
    R(3) = R(21);
    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(22) + 172); psq_l(ctx, base, 0, ea_, 1, 0); }
    R(6) = R(23);
    { uint32_t ea_ = (R(7) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    NV_R(25, R(25) + R(24));
    { double a_ = F(2), b_ = ctx->ps1[2]; F(4) = a_; ctx->ps1[4] = b_; }
    R(5) = R(1) + 64;
    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(3) + F(4)), b_ = frsp(ctx->ps1[3] + ctx->ps1[4]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (R(7) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    { double a_ = frsp(F(3) + F(2)), b_ = frsp(ctx->ps1[3] + ctx->ps1[2]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    R(7) = gm_u8(R(31) + 332);
    R(8) = gm_u32(R(22) + 212);
    BL(0x802A469Cu, hle_fn_802A3A20);
    R(12) = R(26);
    R(3) = R(29);
    R(4) = R(27);
    ctx->ctr = R(12);
    ctx->lr = 0x802A46B0u; ppc_call_indirect(ctx, base, ctx->ctr);
    { uint32_t ea_ = D_I2F_SIGNED_EFF0; ctx->f[28].u = ld64(base, ea_); }
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            GM_LOOP();
            R(0) = R(25) ^ 0x80000000u;
            gm_set_u32(R(1) + 116, R(0));
            NV_R(18, gm_u32(R(1) + 64));
            ctx->f[1].u = ctx->f[31].u;
            { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
            ctx->f[2].u = ctx->f[30].u;
            NV_R(19, gm_u32(R(1) + 68));
            R(3) = R(21);
            FS(0, F(0) - F(28));
            NV_R(20, gm_u32(R(1) + 72));
            R(5) = R(22);
            NV_R(27, gm_u32(R(1) + 76));
            R(6) = R(23);
            R(12) = gm_u32(R(1) + 80);
            R(11) = gm_u32(R(1) + 84);
            FS(3, F(29) * F(0));
            R(10) = gm_u32(R(1) + 88);
            R(7) = R(30);
            R(9) = gm_u32(R(1) + 92);
            R(8) = R(28);
            R(0) = gm_u32(R(1) + 96);
            LFS(0, R(1) + 100);
            R(4) = R(1) + 64;
            gm_set_u32(R(1) + 24, R(18));
            gm_set_u32(R(1) + 28, R(19));
            gm_set_u32(R(1) + 32, R(20));
            gm_set_u32(R(1) + 36, R(27));
            gm_set_u32(R(1) + 40, R(12));
            gm_set_u32(R(1) + 44, R(11));
            gm_set_u32(R(1) + 48, R(10));
            gm_set_u32(R(1) + 52, R(9));
            gm_set_u32(R(1) + 56, R(0));
            STFS(R(1) + 60, 0);
            BL(0x802A4744u, hle_fn_802A35C0);
            R(7) = gm_u8(R(31) + 332);
            R(3) = R(21);
            R(8) = gm_u32(R(22) + 212);
            R(6) = R(23);
            R(4) = R(1) + 24;
            R(5) = R(1) + 64;
            BL(0x802A4760u, hle_fn_802A3A20);
            R(12) = R(26);
            R(3) = R(29);
            R(4) = R(30);
            ctx->ctr = R(12);
            ctx->lr = 0x802A4774u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(30, R(3));
            NV_R(25, R(25) + R(24));
        } else {
            break;
        }
    }
    R(11) = R(1) + 176;
    BL(0x802A47ACu, __restore_gpr_entry_802DCD9C);
}

/* 0x802A47C0: calls nw4r::math::SinCosFIdx, GXSetCullMode, GXBegin, fn_802A3E00, fn_802A40C0,
 * fn_802A4400; a 112-byte frame plus a table on the stack (alloca) - written by hand (the converter
 * refuses the frame pop through the back chain). By use: draws a stripe as a tube - the resource's
 * side count (u8 at +332, at least 3) gives a cos / sin table of the cross-section (count + 1 pairs,
 * on the stack below the frame, kept at r4's +212 for the drawers), then by the shape (u8 at +334,
 * low 3 bits: 1, 2, else) its drawer twice, culling back faces then front faces; with r6 set, each
 * pass first sends an empty 8-vertex triangle strip (zeros: the GX FIFO's dummy vertices). r31 is
 * the frame pointer, as in the original. */
#define LYEF_A47C0_RES_SIDES     332         /* (u8: the cross-section's side count, by use) */
#define LYEF_A47C0_RES_SHAPE     334         /* (u8: the drawer, low 3 bits, by use) */
#define LYEF_A47C0_TABLE         212         /* (the drawer's pointer to the cos / sin table, by use) */
#define LYEF_A47C0_F_ZERO        0x8042F000u /* 0.0 */
#define LYEF_A47C0_F_ONE         0x8042EFECu /* 1.0 */
#define LYEF_A47C0_F_360         0x8042F010u /* 360.0 */
#define LYEF_A47C0_F_IDX         0x8042F014u /* 0.7111111 (256 / 360: degrees -> SinCosFIdx's index) */
#define LYEF_A47C0_D_I2F         0x8042EFF0u /* the int -> double magic (0x4330000080000000) */
#define LYEF_GX_WGPIPE           0xCC010000u /* (lis: the write-gather pipe 0xCC008000 is -0x8000 from it) */
#define LYEF_GX_TRIANGLESTRIP    152
#define LYEF_GX_CULL_FRONT       1
#define LYEF_GX_CULL_BACK        2
/* one pass: the cull mode, the empty strip when r30 (r6) is set, then the drawer with r3-r5 =
   the arguments (r27-r29) */
static void lyef_a47c0_pass(GM_CTX, uint32_t cull, uint32_t ra_cull, uint32_t ra_begin, uint32_t ra_draw, gm_native_fn draw) {
    R(3) = cull;
    BL(ra_cull, GXSetCullMode_801C5860);
    if (CMPS(R(30), 0) != 0) {
        R(3) = LYEF_GX_TRIANGLESTRIP;
        R(4) = 0;
        R(5) = 8;
        BL(ra_begin, GXBegin_801C5570);
        R(0) = 2;
        R(5) = R(29) & 1;
        R(4) = 0;
        R(3) = LYEF_GX_WGPIPE;
        ctx->ctr = R(0);
        for (;;) {
            for (int v = 0; v < 4; v++) {      /* four vertices: a position (3 floats), a second pair when r29 & 1 */
                LFS(0, LYEF_A47C0_F_ZERO);
                CMPS(R(5), 0);
                STFS(R(3) - 0x8000, 0);
                LFS(0, LYEF_A47C0_F_ZERO);
                STFS(R(3) - 0x8000, 0);
                LFS(0, LYEF_A47C0_F_ZERO);
                STFS(R(3) - 0x8000, 0);
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, LYEF_A47C0_F_ZERO);
                    STFS(R(3) - 0x8000, 0);
                    LFS(0, LYEF_A47C0_F_ZERO);
                    STFS(R(3) - 0x8000, 0);
                }
            }
            R(4) = R(4) + 3;
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    BL(ra_draw, draw);
}
static void lyef_a47c0(GM_CTX) {
    I2_FN(0x802A47C0u);
    NV_R(31, R(1));                                  /* (the frame pointer: r1 moves for the table) */
    R(7) = gm_u32(R(4) + 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(25, gm_u32(R(7) + 36));
    NV_R(30, R(6));
    NV_R(24, gm_u8(R(25) + LYEF_A47C0_RES_SIDES));
    if (CMPS(R(24), 3) >= 0) {
        /* the table: (sides + 1) pairs of floats, 8-aligned, below the frame (stwux keeps the back chain) */
        R(3) = (R(24) + 1) << 3;
        R(0) = gm_u32(R(1) + 0);
        NV_R(22, (uint32_t)-(int32_t)R(3) & ~7u);
        gm_set_u32(R(1) + R(22), R(0));
        R(1) = R(1) + R(22);
        NV_R(22, R(1) + 8);                          /* addic. */
        ctx->xer_ca = R(22) < R(1);
        CR0(ctx, R(22));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(24) ^ 0x80000000u;
            NV_R(26, 0x43300000u);
            gm_set_u32(R(31) + 12, R(0));
            NV_R(23, R(22) + 8);
            ctx->f[30].u = ld64(base, LYEF_A47C0_D_I2F);
            NV_R(21, 1);
            gm_set_u32(R(31) + 8, R(26));
            LFS(0, LYEF_A47C0_F_ONE);
            ctx->f[2].u = ld64(base, R(31) + 8);
            LFS(1, LYEF_A47C0_F_360);
            FS(2, F(2) - F(30));                     /* (float) sides */
            STFS(R(22) + 4, 0);                      /* [0] = (1, 0) */
            LFS(0, LYEF_A47C0_F_ZERO);
            STFS(R(22) + 0, 0);
            FS(29, F(1) / F(2));                     /* the step: 360 / sides degrees */
            LFS(31, LYEF_A47C0_F_IDX);
            for (;;) {
                if (CMPS(R(21), R(24)) >= 0) break;
                R(0) = R(21) ^ 0x80000000u;
                gm_set_u32(R(31) + 12, R(0));
                R(3) = R(23);
                R(4) = R(23) + 4;
                gm_set_u32(R(31) + 8, R(26));
                ctx->f[0].u = ld64(base, R(31) + 8);
                FS(0, F(0) - F(30));
                FS(0, F(29) * F(0));
                FS(1, F(31) * F(0));
                BL(0x802A48A0u, hle_SinCosFIdx__Q24nw4r4mathFPfPff);
                NV_R(23, R(23) + 8);
                NV_R(21, R(21) + 1);
                GM_LOOP();
            }
            R(0) = (R(24) << 3) & ~7u;               /* [sides] = (1, 0) again: the ring closed */
            LFS(1, LYEF_A47C0_F_ONE);
            R(3) = R(22) + R(0);
            LFS(0, LYEF_A47C0_F_ZERO);
            STFS(R(3) + 4, 1);
            STFS(R(22) + R(0), 0);
            gm_set_u32(R(28) + LYEF_A47C0_TABLE, R(22));
            R(0) = gm_u8(R(25) + LYEF_A47C0_RES_SHAPE) & 7;
            if (CMPS(R(0), 1) == 0) {
                lyef_a47c0_pass(GM_PASS, LYEF_GX_CULL_FRONT, 0x802A4B08u, 0x802A4B20u, 0x802A4C0Cu, hle_fn_802A40C0);
                lyef_a47c0_pass(GM_PASS, LYEF_GX_CULL_BACK, 0x802A4C14u, 0x802A4C2Cu, 0x802A4D18u, hle_fn_802A40C0);
            } else if (CMPS(R(0), 2) == 0) {
                lyef_a47c0_pass(GM_PASS, LYEF_GX_CULL_FRONT, 0x802A4D24u, 0x802A4D3Cu, 0x802A4E28u, hle_fn_802A4400);
                lyef_a47c0_pass(GM_PASS, LYEF_GX_CULL_BACK, 0x802A4E30u, 0x802A4E48u, 0x802A4F34u, hle_fn_802A4400);
            } else {
                lyef_a47c0_pass(GM_PASS, LYEF_GX_CULL_FRONT, 0x802A48ECu, 0x802A4904u, 0x802A49F0u, hle_fn_802A3E00);
                lyef_a47c0_pass(GM_PASS, LYEF_GX_CULL_BACK, 0x802A49F8u, 0x802A4A10u, 0x802A4AFCu, hle_fn_802A3E00);
            }
        }
    }
    /* the epilogue: r10 = the caller's sp (the back chain), r11 = _restgpr's pointer; the frame
       pops from the frame pointer (GM_FN's cleanup adds the frame's size to r1) */
    R(1) = R(31);
    R(10) = gm_u32(R(1) + 0);
    R(11) = R(31) + 64;
}

/* 0x802A5B90: calls nw4r::math::FrSqrt; a 16-byte frame */
static void lyef_a5b90(GM_CTX) {
    I2_FN(0x802A5B90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(7) = gm_u32(R(4) + 0);
    R(0) = gm_u16(R(7) + 66);
    R(6) = R(5) + R(0);
    R(6) = gm_u32(R(6) + 4);
    for (;;) {
        if (CMPS(R(6), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(6) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(7) + 66);
                R(6) = R(6) + R(0);
                R(6) = gm_u32(R(6) + 4);
            } else {
                break;
            }
        }
    }
    if (CMPS(R(6), 0) == 0) {
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (R(4) + 164); psq_l(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(4) + 172); psq_l(ctx, base, 0, ea_, 1, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (R(6) + 172); psq_l(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(6) + 180); psq_l(ctx, base, 0, ea_, 1, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    }
    { uint32_t ea_ = (R(3) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    LFS(0, F_1_19209EM07_EFF8);
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802A5C58u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 152);
        STFS(R(30) + 0, 0);
        LFS(0, R(31) + 156);
        STFS(R(30) + 4, 0);
        LFS(0, R(31) + 160);
        STFS(R(30) + 8, 0);
    }
}

/* 0x802A5CB0: calls nw4r::math::FrSqrt; a 80-byte frame */
static void lyef_a5cb0(GM_CTX) {
    I2_FN(0x802A5CB0u);
    R(6) = gm_u32(R(4) + 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    NV_R(27, R(5));
    R(0) = gm_u16(R(6) + 66);
    R(4) = gm_u32(R(5) + R(0));
    for (;;) {
        if (CMPS(R(4), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(4) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(6) + 66);
                R(4) = gm_u32(R(4) + R(0));
            } else {
                break;
            }
        }
    }
    R(0) = gm_u16(R(6) + 66);
    R(3) = R(5) + R(0);
    NV_R(29, gm_u32(R(3) + 4));
    for (;;) {
        if (CMPS(R(29), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(29) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(6) + 66);
                R(3) = R(29) + R(0);
                NV_R(29, gm_u32(R(3) + 4));
            } else {
                break;
            }
        }
    }
    LFS(0, F_0_F000);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    STFS(R(1) + 44, 0);
    STFS(R(1) + 48, 0);
    STFS(R(1) + 52, 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = (R(4) + 172); psq_l(ctx, base, 3, ea_, 0, 0); }
        NV_R(28, R(1) + 44);
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
        LFS(0, F_1_19209EM07_EFF8);
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(4) + 180); psq_l(ctx, base, 3, ea_, 1, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            BL(0x802A5D98u, hle_FrSqrt__Q24nw4r4mathFf);
            { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            R(0) = 1;
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
        } else {
            R(0) = 0;
        }
        if (CMPS(R(0), 0) == 0) {
            LFS(0, F_0_F000);
            STFS(R(1) + 20, 0);
            STFS(R(1) + 24, 0);
            STFS(R(1) + 28, 0);
            STFS(R(1) + 44, 0);
            STFS(R(1) + 48, 0);
            STFS(R(1) + 52, 0);
        }
    }
    LFS(0, F_0_F000);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    STFS(R(1) + 32, 0);
    STFS(R(1) + 36, 0);
    STFS(R(1) + 40, 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = (R(29) + 172); psq_l(ctx, base, 3, ea_, 0, 0); }
        NV_R(28, R(1) + 32);
        { uint32_t ea_ = (R(27) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
        LFS(0, F_1_19209EM07_EFF8);
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(29) + 180); psq_l(ctx, base, 3, ea_, 1, 0); }
        { uint32_t ea_ = (R(27) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            BL(0x802A5E40u, hle_FrSqrt__Q24nw4r4mathFf);
            { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            R(0) = 1;
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
        } else {
            R(0) = 0;
        }
        if (CMPS(R(0), 0) == 0) {
            LFS(0, F_0_F000);
            STFS(R(1) + 8, 0);
            STFS(R(1) + 12, 0);
            STFS(R(1) + 16, 0);
            STFS(R(1) + 32, 0);
            STFS(R(1) + 36, 0);
            STFS(R(1) + 40, 0);
        }
    }
    R(4) = R(1) + 32;
    R(3) = R(1) + 44;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    LFS(0, F_1_19209EM07_EFF8);
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802A5ED4u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 152);
        STFS(R(30) + 0, 0);
        LFS(0, R(31) + 156);
        STFS(R(30) + 4, 0);
        LFS(0, R(31) + 160);
        STFS(R(30) + 8, 0);
    }
    R(11) = R(1) + 80;
}

/* 0x802A5F30: calls nw4r::math::FrSqrt; a 80-byte frame */
static void lyef_a5f30(GM_CTX) {
    I2_FN(0x802A5F30u);
    int cont_802a5fb8 = 0;
    R(6) = gm_u32(R(4) + 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(31, R(5));
    R(0) = gm_u16(R(6) + 66);
    R(4) = gm_u32(R(5) + R(0));
    for (;;) {
        if (CMPS(R(4), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(4) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(6) + 66);
                R(4) = gm_u32(R(4) + R(0));
            } else {
                break;
            }
        }
    }
    if (CMPS(R(4), 0) == 0) {
        R(4) = gm_u32(R(6) + 60);
        for (;;) {
            if (CMPS(R(4), 0) == 0) {
                break;
            } else {
                R(0) = gm_u32(R(4) + 12);
                if (CMPS(R(0), 1) != 0) {
                    GM_LOOP();
                    R(3) = gm_u16(R(6) + 66);
                    R(4) = gm_u32(R(4) + R(3));
                    for (;;) {
                        if (CMPS(R(4), 0) == 0) {
                            cont_802a5fb8 = 1;
                            break;
                        } else {
                            R(0) = gm_u32(R(4) + 12);
                            if (CMPS(R(0), 1) != 0) {
                                GM_LOOP();
                                R(4) = gm_u32(R(4) + R(3));
                            } else {
                                cont_802a5fb8 = 1;
                                break;
                            }
                        }
                    }
                    if (cont_802a5fb8) { cont_802a5fb8 = 0; continue; }
                    if (cont_802a5fb8) { cont_802a5fb8 = 0; continue; }
                } else {
                    break;
                }
            }
        }
    }
    R(0) = gm_u16(R(6) + 66);
    R(3) = R(5) + R(0);
    NV_R(27, gm_u32(R(3) + 4));
    for (;;) {
        if (CMPS(R(27), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(27) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(6) + 66);
                R(3) = R(27) + R(0);
                NV_R(27, gm_u32(R(3) + 4));
            } else {
                break;
            }
        }
    }
    if (CMPS(R(27), 0) == 0) {
        NV_R(27, gm_u32(R(6) + 56));
        for (;;) {
            if (CMPS(R(27), 0) == 0) {
                break;
            } else {
                R(0) = gm_u32(R(27) + 12);
                if (CMPS(R(0), 1) != 0) {
                    GM_LOOP();
                    R(0) = gm_u16(R(6) + 66);
                    R(3) = R(27) + R(0);
                    NV_R(27, gm_u32(R(3) + 4));
                } else {
                    break;
                }
            }
        }
    }
    { uint32_t ea_ = (R(4) + 172); psq_l(ctx, base, 3, ea_, 0, 0); }
    NV_R(28, R(1) + 44);
    { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
    LFS(0, F_1_19209EM07_EFF8);
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(4) + 180); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802A6080u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, F_0_F000);
        STFS(R(1) + 20, 0);
        STFS(R(1) + 24, 0);
        STFS(R(1) + 28, 0);
        STFS(R(1) + 44, 0);
        STFS(R(1) + 48, 0);
        STFS(R(1) + 52, 0);
    }
    { uint32_t ea_ = (R(27) + 172); psq_l(ctx, base, 3, ea_, 0, 0); }
    NV_R(28, R(1) + 32);
    { uint32_t ea_ = (R(31) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
    LFS(0, F_1_19209EM07_EFF8);
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(27) + 180); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (R(31) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802A6110u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, F_0_F000);
        STFS(R(1) + 8, 0);
        STFS(R(1) + 12, 0);
        STFS(R(1) + 16, 0);
        STFS(R(1) + 32, 0);
        STFS(R(1) + 36, 0);
        STFS(R(1) + 40, 0);
    }
    R(4) = R(1) + 32;
    R(3) = R(1) + 44;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    LFS(0, F_1_19209EM07_EFF8);
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(29) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802A61A4u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(29) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(29) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(29) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(30) + 152);
        STFS(R(29) + 0, 0);
        LFS(0, R(30) + 156);
        STFS(R(29) + 4, 0);
        LFS(0, R(30) + 160);
        STFS(R(29) + 8, 0);
    }
    R(11) = R(1) + 80;
}

/* 0x802A6200: calls nw4r::math::FrSqrt; a 64-byte frame */
static void lyef_a6200(GM_CTX) {
    I2_FN(0x802A6200u);
    R(6) = gm_u32(R(4) + 0);
    NV_R(30, R(3));
    NV_R(31, R(4));
    NV_R(27, R(5));
    R(3) = gm_u16(R(6) + 66);
    R(4) = gm_u32(R(5) + R(3));
    for (;;) {
        if (CMPS(R(4), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(4) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(4) = gm_u32(R(4) + R(3));
            } else {
                break;
            }
        }
    }
    R(6) = gm_u16(R(6) + 66);
    R(3) = R(5) + R(6);
    NV_R(29, gm_u32(R(3) + 4));
    for (;;) {
        if (CMPS(R(29), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(29) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(3) = R(29) + R(6);
                NV_R(29, gm_u32(R(3) + 4));
            } else {
                break;
            }
        }
    }
    LFS(0, F_0_F000);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    STFS(R(1) + 20, 0);
    STFS(R(1) + 24, 0);
    STFS(R(1) + 28, 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = (R(4) + 172); psq_l(ctx, base, 3, ea_, 0, 0); }
        NV_R(28, R(1) + 20);
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
        LFS(0, F_1_19209EM07_EFF8);
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(4) + 180); psq_l(ctx, base, 3, ea_, 1, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            BL(0x802A62D4u, hle_FrSqrt__Q24nw4r4mathFf);
            { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
        }
    }
    if (CMPS(R(29), 0) == 0) {
        { uint32_t ea_ = (R(31) + 164); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(3) = R(1) + 8;
        { uint32_t ea_ = (R(27) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(31) + 172); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(27) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        { uint32_t ea_ = (R(29) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(3) = R(1) + 8;
        { uint32_t ea_ = (R(27) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(29) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(27) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    }
    NV_R(28, R(1) + 8);
    LFS(0, F_1_19209EM07_EFF8);
    { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802A6368u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    }
    R(4) = R(1) + 8;
    R(3) = R(1) + 20;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    LFS(0, F_1_19209EM07_EFF8);
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802A63D4u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 152);
        STFS(R(30) + 0, 0);
        LFS(0, R(31) + 156);
        STFS(R(30) + 4, 0);
        LFS(0, R(31) + 160);
        STFS(R(30) + 8, 0);
    }
    R(11) = R(1) + 64;
}

/* 0x802A6430: calls __dl__FPv; a 16-byte frame */
static void lyef_a6430(GM_CTX) {
    I2_FN(0x802A6430u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802A6458u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* ================================================================== nw4r::ef::DrawSmoothStripeStrategy (by use) */

/* 0x802A6F80: a leaf */
static void lyef_a6f80(GM_CTX) {
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(2) + F(1)), b_ = frsp(ctx->ps1[2] + ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    { double a_ = frsp(F(2) + F(1)), b_ = frsp(ctx->ps1[2] + ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
}

/* 0x802A8440: calls fn_8029F8F0, fn_802A7FF0, fn_802A88E0, fn_802A8930, fn_802A3120, GXBegin,
 * fn_802A8000, fn_802A3140, fn_802A8010, fn_8029F5E0, fn_802A64B0, fn_802A89D0, fn_802A8960,
 * fn_802A6CB0, fn_802A6F80, fn_802A8990, fn_802A6FB0, fn_802A7C90; virtual calls; a 336-byte frame
 * */
static void lyef_a8440(GM_CTX) {
    I2_FN(0x802A8440u);
    NV_R(28, gm_u32(R(4) + 0));
    R(0) = 0x43300000u;
    NV_R(15, R(3));
    gm_set_u32(R(1) + 192, R(0));
    R(3) = gm_u32(R(28) + 36);
    NV_R(16, R(4));
    gm_set_u32(R(1) + 200, R(0));
    NV_R(17, R(5));
    NV_R(18, R(6));
    NV_R(19, R(7));
    NV_R(20, R(8));
    BL(0x802A849Cu, hle_fn_8029F8F0);
    R(12) = gm_u32(R(15) + 0);
    NV_R(21, R(3));
    R(3) = R(15);
    R(4) = R(28);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x802A84B8u; ppc_call_indirect(ctx, base, ctx->ctr);
    NV_R(27, R(3));
    R(3) = R(15);
    R(4) = R(21);
    BL(0x802A84C8u, hle_fn_802A7FF0);
    R(12) = gm_u32(R(15) + 0);
    NV_R(14, R(3));
    R(3) = R(15);
    R(12) = gm_u32(R(12) + 16);
    R(4) = R(14);
    ctx->ctr = R(12);
    ctx->lr = 0x802A84E4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(15) + 0);
    NV_R(23, R(3));
    R(3) = R(15);
    R(4) = R(14);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802A8500u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(21) + 169);
    NV_R(26, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[2].u = ld64(base, ea_); }
    R(0) = (uint32_t)(int8_t)R(0);
    LFS(0, F_0_01_F048);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 196, R(0));
    R(3) = gm_u32(R(16) + 0);
    { uint32_t ea_ = (R(1) + 192); ctx->f[1].u = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(29, F(0) * F(1));
    BL(0x802A8530u, hle_fn_802A88E0);
    R(5) = R(3);
    R(3) = R(1) + 64;
    R(4) = R(16) + 164;
    R(5) = R(5) + 172;
    BL(0x802A8544u, hle_fn_802A8930);
    R(3) = R(15);
    R(4) = R(28);
    BL(0x802A8550u, hle_fn_802A3120);
    NV_R(22, R(3));
    R(3) = 152;
    R(0) = R(22) + 1;
    R(4) = 0;
    R(5) = (int32_t)R(0) * (int32_t)R(17);
    R(0) = R(5) + 1;
    R(5) = rotl32(R(0), 1) & 0xFFFEu;
    BL(0x802A8570u, GXBegin_801C5570);
    R(3) = R(15);
    R(4) = R(21);
    BL(0x802A857Cu, hle_fn_802A8000);
    if (CMPS(R(3), 64) != 0) {
        R(0) = R(22) ^ 0x80000000u;
        gm_set_u32(R(1) + 204, R(0));
        { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = (R(1) + 200); ctx->f[0].u = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        BL(0x802A85A4u, hle_fn_802A3140);
        ctx->f[30].u = ctx->f[1].u;
    } else {
        LFS(30, F_1_F02C);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(14), 0);
    NV_R(25, 0);
    NV_R(24, 1);
    if (!CR_BIT(ctx, 2)) {
        NV_R(25, R(22));
        NV_R(24, -1);
    }
    R(3) = R(1) + 104;
    BL(0x802A85C8u, hle_fn_802A8010);
    R(3) = R(1) + 132;
    BL(0x802A85D0u, hle_fn_802A8010);
    R(3) = R(1) + 160;
    BL(0x802A85D8u, hle_fn_802A8010);
    R(3) = R(1) + 52;
    NV_R(22, 0);
    NV_R(21, 0);
    BL(0x802A85E8u, hle_fn_8029F5E0);
    R(3) = R(1) + 40;
    BL(0x802A85F0u, hle_fn_8029F5E0);
    R(12) = R(23);
    R(3) = R(28);
    ctx->ctr = R(12);
    ctx->lr = 0x802A8600u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = R(25) ^ 0x80000000u;
    gm_set_u32(R(1) + 196, R(0));
    NV_R(23, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 192); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].u = ctx->f[29].u;
    gm_set_u32(R(1) + 8, R(20));
    R(3) = R(15);
    FS(0, F(0) - F(2));
    R(5) = R(16);
    R(6) = R(18);
    R(7) = R(23);
    R(8) = R(27);
    FS(2, F(30) * F(0));
    R(10) = R(19);
    R(4) = R(1) + 104;
    R(9) = R(23) + 172;
    BL(0x802A8648u, hle_fn_802A64B0);
    cr_cmp_s(ctx, 0, (int32_t)R(14), 0);
    NV_R(25, R(25) + R(24));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(1) + 132;
        R(4) = R(1) + 104;
        NV_R(21, 1);
        BL(0x802A8664u, hle_fn_802A89D0);
        R(0) = R(25) ^ 0x80000000u;
        gm_set_u32(R(1) + 204, R(0));
        { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(1) + 104;
        { uint32_t ea_ = (R(1) + 200); ctx->f[0].u = ld64(base, ea_); }
        R(4) = R(1) + 64;
        FS(0, F(0) - F(1));
        FS(0, F(30) * F(0));
        STFS(R(1) + 156, 0);
        BL(0x802A868Cu, hle_fn_802A8960);
        R(3) = R(1) + 116;
        R(4) = R(1) + 64;
        BL(0x802A8698u, hle_fn_802A8960);
        R(5) = R(1) + 104;
        R(3) = R(15);
        R(4) = R(17);
        R(8) = R(18);
        R(6) = R(5);
        NV_R(25, R(25) + R(24));
        R(7) = R(1) + 132;
        BL(0x802A86B8u, hle_fn_802A6CB0);
    }
    R(12) = R(26);
    R(3) = R(28);
    R(4) = R(23);
    ctx->ctr = R(12);
    ctx->lr = 0x802A86CCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = GM_HA(D_55555556);
    { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[31].u = ld64(base, ea_); }
    NV_R(29, R(3));
    NV_R(31, D_55555556);
    for (;;) {
        if (CMPS(R(29), 0) != 0) {
            GM_LOOP();
            R(4) = R(21) + 1;
            R(0) = R(25) ^ 0x80000000u;
            R(3) = ((int64_t)(int32_t)R(31) * (int32_t)R(4)) >> 32;
            gm_set_u32(R(1) + 196, R(0));
            NV_R(23, R(22));
            ctx->f[1].u = ctx->f[29].u;
            { uint32_t ea_ = (R(1) + 192); ctx->f[0].u = ld64(base, ea_); }
            NV_R(22, R(21));
            R(0) = rotl32(R(3), 1) & 0x1u;
            FS(0, F(0) - F(31));
            R(0) = R(3) + R(0);
            NV_R(30, R(1) + 104);
            R(0) = (int32_t)R(0) * 3;
            gm_set_u32(R(1) + 8, R(20));
            FS(2, F(30) * F(0));
            R(3) = R(15);
            NV_R(21, R(4) - R(0));
            R(5) = R(16);
            R(0) = (int32_t)R(21) * 28;
            R(6) = R(18);
            R(7) = R(29);
            R(8) = R(27);
            NV_R(30, R(30) + R(0));
            R(10) = R(19);
            R(4) = R(30);
            R(9) = R(29) + 172;
            BL(0x802A874Cu, hle_fn_802A64B0);
            R(9) = (int32_t)R(23) * 28;
            R(5) = R(1) + 104;
            R(3) = R(15);
            R(6) = R(5);
            R(0) = (int32_t)R(22) * 28;
            R(4) = R(17);
            R(7) = R(30);
            R(8) = R(18);
            R(5) = R(5) + R(9);
            R(6) = R(6) + R(0);
            BL(0x802A8778u, hle_fn_802A6CB0);
            R(12) = R(26);
            R(3) = R(28);
            R(4) = R(29);
            ctx->ctr = R(12);
            ctx->lr = 0x802A878Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(29, R(3));
            NV_R(25, R(25) + R(24));
        } else {
            break;
        }
    }
    if (CMPS(R(14), 0) != 0) {
        R(3) = GM_HA(D_55555556);
        NV_R(19, R(22));
        R(0) = D_55555556;
        R(6) = R(21) + 1;
        R(4) = ((int64_t)(int32_t)R(0) * (int32_t)R(6)) >> 32;
        NV_R(14, R(1) + 104);
        NV_R(22, R(21));
        NV_R(16, R(14));
        R(3) = R(1) + 16;
        R(5) = R(1) + 64;
        R(0) = rotl32(R(4), 1) & 0x1u;
        R(0) = R(4) + R(0);
        R(0) = (int32_t)R(0) * 3;
        NV_R(21, R(6) - R(0));
        R(4) = (int32_t)R(22) * 28;
        R(0) = (int32_t)R(21) * 28;
        NV_R(14, R(14) + R(4));
        NV_R(16, R(16) + R(0));
        R(4) = R(14) + 12;
        BL(0x802A87F4u, hle_fn_802A6F80);
        R(4) = R(14);
        R(3) = R(1) + 28;
        R(5) = R(1) + 64;
        BL(0x802A8804u, hle_fn_802A6F80);
        R(0) = R(25) ^ 0x80000000u;
        gm_set_u32(R(1) + 204, R(0));
        { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(1) + 76;
        { uint32_t ea_ = (R(1) + 200); ctx->f[0].u = ld64(base, ea_); }
        R(4) = R(1) + 28;
        R(5) = R(1) + 16;
        FS(0, F(0) - F(1));
        FS(1, F(30) * F(0));
        BL(0x802A882Cu, hle_fn_802A8990);
        R(4) = R(3);
        R(3) = R(16);
        BL(0x802A8838u, hle_fn_802A89D0);
        R(0) = (int32_t)R(19) * 28;
        R(5) = R(1) + 104;
        R(3) = R(15);
        R(4) = R(17);
        R(6) = R(14);
        R(7) = R(16);
        R(8) = R(18);
        R(5) = R(5) + R(0);
        BL(0x802A885Cu, hle_fn_802A6CB0);
    }
    R(0) = (int32_t)R(21) * 28;
    NV_R(14, R(1) + 104);
    R(3) = R(15);
    NV_R(16, R(14));
    NV_R(14, R(14) + R(0));
    R(4) = R(17);
    R(0) = (int32_t)R(22) * 28;
    R(8) = R(18);
    R(6) = R(14);
    R(7) = R(14);
    NV_R(16, R(16) + R(0));
    R(5) = R(16);
    BL(0x802A8890u, hle_fn_802A6CB0);
    R(3) = R(15);
    R(4) = R(16);
    R(5) = R(14);
    R(6) = R(14);
    R(7) = R(18);
    BL(0x802A88A8u, hle_fn_802A6FB0);
    BL(0x802A88ACu, hle_fn_802A7C90);
    R(11) = R(1) + 288;
    BL(0x802A88CCu, __restore_gpr_802DCD8C);
}

/* 0x802A88E0: a leaf */
static void lyef_a88e0(GM_CTX) {
    int cont_802a8910 = 0;
    R(5) = gm_u32(R(3) + 60);
    for (;;) {
        if (CMPS(R(5), 0) == 0) {
            R(3) = R(5);
            return;
        } else {
            R(0) = gm_u32(R(5) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(4) = gm_u16(R(3) + 66);
                R(5) = gm_u32(R(5) + R(4));
                for (;;) {
                    if (CMPS(R(5), 0) == 0) {
                        cont_802a8910 = 1;
                        break;
                    } else {
                        R(0) = gm_u32(R(5) + 12);
                        if (CMPS(R(0), 1) != 0) {
                            GM_LOOP();
                            R(5) = gm_u32(R(5) + R(4));
                        } else {
                            cont_802a8910 = 1;
                            break;
                        }
                    }
                }
                if (cont_802a8910) { cont_802a8910 = 0; continue; }
                if (cont_802a8910) { cont_802a8910 = 0; continue; }
            } else {
                R(3) = R(5);
                return;
            }
        }
    }
}

/* 0x802A8930: a leaf */
static void lyef_a8930(GM_CTX) {
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
}

/* 0x802A8960: a leaf */
static void lyef_a8960(GM_CTX) {
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(2) + F(1)), b_ = frsp(ctx->ps1[2] + ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    { double a_ = frsp(F(2) + F(1)), b_ = frsp(ctx->ps1[2] + ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
}

/* 0x802A8990: a leaf */
static void lyef_a8990(GM_CTX) {
    R(9) = gm_u32(R(4) + 0);
    R(8) = gm_u32(R(4) + 4);
    R(7) = gm_u32(R(4) + 8);
    R(6) = gm_u32(R(5) + 0);
    R(4) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 0, R(9));
    gm_set_u32(R(3) + 4, R(8));
    gm_set_u32(R(3) + 8, R(7));
    gm_set_u32(R(3) + 12, R(6));
    gm_set_u32(R(3) + 16, R(4));
    gm_set_u32(R(3) + 20, R(0));
    STFS(R(3) + 24, 1);
}

/* 0x802A89D0: a leaf */
static void lyef_a89d0(GM_CTX) {
    R(9) = gm_u32(R(4) + 0);
    R(8) = gm_u32(R(4) + 4);
    R(7) = gm_u32(R(4) + 8);
    R(6) = gm_u32(R(4) + 12);
    R(5) = gm_u32(R(4) + 16);
    R(0) = gm_u32(R(4) + 20);
    LFS(0, R(4) + 24);
    gm_set_u32(R(3) + 0, R(9));
    gm_set_u32(R(3) + 4, R(8));
    gm_set_u32(R(3) + 8, R(7));
    gm_set_u32(R(3) + 12, R(6));
    gm_set_u32(R(3) + 16, R(5));
    gm_set_u32(R(3) + 20, R(0));
    STFS(R(3) + 24, 0);
}

/* 0x802A8A10: calls fn_802A6850, fn_802A71D0; virtual calls; a 272-byte frame */
static void lyef_a8a10(GM_CTX) {
    I2_FN(0x802A8A10u);
    R(12) = gm_u32(R(3) + 0);
    R(0) = 0x43300000u;
    NV_R(23, gm_u32(R(4) + 0));
    NV_R(29, R(4));
    R(12) = gm_u32(R(12) + 24);
    NV_R(28, R(3));
    NV_R(30, R(5));
    NV_R(31, R(6));
    R(4) = R(23);
    gm_set_u32(R(1) + 128, R(0));
    NV_R(26, gm_u32(R(23) + 36));
    gm_set_u32(R(1) + 136, R(0));
    ctx->ctr = R(12);
    ctx->lr = 0x802A8A7Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(28) + 0);
    NV_R(22, R(3));
    R(0) = gm_u16(R(26) + 156);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 16);
    NV_R(27, R(0) & 0x800u);
    R(4) = R(27);
    ctx->ctr = R(12);
    ctx->lr = 0x802A8AA0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(28) + 0);
    NV_R(24, R(3));
    R(3) = R(28);
    R(4) = R(27);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802A8ABCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(26) + 325);
    NV_R(21, R(3));
    R(3) = gm_u8(R(26) + 326);
    R(4) = (uint32_t)(int8_t)R(0);
    R(0) = gm_u8(R(26) + 334);
    R(3) = (uint32_t)(int8_t)R(3);
    { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[3].u = ld64(base, ea_); }
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 132, R(4));
    R(3) = R(3) ^ 0x80000000u;
    R(0) = R(0) & 0xC0u;
    gm_set_u32(R(1) + 140, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 64);
    { uint32_t ea_ = (R(1) + 128); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(1) - F(3));
    LFS(1, F_0_01_F048);
    FS(0, F(0) - F(3));
    R(3) = gm_u16(R(23) + 80);
    FS(30, F(1) * F(2));
    FS(29, F(1) * F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(28, F_1_F02C);
    } else {
        R(0) = R(3) - 1;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 132, R(0));
        { uint32_t ea_ = (R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(3));
        FS(28, fres(F(0)));
        { double a_ = frsp(F(28) + F(28)), b_ = frsp(ctx->ps1[28] + ctx->ps1[28]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(28) * F(28)), b_ = frsp(ctx->ps1[28] * ctx->ps1[28]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(-(F(0) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[1] - ctx->ps1[2])); F(28) = a_; ctx->ps1[28] = b_; }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    NV_R(20, 0);
    NV_R(19, 1);
    if (!CR_BIT(ctx, 2)) {
        NV_R(20, R(3) - 1);
        NV_R(19, -1);
    }
    R(12) = R(24);
    R(3) = R(23);
    NV_R(17, 0);
    NV_R(16, 0);
    ctx->ctr = R(12);
    ctx->lr = 0x802A8B70u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = R(20) ^ 0x80000000u;
    gm_set_u32(R(1) + 140, R(0));
    NV_R(18, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].u = ctx->f[30].u;
    ctx->f[2].u = ctx->f[29].u;
    R(3) = R(28);
    FS(0, F(0) - F(3));
    R(5) = R(29);
    R(6) = R(31);
    R(7) = R(18);
    FS(3, F(28) * F(0));
    R(8) = R(22);
    R(4) = R(1) + 8;
    BL(0x802A8BB0u, hle_fn_802A6850);
    R(12) = R(21);
    R(3) = R(23);
    R(4) = R(18);
    NV_R(20, R(20) + R(19));
    ctx->ctr = R(12);
    ctx->lr = 0x802A8BC8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = GM_HA(D_55555556);
    { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[31].u = ld64(base, ea_); }
    NV_R(24, R(3));
    NV_R(27, D_55555556);
    for (;;) {
        if (CMPS(R(24), 0) != 0) {
            GM_LOOP();
            R(4) = R(16) + 1;
            R(0) = R(20) ^ 0x80000000u;
            R(3) = ((int64_t)(int32_t)R(27) * (int32_t)R(4)) >> 32;
            gm_set_u32(R(1) + 132, R(0));
            NV_R(18, R(17));
            ctx->f[1].u = ctx->f[30].u;
            { uint32_t ea_ = (R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
            NV_R(17, R(16));
            R(0) = rotl32(R(3), 1) & 0x1u;
            FS(0, F(0) - F(31));
            R(0) = R(3) + R(0);
            ctx->f[2].u = ctx->f[29].u;
            R(0) = (int32_t)R(0) * 3;
            NV_R(25, R(1) + 8);
            FS(3, F(28) * F(0));
            R(3) = R(28);
            NV_R(16, R(4) - R(0));
            R(5) = R(29);
            R(0) = (int32_t)R(16) * 40;
            R(6) = R(31);
            R(7) = R(24);
            R(8) = R(22);
            NV_R(25, R(25) + R(0));
            R(4) = R(25);
            BL(0x802A8C40u, hle_fn_802A6850);
            R(11) = (int32_t)R(18) * 40;
            R(6) = R(1) + 8;
            R(5) = gm_u8(R(26) + 332);
            R(3) = R(28);
            R(7) = R(6);
            R(10) = gm_u32(R(29) + 212);
            R(0) = (int32_t)R(17) * 40;
            R(4) = R(30);
            R(8) = R(25);
            R(9) = R(31);
            R(6) = R(6) + R(11);
            R(7) = R(7) + R(0);
            BL(0x802A8C74u, hle_fn_802A71D0);
            R(12) = R(21);
            R(3) = R(23);
            R(4) = R(24);
            ctx->ctr = R(12);
            ctx->lr = 0x802A8C88u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(24, R(3));
            NV_R(20, R(20) + R(19));
        } else {
            break;
        }
    }
    R(0) = (int32_t)R(16) * 40;
    R(7) = R(1) + 8;
    R(5) = gm_u8(R(26) + 332);
    R(3) = R(28);
    R(6) = R(7);
    R(10) = gm_u32(R(29) + 212);
    R(7) = R(7) + R(0);
    R(4) = R(30);
    R(0) = (int32_t)R(17) * 40;
    R(9) = R(31);
    R(8) = R(7);
    R(6) = R(6) + R(0);
    BL(0x802A8CCCu, hle_fn_802A71D0);
    R(11) = R(1) + 208;
    BL(0x802A8CF4u, __restore_gpr_entry_802DCD94);
}

/* 0x802A90C0: calls fn_802A6850, fn_802A71D0; virtual calls; a 400-byte frame */
static void lyef_a90c0(GM_CTX) {
    I2_FN(0x802A90C0u);
    int cont_802a91e8 = 0;
    R(12) = gm_u32(R(3) + 0);
    R(0) = 0x43300000u;
    NV_R(29, gm_u32(R(4) + 0));
    NV_R(20, R(4));
    R(12) = gm_u32(R(12) + 24);
    NV_R(19, R(3));
    NV_R(21, R(5));
    NV_R(22, R(6));
    R(4) = R(29);
    gm_set_u32(R(1) + 232, R(0));
    NV_R(31, gm_u32(R(29) + 36));
    gm_set_u32(R(1) + 240, R(0));
    ctx->ctr = R(12);
    ctx->lr = 0x802A912Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(19) + 0);
    NV_R(28, R(3));
    R(0) = gm_u16(R(31) + 156);
    R(3) = R(19);
    R(12) = gm_u32(R(12) + 16);
    NV_R(30, R(0) & 0x800u);
    R(4) = R(30);
    ctx->ctr = R(12);
    ctx->lr = 0x802A9150u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(19) + 0);
    NV_R(14, R(3));
    R(3) = R(19);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802A916Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(31) + 326);
    NV_R(27, R(3));
    R(4) = gm_u8(R(31) + 325);
    R(0) = (uint32_t)(int8_t)R(0);
    { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[3].u = ld64(base, ea_); }
    R(3) = (uint32_t)(int8_t)R(4);
    LFS(1, F_0_01_F048);
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(R(1) + 236, R(3));
    R(0) = R(0) ^ 0x80000000u;
    R(4) = gm_u32(R(20) + 0);
    gm_set_u32(R(1) + 244, R(0));
    { uint32_t ea_ = (R(1) + 232); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 240); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    R(3) = gm_u32(R(4) + 60);
    FS(0, F(0) - F(3));
    FS(31, F(1) * F(2));
    FS(30, F(1) * F(0));
    for (;;) {
        if (CMPS(R(3), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(3) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(5) = gm_u16(R(4) + 66);
                R(3) = gm_u32(R(3) + R(5));
                for (;;) {
                    if (CMPS(R(3), 0) == 0) {
                        cont_802a91e8 = 1;
                        break;
                    } else {
                        R(0) = gm_u32(R(3) + 12);
                        if (CMPS(R(0), 1) != 0) {
                            GM_LOOP();
                            R(3) = gm_u32(R(3) + R(5));
                        } else {
                            cont_802a91e8 = 1;
                            break;
                        }
                    }
                }
                if (cont_802a91e8) { cont_802a91e8 = 0; continue; }
                if (cont_802a91e8) { cont_802a91e8 = 0; continue; }
            } else {
                break;
            }
        }
    }
    { uint32_t ea_ = (R(20) + 164); psq_l(ctx, base, 0, ea_, 0, 0); }
    R(4) = R(1) + 20;
    { uint32_t ea_ = (R(3) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
    R(0) = gm_u8(R(31) + 334);
    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { uint32_t ea_ = (R(3) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
    R(0) = R(0) & 0xC0u;
    { uint32_t ea_ = (R(20) + 172); psq_l(ctx, base, 0, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 64);
    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    R(3) = gm_u16(R(29) + 80);
    { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
    if (CR_BIT(ctx, 2)) {
        LFS(29, F_1_F02C);
    } else {
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 236, R(0));
        { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = (R(1) + 232); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(29, fres(F(0)));
        { double a_ = frsp(F(29) + F(29)), b_ = frsp(ctx->ps1[29] + ctx->ps1[29]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(29) * F(29)), b_ = frsp(ctx->ps1[29] * ctx->ps1[29]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(-(F(0) * F(1) - F(2))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[1] - ctx->ps1[2])); F(29) = a_; ctx->ps1[29] = b_; }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    NV_R(26, 0);
    NV_R(25, 1);
    if (!CR_BIT(ctx, 2)) {
        NV_R(26, R(3));
        NV_R(25, -1);
    }
    R(12) = R(14);
    R(3) = R(29);
    NV_R(24, 0);
    NV_R(23, 0);
    ctx->ctr = R(12);
    ctx->lr = 0x802A9290u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = R(26) ^ 0x80000000u;
    gm_set_u32(R(1) + 244, R(0));
    { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[3].u = ld64(base, ea_); }
    ctx->f[1].u = ctx->f[31].u;
    { uint32_t ea_ = (R(1) + 240); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[2].u = ctx->f[30].u;
    gm_set_u32(R(1) + 248, R(3));
    R(3) = R(19);
    FS(0, F(0) - F(3));
    R(7) = gm_u32(R(1) + 248);
    R(5) = R(20);
    R(6) = R(22);
    R(8) = R(28);
    FS(3, F(29) * F(0));
    R(4) = R(1) + 112;
    BL(0x802A92D0u, hle_fn_802A6850);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    NV_R(26, R(26) + R(25));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(26) ^ 0x80000000u;
        gm_set_u32(R(1) + 236, R(0));
        R(6) = R(1) + 112;
        NV_R(15, gm_u32(R(1) + 112));
        { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[1].u = ld64(base, ea_); }
        R(5) = R(1) + 20;
        { uint32_t ea_ = (R(1) + 232); ctx->f[0].u = ld64(base, ea_); }
        R(3) = R(19);
        { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(4) = R(21);
        FS(0, F(0) - F(1));
        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
        R(10) = gm_u32(R(1) + 116);
        R(7) = R(6);
        { double a_ = frsp(F(2) + F(1)), b_ = frsp(ctx->ps1[2] + ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
        { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        NV_R(16, gm_u32(R(1) + 120));
        FS(0, F(29) * F(0));
        NV_R(17, gm_u32(R(1) + 124));
        R(9) = R(22);
        NV_R(18, gm_u32(R(1) + 128));
        NV_R(26, R(26) + R(25));
        R(12) = gm_u32(R(1) + 132);
        R(11) = gm_u32(R(1) + 136);
        R(8) = R(1) + 152;
        R(0) = gm_u32(R(1) + 140);
        NV_R(23, 1);
        NV_R(14, gm_u32(R(1) + 144));
        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(6) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
        { double a_ = frsp(F(2) + F(1)), b_ = frsp(ctx->ps1[2] + ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
        gm_set_u32(R(1) + 152, R(15));
        gm_set_u32(R(1) + 156, R(10));
        gm_set_u32(R(1) + 160, R(16));
        gm_set_u32(R(1) + 164, R(17));
        gm_set_u32(R(1) + 168, R(18));
        gm_set_u32(R(1) + 172, R(12));
        gm_set_u32(R(1) + 176, R(11));
        gm_set_u32(R(1) + 180, R(0));
        gm_set_u32(R(1) + 184, R(14));
        STFS(R(1) + 188, 0);
        { uint32_t ea_ = (R(6) + 8); psq_st(ctx, base, 3, ea_, 1, 0); }
        gm_set_u32(R(1) + 76, R(10));
        R(5) = gm_u8(R(31) + 332);
        gm_set_u32(R(1) + 72, R(15));
        R(10) = gm_u32(R(20) + 212);
        gm_set_u32(R(1) + 80, R(16));
        gm_set_u32(R(1) + 84, R(17));
        gm_set_u32(R(1) + 88, R(18));
        gm_set_u32(R(1) + 92, R(12));
        gm_set_u32(R(1) + 96, R(11));
        gm_set_u32(R(1) + 100, R(0));
        gm_set_u32(R(1) + 104, R(14));
        STFS(R(1) + 108, 0);
        BL(0x802A93B8u, hle_fn_802A71D0);
    }
    R(12) = R(27);
    R(3) = R(29);
    R(4) = gm_u32(R(1) + 248);
    ctx->ctr = R(12);
    ctx->lr = 0x802A93CCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = GM_HA(D_55555556);
    { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[28].u = ld64(base, ea_); }
    NV_R(16, R(3));
    NV_R(14, D_55555556);
    for (;;) {
        if (CMPS(R(16), 0) != 0) {
            GM_LOOP();
            R(4) = R(23) + 1;
            R(0) = R(26) ^ 0x80000000u;
            R(3) = ((int64_t)(int32_t)R(14) * (int32_t)R(4)) >> 32;
            gm_set_u32(R(1) + 244, R(0));
            NV_R(17, R(24));
            ctx->f[1].u = ctx->f[31].u;
            { uint32_t ea_ = (R(1) + 240); ctx->f[0].u = ld64(base, ea_); }
            NV_R(24, R(23));
            R(0) = rotl32(R(3), 1) & 0x1u;
            FS(0, F(0) - F(28));
            R(0) = R(3) + R(0);
            ctx->f[2].u = ctx->f[30].u;
            R(0) = (int32_t)R(0) * 3;
            NV_R(15, R(1) + 112);
            FS(3, F(29) * F(0));
            R(3) = R(19);
            NV_R(23, R(4) - R(0));
            R(5) = R(20);
            R(0) = (int32_t)R(23) * 40;
            R(6) = R(22);
            R(7) = R(16);
            R(8) = R(28);
            NV_R(15, R(15) + R(0));
            R(4) = R(15);
            BL(0x802A9444u, hle_fn_802A6850);
            R(11) = (int32_t)R(17) * 40;
            R(6) = R(1) + 112;
            R(5) = gm_u8(R(31) + 332);
            R(3) = R(19);
            R(7) = R(6);
            R(10) = gm_u32(R(20) + 212);
            R(0) = (int32_t)R(24) * 40;
            R(4) = R(21);
            R(8) = R(15);
            R(9) = R(22);
            R(6) = R(6) + R(11);
            R(7) = R(7) + R(0);
            BL(0x802A9478u, hle_fn_802A71D0);
            R(12) = R(27);
            R(3) = R(29);
            R(4) = R(16);
            ctx->ctr = R(12);
            ctx->lr = 0x802A948Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(16, R(3));
            NV_R(26, R(26) + R(25));
        } else {
            break;
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = GM_HA(D_55555556);
        R(6) = R(24);
        R(0) = D_55555556;
        R(12) = R(23) + 1;
        R(5) = ((int64_t)(int32_t)R(0) * (int32_t)R(12)) >> 32;
        NV_R(24, R(23));
        R(0) = R(26) ^ 0x80000000u;
        gm_set_u32(R(1) + 236, R(0));
        R(4) = R(1) + 20;
        { uint32_t ea_ = D_I2F_SIGNED_F040; ctx->f[1].u = ld64(base, ea_); }
        R(0) = rotl32(R(5), 1) & 0x1u;
        R(7) = R(1) + 112;
        R(8) = (int32_t)R(24) * 40;
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
        R(0) = R(5) + R(0);
        { uint32_t ea_ = (R(1) + 232); ctx->f[0].u = ld64(base, ea_); }
        R(11) = R(1) + 124;
        R(7) = R(7) + R(8);
        R(10) = R(11) + R(8);
        { uint32_t ea_ = (R(7) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = (int32_t)R(0) * 3;
        R(9) = R(1) + 136;
        { double a_ = frsp(F(2) + F(3)), b_ = frsp(ctx->ps1[2] + ctx->ps1[3]); F(2) = a_; ctx->ps1[2] = b_; }
        R(3) = R(1) + 8;
        R(5) = R(9) + R(8);
        NV_R(17, gm_u32(R(11) + R(8)));
        NV_R(23, R(12) - R(0));
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
        { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
        NV_R(27, (int32_t)R(23) * 40);
        { uint32_t ea_ = (R(7) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        R(8) = R(1) + 112;
        NV_R(16, gm_u32(R(10) + 4));
        FS(0, F(0) - F(1));
        NV_R(15, gm_u32(R(10) + 8));
        NV_R(14, gm_u32(R(5) + 0));
        { double a_ = frsp(F(2) + F(3)), b_ = frsp(ctx->ps1[2] + ctx->ps1[3]); F(2) = a_; ctx->ps1[2] = b_; }
        R(12) = gm_u32(R(5) + 4);
        R(10) = R(9) + R(27);
        R(0) = gm_u32(R(5) + 8);
        FS(0, F(29) * F(0));
        NV_R(26, gm_u32(R(1) + 8));
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
        NV_R(28, (int32_t)R(6) * 40);
        NV_R(25, gm_u32(R(1) + 12));
        R(6) = R(1) + 112;
        { uint32_t ea_ = R(8) + R(27); st32(base, ea_, R(26)); R(8) = ea_; }
        R(5) = R(1) + 148;
        NV_R(18, gm_u32(R(1) + 16));
        gm_set_u32(R(8) + 4, R(25));
        R(3) = R(19);
        R(4) = R(21);
        R(9) = R(22);
        gm_set_u32(R(8) + 8, R(18));
        R(6) = R(6) + R(28);
        { uint32_t ea_ = R(11) + R(27); st32(base, ea_, R(17)); R(11) = ea_; }
        gm_set_u32(R(11) + 4, R(16));
        gm_set_u32(R(11) + 8, R(15));
        gm_set_u32(R(10) + 0, R(14));
        gm_set_u32(R(10) + 4, R(12));
        gm_set_u32(R(10) + 8, R(0));
        STFS(R(5) + R(27), 0);
        gm_set_u32(R(1) + 32, R(26));
        R(5) = gm_u8(R(31) + 332);
        gm_set_u32(R(1) + 36, R(25));
        R(10) = gm_u32(R(20) + 212);
        gm_set_u32(R(1) + 40, R(18));
        gm_set_u32(R(1) + 44, R(17));
        gm_set_u32(R(1) + 48, R(16));
        gm_set_u32(R(1) + 52, R(15));
        gm_set_u32(R(1) + 56, R(14));
        gm_set_u32(R(1) + 60, R(12));
        gm_set_u32(R(1) + 64, R(0));
        STFS(R(1) + 68, 0);
        BL(0x802A95D0u, hle_fn_802A71D0);
    }
    R(0) = (int32_t)R(23) * 40;
    R(7) = R(1) + 112;
    R(5) = gm_u8(R(31) + 332);
    R(3) = R(19);
    R(6) = R(7);
    R(10) = gm_u32(R(20) + 212);
    R(7) = R(7) + R(0);
    R(4) = R(21);
    R(0) = (int32_t)R(24) * 40;
    R(9) = R(22);
    R(8) = R(7);
    R(6) = R(6) + R(0);
    BL(0x802A9604u, hle_fn_802A71D0);
    R(11) = R(1) + 336;
    BL(0x802A962Cu, __restore_gpr_802DCD8C);
}

/* 0x802AABB0: calls nw4r::math::FrSqrt; a 16-byte frame */
static void lyef_aabb0(GM_CTX) {
    I2_FN(0x802AABB0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(7) = gm_u32(R(4) + 0);
    R(0) = gm_u16(R(7) + 66);
    R(6) = R(5) + R(0);
    R(6) = gm_u32(R(6) + 4);
    for (;;) {
        if (CMPS(R(6), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(6) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(0) = gm_u16(R(7) + 66);
                R(6) = R(6) + R(0);
                R(6) = gm_u32(R(6) + 4);
            } else {
                break;
            }
        }
    }
    if (CMPS(R(6), 0) == 0) {
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (R(4) + 164); psq_l(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(4) + 172); psq_l(ctx, base, 0, ea_, 1, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (R(6) + 172); psq_l(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(6) + 180); psq_l(ctx, base, 0, ea_, 1, 0); }
        { double a_ = frsp(F(1) - F(0)), b_ = frsp(ctx->ps1[1] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    }
    { uint32_t ea_ = (R(3) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    LFS(0, F_1_19209EM07_F020);
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802AAC78u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 152);
        STFS(R(30) + 0, 0);
        LFS(0, R(31) + 156);
        STFS(R(30) + 4, 0);
        LFS(0, R(31) + 160);
        STFS(R(30) + 8, 0);
    }
}

/* 0x802AB220: calls nw4r::math::FrSqrt; a 64-byte frame */
static void lyef_ab220(GM_CTX) {
    I2_FN(0x802AB220u);
    R(6) = gm_u32(R(4) + 0);
    NV_R(30, R(3));
    NV_R(31, R(4));
    NV_R(27, R(5));
    R(3) = gm_u16(R(6) + 66);
    R(4) = gm_u32(R(5) + R(3));
    for (;;) {
        if (CMPS(R(4), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(4) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(4) = gm_u32(R(4) + R(3));
            } else {
                break;
            }
        }
    }
    R(6) = gm_u16(R(6) + 66);
    R(3) = R(5) + R(6);
    NV_R(29, gm_u32(R(3) + 4));
    for (;;) {
        if (CMPS(R(29), 0) == 0) {
            break;
        } else {
            R(0) = gm_u32(R(29) + 12);
            if (CMPS(R(0), 1) != 0) {
                GM_LOOP();
                R(3) = R(29) + R(6);
                NV_R(29, gm_u32(R(3) + 4));
            } else {
                break;
            }
        }
    }
    LFS(0, F_0_F028);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    STFS(R(1) + 20, 0);
    STFS(R(1) + 24, 0);
    STFS(R(1) + 28, 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = (R(4) + 172); psq_l(ctx, base, 3, ea_, 0, 0); }
        NV_R(28, R(1) + 20);
        { uint32_t ea_ = (R(5) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
        LFS(0, F_1_19209EM07_F020);
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(4) + 180); psq_l(ctx, base, 3, ea_, 1, 0); }
        { uint32_t ea_ = (R(5) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            BL(0x802AB2F4u, hle_FrSqrt__Q24nw4r4mathFf);
            { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
            { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
        }
    }
    if (CMPS(R(29), 0) == 0) {
        { uint32_t ea_ = (R(31) + 164); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(3) = R(1) + 8;
        { uint32_t ea_ = (R(27) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(31) + 172); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(27) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        { uint32_t ea_ = (R(29) + 172); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(3) = R(1) + 8;
        { uint32_t ea_ = (R(27) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(29) + 180); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(27) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(3) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) - F(1)), b_ = frsp(ctx->ps1[2] - ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(3) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    }
    NV_R(28, R(1) + 8);
    LFS(0, F_1_19209EM07_F020);
    { uint32_t ea_ = (R(28) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802AB388u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(28) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(28) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(28) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(28) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    }
    R(4) = R(1) + 8;
    R(3) = R(1) + 20;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    LFS(0, F_1_19209EM07_F020);
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(3) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (R(4) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(3) - F(2)), b_ = frsp(ctx->ps1[3] - ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(2) * F(2) + F(1)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(2) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        BL(0x802AB3F4u, hle_FrSqrt__Q24nw4r4mathFf);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
        R(0) = 1;
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
        { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
        { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 152);
        STFS(R(30) + 0, 0);
        LFS(0, R(31) + 156);
        STFS(R(30) + 4, 0);
        LFS(0, R(31) + 160);
        STFS(R(30) + 8, 0);
    }
    R(11) = R(1) + 64;
}

/* 0x802AB450: calls __dl__FPv; a 16-byte frame */
static void lyef_ab450(GM_CTX) {
    I2_FN(0x802AB450u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802AB478u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x802AB490: a leaf */
static void lyef_ab490(GM_CTX) {
    R(6) = gm_u32(R(4) + 0);
    R(0) = rotl32(R(5), 2) & 0x3FFFCu;
    R(4) = gm_u32(R(6) + 4);
    R(5) = R(4) + R(6);
    { uint32_t ea_ = R(5) + 8; R(4) = ld32(base, ea_); R(5) = ea_; }
    R(4) = R(4) + R(5);
    R(4) = R(4) + 4;
    R(4) = R(4) + R(0);
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x802AB4C0: a leaf */
static void lyef_ab4c0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(3) = gm_u32(R(3) + 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 4);
        R(0) = R(0) & 0xFFFFFFF7u;
        gm_set_u8(R(3) + 4, R(0));
    } else {
        R(0) = gm_u8(R(3) + 4);
        R(0) = R(0) | 0x8u;
        gm_set_u8(R(3) + 4, R(0));
    }
}

/* ================================================================== nw4r::lyt */

/* 0x802AB810: calls nw4r::ut::detail::LinkListImpl::Erase; a 16-byte frame */
static void lyef_ab810(GM_CTX) {
    I2_FN(0x802AB810u);
    R(3) = R(3) + 16;
    NV_R(31, R(4));
    R(4) = R(4) + 4;
    BL(0x802AB830u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    R(0) = 0;
    gm_set_u32(R(31) + 12, R(0));
}

/* 0x802AB850: a leaf */
static void lyef_ab850(GM_CTX) {
    R(0) = -1;
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x802AB860: a leaf */
static void lyef_ab860(GM_CTX) {

}

/* 0x802AB870: virtual calls */
static void lyef_ab870(GM_CTX) {
    if (CMPU(R(4), 0x10u) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        R(3) = gm_u8(R(3) + 184);
    }
}

/* 0x802AB890: a leaf */
static void lyef_ab890(GM_CTX) {

}

/* 0x802AB8C0: a leaf */
static void lyef_ab8c0(GM_CTX) {

}

/* 0x802AB8D0: a leaf */
static void lyef_ab8d0(GM_CTX) {
    R(3) = 255;
}

/* 0x802AB8E0: a leaf */
static void lyef_ab8e0(GM_CTX) {

}

/* 0x802ABF70: virtual calls; a 32-byte frame */
static void lyef_abf70(GM_CTX) {
    I2_FN(0x802ABF70u);
    NV_R(30, R(3));
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x802ABFA8u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(29), 0) != 0) {
        { uint32_t ea_ = R(30) + 20; R(31) = ld32(base, ea_); R(30) = ea_; }
        for (;;) {
            if (CMPU(R(31), R(30)) != 0) {
                GM_LOOP();
                R(12) = gm_u32(R(31) - 4);
                R(3) = R(31) - 4;
                R(4) = R(28);
                R(5) = R(29);
                R(12) = gm_u32(R(12) + 72);
                ctx->ctr = R(12);
                ctx->lr = 0x802ABFD4u; ppc_call_indirect(ctx, base, ctx->ctr);
                NV_R(31, gm_u32(R(31) + 0));
            } else {
                return;
            }
        }
    }
}

/* 0x802AC000: virtual calls */
static void lyef_ac000(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(5) = R(4);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 72);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802AC1E0: virtual calls; a 32-byte frame */
static void lyef_ac1e0(GM_CTX) {
    I2_FN(0x802AC1E0u);
    R(12) = gm_u32(R(3) + 0);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    R(12) = gm_u32(R(12) + 88);
    NV_R(29, R(6));
    ctx->ctr = R(12);
    ctx->lr = 0x802AC214u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(0) = cntlzw(R(28));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u8(R(3) + 14, R(0));
    }
    R(12) = gm_u32(R(26) + 0);
    R(3) = R(26);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    ctx->lr = 0x802AC23Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    NV_R(30, R(3) & 0xFFu);
    NV_R(31, 0);
    for (;;) {
        R(0) = R(31) & 0xFFu;
        if (CMPU(R(0), R(30)) < 0) {
            GM_LOOP();
            R(12) = gm_u32(R(26) + 0);
            R(3) = R(26);
            R(4) = R(31) & 0xFFu;
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            ctx->lr = 0x802AC260u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(27);
            R(5) = R(28);
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            ctx->lr = 0x802AC278u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(31, R(31) + 1);
        } else {
            break;
        }
    }
    if (CMPS(R(29), 0) != 0) {
        NV_R(31, gm_u32(R(26) + 20));
        NV_R(30, R(26) + 20);
        for (;;) {
            if (CMPU(R(31), R(30)) != 0) {
                GM_LOOP();
                R(12) = gm_u32(R(31) - 4);
                R(3) = R(31) - 4;
                R(4) = R(27);
                R(5) = R(28);
                R(12) = gm_u32(R(12) + 96);
                R(6) = R(29);
                ctx->ctr = R(12);
                ctx->lr = 0x802AC2BCu; ppc_call_indirect(ctx, base, ctx->ctr);
                NV_R(31, gm_u32(R(31) + 0));
            } else {
                R(11) = R(1) + 32;
                return;
            }
        }
    }
    R(11) = R(1) + 32;
}

/* ================================================================== nw4r::lyt::GroupContainer */

/* 0x802ACA70: calls nw4r::lyt::GroupContainer::FindGroupByName; a 32-byte frame */
static void lyef_aca70(GM_CTX) {
    I2_FN(0x802ACA70u);
    int cont_802acb14 = 0;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, 0);
    for (;;) {
        R(0) = R(31) & 0xFFFFu;
        if (CMPU(R(0), R(28)) < 0) {
            GM_LOOP();
            R(0) = R(31) & 0xFFFFu;
            R(3) = R(26);
            R(0) = (int32_t)R(0) * 20;
            R(4) = R(27) + R(0);
            BL(0x802ACAB4u, hle_FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc);
            R(4) = gm_u32(R(3) + 16);
            R(0) = R(3) + 16;
            for (;;) {
                if (CMPU(R(4), R(0)) != 0) {
                    GM_LOOP();
                    R(3) = gm_u32(R(4) + 8);
                    if (CMPU(R(3), R(30)) != 0) {
                        if (CMPS(R(29), 0) != 0) {
                            R(5) = gm_u32(R(30) + 12);
                            for (;;) {
                                if (CMPS(R(5), 0) != 0) {
                                    GM_LOOP();
                                    if (CMPU(R(3), R(5)) != 0) {
                                        R(5) = gm_u32(R(5) + 12);
                                    } else {
                                        R(3) = 1;
                                        R(11) = R(1) + 32;
                                        return;
                                    }
                                } else {
                                    break;
                                }
                            }
                        }
                        R(4) = gm_u32(R(4) + 0);
                    } else {
                        R(3) = 1;
                        R(11) = R(1) + 32;
                        return;
                    }
                } else {
                    NV_R(31, R(31) + 1);
                    cont_802acb14 = 1;
                    break;
                }
            }
            if (cont_802acb14) { cont_802acb14 = 0; continue; }
        } else {
            R(3) = 0;
            R(11) = R(1) + 32;
            return;
        }
    }
}

/* ================================================================== nw4r::lyt::Layout */

/* 0x802AD080 nw4r::lyt::Layout::CreateAnimTransform: calls nw4r::lyt::AnimResource::Set; virtual
 * calls; a 32-byte frame */
static void lyef_nw4r_lyt_Layout_CreateAnimTransform(GM_CTX) {
    I2_FN(0x802AD080u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(1) + 8;
    BL(0x802AD0A4u, hle_Set__Q34nw4r3lyt12AnimResourceFPCv);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(5) = R(31);
    R(4) = R(1) + 8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x802AD0C0u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802AD0E0 nw4r::lyt::Layout::CreateAnimTransform: virtual calls; a 32-byte frame */
static void lyef_nw4r_lyt_Layout_CreateAnimTransform_2(GM_CTX) {
    I2_FN(0x802AD0E0u);
    NV_R(31, gm_u32(R(4) + 4));
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    NV_R(29, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802AD120u; ppc_call_indirect(ctx, base, ctx->ctr);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31);
            R(5) = R(29);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x802AD144u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = R(30);
    } else {
        R(3) = 0;
    }
}

/* 0x802AD170 nw4r::lyt::Layout::BindAnimation: virtual calls */
static void lyef_nw4r_lyt_Layout_BindAnimation(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(5) = 1;
        R(6) = 0;
        R(12) = gm_u32(R(12) + 68);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x802AD1A0 nw4r::lyt::Layout::UnbindAnimation: virtual calls */
static void lyef_nw4r_lyt_Layout_UnbindAnimation(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(5) = 1;
        R(12) = gm_u32(R(12) + 72);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x802AD1D0 nw4r::lyt::Layout::UnbindAllAnimation: virtual calls */
static void lyef_nw4r_lyt_Layout_UnbindAllAnimation(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802AD1F0 nw4r::lyt::Layout::BindAnimationAuto: calls nw4r::lyt::AnimResource::GetGroupNum,
 * nw4r::lyt::AnimResource::GetGroupArray, nw4r::lyt::GroupContainer::FindGroupByName,
 * nw4r::lyt::AnimResource::IsDescendingBind, nw4r::lyt::AnimResource::CalcAnimationNum,
 * nw4r::lyt::BindAnimation, nw4r::lyt::AnimResource::GetAnimationShareInfoNum,
 * nw4r::lyt::AnimResource::GetAnimationShareInfoArray, nw4r::lyt::AnimResource::__ct, fn_802B5E10,
 * fn_802B5E50, fn_802ACA70, fn_802B60B0; virtual calls; a 96-byte frame */
static void lyef_nw4r_lyt_Layout_BindAnimationAuto(GM_CTX) {
    I2_FN(0x802AD1F0u);
    R(0) = gm_u32(R(3) + 16);
    NV_R(29, R(3));
    NV_R(30, R(4));
    NV_R(31, R(5));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(4) + 4);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x802AD248u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(22, R(3));
            R(3) = R(30);
            BL(0x802AD254u, hle_GetGroupNum__Q34nw4r3lyt12AnimResourceCFv);
            R(0) = R(3) & 0xFFFFu;
            CR0(ctx, R(0));
            NV_R(24, R(3));
            NV_R(26, 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x802AD2B0u, hle_GetGroupArray__Q34nw4r3lyt12AnimResourceCFv);
                NV_R(27, R(3));
                NV_R(25, R(24) & 0xFFFFu);
                NV_R(23, R(27));
                NV_R(28, 0);
                for (;;) {
                    if (CMPS(R(28), R(25)) < 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(29) + 20);
                        R(4) = R(23);
                        BL(0x802AD2D0u, hle_FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc);
                        NV_R(21, R(3));
                        R(3) = R(30);
                        BL(0x802AD2DCu, hle_IsDescendingBind__Q34nw4r3lyt12AnimResourceCFv);
                        R(5) = R(3);
                        R(3) = R(30);
                        R(4) = R(21);
                        BL(0x802AD2ECu, hle_CalcAnimationNum__Q34nw4r3lyt12AnimResourceCFPQ34nw4r3lyt5Groupb);
                        NV_R(26, R(26) + R(3));
                        NV_R(23, R(23) + 20);
                        NV_R(28, R(28) + 1);
                    } else {
                        break;
                    }
                }
                R(12) = gm_u32(R(22) + 0);
                R(3) = R(22);
                R(5) = R(31);
                R(6) = R(26) & 0xFFFFu;
                R(12) = gm_u32(R(12) + 16);
                R(4) = gm_u32(R(30) + 4);
                ctx->ctr = R(12);
                ctx->lr = 0x802AD320u; ppc_call_indirect(ctx, base, ctx->ctr);
                NV_R(25, R(24) & 0xFFFFu);
                NV_R(21, 0);
                for (;;) {
                    if (CMPS(R(21), R(25)) < 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(29) + 20);
                        R(4) = R(27);
                        BL(0x802AD338u, hle_FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc);
                        NV_R(23, R(3));
                        R(3) = R(30);
                        BL(0x802AD344u, hle_IsDescendingBind__Q34nw4r3lyt12AnimResourceCFv);
                        R(5) = R(3);
                        R(3) = R(23);
                        R(4) = R(22);
                        R(6) = 1;
                        BL(0x802AD358u, hle_BindAnimation__Q24nw4r3lytFPQ34nw4r3lyt5GroupPQ34nw4r3lyt13AnimTransformbb);
                        NV_R(27, R(27) + 20);
                        NV_R(21, R(21) + 1);
                    } else {
                        break;
                    }
                }
            } else {
                R(12) = gm_u32(R(22) + 0);
                R(3) = R(22);
                R(4) = gm_u32(R(30) + 4);
                R(5) = R(31);
                R(12) = gm_u32(R(12) + 16);
                R(6) = gm_u16(R(4) + 14);
                ctx->ctr = R(12);
                ctx->lr = 0x802AD284u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(3) = gm_u32(R(29) + 16);
                R(4) = R(22);
                R(5) = 1;
                R(6) = 1;
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 68);
                ctx->ctr = R(12);
                ctx->lr = 0x802AD2A4u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            R(3) = R(30);
            BL(0x802AD370u, hle_GetAnimationShareInfoNum__Q34nw4r3lyt12AnimResourceCFv);
            R(0) = R(3) & 0xFFFFu;
            CR0(ctx, R(0));
            NV_R(25, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x802AD384u, hle_GetAnimationShareInfoArray__Q34nw4r3lyt12AnimResourceCFv);
                NV_R(23, R(3));
                NV_R(26, R(25) & 0xFFFFu);
                NV_R(21, 0);
                for (;;) {
                    if (CMPS(R(21), R(26)) < 0) {
                        GM_LOOP();
                        R(3) = gm_u32(R(29) + 16);
                        R(4) = R(23);
                        R(5) = 1;
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802AD3B0u; ppc_call_indirect(ctx, base, ctx->ctr);
                        NV_R(20, R(3));
                        R(3) = R(1) + 8;
                        BL(0x802AD3BCu, hle___ct__Q34nw4r3lyt12AnimResourceFv);
                        R(3) = R(1) + 8;
                        BL(0x802AD3C4u, hle_fn_802B5E10);
                        R(4) = R(20);
                        R(5) = R(30);
                        R(3) = R(1) + 8;
                        BL(0x802AD3D4u, hle_fn_802B5E50);
                        R(0) = gm_u16(R(1) + 26);
                        if (CMPS(R(0), 0) != 0) {
                            R(3) = gm_u32(R(29) + 20);
                            R(4) = R(23) + 17;
                            BL(0x802AD3ECu, hle_FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc);
                            NV_R(28, gm_u32(R(3) + 16));
                            NV_R(27, R(3) + 16);
                            for (;;) {
                                if (CMPU(R(28), R(27)) != 0) {
                                    GM_LOOP();
                                    do {
                                        NV_R(22, gm_u32(R(28) + 8));
                                        if (CMPU(R(22), R(20)) != 0) {
                                            R(0) = R(24) & 0xFFFFu;
                                            CR0(ctx, R(0));
                                            if (!CR_BIT(ctx, 2)) {
                                                R(3) = R(30);
                                                BL(0x802AD414u, hle_IsDescendingBind__Q34nw4r3lyt12AnimResourceCFv);
                                                NV_R(25, R(3));
                                                R(3) = R(30);
                                                BL(0x802AD420u, hle_GetGroupArray__Q34nw4r3lyt12AnimResourceCFv);
                                                R(4) = R(3);
                                                R(3) = gm_u32(R(29) + 20);
                                                R(6) = R(25);
                                                R(7) = R(22);
                                                R(5) = R(24) & 0xFFFFu;
                                                BL(0x802AD438u, hle_fn_802ACA70);
                                                if (CMPS(R(3), 0) == 0) {
                                                    break;
                                                }
                                            }
                                            R(5) = gm_u32(R(28) + 8);
                                            R(4) = R(29);
                                            R(6) = R(31);
                                            R(3) = R(1) + 8;
                                            BL(0x802AD454u, hle_fn_802B60B0);
                                        }
                                    } while (0);
                                    NV_R(28, gm_u32(R(28) + 0));
                                } else {
                                    break;
                                }
                            }
                        }
                        NV_R(23, R(23) + 36);
                        NV_R(21, R(21) + 1);
                    } else {
                        R(3) = 1;
                        R(11) = R(1) + 96;
                        return;
                    }
                }
            }
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 96;
}

/* 0x802AD490 nw4r::lyt::Layout::SetAnimationEnable: virtual calls */
static void lyef_nw4r_lyt_Layout_SetAnimationEnable(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(6) = 1;
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x802AD560 nw4r::lyt::Layout::SetTagProcessor: calls fn_802AC8B0; virtual calls; a 48-byte frame
 * */
static void lyef_nw4r_lyt_Layout_SetTagProcessor(GM_CTX) {
    I2_FN(0x802AD560u);
    do {
        NV_R(25, gm_u32(R(3) + 16));
        NV_R(31, R(4));
        NV_R(23, NW4R_LYT_TEXT_BOX_TYPE_INFO);
        if (CMPS(R(25), 0) != 0) {
            R(12) = gm_u32(R(25) + 0);
            R(3) = R(25);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x802AD59Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            for (;;) {
                if (CMPS(R(3), 0) != 0) {
                    GM_LOOP();
                    if (CMPU(R(3), R(23)) != 0) {
                        R(3) = gm_u32(R(3) + 0);
                    } else {
                        R(0) = 1;
                        break;
                    }
                } else {
                    R(0) = 0;
                    break;
                }
            }
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(25);
                break;
            }
        }
        R(3) = 0;
    } while (0);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u32(R(3) + 248, R(31));
    }
    NV_R(30, gm_u32(R(25) + 20));
    NV_R(27, R(25) + 20);
    NV_R(24, NW4R_LYT_TEXT_BOX_TYPE_INFO);
    NV_R(23, NW4R_LYT_TEXT_BOX_TYPE_INFO);
    for (;;) {
        if (CMPU(R(30), R(27)) != 0) {
            GM_LOOP();
            do {
                { uint32_t a_ = R(30); R(25) = a_ + 0xFFFFFFFCu; ctx->xer_ca = R(25) < a_; }
                CR0(ctx, R(25));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(25) + 0);
                    R(3) = R(25);
                    R(12) = gm_u32(R(12) + 12);
                    ctx->ctr = R(12);
                    ctx->lr = 0x802AD610u; ppc_call_indirect(ctx, base, ctx->ctr);
                    for (;;) {
                        if (CMPS(R(3), 0) != 0) {
                            GM_LOOP();
                            if (CMPU(R(3), R(23)) != 0) {
                                R(3) = gm_u32(R(3) + 0);
                            } else {
                                R(0) = 1;
                                break;
                            }
                        } else {
                            R(0) = 0;
                            break;
                        }
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = R(25);
                        break;
                    }
                }
                R(3) = 0;
            } while (0);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(3) + 248, R(31));
            }
            NV_R(29, gm_u32(R(25) + 20));
            NV_R(26, R(25) + 20);
            for (;;) {
                if (CMPU(R(29), R(26)) != 0) {
                    GM_LOOP();
                    do {
                        { uint32_t a_ = R(29); R(25) = a_ + 0xFFFFFFFCu; ctx->xer_ca = R(25) < a_; }
                        CR0(ctx, R(25));
                        if (!CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(25) + 0);
                            R(3) = R(25);
                            R(12) = gm_u32(R(12) + 12);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802AD680u; ppc_call_indirect(ctx, base, ctx->ctr);
                            for (;;) {
                                if (CMPS(R(3), 0) != 0) {
                                    GM_LOOP();
                                    if (CMPU(R(3), R(24)) != 0) {
                                        R(3) = gm_u32(R(3) + 0);
                                    } else {
                                        R(0) = 1;
                                        break;
                                    }
                                } else {
                                    R(0) = 0;
                                    break;
                                }
                            }
                            if (CMPS(R(0), 0) != 0) {
                                R(3) = R(25);
                                break;
                            }
                        }
                        R(3) = 0;
                    } while (0);
                    if (CMPS(R(3), 0) != 0) {
                        gm_set_u32(R(3) + 248, R(31));
                    }
                    { uint32_t ea_ = R(25) + 20; R(28) = ld32(base, ea_); R(25) = ea_; }
                    for (;;) {
                        if (CMPU(R(28), R(25)) != 0) {
                            GM_LOOP();
                            R(4) = R(31);
                            R(3) = R(28) - 4;
                            BL(0x802AD6DCu, hle_fn_802AC8B0);
                            NV_R(28, gm_u32(R(28) + 0));
                        } else {
                            break;
                        }
                    }
                    NV_R(29, gm_u32(R(29) + 0));
                } else {
                    break;
                }
            }
            NV_R(30, gm_u32(R(30) + 0));
        } else {
            R(11) = R(1) + 48;
            return;
        }
    }
}

/* 0x802ADB50: calls fn_802B3620, fn_802B3300, fn_802B36B0, fn_802B3330, fn_802B6950, fn_802B4AE0; a
 * 48-byte frame */
static void lyef_adb50(GM_CTX) {
    I2_FN(0x802ADB50u);
    NV_R(30, R(3));
    NV_R(28, R(4));
    R(5) = gm_u32(R(3) + 40);
    R(0) = gm_u32(R(5) + 60);
    R(3) = gm_u32(R(5) + 56);
    NV_R(31, rotl32(R(0), 4) & 0xFu);
    R(0) = rotl32(R(3), 4) & 0xFu;
    if (CMPU(R(31), R(0)) < 0) {
        R(0) = rotl32(R(3), 12) & 0xFu;
        if (CMPU(R(31), R(0)) < 0) {
            R(0) = R(31) + 1;
            R(3) = R(5);
            R(4) = R(0) & 0xFFu;
            BL(0x802ADBB0u, hle_fn_802B3620);
            R(3) = gm_u32(R(30) + 40);
            BL(0x802ADBB8u, hle_fn_802B3300);
            R(0) = (int32_t)R(31) * 28;
            R(6) = gm_u32(R(28) + 0);
            R(5) = gm_u32(R(28) + 4);
            R(4) = gm_u16(R(28) + 8);
            R(7) = R(3) + R(0);
            R(0) = gm_u16(R(28) + 10);
            gm_set_u32(R(7) + 0, R(6));
            LFS(1, R(28) + 12);
            gm_set_u32(R(7) + 4, R(5));
            LFS(0, R(28) + 16);
            gm_set_u16(R(7) + 8, R(4));
            R(4) = gm_u16(R(28) + 20);
            gm_set_u16(R(7) + 10, R(0));
            R(3) = gm_u16(R(28) + 22);
            STFS(R(7) + 12, 1);
            R(0) = gm_u32(R(28) + 24);
            STFS(R(7) + 16, 0);
            gm_set_u16(R(7) + 20, R(4));
            gm_set_u16(R(7) + 22, R(3));
            gm_set_u32(R(7) + 24, R(0));
            R(3) = gm_u32(R(30) + 40);
            R(0) = gm_u32(R(3) + 60);
            R(4) = rotl32(R(0), 4) & 0xFu;
            BL(0x802ADC18u, hle_fn_802B36B0);
            NV_R(28, 0);
            NV_R(29, 1);
            R(4) = 4;
            R(0) = 60;
            gm_set_u8(R(1) + 11, R(28));
            R(3) = gm_u32(R(30) + 40);
            gm_set_u8(R(1) + 8, R(29));
            gm_set_u8(R(1) + 9, R(4));
            gm_set_u8(R(1) + 10, R(0));
            R(0) = gm_u32(R(1) + 8);
            gm_set_u32(R(1) + 12, R(0));
            BL(0x802ADC48u, hle_fn_802B3330);
            R(0) = rotl32(R(31), 2) & 0x3FCu;
            R(4) = gm_u8(R(1) + 12);
            R(5) = R(3) + R(0);
            R(0) = gm_u8(R(1) + 13);
            gm_set_u8(R(5) + 0, R(4));
            R(3) = R(30) + 232;
            R(4) = gm_u8(R(1) + 14);
            gm_set_u8(R(5) + 1, R(0));
            R(0) = gm_u8(R(1) + 15);
            gm_set_u8(R(5) + 2, R(4));
            gm_set_u8(R(5) + 3, R(0));
            R(4) = gm_u32(R(30) + 40);
            R(0) = gm_u32(R(4) + 60);
            R(4) = rotl32(R(0), 4) & 0xFu;
            BL(0x802ADC84u, hle_fn_802B6950);
            LFS(1, F_0_F080);
            LFS(0, R(30) + 76);
            STFS(R(1) + 24, 1);
            cr_fcmp(ctx, 0, F(0), F(1));
            STFS(R(1) + 28, 1);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 80);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 2)) {
                    NV_R(28, R(29));
                }
            }
            if (CMPS(R(28), 0) != 0) {
                R(4) = gm_u32(R(30) + 40);
                R(0) = gm_u32(R(4) + 60);
                R(0) = rotl32(R(0), 4) & 0xFu;
                if (CMPU(R(0), 0x1u) == 0) {
                    R(3) = R(1) + 16;
                    R(5) = 0;
                    BL(0x802ADCD4u, hle_fn_802B4AE0);
                    LFS(0, R(1) + 16);
                    STFS(R(30) + 76, 0);
                    LFS(0, R(1) + 20);
                    STFS(R(30) + 80, 0);
                }
            }
        }
    }
}

/* 0x802ADD10: a leaf */
static void lyef_add10(GM_CTX) {
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    R(0) = gm_u32(R(4) + 216);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x802ADD30: a leaf */
static void lyef_add30(GM_CTX) {
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = gm_u8(R(5) + 0);
    R(3) = R(3) + R(4);
    gm_set_u8(R(3) + 216, R(0));
    R(0) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 217, R(0));
    R(0) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 218, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 219, R(0));
}

/* 0x802ADD60: a leaf */
static void lyef_add60(GM_CTX) {
    R(5) = R(4) & 0xFFFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(5);
    R(3) = R(3) + R(0);
    R(3) = gm_u8(R(3) + 216);
}

/* 0x802AE330: a leaf */
static void lyef_ae330(GM_CTX) {
    R(0) = rotl32(R(5), 1) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    R(0) = gm_u32(R(4) + 220);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x802AE390: a leaf */
static void lyef_ae390(GM_CTX) {
    R(5) = rotl32(R(4), 31) & 0x7FFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(5);
    R(3) = R(3) + R(0);
    R(3) = gm_u8(R(3) + 220);
}

/* 0x802AE3D0: calls nw4r::ut::TextWriterBase_w_::__ct, nw4r::lyt::TextBox::GetTextDrawRect,
 * nw4r::ut::TextWriterBase_w_::__dt; a 128-byte frame */
static void lyef_ae3d0(GM_CTX) {
    I2_FN(0x802AE3D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(1) + 8;
    BL(0x802AE3F4u, __ct__Q34nw4r2ut17TextWriterBase_w_Fv_80230780);
    R(3) = R(30);
    R(4) = R(31);
    R(5) = R(1) + 8;
    BL(0x802AE404u, hle_GetTextDrawRect__Q34nw4r3lyt7TextBoxCFPQ34nw4r2ut17TextWriterBase_w_);
    R(3) = R(1) + 8;
    R(4) = -1;
    BL(0x802AE410u, __dt__Q34nw4r2ut17TextWriterBase_w_Fv_802307E0);
}

/* ================================================================== nw4r::lyt::TextBox */

/* 0x802AF240 nw4r::lyt::TextBox::GetTextDrawRect: calls nw4r::ut::CharWriter::SetFontSize,
 * fn_802AF4F0, nw4r::ut::TextWriterBase_w_::__dt, fn_802AC340; a 160-byte frame */
static void lyef_nw4r_lyt_TextBox_GetTextDrawRect(GM_CTX) {
    I2_FN(0x802AF240u);
    LFS(0, F_0_F088);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 0);
    R(3) = R(31);
    STFS(R(5) + 44, 0);
    STFS(R(5) + 48, 0);
    R(0) = gm_u32(R(4) + 228);
    gm_set_u32(R(5) + 72, R(0));
    LFS(1, R(4) + 232);
    LFS(2, R(4) + 236);
    BL(0x802AF298u, hle_SetFontSize__Q34nw4r2ut10CharWriterFff);
    LFS(0, R(30) + 240);
    STFS(R(31) + 84, 0);
    LFS(0, R(30) + 244);
    STFS(R(31) + 80, 0);
    R(0) = gm_u32(R(30) + 248);
    if (CMPS(R(0), 0) != 0) {
        gm_set_u32(R(31) + 96, R(0));
    }
    LFS(1, R(30) + 76);
    R(3) = R(29);
    R(6) = gm_u16(R(30) + 254);
    R(4) = R(1) + 32;
    R(5) = gm_u32(R(30) + 216);
    R(0) = gm_u32(R(31) + 0);
    gm_set_u32(R(1) + 32, R(0));
    R(0) = gm_u32(R(31) + 4);
    gm_set_u32(R(1) + 36, R(0));
    R(0) = gm_u32(R(31) + 8);
    gm_set_u32(R(1) + 40, R(0));
    R(0) = gm_u32(R(31) + 12);
    gm_set_u32(R(1) + 44, R(0));
    R(0) = gm_u32(R(31) + 16);
    gm_set_u32(R(1) + 48, R(0));
    R(0) = gm_u32(R(31) + 20);
    gm_set_u32(R(1) + 52, R(0));
    R(0) = gm_u32(R(31) + 24);
    gm_set_u32(R(1) + 56, R(0));
    R(0) = gm_u32(R(31) + 28);
    gm_set_u32(R(1) + 60, R(0));
    R(0) = gm_u32(R(31) + 32);
    gm_set_u32(R(1) + 64, R(0));
    R(7) = gm_u32(R(31) + 36);
    R(0) = gm_u32(R(31) + 40);
    gm_set_u32(R(1) + 72, R(0));
    gm_set_u32(R(1) + 68, R(7));
    R(7) = gm_u32(R(31) + 44);
    R(0) = gm_u32(R(31) + 48);
    gm_set_u32(R(1) + 80, R(0));
    gm_set_u32(R(1) + 76, R(7));
    R(0) = gm_u32(R(31) + 52);
    gm_set_u32(R(1) + 84, R(0));
    R(7) = gm_u32(R(31) + 56);
    R(0) = gm_u32(R(31) + 60);
    gm_set_u32(R(1) + 92, R(0));
    gm_set_u32(R(1) + 88, R(7));
    R(0) = gm_u16(R(31) + 64);
    gm_set_u16(R(1) + 96, R(0));
    R(0) = gm_u8(R(31) + 66);
    gm_set_u8(R(1) + 98, R(0));
    R(0) = gm_u8(R(31) + 67);
    gm_set_u8(R(1) + 99, R(0));
    LFS(0, R(31) + 68);
    STFS(R(1) + 100, 0);
    R(0) = gm_u32(R(31) + 72);
    gm_set_u32(R(1) + 104, R(0));
    LFS(0, R(31) + 76);
    STFS(R(1) + 108, 0);
    LFS(0, R(31) + 80);
    STFS(R(1) + 112, 0);
    LFS(0, R(31) + 84);
    STFS(R(1) + 116, 0);
    R(0) = gm_u32(R(31) + 88);
    gm_set_u32(R(1) + 120, R(0));
    R(0) = gm_u32(R(31) + 92);
    gm_set_u32(R(1) + 124, R(0));
    R(0) = gm_u32(R(31) + 96);
    gm_set_u32(R(1) + 128, R(0));
    BL(0x802AF3A8u, hle_fn_802AF4F0);
    R(3) = R(1) + 32;
    R(4) = -1;
    BL(0x802AF3B4u, __dt__Q34nw4r2ut17TextWriterBase_w_Fv_802307E0);
    LFS(3, R(29) + 12);
    R(3) = R(30);
    LFS(2, R(29) + 4);
    LFS(1, R(29) + 8);
    LFS(0, R(29) + 0);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(1) + 28, 2);
    STFS(R(1) + 24, 0);
    BL(0x802AF3DCu, hle_fn_802AC340);
    R(5) = GM_HA(D_55555556);
    R(6) = gm_u8(R(30) + 256);
    R(0) = D_55555556;
    gm_set_u32(R(1) + 12, R(4));
    R(5) = ((int64_t)(int32_t)R(0) * (int32_t)R(6)) >> 32;
    gm_set_u32(R(1) + 8, R(3));
    gm_set_u32(R(1) + 16, R(3));
    R(0) = rotl32(R(5), 1) & 0x1u;
    gm_set_u32(R(1) + 20, R(4));
    R(0) = R(5) + R(0);
    R(0) = (int32_t)R(0) * 3;
    R(0) = R(6) - R(0);
    R(0) = R(0) & 0xFFu;
    if (CMPS(R(0), 1) == 0) {
        LFS(3, F_0_5_F098);
    } else {
        if (CMPS(R(0), 2) == 0) {
            LFS(3, F_1_F09C);
        } else {
            LFS(3, F_0_F088);
        }
    }
    R(3) = GM_HA(D_55555556);
    LFS(2, R(30) + 76);
    R(0) = D_55555556;
    LFS(1, R(1) + 24);
    R(3) = ((int64_t)(int32_t)R(0) * (int32_t)R(6)) >> 32;
    LFS(0, R(1) + 16);
    FS(1, F(2) - F(1));
    FS(1, F(1) * F(3));
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(0) = R(3) + R(0);
    FS(0, F(0) + F(1));
    R(0) = R(0) & 0xFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(1) + 16, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(5, F_0_5_F098);
    } else {
        if (CMPS(R(0), 2) == 0) {
            LFS(5, F_1_F09C);
        } else {
            LFS(5, F_0_F088);
        }
    }
    LFS(0, R(30) + 80);
    LFS(4, R(1) + 28);
    LFS(1, R(1) + 16);
    FS(3, F(0) - F(4));
    LFS(0, R(1) + 24);
    STFS(R(29) + 0, 1);
    FS(0, F(1) + F(0));
    LFS(2, R(1) + 20);
    FS(1, F(3) * F(5));
    STFS(R(29) + 8, 0);
    FS(1, F(2) - F(1));
    STFS(R(29) + 4, 1);
    FS(0, F(1) - F(4));
    STFS(R(1) + 20, 1);
    STFS(R(29) + 12, 0);
}

/* 0x802AFBD0: a leaf */
static void lyef_afbd0(GM_CTX) {
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    R(0) = gm_u32(R(4) + 232);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x802AFBF0: a leaf */
static void lyef_afbf0(GM_CTX) {
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = gm_u8(R(5) + 0);
    R(3) = R(3) + R(4);
    gm_set_u8(R(3) + 232, R(0));
    R(0) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 233, R(0));
    R(0) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 234, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 235, R(0));
}

/* 0x802AFC20: a leaf */
static void lyef_afc20(GM_CTX) {
    R(5) = R(4) & 0xFFFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(5);
    R(3) = R(3) + R(0);
    R(3) = gm_u8(R(3) + 232);
}

/* 0x802AFC40: a leaf */
static void lyef_afc40(GM_CTX) {
    R(6) = R(4) & 0xFFFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(6);
    R(3) = R(3) + R(0);
    gm_set_u8(R(3) + 232, R(5));
}

/* 0x802AFED0: calls fn_802AC020; virtual calls; a 32-byte frame */
static void lyef_afed0(GM_CTX) {
    I2_FN(0x802AFED0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(0) = gm_u8(R(28) + 260);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(0) = gm_u32(R(28) + 256);
            R(4) = R(29);
            R(3) = R(0) + R(31);
            R(3) = gm_u32(R(3) + 4);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x802AFF20u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(31, R(31) + 8);
            NV_R(30, R(30) + 1);
        } else {
            break;
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    BL(0x802AFF40u, hle_fn_802AC020);
}

/* 0x802B0DC0: calls fn_802B6AE0, fn_802B4AE0, fn_802B6B90, fn_802B71E0; virtual calls; a 368-byte
 * frame */
static void lyef_b0dc0(GM_CTX) {
    I2_FN(0x802B0DC0u);
    LFS(0, F_0_F0A0);
    R(0) = -1;
    R(8) = 0x43300000u;
    NV_R(28, R(7));
    NV_R(24, R(3));
    NV_R(25, R(4));
    gm_set_u32(R(1) + 312, R(8));
    NV_R(26, R(5));
    NV_R(27, R(6));
    R(4) = R(28);
    gm_set_u32(R(1) + 320, R(8));
    R(3) = 0;
    gm_set_u32(R(1) + 264, R(0));
    gm_set_u32(R(1) + 268, R(0));
    gm_set_u32(R(1) + 272, R(0));
    gm_set_u32(R(1) + 276, R(0));
    STFS(R(1) + 256, 0);
    STFS(R(1) + 260, 0);
    BL(0x802B0E20u, hle_fn_802B6AE0);
    R(4) = gm_u32(R(26) + 4);
    NV_R(30, R(3));
    R(0) = gm_u32(R(4) + 60);
    R(0) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(4);
        R(4) = R(30);
        R(12) = gm_u32(R(3) + 0);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802B0E50u; ppc_call_indirect(ctx, base, ctx->ctr);
        LFS(1, R(27) + 8);
        NV_R(29, R(3));
        LFS(0, R(27) + 0);
        R(3) = R(1) + 240;
        STFS(R(1) + 248, 0);
        R(5) = 0;
        NV_R(31, gm_u8(R(26) + 0));
        STFS(R(1) + 252, 1);
        R(4) = gm_u32(R(26) + 4);
        STFS(R(1) + 256, 0);
        STFS(R(1) + 260, 1);
        BL(0x802B0E80u, hle_fn_802B4AE0);
        R(0) = (int32_t)R(31) * 10;
        R(3) = GM_HA(D_8034F9B8);
        LFS(1, R(1) + 240);
        R(6) = R(1) + 64;
        R(3) = D_8034F9B8;
        LFS(0, R(1) + 244);
        R(4) = R(3) + R(0);
        STFS(R(1) + 64, 1);
        R(0) = gm_u8(R(4) + 9);
        R(9) = R(1) + 296;
        R(3) = gm_u8(R(4) + 8);
        NV_R(31, R(1) + 280);
        R(8) = gm_u8(R(4) + R(0));
        NV_R(23, R(4) + R(0));
        { uint32_t ea_ = R(4) + R(3); R(10) = ld8(base, ea_); R(4) = ea_; }
        R(12) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(1) + 324, R(8));
        R(11) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(0) = gm_u8(R(4) + 2);
        R(7) = R(1) + 288;
        { uint32_t ea_ = (R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
        R(5) = R(1) + 304;
        R(3) = R(0) - R(10);
        R(0) = gm_u8(R(23) + 4);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 324, R(3));
        R(0) = R(0) - R(8);
        { uint32_t ea_ = D_I2F_SIGNED_F0B0; ctx->f[5].u = ld64(base, ea_); }
        STFS(R(1) + 68, 0);
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(3) = R(29);
        { uint32_t ea_ = D_I2F_UNSIGNED_F0A8; ctx->f[8].u = ld64(base, ea_); }
        R(4) = 1;
        gm_set_u32(R(1) + 324, R(0));
        FS(2, F(0) - F(5));
        FS(6, F(1) - F(8));
        LFS(1, R(6) + R(11));
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        FS(4, F(2) * F(1));
        LFS(3, R(1) + 256);
        FS(2, F(0) - F(5));
        LFS(1, R(6) + R(12));
        FS(4, F(3) / F(4));
        LFS(0, R(1) + 260);
        gm_set_u32(R(1) + 316, R(10));
        { uint32_t ea_ = (R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 316, R(10));
        { uint32_t ea_ = (R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        gm_set_u32(R(1) + 316, R(8));
        FS(7, F(7) - F(8));
        FS(2, F(5) - F(8));
        { uint32_t ea_ = (R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
        FS(0, F(0) / F(1));
        STFS(R(9) + R(11), 7);
        STFS(R(31) + R(11), 7);
        STFS(R(7) + R(12), 6);
        STFS(R(31) + R(12), 6);
        FS(2, F(2) + F(4));
        FS(1, F(3) - F(8));
        STFS(R(7) + R(11), 2);
        STFS(R(5) + R(11), 2);
        FS(0, F(1) + F(0));
        STFS(R(9) + R(12), 0);
        STFS(R(5) + R(12), 0);
        BL(0x802B0F8Cu, hle_fn_802B6B90);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(3) = R(25);
        R(6) = R(31);
        R(4) = R(1) + 256;
        R(5) = 1;
        R(7) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(7) = R(1) + 264;
        }
        R(8) = R(28);
        BL(0x802B0FB4u, hle_fn_802B71E0);
    }
    R(3) = gm_u32(R(26) + 52);
    R(0) = gm_u32(R(3) + 60);
    R(0) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802B0FDCu; ppc_call_indirect(ctx, base, ctx->ctr);
        LFS(1, R(24) + 76);
        NV_R(29, R(3));
        LFS(0, R(27) + 0);
        R(3) = R(1) + 224;
        LFS(2, R(27) + 8);
        R(5) = 0;
        FS(1, F(1) - F(0));
        LFS(0, R(27) + 4);
        STFS(R(1) + 236, 2);
        NV_R(31, gm_u8(R(26) + 48));
        FS(0, F(1) - F(0));
        STFS(R(1) + 260, 2);
        R(4) = gm_u32(R(26) + 52);
        STFS(R(1) + 232, 0);
        STFS(R(1) + 256, 0);
        BL(0x802B101Cu, hle_fn_802B4AE0);
        R(0) = (int32_t)R(31) * 10;
        R(3) = GM_HA(D_8034F9B8);
        LFS(1, R(1) + 224);
        R(6) = R(1) + 56;
        R(3) = D_8034F9B8;
        LFS(0, R(1) + 228);
        R(4) = R(3) + R(0);
        STFS(R(1) + 56, 1);
        R(0) = gm_u8(R(4) + 9);
        R(10) = R(1) + 296;
        R(3) = gm_u8(R(4) + 8);
        R(9) = R(1) + 280;
        R(8) = gm_u8(R(4) + R(0));
        NV_R(31, R(4) + R(0));
        { uint32_t ea_ = R(4) + R(3); R(11) = ld8(base, ea_); R(4) = ea_; }
        NV_R(23, rotl32(R(0), 2) & 0xFFFFFFFCu);
        gm_set_u32(R(1) + 324, R(8));
        R(12) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(0) = gm_u8(R(4) + 2);
        R(7) = R(1) + 288;
        { uint32_t ea_ = (R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
        R(5) = R(1) + 304;
        R(3) = R(0) - R(11);
        R(0) = gm_u8(R(31) + 4);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 324, R(3));
        R(0) = R(0) - R(8);
        { uint32_t ea_ = D_I2F_SIGNED_F0B0; ctx->f[5].u = ld64(base, ea_); }
        STFS(R(1) + 60, 0);
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(3) = R(29);
        { uint32_t ea_ = D_I2F_UNSIGNED_F0A8; ctx->f[8].u = ld64(base, ea_); }
        R(4) = 1;
        gm_set_u32(R(1) + 324, R(0));
        FS(2, F(0) - F(5));
        FS(6, F(1) - F(8));
        LFS(1, R(6) + R(12));
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        FS(4, F(2) * F(1));
        LFS(3, R(1) + 256);
        FS(2, F(0) - F(5));
        LFS(1, R(6) + R(23));
        FS(4, F(3) / F(4));
        LFS(0, R(1) + 260);
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        gm_set_u32(R(1) + 316, R(8));
        FS(7, F(7) - F(8));
        FS(2, F(5) - F(8));
        { uint32_t ea_ = (R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
        FS(0, F(0) / F(1));
        STFS(R(10) + R(12), 7);
        STFS(R(9) + R(12), 7);
        STFS(R(7) + R(23), 6);
        STFS(R(9) + R(23), 6);
        FS(2, F(2) + F(4));
        FS(1, F(3) - F(8));
        STFS(R(7) + R(12), 2);
        STFS(R(5) + R(12), 2);
        FS(0, F(1) + F(0));
        STFS(R(10) + R(23), 0);
        STFS(R(5) + R(23), 0);
        BL(0x802B1128u, hle_fn_802B6B90);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(7) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(7) = R(1) + 264;
        }
        LFS(1, R(25) + 0);
        R(8) = R(28);
        LFS(0, R(27) + 0);
        R(3) = R(1) + 216;
        LFS(2, R(25) + 4);
        R(4) = R(1) + 256;
        FS(0, F(1) + F(0));
        STFS(R(1) + 220, 2);
        R(6) = R(1) + 280;
        R(5) = 1;
        STFS(R(1) + 216, 0);
        BL(0x802B1168u, hle_fn_802B71E0);
    }
    R(3) = gm_u32(R(26) + 12);
    R(0) = gm_u32(R(3) + 60);
    R(0) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802B1190u; ppc_call_indirect(ctx, base, ctx->ctr);
        LFS(1, R(27) + 8);
        NV_R(29, R(3));
        LFS(0, R(27) + 4);
        R(3) = R(1) + 200;
        STFS(R(1) + 208, 0);
        R(5) = 0;
        NV_R(31, gm_u8(R(26) + 8));
        STFS(R(1) + 212, 1);
        R(4) = gm_u32(R(26) + 12);
        STFS(R(1) + 256, 0);
        STFS(R(1) + 260, 1);
        BL(0x802B11C0u, hle_fn_802B4AE0);
        R(0) = (int32_t)R(31) * 10;
        R(3) = GM_HA(D_8034F9B8);
        LFS(1, R(1) + 200);
        R(6) = R(1) + 48;
        R(3) = D_8034F9B8;
        LFS(0, R(1) + 204);
        R(7) = R(3) + R(0);
        STFS(R(1) + 48, 1);
        R(0) = gm_u8(R(7) + 9);
        R(10) = R(1) + 304;
        R(5) = gm_u8(R(7) + 8);
        R(9) = R(1) + 288;
        R(4) = R(7) + R(0);
        NV_R(23, rotl32(R(0), 2) & 0xFFFFFFFCu);
        R(8) = gm_u8(R(4) + 2);
        R(3) = R(7) + R(5);
        gm_set_u32(R(1) + 324, R(8));
        R(12) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(0) = gm_u8(R(7) + R(5));
        R(7) = R(1) + 280;
        R(11) = gm_u8(R(3) + 2);
        R(5) = R(1) + 296;
        { uint32_t ea_ = (R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(0) - R(11);
        R(0) = gm_u8(R(4) + 6);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 324, R(3));
        R(0) = R(0) - R(8);
        { uint32_t ea_ = D_I2F_SIGNED_F0B0; ctx->f[5].u = ld64(base, ea_); }
        STFS(R(1) + 52, 0);
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(3) = R(29);
        { uint32_t ea_ = D_I2F_UNSIGNED_F0A8; ctx->f[8].u = ld64(base, ea_); }
        R(4) = 1;
        gm_set_u32(R(1) + 324, R(0));
        FS(2, F(0) - F(5));
        FS(6, F(1) - F(8));
        LFS(1, R(6) + R(12));
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        FS(4, F(2) * F(1));
        LFS(3, R(1) + 256);
        FS(2, F(0) - F(5));
        LFS(1, R(6) + R(23));
        FS(4, F(3) / F(4));
        LFS(0, R(1) + 260);
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        gm_set_u32(R(1) + 316, R(8));
        FS(7, F(7) - F(8));
        FS(2, F(5) - F(8));
        { uint32_t ea_ = (R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
        FS(0, F(0) / F(1));
        STFS(R(10) + R(12), 7);
        STFS(R(9) + R(12), 7);
        STFS(R(7) + R(23), 6);
        STFS(R(9) + R(23), 6);
        FS(2, F(2) + F(4));
        FS(1, F(3) - F(8));
        STFS(R(7) + R(12), 2);
        STFS(R(5) + R(12), 2);
        FS(0, F(1) + F(0));
        STFS(R(10) + R(23), 0);
        STFS(R(5) + R(23), 0);
        BL(0x802B12D0u, hle_fn_802B6B90);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(7) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(7) = R(1) + 264;
        }
        LFS(1, R(25) + 0);
        R(8) = R(28);
        LFS(0, R(24) + 76);
        R(3) = R(1) + 192;
        LFS(2, R(25) + 4);
        R(4) = R(1) + 256;
        FS(1, F(1) + F(0));
        LFS(0, R(27) + 4);
        STFS(R(1) + 196, 2);
        R(6) = R(1) + 280;
        R(5) = 1;
        FS(0, F(1) - F(0));
        STFS(R(1) + 192, 0);
        BL(0x802B1318u, hle_fn_802B71E0);
    }
    R(3) = gm_u32(R(26) + 44);
    R(0) = gm_u32(R(3) + 60);
    R(0) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802B1340u; ppc_call_indirect(ctx, base, ctx->ctr);
        LFS(1, R(24) + 80);
        NV_R(29, R(3));
        LFS(0, R(27) + 8);
        R(3) = R(1) + 176;
        LFS(2, R(27) + 4);
        R(5) = 0;
        FS(1, F(1) - F(0));
        LFS(0, R(27) + 12);
        STFS(R(1) + 184, 2);
        NV_R(31, gm_u8(R(26) + 40));
        FS(0, F(1) - F(0));
        STFS(R(1) + 256, 2);
        R(4) = gm_u32(R(26) + 44);
        STFS(R(1) + 188, 0);
        STFS(R(1) + 260, 0);
        BL(0x802B1380u, hle_fn_802B4AE0);
        R(0) = (int32_t)R(31) * 10;
        R(3) = GM_HA(D_8034F9B8);
        LFS(1, R(1) + 176);
        R(6) = R(1) + 40;
        R(3) = D_8034F9B8;
        LFS(0, R(1) + 180);
        R(7) = R(3) + R(0);
        STFS(R(1) + 40, 1);
        R(0) = gm_u8(R(7) + 9);
        R(10) = R(1) + 304;
        R(5) = gm_u8(R(7) + 8);
        R(9) = R(1) + 288;
        R(4) = R(7) + R(0);
        NV_R(23, rotl32(R(0), 2) & 0xFFFFFFFCu);
        R(8) = gm_u8(R(4) + 2);
        R(3) = R(7) + R(5);
        gm_set_u32(R(1) + 324, R(8));
        R(12) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(0) = gm_u8(R(7) + R(5));
        R(7) = R(1) + 280;
        R(11) = gm_u8(R(3) + 2);
        R(5) = R(1) + 296;
        { uint32_t ea_ = (R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(0) - R(11);
        R(0) = gm_u8(R(4) + 6);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 324, R(3));
        R(0) = R(0) - R(8);
        { uint32_t ea_ = D_I2F_SIGNED_F0B0; ctx->f[5].u = ld64(base, ea_); }
        STFS(R(1) + 44, 0);
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(3) = R(29);
        { uint32_t ea_ = D_I2F_UNSIGNED_F0A8; ctx->f[8].u = ld64(base, ea_); }
        R(4) = 1;
        gm_set_u32(R(1) + 324, R(0));
        FS(2, F(0) - F(5));
        FS(6, F(1) - F(8));
        LFS(1, R(6) + R(12));
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        FS(4, F(2) * F(1));
        LFS(3, R(1) + 256);
        FS(2, F(0) - F(5));
        LFS(1, R(6) + R(23));
        FS(4, F(3) / F(4));
        LFS(0, R(1) + 260);
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        gm_set_u32(R(1) + 316, R(8));
        FS(7, F(7) - F(8));
        FS(2, F(5) - F(8));
        { uint32_t ea_ = (R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
        FS(0, F(0) / F(1));
        STFS(R(10) + R(12), 7);
        STFS(R(9) + R(12), 7);
        STFS(R(7) + R(23), 6);
        STFS(R(9) + R(23), 6);
        FS(2, F(2) + F(4));
        FS(1, F(3) - F(8));
        STFS(R(7) + R(12), 2);
        STFS(R(5) + R(12), 2);
        FS(0, F(1) + F(0));
        STFS(R(10) + R(23), 0);
        STFS(R(5) + R(23), 0);
        BL(0x802B1490u, hle_fn_802B6B90);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(7) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(7) = R(1) + 264;
        }
        LFS(1, R(25) + 0);
        R(8) = R(28);
        LFS(0, R(24) + 76);
        R(3) = R(1) + 168;
        LFS(3, R(25) + 4);
        R(4) = R(1) + 256;
        FS(1, F(1) + F(0));
        LFS(2, R(27) + 8);
        LFS(0, R(27) + 4);
        R(6) = R(1) + 280;
        FS(2, F(3) - F(2));
        R(5) = 1;
        FS(0, F(1) - F(0));
        STFS(R(1) + 172, 2);
        STFS(R(1) + 168, 0);
        BL(0x802B14E0u, hle_fn_802B71E0);
    }
    R(3) = gm_u32(R(26) + 28);
    R(0) = gm_u32(R(3) + 60);
    R(0) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802B1508u; ppc_call_indirect(ctx, base, ctx->ctr);
        LFS(1, R(27) + 12);
        NV_R(29, R(3));
        LFS(0, R(27) + 4);
        R(3) = R(1) + 152;
        STFS(R(1) + 160, 0);
        R(5) = 0;
        NV_R(31, gm_u8(R(26) + 24));
        STFS(R(1) + 164, 1);
        R(4) = gm_u32(R(26) + 28);
        STFS(R(1) + 256, 0);
        STFS(R(1) + 260, 1);
        BL(0x802B1538u, hle_fn_802B4AE0);
        R(0) = (int32_t)R(31) * 10;
        R(3) = GM_HA(D_8034F9B8);
        LFS(1, R(1) + 152);
        R(6) = R(1) + 32;
        R(3) = D_8034F9B8;
        LFS(0, R(1) + 156);
        R(3) = R(3) + R(0);
        STFS(R(1) + 32, 1);
        R(0) = gm_u8(R(3) + 9);
        R(10) = R(1) + 288;
        R(5) = gm_u8(R(3) + 8);
        R(9) = R(1) + 304;
        R(4) = R(3) + R(0);
        NV_R(23, rotl32(R(0), 2) & 0xFFFFFFFCu);
        R(3) = R(3) + R(5);
        R(8) = gm_u8(R(4) + 6);
        gm_set_u32(R(1) + 324, R(8));
        R(12) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(11) = gm_u8(R(3) + 6);
        R(7) = R(1) + 296;
        R(0) = gm_u8(R(3) + 4);
        R(5) = R(1) + 280;
        { uint32_t ea_ = (R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(0) - R(11);
        R(0) = gm_u8(R(4) + 2);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 324, R(3));
        R(0) = R(0) - R(8);
        { uint32_t ea_ = D_I2F_SIGNED_F0B0; ctx->f[5].u = ld64(base, ea_); }
        STFS(R(1) + 36, 0);
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(3) = R(29);
        { uint32_t ea_ = D_I2F_UNSIGNED_F0A8; ctx->f[8].u = ld64(base, ea_); }
        R(4) = 1;
        gm_set_u32(R(1) + 324, R(0));
        FS(2, F(0) - F(5));
        FS(6, F(1) - F(8));
        LFS(1, R(6) + R(12));
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        FS(4, F(2) * F(1));
        LFS(3, R(1) + 256);
        FS(2, F(0) - F(5));
        LFS(1, R(6) + R(23));
        FS(4, F(3) / F(4));
        LFS(0, R(1) + 260);
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        gm_set_u32(R(1) + 316, R(8));
        FS(7, F(7) - F(8));
        FS(2, F(5) - F(8));
        { uint32_t ea_ = (R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
        FS(0, F(0) / F(1));
        STFS(R(10) + R(12), 7);
        STFS(R(9) + R(12), 7);
        STFS(R(7) + R(23), 6);
        STFS(R(9) + R(23), 6);
        FS(2, F(2) + F(4));
        FS(1, F(3) - F(8));
        STFS(R(7) + R(12), 2);
        STFS(R(5) + R(12), 2);
        FS(0, F(1) + F(0));
        STFS(R(10) + R(23), 0);
        STFS(R(5) + R(23), 0);
        BL(0x802B1648u, hle_fn_802B6B90);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(7) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(7) = R(1) + 264;
        }
        LFS(3, R(25) + 4);
        R(8) = R(28);
        LFS(2, R(24) + 80);
        R(3) = R(1) + 144;
        LFS(1, R(25) + 0);
        R(4) = R(1) + 256;
        LFS(0, R(24) + 76);
        FS(3, F(3) - F(2));
        LFS(2, R(27) + 12);
        R(6) = R(1) + 280;
        FS(1, F(1) + F(0));
        LFS(0, R(27) + 4);
        FS(2, F(2) + F(3));
        R(5) = 1;
        FS(0, F(1) - F(0));
        STFS(R(1) + 148, 2);
        STFS(R(1) + 144, 0);
        BL(0x802B16A0u, hle_fn_802B71E0);
    }
    R(3) = gm_u32(R(26) + 60);
    R(0) = gm_u32(R(3) + 60);
    R(0) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802B16C8u; ppc_call_indirect(ctx, base, ctx->ctr);
        LFS(1, R(24) + 76);
        NV_R(29, R(3));
        LFS(0, R(27) + 0);
        R(3) = R(1) + 128;
        LFS(2, R(27) + 12);
        R(5) = 0;
        FS(1, F(1) - F(0));
        LFS(0, R(27) + 4);
        STFS(R(1) + 140, 2);
        NV_R(31, gm_u8(R(26) + 56));
        FS(0, F(1) - F(0));
        STFS(R(1) + 260, 2);
        R(4) = gm_u32(R(26) + 60);
        STFS(R(1) + 136, 0);
        STFS(R(1) + 256, 0);
        BL(0x802B1708u, hle_fn_802B4AE0);
        R(0) = (int32_t)R(31) * 10;
        R(3) = GM_HA(D_8034F9B8);
        LFS(1, R(1) + 128);
        R(6) = R(1) + 24;
        R(3) = D_8034F9B8;
        LFS(0, R(1) + 132);
        R(3) = R(3) + R(0);
        STFS(R(1) + 24, 1);
        R(0) = gm_u8(R(3) + 9);
        R(10) = R(1) + 288;
        R(5) = gm_u8(R(3) + 8);
        R(9) = R(1) + 304;
        R(4) = R(3) + R(0);
        NV_R(23, rotl32(R(0), 2) & 0xFFFFFFFCu);
        R(3) = R(3) + R(5);
        R(8) = gm_u8(R(4) + 6);
        gm_set_u32(R(1) + 324, R(8));
        R(12) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(11) = gm_u8(R(3) + 6);
        R(7) = R(1) + 296;
        R(0) = gm_u8(R(3) + 4);
        R(5) = R(1) + 280;
        { uint32_t ea_ = (R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(0) - R(11);
        R(0) = gm_u8(R(4) + 2);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 324, R(3));
        R(0) = R(0) - R(8);
        { uint32_t ea_ = D_I2F_SIGNED_F0B0; ctx->f[5].u = ld64(base, ea_); }
        STFS(R(1) + 28, 0);
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(3) = R(29);
        { uint32_t ea_ = D_I2F_UNSIGNED_F0A8; ctx->f[8].u = ld64(base, ea_); }
        R(4) = 1;
        gm_set_u32(R(1) + 324, R(0));
        FS(2, F(0) - F(5));
        FS(6, F(1) - F(8));
        LFS(1, R(6) + R(12));
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        FS(4, F(2) * F(1));
        LFS(3, R(1) + 256);
        FS(2, F(0) - F(5));
        LFS(1, R(6) + R(23));
        FS(4, F(3) / F(4));
        LFS(0, R(1) + 260);
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 316, R(11));
        { uint32_t ea_ = (R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        gm_set_u32(R(1) + 316, R(8));
        FS(7, F(7) - F(8));
        FS(2, F(5) - F(8));
        { uint32_t ea_ = (R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
        FS(0, F(0) / F(1));
        STFS(R(10) + R(12), 7);
        STFS(R(9) + R(12), 7);
        STFS(R(7) + R(23), 6);
        STFS(R(9) + R(23), 6);
        FS(2, F(2) + F(4));
        FS(1, F(3) - F(8));
        STFS(R(7) + R(12), 2);
        STFS(R(5) + R(12), 2);
        FS(0, F(1) + F(0));
        STFS(R(10) + R(23), 0);
        STFS(R(5) + R(23), 0);
        BL(0x802B1818u, hle_fn_802B6B90);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(7) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(7) = R(1) + 264;
        }
        LFS(1, R(25) + 4);
        R(8) = R(28);
        LFS(0, R(24) + 80);
        R(3) = R(1) + 120;
        LFS(2, R(27) + 12);
        R(4) = R(1) + 256;
        FS(3, F(1) - F(0));
        LFS(1, R(25) + 0);
        LFS(0, R(27) + 0);
        R(6) = R(1) + 280;
        R(5) = 1;
        FS(2, F(2) + F(3));
        FS(0, F(1) + F(0));
        STFS(R(1) + 124, 2);
        STFS(R(1) + 120, 0);
        BL(0x802B1868u, hle_fn_802B71E0);
    }
    R(3) = gm_u32(R(26) + 20);
    R(0) = gm_u32(R(3) + 60);
    R(0) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802B1890u; ppc_call_indirect(ctx, base, ctx->ctr);
        LFS(1, R(27) + 12);
        NV_R(29, R(3));
        LFS(0, R(27) + 0);
        R(3) = R(1) + 104;
        STFS(R(1) + 112, 0);
        R(5) = 0;
        NV_R(31, gm_u8(R(26) + 16));
        STFS(R(1) + 116, 1);
        R(4) = gm_u32(R(26) + 20);
        STFS(R(1) + 256, 0);
        STFS(R(1) + 260, 1);
        BL(0x802B18C0u, hle_fn_802B4AE0);
        R(0) = (int32_t)R(31) * 10;
        R(3) = GM_HA(D_8034F9B8);
        LFS(3, R(1) + 108);
        R(6) = R(1) + 16;
        R(3) = D_8034F9B8;
        LFS(2, R(1) + 104);
        R(7) = R(3) + R(0);
        STFS(R(1) + 20, 3);
        R(4) = gm_u8(R(7) + 9);
        R(10) = R(1) + 280;
        R(5) = gm_u8(R(7) + 8);
        R(9) = R(1) + 296;
        R(3) = R(7) + R(4);
        { uint32_t ea_ = D_I2F_UNSIGNED_F0A8; ctx->f[8].u = ld64(base, ea_); }
        R(8) = gm_u8(R(3) + 4);
        R(3) = R(7) + R(5);
        R(11) = gm_u8(R(3) + 4);
        R(12) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(1) + 324, R(8));
        NV_R(23, rotl32(R(4), 2) & 0xFFFFFFFCu);
        R(3) = gm_u8(R(3) + 6);
        R(5) = R(1) + 288;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(0) = gm_u8(R(7) + R(4));
        R(3) = R(3) - R(11);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 324, R(3));
        FS(6, F(0) - F(8));
        R(0) = R(0) - R(8);
        gm_set_u32(R(1) + 316, R(11));
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(7) = R(1) + 304;
        { uint32_t ea_ = (R(1) + 312); ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(29);
        { uint32_t ea_ = D_I2F_SIGNED_F0B0; ctx->f[5].u = ld64(base, ea_); }
        R(4) = 1;
        STFS(R(1) + 16, 2);
        FS(7, F(1) - F(8));
        FS(2, F(0) - F(5));
        LFS(3, R(1) + 256);
        gm_set_u32(R(1) + 324, R(0));
        LFS(1, R(6) + R(12));
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        FS(4, F(2) * F(1));
        LFS(1, R(6) + R(23));
        FS(2, F(0) - F(5));
        LFS(0, R(1) + 260);
        gm_set_u32(R(1) + 316, R(11));
        FS(4, F(3) / F(4));
        { uint32_t ea_ = (R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
        STFS(R(10) + R(12), 7);
        gm_set_u32(R(1) + 316, R(8));
        STFS(R(9) + R(12), 7);
        { uint32_t ea_ = (R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        STFS(R(7) + R(23), 6);
        FS(5, F(5) - F(8));
        STFS(R(9) + R(23), 6);
        FS(2, F(3) - F(8));
        FS(0, F(0) / F(1));
        FS(1, F(5) + F(4));
        FS(0, F(2) + F(0));
        STFS(R(7) + R(12), 1);
        STFS(R(5) + R(12), 1);
        STFS(R(10) + R(23), 0);
        STFS(R(5) + R(23), 0);
        BL(0x802B19D0u, hle_fn_802B6B90);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(7) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(7) = R(1) + 264;
        }
        LFS(1, R(25) + 4);
        R(8) = R(28);
        LFS(0, R(24) + 80);
        R(3) = R(1) + 96;
        LFS(2, R(25) + 0);
        R(4) = R(1) + 256;
        FS(1, F(1) - F(0));
        LFS(0, R(27) + 12);
        STFS(R(1) + 96, 2);
        R(6) = R(1) + 280;
        R(5) = 1;
        FS(0, F(0) + F(1));
        STFS(R(1) + 100, 0);
        BL(0x802B1A18u, hle_fn_802B71E0);
    }
    R(3) = gm_u32(R(26) + 36);
    R(0) = gm_u32(R(3) + 60);
    R(0) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802B1A40u; ppc_call_indirect(ctx, base, ctx->ctr);
        LFS(1, R(24) + 80);
        NV_R(29, R(3));
        LFS(0, R(27) + 8);
        R(3) = R(1) + 80;
        LFS(2, R(27) + 0);
        R(5) = 0;
        FS(1, F(1) - F(0));
        LFS(0, R(27) + 12);
        STFS(R(1) + 88, 2);
        NV_R(24, gm_u8(R(26) + 32));
        FS(0, F(1) - F(0));
        STFS(R(1) + 256, 2);
        R(4) = gm_u32(R(26) + 36);
        STFS(R(1) + 92, 0);
        STFS(R(1) + 260, 0);
        BL(0x802B1A80u, hle_fn_802B4AE0);
        R(0) = (int32_t)R(24) * 10;
        R(3) = GM_HA(D_8034F9B8);
        LFS(3, R(1) + 84);
        R(6) = R(1) + 8;
        R(3) = D_8034F9B8;
        LFS(2, R(1) + 80);
        R(7) = R(3) + R(0);
        STFS(R(1) + 12, 3);
        R(4) = gm_u8(R(7) + 9);
        R(10) = R(1) + 280;
        R(5) = gm_u8(R(7) + 8);
        R(9) = R(1) + 296;
        R(3) = R(7) + R(4);
        { uint32_t ea_ = D_I2F_UNSIGNED_F0A8; ctx->f[8].u = ld64(base, ea_); }
        R(8) = gm_u8(R(3) + 4);
        R(3) = R(7) + R(5);
        R(11) = gm_u8(R(3) + 4);
        R(12) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(1) + 324, R(8));
        NV_R(23, rotl32(R(4), 2) & 0xFFFFFFFCu);
        R(3) = gm_u8(R(3) + 6);
        R(5) = R(1) + 288;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(0) = gm_u8(R(7) + R(4));
        R(3) = R(3) - R(11);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 324, R(3));
        FS(6, F(0) - F(8));
        R(0) = R(0) - R(8);
        gm_set_u32(R(1) + 316, R(11));
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        R(7) = R(1) + 304;
        { uint32_t ea_ = (R(1) + 312); ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(29);
        { uint32_t ea_ = D_I2F_SIGNED_F0B0; ctx->f[5].u = ld64(base, ea_); }
        R(4) = 1;
        STFS(R(1) + 8, 2);
        FS(7, F(1) - F(8));
        FS(2, F(0) - F(5));
        LFS(3, R(1) + 256);
        gm_set_u32(R(1) + 324, R(0));
        LFS(1, R(6) + R(12));
        { uint32_t ea_ = (R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
        FS(4, F(2) * F(1));
        LFS(1, R(6) + R(23));
        FS(2, F(0) - F(5));
        LFS(0, R(1) + 260);
        gm_set_u32(R(1) + 316, R(11));
        FS(4, F(3) / F(4));
        { uint32_t ea_ = (R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
        STFS(R(10) + R(12), 7);
        gm_set_u32(R(1) + 316, R(8));
        STFS(R(9) + R(12), 7);
        { uint32_t ea_ = (R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        STFS(R(7) + R(23), 6);
        FS(5, F(5) - F(8));
        STFS(R(9) + R(23), 6);
        FS(2, F(3) - F(8));
        FS(0, F(0) / F(1));
        FS(1, F(5) + F(4));
        FS(0, F(2) + F(0));
        STFS(R(7) + R(12), 1);
        STFS(R(5) + R(12), 1);
        STFS(R(10) + R(23), 0);
        STFS(R(5) + R(23), 0);
        BL(0x802B1B90u, hle_fn_802B6B90);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(7) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(7) = R(1) + 264;
        }
        LFS(1, R(25) + 4);
        R(8) = R(28);
        LFS(0, R(27) + 8);
        R(3) = R(1) + 72;
        LFS(2, R(25) + 0);
        R(4) = R(1) + 256;
        FS(0, F(1) - F(0));
        STFS(R(1) + 72, 2);
        R(6) = R(1) + 280;
        R(5) = 1;
        STFS(R(1) + 76, 0);
        BL(0x802B1BD0u, hle_fn_802B71E0);
    }
    R(11) = R(1) + 368;
}

/* 0x802B1C90: calls fn_802AB550; a 16-byte frame */
static void lyef_b1c90(GM_CTX) {
    I2_FN(0x802B1C90u);
    NV_R(31, R(3));
    BL(0x802B1CA8u, hle_fn_802AB550);
    R(4) = GM_HA(VT_8034FA80);
    R(3) = R(31);
    R(4) = VT_8034FA80;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x802B1CD0: calls fn_802AB680, __dl__FPv; a 16-byte frame */
static void lyef_b1cd0(GM_CTX) {
    I2_FN(0x802B1CD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x802B1CFCu, hle_fn_802AB680);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802B1D0Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x802B1D30: a leaf */
static void lyef_b1d30(GM_CTX) {

}

/* 0x802B1D40: a leaf */
static void lyef_b1d40(GM_CTX) {
    R(3) = D_8042ADE8;
}

/* 0x802B1E70: calls fn_801C7E00; a 32-byte frame */
static void lyef_b1e70(GM_CTX) {
    I2_FN(0x802B1E70u);
    int brk_802b203c = 0;
    do {
        LFS(2, R(4) + 0);
        R(5) = 0;
        LFS(3, R(4) + 4);
        ctx->f[8].u = ctx->f[2].u & ~0x8000000000000000ull;
        LFS(0, F_1_F0C4);
        LFS(4, R(4) + 8);
        ctx->f[9].u = ctx->f[3].u & ~0x8000000000000000ull;
        LFS(5, R(4) + 12);
        LFS(6, R(4) + 16);
        LFS(7, R(4) + 20);
        cr_fcmp(ctx, 0, F(8), F(0));
        ctx->f[10].u = ctx->f[4].u & ~0x8000000000000000ull;
        ctx->f[11].u = ctx->f[5].u & ~0x8000000000000000ull;
        ctx->f[12].u = ctx->f[6].u & ~0x8000000000000000ull;
        ctx->f[13].u = ctx->f[7].u & ~0x8000000000000000ull;
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            cr_fcmp(ctx, 0, F(9), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(10), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    cr_fcmp(ctx, 0, F(11), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        cr_fcmp(ctx, 0, F(12), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (!CR_BIT(ctx, 2)) {
                            cr_fcmp(ctx, 0, F(13), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (!CR_BIT(ctx, 2)) {
                                LFS(1, F_0_5_F0B8);
                                cr_fcmp(ctx, 0, F(8), F(1));
                                if (!CR_BIT(ctx, 0)) {
                                    break;
                                } else {
                                    cr_fcmp(ctx, 0, F(9), F(1));
                                    if (!CR_BIT(ctx, 0)) {
                                        break;
                                    } else {
                                        cr_fcmp(ctx, 0, F(10), F(1));
                                        if (!CR_BIT(ctx, 0)) {
                                            break;
                                        } else {
                                            cr_fcmp(ctx, 0, F(11), F(1));
                                            if (!CR_BIT(ctx, 0)) {
                                                break;
                                            } else {
                                                cr_fcmp(ctx, 0, F(12), F(1));
                                                if (!CR_BIT(ctx, 0)) {
                                                    break;
                                                } else {
                                                    cr_fcmp(ctx, 0, F(13), F(1));
                                                    if (!CR_BIT(ctx, 0)) {
                                                        break;
                                                    } else {
                                                        LFS(0, F_2_F0C8);
                                                        for (;;) {
                                                            FS(8, F(8) * F(0));
                                                            R(5) = R(5) - 1;
                                                            FS(2, F(2) * F(0));
                                                            FS(3, F(3) * F(0));
                                                            cr_fcmp(ctx, 0, F(8), F(1));
                                                            FS(4, F(4) * F(0));
                                                            FS(5, F(5) * F(0));
                                                            FS(6, F(6) * F(0));
                                                            FS(7, F(7) * F(0));
                                                            FS(9, F(9) * F(0));
                                                            FS(10, F(10) * F(0));
                                                            FS(11, F(11) * F(0));
                                                            FS(12, F(12) * F(0));
                                                            FS(13, F(13) * F(0));
                                                            if (!CR_BIT(ctx, 0)) {
                                                                brk_802b203c = 1;
                                                                break;
                                                            } else {
                                                                cr_fcmp(ctx, 0, F(9), F(1));
                                                                if (!CR_BIT(ctx, 0)) {
                                                                    brk_802b203c = 1;
                                                                    break;
                                                                } else {
                                                                    cr_fcmp(ctx, 0, F(10), F(1));
                                                                    if (!CR_BIT(ctx, 0)) {
                                                                        brk_802b203c = 1;
                                                                        break;
                                                                    } else {
                                                                        cr_fcmp(ctx, 0, F(11), F(1));
                                                                        if (!CR_BIT(ctx, 0)) {
                                                                            brk_802b203c = 1;
                                                                            break;
                                                                        } else {
                                                                            cr_fcmp(ctx, 0, F(12), F(1));
                                                                            if (!CR_BIT(ctx, 0)) {
                                                                                brk_802b203c = 1;
                                                                                break;
                                                                            } else {
                                                                                cr_fcmp(ctx, 0, F(13), F(1));
                                                                                if (!CR_BIT(ctx, 0)) {
                                                                                    brk_802b203c = 1;
                                                                                    break;
                                                                                } else {
                                                                                    R(0) = (uint32_t)(int8_t)R(5);
                                                                                    if (CMPS(R(0), -17) > 0) {
                                                                                        GM_LOOP();
                                                                                    } else {
                                                                                        brk_802b203c = 1;
                                                                                        break;
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                        if (brk_802b203c) break;
                                                        if (brk_802b203c) break;
                                                        if (brk_802b203c) break;
                                                        if (brk_802b203c) break;
                                                        if (brk_802b203c) break;
                                                        if (brk_802b203c) break;
                                                        if (brk_802b203c) break;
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
        LFS(1, F_0_5_F0B8);
        LFS(0, F_1_F0C4);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = (uint32_t)(int8_t)R(5);
            if (CMPS(R(0), 46) >= 0) {
                brk_802b203c = 1;
                break;
            } else {
                FS(8, F(8) * F(1));
                FS(2, F(2) * F(1));
                FS(3, F(3) * F(1));
                cr_fcmp(ctx, 0, F(8), F(0));
                FS(4, F(4) * F(1));
                FS(5, F(5) * F(1));
                FS(6, F(6) * F(1));
                FS(7, F(7) * F(1));
                FS(9, F(9) * F(1));
                FS(10, F(10) * F(1));
                FS(11, F(11) * F(1));
                FS(12, F(12) * F(1));
                FS(13, F(13) * F(1));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                R(5) = R(5) + 1;
                if (CR_BIT(ctx, 2)) {
                    GM_LOOP();
                } else {
                    cr_fcmp(ctx, 0, F(9), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        GM_LOOP();
                    } else {
                        cr_fcmp(ctx, 0, F(10), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            GM_LOOP();
                        } else {
                            cr_fcmp(ctx, 0, F(11), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                GM_LOOP();
                            } else {
                                cr_fcmp(ctx, 0, F(12), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    GM_LOOP();
                                } else {
                                    cr_fcmp(ctx, 0, F(13), F(0));
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                    if (CR_BIT(ctx, 2)) {
                                        GM_LOOP();
                                    } else {
                                        brk_802b203c = 1;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (brk_802b203c) break;
        if (brk_802b203c) break;
    } while (0);
    brk_802b203c = 0;
    STFS(R(1) + 8, 2);
    R(4) = R(1) + 8;
    R(5) = (uint32_t)(int8_t)R(5);
    STFS(R(1) + 12, 3);
    STFS(R(1) + 16, 4);
    STFS(R(1) + 20, 5);
    STFS(R(1) + 24, 6);
    STFS(R(1) + 28, 7);
    BL(0x802B2060u, fn_801C7E00);
}

/* 0x802B2950: a leaf */
static void lyef_b2950(GM_CTX) {
    R(7) = gm_u32(R(4) + 0);
    R(6) = gm_u32(R(4) + 4);
    LFS(0, R(4) + 8);
    R(5) = gm_u32(R(4) + 12);
    R(0) = gm_u32(R(4) + 16);
    gm_set_u32(R(3) + 0, R(7));
    gm_set_u32(R(3) + 4, R(6));
    STFS(R(3) + 8, 0);
    gm_set_u32(R(3) + 12, R(5));
    gm_set_u32(R(3) + 16, R(0));
}

/* 0x802B2980: a leaf */
static void lyef_b2980(GM_CTX) {
    R(7) = gm_u8(R(4) + 0);
    R(6) = gm_u8(R(4) + 1);
    R(5) = gm_u8(R(4) + 2);
    R(0) = gm_u8(R(4) + 3);
    gm_set_u8(R(3) + 0, R(7));
    gm_set_u8(R(3) + 1, R(6));
    gm_set_u8(R(3) + 2, R(5));
    gm_set_u8(R(3) + 3, R(0));
}

/* 0x802B2AB0: a leaf */
static void lyef_b2ab0(GM_CTX) {
    R(3) = R(3) + R(4);
}

/* 0x802B3300: a leaf */
static void lyef_b3300(GM_CTX) {
    R(3) = gm_u32(R(3) + 64);
}

/* 0x802B34B0: a leaf */
static void lyef_b34b0(GM_CTX) {
    R(8) = gm_u32(R(3) + 56);
    R(9) = gm_u32(R(3) + 64);
    R(3) = rotl32(R(8), 8) & 0xFu;
    R(0) = rotl32(R(8), 4) & 0xFu;
    R(5) = rotl32(R(8), 27) & 0x4u;
    R(4) = rotl32(R(8), 26) & 0x4u;
    R(4) = R(5) + R(4);
    R(7) = rotl32(R(8), 28) & 0x4u;
    R(3) = (int32_t)R(3) * 20;
    R(6) = rotl32(R(8), 20) & 0x4u;
    R(5) = rotl32(R(8), 14) & 0x3Cu;
    R(4) = R(7) + R(4);
    R(0) = (int32_t)R(0) * 28;
    R(5) = R(6) + R(5);
    R(6) = rotl32(R(8), 29) & 0x4u;
    R(0) = R(3) + R(0);
    R(3) = R(5) + R(4);
    R(3) = R(6) + R(3);
    R(0) = R(9) + R(0);
    R(3) = R(3) + R(0);
}

/* 0x802B3510: a leaf */
static void lyef_b3510(GM_CTX) {
    R(10) = gm_u32(R(3) + 56);
    R(11) = gm_u32(R(3) + 64);
    R(3) = rotl32(R(10), 8) & 0xFu;
    R(0) = rotl32(R(10), 4) & 0xFu;
    R(4) = (int32_t)R(3) * 20;
    R(6) = rotl32(R(10), 27) & 0x4u;
    R(5) = rotl32(R(10), 26) & 0x4u;
    R(8) = rotl32(R(10), 28) & 0x4u;
    R(3) = (int32_t)R(0) * 28;
    R(5) = R(6) + R(5);
    R(7) = rotl32(R(10), 20) & 0x4u;
    R(6) = rotl32(R(10), 14) & 0x3Cu;
    R(9) = rotl32(R(10), 19) & 0x1Cu;
    R(0) = rotl32(R(10), 29) & 0x4u;
    R(0) = R(9) + R(0);
    R(6) = R(7) + R(6);
    R(5) = R(8) + R(5);
    R(3) = R(4) + R(3);
    R(4) = R(6) + R(5);
    R(0) = R(11) + R(0);
    R(3) = R(4) + R(3);
    R(3) = R(3) + R(0);
}

/* 0x802B3870: a leaf; a 16-byte frame */
static void lyef_b3870(GM_CTX) {
    GM_FN(0x802B3870u); GM_NV_KEEP;
    if (CMPS(R(4), 0) != 0) {
        R(11) = gm_u32(R(3) + 56);
        R(5) = 0;
        NV_R(31, gm_u32(R(3) + 60));
        R(6) = rotl32(R(11), 8) & 0xFu;
        R(0) = rotl32(R(11), 4) & 0xFu;
        R(6) = (int32_t)R(6) * 20;
        R(8) = rotl32(R(11), 27) & 0x4u;
        R(7) = rotl32(R(11), 26) & 0x4u;
        R(12) = gm_u32(R(3) + 64);
        R(10) = rotl32(R(11), 28) & 0x4u;
        R(0) = (int32_t)R(0) * 28;
        R(8) = R(8) + R(7);
        R(9) = rotl32(R(11), 20) & 0x4u;
        R(0) = R(6) + R(0);
        R(7) = rotl32(R(11), 14) & 0x3Cu;
        R(6) = R(10) + R(8);
        R(8) = rotl32(R(11), 29) & 0x4u;
        R(7) = R(9) + R(7);
        NV_R(30, rotl32(R(31), 17) & 0x7u);
        R(6) = R(7) + R(6);
        R(0) = R(12) + R(0);
        R(6) = R(8) + R(6);
        R(7) = rotl32(R(31), 19) & 0x1Cu;
        R(6) = R(6) + R(0);
        R(0) = R(4) - R(30);
        R(6) = R(7) + R(6);
        ctx->ctr = R(0);
        if (CMPU(R(30), R(4)) < 0) {
            for (;;) {
                if (CMPS(R(6), 0) != 0) {
                    gm_set_u8(R(6) + 0, R(5));
                    gm_set_u8(R(6) + 1, R(5));
                    gm_set_u8(R(6) + 2, R(5));
                    gm_set_u8(R(6) + 3, R(5));
                }
                R(6) = R(6) + 4;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    R(0) = gm_u32(R(3) + 60);
                    R(0) = (rotl32(R(4), 15) & 0x38000u) | (R(0) & ~0x38000u);
                    gm_set_u32(R(3) + 60, R(0));
                    return;
                }
            }
        }
    }
    R(0) = gm_u32(R(3) + 60);
    R(0) = (rotl32(R(4), 15) & 0x38000u) | (R(0) & ~0x38000u);
    gm_set_u32(R(3) + 60, R(0));
}

/* 0x802B4910: virtual calls */
static void lyef_b4910(GM_CTX) {
    R(12) = gm_u32(R(4) + 0);
    R(0) = R(3);
    R(3) = R(4);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 24);
    R(4) = R(0);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802B4A90: virtual calls; a 16-byte frame */
static void lyef_b4a90(GM_CTX) {
    I2_FN(0x802B4A90u);
    NV_R(31, R(5));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ctx->lr = 0x802B4AB4u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(0) = cntlzw(R(31));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u8(R(3) + 14, R(0));
    }
}

/* 0x802B4C40: calls GXInitTlutObj */
static void lyef_b4c40(GM_CTX) {
    R(5) = R(3);
    R(3) = R(4);
    R(0) = gm_u32(R(5) + 24);
    R(4) = gm_u32(R(5) + 4);
    R(6) = gm_u16(R(5) + 22);
    R(5) = rotl32(R(0), 19) & 0x3u;
    GXInitTlutObj_801C7520(ctx, base);
}

/* ================================================================== nw4r::lyt::AnimTransformBasic */

/* 0x802B51A0: virtual calls */
static void lyef_b51a0(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(6) = gm_u16(R(4) + 14);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802B5500: calls fn_802B67E0, fn_802B49E0; a 32-byte frame */
static void lyef_b5500(GM_CTX) {
    I2_FN(0x802B5500u);
    int brk_802b55b4 = 0;
    R(6) = gm_u32(R(3) + 12);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(0) = gm_u32(R(6) + 16);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(26, R(6) + R(0));
    for (;;) {
        R(4) = gm_u32(R(27) + 12);
        R(3) = R(30) & 0xFFFFu;
        R(0) = gm_u16(R(4) + 14);
        if (CMPU(R(3), R(0)) < 0) {
            GM_LOOP();
            R(0) = rotl32(R(30), 2) & 0x3FFFCu;
            R(0) = gm_u32(R(26) + R(0));
            R(4) = R(4) + R(0);
            R(0) = gm_u8(R(4) + 21);
            if (CMPU(R(0), 0x1u) == 0) {
                R(3) = R(28) + 68;
                BL(0x802B5558u, hle_fn_802B67E0);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPS(R(31), 0) == 0) {
                        NV_R(31, gm_u32(R(27) + 24));
                    }
                    do {
                        R(0) = gm_u16(R(27) + 28);
                        R(3) = gm_u32(R(27) + 24);
                        R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                        R(3) = R(3) + R(0);
                        R(0) = R(3) + 15;
                        R(0) = R(0) - R(31);
                        R(0) = rotl32(R(0), 28) & 0xFFFFFFFu;
                        ctx->ctr = R(0);
                        if (CMPU(R(31), R(3)) < 0) {
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                R(0) = gm_u32(R(31) + 8);
                                if (CMPS(R(0), 0) != 0) {
                                    NV_R(31, R(31) + 16);
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                    } else {
                                        break;
                                    }
                                } else {
                                    brk_802b55b4 = 1;
                                    break;
                                }
                            }
                            if (brk_802b55b4) break;
                        }
                        NV_R(31, 0);
                    } while (0);
                    brk_802b55b4 = 0;
                    if (CMPS(R(31), 0) != 0) {
                        gm_set_u32(R(31) + 8, R(27));
                        R(3) = R(28);
                        R(4) = R(31);
                        gm_set_u16(R(31) + 12, R(30));
                        gm_set_u8(R(31) + 14, R(29));
                        BL(0x802B55DCu, hle_fn_802B49E0);
                        NV_R(31, R(31) + 16);
                    } else {
                        NV_R(31, 0);
                    }
                    if (CMPS(R(31), 0) == 0) {
                        R(11) = R(1) + 32;
                        return;
                    }
                }
            }
            NV_R(30, R(30) + 1);
        } else {
            R(11) = R(1) + 32;
            return;
        }
    }
}

/* ================================================================== nw4r::lyt::AnimResource */

/* 0x802B5CA0 nw4r::lyt::AnimResource::GetAnimationShareInfoArray: a leaf */
static void lyef_nw4r_lyt_AnimResource_GetAnimationShareInfoArray(GM_CTX) {
    R(3) = gm_u32(R(3) + 12);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3) + 8);
        R(3) = R(3) + R(0);
    }
}

/* 0x802B5E10: a leaf */
static void lyef_b5e10(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + 18, R(0));
    gm_set_u16(R(3) + 16, R(0));
    gm_set_u8(R(3) + 38, R(0));
    gm_set_u16(R(3) + 20, R(0));
    gm_set_u16(R(3) + 22, R(0));
    gm_set_u16(R(3) + 24, R(0));
    gm_set_u16(R(3) + 26, R(0));
    gm_set_u16(R(3) + 28, R(0));
    gm_set_u16(R(3) + 30, R(0));
    gm_set_u16(R(3) + 32, R(0));
    gm_set_u16(R(3) + 34, R(0));
    gm_set_u16(R(3) + 36, R(0));
}

/* 0x802B5E50: calls fn_802B67E0; virtual calls; a 96-byte frame */
static void lyef_b5e50(GM_CTX) {
    I2_FN(0x802B5E50u);
    NV_R(26, gm_u32(R(5) + 4));
    NV_R(18, R(3));
    NV_R(19, R(4));
    NV_R(20, R(5));
    R(0) = gm_u32(R(26) + 16);
    NV_R(21, R(4) + 188);
    NV_R(22, 0);
    NV_R(28, 0);
    NV_R(23, R(26) + R(0));
    for (;;) {
        R(0) = gm_u16(R(26) + 14);
        R(3) = R(28) & 0xFFFFu;
        if (CMPU(R(3), R(0)) < 0) {
            GM_LOOP();
            R(0) = rotl32(R(28), 2) & 0x3FFFCu;
            R(0) = gm_u32(R(23) + R(0));
            R(3) = R(26) + R(0);
            R(0) = gm_u8(R(3) + 21);
            if (CMPS(R(0), 0) == 0) {
                R(4) = R(21);
                BL(0x802B5EACu, hle_fn_802B67E0);
                if (CMPS(R(3), 0) != 0) {
                    break;
                }
            }
            NV_R(28, R(28) + 1);
        } else {
            R(3) = 0x10000u;
            NV_R(28, R(3) - 1);
            break;
        }
    }
    R(0) = R(28) & 0xFFFFu;
    if (CMPU(R(0), 0xFFFFu) != 0) {
        NV_R(22, 1);
    }
    R(12) = gm_u32(R(19) + 0);
    R(3) = R(19);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    ctx->lr = 0x802B5EF8u; ppc_call_indirect(ctx, base, ctx->ctr);
    NV_R(29, R(3));
    NV_R(23, R(1) + 8);
    NV_R(31, R(3) & 0xFFu);
    NV_R(21, 0);
    NV_R(30, 0x10000u);
    for (;;) {
        R(0) = R(21) & 0xFFu;
        if (CMPU(R(0), R(31)) < 0) {
            GM_LOOP();
            R(12) = gm_u32(R(19) + 0);
            R(3) = R(19);
            R(4) = R(21) & 0xFFu;
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            ctx->lr = 0x802B5F28u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = gm_u32(R(26) + 16);
            NV_R(25, R(3) + 68);
            NV_R(27, 0);
            NV_R(24, R(26) + R(0));
            for (;;) {
                R(0) = gm_u16(R(26) + 14);
                R(3) = R(27) & 0xFFFFu;
                if (CMPU(R(3), R(0)) < 0) {
                    GM_LOOP();
                    R(0) = rotl32(R(27), 2) & 0x3FFFCu;
                    R(0) = gm_u32(R(24) + R(0));
                    R(3) = R(26) + R(0);
                    R(0) = gm_u8(R(3) + 21);
                    if (CMPU(R(0), 0x1u) == 0) {
                        R(4) = R(25);
                        BL(0x802B5F5Cu, hle_fn_802B67E0);
                        if (CMPS(R(3), 0) != 0) {
                            break;
                        }
                    }
                    NV_R(27, R(27) + 1);
                } else {
                    NV_R(27, R(30) - 1);
                    break;
                }
            }
            R(0) = R(27) & 0xFFFFu;
            R(3) = rotl32(R(21), 1) & 0x1FEu;
            cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
            gm_set_u16(R(23) + R(3), R(27));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(22) + 1;
                NV_R(22, R(0) & 0xFFFFu);
            }
            NV_R(21, R(21) + 1);
        } else {
            break;
        }
    }
    if (CMPS(R(22), 0) != 0) {
        R(6) = gm_u32(R(20) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(5) = gm_u32(R(20) + 4);
        R(3) = 0;
        R(4) = gm_u32(R(20) + 8);
        R(0) = gm_u32(R(20) + 12);
        gm_set_u32(R(18) + 0, R(6));
        gm_set_u32(R(18) + 4, R(5));
        gm_set_u32(R(18) + 8, R(4));
        gm_set_u32(R(18) + 12, R(0));
        gm_set_u16(R(18) + 16, R(28));
        gm_set_u8(R(18) + 38, R(29));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(31), 0x8u);
            R(0) = R(29) + 248;
            if (CR_BIT(ctx, 1)) {
                R(4) = R(0) & 0xFFu;
                R(0) = R(4) + 7;
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                ctx->ctr = R(0);
                if (CMPU(R(4), 0x0u) > 0) {
                    for (;;) {
                        R(0) = rotl32(R(3), 1) & 0x1FEu;
                        R(4) = R(1) + 8;
                        R(5) = R(18) + R(0);
                        { uint32_t ea_ = R(4) + R(0); R(0) = ld16(base, ea_); R(4) = ea_; }
                        gm_set_u16(R(5) + 20, R(0));
                        R(3) = R(3) + 8;
                        R(0) = gm_u16(R(4) + 2);
                        gm_set_u16(R(5) + 22, R(0));
                        R(0) = gm_u16(R(4) + 4);
                        gm_set_u16(R(5) + 24, R(0));
                        R(0) = gm_u16(R(4) + 6);
                        gm_set_u16(R(5) + 26, R(0));
                        R(0) = gm_u16(R(4) + 8);
                        gm_set_u16(R(5) + 28, R(0));
                        R(0) = gm_u16(R(4) + 10);
                        gm_set_u16(R(5) + 30, R(0));
                        R(0) = gm_u16(R(4) + 12);
                        gm_set_u16(R(5) + 32, R(0));
                        R(0) = gm_u16(R(4) + 14);
                        gm_set_u16(R(5) + 34, R(0));
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                }
            }
            R(4) = R(29) & 0xFFu;
            R(5) = R(3) & 0xFFu;
            R(0) = R(4) - R(5);
            R(6) = R(1) + 8;
            ctx->ctr = R(0);
            if (CMPU(R(5), R(4)) < 0) {
                for (;;) {
                    R(0) = rotl32(R(3), 1) & 0x1FEu;
                    R(3) = R(3) + 1;
                    R(4) = R(18) + R(0);
                    R(0) = gm_u16(R(6) + R(0));
                    gm_set_u16(R(4) + 20, R(0));
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        gm_set_u16(R(18) + 18, R(22));
                        R(11) = R(1) + 96;
                        return;
                    }
                }
            }
        }
        gm_set_u16(R(18) + 18, R(22));
    }
    R(11) = R(1) + 96;
}

/* 0x802B60B0: calls fn_802AC080, fn_802B49E0; virtual calls; a 48-byte frame */
static void lyef_b60b0(GM_CTX) {
    I2_FN(0x802B60B0u);
    int brk_802b615c = 0;
    int brk_802b6244 = 0;
    R(12) = gm_u32(R(4) + 0);
    NV_R(27, R(3));
    R(3) = R(4);
    NV_R(28, R(5));
    R(12) = gm_u32(R(12) + 16);
    NV_R(24, R(6));
    ctx->ctr = R(12);
    ctx->lr = 0x802B60E4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    NV_R(31, R(3));
    R(5) = R(24);
    R(4) = gm_u32(R(27) + 4);
    R(12) = gm_u32(R(12) + 16);
    R(6) = gm_u16(R(27) + 18);
    ctx->ctr = R(12);
    ctx->lr = 0x802B6104u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(5) = gm_u16(R(27) + 16);
    NV_R(30, 0);
    if (CMPU(R(5), 0xFFFFu) != 0) {
        do {
            R(0) = gm_u16(R(31) + 28);
            R(3) = gm_u32(R(31) + 24);
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            NV_R(25, gm_u32(R(31) + 24));
            R(3) = R(3) + R(0);
            R(0) = R(3) + 15;
            R(0) = R(0) - R(25);
            R(0) = rotl32(R(0), 28) & 0xFFFFFFFu;
            ctx->ctr = R(0);
            if (CMPU(R(25), R(3)) < 0) {
                for (;;) {
                    R(0) = gm_u32(R(25) + 8);
                    if (CMPS(R(0), 0) != 0) {
                        NV_R(25, R(25) + 16);
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        brk_802b615c = 1;
                        break;
                    }
                }
                if (brk_802b615c) break;
            }
            NV_R(25, 0);
        } while (0);
        brk_802b615c = 0;
        if (CMPS(R(25), 0) != 0) {
            gm_set_u32(R(25) + 8, R(31));
            R(0) = 1;
            R(3) = R(28);
            R(4) = R(25);
            gm_set_u16(R(25) + 12, R(5));
            gm_set_u8(R(25) + 14, R(0));
            BL(0x802B6188u, hle_fn_802AC080);
            NV_R(30, R(25) + 16);
        } else {
            NV_R(30, 0);
        }
    }
    R(12) = gm_u32(R(28) + 0);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    ctx->lr = 0x802B61A0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = gm_u8(R(27) + 38);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(4), R(0)) > 0) {
        R(4) = R(3);
    }
    NV_R(26, R(4) & 0xFFu);
    NV_R(29, 0);
    NV_R(25, 1);
    for (;;) {
        R(0) = R(29) & 0xFFu;
        if (CMPU(R(0), R(26)) < 0) {
            GM_LOOP();
            R(0) = rotl32(R(29), 1) & 0x1FEu;
            NV_R(24, R(27) + R(0));
            R(0) = gm_u16(R(24) + 20);
            if (CMPU(R(0), 0xFFFFu) != 0) {
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(4) = R(29) & 0xFFu;
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                ctx->lr = 0x802B61F0u; ppc_call_indirect(ctx, base, ctx->ctr);
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                R(5) = gm_u16(R(24) + 20);
                if (CR_BIT(ctx, 2)) {
                    NV_R(30, gm_u32(R(31) + 24));
                }
                do {
                    R(0) = gm_u16(R(31) + 28);
                    R(4) = gm_u32(R(31) + 24);
                    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                    R(4) = R(4) + R(0);
                    R(0) = R(4) + 15;
                    R(0) = R(0) - R(30);
                    R(0) = rotl32(R(0), 28) & 0xFFFFFFFu;
                    ctx->ctr = R(0);
                    if (CMPU(R(30), R(4)) < 0) {
                        for (;;) {
                            R(0) = gm_u32(R(30) + 8);
                            if (CMPS(R(0), 0) != 0) {
                                NV_R(30, R(30) + 16);
                                ctx->ctr--;
                                if (ctx->ctr != 0) {
                                    GM_LOOP();
                                } else {
                                    break;
                                }
                            } else {
                                brk_802b6244 = 1;
                                break;
                            }
                        }
                        if (brk_802b6244) break;
                    }
                    NV_R(30, 0);
                } while (0);
                brk_802b6244 = 0;
                if (CMPS(R(30), 0) != 0) {
                    gm_set_u32(R(30) + 8, R(31));
                    R(4) = R(30);
                    gm_set_u16(R(30) + 12, R(5));
                    gm_set_u8(R(30) + 14, R(25));
                    BL(0x802B6268u, hle_fn_802B49E0);
                    NV_R(30, R(30) + 16);
                } else {
                    NV_R(30, 0);
                }
            }
            NV_R(29, R(29) + 1);
        } else {
            break;
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(31);
    BL(0x802B6288u, __restore_gpr_entry_802DCDB4);
}

/* ================================================================== nw4r::lyt::ResourceAccessor */

/* 0x802B6400: a leaf */
static void lyef_b6400(GM_CTX) {
    R(3) = 0;
}

/* ================================================================== nw4r::lyt::ArcResourceAccessor */

/* 0x802B6740: calls strcmp; a 32-byte frame */
static void lyef_b6740(GM_CTX) {
    I2_FN(0x802B6740u);
    NV_R(30, R(3) + 40);
    NV_R(29, R(4));
    NV_R(31, gm_u32(R(3) + 40));
    for (;;) {
        if (CMPU(R(31), R(30)) != 0) {
            GM_LOOP();
            R(3) = R(29);
            R(4) = R(31) + 8;
            BL(0x802B6774u, hle_strcmp);
            if (CMPS(R(3), 0) != 0) {
                NV_R(31, gm_u32(R(31) + 0));
            } else {
                R(3) = gm_u32(R(31) + 136);
                return;
            }
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x802B6950: a leaf */
static void lyef_b6950(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPU(R(4), R(0)) <= 0) {
            R(0) = gm_u8(D_8042ADF0);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(6) = GM_HA(D_80423840);
                LFS(1, F_0_F110);
                R(5) = D_80423840;
                LFS(0, F_1_F114);
                R(0) = 1;
                STFS(D_80423840, 1);
                STFS(R(5) + 4, 1);
                STFS(R(5) + 8, 0);
                STFS(R(5) + 12, 1);
                STFS(R(5) + 16, 1);
                STFS(R(5) + 20, 0);
                STFS(R(5) + 24, 0);
                STFS(R(5) + 28, 0);
                gm_set_u8(D_8042ADF0, R(0));
            }
            R(7) = gm_u8(R(3) + 1);
            R(6) = GM_HA(D_80423840);
            R(5) = D_80423840;
            LFS(7, D_80423840);
            R(0) = R(4) - R(7);
            R(6) = rotl32(R(7), 5) & 0xFFFFFFE0u;
            LFS(6, R(5) + 4);
            LFS(5, R(5) + 8);
            LFS(4, R(5) + 12);
            LFS(3, R(5) + 16);
            LFS(2, R(5) + 20);
            LFS(1, R(5) + 24);
            LFS(0, R(5) + 28);
            ctx->ctr = R(0);
            if (CMPS(R(7), R(4)) < 0) {
                for (;;) {
                    R(0) = gm_u32(R(3) + 4);
                    STFS(R(6) + R(0), 7);
                    R(5) = R(0) + R(6);
                    STFS(R(5) + 4, 6);
                    R(0) = gm_u32(R(3) + 4);
                    R(5) = R(0) + R(6);
                    STFS(R(5) + 8, 5);
                    STFS(R(5) + 12, 4);
                    R(0) = gm_u32(R(3) + 4);
                    R(5) = R(0) + R(6);
                    STFS(R(5) + 16, 3);
                    STFS(R(5) + 20, 2);
                    R(0) = gm_u32(R(3) + 4);
                    R(5) = R(0) + R(6);
                    R(6) = R(6) + 32;
                    STFS(R(5) + 24, 1);
                    STFS(R(5) + 28, 0);
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        gm_set_u8(R(3) + 1, R(4));
                        return;
                    }
                }
            }
            gm_set_u8(R(3) + 1, R(4));
        }
    }
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void lyef_selftest(GM_CTX);
GM_HLE_INT (fn_80285880, A(0), 32) { lyef_85880(GM_PASS); }
GM_HLE_INT (fn_80285A30, A(0), 4) { lyef_85a30(GM_PASS); }
GM_HLE_INT (fn_802862B0, A(0), 4) { lyef_862b0(GM_PASS); }
GM_HLE_INT (fn_802862C0, A(0), 4) { lyef_862c0(GM_PASS); }
GM_HLE_INT (fn_80286350, A(0), 4) { lyef_86350(GM_PASS); }
GM_HLE_INT (fn_802864A0, A(0), 4) { lyef_864a0(GM_PASS); }
GM_HLE_INT (fn_802865A0, A(0), 4) { lyef_865a0(GM_PASS); }
GM_HLE_INT (fn_80286940, A(0), 4) { lyef_86940(GM_PASS); }
GM_HLE_INT (fn_80286D30, A(0), 8) { lyef_86d30(GM_PASS); }
GM_HLE_INT (fn_80286D80, A(0), 4) { lyef_86d80(GM_PASS); }
GM_HLE_INT (fn_80286F00, A(0), 4) { lyef_86f00(GM_PASS); }
GM_HLE_INT (fn_80287190, A(0), 4) { lyef_87190(GM_PASS); }
GM_HLE_INT (fn_80288390, A(0), 4) { lyef_88390(GM_PASS); }
GM_HLE_INT (fn_802892D0, A(0), 4) { lyef_892d0(GM_PASS); }
GM_HLE_INT (fn_80289320, A(0), 4) { lyef_89320(GM_PASS); }
GM_HLE_INT (fn_8028E310, A(0), 4) { lyef_8e310(GM_PASS); }
GM_HLE_INT (fn_8028E430, A(0), 4) { lyef_8e430(GM_PASS); }
GM_HLE_INT (fn_8028E510, A(0), 4) { lyef_8e510(GM_PASS); }
GM_HLE_INT (fn_8028E5E0, A(0), 4) { lyef_8e5e0(GM_PASS); }
GM_HLE_INT (fn_8028E6F0, A(0), 4) { lyef_8e6f0(GM_PASS); }
GM_HLE_INT (fn_8028E7E0, A(0), 4) { lyef_8e7e0(GM_PASS); }
GM_HLE_INT (fn_8028E890, A(0), 4) { lyef_8e890(GM_PASS); }
GM_HLE_INT (fn_8028ED30, A(0), 4) { lyef_8ed30(GM_PASS); }
GM_HLE_INT (fn_8028F2D0, A(0), 4) { lyef_8f2d0(GM_PASS); }
GM_HLE_INT (fn_8028F860, A(0), 4) { lyef_8f860(GM_PASS); }
GM_HLE_INT (fn_8028FEA0, A(0), 4) { lyef_8fea0(GM_PASS); }
GM_HLE_INT (fn_80290690, A(0), 4) { lyef_90690(GM_PASS); }
GM_HLE_INT (fn_80290CF0, A(0), 4) { lyef_90cf0(GM_PASS); }
GM_HLE_INT (fn_80291100, A(0), 4) { lyef_91100(GM_PASS); }
GM_HLE_INT (fn_802919B0, A(0), 4) { lyef_919b0(GM_PASS); }
GM_HLE_INT (fn_802925D0, A(0), 4) { lyef_925d0(GM_PASS); }
GM_HLE_INT (fn_80292B20, A(0), 4) { lyef_92b20(GM_PASS); }
GM_HLE_INT (fn_80295970, A(0), 4) { lyef_95970(GM_PASS); }
GM_HLE_INT (fn_80295A90, A(0), 4) { lyef_95a90(GM_PASS); }
GM_HLE_INT (fn_802965B0, A(0), 44) { lyef_965b0(GM_PASS); }
GM_HLE_INT (fn_80296640, A(0), 4) { lyef_96640(GM_PASS); }
GM_HLE_INT (fn_80298720, A(0), 4) { lyef_98720(GM_PASS); }
GM_HLE_INT (fn_80298B80, A(0), 4) { lyef_98b80(GM_PASS); }
GM_HLE_INT (fn_80298ED0, A(0), 4) { lyef_98ed0(GM_PASS); }
GM_HLE_INT (fn_8029CEC0, A(0), 4) { lyef_9cec0(GM_PASS); }
GM_HLE_INT (fn_8029CF40, A(0), 4) { lyef_9cf40(GM_PASS); }
GM_HLE_INT (fn_8029D1F0, A(0), 4) { lyef_9d1f0(GM_PASS); }
GM_HLE_INT (fn_8029DD40, A(0), 4) { lyef_9dd40(GM_PASS); }
GM_HLE_INT (fn_8029E5B0, A(0), 4) { lyef_9e5b0(GM_PASS); }
GM_HLE_INT (fn_8029EE40, A(0), 4) { lyef_9ee40(GM_PASS); }
GM_HLE_INT (fn_8029EFA0, A(0), 12) { lyef_9efa0(GM_PASS); }
GM_HLE_INT (fn_8029F060, A(0), 12) { lyef_9f060(GM_PASS); }
GM_HLE_INT (fn_8029F080, A(0), 12) { lyef_9f080(GM_PASS); }
GM_HLE_INT (fn_8029F1A0, A(0), 4) { lyef_9f1a0(GM_PASS); }
GM_HLE_INT (fn_8029F420, A(0), 4) { lyef_9f420(GM_PASS); }
GM_HLE_INT (fn_802A0910, A(0), 4) { lyef_a0910(GM_PASS); }
GM_HLE_INT (fn_802A09F0, A(0), 4) { lyef_a09f0(GM_PASS); }
GM_HLE_INT (fn_802A0A40, A(0), 4) { lyef_a0a40(GM_PASS); }
GM_HLE_INT (fn_802A1050, A(0), 4) { lyef_a1050(GM_PASS); }
GM_HLE_INT (fn_802A1830, A(0), 12) { lyef_a1830(GM_PASS); }
GM_HLE_INT (fn_802A1860, A(0), 4) { lyef_a1860(GM_PASS); }
GM_HLE_INT (fn_802A2290, A(0), 4) { lyef_a2290(GM_PASS); }
GM_HLE_INT (fn_802A2310, A(0), 4) { lyef_a2310(GM_PASS); }
GM_HLE_INT (fn_802A28C0, A(0), 4) { lyef_a28c0(GM_PASS); }
GM_HLE_INT (fn_802A2940, A(0), 4) { lyef_a2940(GM_PASS); }
GM_HLE_INT (fn_802A2D60, A(0), 4) { lyef_a2d60(GM_PASS); }
GM_HLE_INT (fn_802A35C0, A(0), 4) { lyef_a35c0(GM_PASS); }
GM_HLE_INT (fn_802A3A20, A(0), 4) { lyef_a3a20(GM_PASS); }
GM_HLE_INT (fn_802A3E00, A(0), 4) { lyef_a3e00(GM_PASS); }
GM_HLE_INT (fn_802A40C0, A(0), 4) { lyef_a40c0(GM_PASS); }
GM_HLE_INT (fn_802A4400, A(0), 4) { lyef_a4400(GM_PASS); }
GM_HLE_INT (fn_802A47C0, A(1), 216) { lyef_a47c0(GM_PASS); }
GM_HLE_INT (fn_802A5B90, A(0), 12) { lyef_a5b90(GM_PASS); }
GM_HLE_INT (fn_802A5CB0, A(0), 4) { lyef_a5cb0(GM_PASS); }
GM_HLE_INT (fn_802A5F30, A(0), 4) { lyef_a5f30(GM_PASS); }
GM_HLE_INT (fn_802A6200, A(0), 4) { lyef_a6200(GM_PASS); }
GM_HLE_INT (fn_802A6430, A(0), 4) { lyef_a6430(GM_PASS); }
GM_HLE_INT (fn_802A6F80, A(0), 12) { lyef_a6f80(GM_PASS); }
GM_HLE_INT (fn_802A8440, A(0), 4) { lyef_a8440(GM_PASS); }
GM_HLE_INT (fn_802A88E0, A(0), 4) { lyef_a88e0(GM_PASS); }
GM_HLE_INT (fn_802A8930, A(0), 12) { lyef_a8930(GM_PASS); }
GM_HLE_INT (fn_802A8960, A(0), 12) { lyef_a8960(GM_PASS); }
GM_HLE_INT (fn_802A8990, A(0), 28) { lyef_a8990(GM_PASS); }
GM_HLE_INT (fn_802A89D0, A(0), 28) { lyef_a89d0(GM_PASS); }
GM_HLE_INT (fn_802A8A10, A(0), 4) { lyef_a8a10(GM_PASS); }
GM_HLE_INT (fn_802A90C0, A(0), 4) { lyef_a90c0(GM_PASS); }
GM_HLE_INT (fn_802AABB0, A(0), 12) { lyef_aabb0(GM_PASS); }
GM_HLE_INT (fn_802AB220, A(0), 4) { lyef_ab220(GM_PASS); }
GM_HLE_INT (fn_802AB450, A(0), 4) { lyef_ab450(GM_PASS); }
GM_HLE_INT (fn_802AB490, A(0), 4) { lyef_ab490(GM_PASS); }
GM_HLE_INT (fn_802AB4C0, A(0), 4) { lyef_ab4c0(GM_PASS); }
GM_HLE_INT (fn_802AB810, A(0), 4) { lyef_ab810(GM_PASS); }
GM_HLE_INT (fn_802AB850, A(0), 4) { lyef_ab850(GM_PASS); }
GM_HLE_INT (fn_802AB860, A(0), 4) { lyef_ab860(GM_PASS); }
GM_HLE_INT (fn_802AB870, A(0), 4) { lyef_ab870(GM_PASS); }
GM_HLE_INT (fn_802AB890, A(0), 4) { lyef_ab890(GM_PASS); }
GM_HLE_INT (fn_802AB8C0, A(0), 4) { lyef_ab8c0(GM_PASS); }
GM_HLE_INT (fn_802AB8D0, A(0), 4) { lyef_ab8d0(GM_PASS); }
GM_HLE_INT (fn_802AB8E0, A(0), 4) { lyef_ab8e0(GM_PASS); }
GM_HLE_INT (fn_802ABF70, A(0), 4) { lyef_abf70(GM_PASS); }
GM_HLE_INT (fn_802AC000, A(0), 4) { lyef_ac000(GM_PASS); }
GM_HLE_INT (fn_802AC1E0, A(0), 4) { lyef_ac1e0(GM_PASS); }
GM_HLE_INT (fn_802ACA70, A(0), 4) { lyef_aca70(GM_PASS); }
GM_HLE_INT (CreateAnimTransform__Q34nw4r3lyt6LayoutFPCvPQ34nw4r3lyt16ResourceAccessor, A(0), 4) { lyef_nw4r_lyt_Layout_CreateAnimTransform(GM_PASS); }
GM_HLE_INT (CreateAnimTransform__Q34nw4r3lyt6LayoutFRCQ34nw4r3lyt12AnimResourcePQ34nw4r3lyt16ResourceAccessor, A(0), 4) { lyef_nw4r_lyt_Layout_CreateAnimTransform_2(GM_PASS); }
GM_HLE_INT (BindAnimation__Q34nw4r3lyt6LayoutFPQ34nw4r3lyt13AnimTransform, A(0), 4) { lyef_nw4r_lyt_Layout_BindAnimation(GM_PASS); }
GM_HLE_INT (UnbindAnimation__Q34nw4r3lyt6LayoutFPQ34nw4r3lyt13AnimTransform, A(0), 4) { lyef_nw4r_lyt_Layout_UnbindAnimation(GM_PASS); }
GM_HLE_INT (UnbindAllAnimation__Q34nw4r3lyt6LayoutFv, A(0), 4) { lyef_nw4r_lyt_Layout_UnbindAllAnimation(GM_PASS); }
GM_HLE_INT (BindAnimationAuto__Q34nw4r3lyt6LayoutFRCQ34nw4r3lyt12AnimResourcePQ34nw4r3lyt16ResourceAccessor, A(0), 4) { lyef_nw4r_lyt_Layout_BindAnimationAuto(GM_PASS); }
GM_HLE_INT (SetAnimationEnable__Q34nw4r3lyt6LayoutFPQ34nw4r3lyt13AnimTransformb, A(0), 4) { lyef_nw4r_lyt_Layout_SetAnimationEnable(GM_PASS); }
GM_HLE_INT (SetTagProcessor__Q34nw4r3lyt6LayoutFPQ34nw4r2ut19TagProcessorBase_w_, A(0), 4) { lyef_selftest(GM_PASS); lyef_nw4r_lyt_Layout_SetTagProcessor(GM_PASS); }
GM_HLE_INT (fn_802ADB50, A(0), 84) { lyef_adb50(GM_PASS); }
GM_HLE_INT (fn_802ADD10, A(0), 4) { lyef_add10(GM_PASS); }
GM_HLE_INT (fn_802ADD30, A(0), 4) { lyef_add30(GM_PASS); }
GM_HLE_INT (fn_802ADD60, A(0), 4) { lyef_add60(GM_PASS); }
GM_HLE_INT (fn_802AE330, A(0), 4) { lyef_ae330(GM_PASS); }
GM_HLE_INT (fn_802AE390, A(0), 4) { lyef_ae390(GM_PASS); }
GM_HLE_INT (fn_802AE3D0, A(0), 4) { lyef_ae3d0(GM_PASS); }
GM_HLE_INT (GetTextDrawRect__Q34nw4r3lyt7TextBoxCFPQ34nw4r2ut17TextWriterBase_w_, A(0), 16) { lyef_nw4r_lyt_TextBox_GetTextDrawRect(GM_PASS); }
GM_HLE_INT (fn_802AFBD0, A(0), 4) { lyef_afbd0(GM_PASS); }
GM_HLE_INT (fn_802AFBF0, A(0), 4) { lyef_afbf0(GM_PASS); }
GM_HLE_INT (fn_802AFC20, A(0), 4) { lyef_afc20(GM_PASS); }
GM_HLE_INT (fn_802AFC40, A(0), 4) { lyef_afc40(GM_PASS); }
GM_HLE_INT (fn_802AFED0, A(0), 4) { lyef_afed0(GM_PASS); }
GM_HLE_INT (fn_802B0DC0, A(0), 4) { lyef_b0dc0(GM_PASS); }
GM_HLE_INT (fn_802B1C90, A(0), 4) { lyef_b1c90(GM_PASS); }
GM_HLE_INT (fn_802B1CD0, A(0), 4) { lyef_b1cd0(GM_PASS); }
GM_HLE_INT (fn_802B1D30, A(0), 4) { lyef_b1d30(GM_PASS); }
GM_HLE_INT (fn_802B1D40, A(0), 4) { lyef_b1d40(GM_PASS); }
GM_HLE_INT (fn_802B1E70, A(0), 4) { lyef_b1e70(GM_PASS); }
GM_HLE_INT (fn_802B2950, A(0), 20) { lyef_b2950(GM_PASS); }
GM_HLE_INT (fn_802B2980, A(0), 4) { lyef_b2980(GM_PASS); }
GM_HLE_INT (fn_802B2AB0, A(0), 4) { lyef_b2ab0(GM_PASS); }
GM_HLE_INT (fn_802B3300, A(0), 4) { lyef_b3300(GM_PASS); }
GM_HLE_INT (fn_802B34B0, A(0), 4) { lyef_b34b0(GM_PASS); }
GM_HLE_INT (fn_802B3510, A(0), 4) { lyef_b3510(GM_PASS); }
GM_HLE_INT (fn_802B3870, A(0), 64) { lyef_b3870(GM_PASS); }
GM_HLE_INT (fn_802B4910, A(0), 4) { lyef_b4910(GM_PASS); }
GM_HLE_INT (fn_802B4A90, A(0), 4) { lyef_b4a90(GM_PASS); }
GM_HLE_INT (fn_802B4C40, A(0), 4) { lyef_b4c40(GM_PASS); }
GM_HLE_INT (fn_802B51A0, A(0), 4) { lyef_b51a0(GM_PASS); }
GM_HLE_INT (fn_802B5500, A(0), 4) { lyef_b5500(GM_PASS); }
GM_HLE_INT (GetAnimationShareInfoArray__Q34nw4r3lyt12AnimResourceCFv, A(0), 4) { lyef_nw4r_lyt_AnimResource_GetAnimationShareInfoArray(GM_PASS); }
GM_HLE_INT (fn_802B5E10, A(0), 39) { lyef_b5e10(GM_PASS); }
GM_HLE_INT (fn_802B5E50, A(0), 4) { lyef_b5e50(GM_PASS); }
GM_HLE_INT (fn_802B60B0, A(0), 4) { lyef_b60b0(GM_PASS); }
GM_HLE_INT (fn_802B6400, A(0), 4) { lyef_b6400(GM_PASS); }
GM_HLE_INT (fn_802B6740, A(0), 4) { lyef_b6740(GM_PASS); }
GM_HLE_INT (fn_802B6950, A(0), 2, 0x8042ADF0u, 4) { lyef_b6950(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=lytef)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses stored, no
   float arguments) over a scratch object whose words are small numbers or pointers into the scratch
   (the low 128 KB, where a small number used as a pointer lands, compared and put back too); run once,
   from nw4r::lyt::Layout::SetTagProcessor. */
#define LYEF_SCRATCH          0x80380000u
#define LYEF_SCRATCH_LEN      0x2000
#define LYEF_S_PTR            (LYEF_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define LYEF_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define LYEF_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define LYEF_LOWMEM_LEN       0x20000
static const gm_test_t lyef_tests[] = {
    GM_TEST(fn_802862B0, 0, ""), GM_TEST(fn_80286D30, 0, "!iii"), GM_TEST(fn_80286F00, 0, "i"),
    GM_TEST(fn_8028E310, 0, "i"), GM_TEST(fn_8028E430, 0, ""), GM_TEST(fn_8028E510, 0, ""),
    GM_TEST(fn_8028E5E0, 0, "i"), GM_TEST(fn_8028E6F0, 0, "i"), GM_TEST(fn_8028E7E0, 0, "i"),
    GM_TEST(fn_8029EE40, 0, "i"), GM_TEST(fn_8029F060, 0, "!ii"), GM_TEST(fn_802A1830, 0, "!ii"),
    GM_TEST(fn_802A89D0, 0, "!ii"), GM_TEST(fn_802AB490, 0, "!iii"), GM_TEST(fn_802AB4C0, 0, "i"),
    GM_TEST(fn_802AB850, 0, "!i"), GM_TEST(fn_802AB860, 0, "!"), GM_TEST(fn_802AB890, 0, "!"),
    GM_TEST(fn_802AB8C0, 0, "!"), GM_TEST(fn_802AB8D0, 0, "!"), GM_TEST(fn_802AB8E0, 0, "!"),
    GM_TEST(fn_802ADD10, 0, "!iii"), GM_TEST(fn_802ADD30, 0, "!iii"), GM_TEST(fn_802ADD60, 0, "i"),
    GM_TEST(fn_802AE330, 0, "!iii"), GM_TEST(fn_802AE390, 0, "i"), GM_TEST(fn_802AFBD0, 0, "!iii"),
    GM_TEST(fn_802AFBF0, 0, "!iii"), GM_TEST(fn_802AFC20, 0, "i"), GM_TEST(fn_802AFC40, 0, "!iii"),
    GM_TEST(fn_802B1D30, 0, "!"), GM_TEST(fn_802B1D40, 0, "!"), GM_TEST(fn_802B2950, 0, "!ii"),
    GM_TEST(fn_802B2980, 0, "!ii"), GM_TEST(fn_802B2AB0, 0, "!ii"), GM_TEST(fn_802B3300, 0, ""),
    GM_TEST(fn_802B34B0, 0, ""), GM_TEST(fn_802B3510, 0, ""),
    GM_TEST(GetAnimationShareInfoArray__Q34nw4r3lyt12AnimResourceCFv, 0, ""),
    GM_TEST(fn_802B5E10, 0, "!i"), GM_TEST(fn_802B6400, 0, "!"),
};
static void lyef_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < LYEF_SCRATCH_LEN; a += 4)
        gm_set_u32(LYEF_SCRATCH + a, gm_rand() % 2 ? LYEF_SCRATCH + (gm_rand() % LYEF_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t lyef_arg(char k) {
    if (k == 'P') return LYEF_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void lyef_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("lytef")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { LYEF_S_PTR, LYEF_SCRATCH_LEN - 0x1000, LYEF_SCRATCH, 0x1000, LYEF_LOWMEM, LYEF_LOWMEM_LEN };
    const gm_selftest_t t = { "lytef", lyef_tests, (int)(sizeof lyef_tests / sizeof *lyef_tests), 300, r, 3, lyef_randomize, lyef_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
