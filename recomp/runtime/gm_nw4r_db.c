/* gm_nw4r_db.c - NintendoWare's debug library (nw4r::db) - the console, DirectPrint, the exception screen and
 * the map files - as register-exact natives (track B, gm.h, docs/DECOMP.md; STOCK.md stage 7):
 * 0x80233260-0x80235F40.
 *
 * What runs in play: Exception_Init and the exception thread (EGG::Exception::create at boot: the thread starts,
 * then waits for a message for good) and Console_Create (the exception console). The rest runs when the game
 * crashes or prints to a console - never in play under the port (its CPU exceptions don't reach the error
 * handler, and the game draws no console) - and is driven by the directed test below (RT_TEST_NW4RDB): text
 * through Exception_Printf_ and a console of its own, the console drawn with DirectPrint into a frame buffer of
 * its own, the exception screen's report of a made-up context, and symbol lookups in a map file in memory.
 *
 * Already native and not repeated here (gm_nw4r_g3d.c): DirectPrint_Init, DirectPrint_ChangeXfb (fn_80233420),
 * the exception callbacks (fn_802356B0, fn_802356D0), Exception_SetDisplayInfo, MapFile_RegistOnDvd.
 * Left recompiled, dead under the port (nothing reaches them; HANDOFF's table): DirectPrint_SetupFB (0x80233A70,
 * VI), the error handler (0x80234720) and the exception screen's loop (0x802348F0) - both only after a CPU
 * exception -, GetCharOnDvd_ (0x80235830: the disc has no map file), the SDK's debugger comm stubs before this
 * range and the unreferenced code after it.
 *
 * Names: the symbol map's where it has them, else nw4r::db's by what the function does and what calls it,
 * marked "(by use)". Globals are named by use, the rest D_<address> with their section.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (if / else, for (;;) loops with
 * GM_LOOP() on every edge the PowerPC code branches back on, no gotos), checked against the PowerPC control flow
 * (the same statements, conditions, polls and returns in the same order on every path); the map-file parser
 * (QuerySymbolToSingleMapFile_) by hand. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
#include <stdlib.h>
#include <string.h>
RT_STATE_FILE                                   /* (library code: its variables are part of a save state) */

/* ---- the structures (by use) */
#define CONSOLE_TEXT        0       /* char *: the text, (width + 1) * height bytes */
#define CONSOLE_WIDTH       4       /* u16 */
#define CONSOLE_HEIGHT      6       /* u16 */
#define CONSOLE_PRIORITY    8       /* u16: the list's order */
#define CONSOLE_ATTR        10      /* u16 */
#define CONSOLE_POS_X       28      /* s16: where DrawDirect draws it */
#define CONSOLE_POS_Y       30      /* s16 */
#define CONSOLE_VIEW_LINES  32      /* u16 */
#define CONSOLE_VISIBLE     34      /* u8 */
#define CONSOLE_NEXT        40      /* the list r13-18960 */
#define CONSOLE_HEAD        44      /* the header's size: the text follows it */
#define CONSOLE_SIZE(c)     ((gm_u16((c) + CONSOLE_WIDTH) + 1) * gm_u16((c) + CONSOLE_HEIGHT) + CONSOLE_HEAD)
#define EXC_RECORD_SIZE     864     /* nw4r::db::sException: the thread (+0), the message queue (+792), the
                                       stack pointer of the error (+828), the console (+832), its render mode
                                       (+836), the FPSCR (+848 / +852), the display info (+856) */
#define EXC_STACK_SIZE      16384
#define MAPFILE_TEXT        0       /* a map file record (16 bytes): the text in memory, or 0 */
#define MAPFILE_MODULE      4       /* OSModuleInfo *, or 0 for the main program */
#define MAPFILE_ENTRY       8       /* the disc entry (-1: none) */
#define MAPFILE_NEXT        12
#define MOD_NUM_SECTIONS    12      /* OSModuleInfo */
#define MOD_SECTION_INFO    16      /* (offset, size) pairs */
#define CH_NL               10
#define CH_DOT              46
#define CH_SPACE            32
#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */

/* ---- addresses: the symbol map's names (config/symbols.txt) where it has them, by use where they are
   clear, the rest D_<address> with its section (by use) */
#define EXC_ERROR_HANDLER_FN             0x80234720u /* the error handler (left recompiled: only after a CPU exception) */
#define EXC_THREAD_FN                    0x80234860u /* the exception thread */
#define MAP_GETC_MEM_FN                  0x80235820u /* GetCharOnMem_ */
#define MAP_GETC_DVD_FN                  0x80235830u /* GetCharOnDvd_ (left recompiled) */
#define D_802F71E8                       0x802F71E8u /* (rodata, by use) */
#define D_802F7268                       0x802F7268u /* (rodata, by use) */
#define D_802F7368                       0x802F7368u /* (rodata, by use) */
#define D_8034CF30                       0x8034CF30u /* (data, by use) */
#define D_8034CF40                       0x8034CF40u /* (data, by use) */
#define D_8034CF50                       0x8034CF50u /* (data, by use) */
#define D_8034CF68                       0x8034CF68u /* (data, by use) */
#define D_8034D018                       0x8034D018u /* (data, by use) */
#define D_8034D018_C                     0x8034D024u /* D_8034D018 + 0xC */
#define D_8034D018_50                    0x8034D068u /* D_8034D018 + 0x50 */
#define D_8034D018_88                    0x8034D0A0u /* D_8034D018 + 0x88 */
#define D_8034D018_B8                    0x8034D0D0u /* D_8034D018 + 0xB8 */
#define D_8034D018_C8                    0x8034D0E0u /* D_8034D018 + 0xC8 */
#define D_8034D018_E4                    0x8034D0FCu /* D_8034D018 + 0xE4 */
#define D_8034D018_10C                   0x8034D124u /* D_8034D018 + 0x10C */
#define D_8034D018_134                   0x8034D14Cu /* D_8034D018 + 0x134 */
#define D_8034D018_150                   0x8034D168u /* D_8034D018 + 0x150 */
#define D_8034D018_170                   0x8034D188u /* D_8034D018 + 0x170 */
#define D_8034D018_19C                   0x8034D1B4u /* D_8034D018 + 0x19C */
#define D_8034D018_1AC                   0x8034D1C4u /* D_8034D018 + 0x1AC */
#define D_8034D018_1C0                   0x8034D1D8u /* D_8034D018 + 0x1C0 */
#define D_8034D018_1E0                   0x8034D1F8u /* D_8034D018 + 0x1E0 */
#define D_8034D018_1FC                   0x8034D214u /* D_8034D018 + 0x1FC */
#define D_8034D018_218                   0x8034D230u /* D_8034D018 + 0x218 */
#define D_8034D018_238                   0x8034D250u /* D_8034D018 + 0x238 */
#define D_8034D018_260                   0x8034D278u /* D_8034D018 + 0x260 */
#define D_8034D018_280                   0x8034D298u /* D_8034D018 + 0x280 */
#define D_8034D018_298                   0x8034D2B0u /* D_8034D018 + 0x298 */
#define D_8034D018_2BC                   0x8034D2D4u /* D_8034D018 + 0x2BC */
#define D_8034D018_2DC                   0x8034D2F4u /* D_8034D018 + 0x2DC */
#define D_8034D018_2EC                   0x8034D304u /* D_8034D018 + 0x2EC */
#define D_8034D018_308                   0x8034D320u /* D_8034D018 + 0x308 */
#define D_8034D018_320                   0x8034D338u /* D_8034D018 + 0x320 */
#define D_8034D018_338                   0x8034D350u /* D_8034D018 + 0x338 */
#define D_8034D018_348                   0x8034D360u /* D_8034D018 + 0x348 */
#define D_8034D018_35C                   0x8034D374u /* D_8034D018 + 0x35C */
#define D_8034D018_370                   0x8034D388u /* D_8034D018 + 0x370 */
#define D_8034D018_388                   0x8034D3A0u /* D_8034D018 + 0x388 */
#define D_8034D018_3A8                   0x8034D3C0u /* D_8034D018 + 0x3A8 */
#define D_8034D018_3B8                   0x8034D3D0u /* D_8034D018 + 0x3B8 */
#define D_8034D018_3CC                   0x8034D3E4u /* D_8034D018 + 0x3CC */
#define D_8034D018_3E4                   0x8034D3FCu /* D_8034D018 + 0x3E4 */
#define D_8034D018_3FC                   0x8034D414u /* D_8034D018 + 0x3FC */
#define D_8034D018_418                   0x8034D430u /* D_8034D018 + 0x418 */
#define D_8034D018_434                   0x8034D44Cu /* D_8034D018 + 0x434 */
#define D_8034D018_460                   0x8034D478u /* D_8034D018 + 0x460 */
#define D_8034D018_470                   0x8034D488u /* D_8034D018 + 0x470 */
#define D_8034D018_498                   0x8034D4B0u /* D_8034D018 + 0x498 */
#define D_8034D018_4C0                   0x8034D4D8u /* D_8034D018 + 0x4C0 */
#define D_8034D018_4D4                   0x8034D4ECu /* D_8034D018 + 0x4D4 */
#define D_8034D018_4E8                   0x8034D500u /* D_8034D018 + 0x4E8 */
#define D_8034D018_4FC                   0x8034D514u /* D_8034D018 + 0x4FC */
#define D_8034D018_510                   0x8034D528u /* D_8034D018 + 0x510 */
#define DPRINT_FB                        0x803DA120u /* DirectPrint's frame buffer record (bss): the pointer, its size, width, height, stride */
#define DPRINT_FB_SIZE                   0x803DA124u /* DPRINT_FB + 0x4 */
#define DPRINT_FB_WIDTH                  0x803DA128u /* DPRINT_FB + 0x8 */
#define DPRINT_FB_HEIGHT                 0x803DA12Au /* DPRINT_FB + 0xA */
#define DPRINT_FB_STRIDE                 0x803DA12Cu /* DPRINT_FB + 0xC */
#define DPRINT_COLOR                     0x803DA130u /* DirectPrint's colours (bss) */
#define DPRINT_COLOR_4                   0x803DA134u /* DPRINT_COLOR + 0x4 */
#define DPRINT_COLOR_8                   0x803DA138u /* DPRINT_COLOR + 0x8 */
#define DPRINT_COLOR_A                   0x803DA13Au /* DPRINT_COLOR + 0xA */
#define DPRINT_COLOR_E                   0x803DA13Eu /* DPRINT_COLOR + 0xE */
#define DPRINT_COLOR_10                  0x803DA140u /* DPRINT_COLOR + 0x10 */
#define CONSOLE_MUTEX                    0x803DA148u /* the consoles' OSMutex (bss) */
#define CONSOLE_MUTEX_THREAD             0x803DA150u /* CONSOLE_MUTEX + 0x8 */
#define CONSOLE_BUF                      0x803DA160u /* Console_VFPrintf's 1 KB buffer (bss) */
#define NW4R_DB_SEXCEPTION               0x803DA560u /* nw4r::db::sException */
#define NW4R_DB_SEXCEPTION_318           0x803DA878u /* NW4R_DB_SEXCEPTION + 0x318 */
#define NW4R_DB_SEXCEPTION_338           0x803DA898u /* NW4R_DB_SEXCEPTION + 0x338 */
#define NW4R_DB_SEXCEPTION_33C           0x803DA89Cu /* NW4R_DB_SEXCEPTION + 0x33C */
#define NW4R_DB_SEXCEPTION_340           0x803DA8A0u /* NW4R_DB_SEXCEPTION + 0x340 */
#define NW4R_DB_SEXCEPTION_344           0x803DA8A4u /* NW4R_DB_SEXCEPTION + 0x344 */
#define NW4R_DB_SEXCEPTION_350           0x803DA8B0u /* NW4R_DB_SEXCEPTION + 0x350 */
#define NW4R_DB_SEXCEPTION_354           0x803DA8B4u /* NW4R_DB_SEXCEPTION + 0x354 */
#define NW4R_DB_SEXCEPTION_358           0x803DA8B8u /* NW4R_DB_SEXCEPTION + 0x358 */
#define EXC_STACK                        0x803DA8C0u /* the exception thread's stack (bss, 16 KB) */
#define MAP_DVD_BUF                      0x803DE8C0u /* the map file's 512-byte read window (bss) */
#define MAP_DVD_FILE                     0x803DEAC0u /* the map file's DVDFileInfo (bss) */
#define MAP_DVD_FILE_LENGTH              0x803DEAF4u /* MAP_DVD_FILE + 0x34 */
#define D_80429508                       0x80429508u /* (sdata, by use) */
#define D_804299A0                       0x804299A0u /* (sdata, by use) */
#define D_804299A4                       0x804299A4u /* (sdata, by use) */
#define D_804299C0                       0x804299C0u /* (sdata, by use) */
#define D_804299C4                       0x804299C4u /* (sdata, by use) */
#define D_804299C8                       0x804299C8u /* (sdata, by use) */
#define D_804299D0                       0x804299D0u /* (sdata, by use) */
#define D_804299D8                       0x804299D8u /* (sdata, by use) */
#define MAP_DVD_POS                      0x804299E0u /* r13-23712: the read window's position on the disc (-1: none) */
#define DPRINT_INITIALIZED               0x8042AC68u /* r13-18968: DirectPrint initialised */
#define CONSOLE_LIST                     0x8042AC70u /* r13-18960: the consoles, by priority */
#define CONSOLE_MUTEX_DONE               0x8042AC74u /* r13-18956: the consoles' mutex initialised */
#define EXC_MESSAGES                     0x8042AC78u /* r13-18952: the exception queue's message */
#define MAP_DVD_LENGTH                   0x8042AC80u /* r13-18944: the map file's length on the disc */
#define MAP_LIST                         0x8042AC84u /* r13-18940: the map files */
#define MAP_GETCHAR                      0x8042AC88u /* r13-18936: the map file reader (GetCharOnMem_ / GetCharOnDvd_) */
#define D_0                              0x8042E460u /* 0 (double) */

/* ================================================================== DirectPrint: text straight into a YUV frame buffer with the built-in 6x10 font */

/* 0x80233260 fn_80233260 - DirectPrint_IsActive (by use): 1 when DirectPrint is initialised (r13-18968) and has a frame buffer, else 0
   called by: fn_802340A0, fn_802348F0 */
static void dprint_is_active(GM_CTX) {
    R(0) = gm_u32(DPRINT_INITIALIZED);
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x803E0000u;
        R(0) = gm_u32(DPRINT_FB);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) R(3) = 1;
    }
}

/* 0x80233290 fn_80233290 - DirectPrint_EraseXfb(x, y, w, h) (by use): the rectangle, clipped to the frame buffer (coordinates doubled on a frame buffer over 400 wide / 300 high), filled with black (0x1080)
   called by: fn_80233570, fn_802340A0 */
