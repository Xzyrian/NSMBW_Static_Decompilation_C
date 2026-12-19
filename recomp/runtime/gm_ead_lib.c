/* gm_ead_lib.c - EAD's libraries in the main program (0x8015F130-0x80171400): what was not native
 * yet of sLib / cLib, the framework (fBase_c ...), m2d, m3d (the animations' binders), mAllocator_c,
 * mDvd (the DVD commands and the archive loaders), mEf (the effects), mMtx, mPad (the controllers'
 * read), mVideo and the 2D / 3D helpers after them (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_dol-lib.md). The other functions of the range stay where they are: the older natives
 * (gm_s_lib.c, gm_c_lib.c, gm_f_*.c, gm_m_*.c, gm_m3d*.c ...), and the port's hooks (OSReport,
 * rt_core.c). fn_8015F3B0 / fn_8015F410 moved here from
 * gm_pf_family.c.
 *
 * Names: the symbol map's (config/symbols.txt) where it has them, the unit (NSMBW-Decomp's slices:
 * its source file) as a section header; the rest by address (lib_<5 hex>), each with what it
 * calls. Data addresses are #defines named from the symbol map, the vtables by their functions'
 * class, the strings by their text, the rest D_<address> with their section; float constants from
 * the DOL as F_<value> (D_ for doubles). Field offsets stay numbers.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos: if / else, for (;;) loops with GM_LOOP() on every edge the PowerPC code
 * branches back on, do { } while (0) blocks for merge points, a skip flag where a jump leaves two
 * constructs at once). Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */

/* ---- addresses: functions, vtables, strings, data */
#define FN_D_STATE_BASE_C_DT                 0x8015F800u /* dStateBase_c::__dt (a function) */
#define FN_80160230                          0x80160230u /* fn_80160230 (a function) */
#define FN_80162FF0                          0x80162FF0u /* fn_80162FF0 (a function) */
#define FN_8016D090                          0x8016D090u /* fn_8016D090 (a function) */
#define FN_8016D3C0                          0x8016D3C0u /* fn_8016D3C0 (a function) */
#define FN_8016F590                          0x8016F590u /* fn_8016F590 (a function) */
#define FN_8016F6D0                          0x8016F6D0u /* fn_8016F6D0 (a function) */
#define FN_8016F6E0                          0x8016F6E0u /* fn_8016F6E0 (a function) */
#define FN_8016F720                          0x8016F720u /* fn_8016F720 (a function) */
#define FN_802B7B50                          0x802B7B50u /* fn_802B7B50 (a function) */
#define D_802F5A40                           0x802F5A40u /* (.rodata) */
#define STR_80328ACC                         0x80328ACCu /* "%s/%sNP.map" */
#define D_80328AD8                           0x80328AD8u /* (.data) */
#define VT_80328AE8                          0x80328AE8u /* a vtable (its functions unnamed) */
#define VT_80328B18                          0x80328B18u /* a vtable (its functions unnamed) */
#define D_80329460                           0x80329460u /* (.data) */
#define D_803294A0                           0x803294A0u /* (.data) */
#define VT_M2D_SIMPLE_C                      0x803294C0u /* the vtable of m2d::Simple_c (by its functions) */
#define VT_NW4R_LYT_LAYOUT                   0x803294D8u /* the vtable of nw4r::lyt::Layout (by its functions) */
#define VT_80329728                          0x80329728u /* a vtable (its functions unnamed) */
#define VT_80329740                          0x80329740u /* a vtable (its functions unnamed) */
#define VT_80329754                          0x80329754u /* a vtable (its functions unnamed) */
#define VT_80329768                          0x80329768u /* a vtable (its functions unnamed) */
#define VT_8032977C                          0x8032977Cu /* a vtable (its functions unnamed) */
#define VT_80329790                          0x80329790u /* a vtable (its functions unnamed) */
#define VT_803297A4                          0x803297A4u /* a vtable (its functions unnamed) */
#define VT_803297B8                          0x803297B8u /* a vtable (its functions unnamed) */
#define VT_803297CC                          0x803297CCu /* a vtable (its functions unnamed) */
#define VT_803297E0                          0x803297E0u /* a vtable (its functions unnamed) */
#define VT_80329A14                          0x80329A14u /* a vtable (its functions unnamed) */
#define VT_80329C28                          0x80329C28u /* a vtable (its functions unnamed) */
#define VT_8034FC08                          0x8034FC08u /* a vtable (its functions unnamed) */
#define VT_8034FC20                          0x8034FC20u /* a vtable (its functions unnamed) */
#define VT_8034FC38                          0x8034FC38u /* a vtable (its functions unnamed) */
#define VT_8034FC50                          0x8034FC50u /* a vtable (its functions unnamed) */
#define VT_8034FC68                          0x8034FC68u /* a vtable (its functions unnamed) */
#define EGG_SCREEN_S_TVMODE_INFO             0x803504E0u /* EGG::Screen::sTVModeInfo */
#define D_803779F8                           0x803779F8u /* (.bss) */
#define D_STATE_BASE_C_M_NO_STATE            0x80377A04u /* dStateBase_c::mNoState */
#define D_80377A10                           0x80377A10u /* (.bss) */
#define D_80377AB0                           0x80377AB0u /* (.bss) */
#define D_80377AC0                           0x80377AC0u /* (.bss) */
#define D_80377B50                           0x80377B50u /* (.bss) */
#define D_80377B60                           0x80377B60u /* (.bss) */
#define D_80377C30                           0x80377C30u /* (.bss) */
#define D_80377C3C                           0x80377C3Cu /* (.bss) */
#define MEF_LEVEL_LIST                       D_80377C30  /* mEf's list of the running level effects (by use): head, tail (+ 4), count (+ 8); its sentinel is the list less EF_LINK_NEXT */
#define VT_MEF_EFFECT_C                      0x80329A20u /* __vt__Q23mEf8effect_c */
/* mEf::effect_c / levelEffect_c: the fields and the virtual functions (EGG::Effect's order, NSMBW-Decomp's headers) */
#define EF_NAME                              4     /* char [32]: the effect's name */
#define EF_FLAGS                             36    /* u32: the creation flags */
#define EF_LINK_NEXT                         276   /* levelEffect_c: the next in mEf's list */
#define EF_LINK_PREV                         280   /* ... the previous */
#define EF_LV_ON                             284   /* u8: in the list, its effect created */
#define EF_LV_USED                           285   /* u8: asked for this frame */
#define EF_TEMP_FRAME                        320   /* mEf::createEffect: the frame (an effect_c on the stack at sp + 8) */
#define EF_TEMP_SAVEGPR                      320   /* ... _savegpr_27's r11 (sp + 320) */
#define VT_EF_CREATE                         12    /* EGG::Effect::create */
#define VT_EF_FADE                           16    /* EGG::Effect::fade */
#define VT_EF_SET_MTX                        140   /* EGG::Effect::setMtx */
#define VT_EF_UPDATE                         148   /* EGG::Effect::update */
#define VT_EF_CREATE_NAMED                   156   /* createEffect(const char *, int) */
#define MLIST_OFF_TAIL                       4
#define MLIST_OFF_COUNT                      8
#define M_HEAP_GAME_HEAPS                    0x80377C48u /* mHeap::gameHeaps */
#define M_PAD_G_CORE                         0x80377C88u /* mPad::g_core */
#define D_80377C98                           0x80377C98u /* (.bss) */
#define D_80377CA8                           0x80377CA8u /* (.bss) */
#define D_80377D08                           0x80377D08u /* (.bss) */
#define D_80377D68                           0x80377D68u /* (.bss) */
#define EGG_SCREEN_EFFECT_BASE_S_SCREEN      0x80424798u /* EGG::ScreenEffectBase::sScreen */
#define D_80429408                           0x80429408u /* (.sdata) */
#define D_80429418                           0x80429418u /* (.sdata) */
#define STR_8042941C                         0x8042941Cu /* "/maps" */
#define STR_8042943C                         0x8042943Cu /* "Base" */
#define DECOMP_BUFFER_POINTER                0x80429460u /* DecompBufferPointer */
#define D_80429464                           0x80429464u /* (.sdata) */
#define D_80429468                           0x80429468u /* (.sdata) */
#define D_8042946C                           0x8042946Cu /* (.sdata) */
#define STR_80429470                         0x80429470u /* ".szs" */
#define STR_80429478                         0x80429478u /* ".LZ" */
#define STR_8042947C                         0x8042947Cu /* ".LH" */
#define STR_80429480                         0x80429480u /* ".LRC" */
#define STR_80429488                         0x80429488u /* ".RL" */
#define D_80429490                           0x80429490u /* (.sdata) */
#define D_8042A360                           0x8042A360u /* (.sbss) */
#define D_8042A370                           0x8042A370u /* (.sbss) */
#define D_8042A374                           0x8042A374u /* (.sbss) */
#define D_8042A378                           0x8042A378u /* (.sbss) */
#define D_8042A37C                           0x8042A37Cu /* (.sbss) */
#define D_8042A380                           0x8042A380u /* (.sbss) */
#define D_8042A384                           0x8042A384u /* (.sbss) */
#define D_8042A388                           0x8042A388u /* (.sbss) */
#define D_8042A38C                           0x8042A38Cu /* (.sbss) */
#define D_8042A390                           0x8042A390u /* (.sbss) */
#define D_8042A394                           0x8042A394u /* (.sbss) */
#define D_8042A3C0                           0x8042A3C0u /* (.sbss) */
#define NW4R_G3D_G3D_MEM_ALLOCATOR           0x8042A3C8u /* nw4r::g3d::g3dMemAllocator */
#define D_8042A3D8                           0x8042A3D8u /* (.sbss) */
#define D_8042A3DC                           0x8042A3DCu /* (.sbss) */
#define D_8042A410                           0x8042A410u /* (.sbss) */
#define D_8042A414                           0x8042A414u /* (.sbss) */
#define D_8042A418                           0x8042A418u /* (.sbss) */
#define D_8042A41C                           0x8042A41Cu /* (.sbss) */
#define D_8042A420                           0x8042A420u /* (.sbss) */
#define D_8042A424                           0x8042A424u /* (.sbss) */
#define D_8042A428                           0x8042A428u /* (.sbss) */
#define D_8042A429                           0x8042A429u /* (.sbss) */
#define D_8042A42C                           0x8042A42Cu /* (.sbss) */
#define D_8042A430                           0x8042A430u /* (.sbss) */
#define D_8042A434                           0x8042A434u /* (.sbss) */
#define D_8042A438                           0x8042A438u /* (.sbss) */
#define M_HEAP_ASSERT_HEAP                   0x8042A458u /* mHeap::assertHeap */
#define D_8042A460                           0x8042A460u /* (.sbss) */
#define ACTIVE_WIIMOTE_ID                    0x8042A464u /* ActiveWiimoteID */
#define M_PAD_G_CURRENT_CORE                 0x8042A468u /* mPad::g_currentCore */
#define D_8042A46C                           0x8042A46Cu /* (.sbss) */
#define D_8042A470                           0x8042A470u /* (.sbss) */
#define D_8042A474                           0x8042A474u /* (.sbss) */
#define D_8042A478                           0x8042A478u /* (.sbss) */
#define D_8042A47C                           0x8042A47Cu /* (.sbss) */
#define M_VIDEO_M_VIDEO                      0x8042A480u /* mVideo::m_video */
#define NW4R_LYT_LAYOUT_MSP_ALLOCATOR        0x8042ADC8u /* nw4r::lyt::Layout::mspAllocator */
#define D_8042AE70                           0x8042AE70u /* (.sbss) */
#define EGG_GLOBAL_DRAW_STATE_S_DRAW_FLAG    0x8042AED8u /* EGG::GlobalDrawState::sDrawFlag */
#define EGG_SCREEN_S_TVMODE                  0x8042AF08u /* EGG::Screen::sTVMode */
#define EGG_EFFECT_MANAGER_S_EFFECT_MANAGER  0x8042AFD0u /* EGG::EffectManager::sEffectManager */
#define D_8042DC08                           0x8042DC08u /* (.sdata2) */
#define STR_8042DC40                         0x8042DC40u /* "C0" */
#define STR_8042DCA0                         0x8042DCA0u /* "C0" */
#define STR_8042DCE8                         0x8042DCE8u /* "C0" */
#define STR_8042DD40                         0x8042DD40u /* "C0" */
#define STR_8042DD80                         0x8042DD80u /* "C0" */
#define D_CC008000                           0xCC008000u /* (by use) */

/* ---- float constants (.sdata2) */
#define F_10430_4                            0x8042DC10u /* 10430.3779296875 */
#define F_0_DC30                             0x8042DC30u /* 0.0 */
#define F_1_DC34                             0x8042DC34u /* 1.0 */
#define F_0_730769                           0x8042DC48u /* 0.7307692170143127 */
#define F_500                                0x8042DC4Cu /* 500.0 */
#define F_1_DC98                             0x8042DC98u /* 1.0 */
#define F_M1                                 0x8042DC9Cu /* -1.0 */
#define F_0_DCC0                             0x8042DCC0u /* 0.0 */
#define F_1_DCE0                             0x8042DCE0u /* 1.0 */
#define F_416                                0x8042DCF0u /* 416.0 */
#define F_304_DCF4                           0x8042DCF4u /* 304.0 */
#define F_M228_DCF8                          0x8042DCF8u /* -228.0 */
#define F_228_DCFC                           0x8042DCFCu /* 228.0 */
#define F_0_DD00                             0x8042DD00u /* 0.0 */
#define F_1_DD04                             0x8042DD04u /* 1.0 */
#define F_0_DD08                             0x8042DD08u /* 0.0 */
#define F_1_DD0C                             0x8042DD0Cu /* 1.0 */
#define F_0_DD28                             0x8042DD28u /* 0.0 */
#define F_0_DD30                             0x8042DD30u /* 0.0 */
#define F_0_8                                0x8042DD38u /* 0.800000011920929 */
#define F_0_1                                0x8042DD3Cu /* 0.10000000149011612 */
#define F_0_DD48                             0x8042DD48u /* 0.0 */
#define F_1_DD4C                             0x8042DD4Cu /* 1.0 */
#define F_0_00390625                         0x8042DD50u /* 0.00390625 */
#define F_1_36842                            0x8042DD60u /* 1.368420958518982 */
#define F_1_DD64                             0x8042DD64u /* 1.0 */
#define F_128                                0x8042DD68u /* 128.0 */
#define F_0_5                                0x8042DD6Cu /* 0.5 */
#define F_0_DD70                             0x8042DD70u /* 0.0 */
#define F_608                                0x8042DD74u /* 608.0 */
#define F_456                                0x8042DD78u /* 456.0 */
#define F_M0_5                               0x8042DD7Cu /* -0.5 */
#define F_304_DD88                           0x8042DD88u /* 304.0 */
#define F_M228_DD8C                          0x8042DD8Cu /* -228.0 */
#define F_228_DD90                           0x8042DD90u /* 228.0 */

/* ================================================================== s_crc.cpp */

/* 0x8015F130: calls OSCalcCRC32 */
static void lib_5f130(GM_CTX) {
    hle_OSCalcCRC32(ctx, base);
}

/* ================================================================== s_lib.cpp */

/* 0x8015F3B0: calls fn_8015F3C0 */
static void lib_5f3b0(GM_CTX) {
    hle_fn_8015F3C0(ctx, base);
}

/* 0x8015F410: calls fn_8015F420 */
static void lib_5f410(GM_CTX) {
    hle_fn_8015F420(ctx, base);
}

/* 0x8015F470: calls fn_8015F480 */
static void lib_5f470(GM_CTX) {
    hle_fn_8015F480(ctx, base);
}

/* 0x8015F560: a leaf */
static void lib_5f560(GM_CTX) {
    R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
    if (CMPS(R(7), R(4)) != 0) {
        if (CMPS(R(5), 0) != 0) {
            R(8) = R(5);
            if (CR_BIT(ctx, 0)) {
                R(0) = R(5) + 0x0u;
                R(6) = 32767;
                if (CMPU(R(0), 0x8000u) != 0) {
                    R(0) = (uint32_t)-(int32_t)R(5);
                    R(6) = (uint32_t)(int16_t)R(0);
                }
                R(5) = R(6);
            }
            R(0) = R(7) - R(4);
            R(0) = (uint32_t)(int16_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = (uint32_t)-(int32_t)R(5);
                R(5) = (uint32_t)(int16_t)R(0);
            }
            R(0) = (uint32_t)(int16_t)R(5);
            R(6) = (uint32_t)(int16_t)R(8);
            R(0) = (int32_t)R(6) * (int32_t)R(0);
            CR0(ctx, R(0));
            R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
            R(5) = R(5) + R(8);
            gm_set_u16(R(3) + 0, R(5));
            if (CR_BIT(ctx, 1)) {
                R(0) = (uint32_t)(int16_t)R(5);
                R(0) = R(0) - R(4);
                R(0) = (uint32_t)(int16_t)R(0);
                R(0) = (int32_t)R(6) * (int32_t)R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    gm_set_u16(R(3) + 0, R(4));
                    R(3) = 1;
                    return;
                }
            }
        }
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* ================================================================== s_printf.cpp */

/* 0x8015F6D0: a leaf */
static void lib_5f6d0(GM_CTX) {
    R(3) = gm_u32(D_80429408);
}

/* 0x8015F6E0: calls fn_8015F6D0; virtual calls; a 16-byte frame */
static void lib_5f6e0(GM_CTX) {
    I2_FN(0x8015F6E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8015F700u, hle_fn_8015F6D0);
    R(12) = R(3);
    R(3) = R(30);
    R(4) = R(31);
    ctx->ctr = R(12);
    ctx->lr = 0x8015F714u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8015F7B0 vprintf: calls fn_8015F6E0 */
static void lib_vprintf(GM_CTX) {
    hle_fn_8015F6E0(ctx, base);
}

/* ================================================================== s_StateID.cpp */

/* 0x8015F940: calls dStateBase_c::__ct, __register_global_object; a 16-byte frame */
static void lib_5f940(GM_CTX) {
    I2_FN(0x8015F940u);
    R(4) = 0;
    R(0) = 0;
    NV_R(31, GM_HA(D_STATE_BASE_C_M_NO_STATE));
    R(3) = D_STATE_BASE_C_M_NO_STATE;
    gm_set_u32(D_8042A360, R(0));
    BL(0x8015F968u, hle___ct__12dStateBase_cFPCc);
    R(4) = GM_HA(FN_D_STATE_BASE_C_DT);
    R(5) = GM_HA(D_803779F8);
    R(3) = R(31) + 31236;
    R(4) = FN_D_STATE_BASE_C_DT;
    R(5) = D_803779F8;
    BL(0x8015F980u, __register_global_object_802DC780);
}

/* ================================================================== c_dylink.cpp */

/* 0x8015FE50: calls __dl__FPv; a 16-byte frame */
static void lib_5fe50(GM_CTX) {
    I2_FN(0x8015FE50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(3) + 4);
        if (CMPS(R(5), 0) != 0) {
            R(0) = gm_u32(R(3) + 8);
            gm_set_u32(R(5) + 8, R(0));
        }
        R(5) = gm_u32(R(3) + 8);
        if (CMPS(R(5), 0) != 0) {
            R(0) = gm_u32(R(3) + 4);
            gm_set_u32(R(5) + 4, R(0));
        }
        R(0) = gm_u32(D_8042A370);
        if (CMPU(R(0), R(3)) == 0) {
            R(0) = gm_u32(R(3) + 8);
            gm_set_u32(D_8042A370, R(0));
        }
        R(0) = gm_u32(D_8042A374);
        if (CMPU(R(0), R(3)) == 0) {
            R(0) = gm_u32(R(3) + 4);
            gm_set_u32(D_8042A374, R(0));
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(0) = 0;
        gm_set_u32(R(3) + 8, R(0));
        gm_set_u32(R(3) + 4, R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(31);
            BL(0x8015FED8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8015FEF0: a leaf */
static void lib_5fef0(GM_CTX) {
    R(4) = GM_HA(VT_80328B18);
    R(0) = 0;
    R(4) = VT_80328B18;
    gm_set_u32(R(3) + 12, R(4));
    gm_set_u16(R(3) + 0, R(0));
    gm_set_u16(R(3) + 2, R(0));
    gm_set_u32(R(3) + 8, R(0));
    R(0) = gm_u32(D_8042A370);
    if (CMPS(R(0), 0) == 0) {
        gm_set_u32(D_8042A370, R(3));
    }
    R(4) = gm_u32(D_8042A374);
    gm_set_u32(R(3) + 4, R(4));
    if (CMPS(R(4), 0) != 0) {
        gm_set_u32(R(4) + 8, R(3));
    }
    gm_set_u32(D_8042A374, R(3));
}

/* 0x8015FF40: virtual calls; a 16-byte frame */
static void lib_5ff40(GM_CTX) {
    I2_FN(0x8015FF40u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 0);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 12);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        ctx->lr = 0x8015FF70u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 12);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8015FF84u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u16(R(31) + 2);
            if (CMPU(R(3), 0xFFFFu) < 0) {
                R(0) = R(3) + 1;
                gm_set_u16(R(31) + 2, R(0));
            }
        } else {
            R(3) = 0;
            return;
        }
    }
    R(3) = gm_u16(R(31) + 0);
    if (CMPU(R(3), 0xFFFFu) < 0) {
        R(0) = R(3) + 1;
        gm_set_u16(R(31) + 0, R(0));
    }
    R(3) = 1;
}

/* 0x8015FFE0: a leaf */
static void lib_5ffe0(GM_CTX) {
    R(3) = 1;
}

/* 0x8015FFF0: a leaf */
static void lib_5fff0(GM_CTX) {
    R(3) = 1;
}

/* 0x80160000: a leaf */
static void lib_60000(GM_CTX) {
    R(3) = 1;
}

/* 0x80160010: a leaf */
static void lib_60010(GM_CTX) {
    R(3) = 1;
}

/* 0x80160020: virtual calls */
static void lib_60020(GM_CTX) {
    R(0) = gm_u16(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(3) + 12);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80160050: a leaf */
static void lib_60050(GM_CTX) {
    R(3) = 1;
}

/* 0x80160060: a leaf */
static void lib_60060(GM_CTX) {

}

/* 0x80160070: a leaf */
static void lib_60070(GM_CTX) {
    R(3) = 0;
}

/* 0x80160080: calls fn_8015FEF0; a 32-byte frame */
static void lib_60080(GM_CTX) {
    I2_FN(0x80160080u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x801600A8u, hle_fn_8015FEF0);
    R(3) = GM_HA(VT_80328AE8);
    R(0) = 0;
    R(3) = VT_80328AE8;
    gm_set_u32(R(29) + 12, R(3));
    R(3) = R(29);
    gm_set_u32(R(29) + 20, R(0));
    gm_set_u32(R(29) + 24, R(0));
    gm_set_u32(R(29) + 28, R(0));
    gm_set_u32(R(29) + 32, R(30));
    gm_set_u8(R(29) + 36, R(0));
    gm_set_u8(R(29) + 37, R(0));
    gm_set_u16(R(29) + 38, R(0));
    gm_set_u32(R(29) + 40, R(0));
    gm_set_u32(R(29) + 44, R(0));
    gm_set_u32(R(29) + 48, R(31));
    gm_set_u32(R(29) + 52, R(0));
}

/* 0x80160110: calls fn_80160930, fn_8015FE50, __dl__FPv; a 16-byte frame */
static void lib_60110(GM_CTX) {
    I2_FN(0x80160110u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 52;
        BL(0x80160140u, hle_fn_80160930);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8016014Cu, hle_fn_8015FE50);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8016015Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80160180: a leaf */
static void lib_60180(GM_CTX) {
    R(3) = gm_u32(R(3) + 32);
}

/* 0x80160190: calls __nw__FUlPv, EGG::DvdFile::__ct; virtual calls; a 16-byte frame */
static void lib_60190(GM_CTX) {
    I2_FN(0x80160190u);
    R(4) = 208;
    R(5) = 4;
    NV_R(31, R(3));
    gm_set_u32(D_8042A384, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x801601C0u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(D_8042A37C, R(3));
    R(4) = R(3);
    R(3) = 208;
    BL(0x801601D0u, hle___nw__FUlPv);
    if (CMPS(R(3), 0) != 0) {
        BL(0x801601DCu, hle___ct__Q23EGG7DvdFileFv);
    }
    R(0) = 208;
    gm_set_u32(D_8042A378, R(0));
    R(3) = R(31);
    R(4) = 4;
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x801601FCu; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(D_8042A388, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ctx->lr = 0x80160214u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(D_8042A38C, R(3));
}

/* 0x80160230: virtual calls */
static void lib_60230(GM_CTX) {
    R(12) = gm_u32(R(3) + 12);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80160240: virtual calls; a 16-byte frame */
static void lib_60240(GM_CTX) {
    I2_FN(0x80160240u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 48);
    R(0) = gm_u32(D_8042A384);
    if (CMPU(R(4), R(0)) == 0) {
        R(3) = R(4);
        R(4) = 4;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8016027Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(D_8042A388);
        if (CMPU(R(0), R(3)) > 0) {
            gm_set_u32(D_8042A388, R(3));
        }
        R(3) = gm_u32(R(31) + 48);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        ctx->lr = 0x801602A0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(D_8042A38C);
        if (CMPU(R(0), R(3)) > 0) {
            gm_set_u32(D_8042A38C, R(3));
        }
    }
}

/* 0x801602D0: a leaf */
static void lib_602d0(GM_CTX) {
    R(5) = 0;
    for (;;) {
        if (CMPS(R(4), 0) != 0) {
            GM_LOOP();
            R(0) = gm_u16(R(3) + 0);
            R(4) = R(4) - 2;
            R(3) = R(3) + 2;
            R(5) = R(5) + R(0);
        } else {
            R(3) = R(5);
            return;
        }
    }
}

/* 0x80160300: calls snprintf, mDvd_toMainRam_c::create, mDvd_command_c::waitDone, fn_80160240,
 * mDvd_command_c::destroy, fn_801602D0; virtual calls; a 96-byte frame */
static void lib_60300(GM_CTX) {
    I2_FN(0x80160300u);
    R(0) = gm_u32(R(3) + 20);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 48);
        NV_R(27, 0);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(D_8042A384);
            gm_set_u32(R(3) + 48, R(0));
        }
        NV_R(30, 0);
        NV_R(28, 0x80330000u);
        NV_R(29, 3);
        for (;;) {
            R(4) = gm_u32(R(31) + 20);
            if (CMPS(R(4), 0) != 0) {
                R(3) = gm_u32(R(31) + 48);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                ctx->lr = 0x80160370u; ppc_call_indirect(ctx, base, ctx->ctr);
                gm_set_u32(R(31) + 20, R(30));
            }
            R(6) = gm_u32(D_80429418);
            R(3) = R(1) + 8;
            R(7) = gm_u32(R(31) + 32);
            R(5) = R(28) - 30016;
            R(4) = 64;
            CR_SETBIT(ctx, 6, 0);       /* (crclr 6: no float arguments for the variadic callee) */
            BL(0x80160390u, snprintf_802E16E8);
            R(0) = gm_u32(R(31) + 20);
            if (CMPS(R(0), 0) == 0) {
                R(5) = gm_u32(R(31) + 48);
                R(3) = R(1) + 8;
                R(4) = 1;
                BL(0x801603ACu, hle_create__16mDvd_toMainRam_cFPCcUcPQ23EGG4Heap);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                gm_set_u32(D_8042A380, R(3));
                if (!CR_BIT(ctx, 2)) {
                    BL(0x801603BCu, hle_waitDone__14mDvd_command_cCFv);
                    R(3) = R(31);
                    BL(0x801603C4u, hle_fn_80160240);
                    R(3) = gm_u32(D_8042A380);
                    R(0) = gm_u32(R(3) + 16);
                    gm_set_u32(R(3) + 16, R(30));
                    gm_set_u32(R(31) + 20, R(0));
                    R(3) = gm_u32(D_8042A380);
                    BL(0x801603DCu, hle_destroy__14mDvd_command_cFv);
                    gm_set_u32(D_8042A380, R(30));
                    R(0) = gm_u32(R(31) + 20);
                    if (CMPS(R(0), 0) != 0) {
                        gm_set_u32(R(31) + 40, R(30));
                        gm_set_u8(R(31) + 36, R(29));
                    }
                }
            }
            R(3) = gm_u32(R(31) + 20);
            if (CMPS(R(3), 0) != 0) {
                R(4) = gm_u32(R(31) + 40);
                if (CMPS(R(4), 0) <= 0) {
                    R(3) = gm_u8(R(31) + 37);
                    if (CMPU(R(3), 0xFFu) >= 0) {
                        break;
                    } else {
                        R(0) = R(3) + 1;
                        gm_set_u8(R(31) + 37, R(0));
                        break;
                    }
                } else {
                    BL(0x80160418u, hle_fn_801602D0);
                    R(4) = gm_u8(R(31) + 37);
                    if (CMPS(R(4), 0) != 0) {
                        R(0) = gm_u16(R(31) + 38);
                        R(3) = R(3) & 0xFFFFu;
                        if (CMPU(R(3), R(0)) == 0) {
                            if (CMPU(R(4), 0xFFu) >= 0) {
                                break;
                            } else {
                                R(0) = R(4) + 1;
                                gm_set_u8(R(31) + 37, R(0));
                                break;
                            }
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(27), 2);
                            gm_set_u8(R(31) + 37, R(30));
                            if (!CR_BIT(ctx, 0)) {
                                R(3) = 0;
                                R(11) = R(1) + 96;
                                return;
                            } else {
                                NV_R(27, R(27) + 1);
                                GM_LOOP();
                            }
                        }
                    } else {
                        R(0) = R(4) + 1;
                        gm_set_u16(R(31) + 38, R(3));
                        gm_set_u8(R(31) + 37, R(0));
                        GM_LOOP();
                    }
                }
            } else {
                R(3) = 0;
                R(11) = R(1) + 96;
                return;
            }
        }
        R(3) = R(31);
        BL(0x80160490u, hle_fn_80160240);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
    R(11) = R(1) + 96;
}

/* 0x801604B0: calls mDvd_callback_c::create, mDvd_command_c::destroy; a 16-byte frame */
static void lib_604b0(GM_CTX) {
    I2_FN(0x801604B0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 20);
        if (CMPS(R(0), 0) == 0) {
            R(3) = GM_HA(FN_80160230);
            R(4) = R(31);
            R(3) = FN_80160230;
            BL(0x801604F4u, hle_create__15mDvd_callback_cFPFPv_PvPv);
            gm_set_u32(R(31) + 44, R(3));
        } else {
            R(3) = 1;
            return;
        }
    }
    R(3) = gm_u32(R(31) + 44);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 8);
        if (CMPS(R(0), 0) != 0) {
            BL(0x80160514u, hle_destroy__14mDvd_command_cFv);
            R(0) = 0;
            gm_set_u32(R(31) + 44, R(0));
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80160540: virtual calls; a 16-byte frame */
static void lib_60540(GM_CTX) {
    I2_FN(0x80160540u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 20);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(3) + 48);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x80160574u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = 0;
        gm_set_u32(R(31) + 20, R(0));
    }
    R(3) = 1;
}

/* 0x801605A0: a leaf */
static void lib_605a0(GM_CTX) {

}

/* 0x801605B0: calls EGG::ExpHeap::getSizeForMBlock, OSLink, OSLinkFixed, snprintf, fn_80160990,
 * fn_80160240; virtual calls; a 96-byte frame */
static void lib_605b0(GM_CTX) {
    I2_FN(0x801605B0u);
    do {
        NV_R(29, R(3));
        R(5) = gm_u32(R(3) + 20);
        if (CMPS(R(5), 0) != 0) {
            R(4) = gm_u32(R(5) + 72);
            R(3) = R(5);
            R(0) = R(4) + 31;
            NV_R(31, R(0) & 0xFFFFFFE0u);
            NV_R(30, R(5) + R(31));
            BL(0x801605F0u, hle_getSizeForMBlock__Q23EGG7ExpHeapFPCv);
            if (CMPS(R(3), 0) != 0) {
                R(4) = gm_u32(R(29) + 20);
                R(0) = gm_u32(R(4) + 32);
                R(5) = R(31) + R(0);
                if (CMPU(R(5), R(3)) >= 0) {
                    R(3) = gm_u32(R(29) + 48);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 32);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8016069Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 0) <= 0) {
                        R(3) = gm_u32(R(29) + 48);
                        R(5) = 32;
                        R(4) = gm_u32(R(29) + 20);
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = gm_u32(R(4) + 32);
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        ctx->lr = 0x801606DCu; ppc_call_indirect(ctx, base, ctx->ctr);
                        if (CMPS(R(3), 0) == 0) {
                            break;
                        } else {
                            gm_set_u32(R(29) + 24, R(3));
                            R(4) = R(3);
                            R(3) = gm_u32(R(29) + 20);
                            BL(0x801606F4u, hle_OSLinkFixed);
                            if (CMPS(R(3), 0) == 0) {
                                break;
                            } else {
                                R(3) = gm_u32(R(29) + 48);
                                R(5) = R(31);
                                R(4) = gm_u32(R(29) + 20);
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 32);
                                ctx->ctr = R(12);
                                ctx->lr = 0x80160718u; ppc_call_indirect(ctx, base, ctx->ctr);
                            }
                        }
                    } else {
                        R(3) = gm_u32(R(29) + 20);
                        R(4) = R(30);
                        BL(0x801606B0u, hle_OSLinkFixed);
                        if (CMPS(R(3), 0) == 0) {
                            break;
                        }
                    }
                } else {
                    R(3) = R(4);
                    R(4) = R(30);
                    BL(0x8016065Cu, hle_OSLinkFixed);
                    if (CMPS(R(3), 0) == 0) {
                        break;
                    } else {
                        R(3) = gm_u32(R(29) + 48);
                        R(4) = gm_u32(R(29) + 20);
                        R(12) = gm_u32(R(3) + 0);
                        R(0) = gm_u32(R(4) + 32);
                        R(12) = gm_u32(R(12) + 32);
                        R(5) = R(31) + R(0);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80160684u; ppc_call_indirect(ctx, base, ctx->ctr);
                    }
                }
            } else {
                R(3) = gm_u32(R(29) + 48);
                R(5) = 32;
                R(4) = gm_u32(R(29) + 20);
                R(12) = gm_u32(R(3) + 0);
                R(4) = gm_u32(R(4) + 32);
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x80160618u; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(3), 0) == 0) {
                    break;
                } else {
                    gm_set_u32(R(29) + 24, R(3));
                    R(4) = R(3);
                    R(3) = gm_u32(R(29) + 20);
                    BL(0x80160630u, hle_OSLink);
                    if (CMPS(R(3), 0) == 0) {
                        break;
                    }
                }
            }
            R(12) = gm_u32(R(29) + 12);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x8016072Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = gm_u32(D_8042A378);
            R(5) = GM_HA(STR_80328ACC);
            R(5) = STR_80328ACC;
            R(4) = 64;
            R(0) = R(0) + R(3);
            gm_set_u32(D_8042A378, R(0));
            R(3) = R(1) + 8;
            R(6) = STR_8042941C;
            R(7) = gm_u32(R(29) + 32);
            CR_SETBIT(ctx, 6, 0);       /* (crclr 6: no float arguments for the variadic callee) */
            BL(0x80160758u, snprintf_802E16E8);
            R(5) = gm_u32(R(29) + 20);
            R(3) = R(29) + 52;
            R(4) = R(1) + 8;
            BL(0x80160768u, hle_fn_80160990);
            R(3) = gm_u32(R(29) + 20);
            R(12) = gm_u32(R(3) + 52);
            ctx->ctr = R(12);
            ctx->lr = 0x80160778u; ppc_call_indirect(ctx, base, ctx->ctr);
            gm_set_u32(R(29) + 28, R(3));
            R(3) = R(29);
            BL(0x80160784u, hle_fn_80160240);
            R(3) = 1;
            return;
        }
    } while (0);
    R(4) = gm_u32(R(29) + 24);
    NV_R(31, 0);
    gm_set_u8(R(29) + 37, R(31));
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(29) + 48);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x801607B4u; ppc_call_indirect(ctx, base, ctx->ctr);
        gm_set_u32(R(29) + 24, R(31));
    }
    R(4) = gm_u32(R(29) + 20);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(29) + 48);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x801607D8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = 0;
        gm_set_u32(R(29) + 20, R(0));
    }
    R(3) = 0;
}

