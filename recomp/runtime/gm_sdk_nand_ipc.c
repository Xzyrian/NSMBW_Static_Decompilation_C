/* gm_sdk_nand_ipc.c - the RVL SDK's CX decompressor, the SC (SYSCONF) library's core, WPAD's core, the IPC / IOS
 * client's setup and heaps, and ISFS, as register-exact natives (track B, gm.h, docs/DECOMP.md; STOCK.md stage 7):
 * the functions the game runs in 0x801D6F20-0x801DFB20 and 0x802242A0-0x80228310 that gm_sdk_nand.c (the NAND
 * library) and gm_sdk_sc.c (the SC getters) don't hold.
 *
 * CX: CXGetUncompressedSize and CXUncompressLZ (the LZ77 the game's archives use).
 * SC: SCInit and the background read of SYSCONF (the open / read / close callbacks), SCCheckStatus and the
 * buffer's check, the item finders, SCReplaceByteArrayItem and the flush (SCFlushAsync and its NAND callback
 * chain), and the setting.txt decoder.
 * WPAD (the Wii Remote library's core, between the SC and WUD code): the manager, report handling and sending,
 * a control block's reset, the start. Its other functions are gm_sdk_wpad.c's.
 * IPC / IOS: IPCInit, IPCCltInit and the buffer bounds, the IOS heaps (iosCreateHeap, the allocator, iosFree),
 * IPCiProfInit. The IOS client's calls themselves (IOS_Open / Read / Ioctl ...) are the port's (rt_ios.c,
 * track A3, left alone): ISFS reaches them by their hle_ entries.
 * ISFS: ISFS_OpenLib, the async results callback, and the calls the NAND library makes. Several symbol map
 * names are a function off here (0x80226740 is ISFS_CreateDir, 0x802278A0 ISFS_Read, 0x802278C0
 * ISFS_ReadAsync, 0x801DC8B0 SCFindU8Item): the entries keep the map's names (hle_funcs.txt), the C names and
 * comments say what the function is.
 *
 * Names: the symbol map's where it has them, else by what the function does and what calls it, "(by use)".
 *
 * Converted from the recompiled bodies by a script, the branches restructured (if / else, for (;;) loops with
 * GM_LOOP() on every edge the PowerPC code branches back on, no jumps), checked against the PowerPC control
 * flow (the same statements, conditions, polls and returns in the same order on every path). Register-exact
 * (gm_i2.h), as the other natives. The memory ranges given to the entries (for RT_GM_VERIFY_REGS) are wide
 * supersets: whole library blocks, the IOS heaps' MEM2 window. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (library code: its variables are part of a save state) */

/* ---- what the entries may change (GM_HLE_INT's ranges) */
#define GM_NO_RANGE       0, 0         /* (changes no memory) */
#define SC_CONTROL        CONTROL      /* (the symbol map's Control, below) */
#define SC_CONTROL_SIZE   0x41A0       /* the control block (0x1A0) and the 16 KB conf buffer after it */
#define SC_VARS           0x8042AA50u  /* the SC library's sbss (BgJobStatus .. Initialized) */
#define SC_VARS_SIZE      0x18
#define SC_SETTING_BUF    0x8039E2E0u  /* (bss, by use) fn_801DD8F0's buffer */
#define WPAD_CB_SIZE      0x994        /* a remote's control block (by use) */
#define WPAD_VARS         0x8042AA70u  /* WPAD's sbss (by use) */
#define WPAD_VARS_SIZE    0x50
#define WPAD_BSS          0x8039A2E0u  /* WPAD's bss: the control blocks and the manager's stack (by use) */
#define WPAD_BSS_SIZE     0x5060
#define IPC_VARS          0x8042ABA0u  /* the IPC / IOS client's and ISFS's sbss (by use) */
#define IPC_VARS_SIZE     0x48
#define IPC_BSS           0x803D9ED0u  /* the timeout alarm, the heaps' table, the descriptors, the requests */
#define IPC_BSS_SIZE      0x200
#define ISFS_VARS         0x8042996Cu  /* ISFS's sdata: the heap id and the /dev/fs descriptor */
#define ISFS_VARS_SIZE    8
#define IOS_HEAP_LO       0x93000000u  /* the IOS heaps live in MEM2's top 16 MB (IPCGetBufferLo / Hi) */
#define IOS_HEAP_SIZE     0x01000000
#define CX_OUT_MAX        0x400000     /* (an LZ output's bound for the verify copy) */

/* ---- addresses: the symbol map's names (config/symbols.txt) where it has them, by use where they are
   clear, the rest D_<address> with its section (by use) */
#define D_800000F8                       0x800000F8u /* (by use) */
#define D_800031A2                       0x800031A2u /* (by use) */
#define D_80003800                       0x80003800u /* (by use) */
#define D_800038FF                       0x800038FFu /* (by use) */
#define FN_OPENCALLBACKFROMRELOAD        0x801DBB20u /* OpenCallbackFromReload (a function pointer) */
#define FN_READCALLBACKFROMRELOAD        0x801DBBF0u /* ReadCallbackFromReload (a function pointer) */
#define FN_CLOSECALLBACKFROMRELOAD       0x801DBCE0u /* CloseCallbackFromReload (a function pointer) */
#define FN_801DBEA0                      0x801DBEA0u /* fn_801DBEA0 (a function pointer) */
#define FN_801DCC60                      0x801DCC60u /* fn_801DCC60 (a function pointer) */
#define FN_801DCE90                      0x801DCE90u /* fn_801DCE90 (a function pointer) */
#define FN_801DEB70                      0x801DEB70u /* fn_801DEB70 (a function pointer) */
#define FN_801E0820                      0x801E0820u /* fn_801E0820 (a function pointer) */
#define FN_801E0CE0                      0x801E0CE0u /* fn_801E0CE0 (a function pointer) */
#define FN_IPCINTERRUPTHANDLER           0x80224620u /* IPCInterruptHandler (a function pointer) */
#define FN__ISFSFUNCCB                   0x802265C0u /* _isfsFuncCb (a function pointer) */
#define D_802F6C80                       0x802F6C80u /* (rodata, by use) */
#define CONFFILENAME                     0x802F6C90u /* ConfFileName */
#define PRODUCTINFOFILENAME              0x802F6CA8u /* ProductInfoFileName */
#define D_803438B8                       0x803438B8u /* (data, by use) */
#define JUMPTABLE_803439E0               0x803439E0u /* a jump table */
#define D_80343A68                       0x80343A68u /* (data, by use) */
#define D_80343B18                       0x80343B18u /* (data, by use) */
#define D_80343B28                       0x80343B28u /* (data, by use) */
#define JUMPTABLE_80343B44               0x80343B44u /* a jump table */
#define D_80343B78                       0x80343B78u /* (data, by use) */
#define D_80343B78_18                    0x80343B90u /* D_80343B78 + 0x18 */
#define D_80343B78_40                    0x80343BB8u /* D_80343B78 + 0x40 */
#define D_8034CBC0                       0x8034CBC0u /* (data, by use) */
#define CONTROL                          0x80396140u /* Control */
#define CONTROL_8                        0x80396148u /* CONTROL + 0x8 */
#define CONTROL_94                       0x803961D4u /* CONTROL + 0x94 */
#define CONTROL_150                      0x80396290u /* CONTROL + 0x150 */
#define CONTROL_157                      0x80396297u /* CONTROL + 0x157 */
#define CONTROL_158                      0x80396298u /* CONTROL + 0x158 */
#define CONTROL_159                      0x80396299u /* CONTROL + 0x159 */
#define CONTROL_15A                      0x8039629Au /* CONTROL + 0x15A */
#define CONTROL_15C                      0x8039629Cu /* CONTROL + 0x15C */
#define CONTROL_160                      0x803962A0u /* CONTROL + 0x160 */
#define CONTROL_164                      0x803962A4u /* CONTROL + 0x164 */
#define CONTROL_168                      0x803962A8u /* CONTROL + 0x168 */
#define CONTROL_16C                      0x803962ACu /* CONTROL + 0x16C */
#define CONTROL_170                      0x803962B0u /* CONTROL + 0x170 */
#define CONTROL_174                      0x803962B4u /* CONTROL + 0x174 */
#define CONTROL_178                      0x803962B8u /* CONTROL + 0x178 */
#define CONTROL_17C                      0x803962BCu /* CONTROL + 0x17C */
#define CONTROL_180                      0x803962C0u /* CONTROL + 0x180 */
#define CONTROL_184                      0x803962C4u /* CONTROL + 0x184 */
#define CONTROL_188                      0x803962C8u /* CONTROL + 0x188 */
#define CONTROL_18C                      0x803962CCu /* CONTROL + 0x18C */
#define CONFBUF                          0x803962E0u /* ConfBuf */
#define D_8039A2E0                       0x8039A2E0u /* (bss, by use) */
#define D_8039E2E0                       0x8039E2E0u /* (bss, by use) */
#define D_8039E300                       0x8039E300u /* (bss, by use) */
#define D_8039E330                       0x8039E330u /* (bss, by use) */
#define D_8039E340                       0x8039E340u /* (bss, by use) */
#define D_8039F340                       0x8039F340u /* (bss, by use) */
#define __TIMEOUT_ALARM                  0x803D9ED0u /* __timeout_alarm */
#define D_803D9F40                       0x803D9F40u /* (bss, by use) */
#define D_803D9F40_10                    0x803D9F50u /* D_803D9F40 + 0x10 */
#define D_803D9F40_20                    0x803D9F60u /* D_803D9F40 + 0x20 */
#define D_803D9F40_30                    0x803D9F70u /* D_803D9F40 + 0x30 */
#define D_803D9F40_40                    0x803D9F80u /* D_803D9F40 + 0x40 */
#define D_803D9F40_50                    0x803D9F90u /* D_803D9F40 + 0x50 */
#define D_803D9F40_60                    0x803D9FA0u /* D_803D9F40 + 0x60 */
#define D_803D9F40_70                    0x803D9FB0u /* D_803D9F40 + 0x70 */
#define IPCFDARRAY                       0x803D9FC0u /* IpcFdArray */
#define IPCREQPTRARRAY                   0x803DA040u /* IpcReqPtrArray */
#define __SCVERSION                      0x804296C8u /* __SCVersion */
#define D_804297C8                       0x804297C8u /* (sdata, by use) */
#define D_804297D0                       0x804297D0u /* (sdata, by use) */
#define D_804297E0                       0x804297E0u /* (sdata, by use) */
#define D_804297F4                       0x804297F4u /* (sdata, by use) */
#define D_804297F8                       0x804297F8u /* (sdata, by use) */
#define D_80429800                       0x80429800u /* (sdata, by use) */
#define HID                              0x8042996Cu /* hid */
#define __FSFD                           0x80429970u /* __fsFd */
#define D_80429978                       0x80429978u /* (sdata, by use) */
#define BGJOBSTATUS                      0x8042AA50u /* BgJobStatus */
#define ITEMRESTSIZE                     0x8042AA54u /* ItemRestSize */
#define ITEMNUMTOTAL                     0x8042AA58u /* ItemNumTotal */
#define D_8042AA5C                       0x8042AA5Cu /* (sbss, by use) */
#define ITEMIDOFFSETTBLOFFSET            0x8042AA60u /* ItemIDOffsetTblOffset */
#define ISDEVKIT                         0x8042AA64u /* IsDevKit */
#define D_8042AA65                       0x8042AA65u /* (sbss, by use) */
#define INITIALIZED                      0x8042AA66u /* Initialized */
#define D_8042AA70                       0x8042AA70u /* (sbss, by use) */
#define D_8042AA72                       0x8042AA72u /* (sbss, by use) */
#define D_8042AA74                       0x8042AA74u /* (sbss, by use) */
#define D_8042AA76                       0x8042AA76u /* (sbss, by use) */
#define D_8042AA78                       0x8042AA78u /* (sbss, by use) */
#define D_8042AA7C                       0x8042AA7Cu /* (sbss, by use) */
#define D_8042AA80                       0x8042AA80u /* (sbss, by use) */
#define D_8042AA84                       0x8042AA84u /* (sbss, by use) */
#define D_8042AAAC                       0x8042AAACu /* (sbss, by use) */
#define D_8042AAB4                       0x8042AAB4u /* (sbss, by use) */
#define D_8042AAB6                       0x8042AAB6u /* (sbss, by use) */
#define D_8042AAB7                       0x8042AAB7u /* (sbss, by use) */
#define D_8042AAB8                       0x8042AAB8u /* (sbss, by use) */
#define D_8042AABC                       0x8042AABCu /* (sbss, by use) */
#define D_8042AABD                       0x8042AABDu /* (sbss, by use) */
#define D_8042AABE                       0x8042AABEu /* (sbss, by use) */
#define D_8042ABA0                       0x8042ABA0u /* (sbss, by use) */
#define D_8042ABA4                       0x8042ABA4u /* (sbss, by use) */
#define D_8042ABA8                       0x8042ABA8u /* (sbss, by use) */
#define D_8042ABAC                       0x8042ABACu /* (sbss, by use) */
#define D_8042ABB0                       0x8042ABB0u /* (sbss, by use) */
#define D_8042ABC4                       0x8042ABC4u /* (sbss, by use) */
#define IPCNUMPENDINGREQS                0x8042ABC8u /* IpcNumPendingReqs */
#define IPCNUMUNISSUEDREQS               0x8042ABCCu /* IpcNumUnIssuedReqs */
#define __FSINITIALIZED                  0x8042ABD0u /* __fsInitialized */
#define __DEVFS                          0x8042ABD4u /* __devfs */
#define D_8042ABD8                       0x8042ABD8u /* (sbss, by use) */
#define LO_688                           0x8042ABDCu /* lo$688 */
#define HI_689                           0x8042ABE0u /* hi$689 */
#define HID_ABE4                         0x8042ABE4u /* hId */

/* ================================================================== CX: the LZ decompressor */

/* 0x801D8150 CXGetUncompressedSize - CXGetUncompressedSize(src): the size in the header, or the word after it when the 24 bits are 0
   called by: fn_800DF270, fn_802B89F0, fn_802B8A10, fn_802B8A30, fn_802B8A50, gm_egg_core.c, gm_nw4r_g3d.c */
static void cx_get_uncompressed_size(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(4) = rotl32(R(5), 8) & 0xFF0000u;
    R(0) = rotl32(R(5), 24) & 0xFF00u;
    R(4) = (rotl32(R(5), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
    R(0) = (rotl32(R(5), 8) & 0xFFu) | (R(0) & ~0xFFu);
    R(0) = R(4) |R(0);
    R(0) = rotl32(R(0), 24) & 0xFFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 4);
        R(3) = rotl32(R(4), 8) & 0xFF0000u;
        R(0) = rotl32(R(4), 24) & 0xFF00u;
        R(3) = (rotl32(R(4), 24) & 0xFF000000u) | (R(3) & ~0xFF000000u);
        R(0) = (rotl32(R(4), 8) & 0xFFu) | (R(0) & ~0xFFu);
        R(0) = R(3) |R(0);
    }
    R(3) = R(0);
}

/* CXUncompressLZ's flag groups (a flag byte and its 8 items) with plain host code, as long as one can't be the last and
   more than CX_SLACK bytes are left after it: the PowerPC way, a poll and a dozen registers a byte, was up to 8 ms in the
   frame that starts a level. The registers are left as they would be there; the caller does the rest. */
#define CX_SLACK 16                                          /* (a copy may write up to 7 bytes too many: the next ones overwrite them) */
static void cx_lz_groups(GM_CTX) {
    const uint8_t *s = G(R(8)); uint8_t *d = G(R(4)), *const d0 = d; const uint8_t *const s0 = s;
    uint32_t left = R(9), ext = R(7), dist = 0, tok = 0, last = 0; int any = 0;
    for (;;) {
        const uint8_t *p = s; uint8_t *q = d; uint32_t l = left, polls = 8, flags = *p++, m_dist = 0, m_tok = 0; int m = 0, i;
        for (i = 0; i < 8; i++, flags <<= 1) {
            if (!(flags & 0x80)) { if (l <= CX_SLACK) break; *q++ = *p++; l--; continue; }
            uint32_t t = p[0], n = t >> 4;
            if (!ext) n += 3;
            else if (n > 1) n += 1;
            else if (!n) { n = ((t & 15) << 4 | p[1] >> 4) + 17; p += 1; }
            else { n = ((t & 15) << 12 | (uint32_t)p[1] << 4 | p[2] >> 4) + 273; p += 2; }
            uint32_t o = ((p[0] & 15u) << 8 | p[1]) + 1; p += 2;
            if (l < n + CX_SLACK) break;
            const uint8_t *c = q - o; uint8_t *e = q + n;
            if (o >= 8) do { memcpy(q, c, 8); q += 8; c += 8; } while (q < e);
            else while (q < e) *q++ = *c++;
            q = e; l -= n; polls += n - 1; m = 1; m_dist = o; m_tok = t;
        }
        if (i < 8) break;                                   /* (too near the end: this group again, the PowerPC way) */
        s = p; d = q; left = l; if (m) { any = 1; dist = m_dist; tok = m_tok; }
        last = d[-1];
        GM_LOOPS(polls);
    }
    if (s == s0) return;
    R(8) += (uint32_t)(s - s0); R(4) += (uint32_t)(d - d0); R(9) = left; R(3) = last;
    if (any) { R(5) = dist; R(6) = tok; R(11) = 0; ctx->xer_ca = 1; }
}

/* 0x801D8190 CXUncompressLZ - CXUncompressLZ(src, dst): LZ77 (type 0x10 and the extended 0x11) into dst
   called by: fn_800DF3B0 */
static void cx_uncompress_lz(GM_CTX) {
    R(7) = gm_u32(R(3) + 0);
    R(8) = R(3) + 4;
    R(0) = gm_u8(R(3) + 0);
    R(6) = rotl32(R(7), 8) & 0xFF0000u;
    R(5) = rotl32(R(7), 24) & 0xFF00u;
    R(3) = R(0) & 0xFu;
    R(0) = (uint32_t)-(int32_t)R(3);
    R(6) = (rotl32(R(7), 24) & 0xFF000000u) | (R(6) & ~0xFF000000u);
    R(5) = (rotl32(R(7), 8) & 0xFFu) | (R(5) & ~0xFFu);
    R(5) = R(6) |R(5);
    R(0) = R(0) |R(3);
    R(9) = rotl32(R(5), 24) & 0xFFFFFFu;
    CR0(ctx, R(9));
    R(7) = rotl32(R(0), 1) & 0x1u;
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(8) + 0);
        R(8) = R(8) + 4;
        R(3) = rotl32(R(5), 8) & 0xFF0000u;
        R(0) = rotl32(R(5), 24) & 0xFF00u;
        R(3) = (rotl32(R(5), 24) & 0xFF000000u) | (R(3) & ~0xFF000000u);
        R(0) = (rotl32(R(5), 8) & 0xFFu) | (R(0) & ~0xFFu);
        R(9) = R(3) |R(0);
    }
    R(0) = 8;
    cx_lz_groups(GM_PASS);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        R(10) = gm_u8(R(8) + 0);
        ctx->ctr = R(0);
        R(8) = R(8) + 1;
        R(0) = R(0) | 0x0u;
        int out1 = 0;
        for (;;) {
            R(3) = R(10) & 0x80u;
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(6) = gm_u8(R(8) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(11) = (uint32_t)(v_ >> 4); }
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(11), 1);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(11) = R(11) + 1;
                        } else {
                            { uint32_t ea_ = R(8) + 1; R(3) = ld8(base, ea_); R(8) = ea_; }
                            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(11) = (uint32_t)(v_ >> 4); }
                            R(11) = (rotl32(R(6), 4) & 0xF0u) | (R(11) & ~0xF0u);
                            R(11) = R(11) + 17;
                        }
                    } else {
                        R(5) = gm_u8(R(8) + 1);
                        { uint32_t ea_ = R(8) + 2; R(3) = ld8(base, ea_); R(8) = ea_; }
                        R(11) = rotl32(R(5), 4) & 0xFFFFFFF0u;
                        R(11) = (rotl32(R(6), 12) & 0xF000u) | (R(11) & ~0xF000u);
                        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(3) = (uint32_t)(v_ >> 4); }
                        R(11) = R(11) |R(3);
                        R(11) = R(11) + 273;
                    }
                } else {
                    R(11) = R(11) + 3;
                }
                R(5) = gm_u8(R(8) + 0);
                cr_cmp_u(ctx, 0, R(11), R(9));
                R(3) = gm_u8(R(8) + 1);
                R(8) = R(8) + 2;
                R(3) = (rotl32(R(5), 8) & 0xF00u) | (R(3) & ~0xF00u);
                R(5) = R(3) + 1;
                if (CR_BIT(ctx, 1)) R(11) = R(9);
                R(9) = R(9) - R(11);
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(3) = R(4) - R(5);
                    { uint32_t a_ = R(11); R(11) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(11) < a_; }
                    CR0(ctx, R(11));
                    R(3) = gm_u8(R(3) + 0);
                    gm_set_u8(R(4) + 0, R(3));
                    R(4) = R(4) + 1;
                    if (!CR_BIT(ctx, 1)) break;
                    GM_LOOP();
                }
            } else {
                R(3) = gm_u8(R(8) + 0);
                R(8) = R(8) + 1;
                gm_set_u8(R(4) + 0, R(3));
                R(4) = R(4) + 1;
                R(9) = R(9) - 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
            if (CR_BIT(ctx, 2)) {
                out1 = 1;
                break;
            }
            R(10) = rotl32(R(10), 1) & 0xFFFFFFFEu;
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
        if (out1) {
            continue;
        }
    }
}


/* ================================================================== SC: init, the conf file's read and check */

/* 0x801DB840 SCInit - SCInit: NAND, then the conf file read in the background (SCReloadConfFileAsync)
   called by: OSInit, fn_800E4B60[hooked], fn_801B3670, fn_801F3190[hooked], fn_8027B360, gm_d_sys.c, gm_nw4r_g3d.c, rt_wiimote.c */
static void sc_init(GM_CTX) {
    I2_FN(0x801DB840u);
    BL(0x801DB854u, hle_OSDisableInterrupts);
    R(0) = gm_u8(INITIALIZED);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 1);
        gm_set_u8(INITIALIZED, R(31));
        gm_set_u8(BGJOBSTATUS, R(31));
        BL(0x801DB878u, hle_OSRestoreInterrupts);
        R(3) = gm_u32(__SCVERSION);
        BL(0x801DB880u, hle_OSRegisterVersion);
        R(3) = CONTROL;
        BL(0x801DB88Cu, hle_OSInitThreadQueue);
        BL(0x801DB890u, hle_OSGetConsoleType);
        R(0) = R(3) & 0x10000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) gm_set_u8(ISDEVKIT, R(31));
        BL(0x801DB8A0u, hle_NANDInit);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 16384;
            R(3) = CONFBUF;
            R(5) = 0;
            BL(0x801DB8BCu, hle_SCReloadConfFileAsync);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) return;
        }
        R(0) = 2;
        gm_set_u8(BGJOBSTATUS, R(0));
    } else {
        BL(0x801DB864u, hle_OSRestoreInterrupts);
    }
}

/* 0x801DB8E0 SCCheckStatus - SCCheckStatus: busy, ready or failed; once the read is done, the buffer checked (fn_801DBEB0)
   called by: NWC24iSynchronizeRtcCounter, OSInit, WPADSaveConfig, fn_801B3670, fn_801DEB70, fn_801F0670, fn_801F1930, fn_801F2B80, ... (10 in all) */
static void sc_check_status(GM_CTX) {
    I2_FN(0x801DB8E0u);
    BL(0x801DB8FCu, hle_OSDisableInterrupts);
    NV_R(29, gm_u8(BGJOBSTATUS));
    cr_cmp_u(ctx, 0, R(29), 0x3u);
    if (!CR_BIT(ctx, 2)) {
        BL(0x801DB9DCu, hle_OSRestoreInterrupts);
    } else {
        R(0) = 1;
        gm_set_u8(BGJOBSTATUS, R(0));
        BL(0x801DB914u, hle_OSRestoreInterrupts);
        NV_R(31, CONTROL);
        R(3) = gm_u32(CONTROL_16C);
        R(4) = gm_u32(CONTROL_17C);
        BL(0x801DB928u, hle_fn_801DBEB0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x801DB970u, hle_OSDisableInterrupts);
            NV_R(31, gm_u32(CONTROL_16C));
            NV_R(29, R(3));
            NV_R(30, 16384);
            R(4) = 0;
            R(3) = R(31);
            R(5) = 16384;
            BL(0x801DB98Cu, hle_memset);
            cr_cmp_u(ctx, 0, R(30), 0xCu);
            if (CR_BIT(ctx, 1)) {
                R(3) = R(31);
                R(4) = D_804297C8;
                R(5) = 4;
                BL(0x801DB9A4u, hle_memcpy);
                R(3) = R(31) + 16380;
                R(4) = D_804297D0;
                R(5) = 4;
                BL(0x801DB9B4u, hle_memcpy);
                R(0) = 8;
                gm_set_u16(R(31) + 6, R(0));
            }
            R(0) = 0;
            gm_set_u8(D_8042AA65, R(0));
            R(3) = R(29);
            BL(0x801DB9CCu, hle_OSRestoreInterrupts);
        } else {
            BL(0x801DB934u, hle_OSDisableInterrupts);
            R(4) = gm_u32(CONTROL_16C);
            R(5) = CONFBUF;
            NV_R(29, R(3));
            cr_cmp_u(ctx, 0, R(5), R(4));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(5);
                R(5) = 16384;
                BL(0x801DB958u, hle_memcpy);
            }
            R(0) = 0;
            gm_set_u8(D_8042AA65, R(0));
            R(3) = R(29);
            BL(0x801DB968u, hle_OSRestoreInterrupts);
        }
        NV_R(29, 0);
        gm_set_u8(BGJOBSTATUS, R(29));
    }
    R(3) = R(29);
}

/* 0x801DBA00 SCReloadConfFileAsync - SCReloadConfFileAsync(buf, size, cb): open SYSCONF (NANDPrivateOpenAsync)
   called by: SCInit */