static void dprint_erase(GM_CTX) {
    R(7) = 0x803E0000u;
    R(0) = gm_u32(DPRINT_FB);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(8) = DPRINT_FB;
        R(7) = 400;
        R(9) = gm_u16(R(8) + 8);
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(7)) + (uint32_t)(R(9)) + 1; R(7) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(7)) + (uint32_t)(R(7)) + ctx->xer_ca; R(7) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(7) = R(7) + 2;
        cr_cmp_s(ctx, 0, (int32_t)R(7), 2);
        if (CR_BIT(ctx, 2)) {
            R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
            R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
        }
        R(7) = R(3) + R(5);
        R(5) = rotl32(R(3), 1) & 0x1u;
        cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(9));
        R(5) = R(5) - 1;
        R(8) = R(3) &R(5);
        if (!CR_BIT(ctx, 1)) R(9) = R(7);
        R(3) = 300;
        R(7) = DPRINT_FB;
        R(5) = R(9) - R(8);
        R(11) = gm_u16(DPRINT_FB_HEIGHT);
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(3)) + (uint32_t)(R(11)) + 1; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(3)) + (uint32_t)(R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(3) = R(3) + 2;
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (CR_BIT(ctx, 2)) {
            R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
            R(6) = rotl32(R(6), 1) & 0xFFFFFFFEu;
        }
        R(6) = R(4) + R(6);
        R(3) = rotl32(R(4), 1) & 0x1u;
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(11));
        R(3) = R(3) - 1;
        R(10) = R(4) &R(3);
        if (!CR_BIT(ctx, 1)) R(11) = R(6);
        R(6) = R(11) - R(10);
        R(9) = DPRINT_FB;
        R(7) = rotl32(R(8), 1) & 0xFFFFFFFEu;
        R(4) = gm_u16(DPRINT_FB_STRIDE);
        R(11) = 0;
        R(3) = 4224;
        R(8) = (int32_t)R(4) * (int32_t)R(10);
        R(4) = 0x80000000u;
        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
        R(0) = R(0) + R(8);
        R(10) = R(7) + R(0);
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(11), (int32_t)R(6));
            if (!CR_BIT(ctx, 0)) return;
            GM_LOOP();
            cr_cmp_s(ctx, 1, (int32_t)R(5), 0);
            R(12) = 0;
            if (CR_BIT(ctx, 5)) {
                cr_cmp_s(ctx, 0, (int32_t)R(5), 8);
                R(7) = R(5) - 8;
                if (CR_BIT(ctx, 1)) {
                    R(8) = 0;
                    if (!CR_BIT(ctx, 4)) {
                        R(0) = R(4) - 2;
                        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
                        if (!CR_BIT(ctx, 1)) R(8) = 1;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(7) + 7;
                        R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                        ctx->ctr = R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                        if (CR_BIT(ctx, 1)) {
                            for (;;) {
                                gm_set_u16(R(10) + 0, R(3));
                                R(12) = R(12) + 8;
                                gm_set_u16(R(10) + 2, R(3));
                                gm_set_u16(R(10) + 4, R(3));
                                gm_set_u16(R(10) + 6, R(3));
                                gm_set_u16(R(10) + 8, R(3));
                                gm_set_u16(R(10) + 10, R(3));
                                gm_set_u16(R(10) + 12, R(3));
                                gm_set_u16(R(10) + 14, R(3));
                                R(10) = R(10) + 16;
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(0) = R(5) - R(12);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(12), (int32_t)R(5));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        gm_set_u16(R(10) + 0, R(3));
                        R(10) = R(10) + 2;
                        R(12) = R(12) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
            R(0) = gm_u16(DPRINT_FB_STRIDE);
            R(11) = R(11) + 1;
            R(0) = R(0) - R(5);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(10) = R(10) + R(0);
        }
    }
}

/* 0x80233460 fn_80233460 - DirectPrint_StoreCache (by use): DCStoreRange over the frame buffer, a tail call
   called by: fn_802340A0 */
static void dprint_store_cache(GM_CTX) {
    R(3) = 0x803E0000u;
    R(4) = DPRINT_FB;
    R(3) = gm_u32(DPRINT_FB);
    R(4) = gm_u32(R(4) + 4);
    hle_DCStoreRange(ctx, base);
}

/* 0x80233480 fn_80233480 - DirectPrint_Printf(x, y, turn over, format, ...) (by use): vsnprintf into a 256-byte stack buffer, then DrawStringToXfb without erasing
   called by: fn_80233EF0 */
static void dprint_printf(GM_CTX) {
    I2_FN(0x80233480u);
    R(12) = R(6);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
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
    R(11) = 0x803E0000u;
    gm_set_u32(R(1) + 8, R(3));
    R(0) = gm_u32(DPRINT_FB);
    gm_set_u32(R(1) + 12, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(1) + 16, R(5));
    gm_set_u32(R(1) + 20, R(6));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(10));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(1) + 408;
        R(0) = R(1) + 8;
        R(3) = 0x4000000u;
        gm_set_u32(R(1) + 104, R(3));
        R(6) = R(1) + 104;
        R(5) = R(12);
        gm_set_u32(R(1) + 108, R(4));
        R(3) = R(1) + 120;
        R(4) = 256;
        gm_set_u32(R(1) + 112, R(0));
        BL(0x80233528u, vsnprintf_802E15DC);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            R(4) = R(30);
            R(6) = R(31);
            R(5) = R(1) + 120;
            R(7) = 0;
            BL(0x80233548u, hle_fn_80233570);
        }
    }
}

/* 0x80233570 fn_80233570 - DrawStringToXfb(x, y, text, turn over, erase) (by use): line by line (tabs to 4), each line's background erased first when asked
   called by: fn_80233480 */
static void dprint_draw_string(GM_CTX) {
    I2_FN(0x80233570u);
    NV_R(25, R(3));
    R(8) = DPRINT_FB;
    R(3) = 0x2AAB0000u;
    R(8) = gm_u16(DPRINT_FB_WIDTH);
    R(0) = 400;
    NV_R(26, R(4));
    NV_R(27, R(5));
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(8)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    NV_R(28, R(6));
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(0)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    NV_R(29, R(7));
    R(0) = R(4) + 2;
    NV_R(31, R(25));
    NV_R(30, divw((int32_t)R(8), (int32_t)R(0)));
    NV_R(24, R(3) - 21845);
    for (;;) {
        R(0) = gm_u8(R(27) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            R(4) = 0;
            for (;;) {
                R(0) = gm_u8(R(3) + 0);
                R(3) = R(3) + 1;
                R(0) = (uint32_t)(int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) break;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                if (CR_BIT(ctx, 2)) break;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = R(4) + 1;
                    GM_LOOP();
                } else {
                    R(0) = R(4) + 4;
                    R(4) = R(0) & 0xFFFFFFFCu;
                    GM_LOOP();
                }
            }
            R(0) = R(4) + 2;
            R(3) = R(25) - 6;
            R(5) = (int32_t)R(0) * 6;
            R(4) = R(26) - 3;
            R(6) = 13;
            BL(0x80233624u, hle_fn_80233290);
        }
        R(0) = R(30) - R(25);
        R(3) = R(25);
        R(6) = ((int64_t)(int32_t)R(24) * (int32_t)R(0)) >> 32;
        R(4) = R(26);
        R(5) = R(27);
        R(0) = rotl32(R(6), 1) & 0x1u;
        R(6) = R(6) + R(0);
        BL(0x80233644u, hle_fn_802336D0);
        R(0) = gm_u8(R(3) + 0);
        NV_R(27, R(3));
        NV_R(26, R(26) + 10);
        R(0) = (uint32_t)(int8_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) continue;
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            NV_R(27, R(3) + 1);
            if (!CR_BIT(ctx, 2)) {
                NV_R(25, 0);
            } else {
                R(3) = R(27);
                R(4) = 10;
                BL(0x80233688u, strchr_802E1C10);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(11) = R(1) + 48;
                    return;
                }
                NV_R(25, R(31));
                NV_R(27, R(3) + 1);
            }
        } else {
            NV_R(25, R(31));
            NV_R(27, R(3) + 1);
        }
    }
}

/* 0x802336D0 fn_802336D0 - DrawStringLineToXfb (by use): the characters of one line up to the width; returns where it stopped
   called by: fn_80233570 */
static void dprint_draw_line(GM_CTX) {
    I2_FN(0x802336D0u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(31, D_802F71E8);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u8(R(28) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(11) = R(1) + 32;
            return;
        }
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(11) = R(1) + 32;
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(11) = R(1) + 32;
            return;
        }
        R(0) = R(0) & 0x7Fu;
        R(5) = gm_u8(R(31) + R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(5), 253);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(5), 255);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26);
                R(4) = R(27);
                BL(0x80233758u, hle_fn_802337B0);
            }
            NV_R(26, R(26) + 6);
            NV_R(30, R(30) + 1);
        } else {
            R(0) = R(30) & 0x3u;
            { uint32_t a_ = R(0); R(3) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
            R(0) = (int32_t)R(3) * 6;
            NV_R(30, R(30) + R(3));
            NV_R(26, R(26) + R(0));
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(29));
        if (!CR_BIT(ctx, 0)) break;
        NV_R(28, R(28) + 1);
    }
    R(0) = gm_u8(R(28) + 1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
    if (CR_BIT(ctx, 2)) NV_R(28, R(28) + 1);
    R(3) = R(28);
    R(11) = R(1) + 32;
}

/* 0x802337B0 fn_802337B0 - DrawCharToXfb (by use): one 6x10 glyph of the built-in font, two pixels per YUV word (doubled on a large frame buffer)
   called by: fn_802336D0 */
static void dprint_draw_char(GM_CTX) {
    I2_FN(0x802337B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 100);
    R(8) = R(5);
    if (!CR_BIT(ctx, 0)) R(8) = R(5) - 100;
    R(7) = 0x66660000u;
    R(0) = R(7) + 26215;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 100);
    R(0) = ((int64_t)(int32_t)R(0) * (int32_t)R(8)) >> 32;
    R(6) = D_802F7368;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(5) = (uint32_t)(v_ >> 1); }
    R(7) = rotl32(R(5), 1) & 0x1u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
    R(5) = R(5) + R(7);
    R(7) = (int32_t)R(5) * 5;
    R(5) = rotl32(R(0), 1) & 0x1u;
    R(5) = R(0) + R(5);
    R(7) = R(8) - R(7);
    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    R(0) = R(0) - R(5);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(9) = (int32_t)R(7) * 6;
    R(10) = R(6) + R(0);
    if (CR_BIT(ctx, 0)) {
        R(5) = D_802F7268;
        R(10) = R(5) + R(0);
    }
    R(12) = 0x803E0000u;
    R(6) = 400;
    R(5) = DPRINT_FB;
    R(0) = 300;
    NV_R(28, gm_u16(R(5) + 8));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(7) = gm_u16(R(5) + 10);
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(28)) + 1; R(6) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(8) = gm_u16(R(5) + 12);
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(6)) + ctx->xer_ca; R(11) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(12) = gm_u32(DPRINT_FB);
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(7)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(0)) + ctx->xer_ca; R(6) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(6) = R(6) + 2;
    R(0) = R(11) + 2;
    R(11) = (int32_t)R(6) * (int32_t)R(4);
    R(8) = (int32_t)R(11) * (int32_t)R(8);
    R(11) = (int32_t)R(3) * (int32_t)R(0);
    R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
    R(8) = R(12) + R(8);
    R(11) = rotl32(R(11), 1) & 0xFFFFFFFEu;
    R(11) = R(11) + R(8);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(3) + 6;
            R(3) = (int32_t)R(0) * (int32_t)R(3);
            cr_cmp_s(ctx, 0, (int32_t)R(28), (int32_t)R(3));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(4) + 7;
                R(3) = (int32_t)R(6) * (int32_t)R(3);
                cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(3));
                if (CR_BIT(ctx, 1)) {
                    R(7) = (int32_t)R(0) * 6;
                    R(3) = DPRINT_COLOR;
                    R(4) = D_8034CF30;
                    R(12) = 0;
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(8) = gm_u32(R(10) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        R(10) = R(10) + 4;
                        { uint32_t s_ = R(9) & 63; R(26) = s_ > 31 ? 0 : R(8) << s_; }
                        if (!CR_BIT(ctx, 2)) {
                            R(8) = rotl32(R(26), 6) & 0xCu;
                            NV_R(31, rotl32(R(26), 4) & 0xCu);
                            NV_R(30, rotl32(R(26), 8) & 0xCu);
                            R(8) = gm_u32(R(4) + R(8));
                            NV_R(31, gm_u32(R(4) + R(31)));
                            NV_R(30, gm_u32(R(4) + R(30)));
                            R(8) = rotl32(R(8), 4) & 0xFFFFFFF0u;
                            NV_R(31, rotl32(R(31), 8) & 0xFFFFFF00u);
                            R(8) = R(30) |R(8);
                            R(8) = R(31) |R(8);
                            R(8) = rotl32(R(8), 19) & 0xFFF80000u;
                        } else {
                            R(8) = rotl32(R(26), 31) & 0x7E000000u;
                        }
                        NV_R(31, R(7) + 1);
                        NV_R(31, rotl32(R(31), 31) & 0x7FFFFFFFu);
                        ctx->ctr = R(31);
                        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                        if (CR_BIT(ctx, 1)) {
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                NV_R(27, R(8) & 0x40000000u);
                                CR0(ctx, R(27));
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(29, 64);
                                } else {
                                    NV_R(29, gm_u16(DPRINT_COLOR_8));
                                }
                                NV_R(30, R(8) & 0x80000000u);
                                CR0(ctx, R(30));
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(30, 32);
                                } else {
                                    NV_R(30, gm_u16(DPRINT_COLOR_A));
                                }
                                NV_R(26, R(8) & 0x20000000u);
                                CR0(ctx, R(26));
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(28, 32);
                                } else {
                                    NV_R(28, gm_u16(DPRINT_COLOR_A));
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(31, 0);
                                } else {
                                    NV_R(31, gm_u16(DPRINT_COLOR_4));
                                }
                                NV_R(30, R(28) + R(30));
                                cr_cmp_s(ctx, 0, (int32_t)R(6), 1);
                                NV_R(30, R(29) + R(30));
                                NV_R(30, R(31) |R(30));
                                gm_set_u16(R(11) + 0, R(30));
                                NV_R(28, R(30) & 0xFFFFu);
                                if (CR_BIT(ctx, 1)) {
                                    NV_R(30, gm_u16(R(5) + 12));
                                    NV_R(30, rotl32(R(30), 1) & 0xFFFFFFFEu);
                                    gm_set_u16(R(11) + R(30), R(28));
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(28, 64);
                                } else {
                                    NV_R(28, gm_u16(DPRINT_COLOR_E));
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(29, 32);
                                } else {
                                    NV_R(29, gm_u16(DPRINT_COLOR_10));
                                }
                                NV_R(30, R(8) & 0x10000000u);
                                CR0(ctx, R(30));
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(31, 32);
                                } else {
                                    NV_R(31, gm_u16(DPRINT_COLOR_10));
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(30, 0);
                                } else {
                                    NV_R(30, gm_u16(DPRINT_COLOR_4));
                                }
                                NV_R(31, R(31) + R(29));
                                cr_cmp_s(ctx, 0, (int32_t)R(6), 1);
                                NV_R(31, R(28) + R(31));
                                NV_R(31, R(30) |R(31));
                                gm_set_u16(R(11) + 2, R(31));
                                NV_R(26, R(31) & 0xFFFFu);
                                if (CR_BIT(ctx, 1)) {
                                    NV_R(31, gm_u16(R(5) + 12));
                                    NV_R(31, rotl32(R(31), 1) & 0xFFFFFFFEu);
                                    NV_R(31, R(11) + R(31));
                                    gm_set_u16(R(31) + 2, R(26));
                                }
                                R(8) = rotl32(R(8), 2) & 0xFFFFFFFCu;
                                R(11) = R(11) + 4;
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                        R(8) = gm_u16(R(5) + 12);
                        R(12) = R(12) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 7);
                        R(8) = (int32_t)R(8) * (int32_t)R(6);
                        R(8) = R(8) - R(7);
                        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                        R(11) = R(11) + R(8);
                        if (!CR_BIT(ctx, 0)) {
                            R(11) = R(1) + 32;
                            return;
                        }
                        GM_LOOP();
                    }
                }
            }
        }
    }
    R(11) = R(1) + 32;
}


