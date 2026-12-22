/* gm_hbm_2.c - the HOME Menu's private copies of the libraries below it, as register-exact natives (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 7): 0x80180020-0x80194950. The HOME Menu itself is 0x80171400-0x80180020.
 *
 * What is here, in the order of the addresses:
 *   - nw4hbm::lyt, an older nw4r::lyt: Layout's last functions, Material, Pane, Picture, TextBox, Window;
 *   - nw4hbm::math: sine, cosine and arctangent from tables;
 *   - nw4hbm::ut: the character readers, CharWriter, the linked lists, ResFont, TagProcessorBase and TextWriterBase
 *     (char and wchar_t; of the char ones only what TagProcessorBase<char> needs is ever called);
 *   - the menu's sound player, the SDK's MIDI libraries: MIX (16 mixer channels on AX voices), SYN (a wave table
 *     synthesizer) and SEQ (MIDI file sequences). The symbol map calls 0x80191250 "SetTRKConnected", MetroTRK's: the
 *     body is MIXSetSoundMode;
 *   - 0x801948D0, not the HOME Menu's: a destructor of the game's sound unit (gm_snd.c), which goes on after it.
 *
 * Material's memory (+88) holds its arrays one after the other, the counts in the bits of +76 (reserved) and +80 (used):
 *   textures (32 bytes each), texture matrices (20), texture coordinates (4), then the channel control, the material's
 *   colour, the swap table, the indirect matrices (20), the indirect stages, the TEV stages, the alpha test, the blending.
 *
 * Names: the symbol map has four names here, one of them wrong (above). The C names and the comments are by use, from
 * the bodies, the vtables and the type records; the entries keep the map's names (hle_funcs.txt).
 *
 * Converted from the recompiled bodies by a script, the branches restructured (if / else, for (;;) loops with
 * GM_LOOP() on every edge the PowerPC code branches back on, switch for the jump tables, no jumps), checked
 * against the PowerPC control flow (the same statements, conditions, polls and returns in the same order on
 * every path); set_ind_tex_mtx by hand. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (library code: its variables are part of a save state) */

/* ---- sizes of what the entries may change (GM_HLE_INT's ranges: the object, the stack, the libraries' bss. What
   they change through other objects - AX's voices, the layouts' heap, the fifo - is not in them) */
#define GM_NO_RANGE             0, 0        /* (changes no memory) */
#define MATERIAL_SIZE           92
#define PANE_SIZE               212
#define PICTURE_SIZE            244
#define TEXTBOX_SIZE            256
#define WINDOW_SIZE             260
#define FONT_SIZE               24
#define CHARWRITER_SIZE         76
#define TEXTWRITER_SIZE         96
#define SYN_VOICE_SIZE          76
#define SYN_SIZE                9224        /* a synthesizer, with its table of voices by channel and key */
#define SEQ_SIZE                9884        /* a sequence: its synthesizer at +20, 16 tracks (40) at +9244 */
#define HBM2_BSS                0x80378008u, 0xC08  /* the libraries' bss, 0x80378008-0x80378C10 */

#define IND_MTX_ENTRIES         6           /* set_ind_tex_mtx: the matrix is in f2-f7, its absolute values in f8-f13 */
#define IND_MTX_FIRST           2
#define IND_MTX_ABS             8
#define IND_MTX_EXP_MAX         46          /* (the exponent the GX takes: -17 .. 46) */
#define IND_MTX_EXP_MIN         (-17)

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */

/* set_ind_tex_mtx's tests, in the PowerPC order: they stop at the first entry that decides (CR0 stays as that one left it) */
static int ind_mtx_any_at_least(ppc_context *ctx, int limit) {
    for (int i = 0; i < IND_MTX_ENTRIES; i++) {
        cr_fcmp(ctx, 0, F(IND_MTX_ABS + i), F(limit));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) return 1;
    }
    return 0;
}
static int ind_mtx_all_below(ppc_context *ctx, int limit) {
    for (int i = 0; i < IND_MTX_ENTRIES; i++) {
        cr_fcmp(ctx, 0, F(IND_MTX_ABS + i), F(limit));
        if (!CR_BIT(ctx, 0)) return 0;
    }
    return 1;
}
static void ind_mtx_scale(ppc_context *ctx, int factor) {
    for (int i = 0; i < 2 * IND_MTX_ENTRIES; i++) FS(IND_MTX_FIRST + i, F(IND_MTX_FIRST + i) * F(factor));
}

/* ---- addresses (all by use; D_<address> where the use is not clear), then constants F_<value> */
#define FN_8017E490                  0x8017E490u /* fn_8017E490 (a function pointer) */
#define FN_80180770                  0x80180770u /* color_ctor (a function pointer) */
#define FN_8018B090                  0x8018B090u /* tag_processor_c_dtor (a function pointer) */
#define FN_8018B5F0                  0x8018B5F0u /* tag_processor_w_dtor (a function pointer) */
#define FN_80193E40                  0x80193E40u /* syn_voice_dropped (a function pointer) */
#define F_0                          0x802F5E48u /* 0f */
#define F_0_5                        0x802F5E4Cu /* 0.5f */
#define MAT_COLOR_0                  0x802F5E50u /* a TEV colour (0, 0, 0, 0); +0x10 0.5f */
#define MAT_COLOR_0_10               0x802F5E60u /* MAT_COLOR_0 + 0x10 */
#define F_0_711111                   0x802F5E64u /* 0.711111128f */
#define F_0_5E68                     0x802F5E68u /* 0f */
#define MAT_F_1                      0x802F5E6Cu /* 1.0f */
#define MAT_F_2                      0x802F5E70u /* 2.0f */
#define D_U2F                        0x802F5E78u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define PANE_CONSTS                  0x802F5E80u /* 0.0f, 1.0f, pi / 180, 1 / 255 (floats) */
#define PANE_CONSTS_4                0x802F5E84u /* PANE_CONSTS + 0x4 */
#define PANE_CONSTS_8                0x802F5E88u /* PANE_CONSTS + 0x8 */
#define PANE_CONSTS_C                0x802F5E8Cu /* PANE_CONSTS + 0xC */
#define PANE_CONSTS_10               0x802F5E90u /* PANE_CONSTS + 0x10 */
#define PANE_F_0_5                   0x802F5E98u /* 0.5f */
#define PANE_F_0                     0x802F5EA0u /* 0.0f */
#define F_0_5EA8                     0x802F5EA8u /* 0f */
#define D_802F5EB0                   0x802F5EB0u /* 0x4330000080000000; +8 0.5f, 1.0f */
#define D_802F5EB0_8                 0x802F5EB8u /* D_802F5EB0 + 0x8 */
#define D_802F5EB0_C                 0x802F5EBCu /* D_802F5EB0 + 0xC */
#define F_0_5EC0                     0x802F5EC0u /* 0f */
#define D_U2F_5EC8                   0x802F5EC8u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define D_I2F                        0x802F5ED0u /* the int-to-float magic (double 0x4330000080000000) */
#define F_65536                      0x802F5ED8u /* 65536f */
#define MATH_F_0                     0x802F5EDCu /* 0.0f, 1.0f, then the arctangent's octants 32, 64, -32, -64, 128, -128 */
#define MATH_F_0_8                   0x802F5EE4u /* MATH_F_0 + 0x8 */
#define MATH_F_0_C                   0x802F5EE8u /* MATH_F_0 + 0xC */
#define MATH_F_0_14                  0x802F5EF0u /* MATH_F_0 + 0x14 */
#define MATH_F_0_18                  0x802F5EF4u /* MATH_F_0 + 0x18 */
#define MATH_F_0_1C                  0x802F5EF8u /* MATH_F_0 + 0x1C */
#define F_0_5F00                     0x802F5F00u /* 0f */
#define F_1                          0x802F5F04u /* 1f */
#define D_I2F_5F08                   0x802F5F08u /* the int-to-float magic (double 0x4330000080000000) */
#define F_0_5_5F10                   0x802F5F10u /* 0.5f */
#define D_U2F_5F18                   0x802F5F18u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define D_I2F_5F20                   0x802F5F20u /* the int-to-float magic (double 0x4330000080000000) */
#define F_0_5F28                     0x802F5F28u /* 0f */
#define D_I2F_5F30                   0x802F5F30u /* the int-to-float magic (double 0x4330000080000000) */
#define F_0_5_5F38                   0x802F5F38u /* 0.5f */
#define SYN_ENV_CONSTS               0x802F5F40u /* the envelope's constants (floats, and the int-to-float magic at +0x18) */
#define SYN_ENV_CONSTS_8             0x802F5F48u /* SYN_ENV_CONSTS + 0x8 */
#define SYN_ENV_CONSTS_C             0x802F5F4Cu /* SYN_ENV_CONSTS + 0xC */
#define SYN_ENV_CONSTS_10            0x802F5F50u /* SYN_ENV_CONSTS + 0x10 */
#define SYN_ENV_CONSTS_18            0x802F5F58u /* SYN_ENV_CONSTS + 0x18 */
#define F_1_5F60                     0x802F5F60u /* 1f */
#define F_32000                      0x802F5F64u /* 32000f */
#define D_U2F_5F68                   0x802F5F68u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define SYN_F_65536                  0x802F5F70u /* 65536.0f */
#define SEQ_CONSTS                   0x802F5F78u /* the tempo's constants: 1000000.0f, 65536.0f, 96.0f, 32000.0f; +0x18 the magic, +0x20 the tick factor */
#define SEQ_CONSTS_4                 0x802F5F7Cu /* SEQ_CONSTS + 0x4 */
#define SEQ_CONSTS_8                 0x802F5F80u /* SEQ_CONSTS + 0x8 */
#define SEQ_CONSTS_C                 0x802F5F84u /* SEQ_CONSTS + 0xC */
#define SEQ_CONSTS_10                0x802F5F88u /* SEQ_CONSTS + 0x10 */
#define SEQ_CONSTS_18                0x802F5F90u /* SEQ_CONSTS + 0x18 */
#define SEQ_CONSTS_20                0x802F5F98u /* SEQ_CONSTS + 0x20 */
#define D_8032B288                   0x8032B288u /* (data, by use) */
#define D_8032B2A8                   0x8032B2A8u /* (data, by use) */
#define VT_MATERIAL                  0x8032B2C8u /* Material's vtable */
#define VT_MATERIAL_18               0x8032B2E0u /* VT_MATERIAL + 0x18 */
#define VT_PANE                      0x8032B310u /* Pane's vtable */
#define VT_PICTURE                   0x8032B378u /* Picture's vtable */
#define VT_RESOURCE_ACCESSOR         0x8032B418u /* ResourceAccessor's vtable */
#define TEXT_NEW_LINE                0x8032B430u /* L"\n" */
#define VT_TEXTBOX                   0x8032B434u /* TextBox's vtable */
#define WINDOW_FLIPS                 0x8032B4E0u /* the texture coordinates of the frame's corners, by how the texture is turned over */
#define WINDOW_FLIPS_8               0x8032B4E8u /* WINDOW_FLIPS + 0x8 */
#define WINDOW_FLIPS_9               0x8032B4E9u /* WINDOW_FLIPS + 0x9 */
#define WINDOW_FLIPS_A               0x8032B4EAu /* WINDOW_FLIPS + 0xA */
#define WINDOW_FLIPS_12              0x8032B4F2u /* WINDOW_FLIPS + 0x12 */
#define WINDOW_FLIPS_13              0x8032B4F3u /* WINDOW_FLIPS + 0x13 */
#define WINDOW_FLIPS_14              0x8032B4F4u /* WINDOW_FLIPS + 0x14 */
#define WINDOW_FLIPS_1C              0x8032B4FCu /* WINDOW_FLIPS + 0x1C */
#define WINDOW_FLIPS_1D              0x8032B4FDu /* WINDOW_FLIPS + 0x1D */
#define WINDOW_FLIPS_28              0x8032B508u /* WINDOW_FLIPS + 0x28 */
#define WINDOW_FLIPS_30              0x8032B510u /* WINDOW_FLIPS + 0x30 */
#define WINDOW_FLIPS_31              0x8032B511u /* WINDOW_FLIPS + 0x31 */
#define VT_WINDOW                    0x8032B51Cu /* Window's vtable */
#define MATH_SIN_COS                 0x8032B5C8u /* sine, cosine and their steps, 16 bytes each */
#define MATH_ATAN                    0x8032C5D8u /* arctangent and its step, 8 bytes each */
#define FONT_READERS                 0x8032C6E0u /* the four character readers (pointers to members): UTF-8, UTF-16, Shift JIS, CP1252 */
#define FONT_READERS_C               0x8032C6ECu /* FONT_READERS + 0xC */
#define FONT_READERS_18              0x8032C6F8u /* FONT_READERS + 0x18 */
#define FONT_READERS_24              0x8032C704u /* FONT_READERS + 0x24 */
#define VT_RES_FONT                  0x8032C710u /* ResFont's vtable */
#define FONT_READER_CP1252           0x8032C7F0u /* the reader a font starts with */
#define FONT_READER_CP1252_4         0x8032C7F4u /* FONT_READER_CP1252 + 0x4 */
#define FONT_READER_CP1252_8         0x8032C7F8u /* FONT_READER_CP1252 + 0x8 */
#define VT_RES_FONT_BASE             0x8032C800u /* ResFontBase's vtable */
#define VT_FONT                      0x8032C858u /* Font's vtable */
#define VT_TAG_PROCESSOR_W           0x8032C8B0u /* TagProcessorBase<wchar_t>'s vtable */
#define VT_TAG_PROCESSOR_C           0x8032C8F8u /* TagProcessorBase<char>'s vtable */
#define MIX_TABLES                   0x8032C940u /* the volumes by tenths of a decibel; +0x790 the pan's attenuations, +0x990 / +0xA90 the same for DPL2 */
#define MIX_TABLES_790               0x8032D0D0u /* MIX_TABLES + 0x790 */
#define MIX_TABLES_990               0x8032D2D0u /* MIX_TABLES + 0x990 */
#define MIX_TABLES_A90               0x8032D3D0u /* MIX_TABLES + 0xA90 */
#define SYN_KEY_FACTORS              0x8032D4D0u /* a factor for each key (floats) */
#define SYN_ATTENUATIONS             0x8032D6D0u /* the attenuation of each of the 128 velocities / volumes */
#define SYN_ATTACK                   0x8032D8D0u /* the attack's attenuations */
#define SYN_CENTS                    0x8032DA60u /* the frequency ratios of cents and of semitones */
#define SYN_CENTS_190                0x8032DBF0u /* SYN_CENTS + 0x190 */
#define SYN_CENTS_1C0                0x8032DC20u /* SYN_CENTS + 0x1C0 */
#define SYN_CENTS_1F0                0x8032DC50u /* SYN_CENTS + 0x1F0 */
#define D_8032DE50                   0x8032DE50u /* a table (data, by use) */
#define VT_SND_MGR                   0x8032DFC4u /* the game's sound object's vtable */
#define LYT_ALLOCATOR_PTR            0x80378008u /* nw4hbm::lyt's allocator */
#define LYT_PANE_RTTI                0x80378010u /* Pane's type record */
#define LYT_PICTURE_RTTI             0x80378018u /* Picture's type record */
#define LYT_TEXTBOX_RTTI             0x80378020u /* TextBox's type record */
#define LYT_WINDOW_RTTI              0x80378028u /* Window's type record */
#define CW_FOG_INIT                  0x80378030u /* the fog colour below is set */
#define CW_FOG_COLOR                 0x80378034u /* the fog's colour: 0 */
#define CW_LOADED_TEXTURE            0x80378038u /* the glyph sheet loaded last */
#define TAG_C_DTOR_NODE              0x80378048u /* the destructor chain's node */
#define TAG_W_DTOR_NODE              0x80378054u /* the destructor chain's node */
#define TAG_C_DEFAULT                0x80378064u /* the default TagProcessorBase<char> */
#define TAG_W_DEFAULT                0x8037806Cu /* the default TagProcessorBase<wchar_t> */
#define TAG_C_INIT                   0x80378070u /* it has been made */
#define TAG_W_INIT                   0x80378071u /* it has been made */
#define SYN_VOICE_TO_AX              0x80378078u /* the AX voice of each mixer channel (16) */
#define SYN_AX_TO_VOICE              0x80378088u /* the mixer channel of each AX voice */
#define MIX_SOUND_MODE               0x803780E8u /* the sound mode */
#define MIX_CHANNELS                 0x803780ECu /* the mixer channels (a pointer); +4 the 16 (100 bytes each), +0x644 MIX is ready */
#define MIX_CHANNELS_4               0x803780F0u /* MIX_CHANNELS + 0x4 */
#define MIX_CHANNELS_644             0x80378730u /* MIX_CHANNELS + 0x644 */
#define SYN_LIST                     0x80378738u /* the synthesizers */
#define SYN_VOICES                   0x8037873Cu /* the voices (a pointer); +4 the 16 (76 bytes each) */
#define SYN_VOICES_4                 0x80378740u /* SYN_VOICES + 0x4 */
#define SYN_READY                    0x80378C00u /* SYN is ready */
#define SEQ_LIST                     0x80378C08u /* the sequences */
#define SEQ_READY                    0x80378C0Cu /* SEQ is ready */
#define SND_MGR                      0x8042A48Cu /* the game's sound object (gm_snd.c) */
#define DIV255_MAGIC                 0x80808081u /* not an address: the compiler's multiplier for a division by 255 */

/* ================================================================== nw4hbm::lyt: Layout (the rest of it: gm_hbm_1.c) */

/* 0x80180020 GetLayoutRect__Q36nw4hbm3lyt6LayoutCFv - Layout::GetLayoutRect: the screen's rectangle, from 0 or centred
   called by: fn_80175F70, fn_80178C50 */
static void layout_get_rect(GM_CTX) {
    R(0) = gm_u8(R(4) + 32);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x802F0000u;
        LFS(2, R(4) + 28);
        LFS(0, F_0);
        LFS(1, R(4) + 24);
        STFS(R(3) + 0, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 1);
        STFS(R(3) + 12, 2);
    } else {
        LFS(4, R(4) + 28);
        R(5) = 0x802F0000u;
        LFS(1, R(4) + 24);
        ctx->f[3].u = ctx->f[4].u ^ 0x8000000000000000ull;
        LFS(2, F_0_5);
        ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
        FS(5, F(1) * F(2));
        FS(3, F(3) * F(2));
        FS(1, F(4) * F(2));
        STFS(R(3) + 8, 5);
        FS(0, F(0) * F(2));
        STFS(R(3) + 4, 1);
        STFS(R(3) + 0, 0);
        STFS(R(3) + 12, 3);
    }
}

/* 0x80180090 fn_80180090 (by use) - Layout::SetTagProcessor: for every TextBox (the root, its children, theirs; deeper through itself)
   called by: the table at 8032B268 */
static void layout_set_tag_processor(GM_CTX) {
    I2_FN(0x80180090u);
    NV_R(25, gm_u32(R(3) + 16));
    NV_R(31, R(4));
    R(12) = gm_u32(R(25) + 0);
    R(3) = R(25);
    NV_R(24, LYT_TEXTBOX_RTTI);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x801800C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            break;
        }
        GM_LOOP();
        cr_cmp_u(ctx, 0, R(3), R(24));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            break;
        }
        R(3) = gm_u32(R(3) + 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = R(25);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) gm_set_u32(R(3) + 244, R(31));
    NV_R(30, gm_u32(R(25) + 20));
    NV_R(27, R(25) + 20);
    NV_R(24, LYT_TEXTBOX_RTTI);
    for (;;) {
        cr_cmp_u(ctx, 0, R(30), R(27));
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
        NV_R(25, R(30) - 4);
        R(12) = gm_u32(R(25) + 0);
        R(3) = R(25);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8018013Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                break;
            }
            GM_LOOP();
            cr_cmp_u(ctx, 0, R(3), R(24));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                break;
            }
            R(3) = gm_u32(R(3) + 0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(3) = R(25);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) gm_set_u32(R(3) + 244, R(31));
        NV_R(29, gm_u32(R(25) + 20));
        NV_R(26, R(25) + 20);
        for (;;) {
            cr_cmp_u(ctx, 0, R(29), R(26));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            NV_R(25, R(29) - 4);
            R(12) = gm_u32(R(25) + 0);
            R(3) = R(25);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x801801A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            for (;;) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    break;
                }
                GM_LOOP();
                cr_cmp_u(ctx, 0, R(3), R(24));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    break;
                }
                R(3) = gm_u32(R(3) + 0);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(3) = R(25);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) gm_set_u32(R(3) + 244, R(31));
            { uint32_t ea_ = R(25) + 20; R(28) = ld32(base, ea_); R(25) = ea_; }
            for (;;) {
                cr_cmp_u(ctx, 0, R(28), R(25));
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(4) = R(31);
                R(3) = R(28) - 4;
                BL(0x801801FCu, fn_8017F7A0);
                NV_R(28, gm_u32(R(28) + 0));
            }
            NV_R(29, gm_u32(R(29) + 0));
        }
        NV_R(30, gm_u32(R(30) + 0));
    }
}

/* 0x80180240 fn_80180240 (by use) - Layout::BuildPaneObj(kind, block, resources): 'pan1', 'pic1', 'txt1', 'wnd1', 'bnd1'
   called by: fn_8017FAB0 */
static void layout_build_pane(GM_CTX) {
    I2_FN(0x80180240u);
    R(0) = R(3) + 0x8F9F0000u;
    cr_cmp_u(ctx, 0, R(0), 0x6E31u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80380000u;
        NV_R(31, R(4));
        R(3) = gm_u32(LYT_ALLOCATOR_PTR);
        R(4) = 212;
        BL(0x801802A4u, MEMAllocFromAllocator_801D5540);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else if (!CR_BIT(ctx, 2)) {
            R(4) = R(31);
            BL(0x801802B8u, hle_fn_801836B0);
        }
    } else {
        R(0) = R(3) + 0x8F970000u;
        cr_cmp_u(ctx, 0, R(0), 0x6331u);
        if (CR_BIT(ctx, 2)) {
            R(8) = gm_u32(R(5) + 0);
            R(3) = 0x80380000u;
            R(7) = gm_u32(R(5) + 4);
            NV_R(31, R(4));
            R(6) = gm_u32(R(5) + 8);
            R(4) = 236;
            R(0) = gm_u32(R(5) + 12);
            gm_set_u32(R(1) + 56, R(8));
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            gm_set_u32(R(1) + 60, R(7));
            gm_set_u32(R(1) + 64, R(6));
            gm_set_u32(R(1) + 68, R(0));
            BL(0x801802F8u, MEMAllocFromAllocator_801D5540);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else if (!CR_BIT(ctx, 2)) {
                R(4) = R(31);
                R(5) = R(1) + 56;
                BL(0x80180310u, hle_fn_801846A0);
            }
        } else {
            R(0) = R(3) + 0x8B880000u;
            cr_cmp_u(ctx, 0, R(0), 0x7431u);
            if (CR_BIT(ctx, 2)) {
                R(8) = gm_u32(R(5) + 0);
                R(3) = 0x80380000u;
                R(7) = gm_u32(R(5) + 4);
                NV_R(31, R(4));
                R(6) = gm_u32(R(5) + 8);
                R(4) = 256;
                R(0) = gm_u32(R(5) + 12);
                gm_set_u32(R(1) + 40, R(8));
                R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                gm_set_u32(R(1) + 44, R(7));
                gm_set_u32(R(1) + 48, R(6));
                gm_set_u32(R(1) + 52, R(0));
                BL(0x80180350u, MEMAllocFromAllocator_801D5540);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                } else if (!CR_BIT(ctx, 2)) {
                    R(4) = R(31);
                    R(5) = R(1) + 40;
                    BL(0x80180368u, hle_fn_80184C60);
                }
            } else {
                R(0) = R(3) + 0x88920000u;
                cr_cmp_u(ctx, 0, R(0), 0x6431u);
                if (CR_BIT(ctx, 2)) {
                    R(8) = gm_u32(R(5) + 0);
                    R(3) = 0x80380000u;
                    R(7) = gm_u32(R(5) + 4);
                    NV_R(31, R(4));
                    R(6) = gm_u32(R(5) + 8);
                    R(4) = 260;
                    R(0) = gm_u32(R(5) + 12);
                    gm_set_u32(R(1) + 24, R(8));
                    R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                    gm_set_u32(R(1) + 28, R(7));
                    gm_set_u32(R(1) + 32, R(6));
                    gm_set_u32(R(1) + 36, R(0));
                    BL(0x801803A8u, MEMAllocFromAllocator_801D5540);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0;
                    } else if (!CR_BIT(ctx, 2)) {
                        R(4) = R(31);
                        R(5) = R(1) + 24;
                        BL(0x801803C0u, hle_fn_801860B0);
                    }
                } else {
                    R(0) = R(3) + 0x9D920000u;
                    cr_cmp_u(ctx, 0, R(0), 0x6431u);
                    if (CR_BIT(ctx, 2)) {
                        R(8) = gm_u32(R(5) + 0);
                        R(3) = 0x80380000u;
                        R(7) = gm_u32(R(5) + 4);
                        NV_R(31, R(4));
                        R(6) = gm_u32(R(5) + 8);
                        R(4) = 212;
                        R(0) = gm_u32(R(5) + 12);
                        gm_set_u32(R(1) + 8, R(8));
                        R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                        gm_set_u32(R(1) + 12, R(7));
                        gm_set_u32(R(1) + 16, R(6));
                        gm_set_u32(R(1) + 20, R(0));
                        BL(0x80180400u, MEMAllocFromAllocator_801D5540);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0;
                        } else if (!CR_BIT(ctx, 2)) {
                            R(4) = R(31);
                            R(5) = R(1) + 8;
                            BL(0x80180418u, fn_8017E380);
                        }
                    } else {
                        R(3) = 0;
                    }
                }
            }
        }
    }
}


/* ================================================================== nw4hbm::lyt: Material */

/* 0x80180440 fn_80180440 (by use) - a texture matrix (3 x 4) from a TexSRT: scale and rotation about the middle, then the move
   called by: material_setup_gx */
static void calc_texture_mtx(GM_CTX) {
    I2_FN(0x80180440u);
    LFS(1, R(4) + 8);
    NV_R(31, MAT_COLOR_0);
    NV_R(30, R(4));
    LFS(2, MAT_COLOR_0_10);
    LFS(0, F_0_711111);
    NV_R(29, R(3));
    FS(1, F(0) * F(1));
    STFS(R(1) + 8, 2);
    STFS(R(1) + 12, 2);
    BL(0x8018048Cu, hle_fn_80188630);
    LFS(2, R(30) + 8);
    FMR(31, 1);
    LFS(0, F_0_711111);
    FS(1, F(0) * F(2));
    BL(0x801804A0u, hle_fn_801885B0);
    LFS(3, R(30) + 12);
    ctx->f[5].u = ctx->f[1].u ^ 0x8000000000000000ull;
    LFS(2, R(1) + 8);
    FS(9, F(1) * F(3));
    LFS(8, F_0_5E68);
    FS(11, F(31) * F(3));
    LFS(0, R(30) + 16);
    LFS(6, R(1) + 12);
    ctx->f[4].u = ctx->f[2].u ^ 0x8000000000000000ull;
    FS(12, F(5) * F(0));
    LFS(3, R(30) + 0);
    FS(10, F(31) * F(0));
    LFS(1, R(30) + 4);
    FS(5, F(3) + F(2));
    LFS(0, MAT_F_1);
    FS(2, F(1) + F(6));
    STFS(R(29) + 0, 11);
    ctx->f[7].u = ctx->f[6].u ^ 0x8000000000000000ull;
    FS(1, F(9) * F(4));
    STFS(R(29) + 4, 12);
    FS(3, F(11) * F(4));
    FS(6, F(12) * F(7));
    STFS(R(29) + 8, 8);
    FS(1, F(2) + F(1));
    FS(4, F(5) + F(3));
    STFS(R(29) + 16, 9);
    FS(3, F(10) * F(7));
    STFS(R(29) + 20, 10);
    FS(2, F(6) + F(4));
    FS(1, F(3) + F(1));
    STFS(R(29) + 24, 8);
    STFS(R(29) + 12, 2);
    STFS(R(29) + 28, 1);
    STFS(R(29) + 32, 8);
    STFS(R(29) + 36, 8);
    STFS(R(29) + 40, 0);
    STFS(R(29) + 44, 8);
}

/* 0x80180560 fn_80180560 (by use) - an indirect matrix to the GX: scaled by 2 until its biggest entry is in 0.5 .. 1, with the exponent
   called by: material_setup_gx */
static void set_ind_tex_mtx(GM_CTX) {
    I2_FN(0x80180560u);
    R(5) = MAT_COLOR_0;
    LFS(2, R(4) + 0);
    LFS(3, R(4) + 4);
    LFS(4, R(4) + 8);
    LFS(5, R(4) + 12);
    LFS(6, R(4) + 16);
    LFS(7, R(4) + 20);
    for (int i = 0; i < IND_MTX_ENTRIES; i++) ctx->f[IND_MTX_ABS + i].u = ctx->f[IND_MTX_FIRST + i].u & ~0x8000000000000000ull;
    LFS(0, MAT_F_1);
    R(6) = 0;
    if (ind_mtx_any_at_least(ctx, 0)) {
        LFS(1, MAT_COLOR_0_10);
        LFS(0, MAT_F_1);
        for (;;) {                              /* halved until every entry is below 1 */
            R(0) = (uint32_t)(int8_t)R(6);
            cr_cmp_s(ctx, 0, (int32_t)R(0), IND_MTX_EXP_MAX);
            if (!CR_BIT(ctx, 0)) break;
            ind_mtx_scale(ctx, 1);
            R(6) = R(6) + 1;
            if (!ind_mtx_any_at_least(ctx, 0)) break;
            GM_LOOP();
        }
    } else {
        LFS(1, MAT_COLOR_0_10);
        if (ind_mtx_all_below(ctx, 1)) {
            LFS(0, MAT_F_2);
            for (;;) {                          /* doubled until one is at least 0.5 */
                R(6) = R(6) - 1;
                ind_mtx_scale(ctx, 0);
                if (!ind_mtx_all_below(ctx, 1)) break;
                R(0) = (uint32_t)(int8_t)R(6);
                cr_cmp_s(ctx, 0, (int32_t)R(0), IND_MTX_EXP_MIN);
                if (!CR_BIT(ctx, 1)) break;
                GM_LOOP();
            }
        }
    }
    STFS(R(1) + 8, 2);
    R(4) = R(1) + 8;
    R(5) = (uint32_t)(int8_t)R(6);
    STFS(R(1) + 12, 3);
    STFS(R(1) + 16, 4);
    STFS(R(1) + 20, 5);
    STFS(R(1) + 24, 6);
    STFS(R(1) + 28, 7);
    BL(0x80180758u, fn_801C7E00);
}

/* 0x80180770 fn_80180770 (by use) - ut::Color's constructor: white
   called by: material_ctor, picture_ctor, textbox_ctor, window_ctor */
static void color_ctor(GM_CTX) {
    R(0) = 0xFFFFFFFFu;
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80180780 fn_80180780 (by use) - Material's constructor from the layout file's block
   called by: picture_ctor, textbox_ctor, window_ctor */
static void material_ctor(GM_CTX) {
    I2_FN(0x80180780u);
    R(0) = R(3) + 28;
    R(6) = VT_MATERIAL;
    NV_R(14, 0);
    gm_set_u32(R(3) + 0, R(6));
    R(7) = 0x80180000u;
    NV_R(16, R(4));
    R(6) = 0x80180000u;
    NV_R(17, R(5));
    R(4) = FN_80180770;
    R(5) = FN_8017E490;
    gm_set_u32(R(3) + 24, R(14));
    NV_R(15, R(3));
    R(6) = 4;
    gm_set_u32(R(3) + 28, R(0));
    R(7) = 4;
    gm_set_u32(R(3) + 32, R(0));
    R(3) = R(3) + 60;
    BL(0x801807E0u, __construct_array_802DC9A0);
    R(4) = 0x802F0000u;
    R(7) = 255;
    R(5) = MAT_COLOR_0;
    R(0) = gm_u32(R(15) + 80);
    R(11) = (uint32_t)(int16_t)gm_u16(MAT_COLOR_0);
    R(4) = R(16);
    R(3) = gm_u32(R(15) + 76);
    R(0) = R(0) & 0x1Fu;
    R(10) = (uint32_t)(int16_t)gm_u16(R(5) + 2);
    R(6) = R(3) & 0x1Fu;
    R(9) = (uint32_t)(int16_t)gm_u16(R(5) + 4);
    R(8) = (uint32_t)(int16_t)gm_u16(R(5) + 6);
    R(3) = R(15) + 4;
    gm_set_u16(R(15) + 36, R(11));
    R(5) = 20;
    gm_set_u16(R(15) + 38, R(10));
    gm_set_u16(R(15) + 40, R(9));
    gm_set_u16(R(15) + 42, R(8));
    gm_set_u16(R(15) + 44, R(7));
    gm_set_u16(R(15) + 46, R(7));
    gm_set_u16(R(15) + 48, R(7));
    gm_set_u16(R(15) + 50, R(7));
    gm_set_u16(R(15) + 52, R(7));
    gm_set_u16(R(15) + 54, R(7));
    gm_set_u16(R(15) + 56, R(7));
    gm_set_u16(R(15) + 58, R(7));
    gm_set_u32(R(15) + 76, R(6));
    gm_set_u32(R(15) + 80, R(0));
    gm_set_u8(R(15) + 84, R(14));
    gm_set_u32(R(15) + 88, R(14));
    BL(0x8018085Cu, strncpy_802E19F8);
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 20);
    NV_R(23, R(16) + 64);
    gm_set_u16(R(15) + 36, R(0));
    NV_R(18, 8);
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 22);
    gm_set_u16(R(15) + 38, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 24);
    gm_set_u16(R(15) + 40, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 26);
    gm_set_u16(R(15) + 42, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 28);
    gm_set_u16(R(15) + 44, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 30);
    gm_set_u16(R(15) + 46, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 32);
    gm_set_u16(R(15) + 48, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 34);
    gm_set_u16(R(15) + 50, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 36);
    gm_set_u16(R(15) + 52, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 38);
    gm_set_u16(R(15) + 54, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 40);
    gm_set_u16(R(15) + 56, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(16) + 42);
    gm_set_u16(R(15) + 58, R(0));
    R(0) = gm_u32(R(16) + 44);
    gm_set_u32(R(15) + 60, R(0));
    R(0) = gm_u32(R(16) + 48);
    gm_set_u32(R(15) + 64, R(0));
    R(0) = gm_u32(R(16) + 52);
    gm_set_u32(R(15) + 68, R(0));
    R(0) = gm_u32(R(16) + 56);
    gm_set_u32(R(15) + 72, R(0));
    R(0) = gm_u32(R(16) + 60);
    R(6) = rotl32(R(0), 28) & 0xFu;
    R(3) = rotl32(R(0), 2) & 0x3Cu;
    R(4) = (int32_t)R(6) * 20;
    R(5) = R(0) & 0xFu;
    NV_R(24, R(3) + 64);
    cr_cmp_u(ctx, 0, R(5), 0x8u);
    NV_R(22, R(16) + R(24));
    R(3) = rotl32(R(0), 26) & 0x3Cu;
    NV_R(24, R(24) + R(4));
    R(4) = rotl32(R(0), 24) & 0xFu;
    NV_R(21, R(16) + R(24));
    NV_R(24, R(24) + R(3));
    if (!CR_BIT(ctx, 1)) NV_R(18, R(5));
    cr_cmp_u(ctx, 0, R(6), 0xAu);
    NV_R(14, 10);
    if (!CR_BIT(ctx, 1)) NV_R(14, R(6));
    cr_cmp_u(ctx, 0, R(4), 0x8u);
    NV_R(27, 8);
    if (!CR_BIT(ctx, 1)) NV_R(27, R(4));
    R(6) = rotl32(R(0), 7) & 0x1u;
    R(4) = rotl32(R(0), 5) & 0x1u;
    R(7) = rotl32(R(0), 19) & 0x3u;
    R(3) = rotl32(R(0), 20) & 0x1u;
    gm_set_u8(R(1) + 44, R(3));
    R(5) = (uint32_t)-(int32_t)R(6);
    R(3) = (uint32_t)-(int32_t)R(4);
    cr_cmp_u(ctx, 0, R(7), 0x3u);
    R(4) = R(3) |R(4);
    R(5) = R(5) |R(6);
    R(3) = rotl32(R(0), 9) & 0x1u;
    gm_set_u8(R(1) + 43, R(3));
    R(3) = rotl32(R(5), 1) & 0x1u;
    NV_R(28, 3);
    gm_set_u8(R(1) + 41, R(3));
    R(3) = rotl32(R(0), 8) & 0x1u;
    gm_set_u8(R(1) + 42, R(3));
    R(3) = rotl32(R(4), 1) & 0x1u;
    gm_set_u8(R(1) + 40, R(3));
    if (!CR_BIT(ctx, 1)) NV_R(28, R(7));
    R(3) = rotl32(R(0), 17) & 0x7u;
    NV_R(29, 4);
    cr_cmp_u(ctx, 0, R(3), 0x4u);
    if (!CR_BIT(ctx, 1)) NV_R(29, R(3));
    R(0) = rotl32(R(0), 14) & 0x1Fu;
    NV_R(30, 16);
    cr_cmp_u(ctx, 0, R(0), 0x10u);
    if (!CR_BIT(ctx, 1)) NV_R(30, R(0));
    R(0) = gm_u8(R(1) + 41);
    R(3) = R(15);
    gm_set_u32(R(1) + 8, R(0));
    R(4) = R(18) & 0xFFu;
    R(0) = gm_u8(R(1) + 40);
    R(5) = R(14) & 0xFFu;
    gm_set_u32(R(1) + 12, R(0));
    R(6) = R(27) & 0xFFu;
    R(0) = gm_u8(R(1) + 43);
    R(7) = R(30) & 0xFFu;
    gm_set_u32(R(1) + 16, R(0));
    R(9) = R(29) & 0xFFu;
    R(0) = gm_u8(R(1) + 42);
    R(10) = R(28) & 0xFFu;
    R(8) = gm_u8(R(1) + 44);
    gm_set_u32(R(1) + 20, R(0));
    BL(0x80180A00u, hle_fn_801819C0);
    R(4) = gm_u32(R(15) + 88);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(19, R(18) & 0xFFu);
        CR0(ctx, R(19));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(15) + 80);
            R(0) = rotl32(R(3), 9) & 0x1E0u;
            NV_R(20, rotl32(R(3), 4) & 0xFu);
            NV_R(25, R(4) + R(0));
            for (;;) {
                cr_cmp_u(ctx, 0, R(20), R(19));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(3) = R(25);
                R(4) = 0;
                R(5) = 32;
                BL(0x80180A38u, memset_800046B4);
                NV_R(25, R(25) + 32);
                NV_R(20, R(20) + 1);
            }
            R(0) = gm_u32(R(15) + 80);
            R(0) = (rotl32(R(18), 28) & 0xF0000000u) | (R(0) & ~0xF0000000u);
            gm_set_u32(R(15) + 80, R(0));
        }
        R(0) = R(18) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(17) + 0);
            NV_R(18, 0);
            NV_R(19, gm_u32(R(15) + 88));
            NV_R(31, 0x74690000u);
            NV_R(20, R(3) + 12);
            for (;;) {
                R(0) = gm_u32(R(15) + 80);
                R(3) = R(18) & 0xFFu;
                R(0) = rotl32(R(0), 4) & 0xFu;
                cr_cmp_u(ctx, 0, R(3), R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(0) = rotl32(R(18), 2) & 0x3FCu;
                R(3) = gm_u32(R(17) + 12);
                NV_R(26, R(23) + R(0));
                R(0) = gm_u16(R(23) + R(0));
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(31) + 28007;
                R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                R(6) = 0;
                R(0) = gm_u32(R(20) + R(0));
                R(12) = gm_u32(R(12) + 12);
                R(5) = R(20) + R(0);
                ctx->ctr = R(12);
                { ctx->lr = 0x80180AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(R(15) + 88);
                NV_R(25, rotl32(R(18), 5) & 0x1FE0u);
                R(4) = R(3);
                R(5) = 0;
                R(3) = R(0) + R(25);
                BL(0x80180AC0u, fn_8017F250);
                R(4) = gm_u8(R(26) + 2);
                R(3) = R(19) + R(25);
                R(5) = gm_u8(R(26) + 3);
                BL(0x80180AD0u, GXInitTexObjWrapMode_801C7100);
                NV_R(18, R(18) + 1);
            }
        }
        R(0) = gm_u32(R(15) + 76);
        R(3) = R(14) & 0xFFu;
        CR0(ctx, R(3));
        R(4) = gm_u32(R(15) + 88);
        R(0) = rotl32(R(0), 9) & 0x1E0u;
        R(4) = R(4) + R(0);
        if (CR_BIT(ctx, 1)) {
            R(0) = rotl32(R(3), 30) & 0x3FFFFFFFu;
            CR0(ctx, R(0));
            ctx->ctr = R(0);
            int go1 = 0;
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                for (;;) {
                    LFS(0, R(22) + 0);
                    STFS(R(4) + 0, 0);
                    LFS(0, R(22) + 4);
                    STFS(R(4) + 4, 0);
                    LFS(0, R(22) + 8);
                    STFS(R(4) + 8, 0);
                    LFS(0, R(22) + 12);
                    STFS(R(4) + 12, 0);
                    LFS(0, R(22) + 16);
                    STFS(R(4) + 16, 0);
                    LFS(0, R(22) + 20);
                    STFS(R(4) + 20, 0);
                    LFS(0, R(22) + 24);
                    STFS(R(4) + 24, 0);
                    LFS(0, R(22) + 28);
                    STFS(R(4) + 28, 0);
                    LFS(0, R(22) + 32);
                    STFS(R(4) + 32, 0);
                    LFS(0, R(22) + 36);
                    STFS(R(4) + 36, 0);
                    LFS(0, R(22) + 40);
                    STFS(R(4) + 40, 0);
                    LFS(0, R(22) + 44);
                    STFS(R(4) + 44, 0);
                    LFS(0, R(22) + 48);
                    STFS(R(4) + 48, 0);
                    LFS(0, R(22) + 52);
                    STFS(R(4) + 52, 0);
                    LFS(0, R(22) + 56);
                    STFS(R(4) + 56, 0);
                    LFS(0, R(22) + 60);
                    STFS(R(4) + 60, 0);
                    LFS(0, R(22) + 64);
                    STFS(R(4) + 64, 0);
                    LFS(0, R(22) + 68);
                    STFS(R(4) + 68, 0);
                    LFS(0, R(22) + 72);
                    STFS(R(4) + 72, 0);
                    LFS(0, R(22) + 76);
                    NV_R(22, R(22) + 80);
                    STFS(R(4) + 76, 0);
                    R(4) = R(4) + 80;
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
                R(3) = R(3) & 0x3u;
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) go1 = 1;
            }
            if (go1) {
                ctx->ctr = R(3);
                for (;;) {
                    LFS(0, R(22) + 0);
                    STFS(R(4) + 0, 0);
                    LFS(0, R(22) + 4);
                    STFS(R(4) + 4, 0);
                    LFS(0, R(22) + 8);
                    STFS(R(4) + 8, 0);
                    LFS(0, R(22) + 12);
                    STFS(R(4) + 12, 0);
                    LFS(0, R(22) + 16);
                    NV_R(22, R(22) + 20);
                    STFS(R(4) + 16, 0);
                    R(4) = R(4) + 20;
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
        R(3) = gm_u32(R(15) + 76);
        R(5) = R(27) & 0xFFu;
        CR0(ctx, R(5));
        R(4) = gm_u32(R(15) + 88);
        R(0) = rotl32(R(3), 8) & 0xFu;
        R(3) = rotl32(R(3), 9) & 0x1E0u;
        R(0) = (int32_t)R(0) * 20;
        R(0) = R(4) + R(0);
        R(3) = R(3) + R(0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(15) + 80);
            R(4) = rotl32(R(0), 12) & 0xFu;
            cr_cmp_u(ctx, 1, R(4), R(5));
            if (CR_BIT(ctx, 4)) {
                R(0) = R(5) - R(4);
                R(9) = R(5) - 8;
                cr_cmp_u(ctx, 0, R(0), 0x8u);
                if (CR_BIT(ctx, 1)) {
                    if (!CR_BIT(ctx, 5)) {
                        R(0) = R(9) + 7;
                        R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(0) = R(0) - R(4);
                        R(8) = 1;
                        R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                        R(10) = R(3) + R(5);
                        R(7) = 4;
                        R(6) = 60;
                        R(5) = 0;
                        ctx->ctr = R(0);
                        cr_cmp_u(ctx, 0, R(4), R(9));
                        if (CR_BIT(ctx, 0)) {
                            for (;;) {
                                gm_set_u8(R(10) + 0, R(8));
                                R(4) = R(4) + 8;
                                gm_set_u8(R(10) + 1, R(7));
                                gm_set_u8(R(10) + 2, R(6));
                                gm_set_u8(R(10) + 3, R(5));
                                gm_set_u8(R(10) + 4, R(8));
                                gm_set_u8(R(10) + 5, R(7));
                                gm_set_u8(R(10) + 6, R(6));
                                gm_set_u8(R(10) + 7, R(5));
                                gm_set_u8(R(10) + 8, R(8));
                                gm_set_u8(R(10) + 9, R(7));
                                gm_set_u8(R(10) + 10, R(6));
                                gm_set_u8(R(10) + 11, R(5));
                                gm_set_u8(R(10) + 12, R(8));
                                gm_set_u8(R(10) + 13, R(7));
                                gm_set_u8(R(10) + 14, R(6));
                                gm_set_u8(R(10) + 15, R(5));
                                gm_set_u8(R(10) + 16, R(8));
                                gm_set_u8(R(10) + 17, R(7));
                                gm_set_u8(R(10) + 18, R(6));
                                gm_set_u8(R(10) + 19, R(5));
                                gm_set_u8(R(10) + 20, R(8));
                                gm_set_u8(R(10) + 21, R(7));
                                gm_set_u8(R(10) + 22, R(6));
                                gm_set_u8(R(10) + 23, R(5));
                                gm_set_u8(R(10) + 24, R(8));
                                gm_set_u8(R(10) + 25, R(7));
                                gm_set_u8(R(10) + 26, R(6));
                                gm_set_u8(R(10) + 27, R(5));
                                gm_set_u8(R(10) + 28, R(8));
                                gm_set_u8(R(10) + 29, R(7));
                                gm_set_u8(R(10) + 30, R(6));
                                gm_set_u8(R(10) + 31, R(5));
                                R(10) = R(10) + 32;
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(5) = R(27) & 0xFFu;
                R(6) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(0) = R(5) - R(4);
                R(9) = 1;
                R(10) = R(3) + R(6);
                R(8) = 4;
                R(7) = 60;
                R(6) = 0;
                ctx->ctr = R(0);
                cr_cmp_u(ctx, 0, R(4), R(5));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        gm_set_u8(R(10) + 0, R(9));
                        gm_set_u8(R(10) + 1, R(8));
                        gm_set_u8(R(10) + 2, R(7));
                        gm_set_u8(R(10) + 3, R(6));
                        R(10) = R(10) + 4;
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
            R(0) = gm_u32(R(15) + 80);
            R(0) = (rotl32(R(27), 20) & 0xF00000u) | (R(0) & ~0xF00000u);
            gm_set_u32(R(15) + 80, R(0));
        }
        R(4) = 0;
        for (;;) {
            R(0) = gm_u32(R(15) + 80);
            R(0) = rotl32(R(0), 12) & 0xFu;
            cr_cmp_u(ctx, 0, R(4), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(0) = gm_u8(R(21) + 0);
            R(4) = R(4) + 1;
            gm_set_u8(R(3) + 0, R(0));
            R(0) = gm_u8(R(21) + 1);
            gm_set_u8(R(3) + 1, R(0));
            R(0) = gm_u8(R(21) + 2);
            gm_set_u8(R(3) + 2, R(0));
            R(0) = gm_u8(R(21) + 3);
            NV_R(21, R(21) + 4);
            gm_set_u8(R(3) + 3, R(0));
            R(3) = R(3) + 4;
        }
        R(0) = gm_u8(R(1) + 41);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(15) + 76);
            R(7) = R(16) + R(24);
            R(6) = gm_u32(R(15) + 88);
            R(0) = rotl32(R(4), 8) & 0xFu;
            R(5) = rotl32(R(4), 14) & 0x3Cu;
            R(3) = (int32_t)R(0) * 20;
            R(4) = rotl32(R(4), 9) & 0x1E0u;
            R(0) = gm_u8(R(16) + R(24));
            NV_R(24, R(24) + 4);
            R(4) = R(5) + R(4);
            R(3) = R(6) + R(3);
            { uint32_t ea_ = R(3) + R(4); st8(base, ea_, R(0)); R(3) = ea_; }
            R(0) = gm_u8(R(7) + 1);
            gm_set_u8(R(3) + 1, R(0));
            R(0) = gm_u8(R(7) + 2);
            gm_set_u8(R(3) + 2, R(0));
            R(0) = gm_u8(R(7) + 3);
            gm_set_u8(R(3) + 3, R(0));
        }
        R(0) = gm_u8(R(1) + 40);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(6) = gm_u32(R(15) + 76);
            R(8) = R(16) + R(24);
            R(7) = gm_u32(R(15) + 88);
            R(0) = rotl32(R(6), 8) & 0xFu;
            R(5) = rotl32(R(6), 14) & 0x3Cu;
            R(4) = (int32_t)R(0) * 20;
            R(3) = rotl32(R(6), 9) & 0x1E0u;
            R(6) = rotl32(R(6), 26) & 0x4u;
            R(0) = gm_u8(R(16) + R(24));
            R(3) = R(5) + R(3);
            R(4) = R(6) + R(4);
            R(3) = R(7) + R(3);
            { uint32_t ea_ = R(3) + R(4); st8(base, ea_, R(0)); R(3) = ea_; }
            NV_R(24, R(24) + 4);
            R(0) = gm_u8(R(8) + 1);
            gm_set_u8(R(3) + 1, R(0));
            R(0) = gm_u8(R(8) + 2);
            gm_set_u8(R(3) + 2, R(0));
            R(0) = gm_u8(R(8) + 3);
            gm_set_u8(R(3) + 3, R(0));
        }
        R(0) = gm_u8(R(1) + 44);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(15) + 76);
            R(9) = R(16) + R(24);
            R(8) = gm_u32(R(15) + 88);
            R(0) = rotl32(R(3), 8) & 0xFu;
            R(7) = rotl32(R(3), 27) & 0x4u;
            R(5) = (int32_t)R(0) * 20;
            R(0) = gm_u8(R(16) + R(24));
            R(6) = rotl32(R(3), 26) & 0x4u;
            R(4) = rotl32(R(3), 14) & 0x3Cu;
            R(3) = rotl32(R(3), 9) & 0x1E0u;
            NV_R(24, R(24) + 4);
            R(4) = R(4) + R(3);
            R(3) = R(7) + R(6);
            R(4) = R(5) + R(4);
            R(3) = R(8) + R(3);
            { uint32_t ea_ = R(3) + R(4); st8(base, ea_, R(0)); R(3) = ea_; }
            R(0) = gm_u8(R(9) + 1);
            gm_set_u8(R(3) + 1, R(0));
            R(0) = gm_u8(R(9) + 2);
            gm_set_u8(R(3) + 2, R(0));
            R(0) = gm_u8(R(9) + 3);
            gm_set_u8(R(3) + 3, R(0));
        }
        R(3) = R(28) & 0xFFu;
        cr_cmp_s(ctx, 1, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 6)) {
            R(12) = gm_u32(R(15) + 76);
            R(5) = R(16) + R(24);
            NV_R(17, gm_u32(R(15) + 88));
            R(6) = 0;
            R(0) = rotl32(R(12), 8) & 0xFu;
            R(11) = rotl32(R(12), 28) & 0x4u;
            R(4) = (int32_t)R(0) * 20;
            R(9) = rotl32(R(12), 26) & 0x4u;
            R(10) = rotl32(R(12), 20) & 0x4u;
            R(8) = rotl32(R(12), 27) & 0x4u;
            R(7) = rotl32(R(12), 14) & 0x3Cu;
            R(0) = rotl32(R(12), 9) & 0x1E0u;
            R(0) = R(7) + R(0);
            NV_R(14, rotl32(R(12), 19) & 0x1Cu);
            R(12) = rotl32(R(12), 29) & 0x4u;
            R(8) = R(10) + R(8);
            R(7) = R(11) + R(9);
            R(4) = R(4) + R(0);
            R(7) = R(8) + R(7);
            R(0) = R(14) + R(12);
            R(4) = R(7) + R(4);
            R(0) = R(17) + R(0);
            R(0) = R(4) + R(0);
            if (CR_BIT(ctx, 5)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 8);
                R(8) = R(3) - 8;
                if (CR_BIT(ctx, 1)) {
                    R(7) = 0;
                    if (!CR_BIT(ctx, 4)) {
                        R(4) = 0x80000000u;
                        R(4) = R(4) - 2;
                        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(4));
                        if (!CR_BIT(ctx, 1)) R(7) = 1;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(7) = R(8) + 7;
                        R(3) = R(5);
                        R(7) = rotl32(R(7), 29) & 0x1FFFFFFFu;
                        R(4) = R(0);
                        ctx->ctr = R(7);
                        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                        if (CR_BIT(ctx, 1)) {
                            for (;;) {
                                R(7) = gm_u32(R(3) + 4);
                                R(6) = R(6) + 8;
                                R(8) = gm_u32(R(3) + 0);
                                gm_set_u32(R(4) + 0, R(8));
                                gm_set_u32(R(4) + 4, R(7));
                                LFS(0, R(3) + 8);
                                STFS(R(4) + 8, 0);
                                R(7) = gm_u32(R(3) + 16);
                                R(8) = gm_u32(R(3) + 12);
                                gm_set_u32(R(4) + 12, R(8));
                                gm_set_u32(R(4) + 16, R(7));
                                R(7) = gm_u32(R(3) + 24);
                                R(8) = gm_u32(R(3) + 20);
                                gm_set_u32(R(4) + 20, R(8));
                                gm_set_u32(R(4) + 24, R(7));
                                LFS(0, R(3) + 28);
                                STFS(R(4) + 28, 0);
                                R(7) = gm_u32(R(3) + 36);
                                R(8) = gm_u32(R(3) + 32);
                                gm_set_u32(R(4) + 32, R(8));
                                gm_set_u32(R(4) + 36, R(7));
                                R(7) = gm_u32(R(3) + 44);
                                R(8) = gm_u32(R(3) + 40);
                                gm_set_u32(R(4) + 40, R(8));
                                gm_set_u32(R(4) + 44, R(7));
                                LFS(0, R(3) + 48);
                                STFS(R(4) + 48, 0);
                                R(7) = gm_u32(R(3) + 56);
                                R(8) = gm_u32(R(3) + 52);
                                gm_set_u32(R(4) + 52, R(8));
                                gm_set_u32(R(4) + 56, R(7));
                                R(7) = gm_u32(R(3) + 64);
                                R(8) = gm_u32(R(3) + 60);
                                gm_set_u32(R(4) + 60, R(8));
                                gm_set_u32(R(4) + 64, R(7));
                                LFS(0, R(3) + 68);
                                STFS(R(4) + 68, 0);
                                R(7) = gm_u32(R(3) + 76);
                                R(8) = gm_u32(R(3) + 72);
                                gm_set_u32(R(4) + 72, R(8));
                                gm_set_u32(R(4) + 76, R(7));
                                R(7) = gm_u32(R(3) + 84);
                                R(8) = gm_u32(R(3) + 80);
                                gm_set_u32(R(4) + 80, R(8));
                                gm_set_u32(R(4) + 84, R(7));
                                LFS(0, R(3) + 88);
                                STFS(R(4) + 88, 0);
                                R(7) = gm_u32(R(3) + 96);
                                R(8) = gm_u32(R(3) + 92);
                                gm_set_u32(R(4) + 92, R(8));
                                gm_set_u32(R(4) + 96, R(7));
                                R(7) = gm_u32(R(3) + 104);
                                R(8) = gm_u32(R(3) + 100);
                                gm_set_u32(R(4) + 100, R(8));
                                gm_set_u32(R(4) + 104, R(7));
                                LFS(0, R(3) + 108);
                                STFS(R(4) + 108, 0);
                                R(7) = gm_u32(R(3) + 116);
                                R(8) = gm_u32(R(3) + 112);
                                gm_set_u32(R(4) + 112, R(8));
                                gm_set_u32(R(4) + 116, R(7));
                                R(7) = gm_u32(R(3) + 124);
                                R(8) = gm_u32(R(3) + 120);
                                gm_set_u32(R(4) + 120, R(8));
                                gm_set_u32(R(4) + 124, R(7));
                                LFS(0, R(3) + 128);
                                STFS(R(4) + 128, 0);
                                R(7) = gm_u32(R(3) + 136);
                                R(8) = gm_u32(R(3) + 132);
                                gm_set_u32(R(4) + 132, R(8));
                                gm_set_u32(R(4) + 136, R(7));
                                R(7) = gm_u32(R(3) + 144);
                                R(8) = gm_u32(R(3) + 140);
                                gm_set_u32(R(4) + 140, R(8));
                                gm_set_u32(R(4) + 144, R(7));
                                LFS(0, R(3) + 148);
                                STFS(R(4) + 148, 0);
                                R(7) = gm_u32(R(3) + 156);
                                R(8) = gm_u32(R(3) + 152);
                                R(3) = R(3) + 160;
                                gm_set_u32(R(4) + 152, R(8));
                                gm_set_u32(R(4) + 156, R(7));
                                R(4) = R(4) + 160;
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(7) = (int32_t)R(6) * 20;
                R(4) = R(28) & 0xFFu;
                R(3) = R(4) - R(6);
                R(5) = R(5) + R(7);
                R(7) = R(0) + R(7);
                ctx->ctr = R(3);
                cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(4));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        R(0) = gm_u32(R(5) + 4);
                        R(3) = gm_u32(R(5) + 0);
                        gm_set_u32(R(7) + 0, R(3));
                        gm_set_u32(R(7) + 4, R(0));
                        LFS(0, R(5) + 8);
                        STFS(R(7) + 8, 0);
                        R(0) = gm_u32(R(5) + 16);
                        R(3) = gm_u32(R(5) + 12);
                        R(5) = R(5) + 20;
                        gm_set_u32(R(7) + 12, R(3));
                        gm_set_u32(R(7) + 16, R(0));
                        R(7) = R(7) + 20;
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(0) = gm_u32(R(16) + 60);
        R(12) = R(29) & 0xFFu;
        CR0(ctx, R(12));
        R(0) = rotl32(R(0), 19) & 0x3u;
        R(0) = (int32_t)R(0) * 20;
        NV_R(24, R(24) + R(0));
        if (!CR_BIT(ctx, 2)) {
            R(10) = gm_u32(R(15) + 76);
            R(0) = gm_u32(R(15) + 80);
            R(3) = rotl32(R(10), 8) & 0xFu;
            R(9) = rotl32(R(10), 28) & 0x4u;
            R(4) = (int32_t)R(3) * 20;
            R(7) = rotl32(R(10), 26) & 0x4u;
            R(3) = rotl32(R(0), 17) & 0x7u;
            R(11) = gm_u32(R(15) + 88);
            R(8) = rotl32(R(10), 20) & 0x4u;
            R(6) = rotl32(R(10), 27) & 0x4u;
            R(5) = rotl32(R(10), 14) & 0x3Cu;
            R(0) = rotl32(R(10), 9) & 0x1E0u;
            R(0) = R(5) + R(0);
            R(6) = R(8) + R(6);
            R(5) = R(9) + R(7);
            cr_cmp_u(ctx, 1, R(3), R(12));
            R(0) = R(4) + R(0);
            R(7) = rotl32(R(10), 29) & 0x4u;
            R(4) = R(6) + R(5);
            R(4) = R(7) + R(4);
            R(0) = R(11) + R(0);
            R(7) = R(4) + R(0);
            if (CR_BIT(ctx, 4)) {
                R(0) = R(12) - R(3);
                R(6) = R(12) - 8;
                cr_cmp_u(ctx, 0, R(0), 0x8u);
                if (CR_BIT(ctx, 1)) {
                    if (!CR_BIT(ctx, 5)) {
                        R(0) = R(6) + 7;
                        R(5) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        R(0) = R(0) - R(3);
                        R(4) = 0;
                        R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                        R(5) = R(7) + R(5);
                        ctx->ctr = R(0);
                        cr_cmp_u(ctx, 0, R(3), R(6));
                        if (CR_BIT(ctx, 0)) {
                            for (;;) {
                                gm_set_u8(R(5) + 0, R(4));
                                R(3) = R(3) + 8;
                                gm_set_u8(R(5) + 1, R(4));
                                gm_set_u8(R(5) + 2, R(4));
                                gm_set_u8(R(5) + 3, R(4));
                                gm_set_u8(R(5) + 4, R(4));
                                gm_set_u8(R(5) + 5, R(4));
                                gm_set_u8(R(5) + 6, R(4));
                                gm_set_u8(R(5) + 7, R(4));
                                gm_set_u8(R(5) + 8, R(4));
                                gm_set_u8(R(5) + 9, R(4));
                                gm_set_u8(R(5) + 10, R(4));
                                gm_set_u8(R(5) + 11, R(4));
                                gm_set_u8(R(5) + 12, R(4));
                                gm_set_u8(R(5) + 13, R(4));
                                gm_set_u8(R(5) + 14, R(4));
                                gm_set_u8(R(5) + 15, R(4));
                                gm_set_u8(R(5) + 16, R(4));
                                gm_set_u8(R(5) + 17, R(4));
                                gm_set_u8(R(5) + 18, R(4));
                                gm_set_u8(R(5) + 19, R(4));
                                gm_set_u8(R(5) + 20, R(4));
                                gm_set_u8(R(5) + 21, R(4));
                                gm_set_u8(R(5) + 22, R(4));
                                gm_set_u8(R(5) + 23, R(4));
                                gm_set_u8(R(5) + 24, R(4));
                                gm_set_u8(R(5) + 25, R(4));
                                gm_set_u8(R(5) + 26, R(4));
                                gm_set_u8(R(5) + 27, R(4));
                                gm_set_u8(R(5) + 28, R(4));
                                gm_set_u8(R(5) + 29, R(4));
                                gm_set_u8(R(5) + 30, R(4));
                                gm_set_u8(R(5) + 31, R(4));
                                R(5) = R(5) + 32;
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(4) = R(29) & 0xFFu;
                R(6) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(0) = R(4) - R(3);
                R(5) = 0;
                R(6) = R(7) + R(6);
                ctx->ctr = R(0);
                cr_cmp_u(ctx, 0, R(3), R(4));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        gm_set_u8(R(6) + 0, R(5));
                        gm_set_u8(R(6) + 1, R(5));
                        gm_set_u8(R(6) + 2, R(5));
                        gm_set_u8(R(6) + 3, R(5));
                        R(6) = R(6) + 4;
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
            R(10) = gm_u32(R(15) + 76);
            R(4) = R(29) & 0xFFu;
            R(5) = gm_u32(R(15) + 80);
            R(5) = (rotl32(R(29), 15) & 0x38000u) | (R(5) & ~0x38000u);
            R(0) = rotl32(R(10), 8) & 0xFu;
            gm_set_u32(R(15) + 80, R(5));
            R(3) = (int32_t)R(0) * 20;
            R(9) = rotl32(R(10), 28) & 0x4u;
            R(7) = rotl32(R(10), 26) & 0x4u;
            R(11) = gm_u32(R(15) + 88);
            R(8) = rotl32(R(10), 20) & 0x4u;
            R(6) = rotl32(R(10), 27) & 0x4u;
            R(5) = rotl32(R(10), 14) & 0x3Cu;
            R(0) = rotl32(R(10), 9) & 0x1E0u;
            R(0) = R(5) + R(0);
            R(6) = R(8) + R(6);
            R(5) = R(9) + R(7);
            cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
            R(0) = R(3) + R(0);
            R(7) = rotl32(R(10), 29) & 0x4u;
            R(3) = R(6) + R(5);
            R(5) = R(16) + R(24);
            R(3) = R(7) + R(3);
            R(0) = R(11) + R(0);
            R(0) = R(3) + R(0);
            R(6) = 0;
            if (CR_BIT(ctx, 5)) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 8);
                R(8) = R(4) - 8;
                if (CR_BIT(ctx, 1)) {
                    R(7) = 0;
                    if (!CR_BIT(ctx, 4)) {
                        R(3) = 0x80000000u;
                        R(3) = R(3) - 2;
                        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(3));
                        if (!CR_BIT(ctx, 1)) R(7) = 1;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(7) = R(8) + 7;
                        R(3) = R(5);
                        R(7) = rotl32(R(7), 29) & 0x1FFFFFFFu;
                        R(4) = R(0);
                        ctx->ctr = R(7);
                        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                        if (CR_BIT(ctx, 1)) {
                            for (;;) {
                                R(7) = gm_u8(R(3) + 0);
                                R(6) = R(6) + 8;
                                gm_set_u8(R(4) + 0, R(7));
                                R(7) = gm_u8(R(3) + 1);
                                gm_set_u8(R(4) + 1, R(7));
                                R(7) = gm_u8(R(3) + 2);
                                gm_set_u8(R(4) + 2, R(7));
                                R(7) = gm_u8(R(3) + 3);
                                gm_set_u8(R(4) + 3, R(7));
                                R(7) = gm_u8(R(3) + 4);
                                gm_set_u8(R(4) + 4, R(7));
                                R(7) = gm_u8(R(3) + 5);
                                gm_set_u8(R(4) + 5, R(7));
                                R(7) = gm_u8(R(3) + 6);
                                gm_set_u8(R(4) + 6, R(7));
                                R(7) = gm_u8(R(3) + 7);
                                gm_set_u8(R(4) + 7, R(7));
                                R(7) = gm_u8(R(3) + 8);
                                gm_set_u8(R(4) + 8, R(7));
                                R(7) = gm_u8(R(3) + 9);
                                gm_set_u8(R(4) + 9, R(7));
                                R(7) = gm_u8(R(3) + 10);
                                gm_set_u8(R(4) + 10, R(7));
                                R(7) = gm_u8(R(3) + 11);
                                gm_set_u8(R(4) + 11, R(7));
                                R(7) = gm_u8(R(3) + 12);
                                gm_set_u8(R(4) + 12, R(7));
                                R(7) = gm_u8(R(3) + 13);
                                gm_set_u8(R(4) + 13, R(7));
                                R(7) = gm_u8(R(3) + 14);
                                gm_set_u8(R(4) + 14, R(7));
                                R(7) = gm_u8(R(3) + 15);
                                gm_set_u8(R(4) + 15, R(7));
                                R(7) = gm_u8(R(3) + 16);
                                gm_set_u8(R(4) + 16, R(7));
                                R(7) = gm_u8(R(3) + 17);
                                gm_set_u8(R(4) + 17, R(7));
                                R(7) = gm_u8(R(3) + 18);
                                gm_set_u8(R(4) + 18, R(7));
                                R(7) = gm_u8(R(3) + 19);
                                gm_set_u8(R(4) + 19, R(7));
                                R(7) = gm_u8(R(3) + 20);
                                gm_set_u8(R(4) + 20, R(7));
                                R(7) = gm_u8(R(3) + 21);
                                gm_set_u8(R(4) + 21, R(7));
                                R(7) = gm_u8(R(3) + 22);
                                gm_set_u8(R(4) + 22, R(7));
                                R(7) = gm_u8(R(3) + 23);
                                gm_set_u8(R(4) + 23, R(7));
                                R(7) = gm_u8(R(3) + 24);
                                gm_set_u8(R(4) + 24, R(7));
                                R(7) = gm_u8(R(3) + 25);
                                gm_set_u8(R(4) + 25, R(7));
                                R(7) = gm_u8(R(3) + 26);
                                gm_set_u8(R(4) + 26, R(7));
                                R(7) = gm_u8(R(3) + 27);
                                gm_set_u8(R(4) + 27, R(7));
                                R(7) = gm_u8(R(3) + 28);
                                gm_set_u8(R(4) + 28, R(7));
                                R(7) = gm_u8(R(3) + 29);
                                gm_set_u8(R(4) + 29, R(7));
                                R(7) = gm_u8(R(3) + 30);
                                gm_set_u8(R(4) + 30, R(7));
                                R(7) = gm_u8(R(3) + 31);
                                R(3) = R(3) + 32;
                                gm_set_u8(R(4) + 31, R(7));
                                R(4) = R(4) + 32;
                                ctx->ctr--;
                                if (ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(4) = R(29) & 0xFFu;
                R(7) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                R(3) = R(4) - R(6);
                R(5) = R(5) + R(7);
                R(7) = R(0) + R(7);
                ctx->ctr = R(3);
                cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(4));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        R(0) = gm_u8(R(5) + 0);
                        gm_set_u8(R(7) + 0, R(0));
                        R(0) = gm_u8(R(5) + 1);
                        gm_set_u8(R(7) + 1, R(0));
                        R(0) = gm_u8(R(5) + 2);
                        gm_set_u8(R(7) + 2, R(0));
                        R(0) = gm_u8(R(5) + 3);
                        R(5) = R(5) + 4;
                        gm_set_u8(R(7) + 3, R(0));
                        R(7) = R(7) + 4;
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(3) = gm_u32(R(16) + 60);
        R(0) = R(30) & 0xFFu;
        CR0(ctx, R(0));
        R(3) = rotl32(R(3), 19) & 0x1Cu;
        NV_R(24, R(24) + R(3));
        if (!CR_BIT(ctx, 2)) {
            R(11) = gm_u32(R(15) + 76);
            R(3) = gm_u32(R(15) + 80);
            R(5) = rotl32(R(11), 14) & 0x3u;
            R(4) = rotl32(R(11), 8) & 0xFu;
            R(4) = R(5) + R(4);
            R(3) = rotl32(R(3), 23) & 0x1Fu;
            R(10) = (int32_t)R(4) * 20;
            R(6) = rotl32(R(11), 27) & 0x4u;
            R(4) = rotl32(R(11), 20) & 0x4u;
            R(12) = gm_u32(R(15) + 88);
            R(7) = rotl32(R(11), 26) & 0x4u;
            R(4) = R(6) + R(4);
            R(5) = rotl32(R(11), 28) & 0x4u;
            R(6) = R(10) + R(7);
            R(9) = rotl32(R(11), 9) & 0x1E0u;
            R(8) = rotl32(R(11), 14) & 0x3Cu;
            R(8) = R(9) + R(8);
            R(5) = R(5) + R(4);
            R(4) = R(8) + R(6);
            R(7) = rotl32(R(11), 29) & 0x4u;
            cr_cmp_u(ctx, 0, R(3), R(0));
            R(6) = rotl32(R(11), 19) & 0x1Cu;
            R(5) = R(7) + R(5);
            R(4) = R(12) + R(4);
            R(5) = R(6) + R(5);
            NV_R(14, R(5) + R(4));
            if (CR_BIT(ctx, 0)) {
                R(10) = 0;
                R(12) = 255;
                R(4) = rotl32(R(3), 4) & 0xFFFFFFF0u;
                R(9) = 175;
                R(8) = 119;
                R(7) = 87;
                R(6) = 97;
                R(5) = 129;
                R(11) = 4;
                gm_set_u8(R(1) + 28, R(12));
                NV_R(14, R(14) + R(4));
                R(3) = R(0) - R(3);
                gm_set_u8(R(1) + 29, R(9));
                gm_set_u8(R(1) + 32, R(8));
                gm_set_u8(R(1) + 33, R(7));
                gm_set_u8(R(1) + 30, R(10));
                gm_set_u8(R(1) + 31, R(6));
                gm_set_u8(R(1) + 34, R(10));
                R(4) = gm_u32(R(1) + 28);
                gm_set_u8(R(1) + 35, R(5));
                gm_set_u8(R(1) + 24, R(12));
                R(5) = gm_u32(R(1) + 32);
                gm_set_u8(R(1) + 25, R(11));
                gm_set_u8(R(1) + 26, R(12));
                gm_set_u8(R(1) + 27, R(10));
                gm_set_u8(R(1) + 36, R(10));
                gm_set_u8(R(1) + 37, R(10));
                gm_set_u8(R(1) + 38, R(10));
                gm_set_u8(R(1) + 39, R(10));
                if (CR_BIT(ctx, 0)) {
                    R(0) = rotl32(R(3), 30) & 0x3FFFFFFFu;
                    CR0(ctx, R(0));
                    ctx->ctr = R(0);
                    int go2 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go2 = 1;
                    } else {
                        for (;;) {
                            gm_set_u8(R(14) + 0, R(12));
                            gm_set_u8(R(14) + 1, R(11));
                            gm_set_u8(R(14) + 2, R(12));
                            gm_set_u8(R(14) + 3, R(10));
                            gm_set_u32(R(14) + 4, R(4));
                            gm_set_u32(R(14) + 8, R(5));
                            gm_set_u8(R(14) + 12, R(10));
                            gm_set_u8(R(14) + 13, R(10));
                            gm_set_u8(R(14) + 14, R(10));
                            gm_set_u8(R(14) + 15, R(10));
                            gm_set_u8(R(14) + 16, R(12));
                            gm_set_u8(R(14) + 17, R(11));
                            gm_set_u8(R(14) + 18, R(12));
                            gm_set_u8(R(14) + 19, R(10));
                            gm_set_u32(R(14) + 20, R(4));
                            gm_set_u32(R(14) + 24, R(5));
                            gm_set_u8(R(14) + 28, R(10));
                            gm_set_u8(R(14) + 29, R(10));
                            gm_set_u8(R(14) + 30, R(10));
                            gm_set_u8(R(14) + 31, R(10));
                            gm_set_u8(R(14) + 32, R(12));
                            gm_set_u8(R(14) + 33, R(11));
                            gm_set_u8(R(14) + 34, R(12));
                            gm_set_u8(R(14) + 35, R(10));
                            gm_set_u32(R(14) + 36, R(4));
                            gm_set_u32(R(14) + 40, R(5));
                            gm_set_u8(R(14) + 44, R(10));
                            gm_set_u8(R(14) + 45, R(10));
                            gm_set_u8(R(14) + 46, R(10));
                            gm_set_u8(R(14) + 47, R(10));
                            gm_set_u8(R(14) + 48, R(12));
                            gm_set_u8(R(14) + 49, R(11));
                            gm_set_u8(R(14) + 50, R(12));
                            gm_set_u8(R(14) + 51, R(10));
                            gm_set_u32(R(14) + 52, R(4));
                            gm_set_u32(R(14) + 56, R(5));
                            gm_set_u8(R(14) + 60, R(10));
                            gm_set_u8(R(14) + 61, R(10));
                            gm_set_u8(R(14) + 62, R(10));
                            gm_set_u8(R(14) + 63, R(10));
                            NV_R(14, R(14) + 64);
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                        R(3) = R(3) & 0x3u;
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) go2 = 1;
                    }
                    if (go2) {
                        ctx->ctr = R(3);
                        for (;;) {
                            gm_set_u8(R(14) + 0, R(12));
                            gm_set_u8(R(14) + 1, R(11));
                            gm_set_u8(R(14) + 2, R(12));
                            gm_set_u8(R(14) + 3, R(10));
                            gm_set_u32(R(14) + 4, R(4));
                            gm_set_u32(R(14) + 8, R(5));
                            gm_set_u8(R(14) + 12, R(10));
                            gm_set_u8(R(14) + 13, R(10));
                            gm_set_u8(R(14) + 14, R(10));
                            gm_set_u8(R(14) + 15, R(10));
                            NV_R(14, R(14) + 16);
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                    }
                }
            }
            R(10) = gm_u32(R(15) + 76);
            R(3) = R(30) & 0xFFu;
            CR0(ctx, R(3));
            R(7) = gm_u32(R(15) + 80);
            R(7) = (rotl32(R(30), 9) & 0x3E00u) | (R(7) & ~0x3E00u);
            R(4) = rotl32(R(10), 14) & 0x3u;
            R(0) = rotl32(R(10), 8) & 0xFu;
            R(0) = R(4) + R(0);
            gm_set_u32(R(15) + 80, R(7));
            R(9) = (int32_t)R(0) * 20;
            R(5) = rotl32(R(10), 27) & 0x4u;
            R(0) = rotl32(R(10), 20) & 0x4u;
            R(11) = gm_u32(R(15) + 88);
            R(6) = rotl32(R(10), 26) & 0x4u;
            R(0) = R(5) + R(0);
            R(4) = rotl32(R(10), 28) & 0x4u;
            R(5) = R(9) + R(6);
            R(8) = rotl32(R(10), 9) & 0x1E0u;
            R(7) = rotl32(R(10), 14) & 0x3Cu;
            R(7) = R(8) + R(7);
            R(4) = R(4) + R(0);
            R(0) = R(7) + R(5);
            R(6) = rotl32(R(10), 29) & 0x4u;
            R(5) = rotl32(R(10), 19) & 0x1Cu;
            R(4) = R(6) + R(4);
            R(0) = R(11) + R(0);
            R(4) = R(5) + R(4);
            R(5) = R(16) + R(24);
            R(4) = R(4) + R(0);
            if (CR_BIT(ctx, 1)) {
                R(0) = rotl32(R(3), 31) & 0x7FFFFFFFu;
                CR0(ctx, R(0));
                ctx->ctr = R(0);
                int go3 = 0;
                if (CR_BIT(ctx, 2)) {
                    go3 = 1;
                } else {
                    for (;;) {
                        R(0) = gm_u8(R(5) + 0);
                        gm_set_u8(R(4) + 0, R(0));
                        R(0) = gm_u8(R(5) + 1);
                        gm_set_u8(R(4) + 1, R(0));
                        R(0) = gm_u8(R(5) + 2);
                        gm_set_u8(R(4) + 2, R(0));
                        R(0) = gm_u8(R(5) + 3);
                        gm_set_u8(R(4) + 3, R(0));
                        R(0) = gm_u32(R(5) + 4);
                        gm_set_u32(R(4) + 4, R(0));
                        R(0) = gm_u32(R(5) + 8);
                        gm_set_u32(R(4) + 8, R(0));
                        R(0) = gm_u8(R(5) + 12);
                        gm_set_u8(R(4) + 12, R(0));
                        R(0) = gm_u8(R(5) + 13);
                        gm_set_u8(R(4) + 13, R(0));
                        R(0) = gm_u8(R(5) + 14);
                        gm_set_u8(R(4) + 14, R(0));
                        R(0) = gm_u8(R(5) + 15);
                        gm_set_u8(R(4) + 15, R(0));
                        R(0) = gm_u8(R(5) + 16);
                        gm_set_u8(R(4) + 16, R(0));
                        R(0) = gm_u8(R(5) + 17);
                        gm_set_u8(R(4) + 17, R(0));
                        R(0) = gm_u8(R(5) + 18);
                        gm_set_u8(R(4) + 18, R(0));
                        R(0) = gm_u8(R(5) + 19);
                        gm_set_u8(R(4) + 19, R(0));
                        R(0) = gm_u32(R(5) + 20);
                        gm_set_u32(R(4) + 20, R(0));
                        R(0) = gm_u32(R(5) + 24);
                        gm_set_u32(R(4) + 24, R(0));
                        R(0) = gm_u8(R(5) + 28);
                        gm_set_u8(R(4) + 28, R(0));
                        R(0) = gm_u8(R(5) + 29);
                        gm_set_u8(R(4) + 29, R(0));
                        R(0) = gm_u8(R(5) + 30);
                        gm_set_u8(R(4) + 30, R(0));
                        R(0) = gm_u8(R(5) + 31);
                        R(5) = R(5) + 32;
                        gm_set_u8(R(4) + 31, R(0));
                        R(4) = R(4) + 32;
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                    R(3) = R(3) & 0x1u;
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) go3 = 1;
                }
                if (go3) {
                    ctx->ctr = R(3);
                    for (;;) {
                        R(0) = gm_u8(R(5) + 0);
                        gm_set_u8(R(4) + 0, R(0));
                        R(0) = gm_u8(R(5) + 1);
                        gm_set_u8(R(4) + 1, R(0));
                        R(0) = gm_u8(R(5) + 2);
                        gm_set_u8(R(4) + 2, R(0));
                        R(0) = gm_u8(R(5) + 3);
                        gm_set_u8(R(4) + 3, R(0));
                        R(0) = gm_u32(R(5) + 4);
                        gm_set_u32(R(4) + 4, R(0));
                        R(0) = gm_u32(R(5) + 8);
                        gm_set_u32(R(4) + 8, R(0));
                        R(0) = gm_u8(R(5) + 12);
                        gm_set_u8(R(4) + 12, R(0));
                        R(0) = gm_u8(R(5) + 13);
                        gm_set_u8(R(4) + 13, R(0));
                        R(0) = gm_u8(R(5) + 14);
                        gm_set_u8(R(4) + 14, R(0));
                        R(0) = gm_u8(R(5) + 15);
                        R(5) = R(5) + 16;
                        gm_set_u8(R(4) + 15, R(0));
                        R(4) = R(4) + 16;
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(0) = gm_u8(R(1) + 43);
        R(3) = gm_u32(R(16) + 60);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = rotl32(R(3), 18) & 0x1F0u;
        NV_R(24, R(24) + R(0));
        if (!CR_BIT(ctx, 2)) {
            R(6) = gm_u32(R(15) + 76);
            R(9) = R(16) + R(24);
            R(8) = gm_u32(R(15) + 88);
            R(3) = rotl32(R(6), 20) & 0x4u;
            R(0) = rotl32(R(6), 27) & 0x4u;
            R(3) = R(3) + R(0);
            R(5) = rotl32(R(6), 26) & 0x4u;
            R(3) = R(5) + R(3);
            R(4) = rotl32(R(6), 8) & 0xFu;
            R(7) = rotl32(R(6), 14) & 0x3Cu;
            R(6) = rotl32(R(6), 9) & 0x1E0u;
            R(5) = (int32_t)R(4) * 20;
            R(0) = gm_u8(R(16) + R(24));
            R(4) = R(7) + R(6);
            R(3) = R(8) + R(3);
            R(4) = R(5) + R(4);
            NV_R(24, R(24) + 4);
            { uint32_t ea_ = R(3) + R(4); st8(base, ea_, R(0)); R(3) = ea_; }
            R(0) = gm_u8(R(9) + 1);
            gm_set_u8(R(3) + 1, R(0));
            R(0) = gm_u8(R(9) + 2);
            gm_set_u8(R(3) + 2, R(0));
            R(0) = gm_u8(R(9) + 3);
            gm_set_u8(R(3) + 3, R(0));
        }
        R(0) = gm_u8(R(1) + 42);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(15) + 76);
            R(10) = R(16) + R(24);
            R(9) = gm_u32(R(15) + 88);
            R(5) = rotl32(R(4), 8) & 0xFu;
            R(3) = rotl32(R(4), 28) & 0x4u;
            R(5) = (int32_t)R(5) * 20;
            R(0) = rotl32(R(4), 26) & 0x4u;
            R(8) = rotl32(R(4), 20) & 0x4u;
            R(7) = rotl32(R(4), 27) & 0x4u;
            R(6) = rotl32(R(4), 14) & 0x3Cu;
            R(4) = rotl32(R(4), 9) & 0x1E0u;
            R(3) = R(3) + R(0);
            R(7) = R(8) + R(7);
            R(4) = R(6) + R(4);
            R(0) = gm_u8(R(16) + R(24));
            R(3) = R(7) + R(3);
            R(4) = R(5) + R(4);
            R(3) = R(9) + R(3);
            { uint32_t ea_ = R(3) + R(4); st8(base, ea_, R(0)); R(3) = ea_; }
            R(0) = gm_u8(R(10) + 1);
            gm_set_u8(R(3) + 1, R(0));
            R(0) = gm_u8(R(10) + 2);
            gm_set_u8(R(3) + 2, R(0));
            R(0) = gm_u8(R(10) + 3);
            gm_set_u8(R(3) + 3, R(0));
        }
    }
    R(11) = R(1) + 128;
    R(3) = R(15);
}

/* 0x80181910 fn_80181910 (by use) - Material's destructor
   called by: the table at 8032B2D0 */
static void material_dtor(GM_CTX) {
    I2_FN(0x80181910u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = VT_MATERIAL;
        gm_set_u32(R(3) + 0, R(12));
        R(12) = gm_u32(VT_MATERIAL_18);
        ctx->ctr = R(12);
        { ctx->lr = 0x8018194Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(30) + 88);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80380000u;
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            BL(0x80181964u, fn_801D5550);
            R(0) = 0;
            gm_set_u32(R(30) + 88, R(0));
        }
        R(3) = R(30) + 60;
        R(4) = FN_8017E490;
        R(5) = 4;
        R(6) = 4;
        BL(0x80181984u, __destroy_arr_802DCA98);
        { uint32_t a_ = R(30); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80181994u, hle_fn_8018A4B0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x801819A4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x801819C0 fn_801819C0 (by use) - Material::ReserveGXMem: the memory for the textures, matrices, coordinates, stages ...; the counts' defaults
   called by: material_ctor */
static void material_reserve_gx_mem(GM_CTX) {
    I2_FN(0x801819C0u);
    R(0) = gm_u32(R(3) + 76);
    NV_R(20, R(3));
    NV_R(28, gm_u8(R(1) + 107));
    NV_R(21, R(4));
    R(11) = rotl32(R(0), 4) & 0xFu;
    NV_R(29, gm_u8(R(1) + 111));
    cr_cmp_u(ctx, 0, R(11), R(4));
    NV_R(30, gm_u8(R(1) + 115));
    NV_R(31, gm_u8(R(1) + 119));
    NV_R(22, R(5));
    NV_R(23, R(6));
    NV_R(24, R(7));
    NV_R(25, R(8));
    NV_R(26, R(9));
    NV_R(27, R(10));
    if (!CR_BIT(ctx, 0)) {
        R(4) = rotl32(R(0), 8) & 0xFu;
        cr_cmp_u(ctx, 0, R(4), R(5));
        if (!CR_BIT(ctx, 0)) {
            R(4) = rotl32(R(0), 12) & 0xFu;
            cr_cmp_u(ctx, 0, R(4), R(6));
            if (!CR_BIT(ctx, 0)) {
                R(4) = rotl32(R(0), 23) & 0x1Fu;
                cr_cmp_u(ctx, 0, R(4), R(7));
                if (!CR_BIT(ctx, 0)) {
                    R(4) = rotl32(R(0), 18) & 0x1u;
                    cr_cmp_u(ctx, 0, R(4), R(8));
                    if (!CR_BIT(ctx, 0)) {
                        R(4) = rotl32(R(0), 17) & 0x7u;
                        cr_cmp_u(ctx, 0, R(4), R(9));
                        if (!CR_BIT(ctx, 0)) {
                            R(4) = rotl32(R(0), 14) & 0x3u;
                            cr_cmp_u(ctx, 0, R(4), R(10));
                            if (!CR_BIT(ctx, 0)) {
                                R(4) = rotl32(R(0), 24) & 0x1u;
                                cr_cmp_u(ctx, 0, R(4), R(28));
                                if (!CR_BIT(ctx, 0)) {
                                    R(4) = rotl32(R(0), 25) & 0x1u;
                                    cr_cmp_u(ctx, 0, R(4), R(29));
                                    if (!CR_BIT(ctx, 0)) {
                                        R(4) = rotl32(R(0), 26) & 0x1u;
                                        cr_cmp_u(ctx, 0, R(4), R(30));
                                        if (!CR_BIT(ctx, 0)) {
                                            R(0) = rotl32(R(0), 27) & 0x1u;
                                            cr_cmp_u(ctx, 0, R(0), R(31));
                                            if (!CR_BIT(ctx, 0)) {
                                                R(11) = R(1) + 96;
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
        }
    }
    R(4) = gm_u32(R(3) + 88);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80380000u;
        R(3) = gm_u32(LYT_ALLOCATOR_PTR);
        BL(0x80181AA4u, fn_801D5550);
        R(3) = gm_u32(R(20) + 76);
        R(4) = 0;
        R(0) = gm_u32(R(20) + 80);
        R(3) = R(3) & 0x1Fu;
        gm_set_u32(R(20) + 88, R(4));
        R(0) = R(0) & 0x1Fu;
        gm_set_u32(R(20) + 76, R(3));
        gm_set_u32(R(20) + 80, R(0));
    }
    R(5) = R(27) + R(22);
    R(0) = R(25) + R(28);
    R(6) = (int32_t)R(5) * 20;
    R(4) = R(31) + R(29);
    R(3) = R(26) + R(23);
    R(0) = R(30) + R(0);
    R(3) = R(4) + R(3);
    R(7) = 0x80380000u;
    R(0) = R(3) + R(0);
    R(5) = rotl32(R(21), 5) & 0x1FE0u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = rotl32(R(24), 4) & 0xFF0u;
    R(0) = R(6) + R(0);
    R(3) = gm_u32(LYT_ALLOCATOR_PTR);
    R(0) = R(5) + R(0);
    R(4) = R(4) + R(0);
    BL(0x80181B08u, MEMAllocFromAllocator_801D5540);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(20) + 88, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(20) + 76);
        R(0) = (rotl32(R(21), 28) & 0xF0000000u) | (R(0) & ~0xF0000000u);
        R(0) = (rotl32(R(22), 24) & 0xF000000u) | (R(0) & ~0xF000000u);
        R(4) = gm_u32(R(20) + 80);
        R(0) = (rotl32(R(23), 20) & 0xF00000u) | (R(0) & ~0xF00000u);
        R(7) = 0;
        R(0) = (rotl32(R(27), 18) & 0xC0000u) | (R(0) & ~0xC0000u);
        R(0) = (rotl32(R(26), 15) & 0x38000u) | (R(0) & ~0x38000u);
        R(0) = (rotl32(R(25), 14) & 0x4000u) | (R(0) & ~0x4000u);
        R(0) = (rotl32(R(24), 9) & 0x3E00u) | (R(0) & ~0x3E00u);
        R(0) = (rotl32(R(28), 8) & 0x100u) | (R(0) & ~0x100u);
        R(0) = (rotl32(R(29), 7) & 0x80u) | (R(0) & ~0x80u);
        R(0) = (rotl32(R(30), 6) & 0x40u) | (R(0) & ~0x40u);
        R(0) = (rotl32(R(31), 5) & 0x20u) | (R(0) & ~0x20u);
        gm_set_u32(R(20) + 76, R(0));
        R(4) = (rotl32(R(0), 0) & 0xF000000u) | (R(4) & ~0xF000000u);
        R(0) = rotl32(R(0), 9) & 0x1E0u;
        gm_set_u32(R(20) + 80, R(4));
        R(6) = rotl32(R(4), 8) & 0xFu;
        CR0(ctx, R(6));
        R(8) = R(3) + R(0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(6), 0x8u);
            R(5) = R(6) - 8;
            if (CR_BIT(ctx, 1)) {
                R(0) = R(5) + 7;
                R(4) = 0x802F0000u;
                R(3) = 0x802F0000u;
                R(9) = R(8);
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                LFS(1, F_0_5E68);
                LFS(0, MAT_F_1);
                ctx->ctr = R(0);
                cr_cmp_u(ctx, 0, R(5), 0x0u);
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        STFS(R(9) + 0, 1);
                        R(7) = R(7) + 8;
                        STFS(R(9) + 4, 1);
                        STFS(R(9) + 8, 1);
                        STFS(R(9) + 12, 0);
                        STFS(R(9) + 16, 0);
                        STFS(R(9) + 20, 1);
                        STFS(R(9) + 24, 1);
                        STFS(R(9) + 28, 1);
                        STFS(R(9) + 32, 0);
                        STFS(R(9) + 36, 0);
                        STFS(R(9) + 40, 1);
                        STFS(R(9) + 44, 1);
                        STFS(R(9) + 48, 1);
                        STFS(R(9) + 52, 0);
                        STFS(R(9) + 56, 0);
                        STFS(R(9) + 60, 1);
                        STFS(R(9) + 64, 1);
                        STFS(R(9) + 68, 1);
                        STFS(R(9) + 72, 0);
                        STFS(R(9) + 76, 0);
                        STFS(R(9) + 80, 1);
                        STFS(R(9) + 84, 1);
                        STFS(R(9) + 88, 1);
                        STFS(R(9) + 92, 0);
                        STFS(R(9) + 96, 0);
                        STFS(R(9) + 100, 1);
                        STFS(R(9) + 104, 1);
                        STFS(R(9) + 108, 1);
                        STFS(R(9) + 112, 0);
                        STFS(R(9) + 116, 0);
                        STFS(R(9) + 120, 1);
                        STFS(R(9) + 124, 1);
                        STFS(R(9) + 128, 1);
                        STFS(R(9) + 132, 0);
                        STFS(R(9) + 136, 0);
                        STFS(R(9) + 140, 1);
                        STFS(R(9) + 144, 1);
                        STFS(R(9) + 148, 1);
                        STFS(R(9) + 152, 0);
                        STFS(R(9) + 156, 0);
                        R(9) = R(9) + 160;
                        STFS(R(1) + 24, 1);
                        STFS(R(1) + 28, 1);
                        STFS(R(1) + 32, 0);
                        STFS(R(1) + 36, 0);
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
            R(5) = (int32_t)R(7) * 20;
            R(4) = 0x802F0000u;
            R(3) = 0x802F0000u;
            LFS(1, F_0_5E68);
            R(0) = R(6) - R(7);
            LFS(0, MAT_F_1);
            R(3) = R(8) + R(5);
            ctx->ctr = R(0);
            cr_cmp_u(ctx, 0, R(7), R(6));
            if (CR_BIT(ctx, 0)) {
                for (;;) {
                    STFS(R(3) + 0, 1);
                    STFS(R(3) + 4, 1);
                    STFS(R(3) + 8, 1);
                    STFS(R(3) + 12, 0);
                    STFS(R(3) + 16, 0);
                    R(3) = R(3) + 20;
                    STFS(R(1) + 24, 1);
                    STFS(R(1) + 28, 1);
                    STFS(R(1) + 32, 0);
                    STFS(R(1) + 36, 0);
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
        R(11) = gm_u32(R(20) + 76);
        R(4) = 0;
        R(5) = gm_u32(R(20) + 76);
        R(0) = rotl32(R(11), 8) & 0xFu;
        R(3) = gm_u32(R(20) + 80);
        R(7) = (int32_t)R(0) * 20;
        R(3) = (rotl32(R(5), 0) & 0xC0000u) | (R(3) & ~0xC0000u);
        R(10) = rotl32(R(11), 28) & 0x4u;
        gm_set_u32(R(20) + 80, R(3));
        R(6) = rotl32(R(11), 26) & 0x4u;
        NV_R(21, gm_u32(R(20) + 88));
        R(9) = rotl32(R(11), 20) & 0x4u;
        R(8) = rotl32(R(11), 27) & 0x4u;
        R(5) = rotl32(R(11), 14) & 0x3Cu;
        R(0) = rotl32(R(11), 9) & 0x1E0u;
        R(12) = rotl32(R(11), 19) & 0x1Cu;
        R(11) = rotl32(R(11), 29) & 0x4u;
        R(5) = R(5) + R(0);
        R(8) = R(9) + R(8);
        R(6) = R(10) + R(6);
        R(0) = R(12) + R(11);
        R(3) = rotl32(R(3), 14) & 0x3u;
        CR0(ctx, R(3));
        R(5) = R(7) + R(5);
        R(6) = R(8) + R(6);
        R(0) = R(21) + R(0);
        R(5) = R(6) + R(5);
        R(8) = R(5) + R(0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(3), 0x8u);
            R(7) = R(3) - 8;
            if (CR_BIT(ctx, 1)) {
                R(0) = R(7) + 7;
                R(6) = 0x802F0000u;
                R(5) = 0x802F0000u;
                R(9) = R(8);
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                LFS(1, F_0_5E68);
                LFS(0, MAT_F_1);
                ctx->ctr = R(0);
                cr_cmp_u(ctx, 0, R(7), 0x0u);
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        STFS(R(9) + 0, 1);
                        R(4) = R(4) + 8;
                        STFS(R(9) + 4, 1);
                        STFS(R(9) + 8, 1);
                        STFS(R(9) + 12, 0);
                        STFS(R(9) + 16, 0);
                        STFS(R(9) + 20, 1);
                        STFS(R(9) + 24, 1);
                        STFS(R(9) + 28, 1);
                        STFS(R(9) + 32, 0);
                        STFS(R(9) + 36, 0);
                        STFS(R(9) + 40, 1);
                        STFS(R(9) + 44, 1);
                        STFS(R(9) + 48, 1);
                        STFS(R(9) + 52, 0);
                        STFS(R(9) + 56, 0);
                        STFS(R(9) + 60, 1);
                        STFS(R(9) + 64, 1);
                        STFS(R(9) + 68, 1);
                        STFS(R(9) + 72, 0);
                        STFS(R(9) + 76, 0);
                        STFS(R(9) + 80, 1);
                        STFS(R(9) + 84, 1);
                        STFS(R(9) + 88, 1);
                        STFS(R(9) + 92, 0);
                        STFS(R(9) + 96, 0);
                        STFS(R(9) + 100, 1);
                        STFS(R(9) + 104, 1);
                        STFS(R(9) + 108, 1);
                        STFS(R(9) + 112, 0);
                        STFS(R(9) + 116, 0);
                        STFS(R(9) + 120, 1);
                        STFS(R(9) + 124, 1);
                        STFS(R(9) + 128, 1);
                        STFS(R(9) + 132, 0);
                        STFS(R(9) + 136, 0);
                        STFS(R(9) + 140, 1);
                        STFS(R(9) + 144, 1);
                        STFS(R(9) + 148, 1);
                        STFS(R(9) + 152, 0);
                        STFS(R(9) + 156, 0);
                        R(9) = R(9) + 160;
                        STFS(R(1) + 8, 1);
                        STFS(R(1) + 12, 1);
                        STFS(R(1) + 16, 0);
                        STFS(R(1) + 20, 0);
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
            R(7) = (int32_t)R(4) * 20;
            R(6) = 0x802F0000u;
            R(5) = 0x802F0000u;
            LFS(1, F_0_5E68);
            R(0) = R(3) - R(4);
            LFS(0, MAT_F_1);
            R(5) = R(8) + R(7);
            ctx->ctr = R(0);
            cr_cmp_u(ctx, 0, R(4), R(3));
            if (CR_BIT(ctx, 0)) {
                for (;;) {
                    STFS(R(5) + 0, 1);
                    STFS(R(5) + 4, 1);
                    STFS(R(5) + 8, 1);
                    STFS(R(5) + 12, 0);
                    STFS(R(5) + 16, 0);
                    R(5) = R(5) + 20;
                    STFS(R(1) + 8, 1);
                    STFS(R(1) + 12, 1);
                    STFS(R(1) + 16, 0);
                    STFS(R(1) + 20, 0);
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
        R(3) = gm_u32(R(20) + 76);
        R(0) = gm_u32(R(20) + 80);
        R(0) = (rotl32(R(3), 0) & 0x100u) | (R(0) & ~0x100u);
        gm_set_u32(R(20) + 80, R(0));
        R(0) = rotl32(R(0), 24) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(20) + 76);
            R(3) = 1;
            R(7) = gm_u32(R(20) + 88);
            R(0) = 0;
            R(4) = rotl32(R(5), 8) & 0xFu;
            R(6) = rotl32(R(5), 14) & 0x3Cu;
            R(4) = (int32_t)R(4) * 20;
            R(5) = rotl32(R(5), 9) & 0x1E0u;
            R(5) = R(6) + R(5);
            R(4) = R(7) + R(4);
            { uint32_t ea_ = R(4) + R(5); st8(base, ea_, R(3)); R(4) = ea_; }
            gm_set_u8(R(4) + 1, R(3));
            gm_set_u8(R(4) + 2, R(0));
            gm_set_u8(R(4) + 3, R(0));
        }
        R(3) = gm_u32(R(20) + 76);
        R(0) = gm_u32(R(20) + 80);
        R(0) = (rotl32(R(3), 0) & 0x80u) | (R(0) & ~0x80u);
        gm_set_u32(R(20) + 80, R(0));
        R(0) = rotl32(R(0), 25) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(20) + 76);
            R(7) = 0xFFFFFFFFu;
            R(6) = gm_u32(R(20) + 88);
            R(0) = rotl32(R(5), 8) & 0xFu;
            R(4) = rotl32(R(5), 14) & 0x3Cu;
            R(3) = (int32_t)R(0) * 20;
            R(0) = rotl32(R(5), 9) & 0x1E0u;
            R(5) = rotl32(R(5), 26) & 0x4u;
            R(0) = R(4) + R(0);
            R(3) = R(5) + R(3);
            R(0) = R(6) + R(0);
            gm_set_u32(R(3) + R(0), R(7));
        }
        R(3) = gm_u32(R(20) + 76);
        R(0) = gm_u32(R(20) + 80);
        R(0) = (rotl32(R(3), 0) & 0x4000u) | (R(0) & ~0x4000u);
        gm_set_u32(R(20) + 80, R(0));
        R(0) = rotl32(R(0), 18) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(9) = gm_u32(R(20) + 76);
            R(5) = 228;
            R(10) = gm_u32(R(20) + 88);
            R(4) = 192;
            R(0) = rotl32(R(9), 8) & 0xFu;
            R(3) = rotl32(R(9), 14) & 0x3Cu;
            R(6) = (int32_t)R(0) * 20;
            R(8) = rotl32(R(9), 27) & 0x4u;
            R(0) = rotl32(R(9), 9) & 0x1E0u;
            R(7) = rotl32(R(9), 26) & 0x4u;
            R(3) = R(3) + R(0);
            R(0) = R(8) + R(7);
            R(7) = R(6) + R(3);
            R(3) = 213;
            R(6) = R(10) + R(0);
            { uint32_t ea_ = R(6) + R(7); st8(base, ea_, R(5)); R(6) = ea_; }
            R(0) = 234;
            gm_set_u8(R(6) + 1, R(4));
            gm_set_u8(R(6) + 2, R(3));
            gm_set_u8(R(6) + 3, R(0));
        }
        R(3) = gm_u32(R(20) + 76);
        R(0) = gm_u32(R(20) + 80);
        R(0) = (rotl32(R(3), 0) & 0x40u) | (R(0) & ~0x40u);
        gm_set_u32(R(20) + 80, R(0));
        R(0) = rotl32(R(0), 26) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(9) = gm_u32(R(20) + 76);
            R(3) = 119;
            R(10) = gm_u32(R(20) + 88);
            R(0) = 0;
            R(7) = rotl32(R(9), 20) & 0x4u;
            R(4) = rotl32(R(9), 27) & 0x4u;
            R(4) = R(7) + R(4);
            R(6) = rotl32(R(9), 26) & 0x4u;
            R(4) = R(6) + R(4);
            R(5) = rotl32(R(9), 8) & 0xFu;
            R(6) = (int32_t)R(5) * 20;
            R(8) = rotl32(R(9), 14) & 0x3Cu;
            R(7) = rotl32(R(9), 9) & 0x1E0u;
            R(4) = R(10) + R(4);
            R(5) = R(8) + R(7);
            R(5) = R(6) + R(5);
            { uint32_t ea_ = R(4) + R(5); st8(base, ea_, R(3)); R(4) = ea_; }
            gm_set_u8(R(4) + 1, R(0));
            gm_set_u8(R(4) + 2, R(0));
            gm_set_u8(R(4) + 3, R(0));
        }
        R(3) = gm_u32(R(20) + 76);
        R(0) = gm_u32(R(20) + 80);
        R(0) = (rotl32(R(3), 0) & 0x20u) | (R(0) & ~0x20u);
        gm_set_u32(R(20) + 80, R(0));
        R(0) = rotl32(R(0), 27) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(7) = gm_u32(R(20) + 76);
            R(5) = 1;
            R(11) = gm_u32(R(20) + 88);
            R(4) = 4;
            R(0) = rotl32(R(7), 8) & 0xFu;
            R(6) = rotl32(R(7), 28) & 0x4u;
            R(3) = rotl32(R(7), 26) & 0x4u;
            R(10) = rotl32(R(7), 20) & 0x4u;
            R(9) = rotl32(R(7), 27) & 0x4u;
            R(8) = rotl32(R(7), 14) & 0x3Cu;
            R(7) = rotl32(R(7), 9) & 0x1E0u;
            R(6) = R(6) + R(3);
            R(7) = R(8) + R(7);
            R(9) = R(10) + R(9);
            R(8) = (int32_t)R(0) * 20;
            R(3) = 5;
            R(6) = R(9) + R(6);
            R(0) = 15;
            R(7) = R(8) + R(7);
            R(6) = R(11) + R(6);
            { uint32_t ea_ = R(6) + R(7); st8(base, ea_, R(5)); R(6) = ea_; }
            gm_set_u8(R(6) + 1, R(4));
            gm_set_u8(R(6) + 2, R(3));
            gm_set_u8(R(6) + 3, R(0));
        }
    }
    R(11) = R(1) + 96;
}

/* 0x80182060 fn_80182060 (by use) - Material::GetTexSRTAry (after the textures)
   called by: fn_8017DCC0 */
static void material_tex_srt_ary(GM_CTX) {
    R(0) = gm_u32(R(3) + 76);
    R(3) = gm_u32(R(3) + 88);
    R(0) = rotl32(R(0), 9) & 0x1E0u;
    R(3) = R(3) + R(0);
}

/* 0x80182080 fn_80182080 (by use) - Material::GetTexCoordGenAry (after the texture matrices)
   called by: picture_append_obj */
static void material_tex_coord_gen_ary(GM_CTX) {
    R(4) = gm_u32(R(3) + 76);
    R(5) = gm_u32(R(3) + 88);
    R(0) = rotl32(R(4), 8) & 0xFu;
    R(3) = rotl32(R(4), 9) & 0x1E0u;
    R(0) = (int32_t)R(0) * 20;
    R(0) = R(5) + R(0);
    R(3) = R(3) + R(0);
}

/* 0x801820A0 fn_801820A0 (by use) - Material::GetIndTexSRTAry
   called by: fn_8017DCC0 */
static void material_ind_tex_srt_ary(GM_CTX) {
    R(9) = gm_u32(R(3) + 76);
    R(11) = gm_u32(R(3) + 88);
    R(0) = rotl32(R(9), 8) & 0xFu;
    R(8) = rotl32(R(9), 28) & 0x4u;
    R(3) = (int32_t)R(0) * 20;
    R(6) = rotl32(R(9), 26) & 0x4u;
    R(7) = rotl32(R(9), 20) & 0x4u;
    R(5) = rotl32(R(9), 27) & 0x4u;
    R(4) = rotl32(R(9), 14) & 0x3Cu;
    R(0) = rotl32(R(9), 9) & 0x1E0u;
    R(0) = R(4) + R(0);
    R(10) = rotl32(R(9), 19) & 0x1Cu;
    R(9) = rotl32(R(9), 29) & 0x4u;
    R(5) = R(7) + R(5);
    R(4) = R(8) + R(6);
    R(3) = R(3) + R(0);
    R(4) = R(5) + R(4);
    R(0) = R(10) + R(9);
    R(3) = R(4) + R(3);
    R(0) = R(11) + R(0);
    R(3) = R(3) + R(0);
}

/* 0x80182100 fn_80182100 (by use) - Material::SetTextureNum: the new ones cleared
   called by: picture_append_obj */
static void material_set_texture_num(GM_CTX) {
    I2_FN(0x80182100u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 80);
        R(3) = gm_u32(R(3) + 88);
        R(0) = rotl32(R(4), 9) & 0x1E0u;
        NV_R(30, rotl32(R(4), 4) & 0xFu);
        NV_R(31, R(3) + R(0));
        for (;;) {
            cr_cmp_u(ctx, 0, R(30), R(29));
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(28) + 80);
                R(0) = (rotl32(R(29), 28) & 0xF0000000u) | (R(0) & ~0xF0000000u);
                gm_set_u32(R(28) + 80, R(0));
                return;
            }
            GM_LOOP();
            R(3) = R(31);
            R(4) = 0;
            R(5) = 32;
            BL(0x80182154u, memset_800046B4);
            NV_R(31, R(31) + 32);
            NV_R(30, R(30) + 1);
        }
    }
}

/* 0x80182190 fn_80182190 (by use) - Material::SetTexCoordGenNum: the new ones to their defaults
   called by: picture_append_obj */
static void material_set_tex_coord_gen_num(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(7) = gm_u32(R(3) + 76);
        R(0) = gm_u32(R(3) + 80);
        R(5) = rotl32(R(7), 8) & 0xFu;
        R(8) = gm_u32(R(3) + 88);
        R(6) = (int32_t)R(5) * 20;
        R(12) = rotl32(R(0), 12) & 0xFu;
        R(5) = rotl32(R(7), 9) & 0x1E0u;
        cr_cmp_u(ctx, 1, R(12), R(4));
        R(0) = R(8) + R(6);
        R(11) = R(5) + R(0);
        if (CR_BIT(ctx, 4)) {
            R(0) = R(4) - R(12);
            R(9) = R(4) - 8;
            cr_cmp_u(ctx, 0, R(0), 0x8u);
            if (CR_BIT(ctx, 1)) {
                if (!CR_BIT(ctx, 5)) {
                    R(0) = R(9) + 7;
                    R(5) = rotl32(R(12), 2) & 0xFFFFFFFCu;
                    R(0) = R(0) - R(12);
                    R(8) = 1;
                    R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                    R(10) = R(11) + R(5);
                    R(7) = 4;
                    R(6) = 60;
                    R(5) = 0;
                    ctx->ctr = R(0);
                    cr_cmp_u(ctx, 0, R(12), R(9));
                    if (CR_BIT(ctx, 0)) {
                        for (;;) {
                            gm_set_u8(R(10) + 0, R(8));
                            R(12) = R(12) + 8;
                            gm_set_u8(R(10) + 1, R(7));
                            gm_set_u8(R(10) + 2, R(6));
                            gm_set_u8(R(10) + 3, R(5));
                            gm_set_u8(R(10) + 4, R(8));
                            gm_set_u8(R(10) + 5, R(7));
                            gm_set_u8(R(10) + 6, R(6));
                            gm_set_u8(R(10) + 7, R(5));
                            gm_set_u8(R(10) + 8, R(8));
                            gm_set_u8(R(10) + 9, R(7));
                            gm_set_u8(R(10) + 10, R(6));
                            gm_set_u8(R(10) + 11, R(5));
                            gm_set_u8(R(10) + 12, R(8));
                            gm_set_u8(R(10) + 13, R(7));
                            gm_set_u8(R(10) + 14, R(6));
                            gm_set_u8(R(10) + 15, R(5));
                            gm_set_u8(R(10) + 16, R(8));
                            gm_set_u8(R(10) + 17, R(7));
                            gm_set_u8(R(10) + 18, R(6));
                            gm_set_u8(R(10) + 19, R(5));
                            gm_set_u8(R(10) + 20, R(8));
                            gm_set_u8(R(10) + 21, R(7));
                            gm_set_u8(R(10) + 22, R(6));
                            gm_set_u8(R(10) + 23, R(5));
                            gm_set_u8(R(10) + 24, R(8));
                            gm_set_u8(R(10) + 25, R(7));
                            gm_set_u8(R(10) + 26, R(6));
                            gm_set_u8(R(10) + 27, R(5));
                            gm_set_u8(R(10) + 28, R(8));
                            gm_set_u8(R(10) + 29, R(7));
                            gm_set_u8(R(10) + 30, R(6));
                            gm_set_u8(R(10) + 31, R(5));
                            R(10) = R(10) + 32;
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                    }
                }
            }
            R(5) = rotl32(R(12), 2) & 0xFFFFFFFCu;
            R(0) = R(4) - R(12);
            R(9) = R(11) + R(5);
            R(8) = 1;
            R(7) = 4;
            R(6) = 60;
            R(5) = 0;
            ctx->ctr = R(0);
            cr_cmp_u(ctx, 0, R(12), R(4));
            if (CR_BIT(ctx, 0)) {
                for (;;) {
                    gm_set_u8(R(9) + 0, R(8));
                    gm_set_u8(R(9) + 1, R(7));
                    gm_set_u8(R(9) + 2, R(6));
                    gm_set_u8(R(9) + 3, R(5));
                    R(9) = R(9) + 4;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(0) = gm_u32(R(3) + 80);
                        R(0) = (rotl32(R(4), 20) & 0xF00000u) | (R(0) & ~0xF00000u);
                        gm_set_u32(R(3) + 80, R(0));
                        return;
                    }
                    GM_LOOP();
                }
            }
        }
        R(0) = gm_u32(R(3) + 80);
        R(0) = (rotl32(R(4), 20) & 0xF00000u) | (R(0) & ~0xF00000u);
        gm_set_u32(R(3) + 80, R(0));
    }
}

/* 0x801822F0 fn_801822F0 (by use) - Material::SetTexture(index, TPL): the wrap modes stay
   called by: fn_8017DCC0 */
static void material_set_texture_pal(GM_CTX) {
    I2_FN(0x801822F0u);
    R(0) = rotl32(R(4), 5) & 0x1FE0u;
    NV_R(28, R(5));
    R(3) = gm_u32(R(3) + 88);
    NV_R(31, R(3) + R(0));
    R(3) = R(31);
    BL(0x80182324u, fn_801C7230);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80182330u, fn_801C7240);
    NV_R(29, R(3));
    R(3) = R(31);
    R(4) = R(28);
    R(5) = 0;
    BL(0x80182344u, fn_8017F250);
    R(3) = R(31);
    R(4) = R(30);
    R(5) = R(29);
    BL(0x80182354u, GXInitTexObjWrapMode_801C7100);
}

/* 0x80182380 fn_80182380 (by use) - Material::SetTexture(index, GXTexObj): a copy, its user data cleared
   called by: picture_append_obj */
static void material_set_texture_obj(GM_CTX) {
    R(3) = gm_u32(R(3) + 88);
    R(0) = rotl32(R(4), 5) & 0x1FE0u;
    R(6) = gm_u32(R(5) + 0);
    R(4) = 0;
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 0, R(6));
    R(6) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 4, R(0));
    R(0) = gm_u32(R(5) + 12);
    gm_set_u32(R(3) + 8, R(6));
    R(6) = gm_u32(R(5) + 16);
    gm_set_u32(R(3) + 12, R(0));
    R(0) = gm_u32(R(5) + 20);
    gm_set_u32(R(3) + 16, R(6));
    R(6) = gm_u32(R(5) + 24);
    gm_set_u32(R(3) + 20, R(0));
    R(0) = gm_u32(R(5) + 28);
    gm_set_u32(R(3) + 24, R(6));
    gm_set_u32(R(3) + 28, R(0));
    fn_801C7160(ctx, base);
}

/* 0x801823E0 fn_801823E0 (by use) - Material::SetColorElement(which, value): the material's colour, the TEV colours (clamped by type), the constant colours
   called by: fn_8017DCC0 */
static void material_set_color_element(GM_CTX) {
    R(6) = R(4) - 16;
    cr_cmp_u(ctx, 0, R(6), 0xFu);
    if (!CR_BIT(ctx, 1)) {
        { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(7) = rotl32(R(6), 30) & 0x3FFFFFFFu;
        R(6) = R(5) & ~R(0);
        R(5) = 255;
        R(0) = (uint32_t)(int16_t)R(6);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
        if (!CR_BIT(ctx, 1)) R(5) = R(6);
        R(0) = R(4) - 16;
        R(4) = R(5) & 0xFFu;
        R(0) = R(0) & 0x3u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
            R(3) = R(3) + R(0);
            gm_set_u8(R(3) + 60, R(4));
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                gm_set_u8(R(3) + 61, R(4));
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    gm_set_u8(R(3) + 62, R(4));
                } else {
                    cr_cmp_u(ctx, 0, R(0), 0x3u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                        R(3) = R(3) + R(0);
                        gm_set_u8(R(3) + 63, R(4));
                    }
                }
            }
        }
    } else {
        R(0) = R(4) - 4;
        cr_cmp_u(ctx, 0, R(0), 0xBu);
        if (!CR_BIT(ctx, 1)) {
            R(4) = R(0) & 0x3u;
            CR0(ctx, R(4));
            R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
            if (CR_BIT(ctx, 2)) {
                R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                R(3) = R(3) + R(0);
                gm_set_u16(R(3) + 36, R(5));
            } else {
                cr_cmp_u(ctx, 0, R(4), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                    R(3) = R(3) + R(0);
                    gm_set_u16(R(3) + 38, R(5));
                } else {
                    cr_cmp_u(ctx, 0, R(4), 0x2u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                        R(3) = R(3) + R(0);
                        gm_set_u16(R(3) + 40, R(5));
                    } else {
                        cr_cmp_u(ctx, 0, R(4), 0x3u);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                            R(3) = R(3) + R(0);
                            gm_set_u16(R(3) + 42, R(5));
                        }
                    }
                }
            }
        } else {
            cr_cmp_u(ctx, 0, R(4), 0x3u);
            if (!CR_BIT(ctx, 1)) {
                R(0) = gm_u32(R(3) + 80);
                R(0) = rotl32(R(0), 25) & 0x1u;
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (!CR_BIT(ctx, 0)) {
                    R(7) = gm_u32(R(3) + 76);
                    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
                    R(9) = R(5) & ~R(0);
                    R(8) = gm_u32(R(3) + 88);
                    R(0) = rotl32(R(7), 8) & 0xFu;
                    R(6) = rotl32(R(7), 14) & 0x3Cu;
                    R(5) = (int32_t)R(0) * 20;
                    R(3) = rotl32(R(7), 9) & 0x1E0u;
                    R(0) = (uint32_t)(int16_t)R(9);
                    R(7) = rotl32(R(7), 26) & 0x4u;
                    R(3) = R(6) + R(3);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
                    R(5) = R(7) + R(5);
                    R(0) = 255;
                    R(3) = R(8) + R(3);
                    R(3) = R(5) + R(3);
                    if (!CR_BIT(ctx, 1)) R(0) = R(9);
                    R(4) = R(4) & 0x3u;
                    CR0(ctx, R(4));
                    R(0) = R(0) & 0xFFu;
                    if (CR_BIT(ctx, 2)) {
                        gm_set_u8(R(3) + 0, R(0));
                    } else {
                        cr_cmp_u(ctx, 0, R(4), 0x1u);
                        if (CR_BIT(ctx, 2)) {
                            gm_set_u8(R(3) + 1, R(0));
                        } else {
                            cr_cmp_u(ctx, 0, R(4), 0x2u);
                            if (CR_BIT(ctx, 2)) {
                                gm_set_u8(R(3) + 2, R(0));
                            } else {
                                cr_cmp_u(ctx, 0, R(4), 0x3u);
                                if (CR_BIT(ctx, 2)) gm_set_u8(R(3) + 3, R(0));
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x801825A0 fn_801825A0 (by use) - Material::SetupGX(vertex colours are used, alpha): the channels, coordinates, matrices, textures, TEV stages, indirect stages, alpha test, blending
   called by: the table at 8032B2D4 */
static void material_setup_gx(GM_CTX) {
    I2_FN(0x801825A0u);
    NV_R(26, R(3));
    NV_R(28, R(4));
    NV_R(27, R(5));
    NV_R(30, 1);
    NV_R(23, 0);
    R(3) = 1;
    BL(0x801825E0u, GXSetNumChans_801C6AC0);
    R(3) = gm_u32(R(26) + 76);
    R(0) = rotl32(R(3), 24) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 4;
        R(4) = 0;
        R(5) = 0;
        R(6) = 1;
        R(7) = 0;
        R(8) = 0;
        R(9) = 2;
        BL(0x801826ACu, GXSetChanCtrl_801C6AF0);
    } else {
        R(0) = rotl32(R(3), 8) & 0xFu;
        R(7) = gm_u32(R(26) + 88);
        R(0) = (int32_t)R(0) * 20;
        R(5) = rotl32(R(3), 14) & 0x3Cu;
        R(4) = rotl32(R(3), 9) & 0x1E0u;
        R(3) = 0;
        R(6) = R(5) + R(4);
        R(4) = 0;
        R(0) = R(7) + R(0);
        R(5) = 0;
        NV_R(24, R(6) + R(0));
        R(6) = gm_u8(R(6) + R(0));
        R(7) = 0;
        R(8) = 0;
        R(9) = 2;
        BL(0x8018262Cu, GXSetChanCtrl_801C6AF0);
        R(6) = gm_u8(R(24) + 1);
        R(3) = 2;
        R(4) = 0;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        R(9) = 2;
        BL(0x8018264Cu, GXSetChanCtrl_801C6AF0);
        R(3) = gm_u8(R(24) + 0);
        NV_R(30, 1);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(24) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) NV_R(30, 0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(23, 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(23, 1);
        } else {
            R(0) = gm_u8(R(24) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) NV_R(23, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    NV_R(29, 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        NV_R(29, 1);
        if (CR_BIT(ctx, 2)) NV_R(29, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(26) + 76);
        R(0) = 0xFFFFFFFFu;
        gm_set_u32(R(1) + 48, R(0));
        R(0) = rotl32(R(5), 25) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(5), 8) & 0xFu;
            R(4) = rotl32(R(5), 14) & 0x3Cu;
            R(3) = (int32_t)R(0) * 20;
            R(6) = gm_u32(R(26) + 88);
            R(0) = rotl32(R(5), 9) & 0x1E0u;
            R(5) = rotl32(R(5), 26) & 0x4u;
            R(0) = R(4) + R(0);
            R(3) = R(5) + R(3);
            R(0) = R(6) + R(0);
            R(6) = R(3) + R(0);
            R(5) = gm_u8(R(3) + R(0));
            R(4) = gm_u8(R(6) + 1);
            R(3) = gm_u8(R(6) + 2);
            R(0) = gm_u8(R(6) + 3);
            gm_set_u8(R(1) + 48, R(5));
            gm_set_u8(R(1) + 49, R(4));
            gm_set_u8(R(1) + 50, R(3));
            gm_set_u8(R(1) + 51, R(0));
        }
        R(0) = gm_u32(R(1) + 48);
        R(5) = R(27);
        gm_set_u32(R(1) + 40, R(0));
        R(3) = R(1) + 36;
        R(4) = R(1) + 40;
        BL(0x80182744u, fn_8017E8E0);
        R(7) = gm_u8(R(1) + 36);
        R(4) = R(1) + 32;
        R(6) = gm_u8(R(1) + 37);
        R(3) = 4;
        R(5) = gm_u8(R(1) + 38);
        R(0) = gm_u8(R(1) + 39);
        gm_set_u8(R(1) + 48, R(7));
        gm_set_u8(R(1) + 49, R(6));
        gm_set_u8(R(1) + 50, R(5));
        gm_set_u8(R(1) + 51, R(0));
        R(0) = gm_u32(R(1) + 48);
        gm_set_u32(R(1) + 32, R(0));
        BL(0x80182778u, GXSetChanMatColor_801C69E0);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        NV_R(29, 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, 1);
        } else {
            R(3) = gm_u32(R(1) + 48);
            R(0) = R(3) + 0x10000u;
            cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
            if (!CR_BIT(ctx, 2)) NV_R(29, 1);
        }
    }
    NV_R(31, 0);
    gm_set_u8(R(1) + 92, R(31));
    gm_set_u8(R(1) + 93, R(31));
    gm_set_u8(R(1) + 94, R(31));
    gm_set_u8(R(1) + 95, R(31));
    gm_set_u8(R(1) + 96, R(31));
    gm_set_u8(R(1) + 97, R(31));
    gm_set_u8(R(1) + 98, R(31));
    gm_set_u8(R(1) + 99, R(31));
    gm_set_u8(R(1) + 100, R(31));
    gm_set_u8(R(1) + 101, R(31));
    R(0) = gm_u32(R(26) + 80);
    R(3) = rotl32(R(0), 12) & 0xFu;
    BL(0x801827D0u, GXSetNumTexGens_801C4A20);
    R(0) = gm_u32(R(26) + 80);
    R(0) = rotl32(R(0), 12) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(26) + 76);
        R(3) = 0xAAAB0000u;
        R(5) = gm_u32(R(26) + 88);
        NV_R(27, R(1) + 92);
        R(0) = rotl32(R(4), 8) & 0xFu;
        R(4) = rotl32(R(4), 9) & 0x1E0u;
        R(0) = (int32_t)R(0) * 20;
        NV_R(25, R(3) - 21845);
        NV_R(28, 0);
        NV_R(24, 1);
        R(0) = R(5) + R(0);
        NV_R(23, R(4) + R(0));
        for (;;) {
            R(0) = gm_u32(R(26) + 80);
            R(0) = rotl32(R(0), 12) & 0xFu;
            cr_cmp_u(ctx, 0, R(28), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(0) = gm_u8(R(23) + 0);
            R(6) = gm_u8(R(23) + 2);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(6), 0x3Cu);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(6) - 30;
                    NV_R(31, 1);
                    R(0) = ((uint64_t)R(25) * R(0)) >> 32;
                    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
                    gm_set_u8(R(27) + R(0), R(24));
                }
            }
            R(4) = gm_u8(R(23) + 0);
            R(3) = R(28);
            R(5) = gm_u8(R(23) + 1);
            R(7) = 0;
            R(8) = 125;
            BL(0x80182854u, GXSetTexCoordGen2_801C47D0);
            NV_R(23, R(23) + 4);
            NV_R(28, R(28) + 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(26) + 76);
        NV_R(27, R(1) + 92);
        R(3) = gm_u32(R(26) + 88);
        NV_R(28, 0);
        R(0) = rotl32(R(0), 9) & 0x1E0u;
        NV_R(23, R(3) + R(0));
        for (;;) {
            R(0) = gm_u32(R(26) + 80);
            R(3) = R(28) & 0xFFu;
            R(0) = rotl32(R(0), 8) & 0xFu;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(3) = R(28) & 0xFFu;
            R(0) = gm_u8(R(27) + R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = (int32_t)R(3) * 20;
                R(3) = R(1) + 160;
                R(4) = R(23) + R(0);
                BL(0x801828B0u, hle_fn_80180440);
                R(3) = R(28) & 0xFFu;
                R(0) = rotl32(R(28), 2) & 0x3FCu;
                R(4) = R(0) - R(3);
                R(5) = 1;
                R(3) = R(1) + 160;
                R(4) = R(4) + 30;
                BL(0x801828CCu, GXLoadTexMtxImm_801C9A80);
            }
            NV_R(28, R(28) + 1);
        }
    }
    R(0) = gm_u32(R(26) + 80);
    R(0) = rotl32(R(0), 4) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(26) + 88));
        NV_R(28, 0);
        NV_R(27, 0);
        for (;;) {
            R(0) = gm_u32(R(26) + 80);
            R(0) = rotl32(R(0), 4) & 0xFu;
            cr_cmp_u(ctx, 0, R(27), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(4) = gm_u32(R(31) + 0);
            R(3) = R(1) + 128;
            R(0) = gm_u32(R(31) + 4);
            gm_set_u32(R(1) + 132, R(0));
            gm_set_u32(R(1) + 128, R(4));
            R(4) = gm_u32(R(31) + 8);
            R(0) = gm_u32(R(31) + 12);
            gm_set_u32(R(1) + 140, R(0));
            gm_set_u32(R(1) + 136, R(4));
            R(4) = gm_u32(R(31) + 16);
            R(0) = gm_u32(R(31) + 20);
            gm_set_u32(R(1) + 148, R(0));
            gm_set_u32(R(1) + 144, R(4));
            R(4) = gm_u32(R(31) + 24);
            R(0) = gm_u32(R(31) + 28);
            gm_set_u32(R(1) + 156, R(0));
            gm_set_u32(R(1) + 152, R(4));
            BL(0x80182948u, fn_801C7220);
            R(0) = R(3) - 8;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 1)) {
                R(3) = R(1) + 128;
                BL(0x8018295Cu, fn_801C7170);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(6) = R(3);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = gm_u32(R(6) + 8);
                    R(3) = R(1) + 80;
                    R(5) = gm_u32(R(6) + 4);
                    R(6) = gm_u16(R(6) + 0);
                    BL(0x8018297Cu, GXInitTlutObj_801C7520);
                    R(4) = R(28);
                    R(3) = R(1) + 80;
                    BL(0x80182988u, fn_801C7550);
                    R(4) = R(28);
                    R(3) = R(1) + 128;
                    BL(0x80182994u, GXInitTexObjTlut_801C7120);
                    NV_R(28, R(28) + 1);
                }
            }
            R(4) = R(27);
            R(3) = R(1) + 128;
            BL(0x801829A4u, GXLoadTexObj_801C74C0);
            NV_R(31, R(31) + 32);
            NV_R(27, R(27) + 1);
        }
    }
    R(5) = gm_u32(R(26) + 36);
    R(4) = R(1) + 72;
    R(0) = gm_u32(R(26) + 40);
    R(3) = 1;
    gm_set_u32(R(1) + 76, R(0));
    gm_set_u32(R(1) + 72, R(5));
    BL(0x801829D8u, GXSetTevColorS10_801C8490);
    R(5) = gm_u32(R(26) + 44);
    R(4) = R(1) + 64;
    R(0) = gm_u32(R(26) + 48);
    R(3) = 2;
    gm_set_u32(R(1) + 68, R(0));
    gm_set_u32(R(1) + 64, R(5));
    BL(0x801829F4u, GXSetTevColorS10_801C8490);
    R(5) = gm_u32(R(26) + 52);
    R(4) = R(1) + 56;
    R(0) = gm_u32(R(26) + 56);
    R(3) = 3;
    gm_set_u32(R(1) + 60, R(0));
    gm_set_u32(R(1) + 56, R(5));
    BL(0x80182A10u, GXSetTevColorS10_801C8490);
    R(0) = gm_u32(R(26) + 60);
    R(4) = R(1) + 28;
    gm_set_u32(R(1) + 28, R(0));
    R(3) = 0;
    BL(0x80182A24u, GXSetTevKColor_801C8500);
    R(0) = gm_u32(R(26) + 64);
    R(4) = R(1) + 24;
    gm_set_u32(R(1) + 24, R(0));
    R(3) = 1;
    BL(0x80182A38u, GXSetTevKColor_801C8500);
    R(0) = gm_u32(R(26) + 68);
    R(4) = R(1) + 20;
    gm_set_u32(R(1) + 20, R(0));
    R(3) = 2;
    BL(0x80182A4Cu, GXSetTevKColor_801C8500);
    R(0) = gm_u32(R(26) + 72);
    R(4) = R(1) + 16;
    gm_set_u32(R(1) + 16, R(0));
    R(3) = 3;
    BL(0x80182A60u, GXSetTevKColor_801C8500);
    R(8) = gm_u32(R(26) + 76);
    R(0) = rotl32(R(8), 18) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(4) = 0;
        R(5) = 1;
        R(6) = 2;
        R(7) = 3;
        BL(0x80182AE8u, GXSetTevSwapModeTable_801C8640);
        R(3) = 1;
        R(4) = 0;
        R(5) = 0;
        R(6) = 0;
        R(7) = 3;
        BL(0x80182B00u, GXSetTevSwapModeTable_801C8640);
        R(3) = 2;
        R(4) = 1;
        R(5) = 1;
        R(6) = 1;
        R(7) = 3;
        BL(0x80182B18u, GXSetTevSwapModeTable_801C8640);
        R(3) = 3;
        R(4) = 2;
        R(5) = 2;
        R(6) = 2;
        R(7) = 3;
        BL(0x80182B30u, GXSetTevSwapModeTable_801C8640);
    } else {
        R(0) = rotl32(R(8), 8) & 0xFu;
        R(6) = rotl32(R(8), 27) & 0x4u;
        R(4) = (int32_t)R(0) * 20;
        R(5) = rotl32(R(8), 26) & 0x4u;
        R(3) = rotl32(R(8), 14) & 0x3Cu;
        R(7) = gm_u32(R(26) + 88);
        R(0) = rotl32(R(8), 9) & 0x1E0u;
        R(3) = R(3) + R(0);
        R(0) = R(6) + R(5);
        NV_R(23, 0);
        R(3) = R(4) + R(3);
        R(0) = R(7) + R(0);
        NV_R(27, R(3) + R(0));
        for (;;) {
            R(0) = gm_u8(R(27) + 0);
            R(3) = R(23);
            R(4) = R(0) & 0x3u;
            R(5) = rotl32(R(0), 30) & 0x3u;
            R(6) = rotl32(R(0), 28) & 0x3u;
            R(7) = rotl32(R(0), 26) & 0x3u;
            BL(0x80182ABCu, GXSetTevSwapModeTable_801C8640);
            NV_R(23, R(23) + 1);
            NV_R(27, R(27) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(23), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(0) = gm_u32(R(26) + 80);
    NV_R(27, 0);
    gm_set_u8(R(1) + 44, R(27));
    R(3) = rotl32(R(0), 23) & 0x1Fu;
    CR0(ctx, R(3));
    gm_set_u8(R(1) + 45, R(27));
    gm_set_u8(R(1) + 46, R(27));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(0), 4) & 0xFu;
        CR0(ctx, R(0));
        NV_R(28, 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(24, D_8032B288);
                    NV_R(23, 0);
                    NV_R(25, D_8032B2A8);
                    for (;;) {
                        R(0) = gm_u32(R(26) + 80);
                        R(0) = rotl32(R(0), 4) & 0xFu;
                        cr_cmp_u(ctx, 0, R(23), R(0));
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                        NV_R(22, R(28) & 0xFFu);
                        R(4) = R(23);
                        R(3) = R(22);
                        R(5) = R(23);
                        R(6) = 255;
                        BL(0x80182EACu, GXSetTevOrder_801C8790);
                        cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
                        R(7) = 0;
                        if (CR_BIT(ctx, 2)) R(7) = 15;
                        cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
                        NV_R(31, 0);
                        if (CR_BIT(ctx, 2)) NV_R(31, 7);
                        R(3) = R(22);
                        R(4) = 15;
                        R(5) = 8;
                        R(6) = 14;
                        BL(0x80182EE0u, GXSetTevColorIn_801C82F0);
                        R(3) = R(22);
                        R(7) = R(31);
                        R(4) = 7;
                        R(5) = 4;
                        R(6) = 6;
                        BL(0x80182EF8u, GXSetTevAlphaIn_801C8330);
                        R(4) = gm_u32(R(24) + 0);
                        R(3) = R(22);
                        BL(0x80182F04u, GXSetTevKColorSel_801C8560);
                        R(4) = gm_u32(R(25) + 0);
                        R(3) = R(22);
                        BL(0x80182F10u, GXSetTevKAlphaSel_801C85B0);
                        NV_R(28, R(28) + 1);
                        NV_R(24, R(24) + 4);
                        NV_R(25, R(25) + 4);
                        NV_R(23, R(23) + 1);
                    }
                } else {
                    R(3) = 0;
                    R(4) = 0;
                    R(5) = 0;
                    R(6) = 255;
                    BL(0x80182DE0u, GXSetTevOrder_801C8790);
                    R(3) = 0;
                    R(4) = 15;
                    R(5) = 15;
                    R(6) = 15;
                    R(7) = 8;
                    BL(0x80182DF8u, GXSetTevColorIn_801C82F0);
                    R(3) = 0;
                    R(4) = 7;
                    R(5) = 7;
                    R(6) = 7;
                    R(7) = 4;
                    BL(0x80182E10u, GXSetTevAlphaIn_801C8330);
                    R(3) = 1;
                    R(4) = 1;
                    R(5) = 1;
                    R(6) = 255;
                    BL(0x80182E24u, GXSetTevOrder_801C8790);
                    R(3) = 1;
                    R(4) = 8;
                    R(5) = 0;
                    R(6) = 14;
                    R(7) = 15;
                    BL(0x80182E3Cu, GXSetTevColorIn_801C82F0);
                    R(3) = 1;
                    R(4) = 4;
                    R(5) = 0;
                    R(6) = 6;
                    R(7) = 7;
                    BL(0x80182E54u, GXSetTevAlphaIn_801C8330);
                    R(4) = 0x80330000u;
                    R(3) = 1;
                    R(4) = gm_u32(D_8032B288);
                    BL(0x80182E64u, GXSetTevKColorSel_801C8560);
                    R(4) = 0x80330000u;
                    R(3) = 1;
                    R(4) = gm_u32(D_8032B2A8);
                    BL(0x80182E74u, GXSetTevKAlphaSel_801C85B0);
                    NV_R(28, 2);
                }
                R(3) = 0x802F0000u;
                R(4) = (uint32_t)(int16_t)gm_u16(R(26) + 36);
                R(0) = (uint32_t)(int16_t)gm_u16(MAT_COLOR_0);
                R(5) = 0;
                cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(4) = MAT_COLOR_0;
                    R(3) = (uint32_t)(int16_t)gm_u16(R(26) + 38);
                    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 2);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = (uint32_t)(int16_t)gm_u16(R(26) + 40);
                        R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = (uint32_t)(int16_t)gm_u16(R(26) + 42);
                            R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 6);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) R(5) = 1;
                        }
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                int go1 = 0;
                if (CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    R(0) = (uint32_t)(int16_t)gm_u16(R(26) + 44);
                    R(3) = 0;
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = (uint32_t)(int16_t)gm_u16(R(26) + 46);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = (uint32_t)(int16_t)gm_u16(R(26) + 48);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = (uint32_t)(int16_t)gm_u16(R(26) + 50);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
                                if (CR_BIT(ctx, 2)) R(3) = 1;
                            }
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) go1 = 1;
                }
                if (go1) {
                    NV_R(22, R(28) & 0xFFu);
                    R(4) = 255;
                    R(3) = R(22);
                    R(5) = 255;
                    R(6) = 255;
                    BL(0x80182FE0u, GXSetTevOrder_801C8790);
                    R(3) = R(22);
                    R(4) = 2;
                    R(5) = 4;
                    R(6) = 0;
                    R(7) = 15;
                    BL(0x80182FF8u, GXSetTevColorIn_801C82F0);
                    R(3) = R(22);
                    R(4) = 1;
                    R(5) = 2;
                    R(6) = 0;
                    R(7) = 7;
                    BL(0x80183010u, GXSetTevAlphaIn_801C8330);
                    NV_R(28, R(28) + 1);
                }
            } else {
                R(3) = 0;
                R(4) = 0;
                R(5) = 0;
                R(6) = 255;
                BL(0x80182D8Cu, GXSetTevOrder_801C8790);
                R(3) = 0;
                R(4) = 2;
                R(5) = 4;
                R(6) = 8;
                R(7) = 15;
                BL(0x80182DA4u, GXSetTevColorIn_801C82F0);
                R(3) = 0;
                R(4) = 1;
                R(5) = 2;
                R(6) = 4;
                R(7) = 7;
                BL(0x80182DBCu, GXSetTevAlphaIn_801C8330);
                NV_R(28, 1);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(22, R(28) & 0xFFu);
                R(4) = 255;
                R(3) = R(22);
                R(5) = 255;
                R(6) = 4;
                BL(0x80183034u, GXSetTevOrder_801C8790);
                R(3) = R(22);
                R(4) = 15;
                R(5) = 0;
                R(6) = 10;
                R(7) = 15;
                BL(0x8018304Cu, GXSetTevColorIn_801C82F0);
                R(3) = R(22);
                R(4) = 7;
                R(5) = 0;
                R(6) = 5;
                R(7) = 7;
                BL(0x80183064u, GXSetTevAlphaIn_801C8330);
                NV_R(28, R(28) + 1);
            }
        } else {
            R(3) = 0;
            R(4) = 255;
            R(5) = 255;
            R(6) = 4;
            BL(0x80182D34u, GXSetTevOrder_801C8790);
            R(3) = 0;
            R(4) = 15;
            R(5) = 4;
            R(6) = 10;
            R(7) = 15;
            BL(0x80182D4Cu, GXSetTevColorIn_801C82F0);
            R(3) = 0;
            R(4) = 7;
            R(5) = 2;
            R(6) = 5;
            R(7) = 7;
            BL(0x80182D64u, GXSetTevAlphaIn_801C8330);
            NV_R(29, 1);
            NV_R(28, 1);
        }
        NV_R(22, R(28) & 0xFFu);
        NV_R(23, 0);
        for (;;) {
            R(0) = R(23) & 0xFFu;
            cr_cmp_u(ctx, 0, R(0), R(22));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            NV_R(24, R(23) & 0xFFu);
            R(4) = 0;
            R(3) = R(24);
            R(5) = 0;
            R(6) = 0;
            R(7) = 1;
            R(8) = 0;
            BL(0x80183094u, GXSetTevColorOp_801C8370);
            R(3) = R(24);
            R(4) = 0;
            R(5) = 0;
            R(6) = 0;
            R(7) = 1;
            R(8) = 0;
            BL(0x801830B0u, GXSetTevAlphaOp_801C83D0);
            R(3) = R(24);
            BL(0x801830B8u, GXSetTevDirect_801C8130);
            R(3) = R(24);
            R(4) = 0;
            R(5) = 0;
            BL(0x801830C8u, GXSetTevSwapMode_801C8600);
            NV_R(23, R(23) + 1);
        }
        R(3) = R(22);
        BL(0x801830E0u, GXSetNumTevStages_801C88F0);
    } else {
        BL(0x80182B50u, GXSetNumTevStages_801C88F0);
        R(9) = gm_u32(R(26) + 76);
        NV_R(29, R(1) + 44);
        R(10) = gm_u32(R(26) + 88);
        NV_R(28, 0);
        R(3) = rotl32(R(9), 14) & 0x3u;
        R(0) = rotl32(R(9), 8) & 0xFu;
        R(0) = R(3) + R(0);
        R(5) = rotl32(R(9), 26) & 0x4u;
        R(8) = (int32_t)R(0) * 20;
        R(3) = rotl32(R(9), 27) & 0x4u;
        R(0) = rotl32(R(9), 20) & 0x4u;
        R(7) = rotl32(R(9), 9) & 0x1E0u;
        R(6) = rotl32(R(9), 14) & 0x3Cu;
        R(0) = R(3) + R(0);
        R(4) = rotl32(R(9), 28) & 0x4u;
        R(5) = R(8) + R(5);
        R(0) = R(4) + R(0);
        R(3) = rotl32(R(9), 29) & 0x4u;
        R(6) = R(7) + R(6);
        R(4) = rotl32(R(9), 19) & 0x1Cu;
        R(3) = R(3) + R(0);
        NV_R(31, 1);
        R(0) = R(6) + R(5);
        R(3) = R(4) + R(3);
        R(0) = R(10) + R(0);
        NV_R(25, R(3) + R(0));
        for (;;) {
            R(0) = gm_u32(R(26) + 80);
            R(0) = rotl32(R(0), 23) & 0x1Fu;
            cr_cmp_u(ctx, 0, R(28), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(0) = gm_u8(R(25) + 3);
            R(3) = R(28);
            R(5) = gm_u8(R(25) + 2);
            R(4) = gm_u8(R(25) + 0);
            R(5) = (rotl32(R(0), 8) & 0x100u) | (R(5) & ~0x100u);
            R(6) = gm_u8(R(25) + 1);
            BL(0x80182BD8u, GXSetTevOrder_801C8790);
            R(0) = gm_u8(R(25) + 3);
            R(3) = R(28);
            R(4) = rotl32(R(0), 31) & 0x3u;
            R(5) = rotl32(R(0), 29) & 0x3u;
            BL(0x80182BECu, GXSetTevSwapMode_801C8600);
            R(0) = gm_u8(R(25) + 5);
            R(3) = R(28);
            R(5) = gm_u8(R(25) + 4);
            R(6) = R(0) & 0xFu;
            R(7) = rotl32(R(0), 28) & 0xFu;
            R(4) = R(5) & 0xFu;
            R(5) = rotl32(R(5), 28) & 0xFu;
            BL(0x80182C0Cu, GXSetTevColorIn_801C82F0);
            R(6) = gm_u8(R(25) + 6);
            R(3) = R(28);
            R(0) = gm_u8(R(25) + 7);
            R(4) = R(6) & 0xFu;
            R(5) = rotl32(R(6), 28) & 0x3u;
            R(6) = rotl32(R(6), 26) & 0x3u;
            R(7) = R(0) & 0x1u;
            R(8) = rotl32(R(0), 31) & 0x3u;
            BL(0x80182C30u, GXSetTevColorOp_801C8370);
            R(0) = gm_u8(R(25) + 7);
            R(3) = R(28);
            R(4) = rotl32(R(0), 29) & 0x1Fu;
            BL(0x80182C40u, GXSetTevKColorSel_801C8560);
            R(0) = gm_u8(R(25) + 9);
            R(3) = R(28);
            R(5) = gm_u8(R(25) + 8);
            R(6) = R(0) & 0xFu;
            R(7) = rotl32(R(0), 28) & 0xFu;
            R(4) = R(5) & 0xFu;
            R(5) = rotl32(R(5), 28) & 0xFu;
            BL(0x80182C60u, GXSetTevAlphaIn_801C8330);
            R(6) = gm_u8(R(25) + 10);
            R(3) = R(28);
            R(0) = gm_u8(R(25) + 11);
            R(4) = R(6) & 0xFu;
            R(5) = rotl32(R(6), 28) & 0x3u;
            R(6) = rotl32(R(6), 26) & 0x3u;
            R(7) = R(0) & 0x1u;
            R(8) = rotl32(R(0), 31) & 0x3u;
            BL(0x80182C84u, GXSetTevAlphaOp_801C83D0);
            R(0) = gm_u8(R(25) + 11);
            R(3) = R(28);
            R(4) = rotl32(R(0), 29) & 0x1Fu;
            BL(0x80182C94u, GXSetTevKAlphaSel_801C85B0);
            R(10) = gm_u8(R(25) + 15);
            R(3) = R(28);
            R(6) = gm_u8(R(25) + 13);
            R(9) = gm_u8(R(25) + 14);
            R(4) = rotl32(R(10), 29) & 0x1u;
            NV_R(24, rotl32(R(6), 29) & 0xFu);
            R(0) = rotl32(R(10), 28) & 0x3u;
            gm_set_u32(R(1) + 8, R(4));
            R(5) = R(10) & 0x3u;
            R(8) = R(9) & 0x7u;
            R(7) = R(24);
            gm_set_u32(R(1) + 12, R(0));
            R(6) = R(6) & 0x7u;
            R(9) = rotl32(R(9), 29) & 0x7u;
            R(10) = rotl32(R(10), 30) & 0x1u;
            R(4) = gm_u8(R(25) + 12);
            BL(0x80182CD8u, GXSetTevIndirect_801C7D90);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 1);
            if (!CR_BIT(ctx, 0)) {
                cr_cmp_s(ctx, 0, (int32_t)R(24), 3);
                if (!CR_BIT(ctx, 1)) {
                    R(3) = R(29) + R(24);
                    NV_R(27, 1);
                    gm_set_u8(R(3) - 1, R(31));
                }
            }
            NV_R(25, R(25) + 16);
            NV_R(28, R(28) + 1);
        }
        NV_R(29, 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (!CR_BIT(ctx, 2)) {
        R(9) = gm_u32(R(26) + 76);
        R(3) = 0x802F0000u;
        LFS(30, F_0_711111);
        NV_R(31, R(1) + 44);
        R(0) = rotl32(R(9), 8) & 0xFu;
        R(8) = rotl32(R(9), 28) & 0x4u;
        R(5) = (int32_t)R(0) * 20;
        R(4) = rotl32(R(9), 26) & 0x4u;
        R(7) = rotl32(R(9), 20) & 0x4u;
        R(11) = gm_u32(R(26) + 88);
        R(6) = rotl32(R(9), 27) & 0x4u;
        R(3) = rotl32(R(9), 14) & 0x3Cu;
        R(0) = rotl32(R(9), 9) & 0x1E0u;
        R(10) = rotl32(R(9), 19) & 0x1Cu;
        R(3) = R(3) + R(0);
        R(9) = rotl32(R(9), 29) & 0x4u;
        R(0) = R(10) + R(9);
        R(6) = R(7) + R(6);
        R(4) = R(8) + R(4);
        R(3) = R(5) + R(3);
        R(4) = R(6) + R(4);
        R(0) = R(11) + R(0);
        R(3) = R(4) + R(3);
        NV_R(27, 0);
        NV_R(24, R(3) + R(0));
        for (;;) {
            R(0) = gm_u32(R(26) + 80);
            R(0) = rotl32(R(0), 14) & 0x3u;
            cr_cmp_u(ctx, 0, R(27), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(0) = gm_u8(R(31) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(24) + 8);
                FS(1, F(30) * F(0));
                BL(0x80183168u, hle_fn_80188630);
                LFS(0, R(24) + 8);
                FMR(31, 1);
                FS(1, F(30) * F(0));
                BL(0x80183178u, hle_fn_801885B0);
                LFS(0, R(24) + 12);
                ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
                R(3) = R(27) + 1;
                R(4) = R(1) + 104;
                FS(0, F(31) * F(0));
                STFS(R(1) + 104, 0);
                LFS(0, R(24) + 16);
                FS(0, F(2) * F(0));
                STFS(R(1) + 108, 0);
                LFS(0, R(24) + 0);
                STFS(R(1) + 112, 0);
                LFS(0, R(24) + 12);
                FS(0, F(1) * F(0));
                STFS(R(1) + 116, 0);
                LFS(0, R(24) + 16);
                FS(0, F(31) * F(0));
                STFS(R(1) + 120, 0);
                LFS(0, R(24) + 4);
                STFS(R(1) + 124, 0);
                BL(0x801831C8u, hle_fn_80180560);
            }
            NV_R(31, R(31) + 1);
            NV_R(24, R(24) + 20);
            NV_R(27, R(27) + 1);
        }
    }
    R(0) = gm_u32(R(26) + 80);
    R(3) = rotl32(R(0), 17) & 0x7u;
    BL(0x801831F0u, GXSetNumIndStages_801C8110);
    R(0) = gm_u32(R(26) + 80);
    R(0) = rotl32(R(0), 17) & 0x7u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(9) = gm_u32(R(26) + 76);
        NV_R(27, 0);
        R(10) = gm_u32(R(26) + 88);
        R(0) = rotl32(R(9), 8) & 0xFu;
        R(8) = rotl32(R(9), 28) & 0x4u;
        R(4) = (int32_t)R(0) * 20;
        R(6) = rotl32(R(9), 26) & 0x4u;
        R(7) = rotl32(R(9), 20) & 0x4u;
        R(5) = rotl32(R(9), 27) & 0x4u;
        R(3) = rotl32(R(9), 14) & 0x3Cu;
        R(0) = rotl32(R(9), 9) & 0x1E0u;
        R(0) = R(3) + R(0);
        R(5) = R(7) + R(5);
        R(3) = R(8) + R(6);
        R(6) = rotl32(R(9), 29) & 0x4u;
        R(3) = R(5) + R(3);
        R(0) = R(4) + R(0);
        R(3) = R(6) + R(3);
        R(0) = R(10) + R(0);
        NV_R(24, R(3) + R(0));
        for (;;) {
            R(0) = gm_u32(R(26) + 80);
            R(0) = rotl32(R(0), 17) & 0x7u;
            cr_cmp_u(ctx, 0, R(27), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(4) = gm_u8(R(24) + 0);
            R(3) = R(27);
            R(5) = gm_u8(R(24) + 1);
            BL(0x80183260u, fn_801C8040);
            R(4) = gm_u8(R(24) + 2);
            R(3) = R(27);
            R(5) = gm_u8(R(24) + 3);
            BL(0x80183270u, fn_801C7F40);
            NV_R(24, R(24) + 4);
            NV_R(27, R(27) + 1);
        }
    }
    R(7) = gm_u32(R(26) + 76);
    R(0) = rotl32(R(7), 26) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 7;
        R(4) = 0;
        R(5) = 0;
        R(6) = 7;
        R(7) = 0;
        BL(0x80183304u, GXSetAlphaCompare_801C86C0);
    } else {
        R(5) = rotl32(R(7), 20) & 0x4u;
        R(0) = rotl32(R(7), 27) & 0x4u;
        R(0) = R(5) + R(0);
        R(4) = rotl32(R(7), 26) & 0x4u;
        R(3) = rotl32(R(7), 8) & 0xFu;
        R(6) = rotl32(R(7), 14) & 0x3Cu;
        R(0) = R(4) + R(0);
        R(5) = rotl32(R(7), 9) & 0x1E0u;
        R(4) = (int32_t)R(3) * 20;
        R(7) = gm_u32(R(26) + 88);
        R(3) = R(6) + R(5);
        R(0) = R(7) + R(0);
        R(3) = R(4) + R(3);
        R(6) = R(3) + R(0);
        R(0) = gm_u8(R(3) + R(0));
        R(4) = gm_u8(R(6) + 2);
        R(5) = gm_u8(R(6) + 1);
        R(3) = R(0) & 0xFu;
        R(7) = gm_u8(R(6) + 3);
        R(6) = rotl32(R(0), 28) & 0xFu;
        BL(0x801832E8u, GXSetAlphaCompare_801C86C0);
    }
    R(3) = gm_u32(R(26) + 76);
    R(0) = rotl32(R(3), 27) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        R(4) = 4;
        R(5) = 5;
        R(6) = 15;
        BL(0x8018337Cu, GXSetBlendMode_801C8DC0);
    } else {
        R(4) = rotl32(R(3), 8) & 0xFu;
        R(8) = rotl32(R(3), 28) & 0x4u;
        R(0) = rotl32(R(3), 26) & 0x4u;
        R(7) = rotl32(R(3), 20) & 0x4u;
        R(6) = rotl32(R(3), 27) & 0x4u;
        R(5) = rotl32(R(3), 14) & 0x3Cu;
        R(3) = rotl32(R(3), 9) & 0x1E0u;
        R(0) = R(8) + R(0);
        R(6) = R(7) + R(6);
        R(7) = gm_u32(R(26) + 88);
        R(0) = R(6) + R(0);
        R(3) = R(5) + R(3);
        R(4) = (int32_t)R(4) * 20;
        R(0) = R(7) + R(0);
        R(3) = R(4) + R(3);
        R(6) = R(3) + R(0);
        R(3) = gm_u8(R(3) + R(0));
        R(4) = gm_u8(R(6) + 1);
        R(5) = gm_u8(R(6) + 2);
        R(6) = gm_u8(R(6) + 3);
        BL(0x80183364u, GXSetBlendMode_801C8DC0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(3) = 0;
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) R(3) = 1;
    }
    R(11) = R(1) + 256;
}

/* 0x801833C0 fn_801833C0 (by use) - Material::BindAnimation: the animation's own Bind(this)
   called by: the table at 8032B2D8 */
static void material_bind_animation(GM_CTX) {
    R(12) = gm_u32(R(4) + 0);
    R(0) = R(3);
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 20);
    R(4) = R(0);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x801833E0 fn_801833E0 (by use) - Material::UnbindAnimation(animation, or 0 for all)
   called by: the table at 8032B2DC */
static void material_unbind_animation(GM_CTX) {
    I2_FN(0x801833E0u);
    NV_R(31, gm_u32(R(3) + 28));
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(30, R(3) + 28);
    NV_R(29, 0);
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        NV_R(28, R(31));
        NV_R(31, gm_u32(R(31) + 0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(28) + 8);
            cr_cmp_u(ctx, 0, R(0), R(27));
            if (!CR_BIT(ctx, 2)) continue;
        }
        gm_set_u32(R(1) + 8, R(28));
        R(3) = R(26) + 24;
        R(4) = R(1) + 8;
        BL(0x80183438u, hle_fn_8018A540);
        gm_set_u32(R(28) + 8, R(29));
        gm_set_u16(R(28) + 12, R(29));
    }
}

/* 0x80183460 fn_80183460 (by use) - Material::UnbindAllAnimation
   called by: the table at 8032B2E0 */
static void material_unbind_all_animation(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80183480 fn_80183480 (by use) - Material::Animate: every enabled link's animation
   called by: the table at 8032B2E4 */
static void material_animate(GM_CTX) {
    I2_FN(0x80183480u);
    NV_R(30, R(3) + 28);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 28));
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        R(0) = gm_u8(R(31) + 14);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 8);
            R(5) = R(29);
            R(4) = gm_u16(R(31) + 12);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x801834D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(31, gm_u32(R(31) + 0));
    }
}

/* 0x80183500 fn_80183500 (by use) - Material::AddAnimationLink
   called by: fn_8017D920, fn_8017DA20 */
static void material_add_animation_link(GM_CTX) {
    I2_FN(0x80183500u);
    R(5) = R(4);
    R(0) = R(3) + 28;
    R(3) = R(3) + 24;
    R(4) = R(1) + 8;
    gm_set_u32(R(1) + 8, R(0));
    BL(0x80183524u, hle_fn_8018A590);
}

/* 0x80183540 fn_80183540 (by use) - Material::FindAnimationLink
   called by: the table at 8032B2E8 */
static void material_find_animation_link(GM_CTX) {
    R(3) = R(3) + 24;
    fn_8017DFA0(ctx, base);
}

/* 0x80183550 fn_80183550 (by use) - Material::SetAnimationEnable
   called by: the table at 8032B2EC */
static void material_set_animation_enable(GM_CTX) {
    I2_FN(0x80183550u);
    NV_R(31, R(5));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80183574u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = cntlzw(R(31));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u8(R(3) + 14, R(0));
    }
}


/* ================================================================== nw4hbm::lyt: Pane */

/* 0x801835A0 fn_801835A0 (by use) - detail::GetTextureSize(material, index): width and height, 0 without the texture
   called by: picture_append_obj, window_draw_frame, window_draw_frame4, window_draw_frame8, window_frame_size */
static void get_texture_size(GM_CTX) {
    I2_FN(0x801835A0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) + 80);
    R(0) = rotl32(R(0), 4) & 0xFu;
    cr_cmp_u(ctx, 0, R(5), R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = rotl32(R(5), 5) & 0x1FE0u;
        R(6) = gm_u32(R(4) + 88);
        { uint32_t ea_ = R(6) + R(0); R(5) = ld32(base, ea_); R(6) = ea_; }
        R(3) = R(1) + 8;
        R(4) = 0;
        R(0) = gm_u32(R(6) + 4);
        gm_set_u32(R(1) + 12, R(0));
        gm_set_u32(R(1) + 8, R(5));
        R(5) = gm_u32(R(6) + 8);
        R(0) = gm_u32(R(6) + 12);
        gm_set_u32(R(1) + 20, R(0));
        gm_set_u32(R(1) + 16, R(5));
        R(5) = gm_u32(R(6) + 16);
        R(0) = gm_u32(R(6) + 20);
        gm_set_u32(R(1) + 28, R(0));
        gm_set_u32(R(1) + 24, R(5));
        R(5) = gm_u32(R(6) + 24);
        R(0) = gm_u32(R(6) + 28);
        gm_set_u32(R(1) + 36, R(0));
        gm_set_u32(R(1) + 32, R(5));
        BL(0x8018363Cu, fn_801C7160);
        R(3) = R(1) + 8;
        BL(0x80183644u, fn_801C7200);
        R(0) = R(3) & 0xFFFFu;
        NV_R(30, 0x43300000u);
        NV_R(29, 0x802F0000u);
        gm_set_u32(R(1) + 44, R(0));
        { uint32_t ea_ = (uint32_t)(D_U2F); ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(1) + 8;
        gm_set_u32(R(1) + 40, R(30));
        { uint32_t ea_ = (uint32_t)(R(1) + 40); ctx->f[0].u = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x8018366Cu, GXGetTexObjHeight_801C71E0);
        R(0) = R(3) & 0xFFFFu;
        gm_set_u32(R(1) + 52, R(0));
        { uint32_t ea_ = (uint32_t)(D_U2F); ctx->f[1].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 48, R(30));
        { uint32_t ea_ = (uint32_t)(R(1) + 48); ctx->f[0].u = ld64(base, ea_); }
        STFS(R(31) + 4, 31);
        FS(0, F(0) - F(1));
        STFS(R(31) + 0, 0);
    } else {
        R(4) = 0x802F0000u;
        LFS(0, F_0_5E68);
        STFS(R(3) + 0, 0);
        STFS(R(3) + 4, 0);
    }
}

/* 0x801836B0 fn_801836B0 (by use) - Pane's constructor from the layout file's block
   called by: fn_8017E380, layout_build_pane, picture_ctor, textbox_ctor, window_ctor */
static void pane_ctor(GM_CTX) {
    I2_FN(0x801836B0u);
    R(5) = 0x802F0000u;
    R(0) = 0;
    LFS(0, PANE_CONSTS);
    R(7) = R(3) + 20;
    R(8) = R(3) + 32;
    R(6) = VT_PANE;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = 16;
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 0, R(6));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(7));
    gm_set_u32(R(3) + 24, R(7));
    gm_set_u32(R(3) + 28, R(0));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(8));
    STFS(R(3) + 76, 0);
    STFS(R(3) + 80, 0);
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 40, R(0));
    gm_set_u8(R(3) + 208, R(0));
    R(0) = gm_u8(R(4) + 9);
    R(4) = R(4) + 12;
    gm_set_u8(R(3) + 204, R(0));
    R(3) = R(3) + 180;
    BL(0x80183738u, strncpy_802E19F8);
    R(3) = R(30) + 196;
    R(4) = R(31) + 28;
    R(5) = 8;
    BL(0x80183748u, strncpy_802E19F8);
    LFS(0, R(31) + 36);
    R(3) = R(30);
    STFS(R(30) + 44, 0);
    LFS(0, R(31) + 40);
    STFS(R(30) + 48, 0);
    LFS(0, R(31) + 44);
    STFS(R(30) + 52, 0);
    LFS(0, R(31) + 48);
    STFS(R(30) + 56, 0);
    LFS(0, R(31) + 52);
    STFS(R(30) + 60, 0);
    LFS(0, R(31) + 56);
    STFS(R(30) + 64, 0);
    LFS(0, R(31) + 60);
    STFS(R(30) + 68, 0);
    LFS(0, R(31) + 64);
    STFS(R(30) + 72, 0);
    LFS(0, R(31) + 68);
    STFS(R(30) + 76, 0);
    LFS(0, R(31) + 72);
    STFS(R(30) + 80, 0);
    R(0) = gm_u8(R(31) + 10);
    gm_set_u8(R(30) + 205, R(0));
    gm_set_u8(R(30) + 206, R(0));
    R(0) = gm_u8(R(31) + 8);
    gm_set_u8(R(30) + 207, R(0));
}

/* 0x801837D0 fn_801837D0 (by use) - Pane's destructor: the children the layout made, the animations, the material
   called by: the table at 8032B318, fn_8017E3C0, picture_dtor, textbox_dtor, window_dtor */
static void pane_dtor(GM_CTX) {
    I2_FN(0x801837D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    NV_R(27, R(4));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(3) + 20));
        R(4) = VT_PANE;
        gm_set_u32(R(3) + 0, R(4));
        NV_R(30, R(3) + 20);
        NV_R(29, 0x80380000u);
        for (;;) {
            cr_cmp_u(ctx, 0, R(31), R(30));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            NV_R(28, R(31));
            NV_R(31, gm_u32(R(31) + 0));
            R(3) = R(26) + 16;
            R(4) = R(1) + 8;
            gm_set_u32(R(1) + 8, R(28));
            BL(0x80183828u, hle_fn_8018A540);
            R(0) = gm_u8(R(28) + 204);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) continue;
            NV_R(28, R(28) - 4);
            R(4) = 0xFFFFFFFFu;
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80183850u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            R(4) = R(28);
            BL(0x8018385Cu, fn_801D5550);
        }
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 80);
        ctx->ctr = R(12);
        { ctx->lr = 0x8018387Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(26) + 40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 84);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 0);
                R(4) = 0xFFFFFFFFu;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x801838A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 0x80380000u;
                R(4) = gm_u32(R(26) + 40);
                R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                BL(0x801838B8u, fn_801D5550);
            }
        }
        { uint32_t a_ = R(26); R(3) = a_ + 0x1Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x801838C8u, hle_fn_8018A4B0);
        }
        { uint32_t a_ = R(26); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x801838D8u, hle_fn_8018A4B0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(26);
            BL(0x801838E8u, hle___dl__FPv);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(26);
}

/* 0x80183910 fn_80183910 (by use) - Pane::AppendChild
   called by: fn_8017FAB0 */
static void pane_append_child(GM_CTX) {
    I2_FN(0x80183910u);
    R(0) = R(3) + 20;
    NV_R(31, R(4));
    R(4) = R(1) + 8;
    NV_R(30, R(3));
    R(3) = R(3) + 16;
    R(5) = R(31) + 4;
    gm_set_u32(R(1) + 8, R(0));
    BL(0x80183944u, hle_fn_8018A590);
    gm_set_u32(R(31) + 12, R(30));
}

/* 0x80183960 fn_80183960 (by use) - Pane::GetPaneRect(draw info)
   called by: fn_80172910 */
static void pane_get_rect(GM_CTX) {
    I2_FN(0x80183960u);
    NV_R(31, 0x802F0000u);
    LFS(0, PANE_CONSTS);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 0);
    R(3) = R(29);
    BL(0x801839A8u, hle_fn_801845A0);
    gm_set_u32(R(1) + 16, R(3));
    LFS(1, R(30) + 64);
    gm_set_u32(R(1) + 20, R(4));
    LFS(4, R(1) + 16);
    LFS(3, R(1) + 20);
    STFS(R(28) + 0, 4);
    LFS(0, R(30) + 56);
    STFS(R(28) + 4, 3);
    FS(1, F(1) - F(0));
    LFS(0, PANE_CONSTS);
    LFS(2, R(29) + 76);
    gm_set_u32(R(1) + 12, R(4));
    FS(2, F(4) + F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    gm_set_u32(R(1) + 8, R(3));
    STFS(R(28) + 8, 2);
    LFS(0, R(29) + 80);
    FS(0, F(3) + F(0));
    STFS(R(28) + 12, 0);
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        ctx->f[1].u = ctx->f[3].u ^ 0x8000000000000000ull;
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(28) + 4, 1);
        STFS(R(28) + 12, 0);
    }
}

/* 0x80183A30 fn_80183A30 (by use) - Pane::GetVtxColor: white
   called by: the table at 8032B11C, the table at 8032B334 */
static void pane_get_vtx_color(GM_CTX) {
    R(0) = 0xFFFFFFFFu;
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80183A40 fn_80183A40 (by use) - Pane::SetVtxColor: nothing
   called by: the table at 8032B120, the table at 8032B338 */
static void pane_set_vtx_color(GM_CTX) {

}

/* 0x80183A50 fn_80183A50 (by use) - Pane::GetColorElement: 16 the alpha, else the corner's
   called by: the table at 8032B124, the table at 8032B33C, the table at 8032B3A4, the table at 8032B460, the table at 8032B548 */
static void pane_get_color_element(GM_CTX) {
    cr_cmp_u(ctx, 0, R(4), 0x10u);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        R(3) = gm_u8(R(3) + 205);
    }
}

/* 0x80183A80 fn_80183A80 (by use) - Pane::SetColorElement
   called by: the table at 8032B128, the table at 8032B340, the table at 8032B3A8, the table at 8032B464, the table at 8032B54C */
static void pane_set_color_element(GM_CTX) {
    cr_cmp_u(ctx, 0, R(4), 0x10u);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 56);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        gm_set_u8(R(3) + 205, R(5));
    }
}

/* 0x80183AB0 fn_80183AB0 (by use) - Pane::GetVtxColorElement: 255
   called by: the table at 8032B12C, the table at 8032B344 */
static void pane_get_vtx_color_element(GM_CTX) {
    R(3) = 255;
}

/* 0x80183AC0 fn_80183AC0 (by use) - Pane::SetVtxColorElement: nothing
   called by: the table at 8032B130, the table at 8032B348 */
static void pane_set_vtx_color_element(GM_CTX) {

}

/* 0x80183AD0 fn_80183AD0 (by use) - Pane::FindPaneByName(name, children too)
   called by: the table at 8032B134, the table at 8032B34C, the table at 8032B3B4, the table at 8032B470, the table at 8032B558 */
static void pane_find_pane(GM_CTX) {
    I2_FN(0x80183AD0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(3) + 180;
    BL(0x80183B00u, fn_8017E500);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, gm_u32(R(28) + 20));
            NV_R(30, R(28) + 20);
            for (;;) {
                cr_cmp_u(ctx, 0, R(31), R(30));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
                GM_LOOP();
                R(12) = gm_u32(R(31) - 4);
                R(3) = R(31) - 4;
                R(4) = R(29);
                R(5) = 1;
                R(12) = gm_u32(R(12) + 60);
                ctx->ctr = R(12);
                { ctx->lr = 0x80183B40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) return;
                NV_R(31, gm_u32(R(31) + 0));
            }
        }
        R(3) = 0;
    } else {
        R(3) = R(28);
    }
}

/* 0x80183B80 fn_80183B80 (by use) - Pane::FindMaterialByName(name, children too)
   called by: the table at 8032B138, the table at 8032B350, the table at 8032B3B8, the table at 8032B474 */
static void pane_find_material(GM_CTX) {
    I2_FN(0x80183B80u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(6) = gm_u32(R(3) + 40);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(6) + 4;
        BL(0x80183BBCu, fn_8017E530);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(28) + 40);
            return;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(28) + 20));
        NV_R(30, R(28) + 20);
        for (;;) {
            cr_cmp_u(ctx, 0, R(31), R(30));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
            GM_LOOP();
            R(12) = gm_u32(R(31) - 4);
            R(3) = R(31) - 4;
            R(4) = R(29);
            R(5) = 1;
            R(12) = gm_u32(R(12) + 64);
            ctx->ctr = R(12);
            { ctx->lr = 0x80183BFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) return;
            NV_R(31, gm_u32(R(31) + 0));
        }
    }
    R(3) = 0;
}

/* 0x80183C40 fn_80183C40 (by use) - Pane::CalculateMtx: the local and the global matrix, the alpha on the screen; then the children
   called by: the table at 8032B108, the table at 8032B320, the table at 8032B388, the table at 8032B444, the table at 8032B52C */
static void pane_calculate_mtx(GM_CTX) {
    I2_FN(0x80183C40u);
    R(6) = gm_u8(R(3) + 207);
    NV_R(29, R(3));
    NV_R(30, R(4));
    R(0) = R(6) & 0x1u;
    CR0(ctx, R(0));
    NV_R(31, PANE_CONSTS);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 80);
        R(0) = rotl32(R(0), 28) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 208;
            return;
        }
    }
    R(0) = gm_u8(R(4) + 80);
    R(5) = gm_u32(R(3) + 68);
    R(0) = rotl32(R(0), 27) & 0x1u;
    CR0(ctx, R(0));
    R(0) = gm_u32(R(3) + 72);
    gm_set_u32(R(1) + 8, R(5));
    gm_set_u32(R(1) + 12, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(6) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(3, R(1) + 8);
            LFS(2, R(4) + 68);
            LFS(1, R(1) + 12);
            LFS(0, R(4) + 72);
            FS(2, F(3) * F(2));
            FS(0, F(1) * F(0));
            STFS(R(1) + 8, 2);
            STFS(R(1) + 12, 0);
        }
    }
    LFS(1, R(1) + 8);
    R(3) = R(1) + 64;
    LFS(2, R(1) + 12);
    LFS(3, PANE_CONSTS_4);
    BL(0x80183CDCu, PSMTXScale_801C0C60);
    LFS(1, PANE_CONSTS_8);
    R(3) = R(1) + 16;
    LFS(0, R(29) + 56);
    R(4) = 120;
    FS(1, F(1) * F(0));
    BL(0x80183CF4u, PSMTXRotRad_801C0970);
    R(3) = R(1) + 16;
    R(4) = R(1) + 64;
    R(5) = R(1) + 112;
    BL(0x80183D04u, hle_PSMTXConcat);
    LFS(1, PANE_CONSTS_8);
    R(3) = R(1) + 16;
    LFS(0, R(29) + 60);
    R(4) = 121;
    FS(1, F(1) * F(0));
    BL(0x80183D1Cu, PSMTXRotRad_801C0970);
    R(3) = R(1) + 16;
    R(4) = R(1) + 112;
    R(5) = R(1) + 64;
    BL(0x80183D2Cu, hle_PSMTXConcat);
    LFS(1, PANE_CONSTS_8);
    R(3) = R(1) + 16;
    LFS(0, R(29) + 64);
    R(4) = 122;
    FS(1, F(1) * F(0));
    BL(0x80183D44u, PSMTXRotRad_801C0970);
    R(3) = R(1) + 16;
    R(4) = R(1) + 64;
    R(5) = R(1) + 112;
    BL(0x80183D54u, hle_PSMTXConcat);
    LFS(1, R(29) + 44);
    R(3) = R(1) + 112;
    LFS(2, R(29) + 48);
    R(4) = R(29) + 84;
    LFS(3, R(29) + 52);
    BL(0x80183D6Cu, PSMTXTransApply_801C0C10);
    R(3) = gm_u32(R(29) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 80);
        R(0) = rotl32(R(0), 25) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30) + 4;
            R(4) = R(29) + 84;
            R(5) = R(29) + 132;
            BL(0x80183E0Cu, hle_PSMTXConcat);
        } else {
            NV_R(27, gm_u32(R(29) + 84));
            R(12) = gm_u32(R(29) + 88);
            R(11) = gm_u32(R(29) + 92);
            R(10) = gm_u32(R(29) + 96);
            R(9) = gm_u32(R(29) + 100);
            R(8) = gm_u32(R(29) + 104);
            R(7) = gm_u32(R(29) + 108);
            R(6) = gm_u32(R(29) + 112);
            R(5) = gm_u32(R(29) + 116);
            R(4) = gm_u32(R(29) + 120);
            R(3) = gm_u32(R(29) + 124);
            R(0) = gm_u32(R(29) + 128);
            gm_set_u32(R(29) + 132, R(27));
            gm_set_u32(R(29) + 136, R(12));
            gm_set_u32(R(29) + 140, R(11));
            gm_set_u32(R(29) + 144, R(10));
            gm_set_u32(R(29) + 148, R(9));
            gm_set_u32(R(29) + 152, R(8));
            gm_set_u32(R(29) + 156, R(7));
            gm_set_u32(R(29) + 160, R(6));
            gm_set_u32(R(29) + 164, R(5));
            gm_set_u32(R(29) + 168, R(4));
            gm_set_u32(R(29) + 172, R(3));
            gm_set_u32(R(29) + 176, R(0));
        }
    } else {
        R(3) = R(3) + 132;
        R(4) = R(29) + 84;
        R(5) = R(29) + 132;
        BL(0x80183D88u, hle_PSMTXConcat);
    }
    R(0) = gm_u8(R(30) + 80);
    R(0) = rotl32(R(0), 26) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 205);
        gm_set_u8(R(29) + 206, R(0));
    } else {
        R(0) = gm_u32(R(29) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 205);
            gm_set_u8(R(29) + 206, R(0));
        } else {
            R(3) = gm_u8(R(29) + 205);
            R(0) = 0x43300000u;
            gm_set_u32(R(1) + 164, R(3));
            { uint32_t ea_ = (uint32_t)(PANE_CONSTS_10); ctx->f[1].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 160, R(0));
            LFS(2, R(30) + 76);
            { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[0].u = ld64(base, ea_); }
            FS(0, F(0) - F(1));
            FS(0, F(0) * F(2));
            ctx->f[0].u = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (uint32_t)(R(1) + 168); st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(R(1) + 172);
            gm_set_u8(R(29) + 206, R(0));
        }
    }
    R(0) = gm_u8(R(29) + 207);
    NV_R(28, 0);
    R(3) = gm_u8(R(30) + 80);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    LFS(31, R(30) + 76);
    R(3) = rotl32(R(3), 26) & 0x1u;
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    NV_R(27, rotl32(R(0), 1) & 0x1u);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 205);
        cr_cmp_u(ctx, 0, R(0), 0xFFu);
        if (!CR_BIT(ctx, 2)) NV_R(28, 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 205);
        R(3) = 0x43300000u;
        gm_set_u32(R(1) + 172, R(0));
        R(0) = gm_u8(R(30) + 80);
        gm_set_u32(R(1) + 168, R(3));
        { uint32_t ea_ = (uint32_t)(PANE_CONSTS_10); ctx->f[2].u = ld64(base, ea_); }
        R(0) = R(0) | 0x40u;
        { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[1].u = ld64(base, ea_); }
        LFS(0, PANE_CONSTS_C);
        FS(1, F(1) - F(2));
        gm_set_u8(R(30) + 80, R(0));
        FS(1, F(31) * F(1));
        FS(0, F(0) * F(1));
        STFS(R(30) + 76, 0);
    }
    { uint32_t ea_ = R(29) + 20; R(31) = ld32(base, ea_); R(29) = ea_; }
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(29));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(12) = gm_u32(R(31) - 4);
        R(3) = R(31) - 4;
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80183EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(R(31) + 0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 80);
        R(0) = (rotl32(R(27), 6) & 0x40u) | (R(0) & ~0x40u);
        STFS(R(30) + 76, 31);
        gm_set_u8(R(30) + 80, R(0));
    }
    R(11) = R(1) + 208;
}

/* 0x80183F40 fn_80183F40 (by use) - Pane::Draw: itself, then the children
   called by: the table at 8032B10C, the table at 8032B324, the table at 8032B38C, the table at 8032B448, the table at 8032B530 */
static void pane_draw(GM_CTX) {
    I2_FN(0x80183F40u);
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(0) = gm_u8(R(3) + 207);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80183F7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        { uint32_t ea_ = R(30) + 20; R(31) = ld32(base, ea_); R(30) = ea_; }
        for (;;) {
            cr_cmp_u(ctx, 0, R(31), R(30));
            if (CR_BIT(ctx, 2)) return;
            GM_LOOP();
            R(12) = gm_u32(R(31) - 4);
            R(3) = R(31) - 4;
            R(4) = R(29);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80183F9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, gm_u32(R(31) + 0));
        }
    }
}

/* 0x80183FD0 fn_80183FD0 (by use) - Pane::DrawSelf: only the debug outline
   called by: the table at 8032B328 */
static void pane_draw_self(GM_CTX) {
    I2_FN(0x80183FD0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 80);
        R(0) = rotl32(R(0), 29) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 96);
            ctx->ctr = R(12);
            { ctx->lr = 0x8018400Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = 0xFF0000u;
            R(3) = R(31);
            R(0) = R(4) + 255;
            gm_set_u32(R(1) + 8, R(0));
            BL(0x80184020u, hle_fn_801845A0);
            gm_set_u32(R(1) + 20, R(4));
            R(4) = R(31) + 76;
            R(5) = R(1) + 8;
            gm_set_u32(R(1) + 16, R(3));
            R(3) = R(1) + 16;
            BL(0x80184038u, fn_8017F0B0);
        }
    }
}

/* 0x80184050 fn_80184050 (by use) - Pane::Animate(option): itself, then the children
   called by: the table at 8032B114, the table at 8032B32C, the table at 8032B394, the table at 8032B450, the table at 8032B538 */
static void pane_animate(GM_CTX) {
    I2_FN(0x80184050u);
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80184080u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 207);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(29) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) return;
    }
    { uint32_t ea_ = R(30) + 20; R(31) = ld32(base, ea_); R(30) = ea_; }
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        R(12) = gm_u32(R(31) - 4);
        R(3) = R(31) - 4;
        R(4) = R(29);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x801840B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(R(31) + 0));
    }
}

/* 0x801840E0 fn_801840E0 (by use) - Pane::AnimateSelf(option): the links' animations, then the material's
   called by: the table at 8032B118, the table at 8032B330, the table at 8032B398, the table at 8032B454, window_animate_self */
static void pane_animate_self(GM_CTX) {
    I2_FN(0x801840E0u);
    NV_R(30, R(3) + 32);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(3) + 32));
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u8(R(31) + 14);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 8);
            R(5) = R(28);
            R(4) = gm_u16(R(31) + 12);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80184138u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(31, gm_u32(R(31) + 0));
    }
    R(0) = gm_u8(R(28) + 207);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(29) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) return;
    }
    R(3) = gm_u32(R(28) + 40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80184174u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x801841A0 fn_801841A0 (by use) - Pane::BindAnimation: the animation's own Bind(this)
   called by: the table at 8032B13C, the table at 8032B354, the table at 8032B3BC, the table at 8032B478, the table at 8032B560 */
static void pane_bind_animation(GM_CTX) {
    R(12) = gm_u32(R(4) + 0);
    R(0) = R(3);
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 16);
    R(4) = R(0);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x801841C0 fn_801841C0 (by use) - Pane::UnbindAnimation(animation, children too)
   called by: the table at 8032B140, the table at 8032B358, the table at 8032B3C0, the table at 8032B47C, the table at 8032B564 */
static void pane_unbind_animation(GM_CTX) {
    I2_FN(0x801841C0u);
    NV_R(30, R(3));
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x801841F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(30) + 20; R(31) = ld32(base, ea_); R(30) = ea_; }
        for (;;) {
            cr_cmp_u(ctx, 0, R(31), R(30));
            if (CR_BIT(ctx, 2)) return;
            GM_LOOP();
            R(12) = gm_u32(R(31) - 4);
            R(3) = R(31) - 4;
            R(4) = R(28);
            R(5) = R(29);
            R(12) = gm_u32(R(12) + 72);
            ctx->ctr = R(12);
            { ctx->lr = 0x80184224u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, gm_u32(R(31) + 0));
        }
    }
}

/* 0x80184250 fn_80184250 (by use) - Pane::UnbindAllAnimation(children too)
   called by: the table at 8032B144, the table at 8032B35C, the table at 8032B3C4, the table at 8032B480, the table at 8032B568 */
static void pane_unbind_all_animation(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(5) = R(4);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 72);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80184270 fn_80184270 (by use) - Pane::UnbindAnimationSelf
   called by: the table at 8032B148, the table at 8032B360, the table at 8032B3C8, the table at 8032B484, window_unbind_animation_self */
static void pane_unbind_animation_self(GM_CTX) {
    I2_FN(0x80184270u);
    R(0) = gm_u32(R(3) + 40);
    NV_R(26, R(3));
    NV_R(27, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x801842ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(R(26) + 32));
    NV_R(30, R(26) + 32);
    NV_R(29, 0);
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        NV_R(28, R(31));
        NV_R(31, gm_u32(R(31) + 0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(28) + 8);
            cr_cmp_u(ctx, 0, R(0), R(27));
            if (!CR_BIT(ctx, 2)) continue;
        }
        gm_set_u32(R(1) + 8, R(28));
        R(3) = R(26) + 28;
        R(4) = R(1) + 8;
        BL(0x801842E8u, hle_fn_8018A540);
        gm_set_u32(R(28) + 8, R(29));
        gm_set_u16(R(28) + 12, R(29));
    }
}

/* 0x80184310 fn_80184310 (by use) - Pane::AddAnimationLink
   called by: fn_8017D920 */
static void pane_add_animation_link(GM_CTX) {
    I2_FN(0x80184310u);
    R(5) = R(4);
    R(0) = R(3) + 32;
    R(3) = R(3) + 28;
    R(4) = R(1) + 8;
    gm_set_u32(R(1) + 8, R(0));
    BL(0x80184334u, hle_fn_8018A590);
}

/* 0x80184350 fn_80184350 (by use) - Pane::FindAnimationLink: the pane's, else the material's
   called by: the table at 8032B14C, the table at 8032B364, the table at 8032B3CC, the table at 8032B488, window_find_animation_link */
static void pane_find_animation_link(GM_CTX) {
    I2_FN(0x80184350u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 28;
    BL(0x80184374u, fn_8017DFA0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            { ctx->lr = 0x801843A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) return;
        }
        R(3) = 0;
    }
}

/* 0x801843D0 fn_801843D0 (by use) - Pane::SetAnimationEnable(animation, on, children too)
   called by: the table at 8032B150, the table at 8032B368, the table at 8032B3D0, the table at 8032B48C, window_set_animation_enable */
static void pane_set_animation_enable(GM_CTX) {
    I2_FN(0x801843D0u);
    NV_R(30, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    R(3) = R(3) + 28;
    BL(0x801843FCu, fn_8017DFA0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = cntlzw(R(28));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u8(R(3) + 14, R(0));
    }
    R(3) = gm_u32(R(30) + 40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(27);
        R(5) = R(28);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80184434u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(30) + 20; R(31) = ld32(base, ea_); R(30) = ea_; }
        for (;;) {
            cr_cmp_u(ctx, 0, R(31), R(30));
            if (CR_BIT(ctx, 2)) {
                R(11) = R(1) + 32;
                return;
            }
            GM_LOOP();
            R(12) = gm_u32(R(31) - 4);
            R(3) = R(31) - 4;
            R(4) = R(27);
            R(5) = R(28);
            R(12) = gm_u32(R(12) + 88);
            R(6) = R(29);
            ctx->ctr = R(12);
            { ctx->lr = 0x80184464u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, gm_u32(R(31) + 0));
        }
    }
    R(11) = R(1) + 32;
}

/* 0x80184490 fn_80184490 (by use) - Pane::LoadMtx: the pane's matrix (with the view's, if wanted) to the GX
   called by: the table at 8032B158, the table at 8032B370, the table at 8032B3D8, the table at 8032B494, the table at 8032B57C */
static void pane_load_mtx(GM_CTX) {
    I2_FN(0x80184490u);
    R(5) = R(3);
    NV_R(31, R(4));
    R(0) = gm_u8(R(4) + 80);
    R(0) = rotl32(R(0), 25) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(4) + 64);
        R(5) = 0x802F0000u;
        LFS(1, R(4) + 56);
        LFS(0, PANE_CONSTS);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(3) + 132;
        } else {
            R(3) = R(3) + 132;
            R(4) = R(1) + 8;
            BL(0x80184544u, hle_PSMTXCopy);
            LFS(2, R(1) + 12);
            R(3) = R(1) + 8;
            LFS(1, R(1) + 28);
            LFS(0, R(1) + 44);
            ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(R(1) + 12, 2);
            STFS(R(1) + 28, 1);
            STFS(R(1) + 44, 0);
        }
    } else {
        R(3) = R(4) + 4;
        R(4) = R(5) + 132;
        R(5) = R(1) + 8;
        BL(0x801844C4u, hle_PSMTXConcat);
        LFS(2, R(31) + 64);
        R(3) = 0x802F0000u;
        LFS(1, R(31) + 56);
        LFS(0, PANE_CONSTS);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(2, R(1) + 12);
            LFS(1, R(1) + 28);
            LFS(0, R(1) + 44);
            ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(R(1) + 12, 2);
            STFS(R(1) + 28, 1);
            STFS(R(1) + 44, 0);
        }
        R(3) = R(1) + 8;
    }
    R(4) = 0;
    BL(0x8018457Cu, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x80184584u, GXSetCurrentMtx_801C9A60);
}

/* 0x801845A0 fn_801845A0 (by use) - Pane::GetVtxPos: the upper left corner, from the base position (in r3 and r4)
   called by: fn_8017E420, pane_get_rect, pane_draw_self, picture_draw_self, textbox_draw_self, window_draw_self */
static void pane_get_vtx_pos(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP; i2_epi_t i2_epi_ __attribute__((cleanup(i2_epi_end))) = { ctx, ctx->lr };   /* (a late frame) */
    R(4) = 0x55550000u;
    R(6) = gm_u8(R(3) + 204);
    R(0) = R(4) + 21846;
    R(5) = 0x802F0000u;
    R(4) = ((int64_t)(int32_t)R(0) * (int32_t)R(6)) >> 32;
    LFS(0, PANE_CONSTS);
    STFS(R(1) + 8, 0);
    STFS(R(1) + 12, 0);
    R(0) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(4) + R(0);
    R(0) = (int32_t)R(0) * 3;
    R(0) = R(6) - R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 76);
        R(4) = 0x802F0000u;
        LFS(0, PANE_F_0_5);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        FS(0, F(1) * F(0));
        STFS(R(1) + 8, 0);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(3) + 76);
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(R(1) + 8, 0);
        } else {
            STFS(R(1) + 8, 0);
        }
    }
    R(4) = 0x55550000u;
    R(0) = R(4) + 21846;
    R(4) = ((int64_t)(int32_t)R(0) * (int32_t)R(6)) >> 32;
    R(0) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(4) + R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 80);
        R(3) = 0x802F0000u;
        LFS(0, PANE_F_0_5);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        FS(0, F(1) * F(0));
        STFS(R(1) + 12, 0);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(3) + 80);
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(R(1) + 12, 0);
        } else {
            R(3) = 0x802F0000u;
            LFS(0, PANE_CONSTS);
            STFS(R(1) + 12, 0);
        }
    }
    R(3) = gm_u32(R(1) + 8);
    R(4) = gm_u32(R(1) + 12);
}

/* 0x80184680 fn_80184680 (by use) - Pane::GetMaterial
   called by: the table at 8032B154, the table at 8032B36C, the table at 8032B3D4, the table at 8032B490, the table at 8032B578 */
static void pane_get_material(GM_CTX) {
    R(3) = gm_u32(R(3) + 40);
}

/* 0x80184690 fn_80184690 (by use) - the unit's static initializer: Pane's type record
   called by: the table at 802EDC08 */
static void pane_static_init(GM_CTX) {
    R(3) = 0x80380000u;
    R(0) = 0;
    gm_set_u32(LYT_PANE_RTTI, R(0));
}


/* ================================================================== nw4hbm::lyt: Picture */

/* 0x801846A0 fn_801846A0 (by use) - Picture's constructor from the layout file's block
   called by: layout_build_pane */
static void picture_ctor(GM_CTX) {
    I2_FN(0x801846A0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x801846CCu, hle_fn_801836B0);
    R(3) = VT_PICTURE;
    gm_set_u32(R(28) + 0, R(3));
    R(3) = R(28) + 212;
    R(4) = FN_80180770;
    R(5) = FN_8017E490;
    R(6) = 4;
    R(7) = 4;
    BL(0x801846F8u, __construct_array_802DC9A0);
    R(3) = R(28) + 228;
    BL(0x80184700u, fn_8017E5D0);
    R(0) = gm_u8(R(29) + 94);
    NV_R(31, 8);
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    if (!CR_BIT(ctx, 1)) NV_R(31, R(0));
    R(4) = R(31) & 0xFFu;
    CR0(ctx, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28) + 228;
        BL(0x80184724u, fn_8017E640);
    }
    R(0) = gm_u32(R(29) + 76);
    R(5) = R(31) & 0xFFu;
    CR0(ctx, R(5));
    gm_set_u32(R(28) + 212, R(0));
    R(0) = gm_u32(R(29) + 80);
    gm_set_u32(R(28) + 216, R(0));
    R(0) = gm_u32(R(29) + 84);
    gm_set_u32(R(28) + 220, R(0));
    R(0) = gm_u32(R(29) + 88);
    gm_set_u32(R(28) + 224, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 228);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28) + 228;
            R(4) = R(29) + 96;
            BL(0x80184764u, fn_8017E7D0);
        }
    }
    R(3) = 0x80380000u;
    R(4) = 92;
    R(3) = gm_u32(LYT_ALLOCATOR_PTR);
    BL(0x80184774u, MEMAllocFromAllocator_801D5540);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(29) + 92);
        R(5) = gm_u32(R(30) + 8);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        R(0) = gm_u32(R(4) + 12);
        R(4) = R(5) + R(0);
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(30);
            BL(0x801847A0u, hle_fn_80180780);
        }
        gm_set_u32(R(28) + 40, R(3));
    }
    R(3) = R(28);
}

/* 0x801847D0 fn_801847D0 (by use) - Picture's destructor
   called by: the table at 8032B380 */
static void picture_dtor(GM_CTX) {
    I2_FN(0x801847D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(3) + 40);
        R(4) = VT_PICTURE;
        gm_set_u32(R(3) + 0, R(4));
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(5) + 84);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(5) + 0);
                R(3) = R(5);
                R(4) = 0xFFFFFFFFu;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x80184830u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 0x80380000u;
                R(4) = gm_u32(R(30) + 40);
                R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                BL(0x80184840u, fn_801D5550);
                R(0) = 0;
                gm_set_u32(R(30) + 40, R(0));
            }
        }
        R(3) = R(30) + 228;
        BL(0x80184850u, fn_8017E5F0);
        R(3) = R(30) + 212;
        R(4) = FN_8017E490;
        R(5) = 4;
        R(6) = 4;
        BL(0x80184868u, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80184874u, hle_fn_801837D0);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80184884u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x801848A0 fn_801848A0 (by use) - Picture::Append(TPL)
   called by: the table at 8032B3DC */
static void picture_append_pal(GM_CTX) {
    I2_FN(0x801848A0u);
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(1) + 8;
    BL(0x801848C0u, fn_8017F250);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(4) = R(1) + 8;
    R(12) = gm_u32(R(12) + 104);
    ctx->ctr = R(12);
    { ctx->lr = 0x801848D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x801848F0 fn_801848F0 (by use) - Picture::Append(GXTexObj): one more texture on the material; the first gives the pane its size
   called by: the table at 8032B3E0 */
static void picture_append_obj(GM_CTX) {
    I2_FN(0x801848F0u);
    NV_R(31, R(3));
    NV_R(29, R(4));
    R(5) = gm_u32(R(3) + 40);
    R(0) = gm_u32(R(5) + 80);
    R(3) = gm_u32(R(5) + 76);
    NV_R(28, rotl32(R(0), 4) & 0xFu);
    R(0) = rotl32(R(3), 4) & 0xFu;
    cr_cmp_u(ctx, 0, R(28), R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = rotl32(R(3), 12) & 0xFu;
        cr_cmp_u(ctx, 0, R(28), R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = R(28) + 1;
            R(3) = R(5);
            R(4) = R(0) & 0xFFu;
            BL(0x80184950u, hle_fn_80182100);
            R(3) = gm_u32(R(31) + 40);
            R(4) = R(28);
            R(5) = R(29);
            BL(0x80184960u, hle_fn_80182380);
            R(3) = gm_u32(R(31) + 40);
            R(0) = gm_u32(R(3) + 80);
            R(4) = rotl32(R(0), 4) & 0xFu;
            BL(0x80184970u, hle_fn_80182190);
            NV_R(29, 0);
            NV_R(30, 1);
            R(4) = 4;
            R(0) = 60;
            gm_set_u8(R(1) + 11, R(29));
            R(3) = gm_u32(R(31) + 40);
            gm_set_u8(R(1) + 8, R(30));
            gm_set_u8(R(1) + 9, R(4));
            gm_set_u8(R(1) + 10, R(0));
            R(0) = gm_u32(R(1) + 8);
            gm_set_u32(R(1) + 12, R(0));
            BL(0x801849A0u, hle_fn_80182080);
            R(0) = rotl32(R(28), 2) & 0x3FCu;
            R(4) = gm_u8(R(1) + 12);
            R(5) = R(3) + R(0);
            R(0) = gm_u8(R(1) + 13);
            gm_set_u8(R(5) + 0, R(4));
            R(3) = R(31) + 228;
            R(4) = gm_u8(R(1) + 14);
            gm_set_u8(R(5) + 1, R(0));
            R(0) = gm_u8(R(1) + 15);
            gm_set_u8(R(5) + 2, R(4));
            gm_set_u8(R(5) + 3, R(0));
            R(4) = gm_u32(R(31) + 40);
            R(0) = gm_u32(R(4) + 80);
            R(4) = rotl32(R(0), 4) & 0xFu;
            BL(0x801849DCu, fn_8017E6D0);
            R(3) = 0x802F0000u;
            LFS(0, R(31) + 76);
            LFS(1, PANE_F_0);
            STFS(R(1) + 24, 1);
            cr_fcmp(ctx, 0, F(0), F(1));
            STFS(R(1) + 28, 1);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(31) + 80);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 2)) NV_R(29, R(30));
            }
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(31) + 40);
                R(0) = gm_u32(R(4) + 80);
                R(0) = rotl32(R(0), 4) & 0xFu;
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(1) + 16;
                    R(5) = 0;
                    BL(0x80184A30u, hle_fn_801835A0);
                    LFS(0, R(1) + 16);
                    STFS(R(31) + 76, 0);
                    LFS(0, R(1) + 20);
                    STFS(R(31) + 80, 0);
                }
            }
        }
    }
}

/* 0x80184A60 fn_80184A60 (by use) - Picture::GetVtxColor
   called by: the table at 8032B39C */
static void picture_get_vtx_color(GM_CTX) {
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    R(0) = gm_u32(R(4) + 212);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80184A80 fn_80184A80 (by use) - Picture::SetVtxColor
   called by: the table at 8032B3A0 */
static void picture_set_vtx_color(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = gm_u8(R(5) + 0);
    R(4) = R(3) + R(0);
    R(0) = gm_u8(R(5) + 1);
    gm_set_u8(R(4) + 212, R(6));
    R(3) = gm_u8(R(5) + 2);
    gm_set_u8(R(4) + 213, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(4) + 214, R(3));
    gm_set_u8(R(4) + 215, R(0));
}

/* 0x80184AB0 fn_80184AB0 (by use) - Picture::GetVtxColorElement
   called by: the table at 8032B3AC */
static void picture_get_vtx_color_element(GM_CTX) {
    R(5) = R(4) & 0xFFFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(5);
    R(3) = R(3) + R(0);
    R(3) = gm_u8(R(3) + 212);
}

/* 0x80184AD0 fn_80184AD0 (by use) - Picture::SetVtxColorElement
   called by: the table at 8032B3B0 */
static void picture_set_vtx_color_element(GM_CTX) {
    R(6) = R(4) & 0xFFFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(6);
    R(3) = R(3) + R(0);
    gm_set_u8(R(3) + 212, R(5));
}

/* 0x80184AF0 fn_80184AF0 (by use) - Picture::DrawSelf
   called by: the table at 8032B390 */
static void picture_draw_self(GM_CTX) {
    I2_FN(0x80184AF0u);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 40);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x80184B2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(29, gm_u8(R(28) + 206));
        R(3) = R(28) + 212;
        R(4) = R(29);
        BL(0x80184B3Cu, fn_8017E870);
        R(4) = R(3);
        R(3) = gm_u32(R(28) + 40);
        R(5) = R(29);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80184B58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u8(R(28) + 229);
        NV_R(29, R(3));
        BL(0x80184B64u, fn_8017E920);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 0);
        } else {
            NV_R(30, R(28) + 212);
        }
        NV_R(29, gm_u32(R(28) + 232));
        R(3) = R(28);
        NV_R(31, gm_u8(R(28) + 229));
        BL(0x80184B88u, hle_fn_801845A0);
        gm_set_u32(R(1) + 12, R(4));
        R(5) = R(31);
        R(6) = R(29);
        R(7) = R(30);
        gm_set_u32(R(1) + 8, R(3));
        R(3) = R(1) + 8;
        R(4) = R(28) + 76;
        R(8) = gm_u8(R(28) + 206);
        BL(0x80184BACu, fn_8017EF70);
    }
}

/* 0x80184BD0 fn_80184BD0 (by use) - Picture::GetRuntimeTypeInfo
   called by: the table at 8032B384 */
static void picture_rtti(GM_CTX) {
    R(3) = LYT_PICTURE_RTTI;
}

/* 0x80184BE0 fn_80184BE0 (by use) - the unit's static initializer: Picture's type record
   called by: the table at 802EDC0C */
static void picture_static_init(GM_CTX) {
    R(3) = 0x80380000u;
    R(4) = LYT_PANE_RTTI;
    gm_set_u32(LYT_PICTURE_RTTI, R(4));
}


/* ================================================================== nw4hbm::lyt: ResourceAccessor, TextBox */

/* 0x80184C00 fn_80184C00 (by use) - ResourceAccessor's destructor
   called by: the table at 8032B420, fn_80175440 */
static void resource_accessor_dtor(GM_CTX) {
    I2_FN(0x80184C00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x80184C28u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x80184C40 fn_80184C40 (by use) - ResourceAccessor's constructor
   called by: fn_8017E210 */
static void resource_accessor_ctor(GM_CTX) {
    R(4) = VT_RESOURCE_ACCESSOR;
    gm_set_u32(R(3) + 0, R(4));
}

/* 0x80184C50 fn_80184C50 (by use) - ResourceAccessor::GetFont: none
   called by: the table at 8032B428 */
static void resource_accessor_get_font(GM_CTX) {
    R(3) = 0;
}

/* 0x80184C60 fn_80184C60 (by use) - TextBox's constructor from the layout file's block: its buffer, its text, its font (made here if the accessor has none)
   called by: layout_build_pane */
static void textbox_ctor(GM_CTX) {
    I2_FN(0x80184C60u);
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(5));
    BL(0x80184C84u, hle_fn_801836B0);
    R(3) = VT_TEXTBOX;
    gm_set_u32(R(28) + 0, R(3));
    R(3) = R(28) + 216;
    R(4) = FN_80180770;
    R(5) = FN_8017E490;
    R(6) = 4;
    R(7) = 2;
    BL(0x80184CB0u, __construct_array_802DC9A0);
    R(3) = 0x802F0000u;
    LFS(0, F_0_5EA8);
    STFS(R(28) + 228, 0);
    STFS(R(28) + 232, 0);
    R(0) = gm_u16(R(29) + 76);
    NV_R(31, rotl32(R(0), 31) & 0xFFFFu);
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(31) - 1;
        NV_R(31, R(0) & 0xFFFFu);
    }
    R(3) = 0x55550000u;
    R(0) = gm_u8(R(28) + 252);
    R(8) = R(3) + 21846;
    R(9) = 0;
    R(5) = ((int64_t)(int32_t)R(8) * (int32_t)R(0)) >> 32;
    R(3) = 0x802F0000u;
    LFS(0, F_0_5EA8);
    R(4) = 0;
    gm_set_u32(R(28) + 212, R(9));
    R(3) = R(28) + 253;
    R(0) = rotl32(R(5), 1) & 0x1u;
    gm_set_u16(R(28) + 248, R(9));
    R(0) = R(5) + R(0);
    R(5) = 1;
    R(6) = R(0) & 0xFFu;
    gm_set_u16(R(28) + 250, R(9));
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(6) = R(0) - R(6);
    gm_set_u32(R(28) + 224, R(9));
    R(0) = R(6) + 1;
    R(7) = R(0) & 0xFFu;
    STFS(R(1) + 8, 0);
    R(6) = ((int64_t)(int32_t)R(8) * (int32_t)R(7)) >> 32;
    STFS(R(1) + 12, 0);
    STFS(R(28) + 228, 0);
    R(0) = rotl32(R(6), 1) & 0x1u;
    STFS(R(28) + 232, 0);
    R(0) = R(6) + R(0);
    R(0) = (int32_t)R(0) * 3;
    STFS(R(28) + 236, 0);
    STFS(R(28) + 240, 0);
    R(0) = R(7) - R(0);
    R(6) = R(0) & 0xFFu;
    gm_set_u32(R(28) + 244, R(9));
    R(0) = R(6) + 3;
    gm_set_u8(R(28) + 252, R(0));
    BL(0x80184D68u, memset_800046B4);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 100);
        ctx->ctr = R(12);
        { ctx->lr = 0x80184D88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = gm_u16(R(29) + 78);
    cr_cmp_u(ctx, 0, R(4), 0x2u);
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(28) + 212);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 0);
            R(4) = rotl32(R(4), 31) & 0x7FFFu;
            R(0) = R(4) - 1;
            R(4) = gm_u32(R(29) + 88);
            R(12) = gm_u32(R(12) + 112);
            R(3) = R(28);
            R(6) = R(0) & 0xFFFFu;
            R(5) = 0;
            R(4) = R(29) + R(4);
            ctx->ctr = R(12);
            { ctx->lr = 0x80184DCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = gm_u32(R(29) + 92);
    gm_set_u32(R(28) + 216, R(0));
    R(3) = gm_u32(R(30) + 4);
    R(0) = gm_u32(R(29) + 96);
    gm_set_u32(R(28) + 220, R(0));
    R(4) = R(3) + 12;
    R(3) = gm_u32(R(30) + 12);
    LFS(0, R(29) + 100);
    STFS(R(28) + 228, 0);
    LFS(0, R(29) + 104);
    STFS(R(28) + 232, 0);
    R(0) = gm_u8(R(29) + 84);
    gm_set_u8(R(28) + 252, R(0));
    LFS(0, R(29) + 108);
    STFS(R(28) + 240, 0);
    LFS(0, R(29) + 112);
    STFS(R(28) + 236, 0);
    R(0) = gm_u16(R(29) + 82);
    R(12) = gm_u32(R(3) + 0);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(0) = gm_u32(R(4) + R(0));
    R(12) = gm_u32(R(12) + 16);
    NV_R(31, R(4) + R(0));
    R(4) = R(31);
    ctx->ctr = R(12);
    { ctx->lr = 0x80184E34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 12);
        R(4) = 0x666F0000u;
        R(5) = R(31);
        R(6) = 0;
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(4) + 28276;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80184E68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80380000u;
            R(4) = 24;
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            BL(0x80184E84u, MEMAllocFromAllocator_801D5540);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, R(3));
                if (!CR_BIT(ctx, 2)) {
                    BL(0x80184E98u, hle_fn_8018A730);
                    NV_R(31, R(3));
                }
                R(3) = R(31);
                R(4) = R(27);
                BL(0x80184EA8u, hle_fn_8018A7D0);
                R(0) = gm_u8(R(28) + 253);
                gm_set_u32(R(28) + 224, R(31));
                R(0) = R(0) | 0x80u;
                gm_set_u8(R(28) + 253, R(0));
            }
        }
    } else {
        gm_set_u32(R(28) + 224, R(3));
    }
    R(3) = 0x80380000u;
    R(4) = 92;
    R(3) = gm_u32(LYT_ALLOCATOR_PTR);
    BL(0x80184EC8u, MEMAllocFromAllocator_801D5540);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(29) + 80);
        R(5) = gm_u32(R(30) + 8);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        R(0) = gm_u32(R(4) + 12);
        R(4) = R(5) + R(0);
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(30);
            BL(0x80184EF4u, hle_fn_80180780);
        }
        gm_set_u32(R(28) + 40, R(3));
    }
    R(11) = R(1) + 48;
    R(3) = R(28);
}

/* 0x80184F20 fn_80184F20 (by use) - TextBox's destructor
   called by: the table at 8032B43C */
static void textbox_dtor(GM_CTX) {
    I2_FN(0x80184F20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 253);
        R(4) = VT_TEXTBOX;
        gm_set_u32(R(3) + 0, R(4));
        R(0) = rotl32(R(0), 25) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 224);
            R(4) = 0xFFFFFFFFu;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80184F74u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 0x80380000u;
            R(4) = gm_u32(R(30) + 224);
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            BL(0x80184F84u, fn_801D5550);
            R(0) = gm_u8(R(30) + 253);
            R(0) = R(0) & 0xFFFFFF7Fu;
            gm_set_u8(R(30) + 253, R(0));
        }
        R(0) = 0;
        gm_set_u32(R(30) + 224, R(0));
        R(3) = 0x802F0000u;
        LFS(0, F_0_5EA8);
        STFS(R(1) + 16, 0);
        STFS(R(1) + 20, 0);
        STFS(R(30) + 228, 0);
        STFS(R(30) + 232, 0);
        R(3) = gm_u32(R(30) + 40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 84);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 0);
                R(4) = 0xFFFFFFFFu;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x80185034u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 0x80380000u;
                R(4) = gm_u32(R(30) + 40);
                R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                BL(0x80185044u, fn_801D5550);
                R(0) = 0;
                gm_set_u32(R(30) + 40, R(0));
            }
        }
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x80185060u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 216;
        R(4) = FN_8017E490;
        R(5) = 4;
        R(6) = 2;
        BL(0x80185078u, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80185084u, hle_fn_801837D0);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80185094u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x801850B0 fn_801850B0 (by use) - TextBox::GetVtxColor (the upper or the lower colour)
   called by: the table at 8032B458 */
static void textbox_get_vtx_color(GM_CTX) {
    R(0) = rotl32(R(5), 1) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    R(0) = gm_u32(R(4) + 216);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x801850D0 fn_801850D0 (by use) - TextBox::SetVtxColor
   called by: the table at 8032B45C */
static void textbox_set_vtx_color(GM_CTX) {
    GM_FN(0x801850D0u);   /* (no LR saved: r0 stays as the body leaves it) */
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(5) + 0);
    R(3) = R(3) + R(4);
    gm_set_u32(R(1) + 8, R(0));
    R(0) = gm_u8(R(1) + 8);
    gm_set_u8(R(3) + 216, R(0));
    R(0) = gm_u8(R(1) + 9);
    gm_set_u8(R(3) + 217, R(0));
    R(0) = gm_u8(R(1) + 10);
    gm_set_u8(R(3) + 218, R(0));
    R(0) = gm_u8(R(1) + 11);
    gm_set_u8(R(3) + 219, R(0));
}

/* 0x80185110 fn_80185110 (by use) - TextBox::GetVtxColorElement
   called by: the table at 8032B468 */
static void textbox_get_vtx_color_element(GM_CTX) {
    R(5) = rotl32(R(4), 31) & 0x7FFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(5);
    R(3) = R(3) + R(0);
    R(3) = gm_u8(R(3) + 216);
}

/* 0x80185130 fn_80185130 (by use) - TextBox::SetVtxColorElement
   called by: the table at 8032B46C */
static void textbox_set_vtx_color_element(GM_CTX) {
    R(6) = rotl32(R(4), 31) & 0x7FFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(6);
    R(3) = R(3) + R(0);
    gm_set_u8(R(3) + 216, R(5));
}

/* 0x80185150 fn_80185150 (by use) - TextBox::DrawSelf: the text writer set up, the text placed and printed line by line
   called by: the table at 8032B44C */
static void textbox_draw_self(GM_CTX) {
    I2_FN(0x80185150u);
    R(0) = gm_u32(R(3) + 212);
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, F_0_5EA8);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 224);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 40);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 96);
                ctx->ctr = R(12);
                { ctx->lr = 0x801851C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(1) + 312;
                BL(0x801851D0u, hle_fn_8018E500);
                R(4) = gm_u32(R(30) + 224);
                R(3) = R(1) + 312;
                BL(0x801851DCu, hle_fn_80188DD0);
                LFS(1, R(30) + 228);
                R(3) = R(1) + 312;
                LFS(2, R(30) + 232);
                BL(0x801851ECu, hle_fn_80189A80);
                LFS(1, R(30) + 236);
                R(3) = R(1) + 312;
                BL(0x801851F8u, hle_fn_8018E6F0);
                LFS(1, R(30) + 240);
                R(3) = R(1) + 312;
                BL(0x80185204u, hle_fn_8018E700);
                R(0) = gm_u32(R(30) + 216);
                R(3) = R(1) + 48;
                gm_set_u32(R(1) + 40, R(0));
                R(4) = R(1) + 40;
                R(5) = gm_u8(R(30) + 206);
                BL(0x8018521Cu, fn_8017E8E0);
                R(0) = gm_u32(R(30) + 220);
                R(3) = R(1) + 44;
                gm_set_u32(R(1) + 36, R(0));
                R(4) = R(1) + 36;
                R(5) = gm_u8(R(30) + 206);
                BL(0x80185234u, fn_8017E8E0);
                R(5) = gm_u32(R(1) + 48);
                R(3) = R(1) + 312;
                R(0) = gm_u32(R(1) + 44);
                R(4) = 0;
                cr_cmp_u(ctx, 0, R(5), R(0));
                if (!CR_BIT(ctx, 2)) R(4) = 2;
                BL(0x80185254u, hle_fn_80189790);
                R(5) = gm_u32(R(1) + 48);
                R(3) = R(1) + 312;
                R(0) = gm_u32(R(1) + 44);
                R(4) = R(1) + 32;
                gm_set_u32(R(1) + 32, R(5));
                R(5) = R(1) + 28;
                gm_set_u32(R(1) + 28, R(0));
                BL(0x80185274u, hle_fn_801898E0);
                R(3) = gm_u32(R(30) + 40);
                R(0) = gm_u32(R(3) + 36);
                gm_set_u32(R(1) + 80, R(0));
                R(0) = gm_u32(R(3) + 40);
                R(3) = (uint32_t)(int16_t)gm_u16(R(1) + 80);
                gm_set_u32(R(1) + 84, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 255);
                    R(0) = 255;
                    if (!CR_BIT(ctx, 1)) R(0) = R(3);
                } else {
                    R(0) = 0;
                }
                R(3) = (uint32_t)(int16_t)gm_u16(R(1) + 82);
                gm_set_u8(R(1) + 16, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 255);
                    R(0) = 255;
                    if (!CR_BIT(ctx, 1)) R(0) = R(3);
                } else {
                    R(0) = 0;
                }
                R(3) = (uint32_t)(int16_t)gm_u16(R(1) + 84);
                gm_set_u8(R(1) + 17, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 255);
                    R(0) = 255;
                    if (!CR_BIT(ctx, 1)) R(0) = R(3);
                } else {
                    R(0) = 0;
                }
                R(3) = (uint32_t)(int16_t)gm_u16(R(1) + 86);
                gm_set_u8(R(1) + 18, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 255);
                    R(0) = 255;
                    if (!CR_BIT(ctx, 1)) R(0) = R(3);
                } else {
                    R(0) = 0;
                }
                R(3) = gm_u32(R(30) + 40);
                gm_set_u8(R(1) + 19, R(0));
                R(0) = gm_u32(R(3) + 44);
                gm_set_u32(R(1) + 72, R(0));
                R(0) = gm_u32(R(3) + 48);
                R(4) = (uint32_t)(int16_t)gm_u16(R(1) + 72);
                gm_set_u32(R(1) + 76, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                R(0) = gm_u32(R(1) + 16);
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 255);
                    R(3) = 255;
                    if (!CR_BIT(ctx, 1)) R(3) = R(4);
                } else {
                    R(3) = 0;
                }
                R(4) = (uint32_t)(int16_t)gm_u16(R(1) + 74);
                gm_set_u8(R(1) + 12, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 255);
                    R(3) = 255;
                    if (!CR_BIT(ctx, 1)) R(3) = R(4);
                } else {
                    R(3) = 0;
                }
                R(4) = (uint32_t)(int16_t)gm_u16(R(1) + 76);
                gm_set_u8(R(1) + 13, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 255);
                    R(3) = 255;
                    if (!CR_BIT(ctx, 1)) R(3) = R(4);
                } else {
                    R(3) = 0;
                }
                R(4) = (uint32_t)(int16_t)gm_u16(R(1) + 78);
                gm_set_u8(R(1) + 14, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 255);
                    R(3) = 255;
                    if (!CR_BIT(ctx, 1)) R(3) = R(4);
                } else {
                    R(3) = 0;
                }
                gm_set_u8(R(1) + 15, R(3));
                R(3) = R(1) + 312;
                R(4) = R(1) + 24;
                R(5) = R(1) + 20;
                R(6) = gm_u32(R(1) + 12);
                gm_set_u32(R(1) + 24, R(0));
                gm_set_u32(R(1) + 20, R(6));
                BL(0x801853FCu, hle_fn_80189740);
                R(4) = gm_u32(R(30) + 244);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(1) + 312;
                    BL(0x80185410u, hle_fn_8018E770);
                }
                R(3) = R(1) + 312;
                BL(0x80185418u, hle_fn_80188DF0);
                LFS(1, F_0_5EA8);
                R(3) = R(1) + 312;
                STFS(R(1) + 104, 1);
                FMR(2, 1);
                STFS(R(1) + 108, 1);
                STFS(R(1) + 112, 1);
                STFS(R(1) + 116, 1);
                BL(0x80185438u, hle_fn_80189E00);
                LFS(1, R(30) + 76);
                R(3) = R(1) + 104;
                R(6) = gm_u16(R(30) + 250);
                R(4) = R(1) + 216;
                R(5) = gm_u32(R(30) + 212);
                NV_R(15, gm_u32(R(1) + 312));
                NV_R(16, gm_u32(R(1) + 316));
                NV_R(17, gm_u32(R(1) + 320));
                NV_R(18, gm_u32(R(1) + 324));
                NV_R(19, gm_u32(R(1) + 328));
                NV_R(20, gm_u32(R(1) + 332));
                NV_R(21, gm_u32(R(1) + 336));
                NV_R(22, gm_u32(R(1) + 340));
                NV_R(23, gm_u32(R(1) + 344));
                NV_R(24, gm_u32(R(1) + 348));
                NV_R(25, gm_u32(R(1) + 352));
                NV_R(26, gm_u32(R(1) + 356));
                NV_R(27, gm_u32(R(1) + 360));
                NV_R(28, gm_u32(R(1) + 364));
                NV_R(29, gm_u32(R(1) + 368));
                R(12) = gm_u32(R(1) + 372);
                R(11) = gm_u16(R(1) + 376);
                R(10) = gm_u8(R(1) + 378);
                R(9) = gm_u8(R(1) + 379);
                LFS(3, R(1) + 380);
                R(8) = gm_u32(R(1) + 384);
                LFS(2, R(1) + 388);
                LFS(0, R(1) + 392);
                R(7) = gm_u32(R(1) + 396);
                R(0) = gm_u32(R(1) + 400);
                NV_R(14, gm_u32(R(1) + 404));
                gm_set_u32(R(1) + 216, R(15));
                gm_set_u32(R(1) + 220, R(16));
                gm_set_u32(R(1) + 224, R(17));
                gm_set_u32(R(1) + 228, R(18));
                gm_set_u32(R(1) + 232, R(19));
                gm_set_u32(R(1) + 236, R(20));
                gm_set_u32(R(1) + 240, R(21));
                gm_set_u32(R(1) + 244, R(22));
                gm_set_u32(R(1) + 248, R(23));
                gm_set_u32(R(1) + 252, R(24));
                gm_set_u32(R(1) + 256, R(25));
                gm_set_u32(R(1) + 260, R(26));
                gm_set_u32(R(1) + 264, R(27));
                gm_set_u32(R(1) + 268, R(28));
                gm_set_u32(R(1) + 272, R(29));
                gm_set_u32(R(1) + 276, R(12));
                gm_set_u16(R(1) + 280, R(11));
                gm_set_u8(R(1) + 282, R(10));
                gm_set_u8(R(1) + 283, R(9));
                STFS(R(1) + 284, 3);
                gm_set_u32(R(1) + 288, R(8));
                STFS(R(1) + 292, 2);
                STFS(R(1) + 296, 0);
                gm_set_u32(R(1) + 300, R(7));
                gm_set_u32(R(1) + 304, R(0));
                gm_set_u32(R(1) + 308, R(14));
                BL(0x80185520u, hle_fn_80185F10);
                R(3) = R(1) + 216;
                R(4) = 0xFFFFFFFFu;
                BL(0x8018552Cu, hle_fn_8018E560);
                R(3) = R(30);
                BL(0x80185534u, hle_fn_801845A0);
                R(5) = 0x55550000u;
                R(6) = gm_u8(R(30) + 252);
                R(0) = R(5) + 21846;
                gm_set_u32(R(1) + 68, R(4));
                R(5) = ((int64_t)(int32_t)R(0) * (int32_t)R(6)) >> 32;
                gm_set_u32(R(1) + 64, R(3));
                gm_set_u32(R(1) + 56, R(3));
                R(0) = rotl32(R(5), 1) & 0x1u;
                gm_set_u32(R(1) + 60, R(4));
                R(0) = R(5) + R(0);
                R(0) = (int32_t)R(0) * 3;
                R(0) = R(6) - R(0);
                R(0) = R(0) & 0xFFu;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (CR_BIT(ctx, 2)) {
                    LFS(6, D_802F5EB0_8);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                    if (CR_BIT(ctx, 2)) {
                        LFS(6, D_802F5EB0_C);
                    } else {
                        LFS(6, F_0_5EA8);
                    }
                }
                R(3) = 0x55550000u;
                R(0) = R(3) + 21846;
                R(3) = ((int64_t)(int32_t)R(0) * (int32_t)R(6)) >> 32;
                R(0) = rotl32(R(3), 1) & 0x1u;
                R(0) = R(3) + R(0);
                R(0) = R(0) & 0xFFu;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (CR_BIT(ctx, 2)) {
                    LFS(7, D_802F5EB0_8);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                    if (CR_BIT(ctx, 2)) {
                        LFS(7, D_802F5EB0_C);
                    } else {
                        LFS(7, F_0_5EA8);
                    }
                }
                LFS(3, R(1) + 116);
                R(3) = 0x55550000u;
                LFS(2, R(1) + 108);
                R(0) = R(3) + 21846;
                LFS(1, R(1) + 112);
                LFS(0, R(1) + 104);
                FS(4, F(3) - F(2));
                LFS(2, R(30) + 80);
                FS(5, F(1) - F(0));
                LFS(1, R(30) + 76);
                FS(3, F(2) - F(4));
                LFS(2, R(1) + 60);
                LFS(0, R(1) + 56);
                FS(1, F(1) - F(5));
                FS(3, F(3) * F(7));
                FS(1, F(1) * F(6));
                FS(2, F(2) + F(3));
                FS(1, F(0) + F(1));
                STFS(R(1) + 108, 2);
                FS(0, F(2) + F(4));
                STFS(R(1) + 104, 1);
                FS(1, F(1) + F(5));
                STFS(R(1) + 116, 0);
                STFS(R(1) + 112, 1);
                R(4) = gm_u8(R(30) + 252);
                R(3) = ((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32;
                R(0) = rotl32(R(3), 1) & 0x1u;
                R(0) = R(3) + R(0);
                R(0) = (int32_t)R(0) * 3;
                R(0) = R(4) - R(0);
                R(0) = R(0) & 0xFFu;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (CR_BIT(ctx, 2)) {
                    LFS(28, D_802F5EB0_8);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                    if (CR_BIT(ctx, 2)) {
                        LFS(28, D_802F5EB0_C);
                    } else {
                        LFS(28, F_0_5EA8);
                    }
                }
                LFS(1, R(1) + 112);
                R(3) = R(1) + 312;
                LFS(0, R(1) + 104);
                NV_R(14, gm_u32(R(30) + 212));
                FS(29, F(1) - F(0));
                LFS(1, R(1) + 104);
                LFS(2, R(1) + 108);
                BL(0x80185688u, hle_fn_80189E00);
                NV_R(15, gm_u16(R(30) + 250));
                cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
                if (CR_BIT(ctx, 1)) {
                    LFS(31, F_0_5EA8);
                    NV_R(16, 0x80330000u);
                    for (;;) {
                        cr_cmp_s(ctx, 0, (int32_t)R(15), 0);
                        if (!CR_BIT(ctx, 1)) {
                            R(3) = R(1) + 312;
                            R(4) = 0xFFFFFFFFu;
                            BL(0x8018582Cu, hle_fn_8018E560);
                            R(11) = R(1) + 480;
                            return;
                        }
                        GM_LOOP();
                        LFS(30, R(30) + 76);
                        FMR(1, 31);
                        NV_R(29, gm_u32(R(1) + 312));
                        FMR(2, 31);
                        NV_R(28, gm_u32(R(1) + 316));
                        R(3) = R(1) + 120;
                        NV_R(27, gm_u32(R(1) + 320));
                        NV_R(26, gm_u32(R(1) + 324));
                        NV_R(25, gm_u32(R(1) + 328));
                        NV_R(24, gm_u32(R(1) + 332));
                        NV_R(23, gm_u32(R(1) + 336));
                        NV_R(22, gm_u32(R(1) + 340));
                        NV_R(21, gm_u32(R(1) + 344));
                        NV_R(20, gm_u32(R(1) + 348));
                        NV_R(19, gm_u32(R(1) + 352));
                        NV_R(18, gm_u32(R(1) + 356));
                        NV_R(17, gm_u32(R(1) + 360));
                        R(12) = gm_u32(R(1) + 364);
                        R(11) = gm_u32(R(1) + 368);
                        R(10) = gm_u32(R(1) + 372);
                        R(9) = gm_u16(R(1) + 376);
                        R(8) = gm_u8(R(1) + 378);
                        R(7) = gm_u8(R(1) + 379);
                        LFS(4, R(1) + 380);
                        R(6) = gm_u32(R(1) + 384);
                        LFS(3, R(1) + 388);
                        LFS(0, R(1) + 392);
                        R(5) = gm_u32(R(1) + 396);
                        R(4) = gm_u32(R(1) + 400);
                        R(0) = gm_u32(R(1) + 404);
                        STFS(R(1) + 88, 31);
                        STFS(R(1) + 92, 31);
                        STFS(R(1) + 96, 31);
                        STFS(R(1) + 100, 31);
                        gm_set_u32(R(1) + 120, R(29));
                        gm_set_u32(R(1) + 124, R(28));
                        gm_set_u32(R(1) + 128, R(27));
                        gm_set_u32(R(1) + 132, R(26));
                        gm_set_u32(R(1) + 136, R(25));
                        gm_set_u32(R(1) + 140, R(24));
                        gm_set_u32(R(1) + 144, R(23));
                        gm_set_u32(R(1) + 148, R(22));
                        gm_set_u32(R(1) + 152, R(21));
                        gm_set_u32(R(1) + 156, R(20));
                        gm_set_u32(R(1) + 160, R(19));
                        gm_set_u32(R(1) + 164, R(18));
                        gm_set_u32(R(1) + 168, R(17));
                        gm_set_u32(R(1) + 172, R(12));
                        gm_set_u32(R(1) + 176, R(11));
                        gm_set_u32(R(1) + 180, R(10));
                        gm_set_u16(R(1) + 184, R(9));
                        gm_set_u8(R(1) + 186, R(8));
                        gm_set_u8(R(1) + 187, R(7));
                        STFS(R(1) + 188, 4);
                        gm_set_u32(R(1) + 192, R(6));
                        STFS(R(1) + 196, 3);
                        STFS(R(1) + 200, 0);
                        gm_set_u32(R(1) + 204, R(5));
                        gm_set_u32(R(1) + 208, R(4));
                        gm_set_u32(R(1) + 212, R(0));
                        BL(0x80185794u, hle_fn_80189E00);
                        FMR(1, 30);
                        R(5) = R(14);
                        R(6) = R(15);
                        R(3) = R(1) + 88;
                        R(4) = R(1) + 120;
                        R(7) = R(1) + 8;
                        BL(0x801857B0u, hle_fn_80185870);
                        LFS(1, R(1) + 96);
                        NV_R(17, R(3));
                        LFS(0, R(1) + 88);
                        R(3) = R(1) + 120;
                        R(4) = 0xFFFFFFFFu;
                        FS(30, F(1) - F(0));
                        BL(0x801857CCu, hle_fn_8018E560);
                        FS(1, F(29) - F(30));
                        LFS(0, R(1) + 104);
                        R(3) = R(1) + 312;
                        FS(1, F(28) * F(1));
                        FS(1, F(0) + F(1));
                        BL(0x801857E4u, hle_fn_80189E10);
                        R(4) = R(14);
                        R(5) = R(17);
                        R(3) = R(1) + 312;
                        BL(0x801857F4u, hle_fn_8018FA40);
                        R(0) = gm_u8(R(1) + 8);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(1) + 312;
                            R(4) = TEXT_NEW_LINE;
                            BL(0x8018580Cu, hle_fn_8018FBA0);
                        }
                        R(0) = rotl32(R(17), 1) & 0xFFFFFFFEu;
                        NV_R(15, R(15) - R(17));
                        NV_R(14, R(14) + R(0));
                    }
                }
                R(3) = R(1) + 312;
                R(4) = 0xFFFFFFFFu;
                BL(0x8018582Cu, hle_fn_8018E560);
            }
        }
    }
    R(11) = R(1) + 480;
}

/* 0x80185870 fn_80185870 (by use) - one line's rectangle, cut where it would be wider than the box; returns its length
   called by: textbox_draw_self, text_calc_string_rect */
static void text_calc_line_rect(GM_CTX) {
    I2_FN(0x80185870u);
    FMR(30, 1);
    R(0) = 0;
    NV_R(25, R(4));
    gm_set_u32(R(1) + 80, R(0));
    NV_R(24, R(3));
    NV_R(26, R(5));
    gm_set_u32(R(1) + 84, R(0));
    NV_R(27, R(6));
    NV_R(28, R(7));
    R(3) = R(25);
    gm_set_u32(R(1) + 88, R(0));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(5));
    BL(0x801858E4u, hle_fn_80188DE0);
    R(5) = gm_u32(R(3) + 4);
    NV_R(23, 0x802F0000u);
    R(4) = gm_u32(R(3) + 8);
    NV_R(31, 0);
    R(0) = gm_u32(R(3) + 12);
    R(3) = R(25);
    gm_set_u32(R(1) + 68, R(0));
    NV_R(30, 0);
    LFS(31, F_0_5EA8);
    gm_set_u32(R(1) + 56, R(31));
    gm_set_u32(R(1) + 60, R(5));
    gm_set_u32(R(1) + 64, R(4));
    gm_set_u32(R(1) + 8, R(5));
    gm_set_u32(R(1) + 12, R(4));
    gm_set_u32(R(1) + 16, R(0));
    STFS(R(24) + 0, 31);
    STFS(R(24) + 8, 31);
    BL(0x8018592Cu, hle_fn_8018E660);
    FMR(0, 31);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) FMR(1, 0);
    STFS(R(24) + 4, 1);
    R(3) = R(25);
    BL(0x8018594Cu, hle_fn_8018E660);
    R(3) = 0x802F0000u;
    LFS(0, F_0_5EA8);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) FMR(1, 0);
    STFS(R(24) + 12, 1);
    R(0) = 0;
    R(3) = R(1) + 56;
    R(12) = R(1) + 60;
    gm_set_u8(R(28) + 0, R(0));
    gm_set_u32(R(1) + 56, R(26));
    LFS(3, R(24) + 0);
    LFS(2, R(24) + 4);
    LFS(1, R(24) + 8);
    LFS(0, R(24) + 12);
    STFS(R(1) + 40, 3);
    STFS(R(1) + 44, 2);
    STFS(R(1) + 48, 1);
    STFS(R(1) + 52, 0);
    BL(0x801859A0u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(5) = 0x802F0000u;
    R(4) = 0x802F0000u;
    LFS(27, F_0_5EA8);
    NV_R(29, R(3));
    { uint32_t ea_ = (uint32_t)(D_802F5EB0); ctx->f[29].u = ld64(base, ea_); }
    NV_R(23, 0x43300000u);
    for (;;) {
        R(4) = gm_u32(R(1) + 56);
        R(3) = R(4) - R(26);
        R(0) = rotl32(R(3), 1) & 0x1u;
        R(0) = R(0) + R(3);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(27));
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
        R(0) = R(29) & 0xFFFFu;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
        if (!CR_BIT(ctx, 0)) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(25);
                BL(0x80185B10u, hle_fn_8018E720);
                FS(31, F(31) + F(1));
            }
            R(3) = R(25);
            NV_R(31, 1);
            BL(0x80185B20u, hle_fn_80189CA0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(25);
                BL(0x80185B40u, hle_fn_80189A60);
                FMR(28, 1);
                R(3) = R(25);
                BL(0x80185B4Cu, hle_fn_80188DE0);
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(29) & 0xFFFFu;
                R(12) = gm_u32(R(12) + 72);
                ctx->ctr = R(12);
                { ctx->lr = 0x80185B60u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = R(3) ^ 0x80000000u;
                gm_set_u32(R(1) + 100, R(0));
                gm_set_u32(R(1) + 96, R(23));
                { uint32_t ea_ = (uint32_t)(R(1) + 96); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(29));
                FS(0, F(0) * F(28));
                FS(31, F(31) + F(0));
            } else {
                R(3) = R(25);
                BL(0x80185B30u, hle_fn_80189CB0);
                FS(31, F(31) + F(1));
            }
            LFS(0, R(24) + 0);
            cr_fcmp(ctx, 0, F(0), F(31));
            if (CR_BIT(ctx, 1)) FMR(0, 31);
            LFS(2, R(24) + 8);
            STFS(R(24) + 0, 0);
            cr_fcmp(ctx, 0, F(2), F(31));
            if (CR_BIT(ctx, 0)) FMR(2, 31);
            F(1) = frsp(F(2));
            LFS(0, R(24) + 0);
            STFS(R(24) + 8, 2);
            FS(0, F(1) - F(0));
            cr_fcmp(ctx, 0, F(0), F(30));
            if (CR_BIT(ctx, 1)) {
                R(0) = 1;
                gm_set_u8(R(28) + 0, R(0));
                break;
            }
        } else {
            R(0) = cntlzw(R(31));
            FMR(1, 31);
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            STFS(R(1) + 24, 31);
            R(3) = R(25);
            STFS(R(1) + 28, 27);
            STFS(R(1) + 32, 27);
            STFS(R(1) + 36, 27);
            gm_set_u32(R(1) + 76, R(4));
            gm_set_u32(R(1) + 88, R(0));
            BL(0x801859F8u, hle_fn_80189E10);
            R(3) = R(25);
            BL(0x80185A00u, hle_fn_8018E790);
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(1) + 24;
            R(5) = R(29) & 0xFFFFu;
            R(6) = R(1) + 72;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80185A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u32(R(1) + 76);
            NV_R(29, R(3));
            gm_set_u32(R(1) + 56, R(0));
            LFS(1, R(1) + 24);
            LFS(0, R(24) + 0);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) FMR(1, 0);
            STFS(R(24) + 0, 1);
            LFS(0, R(24) + 4);
            LFS(1, R(1) + 28);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) FMR(1, 0);
            STFS(R(24) + 4, 1);
            LFS(0, R(24) + 8);
            LFS(1, R(1) + 32);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 0)) FMR(1, 0);
            STFS(R(24) + 8, 1);
            LFS(0, R(24) + 12);
            LFS(1, R(1) + 36);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 0)) FMR(1, 0);
            STFS(R(24) + 12, 1);
            R(3) = R(25);
            BL(0x80185AA0u, hle_fn_80189E50);
            LFS(2, R(24) + 8);
            FMR(31, 1);
            LFS(0, R(24) + 0);
            FS(0, F(2) - F(0));
            cr_fcmp(ctx, 0, F(0), F(30));
            if (CR_BIT(ctx, 1)) {
                R(0) = 1;
                gm_set_u8(R(28) + 0, R(0));
                break;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(27);
                R(11) = R(1) + 144;
                return;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(29), 1);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 3);
                    if (CR_BIT(ctx, 2)) break;
                } else {
                    NV_R(31, 1);
                }
            } else {
                NV_R(31, 0);
            }
        }
        NV_R(30, gm_u32(R(1) + 56));
        R(3) = R(1) + 56;
        R(12) = R(1) + 60;
        BL(0x80185BD4u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
        LFS(3, R(24) + 0);
        NV_R(29, R(3));
        LFS(2, R(24) + 4);
        LFS(1, R(24) + 8);
        LFS(0, R(24) + 12);
        STFS(R(1) + 40, 3);
        STFS(R(1) + 44, 2);
        STFS(R(1) + 48, 1);
        STFS(R(1) + 52, 0);
    }
    R(0) = gm_u8(R(28) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) - R(26);
            LFS(3, R(1) + 40);
            R(0) = rotl32(R(3), 1) & 0x1u;
            LFS(2, R(1) + 44);
            LFS(1, R(1) + 48);
            R(0) = R(0) + R(3);
            LFS(0, R(1) + 52);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
            STFS(R(24) + 0, 3);
            STFS(R(24) + 4, 2);
            STFS(R(24) + 8, 1);
            STFS(R(24) + 12, 0);
            R(11) = R(1) + 144;
            return;
        }
    }
    R(0) = gm_u32(R(1) + 56);
    R(3) = R(0) - R(26);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(0) = R(0) + R(3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
    R(11) = R(1) + 144;
}

/* 0x80185CC0 fn_80185CC0 (by use) - TextBox::AllocStringBuffer(characters)
   called by: the table at 8032B498 */
static void textbox_alloc_string(GM_CTX) {
    I2_FN(0x80185CC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
        R(0) = gm_u16(R(3) + 248);
        NV_R(31, rotl32(R(4), 1) & 0xFFFEu);
        cr_cmp_u(ctx, 0, R(31), R(0));
        if (CR_BIT(ctx, 1)) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x80185D04u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 0x80380000u;
            R(4) = R(31);
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            BL(0x80185D14u, MEMAllocFromAllocator_801D5540);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(R(30) + 212, R(3));
            if (!CR_BIT(ctx, 2)) gm_set_u16(R(30) + 248, R(31));
        }
    }
}

/* 0x80185D40 fn_80185D40 (by use) - TextBox::FreeStringBuffer
   called by: the table at 8032B49C */
static void textbox_free_string(GM_CTX) {
    I2_FN(0x80185D40u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 212);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80380000u;
        R(3) = gm_u32(LYT_ALLOCATOR_PTR);
        BL(0x80185D6Cu, fn_801D5550);
        R(0) = 0;
        gm_set_u32(R(31) + 212, R(0));
        gm_set_u16(R(31) + 248, R(0));
    }
}

/* 0x80185D90 fn_80185D90 (by use) - TextBox::SetString(text, at): with its length
   called by: the table at 8032B4A0 */
static void textbox_set_string(GM_CTX) {
    I2_FN(0x80185D90u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(30);
    BL(0x80185DBCu, wcslen_802E441C);
    R(12) = gm_u32(R(29) + 0);
    R(6) = R(3) & 0xFFFFu;
    R(3) = R(29);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 112);
    R(5) = R(31);
    ctx->ctr = R(12);
    { ctx->lr = 0x80185DDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80185E00 fn_80185E00 (by use) - TextBox::SetString(text, at, length): as much as fits the buffer
   called by: the table at 8032B4A4 */
static void textbox_set_string_len(GM_CTX) {
    I2_FN(0x80185E00u);
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(8) = gm_u32(R(3) + 212);
    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u16(R(3) + 248);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
        R(7) = rotl32(R(0), 27) & 0x1u;
        R(0) = R(3) - 1;
        R(3) = (uint32_t)-(int32_t)R(7);
        R(0) = R(0) & 0xFFFFu;
        R(0) = R(0) & ~R(3);
        R(0) = R(0) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(5), R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = R(0) - R(5);
            NV_R(31, R(6));
            R(0) = R(0) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(6), R(0));
            if (CR_BIT(ctx, 1)) NV_R(31, R(0));
            R(0) = rotl32(R(5), 1) & 0x1FFFEu;
            R(5) = rotl32(R(31), 1) & 0x1FFFEu;
            R(3) = R(8) + R(0);
            BL(0x80185E90u, hle_memcpy);
            R(0) = R(30) + R(31);
            gm_set_u16(R(29) + 250, R(0));
            R(4) = gm_u32(R(29) + 212);
            R(0) = rotl32(R(0), 1) & 0x1FFFEu;
            R(5) = 0;
            R(3) = R(31) & 0xFFFFu;
            gm_set_u16(R(4) + R(0), R(5));
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80185ED0 fn_80185ED0 (by use) - ut::Font's destructor
   called by: the table at 8032C860 */
static void font_dtor(GM_CTX) {
    I2_FN(0x80185ED0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x80185EF8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x80185F10 fn_80185F10 (by use) - the whole text's rectangle, the lines cut at the box's width
   called by: textbox_draw_self */
static void text_calc_string_rect(GM_CTX) {
    I2_FN(0x80185F10u);
    NV_R(30, 0x802F0000u);
    FMR(30, 1);
    LFS(1, F_0_5EA8);
    NV_R(27, R(4));
    STFS(R(3) + 0, 1);
    NV_R(26, R(3));
    FMR(2, 1);
    STFS(R(3) + 8, 1);
    NV_R(28, R(5));
    NV_R(29, R(6));
    STFS(R(3) + 4, 1);
    STFS(R(3) + 12, 1);
    R(3) = R(27);
    BL(0x80185F6Cu, hle_fn_80189E00);
    LFS(31, F_0_5EA8);
    NV_R(31, 0x80330000u);
    for (;;) {
        FMR(1, 30);
        STFS(R(1) + 16, 31);
        R(4) = R(27);
        R(5) = R(28);
        STFS(R(1) + 20, 31);
        R(6) = R(29);
        STFS(R(1) + 24, 31);
        R(3) = R(1) + 16;
        R(7) = R(1) + 8;
        STFS(R(1) + 28, 31);
        BL(0x80185FA0u, hle_fn_80185870);
        R(0) = gm_u8(R(1) + 8);
        NV_R(30, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            FMR(1, 30);
            R(4) = R(27);
            R(3) = R(1) + 16;
            R(5) = TEXT_NEW_LINE;
            R(7) = R(1) + 8;
            R(6) = 1;
            BL(0x80185FCCu, hle_fn_80185870);
        }
        LFS(1, R(1) + 16);
        R(0) = rotl32(R(30), 1) & 0xFFFFFFFEu;
        LFS(0, R(26) + 0);
        NV_R(28, R(28) + R(0));
        NV_R(29, R(29) - R(30));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) FMR(1, 0);
        STFS(R(26) + 0, 1);
        LFS(0, R(26) + 4);
        LFS(1, R(1) + 20);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) FMR(1, 0);
        STFS(R(26) + 4, 1);
        LFS(0, R(26) + 8);
        LFS(1, R(1) + 24);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) FMR(1, 0);
        STFS(R(26) + 8, 1);
        LFS(0, R(26) + 12);
        LFS(1, R(1) + 28);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) FMR(1, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        STFS(R(26) + 12, 1);
        if (!CR_BIT(ctx, 1)) {
            R(11) = R(1) + 64;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80186080 fn_80186080 (by use) - TextBox::GetRuntimeTypeInfo
   called by: the table at 8032B440 */
static void textbox_rtti(GM_CTX) {
    R(3) = LYT_TEXTBOX_RTTI;
}

/* 0x80186090 fn_80186090 (by use) - the unit's static initializer: TextBox's type record
   called by: the table at 802EDC10 */
static void textbox_static_init(GM_CTX) {
    R(3) = 0x80380000u;
    R(4) = LYT_PANE_RTTI;
    gm_set_u32(LYT_TEXTBOX_RTTI, R(4));
}


/* ================================================================== nw4hbm::lyt: Window */

/* 0x801860B0 fn_801860B0 (by use) - Window's constructor from the layout file's block: the content and the frames, each with its material
   called by: layout_build_pane */
static void window_ctor(GM_CTX) {
    I2_FN(0x801860B0u);
    NV_R(23, R(3));
    NV_R(24, R(4));
    NV_R(25, R(5));
    BL(0x801860D4u, hle_fn_801836B0);
    R(3) = VT_WINDOW;
    NV_R(26, R(23) + 228);
    gm_set_u32(R(23) + 0, R(3));
    R(3) = R(26);
    R(4) = FN_80180770;
    R(5) = FN_8017E490;
    R(6) = 4;
    R(7) = 4;
    BL(0x80186104u, __construct_array_802DC9A0);
    R(3) = R(26) + 16;
    BL(0x8018610Cu, fn_8017E5D0);
    LFS(0, R(24) + 76);
    STFS(R(23) + 212, 0);
    R(3) = gm_u32(R(25) + 8);
    LFS(0, R(24) + 80);
    STFS(R(23) + 216, 0);
    NV_R(27, R(3) + 12);
    LFS(0, R(24) + 84);
    STFS(R(23) + 220, 0);
    LFS(0, R(24) + 88);
    STFS(R(23) + 224, 0);
    R(0) = gm_u32(R(24) + 96);
    NV_R(28, R(24) + R(0));
    R(0) = gm_u32(R(24) + R(0));
    gm_set_u32(R(23) + 228, R(0));
    R(0) = gm_u32(R(28) + 4);
    gm_set_u32(R(23) + 232, R(0));
    R(0) = gm_u32(R(28) + 8);
    gm_set_u32(R(23) + 236, R(0));
    R(0) = gm_u32(R(28) + 12);
    gm_set_u32(R(23) + 240, R(0));
    R(0) = gm_u8(R(28) + 18);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x8u);
        NV_R(26, 8);
        if (!CR_BIT(ctx, 1)) NV_R(26, R(0));
        R(3) = R(23) + 244;
        R(4) = R(26) & 0xFFu;
        BL(0x80186184u, fn_8017E640);
        R(0) = gm_u8(R(23) + 244);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(23) + 244;
            R(4) = R(28) + 20;
            R(5) = R(26) & 0xFFu;
            BL(0x801861A0u, fn_8017E7D0);
        }
    }
    R(3) = 0x80380000u;
    R(4) = 92;
    R(3) = gm_u32(LYT_ALLOCATOR_PTR);
    BL(0x801861B0u, MEMAllocFromAllocator_801D5540);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(28) + 16);
        R(4) = gm_u32(R(25) + 8);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(27) + R(0));
        R(4) = R(4) + R(0);
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(25);
            BL(0x801861D8u, hle_fn_80180780);
        }
        gm_set_u32(R(23) + 40, R(3));
    }
    NV_R(30, 0);
    gm_set_u8(R(23) + 256, R(30));
    gm_set_u32(R(23) + 252, R(30));
    R(0) = gm_u8(R(24) + 92);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x80380000u);
        R(4) = rotl32(R(0), 3) & 0x7F8u;
        R(3) = gm_u32(LYT_ALLOCATOR_PTR);
        BL(0x80186204u, MEMAllocFromAllocator_801D5540);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(23) + 252, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(24) + 92);
            NV_R(26, 0);
            gm_set_u8(R(23) + 256, R(0));
            NV_R(28, 0);
            R(0) = gm_u32(R(24) + 100);
            NV_R(29, R(24) + R(0));
            for (;;) {
                R(0) = gm_u8(R(23) + 256);
                cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(11) = R(1) + 48;
                    R(3) = R(23);
                    return;
                }
                GM_LOOP();
                R(0) = gm_u32(R(29) + 0);
                R(4) = 92;
                R(3) = gm_u32(R(23) + 252);
                NV_R(22, R(24) + R(0));
                R(0) = gm_u8(R(22) + 2);
                gm_set_u8(R(3) + R(28), R(0));
                R(0) = gm_u32(R(23) + 252);
                R(3) = R(0) + R(28);
                gm_set_u32(R(3) + 4, R(30));
                R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                BL(0x80186258u, MEMAllocFromAllocator_801D5540);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u16(R(22) + 0);
                    R(4) = gm_u32(R(25) + 8);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(0) = gm_u32(R(27) + R(0));
                    R(4) = R(4) + R(0);
                    if (!CR_BIT(ctx, 2)) {
                        R(5) = R(25);
                        BL(0x80186280u, hle_fn_80180780);
                    }
                    R(0) = gm_u32(R(23) + 252);
                    R(4) = R(0) + R(28);
                    gm_set_u32(R(4) + 4, R(3));
                }
                NV_R(29, R(29) + 4);
                NV_R(28, R(28) + 8);
                NV_R(26, R(26) + 1);
            }
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(23);
}

/* 0x801862C0 fn_801862C0 (by use) - Window's destructor
   called by: the table at 8032B524 */
static void window_dtor(GM_CTX) {
    I2_FN(0x801862C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 252);
        R(4) = VT_WINDOW;
        gm_set_u32(R(3) + 0, R(4));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, 0);
            NV_R(30, 0);
            NV_R(31, 0x80380000u);
            for (;;) {
                R(0) = gm_u8(R(27) + 256);
                cr_cmp_s(ctx, 0, (int32_t)R(29), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(0) = gm_u32(R(27) + 252);
                R(4) = 0xFFFFFFFFu;
                R(3) = R(0) + R(30);
                R(3) = gm_u32(R(3) + 4);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x8018632Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u32(R(27) + 252);
                R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                R(4) = R(0) + R(30);
                R(4) = gm_u32(R(4) + 4);
                BL(0x80186340u, fn_801D5550);
                NV_R(30, R(30) + 8);
                NV_R(29, R(29) + 1);
            }
            R(3) = 0x80380000u;
            R(4) = gm_u32(R(27) + 252);
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            BL(0x80186364u, fn_801D5550);
        }
        R(3) = gm_u32(R(27) + 40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 84);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 0);
                R(4) = 0xFFFFFFFFu;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x80186390u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 0x80380000u;
                R(4) = gm_u32(R(27) + 40);
                R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                BL(0x801863A0u, fn_801D5550);
                R(0) = 0;
                gm_set_u32(R(27) + 40, R(0));
            }
        }
        R(3) = R(27) + 244;
        BL(0x801863B0u, fn_8017E5F0);
        { uint32_t a_ = R(27); R(3) = a_ + 0xE4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = 4;
            R(4) = FN_8017E490;
            R(6) = 4;
            BL(0x801863CCu, __destroy_arr_802DCA98);
        }
        R(3) = R(27);
        R(4) = 0;
        BL(0x801863D8u, hle_fn_801837D0);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(27);
            BL(0x801863E8u, hle___dl__FPv);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(27);
}

/* 0x80186410 fn_80186410 (by use) - Window::FindMaterialByName: the content's, the frames', then the children
   called by: the table at 8032B55C */
static void window_find_material(GM_CTX) {
    I2_FN(0x80186410u);
    R(6) = gm_u32(R(3) + 40);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(6) + 4;
        BL(0x80186444u, fn_8017E530);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(27) + 40);
            R(11) = R(1) + 32;
            return;
        }
    }
    NV_R(31, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u8(R(27) + 256);
        cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, gm_u32(R(27) + 20));
                NV_R(30, R(27) + 20);
                for (;;) {
                    cr_cmp_u(ctx, 0, R(31), R(30));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0;
                        R(11) = R(1) + 32;
                        return;
                    }
                    GM_LOOP();
                    R(12) = gm_u32(R(31) - 4);
                    R(3) = R(31) - 4;
                    R(4) = R(28);
                    R(5) = 1;
                    R(12) = gm_u32(R(12) + 64);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801864D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(11) = R(1) + 32;
                        return;
                    }
                    NV_R(31, gm_u32(R(31) + 0));
                }
            }
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u32(R(27) + 252);
        R(4) = R(28);
        R(3) = R(0) + R(30);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 4;
        BL(0x80186478u, fn_8017E530);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(27) + 252);
            R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 4);
            break;
        }
        NV_R(30, R(30) + 8);
        NV_R(31, R(31) + 1);
    }
    R(11) = R(1) + 32;
}

/* 0x80186510 fn_80186510 (by use) - Window::FindAnimationLink: the frames' materials too
   called by: the table at 8032B570 */
static void window_find_animation_link(GM_CTX) {
    I2_FN(0x80186510u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80186538u, hle_fn_80184350);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0);
        NV_R(31, 0);
        for (;;) {
            R(0) = gm_u8(R(28) + 256);
            cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = 0;
                return;
            }
            GM_LOOP();
            R(0) = gm_u32(R(28) + 252);
            R(4) = R(29);
            R(3) = R(0) + R(31);
            R(3) = gm_u32(R(3) + 4);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            { ctx->lr = 0x80186570u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) return;
            NV_R(31, R(31) + 8);
            NV_R(30, R(30) + 1);
        }
    }
}

/* 0x801865C0 fn_801865C0 (by use) - Window::SetAnimationEnable: the frames' materials too
   called by: the table at 8032B574 */
static void window_set_animation_enable(GM_CTX) {
    I2_FN(0x801865C0u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u8(R(26) + 256);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = gm_u32(R(26) + 252);
        R(4) = R(27);
        R(5) = R(28);
        R(3) = R(0) + R(31);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80186614u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 8);
        NV_R(30, R(30) + 1);
    }
    R(3) = R(26);
    R(4) = R(27);
    R(5) = R(28);
    R(6) = R(29);
    BL(0x8018663Cu, hle_fn_801843D0);
    R(11) = R(1) + 32;
}

/* 0x80186660 fn_80186660 (by use) - Window::GetVtxColor
   called by: the table at 8032B540 */
static void window_get_vtx_color(GM_CTX) {
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    R(0) = gm_u32(R(4) + 228);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80186680 fn_80186680 (by use) - Window::SetVtxColor
   called by: the table at 8032B544 */
static void window_set_vtx_color(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = gm_u8(R(5) + 0);
    R(4) = R(3) + R(0);
    R(0) = gm_u8(R(5) + 1);
    gm_set_u8(R(4) + 228, R(6));
    R(3) = gm_u8(R(5) + 2);
    gm_set_u8(R(4) + 229, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(4) + 230, R(3));
    gm_set_u8(R(4) + 231, R(0));
}

/* 0x801866B0 fn_801866B0 (by use) - Window::GetVtxColorElement
   called by: the table at 8032B550 */
static void window_get_vtx_color_element(GM_CTX) {
    R(5) = R(4) & 0xFFFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(5);
    R(3) = R(3) + R(0);
    R(3) = gm_u8(R(3) + 228);
}

/* 0x801866D0 fn_801866D0 (by use) - Window::SetVtxColorElement
   called by: the table at 8032B554 */
static void window_set_vtx_color_element(GM_CTX) {
    R(6) = R(4) & 0xFFFFFFFCu;
    R(0) = R(4) & 0x3u;
    R(3) = R(3) + R(6);
    R(3) = R(3) + R(0);
    gm_set_u8(R(3) + 228, R(5));
}

/* 0x801866F0 fn_801866F0 (by use) - Window::DrawSelf: the content, then the frame (1, 4 or 8 textures)
   called by: the table at 8032B534 */
static void window_draw_self(GM_CTX) {
    I2_FN(0x801866F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x80186714u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = gm_u8(R(31) + 256);
    R(4) = R(31);
    R(6) = gm_u32(R(31) + 252);
    R(3) = R(1) + 24;
    BL(0x80186728u, hle_fn_80188440);
    R(6) = gm_u32(R(1) + 24);
    R(3) = R(31);
    R(5) = gm_u32(R(1) + 28);
    R(4) = gm_u32(R(1) + 32);
    R(0) = gm_u32(R(1) + 36);
    gm_set_u32(R(1) + 40, R(6));
    gm_set_u32(R(1) + 44, R(5));
    gm_set_u32(R(1) + 48, R(4));
    gm_set_u32(R(1) + 52, R(0));
    BL(0x80186750u, hle_fn_801845A0);
    gm_set_u32(R(1) + 16, R(3));
    R(5) = R(1) + 40;
    gm_set_u32(R(1) + 20, R(4));
    R(12) = gm_u32(R(31) + 0);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    gm_set_u32(R(1) + 12, R(4));
    R(4) = R(1) + 16;
    R(6) = gm_u8(R(31) + 206);
    ctx->ctr = R(12);
    { ctx->lr = 0x80186780u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 256);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(4) = R(1) + 16;
        R(6) = R(1) + 40;
        R(12) = gm_u32(R(12) + 112);
        R(5) = gm_u32(R(31) + 252);
        R(7) = gm_u8(R(31) + 206);
        ctx->ctr = R(12);
        { ctx->lr = 0x801867C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(4) = R(1) + 16;
            R(6) = R(1) + 40;
            R(12) = gm_u32(R(12) + 116);
            R(5) = gm_u32(R(31) + 252);
            R(7) = gm_u8(R(31) + 206);
            ctx->ctr = R(12);
            { ctx->lr = 0x801867ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 0);
                R(3) = R(31);
                R(4) = R(1) + 16;
                R(6) = R(1) + 40;
                R(12) = gm_u32(R(12) + 120);
                R(5) = gm_u32(R(31) + 252);
                R(7) = gm_u8(R(31) + 206);
                ctx->ctr = R(12);
                { ctx->lr = 0x80186814u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80186830 fn_80186830 (by use) - Window::AnimateSelf: the frames' materials too
   called by: the table at 8032B53C */
static void window_animate_self(GM_CTX) {
    I2_FN(0x80186830u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80186854u, hle_fn_801840E0);
    R(0) = gm_u8(R(29) + 207);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(30) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) return;
    }
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u8(R(29) + 256);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
        R(0) = gm_u32(R(29) + 252);
        R(3) = R(0) + R(31);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80186890u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 8);
        NV_R(30, R(30) + 1);
    }
}

/* 0x801868C0 fn_801868C0 (by use) - Window::UnbindAnimationSelf: the frames' materials too
   called by: the table at 8032B56C */
static void window_unbind_animation_self(GM_CTX) {
    I2_FN(0x801868C0u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(0) = gm_u8(R(28) + 256);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(28);
            R(4) = R(29);
            BL(0x80186930u, hle_fn_80184270);
            return;
        }
        GM_LOOP();
        R(0) = gm_u32(R(28) + 252);
        R(4) = R(29);
        R(3) = R(0) + R(31);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80186910u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 8);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80186950 fn_80186950 (by use) - Window::DrawContent
   called by: the table at 8032B588 */
static void window_draw_content(GM_CTX) {
    I2_FN(0x80186950u);
    NV_R(30, R(6));
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(4) = R(30);
    R(3) = R(3) + 228;
    BL(0x80186980u, fn_8017E870);
    R(4) = R(3);
    R(3) = gm_u32(R(27) + 40);
    R(5) = R(30);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8018699Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(27) + 245);
    NV_R(31, R(3));
    BL(0x801869A8u, fn_8017E920);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(7) = 0;
    } else {
        R(7) = R(27) + 228;
    }
    LFS(1, R(27) + 80);
    R(8) = R(30);
    LFS(4, R(29) + 8);
    R(3) = R(1) + 16;
    LFS(0, R(27) + 76);
    R(4) = R(1) + 8;
    LFS(6, R(29) + 0);
    FS(3, F(1) - F(4));
    LFS(10, R(27) + 220);
    FS(2, F(0) - F(6));
    LFS(1, R(28) + 4);
    FS(9, F(10) + F(3));
    LFS(0, R(28) + 0);
    FS(1, F(1) + F(4));
    LFS(5, R(27) + 212);
    FS(4, F(5) + F(2));
    LFS(8, R(29) + 12);
    LFS(3, R(29) + 4);
    FS(0, F(0) + F(6));
    FS(8, F(9) - F(8));
    LFS(7, R(27) + 224);
    FS(3, F(4) - F(3));
    LFS(2, R(27) + 216);
    R(6) = gm_u32(R(27) + 248);
    FS(4, F(7) + F(8));
    R(5) = gm_u8(R(27) + 245);
    FS(1, F(1) - F(10));
    FS(2, F(2) + F(3));
    STFS(R(1) + 12, 4);
    FS(0, F(0) - F(5));
    STFS(R(1) + 8, 2);
    STFS(R(1) + 16, 0);
    STFS(R(1) + 20, 1);
    BL(0x80186A44u, fn_8017EF70);
    R(11) = R(1) + 48;
}

/* 0x80186A60 fn_80186A60 (by use) - Window::DrawFrame: one texture, turned over for the other corners
   called by: the table at 8032B58C */
static void window_draw_frame(GM_CTX) {
    I2_FN(0x80186A60u);
    R(0) = 0x43300000u;
    NV_R(22, R(7));
    NV_R(19, R(3));
    NV_R(20, R(4));
    gm_set_u32(R(1) + 136, R(0));
    NV_R(24, R(5));
    NV_R(21, R(6));
    R(4) = R(22);
    gm_set_u32(R(1) + 144, R(0));
    R(3) = 0;
    BL(0x80186AA8u, fn_8017E870);
    R(4) = R(3);
    R(3) = gm_u32(R(24) + 4);
    R(5) = R(22);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80186AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(23, R(3));
    R(4) = 1;
    BL(0x80186AD0u, fn_8017E920);
    R(4) = gm_u32(R(24) + 4);
    R(3) = R(1) + 80;
    R(5) = 0;
    BL(0x80186AE0u, hle_fn_801835A0);
    R(0) = 0xFFFFFFFFu;
    NV_R(24, WINDOW_FLIPS);
    NV_R(29, 0x802F0000u);
    R(8) = gm_u8(WINDOW_FLIPS_9);
    NV_R(25, 0x802F0000u);
    R(9) = gm_u8(WINDOW_FLIPS_8);
    R(7) = 0x802F0000u;
    R(11) = gm_u8(R(24) + R(8));
    R(4) = R(24) + R(8);
    gm_set_u32(R(1) + 148, R(11));
    R(3) = R(24) + R(9);
    R(5) = gm_u8(R(24) + R(9));
    R(10) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(6) = gm_u8(R(3) + 2);
    R(12) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[2].u = ld64(base, ea_); }
    R(3) = (uint32_t)-(int32_t)R(23);
    R(6) = R(6) - R(5);
    LFS(12, F_0_5EC0);
    R(6) = R(6) ^ 0x80000000u;
    gm_set_u32(R(1) + 148, R(6));
    R(4) = gm_u8(R(4) + 4);
    NV_R(27, R(1) + 104);
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[0].u = ld64(base, ea_); }
    R(3) = R(3) |R(23);
    R(4) = R(4) - R(11);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 148, R(4));
    FS(4, F(0) - F(1));
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[0].u = ld64(base, ea_); }
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(7) = (uint32_t)(v_ >> 31); }
    gm_set_u32(R(1) + 140, R(5));
    NV_R(31, R(1) + 88);
    FS(1, F(0) - F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
    LFS(11, R(20) + 0);
    R(9) = R(1) + 56;
    gm_set_u32(R(1) + 140, R(5));
    FS(7, F(0) - F(3));
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
    FS(6, F(2) - F(3));
    LFS(10, R(20) + 4);
    NV_R(26, R(1) + 120);
    LFS(13, R(1) + 84);
    FS(5, F(0) - F(3));
    gm_set_u32(R(1) + 140, R(11));
    LFS(31, R(1) + 80);
    NV_R(28, R(1) + 112);
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
    NV_R(30, R(1) + 128);
    gm_set_u32(R(1) + 88, R(0));
    R(6) = R(27);
    LFS(9, R(21) + 4);
    FS(2, F(0) - F(3));
    gm_set_u32(R(1) + 92, R(0));
    R(8) = R(22);
    LFS(8, R(21) + 8);
    R(3) = R(1) + 72;
    gm_set_u32(R(1) + 96, R(0));
    R(4) = R(1) + 64;
    R(7) = R(31) &R(7);
    gm_set_u32(R(1) + 100, R(0));
    R(5) = 1;
    STFS(R(1) + 64, 12);
    STFS(R(1) + 68, 12);
    STFS(R(1) + 72, 11);
    STFS(R(1) + 76, 10);
    LFS(0, R(19) + 76);
    STFS(R(1) + 56, 31);
    FS(9, F(0) - F(9));
    STFS(R(1) + 60, 13);
    LFS(3, R(9) + R(10));
    LFS(0, R(9) + R(12));
    STFS(R(26) + R(10), 7);
    FS(3, F(4) * F(3));
    FS(0, F(1) * F(0));
    STFS(R(27) + R(10), 7);
    FS(1, F(9) / F(3));
    STFS(R(28) + R(12), 6);
    STFS(R(27) + R(12), 6);
    STFS(R(1) + 64, 9);
    STFS(R(1) + 68, 8);
    FS(0, F(8) / F(0));
    FS(1, F(5) + F(1));
    FS(0, F(2) + F(0));
    STFS(R(28) + R(10), 1);
    STFS(R(30) + R(10), 1);
    STFS(R(26) + R(12), 0);
    STFS(R(30) + R(12), 0);
    BL(0x80186C54u, fn_8017EF70);
    R(7) = gm_u8(WINDOW_FLIPS_13);
    R(9) = WINDOW_FLIPS_A;
    R(8) = gm_u8(WINDOW_FLIPS_12);
    R(0) = (uint32_t)-(int32_t)R(23);
    R(4) = R(9) + R(7);
    LFS(2, R(1) + 84);
    R(3) = R(0) |R(23);
    R(0) = gm_u8(R(4) + 2);
    R(6) = R(9) + R(8);
    gm_set_u32(R(1) + 148, R(0));
    R(10) = gm_u8(R(6) + 2);
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    R(3) = gm_u8(R(9) + R(8));
    R(11) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    LFS(1, R(20) + 0);
    R(12) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    LFS(0, R(19) + 76);
    R(3) = R(3) - R(10);
    LFS(7, R(21) + 4);
    R(3) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[4].u = ld64(base, ea_); }
    FS(1, F(1) + F(0));
    LFS(5, R(1) + 80);
    R(7) = R(31) &R(5);
    gm_set_u32(R(1) + 148, R(3));
    R(9) = R(1) + 40;
    FS(9, F(1) - F(7));
    R(3) = gm_u8(R(4) + 6);
    R(6) = R(27);
    LFS(8, R(20) + 4);
    R(8) = R(22);
    STFS(R(1) + 40, 5);
    R(3) = R(3) - R(0);
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[0].u = ld64(base, ea_); }
    R(4) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
    STFS(R(1) + 44, 2);
    R(3) = R(1) + 72;
    FS(3, F(0) - F(1));
    LFS(5, R(21) + 12);
    gm_set_u32(R(1) + 148, R(4));
    R(4) = R(1) + 64;
    LFS(2, R(9) + R(11));
    R(5) = 1;
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(3) * F(2));
    gm_set_u32(R(1) + 140, R(10));
    FS(1, F(0) - F(1));
    LFS(0, R(9) + R(12));
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[3].u = ld64(base, ea_); }
    FS(2, F(7) / F(2));
    STFS(R(1) + 72, 9);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[6].u = ld64(base, ea_); }
    STFS(R(1) + 76, 8);
    STFS(R(1) + 64, 7);
    LFS(7, R(19) + 80);
    FS(7, F(7) - F(5));
    gm_set_u32(R(1) + 140, R(10));
    FS(0, F(1) * F(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[1].u = ld64(base, ea_); }
    FS(5, F(3) - F(6));
    FS(4, F(4) - F(6));
    STFS(R(30) + R(11), 5);
    FS(3, F(1) - F(6));
    FS(0, F(7) / F(0));
    gm_set_u32(R(1) + 140, R(0));
    STFS(R(28) + R(11), 5);
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[1].u = ld64(base, ea_); }
    STFS(R(27) + R(12), 4);
    STFS(R(28) + R(12), 4);
    FS(1, F(1) - F(6));
    STFS(R(1) + 48, 9);
    FS(2, F(3) + F(2));
    STFS(R(1) + 52, 8);
    FS(0, F(1) + F(0));
    STFS(R(27) + R(11), 2);
    STFS(R(26) + R(11), 2);
    STFS(R(30) + R(12), 0);
    STFS(R(1) + 68, 7);
    STFS(R(26) + R(12), 0);
    BL(0x80186D98u, fn_8017EF70);
    R(7) = gm_u8(WINDOW_FLIPS_31);
    R(4) = WINDOW_FLIPS_28;
    R(0) = (uint32_t)-(int32_t)R(23);
    R(8) = gm_u8(WINDOW_FLIPS_30);
    R(6) = R(4) + R(7);
    LFS(11, R(1) + 84);
    R(3) = R(0) |R(23);
    R(0) = gm_u8(R(6) + 6);
    R(4) = R(4) + R(8);
    gm_set_u32(R(1) + 148, R(0));
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    R(10) = gm_u8(R(4) + 6);
    R(3) = gm_u8(R(4) + 4);
    R(11) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    LFS(1, R(20) + 4);
    R(12) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    R(4) = R(3) - R(10);
    LFS(0, R(19) + 80);
    R(3) = gm_u8(R(6) + 2);
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[2].u = ld64(base, ea_); }
    FS(0, F(1) + F(0));
    LFS(8, R(21) + 12);
    R(3) = R(3) - R(0);
    gm_set_u32(R(1) + 148, R(4));
    R(3) = R(3) ^ 0x80000000u;
    FS(9, F(0) - F(8));
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[0].u = ld64(base, ea_); }
    R(7) = R(31) &R(5);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
    R(9) = R(1) + 24;
    gm_set_u32(R(1) + 148, R(3));
    LFS(12, R(1) + 80);
    FS(3, F(0) - F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[0].u = ld64(base, ea_); }
    R(6) = R(27);
    LFS(4, R(20) + 0);
    R(8) = R(22);
    LFS(5, R(21) + 0);
    STFS(R(1) + 76, 9);
    FS(1, F(0) - F(1));
    FS(10, F(4) + F(5));
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[6].u = ld64(base, ea_); }
    STFS(R(1) + 24, 12);
    R(3) = R(1) + 72;
    FS(4, F(2) - F(6));
    STFS(R(1) + 72, 10);
    R(4) = R(1) + 64;
    R(5) = 1;
    LFS(0, R(19) + 76);
    STFS(R(1) + 28, 11);
    FS(7, F(0) - F(5));
    gm_set_u32(R(1) + 140, R(10));
    LFS(2, R(9) + R(11));
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(3) * F(2));
    STFS(R(1) + 32, 10);
    FS(5, F(0) - F(6));
    LFS(0, R(9) + R(12));
    gm_set_u32(R(1) + 140, R(10));
    FS(0, F(1) * F(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[3].u = ld64(base, ea_); }
    FS(2, F(7) / F(2));
    STFS(R(28) + R(11), 5);
    gm_set_u32(R(1) + 140, R(0));
    STFS(R(30) + R(11), 5);
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[1].u = ld64(base, ea_); }
    STFS(R(26) + R(12), 4);
    FS(3, F(3) - F(6));
    STFS(R(30) + R(12), 4);
    FS(0, F(8) / F(0));
    STFS(R(1) + 36, 9);
    STFS(R(1) + 64, 7);
    STFS(R(1) + 68, 8);
    FS(2, F(3) + F(2));
    FS(1, F(1) - F(6));
    STFS(R(26) + R(11), 2);
    STFS(R(27) + R(11), 2);
    FS(0, F(1) + F(0));
    STFS(R(28) + R(12), 0);
    STFS(R(27) + R(12), 0);
    BL(0x80186EE0u, fn_8017EF70);
    R(6) = gm_u8(WINDOW_FLIPS_1D);
    R(8) = WINDOW_FLIPS_14;
    LFS(9, R(20) + 0);
    R(0) = (uint32_t)-(int32_t)R(23);
    R(7) = gm_u8(WINDOW_FLIPS_1C);
    R(4) = R(8) + R(6);
    R(3) = R(0) |R(23);
    R(0) = gm_u8(R(4) + 4);
    R(4) = R(8) + R(7);
    gm_set_u32(R(1) + 148, R(0));
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    R(9) = gm_u8(R(4) + 4);
    R(3) = gm_u8(R(4) + 6);
    R(10) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[2].u = ld64(base, ea_); }
    R(7) = R(31) &R(5);
    R(4) = R(3) - R(9);
    R(3) = gm_u8(R(8) + R(6));
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(R(1) + 148, R(4));
    LFS(10, R(1) + 84);
    R(3) = R(3) - R(0);
    LFS(6, R(1) + 80);
    R(11) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    STFS(R(1) + 8, 6);
    R(12) = R(1) + 8;
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[0].u = ld64(base, ea_); }
    R(3) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[1].u = ld64(base, ea_); }
    R(6) = R(27);
    gm_set_u32(R(1) + 148, R(3));
    R(8) = R(22);
    FS(3, F(0) - F(1));
    LFS(5, R(21) + 0);
    { uint32_t ea_ = (uint32_t)(R(1) + 144); ctx->f[0].u = ld64(base, ea_); }
    R(3) = R(1) + 72;
    LFS(4, R(20) + 4);
    R(4) = R(1) + 64;
    LFS(7, R(21) + 8);
    FS(1, F(0) - F(1));
    STFS(R(1) + 12, 10);
    R(5) = 1;
    FS(8, F(4) + F(7));
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[6].u = ld64(base, ea_); }
    LFS(0, R(12) + R(11));
    FS(4, F(2) - F(6));
    LFS(2, R(12) + R(10));
    STFS(R(1) + 72, 9);
    FS(2, F(3) * F(2));
    gm_set_u32(R(1) + 140, R(9));
    FS(0, F(1) * F(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[3].u = ld64(base, ea_); }
    FS(2, F(5) / F(2));
    STFS(R(1) + 76, 8);
    STFS(R(1) + 64, 5);
    LFS(5, R(19) + 80);
    gm_set_u32(R(1) + 140, R(9));
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[1].u = ld64(base, ea_); }
    FS(7, F(5) - F(7));
    gm_set_u32(R(1) + 140, R(0));
    FS(5, F(3) - F(6));
    FS(3, F(1) - F(6));
    { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[1].u = ld64(base, ea_); }
    STFS(R(27) + R(10), 5);
    FS(0, F(7) / F(0));
    STFS(R(26) + R(10), 5);
    STFS(R(30) + R(11), 4);
    STFS(R(26) + R(11), 4);
    STFS(R(1) + 16, 9);
    STFS(R(1) + 20, 8);
    FS(2, F(3) + F(2));
    STFS(R(1) + 68, 7);
    FS(1, F(1) - F(6));
    STFS(R(30) + R(10), 2);
    STFS(R(28) + R(10), 2);
    FS(0, F(1) + F(0));
    STFS(R(27) + R(11), 0);
    STFS(R(28) + R(11), 0);
    BL(0x8018701Cu, fn_8017EF70);
    R(11) = R(1) + 208;
}

/* 0x80187040 fn_80187040 (by use) - Window::DrawFrame4: a texture for each corner
   called by: the table at 8032B590 */
static void window_draw_frame4(GM_CTX) {
    I2_FN(0x80187040u);
    R(8) = 0x802F0000u;
    R(0) = 0xFFFFFFFFu;
    LFS(0, F_0_5EC0);
    R(8) = 0x43300000u;
    NV_R(21, R(7));
    gm_set_u32(R(1) + 160, R(8));
    NV_R(17, R(3));
    NV_R(18, R(4));
    gm_set_u32(R(1) + 168, R(8));
    NV_R(19, R(5));
    NV_R(20, R(6));
    R(4) = R(21);
    gm_set_u32(R(1) + 112, R(0));
    R(3) = 0;
    gm_set_u32(R(1) + 116, R(0));
    gm_set_u32(R(1) + 120, R(0));
    gm_set_u32(R(1) + 124, R(0));
    STFS(R(1) + 96, 0);
    STFS(R(1) + 100, 0);
    BL(0x801870A4u, fn_8017E870);
    NV_R(23, R(3));
    R(3) = gm_u32(R(19) + 4);
    R(4) = R(23);
    R(5) = R(21);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x801870C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(18) + 0);
    NV_R(22, R(3));
    LFS(0, R(18) + 4);
    R(3) = R(1) + 88;
    STFS(R(1) + 104, 1);
    R(5) = 0;
    LFS(1, R(20) + 4);
    STFS(R(1) + 108, 0);
    LFS(0, R(20) + 8);
    LFS(2, R(17) + 76);
    NV_R(16, gm_u8(R(19) + 0));
    FS(1, F(2) - F(1));
    STFS(R(1) + 100, 0);
    R(4) = gm_u32(R(19) + 4);
    STFS(R(1) + 96, 1);
    BL(0x80187104u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    NV_R(29, 0x802F0000u);
    LFS(2, R(1) + 92);
    NV_R(24, WINDOW_FLIPS);
    LFS(3, R(1) + 88);
    R(4) = R(24) + R(0);
    NV_R(25, 0x802F0000u);
    R(0) = gm_u8(R(4) + 9);
    R(5) = R(1) + 56;
    R(3) = gm_u8(R(4) + 8);
    NV_R(26, R(1) + 144);
    R(6) = gm_u8(R(4) + R(0));
    R(10) = R(4) + R(0);
    { uint32_t ea_ = R(4) + R(3); R(7) = ld8(base, ea_); R(4) = ea_; }
    R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(1) + 172, R(6));
    R(8) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(0) = gm_u8(R(4) + 2);
    NV_R(27, R(1) + 128);
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[1].u = ld64(base, ea_); }
    NV_R(28, R(1) + 136);
    R(3) = R(0) - R(7);
    R(0) = gm_u8(R(10) + 4);
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(R(1) + 172, R(3));
    R(0) = R(0) - R(6);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[0].u = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    NV_R(30, R(1) + 152);
    STFS(R(1) + 56, 3);
    FS(4, F(0) - F(5));
    FS(6, F(1) - F(8));
    LFS(3, R(1) + 96);
    STFS(R(1) + 60, 2);
    R(3) = R(22);
    LFS(0, R(1) + 100);
    gm_set_u32(R(1) + 172, R(0));
    LFS(1, R(5) + R(8));
    R(4) = 1;
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[2].u = ld64(base, ea_); }
    FS(4, F(4) * F(1));
    LFS(1, R(5) + R(9));
    FS(2, F(2) - F(5));
    gm_set_u32(R(1) + 164, R(7));
    FS(4, F(3) / F(4));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[7].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 164, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[5].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 164, R(6));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[3].u = ld64(base, ea_); }
    FS(1, F(2) * F(1));
    FS(7, F(7) - F(8));
    FS(2, F(5) - F(8));
    FS(0, F(0) / F(1));
    STFS(R(26) + R(8), 7);
    STFS(R(27) + R(8), 7);
    STFS(R(28) + R(9), 6);
    STFS(R(27) + R(9), 6);
    FS(2, F(2) + F(4));
    FS(1, F(3) - F(8));
    STFS(R(28) + R(8), 2);
    STFS(R(30) + R(8), 2);
    FS(0, F(1) + F(0));
    STFS(R(26) + R(9), 0);
    STFS(R(30) + R(9), 0);
    BL(0x80187218u, fn_8017E920);
    R(0) = (uint32_t)-(int32_t)R(22);
    NV_R(31, R(1) + 112);
    R(0) = R(0) |R(22);
    R(6) = R(27);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    R(8) = R(21);
    R(3) = R(1) + 104;
    R(4) = R(1) + 96;
    R(7) = R(31) &R(0);
    R(5) = 1;
    BL(0x80187244u, fn_8017EF70);
    R(3) = gm_u32(R(19) + 12);
    R(4) = R(23);
    R(5) = R(21);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80187260u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(18) + 0);
    NV_R(22, R(3));
    LFS(0, R(17) + 76);
    R(3) = R(1) + 80;
    LFS(3, R(18) + 4);
    R(5) = 0;
    FS(2, F(2) + F(0));
    LFS(1, R(20) + 4);
    STFS(R(1) + 108, 3);
    LFS(0, R(20) + 12);
    FS(2, F(2) - F(1));
    STFS(R(1) + 96, 1);
    NV_R(16, gm_u8(R(19) + 8));
    STFS(R(1) + 104, 2);
    R(4) = gm_u32(R(19) + 12);
    LFS(1, R(17) + 80);
    STFS(R(1) + 48, 2);
    FS(0, F(1) - F(0));
    STFS(R(1) + 52, 3);
    STFS(R(1) + 100, 0);
    BL(0x801872B4u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    LFS(1, R(1) + 80);
    LFS(0, R(1) + 84);
    R(8) = R(1) + 40;
    STFS(R(1) + 40, 1);
    R(3) = R(22);
    R(12) = R(24) + R(0);
    STFS(R(1) + 44, 0);
    R(7) = gm_u8(R(12) + 9);
    R(4) = 1;
    R(9) = gm_u8(R(12) + 8);
    R(11) = R(12) + R(7);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    R(10) = gm_u8(R(11) + 2);
    R(6) = R(12) + R(9);
    R(0) = gm_u8(R(6) + 2);
    R(6) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(1) + 172, R(10));
    R(5) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(7) = gm_u8(R(12) + R(9));
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[1].u = ld64(base, ea_); }
    R(9) = R(7) - R(0);
    R(7) = gm_u8(R(11) + 6);
    R(9) = R(9) ^ 0x80000000u;
    gm_set_u32(R(1) + 172, R(9));
    R(7) = R(7) - R(10);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[0].u = ld64(base, ea_); }
    R(7) = R(7) ^ 0x80000000u;
    FS(6, F(1) - F(8));
    gm_set_u32(R(1) + 164, R(0));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(5));
    gm_set_u32(R(1) + 172, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[7].u = ld64(base, ea_); }
    FS(4, F(2) * F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[0].u = ld64(base, ea_); }
    LFS(3, R(1) + 96);
    FS(7, F(7) - F(8));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(6));
    FS(3, F(3) / F(4));
    LFS(0, R(1) + 100);
    gm_set_u32(R(1) + 164, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[4].u = ld64(base, ea_); }
    STFS(R(30) + R(5), 7);
    STFS(R(28) + R(5), 7);
    FS(1, F(2) * F(1));
    gm_set_u32(R(1) + 164, R(10));
    FS(4, F(4) - F(8));
    STFS(R(27) + R(6), 6);
    FS(0, F(0) / F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[2].u = ld64(base, ea_); }
    STFS(R(28) + R(6), 6);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(8));
    STFS(R(27) + R(5), 3);
    STFS(R(26) + R(5), 3);
    FS(0, F(1) + F(0));
    STFS(R(30) + R(6), 0);
    STFS(R(26) + R(6), 0);
    BL(0x801873ACu, fn_8017E920);
    R(0) = (uint32_t)-(int32_t)R(22);
    R(6) = R(27);
    R(0) = R(0) |R(22);
    R(8) = R(21);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    R(3) = R(1) + 104;
    R(4) = R(1) + 96;
    R(5) = 1;
    R(7) = R(31) &R(0);
    BL(0x801873D4u, fn_8017EF70);
    R(3) = gm_u32(R(19) + 28);
    R(4) = R(23);
    R(5) = R(21);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x801873F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(18) + 4);
    NV_R(22, R(3));
    LFS(0, R(17) + 80);
    R(3) = R(1) + 72;
    LFS(2, R(20) + 12);
    R(5) = 0;
    FS(3, F(1) + F(0));
    LFS(0, R(18) + 0);
    LFS(1, R(20) + 0);
    NV_R(16, gm_u8(R(19) + 24));
    FS(3, F(3) - F(2));
    R(4) = gm_u32(R(19) + 28);
    FS(4, F(0) + F(1));
    STFS(R(1) + 108, 3);
    STFS(R(1) + 104, 4);
    LFS(0, R(17) + 76);
    STFS(R(1) + 32, 4);
    FS(0, F(0) - F(1));
    STFS(R(1) + 36, 3);
    STFS(R(1) + 96, 0);
    STFS(R(1) + 100, 2);
    BL(0x80187448u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    LFS(1, R(1) + 72);
    LFS(0, R(1) + 76);
    R(8) = R(1) + 24;
    STFS(R(1) + 24, 1);
    R(3) = R(22);
    R(5) = R(24) + R(0);
    STFS(R(1) + 28, 0);
    R(6) = gm_u8(R(5) + 9);
    R(4) = 1;
    R(0) = gm_u8(R(5) + 8);
    R(11) = R(5) + R(6);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    R(10) = gm_u8(R(11) + 6);
    R(7) = R(5) + R(0);
    gm_set_u32(R(1) + 172, R(10));
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u8(R(7) + 6);
    R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(7) = gm_u8(R(7) + 4);
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[1].u = ld64(base, ea_); }
    R(9) = R(7) - R(0);
    R(7) = gm_u8(R(11) + 2);
    R(9) = R(9) ^ 0x80000000u;
    gm_set_u32(R(1) + 172, R(9));
    R(7) = R(7) - R(10);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[0].u = ld64(base, ea_); }
    R(7) = R(7) ^ 0x80000000u;
    FS(6, F(1) - F(8));
    gm_set_u32(R(1) + 164, R(0));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(5));
    gm_set_u32(R(1) + 172, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[7].u = ld64(base, ea_); }
    FS(4, F(2) * F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[0].u = ld64(base, ea_); }
    LFS(3, R(1) + 96);
    FS(7, F(7) - F(8));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(6));
    FS(3, F(3) / F(4));
    LFS(0, R(1) + 100);
    gm_set_u32(R(1) + 164, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[4].u = ld64(base, ea_); }
    STFS(R(28) + R(5), 7);
    STFS(R(30) + R(5), 7);
    FS(1, F(2) * F(1));
    gm_set_u32(R(1) + 164, R(10));
    FS(4, F(4) - F(8));
    STFS(R(26) + R(6), 6);
    FS(0, F(0) / F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[2].u = ld64(base, ea_); }
    STFS(R(30) + R(6), 6);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(8));
    STFS(R(26) + R(5), 3);
    STFS(R(27) + R(5), 3);
    FS(0, F(1) + F(0));
    STFS(R(28) + R(6), 0);
    STFS(R(27) + R(6), 0);
    BL(0x80187540u, fn_8017E920);
    R(0) = (uint32_t)-(int32_t)R(22);
    R(6) = R(27);
    R(0) = R(0) |R(22);
    R(8) = R(21);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    R(3) = R(1) + 104;
    R(4) = R(1) + 96;
    R(5) = 1;
    R(7) = R(31) &R(0);
    BL(0x80187568u, fn_8017EF70);
    R(3) = gm_u32(R(19) + 20);
    R(4) = R(23);
    R(5) = R(21);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80187584u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(18) + 4);
    NV_R(22, R(3));
    LFS(1, R(20) + 8);
    R(3) = R(1) + 64;
    LFS(3, R(18) + 0);
    R(5) = 0;
    FS(2, F(0) + F(1));
    LFS(0, R(20) + 0);
    STFS(R(1) + 104, 3);
    NV_R(18, gm_u8(R(19) + 16));
    STFS(R(1) + 108, 2);
    R(4) = gm_u32(R(19) + 20);
    STFS(R(1) + 96, 0);
    LFS(0, R(17) + 80);
    STFS(R(1) + 16, 3);
    FS(0, F(0) - F(1));
    STFS(R(1) + 20, 2);
    STFS(R(1) + 100, 0);
    BL(0x801875D0u, hle_fn_801835A0);
    R(0) = (int32_t)R(18) * 10;
    LFS(0, R(1) + 64);
    LFS(1, R(1) + 68);
    R(5) = R(1) + 8;
    STFS(R(1) + 8, 0);
    R(3) = R(22);
    R(10) = R(24) + R(0);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    R(9) = gm_u8(R(10) + 9);
    R(4) = 1;
    R(8) = gm_u8(R(10) + 8);
    R(6) = R(10) + R(9);
    R(0) = gm_u8(R(10) + R(9));
    R(7) = gm_u8(R(6) + 4);
    R(6) = R(10) + R(8);
    gm_set_u32(R(1) + 172, R(7));
    R(10) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(8) = gm_u8(R(6) + 4);
    R(0) = R(0) - R(7);
    R(6) = gm_u8(R(6) + 6);
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[0].u = ld64(base, ea_); }
    R(9) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(6) = R(6) - R(8);
    STFS(R(1) + 12, 1);
    R(6) = R(6) ^ 0x80000000u;
    FS(6, F(0) - F(8));
    gm_set_u32(R(1) + 172, R(6));
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[0].u = ld64(base, ea_); }
    LFS(2, R(5) + R(10));
    FS(4, F(0) - F(5));
    gm_set_u32(R(1) + 172, R(0));
    LFS(3, R(1) + 96);
    { uint32_t ea_ = (uint32_t)(R(1) + 168); ctx->f[0].u = ld64(base, ea_); }
    FS(4, F(4) * F(2));
    LFS(1, R(5) + R(9));
    FS(2, F(0) - F(5));
    gm_set_u32(R(1) + 164, R(8));
    LFS(0, R(1) + 100);
    FS(4, F(3) / F(4));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[7].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 164, R(8));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[5].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 164, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 160); ctx->f[3].u = ld64(base, ea_); }
    FS(1, F(2) * F(1));
    FS(7, F(7) - F(8));
    FS(2, F(5) - F(8));
    FS(0, F(0) / F(1));
    STFS(R(27) + R(10), 7);
    STFS(R(26) + R(10), 7);
    STFS(R(30) + R(9), 6);
    STFS(R(26) + R(9), 6);
    FS(2, F(2) + F(4));
    FS(1, F(3) - F(8));
    STFS(R(30) + R(10), 2);
    STFS(R(28) + R(10), 2);
    FS(0, F(1) + F(0));
    STFS(R(27) + R(9), 0);
    STFS(R(28) + R(9), 0);
    BL(0x801876C8u, fn_8017E920);
    R(0) = (uint32_t)-(int32_t)R(22);
    R(6) = R(27);
    R(0) = R(0) |R(22);
    R(8) = R(21);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    R(3) = R(1) + 104;
    R(4) = R(1) + 96;
    R(5) = 1;
    R(7) = R(31) &R(0);
    BL(0x801876F0u, fn_8017EF70);
    R(11) = R(1) + 240;
}

/* 0x80187710 fn_80187710 (by use) - Window::DrawFrame8: the corners and the sides
   called by: the table at 8032B594 */
static void window_draw_frame8(GM_CTX) {
    I2_FN(0x80187710u);
    R(8) = 0x802F0000u;
    R(0) = 0xFFFFFFFFu;
    LFS(0, F_0_5EC0);
    R(8) = 0x43300000u;
    NV_R(31, R(7));
    gm_set_u32(R(1) + 312, R(8));
    NV_R(27, R(3));
    NV_R(28, R(4));
    gm_set_u32(R(1) + 320, R(8));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = R(31);
    gm_set_u32(R(1) + 264, R(0));
    R(3) = 0;
    gm_set_u32(R(1) + 268, R(0));
    gm_set_u32(R(1) + 272, R(0));
    gm_set_u32(R(1) + 276, R(0));
    STFS(R(1) + 256, 0);
    STFS(R(1) + 260, 0);
    BL(0x80187774u, fn_8017E870);
    NV_R(18, R(3));
    R(3) = gm_u32(R(29) + 4);
    R(4) = R(18);
    R(5) = R(31);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80187794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 8);
    NV_R(17, R(3));
    LFS(0, R(30) + 0);
    R(3) = R(1) + 240;
    STFS(R(1) + 248, 0);
    R(5) = 0;
    NV_R(16, gm_u8(R(29) + 0));
    STFS(R(1) + 252, 1);
    R(4) = gm_u32(R(29) + 4);
    STFS(R(1) + 256, 0);
    STFS(R(1) + 260, 1);
    BL(0x801877C4u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    NV_R(24, 0x802F0000u);
    LFS(2, R(1) + 244);
    NV_R(19, WINDOW_FLIPS);
    LFS(3, R(1) + 240);
    R(4) = R(19) + R(0);
    NV_R(20, 0x802F0000u);
    R(0) = gm_u8(R(4) + 9);
    R(5) = R(1) + 64;
    R(3) = gm_u8(R(4) + 8);
    NV_R(21, R(1) + 296);
    R(6) = gm_u8(R(4) + R(0));
    R(10) = R(4) + R(0);
    { uint32_t ea_ = R(4) + R(3); R(7) = ld8(base, ea_); R(4) = ea_; }
    R(9) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(1) + 324, R(6));
    R(8) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(0) = gm_u8(R(4) + 2);
    NV_R(22, R(1) + 280);
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
    NV_R(23, R(1) + 288);
    R(3) = R(0) - R(7);
    R(0) = gm_u8(R(10) + 4);
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(R(1) + 324, R(3));
    R(0) = R(0) - R(6);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    NV_R(25, R(1) + 304);
    STFS(R(1) + 64, 3);
    FS(4, F(0) - F(5));
    FS(6, F(1) - F(8));
    LFS(3, R(1) + 256);
    STFS(R(1) + 68, 2);
    R(3) = R(17);
    LFS(0, R(1) + 260);
    gm_set_u32(R(1) + 324, R(0));
    LFS(1, R(5) + R(8));
    R(4) = 1;
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[2].u = ld64(base, ea_); }
    FS(4, F(4) * F(1));
    LFS(1, R(5) + R(9));
    FS(2, F(2) - F(5));
    gm_set_u32(R(1) + 316, R(7));
    FS(4, F(3) / F(4));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 316, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 316, R(6));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
    FS(1, F(2) * F(1));
    FS(7, F(7) - F(8));
    FS(2, F(5) - F(8));
    FS(0, F(0) / F(1));
    STFS(R(21) + R(8), 7);
    STFS(R(22) + R(8), 7);
    STFS(R(23) + R(9), 6);
    STFS(R(22) + R(9), 6);
    FS(2, F(2) + F(4));
    FS(1, F(3) - F(8));
    STFS(R(23) + R(8), 2);
    STFS(R(25) + R(8), 2);
    FS(0, F(1) + F(0));
    STFS(R(21) + R(9), 0);
    STFS(R(25) + R(9), 0);
    BL(0x801878D8u, fn_8017E920);
    R(0) = (uint32_t)-(int32_t)R(17);
    NV_R(26, R(1) + 264);
    R(0) = R(0) |R(17);
    R(3) = R(28);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    R(6) = R(22);
    R(8) = R(31);
    R(4) = R(1) + 256;
    R(7) = R(26) &R(0);
    R(5) = 1;
    BL(0x80187904u, fn_8017EF70);
    R(3) = gm_u32(R(29) + 52);
    R(4) = R(18);
    R(5) = R(31);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80187920u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(27) + 76);
    NV_R(17, R(3));
    LFS(0, R(30) + 0);
    R(3) = R(1) + 224;
    LFS(2, R(30) + 8);
    R(5) = 0;
    FS(1, F(1) - F(0));
    LFS(0, R(30) + 4);
    STFS(R(1) + 236, 2);
    NV_R(16, gm_u8(R(29) + 48));
    FS(0, F(1) - F(0));
    STFS(R(1) + 260, 2);
    R(4) = gm_u32(R(29) + 52);
    STFS(R(1) + 232, 0);
    STFS(R(1) + 256, 0);
    BL(0x80187960u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    LFS(1, R(1) + 224);
    LFS(0, R(1) + 228);
    R(9) = R(1) + 56;
    STFS(R(1) + 56, 1);
    R(3) = R(17);
    R(6) = R(19) + R(0);
    STFS(R(1) + 60, 0);
    R(7) = gm_u8(R(6) + 9);
    R(4) = 1;
    R(5) = gm_u8(R(6) + 8);
    R(0) = gm_u8(R(6) + R(7));
    R(8) = R(6) + R(7);
    R(10) = R(6) + R(5);
    gm_set_u32(R(1) + 324, R(0));
    R(6) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = gm_u8(R(10) + 0);
    R(10) = gm_u8(R(10) + 2);
    R(7) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
    R(10) = R(10) - R(5);
    R(8) = gm_u8(R(8) + 4);
    R(10) = R(10) ^ 0x80000000u;
    gm_set_u32(R(1) + 324, R(10));
    R(8) = R(8) - R(0);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    R(8) = R(8) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 324, R(8));
    FS(2, F(0) - F(5));
    FS(6, F(1) - F(8));
    LFS(1, R(9) + R(6));
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    FS(4, F(2) * F(1));
    LFS(3, R(1) + 256);
    FS(2, F(0) - F(5));
    LFS(1, R(9) + R(7));
    FS(3, F(3) / F(4));
    LFS(0, R(1) + 260);
    gm_set_u32(R(1) + 316, R(5));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 316, R(5));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[4].u = ld64(base, ea_); }
    FS(1, F(2) * F(1));
    gm_set_u32(R(1) + 316, R(0));
    FS(7, F(7) - F(8));
    FS(4, F(4) - F(8));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[2].u = ld64(base, ea_); }
    FS(0, F(0) / F(1));
    STFS(R(21) + R(6), 7);
    STFS(R(22) + R(6), 7);
    STFS(R(23) + R(7), 6);
    STFS(R(22) + R(7), 6);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(8));
    STFS(R(23) + R(6), 3);
    STFS(R(25) + R(6), 3);
    FS(0, F(1) + F(0));
    STFS(R(21) + R(7), 0);
    STFS(R(25) + R(7), 0);
    BL(0x80187A58u, fn_8017E920);
    LFS(1, R(28) + 0);
    R(0) = (uint32_t)-(int32_t)R(17);
    LFS(0, R(30) + 0);
    R(0) = R(0) |R(17);
    LFS(2, R(28) + 4);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    FS(0, F(1) + F(0));
    STFS(R(1) + 220, 2);
    R(6) = R(22);
    R(8) = R(31);
    STFS(R(1) + 216, 0);
    R(7) = R(26) &R(0);
    R(3) = R(1) + 216;
    R(4) = R(1) + 256;
    R(5) = 1;
    BL(0x80187A98u, fn_8017EF70);
    R(3) = gm_u32(R(29) + 12);
    R(4) = R(18);
    R(5) = R(31);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80187AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 8);
    NV_R(17, R(3));
    LFS(0, R(30) + 4);
    R(3) = R(1) + 200;
    STFS(R(1) + 208, 0);
    R(5) = 0;
    NV_R(16, gm_u8(R(29) + 8));
    STFS(R(1) + 212, 1);
    R(4) = gm_u32(R(29) + 12);
    STFS(R(1) + 256, 0);
    STFS(R(1) + 260, 1);
    BL(0x80187AE4u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    LFS(1, R(1) + 200);
    LFS(0, R(1) + 204);
    R(8) = R(1) + 48;
    STFS(R(1) + 48, 1);
    R(3) = R(17);
    R(12) = R(19) + R(0);
    STFS(R(1) + 52, 0);
    R(7) = gm_u8(R(12) + 9);
    R(4) = 1;
    R(9) = gm_u8(R(12) + 8);
    R(11) = R(12) + R(7);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    R(10) = gm_u8(R(11) + 2);
    R(6) = R(12) + R(9);
    R(0) = gm_u8(R(6) + 2);
    R(6) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(1) + 324, R(10));
    R(5) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(7) = gm_u8(R(12) + R(9));
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
    R(9) = R(7) - R(0);
    R(7) = gm_u8(R(11) + 6);
    R(9) = R(9) ^ 0x80000000u;
    gm_set_u32(R(1) + 324, R(9));
    R(7) = R(7) - R(10);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    R(7) = R(7) ^ 0x80000000u;
    FS(6, F(1) - F(8));
    gm_set_u32(R(1) + 316, R(0));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(5));
    gm_set_u32(R(1) + 324, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
    FS(4, F(2) * F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    LFS(3, R(1) + 256);
    FS(7, F(7) - F(8));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(6));
    FS(3, F(3) / F(4));
    LFS(0, R(1) + 260);
    gm_set_u32(R(1) + 316, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[4].u = ld64(base, ea_); }
    STFS(R(25) + R(5), 7);
    STFS(R(23) + R(5), 7);
    FS(1, F(2) * F(1));
    gm_set_u32(R(1) + 316, R(10));
    FS(4, F(4) - F(8));
    STFS(R(22) + R(6), 6);
    FS(0, F(0) / F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[2].u = ld64(base, ea_); }
    STFS(R(23) + R(6), 6);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(8));
    STFS(R(22) + R(5), 3);
    STFS(R(21) + R(5), 3);
    FS(0, F(1) + F(0));
    STFS(R(25) + R(6), 0);
    STFS(R(21) + R(6), 0);
    BL(0x80187BDCu, fn_8017E920);
    LFS(1, R(28) + 0);
    R(0) = (uint32_t)-(int32_t)R(17);
    LFS(0, R(27) + 76);
    R(0) = R(0) |R(17);
    LFS(2, R(28) + 4);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    FS(1, F(1) + F(0));
    LFS(0, R(30) + 4);
    STFS(R(1) + 196, 2);
    R(6) = R(22);
    R(8) = R(31);
    R(7) = R(26) &R(0);
    FS(0, F(1) - F(0));
    R(3) = R(1) + 192;
    R(4) = R(1) + 256;
    R(5) = 1;
    STFS(R(1) + 192, 0);
    BL(0x80187C24u, fn_8017EF70);
    R(3) = gm_u32(R(29) + 44);
    R(4) = R(18);
    R(5) = R(31);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80187C40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(27) + 80);
    NV_R(17, R(3));
    LFS(0, R(30) + 8);
    R(3) = R(1) + 176;
    LFS(2, R(30) + 4);
    R(5) = 0;
    FS(1, F(1) - F(0));
    LFS(0, R(30) + 12);
    STFS(R(1) + 184, 2);
    NV_R(16, gm_u8(R(29) + 40));
    FS(0, F(1) - F(0));
    STFS(R(1) + 256, 2);
    R(4) = gm_u32(R(29) + 44);
    STFS(R(1) + 188, 0);
    STFS(R(1) + 260, 0);
    BL(0x80187C80u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    LFS(1, R(1) + 176);
    LFS(0, R(1) + 180);
    R(8) = R(1) + 40;
    STFS(R(1) + 40, 1);
    R(3) = R(17);
    R(12) = R(19) + R(0);
    STFS(R(1) + 44, 0);
    R(7) = gm_u8(R(12) + 9);
    R(4) = 1;
    R(9) = gm_u8(R(12) + 8);
    R(11) = R(12) + R(7);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    R(10) = gm_u8(R(11) + 2);
    R(6) = R(12) + R(9);
    R(0) = gm_u8(R(6) + 2);
    R(6) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(1) + 324, R(10));
    R(5) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(7) = gm_u8(R(12) + R(9));
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
    R(9) = R(7) - R(0);
    R(7) = gm_u8(R(11) + 6);
    R(9) = R(9) ^ 0x80000000u;
    gm_set_u32(R(1) + 324, R(9));
    R(7) = R(7) - R(10);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    R(7) = R(7) ^ 0x80000000u;
    FS(6, F(1) - F(8));
    gm_set_u32(R(1) + 316, R(0));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(5));
    gm_set_u32(R(1) + 324, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
    FS(4, F(2) * F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    LFS(3, R(1) + 256);
    FS(7, F(7) - F(8));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(6));
    FS(3, F(3) / F(4));
    LFS(0, R(1) + 260);
    gm_set_u32(R(1) + 316, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[4].u = ld64(base, ea_); }
    STFS(R(25) + R(5), 7);
    STFS(R(23) + R(5), 7);
    FS(1, F(2) * F(1));
    gm_set_u32(R(1) + 316, R(10));
    FS(4, F(4) - F(8));
    STFS(R(22) + R(6), 6);
    FS(0, F(0) / F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[2].u = ld64(base, ea_); }
    STFS(R(23) + R(6), 6);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(8));
    STFS(R(22) + R(5), 3);
    STFS(R(21) + R(5), 3);
    FS(0, F(1) + F(0));
    STFS(R(25) + R(6), 0);
    STFS(R(21) + R(6), 0);
    BL(0x80187D78u, fn_8017E920);
    LFS(1, R(28) + 0);
    R(0) = (uint32_t)-(int32_t)R(17);
    LFS(0, R(27) + 76);
    R(0) = R(0) |R(17);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    LFS(3, R(28) + 4);
    FS(1, F(1) + F(0));
    LFS(2, R(30) + 8);
    LFS(0, R(30) + 4);
    R(6) = R(22);
    FS(2, F(3) + F(2));
    R(8) = R(31);
    FS(0, F(1) - F(0));
    STFS(R(1) + 172, 2);
    R(7) = R(26) &R(0);
    R(3) = R(1) + 168;
    STFS(R(1) + 168, 0);
    R(4) = R(1) + 256;
    R(5) = 1;
    BL(0x80187DC8u, fn_8017EF70);
    R(3) = gm_u32(R(29) + 28);
    R(4) = R(18);
    R(5) = R(31);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80187DE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 12);
    NV_R(17, R(3));
    LFS(0, R(30) + 4);
    R(3) = R(1) + 152;
    STFS(R(1) + 160, 0);
    R(5) = 0;
    NV_R(16, gm_u8(R(29) + 24));
    STFS(R(1) + 164, 1);
    R(4) = gm_u32(R(29) + 28);
    STFS(R(1) + 256, 0);
    STFS(R(1) + 260, 1);
    BL(0x80187E14u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    LFS(1, R(1) + 152);
    LFS(0, R(1) + 156);
    R(8) = R(1) + 32;
    STFS(R(1) + 32, 1);
    R(3) = R(17);
    R(5) = R(19) + R(0);
    STFS(R(1) + 36, 0);
    R(6) = gm_u8(R(5) + 9);
    R(4) = 1;
    R(0) = gm_u8(R(5) + 8);
    R(11) = R(5) + R(6);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    R(10) = gm_u8(R(11) + 6);
    R(7) = R(5) + R(0);
    gm_set_u32(R(1) + 324, R(10));
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u8(R(7) + 6);
    R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(7) = gm_u8(R(7) + 4);
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
    R(9) = R(7) - R(0);
    R(7) = gm_u8(R(11) + 2);
    R(9) = R(9) ^ 0x80000000u;
    gm_set_u32(R(1) + 324, R(9));
    R(7) = R(7) - R(10);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    R(7) = R(7) ^ 0x80000000u;
    FS(6, F(1) - F(8));
    gm_set_u32(R(1) + 316, R(0));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(5));
    gm_set_u32(R(1) + 324, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
    FS(4, F(2) * F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    LFS(3, R(1) + 256);
    FS(7, F(7) - F(8));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(6));
    FS(3, F(3) / F(4));
    LFS(0, R(1) + 260);
    gm_set_u32(R(1) + 316, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[4].u = ld64(base, ea_); }
    STFS(R(23) + R(5), 7);
    STFS(R(25) + R(5), 7);
    FS(1, F(2) * F(1));
    gm_set_u32(R(1) + 316, R(10));
    FS(4, F(4) - F(8));
    STFS(R(21) + R(6), 6);
    FS(0, F(0) / F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[2].u = ld64(base, ea_); }
    STFS(R(25) + R(6), 6);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(8));
    STFS(R(21) + R(5), 3);
    STFS(R(22) + R(5), 3);
    FS(0, F(1) + F(0));
    STFS(R(23) + R(6), 0);
    STFS(R(22) + R(6), 0);
    BL(0x80187F0Cu, fn_8017E920);
    LFS(3, R(28) + 4);
    R(0) = (uint32_t)-(int32_t)R(17);
    LFS(2, R(27) + 80);
    R(0) = R(0) |R(17);
    LFS(1, R(28) + 0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    LFS(0, R(27) + 76);
    FS(3, F(3) + F(2));
    LFS(2, R(30) + 12);
    R(6) = R(22);
    FS(1, F(1) + F(0));
    LFS(0, R(30) + 4);
    FS(2, F(3) - F(2));
    R(8) = R(31);
    R(7) = R(26) &R(0);
    FS(0, F(1) - F(0));
    STFS(R(1) + 148, 2);
    R(3) = R(1) + 144;
    R(4) = R(1) + 256;
    R(5) = 1;
    STFS(R(1) + 144, 0);
    BL(0x80187F64u, fn_8017EF70);
    R(3) = gm_u32(R(29) + 60);
    R(4) = R(18);
    R(5) = R(31);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80187F80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(27) + 76);
    NV_R(17, R(3));
    LFS(0, R(30) + 0);
    R(3) = R(1) + 128;
    LFS(2, R(30) + 12);
    R(5) = 0;
    FS(1, F(1) - F(0));
    LFS(0, R(30) + 4);
    STFS(R(1) + 140, 2);
    NV_R(16, gm_u8(R(29) + 56));
    FS(0, F(1) - F(0));
    STFS(R(1) + 260, 2);
    R(4) = gm_u32(R(29) + 60);
    STFS(R(1) + 136, 0);
    STFS(R(1) + 256, 0);
    BL(0x80187FC0u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    LFS(1, R(1) + 128);
    LFS(0, R(1) + 132);
    R(8) = R(1) + 24;
    STFS(R(1) + 24, 1);
    R(3) = R(17);
    R(5) = R(19) + R(0);
    STFS(R(1) + 28, 0);
    R(6) = gm_u8(R(5) + 9);
    R(4) = 1;
    R(0) = gm_u8(R(5) + 8);
    R(11) = R(5) + R(6);
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    R(10) = gm_u8(R(11) + 6);
    R(7) = R(5) + R(0);
    gm_set_u32(R(1) + 324, R(10));
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u8(R(7) + 6);
    R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(7) = gm_u8(R(7) + 4);
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[1].u = ld64(base, ea_); }
    R(9) = R(7) - R(0);
    R(7) = gm_u8(R(11) + 2);
    R(9) = R(9) ^ 0x80000000u;
    gm_set_u32(R(1) + 324, R(9));
    R(7) = R(7) - R(10);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    R(7) = R(7) ^ 0x80000000u;
    FS(6, F(1) - F(8));
    gm_set_u32(R(1) + 316, R(0));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(5));
    gm_set_u32(R(1) + 324, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
    FS(4, F(2) * F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    LFS(3, R(1) + 256);
    FS(7, F(7) - F(8));
    FS(2, F(0) - F(5));
    LFS(1, R(8) + R(6));
    FS(3, F(3) / F(4));
    LFS(0, R(1) + 260);
    gm_set_u32(R(1) + 316, R(0));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[4].u = ld64(base, ea_); }
    STFS(R(23) + R(5), 7);
    STFS(R(25) + R(5), 7);
    FS(1, F(2) * F(1));
    gm_set_u32(R(1) + 316, R(10));
    FS(4, F(4) - F(8));
    STFS(R(21) + R(6), 6);
    FS(0, F(0) / F(1));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[2].u = ld64(base, ea_); }
    STFS(R(25) + R(6), 6);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(8));
    STFS(R(21) + R(5), 3);
    STFS(R(22) + R(5), 3);
    FS(0, F(1) + F(0));
    STFS(R(23) + R(6), 0);
    STFS(R(22) + R(6), 0);
    BL(0x801880B8u, fn_8017E920);
    LFS(1, R(28) + 4);
    R(0) = (uint32_t)-(int32_t)R(17);
    LFS(0, R(27) + 80);
    R(0) = R(0) |R(17);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    LFS(2, R(30) + 12);
    FS(3, F(1) + F(0));
    LFS(1, R(28) + 0);
    LFS(0, R(30) + 0);
    R(6) = R(22);
    R(8) = R(31);
    R(7) = R(26) &R(0);
    FS(2, F(3) - F(2));
    R(3) = R(1) + 120;
    FS(0, F(1) + F(0));
    R(4) = R(1) + 256;
    STFS(R(1) + 124, 2);
    R(5) = 1;
    STFS(R(1) + 120, 0);
    BL(0x80188108u, fn_8017EF70);
    R(3) = gm_u32(R(29) + 20);
    R(4) = R(18);
    R(5) = R(31);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80188124u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 12);
    NV_R(17, R(3));
    LFS(0, R(30) + 0);
    R(3) = R(1) + 104;
    STFS(R(1) + 112, 0);
    R(5) = 0;
    NV_R(16, gm_u8(R(29) + 16));
    STFS(R(1) + 116, 1);
    R(4) = gm_u32(R(29) + 20);
    STFS(R(1) + 256, 0);
    STFS(R(1) + 260, 1);
    BL(0x80188154u, hle_fn_801835A0);
    R(0) = (int32_t)R(16) * 10;
    LFS(0, R(1) + 104);
    LFS(1, R(1) + 108);
    R(6) = R(1) + 16;
    STFS(R(1) + 16, 0);
    R(3) = R(17);
    R(9) = R(19) + R(0);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    R(10) = gm_u8(R(9) + 9);
    R(4) = 1;
    R(0) = gm_u8(R(9) + 8);
    R(7) = R(9) + R(10);
    R(5) = gm_u8(R(9) + R(10));
    R(8) = gm_u8(R(7) + 4);
    R(7) = R(9) + R(0);
    R(9) = gm_u8(R(7) + 4);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(1) + 324, R(8));
    R(5) = R(5) - R(8);
    R(7) = gm_u8(R(7) + 6);
    R(5) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    R(10) = rotl32(R(10), 2) & 0xFFFFFFFCu;
    R(7) = R(7) - R(9);
    STFS(R(1) + 20, 1);
    R(7) = R(7) ^ 0x80000000u;
    FS(6, F(0) - F(8));
    gm_set_u32(R(1) + 324, R(7));
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    LFS(2, R(6) + R(0));
    FS(4, F(0) - F(5));
    gm_set_u32(R(1) + 324, R(5));
    LFS(3, R(1) + 256);
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    FS(4, F(4) * F(2));
    LFS(1, R(6) + R(10));
    FS(2, F(0) - F(5));
    gm_set_u32(R(1) + 316, R(9));
    LFS(0, R(1) + 260);
    FS(4, F(3) / F(4));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 316, R(9));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 316, R(8));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
    FS(1, F(2) * F(1));
    FS(7, F(7) - F(8));
    FS(2, F(5) - F(8));
    FS(0, F(0) / F(1));
    STFS(R(22) + R(0), 7);
    STFS(R(21) + R(0), 7);
    STFS(R(25) + R(10), 6);
    STFS(R(21) + R(10), 6);
    FS(2, F(2) + F(4));
    FS(1, F(3) - F(8));
    STFS(R(25) + R(0), 2);
    STFS(R(23) + R(0), 2);
    FS(0, F(1) + F(0));
    STFS(R(22) + R(10), 0);
    STFS(R(23) + R(10), 0);
    BL(0x8018824Cu, fn_8017E920);
    LFS(1, R(28) + 4);
    R(0) = (uint32_t)-(int32_t)R(17);
    LFS(0, R(27) + 80);
    R(0) = R(0) |R(17);
    LFS(2, R(28) + 0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    FS(1, F(1) + F(0));
    LFS(0, R(30) + 12);
    STFS(R(1) + 96, 2);
    R(6) = R(22);
    R(8) = R(31);
    R(7) = R(26) &R(0);
    FS(0, F(1) - F(0));
    R(3) = R(1) + 96;
    R(4) = R(1) + 256;
    R(5) = 1;
    STFS(R(1) + 100, 0);
    BL(0x80188294u, fn_8017EF70);
    R(3) = gm_u32(R(29) + 36);
    R(4) = R(18);
    R(5) = R(31);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x801882B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(27) + 80);
    NV_R(17, R(3));
    LFS(0, R(30) + 8);
    R(3) = R(1) + 80;
    LFS(2, R(30) + 0);
    R(5) = 0;
    FS(1, F(1) - F(0));
    LFS(0, R(30) + 12);
    STFS(R(1) + 88, 2);
    NV_R(18, gm_u8(R(29) + 32));
    FS(0, F(1) - F(0));
    STFS(R(1) + 256, 2);
    R(4) = gm_u32(R(29) + 36);
    STFS(R(1) + 92, 0);
    STFS(R(1) + 260, 0);
    BL(0x801882F0u, hle_fn_801835A0);
    R(0) = (int32_t)R(18) * 10;
    LFS(0, R(1) + 80);
    LFS(1, R(1) + 84);
    R(5) = R(1) + 8;
    STFS(R(1) + 8, 0);
    R(3) = R(17);
    R(10) = R(19) + R(0);
    { uint32_t ea_ = (uint32_t)(D_U2F_5EC8); ctx->f[8].u = ld64(base, ea_); }
    R(9) = gm_u8(R(10) + 9);
    R(4) = 1;
    R(8) = gm_u8(R(10) + 8);
    R(6) = R(10) + R(9);
    R(0) = gm_u8(R(10) + R(9));
    R(7) = gm_u8(R(6) + 4);
    R(6) = R(10) + R(8);
    gm_set_u32(R(1) + 324, R(7));
    R(10) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(8) = gm_u8(R(6) + 4);
    R(0) = R(0) - R(7);
    R(6) = gm_u8(R(6) + 6);
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    R(9) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(6) = R(6) - R(8);
    STFS(R(1) + 12, 1);
    R(6) = R(6) ^ 0x80000000u;
    FS(6, F(0) - F(8));
    gm_set_u32(R(1) + 324, R(6));
    { uint32_t ea_ = (uint32_t)(D_I2F); ctx->f[5].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    LFS(2, R(5) + R(10));
    FS(4, F(0) - F(5));
    gm_set_u32(R(1) + 324, R(0));
    LFS(3, R(1) + 256);
    { uint32_t ea_ = (uint32_t)(R(1) + 320); ctx->f[0].u = ld64(base, ea_); }
    FS(4, F(4) * F(2));
    LFS(1, R(5) + R(9));
    FS(2, F(0) - F(5));
    gm_set_u32(R(1) + 316, R(8));
    LFS(0, R(1) + 260);
    FS(4, F(3) / F(4));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[7].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 316, R(8));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[5].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 316, R(7));
    { uint32_t ea_ = (uint32_t)(R(1) + 312); ctx->f[3].u = ld64(base, ea_); }
    FS(1, F(2) * F(1));
    FS(7, F(7) - F(8));
    FS(2, F(5) - F(8));
    FS(0, F(0) / F(1));
    STFS(R(22) + R(10), 7);
    STFS(R(21) + R(10), 7);
    STFS(R(25) + R(9), 6);
    STFS(R(21) + R(9), 6);
    FS(2, F(2) + F(4));
    FS(1, F(3) - F(8));
    STFS(R(25) + R(10), 2);
    STFS(R(23) + R(10), 2);
    FS(0, F(1) + F(0));
    STFS(R(22) + R(9), 0);
    STFS(R(23) + R(9), 0);
    BL(0x801883E8u, fn_8017E920);
    LFS(1, R(28) + 4);
    R(0) = (uint32_t)-(int32_t)R(17);
    LFS(0, R(30) + 8);
    R(0) = R(0) |R(17);
    LFS(2, R(28) + 0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    FS(0, F(1) + F(0));
    STFS(R(1) + 72, 2);
    R(6) = R(22);
    R(8) = R(31);
    STFS(R(1) + 76, 0);
    R(7) = R(26) &R(0);
    R(3) = R(1) + 72;
    R(4) = R(1) + 256;
    R(5) = 1;
    BL(0x80188428u, fn_8017EF70);
    R(11) = R(1) + 400;
}

/* 0x80188440 fn_80188440 (by use) - the frame's four widths, from its textures
   called by: window_draw_self */
static void window_frame_size(GM_CTX) {
    I2_FN(0x80188440u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    R(0) = 0;
    NV_R(31, R(6));
    NV_R(30, R(3));
    gm_set_u32(R(1) + 32, R(0));
    gm_set_u32(R(1) + 36, R(0));
    gm_set_u32(R(1) + 40, R(0));
    gm_set_u32(R(1) + 44, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(6) + 4);
        R(3) = R(1) + 24;
        R(5) = 0;
        BL(0x8018849Cu, hle_fn_801835A0);
        LFS(1, R(1) + 24);
        LFS(0, R(1) + 28);
        STFS(R(1) + 32, 1);
        STFS(R(1) + 40, 0);
        STFS(R(1) + 36, 1);
        STFS(R(1) + 44, 0);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 4);
        int go1 = 0;
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(5), 8);
            if (CR_BIT(ctx, 2)) go1 = 1;
        }
        if (go1) {
            R(4) = gm_u32(R(6) + 4);
            R(3) = R(1) + 16;
            R(5) = 0;
            BL(0x801884C8u, hle_fn_801835A0);
            LFS(1, R(1) + 16);
            R(3) = R(1) + 8;
            LFS(0, R(1) + 20);
            R(5) = 0;
            STFS(R(1) + 32, 1);
            R(4) = gm_u32(R(31) + 28);
            STFS(R(1) + 40, 0);
            BL(0x801884E8u, hle_fn_801835A0);
            LFS(1, R(1) + 8);
            LFS(0, R(1) + 12);
            STFS(R(1) + 16, 1);
            STFS(R(1) + 20, 0);
            STFS(R(1) + 36, 1);
            STFS(R(1) + 44, 0);
        }
    }
    R(5) = gm_u32(R(1) + 32);
    R(4) = gm_u32(R(1) + 36);
    R(3) = gm_u32(R(1) + 40);
    R(0) = gm_u32(R(1) + 44);
    gm_set_u32(R(30) + 0, R(5));
    gm_set_u32(R(30) + 4, R(4));
    gm_set_u32(R(30) + 8, R(3));
    gm_set_u32(R(30) + 12, R(0));
}

/* 0x80188540 fn_80188540 (by use) - Window::GetFrameMaterial(index)
   called by: the table at 8032B584 */
static void window_get_frame_material(GM_CTX) {
    R(0) = gm_u8(R(3) + 256);
    cr_cmp_u(ctx, 0, R(4), R(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = gm_u32(R(3) + 252);
        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
    } else {
        R(3) = 0;
    }
}

/* 0x80188570 fn_80188570 (by use) - Window::GetContentMaterial
   called by: the table at 8032B580 */
static void window_get_content_material(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80188580 fn_80188580 (by use) - Window::GetRuntimeTypeInfo
   called by: the table at 8032B528 */
static void window_rtti(GM_CTX) {
    R(3) = LYT_WINDOW_RTTI;
}

/* 0x80188590 fn_80188590 (by use) - the unit's static initializer: Window's type record
   called by: the table at 802EDC14 */
static void window_static_init(GM_CTX) {
    R(3) = 0x80380000u;
    R(4) = LYT_PANE_RTTI;
    gm_set_u32(LYT_WINDOW_RTTI, R(4));
}


/* ================================================================== nw4hbm::math */

/* 0x801885B0 fn_801885B0 (by use) - math::SinFIdx: 256 steps a turn, from the table, interpolated
   called by: calc_texture_mtx, material_setup_gx */
static void sin_fidx(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP; i2_epi_t i2_epi_ __attribute__((cleanup(i2_epi_end))) = { ctx, ctx->lr };   /* (a late frame) */
    R(3) = 0x802F0000u;
    ctx->f[2].u = ctx->f[1].u & ~0x8000000000000000ull;
    LFS(0, F_65536);
    for (;;) {
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
        FS(2, F(2) - F(0));
    }
    R(3) = R(1) + 12;
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 2, ea_, 1, 3); }
    R(3) = R(1) + 8;
    R(0) = gm_u16(R(1) + 12);
    gm_set_u16(R(1) + 8, R(0));
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
    R(0) = rotl32(R(0), 4) & 0xFF0u;
    R(3) = 0x802F0000u;
    R(5) = MATH_SIN_COS;
    FS(4, F(2) - F(0));
    R(4) = R(5) + R(0);
    LFS(0, MATH_F_0);
    LFS(3, R(4) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(2, R(5) + R(0));
    FS(0, F(4) * F(3));
    FS(1, F(2) + F(0));
    if (CR_BIT(ctx, 0)) ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
}

/* 0x80188630 fn_80188630 (by use) - math::CosFIdx
   called by: calc_texture_mtx, material_setup_gx */
static void cos_fidx(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP; i2_epi_t i2_epi_ __attribute__((cleanup(i2_epi_end))) = { ctx, ctx->lr };   /* (a late frame) */
    R(3) = 0x802F0000u;
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    LFS(0, F_65536);
    for (;;) {
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
        FS(1, F(1) - F(0));
    }
    R(3) = R(1) + 12;
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 1, ea_, 1, 3); }
    R(3) = R(1) + 8;
    R(0) = gm_u16(R(1) + 12);
    gm_set_u16(R(1) + 8, R(0));
    { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
    R(0) = rotl32(R(0), 4) & 0xFF0u;
    R(3) = MATH_SIN_COS;
    FS(2, F(1) - F(0));
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 12);
    LFS(0, R(3) + 4);
    FS(1, F(2) * F(1));
    FS(1, F(0) + F(1));
}

/* 0x801886A0 fn_801886A0 (by use) - math::Atan2FIdx
   called by: fn_80178C50 */
static void atan2_fidx(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP; i2_epi_t i2_epi_ __attribute__((cleanup(i2_epi_end))) = { ctx, ctx->lr };   /* (a late frame) */
    R(3) = F_65536;
    LFS(0, MATH_F_0);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            FMR(1, 0);
            return;
        }
    }
    LFS(4, MATH_F_0);
    cr_fcmp(ctx, 0, F(2), F(4));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(1), F(4));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[0].u = ctx->f[2].u ^ 0x8000000000000000ull;
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(0), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                FMR(3, 1);
                LFS(4, MATH_F_0_14);
                FMR(1, 0);
                R(0) = 1;
            } else {
                FMR(3, 0);
                LFS(4, MATH_F_0_1C);
                R(0) = 0;
            }
        } else {
            ctx->f[0].u = ctx->f[2].u ^ 0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(0), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                FMR(3, 1);
                LFS(4, MATH_F_0_C);
                FMR(1, 0);
                R(0) = 0;
            } else {
                FMR(3, 0);
                LFS(4, MATH_F_0_18);
                R(0) = 1;
            }
        }
    } else {
        cr_fcmp(ctx, 0, F(1), F(4));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(2), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                FMR(3, 1);
                LFS(4, MATH_F_0_14);
                FMR(1, 2);
                R(0) = 0;
            } else {
                FMR(3, 2);
                R(0) = 1;
            }
        } else {
            cr_fcmp(ctx, 0, F(2), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                FMR(3, 1);
                LFS(4, MATH_F_0_C);
                FMR(1, 2);
                R(0) = 1;
            } else {
                FMR(3, 2);
                R(0) = 0;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        FS(1, F(1) / F(3));
        LFS(0, MATH_F_0_8);
        R(3) = R(1) + 12;
        FS(1, F(1) * F(0));
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 1, ea_, 1, 3); }
        R(3) = R(1) + 8;
        R(0) = gm_u16(R(1) + 12);
        gm_set_u16(R(1) + 8, R(0));
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        R(4) = MATH_ATAN;
        FS(2, F(1) - F(0));
        R(3) = R(4) + R(0);
        LFS(0, R(4) + R(0));
        LFS(1, R(3) + 4);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        FS(1, F(4) + F(0));
    } else {
        FS(1, F(1) / F(3));
        LFS(0, MATH_F_0_8);
        R(3) = R(1) + 16;
        FS(1, F(1) * F(0));
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_st(ctx, base, 1, ea_, 1, 3); }
        R(3) = R(1) + 10;
        R(0) = gm_u16(R(1) + 16);
        gm_set_u16(R(1) + 10, R(0));
        { uint32_t ea_ = (uint32_t)(R(3) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        R(4) = MATH_ATAN;
        FS(2, F(1) - F(0));
        R(3) = R(4) + R(0);
        LFS(0, R(4) + R(0));
        LFS(1, R(3) + 4);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        FS(1, F(4) - F(0));
    }
}


/* ================================================================== nw4hbm::ut: binary files, the character readers */

/* 0x80188860 fn_80188860 (by use) - ut::IsValidBinaryFile(header, signature, version, blocks)
   called by: res_font_set_resource */
static void is_valid_binary_file(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    cr_cmp_u(ctx, 0, R(0), R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 4);
        cr_cmp_u(ctx, 0, R(0), 0xFEFFu);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(3) + 6);
            cr_cmp_u(ctx, 0, R(0), R(5));
            if (CR_BIT(ctx, 2)) {
                R(4) = rotl32(R(6), 3) & 0x7FFF8u;
                R(5) = gm_u32(R(3) + 8);
                R(0) = R(4) + 16;
                cr_cmp_u(ctx, 0, R(5), R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = gm_u16(R(3) + 14);
                    R(0) = R(3) - R(6);
                    R(3) = R(3) | ~R(6);
                    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
                    R(0) = R(3) - R(0);
                    R(3) = rotl32(R(0), 1) & 0x1u;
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

/* 0x801888E0 fn_801888E0 (by use) - ut::CharStrmReader: the next character, UTF-8
   called by: the table at 8032C6E8 */
static void read_char_utf8(GM_CTX) {
    R(7) = gm_u32(R(3) + 0);
    R(6) = gm_u8(R(7) + 0);
    R(0) = R(6) & 0x80u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(6) & 0xE0u;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 192);
        if (!CR_BIT(ctx, 2)) {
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

/* 0x80188960 fn_80188960 (by use) - ut::CharStrmReader: the next character, UTF-16
   called by: the table at 8032C6F4 */
static void read_char_utf16(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(6) = R(3);
    R(4) = gm_u32(R(3) + 0);
    R(3) = gm_u16(R(5) + 0);
    R(0) = R(4) + 2;
    gm_set_u32(R(6) + 0, R(0));
}

/* 0x80188980 fn_80188980 (by use) - ut::CharStrmReader: the next character, one byte
   called by: the table at 8032C70C, the table at 8032C7F8 */
static void read_char_cp1252(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(6) = R(3);
    R(4) = gm_u32(R(3) + 0);
    R(3) = gm_u8(R(5) + 0);
    R(0) = R(4) + 1;
    gm_set_u32(R(6) + 0, R(0));
}

/* 0x801889A0 fn_801889A0 (by use) - ut::CharStrmReader: the next character, Shift JIS
   called by: the table at 8032C700 */
static void read_char_sjis(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    R(0) = 0;
    R(5) = gm_u8(R(4) + 0);
    cr_cmp_u(ctx, 0, R(5), 0x81u);
    int go1 = 0;
    if (CR_BIT(ctx, 0)) {
        go1 = 1;
    } else {
        cr_cmp_u(ctx, 0, R(5), 0xA0u);
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
        } else {
            go1 = 1;
        }
    }
    if (go1) {
        cr_cmp_u(ctx, 0, R(5), 0xE0u);
        if (!CR_BIT(ctx, 0)) R(0) = 1;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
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


/* ================================================================== nw4hbm::ut: CharWriter */

/* 0x80188A00 fn_80188A00 (by use) - ut::CharWriter's constructor
   called by: fn_8018BB40, text_writer_ctor */
static void char_writer_ctor(GM_CTX) {
    GM_FN(0x80188A00u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(6) = 0xFFFFFFFFu;
    LFS(0, F_0_5F00);
    R(5) = 0x80380000u;
    R(0) = 255;
    R(4) = CW_LOADED_TEXTURE;
    NV_R(29, 0);
    NV_R(28, R(3) + 24);
    gm_set_u32(R(3) + 0, R(6));
    gm_set_u32(R(1) + 8, R(29));
    gm_set_u32(R(1) + 12, R(6));
    NV_R(30, gm_u8(R(1) + 8));
    gm_set_u32(R(3) + 4, R(6));
    NV_R(31, gm_u8(R(1) + 9));
    gm_set_u32(R(3) + 8, R(6));
    R(12) = gm_u8(R(1) + 10);
    gm_set_u32(R(3) + 12, R(6));
    R(11) = gm_u8(R(1) + 11);
    gm_set_u32(R(3) + 16, R(6));
    R(10) = gm_u8(R(1) + 12);
    gm_set_u32(R(3) + 20, R(6));
    R(9) = gm_u8(R(1) + 13);
    gm_set_u32(R(3) + 24, R(6));
    R(8) = gm_u8(R(1) + 14);
    gm_set_u32(R(3) + 28, R(6));
    R(7) = gm_u8(R(1) + 15);
    gm_set_u8(R(3) + 66, R(0));
    gm_set_u8(R(3) + 67, R(29));
    STFS(R(3) + 68, 0);
    gm_set_u32(R(3) + 72, R(29));
    gm_set_u32(CW_LOADED_TEXTURE, R(0));
    gm_set_u32(R(4) + 4, R(29));
    R(6) = gm_u8(R(3) + 24);
    R(5) = gm_u8(R(3) + 25);
    R(4) = gm_u8(R(3) + 26);
    R(0) = gm_u8(R(3) + 27);
    gm_set_u8(R(3) + 0, R(30));
    gm_set_u8(R(3) + 1, R(31));
    gm_set_u8(R(3) + 2, R(12));
    gm_set_u8(R(3) + 3, R(11));
    gm_set_u8(R(3) + 4, R(10));
    gm_set_u8(R(3) + 5, R(9));
    gm_set_u8(R(3) + 6, R(8));
    gm_set_u8(R(3) + 7, R(7));
    gm_set_u32(R(3) + 32, R(29));
    gm_set_u8(R(3) + 8, R(6));
    gm_set_u8(R(3) + 9, R(5));
    gm_set_u8(R(3) + 10, R(4));
    gm_set_u8(R(3) + 11, R(0));
    R(0) = gm_u8(R(28) + 0);
    gm_set_u8(R(3) + 12, R(0));
    R(0) = gm_u32(R(3) + 32);
    R(4) = gm_u8(R(28) + 1);
    gm_set_u8(R(3) + 13, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    R(0) = gm_u8(R(28) + 2);
    gm_set_u8(R(3) + 14, R(0));
    R(0) = gm_u8(R(28) + 3);
    gm_set_u8(R(3) + 15, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(3) + 28;
    } else {
        R(5) = R(3) + 24;
    }
    R(0) = gm_u8(R(5) + 0);
    gm_set_u8(R(3) + 16, R(0));
    R(0) = gm_u32(R(3) + 32);
    R(4) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 17, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 18, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 19, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(6) = R(3) + 28;
    } else {
        R(6) = R(3) + 24;
    }
    R(0) = gm_u8(R(6) + 0);
    R(5) = 0x80810000u;
    gm_set_u8(R(3) + 20, R(0));
    R(12) = DIV255_MAGIC;
    R(0) = gm_u32(R(3) + 32);
    R(4) = 0xFFFFFFFFu;
    R(5) = gm_u8(R(6) + 1);
    gm_set_u8(R(3) + 21, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(5) = gm_u8(R(3) + 11);
    R(0) = gm_u8(R(6) + 2);
    gm_set_u8(R(3) + 22, R(0));
    R(11) = gm_u8(R(3) + 66);
    R(0) = gm_u8(R(3) + 15);
    gm_set_u32(R(1) + 16, R(4));
    R(10) = (int32_t)R(5) * (int32_t)R(11);
    NV_R(31, gm_u8(R(6) + 3));
    R(5) = gm_u8(R(1) + 17);
    R(7) = gm_u8(R(3) + 19);
    gm_set_u8(R(3) + 25, R(5));
    R(9) = (int32_t)R(0) * (int32_t)R(11);
    R(0) = gm_u8(R(1) + 19);
    R(4) = gm_u8(R(1) + 18);
    gm_set_u8(R(3) + 9, R(5));
    R(6) = gm_u8(R(1) + 16);
    R(8) = (int32_t)R(7) * (int32_t)R(11);
    gm_set_u8(R(3) + 27, R(0));
    gm_set_u8(R(3) + 11, R(0));
    R(0) = ((int64_t)(int32_t)R(12) * (int32_t)R(9)) >> 32;
    gm_set_u8(R(3) + 26, R(4));
    gm_set_u8(R(3) + 10, R(4));
    gm_set_u8(R(3) + 24, R(6));
    R(5) = ((int64_t)(int32_t)R(12) * (int32_t)R(10)) >> 32;
    R(0) = R(0) + R(9);
    gm_set_u8(R(3) + 8, R(6));
    R(4) = R(5) + R(10);
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(4) = (uint32_t)(v_ >> 7); }
    R(4) = ((int64_t)(int32_t)R(12) * (int32_t)R(8)) >> 32;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(5) = (uint32_t)(v_ >> 7); }
    R(6) = rotl32(R(5), 1) & 0x1u;
    R(5) = R(5) + R(6);
    gm_set_u8(R(3) + 15, R(5));
    R(7) = (int32_t)R(31) * (int32_t)R(11);
    R(4) = R(4) + R(8);
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(5) = (uint32_t)(v_ >> 7); }
    R(0) = ((int64_t)(int32_t)R(12) * (int32_t)R(7)) >> 32;
    R(6) = rotl32(R(5), 1) & 0x1u;
    R(5) = R(5) + R(6);
    gm_set_u8(R(3) + 19, R(5));
    R(0) = R(0) + R(7);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(0) = (uint32_t)(v_ >> 7); }
    R(4) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(0) + R(4);
    gm_set_u8(R(3) + 23, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(3) + 28;
    } else {
        R(5) = R(3) + 24;
    }
    R(0) = gm_u8(R(5) + 0);
    gm_set_u8(R(3) + 12, R(0));
    R(0) = gm_u32(R(3) + 32);
    R(4) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 13, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    R(0) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 14, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 15, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(3) + 28;
    } else {
        R(5) = R(3) + 24;
    }
    R(0) = gm_u8(R(5) + 0);
    gm_set_u8(R(3) + 16, R(0));
    R(0) = gm_u32(R(3) + 32);
    R(4) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 17, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 18, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 19, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(11) = R(3) + 28;
    } else {
        R(11) = R(3) + 24;
    }
    R(0) = gm_u8(R(11) + 0);
    R(6) = 0x80810000u;
    gm_set_u8(R(3) + 20, R(0));
    R(5) = 0x802F0000u;
    R(7) = gm_u8(R(3) + 11);
    R(4) = 0x802F0000u;
    R(9) = gm_u8(R(3) + 66);
    R(10) = DIV255_MAGIC;
    R(0) = gm_u8(R(11) + 1);
    gm_set_u8(R(3) + 21, R(0));
    R(8) = (int32_t)R(7) * (int32_t)R(9);
    R(7) = gm_u8(R(3) + 15);
    R(0) = 1;
    R(6) = gm_u8(R(11) + 2);
    gm_set_u8(R(3) + 22, R(6));
    R(6) = gm_u8(R(3) + 19);
    R(11) = gm_u8(R(11) + 3);
    R(7) = (int32_t)R(7) * (int32_t)R(9);
    LFS(0, F_0_5F00);
    LFS(1, F_1);
    gm_set_u32(R(3) + 56, R(0));
    R(5) = (int32_t)R(6) * (int32_t)R(9);
    gm_set_u32(R(3) + 60, R(0));
    STFS(R(3) + 36, 1);
    STFS(R(3) + 40, 1);
    R(6) = ((int64_t)(int32_t)R(10) * (int32_t)R(8)) >> 32;
    STFS(R(3) + 44, 0);
    STFS(R(3) + 48, 0);
    R(0) = ((int64_t)(int32_t)R(10) * (int32_t)R(7)) >> 32;
    STFS(R(3) + 52, 0);
    R(6) = R(6) + R(8);
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(8) = (uint32_t)(v_ >> 7); }
    R(4) = (int32_t)R(11) * (int32_t)R(9);
    R(9) = rotl32(R(8), 1) & 0x1u;
    R(0) = R(0) + R(7);
    R(7) = R(8) + R(9);
    gm_set_u8(R(3) + 11, R(7));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(7) = (uint32_t)(v_ >> 7); }
    R(6) = ((int64_t)(int32_t)R(10) * (int32_t)R(5)) >> 32;
    R(5) = R(6) + R(5);
    R(0) = ((int64_t)(int32_t)R(10) * (int32_t)R(4)) >> 32;
    R(6) = rotl32(R(7), 1) & 0x1u;
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(5) = (uint32_t)(v_ >> 7); }
    R(6) = R(7) + R(6);
    gm_set_u8(R(3) + 15, R(6));
    R(6) = rotl32(R(5), 1) & 0x1u;
    R(0) = R(0) + R(4);
    R(5) = R(5) + R(6);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(0) = (uint32_t)(v_ >> 7); }
    gm_set_u8(R(3) + 19, R(5));
    R(4) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(0) + R(4);
    gm_set_u8(R(3) + 23, R(0));
}

/* 0x80188D90 fn_80188D90 (by use) - ut::CharWriter's destructor
   called by: fn_8018BBA0, fn_8018BDE0, fn_8018BFE0, fn_8018C1E0, fn_8018C3B0, fn_8018C520, fn_8018C660, fn_8018C7B0, ... (36 in all) */
static void char_writer_dtor(GM_CTX) {
    I2_FN(0x80188D90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x80188DB8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x80188DD0 fn_80188DD0 (by use) - CharWriter::SetFont
   called by: textbox_draw_self */
static void char_writer_set_font(GM_CTX) {
    gm_set_u32(R(3) + 72, R(4));
}

/* 0x80188DE0 fn_80188DE0 (by use) - CharWriter::GetFont
   called by: text_calc_line_rect, fn_8018BC00, text_writer_c_get_line_height, fn_8018D540, fn_8018DA40, fn_8018E5C0, text_writer_get_line_height, text_writer_calc_line_rect, ... (9 in all) */
static void char_writer_get_font(GM_CTX) {
    R(3) = gm_u32(R(3) + 72);
}

/* 0x80188DF0 fn_80188DF0 (by use) - CharWriter::SetupGX: by the font's texture format, or with the colour mapping
   called by: textbox_draw_self */
static void char_writer_setup_gx(GM_CTX) {
    I2_FN(0x80188DF0u);
    R(0) = 255;
    NV_R(31, 0);
    NV_R(30, CW_FOG_INIT);
    R(4) = CW_LOADED_TEXTURE;
    gm_set_u32(CW_LOADED_TEXTURE, R(0));
    gm_set_u32(R(4) + 4, R(31));
    R(0) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 4);
        R(0) = R(4) + 0x10000u;
        cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 72);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(CW_FOG_INIT);
                R(0) = (uint32_t)(int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u32(CW_FOG_COLOR, R(31));
                    gm_set_u8(CW_FOG_INIT, R(0));
                }
                R(3) = 0x802F0000u;
                R(0) = gm_u32(CW_FOG_COLOR);
                LFS(1, F_0_5F00);
                R(4) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(0));
                R(3) = 0;
                FMR(2, 1);
                FMR(3, 1);
                FMR(4, 1);
                BL(0x801895C8u, GXSetFog_801C8920);
                R(3) = 0;
                R(4) = 0;
                R(5) = 1;
                R(6) = 2;
                R(7) = 3;
                BL(0x801895E0u, GXSetTevSwapModeTable_801C8640);
                R(3) = 0;
                R(4) = 17;
                R(5) = 0;
                BL(0x801895F0u, fn_801C8700);
                R(3) = 1;
                BL(0x801895F8u, GXSetNumChans_801C6AC0);
                R(3) = 4;
                R(4) = 0;
                R(5) = 0;
                R(6) = 1;
                R(7) = 0;
                R(8) = 0;
                R(9) = 2;
                BL(0x80189618u, GXSetChanCtrl_801C6AF0);
                R(3) = 5;
                R(4) = 0;
                R(5) = 0;
                R(6) = 0;
                R(7) = 0;
                R(8) = 0;
                R(9) = 2;
                BL(0x80189638u, GXSetChanCtrl_801C6AF0);
                R(3) = 1;
                BL(0x80189640u, GXSetNumTexGens_801C4A20);
                R(3) = 0;
                R(4) = 1;
                R(5) = 4;
                R(6) = 60;
                R(7) = 0;
                R(8) = 125;
                BL(0x8018965Cu, GXSetTexCoordGen2_801C47D0);
                R(3) = 0;
                BL(0x80189664u, GXSetNumIndStages_801C8110);
                R(3) = 1;
                R(4) = 4;
                R(5) = 5;
                R(6) = 15;
                BL(0x80189678u, GXSetBlendMode_801C8DC0);
                R(3) = 1;
                BL(0x80189680u, GXSetNumTevStages_801C88F0);
                R(3) = 0;
                BL(0x80189688u, GXSetTevDirect_801C8130);
                R(3) = 0;
                R(4) = 0;
                R(5) = 0;
                BL(0x80189698u, GXSetTevSwapMode_801C8600);
                R(3) = 0;
                R(4) = 0;
                R(5) = 0;
                R(6) = 4;
                BL(0x801896ACu, GXSetTevOrder_801C8790);
                R(3) = 0;
                R(4) = 0;
                BL(0x801896B8u, GXSetTevOp_801C8250);
                R(3) = 0;
                R(4) = 9;
                R(5) = 1;
                R(6) = 4;
                R(7) = 0;
                BL(0x801896D0u, GXSetVtxAttrFmt_801C40B0);
                R(3) = 0;
                R(4) = 11;
                R(5) = 1;
                R(6) = 5;
                R(7) = 0;
                BL(0x801896E8u, GXSetVtxAttrFmt_801C40B0);
                R(3) = 0;
                R(4) = 13;
                R(5) = 1;
                R(6) = 2;
                R(7) = 15;
                BL(0x80189700u, GXSetVtxAttrFmt_801C40B0);
                BL(0x80189704u, GXClearVtxDesc_801C4070);
                R(3) = 9;
                R(4) = 1;
                BL(0x80189710u, GXSetVtxDesc_801C37C0);
                R(3) = 11;
                R(4) = 1;
                BL(0x8018971Cu, GXSetVtxDesc_801C37C0);
                R(3) = 13;
                R(4) = 1;
                BL(0x80189728u, GXSetVtxDesc_801C37C0);
            } else {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 48);
                ctx->ctr = R(12);
                { ctx->lr = 0x80188E78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = R(3) - 4;
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (!CR_BIT(ctx, 1)) {
                    R(0) = gm_u8(CW_FOG_INIT);
                    R(0) = (uint32_t)(int8_t)R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                        gm_set_u32(CW_FOG_COLOR, R(31));
                        gm_set_u8(CW_FOG_INIT, R(0));
                    }
                    R(3) = 0x802F0000u;
                    R(0) = gm_u32(CW_FOG_COLOR);
                    LFS(1, F_0_5F00);
                    R(4) = R(1) + 16;
                    gm_set_u32(R(1) + 16, R(0));
                    R(3) = 0;
                    FMR(2, 1);
                    FMR(3, 1);
                    FMR(4, 1);
                    BL(0x80189280u, GXSetFog_801C8920);
                    R(3) = 0;
                    R(4) = 0;
                    R(5) = 1;
                    R(6) = 2;
                    R(7) = 3;
                    BL(0x80189298u, GXSetTevSwapModeTable_801C8640);
                    R(3) = 0;
                    R(4) = 17;
                    R(5) = 0;
                    BL(0x801892A8u, fn_801C8700);
                    R(3) = 1;
                    BL(0x801892B0u, GXSetNumChans_801C6AC0);
                    R(3) = 4;
                    R(4) = 0;
                    R(5) = 0;
                    R(6) = 1;
                    R(7) = 0;
                    R(8) = 0;
                    R(9) = 2;
                    BL(0x801892D0u, GXSetChanCtrl_801C6AF0);
                    R(3) = 5;
                    R(4) = 0;
                    R(5) = 0;
                    R(6) = 0;
                    R(7) = 0;
                    R(8) = 0;
                    R(9) = 2;
                    BL(0x801892F0u, GXSetChanCtrl_801C6AF0);
                    R(3) = 1;
                    BL(0x801892F8u, GXSetNumTexGens_801C4A20);
                    R(3) = 0;
                    R(4) = 1;
                    R(5) = 4;
                    R(6) = 60;
                    R(7) = 0;
                    R(8) = 125;
                    BL(0x80189314u, GXSetTexCoordGen2_801C47D0);
                    R(3) = 0;
                    BL(0x8018931Cu, GXSetNumIndStages_801C8110);
                    R(3) = 1;
                    R(4) = 4;
                    R(5) = 5;
                    R(6) = 15;
                    BL(0x80189330u, GXSetBlendMode_801C8DC0);
                    R(3) = 1;
                    BL(0x80189338u, GXSetNumTevStages_801C88F0);
                    R(3) = 0;
                    BL(0x80189340u, GXSetTevDirect_801C8130);
                    R(3) = 0;
                    R(4) = 0;
                    R(5) = 0;
                    BL(0x80189350u, GXSetTevSwapMode_801C8600);
                    R(3) = 0;
                    R(4) = 0;
                    R(5) = 0;
                    R(6) = 4;
                    BL(0x80189364u, GXSetTevOrder_801C8790);
                    R(3) = 0;
                    R(4) = 0;
                    BL(0x80189370u, GXSetTevOp_801C8250);
                    R(3) = 0;
                    R(4) = 9;
                    R(5) = 1;
                    R(6) = 4;
                    R(7) = 0;
                    BL(0x80189388u, GXSetVtxAttrFmt_801C40B0);
                    R(3) = 0;
                    R(4) = 11;
                    R(5) = 1;
                    R(6) = 5;
                    R(7) = 0;
                    BL(0x801893A0u, GXSetVtxAttrFmt_801C40B0);
                    R(3) = 0;
                    R(4) = 13;
                    R(5) = 1;
                    R(6) = 2;
                    R(7) = 15;
                    BL(0x801893B8u, GXSetVtxAttrFmt_801C40B0);
                    BL(0x801893BCu, GXClearVtxDesc_801C4070);
                    R(3) = 9;
                    R(4) = 1;
                    BL(0x801893C8u, GXSetVtxDesc_801C37C0);
                    R(3) = 11;
                    R(4) = 1;
                    BL(0x801893D4u, GXSetVtxDesc_801C37C0);
                    R(3) = 13;
                    R(4) = 1;
                    BL(0x801893E0u, GXSetVtxDesc_801C37C0);
                } else {
                    cr_cmp_u(ctx, 0, R(3), 0x1u);
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = gm_u8(CW_FOG_INIT);
                        R(0) = (uint32_t)(int8_t)R(0);
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 1;
                            gm_set_u32(CW_FOG_COLOR, R(31));
                            gm_set_u8(CW_FOG_INIT, R(0));
                        }
                        R(3) = 0x802F0000u;
                        R(0) = gm_u32(CW_FOG_COLOR);
                        LFS(1, F_0_5F00);
                        R(4) = R(1) + 24;
                        gm_set_u32(R(1) + 24, R(0));
                        R(3) = 0;
                        FMR(2, 1);
                        FMR(3, 1);
                        FMR(4, 1);
                        BL(0x80188EDCu, GXSetFog_801C8920);
                        R(3) = 0;
                        R(4) = 0;
                        R(5) = 1;
                        R(6) = 2;
                        R(7) = 3;
                        BL(0x80188EF4u, GXSetTevSwapModeTable_801C8640);
                        R(3) = 0;
                        R(4) = 17;
                        R(5) = 0;
                        BL(0x80188F04u, fn_801C8700);
                        R(3) = 1;
                        BL(0x80188F0Cu, GXSetNumChans_801C6AC0);
                        R(3) = 4;
                        R(4) = 0;
                        R(5) = 0;
                        R(6) = 1;
                        R(7) = 0;
                        R(8) = 0;
                        R(9) = 2;
                        BL(0x80188F2Cu, GXSetChanCtrl_801C6AF0);
                        R(3) = 5;
                        R(4) = 0;
                        R(5) = 0;
                        R(6) = 0;
                        R(7) = 0;
                        R(8) = 0;
                        R(9) = 2;
                        BL(0x80188F4Cu, GXSetChanCtrl_801C6AF0);
                        R(3) = 1;
                        BL(0x80188F54u, GXSetNumTexGens_801C4A20);
                        R(3) = 0;
                        R(4) = 1;
                        R(5) = 4;
                        R(6) = 60;
                        R(7) = 0;
                        R(8) = 125;
                        BL(0x80188F70u, GXSetTexCoordGen2_801C47D0);
                        R(3) = 0;
                        BL(0x80188F78u, GXSetNumIndStages_801C8110);
                        R(3) = 1;
                        R(4) = 4;
                        R(5) = 5;
                        R(6) = 15;
                        BL(0x80188F8Cu, GXSetBlendMode_801C8DC0);
                        R(3) = 1;
                        BL(0x80188F94u, GXSetNumTevStages_801C88F0);
                        R(3) = 0;
                        BL(0x80188F9Cu, GXSetTevDirect_801C8130);
                        R(3) = 0;
                        R(4) = 0;
                        R(5) = 0;
                        BL(0x80188FACu, GXSetTevSwapMode_801C8600);
                        R(3) = 0;
                        R(4) = 0;
                        R(5) = 0;
                        R(6) = 4;
                        BL(0x80188FC0u, GXSetTevOrder_801C8790);
                        R(3) = 0;
                        R(4) = 15;
                        R(5) = 15;
                        R(6) = 15;
                        R(7) = 10;
                        BL(0x80188FD8u, GXSetTevColorIn_801C82F0);
                        R(3) = 0;
                        R(4) = 7;
                        R(5) = 4;
                        R(6) = 5;
                        R(7) = 7;
                        BL(0x80188FF0u, GXSetTevAlphaIn_801C8330);
                        R(3) = 0;
                        R(4) = 0;
                        R(5) = 0;
                        R(6) = 0;
                        R(7) = 1;
                        R(8) = 0;
                        BL(0x8018900Cu, GXSetTevColorOp_801C8370);
                        R(3) = 0;
                        R(4) = 0;
                        R(5) = 0;
                        R(6) = 0;
                        R(7) = 1;
                        R(8) = 0;
                        BL(0x80189028u, GXSetTevAlphaOp_801C83D0);
                        R(3) = 0;
                        R(4) = 9;
                        R(5) = 1;
                        R(6) = 4;
                        R(7) = 0;
                        BL(0x80189040u, GXSetVtxAttrFmt_801C40B0);
                        R(3) = 0;
                        R(4) = 11;
                        R(5) = 1;
                        R(6) = 5;
                        R(7) = 0;
                        BL(0x80189058u, GXSetVtxAttrFmt_801C40B0);
                        R(3) = 0;
                        R(4) = 13;
                        R(5) = 1;
                        R(6) = 2;
                        R(7) = 15;
                        BL(0x80189070u, GXSetVtxAttrFmt_801C40B0);
                        BL(0x80189074u, GXClearVtxDesc_801C4070);
                        R(3) = 9;
                        R(4) = 1;
                        BL(0x80189080u, GXSetVtxDesc_801C37C0);
                        R(3) = 11;
                        R(4) = 1;
                        BL(0x8018908Cu, GXSetVtxDesc_801C37C0);
                        R(3) = 13;
                        R(4) = 1;
                        BL(0x80189098u, GXSetVtxDesc_801C37C0);
                    } else {
                        R(0) = R(3) - 2;
                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                        if (!CR_BIT(ctx, 1)) {
                            R(0) = gm_u8(CW_FOG_INIT);
                            R(0) = (uint32_t)(int8_t)R(0);
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 1;
                                gm_set_u32(CW_FOG_COLOR, R(31));
                                gm_set_u8(CW_FOG_INIT, R(0));
                            }
                            R(3) = 0x802F0000u;
                            R(0) = gm_u32(CW_FOG_COLOR);
                            LFS(1, F_0_5F00);
                            R(4) = R(1) + 20;
                            gm_set_u32(R(1) + 20, R(0));
                            R(3) = 0;
                            FMR(2, 1);
                            FMR(3, 1);
                            FMR(4, 1);
                            BL(0x801890DCu, GXSetFog_801C8920);
                            R(3) = 0;
                            R(4) = 0;
                            R(5) = 1;
                            R(6) = 2;
                            R(7) = 3;
                            BL(0x801890F4u, GXSetTevSwapModeTable_801C8640);
                            R(3) = 0;
                            R(4) = 17;
                            R(5) = 0;
                            BL(0x80189104u, fn_801C8700);
                            R(3) = 1;
                            BL(0x8018910Cu, GXSetNumChans_801C6AC0);
                            R(3) = 4;
                            R(4) = 0;
                            R(5) = 0;
                            R(6) = 1;
                            R(7) = 0;
                            R(8) = 0;
                            R(9) = 2;
                            BL(0x8018912Cu, GXSetChanCtrl_801C6AF0);
                            R(3) = 5;
                            R(4) = 0;
                            R(5) = 0;
                            R(6) = 0;
                            R(7) = 0;
                            R(8) = 0;
                            R(9) = 2;
                            BL(0x8018914Cu, GXSetChanCtrl_801C6AF0);
                            R(3) = 1;
                            BL(0x80189154u, GXSetNumTexGens_801C4A20);
                            R(3) = 0;
                            R(4) = 1;
                            R(5) = 4;
                            R(6) = 60;
                            R(7) = 0;
                            R(8) = 125;
                            BL(0x80189170u, GXSetTexCoordGen2_801C47D0);
                            R(3) = 0;
                            BL(0x80189178u, GXSetNumIndStages_801C8110);
                            R(3) = 1;
                            R(4) = 4;
                            R(5) = 5;
                            R(6) = 15;
                            BL(0x8018918Cu, GXSetBlendMode_801C8DC0);
                            R(3) = 1;
                            BL(0x80189194u, GXSetNumTevStages_801C88F0);
                            R(3) = 0;
                            BL(0x8018919Cu, GXSetTevDirect_801C8130);
                            R(3) = 0;
                            R(4) = 0;
                            R(5) = 0;
                            BL(0x801891ACu, GXSetTevSwapMode_801C8600);
                            R(3) = 0;
                            R(4) = 0;
                            R(5) = 0;
                            R(6) = 4;
                            BL(0x801891C0u, GXSetTevOrder_801C8790);
                            R(3) = 0;
                            R(4) = 0;
                            BL(0x801891CCu, GXSetTevOp_801C8250);
                            R(3) = 0;
                            R(4) = 9;
                            R(5) = 1;
                            R(6) = 4;
                            R(7) = 0;
                            BL(0x801891E4u, GXSetVtxAttrFmt_801C40B0);
                            R(3) = 0;
                            R(4) = 11;
                            R(5) = 1;
                            R(6) = 5;
                            R(7) = 0;
                            BL(0x801891FCu, GXSetVtxAttrFmt_801C40B0);
                            R(3) = 0;
                            R(4) = 13;
                            R(5) = 1;
                            R(6) = 2;
                            R(7) = 15;
                            BL(0x80189214u, GXSetVtxAttrFmt_801C40B0);
                            BL(0x80189218u, GXClearVtxDesc_801C4070);
                            R(3) = 9;
                            R(4) = 1;
                            BL(0x80189224u, GXSetVtxDesc_801C37C0);
                            R(3) = 11;
                            R(4) = 1;
                            BL(0x80189230u, GXSetVtxDesc_801C37C0);
                            R(3) = 13;
                            R(4) = 1;
                            BL(0x8018923Cu, GXSetVtxDesc_801C37C0);
                        } else {
                            R(0) = gm_u8(CW_FOG_INIT);
                            R(0) = (uint32_t)(int8_t)R(0);
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 1;
                                gm_set_u32(CW_FOG_COLOR, R(31));
                                gm_set_u8(CW_FOG_INIT, R(0));
                            }
                            R(3) = 0x802F0000u;
                            R(0) = gm_u32(CW_FOG_COLOR);
                            LFS(1, F_0_5F00);
                            R(4) = R(1) + 12;
                            gm_set_u32(R(1) + 12, R(0));
                            R(3) = 0;
                            FMR(2, 1);
                            FMR(3, 1);
                            FMR(4, 1);
                            BL(0x80189424u, GXSetFog_801C8920);
                            R(3) = 0;
                            R(4) = 0;
                            R(5) = 1;
                            R(6) = 2;
                            R(7) = 3;
                            BL(0x8018943Cu, GXSetTevSwapModeTable_801C8640);
                            R(3) = 0;
                            R(4) = 17;
                            R(5) = 0;
                            BL(0x8018944Cu, fn_801C8700);
                            R(3) = 1;
                            BL(0x80189454u, GXSetNumChans_801C6AC0);
                            R(3) = 4;
                            R(4) = 0;
                            R(5) = 0;
                            R(6) = 1;
                            R(7) = 0;
                            R(8) = 0;
                            R(9) = 2;
                            BL(0x80189474u, GXSetChanCtrl_801C6AF0);
                            R(3) = 5;
                            R(4) = 0;
                            R(5) = 0;
                            R(6) = 0;
                            R(7) = 0;
                            R(8) = 0;
                            R(9) = 2;
                            BL(0x80189494u, GXSetChanCtrl_801C6AF0);
                            R(3) = 1;
                            BL(0x8018949Cu, GXSetNumTexGens_801C4A20);
                            R(3) = 0;
                            R(4) = 1;
                            R(5) = 4;
                            R(6) = 60;
                            R(7) = 0;
                            R(8) = 125;
                            BL(0x801894B8u, GXSetTexCoordGen2_801C47D0);
                            R(3) = 0;
                            BL(0x801894C0u, GXSetNumIndStages_801C8110);
                            R(3) = 1;
                            R(4) = 4;
                            R(5) = 5;
                            R(6) = 15;
                            BL(0x801894D4u, GXSetBlendMode_801C8DC0);
                            R(3) = 1;
                            BL(0x801894DCu, GXSetNumTevStages_801C88F0);
                            R(3) = 0;
                            BL(0x801894E4u, GXSetTevDirect_801C8130);
                            R(3) = 0;
                            R(4) = 0;
                            R(5) = 0;
                            BL(0x801894F4u, GXSetTevSwapMode_801C8600);
                            R(3) = 0;
                            R(4) = 0;
                            R(5) = 0;
                            R(6) = 4;
                            BL(0x80189508u, GXSetTevOrder_801C8790);
                            R(3) = 0;
                            R(4) = 0;
                            BL(0x80189514u, GXSetTevOp_801C8250);
                            R(3) = 0;
                            R(4) = 9;
                            R(5) = 1;
                            R(6) = 4;
                            R(7) = 0;
                            BL(0x8018952Cu, GXSetVtxAttrFmt_801C40B0);
                            R(3) = 0;
                            R(4) = 11;
                            R(5) = 1;
                            R(6) = 5;
                            R(7) = 0;
                            BL(0x80189544u, GXSetVtxAttrFmt_801C40B0);
                            R(3) = 0;
                            R(4) = 13;
                            R(5) = 1;
                            R(6) = 2;
                            R(7) = 15;
                            BL(0x8018955Cu, GXSetVtxAttrFmt_801C40B0);
                            BL(0x80189560u, GXClearVtxDesc_801C4070);
                            R(3) = 9;
                            R(4) = 1;
                            BL(0x8018956Cu, GXSetVtxDesc_801C37C0);
                            R(3) = 11;
                            R(4) = 1;
                            BL(0x80189578u, GXSetVtxDesc_801C37C0);
                            R(3) = 13;
                            R(4) = 1;
                            BL(0x80189584u, GXSetVtxDesc_801C37C0);
                        }
                    }
                }
            }
            return;
        }
    }
    R(0) = gm_u32(R(3) + 0);
    R(4) = R(1) + 28;
    gm_set_u32(R(1) + 32, R(0));
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(1) + 32;
    gm_set_u32(R(1) + 28, R(0));
    BL(0x80188E58u, hle_fn_8018A100);
}

/* 0x80189740 fn_80189740 (by use) - CharWriter::SetColorMapping(low, high)
   called by: textbox_draw_self */
static void char_writer_set_color_mapping(GM_CTX) {
    R(11) = gm_u8(R(4) + 0);
    R(10) = gm_u8(R(4) + 1);
    R(9) = gm_u8(R(4) + 2);
    R(8) = gm_u8(R(4) + 3);
    R(7) = gm_u8(R(5) + 0);
    R(6) = gm_u8(R(5) + 1);
    R(4) = gm_u8(R(5) + 2);
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 0, R(11));
    gm_set_u8(R(3) + 1, R(10));
    gm_set_u8(R(3) + 2, R(9));
    gm_set_u8(R(3) + 3, R(8));
    gm_set_u8(R(3) + 4, R(7));
    gm_set_u8(R(3) + 5, R(6));
    gm_set_u8(R(3) + 6, R(4));
    gm_set_u8(R(3) + 7, R(0));
}

/* 0x80189790 fn_80189790 (by use) - CharWriter::SetGradationMode: the four vertex colours
   called by: textbox_draw_self */
static void char_writer_set_gradation(GM_CTX) {
    R(7) = gm_u8(R(3) + 24);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(6) = gm_u8(R(3) + 25);
    R(5) = gm_u8(R(3) + 26);
    R(0) = gm_u8(R(3) + 27);
    gm_set_u32(R(3) + 32, R(4));
    gm_set_u8(R(3) + 8, R(7));
    gm_set_u8(R(3) + 9, R(6));
    gm_set_u8(R(3) + 10, R(5));
    gm_set_u8(R(3) + 11, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(3) + 28;
    } else {
        R(5) = R(3) + 24;
    }
    R(0) = gm_u8(R(5) + 0);
    gm_set_u8(R(3) + 12, R(0));
    R(0) = gm_u32(R(3) + 32);
    R(4) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 13, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    R(0) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 14, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 15, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(3) + 28;
    } else {
        R(5) = R(3) + 24;
    }
    R(0) = gm_u8(R(5) + 0);
    gm_set_u8(R(3) + 16, R(0));
    R(0) = gm_u32(R(3) + 32);
    R(4) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 17, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 18, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 19, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(3) + 28;
    } else {
        R(5) = R(3) + 24;
    }
    R(0) = gm_u8(R(5) + 0);
    R(4) = 0x80810000u;
    gm_set_u8(R(3) + 20, R(0));
    R(10) = DIV255_MAGIC;
    R(0) = gm_u8(R(3) + 11);
    R(4) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 21, R(4));
    R(7) = gm_u8(R(3) + 66);
    R(4) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 22, R(4));
    R(6) = (int32_t)R(0) * (int32_t)R(7);
    R(4) = gm_u8(R(3) + 15);
    R(0) = gm_u8(R(3) + 19);
    R(8) = gm_u8(R(5) + 3);
    R(5) = (int32_t)R(0) * (int32_t)R(7);
    R(0) = (int32_t)R(8) * (int32_t)R(7);
    R(4) = (int32_t)R(4) * (int32_t)R(7);
    R(8) = ((int64_t)(int32_t)R(10) * (int32_t)R(6)) >> 32;
    R(7) = ((int64_t)(int32_t)R(10) * (int32_t)R(4)) >> 32;
    R(6) = R(8) + R(6);
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(8) = (uint32_t)(v_ >> 7); }
    R(6) = ((int64_t)(int32_t)R(10) * (int32_t)R(5)) >> 32;
    R(9) = rotl32(R(8), 1) & 0x1u;
    R(4) = R(7) + R(4);
    R(7) = R(8) + R(9);
    gm_set_u8(R(3) + 11, R(7));
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(7) = (uint32_t)(v_ >> 7); }
    R(5) = R(6) + R(5);
    R(6) = rotl32(R(7), 1) & 0x1u;
    R(4) = ((int64_t)(int32_t)R(10) * (int32_t)R(0)) >> 32;
    R(6) = R(7) + R(6);
    gm_set_u8(R(3) + 15, R(6));
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(5) = (uint32_t)(v_ >> 7); }
    R(6) = rotl32(R(5), 1) & 0x1u;
    R(0) = R(4) + R(0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(0) = (uint32_t)(v_ >> 7); }
    R(5) = R(5) + R(6);
    R(4) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(3) + 19, R(5));
    R(0) = R(0) + R(4);
    gm_set_u8(R(3) + 23, R(0));
}

/* 0x801898E0 fn_801898E0 (by use) - CharWriter::SetTextColor(from, to)
   called by: textbox_draw_self */
static void char_writer_set_text_color(GM_CTX) {
    R(0) = gm_u32(R(3) + 32);
    R(11) = gm_u8(R(4) + 0);
    R(10) = gm_u8(R(4) + 1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(9) = gm_u8(R(4) + 2);
    R(8) = gm_u8(R(4) + 3);
    R(7) = gm_u8(R(5) + 0);
    R(6) = gm_u8(R(5) + 1);
    R(4) = gm_u8(R(5) + 2);
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 24, R(11));
    gm_set_u8(R(3) + 25, R(10));
    gm_set_u8(R(3) + 26, R(9));
    gm_set_u8(R(3) + 27, R(8));
    gm_set_u8(R(3) + 28, R(7));
    gm_set_u8(R(3) + 29, R(6));
    gm_set_u8(R(3) + 30, R(4));
    gm_set_u8(R(3) + 31, R(0));
    gm_set_u8(R(3) + 8, R(11));
    gm_set_u8(R(3) + 9, R(10));
    gm_set_u8(R(3) + 10, R(9));
    gm_set_u8(R(3) + 11, R(8));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(3) + 28;
    } else {
        R(5) = R(3) + 24;
    }
    R(0) = gm_u8(R(5) + 0);
    gm_set_u8(R(3) + 12, R(0));
    R(0) = gm_u32(R(3) + 32);
    R(4) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 13, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    R(0) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 14, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 15, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(3) + 28;
    } else {
        R(5) = R(3) + 24;
    }
    R(0) = gm_u8(R(5) + 0);
    gm_set_u8(R(3) + 16, R(0));
    R(0) = gm_u32(R(3) + 32);
    R(4) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 17, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 18, R(0));
    R(0) = gm_u8(R(5) + 3);
    gm_set_u8(R(3) + 19, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(3) + 28;
    } else {
        R(5) = R(3) + 24;
    }
    R(0) = gm_u8(R(5) + 0);
    R(4) = 0x80810000u;
    gm_set_u8(R(3) + 20, R(0));
    R(10) = DIV255_MAGIC;
    R(0) = gm_u8(R(3) + 11);
    R(4) = gm_u8(R(5) + 1);
    gm_set_u8(R(3) + 21, R(4));
    R(7) = gm_u8(R(3) + 66);
    R(4) = gm_u8(R(5) + 2);
    gm_set_u8(R(3) + 22, R(4));
    R(6) = (int32_t)R(0) * (int32_t)R(7);
    R(4) = gm_u8(R(3) + 15);
    R(0) = gm_u8(R(3) + 19);
    R(8) = gm_u8(R(5) + 3);
    R(5) = (int32_t)R(0) * (int32_t)R(7);
    R(0) = (int32_t)R(8) * (int32_t)R(7);
    R(4) = (int32_t)R(4) * (int32_t)R(7);
    R(8) = ((int64_t)(int32_t)R(10) * (int32_t)R(6)) >> 32;
    R(7) = ((int64_t)(int32_t)R(10) * (int32_t)R(4)) >> 32;
    R(6) = R(8) + R(6);
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(8) = (uint32_t)(v_ >> 7); }
    R(6) = ((int64_t)(int32_t)R(10) * (int32_t)R(5)) >> 32;
    R(9) = rotl32(R(8), 1) & 0x1u;
    R(4) = R(7) + R(4);
    R(7) = R(8) + R(9);
    gm_set_u8(R(3) + 11, R(7));
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(7) = (uint32_t)(v_ >> 7); }
    R(5) = R(6) + R(5);
    R(6) = rotl32(R(7), 1) & 0x1u;
    R(4) = ((int64_t)(int32_t)R(10) * (int32_t)R(0)) >> 32;
    R(6) = R(7) + R(6);
    gm_set_u8(R(3) + 15, R(6));
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(5) = (uint32_t)(v_ >> 7); }
    R(6) = rotl32(R(5), 1) & 0x1u;
    R(0) = R(4) + R(0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(0) = (uint32_t)(v_ >> 7); }
    R(5) = R(5) + R(6);
    R(4) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(3) + 19, R(5));
    R(0) = R(0) + R(4);
    gm_set_u8(R(3) + 23, R(0));
}

/* 0x80189A60 fn_80189A60 (by use) - CharWriter::GetScaleH
   called by: text_calc_line_rect, fn_8018D540, text_writer_calc_line_rect */
static void char_writer_get_scale_h(GM_CTX) {
    LFS(1, R(3) + 36);
}

/* 0x80189A70 fn_80189A70 (by use) - CharWriter::GetScaleV
   called by: fn_8018BC00, text_writer_c_get_line_height, fn_8018D540, fn_8018DA40, fn_8018E5C0, text_writer_get_line_height, text_writer_calc_line_rect, text_writer_print_impl */
static void char_writer_get_scale_v(GM_CTX) {
    LFS(1, R(3) + 40);
}

/* 0x80189A80 fn_80189A80 (by use) - CharWriter::SetFontSize(width, height): the scales
   called by: textbox_draw_self */
static void char_writer_set_font_size(GM_CTX) {
    I2_FN(0x80189A80u);
    FMR(31, 2);
    FMR(30, 1);
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 72);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80189AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) ^ 0x80000000u;
    NV_R(31, 0x43300000u);
    NV_R(30, 0x802F0000u);
    gm_set_u32(R(1) + 12, R(0));
    { uint32_t ea_ = (uint32_t)(D_I2F_5F08); ctx->f[1].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(31));
    R(3) = gm_u32(R(29) + 72);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    R(12) = gm_u32(R(3) + 0);
    FS(0, F(0) - F(1));
    R(12) = gm_u32(R(12) + 12);
    FS(31, F(31) / F(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x80189B00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) ^ 0x80000000u;
    gm_set_u32(R(1) + 20, R(0));
    { uint32_t ea_ = (uint32_t)(D_I2F_5F08); ctx->f[1].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 16, R(31));
    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    STFS(R(29) + 40, 31);
    FS(0, F(0) - F(1));
    FS(0, F(30) / F(0));
    STFS(R(29) + 36, 0);
}

/* 0x80189B50 fn_80189B50 (by use) - CharWriter::GetFontWidth
   called by: tag_processor_c_process, tag_processor_c_calc_rect, fn_8018B4E0, tag_processor_w_process, tag_processor_w_calc_rect, fn_8018BA40 */
static void char_writer_get_font_width(GM_CTX) {
    I2_FN(0x80189B50u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 72);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80189B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    R(4) = 0x802F0000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = (uint32_t)(D_I2F_5F08); ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    LFS(0, R(31) + 36);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(0) * F(1));
}

/* 0x80189BC0 fn_80189BC0 (by use) - CharWriter::GetFontHeight
   called by: tag_processor_c_calc_rect, tag_processor_w_calc_rect */
static void char_writer_get_font_height(GM_CTX) {
    I2_FN(0x80189BC0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 72);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80189BE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    R(4) = 0x802F0000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = (uint32_t)(D_I2F_5F08); ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    LFS(0, R(31) + 40);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(0) * F(1));
}

/* 0x80189C30 fn_80189C30 (by use) - CharWriter::GetFontAscent
   called by: fn_8018DFF0, text_writer_adjust_cursor */
static void char_writer_get_font_ascent(GM_CTX) {
    I2_FN(0x80189C30u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 72);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80189C58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    R(4) = 0x802F0000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = (uint32_t)(D_I2F_5F08); ctx->f[2].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    LFS(0, R(31) + 40);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(1, F(0) * F(1));
}

/* 0x80189CA0 fn_80189CA0 (by use) - CharWriter::IsWidthFixed
   called by: text_calc_line_rect, tag_processor_c_process, tag_processor_c_calc_rect, fn_8018B4E0, tag_processor_w_process, tag_processor_w_calc_rect, fn_8018BA40, fn_8018D540, ... (9 in all) */
static void char_writer_is_width_fixed(GM_CTX) {
    R(3) = gm_u8(R(3) + 67);
}

/* 0x80189CB0 fn_80189CB0 (by use) - CharWriter::GetFixedWidth
   called by: text_calc_line_rect, tag_processor_c_process, tag_processor_c_calc_rect, fn_8018B4E0, tag_processor_w_process, tag_processor_w_calc_rect, fn_8018BA40, fn_8018D540, ... (9 in all) */
static void char_writer_get_fixed_width(GM_CTX) {
    LFS(1, R(3) + 68);
}

/* 0x80189CC0 fn_80189CC0 (by use) - CharWriter::Print(character): returns its width
   called by: fn_8018DA40, text_writer_print_impl */
static void char_writer_print(GM_CTX) {
    I2_FN(0x80189CC0u);
    R(5) = R(4);
    R(0) = 0x43300000u;
    R(4) = R(1) + 8;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 72);
    gm_set_u32(R(1) + 32, R(0));
    R(12) = gm_u32(R(3) + 0);
    gm_set_u32(R(1) + 40, R(0));
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x80189D04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 67);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(1) + 14);
        R(3) = 0x802F0000u;
        R(0) = gm_u8(R(1) + 12);
        R(4) = (uint32_t)(int8_t)R(4);
        { uint32_t ea_ = (uint32_t)(D_I2F_5F08); ctx->f[3].u = ld64(base, ea_); }
        R(0) = (uint32_t)(int8_t)R(0);
        LFS(1, R(31) + 36);
        R(3) = R(4) ^ 0x80000000u;
        gm_set_u32(R(1) + 36, R(3));
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 44, R(0));
        { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[2].u = ld64(base, ea_); }
        { uint32_t ea_ = (uint32_t)(R(1) + 40); ctx->f[0].u = ld64(base, ea_); }
        FS(2, F(2) - F(3));
        FS(0, F(0) - F(3));
        FS(31, F(2) * F(1));
        FS(1, F(0) * F(1));
    } else {
        R(4) = gm_u8(R(1) + 14);
        R(5) = 0x802F0000u;
        R(0) = gm_u8(R(1) + 12);
        R(3) = 0x802F0000u;
        R(4) = (uint32_t)(int8_t)R(4);
        { uint32_t ea_ = (uint32_t)(D_I2F_5F08); ctx->f[4].u = ld64(base, ea_); }
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(R(1) + 36, R(4));
        R(0) = (uint32_t)(int8_t)R(0);
        LFS(3, R(31) + 36);
        { uint32_t ea_ = (uint32_t)(R(1) + 32); ctx->f[0].u = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 44, R(0));
        FS(2, F(0) - F(4));
        LFS(31, R(31) + 68);
        { uint32_t ea_ = (uint32_t)(R(1) + 40); ctx->f[0].u = ld64(base, ea_); }
        LFS(1, F_0_5_5F10);
        FS(2, F(2) * F(3));
        FS(0, F(0) - F(4));
        FS(2, F(31) - F(2));
        FS(0, F(0) * F(3));
        FS(1, F(2) * F(1));
        FS(1, F(1) + F(0));
    }
    LFS(0, R(31) + 44);
    R(3) = R(31);
    LFS(2, R(31) + 48);
    R(4) = R(1) + 8;
    FS(1, F(0) + F(1));
    LFS(3, R(31) + 52);
    BL(0x80189DD0u, hle_fn_80189E70);
    LFS(0, R(31) + 44);
    FMR(1, 31);
    FS(0, F(0) + F(31));
    STFS(R(31) + 44, 0);
}

/* 0x80189E00 fn_80189E00 (by use) - CharWriter::SetCursor(x, y)
   called by: textbox_draw_self, text_calc_string_rect, tag_processor_c_process, tag_processor_c_calc_rect, fn_8018B470, tag_processor_w_process, tag_processor_w_calc_rect, fn_8018B9D0, ... (24 in all) */
static void char_writer_set_cursor(GM_CTX) {
    STFS(R(3) + 44, 1);
    STFS(R(3) + 48, 2);
}

/* 0x80189E10 fn_80189E10 (by use) - CharWriter::SetCursorX
   called by: textbox_draw_self, text_calc_line_rect, tag_processor_c_process, tag_processor_c_calc_rect, fn_8018B4E0, tag_processor_w_process, tag_processor_w_calc_rect, fn_8018BA40, ... (14 in all) */
static void char_writer_set_cursor_x(GM_CTX) {
    STFS(R(3) + 44, 1);
}

/* 0x80189E20 fn_80189E20 (by use) - CharWriter::SetCursorY
   called by: fn_8018DA40, fn_8018DFF0, text_writer_print_impl, text_writer_adjust_cursor */
static void char_writer_set_cursor_y(GM_CTX) {
    STFS(R(3) + 48, 1);
}

/* 0x80189E30 fn_80189E30 (by use) - CharWriter::MoveCursorX
   called by: fn_8018DA40, text_writer_print_impl */
static void char_writer_move_cursor_x(GM_CTX) {
    LFS(0, R(3) + 44);
    FS(0, F(0) + F(1));
    STFS(R(3) + 44, 0);
}

/* 0x80189E40 fn_80189E40 (by use) - CharWriter::MoveCursorY
   called by: fn_8018DA40, text_writer_print_impl */
static void char_writer_move_cursor_y(GM_CTX) {
    LFS(0, R(3) + 48);
    FS(0, F(0) + F(1));
    STFS(R(3) + 48, 0);
}

/* 0x80189E50 fn_80189E50 (by use) - CharWriter::GetCursorX
   called by: text_calc_line_rect, tag_processor_c_process, tag_processor_c_calc_rect, fn_8018B4E0, tag_processor_w_process, tag_processor_w_calc_rect, fn_8018BA40, fn_8018CC80, ... (19 in all) */
static void char_writer_get_cursor_x(GM_CTX) {
    LFS(1, R(3) + 44);
}

/* 0x80189E60 fn_80189E60 (by use) - CharWriter::GetCursorY
   called by: tag_processor_c_process, tag_processor_c_calc_rect, fn_8018B470, tag_processor_w_process, tag_processor_w_calc_rect, fn_8018B9D0, fn_8018CC80, fn_8018CEB0, ... (16 in all) */
static void char_writer_get_cursor_y(GM_CTX) {
    LFS(1, R(3) + 48);
}

/* 0x80189E70 fn_80189E70 (by use) - CharWriter::PrintGlyph: the texture if it is another one, then a quad
   called by: char_writer_print */
static void char_writer_print_glyph(GM_CTX) {
    I2_FN(0x80189E70u);
    NV_R(25, gm_u8(R(4) + 5));
    NV_R(31, 0x43300000u);
    R(6) = gm_u16(R(4) + 16);
    R(11) = 0;
    NV_R(24, gm_u8(R(4) + 7));
    NV_R(26, 0x802F0000u);
    R(0) = R(6) + R(25);
    R(8) = gm_u16(R(4) + 18);
    R(5) = gm_u16(R(4) + 12);
    R(6) = rotl32(R(6), 15) & 0xFFFF8000u;
    R(7) = R(8) + R(24);
    R(8) = rotl32(R(8), 15) & 0xFFFF8000u;
    NV_R(30, divwu(R(6), R(5)));
    R(6) = gm_u16(R(4) + 14);
    NV_R(27, rotl32(R(0), 15) & 0xFFFF8000u);
    R(0) = gm_u32(R(4) + 0);
    R(12) = rotl32(R(7), 15) & 0xFFFF8000u;
    R(10) = gm_u32(R(3) + 56);
    NV_R(29, divwu(R(8), R(6)));
    R(8) = 0x80380000u;
    R(7) = gm_u32(CW_LOADED_TEXTURE);
    FMR(29, 3);
    R(9) = gm_u32(R(3) + 60);
    FMR(27, 1);
    NV_R(28, divwu(R(27), R(5)));
    cr_cmp_s(ctx, 0, (int32_t)R(11), (int32_t)R(7));
    gm_set_u32(R(1) + 60, R(25));
    FMR(28, 2);
    { uint32_t ea_ = (uint32_t)(D_U2F_5F18); ctx->f[5].u = ld64(base, ea_); }
    NV_R(27, R(3));
    gm_set_u32(R(1) + 56, R(31));
    R(7) = divwu(R(12), R(6));
    { uint32_t ea_ = (uint32_t)(R(1) + 56); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 64, R(31));
    NV_R(31, R(30) & 0xFFFFu);
    FS(3, F(0) - F(5));
    LFS(0, R(3) + 36);
    FS(4, F(3) * F(0));
    gm_set_u32(R(1) + 68, R(24));
    NV_R(30, R(29) & 0xFFFFu);
    NV_R(29, R(28) & 0xFFFFu);
    { uint32_t ea_ = (uint32_t)(R(1) + 64); ctx->f[3].u = ld64(base, ea_); }
    NV_R(28, R(7) & 0xFFFFu);
    FS(31, F(1) + F(4));
    LFS(0, R(3) + 40);
    FS(1, F(3) - F(5));
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(0));
    FS(0, F(1) * F(0));
    gm_set_u32(R(1) + 16, R(10));
    FS(30, F(2) + F(0));
    gm_set_u32(R(1) + 20, R(9));
    if (!CR_BIT(ctx, 2)) {
        R(11) = 1;
    } else {
        R(7) = CW_LOADED_TEXTURE;
        R(3) = gm_u32(R(7) + 4);
        cr_cmp_u(ctx, 0, R(0), R(3));
        if (!CR_BIT(ctx, 2)) {
            R(11) = 1;
        } else {
            R(3) = gm_u32(R(7) + 8);
            cr_cmp_s(ctx, 0, (int32_t)R(10), (int32_t)R(3));
            if (!CR_BIT(ctx, 2)) {
                R(11) = 1;
            } else {
                R(3) = gm_u32(R(7) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(9), (int32_t)R(3));
                if (!CR_BIT(ctx, 2)) R(11) = 1;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
    if (!CR_BIT(ctx, 2)) {
        R(7) = gm_u32(R(4) + 8);
        R(4) = R(0);
        R(3) = R(1) + 24;
        R(8) = 0;
        R(9) = 0;
        R(10) = 0;
        BL(0x80189FD0u, GXInitTexObj_801C6D90);
        R(3) = 0x802F0000u;
        R(4) = gm_u32(R(27) + 56);
        LFS(1, F_0_5F00);
        R(3) = R(1) + 24;
        R(5) = gm_u32(R(27) + 60);
        R(6) = 0;
        FMR(2, 1);
        R(7) = 0;
        FMR(3, 1);
        R(8) = 0;
        BL(0x80189FFCu, GXInitTexObjLOD_801C6FF0);
        R(3) = R(1) + 24;
        R(4) = 0;
        BL(0x8018A008u, GXLoadTexObj_801C74C0);
        R(6) = 0x80380000u;
        R(7) = gm_u32(R(1) + 8);
        R(4) = CW_LOADED_TEXTURE;
        R(5) = gm_u32(R(1) + 12);
        R(3) = gm_u32(R(1) + 16);
        R(0) = gm_u32(R(1) + 20);
        gm_set_u32(CW_LOADED_TEXTURE, R(7));
        gm_set_u32(R(4) + 4, R(5));
        gm_set_u32(R(4) + 8, R(3));
        gm_set_u32(R(4) + 12, R(0));
    }
    R(3) = 128;
    R(4) = 0;
    R(5) = 4;
    BL(0x8018A040u, GXBegin_801C5570);
    R(3) = 0xCC010000u;
    STFS(R(3) - 32768, 27);
    STFS(R(3) - 32768, 28);
    STFS(R(3) - 32768, 29);
    R(0) = gm_u32(R(27) + 8);
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u16(R(3) - 32768, R(31));
    gm_set_u16(R(3) - 32768, R(30));
    STFS(R(3) - 32768, 31);
    STFS(R(3) - 32768, 28);
    STFS(R(3) - 32768, 29);
    R(0) = gm_u32(R(27) + 12);
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u16(R(3) - 32768, R(29));
    gm_set_u16(R(3) - 32768, R(30));
    STFS(R(3) - 32768, 31);
    STFS(R(3) - 32768, 30);
    STFS(R(3) - 32768, 29);
    R(0) = gm_u32(R(27) + 20);
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u16(R(3) - 32768, R(29));
    gm_set_u16(R(3) - 32768, R(28));
    STFS(R(3) - 32768, 27);
    STFS(R(3) - 32768, 30);
    STFS(R(3) - 32768, 29);
    R(0) = gm_u32(R(27) + 16);
    gm_set_u32(R(3) - 32768, R(0));
    gm_set_u16(R(3) - 32768, R(31));
    gm_set_u16(R(3) - 32768, R(28));
    R(11) = R(1) + 112;
}

/* 0x8018A100 fn_8018A100 (by use) - CharWriter::SetupGXWithColorMapping
   called by: char_writer_setup_gx */
static void char_writer_setup_gx_mapping(GM_CTX) {
    I2_FN(0x8018A100u);
    R(5) = 0x80380000u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(CW_FOG_INIT);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80380000u;
        R(4) = 0;
        R(0) = 1;
        gm_set_u32(CW_FOG_COLOR, R(4));
        gm_set_u8(CW_FOG_INIT, R(0));
    }
    R(3) = 0x802F0000u;
    R(4) = 0x80380000u;
    LFS(1, F_0_5F00);
    R(3) = 0;
    R(0) = gm_u32(CW_FOG_COLOR);
    R(4) = R(1) + 8;
    FMR(2, 1);
    gm_set_u32(R(1) + 8, R(0));
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8018A16Cu, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8018A184u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 17;
    R(5) = 0;
    BL(0x8018A194u, fn_801C8700);
    R(3) = 1;
    BL(0x8018A19Cu, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8018A1BCu, GXSetChanCtrl_801C6AF0);
    R(3) = 5;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8018A1DCu, GXSetChanCtrl_801C6AF0);
    R(3) = 1;
    BL(0x8018A1E4u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    R(4) = 1;
    R(5) = 4;
    R(6) = 60;
    R(7) = 0;
    R(8) = 125;
    BL(0x8018A200u, GXSetTexCoordGen2_801C47D0);
    R(3) = 0;
    BL(0x8018A208u, GXSetNumIndStages_801C8110);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8018A21Cu, GXSetBlendMode_801C8DC0);
    R(3) = 2;
    BL(0x8018A224u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8018A22Cu, GXSetTevDirect_801C8130);
    R(3) = 1;
    BL(0x8018A234u, GXSetTevDirect_801C8130);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8018A244u, GXSetTevSwapMode_801C8600);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    BL(0x8018A254u, GXSetTevSwapMode_801C8600);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 255;
    BL(0x8018A268u, GXSetTevOrder_801C8790);
    R(0) = gm_u32(R(30) + 0);
    R(4) = R(1) + 16;
    gm_set_u32(R(1) + 16, R(0));
    R(3) = 1;
    BL(0x8018A27Cu, GXSetTevColor_801C8430);
    R(0) = gm_u32(R(31) + 0);
    R(4) = R(1) + 12;
    gm_set_u32(R(1) + 12, R(0));
    R(3) = 2;
    BL(0x8018A290u, GXSetTevColor_801C8430);
    R(3) = 0;
    R(4) = 2;
    R(5) = 4;
    R(6) = 8;
    R(7) = 15;
    BL(0x8018A2A8u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 1;
    R(5) = 2;
    R(6) = 4;
    R(7) = 7;
    BL(0x8018A2C0u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8018A2DCu, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8018A2F8u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    R(4) = 255;
    R(5) = 255;
    R(6) = 4;
    BL(0x8018A30Cu, GXSetTevOrder_801C8790);
    R(3) = 1;
    R(4) = 15;
    R(5) = 0;
    R(6) = 10;
    R(7) = 15;
    BL(0x8018A324u, GXSetTevColorIn_801C82F0);
    R(3) = 1;
    R(4) = 7;
    R(5) = 0;
    R(6) = 5;
    R(7) = 7;
    BL(0x8018A33Cu, GXSetTevAlphaIn_801C8330);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8018A358u, GXSetTevColorOp_801C8370);
    R(3) = 1;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8018A374u, GXSetTevAlphaOp_801C83D0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8018A38Cu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 11;
    R(5) = 1;
    R(6) = 5;
    R(7) = 0;
    BL(0x8018A3A4u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 13;
    R(5) = 1;
    R(6) = 2;
    R(7) = 15;
    BL(0x8018A3BCu, GXSetVtxAttrFmt_801C40B0);
    BL(0x8018A3C0u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8018A3CCu, GXSetVtxDesc_801C37C0);
    R(3) = 11;
    R(4) = 1;
    BL(0x8018A3D8u, GXSetVtxDesc_801C37C0);
    R(3) = 13;
    R(4) = 1;
    BL(0x8018A3E4u, GXSetVtxDesc_801C37C0);
}


/* ================================================================== nw4hbm::ut: Font, the lists */

/* 0x8018A400 fn_8018A400 (by use) - Font::InitReaderFunc(encoding)
   called by: res_font_set_resource */
static void font_init_reader(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = FONT_READERS;
    if (CR_BIT(ctx, 2)) {
        R(4) = FONT_READERS;
        R(5) = gm_u32(FONT_READERS);
        R(0) = gm_u32(R(4) + 4);
        gm_set_u32(R(3) + 8, R(0));
        gm_set_u32(R(3) + 4, R(5));
        R(0) = gm_u32(R(4) + 8);
        gm_set_u32(R(3) + 12, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
        if (CR_BIT(ctx, 2)) {
            R(4) = FONT_READERS_C;
            R(5) = gm_u32(FONT_READERS_C);
            R(0) = gm_u32(R(4) + 4);
            gm_set_u32(R(3) + 8, R(0));
            gm_set_u32(R(3) + 4, R(5));
            R(0) = gm_u32(R(4) + 8);
            gm_set_u32(R(3) + 12, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
            if (CR_BIT(ctx, 2)) {
                R(4) = FONT_READERS_18;
                R(5) = gm_u32(FONT_READERS_18);
                R(0) = gm_u32(R(4) + 4);
                gm_set_u32(R(3) + 8, R(0));
                gm_set_u32(R(3) + 4, R(5));
                R(0) = gm_u32(R(4) + 8);
                gm_set_u32(R(3) + 12, R(0));
            } else {
                R(4) = FONT_READERS_24;
                R(5) = gm_u32(FONT_READERS_24);
                R(0) = gm_u32(R(4) + 4);
                gm_set_u32(R(3) + 8, R(0));
                gm_set_u32(R(3) + 4, R(5));
                R(0) = gm_u32(R(4) + 8);
                gm_set_u32(R(3) + 12, R(0));
            }
        }
    }
}

/* 0x8018A4B0 fn_8018A4B0 (by use) - ut::detail::LinkListImpl's destructor: takes every node out
   called by: fn_80175440, fn_8017F560, fn_8017F610, fn_8017F980, material_dtor, pane_dtor */
static void link_list_dtor(GM_CTX) {
    I2_FN(0x8018A4B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(7) = gm_u32(R(3) + 4);
        R(6) = R(3) + 4;
        R(0) = 0;
        for (;;) {
            cr_cmp_u(ctx, 0, R(7), R(6));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(8) = gm_u32(R(7) + 0);
            R(5) = gm_u32(R(7) + 4);
            gm_set_u32(R(8) + 4, R(5));
            gm_set_u32(R(5) + 0, R(8));
            R(5) = gm_u32(R(3) + 0);
            R(5) = R(5) - 1;
            gm_set_u32(R(3) + 0, R(5));
            gm_set_u32(R(7) + 0, R(0));
            gm_set_u32(R(7) + 4, R(0));
            R(7) = R(8);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(31);
            BL(0x8018A51Cu, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8018A540 fn_8018A540 (by use) - LinkListImpl::Erase(iterator)
   called by: fn_8017F560, fn_8017F610, fn_8017F980, material_unbind_animation, pane_dtor, pane_unbind_animation_self */
static void link_list_erase(GM_CTX) {
    R(6) = gm_u32(R(4) + 0);
    R(0) = 0;
    R(5) = gm_u32(R(6) + 0);
    for (;;) {
        cr_cmp_u(ctx, 0, R(6), R(5));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(5);
            return;
        }
        GM_LOOP();
        R(7) = gm_u32(R(6) + 0);
        R(4) = gm_u32(R(6) + 4);
        gm_set_u32(R(7) + 4, R(4));
        gm_set_u32(R(4) + 0, R(7));
        R(4) = gm_u32(R(3) + 0);
        R(4) = R(4) - 1;
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(6) + 0, R(0));
        gm_set_u32(R(6) + 4, R(0));
        R(6) = R(7);
    }
}

/* 0x8018A590 fn_8018A590 (by use) - LinkListImpl::Insert(iterator, node)
   called by: fn_8017F450, fn_8017F6E0, fn_8017FDC0, material_add_animation_link, pane_append_child, pane_add_animation_link */
static void link_list_insert(GM_CTX) {
    R(4) = gm_u32(R(4) + 0);
    R(6) = gm_u32(R(4) + 4);
    gm_set_u32(R(5) + 4, R(6));
    gm_set_u32(R(5) + 0, R(4));
    gm_set_u32(R(4) + 4, R(5));
    gm_set_u32(R(6) + 0, R(5));
    R(4) = gm_u32(R(3) + 0);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 0, R(0));
    R(3) = R(5);
}

/* 0x8018A5C0 fn_8018A5C0 (by use) - ut::List_Init(list, link's offset)
   called by: fn_80175510 */
static void mem_init_list(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u16(R(3) + 8, R(0));
    gm_set_u16(R(3) + 10, R(4));
}

/* 0x8018A5E0 MEMAppendListObject - ut::List_Append
   called by: fn_80171C60, fn_801723C0 */
static void mem_append_list_object(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(6) = gm_u16(R(3) + 10);
        R(0) = 0;
        R(5) = gm_u32(R(3) + 4);
        { uint32_t ea_ = R(6) + R(4); st32(base, ea_, R(5)); R(6) = ea_; }
        gm_set_u32(R(6) + 4, R(0));
        R(5) = gm_u32(R(3) + 4);
        R(0) = gm_u16(R(3) + 10);
        R(5) = R(5) + R(0);
        gm_set_u32(R(5) + 4, R(4));
        R(5) = gm_u16(R(3) + 8);
        gm_set_u32(R(3) + 4, R(4));
        R(0) = R(5) + 1;
        gm_set_u16(R(3) + 8, R(0));
    } else {
        R(5) = gm_u16(R(3) + 10);
        R(0) = 0;
        R(5) = R(4) + R(5);
        gm_set_u32(R(5) + 4, R(0));
        gm_set_u32(R(5) + 0, R(0));
        R(5) = gm_u16(R(3) + 8);
        gm_set_u32(R(3) + 0, R(4));
        R(0) = R(5) + 1;
        gm_set_u32(R(3) + 4, R(4));
        gm_set_u16(R(3) + 8, R(0));
    }
}

/* 0x8018A650 fn_8018A650 (by use) - ut::List_Remove
   called by: fn_80171B00, fn_80171D40, fn_80172190, fn_801726A0 */
static void mem_remove_list_object(GM_CTX) {
    R(0) = gm_u16(R(3) + 10);
    R(6) = R(4) + R(0);
    R(4) = gm_u32(R(4) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + R(0);
        R(0) = gm_u32(R(6) + 4);
        gm_set_u32(R(4) + 4, R(0));
    } else {
        R(0) = gm_u32(R(6) + 4);
        gm_set_u32(R(3) + 0, R(0));
    }
    R(5) = gm_u32(R(6) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 10);
        R(4) = gm_u32(R(6) + 0);
        gm_set_u32(R(5) + R(0), R(4));
    } else {
        R(0) = gm_u32(R(6) + 0);
        gm_set_u32(R(3) + 4, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(6) + 0, R(0));
    gm_set_u32(R(6) + 4, R(0));
    R(4) = gm_u16(R(3) + 8);
    R(0) = R(4) - 1;
    gm_set_u16(R(3) + 8, R(0));
}

/* 0x8018A6C0 MEMGetNextListObject - ut::List_GetNext(list, object, or 0 for the first)
   called by: fn_80171B00, fn_80171D40, fn_80172190, fn_801726A0 */
static void mem_get_next_list_object(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 10);
        R(3) = R(4) + R(0);
        R(3) = gm_u32(R(3) + 4);
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x8018A6E0 fn_8018A6E0 (by use) - ut::List_GetNth
   called by: fn_80171BC0, fn_80171DE0, fn_80171E10, fn_80172000, fn_80172080, fn_80172100, fn_801727C0, fn_80172840 */
static void mem_get_nth_list_object(GM_CTX) {
    R(6) = 0;
    R(5) = 0;
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(3) + 0);
        } else {
            R(0) = gm_u16(R(3) + 10);
            R(5) = R(5) + R(0);
            R(5) = gm_u32(R(5) + 4);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(6));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(5);
            return;
        }
        R(6) = R(6) + 1;
    }
}


/* ================================================================== nw4hbm::ut: ResFont */

/* 0x8018A730 fn_8018A730 (by use) - ut::ResFont's constructor
   called by: textbox_ctor */
static void res_font_ctor(GM_CTX) {
    I2_FN(0x8018A730u);
    NV_R(31, R(3));
    BL(0x8018A748u, hle_fn_8018AA30);
    R(3) = R(31);
    R(4) = VT_RES_FONT;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x8018A770 fn_8018A770 (by use) - ResFont's destructor
   called by: the table at 8032C718 */
static void res_font_dtor(GM_CTX) {
    I2_FN(0x8018A770u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8018A79Cu, hle_fn_8018AA80);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x8018A7ACu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8018A7D0 fn_8018A7D0 (by use) - ResFont::SetResource(file): 0 if it is not a font, or one is set
   called by: textbox_ctor */
static void res_font_set_resource(GM_CTX) {
    I2_FN(0x8018A7D0u);
    R(5) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(4) + 0);
        R(0) = R(3) + 0xADBA0000u;
        cr_cmp_u(ctx, 0, R(0), 0x4E55u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(4) + 6);
            cr_cmp_u(ctx, 0, R(0), 0x104u);
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x52460000u;
                R(3) = R(31);
                R(4) = R(4) + 20052;
                R(5) = 258;
                R(6) = 2;
                BL(0x8018A8A4u, hle_fn_80188860);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
            } else {
                R(4) = 0x52460000u;
                R(3) = R(31);
                R(4) = R(4) + 20052;
                R(5) = 260;
                R(6) = 2;
                BL(0x8018A87Cu, hle_fn_80188860);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
            }
            R(3) = R(31);
            BL(0x8018A8BCu, hle_fn_8018A920);
            R(5) = R(3);
        } else {
            R(0) = gm_u16(R(4) + 12);
            R(3) = gm_u16(R(4) + 14);
            R(4) = R(4) + R(0);
            ctx->ctr = R(3);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 1)) {
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(3) = gm_u32(R(4) + 0);
                    R(0) = R(3) + 0xB9B70000u;
                    cr_cmp_u(ctx, 0, R(0), 0x4E46u);
                    if (CR_BIT(ctx, 2)) {
                        R(5) = R(4) + 8;
                        break;
                    }
                    R(0) = gm_u32(R(4) + 4);
                    R(4) = R(4) + R(0);
                    ctx->ctr--;
                    if (ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x8018A8DCu, hle_fn_8018AAC0);
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 84);
            ctx->ctr = R(12);
            { ctx->lr = 0x8018A8F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = R(30);
            BL(0x8018A8FCu, hle_fn_8018A400);
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x8018A920 fn_8018A920 (by use) - ResFont::Rebuild: the file's offsets to addresses (once), and its information block
   called by: res_font_set_resource */
static void res_font_rebuild(GM_CTX) {
    R(0) = gm_u16(R(3) + 12);
    R(6) = 0;
    R(7) = 0;
    R(5) = R(3) + R(0);
    for (;;) {
        R(0) = gm_u16(R(3) + 14);
        cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(4) = 0x52460000u;
            R(0) = R(4) + 20053;
            gm_set_u32(R(3) + 0, R(0));
            R(3) = R(6);
            return;
        }
        GM_LOOP();
        R(4) = gm_u32(R(5) + 0);
        R(0) = R(4) + 0xB9B70000u;
        cr_cmp_u(ctx, 0, R(0), 0x4E46u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(5) + 16);
            R(6) = R(5) + 8;
            R(0) = R(3) + R(0);
            gm_set_u32(R(5) + 16, R(0));
            R(0) = gm_u32(R(5) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) + R(0);
                gm_set_u32(R(6) + 12, R(0));
            }
            R(0) = gm_u32(R(6) + 16);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) + R(0);
                gm_set_u32(R(6) + 16, R(0));
            }
        } else {
            R(0) = R(4) + 0xABB90000u;
            cr_cmp_u(ctx, 0, R(0), 0x4C50u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(5) + 28);
                R(0) = R(3) + R(0);
                gm_set_u32(R(5) + 28, R(0));
            } else {
                R(0) = R(4) + 0xBCA90000u;
                cr_cmp_u(ctx, 0, R(0), 0x4448u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(5) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(3) + R(0);
                        gm_set_u32(R(5) + 12, R(0));
                    }
                } else {
                    R(0) = R(4) + 0xBCB30000u;
                    cr_cmp_u(ctx, 0, R(0), 0x4150u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(5) + 16);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = R(3) + R(0);
                            gm_set_u32(R(5) + 16, R(0));
                        }
                    } else {
                        R(0) = R(4) + 0xB8B40000u;
                        cr_cmp_u(ctx, 0, R(0), 0x4752u);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 0;
                            return;
                        }
                    }
                }
            }
        }
        R(0) = gm_u32(R(5) + 4);
        R(7) = R(7) + 1;
        R(5) = R(5) + R(0);
    }
}

/* 0x8018AA30 fn_8018AA30 (by use) - ut::detail::ResFontBase's constructor
   called by: res_font_ctor */
static void res_font_base_ctor(GM_CTX) {
    R(7) = 0x80330000u;
    R(4) = VT_FONT;
    gm_set_u32(R(3) + 0, R(4));
    R(0) = 0;
    { uint32_t ea_ = FONT_READER_CP1252; R(6) = ld32(base, ea_); R(7) = ea_; }
    R(4) = VT_RES_FONT_BASE;
    R(5) = gm_u32(FONT_READER_CP1252_4);
    gm_set_u32(R(3) + 8, R(5));
    gm_set_u32(R(3) + 4, R(6));
    R(5) = gm_u32(FONT_READER_CP1252_8);
    gm_set_u32(R(3) + 12, R(5));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(0));
}

/* 0x8018AA80 fn_8018AA80 (by use) - ResFontBase's destructor
   called by: the table at 8032C808, res_font_dtor */
static void res_font_base_dtor(GM_CTX) {
    I2_FN(0x8018AA80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x8018AAA8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x8018AAC0 fn_8018AAC0 (by use) - ResFontBase::SetResourceBuffer
   called by: res_font_set_resource */
static void res_font_set_buffer(GM_CTX) {
    gm_set_u32(R(3) + 16, R(4));
    gm_set_u32(R(3) + 20, R(5));
}

/* 0x8018AAD0 fn_8018AAD0 (by use) - ResFontBase::GetWidth
   called by: the table at 8032C71C, the table at 8032C80C */
static void res_font_get_width(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u8(R(3) + 21);
}

/* 0x8018AAE0 fn_8018AAE0 (by use) - ResFontBase::GetHeight
   called by: the table at 8032C720, the table at 8032C810 */
static void res_font_get_height(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u8(R(3) + 20);
}

/* 0x8018AAF0 fn_8018AAF0 (by use) - ResFontBase::GetAscent
   called by: the table at 8032C724, the table at 8032C814 */
static void res_font_get_ascent(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u8(R(3) + 22);
}

/* 0x8018AB00 fn_8018AB00 (by use) - ResFontBase::GetDescent
   called by: the table at 8032C728, the table at 8032C818 */
static void res_font_get_descent(GM_CTX) {
    R(4) = gm_u32(R(3) + 20);
    R(3) = gm_u8(R(4) + 22);
    R(0) = gm_u8(R(4) + 20);
    R(3) = R(0) - R(3);
}

/* 0x8018AB20 fn_8018AB20 (by use) - ResFontBase::GetBaselinePos
   called by: the table at 8032C72C, the table at 8032C81C */
static void res_font_get_baseline(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u32(R(3) + 8);
    R(3) = gm_u8(R(3) + 2);
    R(3) = (uint32_t)(int8_t)R(3);
}

/* 0x8018AB40 fn_8018AB40 (by use) - ResFontBase::GetCellHeight
   called by: the table at 8032C730, the table at 8032C820 */
static void res_font_get_cell_height(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u32(R(3) + 8);
    R(3) = gm_u8(R(3) + 1);
}

/* 0x8018AB50 fn_8018AB50 (by use) - ResFontBase::GetCellWidth
   called by: the table at 8032C734, the table at 8032C824 */
static void res_font_get_cell_width(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u32(R(3) + 8);
    R(3) = gm_u8(R(3) + 0);
}

/* 0x8018AB60 fn_8018AB60 (by use) - ResFontBase::GetMaxCharWidth
   called by: the table at 8032C738, the table at 8032C828 */
static void res_font_get_max_char_width(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u32(R(3) + 8);
    R(3) = gm_u8(R(3) + 3);
}

/* 0x8018AB70 fn_8018AB70 (by use) - ResFontBase::GetType: 2
   called by: the table at 8032C73C, the table at 8032C82C */
static void res_font_get_type(GM_CTX) {
    R(3) = 2;
}

/* 0x8018AB80 fn_8018AB80 (by use) - ResFontBase::GetTextureFormat
   called by: the table at 8032C740, the table at 8032C830 */
static void res_font_get_texture_format(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u32(R(3) + 8);
    R(3) = gm_u16(R(3) + 10);
}

/* 0x8018AB90 fn_8018AB90 (by use) - ResFontBase::GetLineFeed
   called by: the table at 8032C744, the table at 8032C834 */
static void res_font_get_line_feed(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u8(R(3) + 1);
    R(3) = (uint32_t)(int8_t)R(3);
}

/* 0x8018ABA0 fn_8018ABA0 (by use) - ResFontBase::GetDefaultCharWidths
   called by: the table at 8032C748, the table at 8032C838 */
static void res_font_get_default_widths(GM_CTX) {
    R(4) = gm_u32(R(3) + 20);
    R(0) = gm_u16(R(4) + 4);
    R(3) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(0) = gm_u8(R(4) + 6);
    R(3) = (rotl32(R(0), 8) & 0xFF00u) | (R(3) & ~0xFF00u);
}

/* 0x8018ABC0 fn_8018ABC0 (by use) - ResFontBase::SetDefaultCharWidths
   called by: the table at 8032C74C, the table at 8032C83C */
static void res_font_set_default_widths(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(0) = gm_u8(R(4) + 0);
    gm_set_u8(R(3) + 4, R(0));
    R(0) = gm_u8(R(4) + 1);
    gm_set_u8(R(3) + 5, R(0));
    R(0) = gm_u8(R(4) + 2);
    gm_set_u8(R(3) + 6, R(0));
}

/* 0x8018ABE0 fn_8018ABE0 (by use) - ResFontBase::SetAlternateChar
   called by: the table at 8032C750, the table at 8032C840 */
static void res_font_set_alternate_char(GM_CTX) {
    I2_FN(0x8018ABE0u);
    R(5) = R(4);
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + 20);
    R(6) = gm_u32(R(6) + 16);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x10000u;
            R(5) = R(3) - 1;
            break;
        }
        GM_LOOP();
        R(0) = gm_u16(R(6) + 0);
        cr_cmp_u(ctx, 0, R(0), R(4));
        if (!CR_BIT(ctx, 1)) {
            R(0) = gm_u16(R(6) + 2);
            cr_cmp_u(ctx, 0, R(4), R(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = R(31);
                R(4) = R(6);
                BL(0x8018AC2Cu, hle_fn_8018AEA0);
                R(5) = R(3);
                break;
            }
        }
        R(6) = gm_u32(R(6) + 8);
    }
    R(0) = R(5) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(4) = gm_u32(R(31) + 20);
        R(3) = 1;
        gm_set_u16(R(4) + 2, R(5));
    }
}

/* 0x8018AC80 fn_8018AC80 (by use) - ResFontBase::SetLineFeed
   called by: the table at 8032C754, the table at 8032C844 */
static void res_font_set_line_feed(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    gm_set_u8(R(3) + 1, R(4));
}

/* 0x8018AC90 fn_8018AC90 (by use) - ResFontBase::GetCharWidth
   called by: the table at 8032C758, the table at 8032C848 */
static void res_font_get_char_width(GM_CTX) {
    I2_FN(0x8018AC90u);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 76);
    ctx->ctr = R(12);
    { ctx->lr = 0x8018ACACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = rotl32(R(3), 16) & 0xFFFFu;
    gm_set_u16(R(1) + 8, R(0));
    R(0) = rotl32(R(3), 24) & 0xFFu;
    R(3) = R(0);
    gm_set_u8(R(1) + 10, R(0));
    R(3) = (uint32_t)(int8_t)R(3);
}

/* 0x8018ACE0 fn_8018ACE0 (by use) - ResFontBase::GetCharWidths
   called by: the table at 8032C75C, the table at 8032C84C */
static void res_font_get_char_widths(GM_CTX) {
    I2_FN(0x8018ACE0u);
    R(5) = R(4);
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + 20);
    R(6) = gm_u32(R(6) + 16);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x10000u;
            R(3) = R(3) - 1;
            break;
        }
        GM_LOOP();
        R(0) = gm_u16(R(6) + 0);
        cr_cmp_u(ctx, 0, R(0), R(4));
        if (!CR_BIT(ctx, 1)) {
            R(0) = gm_u16(R(6) + 2);
            cr_cmp_u(ctx, 0, R(4), R(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = R(31);
                R(4) = R(6);
                BL(0x8018AD2Cu, hle_fn_8018AEA0);
                break;
            }
        }
        R(6) = gm_u32(R(6) + 8);
    }
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 20);
        R(3) = gm_u16(R(3) + 2);
    }
    R(6) = gm_u32(R(31) + 20);
    R(3) = R(3) & 0xFFFFu;
    R(4) = gm_u32(R(6) + 12);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = R(6) + 4;
            break;
        }
        GM_LOOP();
        R(5) = gm_u16(R(4) + 0);
        cr_cmp_u(ctx, 0, R(5), R(3));
        if (!CR_BIT(ctx, 1)) {
            R(0) = gm_u16(R(4) + 2);
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = R(3) - R(5);
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(0) = R(0) - R(3);
                R(3) = R(4) + R(0);
                R(4) = R(3) + 8;
                break;
            }
        }
        R(4) = gm_u32(R(4) + 4);
    }
    R(0) = gm_u16(R(4) + 0);
    R(3) = rotl32(R(0), 16) & 0xFFFF0000u;
    R(0) = gm_u8(R(4) + 2);
    R(3) = (rotl32(R(0), 8) & 0xFF00u) | (R(3) & ~0xFF00u);
}

/* 0x8018ADE0 fn_8018ADE0 (by use) - ResFontBase::GetGlyph(glyph, character)
   called by: the table at 8032C760, the table at 8032C850 */
static void res_font_get_glyph(GM_CTX) {
    I2_FN(0x8018ADE0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 20);
    R(4) = gm_u32(R(6) + 16);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x10000u;
            R(5) = R(3) - 1;
            break;
        }
        GM_LOOP();
        R(0) = gm_u16(R(4) + 0);
        cr_cmp_u(ctx, 0, R(0), R(5));
        if (!CR_BIT(ctx, 1)) {
            R(0) = gm_u16(R(4) + 2);
            cr_cmp_u(ctx, 0, R(5), R(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = R(30);
                BL(0x8018AE28u, hle_fn_8018AEA0);
                R(5) = R(3);
                break;
            }
        }
        R(4) = gm_u32(R(4) + 8);
    }
    R(0) = R(5) & 0xFFFFu;
    R(3) = R(30);
    cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
    R(4) = R(31);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(30) + 20);
        R(5) = gm_u16(R(5) + 2);
    }
    R(5) = R(5) & 0xFFFFu;
    BL(0x8018AE6Cu, hle_fn_8018AF70);
}

/* 0x8018AE90 fn_8018AE90 (by use) - ResFontBase::GetEncoding
   called by: the table at 8032C764, the table at 8032C854 */
static void res_font_get_encoding(GM_CTX) {
    R(3) = gm_u32(R(3) + 20);
    R(3) = gm_u8(R(3) + 7);
}

/* 0x8018AEA0 fn_8018AEA0 (by use) - ResFontBase::FindGlyphIndex(map, character): direct, by table or by search
   called by: res_font_set_alternate_char, res_font_get_char_widths, res_font_get_glyph */
static void res_font_find_glyph_index(GM_CTX) {
    R(0) = gm_u16(R(4) + 4);
    R(3) = 0x10000u;
    R(3) = R(3) - 1;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(4) + 0);
        R(3) = gm_u16(R(4) + 12);
        R(0) = R(5) - R(0);
        R(0) = R(3) + R(0);
        R(3) = R(0) & 0xFFFFu;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(4) + 0);
            R(0) = R(5) - R(0);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(3) = R(4) + R(0);
            R(3) = gm_u16(R(3) + 12);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                R(6) = R(4) + 12;
                R(4) = gm_u16(R(4) + 12);
                R(7) = R(6) + 2;
                R(0) = R(4) - 1;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(4) = R(6) + R(0);
                R(6) = R(4) + 2;
                for (;;) {
                    cr_cmp_u(ctx, 0, R(7), R(6));
                    if (CR_BIT(ctx, 1)) return;
                    GM_LOOP();
                    R(0) = R(6) - R(7);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
                    { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                    R(0) = rotl32(R(4), 1) & 0x1u;
                    R(0) = R(0) + R(4);
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFCu;
                    R(4) = R(7) + R(0);
                    R(0) = gm_u16(R(7) + R(0));
                    cr_cmp_u(ctx, 0, R(0), R(5));
                    if (!CR_BIT(ctx, 0)) {
                        cr_cmp_u(ctx, 0, R(5), R(0));
                        if (!CR_BIT(ctx, 0)) {
                            R(3) = gm_u16(R(4) + 2);
                            return;
                        }
                        R(6) = R(4) - 4;
                    } else {
                        R(7) = R(4) + 4;
                    }
                }
            }
        }
    }
}

/* 0x8018AF70 fn_8018AF70 (by use) - ResFontBase::GetGlyphFromIndex: the sheet, the cell and the widths
   called by: res_font_get_glyph */
static void res_font_get_glyph_from_index(GM_CTX) {
    GM_FN(0x8018AF70u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(12) = gm_u32(R(3) + 20);
    R(3) = gm_u32(R(12) + 8);
    NV_R(31, gm_u16(R(3) + 12));
    R(0) = gm_u16(R(3) + 14);
    R(7) = gm_u8(R(3) + 0);
    R(9) = (int32_t)R(31) * (int32_t)R(0);
    R(0) = gm_u32(R(3) + 4);
    R(6) = gm_u8(R(3) + 1);
    R(8) = R(7) + 1;
    R(7) = R(6) + 1;
    R(6) = gm_u32(R(3) + 20);
    R(11) = divwu(R(5), R(9));
    R(9) = (int32_t)R(11) * (int32_t)R(9);
    NV_R(30, R(5) - R(9));
    R(10) = divwu(R(30), R(31));
    R(9) = (int32_t)R(10) * (int32_t)R(31);
    R(0) = (int32_t)R(11) * (int32_t)R(0);
    R(9) = R(30) - R(9);
    R(8) = (int32_t)R(9) * (int32_t)R(8);
    R(0) = R(6) + R(0);
    gm_set_u32(R(4) + 0, R(0));
    R(6) = gm_u32(R(12) + 12);
    R(9) = (int32_t)R(10) * (int32_t)R(7);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        if (CR_BIT(ctx, 2)) {
            R(7) = R(12) + 4;
            break;
        }
        GM_LOOP();
        R(7) = gm_u16(R(6) + 0);
        cr_cmp_u(ctx, 0, R(7), R(5));
        if (!CR_BIT(ctx, 1)) {
            R(0) = gm_u16(R(6) + 2);
            cr_cmp_u(ctx, 0, R(5), R(0));
            if (!CR_BIT(ctx, 1)) {
                R(5) = R(5) - R(7);
                R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                R(0) = R(0) - R(5);
                R(5) = R(6) + R(0);
                R(7) = R(5) + 8;
                break;
            }
        }
        R(6) = gm_u32(R(6) + 4);
    }
    R(0) = gm_u8(R(7) + 0);
    R(5) = R(8) + 1;
    gm_set_u8(R(4) + 4, R(0));
    R(0) = R(9) + 1;
    R(6) = gm_u8(R(7) + 1);
    gm_set_u8(R(4) + 5, R(6));
    R(6) = gm_u8(R(7) + 2);
    gm_set_u8(R(4) + 6, R(6));
    R(6) = gm_u8(R(3) + 1);
    gm_set_u8(R(4) + 7, R(6));
    R(6) = gm_u16(R(3) + 10);
    gm_set_u32(R(4) + 8, R(6));
    R(6) = gm_u16(R(3) + 16);
    gm_set_u16(R(4) + 12, R(6));
    R(3) = gm_u16(R(3) + 18);
    gm_set_u16(R(4) + 14, R(3));
    gm_set_u16(R(4) + 16, R(5));
    gm_set_u16(R(4) + 18, R(0));
}


/* ================================================================== nw4hbm::ut: TagProcessorBase */

/* 0x8018B080 fn_8018B080 (by use) - ut::TagProcessorBase<char>'s constructor
   called by: tag_processor_static_init */
static void tag_processor_c_ctor(GM_CTX) {
    R(4) = VT_TAG_PROCESSOR_C;
    gm_set_u32(R(3) + 0, R(4));
}

/* 0x8018B090 fn_8018B090 (by use) - TagProcessorBase<char>'s destructor
   called by: the table at 8032C900, tag_processor_static_init */
static void tag_processor_c_dtor(GM_CTX) {
    I2_FN(0x8018B090u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x8018B0B8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x8018B0D0 fn_8018B0D0 (by use) - TagProcessorBase<char>::Process: 10 a new line, 9 a tab
   called by: the table at 8032C904 */
static void tag_processor_c_process(GM_CTX) {
    I2_FN(0x8018B0D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 10);
    NV_R(29, R(5));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(5) + 0));
        LFS(30, R(5) + 8);
        R(3) = R(31);
        BL(0x8018B120u, hle_fn_8018BCA0);
        FMR(31, 1);
        R(3) = R(31);
        BL(0x8018B12Cu, hle_fn_80189E60);
        FS(2, F(1) + F(31));
        R(3) = R(31);
        FMR(1, 30);
        BL(0x8018B13Cu, hle_fn_80189E00);
        R(3) = 3;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 9);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, gm_u32(R(5) + 0));
            R(3) = R(30);
            BL(0x8018B150u, hle_fn_8018BD80);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(30);
                BL(0x8018B164u, hle_fn_80189CA0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x8018B184u, hle_fn_80189B50);
                    FMR(31, 1);
                } else {
                    R(3) = R(30);
                    BL(0x8018B174u, hle_fn_80189CB0);
                    FMR(31, 1);
                }
                R(3) = R(30);
                BL(0x8018B190u, hle_fn_80189E50);
                R(0) = 0x43300000u;
                R(3) = R(31) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(3));
                R(4) = 0x802F0000u;
                { uint32_t ea_ = (uint32_t)(D_I2F_5F20); ctx->f[2].u = ld64(base, ea_); }
                R(3) = R(30);
                gm_set_u32(R(1) + 8, R(0));
                LFS(3, R(29) + 8);
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                FS(4, F(1) - F(3));
                gm_set_u32(R(1) + 24, R(0));
                FS(0, F(0) - F(2));
                FS(1, F(0) * F(31));
                FS(0, F(4) / F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
                R(4) = gm_u32(R(1) + 20);
                R(0) = R(4) + 1;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 28, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(0, F(1) * F(0));
                FS(1, F(3) + F(0));
                BL(0x8018B1F4u, hle_fn_80189E10);
            }
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8018B230 fn_8018B230 (by use) - TagProcessorBase<char>::CalcRect
   called by: the table at 8032C908 */
static void tag_processor_c_calc_rect(GM_CTX) {
    I2_FN(0x8018B230u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 10);
    NV_R(27, R(4));
    NV_R(28, R(6));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, gm_u32(R(6) + 0));
        R(3) = R(30);
        BL(0x8018B27Cu, hle_fn_80189E50);
        STFS(R(27) + 8, 1);
        R(3) = R(30);
        BL(0x8018B288u, hle_fn_80189E60);
        STFS(R(27) + 4, 1);
        NV_R(31, gm_u32(R(28) + 0));
        LFS(30, R(28) + 8);
        R(3) = R(31);
        BL(0x8018B29Cu, hle_fn_8018BCA0);
        FMR(31, 1);
        R(3) = R(31);
        BL(0x8018B2A8u, hle_fn_80189E60);
        FS(2, F(1) + F(31));
        R(3) = R(31);
        FMR(1, 30);
        BL(0x8018B2B8u, hle_fn_80189E00);
        R(3) = R(30);
        BL(0x8018B2C0u, hle_fn_80189E50);
        STFS(R(27) + 0, 1);
        R(3) = gm_u32(R(28) + 0);
        BL(0x8018B2CCu, hle_fn_80189BC0);
        FMR(31, 1);
        R(3) = R(30);
        BL(0x8018B2D8u, hle_fn_80189E60);
        FS(0, F(1) + F(31));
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
        cr_cmp_s(ctx, 0, (int32_t)R(5), 9);
        if (CR_BIT(ctx, 2)) {
            NV_R(29, gm_u32(R(6) + 0));
            R(3) = R(29);
            BL(0x8018B324u, hle_fn_80189E50);
            STFS(R(27) + 0, 1);
            NV_R(30, gm_u32(R(28) + 0));
            R(3) = R(30);
            BL(0x8018B334u, hle_fn_8018BD80);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(30);
                BL(0x8018B348u, hle_fn_80189CA0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x8018B368u, hle_fn_80189B50);
                    FMR(31, 1);
                } else {
                    R(3) = R(30);
                    BL(0x8018B358u, hle_fn_80189CB0);
                    FMR(31, 1);
                }
                R(3) = R(30);
                BL(0x8018B374u, hle_fn_80189E50);
                R(0) = 0x43300000u;
                R(3) = R(31) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(3));
                R(4) = 0x802F0000u;
                { uint32_t ea_ = (uint32_t)(D_I2F_5F20); ctx->f[2].u = ld64(base, ea_); }
                R(3) = R(30);
                gm_set_u32(R(1) + 8, R(0));
                LFS(3, R(28) + 8);
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                FS(4, F(1) - F(3));
                gm_set_u32(R(1) + 24, R(0));
                FS(0, F(0) - F(2));
                FS(1, F(0) * F(31));
                FS(0, F(4) / F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
                R(4) = gm_u32(R(1) + 20);
                R(0) = R(4) + 1;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 28, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(0, F(1) * F(0));
                FS(1, F(3) + F(0));
                BL(0x8018B3D8u, hle_fn_80189E10);
            }
            R(3) = R(29);
            BL(0x8018B3E0u, hle_fn_80189E50);
            STFS(R(27) + 8, 1);
            R(3) = R(29);
            BL(0x8018B3ECu, hle_fn_80189E60);
            STFS(R(27) + 4, 1);
            R(3) = R(29);
            BL(0x8018B3F8u, hle_fn_80189BC0);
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
}

/* 0x8018B5E0 fn_8018B5E0 (by use) - ut::TagProcessorBase<wchar_t>'s constructor
   called by: tag_processor_static_init */
static void tag_processor_w_ctor(GM_CTX) {
    R(4) = VT_TAG_PROCESSOR_W;
    gm_set_u32(R(3) + 0, R(4));
}

/* 0x8018B5F0 fn_8018B5F0 (by use) - TagProcessorBase<wchar_t>'s destructor
   called by: the table at 8032C8B8, tag_processor_static_init */
static void tag_processor_w_dtor(GM_CTX) {
    I2_FN(0x8018B5F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x8018B618u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x8018B630 fn_8018B630 (by use) - TagProcessorBase<wchar_t>::Process: 10 a new line, 9 a tab
   called by: the table at 8032C8BC */
static void tag_processor_w_process(GM_CTX) {
    I2_FN(0x8018B630u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 10);
    NV_R(29, R(5));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(5) + 0));
        LFS(30, R(5) + 8);
        R(3) = R(31);
        BL(0x8018B680u, hle_fn_8018E660);
        FMR(31, 1);
        R(3) = R(31);
        BL(0x8018B68Cu, hle_fn_80189E60);
        FS(2, F(1) + F(31));
        R(3) = R(31);
        FMR(1, 30);
        BL(0x8018B69Cu, hle_fn_80189E00);
        R(3) = 3;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 9);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, gm_u32(R(5) + 0));
            R(3) = R(30);
            BL(0x8018B6B0u, hle_fn_8018E740);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(30);
                BL(0x8018B6C4u, hle_fn_80189CA0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x8018B6E4u, hle_fn_80189B50);
                    FMR(31, 1);
                } else {
                    R(3) = R(30);
                    BL(0x8018B6D4u, hle_fn_80189CB0);
                    FMR(31, 1);
                }
                R(3) = R(30);
                BL(0x8018B6F0u, hle_fn_80189E50);
                R(0) = 0x43300000u;
                R(3) = R(31) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(3));
                R(4) = 0x802F0000u;
                { uint32_t ea_ = (uint32_t)(D_I2F_5F20); ctx->f[2].u = ld64(base, ea_); }
                R(3) = R(30);
                gm_set_u32(R(1) + 8, R(0));
                LFS(3, R(29) + 8);
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                FS(4, F(1) - F(3));
                gm_set_u32(R(1) + 24, R(0));
                FS(0, F(0) - F(2));
                FS(1, F(0) * F(31));
                FS(0, F(4) / F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
                R(4) = gm_u32(R(1) + 20);
                R(0) = R(4) + 1;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 28, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(0, F(1) * F(0));
                FS(1, F(3) + F(0));
                BL(0x8018B754u, hle_fn_80189E10);
            }
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8018B790 fn_8018B790 (by use) - TagProcessorBase<wchar_t>::CalcRect
   called by: the table at 8032C8C0 */
static void tag_processor_w_calc_rect(GM_CTX) {
    I2_FN(0x8018B790u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 10);
    NV_R(27, R(4));
    NV_R(28, R(6));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, gm_u32(R(6) + 0));
        R(3) = R(30);
        BL(0x8018B7DCu, hle_fn_80189E50);
        STFS(R(27) + 8, 1);
        R(3) = R(30);
        BL(0x8018B7E8u, hle_fn_80189E60);
        STFS(R(27) + 4, 1);
        NV_R(31, gm_u32(R(28) + 0));
        LFS(30, R(28) + 8);
        R(3) = R(31);
        BL(0x8018B7FCu, hle_fn_8018E660);
        FMR(31, 1);
        R(3) = R(31);
        BL(0x8018B808u, hle_fn_80189E60);
        FS(2, F(1) + F(31));
        R(3) = R(31);
        FMR(1, 30);
        BL(0x8018B818u, hle_fn_80189E00);
        R(3) = R(30);
        BL(0x8018B820u, hle_fn_80189E50);
        STFS(R(27) + 0, 1);
        R(3) = gm_u32(R(28) + 0);
        BL(0x8018B82Cu, hle_fn_80189BC0);
        FMR(31, 1);
        R(3) = R(30);
        BL(0x8018B838u, hle_fn_80189E60);
        FS(0, F(1) + F(31));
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
        cr_cmp_s(ctx, 0, (int32_t)R(5), 9);
        if (CR_BIT(ctx, 2)) {
            NV_R(29, gm_u32(R(6) + 0));
            R(3) = R(29);
            BL(0x8018B884u, hle_fn_80189E50);
            STFS(R(27) + 0, 1);
            NV_R(30, gm_u32(R(28) + 0));
            R(3) = R(30);
            BL(0x8018B894u, hle_fn_8018E740);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (CR_BIT(ctx, 1)) {
                R(3) = R(30);
                BL(0x8018B8A8u, hle_fn_80189CA0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x8018B8C8u, hle_fn_80189B50);
                    FMR(31, 1);
                } else {
                    R(3) = R(30);
                    BL(0x8018B8B8u, hle_fn_80189CB0);
                    FMR(31, 1);
                }
                R(3) = R(30);
                BL(0x8018B8D4u, hle_fn_80189E50);
                R(0) = 0x43300000u;
                R(3) = R(31) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(3));
                R(4) = 0x802F0000u;
                { uint32_t ea_ = (uint32_t)(D_I2F_5F20); ctx->f[2].u = ld64(base, ea_); }
                R(3) = R(30);
                gm_set_u32(R(1) + 8, R(0));
                LFS(3, R(28) + 8);
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                FS(4, F(1) - F(3));
                gm_set_u32(R(1) + 24, R(0));
                FS(0, F(0) - F(2));
                FS(1, F(0) * F(31));
                FS(0, F(4) / F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
                R(4) = gm_u32(R(1) + 20);
                R(0) = R(4) + 1;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 28, R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(2));
                FS(0, F(1) * F(0));
                FS(1, F(3) + F(0));
                BL(0x8018B938u, hle_fn_80189E10);
            }
            R(3) = R(29);
            BL(0x8018B940u, hle_fn_80189E50);
            STFS(R(27) + 8, 1);
            R(3) = R(29);
            BL(0x8018B94Cu, hle_fn_80189E60);
            STFS(R(27) + 4, 1);
            R(3) = R(29);
            BL(0x8018B958u, hle_fn_80189BC0);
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
}


/* ================================================================== nw4hbm::ut: TextWriterBase */

/* 0x8018BCA0 fn_8018BCA0 (by use) - ut::TextWriterBase<char>::GetLineHeight
   called by: tag_processor_c_process, tag_processor_c_calc_rect, fn_8018B470 */
static void text_writer_c_get_line_height(GM_CTX) {
    I2_FN(0x8018BCA0u);
    NV_R(30, R(3));
    BL(0x8018BCBCu, hle_fn_80188DE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0);
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x8018BCD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(3));
    }
    R(3) = R(30);
    BL(0x8018BCE8u, hle_fn_80189A70);
    R(3) = R(31) ^ 0x80000000u;
    R(0) = 0x43300000u;
    R(4) = 0x802F0000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = (uint32_t)(D_I2F_5F30); ctx->f[3].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    LFS(0, R(30) + 80);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    FS(1, F(2) * F(1));
    FS(1, F(0) + F(1));
}

/* 0x8018BD80 fn_8018BD80 (by use) - TextWriterBase<char>::GetTabWidth
   called by: tag_processor_c_process, tag_processor_c_calc_rect, fn_8018B4E0 */
static void text_writer_c_get_tab_width(GM_CTX) {
    R(3) = gm_u32(R(3) + 84);
}

/* 0x8018E500 fn_8018E500 (by use) - ut::TextWriterBase<wchar_t>'s constructor
   called by: textbox_draw_self */
static void text_writer_ctor(GM_CTX) {
    I2_FN(0x8018E500u);
    NV_R(31, R(3));
    BL(0x8018E518u, hle_fn_80188A00);
    R(3) = 0x802F0000u;
    LFS(0, F_0_5F28);
    R(4) = TAG_W_DEFAULT;
    R(5) = 4;
    R(0) = 0;
    STFS(R(31) + 76, 0);
    R(3) = R(31);
    STFS(R(31) + 80, 0);
    gm_set_u32(R(31) + 84, R(5));
    gm_set_u32(R(31) + 88, R(0));
    gm_set_u32(R(31) + 92, R(4));
}

/* 0x8018E560 fn_8018E560 (by use) - TextWriterBase<wchar_t>'s destructor
   called by: textbox_draw_self */
static void text_writer_dtor(GM_CTX) {
    I2_FN(0x8018E560u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8018E58Cu, hle_fn_80188D90);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x8018E59Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8018E660 fn_8018E660 (by use) - TextWriterBase<wchar_t>::GetLineHeight
   called by: text_calc_line_rect, tag_processor_w_process, tag_processor_w_calc_rect, fn_8018B9D0 */
static void text_writer_get_line_height(GM_CTX) {
    I2_FN(0x8018E660u);
    NV_R(30, R(3));
    BL(0x8018E67Cu, hle_fn_80188DE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0);
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x8018E694u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(3));
    }
    R(3) = R(30);
    BL(0x8018E6A8u, hle_fn_80189A70);
    R(3) = R(31) ^ 0x80000000u;
    R(0) = 0x43300000u;
    R(4) = 0x802F0000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = (uint32_t)(D_I2F_5F30); ctx->f[3].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    LFS(0, R(30) + 80);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    FS(1, F(2) * F(1));
    FS(1, F(0) + F(1));
}

/* 0x8018E6F0 fn_8018E6F0 (by use) - TextWriterBase<wchar_t>::SetLineSpace
   called by: textbox_draw_self */
static void text_writer_set_line_space(GM_CTX) {
    STFS(R(3) + 80, 1);
}

/* 0x8018E700 fn_8018E700 (by use) - TextWriterBase<wchar_t>::SetCharSpace
   called by: textbox_draw_self */
static void text_writer_set_char_space(GM_CTX) {
    STFS(R(3) + 76, 1);
}

/* 0x8018E720 fn_8018E720 (by use) - TextWriterBase<wchar_t>::GetCharSpace
   called by: text_calc_line_rect */
static void text_writer_get_char_space(GM_CTX) {
    LFS(1, R(3) + 76);
}

/* 0x8018E740 fn_8018E740 (by use) - TextWriterBase<wchar_t>::GetTabWidth
   called by: tag_processor_w_process, tag_processor_w_calc_rect, fn_8018BA40 */
static void text_writer_get_tab_width(GM_CTX) {
    R(3) = gm_u32(R(3) + 84);
}

/* 0x8018E770 fn_8018E770 (by use) - TextWriterBase<wchar_t>::SetTagProcessor
   called by: textbox_draw_self */
static void text_writer_set_tag_processor(GM_CTX) {
    gm_set_u32(R(3) + 92, R(4));
}

/* 0x8018E790 fn_8018E790 (by use) - TextWriterBase<wchar_t>::GetTagProcessor
   called by: text_calc_line_rect */
static void text_writer_get_tag_processor(GM_CTX) {
    R(3) = gm_u32(R(3) + 92);
}

/* 0x8018FA40 fn_8018FA40 (by use) - TextWriterBase<wchar_t>::Print(text, length): prints with a copy, then moves its own cursor
   called by: textbox_draw_self */
static void text_writer_print_len(GM_CTX) {
    I2_FN(0x8018FA40u);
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
    R(6) = gm_u32(R(3) + 36);
    R(0) = gm_u32(R(3) + 40);
    gm_set_u32(R(1) + 48, R(0));
    gm_set_u32(R(1) + 44, R(6));
    R(6) = gm_u32(R(3) + 44);
    R(0) = gm_u32(R(3) + 48);
    gm_set_u32(R(1) + 56, R(0));
    gm_set_u32(R(1) + 52, R(6));
    R(0) = gm_u32(R(3) + 52);
    gm_set_u32(R(1) + 60, R(0));
    R(6) = gm_u32(R(3) + 56);
    R(0) = gm_u32(R(3) + 60);
    gm_set_u32(R(1) + 68, R(0));
    gm_set_u32(R(1) + 64, R(6));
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
    R(0) = gm_u32(R(3) + 84);
    gm_set_u32(R(1) + 92, R(0));
    R(0) = gm_u32(R(3) + 88);
    gm_set_u32(R(1) + 96, R(0));
    R(0) = gm_u32(R(3) + 92);
    R(3) = R(1) + 8;
    gm_set_u32(R(1) + 100, R(0));
    BL(0x8018FB3Cu, hle_fn_80190420);
    FMR(30, 1);
    R(3) = R(1) + 8;
    BL(0x8018FB48u, hle_fn_80189E60);
    FMR(31, 1);
    R(3) = R(1) + 8;
    BL(0x8018FB54u, hle_fn_80189E50);
    FMR(2, 31);
    R(3) = R(31);
    BL(0x8018FB60u, hle_fn_80189E00);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x8018FB6Cu, hle_fn_80188D90);
    FMR(1, 30);
}

/* 0x8018FBA0 fn_8018FBA0 (by use) - TextWriterBase<wchar_t>::Print(text)
   called by: textbox_draw_self */
static void text_writer_print(GM_CTX) {
    I2_FN(0x8018FBA0u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(3) = R(30);
    BL(0x8018FBD4u, wcslen_802E441C);
    R(0) = gm_u32(R(31) + 0);
    R(5) = R(3);
    gm_set_u32(R(1) + 8, R(0));
    R(4) = R(30);
    R(3) = R(1) + 8;
    R(0) = gm_u32(R(31) + 4);
    gm_set_u32(R(1) + 12, R(0));
    R(0) = gm_u32(R(31) + 8);
    gm_set_u32(R(1) + 16, R(0));
    R(0) = gm_u32(R(31) + 12);
    gm_set_u32(R(1) + 20, R(0));
    R(0) = gm_u32(R(31) + 16);
    gm_set_u32(R(1) + 24, R(0));
    R(0) = gm_u32(R(31) + 20);
    gm_set_u32(R(1) + 28, R(0));
    R(0) = gm_u32(R(31) + 24);
    gm_set_u32(R(1) + 32, R(0));
    R(0) = gm_u32(R(31) + 28);
    gm_set_u32(R(1) + 36, R(0));
    R(0) = gm_u32(R(31) + 32);
    gm_set_u32(R(1) + 40, R(0));
    R(6) = gm_u32(R(31) + 36);
    R(0) = gm_u32(R(31) + 40);
    gm_set_u32(R(1) + 48, R(0));
    gm_set_u32(R(1) + 44, R(6));
    R(6) = gm_u32(R(31) + 44);
    R(0) = gm_u32(R(31) + 48);
    gm_set_u32(R(1) + 56, R(0));
    gm_set_u32(R(1) + 52, R(6));
    R(0) = gm_u32(R(31) + 52);
    gm_set_u32(R(1) + 60, R(0));
    R(6) = gm_u32(R(31) + 56);
    R(0) = gm_u32(R(31) + 60);
    gm_set_u32(R(1) + 68, R(0));
    gm_set_u32(R(1) + 64, R(6));
    R(0) = gm_u16(R(31) + 64);
    gm_set_u16(R(1) + 72, R(0));
    R(0) = gm_u8(R(31) + 66);
    gm_set_u8(R(1) + 74, R(0));
    R(0) = gm_u8(R(31) + 67);
    gm_set_u8(R(1) + 75, R(0));
    LFS(0, R(31) + 68);
    STFS(R(1) + 76, 0);
    R(0) = gm_u32(R(31) + 72);
    gm_set_u32(R(1) + 80, R(0));
    LFS(0, R(31) + 76);
    STFS(R(1) + 84, 0);
    LFS(0, R(31) + 80);
    STFS(R(1) + 88, 0);
    R(0) = gm_u32(R(31) + 84);
    gm_set_u32(R(1) + 92, R(0));
    R(0) = gm_u32(R(31) + 88);
    gm_set_u32(R(1) + 96, R(0));
    R(0) = gm_u32(R(31) + 92);
    gm_set_u32(R(1) + 100, R(0));
    BL(0x8018FCB4u, hle_fn_80190420);
    FMR(30, 1);
    R(3) = R(1) + 8;
    BL(0x8018FCC0u, hle_fn_80189E60);
    FMR(31, 1);
    R(3) = R(1) + 8;
    BL(0x8018FCCCu, hle_fn_80189E50);
    FMR(2, 31);
    R(3) = R(31);
    BL(0x8018FCD8u, hle_fn_80189E00);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x8018FCE4u, hle_fn_80188D90);
    FMR(1, 30);
}

/* 0x8018FF00 fn_8018FF00 (by use) - TextWriterBase<wchar_t>::CalcLineRectImpl
   called by: fn_8018FD90, text_writer_calc_string_rect, text_writer_print_impl, text_writer_adjust_cursor */
static void text_writer_calc_line_rect(GM_CTX) {
    I2_FN(0x8018FF00u);
    NV_R(25, 0);
    gm_set_u32(R(1) + 64, R(25));
    NV_R(27, R(3));
    NV_R(28, R(4));
    gm_set_u32(R(1) + 68, R(25));
    NV_R(29, R(5));
    NV_R(30, R(6));
    gm_set_u32(R(1) + 72, R(25));
    gm_set_u32(R(1) + 56, R(3));
    gm_set_u32(R(1) + 60, R(5));
    BL(0x8018FF60u, hle_fn_80188DE0);
    R(5) = gm_u32(R(3) + 4);
    R(6) = 0x802F0000u;
    R(4) = gm_u32(R(3) + 8);
    NV_R(31, 0);
    R(0) = gm_u32(R(3) + 12);
    R(3) = R(27);
    gm_set_u32(R(1) + 52, R(0));
    LFS(31, F_0_5F28);
    gm_set_u32(R(1) + 40, R(31));
    gm_set_u32(R(1) + 44, R(5));
    gm_set_u32(R(1) + 48, R(4));
    gm_set_u32(R(1) + 8, R(5));
    gm_set_u32(R(1) + 12, R(4));
    gm_set_u32(R(1) + 16, R(0));
    STFS(R(28) + 0, 31);
    STFS(R(28) + 8, 31);
    BL(0x8018FFA4u, hle_fn_80188DE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x8018FFBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(25, R(3));
    }
    R(3) = R(27);
    BL(0x8018FFC8u, hle_fn_80189A70);
    R(3) = R(25) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 84, R(3));
    R(4) = 0x802F0000u;
    { uint32_t ea_ = (uint32_t)(D_I2F_5F30); ctx->f[4].u = ld64(base, ea_); }
    R(3) = 0x802F0000u;
    gm_set_u32(R(1) + 80, R(0));
    LFS(2, R(27) + 80);
    { uint32_t ea_ = (uint32_t)(R(1) + 80); ctx->f[3].u = ld64(base, ea_); }
    LFS(0, F_0_5F28);
    FS(3, F(3) - F(4));
    FS(1, F(3) * F(1));
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) FMR(1, 0);
    STFS(R(28) + 4, 1);
    R(3) = R(27);
    BL(0x80190018u, hle_fn_80188DE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(25, 0);
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x80190030u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(25, R(3));
    }
    R(3) = R(27);
    BL(0x80190044u, hle_fn_80189A70);
    R(3) = R(25) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 92, R(3));
    R(4) = 0x802F0000u;
    { uint32_t ea_ = (uint32_t)(D_I2F_5F30); ctx->f[4].u = ld64(base, ea_); }
    R(3) = 0x802F0000u;
    gm_set_u32(R(1) + 88, R(0));
    LFS(2, R(27) + 80);
    { uint32_t ea_ = (uint32_t)(R(1) + 88); ctx->f[3].u = ld64(base, ea_); }
    LFS(0, F_0_5F28);
    FS(3, F(3) - F(4));
    FS(1, F(3) * F(1));
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 0)) FMR(1, 0);
    STFS(R(28) + 12, 1);
    R(3) = R(1) + 40;
    R(12) = R(1) + 44;
    gm_set_u32(R(1) + 40, R(29));
    BL(0x8019009Cu, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(5) = 0x802F0000u;
    R(4) = 0x802F0000u;
    LFS(28, F_0_5F28);
    NV_R(25, R(3));
    { uint32_t ea_ = (uint32_t)(D_I2F_5F30); ctx->f[30].u = ld64(base, ea_); }
    NV_R(26, 0x43300000u);
    for (;;) {
        R(4) = gm_u32(R(1) + 40);
        R(3) = R(4) - R(29);
        R(0) = rotl32(R(3), 1) & 0x1u;
        R(0) = R(0) + R(3);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(30));
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
        R(0) = R(25) & 0xFFFFu;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 32);
        if (!CR_BIT(ctx, 0)) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(27) + 76);
                FS(31, F(31) + F(0));
            }
            R(3) = R(27);
            NV_R(31, 1);
            BL(0x801901F4u, hle_fn_80189CA0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(27);
                BL(0x80190214u, hle_fn_80189A60);
                FMR(29, 1);
                R(3) = R(27);
                BL(0x80190220u, hle_fn_80188DE0);
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(25) & 0xFFFFu;
                R(12) = gm_u32(R(12) + 72);
                ctx->ctr = R(12);
                { ctx->lr = 0x80190234u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = R(3) ^ 0x80000000u;
                gm_set_u32(R(1) + 92, R(0));
                gm_set_u32(R(1) + 88, R(26));
                { uint32_t ea_ = (uint32_t)(R(1) + 88); ctx->f[0].u = ld64(base, ea_); }
                FS(0, F(0) - F(30));
                FS(0, F(0) * F(29));
                FS(31, F(31) + F(0));
            } else {
                R(3) = R(27);
                BL(0x80190204u, hle_fn_80189CB0);
                FS(31, F(31) + F(1));
            }
            LFS(0, R(28) + 0);
            cr_fcmp(ctx, 0, F(0), F(31));
            if (CR_BIT(ctx, 1)) FMR(0, 31);
            LFS(1, R(28) + 8);
            STFS(R(28) + 0, 0);
            cr_fcmp(ctx, 0, F(1), F(31));
            if (CR_BIT(ctx, 0)) FMR(1, 31);
            STFS(R(28) + 8, 1);
        } else {
            R(0) = cntlzw(R(31));
            FMR(1, 31);
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            STFS(R(1) + 24, 31);
            R(3) = R(27);
            STFS(R(1) + 28, 28);
            STFS(R(1) + 32, 28);
            STFS(R(1) + 36, 28);
            gm_set_u32(R(1) + 60, R(4));
            gm_set_u32(R(1) + 72, R(0));
            BL(0x801900F4u, hle_fn_80189E10);
            R(3) = gm_u32(R(27) + 92);
            R(4) = R(1) + 24;
            R(5) = R(25) & 0xFFFFu;
            R(6) = R(1) + 56;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80190114u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u32(R(1) + 60);
            NV_R(25, R(3));
            gm_set_u32(R(1) + 40, R(0));
            LFS(1, R(1) + 24);
            LFS(0, R(28) + 0);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) FMR(1, 0);
            STFS(R(28) + 0, 1);
            LFS(0, R(28) + 4);
            LFS(1, R(1) + 28);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) FMR(1, 0);
            STFS(R(28) + 4, 1);
            LFS(0, R(28) + 8);
            LFS(1, R(1) + 32);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 0)) FMR(1, 0);
            STFS(R(28) + 8, 1);
            LFS(0, R(28) + 12);
            LFS(1, R(1) + 36);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 0)) FMR(1, 0);
            STFS(R(28) + 12, 1);
            R(3) = R(27);
            BL(0x80190198u, hle_fn_80189E50);
            cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
            FMR(31, 1);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(11) = R(1) + 128;
                return;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(25), 1);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(25), 2);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 3);
                    if (CR_BIT(ctx, 2)) break;
                } else {
                    NV_R(31, 1);
                }
            } else {
                NV_R(31, 0);
            }
        }
        R(3) = R(1) + 40;
        R(12) = R(1) + 44;
        BL(0x80190284u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
        NV_R(25, R(3));
    }
    R(0) = gm_u32(R(1) + 40);
    R(3) = R(0) - R(29);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(0) = R(0) + R(3);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (uint32_t)(v_ >> 1); }
    R(11) = R(1) + 128;
}

/* 0x80190300 fn_80190300 (by use) - TextWriterBase<wchar_t>::CalcStringRectImpl
   called by: fn_8018E7A0, fn_8018E9A0, fn_8018EBA0, fn_8018ED70, fn_8018EEE0, fn_8018F020, fn_8018F170, fn_8018F2B0, ... (11 in all) */
static void text_writer_calc_string_rect(GM_CTX) {
    I2_FN(0x80190300u);
    NV_R(31, 0x802F0000u);
    NV_R(27, R(3));
    LFS(1, F_0_5F28);
    NV_R(28, R(4));
    STFS(R(4) + 0, 1);
    NV_R(29, R(5));
    FMR(2, 1);
    NV_R(30, R(6));
    STFS(R(4) + 8, 1);
    STFS(R(4) + 4, 1);
    STFS(R(4) + 12, 1);
    BL(0x8019034Cu, hle_fn_80189E00);
    LFS(31, F_0_5F28);
    for (;;) {
        STFS(R(1) + 8, 31);
        R(3) = R(27);
        R(5) = R(29);
        R(6) = R(30);
        STFS(R(1) + 12, 31);
        R(4) = R(1) + 8;
        STFS(R(1) + 16, 31);
        STFS(R(1) + 20, 31);
        BL(0x80190374u, hle_fn_8018FF00);
        LFS(1, R(1) + 8);
        R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
        LFS(0, R(28) + 0);
        NV_R(29, R(29) + R(0));
        NV_R(30, R(30) - R(3));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) FMR(1, 0);
        STFS(R(28) + 0, 1);
        LFS(0, R(28) + 4);
        LFS(1, R(1) + 12);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) FMR(1, 0);
        STFS(R(28) + 4, 1);
        LFS(0, R(28) + 8);
        LFS(1, R(1) + 16);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) FMR(1, 0);
        STFS(R(28) + 8, 1);
        LFS(0, R(28) + 12);
        LFS(1, R(1) + 20);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) FMR(1, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        STFS(R(28) + 12, 1);
        if (!CR_BIT(ctx, 1)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80190420 fn_80190420 (by use) - TextWriterBase<wchar_t>::PrintImpl
   called by: fn_8018F640, fn_8018F870, text_writer_print_len, text_writer_print */
static void text_writer_print_impl(GM_CTX) {
    I2_FN(0x80190420u);
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(5));
    BL(0x80190484u, hle_fn_80189E50);
    STFS(R(1) + 12, 1);
    R(3) = R(28);
    BL(0x80190490u, hle_fn_80189E60);
    F(28) = frsp(F(1));
    STFS(R(1) + 8, 1);
    R(3) = R(28);
    R(6) = R(29);
    R(7) = R(30);
    R(4) = R(1) + 12;
    R(5) = R(1) + 8;
    NV_R(31, 0);
    BL(0x801904B4u, hle_fn_801909F0);
    FMR(29, 1);
    R(3) = R(28);
    BL(0x801904C0u, hle_fn_80189E50);
    R(3) = R(28);
    BL(0x801904C8u, hle_fn_80189E60);
    R(0) = 0;
    gm_set_u32(R(1) + 88, R(0));
    LFS(2, R(1) + 12);
    FS(30, F(28) - F(1));
    gm_set_u32(R(1) + 92, R(0));
    R(3) = R(28);
    LFS(0, R(1) + 8);
    gm_set_u32(R(1) + 96, R(0));
    gm_set_u32(R(1) + 80, R(28));
    gm_set_u32(R(1) + 84, R(29));
    STFS(R(1) + 88, 2);
    STFS(R(1) + 92, 0);
    BL(0x801904FCu, hle_fn_80188DE0);
    R(5) = gm_u32(R(3) + 4);
    R(12) = R(1) + 68;
    R(4) = gm_u32(R(3) + 8);
    R(0) = gm_u32(R(3) + 12);
    R(3) = R(1) + 64;
    gm_set_u32(R(1) + 48, R(5));
    gm_set_u32(R(1) + 52, R(4));
    gm_set_u32(R(1) + 56, R(0));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    gm_set_u32(R(1) + 64, R(29));
    BL(0x80190530u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(4) = 0x802F0000u;
    R(5) = 0x802F0000u;
    LFS(31, F_0_5F28);
    R(4) = 0x802F0000u;
    LFS(25, F_0_5_5F38);
    NV_R(26, R(3));
    { uint32_t ea_ = (uint32_t)(D_I2F_5F30); ctx->f[27].u = ld64(base, ea_); }
    NV_R(27, 0x43300000u);
    for (;;) {
        R(5) = gm_u32(R(1) + 64);
        R(3) = R(5) - R(29);
        R(0) = rotl32(R(3), 1) & 0x1u;
        R(0) = R(0) + R(3);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(30));
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
        R(4) = R(26) & 0xFFFFu;
        cr_cmp_s(ctx, 0, (int32_t)R(4), 32);
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(28);
            BL(0x801908ACu, hle_fn_80189E60);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            FMR(24, 1);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(28) + 76);
                R(3) = R(28);
                BL(0x801908C4u, hle_fn_80189E30);
            }
            R(3) = R(28);
            NV_R(31, 1);
            BL(0x801908D0u, hle_fn_80188DE0);
            NV_R(25, R(3));
            R(3) = R(28);
            BL(0x801908DCu, hle_fn_80189A70);
            R(12) = gm_u32(R(25) + 0);
            FMR(26, 1);
            R(3) = R(25);
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x801908F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            gm_set_u32(R(1) + 296, R(27));
            R(0) = R(0) ^ 0x80000000u;
            R(3) = R(28);
            gm_set_u32(R(1) + 300, R(0));
            { uint32_t ea_ = (uint32_t)(R(1) + 296); ctx->f[0].u = ld64(base, ea_); }
            FS(0, F(0) - F(27));
            FS(1, F(0) * F(26));
            BL(0x80190918u, hle_fn_80189E40);
            R(3) = R(28);
            R(4) = R(26) & 0xFFFFu;
            BL(0x80190924u, hle_fn_80189CC0);
            FMR(1, 24);
            R(3) = R(28);
            BL(0x80190930u, hle_fn_80189E20);
        } else {
            R(0) = cntlzw(R(31));
            gm_set_u32(R(1) + 84, R(5));
            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
            R(5) = R(1) + 80;
            gm_set_u32(R(1) + 96, R(0));
            R(3) = gm_u32(R(28) + 92);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x8019058Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                        if (CR_BIT(ctx, 2)) break;
                    } else {
                        NV_R(31, 1);
                    }
                } else {
                    NV_R(31, 0);
                }
            } else {
                R(0) = gm_u32(R(28) + 88);
                R(3) = R(0) & 0x3u;
                cr_cmp_u(ctx, 0, R(3), 0x1u);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(3), 0x2u);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(28);
                        BL(0x80190840u, hle_fn_80189E50);
                        LFS(0, R(1) + 88);
                        FS(0, F(1) - F(0));
                        cr_fcmp(ctx, 0, F(29), F(0));
                        if (!CR_BIT(ctx, 0)) FMR(0, 29);
                        FMR(29, 0);
                        LFS(1, R(1) + 88);
                        R(3) = R(28);
                        BL(0x80190868u, hle_fn_80189E10);
                    } else {
                        STFS(R(1) + 16, 31);
                        FMR(1, 31);
                        FMR(2, 31);
                        NV_R(31, gm_u32(R(1) + 84));
                        STFS(R(1) + 20, 31);
                        R(3) = R(1) + 104;
                        STFS(R(1) + 24, 31);
                        STFS(R(1) + 28, 31);
                        R(4) = gm_u32(R(28) + 0);
                        gm_set_u32(R(1) + 104, R(4));
                        R(4) = gm_u32(R(28) + 4);
                        gm_set_u32(R(1) + 108, R(4));
                        R(4) = gm_u32(R(28) + 8);
                        gm_set_u32(R(1) + 112, R(4));
                        R(4) = gm_u32(R(28) + 12);
                        gm_set_u32(R(1) + 116, R(4));
                        R(4) = gm_u32(R(28) + 16);
                        gm_set_u32(R(1) + 120, R(4));
                        R(4) = gm_u32(R(28) + 20);
                        gm_set_u32(R(1) + 124, R(4));
                        R(4) = gm_u32(R(28) + 24);
                        gm_set_u32(R(1) + 128, R(4));
                        R(4) = gm_u32(R(28) + 28);
                        gm_set_u32(R(1) + 132, R(4));
                        R(4) = gm_u32(R(28) + 32);
                        gm_set_u32(R(1) + 136, R(4));
                        R(5) = gm_u32(R(28) + 36);
                        R(4) = gm_u32(R(28) + 40);
                        gm_set_u32(R(1) + 144, R(4));
                        gm_set_u32(R(1) + 140, R(5));
                        R(5) = gm_u32(R(28) + 44);
                        R(4) = gm_u32(R(28) + 48);
                        gm_set_u32(R(1) + 152, R(4));
                        gm_set_u32(R(1) + 148, R(5));
                        R(4) = gm_u32(R(28) + 52);
                        gm_set_u32(R(1) + 156, R(4));
                        R(5) = gm_u32(R(28) + 56);
                        R(4) = gm_u32(R(28) + 60);
                        gm_set_u32(R(1) + 164, R(4));
                        gm_set_u32(R(1) + 160, R(5));
                        R(4) = gm_u16(R(28) + 64);
                        gm_set_u16(R(1) + 168, R(4));
                        R(4) = gm_u8(R(28) + 66);
                        gm_set_u8(R(1) + 170, R(4));
                        R(4) = gm_u8(R(28) + 67);
                        gm_set_u8(R(1) + 171, R(4));
                        LFS(0, R(28) + 68);
                        STFS(R(1) + 172, 0);
                        R(4) = gm_u32(R(28) + 72);
                        gm_set_u32(R(1) + 176, R(4));
                        LFS(0, R(28) + 76);
                        STFS(R(1) + 180, 0);
                        LFS(0, R(28) + 80);
                        STFS(R(1) + 184, 0);
                        R(4) = gm_u32(R(28) + 84);
                        gm_set_u32(R(1) + 188, R(4));
                        gm_set_u32(R(1) + 192, R(0));
                        R(0) = gm_u32(R(28) + 92);
                        gm_set_u32(R(1) + 196, R(0));
                        BL(0x801907E4u, hle_fn_80189E00);
                        R(4) = R(31) - R(29);
                        R(5) = R(31);
                        R(0) = rotl32(R(4), 1) & 0x1u;
                        R(3) = R(1) + 104;
                        R(0) = R(0) + R(4);
                        R(4) = R(1) + 16;
                        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
                        R(6) = R(30) - R(0);
                        BL(0x80190808u, hle_fn_8018FF00);
                        LFS(1, R(1) + 24);
                        R(3) = R(1) + 104;
                        LFS(0, R(1) + 16);
                        R(4) = 0;
                        FS(26, F(1) - F(0));
                        BL(0x80190820u, hle_fn_80188D90);
                        FS(1, F(29) - F(26));
                        LFS(0, R(1) + 88);
                        R(3) = R(28);
                        FS(1, F(0) + F(1));
                        BL(0x80190834u, hle_fn_80189E10);
                    }
                } else {
                    STFS(R(1) + 32, 31);
                    FMR(1, 31);
                    FMR(2, 31);
                    NV_R(31, gm_u32(R(1) + 84));
                    STFS(R(1) + 36, 31);
                    R(3) = R(1) + 200;
                    STFS(R(1) + 40, 31);
                    STFS(R(1) + 44, 31);
                    R(4) = gm_u32(R(28) + 0);
                    gm_set_u32(R(1) + 200, R(4));
                    R(4) = gm_u32(R(28) + 4);
                    gm_set_u32(R(1) + 204, R(4));
                    R(4) = gm_u32(R(28) + 8);
                    gm_set_u32(R(1) + 208, R(4));
                    R(4) = gm_u32(R(28) + 12);
                    gm_set_u32(R(1) + 212, R(4));
                    R(4) = gm_u32(R(28) + 16);
                    gm_set_u32(R(1) + 216, R(4));
                    R(4) = gm_u32(R(28) + 20);
                    gm_set_u32(R(1) + 220, R(4));
                    R(4) = gm_u32(R(28) + 24);
                    gm_set_u32(R(1) + 224, R(4));
                    R(4) = gm_u32(R(28) + 28);
                    gm_set_u32(R(1) + 228, R(4));
                    R(4) = gm_u32(R(28) + 32);
                    gm_set_u32(R(1) + 232, R(4));
                    R(5) = gm_u32(R(28) + 36);
                    R(4) = gm_u32(R(28) + 40);
                    gm_set_u32(R(1) + 240, R(4));
                    gm_set_u32(R(1) + 236, R(5));
                    R(5) = gm_u32(R(28) + 44);
                    R(4) = gm_u32(R(28) + 48);
                    gm_set_u32(R(1) + 248, R(4));
                    gm_set_u32(R(1) + 244, R(5));
                    R(4) = gm_u32(R(28) + 52);
                    gm_set_u32(R(1) + 252, R(4));
                    R(5) = gm_u32(R(28) + 56);
                    R(4) = gm_u32(R(28) + 60);
                    gm_set_u32(R(1) + 260, R(4));
                    gm_set_u32(R(1) + 256, R(5));
                    R(4) = gm_u16(R(28) + 64);
                    gm_set_u16(R(1) + 264, R(4));
                    R(4) = gm_u8(R(28) + 66);
                    gm_set_u8(R(1) + 266, R(4));
                    R(4) = gm_u8(R(28) + 67);
                    gm_set_u8(R(1) + 267, R(4));
                    LFS(0, R(28) + 68);
                    STFS(R(1) + 268, 0);
                    R(4) = gm_u32(R(28) + 72);
                    gm_set_u32(R(1) + 272, R(4));
                    LFS(0, R(28) + 76);
                    STFS(R(1) + 276, 0);
                    LFS(0, R(28) + 80);
                    STFS(R(1) + 280, 0);
                    R(4) = gm_u32(R(28) + 84);
                    gm_set_u32(R(1) + 284, R(4));
                    gm_set_u32(R(1) + 288, R(0));
                    R(0) = gm_u32(R(28) + 92);
                    gm_set_u32(R(1) + 292, R(0));
                    BL(0x80190694u, hle_fn_80189E00);
                    R(4) = R(31) - R(29);
                    R(5) = R(31);
                    R(0) = rotl32(R(4), 1) & 0x1u;
                    R(3) = R(1) + 200;
                    R(0) = R(0) + R(4);
                    R(4) = R(1) + 32;
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
                    R(6) = R(30) - R(0);
                    BL(0x801906B8u, hle_fn_8018FF00);
                    LFS(1, R(1) + 40);
                    R(3) = R(1) + 200;
                    LFS(0, R(1) + 32);
                    R(4) = 0;
                    FS(26, F(1) - F(0));
                    BL(0x801906D0u, hle_fn_80188D90);
                    FS(1, F(29) - F(26));
                    LFS(0, R(1) + 88);
                    R(3) = R(28);
                    FS(1, F(1) * F(25));
                    FS(1, F(0) + F(1));
                    BL(0x801906E8u, hle_fn_80189E10);
                }
                NV_R(31, 0);
            }
            R(0) = gm_u32(R(1) + 84);
            gm_set_u32(R(1) + 64, R(0));
        }
        R(3) = R(1) + 64;
        R(12) = R(1) + 68;
        BL(0x8019093Cu, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
        NV_R(26, R(3));
    }
    R(0) = gm_u32(R(28) + 88);
    R(0) = R(0) & 0x300u;
    cr_cmp_u(ctx, 0, R(0), 0x100u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x200u);
        if (!CR_BIT(ctx, 2)) {
            FMR(1, 30);
            R(3) = R(28);
            BL(0x80190994u, hle_fn_80189E40);
            FMR(1, 29);
            R(11) = R(1) + 336;
            return;
        }
    }
    FMR(1, 28);
    R(3) = R(28);
    BL(0x80190984u, hle_fn_80189E20);
    FMR(1, 29);
    R(11) = R(1) + 336;
}

/* 0x801909F0 fn_801909F0 (by use) - TextWriterBase<wchar_t>::AdjustCursor: the first line's place, by the draw flag
   called by: text_writer_print_impl */
static void text_writer_adjust_cursor(GM_CTX) {
    I2_FN(0x801909F0u);
    R(0) = gm_u32(R(3) + 88);
    R(8) = 0x802F0000u;
    LFS(31, F_0_5F28);
    NV_R(27, R(3));
    R(8) = R(0) & 0x333u;
    CR0(ctx, R(8));
    NV_R(28, R(4));
    FMR(2, 31);
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    cr_cmp_u(ctx, 0, R(8), 0x300u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
        if (!CR_BIT(ctx, 2)) {
            STFS(R(1) + 40, 31);
            R(5) = R(30);
            R(6) = R(31);
            R(4) = R(1) + 40;
            STFS(R(1) + 44, 31);
            STFS(R(1) + 48, 31);
            STFS(R(1) + 52, 31);
            R(7) = gm_u32(R(3) + 0);
            gm_set_u32(R(1) + 248, R(7));
            R(7) = gm_u32(R(3) + 4);
            gm_set_u32(R(1) + 252, R(7));
            R(7) = gm_u32(R(3) + 8);
            gm_set_u32(R(1) + 256, R(7));
            R(7) = gm_u32(R(3) + 12);
            gm_set_u32(R(1) + 260, R(7));
            R(7) = gm_u32(R(3) + 16);
            gm_set_u32(R(1) + 264, R(7));
            R(7) = gm_u32(R(3) + 20);
            gm_set_u32(R(1) + 268, R(7));
            R(7) = gm_u32(R(3) + 24);
            gm_set_u32(R(1) + 272, R(7));
            R(7) = gm_u32(R(3) + 28);
            gm_set_u32(R(1) + 276, R(7));
            R(7) = gm_u32(R(3) + 32);
            gm_set_u32(R(1) + 280, R(7));
            R(8) = gm_u32(R(3) + 36);
            R(7) = gm_u32(R(3) + 40);
            gm_set_u32(R(1) + 288, R(7));
            gm_set_u32(R(1) + 284, R(8));
            R(8) = gm_u32(R(3) + 44);
            R(7) = gm_u32(R(3) + 48);
            gm_set_u32(R(1) + 296, R(7));
            gm_set_u32(R(1) + 292, R(8));
            R(7) = gm_u32(R(3) + 52);
            gm_set_u32(R(1) + 300, R(7));
            R(8) = gm_u32(R(3) + 56);
            R(7) = gm_u32(R(3) + 60);
            gm_set_u32(R(1) + 308, R(7));
            gm_set_u32(R(1) + 304, R(8));
            R(7) = gm_u16(R(3) + 64);
            gm_set_u16(R(1) + 312, R(7));
            R(7) = gm_u8(R(3) + 66);
            gm_set_u8(R(1) + 314, R(7));
            R(7) = gm_u8(R(3) + 67);
            gm_set_u8(R(1) + 315, R(7));
            LFS(0, R(3) + 68);
            STFS(R(1) + 316, 0);
            R(7) = gm_u32(R(3) + 72);
            gm_set_u32(R(1) + 320, R(7));
            LFS(0, R(3) + 76);
            STFS(R(1) + 324, 0);
            LFS(0, R(3) + 80);
            STFS(R(1) + 328, 0);
            R(7) = gm_u32(R(3) + 84);
            gm_set_u32(R(1) + 332, R(7));
            gm_set_u32(R(1) + 336, R(0));
            R(0) = gm_u32(R(3) + 92);
            R(3) = R(1) + 248;
            gm_set_u32(R(1) + 340, R(0));
            BL(0x80190B3Cu, hle_fn_80190300);
            R(3) = R(1) + 248;
            R(4) = 0;
            BL(0x80190B48u, hle_fn_80188D90);
            LFS(3, R(1) + 40);
            LFS(2, R(1) + 48);
            LFS(1, R(1) + 44);
            LFS(0, R(1) + 52);
            FS(31, F(3) + F(2));
            FS(2, F(1) + F(0));
        }
    }
    R(0) = gm_u32(R(27) + 88);
    R(0) = R(0) & 0x30u;
    cr_cmp_u(ctx, 0, R(0), 0x10u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x20u);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(28) + 0);
            FS(0, F(0) - F(31));
            STFS(R(28) + 0, 0);
        }
    } else {
        R(3) = 0x802F0000u;
        LFS(0, R(28) + 0);
        LFS(1, F_0_5_5F38);
        FS(1, F(31) * F(1));
        FS(0, F(0) - F(1));
        STFS(R(28) + 0, 0);
    }
    R(0) = gm_u32(R(27) + 88);
    R(0) = R(0) & 0x300u;
    cr_cmp_u(ctx, 0, R(0), 0x100u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x200u);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(29) + 0);
            FS(0, F(0) - F(2));
            STFS(R(29) + 0, 0);
        }
    } else {
        R(3) = 0x802F0000u;
        LFS(0, R(29) + 0);
        LFS(1, F_0_5_5F38);
        FS(1, F(2) * F(1));
        FS(0, F(0) - F(1));
        STFS(R(29) + 0, 0);
    }
    R(0) = gm_u32(R(27) + 88);
    R(3) = R(0) & 0x3u;
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(3), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(28) + 0);
            R(3) = R(27);
            BL(0x80190E78u, hle_fn_80189E10);
        } else {
            R(4) = 0x802F0000u;
            R(3) = R(1) + 56;
            LFS(1, F_0_5F28);
            STFS(R(1) + 8, 1);
            FMR(2, 1);
            STFS(R(1) + 12, 1);
            STFS(R(1) + 16, 1);
            STFS(R(1) + 20, 1);
            R(4) = gm_u32(R(27) + 0);
            gm_set_u32(R(1) + 56, R(4));
            R(4) = gm_u32(R(27) + 4);
            gm_set_u32(R(1) + 60, R(4));
            R(4) = gm_u32(R(27) + 8);
            gm_set_u32(R(1) + 64, R(4));
            R(4) = gm_u32(R(27) + 12);
            gm_set_u32(R(1) + 68, R(4));
            R(4) = gm_u32(R(27) + 16);
            gm_set_u32(R(1) + 72, R(4));
            R(4) = gm_u32(R(27) + 20);
            gm_set_u32(R(1) + 76, R(4));
            R(4) = gm_u32(R(27) + 24);
            gm_set_u32(R(1) + 80, R(4));
            R(4) = gm_u32(R(27) + 28);
            gm_set_u32(R(1) + 84, R(4));
            R(4) = gm_u32(R(27) + 32);
            gm_set_u32(R(1) + 88, R(4));
            R(5) = gm_u32(R(27) + 36);
            R(4) = gm_u32(R(27) + 40);
            gm_set_u32(R(1) + 96, R(4));
            gm_set_u32(R(1) + 92, R(5));
            R(5) = gm_u32(R(27) + 44);
            R(4) = gm_u32(R(27) + 48);
            gm_set_u32(R(1) + 104, R(4));
            gm_set_u32(R(1) + 100, R(5));
            R(4) = gm_u32(R(27) + 52);
            gm_set_u32(R(1) + 108, R(4));
            R(5) = gm_u32(R(27) + 56);
            R(4) = gm_u32(R(27) + 60);
            gm_set_u32(R(1) + 116, R(4));
            gm_set_u32(R(1) + 112, R(5));
            R(4) = gm_u16(R(27) + 64);
            gm_set_u16(R(1) + 120, R(4));
            R(4) = gm_u8(R(27) + 66);
            gm_set_u8(R(1) + 122, R(4));
            R(4) = gm_u8(R(27) + 67);
            gm_set_u8(R(1) + 123, R(4));
            LFS(0, R(27) + 68);
            STFS(R(1) + 124, 0);
            R(4) = gm_u32(R(27) + 72);
            gm_set_u32(R(1) + 128, R(4));
            LFS(0, R(27) + 76);
            STFS(R(1) + 132, 0);
            LFS(0, R(27) + 80);
            STFS(R(1) + 136, 0);
            R(4) = gm_u32(R(27) + 84);
            gm_set_u32(R(1) + 140, R(4));
            gm_set_u32(R(1) + 144, R(0));
            R(0) = gm_u32(R(27) + 92);
            gm_set_u32(R(1) + 148, R(0));
            BL(0x80190E28u, hle_fn_80189E00);
            R(5) = R(30);
            R(6) = R(31);
            R(3) = R(1) + 56;
            R(4) = R(1) + 8;
            BL(0x80190E3Cu, hle_fn_8018FF00);
            LFS(1, R(1) + 16);
            R(3) = R(1) + 56;
            LFS(0, R(1) + 8);
            R(4) = 0;
            FS(30, F(1) - F(0));
            BL(0x80190E54u, hle_fn_80188D90);
            FS(1, F(31) - F(30));
            LFS(0, R(28) + 0);
            R(3) = R(27);
            FS(1, F(0) + F(1));
            BL(0x80190E68u, hle_fn_80189E10);
        }
    } else {
        R(4) = 0x802F0000u;
        R(3) = R(1) + 152;
        LFS(1, F_0_5F28);
        STFS(R(1) + 24, 1);
        FMR(2, 1);
        STFS(R(1) + 28, 1);
        STFS(R(1) + 32, 1);
        STFS(R(1) + 36, 1);
        R(4) = gm_u32(R(27) + 0);
        gm_set_u32(R(1) + 152, R(4));
        R(4) = gm_u32(R(27) + 4);
        gm_set_u32(R(1) + 156, R(4));
        R(4) = gm_u32(R(27) + 8);
        gm_set_u32(R(1) + 160, R(4));
        R(4) = gm_u32(R(27) + 12);
        gm_set_u32(R(1) + 164, R(4));
        R(4) = gm_u32(R(27) + 16);
        gm_set_u32(R(1) + 168, R(4));
        R(4) = gm_u32(R(27) + 20);
        gm_set_u32(R(1) + 172, R(4));
        R(4) = gm_u32(R(27) + 24);
        gm_set_u32(R(1) + 176, R(4));
        R(4) = gm_u32(R(27) + 28);
        gm_set_u32(R(1) + 180, R(4));
        R(4) = gm_u32(R(27) + 32);
        gm_set_u32(R(1) + 184, R(4));
        R(5) = gm_u32(R(27) + 36);
        R(4) = gm_u32(R(27) + 40);
        gm_set_u32(R(1) + 192, R(4));
        gm_set_u32(R(1) + 188, R(5));
        R(5) = gm_u32(R(27) + 44);
        R(4) = gm_u32(R(27) + 48);
        gm_set_u32(R(1) + 200, R(4));
        gm_set_u32(R(1) + 196, R(5));
        R(4) = gm_u32(R(27) + 52);
        gm_set_u32(R(1) + 204, R(4));
        R(5) = gm_u32(R(27) + 56);
        R(4) = gm_u32(R(27) + 60);
        gm_set_u32(R(1) + 212, R(4));
        gm_set_u32(R(1) + 208, R(5));
        R(4) = gm_u16(R(27) + 64);
        gm_set_u16(R(1) + 216, R(4));
        R(4) = gm_u8(R(27) + 66);
        gm_set_u8(R(1) + 218, R(4));
        R(4) = gm_u8(R(27) + 67);
        gm_set_u8(R(1) + 219, R(4));
        LFS(0, R(27) + 68);
        STFS(R(1) + 220, 0);
        R(4) = gm_u32(R(27) + 72);
        gm_set_u32(R(1) + 224, R(4));
        LFS(0, R(27) + 76);
        STFS(R(1) + 228, 0);
        LFS(0, R(27) + 80);
        STFS(R(1) + 232, 0);
        R(4) = gm_u32(R(27) + 84);
        gm_set_u32(R(1) + 236, R(4));
        gm_set_u32(R(1) + 240, R(0));
        R(0) = gm_u32(R(27) + 92);
        gm_set_u32(R(1) + 244, R(0));
        BL(0x80190CE0u, hle_fn_80189E00);
        R(5) = R(30);
        R(6) = R(31);
        R(3) = R(1) + 152;
        R(4) = R(1) + 24;
        BL(0x80190CF4u, hle_fn_8018FF00);
        LFS(1, R(1) + 32);
        R(3) = R(1) + 152;
        LFS(0, R(1) + 24);
        R(4) = 0;
        FS(30, F(1) - F(0));
        BL(0x80190D0Cu, hle_fn_80188D90);
        R(3) = 0x802F0000u;
        FS(2, F(31) - F(30));
        LFS(1, F_0_5_5F38);
        R(3) = R(27);
        LFS(0, R(28) + 0);
        FS(1, F(2) * F(1));
        FS(1, F(0) + F(1));
        BL(0x80190D2Cu, hle_fn_80189E10);
    }
    R(0) = gm_u32(R(27) + 88);
    R(0) = R(0) & 0x300u;
    cr_cmp_u(ctx, 0, R(0), 0x300u);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27);
        BL(0x80190EA0u, hle_fn_80189C30);
        LFS(0, R(29) + 0);
        R(3) = R(27);
        FS(1, F(0) + F(1));
        BL(0x80190EB0u, hle_fn_80189E20);
    } else {
        LFS(1, R(29) + 0);
        R(3) = R(27);
        BL(0x80190E94u, hle_fn_80189E20);
    }
    FMR(1, 31);
    R(11) = R(1) + 368;
}

/* 0x80190F00 fn_80190F00 (by use) - the unit's static initializer: the two default tag processors
   called by: the table at 802EDC18 */
static void tag_processor_static_init(GM_CTX) {
    I2_FN(0x80190F00u);
    NV_R(31, 0x80380000u);
    R(0) = gm_u8(TAG_C_INIT);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0x80380000u);
        R(3) = TAG_C_DEFAULT;
        BL(0x80190F30u, hle_fn_8018B080);
        R(3) = TAG_C_DEFAULT;
        R(4) = FN_8018B090;
        R(5) = TAG_C_DTOR_NODE;
        BL(0x80190F48u, __register_global_object_802DC780);
        R(0) = 1;
        gm_set_u8(TAG_C_INIT, R(0));
    }
    NV_R(30, 0x80380000u);
    R(0) = gm_u8(TAG_W_INIT);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0x80380000u);
        R(3) = TAG_W_DEFAULT;
        BL(0x80190F6Cu, hle_fn_8018B5E0);
        R(3) = TAG_W_DEFAULT;
        R(4) = FN_8018B5F0;
        R(5) = TAG_W_DTOR_NODE;
        BL(0x80190F84u, __register_global_object_802DC780);
        R(0) = 1;
        gm_set_u8(TAG_W_INIT, R(0));
    }
}


/* ================================================================== MIX: the mixer channels */

/* 0x80190FB0 fn_80190FB0 (by use) - __MIXSetPan: a channel's pan to its left / right / surround attenuations, by the sound mode
   called by: mix_init, mix_init_channel, mix_set_pan_checked */
static void mix_set_pan(GM_CTX) {
    R(4) = 0x80380000u;
    R(0) = gm_u32(MIX_SOUND_MODE);
    R(6) = MIX_TABLES;
    R(5) = gm_u32(R(3) + 16);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    { uint32_t a_ = R(5); R(4) = 0x7Fu - a_; ctx->xer_ca = 0x7Fu >= a_; }
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(5) = MIX_TABLES_790;
        R(0) = gm_u32(R(5) + R(0));
        R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(3) + 24, R(0));
        R(0) = 0;
        R(4) = gm_u32(R(5) + R(4));
        gm_set_u32(R(3) + 28, R(4));
        R(4) = gm_u32(MIX_TABLES_790);
        gm_set_u32(R(3) + 32, R(4));
        R(4) = gm_u32(R(5) + 508);
        gm_set_u32(R(3) + 36, R(4));
        gm_set_u32(R(3) + 40, R(0));
        gm_set_u32(R(3) + 44, R(0));
    } else {
        R(8) = rotl32(R(5), 1) & 0xFFFFFFFEu;
        R(5) = MIX_TABLES_990;
        R(0) = (uint32_t)(int16_t)gm_u16(R(5) + R(8));
        R(7) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        gm_set_u32(R(3) + 24, R(0));
        R(4) = MIX_TABLES_A90;
        R(0) = (uint32_t)(int16_t)gm_u16(R(5) + R(7));
        gm_set_u32(R(3) + 28, R(0));
        R(0) = (uint32_t)(int16_t)gm_u16(MIX_TABLES_990);
        gm_set_u32(R(3) + 32, R(0));
        R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 254);
        gm_set_u32(R(3) + 36, R(0));
        R(0) = (uint32_t)(int16_t)gm_u16(R(4) + R(7));
        gm_set_u32(R(3) + 40, R(0));
        R(0) = (uint32_t)(int16_t)gm_u16(R(4) + R(8));
        gm_set_u32(R(3) + 44, R(0));
    }
}

/* 0x80191050 fn_80191050 (by use) - MIXInit
   called by: fn_801748E0 */
static void mix_init(GM_CTX) {
    I2_FN(0x80191050u);
    NV_R(27, SYN_VOICE_TO_AX);
    BL(0x80191070u, fn_801A00B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(MIX_CHANNELS_644);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(5) = SYN_VOICE_TO_AX;
            R(3) = 0xFFFFFFFFu;
            gm_set_u8(R(5) + 0, R(3));
            R(0) = 2;
            R(4) = SYN_AX_TO_VOICE;
            gm_set_u8(R(5) + 1, R(3));
            gm_set_u8(R(5) + 2, R(3));
            gm_set_u8(R(5) + 3, R(3));
            gm_set_u8(R(5) + 4, R(3));
            gm_set_u8(R(5) + 5, R(3));
            gm_set_u8(R(5) + 6, R(3));
            gm_set_u8(R(5) + 7, R(3));
            gm_set_u8(R(5) + 8, R(3));
            gm_set_u8(R(5) + 9, R(3));
            gm_set_u8(R(5) + 10, R(3));
            gm_set_u8(R(5) + 11, R(3));
            gm_set_u8(R(5) + 12, R(3));
            gm_set_u8(R(5) + 13, R(3));
            gm_set_u8(R(5) + 14, R(3));
            gm_set_u8(R(5) + 15, R(3));
            ctx->ctr = R(0);
            for (;;) {
                gm_set_u8(R(4) + 0, R(3));
                gm_set_u8(R(4) + 1, R(3));
                gm_set_u8(R(4) + 2, R(3));
                gm_set_u8(R(4) + 3, R(3));
                gm_set_u8(R(4) + 4, R(3));
                gm_set_u8(R(4) + 5, R(3));
                gm_set_u8(R(4) + 6, R(3));
                gm_set_u8(R(4) + 7, R(3));
                gm_set_u8(R(4) + 8, R(3));
                gm_set_u8(R(4) + 9, R(3));
                gm_set_u8(R(4) + 10, R(3));
                gm_set_u8(R(4) + 11, R(3));
                gm_set_u8(R(4) + 12, R(3));
                gm_set_u8(R(4) + 13, R(3));
                gm_set_u8(R(4) + 14, R(3));
                gm_set_u8(R(4) + 15, R(3));
                gm_set_u8(R(4) + 16, R(3));
                gm_set_u8(R(4) + 17, R(3));
                gm_set_u8(R(4) + 18, R(3));
                gm_set_u8(R(4) + 19, R(3));
                gm_set_u8(R(4) + 20, R(3));
                gm_set_u8(R(4) + 21, R(3));
                gm_set_u8(R(4) + 22, R(3));
                gm_set_u8(R(4) + 23, R(3));
                gm_set_u8(R(4) + 24, R(3));
                gm_set_u8(R(4) + 25, R(3));
                gm_set_u8(R(4) + 26, R(3));
                gm_set_u8(R(4) + 27, R(3));
                gm_set_u8(R(4) + 28, R(3));
                gm_set_u8(R(4) + 29, R(3));
                gm_set_u8(R(4) + 30, R(3));
                gm_set_u8(R(4) + 31, R(3));
                gm_set_u8(R(4) + 32, R(3));
                gm_set_u8(R(4) + 33, R(3));
                gm_set_u8(R(4) + 34, R(3));
                gm_set_u8(R(4) + 35, R(3));
                gm_set_u8(R(4) + 36, R(3));
                gm_set_u8(R(4) + 37, R(3));
                gm_set_u8(R(4) + 38, R(3));
                gm_set_u8(R(4) + 39, R(3));
                gm_set_u8(R(4) + 40, R(3));
                gm_set_u8(R(4) + 41, R(3));
                gm_set_u8(R(4) + 42, R(3));
                gm_set_u8(R(4) + 43, R(3));
                gm_set_u8(R(4) + 44, R(3));
                gm_set_u8(R(4) + 45, R(3));
                gm_set_u8(R(4) + 46, R(3));
                gm_set_u8(R(4) + 47, R(3));
                R(4) = R(4) + 48;
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
            R(0) = MIX_CHANNELS_4;
            gm_set_u32(MIX_CHANNELS, R(0));
            NV_R(25, 0);
            NV_R(26, 0);
            NV_R(28, 0);
            NV_R(29, 0x50000000u);
            NV_R(30, 0 - 960);
            NV_R(31, 64);
            for (;;) {
                R(3) = gm_u32(MIX_CHANNELS);
                gm_set_u32(R(3) + R(26), R(28));
                R(0) = gm_u32(MIX_CHANNELS);
                R(3) = R(0) + R(26);
                gm_set_u32(R(3) + 4, R(29));
                gm_set_u32(R(3) + 8, R(28));
                gm_set_u32(R(3) + 12, R(30));
                gm_set_u32(R(3) + 20, R(28));
                gm_set_u32(R(3) + 16, R(31));
                gm_set_u16(R(3) + 96, R(28));
                gm_set_u16(R(3) + 92, R(28));
                gm_set_u16(R(3) + 88, R(28));
                gm_set_u16(R(3) + 84, R(28));
                gm_set_u16(R(3) + 80, R(28));
                gm_set_u16(R(3) + 76, R(28));
                gm_set_u16(R(3) + 72, R(28));
                gm_set_u16(R(3) + 68, R(28));
                gm_set_u16(R(3) + 64, R(28));
                gm_set_u16(R(3) + 60, R(28));
                gm_set_u16(R(3) + 56, R(28));
                gm_set_u16(R(3) + 52, R(28));
                gm_set_u16(R(3) + 48, R(28));
                BL(0x8019121Cu, hle_fn_80190FB0);
                NV_R(25, R(25) + 1);
                NV_R(26, R(26) + 100);
                cr_cmp_s(ctx, 0, (int32_t)R(25), 16);
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 1;
                    gm_set_u32(MIX_SOUND_MODE, R(0));
                    gm_set_u32(MIX_CHANNELS_644, R(0));
                    R(11) = R(1) + 48;
                    return;
                }
                GM_LOOP();
            }
        }
    }
    R(11) = R(1) + 48;
}

/* 0x80191250 SetTRKConnected - MIXSetSoundMode
   called by: fn_80174DE0 */
static void mix_set_sound_mode(GM_CTX) {
    R(4) = 0x80380000u;
    gm_set_u32(MIX_SOUND_MODE, R(3));
}

/* 0x80191260 fn_80191260 (by use) - MIXInitChannel(voice, input, aux A, aux B ..., pan, span, fader): the mixer's channel and the voice's volumes
   called by: syn_note_on */
static void mix_init_channel(GM_CTX) {
    I2_FN(0x80191260u);
    R(0) = 0;
    NV_R(31, SYN_VOICE_TO_AX);
    R(8) = SYN_AX_TO_VOICE;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(9) = gm_u32(R(3) + 24);
    R(10) = gm_u32(MIX_CHANNELS);
    R(8) = gm_u8(R(8) + R(9));
    R(8) = (uint32_t)(int8_t)R(8);
    R(8) = (int32_t)R(8) * 100;
    gm_set_u32(R(10) + R(8), R(3));
    NV_R(30, R(10) + R(8));
    R(3) = R(30);
    gm_set_u32(R(30) + 4, R(0));
    gm_set_u32(R(30) + 8, R(4));
    gm_set_u32(R(30) + 12, R(5));
    gm_set_u32(R(30) + 16, R(6));
    gm_set_u32(R(30) + 20, R(7));
    BL(0x801912CCu, hle_fn_80190FB0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), -904);
    if (CR_BIT(ctx, 1)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 60);
        if (CR_BIT(ctx, 0)) {
            R(0) = R(29) + 904;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(3) = MIX_TABLES;
            R(0) = gm_u16(R(3) + R(0));
        } else {
            R(3) = 0x10000u;
            R(0) = R(3) - 156;
        }
    } else {
        R(0) = 0;
    }
    gm_set_u16(R(30) + 48, R(0));
    NV_R(29, 0);
    R(0) = gm_u32(MIX_SOUND_MODE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 20);
        R(0) = gm_u32(R(30) + 32);
        R(3) = R(3) + R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
            if (CR_BIT(ctx, 0)) {
                R(0) = R(3) + 904;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = MIX_TABLES;
                R(0) = gm_u16(R(3) + R(0));
            } else {
                R(3) = 0x10000u;
                R(0) = R(3) - 156;
            }
        } else {
            R(0) = 0;
        }
        gm_set_u16(R(30) + 52, R(0));
        R(3) = gm_u32(R(30) + 20);
        R(0) = gm_u32(R(30) + 32);
        R(3) = R(3) + R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
            if (CR_BIT(ctx, 0)) {
                R(0) = R(3) + 904;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = MIX_TABLES;
                R(0) = gm_u16(R(3) + R(0));
            } else {
                R(3) = 0x10000u;
                R(0) = R(3) - 156;
            }
        } else {
            R(0) = 0;
        }
        gm_set_u16(R(30) + 56, R(0));
        R(3) = gm_u32(R(30) + 20);
        R(0) = gm_u32(R(30) + 36);
        R(3) = R(3) + R(0);
        R(3) = R(3) - 30;
        cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
            if (CR_BIT(ctx, 0)) {
                R(0) = R(3) + 904;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = MIX_TABLES;
                R(0) = gm_u16(R(3) + R(0));
            } else {
                R(3) = 0x10000u;
                R(0) = R(3) - 156;
            }
        } else {
            R(0) = 0;
        }
        gm_set_u16(R(30) + 60, R(0));
        R(4) = gm_u32(R(30) + 32);
        R(0) = gm_u32(R(30) + 20);
        R(3) = gm_u32(R(30) + 12);
        R(0) = R(4) + R(0);
        R(3) = R(3) + R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
            if (CR_BIT(ctx, 0)) {
                R(0) = R(3) + 904;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = MIX_TABLES;
                R(0) = gm_u16(R(3) + R(0));
            } else {
                R(3) = 0x10000u;
                R(0) = R(3) - 156;
            }
        } else {
            R(0) = 0;
        }
        gm_set_u16(R(30) + 64, R(0));
        R(4) = gm_u32(R(30) + 32);
        R(0) = gm_u32(R(30) + 20);
        R(3) = gm_u32(R(30) + 12);
        R(0) = R(4) + R(0);
        R(3) = R(3) + R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
            if (CR_BIT(ctx, 0)) {
                R(0) = R(3) + 904;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = MIX_TABLES;
                R(0) = gm_u16(R(3) + R(0));
            } else {
                R(3) = 0x10000u;
                R(0) = R(3) - 156;
            }
        } else {
            R(0) = 0;
        }
        gm_set_u16(R(30) + 68, R(0));
        R(4) = gm_u32(R(30) + 20);
        R(0) = gm_u32(R(30) + 12);
        R(3) = gm_u32(R(30) + 36);
        R(0) = R(4) + R(0);
        R(3) = R(0) + R(3);
        R(3) = R(3) - 30;
        cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
            if (CR_BIT(ctx, 0)) {
                R(0) = R(3) + 904;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = MIX_TABLES;
                R(0) = gm_u16(R(3) + R(0));
            } else {
                R(3) = 0x10000u;
                R(0) = R(3) - 156;
            }
        } else {
            R(0) = 0;
        }
        gm_set_u16(R(30) + 72, R(0));
        R(0) = 0;
        gm_set_u16(R(30) + 76, R(0));
        gm_set_u16(R(30) + 80, R(0));
        gm_set_u16(R(30) + 84, R(0));
        gm_set_u16(R(30) + 88, R(0));
        gm_set_u16(R(30) + 92, R(0));
        gm_set_u16(R(30) + 96, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(30) + 32);
            R(0) = gm_u32(R(30) + 20);
            R(3) = gm_u32(R(30) + 24);
            R(0) = R(4) + R(0);
            R(3) = R(3) + R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                if (CR_BIT(ctx, 0)) {
                    R(0) = R(3) + 904;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(3) = MIX_TABLES;
                    R(0) = gm_u16(R(3) + R(0));
                } else {
                    R(3) = 0x10000u;
                    R(0) = R(3) - 156;
                }
            } else {
                R(0) = 0;
            }
            gm_set_u16(R(30) + 52, R(0));
            R(4) = gm_u32(R(30) + 32);
            R(0) = gm_u32(R(30) + 20);
            R(3) = gm_u32(R(30) + 28);
            R(0) = R(4) + R(0);
            R(3) = R(3) + R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                if (CR_BIT(ctx, 0)) {
                    R(0) = R(3) + 904;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(3) = MIX_TABLES;
                    R(0) = gm_u16(R(3) + R(0));
                } else {
                    R(3) = 0x10000u;
                    R(0) = R(3) - 156;
                }
            } else {
                R(0) = 0;
            }
            gm_set_u16(R(30) + 56, R(0));
            R(3) = gm_u32(R(30) + 20);
            R(0) = gm_u32(R(30) + 36);
            R(3) = R(3) + R(0);
            R(3) = R(3) - 30;
            cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                if (CR_BIT(ctx, 0)) {
                    R(0) = R(3) + 904;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(3) = MIX_TABLES;
                    R(0) = gm_u16(R(3) + R(0));
                } else {
                    R(3) = 0x10000u;
                    R(0) = R(3) - 156;
                }
            } else {
                R(0) = 0;
            }
            gm_set_u16(R(30) + 60, R(0));
            R(5) = gm_u32(R(30) + 32);
            R(3) = gm_u32(R(30) + 24);
            R(4) = gm_u32(R(30) + 20);
            R(0) = gm_u32(R(30) + 12);
            R(3) = R(5) + R(3);
            R(0) = R(4) + R(0);
            R(3) = R(3) + R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                if (CR_BIT(ctx, 0)) {
                    R(0) = R(3) + 904;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(3) = MIX_TABLES;
                    R(0) = gm_u16(R(3) + R(0));
                } else {
                    R(3) = 0x10000u;
                    R(0) = R(3) - 156;
                }
            } else {
                R(0) = 0;
            }
            gm_set_u16(R(30) + 64, R(0));
            R(5) = gm_u32(R(30) + 32);
            R(3) = gm_u32(R(30) + 28);
            R(4) = gm_u32(R(30) + 20);
            R(0) = gm_u32(R(30) + 12);
            R(3) = R(5) + R(3);
            R(0) = R(4) + R(0);
            R(3) = R(3) + R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                if (CR_BIT(ctx, 0)) {
                    R(0) = R(3) + 904;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(3) = MIX_TABLES;
                    R(0) = gm_u16(R(3) + R(0));
                } else {
                    R(3) = 0x10000u;
                    R(0) = R(3) - 156;
                }
            } else {
                R(0) = 0;
            }
            gm_set_u16(R(30) + 68, R(0));
            R(4) = gm_u32(R(30) + 20);
            R(0) = gm_u32(R(30) + 12);
            R(3) = gm_u32(R(30) + 36);
            R(0) = R(4) + R(0);
            R(3) = R(0) + R(3);
            R(3) = R(3) - 30;
            cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                if (CR_BIT(ctx, 0)) {
                    R(0) = R(3) + 904;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(3) = MIX_TABLES;
                    R(0) = gm_u16(R(3) + R(0));
                } else {
                    R(3) = 0x10000u;
                    R(0) = R(3) - 156;
                }
            } else {
                R(0) = 0;
            }
            gm_set_u16(R(30) + 72, R(0));
            R(0) = 0;
            gm_set_u16(R(30) + 76, R(0));
            gm_set_u16(R(30) + 80, R(0));
            gm_set_u16(R(30) + 84, R(0));
            gm_set_u16(R(30) + 88, R(0));
            gm_set_u16(R(30) + 92, R(0));
            gm_set_u16(R(30) + 96, R(0));
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(30) + 32);
                R(0) = gm_u32(R(30) + 20);
                R(3) = gm_u32(R(30) + 24);
                R(0) = R(4) + R(0);
                R(3) = R(3) + R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(3) + 904;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = MIX_TABLES;
                        R(0) = gm_u16(R(3) + R(0));
                    } else {
                        R(3) = 0x10000u;
                        R(0) = R(3) - 156;
                    }
                } else {
                    R(0) = 0;
                }
                gm_set_u16(R(30) + 52, R(0));
                R(4) = gm_u32(R(30) + 32);
                R(0) = gm_u32(R(30) + 20);
                R(3) = gm_u32(R(30) + 28);
                R(0) = R(4) + R(0);
                R(3) = R(3) + R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(3) + 904;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = MIX_TABLES;
                        R(0) = gm_u16(R(3) + R(0));
                    } else {
                        R(3) = 0x10000u;
                        R(0) = R(3) - 156;
                    }
                } else {
                    R(0) = 0;
                }
                gm_set_u16(R(30) + 56, R(0));
                R(4) = gm_u32(R(30) + 36);
                R(0) = gm_u32(R(30) + 20);
                R(3) = gm_u32(R(30) + 40);
                R(0) = R(4) + R(0);
                R(3) = R(3) + R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(3) + 904;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = MIX_TABLES;
                        R(0) = gm_u16(R(3) + R(0));
                    } else {
                        R(3) = 0x10000u;
                        R(0) = R(3) - 156;
                    }
                } else {
                    R(0) = 0;
                }
                gm_set_u16(R(30) + 60, R(0));
                R(4) = gm_u32(R(30) + 36);
                R(0) = gm_u32(R(30) + 20);
                R(3) = gm_u32(R(30) + 44);
                R(0) = R(4) + R(0);
                R(3) = R(3) + R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(3) + 904;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = MIX_TABLES;
                        R(0) = gm_u16(R(3) + R(0));
                    } else {
                        R(3) = 0x10000u;
                        R(0) = R(3) - 156;
                    }
                } else {
                    R(0) = 0;
                }
                gm_set_u16(R(30) + 88, R(0));
                R(5) = gm_u32(R(30) + 32);
                R(3) = gm_u32(R(30) + 24);
                R(4) = gm_u32(R(30) + 20);
                R(0) = gm_u32(R(30) + 12);
                R(3) = R(5) + R(3);
                R(0) = R(4) + R(0);
                R(3) = R(3) + R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(3) + 904;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = MIX_TABLES;
                        R(0) = gm_u16(R(3) + R(0));
                    } else {
                        R(3) = 0x10000u;
                        R(0) = R(3) - 156;
                    }
                } else {
                    R(0) = 0;
                }
                gm_set_u16(R(30) + 64, R(0));
                R(5) = gm_u32(R(30) + 32);
                R(3) = gm_u32(R(30) + 28);
                R(4) = gm_u32(R(30) + 20);
                R(0) = gm_u32(R(30) + 12);
                R(3) = R(5) + R(3);
                R(0) = R(4) + R(0);
                R(3) = R(3) + R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(3) + 904;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = MIX_TABLES;
                        R(0) = gm_u16(R(3) + R(0));
                    } else {
                        R(3) = 0x10000u;
                        R(0) = R(3) - 156;
                    }
                } else {
                    R(0) = 0;
                }
                gm_set_u16(R(30) + 68, R(0));
                R(5) = gm_u32(R(30) + 36);
                R(3) = gm_u32(R(30) + 40);
                R(4) = gm_u32(R(30) + 20);
                R(0) = gm_u32(R(30) + 12);
                R(3) = R(5) + R(3);
                R(0) = R(4) + R(0);
                R(3) = R(3) + R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(3) + 904;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = MIX_TABLES;
                        R(0) = gm_u16(R(3) + R(0));
                    } else {
                        R(3) = 0x10000u;
                        R(0) = R(3) - 156;
                    }
                } else {
                    R(0) = 0;
                }
                gm_set_u16(R(30) + 72, R(0));
                R(5) = gm_u32(R(30) + 36);
                R(3) = gm_u32(R(30) + 44);
                R(4) = gm_u32(R(30) + 20);
                R(0) = gm_u32(R(30) + 12);
                R(3) = R(5) + R(3);
                R(0) = R(4) + R(0);
                R(3) = R(3) + R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -904);
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 60);
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(3) + 904;
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = MIX_TABLES;
                        R(0) = gm_u16(R(3) + R(0));
                    } else {
                        R(3) = 0x10000u;
                        R(0) = R(3) - 156;
                    }
                } else {
                    R(0) = 0;
                }
                gm_set_u16(R(30) + 92, R(0));
                R(0) = 0;
                NV_R(29, R(29) | 0x80000000u);
                gm_set_u16(R(30) + 76, R(0));
                gm_set_u16(R(30) + 80, R(0));
                gm_set_u16(R(30) + 84, R(0));
                gm_set_u16(R(30) + 96, R(0));
            }
        }
    }
    BL(0x801919E8u, OSDisableInterrupts_801B1140);
    R(4) = gm_u16(R(30) + 48);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u16(R(28) + 146, R(4));
    R(3) = R(28) + 62;
    gm_set_u16(R(28) + 148, R(0));
    R(0) = gm_u16(R(30) + 52);
    gm_set_u16(R(28) + 60, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x1u);
    R(0) = 0;
    gm_set_u16(R(3) + 0, R(0));
    R(0) = gm_u16(R(30) + 56);
    gm_set_u16(R(3) + 2, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x2u);
    R(0) = 0;
    gm_set_u16(R(3) + 4, R(0));
    R(0) = gm_u16(R(30) + 64);
    gm_set_u16(R(3) + 6, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x10000u);
    R(0) = 0;
    gm_set_u16(R(3) + 8, R(0));
    R(0) = gm_u16(R(30) + 68);
    gm_set_u16(R(3) + 10, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x20000u);
    R(0) = 0;
    gm_set_u16(R(3) + 12, R(0));
    R(0) = gm_u16(R(30) + 76);
    gm_set_u16(R(3) + 14, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x200000u);
    R(0) = 0;
    gm_set_u16(R(3) + 16, R(0));
    R(0) = gm_u16(R(30) + 80);
    gm_set_u16(R(3) + 18, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x400000u);
    R(0) = 0;
    gm_set_u16(R(3) + 20, R(0));
    R(0) = gm_u16(R(30) + 88);
    gm_set_u16(R(3) + 22, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x4000000u);
    R(0) = 0;
    gm_set_u16(R(3) + 24, R(0));
    R(0) = gm_u16(R(30) + 92);
    gm_set_u16(R(3) + 26, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x8000000u);
    R(0) = 0;
    gm_set_u16(R(3) + 28, R(0));
    R(0) = gm_u16(R(30) + 60);
    gm_set_u16(R(3) + 30, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x8u);
    R(0) = 0;
    gm_set_u16(R(3) + 32, R(0));
    R(0) = gm_u16(R(30) + 72);
    gm_set_u16(R(3) + 34, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x80000u);
    R(0) = 0;
    gm_set_u16(R(3) + 36, R(0));
    R(0) = gm_u16(R(30) + 84);
    gm_set_u16(R(3) + 38, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x1000000u);
    R(0) = 0;
    gm_set_u16(R(3) + 40, R(0));
    R(0) = gm_u16(R(30) + 96);
    gm_set_u16(R(3) + 42, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) NV_R(29, R(29) | 0x20000000u);
    R(0) = gm_u32(R(28) + 28);
    NV_R(30, 0);
    gm_set_u16(R(3) + 44, R(30));
    R(3) = R(28) + 258;
    R(0) = R(0) | 0x112u;
    R(4) = 0;
    gm_set_u32(R(28) + 52, R(29));
    R(5) = 32;
    gm_set_u32(R(28) + 28, R(0));
    BL(0x80191B70u, memset_800046B4);
    R(0) = gm_u32(R(28) + 28);
    R(3) = R(31);
    gm_set_u16(R(28) + 256, R(30));
    R(0) = R(0) | 0x3000000u;
    gm_set_u32(R(28) + 28, R(0));
    BL(0x80191B88u, hle_OSRestoreInterrupts);
}

/* 0x80191BB0 fn_80191BB0 (by use) - MIXReleaseChannel
   called by: syn_quit_synth, syn_note_on, syn_voice_dropped, syn_service_voice */
static void mix_release_channel(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(4) = SYN_AX_TO_VOICE;
    R(3) = 0x80380000u;
    R(0) = gm_u8(R(4) + R(0));
    R(4) = 0;
    R(3) = gm_u32(MIX_CHANNELS);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = (int32_t)R(0) * 100;
    gm_set_u32(R(3) + R(0), R(4));
}

/* 0x80191BE0 fn_80191BE0 (by use) - MIXSetInput
   called by: syn_update_mix */
static void mix_set_input(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(5) = SYN_AX_TO_VOICE;
    R(3) = 0x80380000u;
    R(0) = gm_u8(R(5) + R(0));
    R(3) = gm_u32(MIX_CHANNELS);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = (int32_t)R(0) * 100;
    R(3) = R(3) + R(0);
    gm_set_u32(R(3) + 8, R(4));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) | 0x10000000u;
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x80191C20 fn_80191C20 (by use) - MIXSetAuxA
   called by: syn_update_mix */
static void mix_set_aux_a(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(5) = SYN_AX_TO_VOICE;
    R(3) = 0x80380000u;
    R(0) = gm_u8(R(5) + R(0));
    R(3) = gm_u32(MIX_CHANNELS);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = (int32_t)R(0) * 100;
    R(3) = R(3) + R(0);
    gm_set_u32(R(3) + 12, R(4));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) | 0x40000000u;
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x80191C60 fn_80191C60 (by use) - MIXSetPan (0 .. 127)
   called by: syn_update_mix */
static void mix_set_pan_checked(GM_CTX) {
    I2_FN(0x80191C60u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = SYN_AX_TO_VOICE;
    R(0) = gm_u32(R(3) + 24);
    R(3) = 0x80380000u;
    R(3) = gm_u32(MIX_CHANNELS);
    R(0) = gm_u8(R(5) + R(0));
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = (int32_t)R(0) * 100;
    NV_R(31, R(3) + R(0));
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 127);
        R(0) = 127;
        if (!CR_BIT(ctx, 1)) R(0) = R(4);
    } else {
        R(0) = 0;
    }
    gm_set_u32(R(31) + 16, R(0));
    R(3) = R(31);
    BL(0x80191CC0u, hle_fn_80190FB0);
    R(0) = gm_u32(R(31) + 4);
    R(0) = R(0) | 0x40000000u;
    gm_set_u32(R(31) + 4, R(0));
}

/* 0x80191CE0 fn_80191CE0 (by use) - MIXSetFader
   called by: syn_update_mix */
static void mix_set_fader(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    R(5) = SYN_AX_TO_VOICE;
    R(3) = 0x80380000u;
    R(0) = gm_u8(R(5) + R(0));
    R(3) = gm_u32(MIX_CHANNELS);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = (int32_t)R(0) * 100;
    R(3) = R(3) + R(0);
    gm_set_u32(R(3) + 20, R(4));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) | 0x40000000u;
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x80191D20 fn_80191D20 (by use) - MIXUpdateSettings: the 16 channels' volumes to their voices, ramped over the frame
   called by: fn_80174560 */
static void mix_update_settings(GM_CTX) {
    GM_FN(0x80191D20u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    R(6) = SYN_VOICE_TO_AX;
    R(0) = gm_u32(MIX_CHANNELS_644);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80330000u;
        R(8) = 16;
        R(4) = MIX_TABLES;
        R(7) = 0;
        R(5) = 0x10000u;
        R(0) = 0;
        R(3) = 0x2AAB0000u;
        ctx->ctr = R(8);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(10) = gm_u32(MIX_CHANNELS);
            R(9) = 0;
            { uint32_t ea_ = R(10) + R(7); R(11) = ld32(base, ea_); R(10) = ea_; }
            R(8) = 0;
            cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(29, gm_u32(R(10) + 4));
                R(12) = 0;
                NV_R(29, R(29) & 0x20000000u);
                CR0(ctx, R(29));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(29, gm_u16(R(10) + 50));
                    R(9) = 1;
                    gm_set_u16(R(10) + 48, R(29));
                    NV_R(29, gm_u32(R(10) + 4));
                    NV_R(29, R(29) & 0xDFFFFFFFu);
                    gm_set_u32(R(10) + 4, R(29));
                }
                NV_R(29, gm_u32(R(10) + 4));
                NV_R(29, R(29) & 0x10000000u);
                CR0(ctx, R(29));
                if (!CR_BIT(ctx, 2)) {
                    R(9) = gm_u32(R(10) + 8);
                    cr_cmp_s(ctx, 0, (int32_t)R(9), -904);
                    if (CR_BIT(ctx, 1)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(9), 60);
                        if (CR_BIT(ctx, 0)) {
                            R(9) = rotl32(R(9), 1) & 0xFFFFFFFEu;
                            R(9) = R(4) + R(9);
                            R(9) = gm_u16(R(9) + 1808);
                        } else {
                            R(9) = R(5) - 156;
                        }
                    } else {
                        R(9) = 0;
                    }
                    gm_set_u16(R(10) + 50, R(9));
                    R(9) = 1;
                    NV_R(29, gm_u32(R(10) + 4));
                    NV_R(29, R(29) & 0xEFFFFFFFu);
                    NV_R(29, R(29) | 0x20000000u);
                    gm_set_u32(R(10) + 4, R(29));
                }
                NV_R(29, gm_u32(R(10) + 4));
                NV_R(29, R(29) & 0x80000000u);
                CR0(ctx, R(29));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(29, gm_u16(R(10) + 54));
                    R(8) = 1;
                    gm_set_u16(R(10) + 52, R(29));
                    NV_R(29, gm_u16(R(10) + 58));
                    gm_set_u16(R(10) + 56, R(29));
                    NV_R(29, gm_u16(R(10) + 62));
                    gm_set_u16(R(10) + 60, R(29));
                    NV_R(29, gm_u16(R(10) + 66));
                    gm_set_u16(R(10) + 64, R(29));
                    NV_R(29, gm_u16(R(10) + 70));
                    gm_set_u16(R(10) + 68, R(29));
                    NV_R(29, gm_u16(R(10) + 74));
                    gm_set_u16(R(10) + 72, R(29));
                    NV_R(29, gm_u16(R(10) + 78));
                    gm_set_u16(R(10) + 76, R(29));
                    NV_R(29, gm_u16(R(10) + 82));
                    gm_set_u16(R(10) + 80, R(29));
                    NV_R(29, gm_u16(R(10) + 86));
                    gm_set_u16(R(10) + 84, R(29));
                    NV_R(29, gm_u16(R(10) + 90));
                    gm_set_u16(R(10) + 88, R(29));
                    NV_R(29, gm_u16(R(10) + 94));
                    gm_set_u16(R(10) + 92, R(29));
                    NV_R(29, gm_u16(R(10) + 98));
                    gm_set_u16(R(10) + 96, R(29));
                    NV_R(29, gm_u32(R(10) + 4));
                    NV_R(29, R(29) & 0x7FFFFFFFu);
                    gm_set_u32(R(10) + 4, R(29));
                }
                NV_R(29, gm_u32(R(10) + 4));
                NV_R(29, R(29) & 0x40000000u);
                CR0(ctx, R(29));
                if (!CR_BIT(ctx, 2)) {
                    R(8) = gm_u32(MIX_SOUND_MODE);
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (CR_BIT(ctx, 2)) {
                        NV_R(29, gm_u32(R(10) + 20));
                        R(8) = gm_u32(R(10) + 32);
                        R(8) = R(29) + R(8);
                        cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                        if (CR_BIT(ctx, 1)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                            if (CR_BIT(ctx, 0)) {
                                R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                R(8) = R(4) + R(8);
                                R(8) = gm_u16(R(8) + 1808);
                            } else {
                                R(8) = R(5) - 156;
                            }
                        } else {
                            R(8) = 0;
                        }
                        gm_set_u16(R(10) + 54, R(8));
                        NV_R(29, gm_u32(R(10) + 20));
                        R(8) = gm_u32(R(10) + 32);
                        R(8) = R(29) + R(8);
                        cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                        if (CR_BIT(ctx, 1)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                            if (CR_BIT(ctx, 0)) {
                                R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                R(8) = R(4) + R(8);
                                R(8) = gm_u16(R(8) + 1808);
                            } else {
                                R(8) = R(5) - 156;
                            }
                        } else {
                            R(8) = 0;
                        }
                        gm_set_u16(R(10) + 58, R(8));
                        NV_R(29, gm_u32(R(10) + 20));
                        R(8) = gm_u32(R(10) + 36);
                        R(8) = R(29) + R(8);
                        R(8) = R(8) - 30;
                        cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                        if (CR_BIT(ctx, 1)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                            if (CR_BIT(ctx, 0)) {
                                R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                R(8) = R(4) + R(8);
                                R(8) = gm_u16(R(8) + 1808);
                            } else {
                                R(8) = R(5) - 156;
                            }
                        } else {
                            R(8) = 0;
                        }
                        gm_set_u16(R(10) + 62, R(8));
                        NV_R(30, gm_u32(R(10) + 32));
                        R(8) = gm_u32(R(10) + 20);
                        NV_R(29, gm_u32(R(10) + 12));
                        R(8) = R(30) + R(8);
                        R(8) = R(29) + R(8);
                        cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                        if (CR_BIT(ctx, 1)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                            if (CR_BIT(ctx, 0)) {
                                R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                R(8) = R(4) + R(8);
                                R(8) = gm_u16(R(8) + 1808);
                            } else {
                                R(8) = R(5) - 156;
                            }
                        } else {
                            R(8) = 0;
                        }
                        gm_set_u16(R(10) + 66, R(8));
                        NV_R(30, gm_u32(R(10) + 32));
                        R(8) = gm_u32(R(10) + 20);
                        NV_R(29, gm_u32(R(10) + 12));
                        R(8) = R(30) + R(8);
                        R(8) = R(29) + R(8);
                        cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                        if (CR_BIT(ctx, 1)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                            if (CR_BIT(ctx, 0)) {
                                R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                R(8) = R(4) + R(8);
                                R(8) = gm_u16(R(8) + 1808);
                            } else {
                                R(8) = R(5) - 156;
                            }
                        } else {
                            R(8) = 0;
                        }
                        gm_set_u16(R(10) + 70, R(8));
                        NV_R(30, gm_u32(R(10) + 20));
                        R(8) = gm_u32(R(10) + 12);
                        NV_R(29, gm_u32(R(10) + 36));
                        R(8) = R(30) + R(8);
                        R(8) = R(8) + R(29);
                        R(8) = R(8) - 30;
                        cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                        if (CR_BIT(ctx, 1)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                            if (CR_BIT(ctx, 0)) {
                                R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                R(8) = R(4) + R(8);
                                R(8) = gm_u16(R(8) + 1808);
                            } else {
                                R(8) = R(5) - 156;
                            }
                        } else {
                            R(8) = 0;
                        }
                        gm_set_u16(R(10) + 74, R(8));
                        gm_set_u16(R(10) + 78, R(0));
                        gm_set_u16(R(10) + 82, R(0));
                        gm_set_u16(R(10) + 86, R(0));
                        gm_set_u16(R(10) + 90, R(0));
                        gm_set_u16(R(10) + 94, R(0));
                        gm_set_u16(R(10) + 98, R(0));
                    } else {
                        cr_cmp_u(ctx, 0, R(8), 0x1u);
                        if (CR_BIT(ctx, 2)) {
                            NV_R(30, gm_u32(R(10) + 32));
                            R(8) = gm_u32(R(10) + 20);
                            NV_R(29, gm_u32(R(10) + 24));
                            R(8) = R(30) + R(8);
                            R(8) = R(29) + R(8);
                            cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                            if (CR_BIT(ctx, 1)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                if (CR_BIT(ctx, 0)) {
                                    R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                    R(8) = R(4) + R(8);
                                    R(8) = gm_u16(R(8) + 1808);
                                } else {
                                    R(8) = R(5) - 156;
                                }
                            } else {
                                R(8) = 0;
                            }
                            gm_set_u16(R(10) + 54, R(8));
                            NV_R(30, gm_u32(R(10) + 32));
                            R(8) = gm_u32(R(10) + 20);
                            NV_R(29, gm_u32(R(10) + 28));
                            R(8) = R(30) + R(8);
                            R(8) = R(29) + R(8);
                            cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                            if (CR_BIT(ctx, 1)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                if (CR_BIT(ctx, 0)) {
                                    R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                    R(8) = R(4) + R(8);
                                    R(8) = gm_u16(R(8) + 1808);
                                } else {
                                    R(8) = R(5) - 156;
                                }
                            } else {
                                R(8) = 0;
                            }
                            gm_set_u16(R(10) + 58, R(8));
                            NV_R(29, gm_u32(R(10) + 20));
                            R(8) = gm_u32(R(10) + 36);
                            R(8) = R(29) + R(8);
                            R(8) = R(8) - 30;
                            cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                            if (CR_BIT(ctx, 1)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                if (CR_BIT(ctx, 0)) {
                                    R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                    R(8) = R(4) + R(8);
                                    R(8) = gm_u16(R(8) + 1808);
                                } else {
                                    R(8) = R(5) - 156;
                                }
                            } else {
                                R(8) = 0;
                            }
                            gm_set_u16(R(10) + 62, R(8));
                            NV_R(31, gm_u32(R(10) + 32));
                            NV_R(29, gm_u32(R(10) + 24));
                            NV_R(30, gm_u32(R(10) + 20));
                            R(8) = gm_u32(R(10) + 12);
                            NV_R(29, R(31) + R(29));
                            R(8) = R(30) + R(8);
                            R(8) = R(29) + R(8);
                            cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                            if (CR_BIT(ctx, 1)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                if (CR_BIT(ctx, 0)) {
                                    R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                    R(8) = R(4) + R(8);
                                    R(8) = gm_u16(R(8) + 1808);
                                } else {
                                    R(8) = R(5) - 156;
                                }
                            } else {
                                R(8) = 0;
                            }
                            gm_set_u16(R(10) + 66, R(8));
                            NV_R(31, gm_u32(R(10) + 32));
                            NV_R(29, gm_u32(R(10) + 28));
                            NV_R(30, gm_u32(R(10) + 20));
                            R(8) = gm_u32(R(10) + 12);
                            NV_R(29, R(31) + R(29));
                            R(8) = R(30) + R(8);
                            R(8) = R(29) + R(8);
                            cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                            if (CR_BIT(ctx, 1)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                if (CR_BIT(ctx, 0)) {
                                    R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                    R(8) = R(4) + R(8);
                                    R(8) = gm_u16(R(8) + 1808);
                                } else {
                                    R(8) = R(5) - 156;
                                }
                            } else {
                                R(8) = 0;
                            }
                            gm_set_u16(R(10) + 70, R(8));
                            NV_R(30, gm_u32(R(10) + 20));
                            R(8) = gm_u32(R(10) + 12);
                            NV_R(29, gm_u32(R(10) + 36));
                            R(8) = R(30) + R(8);
                            R(8) = R(8) + R(29);
                            R(8) = R(8) - 30;
                            cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                            if (CR_BIT(ctx, 1)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                if (CR_BIT(ctx, 0)) {
                                    R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                    R(8) = R(4) + R(8);
                                    R(8) = gm_u16(R(8) + 1808);
                                } else {
                                    R(8) = R(5) - 156;
                                }
                            } else {
                                R(8) = 0;
                            }
                            gm_set_u16(R(10) + 74, R(8));
                            gm_set_u16(R(10) + 78, R(0));
                            gm_set_u16(R(10) + 82, R(0));
                            gm_set_u16(R(10) + 86, R(0));
                            gm_set_u16(R(10) + 90, R(0));
                            gm_set_u16(R(10) + 94, R(0));
                            gm_set_u16(R(10) + 98, R(0));
                        } else {
                            cr_cmp_u(ctx, 0, R(8), 0x2u);
                            if (CR_BIT(ctx, 2)) {
                                NV_R(30, gm_u32(R(10) + 32));
                                R(8) = gm_u32(R(10) + 20);
                                NV_R(29, gm_u32(R(10) + 24));
                                R(8) = R(30) + R(8);
                                R(8) = R(29) + R(8);
                                cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                                if (CR_BIT(ctx, 1)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                        R(8) = R(4) + R(8);
                                        R(8) = gm_u16(R(8) + 1808);
                                    } else {
                                        R(8) = R(5) - 156;
                                    }
                                } else {
                                    R(8) = 0;
                                }
                                gm_set_u16(R(10) + 54, R(8));
                                NV_R(30, gm_u32(R(10) + 32));
                                R(8) = gm_u32(R(10) + 20);
                                NV_R(29, gm_u32(R(10) + 28));
                                R(8) = R(30) + R(8);
                                R(8) = R(29) + R(8);
                                cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                                if (CR_BIT(ctx, 1)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                        R(8) = R(4) + R(8);
                                        R(8) = gm_u16(R(8) + 1808);
                                    } else {
                                        R(8) = R(5) - 156;
                                    }
                                } else {
                                    R(8) = 0;
                                }
                                gm_set_u16(R(10) + 58, R(8));
                                NV_R(30, gm_u32(R(10) + 36));
                                R(8) = gm_u32(R(10) + 20);
                                NV_R(29, gm_u32(R(10) + 40));
                                R(8) = R(30) + R(8);
                                R(8) = R(29) + R(8);
                                cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                                if (CR_BIT(ctx, 1)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                        R(8) = R(4) + R(8);
                                        R(8) = gm_u16(R(8) + 1808);
                                    } else {
                                        R(8) = R(5) - 156;
                                    }
                                } else {
                                    R(8) = 0;
                                }
                                gm_set_u16(R(10) + 62, R(8));
                                NV_R(30, gm_u32(R(10) + 36));
                                R(8) = gm_u32(R(10) + 20);
                                NV_R(29, gm_u32(R(10) + 44));
                                R(8) = R(30) + R(8);
                                R(8) = R(29) + R(8);
                                cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                                if (CR_BIT(ctx, 1)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                        R(8) = R(4) + R(8);
                                        R(8) = gm_u16(R(8) + 1808);
                                    } else {
                                        R(8) = R(5) - 156;
                                    }
                                } else {
                                    R(8) = 0;
                                }
                                gm_set_u16(R(10) + 90, R(8));
                                NV_R(31, gm_u32(R(10) + 32));
                                NV_R(29, gm_u32(R(10) + 24));
                                NV_R(30, gm_u32(R(10) + 20));
                                R(8) = gm_u32(R(10) + 12);
                                NV_R(29, R(31) + R(29));
                                R(8) = R(30) + R(8);
                                R(8) = R(29) + R(8);
                                cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                                if (CR_BIT(ctx, 1)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                        R(8) = R(4) + R(8);
                                        R(8) = gm_u16(R(8) + 1808);
                                    } else {
                                        R(8) = R(5) - 156;
                                    }
                                } else {
                                    R(8) = 0;
                                }
                                gm_set_u16(R(10) + 66, R(8));
                                NV_R(31, gm_u32(R(10) + 32));
                                NV_R(29, gm_u32(R(10) + 28));
                                NV_R(30, gm_u32(R(10) + 20));
                                R(8) = gm_u32(R(10) + 12);
                                NV_R(29, R(31) + R(29));
                                R(8) = R(30) + R(8);
                                R(8) = R(29) + R(8);
                                cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                                if (CR_BIT(ctx, 1)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                        R(8) = R(4) + R(8);
                                        R(8) = gm_u16(R(8) + 1808);
                                    } else {
                                        R(8) = R(5) - 156;
                                    }
                                } else {
                                    R(8) = 0;
                                }
                                gm_set_u16(R(10) + 70, R(8));
                                NV_R(31, gm_u32(R(10) + 36));
                                NV_R(29, gm_u32(R(10) + 40));
                                NV_R(30, gm_u32(R(10) + 20));
                                R(8) = gm_u32(R(10) + 12);
                                NV_R(29, R(31) + R(29));
                                R(8) = R(30) + R(8);
                                R(8) = R(29) + R(8);
                                cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                                if (CR_BIT(ctx, 1)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                        R(8) = R(4) + R(8);
                                        R(8) = gm_u16(R(8) + 1808);
                                    } else {
                                        R(8) = R(5) - 156;
                                    }
                                } else {
                                    R(8) = 0;
                                }
                                gm_set_u16(R(10) + 74, R(8));
                                NV_R(29, gm_u32(R(10) + 36));
                                NV_R(30, gm_u32(R(10) + 44));
                                NV_R(31, gm_u32(R(10) + 20));
                                R(8) = gm_u32(R(10) + 12);
                                NV_R(30, R(29) + R(30));
                                R(8) = R(31) + R(8);
                                R(8) = R(30) + R(8);
                                cr_cmp_s(ctx, 0, (int32_t)R(8), -904);
                                if (CR_BIT(ctx, 1)) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(8), 60);
                                    if (CR_BIT(ctx, 0)) {
                                        R(8) = rotl32(R(8), 1) & 0xFFFFFFFEu;
                                        R(8) = R(4) + R(8);
                                        R(8) = gm_u16(R(8) + 1808);
                                    } else {
                                        R(8) = R(5) - 156;
                                    }
                                } else {
                                    R(8) = 0;
                                }
                                gm_set_u16(R(10) + 94, R(8));
                                R(12) = R(12) | 0x80000000u;
                                gm_set_u16(R(10) + 78, R(0));
                                gm_set_u16(R(10) + 82, R(0));
                                gm_set_u16(R(10) + 86, R(0));
                                gm_set_u16(R(10) + 98, R(0));
                            }
                        }
                    }
                    NV_R(30, gm_u32(R(10) + 4));
                    R(8) = 1;
                    NV_R(30, R(30) & 0xBFFFFFFFu);
                    NV_R(30, R(30) | 0x80000000u);
                    gm_set_u32(R(10) + 4, R(30));
                }
                cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(9) = gm_u16(R(10) + 48);
                    NV_R(30, R(3) - 21845);
                    gm_set_u16(R(11) + 146, R(9));
                    NV_R(31, gm_u16(R(10) + 48));
                    R(9) = gm_u16(R(10) + 50);
                    R(9) = R(9) - R(31);
                    R(9) = ((int64_t)(int32_t)R(30) * (int32_t)R(9)) >> 32;
                    { int32_t v_ = (int32_t)R(9); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(9) = (uint32_t)(v_ >> 4); }
                    NV_R(31, rotl32(R(9), 1) & 0x1u);
                    R(9) = R(9) + R(31);
                    gm_set_u16(R(11) + 148, R(9));
                    R(9) = gm_u32(R(11) + 28);
                    R(9) = R(9) | 0x100u;
                    gm_set_u32(R(11) + 28, R(9));
                }
                cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(8) = gm_u16(R(10) + 52);
                    gm_set_u16(R(11) + 60, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x1u;
                    R(9) = gm_u16(R(10) + 52);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 54);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 62, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x4u;
                    R(8) = gm_u16(R(10) + 56);
                    gm_set_u16(R(11) + 64, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x2u;
                    R(9) = gm_u16(R(10) + 56);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 58);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 66, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x4u;
                    R(8) = gm_u16(R(10) + 64);
                    gm_set_u16(R(11) + 68, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x10000u;
                    R(9) = gm_u16(R(10) + 64);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 66);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 70, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x40000u;
                    R(8) = gm_u16(R(10) + 68);
                    gm_set_u16(R(11) + 72, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x20000u;
                    R(9) = gm_u16(R(10) + 68);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 70);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 74, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x40000u;
                    R(8) = gm_u16(R(10) + 76);
                    gm_set_u16(R(11) + 76, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x200000u;
                    R(9) = gm_u16(R(10) + 76);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 78);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 78, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x800000u;
                    R(8) = gm_u16(R(10) + 80);
                    gm_set_u16(R(11) + 80, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x400000u;
                    R(9) = gm_u16(R(10) + 80);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 82);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 82, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x800000u;
                    R(8) = gm_u16(R(10) + 88);
                    gm_set_u16(R(11) + 84, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x4000000u;
                    R(9) = gm_u16(R(10) + 88);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 90);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 86, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x10000000u;
                    R(8) = gm_u16(R(10) + 92);
                    gm_set_u16(R(11) + 88, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x8000000u;
                    R(9) = gm_u16(R(10) + 92);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 94);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 90, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x10000000u;
                    R(8) = gm_u16(R(10) + 60);
                    gm_set_u16(R(11) + 92, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x8u;
                    R(9) = gm_u16(R(10) + 60);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 62);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 94, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x10u;
                    R(8) = gm_u16(R(10) + 72);
                    gm_set_u16(R(11) + 96, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x80000u;
                    R(9) = gm_u16(R(10) + 72);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 74);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 98, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x100000u;
                    R(8) = gm_u16(R(10) + 84);
                    gm_set_u16(R(11) + 100, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x1000000u;
                    R(9) = gm_u16(R(10) + 84);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 86);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 102, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x2000000u;
                    R(8) = gm_u16(R(10) + 96);
                    gm_set_u16(R(11) + 104, R(8));
                    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x20000000u;
                    R(9) = gm_u16(R(10) + 96);
                    NV_R(31, R(3) - 21845);
                    R(8) = gm_u16(R(10) + 98);
                    R(8) = R(8) - R(9);
                    R(8) = ((int64_t)(int32_t)R(31) * (int32_t)R(8)) >> 32;
                    { int32_t v_ = (int32_t)R(8); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(8) = (uint32_t)(v_ >> 4); }
                    R(9) = rotl32(R(8), 1) & 0x1u;
                    R(8) = R(8) + R(9);
                    gm_set_u16(R(11) + 106, R(8));
                    R(8) = R(8) & 0xFFFFu;
                    CR0(ctx, R(8));
                    if (!CR_BIT(ctx, 2)) R(12) = R(12) | 0x40000000u;
                    gm_set_u32(R(11) + 52, R(12));
                    R(8) = gm_u32(R(11) + 28);
                    R(8) = R(8) | 0x12u;
                    gm_set_u32(R(11) + 28, R(8));
                }
            }
            R(7) = R(7) + 100;
            ctx->ctr--;
            if (ctx->ctr == 0) return;
            GM_LOOP();
        }
    }
}


/* ================================================================== SYN: the synthesizer */

/* 0x80192820 fn_80192820 (by use) - a synthesizer voice for an AX voice: the first free one, or -1
   called by: syn_note_on */
static void syn_voice_map_add(GM_CTX) {
    R(0) = 16;
    R(4) = SYN_VOICE_TO_AX;
    R(6) = 0;
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u8(R(4) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) break;
        R(4) = R(4) + 1;
        R(6) = R(6) + 1;
        ctx->ctr--;
        if (ctx->ctr == 0) {
            R(3) = 0xFFFFFFFFu;
            return;
        }
        GM_LOOP();
    }
    R(5) = SYN_VOICE_TO_AX;
    R(4) = SYN_AX_TO_VOICE;
    gm_set_u8(R(5) + R(6), R(3));
    gm_set_u8(R(4) + R(3), R(6));
    R(3) = R(6);
}

/* 0x80192880 fn_80192880 (by use) - the synthesizer voice of an AX voice
   called by: syn_voice_dropped */
static void syn_voice_map_get(GM_CTX) {
    R(4) = SYN_AX_TO_VOICE;
    R(3) = gm_u8(R(4) + R(3));
    R(3) = (uint32_t)(int8_t)R(3);
}

/* 0x801928A0 fn_801928A0 (by use) - ends a pair, by the synthesizer's voice
   called by: syn_note_on, syn_voice_dropped */
static void syn_voice_map_remove_syn(GM_CTX) {
    R(5) = SYN_VOICE_TO_AX;
    R(0) = 0xFFFFFFFFu;
    R(6) = gm_u8(R(5) + R(3));
    R(4) = SYN_AX_TO_VOICE;
    R(6) = (uint32_t)(int8_t)R(6);
    gm_set_u8(R(5) + R(3), R(0));
    gm_set_u8(R(4) + R(6), R(0));
}

/* 0x801928D0 fn_801928D0 (by use) - ends a pair, by the AX voice
   called by: syn_quit_synth, syn_service_voice */
static void syn_voice_map_remove_ax(GM_CTX) {
    R(5) = SYN_AX_TO_VOICE;
    R(6) = gm_u8(R(5) + R(3));
    R(6) = (uint32_t)(int8_t)R(6);
    CR0(ctx, R(6));
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0xFFFFFFFFu;
        R(4) = SYN_VOICE_TO_AX;
        gm_set_u8(R(5) + R(3), R(0));
        gm_set_u8(R(4) + R(6), R(0));
    }
}

/* 0x80192900 fn_80192900 (by use) - takes a synthesizer out of the list
   called by: syn_quit_synth */
static void syn_unlink(GM_CTX) {
    I2_FN(0x80192900u);
    NV_R(31, R(3));
    BL(0x80192918u, OSDisableInterrupts_801B1140);
    R(4) = 0x80380000u;
    R(5) = 0;
    R(6) = gm_u32(SYN_LIST);
    R(4) = 0;
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        cr_cmp_u(ctx, 0, R(6), R(31));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = R(6);
                R(5) = R(6);
            } else {
                gm_set_u32(R(4) + 0, R(6));
                R(4) = R(6);
            }
        }
        R(6) = gm_u32(R(6) + 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(4) + 0, R(0));
    }
    R(4) = 0x80380000u;
    gm_set_u32(SYN_LIST, R(5));
    BL(0x8019297Cu, hle_OSRestoreInterrupts);
}

/* 0x80192990 fn_80192990 (by use) - SYNInit
   called by: fn_801748E0 */
static void syn_init(GM_CTX) {
    I2_FN(0x80192990u);
    NV_R(31, SYN_LIST);
    BL(0x801929ACu, fn_801A00B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(SYN_READY);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = SYN_VOICES_4;
            gm_set_u32(SYN_VOICES, R(3));
            R(4) = 0;
            R(0) = 1;
            gm_set_u32(R(3) + 8, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 84, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 160, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 236, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 312, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 388, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 464, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 540, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 616, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 692, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 768, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 844, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 920, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 996, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 1072, R(4));
            R(3) = gm_u32(SYN_VOICES);
            gm_set_u32(R(3) + 1148, R(4));
            gm_set_u32(SYN_LIST, R(4));
            gm_set_u32(SYN_READY, R(0));
        }
    }
}

/* 0x80192A70 fn_80192A70 (by use) - SYNRunAudioFrame: the 16 voices, then every synthesizer's MIDI input
   called by: fn_80174560 */
static void syn_run_audio_frame(GM_CTX) {
    I2_FN(0x80192A70u);
    R(3) = 0x80380000u;
    R(0) = gm_u32(SYN_READY);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0);
        for (;;) {
            R(3) = R(31);
            BL(0x80192A9Cu, hle_fn_80193F00);
            NV_R(31, R(31) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 16);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = 0x80380000u;
        NV_R(31, gm_u32(SYN_LIST));
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (CR_BIT(ctx, 2)) return;
            GM_LOOP();
            R(3) = R(31);
            BL(0x80192ABCu, hle_fn_801931B0);
            NV_R(31, gm_u32(R(31) + 0));
        }
    }
}

/* 0x80192AE0 fn_80192AE0 (by use) - SYNInitSynth(synth, wave table, samples ...)
   called by: seq_add_sequence */
static void syn_init_synth(GM_CTX) {
    I2_FN(0x80192AE0u);
    R(7) = R(5) + 0x80000000u;
    R(5) = rotl32(R(7), 31) & 0x7FFFFFFFu;
    NV_R(31, R(3));
    NV_R(30, 0);
    R(0) = gm_u32(R(4) + 0);
    R(0) = R(4) + R(0);
    gm_set_u32(R(3) + 4, R(0));
    R(0) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    R(6) = gm_u32(R(4) + 4);
    R(6) = R(4) + R(6);
    gm_set_u32(R(3) + 8, R(6));
    R(6) = gm_u32(R(4) + 8);
    R(6) = R(4) + R(6);
    gm_set_u32(R(3) + 12, R(6));
    R(6) = gm_u32(R(4) + 12);
    R(6) = R(4) + R(6);
    gm_set_u32(R(3) + 16, R(6));
    R(6) = gm_u32(R(4) + 16);
    R(6) = R(4) + R(6);
    gm_set_u32(R(3) + 20, R(6));
    R(6) = gm_u32(R(4) + 20);
    R(4) = R(4) + R(6);
    gm_set_u32(R(3) + 24, R(4));
    gm_set_u32(R(3) + 28, R(5));
    gm_set_u32(R(3) + 32, R(7));
    gm_set_u32(R(3) + 36, R(0));
    gm_set_u32(R(3) + 104, R(30));
    BL(0x80192B64u, hle_fn_80192D80);
    R(0) = R(31) + 252;
    gm_set_u32(R(31) + 1020, R(0));
    R(3) = R(31);
    R(5) = 0;
    gm_set_u32(R(31) + 1024, R(30));
    R(0) = 4;
    gm_set_u32(R(31) + 1028, R(30));
    for (;;) {
        R(4) = R(3);
        ctx->ctr = R(0);
        for (;;) {
            gm_set_u32(R(4) + 1032, R(30));
            gm_set_u32(R(4) + 1036, R(30));
            gm_set_u32(R(4) + 1040, R(30));
            gm_set_u32(R(4) + 1044, R(30));
            gm_set_u32(R(4) + 1048, R(30));
            gm_set_u32(R(4) + 1052, R(30));
            gm_set_u32(R(4) + 1056, R(30));
            gm_set_u32(R(4) + 1060, R(30));
            gm_set_u32(R(4) + 1064, R(30));
            gm_set_u32(R(4) + 1068, R(30));
            gm_set_u32(R(4) + 1072, R(30));
            gm_set_u32(R(4) + 1076, R(30));
            gm_set_u32(R(4) + 1080, R(30));
            gm_set_u32(R(4) + 1084, R(30));
            gm_set_u32(R(4) + 1088, R(30));
            gm_set_u32(R(4) + 1092, R(30));
            gm_set_u32(R(4) + 1096, R(30));
            gm_set_u32(R(4) + 1100, R(30));
            gm_set_u32(R(4) + 1104, R(30));
            gm_set_u32(R(4) + 1108, R(30));
            gm_set_u32(R(4) + 1112, R(30));
            gm_set_u32(R(4) + 1116, R(30));
            gm_set_u32(R(4) + 1120, R(30));
            gm_set_u32(R(4) + 1124, R(30));
            gm_set_u32(R(4) + 1128, R(30));
            gm_set_u32(R(4) + 1132, R(30));
            gm_set_u32(R(4) + 1136, R(30));
            gm_set_u32(R(4) + 1140, R(30));
            gm_set_u32(R(4) + 1144, R(30));
            gm_set_u32(R(4) + 1148, R(30));
            gm_set_u32(R(4) + 1152, R(30));
            gm_set_u32(R(4) + 1156, R(30));
            R(4) = R(4) + 128;
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
        R(5) = R(5) + 1;
        R(3) = R(3) + 512;
        cr_cmp_u(ctx, 0, R(5), 0x10u);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    BL(0x80192C24u, OSDisableInterrupts_801B1140);
    R(4) = 0x80380000u;
    R(0) = gm_u32(SYN_LIST);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(31) + 0, R(0));
    } else {
        gm_set_u32(R(31) + 0, R(0));
    }
    R(4) = 0x80380000u;
    gm_set_u32(SYN_LIST, R(31));
    BL(0x80192C50u, hle_OSRestoreInterrupts);
}

/* 0x80192C70 fn_80192C70 (by use) - SYNQuitSynth: frees its voices
   called by: seq_remove_sequence */
static void syn_quit_synth(GM_CTX) {
    I2_FN(0x80192C70u);
    NV_R(25, R(3));
    BL(0x80192C8Cu, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(25) + 1028);
    NV_R(27, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(28, 0);
        NV_R(29, 0);
        NV_R(31, 0);
        NV_R(30, 0x80380000u);
        for (;;) {
            R(0) = gm_u32(SYN_VOICES);
            NV_R(26, R(0) + R(29));
            R(0) = gm_u32(R(26) + 8);
            cr_cmp_u(ctx, 0, R(0), R(25));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(26) + 4);
                BL(0x80192CC8u, hle_fn_80191BB0);
                R(3) = gm_u32(R(26) + 4);
                R(3) = gm_u32(R(3) + 24);
                BL(0x80192CD4u, hle_fn_801928D0);
                R(3) = gm_u32(R(26) + 4);
                BL(0x80192CDCu, fn_801A0300);
                gm_set_u32(R(26) + 8, R(31));
            }
            NV_R(28, R(28) + 1);
            NV_R(29, R(29) + 76);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 16);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(3) = R(25);
    BL(0x80192CF8u, hle_fn_80192900);
    R(3) = R(27);
    BL(0x80192D00u, hle_OSRestoreInterrupts);
    R(11) = R(1) + 48;
}

/* 0x80192D20 fn_80192D20 (by use) - SYNMidiInput: three bytes to the input buffer
   called by: seq_track_event, seq_set_state */
static void syn_midi_input(GM_CTX) {
    R(5) = gm_u32(R(3) + 1020);
    R(0) = gm_u8(R(4) + 0);
    gm_set_u8(R(5) + 0, R(0));
    R(5) = gm_u32(R(3) + 1020);
    R(5) = R(5) + 1;
    gm_set_u32(R(3) + 1020, R(5));
    R(0) = gm_u8(R(4) + 1);
    gm_set_u8(R(5) + 0, R(0));
    R(5) = gm_u32(R(3) + 1020);
    R(5) = R(5) + 1;
    gm_set_u32(R(3) + 1020, R(5));
    R(0) = gm_u8(R(4) + 2);
    gm_set_u8(R(5) + 0, R(0));
    R(5) = gm_u32(R(3) + 1020);
    R(4) = gm_u32(R(3) + 1024);
    R(0) = R(5) + 1;
    gm_set_u32(R(3) + 1020, R(0));
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1024, R(0));
}

/* 0x80192D70 fn_80192D70 (by use) - SYNSetMasterVolume
   called by: seq_set_volume */
static void syn_set_master_volume(GM_CTX) {
    R(0) = rotl32(R(4), 16) & 0xFFFF0000u;
    gm_set_u32(R(3) + 104, R(0));
}

/* 0x80192D80 fn_80192D80 (by use) - the 16 channels' program, volume, pan and aux level to their defaults
   called by: syn_init_synth */
static void syn_reset_controllers(GM_CTX) {
    R(5) = 0x80330000u;
    R(0) = 2;
    R(4) = SYN_ATTENUATIONS;
    R(7) = gm_u32(SYN_ATTENUATIONS);
    R(6) = gm_u32(R(4) + 400);
    R(9) = 0;
    R(4) = 64;
    ctx->ctr = R(0);
    for (;;) {
        R(5) = rotl32(R(9), 2) & 0x3FCu;
        R(0) = R(9) & 0xFFu;
        R(8) = R(3) + R(5);
        R(5) = gm_u32(R(3) + 8);
        gm_set_u32(R(8) + 40, R(5));
        R(5) = R(3) + R(0);
        R(9) = R(9) + 8;
        gm_set_u32(R(8) + 108, R(6));
        gm_set_u8(R(5) + 236, R(4));
        gm_set_u32(R(8) + 172, R(7));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(8) + 44, R(0));
        gm_set_u32(R(8) + 112, R(6));
        gm_set_u8(R(5) + 237, R(4));
        gm_set_u32(R(8) + 176, R(7));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(8) + 48, R(0));
        gm_set_u32(R(8) + 116, R(6));
        gm_set_u8(R(5) + 238, R(4));
        gm_set_u32(R(8) + 180, R(7));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(8) + 52, R(0));
        gm_set_u32(R(8) + 120, R(6));
        gm_set_u8(R(5) + 239, R(4));
        gm_set_u32(R(8) + 184, R(7));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(8) + 56, R(0));
        gm_set_u32(R(8) + 124, R(6));
        gm_set_u8(R(5) + 240, R(4));
        gm_set_u32(R(8) + 188, R(7));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(8) + 60, R(0));
        gm_set_u32(R(8) + 128, R(6));
        gm_set_u8(R(5) + 241, R(4));
        gm_set_u32(R(8) + 192, R(7));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(8) + 64, R(0));
        gm_set_u32(R(8) + 132, R(6));
        gm_set_u8(R(5) + 242, R(4));
        gm_set_u32(R(8) + 196, R(7));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(8) + 68, R(0));
        gm_set_u32(R(8) + 136, R(6));
        gm_set_u8(R(5) + 243, R(4));
        gm_set_u32(R(8) + 200, R(7));
        ctx->ctr--;
        if (ctx->ctr == 0) return;
        GM_LOOP();
    }
}

/* 0x80192E60 fn_80192E60 (by use) - a note on (off at velocity 0): an AX voice, the region, the envelope, the pitch, the sample and the mixer
   called by: syn_midi_message */
static void syn_note_on(GM_CTX) {
    I2_FN(0x80192E60u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    NV_R(23, R(3));
    NV_R(24, R(4));
    NV_R(25, R(5));
    NV_R(26, R(6));
    if (CR_BIT(ctx, 2)) {
        R(4) = rotl32(R(4), 9) & 0x1FE00u;
        R(0) = rotl32(R(5), 2) & 0x3FCu;
        R(3) = R(3) + R(4);
        NV_R(23, R(3) + R(0));
        R(3) = gm_u32(R(23) + 1032);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x8019306Cu, hle_fn_80193EF0);
            R(0) = 0;
            gm_set_u32(R(23) + 1032, R(0));
        }
    } else {
        R(0) = rotl32(R(4), 9) & 0x1FE00u;
        NV_R(31, rotl32(R(5), 2) & 0x3FCu);
        R(3) = R(3) + R(0);
        NV_R(30, R(3) + 1032);
        R(3) = gm_u32(R(30) + R(31));
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80192EACu, hle_fn_80193EF0);
            R(0) = 0;
            gm_set_u32(R(30) + R(31), R(0));
        }
        R(5) = R(23);
        R(4) = FN_80193E40;
        R(3) = 31;
        BL(0x80192EC8u, fn_801A0380);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 24);
            BL(0x80192EDCu, hle_fn_80192820);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(28, R(3));
            if (CR_BIT(ctx, 0)) {
                R(3) = R(29);
                BL(0x80193048u, fn_801A0300);
            } else {
                R(5) = 0x80380000u;
                R(0) = rotl32(R(24), 2) & 0x3FCu;
                R(4) = (int32_t)R(3) * 76;
                R(5) = gm_u32(SYN_VOICES);
                R(3) = R(23) + R(0);
                R(0) = rotl32(R(25), 1) & 0x1FEu;
                NV_R(27, R(5) + R(4));
                gm_set_u32(R(27) + 4, R(29));
                gm_set_u32(R(27) + 8, R(23));
                gm_set_u8(R(27) + 12, R(24));
                gm_set_u8(R(27) + 13, R(25));
                gm_set_u8(R(27) + 14, R(26));
                R(3) = gm_u32(R(3) + 40);
                R(0) = gm_u16(R(3) + R(0));
                cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = (int32_t)R(0) * 24;
                    R(3) = gm_u32(R(23) + 12);
                    R(5) = 1;
                    R(4) = R(3) + R(0);
                    gm_set_u32(R(27) + 16, R(4));
                    R(0) = gm_u32(R(4) + 16);
                    R(3) = gm_u32(R(23) + 16);
                    R(0) = (int32_t)R(0) * 80;
                    R(0) = R(3) + R(0);
                    gm_set_u32(R(27) + 20, R(0));
                    R(0) = gm_u32(R(4) + 20);
                    R(3) = gm_u32(R(23) + 20);
                    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
                    R(3) = R(3) + R(0);
                    gm_set_u32(R(27) + 24, R(3));
                    R(0) = gm_u16(R(3) + 12);
                    R(3) = gm_u32(R(23) + 24);
                    R(0) = (int32_t)R(0) * 46;
                    R(0) = R(3) + R(0);
                    gm_set_u32(R(27) + 28, R(0));
                } else {
                    R(5) = 0;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    gm_set_u32(R(27) + 8, R(0));
                    R(3) = R(29);
                    BL(0x8019302Cu, hle_fn_80191BB0);
                    R(3) = R(28);
                    BL(0x80193034u, hle_fn_801928A0);
                    R(3) = R(29);
                    BL(0x8019303Cu, fn_801A0300);
                } else {
                    gm_set_u32(R(30) + R(31), R(27));
                    R(3) = R(27);
                    R(4) = gm_u32(R(23) + 1028);
                    R(0) = R(4) + 1;
                    gm_set_u32(R(23) + 1028, R(0));
                    BL(0x80192FA0u, hle_fn_80193850);
                    R(3) = R(27);
                    BL(0x80192FA8u, hle_fn_80193600);
                    R(3) = R(27);
                    BL(0x80192FB0u, hle_fn_80193630);
                    R(3) = R(27);
                    BL(0x80192FB8u, hle_fn_80193220);
                    R(3) = R(27);
                    BL(0x80192FC0u, hle_fn_80193670);
                    NV_R(25, R(3));
                    R(3) = R(27);
                    BL(0x80192FCCu, hle_fn_80193650);
                    R(0) = rotl32(R(24), 2) & 0x3FCu;
                    R(4) = R(3);
                    R(6) = R(23) + R(0);
                    R(5) = R(23) + R(24);
                    R(0) = gm_u32(R(6) + 172);
                    R(3) = R(29);
                    R(6) = gm_u8(R(5) + 236);
                    R(7) = R(25);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFu) != 0; R(5) = (uint32_t)(v_ >> 16); }
                    BL(0x80192FF4u, hle_fn_80191260);
                    R(3) = R(27);
                    BL(0x80192FFCu, hle_fn_80193E00);
                    R(3) = R(27);
                    BL(0x80193004u, hle_fn_801938C0);
                    R(0) = 1;
                    gm_set_u16(R(29) + 56, R(0));
                    R(0) = gm_u32(R(29) + 28);
                    R(0) = R(0) | 0x4u;
                    gm_set_u32(R(29) + 28, R(0));
                }
            }
        }
    }
    R(11) = R(1) + 48;
}

/* 0x80193090 fn_80193090 (by use) - one MIDI message: note off and on, controllers 7 (volume), 10 (pan) and 91 (aux), program change
   called by: syn_run_input_buffer */
static void syn_midi_message(GM_CTX) {
    I2_FN(0x80193090u);
    R(0) = gm_u8(R(4) + 0);
    R(5) = gm_u8(R(4) + 1);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(6) = (uint32_t)(v_ >> 4); }
    R(7) = R(0) & 0xFu;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 8);
    if (CR_BIT(ctx, 2)) {
        R(4) = rotl32(R(7), 9) & 0x1FE00u;
        R(0) = rotl32(R(5), 2) & 0x3FCu;
        R(3) = R(3) + R(4);
        NV_R(31, R(3) + R(0));
        R(3) = gm_u32(R(31) + 1032);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x801930F8u, hle_fn_80193EF0);
            R(0) = 0;
            gm_set_u32(R(31) + 1032, R(0));
        }
    } else {
        R(0) = R(6) & 0xFFu;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
        if (CR_BIT(ctx, 2)) {
            R(6) = gm_u8(R(4) + 2);
            R(4) = R(7);
            BL(0x80193110u, hle_fn_80192E60);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(5), 7);
                R(6) = gm_u8(R(4) + 2);
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(7), 2) & 0x3FCu;
                    R(5) = rotl32(R(6), 2) & 0x3FCu;
                    R(4) = SYN_ATTENUATIONS;
                    R(3) = R(3) + R(0);
                    R(0) = gm_u32(R(4) + R(5));
                    gm_set_u32(R(3) + 108, R(0));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 10);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(3) + R(7);
                        gm_set_u8(R(3) + 236, R(6));
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 91);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = rotl32(R(7), 2) & 0x3FCu;
                            R(5) = rotl32(R(6), 2) & 0x3FCu;
                            R(4) = SYN_ATTENUATIONS;
                            R(3) = R(3) + R(0);
                            R(0) = gm_u32(R(4) + R(5));
                            gm_set_u32(R(3) + 172, R(0));
                        }
                    }
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(7), 2) & 0x3FCu;
                    R(6) = gm_u32(R(3) + 8);
                    R(4) = rotl32(R(5), 8) & 0xFF00u;
                    R(3) = R(3) + R(0);
                    R(0) = R(6) + R(4);
                    gm_set_u32(R(3) + 40, R(0));
                }
            }
        }
    }
}

/* 0x801931B0 fn_801931B0 (by use) - the messages in the input buffer
   called by: syn_run_audio_frame */
static void syn_run_input_buffer(GM_CTX) {
    I2_FN(0x801931B0u);
    NV_R(31, R(3) + 252);
    NV_R(30, R(3));
    for (;;) {
        R(0) = gm_u32(R(30) + 1024);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(30) + 252;
            gm_set_u32(R(30) + 1020, R(0));
            return;
        }
        GM_LOOP();
        R(3) = R(30);
        R(4) = R(31);
        BL(0x801931DCu, hle_fn_80193090);
        R(3) = gm_u32(R(30) + 1024);
        NV_R(31, R(31) + 3);
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 1024, R(0));
    }
}

/* 0x80193220 fn_80193220 (by use) - a voice's volume envelope from its articulation
   called by: syn_note_on */
static void syn_setup_envelope(GM_CTX) {
    I2_FN(0x80193220u);
    R(0) = 0x43300000u;
    NV_R(31, SYN_ENV_CONSTS);
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 20);
    gm_set_u32(R(1) + 8, R(0));
    R(4) = gm_u32(R(6) + 24);
    gm_set_u32(R(1) + 16, R(0));
    R(0) = R(4) + 0x80000000u;
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u8(R(3) + 14);
        R(3) = gm_u32(R(6) + 40);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) + 0x80000000u;
            cr_cmp_u(ctx, 0, R(0), 0x0u);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(0));
                R(4) = R(4) ^ 0x80000000u;
                { uint32_t ea_ = (uint32_t)(SYN_ENV_CONSTS_18); ctx->f[4].u = ld64(base, ea_); }
                R(0) = rotl32(R(5), 2) & 0x3FCu;
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                R(3) = SYN_KEY_FACTORS;
                gm_set_u32(R(1) + 20, R(4));
                FS(3, F(0) - F(4));
                LFS(2, R(3) + R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
                LFS(0, SYN_ENV_CONSTS_10);
                FS(4, F(1) - F(4));
                { uint32_t ea_ = (uint32_t)(SYN_ENV_CONSTS); ctx->f[1].u = ld64(base, ea_); }
                FS(2, F(3) * F(2));
                FS(2, F(4) + F(2));
                FS(2, F(2) / F(0));
                BL(0x80193340u, fn_802E861C);
                F(1) = frsp(F(1));
                LFS(0, SYN_ENV_CONSTS_C);
                FS(0, F(0) * F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                R(4) = gm_u32(R(1) + 28);
            } else {
                R(0) = R(4) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(0));
                { uint32_t ea_ = (uint32_t)(SYN_ENV_CONSTS_18); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                LFS(0, SYN_ENV_CONSTS_8);
                FS(2, F(1) - F(2));
                { uint32_t ea_ = (uint32_t)(SYN_ENV_CONSTS); ctx->f[1].u = ld64(base, ea_); }
                FS(2, F(2) / F(0));
                BL(0x801932D8u, fn_802E861C);
                F(1) = frsp(F(1));
                LFS(0, SYN_ENV_CONSTS_C);
                FS(0, F(0) * F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                R(4) = gm_u32(R(1) + 28);
            }
        } else {
            R(4) = 0;
        }
        R(3) = 0x55550000u;
        R(0) = R(3) + 21846;
        R(3) = ((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32;
        R(0) = rotl32(R(3), 1) & 0x1u;
        R(3) = R(3) + R(0);
        CR0(ctx, R(3));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0;
            R(3) = 0x640000u;
            R(0) = 0xFC400000u;
            gm_set_u32(R(30) + 56, R(4));
            gm_set_u32(R(30) + 60, R(3));
            gm_set_u32(R(30) + 52, R(0));
            gm_set_u32(R(30) + 48, R(4));
        } else {
            R(0) = 0x640000u;
            R(4) = 0;
            R(3) = divw((int32_t)R(0), (int32_t)R(3));
            gm_set_u32(R(30) + 56, R(4));
            R(0) = 0xFC400000u;
            gm_set_u32(R(30) + 52, R(0));
            gm_set_u32(R(30) + 48, R(4));
            gm_set_u32(R(30) + 60, R(3));
        }
    } else {
        R(4) = 1;
        R(0) = 0;
        gm_set_u32(R(3) + 48, R(4));
        gm_set_u32(R(3) + 52, R(0));
        R(4) = gm_u32(R(6) + 28);
        R(0) = R(4) + 0x80000000u;
        cr_cmp_u(ctx, 0, R(0), 0x0u);
        if (CR_BIT(ctx, 2)) {
            R(0) = 2;
            gm_set_u32(R(3) + 48, R(0));
            R(0) = gm_u32(R(6) + 32);
            gm_set_u32(R(3) + 52, R(0));
        }
    }
    R(0) = gm_u32(R(30) + 48);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 0)) {
        R(4) = gm_u32(R(30) + 20);
        R(5) = gm_u8(R(30) + 13);
        R(3) = gm_u32(R(4) + 28);
        R(4) = gm_u32(R(4) + 44);
        R(0) = R(3) + 0x80000000u;
        cr_cmp_u(ctx, 0, R(0), 0x0u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) + 0x80000000u;
            cr_cmp_u(ctx, 0, R(0), 0x0u);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) ^ 0x80000000u;
                gm_set_u32(R(1) + 20, R(0));
                R(4) = R(3) ^ 0x80000000u;
                { uint32_t ea_ = (uint32_t)(SYN_ENV_CONSTS_18); ctx->f[4].u = ld64(base, ea_); }
                R(0) = rotl32(R(5), 2) & 0x3FCu;
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                R(3) = SYN_KEY_FACTORS;
                gm_set_u32(R(1) + 12, R(4));
                FS(3, F(0) - F(4));
                LFS(2, R(3) + R(0));
                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                LFS(0, SYN_ENV_CONSTS_10);
                FS(4, F(1) - F(4));
                { uint32_t ea_ = (uint32_t)(SYN_ENV_CONSTS); ctx->f[1].u = ld64(base, ea_); }
                FS(2, F(3) * F(2));
                FS(2, F(4) + F(2));
                FS(2, F(2) / F(0));
                BL(0x80193478u, fn_802E861C);
                F(1) = frsp(F(1));
                LFS(0, SYN_ENV_CONSTS_C);
                FS(0, F(0) * F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                R(4) = gm_u32(R(1) + 28);
            } else {
                R(0) = R(3) ^ 0x80000000u;
                gm_set_u32(R(1) + 20, R(0));
                { uint32_t ea_ = (uint32_t)(SYN_ENV_CONSTS_18); ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
                LFS(0, SYN_ENV_CONSTS_8);
                FS(2, F(1) - F(2));
                { uint32_t ea_ = (uint32_t)(SYN_ENV_CONSTS); ctx->f[1].u = ld64(base, ea_); }
                FS(2, F(2) / F(0));
                BL(0x80193410u, fn_802E861C);
                F(1) = frsp(F(1));
                LFS(0, SYN_ENV_CONSTS_C);
                FS(0, F(0) * F(1));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                R(4) = gm_u32(R(1) + 28);
            }
        } else {
            R(4) = 0;
        }
        R(3) = 0x55550000u;
        R(0) = R(3) + 21846;
        R(3) = ((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32;
        R(0) = rotl32(R(3), 1) & 0x1u;
        R(3) = R(3) + R(0);
        CR0(ctx, R(3));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0xFC400000u;
            gm_set_u32(R(30) + 64, R(0));
        } else {
            R(0) = 0xFC400000u;
            R(0) = divw((int32_t)R(0), (int32_t)R(3));
            gm_set_u32(R(30) + 64, R(0));
        }
    }
    R(3) = gm_u32(R(30) + 20);
    R(0) = gm_u32(R(3) + 32);
    gm_set_u32(R(30) + 68, R(0));
    R(0) = gm_u32(R(3) + 36);
    gm_set_u32(R(30) + 72, R(0));
}

/* 0x801934F0 fn_801934F0 (by use) - one audio frame of the envelope: attack, decay, sustain, release
   called by: syn_service_voice */
static void syn_run_envelope(GM_CTX) {
    R(0) = gm_u32(R(3) + 48);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(3) + 56);
        R(0) = 0x630000u;
        R(4) = gm_u32(R(3) + 60);
        R(4) = R(5) + R(4);
        gm_set_u32(R(3) + 56, R(4));
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
        if (CR_BIT(ctx, 0)) {
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFu) != 0; R(0) = (uint32_t)(v_ >> 16); }
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = SYN_ATTACK;
            R(0) = gm_u32(R(4) + R(0));
            gm_set_u32(R(3) + 52, R(0));
        } else {
            R(0) = 0;
            gm_set_u32(R(3) + 52, R(0));
        }
        R(0) = gm_u32(R(3) + 52);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(3) + 48, R(0));
        }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(3) + 52);
            R(0) = gm_u32(R(3) + 64);
            R(5) = gm_u32(R(3) + 68);
            R(0) = R(4) + R(0);
            gm_set_u32(R(3) + 52, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(5));
            if (!CR_BIT(ctx, 1)) {
                R(0) = 2;
                gm_set_u32(R(3) + 52, R(5));
                gm_set_u32(R(3) + 48, R(0));
            }
            R(4) = gm_u32(R(3) + 52);
            R(0) = 0xFD300000u;
            cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
            if (!CR_BIT(ctx, 1)) {
                R(4) = gm_u8(R(3) + 12);
                R(7) = 4;
                R(0) = gm_u8(R(3) + 13);
                R(6) = 0;
                R(5) = gm_u32(R(3) + 8);
                R(4) = rotl32(R(4), 9) & 0xFFFFFE00u;
                gm_set_u32(R(3) + 48, R(7));
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(5) + R(4);
                R(3) = R(3) + R(0);
                gm_set_u32(R(3) + 1032, R(6));
            }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(3) + 52);
                R(0) = 0xFD300000u;
                cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
                if (CR_BIT(ctx, 1)) {
                    R(0) = gm_u32(R(3) + 72);
                    R(0) = R(4) + R(0);
                    gm_set_u32(R(3) + 52, R(0));
                } else {
                    R(0) = 4;
                    gm_set_u32(R(3) + 48, R(0));
                }
            }
        }
    }
}

/* 0x80193600 fn_80193600 (by use) - a voice's attenuation: the region's and the key velocity's
   called by: syn_note_on */
static void syn_setup_volume(GM_CTX) {
    R(0) = gm_u8(R(3) + 14);
    R(5) = gm_u32(R(3) + 16);
    R(4) = SYN_ATTENUATIONS;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(4) + R(0));
    R(0) = R(5) + R(0);
    gm_set_u32(R(3) + 44, R(0));
}

/* 0x80193630 fn_80193630 (by use) - a voice's pan, from its channel
   called by: syn_note_on */
static void syn_setup_pan(GM_CTX) {
    R(4) = gm_u32(R(3) + 8);
    R(0) = gm_u8(R(3) + 12);
    R(4) = R(4) + R(0);
    R(0) = gm_u8(R(4) + 236);
    gm_set_u8(R(3) + 15, R(0));
}

/* 0x80193650 fn_80193650 (by use) - a voice's mixer input: attenuation + envelope
   called by: syn_note_on */
static void syn_get_input(GM_CTX) {
    R(4) = gm_u32(R(3) + 44);
    R(0) = gm_u32(R(3) + 52);
    R(0) = R(4) + R(0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFu) != 0; R(3) = (uint32_t)(v_ >> 16); }
}

/* 0x80193670 fn_80193670 (by use) - a voice's mixer fader: the master volume + the channel's
   called by: syn_note_on */
static void syn_get_fader(GM_CTX) {
    R(0) = gm_u8(R(3) + 12);
    R(4) = gm_u32(R(3) + 8);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(4) + R(0);
    R(4) = gm_u32(R(4) + 104);
    R(0) = gm_u32(R(3) + 108);
    R(0) = R(4) + R(0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFu) != 0; R(3) = (uint32_t)(v_ >> 16); }
}

/* 0x801936A0 fn_801936A0 (by use) - a voice's input, aux, fader and pan to the mixer
   called by: syn_service_voice */
static void syn_update_mix(GM_CTX) {
    I2_FN(0x801936A0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(31) + 44);
    R(0) = gm_u32(R(31) + 52);
    R(3) = gm_u32(R(3) + 4);
    R(0) = R(4) + R(0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFu) != 0; R(4) = (uint32_t)(v_ >> 16); }
    BL(0x801936CCu, hle_fn_80191BE0);
    R(0) = gm_u8(R(31) + 12);
    R(4) = gm_u32(R(31) + 8);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(31) + 4);
    R(4) = R(4) + R(0);
    R(0) = gm_u32(R(4) + 172);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFu) != 0; R(4) = (uint32_t)(v_ >> 16); }
    BL(0x801936ECu, hle_fn_80191C20);
    R(0) = gm_u8(R(31) + 12);
    R(5) = gm_u32(R(31) + 8);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(31) + 4);
    R(4) = R(5) + R(0);
    R(5) = gm_u32(R(5) + 104);
    R(0) = gm_u32(R(4) + 108);
    R(0) = R(5) + R(0);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFu) != 0; R(4) = (uint32_t)(v_ >> 16); }
    BL(0x80193714u, hle_fn_80191CE0);
    R(4) = gm_u32(R(31) + 8);
    R(0) = gm_u8(R(31) + 12);
    R(3) = gm_u32(R(31) + 4);
    R(4) = R(4) + R(0);
    R(4) = gm_u8(R(4) + 236);
    BL(0x8019372Cu, hle_fn_80191C60);
}

/* 0x80193740 fn_80193740 (by use) - the frequency ratio of a voice's cents (two tables)
   called by: syn_setup_src, syn_update_src */
static void syn_get_relative_pitch(GM_CTX) {
    R(3) = gm_u32(R(3) + 40);
    R(7) = SYN_CENTS;
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFFu) != 0; R(0) = (uint32_t)(v_ >> 16); }
    { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 1)) {
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0x802F0000u;
            LFS(1, F_1_5F60);
        } else {
            R(4) = 0x51EC0000u;
            R(0) = R(4) - 31457;
            R(0) = ((int64_t)(int32_t)R(0) * (int32_t)R(3)) >> 32;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(5) = (uint32_t)(v_ >> 5); }
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(0) = (uint32_t)(v_ >> 5); }
            R(4) = rotl32(R(0), 1) & 0x1u;
            R(6) = rotl32(R(5), 1) & 0x1u;
            R(0) = R(0) + R(4);
            R(0) = (int32_t)R(0) * 100;
            R(4) = R(5) + R(6);
            R(3) = R(3) - R(0);
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(3) + 100;
                R(4) = R(4) - 1;
            }
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = SYN_CENTS_1F0;
            R(5) = (uint32_t)-(int32_t)R(0);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(3) = SYN_CENTS;
            LFS(1, R(4) + R(5));
            LFS(0, R(3) + R(0));
            FS(1, F(1) * F(0));
        }
    } else {
        R(5) = 0x1B4F0000u;
        R(4) = 0x51EC0000u;
        R(0) = R(5) - 32331;
        R(6) = SYN_CENTS;
        R(0) = ((int64_t)(int32_t)R(0) * (int32_t)R(3)) >> 32;
        R(8) = R(4) - 31457;
        R(5) = SYN_CENTS_190;
        R(4) = SYN_CENTS_1C0;
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(9) = (uint32_t)(v_ >> 7); }
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(0) = (uint32_t)(v_ >> 7); }
        R(7) = rotl32(R(0), 1) & 0x1u;
        R(10) = rotl32(R(9), 1) & 0x1u;
        R(0) = R(0) + R(7);
        R(7) = (int32_t)R(0) * 1200;
        R(0) = R(9) + R(10);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(7) = R(3) - R(7);
        LFS(1, R(5) + R(0));
        R(0) = ((int64_t)(int32_t)R(8) * (int32_t)R(7)) >> 32;
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(5) = (uint32_t)(v_ >> 5); }
        R(0) = ((int64_t)(int32_t)R(8) * (int32_t)R(3)) >> 32;
        R(7) = rotl32(R(5), 1) & 0x1u;
        R(7) = R(5) + R(7);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1Fu) != 0; R(5) = (uint32_t)(v_ >> 5); }
        R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + R(0));
        R(7) = rotl32(R(5), 1) & 0x1u;
        R(0) = R(5) + R(7);
        R(0) = (int32_t)R(0) * 100;
        FS(1, F(1) * F(0));
        R(3) = R(3) - R(0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        LFS(0, R(6) + R(0));
        FS(1, F(0) * F(1));
    }
}

/* 0x80193850 fn_80193850 (by use) - a voice's sample rate ratio and its cents from the region's key
   called by: syn_note_on */
static void syn_setup_pitch(GM_CTX) {
    GM_FN(0x80193850u);   /* (no LR saved: r0 stays as the body leaves it) */
    R(0) = 0x43300000u;
    R(5) = 0x802F0000u;
    R(4) = 0x802F0000u;
    R(6) = gm_u32(R(3) + 24);
    gm_set_u32(R(1) + 8, R(0));
    R(6) = gm_u16(R(6) + 2);
    gm_set_u32(R(1) + 12, R(6));
    { uint32_t ea_ = (uint32_t)(D_U2F_5F68); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
    LFS(0, F_32000);
    FS(1, F(1) - F(2));
    R(5) = gm_u32(R(3) + 16);
    R(0) = gm_u8(R(3) + 13);
    FS(0, F(1) / F(0));
    STFS(R(3) + 36, 0);
    R(4) = gm_u8(R(5) + 0);
    R(0) = R(0) - R(4);
    R(4) = (int32_t)R(0) * 100;
    gm_set_u32(R(3) + 40, R(4));
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 2);
    R(0) = R(4) + R(0);
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    gm_set_u32(R(3) + 40, R(0));
}

/* 0x801938C0 fn_801938C0 (by use) - the AX voice's sample rate converter
   called by: syn_note_on */
static void syn_setup_src(GM_CTX) {
    I2_FN(0x801938C0u);
    NV_R(31, R(3));
    BL(0x801938D8u, hle_fn_80193740);
    LFS(2, R(31) + 36);
    R(3) = 0x802F0000u;
    LFS(0, SYN_F_65536);
    FS(1, F(2) * F(1));
    FS(1, F(0) * F(1));
    BL(0x801938F0u, __cvt_fp2unsigned_802DCC4C);
    R(5) = gm_u32(R(31) + 4);
    R(6) = 1;
    R(4) = rotl32(R(3), 16) & 0xFFFFu;
    R(0) = 0;
    gm_set_u16(R(5) + 48, R(6));
    R(5) = gm_u32(R(31) + 4);
    gm_set_u16(R(5) + 206, R(4));
    gm_set_u16(R(5) + 208, R(3));
    gm_set_u16(R(5) + 210, R(0));
    gm_set_u16(R(5) + 212, R(0));
    gm_set_u16(R(5) + 214, R(0));
    gm_set_u16(R(5) + 216, R(0));
    gm_set_u16(R(5) + 218, R(0));
    R(3) = gm_u32(R(31) + 4);
    R(0) = gm_u32(R(3) + 28);
    R(0) = R(0) & 0xFFFDFFFFu;
    gm_set_u32(R(3) + 28, R(0));
    R(3) = gm_u32(R(31) + 4);
    R(0) = gm_u32(R(3) + 28);
    R(0) = R(0) | 0x10000u;
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(3) + 28, R(0));
}

/* 0x80193960 fn_80193960 (by use) - the AX voice's new ratio
   called by: syn_service_voice */
static void syn_update_src(GM_CTX) {
    I2_FN(0x80193960u);
    NV_R(31, R(3));
    BL(0x80193978u, hle_fn_80193740);
    LFS(2, R(31) + 36);
    R(3) = 0x802F0000u;
    LFS(0, SYN_F_65536);
    FS(1, F(2) * F(1));
    FS(1, F(0) * F(1));
    BL(0x80193990u, __cvt_fp2unsigned_802DCC4C);
    R(4) = gm_u32(R(31) + 4);
    gm_set_u32(R(4) + 206, R(3));
    R(3) = gm_u32(R(31) + 4);
    R(0) = gm_u32(R(3) + 28);
    R(0) = R(0) | 0x20000u;
    gm_set_u32(R(3) + 28, R(0));
}

/* 0x801939C0 fn_801939C0 (by use) - an ADPCM sample to the AX voice
   called by: syn_setup_sample */
static void syn_setup_adpcm(GM_CTX) {
    R(6) = gm_u32(R(3) + 16);
    R(4) = gm_u32(R(3) + 4);
    R(5) = gm_u32(R(6) + 8);
    R(0) = gm_u32(R(6) + 12);
    R(0) = R(5) + R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(7) = 0;
        gm_set_u32(R(3) + 32, R(7));
        R(5) = 0x24920000u;
        R(9) = gm_u32(R(3) + 24);
        R(0) = R(5) + 18725;
        R(6) = gm_u32(R(3) + 8);
        R(5) = gm_u32(R(9) + 8);
        R(3) = gm_u32(R(3) + 28);
        R(8) = R(5) - 1;
        R(5) = gm_u32(R(6) + 36);
        R(6) = ((uint64_t)R(0) * R(8)) >> 32;
        R(0) = gm_u32(R(9) + 4);
        R(9) = R(5) + R(0);
        gm_set_u32(R(4) + 150, R(7));
        gm_set_u32(R(4) + 154, R(9));
        R(0) = R(9) + 2;
        R(5) = R(8) - R(6);
        R(5) = rotl32(R(5), 31) & 0x7FFFFFFFu;
        R(6) = R(5) + R(6);
        R(5) = rotl32(R(6), 29) & 0x1FFFFFFFu;
        R(7) = (int32_t)R(5) * 14;
        R(5) = rotl32(R(6), 1) & 0xFFFFFFF0u;
        R(6) = R(8) - R(7);
        R(6) = R(6) + R(9);
        R(5) = R(6) + R(5);
        R(5) = R(5) + 2;
        gm_set_u32(R(4) + 158, R(5));
        gm_set_u32(R(4) + 162, R(0));
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(4) + 166, R(0));
        R(0) = gm_u32(R(3) + 4);
        gm_set_u32(R(4) + 170, R(0));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(4) + 174, R(0));
        R(0) = gm_u32(R(3) + 12);
        gm_set_u32(R(4) + 178, R(0));
        R(0) = gm_u32(R(3) + 16);
        gm_set_u32(R(4) + 182, R(0));
        R(0) = gm_u32(R(3) + 20);
        gm_set_u32(R(4) + 186, R(0));
        R(0) = gm_u32(R(3) + 24);
        gm_set_u32(R(4) + 190, R(0));
        R(0) = gm_u32(R(3) + 28);
        gm_set_u32(R(4) + 194, R(0));
        R(0) = gm_u32(R(3) + 32);
        gm_set_u32(R(4) + 198, R(0));
        R(0) = gm_u32(R(3) + 36);
        gm_set_u32(R(4) + 202, R(0));
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) & 0xFFFF87FFu;
        R(0) = R(0) | 0x8400u;
        gm_set_u32(R(4) + 28, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + 32, R(0));
        R(5) = 0x24920000u;
        R(10) = gm_u32(R(3) + 8);
        R(0) = gm_u32(R(6) + 8);
        R(5) = R(5) + 18725;
        R(7) = gm_u32(R(6) + 12);
        R(8) = 0x10000u;
        R(6) = ((uint64_t)R(5) * R(0)) >> 32;
        R(9) = gm_u32(R(3) + 24);
        R(7) = R(0) + R(7);
        R(10) = gm_u32(R(10) + 36);
        R(9) = gm_u32(R(9) + 4);
        R(11) = R(7) - 1;
        R(7) = ((uint64_t)R(5) * R(11)) >> 32;
        R(5) = R(0) - R(6);
        R(3) = gm_u32(R(3) + 28);
        R(10) = R(10) + R(9);
        R(5) = rotl32(R(5), 31) & 0x7FFFFFFFu;
        gm_set_u32(R(4) + 150, R(8));
        R(8) = R(5) + R(6);
        R(6) = R(11) - R(7);
        R(9) = rotl32(R(8), 29) & 0x1FFFFFFFu;
        R(5) = R(10) + 2;
        R(6) = rotl32(R(6), 31) & 0x7FFFFFFFu;
        R(8) = rotl32(R(8), 1) & 0xFFFFFFF0u;
        R(6) = R(6) + R(7);
        R(7) = rotl32(R(6), 29) & 0x1FFFFFFFu;
        R(9) = (int32_t)R(9) * 14;
        R(6) = rotl32(R(6), 1) & 0xFFFFFFF0u;
        R(0) = R(0) - R(9);
        R(0) = R(0) + R(10);
        R(7) = (int32_t)R(7) * 14;
        R(8) = R(0) + R(8);
        R(0) = R(11) - R(7);
        R(7) = R(8) + 2;
        gm_set_u32(R(4) + 154, R(7));
        R(0) = R(0) + R(10);
        R(6) = R(0) + R(6);
        R(0) = R(6) + 2;
        gm_set_u32(R(4) + 158, R(0));
        gm_set_u32(R(4) + 162, R(5));
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(4) + 166, R(0));
        R(0) = gm_u32(R(3) + 4);
        gm_set_u32(R(4) + 170, R(0));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(4) + 174, R(0));
        R(0) = gm_u32(R(3) + 12);
        gm_set_u32(R(4) + 178, R(0));
        R(0) = gm_u32(R(3) + 16);
        gm_set_u32(R(4) + 182, R(0));
        R(0) = gm_u32(R(3) + 20);
        gm_set_u32(R(4) + 186, R(0));
        R(0) = gm_u32(R(3) + 24);
        gm_set_u32(R(4) + 190, R(0));
        R(0) = gm_u32(R(3) + 28);
        gm_set_u32(R(4) + 194, R(0));
        R(0) = gm_u32(R(3) + 32);
        gm_set_u32(R(4) + 198, R(0));
        R(0) = gm_u32(R(3) + 36);
        gm_set_u32(R(4) + 202, R(0));
        R(0) = gm_u16(R(3) + 40);
        gm_set_u16(R(4) + 220, R(0));
        R(0) = gm_u16(R(3) + 42);
        gm_set_u16(R(4) + 222, R(0));
        R(0) = gm_u16(R(3) + 44);
        gm_set_u16(R(4) + 224, R(0));
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) & 0xFFFF87FFu;
        R(0) = R(0) | 0x40000u;
        R(0) = R(0) | 0x8400u;
        gm_set_u32(R(4) + 28, R(0));
    }
}

/* 0x80193BE0 fn_80193BE0 (by use) - a 16 bit sample to the AX voice
   called by: syn_setup_sample */
static void syn_setup_pcm16(GM_CTX) {
    R(10) = gm_u32(R(3) + 16);
    R(4) = gm_u32(R(3) + 4);
    R(5) = gm_u32(R(10) + 8);
    R(0) = gm_u32(R(10) + 12);
    R(0) = R(5) + R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(8) = 0;
        gm_set_u32(R(3) + 32, R(8));
        R(9) = gm_u32(R(3) + 24);
        R(5) = 10;
        R(3) = gm_u32(R(3) + 8);
        R(0) = 0x8000000u;
        R(6) = gm_u32(R(9) + 4);
        R(7) = gm_u32(R(3) + 28);
        R(3) = gm_u32(R(9) + 8);
        R(6) = R(7) + R(6);
        gm_set_u32(R(4) + 150, R(5));
        R(3) = R(6) + R(3);
        R(3) = R(3) - 1;
        gm_set_u32(R(4) + 154, R(6));
        gm_set_u32(R(4) + 158, R(3));
        gm_set_u32(R(4) + 162, R(6));
        gm_set_u32(R(4) + 166, R(8));
        gm_set_u32(R(4) + 170, R(8));
        gm_set_u32(R(4) + 174, R(8));
        gm_set_u32(R(4) + 178, R(8));
        gm_set_u32(R(4) + 182, R(8));
        gm_set_u32(R(4) + 186, R(8));
        gm_set_u32(R(4) + 190, R(8));
        gm_set_u32(R(4) + 194, R(8));
        gm_set_u32(R(4) + 198, R(0));
        gm_set_u32(R(4) + 202, R(8));
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + 32, R(0));
        R(7) = gm_u32(R(3) + 8);
        R(5) = 0x10000u;
        R(6) = gm_u32(R(3) + 24);
        R(5) = R(5) + 10;
        R(9) = gm_u32(R(7) + 28);
        R(3) = 0;
        R(8) = gm_u32(R(6) + 4);
        R(0) = 0x8000000u;
        R(7) = gm_u32(R(10) + 8);
        R(6) = gm_u32(R(10) + 12);
        R(8) = R(9) + R(8);
        R(7) = R(8) + R(7);
        gm_set_u32(R(4) + 150, R(5));
        R(5) = R(7) + R(6);
        R(5) = R(5) - 1;
        gm_set_u32(R(4) + 154, R(7));
        gm_set_u32(R(4) + 158, R(5));
        gm_set_u32(R(4) + 162, R(8));
        gm_set_u32(R(4) + 166, R(3));
        gm_set_u32(R(4) + 170, R(3));
        gm_set_u32(R(4) + 174, R(3));
        gm_set_u32(R(4) + 178, R(3));
        gm_set_u32(R(4) + 182, R(3));
        gm_set_u32(R(4) + 186, R(3));
        gm_set_u32(R(4) + 190, R(3));
        gm_set_u32(R(4) + 194, R(3));
        gm_set_u32(R(4) + 198, R(0));
        gm_set_u32(R(4) + 202, R(3));
    }
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0xFFFF87FFu;
    R(0) = R(0) | 0x8400u;
    gm_set_u32(R(4) + 28, R(0));
}

/* 0x80193CF0 fn_80193CF0 (by use) - an 8 bit sample to the AX voice
   called by: syn_setup_sample */
static void syn_setup_pcm8(GM_CTX) {
    R(10) = gm_u32(R(3) + 16);
    R(4) = gm_u32(R(3) + 4);
    R(5) = gm_u32(R(10) + 8);
    R(0) = gm_u32(R(10) + 12);
    R(0) = R(5) + R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(8) = 0;
        gm_set_u32(R(3) + 32, R(8));
        R(9) = gm_u32(R(3) + 24);
        R(5) = 25;
        R(3) = gm_u32(R(3) + 8);
        R(0) = 0x1000000u;
        R(6) = gm_u32(R(9) + 4);
        R(7) = gm_u32(R(3) + 32);
        R(3) = gm_u32(R(9) + 8);
        R(6) = R(7) + R(6);
        gm_set_u32(R(4) + 150, R(5));
        R(3) = R(6) + R(3);
        R(3) = R(3) - 1;
        gm_set_u32(R(4) + 154, R(6));
        gm_set_u32(R(4) + 158, R(3));
        gm_set_u32(R(4) + 162, R(6));
        gm_set_u32(R(4) + 166, R(8));
        gm_set_u32(R(4) + 170, R(8));
        gm_set_u32(R(4) + 174, R(8));
        gm_set_u32(R(4) + 178, R(8));
        gm_set_u32(R(4) + 182, R(8));
        gm_set_u32(R(4) + 186, R(8));
        gm_set_u32(R(4) + 190, R(8));
        gm_set_u32(R(4) + 194, R(8));
        gm_set_u32(R(4) + 198, R(0));
        gm_set_u32(R(4) + 202, R(8));
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + 32, R(0));
        R(7) = gm_u32(R(3) + 8);
        R(5) = 0x10000u;
        R(6) = gm_u32(R(3) + 24);
        R(5) = R(5) + 25;
        R(9) = gm_u32(R(7) + 32);
        R(3) = 0;
        R(8) = gm_u32(R(6) + 4);
        R(0) = 0x1000000u;
        R(7) = gm_u32(R(10) + 8);
        R(6) = gm_u32(R(10) + 12);
        R(8) = R(9) + R(8);
        R(7) = R(8) + R(7);
        gm_set_u32(R(4) + 150, R(5));
        R(5) = R(7) + R(6);
        R(5) = R(5) - 1;
        gm_set_u32(R(4) + 154, R(7));
        gm_set_u32(R(4) + 158, R(5));
        gm_set_u32(R(4) + 162, R(8));
        gm_set_u32(R(4) + 166, R(3));
        gm_set_u32(R(4) + 170, R(3));
        gm_set_u32(R(4) + 174, R(3));
        gm_set_u32(R(4) + 178, R(3));
        gm_set_u32(R(4) + 182, R(3));
        gm_set_u32(R(4) + 186, R(3));
        gm_set_u32(R(4) + 190, R(3));
        gm_set_u32(R(4) + 194, R(3));
        gm_set_u32(R(4) + 198, R(0));
        gm_set_u32(R(4) + 202, R(3));
    }
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0xFFFF87FFu;
    R(0) = R(0) | 0x8400u;
    gm_set_u32(R(4) + 28, R(0));
}

/* 0x80193E00 fn_80193E00 (by use) - by the sample's format
   called by: syn_note_on */
static void syn_setup_sample(GM_CTX) {
    R(4) = gm_u32(R(3) + 24);
    R(0) = gm_u16(R(4) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        hle_fn_801939C0(ctx, base);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            hle_fn_80193BE0(ctx, base);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) hle_fn_80193CF0(ctx, base);
        }
    }
}

/* 0x80193E40 fn_80193E40 (by use) - the AX voice's callback: it was taken away
   called by: syn_note_on */
static void syn_voice_dropped(GM_CTX) {
    I2_FN(0x80193E40u);
    NV_R(31, R(3));
    NV_R(30, gm_u32(R(3) + 20));
    R(3) = gm_u32(R(3) + 24);
    BL(0x80193E68u, hle_fn_80192880);
    NV_R(29, R(3));
    BL(0x80193E70u, hle_fn_801928A0);
    R(4) = 0x80380000u;
    R(3) = R(31);
    R(0) = (int32_t)R(29) * 76;
    R(4) = gm_u32(SYN_VOICES);
    NV_R(31, R(4) + R(0));
    BL(0x80193E88u, hle_fn_80191BB0);
    R(3) = gm_u8(R(31) + 12);
    R(0) = gm_u8(R(31) + 13);
    R(3) = rotl32(R(3), 9) & 0xFFFFFE00u;
    R(3) = R(30) + R(3);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 1032);
    cr_cmp_u(ctx, 0, R(0), R(31));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 1032, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(31) + 8, R(0));
    R(3) = gm_u32(R(30) + 1028);
    R(0) = R(3) - 1;
    gm_set_u32(R(30) + 1028, R(0));
}

/* 0x80193EF0 fn_80193EF0 (by use) - a voice to its release
   called by: syn_note_on, syn_midi_message */
static void syn_voice_release(GM_CTX) {
    R(0) = 3;
    gm_set_u32(R(3) + 48, R(0));
}

/* 0x80193F00 fn_80193F00 (by use) - one voice's audio frame: the envelope, then the mixer and the pitch, or its end
   called by: syn_run_audio_frame */
static void syn_service_voice(GM_CTX) {
    I2_FN(0x80193F00u);
    R(4) = 0x80380000u;
    R(0) = (int32_t)R(3) * 76;
    R(3) = gm_u32(SYN_VOICES);
    NV_R(30, R(3) + R(0));
    NV_R(31, gm_u32(R(30) + 8));
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 32);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 4);
            R(0) = gm_u16(R(3) + 56);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(30) + 12);
                R(0) = gm_u8(R(30) + 13);
                R(3) = rotl32(R(3), 9) & 0xFFFFFE00u;
                R(3) = R(31) + R(3);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                R(0) = gm_u32(R(3) + 1032);
                cr_cmp_u(ctx, 0, R(0), R(30));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 1032, R(0));
                }
                R(0) = 4;
                gm_set_u32(R(30) + 48, R(0));
            }
        }
        R(3) = R(30);
        BL(0x80193F88u, hle_fn_801934F0);
        R(0) = gm_u32(R(30) + 48);
        cr_cmp_u(ctx, 0, R(0), 0x4u);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80193FD0u, hle_fn_801936A0);
            R(3) = R(30);
            BL(0x80193FD8u, hle_fn_80193960);
        } else {
            R(0) = 0;
            gm_set_u32(R(30) + 8, R(0));
            R(3) = gm_u32(R(30) + 4);
            BL(0x80193FA4u, hle_fn_80191BB0);
            R(3) = gm_u32(R(30) + 4);
            R(3) = gm_u32(R(3) + 24);
            BL(0x80193FB0u, hle_fn_801928D0);
            R(3) = gm_u32(R(30) + 4);
            BL(0x80193FB8u, fn_801A0300);
            R(3) = gm_u32(R(31) + 1028);
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 1028, R(0));
        }
    }
}


/* ================================================================== SEQ: the sequences */

/* 0x80193FF0 fn_80193FF0 (by use) - one event of a sequence's track: MIDI to the synthesizer, the tempo, the track's end
   called by: seq_run_audio_frame */
static void seq_track_event(GM_CTX) {
    I2_FN(0x80193FF0u);
    R(8) = SEQ_CONSTS;
    NV_R(31, R(4));
    R(5) = gm_u32(R(4) + 12);
    R(6) = gm_u8(R(5) + 0);
    cr_cmp_u(ctx, 0, R(6), 0x80u);
    if (!CR_BIT(ctx, 0)) {
        R(0) = R(5) + 1;
        gm_set_u8(R(4) + 16, R(6));
        gm_set_u32(R(4) + 12, R(0));
    }
    R(0) = gm_u8(R(4) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 240);
    int go1 = 0;
    if (CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 247);
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(4) + 12);
                R(0) = gm_u8(R(3) + 0);
                R(3) = R(3) + 1;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 47);
                gm_set_u32(R(4) + 12, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(5) = gm_u32(R(4) + 0);
                    R(0) = 0;
                    R(3) = gm_u32(R(5) + 12);
                    R(3) = R(3) - 1;
                    gm_set_u32(R(5) + 12, R(3));
                    gm_set_u32(R(4) + 36, R(0));
                    R(0) = gm_u32(R(5) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                        gm_set_u32(R(5) + 16, R(0));
                    }
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 81);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(3) + 0);
                        for (;;) {
                            R(0) = R(0) & 0x80u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) break;
                            GM_LOOP();
                            R(3) = gm_u32(R(4) + 12);
                            R(3) = R(3) + 1;
                            gm_set_u32(R(4) + 12, R(3));
                            R(0) = gm_u8(R(3) + 0);
                        }
                        R(3) = gm_u32(R(4) + 12);
                        R(0) = 0x43300000u;
                        gm_set_u32(R(1) + 16, R(0));
                        R(3) = R(3) + 1;
                        { uint32_t ea_ = (uint32_t)(SEQ_CONSTS_10); ctx->f[6].u = ld64(base, ea_); }
                        gm_set_u32(R(4) + 12, R(3));
                        R(5) = R(3) + 1;
                        R(6) = R(5) + 1;
                        LFS(4, SEQ_CONSTS);
                        R(7) = gm_u8(R(3) + 0);
                        R(3) = R(6) + 1;
                        gm_set_u32(R(1) + 24, R(0));
                        R(7) = rotl32(R(7), 8) & 0xFFFFFF00u;
                        LFS(2, SEQ_CONSTS_C);
                        gm_set_u32(R(4) + 12, R(5));
                        R(9) = gm_u32(R(4) + 0);
                        R(5) = gm_u8(R(5) + 0);
                        { uint32_t ea_ = (uint32_t)(SEQ_CONSTS_18); ctx->f[3].u = ld64(base, ea_); }
                        R(0) = R(7) + R(5);
                        gm_set_u32(R(4) + 12, R(6));
                        R(5) = rotl32(R(0), 8) & 0xFFFFFF00u;
                        LFS(1, SEQ_CONSTS_8);
                        R(0) = gm_u8(R(6) + 0);
                        LFS(0, SEQ_CONSTS_4);
                        R(0) = R(5) + R(0);
                        gm_set_u32(R(1) + 20, R(0));
                        { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[5].u = ld64(base, ea_); }
                        gm_set_u32(R(4) + 12, R(3));
                        FS(5, F(5) - F(6));
                        FS(4, F(4) / F(5));
                        STFS(R(4) + 20, 4);
                        FS(4, F(2) / F(4));
                        R(0) = (uint32_t)(int16_t)gm_u16(R(9) + 10);
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(R(1) + 28, R(0));
                        { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[2].u = ld64(base, ea_); }
                        FS(2, F(2) - F(3));
                        FS(2, F(4) / F(2));
                        FS(1, F(1) / F(2));
                        FS(1, F(0) * F(1));
                        BL(0x801941ACu, __cvt_fp2unsigned_802DCC4C);
                        gm_set_u32(R(31) + 28, R(3));
                    } else {
                        R(5) = gm_u8(R(3) + 0);
                        R(6) = R(5) & 0x7Fu;
                        for (;;) {
                            R(0) = R(5) & 0x80u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) break;
                            GM_LOOP();
                            R(5) = gm_u32(R(4) + 12);
                            R(3) = rotl32(R(6), 7) & 0xFFFFFF80u;
                            R(5) = R(5) + 1;
                            gm_set_u32(R(4) + 12, R(5));
                            R(5) = gm_u8(R(5) + 0);
                            R(0) = R(5) & 0x7Fu;
                            R(6) = R(3) + R(0);
                        }
                        R(3) = gm_u32(R(4) + 12);
                        R(0) = R(3) + 1;
                        R(0) = R(0) + R(6);
                        gm_set_u32(R(4) + 12, R(0));
                    }
                }
            } else {
                gm_set_u8(R(1) + 8, R(0));
                R(5) = D_8032DE50;
                R(5) = R(0) + R(5);
                R(0) = gm_u8(R(5) - 128);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(4) + 12);
                    R(5) = gm_u8(R(6) + 0);
                    R(0) = R(6) + 1;
                    gm_set_u8(R(1) + 9, R(5));
                    gm_set_u32(R(4) + 12, R(0));
                } else {
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (CR_BIT(ctx, 2)) {
                        R(5) = gm_u32(R(4) + 12);
                        R(0) = gm_u8(R(5) + 0);
                        R(5) = R(5) + 1;
                        gm_set_u8(R(1) + 9, R(0));
                        R(0) = R(5) + 1;
                        gm_set_u32(R(4) + 12, R(5));
                        R(5) = gm_u8(R(5) + 0);
                        gm_set_u8(R(1) + 10, R(5));
                        gm_set_u32(R(4) + 12, R(0));
                    }
                }
                R(4) = R(1) + 8;
                BL(0x80194264u, hle_fn_80192D20);
            }
        }
    }
    if (go1) {
        R(3) = gm_u32(R(4) + 12);
        R(5) = gm_u8(R(3) + 0);
        R(6) = R(5) & 0x7Fu;
        for (;;) {
            R(0) = R(5) & 0x80u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(5) = gm_u32(R(4) + 12);
            R(3) = rotl32(R(6), 7) & 0xFFFFFF80u;
            R(5) = R(5) + 1;
            gm_set_u32(R(4) + 12, R(5));
            R(5) = gm_u8(R(5) + 0);
            R(0) = R(5) & 0x7Fu;
            R(6) = R(3) + R(0);
        }
        R(3) = gm_u32(R(4) + 12);
        R(0) = R(3) + 1;
        R(0) = R(0) + R(6);
        gm_set_u32(R(4) + 12, R(0));
    }
    R(3) = gm_u32(R(31) + 12);
    R(0) = gm_u32(R(31) + 8);
    cr_cmp_u(ctx, 0, R(3), R(0));
    if (!CR_BIT(ctx, 0)) {
        R(4) = gm_u32(R(31) + 0);
        R(0) = 0;
        R(3) = gm_u32(R(4) + 12);
        R(3) = R(3) - 1;
        gm_set_u32(R(4) + 12, R(3));
        gm_set_u32(R(31) + 36, R(0));
        R(0) = gm_u32(R(4) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(4) + 16, R(0));
        }
    }
}

/* 0x801942C0 fn_801942C0 (by use) - the tracks of a MIDI file ('MTrk')
   called by: seq_read_header */
static void seq_init_tracks(GM_CTX) {
    I2_FN(0x801942C0u);
    NV_R(25, R(3));
    R(6) = SEQ_CONSTS;
    NV_R(28, R(4));
    { uint32_t ea_ = (uint32_t)(SEQ_CONSTS_18); ctx->f[28].u = ld64(base, ea_); }
    NV_R(26, R(5));
    LFS(29, SEQ_CONSTS_20);
    NV_R(29, R(3) + 9244);
    LFS(30, SEQ_CONSTS_8);
    NV_R(30, 0x43300000u);
    LFS(31, SEQ_CONSTS_4);
    NV_R(31, 0);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
        for (;;) {
            R(3) = gm_u32(R(28) + 0);
            NV_R(27, gm_u32(R(28) + 4));
            NV_R(28, R(28) + 8);
            R(0) = R(3) + 0xB2AC0000u;
            cr_cmp_u(ctx, 0, R(0), 0x726Bu);
            if (CR_BIT(ctx, 2)) break;
            NV_R(28, R(28) + R(27));
            GM_LOOP();
        }
        gm_set_u32(R(29) + 0, R(25));
        R(0) = R(28) + R(27);
        gm_set_u32(R(29) + 4, R(28));
        gm_set_u32(R(29) + 8, R(0));
        gm_set_u32(R(29) + 12, R(28));
        R(0) = (uint32_t)(int16_t)gm_u16(R(25) + 10);
        gm_set_u32(R(1) + 8, R(30));
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(R(1) + 12, R(0));
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(28));
        FS(0, F(29) / F(0));
        FS(0, F(30) / F(0));
        FS(1, F(31) * F(0));
        BL(0x8019437Cu, __cvt_fp2unsigned_802DCC4C);
        gm_set_u32(R(29) + 24, R(3));
        NV_R(28, R(28) + R(27));
        gm_set_u32(R(29) + 36, R(31));
        NV_R(26, R(26) - 1);
        NV_R(29, R(29) + 40);
    }
}

/* 0x801943E0 fn_801943E0 (by use) - a MIDI file's header (format 0 or 1)
   called by: seq_add_sequence */
static void seq_read_header(GM_CTX) {
    I2_FN(0x801943E0u);
    R(6) = R(4) + 14;
    NV_R(31, R(3));
    R(7) = gm_u16(R(4) + 8);
    R(0) = gm_u32(R(4) + 4);
    R(5) = gm_u16(R(4) + 10);
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    gm_set_u16(R(3) + 8, R(5));
    R(6) = R(0) + R(6);
    R(6) = R(6) - 6;
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 12);
    gm_set_u16(R(3) + 10, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u16(R(3) + 8, R(0));
        R(4) = R(6);
        R(5) = 1;
        BL(0x80194440u, hle_fn_801942C0);
    } else {
        cr_cmp_u(ctx, 0, R(7), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = R(6);
            BL(0x8019444Cu, hle_fn_801942C0);
        }
    }
    R(0) = gm_u16(R(31) + 8);
    gm_set_u32(R(31) + 12, R(0));
}

/* 0x80194470 fn_80194470 (by use) - SEQInit
   called by: fn_801748E0 */
static void seq_init(GM_CTX) {
    R(5) = 0x80380000u;
    R(0) = gm_u32(SEQ_READY);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80380000u;
        R(4) = 0;
        R(0) = 1;
        gm_set_u32(SEQ_LIST, R(4));
        gm_set_u32(SEQ_READY, R(0));
    }
}

/* 0x801944A0 fn_801944A0 (by use) - SEQRunAudioFrame: every playing sequence's tracks
   called by: fn_80174560 */
static void seq_run_audio_frame(GM_CTX) {
    I2_FN(0x801944A0u);
    R(3) = 0x80380000u;
    R(4) = 0x80380000u;
    R(0) = gm_u32(SEQ_READY);
    NV_R(30, gm_u32(SEQ_LIST));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (CR_BIT(ctx, 2)) return;
            GM_LOOP();
            R(3) = gm_u32(R(30) + 4);
            R(0) = R(3) - 1;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 1)) {
                NV_R(31, R(30) + 9244);
                NV_R(29, 0);
                for (;;) {
                    R(0) = gm_u16(R(30) + 8);
                    cr_cmp_u(ctx, 0, R(29), R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(3) = gm_u32(R(31) + 36);
                    R(0) = R(3) - 1;
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (!CR_BIT(ctx, 1)) {
                        NV_R(28, gm_u32(R(31) + 28));
                        R(0) = gm_u32(R(31) + 32);
                        cr_cmp_u(ctx, 0, R(0), R(28));
                        if (!CR_BIT(ctx, 1)) {
                            for (;;) {
                                R(0) = gm_u32(R(31) + 32);
                                cr_cmp_u(ctx, 0, R(28), R(0));
                                if (CR_BIT(ctx, 0)) break;
                                GM_LOOP();
                                R(4) = R(31);
                                NV_R(28, R(28) - R(0));
                                R(3) = R(30) + 20;
                                BL(0x80194538u, hle_fn_80193FF0);
                                R(0) = gm_u32(R(31) + 36);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) break;
                                R(3) = gm_u32(R(31) + 12);
                                R(4) = gm_u8(R(3) + 0);
                                R(5) = R(4) & 0x7Fu;
                                for (;;) {
                                    R(0) = R(4) & 0x80u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) break;
                                    GM_LOOP();
                                    R(4) = gm_u32(R(31) + 12);
                                    R(3) = rotl32(R(5), 7) & 0xFFFFFF80u;
                                    R(4) = R(4) + 1;
                                    gm_set_u32(R(31) + 12, R(4));
                                    R(4) = gm_u8(R(4) + 0);
                                    R(0) = R(4) & 0x7Fu;
                                    R(5) = R(3) + R(0);
                                }
                                R(3) = gm_u32(R(31) + 12);
                                R(0) = rotl32(R(5), 16) & 0xFFFF0000u;
                                R(3) = R(3) + 1;
                                gm_set_u32(R(31) + 12, R(3));
                                gm_set_u32(R(31) + 32, R(0));
                            }
                            R(0) = gm_u32(R(31) + 32);
                            R(0) = R(0) - R(28);
                            gm_set_u32(R(31) + 32, R(0));
                        } else {
                            R(0) = R(0) - R(28);
                            gm_set_u32(R(31) + 32, R(0));
                        }
                    }
                    NV_R(31, R(31) + 40);
                    NV_R(29, R(29) + 1);
                }
            }
            R(0) = gm_u32(R(30) + 16);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 4);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x801945FCu, hle_fn_80194760);
                } else {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x801945E0u, hle_fn_80194760);
                    R(3) = R(30);
                    R(4) = 2;
                    BL(0x801945ECu, hle_fn_80194760);
                }
            }
            NV_R(30, gm_u32(R(30) + 0));
        }
    }
}

/* 0x80194630 fn_80194630 (by use) - SEQAddSequence(sequence, MIDI file, wave table ...)
   called by: fn_801747A0 */
static void seq_add_sequence(GM_CTX) {
    I2_FN(0x80194630u);
    NV_R(30, R(4));
    R(4) = R(5);
    R(5) = R(6);
    NV_R(29, R(3));
    R(6) = R(7);
    R(3) = R(3) + 20;
    BL(0x80194664u, hle_fn_80192AE0);
    NV_R(31, 0);
    gm_set_u32(R(29) + 4, R(31));
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80194678u, hle_fn_801943E0);
    BL(0x8019467Cu, OSDisableInterrupts_801B1140);
    R(4) = 0x80380000u;
    R(0) = gm_u32(SEQ_LIST);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(29) + 0, R(31));
    } else {
        gm_set_u32(R(29) + 0, R(0));
    }
    R(4) = 0x80380000u;
    gm_set_u32(SEQ_LIST, R(29));
    BL(0x801946A4u, hle_OSRestoreInterrupts);
}

/* 0x801946C0 fn_801946C0 (by use) - SEQRemoveSequence
   called by: fn_80174350, fn_80174560, fn_80174AF0 */
static void seq_remove_sequence(GM_CTX) {
    I2_FN(0x801946C0u);
    NV_R(26, R(3));
    BL(0x801946DCu, OSDisableInterrupts_801B1140);
    NV_R(30, 0x80380000u);
    NV_R(31, 0);
    NV_R(28, gm_u32(SEQ_LIST));
    NV_R(27, R(3));
    gm_set_u32(SEQ_LIST, R(31));
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        cr_cmp_u(ctx, 0, R(28), R(26));
        NV_R(29, gm_u32(R(28) + 0));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80194704u, OSDisableInterrupts_801B1140);
            R(0) = gm_u32(SEQ_LIST);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(28) + 0, R(31));
            } else {
                gm_set_u32(R(28) + 0, R(0));
            }
            gm_set_u32(SEQ_LIST, R(28));
            BL(0x80194724u, hle_OSRestoreInterrupts);
        }
        NV_R(28, R(29));
    }
    R(3) = R(27);
    BL(0x80194738u, hle_OSRestoreInterrupts);
    R(3) = R(26) + 20;
    BL(0x80194740u, hle_fn_80192C70);
    R(11) = R(1) + 32;
}

/* 0x80194760 fn_80194760 (by use) - SEQSetState: stop, play, play looped, pause; all notes off at a stop
   called by: fn_80174350, fn_80174560, fn_801747A0, fn_80174AF0, seq_run_audio_frame */
static void seq_set_state(GM_CTX) {
    I2_FN(0x80194760u);
    R(0) = R(4) - 1;
    NV_R(30, R(3));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    NV_R(31, R(4));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(3) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            BL(0x801947ACu, OSDisableInterrupts_801B1140);
            R(7) = R(30) + 9244;
            R(9) = 0;
            R(0) = 1;
            for (;;) {
                R(4) = gm_u16(R(30) + 8);
                cr_cmp_s(ctx, 0, (int32_t)R(9), (int32_t)R(4));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(5) = gm_u32(R(7) + 4);
                gm_set_u32(R(7) + 12, R(5));
                R(4) = gm_u32(R(7) + 24);
                gm_set_u32(R(7) + 28, R(4));
                R(8) = gm_u8(R(5) + 0);
                R(6) = R(8) & 0x7Fu;
                for (;;) {
                    R(4) = R(8) & 0x80u;
                    CR0(ctx, R(4));
                    if (CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                    R(4) = gm_u32(R(7) + 12);
                    R(5) = rotl32(R(6), 7) & 0xFFFFFF80u;
                    R(4) = R(4) + 1;
                    gm_set_u32(R(7) + 12, R(4));
                    R(8) = gm_u8(R(4) + 0);
                    R(4) = R(8) & 0x7Fu;
                    R(6) = R(5) + R(4);
                }
                R(5) = gm_u32(R(7) + 12);
                R(4) = rotl32(R(6), 16) & 0xFFFF0000u;
                R(9) = R(9) + 1;
                R(5) = R(5) + 1;
                gm_set_u32(R(7) + 12, R(5));
                gm_set_u32(R(7) + 32, R(4));
                gm_set_u32(R(7) + 36, R(0));
                R(7) = R(7) + 40;
            }
            gm_set_u32(R(30) + 12, R(4));
            BL(0x80194838u, hle_OSRestoreInterrupts);
        }
        R(0) = 0;
        gm_set_u32(R(30) + 16, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(4), 0x3u);
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(30) + 4, R(31));
                R(11) = R(1) + 48;
                return;
            }
        }
        NV_R(27, 0);
        NV_R(28, 123);
        NV_R(29, 0);
        for (;;) {
            BL(0x80194854u, OSDisableInterrupts_801B1140);
            R(0) = R(27) | 0xB0u;
            gm_set_u8(R(1) + 8, R(0));
            NV_R(26, R(3));
            R(3) = R(30) + 20;
            gm_set_u8(R(1) + 9, R(28));
            R(4) = R(1) + 8;
            gm_set_u8(R(1) + 10, R(29));
            BL(0x80194874u, hle_fn_80192D20);
            R(3) = R(26);
            BL(0x8019487Cu, hle_OSRestoreInterrupts);
            NV_R(27, R(27) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 16);
            if (!CR_BIT(ctx, 0)) {
                gm_set_u32(R(30) + 4, R(31));
                R(11) = R(1) + 48;
                return;
            }
            GM_LOOP();
        }
    }
    gm_set_u32(R(30) + 4, R(31));
    R(11) = R(1) + 48;
}

/* 0x801948B0 fn_801948B0 (by use) - SEQGetState
   called by: fn_80174560 */
static void seq_get_state(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
}

/* 0x801948C0 fn_801948C0 (by use) - SEQSetVolume
   called by: fn_80174CC0 */
static void seq_set_volume(GM_CTX) {
    R(3) = R(3) + 20;
    hle_fn_80192D70(ctx, base);
}


/* ================================================================== the game's sound unit */

/* 0x801948D0 fn_801948D0 (by use) - not the HOME Menu's: the destructor of the game's sound object at 0x8042A48C (gm_snd.c)
   called by: the table at 8032DFCC, fn_80194AB0, gm_snd.c */
static void snd_mgr_dtor(GM_CTX) {
    I2_FN(0x801948D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = VT_SND_MGR;
        gm_set_u32(R(3) + 0, R(4));
        R(0) = gm_u32(SND_MGR);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (CR_BIT(ctx, 2)) BL(0x80194910u, hle_fn_801949A0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8019491Cu, hle_fn_802BA330);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x8019492Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== entries (runtime/hle_funcs.txt) */
#define A(i) GM_ARG(i)
GM_HLE_INT (GetLayoutRect__Q36nw4hbm3lyt6LayoutCFv, A(0), 16) { layout_get_rect(GM_PASS); }
GM_HLE_INT (fn_80180090, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { layout_set_tag_processor(GM_PASS); }
GM_HLE_INT (fn_80180240, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { layout_build_pane(GM_PASS); }
GM_HLE_INT (fn_80180440, ctx->r[1] - 0x800, 0x800, A(0), 48, HBM2_BSS) { calc_texture_mtx(GM_PASS); }
GM_HLE_INT (fn_80180560, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { set_ind_tex_mtx(GM_PASS); }
GM_HLE_INT (fn_80180770, A(0), 4) { color_ctor(GM_PASS); }
GM_HLE_INT (fn_80180780, ctx->r[1] - 0x800, 0x800, A(0), MATERIAL_SIZE, HBM2_BSS) { material_ctor(GM_PASS); }
GM_HLE_INT (fn_80181910, ctx->r[1] - 0x800, 0x800, A(0), MATERIAL_SIZE, HBM2_BSS) { material_dtor(GM_PASS); }
GM_HLE_INT (fn_801819C0, ctx->r[1] - 0x800, 0x800, A(0), MATERIAL_SIZE, HBM2_BSS) { material_reserve_gx_mem(GM_PASS); }
GM_HLE_INT (fn_80182060, GM_NO_RANGE) { material_tex_srt_ary(GM_PASS); }
GM_HLE_INT (fn_80182080, GM_NO_RANGE) { material_tex_coord_gen_ary(GM_PASS); }
GM_HLE_INT (fn_801820A0, GM_NO_RANGE) { material_ind_tex_srt_ary(GM_PASS); }
GM_HLE_INT (fn_80182100, ctx->r[1] - 0x800, 0x800, A(0), MATERIAL_SIZE, HBM2_BSS) { material_set_texture_num(GM_PASS); }
GM_HLE_INT (fn_80182190, A(0), MATERIAL_SIZE) { material_set_tex_coord_gen_num(GM_PASS); }
GM_HLE_INT (fn_801822F0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { material_set_texture_pal(GM_PASS); }
GM_HLE_INT (fn_80182380, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { material_set_texture_obj(GM_PASS); }
GM_HLE_INT (fn_801823E0, A(0), MATERIAL_SIZE) { material_set_color_element(GM_PASS); }
GM_HLE_INT (fn_801825A0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { material_setup_gx(GM_PASS); }
GM_HLE_INT (fn_801833C0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { material_bind_animation(GM_PASS); }
GM_HLE_INT (fn_801833E0, ctx->r[1] - 0x800, 0x800, A(0), MATERIAL_SIZE, HBM2_BSS) { material_unbind_animation(GM_PASS); }
GM_HLE_INT (fn_80183460, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { material_unbind_all_animation(GM_PASS); }
GM_HLE_INT (fn_80183480, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { material_animate(GM_PASS); }
GM_HLE_INT (fn_80183500, ctx->r[1] - 0x800, 0x800, A(0), MATERIAL_SIZE, HBM2_BSS) { material_add_animation_link(GM_PASS); }
GM_HLE_INT (fn_80183540, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { material_find_animation_link(GM_PASS); }
GM_HLE_INT (fn_80183550, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { material_set_animation_enable(GM_PASS); }
GM_HLE_INT (fn_801835A0, ctx->r[1] - 0x800, 0x800, A(0), 8, HBM2_BSS) { get_texture_size(GM_PASS); }
GM_HLE_INT (fn_801836B0, ctx->r[1] - 0x800, 0x800, A(0), PANE_SIZE, HBM2_BSS) { pane_ctor(GM_PASS); }
GM_HLE_INT (fn_801837D0, ctx->r[1] - 0x800, 0x800, A(0), PANE_SIZE, HBM2_BSS) { pane_dtor(GM_PASS); }
GM_HLE_INT (fn_80183910, ctx->r[1] - 0x800, 0x800, A(0), PANE_SIZE, A(1), PANE_SIZE, HBM2_BSS) { pane_append_child(GM_PASS); }
GM_HLE_INT (fn_80183960, ctx->r[1] - 0x800, 0x800, A(0), 16, HBM2_BSS) { pane_get_rect(GM_PASS); }
GM_HLE_INT (fn_80183A30, A(0), 4) { pane_get_vtx_color(GM_PASS); }
GM_HLE_INT (fn_80183A40, GM_NO_RANGE) { pane_set_vtx_color(GM_PASS); }
GM_HLE_INT (fn_80183A50, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_get_color_element(GM_PASS); }
GM_HLE_INT (fn_80183A80, ctx->r[1] - 0x800, 0x800, A(0), PANE_SIZE, HBM2_BSS) { pane_set_color_element(GM_PASS); }
GM_HLE_INT (fn_80183AB0, GM_NO_RANGE) { pane_get_vtx_color_element(GM_PASS); }
GM_HLE_INT (fn_80183AC0, GM_NO_RANGE) { pane_set_vtx_color_element(GM_PASS); }
GM_HLE_INT (fn_80183AD0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_find_pane(GM_PASS); }
GM_HLE_INT (fn_80183B80, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_find_material(GM_PASS); }
GM_HLE_INT (fn_80183C40, ctx->r[1] - 0x800, 0x800, A(0), PANE_SIZE, HBM2_BSS) { pane_calculate_mtx(GM_PASS); }
GM_HLE_INT (fn_80183F40, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_draw(GM_PASS); }
GM_HLE_INT (fn_80183FD0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_draw_self(GM_PASS); }
GM_HLE_INT (fn_80184050, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_animate(GM_PASS); }
GM_HLE_INT (fn_801840E0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_animate_self(GM_PASS); }
GM_HLE_INT (fn_801841A0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_bind_animation(GM_PASS); }
GM_HLE_INT (fn_801841C0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_unbind_animation(GM_PASS); }
GM_HLE_INT (fn_80184250, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_unbind_all_animation(GM_PASS); }
GM_HLE_INT (fn_80184270, ctx->r[1] - 0x800, 0x800, A(0), PANE_SIZE, HBM2_BSS) { pane_unbind_animation_self(GM_PASS); }
GM_HLE_INT (fn_80184310, ctx->r[1] - 0x800, 0x800, A(0), PANE_SIZE, HBM2_BSS) { pane_add_animation_link(GM_PASS); }
GM_HLE_INT (fn_80184350, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_find_animation_link(GM_PASS); }
GM_HLE_INT (fn_801843D0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_set_animation_enable(GM_PASS); }
GM_HLE_INT (fn_80184490, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { pane_load_mtx(GM_PASS); }
GM_HLE_INT (fn_801845A0, ctx->r[1] - 0x800, 0x800) { pane_get_vtx_pos(GM_PASS); }
GM_HLE_INT (fn_80184680, GM_NO_RANGE) { pane_get_material(GM_PASS); }
GM_HLE_INT (fn_80184690, HBM2_BSS) { pane_static_init(GM_PASS); }
GM_HLE_INT (fn_801846A0, ctx->r[1] - 0x800, 0x800, A(0), PICTURE_SIZE, HBM2_BSS) { picture_ctor(GM_PASS); }
GM_HLE_INT (fn_801847D0, ctx->r[1] - 0x800, 0x800, A(0), PICTURE_SIZE, HBM2_BSS) { picture_dtor(GM_PASS); }
GM_HLE_INT (fn_801848A0, ctx->r[1] - 0x800, 0x800, A(0), PICTURE_SIZE, HBM2_BSS) { picture_append_pal(GM_PASS); }
GM_HLE_INT (fn_801848F0, ctx->r[1] - 0x800, 0x800, A(0), PICTURE_SIZE, HBM2_BSS) { picture_append_obj(GM_PASS); }
GM_HLE_INT (fn_80184A60, A(0), 4) { picture_get_vtx_color(GM_PASS); }
GM_HLE_INT (fn_80184A80, A(0), PICTURE_SIZE) { picture_set_vtx_color(GM_PASS); }
GM_HLE_INT (fn_80184AB0, GM_NO_RANGE) { picture_get_vtx_color_element(GM_PASS); }
GM_HLE_INT (fn_80184AD0, A(0), PICTURE_SIZE) { picture_set_vtx_color_element(GM_PASS); }
GM_HLE_INT (fn_80184AF0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { picture_draw_self(GM_PASS); }
GM_HLE_INT (fn_80184BD0, GM_NO_RANGE) { picture_rtti(GM_PASS); }
GM_HLE_INT (fn_80184BE0, HBM2_BSS) { picture_static_init(GM_PASS); }
GM_HLE_INT (fn_80184C00, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { resource_accessor_dtor(GM_PASS); }
GM_HLE_INT (fn_80184C40, A(0), 4) { resource_accessor_ctor(GM_PASS); }
GM_HLE_INT (fn_80184C50, GM_NO_RANGE) { resource_accessor_get_font(GM_PASS); }
GM_HLE_INT (fn_80184C60, ctx->r[1] - 0x800, 0x800, A(0), TEXTBOX_SIZE, HBM2_BSS) { textbox_ctor(GM_PASS); }
GM_HLE_INT (fn_80184F20, ctx->r[1] - 0x800, 0x800, A(0), TEXTBOX_SIZE, HBM2_BSS) { textbox_dtor(GM_PASS); }
GM_HLE_INT (fn_801850B0, A(0), 4) { textbox_get_vtx_color(GM_PASS); }
GM_HLE_INT (fn_801850D0, ctx->r[1] - 0x800, 0x800, A(0), TEXTBOX_SIZE) { textbox_set_vtx_color(GM_PASS); }
GM_HLE_INT (fn_80185110, GM_NO_RANGE) { textbox_get_vtx_color_element(GM_PASS); }
GM_HLE_INT (fn_80185130, A(0), TEXTBOX_SIZE) { textbox_set_vtx_color_element(GM_PASS); }
GM_HLE_INT (fn_80185150, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { textbox_draw_self(GM_PASS); }
GM_HLE_INT (fn_80185870, ctx->r[1] - 0x800, 0x800, A(0), 16, HBM2_BSS) { text_calc_line_rect(GM_PASS); }
GM_HLE_INT (fn_80185CC0, ctx->r[1] - 0x800, 0x800, A(0), TEXTBOX_SIZE, HBM2_BSS) { textbox_alloc_string(GM_PASS); }
GM_HLE_INT (fn_80185D40, ctx->r[1] - 0x800, 0x800, A(0), TEXTBOX_SIZE, HBM2_BSS) { textbox_free_string(GM_PASS); }
GM_HLE_INT (fn_80185D90, ctx->r[1] - 0x800, 0x800, A(0), TEXTBOX_SIZE, HBM2_BSS) { textbox_set_string(GM_PASS); }
GM_HLE_INT (fn_80185E00, ctx->r[1] - 0x800, 0x800, A(0), TEXTBOX_SIZE, HBM2_BSS) { textbox_set_string_len(GM_PASS); }
GM_HLE_INT (fn_80185ED0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { font_dtor(GM_PASS); }
GM_HLE_INT (fn_80185F10, ctx->r[1] - 0x800, 0x800, A(0), 16, HBM2_BSS) { text_calc_string_rect(GM_PASS); }
GM_HLE_INT (fn_80186080, GM_NO_RANGE) { textbox_rtti(GM_PASS); }
GM_HLE_INT (fn_80186090, HBM2_BSS) { textbox_static_init(GM_PASS); }
GM_HLE_INT (fn_801860B0, ctx->r[1] - 0x800, 0x800, A(0), WINDOW_SIZE, HBM2_BSS) { window_ctor(GM_PASS); }
GM_HLE_INT (fn_801862C0, ctx->r[1] - 0x800, 0x800, A(0), WINDOW_SIZE, HBM2_BSS) { window_dtor(GM_PASS); }
GM_HLE_INT (fn_80186410, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_find_material(GM_PASS); }
GM_HLE_INT (fn_80186510, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_find_animation_link(GM_PASS); }
GM_HLE_INT (fn_801865C0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_set_animation_enable(GM_PASS); }
GM_HLE_INT (fn_80186660, A(0), 4) { window_get_vtx_color(GM_PASS); }
GM_HLE_INT (fn_80186680, A(0), WINDOW_SIZE) { window_set_vtx_color(GM_PASS); }
GM_HLE_INT (fn_801866B0, GM_NO_RANGE) { window_get_vtx_color_element(GM_PASS); }
GM_HLE_INT (fn_801866D0, A(0), WINDOW_SIZE) { window_set_vtx_color_element(GM_PASS); }
GM_HLE_INT (fn_801866F0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_draw_self(GM_PASS); }
GM_HLE_INT (fn_80186830, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_animate_self(GM_PASS); }
GM_HLE_INT (fn_801868C0, ctx->r[1] - 0x800, 0x800, A(0), WINDOW_SIZE, HBM2_BSS) { window_unbind_animation_self(GM_PASS); }
GM_HLE_INT (fn_80186950, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_draw_content(GM_PASS); }
GM_HLE_INT (fn_80186A60, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_draw_frame(GM_PASS); }
GM_HLE_INT (fn_80187040, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_draw_frame4(GM_PASS); }
GM_HLE_INT (fn_80187710, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_draw_frame8(GM_PASS); }
GM_HLE_INT (fn_80188440, ctx->r[1] - 0x800, 0x800, A(0), 16, HBM2_BSS) { window_frame_size(GM_PASS); }
GM_HLE_INT (fn_80188540, GM_NO_RANGE) { window_get_frame_material(GM_PASS); }
GM_HLE_INT (fn_80188570, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { window_get_content_material(GM_PASS); }
GM_HLE_INT (fn_80188580, GM_NO_RANGE) { window_rtti(GM_PASS); }
GM_HLE_INT (fn_80188590, HBM2_BSS) { window_static_init(GM_PASS); }
GM_HLE_INT (fn_801885B0, ctx->r[1] - 0x800, 0x800) { sin_fidx(GM_PASS); }
GM_HLE_INT (fn_80188630, ctx->r[1] - 0x800, 0x800) { cos_fidx(GM_PASS); }
GM_HLE_INT (fn_801886A0, ctx->r[1] - 0x800, 0x800) { atan2_fidx(GM_PASS); }
GM_HLE_INT (fn_80188860, GM_NO_RANGE) { is_valid_binary_file(GM_PASS); }
GM_HLE_INT (fn_801888E0, A(0), 4) { read_char_utf8(GM_PASS); }
GM_HLE_INT (fn_80188960, A(0), 4) { read_char_utf16(GM_PASS); }
GM_HLE_INT (fn_80188980, A(0), 4) { read_char_cp1252(GM_PASS); }
GM_HLE_INT (fn_801889A0, A(0), 4) { read_char_sjis(GM_PASS); }
GM_HLE_INT (fn_80188A00, ctx->r[1] - 0x800, 0x800, A(0), CHARWRITER_SIZE, HBM2_BSS) { char_writer_ctor(GM_PASS); }
GM_HLE_INT (fn_80188D90, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { char_writer_dtor(GM_PASS); }
GM_HLE_INT (fn_80188DD0, A(0), CHARWRITER_SIZE) { char_writer_set_font(GM_PASS); }
GM_HLE_INT (fn_80188DE0, GM_NO_RANGE) { char_writer_get_font(GM_PASS); }
GM_HLE_INT (fn_80188DF0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { char_writer_setup_gx(GM_PASS); }
GM_HLE_INT (fn_80189740, A(0), CHARWRITER_SIZE) { char_writer_set_color_mapping(GM_PASS); }
GM_HLE_INT (fn_80189790, A(0), CHARWRITER_SIZE) { char_writer_set_gradation(GM_PASS); }
GM_HLE_INT (fn_801898E0, A(0), CHARWRITER_SIZE) { char_writer_set_text_color(GM_PASS); }
GM_HLE_INT (fn_80189A60, GM_NO_RANGE) { char_writer_get_scale_h(GM_PASS); }
GM_HLE_INT (fn_80189A70, GM_NO_RANGE) { char_writer_get_scale_v(GM_PASS); }
GM_HLE_INT (fn_80189A80, ctx->r[1] - 0x800, 0x800, A(0), CHARWRITER_SIZE, HBM2_BSS) { char_writer_set_font_size(GM_PASS); }
GM_HLE_INT (fn_80189B50, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { char_writer_get_font_width(GM_PASS); }
GM_HLE_INT (fn_80189BC0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { char_writer_get_font_height(GM_PASS); }
GM_HLE_INT (fn_80189C30, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { char_writer_get_font_ascent(GM_PASS); }
GM_HLE_INT (fn_80189CA0, GM_NO_RANGE) { char_writer_is_width_fixed(GM_PASS); }
GM_HLE_INT (fn_80189CB0, GM_NO_RANGE) { char_writer_get_fixed_width(GM_PASS); }
GM_HLE_INT (fn_80189CC0, ctx->r[1] - 0x800, 0x800, A(0), CHARWRITER_SIZE, HBM2_BSS) { char_writer_print(GM_PASS); }
GM_HLE_INT (fn_80189E00, A(0), CHARWRITER_SIZE) { char_writer_set_cursor(GM_PASS); }
GM_HLE_INT (fn_80189E10, A(0), CHARWRITER_SIZE) { char_writer_set_cursor_x(GM_PASS); }
GM_HLE_INT (fn_80189E20, A(0), CHARWRITER_SIZE) { char_writer_set_cursor_y(GM_PASS); }
GM_HLE_INT (fn_80189E30, A(0), CHARWRITER_SIZE) { char_writer_move_cursor_x(GM_PASS); }
GM_HLE_INT (fn_80189E40, A(0), CHARWRITER_SIZE) { char_writer_move_cursor_y(GM_PASS); }
GM_HLE_INT (fn_80189E50, GM_NO_RANGE) { char_writer_get_cursor_x(GM_PASS); }
GM_HLE_INT (fn_80189E60, GM_NO_RANGE) { char_writer_get_cursor_y(GM_PASS); }
GM_HLE_INT (fn_80189E70, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { char_writer_print_glyph(GM_PASS); }
GM_HLE_INT (fn_8018A100, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { char_writer_setup_gx_mapping(GM_PASS); }
GM_HLE_INT (fn_8018A400, A(0), FONT_SIZE) { font_init_reader(GM_PASS); }
GM_HLE_INT (fn_8018A4B0, ctx->r[1] - 0x800, 0x800, A(0), 12, HBM2_BSS) { link_list_dtor(GM_PASS); }
GM_HLE_INT (fn_8018A540, A(0), 12) { link_list_erase(GM_PASS); }
GM_HLE_INT (fn_8018A590, A(0), 12, A(2), 8) { link_list_insert(GM_PASS); }
GM_HLE_INT (fn_8018A5C0, A(0), 12) { mem_init_list(GM_PASS); }
GM_HLE_INT (MEMAppendListObject, A(0), 12) { mem_append_list_object(GM_PASS); }
GM_HLE_INT (fn_8018A650, A(0), 12) { mem_remove_list_object(GM_PASS); }
GM_HLE_INT (MEMGetNextListObject, GM_NO_RANGE) { mem_get_next_list_object(GM_PASS); }
GM_HLE_INT (fn_8018A6E0, GM_NO_RANGE) { mem_get_nth_list_object(GM_PASS); }
GM_HLE_INT (fn_8018A730, ctx->r[1] - 0x800, 0x800, A(0), FONT_SIZE, HBM2_BSS) { res_font_ctor(GM_PASS); }
GM_HLE_INT (fn_8018A770, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { res_font_dtor(GM_PASS); }
GM_HLE_INT (fn_8018A7D0, ctx->r[1] - 0x800, 0x800, A(0), FONT_SIZE, HBM2_BSS) { res_font_set_resource(GM_PASS); }
GM_HLE_INT (fn_8018A920, GM_NO_RANGE) { res_font_rebuild(GM_PASS); }
GM_HLE_INT (fn_8018AA30, A(0), FONT_SIZE) { res_font_base_ctor(GM_PASS); }
GM_HLE_INT (fn_8018AA80, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { res_font_base_dtor(GM_PASS); }
GM_HLE_INT (fn_8018AAC0, A(0), FONT_SIZE) { res_font_set_buffer(GM_PASS); }
GM_HLE_INT (fn_8018AAD0, GM_NO_RANGE) { res_font_get_width(GM_PASS); }
GM_HLE_INT (fn_8018AAE0, GM_NO_RANGE) { res_font_get_height(GM_PASS); }
GM_HLE_INT (fn_8018AAF0, GM_NO_RANGE) { res_font_get_ascent(GM_PASS); }
GM_HLE_INT (fn_8018AB00, GM_NO_RANGE) { res_font_get_descent(GM_PASS); }
GM_HLE_INT (fn_8018AB20, GM_NO_RANGE) { res_font_get_baseline(GM_PASS); }
GM_HLE_INT (fn_8018AB40, GM_NO_RANGE) { res_font_get_cell_height(GM_PASS); }
GM_HLE_INT (fn_8018AB50, GM_NO_RANGE) { res_font_get_cell_width(GM_PASS); }
GM_HLE_INT (fn_8018AB60, GM_NO_RANGE) { res_font_get_max_char_width(GM_PASS); }
GM_HLE_INT (fn_8018AB70, GM_NO_RANGE) { res_font_get_type(GM_PASS); }
GM_HLE_INT (fn_8018AB80, GM_NO_RANGE) { res_font_get_texture_format(GM_PASS); }
GM_HLE_INT (fn_8018AB90, GM_NO_RANGE) { res_font_get_line_feed(GM_PASS); }
GM_HLE_INT (fn_8018ABA0, GM_NO_RANGE) { res_font_get_default_widths(GM_PASS); }
GM_HLE_INT (fn_8018ABC0, GM_NO_RANGE) { res_font_set_default_widths(GM_PASS); }
GM_HLE_INT (fn_8018ABE0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { res_font_set_alternate_char(GM_PASS); }
GM_HLE_INT (fn_8018AC80, GM_NO_RANGE) { res_font_set_line_feed(GM_PASS); }
GM_HLE_INT (fn_8018AC90, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { res_font_get_char_width(GM_PASS); }
GM_HLE_INT (fn_8018ACE0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { res_font_get_char_widths(GM_PASS); }
GM_HLE_INT (fn_8018ADE0, ctx->r[1] - 0x800, 0x800, A(1), 20, HBM2_BSS) { res_font_get_glyph(GM_PASS); }
GM_HLE_INT (fn_8018AE90, GM_NO_RANGE) { res_font_get_encoding(GM_PASS); }
GM_HLE_INT (fn_8018AEA0, GM_NO_RANGE) { res_font_find_glyph_index(GM_PASS); }
GM_HLE_INT (fn_8018AF70, ctx->r[1] - 0x800, 0x800, A(1), 20) { res_font_get_glyph_from_index(GM_PASS); }
GM_HLE_INT (fn_8018B080, A(0), 4) { tag_processor_c_ctor(GM_PASS); }
GM_HLE_INT (fn_8018B090, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { tag_processor_c_dtor(GM_PASS); }
GM_HLE_INT (fn_8018B0D0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { tag_processor_c_process(GM_PASS); }
GM_HLE_INT (fn_8018B230, ctx->r[1] - 0x800, 0x800, A(1), 16, HBM2_BSS) { tag_processor_c_calc_rect(GM_PASS); }
GM_HLE_INT (fn_8018B5E0, A(0), 4) { tag_processor_w_ctor(GM_PASS); }
GM_HLE_INT (fn_8018B5F0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { tag_processor_w_dtor(GM_PASS); }
GM_HLE_INT (fn_8018B630, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { tag_processor_w_process(GM_PASS); }
GM_HLE_INT (fn_8018B790, ctx->r[1] - 0x800, 0x800, A(1), 16, HBM2_BSS) { tag_processor_w_calc_rect(GM_PASS); }
GM_HLE_INT (fn_8018BCA0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { text_writer_c_get_line_height(GM_PASS); }
GM_HLE_INT (fn_8018BD80, GM_NO_RANGE) { text_writer_c_get_tab_width(GM_PASS); }
GM_HLE_INT (fn_8018E500, ctx->r[1] - 0x800, 0x800, A(0), TEXTWRITER_SIZE, HBM2_BSS) { text_writer_ctor(GM_PASS); }
GM_HLE_INT (fn_8018E560, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { text_writer_dtor(GM_PASS); }
GM_HLE_INT (fn_8018E660, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { text_writer_get_line_height(GM_PASS); }
GM_HLE_INT (fn_8018E6F0, A(0), TEXTWRITER_SIZE) { text_writer_set_line_space(GM_PASS); }
GM_HLE_INT (fn_8018E700, A(0), TEXTWRITER_SIZE) { text_writer_set_char_space(GM_PASS); }
GM_HLE_INT (fn_8018E720, GM_NO_RANGE) { text_writer_get_char_space(GM_PASS); }
GM_HLE_INT (fn_8018E740, GM_NO_RANGE) { text_writer_get_tab_width(GM_PASS); }
GM_HLE_INT (fn_8018E770, A(0), TEXTWRITER_SIZE) { text_writer_set_tag_processor(GM_PASS); }
GM_HLE_INT (fn_8018E790, GM_NO_RANGE) { text_writer_get_tag_processor(GM_PASS); }
GM_HLE_INT (fn_8018FA40, ctx->r[1] - 0x800, 0x800, A(0), TEXTWRITER_SIZE, HBM2_BSS) { text_writer_print_len(GM_PASS); }
GM_HLE_INT (fn_8018FBA0, ctx->r[1] - 0x800, 0x800, A(0), TEXTWRITER_SIZE, HBM2_BSS) { text_writer_print(GM_PASS); }
GM_HLE_INT (fn_8018FF00, ctx->r[1] - 0x800, 0x800, A(1), 16, HBM2_BSS) { text_writer_calc_line_rect(GM_PASS); }
GM_HLE_INT (fn_80190300, ctx->r[1] - 0x800, 0x800, A(1), 16, HBM2_BSS) { text_writer_calc_string_rect(GM_PASS); }
GM_HLE_INT (fn_80190420, ctx->r[1] - 0x800, 0x800, A(0), TEXTWRITER_SIZE, HBM2_BSS) { text_writer_print_impl(GM_PASS); }
GM_HLE_INT (fn_801909F0, ctx->r[1] - 0x800, 0x800, A(0), TEXTWRITER_SIZE, HBM2_BSS) { text_writer_adjust_cursor(GM_PASS); }
GM_HLE_INT (fn_80190F00, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { tag_processor_static_init(GM_PASS); }
GM_HLE_INT (fn_80190FB0, A(0), 100) { mix_set_pan(GM_PASS); }
GM_HLE_INT (fn_80191050, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { mix_init(GM_PASS); }
GM_HLE_INT (SetTRKConnected, HBM2_BSS) { mix_set_sound_mode(GM_PASS); }
GM_HLE_INT (fn_80191260, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { mix_init_channel(GM_PASS); }
GM_HLE_INT (fn_80191BB0, HBM2_BSS) { mix_release_channel(GM_PASS); }
GM_HLE_INT (fn_80191BE0, HBM2_BSS) { mix_set_input(GM_PASS); }
GM_HLE_INT (fn_80191C20, HBM2_BSS) { mix_set_aux_a(GM_PASS); }
GM_HLE_INT (fn_80191C60, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { mix_set_pan_checked(GM_PASS); }
GM_HLE_INT (fn_80191CE0, HBM2_BSS) { mix_set_fader(GM_PASS); }
GM_HLE_INT (fn_80191D20, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { mix_update_settings(GM_PASS); }
GM_HLE_INT (fn_80192820, HBM2_BSS) { syn_voice_map_add(GM_PASS); }
GM_HLE_INT (fn_80192880, GM_NO_RANGE) { syn_voice_map_get(GM_PASS); }
GM_HLE_INT (fn_801928A0, HBM2_BSS) { syn_voice_map_remove_syn(GM_PASS); }
GM_HLE_INT (fn_801928D0, HBM2_BSS) { syn_voice_map_remove_ax(GM_PASS); }
GM_HLE_INT (fn_80192900, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { syn_unlink(GM_PASS); }
GM_HLE_INT (fn_80192990, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { syn_init(GM_PASS); }
GM_HLE_INT (fn_80192A70, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { syn_run_audio_frame(GM_PASS); }
GM_HLE_INT (fn_80192AE0, ctx->r[1] - 0x800, 0x800, A(0), SYN_SIZE, HBM2_BSS) { syn_init_synth(GM_PASS); }
GM_HLE_INT (fn_80192C70, ctx->r[1] - 0x800, 0x800, A(0), SYN_SIZE, HBM2_BSS) { syn_quit_synth(GM_PASS); }
GM_HLE_INT (fn_80192D20, A(0), SYN_SIZE) { syn_midi_input(GM_PASS); }
GM_HLE_INT (fn_80192D70, A(0), SYN_SIZE) { syn_set_master_volume(GM_PASS); }
GM_HLE_INT (fn_80192D80, A(0), SYN_SIZE) { syn_reset_controllers(GM_PASS); }
GM_HLE_INT (fn_80192E60, ctx->r[1] - 0x800, 0x800, A(0), SYN_SIZE, HBM2_BSS) { syn_note_on(GM_PASS); }
GM_HLE_INT (fn_80193090, ctx->r[1] - 0x800, 0x800, A(0), SYN_SIZE, HBM2_BSS) { syn_midi_message(GM_PASS); }
GM_HLE_INT (fn_801931B0, ctx->r[1] - 0x800, 0x800, A(0), SYN_SIZE, HBM2_BSS) { syn_run_input_buffer(GM_PASS); }
GM_HLE_INT (fn_80193220, ctx->r[1] - 0x800, 0x800, A(0), SYN_VOICE_SIZE, HBM2_BSS) { syn_setup_envelope(GM_PASS); }
GM_HLE_INT (fn_801934F0, A(0), SYN_VOICE_SIZE) { syn_run_envelope(GM_PASS); }
GM_HLE_INT (fn_80193600, A(0), SYN_VOICE_SIZE) { syn_setup_volume(GM_PASS); }
GM_HLE_INT (fn_80193630, A(0), SYN_VOICE_SIZE) { syn_setup_pan(GM_PASS); }
GM_HLE_INT (fn_80193650, GM_NO_RANGE) { syn_get_input(GM_PASS); }
GM_HLE_INT (fn_80193670, GM_NO_RANGE) { syn_get_fader(GM_PASS); }
GM_HLE_INT (fn_801936A0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { syn_update_mix(GM_PASS); }
GM_HLE_INT (fn_80193740, GM_NO_RANGE) { syn_get_relative_pitch(GM_PASS); }
GM_HLE_INT (fn_80193850, ctx->r[1] - 0x800, 0x800, A(0), SYN_VOICE_SIZE) { syn_setup_pitch(GM_PASS); }
GM_HLE_INT (fn_801938C0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { syn_setup_src(GM_PASS); }
GM_HLE_INT (fn_80193960, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { syn_update_src(GM_PASS); }
GM_HLE_INT (fn_801939C0, A(0), SYN_VOICE_SIZE) { syn_setup_adpcm(GM_PASS); }
GM_HLE_INT (fn_80193BE0, A(0), SYN_VOICE_SIZE) { syn_setup_pcm16(GM_PASS); }
GM_HLE_INT (fn_80193CF0, A(0), SYN_VOICE_SIZE) { syn_setup_pcm8(GM_PASS); }
GM_HLE_INT (fn_80193E00, ctx->r[1] - 0x800, 0x800, A(0), SYN_VOICE_SIZE, HBM2_BSS) { syn_setup_sample(GM_PASS); }
GM_HLE_INT (fn_80193E40, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { syn_voice_dropped(GM_PASS); }
GM_HLE_INT (fn_80193EF0, A(0), SYN_VOICE_SIZE) { syn_voice_release(GM_PASS); }
GM_HLE_INT (fn_80193F00, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { syn_service_voice(GM_PASS); }
GM_HLE_INT (fn_80193FF0, ctx->r[1] - 0x800, 0x800, A(0), SYN_SIZE, A(1), 40, HBM2_BSS) { seq_track_event(GM_PASS); }
GM_HLE_INT (fn_801942C0, ctx->r[1] - 0x800, 0x800, A(0), SEQ_SIZE, HBM2_BSS) { seq_init_tracks(GM_PASS); }
GM_HLE_INT (fn_801943E0, ctx->r[1] - 0x800, 0x800, A(0), SEQ_SIZE, HBM2_BSS) { seq_read_header(GM_PASS); }
GM_HLE_INT (fn_80194470, HBM2_BSS) { seq_init(GM_PASS); }
GM_HLE_INT (fn_801944A0, ctx->r[1] - 0x800, 0x800, HBM2_BSS) { seq_run_audio_frame(GM_PASS); }
GM_HLE_INT (fn_80194630, ctx->r[1] - 0x800, 0x800, A(0), SEQ_SIZE, HBM2_BSS) { seq_add_sequence(GM_PASS); }
GM_HLE_INT (fn_801946C0, ctx->r[1] - 0x800, 0x800, A(0), SEQ_SIZE, HBM2_BSS) { seq_remove_sequence(GM_PASS); }
GM_HLE_INT (fn_80194760, ctx->r[1] - 0x800, 0x800, A(0), SEQ_SIZE, HBM2_BSS) { seq_set_state(GM_PASS); }
GM_HLE_INT (fn_801948B0, GM_NO_RANGE) { seq_get_state(GM_PASS); }
GM_HLE_INT (fn_801948C0, ctx->r[1] - 0x800, 0x800, A(0), SEQ_SIZE, HBM2_BSS) { seq_set_volume(GM_PASS); }
GM_HLE_INT (fn_801948D0, ctx->r[1] - 0x800, 0x800, A(0), 4, HBM2_BSS) { snd_mgr_dtor(GM_PASS); }
