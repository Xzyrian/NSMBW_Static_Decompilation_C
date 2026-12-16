/* gm_yoshi_mdl.c - dYoshiMdl_c (the Yoshi model, a dPyMdlBase_c; 0x800FE1D0-0x800FFFDC) with
 * dWmViewClip_c (0x800FE030-0x800FE04C) and a static id table's checks (0x800FE050-0x800FE1C0) before
 * it in its unit: the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_wm-dol-actors.md). The functions were in gm_wmc_worldmap.c (the transliteration) or
 * recompiled only, and moved here.
 *
 * dYoshiMdl_c (1,028 bytes; vtable 0x8031C280, dPyMdlBase_c's slots - the names below by the slot):
 * the resource files (+ 524 model, + 528 / + 532 animations, + 592 the color's textures), the color
 * (+ 588), the model (+ 596), the joint matrices (48 bytes from + 676), the tongue's length (+ 664),
 * the joint callback (+ 1020: vtable 0x8031C330, + 1024 the model). The Yoshi colors (by use): a
 * bit per color in a static byte. Names from NSMBW-Decomp where they exist, otherwise "(by use)".
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define WM_WORLD_NO         0x8042A24Du /* dScWMap_c::m_WorldNo (r13 - 21555) */
#define WM_MAP_P            0x8042A18Cu /* daWmMap_c::m_instance (r13 - 21748) */
#define WM_PLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance (r13 - 21728) */
#define SE_P                0x8042A27Cu /* dWmSeManager_c::m_pInstance (r13 - 21508) */
#define EF_MGR_P            0x8042A26Cu /* dWmEffectManager_c::m_pInstance (r13 - 21524) */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance (r13 - 22276) */
#define REMOCON_P           0x8042A028u /* dRemoconMng_c::m_instance (r13 - 22104) */
#define STAGE_P             0x8042A1C8u /* dScStage_c::m_instance (r13 - 21688) */
#define YM_SIZE             1028
#define YM_VTABLE           0x8031C280u
#define YM_CB_VTABLE        0x8031C330u
#define YC_SEEN             0x8042A178u /* u8 (by use: a bit per Yoshi color, r13 - 21768) */
#define YC_FLAG             0x8042A180u /* u8 (by use, r13 - 21760) */
#define IDS_P               0x80428C20u /* (by use: the id table, r13 - 27232) */
#define IDS_TABLE           0x8031C7F8u
#define SGI                 0x80315B90u /* dInfo_c::m_startGameInfo */
/* the constants (r2), addresses and fields the bodies use */
#define F_0                 0x8042D05Cu /* 0f (r2 - 24612) */
#define F_0_1               0x8042D070u /* 0.1f (r2 - 24592) */
#define F_0_2               0x8042D074u /* 0.2f (r2 - 24588) */
#define F_0_98              0x8042D07Cu /* 0.98f (r2 - 24580) */
#define F_1                 0x8042D060u /* 1f (r2 - 24608) */
#define F_10                0x8042D08Cu /* 10f (r2 - 24564) */
#define F_1000              0x8042D090u /* 1000f (r2 - 24560) */
#define F_3                 0x8042D064u /* 3f (r2 - 24604) */
#define F_30                0x8042D084u /* 30f (r2 - 24572) */
#define F_4                 0x8042D094u /* 4f (r2 - 24556) */
#define F_5                 0x8042D078u /* 5f (r2 - 24584) */
#define F_60                0x8042D068u /* 60f (r2 - 24600) */
#define F_M16               0x8042D06Cu /* -16f (r2 - 24596) */
#define F_M30               0x8042D088u /* -30f (r2 - 24568) */
#define F_M5000             0x8042D080u /* -5000f (r2 - 24576) */
#define IDS_INIT            0x8042D098u /* (r2 - 24552) u16 */
#define PLAYER_ANIM_STATES  0x802F1350u /* PlayerAnimStates: 36 bytes each, + 8 the animation's name */
#define PM_372              372
#define PM_ANM_340          340
#define PM_ANM_KIND         344
#define PM_COLOR_PARAM      336         /* dPyMdlBase_c (by use) */
#define PM_FLAGS            352
#define PM_FLAGS2           356
#define PM_FLAGS3           380
#define STAGE_COURSE        4621
#define STAGE_WORLD         4620        /* u8 (dScStage_c, by use) */
#define VT_ANM_TEX_PAT      0x80329548u /* m3d::anmTexPat_c's vtable */
#define VT_BANM             0x803295D8u /* m3d::banm_c's vtable */
#define YM_1016             1016
#define YM_520              520         /* (by use) */
#define YM_544              544
#define YM_548              548
#define YM_552              552
#define YM_584              584
#define YM_668              668
#define YM_672              672
#define YM_908              908
#define YM_ANM_CHR          536
#define YM_ANM_NAMES        0x8031C268u /* the animation names (by use) */
#define YM_BODY_ANM         540
#define YM_CB               1020        /* the joint callback (its vtable) */
#define YM_CB_MDL           1024
#define YM_COLOR            588
#define YM_FUNBARI          1012        /* f32 the strain rate */
#define YM_MDL              596         /* m3d::mdl_c */
#define YM_MODE             660
#define YM_MTX              676         /* mMtx_c [7] */
#define YM_NODE_NAMES       0x8031C274u /* the node names (by use) */
#define YM_RES_ANM          528
#define YM_RES_ANM_P        532
#define YM_RES_ARC          524         /* nw4r::g3d::ResFile */
#define YM_RES_NAMES        0x8031C218u /* the resource names (by use: the archive + 64, the model + 80, the colors' textures + 48) */
#define YM_RES_TEX          592
#define YM_TONGUE           664

/* 0x800FE030: dWmViewClip_c::set: the frustum at + 4 (fn_8016DE00) */
static void vc_set(GM_CTX) {
    R(3) = R(3) + 4;
    hle_fn_8016DE00(ctx, base); return;
}

/* 0x800FE040: dWmViewClip_c::CheckClipSphere(sphere): the frustum at + 4 (fn_8016E230) */
static void vc_CheckClipSphere(GM_CTX) {
    R(3) = R(3) + 4;
    hle_fn_8016E230(ctx, base); return;
}

/* 0x800FE050: the static id table (by use: groups of u16 ids, r13 - 27232) */
static void ids_get(GM_CTX) {
    R(3) = gm_u32(IDS_P);
}

/* 0x800FE060: whether every id of every group of kind 0 passes fn_8008F620 (== 1) */
static void ids_allA(GM_CTX) {
    I2_FN(0x800FE060u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    BL(0x800FE078u, hle_fn_800FE050);
    NV_R(31, R(3));
    NV_R(28, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = ld16(base, (R(31) + 0));
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(31) + 4);
        NV_R(26, R(0) + R(30));
        R(0) = ld16(base, (R(30) + R(0)));
        if (CMPS(R(0), 0) == 0) {
            NV_R(29, gm_u32(R(26) + 4));
            NV_R(27, 0);
            for (;;) {
                R(0) = ld16(base, (R(26) + 2));
                if (CMPS(R(27), R(0)) >= 0) break;
                GM_LOOP();
                R(3) = ld16(base, (R(29) + 0));
                BL(0x800FE0B0u, hle_fn_8008F620);
                if (CMPS(R(3), 1) != 0) {
                    R(3) = 0;
                    R(11) = sp + 32;
                    return;
                }
                NV_R(29, R(29) + 2);
                NV_R(27, R(27) + 1);
            }
        }
        NV_R(30, R(30) + 8);
        NV_R(28, R(28) + 1);
    }
    R(3) = 1;
    R(11) = sp + 32;
}

/* 0x800FE110: whether every id of every group of kind 0 but the first passes fn_8008F610 (from the last) */
static void ids_allB(GM_CTX) {
    I2_FN(0x800FE110u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    BL(0x800FE128u, hle_fn_800FE050);
    NV_R(31, R(3));
    NV_R(28, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = ld16(base, (R(31) + 0));
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(31) + 4);
        R(3) = R(0) + R(30);
        R(0) = ld16(base, (R(30) + R(0)));
        if (CMPS(R(0), 0) == 0) {
            R(4) = ld16(base, (R(3) + 2));
            R(3) = gm_u32(R(3) + 4);
            NV_R(27, R(4) - 1);
            R(0) = rotl32(R(27), 1) & 0xFFFFFFFEu;
            NV_R(29, R(3) + R(0));
            for (;;) {
                if (CMPS(R(27), 0) < 0) break;
                GM_LOOP();
                R(3) = ld16(base, (R(29) + 0));
                BL(0x800FE16Cu, hle_fn_8008F610);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                    R(11) = sp + 32;
                    return;
                }
                NV_R(29, R(29) - 2);
                NV_R(27, R(27) - 1);
            }
        }
        NV_R(30, R(30) + 8);
        NV_R(28, R(28) + 1);
    }
    R(3) = 1;
    R(11) = sp + 32;
}