/* 0x80160800: calls fn_801609D0, OSUnlink; virtual calls; a 16-byte frame */
static void lib_60800(GM_CTX) {
    I2_FN(0x80160800u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 20);
    R(12) = gm_u32(R(4) + 56);
    ctx->ctr = R(12);
    ctx->lr = 0x80160824u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 52;
    BL(0x8016082Cu, hle_fn_801609D0);
    R(3) = gm_u32(R(31) + 20);
    BL(0x80160834u, OSUnlink_801B2190);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 12);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x80160858u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(D_8042A378);
        R(0) = R(0) - R(3);
        gm_set_u32(D_8042A378, R(0));
        R(4) = gm_u32(R(31) + 24);
        if (CMPS(R(4), 0) != 0) {
            R(3) = gm_u32(R(31) + 48);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            ctx->lr = 0x80160884u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = 0;
            gm_set_u32(R(31) + 24, R(0));
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x801608B0: calls EGG::ExpHeap::getSizeForMBlock; a 16-byte frame */
static void lib_608b0(GM_CTX) {
    I2_FN(0x801608B0u);
    R(0) = gm_u32(R(3) + 20);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(0);
        BL(0x801608D8u, hle_getSizeForMBlock__Q23EGG7ExpHeapFPCv);
        R(0) = gm_u32(R(31) + 24);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(31) + 20);
            R(0) = gm_u32(R(4) + 32);
            R(3) = R(3) + R(0);
        }
    }
}

/* 0x80160910: a leaf */
static void lib_60910(GM_CTX) {
    R(0) = gm_u8(R(3) + 36);
    R(3) = GM_HA(D_80328AD8);
    R(3) = D_80328AD8;
    R(0) = rotl32(R(0), 2) & 0xCu;
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x80160930: calls fn_801609D0, __dl__FPv; a 16-byte frame */
static void lib_60930(GM_CTX) {
    I2_FN(0x80160930u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 0);
        if (CMPS(R(0), 0) != 0) {
            BL(0x80160964u, hle_fn_801609D0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80160974u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80160990: calls nw4r::db::MapFile_RegistOnDvd; a 16-byte frame */
static void lib_60990(GM_CTX) {
    I2_FN(0x80160990u);
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x801609ACu, hle_MapFile_RegistOnDvd__Q24nw4r2dbFPvPCcPC12OSModuleInfo);
    gm_set_u32(R(31) + 0, R(3));
}

/* 0x801609D0: calls nw4r::db::MapFile_Unregist; a 16-byte frame */
static void lib_609d0(GM_CTX) {
    I2_FN(0x801609D0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 0);
    BL(0x801609ECu, MapFile_Unregist__Q24nw4r2dbFPQ34nw4r2db7MapFile_802357A0);
    R(0) = 0;
    gm_set_u32(R(31) + 0, R(0));
}

/* 0x80160A10: a leaf */
static void lib_60a10(GM_CTX) {

}

/* 0x80160A20: virtual calls; a 16-byte frame */
static void lib_60a20(GM_CTX) {
    I2_FN(0x80160A20u);
    NV_R(31, R(3));
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        if (CMPS(R(12), 0) != 0) {
            GM_LOOP();
            ctx->ctr = R(12);
            ctx->lr = 0x80160A40u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(31, R(31) + 4);
        } else {
            return;
        }
    }
}

/* 0x80160A70: virtual calls; a 16-byte frame */
static void lib_60a70(GM_CTX) {
    I2_FN(0x80160A70u);
    NV_R(31, R(3));
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        if (CMPS(R(12), 0) != 0) {
            GM_LOOP();
            ctx->ctr = R(12);
            ctx->lr = 0x80160A90u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(31, R(31) + 4);
        } else {
            return;
        }
    }
}

/* 0x80160AC0: a leaf */
static void lib_60ac0(GM_CTX) {
    R(3) = STR_8042943C;
}

/* ================================================================== c_lib.cpp */

/* 0x80160AD0: calls memset */
static void lib_60ad0(GM_CTX) {
    memset_800046B4(ctx, base);
}

/* ================================================================== c_m3d.cpp */

/* 0x80161060: calls PSVECScale, PSVECAdd; a 32-byte frame */
static void lib_61060(GM_CTX) {
    I2_FN(0x80161060u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(4);
    R(4) = R(1) + 8;
    BL(0x80161088u, PSVECScale_801C1450);
    R(4) = R(30);
    R(5) = R(31);
    R(3) = R(1) + 8;
    BL(0x80161098u, PSVECAdd_801C13F0);
}

/* 0x801610B0: calls PSVECSubtract, fn_80161060; a 48-byte frame */
static void lib_610b0(GM_CTX) {
    I2_FN(0x801610B0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(5));
    R(5) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(4);
    R(4) = R(30);
    BL(0x801610E4u, PSVECSubtract_801C1420);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30);
    R(5) = R(31);
    R(4) = R(1) + 8;
    BL(0x801610F8u, hle_fn_80161060);
}

/* ================================================================== c_math.cpp */

/* 0x80161120: calls fmod; a 16-byte frame */
static void lib_61120(GM_CTX) {
    I2_FN(0x80161120u);
    { uint32_t ea_ = D_8042DC08; ctx->f[2].u = ld64(base, ea_); }
    BL(0x80161134u, hle_fmod);
    F(1) = frsp(F(1));
    LFS(0, F_10430_4);
    FS(0, F(1) * F(0));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 8); st64(base, ea_, ctx->f[0].u); }
    R(3) = gm_u32(R(1) + 12);
    if (CMPS(R(3), -32768) >= 0) {
        if (CMPS(R(3), 32767) > 0) {
            R(3) = R(3) + 0xFFFF0000u;
        }
    } else {
        R(3) = R(3) + 0x10000u;
    }
    R(3) = (uint32_t)(int16_t)R(3);
}

/* 0x80161440: a leaf */
static void lib_61440(GM_CTX) {
    R(3) = 100;
    R(0) = 101;
    gm_set_u32(D_8042A390, R(3));
    gm_set_u32(D_8042A394, R(0));
}

/* ================================================================== c_owner_set.cpp */

/* 0x80161740: a leaf */
static void lib_61740(GM_CTX) {

}

/* ================================================================== f_arc_load.cpp */

/* 0x80161920: virtual calls; a 16-byte frame */
static void lib_61920(GM_CTX) {
    I2_FN(0x80161920u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 2);
            R(0) = R(4) - 1;
            gm_set_u16(R(3) + 2, R(0));
            for (;;) {
                R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 2);
                if (CMPS(R(0), 0) >= 0) {
                    GM_LOOP();
                    R(12) = gm_u32(R(31) + 16);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(4) = gm_u32(R(31) + 4);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 16);
                    R(4) = gm_u32(R(4) + R(0));
                    ctx->ctr = R(12);
                    ctx->lr = 0x80161980u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 2);
                    R(0) = R(3) - 1;
                    gm_set_u16(R(31) + 2, R(0));
                } else {
                    return;
                }
            }
        }
    }
}

/* 0x801619B0: virtual calls; a 32-byte frame */
static void lib_619b0(GM_CTX) {
    I2_FN(0x801619B0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
        if (CMPS(R(0), 2) != 0) {
            NV_R(31, 0);
            for (;;) {
                R(0) = (uint32_t)(int16_t)gm_u16(R(29) + 2);
                R(3) = gm_u32(R(29) + 4);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(4) = gm_u32(R(3) + R(0));
                if (CMPS(R(4), 0) != 0) {
                    GM_LOOP();
                    R(12) = gm_u32(R(29) + 16);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 12);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80161A0Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(0) = (uint32_t)(int16_t)R(3);
                    gm_set_u16(R(29) + 0, R(3));
                    if (CMPS(R(0), 2) != 0) {
                        break;
                    } else {
                        R(3) = (uint32_t)(int16_t)gm_u16(R(29) + 2);
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                        gm_set_u16(R(29) + 14, R(31));
                        R(0) = R(3) + 1;
                        gm_set_u16(R(29) + 2, R(0));
                        if (CR_BIT(ctx, 2)) {
                            break;
                        }
                    }
                } else {
                    break;
                }
            }
            R(3) = (uint32_t)(int16_t)gm_u16(R(29) + 0);
            return;
        }
    }
    R(3) = 2;
}

/* 0x80161A70: calls fn_801619B0; a 16-byte frame */
static void lib_61a70(GM_CTX) {
    I2_FN(0x80161A70u);
    NV_R(31, R(3));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 0);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 0;
        BL(0x80161A98u, hle_fn_801619B0);
        gm_set_u16(R(31) + 0, R(3));
    }
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 0);
    if (CMPS(R(0), 1) != 0) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* ================================================================== f_base.cpp */

/* 0x80161D90: a leaf */
static void lib_61d90(GM_CTX) {
    R(3) = 1;
}

/* 0x801620D0 fBase_c::onExecute: a leaf */
static void lib_fBase_c_onExecute(GM_CTX) {
    R(3) = 1;
}

/* 0x801628B0 fBase_c::heapCreated: a leaf */
static void lib_fBase_c_heapCreated(GM_CTX) {
    R(3) = 1;
}

/* ================================================================== f_manager.cpp */

/* 0x80162ED0: calls __construct_array; a 80-byte frame */
static void lib_62ed0(GM_CTX) {
    I2_FN(0x80162ED0u);
    NV_R(18, GM_HA(D_80329460));
    NV_R(19, GM_HA(D_80377A10));
    NV_R(18, D_80329460);
    R(4) = GM_HA(FN_80162FF0);
    NV_R(19, D_80377A10);
    NV_R(20, 0);
    R(5) = R(18) + 0;
    R(6) = R(18) + 12;
    R(9) = R(18) + 24;
    NV_R(15, R(18) + 36);
    NV_R(17, R(18) + 48);
    NV_R(25, R(19) + 16);
    NV_R(29, R(19) + 36);
    R(11) = R(19) + 56;
    R(8) = R(19) + 76;
    NV_R(26, gm_u32(R(18) + 12));
    NV_R(27, gm_u32(R(6) + 4));
    NV_R(21, R(19) + 0);
    NV_R(28, gm_u32(R(6) + 8));
    R(3) = R(19) + 96;
    NV_R(22, gm_u32(R(18) + 0));
    R(4) = FN_80162FF0;
    NV_R(23, gm_u32(R(5) + 4));
    R(6) = 8;
    NV_R(24, gm_u32(R(5) + 8));
    R(5) = 0;
    NV_R(30, gm_u32(R(18) + 24));
    R(7) = 8;
    NV_R(31, gm_u32(R(9) + 4));
    R(12) = gm_u32(R(9) + 8);
    R(10) = gm_u32(R(18) + 36);
    R(9) = gm_u32(R(15) + 4);
    R(0) = gm_u32(R(15) + 8);
    NV_R(15, gm_u32(R(18) + 48));
    NV_R(16, gm_u32(R(17) + 4));
    NV_R(18, gm_u32(R(17) + 8));
    gm_set_u32(R(19) + 0, R(20));
    gm_set_u32(R(21) + 4, R(22));
    gm_set_u32(R(21) + 8, R(23));
    gm_set_u32(R(21) + 12, R(24));
    gm_set_u32(R(19) + 16, R(20));
    gm_set_u32(R(25) + 4, R(20));
    gm_set_u32(R(25) + 8, R(26));
    gm_set_u32(R(25) + 12, R(27));
    gm_set_u32(R(25) + 16, R(28));
    gm_set_u32(R(19) + 36, R(20));
    gm_set_u32(R(29) + 4, R(20));
    gm_set_u32(R(29) + 8, R(30));
    gm_set_u32(R(29) + 12, R(31));
    gm_set_u32(R(29) + 16, R(12));
    gm_set_u32(R(19) + 56, R(20));
    gm_set_u32(R(11) + 4, R(20));
    gm_set_u32(R(11) + 8, R(10));
    gm_set_u32(R(11) + 12, R(9));
    gm_set_u32(R(11) + 16, R(0));
    gm_set_u32(R(19) + 76, R(20));
    gm_set_u32(R(8) + 4, R(20));
    gm_set_u32(R(8) + 8, R(15));
    gm_set_u32(R(8) + 12, R(16));
    gm_set_u32(R(8) + 16, R(18));
    BL(0x80162FD8u, __construct_array_802DC9A0);
    R(11) = R(1) + 80;
}

/* ================================================================== m_2d.cpp */

/* 0x80163180: calls nw4r::lyt::LytInit, EGG::ExpHeap::create, __nw__FUlPQ23EGG4Heapi,
 * mAllocator_c::__ct, mAllocator_c::setup, ClearLayoutDrawList__Fv; a 16-byte frame */
static void lib_63180(GM_CTX) {
    I2_FN(0x80163180u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x801631A0u, hle_LytInit__Q24nw4r3lytFv);
    R(3) = R(31);
    R(4) = R(30);
    R(5) = 4;
    BL(0x801631B0u, hle_create__Q23EGG7ExpHeapFUlPQ23EGG4HeapUs);
    R(4) = GM_HA(D_803294A0);
    NV_R(31, R(3));
    R(4) = D_803294A0;
    gm_set_u32(R(3) + 52, R(4));
    R(4) = R(31);
    R(3) = 28;
    R(5) = 4;
    BL(0x801631D0u, hle___nw__FUlPQ23EGG4Heapi);
    if (CMPS(R(3), 0) != 0) {
        BL(0x801631DCu, hle___ct__12mAllocator_cFv);
    }
    gm_set_u32(D_8042A3C0, R(3));
    R(4) = R(31);
    R(5) = 4;
    BL(0x801631ECu, hle_setup__12mAllocator_cFPvi);
    R(0) = gm_u32(D_8042A3C0);
    gm_set_u32(NW4R_LYT_LAYOUT_MSP_ALLOCATOR, R(0));
    BL(0x801631F8u, hle_ClearLayoutDrawList__Fv);
    R(3) = 1;
}

/* 0x80163420 DrawAllLayoutsAfterXandBeforeY__Fii: calls fn_80228FF0; virtual calls; a 32-byte frame
 * */
static void lib_DrawAllLayoutsAfterXandBeforeY__Fii(GM_CTX) {
    I2_FN(0x80163420u);
    NV_R(31, GM_HA(D_80377AB0));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(3) = D_80377AB0;
    BL(0x80163454u, hle_fn_80228FF0);
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            GM_LOOP();
            R(0) = gm_u8(R(30) + 12);
            if (CMPU(R(0), R(29)) > 0) {
                return;
            } else {
                if (CMPU(R(0), R(28)) >= 0) {
                    R(12) = gm_u32(R(30) + 8);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 12);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80163484u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
                R(4) = R(30);
                R(3) = R(31) + 31408;
                BL(0x80163490u, hle_fn_80228FF0);
                NV_R(30, R(3));
            }
        } else {
            return;
        }
    }
}

/* 0x801634D0: calls nw4r::lyt::Layout::CreateAnimTransform, nw4r::ut::detail::LinkListImpl::Erase;
 * a 16-byte frame */
static void lib_634d0(GM_CTX) {
    I2_FN(0x801634D0u);
    NV_R(30, R(3));
    BL(0x801634ECu, hle_CreateAnimTransform__Q34nw4r3lyt6LayoutFPCvPQ34nw4r3lyt16ResourceAccessor);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 4;
        R(4) = R(31) + 4;
        BL(0x80163504u, hle_Erase__Q44nw4r2ut6detail12LinkListImplFPQ34nw4r2ut12LinkListNode);
    }
    R(3) = R(31);
}

/* 0x80163520: calls nw4r::lyt::AnimResource::GetGroupNum,
 * nw4r::lyt::AnimResource::GetAnimationShareInfoNum, nw4r::lyt::AnimResource::GetGroupArray,
 * nw4r::lyt::GroupContainer::FindGroupByName, nw4r::lyt::AnimResource::IsDescendingBind,
 * nw4r::lyt::AnimResource::CalcAnimationNum, nw4r::lyt::Layout::CreateAnimTransform,
 * nw4r::lyt::BindAnimation; virtual calls; a 48-byte frame */
static void lib_63520(GM_CTX) {
    I2_FN(0x80163520u);
    NV_R(24, R(4));
    NV_R(23, R(3));
    NV_R(25, R(5));
    R(3) = R(24);
    BL(0x80163548u, hle_GetGroupNum__Q34nw4r3lyt12AnimResourceCFv);
    NV_R(30, R(3));
    R(3) = R(24);
    BL(0x80163554u, hle_GetAnimationShareInfoNum__Q34nw4r3lyt12AnimResourceCFv);
    R(0) = R(30) & 0xFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0xFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(23) + 16);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(24) + 4);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(24);
                    BL(0x801635B4u, hle_GetGroupArray__Q34nw4r3lyt12AnimResourceCFv);
                    NV_R(29, R(3));
                    NV_R(31, R(30) & 0xFFFFu);
                    NV_R(28, 0);
                    for (;;) {
                        if (CMPS(R(28), R(31)) < 0) {
                            GM_LOOP();
                            R(3) = gm_u32(R(23) + 20);
                            R(4) = R(29);
                            BL(0x801635D0u, hle_FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc);
                            NV_R(27, R(3));
                            R(3) = R(24);
                            BL(0x801635DCu, hle_IsDescendingBind__Q34nw4r3lyt12AnimResourceCFv);
                            R(5) = R(3);
                            R(3) = R(24);
                            R(4) = R(27);
                            BL(0x801635ECu, hle_CalcAnimationNum__Q34nw4r3lyt12AnimResourceCFPQ34nw4r3lyt5Groupb);
                            NV_R(30, R(3));
                            R(3) = R(23);
                            BL(0x801635F8u, hle_CreateAnimTransform__Q34nw4r3lyt6LayoutFv);
                            R(12) = gm_u32(R(3) + 0);
                            NV_R(26, R(3));
                            R(5) = R(25);
                            R(6) = R(30) & 0xFFFFu;
                            R(12) = gm_u32(R(12) + 16);
                            R(4) = gm_u32(R(24) + 4);
                            ctx->ctr = R(12);
                            ctx->lr = 0x80163618u; ppc_call_indirect(ctx, base, ctx->ctr);
                            R(3) = R(24);
                            BL(0x80163620u, hle_IsDescendingBind__Q34nw4r3lyt12AnimResourceCFv);
                            R(5) = R(3);
                            R(3) = R(27);
                            R(4) = R(26);
                            R(6) = 1;
                            BL(0x80163634u, hle_BindAnimation__Q24nw4r3lytFPQ34nw4r3lyt5GroupPQ34nw4r3lyt13AnimTransformbb);
                            NV_R(29, R(29) + 20);
                            NV_R(28, R(28) + 1);
                        } else {
                            break;
                        }
                    }
                    R(3) = 1;
                    R(11) = R(1) + 48;
                    return;
                } else {
                    R(3) = 0;
                    R(11) = R(1) + 48;
                    return;
                }
            } else {
                R(3) = 0;
                R(11) = R(1) + 48;
                return;
            }
        }
    }
    R(12) = gm_u32(R(23) + 0);
    R(3) = R(23);
    R(4) = R(24);
    R(5) = R(25);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x80163580u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(11) = R(1) + 48;
}

/* 0x801638E0: calls nw4r::lyt::Layout::__ct, nw4r::lyt::DrawInfo::__ct, SCGetAspectRatio; a 32-byte
 * frame */
static void lib_638e0(GM_CTX) {
    I2_FN(0x801638E0u);
    R(4) = GM_HA(VT_M2D_SIMPLE_C);
    R(0) = 128;
    R(4) = VT_M2D_SIMPLE_C;
    NV_R(31, R(3) + 16);
    NV_R(30, R(3));
    gm_set_u8(R(3) + 12, R(0));
    gm_set_u32(R(3) + 8, R(4));
    R(3) = R(31);
    BL(0x80163918u, hle___ct__Q34nw4r3lyt6LayoutFv);
    R(4) = GM_HA(VT_NW4R_LYT_LAYOUT);
    R(3) = R(30) + 48;
    R(4) = VT_NW4R_LYT_LAYOUT;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x8016392Cu, hle___ct__Q34nw4r3lyt8DrawInfoFv);
    LFS(0, F_0_DC30);
    R(0) = 0;
    gm_set_u32(R(30) + 132, R(0));
    STFS(R(30) + 136, 0);
    STFS(R(30) + 140, 0);
    STFS(R(30) + 144, 0);
    gm_set_u32(R(30) + 148, R(0));
    BL(0x8016394Cu, hle_SCGetAspectRatio);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = gm_u8(R(30) + 128);
        LFS(1, F_0_730769);
        LFS(0, F_1_DC34);
        R(0) = R(0) | 0x20u;
        STFS(R(1) + 8, 1);
        STFS(R(1) + 12, 0);
        STFS(R(30) + 116, 1);
        STFS(R(30) + 120, 0);
        gm_set_u8(R(30) + 128, R(0));
    }
    R(3) = R(30);
}

/* 0x801639A0: calls fn_80163A60, PSMTXIdentity, PSMTXTransApply, fn_80163A90; a 80-byte frame */
static void lib_639a0(GM_CTX) {
    I2_FN(0x801639A0u);
    NV_R(31, R(3));
    BL(0x801639B8u, hle_fn_80163A60);
    R(3) = R(1) + 24;
    BL(0x801639C0u, PSMTXIdentity_801C04D0);
    LFS(3, R(31) + 144);
    R(3) = R(1) + 24;
    LFS(2, R(31) + 140);
    R(4) = R(3);
    LFS(1, R(31) + 136);
    STFS(R(1) + 8, 1);
    STFS(R(1) + 12, 2);
    STFS(R(1) + 16, 3);
    BL(0x801639E4u, PSMTXTransApply_801C0C10);
    R(4) = gm_u32(R(1) + 24);
    R(3) = R(31);
    R(0) = gm_u32(R(1) + 28);
    gm_set_u32(R(31) + 56, R(0));
    gm_set_u32(R(31) + 52, R(4));
    R(4) = gm_u32(R(1) + 32);
    R(0) = gm_u32(R(1) + 36);
    gm_set_u32(R(31) + 64, R(0));
    gm_set_u32(R(31) + 60, R(4));
    R(4) = gm_u32(R(1) + 40);
    R(0) = gm_u32(R(1) + 44);
    gm_set_u32(R(31) + 72, R(0));
    gm_set_u32(R(31) + 68, R(4));
    R(4) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(R(31) + 80, R(0));
    gm_set_u32(R(31) + 76, R(4));
    R(4) = gm_u32(R(1) + 56);
    R(0) = gm_u32(R(1) + 60);
    gm_set_u32(R(31) + 88, R(0));
    gm_set_u32(R(31) + 84, R(4));
    R(4) = gm_u32(R(1) + 64);
    R(0) = gm_u32(R(1) + 68);
    gm_set_u32(R(31) + 96, R(0));
    gm_set_u32(R(31) + 92, R(4));
    BL(0x80163A4Cu, hle_fn_80163A90);
}

/* 0x80163A60: virtual calls */
static void lib_63a60(GM_CTX) {
    R(0) = gm_u32(R(3) + 148);
    R(4) = 0;
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 1;
    }
    { uint32_t ea_ = R(3) + 16; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80163A90: calls nw4r::lyt::Layout::GetLayoutRect; virtual calls; a 32-byte frame */
static void lib_63a90(GM_CTX) {
    I2_FN(0x80163A90u);
    NV_R(31, R(3));
    R(3) = R(1) + 8;
    R(4) = R(31) + 16;
    BL(0x80163AB0u, hle_GetLayoutRect__Q34nw4r3lyt6LayoutCFv);
    LFS(0, R(1) + 8);
    R(3) = R(31) + 16;
    STFS(R(31) + 100, 0);
    R(4) = R(31) + 48;
    LFS(0, R(1) + 12);
    STFS(R(31) + 104, 0);
    LFS(0, R(1) + 16);
    STFS(R(31) + 108, 0);
    LFS(0, R(1) + 20);
    STFS(R(31) + 112, 0);
    R(12) = gm_u32(R(31) + 16);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ctx->lr = 0x80163AE8u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80163B00: calls nw4r::lyt::Layout::GetLayoutRect, EGG::Screen::__ct,
 * EGG::Frustum::ResetOrthographic, EGG::Screen::SetProjectionGX; virtual calls; a 272-byte frame */
static void lib_63b00(GM_CTX) {
    I2_FN(0x80163B00u);
    NV_R(30, R(3));
    R(3) = R(1) + 24;
    R(4) = R(30) + 16;
    BL(0x80163B44u, hle_GetLayoutRect__Q34nw4r3lyt6LayoutCFv);
    LFS(31, F_0_DC30);
    R(3) = R(1) + 40;
    LFS(30, F_500);
    BL(0x80163B54u, hle___ct__Q23EGG6ScreenFv);
    R(5) = GM_HA(EGG_SCREEN_S_TVMODE_INFO);
    R(3) = 0x43300000u;
    R(4) = EGG_SCREEN_S_TVMODE_INFO;
    R(0) = gm_u16(EGG_SCREEN_S_TVMODE_INFO);
    R(4) = gm_u16(R(4) + 12);
    gm_set_u32(R(1) + 180, R(4));
    R(6) = gm_u32(EGG_SCREEN_S_TVMODE);
    gm_set_u32(R(1) + 176, R(3));
    { uint32_t ea_ = STR_8042DC40; ctx->f[1].u = ld64(base, ea_); }
    R(5) = R(6) - 1;
    { uint32_t ea_ = (R(1) + 176); ctx->f[0].u = ld64(base, ea_); }
    R(4) = cntlzw(R(5));
    gm_set_u32(R(1) + 188, R(0));
    NV_R(31, rotl32(R(4), 27) & 0x7FFFFFFu);
    CR0(ctx, R(31));
    FS(29, F(0) - F(1));
    gm_set_u32(R(1) + 184, R(3));
    { uint32_t ea_ = (R(1) + 184); ctx->f[0].u = ld64(base, ea_); }
    FS(28, F(0) - F(1));
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(1) + 24);
    } else {
        LFS(0, R(1) + 24);
        FS(0, F(29) * F(0));
        FS(3, F(0) / F(28));
    }
    if (CMPS(R(31), 0) == 0) {
        LFS(4, R(1) + 32);
    } else {
        LFS(0, R(1) + 32);
        FS(0, F(29) * F(0));
        FS(4, F(0) / F(28));
    }
    ctx->f[5].u = ctx->f[31].u;
    R(0) = 0;
    ctx->f[6].u = ctx->f[30].u;
    gm_set_u32(R(1) + 40, R(0));
    LFS(1, R(1) + 28);
    R(3) = R(1) + 40;
    LFS(2, R(1) + 36);
    BL(0x80163BF0u, hle_ResetOrthographic__Q23EGG7FrustumFffffff);
    if (CMPS(R(31), 0) != 0) {
        FS(1, F(28) / F(29));
        LFS(0, F_1_DC34);
        STFS(R(1) + 12, 0);
        STFS(R(1) + 16, 0);
        STFS(R(1) + 84, 0);
        STFS(R(1) + 88, 0);
        STFS(R(1) + 8, 1);
        STFS(R(1) + 80, 1);
    }
    R(3) = R(1) + 40;
    BL(0x80163C20u, hle_SetProjectionGX__Q23EGG6ScreenCFv);
    R(12) = gm_u32(R(30) + 16);
    R(3) = R(30) + 16;
    R(4) = R(30) + 48;
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80163C38u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80163C70: calls fn_801636A0; virtual calls; a 16-byte frame */
static void lib_63c70(GM_CTX) {
    I2_FN(0x80163C70u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 32);
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(5), 0) == 0) {
            NV_R(31, gm_u32(R(3) + 132));
            if (CMPS(R(31), 0) == 0) {
                R(3) = 0;
                return;
            }
        }
        R(5) = R(4);
        R(3) = R(31);
        R(4) = 0;
        BL(0x80163CCCu, hle_fn_801636A0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 16);
            R(3) = R(30) + 16;
            R(5) = gm_u32(R(31) + 4);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x80163CF8u; ppc_call_indirect(ctx, base, ctx->ctr);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 8);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                ctx->lr = 0x80163D18u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80163D40: calls fn_80163D40; virtual calls; a 48-byte frame */
static void lib_63d40(GM_CTX) {
    I2_FN(0x80163D40u);
    do {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        NV_R(25, R(3));
        NV_R(26, R(4));
        NV_R(27, R(5));
        NV_R(28, R(6));
        NV_R(29, R(7));
        NV_R(30, 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = R(28);
            R(3) = R(26);
            ctx->ctr = R(12);
            ctx->lr = 0x80163D84u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPU(R(3), 0x1u) != 0) {
                break;
            }
        }
        R(12) = R(27);
        R(3) = R(26);
        R(4) = R(29);
        ctx->ctr = R(12);
        ctx->lr = 0x80163DA0u; ppc_call_indirect(ctx, base, ctx->ctr);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(11) = R(1) + 48;
            return;
        }
    } while (0);
    NV_R(31, R(26) + 20);
    for (;;) {
        R(0) = gm_u32(R(26) + 20);
        if (CMPU(R(31), R(0)) != 0) {
            GM_LOOP();
            R(4) = gm_u32(R(31) + 4);
            R(3) = R(25);
            R(5) = R(27);
            R(6) = R(28);
            R(7) = R(29);
            R(4) = R(4) - 4;
            BL(0x80163DD4u, hle_fn_80163D40);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (CR_BIT(ctx, 2)) {
                NV_R(31, gm_u32(R(31) + 4));
            } else {
                R(11) = R(1) + 48;
                return;
            }
        } else {
            R(3) = R(30);
            R(11) = R(1) + 48;
            return;
        }
    }
}

/* 0x80163E10: calls fn_80163D40; a 16-byte frame */
static void lib_63e10(GM_CTX) {
    I2_FN(0x80163E10u);
    R(8) = R(4);
    R(7) = R(6);
    R(0) = R(5);
    R(5) = R(8);
    R(4) = gm_u32(R(3) + 32);
    R(6) = R(0);
    BL(0x80163E38u, hle_fn_80163D40);
    { uint32_t a_ = R(3); R(4) = 0x2u - a_; ctx->xer_ca = 0x2u >= a_; }
    R(0) = R(3) - 2;
    R(0) = R(4) |R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80163E60 m2d__AnmResHandler_c__Load: calls fn_801636A0, nw4r::lyt::AnimResource::Set,
 * fn_80163520, nw4r::lyt::AnimResource::GetGroupNum, fn_801634C0, __nwa__FUlPQ23EGG4Heapi,
 * nw4r::lyt::AnimResource::GetGroupArray, nw4r::lyt::GroupContainer::FindGroupByName, fn_801641B0;
 * virtual calls; a 48-byte frame */
static void lib_m2d__AnmResHandler_c__Load(GM_CTX) {
    I2_FN(0x80163E60u);
    NV_R(27, R(5));
    NV_R(24, R(3));
    R(5) = R(4);
    NV_R(25, R(6));
    NV_R(26, R(7));
    R(3) = R(27);
    R(4) = 0;
    BL(0x80163E94u, hle_fn_801636A0);
    R(4) = R(3);
    R(3) = R(24) + 4;
    BL(0x80163EA0u, hle_Set__Q34nw4r3lyt12AnimResourceFPCv);
    if (CMPS(R(26), 0) == 0) {
        R(12) = gm_u32(R(25) + 0);
        R(3) = R(25);
        R(4) = R(24) + 4;
        R(5) = gm_u32(R(27) + 4);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x80163ED8u; ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        R(5) = gm_u32(R(27) + 4);
        R(3) = R(25);
        R(4) = R(24) + 4;
        BL(0x80163EB8u, hle_fn_80163520);
    }
    R(3) = R(24) + 4;
    BL(0x80163EE0u, hle_GetGroupNum__Q34nw4r3lyt12AnimResourceCFv);
    R(0) = R(3) & 0xFFFFu;
    gm_set_u32(R(24) + 24, R(0));
    BL(0x80163EECu, hle_fn_801634C0);
    R(0) = gm_u32(R(24) + 24);
    R(5) = 4;
    R(4) = gm_u32(R(3) + 20);
    R(3) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    BL(0x80163F00u, hle___nwa__FUlPQ23EGG4Heapi);
    gm_set_u32(R(24) + 20, R(3));
    R(3) = R(24) + 4;
    BL(0x80163F0Cu, hle_GetGroupArray__Q34nw4r3lyt12AnimResourceCFv);
    NV_R(28, R(3));
    NV_R(27, 0);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(24) + 24);
        if (CMPS(R(27), R(0)) < 0) {
            GM_LOOP();
            R(3) = gm_u32(R(25) + 20);
            R(4) = R(28);
            NV_R(26, 0);
            BL(0x80163F2Cu, hle_FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc);
            R(4) = gm_u32(R(24) + 20);
            NV_R(30, R(3) + 16);
            gm_set_u32(R(4) + R(29), R(3));
            NV_R(31, gm_u32(R(3) + 16));
            for (;;) {
                if (CMPU(R(31), R(30)) != 0) {
                    GM_LOOP();
                    R(4) = gm_u32(R(31) + 8);
                    R(3) = R(24);
                    R(5) = 0;
                    BL(0x80163F50u, hle_fn_801641B0);
                    if (CMPS(R(3), 0) == 0) {
                        NV_R(31, gm_u32(R(31) + 0));
                    } else {
                        NV_R(26, gm_u32(R(3) + 8));
                        break;
                    }
                } else {
                    break;
                }
            }
            R(0) = gm_u32(R(24) + 20);
            NV_R(28, R(28) + 20);
            NV_R(27, R(27) + 1);
            R(3) = R(0) + R(29);
            NV_R(29, R(29) + 8);
            gm_set_u32(R(3) + 4, R(26));
        } else {
            break;
        }
    }
    R(11) = R(1) + 48;
    R(3) = 1;
    BL(0x80163F9Cu, __restore_gpr_entry_802DCDB4);
}