static void sc_reload_conf_file_async(GM_CTX) {
    I2_FN(0x801DBA00u);
    cr_cmp_u(ctx, 0, R(4), 0x4000u);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 0)) {
        NV_R(30, CONTROL);
        NV_R(31, 0);
        R(4) = 0x80000000u;
        R(7) = D_80003800;
        gm_set_u32(CONTROL_15C, R(5));
        R(9) = CONFFILENAME;
        R(8) = PRODUCTINFOFILENAME;
        R(4) = 1;
        R(6) = 16384;
        R(0) = 256;
        gm_set_u8(BGJOBSTATUS, R(4));
        R(4) = 0;
        R(5) = 16384;
        gm_set_u32(CONTROL_160, R(31));
        gm_set_u8(CONTROL_15A, R(31));
        gm_set_u32(CONTROL_17C, R(31));
        gm_set_u32(CONTROL_180, R(31));
        gm_set_u32(CONTROL_164, R(9));
        gm_set_u32(CONTROL_168, R(8));
        gm_set_u32(CONTROL_16C, R(3));
        gm_set_u32(CONTROL_170, R(7));
        gm_set_u32(CONTROL_174, R(6));
        gm_set_u32(CONTROL_178, R(0));
        BL(0x801DBA98u, hle_memset);
        R(3) = R(29);
        R(4) = D_804297C8;
        R(5) = 4;
        BL(0x801DBAA8u, hle_memcpy);
        R(3) = R(29) + 16380;
        R(4) = D_804297D0;
        R(5) = 4;
        BL(0x801DBAB8u, hle_memcpy);
        R(0) = 8;
        gm_set_u16(R(29) + 6, R(0));
        R(4) = CONTROL_8;
        R(0) = gm_u8(CONTROL_15A);
        R(6) = FN_OPENCALLBACKFROMRELOAD;
        gm_set_u8(CONTROL_159, R(31));
        R(7) = CONTROL_94;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = 1;
        R(3) = R(30) + R(0);
        gm_set_u32(ITEMIDOFFSETTBLOFFSET, R(31));
        R(3) = gm_u32(R(3) + 356);
        gm_set_u32(ITEMNUMTOTAL, R(31));
        gm_set_u32(ITEMRESTSIZE, R(31));
        BL(0x801DBAF8u, hle_NANDPrivateOpenAsync);
    } else {
        R(3) = 0 - 128;
    }
}

/* 0x801DBB20 OpenCallbackFromReload - OpenCallbackFromReload(result, block): read the file
   called by: SCReloadConfFileAsync, fn_801DBD70 */
static void sc_open_callback_from_reload(GM_CTX) {
    I2_FN(0x801DBB20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = CONTROL;
        R(5) = 1;
        R(0) = gm_u8(CONTROL_15A);
        R(3) = CONTROL_8;
        gm_set_u8(CONTROL_159, R(5));
        R(7) = CONTROL_94;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = FN_READCALLBACKFROMRELOAD;
        R(5) = R(4) + R(0);
        R(4) = gm_u32(R(5) + 364);
        R(5) = gm_u32(R(5) + 372);
        BL(0x801DBB74u, hle_NANDWriteAsync);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) return;
    }
    R(3) = CONTROL;
    R(0) = gm_u8(CONTROL_15A);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) gm_set_u32(CONTROL_160, R(31));
    R(4) = 0;
    R(5) = CONTROL;
    R(0) = gm_u8(CONTROL_15A);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(5) + R(0);
    gm_set_u32(R(3) + 380, R(4));
    R(0) = gm_u8(CONTROL_159);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = CONTROL_8;
        R(4) = FN_801DBEA0;
        R(5) = CONTROL_94;
        BL(0x801DBBD0u, hle_fn_801D98C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) return;
    }
    BL(0x801DBBDCu, hle_fn_801DBD70);
}

/* 0x801DBBF0 ReadCallbackFromReload - ReadCallbackFromReload(result, block): close it
   called by: OpenCallbackFromReload */
static void sc_read_callback_from_reload(GM_CTX) {
    I2_FN(0x801DBBF0u);
    R(5) = CONTROL;
    NV_R(31, R(3));
    R(0) = gm_u8(CONTROL_15A);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(5) + R(0);
    R(0) = gm_u32(R(4) + 372);
    cr_cmp_u(ctx, 0, R(3), R(0));
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(4) + 380, R(3));
        R(0) = 0;
        R(3) = CONTROL_8;
        gm_set_u8(CONTROL_159, R(0));
        R(4) = FN_CLOSECALLBACKFROMRELOAD;
        R(5) = CONTROL_94;
        BL(0x801DBC44u, hle_fn_801D98C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) return;
    }
    R(3) = CONTROL;
    R(0) = gm_u8(CONTROL_15A);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(0) = 0 - 128;
        if (!CR_BIT(ctx, 2)) R(0) = R(31);
        R(3) = CONTROL;
        gm_set_u32(CONTROL_160, R(0));
    }
    R(4) = 0;
    R(5) = CONTROL;
    R(0) = gm_u8(CONTROL_15A);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(5) + R(0);
    gm_set_u32(R(3) + 380, R(4));
    R(0) = gm_u8(CONTROL_159);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = CONTROL_8;
        R(4) = FN_801DBEA0;
        R(5) = CONTROL_94;
        BL(0x801DBCB8u, hle_fn_801D98C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) return;
    }
    BL(0x801DBCC4u, hle_fn_801DBD70);
}

/* 0x801DBCE0 CloseCallbackFromReload - CloseCallbackFromReload(result, block): finish
   called by: ReadCallbackFromReload */
static void sc_close_callback_from_reload(GM_CTX) {
    I2_FN(0x801DBCE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = CONTROL;
        R(0) = gm_u8(CONTROL_15A);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) gm_set_u32(CONTROL_160, R(3));
        R(4) = 0;
        R(5) = CONTROL;
        R(0) = gm_u8(CONTROL_15A);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(5) + R(0);
        gm_set_u32(R(3) + 380, R(4));
        R(0) = gm_u8(CONTROL_159);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = CONTROL_8;
            R(4) = FN_801DBEA0;
            R(5) = CONTROL_94;
            BL(0x801DBD50u, hle_fn_801D98C0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) return;
        }
        BL(0x801DBD5Cu, hle_fn_801DBD70);
    } else {
        BL(0x801DBCF8u, hle_fn_801DBD70);
    }
}

/* 0x801DBD70 fn_801DBD70 - (by use) FinishFromReload: the status, a failed read cleared, the user's callback
   called by: CloseCallbackFromReload, OpenCallbackFromReload, ReadCallbackFromReload, fn_801DBEA0 */
static void sc_finish_from_reload(GM_CTX) {
    I2_FN(0x801DBD70u);
    NV_R(31, 0);
    NV_R(30, 0x801E0000u);
    NV_R(29, CONTROL);
    for (;;) {
        R(3) = gm_u8(CONTROL_15A);
        R(3) = R(3) + 1;
        gm_set_u8(CONTROL_15A, R(3));
        R(0) = R(3) & 0xFFu;
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 0)) break;
        R(0) = rotl32(R(3), 2) & 0x3FCu;
        gm_set_u8(CONTROL_159, R(31));
        R(3) = R(29) + R(0);
        R(4) = CONTROL_8;
        R(3) = gm_u32(R(3) + 356);
        R(6) = FN_OPENCALLBACKFROMRELOAD;
        R(7) = CONTROL_94;
        R(5) = 1;
        BL(0x801DBDD8u, hle_NANDPrivateOpenAsync);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
    }
    R(0) = gm_u32(CONTROL_160);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, gm_u32(CONTROL_16C));
        R(4) = 0;
        R(5) = 16384;
        R(3) = R(30);
        BL(0x801DBE0Cu, hle_memset);
        R(3) = R(30);
        R(4) = D_804297C8;
        R(5) = 4;
        BL(0x801DBE1Cu, hle_memcpy);
        R(3) = R(30) + 16380;
        R(4) = D_804297D0;
        R(5) = 4;
        BL(0x801DBE2Cu, hle_memcpy);
        R(0) = 8;
        gm_set_u16(R(30) + 6, R(0));
        NV_R(28, 3);
        R(0) = gm_u32(CONTROL_174);
        gm_set_u32(CONTROL_17C, R(0));
    } else {
        NV_R(28, 3);
    }
    R(3) = 0x80000000u;
    NV_R(30, 0);
    gm_set_u8(D_800038FF, R(30));
    NV_R(31, CONTROL);
    R(12) = gm_u32(CONTROL_15C);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(CONTROL_160);
        ctx->ctr = R(12);
        { ctx->lr = 0x801DBE6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(CONTROL_15C, R(30));
    }
    gm_set_u8(BGJOBSTATUS, R(28));
}

/* 0x801DBEB0 fn_801DBEB0 - (by use) the conf buffer checked: the magic, the item count, the offsets table
   called by: SCCheckStatus */
static void sc_parse_conf(GM_CTX) {
    I2_FN(0x801DBEB0u);
    R(0) = R(4) - 12;
    cr_cmp_u(ctx, 0, R(0), 0x3FF4u);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, D_803438B8);
    if (!CR_BIT(ctx, 1)) {
        NV_R(31, R(3) + R(4));
        R(0) = 37;
        gm_set_u32(D_8042AA5C, R(0));
        R(4) = D_804297C8;
        R(5) = 4;
        NV_R(31, R(31) - 4);
        BL(0x801DBEFCu, hle_memcmp__FPCvPCvUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = D_804297D0;
            R(5) = 4;
            BL(0x801DBF14u, hle_memcmp__FPCvPCvUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(26), 0x4000u);
                if (CR_BIT(ctx, 0)) {
                    { uint32_t a_ = R(26); R(22) = 0x4000u - a_; ctx->xer_ca = 0x4000u >= a_; }
                    R(3) = R(31);
                    R(5) = R(22);
                    R(4) = 0;
                    BL(0x801DBF38u, hle_memset);
                    NV_R(31, R(31) + R(22));
                    R(4) = D_804297D0;
                    R(3) = R(31);
                    R(5) = 4;
                    BL(0x801DBF4Cu, hle_memcpy);
                }
                R(0) = R(25) + 6;
                cr_cmp_u(ctx, 0, R(0), R(31));
                if (!CR_BIT(ctx, 1)) {
                    R(3) = gm_u8(R(25) + 4);
                    R(0) = 1;
                    NV_R(30, gm_u8(R(25) + 5));
                    NV_R(30, (rotl32(R(3), 8) & 0xFF00u) | (R(30) & ~0xFF00u));
                } else {
                    R(0) = 0;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(29, R(25) + 6);
                    R(0) = rotl32(R(30), 1) & 0xFFFFFFFEu;
                    R(3) = R(29) + R(0);
                    NV_R(23, 0);
                    R(0) = R(3) + 2;
                    NV_R(24, R(29));
                    NV_R(28, R(0) - R(25));
                    for (;;) {
                        cr_cmp_u(ctx, 0, R(23), R(30));
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                        cr_cmp_u(ctx, 0, R(28), R(26));
                        if (CR_BIT(ctx, 1)) {
                            R(3) = 2;
                            R(11) = R(1) + 96;
                            return;
                        }
                        R(0) = R(24) - R(25);
                        cr_cmp_u(ctx, 0, R(0), R(26));
                        if (CR_BIT(ctx, 1)) {
                            R(3) = 2;
                            R(11) = R(1) + 96;
                            return;
                        }
                        R(0) = gm_u16(R(24) + 0);
                        cr_cmp_u(ctx, 0, R(28), R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 2;
                            R(11) = R(1) + 96;
                            return;
                        }
                        R(3) = R(25) + R(28);
                        R(4) = R(1) + 8;
                        BL(0x801DBFC4u, hle_fn_801DC100);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 2;
                            R(11) = R(1) + 96;
                            return;
                        }
                        R(0) = gm_u32(R(1) + 36);
                        NV_R(24, R(24) + 2);
                        NV_R(23, R(23) + 1);
                        NV_R(28, R(28) + R(0));
                    }
                    cr_cmp_u(ctx, 0, R(28), R(26));
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = rotl32(R(23), 1) & 0xFFFFFFFEu;
                        R(0) = gm_u16(R(29) + R(0));
                        cr_cmp_u(ctx, 0, R(28), R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(31) - 72;
                            R(0) = R(25) + R(28);
                            cr_cmp_u(ctx, 0, R(0), R(3));
                            if (!CR_BIT(ctx, 1)) {
                                NV_R(28, R(3) - R(0));
                                R(5) = R(31) - R(3);
                                R(4) = 0;
                                BL(0x801DC01Cu, hle_memset);
                                R(0) = gm_u32(D_8042AA5C);
                                NV_R(31, R(31) - 2);
                                R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                                NV_R(26, R(27) + R(0));
                                for (;;) {
                                    cr_cmp_u(ctx, 0, R(27), R(26));
                                    if (!CR_BIT(ctx, 0)) break;
                                    NV_R(22, gm_u32(R(27) + 0));
                                    cr_cmp_s(ctx, 0, (int32_t)R(22), 0);
                                    if (CR_BIT(ctx, 2)) break;
                                    GM_LOOP();
                                    R(3) = R(22);
                                    BL(0x801DC038u, strlen_802DC69C);
                                    NV_R(21, R(3));
                                    NV_R(24, R(29));
                                    NV_R(23, 0);
                                    for (;;) {
                                        cr_cmp_u(ctx, 0, R(23), R(30));
                                        if (!CR_BIT(ctx, 0)) break;
                                        GM_LOOP();
                                        R(0) = gm_u16(R(24) + 0);
                                        R(4) = R(25) + R(0);
                                        R(0) = gm_u8(R(25) + R(0));
                                        R(3) = R(0) & 0x1Fu;
                                        R(0) = R(3) + 1;
                                        cr_cmp_u(ctx, 0, R(21), R(0));
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = R(22);
                                            R(5) = R(21);
                                            R(4) = R(4) + 1;
                                            BL(0x801DC074u, hle_memcmp__FPCvPCvUi);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                            if (CR_BIT(ctx, 2)) {
                                                R(0) = gm_u32(R(27) + 4);
                                                R(3) = rotl32(R(23), 1) & 0xFFFFFFFEu;
                                                R(3) = R(29) + R(3);
                                                R(0) = (uint32_t)-(int32_t)R(0);
                                                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                                                R(3) = R(3) - R(25);
                                                gm_set_u16(R(31) + R(0), R(3));
                                                break;
                                            }
                                        }
                                        NV_R(24, R(24) + 2);
                                        NV_R(23, R(23) + 1);
                                    }
                                    NV_R(27, R(27) + 8);
                                }
                                R(0) = R(31) - R(25);
                                gm_set_u32(ITEMIDOFFSETTBLOFFSET, R(0));
                                R(3) = 0;
                                gm_set_u32(ITEMNUMTOTAL, R(30));
                                gm_set_u32(ITEMRESTSIZE, R(28));
                                R(11) = R(1) + 96;
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
    R(3) = 2;
    R(11) = R(1) + 96;
}


/* ================================================================== SC: the items */

/* 0x801DC100 fn_801DC100 - (by use) __SCFindItem(name, type, out): an item by name, its data pointer and size
   called by: SCFindByteArrayItem, SCFindU32Item, SCReplaceByteArrayItem, fn_801DBEB0, fn_801DC990, fn_801DCA70, fn_801DCB50 */
static void sc_find_item(GM_CTX) {
    I2_FN(0x801DC100u);
    R(5) = 32;
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x801DC12Cu, hle_memset);
    R(0) = gm_u8(R(30) + 0);
    R(4) = R(30) + 1;
    R(3) = R(0) & 0x1Fu;
    R(6) = R(0) & 0xE0u;
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 20, R(4));
    R(3) = R(30) + R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 96);
    R(3) = R(3) + 1;
    gm_set_u32(R(31) + 12, R(0));
    gm_set_u32(R(31) + 24, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(31) + 16, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 224);
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(31) + 16, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(6), 128);
            if (CR_BIT(ctx, 2)) {
                R(0) = 2;
                gm_set_u32(R(31) + 16, R(0));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(6), 160);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 4;
                    gm_set_u32(R(31) + 16, R(0));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(6), 192);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 8;
                        gm_set_u32(R(31) + 16, R(0));
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 64);
                        if (CR_BIT(ctx, 2)) {
                            R(5) = gm_u8(R(3) + 0);
                            R(4) = R(3) + 1;
                            R(3) = gm_u32(R(31) + 28);
                            R(0) = R(5) + 1;
                            gm_set_u32(R(31) + 16, R(0));
                            R(0) = R(3) + 1;
                            gm_set_u32(R(31) + 24, R(4));
                            gm_set_u32(R(31) + 28, R(0));
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(6), 32);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(31) + 16);
                                R(0) = (uint32_t)-(int32_t)R(3);
                                R(0) = R(0) |R(3);
                                R(3) = rotl32(R(0), 1) & 0x1u;
                                return;
                            }
                            R(0) = gm_u8(R(3) + 0);
                            R(4) = R(3) + 2;
                            R(5) = gm_u8(R(3) + 1);
                            R(5) = (rotl32(R(0), 8) & 0xFF00u) | (R(5) & ~0xFF00u);
                            R(3) = gm_u32(R(31) + 28);
                            R(0) = R(5) + 1;
                            gm_set_u32(R(31) + 16, R(0));
                            R(0) = R(3) + 2;
                            gm_set_u32(R(31) + 24, R(4));
                            gm_set_u32(R(31) + 28, R(0));
                        }
                    }
                }
            }
        }
    }
    cr_cmp_u(ctx, 0, R(6), 0x40u);
    if (CR_BIT(ctx, 2)) {
        R(0) = 64;
        gm_set_u8(R(31) + 9, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(6), 0x20u);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u8(R(31) + 8, R(6));
            R(3) = R(31);
            R(4) = gm_u32(R(31) + 24);
            R(5) = gm_u32(R(31) + 16);
            BL(0x801DC23Cu, hle_memcpy);
        } else {
            R(0) = 64;
            gm_set_u8(R(31) + 9, R(0));
        }
    }
    R(3) = gm_u32(R(31) + 12);
    R(0) = gm_u32(R(31) + 16);
    R(4) = gm_u32(R(31) + 28);
    R(0) = R(3) + R(0);
    R(3) = R(0) + R(4);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 28, R(0));
    R(3) = gm_u32(R(31) + 16);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x801DC6A0 SCFindByteArrayItem - SCFindByteArrayItem(dst, size, id)
   called by: fn_801DD310, fn_801DD4F0, fn_801DD510, fn_801DD6E0, gm_sdk_sc.c */
static void sc_find_byte_array_item(GM_CTX) {
    I2_FN(0x801DC6A0u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, 0);
    BL(0x801DC6C8u, hle_OSDisableInterrupts);
    R(0) = 0;
    NV_R(30, R(3));
    cr_cmp_u(ctx, 0, R(27), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(D_8042AA5C);
        R(5) = CONFBUF;
        cr_cmp_u(ctx, 0, R(29), R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0;
        } else {
            R(3) = gm_u32(ITEMIDOFFSETTBLOFFSET);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(0) = (uint32_t)-(int32_t)R(29);
                R(3) = R(5) + R(3);
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(0) = gm_u16(R(3) + R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                } else {
                    R(0) = gm_u16(R(5) + R(0));
                    R(4) = R(1) + 8;
                    R(3) = R(5) + R(0);
                    BL(0x801DC720u, hle_fn_801DC100);
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(1) + 17);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(1) + 24);
                cr_cmp_u(ctx, 0, R(0), R(28));
                if (CR_BIT(ctx, 2)) {
                    R(4) = gm_u32(R(1) + 32);
                    R(3) = R(27);
                    R(5) = R(28);
                    BL(0x801DC758u, hle_memcpy);
                    NV_R(31, 1);
                }
            }
        }
    }
    R(3) = R(30);
    BL(0x801DC764u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 64;
    R(3) = R(31);
}

/* 0x801DC780 SCReplaceByteArrayItem - SCReplaceByteArrayItem(src, size, id): the item rewritten in the buffer, the buffer marked dirty
   called by: fn_801DD500, fn_801DD520 */
static void sc_replace_byte_array_item(GM_CTX) {
    I2_FN(0x801DC780u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, 0);
    BL(0x801DC7A8u, hle_OSDisableInterrupts);
    R(0) = 0;
    NV_R(30, R(3));
    cr_cmp_u(ctx, 0, R(27), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(D_8042AA5C);
        R(5) = CONFBUF;
        cr_cmp_u(ctx, 0, R(29), R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0;
        } else {
            R(3) = gm_u32(ITEMIDOFFSETTBLOFFSET);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(0) = (uint32_t)-(int32_t)R(29);
                R(3) = R(5) + R(3);
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(0) = gm_u16(R(3) + R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                } else {
                    R(0) = gm_u16(R(5) + R(0));
                    R(4) = R(1) + 8;
                    R(3) = R(5) + R(0);
                    BL(0x801DC800u, hle_fn_801DC100);
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(1) + 17);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(1) + 24);
                cr_cmp_u(ctx, 0, R(0), R(28));
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(1) + 32);
                    R(4) = R(27);
                    R(5) = R(28);
                    BL(0x801DC838u, hle_memcmp__FPCvPCvUi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(1) + 32);
                        R(4) = R(27);
                        R(5) = R(28);
                        BL(0x801DC850u, hle_memcpy);
                        R(0) = 1;
                        gm_set_u8(D_8042AA65, R(0));
                    }
                    NV_R(31, 1);
                    R(3) = R(30);
                    BL(0x801DC888u, hle_OSRestoreInterrupts);
                    R(11) = R(1) + 64;
                    R(3) = R(31);
                    return;
                }
            }
            R(3) = R(29);
            BL(0x801DC868u, fn_801DC280);
        }
        R(3) = R(29);
        R(5) = R(27);
        R(6) = R(28);
        R(4) = 64;
        BL(0x801DC87Cu, fn_801DC420);
        NV_R(31, R(3));
    }
    R(3) = R(30);
    BL(0x801DC888u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 64;
    R(3) = R(31);
}

/* 0x801DC8B0 SCFindU32Item - (by use) SCFindU8Item(dst, id) (the map's SCFindU32Item)
   called by: SCGetAspectRatio, SCGetLanguage, SCGetWpadSpeakerVolume, fn_801DD390, fn_801DD3F0, fn_801DD450, fn_801DD5A0, fn_801DD610, ... (9 in all) */
static void sc_find_u8_item(GM_CTX) {
    I2_FN(0x801DC8B0u);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x801DC8DCu, hle_OSDisableInterrupts);
    R(0) = gm_u32(D_8042AA5C);
    NV_R(31, R(3));
    cr_cmp_u(ctx, 0, R(29), R(0));
    R(5) = CONFBUF;
    if (!CR_BIT(ctx, 0)) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(ITEMIDOFFSETTBLOFFSET);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(0) = (uint32_t)-(int32_t)R(29);
            R(3) = R(5) + R(3);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(0) = gm_u16(R(3) + R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(0) = gm_u16(R(5) + R(0));
                R(4) = R(1) + 8;
                R(3) = R(5) + R(0);
                BL(0x801DC928u, hle_fn_801DC100);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(1) + 16);
        cr_cmp_u(ctx, 0, R(0), 0x60u);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(1) + 32);
            R(3) = R(28);
            R(5) = gm_u32(R(1) + 24);
            BL(0x801DC954u, hle_memcpy);
            NV_R(30, 1);
        }
    }
    R(3) = R(31);
    BL(0x801DC960u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801DC990 fn_801DC990 - (by use) SCFindS8Item(dst, id)
   called by: SCGetDisplayOffsetH */
static void sc_find_s8_item(GM_CTX) {
    I2_FN(0x801DC990u);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x801DC9BCu, hle_OSDisableInterrupts);
    R(0) = gm_u32(D_8042AA5C);
    NV_R(31, R(3));
    cr_cmp_u(ctx, 0, R(29), R(0));
    R(5) = CONFBUF;
    if (!CR_BIT(ctx, 0)) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(ITEMIDOFFSETTBLOFFSET);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(0) = (uint32_t)-(int32_t)R(29);
            R(3) = R(5) + R(3);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(0) = gm_u16(R(3) + R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(0) = gm_u16(R(5) + R(0));
                R(4) = R(1) + 8;
                R(3) = R(5) + R(0);
                BL(0x801DCA08u, hle_fn_801DC100);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(1) + 16);
        cr_cmp_u(ctx, 0, R(0), 0x60u);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(1) + 32);
            R(3) = R(28);
            R(5) = gm_u32(R(1) + 24);
            BL(0x801DCA34u, hle_memcpy);
            NV_R(30, 1);
        }
    }
    R(3) = R(31);
    BL(0x801DCA40u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801DCA70 fn_801DCA70 - (by use) SCFindU32Item(dst, id)
   called by: SCGetBtDpdSensibility, fn_801DD4B0 */
static void sc_find_u32_item(GM_CTX) {
    I2_FN(0x801DCA70u);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x801DCA9Cu, hle_OSDisableInterrupts);
    R(0) = gm_u32(D_8042AA5C);
    NV_R(31, R(3));
    cr_cmp_u(ctx, 0, R(29), R(0));
    R(5) = CONFBUF;
    if (!CR_BIT(ctx, 0)) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(ITEMIDOFFSETTBLOFFSET);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(0) = (uint32_t)-(int32_t)R(29);
            R(3) = R(5) + R(3);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(0) = gm_u16(R(3) + R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(0) = gm_u16(R(5) + R(0));
                R(4) = R(1) + 8;
                R(3) = R(5) + R(0);
                BL(0x801DCAE8u, hle_fn_801DC100);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(1) + 16);
        cr_cmp_u(ctx, 0, R(0), 0xA0u);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(1) + 32);
            R(3) = R(28);
            R(5) = gm_u32(R(1) + 24);
            BL(0x801DCB14u, hle_memcpy);
            NV_R(30, 1);
        }
    }
    R(3) = R(31);
    BL(0x801DCB20u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}


/* ================================================================== SC: the flush */

/* 0x801DCC60 fn_801DCC60 - (by use) the flush's end: OSWakeupThread on the control block's queue
   called by: fn_801DCC70 */
static void sc_flush_unlock(GM_CTX) {
    R(3) = CONTROL;
    hle_fn_801B5D80(ctx, base);
}

/* 0x801DCC70 fn_801DCC70 - (by use) SCFlushAsync(cb): a dirty buffer written back to SYSCONF in steps
   called by: WPADSaveConfig, fn_801F0B10, fn_801F1930, fn_801F1F70, fn_801F2650, fn_801F2D10, fn_801F63B0, gm_sdk_wpad.c */
