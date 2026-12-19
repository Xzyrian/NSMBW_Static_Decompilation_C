/* gm_egg_core.c - EGG, the game's base library (0x802B7380-0x802DC69C): what was not native yet of
 * the heaps and allocators (EGG::Heap / ExpHeap / FrmHeap / AssertHeap, operator new / delete), the
 * archives and file loading (Archive, DvdFile, DvdRipper, StreamDecomp), the threads and the task
 * thread, the scene / process plumbing (Scene, SceneManager, ConfigurationData), video and the XFB
 * manager, the controller wrapper (CoreController, the rumble), the screen and the cameras, the
 * light textures (LightTexture / LightTextureManager), the effect manager (EGG::Effect) and the
 * remaining EGG classes, with NSMBW's mTexture_c / m3d pieces in the range (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 7; HANDOFF_lib-egg.md). The other functions of the range stay
 * where they are: the older natives (gm_nw4r_g3d.c, gm_egg.c); MSL's tanf (never decompiled) and
 * EGG::Math<float>::sqrt (no listable name) stay recompiled. EGG::ColorFader's setFrame / fadeIn /
 * fadeOut (written but never listed in gm_egg.c) moved here as register-exact natives.
 *
 * Names: the symbol map's (config/symbols.txt) where it has them, the rest by address (egg_<5 hex>),
 * each with what it calls. The section headers are the class of the last named function at or
 * before each block (EGG's objects are linked class by class; NSMBW-Decomp's slices reach only
 * eggColorFader.cpp here), so an unnamed function's class is by address, not proven. Data addresses are #defines named from the symbol map, the vtables by their
 * functions' class, the strings by their text, the rest D_<address> with their section; float
 * constants from the DOL as F_<value> (D_ for doubles). Field offsets stay numbers.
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
#define D_5333444D                           0x5333444Du /* (by use) */
#define D_800000F8                           0x800000F8u /* (by use) */
#define FN_802B7870                          0x802B7870u /* fn_802B7870 (a function) */
#define FN_802B7EB0                          0x802B7EB0u /* fn_802B7EB0 (a function) */
#define FN_802BA860                          0x802BA860u /* fn_802BA860 (a function) */
#define FN_802D46A0                          0x802D46A0u /* fn_802D46A0 (a function) */
#define FN_802D4C00                          0x802D4C00u /* fn_802D4C00 (a function) */
#define D_802FD1E0                           0x802FD1E0u /* (.rodata) */
#define D_802FD1EC                           0x802FD1ECu /* (.rodata) */
#define VT_EGG_HEAP                          0x8034FD10u /* the vtable of EGG::Heap (by its functions) */
#define VT_8034FD60                          0x8034FD60u /* a vtable (its functions unnamed) */
#define VT_8034FDC0                          0x8034FDC0u /* a vtable (its functions unnamed) */
#define VT_8034FDF0                          0x8034FDF0u /* a vtable (its functions unnamed) */
#define VT_8034FE30                          0x8034FE30u /* a vtable (its functions unnamed) */
#define VT_8034FF60                          0x8034FF60u /* a vtable (its functions unnamed) */
#define VT_8034FFE8                          0x8034FFE8u /* a vtable (its functions unnamed) */
#define VT_80350004                          0x80350004u /* a vtable (its functions unnamed) */
#define VT_80350020                          0x80350020u /* a vtable (its functions unnamed) */
#define VT_803500A8                          0x803500A8u /* a vtable (its functions unnamed) */
#define VT_80350230                          0x80350230u /* a vtable (its functions unnamed) */
#define D_80350360                           0x80350360u /* (.data) */
#define EGG_SCREEN_S_TVMODE_INFO             0x803504E0u /* EGG::Screen::sTVModeInfo */
#define VT_EGG_SCREEN                        0x80350504u /* the vtable of EGG::Screen (by its functions) */
#define VT_80350778                          0x80350778u /* a vtable (its functions unnamed) */
#define D_80350790                           0x80350790u /* (.data) */
#define VT_8035079C                          0x8035079Cu /* a vtable (its functions unnamed) */
#define VT_80350858                          0x80350858u /* a vtable (its functions unnamed) */
#define VT_80350928                          0x80350928u /* a vtable (its functions unnamed) */
#define D_80423880                           0x80423880u /* (.bss) */
#define D_80423890                           0x80423890u /* (.bss) */
#define D_804238A8                           0x804238A8u /* (.bss) */
#define D_804245B8                           0x804245B8u /* (.bss) */
#define D_80424678                           0x80424678u /* (.bss) */
#define D_80424BE8                           0x80424BE8u /* (.bss) */
#define D_80424CE8                           0x80424CE8u /* (.bss) */
#define STR_80429B20                         0x80429B20u /* "NoName" */
#define D_80429B40                           0x80429B40u /* (.sdata) */
#define STR_80429B50                         0x80429B50u /* "FOGD" */
#define STR_80429B60                         0x80429B60u /* "LOBJ" */
#define STR_80429B6C                         0x80429B6Cu /* "LTEX" */
#define EGG_HEAP_S_CURRENT_HEAP              0x8042AE10u /* EGG::Heap::sCurrentHeap */
#define D_8042AE14                           0x8042AE14u /* (.sbss) */
#define D_8042AE38                           0x8042AE38u /* (.sbss) */
#define EGG_BASE_SYSTEM_M_CONFIG_DATA        0x8042AE48u /* EGG::BaseSystem::mConfigData */
#define D_8042AE50                           0x8042AE50u /* (.sbss) */
#define D_8042AE64                           0x8042AE64u /* (.sbss) */
#define D_8042AE70                           0x8042AE70u /* (.sbss) */
#define D_8042AE74                           0x8042AE74u /* (.sbss) */
#define D_8042AE84                           0x8042AE84u /* (.sbss) */
#define D_8042AEB4                           0x8042AEB4u /* (.sbss) */
#define D_8042AED0                           0x8042AED0u /* (.sbss) */
#define D_8042AEE2                           0x8042AEE2u /* (.sbss) */
#define D_8042AEE8                           0x8042AEE8u /* (.sbss) */
#define D_8042AEEA                           0x8042AEEAu /* (.sbss) */
#define D_8042AEEC                           0x8042AEECu /* (.sbss) */
#define EGG_SCREEN_S_TVMODE                  0x8042AF08u /* EGG::Screen::sTVMode */
#define D_8042AF18                           0x8042AF18u /* (.sbss) */
#define D_8042AF20                           0x8042AF20u /* (.sbss) */
#define D_8042AF38                           0x8042AF38u /* (.sbss) */
#define D_8042AF3A                           0x8042AF3Au /* (.sbss) */
#define D_8042AF3C                           0x8042AF3Cu /* (.sbss) */
#define D_8042AF40                           0x8042AF40u /* (.sbss) */
#define D_8042AF4C                           0x8042AF4Cu /* (.sbss) */
#define D_8042AF80                           0x8042AF80u /* (.sbss) */
#define D_8042AF84                           0x8042AF84u /* (.sbss) */
#define D_8042AF88                           0x8042AF88u /* (.sbss) */
#define D_8042AFAC                           0x8042AFACu /* (.sbss) */
#define D_8042AFB0                           0x8042AFB0u /* (.sbss) */
#define D_8042AFB4                           0x8042AFB4u /* (.sbss) */
#define D_8042AFB8                           0x8042AFB8u /* (.sbss) */
#define D_8042AFBC                           0x8042AFBCu /* (.sbss) */
#define D_8042AFC0                           0x8042AFC0u /* (.sbss) */
#define EGG_EFFECT_MANAGER_S_EFFECT_MANAGER  0x8042AFD0u /* EGG::EffectManager::sEffectManager */
#define D_8042F118                           0x8042F118u /* (.sdata2) */
#define D_8042F1A0                           0x8042F1A0u /* (.sdata2) */
#define D_8042F1A4                           0x8042F1A4u /* (.sdata2) */
#define D_8042F200                           0x8042F200u /* (.sdata2) */
#define D_8042F204                           0x8042F204u /* (.sdata2) */
#define D_8042F206                           0x8042F206u /* (.sdata2) */
#define D_8042F318                           0x8042F318u /* (.sdata2) */
#define D_8042F388                           0x8042F388u /* (.sdata2) */
#define D_CC008000                           0xCC008000u /* (by use) */

/* ---- float constants (.sdata2) */
#define F_1_F138                             0x8042F138u /* 1.0 */
#define F_50                                 0x8042F158u /* 50.0 */
#define F_59_94                              0x8042F15Cu /* 59.939998626708984 */
#define F_M0_25                              0x8042F160u /* -0.25 */
#define F_0_25                               0x8042F164u /* 0.25 */
#define F_M0_5                               0x8042F168u /* -0.5 */
#define F_0_5_F16C                           0x8042F16Cu /* 0.5 */
#define F_0_01                               0x8042F180u /* 0.009999999776482582 */
#define F_0_05                               0x8042F184u /* 0.05000000074505806 */
#define F_0_F1A8                             0x8042F1A8u /* 0.0 */
#define F_1_F1B0                             0x8042F1B0u /* 1.0 */
#define F_0_F1B4                             0x8042F1B4u /* 0.0 */
#define F_608                                0x8042F1B8u /* 608.0 */
#define F_456                                0x8042F1BCu /* 456.0 */
#define F_0_5_F1D0                           0x8042F1D0u /* 0.5 */
#define F_10000                              0x8042F1D4u /* 10000.0 */
#define F_45                                 0x8042F1D8u /* 45.0 */
#define F_2                                  0x8042F1DCu /* 2.0 */
#define F_M1                                 0x8042F1E0u /* -1.0 */
#define F_0_0174533                          0x8042F1E4u /* 0.01745329238474369 */
#define F_0_F1E8                             0x8042F1E8u /* 0.0 */
#define F_1_F1F8                             0x8042F1F8u /* 1.0 */
#define F_0_F328                             0x8042F328u /* 0.0 */
#define F_1_F340                             0x8042F340u /* 1.0 */
#define F_0_5_F358                           0x8042F358u /* 0.5 */
#define F_0_F3A8                             0x8042F3A8u /* 0.0 */
#define F_1_F3AC                             0x8042F3ACu /* 1.0 */
#define F_0_5_F3C8                           0x8042F3C8u /* 0.5 */
#define F_0_F414                             0x8042F414u /* 0.0 */
#define F_1_F418                             0x8042F418u /* 1.0 */
#define F_0_F430                             0x8042F430u /* 0.0 */
#define F_1_F438                             0x8042F438u /* 1.0 */
#define F_0_F460                             0x8042F460u /* 0.0 */
#define F_1_F464                             0x8042F464u /* 1.0 */
#define F_255                                0x8042F4D4u /* 255.0 */
#define F_1_F570                             0x8042F570u /* 1.0 */
#define F_0_F574                             0x8042F574u /* 0.0 */
#define F_10                                 0x8042F580u /* 10.0 */
#define F_100000                             0x8042F584u /* 100000.0 */
#define F_1_F640                             0x8042F640u /* 1.0 */
#define F_0_F644                             0x8042F644u /* 0.0 */
#define F_1_19209EM07                        0x8042F648u /* 1.1920928955078125e-07 */
#define F_0_F650                             0x8042F650u /* 0.0 */
#define F_1_F654                             0x8042F654u /* 1.0 */
#define F_40_7437                            0x8042F658u /* 40.7436637878418 */
#define F_0_F678                             0x8042F678u /* 0.0 */

/* ---- double constants (.sdata2) */
#define D_I2F_UNSIGNED_F150                  0x8042F150u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_UNSIGNED_F1C0                  0x8042F1C0u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_F1F0                    0x8042F1F0u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_F368                  0x8042F368u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_F380                    0x8042F380u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_F3B0                  0x8042F3B0u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_UNSIGNED_F420                  0x8042F420u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_UNSIGNED_F448                  0x8042F448u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_UNSIGNED_F488                  0x8042F488u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_SIGNED_F498                    0x8042F498u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_F4C8                  0x8042F4C8u /* the uint -> double magic (0x4330000000000000) */

/* ================================================================== EGG::Archive */

/* 0x802B7870: a leaf */
static void egg_b7870(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = gm_u32(R(3) + 0);
    R(6) = gm_u32(R(3) + 8);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(6) + 0);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(5) + R(0), R(4));
        R(3) = gm_u32(R(6) + 0);
        R(0) = R(3) + 1;
        gm_set_u32(R(6) + 0, R(0));
    }
}

/* 0x802B78A0 EGG::Archive::getFileArray: calls EGG::Archive::searchInside; a 32-byte frame */
static void egg_EGG_Archive_getFileArray(GM_CTX) {
    I2_FN(0x802B78A0u);
    R(6) = 0;
    R(0) = R(1) + 8;
    gm_set_u32(R(1) + 16, R(5));
    R(5) = GM_HA(FN_802B7870);
    gm_set_u32(R(1) + 12, R(4));
    R(4) = FN_802B7870;
    R(5) = R(1) + 12;
    gm_set_u32(R(1) + 8, R(6));
    gm_set_u32(R(1) + 20, R(0));
    BL(0x802B78D4u, hle_searchInside__Q23EGG7ArchiveFPFPvPvPC11ARCDirEntryPCc_vPv);
    R(3) = gm_u32(R(1) + 8);
}

/* ================================================================== EGG::DvdFile */

/* 0x802B7D00: virtual calls */
static void egg_b7d00(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802B7D70: calls OSLockMutex, OSUnlockMutex, OSGetCurrentThread, DVDReadAsyncPrio, fn_802B7E50;
 * a 32-byte frame */
static void egg_b7d70(GM_CTX) {
    I2_FN(0x802B7D70u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(3) + 8;
    BL(0x802B7DA4u, OSLockMutex_801B2E60);
    R(0) = gm_u32(R(28) + 196);
    if (CMPS(R(0), 0) == 0) {
        BL(0x802B7DC4u, hle_OSGetCurrentThread);
        gm_set_u32(R(28) + 196, R(3));
        R(7) = GM_HA(FN_802B7EB0);
        R(6) = R(31);
        R(4) = R(29);
        R(5) = R(30);
        R(3) = R(28) + 60;
        R(7) = FN_802B7EB0;
        NV_R(31, -1);
        R(8) = 2;
        BL(0x802B7DECu, DVDReadAsyncPrio_801CAA30);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(28);
            BL(0x802B7DFCu, hle_fn_802B7E50);
            NV_R(31, R(3));
        }
        R(0) = 0;
        gm_set_u32(R(28) + 196, R(0));
        R(3) = R(28) + 8;
        BL(0x802B7E10u, OSUnlockMutex_801B2F40);
        R(3) = R(31);
    } else {
        R(3) = R(28) + 8;
        BL(0x802B7DB8u, OSUnlockMutex_801B2F40);
        R(3) = -1;
    }
}

/* 0x802B7E40: a leaf */
static void egg_b7e40(GM_CTX) {
    R(3) = -1;
}

/* 0x802B7E50: calls OSLockMutex, OSReceiveMessage, OSUnlockMutex; a 32-byte frame */
static void egg_b7e50(GM_CTX) {
    I2_FN(0x802B7E50u);
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x802B7E6Cu, OSLockMutex_801B2E60);
    R(3) = R(31) + 160;
    R(4) = R(1) + 8;
    R(5) = 1;
    BL(0x802B7E7Cu, OSReceiveMessage_801B24C0);
    R(0) = 0;
    gm_set_u32(R(31) + 196, R(0));
    R(3) = R(31) + 8;
    BL(0x802B7E8Cu, OSUnlockMutex_801B2F40);
    R(3) = gm_u32(R(1) + 8);
}

/* 0x802B7EB0: calls OSSendMessage */
static void egg_b7eb0(GM_CTX) {
    R(6) = gm_u32(R(4) + 60);
    R(4) = R(3);
    R(5) = 0;
    R(3) = R(6) + 160;
    OSSendMessage_801B23F0(ctx, base);
}

/* 0x802B8480: calls fn_801D6850; a 16-byte frame */
static void egg_b8480(GM_CTX) {
    I2_FN(0x802B8480u);
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(5));
    R(3) = R(3) + 12;
    BL(0x802B849Cu, fn_801D6850);
    R(3) = 1;
}

/* 0x802B84B0: calls fn_801D68C0; a 16-byte frame */
static void egg_b84b0(GM_CTX) {
    I2_FN(0x802B84B0u);
    R(3) = R(3) + 12;
    BL(0x802B84C4u, fn_801D68C0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802B84E0: calls CXInitUncompContextLH; a 16-byte frame */
static void egg_b84e0(GM_CTX) {
    I2_FN(0x802B84E0u);
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(5));
    R(3) = R(3) + 12;
    BL(0x802B84FCu, CXInitUncompContextLH_801D6F20);
    R(3) = 1;
}

/* 0x802B8510: calls CXReadUncompLH; a 16-byte frame */
static void egg_b8510(GM_CTX) {
    I2_FN(0x802B8510u);
    R(3) = R(3) + 12;
    BL(0x802B8524u, CXReadUncompLH_801D6F60);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802B8540: calls fn_801D7B00; a 16-byte frame */
static void egg_b8540(GM_CTX) {
    I2_FN(0x802B8540u);
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(5));
    R(3) = R(3) + 12;
    BL(0x802B855Cu, fn_801D7B00);
    R(3) = 1;
}

/* 0x802B8570: calls fn_801D7D50; a 16-byte frame */
static void egg_b8570(GM_CTX) {
    I2_FN(0x802B8570u);
    R(3) = R(3) + 12;
    BL(0x802B8584u, fn_801D7D50);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802B85A0: a leaf */
static void egg_b85a0(GM_CTX) {
    R(0) = gm_u8(R(3) + 5);
    R(5) = gm_u8(R(3) + 6);
    R(4) = gm_u8(R(3) + 7);
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(3) = gm_u8(R(3) + 4);
    R(4) = (rotl32(R(5), 8) & 0xFF00u) | (R(4) & ~0xFF00u);
    R(0) = (rotl32(R(3), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
    R(3) = R(4) |R(0);
}

/* 0x802B85D0: a leaf */
static void egg_b85d0(GM_CTX) {
    R(5) = 0;
    R(0) = 16;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(5));
    gm_set_u8(R(3) + 18, R(0));
    gm_set_u32(R(3) + 8, R(5));
    gm_set_u8(R(3) + 12, R(5));
    gm_set_u8(R(3) + 13, R(5));
    gm_set_u8(R(3) + 14, R(5));
    gm_set_u8(R(3) + 15, R(5));
    gm_set_u16(R(3) + 16, R(5));
}

/* 0x802B8600: a leaf */
static void egg_b8600(GM_CTX) {
    R(10) = 0;
    for (;;) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPS(R(0), 0) != 0) {
            GM_LOOP();
            R(8) = gm_u8(R(3) + 0);
            R(0) = R(8) - 1;
            gm_set_u8(R(3) + 0, R(0));
            R(8) = R(0) & 0xFFu;
            if (CMPU(R(8), 0xFu) != 0) {
                if (CMPU(R(8), 0xEu) != 0) {
                    if (CMPU(R(8), 0xDu) != 0) {
                        if (CMPU(R(8), 0xCu) != 0) {
                            if (CMPU(R(8), 0x8u) >= 0) {
                                R(0) = R(8) - 8;
                                R(8) = gm_u8(R(5) + 0);
                                R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                                R(9) = gm_u32(R(4) + 0);
                                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(8) << s_; }
                                R(0) = R(9) |R(0);
                                gm_set_u32(R(4) + 0, R(0));
                            }
                        } else {
                            R(0) = gm_u8(R(5) + 0);
                            if (CMPU(R(0), 0x30u) != 0) {
                                R(3) = -1;
                                return;
                            }
                        }
                    } else {
                        R(0) = gm_u8(R(5) + 0);
                        if (CMPU(R(0), 0x7Au) != 0) {
                            R(3) = -1;
                            return;
                        }
                    }
                } else {
                    R(0) = gm_u8(R(5) + 0);
                    if (CMPU(R(0), 0x61u) != 0) {
                        R(3) = -1;
                        return;
                    }
                }
            } else {
                R(0) = gm_u8(R(5) + 0);
                if (CMPU(R(0), 0x59u) != 0) {
                    R(3) = -1;
                    return;
                }
            }
            { uint32_t a_ = R(6); R(6) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(6) < a_; }
            CR0(ctx, R(6));
            R(10) = R(10) + 1;
            R(5) = R(5) + 1;
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 0);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(10);
                    return;
                }
            }
        } else {
            if (CMPS(R(7), 0) > 0) {
                R(0) = gm_u32(R(4) + 0);
                if (CMPS(R(7), R(0)) < 0) {
                    gm_set_u32(R(4) + 0, R(7));
                }
            }
            R(3) = R(10);
            return;
        }
    }
}

/* 0x802B8700: calls fn_802B8600; a 32-byte frame */
static void egg_b8700(GM_CTX) {
    I2_FN(0x802B8700u);
    NV_R(31, R(4));
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 18);
    if (CMPS(R(0), 0) != 0) {
        R(7) = gm_u32(R(3) + 8);
        R(4) = R(3) + 4;
        R(5) = R(31);
        R(6) = R(30);
        R(3) = R(3) + 18;
        BL(0x802B8748u, hle_fn_802B8600);
        NV_R(30, R(30) - R(3));
        CR0(ctx, R(30));
        NV_R(31, R(31) + R(3));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 18);
            if (CMPS(R(0), 0) != 0) {
                R(3) = -1;
                return;
            } else {
                R(3) = gm_u32(R(29) + 4);
                return;
            }
        }
    }
    R(5) = 128;
    R(3) = 1;
    R(6) = 0;
    R(7) = 2;
    for (;;) {
        R(8) = gm_u32(R(29) + 4);
        if (CMPS(R(8), 0) > 0) {
            GM_LOOP();
            R(0) = gm_u8(R(29) + 15);
            if (CMPU(R(0), 0x2u) != 0) {
                if (CMPU(R(0), 0x1u) != 0) {
                    R(0) = gm_u8(R(29) + 12);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = gm_u8(R(31) + 0);
                        { uint32_t a_ = R(30); R(30) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(30) < a_; }
                        CR0(ctx, R(30));
                        gm_set_u8(R(29) + 13, R(0));
                        NV_R(31, R(31) + 1);
                        gm_set_u8(R(29) + 12, R(5));
                        if (CR_BIT(ctx, 2)) {
                            break;
                        }
                    }
                    R(4) = gm_u8(R(29) + 13);
                    R(0) = gm_u8(R(29) + 12);
                    R(0) = R(4) &R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(31) + 0);
                        NV_R(31, R(31) + 1);
                        gm_set_u8(R(29) + 14, R(0));
                        gm_set_u8(R(29) + 15, R(3));
                    } else {
                        R(4) = gm_u32(R(29) + 0);
                        R(0) = gm_u8(R(31) + 0);
                        NV_R(31, R(31) + 1);
                        gm_set_u8(R(4) + 0, R(0));
                        R(0) = R(4) + 1;
                        R(4) = gm_u32(R(29) + 4);
                        gm_set_u32(R(29) + 0, R(0));
                        R(0) = R(4) - 1;
                        gm_set_u32(R(29) + 4, R(0));
                    }
                    R(0) = gm_u8(R(29) + 12);
                    NV_R(30, R(30) - 1);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
                    gm_set_u8(R(29) + 12, R(0));
                } else {
                    R(0) = gm_u8(R(29) + 14);
                    NV_R(30, R(30) - 1);
                    R(4) = gm_u8(R(31) + 0);
                    NV_R(31, R(31) + 1);
                    R(4) = (rotl32(R(0), 8) & 0xFF00u) | (R(4) & ~0xFF00u);
                    R(8) = rotl32(R(4), 20) & 0xFFFFFu;
                    CR0(ctx, R(8));
                    R(4) = R(4) & 0xFFFu;
                    R(0) = R(4) + 1;
                    gm_set_u16(R(29) + 16, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(29) + 4);
                        R(9) = R(8) + 2;
                        if (CMPU(R(9), R(4)) > 0) {
                            R(0) = gm_u32(R(29) + 8);
                            if (CMPS(R(0), 0) != 0) {
                                R(9) = R(4) & 0xFFFFu;
                            } else {
                                R(3) = -4;
                                return;
                            }
                        }
                        R(0) = gm_u32(R(29) + 4);
                        R(0) = R(0) - R(9);
                        gm_set_u32(R(29) + 4, R(0));
                        R(0) = R(0) | 0x0u;
                        for (;;) {
                            R(8) = gm_u32(R(29) + 0);
                            { uint32_t a_ = R(9); R(9) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(9) < a_; }
                            CR0(ctx, R(9));
                            R(0) = gm_u16(R(29) + 16);
                            R(4) = R(8) - R(0);
                            R(0) = gm_u8(R(4) + 0);
                            gm_set_u8(R(8) + 0, R(0));
                            R(4) = gm_u32(R(29) + 0);
                            R(0) = R(4) + 1;
                            gm_set_u32(R(29) + 0, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        }
                        gm_set_u8(R(29) + 15, R(6));
                    } else {
                        gm_set_u8(R(29) + 15, R(7));
                    }
                }
            } else {
                R(4) = gm_u8(R(31) + 0);
                NV_R(31, R(31) + 1);
                NV_R(30, R(30) - 1);
                R(9) = R(4) + 18;
                if (CMPU(R(9), R(8)) > 0) {
                    R(0) = gm_u32(R(29) + 8);
                    if (CMPS(R(0), 0) != 0) {
                        R(9) = R(8) & 0xFFFFu;
                    } else {
                        R(3) = -4;
                        return;
                    }
                }
                R(0) = gm_u32(R(29) + 4);
                R(0) = R(0) - R(9);
                gm_set_u32(R(29) + 4, R(0));
                for (;;) {
                    R(8) = gm_u32(R(29) + 0);
                    { uint32_t a_ = R(9); R(9) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(9) < a_; }
                    CR0(ctx, R(9));
                    R(0) = gm_u16(R(29) + 16);
                    R(4) = R(8) - R(0);
                    R(0) = gm_u8(R(4) + 0);
                    gm_set_u8(R(8) + 0, R(0));
                    R(4) = gm_u32(R(29) + 0);
                    R(0) = R(4) + 1;
                    gm_set_u32(R(29) + 0, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                }
                gm_set_u8(R(29) + 15, R(6));
            }
            if (CMPS(R(30), 0) == 0) {
                break;
            }
        } else {
            break;
        }
    }
    R(3) = gm_u32(R(29) + 4);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(29) + 8);
        if (CMPS(R(0), 0) == 0) {
            if (CMPU(R(30), 0x20u) > 0) {
                R(3) = -3;
            }
        }
    }
}

/* 0x802B8970: calls fn_802B85D0; a 16-byte frame */
static void egg_b8970(GM_CTX) {
    I2_FN(0x802B8970u);
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(5));
    R(3) = R(3) + 12;
    BL(0x802B898Cu, hle_fn_802B85D0);
    R(3) = 1;
}

/* 0x802B89A0: calls fn_802B8700; a 16-byte frame */
static void egg_b89a0(GM_CTX) {
    I2_FN(0x802B89A0u);
    R(3) = R(3) + 12;
    BL(0x802B89B4u, hle_fn_802B8700);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802B89D0: calls fn_802B85A0 */
static void egg_b89d0(GM_CTX) {
    R(3) = R(4);
    hle_fn_802B85A0(ctx, base);
}

/* 0x802B89E0: a leaf */
static void egg_b89e0(GM_CTX) {
    R(3) = 32;
}

/* 0x802B89F0: calls CXGetUncompressedSize */
static void egg_b89f0(GM_CTX) {
    R(3) = R(4);
    CXGetUncompressedSize_801D8150(ctx, base);
}

/* 0x802B8A00: a leaf */
static void egg_b8a00(GM_CTX) {
    R(3) = 32;
}

/* 0x802B8A10: calls CXGetUncompressedSize */
static void egg_b8a10(GM_CTX) {
    R(3) = R(4);
    CXGetUncompressedSize_801D8150(ctx, base);
}

/* 0x802B8A20: a leaf */
static void egg_b8a20(GM_CTX) {
    R(3) = 32;
}

/* 0x802B8A30: calls CXGetUncompressedSize */
static void egg_b8a30(GM_CTX) {
    R(3) = R(4);
    CXGetUncompressedSize_801D8150(ctx, base);
}

/* 0x802B8A40: a leaf */
static void egg_b8a40(GM_CTX) {
    R(3) = 32;
}

/* ================================================================== EGG::Allocator */

/* 0x802B8B80: calls fn_802BA2D0, fn_80228DD0, OSLockMutex, fn_80228DF0, OSUnlockMutex; a 16-byte
 * frame */
static void egg_b8b80(GM_CTX) {
    I2_FN(0x802B8B80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x802B8BA0u, hle_fn_802BA2D0);
    R(3) = GM_HA(VT_EGG_HEAP);
    R(5) = 0;
    R(3) = VT_EGG_HEAP;
    R(0) = STR_80429B20;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(30) + 40;
    R(4) = 8;
    gm_set_u32(R(30) + 16, R(31));
    gm_set_u32(R(30) + 20, R(5));
    gm_set_u32(R(30) + 24, R(5));
    gm_set_u32(R(30) + 52, R(0));
    gm_set_u16(R(30) + 28, R(5));
    BL(0x802B8BD4u, hle_fn_80228DD0);
    NV_R(31, GM_HA(D_80423890));
    R(3) = D_80423890;
    BL(0x802B8BE0u, OSLockMutex_801B2E60);
    R(3) = GM_HA(D_80423880);
    R(4) = R(30);
    R(3) = D_80423880;
    BL(0x802B8BF0u, hle_fn_80228DF0);
    R(3) = R(31) + 14480;
    BL(0x802B8BF8u, OSUnlockMutex_801B2F40);
    R(3) = R(30);
}

/* ================================================================== EGG::Heap */

/* 0x802B8C20 EGG::Heap::__dt: calls OSLockMutex, fn_80228F80, OSUnlockMutex, fn_802BA330,
 * __dl__FPv; a 32-byte frame */
static void egg_EGG_Heap___dt(GM_CTX) {
    I2_FN(0x802B8C20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_EGG_HEAP);
        NV_R(31, GM_HA(D_80423890));
        R(4) = VT_EGG_HEAP;
        gm_set_u32(R(3) + 0, R(4));
        R(3) = D_80423890;
        BL(0x802B8C60u, OSLockMutex_801B2E60);
        R(3) = GM_HA(D_80423880);
        R(4) = R(29);
        R(3) = D_80423880;
        BL(0x802B8C70u, hle_fn_80228F80);
        R(3) = R(31) + 14480;
        BL(0x802B8C78u, OSUnlockMutex_801B2F40);
        R(3) = R(29);
        R(4) = 0;
        BL(0x802B8C84u, hle_fn_802BA330);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x802B8C94u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x802B8E80: calls OSLockMutex, fn_80228FF0, OSUnlockMutex; a 32-byte frame */
static void egg_b8e80(GM_CTX) {
    I2_FN(0x802B8E80u);
    R(4) = GM_HA(D_80423890);
    NV_R(30, 0);
    NV_R(29, R(3));
    R(3) = D_80423890;
    BL(0x802B8EACu, OSLockMutex_801B2E60);
    R(0) = gm_u32(D_8042AE14);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0;
        NV_R(31, 0x80420000u);
        for (;;) {
            R(3) = R(31) + 14464;
            BL(0x802B8EE0u, hle_fn_80228FF0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = R(3);
            if (!CR_BIT(ctx, 2)) {
                GM_LOOP();
                R(0) = gm_u32(R(3) + 16);
                if (CMPU(R(0), R(29)) == 0) {
                    NV_R(30, R(4));
                    break;
                }
            } else {
                break;
            }
        }
    }
    R(3) = GM_HA(D_80423890);
    R(3) = D_80423890;
    BL(0x802B8EF8u, OSUnlockMutex_801B2F40);
    R(3) = R(30);
}

/* 0x802B9080: calls OSLockMutex, fn_80228FF0, OSUnlockMutex; virtual calls; a 32-byte frame */
static void egg_b9080(GM_CTX) {
    I2_FN(0x802B9080u);
    R(3) = GM_HA(D_80423890);
    NV_R(27, 0);
    R(3) = D_80423890;
    NV_R(30, 0);
    NV_R(31, 0);
    BL(0x802B90ACu, OSLockMutex_801B2E60);
    NV_R(29, 0x80420000u);
    NV_R(28, 0x90000000u);
    for (;;) {
        R(4) = R(27);
        R(3) = R(29) + 14464;
        BL(0x802B9134u, hle_fn_80228FF0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            GM_LOOP();
            cr_cmp_u(ctx, 0, R(3), R(28));
            NV_R(26, 0);
            if (!CR_BIT(ctx, 0)) {
                R(12) = gm_u32(R(27) + 0);
                R(3) = R(27);
                R(4) = 4;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x802B90FCu; ppc_call_indirect(ctx, base, ctx->ctr);
                NV_R(31, R(31) + R(3));
            } else {
                R(12) = gm_u32(R(27) + 0);
                R(3) = R(27);
                R(4) = 4;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x802B90DCu; ppc_call_indirect(ctx, base, ctx->ctr);
                NV_R(30, R(30) + R(3));
            }
            for (;;) {
                R(4) = R(26);
                R(3) = R(29) + 14464;
                BL(0x802B911Cu, hle_fn_80228FF0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(26, R(3));
                if (!CR_BIT(ctx, 2)) {
                    GM_LOOP();
                    R(0) = gm_u32(R(27) + 24);
                    if (CMPU(R(0), R(3)) == 0) break;     /* (the block's owner: the next block) */
                } else {
                    break;
                }
            }
        } else {
            break;
        }
    }
    R(3) = GM_HA(D_80423890);
    R(3) = D_80423890;
    BL(0x802B914Cu, OSUnlockMutex_801B2F40);
    R(11) = R(1) + 32;
}

/* 0x802B9170 EGG::Heap::becomeCurrentHeap: calls OSLockMutex, OSUnlockMutex; a 32-byte frame */
static void egg_EGG_Heap_becomeCurrentHeap(GM_CTX) {
    I2_FN(0x802B9170u);
    NV_R(31, GM_HA(D_80423890));
    NV_R(29, R(3));
    R(3) = D_80423890;
    BL(0x802B9198u, OSLockMutex_801B2E60);
    NV_R(30, gm_u32(EGG_HEAP_S_CURRENT_HEAP));
    R(3) = R(31) + 14480;
    gm_set_u32(EGG_HEAP_S_CURRENT_HEAP, R(29));
    BL(0x802B91A8u, OSUnlockMutex_801B2F40);
    R(3) = R(30);
}

/* ================================================================== operator new / delete */

/* 0x802B9210 __nw__FUl: calls EGG::Heap::alloc */
static void egg___nw__FUl(GM_CTX) {
    R(4) = 4;
    R(5) = 0;
    hle_alloc__Q23EGG4HeapFUliPQ23EGG4Heap(ctx, base);
}

/* 0x802B9230: calls EGG::Heap::alloc */
static void egg_b9230(GM_CTX) {
    R(5) = 0;
    hle_alloc__Q23EGG4HeapFUliPQ23EGG4Heap(ctx, base);
}

/* 0x802B9240 __nw__FUlPQ23EGG4Heapi: calls EGG::Heap::alloc */
static void egg___nw__FUlPQ23EGG4Heapi(GM_CTX) {
    R(0) = R(4);
    R(4) = R(5);
    R(5) = R(0);
    hle_alloc__Q23EGG4HeapFUliPQ23EGG4Heap(ctx, base);
}

/* 0x802B9250 __nwa__FUl: calls EGG::Heap::alloc */
static void egg___nwa__FUl(GM_CTX) {
    R(4) = 4;
    R(5) = 0;
    hle_alloc__Q23EGG4HeapFUliPQ23EGG4Heap(ctx, base);
}

/* 0x802B9260: calls EGG::Heap::alloc */
static void egg_b9260(GM_CTX) {
    R(5) = 0;
    hle_alloc__Q23EGG4HeapFUliPQ23EGG4Heap(ctx, base);
}

/* 0x802B9270 __nwa__FUlPQ23EGG4Heapi: calls EGG::Heap::alloc */
static void egg___nwa__FUlPQ23EGG4Heapi(GM_CTX) {
    R(0) = R(4);
    R(4) = R(5);
    R(5) = R(0);
    hle_alloc__Q23EGG4HeapFUliPQ23EGG4Heap(ctx, base);
}

/* 0x802B9280 __dl__FPv: calls EGG::Heap::free */
static void egg___dl__FPv(GM_CTX) {
    R(4) = 0;
    hle_free__Q23EGG4HeapFPvPQ23EGG4Heap(ctx, base);
}

/* 0x802B92E0: calls fn_802B9010, fn_801D4430, EGG::Heap::__dt, __dl__FPv; a 16-byte frame */
static void egg_b92e0(GM_CTX) {
    I2_FN(0x802B92E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034FD60);
        R(4) = VT_8034FD60;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x802B9314u, hle_fn_802B9010);
        R(3) = gm_u32(R(30) + 16);
        BL(0x802B931Cu, fn_801D4430);
        R(3) = R(30);
        R(4) = 0;
        BL(0x802B9328u, hle___dt__Q23EGG4HeapFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802B9338u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== EGG::ExpHeap */

/* 0x802B9500: calls fn_802B8F20; virtual calls; a 16-byte frame */
static void egg_b9500(GM_CTX) {
    I2_FN(0x802B9500u);
    NV_R(30, R(3));
    R(12) = gm_u32(D_8042AE38);
    if (CMPS(R(12), 0) != 0) {
        ctx->ctr = R(12);
        ctx->lr = 0x802B952Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(30);
    BL(0x802B9534u, hle_fn_802B8F20);
    R(12) = gm_u32(R(30) + 0);
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = -1;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    ctx->lr = 0x802B9550u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x802B9570u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x802B9680: calls fn_801D4AA0; virtual calls; a 16-byte frame */
static void egg_b9680(GM_CTX) {
    I2_FN(0x802B9680u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 16);
    BL(0x802B96A0u, fn_801D4AA0);
    NV_R(31, R(3) + 56);
    if (CMPU(R(31), 0x38u) > 0) {
        R(3) = gm_u32(R(30) + 24);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(5) = R(31);
            R(4) = gm_u32(R(30) + 20);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            ctx->lr = 0x802B96D0u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(3) = R(31);
            return;
        }
    }
    R(3) = 0;
}

/* 0x802B9770: a leaf */
static void egg_b9770(GM_CTX) {
    R(3) = 1;
}

/* ================================================================== EGG::FrmHeap */

/* 0x802B99D0: calls fn_801D50B0 */
static void egg_b99d0(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    fn_801D50B0(ctx, base);
}

/* 0x802B99E0: virtual calls */
static void egg_b99e0(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(4) = 4;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802B9B00: calls fn_802B9010, fn_801D52E0, EGG::Heap::__dt, __dl__FPv; a 16-byte frame */
static void egg_b9b00(GM_CTX) {
    I2_FN(0x802B9B00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034FDC0);
        R(4) = VT_8034FDC0;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x802B9B34u, hle_fn_802B9010);
        R(3) = gm_u32(R(30) + 16);
        BL(0x802B9B3Cu, fn_801D52E0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x802B9B48u, hle___dt__Q23EGG4HeapFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802B9B58u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== EGG::UnitHeap */

/* 0x802B9C60: calls fn_802B8F20; virtual calls; a 16-byte frame */
static void egg_b9c60(GM_CTX) {
    I2_FN(0x802B9C60u);
    NV_R(30, R(3));
    R(12) = gm_u32(D_8042AE38);
    if (CMPS(R(12), 0) != 0) {
        ctx->ctr = R(12);
        ctx->lr = 0x802B9C8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(30);
    BL(0x802B9C94u, hle_fn_802B8F20);
    R(12) = gm_u32(R(30) + 0);
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = -1;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    ctx->lr = 0x802B9CB0u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x802B9CD0u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x802B9D40: a leaf */
static void egg_b9d40(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    R(3) = gm_u32(R(3) + 64);
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(5)) + (uint32_t)(R(3)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    { uint64_t t_ = (uint64_t)(uint32_t)(R(5)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(0) = R(5) - R(0);
    R(3) = R(3) &R(0);
}

/* 0x802B9D60: calls fn_801D5420; a 16-byte frame */
static void egg_b9d60(GM_CTX) {
    I2_FN(0x802B9D60u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 56);
    if (CMPS(R(4), R(0)) <= 0) {
        R(3) = gm_u32(R(3) + 16);
        BL(0x802B9D90u, fn_801D5420);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = gm_u32(R(31) + 16);
            R(3) = gm_u32(R(3) + 64);
        }
    } else {
        R(3) = 0;
    }
}

/* 0x802B9DC0: a leaf */
static void egg_b9dc0(GM_CTX) {
    R(3) = 0;
}

/* 0x802B9DD0: calls fn_801D55A0 */
static void egg_b9dd0(GM_CTX) {
    R(5) = R(3);
    R(3) = R(4);
    R(4) = gm_u32(R(5) + 16);
    fn_801D55A0(ctx, base);
}

/* 0x802B9DE0: calls fn_801D5420 */
static void egg_b9de0(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    fn_801D5420(ctx, base);
}

/* 0x802B9E20: calls fn_802B9DE0; a 16-byte frame */
static void egg_b9e20(GM_CTX) {
    I2_FN(0x802B9E20u);
    R(4) = gm_u32(R(3) + 16);
    NV_R(31, gm_u32(R(4) + 64));
    BL(0x802B9E3Cu, hle_fn_802B9DE0);
    R(3) = (int32_t)R(31) * (int32_t)R(3);
}

/* 0x802B9E60: a leaf */
static void egg_b9e60(GM_CTX) {
    R(3) = 3;
}

/* 0x802B9EB0: calls fn_802B9010, fn_801D4C10, EGG::Heap::__dt, __dl__FPv; a 16-byte frame */
static void egg_b9eb0(GM_CTX) {
    I2_FN(0x802B9EB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034FDF0);
        R(4) = VT_8034FDF0;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x802B9EE4u, hle_fn_802B9010);
        R(3) = gm_u32(R(30) + 16);
        BL(0x802B9EECu, fn_801D4C10);
        R(3) = R(30);
        R(4) = 0;
        BL(0x802B9EF8u, hle___dt__Q23EGG4HeapFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802B9F08u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== EGG::AssertHeap */

/* 0x802BA0F0: calls fn_802B8F20; virtual calls; a 16-byte frame */
static void egg_ba0f0(GM_CTX) {
    I2_FN(0x802BA0F0u);
    NV_R(30, R(3));
    R(12) = gm_u32(D_8042AE38);
    if (CMPS(R(12), 0) != 0) {
        ctx->ctr = R(12);
        ctx->lr = 0x802BA11Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(30);
    BL(0x802BA124u, hle_fn_802B8F20);
    R(12) = gm_u32(R(30) + 0);
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = -1;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    ctx->lr = 0x802BA140u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x802BA160u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x802BA180: a leaf */
static void egg_ba180(GM_CTX) {
    R(3) = 0;
}

/* 0x802BA190: a leaf */
static void egg_ba190(GM_CTX) {

}

/* 0x802BA1A0: a leaf */
static void egg_ba1a0(GM_CTX) {
    R(3) = 0;
}

/* 0x802BA1B0: a leaf */
static void egg_ba1b0(GM_CTX) {
    R(3) = 0;
}

/* 0x802BA1C0: a leaf */
static void egg_ba1c0(GM_CTX) {
    R(3) = 0;
}

/* 0x802BA1D0: calls fn_801D5020; virtual calls; a 16-byte frame */
static void egg_ba1d0(GM_CTX) {
    I2_FN(0x802BA1D0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 16);
    BL(0x802BA1F0u, fn_801D5020);
    NV_R(31, R(3) + 56);
    if (CMPU(R(31), 0x38u) > 0) {
        R(3) = gm_u32(R(30) + 24);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(5) = R(31);
            R(4) = gm_u32(R(30) + 20);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            ctx->lr = 0x802BA220u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(3) = R(31);
            return;
        }
    }
    R(3) = 0;
}

/* 0x802BA250: virtual calls */
static void egg_ba250(GM_CTX) {
    R(5) = R(3);
    R(3) = gm_u32(R(3) + 4);
    R(5) = gm_u32(R(5) + 8);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802BA270: virtual calls */
static void egg_ba270(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802BA290: a leaf */
static void egg_ba290(GM_CTX) {
    R(6) = D_8042F118;
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(6));
    gm_set_u32(R(4) + 4, R(3));
    gm_set_u32(R(4) + 8, R(5));
    gm_set_u32(R(4) + 12, R(0));
}

/* 0x802BA2C0: a leaf */
static void egg_ba2c0(GM_CTX) {
    R(3) = 4;
}

/* 0x802BA3B0: calls EGG::Heap::alloc, OSCreateThread, fn_802BA800; a 32-byte frame */
static void egg_ba3b0(GM_CTX) {
    I2_FN(0x802BA3B0u);
    R(8) = GM_HA(VT_8034FE30);
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    R(8) = VT_8034FE30;
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(3));
    gm_set_u32(R(3) + 0, R(8));
    if (CR_BIT(ctx, 2)) {
        R(7) = gm_u32(EGG_HEAP_S_CURRENT_HEAP);
    }
    R(0) = R(4) & 0xFFFFFFE0u;
    gm_set_u32(R(3) + 4, R(7));
    R(5) = R(7);
    R(4) = 32;
    gm_set_u32(R(3) + 56, R(0));
    R(3) = R(0);
    BL(0x802BA408u, hle_alloc__Q23EGG4HeapFUliPQ23EGG4Heap);
    gm_set_u32(R(29) + 52, R(3));
    R(3) = 792;
    R(5) = gm_u32(R(29) + 4);
    R(4) = 32;
    BL(0x802BA41Cu, hle_alloc__Q23EGG4HeapFUliPQ23EGG4Heap);
    R(7) = gm_u32(R(29) + 56);
    R(4) = GM_HA(FN_802BA860);
    R(0) = gm_u32(R(29) + 52);
    R(5) = R(29);
    gm_set_u32(R(29) + 8, R(3));
    R(8) = R(31);
    R(4) = FN_802BA860;
    R(6) = R(0) + R(7);
    R(9) = 1;
    BL(0x802BA444u, OSCreateThread_801B5130);
    R(0) = 0;
    gm_set_u32(R(29) + 60, R(0));
    R(5) = gm_u32(R(29) + 4);
    R(3) = R(29);
    gm_set_u32(R(29) + 64, R(0));
    R(4) = R(30);
    BL(0x802BA460u, hle_fn_802BA800);
    R(3) = R(29);
}

/* ================================================================== EGG::Thread */

/* 0x802BA500: calls fn_80228F80, OSIsThreadTerminated, fn_801B57C0, OSCancelThread,
 * EGG::Heap::free, __dl__FPv; a 16-byte frame */
static void egg_ba500(GM_CTX) {
    I2_FN(0x802BA500u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034FE30);
        R(5) = GM_HA(D_804238A8);
        R(4) = VT_8034FE30;
        gm_set_u32(R(3) + 0, R(4));
        R(4) = R(30);
        R(3) = D_804238A8;
        BL(0x802BA540u, hle_fn_80228F80);
        R(0) = gm_u32(R(30) + 4);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(30) + 8);
            BL(0x802BA554u, hle_OSIsThreadTerminated);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(30) + 8);
                BL(0x802BA564u, fn_801B57C0);
                R(3) = gm_u32(R(30) + 8);
                BL(0x802BA56Cu, OSCancelThread_801B5490);
            }
            R(3) = gm_u32(R(30) + 52);
            R(4) = gm_u32(R(30) + 4);
            BL(0x802BA578u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
            R(3) = gm_u32(R(30) + 8);
            R(4) = gm_u32(R(30) + 4);
            BL(0x802BA584u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
        }
        R(3) = gm_u32(R(30) + 44);
        R(4) = 0;
        BL(0x802BA590u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802BA5A0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== EGG::ConfigurationData */

/* 0x802BA9F0 EGG::ConfigurationData::run: virtual calls; a 16-byte frame */
static void egg_EGG_ConfigurationData_run(GM_CTX) {
    I2_FN(0x802BA9F0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(D_8042AE70));
    for (;;) {
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAA20u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAA30u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAA44u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAA58u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAA68u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 16);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAA7Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAA90u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAAA0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAAB4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAAC4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAAD8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAAE8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAAFCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAB0Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAB20u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAB30u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAB44u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAB54u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAB68u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAB78u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 16);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAB8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ctx->lr = 0x802BABA0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            ctx->lr = 0x802BABBCu; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x802BABCCu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802BABE0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x802BABF0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAC04u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAC18u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAC28u; ppc_call_indirect(ctx, base, ctx->ctr);
        GM_LOOP();
    }
}

/* 0x802BACF0: calls EGG::Video::getTickPerVRetrace */
static void egg_bacf0(GM_CTX) {
    hle_getTickPerVRetrace__Q23EGG5VideoFv(ctx, base);
}

/* 0x802BAD00: calls GXDrawDone, OSGetTick, VIWaitForRetrace, fn_802BAED0, fn_802BAF70; virtual
 * calls; a 16-byte frame */
static void egg_bad00(GM_CTX) {
    I2_FN(0x802BAD00u);
    do {
        NV_R(31, R(3));
        BL(0x802BAD18u, GXDrawDone_801C4EA0);
        R(0) = gm_u8(R(31) + 0);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x802BAD38u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = gm_u8(R(3) + 12);
            if (CMPU(R(0), 0x1u) != 0) {
                break;
            } else {
                BL(0x802BAD48u, hle_OSGetTick);
                R(4) = gm_u32(R(31) + 32);
                R(0) = gm_u32(D_8042AE50);
                R(3) = R(3) - R(4);
                if (CMPU(R(3), R(0)) <= 0) {
                    break;
                }
            }
        }
        BL(0x802BAD60u, VIWaitForRetrace_801BCCF0);
    } while (0);
    for (;;) {
        R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAD7Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) == 0) {
            GM_LOOP();
            BL(0x802BAD68u, VIWaitForRetrace_801BCCF0);
        } else {
            break;
        }
    }
    R(3) = R(31);
    BL(0x802BAD90u, hle_fn_802BAED0);
    R(3) = R(31);
    BL(0x802BAD98u, hle_fn_802BAF70);
    R(3) = gm_u32(R(31) + 16);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 16, R(0));
}

/* 0x802BADD0: a leaf */
static void egg_badd0(GM_CTX) {

}

/* 0x802BADE0: a leaf */
static void egg_bade0(GM_CTX) {

}

/* 0x802BADF0: calls OSGetTick, fn_801BDED0, fn_801BDE50, fn_802BC440; virtual calls; a 16-byte
 * frame */
static void egg_badf0(GM_CTX) {
    I2_FN(0x802BADF0u);
    NV_R(31, R(3));
    BL(0x802BAE0Cu, hle_OSGetTick);
    gm_set_u32(R(31) + 32, R(3));
    BL(0x802BAE14u, fn_801BDED0);
    R(4) = gm_u32(R(31) + 12);
    R(0) = gm_u8(R(31) + 8);
    R(3) = R(3) - R(4);
    if (CMPU(R(3), R(0)) >= 0) {
        R(0) = gm_u8(R(31) + 9);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            ctx->lr = 0x802BAE48u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = gm_u8(R(3) + 4);
            NV_R(30, R(3));
            R(0) = R(0) & 0x1u;
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
            BL(0x802BAE60u, fn_801BDE50);
            R(0) = gm_u8(R(30) + 4);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(30) + 4);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(30) + 4, R(0));
            } else {
                R(0) = gm_u8(R(30) + 4);
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(30) + 4, R(0));
            }
            R(0) = gm_u8(R(31) + 9);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(31) + 9, R(0));
        }
        R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x802BAEA8u; ppc_call_indirect(ctx, base, ctx->ctr);
        BL(0x802BAEACu, hle_fn_802BC440);
        BL(0x802BAEB0u, fn_801BDED0);
        gm_set_u32(R(31) + 12, R(3));
    }
}

/* ================================================================== eggColorFader.cpp */

/* 0x802BB0E0: a leaf */
static void egg_bb0e0(GM_CTX) {
    gm_set_u16(R(3) + 10, R(4));
}

/* 0x802BB150: a leaf */
static void egg_bb150(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = cntlzw(R(0));
    R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 2;
        R(0) = 0;
        gm_set_u32(R(3) + 4, R(4));
        gm_set_u16(R(3) + 12, R(0));
    }
    R(3) = R(5);
}

/* 0x802BB180: a leaf */
static void egg_bb180(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(0) = R(4) - 1;
    R(0) = cntlzw(R(0));
    R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 3;
        R(0) = 0;
        gm_set_u32(R(3) + 4, R(4));
        gm_set_u16(R(3) + 12, R(0));
    }
    R(3) = R(5);
}

/* 0x802BB540: calls __dl__FPv; a 16-byte frame */
static void egg_bb540(GM_CTX) {
    I2_FN(0x802BB540u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802BB568u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* ================================================================== EGG::AsyncDisplay */

/* 0x802BB600: a leaf */
static void egg_bb600(GM_CTX) {
    LFS(1, R(3) + 156);
    LFS(2, R(3) + 160);
    LFS(0, F_1_F138);
    FS(1, F(1) + F(2));
    STFS(R(3) + 156, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(3) + 9);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            FS(0, F(1) - F(2));
            R(0) = gm_u8(R(3) + 9);
            R(0) = R(0) | 0x10u;
            STFS(R(3) + 156, 0);
            gm_set_u8(R(3) + 9, R(0));
        } else {
            R(0) = gm_u8(R(3) + 9);
            FS(0, F(1) - F(0));
            R(0) = R(0) & 0xEFu;
            CR0(ctx, R(0));
            STFS(R(3) + 156, 0);
            gm_set_u8(R(3) + 9, R(0));
        }
    }
}

/* 0x802BB660: calls GXDrawDone, OSSleepThread, OSGetTick, VIWaitForRetrace, OSReceiveMessage,
 * EGG::AsyncDisplay::clearEFB, fn_802BAED0, fn_802BB600, fn_802BAF70; virtual calls; a 16-byte
 * frame */
static void egg_bb660(GM_CTX) {
    I2_FN(0x802BB660u);
    NV_R(31, R(3));
    R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802BB68Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    BL(0x802BB690u, GXDrawDone_801C4EA0);
    R(0) = gm_u8(R(31) + 0);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 96;
        BL(0x802BB6A4u, OSSleepThread_801B5C90);
    }
    R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
    NV_R(30, 0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802BB6BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 12);
    if (CMPU(R(0), 0x1u) != 0) {
        R(0) = gm_u32(R(31) + 152);
        NV_R(30, 0);
        if (CMPS(R(0), 1) == 0) {
            R(0) = gm_u8(R(31) + 9);
            R(0) = R(0) & 0x40u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, 1);
            }
        }
        for (;;) {
            R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x802BB748u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(4) = gm_u32(R(31) + 172);
            R(0) = gm_u8(R(3) + 12);
            R(0) = R(0) - R(4);
            if (CMPS(R(0), 1) <= 0) {
                GM_LOOP();
            } else {
                R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x802BB770u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = gm_u32(R(3) + 4);
                if (CMPS(R(0), 0) != 0) {
                    break;
                } else {
                    if (CMPS(R(30), 0) == 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                }
            }
            R(3) = R(31) + 104;
            R(4) = R(31) + 136;
            R(5) = 1;
            BL(0x802BB71Cu, OSReceiveMessage_801B24C0);
            for (;;) {
                R(3) = R(31) + 104;
                R(4) = R(31) + 136;
                R(5) = 0;
                BL(0x802BB72Cu, OSReceiveMessage_801B24C0);
                if (CMPS(R(3), 0) != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
        }
    } else {
        BL(0x802BB6CCu, hle_OSGetTick);
        R(4) = gm_u32(R(31) + 32);
        R(0) = gm_u32(D_8042AE50);
        R(3) = R(3) - R(4);
        if (CMPU(R(3), R(0)) > 0) {
            BL(0x802BB6E4u, VIWaitForRetrace_801BCCF0);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = R(31);
        BL(0x802BB7B0u, hle_fn_802BAED0);
    } else {
        R(3) = R(31);
        BL(0x802BB794u, hle_clearEFB__Q23EGG12AsyncDisplayFv);
        R(0) = gm_u8(R(31) + 9);
        R(0) = R(0) & 0xBFu;
        CR0(ctx, R(0));
        gm_set_u8(R(31) + 9, R(0));
        BL(0x802BB7A4u, GXDrawDone_801C4EA0);
    }
    R(0) = gm_u32(R(31) + 152);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31);
        BL(0x802BB7C4u, hle_fn_802BB600);
    }
    R(5) = gm_u32(R(31) + 172);
    R(3) = R(31);
    R(4) = gm_u32(R(31) + 16);
    R(0) = R(5) + 1;
    gm_set_u32(R(31) + 172, R(0));
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 16, R(0));
    BL(0x802BB7E4u, hle_fn_802BAF70);
}

/* 0x802BB840: calls OSGetTick, OSSendMessage, fn_801B5D80, fn_801BDED0, fn_801BDE50, fn_802BC440;
 * virtual calls; a 16-byte frame */
static void egg_bb840(GM_CTX) {
    I2_FN(0x802BB840u);
    NV_R(31, R(3));
    BL(0x802BB85Cu, hle_OSGetTick);
    R(0) = gm_u32(R(31) + 152);
    gm_set_u32(R(31) + 32, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(31) + 168);
        R(3) = gm_u32(R(31) + 164);
        R(4) = R(4) + 1;
        R(0) = gm_u8(R(31) + 8);
        R(3) = R(4) - R(3);
        gm_set_u32(R(31) + 168, R(4));
        if (CMPU(R(3), R(0)) >= 0) {
            R(0) = gm_u8(R(31) + 9);
            R(3) = R(31) + 104;
            gm_set_u32(R(31) + 164, R(4));
            R(4) = R(31) + 136;
            R(0) = R(0) | 0x8u;
            R(5) = 0;
            gm_set_u8(R(31) + 9, R(0));
            BL(0x802BB8ACu, OSSendMessage_801B23F0);
            R(3) = gm_u32(R(31) + 172);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 172, R(0));
            }
        }
        R(3) = R(31) + 96;
        BL(0x802BB8C8u, fn_801B5D80);
    }
    R(0) = gm_u8(R(31) + 9);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x802BB8D8u, fn_801BDED0);
        R(4) = gm_u32(R(31) + 12);
        R(0) = gm_u8(R(31) + 8);
        R(3) = R(3) - R(4);
        if (CMPU(R(3), R(0)) >= 0) {
            R(0) = gm_u8(R(31) + 9);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                ctx->lr = 0x802BB90Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = gm_u8(R(3) + 4);
                NV_R(30, R(3));
                R(0) = R(0) & 0x1u;
                R(0) = cntlzw(R(0));
                R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
                BL(0x802BB924u, fn_801BDE50);
                R(0) = gm_u8(R(30) + 4);
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(30) + 4);
                    R(0) = R(0) & 0xFEu;
                    gm_set_u8(R(30) + 4, R(0));
                } else {
                    R(0) = gm_u8(R(30) + 4);
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(30) + 4, R(0));
                }
                R(0) = gm_u8(R(31) + 9);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(31) + 9, R(0));
            }
            R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x802BB96Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            BL(0x802BB970u, hle_fn_802BC440);
            BL(0x802BB974u, fn_801BDED0);
            R(0) = gm_u8(R(31) + 9);
            gm_set_u32(R(31) + 12, R(3));
            R(0) = R(0) & 0xF7u;
            CR0(ctx, R(0));
            gm_set_u8(R(31) + 9, R(0));
        }
    }
}

/* 0x802BBA10: calls EGG::Video::getTickPerVRetrace, EGG::Video::getTickPerVRetrace */
static void egg_bba10(GM_CTX) {
    R(0) = gm_u32(R(3) + 152);
    if (CMPS(R(0), 1) != 0) {
        hle_getTickPerVRetrace__Q23EGG5VideoFv(ctx, base);
    } else {
        R(3) = 0;
        hle_getTickPerVRetrace__Q23EGG5VideoFUl(ctx, base);
    }
}

/* ================================================================== EGG::Video */

/* 0x802BBF40 EGG::Video::getTickPerVRetrace: calls __cvt_fp2unsigned; a 16-byte frame */
static void egg_EGG_Video_getTickPerVRetrace(GM_CTX) {
    I2_FN(0x802BBF40u);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 0x1u) > 0) {
        LFS(2, F_59_94);
    } else {
        LFS(2, F_50);
    }
    R(3) = GM_HA(D_800000F8);
    R(0) = 0x43300000u;
    R(3) = gm_u32(D_800000F8);
    gm_set_u32(R(1) + 8, R(0));
    R(0) = rotl32(R(3), 30) & 0x3FFFFFFFu;
    { uint32_t ea_ = D_I2F_UNSIGNED_F150; ctx->f[1].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 12, R(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    FS(1, F(0) / F(2));
    BL(0x802BBF90u, __cvt_fp2unsigned_802DCC4C);
}

/* 0x802BBFA0 EGG::Video::getTickPerVRetrace: calls VIGetTvFormat, EGG::Video::getTickPerVRetrace; a
 * 16-byte frame */
static void egg_EGG_Video_getTickPerVRetrace_2(GM_CTX) {
    I2_FN(0x802BBFA0u);
    BL(0x802BBFB0u, VIGetTvFormat_801BE010);
    BL(0x802BBFB4u, hle_getTickPerVRetrace__Q23EGG5VideoFUl);
}

/* ================================================================== EGG::XfbManager */

/* 0x802BC270 EGG::XfbManager::attach: calls OSDisableInterrupts, fn_802BC230, OSRestoreInterrupts;
 * a 32-byte frame */
static void egg_EGG_XfbManager_attach(GM_CTX) {
    I2_FN(0x802BC270u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x802BC298u, OSDisableInterrupts_801B1140);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(31, R(3));
    NV_R(30, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        BL(0x802BC2B4u, hle_fn_802BC230);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 0;
            gm_set_u32(R(29) + 8, R(0));
            R(3) = gm_u32(R(28) + 0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(3) + 16);
                gm_set_u32(R(3) + 12, R(29));
                R(3) = gm_u32(R(28) + 0);
                R(0) = gm_u32(R(3) + 16);
                gm_set_u32(R(29) + 16, R(0));
                R(3) = gm_u32(R(28) + 0);
                gm_set_u32(R(3) + 16, R(29));
                R(0) = gm_u32(R(28) + 0);
                gm_set_u32(R(29) + 12, R(0));
            } else {
                gm_set_u32(R(28) + 0, R(29));
                gm_set_u32(R(28) + 4, R(29));
                gm_set_u32(R(29) + 12, R(29));
                gm_set_u32(R(29) + 16, R(29));
            }
            R(4) = gm_u8(R(28) + 12);
            NV_R(30, 1);
            R(3) = gm_u8(R(28) + 13);
            R(0) = R(4) + 1;
            gm_set_u8(R(28) + 12, R(0));
            R(0) = R(3) + 1;
            gm_set_u8(R(28) + 13, R(0));
        }
    }
    R(3) = R(31);
    BL(0x802BC32Cu, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x802BC350: calls GXSetZMode, GXSetAlphaUpdate, GXSetColorUpdate, fn_801C6150, fn_801C4AD0,
 * GXDrawDone, OSDisableInterrupts, OSRestoreInterrupts; a 16-byte frame */
static void egg_bc350(GM_CTX) {
    I2_FN(0x802BC350u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 12);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(3) + 0);
            gm_set_u32(R(3) + 4, R(0));
        }
    }
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(4), 0) != 0) {
            R(3) = 1;
            R(4) = 7;
            R(5) = 1;
            BL(0x802BC3B0u, GXSetZMode_801C8E70);
            R(3) = 1;
            BL(0x802BC3B8u, GXSetAlphaUpdate_801C8E40);
            R(3) = 1;
            BL(0x802BC3C0u, GXSetColorUpdate_801C8E10);
        }
        R(3) = gm_u32(R(30) + 4);
        R(4) = R(31) & 0xFFu;
        R(3) = gm_u32(R(3) + 4);
        BL(0x802BC3D0u, hle_fn_801C6150);
        BL(0x802BC3D4u, fn_801C4AD0);
        BL(0x802BC3D8u, GXDrawDone_801C4EA0);
        BL(0x802BC3DCu, OSDisableInterrupts_801B1140);
        R(4) = gm_u32(R(30) + 4);
        R(0) = 1;
        gm_set_u32(R(4) + 8, R(0));
        R(0) = gm_u32(R(30) + 8);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(30) + 4);
            gm_set_u32(R(30) + 8, R(0));
        }
        R(4) = gm_u32(R(30) + 4);
        R(4) = gm_u32(R(4) + 12);
        R(0) = gm_u32(R(4) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 0;
        }
        gm_set_u32(R(30) + 4, R(4));
        BL(0x802BC420u, hle_OSRestoreInterrupts);
    }
}

/* ================================================================== EGG::GraphicsFifo */

/* 0x802BC5D0: calls GXGetGPStatus, EGG::Heap::free, __dl__FPv; a 32-byte frame */
static void egg_bc5d0(GM_CTX) {
    I2_FN(0x802BC5D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8034FF60);
        NV_R(31, D_8042AE64);
        R(4) = VT_8034FF60;
        gm_set_u32(R(3) + 0, R(4));
        for (;;) {
            R(4) = R(31) + 1;
            R(5) = R(31) + 2;
            R(6) = R(31) + 3;
            R(7) = R(31) + 4;
            R(3) = D_8042AE64;
            BL(0x802BC620u, hle_GXGetGPStatus);
            R(0) = gm_u8(R(31) + 2);
            if (CMPS(R(0), 0) == 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        R(3) = gm_u32(R(29) + 8);
        R(4) = 0;
        BL(0x802BC638u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x802BC648u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x802BC6E0: calls memset */
static void egg_bc6e0(GM_CTX) {
    R(4) = 0;
    R(5) = 176;
    memset_800046B4(ctx, base);
}

/* 0x802BC6F0: a leaf */
static void egg_bc6f0(GM_CTX) {
    do {
        LFS(1, R(3) + 96);
        R(0) = 0;
        LFS(0, F_M0_25);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            LFS(0, F_0_25);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                break;
            }
        }
        LFS(0, F_M0_5);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, F_0_5_F16C);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                R(0) = R(0) | 0x80000u;
            }
        } else {
            R(0) = 0;
            R(0) = R(0) | 0x40000u;
        }
    } while (0);
    LFS(1, R(3) + 100);
    LFS(0, F_M0_25);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, F_0_25);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(0);
            return;
        }
    }
    LFS(0, F_M0_5);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_5_F16C);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(0) & 0xFFFDFFFFu;
            R(0) = R(0) | 0x10000u;
        }
    } else {
        R(0) = R(0) & 0xFFFEFFFFu;
        R(0) = R(0) | 0x20000u;
    }
    R(3) = R(0);
}

/* 0x802BC900: calls WPADControlMotor */
static void egg_bc900(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    R(4) = 1;
    WPADControlMotor_801E14E0(ctx, base);
}

/* 0x802BC910: calls WPADControlMotor */
static void egg_bc910(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    R(4) = 0;
    WPADControlMotor_801E14E0(ctx, base);
}

/* 0x802BC920: calls __nw__FUl, fn_802BDD00, fn_802BDD60; a 16-byte frame */
static void egg_bc920(GM_CTX) {
    I2_FN(0x802BC920u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = 32;
    BL(0x802BC944u, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x802BC950u, hle_fn_802BDD00);
    }
    gm_set_u32(R(30) + 2888, R(3));
    R(4) = R(31);
    R(5) = R(30);
    BL(0x802BC960u, hle_fn_802BDD60);
}

/* ================================================================== EGG::CoreController */

/* 0x802BC980 EGG::CoreController::startPatternRumble: calls fn_802BDF70 */
static void egg_EGG_CoreController_startPatternRumble(GM_CTX) {
    R(3) = gm_u32(R(3) + 2888);
    if (CMPS(R(3), 0) != 0) {
        hle_fn_802BDF70(ctx, base);
    }
}

/* 0x802BC9A0: calls fn_802BDFC0 */
static void egg_bc9a0(GM_CTX) {
    R(3) = gm_u32(R(3) + 2888);
    if (CMPS(R(3), 0) != 0) {
        hle_fn_802BDFC0(ctx, base);
    }
}

/* 0x802BC9C0: calls fn_802BDDF0 */
static void egg_bc9c0(GM_CTX) {
    R(3) = gm_u32(R(3) + 2888);
    if (CMPS(R(3), 0) != 0) {
        hle_fn_802BDDF0(ctx, base);
    }
}

/* 0x802BCDE0: calls fn_801ED3B0, WPADProbe, fn_802BC6F0, fn_802BC9E0, fn_802BC900, fn_802BC910,
 * fn_802BDE60, fn_802BC8C0; a 96-byte frame */
static void egg_bcde0(GM_CTX) {
    I2_FN(0x802BCDE0u);
    R(5) = 16;
    R(6) = R(1) + 12;
    NV_R(31, R(3));
    R(4) = R(31) + 24;
    R(3) = gm_u32(R(3) + 4);
    BL(0x802BCE10u, fn_801ED3B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(31) + 2840, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(1) + 12);
        if (CMPS(R(0), -1) == 0) {
            R(0) = 1;
            gm_set_u32(R(31) + 2840, R(0));
        }
    }
    R(3) = gm_u32(R(31) + 4);
    R(4) = R(1) + 8;
    BL(0x802BCE3Cu, WPADProbe_801E0F40);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(1) + 8);
        if (CMPU(R(0), 0xFDu) != 0) {
            R(0) = gm_u8(R(31) + 2844);
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(31) + 2844, R(0));
        } else {
            R(0) = gm_u8(R(31) + 2844);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(31) + 2844, R(0));
        }
    } else {
        if (CMPS(R(3), -1) == 0) {
            R(0) = gm_u8(R(31) + 2844);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(31) + 2844, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 2840);
    if (CMPS(R(0), 0) > 0) {
        R(0) = gm_u8(R(31) + 116);
        NV_R(30, R(31) + 24);
        NV_R(29, gm_u32(R(31) + 8));
        if (CMPS(R(0), 1) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 8, R(0));
        } else {
            R(3) = R(30);
            BL(0x802BCEB0u, hle_fn_802BC6F0);
            gm_set_u32(R(31) + 8, R(3));
        }
        R(7) = gm_u32(R(31) + 8);
        R(4) = gm_u32(R(30) + 0);
        R(3) = gm_u32(R(30) + 4);
        R(6) = R(7) & ~R(29);
        R(0) = gm_u32(R(30) + 8);
        R(5) = R(29) & ~R(7);
        R(4) = R(4) & 0xFFF0FFFFu;
        R(3) = R(3) & 0xFFF0FFFFu;
        R(0) = R(0) & 0xFFF0FFFFu;
        gm_set_u32(R(31) + 12, R(6));
        R(4) = (rotl32(R(7), 0) & 0xF0000u) | (R(4) & ~0xF0000u);
        R(3) = (rotl32(R(6), 0) & 0xF0000u) | (R(3) & ~0xF0000u);
        R(0) = (rotl32(R(5), 0) & 0xF0000u) | (R(0) & ~0xF0000u);
        gm_set_u32(R(31) + 16, R(5));
        gm_set_u32(R(30) + 0, R(4));
        gm_set_u32(R(30) + 4, R(3));
        gm_set_u32(R(30) + 8, R(0));
    }
    LFS(0, R(31) + 2892);
    R(0) = 3;
    STFS(R(31) + 2940, 0);
    R(8) = R(31);
    R(6) = R(31) + 2848;
    R(7) = R(1) + 56;
    LFS(0, R(31) + 2896);
    R(9) = R(31) + 3012;
    STFS(R(31) + 2944, 0);
    R(4) = 0;
    R(5) = 0;
    R(11) = 0;
    LFS(0, R(31) + 2900);
    R(3) = 1;
    STFS(R(31) + 2948, 0);
    LFS(0, R(31) + 2904);
    STFS(R(31) + 2952, 0);
    LFS(0, R(31) + 2908);
    STFS(R(31) + 2956, 0);
    LFS(0, R(31) + 2912);
    STFS(R(31) + 2960, 0);
    LFS(0, R(31) + 2916);
    STFS(R(31) + 2964, 0);
    LFS(0, R(31) + 2920);
    STFS(R(31) + 2968, 0);
    LFS(0, R(31) + 2924);
    STFS(R(31) + 2972, 0);
    LFS(0, R(31) + 2928);
    STFS(R(31) + 2976, 0);
    LFS(0, R(31) + 2932);
    STFS(R(31) + 2980, 0);
    LFS(0, R(31) + 2936);
    STFS(R(31) + 2984, 0);
    LFS(2, R(31) + 44);
    LFS(1, R(31) + 40);
    LFS(0, R(31) + 36);
    gm_set_u8(R(31) + 2988, R(4));
    STFS(R(1) + 56, 0);
    STFS(R(1) + 60, 1);
    STFS(R(1) + 64, 2);
    ctx->ctr = R(0);
    for (;;) {
        LFS(2, R(7) + 0);
        LFS(1, R(6) + 0);
        LFS(0, R(31) + 3008);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            { uint32_t s_ = R(11) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
            R(4) = gm_u8(R(31) + 2988);
            R(0) = ~(R(0) | R(0));
            R(0) = R(0) & 0xFFu;
            R(0) = R(4) &R(0);
            gm_set_u8(R(31) + 2988, R(0));
            gm_set_u32(R(8) + 2996, R(5));
        } else {
            R(4) = gm_u32(R(8) + 2996);
            R(10) = gm_u32(R(31) + 2992);
            R(0) = R(4) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(10), (int32_t)R(0));
            gm_set_u32(R(8) + 2996, R(0));
            if (!CR_BIT(ctx, 1)) {
                gm_set_u32(R(8) + 2996, R(10));
                { uint32_t s_ = R(11) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
                R(0) = R(0) & 0xFFu;
                R(4) = gm_u8(R(31) + 2988);
                R(0) = R(4) |R(0);
                gm_set_u8(R(31) + 2988, R(0));
                STFS(R(9) + 0, 2);
            }
        }
        R(6) = R(6) + 4;
        R(7) = R(7) + 4;
        R(8) = R(8) + 4;
        R(9) = R(9) + 4;
        R(11) = R(11) + 1;
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
        } else {
            break;
        }
    }
    R(3) = R(31);
    R(4) = R(31) + 2892;
    R(5) = 1;
    BL(0x802BD03Cu, hle_fn_802BC9E0);
    R(0) = gm_u8(R(31) + 2876);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 2885);
        R(3) = 1;
        R(4) = gm_u32(R(31) + 2872);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) &R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x802BD074u, hle_fn_802BC910);
        } else {
            R(3) = R(31);
            BL(0x802BD068u, hle_fn_802BC900);
        }
        R(3) = gm_u8(R(31) + 2885);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u8(R(31) + 2885, R(0));
        } else {
            R(3) = gm_u8(R(31) + 2884);
            R(0) = R(3) - 1;
            gm_set_u8(R(31) + 2885, R(0));
        }
        R(0) = gm_u32(R(31) + 2880);
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 2880, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x802BD0B0u, hle_fn_802BC910);
            R(0) = 0;
            gm_set_u8(R(31) + 2876, R(0));
        }
    }
    R(3) = gm_u32(R(31) + 2888);
    if (CMPS(R(3), 0) != 0) {
        BL(0x802BD0C8u, hle_fn_802BDE60);
    }
    R(0) = gm_u32(R(31) + 24);
    NV_R(29, 1);
    if (CMPS(R(0), 0) != 0) {
        NV_R(29, 0);
    }
    if (CMPS(R(29), 0) != 0) {
        LFS(4, R(31) + 40);
        LFS(3, R(31) + 36);
        LFS(1, R(31) + 2852);
        LFS(0, R(31) + 2848);
        FS(7, F(1) - F(4));
        LFS(5, R(31) + 44);
        FS(8, F(0) - F(3));
        LFS(1, R(31) + 2856);
        STFS(R(1) + 32, 3);
        FS(6, F(1) - F(5));
        FS(2, F(8) * F(8));
        LFS(0, F_0_01);
        FS(1, F(7) * F(7));
        STFS(R(1) + 36, 4);
        FS(3, F(6) * F(6));
        STFS(R(1) + 40, 5);
        FS(1, F(2) + F(1));
        STFS(R(1) + 44, 8);
        FS(1, F(3) + F(1));
        STFS(R(1) + 48, 7);
        STFS(R(1) + 52, 6);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(4) = R(31);
        R(3) = R(1) + 16;
        BL(0x802BD158u, hle_fn_802BC8C0);
        LFS(1, R(31) + 2864);
        LFS(0, R(1) + 20);
        LFS(2, R(31) + 2860);
        FS(3, F(1) - F(0));
        LFS(1, R(1) + 16);
        LFS(0, F_0_05);
        FS(2, F(2) - F(1));
        STFS(R(1) + 28, 3);
        FS(1, F(3) * F(3));
        STFS(R(1) + 24, 2);
        FS(2, F(2) * F(2));
        FS(1, F(2) + F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 2868, R(0));
    } else {
        R(3) = 0x30000u;
        R(4) = gm_u32(R(31) + 2868);
        R(0) = R(3) + 19392;
        if (CMPU(R(4), R(0)) < 0) {
            R(0) = R(4) + 1;
            gm_set_u32(R(31) + 2868, R(0));
        }
    }
}

/* 0x802BD290: calls fn_802BD360, fn_802BA330, __dl__FPv; a 16-byte frame */
static void egg_bd290(GM_CTX) {
    I2_FN(0x802BD290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_80350020);
        R(4) = VT_80350020;
        gm_set_u32(R(3) + 0, R(4));
        R(0) = gm_u32(D_8042AE74);
        if (CMPU(R(3), R(0)) == 0) {
            BL(0x802BD2D0u, hle_fn_802BD360);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x802BD2DCu, hle_fn_802BA330);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802BD2ECu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== EGG::CoreControllerMgr */

/* 0x802BD360: a leaf */
static void egg_bd360(GM_CTX) {
    R(0) = 0;
    gm_set_u32(D_8042AE70, R(0));
    gm_set_u32(D_8042AE74, R(0));
}

/* 0x802BD3F0: a leaf */
static void egg_bd3f0(GM_CTX) {

}

/* 0x802BD400: virtual calls */
static void egg_bd400(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(D_8042AE84);
    R(12) = gm_u32(R(3) + 16);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802BD420: virtual calls; a 16-byte frame */
static void egg_bd420(GM_CTX) {
    I2_FN(0x802BD420u);
    R(4) = R(3);
    R(3) = gm_u32(D_8042AE84);
    R(12) = gm_u32(R(3) + 16);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x802BD444u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x802BD7C0: calls __dla__FPv, __dl__FPv; a 16-byte frame */
static void egg_bd7c0(GM_CTX) {
    I2_FN(0x802BD7C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 8);
        R(4) = GM_HA(VT_80350004);
        R(4) = VT_80350004;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(0);
            BL(0x802BD804u, hle___dla__FPv);
            R(0) = 0;
            gm_set_u32(R(30) + 8, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802BD81Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802BD840: calls __dla__FPv, __dl__FPv; a 16-byte frame */
static void egg_bd840(GM_CTX) {
    I2_FN(0x802BD840u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 8);
        R(4) = GM_HA(VT_8034FFE8);
        R(4) = VT_8034FFE8;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(0);
            BL(0x802BD884u, hle___dla__FPv);
            R(0) = 0;
            gm_set_u32(R(30) + 8, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802BD89Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802BDB70: a leaf */
static void egg_bdb70(GM_CTX) {
    R(0) = gm_u8(R(3) + 24);
    cr_cmp_s(ctx, 1, (int32_t)R(5), 0);
    gm_set_u32(R(3) + 4, R(4));
    R(0) = R(0) & 0xEFu;
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 8, R(4));
    R(0) = R(0) & 0xDFu;
    CR0(ctx, R(0));
    gm_set_u8(R(3) + 24, R(0));
    if (!CR_BIT(ctx, 4)) {
        if (CR_BIT(ctx, 5)) {
            R(0) = R(0) | 0x30u;
            gm_set_u8(R(3) + 24, R(0));
        }
    } else {
        R(0) = R(0) | 0x10u;
        gm_set_u8(R(3) + 24, R(0));
    }
    R(0) = gm_u8(R(3) + 24);
    gm_set_u32(R(3) + 12, R(5));
    R(0) = R(0) | 0x1u;
    R(0) = R(0) & 0xFDu;
    CR0(ctx, R(0));
    R(0) = R(0) | 0x8u;
    gm_set_u8(R(3) + 24, R(0));
}

/* 0x802BDF70: calls fn_802BE010, fn_802BDB70; a 16-byte frame */
static void egg_bdf70(GM_CTX) {
    I2_FN(0x802BDF70u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = R(6);
    BL(0x802BDF94u, hle_fn_802BE010);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(30);
        R(5) = R(31);
        BL(0x802BDFA8u, hle_fn_802BDB70);
    }
}

/* 0x802BE0C0: calls __dl__FPv; a 16-byte frame */
static void egg_be0c0(GM_CTX) {
    I2_FN(0x802BE0C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802BE0E8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802BE100: calls __dl__FPv; a 16-byte frame */
static void egg_be100(GM_CTX) {
    I2_FN(0x802BE100u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802BE128u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802BE140: a leaf */
static void egg_be140(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(0) = R(4) &R(0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802BE160: a leaf */
static void egg_be160(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(0) = R(4) &R(0);
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802BE180: a leaf */
static void egg_be180(GM_CTX) {
    R(0) = gm_u32(R(3) + 32);
    R(3) = R(4) &R(0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x802BE1A0: a leaf */
static void egg_be1a0(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(0) = R(4) &R(0);
    R(3) = R(0) - R(4);
    R(0) = R(4) - R(0);
    R(0) = R(3) |R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x802BE1C0: a leaf */
static void egg_be1c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(3) = R(4) &R(0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x802BE1E0: calls fn_801EA9A0 */
static void egg_be1e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    fn_801EA9A0(ctx, base);
}

/* 0x802BE1F0: calls fn_801EA980 */
static void egg_be1f0(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    fn_801EA980(ctx, base);
}

/* 0x802BE200: calls fn_801EA960 */
static void egg_be200(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    fn_801EA960(ctx, base);
}

/* 0x802BE260: calls __nwa__FUlPQ23EGG4Heapi; virtual calls; a 16-byte frame */
static void egg_be260(GM_CTX) {
    I2_FN(0x802BE260u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u32(R(3) + 4, R(4));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(EGG_HEAP_S_CURRENT_HEAP));
    }
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(31);
    R(5) = 4;
    R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    BL(0x802BE2A0u, hle___nwa__FUlPQ23EGG4Heapi);
    gm_set_u32(R(30) + 8, R(3));
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802BE2BCu; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802BE340: calls __nwa__FUlPQ23EGG4Heapi; virtual calls; a 16-byte frame */
static void egg_be340(GM_CTX) {
    I2_FN(0x802BE340u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u32(R(3) + 4, R(4));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(EGG_HEAP_S_CURRENT_HEAP));
    }
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(31);
    R(5) = 4;
    R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    BL(0x802BE380u, hle___nwa__FUlPQ23EGG4Heapi);
    gm_set_u32(R(30) + 8, R(3));
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x802BE39Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* ================================================================== EGG::Math<f> */

/* 0x802BE4D0: calls cos; a 16-byte frame */
static void egg_be4d0(GM_CTX) {
    I2_FN(0x802BE4D0u);
    BL(0x802BE4E0u, hle_cos);
    F(1) = frsp(F(1));
}

/* 0x802BE500: calls tan; a 16-byte frame */
static void egg_be500(GM_CTX) {
    I2_FN(0x802BE500u);
    BL(0x802BE510u, hle_tan);
    F(1) = frsp(F(1));
}

/* 0x802BE530: calls fn_801C08A0 */
static void egg_be530(GM_CTX) {
    fn_801C08A0(ctx, base);
}

/* ================================================================== EGG::Vector2f */

/* 0x802BE7C0: calls __dl__FPv; a 16-byte frame */
static void egg_be7c0(GM_CTX) {
    I2_FN(0x802BE7C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802BE7E8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802BE800: a leaf */
static void egg_be800(GM_CTX) {
    R(5) = gm_u32(R(3) + 4);
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(4) + 8, R(3));
    gm_set_u32(R(4) + 4, R(5));
    gm_set_u32(R(5) + 8, R(4));
}

/* 0x802BE820: virtual calls */
static void egg_be820(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802BE830: virtual calls; a 16-byte frame */
static void egg_be830(GM_CTX) {
    I2_FN(0x802BE830u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x802BE858u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x802BE86Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* ================================================================== EGG::LookAtCamera */

/* 0x802BE8D0: virtual calls; a 16-byte frame */
static void egg_be8d0(GM_CTX) {
    I2_FN(0x802BE8D0u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 0);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    ctx->lr = 0x802BE8F8u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(2, R(3) + 40);
    LFS(1, R(3) + 36);
    LFS(0, R(3) + 32);
    STFS(R(31) + 0, 0);
    STFS(R(31) + 4, 1);
    STFS(R(31) + 8, 2);
}

/* 0x802BE930: virtual calls; a 16-byte frame */
static void egg_be930(GM_CTX) {
    I2_FN(0x802BE930u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 0);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    ctx->lr = 0x802BE958u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(2, R(3) + 8);
    LFS(1, R(3) + 4);
    LFS(0, R(3) + 0);
    STFS(R(31) + 0, 0);
    STFS(R(31) + 4, 1);
    STFS(R(31) + 8, 2);
}

/* 0x802BE990: virtual calls; a 16-byte frame */
static void egg_be990(GM_CTX) {
    I2_FN(0x802BE990u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 0);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    ctx->lr = 0x802BE9B8u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(2, R(3) + 24);
    LFS(1, R(3) + 20);
    LFS(0, R(3) + 16);
    STFS(R(31) + 0, 0);
    STFS(R(31) + 4, 1);
    STFS(R(31) + 8, 2);
}

/* 0x802BE9F0: a leaf */
static void egg_be9f0(GM_CTX) {
    R(3) = R(3) + 52;
}

/* 0x802BEC60: a leaf */
static void egg_bec60(GM_CTX) {

}

/* 0x802BEC70: calls GXLoadPosMtxImm, fn_802BE530, GXLoadNrmMtxImm; a 64-byte frame */
static void egg_bec70(GM_CTX) {
    I2_FN(0x802BEC70u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x802BEC90u, GXLoadPosMtxImm_801C9940);
    R(3) = R(31) + 4;
    R(4) = R(1) + 8;
    BL(0x802BEC9Cu, hle_fn_802BE530);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x802BECA8u, GXLoadNrmMtxImm_801C99C0);
}

/* 0x802BECC0: a leaf */
static void egg_becc0(GM_CTX) {

}

/* 0x802BECD0: a leaf */
static void egg_becd0(GM_CTX) {
    R(5) = gm_u32(R(4) + 100);
    R(0) = gm_u32(R(4) + 104);
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 0, R(5));
    R(0) = gm_u32(R(4) + 108);
    gm_set_u32(R(3) + 8, R(0));
}

/* 0x802BED00: a leaf */
static void egg_bed00(GM_CTX) {
    R(3) = R(3) + 4;
}

/* 0x802BED10: calls GXSetChanCtrl, GXSetChanAmbColor, GXSetChanMatColor, GXSetBlendMode,
 * GXSetZMode, GXSetZCompLoc, GXSetNumTexGens, GXSetNumChans, fn_801C58B0, GXSetTevOrder,
 * GXSetTevOp, GXSetNumTevStages, GXSetColorUpdate, GXSetAlphaUpdate, GXSetAlphaCompare,
 * GXSetCullMode, GXSetDstAlpha, GXSetTevDirect, GXSetNumIndStages, GXSetCurrentMtx, GXClearVtxDesc,
 * GXSetVtxDesc, GXSetVtxAttrFmt; a 16-byte frame */
static void egg_bed10(GM_CTX) {
    I2_FN(0x802BED10u);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x802BED3Cu, GXSetChanCtrl_801C6AF0);
    R(0) = gm_u32(D_8042F1A4);
    R(4) = R(1) + 12;
    gm_set_u32(R(1) + 12, R(0));
    R(3) = 4;
    BL(0x802BED50u, GXSetChanAmbColor_801C6900);
    R(0) = gm_u32(D_8042F1A0);
    R(4) = R(1) + 8;
    gm_set_u32(R(1) + 8, R(0));
    R(3) = 4;
    BL(0x802BED64u, GXSetChanMatColor_801C69E0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 0;
    BL(0x802BED78u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x802BED88u, GXSetZMode_801C8E70);
    R(3) = 1;
    BL(0x802BED90u, GXSetZCompLoc_801C8EB0);
    R(3) = 0;
    BL(0x802BED98u, GXSetNumTexGens_801C4A20);
    R(3) = 1;
    BL(0x802BEDA0u, GXSetNumChans_801C6AC0);
    R(3) = 0;
    BL(0x802BEDA8u, fn_801C58B0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x802BEDBCu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    BL(0x802BEDC8u, GXSetTevOp_801C8250);
    R(3) = 1;
    BL(0x802BEDD0u, GXSetNumTevStages_801C88F0);
    R(3) = 1;
    BL(0x802BEDD8u, GXSetColorUpdate_801C8E10);
    R(3) = 1;
    BL(0x802BEDE0u, GXSetAlphaUpdate_801C8E40);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x802BEDF8u, GXSetAlphaCompare_801C86C0);
    R(3) = 2;
    BL(0x802BEE00u, GXSetCullMode_801C5860);
    R(3) = 0;
    R(4) = 0;
    BL(0x802BEE0Cu, GXSetDstAlpha_801C8FC0);
    R(3) = 0;
    BL(0x802BEE14u, GXSetTevDirect_801C8130);
    R(3) = 1;
    BL(0x802BEE1Cu, GXSetTevDirect_801C8130);
    R(3) = 2;
    BL(0x802BEE24u, GXSetTevDirect_801C8130);
    R(3) = 3;
    BL(0x802BEE2Cu, GXSetTevDirect_801C8130);
    R(3) = 4;
    BL(0x802BEE34u, GXSetTevDirect_801C8130);
    R(3) = 5;
    BL(0x802BEE3Cu, GXSetTevDirect_801C8130);
    R(3) = 6;
    BL(0x802BEE44u, GXSetTevDirect_801C8130);
    R(3) = 7;
    BL(0x802BEE4Cu, GXSetTevDirect_801C8130);
    R(3) = 8;
    BL(0x802BEE54u, GXSetTevDirect_801C8130);
    R(3) = 9;
    BL(0x802BEE5Cu, GXSetTevDirect_801C8130);
    R(3) = 10;
    BL(0x802BEE64u, GXSetTevDirect_801C8130);
    R(3) = 11;
    BL(0x802BEE6Cu, GXSetTevDirect_801C8130);
    R(3) = 12;
    BL(0x802BEE74u, GXSetTevDirect_801C8130);
    R(3) = 13;
    BL(0x802BEE7Cu, GXSetTevDirect_801C8130);
    R(3) = 14;
    BL(0x802BEE84u, GXSetTevDirect_801C8130);
    R(3) = 15;
    BL(0x802BEE8Cu, GXSetTevDirect_801C8130);
    R(3) = 0;
    BL(0x802BEE94u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    BL(0x802BEE9Cu, GXSetCurrentMtx_801C9A60);
    BL(0x802BEEA0u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x802BEEACu, GXSetVtxDesc_801C37C0);
    R(3) = 11;
    R(4) = 1;
    BL(0x802BEEB8u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x802BEED0u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 11;
    R(5) = 1;
    R(6) = 5;
    R(7) = 0;
    BL(0x802BEEE8u, GXSetVtxAttrFmt_801C40B0);
}

/* 0x802BEF00: calls GXBegin; a 48-byte frame */
static void egg_bef00(GM_CTX) {
    I2_FN(0x802BEF00u);
    R(5) = 4;
    NV_R(31, R(4));
    R(4) = 0;
    LFS(0, R(3) + 0);
    LFS(1, R(3) + 4);
    LFS(2, R(3) + 8);
    LFS(3, R(3) + 12);
    R(3) = 128;
    STFS(R(1) + 8, 0);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 2);
    STFS(R(1) + 20, 1);
    STFS(R(1) + 24, 2);
    STFS(R(1) + 28, 3);
    STFS(R(1) + 32, 0);
    STFS(R(1) + 36, 3);
    BL(0x802BEF54u, GXBegin_801C5570);
    R(6) = GM_HA(D_CC008000);
    LFS(0, R(1) + 8);
    STFS(D_CC008000, 0);
    LFS(0, R(1) + 12);
    STFS(D_CC008000, 0);
    LFS(0, F_0_F1A8);
    STFS(D_CC008000, 0);
    LFS(1, R(1) + 16);
    R(3) = gm_u8(R(31) + 3);
    R(4) = gm_u8(R(31) + 2);
    R(5) = gm_u8(R(31) + 1);
    R(0) = gm_u8(R(31) + 0);
    gm_set_u8(D_CC008000, R(0));
    LFS(0, R(1) + 20);
    gm_set_u8(D_CC008000, R(5));
    LFS(3, R(1) + 24);
    gm_set_u8(D_CC008000, R(4));
    LFS(2, R(1) + 28);
    gm_set_u8(D_CC008000, R(3));
    LFS(4, R(1) + 32);
    STFS(D_CC008000, 1);
    LFS(1, R(1) + 36);
    STFS(D_CC008000, 0);
    LFS(0, F_0_F1A8);
    STFS(D_CC008000, 0);
    R(3) = gm_u8(R(31) + 3);
    R(4) = gm_u8(R(31) + 2);
    R(5) = gm_u8(R(31) + 1);
    R(0) = gm_u8(R(31) + 0);
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(5));
    gm_set_u8(D_CC008000, R(4));
    gm_set_u8(D_CC008000, R(3));
    STFS(D_CC008000, 3);
    STFS(D_CC008000, 2);
    LFS(0, F_0_F1A8);
    STFS(D_CC008000, 0);
    R(3) = gm_u8(R(31) + 3);
    R(4) = gm_u8(R(31) + 2);
    R(5) = gm_u8(R(31) + 1);
    R(0) = gm_u8(R(31) + 0);
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(5));
    gm_set_u8(D_CC008000, R(4));
    gm_set_u8(D_CC008000, R(3));
    STFS(D_CC008000, 4);
    STFS(D_CC008000, 1);
    LFS(0, F_0_F1A8);
    STFS(D_CC008000, 0);
    R(5) = gm_u8(R(31) + 3);
    R(4) = gm_u8(R(31) + 2);
    R(3) = gm_u8(R(31) + 1);
    R(0) = gm_u8(R(31) + 0);
    gm_set_u8(D_CC008000, R(0));
    gm_set_u8(D_CC008000, R(3));
    gm_set_u8(D_CC008000, R(4));
    gm_set_u8(D_CC008000, R(5));
}

/* 0x802BF080: calls fn_802BE990, fn_802BE930, fn_802BE8D0; virtual calls; a 112-byte frame */
static void egg_bf080(GM_CTX) {
    I2_FN(0x802BF080u);
    NV_R(31, R(5));
    R(5) = R(6);
    NV_R(30, R(3));
    R(3) = R(1) + 80;
    R(12) = gm_u32(R(4) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ctx->lr = 0x802BF0B4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = R(31);
    R(3) = R(1) + 32;
    BL(0x802BF0C0u, hle_fn_802BE990);
    LFS(2, R(1) + 32);
    R(4) = R(31);
    LFS(1, R(1) + 36);
    R(3) = R(1) + 20;
    LFS(0, R(1) + 40);
    STFS(R(1) + 68, 2);
    STFS(R(1) + 72, 1);
    STFS(R(1) + 76, 0);
    BL(0x802BF0E4u, hle_fn_802BE930);
    LFS(2, R(1) + 20);
    R(4) = R(31);
    LFS(1, R(1) + 24);
    R(3) = R(1) + 8;
    LFS(0, R(1) + 28);
    STFS(R(1) + 44, 2);
    STFS(R(1) + 48, 1);
    STFS(R(1) + 52, 0);
    BL(0x802BF108u, hle_fn_802BE8D0);
    R(12) = gm_u32(R(31) + 0);
    R(4) = R(31);
    LFS(2, R(1) + 8);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 32);
    LFS(1, R(1) + 12);
    LFS(0, R(1) + 16);
    STFS(R(1) + 56, 2);
    STFS(R(1) + 60, 1);
    STFS(R(1) + 64, 0);
    ctx->ctr = R(12);
    ctx->lr = 0x802BF138u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(3, R(1) + 84);
    LFS(2, R(1) + 68);
    LFS(1, R(1) + 72);
    FS(11, F(2) * F(3));
    LFS(0, R(1) + 76);
    FS(10, F(1) * F(3));
    LFS(6, R(1) + 80);
    FS(9, F(0) * F(3));
    LFS(3, R(1) + 44);
    FS(5, F(3) * F(6));
    LFS(4, R(1) + 48);
    LFS(3, R(1) + 52);
    LFS(2, R(30) + 0);
    FS(4, F(4) * F(6));
    FS(3, F(3) * F(6));
    LFS(1, R(30) + 4);
    FS(2, F(2) + F(11));
    LFS(0, R(30) + 8);
    FS(1, F(1) + F(10));
    LFS(12, R(1) + 88);
    LFS(6, R(1) + 56);
    FS(0, F(0) + F(9));
    LFS(7, R(1) + 60);
    FS(2, F(2) + F(5));
    FS(8, F(6) * F(12));
    LFS(6, R(1) + 64);
    FS(7, F(7) * F(12));
    STFS(R(1) + 68, 11);
    FS(6, F(6) * F(12));
    FS(1, F(1) + F(4));
    FS(0, F(0) + F(3));
    STFS(R(1) + 72, 10);
    FS(2, F(2) + F(8));
    FS(1, F(1) + F(7));
    STFS(R(1) + 76, 9);
    FS(0, F(0) + F(6));
    STFS(R(30) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
    STFS(R(1) + 56, 8);
    STFS(R(1) + 60, 7);
    STFS(R(1) + 64, 6);
    STFS(R(1) + 44, 5);
    STFS(R(1) + 48, 4);
    STFS(R(1) + 52, 3);
}

/* 0x802BF210: calls fn_802BF080; virtual calls; a 112-byte frame */
static void egg_bf210(GM_CTX) {
    I2_FN(0x802BF210u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(1) + 68;
    BL(0x802BF240u, hle_fn_802BF080);
    R(12) = gm_u32(R(31) + 0);
    R(4) = R(31);
    R(3) = R(1) + 56;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ctx->lr = 0x802BF258u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(7, R(1) + 76);
    LFS(1, R(1) + 64);
    LFS(0, R(1) + 76);
    FS(8, F(7) - F(1));
    LFS(6, R(1) + 72);
    LFS(5, R(1) + 60);
    LFS(4, R(1) + 68);
    FS(1, F(0) / F(8));
    LFS(3, R(1) + 56);
    LFS(2, R(1) + 68);
    LFS(0, R(1) + 72);
    STFS(R(1) + 76, 31);
    STFS(R(1) + 52, 8);
    FS(5, F(6) - F(5));
    STFS(R(1) + 32, 4);
    FS(3, F(4) - F(3));
    FS(1, F(31) - F(1));
    STFS(R(1) + 48, 5);
    STFS(R(1) + 44, 3);
    FS(3, F(1) * F(3));
    FS(1, F(1) * F(5));
    STFS(R(1) + 12, 6);
    FS(2, F(2) + F(3));
    STFS(R(1) + 28, 7);
    FS(0, F(0) + F(1));
    STFS(R(1) + 68, 2);
    STFS(R(1) + 72, 0);
    R(3) = gm_u32(R(1) + 68);
    R(0) = gm_u32(R(1) + 72);
    gm_set_u32(R(30) + 4, R(0));
    gm_set_u32(R(30) + 0, R(3));
    R(0) = gm_u32(R(1) + 76);
    gm_set_u32(R(30) + 8, R(0));
}

/* 0x802BF300: calls fn_802BF080; virtual calls; a 96-byte frame */
static void egg_bf300(GM_CTX) {
    I2_FN(0x802BF300u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(5));
    NV_R(30, R(3));
    BL(0x802BF32Cu, hle_fn_802BF080);
    R(12) = gm_u32(R(31) + 0);
    R(4) = R(31);
    R(3) = R(1) + 56;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ctx->lr = 0x802BF344u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(5, R(30) + 4);
    LFS(0, R(1) + 60);
    LFS(7, R(30) + 8);
    FS(8, F(5) - F(0));
    LFS(0, R(30) + 4);
    LFS(6, R(1) + 64);
    LFS(4, R(30) + 0);
    FS(1, F(0) / F(8));
    LFS(3, R(1) + 56);
    LFS(2, R(30) + 0);
    LFS(0, R(30) + 8);
    STFS(R(30) + 4, 31);
    STFS(R(1) + 48, 8);
    FS(6, F(7) - F(6));
    STFS(R(1) + 32, 4);
    FS(3, F(4) - F(3));
    FS(1, F(31) - F(1));
    STFS(R(1) + 12, 5);
    STFS(R(1) + 44, 3);
    FS(3, F(1) * F(3));
    FS(1, F(1) * F(6));
    STFS(R(1) + 52, 6);
    FS(2, F(2) + F(3));
    STFS(R(1) + 28, 7);
    FS(0, F(0) + F(1));
    STFS(R(30) + 0, 2);
    STFS(R(30) + 8, 0);
}

/* ================================================================== EGG::ProjectOrtho */

/* 0x802BF440: calls EGG::ProjectOrtho::setVolume; virtual calls; a 64-byte frame */
static void egg_bf440(GM_CTX) {
    I2_FN(0x802BF440u);
    LFS(1, F_0_F1B4);
    LFS(0, F_1_F1B0);
    LFS(31, F_608);
    LFS(30, F_456);
    NV_R(30, R(3));
    STFS(R(3) + 72, 1);
    STFS(R(3) + 76, 0);
    R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    ctx->lr = 0x802BF494u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x802BF4B0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(4) = gm_u32(R(3) + 0);
        NV_R(31, 0x43300000u);
        R(3) = gm_u32(EGG_BASE_SYSTEM_M_CONFIG_DATA);
        R(0) = gm_u16(R(4) + 6);
        gm_set_u32(R(1) + 12, R(0));
        R(12) = gm_u32(R(3) + 0);
        gm_set_u32(R(1) + 8, R(31));
        { uint32_t ea_ = D_I2F_UNSIGNED_F1C0; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        R(12) = gm_u32(R(12) + 8);
        FS(30, F(0) - F(1));
        ctx->ctr = R(12);
        ctx->lr = 0x802BF4E4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = gm_u32(R(3) + 0);
        gm_set_u32(R(1) + 16, R(31));
        R(0) = gm_u16(R(3) + 4);
        gm_set_u32(R(1) + 20, R(0));
        { uint32_t ea_ = D_I2F_UNSIGNED_F1C0; ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
        FS(31, F(0) - F(1));
    }
    LFS(1, F_0_F1B4);
    ctx->f[2].u = ctx->f[30].u;
    ctx->f[4].u = ctx->f[31].u;
    R(3) = R(30);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x802BF518u, hle_setVolume__Q23EGG12ProjectOrthoFffff);
}

/* 0x802BF650: calls fn_802BF060, C_MTXOrtho, GXSetProjection; a 80-byte frame */
static void egg_bf650(GM_CTX) {
    I2_FN(0x802BF650u);
    NV_R(31, R(3));
    BL(0x802BF668u, hle_fn_802BF060);
    ctx->f[4].u = ctx->f[1].u;
    LFS(2, R(31) + 88);
    LFS(0, R(31) + 92);
    R(3) = R(1) + 8;
    LFS(1, R(31) + 80);
    FS(3, F(2) * F(4));
    FS(4, F(0) * F(4));
    LFS(2, R(31) + 84);
    LFS(5, R(31) + 72);
    LFS(6, R(31) + 76);
    BL(0x802BF694u, C_MTXOrtho_801C1350);
    R(3) = R(1) + 8;
    R(4) = 1;
    BL(0x802BF6A0u, hle_GXSetProjection);
}

/* 0x802BF6C0: calls C_MTXOrtho, GXSetProjection; a 80-byte frame */
static void egg_bf6c0(GM_CTX) {
    I2_FN(0x802BF6C0u);
    R(4) = R(3);
    R(3) = R(1) + 8;
    LFS(1, R(4) + 80);
    LFS(2, R(4) + 84);
    LFS(3, R(4) + 88);
    LFS(4, R(4) + 92);
    LFS(5, R(4) + 72);
    LFS(6, R(4) + 76);
    BL(0x802BF6F0u, C_MTXOrtho_801C1350);
    R(3) = R(1) + 8;
    R(4) = 1;
    BL(0x802BF6FCu, hle_GXSetProjection);
}

/* 0x802BF710: a leaf */
static void egg_bf710(GM_CTX) {

}

/* 0x802BF720: a leaf */
static void egg_bf720(GM_CTX) {
    R(6) = gm_u32(R(4) + 68);
    LFS(0, R(4) + 72);
    LFS(1, R(6) + 16);
    LFS(2, F_0_5_F1D0);
    ctx->f[4].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(0, R(6) + 20);
    FS(3, F(2) * F(1));
    LFS(1, R(5) + 0);
    FS(2, F(2) * F(0));
    LFS(0, R(5) + 4);
    STFS(R(3) + 8, 4);
    FS(1, F(1) - F(3));
    FS(0, F(2) - F(0));
    STFS(R(3) + 0, 1);
    STFS(R(3) + 4, 0);
}

/* 0x802BF760: a leaf */
static void egg_bf760(GM_CTX) {
    LFS(2, R(4) + 92);
    LFS(0, F_0_F1B4);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 1)) {
        ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
    }
    LFS(3, R(4) + 80);
    LFS(0, F_0_F1B4);
    cr_fcmp(ctx, 0, F(3), F(0));
    if (!CR_BIT(ctx, 1)) {
        ctx->f[3].u = ctx->f[3].u ^ 0x8000000000000000ull;
    }
    LFS(0, R(5) + 0);
    R(4) = gm_u32(R(4) + 68);
    FS(5, F(0) / F(2));
    LFS(1, R(5) + 4);
    LFS(0, F_0_5_F1D0);
    LFS(2, R(4) + 16);
    LFS(4, R(4) + 20);
    FS(6, F(0) * F(2));
    FS(2, F(1) / F(3));
    FS(0, F(0) * F(4));
    FS(5, F(5) * F(6));
    FS(2, F(2) * F(0));
    FS(1, F(6) + F(5));
    FS(0, F(0) - F(2));
    STFS(R(3) + 0, 1);
    STFS(R(3) + 4, 0);
}

/* 0x802BF7E0: a leaf */
static void egg_bf7e0(GM_CTX) {

}

/* 0x802BF7F0: calls fn_802BF080, fn_802BE8D0; a 64-byte frame */
static void egg_bf7f0(GM_CTX) {
    I2_FN(0x802BF7F0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(1) + 20;
    BL(0x802BF820u, hle_fn_802BF080);
    R(4) = R(31);
    R(3) = R(1) + 8;
    BL(0x802BF82Cu, hle_fn_802BE8D0);
    LFS(1, R(1) + 28);
    LFS(0, R(1) + 16);
    FS(2, F(1) / F(0));
    STFS(R(30) + 8, 31);
    LFS(1, R(1) + 8);
    LFS(0, R(1) + 20);
    FS(2, F(31) - F(2));
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(30) + 0, 0);
    LFS(1, R(1) + 12);
    LFS(0, R(1) + 24);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(30) + 4, 0);
}

/* 0x802BF890: calls fn_802BF080, fn_802BE8D0; a 64-byte frame */
static void egg_bf890(GM_CTX) {
    I2_FN(0x802BF890u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(1) + 20;
    BL(0x802BF8C0u, hle_fn_802BF080);
    R(4) = R(31);
    R(3) = R(1) + 8;
    BL(0x802BF8CCu, hle_fn_802BE8D0);
    LFS(1, R(1) + 24);
    LFS(0, R(1) + 12);
    FS(2, F(1) / F(0));
    STFS(R(30) + 4, 31);
    LFS(1, R(1) + 8);
    LFS(0, R(1) + 20);
    FS(2, F(31) - F(2));
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(30) + 0, 0);
    LFS(1, R(1) + 16);
    LFS(0, R(1) + 28);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(30) + 8, 0);
}

/* 0x802BF930: calls fn_802BFDA0, fn_802BFE10; a 16-byte frame */
static void egg_bf930(GM_CTX) {
    I2_FN(0x802BF930u);
    R(4) = GM_HA(VT_803500A8);
    LFS(2, F_1_F1B0);
    R(4) = VT_803500A8;
    LFS(0, F_10000);
    NV_R(31, 0);
    LFS(1, F_45);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 68, R(31));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u8(R(3) + 108, R(31));
    STFS(R(3) + 72, 2);
    STFS(R(3) + 76, 0);
    BL(0x802BF978u, hle_fn_802BFDA0);
    LFS(1, F_1_F1B0);
    R(3) = R(30);
    BL(0x802BF984u, hle_fn_802BFE10);
    LFS(0, F_0_F1B4);
    R(3) = R(30);
    STFS(R(30) + 100, 0);
    STFS(R(30) + 104, 0);
    gm_set_u8(R(30) + 108, R(31));
}

/* 0x802BF9B0: a leaf */
static void egg_bf9b0(GM_CTX) {
    R(0) = gm_u8(R(3) + 108);
    R(3) = R(0) & 0x1u;
}

/* 0x802BF9C0: a leaf */
static void egg_bf9c0(GM_CTX) {
    R(0) = gm_u8(R(3) + 108);
    R(3) = rotl32(R(0), 31) & 0x1u;
}

/* 0x802BF9D0: calls fn_802BF9B0, fn_802BF9C0, fn_802BF060, GXSetProjection; a 96-byte frame */
static void egg_bf9d0(GM_CTX) {
    I2_FN(0x802BF9D0u);
    LFS(1, F_2);
    NV_R(30, R(3));
    LFS(0, R(3) + 72);
    LFS(2, R(3) + 92);
    FS(3, F(1) * F(0));
    LFS(1, R(3) + 96);
    LFS(0, F_0_5_F1D0);
    FS(2, F(3) * F(2));
    FS(27, F(2) * F(1));
    FS(29, F(2) * F(0));
    FS(27, F(27) * F(0));
    BL(0x802BFA3Cu, hle_fn_802BF9B0);
    if (CMPS(R(3), 0) != 0) {
        ctx->f[28].u = ctx->f[27].u;
        ctx->f[27].u = ctx->f[27].u ^ 0x8000000000000000ull;
    } else {
        ctx->f[28].u = ctx->f[27].u ^ 0x8000000000000000ull;
    }
    R(3) = R(30);
    BL(0x802BFA5Cu, hle_fn_802BF9C0);
    if (CMPS(R(3), 0) != 0) {
        ctx->f[30].u = ctx->f[29].u ^ 0x8000000000000000ull;
    } else {
        ctx->f[30].u = ctx->f[29].u;
        ctx->f[29].u = ctx->f[29].u ^ 0x8000000000000000ull;
    }
    NV_R(31, R(30) + 4);
    BL(0x802BFA7Cu, hle_fn_802BF060);
    FS(4, F(27) - F(28));
    LFS(0, F_0_F1B4);
    LFS(3, F_1_F1B0);
    LFS(2, F_2);
    FS(4, F(4) * F(1));
    LFS(1, R(30) + 72);
    STFS(R(31) + 4, 0);
    FS(0, F(2) * F(1));
    FS(31, F(3) / F(4));
    FS(0, F(0) * F(31));
    STFS(R(31) + 0, 0);
    BL(0x802BFAACu, hle_fn_802BF060);
    FS(0, F(30) - F(29));
    LFS(8, F_0_F1B4);
    LFS(7, F_1_F1B0);
    FS(9, F(27) + F(28));
    LFS(6, R(30) + 72);
    FS(4, F(30) + F(29));
    LFS(2, R(30) + 76);
    FS(10, F(7) / F(0));
    LFS(5, F_2);
    R(3) = R(31);
    LFS(0, F_M1);
    R(4) = 0;
    STFS(R(31) + 56, 0);
    FS(3, F(2) - F(6));
    STFS(R(31) + 12, 8);
    FS(9, F(9) * F(1));
    FS(2, F(2) * F(6));
    STFS(R(31) + 16, 8);
    FS(1, F(10) * F(4));
    FS(5, F(5) * F(6));
    STFS(R(31) + 28, 8);
    FS(9, F(31) * F(9));
    STFS(R(31) + 24, 1);
    FS(3, F(7) / F(3));
    STFS(R(31) + 32, 8);
    STFS(R(31) + 36, 8);
    STFS(R(31) + 8, 9);
    STFS(R(31) + 48, 8);
    STFS(R(31) + 52, 8);
    ctx->f[1].u = ctx->f[6].u ^ 0x8000000000000000ull;
    STFS(R(31) + 60, 8);
    ctx->f[0].u = ctx->f[2].u ^ 0x8000000000000000ull;
    FS(4, F(5) * F(10));
    FS(1, F(1) * F(3));
    FS(0, F(3) * F(0));
    STFS(R(31) + 20, 4);
    STFS(R(31) + 40, 1);
    STFS(R(31) + 44, 0);
    BL(0x802BFB48u, hle_GXSetProjection);
}

/* 0x802BFB90: calls fn_802BF9B0, fn_802BF9C0, fn_802BF060; a 96-byte frame */
static void egg_bfb90(GM_CTX) {
    I2_FN(0x802BFB90u);
    LFS(1, F_2);
    NV_R(31, R(3));
    LFS(0, R(3) + 72);
    LFS(2, R(3) + 92);
    FS(3, F(1) * F(0));
    LFS(1, R(3) + 96);
    LFS(0, F_0_5_F1D0);
    FS(2, F(3) * F(2));
    FS(27, F(2) * F(1));
    FS(29, F(2) * F(0));
    FS(27, F(27) * F(0));
    BL(0x802BFBF8u, hle_fn_802BF9B0);
    if (CMPS(R(3), 0) != 0) {
        ctx->f[28].u = ctx->f[27].u;
        ctx->f[27].u = ctx->f[27].u ^ 0x8000000000000000ull;
    } else {
        ctx->f[28].u = ctx->f[27].u ^ 0x8000000000000000ull;
    }
    R(3) = R(31);
    BL(0x802BFC18u, hle_fn_802BF9C0);
    if (CMPS(R(3), 0) != 0) {
        ctx->f[30].u = ctx->f[29].u ^ 0x8000000000000000ull;
    } else {
        ctx->f[30].u = ctx->f[29].u;
        ctx->f[29].u = ctx->f[29].u ^ 0x8000000000000000ull;
    }
    BL(0x802BFC34u, hle_fn_802BF060);
    FS(4, F(27) - F(28));
    LFS(0, F_0_F1B4);
    LFS(3, F_1_F1B0);
    LFS(2, F_2);
    FS(4, F(4) * F(1));
    LFS(1, R(31) + 72);
    STFS(R(31) + 8, 0);
    FS(0, F(2) * F(1));
    FS(31, F(3) / F(4));
    FS(0, F(0) * F(31));
    STFS(R(31) + 4, 0);
    BL(0x802BFC64u, hle_fn_802BF060);
    FS(0, F(30) - F(29));
    LFS(8, F_0_F1B4);
    LFS(7, F_1_F1B0);
    FS(9, F(27) + F(28));
    LFS(6, R(31) + 72);
    FS(4, F(30) + F(29));
    LFS(2, R(31) + 76);
    FS(10, F(7) / F(0));
    LFS(5, F_2);
    LFS(0, F_M1);
    STFS(R(31) + 60, 0);
    STFS(R(31) + 16, 8);
    STFS(R(31) + 20, 8);
    FS(3, F(2) - F(6));
    STFS(R(31) + 32, 8);
    FS(9, F(9) * F(1));
    FS(2, F(2) * F(6));
    STFS(R(31) + 36, 8);
    FS(1, F(10) * F(4));
    FS(5, F(5) * F(6));
    STFS(R(31) + 40, 8);
    FS(9, F(31) * F(9));
    STFS(R(31) + 28, 1);
    FS(3, F(7) / F(3));
    STFS(R(31) + 52, 8);
    STFS(R(31) + 56, 8);
    STFS(R(31) + 12, 9);
    STFS(R(31) + 64, 8);
    ctx->f[1].u = ctx->f[6].u ^ 0x8000000000000000ull;
    ctx->f[0].u = ctx->f[2].u ^ 0x8000000000000000ull;
    FS(4, F(5) * F(10));
    FS(1, F(1) * F(3));
    FS(0, F(3) * F(0));
    STFS(R(31) + 24, 4);
    STFS(R(31) + 44, 1);
    STFS(R(31) + 48, 0);
}

/* 0x802BFD30: a leaf */
static void egg_bfd30(GM_CTX) {

}

/* 0x802BFD40: a leaf */
static void egg_bfd40(GM_CTX) {
    R(6) = gm_u32(R(4) + 68);
    LFS(2, R(4) + 72);
    LFS(1, R(6) + 16);
    LFS(0, F_0_5_F1D0);
    ctx->f[8].u = ctx->f[2].u ^ 0x8000000000000000ull;
    LFS(3, R(6) + 20);
    FS(4, F(0) * F(1));
    LFS(1, R(5) + 0);
    FS(5, F(0) * F(3));
    LFS(0, R(5) + 4);
    LFS(3, R(4) + 92);
    FS(6, F(1) - F(4));
    FS(7, F(5) - F(0));
    LFS(0, R(4) + 96);
    FS(1, F(2) * F(3));
    FS(6, F(6) / F(4));
    STFS(R(3) + 8, 8);
    FS(0, F(0) * F(1));
    FS(7, F(7) / F(5));
    FS(1, F(7) * F(1));
    FS(0, F(6) * F(0));
    STFS(R(3) + 4, 1);
    STFS(R(3) + 0, 0);
}

/* 0x802BFDA0: calls tanf, fn_802BE4D0, fn_802BE500; a 32-byte frame */
static void egg_bfda0(GM_CTX) {
    I2_FN(0x802BFDA0u);
    LFS(2, F_0_5_F1D0);
    FS(2, F(2) * F(1));
    LFS(0, F_0_0174533);
    FS(31, F(2) * F(0));
    NV_R(31, R(3));
    STFS(R(3) + 80, 1);
    ctx->f[1].u = ctx->f[31].u;
    BL(0x802BFDD8u, tanf_802BE4A0);
    STFS(R(31) + 84, 1);
    ctx->f[1].u = ctx->f[31].u;
    BL(0x802BFDE4u, hle_fn_802BE4D0);
    STFS(R(31) + 88, 1);
    ctx->f[1].u = ctx->f[31].u;
    BL(0x802BFDF0u, hle_fn_802BE500);
    STFS(R(31) + 92, 1);
}

/* 0x802BFE10: a leaf */
static void egg_bfe10(GM_CTX) {
    STFS(R(3) + 96, 1);
}

/* 0x802BFE90: calls fn_802BF060, nw4r::g3d::Camera::SetPerspective; a 16-byte frame */
static void egg_bfe90(GM_CTX) {
    I2_FN(0x802BFE90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x802BFEB0u, hle_fn_802BF060);
    LFS(0, R(30) + 96);
    R(3) = R(31);
    LFS(3, R(30) + 72);
    FS(2, F(0) * F(1));
    LFS(1, R(30) + 80);
    LFS(4, R(30) + 76);
    BL(0x802BFECCu, hle_SetPerspective__Q34nw4r3g3d6CameraFffff);
}

/* 0x802BFEF0: a leaf */
static void egg_bfef0(GM_CTX) {

}

/* 0x802BFF00: a leaf */
static void egg_bff00(GM_CTX) {
    R(3) = 0;
}

/* 0x802BFF10: a leaf */
static void egg_bff10(GM_CTX) {

}

/* 0x802BFF20: a leaf */
static void egg_bff20(GM_CTX) {
    R(3) = 1;
}

/* 0x802BFF70: calls fn_802C0010; a 32-byte frame */
static void egg_bff70(GM_CTX) {
    I2_FN(0x802BFF70u);
    R(9) = 0x43300000u;
    R(8) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 8, R(9));
    R(5) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = D_I2F_SIGNED_F1F0; ctx->f[4].u = ld64(base, ea_); }
    R(4) = R(6) ^ 0x80000000u;
    gm_set_u32(R(1) + 12, R(8));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 16, R(9));
    FS(3, F(0) - F(4));
    R(0) = R(7) ^ 0x80000000u;
    gm_set_u32(R(1) + 20, R(5));
    { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 12, R(4));
    FS(2, F(0) - F(4));
    gm_set_u32(R(1) + 20, R(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    FS(1, F(1) - F(4));
    STFS(R(3) + 0, 3);
    FS(0, F(0) - F(4));
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
    BL(0x802BFFE0u, hle_fn_802C0010);
}

/* 0x802C0040: calls GXSetViewport, fn_801C9D20; a 16-byte frame */
static void egg_c0040(GM_CTX) {
    I2_FN(0x802C0040u);
    LFS(5, F_0_F1E8);
    LFS(6, F_1_F1F8);
    LFS(1, R(3) + 0);
    LFS(2, R(3) + 4);
    LFS(3, R(3) + 16);
    LFS(4, R(3) + 20);
    BL(0x802C0068u, hle_GXSetViewport);
    R(3) = 0;
    R(4) = 0;
    BL(0x802C0074u, fn_801C9D20);
}

/* 0x802C0090: calls __cvt_fp2unsigned, GXSetScissor; a 32-byte frame */
static void egg_c0090(GM_CTX) {
    I2_FN(0x802C0090u);
    NV_R(31, R(3));
    LFS(1, R(3) + 20);
    BL(0x802C00B4u, __cvt_fp2unsigned_802DCC4C);
    LFS(1, R(31) + 16);
    NV_R(29, R(3));
    BL(0x802C00C0u, __cvt_fp2unsigned_802DCC4C);
    LFS(1, R(31) + 4);
    NV_R(30, R(3));
    BL(0x802C00CCu, __cvt_fp2unsigned_802DCC4C);
    LFS(1, R(31) + 0);
    NV_R(31, R(3));
    BL(0x802C00D8u, __cvt_fp2unsigned_802DCC4C);
    R(4) = R(31);
    R(5) = R(30);
    R(6) = R(29);
    BL(0x802C00E8u, hle_GXSetScissor);
}

/* 0x802C0110: calls fn_802C0040, fn_802C0090; a 16-byte frame */
static void egg_c0110(GM_CTX) {
    I2_FN(0x802C0110u);
    NV_R(31, R(3));
    BL(0x802C0128u, hle_fn_802C0040);
    R(3) = R(31);
    BL(0x802C0130u, hle_fn_802C0090);
}

/* ================================================================== EGG::DrawGX */

/* 0x802C17D0: a leaf */
static void egg_c17d0(GM_CTX) {
    R(3) = gm_u32(D_80429B40);
}

/* 0x802C1D10: calls ChangeColorUpdate__Fb, ChangeAlphaUpdate__Fb, fn_802C1F80, GXSetCullMode,
 * fn_802C2060, GXLoadTexObj, fn_802C20E0, GXSetNumTevStages, GXSetTevDirect, GXSetTevColor,
 * GXSetTevSwapMode, GXSetTevSwapModeTable, GXSetTevOrder, GXSetTevColorIn, GXSetTevColorOp,
 * GXSetTevAlphaIn, GXSetTevAlphaOp, GXSetAlphaCompare, fn_802C3020, fn_801C8700, fn_802C3000,
 * GXSetZCompLoc, fn_802C2360, GXLoadPosMtxImm, GXCallDisplayList; a 48-byte frame */
static void egg_c1d10(GM_CTX) {
    I2_FN(0x802C1D10u);
    NV_R(26, R(3));
    R(3) = R(4);
    NV_R(30, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(29, R(8));
    BL(0x802C1D40u, hle_ChangeColorUpdate__Fb);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x802C1D4Cu, hle_ChangeAlphaUpdate__Fb);
    NV_R(30, R(3));
    R(3) = 1;
    BL(0x802C1D58u, hle_fn_802C1F80);
    R(3) = 0;
    BL(0x802C1D60u, GXSetCullMode_801C5860);
    if (CMPS(R(27), 0) == 0) {
        R(3) = 0;
        BL(0x802C1D8Cu, hle_fn_802C2060);
    } else {
        R(3) = 1;
        BL(0x802C1D70u, hle_fn_802C2060);
        R(3) = GM_HA(D_80424678);
        R(4) = gm_u32(D_8042AEB4);
        R(3) = D_80424678;
        BL(0x802C1D80u, GXLoadTexObj_801C74C0);
    }
    BL(0x802C1D90u, hle_fn_802C20E0);
    R(3) = 1;
    BL(0x802C1D98u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x802C1DA0u, GXSetTevDirect_801C8130);
    R(0) = gm_u32(R(28) + 0);
    R(4) = R(1) + 8;
    gm_set_u32(R(1) + 8, R(0));
    R(3) = 1;
    BL(0x802C1DB4u, GXSetTevColor_801C8430);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x802C1DC4u, GXSetTevSwapMode_801C8600);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x802C1DDCu, GXSetTevSwapModeTable_801C8640);
    if (CMPS(R(27), 0) == 0) {
        R(3) = 0;
        R(4) = 255;
        R(5) = 255;
        R(6) = 255;
        BL(0x802C1E10u, GXSetTevOrder_801C8790);
    } else {
        R(5) = gm_u32(D_8042AEB4);
        R(3) = 0;
        R(4) = 0;
        R(6) = 255;
        BL(0x802C1DF8u, GXSetTevOrder_801C8790);
    }
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 2;
    BL(0x802C1E28u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x802C1E44u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 1;
    BL(0x802C1E5Cu, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x802C1E78u, GXSetTevAlphaOp_801C83D0);
    R(3) = 7;
    R(4) = 0;
    R(5) = 1;
    R(6) = 7;
    R(7) = 0;
    BL(0x802C1E90u, GXSetAlphaCompare_801C86C0);
    R(3) = 14;
    BL(0x802C1E98u, hle_fn_802C3020);
    if (CMPS(R(27), 0) == 0) {
        R(3) = 0;
        BL(0x802C1F18u, hle_fn_802C3000);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(3) = 12;
        if (!CR_BIT(ctx, 2)) {
            R(3) = 13;
        }
        BL(0x802C1F2Cu, hle_fn_802C2360);
        R(3) = R(26);
        R(4) = 0;
        BL(0x802C1F38u, GXLoadPosMtxImm_801C9940);
        R(4) = GM_HA(D_804245B8);
        R(4) = D_804245B8;
        R(3) = gm_u32(R(4) + 136);
        R(4) = gm_u32(R(4) + 140);
        BL(0x802C1F4Cu, GXCallDisplayList_801C95E0);
    } else {
        R(3) = 2;
        R(4) = 22;
        R(5) = 0;
        BL(0x802C1EB0u, fn_801C8700);
        R(3) = 3;
        BL(0x802C1EB8u, hle_fn_802C3000);
        R(3) = 0;
        BL(0x802C1EC0u, GXSetZCompLoc_801C8EB0);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(3) = 10;
        if (!CR_BIT(ctx, 2)) {
            R(3) = 11;
        }
        BL(0x802C1ED4u, hle_fn_802C2360);
        R(3) = R(26);
        R(4) = 0;
        BL(0x802C1EE0u, GXLoadPosMtxImm_801C9940);
        R(4) = GM_HA(D_804245B8);
        R(4) = D_804245B8;
        R(3) = gm_u32(R(4) + 128);
        R(4) = gm_u32(R(4) + 132);
        BL(0x802C1EF4u, GXCallDisplayList_801C95E0);
        R(3) = 0;
        R(4) = 22;
        R(5) = 0;
        BL(0x802C1F04u, fn_801C8700);
        R(3) = 1;
        BL(0x802C1F0Cu, GXSetZCompLoc_801C8EB0);
    }
    R(3) = R(30) & 0xFFu;
    BL(0x802C1F54u, hle_ChangeAlphaUpdate__Fb);
    R(3) = R(31) & 0xFFu;
    BL(0x802C1F5Cu, hle_ChangeColorUpdate__Fb);
    R(11) = R(1) + 48;
}

/* 0x802C2300: calls m3d::InitTexObjWithResTex, GXLoadTexObj; a 64-byte frame */
static void egg_c2300(GM_CTX) {
    I2_FN(0x802C2300u);
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 1;
    NV_R(31, R(4));
    R(4) = R(1) + 8;
    R(0) = gm_u32(R(3) + 0);
    R(3) = R(1) + 16;
    gm_set_u32(R(1) + 8, R(0));
    BL(0x802C2338u, hle_InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi);
    R(4) = R(31);
    R(3) = R(1) + 16;
    BL(0x802C2344u, GXLoadTexObj_801C74C0);
}

/* 0x802C3120: calls GXSetZMode, GXSetCullMode, GXSetBlendMode; a 16-byte frame */
static void egg_c3120(GM_CTX) {
    I2_FN(0x802C3120u);
    R(4) = 6;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = 1;
    BL(0x802C3144u, GXSetZMode_801C8E70);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = 2;
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
    }
    BL(0x802C3158u, GXSetCullMode_801C5860);
    R(4) = D_8042AF4C;
    R(3) = 3;
    R(0) = gm_u8(R(4) + 3);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    }
    R(4) = 1;
    R(5) = 1;
    R(6) = 5;
    BL(0x802C3180u, GXSetBlendMode_801C8DC0);
}

/* 0x802C31A0: calls GXSetCullMode, GXSetBlendMode; a 16-byte frame */
static void egg_c31a0(GM_CTX) {
    I2_FN(0x802C31A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(3) = 1;
    if (CR_BIT(ctx, 2)) {
        R(3) = 2;
    }
    BL(0x802C31C0u, GXSetCullMode_801C5860);
    R(4) = D_8042AF4C;
    R(3) = 1;
    R(0) = gm_u8(R(4) + 3);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 3;
    }
    R(4) = 1;
    R(5) = 1;
    R(6) = 5;
    BL(0x802C31E8u, GXSetBlendMode_801C8DC0);
}

/* 0x802C3270: calls __dl__FPv; a 16-byte frame */
static void egg_c3270(GM_CTX) {
    I2_FN(0x802C3270u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802C3298u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802C34B0: calls fn_802C7E30, __dl__FPv; a 16-byte frame */
static void egg_c34b0(GM_CTX) {
    I2_FN(0x802C34B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(3) = R(3) + 8;
        BL(0x802C34E0u, hle_fn_802C7E30);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802C34F0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802C3510: calls fn_802C34B0 */
static void egg_c3510(GM_CTX) {
    R(3) = R(3) - 8;
    hle_fn_802C34B0(ctx, base);
}

/* 0x802C3520: calls fn_802C34B0 */
static void egg_c3520(GM_CTX) {
    R(3) = R(3) - 20;
    hle_fn_802C34B0(ctx, base);
}

/* 0x802C3530: calls __dl__FPv; a 16-byte frame */
static void egg_c3530(GM_CTX) {
    I2_FN(0x802C3530u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802C3558u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802C3570: calls __dl__FPv; a 16-byte frame */
static void egg_c3570(GM_CTX) {
    I2_FN(0x802C3570u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802C3598u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802C35B0: calls __dl__FPv; a 16-byte frame */
static void egg_c35b0(GM_CTX) {
    I2_FN(0x802C35B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802C35D8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802C35F0: calls __dl__FPv; a 16-byte frame */
static void egg_c35f0(GM_CTX) {
    I2_FN(0x802C35F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802C3618u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802C3790: calls fn_802C7E30, __dl__FPv; virtual calls; a 16-byte frame */
static void egg_c3790(GM_CTX) {
    I2_FN(0x802C3790u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(7) = gm_u32(R(3) + 132);
        R(6) = GM_HA(VT_80350230);
        R(6) = VT_80350230;
        gm_set_u32(R(3) + 4, R(6));
        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
        R(5) = R(6) + 12;
        R(4) = R(6) + 28;
        R(0) = R(6) + 80;
        gm_set_u32(R(3) + 16, R(5));
        gm_set_u32(R(3) + 20, R(4));
        gm_set_u32(R(3) + 24, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(7) + 40);
            R(3) = R(7);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            ctx->lr = 0x802C37FCu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = gm_u32(R(30) + 128);
        R(0) = 0;
        gm_set_u32(R(30) + 132, R(0));
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 40);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            ctx->lr = 0x802C3824u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = gm_u32(R(30) + 140);
        R(0) = 0;
        gm_set_u32(R(30) + 128, R(0));
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 40);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            ctx->lr = 0x802C384Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        R(0) = 0;
        gm_set_u32(R(30) + 140, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 8;
            R(4) = 0;
            BL(0x802C3868u, hle_fn_802C7E30);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802C3878u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802C38A0: calls __dl__FPv; a 16-byte frame */
static void egg_c38a0(GM_CTX) {
    I2_FN(0x802C38A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802C38C8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802C4700: calls fn_802D17C0, fn_802D1E20, fn_802D2E90, ChangeColorUpdate__Fb,
 * ChangeAlphaUpdate__Fb, fn_802D2FE0, fn_802CEE70, fn_802D2550, fn_802D0830, fn_802D3700,
 * fn_802C02C0, fn_802D3370, fn_802C4FB0, fn_802D0E50, EGG::Screen::SetProjectionGX, fn_802C1F80,
 * fn_802C2060, fn_802C20E0, GXSetNumTevStages, fn_802C20F0, GXSetTevAlphaIn, fn_802C2250,
 * fn_802C2360, mTexture_c::load, GXSetZMode, fn_802C4D80, fn_802C6D30, PSMTXScale, PSMTXTransApply,
 * GXSetZCompLoc, fn_802C2F70; virtual calls; a 464-byte frame */
static void egg_c4700(GM_CTX) {
    I2_FN(0x802C4700u);
    int brk_802c4d18 = 0;
    NV_R(29, gm_u32(D_8042AED0));
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 296, R(0));
    NV_R(26, R(3));
    NV_R(22, R(4));
    R(3) = R(29);
    gm_set_u32(R(1) + 304, R(0));
    BL(0x802C475Cu, hle_fn_802D17C0);
    cr_cmp_s(ctx, 0, (int32_t)R(22), 0);
    NV_R(27, R(3));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(26);
        R(3) = 3;
        R(4) = 0;
        BL(0x802C4784u, hle_fn_802D1E20);
        NV_R(30, R(3));
        R(3) = 0;
        R(4) = 0;
        BL(0x802C4794u, hle_fn_802D2E90);
        R(3) = 1;
        BL(0x802C479Cu, hle_ChangeColorUpdate__Fb);
        NV_R(25, R(3));
        R(3) = 0;
        BL(0x802C47A8u, hle_ChangeAlphaUpdate__Fb);
        NV_R(24, R(3));
        R(3) = 0;
        BL(0x802C47B4u, hle_fn_802D2FE0);
        NV_R(23, R(3));
        R(3) = R(29);
        BL(0x802C47C0u, hle_fn_802CEE70);
        BL(0x802C47C4u, hle_fn_802D2550);
        R(0) = gm_u16(R(26) + 28);
        NV_R(31, R(3));
        R(6) = 2;
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(6) = 4;
        }
        LFS(1, R(29) + 8);
        R(0) = R(6) ^ 0x80000000u;
        LFS(0, R(29) + 12);
        R(3) = R(1) + 96;
        ctx->f[3].u = fctiw_bits(F(1), 1);
        { uint32_t ea_ = D_I2F_SIGNED_F380; ctx->f[5].u = ld64(base, ea_); }
        ctx->f[1].u = fctiw_bits(F(0), 1);
        LFS(2, R(27) + 8);
        { uint32_t ea_ = (R(1) + 312); st64(base, ea_, ctx->f[3].u); }
        LFS(0, R(27) + 12);
        { uint32_t ea_ = (R(1) + 320); st64(base, ea_, ctx->f[1].u); }
        R(4) = gm_u32(R(1) + 316);
        R(7) = gm_u32(R(1) + 324);
        R(5) = R(4) & 0xFFFFu;
        LFS(30, F_0_5_F358);
        R(5) = divw((int32_t)R(5), (int32_t)R(6));
        R(4) = R(7) & 0xFFFFu;
        R(4) = divw((int32_t)R(4), (int32_t)R(6));
        R(5) = R(5) ^ 0x80000000u;
        gm_set_u32(R(1) + 300, R(5));
        { uint32_t ea_ = (R(1) + 296); ctx->f[1].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 300, R(0));
        FS(31, F(1) - F(5));
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(R(1) + 308, R(4));
        { uint32_t ea_ = (R(1) + 296); ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = (R(1) + 304); ctx->f[4].u = ld64(base, ea_); }
        FS(3, F(1) - F(5));
        gm_set_u32(R(1) + 308, R(0));
        FS(29, F(4) - F(5));
        { uint32_t ea_ = (R(1) + 304); ctx->f[1].u = ld64(base, ea_); }
        FS(2, F(2) / F(3));
        FS(1, F(1) - F(5));
        ctx->f[2].u = fctiw_bits(F(2), 1);
        FS(0, F(0) / F(1));
        { uint32_t ea_ = (R(1) + 328); st64(base, ea_, ctx->f[2].u); }
        NV_R(28, gm_u32(R(1) + 332));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 336); st64(base, ea_, ctx->f[0].u); }
        NV_R(27, gm_u32(R(1) + 340));
        BL(0x802C4880u, hle_fn_802D0830);
        R(0) = 0;
        gm_set_u32(R(1) + 104, R(0));
        gm_set_u32(R(1) + 100, R(30));
        gm_set_u32(R(1) + 152, R(0));
        gm_set_u32(R(1) + 96, R(0));
        STFS(R(1) + 132, 30);
        R(6) = gm_u16(R(29) + 52);
        R(0) = R(6) & 0x20u;
        R(0) = cntlzw(R(0));
        R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
        CR0(ctx, R(5));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
        } else {
            R(0) = R(6) & 0x8u;
            CR0(ctx, R(0));
            R(0) = 2;
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(EGG_SCREEN_S_TVMODE);
            }
        }
        R(0) = (int32_t)R(0) * 12;
        R(3) = GM_HA(EGG_SCREEN_S_TVMODE_INFO);
        R(4) = R(28) & 0xFFFFu;
        gm_set_u32(R(1) + 300, R(4));
        R(3) = EGG_SCREEN_S_TVMODE_INFO;
        { uint32_t ea_ = D_I2F_UNSIGNED_F368; ctx->f[3].u = ld64(base, ea_); }
        R(3) = R(3) + R(0);
        { uint32_t ea_ = (R(1) + 296); ctx->f[0].u = ld64(base, ea_); }
        R(0) = gm_u16(R(3) + 2);
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        gm_set_u32(R(1) + 308, R(0));
        FS(2, F(0) - F(3));
        R(0) = gm_u16(D_8042AF3A);
        { uint32_t ea_ = (R(1) + 304); ctx->f[0].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 300, R(0));
        FS(1, F(0) - F(3));
        { uint32_t ea_ = (R(1) + 296); ctx->f[0].u = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        FS(0, F(0) - F(3));
        FS(2, F(1) / F(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
        } else {
            R(0) = R(6) & 0x8u;
            CR0(ctx, R(0));
            R(0) = 2;
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(EGG_SCREEN_S_TVMODE);
            }
        }
        R(0) = (int32_t)R(0) * 12;
        R(3) = GM_HA(EGG_SCREEN_S_TVMODE_INFO);
        R(4) = R(27) & 0xFFFFu;
        gm_set_u32(R(1) + 308, R(4));
        R(3) = EGG_SCREEN_S_TVMODE_INFO;
        R(12) = gm_u32(R(1) + 136);
        R(0) = gm_u16(R(3) + R(0));
        R(3) = R(1) + 96;
        gm_set_u32(R(1) + 300, R(0));
        { uint32_t ea_ = (R(1) + 304); ctx->f[1].u = ld64(base, ea_); }
        { uint32_t ea_ = D_I2F_UNSIGNED_F368; ctx->f[4].u = ld64(base, ea_); }
        R(0) = gm_u16(D_8042AF38);
        { uint32_t ea_ = (R(1) + 296); ctx->f[0].u = ld64(base, ea_); }
        FS(3, F(1) - F(4));
        gm_set_u32(R(1) + 308, R(0));
        FS(1, F(0) - F(4));
        R(12) = gm_u32(R(12) + 12);
        { uint32_t ea_ = (R(1) + 304); ctx->f[0].u = ld64(base, ea_); }
        FS(1, F(3) * F(1));
        FS(0, F(0) - F(4));
        FS(1, F(1) / F(0));
        ctx->ctr = R(12);
        ctx->lr = 0x802C498Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(27) & 0xFFFFu;
        R(4) = R(28) & 0xFFFFu;
        R(5) = 6;
        BL(0x802C499Cu, hle_fn_802D3700);
        R(4) = gm_u8(R(3) + 24);
        NV_R(29, R(3));
        R(0) = gm_u32(D_8042F200);
        R(6) = 0;
        R(4) = R(4) | 0x8u;
        gm_set_u8(R(3) + 24, R(4));
        R(4) = gm_u16(D_8042F204);
        R(7) = -1;
        gm_set_u32(R(3) + 36, R(0));
        R(0) = gm_u8(D_8042F206);
        gm_set_u16(R(3) + 40, R(4));
        gm_set_u8(R(3) + 42, R(0));
        LFS(1, R(31) + 0);
        LFS(0, R(31) + 4);
        ctx->f[1].u = fctiw_bits(F(1), 1);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 336); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(1) + 328); st64(base, ea_, ctx->f[0].u); }
        R(4) = gm_u32(R(1) + 340);
        R(5) = gm_u32(R(1) + 332);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x802C49F8u, hle_fn_802C02C0);
        R(3) = gm_u32(R(26) + 128);
        R(0) = 0;
        ctx->f[0].u = ctx->f[30].u ^ 0x8000000000000000ull;
        gm_set_u32(R(3) + 4, R(29));
        ctx->f[1].u = ctx->f[31].u;
        ctx->f[2].u = ctx->f[29].u;
        R(3) = gm_u32(R(26) + 128);
        gm_set_u32(R(3) + 8, R(0));
        R(3) = gm_u32(R(26) + 128);
        STFS(R(3) + 36, 0);
        R(3) = gm_u32(R(26) + 128);
        R(12) = gm_u32(R(3) + 40);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x802C4A34u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            BL(0x802C4A44u, hle_fn_802D3370);
        }
        LFS(1, R(31) + 0);
        R(3) = R(26);
        LFS(0, R(31) + 4);
        R(6) = R(28) & 0xFFFFu;
        ctx->f[1].u = fctiw_bits(F(1), 1);
        R(7) = R(27) & 0xFFFFu;
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 336); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(1) + 328); st64(base, ea_, ctx->f[0].u); }
        R(4) = gm_u32(R(1) + 340);
        R(5) = gm_u32(R(1) + 332);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x802C4A7Cu, hle_fn_802C4FB0);
        R(3) = gm_u32(D_8042AF3C);
        R(4) = gm_u32(D_8042AF40);
        BL(0x802C4A88u, hle_fn_802D2E90);
        R(3) = R(23) & 0xFFu;
        BL(0x802C4A90u, hle_fn_802D2FE0);
        R(3) = R(24) & 0xFFu;
        BL(0x802C4A98u, hle_ChangeAlphaUpdate__Fb);
        R(3) = R(25) & 0xFFu;
        BL(0x802C4AA0u, hle_ChangeColorUpdate__Fb);
    } else {
        if (CMPS(R(22), 2) == 0) {
            R(3) = 1;
            BL(0x802C4AACu, hle_ChangeColorUpdate__Fb);
            NV_R(23, R(3));
            R(3) = 0;
            BL(0x802C4AB8u, hle_ChangeAlphaUpdate__Fb);
            NV_R(24, R(3));
            R(3) = 1;
            BL(0x802C4AC4u, hle_fn_802D2FE0);
            NV_R(25, R(3));
            R(4) = R(29);
            R(3) = R(1) + 160;
            BL(0x802C4AD4u, hle_fn_802D0E50);
            R(0) = gm_u16(R(1) + 212);
            R(3) = R(1) + 160;
            LFS(0, F_1_F340);
            LFS(1, F_0_F328);
            R(0) = R(0) | 0x40u;
            STFS(R(1) + 16, 1);
            STFS(R(1) + 20, 1);
            STFS(R(1) + 192, 1);
            STFS(R(1) + 196, 1);
            STFS(R(1) + 32, 0);
            STFS(R(1) + 36, 0);
            STFS(R(1) + 40, 0);
            STFS(R(1) + 200, 0);
            STFS(R(1) + 204, 0);
            STFS(R(1) + 208, 0);
            gm_set_u16(R(1) + 212, R(0));
            BL(0x802C4B18u, hle_SetProjectionGX__Q23EGG6ScreenCFv);
            R(3) = 1;
            BL(0x802C4B20u, hle_fn_802C1F80);
            R(3) = 1;
            BL(0x802C4B28u, hle_fn_802C2060);
            BL(0x802C4B2Cu, hle_fn_802C20E0);
            R(3) = 1;
            BL(0x802C4B34u, GXSetNumTevStages_801C88F0);
            R(3) = 0;
            R(4) = 1;
            BL(0x802C4B40u, hle_fn_802C20F0);
            R(3) = 0;
            R(4) = 7;
            R(5) = 7;
            R(6) = 7;
            R(7) = 5;
            BL(0x802C4B58u, GXSetTevAlphaIn_801C8330);
            R(3) = 2;
            R(4) = 0;
            BL(0x802C4B64u, hle_fn_802C2250);
            R(3) = 7;
            BL(0x802C4B6Cu, hle_fn_802C2360);
            R(3) = gm_u32(R(26) + 136);
            R(4) = 0;
            BL(0x802C4B78u, hle_load__10mTexture_cFUi);
            R(0) = 1;
            NV_R(27, gm_u32(D_8042F388));
            { uint32_t ea_ = D_I2F_UNSIGNED_F368; ctx->f[29].u = ld64(base, ea_); }
            NV_R(30, R(1) + 24);
            { uint32_t ea_ = D_I2F_SIGNED_F380; ctx->f[31].u = ld64(base, ea_); }
            NV_R(28, R(0) ^ 0x80000000u);
            LFS(30, F_0_F328);
            NV_R(31, 0);
            LFS(28, F_0_5_F358);
            for (;;) {
                do {
                    LFS(2, R(26) + 40);
                    R(3) = R(26) + R(31);
                    gm_set_u32(R(1) + 300, R(28));
                    ctx->f[1].u = ctx->f[2].u ^ 0x8000000000000000ull;
                    { uint32_t ea_ = (R(1) + 296); ctx->f[0].u = ld64(base, ea_); }
                    STFS(R(1) + 24, 1);
                    FS(5, F(0) - F(31));
                    STFS(R(1) + 28, 2);
                    R(0) = gm_u8(R(3) + 30);
                    gm_set_u32(R(1) + 308, R(0));
                    LFS(2, R(30) + 0);
                    { uint32_t ea_ = (R(1) + 304); ctx->f[1].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 300, R(28));
                    FS(0, F(30) * F(2));
                    FS(4, F(1) - F(29));
                    LFS(1, R(26) + 36);
                    { uint32_t ea_ = (R(1) + 296); ctx->f[3].u = ld64(base, ea_); }
                    FS(2, F(2) * F(28));
                    FS(0, F(0) * F(28));
                    FS(4, F(5) * F(4));
                    FS(1, F(1) + F(2));
                    FS(3, F(3) - F(31));
                    FS(27, F(1) + F(0));
                    FS(2, F(4) / F(3));
                    ctx->f[2].u = fctiw_bits(F(2), 1);
                    { uint32_t ea_ = (R(1) + 336); st64(base, ea_, ctx->f[2].u); }
                    NV_R(22, gm_u32(R(1) + 340));
                    R(0) = R(22) & 0xFFu;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        do {
                            if (CMPS(R(31), 0) == 0) {
                                LFS(0, R(29) + 24);
                                cr_fcmp(ctx, 0, F(27), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    break;
                                }
                            }
                            if (CMPS(R(31), 1) != 0) {
                                brk_802c4d18 = 1;
                                break;
                            } else {
                                LFS(0, R(29) + 28);
                                cr_fcmp(ctx, 0, F(27), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                if (!CR_BIT(ctx, 2)) {
                                    brk_802c4d18 = 1;
                                    break;
                                }
                            }
                        } while (0);
                        if (brk_802c4d18) break;
                        if (CMPS(R(31), 0) != 0) {
                            R(3) = R(26);
                            BL(0x802C4C64u, hle_fn_802C4D80);
                            R(3) = 1;
                            R(4) = 3;
                            R(5) = 0;
                            BL(0x802C4C74u, GXSetZMode_801C8E70);
                        } else {
                            R(3) = 1;
                            R(4) = 6;
                            R(5) = 0;
                            BL(0x802C4C58u, GXSetZMode_801C8E70);
                        }
                        ctx->f[2].u = ctx->f[27].u;
                        LFS(1, F_1_F340);
                        R(3) = R(29);
                        BL(0x802C4C84u, hle_fn_802C6D30);
                        LFS(2, R(29) + 12);
                        R(3) = R(1) + 48;
                        LFS(0, R(29) + 8);
                        ctx->f[2].u = fctiw_bits(F(2), 1);
                        LFS(3, F_1_F340);
                        ctx->f[0].u = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = (R(1) + 336); st64(base, ea_, ctx->f[2].u); }
                        { uint32_t ea_ = (R(1) + 328); st64(base, ea_, ctx->f[0].u); }
                        R(0) = gm_u32(R(1) + 340);
                        R(4) = gm_u32(R(1) + 332);
                        R(0) = R(0) & 0xFFFFu;
                        gm_set_u32(R(1) + 300, R(0));
                        R(0) = R(4) & 0xFFFFu;
                        gm_set_u32(R(1) + 308, R(0));
                        { uint32_t ea_ = (R(1) + 296); ctx->f[0].u = ld64(base, ea_); }
                        { uint32_t ea_ = (R(1) + 304); ctx->f[2].u = ld64(base, ea_); }
                        FS(0, F(0) - F(29));
                        FS(4, F(2) - F(29));
                        FS(2, F(1) * F(0));
                        FS(1, F(1) * F(4));
                        BL(0x802C4CD8u, PSMTXScale_801C0C60);
                        LFS(1, F_0_F328);
                        R(3) = R(1) + 48;
                        ctx->f[3].u = ctx->f[27].u ^ 0x8000000000000000ull;
                        R(4) = R(3);
                        ctx->f[2].u = ctx->f[1].u;
                        BL(0x802C4CF0u, PSMTXTransApply_801C0C10);
                        R(3) = 1;
                        BL(0x802C4CF8u, GXSetZCompLoc_801C8EB0);
                        gm_set_u32(R(1) + 12, R(27));
                        R(4) = R(1) + 48;
                        R(5) = R(1) + 8;
                        R(3) = 13;
                        gm_set_u8(R(1) + 15, R(22));
                        R(0) = gm_u32(R(1) + 12);
                        gm_set_u32(R(1) + 8, R(0));
                        BL(0x802C4D18u, hle_fn_802C2F70);
                    }
                } while (0);
                brk_802c4d18 = 0;
                NV_R(31, R(31) + 1);
                NV_R(30, R(30) + 4);
                if (CMPS(R(31), 2) < 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            R(3) = R(25) & 0xFFu;
            BL(0x802C4D30u, hle_fn_802D2FE0);
            R(3) = R(24) & 0xFFu;
            BL(0x802C4D38u, hle_ChangeAlphaUpdate__Fb);
            R(3) = R(23) & 0xFFu;
            BL(0x802C4D40u, hle_ChangeColorUpdate__Fb);
        }
    }
    R(11) = R(1) + 384;
    BL(0x802C4D70u, __restore_gpr_entry_802DCDAC);
}

/* 0x802C51D0: a leaf */
static void egg_c51d0(GM_CTX) {
    R(0) = gm_u16(R(3) + 28);
    R(5) = 0;
    gm_set_u16(R(4) + 16, R(5));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(5) | 0x2u;
        gm_set_u16(R(4) + 16, R(0));
    }
    R(0) = gm_u16(R(3) + 28);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(4) + 16);
        R(0) = R(0) | 0x1u;
        gm_set_u16(R(4) + 16, R(0));
    }
    R(0) = gm_u16(R(3) + 28);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(4) + 16);
        R(0) = R(0) | 0x4u;
        gm_set_u16(R(4) + 16, R(0));
    }
    R(0) = gm_u32(R(3) + 32);
    R(5) = D_8042F318;
    R(8) = gm_u8(R(3) + 30);
    R(6) = gm_u8(R(5) + R(0));
    R(7) = gm_u8(R(3) + 31);
    R(5) = gm_u32(R(3) + 52);
    R(0) = gm_u32(R(3) + 56);
    LFS(9, R(3) + 36);
    LFS(8, R(3) + 40);
    LFS(7, R(3) + 44);
    LFS(6, R(3) + 48);
    LFS(5, R(3) + 100);
    LFS(4, R(3) + 104);
    LFS(3, R(3) + 108);
    LFS(2, R(3) + 112);
    LFS(1, R(3) + 116);
    LFS(0, R(3) + 120);
    gm_set_u8(R(4) + 18, R(8));
    gm_set_u8(R(4) + 19, R(7));
    gm_set_u8(R(4) + 20, R(6));
    gm_set_u8(R(4) + 21, R(5));
    gm_set_u8(R(4) + 22, R(0));
    STFS(R(4) + 24, 9);
    STFS(R(4) + 28, 8);
    STFS(R(4) + 32, 7);
    STFS(R(4) + 36, 6);
    STFS(R(4) + 48, 5);
    STFS(R(4) + 52, 4);
    STFS(R(4) + 40, 3);
    STFS(R(4) + 44, 2);
    STFS(R(4) + 56, 1);
    STFS(R(4) + 60, 0);
}

/* 0x802C52A0: virtual calls; a 128-byte frame */
static void egg_c52a0(GM_CTX) {
    I2_FN(0x802C52A0u);
    LFS(0, F_0_F328);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(12) = gm_u8(R(4) + 8);
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(4) + 0));
    NV_R(29, 0x43300000u);
    R(11) = gm_u16(R(4) + 9);
    R(10) = gm_u8(R(4) + 11);
    R(9) = gm_u32(R(4) + 12);
    R(8) = gm_u16(R(4) + 16);
    R(7) = gm_u8(R(4) + 20);
    R(6) = gm_u8(R(4) + 21);
    R(0) = gm_u8(R(4) + 22);
    gm_set_u32(R(1) + 88, R(29));
    NV_R(28, gm_u8(R(5) + 18));
    gm_set_u32(R(1) + 96, R(29));
    NV_R(29, gm_u8(R(4) + 18));
    gm_set_u32(R(1) + 8, R(30));
    gm_set_u32(R(1) + 12, R(31));
    gm_set_u8(R(1) + 16, R(12));
    gm_set_u16(R(1) + 17, R(11));
    gm_set_u8(R(1) + 19, R(10));
    gm_set_u32(R(1) + 20, R(9));
    gm_set_u16(R(1) + 24, R(8));
    gm_set_u8(R(1) + 28, R(7));
    gm_set_u8(R(1) + 29, R(6));
    gm_set_u8(R(1) + 30, R(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            gm_set_u32(R(1) + 92, R(29));
            FS(2, F(0) - F(1));
            { uint32_t ea_ = D_I2F_UNSIGNED_F368; ctx->f[4].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 100, R(28));
            { uint32_t ea_ = (R(1) + 88); ctx->f[3].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 96); ctx->f[0].u = ld64(base, ea_); }
            FS(3, F(3) - F(4));
            FS(0, F(0) - F(4));
            FS(2, F(3) * F(2));
            FS(0, F(0) * F(1));
            FS(0, F(2) + F(0));
            ctx->f[0].u = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (R(1) + 104); st64(base, ea_, ctx->f[0].u); }
            NV_R(29, gm_u32(R(1) + 108));
        } else {
            NV_R(29, R(28));
        }
    }
    LFS(0, F_0_F328);
    gm_set_u8(R(1) + 26, R(29));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(6) = gm_u8(R(5) + 19);
    R(0) = gm_u8(R(4) + 19);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            gm_set_u32(R(1) + 92, R(0));
            FS(2, F(0) - F(1));
            { uint32_t ea_ = D_I2F_UNSIGNED_F368; ctx->f[4].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 100, R(6));
            { uint32_t ea_ = (R(1) + 88); ctx->f[3].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 96); ctx->f[0].u = ld64(base, ea_); }
            FS(3, F(3) - F(4));
            FS(0, F(0) - F(4));
            FS(2, F(3) * F(2));
            FS(0, F(0) * F(1));
            FS(0, F(2) + F(0));
            ctx->f[0].u = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (R(1) + 104); st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(R(1) + 108);
        } else {
            R(0) = R(6);
        }
    }
    LFS(0, F_0_F328);
    gm_set_u8(R(1) + 27, R(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 24);
    LFS(3, R(4) + 24);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F328);
    STFS(R(1) + 32, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 28);
    LFS(3, R(4) + 28);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F328);
    STFS(R(1) + 36, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 32);
    LFS(3, R(4) + 32);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F328);
    STFS(R(1) + 40, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 36);
    LFS(3, R(4) + 36);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F328);
    STFS(R(1) + 44, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 48);
    LFS(3, R(4) + 48);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F328);
    STFS(R(1) + 56, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 52);
    LFS(3, R(4) + 52);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F328);
    STFS(R(1) + 60, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 40);
    LFS(3, R(4) + 40);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F328);
    STFS(R(1) + 48, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 44);
    LFS(3, R(4) + 44);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F328);
    STFS(R(1) + 52, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 56);
    LFS(3, R(4) + 56);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F328);
    STFS(R(1) + 64, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 60);
    LFS(3, R(4) + 60);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F340);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(1, F(3) * F(2));
            FS(3, F(1) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    STFS(R(1) + 68, 3);
    R(4) = R(1) + 8;
    R(12) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x802C567Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802C56A0: calls fn_802C3790 */
static void egg_c56a0(GM_CTX) {
    R(3) = R(3) - 8;
    hle_fn_802C3790(ctx, base);
}

/* 0x802C56B0: calls fn_802C3790 */
static void egg_c56b0(GM_CTX) {
    R(3) = R(3) - 20;
    hle_fn_802C3790(ctx, base);
}

/* 0x802C56C0: calls fn_802C3790 */
static void egg_c56c0(GM_CTX) {
    R(3) = R(3) - 24;
    hle_fn_802C3790(ctx, base);
}

/* 0x802C5F90: calls fn_802C7E30, __dl__FPv; a 16-byte frame */
static void egg_c5f90(GM_CTX) {
    I2_FN(0x802C5F90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            R(3) = R(3) + 8;
            BL(0x802C5FC4u, hle_fn_802C7E30);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802C5FD4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802C6000: calls fn_802C5F90 */
static void egg_c6000(GM_CTX) {
    R(3) = R(3) - 8;
    hle_fn_802C5F90(ctx, base);
}

/* 0x802C6010: calls fn_802C5F90 */
static void egg_c6010(GM_CTX) {
    R(3) = R(3) - 20;
    hle_fn_802C5F90(ctx, base);
}

/* 0x802C6020: a leaf */
static void egg_c6020(GM_CTX) {
    R(3) = STR_80429B50;
}

/* 0x802C6030: a leaf */
static void egg_c6030(GM_CTX) {
    R(3) = 0;
}

/* 0x802C61D0: a leaf */
static void egg_c61d0(GM_CTX) {
    LFS(0, R(3) + 8);
    LFS(1, R(3) + 12);
    LFS(2, R(3) + 16);
    LFS(3, R(3) + 20);
    R(9) = gm_u8(R(3) + 4);
    R(8) = gm_u8(R(3) + 5);
    R(7) = gm_u8(R(3) + 6);
    R(6) = gm_u8(R(3) + 7);
    R(5) = gm_u32(R(3) + 24);
    R(0) = gm_u8(R(3) + 28);
    STFS(R(4) + 16, 0);
    STFS(R(4) + 20, 1);
    STFS(R(4) + 24, 2);
    STFS(R(4) + 28, 3);
    gm_set_u8(R(4) + 32, R(9));
    gm_set_u8(R(4) + 33, R(8));
    gm_set_u8(R(4) + 34, R(7));
    gm_set_u8(R(4) + 35, R(6));
    gm_set_u8(R(4) + 36, R(5));
    gm_set_u8(R(4) + 37, R(0));
}

/* 0x802C6230: calls fn_802C6540; a 128-byte frame */
static void egg_c6230(GM_CTX) {
    I2_FN(0x802C6230u);
    LFS(0, F_0_F3A8);
    R(12) = gm_u32(R(4) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    NV_R(31, 0x43300000u);
    R(11) = gm_u32(R(4) + 4);
    R(10) = gm_u8(R(4) + 8);
    R(9) = gm_u16(R(4) + 9);
    R(8) = gm_u8(R(4) + 11);
    R(7) = gm_u32(R(4) + 12);
    R(6) = gm_u8(R(4) + 36);
    R(0) = gm_u8(R(4) + 37);
    gm_set_u32(R(1) + 64, R(31));
    LFS(4, R(5) + 16);
    gm_set_u32(R(1) + 72, R(31));
    LFS(3, R(4) + 16);
    gm_set_u32(R(1) + 16, R(12));
    gm_set_u32(R(1) + 20, R(11));
    gm_set_u8(R(1) + 24, R(10));
    gm_set_u16(R(1) + 25, R(9));
    gm_set_u8(R(1) + 27, R(8));
    gm_set_u32(R(1) + 28, R(7));
    gm_set_u8(R(1) + 52, R(6));
    gm_set_u8(R(1) + 53, R(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F3AC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F3A8);
    STFS(R(1) + 32, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 20);
    LFS(3, R(4) + 20);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F3AC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F3A8);
    STFS(R(1) + 36, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 24);
    LFS(3, R(4) + 24);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F3AC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F3A8);
    STFS(R(1) + 40, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 28);
    LFS(3, R(4) + 28);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F3AC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F3A8);
    STFS(R(1) + 44, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F3AC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(6) = gm_u8(R(4) + 32);
            FS(10, F(0) - F(1));
            gm_set_u32(R(1) + 68, R(6));
            R(0) = gm_u8(R(5) + 32);
            gm_set_u32(R(1) + 76, R(0));
            { uint32_t ea_ = (R(1) + 64); ctx->f[0].u = ld64(base, ea_); }
            R(6) = gm_u8(R(4) + 33);
            gm_set_u32(R(1) + 68, R(6));
            { uint32_t ea_ = (R(1) + 72); ctx->f[5].u = ld64(base, ea_); }
            R(0) = gm_u8(R(5) + 33);
            gm_set_u32(R(1) + 76, R(0));
            { uint32_t ea_ = D_I2F_UNSIGNED_F3B0; ctx->f[9].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 64); ctx->f[4].u = ld64(base, ea_); }
            R(6) = gm_u8(R(4) + 34);
            FS(8, F(0) - F(9));
            gm_set_u32(R(1) + 68, R(6));
            FS(7, F(5) - F(9));
            { uint32_t ea_ = (R(1) + 72); ctx->f[3].u = ld64(base, ea_); }
            FS(6, F(4) - F(9));
            R(0) = gm_u8(R(5) + 34);
            gm_set_u32(R(1) + 76, R(0));
            FS(5, F(3) - F(9));
            { uint32_t ea_ = (R(1) + 64); ctx->f[2].u = ld64(base, ea_); }
            FS(8, F(8) * F(10));
            { uint32_t ea_ = (R(1) + 72); ctx->f[0].u = ld64(base, ea_); }
            FS(7, F(7) * F(1));
            R(4) = gm_u8(R(4) + 35);
            R(0) = gm_u8(R(5) + 35);
            FS(4, F(2) - F(9));
            gm_set_u32(R(1) + 68, R(4));
            FS(3, F(0) - F(9));
            FS(6, F(6) * F(10));
            gm_set_u32(R(1) + 76, R(0));
            FS(5, F(5) * F(1));
            { uint32_t ea_ = (R(1) + 64); ctx->f[2].u = ld64(base, ea_); }
            FS(4, F(4) * F(10));
            { uint32_t ea_ = (R(1) + 72); ctx->f[0].u = ld64(base, ea_); }
            FS(2, F(2) - F(9));
            FS(0, F(0) - F(9));
            FS(3, F(3) * F(1));
            FS(2, F(2) * F(10));
            FS(0, F(0) * F(1));
            FS(3, F(4) + F(3));
            FS(5, F(6) + F(5));
            FS(7, F(8) + F(7));
            FS(0, F(2) + F(0));
            ctx->f[4].u = fctiw_bits(F(5), 1);
            ctx->f[6].u = fctiw_bits(F(7), 1);
            ctx->f[1].u = fctiw_bits(F(3), 1);
            { uint32_t ea_ = (R(1) + 88); st64(base, ea_, ctx->f[4].u); }
            ctx->f[0].u = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (R(1) + 80); st64(base, ea_, ctx->f[6].u); }
            R(5) = gm_u32(R(1) + 92);
            { uint32_t ea_ = (R(1) + 96); st64(base, ea_, ctx->f[1].u); }
            R(0) = gm_u32(R(1) + 84);
            R(4) = gm_u32(R(1) + 100);
            { uint32_t ea_ = (R(1) + 104); st64(base, ea_, ctx->f[0].u); }
            gm_set_u8(R(1) + 8, R(0));
            R(0) = gm_u32(R(1) + 108);
            gm_set_u8(R(1) + 9, R(5));
            gm_set_u8(R(1) + 10, R(4));
            gm_set_u8(R(1) + 11, R(0));
            R(0) = gm_u32(R(1) + 8);
        } else {
            R(0) = gm_u32(R(5) + 32);
        }
    } else {
        R(0) = gm_u32(R(4) + 32);
    }
    gm_set_u32(R(1) + 12, R(0));
    R(4) = R(1) + 16;
    R(7) = gm_u8(R(1) + 12);
    R(6) = gm_u8(R(1) + 13);
    R(5) = gm_u8(R(1) + 14);
    R(0) = gm_u8(R(1) + 15);
    gm_set_u8(R(1) + 48, R(7));
    gm_set_u8(R(1) + 49, R(6));
    gm_set_u8(R(1) + 50, R(5));
    gm_set_u8(R(1) + 51, R(0));
    BL(0x802C64DCu, hle_fn_802C6540);
}

/* 0x802C6530: a leaf */
static void egg_c6530(GM_CTX) {
    R(3) = 48;
}

/* ================================================================== EGG::FogManager */

/* 0x802C6790: calls fn_802C6A20; a 48-byte frame */
static void egg_c6790(GM_CTX) {
    I2_FN(0x802C6790u);
    R(0) = gm_u8(R(4) + 8);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(27, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(6) = gm_u16(R(4) + 16);
        R(0) = gm_u16(R(3) + 10);
        if (CMPU(R(6), R(0)) >= 0) {
            R(6) = R(0);
        }
        NV_R(31, R(6) & 0xFFFFu);
        NV_R(30, R(4) + 20);
        NV_R(29, R(5) + 20);
        NV_R(28, 0);
        for (;;) {
            R(0) = R(28) & 0xFFFFu;
            if (CMPU(R(0), R(31)) < 0) {
                GM_LOOP();
                R(0) = R(28) & 0xFFFFu;
                ctx->f[1].u = ctx->f[31].u;
                R(5) = (int32_t)R(0) * 48;
                R(3) = gm_u32(R(27) + 12);
                R(0) = rotl32(R(28), 5) & 0x1FFFE0u;
                R(4) = R(30) + R(5);
                R(3) = R(3) + R(0);
                R(5) = R(29) + R(5);
                BL(0x802C6808u, hle_fn_802C6A20);
                NV_R(28, R(28) + 1);
            } else {
                break;
            }
        }
    }
    R(11) = R(1) + 40;
    BL(0x802C6824u, __restore_gpr_entry_802DCDC0);
}

/* 0x802C6840: calls fn_802C68E0; a 32-byte frame */
static void egg_c6840(GM_CTX) {
    I2_FN(0x802C6840u);
    NV_R(31, gm_u16(R(3) + 10));
    NV_R(30, R(4) + 20);
    NV_R(29, 0);
    NV_R(28, R(3));
    gm_set_u16(R(4) + 16, R(31));
    for (;;) {
        R(0) = R(29) & 0xFFFFu;
        if (CMPU(R(0), R(31)) < 0) {
            GM_LOOP();
            R(0) = R(29) & 0xFFFFu;
            R(4) = gm_u32(R(28) + 12);
            R(0) = (int32_t)R(0) * 48;
            R(3) = rotl32(R(29), 5) & 0x1FFFE0u;
            R(3) = R(4) + R(3);
            R(4) = R(30) + R(0);
            BL(0x802C6890u, hle_fn_802C68E0);
            NV_R(29, R(29) + 1);
        } else {
            return;
        }
    }
}

/* 0x802C68C0: a leaf */
static void egg_c68c0(GM_CTX) {
    R(3) = gm_u16(R(3) + 10);
    R(0) = R(3) - 1;
    R(3) = (int32_t)R(0) * 48;
    R(3) = R(3) + 68;
}

/* 0x802C68E0: calls fn_802C6030, fn_802C6020; virtual calls; a 80-byte frame */
static void egg_c68e0(GM_CTX) {
    I2_FN(0x802C68E0u);
    R(6) = 0;
    NV_R(30, R(4));
    NV_R(28, R(3));
    gm_set_u32(R(1) + 16, R(6));
    R(5) = gm_u8(R(1) + 16);
    R(3) = gm_u16(R(1) + 17);
    R(0) = gm_u8(R(1) + 19);
    gm_set_u32(R(1) + 8, R(6));
    gm_set_u32(R(1) + 12, R(6));
    gm_set_u32(R(1) + 20, R(6));
    gm_set_u32(R(4) + 0, R(6));
    gm_set_u32(R(4) + 4, R(6));
    gm_set_u8(R(4) + 8, R(5));
    gm_set_u16(R(4) + 9, R(3));
    gm_set_u8(R(4) + 11, R(0));
    gm_set_u32(R(4) + 12, R(6));
    BL(0x802C6940u, hle_fn_802C6030);
    gm_set_u8(R(30) + 8, R(3));
    R(3) = R(28);
    R(12) = gm_u32(R(28) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x802C6958u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(30) + 4, R(3));
    NV_R(31, R(30));
    NV_R(29, 0);
    for (;;) {
        BL(0x802C6968u, hle_fn_802C6020);
        R(0) = gm_u8(R(3) + R(29));
        NV_R(29, R(29) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        gm_set_u8(R(31) + 0, R(0));
        NV_R(31, R(31) + 1);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            break;
        }
    }
    R(7) = 0;
    gm_set_u32(R(1) + 44, R(7));
    R(3) = R(28);
    R(4) = R(30);
    gm_set_u32(R(1) + 24, R(7));
    R(6) = gm_u8(R(1) + 44);
    gm_set_u32(R(1) + 28, R(7));
    LFS(3, R(1) + 24);
    gm_set_u32(R(1) + 32, R(7));
    LFS(2, R(1) + 28);
    gm_set_u32(R(1) + 36, R(7));
    LFS(1, R(1) + 32);
    LFS(0, R(1) + 36);
    R(5) = gm_u8(R(1) + 45);
    R(0) = gm_u16(R(1) + 46);
    STFS(R(30) + 16, 3);
    STFS(R(30) + 20, 2);
    STFS(R(30) + 24, 1);
    STFS(R(30) + 28, 0);
    gm_set_u32(R(30) + 32, R(7));
    gm_set_u8(R(30) + 36, R(6));
    gm_set_u8(R(30) + 37, R(5));
    gm_set_u16(R(30) + 38, R(0));
    gm_set_u32(R(30) + 40, R(7));
    gm_set_u32(R(30) + 44, R(7));
    R(12) = gm_u32(R(28) + 0);
    gm_set_u32(R(1) + 40, R(7));
    R(12) = gm_u32(R(12) + 12);
    gm_set_u32(R(1) + 48, R(7));
    gm_set_u32(R(1) + 52, R(7));
    ctx->ctr = R(12);
    ctx->lr = 0x802C6A00u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802C6A20: virtual calls */
static void egg_c6a20(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* ================================================================== EGG::Frustum */

/* 0x802C6D30: a leaf */
static void egg_c6d30(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 1) == 0) {
        ctx->f[4].u = ctx->f[2].u & ~0x8000000000000000ull;
        LFS(3, F_0_5_F3C8);
        LFS(2, R(3) + 12);
        LFS(0, R(3) + 20);
        FS(2, F(3) * F(2));
        FS(1, F(1) * F(4));
        FS(0, F(2) * F(0));
        FS(1, F(1) / F(0));
    }
}

/* 0x802C7300: calls __dl__FPv; a 16-byte frame */
static void egg_c7300(GM_CTX) {
    I2_FN(0x802C7300u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802C7328u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802C78B0: calls __dl__FPv; a 16-byte frame */
static void egg_c78b0(GM_CTX) {
    I2_FN(0x802C78B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802C78D8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* ================================================================== m3d */

/* 0x802C7E30: calls nw4r::g3d::G3dObj::Destroy, __dla__FPv, __dl__FPv; a 32-byte frame */
static void egg_c7e30(GM_CTX) {
    I2_FN(0x802C7E30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 0);
        R(4) = GM_HA(D_80350360);
        R(4) = D_80350360;
        gm_set_u32(R(3) + 8, R(4));
        if (CMPS(R(0), 0) != 0) {
            NV_R(29, 0);
            NV_R(30, 0);
            NV_R(31, 0);
            for (;;) {
                R(0) = gm_u16(R(27) + 4);
                if (CMPS(R(29), R(0)) < 0) {
                    GM_LOOP();
                    R(0) = gm_u32(R(27) + 0);
                    R(3) = R(0) + R(30);
                    R(3) = gm_u32(R(3) + 4);
                    BL(0x802C7E8Cu, hle_Destroy__Q34nw4r3g3d6G3dObjFv);
                    R(0) = gm_u32(R(27) + 0);
                    NV_R(29, R(29) + 1);
                    R(3) = R(0) + R(30);
                    NV_R(30, R(30) + 12);
                    gm_set_u32(R(3) + 4, R(31));
                } else {
                    break;
                }
            }
            R(3) = gm_u32(R(27) + 0);
            BL(0x802C7EB4u, hle___dla__FPv);
            R(0) = 0;
            gm_set_u32(R(27) + 0, R(0));
        }
        if (CMPS(R(28), 0) > 0) {
            R(3) = R(27);
            BL(0x802C7ECCu, hle___dl__FPv);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(27);
    BL(0x802C7ED8u, __restore_gpr_entry_802DCDC0);
}

/* ================================================================== EGG::LightManager */

/* 0x802C83D0: calls __dl__FPv; a 16-byte frame */
static void egg_c83d0(GM_CTX) {
    I2_FN(0x802C83D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802C83F8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* ================================================================== EGG::LightManager / LightObj (after the free function AssignAnmScnToLightInfo, by address) */

/* 0x802C9310: calls fn_802C9840; a 48-byte frame */
static void egg_c9310(GM_CTX) {
    I2_FN(0x802C9310u);
    NV_R(28, gm_u8(R(3) + 6));
    NV_R(25, R(4) + 40);
    NV_R(29, gm_u8(R(3) + 7));
    NV_R(30, R(3));
    gm_set_u16(R(4) + 16, R(28));
    NV_R(31, R(4));
    NV_R(26, R(25));
    NV_R(24, 0);
    gm_set_u16(R(4) + 18, R(29));
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(24), R(28)) < 0) {
            GM_LOOP();
            R(0) = gm_u32(R(30) + 8);
            R(4) = R(26);
            R(3) = R(0) + R(27);
            BL(0x802C9360u, hle_fn_802C9840);
            NV_R(27, R(27) + 164);
            NV_R(26, R(26) + 80);
            NV_R(24, R(24) + 1);
        } else {
            break;
        }
    }
    R(0) = (int32_t)R(28) * 80;
    R(8) = 0;
    R(3) = 0;
    R(7) = R(25) + R(0);
    for (;;) {
        R(0) = R(8) & 0xFFFFu;
        if (CMPU(R(0), R(29)) < 0) {
            GM_LOOP();
            R(5) = gm_u32(R(30) + 12);
            R(4) = R(8) & 0xFFFFu;
            R(0) = rotl32(R(8), 3) & 0x7FFF8u;
            R(8) = R(8) + 1;
            R(4) = (int32_t)R(4) * 12;
            R(6) = R(7) + R(0);
            { uint32_t ea_ = R(4) + R(5); R(0) = ld8(base, ea_); R(4) = ea_; }
            gm_set_u8(R(6) + 0, R(0));
            R(0) = gm_u8(R(4) + 1);
            gm_set_u8(R(6) + 1, R(0));
            R(0) = gm_u8(R(4) + 2);
            gm_set_u8(R(6) + 2, R(0));
            R(0) = gm_u8(R(4) + 3);
            gm_set_u8(R(6) + 3, R(0));
            gm_set_u8(R(6) + 7, R(3));
            gm_set_u8(R(6) + 6, R(3));
            gm_set_u8(R(6) + 5, R(3));
            gm_set_u8(R(6) + 4, R(3));
        } else {
            break;
        }
    }
    R(5) = gm_u8(R(30) + 24);
    R(11) = R(1) + 48;
    R(4) = gm_u8(R(30) + 25);
    R(3) = gm_u8(R(30) + 26);
    R(0) = gm_u8(R(30) + 27);
    gm_set_u8(R(31) + 20, R(5));
    gm_set_u8(R(31) + 21, R(4));
    gm_set_u8(R(31) + 22, R(3));
    gm_set_u8(R(31) + 23, R(0));
    BL(0x802C9404u, __restore_gpr_entry_802DCDB4);
}

/* 0x802C9420: calls fn_802C99F0; a 144-byte frame */
static void egg_c9420(GM_CTX) {
    I2_FN(0x802C9420u);
    R(0) = gm_u8(R(4) + 8);
    R(6) = 0x43300000u;
    ctx->f[31].u = ctx->f[1].u;
    gm_set_u32(R(1) + 24, R(6));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    NV_R(26, R(3));
    gm_set_u32(R(1) + 32, R(6));
    NV_R(27, R(4));
    NV_R(28, R(5));
    if (CR_BIT(ctx, 2)) {
        R(6) = gm_u16(R(4) + 16);
        R(0) = gm_u8(R(3) + 6);
        if (CMPS(R(6), R(0)) >= 0) {
            R(6) = R(0);
        }
        R(7) = gm_u16(R(4) + 18);
        NV_R(22, R(6) & 0xFFFFu);
        R(0) = gm_u8(R(3) + 7);
        if (CMPS(R(7), R(0)) >= 0) {
            R(7) = R(0);
        }
        NV_R(30, R(4) + 40);
        NV_R(29, R(5) + 40);
        NV_R(24, R(29));
        NV_R(31, R(7) & 0xFFFFu);
        NV_R(23, R(30));
        NV_R(21, 0);
        NV_R(25, 0);
        for (;;) {
            if (CMPS(R(21), R(22)) < 0) {
                GM_LOOP();
                R(0) = gm_u32(R(26) + 8);
                ctx->f[1].u = ctx->f[31].u;
                R(4) = R(23);
                R(5) = R(24);
                R(3) = R(0) + R(25);
                BL(0x802C94C8u, hle_fn_802C99F0);
                NV_R(25, R(25) + 164);
                NV_R(24, R(24) + 80);
                NV_R(23, R(23) + 80);
                NV_R(21, R(21) + 1);
            } else {
                break;
            }
        }
        LFS(0, F_0_F414);
        cr_fcmp(ctx, 0, F(31), F(0));
        if (!CR_BIT(ctx, 0)) {
            LFS(0, F_1_F418);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = gm_u8(R(27) + 20);
                FS(9, F(0) - F(31));
                gm_set_u32(R(1) + 28, R(3));
                R(0) = gm_u8(R(28) + 20);
                gm_set_u32(R(1) + 36, R(0));
                { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                R(3) = gm_u8(R(27) + 21);
                gm_set_u32(R(1) + 28, R(3));
                { uint32_t ea_ = (R(1) + 32); ctx->f[4].u = ld64(base, ea_); }
                R(0) = gm_u8(R(28) + 21);
                gm_set_u32(R(1) + 36, R(0));
                { uint32_t ea_ = D_I2F_UNSIGNED_F420; ctx->f[8].u = ld64(base, ea_); }
                { uint32_t ea_ = (R(1) + 24); ctx->f[3].u = ld64(base, ea_); }
                R(3) = gm_u8(R(27) + 22);
                FS(7, F(0) - F(8));
                gm_set_u32(R(1) + 28, R(3));
                FS(6, F(4) - F(8));
                { uint32_t ea_ = (R(1) + 32); ctx->f[2].u = ld64(base, ea_); }
                FS(5, F(3) - F(8));
                R(0) = gm_u8(R(28) + 22);
                gm_set_u32(R(1) + 36, R(0));
                FS(4, F(2) - F(8));
                { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
                FS(7, F(7) * F(9));
                { uint32_t ea_ = (R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
                FS(6, F(6) * F(31));
                R(3) = gm_u8(R(27) + 23);
                R(0) = gm_u8(R(28) + 23);
                FS(3, F(1) - F(8));
                gm_set_u32(R(1) + 28, R(3));
                FS(2, F(0) - F(8));
                FS(5, F(5) * F(9));
                gm_set_u32(R(1) + 36, R(0));
                FS(4, F(4) * F(31));
                { uint32_t ea_ = (R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
                FS(3, F(3) * F(9));
                { uint32_t ea_ = (R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
                FS(1, F(1) - F(8));
                FS(0, F(0) - F(8));
                FS(2, F(2) * F(31));
                FS(1, F(1) * F(9));
                FS(0, F(0) * F(31));
                FS(2, F(3) + F(2));
                FS(4, F(5) + F(4));
                FS(6, F(7) + F(6));
                FS(0, F(1) + F(0));
                ctx->f[3].u = fctiw_bits(F(4), 1);
                ctx->f[5].u = fctiw_bits(F(6), 1);
                ctx->f[2].u = fctiw_bits(F(2), 1);
                { uint32_t ea_ = (R(1) + 48); st64(base, ea_, ctx->f[3].u); }
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (R(1) + 40); st64(base, ea_, ctx->f[5].u); }
                R(4) = gm_u32(R(1) + 52);
                { uint32_t ea_ = (R(1) + 56); st64(base, ea_, ctx->f[2].u); }
                R(0) = gm_u32(R(1) + 44);
                R(3) = gm_u32(R(1) + 60);
                { uint32_t ea_ = (R(1) + 64); st64(base, ea_, ctx->f[0].u); }
                gm_set_u8(R(1) + 12, R(0));
                R(0) = gm_u32(R(1) + 68);
                gm_set_u8(R(1) + 13, R(4));
                gm_set_u8(R(1) + 14, R(3));
                gm_set_u8(R(1) + 15, R(0));
                R(0) = gm_u32(R(1) + 12);
            } else {
                R(0) = gm_u32(R(28) + 20);
            }
        } else {
            R(0) = gm_u32(R(27) + 20);
        }
        R(4) = gm_u16(R(27) + 16);
        R(5) = 0;
        R(3) = gm_u16(R(28) + 16);
        gm_set_u32(R(1) + 20, R(0));
        R(4) = (int32_t)R(4) * 80;
        LFS(2, F_0_F414);
        R(9) = gm_u8(R(1) + 20);
        R(0) = (int32_t)R(3) * 80;
        R(8) = gm_u8(R(1) + 21);
        R(7) = gm_u8(R(1) + 22);
        R(3) = R(30) + R(4);
        R(6) = gm_u8(R(1) + 23);
        gm_set_u8(R(26) + 24, R(9));
        R(4) = R(29) + R(0);
        LFS(1, F_1_F418);
        gm_set_u8(R(26) + 25, R(8));
        { uint32_t ea_ = D_I2F_UNSIGNED_F420; ctx->f[0].u = ld64(base, ea_); }
        gm_set_u8(R(26) + 26, R(7));
        gm_set_u8(R(26) + 27, R(6));
        ctx->ctr = R(31);
        if (CMPU(R(31), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                cr_fcmp(ctx, 0, F(31), F(2));
                if (!CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(31), F(1));
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = rotl32(R(5), 3) & 0x7FFF8u;
                        FS(9, F(1) - F(31));
                        R(8) = R(3) + R(0);
                        R(6) = gm_u8(R(8) + 0);
                        R(7) = R(4) + R(0);
                        gm_set_u32(R(1) + 28, R(6));
                        R(0) = gm_u8(R(4) + R(0));
                        { uint32_t ea_ = (R(1) + 24); ctx->f[3].u = ld64(base, ea_); }
                        gm_set_u32(R(1) + 36, R(0));
                        FS(5, F(3) - F(0));
                        R(6) = gm_u8(R(8) + 1);
                        { uint32_t ea_ = (R(1) + 32); ctx->f[3].u = ld64(base, ea_); }
                        gm_set_u32(R(1) + 28, R(6));
                        FS(4, F(3) - F(0));
                        R(0) = gm_u8(R(7) + 1);
                        gm_set_u32(R(1) + 36, R(0));
                        FS(7, F(5) * F(9));
                        { uint32_t ea_ = (R(1) + 24); ctx->f[3].u = ld64(base, ea_); }
                        R(6) = gm_u8(R(8) + 2);
                        FS(5, F(3) - F(0));
                        gm_set_u32(R(1) + 28, R(6));
                        FS(6, F(4) * F(31));
                        { uint32_t ea_ = (R(1) + 32); ctx->f[3].u = ld64(base, ea_); }
                        R(0) = gm_u8(R(7) + 2);
                        FS(4, F(3) - F(0));
                        FS(8, F(7) + F(6));
                        { uint32_t ea_ = (R(1) + 24); ctx->f[3].u = ld64(base, ea_); }
                        gm_set_u32(R(1) + 36, R(0));
                        FS(7, F(5) * F(9));
                        FS(6, F(3) - F(0));
                        { uint32_t ea_ = (R(1) + 32); ctx->f[3].u = ld64(base, ea_); }
                        R(6) = gm_u8(R(8) + 3);
                        FS(4, F(4) * F(31));
                        R(0) = gm_u8(R(7) + 3);
                        FS(5, F(3) - F(0));
                        gm_set_u32(R(1) + 36, R(0));
                        FS(6, F(6) * F(9));
                        FS(7, F(7) + F(4));
                        gm_set_u32(R(1) + 28, R(6));
                        FS(5, F(5) * F(31));
                        { uint32_t ea_ = (R(1) + 32); ctx->f[3].u = ld64(base, ea_); }
                        ctx->f[8].u = fctiw_bits(F(8), 1);
                        { uint32_t ea_ = (R(1) + 24); ctx->f[4].u = ld64(base, ea_); }
                        FS(3, F(3) - F(0));
                        { uint32_t ea_ = (R(1) + 64); st64(base, ea_, ctx->f[8].u); }
                        FS(4, F(4) - F(0));
                        ctx->f[7].u = fctiw_bits(F(7), 1);
                        R(0) = gm_u32(R(1) + 68);
                        FS(3, F(3) * F(31));
                        FS(4, F(4) * F(9));
                        { uint32_t ea_ = (R(1) + 56); st64(base, ea_, ctx->f[7].u); }
                        FS(5, F(6) + F(5));
                        gm_set_u8(R(1) + 8, R(0));
                        FS(3, F(4) + F(3));
                        R(0) = gm_u32(R(1) + 60);
                        ctx->f[4].u = fctiw_bits(F(5), 1);
                        gm_set_u8(R(1) + 9, R(0));
                        ctx->f[3].u = fctiw_bits(F(3), 1);
                        { uint32_t ea_ = (R(1) + 48); st64(base, ea_, ctx->f[4].u); }
                        { uint32_t ea_ = (R(1) + 40); st64(base, ea_, ctx->f[3].u); }
                        R(6) = gm_u32(R(1) + 52);
                        R(0) = gm_u32(R(1) + 44);
                        gm_set_u8(R(1) + 10, R(6));
                        gm_set_u8(R(1) + 11, R(0));
                        R(0) = gm_u32(R(1) + 8);
                    } else {
                        R(0) = rotl32(R(5), 3) & 0x7FFF8u;
                        R(0) = gm_u32(R(4) + R(0));
                    }
                } else {
                    R(0) = rotl32(R(5), 3) & 0x7FFF8u;
                    R(0) = gm_u32(R(3) + R(0));
                }
                gm_set_u32(R(1) + 16, R(0));
                R(6) = R(5) & 0xFFFFu;
                R(8) = gm_u32(R(26) + 12);
                R(7) = (int32_t)R(6) * 12;
                R(6) = gm_u8(R(1) + 16);
                R(5) = R(5) + 1;
                { uint32_t ea_ = R(7) + R(8); st8(base, ea_, R(6)); R(7) = ea_; }
                R(0) = gm_u8(R(1) + 17);
                gm_set_u8(R(7) + 1, R(0));
                R(6) = gm_u8(R(1) + 18);
                gm_set_u8(R(7) + 2, R(6));
                R(0) = gm_u8(R(1) + 19);
                gm_set_u8(R(7) + 3, R(0));
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
        }
    }
    R(11) = R(1) + 128;
    BL(0x802C97D4u, __restore_gpr_entry_802DCDA8);
}

/* 0x802C9810: a leaf */
static void egg_c9810(GM_CTX) {
    R(4) = gm_u8(R(3) + 6);
    R(0) = gm_u8(R(3) + 7);
    R(3) = R(4) - 1;
    R(3) = (int32_t)R(3) * 80;
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(3) = R(0) + R(3);
    R(3) = R(3) + 120;
}

/* 0x802C9840: calls fn_802C9A20, fn_802C9A10; virtual calls; a 112-byte frame */
static void egg_c9840(GM_CTX) {
    I2_FN(0x802C9840u);
    R(6) = 0;
    NV_R(30, R(4));
    NV_R(28, R(3));
    gm_set_u32(R(1) + 16, R(6));
    R(5) = gm_u8(R(1) + 16);
    R(3) = gm_u16(R(1) + 17);
    R(0) = gm_u8(R(1) + 19);
    gm_set_u32(R(1) + 8, R(6));
    gm_set_u32(R(1) + 12, R(6));
    gm_set_u32(R(1) + 20, R(6));
    gm_set_u32(R(4) + 0, R(6));
    gm_set_u32(R(4) + 4, R(6));
    gm_set_u8(R(4) + 8, R(5));
    gm_set_u16(R(4) + 9, R(3));
    gm_set_u8(R(4) + 11, R(0));
    gm_set_u32(R(4) + 12, R(6));
    BL(0x802C98A0u, hle_fn_802C9A20);
    gm_set_u8(R(30) + 8, R(3));
    R(3) = R(28);
    R(12) = gm_u32(R(28) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x802C98B8u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(30) + 4, R(3));
    NV_R(31, R(30));
    NV_R(29, 0);
    for (;;) {
        BL(0x802C98C8u, hle_fn_802C9A10);
        R(0) = gm_u8(R(3) + R(29));
        NV_R(29, R(29) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        gm_set_u8(R(31) + 0, R(0));
        NV_R(31, R(31) + 1);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            break;
        }
    }
    NV_R(31, 0);
    gm_set_u32(R(1) + 24, R(31));
    R(3) = R(28);
    R(4) = R(30);
    gm_set_u32(R(1) + 28, R(31));
    R(11) = gm_u8(R(1) + 24);
    gm_set_u32(R(1) + 84, R(31));
    R(10) = gm_u8(R(1) + 25);
    gm_set_u32(R(1) + 56, R(31));
    R(9) = gm_u8(R(1) + 26);
    gm_set_u32(R(1) + 68, R(31));
    R(8) = gm_u8(R(1) + 27);
    gm_set_u32(R(1) + 72, R(31));
    R(7) = gm_u16(R(1) + 28);
    gm_set_u32(R(1) + 76, R(31));
    R(6) = gm_u16(R(1) + 30);
    gm_set_u32(R(1) + 80, R(31));
    LFS(4, R(1) + 56);
    LFS(3, R(1) + 68);
    LFS(2, R(1) + 72);
    LFS(1, R(1) + 76);
    LFS(0, R(1) + 80);
    R(5) = gm_u16(R(1) + 84);
    R(0) = gm_u16(R(1) + 86);
    gm_set_u8(R(30) + 16, R(11));
    gm_set_u8(R(30) + 17, R(10));
    gm_set_u8(R(30) + 18, R(9));
    gm_set_u8(R(30) + 19, R(8));
    gm_set_u16(R(30) + 20, R(7));
    gm_set_u16(R(30) + 22, R(6));
    gm_set_u32(R(30) + 24, R(31));
    gm_set_u32(R(30) + 28, R(31));
    gm_set_u32(R(30) + 32, R(31));
    gm_set_u32(R(30) + 36, R(31));
    gm_set_u32(R(30) + 40, R(31));
    gm_set_u32(R(30) + 44, R(31));
    STFS(R(30) + 48, 4);
    gm_set_u32(R(30) + 52, R(31));
    gm_set_u32(R(30) + 56, R(31));
    STFS(R(30) + 60, 3);
    STFS(R(30) + 64, 2);
    STFS(R(30) + 68, 1);
    STFS(R(30) + 72, 0);
    gm_set_u16(R(30) + 76, R(5));
    gm_set_u16(R(30) + 78, R(0));
    R(12) = gm_u32(R(28) + 0);
    gm_set_u32(R(1) + 32, R(31));
    R(12) = gm_u32(R(12) + 12);
    gm_set_u32(R(1) + 36, R(31));
    gm_set_u32(R(1) + 40, R(31));
    gm_set_u32(R(1) + 44, R(31));
    gm_set_u32(R(1) + 48, R(31));
    gm_set_u32(R(1) + 52, R(31));
    gm_set_u32(R(1) + 60, R(31));
    gm_set_u32(R(1) + 64, R(31));
    ctx->ctr = R(12);
    ctx->lr = 0x802C99C4u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802C99F0: virtual calls */
static void egg_c99f0(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802C9A00: a leaf */
static void egg_c9a00(GM_CTX) {
    R(3) = 80;
}

/* 0x802C9A10: a leaf */
static void egg_c9a10(GM_CTX) {
    R(3) = STR_80429B60;
}

/* 0x802C9A20: a leaf */
static void egg_c9a20(GM_CTX) {
    R(3) = 2;
}

/* 0x802CA6D0: calls fn_802CA4C0, fn_802CA8A0; a 16-byte frame */
static void egg_ca6d0(GM_CTX) {
    I2_FN(0x802CA6D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(4) + 4);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 104);
        R(0) = R(0) & 0xFFFEu;
        gm_set_u16(R(3) + 104, R(0));
        R(3) = 0;
    } else {
        BL(0x802CA6FCu, hle_fn_802CA4C0);
        R(0) = 1;
        gm_set_u8(R(30) + 61, R(0));
        R(3) = R(30);
        R(4) = R(31) + 8;
        R(0) = gm_u8(R(31) + 56);
        R(5) = R(31) + 20;
        gm_set_u8(R(30) + 44, R(0));
        R(0) = gm_u8(R(31) + 57);
        gm_set_u8(R(30) + 45, R(0));
        R(0) = gm_u8(R(31) + 58);
        gm_set_u8(R(30) + 46, R(0));
        R(0) = gm_u8(R(31) + 59);
        gm_set_u8(R(30) + 47, R(0));
        BL(0x802CA734u, hle_fn_802CA8A0);
        R(0) = gm_u16(R(30) + 104);
        R(3) = 1;
        R(0) = R(0) | 0x800u;
        gm_set_u16(R(30) + 104, R(0));
        LFS(0, R(31) + 60);
        STFS(R(30) + 100, 0);
    }
}

/* 0x802CAD00: a leaf (by use: copies a 0x6A-byte record at r3 into the 0x50-byte layout at r4 -
 * bytes, halfwords and floats, field by field); a 32-byte frame for _savegpr_26 (its only use:
 * r26-r31 hold six of the fields) - written by hand (the converter refuses r11 used as a temporary
 * between the _savegpr call and the epilogue) */
#define EGG_CAD00_SRC_U8_A    61   /* (the source record's byte fields, by use) */
#define EGG_CAD00_SRC_U8_B    62
#define EGG_CAD00_SRC_U8_C    63
#define EGG_CAD00_SRC_U8_D    60
#define EGG_CAD00_SRC_U16_A   4
#define EGG_CAD00_SRC_U16_B   104
#define EGG_CAD00_SRC_U16_C   6
static void egg_cad00(GM_CTX) {
    I2_FN(0x802CAD00u);
    NV_R(26, gm_u8(R(3) + EGG_CAD00_SRC_U8_A));
    NV_R(27, gm_u8(R(3) + EGG_CAD00_SRC_U8_B));
    NV_R(28, gm_u8(R(3) + EGG_CAD00_SRC_U8_C));
    NV_R(29, gm_u16(R(3) + EGG_CAD00_SRC_U16_A));
    NV_R(30, gm_u16(R(3) + EGG_CAD00_SRC_U16_B));
    NV_R(31, gm_u8(R(3) + EGG_CAD00_SRC_U8_D));
    LFS(6, R(3) + 48);
    LFS(5, R(3) + 20);
    LFS(4, R(3) + 24);
    LFS(3, R(3) + 28);
    LFS(2, R(3) + 8);
    LFS(1, R(3) + 12);
    LFS(0, R(3) + 16);
    R(12) = gm_u8(R(3) + 44);
    R(11) = gm_u8(R(3) + 45);
    R(10) = gm_u8(R(3) + 46);
    R(9) = gm_u8(R(3) + 47);
    R(8) = gm_u8(R(3) + 56);
    R(7) = gm_u8(R(3) + 57);
    R(6) = gm_u8(R(3) + 58);
    R(5) = gm_u8(R(3) + 59);
    LFS(7, R(3) + 64);
    LFS(8, R(3) + 68);
    LFS(9, R(3) + 72);
    R(0) = gm_u16(R(3) + EGG_CAD00_SRC_U16_C);
    gm_set_u8(R(4) + 53, R(11));
    R(11) = R(1) + 32;                               /* (the _restgpr pointer, set early by the original) */
    gm_set_u8(R(4) + 19, R(26));
    gm_set_u8(R(4) + 16, R(27));
    gm_set_u8(R(4) + 17, R(28));
    gm_set_u16(R(4) + 20, R(29));
    gm_set_u16(R(4) + 22, R(30));
    gm_set_u8(R(4) + 18, R(31));
    STFS(R(4) + 48, 6);
    STFS(R(4) + 24, 5);
    STFS(R(4) + 28, 4);
    STFS(R(4) + 32, 3);
    STFS(R(4) + 36, 2);
    STFS(R(4) + 40, 1);
    STFS(R(4) + 44, 0);
    gm_set_u8(R(4) + 52, R(12));
    gm_set_u8(R(4) + 54, R(10));
    gm_set_u8(R(4) + 55, R(9));
    gm_set_u8(R(4) + 56, R(8));
    gm_set_u8(R(4) + 57, R(7));
    gm_set_u8(R(4) + 58, R(6));
    gm_set_u8(R(4) + 59, R(5));
    STFS(R(4) + 60, 7);
    STFS(R(4) + 64, 8);
    STFS(R(4) + 68, 9);
    gm_set_u16(R(4) + 76, R(0));
}

/* 0x802CAE00: calls fn_802C9830; a 176-byte frame */
static void egg_cae00(GM_CTX) {
    I2_FN(0x802CAE00u);
    NV_R(30, gm_u8(R(4) + 8));
    NV_R(27, 0x43300000u);
    NV_R(28, gm_u32(R(4) + 0));
    NV_R(29, gm_u32(R(4) + 4));
    cr_cmp_u(ctx, 0, R(30), 0x2u);
    NV_R(31, gm_u16(R(4) + 9));
    R(12) = gm_u8(R(4) + 11);
    R(11) = gm_u32(R(4) + 12);
    R(10) = gm_u8(R(4) + 19);
    R(9) = gm_u8(R(4) + 16);
    R(8) = gm_u8(R(4) + 17);
    R(7) = gm_u16(R(4) + 20);
    R(6) = gm_u16(R(4) + 22);
    R(0) = gm_u8(R(4) + 18);
    gm_set_u32(R(1) + 104, R(27));
    gm_set_u32(R(1) + 112, R(27));
    gm_set_u32(R(1) + 24, R(28));
    gm_set_u32(R(1) + 28, R(29));
    gm_set_u8(R(1) + 32, R(30));
    gm_set_u16(R(1) + 33, R(31));
    gm_set_u8(R(1) + 35, R(12));
    gm_set_u32(R(1) + 36, R(11));
    gm_set_u8(R(1) + 43, R(10));
    gm_set_u8(R(1) + 40, R(9));
    gm_set_u8(R(1) + 41, R(8));
    gm_set_u16(R(1) + 44, R(7));
    gm_set_u16(R(1) + 46, R(6));
    gm_set_u8(R(1) + 42, R(0));
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u16(R(4) + 76);
        gm_set_u16(R(1) + 100, R(0));
    } else {
        R(0) = 0;
        gm_set_u16(R(1) + 100, R(0));
    }
    LFS(0, F_0_F430);
    LFS(4, R(5) + 48);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(3, R(4) + 48);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    F(2) = frsp(F(3));
    LFS(0, F_0_F430);
    STFS(R(1) + 72, 3);
    cr_fcmp(ctx, 0, F(2), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        ctx->f[2].u = ctx->f[0].u;
    }
    LFS(0, F_0_F430);
    STFS(R(1) + 72, 2);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 24);
    LFS(3, R(4) + 24);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F430);
    STFS(R(1) + 48, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 28);
    LFS(3, R(4) + 28);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F430);
    STFS(R(1) + 52, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 32);
    LFS(3, R(4) + 32);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F430);
    STFS(R(1) + 56, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 36);
    LFS(3, R(4) + 36);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F430);
    STFS(R(1) + 60, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 40);
    LFS(3, R(4) + 40);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F430);
    STFS(R(1) + 64, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 44);
    LFS(3, R(4) + 44);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F430);
    STFS(R(1) + 68, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(6) = gm_u8(R(4) + 52);
            FS(10, F(0) - F(1));
            gm_set_u32(R(1) + 108, R(6));
            R(0) = gm_u8(R(5) + 52);
            gm_set_u32(R(1) + 116, R(0));
            { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
            R(6) = gm_u8(R(4) + 53);
            gm_set_u32(R(1) + 108, R(6));
            { uint32_t ea_ = (R(1) + 112); ctx->f[5].u = ld64(base, ea_); }
            R(0) = gm_u8(R(5) + 53);
            gm_set_u32(R(1) + 116, R(0));
            { uint32_t ea_ = D_I2F_UNSIGNED_F448; ctx->f[9].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 104); ctx->f[4].u = ld64(base, ea_); }
            R(6) = gm_u8(R(4) + 54);
            FS(8, F(0) - F(9));
            gm_set_u32(R(1) + 108, R(6));
            FS(7, F(5) - F(9));
            { uint32_t ea_ = (R(1) + 112); ctx->f[3].u = ld64(base, ea_); }
            FS(6, F(4) - F(9));
            R(0) = gm_u8(R(5) + 54);
            gm_set_u32(R(1) + 116, R(0));
            FS(5, F(3) - F(9));
            { uint32_t ea_ = (R(1) + 104); ctx->f[2].u = ld64(base, ea_); }
            FS(8, F(8) * F(10));
            { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
            FS(7, F(7) * F(1));
            R(6) = gm_u8(R(4) + 55);
            R(0) = gm_u8(R(5) + 55);
            FS(4, F(2) - F(9));
            gm_set_u32(R(1) + 108, R(6));
            FS(3, F(0) - F(9));
            FS(6, F(6) * F(10));
            gm_set_u32(R(1) + 116, R(0));
            FS(5, F(5) * F(1));
            { uint32_t ea_ = (R(1) + 104); ctx->f[2].u = ld64(base, ea_); }
            FS(4, F(4) * F(10));
            { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
            FS(2, F(2) - F(9));
            FS(0, F(0) - F(9));
            FS(3, F(3) * F(1));
            FS(2, F(2) * F(10));
            FS(0, F(0) * F(1));
            FS(3, F(4) + F(3));
            FS(5, F(6) + F(5));
            FS(7, F(8) + F(7));
            FS(0, F(2) + F(0));
            ctx->f[4].u = fctiw_bits(F(5), 1);
            ctx->f[6].u = fctiw_bits(F(7), 1);
            ctx->f[3].u = fctiw_bits(F(3), 1);
            { uint32_t ea_ = (R(1) + 128); st64(base, ea_, ctx->f[4].u); }
            ctx->f[0].u = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (R(1) + 120); st64(base, ea_, ctx->f[6].u); }
            R(7) = gm_u32(R(1) + 132);
            { uint32_t ea_ = (R(1) + 136); st64(base, ea_, ctx->f[3].u); }
            R(0) = gm_u32(R(1) + 124);
            R(6) = gm_u32(R(1) + 140);
            { uint32_t ea_ = (R(1) + 144); st64(base, ea_, ctx->f[0].u); }
            gm_set_u8(R(1) + 12, R(0));
            R(0) = gm_u32(R(1) + 148);
            gm_set_u8(R(1) + 13, R(7));
            gm_set_u8(R(1) + 14, R(6));
            gm_set_u8(R(1) + 15, R(0));
            R(0) = gm_u32(R(1) + 12);
        } else {
            R(0) = gm_u32(R(5) + 52);
        }
    } else {
        R(0) = gm_u32(R(4) + 52);
    }
    gm_set_u32(R(1) + 20, R(0));
    LFS(0, F_0_F430);
    R(8) = gm_u8(R(1) + 20);
    R(7) = gm_u8(R(1) + 21);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(6) = gm_u8(R(1) + 22);
    R(0) = gm_u8(R(1) + 23);
    gm_set_u8(R(1) + 76, R(8));
    gm_set_u8(R(1) + 77, R(7));
    gm_set_u8(R(1) + 78, R(6));
    gm_set_u8(R(1) + 79, R(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(6) = gm_u8(R(4) + 56);
            FS(10, F(0) - F(1));
            gm_set_u32(R(1) + 108, R(6));
            R(0) = gm_u8(R(5) + 56);
            gm_set_u32(R(1) + 116, R(0));
            { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
            R(6) = gm_u8(R(4) + 57);
            gm_set_u32(R(1) + 108, R(6));
            { uint32_t ea_ = (R(1) + 112); ctx->f[5].u = ld64(base, ea_); }
            R(0) = gm_u8(R(5) + 57);
            gm_set_u32(R(1) + 116, R(0));
            { uint32_t ea_ = D_I2F_UNSIGNED_F448; ctx->f[9].u = ld64(base, ea_); }
            { uint32_t ea_ = (R(1) + 104); ctx->f[4].u = ld64(base, ea_); }
            R(6) = gm_u8(R(4) + 58);
            FS(8, F(0) - F(9));
            gm_set_u32(R(1) + 108, R(6));
            FS(7, F(5) - F(9));
            { uint32_t ea_ = (R(1) + 112); ctx->f[3].u = ld64(base, ea_); }
            FS(6, F(4) - F(9));
            R(0) = gm_u8(R(5) + 58);
            gm_set_u32(R(1) + 116, R(0));
            FS(5, F(3) - F(9));
            { uint32_t ea_ = (R(1) + 104); ctx->f[2].u = ld64(base, ea_); }
            FS(8, F(8) * F(10));
            { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
            FS(7, F(7) * F(1));
            R(6) = gm_u8(R(4) + 59);
            R(0) = gm_u8(R(5) + 59);
            FS(4, F(2) - F(9));
            gm_set_u32(R(1) + 108, R(6));
            FS(3, F(0) - F(9));
            FS(6, F(6) * F(10));
            gm_set_u32(R(1) + 116, R(0));
            FS(5, F(5) * F(1));
            { uint32_t ea_ = (R(1) + 104); ctx->f[2].u = ld64(base, ea_); }
            FS(4, F(4) * F(10));
            { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
            FS(2, F(2) - F(9));
            FS(0, F(0) - F(9));
            FS(3, F(3) * F(1));
            FS(2, F(2) * F(10));
            FS(0, F(0) * F(1));
            FS(3, F(4) + F(3));
            FS(5, F(6) + F(5));
            FS(7, F(8) + F(7));
            FS(0, F(2) + F(0));
            ctx->f[4].u = fctiw_bits(F(5), 1);
            ctx->f[6].u = fctiw_bits(F(7), 1);
            ctx->f[3].u = fctiw_bits(F(3), 1);
            { uint32_t ea_ = (R(1) + 136); st64(base, ea_, ctx->f[4].u); }
            ctx->f[0].u = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (R(1) + 144); st64(base, ea_, ctx->f[6].u); }
            R(7) = gm_u32(R(1) + 140);
            { uint32_t ea_ = (R(1) + 128); st64(base, ea_, ctx->f[3].u); }
            R(0) = gm_u32(R(1) + 148);
            R(6) = gm_u32(R(1) + 132);
            { uint32_t ea_ = (R(1) + 120); st64(base, ea_, ctx->f[0].u); }
            gm_set_u8(R(1) + 8, R(0));
            R(0) = gm_u32(R(1) + 124);
            gm_set_u8(R(1) + 9, R(7));
            gm_set_u8(R(1) + 10, R(6));
            gm_set_u8(R(1) + 11, R(0));
            R(0) = gm_u32(R(1) + 8);
        } else {
            R(0) = gm_u32(R(5) + 56);
        }
    } else {
        R(0) = gm_u32(R(4) + 56);
    }
    gm_set_u32(R(1) + 16, R(0));
    LFS(0, F_0_F430);
    R(8) = gm_u8(R(1) + 16);
    R(7) = gm_u8(R(1) + 17);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(6) = gm_u8(R(1) + 18);
    R(0) = gm_u8(R(1) + 19);
    gm_set_u8(R(1) + 80, R(8));
    LFS(4, R(5) + 60);
    gm_set_u8(R(1) + 81, R(7));
    LFS(3, R(4) + 60);
    gm_set_u8(R(1) + 82, R(6));
    gm_set_u8(R(1) + 83, R(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F430);
    STFS(R(1) + 84, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 64);
    LFS(3, R(4) + 64);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(2, F(3) * F(2));
            FS(3, F(2) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    LFS(0, F_0_F430);
    STFS(R(1) + 88, 3);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + 68);
    LFS(3, R(4) + 68);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_F438);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FS(2, F(0) - F(1));
            FS(0, F(4) * F(1));
            FS(1, F(3) * F(2));
            FS(3, F(1) + F(0));
        } else {
            ctx->f[3].u = ctx->f[4].u;
        }
    }
    STFS(R(1) + 92, 3);
    R(4) = R(1) + 24;
    BL(0x802CB3D4u, hle_fn_802C9830);
    R(11) = R(1) + 176;
}

/* 0x802CB3F0: a leaf */
static void egg_cb3f0(GM_CTX) {
    R(3) = STR_80429B6C;
}

/* 0x802CB400: a leaf */
static void egg_cb400(GM_CTX) {
    R(3) = 2;
}

/* 0x802CB7B0: calls GXSetNumTexGens, GXSetTexCoordGen2, GXSetNumIndStages, GXSetNumTevStages,
 * GXSetTevSwapModeTable, GXSetTevOrder, GXSetTevKColorSel, GXSetTevKAlphaSel, GXSetTevColorIn,
 * GXSetTevColorOp, GXSetTevAlphaIn, GXSetTevAlphaOp, GXSetTevDirect, fn_802C3020; a 32-byte frame
 * */
static void egg_cb7b0(GM_CTX) {
    I2_FN(0x802CB7B0u);
    R(3) = 2;
    BL(0x802CB7D4u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x802CB7F0u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 4;
    R(6) = 30;
    R(7) = 0;
    R(8) = 125;
    BL(0x802CB80Cu, GXSetTexCoordGen2_801C47D0);
    R(3) = 0;
    BL(0x802CB814u, GXSetNumIndStages_801C8110);
    R(3) = 2;
    BL(0x802CB81Cu, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x802CB834u, GXSetTevSwapModeTable_801C8640);
    NV_R(30, GM_HA(D_802FD1EC));
    NV_R(29, GM_HA(D_802FD1E0));
    NV_R(30, D_802FD1EC);
    NV_R(28, 0);
    NV_R(29, D_802FD1E0);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        NV_R(31, 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 15);
        }
        R(3) = R(28);
        R(4) = R(28);
        R(5) = R(28);
        R(6) = 255;
        BL(0x802CB86Cu, GXSetTevOrder_801C8790);
        R(4) = gm_u32(R(30) + 0);
        R(3) = R(28);
        BL(0x802CB878u, GXSetTevKColorSel_801C8560);
        R(3) = R(28);
        R(4) = 0;
        BL(0x802CB884u, GXSetTevKAlphaSel_801C85B0);
        R(5) = gm_u32(R(29) + 0);
        R(3) = R(28);
        R(7) = R(31);
        R(4) = 14;
        R(6) = 8;
        BL(0x802CB89Cu, GXSetTevColorIn_801C82F0);
        R(3) = R(28);
        R(4) = 0;
        R(5) = 0;
        R(6) = 0;
        R(7) = 1;
        R(8) = 0;
        BL(0x802CB8B8u, GXSetTevColorOp_801C8370);
        R(3) = R(28);
        R(4) = 7;
        R(5) = 7;
        R(6) = 7;
        R(7) = 6;
        BL(0x802CB8D0u, GXSetTevAlphaIn_801C8330);
        R(3) = R(28);
        R(4) = 0;
        R(5) = 0;
        R(6) = 0;
        R(7) = 1;
        R(8) = 0;
        BL(0x802CB8ECu, GXSetTevAlphaOp_801C83D0);
        R(3) = R(28);
        BL(0x802CB8F4u, GXSetTevDirect_801C8130);
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 2);
        NV_R(30, R(30) + 4);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            break;
        }
    }
    R(3) = 2;
    BL(0x802CB910u, hle_fn_802C3020);
}

/* ================================================================== EGG::LightTexture */

/* 0x802CC480: calls fn_802C1F80, fn_802C2060, fn_802C20E0, fn_802C2250, GXSetNumTevStages,
 * GXSetTevSwapModeTable, GXSetTevDirect, GXSetTevOrder, GXSetTevSwapMode, GXSetTevColorIn,
 * GXSetTevAlphaIn, GXSetTevColorOp, GXSetTevAlphaOp; a 16-byte frame */
static void egg_cc480(GM_CTX) {
    I2_FN(0x802CC480u);
    R(3) = 1;
    BL(0x802CC494u, hle_fn_802C1F80);
    R(3) = 1;
    BL(0x802CC49Cu, hle_fn_802C2060);
    BL(0x802CC4A0u, hle_fn_802C20E0);
    R(3) = 0;
    R(4) = 14;
    BL(0x802CC4ACu, hle_fn_802C2250);
    R(3) = 1;
    BL(0x802CC4B4u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 0;
    BL(0x802CC4CCu, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    BL(0x802CC4D4u, GXSetTevDirect_801C8130);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x802CC4E8u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x802CC4F8u, GXSetTevSwapMode_801C8600);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 8;
    BL(0x802CC510u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 7;
    BL(0x802CC528u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x802CC544u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x802CC560u, GXSetTevAlphaOp_801C83D0);
}

/* 0x802CC570: calls fn_802D2FE0, mTexture_c::load, PSMTXIdentity, PSMTXScale, GXSetCurrentMtx,
 * GXLoadPosMtxImm, GXLoadTexMtxImm, GXBegin; a 96-byte frame */
static void egg_cc570(GM_CTX) {
    I2_FN(0x802CC570u);
    R(0) = 0x43300000u;
    NV_R(30, R(3));
    R(3) = 0;
    NV_R(28, R(4));
    gm_set_u32(R(1) + 56, R(0));
    gm_set_u32(R(1) + 64, R(0));
    BL(0x802CC5A8u, hle_fn_802D2FE0);
    NV_R(31, 0);
    gm_set_u16(R(30) + 120, R(31));
    NV_R(29, R(3));
    R(3) = R(30);
    R(0) = gm_u16(D_8042AEEC);
    R(4) = 0;
    R(0) = divw((int32_t)R(28), (int32_t)R(0));
    gm_set_u16(R(30) + 124, R(0));
    R(5) = R(0) & 0xFFFFu;
    R(0) = gm_u16(D_8042AEEC);
    R(6) = gm_u16(D_8042AEE8);
    R(0) = (int32_t)R(5) * (int32_t)R(0);
    R(0) = R(28) - R(0);
    R(0) = (int32_t)R(6) * (int32_t)R(0);
    gm_set_u16(R(30) + 122, R(0));
    R(0) = gm_u16(D_8042AEEA);
    R(0) = (int32_t)R(5) * (int32_t)R(0);
    gm_set_u16(R(30) + 124, R(0));
    BL(0x802CC5F4u, hle_load__10mTexture_cFUi);
    R(3) = R(1) + 8;
    BL(0x802CC5FCu, PSMTXIdentity_801C04D0);
    R(4) = gm_u16(D_8042AEE8);
    R(3) = R(1) + 8;
    R(0) = gm_u16(D_8042AEEA);
    gm_set_u32(R(1) + 60, R(4));
    { uint32_t ea_ = D_I2F_UNSIGNED_F488; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 68, R(0));
    { uint32_t ea_ = (R(1) + 56); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 64); ctx->f[0].u = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    LFS(3, F_1_F464);
    FS(2, F(0) - F(2));
    BL(0x802CC62Cu, PSMTXScale_801C0C60);
    R(0) = gm_u16(R(30) + 122);
    R(3) = 0;
    gm_set_u32(R(1) + 60, R(0));
    { uint32_t ea_ = D_I2F_UNSIGNED_F488; ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 56); ctx->f[0].u = ld64(base, ea_); }
    R(4) = gm_u16(D_8042AEEA);
    FS(0, F(0) - F(1));
    R(0) = gm_u16(D_8042AEE2);
    { uint32_t ea_ = D_I2F_SIGNED_F498; ctx->f[1].u = ld64(base, ea_); }
    STFS(R(1) + 20, 0);
    R(5) = gm_u16(R(30) + 124);
    R(4) = R(5) + R(4);
    R(0) = R(0) - R(4);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 68, R(0));
    { uint32_t ea_ = (R(1) + 64); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    STFS(R(1) + 36, 0);
    BL(0x802CC678u, GXSetCurrentMtx_801C9A60);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x802CC684u, GXLoadPosMtxImm_801C9940);
    R(3) = R(1) + 8;
    R(4) = 30;
    R(5) = 1;
    BL(0x802CC694u, GXLoadTexMtxImm_801C9A80);
    R(3) = 128;
    R(4) = 0;
    R(5) = 4;
    BL(0x802CC6A4u, GXBegin_801C5570);
    R(5) = GM_HA(D_CC008000);
    R(4) = 1;
    gm_set_u8(D_CC008000, R(31));
    R(3) = 2;
    LFS(0, F_0_F460);
    R(0) = 3;
    STFS(D_CC008000, 0);
    LFS(0, F_1_F464);
    STFS(D_CC008000, 0);
    gm_set_u8(D_CC008000, R(4));
    LFS(0, F_0_F460);
    STFS(D_CC008000, 0);
    LFS(0, F_0_F460);
    STFS(D_CC008000, 0);
    gm_set_u8(D_CC008000, R(3));
    R(3) = R(29) & 0xFFu;
    LFS(0, F_1_F464);
    STFS(D_CC008000, 0);
    LFS(0, F_0_F460);
    STFS(D_CC008000, 0);
    gm_set_u8(D_CC008000, R(0));
    LFS(0, F_1_F464);
    STFS(D_CC008000, 0);
    LFS(0, F_1_F464);
    STFS(D_CC008000, 0);
    BL(0x802CC70Cu, hle_fn_802D2FE0);
}

/* 0x802CCCB0: calls strncpy; a 16-byte frame */
static void egg_cccb0(GM_CTX) {
    I2_FN(0x802CCCB0u);
    R(5) = 32;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 55);
    gm_set_u8(R(4) + 52, R(0));
    R(0) = gm_u8(R(3) + 52);
    R(3) = R(4) + 20;
    gm_set_u16(R(4) + 16, R(0));
    R(4) = R(30) + 84;
    BL(0x802CCCECu, strncpy_802E19F8);
    R(6) = R(31) + 72;
    R(7) = 0;
    R(5) = 0;
    for (;;) {
        R(0) = gm_u8(R(30) + 52);
        if (CMPS(R(7), R(0)) < 0) {
            GM_LOOP();
            gm_set_u8(R(6) + 5, R(5));
            R(0) = R(7) & 0xFFFFu;
            R(3) = gm_u32(R(30) + 72);
            R(0) = gm_u8(R(3) + R(0));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(6) + 5);
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(6) + 5, R(0));
            }
            R(4) = gm_u32(R(30) + 68);
            R(3) = rotl32(R(7), 2) & 0x3FFFCu;
            R(0) = R(7) & 0xFFFFu;
            R(7) = R(7) + 1;
            LFS(0, R(4) + R(3));
            STFS(R(6) + 0, 0);
            R(3) = gm_u32(R(30) + 76);
            R(0) = gm_u8(R(3) + R(0));
            gm_set_u8(R(6) + 4, R(0));
            R(6) = R(6) + 8;
        } else {
            break;
        }
    }
    R(3) = 0;
    gm_set_u8(R(31) + 18, R(3));
    R(0) = gm_u8(R(30) + 54);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) | 0x1u;
        gm_set_u8(R(31) + 18, R(0));
    }
    R(0) = gm_u8(R(30) + 53);
    gm_set_u8(R(31) + 19, R(0));
    LFS(0, R(30) + 80);
    STFS(R(31) + 60, 0);
}

/* 0x802CCDA0: a leaf */
static void egg_ccda0(GM_CTX) {
    R(3) = gm_u8(R(3) + 52);
    R(0) = R(3) - 1;
    R(3) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(3) = R(3) + 80;
}

/* 0x802CCDC0: a leaf */
static void egg_ccdc0(GM_CTX) {

}

/* 0x802CCDE0: calls fn_802CCCB0 */
static void egg_ccde0(GM_CTX) {
    R(3) = R(3) - 44;
    hle_fn_802CCCB0(ctx, base);
}

/* 0x802CCDF0: calls fn_802CCDA0 */
static void egg_ccdf0(GM_CTX) {
    R(3) = R(3) - 44;
    hle_fn_802CCDA0(ctx, base);
}

/* 0x802CCE00: calls fn_802CBD90 */
static void egg_cce00(GM_CTX) {
    R(3) = R(3) - 44;
    hle_fn_802CBD90(ctx, base);
}

/* ================================================================== EGG::LightTextureManager */

/* 0x802CD9F0: calls fn_802CDB70; a 32-byte frame */
static void egg_cd9f0(GM_CTX) {
    I2_FN(0x802CD9F0u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(29, R(4) + 32);
    NV_R(30, 0);
    NV_R(28, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u16(R(26) + 6);
        if (CMPS(R(28), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(26) + 8);
            R(4) = R(29);
            R(3) = gm_u32(R(3) + R(31));
            R(3) = R(3) + 44;
            BL(0x802CDA34u, hle_fn_802CDB70);
            R(3) = gm_u32(R(27) + 4);
            NV_R(30, R(30) + 1);
            R(0) = gm_u32(R(29) + 4);
            NV_R(31, R(31) + 4);
            NV_R(28, R(28) + 1);
            R(0) = R(3) + R(0);
            gm_set_u32(R(27) + 4, R(0));
            R(0) = gm_u32(R(29) + 4);
            NV_R(29, R(29) + R(0));
        } else {
            gm_set_u16(R(27) + 16, R(30));
            R(11) = R(1) + 32;
            return;
        }
    }
}

/* 0x802CDB40: a leaf */
static void egg_cdb40(GM_CTX) {
    R(3) = 32;
}

/* 0x802CDB50: a leaf */
static void egg_cdb50(GM_CTX) {

}

/* 0x802CDB70: calls fn_802CB400, fn_802CB3F0; virtual calls; a 112-byte frame */
static void egg_cdb70(GM_CTX) {
    I2_FN(0x802CDB70u);
    R(6) = 0;
    NV_R(30, R(4));
    NV_R(28, R(3));
    gm_set_u32(R(1) + 16, R(6));
    R(5) = gm_u8(R(1) + 16);
    R(3) = gm_u16(R(1) + 17);
    R(0) = gm_u8(R(1) + 19);
    gm_set_u32(R(1) + 8, R(6));
    gm_set_u32(R(1) + 12, R(6));
    gm_set_u32(R(1) + 20, R(6));
    gm_set_u32(R(4) + 0, R(6));
    gm_set_u32(R(4) + 4, R(6));
    gm_set_u8(R(4) + 8, R(5));
    gm_set_u16(R(4) + 9, R(3));
    gm_set_u8(R(4) + 11, R(0));
    gm_set_u32(R(4) + 12, R(6));
    BL(0x802CDBD0u, hle_fn_802CB400);
    gm_set_u8(R(30) + 8, R(3));
    R(3) = R(28);
    R(12) = gm_u32(R(28) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x802CDBE8u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(30) + 4, R(3));
    NV_R(31, R(30));
    NV_R(29, 0);
    for (;;) {
        BL(0x802CDBF8u, hle_fn_802CB3F0);
        R(0) = gm_u8(R(3) + R(29));
        NV_R(29, R(29) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        gm_set_u8(R(31) + 0, R(0));
        NV_R(31, R(31) + 1);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            break;
        }
    }
    R(10) = 0;
    gm_set_u32(R(1) + 24, R(10));
    R(3) = R(28);
    R(4) = R(30);
    gm_set_u32(R(1) + 60, R(10));
    R(9) = gm_u16(R(1) + 24);
    gm_set_u32(R(1) + 68, R(10));
    R(8) = gm_u8(R(1) + 26);
    R(7) = gm_u8(R(1) + 27);
    R(6) = gm_u8(R(1) + 60);
    R(5) = gm_u16(R(1) + 61);
    R(0) = gm_u8(R(1) + 63);
    LFS(0, R(1) + 68);
    gm_set_u16(R(30) + 16, R(9));
    gm_set_u8(R(30) + 18, R(8));
    gm_set_u8(R(30) + 19, R(7));
    gm_set_u32(R(30) + 20, R(10));
    gm_set_u32(R(30) + 24, R(10));
    gm_set_u32(R(30) + 28, R(10));
    gm_set_u32(R(30) + 32, R(10));
    gm_set_u32(R(30) + 36, R(10));
    gm_set_u32(R(30) + 40, R(10));
    gm_set_u32(R(30) + 44, R(10));
    gm_set_u32(R(30) + 48, R(10));
    gm_set_u8(R(30) + 52, R(6));
    gm_set_u16(R(30) + 53, R(5));
    gm_set_u8(R(30) + 55, R(0));
    gm_set_u32(R(30) + 56, R(10));
    STFS(R(30) + 60, 0);
    gm_set_u32(R(30) + 64, R(10));
    gm_set_u32(R(30) + 68, R(10));
    gm_set_u32(R(30) + 72, R(10));
    gm_set_u32(R(30) + 76, R(10));
    R(12) = gm_u32(R(28) + 0);
    gm_set_u32(R(1) + 28, R(10));
    R(12) = gm_u32(R(12) + 12);
    gm_set_u32(R(1) + 32, R(10));
    gm_set_u32(R(1) + 36, R(10));
    gm_set_u32(R(1) + 40, R(10));
    gm_set_u32(R(1) + 44, R(10));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(10));
    gm_set_u32(R(1) + 56, R(10));
    gm_set_u32(R(1) + 64, R(10));
    gm_set_u32(R(1) + 72, R(10));
    gm_set_u32(R(1) + 76, R(10));
    gm_set_u32(R(1) + 80, R(10));
    gm_set_u32(R(1) + 84, R(10));
    ctx->ctr = R(12);
    ctx->lr = 0x802CDCD8u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* ================================================================== EGG::ModelEx */

/* 0x802CE6F0: a leaf */
static void egg_ce6f0(GM_CTX) {
    R(0) = R(3) & 0x8u;
    CR0(ctx, R(0));
    R(5) = 1;
    R(6) = 1;
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) | 0x10u;
            R(6) = 0;
        }
        R(0) = R(3) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) | 0x8u;
        }
    } else {
        R(5) = R(5) | 0x18u;
        R(6) = 0;
    }
    if (CMPS(R(4), 0) != 0) {
        gm_set_u8(R(4) + 0, R(6));
    }
    R(3) = R(5);
}

/* 0x802CE840: a leaf */
static void egg_ce840(GM_CTX) {

}

/* 0x802CEAF0: a leaf; a 80-byte frame */
static void egg_ceaf0(GM_CTX) {
    GM_FN(0x802CEAF0u); GM_NV_KEEP;
    R(7) = 0x43300000u;
    R(0) = gm_u8(R(4) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u32(R(1) + 28, R(0));
    R(6) = gm_u8(R(4) + 1);
    gm_set_u32(R(1) + 24, R(7));
    { uint32_t ea_ = D_I2F_UNSIGNED_F4C8; ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
    R(5) = gm_u8(R(4) + 2);
    FS(2, F(0) - F(3));
    gm_set_u32(R(1) + 28, R(5));
    R(0) = gm_u8(R(4) + 3);
    { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
    FS(5, F(2) * F(1));
    gm_set_u32(R(1) + 32, R(7));
    FS(0, F(0) - F(3));
    gm_set_u32(R(1) + 36, R(6));
    { uint32_t ea_ = (R(1) + 32); ctx->f[2].u = ld64(base, ea_); }
    FS(4, F(0) * F(1));
    STFS(R(1) + 8, 5);
    FS(2, F(2) - F(3));
    gm_set_u32(R(1) + 36, R(0));
    { uint32_t ea_ = (R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(2) * F(1));
    STFS(R(1) + 16, 4);
    FS(0, F(0) - F(3));
    STFS(R(1) + 12, 2);
    FS(3, F(0) * F(1));
    STFS(R(1) + 20, 3);
    if (CR_BIT(ctx, 2)) {
        ctx->f[0].u = fctiw_bits(F(5), 1);
        ctx->f[2].u = fctiw_bits(F(2), 1);
        { uint32_t ea_ = (R(1) + 64); st64(base, ea_, ctx->f[0].u); }
        ctx->f[1].u = fctiw_bits(F(4), 1);
        ctx->f[0].u = fctiw_bits(F(3), 1);
        { uint32_t ea_ = (R(1) + 56); st64(base, ea_, ctx->f[2].u); }
        R(6) = gm_u32(R(1) + 68);
        { uint32_t ea_ = (R(1) + 48); st64(base, ea_, ctx->f[1].u); }
        R(5) = gm_u32(R(1) + 60);
        { uint32_t ea_ = (R(1) + 40); st64(base, ea_, ctx->f[0].u); }
        R(4) = gm_u32(R(1) + 52);
        R(0) = gm_u32(R(1) + 44);
        gm_set_u8(R(3) + 0, R(6));
        gm_set_u8(R(3) + 1, R(5));
        gm_set_u8(R(3) + 2, R(4));
        gm_set_u8(R(3) + 3, R(0));
    } else {
        LFS(0, F_255);
        cr_fcmp(ctx, 0, F(5), F(0));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[5].u = ctx->f[0].u;
        }
        ctx->f[2].u = fctiw_bits(F(5), 1);
        LFS(1, R(1) + 12);
        LFS(0, F_255);
        { uint32_t ea_ = (R(1) + 40); st64(base, ea_, ctx->f[2].u); }
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = gm_u32(R(1) + 44);
        gm_set_u8(R(3) + 0, R(0));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
        ctx->f[2].u = fctiw_bits(F(1), 1);
        LFS(1, R(1) + 16);
        LFS(0, F_255);
        { uint32_t ea_ = (R(1) + 48); st64(base, ea_, ctx->f[2].u); }
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = gm_u32(R(1) + 52);
        gm_set_u8(R(3) + 1, R(0));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
        ctx->f[2].u = fctiw_bits(F(1), 1);
        LFS(1, R(1) + 20);
        LFS(0, F_255);
        { uint32_t ea_ = (R(1) + 56); st64(base, ea_, ctx->f[2].u); }
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = gm_u32(R(1) + 60);
        gm_set_u8(R(3) + 2, R(0));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[1].u = ctx->f[0].u;
        }
        ctx->f[0].u = fctiw_bits(F(1), 1);
        { uint32_t ea_ = (R(1) + 64); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 68);
        gm_set_u8(R(3) + 3, R(0));
    }
}

/* 0x802CF760: calls fn_802CEAF0, fn_802CE940, GXSetNumTexGens, GXSetTexCoordGen2, fn_802CE9B0,
 * GXSetTevSwapModeTable, GXSetTevDirect, GXSetTevSwapMode, GXSetTevOrder, GXSetTevKColorSel,
 * GXSetTevKAlphaSel, GXSetTevKColor, GXSetTevColorIn, GXSetTevColorOp, GXSetTevAlphaIn,
 * GXSetTevAlphaOp, GXSetNumTevStages, fn_802CE9C0; virtual calls; a 32-byte frame */
static void egg_cf760(GM_CTX) {
    I2_FN(0x802CF760u);
    NV_R(28, R(3));
    R(4) = gm_u32(R(3) + 12);
    R(12) = gm_u32(R(3) + 40);
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) |R(4);
    R(12) = gm_u32(R(12) + 20);
    NV_R(29, rotl32(R(0), 1) & 0x1u);
    ctx->ctr = R(12);
    ctx->lr = 0x802CF7A0u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, R(28) + 52);
    R(3) = R(1) + 12;
    R(4) = R(28) + 48;
    R(5) = 0;
    BL(0x802CF7B4u, hle_fn_802CEAF0);
    R(3) = R(28);
    BL(0x802CF7BCu, hle_fn_802CE940);
    R(3) = 2;
    BL(0x802CF7C4u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x802CF7E0u, GXSetTexCoordGen2_801C47D0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x802CF7FCu, GXSetTexCoordGen2_801C47D0);
    R(3) = R(28);
    BL(0x802CF804u, hle_fn_802CE9B0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x802CF81Cu, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    BL(0x802CF824u, GXSetTevDirect_801C8130);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x802CF834u, GXSetTevSwapMode_801C8600);
    R(3) = 1;
    BL(0x802CF83Cu, GXSetTevDirect_801C8130);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    BL(0x802CF84Cu, GXSetTevSwapMode_801C8600);
    R(0) = gm_u32(R(28) + 44);
    if (CMPS(R(0), 0) != 0) {
        NV_R(30, 0);
    } else {
        NV_R(30, gm_u8(R(28) + 444));
    }
    NV_R(31, gm_u32(R(1) + 12));
    R(3) = 0;
    R(5) = gm_u32(R(28) + 8);
    R(4) = 0;
    R(6) = 255;
    BL(0x802CF87Cu, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 12;
    BL(0x802CF888u, GXSetTevKColorSel_801C8560);
    R(3) = 0;
    R(4) = 28;
    BL(0x802CF894u, GXSetTevKAlphaSel_801C85B0);
    gm_set_u32(R(1) + 8, R(31));
    R(4) = R(1) + 8;
    R(3) = 0;
    BL(0x802CF8A4u, GXSetTevKColor_801C8500);
    R(3) = 0;
    R(4) = 14;
    R(5) = 15;
    R(6) = 15;
    R(7) = 8;
    BL(0x802CF8BCu, GXSetTevColorIn_801C82F0);
    R(6) = R(30);
    R(3) = 0;
    R(4) = 1;
    R(5) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x802CF8D8u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 6;
    R(5) = 7;
    R(6) = 7;
    R(7) = 4;
    BL(0x802CF8F0u, GXSetTevAlphaIn_801C8330);
    R(6) = R(30);
    R(3) = 0;
    R(4) = 1;
    R(5) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x802CF90Cu, GXSetTevAlphaOp_801C83D0);
    R(0) = gm_u32(R(28) + 44);
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(29), 0) == 0) {
            R(3) = 1;
            BL(0x802CF9C4u, GXSetNumTevStages_801C88F0);
            R(0) = 10;
            gm_set_u32(R(28) + 0, R(0));
        } else {
            R(3) = 2;
            BL(0x802CF934u, GXSetNumTevStages_801C88F0);
            R(5) = gm_u32(R(28) + 16);
            R(3) = 1;
            R(4) = 1;
            R(6) = 255;
            BL(0x802CF948u, GXSetTevOrder_801C8790);
            R(3) = 1;
            R(4) = 15;
            R(5) = 8;
            R(6) = 0;
            R(7) = 15;
            BL(0x802CF960u, GXSetTevColorIn_801C82F0);
            R(3) = 1;
            R(4) = 0;
            R(5) = 0;
            R(6) = 0;
            R(7) = 1;
            R(8) = 0;
            BL(0x802CF97Cu, GXSetTevColorOp_801C8370);
            R(3) = 1;
            R(4) = 7;
            R(5) = 4;
            R(6) = 0;
            R(7) = 7;
            BL(0x802CF994u, GXSetTevAlphaIn_801C8330);
            R(3) = 1;
            R(4) = 0;
            R(5) = 0;
            R(6) = 0;
            R(7) = 1;
            R(8) = 0;
            BL(0x802CF9B0u, GXSetTevAlphaOp_801C83D0);
            R(0) = 0;
            gm_set_u32(R(28) + 0, R(0));
        }
    } else {
        if (CMPS(R(0), 1) == 0) {
            if (CMPS(R(29), 0) == 0) {
                R(3) = 2;
                BL(0x802CFAF0u, GXSetNumTevStages_801C88F0);
                NV_R(30, gm_u8(R(28) + 444));
                R(3) = 1;
                R(5) = gm_u32(R(28) + 8);
                R(4) = 0;
                R(6) = 255;
                BL(0x802CFB08u, GXSetTevOrder_801C8790);
                R(3) = 1;
                R(4) = 15;
                R(5) = 0;
                R(6) = 9;
                R(7) = 15;
                BL(0x802CFB20u, GXSetTevColorIn_801C82F0);
                R(6) = R(30);
                R(3) = 1;
                R(4) = 0;
                R(5) = 0;
                R(7) = 1;
                R(8) = 0;
                BL(0x802CFB3Cu, GXSetTevColorOp_801C8370);
                R(3) = 1;
                R(4) = 7;
                R(5) = 7;
                R(6) = 7;
                R(7) = 7;
                BL(0x802CFB54u, GXSetTevAlphaIn_801C8330);
                R(3) = 1;
                R(4) = 0;
                R(5) = 0;
                R(6) = 0;
                R(7) = 1;
                R(8) = 0;
                BL(0x802CFB70u, GXSetTevAlphaOp_801C83D0);
                R(0) = 10;
                gm_set_u32(R(28) + 0, R(0));
            } else {
                R(3) = 3;
                BL(0x802CF9E0u, GXSetNumTevStages_801C88F0);
                NV_R(30, gm_u8(R(28) + 444));
                R(3) = 1;
                R(5) = gm_u32(R(28) + 8);
                R(4) = 0;
                R(6) = 255;
                BL(0x802CF9F8u, GXSetTevOrder_801C8790);
                R(3) = 1;
                R(4) = 15;
                R(5) = 0;
                R(6) = 9;
                R(7) = 15;
                BL(0x802CFA10u, GXSetTevColorIn_801C82F0);
                R(6) = R(30);
                R(3) = 1;
                R(4) = 0;
                R(5) = 0;
                R(7) = 1;
                R(8) = 0;
                BL(0x802CFA2Cu, GXSetTevColorOp_801C8370);
                R(3) = 1;
                R(4) = 7;
                R(5) = 7;
                R(6) = 7;
                R(7) = 7;
                BL(0x802CFA44u, GXSetTevAlphaIn_801C8330);
                R(3) = 1;
                R(4) = 0;
                R(5) = 0;
                R(6) = 0;
                R(7) = 1;
                R(8) = 0;
                BL(0x802CFA60u, GXSetTevAlphaOp_801C83D0);
                R(5) = gm_u32(R(28) + 16);
                R(3) = 2;
                R(4) = 1;
                R(6) = 255;
                BL(0x802CFA74u, GXSetTevOrder_801C8790);
                R(3) = 2;
                R(4) = 15;
                R(5) = 8;
                R(6) = 0;
                R(7) = 15;
                BL(0x802CFA8Cu, GXSetTevColorIn_801C82F0);
                R(3) = 2;
                R(4) = 0;
                R(5) = 0;
                R(6) = 0;
                R(7) = 1;
                R(8) = 0;
                BL(0x802CFAA8u, GXSetTevColorOp_801C8370);
                R(3) = 2;
                R(4) = 7;
                R(5) = 4;
                R(6) = 0;
                R(7) = 7;
                BL(0x802CFAC0u, GXSetTevAlphaIn_801C8330);
                R(3) = 2;
                R(4) = 0;
                R(5) = 0;
                R(6) = 0;
                R(7) = 1;
                R(8) = 0;
                BL(0x802CFADCu, GXSetTevAlphaOp_801C83D0);
                R(0) = 0;
                gm_set_u32(R(28) + 0, R(0));
            }
        }
    }
    R(3) = R(28);
    BL(0x802CFB80u, hle_fn_802CE9C0);
}

/* ================================================================== EGG::Screen */

/* 0x802D0AA0 EGG::Screen::__dt: calls __dl__FPv; a 16-byte frame */
static void egg_EGG_Screen___dt(GM_CTX) {
    I2_FN(0x802D0AA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802D0AC8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802D0D90: calls fn_802C6A30, fn_802D1250; a 64-byte frame */
static void egg_d0d90(GM_CTX) {
    I2_FN(0x802D0D90u);
    R(6) = R(5);
    R(5) = R(1) + 8;
    ctx->f[31].u = ctx->f[2].u;
    LFS(2, F_100000);
    ctx->f[30].u = ctx->f[1].u;
    LFS(1, F_10);
    NV_R(31, R(4));
    R(4) = 1;
    NV_R(30, R(3));
    STFS(R(1) + 8, 3);
    STFS(R(1) + 12, 4);
    BL(0x802D0DE4u, hle_fn_802C6A30);
    LFS(0, F_0_F574);
    R(3) = GM_HA(VT_EGG_SCREEN);
    R(3) = VT_EGG_SCREEN;
    R(0) = 0;
    gm_set_u32(R(30) + 56, R(3));
    R(3) = R(30);
    R(4) = R(31);
    gm_set_u32(R(30) + 60, R(0));
    STFS(R(30) + 64, 30);
    STFS(R(30) + 68, 31);
    STFS(R(30) + 72, 0);
    STFS(R(30) + 76, 0);
    STFS(R(30) + 80, 0);
    STFS(R(30) + 84, 0);
    BL(0x802D0E20u, hle_fn_802D1250);
    R(3) = R(30);
}

/* 0x802D1280: a leaf */
static void egg_d1280(GM_CTX) {
    LFS(0, D_8042AF18);
    R(7) = D_8042AF18;
    STFS(R(3) + 0, 0);
    R(3) = D_8042AF20;
    LFS(0, R(7) + 4);
    STFS(R(4) + 0, 0);
    LFS(0, D_8042AF20);
    STFS(R(5) + 0, 0);
    LFS(0, R(3) + 4);
    STFS(R(6) + 0, 0);
}

/* 0x802D12B0: a leaf */
static void egg_d12b0(GM_CTX) {
    R(4) = gm_u16(R(3) + 52);
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) | 0x1u;
        gm_set_u16(R(3) + 52, R(0));
    }
    R(0) = gm_u16(R(3) + 52);
    R(0) = R(0) | 0x8u;
    gm_set_u16(R(3) + 52, R(0));
}

/* 0x802D1850: calls PSMTXScale; a 64-byte frame */
static void egg_d1850(GM_CTX) {
    I2_FN(0x802D1850u);
    ctx->f[0].u = ctx->f[3].u;
    LFS(3, F_1_F570);
    ctx->f[31].u = ctx->f[4].u;
    ctx->f[30].u = ctx->f[2].u;
    ctx->f[2].u = ctx->f[31].u;
    ctx->f[29].u = ctx->f[1].u;
    ctx->f[1].u = ctx->f[0].u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x802D18A8u, PSMTXScale_801C0C60);
    STFS(R(31) + 12, 29);
    R(0) = gm_u32(R(30) + 4);
    if (CMPS(R(0), 0) == 0) {
        FS(30, F(30) - F(31));
    }
    LFS(0, F_0_F574);
    STFS(R(31) + 28, 30);
    STFS(R(31) + 44, 0);
}

/* 0x802D1900: calls fn_802D0D90, fn_802D12B0, EGG::Screen::SetProjectionGX, fn_802D1850,
 * fn_802C1D10; a 224-byte frame */
static void egg_d1900(GM_CTX) {
    I2_FN(0x802D1900u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(29) + 64);
        R(3) = R(1) + 64;
        LFS(2, R(29) + 68);
        R(5) = 1;
        LFS(3, R(29) + 8);
        LFS(4, R(29) + 12);
        R(4) = gm_u32(R(29) + 60);
        BL(0x802D194Cu, hle_fn_802D0D90);
        R(0) = gm_u16(R(29) + 52);
        R(0) = R(0) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(1) + 64;
            BL(0x802D1960u, hle_fn_802D12B0);
        }
        R(4) = gm_u16(R(1) + 116);
        R(0) = 0;
        LFS(1, F_0_F574);
        R(3) = R(1) + 64;
        LFS(0, F_1_F570);
        R(4) = R(4) | 0x40u;
        STFS(R(1) + 88, 1);
        STFS(R(1) + 92, 0);
        gm_set_u16(R(1) + 116, R(4));
        gm_set_u32(R(1) + 64, R(0));
        BL(0x802D198Cu, hle_SetProjectionGX__Q23EGG6ScreenCFv);
        LFS(1, F_0_F574);
        R(3) = R(1) + 64;
        LFS(3, R(29) + 8);
        R(4) = R(1) + 16;
        ctx->f[2].u = ctx->f[1].u;
        LFS(4, R(29) + 12);
        BL(0x802D19A8u, hle_fn_802D1850);
        R(0) = gm_u32(R(31) + 0);
        R(7) = R(1) + 8;
        gm_set_u32(R(1) + 8, R(0));
        R(6) = rotl32(R(30), 30) & 0x1u;
        R(5) = rotl32(R(30), 31) & 0x1u;
        R(3) = R(1) + 16;
        R(4) = R(30) & 0x1u;
        R(8) = 1;
        BL(0x802D19CCu, hle_fn_802C1D10);
    }
}

/* ================================================================== EGG::TextureBuffer */

/* 0x802D37B0: calls mTexture_c::__dt, __dl__FPv; a 16-byte frame */
static void egg_d37b0(GM_CTX) {
    I2_FN(0x802D37B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x802D37E0u, hle___dt__10mTexture_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802D37F0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802D38A0: calls hle_fn_8026DDB0, hle_fn_8026F6E0, hle_fn_80269040, __dl__FPv; a 16-byte frame */
static void egg_d38a0(GM_CTX) {
    I2_FN(0x802D38A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 884;
        BL(0x802D38D0u, hle_fn_8026DDB0);
        R(3) = R(30) + 408;
        R(4) = -1;
        BL(0x802D38DCu, hle_fn_8026F6E0);
        R(3) = R(30) + 12;
        R(4) = -1;
        BL(0x802D38E8u, hle_fn_80269040);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802D38F8u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802D3B50: calls hle_fn_8026F770, hle_fn_8027A3A0, hle_fn_8026FC50, hle_fn_8026FD00, fn_80277CF0, fn_80277E40,
 * fn_80277AB0; a 32-byte frame */
static void egg_d3b50(GM_CTX) {
    I2_FN(0x802D3B50u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(27, R(3));
    NV_R(28, R(5));
    if (CR_BIT(ctx, 2)) {
        NV_R(28, gm_u32(R(3) + 1224));
    }
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(0) = R(3) + 408;
        gm_set_u32(R(3) + 8, R(0));
        R(3) = R(0);
        BL(0x802D3B9Cu, hle_fn_8026F770);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            NV_R(31, gm_u32(R(27) + 700));
            R(0) = 1;
            gm_set_u8(R(27) + 4, R(0));
            R(3) = R(28);
            R(4) = R(31);
            R(5) = 0;
            R(6) = 0;
            BL(0x802D3BC4u, hle_fn_8027A3A0);
            R(4) = R(3);
            R(5) = R(31);
            R(3) = R(27) + 408;
            BL(0x802D3BD4u, hle_fn_8026FC50);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(27) + 6);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(31, gm_u32(R(27) + 692));
                    R(3) = R(28);
                    R(5) = 0;
                    R(6) = 0;
                    R(4) = R(31);
                    BL(0x802D3C10u, hle_fn_8027A3A0);
                    R(4) = R(3);
                    R(5) = R(31);
                    R(3) = R(27) + 408;
                    BL(0x802D3C20u, hle_fn_8026FD00);
                }
                R(3) = gm_u32(R(27) + 1220);
                R(4) = R(27) + 408;
                BL(0x802D3C2Cu, hle_fn_80277CF0);
                NV_R(31, R(3));
                R(3) = R(28);
                R(4) = R(31);
                R(5) = 0;
                R(6) = 0;
                BL(0x802D3C44u, hle_fn_8027A3A0);
                NV_R(30, R(3));
                R(3) = gm_u32(R(27) + 1220);
                R(4) = R(27) + 408;
                BL(0x802D3C54u, hle_fn_80277E40);
                R(0) = gm_u32(R(27) + 1232);
                R(5) = 0;
                R(6) = 0;
                NV_R(29, (int32_t)R(0) * (int32_t)R(3));
                R(3) = R(28);
                R(4) = R(29);
                BL(0x802D3C70u, hle_fn_8027A3A0);
                R(7) = R(3);
                R(3) = gm_u32(R(27) + 1220);
                R(5) = R(30);
                R(6) = R(31);
                R(8) = R(29);
                R(4) = R(27) + 408;
                BL(0x802D3C8Cu, hle_fn_80277AB0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 2;
                    R(0) = 0;
                    gm_set_u32(R(27) + 1228, R(3));
                    R(3) = gm_u32(R(27) + 1220);
                    gm_set_u8(R(27) + 4, R(0));
                } else {
                    R(0) = 0;
                    gm_set_u8(R(27) + 4, R(0));
                    R(3) = 0;
                }
            } else {
                R(0) = 0;
                gm_set_u8(R(27) + 4, R(0));
                R(3) = 0;
            }
        }
    } else {
        R(3) = gm_u32(R(3) + 1220);
    }
    R(11) = R(1) + 32;
}

/* 0x802D3CE0: calls hle_fn_8026DE10, fn_80277CF0, hle_fn_8027A3A0, fn_80277E40, fn_80277AB0; a 32-byte
 * frame */
static void egg_d3ce0(GM_CTX) {
    I2_FN(0x802D3CE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(27, R(3));
    NV_R(28, R(5));
    if (CR_BIT(ctx, 2)) {
        NV_R(28, gm_u32(R(3) + 1224));
    }
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(0) = R(3) + 884;
        gm_set_u32(R(3) + 8, R(0));
        R(3) = R(0);
        BL(0x802D3D2Cu, hle_fn_8026DE10);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            R(0) = 1;
            gm_set_u8(R(27) + 4, R(0));
            R(3) = gm_u32(R(27) + 1220);
            R(4) = R(27) + 884;
            BL(0x802D3D48u, hle_fn_80277CF0);
            NV_R(31, R(3));
            R(3) = R(28);
            R(4) = R(31);
            R(5) = 0;
            R(6) = 0;
            BL(0x802D3D60u, hle_fn_8027A3A0);
            NV_R(30, R(3));
            R(3) = gm_u32(R(27) + 1220);
            R(4) = R(27) + 884;
            BL(0x802D3D70u, hle_fn_80277E40);
            R(0) = gm_u32(R(27) + 1232);
            R(5) = 0;
            R(6) = 0;
            NV_R(29, (int32_t)R(0) * (int32_t)R(3));
            R(3) = R(28);
            R(4) = R(29);
            BL(0x802D3D8Cu, hle_fn_8027A3A0);
            R(7) = R(3);
            R(3) = gm_u32(R(27) + 1220);
            R(5) = R(30);
            R(6) = R(31);
            R(8) = R(29);
            R(4) = R(27) + 884;
            BL(0x802D3DA8u, hle_fn_80277AB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 4;
                R(0) = 0;
                gm_set_u32(R(27) + 1228, R(3));
                R(3) = gm_u32(R(27) + 1220);
                gm_set_u8(R(27) + 4, R(0));
            } else {
                R(0) = 0;
                gm_set_u8(R(27) + 4, R(0));
                R(3) = 0;
            }
        }
    } else {
        R(3) = gm_u32(R(3) + 1220);
    }
    R(11) = R(1) + 32;
}

/* 0x802D3E00: calls hle_fn_80269220, hle_fn_8026F930, hle_fn_8026DE90, hle_fn_80277BC0; a 16-byte frame */
static void egg_d3e00(GM_CTX) {
    I2_FN(0x802D3E00u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 1228);
        R(0) = R(4) - 3;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(3) = R(3) + 884;
            BL(0x802D3E64u, hle_fn_8026DE90);
        } else {
            if (CMPS(R(4), 1) == 0) {
                R(3) = R(3) + 12;
                BL(0x802D3E4Cu, hle_fn_80269220);
            } else {
                if (CMPS(R(4), 2) == 0) {
                    R(3) = R(3) + 408;
                    BL(0x802D3E58u, hle_fn_8026F930);
                }
            }
        }
        R(3) = gm_u32(R(31) + 1220);
        BL(0x802D3E6Cu, hle_fn_80277BC0);
        R(0) = 0;
        gm_set_u32(R(31) + 1228, R(0));
        gm_set_u32(R(31) + 8, R(0));
    }
}

/* 0x802D3F60: calls fn_80277A90, fn_80279B70; a 32-byte frame */
static void egg_d3f60(GM_CTX) {
    I2_FN(0x802D3F60u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(7) = gm_u32(R(3) + 1228);
    R(0) = R(7) - 2;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(5), 0) == 0) {
            NV_R(30, gm_u32(R(3) + 1224));
        }
        R(0) = gm_u8(R(3) + 4);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(3) + 1220);
            BL(0x802D3FCCu, hle_fn_80277A90);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(28) + 5, R(0));
                R(3) = gm_u32(R(28) + 1220);
                R(4) = R(29);
                R(5) = R(30);
                R(6) = R(31);
                BL(0x802D3FF8u, hle_fn_80279B70);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(4) = 0;
                R(0) = R(0) |R(3);
                gm_set_u8(R(28) + 5, R(4));
                R(3) = rotl32(R(0), 1) & 0x1u;
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x802D4030: calls fn_80277A90, fn_80279B70; a 32-byte frame */
static void egg_d4030(GM_CTX) {
    I2_FN(0x802D4030u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(7) = gm_u32(R(3) + 1228);
    R(0) = R(7) - 2;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(5), 0) == 0) {
            NV_R(30, gm_u32(R(3) + 1224));
        }
        R(0) = gm_u8(R(3) + 4);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(3) + 1220);
            BL(0x802D409Cu, hle_fn_80277A90);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(28) + 5, R(0));
                R(3) = gm_u32(R(28) + 1220);
                R(4) = R(29);
                R(5) = R(30);
                R(6) = R(31);
                BL(0x802D40C8u, hle_fn_80279B70);
                R(4) = (uint32_t)-(int32_t)R(3);
                R(0) = 0;
                R(3) = R(4) |R(3);
                gm_set_u8(R(28) + 5, R(0));
                R(3) = rotl32(R(3), 1) & 0x1u;
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x802D4100: calls fn_80277A90, hle_fn_80279CE0; a 32-byte frame */
static void egg_d4100(GM_CTX) {
    I2_FN(0x802D4100u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(7) = gm_u32(R(3) + 1228);
    R(0) = R(7) - 2;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(5), 0) == 0) {
            NV_R(30, gm_u32(R(3) + 1224));
        }
        R(0) = gm_u8(R(3) + 4);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(3) + 1220);
            BL(0x802D416Cu, hle_fn_80277A90);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(28) + 5, R(0));
                R(3) = gm_u32(R(28) + 1220);
                R(4) = R(29);
                R(5) = R(30);
                R(6) = R(31);
                BL(0x802D4198u, hle_fn_80279CE0);
                R(4) = (uint32_t)-(int32_t)R(3);
                R(0) = 0;
                R(3) = R(4) |R(3);
                gm_set_u8(R(28) + 5, R(0));
                R(3) = rotl32(R(3), 1) & 0x1u;
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x802D41F0: calls fn_80278780, hle_fn_8027A7D0; a 16-byte frame */
static void egg_d41f0(GM_CTX) {
    I2_FN(0x802D41F0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = gm_u32(R(30) + 1220);
        R(0) = gm_u32(R(3) + 60);
        if (CMPU(R(31), R(0)) < 0) {
            GM_LOOP();
            R(4) = R(31);
            BL(0x802D4218u, hle_fn_80278780);
            R(4) = 0;
            BL(0x802D4220u, hle_fn_8027A7D0);
            NV_R(31, R(31) + 1);
        } else {
            return;
        }
    }
}

/* 0x802D4250: calls fn_80278780, hle_fn_8027A7D0; a 32-byte frame */
static void egg_d4250(GM_CTX) {
    I2_FN(0x802D4250u);
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    for (;;) {
        R(3) = gm_u32(R(29) + 1220);
        R(0) = gm_u32(R(3) + 60);
        if (CMPU(R(31), R(0)) < 0) {
            GM_LOOP();
            R(4) = R(31);
            BL(0x802D4280u, hle_fn_80278780);
            R(4) = R(30);
            BL(0x802D4288u, hle_fn_8027A7D0);
            NV_R(31, R(31) + 1);
        } else {
            return;
        }
    }
}

/* 0x802D43C0: calls nw4r::snd::SoundStartable::detail_HoldSound; a 16-byte frame */
static void egg_d43c0(GM_CTX) {
    I2_FN(0x802D43C0u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1220);
    R(3) = R(3) + 12;
    BL(0x802D43DCu, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802D4400: calls nw4r::snd::SoundStartable::detail_HoldSound; a 16-byte frame */
static void egg_d4400(GM_CTX) {
    I2_FN(0x802D4400u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1220);
    R(3) = R(3) + 12;
    BL(0x802D441Cu, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802D4440: calls hle_fn_80275730, nw4r::snd::SoundStartable::detail_HoldSound; a 16-byte frame */
static void egg_d4440(GM_CTX) {
    I2_FN(0x802D4440u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 8);
    R(3) = -1;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(5);
        BL(0x802D4478u, hle_fn_80275730);
    }
    R(7) = gm_u32(R(30) + 1220);
    R(5) = R(3);
    R(4) = R(31);
    R(6) = 0;
    R(3) = R(7) + 12;
    BL(0x802D4490u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802D44B0: calls nw4r::snd::SoundStartable::detail_PrepareSound; a 16-byte frame */
static void egg_d44b0(GM_CTX) {
    I2_FN(0x802D44B0u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1220);
    R(3) = R(3) + 12;
    BL(0x802D44CCu, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802D44F0: calls nw4r::snd::SoundStartable::detail_PrepareSound; a 16-byte frame */
static void egg_d44f0(GM_CTX) {
    I2_FN(0x802D44F0u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1220);
    R(3) = R(3) + 12;
    BL(0x802D450Cu, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802D4530: calls hle_fn_80275730, nw4r::snd::SoundStartable::detail_PrepareSound; a 16-byte frame */
static void egg_d4530(GM_CTX) {
    I2_FN(0x802D4530u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 8);
    R(3) = -1;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(5);
        BL(0x802D4568u, hle_fn_80275730);
    }
    R(7) = gm_u32(R(30) + 1220);
    R(5) = R(3);
    R(4) = R(31);
    R(6) = 0;
    R(3) = R(7) + 12;
    BL(0x802D4580u, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802D45A0: calls nw4r::snd::SoundStartable::detail_StartSound; a 16-byte frame */
static void egg_d45a0(GM_CTX) {
    I2_FN(0x802D45A0u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1220);
    R(3) = R(3) + 12;
    BL(0x802D45BCu, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802D45E0: calls nw4r::snd::SoundStartable::detail_StartSound; a 16-byte frame */
static void egg_d45e0(GM_CTX) {
    I2_FN(0x802D45E0u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1220);
    R(3) = R(3) + 12;
    BL(0x802D45FCu, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802D4620: calls hle_fn_80275730, nw4r::snd::SoundStartable::detail_StartSound; a 16-byte frame */
static void egg_d4620(GM_CTX) {
    I2_FN(0x802D4620u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 8);
    R(3) = -1;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(5);
        BL(0x802D4658u, hle_fn_80275730);
    }
    R(7) = gm_u32(R(30) + 1220);
    R(5) = R(3);
    R(4) = R(31);
    R(6) = 0;
    R(3) = R(7) + 12;
    BL(0x802D4670u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x802D4690: virtual calls */
static void egg_d4690(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802D46A0: calls __dl__FPv; a 16-byte frame */
static void egg_d46a0(GM_CTX) {
    I2_FN(0x802D46A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802D46C8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802D4780: calls fn_802D4F60, __destroy_arr, nw4r::ut::detail::LinkListImpl::__dt, fn_802D6350,
 * __dl__FPv; a 32-byte frame */
static void egg_d4780(GM_CTX) {
    I2_FN(0x802D4780u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(3) = R(3) + 2220;
        BL(0x802D47B4u, hle_fn_802D4F60);
        { uint32_t a_ = R(29); R(31) = a_ + 0x6C8u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = GM_HA(FN_802D46A0);
            R(3) = R(31) + 44;
            R(4) = FN_802D46A0;
            R(5) = 108;
            R(6) = 4;
            BL(0x802D47D4u, __destroy_arr_802DCA98);
            if (CMPS(R(31), 0) != 0) {
                { uint32_t a_ = R(31); R(3) = a_ + 0xCu; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x802D47ECu, hle___dt__Q44nw4r2ut6detail12LinkListImplFv);
                }
            }
        }
        R(3) = R(29);
        R(4) = 0;
        BL(0x802D47F8u, hle_fn_802D6350);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x802D4808u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x802D4A90: calls fn_80277A90, fn_802D65D0, fn_80275150, hle_fn_8027A3A0, fn_802751B0; a 32-byte
 * frame */
static void egg_d4a90(GM_CTX) {
    I2_FN(0x802D4A90u);
    NV_R(30, R(4));
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(3) = gm_u32(R(3) + 1468);
    BL(0x802D4AC0u, hle_fn_80277A90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        R(4) = R(30);
        R(5) = R(29);
        BL(0x802D4AE0u, hle_fn_802D65D0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, gm_u32(R(28) + 256));
            gm_set_u32(R(28) + 2212, R(31));
            if (CMPS(R(31), 0) != 0) {
                R(4) = R(31);
                R(3) = R(28) + 1736;
                BL(0x802D4B08u, hle_fn_80275150);
                NV_R(30, R(3));
                R(5) = GM_HA(D_5333444D);
                R(6) = D_5333444D;
                R(3) = R(28) + 12;
                R(4) = R(30);
                R(5) = 0;
                BL(0x802D4B24u, hle_fn_8027A3A0);
                R(5) = R(3);
                R(4) = R(31);
                R(6) = R(30);
                R(3) = R(28) + 1736;
                BL(0x802D4B38u, hle_fn_802751B0);
            }
        }
        R(3) = R(29);
    } else {
        R(3) = gm_u32(R(28) + 1468);
    }
}

/* 0x802D4B60: calls fn_802D65E0; a 16-byte frame */
static void egg_d4b60(GM_CTX) {
    I2_FN(0x802D4B60u);
    NV_R(31, R(3));
    BL(0x802D4B78u, hle_fn_802D65E0);
    R(0) = 0;
    gm_set_u32(R(31) + 2212, R(0));
}

/* 0x802D4BA0: calls fn_802D65E0 */
static void egg_d4ba0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D65E0(ctx, base);
}

/* 0x802D4BB0: calls fn_802D65D0 */
static void egg_d4bb0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D65D0(ctx, base);
}

/* 0x802D4BC0: calls fn_802D6560 */
static void egg_d4bc0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D6560(ctx, base);
}

/* 0x802D4BD0: calls fn_802D4780 */
static void egg_d4bd0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D4780(ctx, base);
}

/* 0x802D4C00: calls fn_802D4DA0, __dl__FPv; virtual calls; a 16-byte frame */
static void egg_d4c00(GM_CTX) {
    I2_FN(0x802D4C00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x802D4C2Cu, hle_fn_802D4DA0);
        R(3) = gm_u32(R(30) + 12);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        ctx->lr = 0x802D4C40u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802D4C50u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802D4F60: calls __destroy_arr, __dl__FPv; a 16-byte frame */
static void egg_d4f60(GM_CTX) {
    I2_FN(0x802D4F60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(FN_802D4C00);
        R(5) = 16;
        R(4) = FN_802D4C00;
        R(6) = 3;
        BL(0x802D4F98u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802D4FA8u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802D50B0: calls fn_802D4DA0, __nw__FUlPQ23EGG4Heapi, hle_fn_8026B640, __dl__FPv, hle_fn_8026B900,
 * hle_fn_8026B6D0, __nwa__FUlPQ23EGG4Heapi, fn_80260860, hle_fn_802612F0; virtual calls; a 32-byte frame */
static void egg_d50b0(GM_CTX) {
    I2_FN(0x802D50B0u);
    NV_R(26, R(3));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(4) = 0;
    BL(0x802D50D8u, hle_fn_802D4DA0);
    R(4) = gm_u32(R(26) + 12);
    if (CMPS(R(4), 0) != 0) {
        R(3) = 16;
        R(5) = 4;
        BL(0x802D50F8u, hle___nw__FUlPQ23EGG4Heapi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(3) + 0, R(0));
            R(5) = 4;
            gm_set_u32(R(3) + 4, R(0));
            gm_set_u32(R(3) + 8, R(0));
            gm_set_u32(R(3) + 12, R(0));
            R(3) = 232;
            R(4) = gm_u32(R(26) + 12);
            BL(0x802D5130u, hle___nw__FUlPQ23EGG4Heapi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x802D5140u, hle_fn_8026B640);
                NV_R(31, R(3));
            }
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = R(27);
                BL(0x802D5168u, hle_fn_8026B900);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31);
                    BL(0x802D5180u, hle_fn_8026B6D0);
                    R(4) = gm_u32(R(26) + 12);
                    NV_R(29, R(3));
                    R(5) = 4;
                    BL(0x802D5190u, hle___nwa__FUlPQ23EGG4Heapi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = R(3);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(31), 0) != 0) {
                            R(12) = gm_u32(R(31) + 0);
                            R(3) = R(31);
                            R(4) = 1;
                            R(12) = gm_u32(R(12) + 8);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802D5260u; ppc_call_indirect(ctx, base, ctx->ctr);
                        }
                        R(3) = gm_u32(R(26) + 0);
                        BL(0x802D5268u, hle___dl__FPv);
                        R(0) = 0;
                        gm_set_u32(R(26) + 0, R(0));
                        R(3) = 0;
                        gm_set_u32(R(26) + 4, R(0));
                    } else {
                        do {
                            gm_set_u32(R(26) + 4, R(30));
                            cr_cmp_u(ctx, 0, R(29), 0x0u);
                            R(6) = R(4);
                            R(3) = R(29);
                            gm_set_u32(R(26) + 0, R(30));
                            R(5) = 0;
                            gm_set_u32(R(30) + 0, R(31));
                            gm_set_u32(R(30) + 8, R(28));
                            gm_set_u32(R(30) + 12, R(27));
                            if (CR_BIT(ctx, 1)) {
                                R(0) = rotl32(R(29), 29) & 0x1FFFFFFFu;
                                CR0(ctx, R(0));
                                ctx->ctr = R(0);
                                if (!CR_BIT(ctx, 2)) {
                                    for (;;) {
                                        gm_set_u8(R(6) + 0, R(5));
                                        gm_set_u8(R(6) + 1, R(5));
                                        gm_set_u8(R(6) + 2, R(5));
                                        gm_set_u8(R(6) + 3, R(5));
                                        gm_set_u8(R(6) + 4, R(5));
                                        gm_set_u8(R(6) + 5, R(5));
                                        gm_set_u8(R(6) + 6, R(5));
                                        gm_set_u8(R(6) + 7, R(5));
                                        R(6) = R(6) + 8;
                                        ctx->ctr--;
                                        if (ctx->ctr != 0) {
                                            GM_LOOP();
                                        } else {
                                            break;
                                        }
                                    }
                                    R(3) = R(29) & 0x7u;
                                    CR0(ctx, R(3));
                                    if (CR_BIT(ctx, 2)) {
                                        break;
                                    }
                                }
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    gm_set_u8(R(6) + 0, R(5));
                                    R(6) = R(6) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                    } else {
                                        break;
                                    }
                                }
                            }
                        } while (0);
                        R(12) = gm_u32(R(31) + 0);
                        R(3) = R(31);
                        R(5) = R(29);
                        R(12) = gm_u32(R(12) + 28);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802D522Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                        BL(0x802D5230u, hle_fn_80260860);
                        R(4) = gm_u32(R(26) + 8);
                        R(5) = R(31);
                        BL(0x802D523Cu, hle_fn_802612F0);
                    }
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = R(30);
                BL(0x802D5154u, hle___dl__FPv);
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 32;
}

/* 0x802D5470: calls fn_802D4DA0, __nw__FUlPQ23EGG4Heapi, hle_fn_8026AB10, __dl__FPv, hle_fn_8026ADD0,
 * hle_fn_8026ABA0, __nwa__FUlPQ23EGG4Heapi, fn_80260860, hle_fn_802612F0; virtual calls; a 32-byte frame */
static void egg_d5470(GM_CTX) {
    I2_FN(0x802D5470u);
    NV_R(26, R(3));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(4) = 0;
    BL(0x802D5498u, hle_fn_802D4DA0);
    R(4) = gm_u32(R(26) + 12);
    if (CMPS(R(4), 0) != 0) {
        R(3) = 16;
        R(5) = 4;
        BL(0x802D54B8u, hle___nw__FUlPQ23EGG4Heapi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(3) + 0, R(0));
            R(5) = 4;
            gm_set_u32(R(3) + 4, R(0));
            gm_set_u32(R(3) + 8, R(0));
            gm_set_u32(R(3) + 12, R(0));
            R(3) = 388;
            R(4) = gm_u32(R(26) + 12);
            BL(0x802D54F0u, hle___nw__FUlPQ23EGG4Heapi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x802D5500u, hle_fn_8026AB10);
                NV_R(31, R(3));
            }
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = R(27);
                BL(0x802D5528u, hle_fn_8026ADD0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31);
                    BL(0x802D5540u, hle_fn_8026ABA0);
                    R(4) = gm_u32(R(26) + 12);
                    NV_R(29, R(3));
                    R(5) = 4;
                    BL(0x802D5550u, hle___nwa__FUlPQ23EGG4Heapi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = R(3);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(31), 0) != 0) {
                            R(12) = gm_u32(R(31) + 0);
                            R(3) = R(31);
                            R(4) = 1;
                            R(12) = gm_u32(R(12) + 8);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802D5620u; ppc_call_indirect(ctx, base, ctx->ctr);
                        }
                        R(3) = gm_u32(R(26) + 0);
                        BL(0x802D5628u, hle___dl__FPv);
                        R(0) = 0;
                        gm_set_u32(R(26) + 0, R(0));
                        R(3) = 0;
                        gm_set_u32(R(26) + 4, R(0));
                    } else {
                        do {
                            gm_set_u32(R(26) + 4, R(30));
                            cr_cmp_u(ctx, 0, R(29), 0x0u);
                            R(6) = R(4);
                            R(3) = R(29);
                            gm_set_u32(R(26) + 0, R(30));
                            R(5) = 0;
                            gm_set_u32(R(30) + 0, R(31));
                            gm_set_u32(R(30) + 8, R(28));
                            gm_set_u32(R(30) + 12, R(27));
                            if (CR_BIT(ctx, 1)) {
                                R(0) = rotl32(R(29), 29) & 0x1FFFFFFFu;
                                CR0(ctx, R(0));
                                ctx->ctr = R(0);
                                if (!CR_BIT(ctx, 2)) {
                                    for (;;) {
                                        gm_set_u8(R(6) + 0, R(5));
                                        gm_set_u8(R(6) + 1, R(5));
                                        gm_set_u8(R(6) + 2, R(5));
                                        gm_set_u8(R(6) + 3, R(5));
                                        gm_set_u8(R(6) + 4, R(5));
                                        gm_set_u8(R(6) + 5, R(5));
                                        gm_set_u8(R(6) + 6, R(5));
                                        gm_set_u8(R(6) + 7, R(5));
                                        R(6) = R(6) + 8;
                                        ctx->ctr--;
                                        if (ctx->ctr != 0) {
                                            GM_LOOP();
                                        } else {
                                            break;
                                        }
                                    }
                                    R(3) = R(29) & 0x7u;
                                    CR0(ctx, R(3));
                                    if (CR_BIT(ctx, 2)) {
                                        break;
                                    }
                                }
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    gm_set_u8(R(6) + 0, R(5));
                                    R(6) = R(6) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                    } else {
                                        break;
                                    }
                                }
                            }
                        } while (0);
                        R(12) = gm_u32(R(31) + 0);
                        R(3) = R(31);
                        R(5) = R(29);
                        R(12) = gm_u32(R(12) + 28);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802D55ECu; ppc_call_indirect(ctx, base, ctx->ctr);
                        BL(0x802D55F0u, hle_fn_80260860);
                        R(4) = gm_u32(R(26) + 8);
                        R(5) = R(31);
                        BL(0x802D55FCu, hle_fn_802612F0);
                    }
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = R(30);
                BL(0x802D5514u, hle___dl__FPv);
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 32;
}

/* 0x802D5650: calls fn_802D4DA0, __nw__FUlPQ23EGG4Heapi, hle_fn_8026A670, __dl__FPv, hle_fn_8026A880,
 * hle_fn_8026A700, __nwa__FUlPQ23EGG4Heapi, fn_80260860, hle_fn_802612F0; virtual calls; a 32-byte frame */
static void egg_d5650(GM_CTX) {
    I2_FN(0x802D5650u);
    NV_R(26, R(3));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(4) = 0;
    BL(0x802D5678u, hle_fn_802D4DA0);
    R(4) = gm_u32(R(26) + 12);
    if (CMPS(R(4), 0) != 0) {
        R(3) = 16;
        R(5) = 4;
        BL(0x802D5698u, hle___nw__FUlPQ23EGG4Heapi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(3) + 0, R(0));
            R(5) = 4;
            gm_set_u32(R(3) + 4, R(0));
            gm_set_u32(R(3) + 8, R(0));
            gm_set_u32(R(3) + 12, R(0));
            R(3) = 204;
            R(4) = gm_u32(R(26) + 12);
            BL(0x802D56D0u, hle___nw__FUlPQ23EGG4Heapi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x802D56E0u, hle_fn_8026A670);
                NV_R(31, R(3));
            }
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = R(27);
                BL(0x802D5708u, hle_fn_8026A880);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31);
                    BL(0x802D5720u, hle_fn_8026A700);
                    R(4) = gm_u32(R(26) + 12);
                    NV_R(29, R(3));
                    R(5) = 4;
                    BL(0x802D5730u, hle___nwa__FUlPQ23EGG4Heapi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = R(3);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(31), 0) != 0) {
                            R(12) = gm_u32(R(31) + 0);
                            R(3) = R(31);
                            R(4) = 1;
                            R(12) = gm_u32(R(12) + 8);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802D5800u; ppc_call_indirect(ctx, base, ctx->ctr);
                        }
                        R(3) = gm_u32(R(26) + 0);
                        BL(0x802D5808u, hle___dl__FPv);
                        R(0) = 0;
                        gm_set_u32(R(26) + 0, R(0));
                        R(3) = 0;
                        gm_set_u32(R(26) + 4, R(0));
                    } else {
                        do {
                            gm_set_u32(R(26) + 4, R(30));
                            cr_cmp_u(ctx, 0, R(29), 0x0u);
                            R(6) = R(4);
                            R(3) = R(29);
                            gm_set_u32(R(26) + 0, R(30));
                            R(5) = 0;
                            gm_set_u32(R(30) + 0, R(31));
                            gm_set_u32(R(30) + 8, R(28));
                            gm_set_u32(R(30) + 12, R(27));
                            if (CR_BIT(ctx, 1)) {
                                R(0) = rotl32(R(29), 29) & 0x1FFFFFFFu;
                                CR0(ctx, R(0));
                                ctx->ctr = R(0);
                                if (!CR_BIT(ctx, 2)) {
                                    for (;;) {
                                        gm_set_u8(R(6) + 0, R(5));
                                        gm_set_u8(R(6) + 1, R(5));
                                        gm_set_u8(R(6) + 2, R(5));
                                        gm_set_u8(R(6) + 3, R(5));
                                        gm_set_u8(R(6) + 4, R(5));
                                        gm_set_u8(R(6) + 5, R(5));
                                        gm_set_u8(R(6) + 6, R(5));
                                        gm_set_u8(R(6) + 7, R(5));
                                        R(6) = R(6) + 8;
                                        ctx->ctr--;
                                        if (ctx->ctr != 0) {
                                            GM_LOOP();
                                        } else {
                                            break;
                                        }
                                    }
                                    R(3) = R(29) & 0x7u;
                                    CR0(ctx, R(3));
                                    if (CR_BIT(ctx, 2)) {
                                        break;
                                    }
                                }
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    gm_set_u8(R(6) + 0, R(5));
                                    R(6) = R(6) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                    } else {
                                        break;
                                    }
                                }
                            }
                        } while (0);
                        R(12) = gm_u32(R(31) + 0);
                        R(3) = R(31);
                        R(5) = R(29);
                        R(12) = gm_u32(R(12) + 28);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802D57CCu; ppc_call_indirect(ctx, base, ctx->ctr);
                        BL(0x802D57D0u, hle_fn_80260860);
                        R(4) = gm_u32(R(26) + 8);
                        R(5) = R(31);
                        BL(0x802D57DCu, hle_fn_802612F0);
                    }
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = R(30);
                BL(0x802D56F4u, hle___dl__FPv);
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 32;
}

/* 0x802D5830: calls fn_802D4DA0, __nw__FUlPQ23EGG4Heapi, hle_fn_8026D0B0, __dl__FPv, hle_fn_8026D3B0,
 * hle_fn_8026D180, __nwa__FUlPQ23EGG4Heapi, fn_80260860, hle_fn_802612F0; virtual calls; a 32-byte frame */
static void egg_d5830(GM_CTX) {
    I2_FN(0x802D5830u);
    NV_R(26, R(3));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(4) = 0;
    BL(0x802D5858u, hle_fn_802D4DA0);
    R(4) = gm_u32(R(26) + 12);
    if (CMPS(R(4), 0) != 0) {
        R(3) = 16;
        R(5) = 4;
        BL(0x802D5878u, hle___nw__FUlPQ23EGG4Heapi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(3) + 0, R(0));
            R(5) = 4;
            gm_set_u32(R(3) + 4, R(0));
            gm_set_u32(R(3) + 8, R(0));
            gm_set_u32(R(3) + 12, R(0));
            R(3) = 560;
            R(4) = gm_u32(R(26) + 12);
            BL(0x802D58B0u, hle___nw__FUlPQ23EGG4Heapi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x802D58C0u, hle_fn_8026D0B0);
                NV_R(31, R(3));
            }
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = R(27);
                BL(0x802D58E8u, hle_fn_8026D3B0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31);
                    BL(0x802D5900u, hle_fn_8026D180);
                    R(4) = gm_u32(R(26) + 12);
                    NV_R(29, R(3));
                    R(5) = 4;
                    BL(0x802D5910u, hle___nwa__FUlPQ23EGG4Heapi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = R(3);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(31), 0) != 0) {
                            R(12) = gm_u32(R(31) + 0);
                            R(3) = R(31);
                            R(4) = 1;
                            R(12) = gm_u32(R(12) + 8);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802D59E0u; ppc_call_indirect(ctx, base, ctx->ctr);
                        }
                        R(3) = gm_u32(R(26) + 0);
                        BL(0x802D59E8u, hle___dl__FPv);
                        R(0) = 0;
                        gm_set_u32(R(26) + 0, R(0));
                        R(3) = 0;
                        gm_set_u32(R(26) + 4, R(0));
                    } else {
                        do {
                            gm_set_u32(R(26) + 4, R(30));
                            cr_cmp_u(ctx, 0, R(29), 0x0u);
                            R(6) = R(4);
                            R(3) = R(29);
                            gm_set_u32(R(26) + 0, R(30));
                            R(5) = 0;
                            gm_set_u32(R(30) + 0, R(31));
                            gm_set_u32(R(30) + 8, R(28));
                            gm_set_u32(R(30) + 12, R(27));
                            if (CR_BIT(ctx, 1)) {
                                R(0) = rotl32(R(29), 29) & 0x1FFFFFFFu;
                                CR0(ctx, R(0));
                                ctx->ctr = R(0);
                                if (!CR_BIT(ctx, 2)) {
                                    for (;;) {
                                        gm_set_u8(R(6) + 0, R(5));
                                        gm_set_u8(R(6) + 1, R(5));
                                        gm_set_u8(R(6) + 2, R(5));
                                        gm_set_u8(R(6) + 3, R(5));
                                        gm_set_u8(R(6) + 4, R(5));
                                        gm_set_u8(R(6) + 5, R(5));
                                        gm_set_u8(R(6) + 6, R(5));
                                        gm_set_u8(R(6) + 7, R(5));
                                        R(6) = R(6) + 8;
                                        ctx->ctr--;
                                        if (ctx->ctr != 0) {
                                            GM_LOOP();
                                        } else {
                                            break;
                                        }
                                    }
                                    R(3) = R(29) & 0x7u;
                                    CR0(ctx, R(3));
                                    if (CR_BIT(ctx, 2)) {
                                        break;
                                    }
                                }
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    gm_set_u8(R(6) + 0, R(5));
                                    R(6) = R(6) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                    } else {
                                        break;
                                    }
                                }
                            }
                        } while (0);
                        R(12) = gm_u32(R(31) + 0);
                        R(3) = R(31);
                        R(5) = R(29);
                        R(12) = gm_u32(R(12) + 28);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802D59ACu; ppc_call_indirect(ctx, base, ctx->ctr);
                        BL(0x802D59B0u, hle_fn_80260860);
                        R(4) = gm_u32(R(26) + 8);
                        R(5) = R(31);
                        BL(0x802D59BCu, hle_fn_802612F0);
                    }
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = R(30);
                BL(0x802D58D4u, hle___dl__FPv);
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 32;
}

/* 0x802D5A10: calls fn_802D4DA0, __nw__FUlPQ23EGG4Heapi, hle_fn_8026CAE0, __dl__FPv, hle_fn_8026CD30,
 * hle_fn_8026CBB0, __nwa__FUlPQ23EGG4Heapi, fn_80260860, hle_fn_802612F0; virtual calls; a 32-byte frame */
static void egg_d5a10(GM_CTX) {
    I2_FN(0x802D5A10u);
    NV_R(26, R(3));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(4) = 0;
    BL(0x802D5A38u, hle_fn_802D4DA0);
    R(4) = gm_u32(R(26) + 12);
    if (CMPS(R(4), 0) != 0) {
        R(3) = 16;
        R(5) = 4;
        BL(0x802D5A58u, hle___nw__FUlPQ23EGG4Heapi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(3) + 0, R(0));
            R(5) = 4;
            gm_set_u32(R(3) + 4, R(0));
            gm_set_u32(R(3) + 8, R(0));
            gm_set_u32(R(3) + 12, R(0));
            R(3) = 296;
            R(4) = gm_u32(R(26) + 12);
            BL(0x802D5A90u, hle___nw__FUlPQ23EGG4Heapi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x802D5AA0u, hle_fn_8026CAE0);
                NV_R(31, R(3));
            }
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = R(27);
                BL(0x802D5AC8u, hle_fn_8026CD30);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31);
                    BL(0x802D5AE0u, hle_fn_8026CBB0);
                    R(4) = gm_u32(R(26) + 12);
                    NV_R(29, R(3));
                    R(5) = 4;
                    BL(0x802D5AF0u, hle___nwa__FUlPQ23EGG4Heapi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = R(3);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(31), 0) != 0) {
                            R(12) = gm_u32(R(31) + 0);
                            R(3) = R(31);
                            R(4) = 1;
                            R(12) = gm_u32(R(12) + 8);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802D5BC0u; ppc_call_indirect(ctx, base, ctx->ctr);
                        }
                        R(3) = gm_u32(R(26) + 0);
                        BL(0x802D5BC8u, hle___dl__FPv);
                        R(0) = 0;
                        gm_set_u32(R(26) + 0, R(0));
                        R(3) = 0;
                        gm_set_u32(R(26) + 4, R(0));
                    } else {
                        do {
                            gm_set_u32(R(26) + 4, R(30));
                            cr_cmp_u(ctx, 0, R(29), 0x0u);
                            R(6) = R(4);
                            R(3) = R(29);
                            gm_set_u32(R(26) + 0, R(30));
                            R(5) = 0;
                            gm_set_u32(R(30) + 0, R(31));
                            gm_set_u32(R(30) + 8, R(28));
                            gm_set_u32(R(30) + 12, R(27));
                            if (CR_BIT(ctx, 1)) {
                                R(0) = rotl32(R(29), 29) & 0x1FFFFFFFu;
                                CR0(ctx, R(0));
                                ctx->ctr = R(0);
                                if (!CR_BIT(ctx, 2)) {
                                    for (;;) {
                                        gm_set_u8(R(6) + 0, R(5));
                                        gm_set_u8(R(6) + 1, R(5));
                                        gm_set_u8(R(6) + 2, R(5));
                                        gm_set_u8(R(6) + 3, R(5));
                                        gm_set_u8(R(6) + 4, R(5));
                                        gm_set_u8(R(6) + 5, R(5));
                                        gm_set_u8(R(6) + 6, R(5));
                                        gm_set_u8(R(6) + 7, R(5));
                                        R(6) = R(6) + 8;
                                        ctx->ctr--;
                                        if (ctx->ctr != 0) {
                                            GM_LOOP();
                                        } else {
                                            break;
                                        }
                                    }
                                    R(3) = R(29) & 0x7u;
                                    CR0(ctx, R(3));
                                    if (CR_BIT(ctx, 2)) {
                                        break;
                                    }
                                }
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    gm_set_u8(R(6) + 0, R(5));
                                    R(6) = R(6) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                    } else {
                                        break;
                                    }
                                }
                            }
                        } while (0);
                        R(12) = gm_u32(R(31) + 0);
                        R(3) = R(31);
                        R(5) = R(29);
                        R(12) = gm_u32(R(12) + 28);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802D5B8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                        BL(0x802D5B90u, hle_fn_80260860);
                        R(4) = gm_u32(R(26) + 8);
                        R(5) = R(31);
                        BL(0x802D5B9Cu, hle_fn_802612F0);
                    }
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = R(30);
                BL(0x802D5AB4u, hle___dl__FPv);
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 32;
}

/* 0x802D5BF0: calls fn_802D4DA0, __nw__FUlPQ23EGG4Heapi, hle_fn_8026C2F0, __dl__FPv, hle_fn_8026C5F0,
 * hle_fn_8026C3C0, __nwa__FUlPQ23EGG4Heapi, fn_80260860, hle_fn_802612F0; virtual calls; a 32-byte frame */
static void egg_d5bf0(GM_CTX) {
    I2_FN(0x802D5BF0u);
    NV_R(26, R(3));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(4) = 0;
    BL(0x802D5C18u, hle_fn_802D4DA0);
    R(4) = gm_u32(R(26) + 12);
    if (CMPS(R(4), 0) != 0) {
        R(3) = 16;
        R(5) = 4;
        BL(0x802D5C38u, hle___nw__FUlPQ23EGG4Heapi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(3) + 0, R(0));
            R(5) = 4;
            gm_set_u32(R(3) + 4, R(0));
            gm_set_u32(R(3) + 8, R(0));
            gm_set_u32(R(3) + 12, R(0));
            R(3) = 776;
            R(4) = gm_u32(R(26) + 12);
            BL(0x802D5C70u, hle___nw__FUlPQ23EGG4Heapi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x802D5C80u, hle_fn_8026C2F0);
                NV_R(31, R(3));
            }
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = R(27);
                BL(0x802D5CA8u, hle_fn_8026C5F0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31);
                    BL(0x802D5CC0u, hle_fn_8026C3C0);
                    R(4) = gm_u32(R(26) + 12);
                    NV_R(29, R(3));
                    R(5) = 4;
                    BL(0x802D5CD0u, hle___nwa__FUlPQ23EGG4Heapi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = R(3);
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(31), 0) != 0) {
                            R(12) = gm_u32(R(31) + 0);
                            R(3) = R(31);
                            R(4) = 1;
                            R(12) = gm_u32(R(12) + 8);
                            ctx->ctr = R(12);
                            ctx->lr = 0x802D5DA0u; ppc_call_indirect(ctx, base, ctx->ctr);
                        }
                        R(3) = gm_u32(R(26) + 0);
                        BL(0x802D5DA8u, hle___dl__FPv);
                        R(0) = 0;
                        gm_set_u32(R(26) + 0, R(0));
                        R(3) = 0;
                        gm_set_u32(R(26) + 4, R(0));
                    } else {
                        do {
                            gm_set_u32(R(26) + 4, R(30));
                            cr_cmp_u(ctx, 0, R(29), 0x0u);
                            R(6) = R(4);
                            R(3) = R(29);
                            gm_set_u32(R(26) + 0, R(30));
                            R(5) = 0;
                            gm_set_u32(R(30) + 0, R(31));
                            gm_set_u32(R(30) + 8, R(28));
                            gm_set_u32(R(30) + 12, R(27));
                            if (CR_BIT(ctx, 1)) {
                                R(0) = rotl32(R(29), 29) & 0x1FFFFFFFu;
                                CR0(ctx, R(0));
                                ctx->ctr = R(0);
                                if (!CR_BIT(ctx, 2)) {
                                    for (;;) {
                                        gm_set_u8(R(6) + 0, R(5));
                                        gm_set_u8(R(6) + 1, R(5));
                                        gm_set_u8(R(6) + 2, R(5));
                                        gm_set_u8(R(6) + 3, R(5));
                                        gm_set_u8(R(6) + 4, R(5));
                                        gm_set_u8(R(6) + 5, R(5));
                                        gm_set_u8(R(6) + 6, R(5));
                                        gm_set_u8(R(6) + 7, R(5));
                                        R(6) = R(6) + 8;
                                        ctx->ctr--;
                                        if (ctx->ctr != 0) {
                                            GM_LOOP();
                                        } else {
                                            break;
                                        }
                                    }
                                    R(3) = R(29) & 0x7u;
                                    CR0(ctx, R(3));
                                    if (CR_BIT(ctx, 2)) {
                                        break;
                                    }
                                }
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    gm_set_u8(R(6) + 0, R(5));
                                    R(6) = R(6) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                    } else {
                                        break;
                                    }
                                }
                            }
                        } while (0);
                        R(12) = gm_u32(R(31) + 0);
                        R(3) = R(31);
                        R(5) = R(29);
                        R(12) = gm_u32(R(12) + 28);
                        ctx->ctr = R(12);
                        ctx->lr = 0x802D5D6Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                        BL(0x802D5D70u, hle_fn_80260860);
                        R(4) = gm_u32(R(26) + 8);
                        R(5) = R(31);
                        BL(0x802D5D7Cu, hle_fn_802612F0);
                    }
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = R(30);
                BL(0x802D5C94u, hle___dl__FPv);
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 32;
}

/* 0x802D6180: calls hle_fn_8027A320 */
static void egg_d6180(GM_CTX) {
    R(3) = R(3) + 4;
    hle_fn_8027A320(ctx, base);
}

/* 0x802D62F0: calls hle_fn_802779D0, __dl__FPv; a 16-byte frame */
static void egg_d62f0(GM_CTX) {
    I2_FN(0x802D62F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x802D631Cu, hle_fn_802779D0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802D632Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802D6350: calls hle_fn_802779D0, fn_802D7030, fn_802D38A0, fn_802D6180, hle_fn_8027A2A0, __dl__FPv; a
 * 32-byte frame */
static void egg_d6350(GM_CTX) {
    I2_FN(0x802D6350u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x5DCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x802D6388u, hle_fn_802779D0);
        }
        R(3) = R(29) + 1488;
        R(4) = 0;
        BL(0x802D6394u, hle_fn_802D7030);
        R(3) = R(29) + 248;
        R(4) = 0;
        BL(0x802D63A0u, hle_fn_802D38A0);
        { uint32_t a_ = R(29); R(31) = a_ + 0x8u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = GM_HA(VT_80350778);
            R(3) = R(31);
            R(4) = VT_80350778;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x802D63BCu, hle_fn_802D6180);
            R(3) = R(31) + 4;
            R(4) = -1;
            BL(0x802D63C8u, hle_fn_8027A2A0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x802D63D8u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x802D65C0: calls fn_802D3B50 */
static void egg_d65c0(GM_CTX) {
    R(3) = R(3) + 248;
    hle_fn_802D3B50(ctx, base);
}

/* 0x802D65D0: calls fn_802D3CE0 */
static void egg_d65d0(GM_CTX) {
    R(3) = R(3) + 248;
    hle_fn_802D3CE0(ctx, base);
}

/* 0x802D65E0: calls fn_802D3E00 */
static void egg_d65e0(GM_CTX) {
    R(3) = R(3) + 248;
    hle_fn_802D3E00(ctx, base);
}

/* 0x802D6600: calls fn_802D3F60 */
static void egg_d6600(GM_CTX) {
    R(3) = R(3) + 248;
    hle_fn_802D3F60(ctx, base);
}

/* 0x802D6610: calls fn_802D4030 */
static void egg_d6610(GM_CTX) {
    R(3) = R(3) + 248;
    hle_fn_802D4030(ctx, base);
}

/* 0x802D6620: calls fn_802D4100 */
static void egg_d6620(GM_CTX) {
    R(3) = R(3) + 248;
    hle_fn_802D4100(ctx, base);
}

/* 0x802D6630: a leaf */
static void egg_d6630(GM_CTX) {

}

/* 0x802D6690: calls fn_802D62F0 */
static void egg_d6690(GM_CTX) {
    R(3) = R(3) - 12;
    hle_fn_802D62F0(ctx, base);
}

/* 0x802D66A0: calls fn_802D6350 */
static void egg_d66a0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D6350(ctx, base);
}

/* 0x802D6740: calls fn_802D6AC0; virtual calls; a 16-byte frame */
static void egg_d6740(GM_CTX) {
    I2_FN(0x802D6740u);
    R(0) = R(4) + 1;
    if (CMPU(R(0), 0x1u) > 0) {
        R(0) = gm_u32(D_8042AF84);
        R(4) = GM_HA(D_80424BE8);
        R(4) = D_80424BE8;
        R(0) = (int32_t)R(0) * 12;
        R(4) = R(4) + R(0);
        R(4) = gm_u32(R(4) + 8);
        BL(0x802D67A0u, hle_fn_802D6AC0);
    } else {
        R(0) = gm_u32(D_8042AF84);
        R(5) = GM_HA(D_80424BE8);
        R(5) = D_80424BE8;
        R(0) = (int32_t)R(0) * 12;
        R(5) = R(5) + R(0);
        R(12) = gm_u32(R(5) + 8);
        if (CMPS(R(12), 0) != 0) {
            ctx->ctr = R(12);
            ctx->lr = 0x802D6780u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
    R(0) = gm_u32(D_8042AF84);
    R(3) = GM_HA(D_80424BE8);
    R(3) = D_80424BE8;
    R(4) = 1;
    R(0) = (int32_t)R(0) * 12;
    R(3) = R(3) + R(0);
    gm_set_u8(R(3) + 1, R(4));
}

/* 0x802D67D0: calls OSDisableInterrupts, OSRestoreInterrupts; a 32-byte frame */
static void egg_d67d0(GM_CTX) {
    I2_FN(0x802D67D0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x802D67F8u, OSDisableInterrupts_801B1140);
    R(5) = gm_u32(D_8042AF88);
    R(6) = GM_HA(D_80424BE8);
    R(6) = D_80424BE8;
    R(4) = 0;
    R(7) = (int32_t)R(5) * 12;
    R(0) = R(5) + 1;
    gm_set_u32(D_8042AF88, R(0));
    cr_cmp_u(ctx, 0, R(0), 0x14u);
    R(5) = R(6) + R(7);
    gm_set_u32(R(5) + 4, R(29));
    gm_set_u8(R(6) + R(7), R(31));
    gm_set_u32(R(5) + 8, R(30));
    gm_set_u8(R(5) + 1, R(4));
    if (!CR_BIT(ctx, 0)) {
        gm_set_u32(D_8042AF88, R(4));
    }
    BL(0x802D6838u, hle_OSRestoreInterrupts);
}

/* 0x802D6AC0: calls WPADProbe, fn_80270AD0, fn_80270B70, hle_fn_80270310, fn_802D67D0; a 32-byte frame
 * */
static void egg_d6ac0(GM_CTX) {
    I2_FN(0x802D6AC0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(D_8042AF80);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(1) + 8;
        BL(0x802D6AF0u, WPADProbe_801E0F40);
        if (CMPS(R(3), -1) == 0) {
            BL(0x802D6AFCu, hle_fn_80270AD0);
            R(4) = R(30);
            BL(0x802D6B04u, hle_fn_80270B70);
            BL(0x802D6B08u, hle_fn_80270310);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
        }
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 0;
        BL(0x802D6B20u, hle_fn_802D67D0);
    }
}

/* 0x802D7030: calls __dl__FPv; a 16-byte frame */
static void egg_d7030(GM_CTX) {
    I2_FN(0x802D7030u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802D7058u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802D7170: calls OSGetTick; a 32-byte frame */
static void egg_d7170(GM_CTX) {
    I2_FN(0x802D7170u);
    NV_R(28, R(3));
    BL(0x802D7194u, hle_OSGetTick);
    R(4) = GM_HA(D_10624DD3);
    NV_R(29, R(3));
    NV_R(30, D_10624DD3);
    NV_R(31, 0x80000000u);
    for (;;) {
        BL(0x802D71A8u, hle_OSGetTick);
        R(0) = gm_u32(R(31) + 248);
        R(3) = R(3) - R(29);
        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
        R(0) = ((uint64_t)R(30) * R(0)) >> 32;
        R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
        R(0) = divwu(R(3), R(0));
        if (CMPU(R(0), R(28)) < 0) {
            GM_LOOP();
        } else {
            return;
        }
    }
}

/* 0x802D71F0: calls OSReport, OSEnableInterrupts, fn_801ED3A0, fn_802D7170, fn_802345C0,
 * fn_802340A0; virtual calls; a 208-byte frame */
static void egg_d71f0(GM_CTX) {
    I2_FN(0x802D71F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    NV_R(28, R(4));
    if (!CR_BIT(ctx, 2)) {
        BL(0x802D7238u, hle_OSEnableInterrupts);
        if (CMPS(R(28), 0) != 0) {
            NV_R(29, 0);
            for (;;) {
                NV_R(30, rotl32(R(29), 1) & 0xFFFFFFFEu);
                R(0) = gm_u16(R(28) + R(30));
                if (CMPS(R(0), 0) != 0) {
                    GM_LOOP();
                    R(4) = R(1) + 8;
                    R(3) = 0;
                    R(5) = 1;
                    BL(0x802D7258u, fn_801ED3A0);
                    R(3) = 50;
                    BL(0x802D7260u, hle_fn_802D7170);
                    R(4) = gm_u32(R(1) + 12);
                    if (CMPS(R(4), 0) != 0) {
                        R(3) = gm_u16(R(28) + R(30));
                        R(0) = R(29) + 1;
                        R(4) = R(4) &R(3);
                        R(3) = (uint32_t)-(int32_t)R(4);
                        R(3) = R(3) |R(4);
                        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (uint32_t)(v_ >> 31); }
                        NV_R(29, R(0) &R(3));
                    }
                } else {
                    break;
                }
            }
        }
        NV_R(30, gm_u32(R(31) + 20));
        R(0) = 1;
        gm_set_u8(R(31) + 34, R(0));
        R(3) = R(31);
        NV_R(29, R(30));
        BL(0x802D72B0u, fn_802345C0);
        NV_R(28, R(3));
        for (;;) {
            if (CMPS(R(29), R(28)) < 0) {
                GM_LOOP();
                gm_set_u32(R(31) + 24, R(29));
                R(3) = R(31);
                BL(0x802D72C4u, fn_802340A0);
                R(3) = 250;
                BL(0x802D72CCu, hle_fn_802D7170);
                NV_R(29, R(29) + 1);
            } else {
                break;
            }
        }
        gm_set_u32(R(31) + 24, R(30));
        NV_R(29, R(30));
        R(3) = R(31);
        BL(0x802D72E8u, fn_802340A0);
        for (;;) {
            R(4) = R(1) + 8;
            R(3) = 0;
            R(5) = 1;
            BL(0x802D72F8u, fn_801ED3A0);
            R(3) = 100;
            BL(0x802D7300u, hle_fn_802D7170);
            R(0) = gm_u32(R(1) + 12);
            R(0) = R(0) & 0x8000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(D_8042AFC0);
                R(0) = cntlzw(R(0));
                R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                gm_set_u8(D_8042AFC0, R(0));
            }
            R(0) = gm_u8(D_8042AFC0);
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(D_8042AFBC);
                if (CMPS(R(12), 0) != 0) {
                    R(3) = R(1) + 8;
                    ctx->ctr = R(12);
                    ctx->lr = 0x802D7340u; ppc_call_indirect(ctx, base, ctx->ctr);
                    GM_LOOP();
                    continue;
                }
            }
            R(3) = gm_u32(R(1) + 8);
            R(4) = R(29);
            R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 28);
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            R(6) = R(5);
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x8u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(3) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = R(3) & 0x1u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = R(5) + 5;
                            if (CMPS(R(5), 10) > 0) {
                                R(5) = 10;
                            }
                        }
                    } else {
                        R(5) = R(5) - 5;
                        if (CMPS(R(5), -150) < 0) {
                            R(5) = -150;
                        }
                    }
                } else {
                    NV_R(29, R(29) - 1);
                    if (CMPS(R(29), R(30)) < 0) {
                        NV_R(29, R(30));
                    }
                }
            } else {
                NV_R(29, R(29) + 1);
                if (CMPS(R(29), R(28)) > 0) {
                    NV_R(29, R(28));
                }
            }
            if (CMPS(R(29), R(4)) == 0) {
                if (CMPS(R(5), R(6)) == 0) {
                    GM_LOOP();
                    continue;
                }
            }
            gm_set_u16(R(31) + 28, R(5));
            R(3) = R(31);
            gm_set_u32(R(31) + 24, R(29));
            BL(0x802D73E0u, fn_802340A0);
            GM_LOOP();
        }
    } else {
        R(3) = GM_HA(D_80350790);
        R(3) = D_80350790;
        CR_SETBIT(ctx, 6, 0);       /* (crclr 6: no float arguments for the variadic callee) */
        BL(0x802D722Cu, hle_OSReport);
        R(3) = 0;
    }
}

/* ================================================================== EGG::Exception */

/* 0x802D74C0: calls fn_80233EC0, EGG::Heap::free, fn_802357F0, __dl__FPv; a 16-byte frame */
static void egg_d74c0(GM_CTX) {
    I2_FN(0x802D74C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8035079C);
        R(4) = VT_8035079C;
        gm_set_u32(R(3) + 0, R(4));
        R(3) = gm_u32(D_8042AFAC);
        if (CMPS(R(3), 0) != 0) {
            BL(0x802D7500u, fn_80233EC0);
            R(4) = 0;
            BL(0x802D7508u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
            R(0) = 0;
            gm_set_u32(D_8042AFAC, R(0));
        }
        BL(0x802D7514u, fn_802357F0);
        R(3) = gm_u32(D_8042AFB0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x802D7528u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
            R(0) = 0;
            gm_set_u32(D_8042AFB0, R(0));
            gm_set_u32(D_8042AFB4, R(0));
            gm_set_u32(D_8042AFB8, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802D7548u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== EGG::MsgRes */

/* 0x802D77E0 EGG::MsgRes::__dt: calls __dl__FPv; a 16-byte frame */
static void egg_EGG_MsgRes___dt(GM_CTX) {
    I2_FN(0x802D77E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802D7808u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802D78D0: a leaf */
static void egg_d78d0(GM_CTX) {
    gm_set_u32(R(3) + 12, R(4));
}

/* 0x802D78F0: a leaf */
static void egg_d78f0(GM_CTX) {
    gm_set_u32(R(3) + 20, R(4));
}

/* 0x802D7900: a leaf */
static void egg_d7900(GM_CTX) {
    gm_set_u32(R(3) + 24, R(4));
}

/* ================================================================== EGG::Effect */

/* 0x802D7B80 EGG::Effect::create: 0 while its effect is alive; otherwise reset, a new one made by the
 * effect manager from the name and the flags, and whether that one is alive */
#define EFF_NAME                4       /* char [32] */
#define EFF_FLAGS               36      /* u32 */
#define EFF_HANDLE              116     /* nw4r::ef::HandleBase: the effect */
#define EF_EFFECT_STATE         12      /* nw4r::ef::Effect: 1 / 2 alive (by use) */
#define VT_EFF_RESET            152     /* EGG::Effect::reset */
/* (by use) the handle's effect's state: r3 = the effect or 0, `into` = its state or 0; whether it is
   1 or 2 (alive) - in r0 when `alive` is r0, as the PowerPC code computes it */
static int egg_effect_alive(GM_CTX, uint32_t ra, int into) {
    R(3) = R(31) + EFF_HANDLE;
    BL(ra, hle_fn_802967E0);                    /* (by use) nw4r::ef::HandleBase::GetPtr */
    R(into) = CMPS(R(3), 0) != 0 ? gm_u32(R(3) + EF_EFFECT_STATE) : 0;
    return R(into);
}
static void egg_Effect_create(GM_CTX) {
    I2_FN(0x802D7B80u);
    NV_R(31, R(3));
    egg_effect_alive(GM_PASS, 0x802D7B9Cu, 3);
    const int one = CMPS(R(3), 1) == 0;
    R(0) = 0;
    if (one || CMPS(R(3), 2) == 0)
        R(0) = 1;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(31));
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_EFF_RESET);
    ctx->ctr = R(12);
    ctx->lr = 0x802D7BECu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
    R(4) = R(31) + EFF_NAME;
    R(5) = gm_u32(R(31) + EFF_FLAGS);
    BL(0x802D7BFCu, hle_fn_802D9750);           /* (by use) EGG::EffectManager: the effect by name */
    R(4) = R(3);
    R(3) = R(31) + EFF_HANDLE;
    BL(0x802D7C08u, hle_fn_80296780);           /* (by use) nw4r::ef::HandleBase: set */
    egg_effect_alive(GM_PASS, 0x802D7C10u, 0);
    const int one_ = CMPS(R(0), 1) == 0;
    R(3) = 0;
    if (one_ || CMPS(R(0), 2) == 0)
        R(3) = 1;
}

/* 0x802D7DF0 EGG::Effect::setDisableCalc: calls fn_802967E0; a 16-byte frame */
static void egg_EGG_Effect_setDisableCalc(GM_CTX) {
    I2_FN(0x802D7DF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 116;
    BL(0x802D7E14u, hle_fn_802967E0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 12);
    } else {
        R(3) = 0;
    }
    do {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        R(0) = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 2) != 0) {
                break;
            }
        }
        R(0) = 1;
    } while (0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 116;
        BL(0x802D7E50u, hle_fn_802967E0);
        if (CMPS(R(31), 0) == 0) {
            R(0) = gm_u32(R(3) + 80);
            R(0) = R(0) & 0xFFFFFFFEu;
            gm_set_u32(R(3) + 80, R(0));
        } else {
            R(0) = gm_u32(R(3) + 80);
            R(0) = R(0) | 0x1u;
            gm_set_u32(R(3) + 80, R(0));
        }
    }
}

/* 0x802D7E90 EGG::Effect::setDisableDraw: calls fn_802967E0; a 16-byte frame */
static void egg_EGG_Effect_setDisableDraw(GM_CTX) {
    I2_FN(0x802D7E90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 116;
    BL(0x802D7EB4u, hle_fn_802967E0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 12);
    } else {
        R(3) = 0;
    }
    do {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        R(0) = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 2) != 0) {
                break;
            }
        }
        R(0) = 1;
    } while (0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 116;
        BL(0x802D7EF0u, hle_fn_802967E0);
        if (CMPS(R(31), 0) == 0) {
            R(0) = gm_u32(R(3) + 80);
            R(0) = R(0) & 0xFFFFFFFDu;
            gm_set_u32(R(3) + 80, R(0));
        } else {
            R(0) = gm_u32(R(3) + 80);
            R(0) = R(0) | 0x2u;
            gm_set_u32(R(3) + 80, R(0));
        }
    }
}

/* 0x802D7F30 EGG::Effect::setDisableCalcDraw: calls fn_802967E0; a 16-byte frame */
static void egg_EGG_Effect_setDisableCalcDraw(GM_CTX) {
    I2_FN(0x802D7F30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 116;
    BL(0x802D7F54u, hle_fn_802967E0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 12);
    } else {
        R(3) = 0;
    }
    do {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        R(0) = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 2) != 0) {
                break;
            }
        }
        R(0) = 1;
    } while (0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 116;
        BL(0x802D7F90u, hle_fn_802967E0);
        if (CMPS(R(31), 0) == 0) {
            R(0) = gm_u32(R(3) + 80);
            R(0) = R(0) & 0xFFFFFFFEu;
            gm_set_u32(R(3) + 80, R(0));
        } else {
            R(0) = gm_u32(R(3) + 80);
            R(0) = R(0) | 0x1u;
            gm_set_u32(R(3) + 80, R(0));
        }
        R(3) = R(30) + 116;
        BL(0x802D7FBCu, hle_fn_802967E0);
        if (CMPS(R(31), 0) == 0) {
            R(0) = gm_u32(R(3) + 80);
            R(0) = R(0) & 0xFFFFFFFDu;
            gm_set_u32(R(3) + 80, R(0));
        } else {
            R(0) = gm_u32(R(3) + 80);
            R(0) = R(0) | 0x2u;
            gm_set_u32(R(3) + 80, R(0));
        }
    }
}

/* 0x802D8000 EGG::Effect::setLife: calls fn_802DBCA0 */
static void egg_EGG_Effect_setLife(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DBCA0(ctx, base);
}

/* 0x802D8010 EGG::Effect::setEmitRatio: calls fn_802DBCF0 */
static void egg_EGG_Effect_setEmitRatio(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DBCF0(ctx, base);
}

/* 0x802D8020 EGG::Effect::setEmitInterval: calls fn_802DBD50 */
static void egg_EGG_Effect_setEmitInterval(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DBD50(ctx, base);
}

/* 0x802D8030 EGG::Effect::setEmitEmitDiv: calls fn_802DBDA0 */
static void egg_EGG_Effect_setEmitEmitDiv(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DBDA0(ctx, base);
}

/* 0x802D8040 EGG::Effect::setInitVelocityRandom: calls fn_802DBDF0 */
static void egg_EGG_Effect_setInitVelocityRandom(GM_CTX) {
    R(4) = (uint32_t)(int8_t)R(4);
    R(3) = R(3) + 124;
    hle_fn_802DBDF0(ctx, base);
}

/* 0x802D8050 EGG::Effect::setPowerYAxis: calls fn_802DBE40 */
static void egg_EGG_Effect_setPowerYAxis(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DBE40(ctx, base);
}

/* 0x802D8060 EGG::Effect::setPowerRadiationDir: calls fn_802DBEA0 */
static void egg_EGG_Effect_setPowerRadiationDir(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DBEA0(ctx, base);
}

/* 0x802D8070 EGG::Effect::setPowerSpecDir: calls fn_802DBF00 */
static void egg_EGG_Effect_setPowerSpecDir(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DBF00(ctx, base);
}

/* 0x802D8080 EGG::Effect::setPowerSpecDirAdd: calls fn_802DBF60 */
static void egg_EGG_Effect_setPowerSpecDirAdd(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DBF60(ctx, base);
}

/* 0x802D8090 EGG::Effect::setSpecDir: calls fn_802DBFC0 */
static void egg_EGG_Effect_setSpecDir(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DBFC0(ctx, base);
}

/* 0x802D80A0 EGG::Effect::setSpecDirAdd: calls fn_802DC020 */
static void egg_EGG_Effect_setSpecDirAdd(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DC020(ctx, base);
}

/* 0x802D80B0 EGG::Effect::setVelocity: calls fn_802967E0; a 16-byte frame */
static void egg_EGG_Effect_setVelocity(GM_CTX) {
    I2_FN(0x802D80B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 116;
    BL(0x802D80D4u, hle_fn_802967E0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 12);
    } else {
        R(3) = 0;
    }
    do {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        R(0) = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 2) != 0) {
                break;
            }
        }
        R(0) = 1;
    } while (0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 116;
        BL(0x802D8110u, hle_fn_802967E0);
        LFS(0, R(31) + 0);
        STFS(R(3) + 132, 0);
        LFS(0, R(31) + 4);
        STFS(R(3) + 136, 0);
        LFS(0, R(31) + 8);
        STFS(R(3) + 140, 0);
    }
}

/* 0x802D8180 EGG::Effect::setRegisterColor: calls fn_802DC110; a 16-byte frame */
static void egg_EGG_Effect_setRegisterColor(GM_CTX) {
    I2_FN(0x802D8180u);
    R(4) = gm_u32(R(4) + 0);
    R(3) = R(3) + 124;
    R(0) = gm_u32(R(5) + 0);
    R(5) = R(1) + 8;
    gm_set_u32(R(1) + 12, R(4));
    R(4) = R(1) + 12;
    gm_set_u32(R(1) + 8, R(0));
    BL(0x802D81ACu, hle_fn_802DC110);
}

/* 0x802D81C0 EGG::Effect::setRegisterAlpha: calls fn_802DC1D0 */
static void egg_EGG_Effect_setRegisterAlpha(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DC1D0(ctx, base);
}

/* 0x802D81D0 EGG::Effect::setDefaultParticleSize: calls fn_802DC250 */
static void egg_EGG_Effect_setDefaultParticleSize(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DC250(ctx, base);
}

/* 0x802D81E0 EGG::Effect::setParticleScale: calls fn_802DC2B0 */
static void egg_EGG_Effect_setParticleScale(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DC2B0(ctx, base);
}

/* 0x802D81F0 EGG::Effect::setDefaultParticleRotate: calls fn_802DC310 */
static void egg_EGG_Effect_setDefaultParticleRotate(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DC310(ctx, base);
}

/* 0x802D8200 EGG::Effect::setParticleRotate: calls fn_802DC380 */
static void egg_EGG_Effect_setParticleRotate(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DC380(ctx, base);
}

/* 0x802D8210 EGG::Effect::setEmitterSize: calls fn_802DC3F0 */
static void egg_EGG_Effect_setEmitterSize(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DC3F0(ctx, base);
}

/* 0x802D8220 EGG::Effect::setLocalScale: calls fn_802DC490 */
static void egg_EGG_Effect_setLocalScale(GM_CTX) {
    R(3) = R(3) + 124;
    hle_fn_802DC490(ctx, base);
}

/* 0x802D8230 EGG::Effect::setDynamicsScale: virtual calls; a 32-byte frame */
static void egg_EGG_Effect_setDynamicsScale(GM_CTX) {
    I2_FN(0x802D8230u);
    LFS(0, F_1_F640);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(3));
    STFS(R(1) + 8, 0);
    STFS(R(1) + 12, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(4) + 0);
        LFS(0, F_0_F644);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        }
        LFS(0, F_1_19209EM07);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            LFS(1, R(1) + 8);
            LFS(0, R(4) + 0);
            FS(0, F(1) / F(0));
            STFS(R(1) + 8, 0);
        } else {
            LFS(0, F_0_F644);
            STFS(R(1) + 8, 0);
        }
        LFS(1, R(4) + 4);
        LFS(0, F_0_F644);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        }
        LFS(0, F_1_19209EM07);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            LFS(1, R(1) + 12);
            LFS(0, R(4) + 4);
            FS(0, F(1) / F(0));
            STFS(R(1) + 12, 0);
        } else {
            LFS(0, F_0_F644);
            STFS(R(1) + 12, 0);
        }
    } else {
        LFS(0, R(5) + 0);
        STFS(R(1) + 8, 0);
        LFS(0, R(5) + 4);
        STFS(R(1) + 12, 0);
    }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 132);
    ctx->ctr = R(12);
    ctx->lr = 0x802D8300u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(4) = R(1) + 8;
    R(5) = 3;
    R(12) = gm_u32(R(12) + 104);
    ctx->ctr = R(12);
    ctx->lr = 0x802D831Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x802D8330 EGG::Effect::setScale: a leaf */
static void egg_EGG_Effect_setScale(GM_CTX) {
    R(0) = gm_u32(R(3) + 40);
    STFS(R(3) + 44, 1);
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(3) + 40, R(0));
    STFS(R(3) + 48, 1);
    STFS(R(3) + 52, 1);
}

/* 0x802D8350 EGG::Effect::setScale: a leaf */
static void egg_EGG_Effect_setScale_2(GM_CTX) {
    R(0) = gm_u32(R(3) + 40);
    LFS(2, R(4) + 0);
    LFS(1, R(4) + 4);
    R(0) = R(0) | 0x4u;
    LFS(0, R(4) + 8);
    gm_set_u32(R(3) + 40, R(0));
    STFS(R(3) + 44, 2);
    STFS(R(3) + 48, 1);
    STFS(R(3) + 52, 0);
}

/* 0x802D83D0 EGG::Effect::setPtclAnim: calls fn_802967E0, hle_fn_802862B0, fn_802862A0, hle_fn_802AB4C0,
 * fn_80294B20, fn_80294FD0, hle_fn_802AB490; a 48-byte frame */
static void egg_EGG_Effect_setPtclAnim(GM_CTX) {
    I2_FN(0x802D83D0u);
    R(0) = cntlzw(R(5));
    NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(3) + 116;
    BL(0x802D8404u, hle_fn_802967E0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 12);
    } else {
        R(3) = 0;
    }
    do {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        R(0) = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 2) != 0) {
                break;
            }
        }
        R(0) = 1;
    } while (0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(28) + 116;
        BL(0x802D8440u, hle_fn_802967E0);
        BL(0x802D8444u, hle_fn_802862B0);
        R(0) = R(3) & 0xFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28) + 116;
            BL(0x802D8454u, hle_fn_802967E0);
            BL(0x802D8458u, hle_fn_802862A0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(6) = gm_u32(R(3) + 184);
                if (CMPS(R(6), 0) != 0) {
                    if (CMPS(R(29), 0) >= 0) {
                        R(5) = gm_u32(R(6) + 4);
                        R(0) = rotl32(R(29), 2) & 0x3FFFCu;
                        R(4) = R(31);
                        R(3) = R(1) + 20;
                        R(6) = R(5) + R(6);
                        { uint32_t ea_ = R(6) + 8; R(5) = ld32(base, ea_); R(6) = ea_; }
                        R(5) = R(5) + R(6);
                        R(5) = R(5) + 4;
                        R(5) = R(5) + R(0);
                        R(0) = gm_u32(R(5) + 4);
                        gm_set_u32(R(1) + 20, R(0));
                        BL(0x802D8508u, hle_fn_802AB4C0);
                        return;
                    } else {
                        NV_R(29, 0);
                        for (;;) {
                            R(4) = gm_u32(R(30) + 184);
                            R(3) = gm_u32(R(4) + 4);
                            R(5) = R(3) + 8;
                            R(0) = gm_u32(R(4) + R(5));
                            R(3) = R(4) + R(5);
                            R(3) = R(0) + R(3);
                            R(0) = gm_u16(R(3) + 4);
                            if (CMPS(R(29), R(0)) < 0) {
                                GM_LOOP();
                                R(6) = R(4) + R(5);
                                R(5) = gm_u32(R(4) + R(5));
                                R(0) = rotl32(R(29), 2) & 0x3FFFCu;
                                R(4) = R(31);
                                R(5) = R(5) + R(6);
                                R(3) = R(1) + 24;
                                R(5) = R(5) + 4;
                                R(5) = R(5) + R(0);
                                R(0) = gm_u32(R(5) + 4);
                                gm_set_u32(R(1) + 24, R(0));
                                BL(0x802D84ACu, hle_fn_802AB4C0);
                                NV_R(29, R(29) + 1);
                            } else {
                                break;
                            }
                        }
                        return;
                    }
                }
            }
        }
    }
    BL(0x802D8510u, hle_fn_80294B20);
    R(4) = R(3);
    R(3) = R(1) + 16;
    R(5) = R(28) + 4;
    R(6) = 0;
    BL(0x802D8524u, hle_fn_80294FD0);
    if (CMPS(R(29), 0) >= 0) {
        R(3) = R(1) + 8;
        R(4) = R(1) + 16;
        R(5) = R(29) & 0xFFFFu;
        BL(0x802D8588u, hle_fn_802AB490);
        R(4) = R(31);
        R(3) = R(1) + 8;
        BL(0x802D8594u, hle_fn_802AB4C0);
    } else {
        NV_R(29, 0);
        for (;;) {
            R(3) = gm_u32(R(1) + 16);
            R(0) = gm_u32(R(3) + 4);
            R(3) = R(0) + R(3);
            { uint32_t ea_ = R(3) + 8; R(0) = ld32(base, ea_); R(3) = ea_; }
            R(3) = R(0) + R(3);
            R(0) = gm_u16(R(3) + 4);
            if (CMPS(R(29), R(0)) < 0) {
                GM_LOOP();
                R(3) = R(1) + 12;
                R(4) = R(1) + 16;
                R(5) = R(29) & 0xFFFFu;
                BL(0x802D8544u, hle_fn_802AB490);
                R(4) = R(31);
                R(3) = R(1) + 12;
                BL(0x802D8550u, hle_fn_802AB4C0);
                NV_R(29, R(29) + 1);
            } else {
                return;
            }
        }
    }
}

/* 0x802D8950: calls fn_802D94E0, fn_802BA330, __dl__FPv; virtual calls; a 16-byte frame */
static void egg_d8950(GM_CTX) {
    I2_FN(0x802D8950u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = GM_HA(VT_80350858);
        R(12) = VT_80350858;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802D898Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(30) + 16);
            BL(0x802D89A0u, hle_fn_802D94E0);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x802D89ACu, hle_fn_802BA330);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802D89BCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802D8A00: calls fn_80286630, fn_802D9770, fn_80286A30, fn_80286AC0; a 32-byte frame */
static void egg_d8a00(GM_CTX) {
    I2_FN(0x802D8A00u);
    NV_R(27, R(3));
    BL(0x802D8A1Cu, hle_fn_80286630);
    R(0) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x802D8A34u, hle_fn_802D9770);
        NV_R(31, R(3));
        NV_R(29, 0);
        for (;;) {
            if (CMPS(R(29), R(31)) < 0) {
                GM_LOOP();
                R(0) = gm_u32(R(27) + 20);
                R(3) = R(30);
                NV_R(28, R(0) |R(29));
                R(4) = R(28);
                BL(0x802D8A54u, hle_fn_80286A30);
                R(3) = R(30);
                R(4) = R(28);
                BL(0x802D8A60u, hle_fn_80286AC0);
                NV_R(29, R(29) + 1);
            } else {
                R(11) = R(1) + 32;
                return;
            }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x802D8A90: calls fn_80286630, fn_802D9770, fn_80286B70; a 32-byte frame */
static void egg_d8a90(GM_CTX) {
    I2_FN(0x802D8A90u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x802D8AB0u, hle_fn_80286630);
    R(0) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
    NV_R(30, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        BL(0x802D8AC8u, hle_fn_802D9770);
        NV_R(31, R(3));
        NV_R(29, 0);
        for (;;) {
            if (CMPS(R(29), R(31)) < 0) {
                GM_LOOP();
                R(0) = gm_u32(R(27) + 20);
                R(3) = R(30);
                R(5) = R(28);
                R(4) = R(0) |R(29);
                BL(0x802D8AE8u, hle_fn_80286B70);
                NV_R(29, R(29) + 1);
            } else {
                R(11) = R(1) + 32;
                return;
            }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x802D94E0: a leaf */
static void egg_d94e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 44);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = 0;
    gm_set_u32(R(3) + R(0), R(4));
}

/* 0x802D9770: a leaf */
static void egg_d9770(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
}

/* 0x802D98B0: a leaf */
static void egg_d98b0(GM_CTX) {
    { uint32_t ea_ = R(4) - 32; R(5) = ld32(base, ea_); R(4) = ea_; }
    if (CMPS(R(5), 0) == 0) {
        R(0) = gm_u32(R(4) + 4);
        gm_set_u32(R(3) + 44, R(0));
    } else {
        R(0) = gm_u32(R(4) + 4);
        gm_set_u32(R(5) + 4, R(0));
    }
    R(5) = gm_u32(R(4) + 4);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u32(R(4) + 0);
        gm_set_u32(R(5) + 0, R(0));
    }
    R(6) = gm_u32(R(4) + 8);
    R(5) = 0;
    if (CMPS(R(6), 0) != 0) {
        R(0) = gm_u8(R(6) + 20);
        if (CMPS(R(0), 0) == 0) {
            R(5) = R(6);
        }
    }
    R(7) = gm_u32(R(4) + 12);
    R(6) = 0;
    if (CMPS(R(7), 0) != 0) {
        R(0) = gm_u8(R(7) + 20);
        if (CMPS(R(0), 0) == 0) {
            R(6) = R(7);
        }
    }
    if (CMPS(R(5), 0) == 0) {
        if (CMPS(R(6), 0) == 0) {
            R(5) = gm_u32(R(3) + 48);
            if (CMPS(R(5), 0) != 0) {
                gm_set_u32(R(5) + 0, R(4));
            }
            R(5) = gm_u32(R(3) + 48);
            R(0) = 0;
            gm_set_u32(R(4) + 4, R(5));
            gm_set_u32(R(4) + 0, R(0));
            gm_set_u8(R(4) + 20, R(0));
            gm_set_u32(R(3) + 48, R(4));
        } else {
            R(7) = gm_u32(R(6) + 0);
            if (CMPS(R(7), 0) == 0) {
                gm_set_u32(R(3) + 48, R(4));
            } else {
                gm_set_u32(R(7) + 4, R(4));
            }
            R(3) = gm_u32(R(6) + 4);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(3) + 0, R(4));
            }
            R(3) = gm_u32(R(6) + 0);
            R(0) = 0;
            gm_set_u32(R(4) + 0, R(3));
            R(7) = gm_u32(R(4) + 16);
            R(3) = gm_u32(R(6) + 4);
            gm_set_u32(R(4) + 4, R(3));
            R(3) = gm_u32(R(6) + 16);
            R(3) = R(3) + R(7);
            gm_set_u8(R(4) + 20, R(0));
            R(0) = R(3) + 32;
            gm_set_u32(R(4) + 16, R(0));
            R(0) = gm_u32(R(6) + 12);
            gm_set_u32(R(4) + 12, R(0));
            R(3) = gm_u32(R(6) + 12);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(3) + 8, R(5));
            }
        }
    } else {
        if (CMPS(R(6), 0) == 0) {
            R(3) = gm_u32(R(5) + 16);
            R(0) = gm_u32(R(4) + 16);
            R(3) = R(0) + R(3);
            R(0) = R(3) + 32;
            gm_set_u32(R(5) + 16, R(0));
            R(0) = gm_u32(R(4) + 12);
            gm_set_u32(R(5) + 12, R(0));
            R(3) = gm_u32(R(4) + 12);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(3) + 8, R(5));
            }
        } else {
            R(7) = gm_u32(R(6) + 0);
            if (CMPS(R(7), 0) == 0) {
                R(0) = gm_u32(R(6) + 4);
                gm_set_u32(R(3) + 48, R(0));
            } else {
                R(0) = gm_u32(R(6) + 4);
                gm_set_u32(R(7) + 4, R(0));
            }
            R(3) = gm_u32(R(6) + 4);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(6) + 0);
                gm_set_u32(R(3) + 0, R(0));
            }
            R(3) = gm_u32(R(4) + 16);
            R(0) = gm_u32(R(6) + 16);
            R(4) = gm_u32(R(5) + 16);
            R(0) = R(3) + R(0);
            R(3) = R(0) + R(4);
            R(0) = R(3) + 64;
            gm_set_u32(R(5) + 16, R(0));
            R(0) = gm_u32(R(6) + 12);
            gm_set_u32(R(5) + 12, R(0));
            R(3) = gm_u32(R(6) + 12);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(3) + 8, R(5));
            }
        }
    }
}

/* 0x802D9A80: a leaf */
static void egg_d9a80(GM_CTX) {
    R(3) = gm_u32(R(3) + 32);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u16(R(3) + 12);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9AA0: a leaf */
static void egg_d9aa0(GM_CTX) {
    R(3) = gm_u32(R(3) + 32);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u16(R(3) + 24);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9AC0: a leaf */
static void egg_d9ac0(GM_CTX) {
    R(4) = gm_u32(R(3) + 32);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u16(R(4) + 24);
        R(0) = gm_u16(R(4) + 12);
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9AF0: calls fn_80228F80, fn_80228DF0; a 16-byte frame */
static void egg_d9af0(GM_CTX) {
    I2_FN(0x802D9AF0u);
    NV_R(30, R(4));
    NV_R(31, gm_u32(R(3) + 32));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31) + 16;
        BL(0x802D9B1Cu, hle_fn_80228F80);
        R(4) = R(30);
        R(3) = R(31) + 4;
        BL(0x802D9B28u, hle_fn_80228DF0);
    }
}

/* 0x802D9BF0: a leaf */
static void egg_d9bf0(GM_CTX) {
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u16(R(3) + 12);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9C10: a leaf */
static void egg_d9c10(GM_CTX) {
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u16(R(3) + 24);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9C30: a leaf */
static void egg_d9c30(GM_CTX) {
    R(4) = gm_u32(R(3) + 24);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u16(R(4) + 24);
        R(0) = gm_u16(R(4) + 12);
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9C60: calls fn_80228F80, fn_80228DF0; a 16-byte frame */
static void egg_d9c60(GM_CTX) {
    I2_FN(0x802D9C60u);
    NV_R(30, R(4));
    NV_R(31, gm_u32(R(3) + 24));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31) + 16;
        BL(0x802D9C8Cu, hle_fn_80228F80);
        R(4) = R(30);
        R(3) = R(31) + 4;
        BL(0x802D9C98u, hle_fn_80228DF0);
    }
}

/* 0x802D9D60: a leaf */
static void egg_d9d60(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u16(R(3) + 12);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9D80: a leaf */
static void egg_d9d80(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u16(R(3) + 24);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9DA0: a leaf */
static void egg_d9da0(GM_CTX) {
    R(4) = gm_u32(R(3) + 16);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u16(R(4) + 24);
        R(0) = gm_u16(R(4) + 12);
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9DD0: calls fn_80228F80, fn_80228DF0; a 16-byte frame */
static void egg_d9dd0(GM_CTX) {
    I2_FN(0x802D9DD0u);
    NV_R(30, R(4));
    NV_R(31, gm_u32(R(3) + 16));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31) + 16;
        BL(0x802D9DFCu, hle_fn_80228F80);
        R(4) = R(30);
        R(3) = R(31) + 4;
        BL(0x802D9E08u, hle_fn_80228DF0);
    }
}

/* 0x802D9ED0: a leaf */
static void egg_d9ed0(GM_CTX) {
    R(3) = gm_u32(R(3) + 8);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u16(R(3) + 12);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9EF0: a leaf */
static void egg_d9ef0(GM_CTX) {
    R(3) = gm_u32(R(3) + 8);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u16(R(3) + 24);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9F10: a leaf */
static void egg_d9f10(GM_CTX) {
    R(4) = gm_u32(R(3) + 8);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u16(R(4) + 24);
        R(0) = gm_u16(R(4) + 12);
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
}

/* 0x802D9F40: calls fn_80228F80, fn_80228DF0; a 16-byte frame */
static void egg_d9f40(GM_CTX) {
    I2_FN(0x802D9F40u);
    NV_R(30, R(4));
    NV_R(31, gm_u32(R(3) + 8));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31) + 16;
        BL(0x802D9F6Cu, hle_fn_80228F80);
        R(4) = R(30);
        R(3) = R(31) + 4;
        BL(0x802D9F78u, hle_fn_80228DF0);
    }
}

/* 0x802DA2D0: calls __dl__FPv; a 16-byte frame */
static void egg_da2d0(GM_CTX) {
    I2_FN(0x802DA2D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x802DA2F8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x802DA3B0: calls fn_80228F80, fn_802BA330, __dl__FPv; virtual calls; a 16-byte frame */
static void egg_da3b0(GM_CTX) {
    I2_FN(0x802DA3B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 16);
        R(4) = GM_HA(VT_80350928);
        R(4) = VT_80350928;
        gm_set_u32(R(3) + 0, R(4));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(4) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 20);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) != 0) {
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x802DA41Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = GM_HA(D_80424CE8);
        R(4) = R(30);
        R(3) = D_80424CE8;
        BL(0x802DA42Cu, hle_fn_80228F80);
        R(3) = R(30);
        R(4) = 0;
        BL(0x802DA438u, hle_fn_802BA330);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802DA448u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802DA600: calls fn_802DBC20, hle_fn_80285880, __dl__FPv; a 16-byte frame */
static void egg_da600(GM_CTX) {
    I2_FN(0x802DA600u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 160;
        BL(0x802DA630u, hle_fn_802DBC20);
        R(3) = R(30);
        R(4) = 0;
        BL(0x802DA63Cu, hle_fn_80285880);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802DA64Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802DA9C0: calls hle_fn_80287190, __dl__FPv; a 16-byte frame */
static void egg_da9c0(GM_CTX) {
    I2_FN(0x802DA9C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x802DA9ECu, hle_fn_80287190);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802DA9FCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802DAD20: calls fn_802DBFB0, fn_80289070, PSMTXInverse, PSMTXMultVec, fn_802E8608, atan2; a
 * 128-byte frame */
static void egg_dad20(GM_CTX) {
    I2_FN(0x802DAD20u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 340);
    BL(0x802DAD40u, hle_fn_802DBFB0);
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = R(1) + 24;
    BL(0x802DAD50u, hle_fn_80289070);
    LFS(0, F_0_F650);
    R(3) = R(1) + 24;
    STFS(R(1) + 36, 0);
    R(4) = R(1) + 72;
    STFS(R(1) + 52, 0);
    STFS(R(1) + 68, 0);
    BL(0x802DAD6Cu, PSMTXInverse_801C07A0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        R(3) = R(1) + 72;
        R(5) = R(1) + 8;
        BL(0x802DAD84u, PSMTXMultVec_801C1160);
        LFS(1, R(1) + 12);
        BL(0x802DAD8Cu, fn_802E8608);
        F(0) = frsp(F(1));
        STFS(R(30) + 132, 0);
        LFS(2, R(1) + 16);
        LFS(1, R(1) + 8);
        BL(0x802DADA0u, atan2_802E8610);
        F(1) = frsp(F(1));
        LFS(0, F_0_F650);
        STFS(R(30) + 140, 0);
        STFS(R(30) + 136, 1);
    }
}

/* 0x802DADD0: calls fn_802DBFB0, fn_80289070, fn_802382B0, PSMTXMultVec, PSVECNormalize,
 * PSMTXInverse, fn_802E8608, atan2; a 192-byte frame */
static void egg_dadd0(GM_CTX) {
    I2_FN(0x802DADD0u);
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(3) + 184));
    R(3) = gm_u32(R(3) + 340);
    BL(0x802DADF8u, hle_fn_802DBFB0);
    LFS(1, F_0_F650);
    NV_R(31, R(3));
    LFS(0, F_1_F654);
    R(3) = R(29);
    STFS(R(1) + 20, 1);
    R(4) = R(1) + 32;
    STFS(R(1) + 24, 0);
    STFS(R(1) + 28, 1);
    BL(0x802DAE1Cu, hle_fn_80289070);
    LFS(1, F_0_F650);
    R(3) = R(1) + 128;
    STFS(R(1) + 44, 1);
    LFS(0, F_40_7437);
    STFS(R(1) + 60, 1);
    STFS(R(1) + 76, 1);
    LFS(3, R(30) + 100);
    LFS(2, R(30) + 96);
    LFS(1, R(30) + 92);
    FS(3, F(0) * F(3));
    FS(2, F(0) * F(2));
    FS(1, F(0) * F(1));
    BL(0x802DAE50u, hle_fn_802382B0);
    R(4) = R(1) + 20;
    R(3) = R(1) + 128;
    R(5) = R(4);
    BL(0x802DAE60u, PSMTXMultVec_801C1160);
    R(4) = R(1) + 20;
    R(3) = R(1) + 32;
    R(5) = R(4);
    BL(0x802DAE70u, PSMTXMultVec_801C1160);
    NV_R(30, R(1) + 20);
    { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
    R(3) = R(30);
    R(4) = R(30);
    { double a_ = frsp(F(1) + F(0)), b_ = frsp(ctx->ps1[1] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(30) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = (R(30) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (R(31) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
    { double a_ = frsp(F(1) + F(0)), b_ = frsp(ctx->ps1[1] + ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
    { uint32_t ea_ = (R(30) + 8); psq_st(ctx, base, 0, ea_, 1, 0); }
    BL(0x802DAEA0u, PSVECNormalize_801C1470);
    R(3) = R(1) + 32;
    R(4) = R(1) + 80;
    BL(0x802DAEACu, PSMTXInverse_801C07A0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(30);
        R(3) = R(1) + 80;
        R(5) = R(1) + 8;
        BL(0x802DAEC4u, PSMTXMultVec_801C1160);
        LFS(1, R(1) + 12);
        BL(0x802DAECCu, fn_802E8608);
        F(0) = frsp(F(1));
        STFS(R(29) + 132, 0);
        LFS(2, R(1) + 16);
        LFS(1, R(1) + 8);
        BL(0x802DAEE0u, atan2_802E8610);
        F(1) = frsp(F(1));
        LFS(0, F_0_F650);
        STFS(R(29) + 140, 0);
        STFS(R(29) + 136, 1);
    }
}

/* 0x802DAF10: a leaf */
static void egg_daf10(GM_CTX) {
    R(0) = gm_u32(R(3) + 36);
    R(6) = R(0) & 0xFFu;
    CR0(ctx, R(6));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(4) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        LFS(0, R(4) + 8);
        STFS(R(3) + 76, 1);
        STFS(R(3) + 92, 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(0) & 0xFDFFFFFFu;
            gm_set_u32(R(3) + 36, R(0));
        }
    } else {
        if (CMPU(R(6), 0x1u) == 0) {
            LFS(0, R(4) + 0);
            STFS(R(3) + 76, 0);
        } else {
            if (CMPU(R(6), 0x5u) == 0) {
                LFS(2, R(4) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                LFS(1, R(4) + 4);
                LFS(0, R(4) + 8);
                STFS(R(3) + 76, 2);
                STFS(R(3) + 80, 1);
                STFS(R(3) + 84, 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(0) & 0xFDFFFFFFu;
                    gm_set_u32(R(3) + 36, R(0));
                }
            } else {
                if (CMPU(R(6), 0x7u) == 0) {
                    LFS(2, R(4) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    LFS(1, R(4) + 4);
                    LFS(0, R(4) + 8);
                    STFS(R(3) + 76, 2);
                    STFS(R(3) + 92, 1);
                    STFS(R(3) + 96, 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(0) & 0xFDFFFFFFu;
                        gm_set_u32(R(3) + 36, R(0));
                    }
                } else {
                    if (CMPU(R(6), 0x8u) == 0) {
                        LFS(2, R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                        LFS(1, R(4) + 4);
                        LFS(0, R(4) + 8);
                        STFS(R(3) + 76, 2);
                        STFS(R(3) + 92, 1);
                        STFS(R(3) + 96, 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = R(0) & 0xFDFFFFFFu;
                            gm_set_u32(R(3) + 36, R(0));
                        }
                    } else {
                        if (CMPU(R(6), 0xAu) == 0) {
                            LFS(2, R(4) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                            LFS(1, R(4) + 4);
                            LFS(0, R(4) + 8);
                            STFS(R(3) + 76, 2);
                            STFS(R(3) + 92, 1);
                            STFS(R(3) + 96, 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = R(0) & 0xFDFFFFFFu;
                                gm_set_u32(R(3) + 36, R(0));
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x802DB080: calls hle_fn_802919B0, __dl__FPv; a 16-byte frame */
static void egg_db080(GM_CTX) {
    I2_FN(0x802DB080u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x802DB0ACu, hle_fn_802919B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802DB0BCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802DB140: calls hle_fn_80292B20, __dl__FPv; a 16-byte frame */
static void egg_db140(GM_CTX) {
    I2_FN(0x802DB140u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x802DB16Cu, hle_fn_80292B20);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x802DB17Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x802DB870: virtual calls; a 16-byte frame */
static void egg_db870(GM_CTX) {
    I2_FN(0x802DB870u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x802DB8A4u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(0) = 0;
    gm_set_u32(R(31) + 8, R(0));
}

/* 0x802DB910: a leaf */
static void egg_db910(GM_CTX) {
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 2) == 0) {
        R(12) = (uint32_t)(int16_t)gm_u16(R(4) + 0);
        R(11) = gm_u8(R(4) + 2);
        R(10) = gm_u8(R(4) + 3);
        R(9) = gm_u8(R(4) + 4);
        R(8) = gm_u8(R(4) + 5);
        R(7) = gm_u8(R(4) + 6);
        R(6) = gm_u8(R(4) + 7);
        R(5) = gm_u8(R(4) + 8);
        R(0) = gm_u8(R(4) + 9);
        gm_set_u16(R(3) + 32, R(12));
        gm_set_u8(R(3) + 34, R(11));
        gm_set_u8(R(3) + 35, R(10));
        gm_set_u8(R(3) + 36, R(9));
        gm_set_u8(R(3) + 37, R(8));
        gm_set_u8(R(3) + 38, R(7));
        gm_set_u8(R(3) + 39, R(6));
        gm_set_u8(R(3) + 40, R(5));
        gm_set_u8(R(3) + 41, R(0));
    }
}

/* 0x802DBA60: calls fn_802967E0; virtual calls; a 16-byte frame */
static void egg_dba60(GM_CTX) {
    I2_FN(0x802DBA60u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ctx->lr = 0x802DBA88u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 2;
        gm_set_u32(R(31) + 8, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(31) + 8, R(0));
        R(3) = gm_u32(R(31) + 4);
        R(4) = R(31) + 20;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 136);
        ctx->ctr = R(12);
        ctx->lr = 0x802DBAB0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = gm_u32(R(31) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 148);
        ctx->ctr = R(12);
        ctx->lr = 0x802DBAC4u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = gm_u32(R(31) + 4);
    R(3) = R(3) + 116;
    BL(0x802DBADCu, hle_fn_802967E0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 12);
    } else {
        R(0) = 0;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(3) = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) != 0) {
            return;
        }
    }
    R(3) = 1;
}

/* 0x802DBC90: a leaf */
static void egg_dbc90(GM_CTX) {
    R(3) = gm_u16(R(3) + 12);
}

/* ================================================================== EGG::Effect's recursive emitter setters (by use: the ERecursive helpers its setters call) */

/* 0x802DBCA0: calls fn_802DC5D0; a 16-byte frame */
static void egg_dbca0(GM_CTX) {
    I2_FN(0x802DBCA0u);
    NV_R(31, R(4));
    R(4) = 1;
    NV_R(30, R(3));
    BL(0x802DBCC4u, hle_fn_802DC5D0);
    gm_set_u16(R(30) + 12, R(31));
}

/* 0x802DBCE0: a leaf */
static void egg_dbce0(GM_CTX) {
    LFS(1, R(3) + 16);
}

/* 0x802DBCF0: calls fn_802DC5D0; a 32-byte frame */
static void egg_dbcf0(GM_CTX) {
    I2_FN(0x802DBCF0u);
    R(5) = R(4);
    R(4) = 2;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    BL(0x802DBD18u, hle_fn_802DC5D0);
    STFS(R(31) + 16, 31);
}

/* 0x802DBD40: a leaf */
static void egg_dbd40(GM_CTX) {
    R(3) = gm_u16(R(3) + 20);
}

/* 0x802DBD50: calls fn_802DC5D0; a 16-byte frame */
static void egg_dbd50(GM_CTX) {
    I2_FN(0x802DBD50u);
    NV_R(31, R(4));
    R(4) = 4;
    NV_R(30, R(3));
    BL(0x802DBD74u, hle_fn_802DC5D0);
    gm_set_u16(R(30) + 20, R(31));
}

/* 0x802DBD90: a leaf */
static void egg_dbd90(GM_CTX) {
    R(3) = gm_u16(R(3) + 22);
}

/* 0x802DBDA0: calls fn_802DC5D0; a 16-byte frame */
static void egg_dbda0(GM_CTX) {
    I2_FN(0x802DBDA0u);
    NV_R(31, R(4));
    R(4) = 8;
    NV_R(30, R(3));
    BL(0x802DBDC4u, hle_fn_802DC5D0);
    gm_set_u16(R(30) + 22, R(31));
}

/* 0x802DBDE0: a leaf */
static void egg_dbde0(GM_CTX) {
    R(0) = gm_u8(R(3) + 24);
    R(3) = (uint32_t)(int8_t)R(0);
}

/* 0x802DBDF0: calls fn_802DC5D0; a 16-byte frame */
static void egg_dbdf0(GM_CTX) {
    I2_FN(0x802DBDF0u);
    NV_R(31, R(4));
    R(4) = 16;
    NV_R(30, R(3));
    BL(0x802DBE14u, hle_fn_802DC5D0);
    gm_set_u8(R(30) + 24, R(31));
}

/* 0x802DBE30: a leaf */
static void egg_dbe30(GM_CTX) {
    LFS(1, R(3) + 28);
}

/* 0x802DBE40: calls fn_802DC5D0; a 32-byte frame */
static void egg_dbe40(GM_CTX) {
    I2_FN(0x802DBE40u);
    R(5) = R(4);
    R(4) = 32;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    BL(0x802DBE68u, hle_fn_802DC5D0);
    STFS(R(31) + 28, 31);
}

/* 0x802DBE90: a leaf */
static void egg_dbe90(GM_CTX) {
    LFS(1, R(3) + 32);
}

/* 0x802DBEA0: calls fn_802DC5D0; a 32-byte frame */
static void egg_dbea0(GM_CTX) {
    I2_FN(0x802DBEA0u);
    R(5) = R(4);
    R(4) = 64;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    BL(0x802DBEC8u, hle_fn_802DC5D0);
    STFS(R(31) + 32, 31);
}

/* 0x802DBEF0: a leaf */
static void egg_dbef0(GM_CTX) {
    LFS(1, R(3) + 36);
}

/* 0x802DBF00: calls fn_802DC5D0; a 32-byte frame */
static void egg_dbf00(GM_CTX) {
    I2_FN(0x802DBF00u);
    R(5) = R(4);
    R(4) = 128;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    BL(0x802DBF28u, hle_fn_802DC5D0);
    STFS(R(31) + 36, 31);
}

/* 0x802DBF50: a leaf */
static void egg_dbf50(GM_CTX) {
    LFS(1, R(3) + 40);
}

/* 0x802DBF60: calls fn_802DC5D0; a 32-byte frame */
static void egg_dbf60(GM_CTX) {
    I2_FN(0x802DBF60u);
    R(5) = R(4);
    R(4) = 256;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    BL(0x802DBF88u, hle_fn_802DC5D0);
    STFS(R(31) + 40, 31);
}

/* 0x802DBFB0: a leaf */
static void egg_dbfb0(GM_CTX) {
    R(3) = R(3) + 44;
}

/* 0x802DBFC0: calls fn_802DC5D0; a 16-byte frame */
static void egg_dbfc0(GM_CTX) {
    I2_FN(0x802DBFC0u);
    NV_R(31, R(4));
    R(4) = 512;
    NV_R(30, R(3));
    BL(0x802DBFE4u, hle_fn_802DC5D0);
    LFS(2, R(31) + 0);
    LFS(1, R(31) + 4);
    LFS(0, R(31) + 8);
    STFS(R(30) + 44, 2);
    STFS(R(30) + 48, 1);
    STFS(R(30) + 52, 0);
}

/* 0x802DC020: calls fn_802DC5D0; a 16-byte frame */
static void egg_dc020(GM_CTX) {
    I2_FN(0x802DC020u);
    NV_R(31, R(4));
    R(4) = 1024;
    NV_R(30, R(3));
    BL(0x802DC044u, hle_fn_802DC5D0);
    LFS(2, R(31) + 0);
    LFS(1, R(31) + 4);
    LFS(0, R(31) + 8);
    STFS(R(30) + 56, 2);
    STFS(R(30) + 60, 1);
    STFS(R(30) + 64, 0);
}

/* 0x802DC080: a leaf */
static void egg_dc080(GM_CTX) {
    R(3) = R(3) + 68;
}

/* 0x802DC090: calls fn_802DC5D0; a 16-byte frame */
static void egg_dc090(GM_CTX) {
    I2_FN(0x802DC090u);
    NV_R(31, R(4));
    R(4) = 4096;
    NV_R(30, R(3));
    BL(0x802DC0B4u, hle_fn_802DC5D0);
    R(5) = gm_u8(R(31) + 0);
    R(4) = gm_u8(R(31) + 1);
    R(3) = gm_u8(R(31) + 2);
    R(0) = gm_u8(R(31) + 3);
    gm_set_u8(R(30) + 68, R(5));
    gm_set_u8(R(30) + 69, R(4));
    gm_set_u8(R(30) + 70, R(3));
    gm_set_u8(R(30) + 71, R(0));
}

/* 0x802DC0F0: a leaf */
static void egg_dc0f0(GM_CTX) {
    R(5) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(5);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 72;
}

/* 0x802DC110: calls fn_802DC5D0; a 32-byte frame */
static void egg_dc110(GM_CTX) {
    I2_FN(0x802DC110u);
    R(0) = 8192;
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = R(7);
    NV_R(29, R(4));
    { uint32_t s_ = R(6) & 63; R(4) = s_ > 31 ? 0 : R(0) << s_; }
    NV_R(28, R(3));
    BL(0x802DC14Cu, hle_fn_802DC5D0);
    R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(3) = gm_u8(R(29) + 0);
    R(4) = R(28) + R(0);
    R(0) = gm_u8(R(29) + 1);
    gm_set_u8(R(4) + 72, R(3));
    R(3) = gm_u8(R(29) + 2);
    gm_set_u8(R(4) + 73, R(0));
    R(0) = gm_u8(R(30) + 0);
    gm_set_u8(R(4) + 74, R(3));
    R(3) = gm_u8(R(30) + 1);
    gm_set_u8(R(4) + 76, R(0));
    R(0) = gm_u8(R(30) + 2);
    gm_set_u8(R(4) + 77, R(3));
    gm_set_u8(R(4) + 78, R(0));
}

/* 0x802DC1B0: a leaf */
static void egg_dc1b0(GM_CTX) {
    R(5) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(5);
    R(3) = R(3) + R(0);
    R(3) = gm_u8(R(3) + 75);
}

/* 0x802DC1D0: calls fn_802DC5D0; a 32-byte frame */
static void egg_dc1d0(GM_CTX) {
    I2_FN(0x802DC1D0u);
    R(8) = 0x10000u;
    R(0) = R(8) - 32768;
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = R(7);
    NV_R(29, R(4));
    { uint32_t s_ = R(6) & 63; R(4) = s_ > 31 ? 0 : R(0) << s_; }
    NV_R(28, R(3));
    BL(0x802DC210u, hle_fn_802DC5D0);
    R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(3) = R(28) + R(0);
    gm_set_u8(R(3) + 75, R(29));
    gm_set_u8(R(3) + 79, R(30));
}

/* 0x802DC240: a leaf */
static void egg_dc240(GM_CTX) {
    R(3) = R(3) + 88;
}

/* 0x802DC250: calls fn_802DC5D0; a 16-byte frame */
static void egg_dc250(GM_CTX) {
    I2_FN(0x802DC250u);
    NV_R(31, R(4));
    R(4) = 0x20000u;
    NV_R(30, R(3));
    BL(0x802DC274u, hle_fn_802DC5D0);
    LFS(1, R(31) + 0);
    LFS(0, R(31) + 4);
    STFS(R(30) + 88, 1);
    STFS(R(30) + 92, 0);
}

/* 0x802DC2A0: a leaf */
static void egg_dc2a0(GM_CTX) {
    R(3) = R(3) + 96;
}

/* 0x802DC2B0: calls fn_802DC5D0; a 16-byte frame */
static void egg_dc2b0(GM_CTX) {
    I2_FN(0x802DC2B0u);
    NV_R(31, R(4));
    R(4) = 0x40000u;
    NV_R(30, R(3));
    BL(0x802DC2D4u, hle_fn_802DC5D0);
    LFS(1, R(31) + 0);
    LFS(0, R(31) + 4);
    STFS(R(30) + 96, 1);
    STFS(R(30) + 100, 0);
}

/* 0x802DC300: a leaf */
static void egg_dc300(GM_CTX) {
    R(3) = R(3) + 104;
}

/* 0x802DC310: calls fn_802DC5D0; a 16-byte frame */
static void egg_dc310(GM_CTX) {
    I2_FN(0x802DC310u);
    NV_R(31, R(4));
    R(4) = 0x80000u;
    NV_R(30, R(3));
    BL(0x802DC334u, hle_fn_802DC5D0);
    LFS(2, R(31) + 0);
    LFS(1, R(31) + 4);
    LFS(0, R(31) + 8);
    STFS(R(30) + 104, 2);
    STFS(R(30) + 108, 1);
    STFS(R(30) + 112, 0);
}

/* 0x802DC370: a leaf */
static void egg_dc370(GM_CTX) {
    R(3) = R(3) + 116;
}

/* 0x802DC380: calls fn_802DC5D0; a 16-byte frame */
static void egg_dc380(GM_CTX) {
    I2_FN(0x802DC380u);
    NV_R(31, R(4));
    R(4) = 0x100000u;
    NV_R(30, R(3));
    BL(0x802DC3A4u, hle_fn_802DC5D0);
    LFS(2, R(31) + 0);
    LFS(1, R(31) + 4);
    LFS(0, R(31) + 8);
    STFS(R(30) + 116, 2);
    STFS(R(30) + 120, 1);
    STFS(R(30) + 124, 0);
}

/* 0x802DC3E0: a leaf */
static void egg_dc3e0(GM_CTX) {
    R(3) = R(3) + 128;
}

/* 0x802DC3F0: calls fn_802DC5D0, fn_802DC620; a 32-byte frame */
static void egg_dc3f0(GM_CTX) {
    I2_FN(0x802DC3F0u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = R(31);
    NV_R(29, R(4));
    R(4) = 0x10000000u;
    NV_R(28, R(3));
    BL(0x802DC428u, hle_fn_802DC5D0);
    R(3) = R(28);
    R(5) = R(30);
    R(6) = R(31);
    R(4) = 0x20000000u;
    BL(0x802DC43Cu, hle_fn_802DC620);
    LFS(2, R(29) + 0);
    LFS(1, R(29) + 4);
    LFS(0, R(29) + 8);
    STFS(R(28) + 128, 2);
    STFS(R(28) + 132, 1);
    STFS(R(28) + 136, 0);
}

/* 0x802DC480: a leaf */
static void egg_dc480(GM_CTX) {
    R(3) = R(3) + 140;
}

/* 0x802DC490: calls fn_802DC5D0; a 16-byte frame */
static void egg_dc490(GM_CTX) {
    I2_FN(0x802DC490u);
    NV_R(31, R(4));
    R(4) = 0x40000000u;
    NV_R(30, R(3));
    BL(0x802DC4B4u, hle_fn_802DC5D0);
    LFS(2, R(31) + 0);
    LFS(1, R(31) + 4);
    LFS(0, R(31) + 8);
    STFS(R(30) + 140, 2);
    STFS(R(30) + 144, 1);
    STFS(R(30) + 148, 0);
}

/* 0x802DC4F0: a leaf */
static void egg_dc4f0(GM_CTX) {
    LFS(0, F_0_F678);
    R(0) = 0;
    STFS(R(3) + 16, 0);
    STFS(R(3) + 28, 0);
    STFS(R(3) + 32, 0);
    STFS(R(3) + 36, 0);
    STFS(R(3) + 40, 0);
    STFS(R(3) + 44, 0);
    STFS(R(3) + 48, 0);
    STFS(R(3) + 52, 0);
    STFS(R(3) + 56, 0);
    STFS(R(3) + 60, 0);
    STFS(R(3) + 64, 0);
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u16(R(3) + 12, R(0));
    gm_set_u16(R(3) + 20, R(0));
    gm_set_u16(R(3) + 22, R(0));
    gm_set_u8(R(3) + 24, R(0));
    gm_set_u8(R(3) + 68, R(0));
    gm_set_u8(R(3) + 69, R(0));
    gm_set_u8(R(3) + 70, R(0));
    gm_set_u8(R(3) + 71, R(0));
    gm_set_u8(R(3) + 72, R(0));
    gm_set_u8(R(3) + 73, R(0));
    gm_set_u8(R(3) + 74, R(0));
    gm_set_u8(R(3) + 75, R(0));
    gm_set_u8(R(3) + 76, R(0));
    gm_set_u8(R(3) + 77, R(0));
    gm_set_u8(R(3) + 78, R(0));
    gm_set_u8(R(3) + 79, R(0));
    gm_set_u8(R(3) + 80, R(0));
    gm_set_u8(R(3) + 81, R(0));
    gm_set_u8(R(3) + 82, R(0));
    gm_set_u8(R(3) + 83, R(0));
    gm_set_u8(R(3) + 84, R(0));
    gm_set_u8(R(3) + 85, R(0));
    gm_set_u8(R(3) + 86, R(0));
    gm_set_u8(R(3) + 87, R(0));
    STFS(R(3) + 88, 0);
    STFS(R(3) + 92, 0);
    STFS(R(3) + 96, 0);
    STFS(R(3) + 100, 0);
    STFS(R(3) + 104, 0);
    STFS(R(3) + 108, 0);
    STFS(R(3) + 112, 0);
    STFS(R(3) + 128, 0);
    STFS(R(3) + 132, 0);
    STFS(R(3) + 136, 0);
    STFS(R(3) + 140, 0);
    STFS(R(3) + 144, 0);
    STFS(R(3) + 148, 0);
}

/* 0x802DC5D0: a leaf */
static void egg_dc5d0(GM_CTX) {
    R(0) = R(5) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = R(0) & ~R(4);
        gm_set_u32(R(3) + 4, R(0));
    } else {
        R(0) = gm_u32(R(3) + 4);
        R(0) = R(0) |R(4);
        gm_set_u32(R(3) + 4, R(0));
    }
    R(0) = R(5) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 8);
        R(0) = R(0) & ~R(4);
        gm_set_u32(R(3) + 8, R(0));
    } else {
        R(0) = gm_u32(R(3) + 8);
        R(0) = R(0) |R(4);
        gm_set_u32(R(3) + 8, R(0));
    }
}

/* 0x802DC620: a leaf */
static void egg_dc620(GM_CTX) {
    R(0) = R(6) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = R(0) & ~R(4);
        gm_set_u32(R(3) + 4, R(0));
    } else {
        if (CMPS(R(5), 0) == 0) {
            R(0) = gm_u32(R(3) + 4);
            R(0) = R(0) & ~R(4);
            gm_set_u32(R(3) + 4, R(0));
        } else {
            R(0) = gm_u32(R(3) + 4);
            R(0) = R(0) |R(4);
            gm_set_u32(R(3) + 4, R(0));
        }
    }
    R(0) = R(6) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 8);
        R(0) = R(0) & ~R(4);
        gm_set_u32(R(3) + 8, R(0));
    } else {
        if (CMPS(R(5), 0) == 0) {
            R(0) = gm_u32(R(3) + 8);
            R(0) = R(0) & ~R(4);
            gm_set_u32(R(3) + 8, R(0));
        } else {
            R(0) = gm_u32(R(3) + 8);
            R(0) = R(0) |R(4);
            gm_set_u32(R(3) + 8, R(0));
        }
    }
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void egg_selftest(GM_CTX);
GM_HLE_INT (fn_802B7870, A(0), 4) { egg_b7870(GM_PASS); }
GM_HLE_INT (getFileArray__Q23EGG7ArchiveFPPUcUl, A(0), 4) { egg_EGG_Archive_getFileArray(GM_PASS); }
GM_HLE_INT (fn_802B7D00, A(0), 4) { egg_b7d00(GM_PASS); }
GM_HLE_INT (fn_802B7D70, A(0), 200) { egg_b7d70(GM_PASS); }
GM_HLE_INT (fn_802B7E40, A(0), 4) { egg_b7e40(GM_PASS); }
GM_HLE_INT (fn_802B7E50, A(0), 200) { egg_b7e50(GM_PASS); }
GM_HLE_INT (fn_802B7EB0, A(0), 4) { egg_b7eb0(GM_PASS); }
GM_HLE_INT (fn_802B8480, A(0), 12) { egg_b8480(GM_PASS); }
GM_HLE_INT (fn_802B84B0, A(0), 4) { egg_b84b0(GM_PASS); }
GM_HLE_INT (fn_802B84E0, A(0), 12) { egg_b84e0(GM_PASS); }
GM_HLE_INT (fn_802B8510, A(0), 4) { egg_b8510(GM_PASS); }
GM_HLE_INT (fn_802B8540, A(0), 12) { egg_b8540(GM_PASS); }
GM_HLE_INT (fn_802B8570, A(0), 4) { egg_b8570(GM_PASS); }
GM_HLE_INT (fn_802B85A0, A(0), 4) { egg_b85a0(GM_PASS); }
GM_HLE_INT (fn_802B85D0, A(0), 19) { egg_b85d0(GM_PASS); }
GM_HLE_INT (fn_802B8600, A(0), 1) { egg_b8600(GM_PASS); }
GM_HLE_INT (fn_802B8700, A(0), 18) { egg_b8700(GM_PASS); }
GM_HLE_INT (fn_802B8970, A(0), 12) { egg_b8970(GM_PASS); }
GM_HLE_INT (fn_802B89A0, A(0), 4) { egg_b89a0(GM_PASS); }
GM_HLE_INT (fn_802B89D0, A(0), 4) { egg_b89d0(GM_PASS); }
GM_HLE_INT (fn_802B89E0, A(0), 4) { egg_b89e0(GM_PASS); }
GM_HLE_INT (fn_802B89F0, A(0), 4) { egg_b89f0(GM_PASS); }
GM_HLE_INT (fn_802B8A00, A(0), 4) { egg_b8a00(GM_PASS); }
GM_HLE_INT (fn_802B8A10, A(0), 4) { egg_b8a10(GM_PASS); }
GM_HLE_INT (fn_802B8A20, A(0), 4) { egg_b8a20(GM_PASS); }
GM_HLE_INT (fn_802B8A30, A(0), 4) { egg_b8a30(GM_PASS); }
GM_HLE_INT (fn_802B8A40, A(0), 4) { egg_b8a40(GM_PASS); }
GM_HLE_INT (fn_802B8B80, A(0), 56) { egg_b8b80(GM_PASS); }
GM_HLE_INT (__dt__Q23EGG4HeapFv, A(0), 4) { egg_EGG_Heap___dt(GM_PASS); }
GM_HLE_INT (fn_802B8E80, A(0), 4) { egg_b8e80(GM_PASS); }
GM_HLE_INT (fn_802B9080, A(0), 4) { egg_b9080(GM_PASS); }
GM_HLE_INT (becomeCurrentHeap__Q23EGG4HeapFv, A(0), 4, 0x8042AE10u, 4) { egg_selftest(GM_PASS); egg_EGG_Heap_becomeCurrentHeap(GM_PASS); }
GM_HLE_INT (__nw__FUl, A(0), 4) { egg___nw__FUl(GM_PASS); }
GM_HLE_INT (fn_802B9230, A(0), 4) { egg_b9230(GM_PASS); }
GM_HLE_INT (__nw__FUlPQ23EGG4Heapi, A(0), 4) { egg___nw__FUlPQ23EGG4Heapi(GM_PASS); }
GM_HLE_INT (__nwa__FUl, A(0), 4) { egg___nwa__FUl(GM_PASS); }
GM_HLE_INT (fn_802B9260, A(0), 4) { egg_b9260(GM_PASS); }
GM_HLE_INT (__nwa__FUlPQ23EGG4Heapi, A(0), 4) { egg___nwa__FUlPQ23EGG4Heapi(GM_PASS); }
GM_HLE_INT (__dl__FPv, A(0), 4) { egg___dl__FPv(GM_PASS); }
GM_HLE_INT (fn_802B92E0, A(0), 4) { egg_b92e0(GM_PASS); }
GM_HLE_INT (fn_802B9500, A(0), 4) { egg_b9500(GM_PASS); }
GM_HLE_INT (fn_802B9680, A(0), 4) { egg_b9680(GM_PASS); }
GM_HLE_INT (fn_802B9770, A(0), 4) { egg_b9770(GM_PASS); }
GM_HLE_INT (fn_802B99D0, A(0), 4) { egg_b99d0(GM_PASS); }
GM_HLE_INT (fn_802B99E0, A(0), 4) { egg_b99e0(GM_PASS); }
GM_HLE_INT (fn_802B9B00, A(0), 4) { egg_b9b00(GM_PASS); }
GM_HLE_INT (fn_802B9C60, A(0), 4) { egg_b9c60(GM_PASS); }
GM_HLE_INT (fn_802B9D40, A(0), 4) { egg_b9d40(GM_PASS); }
GM_HLE_INT (fn_802B9D60, A(0), 4) { egg_b9d60(GM_PASS); }
GM_HLE_INT (fn_802B9DC0, A(0), 4) { egg_b9dc0(GM_PASS); }
GM_HLE_INT (fn_802B9DD0, A(0), 4) { egg_b9dd0(GM_PASS); }
GM_HLE_INT (fn_802B9DE0, A(0), 4) { egg_b9de0(GM_PASS); }
GM_HLE_INT (fn_802B9E20, A(0), 4) { egg_b9e20(GM_PASS); }
GM_HLE_INT (fn_802B9E60, A(0), 4) { egg_b9e60(GM_PASS); }
GM_HLE_INT (fn_802B9EB0, A(0), 4) { egg_b9eb0(GM_PASS); }
GM_HLE_INT (fn_802BA0F0, A(0), 4) { egg_ba0f0(GM_PASS); }
GM_HLE_INT (fn_802BA180, A(0), 4) { egg_ba180(GM_PASS); }
GM_HLE_INT (fn_802BA190, A(0), 4) { egg_ba190(GM_PASS); }
GM_HLE_INT (fn_802BA1A0, A(0), 4) { egg_ba1a0(GM_PASS); }
GM_HLE_INT (fn_802BA1B0, A(0), 4) { egg_ba1b0(GM_PASS); }
GM_HLE_INT (fn_802BA1C0, A(0), 4) { egg_ba1c0(GM_PASS); }
GM_HLE_INT (fn_802BA1D0, A(0), 4) { egg_ba1d0(GM_PASS); }
GM_HLE_INT (fn_802BA250, A(0), 4) { egg_ba250(GM_PASS); }
GM_HLE_INT (fn_802BA270, A(0), 4) { egg_ba270(GM_PASS); }
GM_HLE_INT (fn_802BA290, A(0), 4) { egg_ba290(GM_PASS); }
GM_HLE_INT (fn_802BA2C0, A(0), 4) { egg_ba2c0(GM_PASS); }
GM_HLE_INT (fn_802BA3B0, A(0), 68) { egg_ba3b0(GM_PASS); }
GM_HLE_INT (fn_802BA500, A(0), 4) { egg_ba500(GM_PASS); }
GM_HLE_INT (run__Q23EGG17ConfigurationDataFv, A(0), 4) { egg_EGG_ConfigurationData_run(GM_PASS); }
GM_HLE_INT (fn_802BACF0, A(0), 4) { egg_bacf0(GM_PASS); }
GM_HLE_INT (fn_802BAD00, A(0), 20) { egg_bad00(GM_PASS); }
GM_HLE_INT (fn_802BADD0, A(0), 4) { egg_badd0(GM_PASS); }
GM_HLE_INT (fn_802BADE0, A(0), 4) { egg_bade0(GM_PASS); }
GM_HLE_INT (fn_802BADF0, A(0), 36) { egg_badf0(GM_PASS); }
GM_HLE_INT (fn_802BB0E0, A(0), 12) { egg_bb0e0(GM_PASS); }
GM_HLE_INT (fn_802BB150, A(0), 14) { egg_bb150(GM_PASS); }
GM_HLE_INT (fn_802BB180, A(0), 14) { egg_bb180(GM_PASS); }
GM_HLE_INT (fn_802BB540, A(0), 4) { egg_bb540(GM_PASS); }
GM_HLE_INT (fn_802BB600, A(0), 160) { egg_bb600(GM_PASS); }
GM_HLE_INT (fn_802BB660, A(0), 176) { egg_bb660(GM_PASS); }
GM_HLE_INT (fn_802BB840, A(0), 176) { egg_bb840(GM_PASS); }
GM_HLE_INT (fn_802BBA10, A(0), 4) { egg_bba10(GM_PASS); }
GM_HLE_INT (getTickPerVRetrace__Q23EGG5VideoFUl, A(0), 4) { egg_EGG_Video_getTickPerVRetrace(GM_PASS); }
GM_HLE_INT (getTickPerVRetrace__Q23EGG5VideoFv, A(0), 4) { egg_EGG_Video_getTickPerVRetrace_2(GM_PASS); }
GM_HLE_INT (attach__Q23EGG10XfbManagerFPQ23EGG3Xfb, A(0), 14) { egg_EGG_XfbManager_attach(GM_PASS); }
GM_HLE_INT (fn_802BC350, A(0), 12) { egg_bc350(GM_PASS); }
GM_HLE_INT (fn_802BC5D0, A(0), 4) { egg_bc5d0(GM_PASS); }
GM_HLE_INT (fn_802BC6E0, A(0), 4) { egg_bc6e0(GM_PASS); }
GM_HLE_INT (fn_802BC6F0, A(0), 4) { egg_bc6f0(GM_PASS); }
GM_HLE_INT (fn_802BC900, A(0), 4) { egg_bc900(GM_PASS); }
GM_HLE_INT (fn_802BC910, A(0), 4) { egg_bc910(GM_PASS); }
GM_HLE_INT (fn_802BC920, A(0), 2892) { egg_bc920(GM_PASS); }
GM_HLE_INT (startPatternRumble__Q23EGG14CoreControllerFPCcib, A(0), 4) { egg_EGG_CoreController_startPatternRumble(GM_PASS); }
GM_HLE_INT (fn_802BC9A0, A(0), 4) { egg_bc9a0(GM_PASS); }
GM_HLE_INT (fn_802BC9C0, A(0), 4) { egg_bc9c0(GM_PASS); }
GM_HLE_INT (fn_802BCDE0, A(0), 2989) { egg_bcde0(GM_PASS); }
GM_HLE_INT (fn_802BD290, A(0), 4) { egg_bd290(GM_PASS); }
GM_HLE_INT (fn_802BD360, A(0), 4, 0x8042AE70u, 4, 0x8042AE74u, 4) { egg_bd360(GM_PASS); }
GM_HLE_INT (fn_802BD3F0, A(0), 4) { egg_bd3f0(GM_PASS); }
GM_HLE_INT (fn_802BD400, A(0), 4) { egg_bd400(GM_PASS); }
GM_HLE_INT (fn_802BD420, A(0), 4) { egg_bd420(GM_PASS); }
GM_HLE_INT (fn_802BD7C0, A(0), 12) { egg_bd7c0(GM_PASS); }
GM_HLE_INT (fn_802BD840, A(0), 12) { egg_bd840(GM_PASS); }
GM_HLE_INT (fn_802BDB70, A(0), 25) { egg_bdb70(GM_PASS); }
GM_HLE_INT (fn_802BDF70, A(0), 4) { egg_bdf70(GM_PASS); }
GM_HLE_INT (fn_802BE0C0, A(0), 4) { egg_be0c0(GM_PASS); }
GM_HLE_INT (fn_802BE100, A(0), 4) { egg_be100(GM_PASS); }
GM_HLE_INT (fn_802BE140, A(0), 4) { egg_be140(GM_PASS); }
GM_HLE_INT (fn_802BE160, A(0), 4) { egg_be160(GM_PASS); }
GM_HLE_INT (fn_802BE180, A(0), 4) { egg_be180(GM_PASS); }
GM_HLE_INT (fn_802BE1A0, A(0), 4) { egg_be1a0(GM_PASS); }
GM_HLE_INT (fn_802BE1C0, A(0), 4) { egg_be1c0(GM_PASS); }
GM_HLE_INT (fn_802BE1E0, A(0), 4) { egg_be1e0(GM_PASS); }
GM_HLE_INT (fn_802BE1F0, A(0), 4) { egg_be1f0(GM_PASS); }
GM_HLE_INT (fn_802BE200, A(0), 4) { egg_be200(GM_PASS); }
GM_HLE_INT (fn_802BE260, A(0), 12) { egg_be260(GM_PASS); }
GM_HLE_INT (fn_802BE340, A(0), 12) { egg_be340(GM_PASS); }
GM_HLE_INT (fn_802BE4D0, A(0), 4) { egg_be4d0(GM_PASS); }
GM_HLE_INT (fn_802BE500, A(0), 4) { egg_be500(GM_PASS); }
GM_HLE_INT (fn_802BE530, A(0), 4) { egg_be530(GM_PASS); }
GM_HLE_INT (fn_802BE7C0, A(0), 4) { egg_be7c0(GM_PASS); }
GM_HLE_INT (fn_802BE800, A(0), 8) { egg_be800(GM_PASS); }
GM_HLE_INT (fn_802BE820, A(0), 4) { egg_be820(GM_PASS); }
GM_HLE_INT (fn_802BE830, A(0), 4) { egg_be830(GM_PASS); }
GM_HLE_INT (fn_802BE8D0, A(0), 12) { egg_be8d0(GM_PASS); }
GM_HLE_INT (fn_802BE930, A(0), 12) { egg_be930(GM_PASS); }
GM_HLE_INT (fn_802BE990, A(0), 12) { egg_be990(GM_PASS); }
GM_HLE_INT (fn_802BE9F0, A(0), 4) { egg_be9f0(GM_PASS); }
GM_HLE_INT (fn_802BEC60, A(0), 4) { egg_bec60(GM_PASS); }
GM_HLE_INT (fn_802BEC70, A(0), 4) { egg_bec70(GM_PASS); }
GM_HLE_INT (fn_802BECC0, A(0), 4) { egg_becc0(GM_PASS); }
GM_HLE_INT (fn_802BECD0, A(0), 12) { egg_becd0(GM_PASS); }
GM_HLE_INT (fn_802BED00, A(0), 4) { egg_bed00(GM_PASS); }
GM_HLE_INT (fn_802BED10, A(0), 4) { egg_bed10(GM_PASS); }
GM_HLE_INT (fn_802BEF00, A(0), 4) { egg_bef00(GM_PASS); }
GM_HLE_INT (fn_802BF080, A(0), 12) { egg_bf080(GM_PASS); }
GM_HLE_INT (fn_802BF210, A(0), 12) { egg_bf210(GM_PASS); }
GM_HLE_INT (fn_802BF300, A(0), 12) { egg_bf300(GM_PASS); }
GM_HLE_INT (fn_802BF440, A(0), 80) { egg_bf440(GM_PASS); }
GM_HLE_INT (fn_802BF650, A(0), 4) { egg_bf650(GM_PASS); }
GM_HLE_INT (fn_802BF6C0, A(0), 4) { egg_bf6c0(GM_PASS); }
GM_HLE_INT (fn_802BF710, A(0), 4) { egg_bf710(GM_PASS); }
GM_HLE_INT (fn_802BF720, A(0), 12) { egg_bf720(GM_PASS); }
GM_HLE_INT (fn_802BF760, A(0), 8) { egg_bf760(GM_PASS); }
GM_HLE_INT (fn_802BF7E0, A(0), 4) { egg_bf7e0(GM_PASS); }
GM_HLE_INT (fn_802BF7F0, A(0), 12) { egg_bf7f0(GM_PASS); }
GM_HLE_INT (fn_802BF890, A(0), 12) { egg_bf890(GM_PASS); }
GM_HLE_INT (fn_802BF930, A(0), 109) { egg_bf930(GM_PASS); }
GM_HLE_INT (fn_802BF9B0, A(0), 4) { egg_bf9b0(GM_PASS); }
GM_HLE_INT (fn_802BF9C0, A(0), 4) { egg_bf9c0(GM_PASS); }
GM_HLE_INT (fn_802BF9D0, A(0), 4) { egg_bf9d0(GM_PASS); }
GM_HLE_INT (fn_802BFB90, A(0), 68) { egg_bfb90(GM_PASS); }
GM_HLE_INT (fn_802BFD30, A(0), 4) { egg_bfd30(GM_PASS); }
GM_HLE_INT (fn_802BFD40, A(0), 12) { egg_bfd40(GM_PASS); }
GM_HLE_INT (fn_802BFDA0, A(0), 96) { egg_bfda0(GM_PASS); }
GM_HLE_INT (fn_802BFE10, A(0), 100) { egg_bfe10(GM_PASS); }
GM_HLE_INT (fn_802BFE90, A(0), 4) { egg_bfe90(GM_PASS); }
GM_HLE_INT (fn_802BFEF0, A(0), 4) { egg_bfef0(GM_PASS); }
GM_HLE_INT (fn_802BFF00, A(0), 4) { egg_bff00(GM_PASS); }
GM_HLE_INT (fn_802BFF10, A(0), 4) { egg_bff10(GM_PASS); }
GM_HLE_INT (fn_802BFF20, A(0), 4) { egg_bff20(GM_PASS); }
GM_HLE_INT (fn_802BFF70, A(0), 16) { egg_bff70(GM_PASS); }
GM_HLE_INT (fn_802C0040, A(0), 4) { egg_c0040(GM_PASS); }
GM_HLE_INT (fn_802C0090, A(0), 4) { egg_c0090(GM_PASS); }
GM_HLE_INT (fn_802C0110, A(0), 4) { egg_c0110(GM_PASS); }
GM_HLE_INT (fn_802C17D0, A(0), 4) { egg_c17d0(GM_PASS); }
GM_HLE_INT (fn_802C1D10, A(0), 4) { egg_c1d10(GM_PASS); }
GM_HLE_INT (fn_802C2300, A(0), 4) { egg_c2300(GM_PASS); }
GM_HLE_INT (fn_802C3120, A(0), 4) { egg_c3120(GM_PASS); }
GM_HLE_INT (fn_802C31A0, A(0), 4) { egg_c31a0(GM_PASS); }
GM_HLE_INT (fn_802C3270, A(0), 4) { egg_c3270(GM_PASS); }
GM_HLE_INT (fn_802C34B0, A(0), 4) { egg_c34b0(GM_PASS); }
GM_HLE_INT (fn_802C3510, A(0), 4) { egg_c3510(GM_PASS); }
GM_HLE_INT (fn_802C3520, A(0), 4) { egg_c3520(GM_PASS); }
GM_HLE_INT (fn_802C3530, A(0), 4) { egg_c3530(GM_PASS); }
GM_HLE_INT (fn_802C3570, A(0), 4) { egg_c3570(GM_PASS); }
GM_HLE_INT (fn_802C35B0, A(0), 4) { egg_c35b0(GM_PASS); }
GM_HLE_INT (fn_802C35F0, A(0), 4) { egg_c35f0(GM_PASS); }
GM_HLE_INT (fn_802C3790, A(0), 144) { egg_c3790(GM_PASS); }
GM_HLE_INT (fn_802C38A0, A(0), 4) { egg_c38a0(GM_PASS); }
GM_HLE_INT (fn_802C4700, A(0), 4) { egg_c4700(GM_PASS); }
GM_HLE_INT (fn_802C51D0, A(0), 4) { egg_c51d0(GM_PASS); }
GM_HLE_INT (fn_802C52A0, A(0), 4) { egg_c52a0(GM_PASS); }
GM_HLE_INT (fn_802C56A0, A(0), 4) { egg_c56a0(GM_PASS); }
GM_HLE_INT (fn_802C56B0, A(0), 4) { egg_c56b0(GM_PASS); }
GM_HLE_INT (fn_802C56C0, A(0), 4) { egg_c56c0(GM_PASS); }
GM_HLE_INT (fn_802C5F90, A(0), 4) { egg_c5f90(GM_PASS); }
GM_HLE_INT (fn_802C6000, A(0), 4) { egg_c6000(GM_PASS); }
GM_HLE_INT (fn_802C6010, A(0), 4) { egg_c6010(GM_PASS); }
GM_HLE_INT (fn_802C6020, A(0), 4) { egg_c6020(GM_PASS); }
GM_HLE_INT (fn_802C6030, A(0), 4) { egg_c6030(GM_PASS); }
GM_HLE_INT (fn_802C61D0, A(0), 4) { egg_c61d0(GM_PASS); }
GM_HLE_INT (fn_802C6230, A(0), 4) { egg_c6230(GM_PASS); }
GM_HLE_INT (fn_802C6530, A(0), 4) { egg_c6530(GM_PASS); }
GM_HLE_INT (fn_802C6790, A(0), 4) { egg_c6790(GM_PASS); }
GM_HLE_INT (fn_802C6840, A(0), 4) { egg_c6840(GM_PASS); }
GM_HLE_INT (fn_802C68C0, A(0), 4) { egg_c68c0(GM_PASS); }
GM_HLE_INT (fn_802C68E0, A(0), 4) { egg_c68e0(GM_PASS); }
GM_HLE_INT (fn_802C6A20, A(0), 4) { egg_c6a20(GM_PASS); }
GM_HLE_INT (fn_802C6D30, A(0), 4) { egg_c6d30(GM_PASS); }
GM_HLE_INT (fn_802C7300, A(0), 4) { egg_c7300(GM_PASS); }
GM_HLE_INT (fn_802C78B0, A(0), 4) { egg_c78b0(GM_PASS); }
GM_HLE_INT (fn_802C7E30, A(0), 4) { egg_c7e30(GM_PASS); }
GM_HLE_INT (fn_802C83D0, A(0), 4) { egg_c83d0(GM_PASS); }
GM_HLE_INT (fn_802C9310, A(0), 4) { egg_c9310(GM_PASS); }
GM_HLE_INT (fn_802C9420, A(0), 4) { egg_c9420(GM_PASS); }
GM_HLE_INT (fn_802C9810, A(0), 4) { egg_c9810(GM_PASS); }
GM_HLE_INT (fn_802C9840, A(0), 4) { egg_c9840(GM_PASS); }
GM_HLE_INT (fn_802C99F0, A(0), 4) { egg_c99f0(GM_PASS); }
GM_HLE_INT (fn_802C9A00, A(0), 4) { egg_c9a00(GM_PASS); }
GM_HLE_INT (fn_802C9A10, A(0), 4) { egg_c9a10(GM_PASS); }
GM_HLE_INT (fn_802C9A20, A(0), 4) { egg_c9a20(GM_PASS); }
GM_HLE_INT (fn_802CA6D0, A(0), 106) { egg_ca6d0(GM_PASS); }
GM_HLE_INT (fn_802CAD00, A(0), 106, A(1), 78) { egg_cad00(GM_PASS); }
GM_HLE_INT (fn_802CAE00, A(0), 4) { egg_cae00(GM_PASS); }
GM_HLE_INT (fn_802CB3F0, A(0), 4) { egg_cb3f0(GM_PASS); }
GM_HLE_INT (fn_802CB400, A(0), 4) { egg_cb400(GM_PASS); }
GM_HLE_INT (fn_802CB7B0, A(0), 4) { egg_cb7b0(GM_PASS); }
GM_HLE_INT (fn_802CC480, A(0), 4) { egg_cc480(GM_PASS); }
GM_HLE_INT (fn_802CC570, A(0), 126) { egg_cc570(GM_PASS); }
GM_HLE_INT (fn_802CCCB0, A(0), 4) { egg_cccb0(GM_PASS); }
GM_HLE_INT (fn_802CCDA0, A(0), 4) { egg_ccda0(GM_PASS); }
GM_HLE_INT (fn_802CCDC0, A(0), 4) { egg_ccdc0(GM_PASS); }
GM_HLE_INT (fn_802CCDE0, A(0), 4) { egg_ccde0(GM_PASS); }
GM_HLE_INT (fn_802CCDF0, A(0), 4) { egg_ccdf0(GM_PASS); }
GM_HLE_INT (fn_802CCE00, A(0), 4) { egg_cce00(GM_PASS); }
GM_HLE_INT (fn_802CD9F0, A(0), 4) { egg_cd9f0(GM_PASS); }
GM_HLE_INT (fn_802CDB40, A(0), 4) { egg_cdb40(GM_PASS); }
GM_HLE_INT (fn_802CDB50, A(0), 4) { egg_cdb50(GM_PASS); }
GM_HLE_INT (fn_802CDB70, A(0), 4) { egg_cdb70(GM_PASS); }
GM_HLE_INT (fn_802CE6F0, A(0), 4) { egg_ce6f0(GM_PASS); }
GM_HLE_INT (fn_802CE840, A(0), 4) { egg_ce840(GM_PASS); }
GM_HLE_INT (fn_802CEAF0, A(0), 4) { egg_ceaf0(GM_PASS); }
GM_HLE_INT (fn_802CF760, A(0), 4) { egg_cf760(GM_PASS); }
GM_HLE_INT (__dt__Q23EGG6ScreenFv, A(0), 4) { egg_EGG_Screen___dt(GM_PASS); }
GM_HLE_INT (fn_802D0D90, A(0), 88) { egg_d0d90(GM_PASS); }
GM_HLE_INT (fn_802D1280, A(0), 4) { egg_d1280(GM_PASS); }
GM_HLE_INT (fn_802D12B0, A(0), 54) { egg_d12b0(GM_PASS); }
GM_HLE_INT (fn_802D1850, A(0), 4) { egg_d1850(GM_PASS); }
GM_HLE_INT (fn_802D1900, A(0), 4) { egg_d1900(GM_PASS); }
GM_HLE_INT (fn_802D37B0, A(0), 4) { egg_d37b0(GM_PASS); }
GM_HLE_INT (fn_802D38A0, A(0), 4) { egg_d38a0(GM_PASS); }
GM_HLE_INT (fn_802D3B50, A(0), 4) { egg_d3b50(GM_PASS); }
GM_HLE_INT (fn_802D3CE0, A(0), 4) { egg_d3ce0(GM_PASS); }
GM_HLE_INT (fn_802D3E00, A(0), 1232) { egg_d3e00(GM_PASS); }
GM_HLE_INT (fn_802D3F60, A(0), 6) { egg_d3f60(GM_PASS); }
GM_HLE_INT (fn_802D4030, A(0), 6) { egg_d4030(GM_PASS); }
GM_HLE_INT (fn_802D4100, A(0), 6) { egg_d4100(GM_PASS); }
GM_HLE_INT (fn_802D41F0, A(0), 4) { egg_d41f0(GM_PASS); }
GM_HLE_INT (fn_802D4250, A(0), 4) { egg_d4250(GM_PASS); }
GM_HLE_INT (fn_802D43C0, A(0), 4) { egg_d43c0(GM_PASS); }
GM_HLE_INT (fn_802D4400, A(0), 4) { egg_d4400(GM_PASS); }
GM_HLE_INT (fn_802D4440, A(0), 4) { egg_d4440(GM_PASS); }
GM_HLE_INT (fn_802D44B0, A(0), 4) { egg_d44b0(GM_PASS); }
GM_HLE_INT (fn_802D44F0, A(0), 4) { egg_d44f0(GM_PASS); }
GM_HLE_INT (fn_802D4530, A(0), 4) { egg_d4530(GM_PASS); }
GM_HLE_INT (fn_802D45A0, A(0), 4) { egg_d45a0(GM_PASS); }
GM_HLE_INT (fn_802D45E0, A(0), 4) { egg_d45e0(GM_PASS); }
GM_HLE_INT (fn_802D4620, A(0), 4) { egg_d4620(GM_PASS); }
GM_HLE_INT (fn_802D4690, A(0), 4) { egg_d4690(GM_PASS); }
GM_HLE_INT (fn_802D46A0, A(0), 4) { egg_d46a0(GM_PASS); }
GM_HLE_INT (fn_802D4780, A(0), 4) { egg_d4780(GM_PASS); }
GM_HLE_INT (fn_802D4A90, A(0), 2216) { egg_d4a90(GM_PASS); }
GM_HLE_INT (fn_802D4B60, A(0), 2216) { egg_d4b60(GM_PASS); }
GM_HLE_INT (fn_802D4BA0, A(0), 4) { egg_d4ba0(GM_PASS); }
GM_HLE_INT (fn_802D4BB0, A(0), 4) { egg_d4bb0(GM_PASS); }
GM_HLE_INT (fn_802D4BC0, A(0), 4) { egg_d4bc0(GM_PASS); }
GM_HLE_INT (fn_802D4BD0, A(0), 4) { egg_d4bd0(GM_PASS); }
GM_HLE_INT (fn_802D4C00, A(0), 4) { egg_d4c00(GM_PASS); }
GM_HLE_INT (fn_802D4F60, A(0), 4) { egg_d4f60(GM_PASS); }
GM_HLE_INT (fn_802D50B0, A(0), 4) { egg_d50b0(GM_PASS); }
GM_HLE_INT (fn_802D5470, A(0), 4) { egg_d5470(GM_PASS); }
GM_HLE_INT (fn_802D5650, A(0), 4) { egg_d5650(GM_PASS); }
GM_HLE_INT (fn_802D5830, A(0), 4) { egg_d5830(GM_PASS); }
GM_HLE_INT (fn_802D5A10, A(0), 4) { egg_d5a10(GM_PASS); }
GM_HLE_INT (fn_802D5BF0, A(0), 4) { egg_d5bf0(GM_PASS); }
GM_HLE_INT (fn_802D6180, A(0), 4) { egg_d6180(GM_PASS); }
GM_HLE_INT (fn_802D62F0, A(0), 4) { egg_d62f0(GM_PASS); }
GM_HLE_INT (fn_802D6350, A(0), 4) { egg_d6350(GM_PASS); }
GM_HLE_INT (fn_802D65C0, A(0), 4) { egg_d65c0(GM_PASS); }
GM_HLE_INT (fn_802D65D0, A(0), 4) { egg_d65d0(GM_PASS); }
GM_HLE_INT (fn_802D65E0, A(0), 4) { egg_d65e0(GM_PASS); }
GM_HLE_INT (fn_802D6600, A(0), 4) { egg_d6600(GM_PASS); }
GM_HLE_INT (fn_802D6610, A(0), 4) { egg_d6610(GM_PASS); }
GM_HLE_INT (fn_802D6620, A(0), 4) { egg_d6620(GM_PASS); }
GM_HLE_INT (fn_802D6630, A(0), 4) { egg_d6630(GM_PASS); }
GM_HLE_INT (fn_802D6690, A(0), 4) { egg_d6690(GM_PASS); }
GM_HLE_INT (fn_802D66A0, A(0), 4) { egg_d66a0(GM_PASS); }
GM_HLE_INT (fn_802D6740, A(0), 4) { egg_d6740(GM_PASS); }
GM_HLE_INT (fn_802D67D0, A(0), 4, 0x8042AF88u, 4) { egg_d67d0(GM_PASS); }
GM_HLE_INT (fn_802D6AC0, A(0), 4) { egg_d6ac0(GM_PASS); }
GM_HLE_INT (fn_802D7030, A(0), 4) { egg_d7030(GM_PASS); }
GM_HLE_INT (fn_802D7170, A(0), 4) { egg_d7170(GM_PASS); }
GM_HLE_INT (fn_802D71F0, A(0), 35, 0x8042AFC0u, 4) { egg_d71f0(GM_PASS); }
GM_HLE_INT (fn_802D74C0, A(0), 4, 0x8042AFACu, 4, 0x8042AFB0u, 4, 0x8042AFB4u, 4, 0x8042AFB8u, 4) { egg_d74c0(GM_PASS); }
GM_HLE_INT (__dt__Q23EGG6MsgResFv, A(0), 4) { egg_EGG_MsgRes___dt(GM_PASS); }
GM_HLE_INT (fn_802D78D0, A(0), 16) { egg_d78d0(GM_PASS); }
GM_HLE_INT (fn_802D78F0, A(0), 24) { egg_d78f0(GM_PASS); }
GM_HLE_INT (fn_802D7900, A(0), 28) { egg_d7900(GM_PASS); }
GM_HLE_INT (create__Q23EGG6EffectFv, A(0), 4) { egg_Effect_create(GM_PASS); }
GM_HLE_INT (setDisableCalc__Q23EGG6EffectFb, A(0), 4) { egg_EGG_Effect_setDisableCalc(GM_PASS); }
GM_HLE_INT (setDisableDraw__Q23EGG6EffectFb, A(0), 4) { egg_EGG_Effect_setDisableDraw(GM_PASS); }
GM_HLE_INT (setDisableCalcDraw__Q23EGG6EffectFb, A(0), 4) { egg_EGG_Effect_setDisableCalcDraw(GM_PASS); }
GM_HLE_INT (setLife__Q23EGG6EffectFUsQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setLife(GM_PASS); }
GM_HLE_INT (setEmitRatio__Q23EGG6EffectFfQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setEmitRatio(GM_PASS); }
GM_HLE_INT (setEmitInterval__Q23EGG6EffectFUsQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setEmitInterval(GM_PASS); }
GM_HLE_INT (setEmitEmitDiv__Q23EGG6EffectFUsQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setEmitEmitDiv(GM_PASS); }
GM_HLE_INT (setInitVelocityRandom__Q23EGG6EffectFScQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setInitVelocityRandom(GM_PASS); }
GM_HLE_INT (setPowerYAxis__Q23EGG6EffectFfQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setPowerYAxis(GM_PASS); }
GM_HLE_INT (setPowerRadiationDir__Q23EGG6EffectFfQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setPowerRadiationDir(GM_PASS); }
GM_HLE_INT (setPowerSpecDir__Q23EGG6EffectFfQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setPowerSpecDir(GM_PASS); }
GM_HLE_INT (setPowerSpecDirAdd__Q23EGG6EffectFfQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setPowerSpecDirAdd(GM_PASS); }
GM_HLE_INT (setSpecDir__Q23EGG6EffectFRCQ34nw4r4math4VEC3Q33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setSpecDir(GM_PASS); }
GM_HLE_INT (setSpecDirAdd__Q23EGG6EffectFRCQ34nw4r4math4VEC3Q33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setSpecDirAdd(GM_PASS); }
GM_HLE_INT (setVelocity__Q23EGG6EffectFRCQ34nw4r4math4VEC3, A(0), 4) { egg_EGG_Effect_setVelocity(GM_PASS); }
GM_HLE_INT (setRegisterColor__Q23EGG6EffectFRC8_GXColorRC8_GXColorUcQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setRegisterColor(GM_PASS); }
GM_HLE_INT (setRegisterAlpha__Q23EGG6EffectFUcUcUcQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setRegisterAlpha(GM_PASS); }
GM_HLE_INT (setDefaultParticleSize__Q23EGG6EffectFRQ34nw4r4math4VEC2Q33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setDefaultParticleSize(GM_PASS); }
GM_HLE_INT (setParticleScale__Q23EGG6EffectFRQ34nw4r4math4VEC2Q33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setParticleScale(GM_PASS); }
GM_HLE_INT (setDefaultParticleRotate__Q23EGG6EffectFRCQ34nw4r4math4VEC3Q33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setDefaultParticleRotate(GM_PASS); }
GM_HLE_INT (setParticleRotate__Q23EGG6EffectFRCQ34nw4r4math4VEC3Q33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setParticleRotate(GM_PASS); }
GM_HLE_INT (setEmitterSize__Q23EGG6EffectFRCQ34nw4r4math4VEC3bQ33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setEmitterSize(GM_PASS); }
GM_HLE_INT (setLocalScale__Q23EGG6EffectFRCQ34nw4r4math4VEC3Q33EGG6Effect10ERecursive, A(0), 4) { egg_EGG_Effect_setLocalScale(GM_PASS); }
GM_HLE_INT (setDynamicsScale__Q23EGG6EffectFRCQ34nw4r4math4VEC3PCQ34nw4r4math4VEC2, A(0), 4) { egg_EGG_Effect_setDynamicsScale(GM_PASS); }
GM_HLE_INT (setScale__Q23EGG6EffectFf, A(0), 56) { egg_EGG_Effect_setScale(GM_PASS); }
GM_HLE_INT (setScale__Q23EGG6EffectFRCQ34nw4r4math4VEC3, A(0), 56) { egg_EGG_Effect_setScale_2(GM_PASS); }
GM_HLE_INT (setPtclAnim__Q23EGG6EffectFib, A(0), 4) { egg_EGG_Effect_setPtclAnim(GM_PASS); }
GM_HLE_INT (fn_802D8950, A(0), 4) { egg_d8950(GM_PASS); }
GM_HLE_INT (fn_802D8A00, A(0), 4) { egg_d8a00(GM_PASS); }
GM_HLE_INT (fn_802D8A90, A(0), 4) { egg_d8a90(GM_PASS); }
GM_HLE_INT (fn_802D94E0, A(0), 4) { egg_d94e0(GM_PASS); }
GM_HLE_INT (fn_802D9770, A(0), 4) { egg_d9770(GM_PASS); }
GM_HLE_INT (fn_802D98B0, A(0), 52) { egg_d98b0(GM_PASS); }
GM_HLE_INT (fn_802D9A80, A(0), 4) { egg_d9a80(GM_PASS); }
GM_HLE_INT (fn_802D9AA0, A(0), 4) { egg_d9aa0(GM_PASS); }
GM_HLE_INT (fn_802D9AC0, A(0), 4) { egg_d9ac0(GM_PASS); }
GM_HLE_INT (fn_802D9AF0, A(0), 4) { egg_d9af0(GM_PASS); }
GM_HLE_INT (fn_802D9BF0, A(0), 4) { egg_d9bf0(GM_PASS); }
GM_HLE_INT (fn_802D9C10, A(0), 4) { egg_d9c10(GM_PASS); }
GM_HLE_INT (fn_802D9C30, A(0), 4) { egg_d9c30(GM_PASS); }
GM_HLE_INT (fn_802D9C60, A(0), 4) { egg_d9c60(GM_PASS); }
GM_HLE_INT (fn_802D9D60, A(0), 4) { egg_d9d60(GM_PASS); }
GM_HLE_INT (fn_802D9D80, A(0), 4) { egg_d9d80(GM_PASS); }
GM_HLE_INT (fn_802D9DA0, A(0), 4) { egg_d9da0(GM_PASS); }
GM_HLE_INT (fn_802D9DD0, A(0), 4) { egg_d9dd0(GM_PASS); }
GM_HLE_INT (fn_802D9ED0, A(0), 4) { egg_d9ed0(GM_PASS); }
GM_HLE_INT (fn_802D9EF0, A(0), 4) { egg_d9ef0(GM_PASS); }
GM_HLE_INT (fn_802D9F10, A(0), 4) { egg_d9f10(GM_PASS); }
GM_HLE_INT (fn_802D9F40, A(0), 4) { egg_d9f40(GM_PASS); }
GM_HLE_INT (fn_802DA2D0, A(0), 4) { egg_da2d0(GM_PASS); }
GM_HLE_INT (fn_802DA3B0, A(0), 4) { egg_da3b0(GM_PASS); }
GM_HLE_INT (fn_802DA600, A(0), 4) { egg_da600(GM_PASS); }
GM_HLE_INT (fn_802DA9C0, A(0), 4) { egg_da9c0(GM_PASS); }
GM_HLE_INT (fn_802DAD20, A(0), 144) { egg_dad20(GM_PASS); }
GM_HLE_INT (fn_802DADD0, A(0), 144) { egg_dadd0(GM_PASS); }
GM_HLE_INT (fn_802DAF10, A(0), 100) { egg_daf10(GM_PASS); }
GM_HLE_INT (fn_802DB080, A(0), 4) { egg_db080(GM_PASS); }
GM_HLE_INT (fn_802DB140, A(0), 4) { egg_db140(GM_PASS); }
GM_HLE_INT (fn_802DB870, A(0), 12) { egg_db870(GM_PASS); }
GM_HLE_INT (fn_802DB910, A(0), 42) { egg_db910(GM_PASS); }
GM_HLE_INT (fn_802DBA60, A(0), 12) { egg_dba60(GM_PASS); }
GM_HLE_INT (fn_802DBC90, A(0), 4) { egg_dbc90(GM_PASS); }
GM_HLE_INT (fn_802DBCA0, A(0), 14) { egg_dbca0(GM_PASS); }
GM_HLE_INT (fn_802DBCE0, A(0), 4) { egg_dbce0(GM_PASS); }
GM_HLE_INT (fn_802DBCF0, A(0), 20) { egg_dbcf0(GM_PASS); }
GM_HLE_INT (fn_802DBD40, A(0), 4) { egg_dbd40(GM_PASS); }
GM_HLE_INT (fn_802DBD50, A(0), 22) { egg_dbd50(GM_PASS); }
GM_HLE_INT (fn_802DBD90, A(0), 4) { egg_dbd90(GM_PASS); }
GM_HLE_INT (fn_802DBDA0, A(0), 24) { egg_dbda0(GM_PASS); }
GM_HLE_INT (fn_802DBDE0, A(0), 4) { egg_dbde0(GM_PASS); }
GM_HLE_INT (fn_802DBDF0, A(0), 25) { egg_dbdf0(GM_PASS); }
GM_HLE_INT (fn_802DBE30, A(0), 4) { egg_dbe30(GM_PASS); }
GM_HLE_INT (fn_802DBE40, A(0), 32) { egg_dbe40(GM_PASS); }
GM_HLE_INT (fn_802DBE90, A(0), 4) { egg_dbe90(GM_PASS); }
GM_HLE_INT (fn_802DBEA0, A(0), 36) { egg_dbea0(GM_PASS); }
GM_HLE_INT (fn_802DBEF0, A(0), 4) { egg_dbef0(GM_PASS); }
GM_HLE_INT (fn_802DBF00, A(0), 40) { egg_dbf00(GM_PASS); }
GM_HLE_INT (fn_802DBF50, A(0), 4) { egg_dbf50(GM_PASS); }
GM_HLE_INT (fn_802DBF60, A(0), 44) { egg_dbf60(GM_PASS); }
GM_HLE_INT (fn_802DBFB0, A(0), 4) { egg_dbfb0(GM_PASS); }
GM_HLE_INT (fn_802DBFC0, A(0), 56) { egg_dbfc0(GM_PASS); }
GM_HLE_INT (fn_802DC020, A(0), 68) { egg_dc020(GM_PASS); }
GM_HLE_INT (fn_802DC080, A(0), 4) { egg_dc080(GM_PASS); }
GM_HLE_INT (fn_802DC090, A(0), 72) { egg_dc090(GM_PASS); }
GM_HLE_INT (fn_802DC0F0, A(0), 4) { egg_dc0f0(GM_PASS); }
GM_HLE_INT (fn_802DC110, A(0), 4) { egg_dc110(GM_PASS); }
GM_HLE_INT (fn_802DC1B0, A(0), 4) { egg_dc1b0(GM_PASS); }
GM_HLE_INT (fn_802DC1D0, A(0), 4) { egg_dc1d0(GM_PASS); }
GM_HLE_INT (fn_802DC240, A(0), 4) { egg_dc240(GM_PASS); }
GM_HLE_INT (fn_802DC250, A(0), 96) { egg_dc250(GM_PASS); }
GM_HLE_INT (fn_802DC2A0, A(0), 4) { egg_dc2a0(GM_PASS); }
GM_HLE_INT (fn_802DC2B0, A(0), 104) { egg_dc2b0(GM_PASS); }
GM_HLE_INT (fn_802DC300, A(0), 4) { egg_dc300(GM_PASS); }
GM_HLE_INT (fn_802DC310, A(0), 116) { egg_dc310(GM_PASS); }
GM_HLE_INT (fn_802DC370, A(0), 4) { egg_dc370(GM_PASS); }
GM_HLE_INT (fn_802DC380, A(0), 128) { egg_dc380(GM_PASS); }
GM_HLE_INT (fn_802DC3E0, A(0), 4) { egg_dc3e0(GM_PASS); }
GM_HLE_INT (fn_802DC3F0, A(0), 140) { egg_dc3f0(GM_PASS); }
GM_HLE_INT (fn_802DC480, A(0), 4) { egg_dc480(GM_PASS); }
GM_HLE_INT (fn_802DC490, A(0), 152) { egg_dc490(GM_PASS); }
GM_HLE_INT (fn_802DC4F0, A(0), 152) { egg_dc4f0(GM_PASS); }
GM_HLE_INT (fn_802DC5D0, A(0), 12) { egg_dc5d0(GM_PASS); }
GM_HLE_INT (fn_802DC620, A(0), 12) { egg_dc620(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=eggcore)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses stored, no
   float arguments) over a scratch object whose words are small numbers or pointers into the scratch
   (the low 128 KB, where a small number used as a pointer lands, compared and put back too); run once,
   from EGG::Heap::becomeCurrentHeap. */
#define EGG_SCRATCH          0x80380000u
#define EGG_SCRATCH_LEN      0x2000
#define EGG_S_PTR            (EGG_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define EGG_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define EGG_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define EGG_LOWMEM_LEN       0x20000
static const gm_test_t egg_tests[] = {
    GM_TEST(fn_802B7870, 0, "i"), GM_TEST(fn_802B7E40, 0, "!"), GM_TEST(fn_802B85A0, 0, ""),
    GM_TEST(fn_802B85D0, 0, "!ii"), GM_TEST(fn_802B89E0, 0, "!"), GM_TEST(fn_802B8A00, 0, "!"),
    GM_TEST(fn_802B8A20, 0, "!"), GM_TEST(fn_802B8A40, 0, "!"), GM_TEST(fn_802B9770, 0, "!"),
    GM_TEST(fn_802B9D40, 0, "ii"), GM_TEST(fn_802B9DC0, 0, "!"), GM_TEST(fn_802B9E60, 0, "!"),
    GM_TEST(fn_802BA180, 0, "!"), GM_TEST(fn_802BA190, 0, "!"), GM_TEST(fn_802BA1A0, 0, "!"),
    GM_TEST(fn_802BA1B0, 0, "!"), GM_TEST(fn_802BA1C0, 0, "!"), GM_TEST(fn_802BA290, 0, "!iii"),
    GM_TEST(fn_802BA2C0, 0, "!"), GM_TEST(fn_802BADD0, 0, "!"), GM_TEST(fn_802BADE0, 0, "!"),
    GM_TEST(fn_802BB0E0, 0, "!ii"), GM_TEST(fn_802BB150, 0, ""), GM_TEST(fn_802BB180, 0, ""),
    GM_TEST(fn_802BB600, 0, ""), GM_TEST(fn_802BC6F0, 0, ""), GM_TEST(fn_802BD3F0, 0, "!"),
    GM_TEST(fn_802BDB70, 0, "ii"), GM_TEST(fn_802BE140, 0, "i"), GM_TEST(fn_802BE160, 0, "i"),
    GM_TEST(fn_802BE180, 0, "i"), GM_TEST(fn_802BE1A0, 0, "i"), GM_TEST(fn_802BE1C0, 0, "i"),
    GM_TEST(fn_802BE800, 0, "i"), GM_TEST(fn_802BE9F0, 0, "!i"), GM_TEST(fn_802BEC60, 0, "!"),
    GM_TEST(fn_802BECC0, 0, "!"), GM_TEST(fn_802BECD0, 0, "!iP"), GM_TEST(fn_802BED00, 0, "!i"),
    GM_TEST(fn_802BF710, 0, "!"), GM_TEST(fn_802BF720, 0, "!iPP"), GM_TEST(fn_802BF760, 0, "!iPP"),
    GM_TEST(fn_802BF7E0, 0, "!"), GM_TEST(fn_802BF9B0, 0, ""), GM_TEST(fn_802BF9C0, 0, ""),
    GM_TEST(fn_802BFD30, 0, "!"), GM_TEST(fn_802BFD40, 0, "!iPP"), GM_TEST(fn_802BFEF0, 0, "!"),
    GM_TEST(fn_802BFF00, 0, "!"), GM_TEST(fn_802BFF10, 0, "!"), GM_TEST(fn_802BFF20, 0, "!"),
    GM_TEST(fn_802C17D0, 0, "!"), GM_TEST(fn_802C51D0, 0, "P"), GM_TEST(fn_802C6020, 0, "!"),
    GM_TEST(fn_802C6030, 0, "!"), GM_TEST(fn_802C61D0, 0, "i"), GM_TEST(fn_802C6530, 0, "!"),
    GM_TEST(fn_802C68C0, 0, ""), GM_TEST(fn_802C9810, 0, ""), GM_TEST(fn_802C9A00, 0, "!"),
    GM_TEST(fn_802C9A10, 0, "!"), GM_TEST(fn_802C9A20, 0, "!"), GM_TEST(fn_802CB3F0, 0, "!"),
    GM_TEST(fn_802CB400, 0, "!"), GM_TEST(fn_802CCDA0, 0, ""), GM_TEST(fn_802CCDC0, 0, "!"),
    GM_TEST(fn_802CDB40, 0, "!"), GM_TEST(fn_802CDB50, 0, "!"), GM_TEST(fn_802CE6F0, 0, "!ii"),
    GM_TEST(fn_802CE840, 0, "!"), GM_TEST(fn_802D1280, 0, "iii"), GM_TEST(fn_802D12B0, 0, ""),
    GM_TEST(fn_802D6630, 0, "!"), GM_TEST(fn_802D78D0, 0, "!ii"), GM_TEST(fn_802D78F0, 0, "!ii"),
    GM_TEST(fn_802D7900, 0, "!ii"), GM_TEST(setScale__Q23EGG6EffectFRCQ34nw4r4math4VEC3, 0, "P"),
    GM_TEST(fn_802D94E0, 0, "i"), GM_TEST(fn_802D9770, 0, ""), GM_TEST(fn_802D98B0, 0, "P"),
    GM_TEST(fn_802D9A80, 0, ""), GM_TEST(fn_802D9AA0, 0, ""), GM_TEST(fn_802D9AC0, 0, ""),
    GM_TEST(fn_802D9BF0, 0, ""), GM_TEST(fn_802D9C10, 0, ""), GM_TEST(fn_802D9C30, 0, ""),
    GM_TEST(fn_802D9D60, 0, ""), GM_TEST(fn_802D9D80, 0, ""), GM_TEST(fn_802D9DA0, 0, ""),
    GM_TEST(fn_802D9ED0, 0, ""), GM_TEST(fn_802D9EF0, 0, ""), GM_TEST(fn_802D9F10, 0, ""),
    GM_TEST(fn_802DAF10, 0, "Pi"), GM_TEST(fn_802DB910, 0, "P"), GM_TEST(fn_802DBC90, 0, ""),
    GM_TEST(fn_802DBCE0, 0, ""), GM_TEST(fn_802DBD40, 0, ""), GM_TEST(fn_802DBD90, 0, ""),
    GM_TEST(fn_802DBDE0, 0, ""), GM_TEST(fn_802DBE30, 0, ""), GM_TEST(fn_802DBE90, 0, ""),
    GM_TEST(fn_802DBEF0, 0, ""), GM_TEST(fn_802DBF50, 0, ""), GM_TEST(fn_802DBFB0, 0, "!i"),
    GM_TEST(fn_802DC080, 0, "!i"), GM_TEST(fn_802DC0F0, 0, "!iii"), GM_TEST(fn_802DC1B0, 0, "ii"),
    GM_TEST(fn_802DC240, 0, "!i"), GM_TEST(fn_802DC2A0, 0, "!i"), GM_TEST(fn_802DC300, 0, "!i"),
    GM_TEST(fn_802DC370, 0, "!i"), GM_TEST(fn_802DC3E0, 0, "!i"), GM_TEST(fn_802DC480, 0, "!i"),
    GM_TEST(fn_802DC4F0, 0, "!i"), GM_TEST(fn_802DC5D0, 0, "ii"), GM_TEST(fn_802DC620, 0, "iii"),
};
static void egg_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < EGG_SCRATCH_LEN; a += 4)
        gm_set_u32(EGG_SCRATCH + a, gm_rand() % 2 ? EGG_SCRATCH + (gm_rand() % EGG_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t egg_arg(char k) {
    if (k == 'P') return EGG_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void egg_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("eggcore")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { EGG_S_PTR, EGG_SCRATCH_LEN - 0x1000, EGG_SCRATCH, 0x1000, EGG_LOWMEM, EGG_LOWMEM_LEN };
    const gm_selftest_t t = { "eggcore", egg_tests, (int)(sizeof egg_tests / sizeof *egg_tests), 300, r, 3, egg_randomize, egg_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
