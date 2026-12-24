/* gm_d_level_mech.c - the courses' mechanisms in the main program, 0x800BBD10-0x800C894F and
 * 0x800EA540-0x800F191F: the lifts' models and the mushroom platforms (the program's one symbol here,
 * SomethingAboutShrooms::drawWithMatrix), dLineMng_c (the line lifts: their 25 states), dWaterManager_c
 * (the water: queryPosition is the program's symbol) and the water models, and the world map's
 * music sync / map model (dWmBgmSync_c, dWmMapModel_c - NSMBW-Decomp's names, reference only):
 * the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-level-mech.md).
 * All were recompiled only before.
 *
 * Names: the program's symbols where it has them, dLineMng_c's states from its StateID strings and
 * pointers to members; the rest `<prefix>_<address>` "(by use)" (lf the lifts' models, ln the
 * line lifts, wa the water, ws the world map's music sync and map model).
 *
 * Converted from the recompiled bodies by a script (the prologues' saves and the epilogues'
 * restores left to I2_FN / GM_FN; the calls as BL; the polls on the back-edges), the branches
 * structured from the control-flow graph (if / else, loops with break / continue, the
 * compiler's condition chains as || / && with their compares inside, the jump tables as switch):
 * no PowerPC-branch gotos. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
#define F(n)                ctx->f[n].d
#define FU(n)               ctx->f[n].u
#define LFS(n, a)           (F(n) = ctx->ps1[n] = ldfs(base, (a)))
#define STFS(a, n)          stfs(base, (a), F(n))
#define FS(n, v)            (F(n) = ctx->ps1[n] = frsp(v))
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define OBJ_SIZE            0x800       /* (the object range the verify keeps: these managers have no build here to size them) */

/* 0x800BBD10: (by use) */
static void lf_800bbd10(GM_CTX) {
    R(3) = 0x80310000u;
    R(4) = 0x80010000u;
    R(3) = R(3) + 23400;
    R(5) = 36;
    R(4) = R(4) + 16896;
    R(6) = 1;
    hle___destroy_arr(ctx, base);
}

/* 0x800BBD30: (by use) */
static void lf_800bbd30(GM_CTX) {
    I2_FN(0x800BBD30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x800BBD60u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(R(13) - 22088);
    R(5) = 0x80310000u;
    R(5) = R(5) + 23508;
    R(4) = R(13) - 31416;
    R(3) = R(3) + 4;
    BL(0x800BBD78u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 36, R(3));
    R(4) = 0x80310000u;
    R(3) = R(31) + 36;
    R(4) = R(4) + 23528;
    BL(0x800BBD8Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 40;
    R(4) = sp + 8;
    R(5) = R(31) + 8;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x800BBDACu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(31) + 40;
    BL(0x800BBDB4u, hle_sub_80064BD0);
    R(3) = R(31) + 8;
    BL(0x800BBDBCu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x800BBDD0: (by use) */
static void lf_800bbdd0(GM_CTX) {
    LFS(2, R(3) + 8);
    LFS(0, R(2) - 26992);
    ctx->f[1].u = ctx->f[2].u ^ 0x8000000000000000ull;
    LFS(4, R(3) + 0);
    LFS(3, R(3) + 4);
    STFS(R(4) + 8, 2);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d / ctx->f[1].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[4].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[3].d);
    STFS(R(4) + 0, 2);
    STFS(R(4) + 4, 0);
}

/* 0x800BBE10: (by use) */
static void lf_800bbe10(GM_CTX) {
    I2_FN(0x800BBE10u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    LFS(30, R(2) - 26988);
    NV_R(30, R(3));
    NV_R(31, (uint32_t)(int16_t)gm_u16(R(3) + 284));
    gm_set_u16(sp + 10, R(31));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26984);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800BBE58u, hle_CosFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(31));
    R(3) = sp + 8;
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26984);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800BBE74u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = R(30) + 212;
    LFS(4, R(2) - 26992);
    LFS(2, R(2) - 26980);
    R(0) = R(3) + 72;
    LFS(0, R(2) - 26976);
    for (;;) {
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[30].d * ctx->f[1].d);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[30].d * ctx->f[31].d);
        ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d + ctx->f[0].d);
        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[4].d + ctx->f[5].d);
        ctx->f[5].u = ctx->f[5].u ^ 0x8000000000000000ull;
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[3].d);
        STFS(R(3) + 8, 5);
        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[2].d / ctx->f[6].d);
        STFS(R(3) + 20, 5);
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[3].d / ctx->f[6].d);
        STFS(R(3) + 0, 5);
        ctx->f[3].u = ctx->f[7].u ^ 0x8000000000000000ull;
        STFS(R(3) + 12, 5);
        STFS(R(3) + 4, 7);
        STFS(R(3) + 16, 3);
        R(3) = R(3) + 24;
        if (CMPU(R(3), R(0)) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x800BBF00: (by use) */
static void lf_800bbf00(GM_CTX) {
}

/* 0x800BBF10: (by use) */
static void lf_800bbf10(GM_CTX) {
    I2_FN(0x800BBF10u);
    LFS(0, R(2) - 26972);
    NV_R(31, R(3));
    STFS(R(3) + 104, 0);
    STFS(R(3) + 108, 0);
    STFS(R(3) + 112, 0);
    gm_set_u16(R(3) + 284, R(4));
    BL(0x800BBF3Cu, hle_fn_800BBE10);
    R(3) = R(31);
    BL(0x800BBF44u, hle_fn_800BBD30);
    R(3) = R(31);
    BL(0x800BBF4Cu, hle_fn_800BBF00);
    R(4) = R(31);
    R(3) = R(31) + 40;
    BL(0x800BBF58u, hle_fn_8016A000);
}

/* 0x800BBF70: (by use) */
static void lf_800bbf70(GM_CTX) {
    I2_FN(0x800BBF70u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    NV_R(31, R(3));
    LFS(3, R(4) + 8);
    STFS(R(3) + 104, 1);
    STFS(R(3) + 108, 2);
    STFS(R(3) + 112, 3);
    R(3) = sp + 64;
    BL(0x800BBFA4u, hle_PSMTXTrans);
    LFS(1, R(2) - 26968);
    R(3) = sp + 16;
    ctx->f[2].u = ctx->f[1].u;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x800BBFB8u, hle_PSMTXScale);
    R(3) = sp + 64;
    R(4) = sp + 16;
    R(5) = R(3);
    BL(0x800BBFC8u, hle_PSMTXConcat);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 284);
    R(3) = sp + 64;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x800BBFDCu, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 40;
    R(4) = sp + 64;
    BL(0x800BBFE8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31);
    BL(0x800BBFF0u, hle_fn_800BBF00);
}

/* 0x800BC010: (by use) */
static void lf_800bc010(GM_CTX) {
    { uint32_t ea_ = R(3) + 40; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800BC020: (by use) */
static void lf_800bc020(GM_CTX) {
    I2_FN(0x800BC020u);
    NV_R(31, R(3));
    BL(0x800BC038u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 28);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 40);
        R(3) = R(31) + 40;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x800BC058u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x800BC070: (by use) */
static void lf_800bc070(GM_CTX) {
    I2_FN(0x800BC070u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(31, gm_u16(R(3) + 284));
    R(3) = sp + 10;
    gm_set_u16(sp + 10, R(31));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26984);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800BC0B4u, hle_CosFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(31));
    R(3) = sp + 8;
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26984);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800BC0D0u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(29) + 0);
    LFS(4, R(29) + 8);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[0].d * ctx->f[31].d);
    LFS(2, R(2) - 26992);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[1].d);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[0].d * ctx->f[1].d);
    LFS(0, R(29) + 4);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[31].d);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[5].d + ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[6].d - ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[5].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[6].d);
    ctx->f[2].u = ctx->f[6].u ^ 0x8000000000000000ull;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[3].d);
    STFS(R(30) + 8, 2);
    STFS(R(30) + 0, 1);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[3].d);
    STFS(R(30) + 4, 0);
}

/* 0x800BC140: (by use) */
static void lf_800bc140(GM_CTX) {
    I2_FN(0x800BC140u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(27, R(5));
    R(3) = R(6);
    BL(0x800BC164u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(29, 0x802F0000u);
    NV_R(30, gm_u32(R(3) + 8));
    NV_R(29, (R(29) + 3392));
    NV_R(31, R(3));
    NV_R(28, (R(29) + 16));
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(31) + R(30);
        } else {
            R(3) = 0;
        }
        R(4) = gm_u32(R(29) + 0);
        BL(0x800BC194u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            { uint32_t a_ = sp; R(4) = a_ + 0x60u; ctx->xer_ca = R(4) < a_; }
            if (CMPS(R(4), 0) != 0) {
                R(3) = gm_u32(R(27) + 0);
                BL(0x800BC1ACu, hle_PSMTXCopy);
            }
            LFS(1, sp + 108);
            R(3) = sp + 32;
            LFS(2, sp + 124);
            R(4) = sp + 20;
            LFS(3, sp + 140);
            STFS(sp + 32, 1);
            STFS(sp + 36, 2);
            STFS(sp + 40, 3);
            R(5) = gm_u32(R(26) + 4);
            STFS(sp + 8, 1);
            LFS(0, R(5) + 104);
            STFS(sp + 12, 2);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
            STFS(sp + 16, 3);
            STFS(sp + 32, 0);
            LFS(0, R(5) + 108);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
            STFS(sp + 36, 0);
            LFS(0, R(5) + 112);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
            STFS(sp + 40, 0);
            BL(0x800BC204u, hle_fn_800BBDD0);
            R(4) = gm_u32(R(26) + 4);
            ctx->f[2].u = ctx->f[1].u;
            LFS(3, sp + 20);
            R(3) = sp + 48;
            LFS(0, R(4) + 104);
            LFS(5, sp + 24);
            ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[3].d + ctx->f[0].d);
            LFS(4, sp + 28);
            ctx->f[3].u = ctx->f[2].u;
            STFS(sp + 20, 6);
            LFS(0, R(4) + 108);
            ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[5].d + ctx->f[0].d);
            STFS(sp + 24, 5);
            LFS(0, R(4) + 112);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d + ctx->f[0].d);
            STFS(sp + 108, 6);
            STFS(sp + 28, 0);
            STFS(sp + 124, 5);
            STFS(sp + 140, 0);
            BL(0x800BC254u, hle_PSMTXScale);
            R(3) = sp + 96;
            R(4) = sp + 48;
            R(5) = R(3);
            BL(0x800BC264u, hle_PSMTXConcat);
            R(4) = gm_u32(R(27) + 0);
            R(3) = sp + 96;
            BL(0x800BC270u, hle_PSMTXCopy);
            break;
        } else {
            NV_R(29, (R(29) + 4));
            if (CMPU(R(29), R(28)) < 0) {
                GM_LOOP();
                continue;
            }
        }
        break;
    }
    R(11) = sp + 176;
}

/* 0x800BC2A0: (by use) */
static void lf_800bc2a0(GM_CTX) {
    I2_FN(0x800BC2A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x800BC2C8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800BC2E0: (by use) */
static void lf_800bc2e0(GM_CTX) {
    I2_FN(0x800BC2E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    ctx->f[29].u = ctx->f[1].u;
    NV_R(22, R(6));
    NV_R(19, R(3));
    NV_R(27, 0x802F0000u);
    ctx->f[30].u = ctx->f[2].u;
    NV_R(29, R(22));
    ctx->f[31].u = ctx->f[3].u;
    NV_R(20, R(4));
    NV_R(21, R(5));
    NV_R(24, R(19));
    NV_R(28, (R(6) + 16));
    NV_R(27, (R(27) + 3408));
    NV_R(25, (R(3) + 204));
    NV_R(23, (R(3) + 192));
    NV_R(26, (R(2) - 26960));
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(21);
        BL(0x800BC354u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        NV_R(30, R(3));
        R(6) = gm_u32(R(27) + 0);
        R(3) = R(24);
        R(5) = R(20);
        R(4) = sp + 16;
        R(7) = 1;
        R(8) = 0;
        BL(0x800BC378u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(24);
        BL(0x800BC380u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        R(0) = gm_u8(R(26) + 0);
        R(3) = R(21);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(28) + R(0));
        BL(0x800BC394u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(31, R(3));
        R(3) = R(25);
        R(6) = R(20);
        gm_set_u32(sp + 12, R(30));
        R(4) = sp + 12;
        R(5) = sp + 8;
        R(7) = 0;
        R(8) = 1;
        BL(0x800BC3BCu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
        gm_set_u32(sp + 20, R(31));
        R(3) = R(25);
        R(4) = R(24);
        R(5) = sp + 20;
        R(6) = 0;
        R(7) = 1;
        BL(0x800BC3D8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        R(12) = gm_u32(R(24) + 0);
        R(3) = R(24);
        R(4) = R(25);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x800BC3F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        ctx->f[1].u = ctx->f[30].u;
        R(3) = R(25);
        R(4) = 0;
        BL(0x800BC400u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        NV_R(24, (R(24) + 64));
        NV_R(27, (R(27) + 4));
        cr_cmp_u(ctx, 0, R(24), R(23));
        NV_R(26, (R(26) + 1));
        NV_R(25, (R(25) + 44));
        NV_R(29, (R(29) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    ctx->f[1].u = ctx->f[29].u;
    STFS(R(19) + 192, 31);
    LFS(2, R(22) + 12);
    R(3) = R(19);
    BL(0x800BC430u, hle_fn_800BC5A0);
    R(11) = sp + 80;
}

/* 0x800BC460: (by use) */
static void lf_800bc460(GM_CTX) {
    I2_FN(0x800BC460u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, (R(3) + 204));
    NV_R(30, (R(3) + 336));
    for (;;) {
        ctx->f[1].u = ctx->f[31].u;
        R(3) = R(31);
        R(4) = 0;
        BL(0x800BC494u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        NV_R(31, (R(31) + 44));
        if (CMPU(R(31), R(30)) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x800BC4C0: (by use) */
static void lf_800bc4c0(GM_CTX) {
    I2_FN(0x800BC4C0u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(30, 0);
    NV_R(31, gm_u32(R(3) + 68));
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 28688;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x800BC514u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = sp + 64;
    if (!(CR_BIT(ctx, 2))) {
        R(4) = R(31);
    } else {
        R(4) = 0;
    }
    R(5) = 0;
    BL(0x800BC540u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 64;
    R(4) = 0;
    BL(0x800BC54Cu, hle_fn_8025C470);
    LFS(2, R(2) - 26952);
    ctx->f[1].u = ctx->f[31].u;
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    ctx->f[3].u = ctx->f[2].u;
    BL(0x800BC564u, hle_PSMTXScale);
    R(3) = sp + 12;
    R(5) = sp + 16;
    R(4) = 0;
    BL(0x800BC574u, hle_fn_8023CFA0);
}

/* 0x800BC5A0: (by use) */
static void lf_800bc5a0(GM_CTX) {
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d / ctx->f[2].d);
    LFS(5, R(3) + 192);
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[5].d * ctx->f[4].d);
    ctx->f[1].u = ctx->f[4].u;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    STFS(R(3) + 196, 3);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d * ctx->f[0].d);
    STFS(R(3) + 200, 0);
    hle_fn_800BC4C0(ctx, base);
}

/* 0x800BC5D0: (by use) */
static void lf_800bc5d0(GM_CTX) {
    I2_FN(0x800BC5D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(24, R(3));
    NV_R(27, R(6));
    NV_R(30, 0x802F0000u);
    ctx->f[31].u = ctx->f[2].u;
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(31, R(27));
    NV_R(29, R(24));
    NV_R(30, (R(30) + 3424));
    NV_R(28, (R(3) + 192));
    for (;;) {
        R(4) = gm_u32(R(31) + 0);
        R(3) = R(26);
        BL(0x800BC62Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29);
        R(6) = gm_u32(R(30) + 0);
        R(5) = R(25);
        R(4) = sp + 8;
        R(7) = 1;
        R(8) = 0;
        BL(0x800BC64Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(29);
        BL(0x800BC654u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(29, (R(29) + 64));
        NV_R(30, (R(30) + 4));
        cr_cmp_u(ctx, 0, R(29), R(28));
        NV_R(31, (R(31) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    ctx->f[1].u = ctx->f[30].u;
    STFS(R(24) + 192, 31);
    LFS(2, R(27) + 12);
    R(3) = R(24);
    BL(0x800BC67Cu, hle_fn_800BC5A0);
    R(11) = sp + 48;
}

/* 0x800BC6B0: the symbol drawWithMatrix__21SomethingAboutShroomsFfP4mMtx */
static void lf_drawWithMatrix(GM_CTX) {
    I2_FN(0x800BC6B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    ctx->f[29].u = ctx->f[1].u;
    LFS(30, R(3) + 200);
    LFS(31, R(3) + 192);
    NV_R(30, R(3));
    NV_R(27, gm_u32(R(4) + 0));
    ctx->f[1].u = ctx->f[30].u;
    NV_R(29, gm_u32(R(4) + 4));
    ctx->f[2].u = ctx->f[29].u;
    NV_R(28, gm_u32(R(4) + 8));
    NV_R(31, R(4));
    R(12) = gm_u32(R(4) + 12);
    R(3) = sp + 104;
    R(11) = gm_u32(R(4) + 16);
    R(10) = gm_u32(R(4) + 20);
    R(9) = gm_u32(R(4) + 24);
    R(8) = gm_u32(R(4) + 28);
    R(7) = gm_u32(R(4) + 32);
    R(6) = gm_u32(R(4) + 36);
    R(5) = gm_u32(R(4) + 40);
    R(0) = gm_u32(R(4) + 44);
    gm_set_u32(sp + 248, R(27));
    LFS(3, R(2) - 26948);
    gm_set_u32(sp + 252, R(29));
    gm_set_u32(sp + 256, R(28));
    gm_set_u32(sp + 260, R(12));
    gm_set_u32(sp + 264, R(11));
    gm_set_u32(sp + 268, R(10));
    gm_set_u32(sp + 272, R(9));
    gm_set_u32(sp + 276, R(8));
    gm_set_u32(sp + 280, R(7));
    gm_set_u32(sp + 284, R(6));
    gm_set_u32(sp + 288, R(5));
    gm_set_u32(sp + 292, R(0));
    BL(0x800BC764u, hle_PSMTXTrans);
    R(3) = sp + 248;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x800BC774u, hle_PSMTXConcat);
    R(3) = R(30);
    R(4) = sp + 248;
    BL(0x800BC780u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30);
    ctx->f[2].u = ctx->f[31].u;
    ctx->f[3].u = ctx->f[31].u;
    BL(0x800BC794u, hle_setScale__Q23m3d5mdl_cFfff);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800BC7A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(2) - 26948);
    NV_R(29, R(27));
    NV_R(28, gm_u32(R(31) + 4));
    ctx->f[2].u = ctx->f[29].u;
    R(12) = gm_u32(R(31) + 8);
    ctx->f[3].u = ctx->f[1].u;
    R(11) = gm_u32(R(31) + 12);
    R(3) = sp + 56;
    R(10) = gm_u32(R(31) + 16);
    R(9) = gm_u32(R(31) + 20);
    R(8) = gm_u32(R(31) + 24);
    R(7) = gm_u32(R(31) + 28);
    R(6) = gm_u32(R(31) + 32);
    R(5) = gm_u32(R(31) + 36);
    R(4) = gm_u32(R(31) + 40);
    R(0) = gm_u32(R(31) + 44);
    gm_set_u32(sp + 200, R(29));
    gm_set_u32(sp + 204, R(28));
    gm_set_u32(sp + 208, R(12));
    gm_set_u32(sp + 212, R(11));
    gm_set_u32(sp + 216, R(10));
    gm_set_u32(sp + 220, R(9));
    gm_set_u32(sp + 224, R(8));
    gm_set_u32(sp + 228, R(7));
    gm_set_u32(sp + 232, R(6));
    gm_set_u32(sp + 236, R(5));
    gm_set_u32(sp + 240, R(4));
    gm_set_u32(sp + 244, R(0));
    BL(0x800BC81Cu, hle_PSMTXTrans);
    R(3) = sp + 200;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x800BC82Cu, hle_PSMTXConcat);
    R(3) = R(30) + 64;
    R(4) = sp + 200;
    BL(0x800BC838u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    ctx->f[2].u = ctx->f[31].u;
    LFS(1, R(30) + 196);
    ctx->f[3].u = ctx->f[31].u;
    R(3) = R(30) + 64;
    BL(0x800BC84Cu, hle_setScale__Q23m3d5mdl_cFfff);
    R(12) = gm_u32(R(30) + 64);
    R(3) = R(30) + 64;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800BC860u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, gm_u32(R(31) + 4));
    ctx->f[2].u = ctx->f[29].u;
    R(12) = gm_u32(R(31) + 8);
    NV_R(28, R(27));
    R(11) = gm_u32(R(31) + 12);
    ctx->f[1].u = ctx->f[30].u ^ 0x8000000000000000ull;
    R(10) = gm_u32(R(31) + 16);
    R(9) = gm_u32(R(31) + 20);
    R(3) = sp + 8;
    R(8) = gm_u32(R(31) + 24);
    R(7) = gm_u32(R(31) + 28);
    R(6) = gm_u32(R(31) + 32);
    R(5) = gm_u32(R(31) + 36);
    R(4) = gm_u32(R(31) + 40);
    R(0) = gm_u32(R(31) + 44);
    gm_set_u32(sp + 152, R(28));
    LFS(3, R(2) - 26948);
    gm_set_u32(sp + 156, R(29));
    gm_set_u32(sp + 160, R(12));
    gm_set_u32(sp + 164, R(11));
    gm_set_u32(sp + 168, R(10));
    gm_set_u32(sp + 172, R(9));
    gm_set_u32(sp + 176, R(8));
    gm_set_u32(sp + 180, R(7));
    gm_set_u32(sp + 184, R(6));
    gm_set_u32(sp + 188, R(5));
    gm_set_u32(sp + 192, R(4));
    gm_set_u32(sp + 196, R(0));
    BL(0x800BC8D4u, hle_PSMTXTrans);
    R(3) = sp + 152;
    R(4) = sp + 8;
    R(5) = R(3);
    BL(0x800BC8E4u, hle_PSMTXConcat);
    R(3) = R(30) + 128;
    R(4) = sp + 152;
    BL(0x800BC8F0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30) + 128;
    ctx->f[2].u = ctx->f[31].u;
    ctx->f[3].u = ctx->f[31].u;
    BL(0x800BC904u, hle_setScale__Q23m3d5mdl_cFfff);
    R(12) = gm_u32(R(30) + 128);
    R(3) = R(30) + 128;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800BC918u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 320;
}

/* 0x800BC950: (by use) */
static void lf_800bc950(GM_CTX) {
    I2_FN(0x800BC950u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, 0x80310000u);
    NV_R(31, (R(31) + 23568));
    NV_R(30, R(5));
    R(5) = R(31) + 72;
    NV_R(29, R(4));
    R(4) = R(31) + 100;
    NV_R(28, R(3));
    R(6) = gm_u32(R(13) - 22088);
    R(3) = R(6) + 4;
    BL(0x800BC9ACu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 0, R(3));
    R(3) = R(28);
    R(4) = R(31) + 120;
    BL(0x800BC9BCu, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(7) = R(29);
    R(3) = R(28) + 4;
    R(4) = sp + 8;
    R(5) = 128;
    R(6) = (uint32_t)-1;
    BL(0x800BC9D8u, hle_fn_8000D7E0);
    ctx->f[1].u = ctx->f[30].u;
    R(6) = 0x802F0000u;
    LFS(2, R(2) - 26944);
    R(4) = R(29);
    R(5) = R(28);
    R(3) = R(28) + 3376;
    R(6) = R(6) + 3440;
    BL(0x800BC9F8u, hle_fn_800BC5D0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28);
    R(4) = R(30);
    BL(0x800BCA08u, hle_fn_800BCA40);
}

/* 0x800BCA40: (by use) */
static void lf_800bca40(GM_CTX) {
    LFS(0, R(2) - 26940);
    gm_set_u16(R(3) + 3584, R(4));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    STFS(R(3) + 3580, 0);
    R(3) = R(3) + 4;
    hle_fn_8000D820(ctx, base);
}

/* 0x800BCA60: (by use) */
static void lf_800bca60(GM_CTX) {
    I2_FN(0x800BCA60u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    NV_R(31, R(6));
    LFS(3, R(4) + 8);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(30);
    BL(0x800BCAA0u, hle_PSMTXTrans);
    LFS(1, R(2) - 26944);
    R(3) = sp + 64;
    ctx->f[2].u = ctx->f[1].u;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x800BCAB4u, hle_PSMTXScale);
    R(3) = R(30);
    R(5) = R(30);
    R(4) = sp + 64;
    BL(0x800BCAC4u, hle_PSMTXConcat);
    R(4) = R(30);
    R(3) = R(28) + 4;
    BL(0x800BCAD0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(12) = gm_u32(R(28) + 4);
    R(3) = R(28) + 4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800BCAE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(29) + 0);
    R(3) = R(30);
    LFS(2, R(29) + 4);
    LFS(3, R(29) + 8);
    BL(0x800BCAF8u, hle_PSMTXTrans);
    R(0) = (uint32_t)(int16_t)gm_u16(R(28) + 3584);
    R(3) = R(30);
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x800BCB0Cu, hle_applyRotationZ__4mMtxFPs);
    LFS(1, R(2) - 26936);
    R(3) = sp + 16;
    LFS(2, R(28) + 3580);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x800BCB20u, hle_PSMTXTrans);
    R(3) = R(30);
    R(5) = R(30);
    R(4) = sp + 16;
    BL(0x800BCB30u, hle_PSMTXConcat);
    gm_set_u16(sp + 8, R(31));
    R(3) = R(30);
    R(4) = sp + 8;
    BL(0x800BCB40u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(2) - 26936);
    R(4) = R(30);
    R(3) = R(28) + 3376;
    BL(0x800BCB50u, hle_drawWithMatrix__21SomethingAboutShroomsFfP4mMtx);
}

/* 0x800BCB70: (by use) */
static void lf_800bcb70(GM_CTX) {
    { uint32_t ea_ = R(3) + 4; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800BCB80: (by use) */
static void lf_800bcb80(GM_CTX) {
    I2_FN(0x800BCB80u);
    NV_R(28, R(3));
    BL(0x800BCBA4u, hle_fn_800D2DD0);
    R(3) = 0x80310000u;
    NV_R(29, 0x80330000u);
    NV_R(30, 0);
    gm_set_u32(R(28) + 2088, R(30));
    R(3) = R(3) + 24296;
    NV_R(29, (R(29) - 27176));
    gm_set_u32(R(28) + 0, R(3));
    R(3) = R(28) + 2096;
    gm_set_u32(R(28) + 2084, R(29));
    gm_set_u32(R(28) + 2092, R(30));
    BL(0x800BCBD0u, hle___ct__12mAllocator_cFv);
    NV_R(31, 0x80330000u);
    gm_set_u32(R(28) + 2124, R(30));
    NV_R(31, (R(31) - 27320));
    R(3) = R(28) + 2140;
    gm_set_u32(R(28) + 2084, R(31));
    gm_set_u32(R(28) + 2128, R(29));
    gm_set_u32(R(28) + 2132, R(30));
    gm_set_u32(R(28) + 2136, R(30));
    BL(0x800BCBF4u, hle___ct__12mAllocator_cFv);
    R(4) = 0x802F0000u;
    R(0) = 15;
    R(4) = R(4) + 3456;
    gm_set_u32(R(28) + 2128, R(31));
    R(3) = R(28);
    gm_set_u32(R(28) + 2168, R(30));
    gm_set_u32(R(28) + 1912, R(4));
    gm_set_u32(R(28) + 1916, R(0));
}

/* 0x800BCC40: (by use) */
static void lf_800bcc40(GM_CTX) {
    I2_FN(0x800BCC40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 2128;
        BL(0x800BCC70u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 2084;
        R(4) = (uint32_t)-1;
        BL(0x800BCC7Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x800BCC88u, hle_fn_800D30E0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800BCC98u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800BCCC0: (by use) */
static void lf_800bccc0(GM_CTX) {
    hle_fn_800D3280(ctx, base);
}

/* 0x800BCCD0: (by use) */
static void lf_800bccd0(GM_CTX) {
    I2_FN(0x800BCCD0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80310000u);
    NV_R(30, (R(30) + 23704));
    NV_R(29, R(3));
    BL(0x800BCCF8u, hle_fn_800D3380);
    R(3) = R(29) + 524;
    R(4) = R(13) - 31392;
    BL(0x800BCD04u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = gm_u32(R(29) + 1912);
    NV_R(31, R(3));
    R(3) = R(29) + 524;
    R(4) = gm_u32(R(4) + 24);
    BL(0x800BCD18u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 52, R(3));
    R(3) = R(29) + 1728;
    R(4) = sp + 52;
    R(5) = sp + 48;
    gm_set_u32(sp + 48, R(31));
    R(6) = R(29) + 4;
    R(7) = 0;
    R(8) = 2;
    BL(0x800BCD3Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(4) = gm_u32(R(29) + 1912);
    R(3) = R(29) + 524;
    R(4) = gm_u32(R(4) + 8);
    BL(0x800BCD4Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    R(3) = R(29) + 524;
    R(4) = R(30) + 208;
    BL(0x800BCD5Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    R(3) = R(29) + 1640;
    R(4) = sp + 44;
    R(5) = sp + 40;
    gm_set_u32(sp + 44, R(31));
    R(6) = R(29) + 4;
    R(7) = 0;
    R(8) = 1;
    BL(0x800BCD80u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 524;
    R(4) = R(13) - 31392;
    BL(0x800BCD8Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = gm_u32(R(29) + 1912);
    NV_R(31, R(3));
    R(3) = R(29) + 524;
    R(4) = gm_u32(R(4) + 32);
    BL(0x800BCDA0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(29) + 1772;
    R(4) = sp + 36;
    R(5) = sp + 32;
    gm_set_u32(sp + 32, R(31));
    R(6) = R(29) + 4;
    R(7) = 0;
    R(8) = 2;
    BL(0x800BCDC4u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(4) = gm_u32(R(29) + 1912);
    R(3) = R(29) + 524;
    R(4) = gm_u32(R(4) + 16);
    BL(0x800BCDD4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    R(3) = R(29) + 524;
    R(4) = R(30) + 220;
    BL(0x800BCDE4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(29) + 2084;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(31));
    R(6) = R(29) + 4;
    R(7) = 0;
    R(8) = 1;
    BL(0x800BCE08u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 524;
    R(4) = R(13) - 31392;
    BL(0x800BCE14u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = gm_u32(R(29) + 1912);
    NV_R(31, R(3));
    R(3) = R(29) + 524;
    R(4) = gm_u32(R(4) + 36);
    BL(0x800BCE28u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1816;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 16, R(31));
    R(6) = R(29) + 4;
    R(7) = 0;
    R(8) = 2;
    BL(0x800BCE4Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(4) = gm_u32(R(29) + 1912);
    R(3) = R(29) + 524;
    R(4) = gm_u32(R(4) + 20);
    BL(0x800BCE5Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    R(3) = R(29) + 524;
    R(4) = R(30) + 232;
    BL(0x800BCE6Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 2128;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 4;
    R(7) = 0;
    R(8) = 1;
    BL(0x800BCE90u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
}

/* 0x800BCEB0: (by use) */
static void lf_800bceb0(GM_CTX) {
    hle_fn_800D36E0(ctx, base);
}

/* 0x800BCEC0: (by use) */
static void lf_800bcec0(GM_CTX) {
    hle_fn_800D38A0(ctx, base);
}

/* 0x800BCED0: (by use) */
static void lf_800bced0(GM_CTX) {
    hle_fn_800D3A30(ctx, base);
}

/* ---- the addresses the functions below use (names from the symbols; constants by value) */
#define D_80315D20                  0x80315D20u /* (data, by use) */
#define D_80315D58                  0x80315D58u /* (data, by use) */
#define F_0                         0x8042C750u /* 0f (.sdata2, r2 -26928) */
#define F_1                         0x8042C754u /* 1f (.sdata2, r2 -26924) */
#define F_2                         0x8042C760u /* 2f (.sdata2, r2 -26912) */
#define F_3                         0x8042C758u /* 3f (.sdata2, r2 -26920) */
#define F_6                         0x8042C75Cu /* 6f (.sdata2, r2 -26916) */

/* 0x800BCEE0: (by use) the Toads' model (the class at 0x800BCB80): its colour type - the head's and the body's texture-pattern animations by the type and the colour */
static void lm_bcee0(GM_CTX) {
    I2_FN(0x800BCEE0u);
    gptr sp = gm_frame_sp;
    LFS(31, F_0);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1904);
    gm_set_u8(R(3) + 339, R(4));
    if (CMPS(R(5), 2) == 0 || CMPS(R(5), 3) == 0) {
        R(0) = gm_u8(R(3) + 337);
        if (CMPU(R(0), 0x3u) == 0) {
            LFS(31, F_1);
        }
    } else {
        R(0) = gm_u8(R(3) + 337);
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 3) == 0) {
                LFS(31, F_3);
            } else if (CMPS(R(0), 4) == 0) {
                LFS(31, F_6);
            }
        }
        if (CMPU(R(4), 0x1u) == 0) {
            LFS(0, F_1);
            FS(31, F(31) + F(0));
        } else if (CMPU(R(4), 0x2u) == 0) {
            LFS(0, F_2);
            FS(31, F(31) + F(0));
        }
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = D_80315D20;
    R(3) = R(3) + 524;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800BCF9Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(31);
    BL(0x800BCFA8u, hle_fn_800D3CB0);
    R(0) = gm_u32(R(31) + 1904);
    R(5) = sp + 12;
    R(6) = 0;
    R(7) = 4;
    R(0) = rotl32(R(0), 7) & 0xFFFFFF80u;
    R(4) = R(31) + R(0);
    R(4) = R(4) + 1192;
    BL(0x800BCFC8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(31);
    BL(0x800BCFD0u, hle_fn_800D3CB0);
    LFS(1, F_0);
    R(4) = 0;
    BL(0x800BCFDCu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(31);
    BL(0x800BCFE4u, hle_fn_800D3CB0);
    FU(1) = FU(31);
    R(4) = 0;
    BL(0x800BCFF0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = gm_u32(R(31) + 1904);
    R(3) = R(31);
    R(0) = rotl32(R(0), 7) & 0xFFFFFF80u;
    R(4) = R(31) + R(0);
    NV_R(30, R(4) + 1192);
    BL(0x800BD008u, hle_fn_800D3CB0);
    R(12) = gm_u32(R(30));
    R(4) = R(3);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x800BD020u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1904);
    R(4) = D_80315D58;
    R(3) = R(31) + 524;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800BD03Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800BD054u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x800BD060u, hle_fn_800BD1E0);
    R(4) = R(30);
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 4;
    BL(0x800BD074u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(31);
    BL(0x800BD07Cu, hle_fn_800BD1E0);
    LFS(1, F_0);
    R(4) = 0;
    BL(0x800BD088u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(31);
    BL(0x800BD090u, hle_fn_800BD1E0);
    FU(1) = FU(31);
    R(4) = 0;
    BL(0x800BD09Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(31);
    BL(0x800BD0A4u, hle_fn_800BD1E0);
    R(12) = gm_u32(R(31));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800BD0BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3));
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x800BD0D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800BD0F0: (by use) */
static void lf_800bd0f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1904);
    R(0) = rotl32(R(0), 7) & 0xFFFFFF80u;
    R(3) = R(3) + R(0);
    R(3) = R(3) + 1128;
}

/* 0x800BD110: (by use) */
static void lf_800bd110(GM_CTX) {
    I2_FN(0x800BD110u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    R(0) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(4), 4) == 0) {
            R(4) = 0x80310000u;
            R(3) = sp + 16;
            R(4) = R(4) + 23968;
            R(5) = 32;
            BL(0x800BD174u, hle_strncpy);
            R(0) = 1;
        }
    } else {
        R(4) = 0x80310000u;
        R(3) = sp + 16;
        R(4) = R(4) + 23948;
        R(5) = 32;
        BL(0x800BD158u, hle_strncpy);
        R(0) = 1;
    }
    if (CMPS(R(0), 0) != 0) {
        gm_set_u32(R(30) + 368, R(31));
        R(3) = R(30) + 524;
        R(4) = sp + 16;
        BL(0x800BD190u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30);
        LFS(1, R(2) - 26924);
        R(4) = sp + 8;
        LFS(2, R(2) - 26928);
        R(5) = 1;
        BL(0x800BD1ACu, hle_fn_800D3B20);
    } else {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x800BD1BCu, hle_fn_800D3BF0);
    }
}

/* 0x800BD1E0: (by use) */
static void lf_800bd1e0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1904);
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(3) + 2084;
    } else {
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(3) + 2128;
        } else {
            R(3) = R(3) + 1640;
        }
    }
}

/* 0x800BD210: (by use) */
static void lf_800bd210(GM_CTX) {
    I2_FN(0x800BD210u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 1904);
    NV_R(31, 0x80310000u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(31, (R(31) + 23704));
    NV_R(30, 0);
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) != 0) {
            if (CMPS(R(4), 117) != 0) {
                if (CMPS(R(4), 92) == 0) {
                    R(3) = sp + 8;
                    R(4) = R(31) + 312;
                    R(5) = 32;
                    BL(0x800BD2A8u, hle_strncpy);
                    NV_R(30, 1);
                }
            } else {
                R(3) = sp + 8;
                R(4) = R(31) + 296;
                R(5) = 32;
                BL(0x800BD290u, hle_strncpy);
                NV_R(30, 1);
            }
        } else {
            R(3) = sp + 8;
            R(4) = R(31) + 284;
            R(5) = 32;
            BL(0x800BD278u, hle_strncpy);
            NV_R(30, 1);
        }
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(26) + 532;
            R(4) = sp + 8;
            BL(0x800BD2C0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            gm_set_u32(R(28) + 0, R(3));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(26) + 352);
                R(0) = R(0) | 0xC00000u;
                gm_set_u32(R(26) + 352, R(0));
            }
            R(0) = gm_u32(R(26) + 356);
            R(3) = 1;
            R(0) = R(0) | 0xC00000u;
            gm_set_u32(R(26) + 356, R(0));
        } else {
            R(3) = R(26);
            R(4) = R(27);
            R(5) = R(28);
            R(6) = R(29);
            BL(0x800BD300u, hle_fn_800D3EF0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
            } else {
                if (CMPS(R(27), 51) != 0) {
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(27), 21) != 0) {
                            if (CR_BIT(ctx, 0)) {
                                if (CMPS(R(27), 11) != 0) {
                                    if (CR_BIT(ctx, 0)) {
                                        if (CMPS(R(27), 0) == 0) {
                                            R(3) = sp + 8;
                                            R(4) = R(13) - 31384;
                                            R(5) = 32;
                                            BL(0x800BD3C8u, hle_strncpy);
                                            NV_R(30, 1);
                                        }
                                    } else {
                                        if (CMPS(R(27), 20) >= 0) {
                                            R(3) = sp + 8;
                                            R(4) = R(31) + 348;
                                            R(5) = 32;
                                            BL(0x800BD3F8u, hle_strncpy);
                                            NV_R(30, 1);
                                        }
                                    }
                                } else {
                                    R(3) = sp + 8;
                                    R(4) = R(31) + 332;
                                    R(5) = 32;
                                    BL(0x800BD3E0u, hle_strncpy);
                                    NV_R(30, 1);
                                }
                            } else {
                                if (CMPS(R(27), 48) != 0) {
                                    if (CR_BIT(ctx, 0)) {
                                        if (CMPS(R(27), 47) >= 0) {
                                            R(3) = sp + 8;
                                            R(4) = R(31) + 376;
                                            R(5) = 32;
                                            BL(0x800BD428u, hle_strncpy);
                                            NV_R(30, 1);
                                        }
                                    } else {
                                        if (CMPS(R(27), 50) < 0) {
                                            R(3) = sp + 8;
                                            R(4) = R(31) + 412;
                                            R(5) = 32;
                                            BL(0x800BD458u, hle_strncpy);
                                            NV_R(30, 1);
                                        } else {
                                            R(3) = sp + 8;
                                            R(4) = R(31) + 432;
                                            R(5) = 32;
                                            BL(0x800BD470u, hle_strncpy);
                                            NV_R(30, 1);
                                        }
                                    }
                                } else {
                                    R(3) = sp + 8;
                                    R(4) = R(31) + 392;
                                    R(5) = 32;
                                    BL(0x800BD440u, hle_strncpy);
                                    NV_R(30, 1);
                                }
                            }
                        } else {
                            R(3) = sp + 8;
                            R(4) = R(31) + 360;
                            R(5) = 32;
                            BL(0x800BD410u, hle_strncpy);
                            NV_R(30, 1);
                        }
                    } else {
                        if (CMPS(R(27), 120) != 0) {
                            if (CR_BIT(ctx, 0)) {
                                if (CMPS(R(27), 117) != 0) {
                                    if (CR_BIT(ctx, 0)) {
                                        if (CMPS(R(27), 90) == 0) {
                                            R(3) = sp + 8;
                                            R(4) = R(31) + 472;
                                            R(5) = 32;
                                            BL(0x800BD4A0u, hle_strncpy);
                                            NV_R(30, 1);
                                        }
                                    }
                                } else {
                                    R(3) = sp + 8;
                                    R(4) = R(31) + 492;
                                    R(5) = 32;
                                    BL(0x800BD4B8u, hle_strncpy);
                                    NV_R(30, 1);
                                }
                            } else {
                                if (CMPS(R(27), 172) != 0) {
                                    if (CR_BIT(ctx, 0)) {
                                        if (CMPS(R(27), 171) >= 0) {
                                            R(3) = sp + 8;
                                            R(4) = R(31) + 520;
                                            R(5) = 32;
                                            BL(0x800BD4E8u, hle_strncpy);
                                            NV_R(30, 1);
                                        }
                                    } else {
                                        if (CMPS(R(27), 175) == 0) {
                                            R(3) = sp + 8;
                                            R(4) = R(31) + 552;
                                            R(5) = 32;
                                            BL(0x800BD518u, hle_strncpy);
                                            NV_R(30, 1);
                                        }
                                    }
                                } else {
                                    R(3) = sp + 8;
                                    R(4) = R(31) + 536;
                                    R(5) = 32;
                                    BL(0x800BD500u, hle_strncpy);
                                    NV_R(30, 1);
                                }
                            }
                        } else {
                            R(3) = sp + 8;
                            R(4) = R(31) + 508;
                            R(5) = 32;
                            BL(0x800BD4D0u, hle_strncpy);
                            NV_R(30, 1);
                        }
                    }
                } else {
                    R(3) = sp + 8;
                    R(4) = R(31) + 452;
                    R(5) = 32;
                    BL(0x800BD488u, hle_strncpy);
                    NV_R(30, 1);
                }
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(26) + 532;
                    R(4) = sp + 8;
                    BL(0x800BD530u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    gm_set_u32(R(28) + 0, R(3));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(26) + 352);
                        R(0) = R(0) | 0x400000u;
                        gm_set_u32(R(26) + 352, R(0));
                    }
                    R(0) = gm_u32(R(26) + 356);
                    R(3) = 1;
                    R(0) = R(0) | 0x400000u;
                    gm_set_u32(R(26) + 356, R(0));
                } else {
                    R(3) = 0;
                }
            }
        }
    } else {
        R(3) = R(26);
        R(4) = R(27);
        R(5) = R(28);
        R(6) = R(29);
        BL(0x800BD300u, hle_fn_800D3EF0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
        } else {
            if (CMPS(R(27), 51) != 0) {
                if (CR_BIT(ctx, 0)) {
                    if (CMPS(R(27), 21) != 0) {
                        if (CR_BIT(ctx, 0)) {
                            if (CMPS(R(27), 11) != 0) {
                                if (CR_BIT(ctx, 0)) {
                                    if (CMPS(R(27), 0) == 0) {
                                        R(3) = sp + 8;
                                        R(4) = R(13) - 31384;
                                        R(5) = 32;
                                        BL(0x800BD3C8u, hle_strncpy);
                                        NV_R(30, 1);
                                    }
                                } else {
                                    if (CMPS(R(27), 20) >= 0) {
                                        R(3) = sp + 8;
                                        R(4) = R(31) + 348;
                                        R(5) = 32;
                                        BL(0x800BD3F8u, hle_strncpy);
                                        NV_R(30, 1);
                                    }
                                }
                            } else {
                                R(3) = sp + 8;
                                R(4) = R(31) + 332;
                                R(5) = 32;
                                BL(0x800BD3E0u, hle_strncpy);
                                NV_R(30, 1);
                            }
                        } else {
                            if (CMPS(R(27), 48) != 0) {
                                if (CR_BIT(ctx, 0)) {
                                    if (CMPS(R(27), 47) >= 0) {
                                        R(3) = sp + 8;
                                        R(4) = R(31) + 376;
                                        R(5) = 32;
                                        BL(0x800BD428u, hle_strncpy);
                                        NV_R(30, 1);
                                    }
                                } else {
                                    if (CMPS(R(27), 50) < 0) {
                                        R(3) = sp + 8;
                                        R(4) = R(31) + 412;
                                        R(5) = 32;
                                        BL(0x800BD458u, hle_strncpy);
                                        NV_R(30, 1);
                                    } else {
                                        R(3) = sp + 8;
                                        R(4) = R(31) + 432;
                                        R(5) = 32;
                                        BL(0x800BD470u, hle_strncpy);
                                        NV_R(30, 1);
                                    }
                                }
                            } else {
                                R(3) = sp + 8;
                                R(4) = R(31) + 392;
                                R(5) = 32;
                                BL(0x800BD440u, hle_strncpy);
                                NV_R(30, 1);
                            }
                        }
                    } else {
                        R(3) = sp + 8;
                        R(4) = R(31) + 360;
                        R(5) = 32;
                        BL(0x800BD410u, hle_strncpy);
                        NV_R(30, 1);
                    }
                } else {
                    if (CMPS(R(27), 120) != 0) {
                        if (CR_BIT(ctx, 0)) {
                            if (CMPS(R(27), 117) != 0) {
                                if (CR_BIT(ctx, 0)) {
                                    if (CMPS(R(27), 90) == 0) {
                                        R(3) = sp + 8;
                                        R(4) = R(31) + 472;
                                        R(5) = 32;
                                        BL(0x800BD4A0u, hle_strncpy);
                                        NV_R(30, 1);
                                    }
                                }
                            } else {
                                R(3) = sp + 8;
                                R(4) = R(31) + 492;
                                R(5) = 32;
                                BL(0x800BD4B8u, hle_strncpy);
                                NV_R(30, 1);
                            }
                        } else {
                            if (CMPS(R(27), 172) != 0) {
                                if (CR_BIT(ctx, 0)) {
                                    if (CMPS(R(27), 171) >= 0) {
                                        R(3) = sp + 8;
                                        R(4) = R(31) + 520;
                                        R(5) = 32;
                                        BL(0x800BD4E8u, hle_strncpy);
                                        NV_R(30, 1);
                                    }
                                } else {
                                    if (CMPS(R(27), 175) == 0) {
                                        R(3) = sp + 8;
                                        R(4) = R(31) + 552;
                                        R(5) = 32;
                                        BL(0x800BD518u, hle_strncpy);
                                        NV_R(30, 1);
                                    }
                                }
                            } else {
                                R(3) = sp + 8;
                                R(4) = R(31) + 536;
                                R(5) = 32;
                                BL(0x800BD500u, hle_strncpy);
                                NV_R(30, 1);
                            }
                        }
                    } else {
                        R(3) = sp + 8;
                        R(4) = R(31) + 508;
                        R(5) = 32;
                        BL(0x800BD4D0u, hle_strncpy);
                        NV_R(30, 1);
                    }
                }
            } else {
                R(3) = sp + 8;
                R(4) = R(31) + 452;
                R(5) = 32;
                BL(0x800BD488u, hle_strncpy);
                NV_R(30, 1);
            }
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(26) + 532;
                R(4) = sp + 8;
                BL(0x800BD530u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                gm_set_u32(R(28) + 0, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(26) + 352);
                    R(0) = R(0) | 0x400000u;
                    gm_set_u32(R(26) + 352, R(0));
                }
                R(0) = gm_u32(R(26) + 356);
                R(3) = 1;
                R(0) = R(0) | 0x400000u;
                gm_set_u32(R(26) + 356, R(0));
            } else {
                R(3) = 0;
            }
        }
    }
    R(11) = sp + 64;
}

/* 0x800BD580: (by use) */
static void lf_800bd580(GM_CTX) {
    I2_FN(0x800BD580u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x800BD5A8u, hle_fn_800D3CE0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        if (CMPS(R(30), 95) == 0) {
            R(4) = 0x80310000u;
            R(3) = R(29) + 532;
            R(4) = R(4) + 24272;
            BL(0x800BD5D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(R(31) + 0, R(3));
            R(3) = 1;
            R(4) = gm_u32(R(29) + 352);
            R(0) = gm_u32(R(29) + 356);
            R(4) = R(4) | 0x400000u;
            gm_set_u32(R(29) + 352, R(4));
            R(0) = R(0) | 0x400000u;
            gm_set_u32(R(29) + 356, R(0));
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800BD620: (by use) */
static void lf_800bd620(GM_CTX) {
    R(6) = gm_u32(R(3) + 352);
    R(5) = 0x802F0000u;
    R(4) = gm_u32(R(3) + 1904);
    R(5) = R(5) + 3456;
    R(0) = R(6) & 0x800000u;
    if (CMPS(R(0), 0) != 0 || (R(0) = R(6) & 0x1000000u, CMPS(R(0), 0) != 0)) {
        R(4) = 0;
    }
    R(0) = R(6) & 0x400000u;
    if (CMPS(R(0), 0) != 0) {
        R(7) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + 72;
        LFS(1, R(4) + R(7));
    } else {
        R(7) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + 56;
        LFS(1, R(4) + R(7));
    }
    R(0) = R(6) & 0x8u;
    if (CMPS(R(0), 0) != 0 && (R(4) = R(5) + 88, R(0) = gm_u8(R(3) + 338), LFS(0, R(4) + R(7)), cr_cmp_u(ctx, 0, R(0), 0x3u), ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d), CR_BIT(ctx, 2))) {
        LFS(0, R(2) - 26908);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    }
}

/* 0x800BD6A0: (by use) */
static void lf_800bd6a0(GM_CTX) {
    I2_FN(0x800BD6A0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(5) + 0);
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    BL(0x800BD6BCu, hle_fn_800D4D80);
}

/* 0x800BD6D0: (by use) */
static void lf_800bd6d0(GM_CTX) {
}

/* 0x800BD6E0: the symbol dGeomDisable */
static void lf_dGeomDisable(GM_CTX) {
    R(0) = gm_u32(R(3) + 380);
    R(0) = R(0) & 0xFFFFFDFFu;
    gm_set_u32(R(3) + 380, R(0));
}

/* 0x800BD6F0: (by use) */
static void lf_800bd6f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 380);
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(3) + 380, R(0));
}

/* 0x800BD700: (by use) */
static void lf_800bd700(GM_CTX) {
}

/* 0x800BD710: (by use) */
static void lf_800bd710(GM_CTX) {
    R(0) = gm_u32(R(3) + 1904);
    R(4) = rotl32(R(4), 6) & 0x3FC0u;
    R(3) = R(3) + R(4);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(3) = R(3) + R(0);
    R(3) = R(3) + 1956;
}

/* 0x800BD730: (by use) */
static void lf_800bd730(GM_CTX) {
    STFS(R(3) + 1924, 1);
}

/* 0x800BD740: (by use) */
static void lf_800bd740(GM_CTX) {
    R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 1920);
}

/* 0x800BD750: (by use) */
static void lf_800bd750(GM_CTX) {
    gm_set_u16(R(3) + 1920, R(4));
}

/* 0x800BD760: (by use) */
static void lf_800bd760(GM_CTX) {
    R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 1922);
}

/* 0x800BD770: (by use) */
static void lf_800bd770(GM_CTX) {
    gm_set_u16(R(3) + 1922, R(4));
}

/* 0x800BD780: (by use) */
static void lf_800bd780(GM_CTX) {
    R(3) = R(3) + 528;
}

/* 0x800BD790: (by use) */
static void lf_800bd790(GM_CTX) {
    R(3) = gm_u32(R(3) + 1916);
}

/* 0x800BD7A0: (by use) */
static void lf_800bd7a0(GM_CTX) {
    I2_FN(0x800BD7A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
    LFS(3, R(2) - 26892);
    LFS(31, R(2) - 26888);
    NV_R(20, (uint32_t)((int32_t)R(4) * 48));
    R(6) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    STFS(sp + 16, 4);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[4].d);
    NV_R(21, (uint32_t)((int32_t)R(4) * 96));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[31].d);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    STFS(sp + 20, 2);
    NV_R(30, R(3));
    STFS(sp + 24, 3);
    NV_R(31, R(5));
    NV_R(26, R(3) + R(20));
    NV_R(25, (R(3) + 28));
    STFS(sp + 28, 1);
    NV_R(24, (R(3) + 24608));
    NV_R(23, R(3) + R(6));
    NV_R(22, R(3) + R(0));
    STFS(sp + 32, 2);
    NV_R(29, (R(3) + 0x10000u));
    NV_R(18, 0);
    NV_R(27, (uint32_t)-32768);
    STFS(sp + 36, 3);
    NV_R(28, 1);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    STFS(sp + 48, 3);
    STFS(sp + 52, 4);
    STFS(sp + 56, 0);
    STFS(sp + 60, 3);
    for (;;) {
        R(0) = gm_u32(R(29) - 27096);
        if (CMPS(R(18), R(0)) < 0) {
            GM_LOOP();
            LFS(0, sp + 16);
            R(3) = R(30) + 24604;
            STFS(R(26) + 24608, 0);
            R(4) = R(13) - 31376;
            LFS(0, sp + 20);
            STFS(R(26) + 24612, 0);
            LFS(0, sp + 24);
            STFS(R(26) + 24616, 0);
            LFS(0, sp + 28);
            STFS(R(26) + 24620, 0);
            LFS(0, sp + 32);
            STFS(R(26) + 24624, 0);
            LFS(0, sp + 36);
            STFS(R(26) + 24628, 0);
            LFS(0, sp + 40);
            STFS(R(26) + 24632, 0);
            LFS(0, sp + 44);
            STFS(R(26) + 24636, 0);
            LFS(0, sp + 48);
            STFS(R(26) + 24640, 0);
            LFS(0, sp + 52);
            STFS(R(26) + 24644, 0);
            LFS(0, sp + 56);
            STFS(R(26) + 24648, 0);
            LFS(0, sp + 60);
            STFS(R(26) + 24652, 0);
            BL(0x800BD8ACu, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            NV_R(19, R(25) + R(21));
            R(3) = R(19);
            R(7) = R(30);
            R(4) = sp + 8;
            R(5) = 128;
            R(6) = (uint32_t)-1;
            BL(0x800BD8CCu, hle_fn_8000AA70);
            R(3) = R(19);
            R(4) = R(24) + R(20);
            BL(0x800BD8D8u, hle_fn_8000AE50);
            LFS(0, sp + 16);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            LFS(2, sp + 28);
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[31].d);
            LFS(1, sp + 40);
            LFS(0, sp + 52);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[31].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[31].d);
            STFS(sp + 16, 3);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d);
            STFS(sp + 28, 2);
            STFS(sp + 40, 1);
            STFS(sp + 52, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = (R(23) + 0x10000u);
                gm_set_u16(R(3) - 28632, R(27));
            }
            R(3) = (R(22) + 0x10000u);
            NV_R(25, (R(25) + 1536));
            gm_set_u32(R(3) - 28120, R(28));
            NV_R(24, (R(24) + 768));
            NV_R(23, (R(23) + 32));
            NV_R(22, (R(22) + 64));
            NV_R(18, (R(18) + 1));
            NV_R(26, (R(26) + 768));
            continue;
        }
        break;
    }
    R(11) = sp + 128;
}

/* 0x800BD970: (by use) */
static void lf_800bd970(GM_CTX) {
    I2_FN(0x800BD970u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 208;
    R(6) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    LFS(7, R(2) - 26892);
    R(0) = R(6) + 1;
    R(7) = 0x802F0000u;
    ctx->f[8].u = ctx->f[1].u ^ 0x8000000000000000ull;
    R(8) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    LFS(6, R(2) - 26888);
    R(7) = R(7) + 3560;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(7) + R(8));
    ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[2].d - ctx->f[3].d);
    R(6) = (R(3) + 0x10000u);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[6].d + ctx->f[8].d);
    LFS(0, R(7) + R(0));
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d - ctx->f[6].d);
    R(0) = gm_u32(R(6) - 27088);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[8].d - ctx->f[6].d);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(sp + 80, 8);
    NV_R(15, R(3));
    NV_R(16, R(4));
    STFS(sp + 84, 2);
    NV_R(17, R(5));
    NV_R(14, rotl32(R(5), 2) & 0xFFFFFFFCu);
    NV_R(20, 0);
    STFS(sp + 88, 7);
    STFS(sp + 92, 5);
    STFS(sp + 96, 2);
    STFS(sp + 100, 7);
    STFS(sp + 104, 5);
    STFS(sp + 108, 4);
    STFS(sp + 112, 7);
    STFS(sp + 116, 8);
    STFS(sp + 120, 4);
    STFS(sp + 124, 7);
    STFS(sp + 32, 3);
    STFS(sp + 36, 9);
    STFS(sp + 40, 7);
    STFS(sp + 44, 8);
    STFS(sp + 48, 9);
    STFS(sp + 52, 7);
    STFS(sp + 56, 8);
    STFS(sp + 60, 6);
    STFS(sp + 64, 7);
    STFS(sp + 68, 3);
    STFS(sp + 72, 6);
    STFS(sp + 76, 7);
    if (!CR_BIT(ctx, 2) && CMPS(R(5), 2) != 0) {
        NV_R(18, (uint32_t)((int32_t)R(4) * 48));
        NV_R(19, (R(3) + 24608));
        ctx->f[0].d = frsp(ctx->f[8].d);
        R(4) = R(13) - 31376;
        STFS(R(19) + R(18), 3);
        R(5) = R(3) + R(18);
        R(3) = R(3) + 24604;
        STFS(R(5) + 24612, 9);
        STFS(R(5) + 24616, 7);
        STFS(R(5) + 24620, 0);
        STFS(R(5) + 24624, 9);
        STFS(R(5) + 24628, 7);
        STFS(R(5) + 24632, 0);
        STFS(R(5) + 24636, 6);
        STFS(R(5) + 24640, 7);
        STFS(R(5) + 24644, 3);
        STFS(R(5) + 24648, 6);
        STFS(R(5) + 24652, 7);
        BL(0x800BDAA4u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        R(0) = (uint32_t)((int32_t)R(16) * 96);
        gm_set_u32(sp + 24, R(3));
        R(7) = R(15);
        R(4) = sp + 24;
        R(3) = R(15) + R(0);
        R(5) = 128;
        NV_R(20, (R(3) + 28));
        R(6) = (uint32_t)-1;
        R(3) = R(20);
        BL(0x800BDACCu, hle_fn_8000AA70);
        R(3) = R(20);
        R(4) = R(19) + R(18);
        BL(0x800BDAD8u, hle_fn_8000AE50);
        R(4) = (R(15) + 0x10000u);
        R(0) = rotl32(R(16), 1) & 0xFFFFFFFEu;
        R(3) = R(4) + R(0);
        R(5) = 16384;
        R(0) = rotl32(R(16), 2) & 0xFFFFFFFCu;
        gm_set_u16(R(3) - 28632, R(5));
        R(3) = R(4) + R(0);
        NV_R(20, 1);
        R(0) = 1;
        gm_set_u32(R(3) - 28120, R(0));
    } else {
        R(3) = (R(3) + 0x10000u);
        R(0) = gm_u32(R(3) - 27096);
        if (CMPS(R(0), 1) == 0) {
            ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
            LFS(1, R(2) - 26892);
            LFS(3, R(2) - 26884);
            LFS(0, R(2) - 26888);
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[4].d);
            STFS(sp + 96, 2);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
            STFS(sp + 92, 3);
            STFS(sp + 100, 1);
            STFS(sp + 104, 3);
            STFS(sp + 108, 0);
            STFS(sp + 112, 1);
        }
    }
    R(3) = (uint32_t)((int32_t)R(20) * 768);
    NV_R(29, 0x80310000u);
    LFS(5, sp + 80);
    R(0) = rotl32(R(14), 2) & 0xFFFFFFFCu;
    LFS(4, sp + 84);
    NV_R(29, (R(29) + 24600));
    R(4) = R(15) + R(3);
    LFS(3, sp + 88);
    NV_R(22, (uint32_t)((int32_t)R(16) * 48));
    LFS(2, sp + 92);
    NV_R(18, (R(4) + 24608));
    LFS(1, sp + 96);
    LFS(0, sp + 100);
    R(3) = R(15) + 24604;
    STFS(R(18) + R(22), 5);
    R(4) = R(4) + R(22);
    LFS(5, sp + 104);
    STFS(R(4) + 24612, 4);
    LFS(4, sp + 108);
    STFS(R(4) + 24616, 3);
    LFS(3, sp + 112);
    STFS(R(4) + 24620, 2);
    LFS(2, sp + 116);
    STFS(R(4) + 24624, 1);
    LFS(1, sp + 120);
    STFS(R(4) + 24628, 0);
    LFS(0, sp + 124);
    STFS(R(4) + 24632, 5);
    STFS(R(4) + 24636, 4);
    STFS(R(4) + 24640, 3);
    STFS(R(4) + 24644, 2);
    STFS(R(4) + 24648, 1);
    STFS(R(4) + 24652, 0);
    R(4) = gm_u32(R(29) + R(0));
    BL(0x800BDBD0u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = (uint32_t)((int32_t)R(20) * 1536);
    gm_set_u32(sp + 20, R(3));
    R(7) = R(15);
    R(4) = sp + 20;
    NV_R(21, (uint32_t)((int32_t)R(16) * 96));
    R(5) = 128;
    R(0) = R(15) + R(0);
    R(6) = (uint32_t)-1;
    R(3) = R(0) + R(21);
    NV_R(19, (R(3) + 28));
    R(3) = R(19);
    BL(0x800BDC00u, hle_fn_8000AA70);
    R(3) = R(19);
    R(4) = R(18) + R(22);
    BL(0x800BDC0Cu, hle_fn_8000AE50);
    R(0) = rotl32(R(20), 6) & 0xFFFFFFC0u;
    R(4) = (R(15) + 0x10000u);
    NV_R(24, rotl32(R(16), 2) & 0xFFFFFFFCu);
    NV_R(30, 1);
    R(0) = R(4) + R(0);
    NV_R(20, (R(20) + 1));
    R(3) = R(0) + R(24);
    gm_set_u32(R(3) - 28120, R(30));
    R(8) = gm_u32(R(4) - 27096);
    if (CMPS(R(8), 2) > 0) {
        R(9) = (uint32_t)((int32_t)R(20) * 768);
        R(7) = R(15) + R(22);
        R(0) = R(14) + 1;
        LFS(31, R(2) - 26888);
        R(4) = rotl32(R(20), 6) & 0xFFFFFFC0u;
        R(6) = (uint32_t)((int32_t)R(20) * 1536);
        R(5) = R(15) + R(9);
        R(3) = R(15) + R(24);
        R(6) = R(15) + R(6);
        NV_R(19, (R(8) - 2));
        NV_R(28, R(9) + R(7));
        NV_R(26, (R(5) + 24608));
        NV_R(27, (R(6) + 28));
        NV_R(25, R(4) + R(3));
        NV_R(31, rotl32(R(0), 2) & 0xFFFFFFFCu);
        NV_R(18, 0);
        for (;;) {
            if (CMPS(R(18), R(19)) < 0) {
                GM_LOOP();
                LFS(0, sp + 80);
                cr_cmp_s(ctx, 0, (int32_t)R(17), 1);
                LFS(2, sp + 92);
                ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[0].d + ctx->f[31].d);
                LFS(1, sp + 104);
                LFS(0, sp + 116);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[31].d);
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[31].d);
                STFS(sp + 80, 5);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[31].d);
                STFS(sp + 92, 2);
                STFS(sp + 104, 4);
                STFS(sp + 116, 3);
                if (!(CR_BIT(ctx, 2))) {
                    STFS(R(28) + 24608, 5);
                    R(3) = R(15) + 24604;
                    LFS(0, sp + 84);
                    STFS(R(28) + 24612, 0);
                    LFS(0, sp + 88);
                    STFS(R(28) + 24616, 0);
                    LFS(0, sp + 96);
                    STFS(R(28) + 24620, 2);
                    LFS(1, sp + 100);
                    STFS(R(28) + 24624, 0);
                    LFS(0, sp + 108);
                    STFS(R(28) + 24628, 1);
                    LFS(2, sp + 112);
                    STFS(R(28) + 24632, 4);
                    LFS(1, sp + 120);
                    STFS(R(28) + 24636, 0);
                    LFS(0, sp + 124);
                    STFS(R(28) + 24640, 2);
                    STFS(R(28) + 24644, 3);
                    STFS(R(28) + 24648, 1);
                    STFS(R(28) + 24652, 0);
                    R(4) = gm_u32(R(29) + R(31));
                    BL(0x800BDD10u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
                    gm_set_u32(sp + 16, R(3));
                    NV_R(23, R(27) + R(21));
                    R(3) = R(23);
                    R(7) = R(15);
                    R(4) = sp + 16;
                    R(5) = 128;
                    R(6) = (uint32_t)-1;
                    BL(0x800BDD30u, hle_fn_8000AA70);
                    R(3) = R(23);
                    R(4) = R(26) + R(22);
                    BL(0x800BDD3Cu, hle_fn_8000AE50);
                    R(3) = (R(25) + 0x10000u);
                    NV_R(27, (R(27) + 1536));
                    gm_set_u32(R(3) - 28120, R(30));
                    NV_R(26, (R(26) + 768));
                    NV_R(25, (R(25) + 64));
                    NV_R(20, (R(20) + 1));
                    NV_R(28, (R(28) + 768));
                }
                NV_R(18, (R(18) + 1));
                continue;
            }
            break;
        }
    }
    R(3) = (R(15) + 0x10000u);
    R(0) = gm_u32(R(3) - 27096);
    if (CMPS(R(0), 1) == 0) {
        LFS(0, sp + 80);
        LFS(4, R(2) - 26880);
        LFS(2, sp + 92);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[4].d);
        LFS(1, sp + 104);
        LFS(0, sp + 116);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[4].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
        STFS(sp + 80, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[4].d);
        STFS(sp + 92, 2);
        STFS(sp + 104, 1);
        STFS(sp + 116, 0);
    } else {
        LFS(0, sp + 80);
        LFS(4, R(2) - 26888);
        LFS(2, sp + 92);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[4].d);
        LFS(1, sp + 104);
        LFS(0, sp + 116);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[4].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
        STFS(sp + 80, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[4].d);
        STFS(sp + 92, 2);
        STFS(sp + 104, 1);
        STFS(sp + 116, 0);
    }
    R(3) = (uint32_t)((int32_t)R(20) * 768);
    R(0) = R(14) + 2;
    R(4) = 0x80310000u;
    LFS(3, sp + 80);
    LFS(2, sp + 84);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(15) + R(3);
    LFS(1, sp + 88);
    NV_R(14, (R(3) + 24608));
    LFS(0, sp + 92);
    STFS(R(14) + R(22), 3);
    R(5) = R(3) + R(22);
    LFS(3, sp + 96);
    R(4) = R(4) + 24600;
    STFS(R(5) + 24612, 2);
    R(3) = R(15) + 24604;
    LFS(2, sp + 100);
    STFS(R(5) + 24616, 1);
    LFS(1, sp + 104);
    STFS(R(5) + 24620, 0);
    LFS(0, sp + 108);
    STFS(R(5) + 24624, 3);
    LFS(3, sp + 112);
    STFS(R(5) + 24628, 2);
    LFS(2, sp + 116);
    STFS(R(5) + 24632, 1);
    LFS(1, sp + 120);
    STFS(R(5) + 24636, 0);
    LFS(0, sp + 124);
    STFS(R(5) + 24640, 3);
    STFS(R(5) + 24644, 2);
    STFS(R(5) + 24648, 1);
    STFS(R(5) + 24652, 0);
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800BDE6Cu, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = (uint32_t)((int32_t)R(20) * 1536);
    gm_set_u32(sp + 12, R(3));
    R(7) = R(15);
    R(4) = sp + 12;
    R(0) = R(15) + R(0);
    R(5) = 128;
    R(3) = R(0) + R(21);
    R(6) = (uint32_t)-1;
    NV_R(18, (R(3) + 28));
    R(3) = R(18);
    BL(0x800BDE98u, hle_fn_8000AA70);
    R(3) = R(18);
    R(4) = R(14) + R(22);
    BL(0x800BDEA4u, hle_fn_8000AE50);
    R(4) = (R(15) + 0x10000u);
    R(0) = rotl32(R(20), 6) & 0xFFFFFFC0u;
    R(0) = R(4) + R(0);
    NV_R(14, 1);
    R(3) = R(0) + R(24);
    gm_set_u32(R(3) - 28120, R(14));
    R(0) = gm_u32(R(4) - 27088);
    R(0) = R(0) & 0x1u;
    if (CMPS(R(0), 0) != 0 && CMPS(R(17), 2) != 0) {
        R(0) = R(20) + 1;
        LFS(2, R(2) - 26888);
        R(0) = (uint32_t)((int32_t)R(0) * 768);
        LFS(0, sp + 80);
        LFS(1, sp + 92);
        R(3) = R(15) + 24604;
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d + ctx->f[0].d);
        LFS(0, sp + 104);
        R(4) = R(15) + R(0);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[0].d);
        NV_R(17, (R(4) + 24608));
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[1].d);
        R(5) = R(4) + R(22);
        STFS(R(17) + R(22), 5);
        LFS(0, sp + 36);
        STFS(R(5) + 24612, 0);
        R(4) = R(13) - 31376;
        LFS(0, sp + 40);
        STFS(R(5) + 24616, 0);
        LFS(0, sp + 48);
        STFS(R(5) + 24620, 4);
        LFS(1, sp + 116);
        STFS(R(5) + 24624, 0);
        LFS(0, sp + 52);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(R(5) + 24628, 0);
        LFS(1, sp + 60);
        STFS(R(5) + 24632, 3);
        LFS(0, sp + 64);
        STFS(R(5) + 24636, 1);
        LFS(1, sp + 72);
        STFS(R(5) + 24640, 0);
        LFS(0, sp + 76);
        STFS(R(5) + 24644, 2);
        STFS(R(5) + 24648, 1);
        STFS(sp + 32, 5);
        STFS(sp + 44, 4);
        STFS(sp + 56, 3);
        STFS(sp + 68, 2);
        STFS(R(5) + 24652, 0);
        BL(0x800BDF74u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        R(0) = R(20) + 1;
        gm_set_u32(sp + 8, R(3));
        R(0) = (uint32_t)((int32_t)R(0) * 1536);
        R(7) = R(15);
        R(4) = sp + 8;
        R(5) = 128;
        R(0) = R(15) + R(0);
        R(6) = (uint32_t)-1;
        R(3) = R(0) + R(21);
        NV_R(18, (R(3) + 28));
        R(3) = R(18);
        BL(0x800BDFA4u, hle_fn_8000AA70);
        R(3) = R(18);
        R(4) = R(17) + R(22);
        BL(0x800BDFB0u, hle_fn_8000AE50);
        R(5) = R(20) + 1;
        R(6) = (R(15) + 0x10000u);
        R(0) = rotl32(R(5), 5) & 0xFFFFFFE0u;
        R(3) = rotl32(R(16), 1) & 0xFFFFFFFEu;
        R(4) = R(6) + R(0);
        R(0) = rotl32(R(5), 6) & 0xFFFFFFC0u;
        R(3) = R(4) + R(3);
        R(4) = (uint32_t)-16384;
        R(0) = R(6) + R(0);
        gm_set_u16(R(3) - 28632, R(4));
        R(3) = R(0) + R(24);
        gm_set_u32(R(3) - 28120, R(14));
    }
    R(11) = sp + 208;
}

/* 0x800BE000: (by use) */
static void lf_800be000(GM_CTX) {
    I2_FN(0x800BE000u);
    gptr sp = gm_frame_sp;
    R(11) = 0;
    R(7) = 0;
    R(0) = 8;
    R(8) = 0;
    R(6) = 0;
    NV_R(31, R(3));
    ctx->ctr = R(0);
    for (;;) {
        R(9) = R(3) + R(7);
        R(10) = R(3) + R(8);
        R(5) = (R(9) + 0x10000u);
        R(7) = R(7) + 4;
        R(4) = (R(10) + 0x10000u);
        gm_set_u32(R(5) - 28120, R(6));
        R(9) = R(9) + 512;
        R(10) = R(10) + 256;
        gm_set_u16(R(4) - 28632, R(6));
        R(8) = R(8) + 2;
        R(11) = R(11) + 1;
        gm_set_u32(R(5) - 28056, R(6));
        gm_set_u16(R(4) - 28600, R(6));
        gm_set_u32(R(5) - 27992, R(6));
        gm_set_u16(R(4) - 28568, R(6));
        gm_set_u32(R(5) - 27928, R(6));
        gm_set_u16(R(4) - 28536, R(6));
        gm_set_u32(R(5) - 27864, R(6));
        gm_set_u16(R(4) - 28504, R(6));
        gm_set_u32(R(5) - 27800, R(6));
        gm_set_u16(R(4) - 28472, R(6));
        gm_set_u32(R(5) - 27736, R(6));
        gm_set_u16(R(4) - 28440, R(6));
        gm_set_u32(R(5) - 27672, R(6));
        R(5) = (R(9) + 0x10000u);
        R(9) = R(3) + R(7);
        R(7) = R(7) + 4;
        gm_set_u16(R(4) - 28408, R(6));
        R(4) = (R(10) + 0x10000u);
        R(10) = R(3) + R(8);
        R(8) = R(8) + 2;
        gm_set_u32(R(5) - 28120, R(6));
        gm_set_u16(R(4) - 28632, R(6));
        gm_set_u32(R(5) - 28056, R(6));
        gm_set_u16(R(4) - 28600, R(6));
        gm_set_u32(R(5) - 27992, R(6));
        gm_set_u16(R(4) - 28568, R(6));
        gm_set_u32(R(5) - 27928, R(6));
        gm_set_u16(R(4) - 28536, R(6));
        gm_set_u32(R(5) - 27864, R(6));
        gm_set_u16(R(4) - 28504, R(6));
        gm_set_u32(R(5) - 27800, R(6));
        gm_set_u16(R(4) - 28472, R(6));
        gm_set_u32(R(5) - 27736, R(6));
        gm_set_u16(R(4) - 28440, R(6));
        gm_set_u32(R(5) - 27672, R(6));
        R(5) = (R(9) + 0x10000u);
        R(9) = R(9) + 512;
        gm_set_u16(R(4) - 28408, R(6));
        R(4) = (R(10) + 0x10000u);
        R(10) = R(10) + 256;
        gm_set_u32(R(5) - 28120, R(6));
        gm_set_u16(R(4) - 28632, R(6));
        gm_set_u32(R(5) - 28056, R(6));
        gm_set_u16(R(4) - 28600, R(6));
        gm_set_u32(R(5) - 27992, R(6));
        gm_set_u16(R(4) - 28568, R(6));
        gm_set_u32(R(5) - 27928, R(6));
        gm_set_u16(R(4) - 28536, R(6));
        gm_set_u32(R(5) - 27864, R(6));
        gm_set_u16(R(4) - 28504, R(6));
        gm_set_u32(R(5) - 27800, R(6));
        gm_set_u16(R(4) - 28472, R(6));
        gm_set_u32(R(5) - 27736, R(6));
        gm_set_u16(R(4) - 28440, R(6));
        gm_set_u32(R(5) - 27672, R(6));
        R(5) = (R(9) + 0x10000u);
        gm_set_u16(R(4) - 28408, R(6));
        R(4) = (R(10) + 0x10000u);
        gm_set_u32(R(5) - 28120, R(6));
        gm_set_u16(R(4) - 28632, R(6));
        gm_set_u32(R(5) - 28056, R(6));
        gm_set_u16(R(4) - 28600, R(6));
        gm_set_u32(R(5) - 27992, R(6));
        gm_set_u16(R(4) - 28568, R(6));
        gm_set_u32(R(5) - 27928, R(6));
        gm_set_u16(R(4) - 28536, R(6));
        gm_set_u32(R(5) - 27864, R(6));
        gm_set_u16(R(4) - 28504, R(6));
        gm_set_u32(R(5) - 27800, R(6));
        gm_set_u16(R(4) - 28472, R(6));
        gm_set_u32(R(5) - 27736, R(6));
        gm_set_u16(R(4) - 28440, R(6));
        gm_set_u32(R(5) - 27672, R(6));
        gm_set_u16(R(4) - 28408, R(6));
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = (R(3) + 0x10000u);
    R(3) = 0x80310000u;
    R(0) = gm_u32(R(4) - 27084);
    R(5) = 0x80310000u;
    R(6) = gm_u32(R(13) - 22088);
    R(3) = R(3) + 24672;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(5) + 24728;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x800BE1D8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(6) = (R(31) + 0x10000u);
    R(4) = 0x43300000u;
    R(5) = gm_u32(R(6) - 27092);
    NV_R(30, 0);
    R(0) = gm_u32(R(6) - 27088);
    R(5) = rotl32(R(5), 4) & 0xFFFFFFF0u;
    gm_set_u32(sp + 8, R(4));
    R(4) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = R(2) - 26872; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(4));
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    LFS(0, R(2) - 26896);
    { uint32_t ea_ = sp + 8; ctx->f[1].u = ld64(base, ea_); }
    gm_set_u32(R(31) + 24604, R(3));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    LFS(30, R(2) - 26892);
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[0].d * ctx->f[1].d);
    if (!(CR_BIT(ctx, 2))) {
        LFS(0, R(2) - 26900);
        ctx->f[1].u = ctx->f[30].u;
        R(3) = R(31);
        R(4) = 0;
        ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[29].d + ctx->f[0].d);
        R(5) = 0;
        ctx->f[2].u = ctx->f[29].u;
        BL(0x800BE240u, hle_fn_800BD7A0);
        LFS(0, R(2) - 26900);
        NV_R(30, 1);
        ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[29].d - ctx->f[0].d);
    }
    ctx->f[1].u = ctx->f[30].u;
    R(3) = R(31);
    ctx->f[2].u = ctx->f[29].u;
    R(4) = R(30);
    R(5) = 0;
    BL(0x800BE264u, hle_fn_800BD970);
    R(3) = (R(31) + 0x10000u);
    LFS(31, R(2) - 26888);
    R(3) = gm_u32(R(3) - 27092);
    NV_R(30, (R(30) + 1));
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[29].d - ctx->f[31].d);
    if (CMPS(R(3), 1) > 0) {
        NV_R(29, (R(3) - 1));
        NV_R(28, 0);
        for (;;) {
            if (CMPS(R(28), R(29)) < 0) {
                GM_LOOP();
                ctx->f[1].u = ctx->f[30].u;
                R(3) = R(31);
                ctx->f[2].u = ctx->f[29].u;
                R(4) = R(30);
                R(5) = 1;
                BL(0x800BE2A4u, hle_fn_800BD970);
                ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[29].d - ctx->f[31].d);
                NV_R(30, (R(30) + 1));
                NV_R(28, (R(28) + 1));
                continue;
            }
            break;
        }
    }
    LFS(0, R(2) - 26880);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = R(31);
    R(4) = R(30);
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[29].d + ctx->f[0].d);
    R(5) = 2;
    ctx->f[2].u = ctx->f[29].u;
    BL(0x800BE2D8u, hle_fn_800BD970);
    R(3) = (R(31) + 0x10000u);
    R(0) = gm_u32(R(3) - 27088);
    R(0) = R(0) & 0x4u;
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(2) - 26900);
        ctx->f[1].u = ctx->f[30].u;
        R(3) = R(31);
        R(4) = R(30) + 1;
        ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[29].d - ctx->f[0].d);
        R(5) = 1;
        ctx->f[2].u = ctx->f[29].u;
        BL(0x800BE308u, hle_fn_800BD7A0);
    }
}

/* 0x800BE340: (by use) */
static void lf_800be340(GM_CTX) {
    I2_FN(0x800BE340u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x800BE36Cu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = R(31);
    BL(0x800BE374u, hle_fn_800BE000);
    R(3) = R(31);
    BL(0x800BE37Cu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x800BE390: (by use) */
static void lf_800be390(GM_CTX) {
    I2_FN(0x800BE390u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 272;
    R(5) = (R(3) + 0x10000u);
    LFS(2, R(4) + 8);
    LFS(3, R(4) + 4);
    NV_R(31, R(3));
    LFS(0, R(5) - 28636);
    NV_R(20, 0);
    LFS(4, R(4) + 0);
    NV_R(30, 0);
    LFS(1, R(5) - 28640);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    STFS(sp + 20, 2);
    NV_R(29, 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d + ctx->f[1].d);
    LFS(31, R(2) - 26900);
    STFS(sp + 16, 0);
    NV_R(28, 0);
    NV_R(27, 0);
    STFS(sp + 12, 1);
    for (;;) {
        NV_R(26, R(31) + R(30));
        NV_R(25, R(31) + R(29));
        NV_R(24, R(31) + R(28));
        NV_R(23, (R(31) + 28));
        NV_R(22, (R(31) + 24608));
        NV_R(19, 0);
        for (;;) {
            R(3) = (R(26) + 0x10000u);
            R(0) = gm_u32(R(3) - 28120);
            if (CMPS(R(0), 0) != 0) {
                LFS(1, sp + 12);
                R(3) = sp + 168;
                LFS(2, sp + 16);
                LFS(3, sp + 20);
                BL(0x800BE430u, hle_PSMTXTrans);
                LFS(1, R(2) - 26904);
                R(3) = sp + 120;
                ctx->f[2].u = ctx->f[1].u;
                ctx->f[3].u = ctx->f[1].u;
                BL(0x800BE444u, hle_PSMTXScale);
                R(3) = sp + 168;
                R(4) = sp + 120;
                R(5) = R(3);
                BL(0x800BE454u, hle_PSMTXConcat);
                LFS(1, R(25) + 24612);
                R(3) = sp + 72;
                LFS(0, R(25) + 24608);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[31].d);
                LFS(3, R(2) - 26892);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[0].d);
                BL(0x800BE470u, hle_PSMTXTrans);
                R(3) = sp + 168;
                R(4) = sp + 72;
                R(5) = R(3);
                BL(0x800BE480u, hle_PSMTXConcat);
                R(4) = (R(24) + 0x10000u);
                R(3) = sp + 168;
                R(0) = (uint32_t)(int16_t)gm_u16(R(4) - 28632);
                R(4) = sp + 8;
                gm_set_u16(sp + 8, R(0));
                BL(0x800BE498u, hle_applyRotationZ__4mMtxFPs);
                LFS(1, R(25) + 24612);
                R(3) = sp + 24;
                LFS(0, R(25) + 24608);
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(3, R(2) - 26892);
                ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[31].d + ctx->f[1].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[31].d);
                BL(0x800BE4BCu, hle_PSMTXTrans);
                R(3) = sp + 168;
                R(4) = sp + 24;
                R(5) = R(3);
                BL(0x800BE4CCu, hle_PSMTXConcat);
                NV_R(21, R(23) + R(27));
                R(4) = sp + 168;
                R(3) = R(21);
                BL(0x800BE4DCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
                R(3) = R(21);
                R(4) = R(22) + R(29);
                BL(0x800BE4E8u, hle_fn_8000AE50);
            }
            NV_R(19, (R(19) + 1));
            NV_R(25, (R(25) + 768));
            cr_cmp_s(ctx, 0, (int32_t)R(19), 16);
            NV_R(24, (R(24) + 32));
            NV_R(23, (R(23) + 1536));
            NV_R(22, (R(22) + 768));
            NV_R(26, (R(26) + 64));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(20, (R(20) + 1));
        NV_R(29, (R(29) + 48));
        cr_cmp_s(ctx, 0, (int32_t)R(20), 16);
        NV_R(28, (R(28) + 2));
        NV_R(27, (R(27) + 96));
        NV_R(30, (R(30) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 272;
}

/* 0x800BE550: (by use) */
static void lf_800be550(GM_CTX) {
    I2_FN(0x800BE550u);
    gptr sp = gm_frame_sp;
    NV_R(25, R(3));
    NV_R(27, 0);
    NV_R(31, 0);
    NV_R(30, 0);
    for (;;) {
        NV_R(29, R(25) + R(31));
        NV_R(28, (R(25) + 28));
        NV_R(26, 0);
        for (;;) {
            R(3) = (R(29) + 0x10000u);
            R(0) = gm_u32(R(3) - 28120);
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(R(28) + R(30));
                R(3) = R(28) + R(30);
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x800BE5A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            NV_R(26, (R(26) + 1));
            NV_R(28, (R(28) + 1536));
            cr_cmp_s(ctx, 0, (int32_t)R(26), 16);
            NV_R(29, (R(29) + 64));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(27, (R(27) + 1));
        NV_R(30, (R(30) + 96));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 16);
        NV_R(31, (R(31) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 48;
}

/* 0x800BE5F0: (by use) */
static void lf_800be5f0(GM_CTX) {
    I2_FN(0x800BE5F0u);
    gptr sp = gm_frame_sp;
    NV_R(25, R(3));
    NV_R(27, 0);
    NV_R(31, 0);
    NV_R(30, 0);
    for (;;) {
        NV_R(29, R(25) + R(31));
        NV_R(28, (R(25) + 28));
        NV_R(26, 0);
        for (;;) {
            R(3) = (R(29) + 0x10000u);
            R(0) = gm_u32(R(3) - 28120);
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(R(28) + R(30));
                R(3) = R(28) + R(30);
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x800BE644u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            NV_R(26, (R(26) + 1));
            NV_R(28, (R(28) + 1536));
            cr_cmp_s(ctx, 0, (int32_t)R(26), 16);
            NV_R(29, (R(29) + 64));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(27, (R(27) + 1));
        NV_R(30, (R(30) + 96));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 16);
        NV_R(31, (R(31) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 48;
}

/* 0x800BE690: (by use) */
static void lf_800be690(GM_CTX) {
    I2_FN(0x800BE690u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(26, R(3));
    R(4) = R(6);
    NV_R(31, R(7));
    NV_R(29, R(8));
    R(3) = R(28);
    BL(0x800BE6CCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        NV_R(31, R(31) | 0x3u);
    }
    gm_set_u32(sp + 16, R(30));
    R(3) = R(26);
    R(5) = R(27);
    R(6) = R(31);
    R(4) = sp + 16;
    R(7) = 1;
    R(8) = 0;
    BL(0x800BE6FCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(31, R(3));
    R(3) = R(26);
    BL(0x800BE708u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(28);
        R(4) = R(29);
        BL(0x800BE71Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(31, R(3));
        R(6) = R(27);
        R(3) = R(26) + 64;
        gm_set_u32(sp + 12, R(30));
        R(4) = sp + 12;
        R(5) = sp + 8;
        R(7) = 0;
        R(8) = 1;
        BL(0x800BE744u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
        gm_set_u32(sp + 20, R(31));
        NV_R(31, R(3));
        R(4) = R(26);
        R(3) = R(26) + 64;
        R(5) = sp + 20;
        R(6) = 0;
        R(7) = 1;
        BL(0x800BE764u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(4) = R(26) + 64;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x800BE77Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        ctx->f[1].u = ctx->f[31].u;
        R(3) = R(26) + 64;
        R(4) = 0;
        BL(0x800BE78Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(11) = sp + 56;
    R(3) = R(31);
}

/* 0x800BE7B0: (by use) */
static void lf_800be7b0(GM_CTX) {
    I2_FN(0x800BE7B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(31, gm_u32(R(3) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 28688;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x800BE800u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = sp + 64;
    if (!(CR_BIT(ctx, 2))) {
        R(4) = R(31);
    } else {
        R(4) = 0;
    }
    R(5) = 0;
    BL(0x800BE82Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 64;
    R(4) = 0;
    BL(0x800BE838u, hle_fn_8025C470);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    LFS(3, R(29) + 8);
    LFS(2, R(29) + 4);
    LFS(1, R(29) + 0);
    BL(0x800BE850u, hle_PSMTXScale);
    R(3) = sp + 12;
    R(5) = sp + 16;
    R(4) = 0;
    BL(0x800BE860u, hle_fn_8023CFA0);
}

/* 0x800BE880: (by use) */
static void lf_800be880(GM_CTX) {
    I2_FN(0x800BE880u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(3, R(3) + 128);
    LFS(2, R(3) + 124);
    LFS(1, R(3) + 120);
    R(3) = sp + 8;
    BL(0x800BE8B0u, hle_PSMTXTrans);
    R(3) = R(31);
    R(5) = R(31);
    R(4) = sp + 8;
    BL(0x800BE8C0u, hle_PSMTXConcat);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x800BE8CCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30);
    R(4) = R(30) + 108;
    BL(0x800BE8D8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800BE8ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800BE910: (by use) */
static void lf_800be910(GM_CTX) {
    R(4) = 0xAAAB0000u;
    R(0) = R(3) + 1;
    R(3) = R(4) - 21845;
    R(0) = (uint32_t)(((uint64_t)R(3) * R(0)) >> 32);
    R(3) = rotl32(R(0), 31) & 0x7FFFFFFFu;
}

/* 0x800BE930: (by use) */
static void lf_800be930(GM_CTX) {
    R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
    if (CMPU(R(3), 0x9u) > 0) {
        R(3) = 0;
    }
}

/* 0x800BE950: (by use) */
static void lf_800be950(GM_CTX) {
    I2_FN(0x800BE950u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(24, R(4));
    NV_R(25, R(5));
    NV_R(26, R(6));
    R(3) = R(7);
    NV_R(27, R(8));
    BL(0x800BE980u, hle_fn_800BE910);
    NV_R(30, R(3));
    R(3) = R(27);
    BL(0x800BE98Cu, hle_fn_800BE930);
    NV_R(29, (R(28) + 1188));
    NV_R(31, R(3));
    NV_R(28, 0);
    for (;;) {
        if (CMPU(R(28), R(31)) < 0) {
            GM_LOOP();
            NV_R(27, 0);
            for (;;) {
                if (CMPU(R(27), R(30)) < 0) {
                    GM_LOOP();
                    LFS(1, R(2) - 26864);
                    R(3) = R(29);
                    R(4) = R(24);
                    R(5) = R(25);
                    R(6) = R(26);
                    R(7) = 32;
                    R(8) = 0;
                    BL(0x800BE9C4u, hle_fn_800BE690);
                    NV_R(29, (R(29) + 132));
                    NV_R(27, (R(27) + 1));
                    continue;
                }
                break;
            }
            NV_R(28, (R(28) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 48;
}

/* 0x800BEA00: (by use) */
static void lf_800bea00(GM_CTX) {
    I2_FN(0x800BEA00u);
    gptr sp = gm_frame_sp;
    R(0) = (uint32_t)((int32_t)R(7) * 88);
    R(8) = 0x802F0000u;
    ctx->f[31].u = ctx->f[1].u;
    R(7) = gm_u32(R(13) - 22088);
    R(8) = R(8) + 3576;
    NV_R(25, R(8) + R(0));
    NV_R(29, R(4));
    NV_R(30, R(5));
    NV_R(28, R(3));
    R(4) = gm_u32(R(8) + R(0));
    R(5) = gm_u32(R(25) + 4);
    NV_R(31, R(6));
    R(3) = R(7) + 4;
    BL(0x800BEA50u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(30) ^ 0x2u;
    R(0) = R(31) ^ 0x2u;
    R(0) = cntlzw(R(0));
    NV_R(21, 0x802F0000u);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
    R(4) = cntlzw(R(4));
    gm_set_u32(sp + 8, R(3));
    { uint32_t s_ = R(4) & 63; R(3) = s_ > 31 ? 0 : R(30) << s_; }
    NV_R(23, R(28));
    NV_R(22, (R(25) + 8));
    NV_R(26, rotl32(R(3), 1) & 0x1u);
    NV_R(21, (R(21) + 4016));
    NV_R(24, rotl32(R(0), 1) & 0x1u);
    NV_R(20, 0);
    for (;;) {
        cr_cmp_u(ctx, 0, R(20), 0x1u);
        NV_R(27, 1);
        if (CR_BIT(ctx, 2)) {
            NV_R(27, R(24));
        }
        NV_R(19, 0);
        for (;;) {
            if (CMPS(R(27), 0) != 0 && (CMPU(R(19), 0x1u) != 0 || CMPS(R(26), 0) != 0)) {
                ctx->f[1].u = ctx->f[31].u;
                R(6) = gm_u32(R(22) + 0);
                R(7) = gm_u32(R(21) + 0);
                R(3) = R(23);
                R(8) = gm_u32(R(22) + 4);
                R(4) = R(29);
                R(5) = sp + 8;
                BL(0x800BEAD4u, hle_fn_800BE690);
            }
            NV_R(19, (R(19) + 1));
            NV_R(21, (R(21) + 4));
            cr_cmp_u(ctx, 0, R(19), 0x3u);
            NV_R(23, (R(23) + 132));
            NV_R(22, (R(22) + 8));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(20, (R(20) + 1));
        if (CMPU(R(20), 0x3u) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(0) = gm_u32(R(25) + 80);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(28) + 8844, R(0));
        R(6) = gm_u32(R(25) + 80);
        R(3) = R(28);
        R(4) = R(29);
        R(7) = R(30);
        R(8) = R(31);
        R(5) = sp + 8;
        BL(0x800BEB28u, hle_fn_800BE950);
    } else {
        R(0) = 0;
        gm_set_u8(R(28) + 8844, R(0));
    }
    R(11) = sp + 72;
}

/* 0x800BEB50: (by use) */
static void lf_800beb50(GM_CTX) {
    I2_FN(0x800BEB50u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(30, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    if (!(CR_BIT(ctx, 2))) {
        R(3) = gm_u32(R(13) - 22088);
        R(5) = 0x80310000u;
        R(4) = 0x80310000u;
        R(5) = R(5) + 26076;
        R(3) = R(3) + 4;
        R(4) = R(4) + 26096;
        BL(0x800BEB94u, hle__Z19RetrieveFileFromArcPvPcS0_);
        NV_R(29, 0x802F0000u);
        gm_set_u32(sp + 8, R(3));
        NV_R(31, (R(30) + 8316));
        NV_R(30, (R(30) + 8844));
        NV_R(29, (R(29) + 4056));
        for (;;) {
            R(0) = R(28) & 0x1u;
            if (CMPS(R(0), 0) != 0) {
                R(6) = gm_u32(R(29) + 0);
                R(3) = R(31);
                LFS(1, R(2) - 26864);
                R(4) = R(27);
                R(5) = sp + 8;
                R(7) = 37;
                R(8) = 0;
                BL(0x800BEBD0u, hle_fn_800BE690);
            }
            NV_R(31, (R(31) + 132));
            NV_R(28, rotl32(R(28), 31) & 0x7FFFFFFFu);
            cr_cmp_u(ctx, 0, R(31), R(30));
            NV_R(29, (R(29) + 4));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
    }
    R(11) = sp + 48;
}

/* 0x800BEC00: (by use) */
static void lf_800bec00(GM_CTX) {
    I2_FN(0x800BEC00u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(3) = R(30);
    BL(0x800BEC38u, hle_fn_800BE910);
    R(4) = 0xAAAB0000u;
    R(5) = R(30) - 2;
    R(0) = R(4) - 21845;
    NV_R(31, 0x43300000u);
    R(0) = (uint32_t)(((uint64_t)R(0) * R(5)) >> 32);
    NV_R(30, R(3));
    gm_set_u32(sp + 24, R(31));
    R(3) = R(29);
    { uint32_t ea_ = R(2) - 26848; ctx->f[1].u = ld64(base, ea_); }
    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
    R(0) = (uint32_t)((int32_t)R(0) * 3);
    R(0) = R(5) - R(0);
    R(4) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(0) = R(4) + 16;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d - ctx->f[1].d);
    BL(0x800BEC80u, hle_fn_800BE930);
    R(4) = rotl32(R(29), 3) & 0x8u;
    LFS(0, R(2) - 26864);
    R(0) = R(4) + 16;
    gm_set_u32(sp + 36, R(0));
    R(5) = 0x80360000u;
    { uint32_t ea_ = R(2) - 26848; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(sp + 32, R(31));
    R(7) = R(28) + 1188;
    LFS(3, R(2) - 26860);
    R(4) = R(5) - 29200;
    { uint32_t ea_ = sp + 32; ctx->f[1].u = ld64(base, ea_); }
    R(8) = 0;
    STFS(sp + 8, 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    LFS(2, R(2) - 26856);
    STFS(sp + 16, 0);
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    STFS(sp + 12, 0);
    for (;;) {
        if (CMPU(R(8), R(3)) >= 0) {
            break;
        } else {
            GM_LOOP();
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            STFS(sp + 8, 31);
            R(9) = 0;
            if (!(CR_BIT(ctx, 2))) {
                cr_cmp_u(ctx, 0, R(30), 0x8u);
                R(6) = R(30) - 8;
                if (CR_BIT(ctx, 1) && (R(0) = R(6) + 7, R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu, ctx->ctr = R(0), CMPU(R(6), 0x0u) > 0)) {
                    for (;;) {
                        LFS(0, R(5) - 29200);
                        R(9) = R(9) + 8;
                        STFS(R(7) + 108, 0);
                        LFS(0, sp + 8);
                        LFS(1, R(4) + 4);
                        STFS(R(7) + 112, 1);
                        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[0].d + ctx->f[3].d);
                        LFS(0, sp + 8);
                        LFS(1, R(4) + 8);
                        STFS(R(7) + 116, 1);
                        ctx->f[11].d = ctx->ps1[11] = frsp(ctx->f[5].d + ctx->f[3].d);
                        LFS(1, sp + 12);
                        STFS(R(7) + 120, 0);
                        ctx->f[10].d = ctx->ps1[10] = frsp(ctx->f[11].d + ctx->f[3].d);
                        LFS(0, sp + 16);
                        STFS(R(7) + 124, 1);
                        STFS(R(7) + 128, 0);
                        ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[10].d + ctx->f[3].d);
                        LFS(4, R(5) - 29200);
                        STFS(R(7) + 240, 4);
                        ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[9].d + ctx->f[3].d);
                        LFS(4, R(4) + 4);
                        STFS(R(7) + 244, 4);
                        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[8].d + ctx->f[3].d);
                        LFS(4, R(4) + 8);
                        STFS(R(7) + 248, 4);
                        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[7].d + ctx->f[3].d);
                        STFS(R(7) + 252, 5);
                        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[6].d + ctx->f[3].d);
                        STFS(R(7) + 256, 1);
                        STFS(R(7) + 260, 0);
                        LFS(5, R(5) - 29200);
                        STFS(R(7) + 372, 5);
                        LFS(5, R(4) + 4);
                        STFS(R(7) + 376, 5);
                        LFS(5, R(4) + 8);
                        STFS(R(7) + 380, 5);
                        STFS(R(7) + 384, 11);
                        STFS(R(7) + 388, 1);
                        STFS(R(7) + 392, 0);
                        LFS(5, R(5) - 29200);
                        STFS(R(7) + 504, 5);
                        LFS(5, R(4) + 4);
                        STFS(R(7) + 508, 5);
                        LFS(5, R(4) + 8);
                        STFS(R(7) + 512, 5);
                        STFS(R(7) + 516, 10);
                        STFS(R(7) + 520, 1);
                        STFS(R(7) + 524, 0);
                        LFS(5, R(5) - 29200);
                        STFS(R(7) + 636, 5);
                        LFS(5, R(4) + 4);
                        STFS(R(7) + 640, 5);
                        LFS(5, R(4) + 8);
                        STFS(R(7) + 644, 5);
                        STFS(R(7) + 648, 9);
                        STFS(R(7) + 652, 1);
                        STFS(R(7) + 656, 0);
                        LFS(5, R(5) - 29200);
                        STFS(R(7) + 768, 5);
                        LFS(5, R(4) + 4);
                        STFS(R(7) + 772, 5);
                        LFS(5, R(4) + 8);
                        STFS(R(7) + 776, 5);
                        STFS(R(7) + 780, 8);
                        STFS(R(7) + 784, 1);
                        STFS(R(7) + 788, 0);
                        LFS(5, R(5) - 29200);
                        STFS(R(7) + 900, 5);
                        LFS(5, R(4) + 4);
                        STFS(R(7) + 904, 5);
                        LFS(5, R(4) + 8);
                        STFS(R(7) + 908, 5);
                        STFS(R(7) + 912, 7);
                        STFS(R(7) + 916, 1);
                        STFS(R(7) + 920, 0);
                        LFS(5, R(5) - 29200);
                        STFS(R(7) + 1032, 5);
                        LFS(5, R(4) + 4);
                        STFS(R(7) + 1036, 5);
                        LFS(5, R(4) + 8);
                        STFS(R(7) + 1040, 5);
                        STFS(R(7) + 1044, 6);
                        STFS(R(7) + 1048, 1);
                        STFS(R(7) + 1052, 0);
                        R(7) = R(7) + 1056;
                        STFS(sp + 8, 4);
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                            continue;
                        }
                        break;
                    }
                }
                R(0) = R(30) - R(9);
                ctx->ctr = R(0);
                if (CMPU(R(9), R(30)) < 0) {
                    for (;;) {
                        LFS(0, R(5) - 29200);
                        R(9) = R(9) + 1;
                        STFS(R(7) + 108, 0);
                        LFS(0, sp + 8);
                        LFS(1, R(4) + 4);
                        STFS(R(7) + 112, 1);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
                        LFS(1, sp + 8);
                        LFS(4, R(4) + 8);
                        STFS(R(7) + 116, 4);
                        LFS(4, sp + 12);
                        STFS(R(7) + 120, 1);
                        LFS(1, sp + 16);
                        STFS(R(7) + 124, 4);
                        STFS(R(7) + 128, 1);
                        R(7) = R(7) + 132;
                        STFS(sp + 8, 0);
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                            continue;
                        }
                        break;
                    }
                }
            }
            LFS(0, sp + 12);
            R(8) = R(8) + 1;
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
            STFS(sp + 12, 0);
            continue;
        }
    }
}

/* 0x800BEF00: (by use) */
static void lf_800bef00(GM_CTX) {
    I2_FN(0x800BEF00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    { uint32_t a_ = R(4); R(31) = a_ + 0xFFFFFFFEu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    R(12) = 0x43300000u;
    R(8) = 0x80360000u;
    NV_R(30, (R(5) - 2));
    R(7) = R(8) - 29200;
    LFS(5, R(8) - 29200);
    R(11) = R(31) ^ 0x80000000u;
    gm_set_u32(sp + 80, R(12));
    LFS(2, R(7) + 8);
    R(10) = R(30) ^ 0x80000000u;
    gm_set_u32(sp + 84, R(11));
    R(9) = 0x802F0000u;
    LFS(4, R(7) + 4);
    R(0) = (uint32_t)((int32_t)R(6) * 88);
    { uint32_t ea_ = sp + 80; ctx->f[1].u = ld64(base, ea_); }
    R(9) = R(9) + 3576;
    { uint32_t ea_ = R(2) - 26824; ctx->f[6].u = ld64(base, ea_); }
    NV_R(26, R(3));
    gm_set_u32(sp + 84, R(11));
    R(6) = R(9) + R(0);
    LFS(3, R(2) - 26840);
    { uint32_t ea_ = sp + 80; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[6].d);
    STFS(sp + 72, 4);
    NV_R(27, R(4));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[6].d);
    LFS(4, R(2) - 26864);
    STFS(sp + 76, 2);
    LFS(2, R(2) - 26836);
    NV_R(28, R(5));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    STFS(sp + 68, 5);
    NV_R(29, gm_u8(R(6) + 84));
    STFS(R(3) + 108, 5);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    NV_R(25, gm_u8(R(6) + 85));
    LFS(1, R(7) + 4);
    STFS(R(3) + 112, 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(0, R(7) + 8);
    gm_set_u32(sp + 88, R(12));
    gm_set_u32(sp + 92, R(10));
    { uint32_t ea_ = sp + 88; ctx->f[5].u = ld64(base, ea_); }
    STFS(sp + 64, 4);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[5].d - ctx->f[6].d);
    STFS(R(3) + 116, 0);
    STFS(sp + 60, 2);
    STFS(R(3) + 120, 3);
    STFS(R(3) + 124, 2);
    STFS(R(3) + 128, 4);
    STFS(sp + 56, 1);
    if (CR_BIT(ctx, 1)) {
        STFS(sp + 68, 31);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        STFS(R(3) + 240, 31);
        LFS(0, sp + 72);
        STFS(R(3) + 244, 0);
        LFS(0, sp + 76);
        STFS(R(3) + 248, 0);
        STFS(R(3) + 252, 1);
        STFS(R(3) + 256, 2);
        STFS(R(3) + 260, 4);
        if (!(CR_BIT(ctx, 2))) {
            LFS(2, sp + 76);
            R(4) = sp + 44;
            LFS(1, sp + 72);
            R(3) = R(3) + 132;
            LFS(0, sp + 68);
            STFS(sp + 52, 2);
            STFS(sp + 44, 1);
            STFS(sp + 48, 0);
            BL(0x800BF044u, hle_fn_800BE7B0);
        } else {
            R(3) = R(3) + 132;
            R(4) = sp + 68;
            BL(0x800BF054u, hle_fn_800BE7B0);
        }
    }
    R(0) = R(31) ^ 0x80000000u;
    gm_set_u32(sp + 92, R(0));
    R(0) = R(30) ^ 0x80000000u;
    R(4) = 0x80360000u;
    gm_set_u32(sp + 84, R(0));
    R(3) = R(4) - 29200;
    { uint32_t ea_ = R(2) - 26824; ctx->f[2].u = ld64(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    { uint32_t ea_ = sp + 88; ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 80; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    LFS(5, R(2) - 26840);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    LFS(2, R(4) - 29200);
    STFS(R(26) + 372, 2);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d * ctx->f[1].d);
    LFS(2, R(3) + 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d * ctx->f[0].d);
    STFS(R(26) + 376, 2);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d + ctx->f[1].d);
    LFS(2, sp + 56);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d + ctx->f[0].d);
    LFS(6, R(3) + 8);
    LFS(0, sp + 60);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[4].d);
    LFS(3, sp + 60);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[1].d);
    LFS(2, sp + 64);
    STFS(R(26) + 380, 6);
    STFS(R(26) + 384, 4);
    STFS(R(26) + 388, 3);
    STFS(R(26) + 392, 2);
    STFS(sp + 56, 5);
    STFS(sp + 60, 1);
    STFS(sp + 72, 30);
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(2) - 26832);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
        STFS(sp + 68, 0);
        STFS(R(26) + 504, 0);
        LFS(0, sp + 72);
        STFS(R(26) + 508, 0);
        LFS(0, sp + 76);
        STFS(R(26) + 512, 0);
        STFS(R(26) + 516, 5);
        STFS(R(26) + 520, 1);
        STFS(R(26) + 524, 2);
        if (!(CR_BIT(ctx, 2))) {
            LFS(2, sp + 76);
            R(3) = R(26) + 396;
            LFS(1, sp + 72);
            R(4) = sp + 32;
            LFS(0, sp + 68);
            STFS(sp + 40, 2);
            STFS(sp + 32, 1);
            STFS(sp + 36, 0);
            BL(0x800BF138u, hle_fn_800BE7B0);
        } else {
            R(3) = R(26) + 396;
            R(4) = sp + 68;
            BL(0x800BF148u, hle_fn_800BE7B0);
        }
    }
    R(0) = R(31) ^ 0x80000000u;
    gm_set_u32(sp + 92, R(0));
    { uint32_t ea_ = R(2) - 26824; ctx->f[1].u = ld64(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    { uint32_t ea_ = sp + 88; ctx->f[0].u = ld64(base, ea_); }
    LFS(2, R(2) - 26840);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[1].d);
    LFS(0, sp + 56);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(sp + 56, 3);
    if (CR_BIT(ctx, 1) && CMPS(R(31), 0) > 0) {
        STFS(sp + 68, 31);
        R(3) = R(26) + 528;
        LFS(1, sp + 60);
        R(4) = sp + 68;
        STFS(R(26) + 636, 31);
        LFS(0, sp + 64);
        LFS(2, sp + 72);
        STFS(R(26) + 640, 2);
        LFS(2, sp + 76);
        STFS(R(26) + 644, 2);
        STFS(R(26) + 648, 3);
        STFS(R(26) + 652, 1);
        STFS(R(26) + 656, 0);
        BL(0x800BF1BCu, hle_fn_800BE7B0);
    }
    R(0) = R(31) ^ 0x80000000u;
    gm_set_u32(sp + 84, R(0));
    { uint32_t ea_ = R(2) - 26824; ctx->f[1].u = ld64(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    { uint32_t ea_ = sp + 80; ctx->f[0].u = ld64(base, ea_); }
    LFS(2, R(2) - 26840);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[1].d);
    LFS(0, sp + 56);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(sp + 56, 3);
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(2) - 26832);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
        STFS(sp + 68, 0);
        LFS(1, sp + 60);
        STFS(R(26) + 768, 0);
        LFS(0, sp + 64);
        LFS(2, sp + 72);
        STFS(R(26) + 772, 2);
        LFS(2, sp + 76);
        STFS(R(26) + 776, 2);
        STFS(R(26) + 780, 3);
        STFS(R(26) + 784, 1);
        STFS(R(26) + 788, 0);
        if (!(CR_BIT(ctx, 2))) {
            LFS(2, sp + 76);
            R(3) = R(26) + 660;
            LFS(1, sp + 72);
            R(4) = sp + 20;
            LFS(0, sp + 68);
            STFS(sp + 28, 2);
            STFS(sp + 20, 1);
            STFS(sp + 24, 0);
            BL(0x800BF24Cu, hle_fn_800BE7B0);
        } else {
            R(3) = R(26) + 660;
            R(4) = sp + 68;
            BL(0x800BF25Cu, hle_fn_800BE7B0);
        }
    }
    R(0) = R(30) ^ 0x80000000u;
    gm_set_u32(sp + 92, R(0));
    R(0) = R(31) ^ 0x80000000u;
    R(4) = 0x80360000u;
    gm_set_u32(sp + 84, R(0));
    R(3) = R(4) - 29200;
    { uint32_t ea_ = R(2) - 26824; ctx->f[3].u = ld64(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    { uint32_t ea_ = sp + 88; ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 80; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[3].d);
    LFS(5, R(2) - 26840);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    LFS(1, R(4) - 29200);
    STFS(R(26) + 900, 1);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[5].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d * ctx->f[0].d);
    LFS(1, R(3) + 4);
    STFS(R(26) + 904, 1);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d + ctx->f[2].d);
    LFS(3, sp + 60);
    LFS(1, R(3) + 8);
    LFS(2, sp + 64);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d + ctx->f[0].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[4].d);
    STFS(R(26) + 908, 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d + ctx->f[0].d);
    STFS(sp + 60, 3);
    STFS(R(26) + 912, 5);
    STFS(R(26) + 916, 3);
    STFS(R(26) + 920, 2);
    STFS(sp + 56, 1);
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(2) - 26832);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        STFS(sp + 72, 0);
        STFS(sp + 68, 31);
        STFS(R(26) + 1032, 31);
        LFS(0, sp + 72);
        STFS(R(26) + 1036, 0);
        LFS(0, sp + 76);
        STFS(R(26) + 1040, 0);
        STFS(R(26) + 1044, 1);
        STFS(R(26) + 1048, 3);
        STFS(R(26) + 1052, 2);
        if (!(CR_BIT(ctx, 2))) {
            LFS(2, sp + 76);
            R(3) = R(26) + 924;
            LFS(1, sp + 72);
            R(4) = sp + 8;
            LFS(0, sp + 68);
            STFS(sp + 16, 2);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            BL(0x800BF338u, hle_fn_800BE7B0);
        } else {
            R(3) = R(26) + 924;
            R(4) = sp + 68;
            BL(0x800BF348u, hle_fn_800BE7B0);
        }
    }
    R(0) = R(31) ^ 0x80000000u;
    gm_set_u32(sp + 92, R(0));
    R(4) = 0x80360000u;
    R(0) = gm_u8(R(26) + 8844);
    { uint32_t ea_ = R(2) - 26824; ctx->f[2].u = ld64(base, ea_); }
    R(3) = R(4) - 29200;
    { uint32_t ea_ = sp + 88; ctx->f[1].u = ld64(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(4) - 29200);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    LFS(4, R(2) - 26840);
    STFS(R(26) + 1164, 0);
    LFS(3, sp + 56);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d * ctx->f[1].d);
    LFS(0, R(3) + 4);
    STFS(R(26) + 1168, 0);
    LFS(1, sp + 60);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[2].d);
    LFS(2, R(3) + 8);
    STFS(R(26) + 1172, 2);
    LFS(0, sp + 64);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[4].d);
    STFS(R(26) + 1180, 1);
    STFS(sp + 56, 2);
    STFS(R(26) + 1176, 2);
    STFS(R(26) + 1184, 0);
    if (!(CR_BIT(ctx, 2))) {
        R(3) = R(26);
        R(4) = R(27);
        R(5) = R(28);
        BL(0x800BF3C4u, hle_fn_800BEC00);
    }
    R(11) = sp + 128;
}

/* 0x800BF3F0: (by use) */
static void lf_800bf3f0(GM_CTX) {
    I2_FN(0x800BF3F0u);
    gptr sp = gm_frame_sp;
    R(0) = R(6) & 0x1u;
    CR0(ctx, R(0));
    R(0) = 0x43300000u;
    NV_R(31, (R(3) + 8316));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(6));
    gm_set_u32(sp + 128, R(0));
    gm_set_u32(sp + 136, R(0));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 132, R(0));
        R(4) = 0x80360000u;
        { uint32_t ea_ = R(2) - 26824; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 128; ctx->f[0].u = ld64(base, ea_); }
        R(5) = R(4) - 29200;
        LFS(3, R(4) - 29200);
        R(3) = R(31);
        LFS(2, R(5) + 8);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(R(31) + 116, 2);
        R(4) = sp + 104;
        STFS(R(31) + 108, 3);
        STFS(R(31) + 112, 0);
        LFS(1, R(5) + 8);
        LFS(4, R(5) + 4);
        STFS(sp + 116, 3);
        STFS(sp + 124, 2);
        STFS(sp + 120, 0);
        STFS(sp + 108, 4);
        STFS(sp + 112, 1);
        STFS(sp + 104, 0);
        BL(0x800BF48Cu, hle_fn_800BE7B0);
        R(0) = R(29) ^ 0x80000000u;
        gm_set_u32(sp + 140, R(0));
        R(0) = R(30) ^ 0x80000000u;
        LFS(5, R(2) - 26864);
        gm_set_u32(sp + 132, R(0));
        { uint32_t ea_ = R(2) - 26824; ctx->f[4].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 136; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 128; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[4].d);
        LFS(2, R(2) - 26816);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[4].d);
        LFS(0, R(2) - 26836);
        STFS(sp + 100, 5);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[3].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(31) + 128, 5);
        STFS(sp + 92, 2);
        STFS(sp + 96, 0);
        STFS(R(31) + 120, 2);
        STFS(R(31) + 124, 0);
    }
    R(0) = rotl32(R(28), 31) & 0x1u;
    CR0(ctx, R(0));
    NV_R(28, rotl32(R(28), 31) & 0x7FFFFFFFu);
    if (!(CR_BIT(ctx, 2))) {
        R(0) = R(30) ^ 0x80000000u;
        gm_set_u32(sp + 140, R(0));
        R(4) = 0x80360000u;
        { uint32_t ea_ = R(2) - 26824; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
        R(5) = R(4) - 29200;
        LFS(3, R(4) - 29200);
        R(3) = R(31) + 132;
        LFS(2, R(5) + 8);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(R(31) + 248, 2);
        R(4) = sp + 68;
        STFS(R(31) + 240, 3);
        STFS(R(31) + 244, 0);
        LFS(1, R(5) + 8);
        LFS(4, R(5) + 4);
        STFS(sp + 80, 3);
        STFS(sp + 88, 2);
        STFS(sp + 84, 0);
        STFS(sp + 72, 4);
        STFS(sp + 76, 1);
        STFS(sp + 68, 0);
        BL(0x800BF544u, hle_fn_800BE7B0);
        R(0) = R(30) ^ 0x80000000u;
        gm_set_u32(sp + 132, R(0));
        LFS(3, R(2) - 26864);
        { uint32_t ea_ = R(2) - 26824; ctx->f[2].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 128; ctx->f[1].u = ld64(base, ea_); }
        LFS(0, R(2) - 26836);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        STFS(sp + 56, 3);
        STFS(sp + 64, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(31) + 252, 3);
        STFS(sp + 60, 0);
        STFS(R(31) + 256, 0);
        STFS(R(31) + 260, 3);
    }
    NV_R(28, rotl32(R(28), 31) & 0x7FFFFFFFu);
    R(0) = R(28) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(29) ^ 0x80000000u;
        gm_set_u32(sp + 140, R(0));
        R(4) = 0x80360000u;
        { uint32_t ea_ = R(2) - 26824; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
        R(4) = R(4) - 29200;
        LFS(2, R(4) + 8);
        R(3) = R(31) + 264;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        LFS(1, R(4) + 4);
        STFS(sp + 48, 1);
        R(4) = sp + 44;
        STFS(sp + 52, 2);
        STFS(sp + 44, 0);
        STFS(R(31) + 372, 0);
        LFS(0, sp + 48);
        STFS(R(31) + 376, 0);
        LFS(0, sp + 52);
        STFS(R(31) + 380, 0);
        BL(0x800BF5D8u, hle_fn_800BE7B0);
        R(0) = R(29) ^ 0x80000000u;
        gm_set_u32(sp + 132, R(0));
        R(0) = R(30) ^ 0x80000000u;
        LFS(5, R(2) - 26864);
        gm_set_u32(sp + 140, R(0));
        { uint32_t ea_ = R(2) - 26824; ctx->f[4].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 128; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[4].d);
        LFS(2, R(2) - 26840);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[4].d);
        LFS(0, R(2) - 26812);
        STFS(sp + 40, 5);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[3].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(31) + 392, 5);
        STFS(sp + 32, 2);
        STFS(sp + 36, 0);
        STFS(R(31) + 384, 2);
        STFS(R(31) + 388, 0);
    }
    R(0) = rotl32(R(28), 31) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(29) ^ 0x80000000u;
        gm_set_u32(sp + 132, R(0));
        R(4) = 0x80360000u;
        { uint32_t ea_ = R(2) - 26824; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 128; ctx->f[0].u = ld64(base, ea_); }
        R(4) = R(4) - 29200;
        LFS(2, R(4) + 8);
        R(3) = R(31) + 396;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        LFS(1, R(4) + 4);
        STFS(sp + 24, 1);
        R(4) = sp + 20;
        STFS(sp + 28, 2);
        STFS(sp + 20, 0);
        STFS(R(31) + 504, 0);
        LFS(0, sp + 24);
        STFS(R(31) + 508, 0);
        LFS(0, sp + 28);
        STFS(R(31) + 512, 0);
        BL(0x800BF680u, hle_fn_800BE7B0);
        R(0) = R(29) ^ 0x80000000u;
        gm_set_u32(sp + 140, R(0));
        LFS(3, R(2) - 26864);
        { uint32_t ea_ = R(2) - 26824; ctx->f[2].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 136; ctx->f[1].u = ld64(base, ea_); }
        LFS(0, R(2) - 26840);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        STFS(sp + 12, 3);
        STFS(sp + 16, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(31) + 520, 3);
        STFS(sp + 8, 0);
        STFS(R(31) + 516, 0);
        STFS(R(31) + 524, 3);
    }
}

/* 0x800BF6E0: (by use) */
static void lf_800bf6e0(GM_CTX) {
    I2_FN(0x800BF6E0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(26, R(4));
    R(3) = R(5);
    NV_R(27, R(6));
    BL(0x800BF708u, hle_fn_800BE910);
    NV_R(30, R(3));
    R(3) = R(27);
    BL(0x800BF714u, hle_fn_800BE930);
    NV_R(29, (R(28) + 1188));
    NV_R(31, R(3));
    NV_R(28, 0);
    for (;;) {
        if (CMPU(R(28), R(31)) < 0) {
            GM_LOOP();
            NV_R(27, 0);
            for (;;) {
                if (CMPU(R(27), R(30)) < 0) {
                    GM_LOOP();
                    R(5) = gm_u32(R(26) + 0);
                    R(3) = R(29);
                    R(0) = gm_u32(R(26) + 4);
                    R(4) = sp + 8;
                    gm_set_u32(sp + 12, R(0));
                    gm_set_u32(sp + 8, R(5));
                    R(5) = gm_u32(R(26) + 8);
                    R(0) = gm_u32(R(26) + 12);
                    gm_set_u32(sp + 20, R(0));
                    gm_set_u32(sp + 16, R(5));
                    R(5) = gm_u32(R(26) + 16);
                    R(0) = gm_u32(R(26) + 20);
                    gm_set_u32(sp + 28, R(0));
                    gm_set_u32(sp + 24, R(5));
                    R(5) = gm_u32(R(26) + 24);
                    R(0) = gm_u32(R(26) + 28);
                    gm_set_u32(sp + 36, R(0));
                    gm_set_u32(sp + 32, R(5));
                    R(5) = gm_u32(R(26) + 32);
                    R(0) = gm_u32(R(26) + 36);
                    gm_set_u32(sp + 44, R(0));
                    gm_set_u32(sp + 40, R(5));
                    R(5) = gm_u32(R(26) + 40);
                    R(0) = gm_u32(R(26) + 44);
                    gm_set_u32(sp + 52, R(0));
                    gm_set_u32(sp + 48, R(5));
                    BL(0x800BF798u, hle_fn_800BE880);
                    NV_R(29, (R(29) + 132));
                    NV_R(27, (R(27) + 1));
                    continue;
                }
                break;
            }
            NV_R(28, (R(28) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 80;
}

/* 0x800BF7D0: (by use) */
static void lf_800bf7d0(GM_CTX) {
    I2_FN(0x800BF7D0u);
    gptr sp = gm_frame_sp;
    R(7) = R(5) ^ 0x2u;
    R(0) = R(6) ^ 0x2u;
    R(0) = cntlzw(R(0));
    NV_R(22, R(3));
    R(7) = cntlzw(R(7));
    NV_R(23, R(4));
    { uint32_t s_ = R(7) & 63; R(3) = s_ > 31 ? 0 : R(5) << s_; }
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(6) << s_; }
    NV_R(24, R(5));
    NV_R(25, R(6));
    NV_R(28, R(22));
    NV_R(30, rotl32(R(3), 1) & 0x1u);
    NV_R(29, rotl32(R(0), 1) & 0x1u);
    NV_R(27, 0);
    for (;;) {
        cr_cmp_u(ctx, 0, R(27), 0x1u);
        NV_R(31, 1);
        if (CR_BIT(ctx, 2)) {
            NV_R(31, R(29));
        }
        NV_R(26, 0);
        for (;;) {
            if (CMPS(R(31), 0) != 0 && (CMPU(R(26), 0x1u) != 0 || CMPS(R(30), 0) != 0)) {
                R(5) = gm_u32(R(23) + 0);
                R(3) = R(28);
                R(0) = gm_u32(R(23) + 4);
                R(4) = sp + 56;
                gm_set_u32(sp + 60, R(0));
                gm_set_u32(sp + 56, R(5));
                R(5) = gm_u32(R(23) + 8);
                R(0) = gm_u32(R(23) + 12);
                gm_set_u32(sp + 68, R(0));
                gm_set_u32(sp + 64, R(5));
                R(5) = gm_u32(R(23) + 16);
                R(0) = gm_u32(R(23) + 20);
                gm_set_u32(sp + 76, R(0));
                gm_set_u32(sp + 72, R(5));
                R(5) = gm_u32(R(23) + 24);
                R(0) = gm_u32(R(23) + 28);
                gm_set_u32(sp + 84, R(0));
                gm_set_u32(sp + 80, R(5));
                R(5) = gm_u32(R(23) + 32);
                R(0) = gm_u32(R(23) + 36);
                gm_set_u32(sp + 92, R(0));
                gm_set_u32(sp + 88, R(5));
                R(5) = gm_u32(R(23) + 40);
                R(0) = gm_u32(R(23) + 44);
                gm_set_u32(sp + 100, R(0));
                gm_set_u32(sp + 96, R(5));
                BL(0x800BF8B4u, hle_fn_800BE880);
            }
            NV_R(26, (R(26) + 1));
            NV_R(28, (R(28) + 132));
            if (CMPU(R(26), 0x3u) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(27, (R(27) + 1));
        if (CMPU(R(27), 0x3u) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(0) = gm_u8(R(22) + 8844);
    if (CMPS(R(0), 0) != 0) {
        R(7) = gm_u32(R(23) + 0);
        R(3) = R(22);
        R(0) = gm_u32(R(23) + 4);
        R(5) = R(24);
        gm_set_u32(sp + 12, R(0));
        R(6) = R(25);
        R(4) = sp + 8;
        gm_set_u32(sp + 8, R(7));
        R(7) = gm_u32(R(23) + 8);
        R(0) = gm_u32(R(23) + 12);
        gm_set_u32(sp + 20, R(0));
        gm_set_u32(sp + 16, R(7));
        R(7) = gm_u32(R(23) + 16);
        R(0) = gm_u32(R(23) + 20);
        gm_set_u32(sp + 28, R(0));
        gm_set_u32(sp + 24, R(7));
        R(7) = gm_u32(R(23) + 24);
        R(0) = gm_u32(R(23) + 28);
        gm_set_u32(sp + 36, R(0));
        gm_set_u32(sp + 32, R(7));
        R(7) = gm_u32(R(23) + 32);
        R(0) = gm_u32(R(23) + 36);
        gm_set_u32(sp + 44, R(0));
        gm_set_u32(sp + 40, R(7));
        R(7) = gm_u32(R(23) + 40);
        R(0) = gm_u32(R(23) + 44);
        gm_set_u32(sp + 52, R(0));
        gm_set_u32(sp + 48, R(7));
        BL(0x800BF950u, hle_fn_800BF6E0);
    }
    R(11) = sp + 144;
}

/* 0x800BF970: (by use) */
static void lf_800bf970(GM_CTX) {
    I2_FN(0x800BF970u);
    gptr sp = gm_frame_sp;
    NV_R(31, (R(3) + 8316));
    NV_R(30, (R(3) + 8844));
    NV_R(29, R(5));
    NV_R(28, R(4));
    for (;;) {
        R(0) = R(29) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(28) + 0);
            R(3) = R(31);
            R(0) = gm_u32(R(28) + 4);
            R(4) = sp + 8;
            gm_set_u32(sp + 12, R(0));
            gm_set_u32(sp + 8, R(5));
            R(5) = gm_u32(R(28) + 8);
            R(0) = gm_u32(R(28) + 12);
            gm_set_u32(sp + 20, R(0));
            gm_set_u32(sp + 16, R(5));
            R(5) = gm_u32(R(28) + 16);
            R(0) = gm_u32(R(28) + 20);
            gm_set_u32(sp + 28, R(0));
            gm_set_u32(sp + 24, R(5));
            R(5) = gm_u32(R(28) + 24);
            R(0) = gm_u32(R(28) + 28);
            gm_set_u32(sp + 36, R(0));
            gm_set_u32(sp + 32, R(5));
            R(5) = gm_u32(R(28) + 32);
            R(0) = gm_u32(R(28) + 36);
            gm_set_u32(sp + 44, R(0));
            gm_set_u32(sp + 40, R(5));
            R(5) = gm_u32(R(28) + 40);
            R(0) = gm_u32(R(28) + 44);
            gm_set_u32(sp + 52, R(0));
            gm_set_u32(sp + 48, R(5));
            BL(0x800BFA10u, hle_fn_800BE880);
        }
        NV_R(31, (R(31) + 132));
        NV_R(29, rotl32(R(29), 31) & 0x7FFFFFFFu);
        if (CMPU(R(31), R(30)) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x800BFA40: (by use) */
static void lf_800bfa40(GM_CTX) {
    I2_FN(0x800BFA40u);
    NV_R(31, R(7));
    R(7) = R(8);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x800BFA6Cu, hle_fn_800BEA00);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x800BFA7Cu, hle_fn_800BEB50);
}

/* 0x800BFAA0: (by use) */
static void lf_800bfaa0(GM_CTX) {
    I2_FN(0x800BFAA0u);
    NV_R(31, R(6));
    R(6) = R(7);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x800BFAD4u, hle_fn_800BEF00);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    R(6) = R(31);
    BL(0x800BFAE8u, hle_fn_800BF3F0);
}

/* 0x800BFB10: (by use) */
static void lf_800bfb10(GM_CTX) {
    I2_FN(0x800BFB10u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    NV_R(31, R(3));
    LFS(2, R(4) + 4);
    NV_R(29, R(5));
    LFS(3, R(4) + 8);
    NV_R(28, R(6));
    NV_R(25, R(7));
    NV_R(26, R(8));
    R(3) = sp + 112;
    BL(0x800BFB4Cu, hle_PSMTXTrans);
    gm_set_u16(sp + 8, R(26));
    R(3) = sp + 112;
    R(4) = sp + 8;
    BL(0x800BFB5Cu, hle_applyRotationZ__4mMtxFPs);
    NV_R(26, gm_u32(sp + 112));
    R(5) = R(29);
    NV_R(27, gm_u32(sp + 116));
    R(6) = R(28);
    NV_R(30, gm_u32(sp + 120));
    R(3) = R(31);
    NV_R(29, gm_u32(sp + 124));
    R(4) = sp + 64;
    NV_R(28, gm_u32(sp + 128));
    R(12) = gm_u32(sp + 132);
    R(11) = gm_u32(sp + 136);
    R(10) = gm_u32(sp + 140);
    R(9) = gm_u32(sp + 144);
    R(8) = gm_u32(sp + 148);
    R(7) = gm_u32(sp + 152);
    R(0) = gm_u32(sp + 156);
    gm_set_u32(sp + 64, R(26));
    gm_set_u32(sp + 68, R(27));
    gm_set_u32(sp + 72, R(30));
    gm_set_u32(sp + 76, R(29));
    gm_set_u32(sp + 80, R(28));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(0));
    BL(0x800BFBD0u, hle_fn_800BF7D0);
    NV_R(28, gm_u32(sp + 112));
    R(3) = R(31);
    NV_R(29, gm_u32(sp + 116));
    R(5) = R(25);
    NV_R(30, gm_u32(sp + 120));
    R(4) = sp + 16;
    NV_R(31, gm_u32(sp + 124));
    R(12) = gm_u32(sp + 128);
    R(11) = gm_u32(sp + 132);
    R(10) = gm_u32(sp + 136);
    R(9) = gm_u32(sp + 140);
    R(8) = gm_u32(sp + 144);
    R(7) = gm_u32(sp + 148);
    R(6) = gm_u32(sp + 152);
    R(0) = gm_u32(sp + 156);
    gm_set_u32(sp + 16, R(28));
    gm_set_u32(sp + 20, R(29));
    gm_set_u32(sp + 24, R(30));
    gm_set_u32(sp + 28, R(31));
    gm_set_u32(sp + 32, R(12));
    gm_set_u32(sp + 36, R(11));
    gm_set_u32(sp + 40, R(10));
    gm_set_u32(sp + 44, R(9));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 52, R(7));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(0));
    BL(0x800BFC40u, hle_fn_800BF970);
    R(11) = sp + 192;
}

/* 0x800BFC60: (by use) */
static void lf_800bfc60(GM_CTX) {
    I2_FN(0x800BFC60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    LFS(0, R(2) - 26864);
    R(0) = 0;
    gm_set_u8(R(3) + 17738, R(4));
    NV_R(28, R(4));
    ctx->f[31].u = ctx->f[1].u;
    R(8) = 0x80370000u;
    gm_set_u8(R(3) + 17739, R(5));
    NV_R(29, R(5));
    NV_R(31, R(7));
    NV_R(27, R(3));
    gm_set_u8(R(3) + 17740, R(6));
    NV_R(30, R(6));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    STFS(R(3) + 17724, 0);
    R(7) = 32;
    STFS(R(3) + 17728, 0);
    STFS(R(3) + 17732, 0);
    gm_set_u16(R(3) + 17736, R(0));
    R(5) = gm_u32(R(8) + 31816);
    BL(0x800BFCD0u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    ctx->f[1].u = ctx->f[31].u;
    R(4) = R(27);
    R(5) = R(28);
    R(6) = R(29);
    R(7) = R(30);
    R(8) = R(31);
    R(3) = R(27) + 28;
    BL(0x800BFCF0u, hle_fn_800BFA40);
    R(0) = gm_u32(R(13) - 21624);
    if (CMPS(R(0), 1) == 0) {
        ctx->f[1].u = ctx->f[31].u;
        R(4) = R(27);
        R(5) = R(28);
        R(6) = R(29);
        R(7) = R(30);
        R(8) = R(31);
        R(3) = R(27) + 8876;
        BL(0x800BFD1Cu, hle_fn_800BFA40);
    }
    R(3) = R(27);
    BL(0x800BFD24u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(30);
    R(7) = R(31);
    R(3) = R(27) + 28;
    BL(0x800BFD3Cu, hle_fn_800BFAA0);
    R(0) = gm_u32(R(13) - 21624);
    if (CMPS(R(0), 1) == 0) {
        R(4) = R(28);
        R(5) = R(29);
        R(6) = R(30);
        R(7) = R(31);
        R(3) = R(27) + 8876;
        BL(0x800BFD60u, hle_fn_800BFAA0);
    }
    R(11) = sp + 32;
}

/* 0x800BFD80: (by use) */
static void lf_800bfd80(GM_CTX) {
    I2_FN(0x800BFD80u);
    gptr sp = gm_frame_sp;
    NV_R(31, gm_u8(R(3) + 17738));
    NV_R(27, R(3));
    NV_R(30, gm_u8(R(3) + 17739));
    R(4) = R(3) + 17724;
    NV_R(29, gm_u8(R(3) + 17740));
    R(5) = R(31);
    NV_R(28, (uint32_t)(int16_t)gm_u16(R(3) + 17736));
    R(6) = R(30);
    R(7) = R(29);
    R(3) = R(3) + 28;
    R(8) = R(28);
    BL(0x800BFDC4u, hle_fn_800BFB10);
    R(0) = gm_u32(R(13) - 21624);
    if (CMPS(R(0), 1) == 0) {
        LFS(1, R(27) + 17732);
        R(3) = gm_u32(R(13) - 22704);
        LFS(2, R(27) + 17728);
        LFS(3, R(27) + 17724);
        R(3) = (R(3) + 0x90000u);
        LFS(0, R(2) - 26864);
        STFS(sp + 8, 3);
        cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        LFS(0, R(3) - 352);
        if (CR_BIT(ctx, 0)) {
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
            STFS(sp + 8, 0);
        } else {
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
            STFS(sp + 8, 0);
        }
        R(5) = R(31);
        R(6) = R(30);
        R(7) = R(29);
        R(8) = R(28);
        R(3) = R(27) + 8876;
        R(4) = sp + 8;
        BL(0x800BFE30u, hle_fn_800BFB10);
    }
    R(11) = sp + 48;
}

/* 0x800BFE50: (by use) */
static void lf_800bfe50(GM_CTX) {
    R(4) = 0x80360000u;
    LFS(0, R(2) - 26832);
    R(3) = R(4) - 29200;
    STFS(R(4) + -29200, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
}

/* 0x800BFE70: (by use) */
static void lf_800bfe70(GM_CTX) {
    LFS(1, R(2) - 26808);
    R(0) = 0;
    LFS(0, R(2) - 26804);
    STFS(R(3) + 0, 1);
    STFS(R(3) + 4, 0);
    gm_set_u16(R(3) + 8, R(0));
    gm_set_u8(R(3) + 10, R(0));
}

/* 0x800BFE90: (by use) */
static void lf_800bfe90(GM_CTX) {
    I2_FN(0x800BFE90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 10);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(31, R(3) + 4);
        LFS(0, R(2) - 26800);
        LFS(1, R(2) - 26796);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[31].d * ctx->f[0].d);
        LFS(0, R(2) - 26808);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
        ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d - ctx->f[2].d);
        if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            ctx->f[31].u = ctx->f[0].u;
        }
        LFS(0, R(2) - 26808);
        if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), !CR_BIT(ctx, 2))) {
            R(5) = gm_u16(R(3) + 8);
            R(4) = sp + 8;
            R(5) = R(5) + 4096;
            gm_set_u16(R(3) + 8, R(5));
            gm_set_u16(sp + 8, R(5));
            { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(2) - 26792);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
            BL(0x800BFF10u, hle_CosFIdx__Q24nw4r4mathFf);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
            LFS(0, R(2) - 26804);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        } else {
            R(0) = 2;
            gm_set_u8(R(3) + 10, R(0));
            LFS(0, R(2) - 26804);
        }
        STFS(R(31) + 4, 31);
        STFS(R(31) + 0, 0);
    } else {
        if (CMPU(R(0), 0x3u) == 0) {
            LFS(2, R(3) + 0);
            LFS(1, R(2) - 26788);
            LFS(0, R(2) - 26784);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(3) + 10, R(0));
                LFS(2, R(2) - 26808);
            }
            STFS(R(3) + 0, 2);
        }
    }
}

/* 0x800BFF90: (by use) */
static void lf_800bff90(GM_CTX) {
    LFS(1, R(2) - 26808);
    R(4) = 8192;
    LFS(0, R(2) - 26804);
    R(0) = 1;
    STFS(R(3) + 0, 1);
    STFS(R(3) + 4, 0);
    gm_set_u16(R(3) + 8, R(4));
    gm_set_u8(R(3) + 10, R(0));
}

/* 0x800BFFC0: (by use) */
static void lf_800bffc0(GM_CTX) {
    LFS(1, R(2) - 26808);
    LFS(0, R(3) + 0);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2))) {
        R(0) = 3;
        gm_set_u8(R(3) + 10, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(3) + 10, R(0));
    }
}

/* 0x800BFFF0: (by use) */
static void lf_800bfff0(GM_CTX) {
    LFS(0, R(2) - 26804);
    R(0) = 2;
    STFS(R(3) + 0, 0);
    gm_set_u8(R(3) + 10, R(0));
}

/* 0x800C0010: (by use) */
static void lf_800c0010(GM_CTX) {
    I2_FN(0x800C0010u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[3].u;
    ctx->f[30].u = ctx->f[2].u;
    ctx->f[29].u = ctx->f[1].u;
    NV_R(31, 0x80310000u);
    NV_R(31, (R(31) + 26112));
    R(5) = R(31) + 88;
    NV_R(29, R(4));
    R(4) = R(31) + 112;
    NV_R(28, R(3));
    STFS(R(3) + 448, 3);
    STFS(R(3) + 452, 3);
    STFS(R(3) + 456, 3);
    R(3) = gm_u32(R(13) - 22088);
    R(3) = R(3) + 4;
    BL(0x800C0074u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 0, R(3));
    R(0) = gm_u8(R(13) - 22264);
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 64;
        R(4) = gm_u32(R(2) - 26776);
        R(0) = 1;
        gm_set_u32(R(3) + 16, R(4));
        gm_set_u32(R(3) + 20, R(4));
        gm_set_u8(R(13) - 22264, R(0));
    }
    ctx->f[1].u = ctx->f[29].u;
    R(4) = R(29);
    ctx->f[2].u = ctx->f[30].u;
    R(5) = R(28);
    ctx->f[3].u = ctx->f[31].u;
    R(3) = R(28) + 4;
    R(6) = R(31) + 64;
    BL(0x800C00BCu, hle_fn_800BC2E0);
    R(3) = R(28);
    R(4) = R(31) + 128;
    BL(0x800C00C8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(5) = R(29);
    R(3) = R(28) + 340;
    R(4) = sp + 16;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x800C00ECu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 340;
    BL(0x800C00F4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28);
    R(4) = R(31) + 128;
    BL(0x800C0100u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(6) = R(29);
    R(3) = R(28) + 404;
    gm_set_u32(sp + 12, R(30));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(7) = 0;
    R(8) = 1;
    BL(0x800C0128u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(28) + 404;
    R(4) = R(28) + 340;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 1;
    BL(0x800C0144u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 340);
    R(3) = R(28) + 340;
    R(4) = R(28) + 404;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x800C015Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    ctx->f[1].u = ctx->f[30].u;
    R(3) = R(28) + 404;
    R(4) = 0;
    BL(0x800C016Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x800C01A0: (by use) */
static void lf_800c01a0(GM_CTX) {
    I2_FN(0x800C01A0u);
    LFS(1, R(2) - 26772);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 4;
    BL(0x800C01C8u, hle_drawWithMatrix__21SomethingAboutShroomsFfP4mMtx);
    R(4) = R(31);
    R(3) = R(30) + 340;
    BL(0x800C01D4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 340;
    R(4) = R(30) + 448;
    BL(0x800C01E0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(30) + 340);
    R(3) = R(30) + 340;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800C01F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800C0210: (by use) */
static void lf_800c0210(GM_CTX) {
    I2_FN(0x800C0210u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x800C0234u, hle_fn_800BC460);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(31) + 404;
    R(4) = 0;
    BL(0x800C0244u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x800C0260: (by use) */
static void lf_800c0260(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    LFS(2, R(4) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(3, R(5) + 0);
    LFS(0, R(4) + 8);
    LFS(4, R(4) + 12);
    if (!(CR_BIT(ctx, 2))) {
        ctx->f[3].u = ctx->f[3].u ^ 0x8000000000000000ull;
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
    }
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[3].d - ctx->f[0].d);
    LFS(1, R(2) - 26768);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[4].d - ctx->f[3].d);
    LFS(0, R(2) - 26764);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[6].d * ctx->f[1].d);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[5].d * ctx->f[1].d);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[6].d + ctx->f[0].d);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[5].d + ctx->f[0].d);
    if ((cr_fcmp(ctx, 0, ctx->f[6].d, ctx->f[5].d), !CR_BIT(ctx, 0))) {
        ctx->f[6].u = ctx->f[5].u;
    }
    if ((cr_fcmp(ctx, 0, ctx->f[6].d, ctx->f[2].d), CR_BIT(ctx, 1))) {
        ctx->f[6].u = ctx->f[2].u;
    }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[6].d);
    R(4) = 0;
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[4].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        ctx->f[3].u = ctx->f[4].u;
        LFS(6, R(2) - 26760);
        R(4) = 1;
    }
    if (CMPS(R(0), 0) != 0) {
        ctx->f[6].u = ctx->f[6].u ^ 0x8000000000000000ull;
        ctx->f[3].u = ctx->f[3].u ^ 0x8000000000000000ull;
    }
    STFS(R(5) + 0, 3);
    STFS(R(3) + 0, 6);
    R(3) = R(4);
}

/* 0x800C0310: (by use) */
static void lf_800c0310(GM_CTX) {
    I2_FN(0x800C0310u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80310000u);
    NV_R(31, (R(31) + 26264));
    R(5) = R(31) + 304;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 304);
    R(3) = R(31) + 112;
    R(6) = gm_u32(R(13) - 22088);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x800C0358u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = gm_u32(R(29) + 304);
    NV_R(31, (R(31) + 680));
    gm_set_u32(R(29) + 28, R(3));
    R(3) = R(29) + 28;
    R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    NV_R(30, rotl32(R(4), 2) & 0xFFFFFFFCu);
    R(4) = gm_u32(R(31) + R(0));
    BL(0x800C0378u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(5) = R(29);
    R(3) = R(29) + 32;
    R(4) = sp + 16;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x800C0398u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 32;
    BL(0x800C03A0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = R(30) + 1;
    R(3) = R(29) + 28;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(31) + R(0));
    BL(0x800C03B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(5) = R(29);
    R(3) = R(29) + 96;
    R(4) = sp + 12;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x800C03D4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 96;
    BL(0x800C03DCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = R(30) + 2;
    R(3) = R(29) + 28;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(31) + R(0));
    BL(0x800C03F0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(5) = R(29);
    R(3) = R(29) + 160;
    R(4) = sp + 8;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x800C0410u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 160;
    BL(0x800C0418u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
}

/* 0x800C0440: (by use) */
static void lf_800c0440(GM_CTX) {
    I2_FN(0x800C0440u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 100));
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 28688;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x800C0490u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = sp + 72;
    if (!(CR_BIT(ctx, 2))) {
        R(4) = R(31);
    } else {
        R(4) = 0;
    }
    R(5) = 0;
    BL(0x800C04BCu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x800C04C8u, hle_fn_8025C420);
    gm_set_u32(sp + 16, R(3));
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x800C04D8u, hle_fn_8023CC90);
    R(4) = 1;
    R(5) = 1;
    BL(0x800C04E4u, hle_GXInitTexObjWrapMode);
    R(3) = sp + 72;
    R(4) = 0;
    BL(0x800C04F0u, hle_fn_8025C470);
    LFS(2, R(2) - 26752);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 24;
    ctx->f[3].u = ctx->f[2].u;
    LFS(1, R(29) + 292);
    BL(0x800C0508u, hle_PSMTXScale);
    R(3) = sp + 12;
    R(5) = sp + 24;
    R(4) = 0;
    BL(0x800C0518u, hle_fn_8023CFA0);
}

/* 0x800C0540: (by use) */
static void lf_800c0540(GM_CTX) {
    LFS(1, R(2) - 26748);
    LFS(0, R(3) + 296);
    LFS(2, R(3) + 228);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(3, R(3) + 224);
    LFS(1, R(3) + 232);
    STFS(R(3) + 240, 2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 236, 0);
}

/* 0x800C0570: (by use) */
static void lf_800c0570(GM_CTX) {
    I2_FN(0x800C0570u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26748);
    NV_R(31, R(6));
    NV_R(30, R(4));
    LFS(0, R(3) + 296);
    R(0) = gm_u32(R(3) + 300);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(3, R(4) + 0);
    LFS(1, R(4) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    LFS(2, R(4) + 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(31, R(2) - 26744);
    } else {
        LFS(31, R(2) - 26740);
    }
    LFS(2, R(2) - 26748);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    LFS(1, R(3) + 296);
    LFS(0, R(2) - 26736);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d + ctx->f[0].d);
    if (CR_BIT(ctx, 2)) {
        gm_set_u16(sp + 14, R(6));
        R(3) = sp + 14;
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(2) - 26732);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
        BL(0x800C060Cu, hle_CosFIdx__Q24nw4r4mathFf);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
        LFS(0, sp + 16);
        R(3) = sp + 12;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(R(30) + 0, 0);
        gm_set_u16(sp + 12, R(31));
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(2) - 26732);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
        BL(0x800C0634u, hle_SinFIdx__Q24nw4r4mathFf);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
        LFS(0, sp + 20);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(R(30) + 4, 0);
    } else {
        gm_set_u16(sp + 10, R(6));
        R(3) = sp + 10;
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(2) - 26732);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
        BL(0x800C0660u, hle_CosFIdx__Q24nw4r4mathFf);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
        LFS(0, sp + 16);
        R(3) = sp + 8;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
        STFS(R(30) + 0, 0);
        gm_set_u16(sp + 8, R(31));
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(2) - 26732);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
        BL(0x800C0688u, hle_SinFIdx__Q24nw4r4mathFf);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
        LFS(0, sp + 20);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
        STFS(R(30) + 4, 0);
    }
}

/* 0x800C06C0: (by use) */
static void lf_800c06c0(GM_CTX) {
    I2_FN(0x800C06C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x800C06ECu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = R(31);
    BL(0x800C06F4u, hle_fn_800C0310);
    R(3) = R(31);
    BL(0x800C06FCu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
    R(3) = gm_u32(R(31) + 300);
    if (CMPS(R(3), 2) > 0) {
        R(3) = R(3) - 2;
        R(0) = 0x43300000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(3));
        { uint32_t ea_ = R(2) - 26720; ctx->f[1].u = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(R(31) + 292, 0);
    } else {
        LFS(0, R(2) - 26728);
        STFS(R(31) + 292, 0);
    }
}

/* 0x800C0750: (by use) */
static void lf_800c0750(GM_CTX) {
    I2_FN(0x800C0750u);
    LFS(0, R(2) - 26728);
    LFS(4, R(4) + 0);
    NV_R(31, R(3));
    LFS(3, R(4) + 4);
    LFS(2, R(3) + 292);
    STFS(R(3) + 224, 4);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    LFS(0, R(4) + 8);
    STFS(R(3) + 228, 3);
    STFS(R(3) + 232, 0);
    STFS(R(3) + 296, 1);
    if (!(CR_BIT(ctx, 2))) {
        BL(0x800C0794u, hle_fn_800C0540);
        R(3) = R(31);
        BL(0x800C079Cu, hle_fn_800C0440);
    }
}

/* 0x800C07B0: (by use) */
static void lf_800c07b0(GM_CTX) {
    I2_FN(0x800C07B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = sp + 76;
    NV_R(31, R(3));
    LFS(1, R(3) + 232);
    LFS(0, R(3) + 256);
    LFS(3, R(3) + 228);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(2, R(3) + 252);
    LFS(1, R(3) + 224);
    LFS(0, R(3) + 248);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(sp + 80, 2);
    STFS(sp + 76, 0);
    STFS(sp + 84, 4);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 284);
    gm_set_u16(sp + 44, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 286);
    gm_set_u16(sp + 46, R(0));
    R(6) = (uint32_t)(int16_t)gm_u16(R(3) + 288);
    gm_set_u16(sp + 48, R(6));
    BL(0x800C0818u, hle_fn_800C0570);
    LFS(0, R(2) - 26752);
    R(3) = sp + 76;
    STFS(sp + 88, 0);
    R(4) = sp + 44;
    R(5) = 1;
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    BL(0x800C0838u, hle_fn_80064AF0);
    LFS(3, sp + 84);
    R(3) = sp + 104;
    LFS(2, sp + 80);
    LFS(1, sp + 76);
    BL(0x800C084Cu, hle_PSMTXTrans);
    R(0) = gm_u16(sp + 46);
    R(3) = sp + 104;
    gm_set_u16(sp + 40, R(0));
    R(4) = sp + 40;
    BL(0x800C0860u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 44);
    R(3) = sp + 104;
    gm_set_u16(sp + 36, R(0));
    R(4) = sp + 36;
    BL(0x800C0874u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 48);
    R(3) = sp + 104;
    gm_set_u16(sp + 32, R(0));
    R(4) = sp + 32;
    BL(0x800C0888u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 32;
    R(4) = sp + 104;
    BL(0x800C0894u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 32;
    R(4) = sp + 88;
    BL(0x800C08A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 32;
    R(4) = 0;
    BL(0x800C08ACu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 32);
    R(3) = R(31) + 32;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800C08C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(4, R(31) + 292);
    LFS(0, R(2) - 26728);
    if ((cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[0].d), !CR_BIT(ctx, 2))) {
        LFS(2, R(31) + 244);
        R(3) = sp + 76;
        LFS(1, R(31) + 256);
        R(4) = sp + 44;
        LFS(3, R(31) + 240);
        R(5) = 1;
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d + ctx->f[1].d);
        LFS(0, R(31) + 252);
        LFS(2, R(31) + 236);
        LFS(1, R(31) + 248);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[0].d);
        LFS(0, R(2) - 26752);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(sp + 68, 3);
        STFS(sp + 64, 1);
        STFS(sp + 72, 5);
        STFS(sp + 76, 1);
        STFS(sp + 80, 3);
        STFS(sp + 84, 5);
        STFS(sp + 92, 0);
        STFS(sp + 96, 0);
        STFS(sp + 88, 4);
        BL(0x800C092Cu, hle_fn_80064AF0);
        LFS(3, sp + 84);
        R(3) = sp + 104;
        LFS(2, sp + 80);
        LFS(1, sp + 76);
        BL(0x800C0940u, hle_PSMTXTrans);
        R(0) = gm_u16(sp + 46);
        R(3) = sp + 104;
        gm_set_u16(sp + 28, R(0));
        R(4) = sp + 28;
        BL(0x800C0954u, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(sp + 44);
        R(3) = sp + 104;
        gm_set_u16(sp + 24, R(0));
        R(4) = sp + 24;
        BL(0x800C0968u, hle_applyRotationX__4mMtxFPs);
        R(0) = gm_u16(sp + 48);
        R(3) = sp + 104;
        gm_set_u16(sp + 20, R(0));
        R(4) = sp + 20;
        BL(0x800C097Cu, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(31) + 96;
        R(4) = sp + 104;
        BL(0x800C0988u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 96;
        R(4) = sp + 88;
        BL(0x800C0994u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 96;
        R(4) = 0;
        BL(0x800C09A0u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31) + 96;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800C09B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 232);
    R(3) = R(31);
    LFS(0, R(31) + 256);
    R(4) = sp + 76;
    LFS(3, R(31) + 228);
    R(5) = 1;
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(2, R(31) + 252);
    LFS(1, R(31) + 224);
    LFS(0, R(31) + 248);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    STFS(sp + 60, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    R(6) = (uint32_t)(int16_t)gm_u16(sp + 48);
    STFS(sp + 56, 2);
    STFS(sp + 52, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 2);
    STFS(sp + 84, 4);
    BL(0x800C0A04u, hle_fn_800C0570);
    R(0) = gm_u32(R(31) + 300);
    if (CMPS(R(0), 1) == 0) {
        LFS(1, sp + 84);
        LFS(0, R(2) - 26744);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 84, 0);
    }
    LFS(0, R(2) - 26752);
    R(3) = sp + 76;
    STFS(sp + 88, 0);
    R(4) = sp + 44;
    R(5) = 1;
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    BL(0x800C0A40u, hle_fn_80064AF0);
    LFS(3, sp + 84);
    R(3) = sp + 104;
    LFS(2, sp + 80);
    LFS(1, sp + 76);
    BL(0x800C0A54u, hle_PSMTXTrans);
    R(0) = gm_u16(sp + 46);
    R(3) = sp + 104;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x800C0A68u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 44);
    R(3) = sp + 104;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x800C0A7Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 48);
    R(3) = sp + 104;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x800C0A90u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 160;
    R(4) = sp + 104;
    BL(0x800C0A9Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 160;
    R(4) = sp + 88;
    BL(0x800C0AA8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 160;
    R(4) = 0;
    BL(0x800C0AB4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 160);
    R(3) = R(31) + 160;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800C0AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800C0AE0: (by use) */
static void lf_800c0ae0(GM_CTX) {
    I2_FN(0x800C0AE0u);
    gptr sp = gm_frame_sp;
    BL(0x800C0AF8u, hle_fn_80164B60);
    R(0) = gm_u16(R(3) + 2);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) > 0) {
        R(0) = gm_u32(R(3) + 12);
        gm_set_u32(sp + 20, R(0));
        gm_set_u32(sp + 16, R(3));
    } else {
        R(0) = 0;
        gm_set_u32(sp + 16, R(3));
        gm_set_u32(sp + 20, R(0));
    }
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x800C0B30u, hle_fn_8025FDC0);
    R(5) = 128;
    R(0) = 255;
    gm_set_u8(sp + 12, R(5));
    R(4) = sp + 12;
    R(3) = 0;
    gm_set_u8(sp + 13, R(5));
    gm_set_u8(sp + 14, R(5));
    gm_set_u8(sp + 15, R(0));
    BL(0x800C0B54u, hle_fn_800C0CF0);
    NV_R(30, 0);
    for (;;) {
        R(4) = R(30);
        R(3) = sp + 16;
        R(5) = (uint32_t)-1;
        BL(0x800C0B68u, hle_fn_8025FD50);
        NV_R(30, (R(30) + 1));
        if (CMPU(R(30), 0x8u) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = sp + 16;
    R(4) = 0;
    R(5) = 0;
    BL(0x800C0B84u, hle_fn_8025FD50);
    NV_R(31, gm_u32(R(31) + 4));
    R(3) = R(31);
    BL(0x800C0B90u, hle_fn_8025F420);
    LFS(2, R(2) - 26712);
    R(0) = (uint32_t)-1;
    LFS(1, R(2) - 26708);
    R(3) = sp + 24;
    LFS(0, R(2) - 26704);
    gm_set_u32(sp + 8, R(0));
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x800C0BB8u, hle_fn_80170980);
    R(4) = sp + 8;
    R(5) = sp + 24;
    R(3) = 0;
    BL(0x800C0BC8u, hle_fn_800C0BF0);
    R(0) = gm_u32(R(31) + 0);
    R(3) = 1;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(31) + 0, R(0));
}

/* 0x800C0BF0: (by use) */
static void lf_800c0bf0(GM_CTX) {
    I2_FN(0x800C0BF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, R(5));
    NV_R(29, R(4));
    BL(0x800C0C18u, hle_fn_80164B60);
    if (CMPS(R(31), 0) >= 0 && (R(0) = gm_u16(R(3) + 0), CMPU(R(31), R(0)) < 0)) {
        R(5) = (uint32_t)((int32_t)R(31) * 68);
        NV_R(31, gm_u32(R(3) + 4));
        R(0) = gm_u32(R(29) + 0);
        R(4) = sp + 8;
        gm_set_u32(sp + 8, R(0));
        NV_R(31, R(31) + R(5));
        R(3) = R(31);
        BL(0x800C0C54u, hle_fn_8025F440);
        R(3) = R(30);
        BL(0x800C0C5Cu, hle_fn_80170980);
        LFS(1, R(30) + 0);
        R(3) = R(31);
        LFS(2, R(30) + 4);
        LFS(3, R(30) + 8);
        BL(0x800C0C70u, hle_fn_8025F4B0);
        LFS(0, R(30) + 8);
        R(3) = R(31);
        LFS(4, R(2) - 26700);
        LFS(1, R(30) + 4);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[4].d);
        LFS(0, R(30) + 0);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[4].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[4].d);
        STFS(sp + 20, 3);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        BL(0x800C0CA0u, hle_fn_8025F470);
        LFS(2, R(2) - 26712);
        R(3) = R(31);
        LFS(1, R(2) - 26708);
        ctx->f[3].u = ctx->f[2].u;
        BL(0x800C0CB4u, hle_fn_8025F530);
        LFS(2, R(2) - 26712);
        R(3) = R(31);
        LFS(1, R(2) - 26708);
        ctx->f[3].u = ctx->f[2].u;
        BL(0x800C0CC8u, hle_fn_8025F5B0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x800C0CF0: (by use) */
static void lf_800c0cf0(GM_CTX) {
    I2_FN(0x800C0CF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800C0D10u, hle_fn_80164B60);
    if (CMPS(R(30), 0) >= 0 && (R(0) = gm_u16(R(3) + 0), CMPU(R(30), R(0)) < 0)) {
        R(5) = gm_u32(R(3) + 8);
        R(4) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(0) = gm_u8(R(31) + 0);
        R(3) = 1;
        { uint32_t ea_ = R(5) + R(4); gm_set_u8(ea_, R(0)); R(5) = ea_; }
        R(0) = gm_u8(R(31) + 1);
        gm_set_u8(R(5) + 1, R(0));
        R(0) = gm_u8(R(31) + 2);
        gm_set_u8(R(5) + 2, R(0));
        R(0) = gm_u8(R(31) + 3);
        gm_set_u8(R(5) + 3, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x800C0D70: (by use) */
static void lf_800c0d70(GM_CTX) {
    I2_FN(0x800C0D70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80080000u;
    R(5) = 0x80000000u;
    NV_R(22, R(3));
    R(6) = 8;
    R(4) = R(4) - 2048;
    R(5) = R(5) + 28144;
    R(7) = 7;
    BL(0x800C0DA4u, hle___construct_array);
    R(3) = 0x80310000u;
    NV_R(25, 0x80310000u);
    NV_R(24, (R(22) + 112));
    NV_R(26, 0x80300000u);
    NV_R(27, 0x80310000u);
    NV_R(28, 0x80310000u);
    R(3) = R(3) + 27608;
    NV_R(25, (R(25) + 27720));
    NV_R(26, (R(26) - 5384));
    NV_R(27, (R(27) + 27768));
    NV_R(28, (R(28) + 27792));
    NV_R(29, 0);
    NV_R(30, 0x80370000u);
    gm_set_u32(R(22) + 108, R(3));
    R(5) = R(24) + 8;
    R(4) = R(24) + 4;
    gm_set_u32(R(22) + 112, R(25));
    R(3) = R(24) + 24;
    R(6) = R(30) + 31236;
    gm_set_u32(R(22) + 116, R(26));
    gm_set_u32(R(22) + 120, R(27));
    gm_set_u32(R(22) + 124, R(28));
    gm_set_u32(R(22) + 128, R(22));
    gm_set_u32(R(22) + 132, R(29));
    BL(0x800C0E08u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(31, 0x80310000u);
    NV_R(23, (R(22) + 172));
    NV_R(31, (R(31) + 27672));
    gm_set_u32(R(22) + 172, R(25));
    R(5) = R(23) + 8;
    R(4) = R(23) + 4;
    gm_set_u32(R(24) + 0, R(31));
    R(3) = R(23) + 24;
    R(6) = R(30) + 31236;
    gm_set_u32(R(22) + 176, R(26));
    gm_set_u32(R(22) + 180, R(27));
    gm_set_u32(R(22) + 184, R(28));
    gm_set_u32(R(22) + 188, R(22));
    gm_set_u32(R(22) + 192, R(29));
    BL(0x800C0E44u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(4) = 0x80310000u;
    R(0) = R(24);
    R(4) = R(4) + 27544;
    gm_set_u32(R(23) + 0, R(31));
    R(11) = sp + 48;
    R(3) = R(22);
    gm_set_u32(R(22) + 232, R(0));
    gm_set_u32(R(22) + 108, R(4));
}

/* 0x800C0E80: (by use) */
static void ln_800c0e80(GM_CTX) {
    I2_FN(0x800C0E80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (!(CR_BIT(ctx, 2))) {
            { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
            if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                if (CMPS(R(3), 0) != 0) {
                    R(4) = 0;
                    BL(0x800C0EC4u, hle___dt__15dStateMgrBase_cFv);
                }
            }
            { uint32_t a_ = R(30); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
            if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                if (CMPS(R(3), 0) != 0) {
                    R(4) = 0;
                    BL(0x800C0EE0u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800C0EF0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800C0F10: (by use) */
static void ln_800c0f10(GM_CTX) {
    I2_FN(0x800C0F10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0;
                BL(0x800C0F50u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        { uint32_t a_ = R(30); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0;
                BL(0x800C0F6Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800C0F7Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800C0FA0: (by use) */
static void ln_800c0fa0(GM_CTX) {
    I2_FN(0x800C0FA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (!(CR_BIT(ctx, 2))) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0;
                BL(0x800C0FD8u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800C0FE8u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800C1010: (by use) */
static void ln_800c1010(GM_CTX) {
    I2_FN(0x800C1010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x800C1044u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800C1054u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800C1070: (by use) */
static void ln_800c1070(GM_CTX) {
    I2_FN(0x800C1070u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x800C1098u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800C10B0: (by use) */
static void ln_800c10b0(GM_CTX) {
    I2_FN(0x800C10B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x800C10D8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800C10F0: (by use) */
static void ln_800c10f0(GM_CTX) {
    I2_FN(0x800C10F0u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(4));
    NV_R(30, R(6));
    NV_R(29, R(3));
    gm_set_u8(R(3) + 105, R(5));
    BL(0x800C1128u, hle_fn_800C1810);
    LFS(5, R(31) + 0);
    R(0) = 0x43300000u;
    LFS(4, R(31) + 4);
    NV_R(31, 0);
    LFS(3, R(2) - 26696);
    R(4) = 0x80360000u;
    LFS(6, R(2) - 26692);
    R(3) = R(29) + 108;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d / ctx->f[3].d);
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = R(2) - 26688; ctx->f[2].u = ld64(base, ea_); }
    R(4) = R(4) - 29168;
    gm_set_u32(sp + 32, R(0));
    STFS(R(29) + 56, 6);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d / ctx->f[3].d);
    STFS(R(29) + 60, 6);
    STFS(R(29) + 64, 5);
    STFS(R(29) + 68, 4);
    STFS(R(29) + 72, 5);
    STFS(R(29) + 76, 4);
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    STFS(R(29) + 96, 31);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = sp + 24; st64(base, ea_, ctx->f[0].u); }
    R(5) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 28);
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(5));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    { uint32_t ea_ = sp + 16; ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    gm_set_u16(R(29) + 100, R(31));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    gm_set_u8(R(29) + 102, R(30));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    gm_set_u8(R(29) + 104, R(31));
    STFS(R(29) + 80, 1);
    STFS(R(29) + 84, 0);
    R(12) = gm_u32(R(29) + 108);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x800C11E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u8(R(29) + 103, R(31));
}

/* 0x800C1210: (by use) */
static void ln_800c1210(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C1230: (by use) */
static void ln_800c1230(GM_CTX) {
    I2_FN(0x800C1230u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 103);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 108; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x800C1260u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 64);
        LFS(0, R(31) + 68);
        STFS(R(31) + 72, 1);
        STFS(R(31) + 76, 0);
    }
}

/* 0x800C1290: (by use) */
static void ln_800c1290(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C12B0: (by use) */
static void ln_800c12b0(GM_CTX) {
    LFS(0, R(4) + 68);
    LFS(1, R(4) + 64);
    STFS(R(3) + 0, 1);
    STFS(R(3) + 4, 0);
}

/* 0x800C12D0: (by use) */
static void ln_800c12d0(GM_CTX) {
    LFS(1, R(4) + 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 64, 1);
    STFS(R(3) + 68, 0);
}

/* 0x800C12F0: (by use) */
static void ln_800c12f0(GM_CTX) {
    I2_FN(0x800C12F0u);
    gptr sp = gm_frame_sp;
    ctx->f[28].u = ctx->f[2].u;
    ctx->f[27].u = ctx->f[1].u;
    NV_R(29, R(3));
    R(4) = R(29);
    LFS(31, R(3) + 96);
    R(3) = sp + 48;
    BL(0x800C134Cu, hle_fn_800C12B0);
    ctx->f[0].u = ctx->f[28].u & ~0x8000000000000000ull;
    LFS(29, sp + 48);
    R(4) = R(29);
    R(3) = sp + 40;
    ctx->f[30].d = frsp(ctx->f[0].d);
    BL(0x800C1364u, hle_fn_800C12B0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[27].d - ctx->f[29].d);
    LFS(0, R(2) - 26680);
    LFS(28, sp + 44);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        ctx->f[1].u = ctx->f[28].u;
    } else {
        if ((cr_fcmp(ctx, 0, ctx->f[27].d, ctx->f[29].d), CR_BIT(ctx, 1))) {
            ctx->f[1].u = ctx->f[30].u;
            R(3) = R(29);
            BL(0x800C139Cu, hle_fn_800C1510);
            NV_R(30, 16384);
            NV_R(31, 0x80360000u);
            for (;;) {
                cr_fcmp(ctx, 0, ctx->f[29].d, ctx->f[27].d);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!(CR_BIT(ctx, 2))) {
                    break;
                } else {
                    GM_LOOP();
                    R(12) = gm_u32(R(29) + 108);
                    R(3) = R(29) + 108;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C13BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = R(31) - 29104;
                    R(12) = gm_u32(R(12) + 16);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C13D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(29);
                        BL(0x800C13E0u, hle_fn_800C1230);
                        { uint32_t a_ = R(30); R(30) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(30) < a_; }
                        if (CMPS(R(30), 0) != 0) {
                            R(4) = R(29);
                            R(3) = sp + 32;
                            BL(0x800C13F4u, hle_fn_800C12B0);
                            LFS(29, sp + 32);
                            R(4) = R(29);
                            R(3) = sp + 24;
                            BL(0x800C1404u, hle_fn_800C12B0);
                            LFS(28, sp + 28);
                            continue;
                        }
                    }
                }
                break;
            }
        } else {
            ctx->f[1].u = ctx->f[30].u ^ 0x8000000000000000ull;
            R(3) = R(29);
            BL(0x800C1424u, hle_fn_800C1510);
            NV_R(30, 16384);
            NV_R(31, 0x80360000u);
            for (;;) {
                cr_fcmp(ctx, 0, ctx->f[29].d, ctx->f[27].d);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    GM_LOOP();
                    R(12) = gm_u32(R(29) + 108);
                    R(3) = R(29) + 108;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C1444u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = R(31) - 29104;
                    R(12) = gm_u32(R(12) + 16);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C1458u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(29);
                        BL(0x800C1468u, hle_fn_800C1230);
                        { uint32_t a_ = R(30); R(30) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(30) < a_; }
                        if (CMPS(R(30), 0) != 0) {
                            R(4) = R(29);
                            R(3) = sp + 16;
                            BL(0x800C147Cu, hle_fn_800C12B0);
                            LFS(29, sp + 16);
                            R(4) = R(29);
                            R(3) = sp + 8;
                            BL(0x800C148Cu, hle_fn_800C12B0);
                            LFS(28, sp + 12);
                            continue;
                        }
                    }
                }
                break;
            }
        }
        ctx->f[1].u = ctx->f[31].u;
        R(3) = R(29);
        BL(0x800C14A8u, hle_fn_800C1510);
        ctx->f[1].u = ctx->f[28].u;
    }
}

/* 0x800C14F0: (by use) */
static void ln_800c14f0(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C1510: (by use) */
static void ln_800c1510(GM_CTX) {
    R(0) = gm_u8(R(3) + 104);
    if (CMPS(R(0), 0) != 0) {
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    }
    STFS(R(3) + 96, 1);
}

/* 0x800C1530: (by use) */
static void ln_800c1530(GM_CTX) {
    R(0) = gm_u8(R(3) + 104);
    R(4) = gm_u16(R(3) + 100);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = R(4) + 16384;
    R(3) = R(0) & 0xFFFFu;
    if (!(CR_BIT(ctx, 2))) {
        R(0) = R(4) - 16384;
        R(3) = R(0) & 0xFFFFu;
    }
}

/* 0x800C1560: (by use) */
static void ln_800c1560(GM_CTX) {
    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    LFS(0, R(4) + 0);
    STFS(R(3) + R(0), 0);
    R(3) = R(3) + R(0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 4, 0);
}

/* 0x800C1580: (by use) */
static void ln_800c1580(GM_CTX) {
    I2_FN(0x800C1580u);
    gptr sp = gm_frame_sp;
    { uint32_t ea_ = R(2) - 26672; ctx->f[2].u = ld64(base, ea_); }
    NV_R(31, 0x80360000u);
    NV_R(31, (R(31) - 29184));
    NV_R(29, R(3));
    LFS(1, R(3) + 64);
    BL(0x800C15B0u, hle_fmod);
    { uint32_t ea_ = R(2) - 26664; ctx->f[0].u = ld64(base, ea_); }
    NV_R(30, 0);
    gm_set_u8(R(29) + 106, R(30));
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
        { uint32_t ea_ = R(2) - 26656; ctx->f[0].u = ld64(base, ea_); }
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            LFS(0, R(29) + 64);
            R(0) = 0x43300000u;
            LFS(4, R(2) - 26696);
            LFS(5, R(29) + 68);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d / ctx->f[4].d);
            gm_set_u32(sp + 24, R(0));
            { uint32_t ea_ = R(2) - 26688; ctx->f[3].u = ld64(base, ea_); }
            gm_set_u32(sp + 40, R(0));
            LFS(1, R(2) - 26648);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d / ctx->f[4].d);
            ctx->f[2].u = fctiw_bits(ctx->f[2].d, 1);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            { uint32_t ea_ = sp + 16; st64(base, ea_, ctx->f[2].u); }
            R(0) = gm_u32(sp + 20);
            { uint32_t ea_ = sp + 32; st64(base, ea_, ctx->f[0].u); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            R(0) = gm_u32(sp + 36);
            { uint32_t ea_ = sp + 24; ctx->f[0].u = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 44, R(0));
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[3].d);
            { uint32_t ea_ = sp + 40; ctx->f[0].u = ld64(base, ea_); }
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d * ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d * ctx->f[0].d);
            STFS(sp + 8, 1);
            STFS(sp + 12, 2);
            BL(0x800C1648u, hle_fn_800C17A0);
            if (CMPU(R(3), 0x6u) == 0) {
                LFS(1, sp + 8);
                R(3) = R(29) + 108;
                LFS(0, sp + 12);
                R(4) = R(31) + 336;
                STFS(R(29) + 80, 1);
                STFS(R(29) + 84, 0);
                R(12) = gm_u32(R(29) + 108);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C1678u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                if (CMPU(R(3), 0x4u) == 0) {
                    LFS(1, sp + 8);
                    R(3) = R(29) + 108;
                    LFS(0, sp + 12);
                    R(4) = R(31) + 400;
                    STFS(R(29) + 80, 1);
                    STFS(R(29) + 84, 0);
                    R(12) = gm_u32(R(29) + 108);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C16ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    NV_R(30, 1);
                }
            }
        } else {
            NV_R(30, 1);
        }
    } else {
        NV_R(30, 1);
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + 108);
        R(3) = R(29) + 108;
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x800C16DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x800C1700: (by use) */
static void ln_800c1700(GM_CTX) {
    R(5) = 0x802F0000u;
    R(5) = R(5) + 4072;
    R(0) = R(5) + 16;
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(4) = gm_u32(R(5) + 0);
        if (CMPU(R(3), R(4)) == 0) {
            R(3) = 1;
            return;
        } else {
            R(5) = R(5) + 4;
            if (CMPU(R(5), R(0)) >= 0) {
                R(3) = 0;
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800C1740: (by use) */
static void ln_800c1740(GM_CTX) {
    R(5) = 0x802F0000u;
    R(5) = R(5) + 4088;
    R(0) = R(5) + 32;
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(4) = gm_u32(R(5) + 0);
        if (CMPU(R(3), R(4)) == 0) {
            R(3) = 1;
            return;
        } else {
            R(5) = R(5) + 4;
            if (CMPU(R(5), R(0)) >= 0) {
                R(3) = 0;
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800C1780: (by use) */
static void ln_800c1780(GM_CTX) {
    LFS(0, R(3) + 96);
    R(0) = gm_u8(R(3) + 104);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 104, R(0));
    STFS(R(3) + 96, 0);
}

/* 0x800C17A0: (by use) */
static void ln_800c17a0(GM_CTX) {
    I2_FN(0x800C17A0u);
    R(3) = 0;
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, 0);
    BL(0x800C17CCu, hle_getUnitType__5dBc_cFffUc);
    if (CMPS(R(3), 0) == 0) {
        ctx->f[1].u = ctx->f[30].u;
        R(3) = 0;
        ctx->f[2].u = ctx->f[31].u;
        BL(0x800C17E4u, hle_getUnitKind__5dBc_cFffUc);
        NV_R(31, R(3) & 0xFFu);
    }
    R(3) = R(31);
}

/* 0x800C1810: (by use) */
static void ln_800c1810(GM_CTX) {
    LFS(0, R(2) - 26692);
    R(6) = R(3) + 24;
    for (;;) {
        STFS(R(3) + 0, 0);
        STFS(R(3) + 4, 0);
        R(3) = R(3) + 8;
        if (CMPU(R(3), R(6)) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(0) = gm_u8(R(13) - 22256);
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(5) = 0x80360000u;
        LFS(1, R(2) - 26644);
        R(4) = R(5) - 27584;
        LFS(0, R(2) - 26640);
        R(0) = 1;
        STFS(R(5) + -27584, 1);
        STFS(R(4) + 4, 0);
        STFS(R(4) + 8, 0);
        STFS(R(4) + 12, 0);
        STFS(R(4) + 16, 1);
        STFS(R(4) + 20, 1);
        STFS(R(4) + 24, 0);
        STFS(R(4) + 28, 1);
        gm_set_u8(R(13) - 22256, R(0));
    }
    R(4) = 0x80360000u;
    R(0) = R(6) + 32;
    R(4) = R(4) - 27584;
    R(0) = R(0) | 0x0u;
    for (;;) {
        LFS(0, R(4) + 0);
        STFS(R(3) + 0, 0);
        LFS(0, R(4) + 4);
        R(4) = R(4) + 8;
        STFS(R(3) + 4, 0);
        R(3) = R(3) + 8;
        if (CMPU(R(3), R(0)) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x800C18B0: (by use) */
static void ln_800c18b0(GM_CTX) {
    I2_FN(0x800C18B0u);
    gptr sp = gm_frame_sp;
    { uint32_t ea_ = R(2) - 26688; ctx->f[31].u = ld64(base, ea_); }
    LFS(30, R(2) - 26696);
    NV_R(31, 0x43300000u);
    NV_R(29, (R(3) + 56));
    NV_R(28, R(3));
    NV_R(30, R(28));
    for (;;) {
        LFS(2, R(28) + 68);
        LFS(0, R(30) + 4);
        LFS(3, R(28) + 64);
        LFS(1, R(30) + 0);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
        gm_set_u32(sp + 24, R(31));
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[30].d);
        gm_set_u32(sp + 40, R(31));
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[30].d);
        ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = sp + 32; st64(base, ea_, ctx->f[0].u); }
        R(3) = gm_u32(sp + 20);
        R(0) = gm_u32(sp + 36);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(3));
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        { uint32_t ea_ = sp + 24; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = sp + 40; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d * ctx->f[1].d);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[30].d * ctx->f[0].d);
        STFS(sp + 8, 1);
        STFS(sp + 12, 2);
        BL(0x800C1968u, hle_fn_800C17A0);
        if (CMPU(R(3), 0x22u) == 0) {
            R(0) = gm_u8(R(28) + 105);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(28);
                BL(0x800C1984u, hle_fn_800C1780);
            }
            R(0) = 1;
            gm_set_u8(R(28) + 106, R(0));
            R(3) = 1;
            break;
        } else {
            NV_R(30, (R(30) + 8));
            if (CMPU(R(30), R(29)) >= 0) {
                R(3) = 0;
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800C19E0: (by use) */
static void ln_800c19e0(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    LFS(0, R(3) + 0);
    LFS(3, R(4) + 4);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(2, R(3) + 4);
    LFS(0, R(2) - 26692);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[0].d);
    STFS(sp + 8, 4);
    STFS(sp + 12, 2);
    if (!(CR_BIT(ctx, 2))) {
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d / ctx->f[4].d);
        R(3) = 1;
        STFS(R(5) + 0, 0);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
        STFS(R(6) + 0, 0);
    } else {
        R(3) = 0;
    }
}

/* 0x800C1A40: (by use) */
static void ln_800c1a40(GM_CTX) {
    if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
        ctx->f[4].u = ctx->f[2].u;
    } else {
        ctx->f[4].u = ctx->f[1].u;
        ctx->f[1].u = ctx->f[2].u;
    }
    LFS(0, R(2) - 26640);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[4].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2) && (cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x800C1A90: (by use) */
static void ln_800c1a90(GM_CTX) {
    I2_FN(0x800C1A90u);
    gptr sp = gm_frame_sp;
    LFS(3, R(3) + 0);
    ctx->f[31].u = ctx->f[2].u;
    LFS(2, R(3) + 4);
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, R(6));
    R(6) = sp + 8;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(29);
    LFS(4, R(4) + 0);
    LFS(0, R(4) + 4);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d - ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    STFS(R(4) + 0, 1);
    STFS(R(4) + 4, 0);
    R(4) = R(30);
    LFS(1, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    STFS(R(5) + 0, 1);
    STFS(R(5) + 4, 0);
    R(5) = sp + 12;
    BL(0x800C1B20u, hle_fn_800C19E0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, sp + 12);
        LFS(1, R(2) - 26692);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[30].d - ctx->f[0].d);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), !CR_BIT(ctx, 2))) {
            LFS(0, sp + 8);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[2].d);
            STFS(R(31) + 0, 0);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d * ctx->f[0].d);
            STFS(R(31) + 4, 0);
        } else {
            LFS(0, sp + 8);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 2))) {
                R(3) = 0;
                return;
            } else {
                LFS(0, R(30) + 0);
                STFS(R(31) + 0, 0);
                LFS(0, R(30) + 4);
                STFS(R(31) + 4, 0);
            }
        }
        LFS(3, R(31) + 0);
        LFS(0, R(2) - 26644);
        cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2) && (LFS(0, R(2) - 26640), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d), cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) && (LFS(1, R(29) + 0), LFS(2, R(30) + 0), BL(0x800C1BACu, hle_fn_800C1A40), CMPS(R(3), 0) != 0)) {
            LFS(3, R(31) + 0);
            R(3) = 1;
            LFS(2, R(28) + 0);
            LFS(1, R(31) + 4);
            LFS(0, R(28) + 4);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(31) + 0, 2);
            STFS(R(31) + 4, 0);
            return;
        }
    } else {
        LFS(1, R(30) + 0);
        LFS(0, R(2) - 26692);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2) && (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[30].d * ctx->f[1].d);
            STFS(R(31) + 0, 1);
            STFS(R(31) + 4, 3);
            LFS(1, R(29) + 4);
            LFS(2, R(30) + 4);
            BL(0x800C1C10u, hle_fn_800C1A40);
            if (CMPS(R(3), 0) != 0) {
                LFS(3, R(31) + 0);
                R(3) = 1;
                LFS(2, R(28) + 0);
                LFS(1, R(31) + 4);
                LFS(0, R(28) + 4);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                STFS(R(31) + 0, 2);
                STFS(R(31) + 4, 0);
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x800C1C80: (by use) */
static void ln_800c1c80(GM_CTX) {
    I2_FN(0x800C1C80u);
    gptr sp = gm_frame_sp;
    LFS(4, R(3) + 0);
    LFS(3, R(3) + 4);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    LFS(0, R(4) + 0);
    LFS(1, R(4) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[4].d);
    LFS(0, R(2) - 26692);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    STFS(R(4) + 0, 2);
    STFS(R(4) + 4, 1);
    LFS(2, R(5) + 0);
    LFS(1, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 1);
    LFS(1, R(4) + 0);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2)) && (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), !CR_BIT(ctx, 2))) {
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 0)) || (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), !CR_BIT(ctx, 0))) {
            LFS(0, R(4) + 0);
            LFS(1, R(2) - 26692);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2) || (LFS(0, R(5) + 0), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), !CR_BIT(ctx, 2))) {
                R(3) = R(29);
                R(4) = R(30);
                R(5) = sp + 12;
                R(6) = sp + 8;
                BL(0x800C1D58u, hle_fn_800C19E0);
                if (CMPS(R(3), 0) != 0) {
                    LFS(30, sp + 8);
                    LFS(0, R(2) - 26644);
                    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2) && (LFS(0, R(2) - 26640), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d), cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) && (ctx->f[3].u = ctx->f[30].u, LFS(1, R(29) + 4), LFS(2, R(30) + 4), BL(0x800C1D98u, hle_fn_800C1A40), CMPS(R(3), 0) != 0)) {
                        STFS(R(31) + 0, 30);
                        R(3) = 1;
                        return;
                    }
                } else {
                    LFS(1, R(30) + 0);
                    LFS(0, R(2) - 26692);
                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2)) && (LFS(1, R(30) + 4), cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) && (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
                        STFS(R(31) + 0, 1);
                        R(3) = 1;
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
    R(3) = R(29);
    R(4) = R(30);
    R(5) = sp + 12;
    R(6) = sp + 8;
    BL(0x800C1D58u, hle_fn_800C19E0);
    if (CMPS(R(3), 0) != 0) {
        LFS(30, sp + 8);
        LFS(0, R(2) - 26644);
        cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2) && (LFS(0, R(2) - 26640), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d), cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) && (ctx->f[3].u = ctx->f[30].u, LFS(1, R(29) + 4), LFS(2, R(30) + 4), BL(0x800C1D98u, hle_fn_800C1A40), CMPS(R(3), 0) != 0)) {
            STFS(R(31) + 0, 30);
            R(3) = 1;
            return;
        }
    } else {
        LFS(1, R(30) + 0);
        LFS(0, R(2) - 26692);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2)) && (LFS(1, R(30) + 4), cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) && (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
            STFS(R(31) + 0, 1);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x800C1E10: (by use) */
static void ln_800c1e10(GM_CTX) {
    LFS(2, R(4) + 0);
    LFS(0, R(4) + 4);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d * ctx->f[2].d);
    LFS(3, R(2) - 26692);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[0].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[0].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[1].d);
    if ((cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[3].d), CR_BIT(ctx, 2))) {
        R(3) = 1;
    } else {
        LFS(2, R(3) + 0);
        cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[3].d);
        LFS(0, R(3) + 4);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[0].d);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[1].d);
        if (!CR_BIT(ctx, 0) || (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[3].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), !CR_BIT(ctx, 2))) {
            LFS(0, R(2) - 26692);
            cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2) || (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), !CR_BIT(ctx, 0))) {
                R(3) = 0;
                return;
            }
        }
        R(3) = 1;
    }
}

/* 0x800C1E90: (by use) */
static void ln_800c1e90(GM_CTX) {
    I2_FN(0x800C1E90u);
    gptr sp = gm_frame_sp;
    LFS(0, R(5) + 4);
    LFS(3, R(5) + 0);
    R(5) = sp + 8;
    NV_R(31, R(4));
    LFS(4, R(6) + 4);
    R(4) = sp + 16;
    NV_R(30, R(3));
    LFS(5, R(6) + 0);
    R(3) = R(7);
    STFS(sp + 16, 3);
    R(6) = sp + 24;
    STFS(sp + 20, 0);
    STFS(sp + 8, 5);
    STFS(sp + 12, 4);
    BL(0x800C1EE0u, hle_fn_800C1A90);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, sp + 24);
        STFS(R(30) + 64, 0);
        LFS(1, R(31) + 0);
        LFS(2, sp + 28);
        LFS(0, R(31) + 4);
        STFS(R(30) + 68, 2);
        STFS(R(30) + 80, 1);
        STFS(R(30) + 84, 0);
    }
}

/* 0x800C1F20: (by use) */
static void ln_800c1f20(GM_CTX) {
    I2_FN(0x800C1F20u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26648);
    LFS(0, R(4) + 4);
    LFS(2, R(4) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    NV_R(30, R(4));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
    LFS(3, R(5) + 4);
    LFS(4, R(5) + 0);
    NV_R(29, R(3));
    LFS(5, R(6) + 4);
    LFS(6, R(6) + 0);
    R(3) = sp + 32;
    STFS(sp + 32, 2);
    R(4) = sp + 24;
    R(5) = sp + 16;
    R(6) = sp + 8;
    STFS(sp + 36, 0);
    STFS(sp + 24, 4);
    STFS(sp + 28, 3);
    STFS(sp + 16, 6);
    STFS(sp + 20, 5);
    BL(0x800C1F90u, hle_fn_800C1C80);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(0, sp + 32);
        STFS(R(29) + 64, 0);
        LFS(1, R(2) - 26692);
        LFS(2, sp + 8);
        LFS(0, sp + 36);
        LFS(3, R(30) + 0);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[0].d);
        LFS(2, R(30) + 4);
        STFS(sp + 8, 4);
        LFS(0, R(29) + 60);
        STFS(R(29) + 68, 4);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
        STFS(R(29) + 80, 3);
        STFS(R(29) + 84, 2);
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(29) + 96);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 1))) {
                R(3) = R(29);
                BL(0x800C1FECu, hle_fn_800C1780);
            }
        } else {
            LFS(0, R(29) + 96);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
                R(3) = R(29);
                BL(0x800C2004u, hle_fn_800C1780);
            }
        }
    }
    R(3) = R(31);
}

/* 0x800C2030: (by use) */
static void ln_800c2030(GM_CTX) {
    I2_FN(0x800C2030u);
    gptr sp = gm_frame_sp;
    LFS(2, R(2) - 26648);
    R(7) = sp + 8;
    LFS(0, R(4) + 4);
    LFS(1, R(4) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    STFS(sp + 8, 1);
    LFS(1, R(2) - 26692);
    STFS(sp + 12, 0);
    BL(0x800C2060u, hle_fn_800C1E90);
}

/* 0x800C2070: (by use) */
static void ln_800c2070(GM_CTX) {
    I2_FN(0x800C2070u);
    gptr sp = gm_frame_sp;
    LFS(2, R(2) - 26648);
    R(7) = sp + 8;
    NV_R(30, R(3));
    LFS(0, R(4) + 4);
    LFS(1, R(4) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    STFS(sp + 8, 1);
    LFS(1, R(2) - 26636);
    STFS(sp + 12, 0);
    BL(0x800C20ACu, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 29040;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C20D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C20F0: (by use) */
static void ln_800c20f0(GM_CTX) {
    I2_FN(0x800C20F0u);
    LFS(1, R(2) - 26632);
    R(7) = R(4);
    LFS(2, R(2) - 26648);
    NV_R(30, R(3));
    BL(0x800C2118u, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28976;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C2140u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C2160: (by use) */
static void ln_800c2160(GM_CTX) {
    I2_FN(0x800C2160u);
    NV_R(30, R(3));
    BL(0x800C217Cu, hle_fn_800C2030);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28720;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C21A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C21C0: (by use) */
static void ln_800c21c0(GM_CTX) {
    I2_FN(0x800C21C0u);
    NV_R(30, R(3));
    BL(0x800C21DCu, hle_fn_800C1F20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28784;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C2204u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C2220: (by use) */
static void ln_800c2220(GM_CTX) {
    I2_FN(0x800C2220u);
    NV_R(30, R(3));
    BL(0x800C223Cu, hle_fn_800C2030);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28912;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C2264u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C2280: (by use) */
static void ln_800c2280(GM_CTX) {
    I2_FN(0x800C2280u);
    NV_R(30, R(3));
    BL(0x800C229Cu, hle_fn_800C1F20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28848;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C22C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C22E0: (by use) */
static void ln_800c22e0(GM_CTX) {
    I2_FN(0x800C22E0u);
    gptr sp = gm_frame_sp;
    LFS(2, R(2) - 26648);
    R(7) = sp + 8;
    NV_R(30, R(3));
    LFS(0, R(4) + 4);
    LFS(1, R(4) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    STFS(sp + 8, 1);
    LFS(1, R(2) - 26628);
    STFS(sp + 12, 0);
    BL(0x800C231Cu, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28656;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C2344u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C2360: (by use) */
static void ln_800c2360(GM_CTX) {
    I2_FN(0x800C2360u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26624);
    R(7) = sp + 8;
    NV_R(30, R(3));
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 8, 2);
    LFS(1, R(2) - 26628);
    STFS(sp + 12, 0);
    LFS(2, R(2) - 26648);
    BL(0x800C23A0u, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28592;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C23C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C23F0: (by use) */
static void ln_800c23f0(GM_CTX) {
    I2_FN(0x800C23F0u);
    LFS(1, R(2) - 26620);
    R(7) = R(4);
    LFS(2, R(2) - 26648);
    NV_R(30, R(3));
    BL(0x800C2418u, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28528;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C2440u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C2460: (by use) */
static void ln_800c2460(GM_CTX) {
    I2_FN(0x800C2460u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26624);
    R(7) = sp + 8;
    NV_R(30, R(3));
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 8, 2);
    LFS(1, R(2) - 26620);
    STFS(sp + 12, 0);
    LFS(2, R(2) - 26648);
    BL(0x800C24A0u, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28464;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C24C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C24F0: (by use) */
static void ln_800c24f0(GM_CTX) {
    I2_FN(0x800C24F0u);
    gptr sp = gm_frame_sp;
    LFS(2, R(2) - 26624);
    R(7) = sp + 8;
    LFS(0, R(2) - 26648);
    NV_R(30, R(3));
    LFS(1, R(4) + 0);
    LFS(4, R(4) + 4);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[2].d);
    LFS(1, R(2) - 26616);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d - ctx->f[0].d);
    STFS(sp + 8, 3);
    STFS(sp + 12, 0);
    BL(0x800C2534u, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28400;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C255Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C2580: (by use) */
static void ln_800c2580(GM_CTX) {
    I2_FN(0x800C2580u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26648);
    R(7) = sp + 8;
    NV_R(30, R(3));
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 8, 2);
    LFS(1, R(2) - 26616);
    STFS(sp + 12, 0);
    LFS(2, R(2) - 26624);
    BL(0x800C25C0u, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28336;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C25E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C2610: (by use) */
static void ln_800c2610(GM_CTX) {
    I2_FN(0x800C2610u);
    gptr sp = gm_frame_sp;
    LFS(2, R(2) - 26624);
    R(7) = sp + 8;
    NV_R(30, R(3));
    LFS(0, R(4) + 0);
    LFS(1, R(4) + 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    STFS(sp + 12, 1);
    LFS(1, R(2) - 26612);
    STFS(sp + 8, 0);
    BL(0x800C264Cu, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28272;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C2674u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C2690: (by use) */
static void ln_800c2690(GM_CTX) {
    I2_FN(0x800C2690u);
    LFS(1, R(2) - 26612);
    R(7) = R(4);
    LFS(2, R(2) - 26624);
    NV_R(30, R(3));
    BL(0x800C26B8u, hle_fn_800C1E90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + 108);
        R(4) = 0x80360000u;
        R(3) = R(30) + 108;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) - 28208;
        ctx->ctr = R(12);
        { ctx->lr = 0x800C26E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C2700: (by use) */
static void ln_800c2700(GM_CTX) {
    I2_FN(0x800C2700u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + 4);
    LFS(1, R(2) - 26624);
    LFS(2, R(4) + 0);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[1].d);
    NV_R(30, R(6));
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[1].d);
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(5);
    LFS(0, R(6) + 4);
    LFS(1, R(6) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(sp + 12, 3);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[4].d);
    LFS(1, R(2) - 26608);
    STFS(R(6) + 4, 0);
    STFS(R(6) + 0, 2);
    LFS(2, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    STFS(sp + 8, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 0);
    BL(0x800C2784u, hle_fn_800C1E10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x800C279Cu, hle_fn_801611C0);
        LFS(1, R(29) + 0);
        R(4) = 0x80360000u;
        LFS(0, R(29) + 4);
        R(4) = R(4) - 28144;
        gm_set_u16(R(28) + 100, R(3));
        R(3) = R(28) + 108;
        STFS(R(28) + 80, 1);
        STFS(R(28) + 84, 0);
        R(12) = gm_u32(R(28) + 108);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x800C27CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x800C27F0: (by use) */
static void ln_800c27f0(GM_CTX) {
    I2_FN(0x800C27F0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + 4);
    LFS(1, R(2) - 26648);
    LFS(2, R(4) + 0);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[1].d);
    NV_R(30, R(6));
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[1].d);
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(5);
    LFS(0, R(6) + 4);
    LFS(1, R(6) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(sp + 12, 3);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[4].d);
    LFS(1, R(2) - 26604);
    STFS(R(6) + 4, 0);
    STFS(R(6) + 0, 2);
    LFS(2, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    STFS(sp + 8, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 0);
    BL(0x800C2874u, hle_fn_800C1E10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x800C288Cu, hle_fn_801611C0);
        R(3) = R(3) & 0xFFFFu;
        R(3) = (R(3) + 0x10000u);
        R(3) = R(3) - 16128;
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x4200u) < 0) {
            if (CMPU(R(0), 0x100u) < 0) {
                R(3) = 256;
            } else {
                if (CMPU(R(0), 0x4100u) >= 0) {
                    R(3) = 16639;
                }
            }
            LFS(1, R(29) + 0);
            R(0) = R(3) + 16128;
            LFS(0, R(29) + 4);
            R(3) = R(28);
            gm_set_u16(R(28) + 100, R(0));
            STFS(R(28) + 80, 1);
            STFS(R(28) + 84, 0);
            BL(0x800C28E0u, hle_fn_800C1780);
            R(12) = gm_u32(R(28) + 108);
            R(4) = 0x80360000u;
            R(3) = R(28) + 108;
            R(12) = gm_u32(R(12) + 24);
            R(4) = R(4) - 28080;
            ctx->ctr = R(12);
            { ctx->lr = 0x800C28FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800C2930: (by use) */
static void ln_800c2930(GM_CTX) {
    I2_FN(0x800C2930u);
    gptr sp = gm_frame_sp;
    LFS(4, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(0, R(2) - 26648);
    NV_R(30, R(6));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[0].d);
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(5);
    LFS(1, R(6) + 0);
    LFS(0, R(6) + 4);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
    STFS(sp + 8, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(6) + 0, 1);
    LFS(1, R(2) - 26604);
    STFS(R(6) + 4, 0);
    LFS(2, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    STFS(sp + 12, 3);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 0);
    BL(0x800C29B0u, hle_fn_800C1E10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x800C29C8u, hle_fn_801611C0);
        R(3) = R(3) & 0xFFFFu;
        R(3) = R(3) + 256;
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x4200u) < 0) {
            if (CMPU(R(0), 0x100u) < 0) {
                R(3) = 256;
            } else {
                if (CMPU(R(0), 0x4100u) >= 0) {
                    R(3) = 16639;
                }
            }
            LFS(1, R(29) + 0);
            R(0) = R(3) - 256;
            LFS(0, R(29) + 4);
            R(3) = R(28);
            gm_set_u16(R(28) + 100, R(0));
            STFS(R(28) + 80, 1);
            STFS(R(28) + 84, 0);
            BL(0x800C2A18u, hle_fn_800C1780);
            R(12) = gm_u32(R(28) + 108);
            R(4) = 0x80360000u;
            R(3) = R(28) + 108;
            R(12) = gm_u32(R(12) + 24);
            R(4) = R(4) - 28016;
            ctx->ctr = R(12);
            { ctx->lr = 0x800C2A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800C2A60: (by use) */
static void ln_800c2a60(GM_CTX) {
    I2_FN(0x800C2A60u);
    gptr sp = gm_frame_sp;
    LFS(4, R(4) + 4);
    LFS(1, R(4) + 0);
    LFS(0, R(2) - 26648);
    NV_R(30, R(6));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[0].d);
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(5);
    LFS(1, R(6) + 0);
    LFS(0, R(6) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[3].d);
    STFS(sp + 12, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[4].d);
    LFS(1, R(2) - 26604);
    STFS(R(6) + 0, 2);
    STFS(R(6) + 4, 0);
    LFS(2, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    STFS(sp + 8, 3);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[4].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 0);
    BL(0x800C2AE0u, hle_fn_800C1E10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x800C2AF8u, hle_fn_801611C0);
        R(3) = R(3) & 0xFFFFu;
        R(3) = (R(3) + 0x10000u);
        R(3) = R(3) - 32512;
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x4200u) < 0) {
            if (CMPU(R(0), 0x100u) < 0) {
                R(3) = 256;
            } else {
                if (CMPU(R(0), 0x4100u) >= 0) {
                    R(3) = 16639;
                }
            }
            LFS(1, R(29) + 0);
            R(0) = R(3) + 32512;
            LFS(0, R(29) + 4);
            R(4) = 0x80360000u;
            gm_set_u16(R(28) + 100, R(0));
            R(3) = R(28) + 108;
            R(4) = R(4) - 27952;
            STFS(R(28) + 80, 1);
            STFS(R(28) + 84, 0);
            R(12) = gm_u32(R(28) + 108);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C2B60u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800C2B90: (by use) */
static void ln_800c2b90(GM_CTX) {
    I2_FN(0x800C2B90u);
    LFS(4, R(4) + 0);
    LFS(3, R(4) + 4);
    NV_R(30, R(6));
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(5);
    LFS(1, R(6) + 0);
    LFS(0, R(6) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[4].d);
    LFS(1, R(2) - 26604);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(6) + 0, 2);
    STFS(R(6) + 4, 0);
    LFS(2, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 0);
    BL(0x800C2C00u, hle_fn_800C1E10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x800C2C18u, hle_fn_801611C0);
        R(3) = R(3) & 0xFFFFu;
        R(3) = R(3) + 16640;
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x4200u) < 0) {
            if (CMPU(R(0), 0x100u) < 0) {
                R(3) = 256;
            } else {
                if (CMPU(R(0), 0x4100u) >= 0) {
                    R(3) = 16639;
                }
            }
            R(3) = (R(3) + 0x10000u);
            LFS(1, R(29) + 0);
            R(0) = R(3) - 16640;
            LFS(0, R(29) + 4);
            gm_set_u16(R(28) + 100, R(0));
            R(4) = 0x80360000u;
            R(3) = R(28) + 108;
            STFS(R(28) + 80, 1);
            R(4) = R(4) - 27888;
            STFS(R(28) + 84, 0);
            R(12) = gm_u32(R(28) + 108);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C2C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800C2CB0: (by use) */
static void ln_800c2cb0(GM_CTX) {
    I2_FN(0x800C2CB0u);
    gptr sp = gm_frame_sp;
    LFS(4, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(0, R(2) - 26600);
    NV_R(30, R(6));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[0].d);
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(5);
    LFS(1, R(6) + 0);
    LFS(0, R(6) + 4);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
    STFS(sp + 8, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(6) + 0, 1);
    LFS(1, R(2) - 26596);
    STFS(R(6) + 4, 0);
    LFS(2, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    STFS(sp + 12, 3);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 0);
    BL(0x800C2D30u, hle_fn_800C1E10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x800C2D48u, hle_fn_801611C0);
        R(3) = R(3) & 0xFFFFu;
        R(3) = R(3) + 256;
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x4200u) < 0) {
            if (CMPU(R(0), 0x100u) < 0) {
                R(3) = 256;
            } else {
                if (CMPU(R(0), 0x4100u) >= 0) {
                    R(3) = 16639;
                }
            }
            LFS(1, R(29) + 0);
            R(0) = R(3) - 256;
            LFS(0, R(29) + 4);
            R(3) = R(28);
            gm_set_u16(R(28) + 100, R(0));
            STFS(R(28) + 80, 1);
            STFS(R(28) + 84, 0);
            BL(0x800C2D98u, hle_fn_800C1780);
            R(12) = gm_u32(R(28) + 108);
            R(4) = 0x80360000u;
            R(3) = R(28) + 108;
            R(12) = gm_u32(R(12) + 24);
            R(4) = R(4) - 27824;
            ctx->ctr = R(12);
            { ctx->lr = 0x800C2DB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800C2DE0: (by use) */
static void ln_800c2de0(GM_CTX) {
    I2_FN(0x800C2DE0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + 4);
    LFS(1, R(2) - 26600);
    LFS(2, R(4) + 0);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[1].d);
    NV_R(30, R(6));
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[1].d);
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(5);
    LFS(0, R(6) + 4);
    LFS(1, R(6) + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(sp + 12, 3);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[4].d);
    LFS(1, R(2) - 26596);
    STFS(R(6) + 4, 0);
    STFS(R(6) + 0, 2);
    LFS(2, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    STFS(sp + 8, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 0);
    BL(0x800C2E64u, hle_fn_800C1E10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x800C2E7Cu, hle_fn_801611C0);
        R(3) = R(3) & 0xFFFFu;
        R(3) = (R(3) + 0x10000u);
        R(3) = R(3) - 16128;
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x4200u) < 0) {
            if (CMPU(R(0), 0x100u) < 0) {
                R(3) = 256;
            } else {
                if (CMPU(R(0), 0x4100u) >= 0) {
                    R(3) = 16639;
                }
            }
            LFS(1, R(29) + 0);
            R(0) = R(3) + 16128;
            LFS(0, R(29) + 4);
            R(3) = R(28);
            gm_set_u16(R(28) + 100, R(0));
            STFS(R(28) + 80, 1);
            STFS(R(28) + 84, 0);
            BL(0x800C2ED0u, hle_fn_800C1780);
            R(12) = gm_u32(R(28) + 108);
            R(4) = 0x80360000u;
            R(3) = R(28) + 108;
            R(12) = gm_u32(R(12) + 24);
            R(4) = R(4) - 27760;
            ctx->ctr = R(12);
            { ctx->lr = 0x800C2EECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800C2F20: (by use) */
static void ln_800c2f20(GM_CTX) {
    I2_FN(0x800C2F20u);
    gptr sp = gm_frame_sp;
    LFS(4, R(4) + 4);
    LFS(1, R(4) + 0);
    LFS(0, R(2) - 26600);
    NV_R(30, R(6));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[0].d);
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(5);
    LFS(1, R(6) + 0);
    LFS(0, R(6) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[3].d);
    STFS(sp + 12, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[4].d);
    LFS(1, R(2) - 26596);
    STFS(R(6) + 0, 2);
    STFS(R(6) + 4, 0);
    LFS(2, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    STFS(sp + 8, 3);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[4].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 0);
    BL(0x800C2FA0u, hle_fn_800C1E10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x800C2FB8u, hle_fn_801611C0);
        R(3) = R(3) & 0xFFFFu;
        R(3) = (R(3) + 0x10000u);
        R(3) = R(3) - 32512;
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x4200u) < 0) {
            if (CMPU(R(0), 0x100u) < 0) {
                R(3) = 256;
            } else {
                if (CMPU(R(0), 0x4100u) >= 0) {
                    R(3) = 16639;
                }
            }
            LFS(1, R(29) + 0);
            R(0) = R(3) + 32512;
            LFS(0, R(29) + 4);
            R(4) = 0x80360000u;
            gm_set_u16(R(28) + 100, R(0));
            R(3) = R(28) + 108;
            R(4) = R(4) - 27696;
            STFS(R(28) + 80, 1);
            STFS(R(28) + 84, 0);
            R(12) = gm_u32(R(28) + 108);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C3020u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800C3050: (by use) */
static void ln_800c3050(GM_CTX) {
    I2_FN(0x800C3050u);
    LFS(4, R(4) + 0);
    LFS(3, R(4) + 4);
    NV_R(30, R(6));
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(5);
    LFS(1, R(6) + 0);
    LFS(0, R(6) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[4].d);
    LFS(1, R(2) - 26596);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(6) + 0, 2);
    STFS(R(6) + 4, 0);
    LFS(2, R(5) + 0);
    LFS(0, R(5) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(R(5) + 0, 2);
    STFS(R(5) + 4, 0);
    BL(0x800C30C0u, hle_fn_800C1E10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        BL(0x800C30D8u, hle_fn_801611C0);
        R(3) = R(3) & 0xFFFFu;
        R(3) = R(3) + 16640;
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x4200u) < 0) {
            if (CMPU(R(0), 0x100u) < 0) {
                R(3) = 256;
            } else {
                if (CMPU(R(0), 0x4100u) >= 0) {
                    R(3) = 16639;
                }
            }
            R(3) = (R(3) + 0x10000u);
            LFS(1, R(29) + 0);
            R(0) = R(3) - 16640;
            LFS(0, R(29) + 4);
            gm_set_u16(R(28) + 100, R(0));
            R(4) = 0x80360000u;
            R(3) = R(28) + 108;
            STFS(R(28) + 80, 1);
            R(4) = R(4) - 27632;
            STFS(R(28) + 84, 0);
            R(12) = gm_u32(R(28) + 108);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C3140u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800C3170: (by use) */
static void ln_800c3170(GM_CTX) {
    I2_FN(0x800C3170u);
    gptr sp = gm_frame_sp;
    R(5) = 0x43300000u;
    { uint32_t ea_ = R(2) - 26688; ctx->f[3].u = ld64(base, ea_); }
    LFS(2, R(2) - 26696);
    LFS(30, R(2) - 26648);
    NV_R(31, 0);
    NV_R(30, R(3));
    NV_R(29, 0x80310000u);
    LFS(0, R(3) + 76);
    LFS(1, R(3) + 72);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    gm_set_u32(sp + 320, R(5));
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    { uint32_t ea_ = sp + 344; st64(base, ea_, ctx->f[0].u); }
    { uint32_t ea_ = sp + 336; st64(base, ea_, ctx->f[1].u); }
    R(0) = gm_u32(sp + 348);
    R(4) = gm_u32(sp + 340);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 328, R(5));
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 324, R(4));
    gm_set_u32(sp + 332, R(0));
    { uint32_t ea_ = sp + 320; ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 328; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    STFS(sp + 312, 1);
    STFS(sp + 316, 0);
    LFS(0, R(3) + 68);
    LFS(1, R(3) + 64);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    { uint32_t ea_ = sp + 360; st64(base, ea_, ctx->f[0].u); }
    { uint32_t ea_ = sp + 352; st64(base, ea_, ctx->f[1].u); }
    R(0) = gm_u32(sp + 364);
    R(4) = gm_u32(sp + 356);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 332, R(0));
    R(0) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 324, R(0));
    { uint32_t ea_ = sp + 328; ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 320; ctx->f[1].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    STFS(sp + 308, 0);
    STFS(sp + 304, 1);
    LFS(0, R(3) + 64);
    LFS(4, R(3) + 68);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d / ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d / ctx->f[2].d);
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 368; st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = sp + 376; st64(base, ea_, ctx->f[0].u); }
    R(3) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 380);
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 324, R(3));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 332, R(0));
    { uint32_t ea_ = sp + 320; ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 328; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[30].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[30].d);
    STFS(sp + 296, 1);
    ctx->f[31].d = frsp(ctx->f[1].d);
    STFS(sp + 300, 0);
    STFS(sp + 280, 1);
    STFS(sp + 284, 0);
    for (;;) {
        STFS(sp + 280, 31);
        NV_R(28, 0);
        for (;;) {
            LFS(1, sp + 280);
            LFS(2, sp + 284);
            BL(0x800C32D0u, hle_fn_800C17A0);
            if (CMPU(R(3), 0x20u) <= 0) {
                R(4) = R(29) + 27040;
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(4) = gm_u32(R(4) + R(0));
                ctx->ctr = R(4);
                switch (ctx->ctr) {
                case 0x800C32ECu:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C3300u, hle_fn_800C2070);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C330Cu:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C3320u, hle_fn_800C20F0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C332Cu:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C3340u, hle_fn_800C2160);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(30);
                        R(4) = sp + 280;
                        R(5) = sp + 312;
                        R(6) = sp + 304;
                        BL(0x800C335Cu, hle_fn_800C21C0);
                        if (CMPS(R(3), 0) != 0) {
                            return;
                        }
                    } else {
                        return;
                    }
                    break;
                case 0x800C3368u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C337Cu, hle_fn_800C2220);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3388u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C339Cu, hle_fn_800C2280);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C33A8u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C33BCu, hle_fn_800C22E0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C33C8u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C33DCu, hle_fn_800C2360);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C33E8u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C33FCu, hle_fn_800C23F0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3408u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C341Cu, hle_fn_800C2460);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3428u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C343Cu, hle_fn_800C24F0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3448u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C345Cu, hle_fn_800C2580);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3468u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C347Cu, hle_fn_800C2610);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3488u:
                    R(3) = R(30);
                    R(4) = sp + 280;
                    R(5) = sp + 312;
                    R(6) = sp + 304;
                    BL(0x800C349Cu, hle_fn_800C2690);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C34A8u:
                    LFS(0, sp + 316);
                    R(3) = R(30);
                    LFS(1, sp + 312);
                    R(4) = sp + 280;
                    LFS(2, sp + 308);
                    R(5) = sp + 272;
                    LFS(3, sp + 304);
                    R(6) = sp + 264;
                    STFS(sp + 272, 1);
                    STFS(sp + 276, 0);
                    STFS(sp + 264, 3);
                    STFS(sp + 268, 2);
                    BL(0x800C34DCu, hle_fn_800C2700);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C34E8u:
                    LFS(0, sp + 316);
                    R(3) = R(30);
                    LFS(1, sp + 312);
                    R(4) = sp + 280;
                    LFS(2, sp + 308);
                    R(5) = sp + 256;
                    LFS(3, sp + 304);
                    R(6) = sp + 248;
                    STFS(sp + 256, 1);
                    STFS(sp + 260, 0);
                    STFS(sp + 248, 3);
                    STFS(sp + 252, 2);
                    BL(0x800C351Cu, hle_fn_800C27F0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3528u:
                    LFS(0, sp + 316);
                    R(3) = R(30);
                    LFS(1, sp + 312);
                    R(4) = sp + 280;
                    LFS(2, sp + 308);
                    R(5) = sp + 240;
                    LFS(3, sp + 304);
                    R(6) = sp + 232;
                    STFS(sp + 240, 1);
                    STFS(sp + 244, 0);
                    STFS(sp + 232, 3);
                    STFS(sp + 236, 2);
                    BL(0x800C355Cu, hle_fn_800C2930);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3568u:
                    LFS(0, sp + 316);
                    R(3) = R(30);
                    LFS(1, sp + 312);
                    R(4) = sp + 280;
                    LFS(2, sp + 308);
                    R(5) = sp + 224;
                    LFS(3, sp + 304);
                    R(6) = sp + 216;
                    STFS(sp + 224, 1);
                    STFS(sp + 228, 0);
                    STFS(sp + 216, 3);
                    STFS(sp + 220, 2);
                    BL(0x800C359Cu, hle_fn_800C2A60);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C35A8u:
                    LFS(0, sp + 316);
                    R(3) = R(30);
                    LFS(1, sp + 312);
                    R(4) = sp + 280;
                    LFS(2, sp + 308);
                    R(5) = sp + 208;
                    LFS(3, sp + 304);
                    R(6) = sp + 200;
                    STFS(sp + 208, 1);
                    STFS(sp + 212, 0);
                    STFS(sp + 200, 3);
                    STFS(sp + 204, 2);
                    BL(0x800C35DCu, hle_fn_800C2B90);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C35E8u:
                    LFS(1, sp + 280);
                    R(3) = R(30);
                    LFS(0, sp + 284);
                    R(4) = sp + 288;
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[30].d);
                    LFS(2, sp + 316);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
                    LFS(3, sp + 312);
                    LFS(4, sp + 308);
                    R(5) = sp + 192;
                    LFS(5, sp + 304);
                    R(6) = sp + 184;
                    STFS(sp + 288, 1);
                    STFS(sp + 292, 0);
                    STFS(sp + 192, 3);
                    STFS(sp + 196, 2);
                    STFS(sp + 184, 5);
                    STFS(sp + 188, 4);
                    BL(0x800C3634u, hle_fn_800C2CB0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3640u:
                    LFS(0, sp + 280);
                    R(3) = R(30);
                    LFS(1, sp + 284);
                    R(4) = sp + 288;
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[30].d);
                    LFS(2, sp + 316);
                    LFS(3, sp + 312);
                    R(5) = sp + 176;
                    LFS(4, sp + 308);
                    R(6) = sp + 168;
                    LFS(5, sp + 304);
                    STFS(sp + 292, 1);
                    STFS(sp + 288, 0);
                    STFS(sp + 176, 3);
                    STFS(sp + 180, 2);
                    STFS(sp + 168, 5);
                    STFS(sp + 172, 4);
                    BL(0x800C3688u, hle_fn_800C2CB0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3694u:
                    LFS(0, sp + 316);
                    R(3) = R(30);
                    LFS(1, sp + 312);
                    R(4) = sp + 280;
                    LFS(2, sp + 308);
                    R(5) = sp + 160;
                    LFS(3, sp + 304);
                    R(6) = sp + 152;
                    STFS(sp + 160, 1);
                    STFS(sp + 164, 0);
                    STFS(sp + 152, 3);
                    STFS(sp + 156, 2);
                    BL(0x800C36C8u, hle_fn_800C2CB0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C36D4u:
                    LFS(0, sp + 280);
                    R(3) = R(30);
                    LFS(1, sp + 284);
                    R(4) = sp + 288;
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[30].d);
                    LFS(2, sp + 316);
                    LFS(3, sp + 312);
                    R(5) = sp + 144;
                    LFS(4, sp + 308);
                    R(6) = sp + 136;
                    LFS(5, sp + 304);
                    STFS(sp + 292, 1);
                    STFS(sp + 288, 0);
                    STFS(sp + 144, 3);
                    STFS(sp + 148, 2);
                    STFS(sp + 136, 5);
                    STFS(sp + 140, 4);
                    BL(0x800C371Cu, hle_fn_800C2DE0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3728u:
                    LFS(0, sp + 316);
                    R(3) = R(30);
                    LFS(1, sp + 312);
                    R(4) = sp + 280;
                    LFS(2, sp + 308);
                    R(5) = sp + 128;
                    LFS(3, sp + 304);
                    R(6) = sp + 120;
                    STFS(sp + 128, 1);
                    STFS(sp + 132, 0);
                    STFS(sp + 120, 3);
                    STFS(sp + 124, 2);
                    BL(0x800C375Cu, hle_fn_800C2DE0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3768u:
                    LFS(0, sp + 284);
                    R(3) = R(30);
                    LFS(1, sp + 280);
                    R(4) = sp + 288;
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
                    LFS(2, sp + 316);
                    LFS(3, sp + 312);
                    R(5) = sp + 112;
                    LFS(4, sp + 308);
                    R(6) = sp + 104;
                    LFS(5, sp + 304);
                    STFS(sp + 288, 1);
                    STFS(sp + 292, 0);
                    STFS(sp + 112, 3);
                    STFS(sp + 116, 2);
                    STFS(sp + 104, 5);
                    STFS(sp + 108, 4);
                    BL(0x800C37B0u, hle_fn_800C2DE0);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C37BCu:
                    LFS(0, sp + 316);
                    R(3) = R(30);
                    LFS(1, sp + 312);
                    R(4) = sp + 280;
                    LFS(2, sp + 308);
                    R(5) = sp + 96;
                    LFS(3, sp + 304);
                    R(6) = sp + 88;
                    STFS(sp + 96, 1);
                    STFS(sp + 100, 0);
                    STFS(sp + 88, 3);
                    STFS(sp + 92, 2);
                    BL(0x800C37F0u, hle_fn_800C2F20);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C37FCu:
                    LFS(0, sp + 284);
                    R(3) = R(30);
                    LFS(1, sp + 280);
                    R(4) = sp + 288;
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
                    LFS(2, sp + 316);
                    LFS(3, sp + 312);
                    R(5) = sp + 80;
                    LFS(4, sp + 308);
                    R(6) = sp + 72;
                    LFS(5, sp + 304);
                    STFS(sp + 288, 1);
                    STFS(sp + 292, 0);
                    STFS(sp + 80, 3);
                    STFS(sp + 84, 2);
                    STFS(sp + 72, 5);
                    STFS(sp + 76, 4);
                    BL(0x800C3844u, hle_fn_800C2F20);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3850u:
                    LFS(1, sp + 280);
                    R(3) = R(30);
                    LFS(0, sp + 284);
                    R(4) = sp + 288;
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[30].d);
                    LFS(2, sp + 316);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
                    LFS(3, sp + 312);
                    LFS(4, sp + 308);
                    R(5) = sp + 64;
                    LFS(5, sp + 304);
                    R(6) = sp + 56;
                    STFS(sp + 288, 1);
                    STFS(sp + 292, 0);
                    STFS(sp + 64, 3);
                    STFS(sp + 68, 2);
                    STFS(sp + 56, 5);
                    STFS(sp + 60, 4);
                    BL(0x800C389Cu, hle_fn_800C2F20);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C38A8u:
                    LFS(0, sp + 284);
                    R(3) = R(30);
                    LFS(1, sp + 280);
                    R(4) = sp + 288;
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
                    LFS(2, sp + 316);
                    LFS(3, sp + 312);
                    R(5) = sp + 48;
                    LFS(4, sp + 308);
                    R(6) = sp + 40;
                    LFS(5, sp + 304);
                    STFS(sp + 288, 1);
                    STFS(sp + 292, 0);
                    STFS(sp + 48, 3);
                    STFS(sp + 52, 2);
                    STFS(sp + 40, 5);
                    STFS(sp + 44, 4);
                    BL(0x800C38F0u, hle_fn_800C3050);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C38FCu:
                    LFS(1, sp + 280);
                    R(3) = R(30);
                    LFS(0, sp + 284);
                    R(4) = sp + 288;
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[30].d);
                    LFS(2, sp + 316);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
                    LFS(3, sp + 312);
                    LFS(4, sp + 308);
                    R(5) = sp + 32;
                    LFS(5, sp + 304);
                    R(6) = sp + 24;
                    STFS(sp + 288, 1);
                    STFS(sp + 292, 0);
                    STFS(sp + 32, 3);
                    STFS(sp + 36, 2);
                    STFS(sp + 24, 5);
                    STFS(sp + 28, 4);
                    BL(0x800C3948u, hle_fn_800C3050);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C3954u:
                    LFS(0, sp + 280);
                    R(3) = R(30);
                    LFS(1, sp + 284);
                    R(4) = sp + 288;
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[30].d);
                    LFS(2, sp + 316);
                    LFS(3, sp + 312);
                    R(5) = sp + 16;
                    LFS(4, sp + 308);
                    R(6) = sp + 8;
                    LFS(5, sp + 304);
                    STFS(sp + 292, 1);
                    STFS(sp + 288, 0);
                    STFS(sp + 16, 3);
                    STFS(sp + 20, 2);
                    STFS(sp + 8, 5);
                    STFS(sp + 12, 4);
                    BL(0x800C399Cu, hle_fn_800C3050);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                    break;
                case 0x800C39A4u:
                    break;
                default: ppc_call_indirect(ctx, base, ctx->ctr); return;
                }
            }
            LFS(0, sp + 280);
            NV_R(28, (R(28) + 1));
            cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
            STFS(sp + 280, 0);
            if (!(CR_BIT(ctx, 0))) {
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
        LFS(0, sp + 284);
        NV_R(31, (R(31) + 1));
        cr_cmp_s(ctx, 0, (int32_t)R(31), 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
        STFS(sp + 284, 0);
        if (!(CR_BIT(ctx, 0))) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x800C3A10: (by use) */
static void ln_800c3a10(GM_CTX) {
    I2_FN(0x800C3A10u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + 4);
    R(5) = sp + 10;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    LFS(3, R(3) + 84);
    LFS(2, R(3) + 80);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(0, R(4) + 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 100);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(R(3) + 92, 1);
    STFS(R(3) + 88, 0);
    STFS(R(3) + 64, 0);
    STFS(R(3) + 68, 1);
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26592);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800C3A74u, hle_CosFIdx__Q24nw4r4mathFf);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
    LFS(0, R(31) + 64);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 100);
    R(3) = sp + 8;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(R(31) + 64, 0);
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26592);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800C3AA0u, hle_SinFIdx__Q24nw4r4mathFf);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
    LFS(0, R(31) + 68);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C3AD0: (by use) */
static void ln_800c3ad0(GM_CTX) {
    LFS(1, R(3) + 80);
    LFS(0, R(3) + 64);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
        STFS(R(3) + 64, 1);
    }
    LFS(0, R(2) - 26648);
    LFS(2, R(3) + 64);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(2) - 26640);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(R(3) + 64, 0);
    }
}

/* 0x800C3B10: (by use) */
static void ln_800c3b10(GM_CTX) {
    LFS(2, R(3) + 84);
    LFS(0, R(3) + 68);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(2) - 26640);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
        STFS(R(3) + 68, 0);
    }
    LFS(0, R(2) - 26648);
    LFS(1, R(3) + 68);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        STFS(R(3) + 68, 0);
    }
}

/* 0x800C3B50: (by use) */
static void ln_800c3b50(GM_CTX) {
    cr_cmp_u(ctx, 0, R(3), 0x4000u);
    R(4) = rotl32(R(3), 18) & 0x3u;
    if (!(CR_BIT(ctx, 0))) {
        int rest = 1;   /* (the single steps, after the steps of four) */
        R(0) = rotl32(R(4), 29) & 0x1FFFFFFFu;
        CR0(ctx, R(0));
        ctx->ctr = R(0);
        if (!(CR_BIT(ctx, 2))) {
            for (;;) {
                R(3) = R(3) - 32768;
                R(3) = R(3) - 32768;
                R(3) = R(3) - 32768;
                R(3) = R(3) - 32768;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
            R(4) = R(4) & 0x7u;
            rest = CMPS(R(4), 0) != 0;
        }
        if (rest) {
            ctx->ctr = R(4);
            for (;;) {
                R(3) = R(3) - 16384;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(3) = (uint32_t)(int16_t)R(3);
}

/* 0x800C3BA0: (by use) */
static void ln_800c3ba0(GM_CTX) {
    for (;;) {
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0xC000u) < 0) {
            GM_LOOP();
            R(3) = R(3) - 16384;
            continue;
        }
        break;
    }
    R(3) = (uint32_t)(int16_t)R(3);
}

/* 0x800C3BC0: (by use) */
static void ln_800c3bc0(GM_CTX) {
    I2_FN(0x800C3BC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 100);
    if (!(CR_BIT(ctx, 2))) {
        R(3) = R(0);
        BL(0x800C3BF0u, hle_fn_800C3BA0);
        R(0) = R(3) & 0xFFFFu;
        R(0) = R(31) + R(0);
        gm_set_u16(R(30) + 100, R(0));
    } else {
        R(3) = R(0);
        BL(0x800C3C08u, hle_fn_800C3B50);
        R(0) = R(3) & 0xFFFFu;
        R(0) = R(31) - R(0);
        gm_set_u16(R(30) + 100, R(0));
    }
}

/* 0x800C3C30: (by use) */
static void ln_800c3c30(GM_CTX) {
    I2_FN(0x800C3C30u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 100);
    if (!(CR_BIT(ctx, 2))) {
        R(3) = R(0);
        BL(0x800C3C60u, hle_fn_800C3BA0);
        R(0) = R(3) & 0xFFFFu;
        R(0) = R(31) - R(0);
        gm_set_u16(R(30) + 100, R(0));
    } else {
        R(3) = R(0);
        BL(0x800C3C78u, hle_fn_800C3B50);
        R(0) = R(3) & 0xFFFFu;
        R(0) = R(31) + R(0);
        gm_set_u16(R(30) + 100, R(0));
    }
}

/* 0x800C3CA0: (by use) */
static void ln_800c3ca0(GM_CTX) {
    I2_FN(0x800C3CA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80360000u);
    LFS(1, R(5) + 0);
    LFS(2, R(5) + 4);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, (R(31) - 29184));
    BL(0x800C3CD8u, hle_fn_800C17A0);
    if (CMPU(R(3), 0x1Fu) <= 0) {
        R(4) = 0x80310000u;
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 27172;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x800C3CF8u:
            LFS(1, R(29) + 0);
            cr_cmp_u(ctx, 0, R(28), 0x1u);
            LFS(0, R(29) + 4);
            STFS(R(27) + 80, 1);
            STFS(R(27) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(27);
                    BL(0x800C3D20u, hle_fn_800C1780);
                }
                R(12) = gm_u32(R(27) + 108);
                R(3) = R(27) + 108;
                R(4) = R(31) + 144;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C3D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 1;
            break;
        case 0x800C3D40u:
            LFS(1, R(29) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(29) + 4);
            STFS(R(27) + 80, 1);
            STFS(R(27) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = R(27);
                BL(0x800C3D60u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(27) + 108);
            R(3) = R(27) + 108;
            R(4) = R(31) + 464;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C3D78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C3D80u:
            LFS(1, R(29) + 0);
            cr_cmp_u(ctx, 0, R(28), 0x5u);
            LFS(0, R(29) + 4);
            STFS(R(27) + 80, 1);
            STFS(R(27) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(27);
                    BL(0x800C3DA8u, hle_fn_800C1780);
                }
                R(12) = gm_u32(R(27) + 108);
                R(3) = R(27) + 108;
                R(4) = R(31) + 272;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C3DC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 1;
            break;
        case 0x800C3DC8u:
            LFS(1, R(29) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(29) + 4);
            STFS(R(27) + 80, 1);
            STFS(R(27) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = R(27);
                BL(0x800C3DE8u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(27) + 108);
            R(3) = R(27) + 108;
            R(4) = R(31) + 528;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C3E00u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C3E08u:
            LFS(1, R(29) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(29) + 4);
            STFS(R(27) + 80, 1);
            STFS(R(27) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = R(27);
                BL(0x800C3E28u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(27) + 108);
            R(3) = R(27) + 108;
            R(4) = R(31) + 848;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C3E40u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C3E48u:
            LFS(1, R(29) + 0);
            R(3) = R(28);
            LFS(0, R(29) + 4);
            STFS(R(27) + 80, 1);
            STFS(R(27) + 84, 0);
            BL(0x800C3E60u, hle_fn_800C1700);
            if (CMPS(R(3), 0) == 0 && (R(3) = R(28), BL(0x800C3E70u, hle_fn_800C1740), CMPS(R(3), 0) == 0)) {
                R(0) = 32767;
                gm_set_u16(R(27) + 100, R(0));
            } else {
                R(3) = R(27);
                R(5) = R(30);
                R(4) = 32767;
                BL(0x800C3E88u, hle_fn_800C3BC0);
            }
            if (CMPS(R(30), 0) == 0) {
                R(3) = R(27);
                BL(0x800C3EA4u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(27) + 108);
            R(3) = R(27) + 108;
            R(4) = R(31) + 1104;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C3EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C3EC4u:
            LFS(1, R(29) + 0);
            R(3) = R(28);
            LFS(0, R(29) + 4);
            STFS(R(27) + 80, 1);
            STFS(R(27) + 84, 0);
            BL(0x800C3EDCu, hle_fn_800C1700);
            if (CMPS(R(3), 0) == 0 && (R(3) = R(28), BL(0x800C3EECu, hle_fn_800C1740), CMPS(R(3), 0) == 0)) {
                R(3) = 0x10000u;
                R(0) = R(3) - 16384;
                gm_set_u16(R(27) + 100, R(0));
            } else {
                R(4) = 0x10000u;
                R(3) = R(27);
                R(0) = R(4) - 16384;
                R(5) = R(30);
                R(4) = R(0) & 0xFFFFu;
                BL(0x800C3F0Cu, hle_fn_800C3C30);
            }
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(27);
                BL(0x800C3F2Cu, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(27) + 108);
            R(3) = R(27) + 108;
            R(4) = R(31) + 1296;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C3F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C3F4Cu:
            LFS(1, R(29) + 4);
            R(3) = R(28);
            LFS(0, R(2) - 26648);
            LFS(2, R(29) + 0);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(27) + 80, 2);
            STFS(R(27) + 84, 0);
            BL(0x800C3F6Cu, hle_fn_800C1740);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(27);
                R(5) = R(30);
                R(4) = 32767;
                BL(0x800C3F84u, hle_fn_800C3BC0);
            } else {
                R(0) = 32767;
                gm_set_u16(R(27) + 100, R(0));
            }
            if (CMPS(R(30), 0) == 0) {
                R(3) = R(27);
                BL(0x800C3FA0u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(27) + 108);
            R(3) = R(27) + 108;
            R(4) = R(31) + 1424;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C3FB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C3FC0u:
            LFS(1, R(29) + 4);
            R(3) = R(28);
            LFS(0, R(2) - 26648);
            LFS(2, R(29) + 0);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(27) + 80, 2);
            STFS(R(27) + 84, 0);
            BL(0x800C3FE0u, hle_fn_800C1740);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0x10000u;
                R(3) = R(27);
                R(0) = R(4) - 16384;
                R(5) = R(30);
                R(4) = R(0) & 0xFFFFu;
                BL(0x800C4000u, hle_fn_800C3C30);
            } else {
                R(3) = 0x10000u;
                R(0) = R(3) - 16384;
                gm_set_u16(R(27) + 100, R(0));
            }
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(27);
                BL(0x800C4020u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(27) + 108);
            R(3) = R(27) + 108;
            R(4) = R(31) + 1552;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4038u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C4040u:
            R(3) = 0;
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    } else {
        R(3) = 0;
    }
    R(11) = sp + 32;
}

/* 0x800C4060: (by use) */
static void ln_800c4060(GM_CTX) {
    I2_FN(0x800C4060u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80360000u);
    LFS(1, R(5) + 0);
    LFS(2, R(5) + 4);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, (R(31) - 29184));
    BL(0x800C4098u, hle_fn_800C17A0);
    if (CMPU(R(3), 0x2u) == 0) {
        LFS(1, R(29) + 0);
        cr_cmp_u(ctx, 0, R(28), 0x2u);
        LFS(0, R(29) + 4);
        STFS(R(27) + 80, 1);
        STFS(R(27) + 84, 0);
        if (!(CR_BIT(ctx, 2))) {
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(27);
                BL(0x800C40C8u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(27) + 108);
            R(3) = R(27) + 108;
            R(4) = R(31) + 208;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C40E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 1;
    } else {
        if (CMPU(R(3), 0xBu) == 0) {
            LFS(1, R(29) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(29) + 4);
            STFS(R(27) + 80, 1);
            STFS(R(27) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = R(27);
                BL(0x800C4110u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(27) + 108);
            R(3) = R(27) + 108;
            R(4) = R(31) + 656;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4128u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
        } else {
            if (CMPU(R(3), 0xFu) == 0) {
                LFS(1, R(29) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                LFS(0, R(29) + 4);
                STFS(R(27) + 80, 1);
                STFS(R(27) + 84, 0);
                if (!(CR_BIT(ctx, 2))) {
                    R(3) = R(27);
                    BL(0x800C4158u, hle_fn_800C1780);
                }
                R(12) = gm_u32(R(27) + 108);
                R(3) = R(27) + 108;
                R(4) = R(31) + 976;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C4170u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 1;
            } else {
                if (CMPU(R(3), 0x11u) == 0) {
                    LFS(1, R(29) + 0);
                    R(3) = R(28);
                    LFS(0, R(29) + 4);
                    STFS(R(27) + 80, 1);
                    STFS(R(27) + 84, 0);
                    BL(0x800C4198u, hle_fn_800C1700);
                    if (CMPS(R(3), 0) == 0 && (R(3) = R(28), BL(0x800C41A8u, hle_fn_800C1740), CMPS(R(3), 0) == 0)) {
                        R(0) = 16383;
                        gm_set_u16(R(27) + 100, R(0));
                    } else {
                        R(3) = R(27);
                        R(5) = R(30);
                        R(4) = 16383;
                        BL(0x800C41C0u, hle_fn_800C3BC0);
                    }
                    if (CMPS(R(30), 0) == 0) {
                        R(3) = R(27);
                        BL(0x800C41DCu, hle_fn_800C1780);
                    }
                    R(12) = gm_u32(R(27) + 108);
                    R(3) = R(27) + 108;
                    R(4) = R(31) + 1168;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C41F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = 1;
                } else {
                    if (CMPU(R(3), 0x14u) == 0) {
                        LFS(1, R(29) + 0);
                        R(3) = R(28);
                        LFS(0, R(29) + 4);
                        STFS(R(27) + 80, 1);
                        STFS(R(27) + 84, 0);
                        BL(0x800C421Cu, hle_fn_800C1700);
                        if (CMPS(R(3), 0) == 0 && (R(3) = R(28), BL(0x800C422Cu, hle_fn_800C1740), CMPS(R(3), 0) == 0)) {
                            R(3) = 0x10000u;
                            R(0) = R(3) - 32768;
                            gm_set_u16(R(27) + 100, R(0));
                        } else {
                            R(4) = 0x10000u;
                            R(3) = R(27);
                            R(0) = R(4) - 32768;
                            R(5) = R(30);
                            R(4) = R(0) & 0xFFFFu;
                            BL(0x800C424Cu, hle_fn_800C3C30);
                        }
                        if (CMPS(R(30), 0) != 0) {
                            R(3) = R(27);
                            BL(0x800C426Cu, hle_fn_800C1780);
                        }
                        R(12) = gm_u32(R(27) + 108);
                        R(3) = R(27) + 108;
                        R(4) = R(31) + 1232;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800C4284u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = 1;
                    } else {
                        if (CMPU(R(3), 0x17u) == 0) {
                            LFS(1, R(29) + 0);
                            R(3) = R(28);
                            LFS(0, R(29) + 4);
                            STFS(R(27) + 80, 1);
                            STFS(R(27) + 84, 0);
                            BL(0x800C42ACu, hle_fn_800C1740);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = R(27);
                                R(5) = R(30);
                                R(4) = 16383;
                                BL(0x800C42C4u, hle_fn_800C3BC0);
                            } else {
                                R(0) = 16383;
                                gm_set_u16(R(27) + 100, R(0));
                            }
                            if (CMPS(R(30), 0) == 0) {
                                R(3) = R(27);
                                BL(0x800C42E0u, hle_fn_800C1780);
                            }
                            R(12) = gm_u32(R(27) + 108);
                            R(3) = R(27) + 108;
                            R(4) = R(31) + 1360;
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x800C42F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(3) = 1;
                        } else {
                            if (CMPU(R(3), 0x1Bu) == 0) {
                                LFS(1, R(29) + 0);
                                R(3) = R(28);
                                LFS(0, R(29) + 4);
                                STFS(R(27) + 80, 1);
                                STFS(R(27) + 84, 0);
                                BL(0x800C4320u, hle_fn_800C1740);
                                if (CMPS(R(3), 0) != 0) {
                                    R(4) = 0x10000u;
                                    R(3) = R(27);
                                    R(0) = R(4) - 32768;
                                    R(5) = R(30);
                                    R(4) = R(0) & 0xFFFFu;
                                    BL(0x800C4340u, hle_fn_800C3C30);
                                } else {
                                    R(3) = 0x10000u;
                                    R(0) = R(3) - 32768;
                                    gm_set_u16(R(27) + 100, R(0));
                                }
                                if (CMPS(R(30), 0) != 0) {
                                    R(3) = R(27);
                                    BL(0x800C4360u, hle_fn_800C1780);
                                }
                                R(12) = gm_u32(R(27) + 108);
                                R(3) = R(27) + 108;
                                R(4) = R(31) + 1488;
                                R(12) = gm_u32(R(12) + 24);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x800C4378u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(3) = 1;
                            } else {
                                R(3) = 0;
                            }
                        }
                    }
                }
            }
        }
    }
    R(11) = sp + 32;
}

/* 0x800C43A0: (by use) */
static void ln_800c43a0(GM_CTX) {
    I2_FN(0x800C43A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80360000u);
    LFS(1, R(5) + 0);
    LFS(2, R(5) + 4);
    NV_R(29, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(30, R(6));
    NV_R(31, (R(31) - 29184));
    BL(0x800C43D8u, hle_fn_800C17A0);
    if (CMPU(R(3), 0x1Eu) <= 0) {
        R(4) = 0x80310000u;
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 27300;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x800C43F8u:
            LFS(1, R(28) + 0);
            cr_cmp_u(ctx, 0, R(27), 0x2u);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(29);
                    BL(0x800C4420u, hle_fn_800C1780);
                }
                R(12) = gm_u32(R(29) + 108);
                R(3) = R(29) + 108;
                R(4) = R(31) + 208;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C4438u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 1;
            break;
        case 0x800C4440u:
            LFS(1, R(28) + 0);
            cr_cmp_u(ctx, 0, R(27), 0x5u);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(29);
                    BL(0x800C4468u, hle_fn_800C1780);
                }
                R(12) = gm_u32(R(29) + 108);
                R(3) = R(29) + 108;
                R(4) = R(31) + 272;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C4480u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 1;
            break;
        case 0x800C4488u:
            LFS(1, R(28) + 0);
            cr_cmp_u(ctx, 0, R(27), 0x6u);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(30), 0) == 0) {
                    R(3) = R(29);
                    BL(0x800C44B0u, hle_fn_800C1780);
                }
                R(12) = gm_u32(R(29) + 108);
                R(3) = R(29) + 108;
                R(4) = R(31) + 336;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C44C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 1;
            break;
        case 0x800C44D0u:
            LFS(1, R(28) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = R(29);
                BL(0x800C44F0u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 720;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4508u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C4510u:
            LFS(1, R(28) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = R(29);
                BL(0x800C4530u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 912;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4548u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C4550u:
            LFS(1, R(28) + 0);
            R(3) = R(27);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            BL(0x800C4568u, hle_fn_800C1700);
            if (CMPS(R(3), 0) == 0 && (R(3) = R(27), BL(0x800C4578u, hle_fn_800C1740), CMPS(R(3), 0) == 0)) {
                R(0) = 0;
                gm_set_u16(R(29) + 100, R(0));
            } else {
                R(0) = cntlzw(R(30));
                R(3) = R(29);
                R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(4) = 0;
                BL(0x800C4594u, hle_fn_800C3C30);
            }
            if (CMPS(R(30), 0) == 0) {
                R(3) = R(29);
                BL(0x800C45B0u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 1168;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C45C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C45D0u:
            LFS(1, R(28) + 0);
            R(3) = R(27);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            BL(0x800C45E8u, hle_fn_800C1700);
            if (CMPS(R(3), 0) == 0 && (R(3) = R(27), BL(0x800C45F8u, hle_fn_800C1740), CMPS(R(3), 0) == 0)) {
                R(3) = 0x10000u;
                R(0) = R(3) - 16385;
                gm_set_u16(R(29) + 100, R(0));
            } else {
                R(3) = 0x10000u;
                R(0) = cntlzw(R(30));
                R(4) = R(3) - 16385;
                R(3) = R(29);
                R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(4) = R(4) & 0xFFFFu;
                BL(0x800C461Cu, hle_fn_800C3BC0);
            }
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(29);
                BL(0x800C463Cu, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 1232;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4654u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C465Cu:
            LFS(1, R(28) + 0);
            R(3) = R(27);
            LFS(0, R(2) - 26648);
            LFS(2, R(28) + 4);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            BL(0x800C4680u, hle_fn_800C1740);
            if (CMPS(R(3), 0) != 0) {
                R(0) = cntlzw(R(30));
                R(3) = R(29);
                R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(4) = 0;
                BL(0x800C469Cu, hle_fn_800C3C30);
            } else {
                R(0) = 0;
                gm_set_u16(R(29) + 100, R(0));
            }
            if (CMPS(R(30), 0) == 0) {
                R(3) = R(29);
                BL(0x800C46B8u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 1360;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C46D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C46D8u:
            LFS(1, R(28) + 0);
            R(3) = R(27);
            LFS(0, R(2) - 26648);
            LFS(2, R(28) + 4);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            BL(0x800C46FCu, hle_fn_800C1740);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x10000u;
                R(0) = cntlzw(R(30));
                R(4) = R(3) - 16385;
                R(3) = R(29);
                R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(4) = R(4) & 0xFFFFu;
                BL(0x800C4720u, hle_fn_800C3BC0);
            } else {
                R(3) = 0x10000u;
                R(0) = R(3) - 16385;
                gm_set_u16(R(29) + 100, R(0));
            }
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(29);
                BL(0x800C4740u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 1488;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4758u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C4760u:
            R(3) = 0;
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    } else {
        R(3) = 0;
    }
    R(11) = sp + 32;
}

/* 0x800C4780: (by use) */
static void ln_800c4780(GM_CTX) {
    I2_FN(0x800C4780u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80360000u);
    LFS(1, R(5) + 0);
    LFS(2, R(5) + 4);
    NV_R(29, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(30, R(6));
    NV_R(31, (R(31) - 29184));
    BL(0x800C47B8u, hle_fn_800C17A0);
    if (CMPU(R(3), 0x1Cu) <= 0) {
        R(4) = 0x80310000u;
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 27424;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x800C47D8u:
            LFS(1, R(28) + 0);
            cr_cmp_u(ctx, 0, R(27), 0x1u);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(29);
                    BL(0x800C4800u, hle_fn_800C1780);
                }
                R(12) = gm_u32(R(29) + 108);
                R(3) = R(29) + 108;
                R(4) = R(31) + 144;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C4818u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 1;
            break;
        case 0x800C4820u:
            LFS(1, R(28) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = R(29);
                BL(0x800C4840u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 400;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4858u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C4860u:
            LFS(1, R(28) + 0);
            cr_cmp_u(ctx, 0, R(27), 0x6u);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(29);
                    BL(0x800C4888u, hle_fn_800C1780);
                }
                R(12) = gm_u32(R(29) + 108);
                R(3) = R(29) + 108;
                R(4) = R(31) + 336;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C48A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 1;
            break;
        case 0x800C48A8u:
            LFS(1, R(28) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = R(29);
                BL(0x800C48C8u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 592;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C48E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C48E8u:
            LFS(1, R(28) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(3) = R(29);
                BL(0x800C4908u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 784;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4920u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C4928u:
            LFS(1, R(28) + 0);
            R(3) = R(27);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            BL(0x800C4940u, hle_fn_800C1700);
            if (CMPS(R(3), 0) == 0 && (R(3) = R(27), BL(0x800C4950u, hle_fn_800C1740), CMPS(R(3), 0) == 0)) {
                R(0) = 16384;
                gm_set_u16(R(29) + 100, R(0));
            } else {
                R(0) = cntlzw(R(30));
                R(3) = R(29);
                R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(4) = 16384;
                BL(0x800C496Cu, hle_fn_800C3C30);
            }
            if (CMPS(R(30), 0) == 0) {
                R(3) = R(29);
                BL(0x800C4988u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 1104;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C49A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C49A8u:
            LFS(1, R(28) + 0);
            R(3) = R(27);
            LFS(0, R(28) + 4);
            STFS(R(29) + 80, 1);
            STFS(R(29) + 84, 0);
            BL(0x800C49C0u, hle_fn_800C1700);
            if (CMPS(R(3), 0) == 0 && (R(3) = R(27), BL(0x800C49D0u, hle_fn_800C1740), CMPS(R(3), 0) == 0)) {
                R(3) = 0x10000u;
                R(0) = R(3) - 1;
                gm_set_u16(R(29) + 100, R(0));
            } else {
                R(3) = 0x10000u;
                R(0) = cntlzw(R(30));
                R(4) = R(3) - 1;
                R(3) = R(29);
                R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(4) = R(4) & 0xFFFFu;
                BL(0x800C49F4u, hle_fn_800C3BC0);
            }
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(29);
                BL(0x800C4A14u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 1296;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4A2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C4A34u:
            LFS(2, R(28) + 0);
            R(3) = R(27);
            LFS(0, R(2) - 26648);
            LFS(1, R(28) + 4);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
            STFS(R(29) + 84, 1);
            STFS(R(29) + 80, 0);
            BL(0x800C4A54u, hle_fn_800C1740);
            if (CMPS(R(3), 0) != 0) {
                R(0) = cntlzw(R(30));
                R(3) = R(29);
                R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(4) = 16384;
                BL(0x800C4A70u, hle_fn_800C3C30);
            } else {
                R(0) = 16384;
                gm_set_u16(R(29) + 100, R(0));
            }
            if (CMPS(R(30), 0) == 0) {
                R(3) = R(29);
                BL(0x800C4A8Cu, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 1424;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4AA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C4AACu:
            LFS(2, R(28) + 0);
            R(3) = R(27);
            LFS(0, R(2) - 26648);
            LFS(1, R(28) + 4);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
            STFS(R(29) + 84, 1);
            STFS(R(29) + 80, 0);
            BL(0x800C4ACCu, hle_fn_800C1740);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x10000u;
                R(0) = cntlzw(R(30));
                R(4) = R(3) - 1;
                R(3) = R(29);
                R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(4) = R(4) & 0xFFFFu;
                BL(0x800C4AF0u, hle_fn_800C3BC0);
            } else {
                R(3) = 0x10000u;
                R(0) = R(3) - 1;
                gm_set_u16(R(29) + 100, R(0));
            }
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(29);
                BL(0x800C4B10u, hle_fn_800C1780);
            }
            R(12) = gm_u32(R(29) + 108);
            R(3) = R(29) + 108;
            R(4) = R(31) + 1552;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x800C4B28u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        case 0x800C4B30u:
            R(3) = 0;
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    } else {
        R(3) = 0;
    }
    R(11) = sp + 32;
}

/* 0x800C4B50: (by use) */
static void ln_800c4b50(GM_CTX) {
    I2_FN(0x800C4B50u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x800C4B84u, hle_fn_800C17A0);
    LFS(2, R(29) + 0);
    NV_R(31, R(3));
    LFS(0, R(2) - 26648);
    R(3) = R(28);
    LFS(1, R(29) + 4);
    R(4) = R(31);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(sp + 12, 1);
    R(6) = R(30);
    R(5) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x800C4BB4u, hle_fn_800C4060);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(29) + 4);
        R(3) = R(28);
        LFS(0, R(2) - 26648);
        R(4) = R(31);
        R(6) = R(30);
        R(5) = sp + 8;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(sp + 12, 0);
        BL(0x800C4BE0u, hle_fn_800C3CA0);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, R(29) + 0);
            R(0) = cntlzw(R(30));
            STFS(sp + 8, 0);
            R(3) = R(28);
            R(4) = R(31);
            R(5) = sp + 8;
            R(6) = rotl32(R(0), 27) & 0x7FFFFFFu;
            BL(0x800C4C08u, hle_fn_800C43A0);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(28) + 108);
                R(4) = 0x80360000u;
                R(3) = R(28) + 108;
                R(12) = gm_u32(R(12) + 24);
                R(4) = R(4) - 29104;
                ctx->ctr = R(12);
                { ctx->lr = 0x800C4C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x800C4C50: (by use) */
static void ln_800c4c50(GM_CTX) {
    I2_FN(0x800C4C50u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x800C4C84u, hle_fn_800C17A0);
    LFS(2, R(29) + 0);
    NV_R(31, R(3));
    LFS(0, R(2) - 26648);
    R(3) = R(28);
    LFS(1, R(29) + 4);
    R(4) = R(31);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(sp + 12, 1);
    R(6) = R(30);
    R(5) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x800C4CB4u, hle_fn_800C43A0);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(29) + 4);
        R(3) = R(28);
        LFS(0, R(2) - 26648);
        R(4) = R(31);
        R(6) = R(30);
        R(5) = sp + 8;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 12, 0);
        BL(0x800C4CE0u, hle_fn_800C4780);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, R(29) + 0);
            R(0) = cntlzw(R(30));
            STFS(sp + 8, 0);
            R(3) = R(28);
            R(4) = R(31);
            R(5) = sp + 8;
            R(6) = rotl32(R(0), 27) & 0x7FFFFFFu;
            BL(0x800C4D08u, hle_fn_800C4060);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(28) + 108);
                R(4) = 0x80360000u;
                R(3) = R(28) + 108;
                R(12) = gm_u32(R(12) + 24);
                R(4) = R(4) - 29104;
                ctx->ctr = R(12);
                { ctx->lr = 0x800C4D2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x800C4D50: (by use) */
static void ln_800c4d50(GM_CTX) {
    I2_FN(0x800C4D50u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x800C4D84u, hle_fn_800C17A0);
    LFS(2, R(29) + 0);
    NV_R(31, R(3));
    LFS(0, R(2) - 26648);
    R(3) = R(28);
    LFS(1, R(29) + 4);
    R(4) = R(31);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(sp + 12, 1);
    R(6) = R(30);
    R(5) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x800C4DB4u, hle_fn_800C3CA0);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(29) + 4);
        R(3) = R(28);
        LFS(0, R(2) - 26648);
        R(4) = R(31);
        R(6) = R(30);
        R(5) = sp + 8;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 12, 0);
        BL(0x800C4DE0u, hle_fn_800C4060);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, R(29) + 0);
            R(0) = cntlzw(R(30));
            STFS(sp + 8, 0);
            R(3) = R(28);
            R(4) = R(31);
            R(5) = sp + 8;
            R(6) = rotl32(R(0), 27) & 0x7FFFFFFu;
            BL(0x800C4E08u, hle_fn_800C4780);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(28) + 108);
                R(4) = 0x80360000u;
                R(3) = R(28) + 108;
                R(12) = gm_u32(R(12) + 24);
                R(4) = R(4) - 29104;
                ctx->ctr = R(12);
                { ctx->lr = 0x800C4E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x800C4E50: (by use) */
static void ln_800c4e50(GM_CTX) {
    I2_FN(0x800C4E50u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x800C4E84u, hle_fn_800C17A0);
    LFS(2, R(29) + 0);
    NV_R(31, R(3));
    LFS(0, R(2) - 26648);
    R(3) = R(28);
    LFS(1, R(29) + 4);
    R(4) = R(31);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(sp + 12, 1);
    R(6) = R(30);
    R(5) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x800C4EB4u, hle_fn_800C4780);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(29) + 4);
        R(3) = R(28);
        LFS(0, R(2) - 26648);
        R(4) = R(31);
        R(6) = R(30);
        R(5) = sp + 8;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(sp + 12, 0);
        BL(0x800C4EE0u, hle_fn_800C43A0);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, R(29) + 0);
            R(0) = cntlzw(R(30));
            STFS(sp + 8, 0);
            R(3) = R(28);
            R(4) = R(31);
            R(5) = sp + 8;
            R(6) = rotl32(R(0), 27) & 0x7FFFFFFu;
            BL(0x800C4F08u, hle_fn_800C3CA0);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(28) + 108);
                R(4) = 0x80360000u;
                R(3) = R(28) + 108;
                R(12) = gm_u32(R(12) + 24);
                R(4) = R(4) - 29104;
                ctx->ctr = R(12);
                { ctx->lr = 0x800C4F2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x800C4F50: (by use) */
static void ln_800c4f50(GM_CTX) {
    I2_FN(0x800C4F50u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = R(2) - 26584; ctx->f[1].u = ld64(base, ea_); }
    NV_R(31, R(3));
    R(4) = gm_u16(R(3) + 100);
    gm_set_u32(sp + 20, R(4));
    R(4) = sp + 14;
    LFS(3, R(3) + 96);
    gm_set_u32(sp + 16, R(0));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[2].d);
    { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(sp + 28);
    gm_set_u16(R(3) + 100, R(0));
    gm_set_u16(sp + 14, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26592);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800C4FC0u, hle_SinFIdx__Q24nw4r4mathFf);
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    LFS(0, R(31) + 96);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 100);
    R(3) = sp + 12;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    STFS(R(31) + 56, 0);
    gm_set_u16(sp + 12, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26592);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800C4FECu, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 96);
    R(3) = sp + 10;
    LFS(2, R(31) + 88);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    LFS(0, R(31) + 92);
    STFS(R(31) + 64, 2);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 100);
    STFS(R(31) + 60, 1);
    STFS(R(31) + 68, 0);
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26592);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800C5024u, hle_CosFIdx__Q24nw4r4mathFf);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
    LFS(0, R(31) + 64);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 100);
    R(3) = sp + 8;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(R(31) + 64, 0);
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 26592);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x800C5050u, hle_SinFIdx__Q24nw4r4mathFf);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
    LFS(0, R(31) + 68);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C5080: (by use) */
static void ln_800c5080(GM_CTX) {
    I2_FN(0x800C5080u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(30, R(3));
    LFS(0, R(3) + 68);
    LFS(3, R(3) + 64);
    STFS(sp + 16, 3);
    NV_R(31, gm_u16(R(3) + 100));
    STFS(sp + 20, 0);
    BL(0x800C50BCu, hle_fn_800C4F50);
    R(3) = R(30);
    BL(0x800C50C4u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 56);
        LFS(0, R(30) + 60);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(3, sp + 16);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        STFS(R(30) + 68, 2);
        gm_set_u16(R(30) + 100, R(31));
        STFS(R(30) + 56, 1);
        STFS(R(30) + 60, 0);
    } else {
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 100);
        if (CMPS(R(3), 0) < 0) {
            LFS(0, R(30) + 84);
            R(3) = R(30);
            LFS(1, R(30) + 80);
            R(4) = sp + 8;
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
            LFS(2, R(2) - 26648);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[31].d);
            LFS(4, R(2) - 26692);
            LFS(3, R(30) + 96);
            R(5) = 1;
            STFS(R(30) + 56, 4);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
            STFS(R(30) + 60, 3);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            BL(0x800C514Cu, hle_fn_800C4D50);
        } else {
            R(0) = R(3) - 16384;
            R(0) = (uint32_t)(int16_t)R(0);
            if (CMPS(R(0), 0) >= 0) {
                LFS(1, R(30) + 96);
                R(3) = R(30);
                LFS(0, R(2) - 26692);
                R(4) = R(30) + 80;
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                STFS(R(30) + 60, 0);
                R(5) = 1;
                STFS(R(30) + 56, 1);
                BL(0x800C5180u, hle_fn_800C4E50);
            }
        }
    }
}

/* 0x800C51A0: (by use) */
static void ln_800c51a0(GM_CTX) {
    I2_FN(0x800C51A0u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(30, R(3));
    LFS(0, R(3) + 68);
    LFS(3, R(3) + 64);
    STFS(sp + 24, 3);
    NV_R(31, gm_u16(R(3) + 100));
    STFS(sp + 28, 0);
    BL(0x800C51DCu, hle_fn_800C4F50);
    R(3) = R(30);
    BL(0x800C51E4u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 56);
        LFS(0, R(30) + 60);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(3, sp + 24);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        LFS(2, sp + 28);
        STFS(R(30) + 64, 3);
        STFS(R(30) + 68, 2);
        gm_set_u16(R(30) + 100, R(31));
        STFS(R(30) + 56, 1);
        STFS(R(30) + 60, 0);
    } else {
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 100);
        R(3) = R(3) - 16384;
        R(0) = (uint32_t)(int16_t)R(3);
        if (CMPS(R(0), 0) < 0) {
            LFS(0, R(30) + 80);
            R(3) = R(30);
            LFS(2, R(30) + 96);
            R(4) = sp + 16;
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[31].d);
            LFS(0, R(2) - 26648);
            ctx->f[3].u = ctx->f[2].u ^ 0x8000000000000000ull;
            LFS(2, R(2) - 26692);
            STFS(R(30) + 60, 2);
            R(5) = 1;
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
            STFS(R(30) + 56, 3);
            LFS(1, R(30) + 84);
            STFS(sp + 20, 1);
            STFS(sp + 16, 0);
            BL(0x800C526Cu, hle_fn_800C4B50);
        } else {
            R(0) = R(3) - 16384;
            R(0) = (uint32_t)(int16_t)R(0);
            if (CMPS(R(0), 0) >= 0) {
                LFS(0, R(30) + 84);
                R(3) = R(30);
                LFS(2, R(30) + 96);
                R(4) = sp + 8;
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[31].d);
                LFS(0, R(2) - 26648);
                ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
                LFS(3, R(2) - 26692);
                STFS(R(30) + 56, 3);
                R(5) = 1;
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                STFS(R(30) + 60, 2);
                LFS(1, R(30) + 80);
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
                BL(0x800C52BCu, hle_fn_800C4C50);
            }
        }
    }
}

/* 0x800C52E0: (by use) */
static void ln_800c52e0(GM_CTX) {
    I2_FN(0x800C52E0u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(30, R(3));
    LFS(0, R(3) + 68);
    LFS(3, R(3) + 64);
    STFS(sp + 16, 3);
    NV_R(31, gm_u16(R(3) + 100));
    STFS(sp + 20, 0);
    BL(0x800C531Cu, hle_fn_800C4F50);
    R(3) = R(30);
    BL(0x800C5324u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 56);
        LFS(0, R(30) + 60);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(3, sp + 16);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        STFS(R(30) + 68, 2);
        gm_set_u16(R(30) + 100, R(31));
        STFS(R(30) + 56, 1);
        STFS(R(30) + 60, 0);
    } else {
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 100);
        R(3) = (R(3) + 0x10000u);
        R(3) = R(3) - 32768;
        R(0) = (uint32_t)(int16_t)R(3);
        if (CMPS(R(0), 0) < 0) {
            LFS(0, R(30) + 96);
            R(3) = R(30);
            LFS(1, R(2) - 26692);
            R(4) = R(30) + 80;
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(R(30) + 56, 1);
            R(5) = 0;
            STFS(R(30) + 60, 0);
            BL(0x800C5394u, hle_fn_800C4E50);
        } else {
            R(0) = R(3) - 16384;
            R(0) = (uint32_t)(int16_t)R(0);
            if (CMPS(R(0), 0) >= 0) {
                LFS(0, R(30) + 84);
                R(3) = R(30);
                LFS(1, R(30) + 80);
                R(4) = sp + 8;
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                LFS(2, R(2) - 26648);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[31].d);
                LFS(4, R(30) + 96);
                LFS(3, R(2) - 26692);
                R(5) = 0;
                STFS(R(30) + 56, 4);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
                STFS(R(30) + 60, 3);
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
                BL(0x800C53E8u, hle_fn_800C4D50);
            }
        }
    }
}

/* 0x800C5410: (by use) */
static void ln_800c5410(GM_CTX) {
    I2_FN(0x800C5410u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(30, R(3));
    LFS(0, R(3) + 68);
    LFS(3, R(3) + 64);
    STFS(sp + 24, 3);
    NV_R(31, gm_u16(R(3) + 100));
    STFS(sp + 28, 0);
    BL(0x800C544Cu, hle_fn_800C4F50);
    R(3) = R(30);
    BL(0x800C5454u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 56);
        LFS(0, R(30) + 60);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(3, sp + 24);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        LFS(2, sp + 28);
        STFS(R(30) + 64, 3);
        STFS(R(30) + 68, 2);
        gm_set_u16(R(30) + 100, R(31));
        STFS(R(30) + 56, 1);
        STFS(R(30) + 60, 0);
    } else {
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 100);
        R(3) = R(3) + 16384;
        R(0) = (uint32_t)(int16_t)R(3);
        if (CMPS(R(0), 0) < 0) {
            LFS(0, R(30) + 84);
            R(3) = R(30);
            LFS(3, R(30) + 96);
            R(4) = sp + 16;
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[31].d);
            LFS(0, R(2) - 26648);
            LFS(2, R(2) - 26692);
            R(5) = 0;
            STFS(R(30) + 56, 3);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(30) + 60, 2);
            LFS(1, R(30) + 80);
            STFS(sp + 16, 1);
            STFS(sp + 20, 0);
            BL(0x800C54D8u, hle_fn_800C4C50);
        } else {
            R(0) = R(3) - 16384;
            R(0) = (uint32_t)(int16_t)R(0);
            if (CMPS(R(0), 0) >= 0) {
                LFS(0, R(30) + 80);
                R(3) = R(30);
                LFS(3, R(2) - 26692);
                R(4) = sp + 8;
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[31].d);
                LFS(0, R(2) - 26648);
                LFS(2, R(30) + 96);
                R(5) = 0;
                STFS(R(30) + 56, 3);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                STFS(R(30) + 60, 2);
                LFS(1, R(30) + 84);
                STFS(sp + 12, 1);
                STFS(sp + 8, 0);
                BL(0x800C5524u, hle_fn_800C4B50);
            }
        }
    }
}

/* 0x800C5550: dLineMng_c::initializeState_Idle (the state Idle) */
static void ln_initializeState_Idle(GM_CTX) {
}

/* 0x800C5560: dLineMng_c::finalizeState_Idle (the state Idle) */
static void ln_finalizeState_Idle(GM_CTX) {
}

/* 0x800C5570: dLineMng_c::executeState_Idle (the state Idle) */
static void ln_executeState_Idle(GM_CTX) {
}

/* 0x800C5580: dLineMng_c::initializeState_FallDown (the state FallDown) */
static void ln_initializeState_FallDown(GM_CTX) {
}

/* 0x800C5590: dLineMng_c::finalizeState_FallDown (the state FallDown) */
static void ln_finalizeState_FallDown(GM_CTX) {
}

/* 0x800C55A0: dLineMng_c::executeState_FallDown (the state FallDown) */
static void ln_executeState_FallDown(GM_CTX) {
    LFS(3, R(3) + 60);
    LFS(0, R(2) - 26576);
    LFS(2, R(3) + 64);
    LFS(1, R(3) + 56);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(0, R(2) - 26572);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    STFS(R(3) + 64, 1);
    if (CR_BIT(ctx, 0)) {
        ctx->f[3].u = ctx->f[0].u;
    }
    LFS(0, R(3) + 68);
    STFS(R(3) + 60, 3);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
    STFS(R(3) + 68, 0);
    hle_fn_800C3170(ctx, base);
}

/* 0x800C55E0: dLineMng_c::initializeState_Left45 (the state Left45) */
static void ln_initializeState_Left45(GM_CTX) {
    I2_FN(0x800C55E0u);
    NV_R(31, R(3));
    BL(0x800C55F8u, hle_fn_800C3AD0);
    LFS(3, R(31) + 84);
    R(3) = 0x10000u;
    LFS(2, R(2) - 26648);
    R(0) = R(3) - 8192;
    LFS(1, R(31) + 64);
    LFS(0, R(31) + 80);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C5640: dLineMng_c::finalizeState_Left45 (the state Left45) */
static void ln_finalizeState_Left45(GM_CTX) {
}

/* 0x800C5650: dLineMng_c::executeState_Left45 (the state Left45) */
static void ln_executeState_Left45(GM_CTX) {
    I2_FN(0x800C5650u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26568);
    NV_R(31, R(3));
    LFS(1, R(3) + 96);
    LFS(5, R(3) + 68);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(3) + 64);
    LFS(6, R(3) + 64);
    LFS(2, R(3) + 84);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[4].d);
    LFS(1, R(2) - 26648);
    LFS(0, R(3) + 80);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    STFS(sp + 8, 6);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    STFS(sp + 12, 5);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(3) + 56, 4);
    STFS(R(3) + 60, 4);
    STFS(R(3) + 64, 3);
    STFS(R(3) + 68, 0);
    BL(0x800C56B4u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 96);
        LFS(0, R(2) - 26568);
        LFS(2, sp + 8);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(1, sp + 12);
        STFS(R(31) + 64, 2);
        STFS(R(31) + 68, 1);
        STFS(R(31) + 56, 0);
        STFS(R(31) + 60, 0);
    } else {
        LFS(2, R(31) + 64);
        LFS(1, R(31) + 80);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
            R(3) = R(31);
            R(4) = R(31) + 80;
            R(5) = 0;
            BL(0x800C5704u, hle_fn_800C4C50);
        } else {
            LFS(0, R(2) - 26648);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = R(31) + 80;
                R(5) = 0;
                BL(0x800C572Cu, hle_fn_800C4B50);
            }
        }
    }
}

/* 0x800C5740: dLineMng_c::initializeState_Right45 (the state Right45) */
static void ln_initializeState_Right45(GM_CTX) {
    I2_FN(0x800C5740u);
    NV_R(31, R(3));
    BL(0x800C5758u, hle_fn_800C3AD0);
    LFS(1, R(31) + 64);
    R(3) = 0x10000u;
    LFS(0, R(31) + 80);
    R(0) = R(3) - 24576;
    LFS(2, R(31) + 84);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C5790: dLineMng_c::finalizeState_Right45 (the state Right45) */
static void ln_finalizeState_Right45(GM_CTX) {
}

/* 0x800C57A0: dLineMng_c::executeState_Right45 (the state Right45) */
static void ln_executeState_Right45(GM_CTX) {
    I2_FN(0x800C57A0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26568);
    NV_R(31, R(3));
    LFS(1, R(3) + 96);
    LFS(5, R(3) + 68);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(1, R(3) + 64);
    LFS(6, R(3) + 64);
    LFS(0, R(3) + 80);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[4].d);
    LFS(1, R(3) + 84);
    ctx->f[3].u = ctx->f[4].u ^ 0x8000000000000000ull;
    STFS(sp + 8, 6);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(sp + 12, 5);
    STFS(R(3) + 56, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(3) + 60, 3);
    STFS(R(3) + 64, 2);
    STFS(R(3) + 68, 0);
    BL(0x800C5800u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 96);
        LFS(0, R(2) - 26568);
        LFS(3, sp + 8);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(2, sp + 12);
        STFS(R(31) + 64, 3);
        ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
        STFS(R(31) + 68, 2);
        STFS(R(31) + 56, 1);
        STFS(R(31) + 60, 0);
    } else {
        LFS(2, R(31) + 64);
        LFS(1, R(31) + 80);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
            R(3) = R(31);
            R(4) = R(31) + 80;
            R(5) = 0;
            BL(0x800C5854u, hle_fn_800C4E50);
        } else {
            LFS(0, R(2) - 26648);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = R(31) + 80;
                R(5) = 0;
                BL(0x800C587Cu, hle_fn_800C4D50);
            }
        }
    }
}

/* 0x800C5890: dLineMng_c::initializeState_Side (the state Side) */
static void ln_initializeState_Side(GM_CTX) {
    I2_FN(0x800C5890u);
    NV_R(31, R(3));
    BL(0x800C58A8u, hle_fn_800C3AD0);
    LFS(1, R(31) + 84);
    R(3) = 0x10000u;
    LFS(0, R(2) - 26648);
    R(0) = R(3) - 16384;
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C58E0: dLineMng_c::finalizeState_Side (the state Side) */
static void ln_finalizeState_Side(GM_CTX) {
}

/* 0x800C58F0: dLineMng_c::executeState_Side (the state Side) */
static void ln_executeState_Side(GM_CTX) {
    I2_FN(0x800C58F0u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26692);
    NV_R(31, R(3));
    LFS(4, R(3) + 96);
    LFS(0, R(3) + 64);
    LFS(3, R(3) + 64);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[4].d);
    LFS(2, R(3) + 68);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(R(3) + 56, 4);
    STFS(R(3) + 60, 1);
    STFS(R(3) + 64, 0);
    BL(0x800C5934u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, sp + 8);
        LFS(1, sp + 12);
        LFS(3, R(31) + 96);
        LFS(0, R(2) - 26692);
        STFS(R(31) + 64, 2);
        STFS(R(31) + 68, 1);
        STFS(R(31) + 56, 3);
        STFS(R(31) + 60, 0);
    } else {
        LFS(2, R(31) + 64);
        LFS(1, R(31) + 80);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
            R(3) = R(31);
            R(4) = R(31) + 80;
            R(5) = 0;
            BL(0x800C5980u, hle_fn_800C4C50);
        } else {
            LFS(0, R(2) - 26648);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = R(31) + 80;
                R(5) = 0;
                BL(0x800C59A8u, hle_fn_800C4D50);
            }
        }
    }
}

/* 0x800C59C0: dLineMng_c::initializeState_Height (the state Height) */
static void ln_initializeState_Height(GM_CTX) {
    I2_FN(0x800C59C0u);
    NV_R(31, R(3));
    BL(0x800C59D8u, hle_fn_800C3B10);
    LFS(1, R(31) + 80);
    R(0) = 0;
    LFS(0, R(2) - 26648);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(31) + 64, 0);
}

/* 0x800C5A10: dLineMng_c::finalizeState_Height (the state Height) */
static void ln_finalizeState_Height(GM_CTX) {
}

/* 0x800C5A20: dLineMng_c::executeState_Height (the state Height) */
static void ln_executeState_Height(GM_CTX) {
    I2_FN(0x800C5A20u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26692);
    NV_R(31, R(3));
    LFS(4, R(3) + 96);
    LFS(0, R(3) + 68);
    LFS(2, R(3) + 68);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[4].d);
    LFS(3, R(3) + 64);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(R(3) + 56, 1);
    STFS(R(3) + 60, 4);
    STFS(R(3) + 68, 0);
    BL(0x800C5A64u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, sp + 8);
        LFS(1, sp + 12);
        LFS(3, R(31) + 96);
        LFS(0, R(2) - 26692);
        STFS(R(31) + 64, 2);
        STFS(R(31) + 68, 1);
        STFS(R(31) + 56, 0);
        STFS(R(31) + 60, 3);
    } else {
        LFS(1, R(31) + 84);
        LFS(0, R(2) - 26648);
        LFS(2, R(31) + 68);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(3) = R(31);
            R(4) = R(31) + 80;
            R(5) = 1;
            BL(0x800C5AB8u, hle_fn_800C4D50);
        } else {
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = R(31) + 80;
                R(5) = 0;
                BL(0x800C5AD8u, hle_fn_800C4B50);
            }
        }
    }
}

/* 0x800C5AF0: dLineMng_c::initializeState_CornerHeightLine (the state CornerHeightLine) */
static void ln_initializeState_CornerHeightLine(GM_CTX) {
    I2_FN(0x800C5AF0u);
    NV_R(31, R(3));
    BL(0x800C5B08u, hle_fn_800C3B10);
    LFS(1, R(31) + 80);
    R(0) = 0;
    LFS(0, R(2) - 26648);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(31) + 64, 0);
}

/* 0x800C5B40: dLineMng_c::finalizeState_CornerHeightLine (the state CornerHeightLine) */
static void ln_finalizeState_CornerHeightLine(GM_CTX) {
}

/* 0x800C5B50: dLineMng_c::executeState_CornerHeightLine (the state CornerHeightLine) */
static void ln_executeState_CornerHeightLine(GM_CTX) {
    I2_FN(0x800C5B50u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26692);
    NV_R(31, R(3));
    LFS(4, R(3) + 96);
    LFS(0, R(3) + 68);
    LFS(2, R(3) + 68);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[4].d);
    LFS(3, R(3) + 64);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(R(3) + 56, 1);
    STFS(R(3) + 60, 4);
    STFS(R(3) + 68, 0);
    BL(0x800C5B94u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, sp + 8);
        LFS(1, sp + 12);
        LFS(3, R(31) + 96);
        LFS(0, R(2) - 26692);
        STFS(R(31) + 64, 2);
        STFS(R(31) + 68, 1);
        STFS(R(31) + 56, 0);
        STFS(R(31) + 60, 3);
    } else {
        LFS(1, R(31) + 84);
        LFS(0, R(2) - 26648);
        LFS(2, R(31) + 68);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(12) = gm_u32(R(31) + 108);
            R(4) = 0x80360000u;
            R(3) = R(31) + 108;
            R(12) = gm_u32(R(12) + 24);
            R(4) = R(4) - 28720;
            ctx->ctr = R(12);
            { ctx->lr = 0x800C5BF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = R(31) + 80;
                R(5) = 0;
                BL(0x800C5C14u, hle_fn_800C4B50);
            }
        }
    }
}

/* 0x800C5C30: dLineMng_c::initializeState_CornerSideLine (the state CornerSideLine) */
static void ln_initializeState_CornerSideLine(GM_CTX) {
    I2_FN(0x800C5C30u);
    NV_R(31, R(3));
    BL(0x800C5C48u, hle_fn_800C3AD0);
    LFS(1, R(31) + 84);
    R(3) = 0x10000u;
    LFS(0, R(2) - 26648);
    R(0) = R(3) - 16384;
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C5C80: dLineMng_c::finalizeState_CornerSideLine (the state CornerSideLine) */
static void ln_finalizeState_CornerSideLine(GM_CTX) {
}

/* 0x800C5C90: dLineMng_c::executeState_CornerSideLine (the state CornerSideLine) */
static void ln_executeState_CornerSideLine(GM_CTX) {
    I2_FN(0x800C5C90u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26692);
    NV_R(31, R(3));
    LFS(4, R(3) + 96);
    LFS(0, R(3) + 64);
    LFS(3, R(3) + 64);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[4].d);
    LFS(2, R(3) + 68);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(R(3) + 56, 4);
    STFS(R(3) + 60, 1);
    STFS(R(3) + 64, 0);
    BL(0x800C5CD4u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, sp + 8);
        LFS(1, sp + 12);
        LFS(3, R(31) + 96);
        LFS(0, R(2) - 26692);
        STFS(R(31) + 64, 2);
        STFS(R(31) + 68, 1);
        STFS(R(31) + 56, 3);
        STFS(R(31) + 60, 0);
    } else {
        LFS(2, R(31) + 64);
        LFS(1, R(31) + 80);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
            R(3) = R(31);
            R(4) = R(31) + 80;
            R(5) = 0;
            BL(0x800C5D20u, hle_fn_800C4C50);
        } else {
            LFS(0, R(2) - 26648);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 108);
                R(4) = 0x80360000u;
                R(3) = R(31) + 108;
                R(12) = gm_u32(R(12) + 24);
                R(4) = R(4) - 28784;
                ctx->ctr = R(12);
                { ctx->lr = 0x800C5D54u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x800C5D70: dLineMng_c::initializeState_Left30Left (the state Left30Left) */
static void ln_initializeState_Left30Left(GM_CTX) {
    I2_FN(0x800C5D70u);
    NV_R(31, R(3));
    BL(0x800C5D88u, hle_fn_800C3AD0);
    LFS(2, R(31) + 64);
    R(3) = 0x10000u;
    LFS(1, R(31) + 80);
    R(0) = R(3) - 11469;
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    LFS(3, R(31) + 84);
    LFS(2, R(2) - 26648);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[0].d = ctx->f[1].d + ctx->f[0].d;
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C5DE0: dLineMng_c::finalizeState_Left30Left (the state Left30Left) */
static void ln_finalizeState_Left30Left(GM_CTX) {
}

/* 0x800C5DF0: dLineMng_c::executeState_Left30Left (the state Left30Left) */
static void ln_executeState_Left30Left(GM_CTX) {
    I2_FN(0x800C5DF0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26552);
    LFS(5, R(2) - 26628);
    NV_R(31, 0x80360000u);
    NV_R(31, (R(31) - 29184));
    NV_R(30, R(3));
    LFS(1, R(3) + 96);
    LFS(7, R(3) + 68);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(3) + 64);
    LFS(8, R(3) + 64);
    LFS(2, R(3) + 84);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[6].d);
    LFS(0, R(3) + 80);
    LFS(1, R(2) - 26648);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d * ctx->f[6].d);
    STFS(sp + 16, 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    STFS(sp + 20, 7);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d * ctx->f[0].d);
    STFS(R(3) + 56, 6);
    STFS(R(3) + 60, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(3) + 64, 3);
    STFS(R(3) + 68, 0);
    BL(0x800C5E6Cu, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 96);
        LFS(0, R(2) - 26552);
        LFS(3, sp + 16);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(0, R(2) - 26628);
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(30) + 68, 2);
        STFS(R(30) + 56, 1);
        STFS(R(30) + 60, 0);
    } else {
        LFS(2, R(30) + 64);
        LFS(0, R(30) + 80);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(3) = R(30);
            R(4) = R(30) + 80;
            R(5) = 0;
            BL(0x800C5EC4u, hle_fn_800C4C50);
        } else {
            LFS(1, R(2) - 26648);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 80);
                LFS(2, R(30) + 84);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
                STFS(sp + 12, 2);
                STFS(sp + 8, 1);
                BL(0x800C5EF4u, hle_fn_800C17A0);
                if (CMPU(R(3), 0x8u) == 0) {
                    LFS(0, sp + 8);
                    R(3) = R(30) + 108;
                    STFS(R(30) + 80, 0);
                    R(4) = R(31) + 592;
                    R(12) = gm_u32(R(30) + 108);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C5F1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    if (CMPU(R(3), 0xAu) == 0) {
                        LFS(0, sp + 8);
                        R(3) = R(30) + 108;
                        STFS(R(30) + 80, 0);
                        R(4) = R(31) + 720;
                        R(12) = gm_u32(R(30) + 108);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800C5F48u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(30) + 108);
                        R(3) = R(30) + 108;
                        R(4) = R(31) + 80;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800C5F64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x800C5F80: dLineMng_c::initializeState_Left30Right (the state Left30Right) */
static void ln_initializeState_Left30Right(GM_CTX) {
    I2_FN(0x800C5F80u);
    NV_R(31, R(3));
    BL(0x800C5F98u, hle_fn_800C3AD0);
    LFS(2, R(31) + 64);
    R(3) = 0x10000u;
    LFS(1, R(31) + 80);
    R(0) = R(3) - 11469;
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    LFS(3, R(31) + 84);
    LFS(2, R(2) - 26624);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[0].d = ctx->f[1].d + ctx->f[0].d;
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C5FF0: dLineMng_c::finalizeState_Left30Right (the state Left30Right) */
static void ln_finalizeState_Left30Right(GM_CTX) {
}

/* 0x800C6000: dLineMng_c::executeState_Left30Right (the state Left30Right) */
static void ln_executeState_Left30Right(GM_CTX) {
    I2_FN(0x800C6000u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26552);
    LFS(5, R(2) - 26628);
    NV_R(31, 0x80360000u);
    NV_R(31, (R(31) - 29184));
    NV_R(30, R(3));
    LFS(1, R(3) + 96);
    LFS(7, R(3) + 68);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(3) + 64);
    LFS(8, R(3) + 64);
    LFS(2, R(3) + 84);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[6].d);
    LFS(0, R(3) + 80);
    LFS(1, R(2) - 26624);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d * ctx->f[6].d);
    STFS(sp + 16, 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    STFS(sp + 20, 7);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d * ctx->f[0].d);
    STFS(R(3) + 56, 6);
    STFS(R(3) + 60, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(3) + 64, 3);
    STFS(R(3) + 68, 0);
    BL(0x800C607Cu, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 96);
        LFS(0, R(2) - 26552);
        LFS(3, sp + 16);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(0, R(2) - 26628);
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
        STFS(R(30) + 68, 2);
        STFS(R(30) + 56, 1);
        STFS(R(30) + 60, 0);
    } else {
        LFS(2, R(30) + 64);
        LFS(1, R(30) + 80);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
            LFS(1, R(30) + 80);
            LFS(0, R(2) - 26648);
            LFS(2, R(30) + 84);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
            STFS(sp + 12, 2);
            STFS(sp + 8, 1);
            BL(0x800C60E0u, hle_fn_800C17A0);
            if (CMPU(R(3), 0x9u) == 0) {
                LFS(0, sp + 8);
                R(3) = R(30) + 108;
                STFS(R(30) + 80, 0);
                R(4) = R(31) + 528;
                R(12) = gm_u32(R(30) + 108);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C6108u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                if (CMPU(R(3), 0xBu) == 0) {
                    LFS(0, sp + 8);
                    R(3) = R(30) + 108;
                    STFS(R(30) + 80, 0);
                    R(4) = R(31) + 656;
                    R(12) = gm_u32(R(30) + 108);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6134u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(30) + 108);
                    R(3) = R(30) + 108;
                    R(4) = R(31) + 80;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6150u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            LFS(0, R(2) - 26648);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(30) + 80;
                R(5) = 0;
                BL(0x800C6178u, hle_fn_800C4B50);
            }
        }
    }
}

/* 0x800C6190: dLineMng_c::initializeState_Right30Left (the state Right30Left) */
static void ln_initializeState_Right30Left(GM_CTX) {
    I2_FN(0x800C6190u);
    NV_R(31, R(3));
    BL(0x800C61A8u, hle_fn_800C3AD0);
    LFS(2, R(31) + 64);
    R(3) = 0x10000u;
    LFS(1, R(31) + 80);
    R(0) = R(3) - 21300;
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    LFS(2, R(31) + 84);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    ctx->f[0].d = ctx->f[2].d - ctx->f[0].d;
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C61F0: dLineMng_c::finalizeState_Right30Left (the state Right30Left) */
static void ln_finalizeState_Right30Left(GM_CTX) {
}

/* 0x800C6200: dLineMng_c::executeState_Right30Left (the state Right30Left) */
static void ln_executeState_Right30Left(GM_CTX) {
    I2_FN(0x800C6200u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26552);
    LFS(4, R(2) - 26628);
    NV_R(31, 0x80360000u);
    NV_R(31, (R(31) - 29184));
    NV_R(30, R(3));
    LFS(1, R(3) + 96);
    LFS(6, R(3) + 68);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(3) + 64);
    LFS(7, R(3) + 64);
    LFS(1, R(3) + 84);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[5].d);
    LFS(0, R(3) + 80);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[5].d);
    STFS(sp + 16, 7);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(sp + 20, 6);
    ctx->f[3].u = ctx->f[3].u ^ 0x8000000000000000ull;
    STFS(R(3) + 56, 5);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d * ctx->f[0].d);
    STFS(R(3) + 60, 3);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(3) + 64, 2);
    STFS(R(3) + 68, 0);
    BL(0x800C6278u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 96);
        LFS(0, R(2) - 26552);
        LFS(3, sp + 16);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(0, R(2) - 26628);
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(30) + 68, 2);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(30) + 56, 1);
        STFS(R(30) + 60, 0);
    } else {
        LFS(2, R(30) + 64);
        LFS(0, R(30) + 80);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(3) = R(30);
            R(4) = R(30) + 80;
            R(5) = 0;
            BL(0x800C62D4u, hle_fn_800C4E50);
        } else {
            LFS(1, R(2) - 26648);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 80);
                LFS(2, R(30) + 84);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
                STFS(sp + 12, 2);
                STFS(sp + 8, 1);
                BL(0x800C6304u, hle_fn_800C17A0);
                if (CMPU(R(3), 0x8u) == 0) {
                    LFS(1, sp + 8);
                    R(3) = R(30) + 108;
                    LFS(0, sp + 12);
                    R(4) = R(31) + 592;
                    STFS(R(30) + 80, 1);
                    STFS(R(30) + 84, 0);
                    R(12) = gm_u32(R(30) + 108);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6334u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    if (CMPU(R(3), 0xAu) == 0) {
                        LFS(1, sp + 8);
                        R(3) = R(30) + 108;
                        LFS(0, sp + 12);
                        R(4) = R(31) + 720;
                        STFS(R(30) + 80, 1);
                        STFS(R(30) + 84, 0);
                        R(12) = gm_u32(R(30) + 108);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800C6368u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(30) + 108);
                        R(3) = R(30) + 108;
                        R(4) = R(31) + 80;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800C6384u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x800C63A0: dLineMng_c::initializeState_Right30Right (the state Right30Right) */
static void ln_initializeState_Right30Right(GM_CTX) {
    I2_FN(0x800C63A0u);
    NV_R(31, R(3));
    BL(0x800C63B8u, hle_fn_800C3AD0);
    LFS(1, R(31) + 64);
    R(3) = 0x10000u;
    LFS(0, R(31) + 80);
    R(0) = R(3) - 21300;
    LFS(3, R(31) + 84);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(2, R(2) - 26624);
    LFS(0, R(2) - 26628);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(R(31) + 68, 0);
}

/* 0x800C6400: dLineMng_c::finalizeState_Right30Right (the state Right30Right) */
static void ln_finalizeState_Right30Right(GM_CTX) {
}

/* 0x800C6410: dLineMng_c::executeState_Right30Right (the state Right30Right) */
static void ln_executeState_Right30Right(GM_CTX) {
    I2_FN(0x800C6410u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26552);
    LFS(5, R(2) - 26628);
    NV_R(31, 0x80360000u);
    NV_R(31, (R(31) - 29184));
    NV_R(30, R(3));
    LFS(1, R(3) + 96);
    LFS(7, R(3) + 68);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(3) + 64);
    LFS(8, R(3) + 64);
    LFS(2, R(3) + 84);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[6].d);
    LFS(0, R(3) + 80);
    LFS(1, R(2) - 26624);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d * ctx->f[6].d);
    STFS(sp + 16, 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
    STFS(sp + 20, 7);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d * ctx->f[0].d);
    STFS(R(3) + 56, 6);
    STFS(R(3) + 60, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(3) + 64, 3);
    STFS(R(3) + 68, 0);
    BL(0x800C6490u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 96);
        LFS(0, R(2) - 26552);
        LFS(3, sp + 16);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(0, R(2) - 26628);
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(30) + 68, 2);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(30) + 56, 1);
        STFS(R(30) + 60, 0);
    } else {
        LFS(2, R(30) + 64);
        LFS(1, R(30) + 80);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
            LFS(1, R(30) + 80);
            LFS(0, R(2) - 26648);
            LFS(2, R(30) + 84);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
            STFS(sp + 12, 2);
            STFS(sp + 8, 1);
            BL(0x800C64F8u, hle_fn_800C17A0);
            if (CMPU(R(3), 0x9u) == 0) {
                LFS(0, sp + 8);
                R(3) = R(30) + 108;
                STFS(R(30) + 80, 0);
                R(4) = R(31) + 528;
                R(12) = gm_u32(R(30) + 108);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C6520u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                if (CMPU(R(3), 0xBu) == 0) {
                    LFS(1, sp + 8);
                    R(3) = R(30) + 108;
                    LFS(0, sp + 12);
                    R(4) = R(31) + 656;
                    STFS(R(30) + 80, 1);
                    STFS(R(30) + 84, 0);
                    R(12) = gm_u32(R(30) + 108);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6554u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(30) + 108);
                    R(3) = R(30) + 108;
                    R(4) = R(31) + 80;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6570u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            LFS(0, R(2) - 26648);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(30) + 80;
                R(5) = 0;
                BL(0x800C6598u, hle_fn_800C4D50);
            }
        }
    }
}

/* 0x800C65B0: dLineMng_c::initializeState_Left60Up (the state Left60Up) */
static void ln_initializeState_Left60Up(GM_CTX) {
    I2_FN(0x800C65B0u);
    NV_R(31, R(3));
    BL(0x800C65C8u, hle_fn_800C3B10);
    LFS(2, R(31) + 84);
    R(3) = 0x10000u;
    LFS(1, R(31) + 68);
    R(0) = R(3) - 4916;
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    LFS(3, R(31) + 80);
    LFS(2, R(2) - 26648);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->f[1].d - ctx->f[0].d;
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(31) + 64, 0);
}

/* 0x800C6620: dLineMng_c::finalizeState_Left60Up (the state Left60Up) */
static void ln_finalizeState_Left60Up(GM_CTX) {
}

/* 0x800C6630: dLineMng_c::executeState_Left60Up (the state Left60Up) */
static void ln_executeState_Left60Up(GM_CTX) {
    I2_FN(0x800C6630u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26552);
    LFS(2, R(2) - 26628);
    NV_R(31, 0x80360000u);
    NV_R(31, (R(31) - 29184));
    NV_R(30, R(3));
    LFS(1, R(3) + 96);
    LFS(7, R(3) + 68);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(3) + 68);
    LFS(8, R(3) + 64);
    LFS(1, R(3) + 84);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d + ctx->f[6].d);
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d * ctx->f[6].d);
    LFS(3, R(3) + 80);
    LFS(2, R(2) - 26648);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
    STFS(sp + 16, 8);
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    STFS(sp + 20, 7);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[2].d);
    STFS(R(3) + 60, 6);
    STFS(R(3) + 56, 5);
    ctx->f[0].d = ctx->f[1].d - ctx->f[0].d;
    STFS(R(3) + 68, 4);
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(3) + 64, 0);
    BL(0x800C66B4u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 96);
        LFS(0, R(2) - 26552);
        LFS(3, sp + 16);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(0, R(2) - 26628);
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(30) + 68, 2);
        STFS(R(30) + 60, 1);
        STFS(R(30) + 56, 0);
    } else {
        LFS(1, R(30) + 84);
        LFS(2, R(2) - 26648);
        LFS(3, R(30) + 68);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[2].d);
        if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            LFS(0, R(30) + 84);
            LFS(1, R(30) + 80);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
            STFS(sp + 8, 1);
            STFS(sp + 12, 2);
            BL(0x800C671Cu, hle_fn_800C17A0);
            if (CMPU(R(3), 0xDu) == 0) {
                LFS(0, sp + 12);
                R(3) = R(30) + 108;
                STFS(R(30) + 84, 0);
                R(4) = R(31) + 848;
                R(12) = gm_u32(R(30) + 108);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C6744u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                if (CMPU(R(3), 0xEu) == 0) {
                    LFS(0, sp + 12);
                    R(3) = R(30) + 108;
                    STFS(R(30) + 84, 0);
                    R(4) = R(31) + 912;
                    R(12) = gm_u32(R(30) + 108);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6770u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(30) + 108);
                    R(3) = R(30) + 108;
                    R(4) = R(31) + 80;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C678Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(30) + 80;
                R(5) = 0;
                BL(0x800C67ACu, hle_fn_800C4B50);
            }
        }
    }
}

/* 0x800C67D0: dLineMng_c::initializeState_Left60Down (the state Left60Down) */
static void ln_initializeState_Left60Down(GM_CTX) {
    I2_FN(0x800C67D0u);
    NV_R(31, R(3));
    BL(0x800C67E8u, hle_fn_800C3B10);
    LFS(1, R(31) + 84);
    R(3) = 0x10000u;
    LFS(0, R(31) + 68);
    R(0) = R(3) - 4916;
    LFS(3, R(31) + 80);
    { uint32_t ea_ = R(2) - 26544; ctx->f[2].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[2].d = ctx->f[3].d + ctx->f[2].d;
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    ctx->f[1].d = frsp(ctx->f[2].d);
    ctx->f[0].d = ctx->f[1].d - ctx->f[0].d;
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(31) + 64, 0);
}

/* 0x800C6840: dLineMng_c::finalizeState_Left60Down (the state Left60Down) */
static void ln_finalizeState_Left60Down(GM_CTX) {
}

/* 0x800C6850: dLineMng_c::executeState_Left60Down (the state Left60Down) */
static void ln_executeState_Left60Down(GM_CTX) {
    I2_FN(0x800C6850u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26552);
    { uint32_t ea_ = R(2) - 26544; ctx->f[2].u = ld64(base, ea_); }
    NV_R(31, 0x80360000u);
    NV_R(31, (R(31) - 29184));
    NV_R(30, R(3));
    LFS(1, R(3) + 96);
    LFS(3, R(3) + 80);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(3) + 68);
    LFS(1, R(2) - 26628);
    ctx->f[2].d = ctx->f[3].d + ctx->f[2].d;
    LFS(7, R(3) + 68);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d + ctx->f[6].d);
    LFS(0, R(3) + 84);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d * ctx->f[6].d);
    LFS(8, R(3) + 64);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[4].d);
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    STFS(sp + 16, 8);
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    STFS(sp + 20, 7);
    ctx->f[1].d = frsp(ctx->f[2].d);
    STFS(R(3) + 60, 6);
    STFS(R(3) + 56, 5);
    ctx->f[0].d = ctx->f[1].d - ctx->f[0].d;
    STFS(R(3) + 68, 4);
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(3) + 64, 0);
    BL(0x800C68D8u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 96);
        LFS(0, R(2) - 26552);
        LFS(3, sp + 16);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(0, R(2) - 26628);
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(30) + 68, 2);
        STFS(R(30) + 60, 1);
        STFS(R(30) + 56, 0);
    } else {
        LFS(1, R(30) + 84);
        LFS(2, R(2) - 26648);
        LFS(3, R(30) + 68);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[2].d);
        if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(3) = R(30);
            R(4) = R(30) + 80;
            R(5) = 0;
            BL(0x800C6938u, hle_fn_800C4C50);
        } else {
            cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 84);
                LFS(1, R(30) + 80);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
                STFS(sp + 8, 1);
                STFS(sp + 12, 2);
                BL(0x800C6960u, hle_fn_800C17A0);
                if (CMPU(R(3), 0xCu) == 0) {
                    LFS(0, sp + 12);
                    R(3) = R(30) + 108;
                    STFS(R(30) + 84, 0);
                    R(4) = R(31) + 784;
                    R(12) = gm_u32(R(30) + 108);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6988u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    if (CMPU(R(3), 0xFu) == 0) {
                        LFS(0, sp + 12);
                        R(3) = R(30) + 108;
                        STFS(R(30) + 84, 0);
                        R(4) = R(31) + 976;
                        R(12) = gm_u32(R(30) + 108);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800C69B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(30) + 108);
                        R(3) = R(30) + 108;
                        R(4) = R(31) + 80;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800C69D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x800C69F0: dLineMng_c::initializeState_Right60Down (the state Right60Down) */
static void ln_initializeState_Right60Down(GM_CTX) {
    I2_FN(0x800C69F0u);
    NV_R(31, R(3));
    BL(0x800C6A08u, hle_fn_800C3B10);
    LFS(1, R(31) + 84);
    R(3) = 0x10000u;
    LFS(0, R(31) + 68);
    R(0) = R(3) - 27853;
    LFS(3, R(31) + 80);
    { uint32_t ea_ = R(2) - 26544; ctx->f[2].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[2].d = ctx->f[3].d + ctx->f[2].d;
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    ctx->f[1].d = frsp(ctx->f[2].d);
    ctx->f[0].d = ctx->f[1].d + ctx->f[0].d;
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(31) + 64, 0);
}

/* 0x800C6A60: dLineMng_c::finalizeState_Right60Down (the state Right60Down) */
static void ln_finalizeState_Right60Down(GM_CTX) {
}

/* 0x800C6A70: dLineMng_c::executeState_Right60Down (the state Right60Down) */
static void ln_executeState_Right60Down(GM_CTX) {
    I2_FN(0x800C6A70u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26536);
    { uint32_t ea_ = R(2) - 26544; ctx->f[2].u = ld64(base, ea_); }
    NV_R(31, 0x80360000u);
    NV_R(31, (R(31) - 29184));
    NV_R(30, R(3));
    LFS(1, R(3) + 96);
    LFS(3, R(3) + 80);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(3) + 68);
    LFS(1, R(2) - 26628);
    ctx->f[2].d = ctx->f[3].d + ctx->f[2].d;
    LFS(7, R(3) + 68);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d + ctx->f[6].d);
    LFS(0, R(3) + 84);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d * ctx->f[6].d);
    LFS(8, R(3) + 64);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[4].d);
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[3].u = ctx->f[5].u ^ 0x8000000000000000ull;
    STFS(sp + 16, 8);
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    STFS(sp + 20, 7);
    ctx->f[1].d = frsp(ctx->f[2].d);
    STFS(R(3) + 60, 6);
    STFS(R(3) + 56, 3);
    ctx->f[0].d = ctx->f[1].d + ctx->f[0].d;
    STFS(R(3) + 68, 4);
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(3) + 64, 0);
    BL(0x800C6AFCu, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 96);
        LFS(0, R(2) - 26536);
        LFS(3, sp + 16);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(0, R(2) - 26628);
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(30) + 68, 2);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(30) + 60, 1);
        STFS(R(30) + 56, 0);
    } else {
        LFS(1, R(30) + 84);
        LFS(2, R(2) - 26648);
        LFS(3, R(30) + 68);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[2].d);
        if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(3) = R(30);
            R(4) = R(30) + 80;
            R(5) = 0;
            BL(0x800C6B60u, hle_fn_800C4D50);
        } else {
            cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 84);
                LFS(1, R(30) + 80);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
                STFS(sp + 8, 1);
                STFS(sp + 12, 2);
                BL(0x800C6B88u, hle_fn_800C17A0);
                if (CMPU(R(3), 0xCu) == 0) {
                    LFS(0, sp + 12);
                    R(3) = R(30) + 108;
                    STFS(R(30) + 84, 0);
                    R(4) = R(31) + 784;
                    R(12) = gm_u32(R(30) + 108);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6BB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    if (CMPU(R(3), 0xFu) == 0) {
                        LFS(0, sp + 12);
                        R(3) = R(30) + 108;
                        STFS(R(30) + 84, 0);
                        R(4) = R(31) + 976;
                        R(12) = gm_u32(R(30) + 108);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800C6BDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(30) + 108);
                        R(3) = R(30) + 108;
                        R(4) = R(31) + 80;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x800C6BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x800C6C10: dLineMng_c::initializeState_Right60Up (the state Right60Up) */
static void ln_initializeState_Right60Up(GM_CTX) {
    I2_FN(0x800C6C10u);
    NV_R(31, R(3));
    BL(0x800C6C28u, hle_fn_800C3B10);
    LFS(2, R(31) + 84);
    R(3) = 0x10000u;
    LFS(1, R(31) + 68);
    R(0) = R(3) - 27853;
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    LFS(2, R(31) + 80);
    gm_set_u16(R(31) + 100, R(0));
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    ctx->f[0].d = ctx->f[2].d + ctx->f[0].d;
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(31) + 64, 0);
}

/* 0x800C6C70: dLineMng_c::finalizeState_Right60Up (the state Right60Up) */
static void ln_finalizeState_Right60Up(GM_CTX) {
}

/* 0x800C6C80: dLineMng_c::executeState_Right60Up (the state Right60Up) */
static void ln_executeState_Right60Up(GM_CTX) {
    I2_FN(0x800C6C80u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26536);
    LFS(2, R(2) - 26628);
    NV_R(31, 0x80360000u);
    NV_R(31, (R(31) - 29184));
    NV_R(30, R(3));
    LFS(1, R(3) + 96);
    LFS(6, R(3) + 68);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(3) + 68);
    LFS(7, R(3) + 64);
    LFS(1, R(3) + 84);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[5].d);
    { uint32_t ea_ = R(2) - 26560; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d * ctx->f[5].d);
    LFS(2, R(3) + 80);
    STFS(sp + 16, 7);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
    STFS(sp + 20, 6);
    ctx->f[0].d = ctx->f[0].d * ctx->f[1].d;
    STFS(R(3) + 60, 5);
    STFS(R(3) + 56, 4);
    ctx->f[0].d = ctx->f[2].d + ctx->f[0].d;
    STFS(R(3) + 68, 3);
    ctx->f[0].d = frsp(ctx->f[0].d);
    STFS(R(3) + 64, 0);
    BL(0x800C6D00u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 96);
        LFS(0, R(2) - 26536);
        LFS(3, sp + 16);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        LFS(0, R(2) - 26628);
        LFS(2, sp + 20);
        STFS(R(30) + 64, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(30) + 68, 2);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(30) + 60, 1);
        STFS(R(30) + 56, 0);
    } else {
        LFS(1, R(30) + 84);
        LFS(2, R(2) - 26648);
        LFS(3, R(30) + 68);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[2].d);
        if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            LFS(0, R(30) + 84);
            LFS(1, R(30) + 80);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
            STFS(sp + 8, 1);
            STFS(sp + 12, 2);
            BL(0x800C6D6Cu, hle_fn_800C17A0);
            if (CMPU(R(3), 0xDu) == 0) {
                LFS(0, sp + 12);
                R(3) = R(30) + 108;
                STFS(R(30) + 84, 0);
                R(4) = R(31) + 848;
                R(12) = gm_u32(R(30) + 108);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800C6D94u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                if (CMPU(R(3), 0xEu) == 0) {
                    LFS(0, sp + 12);
                    R(3) = R(30) + 108;
                    STFS(R(30) + 84, 0);
                    R(4) = R(31) + 912;
                    R(12) = gm_u32(R(30) + 108);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6DC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(30) + 108);
                    R(3) = R(30) + 108;
                    R(4) = R(31) + 80;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800C6DDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(30) + 80;
                R(5) = 0;
                BL(0x800C6DFCu, hle_fn_800C4E50);
            }
        }
    }
}

/* 0x800C6E20: dLineMng_c::initializeState_Circle (the state Circle) */
static void ln_initializeState_Circle(GM_CTX) {
    I2_FN(0x800C6E20u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26624);
    R(4) = sp + 8;
    LFS(0, R(2) - 26532);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x800C6E44u, hle_fn_800C3A10);
}

/* 0x800C6E60: dLineMng_c::finalizeState_Circle (the state Circle) */
static void ln_finalizeState_Circle(GM_CTX) {
}

/* 0x800C6E70: dLineMng_c::executeState_Circle (the state Circle) */
static void ln_executeState_Circle(GM_CTX) {
    I2_FN(0x800C6E70u);
    gptr sp = gm_frame_sp;
    LFS(2, R(2) - 26528);
    NV_R(30, R(3));
    LFS(0, R(3) + 68);
    LFS(1, R(3) + 64);
    STFS(sp + 8, 1);
    NV_R(31, gm_u16(R(3) + 100));
    STFS(sp + 12, 0);
    LFS(1, R(2) - 26624);
    BL(0x800C6EA8u, hle_fn_800C4F50);
    R(3) = R(30);
    BL(0x800C6EB0u, hle_fn_800C18B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 56);
        LFS(0, R(30) + 60);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(3, sp + 8);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        LFS(2, sp + 12);
        STFS(R(30) + 64, 3);
        STFS(R(30) + 68, 2);
        gm_set_u16(R(30) + 100, R(31));
        STFS(R(30) + 56, 1);
        STFS(R(30) + 60, 0);
    }
}

/* 0x800C6F00: dLineMng_c::initializeState_Circle2x2Leftup (the state Circle2x2Leftup) */
static void ln_initializeState_Circle2x2Leftup(GM_CTX) {
    I2_FN(0x800C6F00u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26648);
    R(4) = sp + 8;
    LFS(0, R(2) - 26524);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x800C6F24u, hle_fn_800C3A10);
}

/* 0x800C6F40: dLineMng_c::finalizeState_Circle2x2Leftup (the state Circle2x2Leftup) */
static void ln_finalizeState_Circle2x2Leftup(GM_CTX) {
}

/* 0x800C6F50: dLineMng_c::executeState_Circle2x2Leftup (the state Circle2x2Leftup) */
static void ln_executeState_Circle2x2Leftup(GM_CTX) {
    LFS(1, R(2) - 26648);
    LFS(2, R(2) - 26520);
    hle_fn_800C51A0(ctx, base);
}

/* 0x800C6F60: dLineMng_c::initializeState_Circle2x2Rightup (the state Circle2x2Rightup) */
static void ln_initializeState_Circle2x2Rightup(GM_CTX) {
    I2_FN(0x800C6F60u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26692);
    R(4) = sp + 8;
    LFS(0, R(2) - 26524);
    STFS(sp + 8, 1);
    LFS(1, R(2) - 26648);
    STFS(sp + 12, 0);
    BL(0x800C6F88u, hle_fn_800C3A10);
}

/* 0x800C6FA0: dLineMng_c::finalizeState_Circle2x2Rightup (the state Circle2x2Rightup) */
static void ln_finalizeState_Circle2x2Rightup(GM_CTX) {
}

/* 0x800C6FB0: dLineMng_c::executeState_Circle2x2Rightup (the state Circle2x2Rightup) */
static void ln_executeState_Circle2x2Rightup(GM_CTX) {
    LFS(1, R(2) - 26648);
    LFS(2, R(2) - 26520);
    hle_fn_800C5080(ctx, base);
}

/* 0x800C6FC0: dLineMng_c::initializeState_Circle2x2LeftDown (the state Circle2x2LeftDown) */
static void ln_initializeState_Circle2x2LeftDown(GM_CTX) {
    I2_FN(0x800C6FC0u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26648);
    R(4) = sp + 8;
    LFS(0, R(2) - 26692);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x800C6FE4u, hle_fn_800C3A10);
}

/* 0x800C7000: dLineMng_c::finalizeState_Circle2x2LeftDown (the state Circle2x2LeftDown) */
static void ln_finalizeState_Circle2x2LeftDown(GM_CTX) {
}

/* 0x800C7010: dLineMng_c::executeState_Circle2x2LeftDown (the state Circle2x2LeftDown) */
static void ln_executeState_Circle2x2LeftDown(GM_CTX) {
    LFS(1, R(2) - 26648);
    LFS(2, R(2) - 26520);
    hle_fn_800C52E0(ctx, base);
}

/* 0x800C7020: dLineMng_c::initializeState_Circle2x2RightDown (the state Circle2x2RightDown) */
static void ln_initializeState_Circle2x2RightDown(GM_CTX) {
    I2_FN(0x800C7020u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26692);
    R(4) = sp + 8;
    LFS(1, R(2) - 26648);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    BL(0x800C7044u, hle_fn_800C3A10);
}

/* 0x800C7060: dLineMng_c::finalizeState_Circle2x2RightDown (the state Circle2x2RightDown) */
static void ln_finalizeState_Circle2x2RightDown(GM_CTX) {
}

/* 0x800C7070: dLineMng_c::executeState_Circle2x2RightDown (the state Circle2x2RightDown) */
static void ln_executeState_Circle2x2RightDown(GM_CTX) {
    LFS(1, R(2) - 26648);
    LFS(2, R(2) - 26520);
    hle_fn_800C5410(ctx, base);
}

/* 0x800C7080: dLineMng_c::initializeState_Circle4x4Rightup (the state Circle4x4Rightup) */
static void ln_initializeState_Circle4x4Rightup(GM_CTX) {
    I2_FN(0x800C7080u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26692);
    R(4) = sp + 8;
    LFS(0, R(2) - 26516);
    STFS(sp + 8, 1);
    LFS(1, R(2) - 26600);
    STFS(sp + 12, 0);
    BL(0x800C70A8u, hle_fn_800C3A10);
}

/* 0x800C70C0: dLineMng_c::finalizeState_Circle4x4Rightup (the state Circle4x4Rightup) */
static void ln_finalizeState_Circle4x4Rightup(GM_CTX) {
}

/* 0x800C70D0: dLineMng_c::executeState_Circle4x4Rightup (the state Circle4x4Rightup) */
static void ln_executeState_Circle4x4Rightup(GM_CTX) {
    LFS(1, R(2) - 26600);
    LFS(2, R(2) - 26512);
    hle_fn_800C5080(ctx, base);
}

/* 0x800C70E0: dLineMng_c::initializeState_Circle4x4LeftUp (the state Circle4x4LeftUp) */
static void ln_initializeState_Circle4x4LeftUp(GM_CTX) {
    I2_FN(0x800C70E0u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26600);
    R(4) = sp + 8;
    LFS(0, R(2) - 26516);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x800C7104u, hle_fn_800C3A10);
}

/* 0x800C7120: dLineMng_c::finalizeState_Circle4x4LeftUp (the state Circle4x4LeftUp) */
static void ln_finalizeState_Circle4x4LeftUp(GM_CTX) {
}

/* 0x800C7130: dLineMng_c::executeState_Circle4x4LeftUp (the state Circle4x4LeftUp) */
static void ln_executeState_Circle4x4LeftUp(GM_CTX) {
    LFS(1, R(2) - 26600);
    LFS(2, R(2) - 26512);
    hle_fn_800C51A0(ctx, base);
}

/* 0x800C7140: dLineMng_c::initializeState_Circle4x4LeftDown (the state Circle4x4LeftDown) */
static void ln_initializeState_Circle4x4LeftDown(GM_CTX) {
    I2_FN(0x800C7140u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 26600);
    R(4) = sp + 8;
    LFS(0, R(2) - 26692);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x800C7164u, hle_fn_800C3A10);
}

/* 0x800C7180: dLineMng_c::finalizeState_Circle4x4LeftDown (the state Circle4x4LeftDown) */
static void ln_finalizeState_Circle4x4LeftDown(GM_CTX) {
}

/* 0x800C7190: dLineMng_c::executeState_Circle4x4LeftDown (the state Circle4x4LeftDown) */
static void ln_executeState_Circle4x4LeftDown(GM_CTX) {
    LFS(1, R(2) - 26600);
    LFS(2, R(2) - 26512);
    hle_fn_800C52E0(ctx, base);
}

/* 0x800C71A0: dLineMng_c::initializeState_Circle4x4RightDown (the state Circle4x4RightDown) */
static void ln_initializeState_Circle4x4RightDown(GM_CTX) {
    I2_FN(0x800C71A0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 26692);
    R(4) = sp + 8;
    LFS(1, R(2) - 26600);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    BL(0x800C71C4u, hle_fn_800C3A10);
}

/* 0x800C71E0: dLineMng_c::finalizeState_Circle4x4RightDown (the state Circle4x4RightDown) */
static void ln_finalizeState_Circle4x4RightDown(GM_CTX) {
}

/* 0x800C71F0: dLineMng_c::executeState_Circle4x4RightDown (the state Circle4x4RightDown) */
static void ln_executeState_Circle4x4RightDown(GM_CTX) {
    LFS(1, R(2) - 26600);
    LFS(2, R(2) - 26512);
    hle_fn_800C5410(ctx, base);
}

/* 0x800C7200: (by use) */
static void ln_800c7200(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7220: (by use) */
static void ln_800c7220(GM_CTX) {
    I2_FN(0x800C7220u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x800C7244u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x800C7260u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800C7278u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x800C7290: (by use) */
static void ln_800c7290(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(0) = R(3) + 64;
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x800C72B0: (by use) */
static void ln_800c72b0(GM_CTX) {
    I2_FN(0x800C72B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x800C72D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800C72F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(31) + 4;
        gm_set_u32(R(31) + 124, R(0));
    }
}

/* 0x800C7310: (by use) */
static void ln_800c7310(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7330: (by use) */
static void ln_800c7330(GM_CTX) {
    I2_FN(0x800C7330u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x800C7360u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x800C7390: (by use) */
static void ln_800c7390(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x800C73A0: (by use) */
static void ln_800c73a0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C73C0: (by use) */
static void ln_800c73c0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C73E0: (by use) */
static void ln_800c73e0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7400: (by use) */
static void ln_800c7400(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7420: (by use) */
static void ln_800c7420(GM_CTX) {
    R(0) = R(3) + 64;
    gm_set_u32(R(3) + 124, R(0));
    R(3) = R(0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7440: (by use) */
static void ln_800c7440(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7460: (by use) */
static void ln_800c7460(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7480: (by use) */
static void ln_800c7480(GM_CTX) {
    { uint32_t ea_ = R(3) + 4; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7490: (by use) */
static void ln_800c7490(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C74A0: (by use) */
static void ln_800c74a0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C74B0: (by use) */
static void ln_800c74b0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C74C0: (by use) */
static void ln_800c74c0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C74D0: (by use) */
static void ln_800c74d0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C74E0: (by use) */
static void ln_800c74e0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C74F0: (by use) */
static void ln_800c74f0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7500: (by use) */
static void ln_800c7500(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C7510: (by use) */
static void ln_800c7510(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800C75B0: the unit's static init */
static void ln_sinit(GM_CTX) {
    I2_FN(0x800C75B0u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80310000u);
    NV_R(29, 0x80360000u);
    NV_R(28, (R(28) + 27040));
    R(3) = R(28) + 904;
    NV_R(27, gm_u32(R(28) + 904));
    R(6) = R(28) + 916;
    R(5) = R(28) + 928;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, (R(29) - 29184));
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1804;
    R(10) = gm_u32(R(28) + 916);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 928);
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
    BL(0x800C7634u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80310000u);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 896));
    NV_R(30, (R(30) + 29700));
    R(12) = gm_u32(sp + 900);
    NV_R(31, 0x800D0000u);
    R(11) = gm_u32(sp + 904);
    R(4) = R(31) - 30624;
    R(10) = gm_u32(sp + 884);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 888);
    R(8) = gm_u32(sp + 892);
    R(7) = gm_u32(sp + 872);
    R(6) = gm_u32(sp + 876);
    R(0) = gm_u32(sp + 880);
    gm_set_u32(R(29) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C769Cu, __register_global_object_802DC780);
    R(3) = R(28) + 940;
    R(6) = R(28) + 952;
    R(5) = R(28) + 964;
    NV_R(27, gm_u32(R(28) + 940));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1832;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 952);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 964);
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
    BL(0x800C76FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 860));
    R(12) = gm_u32(sp + 864);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 868);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 848);
    R(9) = gm_u32(sp + 852);
    R(8) = gm_u32(sp + 856);
    R(7) = gm_u32(sp + 836);
    R(6) = gm_u32(sp + 840);
    R(0) = gm_u32(sp + 844);
    gm_set_u32(R(29) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C7758u, __register_global_object_802DC780);
    R(3) = R(28) + 976;
    R(6) = R(28) + 988;
    R(5) = R(28) + 1000;
    NV_R(27, gm_u32(R(28) + 976));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1864;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 988);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1000);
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
    BL(0x800C77B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 824));
    R(12) = gm_u32(sp + 828);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 832);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 812);
    R(9) = gm_u32(sp + 816);
    R(8) = gm_u32(sp + 820);
    R(7) = gm_u32(sp + 800);
    R(6) = gm_u32(sp + 804);
    R(0) = gm_u32(sp + 808);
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
    BL(0x800C7814u, __register_global_object_802DC780);
    R(3) = R(28) + 1012;
    R(6) = R(28) + 1024;
    R(5) = R(28) + 1036;
    NV_R(27, gm_u32(R(28) + 1012));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1892;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 1024);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1036);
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
    BL(0x800C7874u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 788));
    R(12) = gm_u32(sp + 792);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 796);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 776);
    R(9) = gm_u32(sp + 780);
    R(8) = gm_u32(sp + 784);
    R(7) = gm_u32(sp + 764);
    R(6) = gm_u32(sp + 768);
    R(0) = gm_u32(sp + 772);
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
    BL(0x800C78D0u, __register_global_object_802DC780);
    R(3) = R(28) + 1048;
    R(6) = R(28) + 1060;
    R(5) = R(28) + 1072;
    NV_R(27, gm_u32(R(28) + 1048));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1920;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 1060);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1072);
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
    BL(0x800C7930u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 752));
    R(12) = gm_u32(sp + 756);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 760);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 740);
    R(9) = gm_u32(sp + 744);
    R(8) = gm_u32(sp + 748);
    R(7) = gm_u32(sp + 728);
    R(6) = gm_u32(sp + 732);
    R(0) = gm_u32(sp + 736);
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
    BL(0x800C798Cu, __register_global_object_802DC780);
    R(3) = R(28) + 1084;
    R(6) = R(28) + 1096;
    R(5) = R(28) + 1108;
    NV_R(27, gm_u32(R(28) + 1084));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1948;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 1096);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1108);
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
    BL(0x800C79ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 716));
    R(12) = gm_u32(sp + 720);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 724);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 704);
    R(9) = gm_u32(sp + 708);
    R(8) = gm_u32(sp + 712);
    R(7) = gm_u32(sp + 692);
    R(6) = gm_u32(sp + 696);
    R(0) = gm_u32(sp + 700);
    gm_set_u32(R(29) + 336, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C7A48u, __register_global_object_802DC780);
    R(3) = R(28) + 1120;
    R(6) = R(28) + 1132;
    R(5) = R(28) + 1144;
    NV_R(27, gm_u32(R(28) + 1120));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1976;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 1132);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1144);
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
    BL(0x800C7AA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 688);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 668);
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
    gm_set_u32(R(29) + 400, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C7B04u, __register_global_object_802DC780);
    R(3) = R(28) + 1156;
    R(6) = R(28) + 1168;
    R(5) = R(28) + 1180;
    NV_R(27, gm_u32(R(28) + 1156));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2016;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 1168);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1180);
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
    BL(0x800C7B64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 652);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32(R(29) + 464, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C7BC0u, __register_global_object_802DC780);
    R(3) = R(28) + 1192;
    R(6) = R(28) + 1204;
    R(5) = R(28) + 1216;
    NV_R(27, gm_u32(R(28) + 1192));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2052;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 528;
    R(10) = gm_u32(R(28) + 1204);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1216);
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
    BL(0x800C7C20u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 528;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 616);
    R(5) = R(29) + 512;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(R(29) + 528, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C7C7Cu, __register_global_object_802DC780);
    R(3) = R(28) + 1228;
    R(6) = R(28) + 1240;
    R(5) = R(28) + 1252;
    NV_R(27, gm_u32(R(28) + 1228));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2088;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 592;
    R(10) = gm_u32(R(28) + 1240);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1252);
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
    BL(0x800C7CDCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 592;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 580);
    R(5) = R(29) + 576;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(29) + 592, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C7D38u, __register_global_object_802DC780);
    R(3) = R(28) + 1264;
    R(6) = R(28) + 1276;
    R(5) = R(28) + 1288;
    NV_R(27, gm_u32(R(28) + 1264));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2120;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 656;
    R(10) = gm_u32(R(28) + 1276);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1288);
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
    BL(0x800C7D98u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 656;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 544);
    R(5) = R(29) + 640;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(29) + 656, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C7DF4u, __register_global_object_802DC780);
    R(3) = R(28) + 1300;
    R(6) = R(28) + 1312;
    R(5) = R(28) + 1324;
    NV_R(27, gm_u32(R(28) + 1300));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2152;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 720;
    R(10) = gm_u32(R(28) + 1312);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1324);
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
    BL(0x800C7E54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 720;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 508);
    R(5) = R(29) + 704;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(29) + 720, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C7EB0u, __register_global_object_802DC780);
    R(3) = R(28) + 1336;
    R(6) = R(28) + 1348;
    R(5) = R(28) + 1360;
    NV_R(27, gm_u32(R(28) + 1336));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2188;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 784;
    R(10) = gm_u32(R(28) + 1348);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1360);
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
    BL(0x800C7F10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 784;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 472);
    R(5) = R(29) + 768;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(29) + 784, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C7F6Cu, __register_global_object_802DC780);
    R(3) = R(28) + 1372;
    R(6) = R(28) + 1384;
    R(5) = R(28) + 1396;
    NV_R(27, gm_u32(R(28) + 1372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2220;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 848;
    R(10) = gm_u32(R(28) + 1384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1396);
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
    BL(0x800C7FCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 848;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 436);
    R(5) = R(29) + 832;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(29) + 848, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C8028u, __register_global_object_802DC780);
    R(3) = R(28) + 1408;
    R(6) = R(28) + 1420;
    R(5) = R(28) + 1432;
    NV_R(27, gm_u32(R(28) + 1408));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2256;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 912;
    R(10) = gm_u32(R(28) + 1420);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1432);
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
    BL(0x800C8088u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 912;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 400);
    R(5) = R(29) + 896;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(29) + 912, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C80E4u, __register_global_object_802DC780);
    R(3) = R(28) + 1444;
    R(6) = R(28) + 1456;
    R(5) = R(28) + 1468;
    NV_R(27, gm_u32(R(28) + 1444));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2288;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 976;
    R(10) = gm_u32(R(28) + 1456);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1468);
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
    BL(0x800C8144u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 976;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 364);
    R(5) = R(29) + 960;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(29) + 976, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C81A0u, __register_global_object_802DC780);
    R(3) = R(28) + 1480;
    R(6) = R(28) + 1492;
    R(5) = R(28) + 1504;
    NV_R(27, gm_u32(R(28) + 1480));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2320;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1040;
    R(10) = gm_u32(R(28) + 1492);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1504);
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
    BL(0x800C8200u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1040;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 1024;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(29) + 1040, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C825Cu, __register_global_object_802DC780);
    R(3) = R(28) + 1516;
    R(6) = R(28) + 1528;
    R(5) = R(28) + 1540;
    NV_R(27, gm_u32(R(28) + 1516));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2348;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1104;
    R(10) = gm_u32(R(28) + 1528);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1540);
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
    BL(0x800C82BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1104;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 1088;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(29) + 1104, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C8318u, __register_global_object_802DC780);
    R(3) = R(28) + 1552;
    R(6) = R(28) + 1564;
    R(5) = R(28) + 1576;
    NV_R(27, gm_u32(R(28) + 1552));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2384;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1168;
    R(10) = gm_u32(R(28) + 1564);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1576);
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
    BL(0x800C8378u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1168;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 1152;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(29) + 1168, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C83D4u, __register_global_object_802DC780);
    R(3) = R(28) + 1588;
    R(6) = R(28) + 1600;
    R(5) = R(28) + 1612;
    NV_R(27, gm_u32(R(28) + 1588));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1232;
    R(10) = gm_u32(R(28) + 1600);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1612);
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
    BL(0x800C8434u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1232;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 1216;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 1232, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C8490u, __register_global_object_802DC780);
    R(3) = R(28) + 1624;
    R(6) = R(28) + 1636;
    R(5) = R(28) + 1648;
    NV_R(27, gm_u32(R(28) + 1624));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2464;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1296;
    R(10) = gm_u32(R(28) + 1636);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1648);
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
    BL(0x800C84F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1296;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 1280;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 1296, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C854Cu, __register_global_object_802DC780);
    R(3) = R(28) + 1660;
    R(6) = R(28) + 1672;
    R(5) = R(28) + 1684;
    NV_R(27, gm_u32(R(28) + 1660));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2504;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1360;
    R(10) = gm_u32(R(28) + 1672);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1684);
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
    BL(0x800C85ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1360;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 1344;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 1360, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C8608u, __register_global_object_802DC780);
    R(3) = R(28) + 1696;
    R(6) = R(28) + 1708;
    R(5) = R(28) + 1720;
    NV_R(27, gm_u32(R(28) + 1696));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2544;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1424;
    R(10) = gm_u32(R(28) + 1708);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1720);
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
    BL(0x800C8668u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1424;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 1408;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 1424, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C86C4u, __register_global_object_802DC780);
    R(3) = R(28) + 1732;
    R(6) = R(28) + 1744;
    R(5) = R(28) + 1756;
    NV_R(27, gm_u32(R(28) + 1732));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2580;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1488;
    R(10) = gm_u32(R(28) + 1744);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1756);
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
    BL(0x800C8724u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1488;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 30624;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 1472;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 1488, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C8780u, __register_global_object_802DC780);
    R(3) = R(28) + 1768;
    R(6) = R(28) + 1780;
    R(5) = R(28) + 1792;
    NV_R(27, gm_u32(R(28) + 1768));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2620;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1552;
    R(10) = gm_u32(R(28) + 1780);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1792);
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
    BL(0x800C87E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1552;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 30624;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 1536;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 1552, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800C883Cu, __register_global_object_802DC780);
    R(11) = sp + 944;
}

/* 0x800EA630: (by use) */
static void wa_800ea630(GM_CTX) {
    I2_FN(0x800EA630u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80320000u;
    R(5) = R(5) - 19560;
    NV_R(31, R(4));
    R(4) = R(13) - 28448;
    NV_R(30, R(3));
    R(6) = gm_u32(R(13) - 22088);
    R(3) = R(6) + 4;
    BL(0x800EA664u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(5) = gm_u32(R(30) + 48);
    R(4) = R(13) - 28456;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(30);
    R(0) = R(5) + 1;
    R(0) = rotl32(R(0), 2) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800EA684u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(5) = R(31);
    R(3) = R(30) + 4;
    R(4) = sp + 8;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x800EA6A4u, hle_fn_8016A3A0);
    R(3) = R(30) + 4;
    BL(0x800EA6ACu, hle_sub_80064BD0);
}

/* 0x800EA6D0: (by use) */
static void wa_800ea6d0(GM_CTX) {
    R(0) = gm_u32(R(3) + 76);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 4; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
}

/* 0x800EA6F0: (by use) */
static void wa_800ea6f0(GM_CTX) {
    I2_FN(0x800EA6F0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 24);
    LFS(1, R(3) + 20);
    LFS(2, R(3) + 16);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 40);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 42);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 44);
    R(3) = sp + 40;
    gm_set_u16(sp + 24, R(0));
    BL(0x800EA744u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = sp + 56;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x800EA758u, hle_PSMTXTrans);
    R(0) = gm_u16(sp + 22);
    R(3) = sp + 56;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x800EA76Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = sp + 56;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x800EA780u, hle_applyRotationZ__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = sp + 56;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x800EA794u, hle_applyRotationX__4mMtxFPs);
    R(3) = R(31) + 4;
    R(4) = sp + 56;
    BL(0x800EA7A0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(0, R(2) - 25284);
    R(3) = R(31) + 4;
    STFS(sp + 28, 0);
    R(4) = sp + 28;
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    BL(0x800EA7BCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x800EA7D0: (by use) */
static void wa_800ea7d0(GM_CTX) {
    I2_FN(0x800EA7D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(2, R(3) + 72);
    LFS(0, R(3) + 60);
    LFS(1, R(3) + 64);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
    LFS(0, R(3) + 52);
    LFS(3, R(3) + 68);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(0, R(3) + 56);
    STFS(sp + 16, 2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x800EA820u, hle_fn_801611C0);
    LFS(1, sp + 16);
    LFS(0, sp + 8);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[1].d);
    LFS(2, R(2) - 25280);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[0].d);
    gm_set_u16(R(31) + 42, R(3));
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[2].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        ctx->f[1].u = ctx->f[31].u;
        BL(0x800EA854u, hle_FrSqrt__Q24nw4r4mathFf);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[31].d * ctx->f[1].d);
    }
    LFS(0, sp + 12);
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
    BL(0x800EA864u, hle_fn_801611C0);
    LFS(3, R(31) + 52);
    R(0) = 0;
    LFS(2, R(31) + 64);
    LFS(1, R(31) + 56);
    LFS(0, R(31) + 68);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[2].d);
    LFS(4, R(2) - 25276);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(1, R(31) + 60);
    LFS(0, R(31) + 72);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[3].d);
    gm_set_u16(R(31) + 40, R(3));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[2].d);
    gm_set_u16(R(31) + 44, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d * ctx->f[0].d);
    STFS(R(31) + 16, 3);
    STFS(R(31) + 20, 1);
    STFS(R(31) + 24, 0);
}

/* 0x800EA8D0: (by use) */
static void wa_800ea8d0(GM_CTX) {
    R(0) = gm_u32(R(3) + 76);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
    } else {
        LFS(2, R(3) + 32);
        LFS(1, R(2) - 25272);
        LFS(0, R(2) - 25268);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
        STFS(R(3) + 32, 1);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            STFS(R(3) + 32, 0);
        }
        LFS(1, R(3) + 16);
        LFS(0, R(3) + 28);
        R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 40);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[0].d);
        LFS(1, R(3) + 20);
        LFS(0, R(3) + 32);
        R(5) = R(5) + 2048;
        R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 44);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[0].d);
        LFS(1, R(3) + 24);
        R(0) = R(4) + 1024;
        LFS(0, R(3) + 36);
        STFS(R(3) + 16, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(R(3) + 20, 2);
        STFS(R(3) + 24, 0);
        gm_set_u16(R(3) + 40, R(5));
        gm_set_u16(R(3) + 44, R(0));
        R(4) = gm_u32(R(13) - 22656);
        LFS(0, R(4) + 60);
        LFS(1, R(4) + 68);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(0) = 1;
            gm_set_u32(R(3) + 76, R(0));
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x800EA980: (by use) */
static void wa_800ea980(GM_CTX) {
    I2_FN(0x800EA980u);
    LFS(1, R(2) - 25252);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800EA9A4u, hle_fn_800B2F10);
    LFS(0, R(2) - 25256);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = R(2) - 25264;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[1].d);
    LFS(0, R(3) + R(0));
    LFS(1, R(2) - 25244);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    STFS(R(30) + 28, 0);
    BL(0x800EA9C8u, hle_fn_800B2F10);
    LFS(2, R(2) - 25248);
    LFS(0, R(2) - 25280);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    STFS(R(30) + 36, 0);
    STFS(R(30) + 32, 1);
}

/* 0x800EAA00: (by use) */
static void wa_800eaa00(GM_CTX) {
    I2_FN(0x800EAA00u);
    NV_R(31, R(6));
    NV_R(30, R(3));
    LFS(0, R(4) + 0);
    STFS(R(3) + 248, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 252, 0);
    LFS(0, R(4) + 8);
    STFS(R(3) + 256, 0);
    gm_set_u8(R(3) + 320, R(5));
    gm_set_u8(R(3) + 321, R(6));
    STFS(R(3) + 312, 1);
    STFS(R(3) + 308, 2);
    BL(0x800EAA48u, hle_fn_800EAF90);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x800EAA54u, hle_fn_800EB040);
}

/* 0x800EAA70: (by use) */
static void wa_800eaa70(GM_CTX) {
    I2_FN(0x800EAA70u);
    R(4) = R(3) + 248;
    NV_R(31, R(3));
    LFS(1, R(3) + 312);
    LFS(2, R(3) + 308);
    BL(0x800EAA94u, hle_fn_800EAF90);
    R(3) = R(31);
    BL(0x800EAA9Cu, hle_fn_800EB290);
    R(3) = R(31);
    BL(0x800EAAA4u, hle_fn_800EB410);
}

/* 0x800EAAC0: (by use) */
static void wa_800eaac0(GM_CTX) {
    I2_FN(0x800EAAC0u);
    NV_R(31, R(3));
    LFS(0, R(4) + 0);
    STFS(R(3) + 248, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 252, 0);
    LFS(0, R(4) + 8);
    STFS(R(3) + 256, 0);
    BL(0x800EAAF0u, hle_fn_800EAF90);
    R(3) = R(31);
    BL(0x800EAAF8u, hle_fn_800EB290);
    R(3) = R(31);
    BL(0x800EAB00u, hle_fn_800EB410);
}

/* 0x800EAB20: (by use) */
static void wa_800eab20(GM_CTX) {
    I2_FN(0x800EAB20u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(0, R(3) + 268);
    LFS(1, R(3) + 264);
    LFS(2, R(3) + 260);
    STFS(sp + 52, 2);
    R(4) = gm_u32(R(13) - 21688);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    LFS(0, R(3) + 280);
    LFS(1, R(3) + 276);
    LFS(2, R(3) + 272);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    gm_set_u16(sp + 32, R(0));
    gm_set_u16(sp + 34, R(0));
    gm_set_u16(sp + 36, R(0));
    R(0) = gm_u8(R(4) + 4620);
    if (CMPU(R(0), 0x7u) != 0 || (R(0) = gm_u8(R(4) + 4621), CMPU(R(0), 0x17u) != 0) || (R(0) = gm_u8(R(4) + 4622), CMPU(R(0), 0x3u) != 0)) {
        R(3) = sp + 52;
        R(4) = sp + 32;
        R(5) = 1;
        BL(0x800EABB4u, hle_fn_80064AF0);
        LFS(3, sp + 60);
        R(3) = sp + 64;
        LFS(2, sp + 56);
        LFS(1, sp + 52);
        BL(0x800EABC8u, hle_PSMTXTrans);
        R(0) = gm_u16(sp + 34);
        R(3) = sp + 64;
        gm_set_u16(sp + 28, R(0));
        R(4) = sp + 28;
        BL(0x800EABDCu, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(sp + 32);
        R(3) = sp + 64;
        gm_set_u16(sp + 24, R(0));
        R(4) = sp + 24;
        BL(0x800EABF0u, hle_applyRotationX__4mMtxFPs);
        R(0) = gm_u16(sp + 36);
        R(3) = sp + 64;
        gm_set_u16(sp + 20, R(0));
        R(4) = sp + 20;
        BL(0x800EAC04u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(30) + 32;
        R(4) = sp + 64;
        BL(0x800EAC10u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30) + 32;
        R(4) = sp + 40;
        BL(0x800EAC1Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(30) + 32;
        R(4) = 0;
        BL(0x800EAC28u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(3) = R(30);
        R(6) = R(31);
        R(4) = 1;
        R(5) = 0;
        BL(0x800EAC3Cu, hle_fn_800EAD90);
        R(3) = R(30);
        R(6) = R(31);
        R(4) = 2;
        R(5) = 1;
        BL(0x800EAC50u, hle_fn_800EAD90);
        R(3) = R(30);
        R(6) = R(31);
        R(4) = 3;
        R(5) = 2;
        BL(0x800EAC64u, hle_fn_800EAD90);
        R(12) = gm_u32(R(30) + 32);
        R(3) = R(30) + 32;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EAC78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u8(R(30) + 321);
        R(0) = R(3) + 254;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) <= 0) {
            LFS(1, R(30) + 284);
            R(0) = 0;
            STFS(sp + 52, 1);
            R(3) = sp + 64;
            LFS(2, R(30) + 288);
            STFS(sp + 56, 2);
            LFS(3, R(30) + 292);
            STFS(sp + 60, 3);
            LFS(0, R(30) + 296);
            STFS(sp + 40, 0);
            LFS(0, R(30) + 300);
            STFS(sp + 44, 0);
            LFS(0, R(30) + 304);
            STFS(sp + 48, 0);
            gm_set_u16(sp + 32, R(0));
            gm_set_u16(sp + 34, R(0));
            gm_set_u16(sp + 36, R(0));
            BL(0x800EACD4u, hle_PSMTXTrans);
            R(0) = gm_u16(sp + 34);
            R(3) = sp + 64;
            gm_set_u16(sp + 16, R(0));
            R(4) = sp + 16;
            BL(0x800EACE8u, hle_applyRotationY__4mMtxFPs);
            R(0) = gm_u16(sp + 32);
            R(3) = sp + 64;
            gm_set_u16(sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x800EACFCu, hle_applyRotationX__4mMtxFPs);
            R(0) = gm_u16(sp + 36);
            R(3) = sp + 64;
            gm_set_u16(sp + 8, R(0));
            R(4) = sp + 8;
            BL(0x800EAD10u, hle_applyRotationZ__4mMtxFPs);
            R(3) = R(30) + 96;
            R(4) = sp + 64;
            BL(0x800EAD1Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(30) + 96;
            R(4) = sp + 40;
            BL(0x800EAD28u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(30) + 96;
            R(4) = 0;
            BL(0x800EAD34u, hle_calcWorld__Q23m3d5mdl_cFb);
            R(3) = R(30);
            R(6) = R(31);
            R(4) = 1;
            R(5) = 0;
            BL(0x800EAD48u, hle_fn_800EAE90);
            R(3) = R(30);
            R(6) = R(31);
            R(4) = 2;
            R(5) = 1;
            BL(0x800EAD5Cu, hle_fn_800EAE90);
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30) + 96;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x800EAD70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x800EAD90: (by use) */
static void wa_800ead90(GM_CTX) {
    I2_FN(0x800EAD90u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(3) = R(3) + 32;
    BL(0x800EADBCu, hle_fn_80168400);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, 0);
    for (;;) {
        R(3) = sp + 24;
        BL(0x800EAE64u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) < 0) {
            GM_LOOP();
            R(4) = R(31);
            R(3) = R(27) + 32;
            BL(0x800EADD4u, hle_fn_80168480);
            R(0) = gm_u32(R(3) + 60);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(3) + R(0);
            } else {
                R(3) = 0;
            }
            R(0) = R(3) + 32;
            gm_set_u32(sp + 20, R(0));
            R(4) = R(28);
            R(3) = sp + 20;
            R(5) = sp + 16;
            BL(0x800EAE04u, hle_fn_8023D300);
            gm_set_u8(sp + 19, R(30));
            R(4) = R(31);
            R(5) = R(28);
            R(3) = R(27) + 32;
            R(0) = gm_u32(sp + 16);
            R(6) = sp + 12;
            gm_set_u32(sp + 12, R(0));
            R(7) = 0;
            BL(0x800EAE28u, hle_fn_801685E0);
            R(4) = R(29);
            R(3) = sp + 20;
            R(5) = sp + 16;
            BL(0x800EAE38u, hle_fn_8023D460);
            R(0) = gm_u32(sp + 16);
            R(4) = R(31);
            gm_set_u32(sp + 8, R(0));
            R(5) = R(29);
            R(3) = R(27) + 32;
            R(6) = sp + 8;
            R(7) = 0;
            BL(0x800EAE58u, hle_fn_80168880);
            NV_R(31, (R(31) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x800EAE90: (by use) */
static void wa_800eae90(GM_CTX) {
    I2_FN(0x800EAE90u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(3) = R(3) + 96;
    BL(0x800EAEBCu, hle_fn_80168400);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, 0);
    for (;;) {
        R(3) = sp + 24;
        BL(0x800EAF64u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) < 0) {
            GM_LOOP();
            R(4) = R(31);
            R(3) = R(27) + 96;
            BL(0x800EAED4u, hle_fn_80168480);
            R(0) = gm_u32(R(3) + 60);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(3) + R(0);
            } else {
                R(3) = 0;
            }
            R(0) = R(3) + 32;
            gm_set_u32(sp + 20, R(0));
            R(4) = R(28);
            R(3) = sp + 20;
            R(5) = sp + 16;
            BL(0x800EAF04u, hle_fn_8023D300);
            gm_set_u8(sp + 19, R(30));
            R(4) = R(31);
            R(5) = R(28);
            R(3) = R(27) + 96;
            R(0) = gm_u32(sp + 16);
            R(6) = sp + 12;
            gm_set_u32(sp + 12, R(0));
            R(7) = 0;
            BL(0x800EAF28u, hle_fn_801685E0);
            R(4) = R(29);
            R(3) = sp + 20;
            R(5) = sp + 16;
            BL(0x800EAF38u, hle_fn_8023D460);
            R(0) = gm_u32(sp + 16);
            R(4) = R(31);
            gm_set_u32(sp + 8, R(0));
            R(5) = R(29);
            R(3) = R(27) + 96;
            R(6) = sp + 8;
            R(7) = 0;
            BL(0x800EAF58u, hle_fn_80168880);
            NV_R(31, (R(31) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x800EAF90: (by use) */
static void wa_800eaf90(GM_CTX) {
    LFS(9, R(2) - 25240);
    LFS(4, R(2) - 25232);
    ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[1].d * ctx->f[9].d);
    LFS(7, R(2) - 25236);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[9].d);
    R(5) = gm_u8(R(3) + 321);
    STFS(R(3) + 272, 8);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[2].d);
    STFS(R(3) + 276, 0);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[4].d * ctx->f[1].d);
    R(0) = R(5) + 254;
    STFS(R(3) + 280, 7);
    R(0) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 0);
    LFS(5, R(4) + 8);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[6].d);
    STFS(R(3) + 268, 5);
    STFS(R(3) + 260, 0);
    STFS(R(3) + 264, 1);
    if (!(CR_BIT(ctx, 1))) {
        LFS(5, R(2) - 25228);
        STFS(R(3) + 296, 8);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d + ctx->f[2].d);
        LFS(3, R(2) - 25224);
        STFS(R(3) + 304, 7);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[9].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[1].d);
        STFS(R(3) + 300, 0);
        LFS(0, R(4) + 4);
        LFS(4, R(4) + 8);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[5].d + ctx->f[0].d);
        LFS(0, R(4) + 0);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[3].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[6].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
        STFS(R(3) + 292, 3);
        STFS(R(3) + 284, 0);
        STFS(R(3) + 288, 1);
    }
}

/* 0x800EB040: (by use) */
static void wa_800eb040(GM_CTX) {
    I2_FN(0x800EB040u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    NV_R(26, 0x80320000u);
    NV_R(31, gm_u32(R(13) - 21688));
    NV_R(30, R(4));
    R(5) = gm_u32(R(5) + 31816);
    NV_R(29, R(3));
    NV_R(26, (R(26) - 19536));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    BL(0x800EB080u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(6) = gm_u32(R(13) - 22088);
    NV_R(28, rotl32(R(30), 2) & 0x3FCu);
    R(3) = R(26) + 92;
    R(5) = R(26) + 264;
    R(4) = gm_u32(R(3) + R(28));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(28));
    BL(0x800EB0A0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 28, R(3));
    R(4) = R(26) + 388;
    R(3) = R(29) + 28;
    R(4) = gm_u32(R(4) + R(28));
    BL(0x800EB0B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x802F0000u;
    gm_set_u32(sp + 28, R(3));
    R(4) = R(4) + 12344;
    NV_R(27, R(3));
    R(6) = gm_u32(R(4) + R(28));
    R(5) = R(29);
    R(3) = R(29) + 32;
    R(4) = sp + 28;
    R(7) = 1;
    R(8) = 0;
    BL(0x800EB0E0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(4) = R(26) + 416;
    R(3) = R(29) + 28;
    R(4) = gm_u32(R(4) + R(28));
    BL(0x800EB0F0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(28, R(3));
    R(6) = R(29);
    R(3) = R(29) + 160;
    gm_set_u32(sp + 24, R(27));
    R(4) = sp + 24;
    R(5) = sp + 20;
    R(7) = 0;
    R(8) = 1;
    BL(0x800EB118u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 36, R(28));
    R(3) = R(29) + 160;
    R(4) = R(29) + 32;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 0;
    BL(0x800EB134u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(2) - 25236);
    R(3) = R(29) + 32;
    R(4) = R(29) + 160;
    BL(0x800EB144u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u16(R(28) + 32);
    cr_cmp_u(ctx, 0, R(30), 0x5u);
    gm_set_u32(R(29) + 316, R(0));
    if (CR_BIT(ctx, 2) || CMPU(R(30), 0x1u) <= 0) {
        R(3) = R(29) + 32;
        R(4) = (uint32_t)-1;
        R(5) = 133;
        BL(0x800EB16Cu, hle_fn_8016A2A0);
    }
    R(0) = R(30) + 254;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        if (CMPU(R(30), 0x2u) == 0) {
            R(3) = R(29) + 28;
            R(4) = R(26) + 444;
            BL(0x800EB190u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
            NV_R(28, R(3));
        } else {
            R(3) = R(29) + 28;
            R(4) = R(26) + 460;
            BL(0x800EB1A4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
            NV_R(28, R(3));
        }
        gm_set_u32(sp + 16, R(28));
        R(5) = R(29);
        R(3) = R(29) + 96;
        R(4) = sp + 16;
        R(6) = 293;
        R(7) = 1;
        R(8) = 0;
        BL(0x800EB1C8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        if (CMPU(R(30), 0x2u) == 0) {
            R(3) = R(29) + 28;
            R(4) = R(26) + 444;
            BL(0x800EB1DCu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
            NV_R(30, R(3));
        } else {
            R(3) = R(29) + 28;
            R(4) = R(26) + 460;
            BL(0x800EB1F0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
            NV_R(30, R(3));
        }
        gm_set_u32(sp + 8, R(30));
        R(6) = R(29);
        R(3) = R(29) + 204;
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(28));
        R(5) = sp + 8;
        R(7) = 0;
        R(8) = 1;
        BL(0x800EB218u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
        gm_set_u32(sp + 32, R(30));
        R(3) = R(29) + 204;
        R(4) = R(29) + 96;
        R(5) = sp + 32;
        R(6) = 0;
        R(7) = 0;
        BL(0x800EB234u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        LFS(1, R(2) - 25236);
        R(3) = R(29) + 96;
        R(4) = R(29) + 204;
        BL(0x800EB244u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(0) = gm_u8(R(31) + 4620);
        if (CMPU(R(0), 0x7u) == 0 && (R(0) = gm_u8(R(31) + 4621), CMPU(R(0), 0x1u) == 0)) {
            R(3) = R(29) + 96;
            R(4) = (uint32_t)-1;
            R(5) = 133;
            BL(0x800EB26Cu, hle_fn_8016A2A0);
        }
    }
    R(3) = R(29);
    BL(0x800EB274u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
    R(11) = sp + 64;
}

/* 0x800EB290: (by use) */
static void wa_800eb290(GM_CTX) {
    I2_FN(0x800EB290u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(3) + 36));
    if (CMPS(R(30), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(30);
        R(4) = R(4) - 28688;
        gm_set_u32(sp + 12, R(4));
        R(4) = sp + 12;
        R(12) = gm_u32(R(30) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EB2E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = sp + 176;
    if (!(CR_BIT(ctx, 2))) {
        R(4) = R(30);
    } else {
        R(4) = 0;
    }
    R(5) = 0;
    BL(0x800EB30Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 176;
    R(4) = 0;
    BL(0x800EB318u, hle_fn_8025C470);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 128;
    LFS(0, R(29) + 276);
    LFS(3, R(29) + 280);
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(1, R(29) + 272);
    BL(0x800EB334u, hle_PSMTXScale);
    R(3) = sp + 20;
    R(5) = sp + 128;
    R(4) = 0;
    BL(0x800EB344u, hle_fn_8023CFA0);
    R(3) = gm_u8(R(29) + 321);
    R(0) = R(3) + 254;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        NV_R(30, gm_u32(R(29) + 100));
        NV_R(31, 0);
        if (CMPS(R(30), 0) != 0) {
            R(4) = 0x80300000u;
            R(3) = R(30);
            R(4) = R(4) - 28688;
            gm_set_u32(sp + 8, R(4));
            R(4) = sp + 8;
            R(12) = gm_u32(R(30) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x800EB38Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                NV_R(31, 1);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(3) = sp + 72;
        if (!(CR_BIT(ctx, 2))) {
            R(4) = R(30);
        } else {
            R(4) = 0;
        }
        R(5) = 0;
        BL(0x800EB3B8u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 72;
        R(4) = 0;
        BL(0x800EB3C4u, hle_fn_8025C470);
        gm_set_u32(sp + 16, R(3));
        R(3) = sp + 24;
        LFS(0, R(29) + 276);
        LFS(3, R(29) + 280);
        ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
        LFS(1, R(29) + 272);
        BL(0x800EB3E0u, hle_PSMTXScale);
        R(3) = sp + 16;
        R(5) = sp + 24;
        R(4) = 0;
        BL(0x800EB3F0u, hle_fn_8023CFA0);
    }
}

/* 0x800EB410: (by use) */
static void wa_800eb410(GM_CTX) {
    I2_FN(0x800EB410u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 321);
    if (CMPU(R(0), 0x2u) == 0) {
        { uint32_t ea_ = R(3) + 160; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EB440u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(5) = gm_u32(R(3) + 316);
        R(0) = 0x43300000u;
        R(6) = gm_u32(R(13) - 21632);
        R(4) = 0;
        gm_set_u32(sp + 8, R(0));
        R(3) = R(3) + 160;
        R(0) = divwu(R(6), R(5));
        { uint32_t ea_ = R(2) - 25216; ctx->f[1].u = ld64(base, ea_); }
        R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(5));
        R(0) = R(6) - R(0);
        gm_set_u32(sp + 12, R(0));
        { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[1].d);
        BL(0x800EB47Cu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    }
    R(3) = gm_u8(R(31) + 321);
    R(0) = R(3) + 254;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(12) = gm_u32(R(31) + 204);
        R(3) = R(31) + 204;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EB4A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x800EB4C0: (by use) */
static void wa_800eb4c0(GM_CTX) {
    LFS(0, R(2) - 25208);
    R(0) = 10;
    STFS(R(3) + 2240, 0);
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        STFS(R(3) + 0, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        STFS(R(3) + 12, 0);
        STFS(R(3) + 16, 0);
        gm_set_u32(R(3) + 20, R(4));
        gm_set_u8(R(3) + 24, R(4));
        STFS(R(3) + 28, 0);
        STFS(R(3) + 32, 0);
        STFS(R(3) + 36, 0);
        STFS(R(3) + 40, 0);
        STFS(R(3) + 44, 0);
        gm_set_u32(R(3) + 48, R(4));
        gm_set_u8(R(3) + 52, R(4));
        STFS(R(3) + 56, 0);
        STFS(R(3) + 60, 0);
        STFS(R(3) + 64, 0);
        STFS(R(3) + 68, 0);
        STFS(R(3) + 72, 0);
        gm_set_u32(R(3) + 76, R(4));
        gm_set_u8(R(3) + 80, R(4));
        STFS(R(3) + 84, 0);
        STFS(R(3) + 88, 0);
        STFS(R(3) + 92, 0);
        STFS(R(3) + 96, 0);
        STFS(R(3) + 100, 0);
        gm_set_u32(R(3) + 104, R(4));
        gm_set_u8(R(3) + 108, R(4));
        STFS(R(3) + 112, 0);
        STFS(R(3) + 116, 0);
        STFS(R(3) + 120, 0);
        STFS(R(3) + 124, 0);
        STFS(R(3) + 128, 0);
        gm_set_u32(R(3) + 132, R(4));
        gm_set_u8(R(3) + 136, R(4));
        STFS(R(3) + 140, 0);
        STFS(R(3) + 144, 0);
        STFS(R(3) + 148, 0);
        STFS(R(3) + 152, 0);
        STFS(R(3) + 156, 0);
        gm_set_u32(R(3) + 160, R(4));
        gm_set_u8(R(3) + 164, R(4));
        STFS(R(3) + 168, 0);
        STFS(R(3) + 172, 0);
        STFS(R(3) + 176, 0);
        STFS(R(3) + 180, 0);
        STFS(R(3) + 184, 0);
        gm_set_u32(R(3) + 188, R(4));
        gm_set_u8(R(3) + 192, R(4));
        STFS(R(3) + 196, 0);
        STFS(R(3) + 200, 0);
        STFS(R(3) + 204, 0);
        STFS(R(3) + 208, 0);
        STFS(R(3) + 212, 0);
        gm_set_u32(R(3) + 216, R(4));
        gm_set_u8(R(3) + 220, R(4));
        R(3) = R(3) + 224;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x800EB5C0: (by use) */
static void wa_800eb5c0(GM_CTX) {
    R(0) = 80;
    R(5) = R(3);
    R(7) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + 20);
        if (CMPS(R(0), 0) == 0) {
            R(5) = (uint32_t)((int32_t)R(7) * 28);
            LFS(0, R(4) + 0);
            R(0) = 1;
            STFS(R(3) + R(5), 0);
            R(6) = R(3) + R(5);
            R(3) = R(7);
            LFS(0, R(4) + 4);
            STFS(R(6) + 4, 0);
            LFS(0, R(4) + 8);
            STFS(R(6) + 8, 0);
            LFS(0, R(4) + 12);
            STFS(R(6) + 12, 0);
            LFS(0, R(4) + 16);
            STFS(R(6) + 16, 0);
            R(5) = gm_u8(R(4) + 25);
            gm_set_u8(R(6) + 25, R(5));
            R(4) = gm_u8(R(4) + 24);
            gm_set_u8(R(6) + 24, R(4));
            gm_set_u32(R(6) + 20, R(0));
            return;
        } else {
            R(5) = R(5) + 28;
            R(7) = R(7) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) {
                R(3) = (uint32_t)-1;
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800EB640: (by use) */
static void wa_800eb640(GM_CTX) {
    R(0) = (uint32_t)((int32_t)R(5) * 28);
    LFS(1, R(4) + 0);
    { uint32_t ea_ = R(3) + R(0); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); R(3) = ea_; }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2) && (LFS(0, R(3) + 12), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) && (LFS(2, R(3) + 4), LFS(1, R(4) + 4), cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) && (LFS(0, R(3) + 16), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
        R(0) = gm_u8(R(3) + 24);
        R(3) = (uint32_t)(int8_t)R(0);
    } else {
        R(3) = (uint32_t)-1;
    }
}

/* 0x800EB6B0: (by use) */
static void wa_800eb6b0(GM_CTX) {
    I2_FN(0x800EB6B0u);
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    BL(0x800EB6C8u, hle_fn_801611C0);
    R(3) = (uint32_t)(int16_t)R(3);
}

/* 0x800EB6E0: (by use) */
static void wa_800eb6e0(GM_CTX) {
    I2_FN(0x800EB6E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = (uint32_t)((int32_t)R(5) * 28);
    LFS(1, R(4) + 0);
    NV_R(27, R(3));
    NV_R(28, R(6));
    LFS(0, R(3) + R(5));
    NV_R(31, R(3) + R(5));
    NV_R(29, R(7));
    NV_R(30, R(8));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 8, 0);
    LFS(1, R(4) + 4);
    LFS(0, R(31) + 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 12, 0);
    R(0) = gm_u8(R(31) + 24);
    LFS(31, R(31) + 12);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    LFS(30, R(31) + 16);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(2) - 25204);
        ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d * ctx->f[0].d);
        ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d * ctx->f[0].d);
    } else {
        if (CMPU(R(0), 0x4u) == 0) {
            LFS(1, R(2) - 25200);
            LFS(0, R(2) - 25204);
            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d * ctx->f[1].d);
            ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d * ctx->f[0].d);
        } else {
            LFS(1, R(2) - 25204);
            LFS(0, R(2) - 25200);
            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d * ctx->f[1].d);
            ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d * ctx->f[0].d);
        }
    }
    LFS(3, sp + 8);
    LFS(2, sp + 12);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d / ctx->f[31].d);
    LFS(0, R(2) - 25196);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d / ctx->f[30].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[1].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d * ctx->f[4].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        LFS(4, R(2) - 25208);
        if ((cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[3].d), !CR_BIT(ctx, 2))) {
            ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[2].d / ctx->f[3].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[28].d);
            ctx->f[27].d = ctx->ps1[27] = frsp(ctx->f[31].d * ctx->f[30].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d * ctx->f[30].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[1].d);
            ctx->f[27].d = ctx->ps1[27] = frsp(ctx->f[27].d * ctx->f[27].d);
            ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[1].d + ctx->f[0].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[27].d / ctx->f[29].d);
            cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[4].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                BL(0x800EB80Cu, hle_FrSqrt__Q24nw4r4mathFf);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[27].d / ctx->f[29].d);
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d * ctx->f[1].d);
            }
            LFS(1, sp + 8);
            LFS(0, R(2) - 25208);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
            }
            LFS(0, R(31) + 0);
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[28].d * ctx->f[4].d);
            LFS(1, R(2) - 25196);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d + ctx->f[0].d);
            LFS(0, R(2) - 25208);
            STFS(R(28) + 0, 2);
            LFS(2, R(31) + 4);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
            STFS(R(28) + 4, 2);
            LFS(2, sp + 8);
            ctx->f[27].d = ctx->ps1[27] = frsp(ctx->f[2].d / ctx->f[31].d);
            ctx->f[27].d = ctx->ps1[27] = frsp(ctx->f[27].d * ctx->f[27].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[27].d);
            cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                BL(0x800EB870u, hle_FrSqrt__Q24nw4r4mathFf);
                LFS(0, R(2) - 25196);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[27].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
            }
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d * ctx->f[0].d);
            LFS(0, R(31) + 4);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            STFS(R(29) + 0, 0);
        } else {
            LFS(0, R(31) + 0);
            STFS(R(6) + 0, 0);
            LFS(0, sp + 12);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[4].d), CR_BIT(ctx, 1))) {
                ctx->f[1].u = ctx->f[30].u;
            } else {
                ctx->f[1].u = ctx->f[30].u ^ 0x8000000000000000ull;
            }
            R(3) = R(3) + R(5);
            LFS(0, R(3) + 4);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            STFS(R(6) + 4, 0);
            LFS(0, R(3) + 4);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d + ctx->f[0].d);
            STFS(R(7) + 0, 0);
        }
        R(3) = R(27);
        R(4) = sp + 8;
        BL(0x800EB8D8u, hle_fn_800EB6B0);
        gm_set_u16(R(30) + 0, R(3));
        R(0) = gm_u8(R(31) + 24);
        R(3) = (uint32_t)(int8_t)R(0);
    } else {
        R(3) = (uint32_t)-1;
    }
    R(11) = sp + 48;
}

/* 0x800EB930: the symbol queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi */
static void wa_queryPosition(GM_CTX) {
    I2_FN(0x800EB930u);
    gptr sp = gm_frame_sp;
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(29, R(8));
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(24) + R(31);
        R(0) = gm_u32(R(3) + 20);
        if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(R(3) + 25), CMPU(R(29), R(0)) == 0)) {
            R(0) = gm_u8(R(3) + 24);
            if (CMPU(R(0), 0x2u) > 0) {
                if (CMPU(R(0), 0x3u) >= 0) {
                    if (CMPU(R(0), 0x5u) <= 0) {
                        R(3) = R(24);
                        R(4) = R(25);
                        R(5) = R(30);
                        R(6) = sp + 16;
                        R(7) = sp + 12;
                        R(8) = sp + 8;
                        BL(0x800EBA1Cu, hle_fn_800EB6E0);
                        R(0) = (uint32_t)(int8_t)R(3);
                        if (CMPS(R(0), -1) != 0) {
                            if (CMPS(R(26), 0) != 0) {
                                LFS(0, sp + 16);
                                STFS(R(26) + 0, 0);
                                LFS(0, sp + 20);
                                STFS(R(26) + 4, 0);
                            }
                            if (CMPS(R(27), 0) != 0) {
                                LFS(1, R(25) + 4);
                                LFS(0, sp + 12);
                                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                                    STFS(R(27) + 0, 1);
                                } else {
                                    STFS(R(27) + 0, 0);
                                }
                            }
                            if (CMPS(R(28), 0) != 0) {
                                R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
                                gm_set_u16(R(28) + 0, R(0));
                            }
                            break;
                        }
                    }
                }
            } else {
                R(3) = R(24);
                R(4) = R(25);
                R(5) = R(30);
                BL(0x800EB9B0u, hle_fn_800EB640);
                R(0) = (uint32_t)(int8_t)R(3);
                if (CMPS(R(0), -1) != 0) {
                    if (CMPS(R(26), 0) != 0) {
                        LFS(0, R(24) + R(31));
                        R(4) = R(24) + R(31);
                        STFS(R(26) + 0, 0);
                        LFS(0, R(4) + 4);
                        STFS(R(26) + 4, 0);
                    }
                    if (CMPS(R(27), 0) != 0) {
                        R(4) = R(24) + R(31);
                        LFS(0, R(4) + 4);
                        STFS(R(27) + 0, 0);
                    }
                    if (CMPS(R(28), 0) != 0) {
                        R(0) = 0;
                        gm_set_u16(R(28) + 0, R(0));
                    }
                    break;
                }
            }
        }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 28));
        if (CMPS(R(30), 80) >= 0) {
            R(3) = (uint32_t)-1;
            break;
        } else {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x800EBAB0: (by use) */
static void wa_800ebab0(GM_CTX) {
    I2_FN(0x800EBAB0u);
    gptr sp = gm_frame_sp;
    R(0) = (uint32_t)((int32_t)R(6) * 28);
    NV_R(31, R(5));
    R(5) = R(3) + R(0);
    R(0) = gm_u8(R(5) + 25);
    if (CMPU(R(7), R(0)) == 0) {
        R(5) = R(6);
        R(6) = sp + 16;
        R(7) = sp + 12;
        R(8) = sp + 8;
        BL(0x800EBAECu, hle_fn_800EB6E0);
        R(0) = (uint32_t)(int8_t)R(3);
        if (CMPS(R(0), -1) != 0) {
            if (CMPS(R(31), 0) != 0) {
                LFS(0, sp + 16);
                STFS(R(31) + 0, 0);
                LFS(0, sp + 20);
                STFS(R(31) + 4, 0);
                return;
            } else {
                return;
            }
        }
    }
    R(3) = (uint32_t)-1;
}

/* 0x800EBB30: (by use) */
static void wa_800ebb30(GM_CTX) {
    R(4) = (uint32_t)((int32_t)R(4) * 28);
    LFS(0, R(2) - 25208);
    R(0) = 0;
    STFS(R(3) + R(4), 0);
    R(3) = R(3) + R(4);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 0);
    STFS(R(3) + 16, 0);
    gm_set_u8(R(3) + 25, R(0));
    gm_set_u8(R(3) + 24, R(0));
    gm_set_u32(R(3) + 20, R(0));
}

/* 0x800EBB70: (by use) */
static void wa_800ebb70(GM_CTX) {
    R(6) = (uint32_t)((int32_t)R(5) * 28);
    R(5) = R(3) + R(6);
    R(0) = gm_u32(R(5) + 20);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(4) + 0);
        STFS(R(3) + R(6), 0);
        LFS(0, R(4) + 4);
        STFS(R(5) + 4, 0);
        LFS(0, R(4) + 8);
        STFS(R(5) + 8, 0);
    }
}

/* 0x800EBBA0: (by use) */
static void wa_800ebba0(GM_CTX) {
    R(6) = (uint32_t)((int32_t)R(5) * 28);
    R(5) = R(3) + R(6);
    R(0) = gm_u32(R(5) + 20);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(4) + 0);
        STFS(R(3) + R(6), 0);
        LFS(0, R(4) + 4);
        STFS(R(5) + 4, 0);
        LFS(0, R(4) + 8);
        STFS(R(5) + 8, 0);
        STFS(R(5) + 12, 1);
        STFS(R(5) + 16, 2);
    }
}

/* 0x800EBBE0: (by use) */
static void wa_800ebbe0(GM_CTX) {
    I2_FN(0x800EBBE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    R(9) = gm_u32(R(13) - 21688);
    R(8) = (R(3) + 0x10000u);
    ctx->f[0].u = fctiw_bits(ctx->f[1].d, 1);
    LFS(2, R(2) - 25192);
    gm_set_u8(R(8) - 11512, R(6));
    NV_R(28, 0x80320000u);
    NV_R(25, R(6));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    { uint32_t ea_ = sp + 136; st64(base, ea_, ctx->f[0].u); }
    R(0) = 0;
    LFS(0, R(4) + 0);
    NV_R(24, R(3));
    STFS(R(8) + -11668, 0);
    NV_R(28, (R(28) - 19056));
    R(6) = gm_u32(sp + 140);
    LFS(0, R(4) + 4);
    R(7) = R(6) & 0xFFu;
    STFS(R(8) + -11664, 0);
    R(6) = rotl32(R(6), 29) & 0xE0000000u;
    LFS(0, R(4) + 8);
    R(7) = rotl32(R(7), 1) & 0x1u;
    R(6) = R(6) - R(7);
    STFS(R(8) + -11660, 0);
    R(6) = rotl32(R(6), 3) & 0xFFFFFFFFu;
    R(4) = R(6) + R(7);
    STFS(R(8) + -11644, 1);
    gm_set_u8(R(8) - 11511, R(4));
    gm_set_u32(R(8) - 11544, R(5));
    gm_set_u8(R(8) - 11510, R(0));
    R(4) = gm_u8(R(9) + 4620);
    if ((CMPU(R(4), 0x7u) == 0 && (R(0) = gm_u8(R(9) + 4621), CMPU(R(0), 0x2u) == 0)) || ((CMPU(R(4), 0x7u) == 0 && (R(0) = gm_u8(R(9) + 4621), CMPU(R(0), 0x17u) == 0) && (R(0) = gm_u8(R(9) + 4622), CMPU(R(0), 0x3u) == 0)) || (CMPU(R(4), 0x1u) == 0 && (R(0) = gm_u8(R(9) + 4621), CMPU(R(0), 0x17u) == 0) && (R(0) = gm_u8(R(9) + 4622), CMPS(R(0), 0) == 0)))) {
        NV_R(25, 3);
    }
    if (CMPU(R(4), 0x7u) == 0 && (R(0) = gm_u8(R(9) + 4621), CMPU(R(0), 0x2u) == 0)) {
        R(4) = (R(3) + 0x10000u);
        R(0) = 1;
        gm_set_u8(R(4) - 11510, R(0));
    }
    R(0) = gm_u8(R(9) + 4620);
    if (CMPU(R(0), 0x7u) == 0 && (R(0) = gm_u8(R(9) + 4621), CMPU(R(0), 0x17u) == 0) && (R(0) = gm_u8(R(9) + 4622), CMPU(R(0), 0x3u) == 0)) {
        R(3) = (R(3) + 0x10000u);
        R(0) = 2;
        gm_set_u8(R(3) - 11510, R(0));
    }
    R(4) = 0x80370000u;
    R(3) = R(24);
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    BL(0x800EBD58u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(6) = gm_u32(R(13) - 22088);
    NV_R(26, rotl32(R(25), 2) & 0x3FCu);
    R(3) = R(28) + 80;
    R(5) = R(28) + 224;
    R(4) = gm_u32(R(3) + R(26));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(26));
    BL(0x800EBD78u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = (R(24) + 0x10000u);
    gm_set_u32(R(24) + 56, R(3));
    R(3) = gm_u8(R(4) - 11512);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(4) = R(28) + 600;
        R(3) = R(28) + 648;
        R(6) = gm_u32(R(13) - 22088);
        R(5) = gm_u32(R(3) + R(26));
        R(4) = gm_u32(R(4) + R(26));
        R(3) = R(6) + 4;
        BL(0x800EBDB0u, hle__Z19RetrieveFileFromArcPvPcS0_);
        gm_set_u32(R(24) + 60, R(3));
    }
    LFS(2, R(2) - 25188);
    R(4) = R(28) + 448;
    LFS(1, R(2) - 25184);
    R(3) = R(24) + 56;
    LFS(0, R(2) - 25180);
    STFS(sp + 88, 2);
    R(4) = gm_u32(R(4) + R(26));
    STFS(sp + 92, 2);
    STFS(sp + 96, 2);
    STFS(sp + 100, 1);
    STFS(sp + 104, 2);
    STFS(sp + 108, 2);
    STFS(sp + 112, 1);
    STFS(sp + 116, 0);
    STFS(sp + 120, 2);
    STFS(sp + 124, 2);
    STFS(sp + 128, 0);
    STFS(sp + 132, 2);
    BL(0x800EBE00u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = R(28) + 336;
    gm_set_u32(sp + 40, R(3));
    R(4) = gm_u32(R(4) + R(26));
    R(3) = R(24) + 56;
    BL(0x800EBE14u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    R(4) = (R(24) + 0x10000u);
    R(9) = R(24);
    R(3) = R(24) + 64;
    R(4) = gm_u8(R(4) - 11512);
    R(5) = sp + 44;
    R(6) = sp + 40;
    R(7) = (uint32_t)-1;
    R(8) = 133;
    BL(0x800EBE3Cu, hle_fn_8000B370);
    R(4) = R(28) + 564;
    R(3) = R(24) + 56;
    R(4) = gm_u32(R(4) + R(26));
    BL(0x800EBE4Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 52, R(3));
    R(3) = sp + 52;
    R(4) = 0;
    BL(0x800EBE5Cu, hle_fn_8023B800);
    R(0) = gm_u32(R(3) + 60);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(0) = R(3) + 32;
    gm_set_u32(sp + 48, R(0));
    R(3) = sp + 48;
    R(5) = sp + 60;
    R(4) = 1;
    BL(0x800EBE8Cu, hle_fn_8023D300);
    NV_R(25, 255);
    gm_set_u8(sp + 63, R(25));
    R(8) = (R(24) + 0x10000u);
    R(3) = sp + 48;
    R(0) = gm_u32(sp + 60);
    R(5) = sp + 60;
    gm_set_u32(sp + 36, R(0));
    R(4) = 2;
    R(9) = gm_u8(sp + 36);
    R(7) = gm_u8(sp + 37);
    R(6) = gm_u8(sp + 38);
    R(0) = gm_u8(sp + 39);
    gm_set_u8(R(8) - 12600, R(9));
    gm_set_u8(R(8) - 12599, R(7));
    gm_set_u8(R(8) - 12598, R(6));
    gm_set_u8(R(8) - 12597, R(0));
    BL(0x800EBED0u, hle_fn_8023D300);
    gm_set_u8(sp + 63, R(25));
    R(10) = (R(24) + 0x10000u);
    R(0) = gm_u32(sp + 60);
    gm_set_u32(sp + 32, R(0));
    R(0) = gm_u8(R(10) - 11512);
    R(5) = gm_u8(sp + 32);
    R(4) = gm_u8(sp + 33);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = gm_u8(sp + 34);
    R(0) = gm_u8(sp + 35);
    gm_set_u8(R(10) - 12596, R(5));
    gm_set_u8(R(10) - 12595, R(4));
    gm_set_u8(R(10) - 12594, R(3));
    gm_set_u8(R(10) - 12593, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x802F0000u;
        R(3) = R(3) + 12376;
        R(0) = gm_u32(R(3) + 700);
        gm_set_u32(sp + 28, R(0));
        R(0) = gm_u32(R(3) + 704);
        gm_set_u32(sp + 24, R(0));
        R(9) = gm_u8(sp + 28);
        R(8) = gm_u8(sp + 29);
        R(7) = gm_u8(sp + 30);
        R(6) = gm_u8(sp + 31);
        R(5) = gm_u8(sp + 24);
        R(4) = gm_u8(sp + 25);
        R(3) = gm_u8(sp + 26);
        R(0) = gm_u8(sp + 27);
        gm_set_u8(R(10) - 12600, R(9));
        gm_set_u8(R(10) - 12599, R(8));
        gm_set_u8(R(10) - 12598, R(7));
        gm_set_u8(R(10) - 12597, R(6));
        gm_set_u8(R(10) - 12596, R(5));
        gm_set_u8(R(10) - 12595, R(4));
        gm_set_u8(R(10) - 12594, R(3));
        gm_set_u8(R(10) - 12593, R(0));
    }
    R(3) = (R(24) + 0x10000u);
    LFS(1, R(2) - 25188);
    LFS(0, R(3) - 11644);
    STFS(sp + 64, 1);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    STFS(sp + 68, 1);
    { uint32_t ea_ = sp + 136; st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(sp + 140);
    STFS(sp + 72, 1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1100);
    gm_set_u32(R(3) - 11524, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 1100;
        gm_set_u32(R(3) - 11524, R(0));
    }
    NV_R(25, (R(24) + 0x10000u));
    LFS(30, R(2) - 25184);
    R(0) = gm_u32(R(25) - 11524);
    NV_R(23, 0);
    gm_set_u32(R(25) - 12592, R(0));
    for (;;) {
        R(0) = gm_u32(R(25) - 11524);
        if (CMPS(R(23), R(0)) < 0) {
            GM_LOOP();
            R(5) = R(23);
            R(3) = R(24) + 64;
            R(4) = sp + 88;
            BL(0x800EBFC4u, hle_fn_8000D0D0);
            LFS(0, sp + 88);
            NV_R(23, (R(23) + 1));
            LFS(2, sp + 100);
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[30].d);
            LFS(1, sp + 112);
            LFS(0, sp + 124);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[30].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[30].d);
            STFS(sp + 88, 3);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
            STFS(sp + 100, 2);
            STFS(sp + 112, 1);
            STFS(sp + 124, 0);
            continue;
        }
        break;
    }
    LFS(1, R(2) - 25188);
    R(6) = R(24);
    LFS(0, R(2) - 25176);
    R(8) = 0;
    R(4) = 0;
    R(0) = 25;
    for (;;) {
        R(3) = (R(6) + 0x10000u);
        R(7) = R(6);
        gm_set_u32(R(3) - 9104, R(4));
        R(9) = 0;
        gm_set_u32(R(3) - 9100, R(4));
        gm_set_u8(R(3) - 8896, R(4));
        STFS(R(3) + -9908, 0);
        ctx->ctr = R(0);
        for (;;) {
            R(5) = (R(7) + 0x10000u);
            R(3) = (R(9) + 0x10000u);
            STFS(R(5) + -11508, 1);
            R(3) = R(3) - 9096;
            R(7) = R(7) + 32;
            R(9) = R(9) + 8;
            STFS(R(5) + -10708, 0);
            gm_set_u32(R(5) - 9904, R(4));
            { uint32_t ea_ = R(3) + R(6); gm_set_u8(ea_, R(4)); R(3) = ea_; }
            STFS(R(5) + -11504, 1);
            STFS(R(5) + -10704, 0);
            gm_set_u32(R(5) - 9900, R(4));
            gm_set_u8(R(3) + 1, R(4));
            STFS(R(5) + -11500, 1);
            STFS(R(5) + -10700, 0);
            gm_set_u32(R(5) - 9896, R(4));
            gm_set_u8(R(3) + 2, R(4));
            STFS(R(5) + -11496, 1);
            STFS(R(5) + -10696, 0);
            gm_set_u32(R(5) - 9892, R(4));
            gm_set_u8(R(3) + 3, R(4));
            STFS(R(5) + -11492, 1);
            STFS(R(5) + -10692, 0);
            gm_set_u32(R(5) - 9888, R(4));
            gm_set_u8(R(3) + 4, R(4));
            STFS(R(5) + -11488, 1);
            STFS(R(5) + -10688, 0);
            gm_set_u32(R(5) - 9884, R(4));
            gm_set_u8(R(3) + 5, R(4));
            STFS(R(5) + -11484, 1);
            STFS(R(5) + -10684, 0);
            gm_set_u32(R(5) - 9880, R(4));
            gm_set_u8(R(3) + 6, R(4));
            STFS(R(5) + -11480, 1);
            STFS(R(5) + -10680, 0);
            gm_set_u32(R(5) - 9876, R(4));
            gm_set_u8(R(3) + 7, R(4));
            ctx->ctr--;
            if (ctx->ctr != 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(8) = R(8) + 1;
        R(6) = R(6) + 2616;
        if (CMPS(R(8), 20) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = (R(24) + 0x10000u);
    R(0) = gm_u32(R(3) - 11544);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(13) - 22704);
        R(3) = (R(3) + 0x90000u);
        LFS(0, R(3) - 412);
        STFS(sp + 76, 0);
    } else {
        LFS(0, R(3) - 11668);
        STFS(sp + 76, 0);
    }
    R(3) = (R(24) + 0x10000u);
    LFS(1, sp + 76);
    LFS(2, R(3) - 11664);
    LFS(3, R(3) - 11660);
    R(3) = R(3) - 11640;
    STFS(sp + 80, 2);
    STFS(sp + 84, 3);
    BL(0x800EC130u, hle_PSMTXTrans);
    R(4) = (R(24) + 0x10000u);
    R(3) = R(24) + 64;
    R(4) = R(4) - 11640;
    BL(0x800EC140u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = (R(24) + 0x10000u);
    R(3) = gm_u8(R(3) - 11512);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(4) = gm_u32(R(28) + 872);
        R(3) = R(24) + 60;
        BL(0x800EC164u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 20, R(3));
        R(3) = (R(24) + 0x10000u);
        R(7) = R(24);
        R(4) = sp + 20;
        R(5) = (uint32_t)-1;
        R(6) = 133;
        R(3) = R(3) - 12580;
        BL(0x800EC184u, hle_fn_8000AEC0);
        R(4) = R(28) + 600;
        R(3) = R(24) + 60;
        R(4) = gm_u32(R(4) + R(26));
        BL(0x800EC194u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 52, R(3));
        R(3) = sp + 52;
        R(4) = 0;
        BL(0x800EC1A4u, hle_fn_8023B800);
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + R(0);
        } else {
            R(3) = 0;
        }
        R(0) = R(3) + 32;
        gm_set_u32(sp + 48, R(0));
        R(3) = sp + 48;
        R(5) = sp + 60;
        R(4) = 1;
        BL(0x800EC1D4u, hle_fn_8023D300);
        NV_R(25, 255);
        gm_set_u8(sp + 63, R(25));
        R(3) = sp + 48;
        R(5) = sp + 56;
        R(4) = 2;
        BL(0x800EC1ECu, hle_fn_8023D300);
        LFS(2, R(2) - 25188);
        R(3) = (R(24) + 0x10000u);
        LFS(1, sp + 76);
        R(3) = R(3) - 11592;
        ctx->f[3].u = ctx->f[2].u;
        gm_set_u8(sp + 59, R(25));
        BL(0x800EC208u, hle_PSMTXTrans);
        R(3) = (R(24) + 0x10000u);
        R(4) = R(3);
        R(4) = R(4) - 11592;
        R(3) = R(3) - 12580;
        BL(0x800EC21Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = 0x2AAB0000u;
        LFS(27, sp + 72);
        LFS(28, sp + 68);
        NV_R(27, R(24));
        LFS(29, sp + 64);
        NV_R(26, R(24));
        LFS(30, R(2) - 25172);
        NV_R(30, (R(3) - 21845));
        { uint32_t ea_ = R(2) - 25160; ctx->f[31].u = ld64(base, ea_); }
        NV_R(25, 0);
        NV_R(29, 0);
        NV_R(31, 0x43300000u);
        for (;;) {
            R(4) = (R(27) + 0x10000u);
            NV_R(23, R(24) + R(25));
            STFS(R(4) + -12188, 29);
            R(3) = (R(23) + 0x10000u);
            LFS(1, R(2) - 25168);
            STFS(R(4) + -12184, 28);
            STFS(R(4) + -12180, 27);
            gm_set_u8(R(3) - 11868, R(29));
            BL(0x800EC270u, hle_fn_800B2F10);
            R(0) = (uint32_t)(((int64_t)(int32_t)R(30) * (int32_t)R(25)) >> 32);
            R(3) = (R(26) + 0x10000u);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d + ctx->f[1].d);
            gm_set_u32(sp + 136, R(31));
            R(4) = (R(23) + 0x10000u);
            STFS(R(3) + -11948, 0);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
            NV_R(27, (R(27) + 12));
            R(5) = rotl32(R(0), 1) & 0x1u;
            NV_R(26, (R(26) + 4));
            R(0) = R(0) + R(5);
            R(0) = (uint32_t)((int32_t)R(0) * 12);
            R(0) = R(25) - R(0);
            NV_R(25, (R(25) + 1));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 140, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(25), 20);
            { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            { uint32_t ea_ = sp + 144; st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(sp + 148);
            gm_set_u8(R(4) - 11848, R(0));
            R(0) = gm_u32(sp + 60);
            gm_set_u32(sp + 16, R(0));
            R(0) = gm_u8(sp + 16);
            gm_set_u8(R(3) - 11828, R(0));
            R(0) = gm_u8(sp + 17);
            gm_set_u8(R(3) - 11827, R(0));
            R(0) = gm_u8(sp + 18);
            gm_set_u8(R(3) - 11826, R(0));
            R(0) = gm_u8(sp + 19);
            gm_set_u8(R(3) - 11825, R(0));
            R(0) = gm_u32(sp + 56);
            gm_set_u32(sp + 12, R(0));
            R(0) = gm_u8(sp + 12);
            gm_set_u8(R(3) - 11748, R(0));
            R(0) = gm_u8(sp + 13);
            gm_set_u8(R(3) - 11747, R(0));
            R(0) = gm_u8(sp + 14);
            gm_set_u8(R(3) - 11746, R(0));
            R(0) = gm_u8(sp + 15);
            gm_set_u8(R(3) - 11745, R(0));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(25, (R(28) + 872));
        NV_R(23, 0);
        for (;;) {
            R(4) = gm_u32(R(25) + 0);
            R(3) = R(24) + 60;
            BL(0x800EC334u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = (R(24) + 0x10000u);
            R(4) = R(23);
            R(5) = sp + 8;
            R(3) = R(3) - 12580;
            BL(0x800EC34Cu, hle_fn_8000B320);
            NV_R(23, (R(23) + 1));
            NV_R(25, (R(25) + 4));
            if (CMPS(R(23), 12) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
    }
    R(3) = R(24);
    BL(0x800EC364u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
    R(11) = sp + 192;
}

/* 0x800EC3B0: (by use) */
static void wa_800ec3b0(GM_CTX) {
    I2_FN(0x800EC3B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 240;
    R(4) = (R(3) + 0x10000u);
    R(0) = 0x43300000u;
    LFS(1, R(4) - 11644);
    NV_R(24, R(3));
    LFS(0, R(2) - 25152);
    NV_R(26, 20);
    gm_set_u32(sp + 88, R(0));
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    NV_R(27, gm_u32(R(13) - 22656));
    gm_set_u32(sp + 96, R(0));
    LFS(21, R(2) - 25184);
    if (CR_BIT(ctx, 0)) {
        ctx->f[0].u = fctiw_bits(ctx->f[1].d, 1);
        { uint32_t ea_ = sp + 104; st64(base, ea_, ctx->f[0].u); }
        NV_R(26, gm_u32(sp + 108));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    NV_R(25, 0);
    if (CR_BIT(ctx, 1)) {
        NV_R(30, (R(3) + 0x10000u));
        R(4) = 0xCCCD0000u;
        gm_set_u32(sp + 152, R(30));
        NV_R(31, R(24));
        LFS(24, R(2) - 25132);
        NV_R(28, R(24));
        LFS(26, R(2) - 25128);
        NV_R(29, (R(3) + 136));
        LFS(25, R(2) - 25184);
        NV_R(14, (R(4) - 13107));
        LFS(28, R(2) - 25124);
        NV_R(23, 255);
        LFS(29, R(2) - 25188);
        NV_R(30, (R(30) - 12188));
        { uint32_t ea_ = R(2) - 25160; ctx->f[27].u = ld64(base, ea_); }
        { uint32_t ea_ = R(2) - 25144; ctx->f[22].u = ld64(base, ea_); }
        LFS(23, R(2) - 25136);
        LFS(30, R(2) - 25120);
        LFS(31, R(2) - 25116);
        for (;;) {
            if (CMPS(R(25), R(26)) < 0) {
                GM_LOOP();
                R(0) = gm_u32(R(13) - 21632);
                NV_R(16, R(24) + R(25));
                NV_R(15, (R(16) + 0x10000u));
                R(4) = R(25) + R(0);
                R(0) = gm_u8(R(15) - 11868);
                R(3) = (uint32_t)(((uint64_t)R(14) * R(4)) >> 32);
                R(0) = (uint32_t)(int8_t)R(0);
                CR0(ctx, R(0));
                R(3) = rotl32(R(3), 30) & 0x3FFFFFFFu;
                R(3) = (uint32_t)((int32_t)R(3) * 5);
                NV_R(17, R(4) - R(3));
                if (!(CR_BIT(ctx, 2))) {
                    if (CMPS(R(0), 1) == 0) {
                        LFS(2, R(30) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                        LFS(1, R(30) + 4);
                        LFS(0, R(30) + 8);
                        STFS(sp + 24, 2);
                        STFS(sp + 28, 1);
                        STFS(sp + 32, 0);
                        if (!(CR_BIT(ctx, 2))) {
                            LFS(0, R(29) + 4);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[24].d);
                            STFS(sp + 28, 0);
                        }
                        LFS(0, R(27) + 56);
                        LFS(3, sp + 24);
                        if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                            R(3) = (R(24) + 0x10000u);
                            LFS(4, R(27) + 64);
                            LFS(1, R(3) - 11644);
                            LFS(0, R(3) - 11668);
                            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[4].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[25].d * ctx->f[1].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                            if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d * ctx->f[21].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d - ctx->f[0].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
                                STFS(sp + 24, 0);
                            }
                        } else {
                            LFS(2, R(27) + 64);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
                            if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 1)) && (R(3) = R(24) + 0x10000u, ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[2].d), LFS(0, R(3) - 11668), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1)))) {
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d * ctx->f[21].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
                                STFS(sp + 24, 0);
                            }
                        }
                        R(3) = (R(31) + 0x10000u);
                        LFS(0, sp + 24);
                        STFS(R(3) + -12188, 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                        LFS(0, sp + 28);
                        STFS(R(3) + -12184, 0);
                        LFS(0, sp + 32);
                        STFS(R(3) + -12180, 0);
                        if (CR_BIT(ctx, 2)) {
                            NV_R(15, (R(16) + 0x10000u));
                            R(3) = gm_u8(R(15) - 11848);
                            R(0) = R(3) + 1;
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(sp + 92, R(0));
                            { uint32_t ea_ = sp + 88; ctx->f[0].u = ld64(base, ea_); }
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[27].d);
                            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                            { uint32_t ea_ = sp + 104; st64(base, ea_, ctx->f[0].u); }
                            R(0) = gm_u32(sp + 108);
                            gm_set_u8(R(15) - 11848, R(0));
                            R(0) = R(0) & 0xFFu;
                            if (CMPU(R(0), 0xBu) > 0) {
                                LFS(1, R(2) - 25176);
                                BL(0x800EC644u, hle_fn_800B2F10);
                                R(4) = (R(24) + 0x10000u);
                                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[26].d * ctx->f[21].d);
                                LFS(3, R(4) - 11644);
                                R(3) = (R(31) + 0x10000u);
                                LFS(0, R(4) - 11668);
                                R(0) = 0;
                                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[25].d * ctx->f[3].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[21].d);
                                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                                STFS(R(3) + -12188, 0);
                                STFS(R(3) + -12184, 28);
                                STFS(R(3) + -12180, 29);
                                gm_set_u8(R(15) - 11848, R(0));
                            }
                        }
                    }
                } else {
                    LFS(1, R(2) - 25176);
                    BL(0x800EC4F4u, hle_fn_800B2F10);
                    R(4) = (R(24) + 0x10000u);
                    ctx->f[2].d = ctx->f[22].d * ctx->f[21].d;
                    LFS(3, R(4) - 11644);
                    R(3) = (R(31) + 0x10000u);
                    LFS(0, R(4) - 11668);
                    R(0) = 1;
                    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[25].d * ctx->f[3].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[21].d);
                    ctx->f[2].d = ctx->f[3].d - ctx->f[2].d;
                    ctx->f[1].d = ctx->f[2].d * ctx->f[1].d;
                    ctx->f[0].d = ctx->f[0].d + ctx->f[1].d;
                    ctx->f[0].d = frsp(ctx->f[0].d);
                    STFS(R(3) + -12188, 0);
                    STFS(R(3) + -12184, 23);
                    STFS(R(3) + -12180, 29);
                    gm_set_u8(R(15) - 11868, R(0));
                }
                R(3) = gm_u32(sp + 152);
                R(4) = (R(16) + 0x10000u);
                NV_R(15, 0);
                R(6) = 255;
                R(0) = gm_u8(R(3) - 11512);
                R(7) = 0;
                R(3) = gm_u8(R(4) - 11848);
                R(8) = 255;
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                R(0) = 255;
                R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = 255;
                R(5) = R(17) + R(4);
                R(9) = 135;
                R(5) = R(5) ^ 0x80000000u;
                gm_set_u32(sp + 100, R(5));
                R(4) = 255;
                R(10) = 0;
                { uint32_t ea_ = sp + 96; ctx->f[0].u = ld64(base, ea_); }
                R(5) = 255;
                R(11) = 255;
                R(12) = 255;
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[27].d);
                NV_R(22, 255);
                NV_R(21, 255);
                NV_R(20, 0);
                NV_R(19, 0);
                NV_R(18, 200);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[30].d);
                NV_R(17, 0);
                NV_R(16, 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 255;
                    R(3) = 255;
                    R(4) = 255;
                    R(5) = 255;
                    R(6) = 0;
                    R(7) = 255;
                    R(8) = 100;
                    R(9) = 0;
                    R(10) = 100;
                    R(11) = 255;
                    R(12) = 0;
                    NV_R(22, 255);
                    NV_R(21, 100);
                    NV_R(20, 0);
                    NV_R(19, 100);
                    NV_R(18, 50);
                    NV_R(17, 0);
                    NV_R(16, 50);
                }
                if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d * ctx->f[0].d);
                } else {
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                    NV_R(15, 1);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d * ctx->f[0].d);
                }
                if (CMPS(R(15), 0) == 0) {
                    R(8) = R(5) - R(0);
                    R(5) = R(6) - R(3);
                    R(6) = R(8) ^ 0x80000000u;
                    gm_set_u32(sp + 92, R(6));
                    R(5) = R(5) ^ 0x80000000u;
                    gm_set_u32(sp + 100, R(5));
                    R(6) = R(7) - R(4);
                    { uint32_t ea_ = sp + 88; ctx->f[2].u = ld64(base, ea_); }
                    R(5) = R(21) - R(11);
                    { uint32_t ea_ = sp + 96; ctx->f[1].u = ld64(base, ea_); }
                    R(7) = R(5) ^ 0x80000000u;
                    R(6) = R(6) ^ 0x80000000u;
                    gm_set_u32(sp + 92, R(6));
                    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[2].d - ctx->f[27].d);
                    R(6) = R(20) - R(12);
                    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d - ctx->f[27].d);
                    gm_set_u32(sp + 100, R(7));
                    { uint32_t ea_ = sp + 88; ctx->f[2].u = ld64(base, ea_); }
                    R(5) = R(19) - R(22);
                    { uint32_t ea_ = sp + 96; ctx->f[1].u = ld64(base, ea_); }
                    R(6) = R(6) ^ 0x80000000u;
                    R(5) = R(5) ^ 0x80000000u;
                    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d - ctx->f[27].d);
                    gm_set_u32(sp + 92, R(6));
                    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[27].d);
                    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[0].d * ctx->f[6].d);
                    gm_set_u32(sp + 100, R(5));
                    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[0].d * ctx->f[5].d);
                    { uint32_t ea_ = sp + 88; ctx->f[2].u = ld64(base, ea_); }
                    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d * ctx->f[4].d);
                    { uint32_t ea_ = sp + 96; ctx->f[1].u = ld64(base, ea_); }
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[27].d);
                    gm_set_u8(sp + 23, R(23));
                    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[3].d);
                    ctx->f[5].u = fctiw_bits(ctx->f[5].d, 1);
                    gm_set_u8(sp + 19, R(23));
                    ctx->f[4].u = fctiw_bits(ctx->f[4].d, 1);
                    ctx->f[3].u = fctiw_bits(ctx->f[3].d, 1);
                    { uint32_t ea_ = sp + 112; st64(base, ea_, ctx->f[5].u); }
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[27].d);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[2].d);
                    R(5) = gm_u32(sp + 116);
                    { uint32_t ea_ = sp + 120; st64(base, ea_, ctx->f[4].u); }
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                    R(7) = R(3) + R(5);
                    ctx->f[1].u = fctiw_bits(ctx->f[6].d, 1);
                    { uint32_t ea_ = sp + 128; st64(base, ea_, ctx->f[3].u); }
                    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                    { uint32_t ea_ = sp + 104; st64(base, ea_, ctx->f[1].u); }
                    ctx->f[1].u = fctiw_bits(ctx->f[2].d, 1);
                    R(5) = gm_u32(sp + 132);
                    R(6) = gm_u32(sp + 108);
                    { uint32_t ea_ = sp + 136; st64(base, ea_, ctx->f[1].u); }
                    R(8) = R(0) + R(6);
                    R(0) = gm_u32(sp + 124);
                    R(3) = gm_u32(sp + 140);
                    R(6) = R(4) + R(0);
                    { uint32_t ea_ = sp + 144; st64(base, ea_, ctx->f[0].u); }
                    R(4) = R(11) + R(5);
                    R(3) = R(12) + R(3);
                    R(0) = gm_u32(sp + 148);
                    gm_set_u8(sp + 20, R(8));
                    R(0) = R(22) + R(0);
                    gm_set_u8(sp + 21, R(7));
                    gm_set_u8(sp + 22, R(6));
                    gm_set_u8(sp + 16, R(4));
                    gm_set_u8(sp + 17, R(3));
                    gm_set_u8(sp + 18, R(0));
                } else {
                    R(3) = R(8) - R(5);
                    R(0) = R(9) - R(6);
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(sp + 92, R(3));
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 100, R(0));
                    R(3) = R(10) - R(7);
                    { uint32_t ea_ = sp + 88; ctx->f[2].u = ld64(base, ea_); }
                    R(0) = R(18) - R(21);
                    { uint32_t ea_ = sp + 96; ctx->f[1].u = ld64(base, ea_); }
                    R(4) = R(0) ^ 0x80000000u;
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(sp + 92, R(3));
                    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[2].d - ctx->f[27].d);
                    R(3) = R(17) - R(20);
                    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d - ctx->f[27].d);
                    gm_set_u32(sp + 100, R(4));
                    { uint32_t ea_ = sp + 88; ctx->f[2].u = ld64(base, ea_); }
                    R(0) = R(16) - R(19);
                    { uint32_t ea_ = sp + 96; ctx->f[1].u = ld64(base, ea_); }
                    R(3) = R(3) ^ 0x80000000u;
                    R(0) = R(0) ^ 0x80000000u;
                    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d - ctx->f[27].d);
                    gm_set_u32(sp + 92, R(3));
                    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[27].d);
                    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[0].d * ctx->f[6].d);
                    gm_set_u32(sp + 100, R(0));
                    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[0].d * ctx->f[5].d);
                    { uint32_t ea_ = sp + 88; ctx->f[2].u = ld64(base, ea_); }
                    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d * ctx->f[4].d);
                    { uint32_t ea_ = sp + 96; ctx->f[1].u = ld64(base, ea_); }
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[27].d);
                    gm_set_u8(sp + 23, R(23));
                    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[3].d);
                    ctx->f[5].u = fctiw_bits(ctx->f[5].d, 1);
                    gm_set_u8(sp + 19, R(23));
                    ctx->f[4].u = fctiw_bits(ctx->f[4].d, 1);
                    ctx->f[3].u = fctiw_bits(ctx->f[3].d, 1);
                    { uint32_t ea_ = sp + 136; st64(base, ea_, ctx->f[5].u); }
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[27].d);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[2].d);
                    { uint32_t ea_ = sp + 120; st64(base, ea_, ctx->f[3].u); }
                    R(3) = gm_u32(sp + 140);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                    R(4) = gm_u32(sp + 124);
                    ctx->f[1].u = fctiw_bits(ctx->f[6].d, 1);
                    R(6) = R(6) + R(3);
                    R(4) = R(21) + R(4);
                    { uint32_t ea_ = sp + 144; st64(base, ea_, ctx->f[1].u); }
                    ctx->f[1].u = fctiw_bits(ctx->f[2].d, 1);
                    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                    R(0) = gm_u32(sp + 148);
                    { uint32_t ea_ = sp + 112; st64(base, ea_, ctx->f[1].u); }
                    R(8) = R(5) + R(0);
                    { uint32_t ea_ = sp + 128; st64(base, ea_, ctx->f[4].u); }
                    R(3) = gm_u32(sp + 116);
                    R(0) = gm_u32(sp + 132);
                    R(3) = R(20) + R(3);
                    { uint32_t ea_ = sp + 104; st64(base, ea_, ctx->f[0].u); }
                    R(5) = R(7) + R(0);
                    R(0) = gm_u32(sp + 108);
                    gm_set_u8(sp + 20, R(8));
                    R(0) = R(19) + R(0);
                    gm_set_u8(sp + 21, R(6));
                    gm_set_u8(sp + 22, R(5));
                    gm_set_u8(sp + 16, R(4));
                    gm_set_u8(sp + 17, R(3));
                    gm_set_u8(sp + 18, R(0));
                }
                R(0) = gm_u32(sp + 20);
                R(4) = (R(28) + 0x10000u);
                gm_set_u32(sp + 12, R(0));
                NV_R(31, (R(31) + 12));
                R(0) = gm_u32(sp + 16);
                NV_R(30, (R(30) + 12));
                R(3) = gm_u8(sp + 12);
                NV_R(29, (R(29) + 12));
                gm_set_u8(R(4) - 11828, R(3));
                NV_R(28, (R(28) + 4));
                R(3) = gm_u8(sp + 13);
                NV_R(25, (R(25) + 1));
                gm_set_u8(R(4) - 11827, R(3));
                R(3) = gm_u8(sp + 14);
                gm_set_u8(R(4) - 11826, R(3));
                R(3) = gm_u8(sp + 15);
                gm_set_u32(sp + 8, R(0));
                gm_set_u8(R(4) - 11825, R(3));
                R(0) = gm_u8(sp + 8);
                gm_set_u8(R(4) - 11748, R(0));
                R(0) = gm_u8(sp + 9);
                gm_set_u8(R(4) - 11747, R(0));
                R(0) = gm_u8(sp + 10);
                gm_set_u8(R(4) - 11746, R(0));
                R(0) = gm_u8(sp + 11);
                gm_set_u8(R(4) - 11745, R(0));
                continue;
            }
            break;
        }
    }
    R(3) = (R(24) + 0x10000u);
    LFS(1, R(2) - 25188);
    LFS(3, R(2) - 25184);
    LFS(0, R(3) - 11660);
    LFS(2, R(3) - 11664);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[0].d);
    STFS(R(3) + -11652, 2);
    STFS(R(3) + -11656, 1);
    STFS(R(3) + -11648, 3);
    R(3) = R(3) - 11592;
    BL(0x800ECA2Cu, hle_PSMTXTrans);
    LFS(1, R(2) - 25176);
    R(3) = sp + 40;
    ctx->f[2].u = ctx->f[1].u;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x800ECA40u, hle_PSMTXScale);
    R(3) = (R(24) + 0x10000u);
    R(4) = sp + 40;
    R(5) = R(3);
    R(5) = R(5) - 11592;
    R(3) = R(3) - 11592;
    BL(0x800ECA58u, hle_PSMTXConcat);
    R(3) = (R(24) + 0x10000u);
    R(4) = R(3);
    R(4) = R(4) - 11592;
    R(3) = R(3) - 12580;
    BL(0x800ECA6Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(11) = sp + 240;
}

/* The waves on the water's (or lava's) surface, at its point number i: the twenty waves that can be there, each a row of heights around a
   point, a strength and a reach that depend on what made it. In the function below that is the loop with the big switch, run for
   every point of the surface, every frame: a sixth of the game's work in a level that is all lava. Here the same sums, for
   the waves before the last one that counts; that one and the rest go through the loop as it is, so every register, the
   stack and the back-edges end up as it leaves them. Returns how many were done. */
typedef struct { uint32_t at; uint16_t strength, reach; } wa_wave;           /* (at: the switch's case; the other two: where in the constants, 0: `none') */
static const wa_wave wa_waves[29] = {
    {0x800ED9F8, 148, 144}, {0x800EDA00, 160, 144}, {0x800EDA08, 172, 144}, {0x800EDA10, 184, 144},
    {0x800EDA18, 200, 196}, {0x800EDA24, 216, 212}, {0x800EDA30, 232, 228}, {0x800EDA3C, 248, 244},
    {0x800EDA48, 264, 260}, {0x800EDA54, 280, 276}, {0x800EDA60, 296, 292}, {0x800EDA6C, 312, 308},
    {0x800EDA78, 328, 324}, {0x800EDA84, 356, 352}, {0x800EDA90, 372, 368}, {0x800EDA9C, 400, 396},
    {0x800EDAA8, 416, 412}, {0x800EDAB4, 444, 440}, {0x800EDAC0, 460, 456}, {0x800EDACC, 488, 484},
    {0x800EDAD8, 516, 512}, {0x800EDAE4, 532, 528}, {0x800EDAF0, 560, 556}, {0x800EDAFC, 576, 572},
    {0x800EDB08, 604, 600}, {0x800EDB14, 620, 616}, {0x800EDB20, 648, 644}, {0x800EDB2C, 676, 672},
    {0x800EDB34, 0, 144}
};
static uint32_t wa_wave_sum(GM_CTX, uint32_t self, uint32_t on, uint32_t k, uint32_t jump, uint32_t none, uint32_t height, int32_t i) {
    int last = 19; self += 0x10000u;
    while (last > 0 && !(gm_u8(on + (uint32_t)last) && gm_u32(self + (uint32_t)last * 2616u - 9100))) last--;
    static uint8_t kind[29]; static int known;                       /* the jump table's entries, as numbers in wa_waves */
    if (!known) {
        known = 1;
        for (uint32_t n = 0; n < 29; n++) { uint32_t to = gm_u32(jump + n * 4), w = 0; while (w < 29 && wa_waves[w].at != to) w++; if (w == 29) known = -1; kind[n] = (uint8_t)w; }
    }
    if (known < 0) return 0;
    double h = ldfs(base, height), x = (double)(float)i; int any = 0;
    for (int n = 0; n < last; n++) {
        if (!gm_u8(on + (uint32_t)n)) continue;
        uint32_t w = self + (uint32_t)n * 2616u;
        if (!gm_u32(w - 9100)) continue;
        int32_t c = (int32_t)gm_u32(w - 9104); double at = (double)(float)c;
        uint32_t what = gm_u8(w - 8896); const wa_wave *t = what <= 28 ? &wa_waves[kind[what]] : NULL;
        double reach = ldfs(base, k + (t ? t->reach : 144));
        if (i >= c ? !(x < frsp(reach + at)) : !(x > frsp(at - reach))) continue;
        double strength = ldfs(base, t && t->strength ? k + t->strength : none);
        h = frsp(h + frsp(strength * ldfs(base, w - 11508 + (uint32_t)(i >= c ? i - c : c - i) * 4))); any = 1;
    }
    if (any) stfs(base, height, h);
    GM_LOOPS((uint32_t)last);
    return (uint32_t)last;
}

/* 0x800ECAE0: (by use) */
static void wa_800ecae0(GM_CTX) {
    I2_FN(0x800ECAE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    BL(0x800ECB84u, __save_gpr_802DCD40);
    R(6) = (R(3) + 0x10000u);
    R(0) = 0x43300000u;
    R(7) = gm_u8(R(6) - 11510);
    R(4) = 0x802F0000u;
    R(4) = R(4) + 12376;
    gm_set_u32(sp + 128, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    LFS(31, R(4) + 96);
    gm_set_u32(sp + 136, R(0));
    NV_R(15, R(3));
    R(0) = gm_u32(R(13) - 22656);
    NV_R(20, 0);
    LFS(30, R(4) + 104);
    NV_R(19, 0);
    gm_set_u32(sp + 168, R(0));
    R(0) = 14000;
    R(4) = gm_u32(R(13) - 21688);
    NV_R(16, (uint32_t)-2000);
    gm_set_u16(sp + 162, R(0));
    R(0) = 9000;
    NV_R(17, 1900);
    NV_R(18, 0);
    gm_set_u16(sp + 160, R(0));
    NV_R(14, 0);
    int skip = 0;   /* (the test below, made only on this side, can skip the whole body) */
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(sp + 168);
        LFS(0, R(2) - 25112);
        LFS(1, R(5) + 68);
        LFS(2, R(5) + 60);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
        LFS(2, R(6) - 11664);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        if (!((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), !CR_BIT(ctx, 0))))
            skip = 1;
    }
    if (!skip) {
        R(5) = (R(3) + 0x10000u);
        R(0) = gm_u8(R(5) - 11512);
        if (CMPU(R(0), 0x1u) == 0) {
            R(4) = 0x802F0000u;
            R(0) = 18000;
            R(4) = R(4) + 12376;
            cr_cmp_u(ctx, 0, R(7), 0x2u);
            gm_set_u16(sp + 162, R(0));
            R(0) = 10000;
            LFS(31, R(4) + 112);
            NV_R(16, (uint32_t)-900);
            LFS(30, R(4) + 120);
            NV_R(17, 800);
            gm_set_u16(sp + 160, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(31, R(2) - 25128);
                R(0) = 10000;
                gm_set_u16(sp + 162, R(0));
                R(0) = 5000;
                ctx->f[30].u = ctx->f[31].u;
                NV_R(16, (uint32_t)-900);
                gm_set_u16(sp + 160, R(0));
                NV_R(17, 1000);
            }
            R(0) = gm_u8(R(13) - 22918);
            R(0) = R(0) & 0x1u;
            if (CMPS(R(0), 0) == 0) {
                R(4) = (R(3) + 0x10000u);
                cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                R(5) = (uint32_t)(int16_t)gm_u16(R(4) - 12584);
                R(4) = R(5) + 2;
                R(4) = (uint32_t)(int16_t)R(4);
                if (CR_BIT(ctx, 2)) {
                    R(4) = R(5) + 5;
                    R(4) = (uint32_t)(int16_t)R(4);
                }
                cr_cmp_s(ctx, 0, (int32_t)R(4), 1024);
                R(5) = R(4);
                if (CR_BIT(ctx, 1)) {
                    R(4) = R(4) - 1024;
                    R(5) = (uint32_t)(int16_t)R(4);
                }
                R(4) = (R(3) + 0x10000u);
                gm_set_u16(R(4) - 12584, R(5));
            }
        } else {
            if (CMPU(R(0), 0x2u) == 0) {
                R(0) = gm_u8(R(13) - 22918);
                R(4) = 0x802F0000u;
                R(4) = R(4) + 12376;
                NV_R(16, (uint32_t)-1500);
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                LFS(31, R(4) + 128);
                LFS(30, R(4) + 136);
                R(4) = 13000;
                gm_set_u16(sp + 162, R(4));
                R(4) = 9000;
                NV_R(17, 1400);
                gm_set_u16(sp + 160, R(4));
                if (CR_BIT(ctx, 2)) {
                    R(5) = (uint32_t)(int16_t)gm_u16(R(5) - 12584);
                    R(5) = R(5) + 7;
                    R(4) = (uint32_t)(int16_t)R(5);
                    if (CMPS(R(4), 1024) > 0) {
                        R(4) = R(5) - 1024;
                        R(5) = (uint32_t)(int16_t)R(4);
                    }
                    R(4) = (R(3) + 0x10000u);
                    gm_set_u16(R(4) - 12584, R(5));
                }
            } else {
                if (CMPU(R(0), 0x4u) == 0) {
                    R(4) = gm_u8(R(13) - 22918);
                    R(0) = 19000;
                    gm_set_u16(sp + 162, R(0));
                    R(0) = 4500;
                    LFS(30, R(2) - 25108);
                    NV_R(16, 200);
                    gm_set_u16(sp + 160, R(0));
                    R(0) = R(4) & 0x1u;
                    CR0(ctx, R(0));
                    NV_R(17, (uint32_t)-200);
                    if (CR_BIT(ctx, 2)) {
                        R(5) = (uint32_t)(int16_t)gm_u16(R(5) - 12584);
                        R(5) = R(5) - 7;
                        R(4) = (uint32_t)(int16_t)R(5);
                        if (CMPS(R(4), -1024) < 0) {
                            R(4) = R(5) + 1024;
                            R(5) = (uint32_t)(int16_t)R(4);
                        }
                        R(4) = (R(3) + 0x10000u);
                        gm_set_u16(R(4) - 12584, R(5));
                    }
                } else {
                    R(0) = gm_u8(R(13) - 22918);
                    R(0) = R(0) & 0x1u;
                    if (CMPS(R(0), 0) == 0) {
                        R(7) = (uint32_t)(int16_t)gm_u16(R(5) - 12584);
                        R(7) = R(7) - 4;
                        R(5) = (uint32_t)(int16_t)R(7);
                        if (CMPS(R(5), -1024) < 0) {
                            R(5) = R(7) + 1024;
                            R(7) = (uint32_t)(int16_t)R(5);
                        }
                        R(5) = (R(3) + 0x10000u);
                        R(6) = (uint32_t)(int16_t)gm_u16(R(5) - 12582);
                        gm_set_u16(R(5) - 12584, R(7));
                        R(6) = R(6) + 2;
                        R(5) = (uint32_t)(int16_t)R(6);
                        if (CMPS(R(5), 1024) > 0) {
                            R(5) = R(6) - 1024;
                            R(6) = (uint32_t)(int16_t)R(5);
                        }
                        R(5) = (R(3) + 0x10000u);
                        gm_set_u16(R(5) - 12582, R(6));
                    }
                    R(6) = gm_u8(R(4) + 4620);
                    if ((CMPU(R(6), 0x3u) == 0 && (R(5) = gm_u8(R(4) + 4621), CMPU(R(5), 0x15u) == 0) && (R(5) = gm_u8(R(4) + 4622), CMPU(R(5), 0x1u) != 0)) || (CMPU(R(6), 0x3u) == 0 && (R(5) = gm_u8(R(4) + 4621), CMPU(R(5), 0x17u) == 0) && (R(5) = gm_u8(R(4) + 4622), CMPU(R(5), 0x1u) != 0))) {
                        LFS(31, R(2) - 25116);
                        R(5) = 14000;
                        gm_set_u16(sp + 162, R(5));
                        R(5) = 9000;
                        ctx->f[30].u = ctx->f[31].u;
                        NV_R(16, (uint32_t)-1400);
                        gm_set_u16(sp + 160, R(5));
                        NV_R(17, 1500);
                    }
                    if (CMPU(R(6), 0x4u) == 0 && (R(5) = gm_u8(R(4) + 4621), CMPS(R(5), 0) == 0)) {
                        LFS(31, R(2) - 25116);
                        R(5) = 20000;
                        gm_set_u16(sp + 162, R(5));
                        R(5) = 15000;
                        ctx->f[30].u = ctx->f[31].u;
                        NV_R(16, (uint32_t)-1400);
                        gm_set_u16(sp + 160, R(5));
                        NV_R(17, 1500);
                    }
                    if (CMPU(R(6), 0x5u) == 0 && (R(4) = gm_u8(R(4) + 4621), CMPU(R(4), 0x2u) == 0)) {
                        LFS(31, R(2) - 25104);
                        R(4) = 14000;
                        gm_set_u16(sp + 162, R(4));
                        R(4) = 9000;
                        ctx->f[30].u = ctx->f[31].u;
                        NV_R(16, (uint32_t)-1400);
                        gm_set_u16(sp + 160, R(4));
                        NV_R(17, 1500);
                    }
                }
            }
        }
        R(3) = (R(3) + 0x10000u);
        R(4) = gm_u8(R(3) - 11510);
        if (CMPU(R(4), 0x1u) == 0) {
            R(0) = 1900;
            gm_set_u16(sp + 162, R(0));
            R(0) = 7000;
            LFS(31, R(2) - 25100);
            LFS(30, R(2) - 25096);
            NV_R(16, 120);
            gm_set_u16(sp + 160, R(0));
            NV_R(17, 900);
        } else {
            if (CMPS(R(4), 0) == 0 && (R(3) = gm_u8(R(3) - 11512), R(3) = R(3) + 255, R(3) = R(3) & 0xFFu, CMPU(R(3), 0x1u) <= 0) && (R(0) = R(0) & 0xFFu, CMPS(R(0), 0) == 0)) {
                R(3) = R(15);
                BL(0x800ECEF4u, hle_fn_800EC3B0);
            }
        }
        R(4) = (R(15) + 0x10000u);
        R(0) = gm_u32(R(4) - 11544);
        R(3) = gm_u32(R(4) - 11540);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(3) + 1;
        gm_set_u32(R(4) - 11540, R(0));
        R(0) = rotl32(R(0), 30) & 0x7u;
        gm_set_u32(sp + 164, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(13) - 22704);
            R(3) = (R(3) + 0x90000u);
            LFS(0, R(3) - 412);
            STFS(sp + 16, 0);
        } else {
            LFS(0, R(4) - 11668);
            STFS(sp + 16, 0);
        }
        R(3) = (R(15) + 0x10000u);
        LFS(0, R(2) - 25092);
        LFS(4, R(3) - 11660);
        LFS(2, R(3) - 11664);
        R(3) = R(3) - 11640;
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[4].d);
        LFS(1, sp + 16);
        STFS(sp + 20, 2);
        STFS(sp + 24, 4);
        BL(0x800ECF5Cu, hle_PSMTXTrans);
        R(4) = (R(15) + 0x10000u);
        R(0) = gm_u8(R(4) - 11511);
        if (CMPS(R(0), 0) != 0) {
            LFS(1, R(2) - 25184);
            R(3) = sp + 32;
            LFS(0, R(4) - 11644);
            LFS(2, R(2) - 25176);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
            LFS(0, R(2) - 25092);
            ctx->f[3].u = ctx->f[2].u;
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d / ctx->f[1].d);
            BL(0x800ECF94u, hle_PSMTXScale);
            R(3) = (R(15) + 0x10000u);
            R(4) = sp + 32;
            R(5) = R(3);
            R(5) = R(5) - 11640;
            R(3) = R(3) - 11640;
            BL(0x800ECFACu, hle_PSMTXConcat);
        }
        R(4) = (R(15) + 0x10000u);
        R(3) = R(15) + 64;
        R(4) = R(4) - 11640;
        BL(0x800ECFBCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(5) = gm_u32(R(13) - 22704);
        R(4) = (R(15) + 0x10000u);
        R(3) = gm_u32(R(13) - 22656);
        R(5) = (R(5) + 0x90000u);
        LFS(0, R(2) - 25192);
        LFS(1, R(5) - 412);
        LFS(2, R(3) + 56);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        { uint32_t ea_ = sp + 144; st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(sp + 148);
        gm_set_u32(R(4) - 11536, R(0));
        R(0) = gm_u8(R(13) - 22918);
        R(0) = R(0) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(4) - 11520);
            R(0) = gm_u32(R(4) - 11516);
            R(3) = R(3) + R(16);
            gm_set_u32(R(4) - 11520, R(3));
            R(0) = R(0) + R(17);
            gm_set_u32(R(4) - 11516, R(0));
        }
        LFS(0, R(2) - 25084);
        NV_R(17, 0);
        R(3) = 0x802F0000u;
        { uint32_t ea_ = R(2) - 25160; ctx->f[20].u = ld64(base, ea_); }
        LFS(21, R(2) - 25176);
        NV_R(29, R(17));
        LFS(22, R(2) - 25076);
        NV_R(28, R(17));
        LFS(29, R(2) - 25080);
        NV_R(27, R(17));
        gm_set_u32(sp + 172, R(17));
        NV_R(25, (sp + 12));
        LFS(27, R(2) - 25068);
        NV_R(26, (R(3) + 12376));
        LFS(24, R(2) - 25092);
        NV_R(31, 0);
        LFS(25, R(2) - 25188);
        NV_R(30, 0);
        LFS(26, R(2) - 25116);
        LFS(23, R(2) - 25060);
        LFS(28, R(2) - 25072);
        LFS(19, R(2) - 25192);
        { uint32_t ea_ = sp + 152; st64(base, ea_, ctx->f[0].u); }
        LFS(18, R(2) - 25184);
        for (;;) {
            R(4) = gm_u32(R(13) - 22704);
            LFS(15, R(2) - 25088);
            R(3) = (R(4) + 0x90000u);
            LFS(14, R(26) + 156);
            R(3) = R(3) + 484;
            R(0) = gm_u8(R(3) + R(17));
            if (CMPS(R(0), 0) != 0) {
                R(0) = (R(15) + 0x10000u);
                LFS(2, R(26) + 48);
                R(3) = R(0) + R(31);
                LFS(3, R(26) + 52);
                R(5) = gm_u8(R(3) - 8896);
                LFS(4, R(26) + 56);
                cr_cmp_u(ctx, 0, R(5), 0x1Cu);
                LFS(17, R(26) + 144);
                if (!(CR_BIT(ctx, 1))) {
                    R(3) = 0x80320000u;
                    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) - 18020;
                    R(3) = gm_u32(R(3) + R(0));
                    ctx->ctr = R(3);
                    switch (ctx->ctr) {
                    case 0x800ED0D0u:
                        LFS(15, R(26) + 152);
                        break;
                    case 0x800ED0D8u:
                        LFS(15, R(26) + 164);
                        LFS(14, R(26) + 168);
                        break;
                    case 0x800ED0E4u:
                        LFS(15, R(26) + 176);
                        LFS(14, R(26) + 180);
                        break;
                    case 0x800ED0F0u:
                        LFS(15, R(26) + 188);
                        LFS(14, R(26) + 192);
                        break;
                    case 0x800ED0FCu:
                        LFS(15, R(26) + 204);
                        LFS(14, R(26) + 208);
                        LFS(2, R(26) + 60);
                        LFS(3, R(26) + 64);
                        LFS(4, R(26) + 68);
                        LFS(17, R(26) + 196);
                        break;
                    case 0x800ED118u:
                        LFS(15, R(26) + 220);
                        LFS(14, R(26) + 224);
                        LFS(2, R(26) + 72);
                        LFS(3, R(26) + 76);
                        LFS(4, R(26) + 80);
                        LFS(17, R(26) + 212);
                        break;
                    case 0x800ED134u:
                        LFS(15, R(26) + 236);
                        LFS(14, R(26) + 240);
                        LFS(17, R(26) + 228);
                        break;
                    case 0x800ED144u:
                        LFS(15, R(26) + 252);
                        LFS(14, R(26) + 256);
                        LFS(17, R(26) + 244);
                        break;
                    case 0x800ED154u:
                        LFS(15, R(26) + 268);
                        LFS(14, R(26) + 272);
                        LFS(17, R(26) + 260);
                        break;
                    case 0x800ED164u:
                        LFS(15, R(26) + 284);
                        LFS(14, R(26) + 288);
                        LFS(17, R(26) + 276);
                        break;
                    case 0x800ED174u:
                        LFS(15, R(26) + 300);
                        LFS(14, R(26) + 304);
                        LFS(17, R(26) + 292);
                        break;
                    case 0x800ED184u:
                        LFS(15, R(26) + 316);
                        LFS(14, R(26) + 320);
                        LFS(17, R(26) + 308);
                        break;
                    case 0x800ED194u:
                        LFS(15, R(26) + 332);
                        LFS(14, R(26) + 336);
                        LFS(17, R(26) + 324);
                        LFS(2, R(26) + 340);
                        LFS(3, R(26) + 344);
                        LFS(4, R(26) + 348);
                        break;
                    case 0x800ED1B0u:
                        LFS(15, R(26) + 360);
                        LFS(14, R(26) + 364);
                        LFS(17, R(26) + 352);
                        LFS(2, R(26) + 384);
                        LFS(3, R(26) + 388);
                        LFS(4, R(26) + 392);
                        break;
                    case 0x800ED1CCu:
                        LFS(15, R(26) + 376);
                        LFS(14, R(26) + 380);
                        LFS(17, R(26) + 368);
                        LFS(2, R(26) + 384);
                        LFS(3, R(26) + 388);
                        LFS(4, R(26) + 392);
                        break;
                    case 0x800ED1E8u:
                        LFS(15, R(26) + 404);
                        LFS(14, R(26) + 408);
                        LFS(17, R(26) + 396);
                        LFS(2, R(26) + 428);
                        LFS(3, R(26) + 432);
                        LFS(4, R(26) + 436);
                        break;
                    case 0x800ED204u:
                        LFS(15, R(26) + 420);
                        LFS(14, R(26) + 424);
                        LFS(17, R(26) + 412);
                        LFS(2, R(26) + 428);
                        LFS(3, R(26) + 432);
                        LFS(4, R(26) + 436);
                        break;
                    case 0x800ED220u:
                        LFS(15, R(26) + 448);
                        LFS(14, R(26) + 452);
                        LFS(17, R(26) + 440);
                        LFS(2, R(26) + 472);
                        LFS(3, R(26) + 476);
                        LFS(4, R(26) + 480);
                        break;
                    case 0x800ED23Cu:
                        LFS(15, R(26) + 464);
                        LFS(14, R(26) + 468);
                        LFS(17, R(26) + 456);
                        LFS(2, R(26) + 472);
                        LFS(3, R(26) + 476);
                        LFS(4, R(26) + 480);
                        break;
                    case 0x800ED258u:
                        LFS(15, R(26) + 492);
                        LFS(14, R(26) + 496);
                        LFS(17, R(26) + 484);
                        LFS(2, R(26) + 500);
                        LFS(3, R(26) + 504);
                        LFS(4, R(26) + 508);
                        break;
                    case 0x800ED274u:
                        LFS(15, R(26) + 520);
                        LFS(14, R(26) + 524);
                        LFS(17, R(26) + 512);
                        LFS(2, R(26) + 544);
                        LFS(3, R(26) + 548);
                        LFS(4, R(26) + 552);
                        break;
                    case 0x800ED290u:
                        LFS(15, R(26) + 536);
                        LFS(14, R(26) + 540);
                        LFS(17, R(26) + 528);
                        LFS(2, R(26) + 544);
                        LFS(3, R(26) + 548);
                        LFS(4, R(26) + 552);
                        break;
                    case 0x800ED2ACu:
                        LFS(15, R(26) + 564);
                        LFS(14, R(26) + 568);
                        LFS(17, R(26) + 556);
                        LFS(2, R(26) + 588);
                        LFS(3, R(26) + 592);
                        LFS(4, R(26) + 596);
                        break;
                    case 0x800ED2C8u:
                        LFS(15, R(26) + 580);
                        LFS(14, R(26) + 584);
                        LFS(17, R(26) + 572);
                        LFS(2, R(26) + 588);
                        LFS(3, R(26) + 592);
                        LFS(4, R(26) + 596);
                        break;
                    case 0x800ED2E4u:
                        LFS(15, R(26) + 608);
                        LFS(14, R(26) + 612);
                        LFS(17, R(26) + 600);
                        LFS(2, R(26) + 632);
                        LFS(3, R(26) + 636);
                        LFS(4, R(26) + 640);
                        break;
                    case 0x800ED300u:
                        LFS(15, R(26) + 624);
                        LFS(14, R(26) + 628);
                        LFS(17, R(26) + 616);
                        LFS(2, R(26) + 632);
                        LFS(3, R(26) + 636);
                        LFS(4, R(26) + 640);
                        break;
                    case 0x800ED31Cu:
                        LFS(15, R(26) + 652);
                        LFS(14, R(26) + 656);
                        LFS(17, R(26) + 644);
                        LFS(2, R(26) + 660);
                        LFS(3, R(26) + 664);
                        LFS(4, R(26) + 668);
                        break;
                    case 0x800ED338u:
                        LFS(15, R(26) + 680);
                        LFS(14, R(26) + 684);
                        LFS(17, R(26) + 672);
                        LFS(2, R(26) + 688);
                        LFS(3, R(26) + 692);
                        LFS(4, R(26) + 696);
                        break;
                    case 0x800ED350u:
                        break;
                    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
                    }
                }
                R(0) = R(5) + 252;
                R(3) = (R(15) + 0x10000u);
                R(0) = R(0) & 0xFFu;
                cr_cmp_u(ctx, 0, R(0), 0x5u);
                R(3) = R(3) + R(31);
                if (!(CR_BIT(ctx, 1))) {
                    LFS(2, R(26) + 84);
                    LFS(3, R(26) + 88);
                    LFS(4, R(26) + 92);
                }
                R(5) = (R(15) + 0x10000u);
                R(0) = gm_u8(R(5) - 11510);
                if (CMPS(R(0), 0) == 0 || (R(0) = gm_u8(R(13) - 22918), R(0) = R(0) & 0x1u, CMPS(R(0), 0) == 0) || (R(0) = R(4) + 0x90000u, R(4) = R(0) + R(17), R(4) = gm_u8(R(4) + 464), R(0) = R(4) + 246, R(0) = R(0) & 0xFFu, CMPU(R(0), 0x2u) > 0)) {
                    R(6) = (R(15) + 0x10000u);
                    NV_R(16, R(6) + R(31));
                    R(0) = gm_u32(R(16) - 9100);
                    if (CMPS(R(0), 0) != 0) {
                        if (CMPS(R(0), 1) != 0) {
                            if (CMPS(R(0), 2) == 0) {
                                R(0) = 20;
                                R(4) = R(15) + R(31);
                                R(5) = 0;
                                R(6) = 0;
                                ctx->ctr = R(0);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(3) = (R(4) + 0x10000u);
                                    R(0) = gm_u8(R(3) - 9096);
                                    if (CMPU(R(0), 0x2u) == 0) {
                                        R(5) = R(5) + 1;
                                    }
                                    R(4) = R(4) + 1;
                                    R(6) = R(6) + 9;
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                        continue;
                                    }
                                    break;
                                }
                                R(0) = R(5) ^ 0x80000000u;
                                gm_set_u32(sp + 132, R(0));
                                { uint32_t ea_ = sp + 128; ctx->f[0].u = ld64(base, ea_); }
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[20].d);
                                cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[17].d);
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(sp + 172);
                                    gm_set_u32(R(16) - 9100, R(0));
                                    R(3) = gm_u32(R(13) - 22704);
                                    R(0) = (R(3) + 0x90000u);
                                    R(3) = R(0) + R(17);
                                    R(0) = gm_u32(sp + 172);
                                    gm_set_u8(R(3) + 484, R(0));
                                }
                            }
                        } else {
                            NV_R(21, (R(16) - 9908));
                            LFS(1, R(2) - 25188);
                            R(3) = R(21);
                            BL(0x800ED534u, hle_fn_8015F140);
                            LFS(1, R(21) + 0);
                            { uint32_t ea_ = sp + 152; ctx->f[0].u = ld64(base, ea_); }
                            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                                STFS(R(21) + 0, 21);
                                R(3) = gm_u32(R(16) - 9100);
                                R(0) = R(3) + 1;
                                gm_set_u32(R(16) - 9100, R(0));
                            }
                        }
                    } else {
                        R(7) = gm_u32(R(13) - 22704);
                        R(4) = (R(7) + 0x90000u);
                        R(4) = R(4) + 484;
                        R(0) = gm_u8(R(4) + R(17));
                        if (CMPS(R(0), 0) != 0 && CMPU(R(0), 0x63u) < 0 && ((R(5) = R(7) + 0x90000u, R(4) = R(5) + R(17), R(4) = gm_u8(R(4) + 464), R(0) = R(4) + 246, R(0) = R(0) & 0xFFu, CMPU(R(0), 0x2u) <= 0) || ((R(4) = R(5) + R(30), LFS(1, sp + 16), LFS(2, R(4) + 304), (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 1))) && (LFS(0, R(6) - 11644), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[18].d * ctx->f[0].d), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d), (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) && (LFS(2, R(4) + 384), LFS(1, sp + 20), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[18].d + ctx->f[2].d), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) && (ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[18].d), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1)))))) {
                            R(0) = (R(7) + 0x90000u);
                            R(4) = R(15) + R(31);
                            R(5) = R(0) + R(30);
                            LFS(0, sp + 16);
                            LFS(1, R(5) + 304);
                            R(0) = (R(15) + 0x10000u);
                            R(5) = R(0) + R(31);
                            R(6) = R(4);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[19].d);
                            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                            { uint32_t ea_ = sp + 144; st64(base, ea_, ctx->f[0].u); }
                            R(0) = gm_u32(sp + 148);
                            gm_set_u32(R(5) - 9104, R(0));
                            R(5) = gm_u32(R(13) - 22704);
                            R(0) = (R(5) + 0x90000u);
                            R(5) = R(0) + R(17);
                            R(0) = gm_u8(R(5) + 464);
                            gm_set_u8(R(3) - 8896, R(0));
                            R(0) = 25;
                            ctx->ctr = R(0);
                            for (;;) {
                                R(5) = (R(4) + 0x10000u);
                                R(3) = (R(6) + 0x10000u);
                                gm_set_u8(R(5) - 9096, R(27));
                                R(4) = R(4) + 8;
                                R(6) = R(6) + 32;
                                STFS(R(3) + -11508, 25);
                                gm_set_u8(R(5) - 9095, R(27));
                                STFS(R(3) + -11504, 25);
                                gm_set_u8(R(5) - 9094, R(27));
                                STFS(R(3) + -11500, 25);
                                gm_set_u8(R(5) - 9093, R(27));
                                STFS(R(3) + -11496, 25);
                                gm_set_u8(R(5) - 9092, R(27));
                                STFS(R(3) + -11492, 25);
                                gm_set_u8(R(5) - 9091, R(27));
                                STFS(R(3) + -11488, 25);
                                gm_set_u8(R(5) - 9090, R(27));
                                STFS(R(3) + -11484, 25);
                                gm_set_u8(R(5) - 9089, R(27));
                                STFS(R(3) + -11480, 25);
                                ctx->ctr--;
                                if (ctx->ctr != 0) {
                                    GM_LOOP();
                                    continue;
                                }
                                break;
                            }
                            R(3) = gm_u32(R(13) - 22704);
                            R(0) = (R(3) + 0x90000u);
                            R(3) = R(0) + R(17);
                            R(0) = 99;
                            gm_set_u8(R(3) + 484, R(0));
                            R(3) = gm_u32(R(16) - 9100);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(16) - 9100, R(0));
                        }
                    }
                    R(0) = (R(15) + 0x10000u);
                    NV_R(21, R(15) + R(31));
                    R(3) = R(0) + R(31);
                    NV_R(16, 0);
                    NV_R(24, R(21));
                    NV_R(22, (R(21) + 0x10000u));
                    NV_R(23, (R(3) - 10708));
                    for (;;) {
                        R(0) = R(16) ^ 0x80000000u;
                        gm_set_u32(sp + 140, R(0));
                        { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[20].d);
                        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[17].d), CR_BIT(ctx, 0))) {
                            GM_LOOP();
                            R(0) = R(16) ^ 0x80000000u;
                            gm_set_u32(sp + 140, R(0));
                            R(4) = (R(21) + 0x10000u);
                            { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
                            gm_set_u32(sp + 132, R(0));
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[20].d);
                            R(3) = gm_u8(R(4) - 9096);
                            { uint32_t ea_ = sp + 128; ctx->f[0].u = ld64(base, ea_); }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d / ctx->f[17].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[20].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[2].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[17].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[22].d * ctx->f[0].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[21].d - ctx->f[1].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d + ctx->f[0].d);
                            ctx->f[16].d = ctx->ps1[16] = frsp(ctx->f[1].d * ctx->f[0].d);
                            if (!(CR_BIT(ctx, 2))) {
                                if (CMPS(R(3), 1) == 0) {
                                    R(0) = gm_u8(R(22) - 8896);
                                    if (CMPU(R(0), 0xBu) != 0 || (R(3) = R(24) + 0x10000u, LFS(0, R(3) - 11508), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[28].d), !CR_BIT(ctx, 0)))) {
                                        R(3) = (R(24) + 0x10000u);
                                        R(0) = gm_u32(R(3) - 9904);
                                        gm_set_u16(sp + 12, R(0));
                                        { uint32_t ea_ = R(25) + 0; psq_l(ctx, base, 0, ea_, 1, 3); }
                                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[27].d * ctx->f[0].d);
                                        BL(0x800ED788u, hle_SinFIdx__Q24nw4r4mathFf);
                                        R(3) = (R(24) + 0x10000u);
                                        STFS(R(3) + -11508, 1);
                                        R(0) = gm_u32(R(3) - 9904);
                                        R(0) = R(0) ^ 0x80000000u;
                                        gm_set_u32(sp + 132, R(0));
                                        { uint32_t ea_ = sp + 128; ctx->f[0].u = ld64(base, ea_); }
                                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[20].d);
                                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[15].d);
                                        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                                        { uint32_t ea_ = sp + 144; st64(base, ea_, ctx->f[0].u); }
                                        R(0) = gm_u32(sp + 148);
                                        gm_set_u32(R(3) - 9904, R(0));
                                        LFS(1, R(3) - 11508);
                                        LFS(0, R(3) - 10708);
                                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[16].d);
                                        ctx->f[1].d = frsp(ctx->f[1].d);
                                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                                        STFS(R(3) + -11508, 0);
                                        R(0) = gm_u8(R(22) - 8896);
                                        if (CMPU(R(0), 0xBu) != 0) {
                                            LFS(0, R(3) - 11508);
                                            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[25].d), CR_BIT(ctx, 0))) {
                                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[26].d);
                                                STFS(R(3) + -11508, 0);
                                            }
                                        } else {
                                            LFS(0, R(3) - 11508);
                                            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[25].d), CR_BIT(ctx, 0))) {
                                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[24].d);
                                                STFS(R(3) + -11508, 0);
                                            }
                                        }
                                        ctx->f[3].u = ctx->f[14].u;
                                        LFS(1, R(2) - 25188);
                                        LFS(2, R(2) - 25064);
                                        R(3) = R(23);
                                        LFS(4, R(2) - 25060);
                                        BL(0x800ED820u, hle_fn_8015F140);
                                        R(3) = (R(24) + 0x10000u);
                                        LFS(0, R(3) - 10708);
                                        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[23].d), CR_BIT(ctx, 0))) {
                                            STFS(R(3) + -11508, 25);
                                            R(4) = (R(21) + 0x10000u);
                                            gm_set_u32(R(3) - 9904, R(29));
                                            R(3) = gm_u8(R(4) - 9096);
                                            R(0) = R(3) + 1;
                                            gm_set_u8(R(4) - 9096, R(0));
                                        }
                                    }
                                }
                            } else {
                                gm_set_u32(sp + 140, R(0));
                                LFS(1, R(22) - 9908);
                                { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
                                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[21].d - ctx->f[1].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[20].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[17].d);
                                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                                    R(3) = (R(24) + 0x10000u);
                                    gm_set_u32(R(3) - 9904, R(28));
                                    STFS(R(3) + -10708, 21);
                                    R(3) = gm_u8(R(4) - 9096);
                                    R(0) = R(3) + 1;
                                    gm_set_u8(R(4) - 9096, R(0));
                                }
                            }
                            NV_R(21, (R(21) + 1));
                            NV_R(24, (R(24) + 4));
                            NV_R(23, (R(23) + 4));
                            NV_R(16, (R(16) + 1));
                            continue;
                        }
                        break;
                    }
                }
            }
            NV_R(17, (R(17) + 1));
            NV_R(30, (R(30) + 4));
            cr_cmp_s(ctx, 0, (int32_t)R(17), 20);
            NV_R(31, (R(31) + 2616));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(17, 0x802F0000u);
        LFS(14, R(2) - 25056);
        LFS(29, R(2) - 25092);
        NV_R(17, (R(17) + 12376));
        { uint32_t ea_ = R(2) - 25160; ctx->f[28].u = ld64(base, ea_); }
        NV_R(21, (R(15) + 0x10000u));
        LFS(23, R(2) - 25184);
        NV_R(22, (sp + 10));
        LFS(24, R(2) - 25188);
        NV_R(23, (sp + 8));
        LFS(25, R(2) - 25180);
        NV_R(24, 0);
        LFS(26, R(2) - 25068);
        NV_R(16, 0x80320000u);
        LFS(27, R(2) - 25176);
        for (;;) {
            R(0) = gm_u32(R(21) - 11524);
            if (CMPS(R(24), R(0)) <= 0) {
                GM_LOOP();
                R(3) = R(24) ^ 0x80000000u;
                gm_set_u32(sp + 132, R(3));
                R(0) = R(24) + 1;
                R(0) = R(0) ^ 0x80000000u;
                { uint32_t ea_ = sp + 128; ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(sp + 140, R(0));
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[28].d);
                { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(sp + 132, R(0));
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[23].d * ctx->f[1].d);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[28].d);
                gm_set_u32(sp + 140, R(3));
                { uint32_t ea_ = sp + 128; ctx->f[1].u = ld64(base, ea_); }
                { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[28].d);
                STFS(sp + 80, 3);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[28].d);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[23].d * ctx->f[2].d);
                STFS(sp + 84, 24);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[23].d * ctx->f[1].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[23].d * ctx->f[0].d);
                STFS(sp + 88, 24);
                STFS(sp + 92, 2);
                STFS(sp + 96, 24);
                STFS(sp + 100, 24);
                STFS(sp + 104, 1);
                STFS(sp + 108, 25);
                STFS(sp + 112, 24);
                STFS(sp + 116, 0);
                STFS(sp + 120, 25);
                STFS(sp + 124, 24);
                R(0) = gm_u32(R(21) - 11520);
                R(0) = R(0) + R(20);
                gm_set_u16(sp + 10, R(0));
                { uint32_t ea_ = R(22) + 0; psq_l(ctx, base, 0, ea_, 1, 3); }
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[26].d * ctx->f[0].d);
                BL(0x800ED958u, hle_SinFIdx__Q24nw4r4mathFf);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[27].d + ctx->f[1].d);
                LFS(0, sp + 84);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[31].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                STFS(sp + 84, 0);
                R(0) = gm_u32(R(21) - 11516);
                R(0) = R(0) + R(19);
                gm_set_u16(sp + 8, R(0));
                { uint32_t ea_ = R(23) + 0; psq_l(ctx, base, 0, ea_, 1, 3); }
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[26].d * ctx->f[0].d);
                BL(0x800ED984u, hle_SinFIdx__Q24nw4r4mathFf);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[27].d + ctx->f[1].d);
                R(0) = (uint32_t)(int16_t)gm_u16(sp + 162);
                LFS(0, sp + 84);
                R(4) = 0;
                NV_R(20, R(20) + R(0));
                R(0) = (uint32_t)(int16_t)gm_u16(sp + 160);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[30].d);
                R(3) = gm_u32(R(13) - 22704);
                NV_R(19, R(19) + R(0));
                R(0) = (R(3) + 0x90000u);
                R(3) = 0;
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                STFS(sp + 84, 0);
                R(3) = wa_wave_sum(GM_PASS, R(15), R(0) + 484, R(17), R(16) - 18136, R(2) - 25152, sp + 84, (int32_t)R(24));
                R(4) = R(3) * 2616;
                for (;;) {
                    R(5) = R(0) + R(3);
                    LFS(3, R(2) - 25152);
                    R(5) = gm_u8(R(5) + 484);
                    if (CMPS(R(5), 0) != 0) {
                        R(5) = (R(15) + 0x10000u);
                        LFS(2, R(17) + 144);
                        R(5) = R(5) + R(4);
                        R(5) = gm_u8(R(5) - 8896);
                        if (CMPU(R(5), 0x1Cu) <= 0) {
                            R(6) = R(16) - 18136;
                            R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                            R(6) = gm_u32(R(6) + R(5));
                            ctx->ctr = R(6);
                            switch (ctx->ctr) {
                            case 0x800ED9F8u:
                                LFS(3, R(17) + 148);
                                break;
                            case 0x800EDA00u:
                                LFS(3, R(17) + 160);
                                break;
                            case 0x800EDA08u:
                                LFS(3, R(17) + 172);
                                break;
                            case 0x800EDA10u:
                                LFS(3, R(17) + 184);
                                break;
                            case 0x800EDA18u:
                                LFS(3, R(17) + 200);
                                LFS(2, R(17) + 196);
                                break;
                            case 0x800EDA24u:
                                LFS(3, R(17) + 216);
                                LFS(2, R(17) + 212);
                                break;
                            case 0x800EDA30u:
                                LFS(3, R(17) + 232);
                                LFS(2, R(17) + 228);
                                break;
                            case 0x800EDA3Cu:
                                LFS(3, R(17) + 248);
                                LFS(2, R(17) + 244);
                                break;
                            case 0x800EDA48u:
                                LFS(3, R(17) + 264);
                                LFS(2, R(17) + 260);
                                break;
                            case 0x800EDA54u:
                                LFS(3, R(17) + 280);
                                LFS(2, R(17) + 276);
                                break;
                            case 0x800EDA60u:
                                LFS(3, R(17) + 296);
                                LFS(2, R(17) + 292);
                                break;
                            case 0x800EDA6Cu:
                                LFS(3, R(17) + 312);
                                LFS(2, R(17) + 308);
                                break;
                            case 0x800EDA78u:
                                LFS(3, R(17) + 328);
                                LFS(2, R(17) + 324);
                                break;
                            case 0x800EDA84u:
                                LFS(3, R(17) + 356);
                                LFS(2, R(17) + 352);
                                break;
                            case 0x800EDA90u:
                                LFS(3, R(17) + 372);
                                LFS(2, R(17) + 368);
                                break;
                            case 0x800EDA9Cu:
                                LFS(3, R(17) + 400);
                                LFS(2, R(17) + 396);
                                break;
                            case 0x800EDAA8u:
                                LFS(3, R(17) + 416);
                                LFS(2, R(17) + 412);
                                break;
                            case 0x800EDAB4u:
                                LFS(3, R(17) + 444);
                                LFS(2, R(17) + 440);
                                break;
                            case 0x800EDAC0u:
                                LFS(3, R(17) + 460);
                                LFS(2, R(17) + 456);
                                break;
                            case 0x800EDACCu:
                                LFS(3, R(17) + 488);
                                LFS(2, R(17) + 484);
                                break;
                            case 0x800EDAD8u:
                                LFS(3, R(17) + 516);
                                LFS(2, R(17) + 512);
                                break;
                            case 0x800EDAE4u:
                                LFS(3, R(17) + 532);
                                LFS(2, R(17) + 528);
                                break;
                            case 0x800EDAF0u:
                                LFS(3, R(17) + 560);
                                LFS(2, R(17) + 556);
                                break;
                            case 0x800EDAFCu:
                                LFS(3, R(17) + 576);
                                LFS(2, R(17) + 572);
                                break;
                            case 0x800EDB08u:
                                LFS(3, R(17) + 604);
                                LFS(2, R(17) + 600);
                                break;
                            case 0x800EDB14u:
                                LFS(3, R(17) + 620);
                                LFS(2, R(17) + 616);
                                break;
                            case 0x800EDB20u:
                                LFS(3, R(17) + 648);
                                LFS(2, R(17) + 644);
                                break;
                            case 0x800EDB2Cu:
                                LFS(3, R(17) + 676);
                                LFS(2, R(17) + 672);
                                break;
                            case 0x800EDB34u:
                                break;
                            default: ppc_call_indirect(ctx, base, ctx->ctr); return;
                            }
                        }
                        R(5) = (R(15) + 0x10000u);
                        R(6) = R(5) + R(4);
                        R(5) = gm_u32(R(6) - 9100);
                        if (CMPS(R(5), 0) != 0) {
                            R(7) = gm_u32(R(6) - 9104);
                            if (CMPS(R(24), R(7)) >= 0) {
                                R(5) = R(7) ^ 0x80000000u;
                                gm_set_u32(sp + 140, R(5));
                                R(5) = R(24) ^ 0x80000000u;
                                { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
                                gm_set_u32(sp + 132, R(5));
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[28].d);
                                { uint32_t ea_ = sp + 128; ctx->f[1].u = ld64(base, ea_); }
                                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[28].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
                                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                                    R(5) = R(24) - R(7);
                                    LFS(0, sp + 84);
                                    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                                    R(5) = R(6) + R(5);
                                    LFS(1, R(5) - 11508);
                                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[1].d);
                                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                                    STFS(sp + 84, 0);
                                }
                            }
                            R(7) = gm_u32(R(6) - 9104);
                            R(5) = R(24) ^ 0x80000000u;
                            gm_set_u32(sp + 132, R(5));
                            R(5) = R(7) ^ 0x80000000u;
                            gm_set_u32(sp + 140, R(5));
                            { uint32_t ea_ = sp + 128; ctx->f[1].u = ld64(base, ea_); }
                            { uint32_t ea_ = sp + 136; ctx->f[0].u = ld64(base, ea_); }
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[28].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[28].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
                            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1)) && CMPS(R(24), R(7)) < 0) {
                                R(6) = (R(15) + 0x10000u);
                                R(5) = R(7) - R(24);
                                R(6) = R(6) + R(4);
                                LFS(0, sp + 84);
                                R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                                R(5) = R(6) + R(5);
                                LFS(1, R(5) - 11508);
                                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[1].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                                STFS(sp + 84, 0);
                            }
                        }
                    }
                    R(3) = R(3) + 1;
                    R(4) = R(4) + 2616;
                    if (CMPS(R(3), 20) < 0) {
                        GM_LOOP();
                        continue;
                    }
                    break;
                }
                R(0) = gm_u32(R(21) - 11524);
                if (CMPS(R(24), R(0)) < 0) {
                    R(5) = R(24);
                    R(3) = R(15) + 64;
                    R(4) = sp + 80;
                    BL(0x800EDC2Cu, hle_fn_8000D0D0);
                }
                if (CMPS(R(24), 0) != 0) {
                    R(3) = R(15) + 64;
                    R(4) = sp + 80;
                    R(6) = R(24) - 1;
                    R(5) = 1;
                    BL(0x800EDC48u, hle_fn_8000D0A0);
                }
                R(3) = gm_u8(R(21) - 11510);
                R(0) = R(3) + 255;
                R(0) = R(0) & 0xFFu;
                if (CMPU(R(0), 0x1u) <= 0) {
                    NV_R(26, 0);
                    for (;;) {
                        R(3) = R(26);
                        BL(0x800EDC68u, hle_getPlayer__9daPyMng_cFi);
                        if (CMPS(R(3), 0) != 0) {
                            LFS(1, R(3) + 172);
                            NV_R(25, R(3));
                            LFS(3, sp + 16);
                            LFS(2, sp + 80);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[29].d);
                            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                            if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 1)) && (ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d + ctx->f[1].d), (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) && (LFS(1, sp + 20), LFS(0, sp + 84), LFS(2, R(3) + 176), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[14].d), (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) && (R(4) = 4, BL(0x800EDCC0u, hle_fn_8004DB40), CMPS(R(3), 0) == 0)) {
                                R(12) = gm_u32(R(25) + 96);
                                R(3) = R(25);
                                R(4) = 0;
                                R(5) = 7;
                                R(12) = gm_u32(R(12) + 1012);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x800EDCE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        }
                        NV_R(26, (R(26) + 1));
                        if (CMPS(R(26), 4) < 0) {
                            GM_LOOP();
                            continue;
                        }
                        break;
                    }
                    LFS(1, sp + 16);
                    LFS(0, sp + 80);
                    R(3) = gm_u32(sp + 168);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
                    LFS(2, R(3) + 56);
                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[2].d), CR_BIT(ctx, 1)) && (LFS(0, R(3) + 64), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)))) {
                        if (CMPS(R(18), 80) < 0) {
                            LFS(1, sp + 20);
                            LFS(0, sp + 84);
                            R(3) = gm_u32(R(13) - 22704);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                            R(0) = (R(3) + 0x90000u);
                            R(3) = R(0) + R(14);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[14].d);
                            STFS(R(3) + -308, 0);
                        }
                        NV_R(18, (R(18) + 1));
                        NV_R(14, (R(14) + 4));
                    }
                }
                NV_R(24, (R(24) + 1));
                continue;
            }
            break;
        }
        R(0) = gm_u32(sp + 164);
        gm_set_u32(R(21) - 11528, R(0));
    }
    R(11) = sp + 256;
}

/* 0x800EDE10: (by use) */
static void wa_800ede10(GM_CTX) {
    I2_FN(0x800EDE10u);
    R(4) = (R(3) + 0x10000u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) - 11510);
    if (CMPS(R(0), 0) == 0) {
        R(5) = gm_u32(R(13) - 22656);
        LFS(0, R(2) - 25112);
        LFS(1, R(5) + 68);
        LFS(3, R(5) + 60);
        LFS(2, R(4) - 11664);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            return;
        }
    }
    R(3) = (R(3) + 0x10000u);
    R(4) = gm_u8(R(3) - 11512);
    R(0) = R(4) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        { uint32_t ea_ = R(3) + -12580; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EDE80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 64);
    R(3) = R(31) + 64;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800EDE94u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800EDEB0: (by use) */
static void wa_800edeb0(GM_CTX) {
    I2_FN(0x800EDEB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 64);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 64;
    { ctx->lr = 0x800EDED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (R(31) + 0x10000u);
    R(4) = gm_u8(R(3) - 11512);
    R(0) = R(4) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        { uint32_t ea_ = R(3) + -12580; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EDF00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x800EDF20: (by use) */
static void wa_800edf20(GM_CTX) {
    I2_FN(0x800EDF20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) + 0);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    BL(0x800EDF44u, hle_fn_80170C50);
    R(4) = 0x80320000u;
    R(3) = R(31);
    R(4) = R(4) - 17892;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x800EDF70: (by use) */
static void wa_800edf70(GM_CTX) {
    I2_FN(0x800EDF70u);
    gptr sp = gm_frame_sp;
    R(5) = 128;
    R(6) = 128;
    R(0) = 0x43300000u;
    NV_R(31, 0x80370000u);
    R(4) = R(31) + 7296;
    R(12) = gm_u32(R(3) + 0);
    gm_set_u32(sp + 48, R(0));
    R(12) = gm_u32(R(12) + 36);
    gm_set_u32(sp + 56, R(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x800EDFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80320000u;
    NV_R(30, (sp + 8));
    R(3) = R(3) - 17904;
    gm_set_u32(sp + 40, R(3));
    R(3) = R(30);
    R(4) = 4;
    R(5) = 4;
    R(6) = 4;
    R(7) = 4;
    BL(0x800EDFF4u, hle_fn_80170670);
    R(4) = 0x80330000u;
    R(3) = R(30);
    R(4) = R(4) - 25576;
    gm_set_u32(sp + 40, R(4));
    R(6) = R(31) + 7296;
    R(5) = 128;
    R(4) = 128;
    BL(0x800EE014u, hle_fn_801707E0);
    NV_R(30, 0);
    for (;;) {
        NV_R(31, 0);
        for (;;) {
            R(4) = R(30);
            R(5) = R(31);
            R(3) = sp + 8;
            R(6) = 15;
            R(7) = 0;
            BL(0x800EE034u, hle_fn_80170830);
            NV_R(31, (R(31) + 1));
            if (CMPU(R(31), 0x80u) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(30, (R(30) + 1));
        if (CMPU(R(30), 0x80u) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    { uint32_t ea_ = R(2) - 25040; ctx->f[29].u = ld64(base, ea_); }
    NV_R(30, 1);
    LFS(30, R(2) - 25048);
    LFS(31, R(2) - 25044);
    for (;;) {
        NV_R(31, R(30) ^ 0x80000000u);
        NV_R(29, 1);
        for (;;) {
            gm_set_u32(sp + 52, R(31));
            R(0) = R(29) ^ 0x80000000u;
            { uint32_t ea_ = sp + 48; ctx->f[0].u = ld64(base, ea_); }
            gm_set_u32(sp + 60, R(31));
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[29].d);
            { uint32_t ea_ = sp + 56; ctx->f[0].u = ld64(base, ea_); }
            gm_set_u32(sp + 52, R(0));
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[29].d);
            gm_set_u32(sp + 60, R(0));
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[30].d);
            { uint32_t ea_ = sp + 48; ctx->f[1].u = ld64(base, ea_); }
            { uint32_t ea_ = sp + 56; ctx->f[0].u = ld64(base, ea_); }
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[30].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[29].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[29].d);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[30].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[30].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(4) = R(30);
                R(5) = R(29);
                R(3) = sp + 8;
                R(6) = 0;
                R(7) = 0;
                BL(0x800EE0D8u, hle_fn_80170830);
            }
            NV_R(29, (R(29) + 1));
            if (CMPU(R(29), 0x7Fu) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(30, (R(30) + 1));
        if (CMPU(R(30), 0x7Fu) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = sp + 8;
    BL(0x800EE0F8u, hle_fn_80170900);
}

/* 0x800EE130: (by use) */
static void ws_800ee130(GM_CTX) {
    I2_FN(0x800EE130u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x800EE158u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800EE170: (by use) */
static void ws_800ee170(GM_CTX) {
    I2_FN(0x800EE170u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 25028);
    R(0) = 0x43300000u;
    { uint32_t ea_ = R(2) - 25040; ctx->f[5].u = ld64(base, ea_); }
    ctx->f[2].u = ctx->f[1].u;
    LFS(0, R(2) - 25032);
    LFS(3, R(2) - 25024);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 68);
    R(3) = R(3) + 20;
    gm_set_u32(sp + 104, R(0));
    { uint32_t a_ = R(4); R(4) = 0x100u - a_; ctx->xer_ca = 0x100u >= a_; }
    R(0) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 108, R(0));
    { uint32_t ea_ = sp + 104; ctx->f[4].u = ld64(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[5].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d / ctx->f[4].d);
    BL(0x800EE1CCu, hle_PSMTXTrans);
    LFS(0, R(2) - 25016);
    ctx->f[1].u = ctx->f[31].u;
    LFS(4, R(2) - 25020);
    R(3) = sp + 56;
    LFS(2, R(31) + 72);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[0].d);
    LFS(3, R(2) - 25024);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d * ctx->f[2].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d / ctx->f[2].d);
    BL(0x800EE1F4u, hle_PSMTXScale);
    R(3) = R(31) + 20;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x800EE204u, hle_PSMTXConcat);
    LFS(1, R(2) - 25012);
    R(3) = sp + 8;
    LFS(3, R(2) - 25024);
    ctx->f[2].u = ctx->f[1].u;
    BL(0x800EE218u, hle_PSMTXTrans);
    R(3) = R(31) + 20;
    R(4) = sp + 8;
    R(5) = R(3);
    BL(0x800EE228u, hle_PSMTXConcat);
}

/* 0x800EE250: (by use) */
static void ws_800ee250(GM_CTX) {
    I2_FN(0x800EE250u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x800EE27Cu, hle_fn_80170CD0), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x800EE28Cu, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x800EE2B0: (by use) */
static void ws_800ee2b0(GM_CTX) {
    I2_FN(0x800EE2B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 2916);
        R(4) = 0x80320000u;
        R(4) = R(4) - 17480;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            NV_R(30, 0);
            NV_R(31, 0);
            for (;;) {
                R(0) = gm_u32(R(28) + 2920);
                if (CMPS(R(30), R(0)) < 0) {
                    GM_LOOP();
                    R(3) = gm_u32(R(28) + 2916);
                    R(3) = gm_u32(R(3) + R(31));
                    BL(0x800EE30Cu, hle_fn_800F1AA0);
                    NV_R(31, (R(31) + 4));
                    NV_R(30, (R(30) + 1));
                    continue;
                }
                break;
            }
            R(3) = gm_u32(R(28) + 2916);
            BL(0x800EE328u, hle___dl__FPv);
        }
        R(3) = gm_u32(R(28) + 3060);
        if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x800EE34Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(4) = 0x800F0000u;
        R(3) = R(28) + 200;
        R(4) = R(4) - 7216;
        R(5) = 72;
        R(6) = 16;
        BL(0x800EE364u, hle___destroy_arr);
        R(3) = R(28) + 156;
        R(4) = (uint32_t)-1;
        BL(0x800EE370u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(28) + 112;
        R(4) = (uint32_t)-1;
        BL(0x800EE37Cu, hle___dt__Q23m3d8anmClr_cFv);
        { uint32_t a_ = R(28); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x800EE38Cu, hle___dt__Q23m3d6banm_cFv);
        }
        R(3) = R(28) + 8;
        R(4) = (uint32_t)-1;
        BL(0x800EE398u, hle___dt__Q23m3d5mdl_cFv);
        if (CMPS(R(29), 0) > 0) {
            R(3) = R(28);
            BL(0x800EE3A8u, hle___dl__FPv);
        }
    }
    R(3) = R(28);
}

/* 0x800EE3D0: (by use) */
static void ws_800ee3d0(GM_CTX) {
    I2_FN(0x800EE3D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x800EE404u, hle___dt__Q23m3d6fanm_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800EE414u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800EE430: (by use) */
static void ws_800ee430(GM_CTX) {
    I2_FN(0x800EE430u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x800EE458u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800EE470: (by use) */
static void ws_800ee470(GM_CTX) {
    R(0) = (uint32_t)-1;
    gm_set_u32(R(3) + 2004, R(4));
    gm_set_u32(R(3) + 2008, R(5));
    gm_set_u32(R(3) + 3052, R(0));
    gm_set_u32(R(3) + 3056, R(0));
    gm_set_u32(R(3) + 3048, R(0));
}

/* 0x800EE490: (by use) */
static void ws_800ee490(GM_CTX) {
    R(4) = gm_u32(R(13) - 21748);
    R(5) = 0x80320000u;
    R(5) = R(5) - 13904;
    R(6) = gm_u32(R(3) + 3060);
    R(0) = gm_u32(R(4) + 13192);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(5) + R(0);
    R(4) = R(3) + 44;
    gm_set_u32(R(6) + 24, R(4));
    R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 44);
    R(0) = R(3) - 1;
    gm_set_u32(R(6) + 4, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 2);
    gm_set_u32(R(6) + 8, R(0));
}

/* 0x800EE4D0: (by use) */
static void ws_800ee4d0(GM_CTX) {
    I2_FN(0x800EE4D0u);
    gptr sp = gm_frame_sp;
    LFS(2, R(7) + 0);
    NV_R(31, 0);
    LFS(1, R(7) + 4);
    NV_R(27, R(3));
    LFS(0, R(7) + 8);
    NV_R(28, R(4));
    STFS(R(3) + 3036, 2);
    NV_R(29, R(5));
    NV_R(30, R(6));
    STFS(R(3) + 3040, 1);
    STFS(R(3) + 3044, 0);
    gm_set_u32(R(3) + 2916, R(31));
    R(3) = 28;
    BL(0x800EE51Cu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80320000u;
        R(4) = R(4) + 5296;
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(3) + 4, R(31));
        gm_set_u32(R(3) + 8, R(31));
        gm_set_u8(R(3) + 12, R(31));
        gm_set_u8(R(3) + 13, R(31));
        gm_set_u8(R(3) + 14, R(31));
        gm_set_u32(R(3) + 24, R(31));
    }
    R(0) = 0;
    gm_set_u32(R(27) + 3060, R(3));
    R(3) = R(27);
    R(4) = R(28);
    gm_set_u32(R(27) + 2000, R(0));
    gm_set_u32(R(27) + 1996, R(0));
    gm_set_u32(R(27) + 1992, R(0));
    BL(0x800EE568u, hle_fn_800EE610);
    R(3) = R(27);
    BL(0x800EE570u, hle_fn_800EFB50);
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(30);
    BL(0x800EE584u, hle_fn_800EE930);
    R(3) = R(27) + 2012;
    R(4) = R(27) + 8;
    BL(0x800EE590u, hle_fn_800FD590);
    R(3) = R(27) + 8;
    R(4) = 0;
    BL(0x800EE59Cu, hle_SetSoftLight_Map__8dGameComFRQ23m3d6bmdl_ci);
    R(0) = gm_u8(R(13) - 21555);
    if (CMPU(R(0), 0x2u) == 0 && (R(0) = gm_u8(R(13) - 21554), CMPU(R(0), 0x1u) == 0)) {
        R(4) = gm_u32(R(13) - 22276);
        R(3) = R(27);
        R(5) = 1;
        R(4) = gm_u8(R(4) + 896);
        BL(0x800EE5C8u, hle_fn_800EEFF0);
    }
    R(3) = R(27);
    R(4) = 0;
    BL(0x800EE5D4u, hle_fn_800F17B0);
    R(0) = (uint32_t)-1;
    gm_set_u32(R(27) + 2940, R(0));
    R(11) = sp + 32;
    R(3) = 1;
    gm_set_u32(R(27) + 2944, R(0));
    gm_set_u32(R(27) + 2948, R(0));
    gm_set_u32(R(27) + 2952, R(0));
    gm_set_u32(R(27) + 2956, R(0));
    gm_set_u32(R(27) + 2960, R(0));
    gm_set_u32(R(27) + 2964, R(0));
}

/* 0x800EE610: (by use) */
static void ws_800ee610(GM_CTX) {
    I2_FN(0x800EE610u);
    gptr sp = gm_frame_sp;
    R(5) = R(13) - 28304;
    NV_R(31, R(4));
    R(4) = 16;
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 2004);
    R(3) = sp + 48;
    R(6) = R(6) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x800EE648u, hle_snprintf);
    R(6) = gm_u32(R(30) + 2004);
    R(3) = sp + 32;
    R(4) = 16;
    R(5) = R(13) - 28304;
    R(6) = R(6) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x800EE664u, hle_snprintf);
    R(3) = gm_u32(R(13) - 22088);
    R(5) = 0x80320000u;
    R(5) = R(5) - 17736;
    R(4) = sp + 48;
    R(3) = R(3) + 4;
    BL(0x800EE67Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 4, R(3));
    R(3) = R(30) + 4;
    R(4) = sp + 32;
    BL(0x800EE68Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(30) + 2008);
        R(0) = 0;
        R(3) = R(30) + 4;
        R(4) = sp + 32;
        R(5) = R(5) + 97;
        gm_set_u8(sp + 37, R(5));
        gm_set_u8(sp + 38, R(0));
        BL(0x800EE6B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    }
    gm_set_u32(sp + 8, R(3));
    R(5) = R(31);
    R(3) = R(30) + 8;
    R(4) = sp + 8;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x800EE6D4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    LFS(1, R(2) - 25008);
    R(3) = R(30);
    LFS(2, R(2) - 25004);
    R(4) = R(31);
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x800EE6F0u, hle_fn_800F1390);
    LFS(1, R(2) - 25008);
    R(3) = R(30);
    LFS(2, R(2) - 25004);
    R(4) = R(31);
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x800EE70Cu, hle_fn_800F11F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(30) + 3048, R(3));
    R(4) = R(3);
    if (!(CR_BIT(ctx, 0))) {
        R(5) = gm_u32(R(13) - 28420);
        R(3) = R(30);
        BL(0x800EE728u, hle_fn_800EE850);
    }
    LFS(1, R(2) - 25008);
    R(3) = R(30);
    LFS(2, R(2) - 25004);
    R(4) = R(31);
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x800EE744u, hle_fn_800F1550);
    R(0) = gm_u32(R(30) + 2004);
    if (CMPS(R(0), 4) != 0 && CMPS(R(0), 3) != 0 && (CMPS(R(0), 2) != 0 || (R(0) = gm_u32(R(30) + 2008), CMPS(R(0), 0) != 0))) {
        R(0) = (uint32_t)-1;
        gm_set_u32(R(30) + 3048, R(0));
    }
    R(3) = sp + 16;
    R(6) = sp + 32;
    R(4) = 16;
    R(5) = R(13) - 28296;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x800EE78Cu, hle_snprintf);
    R(0) = gm_u32(R(30) + 3048);
    if (CMPS(R(0), 0) < 0) {
        LFS(1, R(2) - 25008);
        R(3) = R(30);
        LFS(2, R(2) - 25004);
        R(4) = R(31);
        R(5) = sp + 16;
        R(6) = 0;
        BL(0x800EE7B4u, hle_fn_800F11F0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 3048, R(3));
        R(4) = R(3);
        if (!(CR_BIT(ctx, 0))) {
            R(5) = gm_u32(R(13) - 28408);
            R(3) = R(30);
            BL(0x800EE7D0u, hle_fn_800EE850);
        }
    }
    R(0) = gm_u32(R(30) + 3052);
    if (CMPS(R(0), 0) < 0) {
        LFS(1, R(2) - 25008);
        R(3) = R(30);
        LFS(2, R(2) - 25004);
        R(4) = R(31);
        R(5) = sp + 16;
        R(6) = 0;
        BL(0x800EE7F8u, hle_fn_800F1550);
        gm_set_u32(R(30) + 3052, R(3));
    }
    R(0) = gm_u32(R(30) + 3056);
    if (CMPS(R(0), 0) < 0) {
        LFS(1, R(2) - 25008);
        R(3) = R(30);
        LFS(2, R(2) - 25004);
        R(4) = R(31);
        R(5) = sp + 16;
        R(6) = 0;
        BL(0x800EE824u, hle_fn_800F1390);
        gm_set_u32(R(30) + 3056, R(3));
    }
    R(3) = R(30);
    BL(0x800EE830u, hle_fn_800F1850);
}

/* 0x800EE850: (by use) */
static void ws_800ee850(GM_CTX) {
    I2_FN(0x800EE850u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    gm_set_u32(R(3) + 3032, R(0));
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(3) = R(3) + 8;
    BL(0x800EE880u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, (uint32_t)-1);
    NV_R(31, 0);
    for (;;) {
        R(3) = sp + 8;
        BL(0x800EE8DCu, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) < 0) {
            GM_LOOP();
            R(4) = R(31);
            R(3) = sp + 8;
            BL(0x800EE89Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            R(0) = gm_u32(R(3) + 8);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(3) + R(0);
            } else {
                R(3) = 0;
            }
            R(4) = R(29);
            R(5) = 5;
            BL(0x800EE8C0u, hle_strncmp);
            if (CMPS(R(3), 0) == 0) {
                NV_R(30, R(31));
                break;
            } else {
                NV_R(31, (R(31) + 1));
                continue;
            }
        }
        break;
    }
    if (CMPS(R(30), 0) >= 0) {
        R(0) = (uint32_t)((int32_t)R(28) * 72);
        R(3) = R(27) + R(0);
        NV_R(31, (R(3) + 216));
        R(3) = R(31);
        BL(0x800EE900u, hle_releaseAnim__8dsChrLibFPQ23m3d8anmChr_c);
        R(4) = R(31);
        R(5) = R(30);
        R(3) = R(27) + 8;
        R(6) = 1;
        BL(0x800EE914u, hle_fn_800DFA40);
    }
    R(11) = sp + 48;
}

/* 0x800EE930: (by use) */
static void ws_800ee930(GM_CTX) {
    I2_FN(0x800EE930u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x800EE960u, hle_fn_800EEAE0);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    R(6) = R(31);
    BL(0x800EE974u, hle_fn_800EE9B0);
    R(3) = R(28);
    R(4) = R(29);
    BL(0x800EE980u, hle_fn_800EEE70);
    R(3) = R(28);
    R(4) = R(29);
    BL(0x800EE98Cu, hle_fn_800EF770);
}

/* 0x800EE9B0: (by use) */
static void ws_800ee9b0(GM_CTX) {
    I2_FN(0x800EE9B0u);
    gptr sp = gm_frame_sp;
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(31, 0);
    R(3) = R(3) + 8;
    BL(0x800EE9E0u, hle_fn_80168400);
    NV_R(29, 0);
    for (;;) {
        if (CMPS(R(29), R(27)) < 0) {
            GM_LOOP();
            NV_R(28, gm_u32(R(26) + R(31)));
            R(3) = R(24);
            R(4) = R(28);
            BL(0x800EE9F8u, hle_fn_800F0E20);
            if (CMPS(R(3), 0) != 0) {
                NV_R(31, (R(31) + 4));
            } else {
                R(4) = R(28);
                R(3) = R(24) + 4;
                BL(0x800EEA14u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                LFS(1, R(2) - 25004);
                R(3) = R(24);
                R(4) = R(25);
                R(5) = R(28);
                ctx->f[2].u = ctx->f[1].u;
                R(6) = 1;
                BL(0x800EEA30u, hle_fn_800F11F0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(30, R(3));
                if (!(CR_BIT(ctx, 0))) {
                    R(3) = R(24) + 8;
                    BL(0x800EEA44u, hle_fn_80168400);
                    gm_set_u32(sp + 8, R(3));
                    R(4) = R(28);
                    R(3) = sp + 8;
                    BL(0x800EEA54u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
                    R(0) = (uint32_t)((int32_t)R(30) * 72);
                    R(3) = R(24) + R(0);
                    NV_R(30, (R(3) + 216));
                    R(3) = R(30);
                    BL(0x800EEA68u, hle_releaseAnim__8dsChrLibFPQ23m3d8anmChr_c);
                    R(4) = R(30);
                    R(5) = R(28);
                    R(3) = R(24) + 8;
                    R(6) = 1;
                    BL(0x800EEA7Cu, hle_fn_800DF990);
                }
                LFS(1, R(2) - 25004);
                R(3) = R(24);
                R(4) = R(25);
                R(5) = R(28);
                ctx->f[2].u = ctx->f[1].u;
                R(6) = 1;
                BL(0x800EEA98u, hle_fn_800F1550);
                LFS(1, R(2) - 25004);
                R(3) = R(24);
                R(4) = R(25);
                R(5) = R(28);
                ctx->f[2].u = ctx->f[1].u;
                R(6) = 1;
                BL(0x800EEAB4u, hle_fn_800F1390);
                NV_R(31, (R(31) + 4));
            }
            NV_R(29, (R(29) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 48;
}

/* 0x800EEAE0: (by use) */
static void ws_800eeae0(GM_CTX) {
    I2_FN(0x800EEAE0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    NV_R(30, R(4));
    R(3) = R(3) + 8;
    BL(0x800EEB04u, hle_fn_80168400);
    gm_set_u32(sp + 20, R(3));
    R(0) = 0;
    NV_R(31, 0);
    gm_set_u32(R(29) + 2920, R(0));
    for (;;) {
        R(3) = sp + 20;
        BL(0x800EEC70u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) < 0) {
            GM_LOOP();
            R(4) = R(31);
            R(3) = sp + 20;
            BL(0x800EEB24u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            gm_set_u32(sp + 16, R(3));
            R(0) = gm_u32(R(3) + 8);
            if (CMPS(R(0), 0) != 0) {
                NV_R(27, R(3) + R(0));
            } else {
                NV_R(27, 0);
            }
            R(3) = R(27);
            BL(0x800EEB48u, strlen_802DC69C);
            R(4) = gm_u32(R(13) - 28432);
            NV_R(28, R(3));
            R(3) = R(27);
            R(5) = 4;
            BL(0x800EEB5Cu, hle_strncmp);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(29) + 2920);
                R(0) = R(3) + 1;
                gm_set_u32(R(29) + 2920, R(0));
            } else {
                if (CMPS(R(28), 9) == 0 && (R(0) = gm_u8(R(27) + 0), CMPS(R(0), 82) == 0) && ((R(0) = gm_u8(R(27) + 1), R(0) = (uint32_t)(int8_t)R(0), CMPS(R(0), 87) == 0) || CMPS(R(0), 70) == 0)) {
                    R(0) = gm_u8(R(27) + 5);
                    R(0) = (uint32_t)(int8_t)R(0);
                    if (CMPS(R(0), 87) == 0 || CMPS(R(0), 70) == 0) {
                        R(3) = sp + 16;
                        BL(0x800EEBC0u, hle_fn_800DFD20);
                        NV_R(28, R(3));
                        NV_R(26, 1);
                        NV_R(25, 0);
                        for (;;) {
                            if (CMPS(R(25), R(28)) < 0) {
                                GM_LOOP();
                                R(4) = R(25);
                                R(3) = sp + 16;
                                BL(0x800EEBDCu, hle_fn_800DFDD0);
                                R(0) = gm_u32(R(3) + 8);
                                if (CMPS(R(0), 0) != 0) {
                                    R(3) = R(3) + R(0);
                                } else {
                                    R(3) = 0;
                                }
                                R(4) = gm_u32(R(13) - 28432);
                                R(5) = 4;
                                BL(0x800EEC00u, hle_strncmp);
                                if (CMPS(R(3), 0) == 0) {
                                    NV_R(26, 0);
                                }
                                NV_R(25, (R(25) + 1));
                                continue;
                            }
                            break;
                        }
                        if (CMPS(R(26), 0) != 0) {
                            R(4) = R(27);
                            R(3) = R(29) + 4;
                            BL(0x800EEC2Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
                            if (CMPS(R(3), 0) != 0 || (R(4) = R(27), R(3) = R(29) + 4, BL(0x800EEC50u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc), CMPS(R(3), 0) != 0)) {
                                R(3) = gm_u32(R(29) + 2920);
                                R(0) = R(3) + 1;
                                gm_set_u32(R(29) + 2920, R(0));
                            }
                        }
                    }
                }
            }
            NV_R(31, (R(31) + 1));
            continue;
        }
        break;
    }
    R(0) = gm_u32(R(29) + 2920);
    NV_R(28, 0);
    if (CMPS(R(0), 0) > 0) {
        R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        BL(0x800EEC90u, hle___nwa__FUl);
        gm_set_u32(R(29) + 2916, R(3));
        R(6) = 0;
        R(5) = 0;
        R(4) = 0;
        for (;;) {
            R(0) = gm_u32(R(29) + 2920);
            if (CMPS(R(6), R(0)) < 0) {
                GM_LOOP();
                R(3) = gm_u32(R(29) + 2916);
                R(6) = R(6) + 1;
                gm_set_u32(R(3) + R(5), R(4));
                R(5) = R(5) + 4;
                continue;
            }
            break;
        }
        NV_R(31, 0);
        for (;;) {
            R(3) = sp + 20;
            BL(0x800EEE50u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
            if (CMPU(R(31), R(3)) < 0) {
                GM_LOOP();
                R(4) = R(31);
                R(3) = sp + 20;
                BL(0x800EECD8u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
                gm_set_u32(sp + 12, R(3));
                R(0) = gm_u32(R(3) + 8);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(27, R(3) + R(0));
                } else {
                    NV_R(27, 0);
                }
                R(4) = gm_u32(R(13) - 28432);
                R(3) = R(27);
                R(5) = 4;
                BL(0x800EED04u, hle_strncmp);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(sp + 12);
                    R(0) = gm_u32(R(3) + 92);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = R(3) + R(0);
                    } else {
                        R(4) = 0;
                    }
                    R(0) = gm_u32(R(4) + 8);
                    R(3) = R(29);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = R(4) + R(0);
                    } else {
                        R(4) = 0;
                    }
                    BL(0x800EED48u, hle_fn_800F0E20);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = gm_u32(sp + 12);
                        R(0) = gm_u32(R(3) + 92);
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = R(3) + R(0);
                        } else {
                            R(0) = 0;
                        }
                        gm_set_u32(sp + 8, R(0));
                        R(3) = R(29);
                        R(5) = R(30);
                        R(4) = sp + 8;
                        BL(0x800EED80u, hle_fn_800F1A00);
                        R(4) = gm_u32(R(29) + 2916);
                        gm_set_u32(R(4) + R(28), R(3));
                        NV_R(28, (R(28) + 4));
                    }
                } else {
                    R(0) = gm_u8(R(27) + 0);
                    if (CMPS(R(0), 82) == 0 && ((R(0) = gm_u8(R(27) + 1), R(0) = (uint32_t)(int8_t)R(0), CMPS(R(0), 87) == 0) || CMPS(R(0), 70) == 0)) {
                        R(0) = gm_u8(R(27) + 5);
                        R(0) = (uint32_t)(int8_t)R(0);
                        if ((CMPS(R(0), 87) == 0 || CMPS(R(0), 70) == 0) && (R(3) = R(29), R(4) = R(27), BL(0x800EEDD8u, hle_fn_800F0E20), CMPS(R(3), 0) == 0)) {
                            R(4) = R(27);
                            R(3) = R(29) + 4;
                            BL(0x800EEDECu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = R(29);
                                R(5) = R(30);
                                R(4) = sp + 12;
                                BL(0x800EEE04u, hle_fn_800F1A00);
                                R(4) = gm_u32(R(29) + 2916);
                                gm_set_u32(R(4) + R(28), R(3));
                                NV_R(28, (R(28) + 4));
                            } else {
                                R(4) = R(27);
                                R(3) = R(29) + 4;
                                BL(0x800EEE20u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
                                if (CMPS(R(3), 0) != 0) {
                                    R(3) = R(29);
                                    R(5) = R(30);
                                    R(4) = sp + 12;
                                    BL(0x800EEE38u, hle_fn_800F1A00);
                                    R(4) = gm_u32(R(29) + 2916);
                                    gm_set_u32(R(4) + R(28), R(3));
                                    NV_R(28, (R(28) + 4));
                                }
                            }
                        }
                    }
                }
                NV_R(31, (R(31) + 1));
                continue;
            }
            break;
        }
    }
    R(11) = sp + 64;
}

/* 0x800EEE70: (by use) */
static void ws_800eee70(GM_CTX) {
    R(0) = gm_u32(R(3) + 2004);
    if (CMPS(R(0), 2) == 0) {
        hle_fn_800EEE90(ctx, base);
    }
}

/* 0x800EEE90: (by use) */
static void ws_800eee90(GM_CTX) {
    I2_FN(0x800EEE90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u32(R(3) + 2008);
    NV_R(31, R(3));
    NV_R(24, R(4));
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(2) - 25000; ctx->f[31].u = ld64(base, ea_); }
        NV_R(25, 0);
        NV_R(29, (R(13) - 21872));
        NV_R(28, (R(13) - 28288));
        NV_R(27, (R(13) - 28272));
        NV_R(30, 0x43300000u);
        for (;;) {
            R(0) = gm_u32(R(29) + 0);
            R(3) = R(31);
            gm_set_u32(sp + 8, R(30));
            R(4) = R(24);
            R(0) = R(0) ^ 0x80000000u;
            R(5) = gm_u32(R(28) + 0);
            gm_set_u32(sp + 12, R(0));
            R(6) = 1;
            LFS(1, R(2) - 25004);
            { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[31].d);
            BL(0x800EEF08u, hle_fn_800F11F0);
            R(0) = (uint32_t)((int32_t)R(3) * 72);
            R(3) = R(31) + R(0);
            NV_R(26, (R(3) + 216));
            R(3) = R(26);
            BL(0x800EEF1Cu, hle_releaseAnim__8dsChrLibFPQ23m3d8anmChr_c);
            R(5) = gm_u32(R(27) + 0);
            R(4) = R(26);
            R(3) = R(31) + 8;
            R(6) = 1;
            BL(0x800EEF30u, hle_fn_800DF990);
            R(0) = gm_u32(R(29) + 0);
            R(3) = R(31);
            gm_set_u32(sp + 16, R(30));
            R(4) = R(24);
            R(0) = R(0) ^ 0x80000000u;
            R(5) = gm_u32(R(28) + 0);
            gm_set_u32(sp + 20, R(0));
            R(6) = 1;
            LFS(1, R(2) - 25004);
            { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[31].d);
            BL(0x800EEF60u, hle_fn_800F1550);
            NV_R(25, (R(25) + 1));
            NV_R(28, (R(28) + 4));
            cr_cmp_u(ctx, 0, R(25), 0x2u);
            NV_R(27, (R(27) + 4));
            NV_R(29, (R(29) + 4));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        LFS(1, R(2) - 25004);
        R(3) = R(31);
        R(5) = gm_u32(R(13) - 28256);
        R(4) = R(24);
        ctx->f[2].u = ctx->f[1].u;
        R(6) = 1;
        BL(0x800EEF94u, hle_fn_800F11F0);
        R(0) = (uint32_t)((int32_t)R(3) * 72);
        R(3) = R(31) + R(0);
        NV_R(26, (R(3) + 216));
        R(3) = R(26);
        BL(0x800EEFA8u, hle_releaseAnim__8dsChrLibFPQ23m3d8anmChr_c);
        R(5) = gm_u32(R(13) - 28256);
        R(4) = R(26);
        R(3) = R(31) + 8;
        R(6) = 0;
        BL(0x800EEFBCu, hle_fn_800DF990);
        R(4) = R(26);
        R(3) = R(31) + 8;
        R(5) = R(13) - 28252;
        R(6) = 0;
        BL(0x800EEFD0u, hle_fn_800DF990);
    }
    R(11) = sp + 64;
}

/* 0x800EEFF0: (by use) */
static void ws_800eeff0(GM_CTX) {
    I2_FN(0x800EEFF0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 2004);
    R(6) = cntlzw(R(4));
    NV_R(27, rotl32(R(6), 27) & 0x7FFFFFFu);
    NV_R(29, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    NV_R(28, R(3));
    NV_R(30, R(5));
    { uint32_t a_ = R(27); R(4) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
    if (CR_BIT(ctx, 2) && (R(0) = gm_u32(R(3) + 2008), CMPS(R(0), 1) == 0)) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        NV_R(26, (R(13) - 28272));
        R(4) = gm_u32(R(26) + R(0));
        R(5) = 0;
        R(6) = 1;
        R(3) = R(3) + 8;
        BL(0x800EF050u, hle_fn_800DFE60);
        NV_R(31, rotl32(R(27), 2) & 0xFFFFFFFCu);
        R(3) = R(28) + 8;
        R(4) = gm_u32(R(26) + R(31));
        R(5) = 1;
        R(6) = 1;
        BL(0x800EF068u, hle_fn_800DFE60);
        NV_R(27, (R(13) - 28288));
        LFS(1, R(2) - 25008);
        R(4) = gm_u32(R(27) + R(31));
        R(3) = R(28);
        LFS(2, R(2) - 24992);
        BL(0x800EF080u, hle_fn_800F0630);
        R(4) = gm_u32(R(13) - 28256);
        NV_R(26, R(3));
        LFS(1, R(2) - 25008);
        R(3) = R(28);
        LFS(2, R(2) - 24992);
        BL(0x800EF098u, hle_fn_800F0630);
        R(4) = gm_u32(R(27) + R(31));
        NV_R(27, R(3));
        LFS(1, R(2) - 25008);
        R(3) = R(28);
        LFS(2, R(2) - 25004);
        BL(0x800EF0B0u, hle_fn_800F09E0);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        NV_R(31, R(3));
        if (!(CR_BIT(ctx, 0))) {
            R(0) = (uint32_t)((int32_t)R(26) * 72);
            LFS(1, R(2) - 25004);
            R(3) = R(28) + R(0);
            NV_R(25, (R(3) + 216));
            R(3) = R(25);
            BL(0x800EF0D4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(2) - 25008);
            R(3) = R(25);
            BL(0x800EF0E0u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(12) = gm_u32(R(25) + 0);
            R(3) = R(25);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x800EF0F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        if (CMPS(R(27), 0) >= 0) {
            R(0) = (uint32_t)((int32_t)R(27) * 72);
            LFS(1, R(2) - 25004);
            R(3) = R(28) + R(0);
            NV_R(25, (R(3) + 216));
            R(3) = R(25);
            BL(0x800EF114u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(2) - 25008);
            R(3) = R(25);
            BL(0x800EF120u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(12) = gm_u32(R(25) + 0);
            R(3) = R(25);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x800EF134u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        if (CMPS(R(30), 0) != 0) {
            if (CMPS(R(26), 0) >= 0) {
                R(0) = (uint32_t)((int32_t)R(26) * 72);
                LFS(0, R(2) - 25008);
                R(3) = R(28) + R(0);
                LFS(1, R(3) + 256);
                NV_R(25, (R(3) + 216));
                R(3) = R(25);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                BL(0x800EF164u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                LFS(1, R(2) - 25004);
                R(3) = R(25);
                BL(0x800EF170u, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
            if (CMPS(R(27), 0) >= 0) {
                R(0) = (uint32_t)((int32_t)R(27) * 72);
                LFS(0, R(2) - 25008);
                R(3) = R(28) + R(0);
                LFS(1, R(3) + 256);
                NV_R(25, (R(3) + 216));
                R(3) = R(25);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                BL(0x800EF198u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                LFS(1, R(2) - 25004);
                R(3) = R(25);
                BL(0x800EF1A4u, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
            if (CMPS(R(31), 0) >= 0) {
                R(4) = R(31);
                R(3) = R(28) + 112;
                BL(0x800EF1B8u, hle_getEntryField28__Q23m3d8anmClrFv);
                LFS(0, R(2) - 25008);
                R(4) = R(31);
                R(3) = R(28) + 112;
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                BL(0x800EF1CCu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
                LFS(1, R(2) - 25004);
                R(4) = R(31);
                R(3) = R(28) + 112;
                BL(0x800EF1DCu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
            }
        }
        if (CMPS(R(30), 0) == 0) {
            if (CMPS(R(29), 0) != 0) {
                R(3) = gm_u32(R(13) - 21508);
                R(5) = R(28) + 3036;
                R(4) = 43;
                R(6) = 1;
                BL(0x800EF200u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            } else {
                R(3) = gm_u32(R(13) - 21508);
                R(5) = R(28) + 3036;
                R(4) = 44;
                R(6) = 1;
                BL(0x800EF218u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x800EF230: (by use) */
static void ws_800ef230(GM_CTX) {
    I2_FN(0x800EF230u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    LFS(31, R(2) - 25008);
    NV_R(25, R(3));
    LFS(30, R(2) - 25004);
    NV_R(27, 1);
    NV_R(26, 0);
    NV_R(30, (R(13) - 28288));
    for (;;) {
        R(4) = gm_u32(R(30) + 0);
        R(3) = R(25);
        BL(0x800EF280u, hle_fn_800F0510);
        NV_R(28, (uint32_t)((int32_t)R(3) * 72));
        NV_R(31, 1);
        R(3) = R(25) + R(28);
        NV_R(29, (R(3) + 216));
        R(3) = R(29);
        BL(0x800EF298u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        if ((cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[1].d), !CR_BIT(ctx, 2)) && (R(4) = R(25) + R(28), R(3) = R(29), LFS(29, R(4) + 256), BL(0x800EF2B0u, hle_getCurrentFrame__Q23m3d6banm_cFv), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d - ctx->f[31].d), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2)))) {
            NV_R(31, 0);
        }
        R(5) = R(27) &R(31);
        R(4) = gm_u32(R(30) + 0);
        R(0) = (uint32_t)-(int32_t)R(5);
        R(3) = R(25);
        R(0) = R(0) | R(5);
        NV_R(31, rotl32(R(0), 1) & 0x1u);
        BL(0x800EF2DCu, hle_fn_800F0AD0);
        R(3) = R(31) &R(3);
        NV_R(26, (R(26) + 1));
        R(0) = (uint32_t)-(int32_t)R(3);
        NV_R(30, (R(30) + 4));
        R(0) = R(0) | R(3);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 2);
        NV_R(27, rotl32(R(0), 1) & 0x1u);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    if (CMPS(R(27), 0) != 0) {
        R(4) = gm_u32(R(13) - 28288);
        R(3) = R(25);
        LFS(1, R(2) - 25004);
        LFS(2, R(2) - 24992);
        BL(0x800EF318u, hle_fn_800F0630);
        R(3) = R(13) - 28288;
        LFS(1, R(2) - 25004);
        R(4) = gm_u32(R(3) + 4);
        R(3) = R(25);
        LFS(2, R(2) - 24992);
        BL(0x800EF330u, hle_fn_800F0630);
    }
    R(3) = R(27);
    R(11) = sp + 48;
}

/* 0x800EF370: (by use) */
static void ws_800ef370(GM_CTX) {
    I2_FN(0x800EF370u);
    gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(13) - 28232);
    LFS(1, R(2) - 25008);
    NV_R(31, R(3));
    LFS(2, R(2) - 24992);
    BL(0x800EF394u, hle_fn_800F0630);
    R(5) = 0x80320000u;
    R(3) = sp + 8;
    R(4) = R(31) + 8;
    R(5) = R(5) - 17696;
    BL(0x800EF3A8u, hle_fn_800FC4F0);
    LFS(0, sp + 8);
    R(4) = 59;
    STFS(R(31) + 2928, 0);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    LFS(0, sp + 12);
    R(8) = 1;
    STFS(R(31) + 2932, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 2936, 0);
    R(3) = gm_u32(R(13) - 21508);
    BL(0x800EF3DCu, hle_playSound__14dWmSeManager_cFiiRC7mVec3_cii);
    gm_set_u32(R(31) + 2964, R(3));
    R(5) = R(31) + 3036;
    R(4) = 116;
    R(6) = 1;
    R(3) = gm_u32(R(13) - 21508);
    BL(0x800EF3F4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
    R(3) = gm_u32(R(13) - 21524);
    R(5) = R(31) + 2928;
    R(4) = 44;
    R(6) = 0;
    R(7) = 0;
    BL(0x800EF40Cu, hle_fn_80103420);
    gm_set_u32(R(31) + 2940, R(3));
}

/* 0x800EF430: (by use) */
static void ws_800ef430(GM_CTX) {
    I2_FN(0x800EF430u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x802F0000u);
    NV_R(26, R(3));
    NV_R(28, (R(28) + 13088));
    NV_R(27, 0);
    NV_R(31, 0x80320000u);
    NV_R(29, 0x80320000u);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(26) + 2924);
        LFS(1, R(28) + 0);
        R(0) = (uint32_t)((int32_t)R(0) * 72);
        R(3) = R(26) + R(0);
        R(3) = R(3) + 216;
        BL(0x800EF478u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(6) = R(27);
            R(3) = sp + 8;
            R(5) = R(29) - 17684;
            R(4) = 9;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x800EF498u, hle_snprintf);
            gm_set_u8(sp + 16, R(30));
            R(5) = R(26) + 8;
            R(3) = gm_u32(R(13) - 21524);
            R(6) = sp + 8;
            R(4) = 43;
            R(7) = 0;
            R(8) = 0;
            BL(0x800EF4B8u, hle_fn_80103310);
            if (CMPS(R(27), 14) == 0) {
                R(3) = gm_u32(R(13) - 21728);
                BL(0x800EF4C8u, hle_fn_80101070);
                R(3) = gm_u32(R(13) - 21508);
                R(5) = R(26) + 8;
                R(6) = R(31) - 17672;
                R(4) = 57;
                R(7) = 1;
                BL(0x800EF4E0u, hle_fn_801051D0);
            } else {
                R(3) = gm_u32(R(13) - 21508);
                R(5) = R(26) + 8;
                R(6) = sp + 8;
                R(4) = 56;
                R(7) = 1;
                BL(0x800EF4FCu, hle_fn_801051D0);
                R(3) = gm_u32(R(13) - 21728);
                BL(0x800EF504u, hle_fn_80101080);
            }
        }
        NV_R(27, (R(27) + 1));
        NV_R(28, (R(28) + 4));
        if (CMPS(R(27), 15) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(0) = gm_u32(R(26) + 2924);
    R(0) = (uint32_t)((int32_t)R(0) * 72);
    R(3) = R(26) + R(0);
    R(3) = R(3) + 216;
    BL(0x800EF528u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(13) - 21524);
        R(4) = gm_u32(R(26) + 2940);
        BL(0x800EF53Cu, hle_endEffect__18dWmEffectManager_cFi);
        R(3) = gm_u32(R(13) - 21508);
        R(4) = gm_u32(R(26) + 2964);
        BL(0x800EF548u, hle_endSound__14dWmSeManager_cFi);
    }
    R(3) = R(26);
    BL(0x800EF550u, hle_fn_800F0730);
    R(0) = cntlzw(R(3));
    R(11) = sp + 48;
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x800EF570: (by use) */
static void ws_800ef570(GM_CTX) {
    I2_FN(0x800EF570u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80320000u;
    NV_R(25, R(3));
    NV_R(29, rotl32(R(5), 2) & 0xFFFFFFFCu);
    NV_R(26, R(4));
    R(7) = R(7) - 17656;
    NV_R(27, R(6));
    NV_R(28, gm_u32(R(7) + R(29)));
    R(3) = R(3) + 8;
    BL(0x800EF5A8u, hle_fn_80168400);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, 0);
    NV_R(31, gm_u32(R(25) + 12));
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 28688;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EF5E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    R(4) = R(28);
    R(3) = sp + 24;
    BL(0x800EF608u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(5) = gm_u32(R(3) + 12);
    R(4) = R(31);
    R(3) = sp + 28;
    BL(0x800EF618u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 28;
    R(4) = 0;
    BL(0x800EF624u, hle_GetResMatTevColor__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
    R(0) = (uint32_t)-(int32_t)R(26);
    R(4) = 0;
    gm_set_u32(sp + 12, R(4));
    R(0) = R(0) | R(26);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    R(5) = sp + 16;
    gm_set_u8(sp + 15, R(0));
    R(4) = 1;
    R(0) = gm_u32(sp + 12);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 20;
    gm_set_u32(sp + 16, R(0));
    BL(0x800EF658u, hle_GXSetTevColor__Q34nw4r3g3d14ResMatTevColorF11_GXTevRegID8_GXColor);
    if (CMPS(R(27), 0) != 0) {
        if (CMPS(R(26), 0) != 0) {
            R(4) = 0x80320000u;
            R(3) = gm_u32(R(13) - 21524);
            R(4) = R(4) - 17632;
            R(5) = R(25) + 8;
            R(6) = gm_u32(R(4) + R(29));
            R(4) = 18;
            R(7) = 0;
            R(8) = 0;
            BL(0x800EF68Cu, hle_fn_80103410);
            R(4) = R(25) + R(29);
            gm_set_u32(R(4) + 2940, R(3));
        } else {
            NV_R(31, R(25) + R(29));
            R(4) = gm_u32(R(31) + 2940);
            if (CMPS(R(4), 0) >= 0) {
                R(3) = gm_u32(R(13) - 21524);
                BL(0x800EF6B0u, hle_endEffect__18dWmEffectManager_cFi);
                R(0) = (uint32_t)-1;
                gm_set_u32(R(31) + 2940, R(0));
            } else {
                R(4) = 0x80320000u;
                R(3) = gm_u32(R(13) - 21524);
                R(4) = R(4) - 17632;
                R(5) = R(25) + 8;
                R(6) = gm_u32(R(4) + R(29));
                R(4) = 18;
                R(7) = 0;
                R(8) = 0;
                BL(0x800EF6E0u, hle_fn_80103410);
                gm_set_u32(R(31) + 2940, R(3));
            }
        }
    }
    R(11) = sp + 112;
}

/* 0x800EF700: (by use) */
static void ws_800ef700(GM_CTX) {
    I2_FN(0x800EF700u);
    NV_R(31, (uint32_t)-1);
    NV_R(30, R(3));
    NV_R(29, 0);
    for (;;) {
        R(4) = gm_u32(R(30) + 2940);
        if (CMPS(R(4), 0) >= 0) {
            R(3) = gm_u32(R(13) - 21524);
            BL(0x800EF738u, hle_endEffect__18dWmEffectManager_cFi);
            gm_set_u32(R(30) + 2940, R(31));
        }
        NV_R(29, (R(29) + 1));
        NV_R(30, (R(30) + 4));
        if (CMPS(R(29), 6) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x800EF770: (by use) */
static void ws_800ef770(GM_CTX) {
    I2_FN(0x800EF770u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(3) + 8;
    BL(0x800EF79Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(29);
    R(3) = R(28) + 72;
    R(4) = sp + 8;
    R(5) = 16;
    R(7) = 0;
    BL(0x800EF7B8u, hle_fn_80165520);
    NV_R(31, (R(28) + 216));
    NV_R(30, 0);
    for (;;) {
        NV_R(29, gm_u32(R(28) + 1996));
        if (CMPS(R(30), R(29)) < 0) {
            GM_LOOP();
            LFS(1, R(2) - 25008);
            R(4) = R(30);
            R(5) = R(31);
            R(3) = R(28) + 72;
            BL(0x800EF7D8u, hle_fn_801656C0);
            NV_R(31, (R(31) + 72));
            NV_R(30, (R(30) + 1));
            continue;
        }
        break;
    }
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 2920);
        if (CMPS(R(30), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(28) + 2916);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0 && (BL(0x800EF80Cu, hle_fn_800F1BE0), CMPS(R(3), 0) != 0)) {
                R(3) = gm_u32(R(28) + 2916);
                R(3) = gm_u32(R(3) + R(31));
                BL(0x800EF820u, hle_fn_800F1BD0);
                LFS(1, R(2) - 25008);
                R(5) = R(3);
                R(4) = R(29);
                R(3) = R(28) + 72;
                BL(0x800EF834u, hle_fn_801656C0);
                NV_R(29, (R(29) + 1));
            }
            NV_R(31, (R(31) + 4));
            NV_R(30, (R(30) + 1));
            continue;
        }
        break;
    }
    R(12) = gm_u32(R(28) + 8);
    R(3) = R(28) + 8;
    R(4) = R(28) + 72;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x800EF864u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800EF890: (by use) */
static void ws_800ef890(GM_CTX) {
    I2_FN(0x800EF890u);
    ctx->f[30].u = ctx->f[2].u;
    ctx->f[29].u = ctx->f[1].u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 112;
    BL(0x800EF8D4u, hle_getEntryField28__Q23m3d8anmClrFv);
    LFS(2, R(2) - 25008);
    LFS(0, R(2) - 25004);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[2].d);
    if ((cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d), !CR_BIT(ctx, 0))) {
        ctx->f[31].u = ctx->f[30].u;
    }
    ctx->f[1].u = ctx->f[29].u;
    R(4) = R(31);
    R(3) = R(30) + 112;
    BL(0x800EF900u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    ctx->f[1].u = ctx->f[31].u;
    R(4) = R(31);
    R(3) = R(30) + 112;
    BL(0x800EF910u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
}

/* 0x800EF940: (by use) */
static void ws_800ef940(GM_CTX) {
    I2_FN(0x800EF940u);
    ctx->f[30].u = ctx->f[2].u;
    ctx->f[29].u = ctx->f[1].u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 156;
    BL(0x800EF984u, hle_getEntryField28__Q23m3d11anmTexSrt_cFi);
    LFS(2, R(2) - 25008);
    LFS(0, R(2) - 25004);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[2].d);
    if ((cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d), !CR_BIT(ctx, 0))) {
        ctx->f[31].u = ctx->f[30].u;
    }
    ctx->f[1].u = ctx->f[29].u;
    R(4) = R(31);
    R(3) = R(30) + 156;
    BL(0x800EF9B0u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    ctx->f[1].u = ctx->f[31].u;
    R(4) = R(31);
    R(3) = R(30) + 156;
    BL(0x800EF9C0u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x800EF9F0: (by use) */
static void ws_800ef9f0(GM_CTX) {
    I2_FN(0x800EF9F0u);
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 112;
    BL(0x800EFA24u, hle_isEntryAnimationDone__Q23m3d8anmClrFv);
    if (CMPS(R(3), 0) == 0 && (R(4) = R(30), R(3) = R(29) + 112, BL(0x800EFA38u, hle_getUpdateRateForEntry__Q23m3d8anmClrFv), LFS(0, R(2) - 25004), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 2)))) {
        R(3) = R(29) + 112;
        R(4) = 0;
        BL(0x800EFA50u, hle_getEntryField28__Q23m3d8anmClrFv);
        LFS(0, R(2) - 25008);
        R(3) = R(29) + 112;
        R(4) = 0;
        ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[0].d);
        BL(0x800EFA64u, hle_getFrameForEntry__Q23m3d8anmClrFv);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 2))) {
            NV_R(31, 1);
        }
    } else {
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x800EFAA0: (by use) */
static void ws_800efaa0(GM_CTX) {
    I2_FN(0x800EFAA0u);
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 156;
    BL(0x800EFAD4u, hle_isEntryAnimationDone__Q23m3d11anmTexSrt_cFi);
    if (CMPS(R(3), 0) == 0 && (R(4) = R(30), R(3) = R(29) + 156, BL(0x800EFAE8u, hle_getUpdateRateForEntry__Q23m3d11anmTexSrt_cFi), LFS(0, R(2) - 25004), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 2)))) {
        R(3) = R(29) + 156;
        R(4) = 0;
        BL(0x800EFB00u, hle_getEntryField28__Q23m3d11anmTexSrt_cFi);
        LFS(0, R(2) - 25008);
        R(3) = R(29) + 156;
        R(4) = 0;
        ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[0].d);
        BL(0x800EFB14u, hle_getFrameForEntry__Q23m3d11anmTexSrt_cFi);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 2))) {
            NV_R(31, 1);
        }
    } else {
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x800EFB50: (by use) */
static void ws_800efb50(GM_CTX) {
    I2_FN(0x800EFB50u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 3060);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x800EFB7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 3060);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + 3048);
        if (CMPS(R(0), 0) >= 0) {
            R(0) = (uint32_t)((int32_t)R(0) * 72);
            R(4) = R(30) + R(0);
            LFS(1, R(4) + 256);
            BL(0x800EFBA8u, hle_getAnmRate__12dWmBgmSync_cFf);
            R(0) = gm_u32(R(30) + 3048);
            R(0) = (uint32_t)((int32_t)R(0) * 72);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 216;
            BL(0x800EFBBCu, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
        NV_R(31, gm_u32(R(30) + 3052));
        if (CMPS(R(31), 0) >= 0) {
            R(4) = R(31);
            R(3) = R(30) + 112;
            BL(0x800EFBD4u, hle_getEntryField28__Q23m3d8anmClrFv);
            R(3) = gm_u32(R(30) + 3060);
            BL(0x800EFBDCu, hle_getAnmRate__12dWmBgmSync_cFf);
            R(4) = R(31);
            R(3) = R(30) + 112;
            BL(0x800EFBE8u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
        }
        NV_R(31, gm_u32(R(30) + 3056));
        if (CMPS(R(31), 0) >= 0) {
            R(4) = R(31);
            R(3) = R(30) + 156;
            BL(0x800EFC00u, hle_getEntryField28__Q23m3d11anmTexSrt_cFi);
            R(3) = gm_u32(R(30) + 3060);
            BL(0x800EFC08u, hle_getAnmRate__12dWmBgmSync_cFf);
            R(4) = R(31);
            R(3) = R(30) + 156;
            BL(0x800EFC14u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        }
    }
    LFS(1, R(30) + 3036);
    R(3) = sp + 8;
    LFS(2, R(30) + 3040);
    LFS(3, R(30) + 3044);
    BL(0x800EFC28u, hle_PSMTXTrans);
    R(3) = R(30) + 8;
    R(4) = sp + 8;
    BL(0x800EFC34u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(1, R(2) - 25008);
    R(3) = R(30) + 8;
    ctx->f[2].u = ctx->f[1].u;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x800EFC48u, hle_setScale__Q23m3d5mdl_cFfff);
    R(3) = R(30) + 8;
    R(4) = 0;
    BL(0x800EFC54u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x800EFC70: (by use) */
static void ws_800efc70(GM_CTX) {
    I2_FN(0x800EFC70u);
    gptr sp = gm_frame_sp;
    NV_R(31, (R(3) + 216));
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, R(28));
    for (;;) {
        R(0) = gm_u32(R(30) + 220);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x800EFCBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, (R(29) + 1));
        NV_R(31, (R(31) + 72));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 16);
        NV_R(30, (R(30) + 72));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    NV_R(31, gm_u32(R(28) + 116));
    NV_R(30, 0);
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 31352;
        gm_set_u32(sp + 12, R(4));
        R(4) = sp + 12;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EFD04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(28) + 112);
        R(3) = R(28) + 112;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EFD3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(R(28) + 160));
    NV_R(30, 0);
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 31144;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EFD70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(28) + 156);
        R(3) = R(28) + 156;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EFDA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(29, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 2920);
        if (CMPS(R(29), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(28) + 2916);
            R(3) = gm_u32(R(3) + R(30));
            BL(0x800EFDC0u, hle_fn_800F1B70);
            NV_R(30, (R(30) + 4));
            NV_R(29, (R(29) + 1));
            continue;
        }
        break;
    }
    R(12) = gm_u32(R(28) + 8);
    R(3) = R(28) + 8;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x800EFDE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800EFE10: (by use) */
static void ws_800efe10(GM_CTX) {
    { uint32_t ea_ = R(3) + 8; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800EFE20: (by use) */
static void ws_800efe20(GM_CTX) {
    I2_FN(0x800EFE20u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 8;
    NV_R(31, R(3));
    BL(0x800EFE3Cu, hle_fn_800FB4B0);
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x800EFE48u, hle_fn_800EFE60);
}

/* 0x800EFE60: (by use) */
static void ws_800efe60(GM_CTX) {
    I2_FN(0x800EFE60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    NV_R(29, R(4));
    BL(0x800EFE88u, hle_fn_80168400);
    gm_set_u32(sp + 12, R(3));
    NV_R(30, 0);
    NV_R(31, gm_u32(R(31) + 12));
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 28688;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EFEC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    R(4) = R(29);
    R(3) = sp + 12;
    BL(0x800EFEE8u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(5) = gm_u32(R(3) + 12);
    R(4) = R(31);
    R(3) = sp + 16;
    BL(0x800EFEF8u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x800EFF04u, hle_fn_8025C470);
    LFS(1, R(3) + 24);
}

/* 0x800EFF30: (by use) */
static void ws_800eff30(GM_CTX) {
    I2_FN(0x800EFF30u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    NV_R(29, R(4));
    BL(0x800EFF60u, hle_fn_80168400);
    gm_set_u32(sp + 12, R(3));
    NV_R(30, 0);
    NV_R(31, gm_u32(R(31) + 12));
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 28688;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x800EFF98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    R(4) = R(29);
    R(3) = sp + 12;
    BL(0x800EFFC0u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(5) = gm_u32(R(3) + 12);
    R(4) = R(31);
    R(3) = sp + 16;
    BL(0x800EFFD0u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x800EFFDCu, hle_fn_8025C470);
    R(0) = gm_u32(R(3) + 0);
    R(0) = R(0) & 0xFFFFFFF7u;
    gm_set_u32(R(3) + 0, R(0));
    STFS(R(3) + 24, 31);
}

/* 0x800F0010: (by use) */
static void ws_800f0010(GM_CTX) {
    I2_FN(0x800F0010u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800F003Cu, hle_fn_800EFE60);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d + ctx->f[31].d);
    LFS(0, R(2) - 24988);
    if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
        ctx->f[31].u = ctx->f[0].u;
    }
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30);
    R(4) = R(31);
    BL(0x800F0060u, hle_fn_800EFF30);
    LFS(0, R(2) - 24988);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x800F0090: (by use) */
static void ws_800f0090(GM_CTX) {
    I2_FN(0x800F0090u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(27, R(3));
    ctx->f[31].u = ctx->f[2].u;
    NV_R(28, R(4));
    NV_R(30, (uint32_t)-1);
    NV_R(29, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(27) + 2920);
        if (CMPS(R(29), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(27) + 2916);
            R(4) = R(28);
            R(3) = gm_u32(R(3) + R(31));
            BL(0x800F00DCu, hle_fn_800F1B90);
            if (CMPS(R(3), 0) != 0) {
                NV_R(30, R(29));
                break;
            } else {
                NV_R(31, (R(31) + 4));
                NV_R(29, (R(29) + 1));
                continue;
            }
        }
        break;
    }
    if (CMPS(R(30), 0) >= 0 && (R(3) = gm_u32(R(27) + 2916), NV_R(31, rotl32(R(30), 2) & 0xFFFFFFFCu), R(4) = R(27), R(3) = gm_u32(R(3) + R(31)), BL(0x800F011Cu, hle_fn_800F1B80), CMPS(R(3), 0) != 0)) {
        R(3) = gm_u32(R(27) + 2916);
        ctx->f[1].u = ctx->f[30].u;
        ctx->f[2].u = ctx->f[31].u;
        R(4) = R(27);
        R(3) = gm_u32(R(3) + R(31));
        BL(0x800F013Cu, hle_fn_800F1B60);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
    R(11) = sp + 32;
}

/* 0x800F0170: (by use) */
static void ws_800f0170(GM_CTX) {
    I2_FN(0x800F0170u);
    BL(0x800F0180u, hle_fn_800EFE60);
    LFS(0, R(2) - 25004);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x800F01B0: (by use) */
static void ws_800f01b0(GM_CTX) {
    I2_FN(0x800F01B0u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(27, R(3));
    NV_R(28, R(4));
    R(5) = sp + 12;
    NV_R(30, 1);
    BL(0x800F01E0u, hle_fn_800FB4B0);
    R(3) = R(27) + 8;
    BL(0x800F01E8u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    for (;;) {
        R(3) = sp + 8;
        R(4) = sp + 12;
        BL(0x800F01F8u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
        if (CMPS(R(3), 0) != 0) {
            ctx->f[1].u = ctx->f[31].u;
            R(3) = R(27);
            R(4) = sp + 12;
            BL(0x800F0210u, hle_fn_800F0010);
            R(4) = R(30) &R(3);
            R(3) = gm_u8(sp + 23);
            R(0) = (uint32_t)-(int32_t)R(4);
            R(4) = R(0) | R(4);
            R(0) = R(3) + 1;
            gm_set_u8(sp + 23, R(0));
            NV_R(30, rotl32(R(4), 1) & 0x1u);
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(27);
    R(4) = R(28);
    BL(0x800F023Cu, hle_fn_800F0860);
    NV_R(29, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(27) + 2920);
        if (CMPS(R(29), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(27) + 2916);
            R(4) = R(28);
            R(3) = gm_u32(R(3) + R(31));
            BL(0x800F0258u, hle_fn_800F1B90);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(27) + 2916);
                R(4) = R(27);
                R(3) = gm_u32(R(3) + R(31));
                BL(0x800F0270u, hle_fn_800F1B80);
                R(3) = R(30) &R(3);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                NV_R(30, rotl32(R(0), 1) & 0x1u);
            }
            NV_R(31, (R(31) + 4));
            NV_R(29, (R(29) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 56;
    R(3) = R(30);
}

/* 0x800F02C0: (by use) */
static void ws_800f02c0(GM_CTX) {
    I2_FN(0x800F02C0u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, (R(3) + 1352));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(28);
        R(4) = R(31);
        BL(0x800F02F4u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(29), 0) != 0) {
                LFS(1, R(2) - 25004);
                R(4) = R(30);
                R(3) = R(27) + 112;
                BL(0x800F0314u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                R(3) = R(27) + 112;
                R(4) = 0;
                BL(0x800F0320u, hle_getEntryField28__Q23m3d8anmClrFv);
                R(4) = R(30);
                R(3) = R(27) + 112;
                BL(0x800F032Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            } else {
                LFS(1, R(2) - 25004);
                R(4) = R(30);
                R(3) = R(27) + 112;
                BL(0x800F0340u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                LFS(1, R(2) - 25004);
                R(4) = R(30);
                R(3) = R(27) + 112;
                BL(0x800F0350u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            }
        }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 20));
        if (CMPS(R(30), 16) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 32;
}

/* 0x800F0380: (by use) */
static void ws_800f0380(GM_CTX) {
    I2_FN(0x800F0380u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, (R(3) + 1672));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(28);
        R(4) = R(31);
        BL(0x800F03B4u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(29), 0) != 0) {
                LFS(1, R(2) - 25004);
                R(4) = R(30);
                R(3) = R(27) + 156;
                BL(0x800F03D4u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
                R(3) = R(27) + 156;
                R(4) = 0;
                BL(0x800F03E0u, hle_getEntryField28__Q23m3d11anmTexSrt_cFi);
                R(4) = R(30);
                R(3) = R(27) + 156;
                BL(0x800F03ECu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
            } else {
                LFS(1, R(2) - 25004);
                R(4) = R(30);
                R(3) = R(27) + 156;
                BL(0x800F0400u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
                LFS(1, R(2) - 25004);
                R(4) = R(30);
                R(3) = R(27) + 156;
                BL(0x800F0410u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
            }
        }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 20));
        if (CMPS(R(30), 16) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 32;
}

/* 0x800F0440: (by use) */
static void ws_800f0440(GM_CTX) {
    I2_FN(0x800F0440u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    LFS(31, R(2) - 25008);
    NV_R(31, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(30, (R(3) + 200));
    NV_R(29, (R(3) + 216));
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 220);
        if (CMPS(R(0), 0) != 0 && (R(3) = R(30), R(4) = R(26), BL(0x800F0490u, hle_strcmp), CMPS(R(3), 0) == 0)) {
            if (CMPS(R(27), 0) != 0) {
                LFS(1, R(2) - 24984);
                R(3) = R(29);
                BL(0x800F04ACu, hle_setUpdateRate__Q23m3d6banm_cFf);
                LFS(0, R(31) + 256);
                R(3) = R(29);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[31].d);
                BL(0x800F04BCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            } else {
                LFS(1, R(2) - 25004);
                R(3) = R(29);
                BL(0x800F04CCu, hle_setUpdateRate__Q23m3d6banm_cFf);
                LFS(1, R(2) - 25004);
                R(3) = R(29);
                BL(0x800F04D8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            }
        }
        NV_R(28, (R(28) + 1));
        NV_R(30, (R(30) + 72));
        cr_cmp_s(ctx, 0, (int32_t)R(28), 16);
        NV_R(29, (R(29) + 72));
        NV_R(31, (R(31) + 72));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 32;
}

/* 0x800F0510: (by use) */
static void ws_800f0510(GM_CTX) {
    I2_FN(0x800F0510u);
    NV_R(31, (R(3) + 200));
    NV_R(30, 0);
    NV_R(29, R(4));
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x800F0540u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            break;
        } else {
            NV_R(30, (R(30) + 1));
            NV_R(31, (R(31) + 72));
            if (CMPS(R(30), 16) >= 0) {
                R(3) = (uint32_t)-1;
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800F0580: (by use) */
static void ws_800f0580(GM_CTX) {
    I2_FN(0x800F0580u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 12;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800F05B0u, hle_fn_800FB4B0);
    R(3) = R(30) + 8;
    BL(0x800F05B8u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    for (;;) {
        R(3) = sp + 8;
        R(4) = sp + 12;
        BL(0x800F05C8u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
        if (CMPS(R(3), 0) != 0) {
            ctx->f[1].u = ctx->f[31].u;
            R(3) = R(30);
            R(4) = sp + 12;
            BL(0x800F05E0u, hle_fn_800EFF30);
            R(3) = gm_u8(sp + 23);
            R(0) = R(3) + 1;
            gm_set_u8(sp + 23, R(0));
            GM_LOOP();
            continue;
        }
        break;
    }
    LFS(1, R(2) - 25004);
    R(3) = R(30);
    LFS(2, R(2) - 24992);
    R(4) = R(31);
    BL(0x800F0604u, hle_fn_800F0090);
}

/* 0x800F0630: (by use) */
static void ws_800f0630(GM_CTX) {
    I2_FN(0x800F0630u);
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, (R(3) + 200));
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x800F067Cu, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, (uint32_t)((int32_t)R(30) * 72));
            gm_set_u32(R(28) + 2924, R(30));
            R(3) = R(28) + R(31);
            LFS(31, R(3) + 256);
            R(3) = R(3) + 216;
            BL(0x800F069Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
            LFS(0, R(2) - 25008);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d - ctx->f[0].d);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2))) {
                R(3) = R(28) + R(31);
                ctx->f[1].u = ctx->f[30].u;
                NV_R(31, (R(3) + 216));
                R(3) = R(31);
                BL(0x800F06C0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                LFS(1, R(2) - 25004);
                R(3) = R(31);
                BL(0x800F06CCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                R(12) = gm_u32(R(31) + 0);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x800F06E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(30);
            break;
        } else {
            NV_R(30, (R(30) + 1));
            NV_R(31, (R(31) + 72));
            if (CMPS(R(30), 16) >= 0) {
                R(3) = (uint32_t)-1;
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800F0730: (by use) */
static void ws_800f0730(GM_CTX) {
    I2_FN(0x800F0730u);
    LFS(31, R(2) - 25008);
    LFS(30, R(2) - 24980);
    NV_R(31, R(3));
    NV_R(30, (R(3) + 216));
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 220);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30);
            BL(0x800F0780u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            ctx->f[0].u = ctx->f[1].u & ~0x8000000000000000ull;
            ctx->f[0].d = frsp(ctx->f[0].d);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 3) & 0x1u;
            if (CMPS(R(0), 0) == 0 && (LFS(0, R(31) + 256), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2)))) {
                R(3) = 1;
                break;
            }
        }
        NV_R(29, (R(29) + 1));
        NV_R(30, (R(30) + 72));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 16);
        NV_R(31, (R(31) + 72));
        if (!(CR_BIT(ctx, 0))) {
            R(3) = 0;
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x800F0800: (by use) */
static void ws_800f0800(GM_CTX) {
    I2_FN(0x800F0800u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x800F0824u, hle_fn_800F0510);
    NV_R(31, R(3));
    R(3) = R(29);
    R(4) = R(30);
    BL(0x800F0834u, hle_fn_800F0860);
    R(0) = (uint32_t)((int32_t)R(31) * 72);
    R(3) = R(29) + R(0);
    R(3) = R(3) + 216;
    BL(0x800F0844u, hle_isAnimationDone__Q23m3d6fanm_cFv);
}

/* 0x800F0860: (by use) */
static void ws_800f0860(GM_CTX) {
    I2_FN(0x800F0860u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(26, R(4));
    NV_R(29, (uint32_t)-1);
    NV_R(28, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 2920);
        if (CMPS(R(28), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(31) + 2916);
            R(4) = R(26);
            R(3) = gm_u32(R(3) + R(30));
            BL(0x800F089Cu, hle_fn_800F1B90);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, R(28));
            }
            NV_R(30, (R(30) + 4));
            NV_R(28, (R(28) + 1));
            continue;
        }
        break;
    }
    R(0) = gm_u32(R(31) + 2004);
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(27, 0);
    if (CMPS(R(0), 7) == 0) {
        R(3) = R(26);
        R(4) = R(13) - 28120;
        R(5) = 9;
        BL(0x800F08E4u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0x80320000u);
            NV_R(28, 0x802F0000u);
            NV_R(30, (R(30) - 17548));
            NV_R(27, 5);
            NV_R(28, (R(28) + 13148));
        } else {
            R(4) = 0x80320000u;
            R(3) = R(26);
            R(4) = R(4) - 17504;
            R(5) = 9;
            BL(0x800F0918u, hle_strncmp);
            if (CMPS(R(3), 0) == 0) {
                NV_R(30, (R(13) - 28128));
                NV_R(28, (R(2) - 24976));
                NV_R(27, 2);
            }
        }
        if (CMPS(R(28), 0) != 0) {
            if (CMPS(R(29), 0) >= 0) {
                R(3) = gm_u32(R(31) + 2916);
                R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(3) + R(0));
                BL(0x800F094Cu, hle_fn_800F1BD0);
                NV_R(29, R(3));
            } else {
                R(0) = gm_u32(R(31) + 2924);
                R(0) = (uint32_t)((int32_t)R(0) * 72);
                R(3) = R(31) + R(0);
                NV_R(29, (R(3) + 216));
            }
            NV_R(26, 0);
            for (;;) {
                if (CMPS(R(26), R(27)) < 0) {
                    GM_LOOP();
                    LFS(1, R(29) + 48);
                    LFS(0, R(28) + 0);
                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)) && (R(3) = R(29), BL(0x800F0984u, hle_getCurrentFrame__Q23m3d6banm_cFv), LFS(0, R(28) + 0), cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
                        R(3) = gm_u32(R(13) - 21508);
                        R(5) = R(31) + 8;
                        R(6) = gm_u32(R(30) + 0);
                        R(4) = 61;
                        R(7) = 1;
                        BL(0x800F09ACu, hle_fn_801051D0);
                    }
                    NV_R(28, (R(28) + 4));
                    NV_R(30, (R(30) + 4));
                    NV_R(26, (R(26) + 1));
                    continue;
                }
                break;
            }
        }
    }
    R(11) = sp + 32;
}

/* 0x800F09E0: (by use) */
static void ws_800f09e0(GM_CTX) {
    I2_FN(0x800F09E0u);
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, (R(3) + 1352));
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x800F0A30u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, R(2) - 25004);
            cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(30);
                R(3) = R(28) + 112;
                BL(0x800F0A58u, hle_getEntryField28__Q23m3d8anmClrFv);
            }
            ctx->f[1].u = ctx->f[30].u;
            R(4) = R(30);
            R(3) = R(28) + 112;
            BL(0x800F0A68u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
            LFS(1, R(2) - 25004);
            R(4) = R(30);
            R(3) = R(28) + 112;
            BL(0x800F0A78u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            R(3) = R(30);
            break;
        } else {
            NV_R(30, (R(30) + 1));
            NV_R(31, (R(31) + 20));
            if (CMPS(R(30), 16) >= 0) {
                R(3) = (uint32_t)-1;
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800F0AD0: (by use) */
static void ws_800f0ad0(GM_CTX) {
    I2_FN(0x800F0AD0u);
    NV_R(31, (R(3) + 1352));
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x800F0B08u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(28);
            R(4) = R(30);
            BL(0x800F0B1Cu, hle_fn_800EF9F0);
            break;
        } else {
            NV_R(30, (R(30) + 1));
            NV_R(31, (R(31) + 20));
            if (CMPS(R(30), 16) >= 0) {
                R(3) = 0;
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800F0B60: (by use) */
static void ws_800f0b60(GM_CTX) {
    I2_FN(0x800F0B60u);
    LFS(31, R(2) - 25004);
    NV_R(31, (R(3) + 1672));
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x800F0BA4u, hle_strcmp);
        if (CMPS(R(3), 0) == 0 && (R(4) = R(30), R(3) = R(28) + 156, BL(0x800F0BB8u, hle_getFrameForEntry__Q23m3d11anmTexSrt_cFi), (cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[1].d), CR_BIT(ctx, 2)))) {
            R(3) = 1;
            break;
        } else {
            NV_R(30, (R(30) + 1));
            NV_R(31, (R(31) + 20));
            if (CMPS(R(30), 16) >= 0) {
                R(3) = 0;
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800F0C10: (by use) */
static void ws_800f0c10(GM_CTX) {
    I2_FN(0x800F0C10u);
    LFS(31, R(2) - 25004);
    NV_R(31, (R(3) + 1352));
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x800F0C54u, hle_strcmp);
        if (CMPS(R(3), 0) == 0 && (R(4) = R(30), R(3) = R(28) + 112, BL(0x800F0C68u, hle_getFrameForEntry__Q23m3d8anmClrFv), (cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[1].d), CR_BIT(ctx, 2)))) {
            R(3) = 1;
            break;
        } else {
            NV_R(30, (R(30) + 1));
            NV_R(31, (R(31) + 20));
            if (CMPS(R(30), 16) >= 0) {
                R(3) = 0;
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800F0CC0: (by use) */
static void ws_800f0cc0(GM_CTX) {
    I2_FN(0x800F0CC0u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(31, R(27));
    NV_R(30, (R(3) + 200));
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 220);
        if (CMPS(R(0), 0) != 0 && (R(3) = R(30), R(4) = R(28), BL(0x800F0D00u, hle_strcmp), CMPS(R(3), 0) == 0)) {
            R(3) = R(27);
            R(4) = R(28);
            BL(0x800F0D14u, hle_fn_800F0E20);
            R(0) = cntlzw(R(3));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
            break;
        } else {
            NV_R(29, (R(29) + 1));
            NV_R(30, (R(30) + 72));
            cr_cmp_s(ctx, 0, (int32_t)R(29), 16);
            NV_R(31, (R(31) + 72));
            if (!(CR_BIT(ctx, 0))) {
                R(3) = 0;
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
        break;
    }
    R(11) = sp + 32;
}

/* 0x800F0D50: (by use) */
static void ws_800f0d50(GM_CTX) {
    I2_FN(0x800F0D50u);
    NV_R(31, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(0) = gm_u32(R(28) + 2016);
        if (CMPS(R(31), R(0)) >= 0) {
            R(3) = R(28);
            R(4) = R(29);
            BL(0x800F0E00u, hle_fn_800F0E20);
            break;
        } else {
            GM_LOOP();
            R(4) = R(31);
            R(3) = R(28) + 2012;
            BL(0x800F0D88u, hle_fn_800FD720);
            R(0) = gm_u8(R(3) + 11);
            NV_R(30, R(3));
            if (CMPS(R(0), 97) == 0 && (R(3) = R(29), R(4) = R(30) + 2, R(5) = 9, BL(0x800F0DA8u, hle_strncmp), CMPS(R(3), 0) == 0)) {
                R(3) = R(28);
                R(4) = R(30);
                BL(0x800F0DBCu, hle_fn_800EFE60);
                LFS(0, R(2) - 24988);
                if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 2)) && (LFS(0, R(2) - 25008), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 2)))) {
                    R(3) = 1;
                } else {
                    R(3) = 0;
                }
                break;
            } else {
                NV_R(31, (R(31) + 1));
                continue;
            }
        }
    }
}

/* 0x800F0E20: (by use) */
static void ws_800f0e20(GM_CTX) {
    I2_FN(0x800F0E20u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(0) = gm_u32(R(28) + 2920);
        if (CMPS(R(30), R(0)) >= 0) {
            R(3) = 0;
            break;
        } else {
            GM_LOOP();
            R(3) = gm_u32(R(28) + 2916);
            R(3) = gm_u32(R(3) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(29);
                BL(0x800F0E68u, hle_fn_800F1B90);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 1;
                    break;
                } else {
                    NV_R(31, (R(31) + 4));
                    NV_R(30, (R(30) + 1));
                    continue;
                }
            } else {
                R(3) = 0;
                break;
            }
        }
    }
}

/* 0x800F0EB0: (by use) */
static void ws_800f0eb0(GM_CTX) {
    R(3) = R(3) + 8;
    hle_fn_80168230(ctx, base);
}

/* 0x800F0EC0: (by use) */
static void ws_800f0ec0(GM_CTX) {
    I2_FN(0x800F0EC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 8;
    BL(0x800F0EECu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x800F0EFCu, hle_fn_80164F00);
    R(4) = R(3);
    R(3) = R(29);
    R(5) = R(31);
    BL(0x800F0F0Cu, hle_fn_800F0EB0);
}

/* 0x800F0F30: (by use) */
static void ws_800f0f30(GM_CTX) {
    I2_FN(0x800F0F30u);
    gptr sp = gm_frame_sp;
    R(3) = R(3) + 8;
    NV_R(31, R(4));
    BL(0x800F0F4Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x800F0F5Cu, hle_fn_80164F00);
}

/* 0x800F0F70: (by use) */
static void ws_800f0f70(GM_CTX) {
    I2_FN(0x800F0F70u);
    gptr sp = gm_frame_sp;
    R(3) = R(3) + 8;
    NV_R(31, R(4));
    BL(0x800F0F8Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x800F0F9Cu, hle_fn_80164F00);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(3) = R(0) ^ 0x1u;
}

/* 0x800F0FC0: (by use) */
static void ws_800f0fc0(GM_CTX) {
    I2_FN(0x800F0FC0u);
    NV_R(29, R(3));
    R(3) = R(3) + 8;
    BL(0x800F0FE4u, hle_fn_80168400);
    NV_R(31, 0x80320000u);
    NV_R(30, 0);
    NV_R(31, (R(31) - 17776));
    for (;;) {
        R(4) = gm_u32(R(31) + 0);
        R(3) = R(29);
        BL(0x800F0FFCu, hle_fn_800F0F70);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            break;
        } else {
            NV_R(30, (R(30) + 1));
            NV_R(31, (R(31) + 4));
            if (CMPS(R(30), 5) >= 0) {
                R(3) = 5;
                break;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x800F1040: (by use) */
static void ws_800f1040(GM_CTX) {
    I2_FN(0x800F1040u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800F1060u, hle_fn_800F0FC0);
    if (CMPS(R(3), 5) == 0) {
        R(3) = 0;
    } else {
        R(4) = 0x80320000u;
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = R(4) - 17776;
        R(3) = R(30);
        R(4) = gm_u32(R(4) + R(0));
        R(5) = R(31);
        BL(0x800F108Cu, hle_fn_800F0EC0);
        R(3) = 1;
    }
}

/* 0x800F10B0: (by use) */
static void ws_800f10b0(GM_CTX) {
    R(5) = 0x80320000u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = R(5) - 17756;
    R(4) = gm_u32(R(5) + R(0));
    hle_fn_800F0F70(ctx, base);
}

/* 0x800F10D0: (by use) */
static void ws_800f10d0(GM_CTX) {
    I2_FN(0x800F10D0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x800F10F8u, hle_fn_800F10B0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(4) = 0x80320000u;
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(4) = R(4) - 17756;
        R(3) = R(29);
        R(4) = gm_u32(R(4) + R(0));
        R(5) = R(31);
        BL(0x800F1124u, hle_fn_800F0EC0);
        R(3) = 1;
    }
}

/* 0x800F1150: (by use) */
static void ws_800f1150(GM_CTX) {
    R(4) = R(13) - 28112;
    hle_fn_800F0F70(ctx, base);
}

/* 0x800F1160: (by use) */
static void ws_800f1160(GM_CTX) {
    I2_FN(0x800F1160u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800F1180u, hle_fn_800F1150);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(30);
        R(5) = R(31);
        R(4) = R(13) - 28112;
        BL(0x800F11A0u, hle_fn_800F0EC0);
        R(3) = 1;
    }
}

/* 0x800F11C0: (by use) */
static void ws_800f11c0(GM_CTX) {
    R(3) = R(3) + 2012;
    hle_fn_800FD750(ctx, base);
}

/* 0x800F11D0: (by use) */
static void ws_800f11d0(GM_CTX) {
    R(3) = gm_u32(R(3) + 2016);
}

/* 0x800F11E0: (by use) */
static void ws_800f11e0(GM_CTX) {
    R(3) = R(3) + 2012;
    hle_fn_800FD720(ctx, base);
}

/* 0x800F11F0: (by use) */
static void ws_800f11f0(GM_CTX) {
    I2_FN(0x800F11F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(30, R(3));
    ctx->f[31].u = ctx->f[2].u;
    NV_R(26, R(4));
    NV_R(31, R(5));
    NV_R(27, R(6));
    R(3) = R(3) + 8;
    BL(0x800F1234u, hle_fn_80168400);
    NV_R(28, R(3));
    R(4) = R(31);
    R(3) = R(30) + 4;
    BL(0x800F1244u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)-1;
    } else {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x800F1264u, hle_fn_800F0CC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = (uint32_t)-1;
        } else {
            gm_set_u32(sp + 8, R(29));
            R(6) = R(26);
            R(4) = sp + 12;
            R(5) = sp + 8;
            gm_set_u32(sp + 12, R(28));
            R(7) = 0;
            R(0) = gm_u32(R(30) + 1996);
            R(0) = (uint32_t)((int32_t)R(0) * 72);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 216;
            BL(0x800F12A0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            LFS(0, R(2) - 25004);
            cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 1996);
                LFS(0, R(2) - 25008);
                R(0) = (uint32_t)((int32_t)R(0) * 72);
                R(3) = R(30) + R(0);
                LFS(1, R(3) + 256);
                ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[0].d);
            }
            R(0) = gm_u32(R(30) + 1996);
            ctx->f[1].u = ctx->f[30].u;
            R(0) = (uint32_t)((int32_t)R(0) * 72);
            R(3) = R(30) + R(0);
            gm_set_u8(R(3) + 268, R(27));
            R(0) = gm_u32(R(30) + 1996);
            R(0) = (uint32_t)((int32_t)R(0) * 72);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 216;
            BL(0x800F12F4u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(0) = gm_u32(R(30) + 1996);
            ctx->f[1].u = ctx->f[31].u;
            R(0) = (uint32_t)((int32_t)R(0) * 72);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 216;
            BL(0x800F130Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(0) = gm_u32(R(30) + 1996);
            R(4) = R(31);
            R(5) = 16;
            R(0) = (uint32_t)((int32_t)R(0) * 72);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 200;
            BL(0x800F1328u, hle_strncpy);
            R(3) = R(31);
            BL(0x800F1330u, strlen_802DC69C);
            R(0) = gm_u32(R(30) + 1996);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 15);
            R(5) = 0;
            R(4) = (uint32_t)((int32_t)R(0) * 72);
            R(0) = 15;
            R(4) = R(30) + R(4);
            if (!(CR_BIT(ctx, 1))) {
                R(0) = R(3);
            }
            R(3) = R(4) + R(0);
            gm_set_u8(R(3) + 200, R(5));
            R(3) = gm_u32(R(30) + 1996);
            R(3) = R(3) + 1;
            gm_set_u32(R(30) + 1996, R(3));
            R(3) = R(3) - 1;
        }
    }
    R(11) = sp + 48;
}

/* 0x800F1390: (by use) */
static void ws_800f1390(GM_CTX) {
    I2_FN(0x800F1390u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, R(3));
    ctx->f[31].u = ctx->f[2].u;
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(3) = R(3) + 8;
    BL(0x800F13D4u, hle_fn_80168400);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(31) + 4;
    BL(0x800F13E4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)-1;
    } else {
        R(3) = R(31);
        R(4) = R(27);
        BL(0x800F1404u, hle_fn_800F0B60);
        if (CMPS(R(3), 0) != 0) {
            R(3) = (uint32_t)-1;
        } else {
            R(0) = gm_u32(R(31) + 2000);
            if (CMPS(R(0), 0) == 0) {
                gm_set_u32(sp + 12, R(30));
                R(6) = R(26);
                R(3) = R(31) + 156;
                R(4) = sp + 16;
                gm_set_u32(sp + 16, R(29));
                R(5) = sp + 12;
                R(7) = 0;
                R(8) = 16;
                BL(0x800F1444u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
                R(12) = gm_u32(R(31) + 8);
                R(3) = R(31) + 8;
                R(4) = R(31) + 156;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800F145Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            gm_set_u32(sp + 8, R(30));
            R(7) = R(28);
            R(3) = R(31) + 156;
            R(4) = R(31) + 8;
            R(6) = gm_u32(R(31) + 2000);
            R(5) = sp + 8;
            BL(0x800F1478u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
            LFS(0, R(2) - 25004);
            cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(31) + 2000);
                R(3) = R(31) + 156;
                BL(0x800F1498u, hle_getEntryField28__Q23m3d11anmTexSrt_cFi);
                LFS(0, R(2) - 25008);
                ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[0].d);
            }
            ctx->f[1].u = ctx->f[30].u;
            R(4) = gm_u32(R(31) + 2000);
            R(3) = R(31) + 156;
            BL(0x800F14B0u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
            ctx->f[1].u = ctx->f[31].u;
            R(4) = gm_u32(R(31) + 2000);
            R(3) = R(31) + 156;
            BL(0x800F14C0u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
            R(0) = gm_u32(R(31) + 2000);
            R(4) = R(27);
            R(5) = 16;
            R(0) = (uint32_t)((int32_t)R(0) * 20);
            R(3) = R(31) + R(0);
            R(3) = R(3) + 1672;
            BL(0x800F14DCu, hle_strncpy);
            R(3) = R(27);
            BL(0x800F14E4u, strlen_802DC69C);
            R(0) = gm_u32(R(31) + 2000);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 15);
            R(5) = 0;
            R(4) = (uint32_t)((int32_t)R(0) * 20);
            R(0) = 15;
            R(4) = R(31) + R(4);
            if (!(CR_BIT(ctx, 1))) {
                R(0) = R(3);
            }
            R(3) = R(4) + R(0);
            gm_set_u8(R(3) + 1672, R(5));
            R(3) = gm_u32(R(31) + 2000);
            R(3) = R(3) + 1;
            gm_set_u32(R(31) + 2000, R(3));
            R(3) = R(3) - 1;
        }
    }
    R(11) = sp + 48;
}

/* 0x800F1550: (by use) */
static void ws_800f1550(GM_CTX) {
    I2_FN(0x800F1550u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, R(3));
    ctx->f[31].u = ctx->f[2].u;
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(3) = R(3) + 8;
    BL(0x800F1594u, hle_fn_80168400);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(31) + 4;
    BL(0x800F15A4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)-1;
    } else {
        R(3) = R(31);
        R(4) = R(27);
        BL(0x800F15C4u, hle_fn_800F0C10);
        if (CMPS(R(3), 0) != 0) {
            R(3) = (uint32_t)-1;
        } else {
            R(0) = gm_u32(R(31) + 1992);
            if (CMPS(R(0), 0) == 0) {
                gm_set_u32(sp + 12, R(30));
                R(6) = R(26);
                R(3) = R(31) + 112;
                R(4) = sp + 16;
                gm_set_u32(sp + 16, R(29));
                R(5) = sp + 12;
                R(7) = 0;
                R(8) = 16;
                BL(0x800F1604u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
                R(12) = gm_u32(R(31) + 8);
                R(3) = R(31) + 8;
                R(4) = R(31) + 112;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800F161Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            gm_set_u32(sp + 8, R(30));
            R(7) = R(28);
            R(3) = R(31) + 112;
            R(4) = R(31) + 8;
            R(6) = gm_u32(R(31) + 1992);
            R(5) = sp + 8;
            BL(0x800F1638u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
            LFS(0, R(2) - 25004);
            cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(31) + 1992);
                R(3) = R(31) + 112;
                BL(0x800F1658u, hle_getEntryField28__Q23m3d8anmClrFv);
                LFS(0, R(2) - 25008);
                ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[0].d);
            }
            ctx->f[1].u = ctx->f[30].u;
            R(4) = gm_u32(R(31) + 1992);
            R(3) = R(31) + 112;
            BL(0x800F1670u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
            ctx->f[1].u = ctx->f[31].u;
            R(4) = gm_u32(R(31) + 1992);
            R(3) = R(31) + 112;
            BL(0x800F1680u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            R(0) = gm_u32(R(31) + 1992);
            R(4) = R(27);
            R(5) = 16;
            R(0) = (uint32_t)((int32_t)R(0) * 20);
            R(3) = R(31) + R(0);
            R(3) = R(3) + 1352;
            BL(0x800F169Cu, hle_strncpy);
            R(3) = R(27);
            BL(0x800F16A4u, strlen_802DC69C);
            R(0) = gm_u32(R(31) + 1992);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 15);
            R(5) = 0;
            R(4) = (uint32_t)((int32_t)R(0) * 20);
            R(0) = 15;
            R(4) = R(31) + R(4);
            if (!(CR_BIT(ctx, 1))) {
                R(0) = R(3);
            }
            R(3) = R(4) + R(0);
            gm_set_u8(R(3) + 1352, R(5));
            R(3) = gm_u32(R(31) + 1992);
            R(3) = R(3) + 1;
            gm_set_u32(R(31) + 1992, R(3));
            R(3) = R(3) - 1;
        }
    }
    R(11) = sp + 48;
}

/* 0x800F1710: (by use) */
static void ws_800f1710(GM_CTX) {
    I2_FN(0x800F1710u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(4) = gm_u32(R(13) - 28396);
    BL(0x800F1738u, hle_fn_800F0F70);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(13) - 28396);
        R(3) = R(29);
        BL(0x800F174Cu, hle_fn_800F0F30);
        NV_R(31, R(3));
        R(3) = R(29) + 8;
        BL(0x800F1758u, hle_fn_80168400);
        gm_set_u32(sp + 8, R(3));
        R(4) = R(31);
        R(3) = sp + 8;
        BL(0x800F1768u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(30), 0) != 0) {
                R(0) = gm_u32(R(3) + 20);
                R(0) = R(0) | 0x100u;
                gm_set_u32(R(3) + 20, R(0));
            } else {
                R(0) = gm_u32(R(3) + 20);
                R(0) = R(0) & 0xFFFFFEFFu;
                gm_set_u32(R(3) + 20, R(0));
            }
        }
    }
}

/* 0x800F17B0: (by use) */
static void ws_800f17b0(GM_CTX) {
    I2_FN(0x800F17B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(4) = gm_u32(R(13) - 28384);
    BL(0x800F17D8u, hle_fn_800F0F70);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(13) - 28384);
        R(3) = R(29);
        BL(0x800F17ECu, hle_fn_800F0F30);
        NV_R(31, R(3));
        R(3) = R(29) + 8;
        BL(0x800F17F8u, hle_fn_80168400);
        gm_set_u32(sp + 8, R(3));
        R(4) = R(31);
        R(3) = sp + 8;
        BL(0x800F1808u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(30), 0) != 0) {
                R(0) = gm_u32(R(3) + 20);
                R(0) = R(0) | 0x100u;
                gm_set_u32(R(3) + 20, R(0));
            } else {
                R(0) = gm_u32(R(3) + 20);
                R(0) = R(0) & 0xFFFFFEFFu;
                gm_set_u32(R(3) + 20, R(0));
            }
        }
    }
}

/* 0x800F1850: (by use) */
static void ws_800f1850(GM_CTX) {
    I2_FN(0x800F1850u);
    gptr sp = gm_frame_sp;
    R(3) = R(3) + 8;
    NV_R(31, (R(13) - 28108));
    BL(0x800F186Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = gm_u32(R(31) + 0);
    BL(0x800F187Cu, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    if (CMPS(R(3), 0) != 0) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x14u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(sp + 12, R(0));
        if (!(CR_BIT(ctx, 2))) {
            R(3) = sp + 12;
            R(4) = 3;
            BL(0x800F189Cu, hle_fn_8023D0A0);
        }
    }
}

/* 0x800F18B0: the unit's static init */
static void ws_sinit(GM_CTX) {
    I2_FN(0x800F18B0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80320000u;
    LFS(2, R(2) - 24968);
    R(6) = R(6) - 17848;
    LFS(1, R(2) - 24964);
    R(4) = 0x800F0000u;
    LFS(0, R(2) - 24960);
    R(5) = 0x80370000u;
    R(0) = gm_u32(R(2) - 24852);
    R(4) = R(4) + 6432;
    gm_set_u32(R(6) + 12, R(0));
    R(5) = R(5) + 15488;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x800F1908u, __register_global_object_802DC780);
    R(0) = gm_u32(R(2) - 24828);
    gm_set_u32(R(13) - 21880, R(0));
}

/* ================================================================== hle entry points
   The member functions keep their object (OBJ_SIZE, the largest class); the builds, static inits
   and destroys nothing. Left out of RT_GM_VERIFY: the builds, constructors and destructors, the
   static inits / destroys, create (they allocate and register). */
#define A(i)                GM_ARG(i)
GM_HLE_INT (fn_800BBD10, A(0), OBJ_SIZE) { lf_800bbd10(GM_PASS); }
GM_HLE_INT (fn_800BBD30, A(0), OBJ_SIZE) { lf_800bbd30(GM_PASS); }
GM_HLE_INT (fn_800BBDD0, A(0), OBJ_SIZE) { lf_800bbdd0(GM_PASS); }
GM_HLE_INT (fn_800BBE10, A(0), OBJ_SIZE) { lf_800bbe10(GM_PASS); }
GM_HLE_INT (fn_800BBF00, A(0), OBJ_SIZE) { lf_800bbf00(GM_PASS); }
GM_HLE_INT (fn_800BBF10, A(0), OBJ_SIZE) { lf_800bbf10(GM_PASS); }
GM_HLE_INT (fn_800BBF70, A(0), OBJ_SIZE) { lf_800bbf70(GM_PASS); }
GM_HLE_INT (fn_800BC010, A(0), OBJ_SIZE) { lf_800bc010(GM_PASS); }
GM_HLE_INT (fn_800BC020, A(0), OBJ_SIZE) { lf_800bc020(GM_PASS); }
GM_HLE_INT (fn_800BC070, A(0), OBJ_SIZE) { lf_800bc070(GM_PASS); }
GM_HLE_INT (fn_800BC140, A(0), OBJ_SIZE) { lf_800bc140(GM_PASS); }
GM_HLE_INT (fn_800BC2A0, A(0), OBJ_SIZE) { lf_800bc2a0(GM_PASS); }
GM_HLE_INT (fn_800BC2E0, A(0), OBJ_SIZE) { lf_800bc2e0(GM_PASS); }
GM_HLE_INT (fn_800BC460, A(0), OBJ_SIZE) { lf_800bc460(GM_PASS); }
GM_HLE_INT (fn_800BC4C0, A(0), OBJ_SIZE) { lf_800bc4c0(GM_PASS); }
GM_HLE_INT (fn_800BC5A0, A(0), OBJ_SIZE) { lf_800bc5a0(GM_PASS); }
GM_HLE_INT (fn_800BC5D0, A(0), OBJ_SIZE) { lf_800bc5d0(GM_PASS); }
GM_HLE_INT (drawWithMatrix__21SomethingAboutShroomsFfP4mMtx, A(0), OBJ_SIZE) { lf_drawWithMatrix(GM_PASS); }
GM_HLE_INT (fn_800BC950, A(0), OBJ_SIZE) { lf_800bc950(GM_PASS); }
GM_HLE_INT (fn_800BCA40, A(0), OBJ_SIZE) { lf_800bca40(GM_PASS); }
GM_HLE_INT (fn_800BCA60, A(0), OBJ_SIZE) { lf_800bca60(GM_PASS); }
GM_HLE_INT (fn_800BCB70, A(0), OBJ_SIZE) { lf_800bcb70(GM_PASS); }
GM_HLE_INT (fn_800BCB80, A(0), OBJ_SIZE) { lf_800bcb80(GM_PASS); }
GM_HLE_INT (fn_800BCC40, A(0), OBJ_SIZE) { lf_800bcc40(GM_PASS); }
GM_HLE_INT (fn_800BCCC0, A(0), OBJ_SIZE) { lf_800bccc0(GM_PASS); }
GM_HLE_INT (fn_800BCCD0, A(0), OBJ_SIZE) { lf_800bccd0(GM_PASS); }
GM_HLE_INT (fn_800BCEB0, A(0), OBJ_SIZE) { lf_800bceb0(GM_PASS); }
GM_HLE_INT (fn_800BCEC0, A(0), OBJ_SIZE) { lf_800bcec0(GM_PASS); }
GM_HLE_INT (fn_800BCED0, A(0), OBJ_SIZE) { lf_800bced0(GM_PASS); }
GM_HLE_INT (fn_800BD0F0, A(0), OBJ_SIZE) { lf_800bd0f0(GM_PASS); }
GM_HLE_INT (fn_800BD110, A(0), OBJ_SIZE) { lf_800bd110(GM_PASS); }
GM_HLE_INT (fn_800BD1E0, A(0), OBJ_SIZE) { lf_800bd1e0(GM_PASS); }
GM_HLE_INT (fn_800BD210, A(0), OBJ_SIZE) { lf_800bd210(GM_PASS); }
GM_HLE_INT (fn_800BD580, A(0), OBJ_SIZE) { lf_800bd580(GM_PASS); }
GM_HLE_INT (fn_800BD620, A(0), OBJ_SIZE) { lf_800bd620(GM_PASS); }
GM_HLE_INT (fn_800BD6A0, A(0), OBJ_SIZE) { lf_800bd6a0(GM_PASS); }
GM_HLE_INT (fn_800BD6D0, A(0), OBJ_SIZE) { lf_800bd6d0(GM_PASS); }
GM_HLE_INT (dGeomDisable, A(0), OBJ_SIZE) { lf_dGeomDisable(GM_PASS); }
GM_HLE_INT (fn_800BD6F0, A(0), OBJ_SIZE) { lf_800bd6f0(GM_PASS); }
GM_HLE_INT (fn_800BD700, A(0), OBJ_SIZE) { lf_800bd700(GM_PASS); }
GM_HLE_INT (fn_800BD710, A(0), OBJ_SIZE) { lf_800bd710(GM_PASS); }
GM_HLE_INT (fn_800BD730, A(0), OBJ_SIZE) { lf_800bd730(GM_PASS); }
GM_HLE_INT (fn_800BD740, A(0), OBJ_SIZE) { lf_800bd740(GM_PASS); }
GM_HLE_INT (fn_800BD750, A(0), OBJ_SIZE) { lf_800bd750(GM_PASS); }
GM_HLE_INT (fn_800BD760, A(0), OBJ_SIZE) { lf_800bd760(GM_PASS); }
GM_HLE_INT (fn_800BD770, A(0), OBJ_SIZE) { lf_800bd770(GM_PASS); }
GM_HLE_INT (fn_800BD780, A(0), OBJ_SIZE) { lf_800bd780(GM_PASS); }
GM_HLE_INT (fn_800BD790, A(0), OBJ_SIZE) { lf_800bd790(GM_PASS); }
GM_HLE_INT (fn_800BD7A0, A(0), OBJ_SIZE) { lf_800bd7a0(GM_PASS); }
GM_HLE_INT (fn_800BD970, A(0), OBJ_SIZE) { lf_800bd970(GM_PASS); }
GM_HLE_INT (fn_800BE000, A(0), OBJ_SIZE) { lf_800be000(GM_PASS); }
GM_HLE_INT (fn_800BE340, A(0), OBJ_SIZE) { lf_800be340(GM_PASS); }
GM_HLE_INT (fn_800BE390, A(0), OBJ_SIZE) { lf_800be390(GM_PASS); }
GM_HLE_INT (fn_800BE550, A(0), OBJ_SIZE) { lf_800be550(GM_PASS); }
GM_HLE_INT (fn_800BE5F0, A(0), OBJ_SIZE) { lf_800be5f0(GM_PASS); }
GM_HLE_INT (fn_800BE690, A(0), OBJ_SIZE) { lf_800be690(GM_PASS); }
GM_HLE_INT (fn_800BE7B0, A(0), OBJ_SIZE) { lf_800be7b0(GM_PASS); }
GM_HLE_INT (fn_800BE880, A(0), OBJ_SIZE) { lf_800be880(GM_PASS); }
GM_HLE_INT (fn_800BE910, A(0), OBJ_SIZE) { lf_800be910(GM_PASS); }
GM_HLE_INT (fn_800BE930, A(0), OBJ_SIZE) { lf_800be930(GM_PASS); }
GM_HLE_INT (fn_800BE950, A(0), OBJ_SIZE) { lf_800be950(GM_PASS); }
GM_HLE_INT (fn_800BEA00, A(0), OBJ_SIZE) { lf_800bea00(GM_PASS); }
GM_HLE_INT (fn_800BEB50, A(0), OBJ_SIZE) { lf_800beb50(GM_PASS); }
GM_HLE_INT (fn_800BEC00, A(0), OBJ_SIZE) { lf_800bec00(GM_PASS); }
GM_HLE_INT (fn_800BEF00, A(0), OBJ_SIZE) { lf_800bef00(GM_PASS); }
GM_HLE_INT (fn_800BF3F0, A(0), OBJ_SIZE) { lf_800bf3f0(GM_PASS); }
GM_HLE_INT (fn_800BF6E0, A(0), OBJ_SIZE) { lf_800bf6e0(GM_PASS); }
GM_HLE_INT (fn_800BF7D0, A(0), OBJ_SIZE) { lf_800bf7d0(GM_PASS); }
GM_HLE_INT (fn_800BF970, A(0), OBJ_SIZE) { lf_800bf970(GM_PASS); }
GM_HLE_INT (fn_800BFA40, A(0), OBJ_SIZE) { lf_800bfa40(GM_PASS); }
GM_HLE_INT (fn_800BFAA0, A(0), OBJ_SIZE) { lf_800bfaa0(GM_PASS); }
GM_HLE_INT (fn_800BFB10, A(0), OBJ_SIZE) { lf_800bfb10(GM_PASS); }
GM_HLE_INT (fn_800BFC60, A(0), OBJ_SIZE) { lf_800bfc60(GM_PASS); }
GM_HLE_INT (fn_800BFD80, A(0), OBJ_SIZE) { lf_800bfd80(GM_PASS); }
GM_HLE_INT (fn_800BFE50, A(0), OBJ_SIZE) { lf_800bfe50(GM_PASS); }
GM_HLE_INT (fn_800BFE70, A(0), OBJ_SIZE) { lf_800bfe70(GM_PASS); }
GM_HLE_INT (fn_800BFE90, A(0), OBJ_SIZE) { lf_800bfe90(GM_PASS); }
GM_HLE_INT (fn_800BFF90, A(0), OBJ_SIZE) { lf_800bff90(GM_PASS); }
GM_HLE_INT (fn_800BFFC0, A(0), OBJ_SIZE) { lf_800bffc0(GM_PASS); }
GM_HLE_INT (fn_800BFFF0, A(0), OBJ_SIZE) { lf_800bfff0(GM_PASS); }
GM_HLE_INT (fn_800C0010, A(0), OBJ_SIZE) { lf_800c0010(GM_PASS); }
GM_HLE_INT (fn_800C01A0, A(0), OBJ_SIZE) { lf_800c01a0(GM_PASS); }
GM_HLE_INT (fn_800C0210, A(0), OBJ_SIZE) { lf_800c0210(GM_PASS); }
GM_HLE_INT (fn_800C0260, A(0), OBJ_SIZE) { lf_800c0260(GM_PASS); }
GM_HLE_INT (fn_800C0310, A(0), OBJ_SIZE) { lf_800c0310(GM_PASS); }
GM_HLE_INT (fn_800C0440, A(0), OBJ_SIZE) { lf_800c0440(GM_PASS); }
GM_HLE_INT (fn_800C0540, A(0), OBJ_SIZE) { lf_800c0540(GM_PASS); }
GM_HLE_INT (fn_800C0570, A(0), OBJ_SIZE) { lf_800c0570(GM_PASS); }
GM_HLE_INT (fn_800C06C0, A(0), OBJ_SIZE) { lf_800c06c0(GM_PASS); }
GM_HLE_INT (fn_800C0750, A(0), OBJ_SIZE) { lf_800c0750(GM_PASS); }
GM_HLE_INT (fn_800C07B0, A(0), OBJ_SIZE) { lf_800c07b0(GM_PASS); }
GM_HLE_INT (fn_800C0AE0, A(0), OBJ_SIZE) { lf_800c0ae0(GM_PASS); }
GM_HLE_INT (fn_800C0BF0, A(0), OBJ_SIZE) { lf_800c0bf0(GM_PASS); }
GM_HLE_INT (fn_800C0CF0, A(0), OBJ_SIZE) { lf_800c0cf0(GM_PASS); }
GM_HLE_INT (fn_800C0D70, A(0), OBJ_SIZE) { lf_800c0d70(GM_PASS); }
GM_HLE_INT (fn_800C0E80, A(0), OBJ_SIZE) { ln_800c0e80(GM_PASS); }
GM_HLE_INT (fn_800C0F10, A(0), OBJ_SIZE) { ln_800c0f10(GM_PASS); }
GM_HLE_INT (fn_800C0FA0, A(0), OBJ_SIZE) { ln_800c0fa0(GM_PASS); }
GM_HLE_INT (fn_800C1010, A(0), OBJ_SIZE) { ln_800c1010(GM_PASS); }
GM_HLE_INT (fn_800C1070, A(0), OBJ_SIZE) { ln_800c1070(GM_PASS); }
GM_HLE_INT (fn_800C10B0, A(0), OBJ_SIZE) { ln_800c10b0(GM_PASS); }
GM_HLE_INT (fn_800C10F0, A(0), OBJ_SIZE) { ln_800c10f0(GM_PASS); }
GM_HLE_INT (fn_800C1210, A(0), OBJ_SIZE) { ln_800c1210(GM_PASS); }
GM_HLE_INT (fn_800C1230, A(0), OBJ_SIZE) { ln_800c1230(GM_PASS); }
GM_HLE_INT (fn_800C1290, A(0), OBJ_SIZE) { ln_800c1290(GM_PASS); }
GM_HLE_INT (fn_800C12B0, A(0), OBJ_SIZE) { ln_800c12b0(GM_PASS); }
GM_HLE_INT (fn_800C12D0, A(0), OBJ_SIZE) { ln_800c12d0(GM_PASS); }
GM_HLE_INT (fn_800C12F0, A(0), OBJ_SIZE) { ln_800c12f0(GM_PASS); }
GM_HLE_INT (fn_800C14F0, A(0), OBJ_SIZE) { ln_800c14f0(GM_PASS); }
GM_HLE_INT (fn_800C1510, A(0), OBJ_SIZE) { ln_800c1510(GM_PASS); }
GM_HLE_INT (fn_800C1530, A(0), OBJ_SIZE) { ln_800c1530(GM_PASS); }
GM_HLE_INT (fn_800C1560, A(0), OBJ_SIZE) { ln_800c1560(GM_PASS); }
GM_HLE_INT (fn_800C1580, A(0), OBJ_SIZE) { ln_800c1580(GM_PASS); }
GM_HLE_INT (fn_800C1700, A(0), OBJ_SIZE) { ln_800c1700(GM_PASS); }
GM_HLE_INT (fn_800C1740, A(0), OBJ_SIZE) { ln_800c1740(GM_PASS); }
GM_HLE_INT (fn_800C1780, A(0), OBJ_SIZE) { ln_800c1780(GM_PASS); }
GM_HLE_INT (fn_800C17A0, A(0), OBJ_SIZE) { ln_800c17a0(GM_PASS); }
GM_HLE_INT (fn_800C1810, A(0), OBJ_SIZE) { ln_800c1810(GM_PASS); }
GM_HLE_INT (fn_800C18B0, A(0), OBJ_SIZE) { ln_800c18b0(GM_PASS); }
GM_HLE_INT (fn_800C19E0, A(0), OBJ_SIZE) { ln_800c19e0(GM_PASS); }
GM_HLE_INT (fn_800C1A40, A(0), OBJ_SIZE) { ln_800c1a40(GM_PASS); }
GM_HLE_INT (fn_800C1A90, A(0), OBJ_SIZE) { ln_800c1a90(GM_PASS); }
GM_HLE_INT (fn_800C1C80, A(0), OBJ_SIZE) { ln_800c1c80(GM_PASS); }
GM_HLE_INT (fn_800C1E10, A(0), OBJ_SIZE) { ln_800c1e10(GM_PASS); }
GM_HLE_INT (fn_800C1E90, A(0), OBJ_SIZE) { ln_800c1e90(GM_PASS); }
GM_HLE_INT (fn_800C1F20, A(0), OBJ_SIZE) { ln_800c1f20(GM_PASS); }
GM_HLE_INT (fn_800C2030, A(0), OBJ_SIZE) { ln_800c2030(GM_PASS); }
GM_HLE_INT (fn_800C2070, A(0), OBJ_SIZE) { ln_800c2070(GM_PASS); }
GM_HLE_INT (fn_800C20F0, A(0), OBJ_SIZE) { ln_800c20f0(GM_PASS); }
GM_HLE_INT (fn_800C2160, A(0), OBJ_SIZE) { ln_800c2160(GM_PASS); }
GM_HLE_INT (fn_800C21C0, A(0), OBJ_SIZE) { ln_800c21c0(GM_PASS); }
GM_HLE_INT (fn_800C2220, A(0), OBJ_SIZE) { ln_800c2220(GM_PASS); }
GM_HLE_INT (fn_800C2280, A(0), OBJ_SIZE) { ln_800c2280(GM_PASS); }
GM_HLE_INT (fn_800C22E0, A(0), OBJ_SIZE) { ln_800c22e0(GM_PASS); }
GM_HLE_INT (fn_800C2360, A(0), OBJ_SIZE) { ln_800c2360(GM_PASS); }
GM_HLE_INT (fn_800C23F0, A(0), OBJ_SIZE) { ln_800c23f0(GM_PASS); }
GM_HLE_INT (fn_800C2460, A(0), OBJ_SIZE) { ln_800c2460(GM_PASS); }
GM_HLE_INT (fn_800C24F0, A(0), OBJ_SIZE) { ln_800c24f0(GM_PASS); }
GM_HLE_INT (fn_800C2580, A(0), OBJ_SIZE) { ln_800c2580(GM_PASS); }
GM_HLE_INT (fn_800C2610, A(0), OBJ_SIZE) { ln_800c2610(GM_PASS); }
GM_HLE_INT (fn_800C2690, A(0), OBJ_SIZE) { ln_800c2690(GM_PASS); }
GM_HLE_INT (fn_800C2700, A(0), OBJ_SIZE) { ln_800c2700(GM_PASS); }
GM_HLE_INT (fn_800C27F0, A(0), OBJ_SIZE) { ln_800c27f0(GM_PASS); }
GM_HLE_INT (fn_800C2930, A(0), OBJ_SIZE) { ln_800c2930(GM_PASS); }
GM_HLE_INT (fn_800C2A60, A(0), OBJ_SIZE) { ln_800c2a60(GM_PASS); }
GM_HLE_INT (fn_800C2B90, A(0), OBJ_SIZE) { ln_800c2b90(GM_PASS); }
GM_HLE_INT (fn_800C2CB0, A(0), OBJ_SIZE) { ln_800c2cb0(GM_PASS); }
GM_HLE_INT (fn_800C2DE0, A(0), OBJ_SIZE) { ln_800c2de0(GM_PASS); }
GM_HLE_INT (fn_800C2F20, A(0), OBJ_SIZE) { ln_800c2f20(GM_PASS); }
GM_HLE_INT (fn_800C3050, A(0), OBJ_SIZE) { ln_800c3050(GM_PASS); }
GM_HLE_INT (fn_800C3170, A(0), OBJ_SIZE) { ln_800c3170(GM_PASS); }
GM_HLE_INT (fn_800C3A10, A(0), OBJ_SIZE) { ln_800c3a10(GM_PASS); }
GM_HLE_INT (fn_800C3AD0, A(0), OBJ_SIZE) { ln_800c3ad0(GM_PASS); }
GM_HLE_INT (fn_800C3B10, A(0), OBJ_SIZE) { ln_800c3b10(GM_PASS); }
GM_HLE_INT (fn_800C3B50, A(0), OBJ_SIZE) { ln_800c3b50(GM_PASS); }
GM_HLE_INT (fn_800C3BA0, A(0), OBJ_SIZE) { ln_800c3ba0(GM_PASS); }
GM_HLE_INT (fn_800C3BC0, A(0), OBJ_SIZE) { ln_800c3bc0(GM_PASS); }
GM_HLE_INT (fn_800C3C30, A(0), OBJ_SIZE) { ln_800c3c30(GM_PASS); }
GM_HLE_INT (fn_800C3CA0, A(0), OBJ_SIZE) { ln_800c3ca0(GM_PASS); }
GM_HLE_INT (fn_800C4060, A(0), OBJ_SIZE) { ln_800c4060(GM_PASS); }
GM_HLE_INT (fn_800C43A0, A(0), OBJ_SIZE) { ln_800c43a0(GM_PASS); }
GM_HLE_INT (fn_800C4780, A(0), OBJ_SIZE) { ln_800c4780(GM_PASS); }
GM_HLE_INT (fn_800C4B50, A(0), OBJ_SIZE) { ln_800c4b50(GM_PASS); }
GM_HLE_INT (fn_800C4C50, A(0), OBJ_SIZE) { ln_800c4c50(GM_PASS); }
GM_HLE_INT (fn_800C4D50, A(0), OBJ_SIZE) { ln_800c4d50(GM_PASS); }
GM_HLE_INT (fn_800C4E50, A(0), OBJ_SIZE) { ln_800c4e50(GM_PASS); }
GM_HLE_INT (fn_800C4F50, A(0), OBJ_SIZE) { ln_800c4f50(GM_PASS); }
GM_HLE_INT (fn_800C5080, A(0), OBJ_SIZE) { ln_800c5080(GM_PASS); }
GM_HLE_INT (fn_800C51A0, A(0), OBJ_SIZE) { ln_800c51a0(GM_PASS); }
GM_HLE_INT (fn_800C52E0, A(0), OBJ_SIZE) { ln_800c52e0(GM_PASS); }
GM_HLE_INT (fn_800C5410, A(0), OBJ_SIZE) { ln_800c5410(GM_PASS); }
GM_HLE_INT (fn_800C5550, A(0), OBJ_SIZE) { ln_initializeState_Idle(GM_PASS); }
GM_HLE_INT (fn_800C5560, A(0), OBJ_SIZE) { ln_finalizeState_Idle(GM_PASS); }
GM_HLE_INT (fn_800C5570, A(0), OBJ_SIZE) { ln_executeState_Idle(GM_PASS); }
GM_HLE_INT (fn_800C5580, A(0), OBJ_SIZE) { ln_initializeState_FallDown(GM_PASS); }
GM_HLE_INT (fn_800C5590, A(0), OBJ_SIZE) { ln_finalizeState_FallDown(GM_PASS); }
GM_HLE_INT (fn_800C55A0, A(0), OBJ_SIZE) { ln_executeState_FallDown(GM_PASS); }
GM_HLE_INT (fn_800C55E0, A(0), OBJ_SIZE) { ln_initializeState_Left45(GM_PASS); }
GM_HLE_INT (fn_800C5640, A(0), OBJ_SIZE) { ln_finalizeState_Left45(GM_PASS); }
GM_HLE_INT (fn_800C5650, A(0), OBJ_SIZE) { ln_executeState_Left45(GM_PASS); }
GM_HLE_INT (fn_800C5740, A(0), OBJ_SIZE) { ln_initializeState_Right45(GM_PASS); }
GM_HLE_INT (fn_800C5790, A(0), OBJ_SIZE) { ln_finalizeState_Right45(GM_PASS); }
GM_HLE_INT (fn_800C57A0, A(0), OBJ_SIZE) { ln_executeState_Right45(GM_PASS); }
GM_HLE_INT (fn_800C5890, A(0), OBJ_SIZE) { ln_initializeState_Side(GM_PASS); }
GM_HLE_INT (fn_800C58E0, A(0), OBJ_SIZE) { ln_finalizeState_Side(GM_PASS); }
GM_HLE_INT (fn_800C58F0, A(0), OBJ_SIZE) { ln_executeState_Side(GM_PASS); }
GM_HLE_INT (fn_800C59C0, A(0), OBJ_SIZE) { ln_initializeState_Height(GM_PASS); }
GM_HLE_INT (fn_800C5A10, A(0), OBJ_SIZE) { ln_finalizeState_Height(GM_PASS); }
GM_HLE_INT (fn_800C5A20, A(0), OBJ_SIZE) { ln_executeState_Height(GM_PASS); }
GM_HLE_INT (fn_800C5AF0, A(0), OBJ_SIZE) { ln_initializeState_CornerHeightLine(GM_PASS); }
GM_HLE_INT (fn_800C5B40, A(0), OBJ_SIZE) { ln_finalizeState_CornerHeightLine(GM_PASS); }
GM_HLE_INT (fn_800C5B50, A(0), OBJ_SIZE) { ln_executeState_CornerHeightLine(GM_PASS); }
GM_HLE_INT (fn_800C5C30, A(0), OBJ_SIZE) { ln_initializeState_CornerSideLine(GM_PASS); }
GM_HLE_INT (fn_800C5C80, A(0), OBJ_SIZE) { ln_finalizeState_CornerSideLine(GM_PASS); }
GM_HLE_INT (fn_800C5C90, A(0), OBJ_SIZE) { ln_executeState_CornerSideLine(GM_PASS); }
GM_HLE_INT (fn_800C5D70, A(0), OBJ_SIZE) { ln_initializeState_Left30Left(GM_PASS); }
GM_HLE_INT (fn_800C5DE0, A(0), OBJ_SIZE) { ln_finalizeState_Left30Left(GM_PASS); }
GM_HLE_INT (fn_800C5DF0, A(0), OBJ_SIZE) { ln_executeState_Left30Left(GM_PASS); }
GM_HLE_INT (fn_800C5F80, A(0), OBJ_SIZE) { ln_initializeState_Left30Right(GM_PASS); }
GM_HLE_INT (fn_800C5FF0, A(0), OBJ_SIZE) { ln_finalizeState_Left30Right(GM_PASS); }
GM_HLE_INT (fn_800C6000, A(0), OBJ_SIZE) { ln_executeState_Left30Right(GM_PASS); }
GM_HLE_INT (fn_800C6190, A(0), OBJ_SIZE) { ln_initializeState_Right30Left(GM_PASS); }
GM_HLE_INT (fn_800C61F0, A(0), OBJ_SIZE) { ln_finalizeState_Right30Left(GM_PASS); }
GM_HLE_INT (fn_800C6200, A(0), OBJ_SIZE) { ln_executeState_Right30Left(GM_PASS); }
GM_HLE_INT (fn_800C63A0, A(0), OBJ_SIZE) { ln_initializeState_Right30Right(GM_PASS); }
GM_HLE_INT (fn_800C6400, A(0), OBJ_SIZE) { ln_finalizeState_Right30Right(GM_PASS); }
GM_HLE_INT (fn_800C6410, A(0), OBJ_SIZE) { ln_executeState_Right30Right(GM_PASS); }
GM_HLE_INT (fn_800C65B0, A(0), OBJ_SIZE) { ln_initializeState_Left60Up(GM_PASS); }
GM_HLE_INT (fn_800C6620, A(0), OBJ_SIZE) { ln_finalizeState_Left60Up(GM_PASS); }
GM_HLE_INT (fn_800C6630, A(0), OBJ_SIZE) { ln_executeState_Left60Up(GM_PASS); }
GM_HLE_INT (fn_800C67D0, A(0), OBJ_SIZE) { ln_initializeState_Left60Down(GM_PASS); }
GM_HLE_INT (fn_800C6840, A(0), OBJ_SIZE) { ln_finalizeState_Left60Down(GM_PASS); }
GM_HLE_INT (fn_800C6850, A(0), OBJ_SIZE) { ln_executeState_Left60Down(GM_PASS); }
GM_HLE_INT (fn_800C69F0, A(0), OBJ_SIZE) { ln_initializeState_Right60Down(GM_PASS); }
GM_HLE_INT (fn_800C6A60, A(0), OBJ_SIZE) { ln_finalizeState_Right60Down(GM_PASS); }
GM_HLE_INT (fn_800C6A70, A(0), OBJ_SIZE) { ln_executeState_Right60Down(GM_PASS); }
GM_HLE_INT (fn_800C6C10, A(0), OBJ_SIZE) { ln_initializeState_Right60Up(GM_PASS); }
GM_HLE_INT (fn_800C6C70, A(0), OBJ_SIZE) { ln_finalizeState_Right60Up(GM_PASS); }
GM_HLE_INT (fn_800C6C80, A(0), OBJ_SIZE) { ln_executeState_Right60Up(GM_PASS); }
GM_HLE_INT (fn_800C6E20, A(0), OBJ_SIZE) { ln_initializeState_Circle(GM_PASS); }
GM_HLE_INT (fn_800C6E60, A(0), OBJ_SIZE) { ln_finalizeState_Circle(GM_PASS); }
GM_HLE_INT (fn_800C6E70, A(0), OBJ_SIZE) { ln_executeState_Circle(GM_PASS); }
GM_HLE_INT (fn_800C6F00, A(0), OBJ_SIZE) { ln_initializeState_Circle2x2Leftup(GM_PASS); }
GM_HLE_INT (fn_800C6F40, A(0), OBJ_SIZE) { ln_finalizeState_Circle2x2Leftup(GM_PASS); }
GM_HLE_INT (fn_800C6F50, A(0), OBJ_SIZE) { ln_executeState_Circle2x2Leftup(GM_PASS); }
GM_HLE_INT (fn_800C6F60, A(0), OBJ_SIZE) { ln_initializeState_Circle2x2Rightup(GM_PASS); }
GM_HLE_INT (fn_800C6FA0, A(0), OBJ_SIZE) { ln_finalizeState_Circle2x2Rightup(GM_PASS); }
GM_HLE_INT (fn_800C6FB0, A(0), OBJ_SIZE) { ln_executeState_Circle2x2Rightup(GM_PASS); }
GM_HLE_INT (fn_800C6FC0, A(0), OBJ_SIZE) { ln_initializeState_Circle2x2LeftDown(GM_PASS); }
GM_HLE_INT (fn_800C7000, A(0), OBJ_SIZE) { ln_finalizeState_Circle2x2LeftDown(GM_PASS); }
GM_HLE_INT (fn_800C7010, A(0), OBJ_SIZE) { ln_executeState_Circle2x2LeftDown(GM_PASS); }
GM_HLE_INT (fn_800C7020, A(0), OBJ_SIZE) { ln_initializeState_Circle2x2RightDown(GM_PASS); }
GM_HLE_INT (fn_800C7060, A(0), OBJ_SIZE) { ln_finalizeState_Circle2x2RightDown(GM_PASS); }
GM_HLE_INT (fn_800C7070, A(0), OBJ_SIZE) { ln_executeState_Circle2x2RightDown(GM_PASS); }
GM_HLE_INT (fn_800C7080, A(0), OBJ_SIZE) { ln_initializeState_Circle4x4Rightup(GM_PASS); }
GM_HLE_INT (fn_800C70C0, A(0), OBJ_SIZE) { ln_finalizeState_Circle4x4Rightup(GM_PASS); }
GM_HLE_INT (fn_800C70D0, A(0), OBJ_SIZE) { ln_executeState_Circle4x4Rightup(GM_PASS); }
GM_HLE_INT (fn_800C70E0, A(0), OBJ_SIZE) { ln_initializeState_Circle4x4LeftUp(GM_PASS); }
GM_HLE_INT (fn_800C7120, A(0), OBJ_SIZE) { ln_finalizeState_Circle4x4LeftUp(GM_PASS); }
GM_HLE_INT (fn_800C7130, A(0), OBJ_SIZE) { ln_executeState_Circle4x4LeftUp(GM_PASS); }
GM_HLE_INT (fn_800C7140, A(0), OBJ_SIZE) { ln_initializeState_Circle4x4LeftDown(GM_PASS); }
GM_HLE_INT (fn_800C7180, A(0), OBJ_SIZE) { ln_finalizeState_Circle4x4LeftDown(GM_PASS); }
GM_HLE_INT (fn_800C7190, A(0), OBJ_SIZE) { ln_executeState_Circle4x4LeftDown(GM_PASS); }
GM_HLE_INT (fn_800C71A0, A(0), OBJ_SIZE) { ln_initializeState_Circle4x4RightDown(GM_PASS); }
GM_HLE_INT (fn_800C71E0, A(0), OBJ_SIZE) { ln_finalizeState_Circle4x4RightDown(GM_PASS); }
GM_HLE_INT (fn_800C71F0, A(0), OBJ_SIZE) { ln_executeState_Circle4x4RightDown(GM_PASS); }
GM_HLE_INT (fn_800C7200, A(0), OBJ_SIZE) { ln_800c7200(GM_PASS); }
GM_HLE_INT (fn_800C7220, A(0), OBJ_SIZE) { ln_800c7220(GM_PASS); }
GM_HLE_INT (fn_800C7290, A(0), OBJ_SIZE) { ln_800c7290(GM_PASS); }
GM_HLE_INT (fn_800C72B0, A(0), OBJ_SIZE) { ln_800c72b0(GM_PASS); }
GM_HLE_INT (fn_800C7310, A(0), OBJ_SIZE) { ln_800c7310(GM_PASS); }
GM_HLE_INT (fn_800C7330, A(0), OBJ_SIZE) { ln_800c7330(GM_PASS); }
GM_HLE_INT (fn_800C7390, A(0), OBJ_SIZE) { ln_800c7390(GM_PASS); }
GM_HLE_INT (fn_800C73A0, A(0), OBJ_SIZE) { ln_800c73a0(GM_PASS); }
GM_HLE_INT (fn_800C73C0, A(0), OBJ_SIZE) { ln_800c73c0(GM_PASS); }
GM_HLE_INT (fn_800C73E0, A(0), OBJ_SIZE) { ln_800c73e0(GM_PASS); }
GM_HLE_INT (fn_800C7400, A(0), OBJ_SIZE) { ln_800c7400(GM_PASS); }
GM_HLE_INT (fn_800C7420, A(0), OBJ_SIZE) { ln_800c7420(GM_PASS); }
GM_HLE_INT (fn_800C7440, A(0), OBJ_SIZE) { ln_800c7440(GM_PASS); }
GM_HLE_INT (fn_800C7460, A(0), OBJ_SIZE) { ln_800c7460(GM_PASS); }
GM_HLE_INT (fn_800C7480, A(0), OBJ_SIZE) { ln_800c7480(GM_PASS); }
GM_HLE_INT (fn_800C7490, A(0), OBJ_SIZE) { ln_800c7490(GM_PASS); }
GM_HLE_INT (fn_800C74A0, A(0), OBJ_SIZE) { ln_800c74a0(GM_PASS); }
GM_HLE_INT (fn_800C74B0, A(0), OBJ_SIZE) { ln_800c74b0(GM_PASS); }
GM_HLE_INT (fn_800C74C0, A(0), OBJ_SIZE) { ln_800c74c0(GM_PASS); }
GM_HLE_INT (fn_800C74D0, A(0), OBJ_SIZE) { ln_800c74d0(GM_PASS); }
GM_HLE_INT (fn_800C74E0, A(0), OBJ_SIZE) { ln_800c74e0(GM_PASS); }
GM_HLE_INT (fn_800C74F0, A(0), OBJ_SIZE) { ln_800c74f0(GM_PASS); }
GM_HLE_INT (fn_800C7500, A(0), OBJ_SIZE) { ln_800c7500(GM_PASS); }
GM_HLE_INT (fn_800C7510, A(0), OBJ_SIZE) { ln_800c7510(GM_PASS); }
GM_HLE_INT (fn_800C75B0, 0, 0) { ln_sinit(GM_PASS); }
GM_HLE_INT (fn_800EA630, A(0), OBJ_SIZE) { wa_800ea630(GM_PASS); }
GM_HLE_INT (fn_800EA6D0, A(0), OBJ_SIZE) { wa_800ea6d0(GM_PASS); }
GM_HLE_INT (fn_800EA6F0, A(0), OBJ_SIZE) { wa_800ea6f0(GM_PASS); }
GM_HLE_INT (fn_800EA7D0, A(0), OBJ_SIZE) { wa_800ea7d0(GM_PASS); }
GM_HLE_INT (fn_800EA8D0, A(0), OBJ_SIZE) { wa_800ea8d0(GM_PASS); }
GM_HLE_INT (fn_800EA980, A(0), OBJ_SIZE) { wa_800ea980(GM_PASS); }
GM_HLE_INT (fn_800EAA00, A(0), OBJ_SIZE) { wa_800eaa00(GM_PASS); }
GM_HLE_INT (fn_800EAA70, A(0), OBJ_SIZE) { wa_800eaa70(GM_PASS); }
GM_HLE_INT (fn_800EAAC0, A(0), OBJ_SIZE) { wa_800eaac0(GM_PASS); }
GM_HLE_INT (fn_800EAB20, A(0), OBJ_SIZE) { wa_800eab20(GM_PASS); }
GM_HLE_INT (fn_800EAD90, A(0), OBJ_SIZE) { wa_800ead90(GM_PASS); }
GM_HLE_INT (fn_800EAE90, A(0), OBJ_SIZE) { wa_800eae90(GM_PASS); }
GM_HLE_INT (fn_800EAF90, A(0), OBJ_SIZE) { wa_800eaf90(GM_PASS); }
GM_HLE_INT (fn_800EB040, A(0), OBJ_SIZE) { wa_800eb040(GM_PASS); }
GM_HLE_INT (fn_800EB290, A(0), OBJ_SIZE) { wa_800eb290(GM_PASS); }
GM_HLE_INT (fn_800EB410, A(0), OBJ_SIZE) { wa_800eb410(GM_PASS); }
GM_HLE_INT (fn_800EB4C0, A(0), OBJ_SIZE) { wa_800eb4c0(GM_PASS); }
GM_HLE_INT (fn_800EB5C0, A(0), OBJ_SIZE) { wa_800eb5c0(GM_PASS); }
GM_HLE_INT (fn_800EB640, A(0), OBJ_SIZE) { wa_800eb640(GM_PASS); }
GM_HLE_INT (fn_800EB6B0, A(0), OBJ_SIZE) { wa_800eb6b0(GM_PASS); }
GM_HLE_INT (fn_800EB6E0, A(0), OBJ_SIZE) { wa_800eb6e0(GM_PASS); }
GM_HLE_INT (queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi, A(0), OBJ_SIZE) { wa_queryPosition(GM_PASS); }
GM_HLE_INT (fn_800EBAB0, A(0), OBJ_SIZE) { wa_800ebab0(GM_PASS); }
GM_HLE_INT (fn_800EBB30, A(0), OBJ_SIZE) { wa_800ebb30(GM_PASS); }
GM_HLE_INT (fn_800EBB70, A(0), OBJ_SIZE) { wa_800ebb70(GM_PASS); }
GM_HLE_INT (fn_800EBBA0, A(0), OBJ_SIZE) { wa_800ebba0(GM_PASS); }
GM_HLE_INT (fn_800EBBE0, A(0), OBJ_SIZE) { wa_800ebbe0(GM_PASS); }
GM_HLE_INT (fn_800EC3B0, A(0), OBJ_SIZE) { wa_800ec3b0(GM_PASS); }
GM_HLE_INT (fn_800ECAE0, A(0), OBJ_SIZE) { wa_800ecae0(GM_PASS); }
GM_HLE_INT (fn_800EDE10, A(0), OBJ_SIZE) { wa_800ede10(GM_PASS); }
GM_HLE_INT (fn_800EDEB0, A(0), OBJ_SIZE) { wa_800edeb0(GM_PASS); }
GM_HLE_INT (fn_800EDF20, A(0), OBJ_SIZE) { wa_800edf20(GM_PASS); }
GM_HLE_INT (fn_800EDF70, A(0), OBJ_SIZE) { wa_800edf70(GM_PASS); }
GM_HLE_INT (fn_800EE130, A(0), OBJ_SIZE) { ws_800ee130(GM_PASS); }
GM_HLE_INT (fn_800EE170, A(0), OBJ_SIZE) { ws_800ee170(GM_PASS); }
GM_HLE_INT (fn_800EE250, A(0), OBJ_SIZE) { ws_800ee250(GM_PASS); }
GM_HLE_INT (fn_800EE2B0, A(0), OBJ_SIZE) { ws_800ee2b0(GM_PASS); }
GM_HLE_INT (fn_800EE3D0, A(0), OBJ_SIZE) { ws_800ee3d0(GM_PASS); }
GM_HLE_INT (fn_800EE430, A(0), OBJ_SIZE) { ws_800ee430(GM_PASS); }
GM_HLE_INT (fn_800EE470, A(0), OBJ_SIZE) { ws_800ee470(GM_PASS); }
GM_HLE_INT (fn_800EE490, A(0), OBJ_SIZE) { ws_800ee490(GM_PASS); }
GM_HLE_INT (fn_800EE4D0, A(0), OBJ_SIZE) { ws_800ee4d0(GM_PASS); }
GM_HLE_INT (fn_800EE610, A(0), OBJ_SIZE) { ws_800ee610(GM_PASS); }
GM_HLE_INT (fn_800EE850, A(0), OBJ_SIZE) { ws_800ee850(GM_PASS); }
GM_HLE_INT (fn_800EE930, A(0), OBJ_SIZE) { ws_800ee930(GM_PASS); }
GM_HLE_INT (fn_800EE9B0, A(0), OBJ_SIZE) { ws_800ee9b0(GM_PASS); }
GM_HLE_INT (fn_800EEAE0, A(0), OBJ_SIZE) { ws_800eeae0(GM_PASS); }
GM_HLE_INT (fn_800EEE70, A(0), OBJ_SIZE) { ws_800eee70(GM_PASS); }
GM_HLE_INT (fn_800EEE90, A(0), OBJ_SIZE) { ws_800eee90(GM_PASS); }
GM_HLE_INT (fn_800EEFF0, A(0), OBJ_SIZE) { ws_800eeff0(GM_PASS); }
GM_HLE_INT (fn_800EF230, A(0), OBJ_SIZE) { ws_800ef230(GM_PASS); }
GM_HLE_INT (fn_800EF370, A(0), OBJ_SIZE) { ws_800ef370(GM_PASS); }
GM_HLE_INT (fn_800EF430, A(0), OBJ_SIZE) { ws_800ef430(GM_PASS); }
GM_HLE_INT (fn_800EF570, A(0), OBJ_SIZE) { ws_800ef570(GM_PASS); }
GM_HLE_INT (fn_800EF700, A(0), OBJ_SIZE) { ws_800ef700(GM_PASS); }
GM_HLE_INT (fn_800EF770, A(0), OBJ_SIZE) { ws_800ef770(GM_PASS); }
GM_HLE_INT (fn_800EF890, A(0), OBJ_SIZE) { ws_800ef890(GM_PASS); }
GM_HLE_INT (fn_800EF940, A(0), OBJ_SIZE) { ws_800ef940(GM_PASS); }
GM_HLE_INT (fn_800EF9F0, A(0), OBJ_SIZE) { ws_800ef9f0(GM_PASS); }
GM_HLE_INT (fn_800EFAA0, A(0), OBJ_SIZE) { ws_800efaa0(GM_PASS); }
GM_HLE_INT (fn_800EFB50, A(0), OBJ_SIZE) { ws_800efb50(GM_PASS); }
GM_HLE_INT (fn_800EFC70, A(0), OBJ_SIZE) { ws_800efc70(GM_PASS); }
GM_HLE_INT (fn_800EFE10, A(0), OBJ_SIZE) { ws_800efe10(GM_PASS); }
GM_HLE_INT (fn_800EFE20, A(0), OBJ_SIZE) { ws_800efe20(GM_PASS); }
GM_HLE_INT (fn_800EFE60, A(0), OBJ_SIZE) { ws_800efe60(GM_PASS); }
GM_HLE_INT (fn_800EFF30, A(0), OBJ_SIZE) { ws_800eff30(GM_PASS); }
GM_HLE_INT (fn_800F0010, A(0), OBJ_SIZE) { ws_800f0010(GM_PASS); }
GM_HLE_INT (fn_800F0090, A(0), OBJ_SIZE) { ws_800f0090(GM_PASS); }
GM_HLE_INT (fn_800F0170, A(0), OBJ_SIZE) { ws_800f0170(GM_PASS); }
GM_HLE_INT (fn_800F01B0, A(0), OBJ_SIZE) { ws_800f01b0(GM_PASS); }
GM_HLE_INT (fn_800F02C0, A(0), OBJ_SIZE) { ws_800f02c0(GM_PASS); }
GM_HLE_INT (fn_800F0380, A(0), OBJ_SIZE) { ws_800f0380(GM_PASS); }
GM_HLE_INT (fn_800F0440, A(0), OBJ_SIZE) { ws_800f0440(GM_PASS); }
GM_HLE_INT (fn_800F0510, A(0), OBJ_SIZE) { ws_800f0510(GM_PASS); }
GM_HLE_INT (fn_800F0580, A(0), OBJ_SIZE) { ws_800f0580(GM_PASS); }
GM_HLE_INT (fn_800F0630, A(0), OBJ_SIZE) { ws_800f0630(GM_PASS); }
GM_HLE_INT (fn_800F0730, A(0), OBJ_SIZE) { ws_800f0730(GM_PASS); }
GM_HLE_INT (fn_800F0800, A(0), OBJ_SIZE) { ws_800f0800(GM_PASS); }
GM_HLE_INT (fn_800F0860, A(0), OBJ_SIZE) { ws_800f0860(GM_PASS); }
GM_HLE_INT (fn_800F09E0, A(0), OBJ_SIZE) { ws_800f09e0(GM_PASS); }
GM_HLE_INT (fn_800F0AD0, A(0), OBJ_SIZE) { ws_800f0ad0(GM_PASS); }
GM_HLE_INT (fn_800F0B60, A(0), OBJ_SIZE) { ws_800f0b60(GM_PASS); }
GM_HLE_INT (fn_800F0C10, A(0), OBJ_SIZE) { ws_800f0c10(GM_PASS); }
GM_HLE_INT (fn_800F0CC0, A(0), OBJ_SIZE) { ws_800f0cc0(GM_PASS); }
GM_HLE_INT (fn_800F0D50, A(0), OBJ_SIZE) { ws_800f0d50(GM_PASS); }
GM_HLE_INT (fn_800F0E20, A(0), OBJ_SIZE) { ws_800f0e20(GM_PASS); }
GM_HLE_INT (fn_800F0EB0, A(0), OBJ_SIZE) { ws_800f0eb0(GM_PASS); }
GM_HLE_INT (fn_800F0EC0, A(0), OBJ_SIZE) { ws_800f0ec0(GM_PASS); }
GM_HLE_INT (fn_800F0F30, A(0), OBJ_SIZE) { ws_800f0f30(GM_PASS); }
GM_HLE_INT (fn_800F0F70, A(0), OBJ_SIZE) { ws_800f0f70(GM_PASS); }
GM_HLE_INT (fn_800F0FC0, A(0), OBJ_SIZE) { ws_800f0fc0(GM_PASS); }
GM_HLE_INT (fn_800F1040, A(0), OBJ_SIZE) { ws_800f1040(GM_PASS); }
GM_HLE_INT (fn_800F10B0, A(0), OBJ_SIZE) { ws_800f10b0(GM_PASS); }
GM_HLE_INT (fn_800F10D0, A(0), OBJ_SIZE) { ws_800f10d0(GM_PASS); }
GM_HLE_INT (fn_800F1150, A(0), OBJ_SIZE) { ws_800f1150(GM_PASS); }
GM_HLE_INT (fn_800F1160, A(0), OBJ_SIZE) { ws_800f1160(GM_PASS); }
GM_HLE_INT (fn_800F11C0, A(0), OBJ_SIZE) { ws_800f11c0(GM_PASS); }
GM_HLE_INT (fn_800F11D0, A(0), OBJ_SIZE) { ws_800f11d0(GM_PASS); }
GM_HLE_INT (fn_800F11E0, A(0), OBJ_SIZE) { ws_800f11e0(GM_PASS); }
GM_HLE_INT (fn_800F11F0, A(0), OBJ_SIZE) { ws_800f11f0(GM_PASS); }
GM_HLE_INT (fn_800F1390, A(0), OBJ_SIZE) { ws_800f1390(GM_PASS); }
GM_HLE_INT (fn_800F1550, A(0), OBJ_SIZE) { ws_800f1550(GM_PASS); }
GM_HLE_INT (fn_800F1710, A(0), OBJ_SIZE) { ws_800f1710(GM_PASS); }
GM_HLE_INT (fn_800F17B0, A(0), OBJ_SIZE) { ws_800f17b0(GM_PASS); }
GM_HLE_INT (fn_800F1850, A(0), OBJ_SIZE) { ws_800f1850(GM_PASS); }
GM_HLE_INT (fn_800F18B0, 0, 0) { ws_sinit(GM_PASS); }
GM_HLE_INT(fn_800BCEE0, A(0), OBJ_SIZE) { lm_bcee0(GM_PASS); }