static void sc_flush_async(GM_CTX) {
    I2_FN(0x801DCC70u);
    NV_R(30, R(3));
    NV_R(29, CONTROL);
    NV_R(28, CONTROL);
    BL(0x801DCCA0u, hle_OSDisableInterrupts);
    R(0) = gm_u8(BGJOBSTATUS);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 2)) R(0) = 2;
            R(12) = R(30);
            R(3) = R(0);
            ctx->ctr = R(12);
            { ctx->lr = 0x801DCE64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(31);
        BL(0x801DCE6Cu, hle_OSRestoreInterrupts);
    } else {
        R(0) = 0;
        R(3) = 1;
        cr_cmp_u(ctx, 0, R(30), R(0));
        gm_set_u8(BGJOBSTATUS, R(3));
        if (CR_BIT(ctx, 2)) NV_R(30, FN_801DCC60);
        R(0) = gm_u8(D_8042AA65);
        R(4) = 0;
        R(3) = 16384;
        gm_set_u32(R(28) + 388, R(30));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u32(R(28) + 392, R(4));
        gm_set_u8(R(28) + 345, R(4));
        gm_set_u32(R(28) + 396, R(3));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
        } else {
            R(0) = 1;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(30, 0);
            gm_set_u8(D_8042AA65, R(30));
            R(3) = D_8039A2E0;
            R(4) = CONFBUF;
            R(5) = 16384;
            BL(0x801DCD7Cu, hle_memcpy);
            R(3) = R(31);
            BL(0x801DCD84u, hle_OSRestoreInterrupts);
            NV_R(31, 0x801E0000u);
            gm_set_u8(R(28) + 344, R(30));
            R(3) = CONFFILENAME;
            R(4) = R(28) + 336;
            R(5) = FN_801DCE90;
            R(6) = R(28) + 148;
            BL(0x801DCDA4u, hle_fn_801DAEC0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(5) = CONTROL;
                R(3) = 2;
                R(0) = gm_u8(R(5) + 345);
                gm_set_u32(R(5) + 392, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 9;
                    gm_set_u8(R(5) + 344, R(0));
                    R(3) = R(5) + 8;
                    R(4) = FN_801DCE90;
                    R(5) = R(5) + 148;
                    BL(0x801DCDDCu, hle_fn_801D98C0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) return;
                }
                NV_R(29, CONTROL);
                R(0) = gm_u32(CONTROL_188);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(D_8042AA65, R(0));
                }
                R(12) = gm_u32(CONTROL_184);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, 0);
                    gm_set_u32(CONTROL_184, R(31));
                    R(3) = gm_u32(CONTROL_188);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801DCE1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u32(CONTROL);
                    cr_cmp_u(ctx, 0, R(0), R(31));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(29);
                        BL(0x801DCE30u, hle_fn_801B5D80);
                    }
                }
                R(0) = gm_u32(CONTROL_188);
                gm_set_u8(BGJOBSTATUS, R(0));
            }
        } else {
            R(3) = R(31);
            BL(0x801DCD0Cu, hle_OSRestoreInterrupts);
            NV_R(29, CONTROL);
            R(0) = gm_u32(CONTROL_188);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(D_8042AA65, R(0));
            }
            R(12) = gm_u32(CONTROL_184);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, 0);
                gm_set_u32(CONTROL_184, R(30));
                R(3) = gm_u32(CONTROL_188);
                ctx->ctr = R(12);
                { ctx->lr = 0x801DCD44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(CONTROL);
                cr_cmp_u(ctx, 0, R(0), R(30));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    BL(0x801DCD58u, hle_fn_801B5D80);
                }
            }
            R(0) = gm_u32(CONTROL_188);
            gm_set_u8(BGJOBSTATUS, R(0));
        }
    }
}

/* 0x801DCE90 fn_801DCE90 - (by use) the flush's NAND callback: the next step (status, delete, type, create dir, create, open, write, close)
   called by: fn_801DCC70, fn_801DCE90 */
static void sc_flush_callback(GM_CTX) {
    I2_FN(0x801DCE90u);
    R(7) = CONTROL;
    R(0) = gm_u8(CONTROL_158);
    cr_cmp_u(ctx, 0, R(0), 0x9u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = JUMPTABLE_803439E0;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x801DCED0u: {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int go1 = 0;
            if (!CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                R(0) = gm_u8(CONTROL_150);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (!CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    R(0) = 1;
                    gm_set_u8(CONTROL_158, R(0));
                    R(3) = CONFFILENAME;
                    R(4) = CONTROL_150;
                    R(5) = FN_801DCE90;
                    R(6) = CONTROL_94;
                    BL(0x801DCF08u, hle_NANDPrivateGetStatusAsync);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) return;
                }
            }
            if (go1) {
                R(0) = 2;
                gm_set_u8(R(7) + 344, R(0));
                R(3) = CONFFILENAME;
                R(5) = R(7) + 148;
                R(4) = FN_801DCE90;
                BL(0x801DCF48u, NANDPrivateDeleteAsync_801D8930);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            R(3) = 2;
            R(5) = CONTROL;
            R(0) = gm_u8(CONTROL_159);
            gm_set_u32(CONTROL_188, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 9;
                gm_set_u8(CONTROL_158, R(0));
                R(3) = CONTROL_8;
                R(4) = FN_801DCE90;
                R(5) = CONTROL_94;
                BL(0x801DD150u, hle_fn_801D98C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            NV_R(30, CONTROL);
            R(0) = gm_u32(CONTROL_188);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(D_8042AA65, R(0));
            }
            R(12) = gm_u32(CONTROL_184);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 0);
                gm_set_u32(CONTROL_184, R(31));
                R(3) = gm_u32(CONTROL_188);
                ctx->ctr = R(12);
                { ctx->lr = 0x801DD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(CONTROL);
                cr_cmp_u(ctx, 0, R(0), R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x801DD1A8u, hle_fn_801B5D80);
                }
            }
            R(0) = gm_u32(CONTROL_188);
            gm_set_u8(BGJOBSTATUS, R(0));
            break;
        }
        case 0x801DCF14u: {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int go2 = 0;
            if (!CR_BIT(ctx, 2)) {
                go2 = 1;
            } else {
                R(0) = gm_u8(CONTROL_157);
                cr_cmp_u(ctx, 0, R(0), 0x3Fu);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 6;
                    gm_set_u8(CONTROL_158, R(0));
                    R(4) = CONTROL_8;
                    R(3) = CONFFILENAME;
                    R(6) = FN_801DCE90;
                    R(7) = CONTROL_94;
                    R(5) = 2;
                    BL(0x801DD028u, hle_NANDPrivateOpenAsync);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) return;
                } else {
                    go2 = 1;
                }
            }
            if (go2) {
                R(0) = 2;
                gm_set_u8(R(7) + 344, R(0));
                R(3) = CONFFILENAME;
                R(5) = R(7) + 148;
                R(4) = FN_801DCE90;
                BL(0x801DCF48u, NANDPrivateDeleteAsync_801D8930);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            R(3) = 2;
            R(5) = CONTROL;
            R(0) = gm_u8(CONTROL_159);
            gm_set_u32(CONTROL_188, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 9;
                gm_set_u8(CONTROL_158, R(0));
                R(3) = CONTROL_8;
                R(4) = FN_801DCE90;
                R(5) = CONTROL_94;
                BL(0x801DD150u, hle_fn_801D98C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            NV_R(30, CONTROL);
            R(0) = gm_u32(CONTROL_188);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(D_8042AA65, R(0));
            }
            R(12) = gm_u32(CONTROL_184);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 0);
                gm_set_u32(CONTROL_184, R(31));
                R(3) = gm_u32(CONTROL_188);
                ctx->ctr = R(12);
                { ctx->lr = 0x801DD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(CONTROL);
                cr_cmp_u(ctx, 0, R(0), R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x801DD1A8u, hle_fn_801B5D80);
                }
            }
            R(0) = gm_u32(CONTROL_188);
            gm_set_u8(BGJOBSTATUS, R(0));
            break;
        }
        case 0x801DCF54u: {
            R(0) = 3;
            gm_set_u8(CONTROL_158, R(0));
            R(3) = D_802F6C80;
            R(4) = CONTROL_150;
            R(5) = FN_801DCE90;
            R(6) = CONTROL_94;
            BL(0x801DCF78u, hle_fn_801DAEC0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 2;
                R(5) = CONTROL;
                R(0) = gm_u8(CONTROL_159);
                gm_set_u32(CONTROL_188, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 9;
                    gm_set_u8(CONTROL_158, R(0));
                    R(3) = CONTROL_8;
                    R(4) = FN_801DCE90;
                    R(5) = CONTROL_94;
                    BL(0x801DD150u, hle_fn_801D98C0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) return;
                }
                NV_R(30, CONTROL);
                R(0) = gm_u32(CONTROL_188);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(D_8042AA65, R(0));
                }
                R(12) = gm_u32(CONTROL_184);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, 0);
                    gm_set_u32(CONTROL_184, R(31));
                    R(3) = gm_u32(CONTROL_188);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801DD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u32(CONTROL);
                    cr_cmp_u(ctx, 0, R(0), R(31));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(30);
                        BL(0x801DD1A8u, hle_fn_801B5D80);
                    }
                }
                R(0) = gm_u32(CONTROL_188);
                gm_set_u8(BGJOBSTATUS, R(0));
            }
            break;
        }
        case 0x801DCF84u: {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int go3 = 0;
            if (!CR_BIT(ctx, 2)) {
                go3 = 1;
            } else {
                R(0) = gm_u8(CONTROL_150);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 5;
                    gm_set_u8(CONTROL_158, R(0));
                    R(3) = CONFFILENAME;
                    R(7) = CONTROL_94;
                    R(6) = FN_801DCE90;
                    R(4) = 63;
                    R(5) = 0;
                    BL(0x801DCFF4u, fn_801D86E0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) return;
                } else {
                    go3 = 1;
                }
            }
            if (go3) {
                R(0) = 4;
                gm_set_u8(R(7) + 344, R(0));
                R(3) = D_802F6C80;
                R(7) = R(7) + 148;
                R(6) = FN_801DCE90;
                R(4) = 63;
                R(5) = 0;
                BL(0x801DCFC0u, fn_801D8D20);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            R(3) = 2;
            R(5) = CONTROL;
            R(0) = gm_u8(CONTROL_159);
            gm_set_u32(CONTROL_188, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 9;
                gm_set_u8(CONTROL_158, R(0));
                R(3) = CONTROL_8;
                R(4) = FN_801DCE90;
                R(5) = CONTROL_94;
                BL(0x801DD150u, hle_fn_801D98C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            NV_R(30, CONTROL);
            R(0) = gm_u32(CONTROL_188);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(D_8042AA65, R(0));
            }
            R(12) = gm_u32(CONTROL_184);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 0);
                gm_set_u32(CONTROL_184, R(31));
                R(3) = gm_u32(CONTROL_188);
                ctx->ctr = R(12);
                { ctx->lr = 0x801DD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(CONTROL);
                cr_cmp_u(ctx, 0, R(0), R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x801DD1A8u, hle_fn_801B5D80);
                }
            }
            R(0) = gm_u32(CONTROL_188);
            gm_set_u8(BGJOBSTATUS, R(0));
            break;
        }
        case 0x801DCFCCu: {
            R(0) = 5;
            gm_set_u8(CONTROL_158, R(0));
            R(3) = CONFFILENAME;
            R(7) = CONTROL_94;
            R(6) = FN_801DCE90;
            R(4) = 63;
            R(5) = 0;
            BL(0x801DCFF4u, fn_801D86E0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 2;
                R(5) = CONTROL;
                R(0) = gm_u8(CONTROL_159);
                gm_set_u32(CONTROL_188, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 9;
                    gm_set_u8(CONTROL_158, R(0));
                    R(3) = CONTROL_8;
                    R(4) = FN_801DCE90;
                    R(5) = CONTROL_94;
                    BL(0x801DD150u, hle_fn_801D98C0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) return;
                }
                NV_R(30, CONTROL);
                R(0) = gm_u32(CONTROL_188);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(D_8042AA65, R(0));
                }
                R(12) = gm_u32(CONTROL_184);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, 0);
                    gm_set_u32(CONTROL_184, R(31));
                    R(3) = gm_u32(CONTROL_188);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801DD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u32(CONTROL);
                    cr_cmp_u(ctx, 0, R(0), R(31));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(30);
                        BL(0x801DD1A8u, hle_fn_801B5D80);
                    }
                }
                R(0) = gm_u32(CONTROL_188);
                gm_set_u8(BGJOBSTATUS, R(0));
            }
            break;
        }
        case 0x801DD000u: {
            R(0) = 6;
            gm_set_u8(CONTROL_158, R(0));
            R(4) = CONTROL_8;
            R(3) = CONFFILENAME;
            R(6) = FN_801DCE90;
            R(7) = CONTROL_94;
            R(5) = 2;
            BL(0x801DD028u, hle_NANDPrivateOpenAsync);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 2;
                R(5) = CONTROL;
                R(0) = gm_u8(CONTROL_159);
                gm_set_u32(CONTROL_188, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 9;
                    gm_set_u8(CONTROL_158, R(0));
                    R(3) = CONTROL_8;
                    R(4) = FN_801DCE90;
                    R(5) = CONTROL_94;
                    BL(0x801DD150u, hle_fn_801D98C0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) return;
                }
                NV_R(30, CONTROL);
                R(0) = gm_u32(CONTROL_188);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(D_8042AA65, R(0));
                }
                R(12) = gm_u32(CONTROL_184);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, 0);
                    gm_set_u32(CONTROL_184, R(31));
                    R(3) = gm_u32(CONTROL_188);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801DD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u32(CONTROL);
                    cr_cmp_u(ctx, 0, R(0), R(31));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(30);
                        BL(0x801DD1A8u, hle_fn_801B5D80);
                    }
                }
                R(0) = gm_u32(CONTROL_188);
                gm_set_u8(BGJOBSTATUS, R(0));
            }
            break;
        }
        case 0x801DD034u: {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                R(0) = 7;
                gm_set_u8(CONTROL_159, R(3));
                R(3) = CONTROL_8;
                R(5) = gm_u32(CONTROL_18C);
                R(4) = D_8039A2E0;
                gm_set_u8(CONTROL_158, R(0));
                R(6) = FN_801DCE90;
                R(7) = CONTROL_94;
                BL(0x801DD06Cu, hle_fn_801D8B50);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            R(3) = 2;
            R(5) = CONTROL;
            R(0) = gm_u8(CONTROL_159);
            gm_set_u32(CONTROL_188, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 9;
                gm_set_u8(CONTROL_158, R(0));
                R(3) = CONTROL_8;
                R(4) = FN_801DCE90;
                R(5) = CONTROL_94;
                BL(0x801DD150u, hle_fn_801D98C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            NV_R(30, CONTROL);
            R(0) = gm_u32(CONTROL_188);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(D_8042AA65, R(0));
            }
            R(12) = gm_u32(CONTROL_184);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 0);
                gm_set_u32(CONTROL_184, R(31));
                R(3) = gm_u32(CONTROL_188);
                ctx->ctr = R(12);
                { ctx->lr = 0x801DD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(CONTROL);
                cr_cmp_u(ctx, 0, R(0), R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x801DD1A8u, hle_fn_801B5D80);
                }
            }
            R(0) = gm_u32(CONTROL_188);
            gm_set_u8(BGJOBSTATUS, R(0));
            break;
        }
        case 0x801DD078u: {
            R(0) = gm_u32(CONTROL_18C);
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(0) = 8;
                gm_set_u8(CONTROL_159, R(3));
                R(3) = CONTROL_8;
                R(5) = CONTROL_94;
                gm_set_u8(CONTROL_158, R(0));
                R(4) = FN_801DCE90;
                BL(0x801DD0A8u, hle_fn_801D98C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            R(3) = 2;
            R(5) = CONTROL;
            R(0) = gm_u8(CONTROL_159);
            gm_set_u32(CONTROL_188, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 9;
                gm_set_u8(CONTROL_158, R(0));
                R(3) = CONTROL_8;
                R(4) = FN_801DCE90;
                R(5) = CONTROL_94;
                BL(0x801DD150u, hle_fn_801D98C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) return;
            }
            NV_R(30, CONTROL);
            R(0) = gm_u32(CONTROL_188);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(D_8042AA65, R(0));
            }
            R(12) = gm_u32(CONTROL_184);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 0);
                gm_set_u32(CONTROL_184, R(31));
                R(3) = gm_u32(CONTROL_188);
                ctx->ctr = R(12);
                { ctx->lr = 0x801DD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(CONTROL);
                cr_cmp_u(ctx, 0, R(0), R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x801DD1A8u, hle_fn_801B5D80);
                }
            }
            R(0) = gm_u32(CONTROL_188);
            gm_set_u8(BGJOBSTATUS, R(0));
            break;
        }
        case 0x801DD0B4u: {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 2;
                R(5) = CONTROL;
                R(0) = gm_u8(CONTROL_159);
                gm_set_u32(CONTROL_188, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 9;
                    gm_set_u8(CONTROL_158, R(0));
                    R(3) = CONTROL_8;
                    R(4) = FN_801DCE90;
                    R(5) = CONTROL_94;
                    BL(0x801DD150u, hle_fn_801D98C0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) return;
                }
                NV_R(30, CONTROL);
                R(0) = gm_u32(CONTROL_188);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(D_8042AA65, R(0));
                }
                R(12) = gm_u32(CONTROL_184);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, 0);
                    gm_set_u32(CONTROL_184, R(31));
                    R(3) = gm_u32(CONTROL_188);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801DD194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u32(CONTROL);
                    cr_cmp_u(ctx, 0, R(0), R(31));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(30);
                        BL(0x801DD1A8u, hle_fn_801B5D80);
                    }
                }
                R(0) = gm_u32(CONTROL_188);
                gm_set_u8(BGJOBSTATUS, R(0));
            } else {
                NV_R(30, CONTROL);
                R(0) = gm_u32(CONTROL_188);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(D_8042AA65, R(0));
                }
                R(12) = gm_u32(CONTROL_184);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, 0);
                    gm_set_u32(CONTROL_184, R(31));
                    R(3) = gm_u32(CONTROL_188);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801DD0F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u32(CONTROL);
                    cr_cmp_u(ctx, 0, R(0), R(31));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(30);
                        BL(0x801DD10Cu, hle_fn_801B5D80);
                    }
                }
                R(0) = gm_u32(CONTROL_188);
                gm_set_u8(BGJOBSTATUS, R(0));
            }
            break;
        }
        case 0x801DD0BCu: {
            NV_R(30, CONTROL);
            R(0) = gm_u32(CONTROL_188);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(D_8042AA65, R(0));
            }
            R(12) = gm_u32(CONTROL_184);
            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 0);
                gm_set_u32(CONTROL_184, R(31));
                R(3) = gm_u32(CONTROL_188);
                ctx->ctr = R(12);
                { ctx->lr = 0x801DD0F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(CONTROL);
                cr_cmp_u(ctx, 0, R(0), R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x801DD10Cu, hle_fn_801B5D80);
                }
            }
            R(0) = gm_u32(CONTROL_188);
            gm_set_u8(BGJOBSTATUS, R(0));
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
}


/* ================================================================== SC: setting.txt */

/* 0x801DD6F0 fn_801DD6F0 - (by use) a value from setting.txt (0x80003800, encrypted): the key's text up to the end of line, 1 when found
   called by: SCGetProductArea, fn_801DD8F0, fn_801DD940 */
static void sc_setting_value(GM_CTX) {
    R(6) = 0x73B60000u;
    R(0) = 128;
    R(11) = R(6) - 9222;
    R(9) = 0;
    R(12) = 0;
    R(6) = 0;
    R(10) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(8) = R(10) + 0x80000000u;
        R(8) = gm_u8(R(8) + 14336);
        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
        if (!CR_BIT(ctx, 2)) {
            R(7) = gm_u8(R(3) + R(12));
            R(0) = R(8) ^R(11);
            R(8) = R(0) & 0xFFu;
            R(0) = (uint32_t)(int8_t)R(7);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(8), 0x3Du);
                if (CR_BIT(ctx, 2)) {
                    R(9) = 1;
                    break;
                }
            }
            R(7) = (uint32_t)(int8_t)R(7);
            R(0) = R(12) + 1;
            R(7) = R(8) ^R(7);
            R(7) = R(7) & 0xDFu;
            CR0(ctx, R(7));
            R(7) = cntlzw(R(7));
            R(7) = rotl32(R(7), 27) & 0x1u;
            R(7) = (uint32_t)-(int32_t)R(7);
            R(12) = R(0) &R(7);
        }
        R(10) = R(10) + 1;
        R(7) = rotl32(R(11), 1) & 0x1u;
        R(8) = R(10) + 0x80000000u;
        R(0) = rotl32(R(11), 1) & 0xFFFFFFFEu;
        R(8) = gm_u8(R(8) + 14336);
        R(11) = R(7) |R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
        if (!CR_BIT(ctx, 2)) {
            R(7) = gm_u8(R(3) + R(12));
            R(0) = R(8) ^R(11);
            R(8) = R(0) & 0xFFu;
            R(0) = (uint32_t)(int8_t)R(7);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(8), 0x3Du);
                if (CR_BIT(ctx, 2)) {
                    R(9) = 1;
                    break;
                }
            }
            R(7) = (uint32_t)(int8_t)R(7);
            R(0) = R(12) + 1;
            R(7) = R(8) ^R(7);
            R(7) = R(7) & 0xDFu;
            CR0(ctx, R(7));
            R(7) = cntlzw(R(7));
            R(7) = rotl32(R(7), 27) & 0x1u;
            R(7) = (uint32_t)-(int32_t)R(7);
            R(12) = R(0) &R(7);
        }
        R(7) = rotl32(R(11), 1) & 0x1u;
        R(0) = rotl32(R(11), 1) & 0xFFFFFFFEu;
        R(11) = R(7) |R(0);
        R(10) = R(10) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) break;
        GM_LOOP();
    }
    cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
    if (!CR_BIT(ctx, 2)) {
        R(10) = R(10) + 1;
        for (;;) {
            cr_cmp_u(ctx, 0, R(10), 0x100u);
            if (!CR_BIT(ctx, 0)) {
                R(3) = 0;
                return;
            }
            cr_cmp_u(ctx, 0, R(6), R(5));
            if (!CR_BIT(ctx, 0)) {
                R(3) = 0;
                return;
            }
            GM_LOOP();
            R(3) = R(10) + 0x80000000u;
            R(7) = rotl32(R(11), 1) & 0x1u;
            R(3) = gm_u8(R(3) + 14336);
            R(0) = rotl32(R(11), 1) & 0xFFFFFFFEu;
            R(11) = R(7) |R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) ^R(11);
                R(3) = R(0) & 0xFFu;
                cr_cmp_u(ctx, 0, R(3), 0xDu);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                } else {
                    cr_cmp_u(ctx, 0, R(3), 0xAu);
                    if (CR_BIT(ctx, 2)) R(3) = 0;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u8(R(4) + 0, R(3));
            R(6) = R(6) + 1;
            R(4) = R(4) + 1;
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
            R(10) = R(10) + 1;
        }
    }
    R(3) = 0;
}

/* 0x801DD8F0 fn_801DD8F0 - (by use) a 17-character setting.txt value into a static buffer, or 0
   called by: fn_801D0CF0, gm_sdk_dvd_mem.c */
static void sc_get_setting_17(GM_CTX) {
    I2_FN(0x801DD8F0u);
    R(3) = D_804297E0;
    R(5) = 17;
    NV_R(31, 0x803A0000u);
    R(4) = D_8039E2E0;
    BL(0x801DD914u, hle_fn_801DD6F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(3) = 0;
    if (!CR_BIT(ctx, 2)) R(3) = D_8039E2E0;
}


/* ================================================================== WPAD: the core */

/* 0x801DDD20 fn_801DDD20 - (by use) a remote's next queued output report sent (BTA_HhSendData), with its timestamp
   called by: fn_801DEB70, gm_sdk_wpad.c */
static void wpad_send_data(GM_CTX) {
    I2_FN(0x801DDD20u);
    R(0) = gm_u32(R(4) + 0);
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    NV_R(25, gm_u16(R(4) + 26));
    R(5) = D_8039E330;
    NV_R(24, R(4));
    NV_R(28, gm_u32(R(5) + R(3)));
    NV_R(27, R(0) & 0xFFu);
    NV_R(26, R(4) + 4);
    BL(0x801DDD5Cu, hle_OSDisableInterrupts);
    NV_R(29, gm_u8(R(28) + 2243));
    NV_R(31, R(3));
    R(4) = gm_u32(R(28) + 2236);
    R(0) = (uint32_t)(int8_t)R(29);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0 - 2;
        gm_set_u32(R(28) + 2236, R(0));
        cr_cmp_u(ctx, 0, R(27), 0x10u);
        R(3) = gm_u32(R(28) + 2260);
        R(0) = gm_u32(D_8042AAB8);
        NV_R(30, R(3) &R(0));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(27), 0x18u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(27), 22);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(27), 23);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 0;
                        gm_set_u32(R(28) + 2428, R(0));
                        R(0) = gm_u32(R(24) + 36);
                        gm_set_u32(R(28) + 2424, R(0));
                        R(0) = gm_u16(R(24) + 32);
                        gm_set_u16(R(28) + 2432, R(0));
                        R(0) = gm_u32(R(24) + 28);
                        gm_set_u32(R(28) + 2420, R(0));
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(27), 21);
                        if (CR_BIT(ctx, 2)) {
                            gm_set_u32(R(28) + 2236, R(4));
                            R(0) = 1;
                            R(3) = gm_u32(R(24) + 40);
                            gm_set_u32(R(28) + 2128, R(3));
                            gm_set_u8(R(28) + 2240, R(0));
                        } else {
                            R(0) = gm_u8(R(26) + 0);
                            R(0) = R(0) | 0x2u;
                            gm_set_u8(R(26) + 0, R(0));
                        }
                    }
                }
                R(0) = gm_u32(R(24) + 44);
                gm_set_u32(R(28) + 2204, R(0));
                gm_set_u8(R(28) + 2439, R(27));
                BL(0x801DDE2Cu, hle___OSGetSystemTime);
                R(6) = 0x80000000u;
                R(5) = 0;
                R(0) = gm_u32(D_800000F8);
                R(0) = rotl32(R(0), 31) & 0x7FFFFFFEu;
                { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(R(4)) + 0; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                gm_set_u32(R(28) + 2316, R(0));
                { uint64_t t_ = (uint64_t)(uint32_t)(R(5)) + (uint32_t)(R(3)) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                gm_set_u32(R(28) + 2312, R(0));
                gm_set_u8(R(28) + 2320, R(5));
            } else {
                gm_set_u32(R(28) + 2236, R(4));
                R(3) = gm_u8(R(28) + 2255);
                R(0) = R(3) - 1;
                gm_set_u8(R(28) + 2255, R(0));
            }
        } else {
            gm_set_u32(R(28) + 2236, R(4));
        }
        R(3) = R(31);
        BL(0x801DDE58u, hle_OSRestoreInterrupts);
        R(5) = R(27);
        R(3) = D_80343B28;
        R(4) = (uint32_t)(int8_t)R(29);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801DDE70u, hle_fn_801EA8F0);
        R(0) = R(25) + 18;
        R(3) = R(0) & 0xFFu;
        BL(0x801DDE7Cu, hle_fn_801F6FB0);
        R(4) = R(25) + 1;
        R(0) = 10;
        R(4) = R(4) & 0xFFu;
        gm_set_u16(R(3) + 2, R(4));
        NV_R(28, R(3) + 18);
        NV_R(24, R(3));
        gm_set_u16(R(3) + 4, R(0));
        R(4) = R(26);
        R(5) = R(25);
        R(3) = R(28) + 1;
        gm_set_u8(R(28) + 0, R(27));
        BL(0x801DDEACu, hle_memcpy);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(28) + 1);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(28) + 1, R(0));
        } else {
            R(0) = gm_u8(R(28) + 1);
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(28) + 1, R(0));
        }
        R(3) = R(29);
        R(4) = R(24);
        BL(0x801DDEDCu, hle_BTA_HhSendData);
    } else {
        BL(0x801DDD74u, hle_OSRestoreInterrupts);
    }
    R(11) = R(1) + 48;
}