/* ================================================================== the console: a ring of text lines, printed to and drawn with DirectPrint */

/* 0x80233C60 fn_80233C60 - Console_Destroy's body (by use): the console out of the list r13-18960 under the console mutex (OSPanic when it is not there)
   called by: fn_80233EC0 */
static void console_unlink(GM_CTX) {
    I2_FN(0x80233C60u);
    R(4) = 0x803E0000u;
    NV_R(31, R(3));
    R(3) = CONSOLE_MUTEX;
    BL(0x80233C80u, OSLockMutex_801B2E60);
    R(4) = gm_u32(CONSOLE_LIST);
    cr_cmp_u(ctx, 0, R(4), R(31));
    if (!CR_BIT(ctx, 2)) {
        for (;;) {
            R(0) = gm_u32(R(4) + 40);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = D_8034CF40;
                R(4) = 386;
                R(5) = D_8034CF50;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80233CF0u, hle_OSPanic);
                break;
            }
            GM_LOOP();
            cr_cmp_u(ctx, 0, R(0), R(31));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + 40);
                R(0) = 0;
                gm_set_u32(R(4) + 40, R(3));
                gm_set_u32(R(31) + 40, R(0));
                break;
            }
            R(4) = R(0);
        }
    } else {
        R(3) = gm_u32(R(31) + 40);
        R(0) = 0;
        gm_set_u32(CONSOLE_LIST, R(3));
        gm_set_u32(R(31) + 40, R(0));
    }
    R(3) = CONSOLE_MUTEX;
    BL(0x80233CFCu, OSUnlockMutex_801B2F40);
}

/* 0x80233D10 fn_80233D10 - Console_Create(buffer, width, height, view lines, priority, attributes) (by use): the header (text at +44), the mutex once, the positions cleared, linked into r13-18960 by priority; returns the console
   called by: fn_802D7570, gm_nw4r_g3d.c */
static void console_create(GM_CTX) {
    I2_FN(0x80233D10u);
    R(0) = gm_u8(CONSOLE_MUTEX_DONE);
    NV_R(31, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(28, R(6));
    NV_R(29, R(7));
    NV_R(30, R(8));
    if (CR_BIT(ctx, 2)) {
        R(3) = CONSOLE_MUTEX;
        BL(0x80233D54u, OSInitMutex_801B2E20);
        R(0) = 1;
        gm_set_u8(CONSOLE_MUTEX_DONE, R(0));
    }
    R(4) = 0;
    R(5) = R(31) + 44;
    R(3) = 30;
    R(0) = 50;
    gm_set_u32(R(31) + 0, R(5));
    gm_set_u16(R(31) + 4, R(26));
    gm_set_u16(R(31) + 6, R(27));
    gm_set_u16(R(31) + 8, R(29));
    gm_set_u16(R(31) + 10, R(30));
    gm_set_u8(R(31) + 34, R(4));
    gm_set_u16(R(31) + 12, R(4));
    gm_set_u16(R(31) + 14, R(4));
    gm_set_u16(R(31) + 16, R(4));
    gm_set_u32(R(31) + 20, R(4));
    gm_set_u32(R(31) + 24, R(4));
    gm_set_u16(R(31) + 28, R(3));
    gm_set_u16(R(31) + 30, R(0));
    gm_set_u16(R(31) + 32, R(28));
    gm_set_u32(R(31) + 36, R(4));
    BL(0x80233DACu, hle_OSGetCurrentThread);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = CONSOLE_MUTEX;
        R(0) = gm_u32(CONSOLE_MUTEX_THREAD);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    } else {
        R(3) = CONSOLE_MUTEX;
        BL(0x80233DC0u, OSLockMutex_801B2E60);
        R(0) = 1;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80233DE8u, OSDisableInterrupts_801B1140);
        R(0) = 0;
        gm_set_u16(R(31) + 12, R(0));
        gm_set_u16(R(31) + 14, R(0));
        gm_set_u16(R(31) + 16, R(0));
        gm_set_u32(R(31) + 20, R(0));
        gm_set_u32(R(31) + 24, R(0));
        BL(0x80233E04u, hle_OSRestoreInterrupts);
        BL(0x80233E08u, hle_OSGetCurrentThread);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = CONSOLE_MUTEX;
            BL(0x80233E1Cu, OSUnlockMutex_801B2F40);
        }
    }
    R(3) = CONSOLE_MUTEX;
    BL(0x80233E28u, OSLockMutex_801B2E60);
    R(6) = gm_u32(CONSOLE_LIST);
    R(3) = gm_u16(R(31) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    R(4) = R(6);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
    } else {
        R(0) = gm_u16(R(6) + 8);
        cr_cmp_u(ctx, 0, R(0), R(3));
        if (!CR_BIT(ctx, 0)) {
            for (;;) {
                R(5) = gm_u32(R(4) + 40);
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(0) = gm_u16(R(5) + 8);
                cr_cmp_u(ctx, 0, R(0), R(3));
                if (CR_BIT(ctx, 0)) break;
                R(4) = R(5);
            }
        } else {
            R(4) = 0;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(4) + 40);
        gm_set_u32(R(31) + 40, R(0));
        gm_set_u32(R(4) + 40, R(31));
    } else {
        gm_set_u32(R(31) + 40, R(6));
        gm_set_u32(CONSOLE_LIST, R(31));
    }
    R(3) = CONSOLE_MUTEX;
    BL(0x80233EA4u, OSUnlockMutex_801B2F40);
    R(11) = R(1) + 32;
    R(3) = R(31);
}

/* 0x80233EC0 fn_80233EC0 - Console_Destroy(console) (by use): Console_Destroy's body; returns the console
   called by: fn_802D74C0, gm_egg_core.c */
static void console_destroy(GM_CTX) {
    I2_FN(0x80233EC0u);
    NV_R(31, R(3));
    BL(0x80233ED8u, hle_fn_80233C60);
    R(3) = R(31);
}

/* 0x80233EF0 fn_80233EF0 - Console_DoDraw (by use): the visible lines from the view position, each to the TextWriter in r4 (its Printf) or, without one, to the frame buffer at the console's position
   called by: fn_802340A0 */
static void console_draw_lines(GM_CTX) {
    I2_FN(0x80233EF0u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x80233F10u, hle_OSGetCurrentThread);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = CONSOLE_MUTEX;
        BL(0x80233F24u, OSLockMutex_801B2E60);
    }
    R(3) = gm_u32(R(27) + 20);
    NV_R(30, 0);
    R(0) = gm_u32(R(27) + 24);
    R(4) = R(0) - R(3);
    CR0(ctx, R(4));
    int go1 = 0;
    if (!CR_BIT(ctx, 0)) {
        R(3) = gm_u16(R(27) + 16);
        R(0) = gm_u16(R(27) + 12);
        R(3) = R(0) - R(3);
        CR0(ctx, R(3));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u16(R(27) + 6);
            R(3) = R(3) + R(0);
        }
        R(0) = gm_u16(R(27) + 14);
        R(3) = R(3) & 0xFFFFu;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) + 1;
            R(3) = R(0) & 0xFFFFu;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(3));
        if (!CR_BIT(ctx, 1)) go1 = 1;
    } else {
        R(4) = 0;
        go1 = 1;
    }
    if (go1) {
        R(0) = gm_u16(R(27) + 16);
        R(5) = gm_u16(R(27) + 6);
        R(0) = R(0) + R(4);
        NV_R(31, R(0) & 0xFFFFu);
        cr_cmp_u(ctx, 0, R(31), R(5));
        if (!CR_BIT(ctx, 0)) {
            R(0) = R(31) - R(5);
            NV_R(31, R(0) & 0xFFFFu);
        }
        R(3) = gm_u16(R(27) + 14);
        R(4) = gm_u16(R(27) + 12);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(4) + R(0);
        NV_R(29, R(0) & 0xFFFFu);
        cr_cmp_u(ctx, 0, R(29), R(5));
        if (CR_BIT(ctx, 2)) NV_R(29, 0);
        for (;;) {
            R(0) = R(31) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(0), R(29));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(3) = gm_u16(R(27) + 4);
            R(0) = R(31) & 0xFFFFu;
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            R(4) = gm_u32(R(27) + 0);
            R(3) = R(3) + 1;
            R(0) = (int32_t)R(3) * (int32_t)R(0);
            R(5) = R(4) + R(0);
            if (CR_BIT(ctx, 2)) {
                R(0) = R(30) & 0xFFFFu;
                R(7) = R(5);
                R(0) = (int32_t)R(0) * 10;
                R(4) = (uint32_t)(int16_t)gm_u16(R(27) + 30);
                R(3) = (uint32_t)(int16_t)gm_u16(R(27) + 28);
                R(5) = 0;
                R(6) = D_804299A0;
                R(4) = R(4) + R(0);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80234020u, hle_fn_80233480);
            } else {
                R(3) = R(28);
                R(4) = D_804299A0;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80233FF4u, hle_fn_8022EAF0);
            }
            NV_R(31, R(31) + 1);
            R(0) = gm_u16(R(27) + 6);
            R(3) = R(31) & 0xFFFFu;
            NV_R(30, R(30) + 1);
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(27) + 10);
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) break;
                NV_R(31, 0);
            }
            R(0) = gm_u16(R(27) + 32);
            R(3) = R(30) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 0)) break;
        }
    }
    BL(0x80234068u, hle_OSGetCurrentThread);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = CONSOLE_MUTEX;
        BL(0x8023407Cu, OSUnlockMutex_801B2F40);
    }
    R(11) = R(1) + 32;
}

/* 0x802340A0 fn_802340A0 - Console_DrawDirect(console) (by use): when DirectPrint is active and the console visible: its background erased, its lines drawn, the cache stored
   called by: fn_802348F0, fn_802D71F0, gm_egg_core.c */
static void console_draw_direct(GM_CTX) {
    I2_FN(0x802340A0u);
    NV_R(31, R(3));
    BL(0x802340B8u, hle_fn_80233260);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 34);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u16(R(31) + 4);
            R(0) = gm_u16(R(31) + 32);
            R(5) = (int32_t)R(3) * 6;
            R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 28);
            R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 30);
            R(3) = R(3) - 6;
            R(6) = (int32_t)R(0) * 10;
            R(4) = R(4) - 3;
            R(5) = R(5) + 12;
            R(6) = R(6) + 4;
            BL(0x802340F8u, hle_fn_80233290);
            R(3) = R(31);
            R(4) = 0;
            BL(0x80234104u, hle_fn_80233EF0);
            BL(0x80234108u, hle_fn_80233460);
        }
    }
}

/* 0x80234120 fn_80234120 - PrintToBuffer (by use): a string into the console's ring of lines - new lines, tabs to 4, wrapping at the width, the oldest line dropped when full - with interrupts off
   called by: fn_802344E0 */
