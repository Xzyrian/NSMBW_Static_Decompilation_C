/* gm_sdk_gx_mtx.c - the RVL SDK's matrix library (MTX / VEC / QUAT) and graphics library (GX) as register-exact
 * natives (track B, gm.h, docs/DECOMP.md; STOCK.md stage 7): 0x801C04D0-0x801CA680.
 *
 * MTX / VEC / QUAT: the paired-single functions (PSMTX*, PSVEC*) and the C ones (C_MTXLookAt, the frustum /
 * perspective / ortho projections and their light-texture versions, C_VECHalfAngle, C_QUATMtx, C_QUATSlerp).
 * The paired singles stay the recompiler's own operations (psq_l / psq_st with GQR0, frsp of both halves), in
 * the original's order, so every result is the Wii's bit for bit. Already native elsewhere and not repeated:
 * PSMTXCopy, PSMTXConcat, PSMTXConcatArray (rt_sdk_mtx.c, vector code).
 *
 * GX: init and shutdown, the fifo's records, the vertex descriptors and formats, geometry, the frame-buffer
 * copies, lights, textures and TLUTs, indirect stages, TEV, the pixel engine, display lists, transforms, the
 * performance counters. They write the command fifo (0xCC008000, the write-gather pipe) that the renderer
 * parses: every native writes the same bytes, in the same order, with the same shadow state in __GXData (the
 * BP / CP / XF register copies, the dirty bits). The fifo's own plumbing stays the port's (rt_gx.c, left
 * alone): GXSetCPUFifo / GXSetGPFifo, __GXFifoInit, the save-fifo helper (0x801C32E0), GXGetGPStatus, the
 * write-gather setup (0x801C4B70), the token / finish interrupt handlers, GXSetTexCopySrc, GXCopyDisp
 * (0x801C6150), GXSetProjection, GXSetViewport, GXSetScissor. The natives here that those call (CPGPLinkCheck,
 * the CP interrupt handler, the fifo getters) run under them as before.
 *
 * Most of these run every frame, many hundreds of times (GXLoadTexMtxImm, GXLoadTexObj, the TEV setters):
 * straight translations, no helpers on their paths.
 *
 * The last function, __DVDFSInit (0x801CA650), is the DVD library's (the next range starts after it); it is
 * here because the range holds it.
 *
 * Names: the symbol map's where it has them, else the SDK's by what the function does and what calls it,
 * marked "(by use)". Five of the map's names are wrong for the bodies (0x801C1570 is C_VECHalfAngle,
 * 0x801C4FD0 GXPokeAlphaUpdate, 0x801C71E0 GXGetTexObjWidth, 0x801C7710 GXSetTexRegionCallback, and
 * 0x801C1650 is PSVECSquareDistance): the entries keep the map's names (hle_funcs.txt), the C names say what
 * the function is.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (if / else, for (;;) loops with
 * GM_LOOP() on every edge the PowerPC code branches back on, switch for the jump tables, no jumps), checked
 * against the PowerPC control flow (the same statements, conditions, polls and returns in the same order on
 * every path); GXSetGPMetric by hand (its two jump tables, one switch each). Register-exact (gm_i2.h,
 * RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (library code: its variables are part of a save state) */

/* ---- sizes of what the entries may change (GM_HLE_INT's ranges) */
#define GM_NO_RANGE         0, 0    /* (changes no memory: a getter, or only hardware registers) */
#define GXDATA_SIZE         0x600   /* GXData: what __GXData points to */
#define GX_VARS_SIZE        0x60    /* the library's sbss, 0x8042A890-0x8042A8F0 */
#define GX_FIFOS_SIZE       0x48    /* the GP's and the CPU's fifo records (bss) */
#define GX_DL_STATE_SIZE    0x700   /* the display list's fifo, the saved GXData, the old CPU fifo (bss) */
#define FIFOOBJ_SIZE        128     /* GXFifoObj */
#define MTX34_SIZE          48
#define MTX44_SIZE          64
#define VEC_SIZE            12
#define QUAT_SIZE           16
#define TEXOBJ_SIZE         32      /* GXTexObj */
#define TLUTOBJ_SIZE        12      /* GXTlutObj */
#define TEXREGION_SIZE      16      /* GXTexRegion / GXTlutRegion */
#define LIGHTOBJ_SIZE       64      /* GXLightObj */
#define VTX_DESC_LIST_SIZE  0xD8    /* GXVtxDescList[27] */
#define VTX_FMT_LIST_SIZE   0x110   /* GXVtxAttrFmtList[17] */
#define FOGADJ_SIZE         20      /* GXFogAdjTable: 10 u16 */
#define PROJV_SIZE          28      /* the projection: the type and 6 floats */
#define VIEWPORTV_SIZE      24      /* the viewport: 6 floats */

/* ---- GXSetGPMetric's registers and commands */
#define GX_FIFO_HI          0xCC010000u     /* (the write-gather pipe is GX_FIFO_HI - 32768) */
#define GX_CMD_LOAD_CP      8
#define GX_CMD_LOAD_XF      16
#define GX_CMD_LOAD_BP      97
#define XF_PERF0            4102    /* the XF's perf0 select (0x1006) */
#define CP_PERF_SEL         32      /* the CP's register 0x20: perf select */
#define CP_REG_PERF_SEL     6       /* __cpReg[3]: the CP's counter select */
#define GXD_BP_SENT_NOT     2       /* GXData: bpSentNot (u16) */
#define GXD_PERF0           1516    /* GXData: perf0 */
#define GXD_PERF1           1520    /* GXData: perf1 */
#define GXD_PERF_SEL        1524    /* GXData: the CP perf select's shadow */
#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */

/* ---- addresses: the symbol map's names (config/symbols.txt) where it has them, by use where they are
   clear, the rest D_<address> with its section (by use) */
#define D_80000038                       0x80000038u /* (by use) */
#define D_800000F8                       0x800000F8u /* (by use) */
#define FN_GX_DEFAULT_TEX_REGION_CB      0x801C19F0u /* __GXDefaultTexRegionCallback (a function pointer) */
#define FN___GXDEFAULTTLUTREGIONCALLBACK 0x801C1AE0u /* __GXDefaultTlutRegionCallback (a function pointer) */
#define FN_GXTOKENINTERRUPTHANDLER       0x801C5120u /* GXTokenInterruptHandler (a function pointer) */
#define FN_GXFINISHINTERRUPTHANDLER      0x801C5200u /* GXFinishInterruptHandler (a function pointer) */
#define D_802F6AD0                       0x802F6AD0u /* (rodata, by use) */
#define D_802F6AD0_4                     0x802F6AD4u /* D_802F6AD0 + 0x4 */
#define D_802F6AD0_8                     0x802F6AD8u /* D_802F6AD0 + 0x8 */
#define D_80340BE0                       0x80340BE0u /* (data, by use) */
#define D_80340BE0_60                    0x80340C40u /* D_80340BE0 + 0x60 */
#define D_80340BE0_80                    0x80340C60u /* D_80340BE0 + 0x80 */
#define D_80340BE0_150                   0x80340D30u /* D_80340BE0 + 0x150 */
#define GXTEXREGIONADDRTABLE             0x80340D50u /* GXTexRegionAddrTable */
#define GXSHUTDOWNFUNCINFO               0x80340E10u /* GXShutdownFuncInfo */
#define D_80340E20                       0x80340E20u /* (data, by use) */
#define D_80340E38                       0x80340E38u /* (data, by use) */
#define JUMPTABLE_80340E50               0x80340E50u /* a jump table */
#define JUMPTABLE_80340EB8               0x80340EB8u /* a jump table */
#define JUMPTABLE_80340F20               0x80340F20u /* a jump table */
#define JUMPTABLE_80340F88               0x80340F88u /* a jump table */
#define JUMPTABLE_80340FCC               0x80340FCCu /* a jump table */
#define JUMPTABLE_80341010               0x80341010u /* a jump table */
#define JUMPTABLE_80341054               0x80341054u /* a jump table */
#define D_803410A8                       0x803410A8u /* (data, by use) */
#define D_80341120                       0x80341120u /* (data, by use) */
#define D_8034115C                       0x8034115Cu /* (data, by use) */
#define D_80341198                       0x80341198u /* (data, by use) */
#define JUMPTABLE_803411D8               0x803411D8u /* a jump table */
#define JUMPTABLE_803412CC               0x803412CCu /* a jump table */
#define JUMPTABLE_803413C0               0x803413C0u /* a jump table */
#define D_80341400                       0x80341400u /* (data, by use) */
#define D_80341400_14                    0x80341414u /* D_80341400 + 0x14 */
#define D_80341400_28                    0x80341428u /* D_80341400 + 0x28 */
#define D_80341400_3C                    0x8034143Cu /* D_80341400 + 0x3C */
#define D_80341450                       0x80341450u /* (data, by use) */
#define D_80341478                       0x80341478u /* (data, by use) */
#define JUMPTABLE_80341498               0x80341498u /* GXSetGPMetric's perf1 table */
#define JUMPTABLE_803414F0               0x803414F0u /* GXSetGPMetric's perf0 table */
#define FIFOOBJ                          0x8038FB80u /* FifoObj */
#define GX_FIFO_OBJ                      0x8038FB80u /* FifoObj: GXInit's fifo (bss) */
#define GX_GP_FIFO                       0x80390200u /* GPFifo (bss, by use) */
#define GX_GP_FIFO_4                     0x80390204u /* GX_GP_FIFO + 0x4 */
#define GX_GP_FIFO_14                    0x80390214u /* GX_GP_FIFO + 0x14 */
#define GX_GP_FIFO_18                    0x80390218u /* GX_GP_FIFO + 0x18 */
#define GX_GP_FIFO_1C                    0x8039021Cu /* GX_GP_FIFO + 0x1C */
#define GX_CPU_FIFO                      0x80390224u /* CPUFifo (bss, by use) */
#define GX_CPU_FIFO_4                    0x80390228u /* GX_CPU_FIFO + 0x4 */
#define GX_CPU_FIFO_8                    0x8039022Cu /* GX_CPU_FIFO + 0x8 */
#define GX_CPU_FIFO_C                    0x80390230u /* GX_CPU_FIFO + 0xC */
#define GX_CPU_FIFO_10                   0x80390234u /* GX_CPU_FIFO + 0x10 */
#define GX_CPU_FIFO_14                   0x80390238u /* GX_CPU_FIFO + 0x14 */
#define GX_CPU_FIFO_18                   0x8039023Cu /* GX_CPU_FIFO + 0x18 */
#define GX_CPU_FIFO_1C                   0x80390240u /* GX_CPU_FIFO + 0x1C */
#define GX_CPU_FIFO_20                   0x80390244u /* GX_CPU_FIFO + 0x20 */
#define D_80390248                       0x80390248u /* (bss, by use) */
#define D_80390320                       0x80390320u /* (bss, by use) */
#define GX_DL_FIFO                       0x803904D0u /* DisplayListFifo (bss, by use) */
#define GX_SAVED_DATA                    0x80390550u /* __savedGXdata: GXData saved by GXBeginDisplayList (bss, by use) */
#define GX_OLD_CPU_FIFO                  0x80390B50u /* OldCPUFifo (bss, by use) */
#define __GXVERSION                      0x804295A8u /* __GXVersion */
#define D_804295B0                       0x804295B0u /* (sdata, by use) */
#define D_804295B4                       0x804295B4u /* (sdata, by use) */
#define D_804295B8                       0x804295B8u /* (sdata, by use) */
#define GX_TEX_MODE0_IDS                 0x804295C0u /* the BP ids of each map's texture registers (sdata, by use) */
#define GX_TEX_MODE1_IDS                 0x804295C8u /* (sdata, by use) */
#define GX_TEX_IMAGE0_IDS                0x804295D0u /* (sdata, by use) */
#define GX_TEX_IMAGE1_IDS                0x804295D8u /* (sdata, by use) */
#define GX_TEX_IMAGE2_IDS                0x804295E0u /* (sdata, by use) */
#define GX_TEX_IMAGE3_IDS                0x804295E8u /* (sdata, by use) */
#define GX_TEX_TLUT_IDS                  0x804295F0u /* (sdata, by use) */
#define GX2HW_FILT_CONV                  0x804295F8u /* the min filters, GX to hardware (sdata, by use) */
#define HW2GX_FILT_CONV                  0x80429600u /* the min filters, hardware to GX (sdata, by use) */
#define GX_VARS                          0x8042A890u /* the library's sbss (from __piReg) */
#define __PIREG                          0x8042A890u /* __piReg */
#define __CPREG                          0x8042A894u /* __cpReg */
#define __PEREG                          0x8042A898u /* __peReg */
#define __MEMREG                         0x8042A89Cu /* __memReg */
#define D_8042A8A0                       0x8042A8A0u /* (sbss, by use) */
#define D_8042A8A8                       0x8042A8A8u /* (sbss, by use) */
#define D_8042A8AC                       0x8042A8ACu /* (sbss, by use) */
#define D_8042A8B0                       0x8042A8B0u /* (sbss, by use) */
#define D_8042A8B4                       0x8042A8B4u /* (sbss, by use) */
#define GX_CPU_FIFO_READY                0x8042A8B8u /* CPUFifoReady (sbss, by use) */
#define GX_GP_FIFO_READY                 0x8042A8B9u /* GPFifoReady (sbss, by use) */
#define GX_OVERFLOW_COUNT                0x8042A8BCu /* __GXOverflowCount (sbss, by use: the CP interrupt's high-water count) */
#define D_8042A8C0                       0x8042A8C0u /* (sbss, by use) */
#define GX_BREAKPT_CB                    0x8042A8C4u /* BreakPointCB (sbss, by use) */
#define GX_OVERFLOW_SUSPENDED            0x8042A8C8u /* GXOverflowSuspendInProgress (sbss, by use) */
#define GX_CURRENT_THREAD                0x8042A8CCu /* __GXCurrentThread (sbss, by use) */
#define D_8042A8D0                       0x8042A8D0u /* (sbss, by use) */
#define GX_FINISH_QUEUE                  0x8042A8D8u /* FinishQueue: GXDrawDone's OSThreadQueue (sbss, by use) */
#define GX_DRAW_DONE_FLAG                0x8042A8E0u /* DrawDone (sbss, by use: the finish interrupt sets it) */
#define GX_DRAW_DONE_CB                  0x8042A8E4u /* DrawDoneCB (sbss, by use) */
#define GX_DRAW_SYNC_CB                  0x8042A8E8u /* TokenCB, GXSetDrawSyncCallback's (sbss, by use) */
#define MAXENTRYNUM                      0x8042A900u /* MaxEntryNum */
#define FSTSTRINGSTART                   0x8042A904u /* FstStringStart */
#define FSTSTART                         0x8042A908u /* FstStart */
#define BOOTINFO                         0x8042A90Cu /* BootInfo */
#define F_1                              0x8042E130u /* 1f */
#define F_0                              0x8042E134u /* 0f */
#define F_0_5                            0x8042E138u /* 0.5f */
#define F_3                              0x8042E13Cu /* 3f */
#define F_2                              0x8042E140u /* 2f */
#define F_M1                             0x8042E144u /* -1f */
#define D_5_37372eM17                    0x8042E148u /* 5.3737173072131703e-17 (double) */
#define F_1_E150                         0x8042E150u /* 1f */
#define F_2_E154                         0x8042E154u /* 2f */
#define F_0_E158                         0x8042E158u /* 0f */
#define F_M1_E15C                        0x8042E15Cu /* -1f */
#define F_0_5_E160                       0x8042E160u /* 0.5f */
#define F_0_0174533                      0x8042E164u /* 0.0174532924f */
#define F_0_5_E168                       0x8042E168u /* 0.5f */
#define F_3_E16C                         0x8042E16Cu /* 3f */
#define D_0                              0x8042E170u /* 0 (double) */
#define F_1_E178                         0x8042E178u /* 1f */
#define F_0_E17C                         0x8042E17Cu /* 0f */
#define F_0_5_E180                       0x8042E180u /* 0.5f */
#define F_0_99999                        0x8042E184u /* 0.999989986f */
#define __GXDATA                         0x8042E188u /* __GXData */
#define F_1_67772e07                     0x8042E18Cu /* 16777216f */
#define F_0_E190                         0x8042E190u /* 0f */
#define F_3_00397                        0x8042E194u /* 3.00396705f */
#define F_NAN                            0x8042E198u /* nanf */
#define F_1_E19C                         0x8042E19Cu /* 1f */
#define F_0_1                            0x8042E1A0u /* 0.100000001f */
#define D_U2F                            0x8042E1A8u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define F_256                            0x8042E1B0u /* 256f */
#define D_U2F_E1B8                       0x8042E1B8u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define F_0_E1C0                         0x8042E1C0u /* 0f */
#define F_90                             0x8042E1C4u /* 90f */
#define F_3_14159                        0x8042E1C8u /* 3.14159274f */
#define F_180                            0x8042E1CCu /* 180f */
#define F_M1000                          0x8042E1D0u /* -1000f */
#define F_1000                           0x8042E1D4u /* 1000f */
#define F_1_E1D8                         0x8042E1D8u /* 1f */
#define F_2_E1DC                         0x8042E1DCu /* 2f */
#define F_M4                             0x8042E1E0u /* -4f */
#define F_4                              0x8042E1E4u /* 4f */
#define F_M2                             0x8042E1E8u /* -2f */
#define F_0_5_E1EC                       0x8042E1ECu /* 0.5f */
#define D_M5_72459e141                   0x8042E1F0u /* -5.7245905146168914e+141 (double) */
#define F_16                             0x8042E1F8u /* 16f */
#define D_U2F_E200                       0x8042E200u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define F_M4_E208                        0x8042E208u /* -4f */
#define F_3_99                           0x8042E20Cu /* 3.99000001f */
#define F_4_E210                         0x8042E210u /* 4f */
#define F_32                             0x8042E214u /* 32f */
#define F_0_E218                         0x8042E218u /* 0f */
#define F_10                             0x8042E21Cu /* 10f */
#define F_0_0625                         0x8042E220u /* 0.0625f */
#define F_0_03125                        0x8042E224u /* 0.03125f */
#define D_I2F                            0x8042E228u /* the int-to-float magic (double 0x4330000080000000) */
#define D_9_44473e21                     0x8042E230u /* 9.4447329657392904e+21 (double) */
#define F_0_E238                         0x8042E238u /* 0f */
#define F_1_E23C                         0x8042E23Cu /* 1f */
#define F_0_5_E240                       0x8042E240u /* 0.5f */
#define D_1                              0x8042E248u /* 1 (double) */
#define F_2_E250                         0x8042E250u /* 2f */
#define D_0_5                            0x8042E258u /* 0.5 (double) */
#define F_8388638                        0x8042E260u /* 8388638f */
#define D_I2F_E268                       0x8042E268u /* the int-to-float magic (double 0x4330000080000000) */
#define D_0_E270                         0x8042E270u /* 0 (double) */
#define F_1_73205                        0x8042E278u /* 1.73204994f */
#define F_256_E27C                       0x8042E27Cu /* 256f */
#define D_U2F_E280                       0x8042E280u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define F_1_E288                         0x8042E288u /* 1f */
#define F_3_14159_E28C                   0x8042E28Cu /* 3.14159274f */
#define D_I2F_E290                       0x8042E290u /* the int-to-float magic (double 0x4330000080000000) */
#define D_U2F_E298                       0x8042E298u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define D_12831_7                        0x8042E2A0u /* 12831.7109375 (double) */
#define F_0_E2A8                         0x8042E2A8u /* 0f */
#define F_1_E2AC                         0x8042E2ACu /* 1f */
#define F_0_5_E2B0                       0x8042E2B0u /* 0.5f */
#define F_342                            0x8042E2B4u /* 342f */

/* ================================================================== MTX / VEC / QUAT: matrices, vectors, quaternions */

/* 0x801C04D0 PSMTXIdentity - PSMTXIdentity(m)
   called by: Initialize__Q23EGG6DrawGXFPQ23EGG4Heap, RenderEffects__Fii, SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34, __ct__Q34nw4r3lyt8DrawInfoFv, drawAndCaptureTexture__Q23EGG19LightTextureManagerFffff, fn_80006EB0, fn_800FF320, fn_8010AAA0, ... (66 in all) */
static void mtx_identity(GM_CTX) {
    LFS(0, F_0);
    LFS(1, F_1);
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_st(ctx, base, 0, ea_, 0, 0); }
    { double a_ = ctx->ps1[1], b_ = F(0); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = F(0), b_ = ctx->ps1[1]; F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_st(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_st(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_st(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_st(ctx, base, 2, ea_, 0, 0); }
}

/* 0x801C07A0 PSMTXInverse - PSMTXInverse(src, inv): 0 when the determinant is 0 (inv untouched), else 1
   called by: fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AFA0, ... (34 in all) */
static void mtx_inverse(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = ctx->ps1[1], b_ = F(0); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 20); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_l(ctx, base, 4, ea_, 1, 0); }
    { double a_ = ctx->ps1[3], b_ = F(2); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 36); psq_l(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(3) * F(6)), b_ = frsp(ctx->ps1[3] * ctx->ps1[6]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = ctx->ps1[5], b_ = F(4); F(8) = a_; ctx->ps1[8] = b_; }
    { double a_ = frsp(F(5) * F(7)), b_ = frsp(ctx->ps1[5] * ctx->ps1[7]); F(13) = a_; ctx->ps1[13] = b_; }
    { double a_ = frsp(F(1) * F(7) - F(11)), b_ = frsp(ctx->ps1[1] * ctx->ps1[7] - ctx->ps1[11]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(1) * F(8)), b_ = frsp(ctx->ps1[1] * ctx->ps1[8]); F(12) = a_; ctx->ps1[12] = b_; }
    { double a_ = frsp(F(3) * F(8) - F(13)), b_ = frsp(ctx->ps1[3] * ctx->ps1[8] - ctx->ps1[13]); F(13) = a_; ctx->ps1[13] = b_; }
    { double a_ = frsp(F(3) * F(4)), b_ = frsp(ctx->ps1[3] * ctx->ps1[4]); F(10) = a_; ctx->ps1[10] = b_; }
    { double a_ = frsp(F(5) * F(6) - F(12)), b_ = frsp(ctx->ps1[5] * ctx->ps1[6] - ctx->ps1[12]); F(12) = a_; ctx->ps1[12] = b_; }
    { double a_ = frsp(F(0) * F(13)), b_ = frsp(ctx->ps1[0] * ctx->ps1[13]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(0) * F(5)), b_ = frsp(ctx->ps1[0] * ctx->ps1[5]); F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = frsp(F(1) * F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[2]); F(8) = a_; ctx->ps1[8] = b_; }
    { double a_ = frsp(F(2) * F(12) + F(7)), b_ = frsp(ctx->ps1[2] * ctx->ps1[12] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(6) - F(6)), b_ = frsp(ctx->ps1[6] - ctx->ps1[6]); F(6) = a_; ctx->ps1[6] = b_; }
    { double a_ = frsp(F(2) * F(5) - F(10)), b_ = frsp(ctx->ps1[2] * ctx->ps1[5] - ctx->ps1[10]); F(10) = a_; ctx->ps1[10] = b_; }
    { double a_ = frsp(F(4) * F(11) + F(7)), b_ = frsp(ctx->ps1[4] * ctx->ps1[11] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(1) * F(4) - F(9)), b_ = frsp(ctx->ps1[1] * ctx->ps1[4] - ctx->ps1[9]); F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = frsp(F(0) * F(3) - F(8)), b_ = frsp(ctx->ps1[0] * ctx->ps1[3] - ctx->ps1[8]); F(8) = a_; ctx->ps1[8] = b_; }
    cr_fcmp(ctx, 0, F(7), F(6));
    if (!CR_BIT(ctx, 2)) {
        FS(0, fres(F(7)));
        { double a_ = frsp(F(0) + F(0)), b_ = frsp(ctx->ps1[0] + ctx->ps1[0]); F(6) = a_; ctx->ps1[6] = b_; }
        { double a_ = frsp(F(7) * F(0)), b_ = frsp(ctx->ps1[7] * ctx->ps1[0]); F(5) = a_; ctx->ps1[5] = b_; }
        { double a_ = frsp(-(F(0) * F(5) - F(6))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[5] - ctx->ps1[6])); F(0) = a_; ctx->ps1[0] = b_; }
        LFS(1, R(3) + 12);
        { double a_ = frsp(F(13) * F(0)), b_ = frsp(ctx->ps1[13] * F(0)); F(13) = a_; ctx->ps1[13] = b_; }
        LFS(2, R(3) + 28);
        { double a_ = frsp(F(12) * F(0)), b_ = frsp(ctx->ps1[12] * F(0)); F(12) = a_; ctx->ps1[12] = b_; }
        LFS(3, R(3) + 44);
        { double a_ = frsp(F(11) * F(0)), b_ = frsp(ctx->ps1[11] * F(0)); F(11) = a_; ctx->ps1[11] = b_; }
        { double a_ = F(13), b_ = F(12); F(5) = a_; ctx->ps1[5] = b_; }
        { double a_ = ctx->ps1[13], b_ = ctx->ps1[12]; F(4) = a_; ctx->ps1[4] = b_; }
        { double a_ = frsp(F(13) * F(1)), b_ = frsp(ctx->ps1[13] * ctx->ps1[1]); F(6) = a_; ctx->ps1[6] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 5, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 16); psq_st(ctx, base, 4, ea_, 0, 0); }
        { double a_ = frsp(F(10) * F(0)), b_ = frsp(ctx->ps1[10] * F(0)); F(10) = a_; ctx->ps1[10] = b_; }
        { double a_ = frsp(F(9) * F(0)), b_ = frsp(ctx->ps1[9] * F(0)); F(9) = a_; ctx->ps1[9] = b_; }
        { double a_ = frsp(F(12) * F(2) + F(6)), b_ = frsp(ctx->ps1[12] * ctx->ps1[2] + ctx->ps1[6]); F(6) = a_; ctx->ps1[6] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 32); psq_st(ctx, base, 10, ea_, 1, 0); }
        { double a_ = frsp(F(8) * F(0)), b_ = frsp(ctx->ps1[8] * F(0)); F(8) = a_; ctx->ps1[8] = b_; }
        { double a_ = frsp(-(F(11) * F(3) + F(6))), b_ = frsp(-(ctx->ps1[11] * ctx->ps1[3] + ctx->ps1[6])); F(6) = a_; ctx->ps1[6] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 36); psq_st(ctx, base, 9, ea_, 1, 0); }
        { double a_ = frsp(F(10) * F(1)), b_ = frsp(ctx->ps1[10] * ctx->ps1[1]); F(7) = a_; ctx->ps1[7] = b_; }
        { double a_ = F(11), b_ = F(6); F(5) = a_; ctx->ps1[5] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 40); psq_st(ctx, base, 8, ea_, 1, 0); }
        { double a_ = frsp(F(9) * F(2) + F(7)), b_ = frsp(ctx->ps1[9] * ctx->ps1[2] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
        { double a_ = ctx->ps1[11], b_ = ctx->ps1[6]; F(4) = a_; ctx->ps1[4] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_st(ctx, base, 5, ea_, 0, 0); }
        { double a_ = frsp(-(F(8) * F(3) + F(7))), b_ = frsp(-(ctx->ps1[8] * ctx->ps1[3] + ctx->ps1[7])); F(7) = a_; ctx->ps1[7] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 24); psq_st(ctx, base, 4, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 44); psq_st(ctx, base, 7, ea_, 1, 0); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x801C08A0 fn_801C08A0 - PSMTXInvXpose(src, invX) (by use): the inverse's transpose (normals); 0 when singular
   called by: fn_802BE530, gm_egg_core.c */
static void mtx_inv_xpose(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = ctx->ps1[1], b_ = F(0); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 20); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_l(ctx, base, 4, ea_, 1, 0); }
    { double a_ = ctx->ps1[3], b_ = F(2); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 36); psq_l(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(3) * F(6)), b_ = frsp(ctx->ps1[3] * ctx->ps1[6]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = ctx->ps1[5], b_ = F(4); F(8) = a_; ctx->ps1[8] = b_; }
    { double a_ = frsp(F(5) * F(7)), b_ = frsp(ctx->ps1[5] * ctx->ps1[7]); F(13) = a_; ctx->ps1[13] = b_; }
    { double a_ = frsp(F(1) * F(7) - F(11)), b_ = frsp(ctx->ps1[1] * ctx->ps1[7] - ctx->ps1[11]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(1) * F(8)), b_ = frsp(ctx->ps1[1] * ctx->ps1[8]); F(12) = a_; ctx->ps1[12] = b_; }
    { double a_ = frsp(F(3) * F(8) - F(13)), b_ = frsp(ctx->ps1[3] * ctx->ps1[8] - ctx->ps1[13]); F(13) = a_; ctx->ps1[13] = b_; }
    { double a_ = frsp(F(3) * F(4)), b_ = frsp(ctx->ps1[3] * ctx->ps1[4]); F(10) = a_; ctx->ps1[10] = b_; }
    { double a_ = frsp(F(5) * F(6) - F(12)), b_ = frsp(ctx->ps1[5] * ctx->ps1[6] - ctx->ps1[12]); F(12) = a_; ctx->ps1[12] = b_; }
    { double a_ = frsp(F(0) * F(13)), b_ = frsp(ctx->ps1[0] * ctx->ps1[13]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(0) * F(5)), b_ = frsp(ctx->ps1[0] * ctx->ps1[5]); F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = frsp(F(1) * F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[2]); F(8) = a_; ctx->ps1[8] = b_; }
    { double a_ = frsp(F(2) * F(12) + F(7)), b_ = frsp(ctx->ps1[2] * ctx->ps1[12] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(6) - F(6)), b_ = frsp(ctx->ps1[6] - ctx->ps1[6]); F(6) = a_; ctx->ps1[6] = b_; }
    { double a_ = frsp(F(2) * F(5) - F(10)), b_ = frsp(ctx->ps1[2] * ctx->ps1[5] - ctx->ps1[10]); F(10) = a_; ctx->ps1[10] = b_; }
    { double a_ = frsp(F(4) * F(11) + F(7)), b_ = frsp(ctx->ps1[4] * ctx->ps1[11] + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(1) * F(4) - F(9)), b_ = frsp(ctx->ps1[1] * ctx->ps1[4] - ctx->ps1[9]); F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = frsp(F(0) * F(3) - F(8)), b_ = frsp(ctx->ps1[0] * ctx->ps1[3] - ctx->ps1[8]); F(8) = a_; ctx->ps1[8] = b_; }
    cr_fcmp(ctx, 0, F(7), F(6));
    if (!CR_BIT(ctx, 2)) {
        FS(0, fres(F(7)));
        { uint32_t ea_ = (uint32_t)(R(4) + 12); psq_st(ctx, base, 6, ea_, 1, 0); }
        { double a_ = frsp(F(0) + F(0)), b_ = frsp(ctx->ps1[0] + ctx->ps1[0]); F(4) = a_; ctx->ps1[4] = b_; }
        { double a_ = frsp(F(7) * F(0)), b_ = frsp(ctx->ps1[7] * ctx->ps1[0]); F(5) = a_; ctx->ps1[5] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 28); psq_st(ctx, base, 6, ea_, 1, 0); }
        { double a_ = frsp(-(F(0) * F(5) - F(4))), b_ = frsp(-(ctx->ps1[0] * ctx->ps1[5] - ctx->ps1[4])); F(0) = a_; ctx->ps1[0] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 44); psq_st(ctx, base, 6, ea_, 1, 0); }
        { double a_ = frsp(F(13) * F(0)), b_ = frsp(ctx->ps1[13] * F(0)); F(13) = a_; ctx->ps1[13] = b_; }
        { double a_ = frsp(F(12) * F(0)), b_ = frsp(ctx->ps1[12] * F(0)); F(12) = a_; ctx->ps1[12] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 13, ea_, 0, 0); }
        { double a_ = frsp(F(11) * F(0)), b_ = frsp(ctx->ps1[11] * F(0)); F(11) = a_; ctx->ps1[11] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 16); psq_st(ctx, base, 12, ea_, 0, 0); }
        { double a_ = frsp(F(10) * F(0)), b_ = frsp(ctx->ps1[10] * F(0)); F(10) = a_; ctx->ps1[10] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 32); psq_st(ctx, base, 11, ea_, 0, 0); }
        { double a_ = frsp(F(9) * F(0)), b_ = frsp(ctx->ps1[9] * F(0)); F(9) = a_; ctx->ps1[9] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_st(ctx, base, 10, ea_, 1, 0); }
        { double a_ = frsp(F(8) * F(0)), b_ = frsp(ctx->ps1[8] * F(0)); F(8) = a_; ctx->ps1[8] = b_; }
        { uint32_t ea_ = (uint32_t)(R(4) + 24); psq_st(ctx, base, 9, ea_, 1, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 40); psq_st(ctx, base, 8, ea_, 1, 0); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x801C0970 PSMTXRotRad - PSMTXRotRad(m, axis, rad): sin and cos, then PSMTXRotTrig
   called by: fn_80082ED0, hle_fn_80183C40, fn_802ABA60, fn_802C2700 */
static void mtx_rot_rad(GM_CTX) {
    I2_FN(0x801C0970u);
    FMR(30, 1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x801C09A4u, hle_sin);
    F(31) = frsp(F(1));
    FMR(1, 30);
    BL(0x801C09B0u, hle_cos);
    F(2) = frsp(F(1));
    R(3) = R(30);
    FMR(1, 31);
    R(4) = (uint32_t)(int8_t)R(31);
    BL(0x801C09C4u, hle_fn_801C09F0);
}

/* 0x801C09F0 fn_801C09F0 - PSMTXRotTrig(m, axis, sin, cos) (by use): a rotation about x, y or z (the letter's case ignored)
   called by: PSMTXRotRad */
static void mtx_rot_trig(GM_CTX) {
    F(5) = frsp(F(1));
    R(0) = R(4) | 0x20u;
    F(4) = frsp(F(2));
    cr_cmp_u(ctx, 0, R(0), 0x78u);
    LFS(0, F_0);
    { double a_ = -F(5), b_ = -ctx->ps1[5]; F(2) = a_; ctx->ps1[2] = b_; }
    LFS(1, F_1);
    if (CR_BIT(ctx, 2)) {
        { double a_ = F(5), b_ = F(4); F(3) = a_; ctx->ps1[3] = b_; }
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 1, ea_, 1, 0); }
        { double a_ = F(4), b_ = F(2); F(1) = a_; ctx->ps1[1] = b_; }
        { uint32_t ea_ = (uint32_t)(R(3) + 4); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 12); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 28); psq_st(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 44); psq_st(ctx, base, 0, ea_, 1, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 36); psq_st(ctx, base, 3, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 20); psq_st(ctx, base, 1, ea_, 0, 0); }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x79u);
        if (CR_BIT(ctx, 2)) {
            { double a_ = F(4), b_ = F(0); F(3) = a_; ctx->ps1[3] = b_; }
            { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_st(ctx, base, 0, ea_, 0, 0); }
            { double a_ = F(0), b_ = F(1); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = F(2), b_ = F(0); F(2) = a_; ctx->ps1[2] = b_; }
            { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
            { double a_ = F(5), b_ = F(0); F(0) = a_; ctx->ps1[0] = b_; }
            { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_st(ctx, base, 3, ea_, 0, 0); }
            { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_st(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_st(ctx, base, 0, ea_, 0, 0); }
            { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_st(ctx, base, 2, ea_, 0, 0); }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x7Au);
            if (CR_BIT(ctx, 2)) {
                { double a_ = F(5), b_ = F(4); F(3) = a_; ctx->ps1[3] = b_; }
                { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_st(ctx, base, 0, ea_, 0, 0); }
                { double a_ = F(4), b_ = F(2); F(2) = a_; ctx->ps1[2] = b_; }
                { double a_ = F(1), b_ = F(0); F(1) = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_st(ctx, base, 0, ea_, 0, 0); }
                { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_st(ctx, base, 0, ea_, 0, 0); }
                { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_st(ctx, base, 3, ea_, 0, 0); }
                { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
                { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_st(ctx, base, 1, ea_, 0, 0); }
            }
        }
    }
}

/* 0x801C0AA0 fn_801C0AA0 - __PSMTXRotAxisRadInternal(m, axis, sin, cos) (by use): a rotation about a normalised axis
   called by: PSMTXRotAxisRad */
static void mtx_rot_axis_internal(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
    F(11) = frsp(F(2));
    LFS(10, F_0_5);
    F(12) = frsp(F(1));
    { double a_ = frsp(F(3) * F(3)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3]); F(4) = a_; ctx->ps1[4] = b_; }
    LFS(2, R(4) + 8);
    FS(8, F(10) + F(10));
    LFS(9, F_3);
    FS(1, F(10) - F(10));
    { double a_ = frsp(F(2) * F(2) + F(4)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2] + ctx->ps1[4]); F(5) = a_; ctx->ps1[5] = b_; }
    FS(0, F(8) - F(11));
    { double a_ = F(11), b_ = F(11); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(5) + ctx->ps1[4]), b_ = frsp(ctx->ps1[2]); F(6) = a_; ctx->ps1[6] = b_; }
    F(7) = frsqrte(F(6));
    FS(4, F(7) * F(7));
    FS(5, F(7) * F(10));
    FS(4, -(F(4) * F(6) - F(9)));
    FS(7, F(4) * F(5));
    { double a_ = frsp(F(3) * F(7)), b_ = frsp(ctx->ps1[3] * F(7)); F(3) = a_; ctx->ps1[3] = b_; }
    { double a_ = frsp(F(2) * F(7)), b_ = frsp(ctx->ps1[2] * F(7)); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(3) * F(0)), b_ = frsp(ctx->ps1[3] * F(0)); F(6) = a_; ctx->ps1[6] = b_; }
    { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * F(0)); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(3) * F(12)), b_ = frsp(ctx->ps1[3] * F(12)); F(10) = a_; ctx->ps1[10] = b_; }
    { double a_ = frsp(F(6) * ctx->ps1[3]), b_ = frsp(ctx->ps1[6] * ctx->ps1[3]); F(5) = a_; ctx->ps1[5] = b_; }
    { double a_ = frsp(F(6) * F(3)), b_ = frsp(ctx->ps1[6] * F(3)); F(4) = a_; ctx->ps1[4] = b_; }
    { double a_ = frsp(F(6) * F(2)), b_ = frsp(ctx->ps1[6] * F(2)); F(6) = a_; ctx->ps1[6] = b_; }
    FS(0, -(F(2) * F(12) - F(5)));
    { double a_ = -F(10), b_ = -ctx->ps1[10]; F(3) = a_; ctx->ps1[3] = b_; }
    FS(8, F(2) * F(12) + F(5));
    { double a_ = frsp(F(4) + ctx->ps1[11]), b_ = frsp(ctx->ps1[0]); F(4) = a_; ctx->ps1[4] = b_; }
    { double a_ = frsp(F(3) + ctx->ps1[6]), b_ = frsp(ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
    { double a_ = frsp(F(7) * F(2)), b_ = frsp(ctx->ps1[7] * F(2)); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
    { double a_ = frsp(F(6) + ctx->ps1[10]), b_ = frsp(ctx->ps1[1]); F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = frsp(F(6) + ctx->ps1[3]), b_ = frsp(ctx->ps1[6]); F(3) = a_; ctx->ps1[3] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_st(ctx, base, 0, ea_, 0, 0); }
    { double a_ = frsp(F(8)), b_ = frsp(F(11) + ctx->ps1[5]); F(5) = a_; ctx->ps1[5] = b_; }
    { double a_ = frsp(F(7) + ctx->ps1[11]), b_ = frsp(ctx->ps1[1]); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_st(ctx, base, 9, ea_, 0, 0); }
    { double a_ = frsp(F(3)), b_ = frsp(F(10) + ctx->ps1[6]); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_st(ctx, base, 5, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_st(ctx, base, 6, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_st(ctx, base, 7, ea_, 0, 0); }
}

/* 0x801C0B50 PSMTXRotAxisRad - PSMTXRotAxisRad(m, axis, rad): sin, cos, the axis normalised, then the internal one
   called by: fn_80238270, gm_nw4r_g3d.c */
static void mtx_rot_axis_rad(GM_CTX) {
    I2_FN(0x801C0B50u);
    FMR(30, 1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x801C0B84u, hle_sin);
    F(31) = frsp(F(1));
    FMR(1, 30);
    BL(0x801C0B90u, hle_cos);
    F(2) = frsp(F(1));
    R(3) = R(30);
    FMR(1, 31);
    R(4) = R(31);
    BL(0x801C0BA4u, hle_fn_801C0AA0);
}

/* 0x801C0BD0 PSMTXTrans - PSMTXTrans(m, x, y, z)
   called by: PlayerProjectileShooting, _vfA4__13dStageActor_cFPv, drawWithMatrix__21SomethingAboutShroomsFfP4mMtx, fn_8001FD40, fn_80024190, fn_80027E00, fn_8002B180, fn_8002D0C0, ... (742 in all) */
static void mtx_trans(GM_CTX) {
    LFS(0, F_0);
    LFS(4, F_1);
    STFS(R(3) + 12, 1);
    STFS(R(3) + 28, 2);
    { uint32_t ea_ = (uint32_t)(R(3) + 4); psq_st(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_st(ctx, base, 0, ea_, 0, 0); }
    STFS(R(3) + 16, 0);
    STFS(R(3) + 20, 4);
    STFS(R(3) + 24, 0);
    STFS(R(3) + 40, 4);
    STFS(R(3) + 44, 3);
    STFS(R(3) + 0, 4);
}

/* 0x801C0C10 PSMTXTransApply - PSMTXTransApply(src, dst, x, y, z)
   called by: RenderEffects__Fii, fn_80006EB0, fn_8000E910, fn_801639A0, hle_fn_80183C40, fn_80291100[hooked], fn_80292C90, fn_802ABA60, ... (14 in all) */
static void mtx_trans_apply(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
    F(1) = frsp(F(1));
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 5, ea_, 0, 0); }
    F(2) = frsp(F(2));
    { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_l(ctx, base, 7, ea_, 0, 0); }
    F(3) = frsp(F(3));
    { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_l(ctx, base, 8, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
    { double a_ = frsp(F(5)), b_ = frsp(F(1) + ctx->ps1[5]); F(5) = a_; ctx->ps1[5] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 6, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_st(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(7)), b_ = frsp(F(2) + ctx->ps1[7]); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_l(ctx, base, 9, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 16); psq_st(ctx, base, 6, ea_, 0, 0); }
    { double a_ = frsp(F(8)), b_ = frsp(F(3) + ctx->ps1[8]); F(8) = a_; ctx->ps1[8] = b_; }
    { uint32_t ea_ = (uint32_t)(R(4) + 24); psq_st(ctx, base, 7, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 32); psq_st(ctx, base, 9, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 40); psq_st(ctx, base, 8, ea_, 0, 0); }
}

/* 0x801C0C60 PSMTXScale - PSMTXScale(m, x, y, z)
   called by: calc__11dPyMdlMng_cFR6mMtx_c, fn_8000E910, fn_800447C0, fn_80082ED0, fn_800BBF70, fn_800BC140, fn_800BC4C0, fn_800BCA60, ... (63 in all) */
static void mtx_scale(GM_CTX) {
    LFS(0, F_0);
    STFS(R(3) + 0, 1);
    { uint32_t ea_ = (uint32_t)(R(3) + 4); psq_st(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 12); psq_st(ctx, base, 0, ea_, 0, 0); }
    STFS(R(3) + 20, 2);
    { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_st(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_st(ctx, base, 0, ea_, 0, 0); }
    STFS(R(3) + 40, 3);
    STFS(R(3) + 44, 0);
}

/* 0x801C0C90 PSMTXScaleApply - PSMTXScaleApply(src, dst, x, y, z)
   called by: fn_80254A70, gm_nw4r_g3d.c */
static void mtx_scale_apply(GM_CTX) {
    F(1) = frsp(F(1));
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
    F(2) = frsp(F(2));
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 5, ea_, 0, 0); }
    F(3) = frsp(F(3));
    { double a_ = frsp(F(4) * F(1)), b_ = frsp(ctx->ps1[4] * F(1)); F(4) = a_; ctx->ps1[4] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 6, ea_, 0, 0); }
    { double a_ = frsp(F(5) * F(1)), b_ = frsp(ctx->ps1[5] * F(1)); F(5) = a_; ctx->ps1[5] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_l(ctx, base, 7, ea_, 0, 0); }
    { double a_ = frsp(F(6) * F(2)), b_ = frsp(ctx->ps1[6] * F(2)); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_l(ctx, base, 8, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
    { double a_ = frsp(F(7) * F(2)), b_ = frsp(ctx->ps1[7] * F(2)); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_st(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(8) * F(3)), b_ = frsp(ctx->ps1[8] * F(3)); F(8) = a_; ctx->ps1[8] = b_; }
    { uint32_t ea_ = (uint32_t)(R(4) + 16); psq_st(ctx, base, 6, ea_, 0, 0); }
    { double a_ = frsp(F(2) * F(3)), b_ = frsp(ctx->ps1[2] * F(3)); F(2) = a_; ctx->ps1[2] = b_; }
    { uint32_t ea_ = (uint32_t)(R(4) + 24); psq_st(ctx, base, 7, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 32); psq_st(ctx, base, 8, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 40); psq_st(ctx, base, 2, ea_, 0, 0); }
}

/* 0x801C0CF0 PSMTXQuat - PSMTXQuat(m, q): the rotation of a unit quaternion
   called by: fn_80169600, fn_80248330, gm_m3d.c, gm_nw4r_g3d.c */
static void mtx_quat(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_l(ctx, base, 5, ea_, 0, 0); }
    { double a_ = frsp(F(4) * F(4)), b_ = frsp(ctx->ps1[4] * ctx->ps1[4]); F(6) = a_; ctx->ps1[6] = b_; }
    LFS(1, F_1);
    { double a_ = ctx->ps1[4], b_ = F(4); F(9) = a_; ctx->ps1[9] = b_; }
    FS(0, F(1) - F(1));
    { double a_ = frsp(F(5) * F(5) + F(6)), b_ = frsp(ctx->ps1[5] * ctx->ps1[5] + ctx->ps1[6]); F(8) = a_; ctx->ps1[8] = b_; }
    { double a_ = frsp(F(5) * ctx->ps1[5]), b_ = frsp(ctx->ps1[5] * ctx->ps1[5]); F(10) = a_; ctx->ps1[10] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 12); psq_st(ctx, base, 0, ea_, 1, 0); }
    FS(2, F(1) + F(1));
    { double a_ = frsp(F(8) + ctx->ps1[8]), b_ = frsp(ctx->ps1[8]); F(3) = a_; ctx->ps1[3] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 44); psq_st(ctx, base, 0, ea_, 1, 0); }
    { double a_ = frsp(F(5) * F(5)), b_ = frsp(ctx->ps1[5] * ctx->ps1[5]); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(4) * F(9) + F(10)), b_ = frsp(ctx->ps1[4] * ctx->ps1[9] + ctx->ps1[10]); F(12) = a_; ctx->ps1[12] = b_; }
    FS(13, fres(F(3)));
    { double a_ = frsp(-(F(3) * F(13) - F(2))), b_ = frsp(-(ctx->ps1[3] * ctx->ps1[13] - ctx->ps1[2])); F(3) = a_; ctx->ps1[3] = b_; }
    { double a_ = frsp(F(9) * ctx->ps1[5]), b_ = frsp(ctx->ps1[9] * ctx->ps1[5]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(4) * F(9) - F(10)), b_ = frsp(ctx->ps1[4] * ctx->ps1[9] - ctx->ps1[10]); F(10) = a_; ctx->ps1[10] = b_; }
    { double a_ = frsp(F(13) * F(3)), b_ = frsp(ctx->ps1[13] * ctx->ps1[3]); F(3) = a_; ctx->ps1[3] = b_; }
    { double a_ = frsp(F(4) * F(5) + F(11)), b_ = frsp(ctx->ps1[4] * F(5) + ctx->ps1[11]); F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = frsp(F(8)), b_ = frsp(F(7) + ctx->ps1[6]); F(8) = a_; ctx->ps1[8] = b_; }
    FS(3, F(3) * F(2));
    { double a_ = frsp(-(F(11) * F(2) - F(9))), b_ = frsp(-(ctx->ps1[11] * ctx->ps1[2] - ctx->ps1[9])); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(F(6) + ctx->ps1[6]), b_ = frsp(ctx->ps1[6]); F(6) = a_; ctx->ps1[6] = b_; }
    { double a_ = frsp(F(9) * F(3)), b_ = frsp(ctx->ps1[9] * ctx->ps1[3]); F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = frsp(F(11) * F(3)), b_ = frsp(ctx->ps1[11] * ctx->ps1[3]); F(11) = a_; ctx->ps1[11] = b_; }
    { double a_ = frsp(-(F(8) * F(3) - F(1))), b_ = frsp(-(ctx->ps1[8] * ctx->ps1[3] - ctx->ps1[1])); F(8) = a_; ctx->ps1[8] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_st(ctx, base, 9, ea_, 1, 0); }
    { double a_ = frsp(F(12) * F(3)), b_ = frsp(ctx->ps1[12] * ctx->ps1[3]); F(12) = a_; ctx->ps1[12] = b_; }
    { double a_ = frsp(F(10) * F(3)), b_ = frsp(ctx->ps1[10] * ctx->ps1[3]); F(10) = a_; ctx->ps1[10] = b_; }
    { double a_ = ctx->ps1[11], b_ = F(0); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = F(12), b_ = F(8); F(5) = a_; ctx->ps1[5] = b_; }
    { double a_ = ctx->ps1[8], b_ = F(10); F(4) = a_; ctx->ps1[4] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_st(ctx, base, 7, ea_, 0, 0); }
    { double a_ = F(11), b_ = ctx->ps1[9]; F(13) = a_; ctx->ps1[13] = b_; }
    { double a_ = frsp(-(F(6) * F(3) - F(1))), b_ = frsp(-(ctx->ps1[6] * ctx->ps1[3] - ctx->ps1[1])); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_st(ctx, base, 5, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_st(ctx, base, 6, ea_, 1, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_st(ctx, base, 13, ea_, 0, 0); }
}

/* 0x801C0DA0 C_MTXLookAt - C_MTXLookAt(m, camPos, camUp, target)
   called by: fn_8008AC60, fn_802544F0, gm_nw4r_g3d.c */
static void mtx_look_at(GM_CTX) {
    I2_FN(0x801C0DA0u);
    LFS(1, R(4) + 0);
    LFS(0, R(6) + 0);
    NV_R(31, R(5));
    FS(4, F(1) - F(0));
    LFS(3, R(4) + 4);
    NV_R(30, R(4));
    LFS(2, R(6) + 4);
    FS(2, F(3) - F(2));
    LFS(1, R(4) + 8);
    LFS(0, R(6) + 8);
    NV_R(29, R(3));
    R(3) = R(1) + 32;
    STFS(R(1) + 32, 4);
    FS(0, F(1) - F(0));
    STFS(R(1) + 36, 2);
    R(4) = R(3);
    STFS(R(1) + 40, 0);
    BL(0x801C0E00u, hle_PSVECNormalize);
    R(3) = R(31);
    R(4) = R(1) + 32;
    R(5) = R(1) + 20;
    BL(0x801C0E10u, hle_PSVECCrossProduct);
    R(3) = R(1) + 20;
    R(4) = R(3);
    BL(0x801C0E1Cu, hle_PSVECNormalize);
    R(3) = R(1) + 32;
    R(4) = R(1) + 20;
    R(5) = R(1) + 8;
    BL(0x801C0E2Cu, hle_PSVECCrossProduct);
    LFS(0, R(1) + 20);
    STFS(R(29) + 0, 0);
    LFS(4, R(30) + 0);
    LFS(0, R(1) + 24);
    STFS(R(29) + 4, 0);
    LFS(3, R(30) + 4);
    LFS(0, R(1) + 28);
    STFS(R(29) + 8, 0);
    LFS(5, R(30) + 8);
    LFS(1, R(1) + 20);
    LFS(0, R(1) + 24);
    FS(1, F(4) * F(1));
    LFS(2, R(1) + 28);
    FS(0, F(3) * F(0));
    FS(2, F(5) * F(2));
    FS(0, F(1) + F(0));
    FS(0, F(2) + F(0));
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(29) + 12, 0);
    LFS(0, R(1) + 8);
    STFS(R(29) + 16, 0);
    LFS(0, R(1) + 12);
    STFS(R(29) + 20, 0);
    LFS(0, R(1) + 16);
    STFS(R(29) + 24, 0);
    LFS(1, R(1) + 8);
    LFS(0, R(1) + 12);
    LFS(2, R(1) + 16);
    FS(1, F(4) * F(1));
    FS(0, F(3) * F(0));
    FS(2, F(5) * F(2));
    FS(0, F(1) + F(0));
    FS(0, F(2) + F(0));
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(29) + 28, 0);
    LFS(0, R(1) + 32);
    STFS(R(29) + 32, 0);
    LFS(0, R(1) + 36);
    STFS(R(29) + 36, 0);
    LFS(0, R(1) + 40);
    STFS(R(29) + 40, 0);
    LFS(1, R(1) + 32);
    LFS(0, R(1) + 36);
    LFS(2, R(1) + 40);
    FS(1, F(4) * F(1));
    FS(0, F(3) * F(0));
    FS(2, F(5) * F(2));
    FS(0, F(1) + F(0));
    FS(0, F(2) + F(0));
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(29) + 44, 0);
}

/* 0x801C0F20 fn_801C0F20 - C_MTXLightFrustum(m, t, b, l, r, n, scaleS, scaleT, transS, transT) (by use)
   called by: fn_802541F0 */
static void mtx_light_frustum(GM_CTX) {
    GM_FN(0x801C0F20u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    FS(0, F(4) - F(3));
    LFS(10, F_0);
    LFS(12, F_1);
    FS(9, F(1) - F(2));
    LFS(11, F_2);
    FS(3, F(4) + F(3));
    FS(13, F(12) / F(0));
    LFS(0, F_M1);
    STFS(R(3) + 40, 0);
    LFS(31, R(1) + 40);
    STFS(R(3) + 4, 10);
    STFS(R(3) + 12, 10);
    FS(4, F(11) * F(5));
    STFS(R(3) + 16, 10);
    FS(0, F(1) + F(2));
    FS(1, F(13) * F(3));
    STFS(R(3) + 28, 10);
    FS(5, F(12) / F(9));
    STFS(R(3) + 32, 10);
    STFS(R(3) + 36, 10);
    STFS(R(3) + 44, 10);
    FS(2, F(6) * F(1));
    FS(0, F(5) * F(0));
    FS(3, F(4) * F(13));
    FS(1, F(4) * F(5));
    FS(0, F(7) * F(0));
    FS(3, F(6) * F(3));
    FS(2, F(2) - F(8));
    FS(1, F(7) * F(1));
    STFS(R(3) + 0, 3);
    FS(0, F(0) - F(31));
    STFS(R(3) + 8, 2);
    STFS(R(3) + 20, 1);
    STFS(R(3) + 24, 0);
}

/* 0x801C0FD0 fn_801C0FD0 - C_MTXLightPerspective(m, fovY, aspect, scaleS, scaleT, transS, transT) (by use)
   called by: fn_802541F0 */
static void mtx_light_perspective(GM_CTX) {
    I2_FN(0x801C0FD0u);
    LFS(7, F_0_5);
    FS(1, F(7) * F(1));
    LFS(0, D_5_37372eM17);
    FS(1, F(0) * F(1));
    FMR(31, 6);
    FMR(30, 5);
    FMR(29, 4);
    FMR(28, 3);
    FMR(27, 2);
    NV_R(31, R(3));
    BL(0x801C1034u, hle_tan);
    F(5) = frsp(F(1));
    LFS(3, F_0);
    LFS(4, F_1);
    ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
    LFS(0, F_M1);
    ctx->f[2].u = ctx->f[30].u ^ 0x8000000000000000ull;
    FS(4, F(4) / F(5));
    STFS(R(31) + 24, 1);
    STFS(R(31) + 40, 0);
    STFS(R(31) + 4, 3);
    STFS(R(31) + 8, 2);
    STFS(R(31) + 12, 3);
    FS(1, F(4) / F(27));
    STFS(R(31) + 16, 3);
    STFS(R(31) + 28, 3);
    STFS(R(31) + 32, 3);
    STFS(R(31) + 36, 3);
    STFS(R(31) + 44, 3);
    FS(1, F(28) * F(1));
    FS(0, F(4) * F(29));
    STFS(R(31) + 0, 1);
    STFS(R(31) + 20, 0);
}

/* 0x801C10D0 fn_801C10D0 - C_MTXLightOrtho(m, t, b, l, r, scaleS, scaleT, transS, transT) (by use)
   called by: RenderEffects__Fii, fn_80094660, fn_802541F0, gm_d_enemy_boss_effects.c */
static void mtx_light_ortho(GM_CTX) {
    FS(11, F(4) - F(3));
    LFS(9, F_0);
    LFS(10, F_1);
    FS(0, F(1) - F(2));
    FS(3, F(4) + F(3));
    LFS(4, F_2);
    FS(12, F(10) / F(11));
    STFS(R(3) + 4, 9);
    STFS(R(3) + 8, 9);
    STFS(R(3) + 16, 9);
    STFS(R(3) + 24, 9);
    STFS(R(3) + 32, 9);
    FS(11, F(10) / F(0));
    STFS(R(3) + 36, 9);
    STFS(R(3) + 40, 9);
    STFS(R(3) + 44, 10);
    FS(0, F(1) + F(2));
    ctx->f[1].u = ctx->f[3].u ^ 0x8000000000000000ull;
    FS(3, F(4) * F(12));
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    FS(2, F(12) * F(1));
    FS(1, F(4) * F(11));
    FS(0, F(11) * F(0));
    FS(2, F(5) * F(2));
    FS(3, F(3) * F(5));
    FS(0, F(6) * F(0));
    FS(2, F(7) + F(2));
    STFS(R(3) + 0, 3);
    FS(1, F(1) * F(6));
    FS(0, F(8) + F(0));
    STFS(R(3) + 12, 2);
    STFS(R(3) + 20, 1);
    STFS(R(3) + 28, 0);
}

/* 0x801C1160 PSMTXMultVec - PSMTXMultVec(m, src, dst)
   called by: fn_800A8FE0, fn_800B6830[hooked], fn_800CCEB0, fn_800E7880[hooked], fn_801068B0, fn_8016DEC0, hle_fn_80172910, hle_fn_801EB160, ... (61 in all) */
static void mtx_mult_vec(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
    { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * ctx->ps1[0]); F(4) = a_; ctx->ps1[4] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 3, ea_, 0, 0); }
    { double a_ = frsp(F(3) * F(1) + F(4)), b_ = frsp(ctx->ps1[3] * ctx->ps1[1] + ctx->ps1[4]); F(5) = a_; ctx->ps1[5] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 8, ea_, 0, 0); }
    { double a_ = frsp(F(5) + ctx->ps1[5]), b_ = frsp(ctx->ps1[6]); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_l(ctx, base, 9, ea_, 0, 0); }
    { double a_ = frsp(F(8) * F(0)), b_ = frsp(ctx->ps1[8] * ctx->ps1[0]); F(10) = a_; ctx->ps1[10] = b_; }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 6, ea_, 1, 0); }
    { double a_ = frsp(F(9) * F(1) + F(10)), b_ = frsp(ctx->ps1[9] * ctx->ps1[1] + ctx->ps1[10]); F(11) = a_; ctx->ps1[11] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_l(ctx, base, 2, ea_, 0, 0); }
    { double a_ = frsp(F(11) + ctx->ps1[11]), b_ = frsp(ctx->ps1[12]); F(12) = a_; ctx->ps1[12] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_l(ctx, base, 3, ea_, 0, 0); }
    { double a_ = frsp(F(2) * F(0)), b_ = frsp(ctx->ps1[2] * ctx->ps1[0]); F(4) = a_; ctx->ps1[4] = b_; }
    { uint32_t ea_ = (uint32_t)(R(5) + 4); psq_st(ctx, base, 12, ea_, 1, 0); }
    { double a_ = frsp(F(3) * F(1) + F(4)), b_ = frsp(ctx->ps1[3] * ctx->ps1[1] + ctx->ps1[4]); F(5) = a_; ctx->ps1[5] = b_; }
    { double a_ = frsp(F(5) + ctx->ps1[5]), b_ = frsp(ctx->ps1[6]); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (uint32_t)(R(5) + 8); psq_st(ctx, base, 6, ea_, 1, 0); }
}

/* 0x801C11C0 C_MTXFrustum - C_MTXFrustum(m44, t, b, l, r, n, f)
   called by: fn_80253ED0, fn_80254110, fn_802543D0, gm_nw4r_g3d.c */
static void mtx_frustum(GM_CTX) {
    FS(0, F(4) - F(3));
    LFS(9, F_0_E158);
    LFS(11, F_1_E150);
    FS(8, F(1) - F(2));
    FS(7, F(6) - F(5));
    LFS(10, F_2_E154);
    FS(12, F(11) / F(0));
    LFS(0, F_M1_E15C);
    STFS(R(3) + 56, 0);
    STFS(R(3) + 4, 9);
    STFS(R(3) + 12, 9);
    STFS(R(3) + 16, 9);
    FS(8, F(11) / F(8));
    STFS(R(3) + 28, 9);
    STFS(R(3) + 32, 9);
    STFS(R(3) + 36, 9);
    STFS(R(3) + 48, 9);
    STFS(R(3) + 52, 9);
    FS(0, F(1) + F(2));
    STFS(R(3) + 60, 9);
    FS(3, F(4) + F(3));
    FS(10, F(10) * F(5));
    FS(0, F(8) * F(0));
    FS(2, F(12) * F(3));
    FS(1, F(10) * F(8));
    STFS(R(3) + 24, 0);
    FS(6, F(6) * F(5));
    STFS(R(3) + 20, 1);
    FS(4, F(10) * F(12));
    FS(3, F(11) / F(7));
    STFS(R(3) + 0, 4);
    STFS(R(3) + 8, 2);
    ctx->f[1].u = ctx->f[5].u ^ 0x8000000000000000ull;
    ctx->f[0].u = ctx->f[6].u ^ 0x8000000000000000ull;
    FS(1, F(1) * F(3));
    FS(0, F(3) * F(0));
    STFS(R(3) + 40, 1);
    STFS(R(3) + 44, 0);
}

/* 0x801C1260 C_MTXPerspective - C_MTXPerspective(m44, fovY, aspect, n, f)
   called by: fn_80253ED0, fn_80254110, fn_802543D0, gm_nw4r_g3d.c */
static void mtx_perspective(GM_CTX) {
    I2_FN(0x801C1260u);
    LFS(5, F_0_5_E160);
    FS(1, F(5) * F(1));
    LFS(0, F_0_0174533);
    FMR(31, 4);
    FS(1, F(0) * F(1));
    FMR(30, 3);
    FMR(29, 2);
    NV_R(31, R(3));
    BL(0x801C12ACu, hle_tan);
    F(4) = frsp(F(1));
    LFS(3, F_0_E158);
    LFS(5, F_1_E150);
    FS(2, F(31) - F(30));
    LFS(0, F_M1_E15C);
    FS(1, F(31) * F(30));
    FS(6, F(5) / F(4));
    STFS(R(31) + 56, 0);
    STFS(R(31) + 4, 3);
    STFS(R(31) + 8, 3);
    STFS(R(31) + 12, 3);
    STFS(R(31) + 16, 3);
    FS(5, F(5) / F(2));
    STFS(R(31) + 24, 3);
    STFS(R(31) + 20, 6);
    STFS(R(31) + 28, 3);
    STFS(R(31) + 32, 3);
    STFS(R(31) + 36, 3);
    FS(4, F(6) / F(29));
    STFS(R(31) + 48, 3);
    STFS(R(31) + 52, 3);
    STFS(R(31) + 60, 3);
    STFS(R(31) + 0, 4);
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    ctx->f[2].u = ctx->f[30].u ^ 0x8000000000000000ull;
    FS(0, F(5) * F(0));
    FS(1, F(2) * F(5));
    STFS(R(31) + 44, 0);
    STFS(R(31) + 40, 1);
}

/* 0x801C1350 C_MTXOrtho - C_MTXOrtho(m44, t, b, l, r, n, f)
   called by: RenderEffects__Fii, drawAndCaptureTexture__Q23EGG19LightTextureManagerFffff, fn_80014BF0, fn_8008AC60, fn_80108F70, fn_8010AAA0, fn_8016AD30, fn_8016FC70, ... (25 in all) */
static void mtx_ortho(GM_CTX) {
    FS(11, F(4) - F(3));
    LFS(8, F_0_E158);
    LFS(10, F_1_E150);
    FS(7, F(1) - F(2));
    FS(0, F(6) - F(5));
    LFS(9, F_2_E154);
    FS(12, F(10) / F(11));
    LFS(5, F_M1_E15C);
    STFS(R(3) + 4, 8);
    STFS(R(3) + 8, 8);
    STFS(R(3) + 16, 8);
    STFS(R(3) + 24, 8);
    FS(11, F(10) / F(7));
    STFS(R(3) + 32, 8);
    STFS(R(3) + 36, 8);
    STFS(R(3) + 48, 8);
    STFS(R(3) + 52, 8);
    STFS(R(3) + 56, 8);
    FS(7, F(10) / F(0));
    STFS(R(3) + 60, 10);
    ctx->f[0].u = ctx->f[6].u ^ 0x8000000000000000ull;
    FS(1, F(1) + F(2));
    FS(3, F(4) + F(3));
    FS(6, F(9) * F(12));
    FS(0, F(0) * F(7));
    ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
    STFS(R(3) + 0, 6);
    FS(3, F(9) * F(11));
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    STFS(R(3) + 44, 0);
    FS(4, F(12) * F(2));
    STFS(R(3) + 20, 3);
    FS(2, F(11) * F(1));
    FS(1, F(5) * F(7));
    STFS(R(3) + 12, 4);
    STFS(R(3) + 28, 2);
    STFS(R(3) + 40, 1);
}

/* 0x801C13F0 PSVECAdd - PSVECAdd(a, b, a + b)
   called by: PSVECSquareDistance, fn_80161060, gm_c_lib.c, gm_ead_lib.c */
static void vec_add(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
    { double a_ = frsp(F(2) + F(4)), b_ = frsp(ctx->ps1[2] + ctx->ps1[4]); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 6, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
    { double a_ = frsp(F(3) + F(5)), b_ = frsp(ctx->ps1[3] + ctx->ps1[5]); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (uint32_t)(R(5) + 8); psq_st(ctx, base, 7, ea_, 1, 0); }
}

/* 0x801C1420 PSVECSubtract - PSVECSubtract(a, b, a - b)
   called by: fn_801610B0, gm_c_lib.c, gm_ead_lib.c */
static void vec_subtract(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
    { double a_ = frsp(F(2) - F(4)), b_ = frsp(ctx->ps1[2] - ctx->ps1[4]); F(6) = a_; ctx->ps1[6] = b_; }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 6, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_l(ctx, base, 5, ea_, 1, 0); }
    { double a_ = frsp(F(3) - F(5)), b_ = frsp(ctx->ps1[3] - ctx->ps1[5]); F(7) = a_; ctx->ps1[7] = b_; }
    { uint32_t ea_ = (uint32_t)(R(5) + 8); psq_st(ctx, base, 7, ea_, 1, 0); }
}

/* 0x801C1450 PSVECScale - PSVECScale(src, dst, scale)
   called by: fn_80161060, gm_c_lib.c, gm_ead_lib.c */
static void vec_scale(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 2, ea_, 1, 0); }
    { double a_ = frsp(F(0) * F(1)), b_ = frsp(ctx->ps1[0] * F(1)); F(0) = a_; ctx->ps1[0] = b_; }
    { double a_ = frsp(F(2) * F(1)), b_ = frsp(ctx->ps1[2] * F(1)); F(1) = a_; ctx->ps1[1] = b_; }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_st(ctx, base, 1, ea_, 1, 0); }
}

/* 0x801C1470 PSVECNormalize - PSVECNormalize(src, unit): the reciprocal square root estimate and one Newton step, as the Wii
   called by: C_MTXLookAt, PSVECSquareDistance, Set__Q34nw4r4math5PLANEFPCQ34nw4r4math4VEC3PCQ34nw4r4math4VEC3PCQ34nw4r4math4VEC3, fn_802389F0, fn_802394E0, fn_80248330, fn_8024A6E0, fn_8024ABD0, ... (27 in all) */
static void vec_normalize(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 3, ea_, 1, 0); }
    { double a_ = frsp(F(2) * F(2)), b_ = frsp(ctx->ps1[2] * ctx->ps1[2]); F(5) = a_; ctx->ps1[5] = b_; }
    LFS(0, F_0_5_E168);
    LFS(1, F_3_E16C);
    { double a_ = frsp(F(3) * F(3) + F(5)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3] + ctx->ps1[5]); F(4) = a_; ctx->ps1[4] = b_; }
    { double a_ = frsp(F(4) + ctx->ps1[5]), b_ = frsp(ctx->ps1[3]); F(4) = a_; ctx->ps1[4] = b_; }
    F(5) = frsqrte(F(4));
    FS(6, F(5) * F(5));
    FS(0, F(5) * F(0));
    FS(6, -(F(6) * F(4) - F(1)));
    FS(5, F(6) * F(0));
    { double a_ = frsp(F(2) * F(5)), b_ = frsp(ctx->ps1[2] * F(5)); F(2) = a_; ctx->ps1[2] = b_; }
    { double a_ = frsp(F(3) * F(5)), b_ = frsp(ctx->ps1[3] * F(5)); F(3) = a_; ctx->ps1[3] = b_; }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 8); psq_st(ctx, base, 3, ea_, 1, 0); }
}

/* 0x801C14C0 PSVECMag - PSVECMag(v): the length (0 for a zero vector)
   called by: fn_8004FFA0, fn_80080670, fn_800B70F0[hooked], fn_800B95E0, fn_800B9A90, fn_800B9FC0, fn_800BA240, fn_800D3380, ... (81 in all) */
static void vec_mag(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
    LFS(4, F_0_5_E168);
    { double a_ = frsp(F(0) * F(0)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
    LFS(1, R(3) + 8);
    FS(2, F(4) - F(4));
    { double a_ = frsp(F(1) * F(1) + F(0)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(1) + ctx->ps1[0]), b_ = frsp(ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
    cr_fcmp(ctx, 0, F(1), F(2));
    if (!CR_BIT(ctx, 2)) {
        F(0) = frsqrte(F(1));
        LFS(3, F_3_E16C);
        FS(2, F(0) * F(0));
        FS(0, F(0) * F(4));
        FS(2, -(F(2) * F(1) - F(3)));
        FS(0, F(2) * F(0));
        FS(1, F(1) * F(0));
    }
}

/* 0x801C1510 PSVECDotProduct - PSVECDotProduct(a, b)
   called by: PSVECSquareDistance */
static void vec_dot(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 4); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 4); psq_l(ctx, base, 3, ea_, 0, 0); }
    { double a_ = frsp(F(2) * F(3)), b_ = frsp(ctx->ps1[2] * ctx->ps1[3]); F(2) = a_; ctx->ps1[2] = b_; }
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 4, ea_, 0, 0); }
    { double a_ = frsp(F(5) * F(4) + F(2)), b_ = frsp(ctx->ps1[5] * ctx->ps1[4] + ctx->ps1[2]); F(3) = a_; ctx->ps1[3] = b_; }
    { double a_ = frsp(F(3) + ctx->ps1[2]), b_ = frsp(ctx->ps1[2]); F(1) = a_; ctx->ps1[1] = b_; }
}

/* 0x801C1530 PSVECCrossProduct - PSVECCrossProduct(a, b, a x b)
   called by: C_MTXLookAt, Set__Q34nw4r4math5PLANEFPCQ34nw4r4math4VEC3PCQ34nw4r4math4VEC3PCQ34nw4r4math4VEC3, fn_802389F0, fn_80248330, fn_8024A6E0, fn_8024ABD0, fn_8024EE30, fn_8024F4B0, ... (26 in all) */
static void vec_cross(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
    LFS(2, R(3) + 8);
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
    { double a_ = ctx->ps1[1], b_ = F(1); F(6) = a_; ctx->ps1[6] = b_; }
    LFS(3, R(4) + 8);
    { double a_ = frsp(F(1) * F(2)), b_ = frsp(ctx->ps1[1] * ctx->ps1[2]); F(4) = a_; ctx->ps1[4] = b_; }
    { double a_ = frsp(F(1) * F(0)), b_ = frsp(ctx->ps1[1] * F(0)); F(7) = a_; ctx->ps1[7] = b_; }
    { double a_ = frsp(F(0) * F(3) - F(4)), b_ = frsp(ctx->ps1[0] * ctx->ps1[3] - ctx->ps1[4]); F(5) = a_; ctx->ps1[5] = b_; }
    { double a_ = frsp(F(0) * F(6) - F(7)), b_ = frsp(ctx->ps1[0] * ctx->ps1[6] - ctx->ps1[7]); F(8) = a_; ctx->ps1[8] = b_; }
    { double a_ = ctx->ps1[5], b_ = ctx->ps1[5]; F(9) = a_; ctx->ps1[9] = b_; }
    { double a_ = F(5), b_ = ctx->ps1[8]; F(10) = a_; ctx->ps1[10] = b_; }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 9, ea_, 1, 0); }
    { double a_ = -F(10), b_ = -ctx->ps1[10]; F(10) = a_; ctx->ps1[10] = b_; }
    { uint32_t ea_ = (uint32_t)(R(5) + 4); psq_st(ctx, base, 10, ea_, 0, 0); }
}

/* 0x801C1570 PSVECSquareDistance - C_VECHalfAngle(a, b, half) (by use; the symbol map calls it PSVECSquareDistance): both negated and normalised, their sum normalised when it isn't zero
   called by: fn_8024ABD0, fn_802C9C40, gm_nw4r_g3d_core.c */
static void vec_half_angle(GM_CTX) {
    I2_FN(0x801C1570u);
    LFS(2, R(3) + 0);
    LFS(1, R(3) + 4);
    LFS(0, R(3) + 8);
    ctx->f[5].u = ctx->f[2].u ^ 0x8000000000000000ull;
    ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
    LFS(2, R(4) + 0);
    ctx->f[3].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(1, R(4) + 4);
    ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
    LFS(0, R(4) + 8);
    R(3) = R(1) + 32;
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    STFS(R(1) + 32, 5);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(1) + 36, 4);
    NV_R(31, R(5));
    R(4) = R(3);
    STFS(R(1) + 40, 3);
    STFS(R(1) + 20, 2);
    STFS(R(1) + 24, 1);
    STFS(R(1) + 28, 0);
    BL(0x801C15D8u, hle_PSVECNormalize);
    R(3) = R(1) + 20;
    R(4) = R(3);
    BL(0x801C15E4u, hle_PSVECNormalize);
    R(3) = R(1) + 32;
    R(4) = R(1) + 20;
    R(5) = R(1) + 8;
    BL(0x801C15F4u, hle_PSVECAdd);
    R(3) = R(1) + 8;
    R(4) = R(3);
    BL(0x801C1600u, hle_PSVECDotProduct);
    LFS(0, D_0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = gm_u32(R(1) + 8);
        R(0) = gm_u32(R(1) + 12);
        gm_set_u32(R(31) + 4, R(0));
        gm_set_u32(R(31) + 0, R(3));
        R(0) = gm_u32(R(1) + 16);
        gm_set_u32(R(31) + 8, R(0));
    } else {
        R(4) = R(31);
        R(3) = R(1) + 8;
        BL(0x801C1618u, hle_PSVECNormalize);
    }
}

/* 0x801C1650 fn_801C1650 - PSVECSquareDistance(a, b) (by use; the symbol map leaves it unnamed)
   called by: fn_80079E80, fn_800F6500, fn_800F8DB0, fn_800F8E90, fn_80114050, fn_80288390[hooked], fn_80291100[hooked], rel:d_basesNP@80876C84, ... (78 in all) */
static void vec_square_distance(GM_CTX) {
    { uint32_t ea_ = (uint32_t)(R(3) + 4); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 4); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 2, ea_, 0, 0); }
    { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
    { double a_ = frsp(F(2) - F(0)), b_ = frsp(ctx->ps1[2] - ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
    { double a_ = frsp(F(3) * F(3)), b_ = frsp(ctx->ps1[3] * ctx->ps1[3]); F(3) = a_; ctx->ps1[3] = b_; }
    { double a_ = frsp(F(0) * F(0) + F(3)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0] + ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
    { double a_ = frsp(F(1) + ctx->ps1[3]), b_ = frsp(ctx->ps1[3]); F(1) = a_; ctx->ps1[1] = b_; }
}

/* 0x801C1680 C_QUATMtx - C_QUATMtx(q, m): the quaternion of a rotation matrix
   called by: fn_80169600, fn_80248330, gm_m3d.c, gm_nw4r_g3d.c */
static void quat_mtx(GM_CTX) {
    I2_FN(0x801C1680u);
    LFS(3, R(4) + 0);
    R(6) = 0x802F0000u;
    LFS(2, R(4) + 20);
    NV_R(31, R(3));
    { uint32_t ea_ = D_802F6AD0; R(5) = ld32(base, ea_); R(6) = ea_; }
    NV_R(25, R(4));
    FS(1, F(3) + F(2));
    LFS(0, R(4) + 40);
    R(3) = gm_u32(D_802F6AD0_4);
    R(0) = gm_u32(D_802F6AD0_8);
    FS(1, F(0) + F(1));
    LFS(0, F_0_E17C);
    gm_set_u32(R(1) + 20, R(5));
    cr_fcmp(ctx, 0, F(1), F(0));
    gm_set_u32(R(1) + 24, R(3));
    gm_set_u32(R(1) + 28, R(0));
    if (!CR_BIT(ctx, 1)) {
        cr_fcmp(ctx, 0, F(2), F(3));
        R(5) = 0;
        if (CR_BIT(ctx, 1)) R(5) = 1;
        R(0) = rotl32(R(5), 4) & 0xFFFFFFF0u;
        R(3) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(0) = R(4) + R(0);
        LFS(1, R(4) + 40);
        LFS(0, R(3) + R(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) R(5) = 2;
        NV_R(26, rotl32(R(5), 2) & 0xFFFFFFFCu);
        R(3) = R(1) + 20;
        R(6) = gm_u32(R(3) + R(26));
        R(0) = rotl32(R(5), 4) & 0xFFFFFFF0u;
        NV_R(25, R(4) + R(0));
        LFS(0, F_1_E178);
        NV_R(28, rotl32(R(6), 2) & 0xFFFFFFFCu);
        R(0) = rotl32(R(6), 4) & 0xFFFFFFF0u;
        R(3) = gm_u32(R(3) + R(28));
        NV_R(29, R(4) + R(0));
        LFS(3, R(29) + R(28));
        R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
        NV_R(30, rotl32(R(3), 2) & 0xFFFFFFFCu);
        NV_R(27, R(4) + R(0));
        LFS(1, R(25) + R(26));
        LFS(2, R(27) + R(30));
        FS(2, F(3) + F(2));
        FS(1, F(1) - F(2));
        FS(1, F(0) + F(1));
        BL(0x801C17B8u, hle_fn_802E8868);
        F(5) = frsp(F(1));
        LFS(2, F_0_5_E180);
        LFS(0, F_0_E17C);
        R(3) = R(1) + 8;
        FS(1, F(2) * F(5));
        cr_fcmp(ctx, 0, F(0), F(5));
        STFS(R(3) + R(26), 1);
        if (!CR_BIT(ctx, 2)) FS(5, F(2) / F(5));
        LFS(2, R(25) + R(28));
        R(3) = R(1) + 8;
        LFS(0, R(29) + R(26));
        LFS(1, R(25) + R(30));
        FS(2, F(2) + F(0));
        LFS(0, R(27) + R(26));
        LFS(4, R(27) + R(28));
        FS(0, F(1) + F(0));
        LFS(3, R(29) + R(30));
        FS(1, F(5) * F(2));
        FS(2, F(4) - F(3));
        STFS(R(3) + R(28), 1);
        FS(0, F(5) * F(0));
        STFS(R(3) + R(30), 0);
        FS(3, F(5) * F(2));
        LFS(2, R(1) + 8);
        LFS(1, R(1) + 12);
        LFS(0, R(1) + 16);
        STFS(R(31) + 12, 3);
        STFS(R(31) + 0, 2);
        STFS(R(31) + 4, 1);
        STFS(R(31) + 8, 0);
    } else {
        LFS(0, F_1_E178);
        FS(1, F(0) + F(1));
        BL(0x801C16E4u, hle_fn_802E8868);
        F(7) = frsp(F(1));
        LFS(6, F_0_5_E180);
        LFS(5, R(25) + 36);
        LFS(4, R(25) + 24);
        FS(8, F(6) / F(7));
        LFS(3, R(25) + 8);
        LFS(2, R(25) + 32);
        LFS(1, R(25) + 16);
        LFS(0, R(25) + 4);
        FS(4, F(5) - F(4));
        FS(2, F(3) - F(2));
        FS(0, F(1) - F(0));
        FS(5, F(6) * F(7));
        FS(3, F(8) * F(4));
        FS(1, F(8) * F(2));
        STFS(R(31) + 12, 5);
        FS(0, F(8) * F(0));
        STFS(R(31) + 0, 3);
        STFS(R(31) + 4, 1);
        STFS(R(31) + 8, 0);
    }
    R(11) = R(1) + 64;
}

/* 0x801C1850 C_QUATSlerp - C_QUATSlerp(p, q, r, t)
   called by: fn_80169600, fn_80248330, gm_m3d.c, gm_nw4r_g3d.c */
static void quat_slerp(GM_CTX) {
    I2_FN(0x801C1850u);
    LFS(4, R(3) + 0);
    LFS(3, R(4) + 0);
    LFS(2, R(3) + 4);
    FS(3, F(4) * F(3));
    FMR(31, 1);
    LFS(0, R(4) + 4);
    FS(0, F(2) * F(0));
    LFS(4, R(3) + 8);
    LFS(2, R(4) + 8);
    FS(4, F(4) * F(2));
    LFS(6, R(3) + 12);
    FS(2, F(3) + F(0));
    LFS(5, R(4) + 12);
    FS(3, F(6) * F(5));
    LFS(0, F_0_E17C);
    FS(2, F(4) + F(2));
    LFS(30, F_1_E178);
    FS(2, F(3) + F(2));
    NV_R(31, R(5));
    NV_R(30, R(4));
    cr_fcmp(ctx, 0, F(2), F(0));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 0)) {
        ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
        ctx->f[30].u = ctx->f[30].u ^ 0x8000000000000000ull;
    }
    LFS(0, F_0_99999);
    cr_fcmp(ctx, 0, F(2), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_1_E178);
        FS(30, F(30) * F(1));
        FS(31, F(0) - F(1));
    } else {
        FMR(1, 2);
        BL(0x801C1904u, hle_fn_802E8608);
        F(29) = frsp(F(1));
        FMR(1, 29);
        BL(0x801C1910u, hle_sin);
        LFS(0, F_1_E178);
        F(28) = frsp(F(1));
        FS(0, F(0) - F(31));
        FS(1, F(0) * F(29));
        BL(0x801C1924u, hle_sin);
        F(0) = frsp(F(1));
        FS(1, F(31) * F(29));
        FS(31, F(0) / F(28));
        BL(0x801C1934u, hle_sin);
        F(0) = frsp(F(1));
        FS(0, F(0) / F(28));
        FS(30, F(30) * F(0));
    }
    LFS(0, R(29) + 0);
    LFS(2, R(30) + 0);
    LFS(1, R(29) + 4);
    FS(7, F(31) * F(0));
    LFS(0, R(30) + 4);
    FS(6, F(30) * F(2));
    LFS(3, R(29) + 8);
    FS(5, F(31) * F(1));
    FS(4, F(30) * F(0));
    LFS(2, R(30) + 8);
    FS(3, F(31) * F(3));
    LFS(1, R(29) + 12);
    FS(6, F(7) + F(6));
    LFS(0, R(30) + 12);
    FS(2, F(30) * F(2));
    STFS(R(31) + 0, 6);
    FS(4, F(5) + F(4));
    FS(1, F(31) * F(1));
    FS(0, F(30) * F(0));
    STFS(R(31) + 4, 4);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(31) + 8, 2);
    STFS(R(31) + 12, 0);
}


/* ================================================================== GX: init, shutdown and the fifo's records */

/* 0x801C19F0 fn_801C19F0 - __GXDefaultTexRegionCallback(obj, map) (by use): one of the 8 cache regions (by map, or by format for CI / compressed)
   called by: __GXInitGX */
static void gx_default_tex_region_cb(GM_CTX) {
    I2_FN(0x801C19F0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x801C1A14u, hle_fn_801C7220);
    NV_R(31, R(3));
    R(3) = R(29);
    BL(0x801C1A20u, hle_fn_801C7250);
    R(0) = R(31) - 8;
    R(4) = rotl32(R(30), 29) & 0xE0000000u;
    R(5) = rotl32(R(30), 1) & 0x1u;
    R(4) = R(4) - R(5);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    R(0) = rotl32(R(4), 3) & 0xFFFFFFFFu;
    NV_R(30, R(0) + R(5));
    if (!CR_BIT(ctx, 1)) {
        R(3) = gm_u32(__GXDATA);
        R(0) = rotl32(R(30), 4) & 0xFFFFFFF0u;
        R(3) = R(3) + R(0);
        R(3) = R(3) + 600;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 6);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(__GXDATA);
                R(0) = rotl32(R(30), 4) & 0xFFFFFFF0u;
                R(3) = R(3) + R(0);
                R(3) = R(3) + 600;
            } else {
                R(3) = gm_u32(__GXDATA);
                R(0) = rotl32(R(30), 4) & 0xFFFFFFF0u;
                R(3) = R(3) + R(0);
                R(3) = R(3) + 728;
            }
        } else {
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(__GXDATA);
                R(0) = rotl32(R(30), 4) & 0xFFFFFFF0u;
                R(3) = R(3) + R(0);
                R(3) = R(3) + 728;
            } else {
                R(3) = gm_u32(__GXDATA);
                R(0) = rotl32(R(30), 4) & 0xFFFFFFF0u;
                R(3) = R(3) + R(0);
                R(3) = R(3) + 856;
            }
        }
    }
}

/* 0x801C1AE0 __GXDefaultTlutRegionCallback - __GXDefaultTlutRegionCallback(tlut): its region in __GXData, 0 past the 20
   called by: __GXInitGX */
static void gx_default_tlut_region_cb(GM_CTX) {
    cr_cmp_u(ctx, 0, R(3), 0x14u);
    if (CR_BIT(ctx, 0)) {
        R(4) = gm_u32(__GXDATA);
        R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
        R(3) = R(4) + R(0);
        R(3) = R(3) + 984;
    } else {
        R(3) = 0;
    }
}

/* 0x801C1B10 fn_801C1B10 - __GXShutdown(final) (by use; the OS shutdown function): waits until the GP has been idle for 10 ms (the token count steady), then the callbacks off
   called by: data@80340E10 */
static void gx_shutdown(GM_CTX) {
    I2_FN(0x801C1B10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(D_8042A8B0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x801C1B80u, hle_OSGetTime);
            R(5) = gm_u32(__MEMREG);
            R(7) = gm_u16(R(5) + 78);
            for (;;) {
                R(0) = R(7);
                R(10) = gm_u16(R(5) + 80);
                R(7) = gm_u16(R(5) + 78);
                cr_cmp_u(ctx, 0, R(7), R(0));
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
            }
            R(5) = gm_u32(D_8042A8AC);
            R(0) = 0;
            R(6) = gm_u32(D_8042A8A8);
            R(9) = rotl32(R(7), 16) & 0xFFFF0000u;
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(5)) + (uint32_t)(R(4)) + 1; R(8) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            R(5) = 10;
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(3)) + ctx->xer_ca; R(7) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            R(6) = R(0) ^ 0x80000000u;
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(5)) + (uint32_t)(R(8)) + 1; R(5) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            R(0) = R(7) ^ 0x80000000u;
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(0)) + ctx->xer_ca; R(6) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            R(5) = R(9) |R(10);
            { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(0)) + ctx->xer_ca; R(6) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
            R(6) = (uint32_t)-(int32_t)R(6);
            CR0(ctx, R(6));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(D_8042A8A0);
                cr_cmp_u(ctx, 0, R(5), R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 1;
                } else {
                    gm_set_u32(D_8042A8A8, R(3));
                    R(3) = 0;
                    gm_set_u32(D_8042A8A0, R(5));
                    gm_set_u32(D_8042A8AC, R(4));
                }
            } else {
                R(3) = 0;
            }
        } else {
            R(5) = gm_u32(__MEMREG);
            R(4) = gm_u16(R(5) + 78);
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = R(4);
                R(3) = gm_u16(R(5) + 80);
                R(4) = gm_u16(R(5) + 78);
                cr_cmp_u(ctx, 0, R(4), R(0));
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
            }
            R(0) = rotl32(R(4), 16) & 0xFFFF0000u;
            R(0) = R(0) |R(3);
            gm_set_u32(D_8042A8A0, R(0));
            BL(0x801C1B64u, hle_OSGetTime);
            gm_set_u32(D_8042A8A8, R(3));
            R(0) = 1;
            R(3) = 0;
            gm_set_u32(D_8042A8AC, R(4));
            gm_set_u32(D_8042A8B0, R(0));
        }
        return;
    }
    R(3) = 0;
    BL(0x801C1C08u, hle_fn_801C34F0);
    R(3) = 0;
    BL(0x801C1C10u, hle_fn_801C50D0);
    R(3) = 0;
    BL(0x801C1C18u, hle_fn_801C51B0);
    R(3) = 0xCC010000u;
    NV_R(31, 0);
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    BL(0x801C1C44u, hle_PPCSync);
    R(4) = gm_u32(__CPREG);
    R(5) = 3;
    R(3) = gm_u32(__GXDATA);
    R(0) = 1;
    gm_set_u16(R(4) + 2, R(31));
    R(4) = gm_u32(__CPREG);
    gm_set_u16(R(4) + 4, R(5));
    gm_set_u8(R(3) + 1530, R(0));
    BL(0x801C1C68u, hle_fn_801C4B70);
    R(3) = 1;
}

/* 0x801C1C80 __GXInitRevisionBits - __GXInitRevisionBits (by use): the GP's revision-dependent register defaults, to the fifo
   called by: GXInit, fn_801C4CE0 */
static void gx_init_revision_bits(GM_CTX) {
    R(0) = 2;
    R(6) = gm_u32(__GXDATA);
    R(7) = 0;
    R(5) = 8;
    R(4) = 0xCC010000u;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(6) + 28);
        R(3) = R(7) | 0x80u;
        R(7) = R(7) + 1;
        R(0) = R(0) | 0x40000000u;
        gm_set_u32(R(6) + 28, R(0));
        R(0) = gm_u32(R(6) + 60);
        R(0) = R(0) | 0x80000000u;
        gm_set_u32(R(6) + 60, R(0));
        gm_set_u8(R(4) - 32768, R(5));
        gm_set_u8(R(4) - 32768, R(3));
        R(3) = R(7) | 0x80u;
        R(7) = R(7) + 1;
        R(0) = gm_u32(R(6) + 60);
        gm_set_u32(R(4) - 32768, R(0));
        R(0) = gm_u32(R(6) + 32);
        R(0) = R(0) | 0x40000000u;
        gm_set_u32(R(6) + 32, R(0));
        R(0) = gm_u32(R(6) + 64);
        R(0) = R(0) | 0x80000000u;
        gm_set_u32(R(6) + 64, R(0));
        gm_set_u8(R(4) - 32768, R(5));
        gm_set_u8(R(4) - 32768, R(3));
        R(3) = R(7) | 0x80u;
        R(7) = R(7) + 1;
        R(0) = gm_u32(R(6) + 64);
        gm_set_u32(R(4) - 32768, R(0));
        R(0) = gm_u32(R(6) + 36);
        R(0) = R(0) | 0x40000000u;
        gm_set_u32(R(6) + 36, R(0));
        R(0) = gm_u32(R(6) + 68);
        R(0) = R(0) | 0x80000000u;
        gm_set_u32(R(6) + 68, R(0));
        gm_set_u8(R(4) - 32768, R(5));
        gm_set_u8(R(4) - 32768, R(3));
        R(3) = R(7) | 0x80u;
        R(7) = R(7) + 1;
        R(0) = gm_u32(R(6) + 68);
        gm_set_u32(R(4) - 32768, R(0));
        R(0) = gm_u32(R(6) + 40);
        R(0) = R(0) | 0x40000000u;
        gm_set_u32(R(6) + 40, R(0));
        R(0) = gm_u32(R(6) + 72);
        R(0) = R(0) | 0x80000000u;
        gm_set_u32(R(6) + 72, R(0));
        gm_set_u8(R(4) - 32768, R(5));
        gm_set_u8(R(4) - 32768, R(3));
        R(0) = gm_u32(R(6) + 72);
        R(6) = R(6) + 16;
        gm_set_u32(R(4) - 32768, R(0));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(7) = 0xCC010000u;
    R(8) = 16;
    gm_set_u8(R(7) - 32768, R(8));
    R(4) = 0;
    R(0) = 4096;
    R(5) = 4114;
    gm_set_u32(R(7) - 32768, R(0));
    R(0) = R(4) | 0x3Fu;
    R(6) = R(4) | 0x1u;
    R(3) = 88;
    gm_set_u32(R(7) - 32768, R(0));
    R(4) = R(4) | 0xFu;
    R(0) = 97;
    gm_set_u8(R(7) - 32768, R(8));
    R(4) = (rotl32(R(3), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
    gm_set_u32(R(7) - 32768, R(5));
    gm_set_u32(R(7) - 32768, R(6));
    gm_set_u8(R(7) - 32768, R(0));
    gm_set_u32(R(7) - 32768, R(4));
}

/* 0x801C1DB0 GXInit - GXInit(base, size): the register pointers, the fifo (FifoObj), the shutdown function, the PE, then __GXInitGX; returns &FifoObj
   called by: fn_802BC670, gm_nw4r_g3d.c, rt_gx.c */
static void gx_init_lib(GM_CTX) {
    I2_FN(0x801C1DB0u);
    NV_R(27, R(3));
    R(3) = gm_u32(__GXVERSION);
    NV_R(26, R(4));
    BL(0x801C1DD4u, hle_OSRegisterVersion);
    NV_R(31, gm_u32(__GXDATA));
    R(0) = 0;
    NV_R(29, 1);
    R(3) = 1;
    gm_set_u8(R(31) + 1528, R(0));
    R(4) = 0;
    gm_set_u8(R(31) + 1529, R(29));
    gm_set_u8(R(31) + 1530, R(29));
    gm_set_u32(R(31) + 1508, R(0));
    gm_set_u32(R(31) + 1512, R(0));
    BL(0x801C1E00u, hle_GXSetMisc);
    R(4) = 0xCC000000u;
    gm_set_u32(__CPREG, R(4));
    R(5) = R(4) + 12288;
    R(3) = R(4) + 4096;
    R(0) = R(4) + 16384;
    gm_set_u32(__PIREG, R(5));
    gm_set_u32(__PEREG, R(3));
    gm_set_u32(__MEMREG, R(0));
    BL(0x801C1E24u, hle___GXFifoInit);
    NV_R(28, 0x80390000u);
    R(4) = R(27);
    R(5) = R(26);
    R(3) = FIFOOBJ;
    BL(0x801C1E38u, hle_GXInitFifoBase);
    R(3) = FIFOOBJ;
    BL(0x801C1E40u, hle_GXSetCPUFifo);
    R(3) = FIFOOBJ;
    BL(0x801C1E48u, hle_GXSetGPFifo);
    R(0) = gm_u32(D_8042A8B4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = GXSHUTDOWNFUNCINFO;
        BL(0x801C1E60u, hle_OSRegisterShutdownFunction);
        gm_set_u32(D_8042A8B4, R(29));
    }
    BL(0x801C1E68u, hle___GXPEInit);
    BL(0x801C1E6Cu, hle_PPCMfhid2);
    R(4) = 0xC010000u;
    NV_R(28, R(3));
    R(3) = R(4) - 32768;
    BL(0x801C1E7Cu, hle_PPCMtwpar);
    R(3) = R(28) | 0x40000000u;
    BL(0x801C1E84u, hle_PPCMthid2);
    R(3) = gm_u32(__GXDATA);
    R(8) = 0;
    R(0) = 15;
    R(5) = 255;
    gm_set_u32(R(3) + 596, R(8));
    R(5) = (rotl32(R(0), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    R(0) = 34;
    R(4) = 0;
    gm_set_u32(R(3) + 372, R(5));
    R(4) = (rotl32(R(0), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
    R(0) = 8;
    R(9) = R(3);
    gm_set_u32(R(3) + 124, R(4));
    NV_R(26, 0);
    R(10) = 192;
    R(6) = 255;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(9) + 384, R(8));
        R(7) = rotl32(R(26), 1) & 0xFFFFFFFCu;
        NV_R(27, R(3) + R(7));
        R(12) = rotl32(R(26), 31) & 0x7FFFFFFFu;
        gm_set_u32(R(9) + 448, R(8));
        NV_R(26, R(26) + 1);
        R(11) = R(10) + 1;
        R(5) = R(12) + 246;
        gm_set_u32(R(27) + 336, R(8));
        R(0) = R(12) + 40;
        R(7) = rotl32(R(26), 1) & 0xFFFFFFFCu;
        R(12) = rotl32(R(26), 31) & 0x7FFFFFFFu;
        gm_set_u32(R(9) + 1444, R(6));
        NV_R(26, R(26) + 1);
        R(4) = gm_u32(R(9) + 384);
        R(4) = (rotl32(R(10), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(9) + 384, R(4));
        R(4) = gm_u32(R(9) + 448);
        R(4) = (rotl32(R(11), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(9) + 448, R(4));
        R(11) = R(10) + 3;
        R(10) = R(10) + 2;
        R(4) = gm_u32(R(27) + 512);
        R(4) = (rotl32(R(5), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(27) + 512, R(4));
        R(5) = R(12) + 246;
        R(4) = gm_u32(R(27) + 336);
        R(4) = (rotl32(R(0), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(27) + 336, R(4));
        NV_R(27, R(3) + R(7));
        R(0) = R(12) + 40;
        gm_set_u32(R(9) + 388, R(8));
        gm_set_u32(R(9) + 452, R(8));
        gm_set_u32(R(27) + 336, R(8));
        gm_set_u32(R(9) + 1448, R(6));
        R(4) = gm_u32(R(9) + 388);
        R(4) = (rotl32(R(10), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(9) + 388, R(4));
        R(10) = R(10) + 2;
        R(4) = gm_u32(R(9) + 452);
        R(4) = (rotl32(R(11), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(9) + 452, R(4));
        R(9) = R(9) + 8;
        R(4) = gm_u32(R(27) + 512);
        R(4) = (rotl32(R(5), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(27) + 512, R(4));
        R(4) = gm_u32(R(27) + 336);
        R(4) = (rotl32(R(0), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(27) + 336, R(4));
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(4) = 39;
    R(0) = 2;
    R(5) = 0;
    R(5) = (rotl32(R(4), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    gm_set_u32(R(31) + 368, R(5));
    R(5) = 48;
    ctx->ctr = R(0);
    for (;;) {
        R(4) = 0;
        R(6) = R(5) + 1;
        R(4) = (rotl32(R(5), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(3) + 264, R(4));
        R(0) = 0;
        R(0) = (rotl32(R(6), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
        gm_set_u32(R(3) + 296, R(0));
        R(6) = R(5) + 3;
        R(5) = R(5) + 2;
        R(4) = 0;
        R(0) = 0;
        R(4) = (rotl32(R(5), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(3) + 268, R(4));
        R(0) = (rotl32(R(6), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
        R(6) = R(5) + 3;
        gm_set_u32(R(3) + 300, R(0));
        R(5) = R(5) + 2;
        R(4) = 0;
        R(0) = 0;
        R(4) = (rotl32(R(5), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(3) + 272, R(4));
        R(0) = (rotl32(R(6), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
        R(6) = R(5) + 3;
        gm_set_u32(R(3) + 304, R(0));
        R(5) = R(5) + 2;
        R(4) = 0;
        R(0) = 0;
        R(4) = (rotl32(R(5), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(3) + 276, R(4));
        R(0) = (rotl32(R(6), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
        R(5) = R(5) + 2;
        gm_set_u32(R(3) + 308, R(0));
        R(3) = R(3) + 16;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    NV_R(30, gm_u32(__GXDATA));
    R(3) = 0x10620000u;
    R(4) = 32;
    R(0) = 33;
    R(5) = gm_u32(R(30) + 328);
    R(5) = (rotl32(R(4), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    gm_set_u32(R(30) + 328, R(5));
    R(4) = 65;
    R(7) = 66;
    R(6) = 64;
    R(5) = gm_u32(R(30) + 332);
    R(5) = (rotl32(R(0), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    gm_set_u32(R(30) + 332, R(5));
    R(5) = 67;
    LFS(1, F_1_67772e07);
    R(0) = 0;
    R(8) = gm_u32(R(30) + 544);
    R(8) = (rotl32(R(4), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
    gm_set_u32(R(30) + 544, R(8));
    R(4) = 0x80000000u;
    LFS(0, F_0_E190);
    R(3) = R(3) + 19923;
    R(8) = gm_u32(R(30) + 548);
    R(8) = (rotl32(R(7), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
    gm_set_u32(R(30) + 548, R(8));
    R(7) = gm_u32(R(30) + 552);
    R(7) = (rotl32(R(6), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
    gm_set_u32(R(30) + 552, R(7));
    R(6) = gm_u32(R(30) + 556);
    R(6) = (rotl32(R(5), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    gm_set_u32(R(30) + 556, R(6));
    R(5) = gm_u32(R(30) + 588);
    R(5) = R(5) & 0xFFFFFE7Fu;
    gm_set_u32(R(30) + 588, R(5));
    STFS(R(30) + 1376, 1);
    STFS(R(30) + 1372, 0);
    gm_set_u32(R(30) + 1532, R(0));
    gm_set_u8(R(30) + 1531, R(0));
    R(0) = gm_u32(D_800000F8);
    R(0) = ((uint64_t)R(3) * R(0)) >> 32;
    NV_R(26, rotl32(R(0), 27) & 0x7FFFFFFu);
    BL(0x801C20DCu, hle___GXFlushTextureState);
    NV_R(29, 0xCC010000u);
    R(0) = rotl32(R(26), 21) & 0x1FFFFFu;
    NV_R(28, 97);
    gm_set_u8(R(29) - 32768, R(28));
    R(0) = R(0) | 0x69000000u;
    R(0) = R(0) | 0x400u;
    gm_set_u32(R(29) - 32768, R(0));
    BL(0x801C20FCu, hle___GXFlushTextureState);
    R(3) = 0x3E100000u;
    gm_set_u8(R(29) - 32768, R(28));
    R(0) = R(3) - 31775;
    R(0) = ((uint64_t)R(0) * R(26)) >> 32;
    R(0) = rotl32(R(0), 22) & 0x3FFFFFu;
    R(0) = R(0) | 0x46000000u;
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(29) - 32768, R(0));
    BL(0x801C2120u, hle___GXInitRevisionBits);
    NV_R(29, R(30) + 600);
    NV_R(27, R(30) + 728);
    NV_R(30, R(30) + 856);
    NV_R(28, GXTEXREGIONADDRTABLE);
    NV_R(26, 0);
    for (;;) {
        R(5) = gm_u32(R(28) + 0);
        R(3) = R(29);
        R(7) = gm_u32(R(28) + 32);
        R(4) = 0;
        R(6) = 0;
        R(8) = 0;
        BL(0x801C2154u, hle_GXInitTexCacheRegion);
        R(5) = gm_u32(R(28) + 64);
        R(3) = R(27);
        R(7) = gm_u32(R(28) + 96);
        R(4) = 0;
        R(6) = 0;
        R(8) = 0;
        BL(0x801C2170u, hle_GXInitTexCacheRegion);
        R(5) = gm_u32(R(28) + 128);
        R(3) = R(30);
        R(7) = gm_u32(R(28) + 160);
        R(4) = 1;
        R(6) = 0;
        R(8) = 0;
        BL(0x801C218Cu, hle_GXInitTexCacheRegion);
        NV_R(26, R(26) + 1);
        NV_R(29, R(29) + 16);
        cr_cmp_u(ctx, 0, R(26), 0x8u);
        NV_R(27, R(27) + 16);
        NV_R(30, R(30) + 16);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(29, R(31) + 984);
    NV_R(27, 0);
    NV_R(28, 0xC0000u);
    for (;;) {
        R(3) = R(29);
        R(4) = R(28);
        R(5) = 16;
        BL(0x801C21C4u, hle_GXInitTlutRegion);
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 16);
        cr_cmp_u(ctx, 0, R(27), 0x10u);
        NV_R(28, R(28) + 8192);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(29, R(31) + 984);
    NV_R(27, 0);
    NV_R(28, 0xE0000u);
    for (;;) {
        R(0) = R(27) + 16;
        R(4) = R(28);
        R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
        R(5) = 64;
        R(3) = R(29) + R(0);
        BL(0x801C21FCu, hle_GXInitTlutRegion);
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 0x10000u);
        cr_cmp_u(ctx, 0, R(27), 0x4u);
        NV_R(28, R(28) - 32768);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = gm_u32(__CPREG);
    R(11) = 0;
    R(9) = 0xCC010000u;
    R(10) = 8;
    gm_set_u16(R(3) + 6, R(11));
    R(8) = 32;
    R(7) = 16;
    R(3) = 4102;
    R(0) = gm_u32(R(31) + 1524);
    R(6) = 97;
    R(5) = 0x23000000u;
    R(4) = 0x24000000u;
    R(0) = R(0) & 0xFFFFFF0Fu;
    gm_set_u32(R(31) + 1524, R(0));
    R(0) = 0x67000000u;
    gm_set_u8(R(9) - 32768, R(10));
    gm_set_u8(R(9) - 32768, R(8));
    R(8) = gm_u32(R(31) + 1524);
    gm_set_u32(R(9) - 32768, R(8));
    gm_set_u8(R(9) - 32768, R(7));
    gm_set_u32(R(9) - 32768, R(3));
    R(3) = 0;
    gm_set_u32(R(9) - 32768, R(11));
    gm_set_u8(R(9) - 32768, R(6));
    gm_set_u32(R(9) - 32768, R(5));
    gm_set_u8(R(9) - 32768, R(6));
    gm_set_u32(R(9) - 32768, R(4));
    gm_set_u8(R(9) - 32768, R(6));
    gm_set_u32(R(9) - 32768, R(0));
    BL(0x801C2288u, hle___GXSetIndirectMask);
    R(3) = 2;
    BL(0x801C2290u, hle___GXSetTmemConfig);
    BL(0x801C2294u, hle___GXInitGX);
    R(11) = R(1) + 32;
    R(3) = FIFOOBJ;
}

/* 0x801C22C0 __GXInitGX - __GXInitGX (by use): every piece of GX state to its default, through the setters
   called by: GXInit */
static void gx_init_gx(GM_CTX) {
    I2_FN(0x801C22C0u);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 112, R(0));
    NV_R(28, D_80340BE0);
    NV_R(31, gm_u32(F_3_00397));
    NV_R(30, 0);
    gm_set_u32(R(1) + 120, R(0));
    NV_R(29, gm_u32(F_NAN));
    BL(0x801C22F8u, hle_VIGetTvFormat);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if (CR_BIT(ctx, 2)) {
        NV_R(27, D_80341120);
    } else if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
        if (CR_BIT(ctx, 2)) {
            NV_R(27, D_80341198);
        } else {
            NV_R(27, D_803410A8);
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(27, D_803410A8);
        } else if (!CR_BIT(ctx, 0)) {
            NV_R(27, D_8034115C);
        } else {
            NV_R(27, D_803410A8);
        }
    }
    R(4) = 0x1000000u;
    gm_set_u32(R(1) + 28, R(31));
    R(3) = R(1) + 28;
    R(4) = R(4) - 1;
    BL(0x801C236Cu, hle_fn_801C5EC0);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x801C2388u, hle_GXSetTexCoordGen2);
    R(3) = 1;
    R(4) = 1;
    R(5) = 5;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x801C23A4u, hle_GXSetTexCoordGen2);
    R(3) = 2;
    R(4) = 1;
    R(5) = 6;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x801C23C0u, hle_GXSetTexCoordGen2);
    R(3) = 3;
    R(4) = 1;
    R(5) = 7;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x801C23DCu, hle_GXSetTexCoordGen2);
    R(3) = 4;
    R(4) = 1;
    R(5) = 8;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x801C23F8u, hle_GXSetTexCoordGen2);
    R(3) = 5;
    R(4) = 1;
    R(5) = 9;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x801C2414u, hle_GXSetTexCoordGen2);
    R(3) = 6;
    R(4) = 1;
    R(5) = 10;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x801C2430u, hle_GXSetTexCoordGen2);
    R(3) = 7;
    R(4) = 1;
    R(5) = 11;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x801C244Cu, hle_GXSetTexCoordGen2);
    R(3) = 1;
    BL(0x801C2454u, hle_GXSetNumTexGens);
    BL(0x801C2458u, hle_GXClearVtxDesc);
    BL(0x801C245Cu, hle_GXInvalidateVtxCache);
    NV_R(31, 9);
    for (;;) {
        R(4) = gm_u32(__GXDATA);
        R(3) = R(31);
        R(5) = 0;
        BL(0x801C2470u, hle_GXSetArray);
        NV_R(31, R(31) + 1);
        cr_cmp_u(ctx, 0, R(31), 0x18u);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = D_80340BE0_80;
        BL(0x801C248Cu, hle_fn_801C4250);
        NV_R(31, R(31) + 1);
        cr_cmp_u(ctx, 0, R(31), 0x8u);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 6;
    R(4) = 0;
    BL(0x801C24A4u, hle_GXSetLineWidth);
    R(3) = 6;
    R(4) = 0;
    BL(0x801C24B0u, hle_GXSetPointSize);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C24C0u, hle_fn_801C5820);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C24D0u, hle_fn_801C5820);
    R(3) = 2;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C24E0u, hle_fn_801C5820);
    R(3) = 3;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C24F0u, hle_fn_801C5820);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C2500u, hle_fn_801C5820);
    R(3) = 5;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C2510u, hle_fn_801C5820);
    R(3) = 6;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C2520u, hle_fn_801C5820);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C2530u, hle_fn_801C5820);
    LFS(0, F_0_E190);
    R(3) = R(1) + 64;
    LFS(1, F_1_E19C);
    R(4) = 0;
    STFS(R(1) + 64, 1);
    STFS(R(1) + 68, 0);
    STFS(R(1) + 72, 0);
    STFS(R(1) + 76, 0);
    STFS(R(1) + 80, 0);
    STFS(R(1) + 84, 1);
    STFS(R(1) + 88, 0);
    STFS(R(1) + 92, 0);
    STFS(R(1) + 96, 0);
    STFS(R(1) + 100, 0);
    STFS(R(1) + 104, 1);
    STFS(R(1) + 108, 0);
    BL(0x801C2574u, hle_GXLoadPosMtxImm);
    R(3) = R(1) + 64;
    R(4) = 0;
    BL(0x801C2580u, hle_GXLoadNrmMtxImm);
    R(3) = 0;
    BL(0x801C2588u, hle_GXSetCurrentMtx);
    R(3) = R(1) + 64;
    R(4) = 60;
    R(5) = 0;
    BL(0x801C2598u, hle_GXLoadTexMtxImm);
    R(3) = R(1) + 64;
    R(4) = 125;
    R(5) = 0;
    BL(0x801C25A8u, hle_GXLoadTexMtxImm);
    R(3) = gm_u16(R(27) + 4);
    R(0) = gm_u16(R(27) + 8);
    gm_set_u32(R(1) + 116, R(3));
    LFS(1, F_0_E190);
    gm_set_u32(R(1) + 124, R(0));
    { uint32_t ea_ = (uint32_t)(D_U2F); ctx->f[4].u = ld64(base, ea_); }
    FMR(2, 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 112); ctx->f[3].u = ld64(base, ea_); }
    FMR(5, 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 120); ctx->f[0].u = ld64(base, ea_); }
    FS(3, F(3) - F(4));
    LFS(6, F_1_E19C);
    FS(4, F(0) - F(4));
    BL(0x801C25E0u, hle_GXSetViewport);
    R(3) = D_80340BE0_150;
    BL(0x801C25E8u, hle_GXSetProjectionv);
    BL(0x801C25ECu, hle_fn_801C58F0);
    R(3) = 0;
    BL(0x801C25F4u, hle_fn_801C58B0);
    R(3) = 2;
    BL(0x801C25FCu, hle_GXSetCullMode);
    R(3) = 0;
    BL(0x801C2604u, hle_GXSetClipMode);
    R(5) = gm_u16(R(27) + 4);
    R(3) = 0;
    R(6) = gm_u16(R(27) + 6);
    R(4) = 0;
    BL(0x801C2618u, hle_GXSetScissor);
    R(3) = 0;
    R(4) = 0;
    BL(0x801C2624u, hle_fn_801C9D20);
    R(3) = 0;
    BL(0x801C262Cu, hle_GXSetNumChans);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x801C264Cu, hle_GXSetChanCtrl);
    gm_set_u32(R(1) + 24, R(30));
    R(4) = R(1) + 24;
    R(3) = 4;
    BL(0x801C265Cu, hle_GXSetChanAmbColor);
    gm_set_u32(R(1) + 20, R(29));
    R(4) = R(1) + 20;
    R(3) = 4;
    BL(0x801C266Cu, hle_GXSetChanMatColor);
    R(3) = 5;
    R(4) = 0;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x801C268Cu, hle_GXSetChanCtrl);
    gm_set_u32(R(1) + 16, R(30));
    R(4) = R(1) + 16;
    R(3) = 5;
    BL(0x801C269Cu, hle_GXSetChanAmbColor);
    gm_set_u32(R(1) + 12, R(29));
    R(4) = R(1) + 12;
    R(3) = 5;
    BL(0x801C26ACu, hle_GXSetChanMatColor);
    BL(0x801C26B0u, hle_GXInvalidateTexAll);
    R(3) = FN_GX_DEFAULT_TEX_REGION_CB;
    BL(0x801C26BCu, hle_GXSetTlutRegionCallback);
    R(3) = FN___GXDEFAULTTLUTREGIONCALLBACK;
    BL(0x801C26C8u, hle_fn_801C7730);
    R(3) = R(1) + 32;
    R(4) = D_80340BE0_60;
    R(5) = 4;
    R(6) = 4;
    R(7) = 3;
    R(8) = 0;
    R(9) = 0;
    R(10) = 0;
    BL(0x801C26ECu, hle_GXInitTexObj);
    R(3) = R(1) + 32;
    R(4) = 0;
    BL(0x801C26F8u, hle_GXLoadTexObj);
    R(3) = R(1) + 32;
    R(4) = 1;
    BL(0x801C2704u, hle_GXLoadTexObj);
    R(3) = R(1) + 32;
    R(4) = 2;
    BL(0x801C2710u, hle_GXLoadTexObj);
    R(3) = R(1) + 32;
    R(4) = 3;
    BL(0x801C271Cu, hle_GXLoadTexObj);
    R(3) = R(1) + 32;
    R(4) = 4;
    BL(0x801C2728u, hle_GXLoadTexObj);
    R(3) = R(1) + 32;
    R(4) = 5;
    BL(0x801C2734u, hle_GXLoadTexObj);
    R(3) = R(1) + 32;
    R(4) = 6;
    BL(0x801C2740u, hle_GXLoadTexObj);
    R(3) = R(1) + 32;
    R(4) = 7;
    BL(0x801C274Cu, hle_GXLoadTexObj);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x801C2760u, hle_GXSetTevOrder);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(6) = 4;
    BL(0x801C2774u, hle_GXSetTevOrder);
    R(3) = 2;
    R(4) = 2;
    R(5) = 2;
    R(6) = 4;
    BL(0x801C2788u, hle_GXSetTevOrder);
    R(3) = 3;
    R(4) = 3;
    R(5) = 3;
    R(6) = 4;
    BL(0x801C279Cu, hle_GXSetTevOrder);
    R(3) = 4;
    R(4) = 4;
    R(5) = 4;
    R(6) = 4;
    BL(0x801C27B0u, hle_GXSetTevOrder);
    R(3) = 5;
    R(4) = 5;
    R(5) = 5;
    R(6) = 4;
    BL(0x801C27C4u, hle_GXSetTevOrder);
    R(3) = 6;
    R(4) = 6;
    R(5) = 6;
    R(6) = 4;
    BL(0x801C27D8u, hle_GXSetTevOrder);
    R(3) = 7;
    R(4) = 7;
    R(5) = 7;
    R(6) = 4;
    BL(0x801C27ECu, hle_GXSetTevOrder);
    R(3) = 8;
    R(4) = 255;
    R(5) = 255;
    R(6) = 255;
    BL(0x801C2800u, hle_GXSetTevOrder);
    R(3) = 9;
    R(4) = 255;
    R(5) = 255;
    R(6) = 255;
    BL(0x801C2814u, hle_GXSetTevOrder);
    R(3) = 10;
    R(4) = 255;
    R(5) = 255;
    R(6) = 255;
    BL(0x801C2828u, hle_GXSetTevOrder);
    R(3) = 11;
    R(4) = 255;
    R(5) = 255;
    R(6) = 255;
    BL(0x801C283Cu, hle_GXSetTevOrder);
    R(3) = 12;
    R(4) = 255;
    R(5) = 255;
    R(6) = 255;
    BL(0x801C2850u, hle_GXSetTevOrder);
    R(3) = 13;
    R(4) = 255;
    R(5) = 255;
    R(6) = 255;
    BL(0x801C2864u, hle_GXSetTevOrder);
    R(3) = 14;
    R(4) = 255;
    R(5) = 255;
    R(6) = 255;
    BL(0x801C2878u, hle_GXSetTevOrder);
    R(3) = 15;
    R(4) = 255;
    R(5) = 255;
    R(6) = 255;
    BL(0x801C288Cu, hle_GXSetTevOrder);
    R(3) = 1;
    BL(0x801C2894u, hle_GXSetNumTevStages);
    R(3) = 0;
    R(4) = 3;
    BL(0x801C28A0u, hle_GXSetTevOp);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x801C28B8u, hle_GXSetAlphaCompare);
    R(3) = 0;
    R(4) = 17;
    R(5) = 0;
    BL(0x801C28C8u, hle_fn_801C8700);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = 6;
        BL(0x801C28D8u, hle_GXSetTevKColorSel);
        R(3) = R(31);
        R(4) = 0;
        BL(0x801C28E4u, hle_GXSetTevKAlphaSel);
        R(3) = R(31);
        R(4) = 0;
        R(5) = 0;
        BL(0x801C28F4u, hle_GXSetTevSwapMode);
        NV_R(31, R(31) + 1);
        cr_cmp_u(ctx, 0, R(31), 0x10u);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x801C2918u, hle_GXSetTevSwapModeTable);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 3;
    BL(0x801C2930u, hle_GXSetTevSwapModeTable);
    R(3) = 2;
    R(4) = 1;
    R(5) = 1;
    R(6) = 1;
    R(7) = 3;
    BL(0x801C2948u, hle_GXSetTevSwapModeTable);
    R(3) = 3;
    R(4) = 2;
    R(5) = 2;
    R(6) = 2;
    R(7) = 3;
    BL(0x801C2960u, hle_GXSetTevSwapModeTable);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x801C296Cu, hle_GXSetTevDirect);
        NV_R(31, R(31) + 1);
        cr_cmp_u(ctx, 0, R(31), 0x10u);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
    BL(0x801C2980u, hle_GXSetNumIndStages);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C2990u, hle_fn_801C7F40);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C29A0u, hle_fn_801C7F40);
    R(3) = 2;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C29B0u, hle_fn_801C7F40);
    R(3) = 3;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C29C0u, hle_fn_801C7F40);
    LFS(2, F_1_E19C);
    R(4) = R(1) + 8;
    gm_set_u32(R(1) + 8, R(30));
    R(3) = 0;
    FMR(4, 2);
    LFS(1, F_0_E190);
    LFS(3, F_0_1);
    BL(0x801C29E0u, hle_GXSetFog);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x801C29F0u, hle_GXSetFogRangeAdj);
    R(3) = 0;
    R(4) = 4;
    R(5) = 5;
    R(6) = 0;
    BL(0x801C2A04u, hle_GXSetBlendMode);
    R(3) = 1;
    BL(0x801C2A0Cu, hle_GXSetColorUpdate);
    R(3) = 1;
    BL(0x801C2A14u, hle_GXSetAlphaUpdate);
    R(3) = 1;
    R(4) = 3;
    R(5) = 1;
    BL(0x801C2A24u, hle_GXSetZMode);
    R(3) = 1;
    BL(0x801C2A2Cu, hle_GXSetZCompLoc);
    R(3) = 1;
    BL(0x801C2A34u, hle_GXSetDither);
    R(3) = 0;
    R(4) = 0;
    BL(0x801C2A40u, hle_GXSetDstAlpha);
    R(3) = 0;
    R(4) = 0;
    BL(0x801C2A4Cu, hle_fn_801C8EE0);
    R(3) = 1;
    R(4) = 1;
    BL(0x801C2A58u, hle_fn_801C8FF0);
    R(0) = gm_u16(R(27) + 8);
    R(3) = gm_u16(R(27) + 16);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
    } else {
        R(4) = 1;
    }
    R(3) = gm_u8(R(27) + 24);
    BL(0x801C2A80u, hle_GXSetFieldMode);
    R(5) = gm_u16(R(27) + 4);
    R(3) = 0;
    R(6) = gm_u16(R(27) + 6);
    R(4) = 0;
    BL(0x801C2A94u, hle_fn_801C5920);
    R(3) = gm_u16(R(27) + 4);
    R(4) = gm_u16(R(27) + 6);
    BL(0x801C2AA0u, hle_GXSetDispCopyDst);
    R(3) = gm_u16(R(27) + 8);
    R(0) = gm_u16(R(27) + 6);
    gm_set_u32(R(1) + 116, R(3));
    { uint32_t ea_ = (uint32_t)(D_U2F); ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 124, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 112); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 120); ctx->f[0].u = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) - F(2));
    FS(1, F(1) / F(0));
    BL(0x801C2ACCu, hle_fn_801C5DF0);
    R(3) = 3;
    BL(0x801C2AD4u, hle_GXSetCopyClamp);
    R(3) = gm_u8(R(27) + 25);
    R(4) = R(27) + 26;
    R(6) = R(27) + 50;
    R(5) = 1;
    BL(0x801C2AE8u, hle_GXSetCopyFilter);
    R(3) = 0;
    BL(0x801C2AF0u, hle_GXSetDispCopyGamma);
    R(3) = 0;
    BL(0x801C2AF8u, hle_GXSetDispCopyFrame2Field);
    BL(0x801C2AFCu, hle_fn_801C63F0);
    R(3) = 1;
    BL(0x801C2B04u, hle_fn_801C5050);
    R(3) = 1;
    BL(0x801C2B0Cu, hle_GXPokeDither);
    R(3) = 0;
    BL(0x801C2B14u, hle_fn_801C5090);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 15;
    BL(0x801C2B28u, hle_GXPokeBlendMode);
    R(3) = 7;
    R(4) = 0;
    BL(0x801C2B34u, hle_GXPokeAlphaMode);
    R(3) = 1;
    BL(0x801C2B3Cu, hle_fn_801C4FB0);
    R(3) = 0;
    R(4) = 0;
    BL(0x801C2B48u, hle_GXPokeDstAlpha);
    R(3) = 1;
    R(4) = 7;
    R(5) = 1;
    BL(0x801C2B58u, hle_GXPokeZMode);
    R(3) = 35;
    R(4) = 22;
    BL(0x801C2B64u, hle_fn_801C9E20);
    BL(0x801C2B68u, hle_GXClearGPMetric);
    R(11) = R(1) + 160;
}

/* 0x801C2B80 fn_801C2B80 - __GXCPInterruptHandler(irq, context) (by use; __GXFifoInit installs it): high water - the GX thread suspended; low water - resumed; a break point - its callback
   called by: __GXFifoInit[hooked] */
static void gx_cp_interrupt(GM_CTX) {
    I2_FN(0x801C2B80u);
    NV_R(31, gm_u32(__GXDATA));
    NV_R(30, R(4));
    R(3) = gm_u32(__CPREG);
    R(0) = gm_u16(R(3) + 0);
    gm_set_u32(R(31) + 12, R(0));
    R(0) = gm_u32(R(31) + 8);
    R(0) = rotl32(R(0), 29) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 12);
        R(0) = rotl32(R(0), 31) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(GX_CURRENT_THREAD);
            BL(0x801C2BC8u, hle_OSResumeThread);
            R(0) = 0;
            gm_set_u32(GX_OVERFLOW_SUSPENDED, R(0));
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 16);
            R(0) = R(0) | 0x3u;
            gm_set_u32(R(3) + 16, R(0));
            R(3) = gm_u32(__CPREG);
            gm_set_u16(R(3) + 4, R(0));
            R(0) = gm_u32(R(31) + 8);
            R(0) = R(0) | 0x4u;
            R(0) = R(0) & 0xFFFFFFF7u;
            gm_set_u32(R(31) + 8, R(0));
            R(3) = gm_u32(__CPREG);
            gm_set_u16(R(3) + 2, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 8);
    R(0) = rotl32(R(0), 30) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 12);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(GX_OVERFLOW_COUNT);
            R(0) = 1;
            R(5) = gm_u32(__GXDATA);
            R(3) = R(3) + 1;
            gm_set_u32(GX_OVERFLOW_COUNT, R(3));
            R(3) = gm_u32(R(31) + 8);
            R(4) = R(3) & 0xFFFFFFFBu;
            R(4) = R(4) | 0x8u;
            gm_set_u32(R(31) + 8, R(4));
            R(3) = gm_u32(__CPREG);
            gm_set_u16(R(3) + 2, R(4));
            R(3) = gm_u32(R(5) + 16);
            R(3) = R(3) | 0x1u;
            R(4) = R(3) & 0xFFFFFFFDu;
            gm_set_u32(R(5) + 16, R(4));
            R(3) = gm_u32(__CPREG);
            gm_set_u16(R(3) + 4, R(4));
            gm_set_u32(GX_OVERFLOW_SUSPENDED, R(0));
            R(3) = gm_u32(GX_CURRENT_THREAD);
            BL(0x801C2C68u, hle_OSSuspendThread);
        }
    }
    R(3) = gm_u32(R(31) + 8);
    R(0) = rotl32(R(3), 27) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 12);
        R(0) = rotl32(R(0), 28) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0xFFFFFFDFu;
            gm_set_u32(R(31) + 8, R(0));
            R(3) = gm_u32(__CPREG);
            gm_set_u16(R(3) + 2, R(0));
            R(0) = gm_u32(GX_BREAKPT_CB);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(1) + 8;
                BL(0x801C2CA4u, hle_OSClearContext);
                R(3) = R(1) + 8;
                BL(0x801C2CACu, hle_OSSetCurrentContext);
                R(12) = gm_u32(GX_BREAKPT_CB);
                ctx->ctr = R(12);
                { ctx->lr = 0x801C2CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(1) + 8;
                BL(0x801C2CC0u, hle_OSClearContext);
                R(3) = R(30);
                BL(0x801C2CC8u, hle_OSSetCurrentContext);
            }
        }
    }
}

/* 0x801C2CE0 GXInitFifoBase - GXInitFifoBase(fifo, base, size): the record, the pointers at base, the water marks
   called by: GXInit */
static void gx_init_fifo_base(GM_CTX) {
    I2_FN(0x801C2CE0u);
    R(7) = R(4) + R(5);
    R(6) = R(5) - 16384;
    R(7) = R(7) - 4;
    R(0) = rotl32(R(5), 31) & 0x7FFFFFE0u;
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(7));
    gm_set_u32(R(3) + 8, R(5));
    gm_set_u32(R(3) + 28, R(31));
    gm_set_u32(R(3) + 12, R(6));
    gm_set_u32(R(3) + 16, R(0));
    BL(0x801C2D30u, hle_OSDisableInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    gm_set_u32(R(29) + 20, R(30));
    gm_set_u32(R(29) + 24, R(30));
    gm_set_u32(R(29) + 28, R(31));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(29) + 8);
        gm_set_u32(R(29) + 28, R(0));
    }
    BL(0x801C2D50u, hle_OSRestoreInterrupts);
}

/* 0x801C2D70 CPGPLinkCheck - CPGPLinkCheck (by use): whether the CPU and GP fifos are the same buffer
   called by: GXSetCPUFifo[hooked], GXSetGPFifo[hooked] */
static void cpgp_link_check(GM_CTX) {
    I2_FN(0x801C2D70u);
    R(7) = 0;
    R(0) = gm_u8(GX_CPU_FIFO_READY);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(GX_GP_FIFO_READY);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80390000u;
            R(3) = 0x80390000u;
            R(6) = gm_u32(GX_GP_FIFO);
            R(4) = gm_u32(GX_CPU_FIFO);
            cr_cmp_u(ctx, 0, R(4), R(6));
            if (CR_BIT(ctx, 2)) R(7) = 1;
            R(5) = GX_GP_FIFO;
            R(3) = GX_CPU_FIFO;
            R(0) = gm_u32(GX_GP_FIFO_4);
            R(5) = gm_u32(GX_CPU_FIFO_4);
            cr_cmp_u(ctx, 0, R(5), R(0));
            if (CR_BIT(ctx, 2)) R(7) = R(7) + 1;
            cr_cmp_u(ctx, 0, R(7), 0x2u);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(5) - R(6);
                CR0(ctx, R(3));
                R(6) = R(0) - R(4);
                R(0) = 0;
                int go1 = 0;
                if (!CR_BIT(ctx, 1)) {
                    go1 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                    if (CR_BIT(ctx, 1)) {
                        R(0) = 1;
                    } else {
                        go1 = 1;
                    }
                }
                if (go1) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 0)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                        if (CR_BIT(ctx, 0)) R(0) = 1;
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = D_80340E20;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x801C2E34u, hle_OSReport);
                    R(4) = 0x80390000u;
                    R(5) = GX_GP_FIFO;
                    R(4) = gm_u32(GX_GP_FIFO);
                    R(5) = gm_u32(R(5) + 4);
                    R(3) = D_80340E38;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x801C2E54u, hle_OSReport);
                }
                R(3) = 0;
            } else {
                R(3) = 1;
            }
            return;
        }
    }
    R(3) = 0;
}

/* 0x801C33E0 fn_801C33E0 - __GXIsGPFifoReady (by use)
   called by: fn_801C4B70[hooked], fn_801C4CE0 */
static void gx_is_gp_fifo_ready(GM_CTX) {
    R(3) = gm_u8(GX_GP_FIFO_READY);
}

/* 0x801C3440 fn_801C3440 - GXGetCPUFifo(fifo) (by use): the CPU fifo's record copied out (its write pointer saved first); 0 when there is none
   called by: hle_fn_801C9470, fn_801C9530 */
static void gx_get_cpu_fifo(GM_CTX) {
    I2_FN(0x801C3440u);
    NV_R(31, R(3));
    R(0) = gm_u8(GX_CPU_FIFO_READY);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x801C346Cu, hle_fn_801C32E0);
        R(5) = 0x80390000u;
        { uint32_t ea_ = GX_CPU_FIFO; R(4) = ld32(base, ea_); R(5) = ea_; }
        R(3) = 1;
        R(0) = gm_u32(GX_CPU_FIFO_4);
        gm_set_u32(R(31) + 4, R(0));
        gm_set_u32(R(31) + 0, R(4));
        R(4) = gm_u32(GX_CPU_FIFO_8);
        R(0) = gm_u32(GX_CPU_FIFO_C);
        gm_set_u32(R(31) + 12, R(0));
        gm_set_u32(R(31) + 8, R(4));
        R(4) = gm_u32(GX_CPU_FIFO_10);
        R(0) = gm_u32(GX_CPU_FIFO_14);
        gm_set_u32(R(31) + 20, R(0));
        gm_set_u32(R(31) + 16, R(4));
        R(4) = gm_u32(GX_CPU_FIFO_18);
        R(0) = gm_u32(GX_CPU_FIFO_1C);
        gm_set_u32(R(31) + 28, R(0));
        gm_set_u32(R(31) + 24, R(4));
        R(0) = gm_u32(GX_CPU_FIFO_20);
        gm_set_u32(R(31) + 32, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x801C34D0 fn_801C34D0 - GXGetFifoCount(fifo) (by use)
   called by: fn_801C9530 */
static void gx_get_fifo_count(GM_CTX) {
    R(3) = gm_u32(R(3) + 28);
}

/* 0x801C34E0 fn_801C34E0 - GXGetFifoWrap(fifo) (by use)
   called by: fn_801C9530 */
static void gx_get_fifo_wrap(GM_CTX) {
    R(3) = gm_u8(R(3) + 32);
}

/* 0x801C34F0 fn_801C34F0 - GXSetBreakPtCallback(cb) (by use): with interrupts off; returns the old one
   called by: fn_801C1B10 */
static void gx_set_breakpt_cb(GM_CTX) {
    I2_FN(0x801C34F0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(GX_BREAKPT_CB));
    BL(0x801C3510u, hle_OSDisableInterrupts);
    gm_set_u32(GX_BREAKPT_CB, R(30));
    BL(0x801C3518u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801C35C0 fn_801C35C0 - __GXCleanGPFifo (by use): the GP's fifo emptied and its pointers reset (GXAbortFrame)
   called by: fn_801C4CE0 */
static void gx_clean_gp_fifo(GM_CTX) {
    I2_FN(0x801C35C0u);
    R(0) = gm_u8(GX_GP_FIFO_READY);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x801C35ECu, hle_OSDisableInterrupts);
        NV_R(29, gm_u32(__GXDATA));
        NV_R(28, R(3));
        NV_R(31, 0);
        R(0) = gm_u32(R(29) + 8);
        NV_R(30, GX_GP_FIFO);
        R(0) = R(0) & 0xFFFFFFFEu;
        gm_set_u32(R(29) + 8, R(0));
        R(3) = gm_u32(__CPREG);
        gm_set_u16(R(3) + 2, R(0));
        R(0) = gm_u32(R(29) + 8);
        R(0) = R(0) & 0xFFFFFFF3u;
        gm_set_u32(R(29) + 8, R(0));
        R(3) = gm_u32(__CPREG);
        gm_set_u16(R(3) + 2, R(0));
        R(0) = gm_u32(GX_GP_FIFO_18);
        gm_set_u32(GX_GP_FIFO_14, R(0));
        R(3) = gm_u32(__CPREG);
        gm_set_u32(GX_GP_FIFO_1C, R(31));
        gm_set_u16(R(3) + 48, R(31));
        R(3) = gm_u32(__CPREG);
        R(0) = gm_u32(GX_GP_FIFO_18);
        gm_set_u16(R(3) + 52, R(0));
        R(3) = gm_u32(__CPREG);
        R(0) = gm_u32(GX_GP_FIFO_14);
        gm_set_u16(R(3) + 56, R(0));
        R(0) = gm_u32(GX_GP_FIFO_1C);
        R(3) = gm_u32(__CPREG);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFu) != 0; R(0) = (uint32_t)(v_ >> 16); }
        gm_set_u16(R(3) + 50, R(0));
        R(0) = gm_u32(GX_GP_FIFO_18);
        R(3) = gm_u32(__CPREG);
        R(0) = rotl32(R(0), 16) & 0x3FFFu;
        gm_set_u16(R(3) + 54, R(0));
        R(0) = gm_u32(GX_GP_FIFO_14);
        R(3) = gm_u32(__CPREG);
        R(0) = rotl32(R(0), 16) & 0x3FFFu;
        gm_set_u16(R(3) + 58, R(0));
        BL(0x801C3688u, hle_PPCSync);
        R(0) = gm_u8(D_8042A8D0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(GX_GP_FIFO_18);
            R(5) = GX_CPU_FIFO;
            R(3) = gm_u32(GX_GP_FIFO_14);
            R(0) = gm_u32(GX_GP_FIFO_1C);
            NV_R(31, (rotl32(R(4), 0) & 0x1FFFFFE0u) | (R(31) & ~0x1FFFFFE0u));
            gm_set_u32(GX_CPU_FIFO_14, R(3));
            R(3) = gm_u32(__PIREG);
            gm_set_u32(GX_CPU_FIFO_18, R(4));
            gm_set_u32(GX_CPU_FIFO_1C, R(0));
            gm_set_u32(R(3) + 20, R(31));
            R(0) = gm_u32(R(29) + 8);
            R(0) = R(0) | 0x4u;
            R(0) = R(0) & 0xFFFFFFF7u;
            gm_set_u32(R(29) + 8, R(0));
            R(3) = gm_u32(__CPREG);
            gm_set_u16(R(3) + 2, R(0));
            R(0) = gm_u32(R(29) + 8);
            R(0) = R(0) | 0x10u;
            gm_set_u32(R(29) + 8, R(0));
            R(3) = gm_u32(__CPREG);
            gm_set_u16(R(3) + 2, R(0));
        }
        R(4) = gm_u32(R(29) + 8);
        R(0) = 0;
        R(6) = gm_u32(__GXDATA);
        R(3) = R(28);
        R(4) = R(4) & 0xFFFFFFFDu;
        R(5) = R(4) & 0xFFFFFFDFu;
        gm_set_u32(R(29) + 8, R(5));
        R(4) = gm_u32(__CPREG);
        gm_set_u16(R(4) + 2, R(5));
        gm_set_u32(D_8042A8C0, R(0));
        R(0) = gm_u32(R(6) + 16);
        R(0) = R(0) | 0x3u;
        gm_set_u32(R(6) + 16, R(0));
        R(4) = gm_u32(__CPREG);
        gm_set_u16(R(4) + 4, R(0));
        R(0) = gm_u32(R(29) + 8);
        R(0) = R(0) | 0x1u;
        gm_set_u32(R(29) + 8, R(0));
        R(4) = gm_u32(__CPREG);
        gm_set_u16(R(4) + 2, R(0));
        BL(0x801C3740u, hle_OSRestoreInterrupts);
    }
}

/* 0x801C3760 GXSetCurrentGXThread - GXSetCurrentGXThread: the thread that may write the fifo; returns the old one
   called by: fn_80108C60 */
static void gx_set_current_thread(GM_CTX) {
    I2_FN(0x801C3760u);
    BL(0x801C3778u, hle_OSDisableInterrupts);
    NV_R(30, gm_u32(GX_CURRENT_THREAD));
    NV_R(31, R(3));
    BL(0x801C3784u, hle_OSGetCurrentThread);
    gm_set_u32(GX_CURRENT_THREAD, R(3));
    R(3) = R(31);
    BL(0x801C3790u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801C37B0 fn_801C37B0 - GXGetCurrentGXThread (by use)
   called by: fn_80108C60, gm_d_boot.c */
static void gx_get_current_thread(GM_CTX) {
    R(3) = gm_u32(GX_CURRENT_THREAD);
}


/* ================================================================== GX: vertex descriptors and formats, texture coordinate generation */

/* 0x801C37C0 GXSetVtxDesc - GXSetVtxDesc(attr, type)
   called by: fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AB50, ... (61 in all) */
static void gx_set_vtx_desc(GM_CTX) {
    cr_cmp_u(ctx, 0, R(3), 0x19u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(5) = JUMPTABLE_80340E50;
        R(5) = gm_u32(R(5) + R(0));
        ctx->ctr = R(5);
        switch (ctx->ctr) {
        case 0x801C37E0u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 0) & 0x1u) | (R(0) & ~0x1u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C37F4u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 1) & 0x2u) | (R(0) & ~0x2u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C3808u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 2) & 0x4u) | (R(0) & ~0x4u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C381Cu: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 3) & 0x8u) | (R(0) & ~0x8u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C3830u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 4) & 0x10u) | (R(0) & ~0x10u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C3844u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 5) & 0x20u) | (R(0) & ~0x20u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C3858u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 6) & 0x40u) | (R(0) & ~0x40u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C386Cu: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 7) & 0x80u) | (R(0) & ~0x80u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C3880u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 8) & 0x100u) | (R(0) & ~0x100u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C3894u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 9) & 0x600u) | (R(0) & ~0x600u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C38A8u: {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(__GXDATA);
                R(0) = 0;
                gm_set_u8(R(3) + 1316, R(0));
            } else {
                R(5) = gm_u32(__GXDATA);
                R(3) = 1;
                R(0) = 0;
                gm_set_u8(R(5) + 1316, R(3));
                gm_set_u8(R(5) + 1317, R(0));
                gm_set_u32(R(5) + 1312, R(4));
            }
            break;
        }
        case 0x801C38DCu: {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(__GXDATA);
                R(0) = 0;
                gm_set_u8(R(3) + 1317, R(0));
            } else {
                R(5) = gm_u32(__GXDATA);
                R(3) = 1;
                R(0) = 0;
                gm_set_u8(R(5) + 1317, R(3));
                gm_set_u8(R(5) + 1316, R(0));
                gm_set_u32(R(5) + 1312, R(4));
            }
            break;
        }
        case 0x801C3910u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 13) & 0x6000u) | (R(0) & ~0x6000u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C3924u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = (rotl32(R(4), 15) & 0x18000u) | (R(0) & ~0x18000u);
            gm_set_u32(R(3) + 20, R(0));
            break;
        }
        case 0x801C3938u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = (rotl32(R(4), 0) & 0x3u) | (R(0) & ~0x3u);
            gm_set_u32(R(3) + 24, R(0));
            break;
        }
        case 0x801C394Cu: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = (rotl32(R(4), 2) & 0xCu) | (R(0) & ~0xCu);
            gm_set_u32(R(3) + 24, R(0));
            break;
        }
        case 0x801C3960u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = (rotl32(R(4), 4) & 0x30u) | (R(0) & ~0x30u);
            gm_set_u32(R(3) + 24, R(0));
            break;
        }
        case 0x801C3974u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = (rotl32(R(4), 6) & 0xC0u) | (R(0) & ~0xC0u);
            gm_set_u32(R(3) + 24, R(0));
            break;
        }
        case 0x801C3988u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = (rotl32(R(4), 8) & 0x300u) | (R(0) & ~0x300u);
            gm_set_u32(R(3) + 24, R(0));
            break;
        }
        case 0x801C399Cu: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = (rotl32(R(4), 10) & 0xC00u) | (R(0) & ~0xC00u);
            gm_set_u32(R(3) + 24, R(0));
            break;
        }
        case 0x801C39B0u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = (rotl32(R(4), 12) & 0x3000u) | (R(0) & ~0x3000u);
            gm_set_u32(R(3) + 24, R(0));
            break;
        }
        case 0x801C39C4u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = (rotl32(R(4), 14) & 0xC000u) | (R(0) & ~0xC000u);
            gm_set_u32(R(3) + 24, R(0));
            break;
        }
        case 0x801C39D4u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(4) = gm_u32(__GXDATA);
    R(0) = gm_u8(R(4) + 1316);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 1317);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(4) + 20);
            R(0) = R(0) & 0xFFFFE7FFu;
            gm_set_u32(R(4) + 20, R(0));
            R(0) = gm_u32(R(4) + 1532);
            R(0) = R(0) | 0x8u;
            gm_set_u32(R(4) + 1532, R(0));
            return;
        }
    }
    R(5) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(5) + 1312);
    R(3) = gm_u32(R(5) + 20);
    R(3) = (rotl32(R(0), 11) & 0x1800u) | (R(3) & ~0x1800u);
    gm_set_u32(R(5) + 20, R(3));
    R(0) = gm_u32(R(4) + 1532);
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(4) + 1532, R(0));
}

/* 0x801C3A30 fn_801C3A30 - GXSetVtxDescv(list) (by use): GXSetVtxDesc for each until GX_VA_NULL
   called by: fn_80014480, fn_801C90A0 */
static void gx_set_vtx_descv(GM_CTX) {
    R(5) = gm_u32(__GXDATA);
    R(7) = 0;
    R(8) = 1;
    R(4) = 0x80340000u;
    for (;;) {
        R(0) = gm_u32(R(3) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(6) = gm_u32(R(3) + 0);
        R(0) = gm_u32(R(3) + 4);
        cr_cmp_u(ctx, 0, R(6), 0x19u);
        if (!CR_BIT(ctx, 1)) {
            R(9) = JUMPTABLE_80340EB8;
            R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
            R(9) = gm_u32(R(9) + R(6));
            ctx->ctr = R(9);
            switch (ctx->ctr) {
            case 0x801C3A6Cu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 0) & 0x1u) | (R(6) & ~0x1u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3A7Cu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 1) & 0x2u) | (R(6) & ~0x2u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3A8Cu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 2) & 0x4u) | (R(6) & ~0x4u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3A9Cu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 3) & 0x8u) | (R(6) & ~0x8u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3AACu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 4) & 0x10u) | (R(6) & ~0x10u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3ABCu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 5) & 0x20u) | (R(6) & ~0x20u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3ACCu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 6) & 0x40u) | (R(6) & ~0x40u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3ADCu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 7) & 0x80u) | (R(6) & ~0x80u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3AECu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 8) & 0x100u) | (R(6) & ~0x100u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3AFCu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 9) & 0x600u) | (R(6) & ~0x600u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3B0Cu: {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    gm_set_u8(R(5) + 1316, R(7));
                } else {
                    gm_set_u8(R(5) + 1316, R(8));
                    gm_set_u8(R(5) + 1317, R(7));
                    gm_set_u32(R(5) + 1312, R(0));
                }
                break;
            }
            case 0x801C3B2Cu: {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    gm_set_u8(R(5) + 1317, R(7));
                } else {
                    gm_set_u8(R(5) + 1317, R(8));
                    gm_set_u8(R(5) + 1316, R(7));
                    gm_set_u32(R(5) + 1312, R(0));
                }
                break;
            }
            case 0x801C3B4Cu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 13) & 0x6000u) | (R(6) & ~0x6000u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3B5Cu: {
                R(6) = gm_u32(R(5) + 20);
                R(6) = (rotl32(R(0), 15) & 0x18000u) | (R(6) & ~0x18000u);
                gm_set_u32(R(5) + 20, R(6));
                break;
            }
            case 0x801C3B6Cu: {
                R(6) = gm_u32(R(5) + 24);
                R(6) = (rotl32(R(0), 0) & 0x3u) | (R(6) & ~0x3u);
                gm_set_u32(R(5) + 24, R(6));
                break;
            }
            case 0x801C3B7Cu: {
                R(6) = gm_u32(R(5) + 24);
                R(6) = (rotl32(R(0), 2) & 0xCu) | (R(6) & ~0xCu);
                gm_set_u32(R(5) + 24, R(6));
                break;
            }
            case 0x801C3B8Cu: {
                R(6) = gm_u32(R(5) + 24);
                R(6) = (rotl32(R(0), 4) & 0x30u) | (R(6) & ~0x30u);
                gm_set_u32(R(5) + 24, R(6));
                break;
            }
            case 0x801C3B9Cu: {
                R(6) = gm_u32(R(5) + 24);
                R(6) = (rotl32(R(0), 6) & 0xC0u) | (R(6) & ~0xC0u);
                gm_set_u32(R(5) + 24, R(6));
                break;
            }
            case 0x801C3BACu: {
                R(6) = gm_u32(R(5) + 24);
                R(6) = (rotl32(R(0), 8) & 0x300u) | (R(6) & ~0x300u);
                gm_set_u32(R(5) + 24, R(6));
                break;
            }
            case 0x801C3BBCu: {
                R(6) = gm_u32(R(5) + 24);
                R(6) = (rotl32(R(0), 10) & 0xC00u) | (R(6) & ~0xC00u);
                gm_set_u32(R(5) + 24, R(6));
                break;
            }
            case 0x801C3BCCu: {
                R(6) = gm_u32(R(5) + 24);
                R(6) = (rotl32(R(0), 12) & 0x3000u) | (R(6) & ~0x3000u);
                gm_set_u32(R(5) + 24, R(6));
                break;
            }
            case 0x801C3BDCu: {
                R(6) = gm_u32(R(5) + 24);
                R(6) = (rotl32(R(0), 14) & 0xC000u) | (R(6) & ~0xC000u);
                gm_set_u32(R(5) + 24, R(6));
                break;
            }
            case 0x801C3BE8u: {
                break;
            }
            default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
            }
        }
        R(3) = R(3) + 8;
    }
    R(0) = gm_u8(R(5) + 1316);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(5) + 1317);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(5) + 20);
            R(0) = R(0) & 0xFFFFE7FFu;
            gm_set_u32(R(5) + 20, R(0));
            R(0) = gm_u32(R(5) + 1532);
            R(0) = R(0) | 0x8u;
            gm_set_u32(R(5) + 1532, R(0));
            return;
        }
    }
    R(0) = gm_u32(R(5) + 1312);
    R(3) = gm_u32(R(5) + 20);
    R(3) = (rotl32(R(0), 11) & 0x1800u) | (R(3) & ~0x1800u);
    gm_set_u32(R(5) + 20, R(3));
    R(0) = gm_u32(R(5) + 1532);
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(5) + 1532, R(0));
}

/* 0x801C3C40 fn_801C3C40 - __GXSetVCD (by use): the vertex descriptor (VCD lo / hi) to the CP, and the XF's input counts when they changed
   called by: fn_801C52F0 */
static void gx_set_vcd(GM_CTX) {
    R(5) = 0xCC010000u;
    R(6) = 8;
    gm_set_u8(R(5) - 32768, R(6));
    R(4) = 80;
    R(3) = gm_u32(__GXDATA);
    R(0) = 96;
    gm_set_u8(R(5) - 32768, R(4));
    R(4) = gm_u32(R(3) + 20);
    gm_set_u32(R(5) - 32768, R(4));
    gm_set_u8(R(5) - 32768, R(6));
    gm_set_u8(R(5) - 32768, R(0));
    R(0) = gm_u32(R(3) + 24);
    gm_set_u32(R(5) - 32768, R(0));
    R(0) = gm_u8(R(3) + 1317);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(3) + 1316);
        R(0) = (uint32_t)-(int32_t)R(4);
        R(0) = R(0) |R(4);
        R(8) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(8) = 2;
    }
    R(0) = gm_u32(R(3) + 20);
    R(6) = 0xCC010000u;
    R(5) = gm_u32(R(3) + 24);
    R(4) = 16;
    R(7) = rotl32(R(0), 19) & 0xFu;
    R(0) = 4104;
    R(7) = cntlzw(R(7));
    R(5) = R(5) & 0xFFFFu;
    gm_set_u8(R(6) - 32768, R(4));
    { uint32_t a_ = R(7); R(7) = 0x21u - a_; ctx->xer_ca = 0x21u >= a_; }
    R(5) = cntlzw(R(5));
    R(4) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    { uint32_t a_ = R(5); R(5) = 0x21u - a_; ctx->xer_ca = 0x21u >= a_; }
    gm_set_u32(R(6) - 32768, R(0));
    R(7) = rotl32(R(7), 31) & 0x7FFFFFFFu;
    R(0) = 1;
    R(5) = rotl32(R(5), 3) & 0xFFFFFFF0u;
    R(5) = R(5) |R(7);
    R(4) = R(5) |R(4);
    gm_set_u32(R(6) - 32768, R(4));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C3CF0 __GXCalculateVLim - __GXCalculateVLim: the vertex size the GP must have room for (the CP's VLIM)
   called by: fn_801C52F0 */
static void gx_calculate_vlim(GM_CTX) {
    GM_FN(0x801C3CF0u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(3) = gm_u32(__GXDATA);
    R(0) = gm_u16(R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(9) = gm_u32(R(3) + 20);
        R(7) = D_804295B8;
        R(5) = gm_u32(R(3) + 28);
        R(0) = R(9) & 0x1u;
        R(4) = rotl32(R(9), 31) & 0x1u;
        R(0) = R(0) + R(4);
        R(8) = rotl32(R(5), 23) & 0x1u;
        R(4) = rotl32(R(9), 30) & 0x1u;
        R(5) = rotl32(R(9), 21) & 0x3u;
        R(0) = R(0) + R(4);
        cr_cmp_s(ctx, 0, (int32_t)R(8), 1);
        R(4) = rotl32(R(9), 29) & 0x1u;
        R(6) = rotl32(R(9), 26) & 0x1u;
        R(0) = R(0) + R(4);
        R(8) = rotl32(R(9), 24) & 0x1u;
        R(4) = rotl32(R(9), 28) & 0x1u;
        NV_R(31, gm_u32(R(3) + 24));
        R(0) = R(0) + R(4);
        R(5) = gm_u8(R(7) + R(5));
        R(4) = rotl32(R(9), 27) & 0x1u;
        R(0) = R(0) + R(4);
        R(0) = R(0) + R(6);
        R(6) = rotl32(R(9), 25) & 0x1u;
        R(0) = R(0) + R(6);
        R(4) = rotl32(R(9), 23) & 0x3u;
        R(6) = gm_u8(R(7) + R(4));
        R(0) = R(0) + R(8);
        R(4) = 1;
        R(0) = R(0) + R(6);
        if (CR_BIT(ctx, 2)) R(4) = 3;
        R(8) = (int32_t)R(5) * (int32_t)R(4);
        R(7) = D_804295B0;
        R(4) = rotl32(R(9), 19) & 0x3u;
        R(5) = rotl32(R(9), 17) & 0x3u;
        R(6) = gm_u8(R(7) + R(4));
        R(5) = gm_u8(R(7) + R(5));
        R(0) = R(0) + R(8);
        R(12) = D_804295B4;
        R(0) = R(0) + R(6);
        R(4) = R(31) & 0x3u;
        R(10) = rotl32(R(31), 30) & 0x3u;
        R(11) = gm_u8(R(12) + R(4));
        R(0) = R(0) + R(5);
        R(9) = rotl32(R(31), 28) & 0x3u;
        R(8) = rotl32(R(31), 26) & 0x3u;
        R(7) = rotl32(R(31), 24) & 0x3u;
        R(6) = rotl32(R(31), 22) & 0x3u;
        R(5) = rotl32(R(31), 20) & 0x3u;
        R(4) = rotl32(R(31), 18) & 0x3u;
        R(10) = gm_u8(R(12) + R(10));
        R(0) = R(0) + R(11);
        R(9) = gm_u8(R(12) + R(9));
        R(0) = R(0) + R(10);
        R(8) = gm_u8(R(12) + R(8));
        R(0) = R(0) + R(9);
        R(7) = gm_u8(R(12) + R(7));
        R(0) = R(0) + R(8);
        R(6) = gm_u8(R(12) + R(6));
        R(0) = R(0) + R(7);
        R(5) = gm_u8(R(12) + R(5));
        R(0) = R(0) + R(6);
        R(4) = gm_u8(R(12) + R(4));
        R(0) = R(0) + R(5);
        R(0) = R(0) + R(4);
        gm_set_u16(R(3) + 6, R(0));
    }
}

/* 0x801C3E20 fn_801C3E20 - GXGetVtxDesc(attr, *type) (by use)
   called by: hle_fn_801C3FE0, hle_fn_801C90A0, fn_8029BAB0 */
static void gx_get_vtx_desc(GM_CTX) {
    cr_cmp_u(ctx, 0, R(3), 0x19u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(5) = JUMPTABLE_80340F20;
        R(5) = gm_u32(R(5) + R(0));
        ctx->ctr = R(5);
        switch (ctx->ctr) {
        case 0x801C3E40u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = R(0) & 0x1u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3E50u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 31) & 0x1u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3E60u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 30) & 0x1u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3E70u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 29) & 0x1u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3E80u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 28) & 0x1u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3E90u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 27) & 0x1u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3EA0u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 26) & 0x1u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3EB0u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 25) & 0x1u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3EC0u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 24) & 0x1u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3ED0u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 23) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3EE0u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u8(R(3) + 1316);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
            } else {
                R(0) = gm_u32(R(3) + 20);
                R(0) = rotl32(R(0), 21) & 0x3u;
            }
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3F04u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u8(R(3) + 1317);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
            } else {
                R(0) = gm_u32(R(3) + 20);
                R(0) = rotl32(R(0), 21) & 0x3u;
            }
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3F28u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 19) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3F38u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 20);
            R(0) = rotl32(R(0), 17) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3F48u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = R(0) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3F58u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = rotl32(R(0), 30) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3F68u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = rotl32(R(0), 28) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3F78u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = rotl32(R(0), 26) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3F88u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = rotl32(R(0), 24) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3F98u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = rotl32(R(0), 22) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3FA8u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = rotl32(R(0), 20) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3FB8u: {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 24);
            R(0) = rotl32(R(0), 18) & 0x3u;
            gm_set_u32(R(4) + 0, R(0));
            return;
        }
        case 0x801C3FC8u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x801C3FE0 fn_801C3FE0 - GXGetVtxDescv(list) (by use): every attribute's type, then GX_VA_NULL
   called by: fn_80014380, fn_801C90A0 */
static void gx_get_vtx_descv(GM_CTX) {
    I2_FN(0x801C3FE0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(4) = R(29) + R(31);
        gm_set_u32(R(29) + R(31), R(30));
        R(3) = R(30);
        R(4) = R(4) + 4;
        BL(0x801C4018u, hle_fn_801C3E20);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 20);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(3) = rotl32(R(30), 3) & 0xFFFFFFF8u;
    R(0) = 25;
    R(4) = R(29) + R(3);
    gm_set_u32(R(4) + 0, R(0));
    R(3) = 25;
    R(4) = R(4) + 4;
    BL(0x801C4044u, hle_fn_801C3E20);
    NV_R(30, R(30) + 1);
    R(3) = 255;
    R(0) = rotl32(R(30), 3) & 0xFFFFFFF8u;
    gm_set_u32(R(29) + R(0), R(3));
}

/* 0x801C4070 GXClearVtxDesc - GXClearVtxDesc: every attribute off but the position
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (61 in all) */
static void gx_clear_vtx_desc(GM_CTX) {
    R(5) = gm_u32(__GXDATA);
    R(0) = 1;
    R(3) = 0;
    R(4) = 0;
    R(3) = (rotl32(R(0), 9) & 0x600u) | (R(3) & ~0x600u);
    gm_set_u32(R(5) + 20, R(3));
    gm_set_u32(R(5) + 24, R(4));
    gm_set_u8(R(5) + 1316, R(4));
    gm_set_u8(R(5) + 1317, R(4));
    R(0) = gm_u32(R(5) + 1532);
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(5) + 1532, R(0));
}

/* 0x801C40B0 GXSetVtxAttrFmt - GXSetVtxAttrFmt(fmt, attr, cnt, type, frac)
   called by: fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AB50, ... (62 in all) */
static void gx_set_vtx_attr_fmt(GM_CTX) {
    R(0) = R(4) - 9;
    R(8) = gm_u32(__GXDATA);
    cr_cmp_u(ctx, 0, R(0), 0x10u);
    R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(8) = R(8) + R(4);
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = JUMPTABLE_80340F88;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x801C40E0u: {
            R(0) = gm_u32(R(8) + 28);
            R(0) = (rotl32(R(5), 0) & 0x1u) | (R(0) & ~0x1u);
            R(0) = (rotl32(R(6), 1) & 0xEu) | (R(0) & ~0xEu);
            R(0) = (rotl32(R(7), 4) & 0x1F0u) | (R(0) & ~0x1F0u);
            gm_set_u32(R(8) + 28, R(0));
            break;
        }
        case 0x801C40F8u: {
            R(0) = gm_u32(R(8) + 28);
            cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
            R(0) = (rotl32(R(6), 10) & 0x1C00u) | (R(0) & ~0x1C00u);
            gm_set_u32(R(8) + 28, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(8) + 28);
                R(0) = (rotl32(R(5), 9) & 0x200u) | (R(0) & ~0x200u);
                R(0) = R(0) & 0x7FFFFFFFu;
                gm_set_u32(R(8) + 28, R(0));
            } else {
                R(0) = gm_u32(R(8) + 28);
                R(0) = R(0) | 0x200u;
                R(0) = R(0) | 0x80000000u;
                gm_set_u32(R(8) + 28, R(0));
            }
            break;
        }
        case 0x801C4134u: {
            R(0) = gm_u32(R(8) + 28);
            R(0) = (rotl32(R(5), 13) & 0x2000u) | (R(0) & ~0x2000u);
            R(0) = (rotl32(R(6), 14) & 0x1C000u) | (R(0) & ~0x1C000u);
            gm_set_u32(R(8) + 28, R(0));
            break;
        }
        case 0x801C4148u: {
            R(0) = gm_u32(R(8) + 28);
            R(0) = (rotl32(R(5), 17) & 0x20000u) | (R(0) & ~0x20000u);
            R(0) = (rotl32(R(6), 18) & 0x1C0000u) | (R(0) & ~0x1C0000u);
            gm_set_u32(R(8) + 28, R(0));
            break;
        }
        case 0x801C415Cu: {
            R(0) = gm_u32(R(8) + 28);
            R(0) = (rotl32(R(5), 21) & 0x200000u) | (R(0) & ~0x200000u);
            R(0) = (rotl32(R(6), 22) & 0x1C00000u) | (R(0) & ~0x1C00000u);
            R(0) = (rotl32(R(7), 25) & 0x3E000000u) | (R(0) & ~0x3E000000u);
            gm_set_u32(R(8) + 28, R(0));
            break;
        }
        case 0x801C4174u: {
            R(0) = gm_u32(R(8) + 60);
            R(0) = (rotl32(R(5), 0) & 0x1u) | (R(0) & ~0x1u);
            R(0) = (rotl32(R(6), 1) & 0xEu) | (R(0) & ~0xEu);
            R(0) = (rotl32(R(7), 4) & 0x1F0u) | (R(0) & ~0x1F0u);
            gm_set_u32(R(8) + 60, R(0));
            break;
        }
        case 0x801C418Cu: {
            R(0) = gm_u32(R(8) + 60);
            R(0) = (rotl32(R(5), 9) & 0x200u) | (R(0) & ~0x200u);
            R(0) = (rotl32(R(6), 10) & 0x1C00u) | (R(0) & ~0x1C00u);
            R(0) = (rotl32(R(7), 13) & 0x3E000u) | (R(0) & ~0x3E000u);
            gm_set_u32(R(8) + 60, R(0));
            break;
        }
        case 0x801C41A4u: {
            R(0) = gm_u32(R(8) + 60);
            R(0) = (rotl32(R(5), 18) & 0x40000u) | (R(0) & ~0x40000u);
            R(0) = (rotl32(R(6), 19) & 0x380000u) | (R(0) & ~0x380000u);
            R(0) = (rotl32(R(7), 22) & 0x7C00000u) | (R(0) & ~0x7C00000u);
            gm_set_u32(R(8) + 60, R(0));
            break;
        }
        case 0x801C41BCu: {
            R(0) = gm_u32(R(8) + 60);
            R(0) = (rotl32(R(5), 27) & 0x8000000u) | (R(0) & ~0x8000000u);
            R(0) = (rotl32(R(6), 28) & 0x70000000u) | (R(0) & ~0x70000000u);
            gm_set_u32(R(8) + 60, R(0));
            R(0) = gm_u32(R(8) + 92);
            R(0) = (rotl32(R(7), 0) & 0x1Fu) | (R(0) & ~0x1Fu);
            gm_set_u32(R(8) + 92, R(0));
            break;
        }
        case 0x801C41DCu: {
            R(0) = gm_u32(R(8) + 92);
            R(0) = (rotl32(R(5), 5) & 0x20u) | (R(0) & ~0x20u);
            R(0) = (rotl32(R(6), 6) & 0x1C0u) | (R(0) & ~0x1C0u);
            R(0) = (rotl32(R(7), 9) & 0x3E00u) | (R(0) & ~0x3E00u);
            gm_set_u32(R(8) + 92, R(0));
            break;
        }
        case 0x801C41F4u: {
            R(0) = gm_u32(R(8) + 92);
            R(0) = (rotl32(R(5), 14) & 0x4000u) | (R(0) & ~0x4000u);
            R(0) = (rotl32(R(6), 15) & 0x38000u) | (R(0) & ~0x38000u);
            R(0) = (rotl32(R(7), 18) & 0x7C0000u) | (R(0) & ~0x7C0000u);
            gm_set_u32(R(8) + 92, R(0));
            break;
        }
        case 0x801C420Cu: {
            R(0) = gm_u32(R(8) + 92);
            R(0) = (rotl32(R(5), 23) & 0x800000u) | (R(0) & ~0x800000u);
            R(0) = (rotl32(R(6), 24) & 0x7000000u) | (R(0) & ~0x7000000u);
            R(0) = (rotl32(R(7), 27) & 0xF8000000u) | (R(0) & ~0xF8000000u);
            gm_set_u32(R(8) + 92, R(0));
            break;
        }
        case 0x801C4220u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(5) = gm_u32(__GXDATA);
    R(0) = R(3) & 0xFFu;
    R(3) = 1;
    R(4) = gm_u32(R(5) + 1532);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(0) & 0xFFu;
    R(3) = R(4) | 0x10u;
    gm_set_u32(R(5) + 1532, R(3));
    R(3) = gm_u8(R(5) + 1531);
    R(0) = R(3) |R(0);
    gm_set_u8(R(5) + 1531, R(0));
}

/* 0x801C4250 fn_801C4250 - GXSetVtxAttrFmtv(fmt, list) (by use)
   called by: __GXInitGX, fn_80014480, fn_801C90A0 */
static void gx_set_vtx_attr_fmtv(GM_CTX) {
    R(6) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = 0x80340000u;
    R(8) = R(6) + R(0);
    for (;;) {
        R(0) = gm_u32(R(4) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(6) = gm_u32(R(4) + 0);
        R(7) = gm_u8(R(4) + 12);
        R(0) = R(6) - 9;
        R(10) = gm_u32(R(4) + 8);
        cr_cmp_u(ctx, 0, R(0), 0x10u);
        R(9) = gm_u32(R(4) + 4);
        if (!CR_BIT(ctx, 1)) {
            R(6) = JUMPTABLE_80340FCC;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = gm_u32(R(6) + R(0));
            ctx->ctr = R(6);
            switch (ctx->ctr) {
            case 0x801C4298u: {
                R(0) = gm_u32(R(8) + 28);
                R(0) = (rotl32(R(9), 0) & 0x1u) | (R(0) & ~0x1u);
                R(0) = (rotl32(R(10), 1) & 0xEu) | (R(0) & ~0xEu);
                R(0) = (rotl32(R(7), 4) & 0x1F0u) | (R(0) & ~0x1F0u);
                gm_set_u32(R(8) + 28, R(0));
                break;
            }
            case 0x801C42B0u: {
                R(0) = gm_u32(R(8) + 28);
                cr_cmp_s(ctx, 0, (int32_t)R(9), 2);
                R(0) = (rotl32(R(10), 10) & 0x1C00u) | (R(0) & ~0x1C00u);
                gm_set_u32(R(8) + 28, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(8) + 28);
                    R(0) = (rotl32(R(9), 9) & 0x200u) | (R(0) & ~0x200u);
                    R(0) = R(0) & 0x7FFFFFFFu;
                    gm_set_u32(R(8) + 28, R(0));
                } else {
                    R(0) = gm_u32(R(8) + 28);
                    R(0) = R(0) | 0x200u;
                    R(0) = R(0) | 0x80000000u;
                    gm_set_u32(R(8) + 28, R(0));
                }
                break;
            }
            case 0x801C42ECu: {
                R(0) = gm_u32(R(8) + 28);
                R(0) = (rotl32(R(9), 13) & 0x2000u) | (R(0) & ~0x2000u);
                R(0) = (rotl32(R(10), 14) & 0x1C000u) | (R(0) & ~0x1C000u);
                gm_set_u32(R(8) + 28, R(0));
                break;
            }
            case 0x801C4300u: {
                R(0) = gm_u32(R(8) + 28);
                R(0) = (rotl32(R(9), 17) & 0x20000u) | (R(0) & ~0x20000u);
                R(0) = (rotl32(R(10), 18) & 0x1C0000u) | (R(0) & ~0x1C0000u);
                gm_set_u32(R(8) + 28, R(0));
                break;
            }
            case 0x801C4314u: {
                R(0) = gm_u32(R(8) + 28);
                R(0) = (rotl32(R(9), 21) & 0x200000u) | (R(0) & ~0x200000u);
                R(0) = (rotl32(R(10), 22) & 0x1C00000u) | (R(0) & ~0x1C00000u);
                R(0) = (rotl32(R(7), 25) & 0x3E000000u) | (R(0) & ~0x3E000000u);
                gm_set_u32(R(8) + 28, R(0));
                break;
            }
            case 0x801C432Cu: {
                R(0) = gm_u32(R(8) + 60);
                R(0) = (rotl32(R(9), 0) & 0x1u) | (R(0) & ~0x1u);
                R(0) = (rotl32(R(10), 1) & 0xEu) | (R(0) & ~0xEu);
                R(0) = (rotl32(R(7), 4) & 0x1F0u) | (R(0) & ~0x1F0u);
                gm_set_u32(R(8) + 60, R(0));
                break;
            }
            case 0x801C4344u: {
                R(0) = gm_u32(R(8) + 60);
                R(0) = (rotl32(R(9), 9) & 0x200u) | (R(0) & ~0x200u);
                R(0) = (rotl32(R(10), 10) & 0x1C00u) | (R(0) & ~0x1C00u);
                R(0) = (rotl32(R(7), 13) & 0x3E000u) | (R(0) & ~0x3E000u);
                gm_set_u32(R(8) + 60, R(0));
                break;
            }
            case 0x801C435Cu: {
                R(0) = gm_u32(R(8) + 60);
                R(0) = (rotl32(R(9), 18) & 0x40000u) | (R(0) & ~0x40000u);
                R(0) = (rotl32(R(10), 19) & 0x380000u) | (R(0) & ~0x380000u);
                R(0) = (rotl32(R(7), 22) & 0x7C00000u) | (R(0) & ~0x7C00000u);
                gm_set_u32(R(8) + 60, R(0));
                break;
            }
            case 0x801C4374u: {
                R(0) = gm_u32(R(8) + 60);
                R(0) = (rotl32(R(9), 27) & 0x8000000u) | (R(0) & ~0x8000000u);
                R(0) = (rotl32(R(10), 28) & 0x70000000u) | (R(0) & ~0x70000000u);
                gm_set_u32(R(8) + 60, R(0));
                R(0) = gm_u32(R(8) + 92);
                R(0) = (rotl32(R(7), 0) & 0x1Fu) | (R(0) & ~0x1Fu);
                gm_set_u32(R(8) + 92, R(0));
                break;
            }
            case 0x801C4394u: {
                R(0) = gm_u32(R(8) + 92);
                R(0) = (rotl32(R(9), 5) & 0x20u) | (R(0) & ~0x20u);
                R(0) = (rotl32(R(10), 6) & 0x1C0u) | (R(0) & ~0x1C0u);
                R(0) = (rotl32(R(7), 9) & 0x3E00u) | (R(0) & ~0x3E00u);
                gm_set_u32(R(8) + 92, R(0));
                break;
            }
            case 0x801C43ACu: {
                R(0) = gm_u32(R(8) + 92);
                R(0) = (rotl32(R(9), 14) & 0x4000u) | (R(0) & ~0x4000u);
                R(0) = (rotl32(R(10), 15) & 0x38000u) | (R(0) & ~0x38000u);
                R(0) = (rotl32(R(7), 18) & 0x7C0000u) | (R(0) & ~0x7C0000u);
                gm_set_u32(R(8) + 92, R(0));
                break;
            }
            case 0x801C43C4u: {
                R(0) = gm_u32(R(8) + 92);
                R(0) = (rotl32(R(9), 23) & 0x800000u) | (R(0) & ~0x800000u);
                R(0) = (rotl32(R(10), 24) & 0x7000000u) | (R(0) & ~0x7000000u);
                R(0) = (rotl32(R(7), 27) & 0xF8000000u) | (R(0) & ~0xF8000000u);
                gm_set_u32(R(8) + 92, R(0));
                break;
            }
            case 0x801C43D8u: {
                break;
            }
            default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
            }
        }
        R(4) = R(4) + 16;
    }
    R(5) = gm_u32(__GXDATA);
    R(0) = R(3) & 0xFFu;
    R(3) = 1;
    R(4) = gm_u32(R(5) + 1532);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(0) & 0xFFu;
    R(3) = R(4) | 0x10u;
    gm_set_u32(R(5) + 1532, R(3));
    R(3) = gm_u8(R(5) + 1531);
    R(0) = R(3) |R(0);
    gm_set_u8(R(5) + 1531, R(0));
}

/* 0x801C4420 fn_801C4420 - __GXSetVAT (by use): the changed vertex formats (VAT A / B / C) to the CP
   called by: fn_801C52F0 */
static void gx_set_vat(GM_CTX) {
    R(8) = gm_u32(__GXDATA);
    R(9) = 0;
    R(6) = 8;
    R(5) = 0xCC010000u;
    R(10) = gm_u8(R(8) + 1531);
    R(7) = R(8);
    for (;;) {
        R(0) = R(10) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u8(R(5) - 32768, R(6));
            R(4) = R(9) | 0x70u;
            R(3) = R(9) | 0x80u;
            R(0) = R(9) | 0x90u;
            gm_set_u8(R(5) - 32768, R(4));
            R(4) = gm_u32(R(7) + 28);
            gm_set_u32(R(5) - 32768, R(4));
            gm_set_u8(R(5) - 32768, R(6));
            gm_set_u8(R(5) - 32768, R(3));
            R(3) = gm_u32(R(7) + 60);
            gm_set_u32(R(5) - 32768, R(3));
            gm_set_u8(R(5) - 32768, R(6));
            gm_set_u8(R(5) - 32768, R(0));
            R(0) = gm_u32(R(7) + 92);
            gm_set_u32(R(5) - 32768, R(0));
        }
        R(10) = rotl32(R(10), 31) & 0x7FFFFFFFu;
        CR0(ctx, R(10));
        R(9) = R(9) + 1;
        R(7) = R(7) + 4;
        if (CR_BIT(ctx, 2)) {
            R(3) = 0xCC010000u;
            R(0) = 0;
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u8(R(8) + 1531, R(0));
            return;
        }
        GM_LOOP();
    }
}

/* 0x801C44A0 fn_801C44A0 - GXGetVtxAttrFmt(fmt, attr, *cnt, *type, *frac) (by use)
   called by: hle_fn_801C4700, fn_8029BAB0 */
static void gx_get_vtx_attr_fmt(GM_CTX) {
    R(0) = R(4) - 9;
    R(4) = gm_u32(__GXDATA);
    cr_cmp_u(ctx, 0, R(0), 0x10u);
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = R(4) + R(3);
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = JUMPTABLE_80341010;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x801C44D0u: {
            R(0) = gm_u32(R(3) + 28);
            R(0) = R(0) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            R(0) = gm_u32(R(3) + 28);
            R(0) = rotl32(R(0), 31) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = gm_u32(R(3) + 28);
            R(0) = rotl32(R(0), 28) & 0x1Fu;
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C44F8u: {
            R(0) = gm_u32(R(3) + 28);
            R(0) = rotl32(R(0), 23) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 28);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 2;
                    gm_set_u32(R(5) + 0, R(0));
                }
            }
            R(0) = gm_u32(R(3) + 28);
            R(0) = rotl32(R(0), 22) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                R(0) = 6;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 14;
                } else {
                    R(0) = 0;
                }
            }
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C455Cu: {
            R(4) = gm_u32(R(3) + 28);
            R(0) = 0;
            R(4) = rotl32(R(4), 19) & 0x1u;
            gm_set_u32(R(5) + 0, R(4));
            R(3) = gm_u32(R(3) + 28);
            R(3) = rotl32(R(3), 18) & 0x7u;
            gm_set_u32(R(6) + 0, R(3));
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C4580u: {
            R(4) = gm_u32(R(3) + 28);
            R(0) = 0;
            R(4) = rotl32(R(4), 15) & 0x1u;
            gm_set_u32(R(5) + 0, R(4));
            R(3) = gm_u32(R(3) + 28);
            R(3) = rotl32(R(3), 14) & 0x7u;
            gm_set_u32(R(6) + 0, R(3));
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C45A4u: {
            R(0) = gm_u32(R(3) + 28);
            R(0) = rotl32(R(0), 11) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            R(0) = gm_u32(R(3) + 28);
            R(0) = rotl32(R(0), 10) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = gm_u32(R(3) + 28);
            R(0) = rotl32(R(0), 7) & 0x1Fu;
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C45CCu: {
            R(0) = gm_u32(R(3) + 60);
            R(0) = R(0) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 31) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 28) & 0x1Fu;
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C45F4u: {
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 23) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 22) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 19) & 0x1Fu;
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C461Cu: {
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 14) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 13) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 10) & 0x1Fu;
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C4644u: {
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 5) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            R(0) = gm_u32(R(3) + 60);
            R(0) = rotl32(R(0), 4) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = gm_u32(R(3) + 92);
            R(0) = R(0) & 0x1Fu;
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C466Cu: {
            R(0) = gm_u32(R(3) + 92);
            R(0) = rotl32(R(0), 27) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            R(0) = gm_u32(R(3) + 92);
            R(0) = rotl32(R(0), 26) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = gm_u32(R(3) + 92);
            R(0) = rotl32(R(0), 23) & 0x1Fu;
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C4694u: {
            R(0) = gm_u32(R(3) + 92);
            R(0) = rotl32(R(0), 18) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            R(0) = gm_u32(R(3) + 92);
            R(0) = rotl32(R(0), 17) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = gm_u32(R(3) + 92);
            R(0) = rotl32(R(0), 14) & 0x1Fu;
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C46BCu: {
            R(0) = gm_u32(R(3) + 92);
            R(0) = rotl32(R(0), 9) & 0x1u;
            gm_set_u32(R(5) + 0, R(0));
            R(0) = gm_u32(R(3) + 92);
            R(0) = rotl32(R(0), 8) & 0x7u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = gm_u32(R(3) + 92);
            R(0) = rotl32(R(0), 5) & 0x1Fu;
            gm_set_u8(R(7) + 0, R(0));
            return;
        }
        case 0x801C46E4u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(0) = 1;
    gm_set_u32(R(5) + 0, R(0));
    R(0) = 0;
    gm_set_u32(R(6) + 0, R(0));
    gm_set_u8(R(7) + 0, R(0));
}

/* 0x801C4700 fn_801C4700 - GXGetVtxAttrFmtv(fmt, list) (by use): every attribute's format, then GX_VA_NULL
   called by: fn_80014380, fn_801C90A0 */
static void gx_get_vtx_attr_fmtv(GM_CTX) {
    I2_FN(0x801C4700u);
    NV_R(31, 9);
    NV_R(30, R(4));
    NV_R(29, R(3));
    for (;;) {
        gm_set_u32(R(30) + 0, R(31));
        R(3) = R(29);
        R(4) = R(31);
        R(5) = R(30) + 4;
        R(6) = R(30) + 8;
        R(7) = R(30) + 12;
        BL(0x801C4740u, hle_fn_801C44A0);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 20);
        if (CR_BIT(ctx, 1)) {
            R(0) = 255;
            gm_set_u32(R(30) + 0, R(0));
            return;
        }
        GM_LOOP();
    }
}

/* 0x801C4780 GXSetArray - GXSetArray(attr, base, stride): the CP's array base and stride
   called by: __GXInitGX, fn_8023E6C0, fn_8023E7A0, fn_8023E880, fn_8023E9A0, fn_8024D0B0, fn_8029ED70, fn_8029F7E0, ... (15 in all) */
static void gx_set_array(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 25);
    if (CR_BIT(ctx, 2)) R(3) = 10;
    R(6) = 0xCC010000u;
    R(8) = R(3) - 9;
    R(7) = 8;
    gm_set_u8(R(6) - 32768, R(7));
    R(0) = R(8) | 0xA0u;
    R(3) = R(4) & 0x3FFFFFFFu;
    gm_set_u8(R(6) - 32768, R(0));
    R(0) = R(8) | 0xB0u;
    gm_set_u32(R(6) - 32768, R(3));
    gm_set_u8(R(6) - 32768, R(7));
    gm_set_u8(R(6) - 32768, R(0));
    gm_set_u32(R(6) - 32768, R(5));
}

/* 0x801C47C0 GXInvalidateVtxCache - GXInvalidateVtxCache
   called by: CalcView__Q34nw4r3g3d7ScnRootFv, __GXInitGX, fn_8010A3E0, fn_8016AD30, fn_80170F40, fn_802BB2A0, fn_802D2730, gm_ead_lib.c, ... (10 in all) */
static void gx_invalidate_vtx_cache(GM_CTX) {
    R(3) = 0xCC010000u;
    R(0) = 72;
    gm_set_u8(R(3) - 32768, R(0));
}

/* 0x801C47D0 GXSetTexCoordGen2 - GXSetTexCoordGen2(coord, func, src, mtx, normalize, postMtx)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (48 in all) */
static void gx_set_tex_coord_gen2(GM_CTX) {
    cr_cmp_u(ctx, 0, R(5), 0x14u);
    R(10) = 0;
    R(12) = 0;
    R(11) = 5;
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(9) = JUMPTABLE_80341054;
        R(9) = gm_u32(R(9) + R(0));
        ctx->ctr = R(9);
        switch (ctx->ctr) {
        case 0x801C47FCu: {
            R(11) = 0;
            R(12) = 1;
            break;
        }
        case 0x801C4808u: {
            R(11) = 1;
            R(12) = 1;
            break;
        }
        case 0x801C4814u: {
            R(11) = 3;
            R(12) = 1;
            break;
        }
        case 0x801C4820u: {
            R(11) = 4;
            R(12) = 1;
            break;
        }
        case 0x801C482Cu: {
            R(11) = 2;
            break;
        }
        case 0x801C4834u: {
            R(11) = 2;
            break;
        }
        case 0x801C483Cu: {
            R(11) = 5;
            break;
        }
        case 0x801C4844u: {
            R(11) = 6;
            break;
        }
        case 0x801C484Cu: {
            R(11) = 7;
            break;
        }
        case 0x801C4854u: {
            R(11) = 8;
            break;
        }
        case 0x801C485Cu: {
            R(11) = 9;
            break;
        }
        case 0x801C4864u: {
            R(11) = 10;
            break;
        }
        case 0x801C486Cu: {
            R(11) = 11;
            break;
        }
        case 0x801C4874u: {
            R(11) = 12;
            break;
        }
        case 0x801C4878u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(9) = R(4) - 2;
    cr_cmp_u(ctx, 0, R(9), 0x7u);
    if (!CR_BIT(ctx, 1)) {
        R(4) = 1;
        R(0) = R(5) - 12;
        R(10) = 0;
        R(10) = (rotl32(R(12), 2) & 0x4u) | (R(10) & ~0x4u);
        R(10) = (rotl32(R(4), 4) & 0x70u) | (R(10) & ~0x70u);
        R(10) = (rotl32(R(11), 7) & 0xF80u) | (R(10) & ~0xF80u);
        R(10) = (rotl32(R(0), 12) & 0x7000u) | (R(10) & ~0x7000u);
        R(10) = (rotl32(R(9), 15) & 0x38000u) | (R(10) & ~0x38000u);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
        if (CR_BIT(ctx, 2)) {
            R(10) = 0;
            R(10) = (rotl32(R(12), 2) & 0x4u) | (R(10) & ~0x4u);
            R(10) = (rotl32(R(11), 7) & 0xF80u) | (R(10) & ~0xF80u);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                R(10) = R(0) | 0x2u;
                R(10) = (rotl32(R(12), 2) & 0x4u) | (R(10) & ~0x4u);
                R(10) = (rotl32(R(11), 7) & 0xF80u) | (R(10) & ~0xF80u);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 10);
                if (CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 19);
                    R(10) = 0;
                    R(10) = (rotl32(R(12), 2) & 0x4u) | (R(10) & ~0x4u);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = 3;
                        R(10) = (rotl32(R(0), 4) & 0x70u) | (R(10) & ~0x70u);
                    } else {
                        R(0) = 2;
                        R(10) = (rotl32(R(0), 4) & 0x70u) | (R(10) & ~0x70u);
                    }
                    R(0) = 2;
                    R(10) = (rotl32(R(0), 7) & 0xF80u) | (R(10) & ~0xF80u);
                }
            }
        }
    }
    R(9) = gm_u32(__GXDATA);
    R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(0) = R(8) - 64;
    R(5) = 0x10000u;
    R(8) = R(9) + R(4);
    R(4) = 0;
    gm_set_u32(R(8) + 200, R(10));
    R(4) = (rotl32(R(0), 0) & 0x3Fu) | (R(4) & ~0x3Fu);
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = gm_u32(R(9) + 1532);
    R(4) = (rotl32(R(7), 8) & 0x100u) | (R(4) & ~0x100u);
    R(0) = R(5) |R(0);
    gm_set_u32(R(9) + 1532, R(0));
    gm_set_u32(R(8) + 232, R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(9) + 128);
        R(0) = (rotl32(R(6), 6) & 0xFC0u) | (R(0) & ~0xFC0u);
        gm_set_u32(R(9) + 128, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(9) + 128);
            R(0) = (rotl32(R(6), 12) & 0x3F000u) | (R(0) & ~0x3F000u);
            gm_set_u32(R(9) + 128, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(9) + 128);
                R(0) = (rotl32(R(6), 18) & 0xFC0000u) | (R(0) & ~0xFC0000u);
                gm_set_u32(R(9) + 128, R(0));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(9) + 128);
                    R(0) = (rotl32(R(6), 24) & 0x3F000000u) | (R(0) & ~0x3F000000u);
                    gm_set_u32(R(9) + 128, R(0));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(9) + 132);
                        R(0) = (rotl32(R(6), 0) & 0x3Fu) | (R(0) & ~0x3Fu);
                        gm_set_u32(R(9) + 132, R(0));
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(9) + 132);
                            R(0) = (rotl32(R(6), 6) & 0xFC0u) | (R(0) & ~0xFC0u);
                            gm_set_u32(R(9) + 132, R(0));
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 6);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(9) + 132);
                                R(0) = (rotl32(R(6), 12) & 0x3F000u) | (R(0) & ~0x3F000u);
                                gm_set_u32(R(9) + 132, R(0));
                            } else {
                                R(0) = gm_u32(R(9) + 132);
                                R(0) = (rotl32(R(6), 18) & 0xFC0000u) | (R(0) & ~0xFC0000u);
                                gm_set_u32(R(9) + 132, R(0));
                            }
                        }
                    }
                }
            }
        }
    }
    R(0) = gm_u32(R(9) + 1532);
    R(0) = R(0) | 0x4000000u;
    gm_set_u32(R(9) + 1532, R(0));
}

/* 0x801C4A20 GXSetNumTexGens - GXSetNumTexGens(n)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (61 in all) */
static void gx_set_num_tex_gens(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(4) + 596);
    R(0) = (rotl32(R(3), 0) & 0xFu) | (R(0) & ~0xFu);
    gm_set_u32(R(4) + 596, R(0));
    R(0) = gm_u32(R(4) + 1532);
    R(0) = R(0) | 0x2000000u;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(4) + 1532, R(0));
}


/* ================================================================== GX: misc - flush, abort, draw done, the PE pokes and callbacks, the dirty state */

/* 0x801C4A50 GXSetMisc - GXSetMisc(token, value): the display list save, the vertex cache size, the GP's dirty flag
   called by: GXInit */
static void gx_set_misc(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(__GXDATA);
        R(0) = R(4) & 0xFFFFu;
        CR0(ctx, R(0));
        gm_set_u16(R(5) + 4, R(4));
        R(3) = cntlzw(R(0));
        R(0) = 1;
        R(3) = rotl32(R(3), 27) & 0xFFFFu;
        gm_set_u16(R(5) + 0, R(3));
        gm_set_u16(R(5) + 2, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(5) + 1532);
            R(0) = R(0) | 0x8u;
            gm_set_u32(R(5) + 1532, R(0));
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (CR_BIT(ctx, 2)) {
            R(0) = (uint32_t)-(int32_t)R(4);
            R(3) = gm_u32(__GXDATA);
            R(0) = R(0) |R(4);
            R(0) = rotl32(R(0), 1) & 0x1u;
            gm_set_u8(R(3) + 1529, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
            if (CR_BIT(ctx, 2)) {
                R(0) = (uint32_t)-(int32_t)R(4);
                R(3) = gm_u32(__GXDATA);
                R(0) = R(0) |R(4);
                R(0) = rotl32(R(0), 1) & 0x1u;
                gm_set_u8(R(3) + 1530, R(0));
            }
        }
    }
}

/* 0x801C4AD0 fn_801C4AD0 - GXFlush (by use): the dirty state sent, then 32 bytes of zeros through the write-gather pipe, PPCSync
   called by: fn_80108C60, hle_fn_801C9470, hle_fn_801C9530, fn_802BC350, gm_d_boot.c, gm_egg_core.c */
static void gx_flush(GM_CTX) {
    I2_FN(0x801C4AD0u);
    R(3) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(3) + 1532);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) BL(0x801C4AF0u, hle_fn_801C52F0);
    R(3) = 0xCC010000u;
    R(0) = 0;
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u32(R(3) - 32768, R(0));
    BL(0x801C4B1Cu, hle_PPCSync);
}

/* 0x801C4B30 fn_801C4B30 - GXResetWriteGatherPipe (by use): waits until the pipe is empty (PPCMfwpar), then its address again
   called by: fn_801C9470 */
static void gx_reset_write_gather_pipe(GM_CTX) {
    I2_FN(0x801C4B30u);
    for (;;) {
        BL(0x801C4B40u, hle_fn_801A9C90);
        R(0) = R(3) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0xC010000u;
            R(3) = R(3) - 32768;
            BL(0x801C4B54u, hle_PPCMtwpar);
            return;
        }
        GM_LOOP();
    }
}

/* 0x801C4CE0 fn_801C4CE0 - GXAbortFrame (by use): the GP reset through the PI (with the 50-tick waits on the time registers), the GP fifo cleaned, the revision bits again
   called by: OSFatal[hooked], fn_80108C60, gm_d_boot.c */
static void gx_abort_frame(GM_CTX) {
    I2_FN(0x801C4CE0u);
    NV_R(31, gm_u32(__GXDATA));
    R(0) = gm_u8(R(31) + 1530);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x801C4D08u, hle_fn_801C33E0);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u32(__MEMREG);
            R(3) = gm_u16(R(5) + 78);
            for (;;) {
                R(0) = R(3);
                R(4) = gm_u16(R(5) + 80);
                R(3) = gm_u16(R(5) + 78);
                cr_cmp_u(ctx, 0, R(3), R(0));
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
            }
            R(3) = rotl32(R(3), 16) & 0xFFFF0000u;
            R(0) = 0;
            NV_R(26, R(3) |R(4));
            NV_R(28, 8);
            NV_R(27, R(0) ^ 0x80000000u);
            for (;;) {
                BL(0x801C4D44u, hle_OSGetTime);
                NV_R(30, R(4));
                NV_R(29, R(3));
                for (;;) {
                    BL(0x801C4D50u, hle_OSGetTime);
                    { uint64_t t_ = (uint64_t)(uint32_t)(~R(30)) + (uint32_t)(R(4)) + 1; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                    { uint64_t t_ = (uint64_t)(uint32_t)(~R(29)) + (uint32_t)(R(3)) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                    R(3) = R(0) ^ 0x80000000u;
                    { uint64_t t_ = (uint64_t)(uint32_t)(~R(4)) + (uint32_t)(R(28)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                    { uint64_t t_ = (uint64_t)(uint32_t)(~R(3)) + (uint32_t)(R(27)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                    { uint64_t t_ = (uint64_t)(uint32_t)(~R(27)) + (uint32_t)(R(27)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                    R(3) = (uint32_t)-(int32_t)R(3);
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                }
                R(5) = gm_u32(__MEMREG);
                R(4) = gm_u16(R(5) + 78);
                for (;;) {
                    R(0) = R(4);
                    R(3) = gm_u16(R(5) + 80);
                    R(4) = gm_u16(R(5) + 78);
                    cr_cmp_u(ctx, 0, R(4), R(0));
                    if (CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                }
                R(0) = rotl32(R(4), 16) & 0xFFFF0000u;
                R(0) = R(0) |R(3);
                cr_cmp_u(ctx, 0, R(0), R(26));
                NV_R(26, R(0));
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
            }
        }
    }
    R(3) = 0xCC000000u;
    R(0) = 1;
    gm_set_u32(R(3) + 12312, R(0));
    BL(0x801C4DB0u, hle_OSGetTime);
    R(0) = 0;
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(28, 50);
    NV_R(27, R(0) ^ 0x80000000u);
    for (;;) {
        BL(0x801C4DC8u, hle_OSGetTime);
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(30)) + (uint32_t)(R(4)) + 1; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(29)) + (uint32_t)(R(3)) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(3) = R(0) ^ 0x80000000u;
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(4)) + (uint32_t)(R(28)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(3)) + (uint32_t)(R(27)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(27)) + (uint32_t)(R(27)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(3) = (uint32_t)-(int32_t)R(3);
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
    R(3) = 0xCC000000u;
    NV_R(29, 0);
    gm_set_u32(R(3) + 12312, R(29));
    BL(0x801C4DF8u, hle_OSGetTime);
    NV_R(30, R(29) ^ 0x80000000u);
    NV_R(27, R(4));
    NV_R(28, R(3));
    NV_R(29, 5);
    for (;;) {
        BL(0x801C4E0Cu, hle_OSGetTime);
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(27)) + (uint32_t)(R(4)) + 1; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(28)) + (uint32_t)(R(3)) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(3) = R(0) ^ 0x80000000u;
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(4)) + (uint32_t)(R(29)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(3)) + (uint32_t)(R(30)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(30)) + (uint32_t)(R(30)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(3) = (uint32_t)-(int32_t)R(3);
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
    BL(0x801C4E30u, hle_fn_801C33E0);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x801C4E3Cu, hle_fn_801C35C0);
        BL(0x801C4E40u, hle___GXInitRevisionBits);
        R(0) = 0;
        gm_set_u32(R(31) + 1532, R(0));
        R(3) = 0xCC010000u;
        R(0) = 0;
        gm_set_u32(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(0));
        BL(0x801C4E7Cu, hle_PPCSync);
    }
    R(11) = R(1) + 32;
}

/* 0x801C4EA0 GXDrawDone - GXDrawDone: the draw-done command, a flush, then the thread sleeps until the finish interrupt sets the flag
   called by: fn_80108C60, fn_802BAD00, fn_802BB660, fn_802BC350, rel:d_basesNP@809179B8, rel:d_basesNP@8091A344, rel:d_basesNP@8091BAA4, rel:d_basesNP@8091CBC8, ... (17 in all) */
static void gx_draw_done(GM_CTX) {
    I2_FN(0x801C4EA0u);
    BL(0x801C4EBCu, hle_OSDisableInterrupts);
    R(5) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(5) - 32768, R(0));
    R(4) = 0x45000000u;
    R(0) = R(4) + 2;
    NV_R(29, gm_u32(__GXDATA));
    gm_set_u32(R(5) - 32768, R(0));
    NV_R(30, R(3));
    R(0) = gm_u32(R(29) + 1532);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) BL(0x801C4EECu, hle_fn_801C52F0);
    R(3) = 0xCC010000u;
    NV_R(31, 0);
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    gm_set_u32(R(3) - 32768, R(31));
    BL(0x801C4F18u, hle_PPCSync);
    gm_set_u8(GX_DRAW_DONE_FLAG, R(31));
    R(3) = R(30);
    BL(0x801C4F24u, hle_OSRestoreInterrupts);
    gm_set_u16(R(29) + 2, R(31));
    BL(0x801C4F2Cu, hle_OSDisableInterrupts);
    NV_R(30, R(3));
    for (;;) {
        R(0) = gm_u8(GX_DRAW_DONE_FLAG);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x801C4F50u, hle_OSRestoreInterrupts);
            return;
        }
        GM_LOOP();
        R(3) = GX_FINISH_QUEUE;
        BL(0x801C4F3Cu, hle_OSSleepThread);
    }
}

/* 0x801C4F70 GXPixModeSync - GXPixModeSync: the PE control register again (a pipeline sync)
   called by: RenderEffects__Fii, fn_8008A380, fn_8008A8E0, fn_80093E50, fn_8010ACC0, fn_802C02C0, gm_nw4r_g3d.c */
static void gx_pix_mode_sync(GM_CTX) {
    R(4) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = 0;
    R(5) = gm_u32(__GXDATA);
    R(3) = gm_u32(R(5) + 556);
    gm_set_u32(R(4) - 32768, R(3));
    gm_set_u16(R(5) + 2, R(0));
}

/* 0x801C4FA0 GXPokeAlphaMode - GXPokeAlphaMode(func, threshold): the PE register, by the CPU
   called by: __GXInitGX */
static void gx_poke_alpha_mode(GM_CTX) {
    R(5) = gm_u32(__PEREG);
    R(4) = (rotl32(R(3), 8) & 0xFFFFFF00u) | (R(4) & ~0xFFFFFF00u);
    gm_set_u16(R(5) + 6, R(4));
}

/* 0x801C4FB0 fn_801C4FB0 - GXPokeAlphaRead(mode) (by use)
   called by: __GXInitGX */
static void gx_poke_alpha_read(GM_CTX) {
    R(4) = gm_u32(__PEREG);
    R(0) = 0;
    R(0) = (rotl32(R(3), 0) & 0x3u) | (R(0) & ~0x3u);
    R(0) = R(0) | 0x4u;
    gm_set_u16(R(4) + 8, R(0));
}

/* 0x801C4FD0 GXPokeDither - GXPokeAlphaUpdate(enable) (by use; bit 4 of the PE's CMODE0 - the symbol map calls it GXPokeDither)
   called by: __GXInitGX */
static void gx_poke_alpha_update(GM_CTX) {
    R(4) = gm_u32(__PEREG);
    R(0) = gm_u16(R(4) + 2);
    R(0) = (rotl32(R(3), 4) & 0x10u) | (R(0) & ~0x10u);
    gm_set_u16(R(4) + 2, R(0));
}

/* 0x801C4FF0 GXPokeBlendMode - GXPokeBlendMode(type, src, dst, op)
   called by: __GXInitGX */
static void gx_poke_blend_mode(GM_CTX) {
    R(7) = gm_u32(__PEREG);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    R(0) = 0;
    R(9) = gm_u16(R(7) + 2);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
        if (CR_BIT(ctx, 2)) R(0) = 1;
    }
    R(7) = R(3) - 3;
    R(9) = (rotl32(R(0), 0) & 0x1u) | (R(9) & ~0x1u);
    R(0) = R(3) - 2;
    R(3) = gm_u32(__PEREG);
    R(8) = cntlzw(R(7));
    R(7) = cntlzw(R(0));
    R(0) = 65;
    R(9) = (rotl32(R(8), 6) & 0x800u) | (R(9) & ~0x800u);
    R(9) = (rotl32(R(7), 28) & 0x2u) | (R(9) & ~0x2u);
    R(9) = (rotl32(R(6), 12) & 0xF000u) | (R(9) & ~0xF000u);
    R(9) = (rotl32(R(4), 8) & 0x700u) | (R(9) & ~0x700u);
    R(9) = (rotl32(R(5), 5) & 0xE0u) | (R(9) & ~0xE0u);
    R(9) = (rotl32(R(0), 24) & 0xFF000000u) | (R(9) & ~0xFF000000u);
    gm_set_u16(R(3) + 2, R(9));
}

/* 0x801C5050 fn_801C5050 - GXPokeColorUpdate(enable) (by use; CMODE0 bit 3)
   called by: __GXInitGX */
static void gx_poke_color_update(GM_CTX) {
    R(4) = gm_u32(__PEREG);
    R(0) = gm_u16(R(4) + 2);
    R(0) = (rotl32(R(3), 3) & 0x8u) | (R(0) & ~0x8u);
    gm_set_u16(R(4) + 2, R(0));
}

/* 0x801C5070 GXPokeDstAlpha - GXPokeDstAlpha(enable, alpha)
   called by: __GXInitGX */
static void gx_poke_dst_alpha(GM_CTX) {
    R(5) = gm_u32(__PEREG);
    R(0) = 0;
    R(0) = (rotl32(R(4), 0) & 0xFFu) | (R(0) & ~0xFFu);
    R(0) = (rotl32(R(3), 8) & 0x100u) | (R(0) & ~0x100u);
    gm_set_u16(R(5) + 4, R(0));
}

/* 0x801C5090 fn_801C5090 - GXPokeDither(enable) (by use; CMODE0 bit 2)
   called by: __GXInitGX */
static void gx_poke_dither(GM_CTX) {
    R(4) = gm_u32(__PEREG);
    R(0) = gm_u16(R(4) + 2);
    R(0) = (rotl32(R(3), 2) & 0x4u) | (R(0) & ~0x4u);
    gm_set_u16(R(4) + 2, R(0));
}

/* 0x801C50B0 GXPokeZMode - GXPokeZMode(compare, func, update)
   called by: __GXInitGX */
static void gx_poke_z_mode(GM_CTX) {
    R(6) = gm_u32(__PEREG);
    R(0) = 0;
    R(0) = (rotl32(R(3), 0) & 0x1u) | (R(0) & ~0x1u);
    R(0) = (rotl32(R(4), 1) & 0xEu) | (R(0) & ~0xEu);
    R(0) = (rotl32(R(5), 4) & 0x10u) | (R(0) & ~0x10u);
    gm_set_u16(R(6) + 0, R(0));
}

/* 0x801C50D0 fn_801C50D0 - GXSetDrawSyncCallback(cb) (by use): with interrupts off; returns the old one
   called by: fn_801C1B10 */
static void gx_set_draw_sync_cb(GM_CTX) {
    I2_FN(0x801C50D0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(GX_DRAW_SYNC_CB));
    BL(0x801C50F0u, hle_OSDisableInterrupts);
    gm_set_u32(GX_DRAW_SYNC_CB, R(30));
    BL(0x801C50F8u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801C51B0 fn_801C51B0 - GXSetDrawDoneCallback(cb) (by use): with interrupts off; returns the old one
   called by: fn_80108C60, hle_fn_801C1B10, gm_d_boot.c */
static void gx_set_draw_done_cb(GM_CTX) {
    I2_FN(0x801C51B0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(GX_DRAW_DONE_CB));
    BL(0x801C51D0u, hle_OSDisableInterrupts);
    gm_set_u32(GX_DRAW_DONE_CB, R(30));
    BL(0x801C51D8u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801C5280 __GXPEInit - __GXPEInit: the token and finish interrupt handlers installed and unmasked, the PE's interrupts on
   called by: GXInit */
static void gx_pe_init(GM_CTX) {
    I2_FN(0x801C5280u);
    R(3) = 18;
    R(4) = FN_GXTOKENINTERRUPTHANDLER;
    BL(0x801C529Cu, hle___OSSetInterruptHandler);
    R(3) = 19;
    R(4) = FN_GXFINISHINTERRUPTHANDLER;
    BL(0x801C52ACu, hle___OSSetInterruptHandler);
    R(3) = GX_FINISH_QUEUE;
    BL(0x801C52B4u, hle_OSInitThreadQueue);
    R(3) = 8192;
    BL(0x801C52BCu, hle___OSUnmaskInterrupts);
    R(3) = 4096;
    BL(0x801C52C4u, hle___OSUnmaskInterrupts);
    R(3) = gm_u32(__PEREG);
    R(0) = gm_u16(R(3) + 10);
    R(0) = R(0) | 0xFu;
    gm_set_u16(R(3) + 10, R(0));
}

/* 0x801C52F0 fn_801C52F0 - __GXSetDirtyState (by use): what the dirty bits say changed - SU texture registers, BP mask, gen mode, VCD, VAT, the lights' channels, the projection, the viewport, the matrix index - to the fifo
   called by: GXBegin, GXCallDisplayList, GXDrawDone, hle_fn_801C4AD0, hle_fn_801C4CE0, fn_801C9470 */
static void gx_set_dirty_state(GM_CTX) {
    I2_FN(0x801C52F0u);
    NV_R(31, gm_u32(__GXDATA));
    NV_R(30, gm_u32(R(31) + 1532));
    R(0) = R(30) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) BL(0x801C5318u, hle_fn_801C78D0);
    R(0) = R(30) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) BL(0x801C5324u, hle_fn_801C81E0);
    R(0) = R(30) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0xCC010000u;
        R(0) = 97;
        gm_set_u8(R(4) - 32768, R(0));
        R(0) = 0;
        R(5) = gm_u32(__GXDATA);
        R(3) = gm_u32(R(5) + 596);
        gm_set_u32(R(4) - 32768, R(3));
        gm_set_u16(R(5) + 2, R(0));
    }
    R(0) = R(30) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) BL(0x801C5358u, hle_fn_801C3C40);
    R(0) = R(30) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) BL(0x801C5364u, hle_fn_801C4420);
    R(0) = R(30) & 0x18u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) BL(0x801C5370u, hle___GXCalculateVLim);
    NV_R(30, R(30) & 0xFFFFFF00u);
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(30) & 0xF00u;
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) & 0x100u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0xCC010000u;
                R(0) = 16;
                gm_set_u8(R(3) - 32768, R(0));
                R(0) = 4106;
                gm_set_u32(R(3) - 32768, R(0));
                R(0) = gm_u32(R(31) + 168);
                gm_set_u32(R(3) - 32768, R(0));
            }
            R(0) = R(4) & 0x200u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0xCC010000u;
                R(0) = 16;
                gm_set_u8(R(3) - 32768, R(0));
                R(0) = 4107;
                gm_set_u32(R(3) - 32768, R(0));
                R(0) = gm_u32(R(31) + 172);
                gm_set_u32(R(3) - 32768, R(0));
            }
            R(0) = R(4) & 0x400u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0xCC010000u;
                R(0) = 16;
                gm_set_u8(R(3) - 32768, R(0));
                R(0) = 4108;
                gm_set_u32(R(3) - 32768, R(0));
                R(0) = gm_u32(R(31) + 176);
                gm_set_u32(R(3) - 32768, R(0));
            }
            R(0) = R(4) & 0x800u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0xCC010000u;
                R(0) = 16;
                gm_set_u8(R(3) - 32768, R(0));
                R(0) = 4109;
                gm_set_u32(R(3) - 32768, R(0));
                R(0) = gm_u32(R(31) + 180);
                gm_set_u32(R(3) - 32768, R(0));
            }
        }
        R(7) = R(30) & 0x1000000u;
        R(7) = (rotl32(R(30), 0) & 0xF000u) | (R(7) & ~0xF000u);
        CR0(ctx, R(7));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(7) & 0x1000000u;
            CR0(ctx, R(0));
            R(6) = 4110;
            if (!CR_BIT(ctx, 2)) {
                R(5) = gm_u32(R(31) + 596);
                R(3) = 0xCC010000u;
                R(4) = 16;
                R(0) = 4105;
                gm_set_u8(R(3) - 32768, R(4));
                R(4) = rotl32(R(5), 28) & 0x7u;
                gm_set_u32(R(3) - 32768, R(0));
                gm_set_u32(R(3) - 32768, R(4));
            }
            R(5) = R(31);
            R(7) = rotl32(R(7), 20) & 0xFu;
            R(4) = 16;
            R(3) = 0xCC010000u;
            for (;;) {
                cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(0) = R(7) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    gm_set_u8(R(3) - 32768, R(4));
                    gm_set_u32(R(3) - 32768, R(6));
                    R(0) = gm_u32(R(5) + 184);
                    gm_set_u32(R(3) - 32768, R(0));
                }
                R(7) = rotl32(R(7), 31) & 0x7FFFFFFFu;
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
            }
        }
        R(8) = R(30) & 0x2FF0000u;
        CR0(ctx, R(8));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(8) & 0x2000000u;
            CR0(ctx, R(0));
            R(6) = 4160;
            if (!CR_BIT(ctx, 2)) {
                R(5) = gm_u32(R(31) + 596);
                R(3) = 0xCC010000u;
                R(4) = 16;
                R(0) = 4159;
                gm_set_u8(R(3) - 32768, R(4));
                R(4) = R(5) & 0xFu;
                gm_set_u32(R(3) - 32768, R(0));
                gm_set_u32(R(3) - 32768, R(4));
            }
            R(7) = R(31);
            R(8) = rotl32(R(8), 16) & 0xFFu;
            R(4) = 16;
            R(3) = 0xCC010000u;
            for (;;) {
                cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(0) = R(8) & 0x1u;
                CR0(ctx, R(0));
                R(5) = R(6) + 16;
                if (!CR_BIT(ctx, 2)) {
                    gm_set_u8(R(3) - 32768, R(4));
                    gm_set_u32(R(3) - 32768, R(6));
                    R(0) = gm_u32(R(7) + 200);
                    gm_set_u32(R(3) - 32768, R(0));
                    gm_set_u8(R(3) - 32768, R(4));
                    gm_set_u32(R(3) - 32768, R(5));
                    R(0) = gm_u32(R(7) + 232);
                    gm_set_u32(R(3) - 32768, R(0));
                }
                R(8) = rotl32(R(8), 31) & 0x7FFFFFFFu;
                R(6) = R(6) + 1;
                R(7) = R(7) + 4;
            }
        }
        R(0) = R(30) & 0x4000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            BL(0x801C5528u, hle___GXSetMatrixIndex);
            R(3) = 5;
            BL(0x801C5530u, hle___GXSetMatrixIndex);
        }
        R(0) = R(30) & 0x10000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) BL(0x801C553Cu, hle_fn_801C9B40);
        R(0) = R(30) & 0x8000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) BL(0x801C5548u, hle_fn_801C97F0);
        R(0) = 1;
        gm_set_u16(R(31) + 2, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1532, R(0));
}


/* ================================================================== GX: geometry */

/* 0x801C5570 GXBegin - GXBegin(prim, fmt, n): the dirty state first, then the primitive's header
   called by: fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AB50, ... (67 in all) */
static void gx_begin(GM_CTX) {
    I2_FN(0x801C5570u);
    NV_R(31, gm_u32(__GXDATA));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(31) + 1532);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) BL(0x801C55ACu, hle_fn_801C52F0);
    R(0) = gm_u32(R(31) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(7) = gm_u32(__GXDATA);
        R(3) = 0xCC010000u;
        R(0) = 152;
        R(6) = 0;
        R(5) = gm_u16(R(7) + 4);
        R(4) = gm_u16(R(7) + 6);
        R(5) = (int32_t)R(5) * (int32_t)R(4);
        CR0(ctx, R(5));
        gm_set_u8(R(3) - 32768, R(0));
        R(0) = gm_u16(R(7) + 4);
        gm_set_u16(R(3) - 32768, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(5) + 3;
            R(7) = R(5) - 32;
            R(0) = rotl32(R(3), 30) & 0x3FFFFFFFu;
            cr_cmp_u(ctx, 0, R(0), 0x8u);
            if (CR_BIT(ctx, 1)) {
                cr_cmp_u(ctx, 0, R(3), 0x3u);
                R(0) = 0;
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_u(ctx, 0, R(5), R(3));
                    if (!CR_BIT(ctx, 1)) R(0) = 1;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(7) + 31;
                    R(4) = 0;
                    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                    R(3) = 0xCC010000u;
                    ctx->ctr = R(0);
                    cr_cmp_u(ctx, 0, R(7), 0x0u);
                    if (CR_BIT(ctx, 1)) {
                        for (;;) {
                            gm_set_u32(R(3) - 32768, R(4));
                            R(6) = R(6) + 32;
                            gm_set_u32(R(3) - 32768, R(4));
                            gm_set_u32(R(3) - 32768, R(4));
                            gm_set_u32(R(3) - 32768, R(4));
                            gm_set_u32(R(3) - 32768, R(4));
                            gm_set_u32(R(3) - 32768, R(4));
                            gm_set_u32(R(3) - 32768, R(4));
                            gm_set_u32(R(3) - 32768, R(4));
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                    }
                }
            }
            R(0) = R(5) + 3;
            R(4) = 0;
            R(0) = R(0) - R(6);
            R(3) = 0xCC010000u;
            R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
            ctx->ctr = R(0);
            cr_cmp_u(ctx, 0, R(6), R(5));
            if (CR_BIT(ctx, 0)) {
                for (;;) {
                    gm_set_u32(R(3) - 32768, R(4));
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
        R(0) = 1;
        gm_set_u16(R(31) + 2, R(0));
    }
    R(3) = 0xCC010000u;
    R(0) = R(29) |R(28);
    gm_set_u8(R(3) - 32768, R(0));
    gm_set_u16(R(3) - 32768, R(30));
}

/* 0x801C56C0 fn_801C56C0 - __GXSendFlushPrim (by use): a dummy primitive that fills the vertex cache (GXCallDisplayList's flush)
   called by: GXCallDisplayList */
static void gx_send_flush_prim(GM_CTX) {
    R(6) = gm_u32(__GXDATA);
    R(3) = 0xCC010000u;
    R(0) = 152;
    R(7) = 0;
    R(5) = gm_u16(R(6) + 4);
    R(4) = gm_u16(R(6) + 6);
    R(8) = (int32_t)R(5) * (int32_t)R(4);
    CR0(ctx, R(8));
    gm_set_u8(R(3) - 32768, R(0));
    R(0) = gm_u16(R(6) + 4);
    gm_set_u16(R(3) - 32768, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(8) + 3;
        R(5) = R(8) - 32;
        R(0) = rotl32(R(3), 30) & 0x3FFFFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x8u);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_u(ctx, 0, R(3), 0x3u);
            R(0) = 0;
            if (!CR_BIT(ctx, 0)) {
                cr_cmp_u(ctx, 0, R(8), R(3));
                if (!CR_BIT(ctx, 1)) R(0) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(5) + 31;
                R(4) = 0;
                R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                R(3) = 0xCC010000u;
                ctx->ctr = R(0);
                cr_cmp_u(ctx, 0, R(5), 0x0u);
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        gm_set_u32(R(3) - 32768, R(4));
                        R(7) = R(7) + 32;
                        gm_set_u32(R(3) - 32768, R(4));
                        gm_set_u32(R(3) - 32768, R(4));
                        gm_set_u32(R(3) - 32768, R(4));
                        gm_set_u32(R(3) - 32768, R(4));
                        gm_set_u32(R(3) - 32768, R(4));
                        gm_set_u32(R(3) - 32768, R(4));
                        gm_set_u32(R(3) - 32768, R(4));
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(0) = R(8) + 3;
        R(4) = 0;
        R(0) = R(0) - R(7);
        R(3) = 0xCC010000u;
        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
        ctx->ctr = R(0);
        cr_cmp_u(ctx, 0, R(7), R(8));
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                gm_set_u32(R(3) - 32768, R(4));
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    R(0) = 1;
                    gm_set_u16(R(6) + 2, R(0));
                    return;
                }
                GM_LOOP();
            }
        }
    }
    R(0) = 1;
    gm_set_u16(R(6) + 2, R(0));
}

/* 0x801C57A0 GXSetLineWidth - GXSetLineWidth(width, texOffsets)
   called by: __GXInitGX, hle_fn_80171680, hle_fn_8017F0B0, fn_802A2310[hooked], gm_nw4r_lyt_ef.c */
static void gx_set_line_width(GM_CTX) {
    R(8) = gm_u32(__GXDATA);
    R(5) = 0xCC010000u;
    R(6) = 97;
    R(0) = 0;
    R(7) = gm_u32(R(8) + 124);
    R(7) = (rotl32(R(3), 0) & 0xFFu) | (R(7) & ~0xFFu);
    R(7) = (rotl32(R(4), 16) & 0x70000u) | (R(7) & ~0x70000u);
    gm_set_u32(R(8) + 124, R(7));
    gm_set_u8(R(5) - 32768, R(6));
    R(3) = gm_u32(R(8) + 124);
    gm_set_u32(R(5) - 32768, R(3));
    gm_set_u16(R(8) + 2, R(0));
}

/* 0x801C57E0 GXSetPointSize - GXSetPointSize(size, texOffsets)
   called by: __GXInitGX, fn_802A2940[hooked], gm_nw4r_lyt_ef.c */
static void gx_set_point_size(GM_CTX) {
    R(8) = gm_u32(__GXDATA);
    R(5) = 0xCC010000u;
    R(6) = 97;
    R(0) = 0;
    R(7) = gm_u32(R(8) + 124);
    R(7) = (rotl32(R(3), 8) & 0xFF00u) | (R(7) & ~0xFF00u);
    R(7) = (rotl32(R(4), 19) & 0x380000u) | (R(7) & ~0x380000u);
    gm_set_u32(R(8) + 124, R(7));
    gm_set_u8(R(5) - 32768, R(6));
    R(3) = gm_u32(R(8) + 124);
    gm_set_u32(R(5) - 32768, R(3));
    gm_set_u16(R(8) + 2, R(0));
}

/* 0x801C5820 fn_801C5820 - GXEnableTexOffsets(coord, line, point) (by use)
   called by: __GXInitGX, fn_8029ED70, fn_8029F7E0, fn_8029F900, fn_802A16D0, fn_802A1A20, fn_802A2310[hooked], fn_802A2940[hooked], ... (11 in all) */
static void gx_enable_tex_offsets(GM_CTX) {
    R(9) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = 0xCC010000u;
    R(3) = 97;
    R(8) = R(9) + R(0);
    R(0) = 0;
    R(7) = gm_u32(R(8) + 264);
    R(7) = (rotl32(R(4), 18) & 0x40000u) | (R(7) & ~0x40000u);
    R(7) = (rotl32(R(5), 19) & 0x80000u) | (R(7) & ~0x80000u);
    gm_set_u32(R(8) + 264, R(7));
    gm_set_u8(R(6) - 32768, R(3));
    R(3) = gm_u32(R(8) + 264);
    gm_set_u32(R(6) - 32768, R(3));
    gm_set_u16(R(9) + 2, R(0));
}

/* 0x801C5860 GXSetCullMode - GXSetCullMode(mode)
   called by: SetupLYTDrawing__Fv, __GXInitGX, draw__9dDvdErr_cFv, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, ... (60 in all) */
static void gx_set_cull_mode(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(5) = rotl32(R(3), 31) & 0x1u;
    R(5) = (rotl32(R(3), 1) & 0x2u) | (R(5) & ~0x2u);
    R(0) = gm_u32(R(4) + 596);
    R(0) = (rotl32(R(5), 14) & 0xC000u) | (R(0) & ~0xC000u);
    gm_set_u32(R(4) + 596, R(0));
    R(0) = gm_u32(R(4) + 1532);
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(4) + 1532, R(0));
}

/* 0x801C5890 fn_801C5890 - GXGetCullMode(*mode) (by use)
   called by: fn_80014380 */
static void gx_get_cull_mode(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(4) = gm_u32(R(4) + 596);
    R(0) = rotl32(R(4), 18) & 0x2u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
    R(0) = (rotl32(R(4), 19) & 0x2u) | (R(0) & ~0x2u);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x801C58B0 fn_801C58B0 - GXSetCoPlanar(enable) (by use)
   called by: __GXInitGX, fn_8029B420, fn_802BED10, fn_802D2730, gm_egg_core.c */
static void gx_set_coplanar(GM_CTX) {
    R(7) = gm_u32(__GXDATA);
    R(5) = 0xCC010000u;
    R(6) = 97;
    R(4) = 0xFE080000u;
    R(0) = gm_u32(R(7) + 596);
    R(0) = (rotl32(R(3), 19) & 0x80000u) | (R(0) & ~0x80000u);
    gm_set_u32(R(7) + 596, R(0));
    R(0) = 0;
    gm_set_u8(R(5) - 32768, R(6));
    gm_set_u32(R(5) - 32768, R(4));
    gm_set_u8(R(5) - 32768, R(6));
    R(3) = gm_u32(R(7) + 596);
    gm_set_u32(R(5) - 32768, R(3));
    gm_set_u16(R(7) + 2, R(0));
}

/* 0x801C58F0 fn_801C58F0 - __GXSetGenMode (by use): the gen mode register to the fifo
   called by: __GXInitGX */
static void gx_set_gen_mode(GM_CTX) {
    R(4) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = 0;
    R(5) = gm_u32(__GXDATA);
    R(3) = gm_u32(R(5) + 596);
    gm_set_u32(R(4) - 32768, R(3));
    gm_set_u16(R(5) + 2, R(0));
}


/* ================================================================== GX: frame-buffer copies */

/* 0x801C5920 fn_801C5920 - GXSetDispCopySrc(left, top, w, h) (by use)
   called by: __GXInitGX, fn_802BBE30 */
static void gx_set_disp_copy_src(GM_CTX) {
    R(8) = gm_u32(__GXDATA);
    R(7) = 0;
    R(7) = (rotl32(R(3), 0) & 0x3FFu) | (R(7) & ~0x3FFu);
    R(0) = R(5) - 1;
    R(7) = (rotl32(R(4), 10) & 0xFFC00u) | (R(7) & ~0xFFC00u);
    R(4) = 73;
    R(3) = 0;
    R(3) = (rotl32(R(0), 0) & 0x3FFu) | (R(3) & ~0x3FFu);
    R(7) = (rotl32(R(4), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
    R(0) = R(6) - 1;
    gm_set_u32(R(8) + 560, R(7));
    R(3) = (rotl32(R(0), 10) & 0xFFC00u) | (R(3) & ~0xFFC00u);
    R(0) = 74;
    R(3) = (rotl32(R(0), 24) & 0xFF000000u) | (R(3) & ~0xFF000000u);
    gm_set_u32(R(8) + 564, R(3));
}

/* 0x801C59A0 GXSetDispCopyDst - GXSetDispCopyDst(w, h)
   called by: __GXInitGX, fn_802BBE30, gm_nw4r_g3d.c */
static void gx_set_disp_copy_dst(GM_CTX) {
    R(0) = rotl32(R(3), 1) & 0xFFFEu;
    R(4) = gm_u32(__GXDATA);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(0) = (uint32_t)(v_ >> 5); }
    R(3) = 0;
    R(3) = (rotl32(R(0), 0) & 0x3FFu) | (R(3) & ~0x3FFu);
    R(0) = 77;
    R(3) = (rotl32(R(0), 24) & 0xFF000000u) | (R(3) & ~0xFF000000u);
    gm_set_u32(R(4) + 568, R(3));
}

/* 0x801C59D0 GXSetTexCopyDst - GXSetTexCopyDst(w, h, fmt, mipmap)
   called by: fn_8008A380, fn_8008A8E0, fn_8010AD00, fn_80169440, fn_802C02C0, gm_d_bg_collision.c, gm_ead_lib.c, gm_nw4r_g3d.c */
static void gx_set_tex_copy_dst(GM_CTX) {
    I2_FN(0x801C59D0u);
    R(7) = gm_u32(__GXDATA);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 19);
    R(0) = 0;
    R(9) = R(3);
    R(8) = R(4);
    NV_R(31, R(5) & 0xFu);
    NV_R(30, R(6));
    gm_set_u8(R(7) + 592, R(0));
    if (CR_BIT(ctx, 2)) NV_R(31, 11);
    cr_cmp_u(ctx, 0, R(5), 0x3u);
    int go1 = 0;
    if (!CR_BIT(ctx, 1)) {
        go1 = 1;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 38);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 2;
            R(3) = gm_u32(R(7) + 588);
            R(3) = (rotl32(R(0), 15) & 0x18000u) | (R(3) & ~0x18000u);
            gm_set_u32(R(7) + 588, R(3));
            NV_R(29, R(7) + 588);
        } else {
            go1 = 1;
        }
    }
    if (go1) {
        R(0) = 3;
        R(3) = gm_u32(R(7) + 588);
        R(3) = (rotl32(R(0), 15) & 0x18000u) | (R(3) & ~0x18000u);
        gm_set_u32(R(7) + 588, R(3));
        NV_R(29, R(7) + 588);
    }
    R(0) = rotl32(R(5), 28) & 0x1u;
    gm_set_u8(R(7) + 592, R(0));
    R(3) = R(5);
    R(5) = R(8);
    R(0) = gm_u32(R(29) + 0);
    R(0) = (rotl32(R(31), 0) & 0x8u) | (R(0) & ~0x8u);
    NV_R(28, gm_u32(__GXDATA));
    R(4) = R(9);
    gm_set_u32(R(29) + 0, R(0));
    R(6) = R(1) + 16;
    R(7) = R(1) + 12;
    R(8) = R(1) + 8;
    BL(0x801C5A84u, hle_fn_801C6CD0);
    R(0) = 0;
    gm_set_u32(R(28) + 584, R(0));
    R(0) = 77;
    R(3) = 0;
    R(5) = gm_u32(R(1) + 16);
    R(4) = gm_u32(R(1) + 8);
    R(4) = (int32_t)R(5) * (int32_t)R(4);
    R(3) = (rotl32(R(4), 0) & 0x3FFu) | (R(3) & ~0x3FFu);
    R(3) = (rotl32(R(0), 24) & 0xFF000000u) | (R(3) & ~0xFF000000u);
    gm_set_u32(R(28) + 584, R(3));
    R(0) = gm_u32(R(29) + 0);
    R(0) = (rotl32(R(30), 9) & 0x200u) | (R(0) & ~0x200u);
    R(0) = (rotl32(R(31), 4) & 0x70u) | (R(0) & ~0x70u);
    gm_set_u32(R(29) + 0, R(0));
}

/* 0x801C5AE0 GXSetDispCopyFrame2Field - GXSetDispCopyFrame2Field(mode)
   called by: __GXInitGX */
static void gx_set_disp_copy_frame2field(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(4) + 572);
    R(0) = (rotl32(R(3), 12) & 0x3000u) | (R(0) & ~0x3000u);
    gm_set_u32(R(4) + 572, R(0));
    R(0) = gm_u32(R(4) + 588);
    R(0) = R(0) & 0xFFFFCFFFu;
    gm_set_u32(R(4) + 588, R(0));
}

/* 0x801C5B00 GXSetCopyClamp - GXSetCopyClamp(clamp)
   called by: __GXInitGX, fn_8008A380, fn_802C02C0, gm_nw4r_g3d.c */
static void gx_set_copy_clamp(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(4) + 572);
    R(0) = (rotl32(R(3), 0) & 0x1u) | (R(0) & ~0x1u);
    R(0) = (rotl32(R(3), 0) & 0x2u) | (R(0) & ~0x2u);
    gm_set_u32(R(4) + 572, R(0));
    R(0) = gm_u32(R(4) + 588);
    R(0) = (rotl32(R(3), 0) & 0x1u) | (R(0) & ~0x1u);
    R(0) = (rotl32(R(3), 0) & 0x2u) | (R(0) & ~0x2u);
    gm_set_u32(R(4) + 588, R(0));
}

/* 0x801C5B30 fn_801C5B30 - GXGetNumXfbLines(efbHeight, yScale) (by use)
   called by: fn_802BBE30 */
static void gx_get_num_xfb_lines(GM_CTX) {
    I2_FN(0x801C5B30u);
    LFS(0, F_256);
    FS(1, F(0) / F(1));
    NV_R(31, R(3));
    BL(0x801C5B50u, hle___cvt_fp2unsigned);
    R(0) = R(31) - 1;
    R(4) = R(3) & 0x1FFu;
    R(0) = rotl32(R(0), 8) & 0xFFFFFF00u;
    R(3) = divwu(R(0), R(4));
    R(0) = R(4) - 129;
    cr_cmp_u(ctx, 0, R(0), 0x7Eu);
    R(3) = R(3) + 1;
    if (!CR_BIT(ctx, 1)) {
        for (;;) {
            R(0) = R(4) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(4) = rotl32(R(4), 31) & 0x7FFFFFFFu;
        }
        R(0) = divwu(R(31), R(4));
        R(0) = (int32_t)R(0) * (int32_t)R(4);
        R(0) = R(31) - R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) R(3) = R(3) + 1;
    }
    cr_cmp_u(ctx, 0, R(3), 0x400u);
    if (CR_BIT(ctx, 1)) R(3) = 1024;
    R(3) = R(3) & 0xFFFFu;
}

/* 0x801C5BC0 fn_801C5BC0 - GXGetYScaleFactor(efbHeight, xfbHeight) (by use): the scale that gives exactly that many lines (searched)
   called by: fn_802BBE30 */
static void gx_get_y_scale_factor(GM_CTX) {
    I2_FN(0x801C5BC0u);
    { uint32_t ea_ = (uint32_t)(D_U2F_E1B8); ctx->f[3].u = ld64(base, ea_); }
    R(0) = 0x43300000u;
    LFS(0, F_256);
    gm_set_u32(R(1) + 8, R(0));
    gm_set_u32(R(1) + 12, R(4));
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 16, R(0));
    FS(2, F(1) - F(3));
    gm_set_u32(R(1) + 20, R(3));
    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
    FS(1, F(1) - F(3));
    FS(28, F(2) / F(1));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(30, R(29));
    FS(1, F(0) / F(28));
    BL(0x801C5C40u, hle___cvt_fp2unsigned);
    R(0) = R(28) - 1;
    R(4) = R(3) & 0x1FFu;
    NV_R(31, rotl32(R(0), 8) & 0xFFFFFF00u);
    R(3) = divwu(R(31), R(4));
    R(0) = R(4) - 129;
    cr_cmp_u(ctx, 0, R(0), 0x7Eu);
    R(3) = R(3) + 1;
    if (!CR_BIT(ctx, 1)) {
        for (;;) {
            R(0) = R(4) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(4) = rotl32(R(4), 31) & 0x7FFFFFFFu;
        }
        R(0) = divwu(R(28), R(4));
        R(0) = (int32_t)R(0) * (int32_t)R(4);
        R(0) = R(28) - R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) R(3) = R(3) + 1;
    }
    cr_cmp_u(ctx, 0, R(3), 0x400u);
    if (CR_BIT(ctx, 1)) R(3) = 1024;
    { uint32_t ea_ = (uint32_t)(D_U2F_E1B8); ctx->f[31].u = ld64(base, ea_); }
    LFS(30, F_256);
    for (;;) {
        cr_cmp_u(ctx, 0, R(3), R(29));
        if (!CR_BIT(ctx, 1)) break;
        GM_LOOP();
        gm_set_u32(R(1) + 20, R(28));
        NV_R(30, R(30) - 1);
        gm_set_u32(R(1) + 12, R(30));
        { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
        FS(0, F(0) - F(31));
        FS(1, F(1) - F(31));
        FS(28, F(1) / F(0));
        FS(1, F(30) / F(28));
        BL(0x801C5CC8u, hle___cvt_fp2unsigned);
        R(4) = R(3) & 0x1FFu;
        R(3) = divwu(R(31), R(4));
        R(0) = R(4) - 129;
        cr_cmp_u(ctx, 0, R(0), 0x7Eu);
        R(3) = R(3) + 1;
        if (!CR_BIT(ctx, 1)) {
            for (;;) {
                R(0) = R(4) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(4) = rotl32(R(4), 31) & 0x7FFFFFFFu;
            }
            R(0) = divwu(R(28), R(4));
            R(0) = (int32_t)R(0) * (int32_t)R(4);
            R(0) = R(28) - R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) R(3) = R(3) + 1;
        }
        cr_cmp_u(ctx, 0, R(3), 0x400u);
        if (!CR_BIT(ctx, 1)) continue;
        R(3) = 1024;
    }
    FMR(29, 28);
    { uint32_t ea_ = (uint32_t)(D_U2F_E1B8); ctx->f[30].u = ld64(base, ea_); }
    LFS(31, F_256);
    for (;;) {
        cr_cmp_u(ctx, 0, R(3), R(29));
        if (!CR_BIT(ctx, 0)) {
            FMR(1, 29);
            return;
        }
        GM_LOOP();
        gm_set_u32(R(1) + 20, R(28));
        NV_R(30, R(30) + 1);
        FMR(29, 28);
        gm_set_u32(R(1) + 12, R(30));
        { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
        FS(0, F(0) - F(30));
        FS(1, F(1) - F(30));
        FS(28, F(1) / F(0));
        FS(1, F(31) / F(28));
        BL(0x801C5D58u, hle___cvt_fp2unsigned);
        R(4) = R(3) & 0x1FFu;
        R(3) = divwu(R(31), R(4));
        R(0) = R(4) - 129;
        cr_cmp_u(ctx, 0, R(0), 0x7Eu);
        R(3) = R(3) + 1;
        if (!CR_BIT(ctx, 1)) {
            for (;;) {
                R(0) = R(4) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(4) = rotl32(R(4), 31) & 0x7FFFFFFFu;
            }
            R(0) = divwu(R(28), R(4));
            R(0) = (int32_t)R(0) * (int32_t)R(4);
            R(0) = R(28) - R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) R(3) = R(3) + 1;
        }
        cr_cmp_u(ctx, 0, R(3), 0x400u);
        if (!CR_BIT(ctx, 1)) continue;
        R(3) = 1024;
    }
}

/* 0x801C5DF0 fn_801C5DF0 - GXSetDispCopyYScale(scale) (by use): returns the lines it gives
   called by: __GXInitGX, fn_802BBE30 */
static void gx_set_disp_copy_y_scale(GM_CTX) {
    I2_FN(0x801C5DF0u);
    LFS(0, F_256);
    FS(1, F(0) / F(1));
    BL(0x801C5E08u, hle___cvt_fp2unsigned);
    R(4) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(4) - 32768, R(0));
    R(6) = 0;
    R(5) = 78;
    R(8) = R(3) & 0x1FFu;
    R(6) = (rotl32(R(3), 0) & 0x1FFu) | (R(6) & ~0x1FFu);
    R(7) = gm_u32(__GXDATA);
    R(6) = (rotl32(R(5), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    gm_set_u32(R(4) - 32768, R(6));
    R(3) = 0;
    R(0) = R(8) - 129;
    gm_set_u16(R(7) + 2, R(3));
    { uint32_t a_ = R(8); R(4) = 0x100u - a_; ctx->xer_ca = 0x100u >= a_; }
    R(3) = R(8) - 256;
    cr_cmp_u(ctx, 0, R(0), 0x7Eu);
    R(3) = R(4) |R(3);
    R(0) = gm_u32(R(7) + 572);
    R(0) = (rotl32(R(3), 11) & 0x400u) | (R(0) & ~0x400u);
    gm_set_u32(R(7) + 572, R(0));
    R(0) = gm_u32(R(7) + 564);
    R(3) = rotl32(R(0), 22) & 0x3FFu;
    R(4) = R(3) + 1;
    R(0) = R(4) - 1;
    R(0) = rotl32(R(0), 8) & 0xFFFFFF00u;
    R(3) = divwu(R(0), R(8));
    R(3) = R(3) + 1;
    if (!CR_BIT(ctx, 1)) {
        for (;;) {
            R(0) = R(8) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(8) = rotl32(R(8), 31) & 0x7FFFFFFFu;
        }
        R(0) = divwu(R(4), R(8));
        R(0) = (int32_t)R(0) * (int32_t)R(8);
        R(0) = R(4) - R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) R(3) = R(3) + 1;
    }
    cr_cmp_u(ctx, 0, R(3), 0x400u);
    if (CR_BIT(ctx, 1)) R(3) = 1024;
}

/* 0x801C5EC0 fn_801C5EC0 - GXSetCopyClear(color, z) (by use)
   called by: __GXInitGX, fn_8008A380, fn_8008A8E0, fn_802BAED0, fn_802C02C0, gm_d_bg_collision.c */
static void gx_set_copy_clear(GM_CTX) {
    R(0) = gm_u8(R(3) + 0);
    R(8) = 0;
    R(6) = gm_u8(R(3) + 3);
    R(9) = 0xCC010000u;
    R(10) = 97;
    R(8) = (rotl32(R(0), 0) & 0xFFu) | (R(8) & ~0xFFu);
    gm_set_u8(R(9) - 32768, R(10));
    R(0) = 79;
    R(8) = (rotl32(R(6), 8) & 0xFF00u) | (R(8) & ~0xFF00u);
    R(5) = 0;
    R(8) = (rotl32(R(0), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
    gm_set_u32(R(9) - 32768, R(8));
    R(5) = (rotl32(R(4), 0) & 0xFFFFFFu) | (R(5) & ~0xFFFFFFu);
    R(0) = 81;
    R(8) = gm_u8(R(3) + 2);
    R(7) = 0;
    R(6) = gm_u8(R(3) + 1);
    R(5) = (rotl32(R(0), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    R(4) = 80;
    R(7) = (rotl32(R(8), 0) & 0xFFu) | (R(7) & ~0xFFu);
    R(7) = (rotl32(R(6), 8) & 0xFF00u) | (R(7) & ~0xFF00u);
    gm_set_u8(R(9) - 32768, R(10));
    R(7) = (rotl32(R(4), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
    R(3) = gm_u32(__GXDATA);
    gm_set_u32(R(9) - 32768, R(7));
    R(0) = 0;
    gm_set_u8(R(9) - 32768, R(10));
    gm_set_u32(R(9) - 32768, R(5));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C5F40 GXSetCopyFilter - GXSetCopyFilter(aa, samples, vf, filter)
   called by: __GXInitGX, fn_8008A380, fn_8008A8E0, fn_8010AD00, fn_80169440, fn_802BAED0, fn_802C02C0, gm_d_bg_collision.c, ... (10 in all) */
static void gx_set_copy_filter(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(8) = 0x1660000u;
        R(3) = 0x2660000u;
        R(7) = 0x3660000u;
        R(4) = 0x4660000u;
        R(0) = R(8) + 26214;
        R(3) = R(3) + 26214;
        R(7) = R(7) + 26214;
        R(8) = R(4) + 26214;
    } else {
        R(8) = gm_u8(R(4) + 0);
        R(0) = 0;
        R(10) = gm_u8(R(4) + 1);
        R(3) = 0;
        R(0) = (rotl32(R(8), 0) & 0xFu) | (R(0) & ~0xFu);
        R(7) = gm_u8(R(4) + 6);
        R(0) = (rotl32(R(10), 4) & 0xF0u) | (R(0) & ~0xF0u);
        R(8) = gm_u8(R(4) + 12);
        R(3) = (rotl32(R(7), 0) & 0xFu) | (R(3) & ~0xFu);
        R(7) = 0;
        R(7) = (rotl32(R(8), 0) & 0xFu) | (R(7) & ~0xFu);
        R(10) = gm_u8(R(4) + 13);
        R(11) = gm_u8(R(4) + 7);
        R(8) = 0;
        R(7) = (rotl32(R(10), 4) & 0xF0u) | (R(7) & ~0xF0u);
        R(10) = gm_u8(R(4) + 2);
        R(9) = gm_u8(R(4) + 18);
        R(3) = (rotl32(R(11), 4) & 0xF0u) | (R(3) & ~0xF0u);
        R(0) = (rotl32(R(10), 8) & 0xF00u) | (R(0) & ~0xF00u);
        R(10) = gm_u8(R(4) + 14);
        R(8) = (rotl32(R(9), 0) & 0xFu) | (R(8) & ~0xFu);
        R(9) = gm_u8(R(4) + 19);
        R(7) = (rotl32(R(10), 8) & 0xF00u) | (R(7) & ~0xF00u);
        R(10) = gm_u8(R(4) + 3);
        R(8) = (rotl32(R(9), 4) & 0xF0u) | (R(8) & ~0xF0u);
        R(9) = gm_u8(R(4) + 20);
        R(0) = (rotl32(R(10), 12) & 0xF000u) | (R(0) & ~0xF000u);
        R(10) = gm_u8(R(4) + 15);
        R(8) = (rotl32(R(9), 8) & 0xF00u) | (R(8) & ~0xF00u);
        R(9) = gm_u8(R(4) + 21);
        R(7) = (rotl32(R(10), 12) & 0xF000u) | (R(7) & ~0xF000u);
        R(10) = gm_u8(R(4) + 4);
        R(11) = gm_u8(R(4) + 8);
        R(8) = (rotl32(R(9), 12) & 0xF000u) | (R(8) & ~0xF000u);
        R(0) = (rotl32(R(10), 16) & 0xF0000u) | (R(0) & ~0xF0000u);
        R(10) = gm_u8(R(4) + 16);
        R(9) = gm_u8(R(4) + 22);
        R(3) = (rotl32(R(11), 8) & 0xF00u) | (R(3) & ~0xF00u);
        R(11) = gm_u8(R(4) + 9);
        R(7) = (rotl32(R(10), 16) & 0xF0000u) | (R(7) & ~0xF0000u);
        R(10) = gm_u8(R(4) + 5);
        R(8) = (rotl32(R(9), 16) & 0xF0000u) | (R(8) & ~0xF0000u);
        R(9) = gm_u8(R(4) + 17);
        R(3) = (rotl32(R(11), 12) & 0xF000u) | (R(3) & ~0xF000u);
        R(11) = gm_u8(R(4) + 10);
        R(0) = (rotl32(R(10), 20) & 0xF00000u) | (R(0) & ~0xF00000u);
        R(10) = gm_u8(R(4) + 11);
        R(7) = (rotl32(R(9), 20) & 0xF00000u) | (R(7) & ~0xF00000u);
        R(4) = gm_u8(R(4) + 23);
        R(9) = 1;
        R(3) = (rotl32(R(11), 16) & 0xF0000u) | (R(3) & ~0xF0000u);
        R(3) = (rotl32(R(10), 20) & 0xF00000u) | (R(3) & ~0xF00000u);
        R(8) = (rotl32(R(4), 20) & 0xF00000u) | (R(8) & ~0xF00000u);
        R(0) = (rotl32(R(9), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
        R(10) = 2;
        R(9) = 3;
        R(4) = 4;
        R(3) = (rotl32(R(10), 24) & 0xFF000000u) | (R(3) & ~0xFF000000u);
        R(7) = (rotl32(R(9), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
        R(8) = (rotl32(R(4), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
    }
    R(9) = 0xCC010000u;
    R(10) = 97;
    gm_set_u8(R(9) - 32768, R(10));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(4) = 83;
    R(11) = 0;
    gm_set_u32(R(9) - 32768, R(0));
    R(0) = 84;
    R(12) = 0;
    R(11) = (rotl32(R(4), 24) & 0xFF000000u) | (R(11) & ~0xFF000000u);
    gm_set_u8(R(9) - 32768, R(10));
    R(12) = (rotl32(R(0), 24) & 0xFF000000u) | (R(12) & ~0xFF000000u);
    gm_set_u32(R(9) - 32768, R(3));
    gm_set_u8(R(9) - 32768, R(10));
    gm_set_u32(R(9) - 32768, R(7));
    gm_set_u8(R(9) - 32768, R(10));
    gm_set_u32(R(9) - 32768, R(8));
    if (CR_BIT(ctx, 2)) {
        R(3) = 21;
        R(11) = R(11) & 0xFFFFF000u;
        R(12) = (rotl32(R(3), 0) & 0x3Fu) | (R(12) & ~0x3Fu);
        R(0) = 22;
        R(11) = (rotl32(R(3), 12) & 0x3F000u) | (R(11) & ~0x3F000u);
        R(11) = (rotl32(R(0), 18) & 0xFC0000u) | (R(11) & ~0xFC0000u);
        R(12) = R(12) & 0xFFFC003Fu;
    } else {
        R(4) = gm_u8(R(6) + 0);
        R(0) = gm_u8(R(6) + 4);
        R(11) = (rotl32(R(4), 0) & 0x3Fu) | (R(11) & ~0x3Fu);
        R(3) = gm_u8(R(6) + 1);
        R(12) = (rotl32(R(0), 0) & 0x3Fu) | (R(12) & ~0x3Fu);
        R(5) = gm_u8(R(6) + 2);
        R(11) = (rotl32(R(3), 6) & 0xFC0u) | (R(11) & ~0xFC0u);
        R(3) = gm_u8(R(6) + 5);
        R(4) = gm_u8(R(6) + 3);
        R(11) = (rotl32(R(5), 12) & 0x3F000u) | (R(11) & ~0x3F000u);
        R(0) = gm_u8(R(6) + 6);
        R(12) = (rotl32(R(3), 6) & 0xFC0u) | (R(12) & ~0xFC0u);
        R(11) = (rotl32(R(4), 18) & 0xFC0000u) | (R(11) & ~0xFC0000u);
        R(12) = (rotl32(R(0), 12) & 0x3F000u) | (R(12) & ~0x3F000u);
    }
    R(4) = 0xCC010000u;
    R(5) = 97;
    gm_set_u8(R(4) - 32768, R(5));
    R(0) = 0;
    R(3) = gm_u32(__GXDATA);
    gm_set_u32(R(4) - 32768, R(11));
    gm_set_u8(R(4) - 32768, R(5));
    gm_set_u32(R(4) - 32768, R(12));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C6130 GXSetDispCopyGamma - GXSetDispCopyGamma(gamma)
   called by: __GXInitGX, hle_fn_80175170, rt_gx.c */
static void gx_set_disp_copy_gamma(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(4) + 572);
    R(0) = (rotl32(R(3), 7) & 0x180u) | (R(0) & ~0x180u);
    gm_set_u32(R(4) + 572, R(0));
}

/* 0x801C6290 GXCopyTex - GXCopyTex(dst, clear)
   called by: fn_8008A380, fn_8008A8E0, fn_8010AD00, fn_80169440, fn_802C02C0, gm_ead_lib.c, gm_nw4r_g3d.c, rt_gx.c */
static void gx_copy_tex(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(7) = gm_u32(__GXDATA);
        R(5) = 0xCC010000u;
        R(0) = 97;
        R(6) = gm_u32(R(7) + 552);
        gm_set_u8(R(5) - 32768, R(0));
        R(6) = R(6) | 0xFu;
        gm_set_u32(R(5) - 32768, R(6));
        R(6) = gm_u32(R(7) + 544);
        gm_set_u8(R(5) - 32768, R(0));
        R(0) = R(6) & 0xFFFFFFFCu;
        gm_set_u32(R(5) - 32768, R(0));
    }
    R(9) = gm_u32(__GXDATA);
    R(11) = 0;
    R(0) = gm_u8(R(9) + 592);
    R(6) = gm_u32(R(9) + 556);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(6) & 0x7u;
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 3;
            R(11) = 1;
            R(6) = (rotl32(R(0), 0) & 0x7u) | (R(6) & ~0x7u);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int go1 = 0;
    if (!CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        R(0) = R(6) & 0x7u;
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (CR_BIT(ctx, 2)) go1 = 1;
    }
    if (go1) {
        R(0) = rotl32(R(6), 26) & 0x1u;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(11) = 1;
            R(6) = R(6) & 0xFFFFFFBFu;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0xCC010000u;
        R(0) = 97;
        gm_set_u8(R(5) - 32768, R(0));
        gm_set_u32(R(5) - 32768, R(6));
    }
    R(7) = 0xCC010000u;
    R(8) = 97;
    gm_set_u8(R(7) - 32768, R(8));
    R(5) = 0;
    R(10) = gm_u32(__GXDATA);
    R(5) = (rotl32(R(3), 27) & 0xFFFFFFu) | (R(5) & ~0xFFFFFFu);
    R(3) = 75;
    R(0) = 82;
    R(6) = gm_u32(R(10) + 576);
    R(5) = (rotl32(R(3), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    gm_set_u32(R(7) - 32768, R(6));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u8(R(7) - 32768, R(8));
    R(3) = gm_u32(R(10) + 580);
    gm_set_u32(R(7) - 32768, R(3));
    gm_set_u8(R(7) - 32768, R(8));
    R(3) = gm_u32(R(10) + 584);
    gm_set_u32(R(7) - 32768, R(3));
    gm_set_u8(R(7) - 32768, R(8));
    gm_set_u32(R(7) - 32768, R(5));
    R(3) = gm_u32(R(10) + 588);
    R(3) = (rotl32(R(4), 11) & 0x800u) | (R(3) & ~0x800u);
    R(3) = R(3) & 0xFFFFBFFFu;
    R(3) = (rotl32(R(0), 24) & 0xFF000000u) | (R(3) & ~0xFF000000u);
    gm_set_u32(R(10) + 588, R(3));
    gm_set_u8(R(7) - 32768, R(8));
    R(0) = gm_u32(R(10) + 588);
    gm_set_u32(R(7) - 32768, R(0));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u8(R(7) - 32768, R(8));
        R(0) = gm_u32(R(10) + 552);
        gm_set_u32(R(7) - 32768, R(0));
        gm_set_u8(R(7) - 32768, R(8));
        R(0) = gm_u32(R(10) + 544);
        gm_set_u32(R(7) - 32768, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0xCC010000u;
        R(0) = 97;
        gm_set_u8(R(3) - 32768, R(0));
        R(0) = gm_u32(R(9) + 556);
        gm_set_u32(R(3) - 32768, R(0));
    }
    R(0) = 0;
    gm_set_u16(R(9) + 2, R(0));
}

/* 0x801C63F0 fn_801C63F0 - GXClearBoundingBox (by use)
   called by: __GXInitGX */
static void gx_clear_bounding_box(GM_CTX) {
    R(5) = 0xCC010000u;
    R(6) = 97;
    gm_set_u8(R(5) - 32768, R(6));
    R(3) = 0x55000000u;
    R(0) = R(3) + 1023;
    gm_set_u32(R(5) - 32768, R(0));
    R(3) = 0x56000000u;
    R(4) = R(3) + 1023;
    R(3) = gm_u32(__GXDATA);
    gm_set_u8(R(5) - 32768, R(6));
    R(0) = 0;
    gm_set_u32(R(5) - 32768, R(4));
    gm_set_u16(R(3) + 2, R(0));
}


/* ================================================================== GX: lights and channels */

/* 0x801C6430 GXInitLightAttn - GXInitLightAttn(obj, a0, a1, a2, k0, k1, k2)
   called by: fn_8025F630, fn_8025F6D0, fn_802C9F40, gm_nw4r_g3d.c, gm_nw4r_g3d_core.c */
static void gx_init_light_attn(GM_CTX) {
    STFS(R(3) + 16, 1);
    STFS(R(3) + 20, 2);
    STFS(R(3) + 24, 3);
    STFS(R(3) + 28, 4);
    STFS(R(3) + 32, 5);
    STFS(R(3) + 36, 6);
}

/* 0x801C6450 fn_801C6450 - GXInitLightAttnA(obj, a0, a1, a2) (by use)
   called by: fn_8025F530, fn_802C9F40 */
static void gx_init_light_attn_a(GM_CTX) {
    STFS(R(3) + 16, 1);
    STFS(R(3) + 20, 2);
    STFS(R(3) + 24, 3);
}

/* 0x801C6460 fn_801C6460 - GXInitLightAttnK(obj, k0, k1, k2) (by use)
   called by: fn_8025F5B0, fn_802C9F40 */
static void gx_init_light_attn_k(GM_CTX) {
    STFS(R(3) + 28, 1);
    STFS(R(3) + 32, 2);
    STFS(R(3) + 36, 3);
}

/* 0x801C6470 GXInitLightSpot - GXInitLightSpot(obj, cutoff, func)
   called by: fn_8025F4F0, fn_8025F6D0, fn_802C9F40, gm_nw4r_g3d.c, gm_nw4r_g3d_core.c */
static void gx_init_light_spot(GM_CTX) {
    I2_FN(0x801C6470u);
    LFS(0, F_0_E1C0);
    cr_fcmp(ctx, 0, F(1), F(0));
    NV_R(31, R(4));
    NV_R(30, R(3));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0);
    } else {
        LFS(0, F_90);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) NV_R(31, 0);
    }
    LFS(2, F_3_14159);
    LFS(0, F_180);
    FS(1, F(2) * F(1));
    FS(1, F(1) / F(0));
    BL(0x801C64C0u, hle_cos);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    F(5) = frsp(F(1));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_M1000);
        LFS(1, F_1000);
        FS(3, F(0) * F(5));
        LFS(6, F_0_E1C0);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 2);
        if (CR_BIT(ctx, 2)) {
            LFS(2, F_1_E1D8);
            ctx->f[0].u = ctx->f[5].u ^ 0x8000000000000000ull;
            LFS(6, F_0_E1C0);
            FS(1, F(2) - F(5));
            FS(1, F(2) / F(1));
            FS(3, F(0) * F(1));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 3);
            if (CR_BIT(ctx, 2)) {
                LFS(2, F_1_E1D8);
                ctx->f[0].u = ctx->f[5].u ^ 0x8000000000000000ull;
                LFS(3, F_0_E1C0);
                FS(1, F(2) - F(5));
                FS(6, F(2) / F(1));
                FS(1, F(0) * F(6));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                if (CR_BIT(ctx, 2)) {
                    LFS(3, F_1_E1D8);
                    LFS(1, F_2_E1DC);
                    FS(2, F(3) - F(5));
                    FS(0, F(5) - F(1));
                    FS(2, F(2) * F(2));
                    FS(0, F(5) * F(0));
                    FS(2, F(3) / F(2));
                    FS(3, F(2) * F(0));
                    FS(1, F(1) * F(2));
                    ctx->f[6].u = ctx->f[2].u ^ 0x8000000000000000ull;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 5);
                    if (CR_BIT(ctx, 2)) {
                        LFS(4, F_1_E1D8);
                        LFS(0, F_4);
                        FS(3, F(4) - F(5));
                        LFS(2, F_M4);
                        FS(1, F(4) + F(5));
                        FS(3, F(3) * F(3));
                        FS(0, F(0) * F(1));
                        FS(1, F(4) / F(3));
                        FS(6, F(2) * F(1));
                        FS(1, F(0) * F(1));
                        FS(3, F(6) * F(5));
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(31), 6);
                        if (CR_BIT(ctx, 2)) {
                            LFS(4, F_1_E1D8);
                            LFS(0, F_2_E1DC);
                            FS(3, F(4) - F(5));
                            LFS(1, F_4);
                            FS(2, F(0) * F(5));
                            LFS(0, F_M2);
                            FS(1, F(1) * F(5));
                            FS(3, F(3) * F(3));
                            FS(2, F(2) * F(5));
                            FS(3, F(4) / F(3));
                            FS(2, F(3) * F(2));
                            FS(1, F(1) * F(3));
                            FS(6, F(0) * F(3));
                            FS(3, F(4) - F(2));
                        } else {
                            LFS(1, F_0_E1C0);
                            LFS(3, F_1_E1D8);
                            FMR(6, 1);
                        }
                    }
                }
            }
        }
    }
    STFS(R(30) + 16, 3);
    STFS(R(30) + 20, 1);
    STFS(R(30) + 24, 6);
}

/* 0x801C6610 GXInitLightDistAttn - GXInitLightDistAttn(obj, refDist, refBright, func)
   called by: fn_8025F570, fn_8025F6D0, fn_802C9F40, gm_nw4r_g3d.c, gm_nw4r_g3d_core.c */
static void gx_init_light_dist_attn(GM_CTX) {
    LFS(0, F_0_E1C0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) R(4) = 0;
    LFS(0, F_0_E1C0);
    cr_fcmp(ctx, 0, F(2), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
    } else {
        LFS(0, F_1_E1D8);
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) R(4) = 0;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(5, F_1_E1D8);
        FS(0, F(2) * F(1));
        LFS(4, F_0_E1C0);
        FS(1, F(5) - F(2));
        FS(3, F(1) / F(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
        if (CR_BIT(ctx, 2)) {
            LFS(5, F_1_E1D8);
            FS(3, F(2) * F(1));
            LFS(4, F_0_5_E1EC);
            FS(2, F(5) - F(2));
            FS(0, F(1) * F(3));
            FS(1, F(4) * F(2));
            FS(3, F(1) / F(3));
            FS(4, F(1) / F(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
            if (CR_BIT(ctx, 2)) {
                FS(0, F(2) * F(1));
                LFS(5, F_1_E1D8);
                LFS(3, F_0_E1C0);
                FS(2, F(5) - F(2));
                FS(0, F(1) * F(0));
                FS(4, F(2) / F(0));
            } else {
                LFS(3, F_0_E1C0);
                LFS(5, F_1_E1D8);
                FMR(4, 3);
            }
        }
    }
    STFS(R(3) + 28, 5);
    STFS(R(3) + 32, 3);
    STFS(R(3) + 36, 4);
}

/* 0x801C66E0 GXInitLightPos - GXInitLightPos(obj, x, y, z)
   called by: fn_8025F470, fn_8025F6D0, fn_8025FC30, fn_802C9F40, gm_nw4r_g3d.c */
static void gx_init_light_pos(GM_CTX) {
    STFS(R(3) + 40, 1);
    STFS(R(3) + 44, 2);
    STFS(R(3) + 48, 3);
}

/* 0x801C66F0 fn_801C66F0 - GXGetLightPos(obj, *x, *y, *z) (by use)
   called by: fn_8025F690, fn_8025FC30, gm_nw4r_g3d_core.c */
static void gx_get_light_pos(GM_CTX) {
    LFS(0, R(3) + 40);
    STFS(R(4) + 0, 0);
    LFS(0, R(3) + 44);
    STFS(R(5) + 0, 0);
    LFS(0, R(3) + 48);
    STFS(R(6) + 0, 0);
}

/* 0x801C6710 GXInitLightDir - GXInitLightDir(obj, nx, ny, nz): stored negated
   called by: fn_8025F4B0, fn_8025F5F0, fn_8025F6D0, fn_8025FC30, fn_802C9F40, gm_nw4r_g3d.c, gm_nw4r_g3d_core.c */
static void gx_init_light_dir(GM_CTX) {
    ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
    ctx->f[1].u = ctx->f[2].u ^ 0x8000000000000000ull;
    ctx->f[0].u = ctx->f[3].u ^ 0x8000000000000000ull;
    STFS(R(3) + 52, 4);
    STFS(R(3) + 56, 1);
    STFS(R(3) + 60, 0);
}

/* 0x801C6730 fn_801C6730 - GXGetLightDir(obj, *nx, *ny, *nz) (by use)
   called by: fn_8025F6B0, fn_8025FC30, gm_nw4r_g3d_core.c */
static void gx_get_light_dir(GM_CTX) {
    LFS(0, R(3) + 52);
    LFS(1, R(3) + 56);
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(0, R(3) + 60);
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    STFS(R(4) + 0, 2);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(5) + 0, 1);
    STFS(R(6) + 0, 0);
}

/* 0x801C6760 GXInitSpecularDir - GXInitSpecularDir(obj, nx, ny, nz): the half-angle and a far position
   called by: fn_8025FC30, gm_nw4r_g3d.c */
static void gx_init_specular_dir(GM_CTX) {
    I2_FN(0x801C6760u);
    ctx->f[6].u = ctx->f[3].u ^ 0x8000000000000000ull;
    LFS(4, F_1_E1D8);
    LFS(0, F_0_E1C0);
    ctx->f[31].u = ctx->f[1].u ^ 0x8000000000000000ull;
    FS(5, F(31) * F(31));
    ctx->f[30].u = ctx->f[2].u ^ 0x8000000000000000ull;
    FS(29, F(4) + F(6));
    FS(4, F(30) * F(30));
    FS(6, F(29) * F(29));
    FMR(28, 3);
    FMR(27, 2);
    FMR(26, 1);
    FS(1, F(5) + F(4));
    NV_R(31, R(3));
    FS(1, F(6) + F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        BL(0x801C67E8u, hle_fn_802E8868);
        F(1) = frsp(F(1));
        LFS(0, F_1_E1D8);
        FS(1, F(0) / F(1));
    }
    FS(2, F(31) * F(1));
    LFS(0, D_M5_72459e141);
    FS(4, F(30) * F(1));
    FS(3, F(29) * F(1));
    STFS(R(31) + 52, 2);
    FS(2, F(0) * F(26));
    FS(1, F(0) * F(27));
    STFS(R(31) + 56, 4);
    FS(0, F(0) * F(28));
    STFS(R(31) + 60, 3);
    STFS(R(31) + 40, 2);
    STFS(R(31) + 44, 1);
    STFS(R(31) + 48, 0);
}

/* 0x801C6870 GXInitLightColor - GXInitLightColor(obj, color)
   called by: fn_8025F440, fn_8025F6D0, fn_802C9F40, gm_nw4r_g3d.c */
static void gx_init_light_color(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 12, R(0));
}

/* 0x801C6880 GXLoadLightObjImm - GXLoadLightObjImm(obj, light): the 16 words to the XF
   called by: fn_8024B0E0, fn_8024B1E0, gm_nw4r_g3d.c */
static void gx_load_light_obj_imm(GM_CTX) {
    R(0) = cntlzw(R(4));
    R(4) = 0xCC010000u;
    { uint32_t a_ = R(0); R(5) = 0x1Fu - a_; ctx->xer_ca = 0x1Fu >= a_; }
    R(5) = rotl32(R(5), 4) & 0x70u;
    R(0) = 16;
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = R(5) + 1536;
    R(0) = R(0) | 0xF0000u;
    R(5) = R(4) - 32768;
    gm_set_u32(R(4) - 32768, R(0));
    R(0) = gm_u32(R(3) + 12);
    R(6) = R(6) ^R(6);
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 5, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_l(ctx, base, 4, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 48); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 56); psq_l(ctx, base, 0, ea_, 0, 0); }
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u32(R(4) - 32768, R(0));
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 5, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    R(0) = 1;
    R(3) = gm_u32(__GXDATA);
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C6900 GXSetChanAmbColor - GXSetChanAmbColor(chan, color)
   called by: __GXInitGX, fn_8029B710, fn_802BED10, fn_802C18C0, fn_802D2990, gm_egg_core.c */
static void gx_set_chan_amb_color(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(__GXDATA);
        R(8) = 0;
        R(0) = gm_u32(R(4) + 0);
        R(7) = gm_u32(R(3) + 168);
        R(7) = (rotl32(R(0), 0) & 0xFFFFFF00u) | (R(7) & ~0xFFFFFF00u);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(__GXDATA);
            R(8) = 1;
            R(0) = gm_u32(R(4) + 0);
            R(7) = gm_u32(R(3) + 172);
            R(7) = (rotl32(R(0), 0) & 0xFFFFFF00u) | (R(7) & ~0xFFFFFF00u);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(__GXDATA);
                R(8) = 0;
                R(0) = gm_u8(R(4) + 3);
                R(7) = gm_u32(R(3) + 168);
                R(7) = (rotl32(R(0), 0) & 0xFFu) | (R(7) & ~0xFFu);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(__GXDATA);
                    R(8) = 1;
                    R(0) = gm_u8(R(4) + 3);
                    R(7) = gm_u32(R(3) + 172);
                    R(7) = (rotl32(R(0), 0) & 0xFFu) | (R(7) & ~0xFFu);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                    if (CR_BIT(ctx, 2)) {
                        R(7) = gm_u32(R(4) + 0);
                        R(8) = 0;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                        if (!CR_BIT(ctx, 2)) return;
                        R(7) = gm_u32(R(4) + 0);
                        R(8) = 1;
                    }
                }
            }
        }
    }
    R(6) = gm_u32(__GXDATA);
    R(3) = 256;
    R(0) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(6) + 1532);
    { uint32_t s_ = R(8) & 63; R(4) = s_ > 31 ? 0 : R(3) << s_; }
    R(3) = R(6) + R(0);
    R(0) = R(5) |R(4);
    gm_set_u32(R(6) + 1532, R(0));
    gm_set_u32(R(3) + 168, R(7));
}

/* 0x801C69E0 GXSetChanMatColor - GXSetChanMatColor(chan, color)
   called by: __GXInitGX, fn_8016AD30, fn_80170F40, hle_fn_8017F0B0, hle_fn_801825A0, fn_8029B710, fn_802B3B00, fn_802BB2A0, ... (17 in all) */
static void gx_set_chan_mat_color(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(__GXDATA);
        R(8) = 0;
        R(0) = gm_u32(R(4) + 0);
        R(7) = gm_u32(R(3) + 176);
        R(7) = (rotl32(R(0), 0) & 0xFFFFFF00u) | (R(7) & ~0xFFFFFF00u);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(__GXDATA);
            R(8) = 1;
            R(0) = gm_u32(R(4) + 0);
            R(7) = gm_u32(R(3) + 180);
            R(7) = (rotl32(R(0), 0) & 0xFFFFFF00u) | (R(7) & ~0xFFFFFF00u);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(__GXDATA);
                R(8) = 0;
                R(0) = gm_u8(R(4) + 3);
                R(7) = gm_u32(R(3) + 176);
                R(7) = (rotl32(R(0), 0) & 0xFFu) | (R(7) & ~0xFFu);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(__GXDATA);
                    R(8) = 1;
                    R(0) = gm_u8(R(4) + 3);
                    R(7) = gm_u32(R(3) + 180);
                    R(7) = (rotl32(R(0), 0) & 0xFFu) | (R(7) & ~0xFFu);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                    if (CR_BIT(ctx, 2)) {
                        R(7) = gm_u32(R(4) + 0);
                        R(8) = 0;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                        if (!CR_BIT(ctx, 2)) return;
                        R(7) = gm_u32(R(4) + 0);
                        R(8) = 1;
                    }
                }
            }
        }
    }
    R(6) = gm_u32(__GXDATA);
    R(3) = 1024;
    R(0) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(6) + 1532);
    { uint32_t s_ = R(8) & 63; R(4) = s_ > 31 ? 0 : R(3) << s_; }
    R(3) = R(6) + R(0);
    R(0) = R(5) |R(4);
    gm_set_u32(R(6) + 1532, R(0));
    gm_set_u32(R(3) + 176, R(7));
}

/* 0x801C6AC0 GXSetNumChans - GXSetNumChans(n)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (54 in all) */
static void gx_set_num_chans(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(4) + 596);
    R(0) = (rotl32(R(3), 4) & 0x70u) | (R(0) & ~0x70u);
    gm_set_u32(R(4) + 596, R(0));
    R(0) = gm_u32(R(4) + 1532);
    R(0) = R(0) | 0x1000000u;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(4) + 1532, R(0));
}

/* 0x801C6AF0 GXSetChanCtrl - GXSetChanCtrl(chan, enable, ambSrc, matSrc, lights, diffuse, attn)
   called by: __GXInitGX, fn_8000B530, fn_8000BA70, fn_8000C020, fn_8000CA50, fn_8008A9C0, fn_8008B830, fn_8008BA00, ... (40 in all) */
static void gx_set_chan_ctrl(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
    R(10) = 0;
    R(10) = (rotl32(R(4), 1) & 0x2u) | (R(10) & ~0x2u);
    R(11) = R(3) & 0x3u;
    R(10) = (rotl32(R(6), 0) & 0x1u) | (R(10) & ~0x1u);
    R(10) = (rotl32(R(5), 6) & 0x40u) | (R(10) & ~0x40u);
    if (CR_BIT(ctx, 2)) R(8) = 0;
    { uint32_t a_ = R(9); R(5) = 0x2u - a_; ctx->xer_ca = 0x2u >= a_; }
    R(4) = R(9) - 2;
    R(4) = R(5) |R(4);
    R(5) = gm_u32(__GXDATA);
    R(0) = (uint32_t)-(int32_t)R(9);
    R(10) = (rotl32(R(8), 7) & 0x180u) | (R(10) & ~0x180u);
    R(10) = (rotl32(R(4), 10) & 0x200u) | (R(10) & ~0x200u);
    R(4) = rotl32(R(11), 2) & 0xFFFFFFFCu;
    R(0) = R(0) |R(9);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
    R(10) = (rotl32(R(0), 11) & 0x400u) | (R(10) & ~0x400u);
    R(4) = R(5) + R(4);
    R(10) = (rotl32(R(7), 2) & 0x3Cu) | (R(10) & ~0x3Cu);
    R(0) = 4096;
    R(10) = (rotl32(R(7), 7) & 0x7800u) | (R(10) & ~0x7800u);
    gm_set_u32(R(4) + 184, R(10));
    { uint32_t s_ = R(11) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(4) = gm_u32(R(5) + 1532);
    R(0) = R(4) |R(0);
    gm_set_u32(R(5) + 1532, R(0));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(5) + 196, R(10));
            R(0) = gm_u32(R(5) + 1532);
            R(0) = R(0) | 0xA000u;
            gm_set_u32(R(5) + 1532, R(0));
        }
    } else {
        gm_set_u32(R(5) + 192, R(10));
        R(0) = gm_u32(R(5) + 1532);
        R(0) = R(0) | 0x5000u;
        gm_set_u32(R(5) + 1532, R(0));
    }
}


/* ================================================================== GX: textures and TLUTs */

/* 0x801C6BA0 GXGetTexBufferSize - GXGetTexBufferSize(w, h, fmt, mipmap, maxLod)
   called by: __ct__Q33EGG9GfxEngine13ConfigurationFv, allocateBuffer__10mTexture_cFPv, flushDC__10mTexture_cFv, fn_80087CB0, fn_8008AF10, fn_80169290, fn_802D3700, gm_d_bg_collision.c, ... (10 in all) */
static void gx_get_tex_buffer_size(GM_CTX) {
    cr_cmp_u(ctx, 0, R(5), 0x3Cu);
    if (CR_BIT(ctx, 1)) {
        R(0) = 0;
        R(10) = 0;
    } else {
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(8) = JUMPTABLE_803411D8;
        R(8) = gm_u32(R(8) + R(0));
        ctx->ctr = R(8);
        switch (ctx->ctr) {
        case 0x801C6BC0u: {
            R(10) = 3;
            R(0) = 3;
            break;
        }
        case 0x801C6BCCu: {
            R(10) = 3;
            R(0) = 2;
            break;
        }
        case 0x801C6BD8u: {
            R(10) = 2;
            R(0) = 2;
            break;
        }
        case 0x801C6BE4u: {
            R(0) = 0;
            R(10) = 0;
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    cr_cmp_u(ctx, 0, R(5), 0x6u);
    if (CR_BIT(ctx, 2)) {
        R(11) = 64;
    } else {
        cr_cmp_u(ctx, 0, R(5), 0x16u);
        if (!CR_BIT(ctx, 2)) {
            R(11) = 32;
        } else {
            R(11) = 64;
        }
    }
    cr_cmp_u(ctx, 0, R(6), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        R(6) = 1;
        { uint32_t s_ = R(10) & 63; R(5) = s_ > 31 ? 0 : R(6) << s_; }
        R(5) = R(3) + R(5);
        { uint32_t s_ = R(0) & 63; R(3) = s_ > 31 ? 0 : R(6) << s_; }
        R(5) = R(5) - 1;
        { uint32_t s_ = R(10) & 63; int32_t v_ = (int32_t)R(5); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(5) = res_; }
        R(3) = R(4) + R(3);
        R(4) = (int32_t)R(11) * (int32_t)R(5);
        R(3) = R(3) - 1;
        { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(3); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
        R(12) = (int32_t)R(4) * (int32_t)R(0);
    } else {
        R(5) = 1;
        R(12) = 0;
        { uint32_t s_ = R(10) & 63; R(8) = s_ > 31 ? 0 : R(5) << s_; }
        { uint32_t s_ = R(0) & 63; R(9) = s_ > 31 ? 0 : R(5) << s_; }
        ctx->ctr = R(7);
        cr_cmp_u(ctx, 0, R(7), 0x0u);
        if (CR_BIT(ctx, 1)) {
            for (;;) {
                R(6) = R(3) + R(8);
                R(5) = R(4) + R(9);
                R(6) = R(6) - 1;
                cr_cmp_u(ctx, 0, R(3), 0x1u);
                { uint32_t s_ = R(10) & 63; int32_t v_ = (int32_t)R(6); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(6) = res_; }
                R(5) = R(5) - 1;
                R(6) = (int32_t)R(11) * (int32_t)R(6);
                { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(5); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(5) = res_; }
                R(5) = (int32_t)R(6) * (int32_t)R(5);
                R(12) = R(12) + R(5);
                if (CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(4), 0x1u);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(12);
                        return;
                    }
                }
                cr_cmp_u(ctx, 0, R(3), 0x1u);
                R(5) = 1;
                if (CR_BIT(ctx, 1)) R(5) = rotl32(R(3), 31) & 0x7FFFu;
                cr_cmp_u(ctx, 0, R(4), 0x1u);
                R(3) = R(5) & 0xFFFFu;
                R(5) = 1;
                if (CR_BIT(ctx, 1)) R(5) = rotl32(R(4), 31) & 0x7FFFu;
                R(4) = R(5) & 0xFFFFu;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    R(3) = R(12);
                    return;
                }
                GM_LOOP();
            }
        }
    }
    R(3) = R(12);
}

/* 0x801C6CD0 fn_801C6CD0 - __GXGetTexTileShift(fmt, *rowShift, *colShift) (by use)
   called by: GXSetTexCopyDst */
static void gx_get_tex_tile_shift(GM_CTX) {
    cr_cmp_u(ctx, 0, R(3), 0x3Cu);
    if (CR_BIT(ctx, 1)) {
        R(12) = 0;
        R(11) = 0;
    } else {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(9) = JUMPTABLE_803412CC;
        R(9) = gm_u32(R(9) + R(0));
        ctx->ctr = R(9);
        switch (ctx->ctr) {
        case 0x801C6CF0u: {
            R(11) = 3;
            R(12) = 3;
            break;
        }
        case 0x801C6CFCu: {
            R(11) = 3;
            R(12) = 2;
            break;
        }
        case 0x801C6D08u: {
            R(11) = 2;
            R(12) = 2;
            break;
        }
        case 0x801C6D14u: {
            R(12) = 0;
            R(11) = 0;
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 2)) R(4) = 1;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (CR_BIT(ctx, 2)) R(5) = 1;
    R(10) = 1;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 6);
    { uint32_t s_ = R(11) & 63; R(0) = s_ > 31 ? 0 : R(10) << s_; }
    R(9) = 0;
    R(4) = R(4) + R(0);
    { uint32_t s_ = R(12) & 63; R(0) = s_ > 31 ? 0 : R(10) << s_; }
    R(4) = R(4) - 1;
    { uint32_t s_ = R(11) & 63; int32_t v_ = (int32_t)R(4); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(10) = res_; }
    gm_set_u32(R(6) + 0, R(10));
    R(4) = R(5) + R(0);
    R(0) = R(4) - 1;
    { uint32_t s_ = R(12) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
    gm_set_u32(R(7) + 0, R(0));
    if (CR_BIT(ctx, 2)) {
        R(9) = 1;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 22);
        if (CR_BIT(ctx, 2)) R(9) = 1;
    }
    R(0) = (uint32_t)-(int32_t)R(9);
    R(0) = R(0) |R(9);
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(3) + 1;
    gm_set_u32(R(8) + 0, R(0));
}

/* 0x801C6D90 GXInitTexObj - GXInitTexObj(obj, image, w, h, fmt, wrapS, wrapT, mipmap)
   called by: GXInitTexObjCI, InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi, Initialize__Q23EGG6DrawGXFPQ23EGG4Heap, __GXInitGX, fn_8010A9B0, fn_8010AD00, fn_80169290, fn_80169440, ... (22 in all) */
static void gx_init_tex_obj(GM_CTX) {
    I2_FN(0x801C6D90u);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(31, R(3));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(24, R(8));
    NV_R(25, R(9));
    NV_R(26, R(10));
    R(4) = 0;
    R(5) = 32;
    BL(0x801C6DD0u, hle_memset);
    R(0) = gm_u32(R(31) + 0);
    R(0) = (rotl32(R(24), 0) & 0x3u) | (R(0) & ~0x3u);
    R(0) = (rotl32(R(25), 2) & 0xCu) | (R(0) & ~0xCu);
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    R(4) = R(0) | 0x10u;
    gm_set_u32(R(31) + 0, R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = 4;
        R(4) = (rotl32(R(0), 5) & 0xE0u) | (R(4) & ~0xE0u);
        gm_set_u32(R(31) + 0, R(4));
    } else {
        R(0) = R(30) - 8;
        R(3) = gm_u8(R(31) + 31);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        R(0) = R(3) | 0x1u;
        gm_set_u8(R(31) + 31, R(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 6;
            R(4) = (rotl32(R(0), 5) & 0xE0u) | (R(4) & ~0xE0u);
            gm_set_u32(R(31) + 0, R(4));
        } else {
            R(0) = 5;
            R(4) = (rotl32(R(0), 5) & 0xE0u) | (R(4) & ~0xE0u);
            gm_set_u32(R(31) + 0, R(4));
        }
        cr_cmp_u(ctx, 0, R(28), R(29));
        if (!CR_BIT(ctx, 1)) {
            R(0) = cntlzw(R(29));
            { uint32_t a_ = R(0); R(3) = 0x1Fu - a_; ctx->xer_ca = 0x1Fu >= a_; }
        } else {
            R(0) = cntlzw(R(28));
            { uint32_t a_ = R(0); R(3) = 0x1Fu - a_; ctx->xer_ca = 0x1Fu >= a_; }
        }
        R(0) = 0x43300000u;
        gm_set_u32(R(1) + 8, R(0));
        { uint32_t ea_ = (uint32_t)(D_U2F_E200); ctx->f[2].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 12, R(3));
        LFS(0, F_16);
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
        R(0) = gm_u32(R(31) + 4);
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
        R(3) = gm_u32(R(1) + 20);
        R(0) = (rotl32(R(3), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
        gm_set_u32(R(31) + 4, R(0));
    }
    R(5) = R(30) & 0xFu;
    R(0) = R(28) - 1;
    R(4) = gm_u32(R(31) + 8);
    R(4) = (rotl32(R(0), 0) & 0x3FFu) | (R(4) & ~0x3FFu);
    R(0) = gm_u32(R(31) + 12);
    R(3) = R(29) - 1;
    R(0) = (rotl32(R(27), 27) & 0xFFFFFFu) | (R(0) & ~0xFFFFFFu);
    cr_cmp_u(ctx, 0, R(5), 0xEu);
    R(4) = (rotl32(R(3), 10) & 0xFFC00u) | (R(4) & ~0xFFC00u);
    gm_set_u32(R(31) + 20, R(30));
    R(4) = (rotl32(R(30), 20) & 0xF00000u) | (R(4) & ~0xF00000u);
    gm_set_u32(R(31) + 8, R(4));
    gm_set_u32(R(31) + 12, R(0));
    int go1 = 0;
    if (CR_BIT(ctx, 1)) {
        go1 = 1;
    } else {
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(3) = JUMPTABLE_803413C0;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x801C6ED4u: {
            R(0) = 1;
            gm_set_u8(R(31) + 30, R(0));
            R(6) = 3;
            R(7) = 3;
            break;
        }
        case 0x801C6EE8u: {
            R(0) = 2;
            gm_set_u8(R(31) + 30, R(0));
            R(6) = 3;
            R(7) = 2;
            break;
        }
        case 0x801C6EFCu: {
            R(0) = 2;
            gm_set_u8(R(31) + 30, R(0));
            R(6) = 2;
            R(7) = 2;
            break;
        }
        case 0x801C6F10u: {
            R(0) = 3;
            gm_set_u8(R(31) + 30, R(0));
            R(6) = 2;
            R(7) = 2;
            break;
        }
        case 0x801C6F24u: {
            R(0) = 0;
            gm_set_u8(R(31) + 30, R(0));
            R(6) = 3;
            R(7) = 3;
            break;
        }
        case 0x801C6F38u: {
            go1 = 1;
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    if (go1) {
        R(0) = 2;
        gm_set_u8(R(31) + 30, R(0));
        R(6) = 2;
        R(7) = 2;
    }
    R(5) = 1;
    R(0) = gm_u8(R(31) + 31);
    { uint32_t s_ = R(6) & 63; R(3) = s_ > 31 ? 0 : R(5) << s_; }
    R(11) = R(1) + 64;
    R(4) = R(28) + R(3);
    R(0) = R(0) | 0x2u;
    { uint32_t s_ = R(7) & 63; R(3) = s_ > 31 ? 0 : R(5) << s_; }
    gm_set_u8(R(31) + 31, R(0));
    R(4) = R(4) - 1;
    R(3) = R(29) + R(3);
    { uint32_t s_ = R(6) & 63; int32_t v_ = (int32_t)R(4); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(4) = res_; }
    R(0) = R(3) - 1;
    { uint32_t s_ = R(7) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
    R(0) = (int32_t)R(4) * (int32_t)R(0);
    R(0) = R(0) & 0x7FFFu;
    gm_set_u16(R(31) + 28, R(0));
}

/* 0x801C6FA0 GXInitTexObjCI - GXInitTexObjCI(obj, image, w, h, fmt, wrapS, wrapT, mipmap, tlut)
   called by: hle_fn_8017F250, fn_8023E390, fn_80245B40, fn_8029C820, fn_802B4B50, gm_nw4r_g3d.c */
static void gx_init_tex_obj_ci(GM_CTX) {
    I2_FN(0x801C6FA0u);
    NV_R(31, gm_u32(R(1) + 24));
    NV_R(30, R(3));
    BL(0x801C6FC0u, hle_GXInitTexObj);
    R(0) = gm_u8(R(30) + 31);
    gm_set_u32(R(30) + 24, R(31));
    R(0) = R(0) & 0xFFFFFFFDu;
    gm_set_u8(R(30) + 31, R(0));
}

/* 0x801C6FF0 GXInitTexObjLOD - GXInitTexObjLOD(obj, minFilt, magFilt, minLod, maxLod, bias, biasClamp, edgeLod, maxAniso)
   called by: InitTexObjWithResTex__3m3dFP9_GXTexObjPvUiUiUiUi, Initialize__Q23EGG6DrawGXFPQ23EGG4Heap, fn_8010AD00, fn_80169290, fn_80169440, hle_fn_8017F250, hle_fn_80189E70, fn_8022D720, ... (18 in all) */
static void gx_init_tex_obj_lod(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP; i2_epi_t i2_epi_ __attribute__((cleanup(i2_epi_end))) = { ctx, ctx->lr };   /* (a late frame) */
    LFS(0, F_M4_E208);
    cr_fcmp(ctx, 0, F(3), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_4_E210);
        cr_fcmp(ctx, 0, F(3), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) LFS(3, F_3_99);
    } else {
        FMR(3, 0);
    }
    LFS(4, F_32);
    R(0) = R(5) - 1;
    R(9) = cntlzw(R(0));
    LFS(0, F_0_E218);
    FS(3, F(4) * F(3));
    R(0) = cntlzw(R(7));
    R(10) = gm_u32(R(3) + 0);
    R(5) = GX2HW_FILT_CONV;
    cr_fcmp(ctx, 0, F(1), F(0));
    ctx->f[3].u = fctiw_bits(F(3), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[3].u); }
    R(7) = gm_u32(R(1) + 12);
    R(10) = (rotl32(R(7), 9) & 0x1FE00u) | (R(10) & ~0x1FE00u);
    R(10) = (rotl32(R(9), 31) & 0x10u) | (R(10) & ~0x10u);
    gm_set_u32(R(3) + 0, R(10));
    R(4) = gm_u8(R(5) + R(4));
    R(10) = (rotl32(R(4), 5) & 0xE0u) | (R(10) & ~0xE0u);
    R(10) = (rotl32(R(0), 3) & 0x100u) | (R(10) & ~0x100u);
    R(0) = R(10) & 0xFFF9FFFFu;
    R(0) = (rotl32(R(8), 19) & 0x180000u) | (R(0) & ~0x180000u);
    R(0) = (rotl32(R(6), 21) & 0x200000u) | (R(0) & ~0x200000u);
    gm_set_u32(R(3) + 0, R(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_10);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) FMR(1, 0);
    } else {
        FMR(1, 0);
    }
    LFS(3, F_16);
    LFS(0, F_0_E218);
    FS(1, F(3) * F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    ctx->f[1].u = fctiw_bits(F(1), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[1].u); }
    R(4) = gm_u32(R(1) + 12);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_10);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) FMR(2, 0);
    } else {
        FMR(2, 0);
    }
    LFS(0, F_16);
    R(0) = gm_u32(R(3) + 4);
    R(0) = (rotl32(R(4), 0) & 0xFFu) | (R(0) & ~0xFFu);
    FS(0, F(0) * F(2));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[0].u); }
    R(4) = gm_u32(R(1) + 12);
    R(0) = (rotl32(R(4), 8) & 0xFF00u) | (R(0) & ~0xFF00u);
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x801C7100 GXInitTexObjWrapMode - GXInitTexObjWrapMode(obj, s, t)
   called by: fn_800C0440, hle_fn_80180780, hle_fn_801822F0, fn_802C7560, rel:d_basesNP@80838200, rel:d_basesNP@8083C980, rel:d_basesNP@80846FB0, rel:d_basesNP@8084AC80 */
static void gx_init_tex_obj_wrap_mode(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    R(0) = (rotl32(R(4), 0) & 0x3u) | (R(0) & ~0x3u);
    R(0) = (rotl32(R(5), 2) & 0xCu) | (R(0) & ~0xCu);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x801C7120 GXInitTexObjTlut - GXInitTexObjTlut(obj, tlut)
   called by: hle_fn_801825A0, fn_802B3B00 */
static void gx_init_tex_obj_tlut(GM_CTX) {
    gm_set_u32(R(3) + 24, R(4));
}

/* 0x801C7130 fn_801C7130 - GXInitTexObjFilter(obj, minFilt, magFilt) (by use)
   called by: fn_8008B110, fn_8008B2F0, fn_8008B520, fn_802C7560, gm_d_bg_collision.c */
static void gx_init_tex_obj_filter(GM_CTX) {
    R(0) = R(5) - 1;
    R(6) = gm_u32(R(3) + 0);
    R(0) = cntlzw(R(0));
    R(5) = GX2HW_FILT_CONV;
    R(6) = (rotl32(R(0), 31) & 0x10u) | (R(6) & ~0x10u);
    gm_set_u32(R(3) + 0, R(6));
    R(0) = gm_u8(R(5) + R(4));
    R(6) = (rotl32(R(0), 5) & 0xE0u) | (R(6) & ~0xE0u);
    gm_set_u32(R(3) + 0, R(6));
}

/* 0x801C7160 fn_801C7160 - GXInitTexObjUserData(obj, data) (by use)
   called by: hle_fn_8017F250, hle_fn_80182380, fn_801835A0 */
static void gx_init_tex_obj_user_data(GM_CTX) {
    gm_set_u32(R(3) + 16, R(4));
}

/* 0x801C7170 fn_801C7170 - GXGetTexObjUserData(obj) (by use)
   called by: fn_801825A0 */
static void gx_get_tex_obj_user_data(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
}

/* 0x801C7180 fn_801C7180 - GXGetTexObjAll(obj, *image, *w, *h, *fmt, *wrapS, *wrapT, *mipmap) (by use)
   called by: fn_802C7560 */
static void gx_get_tex_obj_all(GM_CTX) {
    R(0) = gm_u32(R(3) + 12);
    R(12) = gm_u32(R(3) + 8);
    R(0) = rotl32(R(0), 5) & 0x1FFFFFE0u;
    gm_set_u32(R(4) + 0, R(0));
    R(4) = R(12) & 0x3FFu;
    R(11) = gm_u32(R(3) + 0);
    R(0) = R(4) + 1;
    gm_set_u16(R(5) + 0, R(0));
    R(4) = rotl32(R(12), 22) & 0x3FFu;
    R(0) = gm_u8(R(3) + 31);
    R(4) = R(4) + 1;
    gm_set_u16(R(6) + 0, R(4));
    R(3) = gm_u32(R(3) + 20);
    R(4) = R(11) & 0x3u;
    gm_set_u32(R(7) + 0, R(3));
    R(3) = rotl32(R(11), 30) & 0x3u;
    R(0) = R(0) & 0x1u;
    gm_set_u32(R(8) + 0, R(4));
    gm_set_u32(R(9) + 0, R(3));
    gm_set_u8(R(10) + 0, R(0));
}

/* 0x801C71E0 GXGetTexObjHeight - GXGetTexObjWidth(obj) (by use; the symbol map calls it GXGetTexObjHeight)
   called by: hle_fn_801835A0, fn_8024B720, gm_nw4r_g3d.c */
static void gx_get_tex_obj_width(GM_CTX) {
    R(0) = gm_u32(R(3) + 8);
    R(3) = R(0) & 0x3FFu;
    R(0) = R(3) + 1;
    R(3) = R(0) & 0xFFFFu;
}

/* 0x801C7200 fn_801C7200 - GXGetTexObjHeight(obj) (by use)
   called by: hle_fn_801835A0, fn_8024B720 */
static void gx_get_tex_obj_height(GM_CTX) {
    R(0) = gm_u32(R(3) + 8);
    R(3) = rotl32(R(0), 22) & 0x3FFu;
    R(0) = R(3) + 1;
    R(3) = R(0) & 0xFFFFu;
}

/* 0x801C7220 fn_801C7220 - GXGetTexObjFmt(obj) (by use)
   called by: hle_fn_801825A0, hle_fn_801C19F0, fn_8024A2D0 */
static void gx_get_tex_obj_fmt(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
}

/* 0x801C7230 fn_801C7230 - GXGetTexObjWrapS(obj) (by use)
   called by: hle_fn_801822F0, fn_80245B40 */
static void gx_get_tex_obj_wrap_s(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    R(3) = R(0) & 0x3u;
}

/* 0x801C7240 fn_801C7240 - GXGetTexObjWrapT(obj) (by use)
   called by: hle_fn_801822F0, fn_80245B40 */
static void gx_get_tex_obj_wrap_t(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    R(3) = rotl32(R(0), 30) & 0x3u;
}

/* 0x801C7250 fn_801C7250 - GXGetTexObjMipMap(obj) (by use)
   called by: hle_fn_801C19F0, fn_8024A2D0 */
static void gx_get_tex_obj_mipmap(GM_CTX) {
    R(0) = gm_u8(R(3) + 31);
    R(3) = R(0) & 0x1u;
}

/* 0x801C7260 fn_801C7260 - GXGetTexObjLODAll(obj, *minFilt, *magFilt, *minLod, *maxLod, *bias, *biasClamp, *edgeLod) (by use; the maximum anisotropy through the stack argument)
   called by: fn_80245B40, fn_802C7560 */
static void gx_get_tex_obj_lod_all(GM_CTX) {
    GM_FN(0x801C7260u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(12) = 0x43300000u;
    R(11) = gm_u32(R(3) + 4);
    NV_R(31, HW2GX_FILT_CONV);
    R(0) = R(11) & 0xFFu;
    { uint32_t ea_ = (uint32_t)(D_U2F_E200); ctx->f[5].u = ld64(base, ea_); }
    LFS(3, F_0_0625);
    NV_R(29, gm_u32(R(3) + 0));
    R(3) = rotl32(R(11), 24) & 0xFFu;
    gm_set_u32(R(1) + 12, R(0));
    R(0) = rotl32(R(29), 23) & 0xFFu;
    NV_R(30, rotl32(R(29), 27) & 0x7u);
    gm_set_u32(R(1) + 8, R(12));
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = (uint32_t)(int8_t)R(0);
    NV_R(31, gm_u8(R(31) + R(30)));
    R(11) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 20, R(3));
    R(0) = rotl32(R(29), 24) & 0x1u;
    FS(1, F(0) - F(5));
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 16, R(12));
    R(3) = rotl32(R(29), 28) & 0x1u;
    R(0) = cntlzw(R(0));
    gm_set_u32(R(4) + 0, R(31));
    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    FS(4, F(1) * F(3));
    gm_set_u32(R(5) + 0, R(3));
    R(3) = rotl32(R(0), 27) & 0xFFu;
    FS(1, F(0) - F(5));
    LFS(0, F_0_03125);
    gm_set_u32(R(1) + 28, R(11));
    R(4) = rotl32(R(29), 11) & 0x1u;
    R(5) = gm_u32(R(1) + 56);
    gm_set_u32(R(1) + 24, R(12));
    FS(3, F(1) * F(3));
    R(0) = rotl32(R(29), 13) & 0x3u;
    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
    STFS(R(6) + 0, 4);
    FS(1, F(1) - F(2));
    STFS(R(7) + 0, 3);
    FS(0, F(1) * F(0));
    STFS(R(8) + 0, 0);
    gm_set_u8(R(9) + 0, R(4));
    gm_set_u8(R(10) + 0, R(3));
    gm_set_u32(R(5) + 0, R(0));
}

/* 0x801C7340 fn_801C7340 - GXGetTexObjTlut(obj) (by use)
   called by: fn_802B4B50 */
static void gx_get_tex_obj_tlut(GM_CTX) {
    R(3) = gm_u32(R(3) + 24);
}

/* 0x801C7350 GXLoadTexObjPreLoaded - GXLoadTexObjPreLoaded(obj, region, map): the texture's registers to the BP; its TLUT's too for CI
   called by: GXLoadTexObj */
static void gx_load_tex_obj_preloaded(GM_CTX) {
    I2_FN(0x801C7350u);
    R(11) = GX_TEX_MODE0_IDS;
    R(10) = GX_TEX_MODE1_IDS;
    R(9) = GX_TEX_IMAGE0_IDS;
    R(12) = gm_u32(R(3) + 0);
    R(8) = GX_TEX_IMAGE1_IDS;
    R(7) = GX_TEX_IMAGE2_IDS;
    R(6) = GX_TEX_IMAGE3_IDS;
    NV_R(31, R(5));
    NV_R(30, R(3));
    NV_R(29, 0xCC010000u);
    NV_R(28, 97);
    R(0) = gm_u8(R(11) + R(5));
    R(11) = gm_u32(R(3) + 4);
    R(12) = (rotl32(R(0), 24) & 0xFF000000u) | (R(12) & ~0xFF000000u);
    R(0) = gm_u8(R(10) + R(5));
    R(10) = gm_u8(R(9) + R(5));
    R(11) = (rotl32(R(0), 24) & 0xFF000000u) | (R(11) & ~0xFF000000u);
    R(0) = gm_u8(R(7) + R(5));
    R(8) = gm_u8(R(8) + R(5));
    R(5) = gm_u8(R(6) + R(5));
    R(9) = gm_u32(R(3) + 8);
    R(9) = (rotl32(R(10), 24) & 0xFF000000u) | (R(9) & ~0xFF000000u);
    gm_set_u8(R(29) - 32768, R(28));
    R(7) = gm_u32(R(4) + 0);
    R(7) = (rotl32(R(8), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
    gm_set_u32(R(29) - 32768, R(12));
    R(6) = gm_u32(R(4) + 4);
    R(6) = (rotl32(R(0), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    gm_set_u8(R(29) - 32768, R(28));
    R(0) = gm_u8(R(3) + 31);
    gm_set_u32(R(29) - 32768, R(11));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    R(0) = gm_u32(R(3) + 12);
    gm_set_u8(R(29) - 32768, R(28));
    R(0) = (rotl32(R(5), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
    gm_set_u32(R(29) - 32768, R(9));
    gm_set_u8(R(29) - 32768, R(28));
    gm_set_u32(R(29) - 32768, R(7));
    gm_set_u8(R(29) - 32768, R(28));
    gm_set_u32(R(29) - 32768, R(6));
    gm_set_u8(R(29) - 32768, R(28));
    gm_set_u32(R(3) + 0, R(12));
    gm_set_u32(R(3) + 4, R(11));
    gm_set_u32(R(3) + 8, R(9));
    gm_set_u32(R(4) + 0, R(7));
    gm_set_u32(R(4) + 4, R(6));
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(29) - 32768, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(__GXDATA);
        R(3) = gm_u32(R(3) + 24);
        R(12) = gm_u32(R(4) + 1308);
        ctx->ctr = R(12);
        { ctx->lr = 0x801C7444u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = GX_TEX_TLUT_IDS;
        R(0) = gm_u32(R(3) + 4);
        R(4) = gm_u8(R(4) + R(31));
        R(0) = (rotl32(R(4), 24) & 0xFF000000u) | (R(0) & ~0xFF000000u);
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u8(R(29) - 32768, R(28));
        R(0) = gm_u32(R(3) + 4);
        gm_set_u32(R(29) - 32768, R(0));
    }
    R(6) = gm_u32(__GXDATA);
    R(3) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(30) + 8);
    R(0) = 0;
    R(4) = R(6) + R(3);
    R(3) = gm_u32(R(30) + 0);
    gm_set_u32(R(4) + 1380, R(5));
    gm_set_u32(R(4) + 1412, R(3));
    R(3) = gm_u32(R(6) + 1532);
    R(3) = R(3) | 0x1u;
    gm_set_u32(R(6) + 1532, R(3));
    gm_set_u16(R(6) + 2, R(0));
}

/* 0x801C74C0 GXLoadTexObj - GXLoadTexObj(obj, map): the region from the callback, then PreLoaded
   called by: __GXInitGX, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AB50, ... (38 in all) */
static void gx_load_tex_obj(GM_CTX) {
    I2_FN(0x801C74C0u);
    R(5) = gm_u32(__GXDATA);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(5) + 1304);
    ctx->ctr = R(12);
    { ctx->lr = 0x801C74ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(3);
    R(3) = R(30);
    R(5) = R(31);
    BL(0x801C74FCu, hle_GXLoadTexObjPreLoaded);
}

/* 0x801C7520 GXInitTlutObj - GXInitTlutObj(tlut, lut, fmt, n)
   called by: hle_fn_801825A0, fn_8023E390, fn_80245B40, fn_8029C820, fn_802B4C40[hooked], gm_nw4r_g3d.c, gm_nw4r_lyt_ef.c */
static void gx_init_tlut_obj(GM_CTX) {
    R(7) = gm_u32(R(3) + 4);
    R(0) = 100;
    R(7) = (rotl32(R(4), 27) & 0xFFFFFFu) | (R(7) & ~0xFFFFFFu);
    R(4) = 0;
    R(4) = (rotl32(R(5), 10) & 0xC00u) | (R(4) & ~0xC00u);
    gm_set_u16(R(3) + 8, R(6));
    R(7) = (rotl32(R(0), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(7));
}

/* 0x801C7550 fn_801C7550 - GXLoadTlut(tlut, idx) (by use): the region from the callback, the load through the BP, the texture state flushed
   called by: hle_fn_801825A0, fn_8024B990, fn_8029C820, fn_802B3B00 */
static void gx_load_tlut(GM_CTX) {
    I2_FN(0x801C7550u);
    R(5) = gm_u32(__GXDATA);
    NV_R(30, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(5) + 1308);
    ctx->ctr = R(12);
    { ctx->lr = 0x801C757Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    BL(0x801C7584u, hle___GXFlushTextureState);
    R(3) = 0xCC010000u;
    R(4) = 97;
    gm_set_u8(R(3) - 32768, R(4));
    R(0) = gm_u32(R(30) + 4);
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u8(R(3) - 32768, R(4));
    R(0) = gm_u32(R(31) + 0);
    gm_set_u32(R(3) - 32768, R(0));
    BL(0x801C75A8u, hle___GXFlushTextureState);
    R(0) = gm_u32(R(31) + 0);
    R(3) = gm_u32(R(30) + 0);
    R(3) = (rotl32(R(0), 0) & 0x3FFu) | (R(3) & ~0x3FFu);
    gm_set_u32(R(31) + 4, R(3));
    R(0) = gm_u32(R(30) + 4);
    gm_set_u32(R(31) + 8, R(0));
    R(0) = gm_u32(R(30) + 8);
    gm_set_u32(R(31) + 12, R(0));
    gm_set_u32(R(30) + 0, R(3));
}

/* 0x801C75F0 GXInitTexCacheRegion - GXInitTexCacheRegion(region, is32b, even, evenSize, odd, oddSize)
   called by: GXInit, fn_8024A3D0, gm_nw4r_g3d.c */
static void gx_init_tex_cache_region(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if (CR_BIT(ctx, 2)) {
        R(6) = 3;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 1);
        if (CR_BIT(ctx, 2)) {
            R(6) = 4;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(6), 2);
            if (CR_BIT(ctx, 2)) R(6) = 5;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
    R(0) = 0;
    R(0) = (rotl32(R(5), 27) & 0x7FFFu) | (R(0) & ~0x7FFFu);
    R(0) = (rotl32(R(6), 15) & 0x38000u) | (R(0) & ~0x38000u);
    R(0) = (rotl32(R(6), 18) & 0x1C0000u) | (R(0) & ~0x1C0000u);
    gm_set_u32(R(3) + 0, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = 3;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(8), 1);
        if (CR_BIT(ctx, 2)) {
            R(6) = 4;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(8), 2);
            if (CR_BIT(ctx, 2)) {
                R(6) = 5;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(8), 3);
                if (CR_BIT(ctx, 2)) R(6) = 0;
            }
        }
    }
    R(5) = 0;
    R(0) = 1;
    R(5) = (rotl32(R(7), 27) & 0x7FFFu) | (R(5) & ~0x7FFFu);
    gm_set_u8(R(3) + 12, R(4));
    R(5) = (rotl32(R(6), 15) & 0x38000u) | (R(5) & ~0x38000u);
    R(5) = (rotl32(R(6), 18) & 0x1C0000u) | (R(5) & ~0x1C0000u);
    gm_set_u8(R(3) + 13, R(0));
    gm_set_u32(R(3) + 4, R(5));
}

/* 0x801C76A0 GXInitTlutRegion - GXInitTlutRegion(region, addr, size)
   called by: GXInit, fn_8024A1D0, gm_nw4r_g3d.c */
static void gx_init_tlut_region(GM_CTX) {
    R(0) = R(4) + 0xFFF80000u;
    R(4) = 0;
    R(4) = (rotl32(R(0), 23) & 0x3FFu) | (R(4) & ~0x3FFu);
    R(0) = 101;
    R(4) = (rotl32(R(5), 10) & 0x1FFC00u) | (R(4) & ~0x1FFC00u);
    R(4) = (rotl32(R(0), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
    gm_set_u32(R(3) + 0, R(4));
}

/* 0x801C76C0 GXInvalidateTexAll - GXInvalidateTexAll
   called by: RenderEffects__Fii, __GXInitGX, fn_8008A380, fn_8008A8E0, fn_80093E50, fn_802D2F10, gm_nw4r_g3d.c, rt_gxrender.c */
static void gx_invalidate_tex_all(GM_CTX) {
    I2_FN(0x801C76C0u);
    BL(0x801C76D0u, hle___GXFlushTextureState);
    R(5) = 0xCC010000u;
    R(3) = 0x66000000u;
    R(6) = 97;
    gm_set_u8(R(5) - 32768, R(6));
    R(4) = R(3) + 4096;
    R(0) = R(3) + 4352;
    gm_set_u32(R(5) - 32768, R(4));
    gm_set_u8(R(5) - 32768, R(6));
    gm_set_u32(R(5) - 32768, R(0));
    BL(0x801C76F8u, hle___GXFlushTextureState);
}

/* 0x801C7710 GXSetTlutRegionCallback - GXSetTexRegionCallback(cb) (by use; __GXData +1304 - the symbol map calls it GXSetTlutRegionCallback): returns the old one
   called by: __GXInitGX, fn_8024A1D0, fn_8024A3D0, gm_nw4r_g3d.c */
static void gx_set_tex_region_cb(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = R(3);
    R(3) = gm_u32(R(4) + 1304);
    gm_set_u32(R(4) + 1304, R(0));
}

/* 0x801C7730 fn_801C7730 - GXSetTlutRegionCallback(cb) (by use; +1308, the one GXLoadTlut calls): returns the old one
   called by: __GXInitGX, fn_8024A1D0 */
static void gx_set_tlut_region_cb(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = R(3);
    R(3) = gm_u32(R(4) + 1308);
    gm_set_u32(R(4) + 1308, R(0));
}

/* 0x801C7750 fn_801C7750 - GXSetTexCoordScaleManually(coord, enable, s, t) (by use)
   called by: fn_802D0030, fn_802D01B0, fn_802D2B60 */
static void gx_set_tex_coord_scale_manually(GM_CTX) {
    R(9) = gm_u32(__GXDATA);
    R(0) = 1;
    { uint32_t s_ = R(3) & 63; R(7) = s_ > 31 ? 0 : R(0) << s_; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(8) = gm_u32(R(9) + 1508);
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(4) = R(8) & ~R(7);
    R(0) = R(4) |R(0);
    gm_set_u32(R(9) + 1508, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(5) - 1;
        R(8) = R(9) + R(0);
        R(5) = R(6) - 1;
        R(0) = gm_u32(R(8) + 264);
        R(0) = (rotl32(R(3), 0) & 0xFFFFu) | (R(0) & ~0xFFFFu);
        gm_set_u32(R(8) + 264, R(0));
        R(4) = 0xCC010000u;
        R(7) = 97;
        R(0) = 0;
        R(3) = gm_u32(R(8) + 296);
        R(3) = (rotl32(R(5), 0) & 0xFFFFu) | (R(3) & ~0xFFFFu);
        gm_set_u32(R(8) + 296, R(3));
        gm_set_u8(R(4) - 32768, R(7));
        R(3) = gm_u32(R(8) + 264);
        gm_set_u32(R(4) - 32768, R(3));
        gm_set_u8(R(4) - 32768, R(7));
        R(3) = gm_u32(R(8) + 296);
        gm_set_u32(R(4) - 32768, R(3));
        gm_set_u16(R(9) + 2, R(0));
    }
}

/* 0x801C77D0 fn_801C77D0 - GXSetTexCoordCylWrap(coord, s, t) (by use)
   called by: fn_802D0030, fn_802D01B0, fn_802D2B60 */
static void gx_set_tex_coord_cyl_wrap(GM_CTX) {
    R(8) = gm_u32(__GXDATA);
    R(6) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(0) = 1;
    R(7) = R(8) + R(6);
    R(6) = gm_u32(R(7) + 264);
    R(6) = (rotl32(R(4), 16) & 0x10000u) | (R(6) & ~0x10000u);
    gm_set_u32(R(7) + 264, R(6));
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(3) = gm_u32(R(7) + 296);
    R(3) = (rotl32(R(5), 16) & 0x10000u) | (R(3) & ~0x10000u);
    gm_set_u32(R(7) + 296, R(3));
    R(3) = gm_u32(R(8) + 1508);
    R(0) = R(3) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0xCC010000u;
        R(5) = 97;
        gm_set_u8(R(4) - 32768, R(5));
        R(0) = 0;
        R(3) = gm_u32(R(7) + 264);
        gm_set_u32(R(4) - 32768, R(3));
        gm_set_u8(R(4) - 32768, R(5));
        R(3) = gm_u32(R(7) + 296);
        gm_set_u32(R(4) - 32768, R(3));
        gm_set_u16(R(8) + 2, R(0));
    }
}

/* 0x801C7840 fn_801C7840 - __SetSURegs(map, coord) (by use): a coordinate's scale from its texture's size, to the SU
   called by: fn_801C78D0 */
static void gx_set_su_regs(GM_CTX) {
    R(11) = gm_u32(__GXDATA);
    R(6) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = 0xCC010000u;
    R(10) = R(11) + R(0);
    R(9) = R(11) + R(6);
    R(3) = gm_u32(R(10) + 1380);
    R(4) = 97;
    R(8) = gm_u32(R(9) + 264);
    R(0) = 0;
    R(6) = R(3) & 0x3FFu;
    R(3) = rotl32(R(3), 22) & 0x3FFu;
    R(8) = (rotl32(R(6), 0) & 0xFFFFu) | (R(8) & ~0xFFFFu);
    gm_set_u32(R(9) + 264, R(8));
    R(7) = gm_u32(R(9) + 296);
    R(7) = (rotl32(R(3), 0) & 0xFFFFu) | (R(7) & ~0xFFFFu);
    gm_set_u32(R(9) + 296, R(7));
    R(3) = gm_u32(R(10) + 1412);
    R(6) = R(3) & 0x3u;
    R(3) = rotl32(R(3), 30) & 0x3u;
    R(6) = R(6) - 1;
    R(6) = cntlzw(R(6));
    R(3) = R(3) - 1;
    R(8) = (rotl32(R(6), 11) & 0x10000u) | (R(8) & ~0x10000u);
    gm_set_u32(R(9) + 264, R(8));
    R(3) = cntlzw(R(3));
    R(7) = (rotl32(R(3), 11) & 0x10000u) | (R(7) & ~0x10000u);
    gm_set_u32(R(9) + 296, R(7));
    gm_set_u8(R(5) - 32768, R(4));
    R(3) = gm_u32(R(9) + 264);
    gm_set_u32(R(5) - 32768, R(3));
    gm_set_u8(R(5) - 32768, R(4));
    R(3) = gm_u32(R(9) + 296);
    gm_set_u32(R(5) - 32768, R(3));
    gm_set_u16(R(11) + 2, R(0));
}

/* 0x801C78D0 fn_801C78D0 - __GXSetSUTexRegs (by use): the SU scale of every coordinate the TEV stages and indirect stages use
   called by: fn_801C52F0 */
static void gx_set_su_tex_regs(GM_CTX) {
    I2_FN(0x801C78D0u);
    NV_R(29, gm_u32(__GXDATA));
    R(0) = gm_u32(R(29) + 1508);
    cr_cmp_u(ctx, 0, R(0), 0xFFu);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 596);
        NV_R(28, 0);
        NV_R(23, 1);
        R(3) = rotl32(R(0), 22) & 0xFu;
        NV_R(27, rotl32(R(0), 16) & 0x7u);
        NV_R(26, R(3) + 1);
        for (;;) {
            cr_cmp_u(ctx, 0, R(28), R(27));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + 368);
                NV_R(25, R(0) & 0x7u);
                NV_R(24, rotl32(R(0), 29) & 0x7u);
            } else {
                cr_cmp_u(ctx, 0, R(28), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(29) + 368);
                    NV_R(25, rotl32(R(0), 26) & 0x7u);
                    NV_R(24, rotl32(R(0), 23) & 0x7u);
                } else {
                    cr_cmp_u(ctx, 0, R(28), 0x2u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(29) + 368);
                        NV_R(25, rotl32(R(0), 20) & 0x7u);
                        NV_R(24, rotl32(R(0), 17) & 0x7u);
                    } else {
                        cr_cmp_u(ctx, 0, R(28), 0x3u);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(29) + 368);
                            NV_R(25, rotl32(R(0), 14) & 0x7u);
                            NV_R(24, rotl32(R(0), 11) & 0x7u);
                        }
                    }
                }
            }
            R(3) = gm_u32(R(29) + 1508);
            { uint32_t s_ = R(24) & 63; R(0) = s_ > 31 ? 0 : R(23) << s_; }
            R(0) = R(3) &R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(25);
                R(4) = R(24);
                BL(0x801C798Cu, hle_fn_801C7840);
            }
            NV_R(28, R(28) + 1);
        }
        NV_R(28, gm_u32(__GXDATA));
        NV_R(27, 0);
        NV_R(23, 1);
        NV_R(31, R(28));
        NV_R(30, R(28) + 336);
        for (;;) {
            cr_cmp_u(ctx, 0, R(27), R(26));
            if (!CR_BIT(ctx, 0)) {
                R(11) = R(1) + 48;
                return;
            }
            GM_LOOP();
            R(0) = R(27) & 0x1u;
            CR0(ctx, R(0));
            R(0) = gm_u32(R(31) + 1444);
            R(3) = rotl32(R(27), 1) & 0xFFFFFFFCu;
            NV_R(25, R(0) & 0xFFFFFEFFu);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + R(3));
                NV_R(24, rotl32(R(0), 29) & 0x7u);
            } else {
                R(0) = gm_u32(R(30) + R(3));
                NV_R(24, rotl32(R(0), 17) & 0x7u);
            }
            cr_cmp_u(ctx, 0, R(25), 0xFFu);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(29) + 1508);
                { uint32_t s_ = R(24) & 63; R(0) = s_ > 31 ? 0 : R(23) << s_; }
                R(0) = R(3) &R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(28) + 1512);
                    { uint32_t s_ = R(27) & 63; R(0) = s_ > 31 ? 0 : R(23) << s_; }
                    R(0) = R(3) &R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(25);
                        R(4) = R(24);
                        BL(0x801C7A0Cu, hle_fn_801C7840);
                    }
                }
            }
            NV_R(31, R(31) + 4);
            NV_R(27, R(27) + 1);
        }
    }
    R(11) = R(1) + 48;
}

/* 0x801C7A40 __GXSetTmemConfig - __GXSetTmemConfig(config): the default texture memory regions to the BP
   called by: GXInit */
static void gx_set_tmem_config(GM_CTX) {
    GM_FN(0x801C7A40u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    cr_cmp_u(ctx, 0, R(3), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0xCC010000u;
        R(0) = 97;
        gm_set_u8(R(3) - 32768, R(0));
        R(4) = 0x8C0E0000u;
        R(4) = R(4) - 32768;
        R(5) = 0x900E0000u;
        gm_set_u32(R(3) - 32768, R(4));
        R(4) = 0x8D0E0000u;
        NV_R(31, 0x910E0000u);
        NV_R(30, 0x8E0E0000u);
        gm_set_u8(R(3) - 32768, R(0));
        R(5) = R(5) - 16384;
        R(12) = 0x920E0000u;
        R(11) = 0x8F0E0000u;
        gm_set_u32(R(3) - 32768, R(5));
        R(10) = 0x930E0000u;
        R(9) = 0xAC0E0000u;
        R(8) = 0xB00E0000u;
        gm_set_u8(R(3) - 32768, R(0));
        R(4) = R(4) - 30720;
        R(7) = 0xAD0E0000u;
        R(6) = 0xB10E0000u;
        gm_set_u32(R(3) - 32768, R(4));
        R(5) = 0xAE0E0000u;
        R(4) = 0xB20E0000u;
        NV_R(31, R(31) - 14336);
        gm_set_u8(R(3) - 32768, R(0));
        NV_R(30, R(30) - 28672);
        R(12) = R(12) - 12288;
        R(11) = R(11) - 26624;
        gm_set_u32(R(3) - 32768, R(31));
        R(10) = R(10) - 10240;
        R(9) = R(9) - 24576;
        R(8) = R(8) - 15360;
        gm_set_u8(R(3) - 32768, R(0));
        R(7) = R(7) - 22528;
        R(6) = R(6) - 13312;
        R(5) = R(5) - 20480;
        gm_set_u32(R(3) - 32768, R(30));
        R(4) = R(4) - 11264;
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(12));
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(11));
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(10));
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(9));
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(8));
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(7));
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(6));
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(5));
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(4));
        gm_set_u8(R(3) - 32768, R(0));
        R(5) = 0xAF0E0000u;
        R(4) = 0xB30E0000u;
        R(5) = R(5) - 18432;
        gm_set_u32(R(3) - 32768, R(5));
        R(4) = R(4) - 9216;
        gm_set_u8(R(3) - 32768, R(0));
        gm_set_u32(R(3) - 32768, R(4));
    } else {
        cr_cmp_u(ctx, 0, R(3), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0xCC010000u;
            R(0) = 97;
            gm_set_u8(R(3) - 32768, R(0));
            R(4) = 0x8C0E0000u;
            R(4) = R(4) - 32768;
            R(5) = 0x900E0000u;
            gm_set_u32(R(3) - 32768, R(4));
            R(4) = 0x8D0E0000u;
            NV_R(31, 0x910E0000u);
            NV_R(30, 0x8E0E0000u);
            gm_set_u8(R(3) - 32768, R(0));
            R(5) = R(5) - 16384;
            R(12) = 0x920E0000u;
            R(11) = 0x8F0E0000u;
            gm_set_u32(R(3) - 32768, R(5));
            R(10) = 0x930E0000u;
            R(9) = 0xAC0E0000u;
            R(8) = 0xB00E0000u;
            gm_set_u8(R(3) - 32768, R(0));
            R(4) = R(4) - 30720;
            R(7) = 0xAD0E0000u;
            R(6) = 0xB10E0000u;
            gm_set_u32(R(3) - 32768, R(4));
            R(5) = 0xAE0E0000u;
            R(4) = 0xB20E0000u;
            NV_R(31, R(31) - 14336);
            gm_set_u8(R(3) - 32768, R(0));
            NV_R(30, R(30) - 28672);
            R(12) = R(12) - 12288;
            R(11) = R(11) - 26624;
            gm_set_u32(R(3) - 32768, R(31));
            R(10) = R(10) - 10240;
            R(9) = R(9) - 24576;
            R(8) = R(8) - 8192;
            gm_set_u8(R(3) - 32768, R(0));
            R(7) = R(7) - 22528;
            R(6) = R(6) - 6144;
            R(5) = R(5) - 20480;
            gm_set_u32(R(3) - 32768, R(30));
            R(4) = R(4) - 4096;
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(12));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(11));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(10));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(9));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(8));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(7));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(6));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(5));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(4));
            gm_set_u8(R(3) - 32768, R(0));
            R(5) = 0xAF0E0000u;
            R(4) = 0xB30E0000u;
            R(5) = R(5) - 18432;
            gm_set_u32(R(3) - 32768, R(5));
            R(4) = R(4) - 2048;
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(4));
        } else {
            R(3) = 0xCC010000u;
            R(0) = 97;
            gm_set_u8(R(3) - 32768, R(0));
            R(4) = 0x8C0E0000u;
            R(4) = R(4) - 32768;
            R(5) = 0x900E0000u;
            gm_set_u32(R(3) - 32768, R(4));
            R(4) = 0x8D0E0000u;
            NV_R(30, 0x910E0000u);
            NV_R(31, 0x8E0E0000u);
            gm_set_u8(R(3) - 32768, R(0));
            R(5) = R(5) - 16384;
            R(12) = 0x920E0000u;
            R(11) = 0x8F0E0000u;
            gm_set_u32(R(3) - 32768, R(5));
            R(10) = 0x930E0000u;
            R(9) = 0xAC0E0000u;
            R(8) = 0xB00E0000u;
            gm_set_u8(R(3) - 32768, R(0));
            R(4) = R(4) - 31744;
            R(7) = 0xAD0E0000u;
            R(6) = 0xB10E0000u;
            gm_set_u32(R(3) - 32768, R(4));
            R(5) = 0xAE0E0000u;
            R(4) = 0xB20E0000u;
            NV_R(30, R(30) - 15360);
            gm_set_u8(R(3) - 32768, R(0));
            NV_R(31, R(31) - 30720);
            R(12) = R(12) - 14336;
            R(11) = R(11) - 29696;
            gm_set_u32(R(3) - 32768, R(30));
            R(10) = R(10) - 13312;
            R(9) = R(9) - 28672;
            R(8) = R(8) - 12288;
            gm_set_u8(R(3) - 32768, R(0));
            R(7) = R(7) - 27648;
            R(6) = R(6) - 11264;
            R(5) = R(5) - 26624;
            gm_set_u32(R(3) - 32768, R(31));
            R(4) = R(4) - 10240;
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(12));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(11));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(10));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(9));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(8));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(7));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(6));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(5));
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(4));
            gm_set_u8(R(3) - 32768, R(0));
            R(5) = 0xAF0E0000u;
            R(4) = 0xB30E0000u;
            R(5) = R(5) - 25600;
            gm_set_u32(R(3) - 32768, R(5));
            R(4) = R(4) - 9216;
            gm_set_u8(R(3) - 32768, R(0));
            gm_set_u32(R(3) - 32768, R(4));
        }
    }
}


/* ================================================================== GX: indirect textures */

/* 0x801C7D90 GXSetTevIndirect - GXSetTevIndirect(stage, indStage, fmt, bias, mtx, wrapS, wrapT, addPrev, utcLod, alpha)
   called by: GXSetTevDirect, hle_fn_801825A0, hle_fn_801C8180, fn_8029B420, fn_802B3B00, fn_802CB5F0, fn_802D01B0 */
static void gx_set_tev_indirect(GM_CTX) {
    GM_FN(0x801C7D90u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(12) = 0;
    R(12) = (rotl32(R(4), 0) & 0x3u) | (R(12) & ~0x3u);
    R(4) = R(3) + 16;
    R(12) = (rotl32(R(5), 2) & 0xCu) | (R(12) & ~0xCu);
    R(11) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(11) - 32768, R(0));
    R(12) = (rotl32(R(6), 4) & 0x70u) | (R(12) & ~0x70u);
    R(0) = 0;
    R(5) = gm_u8(R(1) + 27);
    R(12) = (rotl32(R(31), 7) & 0x180u) | (R(12) & ~0x180u);
    R(3) = gm_u32(__GXDATA);
    R(12) = (rotl32(R(7), 9) & 0x1E00u) | (R(12) & ~0x1E00u);
    R(12) = (rotl32(R(8), 13) & 0xE000u) | (R(12) & ~0xE000u);
    R(12) = (rotl32(R(9), 16) & 0x70000u) | (R(12) & ~0x70000u);
    R(12) = (rotl32(R(5), 19) & 0x80000u) | (R(12) & ~0x80000u);
    R(12) = (rotl32(R(10), 20) & 0x100000u) | (R(12) & ~0x100000u);
    R(12) = (rotl32(R(4), 24) & 0xFF000000u) | (R(12) & ~0xFF000000u);
    gm_set_u32(R(11) - 32768, R(12));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C7E00 fn_801C7E00 - GXSetIndTexMtx(id, offset, scaleExp) (by use): the 2x3 matrix in 11-bit fixed point with its scale
   called by: hle_fn_80180560, fn_8024E180, fn_8029B420, fn_802B1E70[hooked], fn_802C4D80, fn_802CC730, fn_802D01B0, fn_802D2A50, ... (9 in all) */
static void gx_set_ind_tex_mtx(GM_CTX) {
    GM_FRAME(64); GM_NV_KEEP; i2_epi_t i2_epi_ __attribute__((cleanup(i2_epi_end))) = { ctx, ctx->lr };   /* (a late frame) */
    R(6) = R(3) - 1;
    cr_cmp_u(ctx, 0, R(6), 0x2u);
    if (CR_BIT(ctx, 1)) {
        R(6) = R(3) - 5;
        cr_cmp_u(ctx, 0, R(6), 0x2u);
        if (CR_BIT(ctx, 1)) {
            R(6) = R(3) - 9;
            cr_cmp_u(ctx, 0, R(6), 0x2u);
            if (CR_BIT(ctx, 1)) R(6) = 0;
        }
    }
    LFS(6, D_9_44473e21);
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    LFS(1, R(4) + 0);
    R(10) = R(0) - R(6);
    LFS(0, R(4) + 12);
    R(9) = R(5) + 17;
    FS(1, F(6) * F(1));
    LFS(3, R(4) + 4);
    FS(0, F(6) * F(0));
    LFS(2, R(4) + 16);
    FS(3, F(6) * F(3));
    R(7) = 0xCC010000u;
    ctx->f[5].u = fctiw_bits(F(1), 1);
    LFS(1, R(4) + 8);
    ctx->f[4].u = fctiw_bits(F(0), 1);
    LFS(0, R(4) + 20);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[5].u); }
    FS(2, F(6) * F(2));
    R(8) = 97;
    ctx->f[3].u = fctiw_bits(F(3), 1);
    ctx->f[2].u = fctiw_bits(F(2), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[4].u); }
    FS(1, F(6) * F(1));
    R(0) = gm_u32(R(1) + 12);
    R(5) = 0;
    R(5) = (rotl32(R(0), 0) & 0x7FFu) | (R(5) & ~0x7FFu);
    R(0) = gm_u32(R(1) + 20);
    FS(0, F(6) * F(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[3].u); }
    ctx->f[1].u = fctiw_bits(F(1), 1);
    R(5) = (rotl32(R(0), 11) & 0x3FF800u) | (R(5) & ~0x3FF800u);
    R(4) = R(10) + 6;
    { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[2].u); }
    R(5) = (rotl32(R(9), 22) & 0xC00000u) | (R(5) & ~0xC00000u);
    ctx->f[0].u = fctiw_bits(F(0), 1);
    R(5) = (rotl32(R(4), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    gm_set_u8(R(7) - 32768, R(8));
    R(3) = gm_u32(R(1) + 28);
    R(6) = 0;
    gm_set_u32(R(7) - 32768, R(5));
    R(0) = gm_u32(R(1) + 36);
    R(6) = (rotl32(R(3), 0) & 0x7FFu) | (R(6) & ~0x7FFu);
    { uint32_t ea_ = (uint32_t)(R(1) + 40); st64(base, ea_, ctx->f[1].u); }
    R(4) = R(10) + 7;
    R(6) = (rotl32(R(0), 11) & 0x3FF800u) | (R(6) & ~0x3FF800u);
    R(5) = 0;
    { uint32_t ea_ = (uint32_t)(R(1) + 48); st64(base, ea_, ctx->f[0].u); }
    R(6) = (rotl32(R(9), 20) & 0xC00000u) | (R(6) & ~0xC00000u);
    R(6) = (rotl32(R(4), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    R(3) = gm_u32(R(1) + 44);
    gm_set_u8(R(7) - 32768, R(8));
    R(4) = R(10) + 8;
    R(5) = (rotl32(R(3), 0) & 0x7FFu) | (R(5) & ~0x7FFu);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(R(7) - 32768, R(6));
    R(5) = (rotl32(R(0), 11) & 0x3FF800u) | (R(5) & ~0x3FF800u);
    R(3) = gm_u32(__GXDATA);
    R(5) = (rotl32(R(9), 18) & 0xC00000u) | (R(5) & ~0xC00000u);
    gm_set_u8(R(7) - 32768, R(8));
    R(5) = (rotl32(R(4), 24) & 0xFF000000u) | (R(5) & ~0xFF000000u);
    R(0) = 0;
    gm_set_u32(R(7) - 32768, R(5));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C7F40 fn_801C7F40 - GXSetIndTexCoordScale(indStage, s, t) (by use)
   called by: __GXInitGX, hle_fn_801825A0, fn_8029B420, fn_802B3B00, fn_802C4D80, fn_802CB5F0, fn_802D01B0, fn_802D2A50 */
static void gx_set_ind_tex_coord_scale(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(8) = gm_u32(__GXDATA);
        R(6) = 37;
        R(3) = 0xCC010000u;
        R(0) = 97;
        R(7) = gm_u32(R(8) + 376);
        R(7) = (rotl32(R(4), 0) & 0xFu) | (R(7) & ~0xFu);
        R(7) = (rotl32(R(5), 4) & 0xF0u) | (R(7) & ~0xF0u);
        R(7) = (rotl32(R(6), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
        gm_set_u32(R(8) + 376, R(7));
        gm_set_u8(R(3) - 32768, R(0));
        R(0) = gm_u32(R(8) + 376);
        gm_set_u32(R(3) - 32768, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(8) = gm_u32(__GXDATA);
            R(6) = 37;
            R(3) = 0xCC010000u;
            R(0) = 97;
            R(7) = gm_u32(R(8) + 376);
            R(7) = (rotl32(R(4), 8) & 0xF00u) | (R(7) & ~0xF00u);
            R(7) = (rotl32(R(5), 12) & 0xF000u) | (R(7) & ~0xF000u);
            R(7) = (rotl32(R(6), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
            gm_set_u32(R(8) + 376, R(7));
            gm_set_u8(R(3) - 32768, R(0));
            R(0) = gm_u32(R(8) + 376);
            gm_set_u32(R(3) - 32768, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 2)) {
                R(8) = gm_u32(__GXDATA);
                R(6) = 38;
                R(3) = 0xCC010000u;
                R(0) = 97;
                R(7) = gm_u32(R(8) + 380);
                R(7) = (rotl32(R(4), 0) & 0xFu) | (R(7) & ~0xFu);
                R(7) = (rotl32(R(5), 4) & 0xF0u) | (R(7) & ~0xF0u);
                R(7) = (rotl32(R(6), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
                gm_set_u32(R(8) + 380, R(7));
                gm_set_u8(R(3) - 32768, R(0));
                R(0) = gm_u32(R(8) + 380);
                gm_set_u32(R(3) - 32768, R(0));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                if (CR_BIT(ctx, 2)) {
                    R(8) = gm_u32(__GXDATA);
                    R(6) = 38;
                    R(3) = 0xCC010000u;
                    R(0) = 97;
                    R(7) = gm_u32(R(8) + 380);
                    R(7) = (rotl32(R(4), 8) & 0xF00u) | (R(7) & ~0xF00u);
                    R(7) = (rotl32(R(5), 12) & 0xF000u) | (R(7) & ~0xF000u);
                    R(7) = (rotl32(R(6), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
                    gm_set_u32(R(8) + 380, R(7));
                    gm_set_u8(R(3) - 32768, R(0));
                    R(0) = gm_u32(R(8) + 380);
                    gm_set_u32(R(3) - 32768, R(0));
                }
            }
        }
    }
    R(3) = gm_u32(__GXDATA);
    R(0) = 0;
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C8040 fn_801C8040 - GXSetIndTexOrder(indStage, coord, map) (by use)
   called by: hle_fn_801825A0, fn_8029B420, fn_802B3B00, fn_802C4D80, fn_802CB5F0, fn_802D01B0 */
static void gx_set_ind_tex_order(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(5), 255);
    if (CR_BIT(ctx, 2)) R(5) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 255);
    if (CR_BIT(ctx, 2)) R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(__GXDATA);
        R(0) = gm_u32(R(3) + 368);
        R(0) = (rotl32(R(5), 0) & 0x7u) | (R(0) & ~0x7u);
        R(0) = (rotl32(R(4), 3) & 0x38u) | (R(0) & ~0x38u);
        gm_set_u32(R(3) + 368, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(__GXDATA);
            R(0) = gm_u32(R(3) + 368);
            R(0) = (rotl32(R(5), 6) & 0x1C0u) | (R(0) & ~0x1C0u);
            R(0) = (rotl32(R(4), 9) & 0xE00u) | (R(0) & ~0xE00u);
            gm_set_u32(R(3) + 368, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(__GXDATA);
                R(0) = gm_u32(R(3) + 368);
                R(0) = (rotl32(R(5), 12) & 0x7000u) | (R(0) & ~0x7000u);
                R(0) = (rotl32(R(4), 15) & 0x38000u) | (R(0) & ~0x38000u);
                gm_set_u32(R(3) + 368, R(0));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(__GXDATA);
                    R(0) = gm_u32(R(3) + 368);
                    R(0) = (rotl32(R(5), 18) & 0x1C0000u) | (R(0) & ~0x1C0000u);
                    R(0) = (rotl32(R(4), 21) & 0xE00000u) | (R(0) & ~0xE00000u);
                    gm_set_u32(R(3) + 368, R(0));
                }
            }
        }
    }
    R(4) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = 0;
    R(5) = gm_u32(__GXDATA);
    R(3) = gm_u32(R(5) + 368);
    gm_set_u32(R(4) - 32768, R(3));
    R(3) = gm_u32(R(5) + 1532);
    R(3) = R(3) | 0x3u;
    gm_set_u32(R(5) + 1532, R(3));
    gm_set_u16(R(5) + 2, R(0));
}

/* 0x801C8110 GXSetNumIndStages - GXSetNumIndStages(n)
   called by: DisableIndirectTexturing__3m3dFv, __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, ... (58 in all) */
static void gx_set_num_ind_stages(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(4) + 596);
    R(0) = (rotl32(R(3), 16) & 0x70000u) | (R(0) & ~0x70000u);
    gm_set_u32(R(4) + 596, R(0));
    R(0) = gm_u32(R(4) + 1532);
    R(0) = R(0) | 0x6u;
    gm_set_u32(R(4) + 1532, R(0));
}

/* 0x801C8130 GXSetTevDirect - GXSetTevDirect(stage)
   called by: DisableIndirectTexturing__3m3dFv, __GXInitGX, fn_80014BF0, fn_80082740, fn_8008A9C0, fn_800CB8A0, fn_800CBAE0, fn_800CBD20, ... (38 in all) */
static void gx_set_tev_direct(GM_CTX) {
    I2_FN(0x801C8130u);
    R(4) = 0;
    R(5) = 0;
    R(0) = 0;
    R(6) = 0;
    R(7) = 0;
    gm_set_u32(R(1) + 8, R(0));
    R(8) = 0;
    R(9) = 0;
    R(10) = 0;
    gm_set_u32(R(1) + 12, R(0));
    BL(0x801C8168u, hle_GXSetTevIndirect);
}

/* 0x801C8180 fn_801C8180 - GXSetTevIndWarp(stage, indStage, signedOffset, replaceMode, mtx) (by use)
   called by: fn_802C4D80 */
static void gx_set_tev_ind_warp(GM_CTX) {
    I2_FN(0x801C8180u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    R(8) = 0;
    if (!CR_BIT(ctx, 2)) R(8) = 6;
    R(6) = 0;
    gm_set_u32(R(1) + 8, R(6));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(5) = 0;
    gm_set_u32(R(1) + 12, R(6));
    if (!CR_BIT(ctx, 2)) R(6) = 7;
    R(9) = R(8);
    R(10) = 0;
    BL(0x801C81C4u, hle_GXSetTevIndirect);
}

/* 0x801C81E0 fn_801C81E0 - __GXUpdateBPMask (by use): empty in this SDK
   called by: fn_801C52F0 */
static void gx_update_bp_mask(GM_CTX) {

}

/* 0x801C81F0 __GXSetIndirectMask - __GXSetIndirectMask(mask)
   called by: GXInit, fn_8016AD30, fn_80170F40, fn_802BB2A0, gm_ead_lib.c, gm_egg.c */
static void gx_set_indirect_mask(GM_CTX) {
    R(7) = gm_u32(__GXDATA);
    R(4) = 0xCC010000u;
    R(5) = 97;
    R(0) = 0;
    R(6) = gm_u32(R(7) + 372);
    R(6) = (rotl32(R(3), 0) & 0xFFu) | (R(6) & ~0xFFu);
    gm_set_u32(R(7) + 372, R(6));
    gm_set_u8(R(4) - 32768, R(5));
    R(3) = gm_u32(R(7) + 372);
    gm_set_u32(R(4) - 32768, R(3));
    gm_set_u16(R(7) + 2, R(0));
}

/* 0x801C8220 __GXFlushTextureState - __GXFlushTextureState: the BP mask again (a texture-state flush)
   called by: GXInit, GXInvalidateTexAll, GXSetFieldMode, fn_801C7550 */
static void gx_flush_texture_state(GM_CTX) {
    R(4) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = 0;
    R(5) = gm_u32(__GXDATA);
    R(3) = gm_u32(R(5) + 372);
    gm_set_u32(R(4) - 32768, R(3));
    gm_set_u16(R(5) + 2, R(0));
}


/* ================================================================== GX: TEV */

/* 0x801C8250 GXSetTevOp - GXSetTevOp(stage, mode): the colour and alpha combiners of a preset mode
   called by: __GXInitGX, fn_8016AD30, fn_80170F40, hle_fn_80171680, hle_fn_8017F0B0, hle_fn_80188DF0, fn_8022C9C0, fn_802BB2A0, ... (13 in all) */
static void gx_set_tev_op(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = D_80341400;
    if (!CR_BIT(ctx, 2)) {
        R(6) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = D_80341400_14;
        R(0) = D_80341400_3C;
        R(8) = R(4) + R(6);
        R(9) = R(0) + R(6);
    } else {
        R(6) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = D_80341400;
        R(0) = D_80341400_28;
        R(8) = R(4) + R(6);
        R(9) = R(0) + R(6);
    }
    R(7) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(8) + 0);
    R(4) = 0xCC010000u;
    R(6) = R(7) + R(0);
    R(5) = 97;
    R(8) = gm_u32(R(6) + 384);
    R(0) = 0;
    gm_set_u8(R(4) - 32768, R(5));
    R(8) = R(8) & 0xFF000000u;
    R(8) = (rotl32(R(3), 0) & 0xFFFFFFu) | (R(8) & ~0xFFFFFFu);
    gm_set_u32(R(4) - 32768, R(8));
    gm_set_u32(R(6) + 384, R(8));
    R(8) = gm_u32(R(6) + 448);
    R(3) = gm_u32(R(9) + 0);
    R(8) = R(8) & 0xFF00000Fu;
    gm_set_u8(R(4) - 32768, R(5));
    R(8) = (rotl32(R(3), 0) & 0xFFFFF0u) | (R(8) & ~0xFFFFF0u);
    gm_set_u32(R(4) - 32768, R(8));
    gm_set_u32(R(6) + 448, R(8));
    gm_set_u16(R(7) + 2, R(0));
}

/* 0x801C82F0 GXSetTevColorIn - GXSetTevColorIn(stage, a, b, c, d)
   called by: fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AB50, ... (60 in all) */
static void gx_set_tev_color_in(GM_CTX) {
    R(11) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = 0xCC010000u;
    R(8) = 97;
    R(10) = R(11) + R(0);
    R(0) = 0;
    R(9) = gm_u32(R(10) + 384);
    R(9) = (rotl32(R(4), 12) & 0xF000u) | (R(9) & ~0xF000u);
    R(9) = (rotl32(R(5), 8) & 0xF00u) | (R(9) & ~0xF00u);
    gm_set_u8(R(3) - 32768, R(8));
    R(9) = (rotl32(R(6), 4) & 0xF0u) | (R(9) & ~0xF0u);
    R(9) = (rotl32(R(7), 0) & 0xFu) | (R(9) & ~0xFu);
    gm_set_u32(R(3) - 32768, R(9));
    gm_set_u32(R(10) + 384, R(9));
    gm_set_u16(R(11) + 2, R(0));
}

/* 0x801C8330 GXSetTevAlphaIn - GXSetTevAlphaIn(stage, a, b, c, d)
   called by: fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AB50, ... (62 in all) */
static void gx_set_tev_alpha_in(GM_CTX) {
    R(11) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = 0xCC010000u;
    R(8) = 97;
    R(10) = R(11) + R(0);
    R(0) = 0;
    R(9) = gm_u32(R(10) + 448);
    R(9) = (rotl32(R(4), 13) & 0xE000u) | (R(9) & ~0xE000u);
    R(9) = (rotl32(R(5), 10) & 0x1C00u) | (R(9) & ~0x1C00u);
    gm_set_u8(R(3) - 32768, R(8));
    R(9) = (rotl32(R(6), 7) & 0x380u) | (R(9) & ~0x380u);
    R(9) = (rotl32(R(7), 4) & 0x70u) | (R(9) & ~0x70u);
    gm_set_u32(R(3) - 32768, R(9));
    gm_set_u32(R(10) + 448, R(9));
    gm_set_u16(R(11) + 2, R(0));
}

/* 0x801C8370 GXSetTevColorOp - GXSetTevColorOp(stage, op, bias, scale, clamp, reg)
   called by: fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AB50, ... (60 in all) */
static void gx_set_tev_color_op(GM_CTX) {
    R(10) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(9) = R(10) + R(0);
    R(11) = gm_u32(R(9) + 384);
    R(11) = (rotl32(R(4), 18) & 0x40000u) | (R(11) & ~0x40000u);
    if (CR_BIT(ctx, 1)) {
        R(11) = (rotl32(R(4), 19) & 0x300000u) | (R(11) & ~0x300000u);
        R(11) = R(11) | 0x30000u;
    } else {
        R(11) = (rotl32(R(6), 20) & 0x300000u) | (R(11) & ~0x300000u);
        R(11) = (rotl32(R(5), 16) & 0x30000u) | (R(11) & ~0x30000u);
    }
    R(3) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(3) - 32768, R(0));
    R(11) = (rotl32(R(7), 19) & 0x80000u) | (R(11) & ~0x80000u);
    R(11) = (rotl32(R(8), 22) & 0xC00000u) | (R(11) & ~0xC00000u);
    R(0) = 0;
    gm_set_u32(R(3) - 32768, R(11));
    gm_set_u32(R(9) + 384, R(11));
    gm_set_u16(R(10) + 2, R(0));
}

/* 0x801C83D0 GXSetTevAlphaOp - GXSetTevAlphaOp(stage, op, bias, scale, clamp, reg)
   called by: fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AB50, ... (58 in all) */
static void gx_set_tev_alpha_op(GM_CTX) {
    R(10) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(9) = R(10) + R(0);
    R(11) = gm_u32(R(9) + 448);
    R(11) = (rotl32(R(4), 18) & 0x40000u) | (R(11) & ~0x40000u);
    if (CR_BIT(ctx, 1)) {
        R(11) = (rotl32(R(4), 19) & 0x300000u) | (R(11) & ~0x300000u);
        R(11) = R(11) | 0x30000u;
    } else {
        R(11) = (rotl32(R(6), 20) & 0x300000u) | (R(11) & ~0x300000u);
        R(11) = (rotl32(R(5), 16) & 0x30000u) | (R(11) & ~0x30000u);
    }
    R(3) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(3) - 32768, R(0));
    R(11) = (rotl32(R(7), 19) & 0x80000u) | (R(11) & ~0x80000u);
    R(11) = (rotl32(R(8), 22) & 0xC00000u) | (R(11) & ~0xC00000u);
    R(0) = 0;
    gm_set_u32(R(3) - 32768, R(11));
    gm_set_u32(R(9) + 448, R(11));
    gm_set_u16(R(10) + 2, R(0));
}

/* 0x801C8430 GXSetTevColor - GXSetTevColor(reg, color)
   called by: fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, fn_8000AB50, ... (45 in all) */
static void gx_set_tev_color(GM_CTX) {
    R(8) = gm_u32(R(4) + 0);
    R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(4) = 0xCC010000u;
    R(5) = 97;
    gm_set_u8(R(4) - 32768, R(5));
    R(0) = R(3) + 224;
    R(7) = rotl32(R(0), 24) & 0xFF000000u;
    R(7) = (rotl32(R(8), 8) & 0xFFu) | (R(7) & ~0xFFu);
    R(0) = R(3) + 225;
    R(7) = (rotl32(R(8), 12) & 0xFF000u) | (R(7) & ~0xFF000u);
    gm_set_u32(R(4) - 32768, R(7));
    R(6) = rotl32(R(0), 24) & 0xFF000000u;
    R(3) = gm_u32(__GXDATA);
    gm_set_u8(R(4) - 32768, R(5));
    R(6) = (rotl32(R(8), 24) & 0xFFu) | (R(6) & ~0xFFu);
    R(6) = (rotl32(R(8), 28) & 0xFF000u) | (R(6) & ~0xFF000u);
    R(0) = 0;
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u8(R(4) - 32768, R(5));
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u8(R(4) - 32768, R(5));
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C8490 GXSetTevColorS10 - GXSetTevColorS10(reg, color)
   called by: hle_fn_801825A0, fn_802B3B00 */
static void gx_set_tev_color_s10(GM_CTX) {
    R(8) = gm_u32(R(4) + 0);
    R(6) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(9) = gm_u32(R(4) + 4);
    R(5) = 0xCC010000u;
    R(4) = 97;
    R(0) = R(6) + 224;
    gm_set_u8(R(5) - 32768, R(4));
    R(7) = rotl32(R(0), 24) & 0xFF000000u;
    R(7) = (rotl32(R(8), 16) & 0x7FFu) | (R(7) & ~0x7FFu);
    R(6) = R(6) + 225;
    R(7) = (rotl32(R(9), 12) & 0x7FF000u) | (R(7) & ~0x7FF000u);
    gm_set_u32(R(5) - 32768, R(7));
    R(6) = rotl32(R(6), 24) & 0xFF000000u;
    R(3) = gm_u32(__GXDATA);
    gm_set_u8(R(5) - 32768, R(4));
    R(6) = (rotl32(R(9), 16) & 0x7FFu) | (R(6) & ~0x7FFu);
    R(6) = (rotl32(R(8), 12) & 0x7FF000u) | (R(6) & ~0x7FF000u);
    R(0) = 0;
    gm_set_u32(R(5) - 32768, R(6));
    gm_set_u8(R(5) - 32768, R(4));
    gm_set_u32(R(5) - 32768, R(6));
    gm_set_u8(R(5) - 32768, R(4));
    gm_set_u32(R(5) - 32768, R(6));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C8500 GXSetTevKColor - GXSetTevKColor(reg, color)
   called by: hle_fn_801825A0, fn_8024E180, fn_8029C080, fn_802B3B00, fn_802CB4B0, fn_802CC050, fn_802CC730, fn_802CF1E0, ... (15 in all) */
static void gx_set_tev_k_color(GM_CTX) {
    R(9) = gm_u32(R(4) + 0);
    R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(4) = 0xCC010000u;
    R(5) = 97;
    gm_set_u8(R(4) - 32768, R(5));
    R(0) = R(3) + 224;
    R(7) = 8;
    R(8) = rotl32(R(0), 24) & 0xFF000000u;
    R(0) = R(3) + 225;
    R(8) = (rotl32(R(9), 8) & 0xFFu) | (R(8) & ~0xFFu);
    R(3) = gm_u32(__GXDATA);
    R(8) = (rotl32(R(9), 12) & 0xFF000u) | (R(8) & ~0xFF000u);
    R(6) = rotl32(R(0), 24) & 0xFF000000u;
    R(8) = (rotl32(R(7), 20) & 0xF00000u) | (R(8) & ~0xF00000u);
    gm_set_u32(R(4) - 32768, R(8));
    R(6) = (rotl32(R(9), 24) & 0xFFu) | (R(6) & ~0xFFu);
    R(0) = 0;
    R(6) = (rotl32(R(9), 28) & 0xFF000u) | (R(6) & ~0xFF000u);
    gm_set_u8(R(4) - 32768, R(5));
    R(6) = (rotl32(R(7), 20) & 0xF00000u) | (R(6) & ~0xF00000u);
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C8560 GXSetTevKColorSel - GXSetTevKColorSel(stage, sel)
   called by: __GXInitGX, hle_fn_801825A0, fn_8029B420, fn_802B3B00, fn_802CB4B0, fn_802CB5F0, fn_802CB7B0, fn_802CF1E0, ... (11 in all) */
static void gx_set_tev_k_color_sel(GM_CTX) {
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    R(5) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 1) & 0xFFFFFFFCu;
    R(3) = R(5) + R(0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 512);
        R(0) = (rotl32(R(4), 4) & 0x1F0u) | (R(0) & ~0x1F0u);
        gm_set_u32(R(3) + 512, R(0));
    } else {
        R(0) = gm_u32(R(3) + 512);
        R(0) = (rotl32(R(4), 14) & 0x7C000u) | (R(0) & ~0x7C000u);
        gm_set_u32(R(3) + 512, R(0));
    }
    R(4) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = 0;
    R(3) = gm_u32(R(3) + 512);
    gm_set_u32(R(4) - 32768, R(3));
    gm_set_u16(R(5) + 2, R(0));
}

/* 0x801C85B0 GXSetTevKAlphaSel - GXSetTevKAlphaSel(stage, sel)
   called by: __GXInitGX, hle_fn_801825A0, fn_8029B420, fn_802B3B00, fn_802C1A30, fn_802CB4B0, fn_802CB5F0, fn_802CB7B0, ... (12 in all) */
static void gx_set_tev_k_alpha_sel(GM_CTX) {
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    R(5) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 1) & 0xFFFFFFFCu;
    R(3) = R(5) + R(0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 512);
        R(0) = (rotl32(R(4), 9) & 0x3E00u) | (R(0) & ~0x3E00u);
        gm_set_u32(R(3) + 512, R(0));
    } else {
        R(0) = gm_u32(R(3) + 512);
        R(0) = (rotl32(R(4), 19) & 0xF80000u) | (R(0) & ~0xF80000u);
        gm_set_u32(R(3) + 512, R(0));
    }
    R(4) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = 0;
    R(3) = gm_u32(R(3) + 512);
    gm_set_u32(R(4) - 32768, R(3));
    gm_set_u16(R(5) + 2, R(0));
}

/* 0x801C8600 GXSetTevSwapMode - GXSetTevSwapMode(stage, ras, tex)
   called by: __GXInitGX, fn_8008B110, fn_8008B830, fn_8008BA00, fn_800E55F0[hooked], fn_8010A3E0, hle_fn_80175170, hle_fn_8017F0B0, ... (30 in all) */
static void gx_set_tev_swap_mode(GM_CTX) {
    R(9) = gm_u32(__GXDATA);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = 0xCC010000u;
    R(3) = 97;
    R(8) = R(9) + R(0);
    R(0) = 0;
    R(7) = gm_u32(R(8) + 448);
    R(7) = (rotl32(R(4), 0) & 0x3u) | (R(7) & ~0x3u);
    R(7) = (rotl32(R(5), 2) & 0xCu) | (R(7) & ~0xCu);
    gm_set_u32(R(8) + 448, R(7));
    gm_set_u8(R(6) - 32768, R(3));
    R(3) = gm_u32(R(8) + 448);
    gm_set_u32(R(6) - 32768, R(3));
    gm_set_u16(R(9) + 2, R(0));
}

/* 0x801C8640 GXSetTevSwapModeTable - GXSetTevSwapModeTable(table, r, g, b, a)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (51 in all) */
static void gx_set_tev_swap_mode_table(GM_CTX) {
    GM_FN(0x801C8640u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(11) = rotl32(R(3), 3) & 0xFFFFFFF8u;
    R(12) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(8) = 0xCC010000u;
    R(9) = 97;
    R(3) = R(12) + 1;
    R(0) = 0;
    NV_R(30, gm_u32(__GXDATA));
    NV_R(31, R(30) + 512);
    R(10) = gm_u32(R(31) + R(11));
    R(10) = (rotl32(R(4), 0) & 0x3u) | (R(10) & ~0x3u);
    R(10) = (rotl32(R(5), 2) & 0xCu) | (R(10) & ~0xCu);
    gm_set_u32(R(31) + R(11), R(10));
    R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    gm_set_u8(R(8) - 32768, R(9));
    R(3) = gm_u32(R(31) + R(11));
    gm_set_u32(R(8) - 32768, R(3));
    R(3) = gm_u32(R(31) + R(4));
    R(3) = (rotl32(R(6), 0) & 0x3u) | (R(3) & ~0x3u);
    R(3) = (rotl32(R(7), 2) & 0xCu) | (R(3) & ~0xCu);
    gm_set_u32(R(31) + R(4), R(3));
    gm_set_u8(R(8) - 32768, R(9));
    R(3) = gm_u32(R(31) + R(4));
    gm_set_u32(R(8) - 32768, R(3));
    gm_set_u16(R(30) + 2, R(0));
}

/* 0x801C86C0 GXSetAlphaCompare - GXSetAlphaCompare(comp0, ref0, op, comp1, ref1)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (54 in all) */
static void gx_set_alpha_compare(GM_CTX) {
    R(8) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(8) - 32768, R(0));
    R(9) = 0xF3000000u;
    R(9) = (rotl32(R(4), 0) & 0xFFu) | (R(9) & ~0xFFu);
    R(4) = gm_u32(__GXDATA);
    R(9) = (rotl32(R(7), 8) & 0xFF00u) | (R(9) & ~0xFF00u);
    R(0) = 0;
    R(9) = (rotl32(R(3), 16) & 0x70000u) | (R(9) & ~0x70000u);
    R(9) = (rotl32(R(6), 19) & 0x380000u) | (R(9) & ~0x380000u);
    R(9) = (rotl32(R(5), 22) & 0xC00000u) | (R(9) & ~0xC00000u);
    gm_set_u32(R(8) - 32768, R(9));
    gm_set_u16(R(4) + 2, R(0));
}

/* 0x801C8700 fn_801C8700 - GXSetZTexture(op, fmt, bias) (by use)
   called by: __GXInitGX, fn_800E54E0[hooked], hle_fn_80188DF0, hle_fn_8018A100, fn_8022C9C0, fn_8022DAF0, fn_802BBA30, fn_802C1D10, ... (13 in all) */
static void gx_set_z_texture(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 17);
    R(7) = 0;
    R(0) = 244;
    R(7) = (rotl32(R(5), 0) & 0xFFFFFFu) | (R(7) & ~0xFFFFFFu);
    R(7) = (rotl32(R(0), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 19);
        if (CR_BIT(ctx, 2)) {
            R(5) = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 22);
            if (CR_BIT(ctx, 2)) {
                R(5) = 2;
            } else {
                R(5) = 2;
            }
        }
    }
    R(4) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(4) - 32768, R(0));
    R(6) = 0;
    R(6) = (rotl32(R(5), 0) & 0x3u) | (R(6) & ~0x3u);
    R(5) = 245;
    gm_set_u32(R(4) - 32768, R(7));
    R(6) = (rotl32(R(3), 2) & 0xCu) | (R(6) & ~0xCu);
    R(3) = gm_u32(__GXDATA);
    R(6) = (rotl32(R(5), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = 0;
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C8790 GXSetTevOrder - GXSetTevOrder(stage, coord, map, color)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (64 in all) */
static void gx_set_tev_order(GM_CTX) {
    R(11) = R(5) & 0xFFFFFEFFu;
    R(7) = 8;
    R(9) = rotl32(R(3), 1) & 0x1u;
    R(10) = gm_u32(__GXDATA);
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(7)) + (uint32_t)(R(11)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(8) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    { uint64_t t_ = (uint64_t)(uint32_t)(R(7)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(9) = R(9) + R(3);
    R(7) = R(10) + R(8);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 8);
    R(8) = rotl32(R(9), 1) & 0xFFFFFFFCu;
    { uint32_t a_ = R(0); R(0) = 0x8u - a_; ctx->xer_ca = 0x8u >= a_; }
    gm_set_u32(R(7) + 1444, R(5));
    R(7) = R(10) + R(8);
    R(9) = R(11) & ~R(0);
    if (CR_BIT(ctx, 0)) {
        R(0) = 1;
        R(8) = gm_u32(R(10) + 1512);
        { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
        R(0) = R(8) |R(0);
        gm_set_u32(R(10) + 1512, R(0));
    } else {
        R(0) = 1;
        R(8) = gm_u32(R(10) + 1512);
        { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
        R(4) = 0;
        R(0) = R(8) & ~R(0);
        gm_set_u32(R(10) + 1512, R(0));
    }
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(8) = gm_u32(R(7) + 336);
        cr_cmp_s(ctx, 0, (int32_t)R(6), 255);
        R(8) = (rotl32(R(9), 0) & 0x7u) | (R(8) & ~0x7u);
        R(8) = (rotl32(R(4), 3) & 0x38u) | (R(8) & ~0x38u);
        gm_set_u32(R(7) + 336, R(8));
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
            R(3) = D_80341450;
            R(0) = gm_u32(R(3) + R(0));
        } else {
            R(0) = 7;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(5), 255);
        R(8) = (rotl32(R(0), 7) & 0x380u) | (R(8) & ~0x380u);
        gm_set_u32(R(7) + 336, R(8));
        R(3) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(5) & 0x100u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) R(3) = 1;
        }
        R(8) = (rotl32(R(3), 6) & 0x40u) | (R(8) & ~0x40u);
        gm_set_u32(R(7) + 336, R(8));
    } else {
        R(8) = gm_u32(R(7) + 336);
        cr_cmp_s(ctx, 0, (int32_t)R(6), 255);
        R(8) = (rotl32(R(9), 12) & 0x7000u) | (R(8) & ~0x7000u);
        R(8) = (rotl32(R(4), 15) & 0x38000u) | (R(8) & ~0x38000u);
        gm_set_u32(R(7) + 336, R(8));
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
            R(3) = D_80341450;
            R(0) = gm_u32(R(3) + R(0));
        } else {
            R(0) = 7;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(5), 255);
        R(8) = (rotl32(R(0), 19) & 0x380000u) | (R(8) & ~0x380000u);
        gm_set_u32(R(7) + 336, R(8));
        R(3) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(5) & 0x100u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) R(3) = 1;
        }
        R(8) = (rotl32(R(3), 18) & 0x40000u) | (R(8) & ~0x40000u);
        gm_set_u32(R(7) + 336, R(8));
    }
    R(4) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = 0;
    R(5) = gm_u32(__GXDATA);
    R(3) = gm_u32(R(7) + 336);
    gm_set_u32(R(4) - 32768, R(3));
    gm_set_u16(R(5) + 2, R(0));
    R(0) = gm_u32(R(5) + 1532);
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(5) + 1532, R(0));
}

/* 0x801C88F0 GXSetNumTevStages - GXSetNumTevStages(n)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (65 in all) */
static void gx_set_num_tev_stages(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = R(3) - 1;
    R(3) = gm_u32(R(4) + 596);
    R(3) = (rotl32(R(0), 10) & 0x3C00u) | (R(3) & ~0x3C00u);
    gm_set_u32(R(4) + 596, R(3));
    R(0) = gm_u32(R(4) + 1532);
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(4) + 1532, R(0));
}


/* ================================================================== GX: the pixel engine */

/* 0x801C8920 GXSetFog - GXSetFog(type, start, end, near, far, color)
   called by: SetupLYTDrawing__Fv, __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, ... (44 in all) */
static void gx_set_fog(GM_CTX) {
    I2_FN(0x801C8920u);
    NV_R(31, R(3) & 0x7u);
    NV_R(30, rotl32(R(3), 29) & 0x1u);
    CR0(ctx, R(30));
    NV_R(29, R(4));
    if (CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(4), F(3));
        if (CR_BIT(ctx, 2)) {
            LFS(3, F_0_E238);
            LFS(4, F_0_5_E240);
            FMR(31, 3);
        } else {
            cr_fcmp(ctx, 0, F(2), F(1));
            if (!CR_BIT(ctx, 2)) {
                FS(0, F(4) - F(3));
                FS(2, F(2) - F(1));
                FS(3, F(4) * F(3));
                FS(4, F(4) / F(0));
                FS(0, F(0) * F(2));
                FS(31, F(1) / F(2));
                FS(3, F(3) / F(0));
            } else {
                LFS(3, F_0_E238);
                LFS(4, F_0_5_E240);
                FMR(31, 3);
            }
        }
        LFS(1, F_0_5_E240);
        NV_R(28, 0);
        { uint32_t ea_ = (uint32_t)(D_1); ctx->f[0].u = ld64(base, ea_); }
        for (;;) {
            cr_fcmp(ctx, 0, F(4), F(0));
            if (!CR_BIT(ctx, 1)) break;
            GM_LOOP();
            FS(4, F(4) * F(1));
            NV_R(28, R(28) + 1);
        }
        { uint32_t ea_ = (uint32_t)(D_0_5); ctx->f[0].u = ld64(base, ea_); }
        LFS(2, F_2_E250);
        LFS(1, F_0_E238);
        for (;;) {
            cr_fcmp(ctx, 0, F(4), F(1));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 2) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) break;
            cr_fcmp(ctx, 0, F(4), F(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            FS(4, F(4) * F(2));
            NV_R(28, R(28) - 1);
        }
        R(0) = R(28) + 1;
        R(3) = 1;
        { uint32_t s_ = R(0) & 63; R(3) = s_ > 31 ? 0 : R(3) << s_; }
        LFS(0, F_8388638);
        R(0) = 0x43300000u;
        gm_set_u32(R(1) + 16, R(0));
        R(3) = R(3) ^ 0x80000000u;
        { uint32_t ea_ = (uint32_t)(D_I2F_E268); ctx->f[2].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 20, R(3));
        FS(1, F(0) * F(4));
        { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(3) / F(0));
        STFS(R(1) + 12, 0);
        BL(0x801C8A64u, hle___cvt_fp2unsigned);
        R(4) = 0xCC010000u;
        R(0) = 97;
        gm_set_u8(R(4) - 32768, R(0));
        R(6) = 0;
        R(6) = (rotl32(R(3), 0) & 0xFFFFFFu) | (R(6) & ~0xFFFFFFu);
        R(3) = 239;
        R(6) = (rotl32(R(3), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
        gm_set_u32(R(4) - 32768, R(6));
        R(5) = R(28) + 1;
        R(3) = 240;
        gm_set_u8(R(4) - 32768, R(0));
        R(6) = 0;
        R(6) = (rotl32(R(5), 0) & 0x1Fu) | (R(6) & ~0x1Fu);
        R(6) = (rotl32(R(3), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
        STFS(R(1) + 8, 31);
        gm_set_u32(R(4) - 32768, R(6));
    } else {
        cr_fcmp(ctx, 0, F(4), F(3));
        if (CR_BIT(ctx, 2)) {
            LFS(0, F_0_E238);
            STFS(R(1) + 12, 0);
            STFS(R(1) + 8, 0);
        } else {
            cr_fcmp(ctx, 0, F(2), F(1));
            if (!CR_BIT(ctx, 2)) {
                FS(6, F(2) - F(1));
                LFS(5, F_1_E23C);
                FS(2, F(4) - F(3));
                FS(0, F(1) - F(3));
                FS(3, F(5) / F(6));
                FS(1, F(3) * F(2));
                FS(0, F(3) * F(0));
                STFS(R(1) + 12, 1);
                STFS(R(1) + 8, 0);
            } else {
                LFS(0, F_0_E238);
                STFS(R(1) + 12, 0);
                STFS(R(1) + 8, 0);
            }
        }
    }
    R(0) = gm_u32(R(29) + 0);
    R(4) = 0xCC010000u;
    R(5) = 97;
    R(6) = gm_u32(R(1) + 12);
    gm_set_u8(R(4) - 32768, R(5));
    R(7) = 0;
    R(3) = 238;
    R(9) = gm_u32(R(1) + 8);
    R(7) = (rotl32(R(6), 20) & 0x7FFu) | (R(7) & ~0x7FFu);
    R(8) = 0;
    R(7) = (rotl32(R(6), 20) & 0x7F800u) | (R(7) & ~0x7F800u);
    R(7) = (rotl32(R(6), 20) & 0x80000u) | (R(7) & ~0x80000u);
    R(8) = (rotl32(R(9), 20) & 0x7FFu) | (R(8) & ~0x7FFu);
    R(7) = (rotl32(R(3), 24) & 0xFF000000u) | (R(7) & ~0xFF000000u);
    gm_set_u32(R(4) - 32768, R(7));
    R(8) = (rotl32(R(9), 20) & 0x7F800u) | (R(8) & ~0x7F800u);
    R(6) = 0;
    R(8) = (rotl32(R(9), 20) & 0x80000u) | (R(8) & ~0x80000u);
    gm_set_u8(R(4) - 32768, R(5));
    R(8) = (rotl32(R(30), 20) & 0x100000u) | (R(8) & ~0x100000u);
    R(7) = 241;
    R(8) = (rotl32(R(31), 21) & 0xE00000u) | (R(8) & ~0xE00000u);
    R(6) = (rotl32(R(0), 24) & 0xFFFFFFu) | (R(6) & ~0xFFFFFFu);
    R(8) = (rotl32(R(7), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
    gm_set_u32(R(4) - 32768, R(8));
    R(0) = 242;
    R(3) = gm_u32(__GXDATA);
    R(6) = (rotl32(R(0), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    gm_set_u8(R(4) - 32768, R(5));
    R(0) = 0;
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C8B50 fn_801C8B50 - GXInitFogAdjTable(table, width, projMtx) (by use): the 10 range-adjustment factors
   called by: fn_8025F390, gm_nw4r_g3d_core.c */
static void gx_init_fog_adj_table(GM_CTX) {
    I2_FN(0x801C8B50u);
    { uint32_t ea_ = (uint32_t)(D_0_E270); ctx->f[1].u = ld64(base, ea_); }
    LFS(0, R(5) + 60);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, F_1_E23C);
        LFS(1, R(5) + 0);
        LFS(0, F_1_73205);
        FS(26, F(2) / F(1));
        FS(1, F(0) * F(26));
    } else {
        LFS(2, R(5) + 40);
        LFS(0, F_1_E23C);
        LFS(1, R(5) + 44);
        FS(2, F(2) - F(0));
        LFS(0, R(5) + 0);
        FS(1, F(1) / F(2));
        FS(26, F(1) / F(0));
    }
    NV_R(31, 0x43300000u);
    gm_set_u32(R(1) + 12, R(4));
    { uint32_t ea_ = (uint32_t)(D_U2F_E280); ctx->f[28].u = ld64(base, ea_); }
    FS(29, F(1) * F(1));
    gm_set_u32(R(1) + 8, R(31));
    NV_R(30, R(3));
    LFS(0, F_2_E250);
    NV_R(29, 0);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    LFS(30, F_1_E23C);
    FS(1, F(1) - F(28));
    LFS(31, F_256_E27C);
    FS(27, F(0) / F(1));
    for (;;) {
        R(0) = R(29) + 1;
        gm_set_u32(R(1) + 8, R(31));
        R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
        gm_set_u32(R(1) + 12, R(0));
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(28));
        FS(0, F(0) * F(27));
        FS(0, F(0) * F(26));
        FS(0, F(0) * F(0));
        FS(0, F(0) / F(29));
        FS(1, F(30) + F(0));
        BL(0x801C8C40u, hle_fn_802E8868);
        F(0) = frsp(F(1));
        FS(1, F(31) * F(0));
        BL(0x801C8C4Cu, hle___cvt_fp2unsigned);
        NV_R(29, R(29) + 1);
        R(0) = R(3) & 0xFFFu;
        cr_cmp_u(ctx, 0, R(29), 0xAu);
        gm_set_u16(R(30) + 0, R(0));
        NV_R(30, R(30) + 2);
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
    }
}

/* 0x801C8CB0 GXSetFogRangeAdj - GXSetFogRangeAdj(enable, center, table)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (31 in all) */
static void gx_set_fog_range_adj(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(11) = gm_u16(R(5) + 0);
        R(6) = 0xCC010000u;
        R(0) = 97;
        R(9) = gm_u16(R(5) + 2);
        R(10) = 0;
        gm_set_u8(R(6) - 32768, R(0));
        R(10) = (rotl32(R(11), 0) & 0xFFFu) | (R(10) & ~0xFFFu);
        R(7) = 233;
        R(10) = (rotl32(R(9), 12) & 0xFFF000u) | (R(10) & ~0xFFF000u);
        R(11) = gm_u16(R(5) + 4);
        R(8) = R(10);
        R(9) = gm_u16(R(5) + 6);
        R(8) = (rotl32(R(7), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
        gm_set_u32(R(6) - 32768, R(8));
        R(10) = 0;
        R(7) = 234;
        R(10) = (rotl32(R(11), 0) & 0xFFFu) | (R(10) & ~0xFFFu);
        gm_set_u8(R(6) - 32768, R(0));
        R(10) = (rotl32(R(9), 12) & 0xFFF000u) | (R(10) & ~0xFFF000u);
        R(11) = gm_u16(R(5) + 8);
        R(8) = R(10);
        R(9) = gm_u16(R(5) + 10);
        R(8) = (rotl32(R(7), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
        gm_set_u32(R(6) - 32768, R(8));
        R(10) = 0;
        R(7) = 235;
        R(10) = (rotl32(R(11), 0) & 0xFFFu) | (R(10) & ~0xFFFu);
        gm_set_u8(R(6) - 32768, R(0));
        R(10) = (rotl32(R(9), 12) & 0xFFF000u) | (R(10) & ~0xFFF000u);
        R(11) = gm_u16(R(5) + 12);
        R(8) = R(10);
        R(9) = gm_u16(R(5) + 14);
        R(8) = (rotl32(R(7), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
        gm_set_u32(R(6) - 32768, R(8));
        R(10) = 0;
        R(7) = 236;
        R(10) = (rotl32(R(11), 0) & 0xFFFu) | (R(10) & ~0xFFFu);
        gm_set_u8(R(6) - 32768, R(0));
        R(10) = (rotl32(R(9), 12) & 0xFFF000u) | (R(10) & ~0xFFF000u);
        R(11) = gm_u16(R(5) + 16);
        R(8) = R(10);
        R(9) = gm_u16(R(5) + 18);
        R(8) = (rotl32(R(7), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
        gm_set_u32(R(6) - 32768, R(8));
        R(10) = 0;
        R(7) = 237;
        R(10) = (rotl32(R(11), 0) & 0xFFFu) | (R(10) & ~0xFFFu);
        gm_set_u8(R(6) - 32768, R(0));
        R(10) = (rotl32(R(9), 12) & 0xFFF000u) | (R(10) & ~0xFFF000u);
        R(8) = R(10);
        R(8) = (rotl32(R(7), 24) & 0xFF000000u) | (R(8) & ~0xFF000000u);
        gm_set_u32(R(6) - 32768, R(8));
    }
    R(5) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(5) - 32768, R(0));
    R(4) = R(4) + 342;
    R(6) = 0;
    R(0) = 0;
    R(6) = (rotl32(R(4), 0) & 0x3FFu) | (R(6) & ~0x3FFu);
    R(4) = 232;
    R(6) = (rotl32(R(3), 10) & 0x400u) | (R(6) & ~0x400u);
    R(3) = gm_u32(__GXDATA);
    R(6) = (rotl32(R(4), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    gm_set_u32(R(5) - 32768, R(6));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C8DC0 GXSetBlendMode - GXSetBlendMode(type, src, dst, op)
   called by: __GXInitGX, drawAndCaptureTexture__Q23EGG19LightTextureManagerFffff, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, ... (61 in all) */
static void gx_set_blend_mode(GM_CTX) {
    R(10) = gm_u32(__GXDATA);
    R(0) = R(3) - 3;
    R(8) = R(3) - 2;
    R(7) = 0xCC010000u;
    R(9) = gm_u32(R(10) + 544);
    R(0) = cntlzw(R(0));
    R(9) = (rotl32(R(0), 6) & 0x800u) | (R(9) & ~0x800u);
    R(8) = cntlzw(R(8));
    R(0) = 97;
    gm_set_u8(R(7) - 32768, R(0));
    R(9) = (rotl32(R(3), 0) & 0x1u) | (R(9) & ~0x1u);
    R(9) = (rotl32(R(8), 28) & 0x2u) | (R(9) & ~0x2u);
    R(0) = 0;
    R(9) = (rotl32(R(6), 12) & 0xF000u) | (R(9) & ~0xF000u);
    R(9) = (rotl32(R(4), 8) & 0x700u) | (R(9) & ~0x700u);
    R(9) = (rotl32(R(5), 5) & 0xE0u) | (R(9) & ~0xE0u);
    gm_set_u32(R(7) - 32768, R(9));
    gm_set_u32(R(10) + 544, R(9));
    gm_set_u16(R(10) + 2, R(0));
}

/* 0x801C8E10 GXSetColorUpdate - GXSetColorUpdate(enable)
   called by: ChangeColorUpdate__Fb, __GXInitGX, fn_80082740, fn_80083440, fn_80089120, fn_8010A3E0, fn_8010AAA0, fn_8016AD30, ... (18 in all) */
static void gx_set_color_update(GM_CTX) {
    R(7) = gm_u32(__GXDATA);
    R(4) = 0xCC010000u;
    R(5) = 97;
    R(0) = 0;
    R(6) = gm_u32(R(7) + 544);
    R(6) = (rotl32(R(3), 3) & 0x8u) | (R(6) & ~0x8u);
    gm_set_u8(R(4) - 32768, R(5));
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u32(R(7) + 544, R(6));
    gm_set_u16(R(7) + 2, R(0));
}

/* 0x801C8E40 GXSetAlphaUpdate - GXSetAlphaUpdate(enable)
   called by: ChangeAlphaUpdate__Fb, __GXInitGX, fn_80082740, fn_80083440, fn_80089120, fn_8008B2F0, fn_8010A3E0, fn_8010AAA0, ... (22 in all) */
static void gx_set_alpha_update(GM_CTX) {
    R(7) = gm_u32(__GXDATA);
    R(4) = 0xCC010000u;
    R(5) = 97;
    R(0) = 0;
    R(6) = gm_u32(R(7) + 544);
    R(6) = (rotl32(R(3), 4) & 0x10u) | (R(6) & ~0x10u);
    gm_set_u8(R(4) - 32768, R(5));
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u32(R(7) + 544, R(6));
    gm_set_u16(R(7) + 2, R(0));
}

/* 0x801C8E70 GXSetZMode - GXSetZMode(compare, func, update)
   called by: SetupLYTDrawing__Fv, __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, ... (59 in all) */
static void gx_set_z_mode(GM_CTX) {
    R(9) = gm_u32(__GXDATA);
    R(6) = 0xCC010000u;
    R(7) = 97;
    R(0) = 0;
    R(8) = gm_u32(R(9) + 552);
    R(8) = (rotl32(R(3), 0) & 0x1u) | (R(8) & ~0x1u);
    R(8) = (rotl32(R(4), 1) & 0xEu) | (R(8) & ~0xEu);
    gm_set_u8(R(6) - 32768, R(7));
    R(8) = (rotl32(R(5), 4) & 0x10u) | (R(8) & ~0x10u);
    gm_set_u32(R(6) - 32768, R(8));
    gm_set_u32(R(9) + 552, R(8));
    gm_set_u16(R(9) + 2, R(0));
}

/* 0x801C8EB0 GXSetZCompLoc - GXSetZCompLoc(beforeTex)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (46 in all) */
static void gx_set_z_comp_loc(GM_CTX) {
    R(7) = gm_u32(__GXDATA);
    R(4) = 0xCC010000u;
    R(5) = 97;
    R(0) = 0;
    R(6) = gm_u32(R(7) + 556);
    R(6) = (rotl32(R(3), 6) & 0x40u) | (R(6) & ~0x40u);
    gm_set_u32(R(7) + 556, R(6));
    gm_set_u8(R(4) - 32768, R(5));
    R(3) = gm_u32(R(7) + 556);
    gm_set_u32(R(4) - 32768, R(3));
    gm_set_u16(R(7) + 2, R(0));
}

/* 0x801C8EE0 fn_801C8EE0 - GXSetPixelFmt(pixFmt, zFmt) (by use): the PE control, and the gen mode's multisampling bit
   called by: __GXInitGX, fn_8010AAA0, fn_802D2E90, gm_d_boot.c */
static void gx_set_pixel_fmt(GM_CTX) {
    R(9) = gm_u32(__GXDATA);
    R(7) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = D_80341478;
    R(8) = gm_u32(R(9) + 556);
    R(0) = gm_u32(R(6) + R(7));
    R(5) = R(8);
    R(5) = (rotl32(R(0), 0) & 0x7u) | (R(5) & ~0x7u);
    R(5) = (rotl32(R(4), 3) & 0x38u) | (R(5) & ~0x38u);
    gm_set_u32(R(9) + 556, R(5));
    cr_cmp_u(ctx, 0, R(8), R(5));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0xCC010000u;
        R(0) = 97;
        gm_set_u8(R(5) - 32768, R(0));
        R(0) = R(3) - 2;
        R(4) = cntlzw(R(0));
        R(0) = gm_u32(R(9) + 556);
        gm_set_u32(R(5) - 32768, R(0));
        R(0) = gm_u32(R(9) + 596);
        R(0) = (rotl32(R(4), 4) & 0x200u) | (R(0) & ~0x200u);
        gm_set_u32(R(9) + 596, R(0));
        R(0) = gm_u32(R(9) + 1532);
        R(0) = R(0) | 0x4u;
        gm_set_u32(R(9) + 1532, R(0));
    }
    R(0) = gm_u32(R(6) + R(7));
    cr_cmp_u(ctx, 0, R(0), 0x4u);
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) - 4;
        R(4) = gm_u32(R(9) + 548);
        R(4) = (rotl32(R(0), 9) & 0x600u) | (R(4) & ~0x600u);
        R(3) = 0xCC010000u;
        R(0) = 66;
        R(4) = (rotl32(R(0), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        gm_set_u32(R(9) + 548, R(4));
        R(0) = 97;
        gm_set_u8(R(3) - 32768, R(0));
        R(0) = gm_u32(R(9) + 548);
        gm_set_u32(R(3) - 32768, R(0));
    }
    R(0) = 0;
    gm_set_u16(R(9) + 2, R(0));
}

/* 0x801C8F90 GXSetDither - GXSetDither(enable)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (31 in all) */
static void gx_set_dither(GM_CTX) {
    R(7) = gm_u32(__GXDATA);
    R(4) = 0xCC010000u;
    R(5) = 97;
    R(0) = 0;
    R(6) = gm_u32(R(7) + 544);
    R(6) = (rotl32(R(3), 2) & 0x4u) | (R(6) & ~0x4u);
    gm_set_u8(R(4) - 32768, R(5));
    gm_set_u32(R(4) - 32768, R(6));
    gm_set_u32(R(7) + 544, R(6));
    gm_set_u16(R(7) + 2, R(0));
}

/* 0x801C8FC0 GXSetDstAlpha - GXSetDstAlpha(enable, alpha)
   called by: __GXInitGX, fn_8010A3E0, fn_8010AAA0, fn_802BBA30, fn_802BED10, fn_802C5760, fn_802D2DA0, fn_802D3040, ... (10 in all) */
static void gx_set_dst_alpha(GM_CTX) {
    R(8) = gm_u32(__GXDATA);
    R(5) = 0xCC010000u;
    R(6) = 97;
    R(0) = 0;
    R(7) = gm_u32(R(8) + 548);
    R(7) = (rotl32(R(4), 0) & 0xFFu) | (R(7) & ~0xFFu);
    R(7) = (rotl32(R(3), 8) & 0x100u) | (R(7) & ~0x100u);
    gm_set_u8(R(5) - 32768, R(6));
    gm_set_u32(R(5) - 32768, R(7));
    gm_set_u32(R(8) + 548, R(7));
    gm_set_u16(R(8) + 2, R(0));
}

/* 0x801C8FF0 fn_801C8FF0 - GXSetFieldMask(odd, even) (by use)
   called by: __GXInitGX */
static void gx_set_field_mask(GM_CTX) {
    R(5) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(5) - 32768, R(0));
    R(6) = 0;
    R(0) = 68;
    R(6) = (rotl32(R(4), 0) & 0x1u) | (R(6) & ~0x1u);
    R(6) = (rotl32(R(3), 1) & 0x2u) | (R(6) & ~0x2u);
    R(3) = gm_u32(__GXDATA);
    R(6) = (rotl32(R(0), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    gm_set_u32(R(5) - 32768, R(6));
    R(0) = 0;
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C9030 GXSetFieldMode - GXSetFieldMode(field, halfAspect)
   called by: __GXInitGX */
static void gx_set_field_mode(GM_CTX) {
    I2_FN(0x801C9030u);
    R(5) = gm_u32(__GXDATA);
    NV_R(31, 0xCC010000u);
    NV_R(30, 97);
    NV_R(29, R(3));
    R(0) = gm_u32(R(5) + 124);
    R(0) = (rotl32(R(4), 22) & 0x400000u) | (R(0) & ~0x400000u);
    gm_set_u32(R(5) + 124, R(0));
    gm_set_u8(R(31) - 32768, R(30));
    R(0) = gm_u32(R(5) + 124);
    gm_set_u32(R(31) - 32768, R(0));
    BL(0x801C9074u, hle___GXFlushTextureState);
    gm_set_u8(R(31) - 32768, R(30));
    R(0) = R(29) | 0x68000000u;
    gm_set_u32(R(31) - 32768, R(0));
    BL(0x801C9084u, hle___GXFlushTextureState);
}


/* ================================================================== GX: a drawing helper and display lists */

/* 0x801C90A0 fn_801C90A0 - GXDrawSphere(major, minor) (by use; EGG::DrawGX builds its sphere list with it): the vertex state saved, the bands as triangle strips (sin / cos), the state put back
   called by: fn_802C2700 */
static void gx_draw_sphere(GM_CTX) {
    I2_FN(0x801C90A0u);
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 16, R(0));
    { uint32_t ea_ = (uint32_t)(D_U2F_E298); ctx->f[4].u = ld64(base, ea_); }
    NV_R(25, R(3));
    gm_set_u32(R(1) + 20, R(3));
    NV_R(26, R(4));
    LFS(2, F_3_14159_E28C);
    R(3) = 13;
    gm_set_u32(R(1) + 28, R(4));
    R(4) = R(1) + 8;
    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 24, R(0));
    FS(3, F(0) - F(4));
    LFS(0, D_12831_7);
    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
    LFS(26, F_1_E288);
    FS(1, F(1) - F(4));
    FS(25, F(2) / F(3));
    FS(24, F(0) / F(1));
    BL(0x801C916Cu, hle_fn_801C3E20);
    R(3) = D_80390248;
    BL(0x801C9178u, hle_fn_801C3FE0);
    R(3) = 3;
    R(4) = D_80390320;
    BL(0x801C9188u, hle_fn_801C4700);
    BL(0x801C918Cu, hle_GXClearVtxDesc);
    R(3) = 9;
    R(4) = 1;
    BL(0x801C9198u, hle_GXSetVtxDesc);
    R(3) = 10;
    R(4) = 1;
    BL(0x801C91A4u, hle_GXSetVtxDesc);
    R(3) = 3;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x801C91BCu, hle_GXSetVtxAttrFmt);
    R(3) = 3;
    R(4) = 10;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x801C91D4u, hle_GXSetVtxAttrFmt);
    R(0) = gm_u32(R(1) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 13;
        R(4) = 1;
        BL(0x801C91ECu, hle_GXSetVtxDesc);
        R(3) = 3;
        R(4) = 13;
        R(5) = 1;
        R(6) = 4;
        R(7) = 0;
        BL(0x801C9204u, hle_GXSetVtxAttrFmt);
    }
    R(0) = R(26) + 1;
    { uint32_t ea_ = (uint32_t)(D_I2F_E290); ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(D_U2F_E298); ctx->f[30].u = ld64(base, ea_); }
    NV_R(30, rotl32(R(0), 1) & 0xFFFFFFFEu);
    NV_R(28, 0);
    NV_R(31, 0xCC010000u);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), (int32_t)R(25));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = R(28) ^ 0x80000000u;
        gm_set_u32(R(1) + 20, R(0));
        { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(28));
        FS(20, F(0) * F(25));
        FMR(1, 20);
        FS(21, F(20) + F(25));
        BL(0x801C9240u, hle_sin);
        F(0) = frsp(F(1));
        FMR(1, 21);
        FS(23, F(26) * F(0));
        BL(0x801C9250u, hle_sin);
        F(0) = frsp(F(1));
        FMR(1, 20);
        FS(22, F(26) * F(0));
        BL(0x801C9260u, hle_cos);
        F(0) = frsp(F(1));
        FMR(1, 21);
        FS(21, F(26) * F(0));
        BL(0x801C9270u, hle_cos);
        F(0) = frsp(F(1));
        R(5) = R(30) & 0xFFFFu;
        R(3) = 152;
        R(4) = 3;
        FS(20, F(26) * F(0));
        BL(0x801C9288u, hle_GXBegin);
        FS(29, F(20) / F(26));
        NV_R(29, gm_u32(R(1) + 8));
        NV_R(27, 0);
        FS(31, F(21) / F(26));
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(26));
            if (CR_BIT(ctx, 1)) break;
            GM_LOOP();
            R(0) = R(27) ^ 0x80000000u;
            gm_set_u32(R(1) + 28, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
            FS(0, F(0) - F(28));
            FS(19, F(0) * F(24));
            FMR(1, 19);
            BL(0x801C92B8u, hle_cos);
            F(27) = frsp(F(1));
            FMR(1, 19);
            BL(0x801C92C4u, hle_sin);
            FS(0, F(27) * F(22));
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            F(4) = frsp(F(1));
            STFS(R(31) - 32768, 0);
            FS(0, F(0) / F(26));
            FS(1, F(4) * F(22));
            STFS(R(31) - 32768, 1);
            STFS(R(31) - 32768, 20);
            STFS(R(31) - 32768, 0);
            FS(0, F(1) / F(26));
            STFS(R(31) - 32768, 0);
            STFS(R(31) - 32768, 29);
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(1) + 28, R(26));
                R(3) = R(27) ^ 0x80000000u;
                R(0) = R(28) + 1;
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 20, R(3));
                FS(2, F(0) - F(30));
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 28, R(25));
                FS(3, F(0) - F(28));
                gm_set_u32(R(1) + 20, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
                FS(2, F(3) / F(2));
                STFS(R(31) - 32768, 2);
                FS(1, F(1) - F(28));
                FS(0, F(0) - F(30));
                FS(0, F(1) / F(0));
                STFS(R(31) - 32768, 0);
            }
            FS(0, F(27) * F(23));
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            FS(1, F(4) * F(23));
            STFS(R(31) - 32768, 0);
            FS(0, F(0) / F(26));
            STFS(R(31) - 32768, 1);
            STFS(R(31) - 32768, 21);
            STFS(R(31) - 32768, 0);
            FS(0, F(1) / F(26));
            STFS(R(31) - 32768, 0);
            STFS(R(31) - 32768, 31);
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(1) + 28, R(26));
                R(3) = R(27) ^ 0x80000000u;
                R(0) = R(28) ^ 0x80000000u;
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 20, R(3));
                FS(2, F(0) - F(30));
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(R(1) + 28, R(25));
                FS(3, F(0) - F(28));
                gm_set_u32(R(1) + 20, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
                FS(2, F(3) / F(2));
                STFS(R(31) - 32768, 2);
                FS(1, F(1) - F(28));
                FS(0, F(0) - F(30));
                FS(0, F(1) / F(0));
                STFS(R(31) - 32768, 0);
            }
            NV_R(27, R(27) + 1);
        }
        NV_R(28, R(28) + 1);
    }
    R(3) = D_80390248;
    BL(0x801C93E0u, hle_fn_801C3A30);
    R(3) = 3;
    R(4) = D_80390320;
    BL(0x801C93F0u, hle_fn_801C4250);
    R(11) = R(1) + 64;
}

/* 0x801C9470 fn_801C9470 - GXBeginDisplayList(list, size) (by use): the dirty state sent, __GXData saved when asked, the CPU fifo pointed at the list
   called by: fn_802C2700 */
static void gx_begin_display_list(GM_CTX) {
    I2_FN(0x801C9470u);
    NV_R(30, gm_u32(__GXDATA));
    NV_R(31, GX_DL_FIFO);
    NV_R(27, R(3));
    R(0) = gm_u32(R(30) + 1532);
    NV_R(28, R(4));
    NV_R(29, GX_DL_FIFO);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) BL(0x801C94ACu, hle_fn_801C52F0);
    R(0) = gm_u8(R(30) + 1529);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(30);
        R(3) = GX_SAVED_DATA;
        R(5) = 1536;
        BL(0x801C94C8u, hle_memcpy);
    }
    R(4) = R(27) + R(28);
    R(3) = 0;
    R(4) = R(4) - 4;
    gm_set_u32(R(29) + 0, R(27));
    R(0) = 1;
    gm_set_u32(R(29) + 4, R(4));
    gm_set_u32(R(29) + 8, R(28));
    gm_set_u32(R(29) + 28, R(3));
    gm_set_u32(R(29) + 20, R(27));
    gm_set_u32(R(29) + 24, R(27));
    gm_set_u8(R(30) + 1528, R(0));
    BL(0x801C94F8u, hle_fn_801C4AD0);
    R(3) = GX_OLD_CPU_FIFO;
    BL(0x801C9500u, hle_fn_801C3440);
    R(3) = GX_DL_FIFO;
    BL(0x801C9508u, hle_GXSetCPUFifo);
    BL(0x801C950Cu, hle_fn_801C4B30);
    R(11) = R(1) + 32;
}

/* 0x801C9530 fn_801C9530 - GXEndDisplayList (by use): flushed, the old CPU fifo back, __GXData restored when saved; returns the list's size (0 on overflow)
   called by: fn_802C2700 */
static void gx_end_display_list(GM_CTX) {
    I2_FN(0x801C9530u);
    NV_R(30, GX_DL_FIFO);
    BL(0x801C9550u, hle_fn_801C4AD0);
    R(3) = GX_DL_FIFO;
    BL(0x801C9558u, hle_fn_801C3440);
    R(3) = GX_DL_FIFO;
    BL(0x801C9560u, hle_fn_801C34E0);
    NV_R(31, R(3));
    R(3) = GX_OLD_CPU_FIFO;
    BL(0x801C956Cu, hle_GXSetCPUFifo);
    NV_R(29, gm_u32(__GXDATA));
    R(0) = gm_u8(R(29) + 1529);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x801C9580u, hle_OSDisableInterrupts);
        NV_R(28, gm_u32(__GXDATA));
        NV_R(27, R(3));
        R(4) = GX_SAVED_DATA;
        R(5) = 1536;
        NV_R(26, gm_u32(R(28) + 8));
        R(3) = R(28);
        BL(0x801C959Cu, hle_memcpy);
        gm_set_u32(R(28) + 8, R(26));
        R(3) = R(27);
        BL(0x801C95A8u, hle_OSRestoreInterrupts);
    }
    R(0) = R(31) & 0xFFu;
    CR0(ctx, R(0));
    R(0) = 0;
    gm_set_u8(R(29) + 1528, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = GX_DL_FIFO;
        BL(0x801C95C0u, hle_fn_801C34D0);
    }
    R(11) = R(1) + 32;
}

/* 0x801C95E0 GXCallDisplayList - GXCallDisplayList(list, size): the dirty state, the flush primitive when the vertex cache needs it, the call
   called by: fn_8023C610, fn_8023C6F0, fn_8023C950, fn_8023CB00, fn_8023CB30, fn_8023D5B0, fn_8023DDD0, fn_802C1D10, ... (13 in all) */
static void gx_call_display_list(GM_CTX) {
    I2_FN(0x801C95E0u);
    NV_R(31, gm_u32(__GXDATA));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(31) + 1532);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) BL(0x801C9614u, hle_fn_801C52F0);
    R(0) = gm_u32(R(31) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) BL(0x801C9624u, hle_fn_801C56C0);
    R(3) = 0xCC010000u;
    R(0) = 64;
    gm_set_u8(R(3) - 32768, R(0));
    gm_set_u32(R(3) - 32768, R(29));
    gm_set_u32(R(3) - 32768, R(30));
}


/* ================================================================== GX: transforms */

/* 0x801C9660 fn_801C9660 - GXProject(x, y, z, mtx, proj, viewport, *sx, *sy, *sz) (by use)
   called by: fn_80253ED0 */
static void gx_project(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP; i2_epi_t i2_epi_ __attribute__((cleanup(i2_epi_end))) = { ctx, ctx->lr };   /* (a late frame) */
    LFS(5, R(3) + 0);
    LFS(4, R(3) + 4);
    LFS(0, R(3) + 16);
    FS(12, F(5) * F(1));
    LFS(5, R(3) + 20);
    FS(7, F(4) * F(2));
    FS(9, F(0) * F(1));
    LFS(4, R(3) + 32);
    FS(8, F(5) * F(2));
    FS(5, F(4) * F(1));
    LFS(0, R(3) + 36);
    LFS(11, R(3) + 8);
    FS(4, F(0) * F(2));
    LFS(10, R(3) + 24);
    LFS(6, R(3) + 40);
    FS(13, F(11) * F(3));
    LFS(11, R(3) + 12);
    FS(0, F(12) + F(7));
    FS(8, F(9) + F(8));
    LFS(7, R(3) + 28);
    FS(10, F(10) * F(3));
    FS(9, F(13) + F(0));
    LFS(2, R(3) + 44);
    FS(6, F(6) * F(3));
    FS(3, F(5) + F(4));
    LFS(1, F_0_E2A8);
    FS(4, F(10) + F(8));
    LFS(0, R(4) + 0);
    FS(9, F(11) + F(9));
    FS(8, F(7) + F(4));
    FS(3, F(6) + F(3));
    STFS(R(1) + 8, 9);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(1) + 12, 8);
    FS(7, F(2) + F(3));
    STFS(R(1) + 16, 7);
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(4) + 4);
        LFS(1, R(4) + 12);
        LFS(0, R(4) + 20);
        FS(6, F(9) * F(2));
        FS(4, F(8) * F(1));
        LFS(3, R(4) + 16);
        FS(2, F(7) * F(0));
        LFS(5, R(4) + 8);
        LFS(1, R(4) + 24);
        FS(7, F(5) + F(6));
        FS(3, F(3) + F(4));
        LFS(0, F_1_E2AC);
        FS(10, F(1) + F(2));
    } else {
        ctx->f[1].u = ctx->f[7].u ^ 0x8000000000000000ull;
        LFS(0, F_1_E2AC);
        LFS(6, R(4) + 4);
        LFS(5, R(4) + 8);
        FS(0, F(0) / F(1));
        LFS(4, R(4) + 12);
        LFS(3, R(4) + 16);
        LFS(2, R(4) + 20);
        LFS(1, R(4) + 24);
        FS(2, F(7) * F(2));
        FS(6, F(9) * F(6));
        FS(5, F(7) * F(5));
        FS(3, F(7) * F(3));
        FS(4, F(8) * F(4));
        FS(7, F(6) + F(5));
        FS(10, F(1) + F(2));
        FS(3, F(4) + F(3));
    }
    LFS(6, R(5) + 8);
    ctx->f[1].u = ctx->f[3].u ^ 0x8000000000000000ull;
    LFS(5, R(5) + 12);
    FS(4, F(7) * F(6));
    LFS(9, F_0_5_E2B0);
    FS(3, F(1) * F(5));
    LFS(2, R(5) + 20);
    LFS(1, R(5) + 16);
    FS(8, F(6) * F(9));
    FS(7, F(4) * F(9));
    LFS(6, R(5) + 0);
    FS(4, F(3) * F(9));
    LFS(3, R(5) + 4);
    FS(1, F(2) - F(1));
    FS(7, F(0) * F(7));
    FS(4, F(0) * F(4));
    FS(1, F(10) * F(1));
    FS(6, F(6) + F(7));
    FS(3, F(3) + F(4));
    FS(5, F(5) * F(9));
    FS(0, F(0) * F(1));
    FS(4, F(8) + F(6));
    FS(1, F(5) + F(3));
    STFS(R(6) + 0, 4);
    FS(0, F(2) + F(0));
    STFS(R(7) + 0, 1);
    STFS(R(8) + 0, 0);
}

/* 0x801C97F0 fn_801C97F0 - __GXSetProjection (by use): the 6 projection words and the type to the XF
   called by: fn_801C52F0 */
static void gx_set_projection_regs(GM_CTX) {
    R(4) = 0xCC010000u;
    R(0) = 16;
    gm_set_u8(R(4) - 32768, R(0));
    R(3) = 0x60000u;
    R(0) = R(3) + 4128;
    R(3) = gm_u32(__GXDATA);
    gm_set_u32(R(4) - 32768, R(0));
    R(5) = R(4) - 32768;
    { uint32_t ea_ = (uint32_t)(R(3) + 1324); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 1332); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 1340); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(5) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    R(0) = gm_u32(R(3) + 1320);
    gm_set_u32(R(4) - 32768, R(0));
}

/* 0x801C98B0 GXSetProjectionv - GXSetProjectionv(p)
   called by: __GXInitGX, fn_8008A280, fn_802D31D0, gm_nw4r_g3d.c */
static void gx_set_projectionv(GM_CTX) {
    LFS(1, F_0_E2A8);
    LFS(0, R(3) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
    } else {
        R(0) = 0;
    }
    R(4) = gm_u32(__GXDATA);
    gm_set_u32(R(4) + 1320, R(0));
    { uint32_t ea_ = (uint32_t)(R(3) + 4); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 12); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 20); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 1324); psq_st(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 1332); psq_st(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 1340); psq_st(ctx, base, 0, ea_, 0, 0); }
    R(0) = gm_u32(R(4) + 1532);
    R(0) = R(0) | 0x8000000u;
    gm_set_u32(R(4) + 1532, R(0));
}

/* 0x801C9900 GXGetProjectionv - GXGetProjectionv(p)
   called by: fn_80014380, fn_8008A230, fn_8029D340, fn_8029DD40[hooked], fn_8029E5B0[hooked], fn_8029F900, fn_802A0660, fn_802A1A20, ... (15 in all) */
static void gx_get_projectionv(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(4) + 1320);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_0_E2A8);
    } else {
        LFS(0, F_1_E2AC);
    }
    STFS(R(3) + 0, 0);
    R(4) = gm_u32(__GXDATA);
    { uint32_t ea_ = (uint32_t)(R(4) + 1324); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 1332); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 1340); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 4); psq_st(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 12); psq_st(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 20); psq_st(ctx, base, 0, ea_, 0, 0); }
}

/* 0x801C9940 GXLoadPosMtxImm - GXLoadPosMtxImm(m, id): 12 words to the XF
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (62 in all) */
static void gx_load_pos_mtx_imm(GM_CTX) {
    R(5) = 0xCC010000u;
    R(0) = 16;
    gm_set_u8(R(5) - 32768, R(0));
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(0) | 0xB0000u;
    R(4) = R(5) - 32768;
    gm_set_u32(R(5) - 32768, R(0));
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 4, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 5, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
}

/* 0x801C9990 fn_801C9990 - GXLoadPosMtxIndx(index, id) (by use)
   called by: fn_8024CDC0 */
static void gx_load_pos_mtx_indx(GM_CTX) {
    R(5) = 0xCC010000u;
    R(0) = 32;
    gm_set_u8(R(5) - 32768, R(0));
    R(6) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = 11;
    R(4) = 0;
    R(4) = (rotl32(R(6), 0) & 0xFFFu) | (R(4) & ~0xFFFu);
    R(4) = (rotl32(R(0), 12) & 0xF000u) | (R(4) & ~0xF000u);
    R(4) = (rotl32(R(3), 16) & 0xFFFF0000u) | (R(4) & ~0xFFFF0000u);
    gm_set_u32(R(5) - 32768, R(4));
}

/* 0x801C99C0 GXLoadNrmMtxImm - GXLoadNrmMtxImm(m, id): the 3x3 part to the XF
   called by: __GXInitGX, fn_8000E910, fn_80082BE0, fn_80082ED0, fn_8010AAA0, fn_8024CDC0, fn_802BEC70, fn_802C2F00, ... (11 in all) */
static void gx_load_nrm_mtx_imm(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = 0xCC010000u;
    R(4) = R(0) - R(4);
    R(0) = 16;
    gm_set_u8(R(5) - 32768, R(0));
    R(4) = R(4) + 1024;
    R(0) = R(4) | 0x80000u;
    gm_set_u32(R(5) - 32768, R(0));
    R(4) = R(5) - 32768;
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
    LFS(4, R(3) + 8);
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 3, ea_, 0, 0); }
    LFS(2, R(3) + 24);
    { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_l(ctx, base, 1, ea_, 0, 0); }
    LFS(0, R(3) + 40);
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 5, ea_, 0, 0); }
    STFS(R(5) - 32768, 4);
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
    STFS(R(5) - 32768, 2);
    { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
    STFS(R(5) - 32768, 0);
}

/* 0x801C9A20 fn_801C9A20 - GXLoadNrmMtxIndx3x3(index, id) (by use)
   called by: fn_8024CDC0 */
static void gx_load_nrm_mtx_indx3x3(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = 0xCC010000u;
    R(4) = R(0) - R(4);
    R(6) = 0;
    R(0) = 40;
    gm_set_u8(R(5) - 32768, R(0));
    R(4) = R(4) + 1024;
    R(0) = 8;
    R(6) = (rotl32(R(4), 0) & 0xFFFu) | (R(6) & ~0xFFFu);
    R(6) = (rotl32(R(0), 12) & 0xF000u) | (R(6) & ~0xF000u);
    R(6) = (rotl32(R(3), 16) & 0xFFFF0000u) | (R(6) & ~0xFFFF0000u);
    gm_set_u32(R(5) - 32768, R(6));
}

/* 0x801C9A60 GXSetCurrentMtx - GXSetCurrentMtx(id)
   called by: __GXInitGX, fn_80007860, fn_80007DE0, fn_800086C0, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000A3D0, ... (58 in all) */
static void gx_set_current_mtx(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(4) + 128);
    R(0) = (rotl32(R(3), 0) & 0x3Fu) | (R(0) & ~0x3Fu);
    gm_set_u32(R(4) + 128, R(0));
    R(0) = gm_u32(R(4) + 1532);
    R(0) = R(0) | 0x4000000u;
    gm_set_u32(R(4) + 1532, R(0));
}

/* 0x801C9A80 GXLoadTexMtxImm - GXLoadTexMtxImm(m, id, type): 8 or 12 words to the XF (post-transform matrices from 64)
   called by: __GXInitGX, fn_8000EF20, fn_80170F40, hle_fn_801825A0, fn_8024A150, fn_8024C960, fn_8029C820, fn_802B3B00, ... (18 in all) */
static void gx_load_tex_mtx_imm(GM_CTX) {
    cr_cmp_u(ctx, 0, R(4), 0x40u);
    if (CR_BIT(ctx, 0)) {
        R(7) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    } else {
        R(0) = R(4) - 64;
        R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(7) = R(4) + 1280;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    if (!CR_BIT(ctx, 2)) {
        R(6) = 12;
    } else {
        R(6) = 8;
    }
    R(4) = 0xCC010000u;
    R(6) = R(6) - 1;
    R(0) = 16;
    gm_set_u8(R(4) - 32768, R(0));
    R(0) = rotl32(R(6), 16) & 0xFFFF0000u;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(0) = R(7) |R(0);
    gm_set_u32(R(4) - 32768, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) - 32768;
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 3, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 2, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_l(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    } else {
        R(4) = R(4) - 32768;
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 5, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_l(ctx, base, 4, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_l(ctx, base, 3, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 24); psq_l(ctx, base, 2, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 32); psq_l(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(3) + 40); psq_l(ctx, base, 0, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 5, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 4, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)(R(4) + 0); psq_st(ctx, base, 0, ea_, 0, 0); }
    }
}

/* 0x801C9B40 fn_801C9B40 - __GXSetViewport (by use): the scale and offset to the XF
   called by: fn_801C52F0 */
static void gx_set_viewport_regs(GM_CTX) {
    R(6) = gm_u32(__GXDATA);
    R(3) = 0x50000u;
    LFS(7, F_0_5_E2B0);
    R(4) = 0xCC010000u;
    LFS(1, R(6) + 1360);
    R(5) = 16;
    LFS(2, R(6) + 1356);
    R(0) = R(3) + 4122;
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    LFS(6, R(6) + 1348);
    FS(8, F(2) * F(7));
    LFS(4, R(6) + 1352);
    FS(5, F(1) * F(7));
    LFS(3, R(6) + 1364);
    LFS(2, R(6) + 1376);
    FS(7, F(0) * F(7));
    LFS(1, R(6) + 1368);
    LFS(0, R(6) + 1372);
    FS(9, F(3) * F(2));
    FS(10, F(1) * F(2));
    LFS(2, F_342);
    gm_set_u8(R(4) - 32768, R(5));
    FS(1, F(4) + F(5));
    FS(3, F(6) + F(8));
    gm_set_u32(R(4) - 32768, R(0));
    FS(4, F(10) - F(9));
    STFS(R(4) - 32768, 8);
    FS(3, F(2) + F(3));
    FS(1, F(2) + F(1));
    STFS(R(4) - 32768, 7);
    FS(0, F(10) + F(0));
    STFS(R(4) - 32768, 4);
    STFS(R(4) - 32768, 3);
    STFS(R(4) - 32768, 1);
    STFS(R(4) - 32768, 0);
}

/* 0x801C9BD0 GXSetViewportJitter - GXSetViewportJitter(left, top, w, h, near, far, field)
   called by: fn_80254340, gm_nw4r_g3d.c */
static void gx_set_viewport_jitter(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_0_5_E2B0);
        FS(2, F(2) - F(0));
    }
    R(3) = gm_u32(__GXDATA);
    STFS(R(3) + 1348, 1);
    STFS(R(3) + 1352, 2);
    STFS(R(3) + 1356, 3);
    STFS(R(3) + 1360, 4);
    STFS(R(3) + 1364, 5);
    STFS(R(3) + 1368, 6);
    R(0) = gm_u32(R(3) + 1532);
    R(0) = R(0) | 0x10000000u;
    gm_set_u32(R(3) + 1532, R(0));
}

/* 0x801C9C40 GXGetViewportv - GXGetViewportv(vp)
   called by: fn_80014380, fn_8008A230, gm_d_smallscore.c */
static void gx_get_viewportv(GM_CTX) {
    R(4) = gm_u32(__GXDATA);
    { uint32_t ea_ = (uint32_t)(R(4) + 1348); psq_l(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 1356); psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(4) + 1364); psq_l(ctx, base, 0, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 8); psq_st(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)(R(3) + 16); psq_st(ctx, base, 0, ea_, 0, 0); }
}

/* 0x801C9CD0 GXGetScissor - GXGetScissor(*left, *top, *w, *h)
   called by: fn_80007010, fn_8008A230, fn_800C9680, fn_800E5DD0[hooked], fn_802D3260, gm_d_sys.c, gm_nw4r_g3d.c */
static void gx_get_scissor(GM_CTX) {
    R(7) = gm_u32(__GXDATA);
    R(0) = gm_u32(R(7) + 328);
    R(7) = gm_u32(R(7) + 332);
    R(9) = rotl32(R(0), 20) & 0x7FFu;
    R(8) = R(0) & 0x7FFu;
    R(0) = R(9) - 342;
    gm_set_u32(R(3) + 0, R(0));
    R(0) = rotl32(R(7), 20) & 0x7FFu;
    R(3) = R(8) - 342;
    gm_set_u32(R(4) + 0, R(3));
    R(3) = R(0) - R(9);
    R(3) = R(3) + 1;
    R(0) = R(7) & 0x7FFu;
    gm_set_u32(R(5) + 0, R(3));
    R(3) = R(0) - R(8);
    R(0) = R(3) + 1;
    gm_set_u32(R(6) + 0, R(0));
}

/* 0x801C9D20 fn_801C9D20 - GXSetScissorBoxOffset(x, y) (by use)
   called by: __GXInitGX, fn_80014BF0, fn_80108F70, fn_802544D0, fn_802C0040, fn_802D3270, gm_d_boot.c, gm_d_layout_1.c, ... (9 in all) */
static void gx_set_scissor_box_offset(GM_CTX) {
    R(5) = 0xCC010000u;
    R(0) = 97;
    gm_set_u8(R(5) - 32768, R(0));
    R(0) = R(4) + 342;
    R(3) = R(3) + 342;
    R(4) = 89;
    R(6) = 0;
    R(6) = (rotl32(R(3), 31) & 0x3FFu) | (R(6) & ~0x3FFu);
    R(3) = gm_u32(__GXDATA);
    R(6) = (rotl32(R(0), 9) & 0xFFC00u) | (R(6) & ~0xFFC00u);
    R(0) = 0;
    R(6) = (rotl32(R(4), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    gm_set_u32(R(5) - 32768, R(6));
    gm_set_u16(R(3) + 2, R(0));
}

/* 0x801C9D60 GXSetClipMode - GXSetClipMode(mode)
   called by: __GXInitGX, fn_80008C50, fn_80009400, fn_80009BD0, fn_8000AFA0, fn_8000B530, fn_8000BA70, fn_8000C020, ... (25 in all) */
static void gx_set_clip_mode(GM_CTX) {
    R(6) = 0xCC010000u;
    R(0) = 16;
    gm_set_u8(R(6) - 32768, R(0));
    R(5) = 4101;
    R(4) = gm_u32(__GXDATA);
    R(0) = 1;
    gm_set_u32(R(6) - 32768, R(5));
    gm_set_u32(R(6) - 32768, R(3));
    gm_set_u16(R(4) + 2, R(0));
}

/* 0x801C9D90 __GXSetMatrixIndex - __GXSetMatrixIndex(attr): the matrix index registers to the CP and the XF
   called by: fn_801C52F0 */
static void gx_set_matrix_index(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
    if (!CR_BIT(ctx, 0)) {
        R(5) = 0xCC010000u;
        R(0) = 8;
        gm_set_u8(R(5) - 32768, R(0));
        R(0) = 64;
        R(6) = gm_u32(__GXDATA);
        R(3) = 16;
        gm_set_u8(R(5) - 32768, R(0));
        R(0) = 4121;
        R(4) = gm_u32(R(6) + 132);
        gm_set_u32(R(5) - 32768, R(4));
        gm_set_u8(R(5) - 32768, R(3));
        gm_set_u32(R(5) - 32768, R(0));
        R(0) = gm_u32(R(6) + 132);
        gm_set_u32(R(5) - 32768, R(0));
    } else {
        R(5) = 0xCC010000u;
        R(0) = 8;
        gm_set_u8(R(5) - 32768, R(0));
        R(0) = 48;
        R(6) = gm_u32(__GXDATA);
        R(3) = 16;
        gm_set_u8(R(5) - 32768, R(0));
        R(0) = 4120;
        R(4) = gm_u32(R(6) + 128);
        gm_set_u32(R(5) - 32768, R(4));
        gm_set_u8(R(5) - 32768, R(3));
        gm_set_u32(R(5) - 32768, R(0));
        R(0) = gm_u32(R(6) + 128);
        gm_set_u32(R(5) - 32768, R(0));
    }
    R(0) = 1;
    gm_set_u16(R(6) + 2, R(0));
}


/* ================================================================== GX: performance counters */

/* GXSetGPMetric's FIFO writes, as its cases make them (the registers each case sets, in its order) */
static inline void gpm_xf(GM_CTX, int rb, int rc, uint32_t v) {      /* an XF register: perf0's select (0x1006) */
    R(rb) = GX_FIFO_HI; R(0) = GX_CMD_LOAD_XF;
    gm_set_u8(R(rb) - 32768, R(0));
    R(rc) = XF_PERF0; R(0) = v;
    gm_set_u32(R(rb) - 32768, R(rc));
    gm_set_u32(R(rb) - 32768, R(0));
}
static inline void gpm_bp(GM_CTX, int rb, uint32_t hi, int32_t lo) {  /* a BP register (hi + lo, through r3) */
    R(rb) = GX_FIFO_HI; R(0) = GX_CMD_LOAD_BP;
    gm_set_u8(R(rb) - 32768, R(0));
    R(3) = hi; R(0) = R(3) + (uint32_t)lo;
    gm_set_u32(R(rb) - 32768, R(0));
}
static inline void gpm_bp_word(GM_CTX, int rb, uint32_t v) {           /* a BP register, the word in r0 */
    R(rb) = GX_FIFO_HI; R(0) = GX_CMD_LOAD_BP;
    gm_set_u8(R(rb) - 32768, R(0));
    R(0) = v;
    gm_set_u32(R(rb) - 32768, R(0));
}
static inline void gpm_cp_sel(GM_CTX, uint32_t n) {                    /* the CP's perf select (in perfSel), sent */
    R(3) = gm_u32(R(5) + GXD_PERF_SEL); R(0) = n;
    R(3) = (rotl32(R(0), 4) & 0xF0u) | (R(3) & ~0xF0u);
    gm_set_u32(R(5) + GXD_PERF_SEL, R(3));
    R(3) = GX_FIFO_HI; R(0) = GX_CMD_LOAD_CP;
    gm_set_u8(R(3) - 32768, R(0));
    R(0) = CP_PERF_SEL;
    gm_set_u8(R(3) - 32768, R(0));
    R(0) = gm_u32(R(5) + GXD_PERF_SEL);
    gm_set_u32(R(3) - 32768, R(0));
}
static inline void gpm_cpreg(GM_CTX, uint32_t n) {                     /* the CP's own counter select register */
    R(3) = gm_u32(__CPREG); R(0) = n;
    gm_set_u16(R(3) + CP_REG_PERF_SEL, R(0));
}

/* 0x801C9E20 fn_801C9E20 - GXSetGPMetric(perf0, perf1) (by use): the old counters off, the new ones selected (XF, BP or CP, by a table each)
   called by: __GXInitGX */
static void gx_set_gp_metric(GM_CTX) {
    R(5) = gm_u32(__GXDATA);
    /* the old perf0 counter off: its XF select, BP 0x23 or BP 0x24 */
    R(6) = gm_u32(R(5) + GXD_PERF0);
    R(0) = R(6) - 11;
    cr_cmp_u(ctx, 0, R(0), 0xFu);
    if (!CR_BIT(ctx, 1)) {
        gpm_bp_word(GM_PASS, 6, 0x23000000u);
    } else {
        cr_cmp_u(ctx, 0, R(6), 0xAu);
        int xf = !CR_BIT(ctx, 1);
        if (!xf) {
            R(0) = R(6) - 27;
            cr_cmp_u(ctx, 0, R(0), 0x6u);
            if (!CR_BIT(ctx, 1)) gpm_bp_word(GM_PASS, 6, 0x24000000u);
            else {
                cr_cmp_s(ctx, 0, (int32_t)R(6), 34);
                xf = CR_BIT(ctx, 2);
            }
        }
        if (xf) {
            R(7) = GX_FIFO_HI; R(0) = GX_CMD_LOAD_XF;
            gm_set_u8(R(7) - 32768, R(0));
            R(6) = XF_PERF0; R(0) = 0;
            gm_set_u32(R(7) - 32768, R(6));
            gm_set_u32(R(7) - 32768, R(0));
        }
    }
    /* the old perf1 counter off: BP 0x67, the CP's select in perfSel, or the CP register */
    R(6) = gm_u32(R(5) + GXD_PERF1);
    cr_cmp_u(ctx, 0, R(6), 0x8u);
    int bp = !CR_BIT(ctx, 1);
    if (!bp) {
        R(0) = R(6) - 9;
        cr_cmp_u(ctx, 0, R(0), 0x7u);
        if (!CR_BIT(ctx, 1)) {
            R(8) = gm_u32(R(5) + GXD_PERF_SEL);
            R(6) = GX_FIFO_HI; R(7) = GX_CMD_LOAD_CP; R(0) = CP_PERF_SEL;
            R(8) = R(8) & 0xFFFFFF0Fu;
            gm_set_u32(R(5) + GXD_PERF_SEL, R(8));
            gm_set_u8(R(6) - 32768, R(7));
            gm_set_u8(R(6) - 32768, R(0));
            R(0) = gm_u32(R(5) + GXD_PERF_SEL);
            gm_set_u32(R(6) - 32768, R(0));
        } else {
            R(0) = R(6) - 17;
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (!CR_BIT(ctx, 1)) {
                R(6) = gm_u32(__CPREG); R(0) = 0;
                gm_set_u16(R(6) + CP_REG_PERF_SEL, R(0));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(6), 21);
                bp = CR_BIT(ctx, 2);
            }
        }
    }
    if (bp) gpm_bp_word(GM_PASS, 6, 0x67000000u);
    /* perf0 = r3: its select sent (0x22 is GX_PERF0_NONE: nothing) */
    cr_cmp_u(ctx, 0, R(3), 0x22u);
    gm_set_u32(R(5) + GXD_PERF0, R(3));
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(6) = JUMPTABLE_803414F0;
        R(6) = gm_u32(R(6) + R(0));
        ctx->ctr = R(6);
        switch (ctx->ctr) {
        case 0x801C9F3Cu: gpm_xf(GM_PASS, 6, 3, 627); break;
        case 0x801C9F5Cu: gpm_xf(GM_PASS, 6, 3, 330); break;
        case 0x801C9F7Cu: gpm_xf(GM_PASS, 6, 3, 363); break;
        case 0x801C9F9Cu: gpm_xf(GM_PASS, 6, 3, 132); break;
        case 0x801C9FBCu: gpm_xf(GM_PASS, 6, 3, 198); break;
        case 0x801C9FDCu: gpm_xf(GM_PASS, 6, 3, 528); break;
        case 0x801C9FFCu: gpm_xf(GM_PASS, 6, 3, 594); break;
        case 0x801CA01Cu: gpm_xf(GM_PASS, 6, 3, 561); break;
        case 0x801CA03Cu: gpm_xf(GM_PASS, 6, 3, 429); break;
        case 0x801CA05Cu: gpm_xf(GM_PASS, 6, 3, 462); break;
        case 0x801CA07Cu: gpm_xf(GM_PASS, 6, 3, 33); break;
        case 0x801CA09Cu: gpm_xf(GM_PASS, 6, 3, 339); break;
        case 0x801CA0BCu: gpm_bp(GM_PASS, 6, 0x23010000u, -20865); break;
        case 0x801CA0D8u: gpm_bp(GM_PASS, 6, 0x23010000u, -29057); break;
        case 0x801CA0F4u: gpm_bp(GM_PASS, 6, 0x23010000u, -24961); break;
        case 0x801CA110u: gpm_bp(GM_PASS, 6, 0x23000000u, 7807); break;
        case 0x801CA12Cu: gpm_bp(GM_PASS, 6, 0x23010000u, -21441); break;
        case 0x801CA148u: gpm_bp(GM_PASS, 6, 0x23010000u, -21377); break;
        case 0x801CA164u: gpm_bp(GM_PASS, 6, 0x23010000u, -21313); break;
        case 0x801CA180u: gpm_bp(GM_PASS, 6, 0x23010000u, -21249); break;
        case 0x801CA19Cu: gpm_bp(GM_PASS, 6, 0x23010000u, -21185); break;
        case 0x801CA1B8u: gpm_bp(GM_PASS, 6, 0x23010000u, -21121); break;
        case 0x801CA1D4u: gpm_bp(GM_PASS, 6, 0x23010000u, -21057); break;
        case 0x801CA1F0u: gpm_bp(GM_PASS, 6, 0x23010000u, -20993); break;
        case 0x801CA20Cu: gpm_bp(GM_PASS, 6, 0x23010000u, -20929); break;
        case 0x801CA228u: gpm_bp(GM_PASS, 6, 0x23010000u, -23937); break;
        case 0x801CA244u: gpm_bp(GM_PASS, 6, 0x23010000u, -22913); break;
        case 0x801CA260u: gpm_bp(GM_PASS, 6, 0x23010000u, -21889); break;
        case 0x801CA27Cu: gpm_bp(GM_PASS, 6, 0x24030000u, -16186); break;
        case 0x801CA298u: gpm_bp(GM_PASS, 6, 0x24030000u, -16021); break;
        case 0x801CA2B4u: gpm_bp(GM_PASS, 6, 0x24030000u, -16153); break;
        case 0x801CA2D0u: gpm_bp(GM_PASS, 6, 0x24030000u, -16120); break;
        case 0x801CA2ECu: gpm_bp(GM_PASS, 6, 0x24030000u, -16087); break;
        case 0x801CA308u: gpm_bp(GM_PASS, 6, 0x24030000u, -16054); break;
        case 0x801CA324u: gpm_bp(GM_PASS, 6, 0x24030000u, -15955); break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    /* perf1 = r4 (0x15 is GX_PERF1_NONE) */
    cr_cmp_u(ctx, 0, R(4), 0x15u);
    gm_set_u32(R(5) + GXD_PERF1, R(4));
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = JUMPTABLE_80341498;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x801CA360u: gpm_bp(GM_PASS, 4, 0x67000000u, 66); break;
        case 0x801CA37Cu: gpm_bp(GM_PASS, 4, 0x67000000u, 132); break;
        case 0x801CA398u: gpm_bp(GM_PASS, 4, 0x67000000u, 99); break;
        case 0x801CA3B4u: gpm_bp(GM_PASS, 4, 0x67000000u, 297); break;
        case 0x801CA3D0u: gpm_bp(GM_PASS, 4, 0x67000000u, 594); break;
        case 0x801CA3ECu: gpm_bp(GM_PASS, 4, 0x67000000u, 33); break;
        case 0x801CA408u: gpm_bp(GM_PASS, 4, 0x67000000u, 331); break;
        case 0x801CA424u: gpm_bp(GM_PASS, 4, 0x67000000u, 397); break;
        case 0x801CA440u: gpm_bp(GM_PASS, 4, 0x67000000u, 463); break;
        case 0x801CA478u: gpm_cp_sel(GM_PASS, 2); break;
        case 0x801CA4A8u: gpm_cp_sel(GM_PASS, 3); break;
        case 0x801CA4D8u: gpm_cp_sel(GM_PASS, 4); break;
        case 0x801CA508u: gpm_cp_sel(GM_PASS, 5); break;
        case 0x801CA538u: gpm_cp_sel(GM_PASS, 6); break;
        case 0x801CA568u: gpm_cp_sel(GM_PASS, 7); break;
        case 0x801CA598u: gpm_cp_sel(GM_PASS, 9); break;
        case 0x801CA5C8u:                       /* (8: the same, its value kept in r4) */
            R(4) = 8;
            R(0) = gm_u32(R(5) + GXD_PERF_SEL);
            R(0) = (rotl32(R(4), 4) & 0xF0u) | (R(0) & ~0xF0u);
            gm_set_u32(R(5) + GXD_PERF_SEL, R(0));
            R(3) = GX_FIFO_HI;
            gm_set_u8(R(3) - 32768, R(4));
            R(0) = CP_PERF_SEL;
            gm_set_u8(R(3) - 32768, R(0));
            R(0) = gm_u32(R(5) + GXD_PERF_SEL);
            gm_set_u32(R(3) - 32768, R(0));
            break;
        case 0x801CA5F4u: gpm_cpreg(GM_PASS, 2); break;
        case 0x801CA604u: gpm_cpreg(GM_PASS, 3); break;
        case 0x801CA614u: gpm_cpreg(GM_PASS, 4); break;
        case 0x801CA624u: gpm_cpreg(GM_PASS, 5); break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(0) = 0;
    gm_set_u16(R(5) + GXD_BP_SENT_NOT, R(0));
}

/* 0x801CA640 GXClearGPMetric - GXClearGPMetric: the CP's counters cleared
   called by: __GXInitGX */
static void gx_clear_gp_metric(GM_CTX) {
    R(3) = gm_u32(__CPREG);
    R(0) = 4;
    gm_set_u16(R(3) + 4, R(0));
}


/* ================================================================== DVD: __DVDFSInit (the next library: in this range only by its address) */

/* 0x801CA650 __DVDFSInit - __DVDFSInit: the boot info, the FST and its string table, the entry count (DVD's - left here by s7-dvd-mem)
   called by: DVDInit, fn_801CB010 */
static void dvd_fs_init(GM_CTX) {
    R(3) = 0x80000000u;
    gm_set_u32(BOOTINFO, R(3));
    R(3) = gm_u32(D_80000038);
    gm_set_u32(FSTSTART, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(MAXENTRYNUM, R(0));
        R(0) = (int32_t)R(0) * 12;
        R(0) = R(3) + R(0);
        gm_set_u32(FSTSTRINGSTART, R(0));
    }
}


/* ================================================================== entries (runtime/hle_funcs.txt) */
#define A(i) GM_ARG(i)
GM_HLE_INT (PSMTXIdentity, A(0), MTX34_SIZE) { mtx_identity(GM_PASS); }
GM_HLE_INT (PSMTXInverse, A(1), MTX34_SIZE) { mtx_inverse(GM_PASS); }
GM_HLE_INT (fn_801C08A0, A(1), MTX34_SIZE) { mtx_inv_xpose(GM_PASS); }
GM_HLE_INT (PSMTXRotRad, ctx->r[1] - 0x800, 0x800, A(0), MTX34_SIZE) { mtx_rot_rad(GM_PASS); }
GM_HLE_INT (fn_801C09F0, A(0), MTX34_SIZE) { mtx_rot_trig(GM_PASS); }
GM_HLE_INT (fn_801C0AA0, A(0), MTX34_SIZE) { mtx_rot_axis_internal(GM_PASS); }
GM_HLE_INT (PSMTXRotAxisRad, ctx->r[1] - 0x800, 0x800, A(0), MTX34_SIZE) { mtx_rot_axis_rad(GM_PASS); }
GM_HLE_INT (PSMTXTrans, A(0), MTX34_SIZE) { mtx_trans(GM_PASS); }
GM_HLE_INT (PSMTXTransApply, A(1), MTX34_SIZE) { mtx_trans_apply(GM_PASS); }
GM_HLE_INT (PSMTXScale, A(0), MTX34_SIZE) { mtx_scale(GM_PASS); }
GM_HLE_INT (PSMTXScaleApply, A(1), MTX34_SIZE) { mtx_scale_apply(GM_PASS); }
GM_HLE_INT (PSMTXQuat, A(0), MTX34_SIZE) { mtx_quat(GM_PASS); }
GM_HLE_INT (C_MTXLookAt, ctx->r[1] - 0x800, 0x800, A(0), MTX34_SIZE) { mtx_look_at(GM_PASS); }
GM_HLE_INT (fn_801C0F20, ctx->r[1] - 0x800, 0x800, A(0), MTX34_SIZE) { mtx_light_frustum(GM_PASS); }
GM_HLE_INT (fn_801C0FD0, ctx->r[1] - 0x800, 0x800, A(0), MTX34_SIZE) { mtx_light_perspective(GM_PASS); }
GM_HLE_INT (fn_801C10D0, A(0), MTX34_SIZE) { mtx_light_ortho(GM_PASS); }
GM_HLE_INT (PSMTXMultVec, A(2), VEC_SIZE) { mtx_mult_vec(GM_PASS); }
GM_HLE_INT (C_MTXFrustum, A(0), MTX44_SIZE) { mtx_frustum(GM_PASS); }
GM_HLE_INT (C_MTXPerspective, ctx->r[1] - 0x800, 0x800, A(0), MTX44_SIZE) { mtx_perspective(GM_PASS); }
GM_HLE_INT (C_MTXOrtho, A(0), MTX44_SIZE) { mtx_ortho(GM_PASS); }
GM_HLE_INT (PSVECAdd, A(2), VEC_SIZE) { vec_add(GM_PASS); }
GM_HLE_INT (PSVECSubtract, A(2), VEC_SIZE) { vec_subtract(GM_PASS); }
GM_HLE_INT (PSVECScale, A(1), VEC_SIZE) { vec_scale(GM_PASS); }
GM_HLE_INT (PSVECNormalize, A(1), VEC_SIZE) { vec_normalize(GM_PASS); }
GM_HLE_INT (PSVECMag, GM_NO_RANGE) { vec_mag(GM_PASS); }
GM_HLE_INT (PSVECDotProduct, GM_NO_RANGE) { vec_dot(GM_PASS); }
GM_HLE_INT (PSVECCrossProduct, A(2), VEC_SIZE) { vec_cross(GM_PASS); }
GM_HLE_INT (PSVECSquareDistance, ctx->r[1] - 0x800, 0x800, A(2), VEC_SIZE) { vec_half_angle(GM_PASS); }
GM_HLE_INT (fn_801C1650, GM_NO_RANGE) { vec_square_distance(GM_PASS); }
GM_HLE_INT (C_QUATMtx, ctx->r[1] - 0x800, 0x800, A(0), QUAT_SIZE) { quat_mtx(GM_PASS); }
GM_HLE_INT (C_QUATSlerp, ctx->r[1] - 0x800, 0x800, A(2), QUAT_SIZE) { quat_slerp(GM_PASS); }
GM_HLE_INT (fn_801C19F0, ctx->r[1] - 0x800, 0x800) { gx_default_tex_region_cb(GM_PASS); }
GM_HLE_INT (__GXDefaultTlutRegionCallback, GM_NO_RANGE) { gx_default_tlut_region_cb(GM_PASS); }
GM_HLE_INT (fn_801C1B10, ctx->r[1] - 0x800, 0x800, GX_VARS, GX_VARS_SIZE) { gx_shutdown(GM_PASS); }
GM_HLE_INT (__GXInitRevisionBits, gm_u32(__GXDATA), GXDATA_SIZE) { gx_init_revision_bits(GM_PASS); }
GM_HLE_INT (GXInit, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE, GX_VARS, GX_VARS_SIZE, GX_GP_FIFO, GX_FIFOS_SIZE, GX_FIFO_OBJ, FIFOOBJ_SIZE) { gx_init_lib(GM_PASS); }
GM_HLE_INT (__GXInitGX, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_init_gx(GM_PASS); }
GM_HLE_INT (fn_801C2B80, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE, GX_VARS, GX_VARS_SIZE) { gx_cp_interrupt(GM_PASS); }
GM_HLE_INT (GXInitFifoBase, ctx->r[1] - 0x800, 0x800, A(0), FIFOOBJ_SIZE) { gx_init_fifo_base(GM_PASS); }
GM_HLE_INT (CPGPLinkCheck, ctx->r[1] - 0x800, 0x800) { cpgp_link_check(GM_PASS); }
GM_HLE_INT (fn_801C33E0, GM_NO_RANGE) { gx_is_gp_fifo_ready(GM_PASS); }
GM_HLE_INT (fn_801C3440, ctx->r[1] - 0x800, 0x800, A(0), FIFOOBJ_SIZE) { gx_get_cpu_fifo(GM_PASS); }
GM_HLE_INT (fn_801C34D0, GM_NO_RANGE) { gx_get_fifo_count(GM_PASS); }
GM_HLE_INT (fn_801C34E0, GM_NO_RANGE) { gx_get_fifo_wrap(GM_PASS); }
GM_HLE_INT (fn_801C34F0, ctx->r[1] - 0x800, 0x800, GX_VARS, GX_VARS_SIZE) { gx_set_breakpt_cb(GM_PASS); }
GM_HLE_INT (fn_801C35C0, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE, GX_VARS, GX_VARS_SIZE, GX_GP_FIFO, GX_FIFOS_SIZE) { gx_clean_gp_fifo(GM_PASS); }
GM_HLE_INT (GXSetCurrentGXThread, ctx->r[1] - 0x800, 0x800, GX_VARS, GX_VARS_SIZE) { gx_set_current_thread(GM_PASS); }
GM_HLE_INT (fn_801C37B0, GM_NO_RANGE) { gx_get_current_thread(GM_PASS); }
GM_HLE_INT (GXSetVtxDesc, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_vtx_desc(GM_PASS); }
GM_HLE_INT (fn_801C3A30, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_vtx_descv(GM_PASS); }
GM_HLE_INT (fn_801C3C40, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_vcd(GM_PASS); }
GM_HLE_INT (__GXCalculateVLim, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_calculate_vlim(GM_PASS); }
GM_HLE_INT (fn_801C3E20, A(1), 4) { gx_get_vtx_desc(GM_PASS); }
GM_HLE_INT (fn_801C3FE0, ctx->r[1] - 0x800, 0x800, A(0), VTX_DESC_LIST_SIZE) { gx_get_vtx_descv(GM_PASS); }
GM_HLE_INT (GXClearVtxDesc, gm_u32(__GXDATA), GXDATA_SIZE) { gx_clear_vtx_desc(GM_PASS); }
GM_HLE_INT (GXSetVtxAttrFmt, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_vtx_attr_fmt(GM_PASS); }
GM_HLE_INT (fn_801C4250, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_vtx_attr_fmtv(GM_PASS); }
GM_HLE_INT (fn_801C4420, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_vat(GM_PASS); }
GM_HLE_INT (fn_801C44A0, A(2), 4, A(3), 4, A(4), 4) { gx_get_vtx_attr_fmt(GM_PASS); }
GM_HLE_INT (fn_801C4700, ctx->r[1] - 0x800, 0x800, A(1), VTX_FMT_LIST_SIZE) { gx_get_vtx_attr_fmtv(GM_PASS); }
GM_HLE_INT (GXSetArray, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_array(GM_PASS); }
GM_HLE_INT (GXInvalidateVtxCache, gm_u32(__GXDATA), GXDATA_SIZE) { gx_invalidate_vtx_cache(GM_PASS); }
GM_HLE_INT (GXSetTexCoordGen2, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tex_coord_gen2(GM_PASS); }
GM_HLE_INT (GXSetNumTexGens, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_num_tex_gens(GM_PASS); }
GM_HLE_INT (GXSetMisc, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_misc(GM_PASS); }
GM_HLE_INT (fn_801C4AD0, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_flush(GM_PASS); }
GM_HLE_INT (fn_801C4B30, ctx->r[1] - 0x800, 0x800) { gx_reset_write_gather_pipe(GM_PASS); }
GM_HLE_INT (fn_801C4CE0, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE, GX_VARS, GX_VARS_SIZE, GX_GP_FIFO, GX_FIFOS_SIZE) { gx_abort_frame(GM_PASS); }
GM_HLE_INT (GXDrawDone, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE, GX_VARS, GX_VARS_SIZE) { gx_draw_done(GM_PASS); }
GM_HLE_INT (GXPixModeSync, gm_u32(__GXDATA), GXDATA_SIZE) { gx_pix_mode_sync(GM_PASS); }
GM_HLE_INT (GXPokeAlphaMode, GM_NO_RANGE) { gx_poke_alpha_mode(GM_PASS); }
GM_HLE_INT (fn_801C4FB0, GM_NO_RANGE) { gx_poke_alpha_read(GM_PASS); }
GM_HLE_INT (GXPokeDither, GM_NO_RANGE) { gx_poke_alpha_update(GM_PASS); }
GM_HLE_INT (GXPokeBlendMode, GM_NO_RANGE) { gx_poke_blend_mode(GM_PASS); }
GM_HLE_INT (fn_801C5050, GM_NO_RANGE) { gx_poke_color_update(GM_PASS); }
GM_HLE_INT (GXPokeDstAlpha, GM_NO_RANGE) { gx_poke_dst_alpha(GM_PASS); }
GM_HLE_INT (fn_801C5090, GM_NO_RANGE) { gx_poke_dither(GM_PASS); }
GM_HLE_INT (GXPokeZMode, GM_NO_RANGE) { gx_poke_z_mode(GM_PASS); }
GM_HLE_INT (fn_801C50D0, ctx->r[1] - 0x800, 0x800, GX_VARS, GX_VARS_SIZE) { gx_set_draw_sync_cb(GM_PASS); }
GM_HLE_INT (fn_801C51B0, ctx->r[1] - 0x800, 0x800, GX_VARS, GX_VARS_SIZE) { gx_set_draw_done_cb(GM_PASS); }
GM_HLE_INT (__GXPEInit, ctx->r[1] - 0x800, 0x800, GX_VARS, GX_VARS_SIZE) { gx_pe_init(GM_PASS); }
GM_HLE_INT (fn_801C52F0, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_dirty_state(GM_PASS); }
GM_HLE_INT (GXBegin, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_begin(GM_PASS); }
GM_HLE_INT (fn_801C56C0, gm_u32(__GXDATA), GXDATA_SIZE) { gx_send_flush_prim(GM_PASS); }
GM_HLE_INT (GXSetLineWidth, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_line_width(GM_PASS); }
GM_HLE_INT (GXSetPointSize, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_point_size(GM_PASS); }
GM_HLE_INT (fn_801C5820, gm_u32(__GXDATA), GXDATA_SIZE) { gx_enable_tex_offsets(GM_PASS); }
GM_HLE_INT (GXSetCullMode, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_cull_mode(GM_PASS); }
GM_HLE_INT (fn_801C5890, A(0), 4) { gx_get_cull_mode(GM_PASS); }
GM_HLE_INT (fn_801C58B0, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_coplanar(GM_PASS); }
GM_HLE_INT (fn_801C58F0, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_gen_mode(GM_PASS); }
GM_HLE_INT (fn_801C5920, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_disp_copy_src(GM_PASS); }
GM_HLE_INT (GXSetDispCopyDst, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_disp_copy_dst(GM_PASS); }
GM_HLE_INT (GXSetTexCopyDst, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tex_copy_dst(GM_PASS); }
GM_HLE_INT (GXSetDispCopyFrame2Field, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_disp_copy_frame2field(GM_PASS); }
GM_HLE_INT (GXSetCopyClamp, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_copy_clamp(GM_PASS); }
GM_HLE_INT (fn_801C5B30, ctx->r[1] - 0x800, 0x800) { gx_get_num_xfb_lines(GM_PASS); }
GM_HLE_INT (fn_801C5BC0, ctx->r[1] - 0x800, 0x800) { gx_get_y_scale_factor(GM_PASS); }
GM_HLE_INT (fn_801C5DF0, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_disp_copy_y_scale(GM_PASS); }
GM_HLE_INT (fn_801C5EC0, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_copy_clear(GM_PASS); }
GM_HLE_INT (GXSetCopyFilter, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_copy_filter(GM_PASS); }
GM_HLE_INT (GXSetDispCopyGamma, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_disp_copy_gamma(GM_PASS); }
GM_HLE_INT (GXCopyTex, gm_u32(__GXDATA), GXDATA_SIZE) { gx_copy_tex(GM_PASS); }
GM_HLE_INT (fn_801C63F0, gm_u32(__GXDATA), GXDATA_SIZE) { gx_clear_bounding_box(GM_PASS); }
GM_HLE_INT (GXInitLightAttn, A(0), LIGHTOBJ_SIZE) { gx_init_light_attn(GM_PASS); }
GM_HLE_INT (fn_801C6450, A(0), LIGHTOBJ_SIZE) { gx_init_light_attn_a(GM_PASS); }
GM_HLE_INT (fn_801C6460, A(0), LIGHTOBJ_SIZE) { gx_init_light_attn_k(GM_PASS); }
GM_HLE_INT (GXInitLightSpot, ctx->r[1] - 0x800, 0x800, A(0), LIGHTOBJ_SIZE) { gx_init_light_spot(GM_PASS); }
GM_HLE_INT (GXInitLightDistAttn, A(0), LIGHTOBJ_SIZE) { gx_init_light_dist_attn(GM_PASS); }
GM_HLE_INT (GXInitLightPos, A(0), LIGHTOBJ_SIZE) { gx_init_light_pos(GM_PASS); }
GM_HLE_INT (fn_801C66F0, A(1), 4, A(2), 4, A(3), 4) { gx_get_light_pos(GM_PASS); }
GM_HLE_INT (GXInitLightDir, A(0), LIGHTOBJ_SIZE) { gx_init_light_dir(GM_PASS); }
GM_HLE_INT (fn_801C6730, A(1), 4, A(2), 4, A(3), 4) { gx_get_light_dir(GM_PASS); }
GM_HLE_INT (GXInitSpecularDir, ctx->r[1] - 0x800, 0x800, A(0), LIGHTOBJ_SIZE) { gx_init_specular_dir(GM_PASS); }
GM_HLE_INT (GXInitLightColor, A(0), LIGHTOBJ_SIZE) { gx_init_light_color(GM_PASS); }
GM_HLE_INT (GXLoadLightObjImm, gm_u32(__GXDATA), GXDATA_SIZE) { gx_load_light_obj_imm(GM_PASS); }
GM_HLE_INT (GXSetChanAmbColor, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_chan_amb_color(GM_PASS); }
GM_HLE_INT (GXSetChanMatColor, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_chan_mat_color(GM_PASS); }
GM_HLE_INT (GXSetNumChans, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_num_chans(GM_PASS); }
GM_HLE_INT (GXSetChanCtrl, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_chan_ctrl(GM_PASS); }
GM_HLE_INT (GXGetTexBufferSize, GM_NO_RANGE) { gx_get_tex_buffer_size(GM_PASS); }
GM_HLE_INT (fn_801C6CD0, A(1), 4, A(2), 4) { gx_get_tex_tile_shift(GM_PASS); }
GM_HLE_INT (GXInitTexObj, ctx->r[1] - 0x800, 0x800, A(0), TEXOBJ_SIZE) { gx_init_tex_obj(GM_PASS); }
GM_HLE_INT (GXInitTexObjCI, ctx->r[1] - 0x800, 0x800, A(0), TEXOBJ_SIZE) { gx_init_tex_obj_ci(GM_PASS); }
GM_HLE_INT (GXInitTexObjLOD, ctx->r[1] - 0x800, 0x800, A(0), TEXOBJ_SIZE) { gx_init_tex_obj_lod(GM_PASS); }
GM_HLE_INT (GXInitTexObjWrapMode, A(0), TEXOBJ_SIZE) { gx_init_tex_obj_wrap_mode(GM_PASS); }
GM_HLE_INT (GXInitTexObjTlut, A(0), TEXOBJ_SIZE) { gx_init_tex_obj_tlut(GM_PASS); }
GM_HLE_INT (fn_801C7130, A(0), TEXOBJ_SIZE) { gx_init_tex_obj_filter(GM_PASS); }
GM_HLE_INT (fn_801C7160, A(0), TEXOBJ_SIZE) { gx_init_tex_obj_user_data(GM_PASS); }
GM_HLE_INT (fn_801C7170, GM_NO_RANGE) { gx_get_tex_obj_user_data(GM_PASS); }
GM_HLE_INT (fn_801C7180, A(1), 4, A(2), 2, A(3), 2, A(4), 4, A(5), 4, A(6), 4, A(7), 1) { gx_get_tex_obj_all(GM_PASS); }
GM_HLE_INT (GXGetTexObjHeight, GM_NO_RANGE) { gx_get_tex_obj_width(GM_PASS); }
GM_HLE_INT (fn_801C7200, GM_NO_RANGE) { gx_get_tex_obj_height(GM_PASS); }
GM_HLE_INT (fn_801C7220, GM_NO_RANGE) { gx_get_tex_obj_fmt(GM_PASS); }
GM_HLE_INT (fn_801C7230, GM_NO_RANGE) { gx_get_tex_obj_wrap_s(GM_PASS); }
GM_HLE_INT (fn_801C7240, GM_NO_RANGE) { gx_get_tex_obj_wrap_t(GM_PASS); }
GM_HLE_INT (fn_801C7250, GM_NO_RANGE) { gx_get_tex_obj_mipmap(GM_PASS); }
GM_HLE_INT (fn_801C7260, ctx->r[1] - 0x800, 0x800, A(1), 4, A(2), 4, A(3), 4, A(4), 4, A(5), 4, A(6), 1, A(7), 1) { gx_get_tex_obj_lod_all(GM_PASS); }
GM_HLE_INT (fn_801C7340, GM_NO_RANGE) { gx_get_tex_obj_tlut(GM_PASS); }
GM_HLE_INT (GXLoadTexObjPreLoaded, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE, A(0), TEXOBJ_SIZE, A(1), TEXREGION_SIZE) { gx_load_tex_obj_preloaded(GM_PASS); }
GM_HLE_INT (GXLoadTexObj, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE, A(0), TEXOBJ_SIZE) { gx_load_tex_obj(GM_PASS); }
GM_HLE_INT (GXInitTlutObj, A(0), TLUTOBJ_SIZE) { gx_init_tlut_obj(GM_PASS); }
GM_HLE_INT (fn_801C7550, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_load_tlut(GM_PASS); }
GM_HLE_INT (GXInitTexCacheRegion, A(0), TEXREGION_SIZE) { gx_init_tex_cache_region(GM_PASS); }
GM_HLE_INT (GXInitTlutRegion, A(0), TEXREGION_SIZE) { gx_init_tlut_region(GM_PASS); }
GM_HLE_INT (GXInvalidateTexAll, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_invalidate_tex_all(GM_PASS); }
GM_HLE_INT (GXSetTlutRegionCallback, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tex_region_cb(GM_PASS); }
GM_HLE_INT (fn_801C7730, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tlut_region_cb(GM_PASS); }
GM_HLE_INT (fn_801C7750, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tex_coord_scale_manually(GM_PASS); }
GM_HLE_INT (fn_801C77D0, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tex_coord_cyl_wrap(GM_PASS); }
GM_HLE_INT (fn_801C7840, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_su_regs(GM_PASS); }
GM_HLE_INT (fn_801C78D0, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_su_tex_regs(GM_PASS); }
GM_HLE_INT (__GXSetTmemConfig, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tmem_config(GM_PASS); }
GM_HLE_INT (GXSetTevIndirect, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_indirect(GM_PASS); }
GM_HLE_INT (fn_801C7E00, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_ind_tex_mtx(GM_PASS); }
GM_HLE_INT (fn_801C7F40, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_ind_tex_coord_scale(GM_PASS); }
GM_HLE_INT (fn_801C8040, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_ind_tex_order(GM_PASS); }
GM_HLE_INT (GXSetNumIndStages, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_num_ind_stages(GM_PASS); }
GM_HLE_INT (GXSetTevDirect, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_direct(GM_PASS); }
GM_HLE_INT (fn_801C8180, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_ind_warp(GM_PASS); }
GM_HLE_INT (fn_801C81E0, GM_NO_RANGE) { gx_update_bp_mask(GM_PASS); }
GM_HLE_INT (__GXSetIndirectMask, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_indirect_mask(GM_PASS); }
GM_HLE_INT (__GXFlushTextureState, gm_u32(__GXDATA), GXDATA_SIZE) { gx_flush_texture_state(GM_PASS); }
GM_HLE_INT (GXSetTevOp, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_op(GM_PASS); }
GM_HLE_INT (GXSetTevColorIn, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_color_in(GM_PASS); }
GM_HLE_INT (GXSetTevAlphaIn, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_alpha_in(GM_PASS); }
GM_HLE_INT (GXSetTevColorOp, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_color_op(GM_PASS); }
GM_HLE_INT (GXSetTevAlphaOp, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_alpha_op(GM_PASS); }
GM_HLE_INT (GXSetTevColor, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_color(GM_PASS); }
GM_HLE_INT (GXSetTevColorS10, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_color_s10(GM_PASS); }
GM_HLE_INT (GXSetTevKColor, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_k_color(GM_PASS); }
GM_HLE_INT (GXSetTevKColorSel, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_k_color_sel(GM_PASS); }
GM_HLE_INT (GXSetTevKAlphaSel, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_k_alpha_sel(GM_PASS); }
GM_HLE_INT (GXSetTevSwapMode, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_swap_mode(GM_PASS); }
GM_HLE_INT (GXSetTevSwapModeTable, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_swap_mode_table(GM_PASS); }
GM_HLE_INT (GXSetAlphaCompare, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_alpha_compare(GM_PASS); }
GM_HLE_INT (fn_801C8700, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_z_texture(GM_PASS); }
GM_HLE_INT (GXSetTevOrder, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_tev_order(GM_PASS); }
GM_HLE_INT (GXSetNumTevStages, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_num_tev_stages(GM_PASS); }
GM_HLE_INT (GXSetFog, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_fog(GM_PASS); }
GM_HLE_INT (fn_801C8B50, ctx->r[1] - 0x800, 0x800, A(0), FOGADJ_SIZE) { gx_init_fog_adj_table(GM_PASS); }
GM_HLE_INT (GXSetFogRangeAdj, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_fog_range_adj(GM_PASS); }
GM_HLE_INT (GXSetBlendMode, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_blend_mode(GM_PASS); }
GM_HLE_INT (GXSetColorUpdate, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_color_update(GM_PASS); }
GM_HLE_INT (GXSetAlphaUpdate, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_alpha_update(GM_PASS); }
GM_HLE_INT (GXSetZMode, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_z_mode(GM_PASS); }
GM_HLE_INT (GXSetZCompLoc, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_z_comp_loc(GM_PASS); }
GM_HLE_INT (fn_801C8EE0, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_pixel_fmt(GM_PASS); }
GM_HLE_INT (GXSetDither, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_dither(GM_PASS); }
GM_HLE_INT (GXSetDstAlpha, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_dst_alpha(GM_PASS); }
GM_HLE_INT (fn_801C8FF0, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_field_mask(GM_PASS); }
GM_HLE_INT (GXSetFieldMode, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_field_mode(GM_PASS); }
GM_HLE_INT (fn_801C90A0, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_draw_sphere(GM_PASS); }
GM_HLE_INT (fn_801C9470, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE, GX_VARS, GX_VARS_SIZE, GX_GP_FIFO, GX_FIFOS_SIZE, GX_DL_FIFO, GX_DL_STATE_SIZE) { gx_begin_display_list(GM_PASS); }
GM_HLE_INT (fn_801C9530, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE, GX_VARS, GX_VARS_SIZE, GX_GP_FIFO, GX_FIFOS_SIZE, GX_DL_FIFO, GX_DL_STATE_SIZE) { gx_end_display_list(GM_PASS); }
GM_HLE_INT (GXCallDisplayList, ctx->r[1] - 0x800, 0x800, gm_u32(__GXDATA), GXDATA_SIZE) { gx_call_display_list(GM_PASS); }
GM_HLE_INT (fn_801C9660, ctx->r[1] - 0x800, 0x800, A(3), 4, A(4), 4, A(5), 4) { gx_project(GM_PASS); }
GM_HLE_INT (fn_801C97F0, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_projection_regs(GM_PASS); }
GM_HLE_INT (GXSetProjectionv, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_projectionv(GM_PASS); }
GM_HLE_INT (GXGetProjectionv, A(0), PROJV_SIZE) { gx_get_projectionv(GM_PASS); }
GM_HLE_INT (GXLoadPosMtxImm, gm_u32(__GXDATA), GXDATA_SIZE) { gx_load_pos_mtx_imm(GM_PASS); }
GM_HLE_INT (fn_801C9990, gm_u32(__GXDATA), GXDATA_SIZE) { gx_load_pos_mtx_indx(GM_PASS); }
GM_HLE_INT (GXLoadNrmMtxImm, gm_u32(__GXDATA), GXDATA_SIZE) { gx_load_nrm_mtx_imm(GM_PASS); }
GM_HLE_INT (fn_801C9A20, gm_u32(__GXDATA), GXDATA_SIZE) { gx_load_nrm_mtx_indx3x3(GM_PASS); }
GM_HLE_INT (GXSetCurrentMtx, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_current_mtx(GM_PASS); }
GM_HLE_INT (GXLoadTexMtxImm, gm_u32(__GXDATA), GXDATA_SIZE) { gx_load_tex_mtx_imm(GM_PASS); }
GM_HLE_INT (fn_801C9B40, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_viewport_regs(GM_PASS); }
GM_HLE_INT (GXSetViewportJitter, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_viewport_jitter(GM_PASS); }
GM_HLE_INT (GXGetViewportv, A(0), VIEWPORTV_SIZE) { gx_get_viewportv(GM_PASS); }
GM_HLE_INT (GXGetScissor, A(0), 4, A(1), 4, A(2), 4, A(3), 4) { gx_get_scissor(GM_PASS); }
GM_HLE_INT (fn_801C9D20, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_scissor_box_offset(GM_PASS); }
GM_HLE_INT (GXSetClipMode, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_clip_mode(GM_PASS); }
GM_HLE_INT (__GXSetMatrixIndex, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_matrix_index(GM_PASS); }
GM_HLE_INT (fn_801C9E20, gm_u32(__GXDATA), GXDATA_SIZE) { gx_set_gp_metric(GM_PASS); }
GM_HLE_INT (GXClearGPMetric, GM_NO_RANGE) { gx_clear_gp_metric(GM_PASS); }
GM_HLE_INT (__DVDFSInit, BOOTINFO, 4, FSTSTART, 4, FSTSTRINGSTART, 4, MAXENTRYNUM, 4) { dvd_fs_init(GM_PASS); }