/* ================================================================== m_3d.cpp */

/* 0x80164990: calls __nw__FUlPQ23EGG4Heapi, EGG::FogManager::__ct; a 16-byte frame */
static void lib_64990(GM_CTX) {
    I2_FN(0x80164990u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(30, R(4));
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u32(D_8042A3D8);
        if (CMPU(R(5), R(0)) < 0) {
            R(4) = gm_u32(D_8042A3DC);
            NV_R(31, rotl32(R(5), 2) & 0xFFFFFFFCu);
            R(0) = gm_u32(R(4) + R(31));
            if (CMPS(R(0), 0) == 0) {
                R(4) = R(3);
                R(3) = 16;
                R(5) = 4;
                BL(0x801649E8u, hle___nw__FUlPQ23EGG4Heapi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(0) = R(3);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = R(30) & 0xFFFFu;
                    BL(0x801649FCu, hle___ct__Q23EGG10FogManagerFUs);
                    R(0) = R(3);
                }
                if (CMPS(R(0), 0) != 0) {
                    R(4) = gm_u32(D_8042A3DC);
                    R(3) = 1;
                    gm_set_u32(R(4) + R(31), R(0));
                    return;
                } else {
                    R(3) = 0;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* ================================================================== anm_mat_clr.cpp */

/* 0x80166360 m3d::anmClrFv::getEntryField28: a leaf */
static void lib_m3d_anmClrFv_getEntryField28(GM_CTX) {
    R(0) = (int32_t)R(4) * 56;
    R(3) = gm_u32(R(3) + 40);
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 40);
}

/* 0x80166380: a leaf */
static void lib_66380(GM_CTX) {
    R(0) = (int32_t)R(4) * 56;
    R(3) = gm_u32(R(3) + 40);
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 44);
}

/* ================================================================== anm_tex_pat.cpp */

/* 0x80166F60 m3d::anmTexPat_c::getEntryField28: a leaf */
static void lib_m3d_anmTexPat_c_getEntryField28(GM_CTX) {
    R(0) = (int32_t)R(4) * 56;
    R(3) = gm_u32(R(3) + 40);
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 40);
}

/* ================================================================== anm_tex_srt.cpp */

/* 0x80167B80 m3d::anmTexSrt_c::getEntryField28: a leaf */
static void lib_m3d_anmTexSrt_c_getEntryField28(GM_CTX) {
    R(0) = (int32_t)R(4) * 56;
    R(3) = gm_u32(R(3) + 40);
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 40);
}

/* 0x80167BA0 m3d::anmTexSrt_c::getEntryField2C: a leaf */
static void lib_m3d_anmTexSrt_c_getEntryField2C(GM_CTX) {
    R(0) = (int32_t)R(4) * 56;
    R(3) = gm_u32(R(3) + 40);
    R(3) = R(3) + R(0);
    STFS(R(3) + 44, 1);
}

/* ================================================================== anm_vis.cpp */

/* 0x80167C40 m3d::anmVis_c::setup: calls nw4r::g3d::AnmObjVisRes::Construct,
 * m3d::banm_c::setupHeap, m3d::anmVis_c::internalBind; virtual calls; a 64-byte frame */
static void lib_m3d_anmVis_c_setup(GM_CTX) {
    I2_FN(0x80167C40u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, gm_u32(NW4R_G3D_G3D_MEM_ALLOCATOR));
    }
    if (CMPS(R(7), 0) == 0) {
        NV_R(31, R(1) + 28);
    }
    R(0) = gm_u32(R(4) + 0);
    R(4) = R(31);
    gm_set_u32(R(1) + 20, R(0));
    R(6) = R(1) + 20;
    R(3) = 0;
    R(0) = gm_u32(R(5) + 0);
    R(5) = R(1) + 24;
    gm_set_u32(R(1) + 24, R(0));
    BL(0x80167CA4u, hle_Construct__Q34nw4r3g3d12AnmObjVisResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmVisQ34nw4r3g3d6ResMdl);
    R(3) = R(27);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80167CB4u, hle_setupHeap__Q23m3d6banm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(28) + 0);
        R(3) = R(27) + 12;
        gm_set_u32(R(1) + 12, R(0));
        R(4) = R(1) + 28;
        R(5) = R(1) + 16;
        R(6) = R(1) + 12;
        R(0) = gm_u32(R(29) + 0);
        gm_set_u32(R(1) + 16, R(0));
        BL(0x80167CE8u, hle_Construct__Q34nw4r3g3d12AnmObjVisResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmVisQ34nw4r3g3d6ResMdl);
        gm_set_u32(R(27) + 4, R(3));
        R(4) = R(1) + 8;
        R(0) = gm_u32(R(28) + 0);
        gm_set_u32(R(1) + 8, R(0));
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 48);
        ctx->ctr = R(12);
        ctx->lr = 0x80167D08u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(27);
            R(4) = R(29);
            R(5) = 4;
            BL(0x80167D3Cu, hle_internalBind__Q23m3d8anmVis_cFv);
            R(3) = 1;
        } else {
            R(12) = gm_u32(R(27) + 0);
            R(3) = R(27);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x80167D24u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 64;
}

/* 0x80167D60 m3d::anmVis_c::bind: calls fn_80168520, EGG::FrmHeap::free, fn_80168400,
 * nw4r::g3d::AnmObjVisRes::Construct, m3d::anmVis_c::internalBind; virtual calls; a 48-byte frame
 * */
static void lib_m3d_anmVis_c_bind(GM_CTX) {
    I2_FN(0x80167D60u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ctx->lr = 0x80167D9Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x80167DA8u, hle_fn_80168520);
    R(3) = gm_u32(R(28) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80167DBCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(R(28) + 8);
    R(4) = 3;
    BL(0x80167DC8u, hle_free__Q23EGG7FrmHeapFl);
    R(3) = R(29);
    BL(0x80167DD0u, hle_fn_80168400);
    gm_set_u32(R(1) + 12, R(3));
    R(3) = R(28) + 12;
    R(4) = R(1) + 20;
    R(5) = R(1) + 16;
    R(0) = gm_u32(R(30) + 0);
    R(6) = R(1) + 12;
    gm_set_u32(R(1) + 16, R(0));
    BL(0x80167DF0u, hle_Construct__Q34nw4r3g3d12AnmObjVisResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmVisQ34nw4r3g3d6ResMdl);
    gm_set_u32(R(28) + 4, R(3));
    R(3) = R(29);
    BL(0x80167DFCu, hle_fn_80168400);
    gm_set_u32(R(1) + 8, R(3));
    R(4) = R(1) + 8;
    R(3) = gm_u32(R(28) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ctx->lr = 0x80167E18u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(28);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80167E28u, hle_internalBind__Q23m3d8anmVis_cFv);
}

/* 0x80167E50 m3d::anmVis_c::internalBind: calls fn_80168F10; a 16-byte frame */
static void lib_m3d_anmVis_c_internalBind(GM_CTX) {
    I2_FN(0x80167E50u);
    if (CMPS(R(5), 4) == 0) {
        R(5) = gm_u32(R(4) + 0);
        R(0) = gm_u32(R(5) + 36);
        R(0) = cntlzw(R(0));
        R(5) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
    R(4) = gm_u32(R(4) + 0);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 8, R(0));
    R(0) = gm_u16(R(4) + 32);
    R(4) = R(5);
    { uint32_t ea_ = STR_8042DCA0; ctx->f[1].u = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 12, R(0));
    LFS(2, F_1_DC98);
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    LFS(3, F_M1);
    FS(1, F(0) - F(1));
    BL(0x80167EA8u, hle_fn_80168F10);
}

/* ================================================================== m_3d_capture.cpp */

/* 0x80169220 DoSomethingCameraRelatedWithEGGScreen__FiPQ23EGG6Screen: calls GetCameraByID__Fi,
 * nw4r::g3d::Camera::GetCameraMtx, EGG::GlobalDrawState::beginDrawView,
 * EGG::Screen::CopyFromAnother; a 80-byte frame */
static void lib_DoSomethingCameraRelatedWithEGGScreen__FiPQ23EGG6Screen(GM_CTX) {
    I2_FN(0x80169220u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80169240u, hle_GetCameraByID__Fi);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(1) + 8;
    R(4) = R(1) + 16;
    BL(0x80169250u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(0) = 5;
    gm_set_u32(EGG_GLOBAL_DRAW_STATE_S_DRAW_FLAG, R(0));
    R(5) = R(31);
    R(3) = R(30) & 0xFFFFu;
    R(4) = R(1) + 16;
    BL(0x80169268u, hle_beginDrawView__Q23EGG15GlobalDrawStateFUsRCQ34nw4r4math5MTX34RCQ23EGG6Screen);
    R(3) = GM_HA(EGG_SCREEN_EFFECT_BASE_S_SCREEN);
    R(4) = R(31);
    R(3) = EGG_SCREEN_EFFECT_BASE_S_SCREEN;
    BL(0x80169278u, hle_CopyFromAnother__Q23EGG6ScreenFRCQ23EGG6Screen);
}

/* 0x80169290: calls GXGetTexBufferSize, GXInitTexObj, GXInitTexObjLOD; virtual calls; a 48-byte
 * frame */
static void lib_69290(GM_CTX) {
    I2_FN(0x80169290u);
    cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
    gm_set_u16(R(3) + 44, R(5));
    NV_R(24, R(3));
    NV_R(25, R(4));
    gm_set_u16(R(3) + 46, R(6));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(29, R(8));
    NV_R(30, R(9));
    if (!CR_BIT(ctx, 2)) {
        NV_R(26, rotl32(R(5), 31) & 0x7FFFu);
        NV_R(27, rotl32(R(6), 31) & 0x7FFFu);
    }
    R(5) = R(28);
    R(3) = R(26) & 0xFFFFu;
    R(4) = R(27) & 0xFFFFu;
    R(6) = 0;
    R(7) = 0;
    BL(0x801692F0u, GXGetTexBufferSize_801C6BA0);
    R(12) = gm_u32(R(25) + 0);
    NV_R(31, R(3));
    R(3) = R(25);
    R(5) = 32;
    R(12) = gm_u32(R(12) + 20);
    R(4) = R(31);
    ctx->ctr = R(12);
    ctx->lr = 0x80169310u; ppc_call_indirect(ctx, base, ctx->ctr);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(24) + 36, R(3));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(24) + 40, R(31));
        R(4) = R(3);
        R(7) = R(28);
        R(3) = R(24) + 4;
        gm_set_u8(R(24) + 56, R(30));
        R(5) = R(26) & 0xFFFFu;
        R(6) = R(27) & 0xFFFFu;
        R(8) = 0;
        gm_set_u32(R(24) + 48, R(28));
        R(9) = 0;
        R(10) = 0;
        gm_set_u32(R(24) + 52, R(29));
        BL(0x80169358u, GXInitTexObj_801C6D90);
        LFS(1, F_0_DCC0);
        R(3) = R(24) + 4;
        R(4) = gm_u32(R(24) + 52);
        R(6) = 0;
        ctx->f[2].u = ctx->f[1].u;
        R(7) = 0;
        ctx->f[3].u = ctx->f[1].u;
        R(5) = R(4);
        R(8) = 0;
        BL(0x80169380u, GXInitTexObjLOD_801C6FF0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 48;
}

/* 0x801693A0: calls EGG::Heap::free; a 16-byte frame */
static void lib_693a0(GM_CTX) {
    I2_FN(0x801693A0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 36);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x801693CCu, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
        R(0) = 0;
        gm_set_u32(R(31) + 36, R(0));
        gm_set_u32(R(31) + 40, R(0));
    }
}

/* 0x801693F0: calls fn_80169440; a 16-byte frame */
static void lib_693f0(GM_CTX) {
    I2_FN(0x801693F0u);
    R(10) = R(4);
    R(7) = gm_u32(R(3) + 48);
    gm_set_u32(R(1) + 8, R(5));
    gm_set_u32(R(1) + 12, R(6));
    R(6) = R(7);
    R(4) = gm_u16(R(3) + 44);
    R(5) = gm_u16(R(3) + 46);
    R(8) = gm_u32(R(3) + 52);
    R(9) = gm_u8(R(3) + 56);
    BL(0x80169424u, hle_fn_80169440);
}

/* 0x80169440: calls GXInitTexObj, GXInitTexObjLOD, GXSetCopyFilter, GXSetTexCopySrc,
 * GXSetTexCopyDst, GXCopyTex; a 64-byte frame */
static void lib_69440(GM_CTX) {
    I2_FN(0x80169440u);
    cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
    NV_R(22, R(4));
    NV_R(23, R(5));
    NV_R(28, gm_u16(R(1) + 74));
    NV_R(29, gm_u8(R(1) + 79));
    NV_R(21, R(3));
    NV_R(24, R(6));
    NV_R(25, R(8));
    NV_R(26, R(9));
    NV_R(27, R(10));
    NV_R(31, R(22));
    NV_R(30, R(23));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, rotl32(R(4), 31) & 0x7FFFu);
        NV_R(30, rotl32(R(5), 31) & 0x7FFFu);
    }
    R(4) = gm_u32(R(3) + 36);
    R(5) = R(31) & 0xFFFFu;
    R(6) = R(30) & 0xFFFFu;
    R(8) = 0;
    R(9) = 0;
    R(10) = 0;
    R(3) = R(3) + 4;
    BL(0x801694B0u, GXInitTexObj_801C6D90);
    LFS(1, F_0_DCC0);
    R(4) = R(25);
    R(5) = R(25);
    R(3) = R(21) + 4;
    ctx->f[2].u = ctx->f[1].u;
    R(6) = 0;
    ctx->f[3].u = ctx->f[1].u;
    R(7) = 0;
    R(8) = 0;
    BL(0x801694D8u, GXInitTexObjLOD_801C6FF0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    BL(0x801694ECu, GXSetCopyFilter_801C5F40);
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(22);
    R(6) = R(23);
    BL(0x80169500u, hle_GXSetTexCopySrc);
    R(5) = R(24);
    R(3) = R(31) & 0xFFFFu;
    R(4) = R(30) & 0xFFFFu;
    R(6) = R(26) & 0xFFu;
    BL(0x80169514u, GXSetTexCopyDst_801C59D0);
    R(3) = gm_u32(R(21) + 36);
    R(4) = R(29);
    BL(0x80169520u, GXCopyTex_801C6290);
    R(3) = gm_u32(M_VIDEO_M_VIDEO);
    R(5) = 1;
    R(6) = gm_u32(R(3) + 0);
    R(3) = gm_u8(R(6) + 25);
    R(4) = R(6) + 26;
    R(6) = R(6) + 50;
    BL(0x8016953Cu, GXSetCopyFilter_801C5F40);
    R(11) = R(1) + 64;
}

/* ================================================================== m_allocator.cpp */

/* 0x8016A4D0: calls EGG::Heap::__dt, __dl__FPv; a 16-byte frame */
static void lib_6a4d0(GM_CTX) {
    I2_FN(0x8016A4D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8016A4FCu, hle___dt__Q23EGG4HeapFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8016A50Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8016A6E0: calls EGG::Allocator::alloc */
static void lib_6a6e0(GM_CTX) {
    hle_alloc__Q23EGG9AllocatorFUl(ctx, base);
}

/* ================================================================== m_color.cpp */

/* 0x8016AA70: a leaf; a 64-byte frame */
static void lib_6aa70(GM_CTX) {
    GM_FN(0x8016AA70u); GM_NV_KEEP;
    R(7) = 0x43300000u;
    R(0) = gm_u8(R(4) + 0);
    gm_set_u32(R(1) + 12, R(0));
    R(6) = gm_u8(R(5) + 0);
    gm_set_u32(R(1) + 8, R(7));
    R(0) = gm_u8(R(4) + 1);
    { uint32_t ea_ = (R(1) + 8); ctx->f[4].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 16, R(7));
    LFS(0, F_1_DCE0);
    gm_set_u32(R(1) + 20, R(6));
    R(6) = gm_u8(R(4) + 2);
    FS(9, F(0) - F(1));
    gm_set_u32(R(1) + 12, R(0));
    { uint32_t ea_ = STR_8042DCE8; ctx->f[8].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(1) + 16); ctx->f[3].u = ld64(base, ea_); }
    FS(7, F(4) - F(8));
    R(7) = gm_u8(R(5) + 1);
    FS(6, F(0) - F(8));
    gm_set_u32(R(1) + 20, R(7));
    FS(3, F(3) - F(8));
    R(0) = gm_u8(R(5) + 2);
    { uint32_t ea_ = (R(1) + 16); ctx->f[2].u = ld64(base, ea_); }
    FS(7, F(7) * F(9));
    gm_set_u32(R(1) + 12, R(6));
    FS(6, F(6) * F(9));
    FS(5, F(2) - F(8));
    R(4) = gm_u8(R(4) + 3);
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 20, R(0));
    FS(2, F(3) * F(1));
    FS(4, F(0) - F(8));
    { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    FS(5, F(5) * F(1));
    R(0) = gm_u8(R(5) + 3);
    FS(7, F(7) + F(2));
    gm_set_u32(R(1) + 12, R(4));
    FS(3, F(0) - F(8));
    gm_set_u32(R(1) + 20, R(0));
    ctx->f[7].u = fctiw_bits(F(7), 1);
    { uint32_t ea_ = (R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
    FS(4, F(4) * F(9));
    { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(2) - F(8));
    { uint32_t ea_ = (R(1) + 24); st64(base, ea_, ctx->f[7].u); }
    FS(0, F(0) - F(8));
    R(0) = gm_u32(R(1) + 28);
    FS(3, F(3) * F(1));
    FS(2, F(2) * F(9));
    FS(0, F(0) * F(1));
    gm_set_u8(R(3) + 0, R(0));
    FS(1, F(4) + F(3));
    FS(5, F(6) + F(5));
    FS(0, F(2) + F(0));
    ctx->f[1].u = fctiw_bits(F(1), 1);
    ctx->f[3].u = fctiw_bits(F(5), 1);
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 40); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (R(1) + 32); st64(base, ea_, ctx->f[3].u); }
    R(4) = gm_u32(R(1) + 44);
    { uint32_t ea_ = (R(1) + 48); st64(base, ea_, ctx->f[0].u); }
    R(5) = gm_u32(R(1) + 36);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u8(R(3) + 1, R(5));
    gm_set_u8(R(3) + 2, R(4));
    gm_set_u8(R(3) + 3, R(0));
}

/* ================================================================== m_color_fader.cpp */

/* 0x8016ABE0: calls fn_8016DCA0, __dl__FPv; a 16-byte frame */
static void lib_6abe0(GM_CTX) {
    I2_FN(0x8016ABE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8016AC0Cu, hle_fn_8016DCA0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8016AC1Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8016AD30: calls C_MTXOrtho, GXSetProjection, PSMTXIdentity, GXLoadPosMtxImm, GXSetCurrentMtx,
 * GXClearVtxDesc, GXInvalidateVtxCache, GXSetVtxDesc, GXSetVtxAttrFmt, GXSetNumChans,
 * GXSetChanMatColor, GXSetChanCtrl, GXSetNumTexGens, GXSetNumIndStages, __GXSetIndirectMask,
 * GXSetNumTevStages, GXSetTevOp, GXSetTevOrder, GXSetBlendMode, GXSetColorUpdate, GXSetAlphaUpdate,
 * GXSetZMode, GXSetCullMode, GXBegin; a 160-byte frame */
static void lib_6ad30(GM_CTX) {
    I2_FN(0x8016AD30u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 20);
    if (CMPU(R(0), 0x1u) != 0) {
        LFS(31, F_304_DCF4);
    } else {
        LFS(31, F_416);
    }
    R(0) = gm_u8(R(3) + 19);
    if (CMPS(R(0), 0) != 0) {
        ctx->f[4].u = ctx->f[31].u;
        LFS(1, F_M228_DCF8);
        ctx->f[3].u = ctx->f[31].u ^ 0x8000000000000000ull;
        LFS(2, F_228_DCFC);
        LFS(5, F_0_DD00);
        R(3) = R(1) + 64;
        LFS(6, F_1_DD04);
        BL(0x8016AD90u, C_MTXOrtho_801C1350);
        R(3) = R(1) + 64;
        R(4) = 1;
        BL(0x8016AD9Cu, hle_GXSetProjection);
        R(3) = R(1) + 16;
        BL(0x8016ADA4u, PSMTXIdentity_801C04D0);
        R(3) = R(1) + 16;
        R(4) = 0;
        BL(0x8016ADB0u, GXLoadPosMtxImm_801C9940);
        R(3) = 0;
        BL(0x8016ADB8u, GXSetCurrentMtx_801C9A60);
        BL(0x8016ADBCu, GXClearVtxDesc_801C4070);
        BL(0x8016ADC0u, GXInvalidateVtxCache_801C47C0);
        R(3) = 9;
        R(4) = 1;
        BL(0x8016ADCCu, GXSetVtxDesc_801C37C0);
        R(3) = 0;
        R(4) = 9;
        R(5) = 1;
        R(6) = 4;
        R(7) = 0;
        BL(0x8016ADE4u, GXSetVtxAttrFmt_801C40B0);
        R(3) = 1;
        BL(0x8016ADECu, GXSetNumChans_801C6AC0);
        R(0) = gm_u32(R(31) + 16);
        R(4) = R(1) + 8;
        gm_set_u32(R(1) + 8, R(0));
        R(3) = 4;
        BL(0x8016AE00u, GXSetChanMatColor_801C69E0);
        R(3) = 4;
        R(4) = 0;
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        R(8) = 0;
        R(9) = 2;
        BL(0x8016AE20u, GXSetChanCtrl_801C6AF0);
        R(3) = 0;
        BL(0x8016AE28u, GXSetNumTexGens_801C4A20);
        R(3) = 0;
        BL(0x8016AE30u, GXSetNumIndStages_801C8110);
        R(3) = 0;
        BL(0x8016AE38u, __GXSetIndirectMask_801C81F0);
        R(3) = 1;
        BL(0x8016AE40u, GXSetNumTevStages_801C88F0);
        R(3) = 0;
        R(4) = 4;
        BL(0x8016AE4Cu, GXSetTevOp_801C8250);
        R(3) = 0;
        R(4) = 255;
        R(5) = 255;
        R(6) = 4;
        BL(0x8016AE60u, GXSetTevOrder_801C8790);
        R(0) = gm_u8(R(31) + 19);
        if (CMPU(R(0), 0xFFu) != 0) {
            R(3) = 1;
            R(4) = 4;
            R(5) = 5;
            R(6) = 15;
            BL(0x8016AE98u, GXSetBlendMode_801C8DC0);
        } else {
            R(3) = 0;
            R(4) = 1;
            R(5) = 0;
            R(6) = 15;
            BL(0x8016AE80u, GXSetBlendMode_801C8DC0);
        }
        R(3) = 1;
        BL(0x8016AEA0u, GXSetColorUpdate_801C8E10);
        R(3) = 1;
        BL(0x8016AEA8u, GXSetAlphaUpdate_801C8E40);
        R(3) = 0;
        R(4) = 0;
        R(5) = 0;
        BL(0x8016AEB8u, GXSetZMode_801C8E70);
        R(3) = 2;
        BL(0x8016AEC0u, GXSetCullMode_801C5860);
        R(3) = 128;
        R(4) = 0;
        R(5) = 4;
        BL(0x8016AED0u, GXBegin_801C5570);
        ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
        R(3) = GM_HA(D_CC008000);
        STFS(D_CC008000, 1);
        LFS(0, F_M228_DCF8);
        STFS(D_CC008000, 0);
        LFS(0, F_0_DD00);
        STFS(D_CC008000, 0);
        STFS(D_CC008000, 31);
        LFS(0, F_M228_DCF8);
        STFS(D_CC008000, 0);
        LFS(0, F_0_DD00);
        STFS(D_CC008000, 0);
        STFS(D_CC008000, 31);
        LFS(0, F_228_DCFC);
        STFS(D_CC008000, 0);
        LFS(0, F_0_DD00);
        STFS(D_CC008000, 0);
        STFS(D_CC008000, 1);
        LFS(0, F_228_DCFC);
        STFS(D_CC008000, 0);
        LFS(0, F_0_DD00);
        STFS(D_CC008000, 0);
    }
}

/* ================================================================== (no unit name: by address) */

/* 0x8016AF50: calls __dl__FPv; a 16-byte frame */
static void lib_6af50(GM_CTX) {
    I2_FN(0x8016AF50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016AF78u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8016AF90: calls __dl__FPv; a 16-byte frame */
static void lib_6af90(GM_CTX) {
    I2_FN(0x8016AF90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016AFB8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8016AFD0: calls __dl__FPv; a 16-byte frame */
static void lib_6afd0(GM_CTX) {
    I2_FN(0x8016AFD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016AFF8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8016B010: calls __dl__FPv; a 16-byte frame */
static void lib_6b010(GM_CTX) {
    I2_FN(0x8016B010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016B038u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8016B050: calls __dl__FPv; a 16-byte frame */
static void lib_6b050(GM_CTX) {
    I2_FN(0x8016B050u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016B078u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8016B090 StoreCompressionClassList: a leaf */
static void lib_StoreCompressionClassList(GM_CTX) {
    gm_set_u32(D_8042A410, R(3));
    gm_set_u32(D_8042A414, R(4));
}

/* 0x8016B0A0: calls StoreCompressionClassList */
static void lib_6b0a0(GM_CTX) {
    R(4) = D_80429464;
    R(3) = D_80429464;
    R(4) = R(4) + 4;
    hle_StoreCompressionClassList(ctx, base);
}

/* 0x8016B0B0: a leaf */
static void lib_6b0b0(GM_CTX) {
    R(6) = gm_u32(D_8042A410);
    R(4) = gm_u32(D_8042A414);
    for (;;) {
        if (CMPU(R(6), R(4)) != 0) {
            GM_LOOP();
            R(5) = gm_u32(R(6) + 0);
            R(0) = gm_u8(R(5) + 4);
            if (CMPU(R(0), R(3)) != 0) {
                R(6) = R(6) + 4;
            } else {
                R(3) = R(5);
                return;
            }
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x8016B0F0: calls fn_8016B0B0; virtual calls; a 16-byte frame */
static void lib_6b0f0(GM_CTX) {
    I2_FN(0x8016B0F0u);
    BL(0x8016B100u, hle_fn_8016B0B0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x8016B118u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8016B130: calls fn_8016B0B0; virtual calls; a 16-byte frame */
static void lib_6b130(GM_CTX) {
    I2_FN(0x8016B130u);
    BL(0x8016B140u, hle_fn_8016B0B0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8016B158u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8016B170: a leaf */
static void lib_6b170(GM_CTX) {
    R(3) = gm_u32(D_8042A418);
}

/* 0x8016B180: a leaf */
static void lib_6b180(GM_CTX) {
    R(3) = gm_u32(D_8042A424);
}

/* 0x8016B190: calls fn_8016B770; a 16-byte frame */
static void lib_6b190(GM_CTX) {
    I2_FN(0x8016B190u);
    BL(0x8016B1A0u, hle_fn_8016B770);
    R(3) = 0;
}

/* 0x8016B1C0: calls hle_fn_802BA3B0; a 16-byte frame */
static void lib_6b1c0(GM_CTX) {
    I2_FN(0x8016B1C0u);
    R(6) = R(4);
    R(4) = 16384;
    R(5) = 0;
    R(7) = 0;
    NV_R(31, R(3));
    BL(0x8016B1E8u, hle_fn_802BA3B0);
    R(4) = GM_HA(VT_80329728);
    R(3) = R(31);
    R(4) = VT_80329728;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x8016B210: calls fn_8016B190 */
static void lib_6b210(GM_CTX) {
    R(3) = gm_u32(D_8042A42C);
    hle_fn_8016B190(ctx, base);
}

/* 0x8016B220: calls __nw__FUlPQ23EGG4Heapi, fn_8016B1C0, fn_802BA670, OSResumeThread; a 16-byte
 * frame */
static void lib_6b220(GM_CTX) {
    I2_FN(0x8016B220u);
    R(0) = R(4);
    R(4) = R(6);
    NV_R(31, R(3));
    R(3) = 76;
    gm_set_u32(D_8042A424, R(5));
    R(5) = 4;
    gm_set_u32(D_8042A420, R(0));
    BL(0x8016B250u, hle___nw__FUlPQ23EGG4Heapi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        BL(0x8016B260u, hle_fn_8016B1C0);
    }
    gm_set_u32(D_8042A41C, R(3));
    R(4) = gm_u32(M_HEAP_ASSERT_HEAP);
    R(0) = gm_u32(R(3) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u32(D_8042A418, R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8016B27Cu, hle_fn_802BA670);
    }
    R(3) = gm_u32(D_8042A41C);
    R(3) = gm_u32(R(3) + 8);
    BL(0x8016B288u, OSResumeThread_801B5860);
}

/* 0x8016B2A0: calls fn_8016B0F0, EGG::DvdFile::__ct, __register_global_object, fn_802B7C30,
 * fn_802B8150, fn_8016B130, fn_802B7D10, EGG::ExpHeap::getSizeForMBlock, DCStoreRangeNoSync,
 * fn_802B7ED0; a 64-byte frame */
static void lib_6b2a0(GM_CTX) {
    I2_FN(0x8016B2A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
    NV_R(22, R(3));
    NV_R(23, R(4));
    NV_R(24, R(5));
    NV_R(25, R(6));
    NV_R(26, R(7));
    NV_R(27, R(10));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, R(1) + 20);
    } else {
        NV_R(30, R(8));
    }
    if (CMPS(R(9), 0) == 0) {
        NV_R(29, R(1) + 16);
    } else {
        NV_R(29, R(9));
    }
    if (CMPS(R(10), 0) == 0) {
        R(3) = R(22);
        R(4) = R(23);
        R(5) = R(24);
        R(6) = R(25);
        R(7) = R(26);
        R(8) = R(30);
        R(9) = R(29);
        BL(0x8016B3D8u, hle_fn_802B7ED0);
        NV_R(28, R(3));
    } else {
        R(3) = R(10) & 0xFFu;
        BL(0x8016B304u, hle_fn_8016B0F0);
        R(0) = gm_u8(D_8042A429);
        NV_R(28, R(3));
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, GM_HA(D_80377B60));
            R(3) = D_80377B60;
            BL(0x8016B320u, hle___ct__Q23EGG7DvdFileFv);
            R(4) = GM_HA(FN_802B7B50);
            R(5) = GM_HA(D_80377B50);
            R(3) = R(31) + 31584;
            R(4) = FN_802B7B50;
            R(5) = D_80377B50;
            BL(0x8016B338u, __register_global_object_802DC780);
            R(0) = 1;
            gm_set_u8(D_8042A429, R(0));
        }
        NV_R(31, GM_HA(D_80377B60));
        R(4) = R(22);
        R(3) = D_80377B60;
        BL(0x8016B350u, hle_fn_802B7C30);
        R(0) = 0;
        gm_set_u32(R(1) + 8, R(0));
        R(4) = R(28);
        R(5) = R(23);
        gm_set_u32(R(1) + 12, R(0));
        R(6) = R(24);
        R(7) = R(25);
        R(8) = R(26);
        R(10) = gm_u32(D_8042946C);
        R(3) = R(31) + 31584;
        R(9) = 0;
        BL(0x8016B380u, hle_fn_802B8150);
        NV_R(28, R(3));
        R(3) = R(27) & 0xFFu;
        BL(0x8016B38Cu, hle_fn_8016B130);
        R(3) = R(31) + 31584;
        NV_R(31, gm_u32(R(3) + 112));
        BL(0x8016B398u, hle_fn_802B7D10);
        R(3) = R(28);
        BL(0x8016B3A0u, hle_getSizeForMBlock__Q23EGG7ExpHeapFPCv);
        R(4) = R(3);
        R(3) = R(28);
        BL(0x8016B3ACu, hle_DCStoreRangeNoSync);
        gm_set_u32(R(29) + 0, R(31));
        gm_set_u32(R(30) + 0, R(31));
    }
    R(11) = R(1) + 64;
    R(3) = R(28);
    BL(0x8016B3E8u, __restore_gpr_entry_802DCDAC);
}

/* 0x8016B400: calls fn_8016BC30 */
static void lib_6b400(GM_CTX) {
    R(4) = 0;
    hle_fn_8016BC30(ctx, base);
}

/* 0x8016B410: calls fn_8016B400; a 16-byte frame */
static void lib_6b410(GM_CTX) {
    I2_FN(0x8016B410u);
    BL(0x8016B420u, hle_fn_8016B400);
    { uint32_t a_ = R(3); R(4) = 0xFFFFFFFFu - a_; ctx->xer_ca = 0xFFFFFFFFu >= a_; }
    R(0) = R(3) + 1;
    R(0) = R(4) |R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8016B440: calls mDvd_command_c::waitDone, fn_8016B4B0; a 16-byte frame */
static void lib_6b440(GM_CTX) {
    I2_FN(0x8016B440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8032977C);
        R(4) = VT_8032977C;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x8016B474u, hle_waitDone__14mDvd_command_cCFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8016B484u, hle_fn_8016B4B0);
        }
    }
    R(3) = R(30);
}

/* 0x8016B4A0: calls EGG::Heap::alloc */
static void lib_6b4a0(GM_CTX) {
    R(5) = gm_u32(D_8042A420);
    R(4) = -4;
    hle_alloc__Q23EGG4HeapFUliPQ23EGG4Heap(ctx, base);
}

/* 0x8016B4B0: calls EGG::Heap::free */
static void lib_6b4b0(GM_CTX) {
    R(4) = gm_u32(D_8042A420);
    hle_free__Q23EGG4HeapFPvPQ23EGG4Heap(ctx, base);
}

/* 0x8016B4C0: a leaf */
static void lib_6b4c0(GM_CTX) {

}

/* 0x8016B4D0: calls fn_801B5D80 */
static void lib_6b4d0(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 8, R(0));
    R(3) = gm_u32(D_8042A42C);
    R(3) = R(3) + 40;
    fn_801B5D80(ctx, base);
}

/* 0x8016B4F0 mDvd_command_c::waitDone: calls OSSleepThread; a 16-byte frame */
static void lib_mDvd_command_c_waitDone(GM_CTX) {
    I2_FN(0x8016B4F0u);
    NV_R(31, R(3));
    for (;;) {
        R(0) = gm_u8(R(31) + 8);
        if (CMPS(R(0), 0) == 0) {
            GM_LOOP();
            R(3) = gm_u32(D_8042A42C);
            R(3) = R(3) + 40;
            BL(0x8016B514u, OSSleepThread_801B5C90);
        } else {
            return;
        }
    }
}

/* 0x8016B540: calls OSInitMutex, OSInitThreadQueue; a 16-byte frame */
static void lib_6b540(GM_CTX) {
    I2_FN(0x8016B540u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u32(R(3) + 28, R(0));
    BL(0x8016B564u, OSInitMutex_801B2E20);
    R(3) = R(31) + 32;
    BL(0x8016B56Cu, hle_OSInitThreadQueue);
    R(3) = R(31) + 40;
    BL(0x8016B574u, hle_OSInitThreadQueue);
    gm_set_u32(D_8042A42C, R(31));
    R(3) = R(31);
}

/* 0x8016B590: calls fn_801B5D80 */
static void lib_6b590(GM_CTX) {
    R(3) = R(3) + 32;
    fn_801B5D80(ctx, base);
}

/* 0x8016B5A0: calls OSSleepThread */
static void lib_6b5a0(GM_CTX) {
    R(3) = R(3) + 32;
    OSSleepThread_801B5C90(ctx, base);
}

/* 0x8016B5B0: a leaf */
static void lib_6b5b0(GM_CTX) {
    R(3) = gm_u32(R(3) + 24);
}

/* 0x8016B5C0: calls fn_8016B170, OSGetCurrentThread, OSLockMutex, OSUnlockMutex, fn_8016B590;
 * virtual calls; a 32-byte frame */
static void lib_6b5c0(GM_CTX) {
    I2_FN(0x8016B5C0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8016B5E4u, hle_fn_8016B170);
    NV_R(31, R(3));
    BL(0x8016B5ECu, hle_OSGetCurrentThread);
    if (CMPU(R(3), R(31)) != 0) {
        R(3) = R(29);
        BL(0x8016B614u, OSLockMutex_801B2E60);
        R(0) = 0;
        gm_set_u32(R(30) + 4, R(0));
        R(3) = gm_u32(R(29) + 28);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(R(3) + 4, R(30));
            gm_set_u32(R(29) + 28, R(30));
        } else {
            gm_set_u32(R(29) + 28, R(30));
            gm_set_u32(R(29) + 24, R(30));
        }
        R(3) = R(29);
        BL(0x8016B644u, OSUnlockMutex_801B2F40);
        R(3) = R(29);
        BL(0x8016B64Cu, hle_fn_8016B590);
    } else {
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x8016B608u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8016B670: calls OSLockMutex, OSUnlockMutex, fn_8016B590; a 16-byte frame */
static void lib_6b670(GM_CTX) {
    I2_FN(0x8016B670u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8016B690u, OSLockMutex_801B2E60);
    R(5) = gm_u32(R(30) + 24);
    R(4) = 0;
    R(3) = 0;
    for (;;) {
        if (CMPS(R(5), 0) != 0) {
            GM_LOOP();
            if (CMPU(R(5), R(31)) == 0) {
                if (CMPS(R(4), 0) == 0) {
                    R(4) = gm_u32(R(30) + 24);
                    R(0) = gm_u32(R(30) + 28);
                    if (CMPU(R(4), R(0)) != 0) {
                        R(0) = gm_u32(R(5) + 4);
                        gm_set_u32(R(30) + 24, R(0));
                    } else {
                        gm_set_u32(R(30) + 24, R(3));
                        gm_set_u32(R(30) + 28, R(3));
                    }
                } else {
                    R(0) = gm_u32(R(5) + 4);
                    gm_set_u32(R(4) + 4, R(0));
                    R(0) = gm_u32(R(30) + 28);
                    if (CMPU(R(0), R(5)) == 0) {
                        gm_set_u32(R(30) + 28, R(4));
                    }
                }
            }
            R(4) = R(5);
            R(5) = gm_u32(R(5) + 4);
        } else {
            break;
        }
    }
    R(3) = R(30);
    BL(0x8016B708u, OSUnlockMutex_801B2F40);
    R(3) = R(30);
    BL(0x8016B710u, hle_fn_8016B590);
}

/* 0x8016B730: virtual calls; a 16-byte frame */
static void lib_6b730(GM_CTX) {
    I2_FN(0x8016B730u);
    R(3) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ctx->lr = 0x8016B750u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 0;
}

/* 0x8016B770: calls fn_8016B5A0, fn_8016B670, fn_8016B730, fn_8016B5B0; a 32-byte frame */
static void lib_6b770(GM_CTX) {
    I2_FN(0x8016B770u);
    NV_R(31, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x8016B78Cu, hle_fn_8016B5A0);
        for (;;) {
            R(3) = R(31);
            BL(0x8016B7A8u, hle_fn_8016B5B0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(R(1) + 8, R(3));
            R(4) = R(3);
            if (!CR_BIT(ctx, 2)) {
                GM_LOOP();
                R(3) = R(31);
                BL(0x8016B798u, hle_fn_8016B670);
                R(3) = R(1) + 8;
                BL(0x8016B7A0u, hle_fn_8016B730);
            } else {
                break;
            }
        }
        GM_LOOP();
    }
}

/* 0x8016B7C0: a leaf */
static void lib_6b7c0(GM_CTX) {
    R(4) = GM_HA(VT_8032977C);
    R(0) = 0;
    R(4) = VT_8032977C;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u8(R(3) + 8, R(0));
}

/* 0x8016B7E0 mDvd_command_c::destroy: virtual calls */
static void lib_mDvd_command_c_destroy(GM_CTX) {
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8016B800: calls fn_8016B440, fn_8016B4B0; a 16-byte frame */
static void lib_6b800(GM_CTX) {
    I2_FN(0x8016B800u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8016B82Cu, hle_fn_8016B440);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8016B83Cu, hle_fn_8016B4B0);
        }
    }
    R(3) = R(30);
}

/* 0x8016B860: calls fn_8016B7C0; a 32-byte frame */
static void lib_6b860(GM_CTX) {
    I2_FN(0x8016B860u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8016B888u, hle_fn_8016B7C0);
    R(3) = GM_HA(VT_80329768);
    R(0) = 0;
    R(3) = VT_80329768;
    gm_set_u32(R(29) + 0, R(3));
    R(3) = R(29);
    gm_set_u32(R(29) + 12, R(30));
    gm_set_u32(R(29) + 16, R(31));
    gm_set_u32(R(29) + 20, R(0));
}

/* 0x8016B8D0 mDvd_callback_c::create: calls fn_8016B4A0, fn_8016B860, fn_8016B5C0; a 32-byte frame
 * */
static void lib_mDvd_callback_c_create(GM_CTX) {
    I2_FN(0x8016B8D0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = 24;
    BL(0x8016B8F8u, hle_fn_8016B4A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(29);
        R(5) = R(30);
        BL(0x8016B910u, hle_fn_8016B860);
        NV_R(31, R(3));
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = gm_u32(D_8042A42C);
        R(4) = R(31);
        BL(0x8016B928u, hle_fn_8016B5C0);
    }
    R(3) = R(31);
}

/* 0x8016B950 mDvd_callback_c::createOrDie: calls mDvd_callback_c::create */
static void lib_mDvd_callback_c_createOrDie(GM_CTX) {
    hle_create__15mDvd_callback_cFPFPv_PvPv(ctx, base);
}

/* 0x8016B960: calls fn_8016B4D0; virtual calls; a 16-byte frame */
static void lib_6b960(GM_CTX) {
    I2_FN(0x8016B960u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(31) + 12);
    R(3) = gm_u32(R(3) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x8016B984u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(31) + 20, R(3));
    R(3) = R(31);
    BL(0x8016B990u, hle_fn_8016B4D0);
    R(3) = gm_u32(R(31) + 20);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8016B9C0: calls fn_8016B440, fn_8016B4B0; a 16-byte frame */
static void lib_6b9c0(GM_CTX) {
    I2_FN(0x8016B9C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8016B9ECu, hle_fn_8016B440);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8016B9FCu, hle_fn_8016B4B0);
        }
    }
    R(3) = R(30);
}

/* 0x8016BA20: calls fn_8016B7C0; a 16-byte frame */
static void lib_6ba20(GM_CTX) {
    I2_FN(0x8016BA20u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8016BA40u, hle_fn_8016B7C0);
    R(3) = GM_HA(VT_80329754);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = VT_80329754;
    gm_set_u32(R(30) + 0, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u8(D_80429468));
    }
    R(4) = 0;
    R(0) = -1;
    gm_set_u8(R(30) + 9, R(31));
    R(3) = R(30);
    gm_set_u8(R(30) + 10, R(4));
    gm_set_u32(R(30) + 12, R(0));
    gm_set_u32(R(30) + 16, R(4));
    gm_set_u32(R(30) + 20, R(4));
    gm_set_u32(R(30) + 24, R(4));
}

/* 0x8016BAA0 TryAndFindCompressedFile: calls strncpy, strlen, _Z24DVDConvertPathToEntrynumPKc,
 * strrchr; a 288-byte frame */
static void lib_TryAndFindCompressedFile(GM_CTX) {
    I2_FN(0x8016BAA0u);
    int brk_8016bbdc = 0;
    NV_R(28, 0);
    gm_set_u8(R(1) + 263, R(28));
    NV_R(31, R(4));
    R(4) = R(3);
    R(3) = R(1) + 8;
    NV_R(27, -1);
    R(5) = 256;
    BL(0x8016BAD4u, strncpy_802E19F8);
    R(0) = gm_u8(R(1) + 263);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(1) + 8;
        BL(0x8016BAE8u, strlen_802DC69C);
        NV_R(29, R(1) + 8);
        NV_R(26, gm_u32(D_8042A410));
        R(0) = R(29);
        NV_R(29, R(29) + R(3));
        R(0) = R(29) - R(0);
        { uint32_t a_ = R(0); R(30) = 0x100u - a_; ctx->xer_ca = 0x100u >= a_; }
        for (;;) {
            R(0) = gm_u32(D_8042A414);
            if (CMPU(R(26), R(0)) != 0) {
                GM_LOOP();
                R(4) = gm_u32(R(26) + 0);
                R(3) = R(29);
                R(5) = R(30);
                R(4) = gm_u32(R(4) + 8);
                BL(0x8016BB18u, strncpy_802E19F8);
                R(3) = R(1) + 8;
                BL(0x8016BB20u, _Z24DVDConvertPathToEntrynumPKc_801CA680);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                NV_R(27, R(3));
                if (CR_BIT(ctx, 2)) {
                    NV_R(26, R(26) + 4);
                } else {
                    R(3) = gm_u32(R(26) + 0);
                    NV_R(28, gm_u8(R(3) + 4));
                    break;
                }
            } else {
                R(0) = 0;
                gm_set_u8(R(29) + 0, R(0));
                R(3) = R(1) + 8;
                R(4) = 47;
                BL(0x8016BB5Cu, strrchr_802E1C40);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(1) + 8;
                }
                R(4) = 46;
                BL(0x8016BB70u, strrchr_802E1C40);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(30, R(3));
                if (CR_BIT(ctx, 2)) {
                    break;
                } else {
                    R(0) = R(1) + 8;
                    NV_R(26, gm_u32(D_8042A410));
                    R(0) = R(3) - R(0);
                    { uint32_t a_ = R(0); R(29) = 0x100u - a_; ctx->xer_ca = 0x100u >= a_; }
                    for (;;) {
                        R(0) = gm_u32(D_8042A414);
                        if (CMPU(R(26), R(0)) != 0) {
                            GM_LOOP();
                            R(4) = gm_u32(R(26) + 0);
                            R(3) = R(30);
                            R(5) = R(29);
                            R(4) = gm_u32(R(4) + 8);
                            BL(0x8016BBA4u, strncpy_802E19F8);
                            R(3) = R(1) + 8;
                            BL(0x8016BBACu, _Z24DVDConvertPathToEntrynumPKc_801CA680);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                            NV_R(27, R(3));
                            if (CR_BIT(ctx, 2)) {
                                NV_R(26, R(26) + 4);
                            } else {
                                R(3) = gm_u32(R(26) + 0);
                                NV_R(28, gm_u8(R(3) + 4));
                                brk_8016bbdc = 1;
                                break;
                            }
                        } else {
                            R(0) = 0;
                            gm_set_u8(R(30) + 0, R(0));
                            brk_8016bbdc = 1;
                            break;
                        }
                    }
                    if (brk_8016bbdc) break;
                    if (brk_8016bbdc) break;
                }
            }
        }
    }
    brk_8016bbdc = 0;
    if (CMPS(R(27), -1) != 0) {
        if (CMPS(R(31), 0) != 0) {
            gm_set_u8(R(31) + 0, R(28));
        }
    }
    R(11) = R(1) + 288;
    R(3) = R(27);
    BL(0x8016BBFCu, __restore_gpr_entry_802DCDBC);
}

/* 0x8016BC10: a leaf */
static void lib_6bc10(GM_CTX) {
    gm_set_u8(D_8042A428, R(3));
}

/* 0x8016BC20: a leaf */
static void lib_6bc20(GM_CTX) {
    R(3) = gm_u8(D_8042A428);
}

/* 0x8016BC30: calls _Z24DVDConvertPathToEntrynumPKc, fn_8016BC20, TryAndFindCompressedFile; a
 * 32-byte frame */
static void lib_6bc30(GM_CTX) {
    I2_FN(0x8016BC30u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8016BC54u, _Z24DVDConvertPathToEntrynumPKc_801CA680);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        BL(0x8016BC78u, hle_fn_8016BC20);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x8016BC8Cu, hle_TryAndFindCompressedFile);
            NV_R(31, R(3));
        }
    } else {
        if (CMPS(R(30), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(30) + 0, R(0));
        }
    }
    R(3) = R(31);
}

/* 0x8016BCB0: calls fn_8016BC30 */
static void lib_6bcb0(GM_CTX) {
    hle_fn_8016BC30(ctx, base);
}

/* 0x8016BCC0 mDvd_mountMemArchive_c::create: calls fn_8016BCB0, fn_8016B4A0, fn_8016BA20,
 * fn_8016B5C0; a 32-byte frame */
static void lib_mDvd_mountMemArchive_c_create(GM_CTX) {
    I2_FN(0x8016BCC0u);
    NV_R(30, 0);
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(4) = R(1) + 8;
    BL(0x8016BCF0u, hle_fn_8016BCB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 28;
        BL(0x8016BD04u, hle_fn_8016B4A0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(28);
            BL(0x8016BD14u, hle_fn_8016BA20);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 12, R(31));
            R(4) = R(3);
            gm_set_u32(R(3) + 20, R(29));
            R(0) = gm_u8(R(1) + 8);
            gm_set_u8(R(3) + 10, R(0));
            R(3) = gm_u32(D_8042A42C);
            BL(0x8016BD3Cu, hle_fn_8016B5C0);
        }
    }
    R(3) = R(30);
}

/* 0x8016BD60: calls fn_8016B2A0, EGG::Archive::mount, __dl__FPv, fn_8016B4D0; a 32-byte frame */
static void lib_6bd60(GM_CTX) {
    I2_FN(0x8016BD60u);
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(3) + 20));
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, gm_u32(D_8042A424));
    }
    R(0) = gm_u8(R(28) + 9);
    R(5) = R(31);
    R(3) = gm_u32(R(3) + 12);
    NV_R(30, 0);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(4) = 0;
    R(6) = 2;
    if (CR_BIT(ctx, 2)) {
        R(6) = 1;
    }
    R(10) = gm_u8(R(28) + 10);
    R(8) = R(28) + 24;
    R(7) = 0;
    R(9) = 0;
    BL(0x8016BDCCu, hle_fn_8016B2A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 9);
        R(4) = R(31);
        R(5) = -4;
        if (CMPU(R(0), 0x1u) == 0) {
            R(5) = 4;
        }
        BL(0x8016BDF4u, hle_mount__Q23EGG7ArchiveFPvPQ23EGG4Heapi);
        NV_R(30, R(3));
    }
    if (CMPS(R(30), 0) == 0) {
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            BL(0x8016BE18u, hle___dl__FPv);
        }
        R(0) = 0;
        gm_set_u32(R(28) + 24, R(0));
    } else {
        gm_set_u32(R(28) + 16, R(30));
    }
    R(3) = R(28);
    BL(0x8016BE28u, hle_fn_8016B4D0);
    R(3) = gm_u32(R(28) + 16);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8016BE60 mDvd_mountMemArchive_c::getArcBinary: a leaf */
static void lib_mDvd_mountMemArchive_c_getArcBinary(GM_CTX) {
    R(4) = gm_u32(R(3) + 16);
    R(3) = 0;
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(4) + 24);
    }
}