static void console_print_string(GM_CTX) {
    I2_FN(0x80234120u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80234148u, OSDisableInterrupts_801B1140);
    R(5) = gm_u16(R(30) + 4);
    R(4) = 32;
    R(0) = gm_u16(R(30) + 12);
    R(10) = 0;
    R(5) = R(5) + 1;
    R(6) = gm_u32(R(30) + 0);
    R(7) = (int32_t)R(5) * (int32_t)R(0);
    R(0) = gm_u16(R(30) + 14);
    R(5) = 2;
    R(6) = R(6) + R(0);
    R(0) = 129;
    R(6) = R(7) + R(6);
    for (;;) {
        R(7) = gm_u8(R(31) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
        if (CR_BIT(ctx, 2)) {
            BL(0x802344B8u, hle_OSRestoreInterrupts);
            return;
        }
        GM_LOOP();
        R(7) = gm_u16(R(30) + 10);
        R(7) = R(7) & 0x2u;
        CR0(ctx, R(7));
        if (!CR_BIT(ctx, 2)) {
            R(8) = gm_u16(R(30) + 12);
            R(7) = gm_u16(R(30) + 6);
            cr_cmp_u(ctx, 0, R(8), R(7));
            if (CR_BIT(ctx, 2)) {
                BL(0x802344B8u, hle_OSRestoreInterrupts);
                return;
            }
        }
        int out3 = 0;
        int out4 = 0;
        for (;;) {
            R(9) = gm_u8(R(31) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            cr_cmp_s(ctx, 0, (int32_t)R(9), 10);
            R(7) = 0;
            if (CR_BIT(ctx, 2)) {
                out4 = 1;
                break;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(9), 9);
            if (!CR_BIT(ctx, 2)) {
                R(8) = R(9) - 129;
                R(9) = R(9) | ~R(0);
                R(8) = rotl32(R(8), 31) & 0x7FFFFFFFu;
                R(11) = gm_u16(R(30) + 14);
                R(9) = R(9) - R(8);
                R(8) = gm_u16(R(30) + 4);
                R(9) = rotl32(R(9), 1) & 0x1u;
                NV_R(29, R(6));
                NV_R(28, R(9) + 1);
                R(12) = R(31);
                R(9) = R(11) + R(28);
                cr_cmp_u(ctx, 0, R(9), R(8));
                if (!CR_BIT(ctx, 1)) {
                    R(8) = R(28) & 0xFFFFu;
                    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                    R(8) = R(11) + R(8);
                    gm_set_u16(R(30) + 14, R(8));
                    R(9) = R(28);
                    if (!CR_BIT(ctx, 2)) {
                        R(8) = rotl32(R(28), 29) & 0x1FFFFFFFu;
                        CR0(ctx, R(8));
                        ctx->ctr = R(8);
                        int go1 = 0;
                        if (CR_BIT(ctx, 2)) {
                            go1 = 1;
                        } else {
                            for (;;) {
                                R(8) = gm_u8(R(12) + 0);
                                gm_set_u8(R(29) + 0, R(8));
                                R(8) = gm_u8(R(12) + 1);
                                gm_set_u8(R(29) + 1, R(8));
                                R(8) = gm_u8(R(12) + 2);
                                gm_set_u8(R(29) + 2, R(8));
                                R(8) = gm_u8(R(12) + 3);
                                gm_set_u8(R(29) + 3, R(8));
                                R(8) = gm_u8(R(12) + 4);
                                gm_set_u8(R(29) + 4, R(8));
                                R(8) = gm_u8(R(12) + 5);
                                gm_set_u8(R(29) + 5, R(8));
                                R(8) = gm_u8(R(12) + 6);
                                gm_set_u8(R(29) + 6, R(8));
                                R(8) = gm_u8(R(12) + 7);
                                R(12) = R(12) + 8;
                                gm_set_u8(R(29) + 7, R(8));
                                NV_R(29, R(29) + 8);
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                            R(9) = R(28) & 0x7u;
                            CR0(ctx, R(9));
                            if (!CR_BIT(ctx, 2)) go1 = 1;
                        }
                        if (go1) {
                            ctx->ctr = R(9);
                            for (;;) {
                                R(8) = gm_u8(R(12) + 0);
                                R(12) = R(12) + 1;
                                gm_set_u8(R(29) + 0, R(8));
                                NV_R(29, R(29) + 1);
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                    }
                } else {
                    NV_R(28, 0);
                }
                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                if (CR_BIT(ctx, 2)) {
                    R(7) = 1;
                } else {
                    NV_R(31, R(31) + R(28));
                    R(6) = R(6) + R(28);
                }
            } else {
                R(8) = gm_u16(R(30) + 10);
                NV_R(31, R(31) + 1);
                R(8) = rotl32(R(8), 30) & 0x3u;
                { uint32_t s_ = R(8) & 63; R(8) = s_ > 31 ? 0 : R(5) << s_; }
                R(9) = R(8) - 1;
                for (;;) {
                    gm_set_u8(R(6) + 0, R(4));
                    R(6) = R(6) + 1;
                    R(11) = gm_u16(R(30) + 14);
                    R(8) = gm_u16(R(30) + 4);
                    R(11) = R(11) + 1;
                    gm_set_u16(R(30) + 14, R(11));
                    R(11) = R(11) & 0xFFFFu;
                    cr_cmp_u(ctx, 0, R(11), R(8));
                    if (!CR_BIT(ctx, 0)) break;
                    R(8) = R(11) &R(9);
                    CR0(ctx, R(8));
                    if (CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                }
            }
            R(8) = gm_u16(R(30) + 4);
            R(11) = gm_u16(R(30) + 14);
            cr_cmp_u(ctx, 0, R(11), R(8));
            if (!CR_BIT(ctx, 0)) R(7) = 1;
            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
            if (!CR_BIT(ctx, 2)) {
                out3 = 1;
                break;
            }
            R(7) = gm_u8(R(31) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
            if (!CR_BIT(ctx, 2)) continue;
            R(7) = gm_u16(R(30) + 12);
            R(8) = R(8) + 1;
            R(9) = gm_u32(R(30) + 0);
            R(8) = (int32_t)R(8) * (int32_t)R(7);
            R(7) = R(9) + R(11);
            gm_set_u8(R(8) + R(7), R(10));
        }
        if (out3) {
            R(7) = gm_u16(R(30) + 10);
            R(7) = R(7) & 0x1u;
            CR0(ctx, R(7));
            if (!CR_BIT(ctx, 2)) {
                int out5 = 0;
                for (;;) {
                    R(7) = gm_u8(R(31) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(7), 10);
                    if (CR_BIT(ctx, 2)) {
                        out5 = 1;
                        break;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                    if (CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                    NV_R(31, R(31) + 1);
                }
                if (out5) {
                    continue;
                }
                continue;
            }
            R(6) = gm_u8(R(31) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(6), 10);
            if (CR_BIT(ctx, 2)) NV_R(31, R(31) + 1);
            R(6) = gm_u16(R(30) + 12);
            R(7) = R(8) + 1;
            R(8) = gm_u32(R(30) + 0);
            R(7) = (int32_t)R(7) * (int32_t)R(6);
            R(6) = R(8) + R(11);
            gm_set_u8(R(7) + R(6), R(10));
            R(7) = gm_u16(R(30) + 12);
            R(6) = gm_u16(R(30) + 6);
            R(8) = R(7) + 1;
            gm_set_u16(R(30) + 14, R(10));
            R(7) = R(8) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(7), R(6));
            gm_set_u16(R(30) + 12, R(8));
            if (CR_BIT(ctx, 2)) {
                R(6) = gm_u16(R(30) + 10);
                R(6) = R(6) & 0x2u;
                CR0(ctx, R(6));
                if (CR_BIT(ctx, 2)) gm_set_u16(R(30) + 12, R(10));
            }
            R(7) = gm_u16(R(30) + 12);
            R(6) = gm_u16(R(30) + 16);
            cr_cmp_u(ctx, 0, R(7), R(6));
            if (CR_BIT(ctx, 2)) {
                R(8) = R(6) + 1;
                R(6) = gm_u16(R(30) + 6);
                R(7) = R(8) & 0xFFFFu;
                R(9) = gm_u32(R(30) + 20);
                cr_cmp_u(ctx, 0, R(7), R(6));
                gm_set_u16(R(30) + 16, R(8));
                R(6) = R(9) + 1;
                gm_set_u32(R(30) + 20, R(6));
                if (CR_BIT(ctx, 2)) gm_set_u16(R(30) + 16, R(10));
            }
            R(7) = gm_u16(R(30) + 4);
            R(6) = gm_u16(R(30) + 12);
            R(7) = R(7) + 1;
            R(8) = gm_u32(R(30) + 0);
            R(6) = (int32_t)R(7) * (int32_t)R(6);
            R(6) = R(8) + R(6);
            continue;
        }
        if (out4) {
            R(7) = gm_u16(R(30) + 4);
            NV_R(31, R(31) + 1);
            R(6) = gm_u16(R(30) + 12);
            R(7) = R(7) + 1;
            R(8) = gm_u32(R(30) + 0);
            R(7) = (int32_t)R(7) * (int32_t)R(6);
            R(6) = gm_u16(R(30) + 14);
            R(6) = R(8) + R(6);
            gm_set_u8(R(7) + R(6), R(10));
            R(7) = gm_u16(R(30) + 12);
            R(6) = gm_u16(R(30) + 6);
            R(8) = R(7) + 1;
            gm_set_u16(R(30) + 14, R(10));
            R(7) = R(8) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(7), R(6));
            gm_set_u16(R(30) + 12, R(8));
            if (CR_BIT(ctx, 2)) {
                R(6) = gm_u16(R(30) + 10);
                R(6) = R(6) & 0x2u;
                CR0(ctx, R(6));
                if (CR_BIT(ctx, 2)) gm_set_u16(R(30) + 12, R(10));
            }
            R(7) = gm_u16(R(30) + 12);
            R(6) = gm_u16(R(30) + 16);
            cr_cmp_u(ctx, 0, R(7), R(6));
            if (CR_BIT(ctx, 2)) {
                R(8) = R(6) + 1;
                R(6) = gm_u16(R(30) + 6);
                R(7) = R(8) & 0xFFFFu;
                R(9) = gm_u32(R(30) + 20);
                cr_cmp_u(ctx, 0, R(7), R(6));
                gm_set_u16(R(30) + 16, R(8));
                R(6) = R(9) + 1;
                gm_set_u32(R(30) + 20, R(6));
                if (CR_BIT(ctx, 2)) gm_set_u16(R(30) + 16, R(10));
            }
            R(7) = gm_u16(R(30) + 4);
            R(6) = gm_u16(R(30) + 12);
            R(7) = R(7) + 1;
            R(8) = gm_u32(R(30) + 0);
            R(6) = (int32_t)R(7) * (int32_t)R(6);
            R(6) = R(8) + R(6);
            continue;
        }
    }
}

/* 0x802344E0 fn_802344E0 - Console_VFPrintf(output, console, format, va_list) (by use): vsnprintf into the 1 KB buffer under the console mutex; bit 2 to OSReport, bit 1 into the console
   called by: Exception_Printf___Q24nw4r2dbFPCce */
static void console_vprintf(GM_CTX) {
    I2_FN(0x802344E0u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    BL(0x80234508u, hle_OSGetCurrentThread);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = CONSOLE_MUTEX;
        R(0) = gm_u32(CONSOLE_MUTEX_THREAD);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    } else {
        R(3) = CONSOLE_MUTEX;
        BL(0x8023451Cu, OSLockMutex_801B2E60);
        R(0) = 1;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x803E0000u);
        R(5) = R(29);
        R(6) = R(30);
        R(4) = 1024;
        R(3) = CONSOLE_BUF;
        BL(0x80234558u, vsnprintf_802E15DC);
        R(0) = R(27) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = CONSOLE_BUF;
            R(3) = D_804299A4;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80234570u, hle_OSReport);
        }
        R(0) = R(27) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(4) = CONSOLE_BUF;
            BL(0x80234588u, hle_fn_80234120);
        }
        BL(0x8023458Cu, hle_OSGetCurrentThread);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = CONSOLE_MUTEX;
            BL(0x802345A0u, OSUnlockMutex_801B2F40);
        }
    }
    R(11) = R(1) + 32;
}

/* 0x802345C0 fn_802345C0 - Console_GetTotalLines(console) (by use): the lines printed so far, with interrupts off
   called by: fn_802348F0, fn_802D71F0, gm_egg_core.c */
static void console_total_lines(GM_CTX) {
    I2_FN(0x802345C0u);
    NV_R(31, R(3));
    BL(0x802345D8u, OSDisableInterrupts_801B1140);
    R(4) = gm_u16(R(31) + 16);
    R(0) = gm_u16(R(31) + 12);
    R(4) = R(0) - R(4);
    CR0(ctx, R(4));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u16(R(31) + 6);
        R(4) = R(4) + R(0);
    }
    R(0) = gm_u16(R(31) + 14);
    R(4) = R(4) & 0xFFFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) + 1;
        R(4) = R(0) & 0xFFFFu;
    }
    R(0) = gm_u32(R(31) + 20);
    NV_R(31, R(0) + R(4));
    BL(0x80234614u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}


/* ================================================================== the exception: its thread, Exception_Printf_ and the report of a context */

/* 0x80234630 fn_80234630 - Exception_Init (by use): the exception record cleared, its thread (16 KB stack, priority 0) created and resumed, its message queue, the error handler on errors 2, 3, 5 and 15, none on 16; display info 33
   called by: create__Q23EGG9ExceptionFUsUsUsPQ23EGG4Heapi, gm_nw4r_g3d.c */
static void exception_init(GM_CTX) {
    I2_FN(0x80234630u);
    R(4) = 0;
    R(5) = 864;
    NV_R(30, 0x803E0000u);
    R(3) = NW4R_DB_SEXCEPTION;
    BL(0x80234658u, memset_800046B4);
    NV_R(31, NW4R_DB_SEXCEPTION);
    NV_R(30, 0);
    R(0) = 33;
    R(5) = EXC_STACK;
    R(6) = MAP_DVD_BUF;
    gm_set_u32(R(31) + 840, R(30));
    R(3) = R(31);
    R(4) = EXC_THREAD_FN;
    gm_set_u32(R(31) + 832, R(30));
    R(5) = 0;
    R(7) = 16384;
    R(8) = 0;
    gm_set_u16(R(31) + 856, R(0));
    R(9) = 1;
    gm_set_u32(R(31) + 824, R(30));
    gm_set_u32(R(31) + 836, R(30));
    BL(0x802346A4u, OSCreateThread_801B5130);
    R(3) = R(31) + 792;
    R(4) = EXC_MESSAGES;
    R(5) = 1;
    BL(0x802346B4u, OSInitMessageQueue_801B2390);
    R(3) = R(31);
    BL(0x802346BCu, OSResumeThread_801B5860);
    NV_R(31, 0x80230000u);
    R(3) = 2;
    R(4) = EXC_ERROR_HANDLER_FN;
    BL(0x802346CCu, OSSetErrorHandler_801AD610);
    R(4) = EXC_ERROR_HANDLER_FN;
    R(3) = 3;
    BL(0x802346D8u, OSSetErrorHandler_801AD610);
    R(4) = EXC_ERROR_HANDLER_FN;
    R(3) = 5;
    BL(0x802346E4u, OSSetErrorHandler_801AD610);
    R(4) = EXC_ERROR_HANDLER_FN;
    R(3) = 15;
    BL(0x802346F0u, OSSetErrorHandler_801AD610);
    gm_set_u32(D_80429508, R(30));
    R(3) = 16;
    R(4) = 0;
    BL(0x80234700u, OSSetErrorHandler_801AD610);
}

/* 0x80234860 fn_80234860 - the exception thread (by use): MSR bits 0x901 off, waits for a message (an error), then interrupts off, the screen prepared and the exception screen (0x802348F0); never returns
   called by: fn_80234630 */
static void exception_thread(GM_CTX) {
    I2_FN(0x80234860u);
    BL(0x80234874u, PPCMfmsr_801A9B20);
    R(0) = 0 - 2305;
    R(3) = R(3) &R(0);
    BL(0x80234880u, PPCMtmsr_801A9B30);
    R(4) = R(1) + 8;
    NV_R(31, NW4R_DB_SEXCEPTION);
    R(5) = 1;
    R(3) = NW4R_DB_SEXCEPTION_318;
    BL(0x80234898u, OSReceiveMessage_801B24C0);
    BL(0x8023489Cu, OSDisableInterrupts_801B1140);
    R(3) = 0;
    BL(0x802348A4u, fn_801BC3E0);
    R(3) = 0;
    BL(0x802348ACu, fn_801BC430);
    R(0) = gm_u32(NW4R_DB_SEXCEPTION_340);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        BL(0x802348C0u, fn_801BDE50);
        BL(0x802348C4u, fn_801BDCB0);
    }
    R(3) = gm_u32(R(1) + 8);
    BL(0x802348CCu, fn_802348F0);
    R(3) = 0;
}

/* 0x80234A80 Exception_Printf___Q24nw4r2dbFPCce - Exception_Printf_(format, ...): to vprintf (the log), and with an exception console to it (DirectPrint on the frame buffer VI shows)
   called by: fn_80234B60, fn_80234F40, fn_80235180, fn_802352A0 */