/* 0x801DDF00 fn_801DDF00 - (by use) bookkeeping in a remote's block (the 5th argument, + 2253 .. + 2438)
   called by: fn_801DEB70 */
static void wpad_queue_report(GM_CTX) {
    R(0) = gm_u16(D_8042AA72);
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    R(7) = gm_u32(R(4) + R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(7) + 2436);
        R(3) = 0x66660000u;
        R(6) = gm_u8(R(7) + 2435);
        R(4) = R(3) + 26215;
        R(3) = (int32_t)R(0) * 100;
        R(0) = 100;
        R(5) = rotl32(R(6), 3) & 0xFFFFFFF8u;
        R(5) = R(5) + R(6);
        R(5) = R(5) & 0xFFFFu;
        R(3) = rotl32(R(3), 31) & 0xFFFFu;
        R(5) = R(5) + R(3);
        R(3) = R(5) & 0xFFFFu;
        R(3) = ((int64_t)(int32_t)R(4) * (int32_t)R(3)) >> 32;
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(3) = (uint32_t)(v_ >> 2); }
        R(4) = rotl32(R(3), 1) & 0x1u;
        R(3) = R(3) + R(4);
        R(5) = R(3) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(5), 0x64u);
        if (!CR_BIT(ctx, 1)) R(0) = R(5);
        gm_set_u8(R(7) + 2435, R(0));
        R(4) = 0;
        R(3) = R(0) & 0xFFFFu;
        gm_set_u16(R(7) + 2436, R(4));
        R(0) = gm_u8(R(7) + 2253);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(3), 0x4Bu);
            if (!CR_BIT(ctx, 0)) {
                cr_cmp_u(ctx, 0, R(3), 0x50u);
                if (CR_BIT(ctx, 0)) {
                    R(3) = gm_u8(R(7) + 2254);
                    R(0) = R(3) + 1;
                    gm_set_u8(R(7) + 2254, R(0));
                    R(0) = R(0) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (!CR_BIT(ctx, 0)) {
                        R(0) = 1;
                        gm_set_u8(R(7) + 2253, R(0));
                        gm_set_u8(R(7) + 2254, R(4));
                    }
                }
            } else {
                R(0) = 1;
                gm_set_u8(R(7) + 2253, R(0));
                gm_set_u8(R(7) + 2254, R(4));
            }
        } else {
            cr_cmp_u(ctx, 0, R(3), 0x55u);
            if (!CR_BIT(ctx, 1)) {
                cr_cmp_u(ctx, 0, R(3), 0x50u);
                if (CR_BIT(ctx, 1)) {
                    R(3) = gm_u8(R(7) + 2254);
                    R(0) = R(3) + 1;
                    gm_set_u8(R(7) + 2254, R(0));
                    R(0) = R(0) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x14u);
                    if (!CR_BIT(ctx, 0)) {
                        gm_set_u8(R(7) + 2253, R(4));
                        gm_set_u8(R(7) + 2254, R(4));
                    }
                }
            } else {
                gm_set_u8(R(7) + 2253, R(4));
                gm_set_u8(R(7) + 2254, R(4));
            }
        }
    }
}

/* 0x801DE010 fn_801DE010 - (by use) six halfwords of a remote's block (+ 2296) worked out from a report
   called by: fn_801DE9D0 */
static void wpad_parse_report(GM_CTX) {
    GM_FN(0x801DE010u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(10) = 0;
    R(0) = gm_u32(R(3) + 2232);
    cr_cmp_u(ctx, 0, R(0), 0xEu);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 41);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        int go1 = 0;
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), -7);
            if (CR_BIT(ctx, 2)) go1 = 1;
        }
        if (go1) {
            R(0) = gm_u8(R(5) + 41);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            int go2 = 0;
            if (CR_BIT(ctx, 2)) {
                go2 = 1;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), -7);
                if (CR_BIT(ctx, 2)) go2 = 1;
            }
            if (go2) {
                R(9) = (uint32_t)(int16_t)gm_u16(R(5) + 4);
                R(8) = (uint32_t)(int16_t)gm_u16(R(4) + 4);
                R(7) = gm_u16(R(4) + 0);
                R(0) = gm_u16(R(5) + 0);
                R(10) = R(8) - R(9);
                CR0(ctx, R(10));
                R(6) = R(0) - R(7);
                R(0) = R(7) - R(0);
                R(0) = R(6) |R(0);
                R(0) = rotl32(R(0), 1) & 0x1u;
                if (CR_BIT(ctx, 0)) R(10) = R(9) - R(8);
                R(9) = (uint32_t)(int16_t)gm_u16(R(5) + 2);
                R(6) = R(10) ^ 0xCu;
                R(8) = (uint32_t)(int16_t)gm_u16(R(4) + 2);
                { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(7) = (uint32_t)(v_ >> 1); }
                R(6) = R(6) &R(10);
                R(6) = R(7) - R(6);
                R(11) = R(8) - R(9);
                CR0(ctx, R(11));
                R(10) = rotl32(R(6), 1) & 0x1u;
                if (CR_BIT(ctx, 0)) R(11) = R(9) - R(8);
                R(9) = (uint32_t)(int16_t)gm_u16(R(5) + 6);
                R(6) = R(11) ^ 0xCu;
                R(8) = (uint32_t)(int16_t)gm_u16(R(4) + 6);
                { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(7) = (uint32_t)(v_ >> 1); }
                R(6) = R(6) &R(11);
                R(6) = R(7) - R(6);
                R(11) = R(8) - R(9);
                CR0(ctx, R(11));
                R(6) = rotl32(R(6), 1) & 0x1u;
                if (CR_BIT(ctx, 0)) R(11) = R(9) - R(8);
                R(7) = R(11) ^ 0xCu;
                R(6) = R(6) |R(10);
                { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(8) = (uint32_t)(v_ >> 1); }
                R(7) = R(7) &R(11);
                R(7) = R(8) - R(7);
                R(7) = rotl32(R(7), 1) & 0x1u;
                R(6) = R(7) |R(6);
                CR0(ctx, R(6));
                if (CR_BIT(ctx, 2)) {
                    R(6) = gm_u16(R(3) + 2302);
                    R(7) = gm_u16(D_80429800);
                    R(8) = R(6) + 1;
                    R(6) = divw((int32_t)R(8), (int32_t)R(7));
                    R(6) = (int32_t)R(6) * (int32_t)R(7);
                    R(6) = R(8) - R(6);
                    gm_set_u16(R(3) + 2302, R(6));
                    R(7) = R(6) & 0xFFFFu;
                    R(6) = gm_u16(D_80429800);
                    R(6) = R(6) - 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(6));
                    if (CR_BIT(ctx, 2)) {
                        R(6) = gm_u16(R(3) + 2296);
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(6) = R(6) - 1;
                            gm_set_u16(R(3) + 2296, R(6));
                        }
                    }
                    R(7) = 0;
                } else {
                    R(6) = gm_u16(R(3) + 2296);
                    R(6) = R(6) + 1;
                    gm_set_u16(R(3) + 2296, R(6));
                    R(7) = R(6) & 0xFFFFu;
                    R(6) = gm_u16(D_804297F8);
                    cr_cmp_u(ctx, 0, R(7), R(6));
                    if (!CR_BIT(ctx, 1)) {
                        R(7) = 0;
                    } else {
                        R(6) = 0;
                        gm_set_u16(R(3) + 2296, R(6));
                        R(7) = 1;
                        gm_set_u16(R(3) + 2302, R(6));
                    }
                }
                R(8) = (uint32_t)(int16_t)gm_u16(R(5) + 10);
                R(0) = R(0) |R(7);
                R(6) = (uint32_t)(int16_t)gm_u16(R(4) + 10);
                R(10) = R(0) & 0xFFu;
                R(9) = R(6) - R(8);
                CR0(ctx, R(9));
                if (CR_BIT(ctx, 0)) R(9) = R(8) - R(6);
                R(8) = (uint32_t)(int16_t)gm_u16(R(5) + 8);
                R(0) = R(9) ^ 0x2u;
                R(7) = (uint32_t)(int16_t)gm_u16(R(4) + 8);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(6) = (uint32_t)(v_ >> 1); }
                R(0) = R(0) &R(9);
                R(0) = R(6) - R(0);
                R(11) = R(7) - R(8);
                CR0(ctx, R(11));
                R(0) = rotl32(R(0), 1) & 0x1u;
                if (CR_BIT(ctx, 0)) R(11) = R(8) - R(7);
                R(9) = (uint32_t)(int16_t)gm_u16(R(5) + 16);
                R(6) = R(11) ^ 0x2u;
                R(8) = (uint32_t)(int16_t)gm_u16(R(4) + 16);
                { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(7) = (uint32_t)(v_ >> 1); }
                R(6) = R(6) &R(11);
                R(6) = R(7) - R(6);
                R(12) = R(8) - R(9);
                CR0(ctx, R(12));
                R(6) = rotl32(R(6), 1) & 0x1u;
                if (CR_BIT(ctx, 0)) R(12) = R(9) - R(8);
                R(11) = (uint32_t)(int16_t)gm_u16(R(5) + 18);
                R(7) = R(12) ^ 0x2u;
                R(9) = (uint32_t)(int16_t)gm_u16(R(4) + 18);
                { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(8) = (uint32_t)(v_ >> 1); }
                R(7) = R(7) &R(12);
                R(7) = R(8) - R(7);
                NV_R(29, R(9) - R(11));
                CR0(ctx, R(29));
                R(7) = rotl32(R(7), 1) & 0x1u;
                if (CR_BIT(ctx, 0)) NV_R(29, R(11) - R(9));
                R(12) = (uint32_t)(int16_t)gm_u16(R(5) + 24);
                R(8) = R(29) ^ 0x2u;
                R(11) = (uint32_t)(int16_t)gm_u16(R(4) + 24);
                { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(9) = (uint32_t)(v_ >> 1); }
                R(8) = R(8) &R(29);
                R(8) = R(9) - R(8);
                NV_R(29, R(11) - R(12));
                CR0(ctx, R(29));
                R(8) = rotl32(R(8), 1) & 0x1u;
                if (CR_BIT(ctx, 0)) NV_R(29, R(12) - R(11));
                NV_R(30, (uint32_t)(int16_t)gm_u16(R(5) + 26));
                R(9) = R(29) ^ 0x2u;
                R(12) = (uint32_t)(int16_t)gm_u16(R(4) + 26);
                { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(11) = (uint32_t)(v_ >> 1); }
                R(9) = R(9) &R(29);
                R(9) = R(11) - R(9);
                NV_R(29, R(12) - R(30));
                CR0(ctx, R(29));
                R(9) = rotl32(R(9), 1) & 0x1u;
                if (CR_BIT(ctx, 0)) NV_R(29, R(30) - R(12));
                NV_R(31, (uint32_t)(int16_t)gm_u16(R(5) + 32));
                R(11) = R(29) ^ 0x2u;
                NV_R(30, (uint32_t)(int16_t)gm_u16(R(4) + 32));
                { int32_t v_ = (int32_t)R(11); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(12) = (uint32_t)(v_ >> 1); }
                R(11) = R(11) &R(29);
                R(11) = R(12) - R(11);
                NV_R(28, R(30) - R(31));
                CR0(ctx, R(28));
                NV_R(29, rotl32(R(11), 1) & 0x1u);
                if (CR_BIT(ctx, 0)) NV_R(28, R(31) - R(30));
                NV_R(30, (uint32_t)(int16_t)gm_u16(R(5) + 34));
                R(11) = R(28) ^ 0x2u;
                NV_R(31, (uint32_t)(int16_t)gm_u16(R(4) + 34));
                { int32_t v_ = (int32_t)R(11); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(12) = (uint32_t)(v_ >> 1); }
                R(11) = R(11) &R(28);
                R(11) = R(12) - R(11);
                NV_R(28, R(31) - R(30));
                CR0(ctx, R(28));
                R(12) = rotl32(R(11), 1) & 0x1u;
                if (CR_BIT(ctx, 0)) NV_R(28, R(30) - R(31));
                R(6) = R(7) |R(6);
                R(11) = R(28) ^ 0x2u;
                R(0) = R(8) |R(0);
                R(6) = R(29) |R(6);
                { int32_t v_ = (int32_t)R(11); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(8) = (uint32_t)(v_ >> 1); }
                R(7) = R(11) &R(28);
                R(0) = R(9) |R(0);
                R(7) = R(8) - R(7);
                R(6) = R(12) |R(6);
                R(7) = rotl32(R(7), 1) & 0x1u;
                R(0) = R(6) |R(0);
                R(0) = R(7) |R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(8) = D_80429800;
                    R(7) = gm_u16(R(3) + 2304);
                    R(6) = gm_u16(R(8) + 2);
                    R(7) = R(7) + 1;
                    R(0) = divw((int32_t)R(7), (int32_t)R(6));
                    R(0) = (int32_t)R(0) * (int32_t)R(6);
                    R(0) = R(7) - R(0);
                    gm_set_u16(R(3) + 2304, R(0));
                    R(7) = R(0) & 0xFFFFu;
                    R(6) = gm_u16(R(8) + 2);
                    R(0) = R(6) - 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(6) = gm_u16(R(3) + 2298);
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = R(6) - 1;
                            gm_set_u16(R(3) + 2298, R(0));
                        }
                    }
                    R(6) = 0;
                } else {
                    R(7) = gm_u16(R(3) + 2298);
                    R(6) = D_804297F8;
                    R(0) = R(7) + 1;
                    gm_set_u16(R(3) + 2298, R(0));
                    R(7) = R(0) & 0xFFFFu;
                    R(0) = gm_u16(R(6) + 2);
                    cr_cmp_u(ctx, 0, R(7), R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(6) = 0;
                    } else {
                        R(0) = 0;
                        gm_set_u16(R(3) + 2298, R(0));
                        R(6) = 1;
                        gm_set_u16(R(3) + 2304, R(0));
                    }
                }
                R(0) = R(10) |R(6);
                R(10) = R(0) & 0xFFu;
            }
        }
    }
    R(0) = gm_u8(R(4) + 41);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(5) + 41);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(6) = gm_u32(R(3) + 2232);
            R(0) = R(6) - 3;
            cr_cmp_u(ctx, 0, R(0), 0xCu);
            if (!CR_BIT(ctx, 1)) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(6) = JUMPTABLE_80343B44;
                R(6) = gm_u32(R(6) + R(0));
                ctx->ctr = R(6);
                switch (ctx->ctr) {
                case 0x801DE3A0u: {
                    R(6) = (uint32_t)(int16_t)gm_u16(R(5) + 44);
                    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 44);
                    R(9) = R(0) - R(6);
                    CR0(ctx, R(9));
                    if (CR_BIT(ctx, 0)) R(9) = R(6) - R(0);
                    R(8) = (uint32_t)(int16_t)gm_u16(R(5) + 42);
                    R(0) = R(9) ^ 0xCu;
                    R(7) = (uint32_t)(int16_t)gm_u16(R(4) + 42);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(6) = (uint32_t)(v_ >> 1); }
                    R(0) = R(0) &R(9);
                    R(0) = R(6) - R(0);
                    R(11) = R(7) - R(8);
                    CR0(ctx, R(11));
                    R(9) = rotl32(R(0), 1) & 0x1u;
                    if (CR_BIT(ctx, 0)) R(11) = R(8) - R(7);
                    R(8) = (uint32_t)(int16_t)gm_u16(R(5) + 46);
                    R(0) = R(11) ^ 0xCu;
                    R(7) = (uint32_t)(int16_t)gm_u16(R(4) + 46);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(6) = (uint32_t)(v_ >> 1); }
                    R(0) = R(0) &R(11);
                    R(0) = R(6) - R(0);
                    R(11) = R(7) - R(8);
                    CR0(ctx, R(11));
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    if (CR_BIT(ctx, 0)) R(11) = R(8) - R(7);
                    R(6) = R(11) ^ 0xCu;
                    R(0) = R(0) |R(9);
                    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(7) = (uint32_t)(v_ >> 1); }
                    R(6) = R(6) &R(11);
                    R(6) = R(7) - R(6);
                    R(6) = rotl32(R(6), 1) & 0x1u;
                    R(0) = R(6) |R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(8) = D_80429800;
                        R(7) = gm_u16(R(3) + 2306);
                        R(6) = gm_u16(R(8) + 4);
                        R(7) = R(7) + 1;
                        R(0) = divw((int32_t)R(7), (int32_t)R(6));
                        R(0) = (int32_t)R(0) * (int32_t)R(6);
                        R(0) = R(7) - R(0);
                        gm_set_u16(R(3) + 2306, R(0));
                        R(7) = R(0) & 0xFFFFu;
                        R(6) = gm_u16(R(8) + 4);
                        R(0) = R(6) - 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(6) = gm_u16(R(3) + 2300);
                            cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = R(6) - 1;
                                gm_set_u16(R(3) + 2300, R(0));
                            }
                        }
                        R(6) = 0;
                    } else {
                        R(7) = gm_u16(R(3) + 2300);
                        R(6) = D_804297F8;
                        R(0) = R(7) + 1;
                        gm_set_u16(R(3) + 2300, R(0));
                        R(7) = R(0) & 0xFFFFu;
                        R(0) = gm_u16(R(6) + 4);
                        cr_cmp_u(ctx, 0, R(7), R(0));
                        if (!CR_BIT(ctx, 1)) {
                            R(6) = 0;
                        } else {
                            R(0) = 0;
                            gm_set_u16(R(3) + 2300, R(0));
                            R(6) = 1;
                            gm_set_u16(R(3) + 2306, R(0));
                        }
                    }
                    R(7) = gm_u8(R(5) + 48);
                    R(0) = R(10) |R(6);
                    R(3) = gm_u8(R(4) + 48);
                    R(10) = R(0) & 0xFFu;
                    R(7) = (uint32_t)(int8_t)R(7);
                    R(3) = (uint32_t)(int8_t)R(3);
                    R(6) = R(3) - R(7);
                    CR0(ctx, R(6));
                    if (CR_BIT(ctx, 0)) R(6) = R(7) - R(3);
                    R(5) = gm_u8(R(5) + 49);
                    R(0) = R(6) ^ 0x1u;
                    R(4) = gm_u8(R(4) + 49);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
                    R(0) = R(0) &R(6);
                    R(5) = (uint32_t)(int8_t)R(5);
                    R(4) = (uint32_t)(int8_t)R(4);
                    R(0) = R(3) - R(0);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    R(6) = R(4) - R(5);
                    CR0(ctx, R(6));
                    R(10) = R(10) |R(0);
                    if (CR_BIT(ctx, 0)) R(6) = R(5) - R(4);
                    R(0) = R(6) ^ 0x1u;
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
                    R(0) = R(0) &R(6);
                    R(0) = R(3) - R(0);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    R(10) = R(10) |R(0);
                    break;
                }
                case 0x801DE518u: {
                    R(0) = gm_u8(R(3) + 2242);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    if (CR_BIT(ctx, 2)) {
                        NV_R(28, 16);
                        R(0) = 32;
                        R(3) = 8;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                        if (CR_BIT(ctx, 2)) {
                            NV_R(28, 4);
                            R(0) = 4;
                            R(3) = 1;
                        } else {
                            NV_R(28, 1);
                            R(0) = 1;
                            R(3) = 1;
                        }
                    }
                    R(7) = (uint32_t)(int16_t)gm_u16(R(5) + 44);
                    R(9) = gm_u16(R(4) + 42);
                    R(11) = divw((int32_t)R(7), (int32_t)R(28));
                    R(7) = gm_u16(R(5) + 42);
                    R(6) = (uint32_t)(int16_t)gm_u16(R(4) + 44);
                    R(8) = R(7) - R(9);
                    R(7) = R(9) - R(7);
                    R(7) = R(8) |R(7);
                    R(8) = divw((int32_t)R(6), (int32_t)R(28));
                    R(6) = rotl32(R(7), 1) & 0x1u;
                    R(10) = R(10) |R(6);
                    R(12) = R(8) - R(11);
                    CR0(ctx, R(12));
                    if (CR_BIT(ctx, 0)) R(12) = R(11) - R(8);
                    R(7) = (uint32_t)(int16_t)gm_u16(R(5) + 46);
                    R(9) = R(12) ^ 0x1u;
                    R(6) = (uint32_t)(int16_t)gm_u16(R(4) + 46);
                    { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(8) = (uint32_t)(v_ >> 1); }
                    R(11) = divw((int32_t)R(7), (int32_t)R(28));
                    R(7) = R(9) &R(12);
                    R(7) = R(8) - R(7);
                    R(7) = rotl32(R(7), 1) & 0x1u;
                    R(10) = R(10) |R(7);
                    R(6) = divw((int32_t)R(6), (int32_t)R(28));
                    R(12) = R(6) - R(11);
                    CR0(ctx, R(12));
                    if (CR_BIT(ctx, 0)) R(12) = R(11) - R(6);
                    R(7) = (uint32_t)(int16_t)gm_u16(R(5) + 48);
                    R(9) = R(12) ^ 0x1u;
                    R(6) = (uint32_t)(int16_t)gm_u16(R(4) + 48);
                    { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(8) = (uint32_t)(v_ >> 1); }
                    R(11) = divw((int32_t)R(7), (int32_t)R(0));
                    R(7) = R(9) &R(12);
                    R(7) = R(8) - R(7);
                    R(7) = rotl32(R(7), 1) & 0x1u;
                    R(10) = R(10) |R(7);
                    R(6) = divw((int32_t)R(6), (int32_t)R(0));
                    R(12) = R(6) - R(11);
                    CR0(ctx, R(12));
                    if (CR_BIT(ctx, 0)) R(12) = R(11) - R(6);
                    R(7) = (uint32_t)(int16_t)gm_u16(R(5) + 50);
                    R(9) = R(12) ^ 0x1u;
                    R(6) = (uint32_t)(int16_t)gm_u16(R(4) + 50);
                    { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(8) = (uint32_t)(v_ >> 1); }
                    R(11) = divw((int32_t)R(7), (int32_t)R(0));
                    R(7) = R(9) &R(12);
                    R(7) = R(8) - R(7);
                    R(7) = rotl32(R(7), 1) & 0x1u;
                    R(10) = R(10) |R(7);
                    R(0) = divw((int32_t)R(6), (int32_t)R(0));
                    R(12) = R(0) - R(11);
                    CR0(ctx, R(12));
                    if (CR_BIT(ctx, 0)) R(12) = R(11) - R(0);
                    R(6) = gm_u8(R(5) + 52);
                    R(8) = R(12) ^ 0x1u;
                    R(0) = gm_u8(R(4) + 52);
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(7) = (uint32_t)(v_ >> 1); }
                    R(9) = divw((int32_t)R(6), (int32_t)R(3));
                    R(6) = R(8) &R(12);
                    R(6) = R(7) - R(6);
                    R(6) = rotl32(R(6), 1) & 0x1u;
                    R(10) = R(10) |R(6);
                    R(0) = divw((int32_t)R(0), (int32_t)R(3));
                    R(8) = R(0) - R(9);
                    CR0(ctx, R(8));
                    if (CR_BIT(ctx, 0)) R(8) = R(9) - R(0);
                    R(5) = gm_u8(R(5) + 53);
                    R(7) = R(8) ^ 0x1u;
                    R(0) = gm_u8(R(4) + 53);
                    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(6) = (uint32_t)(v_ >> 1); }
                    R(5) = divw((int32_t)R(5), (int32_t)R(3));
                    R(4) = R(7) &R(8);
                    R(4) = R(6) - R(4);
                    R(4) = rotl32(R(4), 1) & 0x1u;
                    R(10) = R(10) |R(4);
                    R(0) = divw((int32_t)R(0), (int32_t)R(3));
                    R(4) = R(0) - R(5);
                    CR0(ctx, R(4));
                    if (CR_BIT(ctx, 0)) R(4) = R(5) - R(0);
                    R(0) = R(4) ^ 0x1u;
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
                    R(0) = R(0) &R(4);
                    R(0) = R(3) - R(0);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    R(10) = R(10) |R(0);
                    break;
                }
                case 0x801DE6B4u: {
                    R(6) = gm_u16(R(4) + 42);
                    R(0) = gm_u16(R(5) + 42);
                    R(8) = gm_u8(R(5) + 44);
                    R(3) = R(0) - R(6);
                    R(0) = R(6) - R(0);
                    R(7) = gm_u8(R(4) + 44);
                    R(0) = R(3) |R(0);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    R(6) = R(7) - R(8);
                    CR0(ctx, R(6));
                    R(10) = R(10) |R(0);
                    if (CR_BIT(ctx, 0)) R(6) = R(8) - R(7);
                    R(0) = R(6) ^ 0x1u;
                    R(5) = gm_u8(R(5) + 45);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
                    R(4) = gm_u8(R(4) + 45);
                    R(0) = R(0) &R(6);
                    R(0) = R(3) - R(0);
                    R(6) = R(4) - R(5);
                    CR0(ctx, R(6));
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    R(10) = R(10) |R(0);
                    if (CR_BIT(ctx, 0)) R(6) = R(5) - R(4);
                    R(0) = R(6) ^ 0x1u;
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
                    R(0) = R(0) &R(6);
                    R(0) = R(3) - R(0);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    R(10) = R(10) |R(0);
                    break;
                }
                case 0x801DE72Cu: {
                    R(6) = gm_u16(R(5) + 44);
                    R(0) = gm_u16(R(4) + 44);
                    R(9) = R(0) - R(6);
                    CR0(ctx, R(9));
                    if (CR_BIT(ctx, 0)) R(9) = R(6) - R(0);
                    R(8) = gm_u16(R(5) + 42);
                    R(0) = R(9) ^ 0x32u;
                    R(7) = gm_u16(R(4) + 42);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(6) = (uint32_t)(v_ >> 1); }
                    R(0) = R(0) &R(9);
                    R(0) = R(6) - R(0);
                    R(11) = R(7) - R(8);
                    CR0(ctx, R(11));
                    R(9) = rotl32(R(0), 1) & 0x1u;
                    if (CR_BIT(ctx, 0)) R(11) = R(8) - R(7);
                    R(8) = gm_u16(R(5) + 46);
                    R(0) = R(11) ^ 0x32u;
                    R(7) = gm_u16(R(4) + 46);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(6) = (uint32_t)(v_ >> 1); }
                    R(0) = R(0) &R(11);
                    R(0) = R(6) - R(0);
                    R(12) = R(7) - R(8);
                    CR0(ctx, R(12));
                    R(11) = rotl32(R(0), 1) & 0x1u;
                    if (CR_BIT(ctx, 0)) R(12) = R(8) - R(7);
                    R(6) = gm_u16(R(5) + 48);
                    R(0) = R(12) ^ 0x32u;
                    R(5) = gm_u16(R(4) + 48);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (uint32_t)(v_ >> 1); }
                    R(0) = R(0) &R(12);
                    R(0) = R(4) - R(0);
                    R(7) = R(5) - R(6);
                    CR0(ctx, R(7));
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    if (CR_BIT(ctx, 0)) R(7) = R(6) - R(5);
                    R(4) = R(7) ^ 0x32u;
                    R(0) = R(0) |R(11);
                    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(5) = (uint32_t)(v_ >> 1); }
                    R(4) = R(4) &R(7);
                    R(0) = R(0) |R(9);
                    R(4) = R(5) - R(4);
                    R(4) = rotl32(R(4), 1) & 0x1u;
                    R(0) = R(4) |R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(6) = D_80429800;
                        R(5) = gm_u16(R(3) + 2306);
                        R(4) = gm_u16(R(6) + 4);
                        R(5) = R(5) + 1;
                        R(0) = divw((int32_t)R(5), (int32_t)R(4));
                        R(0) = (int32_t)R(0) * (int32_t)R(4);
                        R(0) = R(5) - R(0);
                        gm_set_u16(R(3) + 2306, R(0));
                        R(5) = R(0) & 0xFFFFu;
                        R(4) = gm_u16(R(6) + 4);
                        R(0) = R(4) - 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(4) = gm_u16(R(3) + 2300);
                            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = R(4) - 1;
                                gm_set_u16(R(3) + 2300, R(0));
                            }
                        }
                        R(4) = 0;
                    } else {
                        R(5) = gm_u16(R(3) + 2300);
                        R(4) = D_804297F8;
                        R(0) = R(5) + 1;
                        gm_set_u16(R(3) + 2300, R(0));
                        R(5) = R(0) & 0xFFFFu;
                        R(0) = gm_u16(R(4) + 4);
                        cr_cmp_u(ctx, 0, R(5), R(0));
                        if (!CR_BIT(ctx, 1)) {
                            R(4) = 0;
                        } else {
                            R(0) = 0;
                            gm_set_u16(R(3) + 2300, R(0));
                            R(4) = 1;
                            gm_set_u16(R(3) + 2306, R(0));
                        }
                    }
                    R(0) = R(10) |R(4);
                    R(10) = R(0) & 0xFFu;
                    break;
                }
                case 0x801DE868u: {
                    R(6) = gm_u8(R(4) + 70);
                    R(0) = gm_u8(R(5) + 70);
                    R(7) = gm_u16(R(5) + 68);
                    R(3) = R(0) - R(6);
                    R(0) = R(6) - R(0);
                    R(5) = gm_u16(R(4) + 68);
                    R(0) = R(3) |R(0);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    R(6) = R(5) - R(7);
                    CR0(ctx, R(6));
                    R(10) = R(10) |R(0);
                    if (CR_BIT(ctx, 0)) R(6) = R(7) - R(5);
                    R(3) = R(6) ^ 0x20u;
                    R(0) = 5;
                    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(5) = (uint32_t)(v_ >> 1); }
                    R(3) = R(3) &R(6);
                    R(3) = R(5) - R(3);
                    R(3) = rotl32(R(3), 1) & 0x1u;
                    R(10) = R(10) |R(3);
                    ctx->ctr = R(0);
                    for (;;) {
                        R(3) = gm_u16(R(4) + 54);
                        R(0) = gm_u16(R(4) + 42);
                        R(5) = R(0) - R(3);
                        CR0(ctx, R(5));
                        if (CR_BIT(ctx, 0)) R(5) = R(3) - R(0);
                        R(0) = R(5) ^ 0x20u;
                        R(4) = R(4) + 2;
                        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
                        R(0) = R(0) &R(5);
                        R(0) = R(3) - R(0);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        R(10) = R(10) |R(0);
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = R(10) & 0xFFu;
                            return;
                        }
                        GM_LOOP();
                    }
                    break;
                }
                case 0x801DE8ECu: {
                    break;
                }
                default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
                }
            }
        }
    }
    R(3) = R(10) & 0xFFu;
}