/* 0x8016BE80: calls EGG::Archive::unmount, EGG::Heap::free; a 16-byte frame */
static void lib_6be80(GM_CTX) {
    I2_FN(0x8016BE80u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 16);
    if (CMPS(R(4), 0) != 0) {
        NV_R(31, gm_u32(R(4) + 24));
        R(3) = R(4);
        BL(0x8016BEB0u, hle_unmount__Q23EGG7ArchiveFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(0) = 0;
        gm_set_u32(R(30) + 16, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x8016BECCu, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
        }
    }
}

/* 0x8016BEF0: calls fn_8016B7C0; a 16-byte frame */
static void lib_6bef0(GM_CTX) {
    I2_FN(0x8016BEF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8016BF10u, hle_fn_8016B7C0);
    R(3) = GM_HA(VT_80329740);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = VT_80329740;
    gm_set_u32(R(30) + 0, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u8(D_80429468));
    }
    R(4) = 0;
    R(0) = -1;
    gm_set_u8(R(30) + 9, R(31));
    R(3) = R(30);
    gm_set_u8(R(30) + 10, R(4));
    gm_set_u32(R(30) + 12, R(0));
    gm_set_u32(R(30) + 16, R(4));
    gm_set_u32(R(30) + 20, R(4));
    gm_set_u32(R(30) + 24, R(4));
    gm_set_u32(R(30) + 28, R(4));
}

/* 0x8016BF70 mDvd_toMainRam_c::create: calls fn_8016BCB0, fn_8016B4A0, fn_8016BEF0, fn_8016B5C0; a
 * 32-byte frame */
static void lib_mDvd_toMainRam_c_create(GM_CTX) {
    I2_FN(0x8016BF70u);
    NV_R(30, R(4));
    R(4) = R(1) + 8;
    NV_R(29, R(5));
    BL(0x8016BF98u, hle_fn_8016BCB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 32;
        BL(0x8016BFB4u, hle_fn_8016B4A0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(30);
            BL(0x8016BFC4u, hle_fn_8016BEF0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 12, R(31));
            R(4) = R(3);
            gm_set_u32(R(3) + 28, R(29));
            R(0) = gm_u8(R(1) + 8);
            gm_set_u8(R(3) + 10, R(0));
            R(3) = gm_u32(D_8042A42C);
            BL(0x8016BFECu, hle_fn_8016B5C0);
        }
    } else {
        NV_R(30, 0);
    }
    R(3) = R(30);
}

/* 0x8016C010: calls fn_8016B440, fn_8016B4B0; a 16-byte frame */
static void lib_6c010(GM_CTX) {
    I2_FN(0x8016C010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8016C03Cu, hle_fn_8016B440);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8016C04Cu, hle_fn_8016B4B0);
        }
    }
    R(3) = R(30);
}

/* 0x8016C070: calls fn_8016B2A0, fn_8016B4D0; a 32-byte frame */
static void lib_6c070(GM_CTX) {
    I2_FN(0x8016C070u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 28);
    if (CMPS(R(5), 0) == 0) {
        R(5) = gm_u32(D_8042A424);
    }
    R(0) = gm_u8(R(31) + 9);
    R(4) = 0;
    R(3) = gm_u32(R(3) + 12);
    R(6) = 2;
    if (CMPU(R(0), 0x1u) == 0) {
        R(6) = 1;
    }
    R(10) = gm_u8(R(31) + 10);
    R(8) = R(1) + 12;
    R(9) = R(1) + 8;
    R(7) = 0;
    BL(0x8016C0C8u, hle_fn_8016B2A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(31) + 16, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(1) + 12);
        gm_set_u32(R(31) + 20, R(0));
        R(0) = gm_u32(R(1) + 8);
        gm_set_u32(R(31) + 24, R(0));
    }
    R(3) = R(31);
    BL(0x8016C0ECu, hle_fn_8016B4D0);
    R(3) = gm_u32(R(31) + 16);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8016C110: calls EGG::Heap::free */
static void lib_6c110(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        hle_free__Q23EGG4HeapFPvPQ23EGG4Heap(ctx, base);
    }
}