static void exception_printf(GM_CTX) {
    I2_FN(0x80234A80u);
    NV_R(26, R(3));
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
    gm_set_u32(R(1) + 8, R(3));
    NV_R(28, NW4R_DB_SEXCEPTION);
    NV_R(30, R(1) + 168);
    NV_R(31, R(1) + 8);
    NV_R(29, 0x1000000u);
    gm_set_u32(R(1) + 12, R(4));
    R(4) = R(1) + 116;
    NV_R(27, gm_u32(NW4R_DB_SEXCEPTION_344));
    R(3) = R(26);
    gm_set_u32(R(1) + 16, R(5));
    gm_set_u32(R(1) + 20, R(6));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(10));
    gm_set_u32(R(1) + 116, R(29));
    gm_set_u32(R(1) + 120, R(30));
    gm_set_u32(R(1) + 124, R(31));
    BL(0x80234B0Cu, hle_vprintf);
    R(0) = gm_u32(NW4R_DB_SEXCEPTION_340);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80234B1Cu, fn_801BDE40);
        R(4) = gm_u16(R(27) + 4);
        R(5) = gm_u16(R(27) + 8);
        BL(0x80234B28u, hle_fn_80233420);
        gm_set_u32(R(1) + 104, R(29));
        R(6) = R(1) + 104;
        R(4) = gm_u32(NW4R_DB_SEXCEPTION_340);
        R(5) = R(26);
        gm_set_u32(R(1) + 108, R(30));
        R(3) = 1;
        gm_set_u32(R(1) + 112, R(31));
        BL(0x80234B48u, hle_fn_802344E0);
    }
    R(11) = R(1) + 160;
}

/* 0x80234B60 fn_80234B60 - PrintContext_(error, context, dsisr, dar) (by use): the sections the display info asks for - the error, the GPRs, the PC and its symbol, the GPRs that look like addresses, the FPRs, the back chain from the error's stack pointer (up to 16 frames)
   called by: fn_802348F0 */
static void exception_print_context(GM_CTX) {
    I2_FN(0x80234B60u);
    cr_cmp_u(ctx, 0, R(3), 0x11u);
    NV_R(28, R(3));
    NV_R(30, R(4));
    NV_R(27, R(5));
    NV_R(26, R(6));
    NV_R(31, D_8034CF68);
    if (!CR_BIT(ctx, 0)) {
        R(3) = D_8034D018_88;
        R(4) = NW4R_DB_SEXCEPTION;
        R(4) = gm_u32(NW4R_DB_SEXCEPTION_338);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234BC8u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    } else {
        R(3) = D_8034D018_50;
        R(4) = NW4R_DB_SEXCEPTION;
        R(4) = gm_u32(NW4R_DB_SEXCEPTION_338);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234BACu, hle_Exception_Printf___Q24nw4r2dbFPCce);
    }
    R(3) = NW4R_DB_SEXCEPTION;
    R(0) = gm_u16(NW4R_DB_SEXCEPTION_358);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_8034D018_B8;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234BE8u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        R(3) = R(28);
        R(4) = R(30);
        R(5) = R(27);
        R(6) = R(26);
        BL(0x80234BFCu, hle_fn_80234F40);
    }
    R(3) = NW4R_DB_SEXCEPTION;
    R(0) = gm_u16(NW4R_DB_SEXCEPTION_358);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_8034D018_C8;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234C1Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
        R(3) = D_8034D018_E4;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234C28u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        NV_R(26, R(30));
        NV_R(28, 0);
        for (;;) {
            R(5) = gm_u32(R(26) + 0);
            R(4) = R(28);
            R(7) = gm_u32(R(26) + 44);
            R(3) = D_8034D018_10C;
            R(9) = gm_u32(R(26) + 88);
            R(6) = R(28) + 11;
            R(8) = R(28) + 22;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80234C54u, hle_Exception_Printf___Q24nw4r2dbFPCce);
            NV_R(28, R(28) + 1);
            NV_R(26, R(26) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 10);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(5) = gm_u32(R(30) + 40);
        R(3) = D_8034D018_134;
        R(7) = gm_u32(R(30) + 84);
        R(4) = 10;
        R(6) = 21;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234C80u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    }
    R(3) = NW4R_DB_SEXCEPTION;
    R(0) = gm_u16(NW4R_DB_SEXCEPTION_358);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_8034D018_150;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234CA0u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        R(3) = D_8034D018_170;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234CACu, hle_Exception_Printf___Q24nw4r2dbFPCce);
        NV_R(27, gm_u32(R(30) + 408));
        NV_R(28, 0x80000000u);
        cr_cmp_u(ctx, 0, R(27), R(28));
        if (!CR_BIT(ctx, 0)) {
            NV_R(29, 0x83000000u);
            R(0) = R(29) - 1;
            cr_cmp_u(ctx, 0, R(27), R(0));
            if (!CR_BIT(ctx, 1)) {
                R(4) = R(27);
                R(3) = D_8034D018_19C;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80234CDCu, hle_Exception_Printf___Q24nw4r2dbFPCce);
                BL(0x80234CE0u, hle_fn_80235800);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(27), R(28));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = 0;
                    } else {
                        R(0) = R(29) - 1;
                        cr_cmp_u(ctx, 0, R(27), R(0));
                        if (!CR_BIT(ctx, 1)) {
                            R(3) = R(27);
                            R(4) = R(1) + 268;
                            R(5) = 260;
                            BL(0x80234D1Cu, hle_fn_80235EB0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 0;
                            } else {
                                R(4) = R(1) + 268;
                                R(3) = D_804299C0;
                                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                                BL(0x80234D34u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                                R(0) = 1;
                            }
                        } else {
                            R(0) = 0;
                        }
                    }
                } else {
                    R(0) = 0;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = D_8034D018_1AC;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x80234D54u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                }
            }
        }
    }
    R(3) = NW4R_DB_SEXCEPTION;
    R(0) = gm_u16(NW4R_DB_SEXCEPTION_358);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_8034D018_1C0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234D74u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        R(3) = R(30);
        BL(0x80234D7Cu, hle_fn_80235180);
    }
    NV_R(29, NW4R_DB_SEXCEPTION);
    R(0) = gm_u16(NW4R_DB_SEXCEPTION_358);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_8034D018_1E0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234D9Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
        R(3) = R(30);
        BL(0x80234DA4u, hle_fn_802352A0);
        R(4) = gm_u32(NW4R_DB_SEXCEPTION_350);
        R(3) = D_8034D018_1FC;
        R(5) = gm_u32(NW4R_DB_SEXCEPTION_354);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234DB8u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    }
    NV_R(29, NW4R_DB_SEXCEPTION);
    R(0) = gm_u16(NW4R_DB_SEXCEPTION_358);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = D_8034D018_218;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234DD8u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        NV_R(28, gm_u32(NW4R_DB_SEXCEPTION_33C));
        R(3) = D_8034D018_238;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234DE8u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        R(3) = D_8034D018_260;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234DF4u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        NV_R(26, 0);
        NV_R(29, 0x80000000u);
        NV_R(30, 0x83000000u);
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
            } else {
                R(0) = R(28) + 0x10000u;
                cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(28) & 0x30000000u;
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(3) + 0xF0000000u;
                        cr_cmp_u(ctx, 0, R(0), 0x0u);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 0;
                        } else {
                            BL(0x80234E4Cu, hle_OSGetPhysicalMem2Size);
                            R(0) = R(28) & 0xFFFFFFFu;
                            cr_cmp_u(ctx, 0, R(0), R(3));
                            if (CR_BIT(ctx, 0)) {
                                R(0) = 1;
                            } else {
                                R(0) = 0;
                            }
                        }
                    } else {
                        BL(0x80234E28u, fn_801B25A0);
                        R(0) = R(28) & 0xFFFFFFFu;
                        cr_cmp_u(ctx, 0, R(0), R(3));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = 1;
                        } else {
                            R(0) = 0;
                        }
                    }
                } else {
                    R(0) = 0;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_298;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80234F24u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                R(11) = R(1) + 560;
                return;
            }
            R(5) = gm_u32(R(28) + 0);
            R(4) = R(28);
            R(6) = gm_u32(R(28) + 4);
            R(3) = D_8034D018_280;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80234E8Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            NV_R(27, gm_u32(R(28) + 4));
            BL(0x80234E94u, hle_fn_80235800);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(27), R(29));
                if (CR_BIT(ctx, 0)) {
                    R(0) = 0;
                } else {
                    R(0) = R(30) - 1;
                    cr_cmp_u(ctx, 0, R(27), R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = R(27);
                        R(4) = R(1) + 8;
                        R(5) = 260;
                        BL(0x80234ED0u, hle_fn_80235EB0);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 0;
                        } else {
                            R(4) = R(1) + 8;
                            R(3) = D_804299C0;
                            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                            BL(0x80234EE8u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                            R(0) = 1;
                        }
                    } else {
                        R(0) = 0;
                    }
                }
            } else {
                R(0) = 0;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = D_804299C4;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80234F08u, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
            NV_R(26, R(26) + 1);
            NV_R(28, gm_u32(R(28) + 0));
            cr_cmp_u(ctx, 0, R(26), 0x10u);
            if (!CR_BIT(ctx, 0)) {
                R(3) = D_8034D018_298;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80234F24u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                R(11) = R(1) + 560;
                return;
            }
            GM_LOOP();
        }
    }
    R(3) = D_8034D018_298;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80234F24u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    R(11) = R(1) + 560;
}

/* 0x80234F40 fn_80234F40 - ShowMainInfo_ (by use): the error's name, the FP exception bits of the FPSCR for an FP error, SRR0 / SRR1 / DSISR / DAR
   called by: fn_80234B60 */
static void exception_show_main_info(GM_CTX) {
    I2_FN(0x80234F40u);
    cr_cmp_u(ctx, 0, R(3), 0x11u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(31, D_8034CF68);
    if (!CR_BIT(ctx, 0)) {
        R(3) = D_8034D018_2DC;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234F9Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
    } else {
        R(0) = rotl32(R(26), 2) & 0x3FFFCu;
        R(3) = D_8034D018_C;
        R(5) = gm_u32(R(3) + R(0));
        R(3) = D_8034D018_2BC;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80234F8Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
    }
    cr_cmp_u(ctx, 0, R(26), 0x10u);
    if (CR_BIT(ctx, 2)) {
        NV_R(26, NW4R_DB_SEXCEPTION);
        NV_R(30, gm_u32(NW4R_DB_SEXCEPTION_354));
        R(0) = rotl32(R(30), 22) & 0x3E000000u;
        R(0) = R(0) | 0x1F80000u;
        R(0) = R(0) | 0x700u;
        NV_R(30, R(30) &R(0));
        R(0) = R(30) & 0x20000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = D_8034D018_2EC;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80234FD4u, hle_Exception_Printf___Q24nw4r2dbFPCce);
            R(0) = gm_u32(NW4R_DB_SEXCEPTION_354);
            R(0) = R(0) & 0x1000000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = D_804299C8;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80234FECu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
            R(3) = NW4R_DB_SEXCEPTION;
            R(0) = gm_u32(NW4R_DB_SEXCEPTION_354);
            R(0) = R(0) & 0x800000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_308;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x8023500Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
            R(3) = NW4R_DB_SEXCEPTION;
            R(0) = gm_u32(NW4R_DB_SEXCEPTION_354);
            R(0) = R(0) & 0x400000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_320;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x8023502Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
            R(3) = NW4R_DB_SEXCEPTION;
            R(0) = gm_u32(NW4R_DB_SEXCEPTION_354);
            R(0) = R(0) & 0x200000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = D_804299D0;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x8023504Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
            R(3) = NW4R_DB_SEXCEPTION;
            R(0) = gm_u32(NW4R_DB_SEXCEPTION_354);
            R(0) = R(0) & 0x100000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_338;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x8023506Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
            R(3) = NW4R_DB_SEXCEPTION;
            R(0) = gm_u32(NW4R_DB_SEXCEPTION_354);
            R(0) = R(0) & 0x80000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_348;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x8023508Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
            R(3) = NW4R_DB_SEXCEPTION;
            R(0) = gm_u32(NW4R_DB_SEXCEPTION_354);
            R(0) = R(0) & 0x400u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_35C;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x802350ACu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
            R(3) = NW4R_DB_SEXCEPTION;
            R(0) = gm_u32(NW4R_DB_SEXCEPTION_354);
            R(0) = R(0) & 0x200u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_370;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x802350CCu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
            R(3) = NW4R_DB_SEXCEPTION;
            R(0) = gm_u32(NW4R_DB_SEXCEPTION_354);
            R(0) = R(0) & 0x100u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_388;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x802350ECu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
        }
        R(0) = R(30) & 0x10000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = D_8034D018_3A8;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80235100u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        }
        R(0) = R(30) & 0x8000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = D_8034D018_3B8;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80235114u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        }
        R(0) = R(30) & 0x4000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = D_8034D018_3CC;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80235128u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        }
        R(0) = R(30) & 0x2000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = D_8034D018_3E4;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x8023513Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
        }
    }
    R(4) = gm_u32(R(27) + 408);
    R(3) = D_8034D018_3FC;
    R(5) = gm_u32(R(27) + 412);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80235150u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    R(4) = R(28);
    R(5) = R(29);
    R(3) = D_8034D018_418;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80235164u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    R(11) = R(1) + 32;
}

/* 0x80235180 fn_80235180 - ShowGPRMap_ (by use): each of r0-r30 that holds an address in the main program's range (0x80000000-0x82FFFFFF), with its symbol when a map file knows it
   called by: fn_80234B60 */
static void exception_show_gpr_map(GM_CTX) {
    I2_FN(0x80235180u);
    NV_R(25, R(3));
    NV_R(29, D_8034CF68);
    NV_R(28, 0);
    R(3) = D_8034D018_434;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x802351B0u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    NV_R(27, 0);
    NV_R(30, 0x80000000u);
    NV_R(31, 0x83000000u);
    for (;;) {
        NV_R(26, gm_u32(R(25) + 0));
        cr_cmp_u(ctx, 0, R(26), R(30));
        if (!CR_BIT(ctx, 0)) {
            R(0) = R(31) - 1;
            cr_cmp_u(ctx, 0, R(26), R(0));
            if (!CR_BIT(ctx, 1)) {
                R(4) = R(27);
                R(5) = R(26);
                R(3) = D_8034D018_460;
                NV_R(28, 1);
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x802351ECu, hle_Exception_Printf___Q24nw4r2dbFPCce);
                BL(0x802351F0u, hle_fn_80235800);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(26), R(30));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = 0;
                    } else {
                        R(0) = R(31) - 1;
                        cr_cmp_u(ctx, 0, R(26), R(0));
                        if (!CR_BIT(ctx, 1)) {
                            R(3) = R(26);
                            R(4) = R(1) + 8;
                            R(5) = 260;
                            BL(0x8023522Cu, hle_fn_80235EB0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 0;
                            } else {
                                R(4) = R(1) + 8;
                                R(3) = D_804299C0;
                                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                                BL(0x80235244u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                                R(0) = 1;
                            }
                        } else {
                            R(0) = 0;
                        }
                    }
                } else {
                    R(0) = 0;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = D_8034D018_1AC;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x80235264u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                }
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(25, R(25) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 31);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = D_8034D018_470;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80235288u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    }
    R(11) = R(1) + 304;
}

/* 0x802352A0 fn_802352A0 - ShowFloat_ (by use): the 32 FPRs as floats (inf / nan / their bits for the special ones), with the FPSCR
   called by: fn_80234B60 */