/* 0x801DE910 fn_801DE910 - (by use) a remote's block (+ 2321, + 2322) updated under disabled interrupts
   called by: fn_801DE9D0 */
static void wpad_check_report(GM_CTX) {
    I2_FN(0x801DE910u);
    R(6) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8039E330;
    R(8) = 0;
    R(7) = gm_u32(R(5) + R(6));
    R(3) = gm_u32(R(7) + 2232);
    R(0) = R(3) - 3;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u16(R(4) + 0);
        cr_cmp_u(ctx, 0, R(0), 0x1C10u);
        if (CR_BIT(ctx, 2)) R(8) = 1;
    }
    R(0) = R(3) - 6;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u16(R(4) + 0);
        cr_cmp_u(ctx, 0, R(0), 0x1C10u);
        if (CR_BIT(ctx, 2)) {
            R(8) = 1;
        } else {
            R(0) = gm_u16(R(4) + 42);
            cr_cmp_u(ctx, 0, R(0), 0x1450u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(4) + 41);
                R(0) = (uint32_t)(int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) R(8) = 1;
            }
        }
    }
    R(0) = gm_u16(R(7) + 2322);
    R(0) = R(0) + R(8);
    gm_set_u16(R(7) + 2322, R(0));
    R(0) = R(0) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x258u);
    if (CR_BIT(ctx, 1)) {
        NV_R(31, gm_u32(R(5) + R(6)));
        BL(0x801DE9A8u, hle_OSDisableInterrupts);
        R(0) = 0;
        gm_set_u8(R(31) + 2321, R(0));
        gm_set_u16(R(31) + 2322, R(0));
        BL(0x801DE9B8u, hle_OSRestoreInterrupts);
    }
}

/* 0x801DE9D0 fn_801DE9D0 - (by use) a remote's report handled (fn_801DE010, fn_801DE910), timed, the link checked
   called by: fn_801DEB70, gm_sdk_av.c */
static void wpad_receive(GM_CTX) {
    I2_FN(0x801DE9D0u);
    R(0) = gm_u8(D_8042AA74);
    NV_R(30, rotl32(R(3), 2) & 0xFFFFFFFCu);
    NV_R(25, R(3));
    NV_R(31, D_8039E330);
    cr_cmp_u(ctx, 0, R(0), 0x5u);
    NV_R(29, gm_u32(R(31) + R(30)));
    NV_R(28, 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x801DEA0Cu, hle_OSDisableInterrupts);
        R(0) = gm_u8(R(29) + 2248);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0xFFu;
        R(0) = (int32_t)R(0) * 96;
        R(4) = R(29) + R(0);
        NV_R(27, R(4) + 160);
        BL(0x801DEA28u, hle_OSRestoreInterrupts);
        R(3) = R(29);
        R(4) = R(27);
        R(5) = R(29) + 64;
        BL(0x801DEA38u, hle_fn_801DE010);
        NV_R(26, R(3));
        R(3) = R(25);
        R(4) = R(27);
        BL(0x801DEA48u, hle_fn_801DE910);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(D_8042AABE);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                BL(0x801DEA84u, hle___OSGetSystemTime);
                R(6) = gm_u32(R(29) + 2292);
                R(5) = 0x80000000u;
                R(0) = gm_u32(D_800000F8);
                R(5) = 0;
                { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(4)) + 1; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                R(7) = gm_u32(R(29) + 2288);
                R(6) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                { uint64_t t_ = (uint64_t)(uint32_t)(~R(7)) + (uint32_t)(R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                BL(0x801DEAA8u, hle___div2i);
                R(0) = gm_u8(D_8042AABE);
                R(0) = (int32_t)R(0) * 60;
                cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
                if (CR_BIT(ctx, 1)) {
                    NV_R(26, gm_u32(R(31) + R(30)));
                    BL(0x801DEAC0u, hle_OSDisableInterrupts);
                    NV_R(26, gm_u32(R(26) + 2236));
                    BL(0x801DEAC8u, hle_OSRestoreInterrupts);
                    cr_cmp_s(ctx, 0, (int32_t)R(26), -1);
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(26, gm_u32(R(31) + R(30)));
                        BL(0x801DEAD8u, hle_OSDisableInterrupts);
                        NV_R(26, gm_u8(R(26) + 2243));
                        BL(0x801DEAE0u, hle_OSRestoreInterrupts);
                        R(3) = R(26);
                        BL(0x801DEAE8u, hle__WUDGetDevAddr);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(1) + 8;
                            R(4) = 0;
                            R(5) = 6;
                            BL(0x801DEB14u, hle_memset);
                        } else {
                            R(4) = R(3);
                            R(3) = R(1) + 8;
                            R(5) = 6;
                            BL(0x801DEB00u, hle_memcpy);
                        }
                        R(3) = R(1) + 8;
                        BL(0x801DEB1Cu, hle_btm_remove_acl);
                    }
                }
            }
        } else {
            NV_R(28, 1);
            BL(0x801DEA58u, hle___OSGetSystemTime);
            gm_set_u32(R(29) + 2292, R(4));
            R(4) = R(27);
            R(5) = 96;
            gm_set_u32(R(29) + 2288, R(3));
            R(3) = R(29) + 64;
            BL(0x801DEA70u, hle_memcpy);
        }
        R(0) = gm_u8(R(29) + 105);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), -7);
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(27);
                R(3) = R(29) + 64;
                R(5) = 96;
                BL(0x801DEB40u, hle_memcpy);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (!CR_BIT(ctx, 2)) BL(0x801DEB4Cu, hle_fn_801BE470);
    }
    R(11) = R(1) + 48;
}

/* 0x801DEB70 fn_801DEB70 - (by use) WPAD's periodic manager (run on its own stack): WUD's state, the SC settings, each remote
   called by: fn_801DF550, gm_sdk_wpad.c */
static void wpad_manage(GM_CTX) {
    I2_FN(0x801DEB70u);
    NV_R(18, D_80343A68);
    BL(0x801DEB90u, hle_WUDGetStatus);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if (CR_BIT(ctx, 2)) {
        NV_R(17, gm_u32(D_804297F4));
        cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
        if (CR_BIT(ctx, 0)) {
            R(0) = 0;
        } else {
            R(3) = gm_u32(D_8042AA84);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(D_8042AA84, R(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = D_80343B78;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801DEC00u, hle_fn_801EA8F0);
                BL(0x801DEC04u, hle_fn_801FD2A4);
                R(3) = D_8039E300;
                BL(0x801DEC10u, hle_fn_801AB640);
                R(3) = 0;
                BL(0x801DEC18u, hle_fn_801F3B90);
                R(3) = R(17);
                BL(0x801DEC20u, hle_fn_801F3310);
            }
            R(0) = 1;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(D_8042AA76);
            cr_cmp_u(ctx, 0, R(0), 0xEA60u);
            if (CR_BIT(ctx, 2)) {
                NV_R(17, 0x80000000u);
                R(4) = 1;
                R(3) = D_800031A2;
                BL(0x801DEC50u, hle_DCInvalidateRange);
                R(3) = D_80343B78_18;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801DEC5Cu, hle_fn_801EA8F0);
                R(4) = gm_u8(D_800031A2);
                R(3) = D_80343B78_40;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801DEC6Cu, hle_fn_801EA8F0);
                R(3) = gm_u8(D_8042AAB4);
                R(0) = gm_u8(D_800031A2);
                R(3) = (uint32_t)(int8_t)R(3);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (!CR_BIT(ctx, 2)) {
                    BL(0x801DEC84u, hle_OSDisableInterrupts);
                    R(0) = gm_u8(D_800031A2);
                    gm_set_u8(D_8042AAB4, R(0));
                    BL(0x801DEC90u, hle_OSRestoreInterrupts);
                    R(0) = gm_u8(D_8042AAB4);
                    R(3) = (uint32_t)(int8_t)R(0);
                    BL(0x801DEC9Cu, hle_fn_801F3AA0);
                }
            }
            BL(0x801DECA0u, hle_SCCheckStatus);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                BL(0x801DECACu, hle_fn_801F63B0);
                R(0) = gm_u8(D_8042AAB6);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    BL(0x801DECBCu, hle_SCGetBtDpdSensibility);
                    R(0) = R(3) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (CR_BIT(ctx, 0)) R(0) = 1;
                    cr_cmp_u(ctx, 0, R(0), 0x5u);
                    if (CR_BIT(ctx, 1)) R(0) = 5;
                    gm_set_u8(D_8042AABD, R(0));
                    BL(0x801DECE0u, hle_fn_801DD610);
                    R(3) = R(3) & 0xFFu;
                    R(0) = R(3) - 1;
                    R(0) = cntlzw(R(0));
                    R(0) = rotl32(R(0), 27) & 0xFFu;
                    gm_set_u8(D_8042AABC, R(0));
                    BL(0x801DECF8u, hle_fn_801DD5A0);
                    R(3) = R(3) & 0xFFu;
                    R(0) = R(3) - 1;
                    R(0) = cntlzw(R(0));
                    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                    gm_set_u32(D_8042AAB8, R(0));
                    BL(0x801DED10u, hle_fn_801DD670);
                    R(0) = R(3) & 0xFFu;
                    CR0(ctx, R(0));
                    R(4) = R(3);
                    if (CR_BIT(ctx, 2)) R(4) = 0;
                    R(0) = R(3) & 0xFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x7Fu);
                    if (!CR_BIT(ctx, 0)) R(4) = 127;
                    R(0) = 0;
                    gm_set_u8(D_8042AAB7, R(4));
                    gm_set_u8(D_8042AAB6, R(0));
                }
            }
            NV_R(20, 0);
            NV_R(23, D_8039E330);
            NV_R(22, D_8042AA78);
            NV_R(21, D_8042AA7C);
            NV_R(28, 0x80000000u);
            NV_R(29, 0);
            NV_R(30, 16);
            NV_R(31, 1);
            for (;;) {
                NV_R(24, gm_u32(R(23) + 0));
                R(0) = gm_u32(R(24) + 2264);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(22) + 0);
                    NV_R(26, 0);
                    cr_cmp_u(ctx, 0, R(0), 0x5u);
                    if (CR_BIT(ctx, 2)) {
                        BL(0x801DED84u, hle_OSDisableInterrupts);
                        R(4) = gm_u8(R(24) + 1516);
                        R(0) = gm_u8(R(24) + 1517);
                        R(0) = R(0) - R(4);
                        NV_R(17, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(17));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(24) + 1524);
                            R(0) = R(17) + R(0);
                            NV_R(17, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801DEDA8u, hle_OSRestoreInterrupts);
                        cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                        if (!CR_BIT(ctx, 2)) {
                            BL(0x801DEDBCu, hle_OSDisableInterrupts);
                            R(0) = gm_u8(R(24) + 1516);
                            NV_R(17, R(3));
                            R(4) = gm_u32(R(24) + 1520);
                            R(3) = R(1) + 264;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(5) = 48;
                            R(0) = (int32_t)R(0) * 48;
                            R(4) = R(4) + R(0);
                            BL(0x801DEDE0u, hle_memcpy);
                            R(3) = R(17);
                            BL(0x801DEDE8u, hle_OSRestoreInterrupts);
                            R(0) = 1;
                        } else {
                            R(0) = 0;
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(1) + 264);
                            cr_cmp_u(ctx, 0, R(0), 0x12u);
                            int go1 = 0;
                            if (CR_BIT(ctx, 2)) {
                                go1 = 1;
                            } else {
                                R(0) = gm_u32(R(24) + 2112);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (!CR_BIT(ctx, 2)) go1 = 1;
                            }
                            if (go1) {
                                NV_R(17, gm_u32(R(1) + 264));
                                R(12) = gm_u32(R(1) + 268);
                                R(11) = gm_u32(R(1) + 272);
                                R(10) = gm_u32(R(1) + 276);
                                R(9) = gm_u32(R(1) + 280);
                                R(8) = gm_u32(R(1) + 284);
                                R(7) = gm_u32(R(1) + 288);
                                R(6) = gm_u32(R(1) + 292);
                                R(5) = gm_u32(R(1) + 296);
                                R(4) = gm_u32(R(1) + 300);
                                R(3) = gm_u32(R(1) + 304);
                                R(0) = gm_u32(R(1) + 308);
                                gm_set_u32(R(1) + 312, R(17));
                                NV_R(27, gm_u32(R(23) + 0));
                                gm_set_u32(R(1) + 316, R(12));
                                gm_set_u32(R(1) + 320, R(11));
                                gm_set_u32(R(1) + 324, R(10));
                                gm_set_u32(R(1) + 328, R(9));
                                gm_set_u32(R(1) + 332, R(8));
                                gm_set_u32(R(1) + 336, R(7));
                                gm_set_u32(R(1) + 340, R(6));
                                gm_set_u32(R(1) + 344, R(5));
                                gm_set_u32(R(1) + 348, R(4));
                                gm_set_u32(R(1) + 352, R(3));
                                gm_set_u32(R(1) + 356, R(0));
                                BL(0x801DEE74u, hle_OSDisableInterrupts);
                                R(0) = gm_u8(R(27) + 2240);
                                NV_R(17, R(3));
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(18, gm_u32(R(23) + 0));
                                    BL(0x801DEE94u, hle_OSDisableInterrupts);
                                    NV_R(25, gm_u32(R(18) + 2236));
                                    BL(0x801DEE9Cu, hle_OSRestoreInterrupts);
                                } else {
                                    NV_R(25, 0 - 2);
                                }
                                R(3) = R(17);
                                BL(0x801DEEA4u, hle_OSRestoreInterrupts);
                                cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(19, gm_u32(R(1) + 312));
                                    R(3) = R(20);
                                    NV_R(18, gm_u32(R(1) + 316));
                                    R(4) = R(1) + 360;
                                    NV_R(17, gm_u32(R(1) + 320));
                                    R(12) = gm_u32(R(1) + 324);
                                    R(11) = gm_u32(R(1) + 328);
                                    R(10) = gm_u32(R(1) + 332);
                                    R(9) = gm_u32(R(1) + 336);
                                    R(8) = gm_u32(R(1) + 340);
                                    R(7) = gm_u32(R(1) + 344);
                                    R(6) = gm_u32(R(1) + 348);
                                    R(5) = gm_u32(R(1) + 352);
                                    R(0) = gm_u32(R(1) + 356);
                                    gm_set_u32(R(1) + 360, R(19));
                                    gm_set_u32(R(1) + 364, R(18));
                                    gm_set_u32(R(1) + 368, R(17));
                                    gm_set_u32(R(1) + 372, R(12));
                                    gm_set_u32(R(1) + 376, R(11));
                                    gm_set_u32(R(1) + 380, R(10));
                                    gm_set_u32(R(1) + 384, R(9));
                                    gm_set_u32(R(1) + 388, R(8));
                                    gm_set_u32(R(1) + 392, R(7));
                                    gm_set_u32(R(1) + 396, R(6));
                                    gm_set_u32(R(1) + 400, R(5));
                                    gm_set_u32(R(1) + 404, R(0));
                                    BL(0x801DEF18u, hle_fn_801DDD20);
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(25), -2);
                                if (CR_BIT(ctx, 2)) {
                                    BL(0x801DEF24u, hle___OSGetSystemTime);
                                    R(6) = gm_u32(R(27) + 2316);
                                    R(5) = 0;
                                    R(0) = gm_u32(D_800000F8);
                                    { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(4)) + 1; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                                    R(7) = gm_u32(R(27) + 2312);
                                    R(6) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                                    { uint64_t t_ = (uint64_t)(uint32_t)(~R(7)) + (uint32_t)(R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                                    BL(0x801DEF44u, hle___div2i);
                                    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                                    if (CR_BIT(ctx, 1)) {
                                        R(0) = gm_u8(D_8042AABE);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                        if (!CR_BIT(ctx, 2)) {
                                            BL(0x801DEF5Cu, hle___OSGetSystemTime);
                                            gm_set_u32(R(27) + 2316, R(4));
                                            gm_set_u32(R(27) + 2312, R(3));
                                            NV_R(17, gm_u32(R(23) + 0));
                                            BL(0x801DEF6Cu, hle_OSDisableInterrupts);
                                            NV_R(17, gm_u32(R(17) + 2236));
                                            BL(0x801DEF74u, hle_OSRestoreInterrupts);
                                            cr_cmp_s(ctx, 0, (int32_t)R(17), -1);
                                            if (!CR_BIT(ctx, 2)) {
                                                NV_R(17, gm_u32(R(23) + 0));
                                                BL(0x801DEF84u, hle_OSDisableInterrupts);
                                                NV_R(17, gm_u8(R(17) + 2243));
                                                BL(0x801DEF8Cu, hle_OSRestoreInterrupts);
                                                R(3) = R(17);
                                                BL(0x801DEF94u, hle__WUDGetDevAddr);
                                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                                if (CR_BIT(ctx, 2)) {
                                                    R(3) = R(1) + 16;
                                                    R(4) = 0;
                                                    R(5) = 6;
                                                    BL(0x801DEFC0u, hle_memset);
                                                } else {
                                                    R(4) = R(3);
                                                    R(3) = R(1) + 16;
                                                    R(5) = 6;
                                                    BL(0x801DEFACu, hle_memcpy);
                                                }
                                                R(3) = R(1) + 16;
                                                BL(0x801DEFC8u, hle_btm_remove_acl);
                                            }
                                        }
                                    }
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                                if (CR_BIT(ctx, 2)) {
                                    BL(0x801DEFD4u, hle_OSDisableInterrupts);
                                    NV_R(27, R(3));
                                    BL(0x801DEFDCu, hle_OSDisableInterrupts);
                                    R(4) = gm_u8(R(24) + 1516);
                                    R(0) = gm_u8(R(24) + 1517);
                                    R(0) = R(0) - R(4);
                                    NV_R(17, (uint32_t)(int8_t)R(0));
                                    CR0(ctx, R(17));
                                    if (CR_BIT(ctx, 0)) {
                                        R(0) = gm_u32(R(24) + 1524);
                                        R(0) = R(17) + R(0);
                                        NV_R(17, (uint32_t)(int8_t)R(0));
                                    }
                                    BL(0x801DF000u, hle_OSRestoreInterrupts);
                                    cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(0) = gm_u8(R(24) + 1516);
                                        R(4) = 0;
                                        R(3) = gm_u32(R(24) + 1520);
                                        R(5) = 48;
                                        R(0) = (uint32_t)(int8_t)R(0);
                                        R(0) = (int32_t)R(0) * 48;
                                        R(3) = R(3) + R(0);
                                        BL(0x801DF034u, hle_memset);
                                        R(0) = gm_u8(R(24) + 1516);
                                        R(3) = R(27);
                                        R(4) = gm_u32(R(24) + 1524);
                                        R(6) = (uint32_t)(int8_t)R(0);
                                        R(4) = R(4) - 1;
                                        R(5) = R(6) - R(4);
                                        R(0) = R(6) + 1;
                                        R(4) = R(4) - R(6);
                                        R(4) = ~(R(5) | R(4));
                                        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                                        R(0) = R(0) & ~R(4);
                                        gm_set_u8(R(24) + 1516, R(0));
                                        BL(0x801DF068u, hle_OSRestoreInterrupts);
                                    } else {
                                        R(3) = R(27);
                                        BL(0x801DF010u, hle_OSRestoreInterrupts);
                                    }
                                    NV_R(26, 1);
                                    gm_set_u8(R(22) + 0, R(29));
                                }
                            }
                        }
                    }
                    R(3) = gm_u8(R(22) + 0);
                    cr_cmp_u(ctx, 0, R(3), 0x5u);
                    R(0) = R(3) + 1;
                    if (CR_BIT(ctx, 2)) R(0) = R(3);
                    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                    gm_set_u8(R(22) + 0, R(0));
                    NV_R(25, gm_u32(R(23) + 0));
                    if (CR_BIT(ctx, 2)) {
                        BL(0x801DF0A0u, hle_OSDisableInterrupts);
                        R(4) = gm_u8(R(25) + 352);
                        R(0) = gm_u8(R(25) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(17, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(17));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(25) + 360);
                            R(0) = R(17) + R(0);
                            NV_R(17, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801DF0C4u, hle_OSRestoreInterrupts);
                        cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                        if (!CR_BIT(ctx, 2)) {
                            BL(0x801DF0D8u, hle_OSDisableInterrupts);
                            R(0) = gm_u8(R(25) + 352);
                            NV_R(17, R(3));
                            R(4) = gm_u32(R(25) + 356);
                            R(3) = R(1) + 120;
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(5) = 48;
                            R(0) = (int32_t)R(0) * 48;
                            R(4) = R(4) + R(0);
                            BL(0x801DF0FCu, hle_memcpy);
                            R(3) = R(17);
                            BL(0x801DF104u, hle_OSRestoreInterrupts);
                            R(0) = 1;
                        } else {
                            R(0) = 0;
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 0;
                        } else {
                            NV_R(17, gm_u32(R(1) + 120));
                            R(12) = gm_u32(R(1) + 124);
                            R(11) = gm_u32(R(1) + 128);
                            R(10) = gm_u32(R(1) + 132);
                            R(9) = gm_u32(R(1) + 136);
                            R(8) = gm_u32(R(1) + 140);
                            R(7) = gm_u32(R(1) + 144);
                            R(6) = gm_u32(R(1) + 148);
                            R(5) = gm_u32(R(1) + 152);
                            R(4) = gm_u32(R(1) + 156);
                            R(3) = gm_u32(R(1) + 160);
                            R(0) = gm_u32(R(1) + 164);
                            gm_set_u32(R(1) + 168, R(17));
                            NV_R(27, gm_u32(R(23) + 0));
                            gm_set_u32(R(1) + 172, R(12));
                            gm_set_u32(R(1) + 176, R(11));
                            gm_set_u32(R(1) + 180, R(10));
                            gm_set_u32(R(1) + 184, R(9));
                            gm_set_u32(R(1) + 188, R(8));
                            gm_set_u32(R(1) + 192, R(7));
                            gm_set_u32(R(1) + 196, R(6));
                            gm_set_u32(R(1) + 200, R(5));
                            gm_set_u32(R(1) + 204, R(4));
                            gm_set_u32(R(1) + 208, R(3));
                            gm_set_u32(R(1) + 212, R(0));
                            BL(0x801DF178u, hle_OSDisableInterrupts);
                            R(0) = gm_u8(R(27) + 2240);
                            NV_R(17, R(3));
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (CR_BIT(ctx, 2)) {
                                NV_R(18, gm_u32(R(23) + 0));
                                BL(0x801DF198u, hle_OSDisableInterrupts);
                                NV_R(24, gm_u32(R(18) + 2236));
                                BL(0x801DF1A0u, hle_OSRestoreInterrupts);
                            } else {
                                NV_R(24, 0 - 2);
                            }
                            R(3) = R(17);
                            BL(0x801DF1A8u, hle_OSRestoreInterrupts);
                            cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                            if (CR_BIT(ctx, 2)) {
                                NV_R(17, gm_u32(R(1) + 168));
                                R(3) = R(20);
                                NV_R(18, gm_u32(R(1) + 172));
                                R(4) = R(1) + 216;
                                NV_R(19, gm_u32(R(1) + 176));
                                R(12) = gm_u32(R(1) + 180);
                                R(11) = gm_u32(R(1) + 184);
                                R(10) = gm_u32(R(1) + 188);
                                R(9) = gm_u32(R(1) + 192);
                                R(8) = gm_u32(R(1) + 196);
                                R(7) = gm_u32(R(1) + 200);
                                R(6) = gm_u32(R(1) + 204);
                                R(5) = gm_u32(R(1) + 208);
                                R(0) = gm_u32(R(1) + 212);
                                gm_set_u32(R(1) + 216, R(17));
                                gm_set_u32(R(1) + 220, R(18));
                                gm_set_u32(R(1) + 224, R(19));
                                gm_set_u32(R(1) + 228, R(12));
                                gm_set_u32(R(1) + 232, R(11));
                                gm_set_u32(R(1) + 236, R(10));
                                gm_set_u32(R(1) + 240, R(9));
                                gm_set_u32(R(1) + 244, R(8));
                                gm_set_u32(R(1) + 248, R(7));
                                gm_set_u32(R(1) + 252, R(6));
                                gm_set_u32(R(1) + 256, R(5));
                                gm_set_u32(R(1) + 260, R(0));
                                BL(0x801DF21Cu, hle_fn_801DDD20);
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(24), -2);
                            if (CR_BIT(ctx, 2)) {
                                BL(0x801DF228u, hle___OSGetSystemTime);
                                R(6) = gm_u32(R(27) + 2316);
                                R(5) = 0;
                                R(0) = gm_u32(D_800000F8);
                                { uint64_t t_ = (uint64_t)(uint32_t)(~R(6)) + (uint32_t)(R(4)) + 1; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                                R(7) = gm_u32(R(27) + 2312);
                                R(6) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                                { uint64_t t_ = (uint64_t)(uint32_t)(~R(7)) + (uint32_t)(R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                                BL(0x801DF248u, hle___div2i);
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                                if (CR_BIT(ctx, 1)) {
                                    R(0) = gm_u8(D_8042AABE);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        BL(0x801DF260u, hle___OSGetSystemTime);
                                        gm_set_u32(R(27) + 2316, R(4));
                                        gm_set_u32(R(27) + 2312, R(3));
                                        NV_R(17, gm_u32(R(23) + 0));
                                        BL(0x801DF270u, hle_OSDisableInterrupts);
                                        NV_R(17, gm_u32(R(17) + 2236));
                                        BL(0x801DF278u, hle_OSRestoreInterrupts);
                                        cr_cmp_s(ctx, 0, (int32_t)R(17), -1);
                                        if (!CR_BIT(ctx, 2)) {
                                            NV_R(17, gm_u32(R(23) + 0));
                                            BL(0x801DF288u, hle_OSDisableInterrupts);
                                            NV_R(17, gm_u8(R(17) + 2243));
                                            BL(0x801DF290u, hle_OSRestoreInterrupts);
                                            R(3) = R(17);
                                            BL(0x801DF298u, hle__WUDGetDevAddr);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                            if (CR_BIT(ctx, 2)) {
                                                R(3) = R(1) + 8;
                                                R(4) = 0;
                                                R(5) = 6;
                                                BL(0x801DF2C4u, hle_memset);
                                            } else {
                                                R(4) = R(3);
                                                R(3) = R(1) + 8;
                                                R(5) = 6;
                                                BL(0x801DF2B0u, hle_memcpy);
                                            }
                                            R(3) = R(1) + 8;
                                            BL(0x801DF2CCu, hle_btm_remove_acl);
                                        }
                                    }
                                }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = 0;
                            } else {
                                BL(0x801DF2D8u, hle_OSDisableInterrupts);
                                NV_R(27, R(3));
                                BL(0x801DF2E0u, hle_OSDisableInterrupts);
                                R(4) = gm_u8(R(25) + 352);
                                R(0) = gm_u8(R(25) + 353);
                                R(0) = R(0) - R(4);
                                NV_R(17, (uint32_t)(int8_t)R(0));
                                CR0(ctx, R(17));
                                if (CR_BIT(ctx, 0)) {
                                    R(0) = gm_u32(R(25) + 360);
                                    R(0) = R(17) + R(0);
                                    NV_R(17, (uint32_t)(int8_t)R(0));
                                }
                                BL(0x801DF304u, hle_OSRestoreInterrupts);
                                cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = gm_u8(R(25) + 352);
                                    R(4) = 0;
                                    R(3) = gm_u32(R(25) + 356);
                                    R(5) = 48;
                                    R(0) = (uint32_t)(int8_t)R(0);
                                    R(0) = (int32_t)R(0) * 48;
                                    R(3) = R(3) + R(0);
                                    BL(0x801DF338u, hle_memset);
                                    R(0) = gm_u8(R(25) + 352);
                                    R(3) = R(27);
                                    R(4) = gm_u32(R(25) + 360);
                                    R(6) = (uint32_t)(int8_t)R(0);
                                    R(4) = R(4) - 1;
                                    R(5) = R(6) - R(4);
                                    R(0) = R(6) + 1;
                                    R(4) = R(4) - R(6);
                                    R(4) = ~(R(5) | R(4));
                                    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
                                    R(0) = R(0) & ~R(4);
                                    gm_set_u8(R(25) + 352, R(0));
                                    BL(0x801DF36Cu, hle_OSRestoreInterrupts);
                                } else {
                                    R(3) = R(27);
                                    BL(0x801DF314u, hle_OSRestoreInterrupts);
                                }
                                R(0) = 1;
                            }
                        }
                    } else {
                        R(0) = 1;
                    }
                    R(0) = R(26) |R(0);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(23) + 0);
                        gm_set_u32(R(3) + 2256, R(29));
                    } else {
                        NV_R(24, gm_u32(R(23) + 0));
                        BL(0x801DF38Cu, hle_OSDisableInterrupts);
                        R(4) = gm_u8(R(24) + 352);
                        R(0) = gm_u8(R(24) + 353);
                        R(0) = R(0) - R(4);
                        NV_R(17, (uint32_t)(int8_t)R(0));
                        CR0(ctx, R(17));
                        if (CR_BIT(ctx, 0)) {
                            R(0) = gm_u32(R(24) + 360);
                            R(0) = R(17) + R(0);
                            NV_R(17, (uint32_t)(int8_t)R(0));
                        }
                        BL(0x801DF3B0u, hle_OSRestoreInterrupts);
                        cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
                        if (!CR_BIT(ctx, 1)) {
                            R(0) = gm_u8(R(21) + 0);
                            cr_cmp_u(ctx, 0, R(0), 0x5u);
                            if (CR_BIT(ctx, 2)) {
                                R(5) = gm_u32(R(23) + 0);
                                R(3) = R(20);
                                gm_set_u16(R(1) + 50, R(31));
                                R(4) = R(1) + 72;
                                R(12) = gm_u32(R(1) + 32);
                                gm_set_u32(R(5) + 2256, R(29));
                                R(11) = gm_u32(R(1) + 36);
                                gm_set_u8(R(1) + 28, R(29));
                                R(10) = gm_u32(R(1) + 40);
                                NV_R(24, gm_u32(R(1) + 28));
                                R(9) = gm_u32(R(1) + 44);
                                R(8) = gm_u32(R(1) + 48);
                                R(7) = gm_u32(R(1) + 52);
                                R(6) = gm_u32(R(1) + 56);
                                R(5) = gm_u32(R(1) + 60);
                                R(0) = gm_u32(R(1) + 64);
                                gm_set_u32(R(1) + 24, R(30));
                                gm_set_u32(R(1) + 68, R(29));
                                gm_set_u32(R(1) + 72, R(30));
                                gm_set_u32(R(1) + 76, R(24));
                                gm_set_u32(R(1) + 80, R(12));
                                gm_set_u32(R(1) + 84, R(11));
                                gm_set_u32(R(1) + 88, R(10));
                                gm_set_u32(R(1) + 92, R(9));
                                gm_set_u32(R(1) + 96, R(8));
                                gm_set_u32(R(1) + 100, R(7));
                                gm_set_u32(R(1) + 104, R(6));
                                gm_set_u32(R(1) + 108, R(5));
                                gm_set_u32(R(1) + 112, R(0));
                                gm_set_u32(R(1) + 116, R(29));
                                BL(0x801DF44Cu, hle_fn_801DDD20);
                            }
                        } else {
                            R(3) = gm_u32(R(23) + 0);
                            gm_set_u32(R(3) + 2256, R(29));
                        }
                    }
                    R(3) = gm_u32(R(23) + 0);
                    R(0) = gm_u32(R(3) + 2256);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 0;
                    } else {
                        R(3) = gm_u8(R(21) + 0);
                        R(0) = R(3) + 1;
                    }
                    gm_set_u8(R(21) + 0, R(0));
                    R(3) = R(20);
                    BL(0x801DF478u, hle_fn_801DE9D0);
                    R(3) = R(20);
                    BL(0x801DF480u, hle_fn_801DDF00);
                }
                R(4) = gm_u32(R(23) + 0);
                R(0) = gm_u8(R(4) + 2449);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = (uint32_t)(int16_t)gm_u16(R(4) + 2450);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(0) = R(3) - 1;
                    gm_set_u16(R(4) + 2450, R(0));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = gm_u32(R(23) + 0);
                        gm_set_u8(R(3) + 2449, R(29));
                    }
                }
                NV_R(20, R(20) + 1);
                NV_R(22, R(22) + 1);
                cr_cmp_s(ctx, 0, (int32_t)R(20), 4);
                NV_R(21, R(21) + 1);
                NV_R(23, R(23) + 4);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            R(5) = gm_u16(D_8042AA72);
            R(3) = 0x10000u;
            R(0) = R(3) - 5536;
            R(8) = gm_u8(D_8042AA74);
            R(4) = R(5) - 10;
            { uint32_t a_ = R(5); R(3) = 0xAu - a_; ctx->xer_ca = 0xAu >= a_; }
            R(3) = ~(R(4) | R(3));
            R(9) = gm_u16(D_8042AA76);
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(7) = (uint32_t)(v_ >> 31); }
            R(6) = R(5) + 1;
            R(0) = R(0) & 0xFFFFu;
            R(4) = R(8) - 5;
            { uint32_t a_ = R(8); R(3) = 0x5u - a_; ctx->xer_ca = 0x5u >= a_; }
            R(6) = R(6) & ~R(7);
            R(4) = ~(R(4) | R(3));
            gm_set_u16(D_8042AA72, R(6));
            R(3) = R(9) - R(0);
            R(0) = R(0) - R(9);
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
            R(4) = R(8) + 1;
            R(3) = ~(R(3) | R(0));
            R(0) = R(9) + 1;
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (uint32_t)(v_ >> 31); }
            R(4) = R(4) & ~R(5);
            R(0) = R(0) & ~R(3);
            gm_set_u8(D_8042AA74, R(4));
            gm_set_u16(D_8042AA76, R(0));
            BL(0x801DF534u, hle_BTA_HhGetAclQueueInfo);
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(D_8042AAAC);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = 1;
                R(0) = 50;
                gm_set_u32(D_8042AAAC, R(4));
                R(3) = FN_801E0820;
                gm_set_u32(D_8042AA84, R(0));
                BL(0x801DEBC8u, hle_fn_801F3BF0);
                R(3) = FN_801E0CE0;
                BL(0x801DEBD4u, hle_fn_801F3B90);
            }
        }
    }
    R(11) = R(1) + 480;
}