/* 0x800FE1C0: (empty) */
static void ids_nop(GM_CTX) {
    return;
}

/* 0x800FE1D0: dYoshiMdl_c::dYoshiMdl_c: dPyMdlBase_c, the resources and the model cleared, the joint callback (+ 1020) */
static void ym_ctor(GM_CTX) {
    I2_FN(0x800FE1D0u);
    NV_R(30, R(3));
    BL(0x800FE1ECu, hle_fn_800D5330);
    NV_R(31, 0);
    gm_set_u32(R(30) + YM_RES_ARC, R(31));
    R(3) = YM_VTABLE;
    R(4) = VT_BANM;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(30) + 556;
    gm_set_u32(R(30) + YM_RES_ANM, R(31));
    gm_set_u32(R(30) + YM_RES_ANM_P, R(31));
    gm_set_u32(R(30) + YM_ANM_CHR, R(31));
    gm_set_u32(R(30) + YM_BODY_ANM, R(31));
    gm_set_u32(R(30) + YM_544, R(4));
    gm_set_u32(R(30) + YM_548, R(31));
    gm_set_u32(R(30) + YM_552, R(31));
    BL(0x800FE22Cu, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(30) + YM_584, R(31));
    R(3) = VT_ANM_TEX_PAT;
    gm_set_u32(R(30) + YM_544, R(3));
    R(3) = R(30) + YM_MDL;
    gm_set_u32(R(30) + YM_COLOR, R(31));
    gm_set_u32(R(30) + YM_RES_TEX, R(31));
    BL(0x800FE24Cu, hle___ct__Q23m3d5mdl_cFv);
    LFS(0, F_0);
    R(4) = YM_CB_VTABLE;
    gm_set_u32(R(30) + YM_MODE, R(31));
    R(3) = R(30);
    STFS(R(30) + YM_TONGUE, 0);
    STFS(R(30) + YM_668, 0);
    gm_set_u32(R(30) + YM_672, R(31));
    STFS(R(30) + YM_FUNBARI, 0);
    STFS(R(30) + YM_1016, 0);
    gm_set_u32(R(30) + YM_CB, R(4));
    gm_set_u32(R(30) + YM_CB_MDL, R(30));
}