/* 0x8016C130: calls hle_fn_802BA500, __dl__FPv; a 16-byte frame */
static void lib_6c130(GM_CTX) {
    I2_FN(0x8016C130u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8016C15Cu, hle_fn_802BA500);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8016C16Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8016C190: calls fn_8016B540; a 48-byte frame */
static void lib_6c190(GM_CTX) {
    I2_FN(0x8016C190u);
    NV_R(27, GM_HA(D_80377AC0));
    NV_R(29, GM_HA(VT_803297E0));
    NV_R(27, D_80377AC0);
    R(12) = GM_HA(VT_803297CC);
    R(9) = GM_HA(VT_803297B8);
    R(6) = GM_HA(VT_803297A4);
    R(4) = GM_HA(VT_80329790);
    NV_R(29, VT_803297E0);
    R(12) = VT_803297CC;
    R(9) = VT_803297B8;
    R(6) = VT_803297A4;
    R(4) = VT_80329790;
    NV_R(28, R(27) + 36);
    NV_R(26, STR_80429470);
    R(3) = 3;
    gm_set_u8(R(28) + 4, R(3));
    NV_R(31, R(27) + 48);
    NV_R(25, STR_80429478);
    NV_R(30, 5);
    R(10) = R(27) + 60;
    NV_R(24, STR_8042947C);
    R(11) = 7;
    R(7) = R(27) + 72;
    NV_R(23, STR_80429480);
    R(8) = 8;
    R(5) = R(27) + 84;
    NV_R(22, STR_80429488);
    R(0) = 4;
    gm_set_u32(R(28) + 8, R(26));
    R(3) = R(27) + 96;
    gm_set_u32(R(27) + 36, R(29));
    gm_set_u8(R(31) + 4, R(30));
    gm_set_u32(R(31) + 8, R(25));
    gm_set_u32(R(27) + 48, R(12));
    gm_set_u8(R(10) + 4, R(11));
    gm_set_u32(R(10) + 8, R(24));
    gm_set_u32(R(27) + 60, R(9));
    gm_set_u8(R(7) + 4, R(8));
    gm_set_u32(R(7) + 8, R(23));
    gm_set_u32(R(27) + 72, R(6));
    gm_set_u8(R(5) + 4, R(0));
    gm_set_u32(R(5) + 8, R(22));
    gm_set_u32(R(27) + 84, R(4));
    BL(0x8016C254u, hle_fn_8016B540);
    R(11) = R(1) + 48;
}

/* 0x8016C270: calls __nw__FUlPv; a 16-byte frame */
static void lib_6c270(GM_CTX) {
    I2_FN(0x8016C270u);
    R(3) = 28;
    R(4) = gm_u32(DECOMP_BUFFER_POINTER);
    BL(0x8016C288u, hle___nw__FUlPv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(VT_8034FC50);
        R(4) = VT_8034FC50;
        gm_set_u32(R(3) + 0, R(4));
    }
}

/* 0x8016C2B0: a leaf */
static void lib_6c2b0(GM_CTX) {

}

/* 0x8016C2C0: calls __nw__FUlPv; a 16-byte frame */
static void lib_6c2c0(GM_CTX) {
    I2_FN(0x8016C2C0u);
    R(3) = 0x10000u;
    R(3) = R(3) - 28616;
    R(4) = gm_u32(DECOMP_BUFFER_POINTER);
    BL(0x8016C2DCu, hle___nw__FUlPv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(VT_8034FC20);
        R(4) = VT_8034FC20;
        gm_set_u32(R(3) + 0, R(4));
    }
}

/* 0x8016C300: a leaf */
static void lib_6c300(GM_CTX) {

}

/* 0x8016C310: calls __nw__FUlPv; a 16-byte frame */
static void lib_6c310(GM_CTX) {
    I2_FN(0x8016C310u);
    R(3) = 2228;
    R(4) = gm_u32(DECOMP_BUFFER_POINTER);
    BL(0x8016C328u, hle___nw__FUlPv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(VT_8034FC38);
        R(4) = VT_8034FC38;
        gm_set_u32(R(3) + 0, R(4));
    }
}

/* 0x8016C350: a leaf */
static void lib_6c350(GM_CTX) {

}

/* 0x8016C360: calls __nw__FUlPv; a 16-byte frame */
static void lib_6c360(GM_CTX) {
    I2_FN(0x8016C360u);
    R(3) = 36;
    R(4) = gm_u32(DECOMP_BUFFER_POINTER);
    BL(0x8016C378u, hle___nw__FUlPv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(VT_8034FC68);
        R(4) = VT_8034FC68;
        gm_set_u32(R(3) + 0, R(4));
    }
}

/* 0x8016C3A0: a leaf */
static void lib_6c3a0(GM_CTX) {

}

/* 0x8016C3B0: calls __nw__FUlPv; a 16-byte frame */
static void lib_6c3b0(GM_CTX) {
    I2_FN(0x8016C3B0u);
    R(3) = 32;
    R(4) = gm_u32(DECOMP_BUFFER_POINTER);
    BL(0x8016C3C8u, hle___nw__FUlPv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(VT_8034FC08);
        R(4) = VT_8034FC08;
        gm_set_u32(R(3) + 0, R(4));
    }
}

/* 0x8016C3F0: a leaf */
static void lib_6c3f0(GM_CTX) {

}

/* 0x8016C400: calls fn_802D8DE0, fn_802D8E70, fn_802DA590, __nw__FUlPQ23EGG4Heapi, fn_802DA310; a
 * 64-byte frame */
static void lib_6c400(GM_CTX) {
    I2_FN(0x8016C400u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    R(3) = R(8);
    R(4) = R(9);
    R(5) = R(27);
    BL(0x8016C438u, hle_fn_802D8DE0);
    gm_set_u32(R(1) + 8, R(27));
    R(4) = R(1) + 8;
    R(3) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
    gm_set_u32(R(1) + 12, R(28));
    gm_set_u32(R(1) + 16, R(29));
    gm_set_u32(R(1) + 20, R(30));
    gm_set_u32(R(1) + 24, R(31));
    BL(0x8016C458u, hle_fn_802D8E70);
    BL(0x8016C45Cu, hle_fn_802DA590);
    R(4) = R(27);
    R(3) = 32;
    R(5) = 4;
    BL(0x8016C46Cu, hle___nw__FUlPQ23EGG4Heapi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        R(5) = 0;
        BL(0x8016C480u, hle_fn_802DA310);
    }
    gm_set_u32(D_8042A430, R(3));
    R(11) = R(1) + 64;
    R(3) = 1;
    BL(0x8016C490u, __restore_gpr_entry_802DCDC0);
}

/* 0x8016C4A0: calls fn_802D9500, fn_802B9730; a 16-byte frame */
static void lib_6c4a0(GM_CTX) {
    I2_FN(0x8016C4A0u);
    R(3) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
    BL(0x8016C4B4u, hle_fn_802D9500);
    R(0) = gm_u32(D_8042A434);
    if (CMPS(R(0), 0) != 0) {
        R(7) = GM_HA(D_80377C3C);
        R(7) = D_80377C3C;
        R(9) = gm_u32(R(7) + 4);
        if (CMPU(R(7), R(9)) == 0) {
            R(9) = R(7);
        }
        R(6) = GM_HA(D_80377C3C);
        R(5) = D_80377C3C;
        if (CMPU(R(9), R(5)) != 0) {
            R(4) = 0;
            for (;;) {
                if (CMPU(R(9), R(5)) != 0) {
                    GM_LOOP();
                    R(0) = gm_u32(R(9) + 4);
                    if (CMPS(R(0), 0) == 0) {
                        gm_set_u32(R(1) + 12, R(5));
                        R(3) = R(1) + 12;
                    } else {
                        gm_set_u32(R(1) + 8, R(0));
                        R(3) = R(1) + 8;
                    }
                    R(8) = gm_u32(R(9) + 0);
                    R(0) = gm_u32(R(3) + 0);
                    if (CMPU(R(7), R(8)) != 0) {
                        R(3) = gm_u32(R(9) + 4);
                        gm_set_u32(R(8) + 4, R(3));
                    } else {
                        R(3) = gm_u32(R(9) + 4);
                        gm_set_u32(R(5) + 4, R(3));
                    }
                    R(8) = gm_u32(R(9) + 4);
                    if (CMPU(R(5), R(8)) != 0) {
                        R(3) = gm_u32(R(9) + 0);
                        gm_set_u32(R(8) + 0, R(3));
                    } else {
                        R(3) = gm_u32(R(9) + 0);
                        gm_set_u32(R(6) + 31804, R(3));
                    }
                    gm_set_u32(R(9) + 0, R(4));
                    gm_set_u32(R(9) + 4, R(4));
                    R(9) = R(0);
                    R(3) = gm_u32(R(5) + 8);
                    R(0) = R(3) - 1;
                    gm_set_u32(R(5) + 8, R(0));
                } else {
                    break;
                }
            }
        }
        R(3) = gm_u32(D_8042A434);
        BL(0x8016C584u, hle_fn_802B9730);
    }
}

/* 0x8016C5A0: virtual calls */
static void lib_6c5a0(GM_CTX) {
    R(0) = R(3);
    R(3) = gm_u32(D_8042A430);
    R(5) = R(4);
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8016C5C0: calls fn_802967E0, fn_8016D120; virtual calls; a 32-byte frame */
static void lib_6c5c0(GM_CTX) {
    I2_FN(0x8016C5C0u);
    R(0) = gm_u32(D_8042A434);
    if (CMPS(R(0), 0) != 0) {
        NV_R(27, GM_HA(D_80377C3C));
        NV_R(27, D_80377C3C);
        NV_R(26, gm_u32(R(27) + 4));
        if (CMPU(R(27), R(26)) == 0) {
            NV_R(26, R(27));
        }
        NV_R(30, GM_HA(D_80377C3C));
        NV_R(31, 0);
        NV_R(28, D_80377C3C);
        for (;;) {
            if (CMPU(R(26), R(28)) != 0) {
                GM_LOOP();
                NV_R(29, gm_u32(R(26) + 4));
                R(3) = R(26) + 20;
                BL(0x8016C618u, hle_fn_802967E0);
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
                    R(3) = R(26);
                    BL(0x8016C6C8u, hle_fn_8016D120);
                } else {
                    R(3) = gm_u32(R(26) + 0);
                    R(0) = gm_u32(R(26) + 4);
                    if (CMPU(R(27), R(3)) != 0) {
                        gm_set_u32(R(3) + 4, R(0));
                    } else {
                        gm_set_u32(R(28) + 4, R(0));
                    }
                    R(3) = gm_u32(R(26) + 4);
                    if (CMPU(R(28), R(3)) != 0) {
                        R(0) = gm_u32(R(26) + 0);
                        gm_set_u32(R(3) + 0, R(0));
                    } else {
                        R(0) = gm_u32(R(26) + 0);
                        gm_set_u32(R(30) + 31804, R(0));
                    }
                    gm_set_u32(R(26) + 0, R(31));
                    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                    gm_set_u32(R(26) + 4, R(31));
                    R(3) = gm_u32(R(28) + 8);
                    R(0) = R(3) - 1;
                    gm_set_u32(R(28) + 8, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(26) + 8);
                        R(3) = R(26);
                        R(4) = 1;
                        R(12) = gm_u32(R(12) + 8);
                        ctx->ctr = R(12);
                        ctx->lr = 0x8016C6BCu; ppc_call_indirect(ctx, base, ctx->ctr);
                    }
                }
                NV_R(26, R(29));
            } else {
                R(11) = R(1) + 32;
                return;
            }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x8016C6F0: calls __dl__FPv; a 16-byte frame */
static void lib_6c6f0(GM_CTX) {
    I2_FN(0x8016C6F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016C718u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8016C730: calls mEf::levelEffect_c::cleanup; virtual calls; a 32-byte frame */
static void lib_6c730(GM_CTX) {
    I2_FN(0x8016C730u);
    R(3) = GM_HA(D_80377C30);
    R(3) = D_80377C30;
    R(0) = R(3) - 276;
    NV_R(28, gm_u32(R(3) + 4));
    if (CMPU(R(0), R(28)) == 0) {
        NV_R(28, R(0));
    }
    R(3) = GM_HA(D_80377C30);
    NV_R(31, 0);
    R(3) = D_80377C30;
    NV_R(30, R(3) - 276);
    for (;;) {
        if (CMPU(R(28), R(30)) != 0) {
            GM_LOOP();
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            NV_R(29, gm_u32(R(28) + 280));
            R(12) = gm_u32(R(12) + 184);
            ctx->ctr = R(12);
            ctx->lr = 0x8016C798u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(28);
                BL(0x8016C7A8u, hle_cleanup__Q23mEf13levelEffect_cFv);
            }
            gm_set_u8(R(28) + 285, R(31));
            NV_R(28, R(29));
        } else {
            return;
        }
    }
}

/* 0x8016C7E0 mEf::levelEffect_c::isActive: a leaf */
static void lib_mEf_levelEffect_c_isActive(GM_CTX) {
    R(3) = gm_u8(R(3) + 285);
}

/* 0x8016C7F0: calls fn_8016C5C0, fn_8016C730; a 16-byte frame */
static void lib_6c7f0(GM_CTX) {
    I2_FN(0x8016C7F0u);
    BL(0x8016C800u, hle_fn_8016C5C0);
    BL(0x8016C804u, hle_fn_8016C730);
}

/* 0x8016C820: a leaf */
static void lib_6c820(GM_CTX) {

}

/* 0x8016C830: calls fn_802D9570 */
static void lib_6c830(GM_CTX) {
    R(7) = R(3);
    R(0) = R(4);
    R(6) = R(5);
    R(3) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
    R(4) = R(7);
    R(5) = R(0);
    R(7) = 0;
    hle_fn_802D9570(ctx, base);
}

/* 0x8016C850: calls fn_802D9630, GXSetClipMode; a 16-byte frame */
static void lib_6c850(GM_CTX) {
    I2_FN(0x8016C850u);
    R(7) = R(3);
    R(6) = R(5);
    R(0) = R(4);
    R(4) = R(7);
    R(3) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
    R(5) = R(0);
    BL(0x8016C878u, hle_fn_802D9630);
    R(3) = 0;
    BL(0x8016C880u, GXSetClipMode_801C9D60);
}

/* 0x8016C890 mEf::createEffect(name, flags, pos, ang, scale): a one-shot effect - an effect_c built on
 * the stack, created, destroyed again (the particles stay with EGG's manager); its result */
static void lib_mEf_createEffect(GM_CTX) {
    I2_FN(0x8016C890u);
    const gptr sp = gm_frame_sp;
    const gptr eff = sp + 8;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    R(3) = eff;
    BL(0x8016C8C0u, hle___ct__Q23EGG6EffectFv);
    R(4) = R(27);
    R(3) = VT_MEF_EFFECT_C;
    gm_set_u32(eff, R(3));
    R(5) = R(28);
    R(6) = R(29);
    R(7) = R(30);
    R(8) = R(31);
    R(3) = eff;
    BL(0x8016C8E8u, hle_createEffect__Q23mEf8effect_cFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(31, R(3));
    R(3) = eff;
    R(4) = 0;
    BL(0x8016C8F8u, hle___dt__Q23EGG6EffectFv);
    R(11) = sp + EF_TEMP_SAVEGPR;
    R(3) = R(31);
    BL(0x8016C904u, __restore_gpr_entry_802DCDC0);
}

/* 0x8016C920 mEf::effect_c::reset: calls EGG::Effect::reset; virtual calls; a 16-byte frame */
static void lib_mEf_effect_c_reset(GM_CTX) {
    I2_FN(0x8016C920u);
    NV_R(31, R(3));
    BL(0x8016C938u, hle_reset__Q23EGG6EffectFv);
    R(12) = gm_u32(R(31) + 124);
    R(3) = R(31) + 124;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ctx->lr = 0x8016C94Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8016C960 mEf::effect_c::createEffect(name, flags): the running one faded, the name and the flags
 * kept, then EGG::Effect::create (its result) */
static void lib_mEf_effect_c_createEffect(GM_CTX) {
    I2_FN(0x8016C960u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + VT_EF_FADE);
    ctx->ctr = R(12);
    ctx->lr = 0x8016C994u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = R(30);
    R(3) = R(29) + EF_NAME;
    BL(0x8016C9A0u, strcpy_802E1938);
    gm_set_u32(R(29) + EF_FLAGS, R(31));
    R(3) = R(29);
    R(12) = gm_u32(R(29));
    R(12) = gm_u32(R(12) + VT_EF_CREATE);
    ctx->ctr = R(12);
    ctx->lr = 0x8016C9B8u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8016C9E0: calls PSMTXTrans, PSMTXIdentity, mMtx::applyRotationYXZ, PSMTXScale, PSMTXConcat; a
 * 96-byte frame */
static void lib_6c9e0(GM_CTX) {
    I2_FN(0x8016C9E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(7) = R(3);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8016CA30u, PSMTXIdentity_801C04D0);
    } else {
        LFS(1, R(7) + 0);
        R(3) = R(31);
        LFS(2, R(7) + 4);
        LFS(3, R(7) + 8);
        BL(0x8016CA24u, PSMTXTrans_801C0BD0);
    }
    if (CMPS(R(29), 0) != 0) {
        R(0) = gm_u16(R(29) + 4);
        R(3) = R(31);
        gm_set_u16(R(1) + 16, R(0));
        R(4) = R(1) + 8;
        R(5) = R(1) + 12;
        R(6) = R(1) + 16;
        R(0) = gm_u16(R(29) + 2);
        gm_set_u16(R(1) + 12, R(0));
        R(0) = gm_u16(R(29) + 0);
        gm_set_u16(R(1) + 8, R(0));
        BL(0x8016CA64u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    }
    if (CMPS(R(30), 0) != 0) {
        LFS(1, R(30) + 0);
        R(3) = R(1) + 24;
        LFS(2, R(30) + 4);
        LFS(3, R(30) + 8);
        BL(0x8016CA80u, PSMTXScale_801C0C60);
        R(3) = R(31);
        R(5) = R(31);
        R(4) = R(1) + 24;
        BL(0x8016CA90u, hle_PSMTXConcat);
    }
}

/* createEffect then setMtx (the matrix given, or built at sp + 8 from the position, angle and scale by
 * fn_8016C9E0) and update; 0 if the creation failed. ra: the return addresses of the four calls */
static void mef_create_at(GM_CTX, const uint32_t ra[4], int build_mtx) {
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + VT_EF_CREATE_NAMED);
    ctx->ctr = R(12);
    ctx->lr = ra[0]; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    const gptr eff = build_mtx ? R(28) : R(30);
    if (build_mtx) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(6) = R(1) + 8;
        BL(ra[1], hle_fn_8016C9E0);
    }
    R(12) = gm_u32(eff);
    R(3) = eff;
    R(4) = build_mtx ? R(1) + 8 : R(31);
    R(12) = gm_u32(R(12) + VT_EF_SET_MTX);
    ctx->ctr = R(12);
    ctx->lr = ra[2]; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(eff);
    R(3) = eff;
    R(12) = gm_u32(R(12) + VT_EF_UPDATE);
    ctx->ctr = R(12);
    ctx->lr = ra[3]; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8016CAB0 mEf::effect_c::createEffect(name, flags, pos, ang, scale) */
static void lib_mEf_effect_c_createEffect_2(GM_CTX) {
    static const uint32_t ra[4] = { 0x8016CAECu, 0x8016CB10u, 0x8016CB28u, 0x8016CB3Cu };
    I2_FN(0x8016CAB0u);
    NV_R(31, R(8));
    NV_R(30, R(7));
    NV_R(29, R(6));
    NV_R(28, R(3));
    mef_create_at(GM_PASS, ra, 1);
}

/* 0x8016CB60 mEf::effect_c::createEffect(name, flags, mtx) */
static void lib_mEf_effect_c_createEffect_3(GM_CTX) {
    static const uint32_t ra[4] = { 0x8016CB8Cu, 0, 0x8016CBB4u, 0x8016CBC8u };
    I2_FN(0x8016CB60u);
    NV_R(31, R(6));
    NV_R(30, R(3));
    mef_create_at(GM_PASS, ra, 0);
}

/* 0x8016CBF0 mEf::effect_c::vfac: calls __nw__FUlPQ23EGG4Heapi, fn_80296750, fn_80296760; virtual
 * calls; a 48-byte frame */
static void lib_mEf_effect_c_vfac(GM_CTX) {
    I2_FN(0x8016CBF0u);
    NV_R(26, R(4));
    R(4) = gm_u32(D_8042A434);
    NV_R(25, R(3));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    NV_R(30, R(8));
    R(3) = 28;
    R(5) = 4;
    BL(0x8016CC2Cu, hle___nw__FUlPQ23EGG4Heapi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_80329A14);
        R(0) = 0;
        R(4) = VT_80329A14;
        gm_set_u32(R(3) + 8, R(4));
        gm_set_u32(R(3) + 0, R(0));
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 12, R(29));
        gm_set_u32(R(3) + 16, R(30));
        R(3) = R(3) + 20;
        BL(0x8016CC60u, hle_fn_80296750);
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(25) + 0);
        R(3) = R(25);
        R(4) = R(26);
        R(5) = R(27);
        R(12) = gm_u32(R(12) + 164);
        R(6) = R(28);
        ctx->ctr = R(12);
        ctx->lr = 0x8016CC88u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(31), 0) != 0) {
                R(12) = gm_u32(R(31) + 8);
                R(3) = R(31);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                ctx->lr = 0x8016CD1Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            R(3) = 0;
        } else {
            R(3) = R(31) + 20;
            R(4) = R(25) + 116;
            BL(0x8016CC9Cu, hle_fn_80296760);
            R(4) = GM_HA(D_80377C3C);
            R(5) = D_80377C3C;
            R(0) = gm_u32(R(5) + 4);
            if (CMPU(R(5), R(0)) != 0) {
                R(0) = gm_u32(R(4) + 31804);
                gm_set_u32(R(31) + 0, R(0));
                gm_set_u32(R(31) + 4, R(5));
                R(3) = gm_u32(R(4) + 31804);
                gm_set_u32(R(3) + 4, R(31));
                R(3) = gm_u32(R(5) + 8);
                gm_set_u32(R(4) + 31804, R(31));
                R(0) = R(3) + 1;
                gm_set_u32(R(5) + 8, R(0));
            } else {
                gm_set_u32(R(31) + 4, R(5));
                gm_set_u32(R(31) + 0, R(5));
                R(3) = gm_u32(R(5) + 8);
                gm_set_u32(R(5) + 4, R(31));
                R(0) = R(3) + 1;
                gm_set_u32(R(4) + 31804, R(31));
                gm_set_u32(R(5) + 8, R(0));
            }
            R(3) = 1;
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8016CD40 mEf::effect_c::vfa8: calls __nw__FUlPQ23EGG4Heapi, fn_80296750, fn_80296760; virtual
 * calls; a 48-byte frame */
static void lib_mEf_effect_c_vfa8(GM_CTX) {
    I2_FN(0x8016CD40u);
    NV_R(24, R(4));
    R(4) = gm_u32(D_8042A434);
    NV_R(23, R(3));
    NV_R(25, R(5));
    NV_R(26, R(6));
    NV_R(27, R(7));
    NV_R(28, R(8));
    NV_R(29, R(9));
    NV_R(30, R(10));
    R(3) = 28;
    R(5) = 4;
    BL(0x8016CD84u, hle___nw__FUlPQ23EGG4Heapi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_80329A14);
        R(0) = 0;
        R(4) = VT_80329A14;
        gm_set_u32(R(3) + 8, R(4));
        gm_set_u32(R(3) + 0, R(0));
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 12, R(29));
        gm_set_u32(R(3) + 16, R(30));
        R(3) = R(3) + 20;
        BL(0x8016CDB8u, hle_fn_80296750);
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(23) + 0);
        R(3) = R(23);
        R(4) = R(24);
        R(5) = R(25);
        R(12) = gm_u32(R(12) + 160);
        R(6) = R(26);
        R(7) = R(27);
        R(8) = R(28);
        ctx->ctr = R(12);
        ctx->lr = 0x8016CDE8u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(31), 0) != 0) {
                R(12) = gm_u32(R(31) + 8);
                R(3) = R(31);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                ctx->lr = 0x8016CE7Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            R(3) = 0;
        } else {
            R(3) = R(31) + 20;
            R(4) = R(23) + 116;
            BL(0x8016CDFCu, hle_fn_80296760);
            R(4) = GM_HA(D_80377C3C);
            R(5) = D_80377C3C;
            R(0) = gm_u32(R(5) + 4);
            if (CMPU(R(5), R(0)) != 0) {
                R(0) = gm_u32(R(4) + 31804);
                gm_set_u32(R(31) + 0, R(0));
                gm_set_u32(R(31) + 4, R(5));
                R(3) = gm_u32(R(4) + 31804);
                gm_set_u32(R(3) + 4, R(31));
                R(3) = gm_u32(R(5) + 8);
                gm_set_u32(R(4) + 31804, R(31));
                R(0) = R(3) + 1;
                gm_set_u32(R(5) + 8, R(0));
            } else {
                gm_set_u32(R(31) + 4, R(5));
                gm_set_u32(R(31) + 0, R(5));
                R(3) = gm_u32(R(5) + 8);
                gm_set_u32(R(5) + 4, R(31));
                R(0) = R(3) + 1;
                gm_set_u32(R(4) + 31804, R(31));
                gm_set_u32(R(5) + 8, R(0));
            }
            R(3) = 1;
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8016CEA0 mEf::effect_c::follow: calls fn_802967B0, fn_8016C9E0; virtual calls; a 80-byte frame
 * */
static void lib_mEf_effect_c_follow(GM_CTX) {
    I2_FN(0x8016CEA0u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(3) + 116;
    BL(0x8016CED4u, hle_fn_802967B0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(6) = R(1) + 8;
        BL(0x8016CEF8u, hle_fn_8016C9E0);
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(4) = R(1) + 8;
        R(12) = gm_u32(R(12) + 140);
        ctx->ctr = R(12);
        ctx->lr = 0x8016CF10u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 148);
        ctx->ctr = R(12);
        ctx->lr = 0x8016CF24u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8016CF50 mEf::effect_c::follow: calls fn_802967B0; virtual calls; a 16-byte frame */
static void lib_mEf_effect_c_follow_2(GM_CTX) {
    I2_FN(0x8016CF50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 116;
    BL(0x8016CF74u, hle_fn_802967B0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 140);
        ctx->ctr = R(12);
        ctx->lr = 0x8016CF9Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 148);
        ctx->ctr = R(12);
        ctx->lr = 0x8016CFB0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8016CFD0 mEf::effect_c::copyExEffectParam: calls fn_802967B0, fn_802967E0, fn_802DA6F0; a
 * 16-byte frame */
static void lib_mEf_effect_c_copyExEffectParam(GM_CTX) {
    I2_FN(0x8016CFD0u);
    NV_R(31, R(3));
    R(3) = R(3) + 116;
    BL(0x8016CFECu, hle_fn_802967B0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 116;
        BL(0x8016D004u, hle_fn_802967B0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31) + 116;
            BL(0x8016D01Cu, hle_fn_802967E0);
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
                R(3) = R(31) + 116;
                BL(0x8016D060u, hle_fn_802967E0);
                if (CMPS(R(3), 0) != 0) {
                    R(4) = R(31) + 124;
                    BL(0x8016D078u, hle_fn_802DA6F0);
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
    } else {
        R(3) = 0;
    }
}

/* 0x8016D090: calls fn_80228FF0; virtual calls; a 32-byte frame */
static void lib_6d090(GM_CTX) {
    I2_FN(0x8016D090u);
    NV_R(31, R(3) + 56);
    R(3) = R(31);
    NV_R(29, R(4));
    R(4) = 0;
    BL(0x8016D0BCu, hle_fn_80228FF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        for (;;) {
            if (CMPS(R(30), 0) != 0) {
                GM_LOOP();
                R(12) = gm_u32(R(29) + 12);
                R(3) = R(30);
                R(4) = gm_u32(R(29) + 16);
                ctx->ctr = R(12);
                ctx->lr = 0x8016D0E0u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(3) = R(31);
                R(4) = R(30);
                BL(0x8016D0ECu, hle_fn_80228FF0);
                NV_R(30, R(3));
            } else {
                return;
            }
        }
    }
}

/* 0x8016D120: calls fn_802967B0, fn_802967E0, hle_fn_802862C0; a 16-byte frame */
static void lib_6d120(GM_CTX) {
    I2_FN(0x8016D120u);
    NV_R(31, R(3));
    R(3) = R(3) + 20;
    BL(0x8016D13Cu, hle_fn_802967B0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 12);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31) + 20;
            BL(0x8016D158u, hle_fn_802967E0);
            R(4) = GM_HA(FN_8016D090);
            R(5) = R(31);
            R(4) = FN_8016D090;
            R(6) = 1;
            BL(0x8016D16Cu, hle_fn_802862C0);
        }
    }
}

/* 0x8016D180 mEf::levelEffect_c::createEffect(name, flags): a level effect is created once and kept
 * while it is asked for every frame - the same name again only marks it used; a new one goes to the
 * front of mEf's list (or is the only one) */
static void lib_mEf_levelEffect_c_createEffect(GM_CTX) {
    I2_FN(0x8016D180u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + EF_LV_ON);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + EF_NAME;
        BL(0x8016D1B8u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(29) + EF_LV_USED, R(0));
            R(3) = 1;
            return;
        }
        R(3) = R(29);
        BL(0x8016D1D8u, hle_cleanup__Q23mEf13levelEffect_cFv);
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x8016D1E8u, hle_createEffect__Q23mEf8effect_cFPCci);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = GM_HA(MEF_LEVEL_LIST);
    R(4) = MEF_LEVEL_LIST;
    R(0) = gm_u32(R(4) + MLIST_OFF_TAIL);
    R(3) = R(4) - EF_LINK_NEXT;                         /* (the sentinel) */
    if (CMPU(R(3), R(0)) == 0) {                        /* the list was empty */
        gm_set_u32(R(29) + EF_LINK_PREV, R(3));
        gm_set_u32(R(29) + EF_LINK_NEXT, R(3));
        R(3) = gm_u32(R(4) + MLIST_OFF_COUNT);
        gm_set_u32(R(4) + MLIST_OFF_TAIL, R(29));
        R(0) = R(3) + 1;
        gm_set_u32(MEF_LEVEL_LIST, R(29));
        gm_set_u32(R(4) + MLIST_OFF_COUNT, R(0));
    } else {
        R(0) = gm_u32(MEF_LEVEL_LIST);
        gm_set_u32(R(29) + EF_LINK_NEXT, R(0));
        gm_set_u32(R(29) + EF_LINK_PREV, R(3));
        R(3) = gm_u32(MEF_LEVEL_LIST);
        gm_set_u32(R(3) + EF_LINK_PREV, R(29));
        R(3) = gm_u32(R(4) + MLIST_OFF_COUNT);
        gm_set_u32(MEF_LEVEL_LIST, R(29));
        R(0) = R(3) + 1;
        gm_set_u32(R(4) + MLIST_OFF_COUNT, R(0));
    }
    R(0) = 1;
    gm_set_u8(R(29) + EF_LV_ON, R(0));
    R(3) = 1;
    gm_set_u8(R(29) + EF_LV_USED, R(0));
}

/* 0x8016D280 mEf::levelEffect_c::createEffect(name, flags, pos, ang, scale): as effect_c's, through
 * levelEffect_c's createEffect(name, flags) */
static void lib_mEf_levelEffect_c_createEffect_2(GM_CTX) {
    static const uint32_t ra[4] = { 0x8016D2BCu, 0x8016D2E0u, 0x8016D2F8u, 0x8016D30Cu };
    I2_FN(0x8016D280u);
    NV_R(31, R(8));
    NV_R(30, R(7));
    NV_R(29, R(6));
    NV_R(28, R(3));
    mef_create_at(GM_PASS, ra, 1);
}

/* 0x8016D330 mEf::levelEffect_c::createEffect(name, flags, mtx) */
static void lib_mEf_levelEffect_c_createEffect_3(GM_CTX) {
    static const uint32_t ra[4] = { 0x8016D35Cu, 0, 0x8016D384u, 0x8016D398u };
    I2_FN(0x8016D330u);
    NV_R(31, R(6));
    NV_R(30, R(3));
    mef_create_at(GM_PASS, ra, 0);
}

/* 0x8016D3C0: calls fn_80228FF0; virtual calls; a 32-byte frame */
static void lib_6d3c0(GM_CTX) {
    I2_FN(0x8016D3C0u);
    NV_R(31, R(3) + 56);
    R(3) = R(31);
    NV_R(29, R(4));
    R(4) = 0;
    BL(0x8016D3ECu, hle_fn_80228FF0);
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            GM_LOOP();
            R(12) = gm_u32(R(29) + 288);
            R(3) = R(30);
            R(4) = gm_u32(R(29) + 292);
            ctx->ctr = R(12);
            ctx->lr = 0x8016D408u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(3) = R(31);
            R(4) = R(30);
            BL(0x8016D414u, hle_fn_80228FF0);
            NV_R(30, R(3));
        } else {
            return;
        }
    }
}

/* 0x8016D440 mEf::levelEffect_c::update: calls fn_802967B0, fn_802967E0, hle_fn_802862C0,
 * EGG::Effect::update; a 16-byte frame */
static void lib_mEf_levelEffect_c_update(GM_CTX) {
    I2_FN(0x8016D440u);
    NV_R(31, R(3));
    R(3) = R(3) + 116;
    BL(0x8016D45Cu, hle_fn_802967B0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 288);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31) + 116;
            BL(0x8016D478u, hle_fn_802967E0);
            R(4) = GM_HA(FN_8016D3C0);
            R(5) = R(31);
            R(4) = FN_8016D3C0;
            R(6) = 1;
            BL(0x8016D48Cu, hle_fn_802862C0);
        }
    }
    R(3) = R(31);
    BL(0x8016D494u, hle_update__Q23EGG6EffectFv);
}

/* 0x8016D4B0 mEf::levelEffect_c::cleanup: virtual calls; a 16-byte frame */
static void lib_mEf_levelEffect_c_cleanup(GM_CTX) {
    I2_FN(0x8016D4B0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 284);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8016D4E0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = GM_HA(D_80377C30);
        R(4) = gm_u32(R(31) + 276);
        R(3) = D_80377C30;
        R(5) = gm_u32(R(31) + 280);
        R(0) = R(3) - 276;
        if (CMPU(R(0), R(4)) != 0) {
            gm_set_u32(R(4) + 280, R(5));
        } else {
            gm_set_u32(R(3) + 4, R(5));
        }
        R(4) = GM_HA(D_80377C30);
        R(5) = gm_u32(R(31) + 280);
        R(3) = D_80377C30;
        R(0) = R(3) - 276;
        if (CMPU(R(0), R(5)) != 0) {
            R(0) = gm_u32(R(31) + 276);
            gm_set_u32(R(5) + 276, R(0));
        } else {
            R(0) = gm_u32(R(31) + 276);
            gm_set_u32(R(4) + 31792, R(0));
        }
        R(5) = 0;
        R(4) = GM_HA(D_80377C30);
        gm_set_u32(R(31) + 276, R(5));
        R(4) = D_80377C30;
        gm_set_u32(R(31) + 280, R(5));
        R(3) = gm_u32(R(4) + 8);
        R(0) = R(3) - 1;
        gm_set_u32(R(4) + 8, R(0));
        gm_set_u8(R(31) + 284, R(5));
    }
}

/* 0x8016D570 mEf::levelEffect_c::fade: calls EGG::Effect::fade */
static void lib_mEf_levelEffect_c_fade(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 288, R(0));
    gm_set_u32(R(3) + 292, R(0));
    hle_fade__Q23EGG6EffectFv(ctx, base);
}

/* 0x8016D580 mEf::levelEffect_c::kill: calls EGG::Effect::kill */
static void lib_mEf_levelEffect_c_kill(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 288, R(0));
    gm_set_u32(R(3) + 292, R(0));
    hle_kill__Q23EGG6EffectFv(ctx, base);
}

/* 0x8016D590 mEf::levelEffect_c::follow: calls mEf::effect_c::follow; a 16-byte frame */
static void lib_mEf_levelEffect_c_follow(GM_CTX) {
    I2_FN(0x8016D590u);
    NV_R(31, R(3));
    BL(0x8016D5A8u, hle_follow__Q23mEf8effect_cFPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 284, R(0));
        R(3) = 1;
        gm_set_u8(R(31) + 285, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x8016D5E0 mEf::levelEffect_c::follow: calls mEf::effect_c::follow; a 16-byte frame */
static void lib_mEf_levelEffect_c_follow_2(GM_CTX) {
    I2_FN(0x8016D5E0u);
    NV_R(31, R(3));
    BL(0x8016D5F8u, hle_follow__Q23mEf8effect_cFPC6mMtx_c);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 284, R(0));
        R(3) = 1;
        gm_set_u8(R(31) + 285, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x8016D630: a leaf */
static void lib_6d630(GM_CTX) {
    R(3) = 0;
}

/* 0x8016D640: calls strcmp, EGG::Effect::getRootEmitter, fn_80287C10, mEf::levelEffect_c::cleanup,
 * mEf::effect_c::createEffect, fn_8016C9E0; virtual calls; a 96-byte frame */
static void lib_6d640(GM_CTX) {
    I2_FN(0x8016D640u);
    R(0) = gm_u8(R(3) + 284);
    NV_R(30, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, R(6));
    NV_R(28, R(7));
    NV_R(29, R(8));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 4;
        BL(0x8016D680u, hle_strcmp);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x8016D71Cu, hle_cleanup__Q23mEf13levelEffect_cFv);
        } else {
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 184);
            ctx->ctr = R(12);
            ctx->lr = 0x8016D69Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x8016D6ACu, hle_getRootEmitter__Q23EGG6EffectCFv);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 184);
                    if (CMPS(R(0), 0) != 0) {
                        LFS(1, R(30) + 296);
                        LFS(0, F_1_DD0C);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            LFS(0, R(31) + 8);
                            R(5) = R(30) + 300;
                            LFS(1, R(31) + 4);
                            R(8) = R(1) + 8;
                            LFS(2, R(31) + 0);
                            R(6) = 0;
                            STFS(R(1) + 8, 2);
                            R(7) = 0;
                            STFS(R(1) + 12, 1);
                            STFS(R(1) + 16, 0);
                            R(4) = gm_u32(R(3) + 184);
                            BL(0x8016D70Cu, hle_fn_80287C10);
                        }
                        R(3) = 1;
                        R(11) = R(1) + 96;
                        return;
                    }
                }
                R(3) = 0;
                R(11) = R(1) + 96;
                return;
            }
        }
    }
    R(0) = gm_u8(R(30) + 284);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        R(4) = R(26);
        R(5) = R(27);
        BL(0x8016D738u, hle_createEffect__Q23mEf8effect_cFPCci);
        if (CMPS(R(3), 0) != 0) {
            R(5) = GM_HA(D_80377C30);
            R(4) = D_80377C30;
            R(0) = gm_u32(R(4) + 4);
            R(3) = R(4) - 276;
            if (CMPU(R(3), R(0)) != 0) {
                R(0) = gm_u32(R(5) + 31792);
                gm_set_u32(R(30) + 276, R(0));
                gm_set_u32(R(30) + 280, R(3));
                R(3) = gm_u32(R(5) + 31792);
                gm_set_u32(R(3) + 280, R(30));
                R(3) = gm_u32(R(4) + 8);
                gm_set_u32(R(5) + 31792, R(30));
                R(0) = R(3) + 1;
                gm_set_u32(R(4) + 8, R(0));
            } else {
                gm_set_u32(R(30) + 280, R(3));
                gm_set_u32(R(30) + 276, R(3));
                R(3) = gm_u32(R(4) + 8);
                gm_set_u32(R(4) + 4, R(30));
                R(0) = R(3) + 1;
                gm_set_u32(R(5) + 31792, R(30));
                gm_set_u32(R(4) + 8, R(0));
            }
            R(0) = 1;
            gm_set_u8(R(30) + 284, R(0));
        } else {
            R(3) = 0;
            R(11) = R(1) + 96;
            return;
        }
    }
    R(0) = 1;
    gm_set_u8(R(30) + 285, R(0));
    R(3) = R(31);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(1) + 24;
    BL(0x8016D7C8u, hle_fn_8016C9E0);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(4) = R(1) + 24;
    R(12) = gm_u32(R(12) + 140);
    ctx->ctr = R(12);
    ctx->lr = 0x8016D7E0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 148);
    ctx->ctr = R(12);
    ctx->lr = 0x8016D7F4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
    R(11) = R(1) + 96;
}

/* 0x8016D810: a leaf */
static void lib_6d810(GM_CTX) {
    R(3) = 0;
}

/* 0x8016D820: calls mEf::levelEffect_c::update, EGG::Effect::getRootEmitter; a 16-byte frame */
static void lib_6d820(GM_CTX) {
    I2_FN(0x8016D820u);
    NV_R(31, R(3));
    BL(0x8016D838u, hle_update__Q23mEf13levelEffect_cFv);
    LFS(1, R(31) + 296);
    LFS(0, F_1_DD0C);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FS(0, F(1) - F(0));
        STFS(R(31) + 296, 0);
    }
    R(3) = R(31);
    BL(0x8016D85Cu, hle_getRootEmitter__Q23EGG6EffectCFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 184);
        if (CMPS(R(0), 0) != 0) {
            LFS(1, R(31) + 296);
            LFS(0, R(3) + 40);
            FS(0, F(1) + F(0));
            STFS(R(31) + 296, 0);
        }
    }
}

/* 0x8016D8A0: a leaf */
static void lib_6d8a0(GM_CTX) {
    LFS(0, F_0_DD08);
    R(4) = 0;
    R(0) = 128;
    STFS(R(3) + 296, 0);
    gm_set_u16(R(3) + 300, R(4));
    gm_set_u8(R(3) + 302, R(4));
    gm_set_u8(R(3) + 303, R(4));
    gm_set_u8(R(3) + 304, R(4));
    gm_set_u8(R(3) + 305, R(0));
    gm_set_u8(R(3) + 307, R(4));
    gm_set_u8(R(3) + 308, R(4));
    gm_set_u8(R(3) + 309, R(4));
}

/* 0x8016D8E0: calls fn_8016C9E0, fn_802DB6C0, fn_802DB750, fn_802DB8C0, fn_802DB970, fn_802DB710;
 * virtual calls; a 112-byte frame */
static void lib_6d8e0(GM_CTX) {
    I2_FN(0x8016D8E0u);
    R(0) = R(4);
    R(4) = R(6);
    R(6) = R(1) + 56;
    NV_R(31, R(5));
    R(5) = R(7);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 36, R(0));
    R(3) = R(31);
    BL(0x8016D918u, hle_fn_8016C9E0);
    R(4) = R(30);
    R(3) = R(1) + 8;
    BL(0x8016D924u, hle_fn_802DB6C0);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x8016D930u, hle_fn_802DB750);
    R(4) = R(31);
    R(3) = R(1) + 8;
    BL(0x8016D93Cu, hle_fn_802DB8C0);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(4) = R(1) + 56;
    R(12) = gm_u32(R(12) + 140);
    ctx->ctr = R(12);
    ctx->lr = 0x8016D954u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 148);
    ctx->ctr = R(12);
    ctx->lr = 0x8016D968u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(1) + 8;
    BL(0x8016D970u, hle_fn_802DB970);
    R(3) = R(1) + 8;
    R(4) = -1;
    BL(0x8016D97Cu, hle_fn_802DB710);
    R(3) = 1;
}

/* 0x8016D9A0: calls fn_8016F130, fn_802DB6C0, fn_802DB750, fn_802DB8C0, fn_802DB970, fn_802DB710;
 * virtual calls; a 80-byte frame */
static void lib_6d9a0(GM_CTX) {
    I2_FN(0x8016D9A0u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u32(R(3) + 36, R(4));
    R(4) = R(1) + 8;
    R(3) = R(31);
    BL(0x8016D9CCu, hle_fn_8016F130);
    R(4) = R(30);
    R(3) = R(1) + 20;
    BL(0x8016D9D8u, hle_fn_802DB6C0);
    R(3) = R(1) + 20;
    R(4) = 0;
    BL(0x8016D9E4u, hle_fn_802DB750);
    R(3) = R(1) + 20;
    R(4) = R(1) + 8;
    BL(0x8016D9F0u, hle_fn_802DB8C0);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(12) + 140);
    ctx->ctr = R(12);
    ctx->lr = 0x8016DA08u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 148);
    ctx->ctr = R(12);
    ctx->lr = 0x8016DA1Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(1) + 20;
    BL(0x8016DA24u, hle_fn_802DB970);
    R(3) = R(1) + 20;
    R(4) = -1;
    BL(0x8016DA30u, hle_fn_802DB710);
    R(3) = 1;
}

/* 0x8016DA50: calls strcpy */
static void lib_6da50(GM_CTX) {
    R(3) = R(3) + 4;
    strcpy_802E1938(ctx, base);
}

/* 0x8016DA60: calls fn_80296750 */
static void lib_6da60(GM_CTX) {
    R(8) = GM_HA(D_80377C30);
    R(5) = GM_HA(D_80377C3C);
    R(4) = D_80377C3C;
    R(0) = 0;
    R(7) = D_80377C30;
    gm_set_u32(R(4) + 4, R(4));
    R(6) = R(7) - 276;
    R(3) = D_8042A438;
    gm_set_u32(R(7) + 4, R(6));
    gm_set_u32(D_80377C30, R(6));
    gm_set_u32(R(7) + 8, R(0));
    gm_set_u32(D_80377C3C, R(4));
    gm_set_u32(R(4) + 8, R(0));
    hle_fn_80296750(ctx, base);
}

/* ================================================================== m_fader_base.cpp */

/* 0x8016DCA0: calls __dl__FPv; a 16-byte frame */
static void lib_6dca0(GM_CTX) {
    I2_FN(0x8016DCA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016DCC8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* ================================================================== m_heap.cpp */

/* 0x8016E8E0: calls EGG::UnitHeap::calcHeapSize */
static void lib_6e8e0(GM_CTX) {
    hle_calcHeapSize__Q23EGG8UnitHeapFUlUll(ctx, base);
}

/* 0x8016E9F0: calls fn_8016E8F0; a 32-byte frame */
static void lib_6e9f0(GM_CTX) {
    I2_FN(0x8016E9F0u);
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    R(6) = R(5);
    R(0) = 0;
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(3), 0x2u) <= 0) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(5) = GM_HA(D_802F5A40);
        NV_R(29, rotl32(R(3), 2) & 0xFFFFFFFCu);
        R(5) = D_802F5A40;
        NV_R(30, GM_HA(M_HEAP_GAME_HEAPS));
        R(5) = gm_u32(R(5) + R(29));
        R(3) = R(4);
        R(4) = R(6);
        NV_R(31, M_HEAP_GAME_HEAPS);
        BL(0x8016EA60u, hle_fn_8016E8F0);
        R(0) = gm_u8(D_80429490);
        gm_set_u32(R(31) + R(29), R(3));
        if (CMPS(R(28), R(0)) == 0) {
            R(0) = gm_u32(R(31) + R(29));
            gm_set_u32(R(30) + 31816, R(0));
        }
        R(3) = gm_u32(R(31) + R(29));
    } else {
        R(3) = 0;
    }
}

/* ================================================================== m_mtx.cpp */

/* 0x8016EFD0 mMtx::applyRotationZYX: calls mMtx::applyRotationZ, mMtx::applyRotationY,
 * mMtx::applyRotationX; a 48-byte frame */
static void lib_mMtx_applyRotationZYX(GM_CTX) {
    I2_FN(0x8016EFD0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = R(1) + 16;
    NV_R(29, R(3));
    R(0) = gm_u16(R(6) + 0);
    gm_set_u16(R(1) + 16, R(0));
    BL(0x8016F004u, hle_applyRotationZ__4mMtxFPs);
    R(0) = gm_u16(R(31) + 0);
    R(3) = R(29);
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x8016F018u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(30) + 0);
    R(3) = R(29);
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x8016F02Cu, hle_applyRotationX__4mMtxFPs);
}