/* 0x801DF550 fn_801DF550 - (by use) the manager run on its stack (OSSwitchFiberEx)
   called by: fn_801DF7F0[hooked] */
static void wpad_manage_fiber(GM_CTX) {
    R(8) = D_8039E340;
    R(5) = 0;
    R(7) = FN_801DEB70;
    R(6) = 0;
    R(8) = D_8039F340;
    hle_OSSwitchFiberEx(ctx, base);
}

/* 0x801DF570 fn_801DF570 - (by use) a remote's control block reset
   called by: fn_801DF7F0[hooked], fn_801E0820, gm_sdk_wpad.c */
static void wpad_init_cb(GM_CTX) {
    I2_FN(0x801DF570u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_8039E330;
    NV_R(28, 0);
    NV_R(27, gm_u32(R(4) + R(0)));
    NV_R(29, 0 - 1);
    NV_R(30, 253);
    NV_R(31, 12);
    gm_set_u32(R(27) + 2128, R(28));
    NV_R(26, R(3));
    gm_set_u32(R(27) + 2260, R(28));
    gm_set_u32(R(27) + 2204, R(28));
    gm_set_u32(R(27) + 2208, R(28));
    gm_set_u32(R(27) + 2216, R(28));
    gm_set_u32(R(27) + 2220, R(28));
    gm_set_u32(R(27) + 2224, R(28));
    gm_set_u32(R(27) + 2228, R(28));
    gm_set_u32(R(27) + 2232, R(28));
    gm_set_u32(R(27) + 2236, R(29));
    gm_set_u8(R(27) + 2241, R(30));
    gm_set_u8(R(27) + 2242, R(28));
    gm_set_u8(R(27) + 2321, R(28));
    gm_set_u16(R(27) + 2322, R(28));
    gm_set_u8(R(27) + 2240, R(28));
    gm_set_u8(R(27) + 2250, R(31));
    gm_set_u8(R(27) + 2251, R(28));
    gm_set_u8(R(27) + 2252, R(28));
    gm_set_u16(R(27) + 2296, R(28));
    gm_set_u16(R(27) + 2302, R(28));
    gm_set_u16(R(27) + 2298, R(28));
    gm_set_u16(R(27) + 2304, R(28));
    gm_set_u16(R(27) + 2300, R(28));
    gm_set_u16(R(27) + 2306, R(28));
    BL(0x801DF60Cu, hle___OSGetSystemTime);
    gm_set_u32(R(27) + 2292, R(4));
    gm_set_u32(R(27) + 2288, R(3));
    BL(0x801DF618u, hle___OSGetSystemTime);
    gm_set_u32(R(27) + 2316, R(4));
    R(6) = 1;
    R(0) = 4;
    R(4) = 0;
    gm_set_u32(R(27) + 2312, R(3));
    R(3) = R(27) + 2104;
    R(5) = 24;
    gm_set_u8(R(27) + 2320, R(28));
    gm_set_u8(R(27) + 2249, R(28));
    gm_set_u32(R(27) + 2244, R(28));
    gm_set_u32(R(27) + 2420, R(28));
    gm_set_u32(R(27) + 2424, R(28));
    gm_set_u16(R(27) + 2432, R(28));
    gm_set_u32(R(27) + 2428, R(28));
    gm_set_u8(R(27) + 2243, R(29));
    gm_set_u32(R(27) + 2264, R(28));
    gm_set_u32(R(27) + 2268, R(28));
    gm_set_u32(R(27) + 2272, R(28));
    gm_set_u8(R(27) + 2253, R(6));
    gm_set_u8(R(27) + 2254, R(28));
    gm_set_u8(R(27) + 2255, R(28));
    gm_set_u8(R(27) + 2434, R(28));
    gm_set_u8(R(27) + 2435, R(28));
    gm_set_u16(R(27) + 2436, R(28));
    gm_set_u8(R(27) + 2438, R(6));
    gm_set_u8(R(27) + 2444, R(28));
    gm_set_u32(R(27) + 2440, R(28));
    gm_set_u8(R(27) + 2446, R(28));
    gm_set_u8(R(27) + 2447, R(0));
    gm_set_u8(R(27) + 2448, R(30));
    gm_set_u8(R(27) + 2449, R(28));
    gm_set_u16(R(27) + 2450, R(28));
    BL(0x801DF69Cu, hle_memset);
    R(3) = R(27) + 2356;
    R(4) = 0;
    R(5) = 64;
    BL(0x801DF6ACu, hle_memset);
    R(3) = R(27) + 2132;
    R(4) = 0;
    R(5) = 46;
    BL(0x801DF6BCu, hle_memset);
    R(3) = R(27) + 2178;
    R(4) = 0;
    R(5) = 26;
    BL(0x801DF6CCu, hle_memset);
    R(3) = R(27) + 2324;
    R(4) = 0;
    R(5) = 16;
    BL(0x801DF6DCu, hle_memset);
    R(3) = R(27) + 2340;
    R(4) = 0;
    R(5) = 8;
    BL(0x801DF6ECu, hle_memset);
    R(3) = R(27) + 2348;
    R(4) = 0;
    R(5) = 8;
    BL(0x801DF6FCu, hle_memset);
    R(3) = R(27);
    R(4) = 0;
    R(5) = 56;
    BL(0x801DF70Cu, hle_memset);
    gm_set_u8(R(27) + 2248, R(28));
    R(3) = R(27) + 160;
    R(4) = 0;
    R(5) = 192;
    BL(0x801DF720u, hle_memset);
    gm_set_u8(R(27) + 201, R(29));
    R(3) = R(27) + 64;
    R(4) = R(27) + 160;
    R(5) = 96;
    gm_set_u8(R(27) + 297, R(29));
    BL(0x801DF738u, hle_memcpy);
    gm_set_u32(R(27) + 56, R(29));
    R(4) = R(27) + 364;
    R(3) = 24;
    R(0) = R(27) + 1528;
    gm_set_u32(R(27) + 60, R(29));
    gm_set_u32(R(27) + 356, R(4));
    gm_set_u32(R(27) + 360, R(3));
    gm_set_u32(R(27) + 1520, R(0));
    gm_set_u32(R(27) + 1524, R(31));
    BL(0x801DF760u, hle_OSDisableInterrupts);
    gm_set_u8(R(27) + 352, R(28));
    NV_R(29, R(3));
    R(4) = 0;
    gm_set_u8(R(27) + 353, R(28));
    R(0) = gm_u32(R(27) + 360);
    R(3) = gm_u32(R(27) + 356);
    R(5) = (int32_t)R(0) * 48;
    BL(0x801DF780u, hle_memset);
    R(3) = R(29);
    BL(0x801DF788u, hle_OSRestoreInterrupts);
    BL(0x801DF78Cu, hle_OSDisableInterrupts);
    gm_set_u8(R(27) + 1516, R(28));
    NV_R(29, R(3));
    R(4) = 0;
    gm_set_u8(R(27) + 1517, R(28));
    R(0) = gm_u32(R(27) + 1524);
    R(3) = gm_u32(R(27) + 1520);
    R(5) = (int32_t)R(0) * 48;
    BL(0x801DF7ACu, hle_memset);
    R(3) = R(29);
    BL(0x801DF7B4u, hle_OSRestoreInterrupts);
    R(3) = R(26);
    BL(0x801DF7BCu, hle_fn_801EA7F0);
    R(4) = D_8042AA78;
    R(3) = D_8042AA7C;
    gm_set_u8(R(4) + R(26), R(28));
    R(11) = R(1) + 32;
    gm_set_u8(R(3) + R(26), R(28));
}

/* 0x801DFA50 fn_801DFA50 - (by use) WPAD's start: the shutdown function once, WUD started, then fn_801DF7F0
   called by: fn_801EDAF0, gm_sdk_wpad.c */
static void wpad_init(GM_CTX) {
    I2_FN(0x801DFA50u);
    NV_R(31, 1);
    R(0) = gm_u8(D_8042AA70);
    gm_set_u32(D_8042AA80, R(31));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = D_80343B18;
        BL(0x801DFA80u, hle_OSRegisterShutdownFunction);
        gm_set_u8(D_8042AA70, R(31));
    }
    BL(0x801DFA88u, hle_fn_801F3190);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(3) = 0 - 1;
        R(0) = 50;
        gm_set_u32(D_8042AAAC, R(4));
        gm_set_u32(D_804297F4, R(3));
        gm_set_u32(D_8042AA84, R(0));
        BL(0x801DFAACu, hle_fn_801DF7F0);
    }
}

/* 0x801DFB00 fn_801DFB00 - (by use) a tail call of fn_801F3690 (WUD)
   called by: fn_800DBF50[hooked], gm_d_sys.c, gm_sdk_wpad.c */
static void wpad_wud_tail_1(GM_CTX) {
    hle_fn_801F3690(ctx, base);
}

/* 0x801DFB10 fn_801DFB10 - (by use) WPADRegisterAllocator: WUDRegisterAllocator
   called by: fn_802BD4A0, gm_sdk_wpad.c */
static void wpad_register_allocator(GM_CTX) {
    hle_WUDRegisterAllocator(ctx, base);
}


/* ================================================================== IPC / IOS: setup and the buffer bounds */

/* 0x802242A0 IPCInit - IPCInit: the buffer bounds (MEM2) and the register base, once
   called by: IPCCltInit */
static void ipc_init(GM_CTX) {
    I2_FN(0x802242A0u);
    R(0) = gm_u8(D_8042ABA0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x802242BCu, hle_fn_801B6600);
        gm_set_u32(D_8042ABB0, R(3));
        BL(0x802242C4u, hle_fn_801B6610);
        R(4) = gm_u32(D_8042ABB0);
        R(0) = 1;
        gm_set_u32(D_8042ABAC, R(3));
        gm_set_u32(D_8042ABA8, R(4));
        gm_set_u32(D_8042ABA4, R(3));
        gm_set_u8(D_8042ABA0, R(0));
    }
}

/* 0x80224360 IPCGetBufferHi - IPCGetBufferHi
   called by: DVDLowInit, IPCCltInit, ISFS_OpenLib, IUSB_OpenLib, fn_80224890 */
static void ipc_get_buffer_hi(GM_CTX) {
    R(3) = gm_u32(D_8042ABA8);
}

/* 0x80224370 IPCGetBufferLo - IPCGetBufferLo
   called by: DVDLowInit, IPCCltInit, ISFS_OpenLib, IUSB_OpenLib, fn_80224890 */
static void ipc_get_buffer_lo(GM_CTX) {
    R(3) = gm_u32(D_8042ABA4);
}

/* 0x80224380 IPCSetBufferLo - IPCSetBufferLo(lo)
   called by: DVDLowInit, IPCCltInit, ISFS_OpenLib, IUSB_OpenLib, fn_80224890 */
static void ipc_set_buffer_lo(GM_CTX) {
    gm_set_u32(D_8042ABA4, R(3));
}

/* 0x80224390 strnlen - strnlen(s, max)
   called by: ISFS_CreateFileAsync, ISFS_CreateFile, ISFS_DeleteAsync, ISFS_Delete, ISFS_GetAttrAsync, ISFS_GetAttr, ISFS_GetUsage, ISFS_OpenAsync, ... (15 in all) */
static void ios_strnlen(GM_CTX) {
    R(5) = R(3);
    for (;;) {
        R(0) = gm_u8(R(5) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(5) - R(3);
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(4) = R(4) - 1;
        if (CR_BIT(ctx, 2)) {
            R(3) = R(5) - R(3);
            return;
        }
        GM_LOOP();
        R(5) = R(5) + 1;
    }
}

/* 0x802247D0 IPCCltInit - IPCCltInit: IPCInit, the IOS heap, the request queues, the interrupt
   called by: DVDLowInit, OSInit, fn_801F9490, gm_sdk_os.c, gm_sdk_dvd_mem.c */
static void ipc_clt_init(GM_CTX) {
    I2_FN(0x802247D0u);
    R(0) = gm_u32(D_8042ABC4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(D_8042ABC4, R(0));
        BL(0x80224804u, hle_IPCInit);
        BL(0x80224808u, hle_IPCGetBufferLo);
        NV_R(29, R(3));
        NV_R(31, R(3) + 4096);
        BL(0x80224814u, hle_IPCGetBufferHi);
        cr_cmp_u(ctx, 0, R(31), R(3));
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(29);
            R(4) = 4096;
            BL(0x80224830u, hle_iosCreateHeap);
            gm_set_u32(HID, R(3));
            R(3) = R(31);
            BL(0x8022483Cu, hle_IPCSetBufferLo);
            R(3) = 27;
            R(4) = FN_IPCINTERRUPTHANDLER;
            BL(0x8022484Cu, hle___OSSetInterruptHandler);
            R(3) = 16;
            BL(0x80224854u, hle___OSUnmaskInterrupts);
            R(3) = 1;
            R(4) = 56;
            BL(0x80224860u, hle_IPCWriteReg);
            BL(0x80224864u, hle_IPCiProfInit);
            R(3) = 0x803E0000u;
            R(3) = __TIMEOUT_ALARM;
            BL(0x80224870u, hle_OSCreateAlarm);
        } else {
            NV_R(30, 0 - 22);
        }
    }
    R(3) = R(30);
}


/* ================================================================== IOS: the heaps */