static void exception_show_float(GM_CTX) {
    I2_FN(0x802352A0u);
    NV_R(31, D_8034CF68);
    NV_R(28, R(3));
    R(3) = D_8034D018_498;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x802352E4u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    LFS(30, D_0);
    NV_R(30, R(28));
    NV_R(29, 0);
    for (;;) {
        { uint32_t ea_ = (uint32_t)(R(30) + 144); ctx->f[0].u = ld64(base, ea_); }
        F(31) = frsp(F(0));
        STFS(R(1) + 24, 31);
        FMR(1, 31);
        BL(0x80235304u, fn_802DF3B4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            FMR(1, 31);
            BL(0x80235328u, fn_802DF3B4);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (!CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(30), F(31));
                if (!CR_BIT(ctx, 2)) {
                    FMR(1, 31);
                    R(4) = R(29);
                    R(3) = D_8034D018_510;
                    CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x80235394u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                } else {
                    R(4) = R(29);
                    R(3) = D_8034D018_4FC;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x8023537Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
                }
            } else {
                R(0) = gm_u8(R(1) + 24);
                R(0) = R(0) & 0x80u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(4) = R(29);
                    R(3) = D_8034D018_4E8;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x80235360u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                } else {
                    R(4) = R(29);
                    R(3) = D_8034D018_4D4;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x8023534Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
                }
            }
        } else {
            R(4) = R(29);
            R(3) = D_8034D018_4C0;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x8023531Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
        }
        R(3) = D_804299D8;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x802353A0u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        { uint32_t ea_ = (uint32_t)(R(30) + 232); ctx->f[0].u = ld64(base, ea_); }
        F(31) = frsp(F(0));
        STFS(R(1) + 20, 31);
        FMR(1, 31);
        BL(0x802353B4u, fn_802DF3B4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            FMR(1, 31);
            BL(0x802353D8u, fn_802DF3B4);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (!CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(30), F(31));
                if (!CR_BIT(ctx, 2)) {
                    FMR(1, 31);
                    R(3) = D_8034D018_510;
                    R(4) = R(29) + 11;
                    CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x80235444u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                } else {
                    R(3) = D_8034D018_4FC;
                    R(4) = R(29) + 11;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x8023542Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
                }
            } else {
                R(0) = gm_u8(R(1) + 20);
                R(0) = R(0) & 0x80u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = D_8034D018_4E8;
                    R(4) = R(29) + 11;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x80235410u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                } else {
                    R(3) = D_8034D018_4D4;
                    R(4) = R(29) + 11;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x802353FCu, hle_Exception_Printf___Q24nw4r2dbFPCce);
                }
            }
        } else {
            R(3) = D_8034D018_4C0;
            R(4) = R(29) + 11;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x802353CCu, hle_Exception_Printf___Q24nw4r2dbFPCce);
        }
        R(3) = D_804299D8;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80235450u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        { uint32_t ea_ = (uint32_t)(R(30) + 320); ctx->f[0].u = ld64(base, ea_); }
        F(31) = frsp(F(0));
        STFS(R(1) + 16, 31);
        FMR(1, 31);
        BL(0x80235464u, fn_802DF3B4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            FMR(1, 31);
            BL(0x80235488u, fn_802DF3B4);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (!CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(30), F(31));
                if (!CR_BIT(ctx, 2)) {
                    FMR(1, 31);
                    R(3) = D_8034D018_510;
                    R(4) = R(29) + 22;
                    CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x802354F4u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                } else {
                    R(3) = D_8034D018_4FC;
                    R(4) = R(29) + 22;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x802354DCu, hle_Exception_Printf___Q24nw4r2dbFPCce);
                }
            } else {
                R(0) = gm_u8(R(1) + 16);
                R(0) = R(0) & 0x80u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = D_8034D018_4E8;
                    R(4) = R(29) + 22;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x802354C0u, hle_Exception_Printf___Q24nw4r2dbFPCce);
                } else {
                    R(3) = D_8034D018_4D4;
                    R(4) = R(29) + 22;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x802354ACu, hle_Exception_Printf___Q24nw4r2dbFPCce);
                }
            }
        } else {
            R(3) = D_8034D018_4C0;
            R(4) = R(29) + 22;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x8023547Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
        }
        R(3) = D_804299C4;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80235500u, hle_Exception_Printf___Q24nw4r2dbFPCce);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 10);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)(R(28) + 224); ctx->f[0].u = ld64(base, ea_); }
    F(31) = frsp(F(0));
    STFS(R(1) + 12, 31);
    FMR(1, 31);
    BL(0x80235524u, fn_802DF3B4);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (!CR_BIT(ctx, 2)) {
        FMR(1, 31);
        BL(0x80235548u, fn_802DF3B4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, D_0);
            cr_fcmp(ctx, 0, F(0), F(31));
            if (!CR_BIT(ctx, 2)) {
                FMR(1, 31);
                R(3) = D_8034D018_510;
                R(4) = 10;
                CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x802355B8u, hle_Exception_Printf___Q24nw4r2dbFPCce);
            } else {
                R(3) = D_8034D018_4FC;
                R(4) = 10;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x802355A0u, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
        } else {
            R(0) = gm_u8(R(1) + 12);
            R(0) = R(0) & 0x80u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_4E8;
                R(4) = 10;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80235580u, hle_Exception_Printf___Q24nw4r2dbFPCce);
            } else {
                R(3) = D_8034D018_4D4;
                R(4) = 10;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x8023556Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
        }
    } else {
        R(3) = D_8034D018_4C0;
        R(4) = 10;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8023553Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
    }
    R(3) = D_804299D8;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x802355C4u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    { uint32_t ea_ = (uint32_t)(R(28) + 312); ctx->f[0].u = ld64(base, ea_); }
    F(31) = frsp(F(0));
    STFS(R(1) + 8, 31);
    FMR(1, 31);
    BL(0x802355D8u, fn_802DF3B4);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (!CR_BIT(ctx, 2)) {
        FMR(1, 31);
        BL(0x802355FCu, fn_802DF3B4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, D_0);
            cr_fcmp(ctx, 0, F(0), F(31));
            if (!CR_BIT(ctx, 2)) {
                FMR(1, 31);
                R(3) = D_8034D018_510;
                R(4) = 21;
                CR_SETBIT(ctx, 6, !(CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x8023566Cu, hle_Exception_Printf___Q24nw4r2dbFPCce);
            } else {
                R(3) = D_8034D018_4FC;
                R(4) = 21;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80235654u, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
        } else {
            R(0) = gm_u8(R(1) + 8);
            R(0) = R(0) & 0x80u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = D_8034D018_4E8;
                R(4) = 21;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80235634u, hle_Exception_Printf___Q24nw4r2dbFPCce);
            } else {
                R(3) = D_8034D018_4D4;
                R(4) = 21;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80235620u, hle_Exception_Printf___Q24nw4r2dbFPCce);
            }
        }
    } else {
        R(3) = D_8034D018_4C0;
        R(4) = 21;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x802355F0u, hle_Exception_Printf___Q24nw4r2dbFPCce);
    }
    R(3) = D_804299C4;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80235678u, hle_Exception_Printf___Q24nw4r2dbFPCce);
}


/* ================================================================== the map files: symbols for addresses, from a map text in memory or on the disc */

/* 0x802357A0 MapFile_Unregist__Q24nw4r2dbFPQ34nw4r2db7MapFile - MapFile_Unregist(map): out of the map file list r13-18940
   called by: fn_801609D0 */
static void mapfile_unregist(GM_CTX) {
    R(4) = gm_u32(MAP_LIST);
    cr_cmp_u(ctx, 0, R(3), R(4));
    if (!CR_BIT(ctx, 2)) {
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 2)) return;
            GM_LOOP();
            R(0) = gm_u32(R(4) + 12);
            cr_cmp_u(ctx, 0, R(0), R(3));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 12);
                gm_set_u32(R(4) + 12, R(0));
                return;
            }
            R(4) = R(0);
        }
    } else {
        R(0) = gm_u32(R(4) + 12);
        gm_set_u32(MAP_LIST, R(0));
    }
}

/* 0x802357F0 fn_802357F0 - MapFile_UnregistAll (by use): the map file list emptied
   called by: fn_802D74C0, gm_egg_core.c */
static void mapfile_unregist_all(GM_CTX) {
    R(0) = 0;
    gm_set_u32(MAP_LIST, R(0));
}

/* 0x80235800 fn_80235800 - MapFile_Exists (by use): whether a map file is registered
   called by: fn_80234B60, fn_80235180 */
static void mapfile_exists(GM_CTX) {
    R(3) = gm_u32(MAP_LIST);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80235820 fn_80235820 - GetCharOnMem_ (by use): the byte at r3 (a map file in memory)
   called by: fn_80235DC0 */
static void mapfile_getc_mem(GM_CTX) {
    R(3) = gm_u8(R(3) + 0);
}

/* 0x80235940 fn_80235940 - SearchParam_(line, n, delimiter) (by use): the start of the n-th field of the line (runs of the delimiter between fields); 0 at the end of the line
   called by: fn_80235AE0 */
static void mapfile_search_param(GM_CTX) {
    I2_FN(0x80235940u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, 0);
    NV_R(30, R(3));
    NV_R(29, R(5));
    NV_R(28, R(4));
    if (!CR_BIT(ctx, 2)) {
        for (;;) {
            R(12) = gm_u32(MAP_GETCHAR);
            R(3) = R(30);
            ctx->ctr = R(12);
            { ctx->lr = 0x8023598Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), R(29));
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                    NV_R(28, R(28) - 1);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(30);
                        return;
                    }
                    NV_R(31, 1);
                }
            } else {
                cr_cmp_u(ctx, 0, R(0), R(29));
                if (CR_BIT(ctx, 2)) NV_R(31, 0);
            }
            NV_R(30, R(30) + 1);
            GM_LOOP();
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80235A10 fn_80235A10 - XStrToU32_ (by use): a hexadecimal number (0 when it would overflow)
   called by: fn_80235AE0 */
static void mapfile_xstr_to_u32(GM_CTX) {
    I2_FN(0x80235A10u);
    NV_R(31, 0x10000000u);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(12) = gm_u32(MAP_GETCHAR);
        R(3) = R(29);
        ctx->ctr = R(12);
        { ctx->lr = 0x80235A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3) & 0xFFu;
        cr_cmp_s(ctx, 0, (int32_t)R(4), 48);
        int go1 = 0;
        if (CR_BIT(ctx, 0)) {
            go1 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 57);
            if (CR_BIT(ctx, 1)) {
                go1 = 1;
            } else {
                R(3) = R(4) - 48;
            }
        }
        if (go1) {
            R(4) = R(3) & 0xFFu;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 97);
            int go2 = 0;
            if (CR_BIT(ctx, 0)) {
                go2 = 1;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 122);
                if (CR_BIT(ctx, 1)) {
                    go2 = 1;
                } else {
                    R(3) = R(4) - 87;
                }
            }
            if (go2) {
                R(3) = R(3) & 0xFFu;
                cr_cmp_s(ctx, 0, (int32_t)R(3), 65);
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(30);
                    return;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 90);
                if (CR_BIT(ctx, 1)) {
                    R(3) = R(30);
                    return;
                }
                R(3) = R(3) - 55;
            }
        }
        cr_cmp_u(ctx, 0, R(30), R(31));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0;
            return;
        }
        R(0) = rotl32(R(30), 4) & 0xFFFFFFF0u;
        NV_R(29, R(29) + 1);
        NV_R(30, R(3) + R(0));
        GM_LOOP();
    }
}

/* (QuerySymbolToSingleMapFile_'s line skipper: from r25, past n new lines (r24 counts them down) - r25 the
   character after the n-th, or 0 when the text ends first; ra: the call's return address) */
static void mapfile_skip_lines(GM_CTX, uint32_t n, uint32_t ra) {
    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
    NV_R(24, n);
    if (CR_BIT(ctx, 2)) {
        NV_R(25, 0);
        return;
    }
    for (;;) {
        R(12) = gm_u32(MAP_GETCHAR);
        R(3) = R(25);
        ctx->ctr = R(12);
        ctx->lr = ra; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {                   /* (the end of the text) */
            NV_R(25, 0);
            return;
        }
        GM_LOOP();
        R(0) = R(3) & 0xFFu;
        cr_cmp_s(ctx, 0, (int32_t)R(0), CH_NL);
        if (CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(24); NV_R(24, a_ - 1); ctx->xer_ca = R(24) < a_; }   /* (addic. r24, r24, -1) */
            CR0(ctx, R(24));
            if (!CR_BIT(ctx, 1)) {
                NV_R(25, R(25) + 1);
                return;
            }
        }
        NV_R(25, R(25) + 1);
    }
}
/* (QuerySymbolToSingleMapFile_: whether the address is outside the module's section r31 - its offset into
   r29 -; 0 without a module) */
static int mapfile_outside_section(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) return 0;
    NV_R(29, gm_u32(R(31) + 0));
    cr_cmp_u(ctx, 0, R(26), R(29));
    if (CR_BIT(ctx, 0)) return 1;
    R(0) = gm_u32(R(31) + 4);
    R(0) = R(29) + R(0);
    cr_cmp_u(ctx, 0, R(26), R(0));
    return !CR_BIT(ctx, 0);
}
/* (QuerySymbolToSingleMapFile_: the symbol's name from r23 into the buffer r27 - up to size r28 - 1
   characters, to the end of the line - then its terminator; returns 1) */
static void mapfile_copy_name(GM_CTX) {
    NV_R(25, R(28) - 1);
    NV_R(24, 0);
    for (;;) {
        R(12) = gm_u32(MAP_GETCHAR);
        R(3) = R(23);
        ctx->ctr = R(12);
        NV_R(23, R(23) + 1);
        ctx->lr = 0x80235D34u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = R(3) & 0xFFu;
        int end;
        cr_cmp_u(ctx, 0, R(0), 0xAu);
        end = CR_BIT(ctx, 2);
        if (!end) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            end = CR_BIT(ctx, 2);
        }
        if (!end) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), CH_NL);
            end = CR_BIT(ctx, 2);
        }
        if (end) {
            R(0) = 0;
            gm_set_u8(R(27) + 0, R(0));
            break;
        }
        NV_R(24, R(24) + 1);
        gm_set_u8(R(27) + 0, R(3));
        cr_cmp_u(ctx, 0, R(24), R(25));
        NV_R(27, R(27) + 1);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u8(R(27) + 0, R(0));
            break;
        }
        GM_LOOP();
    }
    R(3) = 1;
}
/* 0x80235AE0 fn_80235AE0 - QuerySymbolToSingleMapFile_(text, module, address, buffer, size) (by use): through the section layouts (or the module's sections), the symbol whose range holds the address; 1 found (its name in the buffer), 0 not
   called by: fn_80235DC0 */