/* 0x8016F050: calls nw4r::math::FrSqrt, fn_801611C0; a 32-byte frame */
static void lib_6f050(GM_CTX) {
    I2_FN(0x8016F050u);
    LFS(0, R(3) + 40);
    FS(0, F(0) * F(0));
    LFS(2, F_0_DD28);
    LFS(31, R(3) + 8);
    NV_R(31, R(4));
    FS(31, F(31) * F(31));
    NV_R(30, R(3));
    FS(31, F(31) + F(0));
    cr_fcmp(ctx, 0, F(31), F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        ctx->f[1].u = ctx->f[31].u;
        BL(0x8016F0A4u, hle_FrSqrt__Q24nw4r4mathFf);
        FS(2, F(31) * F(1));
    }
    LFS(0, R(30) + 24);
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
    BL(0x8016F0B4u, hle_fn_801611C0);
    R(0) = (uint32_t)(int16_t)R(3);
    gm_set_u16(R(31) + 0, R(3));
    if (CMPS(R(0), 16384) != 0) {
        if (CMPS(R(0), -16384) != 0) {
            LFS(1, R(30) + 8);
            LFS(2, R(30) + 40);
            BL(0x8016F0F8u, hle_fn_801611C0);
            gm_set_u16(R(31) + 2, R(3));
            LFS(1, R(30) + 16);
            LFS(2, R(30) + 20);
            BL(0x8016F108u, hle_fn_801611C0);
            gm_set_u16(R(31) + 4, R(3));
            return;
        }
    }
    LFS(0, R(30) + 32);
    R(0) = 0;
    gm_set_u16(R(31) + 4, R(0));
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(2, R(30) + 0);
    BL(0x8016F0E4u, hle_fn_801611C0);
    gm_set_u16(R(31) + 2, R(3));
}

/* 0x8016F150 mMtx::zero: a leaf */
static void lib_mMtx_zero(GM_CTX) {
    LFS(0, F_0_DD28);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 0);
    STFS(R(3) + 16, 0);
    STFS(R(3) + 20, 0);
    STFS(R(3) + 24, 0);
    STFS(R(3) + 28, 0);
    STFS(R(3) + 32, 0);
    STFS(R(3) + 36, 0);
    STFS(R(3) + 40, 0);
    STFS(R(3) + 44, 0);
}

/* ================================================================== (no unit name: by address) */

/* 0x8016F1F0 mPad::create: calls fn_8016F550, mPad::beginPad, mPad::endPad; a 16-byte frame */
static void lib_mPad_create(GM_CTX) {
    I2_FN(0x8016F1F0u);
    R(0) = gm_u32(D_8042AE70);
    gm_set_u32(D_8042A460, R(0));
    BL(0x8016F208u, hle_fn_8016F550);
    BL(0x8016F20Cu, hle_beginPad__4mPadFv);
    BL(0x8016F210u, hle_endPad__4mPadFv);
}

/* 0x8016F220 mPad::beginPad: calls fn_802BD370, fn_8016F5D0, hle_fn_802BC6E0, fn_802BC800, fn_8016F500;
 * virtual calls; a 80-byte frame */
static void lib_mPad_beginPad(GM_CTX) {
    I2_FN(0x8016F220u);
    R(4) = gm_u32(D_8042A470);
    R(3) = gm_u32(D_8042A460);
    R(0) = R(4) + 1;
    gm_set_u32(D_8042A470, R(0));
    R(12) = gm_u32(R(3) + 16);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    ctx->lr = 0x8016F25Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    NV_R(28, GM_HA(M_PAD_G_CORE));
    NV_R(27, GM_HA(D_80377CA8));
    LFS(31, F_0_DD30);
    NV_R(28, M_PAD_G_CORE);
    NV_R(27, D_80377CA8);
    NV_R(25, 0);
    NV_R(26, D_8042A46C);
    NV_R(30, 1);
    NV_R(31, 0);
    for (;;) {
        do {
            R(3) = gm_u32(D_8042A460);
            R(4) = R(25);
            BL(0x8016F28Cu, hle_fn_802BD370);
            gm_set_u32(R(28) + 0, R(3));
            NV_R(29, R(3));
            R(0) = gm_u8(R(3) + 2844);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(26) + 0);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(3) + 24;
                    BL(0x8016F360u, hle_fn_802BC6E0);
                    R(3) = R(29);
                    BL(0x8016F368u, hle_fn_802BC800);
                    STFS(R(27) + 0, 31);
                    R(3) = R(25);
                    STFS(R(27) + 4, 31);
                    STFS(R(27) + 16, 31);
                    STFS(R(27) + 20, 31);
                    STFS(R(27) + 8, 31);
                    STFS(R(27) + 12, 31);
                    BL(0x8016F388u, hle_fn_8016F500);
                    gm_set_u8(R(26) + 0, R(31));
                }
            } else {
                LFS(2, R(3) + 112);
                LFS(1, R(27) + 4);
                LFS(3, R(3) + 108);
                LFS(0, R(27) + 0);
                FS(4, F(2) - F(1));
                R(0) = gm_u8(R(26) + 0);
                STFS(R(27) + 0, 3);
                FS(5, F(3) - F(0));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                STFS(R(27) + 4, 2);
                LFS(0, R(27) + 8);
                LFS(1, R(27) + 12);
                FS(6, F(5) - F(0));
                STFS(R(1) + 24, 3);
                FS(0, F(4) - F(1));
                STFS(R(27) + 16, 6);
                STFS(R(27) + 20, 0);
                STFS(R(27) + 8, 5);
                STFS(R(1) + 28, 2);
                STFS(R(1) + 16, 5);
                STFS(R(1) + 20, 4);
                STFS(R(1) + 8, 6);
                STFS(R(1) + 12, 0);
                STFS(R(27) + 12, 4);
                if (CR_BIT(ctx, 2)) {
                    gm_set_u8(R(26) + 0, R(30));
                }
                R(0) = gm_u32(D_8042A478);
                if (CMPS(R(0), 0) != 0) {
                    if (CMPU(R(0), 0x1u) != 0) {
                        R(3) = gm_u32(D_8042A47C);
                        if (CMPU(R(3), R(25)) != 0) {
                            if (CMPU(R(0), 0x3u) > 0) {
                                break;
                            } else {
                                R(3) = R(3) & 0x1u;
                                R(0) = R(25) & 0x1u;
                                if (CMPU(R(3), R(0)) != 0) {
                                    break;
                                }
                            }
                        }
                    }
                    R(3) = R(25);
                    BL(0x8016F348u, hle_fn_8016F5D0);
                }
            }
        } while (0);
        NV_R(25, R(25) + 1);
        NV_R(27, R(27) + 24);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(26, R(26) + 1);
        NV_R(28, R(28) + 4);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            break;
        }
    }
    R(4) = gm_u32(D_8042A478);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(D_8042A47C);
        R(0) = R(3) + 1;
        gm_set_u32(D_8042A47C, R(0));
        if (CMPU(R(0), R(4)) > 0) {
            R(0) = 0;
            gm_set_u32(D_8042A47C, R(0));
        }
    }
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(3) = GM_HA(M_PAD_G_CORE);
    R(3) = M_PAD_G_CORE;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    gm_set_u32(M_PAD_G_CURRENT_CORE, R(0));
    R(11) = R(1) + 64;
}

/* 0x8016F410 mPad::endPad: virtual calls */
static void lib_mPad_endPad(GM_CTX) {
    R(3) = gm_u32(D_8042A460);
    R(12) = gm_u32(R(3) + 16);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8016F430: a leaf */
static void lib_6f430(GM_CTX) {
    R(5) = R(3);
    R(4) = GM_HA(M_PAD_G_CORE);
    R(3) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = M_PAD_G_CORE;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(ACTIVE_WIIMOTE_ID, R(5));
    gm_set_u32(M_PAD_G_CURRENT_CORE, R(0));
}

/* 0x8016F460: a leaf */
static void lib_6f460(GM_CTX) {
    R(4) = D_8042A474;
    R(0) = gm_u8(R(4) + R(3));
    if (CMPS(R(0), 0) == 0) {
        R(3) = -1;
    } else {
        R(0) = (int32_t)R(3) * 24;
        R(3) = GM_HA(D_80377D08);
        R(3) = D_80377D08;
        R(3) = R(3) + R(0);
        R(3) = gm_u8(R(3) + 20);
    }
}

/* 0x8016F490: a leaf */
static void lib_6f490(GM_CTX) {
    R(8) = (int32_t)R(3) * 24;
    R(7) = GM_HA(D_80377D08);
    R(0) = gm_u32(R(4) + 0);
    R(5) = D_8042A474;
    R(7) = D_80377D08;
    R(6) = gm_u32(R(4) + 4);
    gm_set_u32(R(7) + R(8), R(0));
    R(8) = R(7) + R(8);
    R(0) = 1;
    R(7) = gm_u32(R(4) + 8);
    gm_set_u32(R(8) + 4, R(6));
    R(6) = gm_u32(R(4) + 12);
    gm_set_u32(R(8) + 8, R(7));
    R(7) = gm_u32(R(4) + 16);
    gm_set_u32(R(8) + 12, R(6));
    R(6) = gm_u8(R(4) + 20);
    gm_set_u32(R(8) + 16, R(7));
    R(7) = gm_u8(R(4) + 21);
    gm_set_u8(R(8) + 20, R(6));
    R(6) = gm_u8(R(4) + 22);
    gm_set_u8(R(8) + 21, R(7));
    R(4) = gm_u8(R(4) + 23);
    gm_set_u8(R(8) + 22, R(6));
    gm_set_u8(R(8) + 23, R(4));
    gm_set_u8(R(5) + R(3), R(0));
}

/* 0x8016F500: a leaf */
static void lib_6f500(GM_CTX) {
    R(5) = (int32_t)R(3) * 24;
    R(4) = GM_HA(D_80377D08);
    R(0) = 0;
    R(4) = D_80377D08;
    gm_set_u32(R(4) + R(5), R(0));
    R(4) = R(4) + R(5);
    R(5) = D_8042A474;
    gm_set_u32(R(4) + 4, R(0));
    gm_set_u32(R(4) + 8, R(0));
    gm_set_u32(R(4) + 12, R(0));
    gm_set_u32(R(4) + 16, R(0));
    gm_set_u8(R(4) + 20, R(0));
    gm_set_u8(R(4) + 21, R(0));
    gm_set_u8(R(4) + 22, R(0));
    gm_set_u8(R(5) + R(3), R(0));
    gm_set_u8(R(4) + 23, R(0));
}

/* 0x8016F550: calls fn_8016F500; a 16-byte frame */
static void lib_6f550(GM_CTX) {
    I2_FN(0x8016F550u);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x8016F56Cu, hle_fn_8016F500);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) < 0) {
            GM_LOOP();
        } else {
            return;
        }
    }
}

/* 0x8016F590: calls fn_8016F490, fn_8016F500 */
static void lib_6f590(GM_CTX) {
    R(0) = gm_u32(D_8042A478);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(4), 0) == 0) {
            R(0) = (int32_t)R(3) * 24;
            R(4) = GM_HA(D_80377D68);
            R(4) = D_80377D68;
            R(4) = R(4) + R(0);
            hle_fn_8016F490(ctx, base);
        } else {
            if (CMPS(R(4), -1) == 0) {
                hle_fn_8016F500(ctx, base);
            }
        }
    }
}

/* 0x8016F5D0: calls fn_801E12C0, fn_8016F500; a 16-byte frame */
static void lib_6f5d0(GM_CTX) {
    I2_FN(0x8016F5D0u);
    R(4) = GM_HA(D_80377D68);
    R(5) = GM_HA(FN_8016F590);
    R(0) = (int32_t)R(3) * 24;
    R(4) = D_80377D68;
    R(5) = FN_8016F590;
    R(4) = R(4) + R(0);
    NV_R(30, R(3));
    BL(0x8016F604u, fn_801E12C0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x8016F618u, hle_fn_8016F500);
    }
    R(3) = R(31);
}

/* 0x8016F640 _Z8WpadShiti: calls fn_8016F550 */
static void lib__Z8WpadShiti(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(D_8042A478, R(3));
    if (CR_BIT(ctx, 2)) {
        hle_fn_8016F550(ctx, base);
    }
}

/* 0x8016F660: a leaf */
static void lib_6f660(GM_CTX) {
    R(3) = gm_u32(D_8042A478);
}

/* 0x8016F670: calls __construct_array, __register_global_object; a 16-byte frame */
static void lib_6f670(GM_CTX) {
    I2_FN(0x8016F670u);
    R(3) = GM_HA(D_80377CA8);
    R(4) = GM_HA(FN_8016F6D0);
    R(5) = GM_HA(FN_8016F6E0);
    R(6) = 24;
    R(3) = D_80377CA8;
    R(4) = FN_8016F6D0;
    R(5) = FN_8016F6E0;
    R(7) = 4;
    BL(0x8016F6A0u, __construct_array_802DC9A0);
    R(4) = GM_HA(FN_8016F720);
    R(5) = GM_HA(D_80377C98);
    R(4) = FN_8016F720;
    R(3) = 0;
    R(5) = D_80377C98;
    BL(0x8016F6B8u, __register_global_object_802DC780);
}

/* 0x8016F6D0: a leaf */
static void lib_6f6d0(GM_CTX) {

}

/* 0x8016F6E0: calls __dl__FPv; a 16-byte frame */
static void lib_6f6e0(GM_CTX) {
    I2_FN(0x8016F6E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016F708u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8016F720: calls __destroy_arr */
static void lib_6f720(GM_CTX) {
    R(3) = GM_HA(D_80377CA8);
    R(4) = GM_HA(FN_8016F6E0);
    R(3) = D_80377CA8;
    R(5) = 24;
    R(4) = FN_8016F6E0;
    R(6) = 4;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x8016F740: calls fn_80228DD0; a 16-byte frame */
static void lib_6f740(GM_CTX) {
    I2_FN(0x8016F740u);
    R(4) = 20;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u8(R(3) + 20, R(0));
    gm_set_u32(R(3) + 0, R(0));
    R(3) = R(3) + 8;
    BL(0x8016F770u, hle_fn_80228DD0);
    R(3) = R(31);
}

/* 0x8016F790: calls __dl__FPv; a 16-byte frame */
static void lib_6f790(GM_CTX) {
    I2_FN(0x8016F790u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016F7B8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8016F7D0: calls fn_8016FE90, fn_8016F830, fn_80228DD0; a 16-byte frame */
static void lib_6f7d0(GM_CTX) {
    I2_FN(0x8016F7D0u);
    NV_R(31, R(6));
    NV_R(30, R(3));
    BL(0x8016F7F0u, hle_fn_8016FE90);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8016F7FCu, hle_fn_8016F830);
    R(3) = R(30) + 8;
    R(4) = 20;
    BL(0x8016F808u, hle_fn_80228DD0);
    R(0) = 1;
    gm_set_u8(R(30) + 20, R(0));
    gm_set_u8(R(30) + 21, R(0));
}

/* 0x8016F830: a leaf */
static void lib_6f830(GM_CTX) {
    gm_set_u32(R(3) + 4, R(4));
}

/* 0x8016F840: a leaf */
static void lib_6f840(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
}

/* 0x8016F850: a leaf */
static void lib_6f850(GM_CTX) {
    gm_set_u8(R(3) + 20, R(4));
}

/* 0x8016F860: a leaf */
static void lib_6f860(GM_CTX) {
    R(3) = gm_u8(R(3) + 20);
}

/* 0x8016F870: calls fn_801D4860, fn_801D49A0, MEMAllocFromExpHeapEx, memset, vsnprintf,
 * fn_8016FD30, fn_801D4710; a 80-byte frame */
static void lib_6f870(GM_CTX) {
    I2_FN(0x8016F870u);
    R(0) = gm_u8(R(3) + 21);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(29, gm_u32(R(1) + 88));
    NV_R(21, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(22, R(4));
    NV_R(23, R(5));
    NV_R(24, R(6));
    NV_R(25, R(7));
    NV_R(26, R(8));
    NV_R(27, R(9));
    NV_R(28, R(10));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(9), 1);
        NV_R(31, 4);
        if (CR_BIT(ctx, 2)) {
            NV_R(31, -4);
        }
        R(3) = gm_u32(R(3) + 0);
        R(4) = 4;
        BL(0x8016F8D8u, fn_801D4860);
        R(0) = R(3) - 36;
        R(3) = gm_u32(R(21) + 0);
        NV_R(30, rotl32(R(0), 31) & 0x7FFFFFFFu);
        R(4) = 0;
        BL(0x8016F8ECu, fn_801D49A0);
        R(3) = gm_u32(R(21) + 0);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x8016F8FCu, MEMAllocFromExpHeapEx_801D4460);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(30);
            R(4) = 0;
            BL(0x8016F914u, memset_800046B4);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = R(28);
            R(6) = R(29);
            BL(0x8016F928u, vsnprintf_802E15DC);
            ctx->f[1].u = ctx->f[31].u;
            gm_set_u32(R(1) + 8, R(3));
            R(3) = R(21);
            R(4) = R(22);
            R(5) = R(23);
            R(6) = R(24);
            R(7) = R(25);
            R(8) = R(26);
            R(9) = R(27);
            R(10) = R(31);
            BL(0x8016F954u, hle_fn_8016FD30);
            R(3) = gm_u32(R(21) + 0);
            R(4) = R(31);
            BL(0x8016F960u, fn_801D4710);
        }
    }
    R(11) = R(1) + 72;
    BL(0x8016F96Cu, __restore_gpr_entry_802DCDA8);
}

/* 0x8016F980: calls fn_80228FF0, fn_8016FE40, fn_80228DD0; a 32-byte frame */
static void lib_6f980(GM_CTX) {
    I2_FN(0x8016F980u);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0;
        R(3) = R(3) + 8;
        BL(0x8016F9B4u, hle_fn_80228FF0);
        NV_R(30, R(3));
        for (;;) {
            if (CMPS(R(30), 0) != 0) {
                GM_LOOP();
                R(4) = R(30);
                R(3) = R(29) + 8;
                BL(0x8016F9C8u, hle_fn_80228FF0);
                NV_R(31, R(3));
                R(3) = R(29);
                R(4) = R(30);
                BL(0x8016F9D8u, hle_fn_8016FE40);
                NV_R(30, R(31));
            } else {
                break;
            }
        }
    }
    R(3) = R(29) + 8;
    R(4) = 20;
    BL(0x8016F9F0u, hle_fn_80228DD0);
}

/* 0x8016FA10: calls hle_fn_8022DDE0, hle_fn_8022DE40, hle_fn_8022D5C0, fn_80228FF0, fn_8022D3C0, fn_8022D9A0,
 * fn_8022C9C0, hle_fn_8022EED0, fn_8016FE40; a 208-byte frame */
static void lib_6fa10(GM_CTX) {
    I2_FN(0x8016FA10u);
    R(0) = 0x43300000u;
    NV_R(30, R(3));
    R(3) = R(1) + 16;
    gm_set_u32(R(1) + 120, R(0));
    gm_set_u32(R(1) + 128, R(0));
    BL(0x8016FA58u, hle_fn_8022DDE0);
    R(0) = gm_u8(R(30) + 21);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + 4);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u32(R(1) + 88, R(0));
            R(3) = R(1) + 16;
            R(4) = 0;
            R(5) = 0;
            BL(0x8016FA94u, hle_fn_8022D5C0);
            R(3) = R(30) + 8;
            R(4) = 0;
            BL(0x8016FAA0u, hle_fn_80228FF0);
            LFS(29, F_0_8);
            NV_R(31, R(3));
            LFS(30, F_0_1);
            { uint32_t ea_ = STR_8042DD40; ctx->f[31].u = ld64(base, ea_); }
            for (;;) {
                if (CMPS(R(31), 0) != 0) {
                    GM_LOOP();
                    R(0) = gm_u8(R(30) + 20);
                    if (CMPS(R(0), 0) != 0) {
                        LFS(1, R(31) + 16);
                        R(3) = R(1) + 16;
                        BL(0x8016FACCu, hle_fn_8022D3C0);
                        R(4) = gm_u8(R(31) + 28);
                        R(3) = R(1) + 16;
                        R(0) = (uint32_t)-(int32_t)R(4);
                        R(0) = R(0) |R(4);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        gm_set_u8(R(1) + 83, R(0));
                        LFS(0, R(31) + 16);
                        FS(0, F(29) * F(0));
                        STFS(R(1) + 84, 0);
                        R(0) = gm_u32(R(31) + 12);
                        gm_set_u32(R(1) + 12, R(0));
                        R(6) = gm_u8(R(1) + 12);
                        R(5) = gm_u8(R(1) + 13);
                        R(4) = gm_u8(R(1) + 14);
                        R(0) = gm_u8(R(1) + 15);
                        gm_set_u8(R(1) + 40, R(6));
                        gm_set_u8(R(1) + 41, R(5));
                        gm_set_u8(R(1) + 42, R(4));
                        gm_set_u8(R(1) + 43, R(0));
                        BL(0x8016FB1Cu, hle_fn_8022D9A0);
                        R(3) = R(1) + 16;
                        BL(0x8016FB24u, hle_fn_8022C9C0);
                        R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 2);
                        R(3) = R(1) + 16;
                        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 0);
                        R(4) = R(31) + 29;
                        R(5) = R(5) ^ 0x80000000u;
                        gm_set_u32(R(1) + 124, R(5));
                        R(0) = R(0) ^ 0x80000000u;
                        LFS(0, R(31) + 16);
                        { uint32_t ea_ = (R(1) + 120); ctx->f[1].u = ld64(base, ea_); }
                        gm_set_u32(R(1) + 132, R(0));
                        FS(2, F(30) * F(0));
                        FS(1, F(1) - F(31));
                        { uint32_t ea_ = (R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(31));
                        FS(1, F(1) + F(2));
                        FS(0, F(0) + F(2));
                        STFS(R(1) + 64, 1);
                        STFS(R(1) + 60, 0);
                        R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 6);
                        BL(0x8016FB74u, hle_fn_8022EED0);
                        R(0) = gm_u32(R(31) + 8);
                        R(3) = R(1) + 16;
                        gm_set_u32(R(1) + 8, R(0));
                        R(6) = gm_u8(R(1) + 8);
                        R(5) = gm_u8(R(1) + 9);
                        R(4) = gm_u8(R(1) + 10);
                        R(0) = gm_u8(R(1) + 11);
                        gm_set_u8(R(1) + 40, R(6));
                        gm_set_u8(R(1) + 41, R(5));
                        gm_set_u8(R(1) + 42, R(4));
                        gm_set_u8(R(1) + 43, R(0));
                        BL(0x8016FBA4u, hle_fn_8022D9A0);
                        R(3) = R(1) + 16;
                        BL(0x8016FBACu, hle_fn_8022C9C0);
                        R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 2);
                        R(3) = R(1) + 16;
                        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 0);
                        R(4) = R(31) + 29;
                        R(5) = R(5) ^ 0x80000000u;
                        gm_set_u32(R(1) + 124, R(5));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(R(1) + 132, R(0));
                        { uint32_t ea_ = (R(1) + 120); ctx->f[1].u = ld64(base, ea_); }
                        { uint32_t ea_ = (R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                        FS(1, F(1) - F(31));
                        FS(0, F(0) - F(31));
                        STFS(R(1) + 64, 1);
                        STFS(R(1) + 60, 0);
                        R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 6);
                        BL(0x8016FBECu, hle_fn_8022EED0);
                    }
                    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 4);
                    R(4) = R(31);
                    R(3) = R(30) + 8;
                    R(0) = R(5) - 1;
                    gm_set_u16(R(31) + 4, R(0));
                    BL(0x8016FC04u, hle_fn_80228FF0);
                    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 4);
                    NV_R(29, R(3));
                    if (CMPS(R(0), 0) <= 0) {
                        R(3) = R(30);
                        R(4) = R(31);
                        BL(0x8016FC20u, hle_fn_8016FE40);
                    }
                    NV_R(31, R(29));
                } else {
                    break;
                }
            }
            R(3) = R(1) + 16;
            R(4) = -1;
            BL(0x8016FC38u, hle_fn_8022DE40);
            return;
        }
    }
    R(3) = R(1) + 16;
    R(4) = -1;
    BL(0x8016FA7Cu, hle_fn_8022DE40);
}

/* 0x8016FC70: calls C_MTXOrtho, GXSetProjection, PSMTXIdentity, GXLoadPosMtxImm, GXSetCurrentMtx,
 * fn_8016FA10; a 128-byte frame */
static void lib_6fc70(GM_CTX) {
    I2_FN(0x8016FC70u);
    R(10) = 0x43300000u;
    R(9) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 104, R(10));
    R(4) = R(4) + R(6);
    R(8) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = STR_8042DD40; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 108, R(9));
    R(4) = R(4) ^ 0x80000000u;
    LFS(5, F_0_DD48);
    { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
    R(0) = R(5) + R(7);
    FS(3, F(0) - F(2));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 108, R(4));
    LFS(6, F_1_DD4C);
    { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 112, R(10));
    FS(4, F(0) - F(2));
    gm_set_u32(R(1) + 116, R(8));
    { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
    NV_R(31, R(3));
    FS(1, F(0) - F(2));
    R(3) = R(1) + 56;
    gm_set_u32(R(1) + 116, R(0));
    { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(0) - F(2));
    BL(0x8016FCECu, C_MTXOrtho_801C1350);
    R(3) = R(1) + 56;
    R(4) = 1;
    BL(0x8016FCF8u, hle_GXSetProjection);
    R(3) = R(1) + 8;
    BL(0x8016FD00u, PSMTXIdentity_801C04D0);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x8016FD0Cu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8016FD14u, GXSetCurrentMtx_801C9A60);
    R(3) = R(31);
    BL(0x8016FD1Cu, hle_fn_8016FA10);
}

/* 0x8016FD30: calls fn_801D49A0, MEMAllocFromExpHeapEx, memset, memcpy, fn_80228DF0; a 64-byte
 * frame */
static void lib_6fd30(GM_CTX) {
    I2_FN(0x8016FD30u);
    NV_R(29, gm_u32(R(1) + 72));
    ctx->f[31].u = ctx->f[1].u;
    cr_cmp_s(ctx, 0, (int32_t)R(9), 1);
    NV_R(21, R(3));
    NV_R(22, R(4));
    NV_R(23, R(5));
    NV_R(24, R(6));
    NV_R(25, R(7));
    NV_R(26, R(8));
    NV_R(27, R(9));
    NV_R(28, R(10));
    NV_R(30, R(29) + 32);
    NV_R(31, -4);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 4);
    }
    R(3) = gm_u32(R(3) + 0);
    R(4) = 0;
    BL(0x8016FD90u, fn_801D49A0);
    R(3) = gm_u32(R(21) + 0);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x8016FDA0u, MEMAllocFromExpHeapEx_801D4460);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u16(R(3) + 0, R(22));
        R(5) = R(29);
        R(4) = 0;
        gm_set_u16(R(3) + 2, R(23));
        gm_set_u16(R(3) + 4, R(27));
        gm_set_u16(R(3) + 6, R(29));
        gm_set_u32(R(3) + 8, R(24));
        gm_set_u32(R(3) + 12, R(25));
        STFS(R(3) + 16, 31);
        gm_set_u8(R(3) + 28, R(26));
        R(3) = R(3) + 29;
        BL(0x8016FDDCu, memset_800046B4);
        R(4) = R(28);
        R(5) = R(29);
        R(3) = R(30) + 29;
        BL(0x8016FDECu, hle_memcpy);
        R(4) = R(30);
        R(3) = R(21) + 8;
        BL(0x8016FDF8u, hle_fn_80228DF0);
    }
    R(11) = R(1) + 56;
    BL(0x8016FE04u, __restore_gpr_entry_802DCDA8);
}

/* 0x8016FE20: calls fn_80228FF0 */
static void lib_6fe20(GM_CTX) {
    R(4) = 0;
    R(3) = R(3) + 8;
    hle_fn_80228FF0(ctx, base);
}

/* 0x8016FE30: calls fn_80228FF0 */
static void lib_6fe30(GM_CTX) {
    R(3) = R(3) + 8;
    hle_fn_80228FF0(ctx, base);
}

/* 0x8016FE40: calls fn_80228F80, fn_801D4710; a 16-byte frame */
static void lib_6fe40(GM_CTX) {
    I2_FN(0x8016FE40u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 8;
    BL(0x8016FE64u, hle_fn_80228F80);
    R(3) = gm_u32(R(30) + 0);
    R(4) = R(31);
    BL(0x8016FE70u, fn_801D4710);
}

/* 0x8016FE90: calls fn_801D4380; a 16-byte frame */
static void lib_6fe90(GM_CTX) {
    I2_FN(0x8016FE90u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = R(5);
    R(5) = 0;
    BL(0x8016FEB4u, fn_801D4380);
    gm_set_u32(R(31) + 0, R(3));
}

/* 0x8016FED0: calls fn_80228DD0; a 16-byte frame */
static void lib_6fed0(GM_CTX) {
    I2_FN(0x8016FED0u);
    R(4) = 20;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u8(R(3) + 20, R(0));
    gm_set_u32(R(3) + 0, R(0));
    R(3) = R(3) + 8;
    BL(0x8016FF00u, hle_fn_80228DD0);
    R(3) = R(31);
}

/* 0x8016FF20: calls __dl__FPv; a 16-byte frame */
static void lib_6ff20(GM_CTX) {
    I2_FN(0x8016FF20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8016FF48u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8016FF60: calls fn_80170630, fn_8016FFC0, fn_80228DD0; a 16-byte frame */
static void lib_6ff60(GM_CTX) {
    I2_FN(0x8016FF60u);
    NV_R(31, R(6));
    NV_R(30, R(3));
    BL(0x8016FF80u, hle_fn_80170630);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8016FF8Cu, hle_fn_8016FFC0);
    R(3) = R(30) + 8;
    R(4) = 20;
    BL(0x8016FF98u, hle_fn_80228DD0);
    R(0) = 1;
    gm_set_u8(R(30) + 20, R(0));
    gm_set_u8(R(30) + 21, R(0));
}

/* 0x8016FFC0: a leaf */
static void lib_6ffc0(GM_CTX) {
    gm_set_u32(R(3) + 4, R(4));
}

/* 0x8016FFD0: a leaf */
static void lib_6ffd0(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
}

/* 0x8016FFE0: a leaf */
static void lib_6ffe0(GM_CTX) {
    gm_set_u8(R(3) + 20, R(4));
}

/* 0x8016FFF0: a leaf */
static void lib_6fff0(GM_CTX) {
    R(3) = gm_u8(R(3) + 20);
}

/* 0x80170000: calls fn_801D4860, fn_801D49A0, MEMAllocFromExpHeapEx, memset, fn_802E4390,
 * fn_801704D0, fn_801D4710; a 80-byte frame */
static void lib_70000(GM_CTX) {
    I2_FN(0x80170000u);
    R(0) = gm_u8(R(3) + 21);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(29, gm_u32(R(1) + 88));
    NV_R(21, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(22, R(4));
    NV_R(23, R(5));
    NV_R(24, R(6));
    NV_R(25, R(7));
    NV_R(26, R(8));
    NV_R(27, R(9));
    NV_R(28, R(10));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(9), 1);
        NV_R(31, 4);
        if (CR_BIT(ctx, 2)) {
            NV_R(31, -4);
        }
        R(3) = gm_u32(R(3) + 0);
        R(4) = 4;
        BL(0x80170068u, fn_801D4860);
        R(0) = R(3) - 36;
        R(3) = gm_u32(R(21) + 0);
        NV_R(30, rotl32(R(0), 31) & 0x7FFFFFFFu);
        R(4) = 0;
        BL(0x8017007Cu, fn_801D49A0);
        R(3) = gm_u32(R(21) + 0);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x8017008Cu, MEMAllocFromExpHeapEx_801D4460);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(30);
            R(4) = 0;
            BL(0x801700A4u, memset_800046B4);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = R(28);
            R(6) = R(29);
            BL(0x801700B8u, fn_802E4390);
            ctx->f[1].u = ctx->f[31].u;
            R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
            gm_set_u32(R(1) + 8, R(0));
            R(3) = R(21);
            R(4) = R(22);
            R(5) = R(23);
            R(6) = R(24);
            R(7) = R(25);
            R(8) = R(26);
            R(9) = R(27);
            R(10) = R(31);
            BL(0x801700E8u, hle_fn_801704D0);
            R(3) = gm_u32(R(21) + 0);
            R(4) = R(31);
            BL(0x801700F4u, fn_801D4710);
        }
    }
    R(11) = R(1) + 72;
    BL(0x80170100u, __restore_gpr_entry_802DCDA8);
}

/* 0x80170110: calls fn_80228FF0, fn_801705E0, fn_80228DD0; a 32-byte frame */
static void lib_70110(GM_CTX) {
    I2_FN(0x80170110u);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0;
        R(3) = R(3) + 8;
        BL(0x80170144u, hle_fn_80228FF0);
        NV_R(30, R(3));
        for (;;) {
            if (CMPS(R(30), 0) != 0) {
                GM_LOOP();
                R(4) = R(30);
                R(3) = R(29) + 8;
                BL(0x80170158u, hle_fn_80228FF0);
                NV_R(31, R(3));
                R(3) = R(29);
                R(4) = R(30);
                BL(0x80170168u, hle_fn_801705E0);
                NV_R(30, R(31));
            } else {
                break;
            }
        }
    }
    R(3) = R(29) + 8;
    R(4) = 20;
    BL(0x80170180u, hle_fn_80228DD0);
}

/* 0x801701A0: calls nw4r::ut::TextWriterBase_w_::__ct, nw4r::ut::TextWriterBase_w_::__dt,
 * hle_fn_8022D5C0, fn_80228FF0, fn_8022D3C0, fn_8022D9A0, fn_8022C9C0, hle_fn_80231870, fn_801705E0; a
 * 208-byte frame */