/* 0x80225D80 iosCreateHeap - iosCreateHeap(ptr, size): a heap in the first free slot, one free block; the id or -4
   called by: IPCCltInit, ISFS_OpenLib, IUSB_OpenLib, fn_80224890 */
static void ios_create_heap(GM_CTX) {
    I2_FN(0x80225D80u);
    NV_R(31, 0 - 4);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80225DA8u, hle_OSDisableInterrupts);
    R(0) = R(29) & 0x1Fu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x803E0000u;
        { uint32_t ea_ = D_803D9F40; R(0) = ld32(base, ea_); R(4) = ea_; }
        NV_R(31, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(D_803D9F40_10);
            NV_R(31, 1);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(D_803D9F40_20);
                NV_R(31, 2);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(D_803D9F40_30);
                    NV_R(31, 3);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(D_803D9F40_40);
                        NV_R(31, 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(D_803D9F40_50);
                            NV_R(31, 5);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(D_803D9F40_60);
                                NV_R(31, 6);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(D_803D9F40_70);
                                    NV_R(31, 7);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                    if (!CR_BIT(ctx, 2)) NV_R(31, 8);
                                }
                            }
                        }
                    }
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 8);
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(31), 4) & 0xFFFFFFF0u;
            R(5) = D_803D9F40;
            R(4) = 0xBABE0000u;
            R(6) = R(5) + R(0);
            R(0) = 0;
            gm_set_u32(R(6) + 0, R(29));
            R(5) = R(30) - 16;
            gm_set_u32(R(6) + 8, R(30));
            gm_set_u32(R(6) + 12, R(29));
            gm_set_u32(R(29) + 0, R(4));
            R(4) = gm_u32(R(6) + 12);
            gm_set_u32(R(4) + 4, R(5));
            R(4) = gm_u32(R(6) + 12);
            gm_set_u32(R(4) + 8, R(0));
            R(4) = gm_u32(R(6) + 12);
            gm_set_u32(R(4) + 12, R(0));
        } else {
            NV_R(31, 0 - 5);
        }
    }
    BL(0x80225E90u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x80225EB0 fn_80225EB0 - (by use) __iosAlloc(id, size, align): first fit, the block split
   called by: iosAllocAligned */
static void ios_alloc(GM_CTX) {
    I2_FN(0x80225EB0u);
    NV_R(31, 0);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80225EE0u, hle_OSDisableInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(30) - 1;
            R(0) = R(30) &R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(30), 0x20u);
                if (CR_BIT(ctx, 0)) NV_R(30, 32);
                cr_cmp_u(ctx, 0, R(28), 0x7u);
                R(0) = R(29) + 31;
                NV_R(29, R(0) & 0xFFFFFFE0u);
                if (!CR_BIT(ctx, 1)) {
                    R(0) = rotl32(R(28), 4) & 0xFFFFFFF0u;
                    R(4) = D_803D9F40;
                    { uint32_t ea_ = R(4) + R(0); R(0) = ld32(base, ea_); R(4) = ea_; }
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(8) = gm_u32(R(4) + 12);
                        R(6) = R(30) - 1;
                        R(5) = 0;
                        for (;;) {
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                            if (CR_BIT(ctx, 2)) break;
                            GM_LOOP();
                            R(7) = gm_u32(R(8) + 4);
                            R(0) = R(8) + 16;
                            R(0) = R(0) &R(6);
                            cr_cmp_u(ctx, 0, R(7), R(29));
                            R(0) = R(30) - R(0);
                            R(0) = R(6) &R(0);
                            if (CR_BIT(ctx, 2)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(5) = R(8);
                                    break;
                                }
                            }
                            R(0) = R(29) + R(0);
                            cr_cmp_u(ctx, 0, R(7), R(0));
                            if (!CR_BIT(ctx, 0)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(5) = R(8);
                                } else {
                                    R(0) = gm_u32(R(5) + 4);
                                    cr_cmp_u(ctx, 0, R(7), R(0));
                                    if (CR_BIT(ctx, 0)) R(5) = R(8);
                                }
                            }
                            R(8) = gm_u32(R(8) + 12);
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(7) = R(30) - 1;
                            R(0) = R(5) + 16;
                            R(0) = R(0) &R(7);
                            R(6) = gm_u32(R(5) + 4);
                            R(0) = R(30) - R(0);
                            R(8) = R(7) &R(0);
                            R(7) = R(29) + R(8);
                            R(0) = R(7) + 16;
                            cr_cmp_u(ctx, 0, R(6), R(0));
                            if (CR_BIT(ctx, 1)) {
                                R(6) = R(5) + R(29);
                                R(0) = 0xBABE0000u;
                                R(9) = R(8) + R(6);
                                gm_set_u32(R(9) + 16, R(0));
                                R(0) = gm_u32(R(5) + 4);
                                R(0) = R(0) - R(29);
                                R(6) = R(0) - R(8);
                                R(0) = R(6) - 16;
                                gm_set_u32(R(9) + 20, R(0));
                                R(6) = gm_u32(R(5) + 12);
                                gm_set_u32(R(9) + 28, R(6));
                                R(9) = R(9) + 16;
                                cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                                if (!CR_BIT(ctx, 2)) gm_set_u32(R(6) + 8, R(9));
                                gm_set_u32(R(5) + 12, R(9));
                                gm_set_u32(R(5) + 4, R(7));
                            }
                            R(6) = 0xBABE0000u;
                            R(0) = R(6) + 1;
                            gm_set_u32(R(5) + 0, R(0));
                            R(6) = gm_u32(R(5) + 8);
                            cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 12);
                                gm_set_u32(R(4) + 12, R(0));
                            } else {
                                R(0) = gm_u32(R(5) + 12);
                                gm_set_u32(R(6) + 12, R(0));
                            }
                            R(4) = gm_u32(R(5) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 8);
                                gm_set_u32(R(4) + 8, R(0));
                            }
                            R(0) = 0;
                            gm_set_u32(R(5) + 12, R(0));
                            NV_R(31, R(5) + R(8));
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                            gm_set_u32(R(5) + 8, R(0));
                            NV_R(31, R(31) + 16);
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0xBABE0000u;
                                R(0) = R(4) + 2;
                                gm_set_u32(R(31) - 16, R(0));
                                gm_set_u32(R(31) - 8, R(5));
                            }
                        }
                        BL(0x80226088u, hle_OSRestoreInterrupts);
                        R(3) = R(31);
                        return;
                    }
                }
                NV_R(31, 0);
            }
        }
    }
    BL(0x80226088u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x802260B0 iosAllocAligned - iosAllocAligned(id, size, align)
   called by: IOS_CloseAsync[hooked], IOS_Close[hooked], IOS_IoctlAsync[hooked], IOS_IoctlvAsync[hooked], IOS_Ioctlv[hooked], IOS_OpenAsync[hooked], IOS_Open[hooked], IOS_ReadAsync[hooked], ... (41 in all) */
static void ios_alloc_aligned(GM_CTX) {
    hle_fn_80225EB0(ctx, base);
}

/* 0x802260C0 iosFree - iosFree(id, ptr): the block back on the free list, merged with its neighbours
   called by: ISFS_CreateFile, ISFS_Delete, ISFS_GetAttr, ISFS_GetUsage, ISFS_Open, ISFS_Rename, __ios_Ipc2, _isfsFuncCb, ... (19 in all) */
static void ios_free(GM_CTX) {
    I2_FN(0x802260C0u);
    NV_R(31, 0 - 4);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x802260E8u, hle_OSDisableInterrupts);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(29), 0x7u);
        if (!CR_BIT(ctx, 1)) {
            R(0) = rotl32(R(29), 4) & 0xFFFFFFF0u;
            R(4) = D_803D9F40;
            R(5) = R(4) + R(0);
            R(4) = gm_u32(R(4) + R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) + 16;
                cr_cmp_u(ctx, 0, R(30), R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(5) + 8);
                    R(0) = R(4) + R(0);
                    cr_cmp_u(ctx, 0, R(30), R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(4) = gm_u32(R(30) - 16);
                        R(6) = R(30) - 16;
                        R(0) = R(4) + 0x45420000u;
                        cr_cmp_u(ctx, 0, R(0), 0x2u);
                        if (CR_BIT(ctx, 2)) R(6) = gm_u32(R(6) + 8);
                        R(4) = gm_u32(R(6) + 0);
                        R(0) = R(4) + 0x45420000u;
                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 0xBABE0000u;
                            gm_set_u32(R(6) + 0, R(0));
                            R(4) = gm_u32(R(5) + 12);
                            R(7) = R(4);
                            for (;;) {
                                cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                                if (CR_BIT(ctx, 2)) break;
                                GM_LOOP();
                                R(0) = gm_u32(R(7) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) break;
                                cr_cmp_u(ctx, 0, R(0), R(6));
                                if (CR_BIT(ctx, 1)) break;
                                R(7) = R(0);
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                            int go1 = 0;
                            if (CR_BIT(ctx, 2)) {
                                go1 = 1;
                            } else {
                                cr_cmp_u(ctx, 0, R(6), R(7));
                                if (!CR_BIT(ctx, 1)) {
                                    go1 = 1;
                                } else {
                                    gm_set_u32(R(6) + 8, R(7));
                                    R(0) = gm_u32(R(7) + 12);
                                    gm_set_u32(R(6) + 12, R(0));
                                    gm_set_u32(R(7) + 12, R(6));
                                    R(4) = gm_u32(R(6) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                    if (!CR_BIT(ctx, 2)) gm_set_u32(R(4) + 8, R(6));
                                }
                            }
                            if (go1) {
                                gm_set_u32(R(6) + 12, R(4));
                                R(0) = 0;
                                gm_set_u32(R(5) + 12, R(6));
                                gm_set_u32(R(6) + 8, R(0));
                                R(4) = gm_u32(R(6) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                if (!CR_BIT(ctx, 2)) gm_set_u32(R(4) + 8, R(6));
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(6) + 4);
                                R(5) = gm_u32(R(6) + 12);
                                R(4) = R(6) + R(0);
                                R(0) = R(4) + 16;
                                cr_cmp_u(ctx, 0, R(5), R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = gm_u32(R(5) + 12);
                                    gm_set_u32(R(6) + 12, R(4));
                                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                    if (!CR_BIT(ctx, 2)) gm_set_u32(R(4) + 8, R(6));
                                    R(4) = gm_u32(R(6) + 4);
                                    R(0) = gm_u32(R(5) + 4);
                                    R(4) = R(0) + R(4);
                                    R(0) = R(4) + 16;
                                    gm_set_u32(R(6) + 4, R(0));
                                }
                            }
                            R(5) = gm_u32(R(6) + 8);
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 4);
                                R(6) = gm_u32(R(5) + 12);
                                R(4) = R(5) + R(0);
                                R(0) = R(4) + 16;
                                cr_cmp_u(ctx, 0, R(6), R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = gm_u32(R(6) + 12);
                                    gm_set_u32(R(5) + 12, R(4));
                                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                    if (!CR_BIT(ctx, 2)) gm_set_u32(R(4) + 8, R(5));
                                    R(4) = gm_u32(R(5) + 4);
                                    R(0) = gm_u32(R(6) + 4);
                                    R(4) = R(0) + R(4);
                                    R(0) = R(4) + 16;
                                    gm_set_u32(R(5) + 4, R(0));
                                }
                            }
                            NV_R(31, 0);
                        }
                    }
                }
                BL(0x80226288u, hle_OSRestoreInterrupts);
                R(3) = R(31);
                return;
            }
        }
        NV_R(31, 0 - 4);
    }
    BL(0x80226288u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}


/* ================================================================== IPC: the request profile */

/* 0x802262B0 IPCiProfInit - IPCiProfInit: the request profile tables cleared
   called by: IPCCltInit */
static void ipc_prof_init(GM_CTX) {
    R(4) = 0;
    R(0) = 2;
    gm_set_u32(IPCNUMPENDINGREQS, R(4));
    R(5) = IPCREQPTRARRAY;
    R(6) = IPCFDARRAY;
    R(3) = 0 - 1;
    gm_set_u32(IPCNUMUNISSUEDREQS, R(4));
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(5) + 0, R(4));
        gm_set_u32(R(6) + 0, R(3));
        gm_set_u32(R(5) + 4, R(4));
        gm_set_u32(R(6) + 4, R(3));
        gm_set_u32(R(5) + 8, R(4));
        gm_set_u32(R(6) + 8, R(3));
        gm_set_u32(R(5) + 12, R(4));
        gm_set_u32(R(6) + 12, R(3));
        gm_set_u32(R(5) + 16, R(4));
        gm_set_u32(R(6) + 16, R(3));
        gm_set_u32(R(5) + 20, R(4));
        gm_set_u32(R(6) + 20, R(3));
        gm_set_u32(R(5) + 24, R(4));
        gm_set_u32(R(6) + 24, R(3));
        gm_set_u32(R(5) + 28, R(4));
        gm_set_u32(R(6) + 28, R(3));
        gm_set_u32(R(5) + 32, R(4));
        gm_set_u32(R(6) + 32, R(3));
        gm_set_u32(R(5) + 36, R(4));
        gm_set_u32(R(6) + 36, R(3));
        gm_set_u32(R(5) + 40, R(4));
        gm_set_u32(R(6) + 40, R(3));
        gm_set_u32(R(5) + 44, R(4));
        gm_set_u32(R(6) + 44, R(3));
        gm_set_u32(R(5) + 48, R(4));
        gm_set_u32(R(6) + 48, R(3));
        gm_set_u32(R(5) + 52, R(4));
        gm_set_u32(R(6) + 52, R(3));
        gm_set_u32(R(5) + 56, R(4));
        gm_set_u32(R(6) + 56, R(3));
        gm_set_u32(R(5) + 60, R(4));
        R(5) = R(5) + 64;
        gm_set_u32(R(6) + 60, R(3));
        R(6) = R(6) + 64;
        ctx->ctr--;
        if (ctx->ctr == 0) return;
        GM_LOOP();
    }
}


/* ================================================================== ISFS */

/* 0x80226490 ISFS_OpenLib - ISFS_OpenLib: /dev/fs opened, its heap made
   called by: NANDInit, gm_sdk_nand.c, gm_msl.c */
static void isfs_open_lib(GM_CTX) {
    I2_FN(0x80226490u);
    NV_R(31, 0);
    R(0) = gm_u32(__FSINITIALIZED);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x802264B8u, hle_IPCGetBufferLo);
        gm_set_u32(LO_688, R(3));
        BL(0x802264C0u, hle_IPCGetBufferHi);
        gm_set_u32(HI_689, R(3));
    }
    R(3) = gm_u32(LO_688);
    R(0) = gm_u32(__FSINITIALIZED);
    R(3) = R(3) + 31;
    R(3) = R(3) & 0xFFFFFFE0u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(__DEVFS, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(HI_689);
        R(4) = R(3) + 64;
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = D_8034CBC0;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80226500u, hle_OSReport);
            NV_R(31, 0 - 22);
            R(3) = R(31);
            return;
        }
    }
    R(4) = D_80429978;
    BL(0x80226510u, hle_strcpy);
    R(3) = gm_u32(__DEVFS);
    R(4) = 0;
    BL(0x8022651Cu, hle_IOS_Open);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(__FSFD, R(3));
    if (!CR_BIT(ctx, 0)) {
        R(4) = gm_u32(__FSINITIALIZED);
        NV_R(30, gm_u32(__DEVFS));
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(HI_689);
            R(3) = R(30) + 5440;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (CR_BIT(ctx, 1)) {
                R(3) = D_8034CBC0;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80226560u, hle_OSReport);
                NV_R(31, 0 - 22);
                R(3) = R(31);
                return;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30) + 5440;
            BL(0x80226578u, hle_IPCSetBufferLo);
            R(0) = 1;
            gm_set_u32(__FSINITIALIZED, R(0));
        }
        R(3) = R(30);
        R(4) = 5440;
        BL(0x8022658Cu, hle_iosCreateHeap);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(HID_ABE4, R(3));
        if (CR_BIT(ctx, 0)) NV_R(31, 0 - 22);
    } else {
        NV_R(31, R(3));
    }
    R(3) = R(31);
}

/* 0x802265C0 _isfsFuncCb - _isfsFuncCb(result, block): an async call's results copied out, the block freed, the user's callback
   called by: ISFS_CloseAsync, ISFS_CreateFileAsync, ISFS_DeleteAsync, ISFS_GetAttrAsync, ISFS_OpenAsync, ISFS_SeekAsync, ISFS_WriteAsync, fn_80226AA0, ... (12 in all) */
static void isfs_func_cb(GM_CTX) {
    I2_FN(0x802265C0u);
    cr_cmp_s(ctx, 1, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 4)) {
        R(0) = gm_u32(R(4) + 264);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            if (CR_BIT(ctx, 6)) {
                R(3) = gm_u32(R(4) + 268);
                R(5) = 28;
                BL(0x80226624u, hle_memcpy);
            }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                if (CR_BIT(ctx, 6)) {
                    R(0) = R(4) + 63;
                    R(3) = gm_u32(R(4) + 268);
                    R(4) = R(0) & 0xFFFFFFE0u;
                    R(0) = R(4) + 95;
                    R(4) = R(0) & 0xFFFFFFE0u;
                    R(0) = gm_u32(R(4) + 0);
                    gm_set_u32(R(3) + 0, R(0));
                }
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x3u);
                if (CR_BIT(ctx, 2)) {
                    if (CR_BIT(ctx, 6)) {
                        R(0) = R(4) + 95;
                        R(3) = gm_u32(R(4) + 268);
                        R(5) = R(0) & 0xFFFFFFE0u;
                        R(0) = gm_u32(R(5) + 0);
                        gm_set_u32(R(3) + 0, R(0));
                        R(3) = gm_u32(R(4) + 272);
                        R(0) = gm_u16(R(5) + 4);
                        gm_set_u16(R(3) + 0, R(0));
                        R(3) = gm_u32(R(4) + 276);
                        R(0) = gm_u8(R(5) + 73);
                        gm_set_u32(R(3) + 0, R(0));
                        R(3) = gm_u32(R(4) + 280);
                        R(0) = gm_u8(R(5) + 70);
                        gm_set_u32(R(3) + 0, R(0));
                        R(3) = gm_u32(R(4) + 284);
                        R(0) = gm_u8(R(5) + 71);
                        gm_set_u32(R(3) + 0, R(0));
                        R(3) = gm_u32(R(4) + 288);
                        R(0) = gm_u8(R(5) + 72);
                        gm_set_u32(R(3) + 0, R(0));
                    }
                } else {
                    cr_cmp_u(ctx, 0, R(0), 0x4u);
                    if (CR_BIT(ctx, 2)) {
                        if (CR_BIT(ctx, 6)) {
                            R(0) = R(4) + 63;
                            R(3) = gm_u32(R(4) + 268);
                            R(5) = R(0) & 0xFFFFFFE0u;
                            R(0) = R(5) + 95;
                            R(6) = R(0) & 0xFFFFFFE0u;
                            R(5) = gm_u32(R(6) + 0);
                            R(0) = R(6) + 35;
                            gm_set_u32(R(3) + 0, R(5));
                            R(5) = R(0) & 0xFFFFFFE0u;
                            R(3) = gm_u32(R(4) + 272);
                            R(0) = gm_u32(R(5) + 0);
                            gm_set_u32(R(3) + 0, R(0));
                        }
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x5u);
                        if (CR_BIT(ctx, 2)) {
                            if (CR_BIT(ctx, 6)) {
                                R(3) = gm_u32(R(4) + 268);
                                R(5) = 8;
                                BL(0x802266ECu, hle_memcpy);
                            }
                        }
                    }
                }
            }
        }
    }
    R(0) = 0;
    gm_set_u32(D_8042ABD8, R(0));
    R(12) = gm_u32(R(31) + 256);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = gm_u32(R(31) + 260);
        ctx->ctr = R(12);
        { ctx->lr = 0x80226710u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(HID_ABE4);
        R(4) = R(31);
        BL(0x80226724u, hle_iosFree);
    }
    R(3) = R(30);
}

/* 0x80226740 ISFS_CreateFile - (by use) ISFS_CreateDir(path, attr, owner, group, other) (the map's ISFS_CreateFile)
   called by: fn_801D9960, gm_sdk_nand.c */
static void isfs_create_dir(GM_CTX) {
    I2_FN(0x80226740u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    NV_R(30, 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0 - 101);
    } else {
        R(0) = gm_u32(__FSFD);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 0)) {
            NV_R(31, 0 - 101);
        } else {
            R(4) = 64;
            BL(0x80226788u, hle_strnlen);
            cr_cmp_u(ctx, 0, R(3), 0x40u);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(HID_ABE4);
                R(4) = 320;
                R(5) = 32;
                BL(0x802267ACu, hle_iosAllocAligned);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(30, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = R(25);
                    R(5) = R(31) + 1;
                    R(3) = R(3) + 6;
                    BL(0x802267D0u, hle_memcpy);
                    gm_set_u8(R(30) + 73, R(26));
                    R(5) = R(30);
                    R(4) = 3;
                    R(6) = 76;
                    gm_set_u8(R(30) + 70, R(27));
                    R(7) = 0;
                    R(8) = 0;
                    gm_set_u8(R(30) + 71, R(28));
                    gm_set_u8(R(30) + 72, R(29));
                    R(3) = gm_u32(__FSFD);
                    BL(0x802267FCu, hle_fn_80225640);
                    NV_R(31, R(3));
                } else {
                    NV_R(31, 0 - 22);
                }
            } else {
                NV_R(31, 0 - 101);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = R(30);
            BL(0x80226818u, hle_iosFree);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(31);
}

/* 0x80226940 fn_80226940 - (by use) ISFS_ReadDir(path, names, count)
   called by: fn_801DAB90, gm_sdk_nand.c */
static void isfs_read_dir(GM_CTX) {
    I2_FN(0x80226940u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0 - 101);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0 - 101);
        } else {
            R(0) = gm_u32(__FSFD);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 0)) {
                NV_R(31, 0 - 101);
            } else {
                R(0) = R(4) & 0x1Fu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, 0 - 101);
                } else {
                    R(4) = 64;
                    BL(0x80226990u, hle_strnlen);
                    cr_cmp_u(ctx, 0, R(3), 0x40u);
                    NV_R(31, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(HID_ABE4);
                        R(4) = 320;
                        R(5) = 32;
                        BL(0x802269B4u, hle_iosAllocAligned);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(29, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = R(3) + 63;
                            R(4) = R(26);
                            NV_R(30, R(0) & 0xFFFFFFE0u);
                            R(5) = R(31) + 1;
                            R(3) = R(30);
                            BL(0x802269E0u, hle_memcpy);
                            gm_set_u32(R(29) + 0, R(30));
                            R(3) = 64;
                            R(0) = R(30) + 95;
                            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                            gm_set_u32(R(29) + 4, R(3));
                            NV_R(30, R(0) & 0xFFFFFFE0u);
                            R(3) = 4;
                            gm_set_u32(R(29) + 8, R(30));
                            gm_set_u32(R(29) + 12, R(3));
                            if (CR_BIT(ctx, 2)) {
                                R(5) = 1;
                                R(6) = 1;
                            } else {
                                R(0) = gm_u32(R(28) + 0);
                                R(5) = 2;
                                gm_set_u32(R(30) + 0, R(0));
                                R(6) = 2;
                                gm_set_u32(R(29) + 16, R(27));
                                R(0) = gm_u32(R(28) + 0);
                                R(0) = (int32_t)R(0) * 13;
                                gm_set_u32(R(29) + 20, R(0));
                                gm_set_u32(R(29) + 24, R(30));
                                gm_set_u32(R(29) + 28, R(3));
                            }
                            R(3) = gm_u32(__FSFD);
                            R(7) = R(29);
                            R(4) = 4;
                            BL(0x80226A4Cu, hle_IOS_Ioctlv);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            NV_R(31, R(3));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(30) + 0);
                                gm_set_u32(R(28) + 0, R(0));
                            }
                        } else {
                            NV_R(31, 0 - 22);
                        }
                    } else {
                        NV_R(31, 0 - 101);
                    }
                }
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = R(29);
            BL(0x80226A78u, hle_iosFree);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(31);
}

/* 0x80226AA0 fn_80226AA0 - (by use) ISFS_ReadDirAsync(path, names, count, cb, block)
   called by: fn_801DAB90, gm_sdk_nand.c */
static void isfs_read_dir_async(GM_CTX) {
    I2_FN(0x80226AA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(__FSFD);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 0)) {
                R(0) = R(4) & 0x1Fu;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(4) = 64;
                    BL(0x80226AF4u, hle_strnlen);
                    cr_cmp_u(ctx, 0, R(3), 0x40u);
                    NV_R(31, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(HID_ABE4);
                        R(4) = 320;
                        R(5) = 32;
                        BL(0x80226B18u, hle_iosAllocAligned);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(30, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            gm_set_u32(R(3) + 256, R(28));
                            R(6) = 2;
                            R(0) = R(3) + 63;
                            R(4) = R(25);
                            gm_set_u32(R(3) + 260, R(29));
                            NV_R(29, R(0) & 0xFFFFFFE0u);
                            R(5) = R(31) + 1;
                            gm_set_u32(R(3) + 264, R(6));
                            gm_set_u32(R(3) + 268, R(27));
                            R(3) = R(29);
                            BL(0x80226B58u, hle_memcpy);
                            gm_set_u32(R(30) + 0, R(29));
                            R(3) = 64;
                            R(0) = R(29) + 95;
                            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                            gm_set_u32(R(30) + 4, R(3));
                            R(4) = R(0) & 0xFFFFFFE0u;
                            R(3) = 4;
                            gm_set_u32(R(30) + 8, R(4));
                            gm_set_u32(R(30) + 12, R(3));
                            if (CR_BIT(ctx, 2)) {
                                R(5) = 1;
                                R(6) = 1;
                            } else {
                                R(0) = gm_u32(R(27) + 0);
                                R(5) = 2;
                                gm_set_u32(R(4) + 0, R(0));
                                R(6) = 2;
                                gm_set_u32(R(30) + 16, R(26));
                                R(0) = gm_u32(R(27) + 0);
                                R(0) = (int32_t)R(0) * 13;
                                gm_set_u32(R(30) + 20, R(0));
                                gm_set_u32(R(30) + 24, R(4));
                                gm_set_u32(R(30) + 28, R(3));
                            }
                            R(3) = gm_u32(__FSFD);
                            R(7) = R(30);
                            R(9) = R(30);
                            R(8) = FN__ISFSFUNCCB;
                            R(4) = 4;
                            BL(0x80226BD0u, hle_IOS_IoctlvAsync);
                        } else {
                            R(3) = 0 - 118;
                        }
                        R(11) = R(1) + 48;
                        return;
                    }
                }
            }
        }
    }
    R(3) = 0 - 101;
    R(11) = R(1) + 48;
}