static void mapfile_query_one(GM_CTX) {
    I2_FN(0x80235AE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(25, R(3));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(31, 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(4) + MOD_SECTION_INFO));
        NV_R(30, gm_u32(R(4) + MOD_NUM_SECTIONS));
    }
    for (;;) {                                  /* (a section layout - again from the next one after a miss) */
        NV_R(29, 0);
        for (;;) {                              /* (a line that starts with '.': a section's title) */
            mapfile_skip_lines(GM_PASS, 1, 0x80235B64u);
            cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
            if (CR_BIT(ctx, 2)) {
                NV_R(25, 0);
                break;
            }
            R(12) = gm_u32(MAP_GETCHAR);
            R(3) = R(25);
            ctx->ctr = R(12);
            ctx->lr = 0x80235B90u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = R(3) & 0xFFu;
            cr_cmp_s(ctx, 0, (int32_t)R(0), CH_DOT);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
        }
        mapfile_skip_lines(GM_PASS, 3, 0x80235BE4u);   /* (the column titles) */
        if (!mapfile_outside_section(GM_PASS)) {
            for (;;) {                          /* (each line of the section: size, address, ..., name) */
                mapfile_skip_lines(GM_PASS, 1, 0x80235C5Cu);
                cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
                R(3) = R(25);
                R(4) = 1;
                R(5) = CH_SPACE;
                BL(0x80235C88u, hle_fn_80235940);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) break;
                BL(0x80235C94u, hle_fn_80235A10);
                NV_R(24, R(3));
                R(3) = R(25);
                R(4) = 2;
                R(5) = CH_SPACE;
                BL(0x80235CA8u, hle_fn_80235940);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) break;
                BL(0x80235CB4u, hle_fn_80235A10);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    GM_LOOP();
                    continue;
                }
                R(0) = R(3) + R(29);
                cr_cmp_u(ctx, 0, R(26), R(0));
                if (CR_BIT(ctx, 0)) {
                    GM_LOOP();
                    continue;
                }
                R(0) = R(0) + R(24);
                cr_cmp_u(ctx, 0, R(0), R(26));
                if (!CR_BIT(ctx, 1)) {
                    GM_LOOP();
                    continue;
                }
                R(3) = R(25);
                R(4) = 5;
                R(5) = CH_SPACE;
                BL(0x80235CE4u, hle_fn_80235940);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(23, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    gm_set_u8(R(27) + 0, R(0));
                    R(3) = 1;
                    return;
                }
                R(12) = gm_u32(MAP_GETCHAR);
                ctx->ctr = R(12);
                ctx->lr = 0x80235D0Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = R(3) & 0xFFu;
                cr_cmp_s(ctx, 0, (int32_t)R(0), CH_DOT);
                if (CR_BIT(ctx, 2)) {           /* (a section's line, not a symbol) */
                    GM_LOOP();
                    continue;
                }
                mapfile_copy_name(GM_PASS);
                return;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);   /* (a miss: the module's next section, or the next layout) */
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(30); NV_R(30, a_ - 1); ctx->xer_ca = R(30) < a_; }   /* (addic. r30, r30, -1) */
            CR0(ctx, R(30));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
            NV_R(31, R(31) + 8);
        }
        GM_LOOP();
    }
}

/* 0x80235DC0 fn_80235DC0 - QuerySymbolToMapFile_(map, address, buffer, size) (by use): from memory, or opened on the disc and read through a 512-byte window
   called by: fn_80235EB0 */
static void mapfile_query_map(GM_CTX) {
    I2_FN(0x80235DC0u);
    R(0) = gm_u32(R(3) + 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, R(6));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 0)) {
            NV_R(31, 0x803E0000u);
            R(4) = MAP_DVD_FILE;
            BL(0x80235E30u, _Z11DVDFastOpeniP9DVDHandle_801CA990);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, MAP_DVD_FILE);
                R(0) = gm_u32(MAP_DVD_FILE_LENGTH);
                R(4) = MAP_GETC_DVD_FN;
                R(3) = 0 - 1;
                gm_set_u32(MAP_DVD_POS, R(3));
                R(5) = R(28);
                R(6) = R(29);
                gm_set_u32(MAP_DVD_LENGTH, R(0));
                R(7) = R(30);
                R(3) = 0x80000000u;
                gm_set_u32(MAP_GETCHAR, R(4));
                R(4) = gm_u32(R(27) + 4);
                BL(0x80235E70u, hle_fn_80235AE0);
                NV_R(30, R(3));
                R(3) = R(31);
                BL(0x80235E7Cu, _Z8DVDCloseP9DVDHandle_801CAA00);
                R(3) = R(30);
                R(11) = R(1) + 32;
                return;
            }
        }
        R(0) = 0;
        gm_set_u8(R(29) + 0, R(0));
        R(3) = 0;
    } else {
        R(3) = R(0);
        R(4) = MAP_GETC_MEM_FN;
        gm_set_u32(MAP_GETCHAR, R(4));
        R(5) = R(28);
        R(6) = R(29);
        R(4) = gm_u32(R(27) + 4);
        R(7) = R(30);
        BL(0x80235E14u, hle_fn_80235AE0);
    }
    R(11) = R(1) + 32;
}

/* 0x80235EB0 fn_80235EB0 - MapFile_QuerySymbol(address, buffer, size) (by use): every registered map file in turn; 1 when one knows the address
   called by: fn_80234B60, fn_80235180 */
static void mapfile_query_symbol(GM_CTX) {
    I2_FN(0x80235EB0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(MAP_LIST));
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        R(3) = R(31);
        R(4) = R(28);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x80235EF4u, hle_fn_80235DC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
        NV_R(31, gm_u32(R(31) + 12));
    }
}


/* ================================================================== entries (runtime/hle_funcs.txt) */
#define A(i) GM_ARG(i)
GM_HLE_INT (fn_80233260, A(0), 4) { dprint_is_active(GM_PASS); }
GM_HLE_INT (fn_80233290, gm_u32(DPRINT_FB), gm_u32(DPRINT_FB_SIZE)) { dprint_erase(GM_PASS); }
GM_HLE_INT (fn_80233460, A(0), 4) { dprint_store_cache(GM_PASS); }
GM_HLE_INT (fn_80233480, ctx->r[1] - 0x800, 0x800) { dprint_printf(GM_PASS); }
GM_HLE_INT (fn_80233570, ctx->r[1] - 0x800, 0x800, gm_u32(DPRINT_FB), gm_u32(DPRINT_FB_SIZE)) { dprint_draw_string(GM_PASS); }
GM_HLE_INT (fn_802336D0, ctx->r[1] - 0x800, 0x800, gm_u32(DPRINT_FB), gm_u32(DPRINT_FB_SIZE)) { dprint_draw_line(GM_PASS); }
GM_HLE_INT (fn_802337B0, ctx->r[1] - 0x800, 0x800, gm_u32(DPRINT_FB), gm_u32(DPRINT_FB_SIZE)) { dprint_draw_char(GM_PASS); }
GM_HLE_INT (fn_80233C60, ctx->r[1] - 0x800, 0x800, CONSOLE_LIST, 4) { console_unlink(GM_PASS); }
GM_HLE_INT (fn_80233D10, ctx->r[1] - 0x800, 0x800, A(0), 44, CONSOLE_LIST, 4, CONSOLE_MUTEX, 24, CONSOLE_MUTEX_DONE, 1) { console_create(GM_PASS); }
GM_HLE_INT (fn_80233EC0, ctx->r[1] - 0x800, 0x800, CONSOLE_LIST, 4) { console_destroy(GM_PASS); }
GM_HLE_INT (fn_80233EF0, ctx->r[1] - 0x800, 0x800, gm_u32(DPRINT_FB), gm_u32(DPRINT_FB_SIZE)) { console_draw_lines(GM_PASS); }
GM_HLE_INT (fn_802340A0, ctx->r[1] - 0x800, 0x800, gm_u32(DPRINT_FB), gm_u32(DPRINT_FB_SIZE)) { console_draw_direct(GM_PASS); }
GM_HLE_INT (fn_80234120, ctx->r[1] - 0x800, 0x800, A(0), CONSOLE_SIZE(A(0))) { console_print_string(GM_PASS); }
GM_HLE_INT (fn_802344E0, ctx->r[1] - 0x800, 0x800, CONSOLE_BUF, 1024, A(1), CONSOLE_SIZE(A(1))) { console_vprintf(GM_PASS); }
GM_HLE_INT (fn_802345C0, A(0), 4) { console_total_lines(GM_PASS); }
GM_HLE_INT (fn_80234630, ctx->r[1] - 0x800, 0x800, NW4R_DB_SEXCEPTION, EXC_RECORD_SIZE, EXC_STACK, EXC_STACK_SIZE) { exception_init(GM_PASS); }
GM_HLE_INT (fn_80234860, ctx->r[1] - 0x800, 0x800, NW4R_DB_SEXCEPTION, EXC_RECORD_SIZE) { exception_thread(GM_PASS); }
GM_HLE_INT (Exception_Printf___Q24nw4r2dbFPCce, ctx->r[1] - 0x800, 0x800, CONSOLE_BUF, 1024) { exception_printf(GM_PASS); }
GM_HLE_INT (fn_80234B60, ctx->r[1] - 0x800, 0x800, CONSOLE_BUF, 1024) { exception_print_context(GM_PASS); }
GM_HLE_INT (fn_80234F40, ctx->r[1] - 0x800, 0x800, CONSOLE_BUF, 1024) { exception_show_main_info(GM_PASS); }
GM_HLE_INT (fn_80235180, ctx->r[1] - 0x800, 0x800, CONSOLE_BUF, 1024) { exception_show_gpr_map(GM_PASS); }
GM_HLE_INT (fn_802352A0, ctx->r[1] - 0x800, 0x800, CONSOLE_BUF, 1024) { exception_show_float(GM_PASS); }
GM_HLE_INT (MapFile_Unregist__Q24nw4r2dbFPQ34nw4r2db7MapFile, MAP_LIST, 4, A(0), 16) { mapfile_unregist(GM_PASS); }
GM_HLE_INT (fn_802357F0, MAP_LIST, 4) { mapfile_unregist_all(GM_PASS); }
GM_HLE_INT (fn_80235800, A(0), 4) { mapfile_exists(GM_PASS); }
GM_HLE_INT (fn_80235820, A(0), 4) { mapfile_getc_mem(GM_PASS); }
GM_HLE_INT (fn_80235940, ctx->r[1] - 0x800, 0x800) { mapfile_search_param(GM_PASS); }
GM_HLE_INT (fn_80235A10, ctx->r[1] - 0x800, 0x800) { mapfile_xstr_to_u32(GM_PASS); }
GM_HLE_INT (fn_80235AE0, ctx->r[1] - 0x800, 0x800, A(3), A(4)) { mapfile_query_one(GM_PASS); }
GM_HLE_INT (fn_80235DC0, ctx->r[1] - 0x800, 0x800, A(2), A(3), MAP_GETCHAR, 4, MAP_DVD_POS, 4, MAP_DVD_LENGTH, 4) { mapfile_query_map(GM_PASS); }
GM_HLE_INT (fn_80235EB0, ctx->r[1] - 0x800, 0x800, A(1), A(2), MAP_GETCHAR, 4, MAP_DVD_POS, 4, MAP_DVD_LENGTH, 4) { mapfile_query_symbol(GM_PASS); }

/* ================================================================== the directed test (RT_TEST_NW4RDB)
   RT_TEST_NW4RDB=1: once, at boot, right after the game's Exception_SetDisplayInfo (dSys's start-up: the
   exception console exists and the display info is 63), from that entry point in gm_nw4r_g3d.c (in the native
   and the PowerPC runs alike - leave Exception_SetDisplayInfo__Q24nw4r2dbFUs out of an `orig:` list). Every call
   goes through its entry point by address, so an `orig:` list puts the PowerPC code in its place. On a 64 KB
   block from the current heap (zeroed, freed at the end):
   - Exception_Printf_: numbers, strings, a line longer than the console, tabs, several lines in one call;
   - two consoles of its own (24 x 6 and 40 x 12, priorities 2 and 1): lines through Console_VFPrintf (to the
     console, once also to OSReport) until both rings wrap, the line count;
   - DirectPrint into a 256 x 96 frame buffer of its own: both consoles drawn (DrawDirect), a printf with and
     without turning over, a string with its background erased, rectangles clipped at every edge;
   - the exception screen's report (PrintContext_ with errors 2, 16 and 48) of a made-up context - GPRs that are
     and aren't addresses, special FPRs, a back chain of three frames from the error's stack pointer -, its
     symbols from two map files in memory (one of the main program, one of a made-up module with two sections),
     and MapFile_QuerySymbol on its own (a hit in each, a miss, a name cut to the buffer, a section's line);
   - the map files unregistered (a later one, then the head), UnregistAll, the consoles destroyed.
   The DirectPrint frame buffer record, the error's stack pointer and the map file list are put back, and so are
   the registers. Inert without the variable. */
#define T_HEAP_ALLOC        0x802B8CC0u     /* EGG::Heap::alloc(size, align, heap) */
#define T_HEAP_FREE         0x802B8F70u     /* EGG::Heap::free(block, heap) */
#define T_DPRINT_CHANGE_XFB 0x80233420u     /* DirectPrint_ChangeXfb(frame buffer, width, height) (gm_nw4r_g3d.c) */
#define T_DPRINT_ERASE      0x80233290u
#define T_DPRINT_PRINTF     0x80233480u
#define T_DPRINT_DRAW_STR   0x80233570u
#define T_DPRINT_ACTIVE     0x80233260u
#define T_CON_CREATE        0x80233D10u
#define T_CON_DESTROY       0x80233EC0u
#define T_CON_DRAW_DIRECT   0x802340A0u
#define T_CON_VPRINTF       0x802344E0u
#define T_CON_TOTAL_LINES   0x802345C0u
#define T_EXC_PRINTF        0x80234A80u
#define T_EXC_PRINT_CONTEXT 0x80234B60u
#define T_MAP_UNREGIST      0x802357A0u
#define T_MAP_UNREGIST_ALL  0x802357F0u
#define T_MAP_EXISTS        0x80235800u
#define T_MAP_QUERY         0x80235EB0u
#define T_SIZE              0x10000u        /* the block */
#define T_CON_A             0x0000u         /* console A: 24 x 6 (+44 header) */
#define T_CON_B             0x0200u         /* console B: 40 x 12 */
#define T_TEXT              0x0600u         /* the strings */
#define T_VA                0x0E00u         /* a va_list (gpr, fpr, overflow area, save area) and its arguments */
#define T_VA_ARGS           0x0E10u
#define T_CTX               0x1000u         /* a made-up OSContext (0x2C8 bytes) */
#define T_CHAIN             0x1300u         /* its back chain */
#define T_MAP               0x1400u         /* the main program's map text */
#define T_MAP2              0x1800u         /* the module's map text */
#define T_MAPREC            0x1C00u         /* two map file records (16 bytes each) */
#define T_MODINFO           0x1C40u         /* the module's OSModuleInfo (its section count and table) */
#define T_MODSECT           0x1C80u         /* its two sections (offset, size) */
#define T_SYM               0x1D00u         /* a lookup's result (260 bytes) */
#define T_FB                0x2000u         /* a frame buffer: 256 x 96, 2 bytes a pixel (0xC000) */
#define T_FB_W              256
#define T_FB_H              96
#define CTX_GPR             0               /* OSContext */
#define CTX_LR              132
#define CTX_FPR             144
#define CTX_SRR0            408
#define CTX_SIZE            0x2C8
#define EXC_ERROR_SP        828             /* the exception record's stack pointer of the error */
#define DPRINT_FB_RECORD    16              /* DirectPrint's frame buffer record: pointer, size, width, height, stride */