static void lib_701a0(GM_CTX) {
    I2_FN(0x801701A0u);
    R(0) = 0x43300000u;
    NV_R(30, R(3));
    R(3) = R(1) + 16;
    gm_set_u32(R(1) + 120, R(0));
    gm_set_u32(R(1) + 128, R(0));
    BL(0x801701E8u, hle___ct__Q34nw4r2ut17TextWriterBase_w_Fv);
    R(0) = gm_u8(R(30) + 21);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + 4);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u32(R(1) + 88, R(0));
            R(3) = R(1) + 16;
            R(4) = 0;
            R(5) = 0;
            BL(0x80170224u, hle_fn_8022D5C0);
            R(3) = R(30) + 8;
            R(4) = 0;
            BL(0x80170230u, hle_fn_80228FF0);
            LFS(29, F_0_8);
            NV_R(31, R(3));
            LFS(30, F_0_1);
            { uint32_t ea_ = STR_8042DD40; ctx->f[31].u = ld64(base, ea_); }
            for (;;) {
                if (CMPS(R(31), 0) != 0) {
                    GM_LOOP();
                    R(0) = gm_u8(R(30) + 20);
                    if (CMPS(R(0), 0) != 0) {
                        LFS(1, R(31) + 16);
                        R(3) = R(1) + 16;
                        BL(0x8017025Cu, hle_fn_8022D3C0);
                        R(4) = gm_u8(R(31) + 28);
                        R(3) = R(1) + 16;
                        R(0) = (uint32_t)-(int32_t)R(4);
                        R(0) = R(0) |R(4);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        gm_set_u8(R(1) + 83, R(0));
                        LFS(0, R(31) + 16);
                        FS(0, F(29) * F(0));
                        STFS(R(1) + 84, 0);
                        R(0) = gm_u32(R(31) + 12);
                        gm_set_u32(R(1) + 12, R(0));
                        R(6) = gm_u8(R(1) + 12);
                        R(5) = gm_u8(R(1) + 13);
                        R(4) = gm_u8(R(1) + 14);
                        R(0) = gm_u8(R(1) + 15);
                        gm_set_u8(R(1) + 40, R(6));
                        gm_set_u8(R(1) + 41, R(5));
                        gm_set_u8(R(1) + 42, R(4));
                        gm_set_u8(R(1) + 43, R(0));
                        BL(0x801702ACu, hle_fn_8022D9A0);
                        R(3) = R(1) + 16;
                        BL(0x801702B4u, hle_fn_8022C9C0);
                        R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 2);
                        R(3) = R(1) + 16;
                        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 0);
                        R(4) = R(31) + 30;
                        R(5) = R(5) ^ 0x80000000u;
                        gm_set_u32(R(1) + 124, R(5));
                        R(0) = R(0) ^ 0x80000000u;
                        LFS(0, R(31) + 16);
                        { uint32_t ea_ = (R(1) + 120); ctx->f[1].u = ld64(base, ea_); }
                        gm_set_u32(R(1) + 132, R(0));
                        FS(2, F(30) * F(0));
                        FS(1, F(1) - F(31));
                        { uint32_t ea_ = (R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                        FS(0, F(0) - F(31));
                        FS(1, F(1) + F(2));
                        FS(0, F(0) + F(2));
                        STFS(R(1) + 64, 1);
                        STFS(R(1) + 60, 0);
                        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 6);
                        R(5) = rotl32(R(0), 31) & 0x7FFFFFFFu;
                        BL(0x80170308u, hle_fn_80231870);
                        R(0) = gm_u32(R(31) + 8);
                        R(3) = R(1) + 16;
                        gm_set_u32(R(1) + 8, R(0));
                        R(6) = gm_u8(R(1) + 8);
                        R(5) = gm_u8(R(1) + 9);
                        R(4) = gm_u8(R(1) + 10);
                        R(0) = gm_u8(R(1) + 11);
                        gm_set_u8(R(1) + 40, R(6));
                        gm_set_u8(R(1) + 41, R(5));
                        gm_set_u8(R(1) + 42, R(4));
                        gm_set_u8(R(1) + 43, R(0));
                        BL(0x80170338u, hle_fn_8022D9A0);
                        R(3) = R(1) + 16;
                        BL(0x80170340u, hle_fn_8022C9C0);
                        R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 2);
                        R(3) = R(1) + 16;
                        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 0);
                        R(4) = R(31) + 30;
                        R(5) = R(5) ^ 0x80000000u;
                        gm_set_u32(R(1) + 124, R(5));
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(R(1) + 132, R(0));
                        { uint32_t ea_ = (R(1) + 120); ctx->f[1].u = ld64(base, ea_); }
                        { uint32_t ea_ = (R(1) + 128); ctx->f[0].u = ld64(base, ea_); }
                        FS(1, F(1) - F(31));
                        FS(0, F(0) - F(31));
                        STFS(R(1) + 64, 1);
                        STFS(R(1) + 60, 0);
                        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 6);
                        R(5) = rotl32(R(0), 31) & 0x7FFFFFFFu;
                        BL(0x80170384u, hle_fn_80231870);
                    }
                    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 4);
                    R(4) = R(31);
                    R(3) = R(30) + 8;
                    R(0) = R(5) - 1;
                    gm_set_u16(R(31) + 4, R(0));
                    BL(0x8017039Cu, hle_fn_80228FF0);
                    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 4);
                    NV_R(29, R(3));
                    if (CMPS(R(0), 0) <= 0) {
                        R(3) = R(30);
                        R(4) = R(31);
                        BL(0x801703B8u, hle_fn_801705E0);
                    }
                    NV_R(31, R(29));
                } else {
                    break;
                }
            }
            R(3) = R(1) + 16;
            R(4) = -1;
            BL(0x801703D0u, hle___dt__Q34nw4r2ut17TextWriterBase_w_Fv);
            return;
        }
    }
    R(3) = R(1) + 16;
    R(4) = -1;
    BL(0x8017020Cu, hle___dt__Q34nw4r2ut17TextWriterBase_w_Fv);
}

/* 0x80170410: calls C_MTXOrtho, GXSetProjection, PSMTXIdentity, GXLoadPosMtxImm, GXSetCurrentMtx,
 * fn_801701A0; a 128-byte frame */
static void lib_70410(GM_CTX) {
    I2_FN(0x80170410u);
    R(10) = 0x43300000u;
    R(9) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 104, R(10));
    R(4) = R(4) + R(6);
    R(8) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = STR_8042DD40; ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 108, R(9));
    R(4) = R(4) ^ 0x80000000u;
    LFS(5, F_0_DD48);
    { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
    R(0) = R(5) + R(7);
    FS(3, F(0) - F(2));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 108, R(4));
    LFS(6, F_1_DD4C);
    { uint32_t ea_ = (R(1) + 104); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 112, R(10));
    FS(4, F(0) - F(2));
    gm_set_u32(R(1) + 116, R(8));
    { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
    NV_R(31, R(3));
    FS(1, F(0) - F(2));
    R(3) = R(1) + 56;
    gm_set_u32(R(1) + 116, R(0));
    { uint32_t ea_ = (R(1) + 112); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(0) - F(2));
    BL(0x8017048Cu, C_MTXOrtho_801C1350);
    R(3) = R(1) + 56;
    R(4) = 1;
    BL(0x80170498u, hle_GXSetProjection);
    R(3) = R(1) + 8;
    BL(0x801704A0u, PSMTXIdentity_801C04D0);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x801704ACu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x801704B4u, GXSetCurrentMtx_801C9A60);
    R(3) = R(31);
    BL(0x801704BCu, hle_fn_801701A0);
}

/* 0x801704D0: calls fn_801D49A0, MEMAllocFromExpHeapEx, memset, memcpy, fn_80228DF0; a 64-byte
 * frame */
static void lib_704d0(GM_CTX) {
    I2_FN(0x801704D0u);
    NV_R(29, gm_u32(R(1) + 72));
    ctx->f[31].u = ctx->f[1].u;
    cr_cmp_s(ctx, 0, (int32_t)R(9), 1);
    NV_R(21, R(3));
    NV_R(22, R(4));
    NV_R(23, R(5));
    NV_R(24, R(6));
    NV_R(25, R(7));
    NV_R(26, R(8));
    NV_R(27, R(9));
    NV_R(28, R(10));
    NV_R(30, R(29) + 32);
    NV_R(31, -4);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 4);
    }
    R(3) = gm_u32(R(3) + 0);
    R(4) = 0;
    BL(0x80170530u, fn_801D49A0);
    R(3) = gm_u32(R(21) + 0);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80170540u, MEMAllocFromExpHeapEx_801D4460);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u16(R(3) + 0, R(22));
        R(5) = R(29);
        R(4) = 0;
        gm_set_u16(R(3) + 2, R(23));
        gm_set_u16(R(3) + 4, R(27));
        gm_set_u16(R(3) + 6, R(29));
        gm_set_u32(R(3) + 8, R(24));
        gm_set_u32(R(3) + 12, R(25));
        STFS(R(3) + 16, 31);
        gm_set_u8(R(3) + 28, R(26));
        R(3) = R(3) + 30;
        BL(0x8017057Cu, memset_800046B4);
        R(4) = R(28);
        R(5) = R(29);
        R(3) = R(30) + 30;
        BL(0x8017058Cu, hle_memcpy);
        R(4) = R(30);
        R(3) = R(21) + 8;
        BL(0x80170598u, hle_fn_80228DF0);
    }
    R(11) = R(1) + 56;
    BL(0x801705A4u, __restore_gpr_entry_802DCDA8);
}

/* 0x801705C0: calls fn_80228FF0 */
static void lib_705c0(GM_CTX) {
    R(4) = 0;
    R(3) = R(3) + 8;
    hle_fn_80228FF0(ctx, base);
}

/* 0x801705D0: calls fn_80228FF0 */
static void lib_705d0(GM_CTX) {
    R(3) = R(3) + 8;
    hle_fn_80228FF0(ctx, base);
}

/* 0x801705E0: calls fn_80228F80, fn_801D4710; a 16-byte frame */
static void lib_705e0(GM_CTX) {
    I2_FN(0x801705E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 8;
    BL(0x80170604u, hle_fn_80228F80);
    R(3) = gm_u32(R(30) + 0);
    R(4) = R(31);
    BL(0x80170610u, fn_801D4710);
}

/* 0x80170630: calls fn_801D4380; a 16-byte frame */
static void lib_70630(GM_CTX) {
    I2_FN(0x80170630u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = R(5);
    R(5) = 0;
    BL(0x80170654u, fn_801D4380);
    gm_set_u32(R(31) + 0, R(3));
}

/* 0x80170670: a leaf */
static void lib_70670(GM_CTX) {
    R(0) = (int32_t)R(6) * (int32_t)R(7);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(5));
    gm_set_u32(R(3) + 8, R(6));
    gm_set_u32(R(3) + 12, R(7));
    gm_set_u32(R(3) + 16, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + R(6);
        R(0) = R(4) - 1;
        R(0) = divwu(R(0), R(6));
        gm_set_u32(R(3) + 20, R(0));
    }
    R(5) = gm_u32(R(3) + 12);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u32(R(3) + 4);
        R(4) = R(5) + R(0);
        R(0) = R(4) - 1;
        R(0) = divwu(R(0), R(5));
        gm_set_u32(R(3) + 24, R(0));
    }
    R(4) = gm_u32(R(3) + 20);
    R(0) = gm_u32(R(3) + 24);
    R(0) = (int32_t)R(4) * (int32_t)R(0);
    gm_set_u32(R(3) + 28, R(0));
}

/* 0x801706E0: a leaf */
static void lib_706e0(GM_CTX) {
    R(0) = gm_u32(R(3) + 12);
    R(6) = gm_u32(R(3) + 8);
    R(0) = divwu(R(5), R(0));
    R(3) = gm_u32(R(3) + 20);
    R(4) = divwu(R(4), R(6));
    R(0) = (int32_t)R(3) * (int32_t)R(0);
    R(3) = R(4) + R(0);
}

/* 0x80170700: a leaf */
static void lib_70700(GM_CTX) {
    R(6) = gm_u32(R(3) + 12);
    R(7) = gm_u32(R(3) + 8);
    R(0) = divwu(R(5), R(6));
    R(3) = divwu(R(4), R(7));
    R(0) = (int32_t)R(0) * (int32_t)R(6);
    R(3) = (int32_t)R(3) * (int32_t)R(7);
    R(0) = R(5) - R(0);
    R(0) = (int32_t)R(7) * (int32_t)R(0);
    R(3) = R(4) - R(3);
    R(3) = R(3) + R(0);
}

/* 0x80170730: calls fn_801706E0, fn_80170700; a 32-byte frame */
static void lib_70730(GM_CTX) {
    I2_FN(0x80170730u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 0);
    cr_cmp_u(ctx, 0, R(4), R(0));
    R(4) = 0;
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(3) + 4);
        if (CMPU(R(5), R(0)) < 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        R(3) = -1;
    } else {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80170790u, hle_fn_801706E0);
        NV_R(31, R(3));
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x801707A4u, hle_fn_80170700);
        R(0) = gm_u32(R(28) + 16);
        R(0) = (int32_t)R(31) * (int32_t)R(0);
        R(3) = R(3) + R(0);
    }
}

/* 0x801707E0: calls fn_80170670; a 16-byte frame */
static void lib_707e0(GM_CTX) {
    I2_FN(0x801707E0u);
    R(7) = 8;
    NV_R(31, R(6));
    R(6) = 8;
    NV_R(30, R(3));
    BL(0x80170808u, hle_fn_80170670);
    gm_set_u32(R(30) + 36, R(31));
}

/* 0x80170830: calls fn_80170730, DCStoreRangeNoSync; a 32-byte frame */
static void lib_70830(GM_CTX) {
    I2_FN(0x80170830u);
    NV_R(31, R(3));
    NV_R(30, R(7));
    NV_R(29, R(6));
    R(0) = gm_u32(R(3) + 36);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80170864u, hle_fn_80170730);
        if (CMPS(R(3), -1) != 0) {
            R(0) = rotl32(R(3), 1) & 0x1u;
            R(4) = R(3) + 1;
            R(0) = R(0) + R(3);
            R(6) = gm_u32(R(31) + 36);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(8) = (uint32_t)(v_ >> 1); }
            R(7) = rotl32(R(4), 2) & 0x4u;
            R(0) = 15;
            R(5) = gm_u8(R(6) + R(8));
            { uint32_t s_ = R(7) & 63; R(4) = s_ > 31 ? 0 : R(0) << s_; }
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            R(4) = ~(R(4) | R(4));
            R(0) = R(29) & 0xFu;
            R(4) = R(4) & 0xFFu;
            R(4) = R(5) &R(4);
            gm_set_u8(R(6) + R(8), R(4));
            { uint32_t s_ = R(7) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
            R(5) = gm_u32(R(31) + 36);
            R(0) = R(0) & 0xFFu;
            R(4) = gm_u8(R(5) + R(8));
            R(0) = R(4) |R(0);
            gm_set_u8(R(5) + R(8), R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 36);
                R(4) = 1;
                R(3) = R(0) + R(3);
                BL(0x801708D4u, hle_DCStoreRangeNoSync);
            }
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80170900: calls DCStoreRangeNoSync */
static void lib_70900(GM_CTX) {
    R(0) = gm_u32(R(3) + 36);
    R(7) = R(3);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(6) = gm_u32(R(7) + 12);
        R(5) = gm_u32(R(7) + 24);
        R(4) = gm_u32(R(7) + 20);
        R(0) = gm_u32(R(7) + 8);
        R(5) = (int32_t)R(6) * (int32_t)R(5);
        R(0) = (int32_t)R(4) * (int32_t)R(0);
        R(0) = (int32_t)R(5) * (int32_t)R(0);
        R(4) = rotl32(R(0), 31) & 0x7FFFFFFFu;
        hle_DCStoreRangeNoSync(ctx, base);
    }
}

/* 0x80170940: calls __dl__FPv; a 16-byte frame */
static void lib_70940(GM_CTX) {
    I2_FN(0x80170940u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80170968u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* ================================================================== m_vec.cpp */

/* 0x80170A90: calls nw4r::math::CosFIdx, nw4r::math::SinFIdx; a 48-byte frame */
static void lib_70a90(GM_CTX) {
    I2_FN(0x80170A90u);
    R(5) = R(1) + 10;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 0);
    gm_set_u16(R(1) + 10, R(0));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80170AD0u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 0);
    R(3) = R(1) + 8;
    gm_set_u16(R(1) + 8, R(0));
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80170AF0u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + 4);
    LFS(4, R(30) + 8);
    FS(3, F(31) * F(0));
    FS(2, F(1) * F(4));
    FS(1, F(1) * F(0));
    FS(0, F(31) * F(4));
    FS(2, F(3) - F(2));
    FS(0, F(1) + F(0));
    STFS(R(30) + 4, 2);
    STFS(R(30) + 8, 0);
}

/* 0x80170B40: calls nw4r::math::CosFIdx, nw4r::math::SinFIdx; a 48-byte frame */
static void lib_70b40(GM_CTX) {
    I2_FN(0x80170B40u);
    R(5) = R(1) + 10;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 0);
    gm_set_u16(R(1) + 10, R(0));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80170B80u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 0);
    R(3) = R(1) + 8;
    gm_set_u16(R(1) + 8, R(0));
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80170BA0u, hle_SinFIdx__Q24nw4r4mathFf);
    ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
    LFS(3, R(30) + 8);
    LFS(5, R(30) + 0);
    FS(0, F(31) * F(3));
    FS(3, F(1) * F(3));
    FS(1, F(2) * F(5));
    FS(4, F(31) * F(5));
    FS(0, F(1) + F(0));
    FS(2, F(4) + F(3));
    STFS(R(30) + 8, 0);
    STFS(R(30) + 0, 2);
}

/* ================================================================== m_wipe_fader.cpp */

/* 0x80170C50: calls fn_8016DC00, PSMTXIdentity, SCGetAspectRatio; a 16-byte frame */
static void lib_70c50(GM_CTX) {
    I2_FN(0x80170C50u);
    NV_R(30, R(3));
    BL(0x80170C6Cu, hle_fn_8016DC00);
    R(3) = GM_HA(VT_80329C28);
    NV_R(31, 0);
    R(3) = VT_80329C28;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(30) + 20;
    gm_set_u32(R(30) + 76, R(31));
    BL(0x80170C88u, PSMTXIdentity_801C04D0);
    gm_set_u32(R(30) + 80, R(31));
    gm_set_u32(R(30) + 84, R(31));
    BL(0x80170C94u, hle_SCGetAspectRatio);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), 0x1u) != 0) {
        LFS(0, F_1_DD64);
        STFS(R(30) + 72, 0);
    } else {
        LFS(0, F_1_36842);
        STFS(R(30) + 72, 0);
    }
    R(3) = R(30);
}

/* 0x80170CD0: calls fn_8016DCA0, __dl__FPv; a 16-byte frame */
static void lib_70cd0(GM_CTX) {
    I2_FN(0x80170CD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80170CFCu, hle_fn_8016DCA0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80170D0Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80170D30: a leaf */
static void lib_70d30(GM_CTX) {
    gm_set_u32(R(3) + 76, R(4));
    gm_set_u32(R(3) + 80, R(5));
    gm_set_u32(R(3) + 84, R(6));
}

/* 0x80170D40: a leaf */
static void lib_70d40(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        if (CMPS(R(4), 1) == 0) {
            R(4) = 1;
            R(0) = 0;
            gm_set_u32(R(3) + 4, R(4));
            gm_set_u8(R(3) + 68, R(0));
        }
    } else {
        R(4) = 0;
        R(0) = 255;
        gm_set_u32(R(3) + 4, R(4));
        gm_set_u8(R(3) + 68, R(0));
    }
}

/* 0x80170D80: calls fn_8016DD80; virtual calls; a 16-byte frame */
static void lib_70d80(GM_CTX) {
    I2_FN(0x80170D80u);
    NV_R(30, R(3));
    BL(0x80170D9Cu, hle_fn_8016DD80);
    R(5) = gm_u16(R(30) + 12);
    NV_R(31, R(3));
    R(4) = gm_u16(R(30) + 10);
    if (CMPU(R(5), R(4)) > 0) {
        R(5) = R(4);
    }
    R(0) = gm_u32(R(30) + 4);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 255;
        gm_set_u8(R(30) + 68, R(0));
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(0) = 0;
            gm_set_u8(R(30) + 68, R(0));
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(3) = R(5) & 0xFFFFu;
                R(0) = rotl32(R(5), 8) & 0xFFFF00u;
                R(0) = R(0) - R(3);
                R(0) = divw((int32_t)R(0), (int32_t)R(4));
                { uint32_t a_ = R(0); R(0) = 0xFFu - a_; ctx->xer_ca = 0xFFu >= a_; }
                gm_set_u8(R(30) + 68, R(0));
            } else {
                if (CMPS(R(0), 3) == 0) {
                    R(3) = R(5) & 0xFFFFu;
                    R(0) = rotl32(R(5), 8) & 0xFFFF00u;
                    R(0) = R(0) - R(3);
                    R(0) = divw((int32_t)R(0), (int32_t)R(4));
                    gm_set_u8(R(30) + 68, R(0));
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x80170E38u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
}

/* 0x80170E60: calls PSMTXTrans, PSMTXScale, PSMTXConcat; a 144-byte frame */
static void lib_70e60(GM_CTX) {
    I2_FN(0x80170E60u);
    LFS(1, F_0_5);
    R(0) = 0x43300000u;
    { uint32_t ea_ = STR_8042DD80; ctx->f[5].u = ld64(base, ea_); }
    ctx->f[2].u = ctx->f[1].u;
    LFS(0, F_128);
    LFS(3, F_0_DD70);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 68);
    R(3) = R(3) + 20;
    gm_set_u32(R(1) + 104, R(0));
    { uint32_t a_ = R(4); R(4) = 0x100u - a_; ctx->xer_ca = 0x100u >= a_; }
    R(0) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 108, R(0));
    { uint32_t ea_ = (R(1) + 104); ctx->f[4].u = ld64(base, ea_); }
    FS(4, F(4) - F(5));
    FS(31, F(0) / F(4));
    BL(0x80170EBCu, PSMTXTrans_801C0BD0);
    LFS(0, F_456);
    ctx->f[1].u = ctx->f[31].u;
    LFS(4, F_608);
    R(3) = R(1) + 56;
    LFS(2, R(31) + 72);
    FS(0, F(31) * F(0));
    LFS(3, F_0_DD70);
    FS(2, F(4) * F(2));
    FS(2, F(0) / F(2));
    BL(0x80170EE4u, PSMTXScale_801C0C60);
    R(3) = R(31) + 20;
    R(4) = R(1) + 56;
    R(5) = R(3);
    BL(0x80170EF4u, hle_PSMTXConcat);
    LFS(1, F_M0_5);
    R(3) = R(1) + 8;
    LFS(3, F_0_DD70);
    ctx->f[2].u = ctx->f[1].u;
    BL(0x80170F08u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 20;
    R(4) = R(1) + 8;
    R(5) = R(3);
    BL(0x80170F18u, hle_PSMTXConcat);
}

/* 0x80170F40: calls C_MTXOrtho, GXSetProjection, PSMTXIdentity, GXLoadPosMtxImm, GXSetCurrentMtx,
 * GXClearVtxDesc, GXInvalidateVtxCache, GXSetVtxDesc, GXSetVtxAttrFmt, GXSetNumChans,
 * GXSetChanMatColor, GXSetChanCtrl, GXSetNumTexGens, GXSetNumIndStages, __GXSetIndirectMask,
 * GXSetNumTevStages, GXSetTevOp, GXSetTevOrder, GXSetBlendMode, GXSetColorUpdate, GXSetAlphaUpdate,
 * GXSetZMode, GXSetCullMode, GXBegin, GXInitTexObj, GXLoadTexObj, PSMTXCopy, GXLoadTexMtxImm,
 * GXSetTexCoordGen2, GXSetTevColorIn, GXSetTevColorOp, GXSetTevAlphaIn, GXSetTevAlphaOp,
 * GXSetZCompLoc, GXSetAlphaCompare; a 240-byte frame */
static void lib_70f40(GM_CTX) {
    I2_FN(0x80170F40u);
    LFS(1, F_304_DD88);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 68);
    LFS(0, R(3) + 72);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(31, F(1) * F(0));
    if (!CR_BIT(ctx, 2)) {
        ctx->f[4].u = ctx->f[31].u;
        LFS(1, F_M228_DD8C);
        ctx->f[3].u = ctx->f[31].u ^ 0x8000000000000000ull;
        LFS(2, F_228_DD90);
        LFS(5, F_0_DD70);
        R(3) = R(1) + 144;
        LFS(6, F_1_DD64);
        BL(0x80170F94u, C_MTXOrtho_801C1350);
        R(3) = R(1) + 144;
        R(4) = 1;
        BL(0x80170FA0u, hle_GXSetProjection);
        R(3) = R(1) + 96;
        BL(0x80170FA8u, PSMTXIdentity_801C04D0);
        R(3) = R(1) + 96;
        R(4) = 0;
        BL(0x80170FB4u, GXLoadPosMtxImm_801C9940);
        R(3) = 0;
        BL(0x80170FBCu, GXSetCurrentMtx_801C9A60);
        R(0) = gm_u8(R(31) + 68);
        if (CMPU(R(0), 0xFFu) < 0) {
            BL(0x8017111Cu, GXClearVtxDesc_801C4070);
            BL(0x80171120u, GXInvalidateVtxCache_801C47C0);
            R(3) = 9;
            R(4) = 1;
            BL(0x8017112Cu, GXSetVtxDesc_801C37C0);
            R(3) = 13;
            R(4) = 1;
            BL(0x80171138u, GXSetVtxDesc_801C37C0);
            R(3) = 0;
            R(4) = 9;
            R(5) = 1;
            R(6) = 4;
            R(7) = 0;
            BL(0x80171150u, GXSetVtxAttrFmt_801C40B0);
            R(3) = 0;
            R(4) = 13;
            R(5) = 1;
            R(6) = 4;
            R(7) = 0;
            BL(0x80171168u, GXSetVtxAttrFmt_801C40B0);
            R(3) = 0;
            BL(0x80171170u, GXSetNumChans_801C6AC0);
            R(0) = gm_u32(R(31) + 16);
            R(4) = R(1) + 8;
            gm_set_u32(R(1) + 8, R(0));
            R(3) = 4;
            BL(0x80171184u, GXSetChanMatColor_801C69E0);
            R(3) = 4;
            R(4) = 0;
            R(5) = 0;
            R(6) = 0;
            R(7) = 0;
            R(8) = 0;
            R(9) = 2;
            BL(0x801711A4u, GXSetChanCtrl_801C6AF0);
            R(5) = gm_u32(R(31) + 80);
            R(3) = R(1) + 16;
            R(0) = gm_u32(R(31) + 84);
            R(7) = 0;
            R(4) = gm_u32(R(31) + 76);
            R(5) = R(5) & 0xFFFFu;
            R(6) = R(0) & 0xFFFFu;
            R(8) = 0;
            R(9) = 0;
            R(10) = 0;
            BL(0x801711D0u, GXInitTexObj_801C6D90);
            R(3) = R(1) + 16;
            R(4) = 0;
            BL(0x801711DCu, GXLoadTexObj_801C74C0);
            R(3) = R(31) + 20;
            R(4) = R(1) + 48;
            BL(0x801711E8u, hle_PSMTXCopy);
            R(3) = R(1) + 48;
            R(4) = 30;
            R(5) = 1;
            BL(0x801711F8u, GXLoadTexMtxImm_801C9A80);
            R(3) = 0;
            R(4) = 1;
            R(5) = 4;
            R(6) = 30;
            R(7) = 0;
            R(8) = 125;
            BL(0x80171214u, GXSetTexCoordGen2_801C47D0);
            R(3) = 1;
            BL(0x8017121Cu, GXSetNumTexGens_801C4A20);
            R(3) = 0;
            BL(0x80171224u, GXSetNumIndStages_801C8110);
            R(3) = 0;
            BL(0x8017122Cu, __GXSetIndirectMask_801C81F0);
            R(3) = 1;
            BL(0x80171234u, GXSetNumTevStages_801C88F0);
            R(3) = 0;
            R(4) = 15;
            R(5) = 15;
            R(6) = 15;
            R(7) = 15;
            BL(0x8017124Cu, GXSetTevColorIn_801C82F0);
            R(3) = 0;
            R(4) = 0;
            R(5) = 0;
            R(6) = 0;
            R(7) = 1;
            R(8) = 0;
            BL(0x80171268u, GXSetTevColorOp_801C8370);
            R(3) = 0;
            R(4) = 7;
            R(5) = 7;
            R(6) = 7;
            R(7) = 4;
            BL(0x80171280u, GXSetTevAlphaIn_801C8330);
            R(3) = 0;
            R(4) = 0;
            R(5) = 0;
            R(6) = 0;
            R(7) = 1;
            R(8) = 0;
            BL(0x8017129Cu, GXSetTevAlphaOp_801C83D0);
            R(3) = 0;
            R(4) = 0;
            R(5) = 0;
            R(6) = 255;
            BL(0x801712B0u, GXSetTevOrder_801C8790);
            R(3) = 1;
            R(4) = 4;
            R(5) = 5;
            R(6) = 15;
            BL(0x801712C4u, GXSetBlendMode_801C8DC0);
            R(3) = 1;
            BL(0x801712CCu, GXSetZCompLoc_801C8EB0);
            R(3) = 4;
            R(4) = 0;
            R(5) = 1;
            R(6) = 4;
            R(7) = 0;
            BL(0x801712E4u, GXSetAlphaCompare_801C86C0);
            R(3) = 0;
            R(4) = 0;
            R(5) = 0;
            BL(0x801712F4u, GXSetZMode_801C8E70);
            R(3) = 2;
            BL(0x801712FCu, GXSetCullMode_801C5860);
            R(3) = 128;
            R(4) = 0;
            R(5) = 4;
            BL(0x8017130Cu, GXBegin_801C5570);
            ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
            R(3) = GM_HA(D_CC008000);
            STFS(D_CC008000, 1);
            LFS(0, F_M228_DD8C);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            STFS(D_CC008000, 31);
            LFS(0, F_M228_DD8C);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            LFS(0, F_1_DD64);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            STFS(D_CC008000, 31);
            LFS(0, F_228_DD90);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            LFS(0, F_1_DD64);
            STFS(D_CC008000, 0);
            LFS(0, F_1_DD64);
            STFS(D_CC008000, 0);
            STFS(D_CC008000, 1);
            LFS(0, F_228_DD90);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            LFS(0, F_1_DD64);
            STFS(D_CC008000, 0);
        } else {
            BL(0x80170FCCu, GXClearVtxDesc_801C4070);
            BL(0x80170FD0u, GXInvalidateVtxCache_801C47C0);
            R(3) = 9;
            R(4) = 1;
            BL(0x80170FDCu, GXSetVtxDesc_801C37C0);
            R(3) = 0;
            R(4) = 9;
            R(5) = 1;
            R(6) = 4;
            R(7) = 0;
            BL(0x80170FF4u, GXSetVtxAttrFmt_801C40B0);
            R(3) = 1;
            BL(0x80170FFCu, GXSetNumChans_801C6AC0);
            R(0) = gm_u32(R(31) + 16);
            R(4) = R(1) + 12;
            gm_set_u32(R(1) + 12, R(0));
            R(3) = 4;
            BL(0x80171010u, GXSetChanMatColor_801C69E0);
            R(3) = 4;
            R(4) = 0;
            R(5) = 0;
            R(6) = 0;
            R(7) = 0;
            R(8) = 0;
            R(9) = 2;
            BL(0x80171030u, GXSetChanCtrl_801C6AF0);
            R(3) = 0;
            BL(0x80171038u, GXSetNumTexGens_801C4A20);
            R(3) = 0;
            BL(0x80171040u, GXSetNumIndStages_801C8110);
            R(3) = 0;
            BL(0x80171048u, __GXSetIndirectMask_801C81F0);
            R(3) = 1;
            BL(0x80171050u, GXSetNumTevStages_801C88F0);
            R(3) = 0;
            R(4) = 4;
            BL(0x8017105Cu, GXSetTevOp_801C8250);
            R(3) = 0;
            R(4) = 255;
            R(5) = 255;
            R(6) = 4;
            BL(0x80171070u, GXSetTevOrder_801C8790);
            R(3) = 0;
            R(4) = 1;
            R(5) = 0;
            R(6) = 15;
            BL(0x80171084u, GXSetBlendMode_801C8DC0);
            R(3) = 1;
            BL(0x8017108Cu, GXSetColorUpdate_801C8E10);
            R(3) = 1;
            BL(0x80171094u, GXSetAlphaUpdate_801C8E40);
            R(3) = 0;
            R(4) = 0;
            R(5) = 0;
            BL(0x801710A4u, GXSetZMode_801C8E70);
            R(3) = 2;
            BL(0x801710ACu, GXSetCullMode_801C5860);
            R(3) = 128;
            R(4) = 0;
            R(5) = 4;
            BL(0x801710BCu, GXBegin_801C5570);
            ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
            R(3) = GM_HA(D_CC008000);
            STFS(D_CC008000, 1);
            LFS(0, F_M228_DD8C);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            STFS(D_CC008000, 31);
            LFS(0, F_M228_DD8C);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            STFS(D_CC008000, 31);
            LFS(0, F_228_DD90);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
            STFS(D_CC008000, 1);
            LFS(0, F_228_DD90);
            STFS(D_CC008000, 0);
            LFS(0, F_0_DD70);
            STFS(D_CC008000, 0);
        }
    }
}

/* ================================================================== (no unit name: by address) */

/* 0x801713C0: a leaf */
static void lib_713c0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(0) = 0;
    gm_set_u32(R(3) + 24, R(4));
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 2);
    STFS(R(3) + 16, 3);
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u8(R(3) + 28, R(0));
    if (!CR_BIT(ctx, 2)) {
        F(0) = frsp(F(2));
    } else {
        F(0) = frsp(F(1));
    }
    STFS(R(3) + 12, 0);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void lib_selftest(GM_CTX);