/* 0x800FE2A0: the joint callback's destructor (this, flags) */
static void ym_cb_dtor(GM_CTX) {
    I2_FN(0x800FE2A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x800FE2C8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x800FE2E0: dYoshiMdl_c::~dYoshiMdl_c (this, flags) */
static void ym_dtor(GM_CTX) {
    I2_FN(0x800FE2E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x254u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            BL(0x800FE314u, hle___dt__Q23m3d5mdl_cFv);
        }
        R(3) = R(30) + YM_544;
        R(4) = -1;
        BL(0x800FE320u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x800FE32Cu, hle_fn_800D54E0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800FE33Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800FE360: createModel: the color (+ 336 -> + 588, + 336 = 255), the resources, the model */
static void ym_createModel(GM_CTX) {
    I2_FN(0x800FE360u);
    R(0) = 255;
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + PM_COLOR_PARAM);
    gm_set_u32(R(3) + YM_COLOR, R(4));
    gm_set_u8(R(3) + PM_COLOR_PARAM, (uint8_t)R(0));
    BL(0x800FE388u, hle_fn_800FE400);
    R(3) = R(31);
    BL(0x800FE390u, hle_fn_800FE560);
}

/* 0x800FE3B0: initialize: getBodyMdl, the joint callback set on it */
static void ym_initialize(GM_CTX) {
    I2_FN(0x800FE3B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE3D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(31) + YM_CB;
    BL(0x800FE3DCu, hle_fn_8016A000);
}

/* 0x800FE3F0: getBodyMdl: + 596 */
static void ym_getBodyMdl(GM_CTX) {
    R(3) = R(3) + YM_MDL;
}

/* 0x800FE400: the resource files (the model, two animation files, the color's texture file) and the materials' textures */
static void ym_loadRes(GM_CTX) {
    I2_FN(0x800FE400u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, YM_RES_NAMES);
    R(4) = gm_u32(R(13) - 22088);
    R(5) = R(30) + 64;
    R(3) = R(4) + 4;
    R(4) = R(13) - 27312;
    BL(0x800FE434u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + YM_RES_ARC, R(3));
    R(5) = R(30) + 64;
    R(4) = R(13) - 27304;
    R(3) = gm_u32(R(13) - 22088);
    R(3) = R(3) + 4;
    BL(0x800FE44Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + YM_RES_ANM, R(3));
    R(5) = R(30) + 64;
    R(4) = R(13) - 27296;
    R(3) = gm_u32(R(13) - 22088);
    R(3) = R(3) + 4;
    BL(0x800FE464u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + YM_RES_ANM_P, R(3));
    R(3) = R(30) + 48;
    R(0) = gm_u32(R(31) + YM_COLOR);
    R(5) = R(30) + 64;
    R(6) = gm_u32(R(13) - 22088);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    BL(0x800FE488u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + YM_RES_TEX, R(3));
    R(3) = R(31) + YM_RES_ARC;
    R(4) = R(30) + 80;
    BL(0x800FE498u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = sp + 36;
        BL(0x800FE538u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(30), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(30);
        R(3) = sp + 36;
        BL(0x800FE4B0u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        gm_set_u32(sp + 32, R(3));
        R(0) = gm_u32(R(3) + 48);
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(3) + R(0);
        } else {
            R(4) = 0;
        }
        R(6) = R(3) + 324;
        R(0) = R(3) + 64;
        gm_set_u32(sp + 28, R(4));
        R(3) = sp + 28;
        R(4) = sp + 24;
        R(5) = sp + 20;
        gm_set_u32(sp + 20, R(6));
        gm_set_u32(sp + 24, R(0));
        BL(0x800FE4F0u, hle_fn_8023E650);
        R(7) = gm_u32(sp + 32);
        R(3) = sp + 28;
        R(4) = sp + 16;
        R(5) = sp + 12;
        R(6) = R(7) + 324;
        R(0) = R(7) + 64;
        gm_set_u32(sp + 8, R(6));
        R(6) = sp + 8;
        gm_set_u32(sp + 12, R(0));
        R(0) = gm_u32(R(31) + YM_RES_TEX);
        gm_set_u32(sp + 16, R(0));
        BL(0x800FE520u, hle_fn_8023E390);
        R(3) = sp + 32;
        R(4) = 0;
        BL(0x800FE52Cu, hle_fn_8023CAE0);
        NV_R(30, R(30) + 1);
    }
}

/* 0x800FE560: the model, its animations and texture pattern animations */
static void ym_createMdl(GM_CTX) {
    I2_FN(0x800FE560u);
    gptr sp = gm_frame_sp;
    R(4) = YM_ANM_NAMES;
    NV_R(29, R(3));
    R(3) = R(3) + YM_RES_ARC;
    BL(0x800FE58Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(12) = gm_u32(R(29) + 0);
    NV_R(30, R(3));
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE5A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 36, R(30));
    R(4) = sp + 36;
    R(5) = R(29) + 4;
    R(6) = 2163;
    R(7) = 1;
    R(8) = 0;
    BL(0x800FE5C0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE5D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(3);
    R(3) = R(29);
    BL(0x800FE5E0u, hle_fn_800D5B90);
    R(3) = R(29) + YM_RES_ANM;
    R(4) = R(13) - 27288;
    BL(0x800FE5ECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 40;
    R(4) = sp + 32;
    gm_set_u32(sp + 32, R(30));
    R(5) = sp + 28;
    R(6) = R(29) + 4;
    R(7) = 0;
    BL(0x800FE610u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 96;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(30));
    R(6) = R(29) + 4;
    R(7) = 0;
    BL(0x800FE630u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 16, R(30));
    R(3) = R(29) + 152;
    R(4) = sp + 16;
    R(6) = R(29) + 4;
    R(5) = 2;
    R(7) = 0;
    BL(0x800FE64Cu, hle_fn_80165520);
    LFS(1, F_1);
    R(3) = R(29) + 152;
    R(5) = R(29) + 40;
    R(4) = 0;
    BL(0x800FE660u, hle_fn_801656C0);
    LFS(1, F_1);
    R(3) = R(29) + 152;
    R(5) = R(29) + 96;
    R(4) = 1;
    BL(0x800FE674u, hle_fn_801656C0);
    R(3) = R(29) + YM_RES_TEX;
    R(4) = R(13) - 27280;
    BL(0x800FE680u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 48, R(3));
    R(3) = sp + 48;
    BL(0x800FE68Cu, hle_fn_8023F890);
    R(0) = gm_u32(R(29) + YM_RES_TEX);
    R(3) = sp + 48;
    gm_set_u32(sp + 44, R(0));
    R(4) = sp + 44;
    BL(0x800FE6A0u, hle_fn_8023F720);
    R(0) = gm_u32(sp + 48);
    R(3) = R(29) + YM_544;
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 4;
    gm_set_u32(sp + 12, R(30));
    R(7) = 0;
    R(8) = 1;
    BL(0x800FE6C8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(sp + 48);
    R(3) = R(29);
    gm_set_u32(sp + 40, R(0));
    R(12) = gm_u32(R(29) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE6E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(3);
    R(3) = R(29) + YM_544;
    R(5) = sp + 40;
    R(6) = 0;
    R(7) = 4;
    BL(0x800FE6FCu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE710u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(29) + YM_544;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE724u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, F_60);
    BL(0x800FE72Cu, hle_fn_800B2F10);
    LFS(0, F_3);
    FS(0, F(0) + F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 60);
    gm_set_u32(R(29) + PM_372, R(0));
}

/* 0x800FE760: _calc: the matrices, the tongue / head (ym_head, ym_tongue) */
static void ym_calc(GM_CTX) {
    I2_FN(0x800FE760u);
    gptr sp = gm_frame_sp;
    R(5) = 15;
    R(4) = sp + 56;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE790u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = sp + 56;
    R(4) = R(30) + 204;
    BL(0x800FE79Cu, hle_fn_8016F130);
    LFS(1, F_0);
    R(3) = sp + 8;
    LFS(2, F_M16);
    FU(3) = FU(1);
    BL(0x800FE7B0u, PSMTXTrans_801C0BD0);
    R(3) = sp + 56;
    R(4) = sp + 8;
    R(5) = R(3);
    BL(0x800FE7C0u, PSMTXConcat_801C0540);
    R(3) = sp + 56;
    R(4) = R(30) + 192;
    BL(0x800FE7CCu, hle_fn_8016F130);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE7E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(4) = R(30) + 216;
    BL(0x800FE7ECu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(0) = 1;
    gm_set_u32(R(30) + YM_520, R(0));
    R(3) = R(31);
    R(4) = 0;
    BL(0x800FE800u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x800FE808u, hle_fn_800FF740);
    R(3) = R(30);
    BL(0x800FE810u, hle_fn_800FFC40);
}

/* 0x800FE830: calc2 */
static void ym_calc2(GM_CTX) {
    I2_FN(0x800FE830u);
    R(0) = 2;
    NV_R(31, R(3));
    gm_set_u32(R(3) + YM_520, R(0));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE85Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0;
    BL(0x800FE864u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = gm_u32(R(31) + PM_FLAGS3);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PM_FLAGS3);
        R(0) = R(0) & 0xFFFFFFDFu;
        gm_set_u32(R(31) + PM_FLAGS3, R(0));
    } else {
        LFS(1, F_0);
        R(3) = R(31) + YM_FUNBARI;
        LFS(2, F_0_1);
        BL(0x800FE890u, hle_fn_8015F470);
    }
    R(0) = gm_u32(R(31) + YM_MODE);
    LFS(1, F_0);
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(31) + PM_FLAGS);
        R(0) = R(0) & 0x2000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + PM_ANM_KIND);
            if (CMPS(R(0), 97) != 0) {
                if (CMPS(R(0), 100) != 0) {
                    LFS(1, F_1);
                }
            }
        }
    }
    LFS(2, F_0_2);
    R(3) = R(31) + YM_1016;
    BL(0x800FE8D0u, hle_fn_8015F470);
}

/* 0x800FE8F0: play: the texture pattern animations */
static void ym_play(GM_CTX) {
    I2_FN(0x800FE8F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 40);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 40;
    { ctx->lr = 0x800FE918u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31) + 96;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE92Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE940u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE950u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + PM_372);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + PM_372, R(0));
    } else {
        R(3) = R(31) + YM_544;
        R(4) = 0;
        BL(0x800FE974u, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, F_60);
            BL(0x800FE984u, hle_fn_800B2F10);
            LFS(0, F_3);
            R(3) = R(31) + YM_544;
            R(4) = 0;
            FS(0, F(0) + F(1));
            LFS(1, F_0);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            gm_set_u32(R(31) + PM_372, R(0));
            BL(0x800FE9ACu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        }
    }
    R(12) = gm_u32(R(31) + YM_544);
    R(3) = R(31) + YM_544;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FE9C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800FE9E0: draw */
static void ym_draw(GM_CTX) {
    I2_FN(0x800FE9E0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + YM_MODE);
    if (CMPS(R(0), 2) == 0) {
        NV_R(31, 1);
    }
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEA20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = R(31);
    R(4) = 24;
    BL(0x800FEA2Cu, hle_fn_8000D660);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEA40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEA50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEA64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(3);
    R(3) = R(30);
    BL(0x800FEA70u, hle_fn_800D5B90);
}

/* 0x800FEA90: setAnm: dPyMdlBase_c's (a tail call) */
static void ym_setAnm(GM_CTX) {
    hle_StartAnimOrig(ctx, base); return;
}

/* 0x800FEAA0: setPersonalAnm */
static void ym_setPersonalAnm(GM_CTX) {
    I2_FN(0x800FEAA0u);
    R(0) = ((int32_t)R(4) * 36);
    NV_R(31, R(6));
    R(4) = PLAYER_ANIM_STATES;
    R(4) = R(4) + R(0);
    R(4) = gm_u32(R(4) + 8);
    NV_R(30, R(5));
    NV_R(29, R(3));
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + YM_RES_ANM_P;
        BL(0x800FEAE8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        gm_set_u32(R(30) + 0, R(3));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PM_FLAGS);
            R(0) = R(0) | 0x100000u;
            gm_set_u32(R(29) + PM_FLAGS, R(0));
        }
        R(0) = gm_u32(R(29) + PM_FLAGS2);
        R(3) = 1;
        R(0) = R(0) | 0x100000u;
        gm_set_u32(R(29) + PM_FLAGS2, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x800FEB40: _setFootAnm(anm, mode, rate, frame, blend) */
static void ym_setFootAnm(GM_CTX) {
    I2_FN(0x800FEB40u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(3);
    FU(30) = FU(2);
    FU(29) = FU(1);
    NV_R(31, R(3) + 40);
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + YM_ANM_CHR, R(0));
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(sp + 8, R(0));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEB9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(3);
    R(3) = R(31);
    R(6) = R(30);
    R(5) = sp + 8;
    BL(0x800FEBB0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(29);
    R(3) = R(31);
    BL(0x800FEBBCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    FU(1) = FU(30);
    R(3) = R(31);
    BL(0x800FEBC8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEBDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(1) = FU(31);
    R(4) = R(29) + 152;
    BL(0x800FEBE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x800FEC10: _setBodyAnm(anm, mode, rate, frame, blend): the body's own animation (kinds 96 - 101 -> 102 - 107) */
static void ym_setBodyAnm(GM_CTX) {
    I2_FN(0x800FEC10u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(3);
    FU(30) = FU(2);
    FU(29) = FU(1);
    NV_R(31, -1);
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + PM_FLAGS2);
    R(4) = gm_u32(R(4) + 0);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    gm_set_u32(R(3) + YM_BODY_ANM, R(4));
    NV_R(30, gm_u32(R(3) + PM_ANM_KIND));
    if (!CR_BIT(ctx, 2) && (R(0) = gm_u32(R(3) + PM_FLAGS) & 0x400u, CR0(ctx, R(0)), !CR_BIT(ctx, 2))) {
        static const int kinds[] = { 96, 97, 98, 99, 100, 101 };
        R(0) = gm_u32(R(3) + PM_ANM_KIND);
        const int k = wm_chain(GM_PASS, R(0), kinds, 6);
        if (k >= 0) R(31) = 102 + k;
        if (CMPS(R(31), -1) != 0) {
            R(0) = ((int32_t)R(31) * 36);
            R(3) = R(3) + YM_RES_ANM_P;
            R(4) = PLAYER_ANIM_STATES;
            R(4) = R(4) + R(0);
            R(4) = gm_u32(R(4) + 8);
            BL(0x800FECFCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(R(28) + YM_BODY_ANM, R(3));
            NV_R(30, R(31));
        }
    }
    R(0) = gm_u32(R(28) + YM_BODY_ANM);
    R(3) = R(28);
    gm_set_u32(sp + 8, R(0));
    NV_R(31, R(28) + 96);
    R(12) = gm_u32(R(28) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FED24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(3);
    R(3) = R(31);
    R(6) = R(29);
    R(5) = sp + 8;
    BL(0x800FED38u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(29);
    R(3) = R(31);
    BL(0x800FED44u, hle_setUpdateRate__Q23m3d6banm_cFf);
    FU(1) = FU(30);
    R(3) = R(31);
    BL(0x800FED50u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(28) + 0);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FED64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(1) = FU(31);
    R(4) = R(28) + 152;
    BL(0x800FED70u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = gm_u32(R(28) + 36);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(30), -1) == 0) {
            NV_R(30, gm_u32(R(28) + PM_ANM_340));
        }
        FU(1) = FU(29);
        R(4) = R(30);
        FU(2) = FU(31);
        FU(3) = FU(30);
        BL(0x800FED9Cu, hle_fn_800D65E0);
    }
}

/* 0x800FEDD0: releaseBodyAnm */
static void ym_releaseBodyAnm(GM_CTX) {
    I2_FN(0x800FEDD0u);
    gptr sp = gm_frame_sp;
    R(5) = -1;
    R(4) = PLAYER_ANIM_STATES;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PM_ANM_340);
    gm_set_u32(R(3) + PM_ANM_KIND, R(5));
    R(0) = ((int32_t)R(0) * 36);
    NV_R(31, R(4) + R(0));
    R(0) = gm_u32(R(31) + 32);
    gm_set_u32(R(3) + PM_FLAGS2, R(0));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEE2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 0);
    BL(0x800FEE34u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30);
    R(5) = sp + 8;
    R(6) = 1;
    R(12) = gm_u32(R(30) + 0);
    R(4) = gm_u32(R(30) + PM_ANM_340);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEE58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + PM_FLAGS);
    LFS(30, F_5);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(30, F_0);
    }
    R(3) = R(30) + 40;
    BL(0x800FEE74u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(31) = FU(1);
    R(3) = R(30) + 40;
    BL(0x800FEE80u, hle_getUpdateRate__Q23m3d6banm_cFv);
    R(12) = gm_u32(R(30) + 0);
    FU(2) = FU(31);
    FU(3) = FU(30);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 116);
    R(4) = sp + 8;
    R(5) = gm_u8(R(30) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEEA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800FEED0: setAnmBind */
static void ym_setAnmBind(GM_CTX) {
    I2_FN(0x800FEED0u);
    gptr sp = gm_frame_sp;
    R(4) = YM_ANM_NAMES;
    NV_R(29, R(3));
    R(3) = R(3) + YM_RES_ARC;
    BL(0x800FEEFCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, gm_u32(R(29) + 44));
    NV_R(31, R(3));
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEF18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, gm_u32(R(29) + 100));
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEF30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 24, R(31));
    R(3) = R(30);
    R(4) = sp + 24;
    R(5) = 5;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEF54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 20, R(31));
    R(3) = R(30);
    R(4) = sp + 20;
    R(5) = 2;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEF78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 16, R(31));
    R(3) = R(30);
    R(4) = sp + 16;
    R(5) = 0;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEF9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 12, R(31));
    R(3) = R(29);
    R(4) = sp + 12;
    R(5) = 1;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEFC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 8, R(31));
    R(3) = R(29);
    R(4) = sp + 8;
    R(5) = 8;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x800FEFE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x800FF000: setFrame */
static void ym_setFrame(GM_CTX) {
    I2_FN(0x800FF000u);
    NV_R(31, R(3));
    BL(0x800FF018u, hle_fn_800D5C10);
    R(0) = gm_u32(R(31) + 36);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 96;
        BL(0x800FF02Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = gm_u32(R(31) + 36);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 132);
        ctx->ctr = R(12);
        { ctx->lr = 0x800FF040u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x800FF060: setBodyFrame */
static void ym_setBodyFrame(GM_CTX) {
    I2_FN(0x800FF060u);
    NV_R(31, R(3));
    BL(0x800FF078u, hle_fn_800D5C80);
    R(0) = gm_u32(R(31) + 36);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 96;
        BL(0x800FF08Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = gm_u32(R(31) + 36);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 132);
        ctx->ctr = R(12);
        { ctx->lr = 0x800FF0A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x800FF0C0: setRate */
static void ym_setRate(GM_CTX) {
    I2_FN(0x800FF0C0u);
    NV_R(31, R(3));
    BL(0x800FF0D8u, hle_fn_800D5C90);
    R(0) = gm_u32(R(31) + 36);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 96;
        BL(0x800FF0ECu, hle_getUpdateRate__Q23m3d6banm_cFv);
        R(3) = gm_u32(R(31) + 36);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 140);
        ctx->ctr = R(12);
        { ctx->lr = 0x800FF100u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x800FF120: setBodyRate */
static void ym_setBodyRate(GM_CTX) {
    I2_FN(0x800FF120u);
    NV_R(31, R(3));
    BL(0x800FF138u, hle_fn_800D5D00);
    R(0) = gm_u32(R(31) + 36);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 96;
        BL(0x800FF14Cu, hle_getUpdateRate__Q23m3d6banm_cFv);
        R(3) = gm_u32(R(31) + 36);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 140);
        ctx->ctr = R(12);
        { ctx->lr = 0x800FF160u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x800FF180: ym_anmResult(this, out, node): the animation's result for a node at the current frame */
static void ym_anmResult(GM_CTX) {
    I2_FN(0x800FF180u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(6) = gm_u32(R(3) + YM_ANM_CHR);
    R(0) = gm_u32(R(6) + 16);
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(6) + R(0);
    } else {
        R(0) = 0;
    }
    gm_set_u32(sp + 8, R(0));
    R(4) = R(5);
    R(3) = sp + 8;
    BL(0x800FF1CCu, hle_fn_80239D30);
    NV_R(31, R(3));
    R(3) = R(29) + 40;
    BL(0x800FF1D8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(5) = R(31);
    R(3) = R(29) + YM_ANM_CHR;
    R(4) = sp + 12;
    BL(0x800FF1E8u, hle_GetAnmResult__Q34nw4r3g3d9ResAnmChrCFPQ34nw4r3g3d12ChrAnmResultUlf);
    R(4) = R(30);
    R(3) = sp + 12;
    BL(0x800FF1F4u, hle_fn_802418B0);
}

/* 0x800FF210: getAnmResFile: + 532 with the 0x100000 flag, otherwise + 528 */
static void ym_getAnmResFile(GM_CTX) {
    R(0) = gm_u32(R(3) + PM_FLAGS2);
    R(0) = R(0) & 0x100000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + YM_RES_ANM_P;
        return;
    }
    R(3) = R(3) + YM_RES_ANM;
}

/* 0x800FF230: the joint callback (slot 1) */
static void ym_cb_execA(GM_CTX) {
    I2_FN(0x800FF230u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(6);
    BL(0x800FF25Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(4) = gm_u32(R(29) + 4);
    R(0) = gm_u32(R(4) + PM_FLAGS);
    R(0) = R(0) & 0x100000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(30), 0) != 0) {
            if (CMPU(R(30), 0x1u) == 0) {
                R(3) = R(31);
                R(4) = sp + 20;
                BL(0x800FF288u, hle_fn_802418B0);
                LFS(1, sp + 24);
                R(3) = R(31);
                LFS(0, F_0_98);
                R(4) = sp + 20;
                FS(0, F(1) * F(0));
                STFS(sp + 24, 0);
                BL(0x800FF2A4u, hle_fn_80241BE0);
            } else {
                LFS(0, R(3) + 56);
                R(4) = sp + 20;
                STFS(sp + 20, 0);
                LFS(0, R(3) + 60);
                STFS(sp + 24, 0);
                LFS(0, R(3) + 64);
                R(3) = R(31);
                STFS(sp + 28, 0);
                BL(0x800FF2CCu, hle_fn_80241BE0);
            }
        }
    }
    R(3) = gm_u32(R(29) + 4);
    R(0) = gm_u32(R(3) + PM_FLAGS2);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(30), 0x1u) == 0) {
            R(4) = sp + 8;
            R(5) = YM_NODE_NAMES;
            BL(0x800FF2F4u, hle_fn_800FF180);
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x800FF300u, hle_fn_80241BE0);
        }
    }
}

/* 0x800FF320: the joint callback (slot 2): the joints' matrices */
static void ym_cb_execC(GM_CTX) {
    I2_FN(0x800FF320u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(7) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(7) + YM_520);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    R(3) = R(6);
    BL(0x800FF35Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = R(30) - 18;
    if (CMPU(R(0), 0x5u) > 0) {
        if (CMPU(R(30), 0xFu) != 0) {
            if (CMPU(R(30), 0x11u) == 0) {
                { uint32_t a_ = sp; R(4) = a_ + 0x90u; ctx->xer_ca = R(4) < a_; }
                CR0(ctx, R(4));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(31) + 0);
                    BL(0x800FF490u, PSMTXCopy_801C0500);
                }
                R(3) = gm_u32(R(29) + 4);
                R(0) = gm_u32(R(3) + YM_520);
                if (CMPS(R(0), 1) == 0) {
                    R(4) = R(30);
                    R(5) = sp + 144;
                    BL(0x800FF4ACu, hle_fn_800FF6A0);
                }
                R(3) = gm_u32(R(29) + 4);
                R(0) = gm_u32(R(3) + YM_MODE);
                if (CMPS(R(0), 1) == 0) {
                    return;
                }
                LFS(1, F_0);
                R(3) = sp + 48;
                STFS(sp + 20, 1);
                FU(2) = FU(1);
                FU(3) = FU(1);
                STFS(sp + 24, 1);
                STFS(sp + 28, 1);
                BL(0x800FF4DCu, PSMTXScale_801C0C60);
                R(3) = sp + 144;
                R(4) = sp + 48;
                R(5) = R(3);
                BL(0x800FF4ECu, PSMTXConcat_801C0540);
                R(4) = gm_u32(R(31) + 0);
                R(3) = sp + 144;
                BL(0x800FF4F8u, PSMTXCopy_801C0500);
                R(3) = gm_u32(R(29) + 4);
                R(5) = sp + 144;
                R(4) = 23;
                BL(0x800FF508u, hle_fn_800FF6A0);
                return;
            }
            return;
        }
        R(4) = gm_u32(R(29) + 4);
        NV_R(30, 0);
        LFS(0, F_0);
        LFS(1, R(4) + YM_FUNBARI);
        STFS(sp + 32, 0);
        cr_fcmp(ctx, 0, F(1), F(0));
        STFS(sp + 36, 0);
        STFS(sp + 40, 0);
        if (CR_BIT(ctx, 1)) {
            R(0) = gm_u32(R(4) + PM_FLAGS2);
            R(0) = R(0) & 0x20u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_M5000);
                FS(0, F(0) * F(1));
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 192; st64(base, ea_, FU(0)); }
                NV_R(30, gm_u32(sp + 196));
            }
        }
        LFS(1, R(4) + YM_1016);
        LFS(0, F_0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(0, F_M5000);
            R(3) = (int16_t)R(30);
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 192; st64(base, ea_, FU(0)); }
            R(5) = gm_u32(sp + 196);
            R(0) = (int16_t)R(5);
            if (CMPS(R(3), R(0)) > 0) {
                NV_R(30, R(5));
            }
            LFS(1, F_3);
            LFS(2, R(4) + YM_1016);
            LFS(0, F_0);
            FS(1, F(1) * F(2));
            FS(0, F(0) * F(2));
            STFS(sp + 32, 1);
            STFS(sp + 36, 0);
            STFS(sp + 40, 0);
        }
        { uint32_t a_ = sp; R(4) = a_ + 0x90u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 0);
            BL(0x800FF428u, PSMTXCopy_801C0500);
        }
        R(0) = 0;
        st16(base, sp + 8, R(30));
        R(3) = sp + 144;
        R(4) = sp + 16;
        st16(base, sp + 12, R(0));
        R(5) = sp + 12;
        R(6) = sp + 8;
        st16(base, sp + 16, R(0));
        BL(0x800FF44Cu, hle_applyRotationYXZ__4mMtxFPsPsPs);
        LFS(1, sp + 32);
        R(3) = sp + 96;
        LFS(2, sp + 36);
        LFS(3, sp + 40);
        BL(0x800FF460u, PSMTXTrans_801C0BD0);
        R(3) = sp + 144;
        R(4) = sp + 96;
        R(5) = R(3);
        BL(0x800FF470u, PSMTXConcat_801C0540);
        R(4) = gm_u32(R(31) + 0);
        R(3) = sp + 144;
        BL(0x800FF47Cu, PSMTXCopy_801C0500);
        return;
    }
    R(3) = gm_u32(R(29) + 4);
    R(0) = gm_u32(R(3) + YM_MODE);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t a_ = sp; R(4) = a_ + 0x90u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 0);
            BL(0x800FF52Cu, PSMTXCopy_801C0500);
        }
        R(3) = gm_u32(R(29) + 4);
        R(0) = gm_u32(R(3) + YM_520);
        if (CMPS(R(0), 1) == 0) {
            R(4) = R(30);
            R(5) = sp + 144;
            BL(0x800FF548u, hle_fn_800FF6A0);
        } else {
            R(4) = R(30);
            BL(0x800FF554u, hle_fn_800FF6B0);
            if (CMPS(R(3), 0) != 0) {
                R(4) = gm_u32(R(31) + 0);
                BL(0x800FF564u, PSMTXCopy_801C0500);
            } else {
                R(3) = gm_u32(R(31) + 0);
                BL(0x800FF570u, PSMTXIdentity_801C04D0);
            }
        }
    }
}