static gptr t_str(GM_CTX, gptr *at, const char *s) {   /* a string into the block; returns its address */
    (void)ctx; gptr a = *at;
    size_t n = strlen(s);
    for (size_t i = 0; i <= n; i++) gm_set_u8(a + (uint32_t)i, (uint8_t)s[i]);
    *at = (a + (uint32_t)n + 4) & ~3u;
    return a;
}
static gptr t_va(GM_CTX, gptr S, uint32_t a0, uint32_t a1, uint32_t a2) {   /* a va_list whose registers are used up */
    (void)ctx;
    gm_set_u8(S + T_VA + 0, 8); gm_set_u8(S + T_VA + 1, 8);
    gm_set_u32(S + T_VA + 4, S + T_VA_ARGS); gm_set_u32(S + T_VA + 8, S + T_VA_ARGS + 32);
    gm_set_u32(S + T_VA_ARGS + 0, a0); gm_set_u32(S + T_VA_ARGS + 4, a1); gm_set_u32(S + T_VA_ARGS + 8, a2);
    return S + T_VA;
}
/* a variadic call: no FPR arguments (crclr 6) */
#define T_VCALL(fn, n, ...) (CR_SETBIT(ctx, 6, 0), GM_CALL((fn), (n), __VA_ARGS__))

void gm_nw4r_db_test(GM_CTX) {
    static const char *e RT_LOCAL; static int init RT_LOCAL, done RT_LOCAL;
    if (!init) { init = 1; e = getenv("RT_TEST_NW4RDB"); }
    if (!e || done) return;
    done = 1;
    const ppc_context keep = *ctx;
    const gptr S = GM_CALL(T_HEAP_ALLOC, 3, T_SIZE, 32, 0);
    if (!S) { rt_log("test", "RT_TEST_NW4RDB: no memory for the test"); *ctx = keep; return; }
    for (uint32_t a = 0; a < T_SIZE; a += 4) gm_set_u32(S + a, 0);
    uint32_t fb_keep[DPRINT_FB_RECORD / 4];
    for (int i = 0; i < DPRINT_FB_RECORD / 4; i++) fb_keep[i] = gm_u32(DPRINT_FB + 4 * i);
    const uint32_t sp_keep = gm_u32(NW4R_DB_SEXCEPTION + EXC_ERROR_SP), maps_keep = gm_u32(MAP_LIST);
    gptr txt = S + T_TEXT;

    /* Exception_Printf_ (to the log and the exception console) */
    const gptr f_num = t_str(GM_PASS, &txt, "nw4r db test: %d %s %08X %c\n");
    const gptr s_con = t_str(GM_PASS, &txt, "console");
    const gptr s_long = t_str(GM_PASS, &txt, "a line longer than any console here: 0123456789 abcdefghij\t0123456789 ABCDEFGHIJ\ttab\n");
    const gptr s_lines = t_str(GM_PASS, &txt, "one\ntwo\n\tthree\n\n");
    const gptr f_s = t_str(GM_PASS, &txt, "%s");
    T_VCALL(T_EXC_PRINTF, 5, f_num, 42u, s_con, 0x8034CF68u, (uint32_t)'x');
    T_VCALL(T_EXC_PRINTF, 1, s_long);
    T_VCALL(T_EXC_PRINTF, 2, f_s, s_lines);

    /* two consoles: lines until the rings wrap */
    const gptr A = GM_CALL(T_CON_CREATE, 6, S + T_CON_A, 24u, 6u, 4u, 2u, 0u);
    const gptr B = GM_CALL(T_CON_CREATE, 6, S + T_CON_B, 40u, 12u, 8u, 1u, 2u);
    const gptr f_line = t_str(GM_PASS, &txt, "line %d: %s %08x\n");
    const gptr f_tab = t_str(GM_PASS, &txt, "\t%d\ttabbed %s");
    for (int i = 0; i < 20; i++) {
        const gptr f = i % 5 == 3 ? f_tab : i % 7 == 6 ? f_s : f_line;
        const gptr va = f == f_s ? t_va(GM_PASS, S, s_long, 0, 0) : t_va(GM_PASS, S, (uint32_t)i, s_con, 0xC0DE0000u + (uint32_t)i);
        GM_CALL(T_CON_VPRINTF, 4, i == 0 ? 3u : 1u, B, f, va);
        if (i < 10) {
            const gptr va_a = i % 3 ? t_va(GM_PASS, S, (uint32_t)i, s_con, (uint32_t)i) : t_va(GM_PASS, S, s_lines, 0, 0);
            GM_CALL(T_CON_VPRINTF, 4, 1u, A, i % 3 ? f_line : f_s, va_a);
        }
    }
    GM_CALL(T_CON_TOTAL_LINES, 1, A);
    GM_CALL(T_CON_TOTAL_LINES, 1, B);

    /* DirectPrint into a frame buffer of the test's own */
    GM_CALL(T_DPRINT_CHANGE_XFB, 3, S + T_FB, (uint32_t)T_FB_W, (uint32_t)T_FB_H);
    GM_CALL(T_DPRINT_ACTIVE, 0);
    gm_set_u16(B + CONSOLE_POS_X, 8); gm_set_u16(B + CONSOLE_POS_Y, 8); gm_set_u8(B + CONSOLE_VISIBLE, 1);
    gm_set_u16(A + CONSOLE_POS_X, 100); gm_set_u16(A + CONSOLE_POS_Y, 20); gm_set_u8(A + CONSOLE_VISIBLE, 1);
    GM_CALL(T_CON_DRAW_DIRECT, 1, B);
    GM_CALL(T_CON_DRAW_DIRECT, 1, A);
    gm_set_u8(A + CONSOLE_VISIBLE, 0);
    GM_CALL(T_CON_DRAW_DIRECT, 1, A);
    const gptr f_dp = t_str(GM_PASS, &txt, "%s %d\nsecond line");
    T_VCALL(T_DPRINT_PRINTF, 6, 4u, 60u, 0u, f_dp, s_con, 5u);
    T_VCALL(T_DPRINT_PRINTF, 4, 4u, 50u, 1u, s_long);
    GM_CALL(T_DPRINT_DRAW_STR, 5, 10u, 40u, s_lines, 1u, 1u);
    GM_CALL(T_DPRINT_DRAW_STR, 5, 200u, 80u, s_long, 0u, 1u);
    GM_CALL(T_DPRINT_ERASE, 4, 0u, 0u, 300u, 120u);
    GM_CALL(T_DPRINT_ERASE, 4, 0xFFFFFFFCu, 0xFFFFFFFCu, 20u, 20u);
    GM_CALL(T_DPRINT_ERASE, 4, 250u, 90u, 20u, 20u);

    /* map files in memory: the main program's (sizes, addresses, ..., names) and a module's (offsets into its
       two sections) */
    {
        gptr m = S + T_MAP;
        t_str(GM_PASS, &m,
              "Link map of __start\n"
              ".init section layout\n"
              "  Starting        Virtual\n"
              "  address  Size   address\n"
              "  -----------------------\n"
              "  00000100 80004000 80004000  4 __start_and_friends \tinit.o\n"
              ".text section layout\n"
              "  Starting        Virtual\n"
              "  address  Size   address\n"
              "  -----------------------\n"
              "  000000e0 80234a80 80234a80  4 Exception_Printf_ \tdb_exception.o\n"
              "  000003dc 80234b60 80234b60  4 PrintContext_ \tdb_exception.o\n"
              "  00000210 802d71f0 802d71f0  4 .text \tegg_exception.o\n"
              "  00000000 80300000 80300000  4 zero_size \tx.o\n"
              "  000000a0 800e4d00 800e4d00  4 a_symbol_name_longer_than_a_small_buffer_can_hold \tdsys.o\n"
              "  zzzz\n");
        gptr m2 = S + T_MAP2;
        t_str(GM_PASS, &m2,
              "Link map of a module\n"
              ".text section layout\n"
              "  Starting        Virtual\n"
              "  address  Size   address\n"
              "  -----------------------\n"
              "  00000020 00000a80 00000a80  4 module_symbol_a \tm.o\n"
              ".data section layout\n"
              "  Starting        Virtual\n"
              "  address  Size   address\n"
              "  -----------------------\n"
              "  00000020 00000008 00000008  4 module_symbol_b \tm.o\n");
        const gptr r1 = S + T_MAPREC, r2 = S + T_MAPREC + 16;
        gm_set_u32(r1 + MAPFILE_TEXT, S + T_MAP); gm_set_u32(r1 + MAPFILE_MODULE, 0);
        gm_set_u32(r1 + MAPFILE_ENTRY, 0xFFFFFFFFu); gm_set_u32(r1 + MAPFILE_NEXT, maps_keep);
        gm_set_u32(r2 + MAPFILE_TEXT, S + T_MAP2); gm_set_u32(r2 + MAPFILE_MODULE, S + T_MODINFO);
        gm_set_u32(r2 + MAPFILE_ENTRY, 0xFFFFFFFFu); gm_set_u32(r2 + MAPFILE_NEXT, r1);
        gm_set_u32(S + T_MODINFO + MOD_NUM_SECTIONS, 2); gm_set_u32(S + T_MODINFO + MOD_SECTION_INFO, S + T_MODSECT);
        gm_set_u32(S + T_MODSECT + 0, 0x80234000u); gm_set_u32(S + T_MODSECT + 4, 0x2000u);
        gm_set_u32(S + T_MODSECT + 8, 0x80310000u); gm_set_u32(S + T_MODSECT + 12, 0x100u);
        gm_set_u32(MAP_LIST, r2);
        GM_CALL(T_MAP_EXISTS, 0);
        static const uint32_t q[][2] = {
            { 0x80234A90u, 260 }, { 0x80310010u, 260 }, { 0x80234B70u, 260 }, { 0x800E4D10u, 260 },
            { 0x800E4D10u, 8 }, { 0x80004010u, 1 }, { 0x802D7200u, 260 }, { 0x80500000u, 260 },
        };
        for (unsigned i = 0; i < sizeof q / sizeof *q; i++) GM_CALL(T_MAP_QUERY, 3, q[i][0], S + T_SYM + 0x40 * (i & 1), q[i][1]);

        /* the exception screen's report of a made-up context */
        static const uint32_t gpr[32] = {
            0x80234B70u, 0x00001234u, 0x800E4D10u, 0x80500000u, 0x90000000u, 0x80310010u, 0xFFFFFFFFu, 0x80000000u,
            0x82FFFFFFu, 0x83000000u, 0x7FFFFFFFu, 0x80234A90u, 0, 1, 0x802D7200u, 0x80004010u,
            0xDEADBEEFu, 0x12345678u, 0x80234B60u, 0x80233260u, 0x8000FFFFu, 0x81000000u, 0xC0DE0000u, 0x80235EB0u,
            0x00000010u, 0x80310000u, 0x80234000u, 0x80236000u, 0x80430000u, 0x8042F680u, 0x80300000u, 0x80234B60u,
        };
        static const uint64_t fpr[32] = {
            0, 0x8000000000000000ull, 0x3FF0000000000000ull, 0xC004000000000000ull, 0x7FF0000000000000ull,
            0xFFF0000000000000ull, 0x7FF8000000000000ull, 0x7FF0000000000001ull, 0x0000000000000001ull,
            0x7FEFFFFFFFFFFFFFull, 0x01A56E1FC2F8F359ull, 0x400921FB54442D18ull, 0x3E7AD7F29ABCAF48ull,
            0x47EFFFFFE0000000ull, 0x380FFFFFC0000000ull, 0xBF847AE147AE147Bull, 0x4059000000000000ull,
            0x3FB999999999999Aull, 0xC08F400000000000ull, 0x3810000000000000ull, 0x36A0000000000000ull,
            0x4415AF1D78B58C40ull, 0xC1E0000000000000ull, 0x3FE0000000000000ull, 0x8000000000000001ull,
            0xFFF8000000000000ull, 0x4000000000000000ull, 0x3F80000000000000ull, 0xC000000000000000ull,
            0x41DFFFFFFFC00000ull, 0x3E80000000000000ull, 0x7FF4000000000000ull,
        };
        const gptr c = S + T_CTX;
        for (uint32_t a = 0; a < CTX_SIZE; a += 4) gm_set_u32(c + a, 0x5A000000u + a * 0x10001u);
        for (int i = 0; i < 32; i++) gm_set_u32(c + CTX_GPR + 4 * i, gpr[i]);
        gm_set_u32(c + 4, S + T_CHAIN);         /* (its r1) */
        gm_set_u32(c + CTX_LR, 0x802D71F0u);
        for (int i = 0; i < 32; i++) {
            gm_set_u32(c + CTX_FPR + 8 * i, (uint32_t)(fpr[i] >> 32));
            gm_set_u32(c + CTX_FPR + 8 * i + 4, (uint32_t)fpr[i]);
        }
        gm_set_u32(c + CTX_SRR0, 0x80234B64u);
        const gptr k = S + T_CHAIN;             /* (frames: back chain, LR) */
        gm_set_u32(k + 0, k + 0x20); gm_set_u32(k + 4, 0x80234B60u);
        gm_set_u32(k + 0x20, k + 0x40); gm_set_u32(k + 0x24, 0x802D7200u);
        gm_set_u32(k + 0x40, 0xFFFFFFFFu); gm_set_u32(k + 0x44, 0x800E4D10u);
        gm_set_u32(NW4R_DB_SEXCEPTION + EXC_ERROR_SP, k);
        GM_CALL(T_EXC_PRINT_CONTEXT, 4, 2u, c, 0x42000000u, 0x80001234u);
        GM_CALL(T_EXC_PRINT_CONTEXT, 4, 16u, c, 0u, 0u);
        gm_set_u32(c + CTX_SRR0, 0x80500000u);
        GM_CALL(T_EXC_PRINT_CONTEXT, 4, 48u, c, 0u, 0u);

        GM_CALL(T_MAP_UNREGIST, 1, r1);         /* (not the head) */
        GM_CALL(T_MAP_UNREGIST, 1, r2);         /* (the head) */
        GM_CALL(T_MAP_UNREGIST_ALL, 0);
        GM_CALL(T_MAP_EXISTS, 0);
    }
    GM_CALL(T_CON_DESTROY, 1, B);
    GM_CALL(T_CON_DESTROY, 1, A);

    for (int i = 0; i < DPRINT_FB_RECORD / 4; i++) gm_set_u32(DPRINT_FB + 4 * i, fb_keep[i]);
    gm_set_u32(NW4R_DB_SEXCEPTION + EXC_ERROR_SP, sp_keep);
    gm_set_u32(MAP_LIST, maps_keep);
    GM_CALL(T_HEAP_FREE, 2, S, 0u);
    *ctx = keep;
    rt_log("test", "RT_TEST_NW4RDB: the console, DirectPrint, exception and map file test ran at boot");
}