GM_HLE_INT (fn_8015F130, A(0), 4) { lib_5f130(GM_PASS); }
GM_HLE_INT (fn_8015F3B0, A(0), 4) { lib_5f3b0(GM_PASS); }
GM_HLE_INT (fn_8015F410, A(0), 4) { lib_5f410(GM_PASS); }
GM_HLE_INT (fn_8015F470, A(0), 4) { lib_5f470(GM_PASS); }
GM_HLE_INT (fn_8015F560, A(0), 4) { lib_5f560(GM_PASS); }
GM_HLE_INT (fn_8015F6D0, A(0), 4) { lib_5f6d0(GM_PASS); }
GM_HLE_INT (fn_8015F6E0, A(0), 4) { lib_5f6e0(GM_PASS); }
GM_HLE_INT (vprintf, A(0), 4) { lib_vprintf(GM_PASS); }
GM_HLE_INT (fn_8015F940, A(0), 4, 0x8042A360u, 4) { lib_5f940(GM_PASS); }
GM_HLE_INT (fn_8015FE50, A(0), 12, 0x8042A370u, 4, 0x8042A374u, 4) { lib_5fe50(GM_PASS); }
GM_HLE_INT (fn_8015FEF0, A(0), 16, 0x8042A370u, 4, 0x8042A374u, 4) { lib_5fef0(GM_PASS); }
GM_HLE_INT (fn_8015FF40, A(0), 4) { lib_5ff40(GM_PASS); }
GM_HLE_INT (fn_8015FFE0, A(0), 4) { lib_5ffe0(GM_PASS); }
GM_HLE_INT (fn_8015FFF0, A(0), 4) { lib_5fff0(GM_PASS); }
GM_HLE_INT (fn_80160000, A(0), 4) { lib_60000(GM_PASS); }
GM_HLE_INT (fn_80160010, A(0), 4) { lib_60010(GM_PASS); }
GM_HLE_INT (fn_80160020, A(0), 4) { lib_60020(GM_PASS); }
GM_HLE_INT (fn_80160050, A(0), 4) { lib_60050(GM_PASS); }
GM_HLE_INT (fn_80160060, A(0), 4) { lib_60060(GM_PASS); }
GM_HLE_INT (fn_80160070, A(0), 4) { lib_60070(GM_PASS); }
GM_HLE_INT (fn_80160080, A(0), 56) { lib_60080(GM_PASS); }
GM_HLE_INT (fn_80160110, A(0), 4) { lib_60110(GM_PASS); }
GM_HLE_INT (fn_80160180, A(0), 4) { lib_60180(GM_PASS); }
GM_HLE_INT (fn_80160190, A(0), 4, 0x8042A378u, 4, 0x8042A37Cu, 4, 0x8042A384u, 4, 0x8042A388u, 4, 0x8042A38Cu, 4) { lib_60190(GM_PASS); }
GM_HLE_INT (fn_80160230, A(0), 4) { lib_60230(GM_PASS); }
GM_HLE_INT (fn_80160240, A(0), 4, 0x8042A388u, 4, 0x8042A38Cu, 4) { lib_60240(GM_PASS); }
GM_HLE_INT (fn_801602D0, A(0), 4) { lib_602d0(GM_PASS); }
GM_HLE_INT (fn_80160300, A(0), 4, 0x8042A380u, 4) { lib_60300(GM_PASS); }
GM_HLE_INT (fn_801604B0, A(0), 48) { lib_604b0(GM_PASS); }
GM_HLE_INT (fn_80160540, A(0), 24) { lib_60540(GM_PASS); }
GM_HLE_INT (fn_801605A0, A(0), 4) { lib_605a0(GM_PASS); }
GM_HLE_INT (fn_801605B0, A(0), 38, 0x8042A378u, 4) { lib_605b0(GM_PASS); }
GM_HLE_INT (fn_80160800, A(0), 28, 0x8042A378u, 4) { lib_60800(GM_PASS); }
GM_HLE_INT (fn_801608B0, A(0), 4) { lib_608b0(GM_PASS); }
GM_HLE_INT (fn_80160910, A(0), 4) { lib_60910(GM_PASS); }
GM_HLE_INT (fn_80160930, A(0), 4) { lib_60930(GM_PASS); }
GM_HLE_INT (fn_80160990, A(0), 4) { lib_60990(GM_PASS); }
GM_HLE_INT (fn_801609D0, A(0), 4) { lib_609d0(GM_PASS); }
GM_HLE_INT (fn_80160A10, A(0), 4) { lib_60a10(GM_PASS); }
GM_HLE_INT (fn_80160A20, A(0), 4) { lib_60a20(GM_PASS); }
GM_HLE_INT (fn_80160A70, A(0), 4) { lib_60a70(GM_PASS); }
GM_HLE_INT (fn_80160AC0, A(0), 4) { lib_60ac0(GM_PASS); }
GM_HLE_INT (fn_80160AD0, A(0), 4) { lib_60ad0(GM_PASS); }
GM_HLE_INT (fn_80161060, A(0), 4) { lib_61060(GM_PASS); }
GM_HLE_INT (fn_801610B0, A(0), 4) { lib_610b0(GM_PASS); }
GM_HLE_INT (fn_80161120, A(0), 4) { lib_61120(GM_PASS); }
GM_HLE_INT (fn_80161440, A(0), 4, 0x8042A390u, 4, 0x8042A394u, 4) { lib_61440(GM_PASS); }
GM_HLE_INT (fn_80161740, A(0), 4) { lib_61740(GM_PASS); }
GM_HLE_INT (fn_80161920, A(0), 4) { lib_61920(GM_PASS); }
GM_HLE_INT (fn_801619B0, A(0), 16) { lib_619b0(GM_PASS); }
GM_HLE_INT (fn_80161A70, A(0), 2) { lib_61a70(GM_PASS); }
GM_HLE_INT (fn_80161D90, A(0), 4) { lib_61d90(GM_PASS); }
GM_HLE_INT (onExecute__7fBase_cFv, A(0), 4) { lib_fBase_c_onExecute(GM_PASS); }
GM_HLE_INT (heapCreated__7fBase_cFv, A(0), 4) { lib_fBase_c_heapCreated(GM_PASS); }
GM_HLE_INT (fn_80162ED0, A(0), 4) { lib_62ed0(GM_PASS); }
GM_HLE_INT (fn_80163180, A(0), 4, 0x8042A3C0u, 4, 0x8042ADC8u, 4) { lib_63180(GM_PASS); }
GM_HLE_INT (DrawAllLayoutsAfterXandBeforeY__Fii, A(0), 4) { lib_DrawAllLayoutsAfterXandBeforeY__Fii(GM_PASS); }
GM_HLE_INT (fn_801634D0, A(0), 4) { lib_634d0(GM_PASS); }
GM_HLE_INT (fn_80163520, A(0), 4) { lib_63520(GM_PASS); }
GM_HLE_INT (fn_801638E0, A(0), 152) { lib_638e0(GM_PASS); }
GM_HLE_INT (fn_801639A0, A(0), 100) { lib_639a0(GM_PASS); }
GM_HLE_INT (fn_80163A60, A(0), 4) { lib_63a60(GM_PASS); }
GM_HLE_INT (fn_80163A90, A(0), 116) { lib_63a90(GM_PASS); }
GM_HLE_INT (fn_80163B00, A(0), 4) { lib_63b00(GM_PASS); }
GM_HLE_INT (fn_80163C70, A(0), 4) { lib_63c70(GM_PASS); }
GM_HLE_INT (fn_80163D40, A(0), 4) { lib_63d40(GM_PASS); }
GM_HLE_INT (fn_80163E10, A(0), 4) { lib_63e10(GM_PASS); }
GM_HLE_INT (m2d__AnmResHandler_c__Load, A(0), 4) { lib_m2d__AnmResHandler_c__Load(GM_PASS); }
GM_HLE_INT (fn_80164990, A(0), 4) { lib_64990(GM_PASS); }
GM_HLE_INT (getEntryField28__Q23m3d8anmClrFv, A(0), 4) { lib_m3d_anmClrFv_getEntryField28(GM_PASS); }
GM_HLE_INT (fn_80166380, A(0), 4) { lib_66380(GM_PASS); }
GM_HLE_INT (getEntryField28__Q23m3d11anmTexPat_cFv, A(0), 4) { lib_m3d_anmTexPat_c_getEntryField28(GM_PASS); }
GM_HLE_INT (getEntryField28__Q23m3d11anmTexSrt_cFi, A(0), 4) { lib_m3d_anmTexSrt_c_getEntryField28(GM_PASS); }
GM_HLE_INT (getEntryField2C__Q23m3d11anmTexSrt_cFi, A(0), 4) { lib_m3d_anmTexSrt_c_getEntryField2C(GM_PASS); }
GM_HLE_INT (setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi, A(0), 4) { lib_m3d_anmVis_c_setup(GM_PASS); }
GM_HLE_INT (bind__Q23m3d8anmVis_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmVisb, A(0), 8) { lib_m3d_anmVis_c_bind(GM_PASS); }
GM_HLE_INT (internalBind__Q23m3d8anmVis_cFv, A(0), 4) { lib_m3d_anmVis_c_internalBind(GM_PASS); }
GM_HLE_INT (DoSomethingCameraRelatedWithEGGScreen__FiPQ23EGG6Screen, A(0), 4, 0x8042AED8u, 4) { lib_DoSomethingCameraRelatedWithEGGScreen__FiPQ23EGG6Screen(GM_PASS); }
GM_HLE_INT (fn_80169290, A(0), 4) { lib_69290(GM_PASS); }
GM_HLE_INT (fn_801693A0, A(0), 44) { lib_693a0(GM_PASS); }
GM_HLE_INT (fn_801693F0, A(0), 4) { lib_693f0(GM_PASS); }
GM_HLE_INT (fn_80169440, A(0), 4) { lib_69440(GM_PASS); }
GM_HLE_INT (fn_8016A4D0, A(0), 4) { lib_6a4d0(GM_PASS); }
GM_HLE_INT (fn_8016A6E0, A(0), 4) { lib_6a6e0(GM_PASS); }
GM_HLE_INT (fn_8016AA70, A(0), 4) { lib_6aa70(GM_PASS); }
GM_HLE_INT (fn_8016ABE0, A(0), 4) { lib_6abe0(GM_PASS); }
GM_HLE_INT (fn_8016AD30, A(0), 4) { lib_6ad30(GM_PASS); }
GM_HLE_INT (fn_8016AF50, A(0), 4) { lib_6af50(GM_PASS); }
GM_HLE_INT (fn_8016AF90, A(0), 4) { lib_6af90(GM_PASS); }
GM_HLE_INT (fn_8016AFD0, A(0), 4) { lib_6afd0(GM_PASS); }
GM_HLE_INT (fn_8016B010, A(0), 4) { lib_6b010(GM_PASS); }
GM_HLE_INT (fn_8016B050, A(0), 4) { lib_6b050(GM_PASS); }
GM_HLE_INT (StoreCompressionClassList, A(0), 4, 0x8042A410u, 4, 0x8042A414u, 4) { lib_StoreCompressionClassList(GM_PASS); }
GM_HLE_INT (fn_8016B0A0, A(0), 4) { lib_6b0a0(GM_PASS); }
GM_HLE_INT (fn_8016B0B0, A(0), 4) { lib_6b0b0(GM_PASS); }
GM_HLE_INT (fn_8016B0F0, A(0), 4) { lib_6b0f0(GM_PASS); }
GM_HLE_INT (fn_8016B130, A(0), 4) { lib_6b130(GM_PASS); }
GM_HLE_INT (fn_8016B170, A(0), 4) { lib_6b170(GM_PASS); }
GM_HLE_INT (fn_8016B180, A(0), 4) { lib_6b180(GM_PASS); }
GM_HLE_INT (fn_8016B190, A(0), 4) { lib_6b190(GM_PASS); }
GM_HLE_INT (fn_8016B1C0, A(0), 4) { lib_6b1c0(GM_PASS); }
GM_HLE_INT (fn_8016B210, A(0), 4) { lib_6b210(GM_PASS); }
GM_HLE_INT (fn_8016B220, A(0), 4, 0x8042A418u, 4, 0x8042A41Cu, 4, 0x8042A420u, 4, 0x8042A424u, 4) { lib_6b220(GM_PASS); }
GM_HLE_INT (fn_8016B2A0, A(0), 4, 0x8042A429u, 4) { lib_6b2a0(GM_PASS); }
GM_HLE_INT (fn_8016B400, A(0), 4) { lib_6b400(GM_PASS); }
GM_HLE_INT (fn_8016B410, A(0), 4) { lib_6b410(GM_PASS); }
GM_HLE_INT (fn_8016B440, A(0), 4) { lib_6b440(GM_PASS); }
GM_HLE_INT (fn_8016B4A0, A(0), 4) { lib_6b4a0(GM_PASS); }
GM_HLE_INT (fn_8016B4B0, A(0), 4) { lib_6b4b0(GM_PASS); }
GM_HLE_INT (fn_8016B4C0, A(0), 4) { lib_6b4c0(GM_PASS); }
GM_HLE_INT (fn_8016B4D0, A(0), 9) { lib_6b4d0(GM_PASS); }
GM_HLE_INT (waitDone__14mDvd_command_cCFv, A(0), 4) { lib_mDvd_command_c_waitDone(GM_PASS); }
GM_HLE_INT (fn_8016B540, A(0), 32, 0x8042A42Cu, 4) { lib_6b540(GM_PASS); }
GM_HLE_INT (fn_8016B590, A(0), 4) { lib_6b590(GM_PASS); }
GM_HLE_INT (fn_8016B5A0, A(0), 4) { lib_6b5a0(GM_PASS); }
GM_HLE_INT (fn_8016B5B0, A(0), 4) { lib_6b5b0(GM_PASS); }
GM_HLE_INT (fn_8016B5C0, A(0), 32) { lib_6b5c0(GM_PASS); }
GM_HLE_INT (fn_8016B670, A(0), 32) { lib_6b670(GM_PASS); }
GM_HLE_INT (fn_8016B730, A(0), 4) { lib_6b730(GM_PASS); }
GM_HLE_INT (fn_8016B770, A(0), 4) { lib_6b770(GM_PASS); }
GM_HLE_INT (fn_8016B7C0, A(0), 9) { lib_6b7c0(GM_PASS); }
GM_HLE_INT (destroy__14mDvd_command_cFv, A(0), 4) { lib_mDvd_command_c_destroy(GM_PASS); }
GM_HLE_INT (fn_8016B800, A(0), 4) { lib_6b800(GM_PASS); }
GM_HLE_INT (fn_8016B860, A(0), 24) { lib_6b860(GM_PASS); }
GM_HLE_INT (create__15mDvd_callback_cFPFPv_PvPv, A(0), 4) { lib_mDvd_callback_c_create(GM_PASS); }
GM_HLE_INT (createOrDie__15mDvd_callback_cFPFPv_PvPv, A(0), 4) { lib_mDvd_callback_c_createOrDie(GM_PASS); }
GM_HLE_INT (fn_8016B960, A(0), 24) { lib_6b960(GM_PASS); }
GM_HLE_INT (fn_8016B9C0, A(0), 4) { lib_6b9c0(GM_PASS); }
GM_HLE_INT (fn_8016BA20, A(0), 28) { lib_6ba20(GM_PASS); }
GM_HLE_INT (TryAndFindCompressedFile, A(0), 4) { lib_TryAndFindCompressedFile(GM_PASS); }
GM_HLE_INT (fn_8016BC10, A(0), 4, 0x8042A428u, 4) { lib_6bc10(GM_PASS); }
GM_HLE_INT (fn_8016BC20, A(0), 4) { lib_6bc20(GM_PASS); }
GM_HLE_INT (fn_8016BC30, A(0), 4) { lib_6bc30(GM_PASS); }
GM_HLE_INT (fn_8016BCB0, A(0), 4) { lib_6bcb0(GM_PASS); }
GM_HLE_INT (create__22mDvd_mountMemArchive_cFPCcUcPQ23EGG4Heap, A(0), 4) { lib_mDvd_mountMemArchive_c_create(GM_PASS); }
GM_HLE_INT (fn_8016BD60, A(0), 28) { lib_6bd60(GM_PASS); }
GM_HLE_INT (getArcBinary__22mDvd_mountMemArchive_cCFv, A(0), 4) { lib_mDvd_mountMemArchive_c_getArcBinary(GM_PASS); }
GM_HLE_INT (fn_8016BE80, A(0), 20) { lib_6be80(GM_PASS); }
GM_HLE_INT (fn_8016BEF0, A(0), 32) { lib_6bef0(GM_PASS); }
GM_HLE_INT (create__16mDvd_toMainRam_cFPCcUcPQ23EGG4Heap, A(0), 4) { lib_mDvd_toMainRam_c_create(GM_PASS); }
GM_HLE_INT (fn_8016C010, A(0), 4) { lib_6c010(GM_PASS); }
GM_HLE_INT (fn_8016C070, A(0), 28) { lib_6c070(GM_PASS); }
GM_HLE_INT (fn_8016C110, A(0), 4) { lib_6c110(GM_PASS); }
GM_HLE_INT (fn_8016C130, A(0), 4) { lib_6c130(GM_PASS); }
GM_HLE_INT (fn_8016C190, A(0), 4) { lib_6c190(GM_PASS); }
GM_HLE_INT (fn_8016C270, A(0), 4) { lib_6c270(GM_PASS); }
GM_HLE_INT (fn_8016C2B0, A(0), 4) { lib_6c2b0(GM_PASS); }
GM_HLE_INT (fn_8016C2C0, A(0), 4) { lib_6c2c0(GM_PASS); }
GM_HLE_INT (fn_8016C300, A(0), 4) { lib_6c300(GM_PASS); }
GM_HLE_INT (fn_8016C310, A(0), 4) { lib_6c310(GM_PASS); }
GM_HLE_INT (fn_8016C350, A(0), 4) { lib_6c350(GM_PASS); }
GM_HLE_INT (fn_8016C360, A(0), 4) { lib_6c360(GM_PASS); }
GM_HLE_INT (fn_8016C3A0, A(0), 4) { lib_6c3a0(GM_PASS); }
GM_HLE_INT (fn_8016C3B0, A(0), 4) { lib_6c3b0(GM_PASS); }
GM_HLE_INT (fn_8016C3F0, A(0), 4) { lib_6c3f0(GM_PASS); }
GM_HLE_INT (fn_8016C400, A(0), 4, 0x8042A430u, 4) { lib_6c400(GM_PASS); }
GM_HLE_INT (fn_8016C4A0, A(0), 4) { lib_6c4a0(GM_PASS); }
GM_HLE_INT (fn_8016C5A0, A(0), 4) { lib_6c5a0(GM_PASS); }
GM_HLE_INT (fn_8016C5C0, A(0), 4) { lib_6c5c0(GM_PASS); }
GM_HLE_INT (fn_8016C6F0, A(0), 4) { lib_6c6f0(GM_PASS); }
GM_HLE_INT (fn_8016C730, A(0), 4) { lib_6c730(GM_PASS); }
GM_HLE_INT (isActive__Q23mEf13levelEffect_cFv, A(0), 4) { lib_mEf_levelEffect_c_isActive(GM_PASS); }
GM_HLE_INT (fn_8016C7F0, A(0), 4) { lib_6c7f0(GM_PASS); }
GM_HLE_INT (fn_8016C820, A(0), 4) { lib_6c820(GM_PASS); }
GM_HLE_INT (fn_8016C830, A(0), 4) { lib_6c830(GM_PASS); }
GM_HLE_INT (fn_8016C850, A(0), 4) { lib_6c850(GM_PASS); }
GM_HLE_INT (createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, 0, 0) { lib_mEf_createEffect(GM_PASS); }
GM_HLE_INT (reset__Q23mEf8effect_cFv, A(0), 4) { lib_mEf_effect_c_reset(GM_PASS); }
GM_HLE_INT (createEffect__Q23mEf8effect_cFPCci, A(0), EF_LV_USED + 1) { lib_mEf_effect_c_createEffect(GM_PASS); }
GM_HLE_INT (fn_8016C9E0, A(0), 4) { lib_6c9e0(GM_PASS); }
GM_HLE_INT (createEffect__Q23mEf8effect_cFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, A(0), EF_LV_USED + 1) { lib_mEf_effect_c_createEffect_2(GM_PASS); }
GM_HLE_INT (createEffect__Q23mEf8effect_cFPCcUlPC6mMtx_c, A(0), EF_LV_USED + 1) { lib_mEf_effect_c_createEffect_3(GM_PASS); }
GM_HLE_INT (vfac__Q23mEf8effect_cFv, A(0), 4) { lib_mEf_effect_c_vfac(GM_PASS); }
GM_HLE_INT (vfa8__Q23mEf8effect_cFv, A(0), 4) { lib_mEf_effect_c_vfa8(GM_PASS); }
GM_HLE_INT (follow__Q23mEf8effect_cFPC7mVec3_cPC7mAng3_cPC7mVec3_c, A(0), 4) { lib_mEf_effect_c_follow(GM_PASS); }
GM_HLE_INT (follow__Q23mEf8effect_cFPC6mMtx_c, A(0), 4) { lib_mEf_effect_c_follow_2(GM_PASS); }
GM_HLE_INT (copyExEffectParam__Q23mEf8effect_cFv, A(0), 4) { lib_mEf_effect_c_copyExEffectParam(GM_PASS); }
GM_HLE_INT (fn_8016D090, A(0), 4) { lib_6d090(GM_PASS); }
GM_HLE_INT (fn_8016D120, A(0), 4) { lib_6d120(GM_PASS); }
GM_HLE_INT (createEffect__Q23mEf13levelEffect_cFPCci, A(0), EF_LV_USED + 1, MEF_LEVEL_LIST, 12) { lib_mEf_levelEffect_c_createEffect(GM_PASS); }
GM_HLE_INT (createEffect__Q23mEf13levelEffect_cFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, A(0), EF_LV_USED + 1, MEF_LEVEL_LIST, 12) { lib_mEf_levelEffect_c_createEffect_2(GM_PASS); }
GM_HLE_INT (createEffect__Q23mEf13levelEffect_cFPCcUlPC6mMtx_c, A(0), EF_LV_USED + 1, MEF_LEVEL_LIST, 12) { lib_mEf_levelEffect_c_createEffect_3(GM_PASS); }
GM_HLE_INT (fn_8016D3C0, A(0), 4) { lib_6d3c0(GM_PASS); }
GM_HLE_INT (update__Q23mEf13levelEffect_cFv, A(0), 4) { lib_mEf_levelEffect_c_update(GM_PASS); }
GM_HLE_INT (cleanup__Q23mEf13levelEffect_cFv, A(0), 285) { lib_mEf_levelEffect_c_cleanup(GM_PASS); }
GM_HLE_INT (fade__Q23mEf13levelEffect_cFv, A(0), 296) { lib_mEf_levelEffect_c_fade(GM_PASS); }
GM_HLE_INT (kill__Q23mEf13levelEffect_cFv, A(0), 296) { lib_mEf_levelEffect_c_kill(GM_PASS); }
GM_HLE_INT (follow__Q23mEf13levelEffect_cFPC7mVec3_cPC7mAng3_cPC7mVec3_c, A(0), 286) { lib_mEf_levelEffect_c_follow(GM_PASS); }
GM_HLE_INT (follow__Q23mEf13levelEffect_cFPC6mMtx_c, A(0), 286) { lib_mEf_levelEffect_c_follow_2(GM_PASS); }
GM_HLE_INT (fn_8016D630, A(0), 4) { lib_6d630(GM_PASS); }
GM_HLE_INT (fn_8016D640, A(0), 4) { lib_6d640(GM_PASS); }
GM_HLE_INT (fn_8016D810, A(0), 4) { lib_6d810(GM_PASS); }
GM_HLE_INT (fn_8016D820, A(0), 300) { lib_6d820(GM_PASS); }
GM_HLE_INT (fn_8016D8A0, A(0), 310) { lib_6d8a0(GM_PASS); }
GM_HLE_INT (fn_8016D8E0, A(0), 40) { lib_6d8e0(GM_PASS); }
GM_HLE_INT (fn_8016D9A0, A(0), 40) { lib_6d9a0(GM_PASS); }
GM_HLE_INT (fn_8016DA50, A(0), 4) { lib_6da50(GM_PASS); }
GM_HLE_INT (fn_8016DA60, A(0), 4) { lib_6da60(GM_PASS); }
GM_HLE_INT (fn_8016DCA0, A(0), 4) { lib_6dca0(GM_PASS); }
GM_HLE_INT (fn_8016E8E0, A(0), 4) { lib_6e8e0(GM_PASS); }
GM_HLE_INT (fn_8016E9F0, A(0), 4) { lib_6e9f0(GM_PASS); }
GM_HLE_INT (applyRotationZYX__4mMtxFPsPsPs, A(0), 4) { lib_mMtx_applyRotationZYX(GM_PASS); }
GM_HLE_INT (fn_8016F050, A(0), 4) { lib_6f050(GM_PASS); }
GM_HLE_INT (zero__4mMtxFv, A(0), 48) { lib_mMtx_zero(GM_PASS); }
GM_HLE_INT (create__4mPadFv, A(0), 4, 0x8042A460u, 4) { lib_mPad_create(GM_PASS); }
GM_HLE_INT (beginPad__4mPadFv, A(0), 4, 0x8042A468u, 4, 0x8042A470u, 4, 0x8042A47Cu, 4) { lib_selftest(GM_PASS); lib_mPad_beginPad(GM_PASS); }
GM_HLE_INT (endPad__4mPadFv, A(0), 4) { lib_mPad_endPad(GM_PASS); }
GM_HLE_INT (fn_8016F430, A(0), 4, 0x8042A464u, 4, 0x8042A468u, 4) { lib_6f430(GM_PASS); }
GM_HLE_INT (fn_8016F460, A(0), 4) { lib_6f460(GM_PASS); }
GM_HLE_INT (fn_8016F490, A(0), 4) { lib_6f490(GM_PASS); }
GM_HLE_INT (fn_8016F500, A(0), 4) { lib_6f500(GM_PASS); }
GM_HLE_INT (fn_8016F550, A(0), 4) { lib_6f550(GM_PASS); }
GM_HLE_INT (fn_8016F590, A(0), 4) { lib_6f590(GM_PASS); }
GM_HLE_INT (fn_8016F5D0, A(0), 4) { lib_6f5d0(GM_PASS); }
GM_HLE_INT (_Z8WpadShiti, A(0), 4, 0x8042A478u, 4) { lib__Z8WpadShiti(GM_PASS); }
GM_HLE_INT (fn_8016F660, A(0), 4) { lib_6f660(GM_PASS); }
GM_HLE_INT (fn_8016F670, A(0), 4) { lib_6f670(GM_PASS); }
GM_HLE_INT (fn_8016F6D0, A(0), 4) { lib_6f6d0(GM_PASS); }
GM_HLE_INT (fn_8016F6E0, A(0), 4) { lib_6f6e0(GM_PASS); }
GM_HLE_INT (fn_8016F720, A(0), 4) { lib_6f720(GM_PASS); }
GM_HLE_INT (fn_8016F740, A(0), 21) { lib_6f740(GM_PASS); }
GM_HLE_INT (fn_8016F790, A(0), 4) { lib_6f790(GM_PASS); }
GM_HLE_INT (fn_8016F7D0, A(0), 22) { lib_6f7d0(GM_PASS); }
GM_HLE_INT (fn_8016F830, A(0), 8) { lib_6f830(GM_PASS); }
GM_HLE_INT (fn_8016F840, A(0), 4) { lib_6f840(GM_PASS); }
GM_HLE_INT (fn_8016F850, A(0), 21) { lib_6f850(GM_PASS); }
GM_HLE_INT (fn_8016F860, A(0), 4) { lib_6f860(GM_PASS); }
GM_HLE_INT (fn_8016F870, A(0), 4) { lib_6f870(GM_PASS); }
GM_HLE_INT (fn_8016F980, A(0), 4) { lib_6f980(GM_PASS); }
GM_HLE_INT (fn_8016FA10, A(0), 4) { lib_6fa10(GM_PASS); }
GM_HLE_INT (fn_8016FC70, A(0), 4) { lib_6fc70(GM_PASS); }
GM_HLE_INT (fn_8016FD30, A(0), 4) { lib_6fd30(GM_PASS); }
GM_HLE_INT (fn_8016FE20, A(0), 4) { lib_6fe20(GM_PASS); }
GM_HLE_INT (fn_8016FE30, A(0), 4) { lib_6fe30(GM_PASS); }
GM_HLE_INT (fn_8016FE40, A(0), 4) { lib_6fe40(GM_PASS); }
GM_HLE_INT (fn_8016FE90, A(0), 4) { lib_6fe90(GM_PASS); }
GM_HLE_INT (fn_8016FED0, A(0), 21) { lib_6fed0(GM_PASS); }
GM_HLE_INT (fn_8016FF20, A(0), 4) { lib_6ff20(GM_PASS); }
GM_HLE_INT (fn_8016FF60, A(0), 22) { lib_6ff60(GM_PASS); }
GM_HLE_INT (fn_8016FFC0, A(0), 8) { lib_6ffc0(GM_PASS); }
GM_HLE_INT (fn_8016FFD0, A(0), 4) { lib_6ffd0(GM_PASS); }
GM_HLE_INT (fn_8016FFE0, A(0), 21) { lib_6ffe0(GM_PASS); }
GM_HLE_INT (fn_8016FFF0, A(0), 4) { lib_6fff0(GM_PASS); }
GM_HLE_INT (fn_80170000, A(0), 4) { lib_70000(GM_PASS); }
GM_HLE_INT (fn_80170110, A(0), 4) { lib_70110(GM_PASS); }
GM_HLE_INT (fn_801701A0, A(0), 4) { lib_701a0(GM_PASS); }
GM_HLE_INT (fn_80170410, A(0), 4) { lib_70410(GM_PASS); }
GM_HLE_INT (fn_801704D0, A(0), 4) { lib_704d0(GM_PASS); }
GM_HLE_INT (fn_801705C0, A(0), 4) { lib_705c0(GM_PASS); }
GM_HLE_INT (fn_801705D0, A(0), 4) { lib_705d0(GM_PASS); }
GM_HLE_INT (fn_801705E0, A(0), 4) { lib_705e0(GM_PASS); }
GM_HLE_INT (fn_80170630, A(0), 4) { lib_70630(GM_PASS); }
GM_HLE_INT (fn_80170670, A(0), 32) { lib_70670(GM_PASS); }
GM_HLE_INT (fn_801706E0, A(0), 4) { lib_706e0(GM_PASS); }
GM_HLE_INT (fn_80170700, A(0), 4) { lib_70700(GM_PASS); }
GM_HLE_INT (fn_80170730, A(0), 4) { lib_70730(GM_PASS); }
GM_HLE_INT (fn_801707E0, A(0), 40) { lib_707e0(GM_PASS); }
GM_HLE_INT (fn_80170830, A(0), 4) { lib_70830(GM_PASS); }
GM_HLE_INT (fn_80170900, A(0), 4) { lib_70900(GM_PASS); }
GM_HLE_INT (fn_80170940, A(0), 4) { lib_70940(GM_PASS); }
GM_HLE_INT (fn_80170A90, A(0), 12) { lib_70a90(GM_PASS); }
GM_HLE_INT (fn_80170B40, A(0), 12) { lib_70b40(GM_PASS); }
GM_HLE_INT (fn_80170C50, A(0), 88) { lib_70c50(GM_PASS); }
GM_HLE_INT (fn_80170CD0, A(0), 4) { lib_70cd0(GM_PASS); }
GM_HLE_INT (fn_80170D30, A(0), 88) { lib_70d30(GM_PASS); }
GM_HLE_INT (fn_80170D40, A(0), 69) { lib_70d40(GM_PASS); }
GM_HLE_INT (fn_80170D80, A(0), 69) { lib_70d80(GM_PASS); }
GM_HLE_INT (fn_80170E60, A(0), 4) { lib_70e60(GM_PASS); }
GM_HLE_INT (fn_80170F40, A(0), 4) { lib_70f40(GM_PASS); }
GM_HLE_INT (fn_801713C0, A(0), 29) { lib_713c0(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=eadlib)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses stored, no
   float arguments) over a scratch object whose words are small numbers or pointers into the scratch
   (the low 128 KB, where a small number used as a pointer lands, compared and put back too); run once,
   from mPad::beginPad. */
#define LIB_SCRATCH          0x80380000u
#define LIB_SCRATCH_LEN      0x2000
#define LIB_S_PTR            (LIB_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define LIB_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define LIB_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define LIB_LOWMEM_LEN       0x20000
static const gm_test_t lib_tests[] = {
    GM_TEST(fn_8015F560, 0, "ii"), GM_TEST(fn_8015F6D0, 0, "!"), GM_TEST(fn_8015FFE0, 0, "!"),
    GM_TEST(fn_8015FFF0, 0, "!"), GM_TEST(fn_80160000, 0, "!"), GM_TEST(fn_80160010, 0, "!"),
    GM_TEST(fn_80160050, 0, "!"), GM_TEST(fn_80160060, 0, "!"), GM_TEST(fn_80160070, 0, "!"),
    GM_TEST(fn_80160180, 0, ""), GM_TEST(fn_801605A0, 0, "!"), GM_TEST(fn_80160910, 0, ""),
    GM_TEST(fn_80160A10, 0, "!"), GM_TEST(fn_80160AC0, 0, "!"), GM_TEST(fn_80161740, 0, "!"),
    GM_TEST(fn_80161D90, 0, "!"), GM_TEST(onExecute__7fBase_cFv, 0, "!"),
    GM_TEST(heapCreated__7fBase_cFv, 0, "!"), GM_TEST(getEntryField28__Q23m3d8anmClrFv, 0, "i"),
    GM_TEST(fn_80166380, 0, "i"), GM_TEST(getEntryField28__Q23m3d11anmTexPat_cFv, 0, "i"),
    GM_TEST(getEntryField28__Q23m3d11anmTexSrt_cFi, 0, "i"), GM_TEST(fn_8016B170, 0, "!"),
    GM_TEST(fn_8016B180, 0, "!"), GM_TEST(fn_8016B4C0, 0, "!"), GM_TEST(fn_8016B5B0, 0, ""),
    GM_TEST(fn_8016B7C0, 0, "!i"), GM_TEST(fn_8016BC20, 0, "!"),
    GM_TEST(getArcBinary__22mDvd_mountMemArchive_cCFv, 0, ""), GM_TEST(fn_8016C2B0, 0, "!"),
    GM_TEST(fn_8016C300, 0, "!"), GM_TEST(fn_8016C350, 0, "!"), GM_TEST(fn_8016C3A0, 0, "!"),
    GM_TEST(fn_8016C3F0, 0, "!"), GM_TEST(isActive__Q23mEf13levelEffect_cFv, 0, ""),
    GM_TEST(fn_8016C820, 0, "!"), GM_TEST(fn_8016D630, 0, "!"), GM_TEST(fn_8016D810, 0, "!"),
    GM_TEST(fn_8016D8A0, 0, "!i"), GM_TEST(zero__4mMtxFv, 0, "!i"), GM_TEST(fn_8016F460, 0, ""),
    GM_TEST(fn_8016F490, 0, "!ii"), GM_TEST(fn_8016F500, 0, "!i"), GM_TEST(fn_8016F660, 0, "!"),
    GM_TEST(fn_8016F6D0, 0, "!"), GM_TEST(fn_8016F830, 0, "!ii"), GM_TEST(fn_8016F840, 0, ""),
    GM_TEST(fn_8016F850, 0, "!ii"), GM_TEST(fn_8016F860, 0, ""), GM_TEST(fn_8016FFC0, 0, "!ii"),
    GM_TEST(fn_8016FFD0, 0, ""), GM_TEST(fn_8016FFE0, 0, "!ii"), GM_TEST(fn_8016FFF0, 0, ""),
    GM_TEST(fn_80170670, 0, "iiii"), GM_TEST(fn_801706E0, 0, "ii"), GM_TEST(fn_80170700, 0, "ii"),
    GM_TEST(fn_80170D30, 0, "!iiii"), GM_TEST(fn_80170D40, 0, "!ii"),
};
static void lib_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < LIB_SCRATCH_LEN; a += 4)
        gm_set_u32(LIB_SCRATCH + a, gm_rand() % 2 ? LIB_SCRATCH + (gm_rand() % LIB_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t lib_arg(char k) {
    if (k == 'P') return LIB_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void lib_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("eadlib")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { LIB_S_PTR, LIB_SCRATCH_LEN - 0x1000, LIB_SCRATCH, 0x1000, LIB_LOWMEM, LIB_LOWMEM_LEN };
    const gm_selftest_t t = { "eadlib", lib_tests, (int)(sizeof lib_tests / sizeof *lib_tests), 300, r, 3, lib_randomize, lib_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