/* 0x800FF590: getJointMtx(mtx, joint) */
static void ym_getJointMtx(GM_CTX) {
    I2_FN(0x800FF590u);
    R(0) = R(5) - 17;
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    if (!CR_BIT(ctx, 1)) {
        R(4) = R(31);
        BL(0x800FF5C0u, hle_fn_800FF6B0);
        LFS(0, R(3) + 0);
        STFS(R(30) + 0, 0);
        LFS(0, R(3) + 4);
        STFS(R(30) + 4, 0);
        LFS(0, R(3) + 8);
        STFS(R(30) + 8, 0);
        LFS(0, R(3) + 12);
        STFS(R(30) + 12, 0);
        LFS(0, R(3) + 16);
        STFS(R(30) + 16, 0);
        LFS(0, R(3) + 20);
        STFS(R(30) + 20, 0);
        LFS(0, R(3) + 24);
        STFS(R(30) + 24, 0);
        LFS(0, R(3) + 28);
        STFS(R(30) + 28, 0);
        LFS(0, R(3) + 32);
        STFS(R(30) + 32, 0);
        LFS(0, R(3) + 36);
        STFS(R(30) + 36, 0);
        LFS(0, R(3) + 40);
        STFS(R(30) + 40, 0);
        LFS(0, R(3) + 44);
        STFS(R(30) + 44, 0);
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x800FF634u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(31);
        R(5) = R(30);
        BL(0x800FF640u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    }
}

/* 0x800FF660: ym_headPos(out, this): getJointPos(joint 17) */
static void ym_headPos(GM_CTX) {
    R(0) = R(3);
    R(3) = R(4);
    R(4) = R(0);
    R(5) = 17;
    hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci(ctx, base); return;
}

/* 0x800FF680: ym_mtx23(out, this): getJointMtx(joint 23), a virtual tail call */
static void ym_mtx23(GM_CTX) {
    R(12) = gm_u32(R(4) + 0);
    R(0) = R(3);
    R(3) = R(4);
    R(5) = 23;
    R(12) = gm_u32(R(12) + 80);
    R(4) = R(0);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x800FF6A0: ym_setMtx for a joint (index - 17) */
static void ym_setMtxJ(GM_CTX) {
    R(4) = R(4) - 17;
    hle_fn_800FF6C0(ctx, base); return;
}

/* 0x800FF6B0: ym_getMtx for a joint (index - 17) */
static void ym_getMtxJ(GM_CTX) {
    R(4) = R(4) - 17;
    hle_fn_800FF730(ctx, base); return;
}

/* 0x800FF6C0: ym_setMtx(this, i, mtx): the 48-byte matrix i at + 676 */
static void ym_setMtx(GM_CTX) {
    R(0) = ((int32_t)R(4) * 48);
    LFS(0, R(5) + 0);
    LFS(2, R(5) + 4);
    LFS(1, R(5) + 8);
    R(3) = R(3) + R(0);
    STFS(R(3) + YM_MTX, 0);
    LFS(0, R(5) + 12);
    STFS(R(3) + 680, 2);
    LFS(2, R(5) + 16);
    STFS(R(3) + 684, 1);
    LFS(1, R(5) + 20);
    STFS(R(3) + 688, 0);
    LFS(0, R(5) + 24);
    STFS(R(3) + 692, 2);
    LFS(2, R(5) + 28);
    STFS(R(3) + 696, 1);
    LFS(1, R(5) + 32);
    STFS(R(3) + 700, 0);
    LFS(0, R(5) + 36);
    STFS(R(3) + 704, 2);
    LFS(2, R(5) + 40);
    STFS(R(3) + 708, 1);
    LFS(1, R(5) + 44);
    STFS(R(3) + 712, 0);
    STFS(R(3) + 716, 2);
    STFS(R(3) + 720, 1);
}

/* 0x800FF730: ym_getMtx(this, i): the matrix i at + 676 */
static void ym_getMtx(GM_CTX) {
    R(0) = ((int32_t)R(4) * 48);
    R(3) = R(3) + R(0);
    R(3) = R(3) + YM_MTX;
}

/* 0x800FF740: the tongue (by use): its matrices along the head */
static void ym_tongue(GM_CTX) {
    I2_FN(0x800FF740u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + YM_MODE);
    if (CMPS(R(0), 1) == 0) {
        R(4) = sp + 24;
        R(5) = 0;
        BL(0x800FF798u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
        R(0) = gm_u32(R(28) + YM_672);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u32(R(28) + YM_672, R(0));
            LFS(0, sp + 28);
            STFS(R(28) + YM_668, 0);
        }
        LFS(2, R(28) + YM_668);
        LFS(1, sp + 28);
        LFS(0, F_30);
        FS(31, F(2) - F(1));
        if (wm_fge(GM_PASS, 31, 0)) {
            FU(31) = FU(0);
        }
        LFS(0, F_M30);
        if (wm_fle(GM_PASS, 31, 0)) {
            FU(31) = FU(0);
        }
        LFS(30, F_0);
        NV_R(31, sp + 256);
        LFS(28, F_10);
        NV_R(30, 1);
        LFS(29, F_1000);
        for (;;) {
            R(3) = R(28);
            R(4) = R(30) - 1;
            BL(0x800FF808u, hle_fn_800FF730);
            R(4) = sp + 40;
            BL(0x800FF810u, hle_fn_8016F130);
            R(3) = R(28);
            R(4) = R(30);
            BL(0x800FF81Cu, hle_fn_800FF730);
            R(4) = sp + 52;
            BL(0x800FF824u, hle_fn_8016F130);
            LFS(1, sp + 60);
            R(3) = sp + 12;
            LFS(0, sp + 48);
            LFS(3, sp + 56);
            FS(4, F(1) - F(0));
            LFS(2, sp + 44);
            LFS(1, sp + 52);
            LFS(0, sp + 40);
            FS(2, F(3) - F(2));
            STFS(sp + 20, 4);
            FS(0, F(1) - F(0));
            STFS(sp + 16, 2);
            STFS(sp + 12, 0);
            BL(0x800FF85Cu, PSVECMag_801C14C0);
            FS(30, F(30) + F(1));
            LFS(1, F_0);
            R(3) = sp + 160;
            FU(3) = FU(1);
            FS(2, F(30) / F(28));
            FS(0, F(2) * F(2));
            FS(0, F(2) * F(0));
            FS(0, F(31) * F(0));
            FS(2, F(0) / F(29));
            BL(0x800FF884u, PSMTXTrans_801C0BD0);
            LFS(1, F_0);
            R(3) = sp + 64;
            FU(2) = FU(1);
            FU(3) = FU(1);
            BL(0x800FF898u, PSMTXScale_801C0C60);
            R(3) = sp + 160;
            R(4) = sp + 64;
            R(5) = R(3);
            BL(0x800FF8A8u, PSMTXConcat_801C0540);
            LFS(0, sp + 160);
            NV_R(30, R(30) + 1);
            STFS(R(31) + 0, 0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 7);
            LFS(0, sp + 164);
            STFS(R(31) + 4, 0);
            LFS(0, sp + 168);
            STFS(R(31) + 8, 0);
            LFS(0, sp + 172);
            STFS(R(31) + 12, 0);
            LFS(0, sp + 176);
            STFS(R(31) + 16, 0);
            LFS(0, sp + 180);
            STFS(R(31) + 20, 0);
            LFS(0, sp + 184);
            STFS(R(31) + 24, 0);
            LFS(0, sp + 188);
            STFS(R(31) + 28, 0);
            LFS(0, sp + 192);
            STFS(R(31) + 32, 0);
            LFS(0, sp + 196);
            STFS(R(31) + 36, 0);
            LFS(0, sp + 200);
            STFS(R(31) + 40, 0);
            LFS(0, sp + 204);
            STFS(R(31) + 44, 0);
            NV_R(31, R(31) + 48);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(31, sp + 256);
        NV_R(29, 1);
        for (;;) {
            R(3) = R(28);
            R(4) = R(29);
            BL(0x800FF92Cu, hle_fn_800FF730);
            LFS(0, R(3) + 0);
            R(4) = R(29) - 1;
            STFS(sp + 112, 0);
            LFS(0, R(3) + 4);
            STFS(sp + 116, 0);
            LFS(0, R(3) + 8);
            STFS(sp + 120, 0);
            LFS(0, R(3) + 12);
            STFS(sp + 124, 0);
            LFS(0, R(3) + 16);
            STFS(sp + 128, 0);
            LFS(0, R(3) + 20);
            STFS(sp + 132, 0);
            LFS(0, R(3) + 24);
            STFS(sp + 136, 0);
            LFS(0, R(3) + 28);
            STFS(sp + 140, 0);
            LFS(0, R(3) + 32);
            STFS(sp + 144, 0);
            LFS(0, R(3) + 36);
            STFS(sp + 148, 0);
            LFS(0, R(3) + 40);
            STFS(sp + 152, 0);
            LFS(0, R(3) + 44);
            R(3) = R(28);
            STFS(sp + 156, 0);
            BL(0x800FF998u, hle_fn_800FF730);
            R(4) = sp + 40;
            BL(0x800FF9A0u, hle_fn_8016F130);
            R(3) = sp + 112;
            R(4) = sp + 52;
            BL(0x800FF9ACu, hle_fn_8016F130);
            R(3) = sp + 40;
            R(4) = sp + 52;
            BL(0x800FF9B8u, hle_fn_80160EA0);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(3) = sp + 112;
            R(4) = R(3);
            R(5) = R(31);
            NV_R(30, (int16_t)R(0));
            BL(0x800FF9D0u, hle_fn_80238130);
            st16(base, sp + 8, R(30));
            R(3) = sp + 112;
            R(4) = sp + 8;
            BL(0x800FF9E0u, hle_applyRotationZ__4mMtxFPs);
            R(3) = R(28);
            R(4) = R(29);
            R(5) = sp + 112;
            BL(0x800FF9F0u, hle_fn_800FF6C0);
            NV_R(29, R(29) + 1);
            NV_R(31, R(31) + 48);
            if (CMPS(R(29), 7) >= 0) break;
            GM_LOOP();
        }
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + YM_672, R(0));
    }
}

/* 0x800FFA50: the tongue's matrices (by use) */
static void ym_tongueMtx(GM_CTX) {
    I2_FN(0x800FFA50u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = sp + 32;
    R(4) = R(30);
    BL(0x800FFA84u, hle_fn_800FF660);
    LFS(30, F_0);
    NV_R(31, 1);
    LFS(31, F_0_1);
    for (;;) {
        R(3) = R(30);
        R(4) = R(31) - 1;
        BL(0x800FFA9Cu, hle_fn_800FF730);
        R(4) = sp + 48;
        BL(0x800FFAA4u, hle_fn_8016F130);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x800FFAB0u, hle_fn_800FF730);
        R(4) = sp + 60;
        BL(0x800FFAB8u, hle_fn_8016F130);
        LFS(2, sp + 32);
        LFS(0, sp + 60);
        LFS(1, R(30) + YM_TONGUE);
        FS(0, F(2) - F(0));
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 1)) {
            LFS(0, sp + 48);
            FS(0, F(2) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            FS(5, F(1) - F(0));
            cr_fcmp(ctx, 0, F(5), F(30));
            if (CR_BIT(ctx, 0)) {
                FU(5) = FU(30);
            }
            LFS(1, sp + 60);
            LFS(0, sp + 48);
            LFS(3, sp + 68);
            FS(4, F(1) - F(0));
            LFS(2, sp + 56);
            LFS(1, sp + 64);
            FS(2, F(3) - F(2));
            LFS(0, sp + 52);
            FU(3) = FU(4) & ~0x8000000000000000ull;
            FS(0, F(1) - F(0));
            STFS(sp + 20, 4);
            LFS(6, F_0);
            F(1) = frsp(F(3));
            STFS(sp + 24, 0);
            STFS(sp + 28, 2);
            cr_fcmp(ctx, 0, F(1), F(31));
            if (CR_BIT(ctx, 1)) {
                FS(0, F(5) / F(4));
                FU(0) = FU(0) & ~0x8000000000000000ull;
                F(6) = frsp(F(0));
            }
            LFS(0, sp + 28);
            R(3) = sp + 72;
            LFS(1, sp + 24);
            FS(3, F(0) * F(6));
            LFS(0, sp + 20);
            FS(2, F(1) * F(6));
            FS(1, F(0) * F(6));
            STFS(sp + 16, 3);
            STFS(sp + 8, 1);
            STFS(sp + 12, 2);
            BL(0x800FFB74u, PSMTXTrans_801C0BD0);
            LFS(1, sp + 72);
            R(3) = R(30);
            LFS(0, sp + 76);
            R(4) = R(31) - 1;
            FS(8, F(1) * F(30));
            LFS(2, sp + 80);
            FS(7, F(0) * F(30));
            LFS(1, sp + 88);
            FS(6, F(2) * F(30));
            LFS(0, sp + 92);
            FS(5, F(1) * F(30));
            LFS(3, sp + 96);
            FS(4, F(0) * F(30));
            LFS(2, sp + 104);
            LFS(1, sp + 108);
            FS(3, F(3) * F(30));
            LFS(0, sp + 112);
            FS(2, F(2) * F(30));
            FS(1, F(1) * F(30));
            STFS(sp + 72, 8);
            FS(0, F(0) * F(30));
            STFS(sp + 76, 7);
            STFS(sp + 80, 6);
            STFS(sp + 88, 5);
            STFS(sp + 92, 4);
            STFS(sp + 96, 3);
            STFS(sp + 104, 2);
            STFS(sp + 108, 1);
            STFS(sp + 112, 0);
            BL(0x800FFBECu, hle_fn_800FF730);
            R(5) = R(3);
            R(3) = sp + 72;
            R(4) = R(3);
            BL(0x800FFBFCu, hle_fn_80238130);
            R(3) = R(30);
            R(4) = R(31);
            R(5) = sp + 72;
            BL(0x800FFC0Cu, hle_fn_800FF6C0);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 7) >= 0) break;
        GM_LOOP();
    }
}