/* 0x80226BF0 ISFS_GetAttr - ISFS_GetAttr(path, owner, group, attr, owner perm, group perm, other perm)
   called by: fn_801D91C0, fn_801D9960, gm_sdk_nand.c */
static void isfs_get_attr(GM_CTX) {
    I2_FN(0x80226BF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    NV_R(23, R(4));
    NV_R(24, R(5));
    NV_R(25, R(6));
    NV_R(26, R(7));
    NV_R(27, R(8));
    NV_R(28, R(9));
    NV_R(29, 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0 - 101);
    } else {
        R(0) = gm_u32(__FSFD);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 0)) {
            NV_R(31, 0 - 101);
        } else {
            R(4) = 64;
            BL(0x80226C40u, hle_strnlen);
            cr_cmp_u(ctx, 0, R(3), 0x40u);
            NV_R(31, R(3));
            if (CR_BIT(ctx, 2)) {
                NV_R(31, 0 - 101);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
                if (CR_BIT(ctx, 2)) {
                    NV_R(31, 0 - 101);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                    if (CR_BIT(ctx, 2)) {
                        NV_R(31, 0 - 101);
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                        if (CR_BIT(ctx, 2)) {
                            NV_R(31, 0 - 101);
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                            if (CR_BIT(ctx, 2)) {
                                NV_R(31, 0 - 101);
                            } else {
                                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(31, 0 - 101);
                                } else {
                                    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(HID_ABE4);
                                        R(4) = 320;
                                        R(5) = 32;
                                        BL(0x80226C94u, hle_iosAllocAligned);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                        NV_R(29, R(3));
                                        if (!CR_BIT(ctx, 2)) {
                                            R(4) = R(30);
                                            R(5) = R(31) + 1;
                                            BL(0x80226CB4u, hle_memcpy);
                                            R(0) = R(29) + 95;
                                            R(3) = gm_u32(__FSFD);
                                            NV_R(30, R(0) & 0xFFFFFFE0u);
                                            R(5) = R(29);
                                            R(7) = R(30);
                                            R(4) = 6;
                                            R(6) = 64;
                                            R(8) = 76;
                                            BL(0x80226CD8u, hle_fn_80225640);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                            NV_R(31, R(3));
                                            if (CR_BIT(ctx, 2)) {
                                                R(0) = gm_u32(R(30) + 0);
                                                gm_set_u32(R(23) + 0, R(0));
                                                R(0) = gm_u16(R(30) + 4);
                                                gm_set_u16(R(24) + 0, R(0));
                                                R(0) = gm_u8(R(30) + 73);
                                                gm_set_u32(R(25) + 0, R(0));
                                                R(0) = gm_u8(R(30) + 70);
                                                gm_set_u32(R(26) + 0, R(0));
                                                R(0) = gm_u8(R(30) + 71);
                                                gm_set_u32(R(27) + 0, R(0));
                                                R(0) = gm_u8(R(30) + 72);
                                                gm_set_u32(R(28) + 0, R(0));
                                            }
                                        } else {
                                            NV_R(31, 0 - 22);
                                        }
                                    } else {
                                        NV_R(31, 0 - 101);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = R(29);
            BL(0x80226D2Cu, hle_iosFree);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(31);
}

/* 0x80226D50 ISFS_GetAttrAsync - ISFS_GetAttrAsync(path, ..., cb, block)
   called by: fn_801D91C0, gm_sdk_nand.c */
static void isfs_get_attr_async(GM_CTX) {
    I2_FN(0x80226D50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, gm_u32(R(1) + 72));
    NV_R(21, R(3));
    NV_R(22, R(4));
    NV_R(23, R(5));
    NV_R(24, R(6));
    NV_R(25, R(7));
    NV_R(26, R(8));
    NV_R(27, R(9));
    NV_R(28, R(10));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(__FSFD);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 0)) {
            R(4) = 64;
            BL(0x80226DA4u, hle_strnlen);
            cr_cmp_u(ctx, 0, R(3), 0x40u);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(22), 0);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                            if (!CR_BIT(ctx, 2)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(HID_ABE4);
                                        R(4) = 320;
                                        R(5) = 32;
                                        BL(0x80226DF8u, hle_iosAllocAligned);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                        NV_R(30, R(3));
                                        if (!CR_BIT(ctx, 2)) {
                                            gm_set_u32(R(3) + 268, R(22));
                                            R(0) = 3;
                                            R(4) = R(21);
                                            R(5) = R(31) + 1;
                                            gm_set_u32(R(3) + 272, R(23));
                                            gm_set_u32(R(3) + 276, R(24));
                                            gm_set_u32(R(3) + 280, R(25));
                                            gm_set_u32(R(3) + 284, R(26));
                                            gm_set_u32(R(3) + 288, R(27));
                                            gm_set_u32(R(3) + 256, R(28));
                                            gm_set_u32(R(3) + 260, R(29));
                                            gm_set_u32(R(3) + 264, R(0));
                                            BL(0x80226E40u, hle_memcpy);
                                            R(0) = R(30) + 95;
                                            R(3) = gm_u32(__FSFD);
                                            R(5) = R(30);
                                            R(10) = R(30);
                                            R(7) = R(0) & 0xFFFFFFE0u;
                                            R(9) = FN__ISFSFUNCCB;
                                            R(4) = 6;
                                            R(6) = 64;
                                            R(8) = 76;
                                            BL(0x80226E6Cu, hle_IOS_IoctlAsync);
                                        } else {
                                            R(3) = 0 - 118;
                                        }
                                        R(11) = R(1) + 64;
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    R(3) = 0 - 101;
    R(11) = R(1) + 64;
}

/* 0x80227040 ISFS_Rename - ISFS_Rename(old, new)
   called by: fn_801D8E20, fn_801D9D20, gm_sdk_nand.c */
static void isfs_rename(GM_CTX) {
    I2_FN(0x80227040u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0 - 101);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 0 - 101);
        } else {
            R(0) = gm_u32(__FSFD);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 0)) {
                NV_R(30, 0 - 101);
            } else {
                R(4) = 64;
                BL(0x80227084u, hle_strnlen);
                cr_cmp_u(ctx, 0, R(3), 0x40u);
                NV_R(30, R(3));
                if (CR_BIT(ctx, 2)) {
                    NV_R(30, 0 - 101);
                } else {
                    R(3) = R(28);
                    R(4) = 64;
                    BL(0x8022709Cu, hle_strnlen);
                    cr_cmp_u(ctx, 0, R(3), 0x40u);
                    NV_R(31, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(HID_ABE4);
                        R(4) = 320;
                        R(5) = 32;
                        BL(0x802270C0u, hle_iosAllocAligned);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(29, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = R(27);
                            R(5) = R(30) + 1;
                            BL(0x802270E0u, hle_memcpy);
                            R(4) = R(28);
                            R(3) = R(29) + 64;
                            R(5) = R(31) + 1;
                            BL(0x802270F0u, hle_memcpy);
                            R(3) = gm_u32(__FSFD);
                            R(5) = R(29);
                            R(4) = 8;
                            R(6) = 128;
                            R(7) = 0;
                            R(8) = 0;
                            BL(0x8022710Cu, hle_fn_80225640);
                            NV_R(30, R(3));
                        } else {
                            NV_R(30, 0 - 22);
                        }
                    } else {
                        NV_R(30, 0 - 101);
                    }
                }
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = R(29);
            BL(0x80227128u, hle_iosFree);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(30);
}

/* 0x802273A0 fn_802273A0 - (by use) ISFS_CreateFile(path, attr, owner, group, other)
   called by: fn_801D84E0, fn_801D85F0, fn_801D9960, gm_sdk_nand.c */
static void isfs_create_file(GM_CTX) {
    I2_FN(0x802273A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    NV_R(30, 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0 - 101);
    } else {
        R(0) = gm_u32(__FSFD);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 0)) {
            NV_R(31, 0 - 101);
        } else {
            R(4) = 64;
            BL(0x802273E8u, hle_strnlen);
            cr_cmp_u(ctx, 0, R(3), 0x40u);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(HID_ABE4);
                R(4) = 320;
                R(5) = 32;
                BL(0x8022740Cu, hle_iosAllocAligned);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(30, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = R(25);
                    R(5) = R(31) + 1;
                    R(3) = R(3) + 6;
                    BL(0x80227430u, hle_memcpy);
                    gm_set_u8(R(30) + 73, R(26));
                    R(5) = R(30);
                    R(4) = 9;
                    R(6) = 76;
                    gm_set_u8(R(30) + 70, R(27));
                    R(7) = 0;
                    R(8) = 0;
                    gm_set_u8(R(30) + 71, R(28));
                    gm_set_u8(R(30) + 72, R(29));
                    R(3) = gm_u32(__FSFD);
                    BL(0x8022745Cu, hle_fn_80225640);
                    NV_R(31, R(3));
                } else {
                    NV_R(31, 0 - 22);
                }
            } else {
                NV_R(31, 0 - 101);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = R(30);
            BL(0x80227478u, hle_iosFree);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(31);
}

/* 0x802275A0 ISFS_Open - ISFS_Open(path, mode): the descriptor
   called by: fn_801D9960, nandOpen, gm_sdk_nand.c */
static void isfs_open(GM_CTX) {
    I2_FN(0x802275A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0 - 101);
    } else {
        R(4) = 64;
        BL(0x802275D8u, hle_strnlen);
        cr_cmp_u(ctx, 0, R(3), 0x40u);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = 320;
            R(5) = 32;
            BL(0x802275FCu, hle_iosAllocAligned);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(28);
                R(5) = R(31) + 1;
                BL(0x8022761Cu, hle_memcpy);
                R(3) = R(30);
                R(4) = R(29);
                BL(0x80227628u, hle_IOS_Open);
                NV_R(31, R(3));
            } else {
                NV_R(31, 0 - 22);
            }
        } else {
            NV_R(31, 0 - 101);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = R(30);
            BL(0x80227644u, hle_iosFree);
        }
    }
    R(3) = R(31);
}

/* 0x80227670 ISFS_OpenAsync - ISFS_OpenAsync(path, mode, cb, block)
   called by: NANDLoggingAddMessageAsync, nandOpen, gm_sdk_nand.c */
static void isfs_open_async(GM_CTX) {
    I2_FN(0x80227670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 64;
        BL(0x802276A4u, hle_strnlen);
        cr_cmp_u(ctx, 0, R(3), 0x40u);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = 320;
            R(5) = 32;
            BL(0x802276C8u, hle_iosAllocAligned);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 256, R(28));
                R(0) = 0;
                R(4) = R(26);
                R(5) = R(31) + 1;
                gm_set_u32(R(3) + 260, R(29));
                gm_set_u32(R(3) + 264, R(0));
                BL(0x802276F8u, hle_memcpy);
                R(3) = R(30);
                R(4) = R(27);
                R(6) = R(30);
                R(5) = FN__ISFSFUNCCB;
                BL(0x80227710u, hle_IOS_OpenAsync);
            } else {
                R(3) = 0 - 118;
            }
            R(11) = R(1) + 32;
            return;
        }
    }
    R(3) = 0 - 101;
    R(11) = R(1) + 32;
}

/* 0x80227730 fn_80227730 - (by use) ISFS_GetFileStats(fd, stats): length and position
   called by: fn_801D9040, gm_sdk_nand.c */
static void isfs_get_file_stats(GM_CTX) {
    I2_FN(0x80227730u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(3));
    NV_R(30, 0);
    NV_R(29, R(4));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0 - 101);
    } else {
        R(0) = R(4) & 0x1Fu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = 320;
            R(5) = 32;
            BL(0x8022777Cu, hle_iosAllocAligned);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(7) = R(30);
                R(4) = 11;
                R(5) = 0;
                R(6) = 0;
                R(8) = 8;
                BL(0x802277ACu, hle_fn_80225640);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(31, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = R(30);
                    R(5) = 8;
                    BL(0x802277C8u, hle_memcpy);
                }
            } else {
                NV_R(31, 0 - 22);
            }
        } else {
            NV_R(31, 0 - 101);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = R(30);
            BL(0x802277E0u, hle_iosFree);
        }
    }
    R(3) = R(31);
}

/* 0x80227800 fn_80227800 - (by use) ISFS_Seek(fd, offset, whence): IOS_Seek
   called by: fn_801D8BD0, fn_801D9960, gm_sdk_nand.c */
static void isfs_seek(GM_CTX) {
    hle_IOS_Seek(ctx, base);
}

/* 0x802278A0 ISFS_Write - (by use) ISFS_Read(fd, buf, size) (the map's ISFS_Write): IOS_Read
   called by: NANDWrite, fn_801D9960, gm_sdk_nand.c */
static void isfs_read(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x1Fu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            hle_IOS_Read(ctx, base);
            return;
        }
    }
    R(3) = 0 - 101;
}

/* 0x802278C0 ISFS_WriteAsync - (by use) ISFS_ReadAsync(fd, buf, size, cb, block) (the map's ISFS_WriteAsync)
   called by: NANDWriteAsync, asyncRoutine, gm_sdk_nand.c */
static void isfs_read_async(GM_CTX) {
    I2_FN(0x802278C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x1Fu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = 320;
            R(5) = 32;
            BL(0x80227910u, hle_iosAllocAligned);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 256, R(30));
                R(0) = 0;
                R(4) = R(28);
                gm_set_u32(R(3) + 260, R(31));
                R(5) = R(29);
                R(7) = R(3);
                R(6) = FN__ISFSFUNCCB;
                gm_set_u32(R(3) + 264, R(0));
                R(3) = R(27);
                BL(0x8022794Cu, hle_IOS_ReadAsync);
            } else {
                R(3) = 0 - 118;
            }
            R(11) = R(1) + 32;
            return;
        }
    }
    R(3) = 0 - 101;
    R(11) = R(1) + 32;
}

/* 0x80227970 fn_80227970 - (by use) ISFS_Write(fd, buf, size): IOS_Write
   called by: fn_801D8AE0, fn_801D9960, gm_sdk_nand.c */
static void isfs_write(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x1Fu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            hle_IOS_Write(ctx, base);
            return;
        }
    }
    R(3) = 0 - 101;
}

/* 0x80227990 fn_80227990 - (by use) ISFS_WriteAsync(fd, buf, size, cb, block)
   called by: asyncRoutine, fn_801D8B50, gm_sdk_nand.c */
static void isfs_write_async(GM_CTX) {
    I2_FN(0x80227990u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x1Fu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(HID_ABE4);
            R(4) = 320;
            R(5) = 32;
            BL(0x802279E0u, hle_iosAllocAligned);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 256, R(30));
                R(0) = 0;
                R(4) = R(28);
                gm_set_u32(R(3) + 260, R(31));
                R(5) = R(29);
                R(7) = R(3);
                R(6) = FN__ISFSFUNCCB;
                gm_set_u32(R(3) + 264, R(0));
                R(3) = R(27);
                BL(0x80227A1Cu, hle_IOS_WriteAsync);
            } else {
                R(3) = 0 - 118;
            }
            R(11) = R(1) + 32;
            return;
        }
    }
    R(3) = 0 - 101;
    R(11) = R(1) + 32;
}

/* 0x80227A40 fn_80227A40 - (by use) ISFS_Close(fd): IOS_Close
   called by: fn_801D9850, fn_801D9D20, fn_801D9F60, gm_sdk_nand.c */
static void isfs_close(GM_CTX) {
    hle_IOS_Close(ctx, base);
}

/* 0x80227A50 ISFS_CloseAsync - ISFS_CloseAsync(fd, cb, block)
   called by: asyncRoutine, fn_801D98C0, gm_sdk_nand.c */
static void isfs_close_async(GM_CTX) {
    I2_FN(0x80227A50u);
    NV_R(31, R(5));
    R(5) = 32;
    NV_R(30, R(4));
    R(4) = 320;
    NV_R(29, R(3));
    R(3) = gm_u32(HID_ABE4);
    BL(0x80227A84u, hle_iosAllocAligned);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(3) + 256, R(30));
        R(0) = 0;
        R(5) = R(3);
        gm_set_u32(R(3) + 260, R(31));
        R(4) = FN__ISFSFUNCCB;
        gm_set_u32(R(3) + 264, R(0));
        R(3) = R(29);
        BL(0x80227AB8u, hle_IOS_CloseAsync);
    } else {
        R(3) = 0 - 118;
    }
}


/* ================================================================== entries (runtime/hle_funcs.txt) */
#define A(i) GM_ARG(i)
GM_HLE_INT (CXGetUncompressedSize, GM_NO_RANGE) { cx_get_uncompressed_size(GM_PASS); }
GM_HLE_INT (CXUncompressLZ, A(1), CX_OUT_MAX) { cx_uncompress_lz(GM_PASS); }
GM_HLE_INT (SCInit, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_init(GM_PASS); }
GM_HLE_INT (SCCheckStatus, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_check_status(GM_PASS); }
GM_HLE_INT (SCReloadConfFileAsync, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_reload_conf_file_async(GM_PASS); }
GM_HLE_INT (OpenCallbackFromReload, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_open_callback_from_reload(GM_PASS); }
GM_HLE_INT (ReadCallbackFromReload, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_read_callback_from_reload(GM_PASS); }
GM_HLE_INT (CloseCallbackFromReload, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_close_callback_from_reload(GM_PASS); }
GM_HLE_INT (fn_801DBD70, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_finish_from_reload(GM_PASS); }
GM_HLE_INT (fn_801DBEB0, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_parse_conf(GM_PASS); }
GM_HLE_INT (fn_801DC100, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE) { sc_find_item(GM_PASS); }
GM_HLE_INT (SCFindByteArrayItem, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE) { sc_find_byte_array_item(GM_PASS); }
GM_HLE_INT (SCReplaceByteArrayItem, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_replace_byte_array_item(GM_PASS); }
GM_HLE_INT (SCFindU32Item, ctx->r[1] - 0x800, 0x800, A(0), 1, SC_CONTROL, SC_CONTROL_SIZE) { sc_find_u8_item(GM_PASS); }
GM_HLE_INT (fn_801DC990, ctx->r[1] - 0x800, 0x800, A(0), 1, SC_CONTROL, SC_CONTROL_SIZE) { sc_find_s8_item(GM_PASS); }
GM_HLE_INT (fn_801DCA70, ctx->r[1] - 0x800, 0x800, A(0), 4, SC_CONTROL, SC_CONTROL_SIZE) { sc_find_u32_item(GM_PASS); }
GM_HLE_INT (fn_801DCC60, GM_NO_RANGE) { sc_flush_unlock(GM_PASS); }
GM_HLE_INT (fn_801DCC70, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_flush_async(GM_PASS); }
GM_HLE_INT (fn_801DCE90, ctx->r[1] - 0x800, 0x800, SC_CONTROL, SC_CONTROL_SIZE, SC_VARS, SC_VARS_SIZE) { sc_flush_callback(GM_PASS); }
GM_HLE_INT (fn_801DD6F0, A(1), A(2)) { sc_setting_value(GM_PASS); }
GM_HLE_INT (fn_801DD8F0, ctx->r[1] - 0x800, 0x800, SC_SETTING_BUF, 17) { sc_get_setting_17(GM_PASS); }
GM_HLE_INT (fn_801DDD20, ctx->r[1] - 0x800, 0x800, A(0), WPAD_CB_SIZE, WPAD_VARS, WPAD_VARS_SIZE) { wpad_send_data(GM_PASS); }
GM_HLE_INT (fn_801DDF00, A(4), WPAD_CB_SIZE) { wpad_queue_report(GM_PASS); }
GM_HLE_INT (fn_801DE010, ctx->r[1] - 0x800, 0x800, A(0), WPAD_CB_SIZE) { wpad_parse_report(GM_PASS); }
GM_HLE_INT (fn_801DE910, ctx->r[1] - 0x800, 0x800, A(4), WPAD_CB_SIZE) { wpad_check_report(GM_PASS); }
GM_HLE_INT (fn_801DE9D0, ctx->r[1] - 0x800, 0x800, A(0), WPAD_CB_SIZE, WPAD_VARS, WPAD_VARS_SIZE, WPAD_BSS, WPAD_BSS_SIZE) { wpad_receive(GM_PASS); }
GM_HLE_INT (fn_801DEB70, ctx->r[1] - 0x800, 0x800, WPAD_VARS, WPAD_VARS_SIZE, WPAD_BSS, WPAD_BSS_SIZE, SC_VARS, SC_VARS_SIZE, SC_CONTROL, SC_CONTROL_SIZE) { wpad_manage(GM_PASS); }
GM_HLE_INT (fn_801DF550, GM_NO_RANGE) { wpad_manage_fiber(GM_PASS); }
GM_HLE_INT (fn_801DF570, ctx->r[1] - 0x800, 0x800, WPAD_VARS, WPAD_VARS_SIZE, WPAD_BSS, WPAD_BSS_SIZE) { wpad_init_cb(GM_PASS); }
GM_HLE_INT (fn_801DFA50, ctx->r[1] - 0x800, 0x800, WPAD_VARS, WPAD_VARS_SIZE, WPAD_BSS, WPAD_BSS_SIZE) { wpad_init(GM_PASS); }
GM_HLE_INT (fn_801DFB00, GM_NO_RANGE) { wpad_wud_tail_1(GM_PASS); }
GM_HLE_INT (fn_801DFB10, GM_NO_RANGE) { wpad_register_allocator(GM_PASS); }
GM_HLE_INT (IPCInit, ctx->r[1] - 0x800, 0x800, IPC_VARS, IPC_VARS_SIZE) { ipc_init(GM_PASS); }
GM_HLE_INT (IPCGetBufferHi, GM_NO_RANGE) { ipc_get_buffer_hi(GM_PASS); }
GM_HLE_INT (IPCGetBufferLo, GM_NO_RANGE) { ipc_get_buffer_lo(GM_PASS); }
GM_HLE_INT (IPCSetBufferLo, IPC_VARS, IPC_VARS_SIZE) { ipc_set_buffer_lo(GM_PASS); }
GM_HLE_INT (strnlen, GM_NO_RANGE) { ios_strnlen(GM_PASS); }
GM_HLE_INT (IPCCltInit, ctx->r[1] - 0x800, 0x800, IPC_VARS, IPC_VARS_SIZE, IPC_BSS, IPC_BSS_SIZE, IOS_HEAP_LO, IOS_HEAP_SIZE) { ipc_clt_init(GM_PASS); }
GM_HLE_INT (iosCreateHeap, ctx->r[1] - 0x800, 0x800, IPC_BSS, IPC_BSS_SIZE, IOS_HEAP_LO, IOS_HEAP_SIZE) { ios_create_heap(GM_PASS); }
GM_HLE_INT (fn_80225EB0, ctx->r[1] - 0x800, 0x800, IPC_BSS, IPC_BSS_SIZE, IOS_HEAP_LO, IOS_HEAP_SIZE) { ios_alloc(GM_PASS); }
GM_HLE_INT (iosAllocAligned, IPC_BSS, IPC_BSS_SIZE, IOS_HEAP_LO, IOS_HEAP_SIZE) { ios_alloc_aligned(GM_PASS); }
GM_HLE_INT (iosFree, ctx->r[1] - 0x800, 0x800, IPC_BSS, IPC_BSS_SIZE, IOS_HEAP_LO, IOS_HEAP_SIZE) { ios_free(GM_PASS); }
GM_HLE_INT (IPCiProfInit, IPC_VARS, IPC_VARS_SIZE, IPC_BSS, IPC_BSS_SIZE) { ipc_prof_init(GM_PASS); }
GM_HLE_INT (ISFS_OpenLib, ctx->r[1] - 0x800, 0x800, ISFS_VARS, ISFS_VARS_SIZE, IPC_VARS, IPC_VARS_SIZE, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_open_lib(GM_PASS); }
GM_HLE_INT (_isfsFuncCb, ctx->r[1] - 0x800, 0x800, ISFS_VARS, ISFS_VARS_SIZE, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_func_cb(GM_PASS); }
GM_HLE_INT (ISFS_CreateFile, ctx->r[1] - 0x800, 0x800, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_create_dir(GM_PASS); }
GM_HLE_INT (fn_80226940, ctx->r[1] - 0x800, 0x800, A(1), 0x1000, A(2), 4, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_read_dir(GM_PASS); }
GM_HLE_INT (fn_80226AA0, ctx->r[1] - 0x800, 0x800, A(2), 4, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_read_dir_async(GM_PASS); }
GM_HLE_INT (ISFS_GetAttr, ctx->r[1] - 0x800, 0x800, A(1), 4, A(2), 2, A(3), 4, A(4), 4, A(5), 4, A(6), 4, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_get_attr(GM_PASS); }
GM_HLE_INT (ISFS_GetAttrAsync, ctx->r[1] - 0x800, 0x800, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_get_attr_async(GM_PASS); }
GM_HLE_INT (ISFS_Rename, ctx->r[1] - 0x800, 0x800, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_rename(GM_PASS); }
GM_HLE_INT (fn_802273A0, ctx->r[1] - 0x800, 0x800, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_create_file(GM_PASS); }
GM_HLE_INT (ISFS_Open, ctx->r[1] - 0x800, 0x800, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_open(GM_PASS); }
GM_HLE_INT (ISFS_OpenAsync, ctx->r[1] - 0x800, 0x800, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_open_async(GM_PASS); }
GM_HLE_INT (fn_80227730, ctx->r[1] - 0x800, 0x800, A(1), 8, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_get_file_stats(GM_PASS); }
GM_HLE_INT (fn_80227800, GM_NO_RANGE) { isfs_seek(GM_PASS); }
GM_HLE_INT (ISFS_Write, A(1), A(2)) { isfs_read(GM_PASS); }
GM_HLE_INT (ISFS_WriteAsync, ctx->r[1] - 0x800, 0x800, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_read_async(GM_PASS); }
GM_HLE_INT (fn_80227970, GM_NO_RANGE) { isfs_write(GM_PASS); }
GM_HLE_INT (fn_80227990, ctx->r[1] - 0x800, 0x800, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_write_async(GM_PASS); }
GM_HLE_INT (fn_80227A40, GM_NO_RANGE) { isfs_close(GM_PASS); }
GM_HLE_INT (ISFS_CloseAsync, ctx->r[1] - 0x800, 0x800, IOS_HEAP_LO, IOS_HEAP_SIZE, IPC_BSS, IPC_BSS_SIZE) { isfs_close_async(GM_PASS); }