/* 0x800FFC40: the head against the walls (dBc_c::checkWall) */
static void ym_head(GM_CTX) {
    I2_FN(0x800FFC40u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + YM_MODE);
    if (CMPS(R(0), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(4) = R(30);
    R(3) = sp + 24;
    BL(0x800FFC78u, hle_fn_800FF660);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(30);
        R(4) = R(31) - 1;
        BL(0x800FFC88u, hle_fn_800FF730);
        R(4) = sp + 40;
        BL(0x800FFC90u, hle_fn_8016F130);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x800FFC9Cu, hle_fn_800FF730);
        R(4) = sp + 52;
        BL(0x800FFCA4u, hle_fn_8016F130);
        LFS(2, sp + 24);
        LFS(1, sp + 40);
        LFS(0, R(30) + YM_TONGUE);
        FS(1, F(2) - F(1));
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = sp + 40;
            R(4) = sp + 52;
            R(5) = sp + 8;
            R(6) = 0;
            R(7) = 1;
            R(8) = 0;
            BL(0x800FFCE0u, hle_checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, sp + 8);
                LFS(2, sp + 24);
                LFS(1, F_4);
                FS(0, F(0) - F(2));
                FU(0) = FU(0) & ~0x8000000000000000ull;
                F(3) = frsp(F(0));
                cr_fcmp(ctx, 0, F(3), F(1));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, sp + 52);
                    FU(3) = FU(1);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (CR_BIT(ctx, 0)) {
                        FS(0, F(2) - F(1));
                    } else {
                        FS(0, F(1) + F(2));
                    }
                    STFS(sp + 8, 0);
                }
                LFS(0, R(30) + YM_TONGUE);
                cr_fcmp(ctx, 0, F(0), F(3));
                if (!CR_BIT(ctx, 1)) break;
                R(3) = gm_u32(R(30) + 32);
                STFS(R(30) + YM_TONGUE, 3);
                if (CMPS(R(3), 0) == 0) break;
                R(0) = gm_u8(R(3) + YM_908);
                if (CMPU(R(0), 0x2u) != 0) break;
                LFS(2, sp + 48);
                R(4) = sp + 12;
                LFS(1, sp + 44);
                LFS(0, sp + 8);
                STFS(sp + 12, 0);
                STFS(sp + 16, 1);
                STFS(sp + 20, 2);
                BL(0x800FFD70u, hle_fn_80152880);
                break;
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 7) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    BL(0x800FFD88u, hle_fn_800FFA50);
    R(3) = 0;
}

/* 0x800FFDB0: ym_tongueLen(this, f1): the tongue's length (+ 664) at most |f1 - the head|, then ym_tongueMtx */
static void ym_tongueLen(GM_CTX) {
    I2_FN(0x800FFDB0u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x800FFDDCu, hle_fn_800FF660);
    LFS(1, sp + 8);
    LFS(0, R(31) + YM_TONGUE);
    FS(1, F(31) - F(1));
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + YM_TONGUE, 1);
    }
    R(3) = R(31);
    BL(0x800FFE04u, hle_fn_800FFA50);
}

/* 0x800FFE20: setFunbariRate(f): clamped, at + 1012, the 0x20 flag */
static void ym_setFunbariRate(GM_CTX) {
    LFS(0, F_1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(1) = FU(0);
    }
    LFS(0, F_0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    R(0) = gm_u32(R(3) + PM_FLAGS3);
    STFS(R(3) + YM_FUNBARI, 1);
    R(0) = R(0) | 0x20u;
    gm_set_u32(R(3) + PM_FLAGS3, R(0));
}

/* 0x800FFE60: getFaceJointIdx: 15 */
static void ym_getFaceJointIdx(GM_CTX) {
    R(3) = 15;
}

/* 0x800FFE70: the Yoshi colors (by use: a bit per color, r13 - 21768): the bits but the current (dScStage_c 4620 / 4621) cleared */
static void yc_clearSeen(GM_CTX) {
    R(5) = gm_u32(STAGE_P);
    R(0) = 2;
    R(3) = gm_u8(YC_SEEN);
    R(7) = 0;
    R(6) = gm_u8(R(5) + STAGE_WORLD);
    R(4) = 1;
    R(5) = gm_u8(R(5) + STAGE_COURSE);
    ctx->ctr = R(0);
    for (;;) {
        for (int k = 0; k < 4; k++) {           /* (unrolled four times in the PowerPC code: no back-edge) */
            if (CMPS(R(7), R(6)) != 0 || CMPS(R(5), 23) != 0) {
                { uint32_t s_ = R(7) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
                R(3) = R(3) & 0xFFu;
                R(0) = R(0) ^ 0xFFu;
                R(0) = R(0) & 0xFFu;
                R(3) = R(3) & R(0);
                gm_set_u8(YC_SEEN, (uint8_t)R(3));
            }
            R(7) = R(7) + 1;
        }
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}

/* 0x800FFF50: yc_isSet(i): bit i, when the start-game mode (dInfo_c::m_startGameInfo + 8) is 0 */
static void yc_isSet(GM_CTX) {
    R(4) = SGI;
    R(0) = gm_u32(R(4) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        R(4) = gm_u8(YC_SEEN);
        { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
        R(3) = R(4) & R(0);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
        return;
    }
    R(3) = 0;
}

/* 0x800FFF90: the flag r13 - 21760 cleared but in stage 7 - 37 */
static void yc_clearFlag(GM_CTX) {
    R(3) = gm_u32(STAGE_P);
    R(0) = gm_u8(R(3) + STAGE_WORLD);
    R(3) = gm_u8(R(3) + STAGE_COURSE);
    if (CMPS(R(0), 7) == 0) {
        if (CMPS(R(3), 37) == 0) return;
    }
    R(0) = 0;
    gm_set_u8(YC_FLAG, (uint8_t)R(0));
}

/* 0x800FFFC0: the unit's static init: the id table's second half-word (0x8031C7F8 + 2) */
static void ym_sinit(GM_CTX) {
    R(0) = ld16(base, (IDS_INIT));
    R(3) = IDS_TABLE;
    st16(base, (R(3) + 2), R(0));
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
GM_HLE_VOID(fn_800FE030, 0, 0) { vc_set(GM_PASS); }
GM_HLE_VOID(CheckClipSphere__13dWmViewClip_cFPC9mSphere_c, 0, 0) { vc_CheckClipSphere(GM_PASS); }
GM_HLE_INT (fn_800FE050, 0, 0) { ids_get(GM_PASS); }
GM_HLE_VOID(fn_800FE060, 0, 0) { ids_allA(GM_PASS); }
GM_HLE_VOID(fn_800FE110, 0, 0) { ids_allB(GM_PASS); }
GM_HLE_VOID(fn_800FE1C0, 0, 0) { ids_nop(GM_PASS); }
GM_HLE_VOID(fn_800FE1D0, A(0), YM_SIZE) { ym_ctor(GM_PASS); }
GM_HLE_INT (fn_800FE2A0, 0, 0) { ym_cb_dtor(GM_PASS); }
GM_HLE_INT (fn_800FE2E0, 0, 0) { ym_dtor(GM_PASS); }
GM_HLE_VOID(fn_800FE360, A(0), YM_SIZE) { ym_createModel(GM_PASS); }
GM_HLE_VOID(fn_800FE3B0, 0, 0) { ym_initialize(GM_PASS); }
GM_HLE_INT (fn_800FE3F0, 0, 0) { ym_getBodyMdl(GM_PASS); }
GM_HLE_VOID(fn_800FE400, A(0), YM_SIZE) { ym_loadRes(GM_PASS); }
GM_HLE_VOID(fn_800FE560, A(0), YM_SIZE) { ym_createMdl(GM_PASS); }
GM_HLE_VOID(fn_800FE760, A(0), YM_SIZE) { ym_calc(GM_PASS); }
GM_HLE_VOID(fn_800FE830, A(0), YM_SIZE) { ym_calc2(GM_PASS); }
GM_HLE_VOID(fn_800FE8F0, A(0), YM_SIZE) { ym_play(GM_PASS); }
GM_HLE_VOID(fn_800FE9E0, 0, 0) { ym_draw(GM_PASS); }
GM_HLE_VOID(fn_800FEA90, 0, 0) { ym_setAnm(GM_PASS); }
GM_HLE_INT (fn_800FEAA0, A(0), YM_SIZE) { ym_setPersonalAnm(GM_PASS); }
GM_HLE_VOID(fn_800FEB40, A(0), YM_SIZE) { ym_setFootAnm(GM_PASS); }
GM_HLE_VOID(fn_800FEC10, A(0), YM_SIZE) { ym_setBodyAnm(GM_PASS); }
GM_HLE_VOID(fn_800FEDD0, A(0), YM_SIZE) { ym_releaseBodyAnm(GM_PASS); }
GM_HLE_VOID(fn_800FEED0, 0, 0) { ym_setAnmBind(GM_PASS); }
GM_HLE_VOID(fn_800FF000, 0, 0) { ym_setFrame(GM_PASS); }
GM_HLE_VOID(fn_800FF060, 0, 0) { ym_setBodyFrame(GM_PASS); }
GM_HLE_VOID(fn_800FF0C0, 0, 0) { ym_setRate(GM_PASS); }
GM_HLE_VOID(fn_800FF120, 0, 0) { ym_setBodyRate(GM_PASS); }
GM_HLE_VOID(fn_800FF180, 0, 0) { ym_anmResult(GM_PASS); }
GM_HLE_INT (fn_800FF210, 0, 0) { ym_getAnmResFile(GM_PASS); }
GM_HLE_VOID(fn_800FF230, 0, 0) { ym_cb_execA(GM_PASS); }
GM_HLE_VOID(fn_800FF320, 0, 0) { ym_cb_execC(GM_PASS); }
GM_HLE_VOID(fn_800FF590, A(0), YM_SIZE) { ym_getJointMtx(GM_PASS); }
GM_HLE_VOID(fn_800FF660, 0, 0) { ym_headPos(GM_PASS); }
GM_HLE_VOID(fn_800FF680, 0, 0) { ym_mtx23(GM_PASS); }
GM_HLE_VOID(fn_800FF6A0, A(0), YM_SIZE) { ym_setMtxJ(GM_PASS); }
GM_HLE_VOID(fn_800FF6B0, 0, 0) { ym_getMtxJ(GM_PASS); }
GM_HLE_VOID(fn_800FF6C0, A(0), YM_SIZE) { ym_setMtx(GM_PASS); }
GM_HLE_INT (fn_800FF730, 0, 0) { ym_getMtx(GM_PASS); }
GM_HLE_VOID(fn_800FF740, A(0), YM_SIZE) { ym_tongue(GM_PASS); }
GM_HLE_VOID(fn_800FFA50, A(0), YM_SIZE) { ym_tongueMtx(GM_PASS); }
GM_HLE_INT (fn_800FFC40, A(0), YM_SIZE) { ym_head(GM_PASS); }
GM_HLE_VOID(fn_800FFDB0, A(0), YM_SIZE) { ym_tongueLen(GM_PASS); }
GM_HLE_VOID(fn_800FFE20, A(0), YM_SIZE) { ym_setFunbariRate(GM_PASS); }
GM_HLE_INT (fn_800FFE60, 0, 0) { ym_getFaceJointIdx(GM_PASS); }
GM_HLE_VOID(fn_800FFE70, YC_SEEN, 1) { yc_clearSeen(GM_PASS); }
GM_HLE_INT (fn_800FFF50, 0, 0) { yc_isSet(GM_PASS); }
GM_HLE_VOID(fn_800FFF90, YC_FLAG, 1) { yc_clearFlag(GM_PASS); }
GM_HLE_VOID(fn_800FFFC0, IDS_TABLE, 4) { ym_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=yoshimdl)
   dYoshiMdl_c's accessors over a scratch object (the joint matrices, the resource getters, the
   strain rate, the face joint) and the Yoshi colors' bits (dScStage_c and the start-game info as
   they are; the static bytes are verified). Not here: what needs a built model (the resources,
   the animations, calc / draw, the callbacks), the view clip (the camera), the static init. */
#define YM_SCRATCH          0x80380000u
#define YM_SCRATCH_LEN      0x480
#define YM_S_MTX            (YM_SCRATCH + 0x440)
static const gm_test_t ym_tests[] = {
    GM_TEST(fn_800FE3F0, 0, ""), GM_TEST(fn_800FF210, 0, ""), GM_TEST(fn_800FFE20, 0, ""),
    GM_TEST(fn_800FFE60, 0, ""), GM_TEST(fn_800FF6C0, 0, "jM"), GM_TEST(fn_800FF730, 0, "j"),
    GM_TEST(fn_800FF6A0, 0, "JM"), GM_TEST(fn_800FF6B0, 0, "J"), GM_TEST(fn_800FE1C0, 0, ""),
    GM_TEST(fn_800FFF50, 0, "!c"), GM_TEST(fn_800FFE70, 0, "!"), GM_TEST(fn_800FFF90, 0, "!"),
};
static void ym_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < YM_SCRATCH_LEN; a += 4) gm_set_u32(YM_SCRATCH + a, gm_rand());
    for (uint32_t a = 0; a < 48; a += 4) gm_set_f32(YM_S_MTX + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 8.0f);
    F(1) = ctx->ps1[1] = (float)((int32_t)(gm_rand() % 401) - 100) / 100.0f;   /* (the strain rate, also out of [0, 1]) */
}
static uint32_t ym_arg(char k) {
    if (k == 'j') return gm_rand() % 7;
    if (k == 'J') return 17 + gm_rand() % 7;
    if (k == 'M') return YM_S_MTX;
    return 0xDEADBEEFu;
}
void gm_yoshimdl_selftest(GM_CTX) {
    if (!gm_selftest_wanted("yoshimdl")) return;
    const gptr r[] = { YM_SCRATCH, YM_SCRATCH_LEN, YC_SEEN, 1, YC_FLAG, 1 };
    const gm_selftest_t t = { "yoshimdl", ym_tests, (int)(sizeof ym_tests / sizeof *ym_tests), 300, r, 3, ym_randomize, ym_arg };
    gm_selftest(GM_PASS, &t);
}
