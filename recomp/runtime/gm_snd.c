/* gm_snd.c - the game's sound in the main program (0x80194950-0x8019F0B0): SndAudioMgr (the sound
 * archive, the players, the system sounds), SndSceneMgr (the scenes' sound and music state),
 * NMSndObjectBase and its objects SndObjctPly / SndObjctEmy / SndObjctCmn* (the 3D sound sources
 * of the players, the enemies and the map), Snd2DCalc (a 2D position -> volume / pan), and the
 * BGM helpers around them (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-sound.md).
 * The port's hooks in the range stay where they are (SndAudioMgr::startSystemSe, fn_8019CC70:
 * rt_lyt.c ...).
 *
 * Names: the symbol map's (config/symbols.txt) where it has them; the rest by address
 * (snd_<5 hex>), each with what it calls. Data addresses are #defines named from the symbol map,
 * the vtables by their functions' class, the strings by their text, the rest D_<address> with
 * their section; float constants from the DOL as F_<value> (D_ for doubles). Field offsets stay
 * numbers.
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
#define D_800000F8                           0x800000F8u /* (by use) */
#define FN_80069A00                          0x80069A00u /* fn_80069A00 (a function) */
#define FN_801965D0                          0x801965D0u /* fn_801965D0 (a function) */
#define FN_80196EA0                          0x80196EA0u /* fn_80196EA0 (a function) */
#define D_802F5FA0                           0x802F5FA0u /* (.rodata) */
#define D_802F6530                           0x802F6530u /* (.rodata) */
#define D_802F6610                           0x802F6610u /* (.rodata) */
#define D_802F66F0                           0x802F66F0u /* (.rodata) */
#define D_802F67D8                           0x802F67D8u /* (.rodata) */
#define D_802F68C0                           0x802F68C0u /* (.rodata) */
#define D_802F69A8                           0x802F69A8u /* (.rodata) */
#define JT_8032DED0                          0x8032DED0u /* a jump table */
#define VT_8032DEF0                          0x8032DEF0u /* a vtable (its functions unnamed) */
#define VT_8032DFC4                          0x8032DFC4u /* a vtable (its functions unnamed) */
#define VT_NW4R_SND_SOUNDACTOR               0x8032DFD0u /* the vtable of nw4r::snd::SoundActor (by its functions) */
#define VT_8032DFF0                          0x8032DFF0u /* a vtable (its functions unnamed) */
#define STR_8032E0B0                         0x8032E0B0u /* "PLAYER_SE_PLY_JUMP" */
#define VT_8032E0C8                          0x8032E0C8u /* a vtable (its functions unnamed) */
#define JT_8032E0D8                          0x8032E0D8u /* a jump table */
#define STR_8032E12C                         0x8032E12Cu /* "/Sound/wii_mj2d_sound.brsar" */
#define JT_8032E148                          0x8032E148u /* a jump table */
#define JT_8032E184                          0x8032E184u /* a jump table */
#define JT_8032E1C4                          0x8032E1C4u /* a jump table */
#define JT_8032E240                          0x8032E240u /* a jump table */
#define VT_8032E27C                          0x8032E27Cu /* a vtable (its functions unnamed) */
#define VT_8032E288                          0x8032E288u /* a vtable (its functions unnamed) */
#define D_80429498                           0x80429498u /* (.sdata) */
#define SND_AUDIO_MGR_S_INSTANCE             0x8042A488u /* SndAudioMgr::sInstance */
#define D_8042A48C                           0x8042A48Cu /* (.sbss) */
#define D_8042A490                           0x8042A490u /* (.sbss) */
#define D_8042A494                           0x8042A494u /* (.sbss) */
#define D_8042A498                           0x8042A498u /* (.sbss) */
#define D_8042A49C                           0x8042A49Cu /* (.sbss) */
#define D_8042A4A0                           0x8042A4A0u /* (.sbss) */
#define D_8042A4A4                           0x8042A4A4u /* (.sbss) */
#define SND_SCENE_MGR_S_INSTANCE             0x8042A4A8u /* SndSceneMgr::sInstance */
#define D_8042A4AC                           0x8042A4ACu /* (.sbss) */
#define D_8042A4B0                           0x8042A4B0u /* (.sbss) */
#define D_8042A4B4                           0x8042A4B4u /* (.sbss) */
#define STR_8042DDB0                         0x8042DDB0u /* "C0" */
#define STR_8042DDB8                         0x8042DDB8u /* "C0" */
#define STR_8042DDF8                         0x8042DDF8u /* "C0" */
#define STR_8042DE38                         0x8042DE38u /* "C0" */
#define D_88888889                           0x88888889u /* (by use) */

/* ---- float constants (.sdata2) */
#define F_1_DD98                             0x8042DD98u /* 1.0 */
#define F_0_DD9C                             0x8042DD9Cu /* 0.0 */
#define F_0_3_DDA0                           0x8042DDA0u /* 0.30000001192092896 */
#define F_0_2_DDA4                           0x8042DDA4u /* 0.20000000298023224 */
#define F_1_0011                             0x8042DDA8u /* 1.001099944114685 */
#define F_400                                0x8042DDC0u /* 400.0 */
#define F_0_6_DDC4                           0x8042DDC4u /* 0.6000000238418579 */
#define F_1_DDC8                             0x8042DDC8u /* 1.0 */
#define F_0_DDCC                             0x8042DDCCu /* 0.0 */
#define F_1_DDD0                             0x8042DDD0u /* 1.0 */
#define F_0_DDD4                             0x8042DDD4u /* 0.0 */
#define F_1_DDD8                             0x8042DDD8u /* 1.0 */
#define F_0_DDDC                             0x8042DDDCu /* 0.0 */
#define F_3_DDE0                             0x8042DDE0u /* 3.0 */
#define F_1_5_DDE4                           0x8042DDE4u /* 1.5 */
#define F_0_4_DDE8                           0x8042DDE8u /* 0.4000000059604645 */
#define F_127_DDF0                           0x8042DDF0u /* 127.0 */
#define F_1_DE00                             0x8042DE00u /* 1.0 */
#define F_0_7_DE04                           0x8042DE04u /* 0.699999988079071 */
#define F_0_9                                0x8042DE08u /* 0.8999999761581421 */
#define F_0_3_DE0C                           0x8042DE0Cu /* 0.30000001192092896 */
#define F_1_12246                            0x8042DE10u /* 1.1224620342254639 */
#define F_0_2_DE14                           0x8042DE14u /* 0.20000000298023224 */
#define F_1_25992                            0x8042DE18u /* 1.2599209547042847 */
#define F_0_1                                0x8042DE1Cu /* 0.10000000149011612 */
#define F_0_4_DE20                           0x8042DE20u /* 0.4000000059604645 */
#define F_35                                 0x8042DE24u /* 35.0 */
#define F_110                                0x8042DE28u /* 110.0 */
#define F_0_75                               0x8042DE2Cu /* 0.75 */
#define F_0_DE30                             0x8042DE30u /* 0.0 */
#define F_127_DE40                           0x8042DE40u /* 127.0 */
#define F_0_5_DE44                           0x8042DE44u /* 0.5 */
#define F_0_02                               0x8042DE48u /* 0.019999999552965164 */
#define F_3_DE4C                             0x8042DE4Cu /* 3.0 */
#define F_0_6_DE50                           0x8042DE50u /* 0.6000000238418579 */
#define F_160                                0x8042DE54u /* 160.0 */
#define F_10                                 0x8042DE58u /* 10.0 */
#define F_4                                  0x8042DE5Cu /* 4.0 */
#define F_120                                0x8042DE60u /* 120.0 */
#define F_0_03                               0x8042DE64u /* 0.029999999329447746 */
#define F_0_01                               0x8042DE68u /* 0.009999999776482582 */
#define F_0_04                               0x8042DE6Cu /* 0.03999999910593033 */
#define F_5                                  0x8042DE70u /* 5.0 */
#define F_180                                0x8042DE74u /* 180.0 */
#define F_0_05                               0x8042DE78u /* 0.05000000074505806 */
#define F_0_08                               0x8042DE7Cu /* 0.07999999821186066 */
#define F_3_5                                0x8042DE80u /* 3.5 */
#define F_0_07                               0x8042DE84u /* 0.07000000029802322 */
#define F_0_15                               0x8042DE88u /* 0.15000000596046448 */
#define F_1_2_DE8C                           0x8042DE8Cu /* 1.2000000476837158 */
#define F_100                                0x8042DE90u /* 100.0 */
#define F_190                                0x8042DE94u /* 190.0 */
#define F_0_12                               0x8042DE98u /* 0.11999999731779099 */
#define F_0_13                               0x8042DE9Cu /* 0.12999999523162842 */
#define F_200                                0x8042DEA0u /* 200.0 */
#define F_0_38                               0x8042DEA4u /* 0.3799999952316284 */
#define F_1_8                                0x8042DEA8u /* 1.7999999523162842 */
#define F_32_DEAC                            0x8042DEACu /* 32.0 */
#define F_0_83                               0x8042DEB0u /* 0.8299999833106995 */
#define F_2_5                                0x8042DEB4u /* 2.5 */
#define F_94                                 0x8042DEB8u /* 94.0 */
#define F_0_06                               0x8042DEBCu /* 0.05999999865889549 */
#define F_0_17                               0x8042DEC0u /* 0.17000000178813934 */
#define F_350                                0x8042DEC4u /* 350.0 */
#define F_60                                 0x8042DEC8u /* 60.0 */
#define F_22                                 0x8042DECCu /* 22.0 */
#define F_0_8_DED0                           0x8042DED0u /* 0.800000011920929 */
#define F_39                                 0x8042DED4u /* 39.0 */
#define F_1_DED8                             0x8042DED8u /* 1.0 */
#define F_0_DEDC                             0x8042DEDCu /* 0.0 */
#define F_0_42                               0x8042DEE0u /* 0.41999998688697815 */
#define F_1_2_DEE4                           0x8042DEE4u /* 1.2000000476837158 */
#define F_0_DEE8                             0x8042DEE8u /* 0.0 */
#define F_1_5_DEEC                           0x8042DEECu /* 1.5 */
#define F_0_8_DEF0                           0x8042DEF0u /* 0.800000011920929 */
#define F_1_DEF4                             0x8042DEF4u /* 1.0 */
#define F_2_3                                0x8042DEF8u /* 2.299999952316284 */
#define F_0_7_DEFC                           0x8042DEFCu /* 0.699999988079071 */
#define F_32_DF00                            0x8042DF00u /* 32.0 */
#define F_M1                                 0x8042DF04u /* -1.0 */
#define F_0_5_DF08                           0x8042DF08u /* 0.5 */

/* ================================================================== (no unit name: by address) */

/* 0x80194950: calls __nw__FUl, fn_801949B0; a 16-byte frame */
static void snd_94950(GM_CTX) {
    I2_FN(0x80194950u);
    R(0) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 2416;
        BL(0x80194970u, hle___nw__FUl);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8019497Cu, hle_fn_801949B0);
        }
        R(0) = R(3) + 2268;
        gm_set_u32(SND_AUDIO_MGR_S_INSTANCE, R(3));
        gm_set_u32(D_8042A48C, R(0));
    }
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
}

/* 0x801949A0: a leaf */
static void snd_949a0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(SND_AUDIO_MGR_S_INSTANCE, R(0));
    gm_set_u32(D_8042A48C, R(0));
}

/* 0x801949B0: calls fn_802D46E0, fn_802BA2D0; a 16-byte frame */
static void snd_949b0(GM_CTX) {
    I2_FN(0x801949B0u);
    NV_R(30, R(3));
    BL(0x801949CCu, hle_fn_802D46E0);
    R(5) = GM_HA(VT_8032DEF0);
    NV_R(31, R(30) + 2268);
    R(5) = VT_8032DEF0;
    gm_set_u32(R(30) + 0, R(5));
    R(4) = R(5) + 16;
    R(3) = R(31);
    R(0) = R(5) + 36;
    gm_set_u32(R(30) + 8, R(4));
    gm_set_u32(R(30) + 248, R(0));
    BL(0x801949F4u, hle_fn_802BA2D0);
    LFS(0, F_1_DD98);
    R(3) = GM_HA(VT_8032DFC4);
    R(4) = 0;
    R(0) = -1;
    R(3) = VT_8032DFC4;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(30);
    gm_set_u32(R(30) + 2296, R(4));
    gm_set_u32(R(30) + 2300, R(4));
    gm_set_u32(R(30) + 2304, R(4));
    gm_set_u32(R(30) + 2308, R(4));
    gm_set_u32(R(30) + 2312, R(4));
    gm_set_u32(R(30) + 2316, R(4));
    gm_set_u32(R(30) + 2320, R(4));
    gm_set_u8(R(30) + 2289, R(4));
    gm_set_u8(R(30) + 2290, R(4));
    gm_set_u8(R(30) + 2292, R(4));
    gm_set_u32(R(30) + 2284, R(4));
    gm_set_u8(R(30) + 2288, R(4));
    gm_set_u32(R(30) + 2332, R(0));
    gm_set_u32(R(30) + 2336, R(4));
    STFS(R(30) + 2340, 0);
    gm_set_u32(R(30) + 2344, R(4));
    gm_set_u8(R(30) + 2348, R(4));
    gm_set_u8(R(30) + 2370, R(4));
    gm_set_u32(R(30) + 2372, R(4));
    gm_set_u32(R(30) + 2376, R(4));
    gm_set_u8(R(30) + 2368, R(4));
    gm_set_u8(R(30) + 2369, R(4));
    gm_set_u8(R(30) + 2349, R(4));
    gm_set_u8(R(30) + 2364, R(4));
    gm_set_u16(R(30) + 2366, R(0));
    gm_set_u32(R(30) + 2360, R(4));
    gm_set_u32(R(30) + 2384, R(4));
    gm_set_u32(R(30) + 2388, R(4));
    gm_set_u32(R(30) + 2392, R(4));
    gm_set_u8(R(30) + 2396, R(4));
    gm_set_u8(R(30) + 2404, R(4));
    gm_set_u8(R(30) + 2412, R(4));
}

/* 0x80194AB0: calls fn_80194DF0, nw4r::snd::SoundHandle::DetachSound, hle_fn_801948D0, hle_fn_802D4780,
 * __dl__FPv; a 16-byte frame */
static void snd_94ab0(GM_CTX) {
    I2_FN(0x80194AB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = GM_HA(VT_8032DEF0);
        R(5) = VT_8032DEF0;
        gm_set_u32(R(3) + 0, R(5));
        R(4) = R(5) + 16;
        R(0) = R(5) + 36;
        gm_set_u32(R(3) + 8, R(4));
        gm_set_u32(R(3) + 248, R(0));
        BL(0x80194AF4u, hle_fn_80194DF0);
        { uint32_t a_ = R(30); R(3) = a_ + 0x910u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80194B00u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x90Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80194B0Cu, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x908u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80194B18u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x904u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80194B24u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x900u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80194B30u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x8FCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80194B3Cu, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x8F8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80194B48u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        }
        R(3) = R(30) + 2268;
        R(4) = -1;
        BL(0x80194B54u, hle_fn_801948D0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80194B60u, hle_fn_802D4780);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80194B70u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80194B90: calls fn_802D3920, fn_802D48C0, fn_80260860, fn_802610B0, hle_fn_80260FA0, fn_8019B440,
 * fn_8019B180, fn_8019DDD0, fn_802D6CC0, __nw__FUl, fn_8019EC90, fn_802610C0; a 16-byte frame */
static void snd_94b90(GM_CTX) {
    I2_FN(0x80194B90u);
    NV_R(31, R(4));
    R(4) = 4;
    NV_R(30, R(3));
    R(3) = R(3) + 248;
    BL(0x80194BB8u, hle_fn_802D3920);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80194BC4u, hle_fn_802D48C0);
    BL(0x80194BC8u, hle_fn_80260860);
    BL(0x80194BCCu, hle_fn_802610B0);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 0x1u) <= 0) {
        BL(0x80194BDCu, hle_fn_80260860);
        R(4) = 0;
        BL(0x80194BE4u, hle_fn_80260FA0);
    }
    BL(0x80194BE8u, hle_fn_8019B440);
    BL(0x80194BECu, hle_fn_8019B180);
    BL(0x80194BF0u, hle_fn_8019DDD0);
    R(4) = GM_HA(FN_80196EA0);
    R(3) = R(30);
    R(4) = FN_80196EA0;
    R(5) = 18;
    BL(0x80194C04u, hle_fn_802D6CC0);
    R(3) = 1;
    BL(0x80194C0Cu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80194C18u, hle_fn_8019EC90);
    }
    gm_set_u32(R(30) + 2380, R(3));
    BL(0x80194C20u, hle_fn_80260860);
    LFS(1, F_1_DD98);
    R(4) = 0;
    BL(0x80194C2Cu, hle_fn_802610C0);
}

/* 0x80194C50: calls fn_802D6560, fn_8019DF40, fn_802D6930, fn_801955F0, fn_802667D0, fn_8019EA20,
 * fn_80196AF0, fn_80195990, fn_80196B90, fn_80195A20, fn_80196580, fn_80196470; a 16-byte frame */
static void snd_94c50(GM_CTX) {
    I2_FN(0x80194C50u);
    do {
        NV_R(30, R(3));
        BL(0x80194C6Cu, hle_fn_802D6560);
        R(3) = gm_u32(D_8042A4B0);
        BL(0x80194C74u, hle_fn_8019DF40);
        BL(0x80194C78u, hle_fn_802D6930);
        R(3) = R(30);
        BL(0x80194C80u, hle_fn_801955F0);
        R(3) = gm_u32(R(30) + 2320);
        cr_cmp_s(ctx, 1, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 6)) {
            R(0) = gm_u8(R(30) + 2290);
            if (CMPS(R(0), 0) != 0) {
                NV_R(31, 0);
                if (!CR_BIT(ctx, 6)) {
                    BL(0x80194CA4u, hle_fn_802667D0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(31, 1);
                    }
                }
                if (CMPS(R(31), 0) == 0) {
                    R(0) = 1;
                    break;
                }
            }
        }
        R(0) = 0;
    } while (0);
    do {
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(30) + 2312);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 0;
                gm_set_u8(R(30) + 2364, R(0));
                break;
            }
        }
        R(3) = gm_u32(D_8042A4B0);
        BL(0x80194CE0u, hle_fn_8019EA20);
        gm_set_u8(R(30) + 2364, R(3));
    } while (0);
    R(3) = R(30);
    BL(0x80194CF8u, hle_fn_80196AF0);
    R(3) = R(30);
    BL(0x80194D00u, hle_fn_80195990);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80194D0Cu, hle_fn_80196B90);
    R(3) = R(30);
    BL(0x80194D14u, hle_fn_80195A20);
    R(3) = R(30);
    BL(0x80194D1Cu, hle_fn_80196580);
    R(3) = R(30);
    BL(0x80194D24u, hle_fn_80196470);
}

/* 0x80194D40: calls fn_8019CE00, hle_fn_802D4250, fn_80260860, fn_802610C0; a 16-byte frame */
static void snd_94d40(GM_CTX) {
    I2_FN(0x80194D40u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    BL(0x80194D64u, hle_fn_8019CE00);
    R(4) = R(31);
    R(3) = R(30) + 248;
    BL(0x80194D70u, hle_fn_802D4250);
    BL(0x80194D74u, hle_fn_80260860);
    LFS(1, F_0_DD9C);
    R(4) = R(31);
    BL(0x80194D80u, hle_fn_802610C0);
}

/* 0x80194DA0: calls hle_fn_802D41F0, fn_8019B4F0, fn_8019DEC0, fn_80260860, fn_802610C0; a 16-byte
 * frame */
static void snd_94da0(GM_CTX) {
    I2_FN(0x80194DA0u);
    R(3) = R(3) + 248;
    BL(0x80194DB4u, hle_fn_802D41F0);
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    BL(0x80194DBCu, hle_fn_8019B4F0);
    R(3) = gm_u32(D_8042A4B0);
    BL(0x80194DC4u, hle_fn_8019DEC0);
    BL(0x80194DC8u, hle_fn_80260860);
    LFS(1, F_1_DD98);
    R(4) = 0;
    BL(0x80194DD4u, hle_fn_802610C0);
}

/* 0x80194DF0: calls fn_8019B490, fn_8019B1D0, fn_8019DE20, fn_8019ECA0; a 16-byte frame */
static void snd_94df0(GM_CTX) {
    I2_FN(0x80194DF0u);
    NV_R(31, R(3));
    BL(0x80194E08u, hle_fn_8019B490);
    BL(0x80194E0Cu, hle_fn_8019B1D0);
    BL(0x80194E10u, hle_fn_8019DE20);
    R(3) = gm_u32(R(31) + 2380);
    R(4) = 1;
    BL(0x80194E1Cu, hle_fn_8019ECA0);
}

/* 0x80194E30: calls nw4r::snd::SoundStartable::detail_StartSound; a 16-byte frame */
static void snd_94e30(GM_CTX) {
    I2_FN(0x80194E30u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1468);
    R(3) = R(3) + 12;
    BL(0x80194E4Cu, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80194E70: calls nw4r::snd::SoundStartable::detail_StartSound; a 16-byte frame */
static void snd_94e70(GM_CTX) {
    I2_FN(0x80194E70u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1468);
    R(3) = R(3) + 12;
    BL(0x80194E8Cu, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80194EB0: calls hle_fn_80275730, nw4r::snd::SoundStartable::detail_StartSound; a 16-byte frame */
static void snd_94eb0(GM_CTX) {
    I2_FN(0x80194EB0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 256);
    R(3) = -1;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(5);
        BL(0x80194EE8u, hle_fn_80275730);
    }
    R(7) = gm_u32(R(30) + 1468);
    R(5) = R(3);
    R(4) = R(31);
    R(6) = 0;
    R(3) = R(7) + 12;
    BL(0x80194F00u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80194F20: calls nw4r::snd::SoundStartable::detail_HoldSound; a 16-byte frame */
static void snd_94f20(GM_CTX) {
    I2_FN(0x80194F20u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1468);
    R(3) = R(3) + 12;
    BL(0x80194F3Cu, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80194F60: calls nw4r::snd::SoundStartable::detail_HoldSound; a 16-byte frame */
static void snd_94f60(GM_CTX) {
    I2_FN(0x80194F60u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1468);
    R(3) = R(3) + 12;
    BL(0x80194F7Cu, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80194FA0: calls hle_fn_80275730, nw4r::snd::SoundStartable::detail_HoldSound; a 16-byte frame */
static void snd_94fa0(GM_CTX) {
    I2_FN(0x80194FA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 256);
    R(3) = -1;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(5);
        BL(0x80194FD8u, hle_fn_80275730);
    }
    R(7) = gm_u32(R(30) + 1468);
    R(5) = R(3);
    R(4) = R(31);
    R(6) = 0;
    R(3) = R(7) + 12;
    BL(0x80194FF0u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80195010: calls fn_80275760, fn_8019B220; virtual calls; a 32-byte frame */
static void snd_95010(GM_CTX) {
    I2_FN(0x80195010u);
    R(12) = gm_u32(R(3) + 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(12) = gm_u32(R(12) + 176);
    NV_R(30, R(6));
    ctx->ctr = R(12);
    ctx->lr = 0x80195044u; ppc_call_indirect(ctx, base, ctx->ctr);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(27) + 256);
        R(4) = R(29);
        BL(0x8019505Cu, hle_fn_80275760);
        R(6) = R(3);
        R(3) = gm_u32(D_8042A4A0);
        R(4) = R(28);
        R(5) = R(30);
        BL(0x80195070u, hle_fn_8019B220);
    }
    R(11) = R(1) + 32;
    R(3) = R(31);
    BL(0x8019507Cu, __restore_gpr_entry_802DCDC0);
}

/* 0x80195090 PlaySoundWithFunctionB4: calls fn_80275760, fn_8019B220; virtual calls; a 32-byte
 * frame */
static void snd_PlaySoundWithFunctionB4(GM_CTX) {
    I2_FN(0x80195090u);
    R(12) = gm_u32(R(3) + 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(12) = gm_u32(R(12) + 180);
    NV_R(30, R(6));
    ctx->ctr = R(12);
    ctx->lr = 0x801950C4u; ppc_call_indirect(ctx, base, ctx->ctr);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(27) + 256);
        R(4) = R(29);
        BL(0x801950DCu, hle_fn_80275760);
        R(6) = R(3);
        R(3) = gm_u32(D_8042A4A0);
        R(4) = R(28);
        R(5) = R(30);
        BL(0x801950F0u, hle_fn_8019B220);
    }
    R(11) = R(1) + 32;
    R(3) = R(31);
    BL(0x801950FCu, __restore_gpr_entry_802DCDC0);
}

/* 0x80195110: calls fn_80275760, fn_8019B220; virtual calls; a 32-byte frame */
static void snd_95110(GM_CTX) {
    I2_FN(0x80195110u);
    R(12) = gm_u32(R(3) + 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(12) = gm_u32(R(12) + 188);
    NV_R(30, R(6));
    ctx->ctr = R(12);
    ctx->lr = 0x80195144u; ppc_call_indirect(ctx, base, ctx->ctr);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(27) + 256);
        R(4) = R(29);
        BL(0x8019515Cu, hle_fn_80275760);
        R(6) = R(3);
        R(3) = gm_u32(D_8042A4A0);
        R(4) = R(28);
        R(5) = R(30);
        BL(0x80195170u, hle_fn_8019B220);
    }
    R(11) = R(1) + 32;
    R(3) = R(31);
    BL(0x8019517Cu, __restore_gpr_entry_802DCDC0);
}

/* 0x80195190: calls fn_80275760, fn_8019B220; virtual calls; a 32-byte frame */
static void snd_95190(GM_CTX) {
    I2_FN(0x80195190u);
    R(12) = gm_u32(R(3) + 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(12) = gm_u32(R(12) + 192);
    NV_R(30, R(6));
    ctx->ctr = R(12);
    ctx->lr = 0x801951C4u; ppc_call_indirect(ctx, base, ctx->ctr);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(27) + 256);
        R(4) = R(29);
        BL(0x801951DCu, hle_fn_80275760);
        R(6) = R(3);
        R(3) = gm_u32(D_8042A4A0);
        R(4) = R(28);
        R(5) = R(30);
        BL(0x801951F0u, hle_fn_8019B220);
    }
    R(11) = R(1) + 32;
    R(3) = R(31);
    BL(0x801951FCu, __restore_gpr_entry_802DCDC0);
}

/* 0x80195210: calls nw4r::snd::SoundStartable::detail_PrepareSound; a 16-byte frame */
static void snd_95210(GM_CTX) {
    I2_FN(0x80195210u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1468);
    R(3) = R(3) + 12;
    BL(0x8019522Cu, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80195250: calls nw4r::snd::SoundStartable::detail_PrepareSound; a 16-byte frame */
static void snd_95250(GM_CTX) {
    I2_FN(0x80195250u);
    R(6) = 0;
    R(3) = gm_u32(R(3) + 1468);
    R(3) = R(3) + 12;
    BL(0x8019526Cu, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80195290: calls hle_fn_80275730, nw4r::snd::SoundStartable::detail_PrepareSound; a 16-byte frame */
static void snd_95290(GM_CTX) {
    I2_FN(0x80195290u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 256);
    R(3) = -1;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(5);
        BL(0x801952C8u, hle_fn_80275730);
    }
    R(7) = gm_u32(R(30) + 1468);
    R(5) = R(3);
    R(4) = R(31);
    R(6) = 0;
    R(3) = R(7) + 12;
    BL(0x801952E0u, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80195300: calls nw4r::snd::SoundStartable::detail_PrepareSound; virtual calls; a 48-byte frame
 * */
static void snd_95300(GM_CTX) {
    I2_FN(0x80195300u);
    if (CMPS(R(6), 0) != 0) {
        R(7) = 0;
        gm_set_u32(R(1) + 16, R(6));
        R(0) = 1;
        R(6) = R(1) + 8;
        gm_set_u32(R(1) + 32, R(7));
        gm_set_u32(R(1) + 36, R(7));
        gm_set_u32(R(1) + 8, R(0));
        gm_set_u32(R(1) + 12, R(7));
        R(3) = gm_u32(R(3) + 1468);
        R(3) = R(3) + 12;
        BL(0x80195354u, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 200);
        ctx->ctr = R(12);
        ctx->lr = 0x80195324u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80195370: calls fn_80195010 */
static void snd_95370(GM_CTX) {
    R(6) = R(5);
    R(5) = R(4);
    R(4) = R(3) + 2296;
    hle_fn_80195010(ctx, base);
}

/* 0x80195390: calls fn_80195110 */
static void snd_95390(GM_CTX) {
    R(6) = R(5);
    R(5) = R(4);
    R(4) = R(3) + 2300;
    hle_fn_80195110(ctx, base);
}

/* 0x801953A0: calls fn_80195190 */
static void snd_953a0(GM_CTX) {
    R(6) = R(5);
    R(5) = R(4);
    R(4) = R(3) + 2300;
    hle_fn_80195190(ctx, base);
}

/* 0x801953B0: calls nw4r::snd::detail::BasicSound::Stop; virtual calls; a 16-byte frame */
static void snd_953b0(GM_CTX) {
    I2_FN(0x801953B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2308);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x801953E4u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
    }
    R(0) = 1;
    gm_set_u8(R(30) + 2289, R(0));
    R(3) = R(30);
    R(5) = R(31);
    R(12) = gm_u32(R(30) + 0);
    R(4) = R(30) + 2308;
    R(12) = gm_u32(R(12) + 180);
    ctx->ctr = R(12);
    ctx->lr = 0x80195408u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80195420: calls nw4r::snd::detail::BasicSound::Stop; virtual calls; a 16-byte frame */
static void snd_95420(GM_CTX) {
    I2_FN(0x80195420u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2312);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 10;
        BL(0x80195454u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
    }
    R(0) = 1;
    gm_set_u8(R(30) + 2291, R(0));
    R(3) = R(30);
    R(5) = R(31);
    R(12) = gm_u32(R(30) + 0);
    R(4) = R(30) + 2312;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    ctx->lr = 0x80195478u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80195490: calls fn_80195820 */
static void snd_95490(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 2292, R(0));
    R(6) = 0;
    hle_fn_80195820(ctx, base);
}

/* 0x801954A0 StopSoundBasic: calls nw4r::snd::detail::BasicSound::Stop; virtual calls; a 16-byte
 * frame */
static void snd_StopSoundBasic(GM_CTX) {
    I2_FN(0x801954A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2304);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x801954D4u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
    }
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(5) = R(31);
    R(4) = R(30) + 2304;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    ctx->lr = 0x801954F0u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80195510: calls nw4r::snd::detail::BasicSound::Stop, OSGetTick, fn_8019E9A0; virtual calls; a
 * 48-byte frame */
static void snd_95510(GM_CTX) {
    I2_FN(0x80195510u);
    R(0) = gm_u32(R(3) + 2304);
    ctx->f[30].u = ctx->f[1].u;
    ctx->f[31].u = ctx->f[2].u;
    NV_R(26, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    NV_R(30, R(8));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x80195564u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
    }
    do {
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(5) = R(31);
        R(4) = R(26) + 2304;
        R(12) = gm_u32(R(12) + 176);
        ctx->ctr = R(12);
        ctx->lr = 0x80195580u; ppc_call_indirect(ctx, base, ctx->ctr);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(30), 0) >= 0) {
                gm_set_u32(R(26) + 2332, R(30));
                BL(0x801955A0u, hle_OSGetTick);
                gm_set_u32(R(26) + 2336, R(3));
                ctx->f[1].u = ctx->f[30].u;
                R(4) = R(27);
                gm_set_u32(R(26) + 2344, R(28));
                gm_set_u8(R(26) + 2348, R(29));
                STFS(R(26) + 2340, 31);
                R(3) = gm_u32(D_8042A4B0);
                BL(0x801955C0u, hle_fn_8019E9A0);
            } else {
                break;
            }
        }
        R(3) = R(31);
    } while (0);
    R(11) = R(1) + 32;
    BL(0x801955D4u, __restore_gpr_entry_802DCDBC);
}

/* 0x801955F0: calls fn_80195BF0, fn_80195E80, fn_80196110, OSGetTick, fn_8019E4C0, fn_8019E9A0,
 * fn_8019CA00; a 16-byte frame */
static void snd_955f0(GM_CTX) {
    I2_FN(0x801955F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2332);
    if (CMPS(R(0), 0) >= 0) {
        R(0) = gm_u8(R(3) + 2348);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 5;
            BL(0x80195624u, hle_fn_80195BF0);
            R(3) = R(31);
            R(4) = 5;
            R(5) = 0;
            BL(0x80195634u, hle_fn_80195E80);
            LFS(1, F_0_DD9C);
            R(3) = R(31);
            R(4) = 5;
            BL(0x80195644u, hle_fn_80196110);
        }
        R(0) = gm_u32(R(31) + 2332);
        if (CMPS(R(0), 0) != 0) {
            if (CR_BIT(ctx, 1)) {
                BL(0x80195670u, hle_OSGetTick);
                R(5) = GM_HA(D_800000F8);
                R(4) = GM_HA(D_10624DD3);
                R(0) = gm_u32(D_800000F8);
                R(5) = D_10624DD3;
                R(6) = gm_u32(R(31) + 2336);
                R(4) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                R(0) = gm_u32(R(31) + 2332);
                R(4) = ((uint64_t)R(5) * R(4)) >> 32;
                R(5) = R(3) - R(6);
                R(3) = rotl32(R(4), 26) & 0x3FFFFFFu;
                R(3) = divwu(R(5), R(3));
                if (CMPU(R(3), R(0)) >= 0) {
                    R(0) = -1;
                    gm_set_u32(R(31) + 2332, R(0));
                }
            }
        } else {
            R(0) = gm_u32(R(31) + 2304);
            if (CMPS(R(0), 0) == 0) {
                R(0) = -1;
                gm_set_u32(R(31) + 2332, R(0));
            }
        }
        R(0) = gm_u32(R(31) + 2332);
        if (CMPS(R(0), 0) < 0) {
            R(0) = gm_u8(R(31) + 2348);
            if (CMPS(R(0), 0) == 0) {
                R(3) = gm_u32(D_8042A4B0);
                LFS(1, R(31) + 2340);
                R(4) = gm_u32(R(31) + 2344);
                BL(0x8019572Cu, hle_fn_8019E9A0);
            } else {
                R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                R(0) = gm_u32(R(3) + 20);
                if (CMPS(R(0), 17) == 0) {
                    R(3) = gm_u32(D_8042A4B0);
                    BL(0x801956DCu, hle_fn_8019E4C0);
                    R(3) = gm_u32(D_8042A4B0);
                    R(4) = 0;
                    LFS(1, R(31) + 2340);
                    BL(0x801956ECu, hle_fn_8019E9A0);
                    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                    R(0) = gm_u32(R(3) + 52);
                    if (CMPS(R(0), 1) == 0) {
                        R(3) = gm_u32(D_8042A4B0);
                        R(4) = 0;
                        LFS(1, F_0_3_DDA0);
                        BL(0x8019570Cu, hle_fn_8019E9A0);
                        R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                        R(4) = 9;
                        BL(0x80195718u, hle_fn_8019CA00);
                    }
                }
            }
            LFS(0, F_1_DD98);
            R(0) = 0;
            R(3) = -1;
            gm_set_u32(R(31) + 2332, R(3));
            gm_set_u32(R(31) + 2336, R(0));
            STFS(R(31) + 2340, 0);
            gm_set_u32(R(31) + 2344, R(0));
            gm_set_u8(R(31) + 2348, R(0));
        }
    }
}

/* 0x80195760: calls nw4r::snd::SoundHandle::DetachSound, fn_80195300; a 32-byte frame */
static void snd_95760(GM_CTX) {
    I2_FN(0x80195760u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 2320;
    BL(0x8019578Cu, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = R(31);
    R(4) = R(29) + 2320;
    BL(0x801957A0u, hle_fn_80195300);
}

/* 0x801957C0: calls nw4r::snd::SoundHandle::DetachSound, fn_80195300; a 32-byte frame */
static void snd_957c0(GM_CTX) {
    I2_FN(0x801957C0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 2316;
    BL(0x801957ECu, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = R(31);
    R(4) = R(29) + 2316;
    BL(0x80195800u, hle_fn_80195300);
}

/* 0x80195820: calls fn_80195760, fn_801957C0; a 32-byte frame */
static void snd_95820(GM_CTX) {
    I2_FN(0x80195820u);
    NV_R(30, R(6));
    NV_R(29, R(5));
    R(5) = R(30);
    NV_R(28, R(3));
    BL(0x80195850u, hle_fn_80195760);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x8019586Cu, hle_fn_801957C0);
    }
    R(3) = R(31);
}

/* 0x80195890: calls fn_80196350, fn_80266230; a 16-byte frame */
static void snd_95890(GM_CTX) {
    I2_FN(0x80195890u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2320);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 1;
        gm_set_u8(R(3) + 2370, R(0));
        BL(0x801958BCu, hle_fn_80196350);
        R(3) = gm_u32(R(31) + 2320);
        if (CMPS(R(3), 0) != 0) {
            BL(0x801958CCu, hle_fn_80266230);
        }
        R(3) = 1;
        R(0) = 0;
        gm_set_u8(R(31) + 2290, R(3));
        R(3) = 1;
        gm_set_u32(R(31) + 2360, R(0));
    }
}

/* 0x80195900: calls fn_80266230; a 16-byte frame */
static void snd_95900(GM_CTX) {
    I2_FN(0x80195900u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2316);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(0);
            BL(0x8019592Cu, hle_fn_80266230);
        }
        R(0) = 1;
        gm_set_u8(R(31) + 2368, R(0));
        R(3) = 1;
    }
}

/* 0x80195960: a leaf */
static void snd_95960(GM_CTX) {
    R(0) = gm_u32(R(3) + 2320);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 1;
        gm_set_u8(R(3) + 2292, R(0));
        R(3) = 1;
    }
}

/* 0x80195990: calls fn_80195890, fn_80195900; virtual calls; a 16-byte frame */
static void snd_95990(GM_CTX) {
    I2_FN(0x80195990u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 2292);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(3) + 2320);
        NV_R(31, 0);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x801959D4u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                NV_R(31, 1);
            }
        }
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(30);
            BL(0x801959F0u, hle_fn_80195890);
            R(3) = R(30);
            BL(0x801959F8u, hle_fn_80195900);
            R(0) = 0;
            gm_set_u8(R(30) + 2292, R(0));
        }
    }
}

/* 0x80195A20: calls fn_802667D0, fn_8027FC50, hle_fn_8027D3A0, fn_8027FD50, hle_fn_8027D440, fn_80196B30,
 * nw4r::snd::detail::BasicSound::Stop, fn_801957C0, fn_80195900; a 48-byte frame */
static void snd_95a20(GM_CTX) {
    I2_FN(0x80195A20u);
    do {
        NV_R(31, R(3));
        R(4) = gm_u32(R(3) + 2320);
        cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 6)) {
            R(0) = gm_u8(R(3) + 2290);
            if (CMPS(R(0), 0) != 0) {
                NV_R(30, 0);
                if (!CR_BIT(ctx, 6)) {
                    R(3) = R(4);
                    BL(0x80195A64u, hle_fn_802667D0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(30, 1);
                    }
                }
                if (CMPS(R(30), 0) == 0) {
                    R(0) = 1;
                    break;
                }
            }
        }
        R(0) = 0;
    } while (0);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(31) + 2316);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(1) + 8;
            R(4) = R(31) + 2320;
            BL(0x80195AA4u, hle_fn_8027FC50);
            R(0) = gm_u32(R(1) + 8);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(1) + 8);
                R(4) = R(1) + 16;
                R(3) = R(3) + 272;
                BL(0x80195AC0u, hle_fn_8027D3A0);
            }
            R(0) = gm_u8(R(1) + 16);
            if (CMPS(R(0), 0) != 0) {
                R(5) = gm_u32(R(1) + 8);
                R(4) = gm_u32(R(31) + 2360);
                if (CMPS(R(5), 0) == 0) {
                    R(0) = -1;
                } else {
                    R(3) = gm_u32(R(1) + 8);
                    R(0) = gm_u8(R(3) + 529);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u32(R(5) + 544);
                    } else {
                        R(0) = -1;
                    }
                }
                if (CMPS(R(4), R(0)) != 0) {
                    if (CMPS(R(5), 0) == 0) {
                        R(0) = -1;
                    } else {
                        R(3) = gm_u32(R(1) + 8);
                        R(0) = gm_u8(R(3) + 529);
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = gm_u32(R(5) + 544);
                        } else {
                            R(0) = -1;
                        }
                    }
                    gm_set_u32(R(31) + 2360, R(0));
                    R(0) = gm_u32(R(1) + 8);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = gm_u32(R(1) + 8);
                        R(3) = R(3) + 272;
                        BL(0x80195B70u, hle_fn_8027D440);
                        R(4) = R(3);
                    } else {
                        R(4) = -1;
                    }
                    R(5) = gm_u32(R(1) + 20);
                    R(3) = R(31);
                    BL(0x80195B80u, hle_fn_80196B30);
                    R(4) = gm_u32(R(31) + 2316);
                    NV_R(29, R(3));
                    if (CMPS(R(4), 0) == 0) {
                        NV_R(30, -1);
                    } else {
                        NV_R(30, gm_u32(R(4) + 156));
                    }
                    if (CMPS(R(4), 0) != 0) {
                        R(3) = R(4);
                        R(4) = 0;
                        BL(0x80195BB0u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                    R(3) = R(31);
                    R(4) = R(30);
                    R(5) = R(29);
                    BL(0x80195BC0u, hle_fn_801957C0);
                    R(3) = R(31);
                    BL(0x80195BC8u, hle_fn_80195900);
                    R(3) = R(1) + 8;
                    BL(0x80195BD0u, hle_fn_8027FD50);
                } else {
                    R(3) = R(1) + 8;
                    BL(0x80195B1Cu, hle_fn_8027FD50);
                }
            } else {
                R(3) = R(1) + 8;
                BL(0x80195AD4u, hle_fn_8027FD50);
            }
        }
    }
}

/* 0x80195BF0: calls nw4r::snd::detail::BasicSound::Stop, fn_8019DF50; a 16-byte frame */
static void snd_95bf0(GM_CTX) {
    I2_FN(0x80195BF0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2308);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(0);
            BL(0x80195C1Cu, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
        }
        R(0) = 0;
        gm_set_u8(R(31) + 2289, R(0));
        R(3) = gm_u32(D_8042A4B0);
        BL(0x80195C2Cu, hle_fn_8019DF50);
        R(3) = 1;
    }
}

/* 0x80195C50: calls nw4r::snd::detail::BasicSound::Stop; a 16-byte frame */
static void snd_95c50(GM_CTX) {
    I2_FN(0x80195C50u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2312);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(0);
            BL(0x80195C7Cu, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
        }
        R(0) = 0;
        gm_set_u8(R(31) + 2291, R(0));
        R(3) = 1;
    }
}

/* 0x80195CB0: calls nw4r::snd::detail::BasicSound::Stop, fn_8019E9A0; a 16-byte frame */
static void snd_95cb0(GM_CTX) {
    I2_FN(0x80195CB0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2304);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(0);
            BL(0x80195CDCu, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
        }
        LFS(1, F_1_DD98);
        R(0) = 0;
        R(3) = -1;
        gm_set_u32(R(31) + 2332, R(3));
        R(4) = 0;
        gm_set_u32(R(31) + 2336, R(0));
        STFS(R(31) + 2340, 1);
        gm_set_u32(R(31) + 2344, R(0));
        gm_set_u8(R(31) + 2348, R(0));
        R(3) = gm_u32(D_8042A4B0);
        BL(0x80195D08u, hle_fn_8019E9A0);
        R(3) = 1;
    }
}

/* 0x80195D30: calls nw4r::snd::detail::BasicSound::Stop; a 16-byte frame */
static void snd_95d30(GM_CTX) {
    I2_FN(0x80195D30u);
    R(0) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 2320);
    gm_set_u8(R(3) + 2370, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u8(R(3) + 2292, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(5);
            BL(0x80195D68u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
        }
        R(0) = 0;
        gm_set_u8(R(31) + 2290, R(0));
        R(3) = 1;
    }
}

/* 0x80195D90: calls nw4r::snd::detail::BasicSound::Pause, fn_80267760,
 * nw4r::snd::detail::BasicSound::SetPlayerPriority; a 16-byte frame */
static void snd_95d90(GM_CTX) {
    I2_FN(0x80195D90u);
    R(0) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 2320);
    gm_set_u8(R(3) + 2370, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u8(R(3) + 2292, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(5);
            R(5) = R(4);
            R(4) = 1;
            BL(0x80195DD0u, hle_Pause__Q44nw4r3snd6detail10BasicSoundFbi);
        }
        R(3) = gm_u32(R(31) + 2320);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x80195DE4u, hle_fn_80267760);
        }
        R(3) = gm_u32(R(31) + 2320);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x80195DF8u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
        }
        R(0) = 0;
        gm_set_u8(R(31) + 2290, R(0));
        R(3) = 1;
    }
}

/* 0x80195E20: calls nw4r::snd::detail::BasicSound::Stop; a 16-byte frame */
static void snd_95e20(GM_CTX) {
    I2_FN(0x80195E20u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2316);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 0;
            BL(0x80195E50u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
        }
        R(0) = 0;
        gm_set_u8(R(31) + 2368, R(0));
        R(3) = 1;
    }
}

/* 0x80195E80: calls fn_80196B90, fn_8019DF50, fn_80195E20, fn_80195D30, fn_80195D90; a 16-byte
 * frame */
static void snd_95e80(GM_CTX) {
    I2_FN(0x80195E80u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(3) + 2370, R(0));
        BL(0x80195EE0u, hle_fn_80195E20);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80195EECu, hle_fn_80195D90);
    } else {
        R(4) = 1;
        BL(0x80195EACu, hle_fn_80196B90);
        R(3) = gm_u32(D_8042A4B0);
        BL(0x80195EB4u, hle_fn_8019DF50);
        R(0) = 0;
        gm_set_u8(R(30) + 2370, R(0));
        R(3) = R(30);
        BL(0x80195EC4u, hle_fn_80195E20);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80195ED0u, hle_fn_80195D30);
    }
}

/* 0x80195F10 StopSoundRelated: calls fn_80195BF0, fn_80195C50, fn_80195D30, fn_80195E80,
 * fn_8019DF50; a 16-byte frame */
static void snd_StopSoundRelated(GM_CTX) {
    I2_FN(0x80195F10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80195F30u, hle_fn_80195BF0);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80195F3Cu, hle_fn_80195C50);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80195F48u, hle_fn_80195D30);
    R(3) = R(30);
    R(4) = R(31);
    R(5) = 0;
    BL(0x80195F58u, hle_fn_80195E80);
    R(0) = 0;
    gm_set_u8(R(30) + 2289, R(0));
    gm_set_u8(R(30) + 2290, R(0));
    gm_set_u8(R(30) + 2291, R(0));
    gm_set_u8(R(30) + 2292, R(0));
    R(3) = gm_u32(D_8042A4B0);
    BL(0x80195F74u, hle_fn_8019DF50);
}

/* 0x80195F90: calls nw4r::snd::detail::BasicSound::Pause */
static void snd_95f90(GM_CTX) {
    R(3) = gm_u32(R(3) + 2320);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            hle_Pause__Q44nw4r3snd6detail10BasicSoundFbi(ctx, base);
        }
    }
}

/* 0x80195FB0: calls fn_80195F90, nw4r::snd::detail::BasicSound::Pause; a 32-byte frame */
static void snd_95fb0(GM_CTX) {
    I2_FN(0x80195FB0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80195FD8u, hle_fn_80195F90);
    R(3) = gm_u32(R(29) + 2316);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(30);
            R(5) = R(31);
            BL(0x80195FF4u, hle_Pause__Q44nw4r3snd6detail10BasicSoundFbi);
        }
    }
}

/* 0x80196010: calls fn_802666C0; a 16-byte frame */
static void snd_96010(GM_CTX) {
    I2_FN(0x80196010u);
    R(3) = gm_u32(R(3) + 2308);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            BL(0x80196030u, hle_fn_802666C0);
        }
        R(3) = 1;
    }
}

/* 0x80196050: calls fn_802666C0; a 16-byte frame */
static void snd_96050(GM_CTX) {
    I2_FN(0x80196050u);
    R(3) = gm_u32(R(3) + 2320);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            BL(0x80196070u, hle_fn_802666C0);
        }
        R(3) = 1;
    }
}

/* 0x80196090: calls nw4r::snd::detail::BasicSound::SetVolume; a 16-byte frame */
static void snd_96090(GM_CTX) {
    I2_FN(0x80196090u);
    R(3) = gm_u32(R(3) + 2308);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            BL(0x801960B0u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
        }
        R(3) = 1;
    }
}

/* 0x801960D0: calls nw4r::snd::detail::BasicSound::SetVolume; a 16-byte frame */
static void snd_960d0(GM_CTX) {
    I2_FN(0x801960D0u);
    R(3) = gm_u32(R(3) + 2320);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            BL(0x801960F0u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
        }
        R(3) = 1;
    }
}

/* 0x80196110: calls nw4r::snd::detail::BasicSound::SetVolume; a 16-byte frame */
static void snd_96110(GM_CTX) {
    I2_FN(0x80196110u);
    R(3) = gm_u32(R(3) + 2312);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            BL(0x80196130u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
        }
        R(3) = 1;
    }
}

/* 0x80196150: calls nw4r::snd::detail::BasicSound::SetVolume; a 16-byte frame */
static void snd_96150(GM_CTX) {
    I2_FN(0x80196150u);
    R(3) = gm_u32(R(3) + 2304);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        if (!CR_BIT(ctx, 2)) {
            BL(0x80196170u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
        }
        R(3) = 1;
    }
}

/* 0x80196190 SndAudioMgr::setSoundPosition: calls SndAudioMgr::get3DCtrlFlag,
 * Snd2DCalc::fn_8019ee20, nw4r::snd::detail::BasicSound::SetVolume,
 * nw4r::snd::detail::BasicSound::SetPitch, nw4r::snd::detail::BasicSound::SetPan,
 * nw4r::snd::SoundArchive::ReadSoundInfo, nw4r::snd::detail::BasicSound::SetPlayerPriority; a
 * 80-byte frame */
static void snd_SndAudioMgr_setSoundPosition(GM_CTX) {
    I2_FN(0x80196190u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(6) = gm_u32(R(4) + 0);
    if (CMPS(R(6), 0) != 0) {
        if (CR_BIT(ctx, 2)) {
            R(4) = -1;
        } else {
            R(4) = gm_u32(R(6) + 156);
        }
        BL(0x801961D4u, hle_get3DCtrlFlag__11SndAudioMgrFUl);
        LFS(1, F_1_DD98);
        R(0) = 0;
        LFS(0, F_0_DD9C);
        R(3) = R(29);
        STFS(R(1) + 8, 1);
        gm_set_u32(R(1) + 12, R(0));
        STFS(R(1) + 16, 1);
        STFS(R(1) + 20, 0);
        R(4) = gm_u32(R(30) + 0);
        if (CMPS(R(4), 0) == 0) {
            R(4) = -1;
        } else {
            R(4) = gm_u32(R(4) + 156);
        }
        BL(0x80196210u, hle_get3DCtrlFlag__11SndAudioMgrFUl);
        R(6) = R(3);
        R(3) = gm_u32(R(29) + 2380);
        R(5) = R(31);
        R(4) = R(1) + 8;
        BL(0x80196224u, hle_fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul);
        R(3) = gm_u32(R(30) + 0);
        LFS(1, R(1) + 8);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x8019623Cu, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
        }
        R(3) = gm_u32(R(30) + 0);
        LFS(1, R(1) + 16);
        if (CMPS(R(3), 0) != 0) {
            BL(0x80196250u, hle_SetPitch__Q44nw4r3snd6detail10BasicSoundFf);
        }
        R(3) = gm_u32(R(30) + 0);
        LFS(1, R(1) + 20);
        if (CMPS(R(3), 0) != 0) {
            BL(0x80196264u, hle_SetPan__Q44nw4r3snd6detail10BasicSoundFf);
        }
        R(0) = gm_u32(R(1) + 12);
        if (CMPS(R(0), 0) < 0) {
            R(4) = gm_u32(R(30) + 0);
            R(3) = gm_u32(R(29) + 256);
            if (CMPS(R(4), 0) == 0) {
                R(4) = -1;
            } else {
                R(4) = gm_u32(R(4) + 156);
            }
            R(5) = R(1) + 24;
            BL(0x80196294u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
            R(3) = gm_u32(R(30) + 0);
            R(4) = gm_u32(R(1) + 36);
            R(0) = gm_u32(R(1) + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = R(4) + R(0);
            if (!CR_BIT(ctx, 2)) {
                BL(0x801962B0u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
            }
        }
    }
}

/* 0x801962D0: calls nw4r::snd::detail::BasicSound::SetPitch; a 32-byte frame */
static void snd_962d0(GM_CTX) {
    I2_FN(0x801962D0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2320);
    if (CMPS(R(0), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(0);
            BL(0x80196304u, hle_SetPitch__Q44nw4r3snd6detail10BasicSoundFf);
        }
        R(3) = gm_u32(D_8042A4B0);
        STFS(R(3) + 68, 31);
    }
    R(3) = gm_u32(R(31) + 2312);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            ctx->f[1].u = ctx->f[31].u;
            BL(0x80196324u, hle_SetPitch__Q44nw4r3snd6detail10BasicSoundFf);
        }
        R(3) = gm_u32(D_8042A4B0);
        STFS(R(3) + 68, 31);
    }
}

/* 0x80196350: virtual calls; a 16-byte frame */
static void snd_96350(GM_CTX) {
    I2_FN(0x80196350u);
    NV_R(31, 0);
    R(3) = gm_u32(R(3) + 2320);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x80196380u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x801963B0: virtual calls; a 16-byte frame */
static void snd_963b0(GM_CTX) {
    I2_FN(0x801963B0u);
    R(3) = gm_u32(R(3) + 2320);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, 0);
    } else {
        NV_R(31, 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x801963E4u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                return;
            }
        }
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x80196410: calls fn_8027FC50, fn_8027FD50; a 32-byte frame */
static void snd_96410(GM_CTX) {
    I2_FN(0x80196410u);
    R(4) = R(3);
    R(3) = R(1) + 8;
    R(4) = R(4) + 2320;
    BL(0x80196430u, hle_fn_8027FC50);
    R(0) = gm_u32(R(1) + 8);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = gm_u32(R(1) + 8);
        NV_R(31, gm_u8(R(3) + 537));
    }
    R(3) = R(1) + 8;
    BL(0x80196454u, hle_fn_8027FD50);
    R(3) = R(31);
}

/* 0x80196470: calls fn_80196410, fn_8019D0F0, fn_8019D140; a 16-byte frame */
static void snd_96470(GM_CTX) {
    I2_FN(0x80196470u);
    do {
        NV_R(31, R(3));
        BL(0x80196488u, hle_fn_80196410);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 2412);
            if (CMPS(R(0), 0) == 0) {
                R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                BL(0x801964A4u, hle_fn_8019D0F0);
                break;
            }
        }
        R(3) = R(31);
        BL(0x801964B0u, hle_fn_80196410);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u8(R(31) + 2412);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                BL(0x801964CCu, hle_fn_8019D140);
            }
        }
    } while (0);
    R(3) = R(31);
    BL(0x801964D4u, hle_fn_80196410);
    gm_set_u8(R(31) + 2412, R(3));
}

/* 0x801964F0: calls fn_80275740, fn_80278780, fn_8027A8F0; a 32-byte frame */
static void snd_964f0(GM_CTX) {
    I2_FN(0x801964F0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(5));
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = gm_u32(R(3) + 256);
    BL(0x80196518u, hle_fn_80275740);
    R(5) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(3);
    R(3) = gm_u32(R(5) + 1468);
    BL(0x80196528u, hle_fn_80278780);
    ctx->f[1].u = ctx->f[31].u;
    R(4) = R(31);
    BL(0x80196534u, hle_fn_8027A8F0);
}

/* 0x80196550: calls nw4r::snd::detail::BasicSound::SetVolume */
static void snd_96550(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u32(R(3) + 2400, R(4));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(3) + 2384, R(5));
        R(3) = gm_u32(R(4) + 0);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, F_0_2_DDA4);
            R(4) = 1;
            hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi(ctx, base);
        }
    }
}

/* 0x80196580: calls nw4r::snd::detail::BasicSound::SetVolume */
static void snd_96580(GM_CTX) {
    R(0) = gm_u32(R(3) + 2384);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 2384, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 2400);
        R(3) = gm_u32(R(3) + 0);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, F_1_DD98);
            R(4) = 18;
            hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi(ctx, base);
        }
    }
}

/* 0x801965B0: a leaf */
static void snd_965b0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2384, R(0));
    gm_set_u32(R(3) + 2388, R(0));
    gm_set_u32(R(3) + 2392, R(0));
    gm_set_u8(R(3) + 2396, R(0));
}

/* 0x801965D0: a leaf */
static void snd_965d0(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(3) = gm_u32(R(4) + 0);
    if (CMPS(R(5), 0) == 0) {
        R(0) = -1;
    } else {
        R(0) = gm_u32(R(5) + 156);
    }
    if (CMPU(R(3), R(0)) == 0) {
        R(0) = 1;
        gm_set_u8(R(4) + 4, R(0));
    }
}

/* 0x80196600 CheckIfPlayingSound: calls nw4r::snd::SoundArchive::ReadSoundInfo, fn_802D42D0; a
 * 64-byte frame */
static void snd_CheckIfPlayingSound(GM_CTX) {
    I2_FN(0x80196600u);
    R(5) = R(1) + 16;
    NV_R(31, R(3));
    gm_set_u32(R(1) + 8, R(4));
    R(3) = gm_u32(R(3) + 256);
    BL(0x80196624u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
    R(0) = 0;
    R(5) = GM_HA(FN_801965D0);
    gm_set_u8(R(1) + 12, R(0));
    R(3) = R(31) + 248;
    R(4) = gm_u32(R(1) + 20);
    R(5) = FN_801965D0;
    R(6) = R(1) + 8;
    R(7) = 0;
    BL(0x80196648u, hle_fn_802D42D0);
    R(3) = gm_u8(R(1) + 12);
}

/* 0x80196660 SndAudioMgr::get3DCtrlFlag: calls fn_802757E0; a 16-byte frame */
static void snd_SndAudioMgr_get3DCtrlFlag(GM_CTX) {
    I2_FN(0x80196660u);
    R(5) = R(1) + 8;
    R(3) = gm_u32(R(3) + 256);
    BL(0x80196678u, hle_fn_802757E0);
    R(3) = gm_u32(R(1) + 8);
}

/* 0x80196690: calls fn_802667D0, fn_80275760; a 16-byte frame */
static void snd_96690(GM_CTX) {
    I2_FN(0x80196690u);
    do {
        NV_R(30, R(3));
        R(4) = gm_u32(R(3) + 2308);
        cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 6)) {
            R(0) = gm_u8(R(3) + 2289);
            if (CMPS(R(0), 0) != 0) {
                NV_R(31, 0);
                if (!CR_BIT(ctx, 6)) {
                    R(3) = R(4);
                    BL(0x801966D0u, hle_fn_802667D0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(31, 1);
                    }
                }
                if (CMPS(R(31), 0) == 0) {
                    R(0) = 1;
                    break;
                }
            }
        }
        R(0) = 0;
    } while (0);
    if (CMPS(R(0), 0) == 0) {
        do {
            R(3) = gm_u32(R(30) + 2320);
            cr_cmp_s(ctx, 1, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 6)) {
                R(0) = gm_u8(R(30) + 2290);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(31, 0);
                    if (!CR_BIT(ctx, 6)) {
                        BL(0x8019671Cu, hle_fn_802667D0);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(31, 1);
                        }
                    }
                    if (CMPS(R(31), 0) == 0) {
                        R(0) = 1;
                        break;
                    }
                }
            }
            R(0) = 0;
        } while (0);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(30) + 2312);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0;
                return;
            }
        }
    }
    R(3) = gm_u32(D_8042A4B0);
    R(4) = gm_u32(R(3) + 88);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(30) + 256);
        BL(0x80196770u, hle_fn_80275760);
        R(3) = R(3) & 0xFFFFu;
    } else {
        R(3) = 0;
    }
}

/* 0x801967A0: calls fn_80275760; a 16-byte frame */
static void snd_967a0(GM_CTX) {
    I2_FN(0x801967A0u);
    R(5) = gm_u32(R(3) + 2316);
    if (CMPS(R(5), 0) == 0) {
        R(3) = 0;
    } else {
        if (CR_BIT(ctx, 2)) {
            R(4) = -1;
        } else {
            R(4) = gm_u32(R(5) + 156);
        }
        R(0) = R(4) + 0x10000u;
        if (CMPU(R(0), 0xFFFFu) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            R(3) = gm_u32(R(3) + 256);
            if (CR_BIT(ctx, 2)) {
                R(4) = -1;
            } else {
                R(4) = gm_u32(R(5) + 156);
            }
            BL(0x801967F8u, hle_fn_80275760);
            R(3) = R(3) & 0xFFFFu;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x80196820: a leaf */
static void snd_96820(GM_CTX) {
    R(3) = gm_u8(R(3) + 2364);
}

/* 0x80196830: calls fn_802667D0, nw4r::snd::SeqSoundHandle::__ct, fn_802729C0,
 * nw4r::snd::detail::SeqSound::WriteVariable, nw4r::snd::SeqSoundHandle::DetachSound; a 32-byte
 * frame */
static void snd_96830(GM_CTX) {
    I2_FN(0x80196830u);
    do {
        NV_R(30, R(3));
        R(4) = gm_u32(R(3) + 2320);
        cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 6)) {
            R(0) = gm_u8(R(3) + 2290);
            if (CMPS(R(0), 0) != 0) {
                NV_R(31, 0);
                if (!CR_BIT(ctx, 6)) {
                    R(3) = R(4);
                    BL(0x80196870u, hle_fn_802667D0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(31, 1);
                    }
                }
                if (CMPS(R(31), 0) == 0) {
                    R(0) = 1;
                    break;
                }
            }
        }
        R(0) = 0;
    } while (0);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + 2316);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(1) + 12;
            R(4) = R(30) + 2316;
            BL(0x801968B8u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
            R(3) = gm_u32(R(1) + 12);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(1) + 8;
                R(4) = 0;
                BL(0x801968D0u, hle_fn_802729C0);
            }
            R(0) = gm_u8(R(30) + 2368);
            if (CMPS(R(0), 0) == 0) {
                R(0) = (uint32_t)(int16_t)gm_u16(R(1) + 8);
                if (CMPU(R(0), 0x7u) > 0) {
                    NV_R(31, 1);
                } else {
                    R(3) = GM_HA(JT_8032DED0);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = JT_8032DED0;
                    R(3) = gm_u32(R(3) + R(0));
                    ctx->ctr = R(3);
                    switch (ctx->ctr) {
                    case 0x80196908u: {
                        NV_R(31, 0);
                        break;
                    }
                    case 0x80196910u: {
                        NV_R(31, 9);
                        break;
                    }
                    case 0x80196918u: {
                        NV_R(31, 3);
                        break;
                    }
                    case 0x80196920u: {
                        NV_R(31, 5);
                        break;
                    }
                    case 0x80196928u: {
                        NV_R(31, 17);
                        break;
                    }
                    case 0x80196930u: {
                        NV_R(31, 33);
                        break;
                    }
                    case 0x80196938u: {
                        NV_R(31, 65);
                        break;
                    }
                    case 0x80196940u: {
                        NV_R(31, 129);
                        break;
                    }
                    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
                    }
                }
            } else {
                NV_R(31, 0);
            }
            R(3) = gm_u32(D_8042A4B0);
            R(0) = gm_u32(R(3) + 16);
            if (CMPS(R(0), 23) == 0) {
                R(0) = (uint32_t)(int16_t)gm_u16(R(1) + 8);
                if (CMPS(R(0), 8) != 0) {
                    NV_R(31, R(31) & 0xFEu);
                }
            }
            R(3) = gm_u32(R(1) + 12);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0;
                R(5) = 0;
                BL(0x80196984u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
            }
            R(3) = R(1) + 12;
            BL(0x8019698Cu, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            R(3) = R(31);
            return;
        }
    }
    R(3) = 0;
}

/* 0x801969B0: calls fn_8027FC50, hle_fn_8027D440, fn_8027FD50; a 32-byte frame */
static void snd_969b0(GM_CTX) {
    I2_FN(0x801969B0u);
    R(5) = R(3);
    R(4) = gm_u32(D_8042A4B0);
    R(0) = gm_u32(R(4) + 16);
    if (CMPS(R(0), 23) == 0) {
        R(0) = gm_u32(R(3) + 2320);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(1) + 8;
            R(4) = R(5) + 2320;
            BL(0x801969F4u, hle_fn_8027FC50);
            R(0) = gm_u32(R(1) + 8);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(1) + 8);
                R(3) = R(3) + 272;
                BL(0x80196A14u, hle_fn_8027D440);
            } else {
                R(3) = -1;
            }
            if (CMPS(R(3), 0) >= 0) {
                R(4) = 0x5F0000u;
                NV_R(31, 0);
                R(0) = R(4) - 17920;
                cr_cmp_s(ctx, 1, (int32_t)R(3), (int32_t)R(0));
                if (!CR_BIT(ctx, 4)) {
                    R(4) = 0x610000u;
                    R(0) = R(4) + 4808;
                    if (CMPS(R(3), R(0)) <= 0) {
                        if (!CR_BIT(ctx, 4)) {
                            NV_R(31, R(31) | 0x1u);
                        }
                        R(4) = 0x600000u;
                        R(0) = R(4) - 17113;
                        if (CMPS(R(3), R(0)) >= 0) {
                            R(0) = R(31) | 0x2u;
                            NV_R(31, R(0) & 0xFFu);
                        }
                        R(4) = 0x600000u;
                        R(0) = R(4) + 17328;
                        if (CMPS(R(3), R(0)) >= 0) {
                            R(0) = R(31) | 0x4u;
                            NV_R(31, R(0) & 0xFFu);
                        }
                        R(4) = 0x610000u;
                        R(0) = R(4) - 23040;
                        if (CMPS(R(3), R(0)) >= 0) {
                            R(0) = R(31) | 0x8u;
                            NV_R(31, R(0) & 0xFFu);
                        }
                        R(4) = 0x610000u;
                        R(0) = R(4) + 4096;
                        if (CMPS(R(3), R(0)) >= 0) {
                            R(0) = R(31) | 0x10u;
                            NV_R(31, R(0) & 0xFFu);
                        }
                    } else {
                        NV_R(31, 255);
                    }
                } else {
                    NV_R(31, 0);
                }
                R(3) = R(1) + 8;
                BL(0x80196AD0u, hle_fn_8027FD50);
                R(3) = R(31);
                return;
            } else {
                R(3) = R(1) + 8;
                BL(0x80196A24u, hle_fn_8027FD50);
                R(3) = 0;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80196AF0: a leaf */
static void snd_96af0(GM_CTX) {
    R(0) = gm_u8(R(3) + 2368);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 2369, R(0));
    } else {
        R(4) = gm_u8(R(3) + 2369);
        R(0) = R(4) + 1;
        gm_set_u8(R(3) + 2369, R(0));
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0xAu) > 0) {
            R(0) = 0;
            gm_set_u8(R(3) + 2368, R(0));
            gm_set_u8(R(3) + 2369, R(0));
        }
    }
}

/* 0x80196B30: calls __div2u; a 16-byte frame */
static void snd_96b30(GM_CTX) {
    I2_FN(0x80196B30u);
    if (CMPS(R(4), 0) >= 0) {
        if (CMPS(R(5), 0) >= 0) {
            R(3) = 1000;
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(7) = (uint32_t)(v_ >> 31); }
            R(0) = ((uint64_t)R(4) * R(3)) >> 32;
            R(6) = R(5);
            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
            R(3) = (int32_t)R(7) * (int32_t)R(3);
            R(4) = (int32_t)R(4) * 1000;
            R(3) = R(0) + R(3);
            BL(0x80196B78u, __div2u_802DCDD8);
            R(3) = R(4);
            return;
        }
    }
    R(3) = -1;
}

/* 0x80196B90: a leaf */
static void snd_96b90(GM_CTX) {
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u8(R(3) + 2370);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 2372);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 2372, R(0));
        }
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 2372, R(0));
        gm_set_u32(R(3) + 2376, R(0));
    }
}

/* 0x80196BD0: calls fn_8027FC50, hle_fn_8027D3A0, __cvt_fp2unsigned, fn_8027FD50, fn_801967A0,
 * nw4r::snd::SeqSoundHandle::__ct, fn_80272A40, nw4r::snd::SeqSoundHandle::DetachSound,
 * hle_fn_8027D440, fn_80196B30; a 80-byte frame */
static void snd_96bd0(GM_CTX) {
    I2_FN(0x80196BD0u);
    do {
        NV_R(31, R(3));
        R(4) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
        R(0) = gm_u32(R(4) + 20);
        if (CMPS(R(0), 17) != 0) {
            if (CMPS(R(0), 21) != 0) {
                if (CMPS(R(0), 22) != 0) {
                    break;
                }
            }
        }
        R(4) = gm_u32(D_8042A4B0);
        R(0) = gm_u32(R(4) + 16);
        if (CMPS(R(0), 22) != 0) {
            if (CMPS(R(0), 16) != 0) {
                if (CMPS(R(0), 23) != 0) {
                    NV_R(30, gm_u32(R(3) + 2372));
                    R(3) = R(1) + 16;
                    R(4) = R(31) + 2320;
                    BL(0x80196C38u, hle_fn_8027FC50);
                    R(0) = gm_u32(R(1) + 16);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = gm_u32(R(1) + 16);
                        R(4) = R(1) + 40;
                        R(3) = R(3) + 272;
                        BL(0x80196C54u, hle_fn_8027D3A0);
                    }
                    R(0) = gm_u8(R(1) + 40);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = gm_u32(R(1) + 52);
                        R(0) = gm_u32(R(1) + 48);
                        R(3) = (int32_t)R(3) * 60;
                        R(4) = gm_u32(R(1) + 44);
                        R(5) = gm_u32(R(31) + 2372);
                        R(3) = divwu(R(3), R(4));
                        R(0) = (int32_t)R(0) * 60;
                        cr_cmp_u(ctx, 0, R(5), R(3));
                        R(4) = divwu(R(0), R(4));
                        if (!CR_BIT(ctx, 0)) {
                            R(5) = R(5) - R(3);
                            CR0(ctx, R(5));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = R(3) - R(4);
                                R(0) = divwu(R(5), R(3));
                                R(0) = (int32_t)R(0) * (int32_t)R(3);
                                R(5) = R(5) - R(0);
                            }
                            NV_R(30, R(4) + R(5));
                        }
                    }
                    R(0) = 0x43300000u;
                    gm_set_u32(R(1) + 60, R(30));
                    { uint32_t ea_ = STR_8042DDB0; ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 56, R(0));
                    LFS(0, F_1_0011);
                    { uint32_t ea_ = (R(1) + 56); ctx->f[1].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(1, F(0) * F(1));
                    BL(0x80196CC8u, __cvt_fp2unsigned_802DCC4C);
                    R(0) = (int32_t)R(3) * 1000;
                    R(4) = GM_HA(D_88888889);
                    R(3) = R(1) + 16;
                    R(4) = D_88888889;
                    R(0) = ((uint64_t)R(4) * R(0)) >> 32;
                    NV_R(30, rotl32(R(0), 27) & 0x7FFFFFFu);
                    BL(0x80196CE4u, hle_fn_8027FD50);
                    R(3) = R(30);
                    return;
                }
            }
        }
    } while (0);
    R(0) = gm_u32(R(3) + 2316);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80196D00u, hle_fn_801967A0);
        R(0) = R(3) & 0xFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 2376);
            R(0) = gm_u32(R(31) + 2372);
            R(0) = R(0) - R(3);
            if (CMPU(R(0), 0xFu) > 0) {
                R(3) = R(1) + 12;
                R(4) = R(31) + 2316;
                BL(0x80196D28u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 12);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                } else {
                    BL(0x80196D38u, hle_fn_80272A40);
                }
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(1) + 12;
                    BL(0x80196DDCu, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                } else {
                    R(3) = gm_u32(R(1) + 12);
                    if (CMPS(R(3), 0) == 0) {
                        NV_R(30, 0);
                    } else {
                        BL(0x80196D58u, hle_fn_80272A40);
                        NV_R(30, R(3));
                    }
                    R(3) = R(31);
                    BL(0x80196D6Cu, hle_fn_801967A0);
                    R(4) = 0x10000u;
                    R(5) = 0x43300000u;
                    R(0) = R(4) - 5536;
                    gm_set_u32(R(1) + 64, R(5));
                    R(4) = R(3) & 0xFFFFu;
                    { uint32_t ea_ = STR_8042DDB0; ctx->f[1].u = ld64(base, ea_); }
                    R(3) = (int32_t)R(30) * (int32_t)R(0);
                    R(0) = gm_u32(R(31) + 2372);
                    gm_set_u32(R(1) + 56, R(5));
                    { uint32_t ea_ = STR_8042DDB8; ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(31) + 2376, R(0));
                    gm_set_u32(R(1) + 68, R(3));
                    R(4) = (int32_t)R(4) * 96;
                    { uint32_t ea_ = (R(1) + 64); ctx->f[0].u = ld64(base, ea_); }
                    R(3) = R(4) ^ 0x80000000u;
                    gm_set_u32(R(1) + 60, R(3));
                    FS(0, F(0) - F(1));
                    { uint32_t ea_ = (R(1) + 56); ctx->f[1].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(1, F(0) / F(1));
                    BL(0x80196DC0u, __cvt_fp2unsigned_802DCC4C);
                    NV_R(30, R(3));
                    R(3) = R(1) + 12;
                    BL(0x80196DCCu, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                    R(3) = R(30);
                    return;
                }
            }
        }
    }
    R(0) = gm_u32(R(31) + 2372);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(1) + 8;
        R(4) = R(31) + 2320;
        BL(0x80196DFCu, hle_fn_8027FC50);
        R(0) = gm_u32(R(1) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(1) + 8);
            R(4) = R(1) + 24;
            R(3) = R(3) + 272;
            BL(0x80196E18u, hle_fn_8027D3A0);
        }
        R(0) = gm_u32(R(1) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(1) + 8);
            R(3) = R(3) + 272;
            BL(0x80196E38u, hle_fn_8027D440);
            R(4) = R(3);
        } else {
            R(4) = -1;
        }
        R(5) = gm_u32(R(1) + 28);
        R(3) = R(31);
        BL(0x80196E48u, hle_fn_80196B30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 0)) {
            NV_R(30, 0);
        }
        R(0) = gm_u32(R(31) + 2372);
        R(3) = R(1) + 8;
        gm_set_u32(R(31) + 2376, R(0));
        BL(0x80196E68u, hle_fn_8027FD50);
        R(3) = R(30);
    } else {
        R(3) = 0;
    }
}

/* 0x80196E90: a leaf */
static void snd_96e90(GM_CTX) {
    gm_set_u8(R(3) + 2404, R(4));
}

/* 0x80196EA0: a leaf */
static void snd_96ea0(GM_CTX) {

}

/* 0x80196EB0: calls fn_8019F050, fn_8019E9A0; a 16-byte frame */
static void snd_96eb0(GM_CTX) {
    I2_FN(0x80196EB0u);
    R(3) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = STR_8042DDB8; ctx->f[1].u = ld64(base, ea_); }
    R(0) = 0x43300000u;
    LFS(2, F_400);
    gm_set_u32(R(1) + 12, R(3));
    LFS(3, F_0_DD9C);
    gm_set_u32(R(1) + 8, R(0));
    LFS(4, F_1_DD98);
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    LFS(5, F_0_3_DDA0);
    FS(1, F(0) - F(1));
    BL(0x80196EECu, hle_fn_8019F050);
    LFS(0, F_1_DD98);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        LFS(0, F_0_6_DDC4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[0].u = ctx->f[1].u;
        }
    }
    ctx->f[1].u = ctx->f[0].u;
    R(3) = gm_u32(D_8042A4B0);
    R(4) = 10;
    BL(0x80196F20u, hle_fn_8019E9A0);
}

/* 0x80196F30: virtual calls */
static void snd_96f30(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 140);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80196F40: calls OSLockMutex, hle_fn_8026A650, OSUnlockMutex, hle_fn_8027A470; a 32-byte frame */
static void snd_96f40(GM_CTX) {
    I2_FN(0x80196F40u);
    NV_R(30, R(3) + 16);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(30);
    BL(0x80196F70u, OSLockMutex_801B2E60);
    R(3) = R(28) + 40;
    BL(0x80196F78u, hle_fn_8026A650);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80196F84u, OSUnlockMutex_801B2F40);
    if (CMPS(R(29), 0) > 0) {
        if (CMPS(R(31), R(29)) >= 0) {
            R(4) = R(29);
            R(3) = R(28) + 12;
            BL(0x80196FA0u, hle_fn_8027A470);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80196FD0: calls OSLockMutex, hle_fn_8026A650, OSUnlockMutex, hle_fn_8027A470; a 32-byte frame */
static void snd_96fd0(GM_CTX) {
    I2_FN(0x80196FD0u);
    NV_R(31, R(3) + 8);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(31);
    BL(0x80197000u, OSLockMutex_801B2E60);
    R(3) = R(28) + 32;
    BL(0x80197008u, hle_fn_8026A650);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80197014u, OSUnlockMutex_801B2F40);
    if (CMPS(R(29), 0) > 0) {
        if (CMPS(R(30), R(29)) >= 0) {
            R(4) = R(29);
            R(3) = R(28) + 4;
            BL(0x80197030u, hle_fn_8027A470);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80197060: calls OSReceiveMessage, OSSendMessage, hle_fn_8027A410; virtual calls; a 32-byte frame */
static void snd_97060(GM_CTX) {
    I2_FN(0x80197060u);
    R(5) = 0;
    R(4) = R(1) + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 96;
    BL(0x80197084u, OSReceiveMessage_801B24C0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(4) = gm_u32(R(1) + 8);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x801970A4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(4) = R(3);
        R(3) = R(31) + 192;
        R(5) = 0;
        BL(0x801970B4u, OSSendMessage_801B23F0);
    }
    R(3) = R(31) + 144;
    R(4) = R(1) + 8;
    R(5) = 0;
    BL(0x801970C4u, OSReceiveMessage_801B24C0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 4;
        BL(0x801970D4u, hle_fn_8027A410);
        R(4) = R(3);
        R(3) = R(31) + 192;
        R(5) = 0;
        BL(0x801970E4u, OSSendMessage_801B23F0);
    }
    R(3) = R(31) + 48;
    R(4) = R(1) + 8;
    R(5) = 0;
    BL(0x801970F4u, OSReceiveMessage_801B24C0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ctx->lr = 0x80197110u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(4) = R(3);
        R(3) = R(31) + 192;
        R(5) = 0;
        BL(0x80197120u, OSSendMessage_801B23F0);
    }
}

/* 0x80197140: calls OSLockMutex, hle_fn_8026A650, OSUnlockMutex; a 16-byte frame */
static void snd_97140(GM_CTX) {
    I2_FN(0x80197140u);
    NV_R(31, R(3) + 8);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80197164u, OSLockMutex_801B2E60);
    R(3) = R(30) + 32;
    BL(0x8019716Cu, hle_fn_8026A650);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80197178u, OSUnlockMutex_801B2F40);
    R(3) = R(30);
}

/* 0x801971A0: calls fn_80196F40 */
static void snd_971a0(GM_CTX) {
    R(3) = R(3) - 8;
    hle_fn_80196F40(ctx, base);
}

/* 0x801971B0: calls fn_80194F20 */
static void snd_971b0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80194F20(ctx, base);
}

/* 0x801971C0: calls fn_80194F60 */
static void snd_971c0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80194F60(ctx, base);
}

/* 0x801971D0: calls fn_80194FA0 */
static void snd_971d0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80194FA0(ctx, base);
}

/* 0x801971E0: calls fn_80195210 */
static void snd_971e0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80195210(ctx, base);
}

/* 0x801971F0: calls fn_80195250 */
static void snd_971f0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80195250(ctx, base);
}

/* 0x80197200: calls fn_80195290 */
static void snd_97200(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80195290(ctx, base);
}

/* 0x80197210: calls fn_80194E30 */
static void snd_97210(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80194E30(ctx, base);
}

/* 0x80197220: calls fn_80194E70 */
static void snd_97220(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80194E70(ctx, base);
}

/* 0x80197230: calls fn_80194EB0 */
static void snd_97230(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80194EB0(ctx, base);
}

/* 0x80197240: calls fn_80194C50 */
static void snd_97240(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80194C50(ctx, base);
}

/* 0x80197250: calls fn_802D65F0 */
static void snd_97250(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D65F0(ctx, base);
}

/* 0x80197260: calls hle_fn_802D6600 */
static void snd_97260(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D6600(ctx, base);
}

/* 0x80197270: calls hle_fn_802D6610 */
static void snd_97270(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D6610(ctx, base);
}

/* 0x80197280: calls hle_fn_802D6620 */
static void snd_97280(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D6620(ctx, base);
}

/* 0x80197290: calls hle_fn_802D4B60 */
static void snd_97290(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D4B60(ctx, base);
}

/* 0x801972A0: calls hle_fn_802D4A90 */
static void snd_972a0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D4A90(ctx, base);
}

/* 0x801972B0: calls fn_80196F30 */
static void snd_972b0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80196F30(ctx, base);
}

/* 0x801972C0: calls hle_fn_802D65C0 */
static void snd_972c0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D65C0(ctx, base);
}

/* 0x801972D0: calls fn_802D65B0 */
static void snd_972d0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D65B0(ctx, base);
}

/* 0x801972E0: calls fn_802D49B0 */
static void snd_972e0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_802D49B0(ctx, base);
}

/* 0x801972F0: calls fn_80194AB0 */
static void snd_972f0(GM_CTX) {
    R(3) = R(3) - 248;
    hle_fn_80194AB0(ctx, base);
}

/* 0x80197300 NMSndObjectBase::__ct: calls fn_802753F0, __nw__FUl, fn_8019EC90; a 16-byte frame */
static void snd_NMSndObjectBase___ct(GM_CTX) {
    I2_FN(0x80197300u);
    NV_R(31, R(4));
    R(4) = R(5);
    NV_R(30, R(3));
    BL(0x80197324u, hle_fn_802753F0);
    R(3) = GM_HA(VT_NW4R_SND_SOUNDACTOR);
    R(4) = 0;
    R(3) = VT_NW4R_SND_SOUNDACTOR;
    R(0) = 1;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = 1;
    gm_set_u32(R(30) + 84, R(4));
    gm_set_u32(R(30) + 88, R(0));
    gm_set_u32(R(30) + 96, R(31));
    BL(0x8019734Cu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80197358u, hle_fn_8019EC90);
    }
    gm_set_u32(R(30) + 92, R(3));
    R(3) = R(30);
}

/* 0x80197380 NMSndObjectBase::__dt: calls fn_8019ECA0, fn_802754B0, __dl__FPv; a 16-byte frame */
static void snd_NMSndObjectBase___dt(GM_CTX) {
    I2_FN(0x80197380u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = GM_HA(VT_NW4R_SND_SOUNDACTOR);
        R(4) = 1;
        R(5) = VT_NW4R_SND_SOUNDACTOR;
        gm_set_u32(R(3) + 0, R(5));
        R(3) = gm_u32(R(3) + 92);
        BL(0x801973BCu, hle_fn_8019ECA0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x801973C8u, hle_fn_802754B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x801973D8u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80197400 NMSndObjectBase::sendRemote: calls fn_80275760, fn_8019B220; a 32-byte frame */
static void snd_NMSndObjectBase_sendRemote(GM_CTX) {
    I2_FN(0x80197400u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    NV_R(31, R(6));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = R(5);
        R(3) = gm_u32(R(3) + 256);
        BL(0x80197464u, hle_fn_80275760);
        R(6) = R(3);
        R(3) = gm_u32(D_8042A4A0);
        R(5) = gm_u32(R(29) + 88);
        R(4) = R(30);
        BL(0x80197478u, hle_fn_8019B220);
    } else {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = R(5);
        R(3) = gm_u32(R(3) + 256);
        BL(0x8019743Cu, hle_fn_80275760);
        R(6) = R(3);
        R(3) = gm_u32(D_8042A4A0);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80197450u, hle_fn_8019B220);
    }
}

/* 0x801974A0: calls nw4r::snd::SoundArchive::ReadSoundInfo; a 80-byte frame */
static void snd_974a0(GM_CTX) {
    I2_FN(0x801974A0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(3) = gm_u32(R(3) + 256);
        if (CR_BIT(ctx, 2)) {
            R(4) = -1;
        } else {
            R(4) = gm_u32(R(4) + 156);
        }
        R(5) = R(1) + 40;
        BL(0x801974E0u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(5) = R(1) + 8;
        R(4) = gm_u32(R(31) + 4);
        R(3) = gm_u32(R(3) + 256);
        BL(0x801974F4u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
        R(3) = gm_u32(R(31) + 12);
        if (CMPS(R(3), 0) >= 0) {
            R(0) = gm_u32(R(1) + 48);
            if (CMPS(R(0), R(3)) == 0) {
                R(3) = gm_u32(R(1) + 52);
                R(0) = gm_u32(R(1) + 20);
                if (CMPS(R(3), R(0)) == 0) {
                    R(4) = gm_u32(R(31) + 8);
                    R(3) = gm_u8(R(4) + 0);
                    R(0) = R(3) + 1;
                    gm_set_u8(R(4) + 0, R(0));
                }
            }
        } else {
            R(3) = gm_u32(R(1) + 52);
            R(0) = gm_u32(R(1) + 20);
            if (CMPS(R(3), R(0)) == 0) {
                R(4) = gm_u32(R(31) + 8);
                R(3) = gm_u8(R(4) + 0);
                R(0) = R(3) + 1;
                gm_set_u8(R(4) + 0, R(0));
            }
        }
    }
}

/* 0x80197570 NMSndObjectBase::vf1C: calls fn_8027A160, nw4r::snd::SoundHandle::DetachSound; virtual
 * calls; a 80-byte frame */
static void snd_NMSndObjectBase_vf1C(GM_CTX) {
    I2_FN(0x80197570u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 3);
    R(0) = 0;
    gm_set_u8(R(1) + 8, R(0));
    NV_R(22, R(4));
    NV_R(25, R(1) + 8);
    NV_R(27, -1);
    if (!CR_BIT(ctx, 1)) {
        NV_R(27, R(5));
    }
    NV_R(28, GM_HA(VT_8032DFF0));
    NV_R(24, R(3));
    NV_R(23, R(3) + 8);
    NV_R(26, 0);
    NV_R(28, VT_8032DFF0);
    NV_R(29, 0);
    for (;;) {
        gm_set_u32(R(1) + 16, R(28));
        NV_R(30, R(23) + 4);
        gm_set_u32(R(1) + 20, R(22));
        gm_set_u32(R(1) + 24, R(25));
        gm_set_u32(R(1) + 28, R(27));
        NV_R(31, gm_u32(R(24) + 12));
        for (;;) {
            if (CMPU(R(31), R(30)) != 0) {
                GM_LOOP();
                R(4) = R(31);
                NV_R(31, gm_u32(R(31) + 0));
                R(3) = R(1) + 12;
                gm_set_u32(R(1) + 12, R(29));
                R(4) = R(4) - 264;
                BL(0x801975F0u, hle_fn_8027A160);
                R(12) = gm_u32(R(1) + 16);
                R(3) = R(1) + 16;
                R(4) = R(1) + 12;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                ctx->lr = 0x80197608u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(3) = R(1) + 12;
                BL(0x80197610u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
            } else {
                break;
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(23, R(23) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
        NV_R(24, R(24) + 16);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            break;
        }
    }
    R(11) = R(1) + 80;
    R(3) = gm_u8(R(1) + 8);
    BL(0x80197638u, __restore_gpr_entry_802DCDAC);
}

/* 0x80197650 SndObjctEmy::startSound: calls nw4r::snd::SoundActor::GetPlayingSoundCount,
 * nw4r::snd::SoundArchive::ReadSoundInfo, nw4r::snd::SoundStartable::detail_StartSound,
 * NMSndObjectBase::sendRemote; virtual calls; a 64-byte frame */
static void snd_SndObjctEmy_startSound(GM_CTX) {
    I2_FN(0x80197650u);
    int brk_80197724 = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 1;
    NV_R(28, R(3));
    BL(0x80197680u, hle_GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi);
    if (CMPS(R(3), 0) > 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = R(29);
        R(5) = R(1) + 8;
        R(3) = gm_u32(R(3) + 256);
        BL(0x8019769Cu, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
        R(0) = gm_u32(R(1) + 16);
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(4) = R(29);
            R(5) = 1;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            ctx->lr = 0x801976C4u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
        }
    }
    do {
        R(0) = gm_u32(R(28) + 84);
        R(4) = R(28);
        R(3) = 0;
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(4) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 8;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = rotl32(R(3), 3) & 0xFFFFFFF8u;
                    LFS(0, F_1_DDC8);
                    R(3) = R(28) + R(0);
                    STFS(R(3) + 120, 0);
                    NV_R(31, R(3) + 116);
                    brk_80197724 = 1;
                    break;
                }
            }
            if (brk_80197724) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_80197724 = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x80197740u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x80197768u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x801977A0 SndObjctEmy::holdSound: calls nw4r::snd::SoundStartable::detail_HoldSound,
 * NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_SndObjctEmy_holdSound(GM_CTX) {
    I2_FN(0x801977A0u);
    int brk_80197824 = 0;
    int brk_80197874 = 0;
    do {
        NV_R(30, R(5));
        R(5) = 0;
        NV_R(29, R(4));
        NV_R(28, R(3));
        R(6) = R(28);
        R(8) = gm_u32(R(3) + 84);
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(7) = gm_u32(R(6) + 116);
                if (CMPS(R(7), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(7) + 156);
                    }
                    if (CMPU(R(4), R(0)) == 0) {
                        R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                        R(4) = R(3) + R(0);
                        NV_R(31, R(4) + 116);
                        brk_80197824 = 1;
                        break;
                    }
                }
                R(6) = R(6) + 8;
                R(5) = R(5) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            if (brk_80197824) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_80197824 = 0;
    do {
        if (CMPS(R(31), 0) == 0) {
            R(5) = R(28);
            R(4) = 0;
            ctx->ctr = R(8);
            if (CMPU(R(8), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(5) + 116);
                    if (CMPS(R(0), 0) != 0) {
                        R(5) = R(5) + 8;
                        R(4) = R(4) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                        LFS(0, F_1_DDC8);
                        R(3) = R(3) + R(0);
                        STFS(R(3) + 120, 0);
                        NV_R(31, R(3) + 116);
                        brk_80197874 = 1;
                        break;
                    }
                }
                if (brk_80197874) break;
            }
            NV_R(31, 0);
        }
    } while (0);
    brk_80197874 = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x80197890u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x801978B8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x801978F0 SndObjctEmy::startSound: calls nw4r::snd::SoundActor::GetPlayingSoundCount,
 * nw4r::snd::SoundArchive::ReadSoundInfo, nw4r::snd::SoundStartable::detail_StartSound,
 * NMSndObjectBase::sendRemote, nw4r::snd::SoundArchive::GetSoundType,
 * nw4r::snd::SeqSoundHandle::__ct, nw4r::snd::detail::SeqSound::WriteVariable,
 * nw4r::snd::SeqSoundHandle::DetachSound; virtual calls; a 80-byte frame */
static void snd_SndObjctEmy_startSound_2(GM_CTX) {
    I2_FN(0x801978F0u);
    int brk_801979bc = 0;
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = 1;
    BL(0x8019791Cu, hle_GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi);
    if (CMPS(R(3), 0) > 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = R(28);
        R(5) = R(1) + 16;
        R(3) = gm_u32(R(3) + 256);
        BL(0x80197938u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
        R(0) = gm_u32(R(1) + 24);
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(27) + 0);
            R(3) = R(27);
            R(4) = R(28);
            R(5) = 1;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            ctx->lr = 0x80197960u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(11) = R(1) + 80;
                return;
            }
        }
    }
    do {
        R(0) = gm_u32(R(27) + 84);
        R(4) = R(27);
        R(3) = 0;
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(4) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(4) + 8;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = rotl32(R(3), 3) & 0xFFFFFFF8u;
                    LFS(0, F_1_DDC8);
                    R(3) = R(27) + R(0);
                    STFS(R(3) + 120, 0);
                    NV_R(31, R(3) + 116);
                    brk_801979bc = 1;
                    break;
                }
            }
            if (brk_801979bc) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_801979bc = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x801979D8u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(27);
            R(4) = R(31);
            R(5) = R(28);
            R(6) = R(30);
            BL(0x80197A00u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(28);
            R(3) = gm_u32(R(3) + 256);
            BL(0x80197A10u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(31);
                R(3) = R(1) + 8;
                BL(0x80197A24u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(29);
                    R(4) = 0;
                    BL(0x80197A3Cu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x80197A44u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
        } else {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
    R(11) = R(1) + 80;
}

/* 0x80197A70 SndObjctEmy::holdSound: calls nw4r::snd::SoundStartable::detail_HoldSound,
 * NMSndObjectBase::sendRemote, nw4r::snd::SoundArchive::GetSoundType,
 * nw4r::snd::SeqSoundHandle::__ct, nw4r::snd::detail::SeqSound::WriteVariable,
 * nw4r::snd::SeqSoundHandle::DetachSound; a 48-byte frame */
static void snd_SndObjctEmy_holdSound_2(GM_CTX) {
    I2_FN(0x80197A70u);
    int brk_80197af4 = 0;
    int brk_80197b44 = 0;
    do {
        R(8) = gm_u32(R(3) + 84);
        NV_R(30, R(5));
        NV_R(28, R(3));
        NV_R(31, R(6));
        NV_R(29, R(4));
        R(5) = 0;
        R(6) = R(28);
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(7) = gm_u32(R(6) + 116);
                if (CMPS(R(7), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(7) + 156);
                    }
                    if (CMPU(R(4), R(0)) == 0) {
                        R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                        R(4) = R(3) + R(0);
                        NV_R(27, R(4) + 116);
                        brk_80197af4 = 1;
                        break;
                    }
                }
                R(6) = R(6) + 8;
                R(5) = R(5) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            if (brk_80197af4) break;
        }
        NV_R(27, 0);
    } while (0);
    brk_80197af4 = 0;
    do {
        if (CMPS(R(27), 0) == 0) {
            R(5) = R(28);
            R(4) = 0;
            ctx->ctr = R(8);
            if (CMPU(R(8), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(5) + 116);
                    if (CMPS(R(0), 0) != 0) {
                        R(5) = R(5) + 8;
                        R(4) = R(4) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                        LFS(0, F_1_DDC8);
                        R(3) = R(3) + R(0);
                        STFS(R(3) + 120, 0);
                        NV_R(27, R(3) + 116);
                        brk_80197b44 = 1;
                        break;
                    }
                }
                if (brk_80197b44) break;
            }
            NV_R(27, 0);
        }
    } while (0);
    brk_80197b44 = 0;
    if (CMPS(R(27), 0) == 0) {
        NV_R(27, 0);
    } else {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x80197B60u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(27);
            R(5) = R(29);
            R(6) = R(31);
            BL(0x80197B88u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(29);
            R(3) = gm_u32(R(3) + 256);
            BL(0x80197B98u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(27);
                R(3) = R(1) + 8;
                BL(0x80197BACu, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(30);
                    R(4) = 0;
                    BL(0x80197BC4u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x80197BCCu, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
        } else {
            NV_R(27, 0);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(27);
    BL(0x80197BE0u, __restore_gpr_entry_802DCDC0);
}

/* 0x80197BF0 SndObjctEmy::startSound: calls nw4r::snd::SoundStartable::detail_StartSound,
 * SndAudioMgr::setSoundPosition, NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_SndObjctEmy_startSound_3(GM_CTX) {
    I2_FN(0x80197BF0u);
    int brk_80197c64 = 0;
    do {
        R(0) = gm_u32(R(3) + 84);
        NV_R(28, R(4));
        NV_R(27, R(3));
        NV_R(29, R(5));
        NV_R(30, R(6));
        R(4) = 0;
        R(5) = R(27);
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(5) = R(5) + 8;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    LFS(0, F_1_DDC8);
                    R(3) = R(3) + R(0);
                    STFS(R(3) + 120, 0);
                    NV_R(31, R(3) + 116);
                    brk_80197c64 = 1;
                    break;
                }
            }
            if (brk_80197c64) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_80197c64 = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x80197C80u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(31);
            R(5) = R(29);
            BL(0x80197CA4u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
            R(3) = R(27);
            R(4) = R(31);
            R(5) = R(28);
            R(6) = R(30);
            BL(0x80197CB8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(31, 0);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(31);
    BL(0x80197CCCu, __restore_gpr_entry_802DCDC0);
}

/* 0x80197CE0 SndObjctEmy::holdSound: calls nw4r::snd::SoundStartable::detail_HoldSound,
 * SndAudioMgr::setSoundPosition, NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_SndObjctEmy_holdSound_3(GM_CTX) {
    I2_FN(0x80197CE0u);
    int brk_80197d64 = 0;
    int brk_80197db4 = 0;
    do {
        R(8) = gm_u32(R(3) + 84);
        NV_R(30, R(5));
        NV_R(28, R(3));
        NV_R(31, R(6));
        NV_R(29, R(4));
        R(5) = 0;
        R(6) = R(28);
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(7) = gm_u32(R(6) + 116);
                if (CMPS(R(7), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(7) + 156);
                    }
                    if (CMPU(R(4), R(0)) == 0) {
                        R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                        R(4) = R(3) + R(0);
                        NV_R(27, R(4) + 116);
                        brk_80197d64 = 1;
                        break;
                    }
                }
                R(6) = R(6) + 8;
                R(5) = R(5) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            if (brk_80197d64) break;
        }
        NV_R(27, 0);
    } while (0);
    brk_80197d64 = 0;
    do {
        if (CMPS(R(27), 0) == 0) {
            R(5) = R(28);
            R(4) = 0;
            ctx->ctr = R(8);
            if (CMPU(R(8), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(5) + 116);
                    if (CMPS(R(0), 0) != 0) {
                        R(5) = R(5) + 8;
                        R(4) = R(4) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                        LFS(0, F_1_DDC8);
                        R(3) = R(3) + R(0);
                        STFS(R(3) + 120, 0);
                        NV_R(27, R(3) + 116);
                        brk_80197db4 = 1;
                        break;
                    }
                }
                if (brk_80197db4) break;
            }
            NV_R(27, 0);
        }
    } while (0);
    brk_80197db4 = 0;
    if (CMPS(R(27), 0) == 0) {
        NV_R(27, 0);
    } else {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x80197DD0u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(27);
            R(5) = R(30);
            BL(0x80197DF4u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
            R(3) = R(28);
            R(4) = R(27);
            R(5) = R(29);
            R(6) = R(31);
            BL(0x80197E08u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(27, 0);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(27);
    BL(0x80197E1Cu, __restore_gpr_entry_802DCDC0);
}

/* 0x80197E30: calls fn_8027A160, nw4r::snd::detail::BasicSound::Stop,
 * nw4r::snd::SoundHandle::DetachSound; a 48-byte frame */
static void snd_97e30(GM_CTX) {
    I2_FN(0x80197E30u);
    R(0) = 10;
    gm_set_u32(D_8042A490, R(4));
    NV_R(27, R(3));
    NV_R(26, R(3) + 8);
    gm_set_u32(D_8042A494, R(0));
    NV_R(28, 0);
    NV_R(29, 0);
    for (;;) {
        NV_R(31, gm_u32(R(27) + 12));
        NV_R(30, R(26) + 4);
        for (;;) {
            if (CMPU(R(31), R(30)) != 0) {
                GM_LOOP();
                R(4) = R(31);
                NV_R(31, gm_u32(R(31) + 0));
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(29));
                R(4) = R(4) - 264;
                BL(0x80197E84u, hle_fn_8027A160);
                R(3) = gm_u32(R(1) + 8);
                R(5) = gm_u32(D_8042A490);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = -1;
                } else {
                    R(4) = gm_u32(R(1) + 8);
                    R(0) = gm_u32(R(4) + 156);
                }
                if (CMPU(R(5), R(0)) == 0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = gm_u32(D_8042A494);
                    if (!CR_BIT(ctx, 2)) {
                        BL(0x80197EBCu, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                }
                R(3) = R(1) + 8;
                BL(0x80197EC4u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
            } else {
                break;
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(26, R(26) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(27, R(27) + 16);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            R(11) = R(1) + 48;
            return;
        }
    }
}

/* 0x80197F00 SndObjctCmnEmy::startSound: calls fn_8019DC90, fn_80275760,
 * nw4r::snd::SoundArchive::ReadSoundInfo, nw4r::snd::detail::BasicSound::Stop,
 * nw4r::snd::SoundStartable::detail_StartSound, Snd2DCalc::fn_8019ee20, SndAudioMgr::get3DCtrlFlag,
 * nw4r::snd::detail::BasicSound::SetVolume, nw4r::snd::detail::BasicSound::SetPlayerPriority,
 * nw4r::snd::detail::BasicSound::SetPan, NMSndObjectBase::sendRemote; a 128-byte frame */
static void snd_SndObjctCmnEmy_startSound(GM_CTX) {
    I2_FN(0x80197F00u);
    NV_R(25, R(3));
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    BL(0x80197F2Cu, hle_fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = R(26);
        R(3) = gm_u32(R(3) + 256);
        BL(0x80197F4Cu, hle_fn_80275760);
        R(5) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        NV_R(31, R(3) & 0xFu);
        R(4) = R(26);
        R(3) = gm_u32(R(5) + 256);
        BL(0x80197F60u, hle_fn_80275760);
        R(5) = R(3) & 0xF0u;
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(0) = (uint32_t)-(int32_t)R(5);
        R(4) = R(26);
        R(0) = R(0) |R(5);
        R(3) = gm_u32(R(3) + 256);
        NV_R(29, rotl32(R(0), 1) & 0x1u);
        R(5) = R(1) + 24;
        BL(0x80197F84u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
        if (CMPS(R(31), 0) == 0) {
            NV_R(31, 2);
        }
        R(6) = gm_u32(R(1) + 36);
        R(8) = R(25);
        R(4) = 0;
        NV_R(30, -1);
        R(5) = -1;
        R(7) = 0;
        for (;;) {
            R(0) = gm_u32(R(25) + 84);
            R(3) = (uint32_t)(int16_t)R(7);
            if (CMPU(R(3), R(0)) < 0) {
                GM_LOOP();
                do {
                    R(3) = gm_u32(R(8) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(0) = -1;
                        } else {
                            R(0) = gm_u32(R(3) + 156);
                        }
                        if (CMPU(R(26), R(0)) == 0) {
                            R(3) = gm_u32(R(8) + 116);
                            R(4) = R(4) + 1;
                            R(0) = R(3) - 1;
                            gm_set_u32(R(8) + 116, R(0));
                            if (CMPS(R(6), R(0)) <= 0) {
                                break;
                            } else {
                                R(6) = R(0);
                                NV_R(30, R(7));
                                break;
                            }
                        }
                    }
                    R(0) = (uint32_t)(int16_t)R(5);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(3), 0) == 0) {
                            R(5) = R(7);
                        }
                    }
                } while (0);
                R(8) = R(8) + 20;
                R(7) = R(7) + 1;
            } else {
                break;
            }
        }
        R(3) = R(4) & 0xFFFFu;
        R(0) = R(31) & 0xFFu;
        if (CMPS(R(3), R(0)) < 0) {
            NV_R(29, (uint32_t)(int16_t)R(5));
        } else {
            if (CMPS(R(29), 0) == 0) {
                R(0) = (uint32_t)(int16_t)R(30);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = (int32_t)R(0) * 20;
                    R(3) = R(25) + R(0);
                    R(3) = gm_u32(R(3) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0;
                        BL(0x80198068u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                }
                NV_R(29, (uint32_t)(int16_t)R(30));
            } else {
                NV_R(29, -1);
            }
        }
        do {
            if (CMPS(R(29), 0) >= 0) {
                R(0) = gm_u32(R(25) + 84);
                if (CMPU(R(29), R(0)) < 0) {
                    R(0) = (int32_t)R(29) * 20;
                    LFS(0, F_1_DDC8);
                    R(3) = R(25) + R(0);
                    STFS(R(3) + 112, 0);
                    R(0) = gm_u32(R(1) + 36);
                    gm_set_u32(R(3) + 116, R(0));
                    break;
                }
            }
            NV_R(29, -1);
        } while (0);
        if (CMPS(R(29), 0) >= 0) {
            NV_R(31, (int32_t)R(29) * 20);
            R(0) = R(25) + R(31);
            { uint32_t a_ = R(0); R(30) = a_ + 0x64u; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            if (CR_BIT(ctx, 2)) {
                NV_R(30, 0);
            } else {
                R(3) = R(25);
                R(4) = R(30);
                R(5) = R(26);
                R(6) = 0;
                BL(0x801980DCu, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
                R(0) = gm_u32(R(30) + 0);
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, F_1_DDC8);
                    R(0) = 0;
                    LFS(0, F_0_DDCC);
                    R(5) = R(27);
                    STFS(R(1) + 8, 1);
                    R(4) = R(1) + 8;
                    R(6) = 0;
                    gm_set_u32(R(1) + 12, R(0));
                    STFS(R(1) + 16, 1);
                    STFS(R(1) + 20, 0);
                    R(3) = gm_u32(R(25) + 92);
                    BL(0x80198120u, hle_fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul);
                    if (CMPS(R(29), 0) >= 0) {
                        R(4) = gm_u32(R(30) + 0);
                        if (CMPS(R(4), 0) != 0) {
                            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                            if (CR_BIT(ctx, 2)) {
                                R(4) = -1;
                            } else {
                                R(4) = gm_u32(R(4) + 156);
                            }
                            do {
                                BL(0x8019814Cu, hle_get3DCtrlFlag__11SndAudioMgrFUl);
                                NV_R(27, ~(R(3) | R(3)));
                                R(0) = R(27) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                                    R(0) = gm_u32(R(3) + 20);
                                    if (CMPS(R(0), 3) != 0) {
                                        if (CMPS(R(0), 2) != 0) {
                                            break;
                                        } else {
                                            R(0) = gm_u32(R(3) + 16);
                                            if (CMPS(R(0), 3) != 0) {
                                                break;
                                            }
                                        }
                                    }
                                    R(3) = R(25) + R(31);
                                    LFS(0, R(1) + 8);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(30) + 0);
                                    LFS(1, R(1) + 8);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x801981C8u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                                    }
                                } else {
                                    R(3) = R(25) + R(31);
                                    LFS(0, R(1) + 8);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(30) + 0);
                                    LFS(1, R(1) + 8);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x8019817Cu, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                                    }
                                }
                            } while (0);
                            R(0) = R(27) & 0x8u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = gm_u32(R(30) + 0);
                                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                R(3) = gm_u32(R(3) + 256);
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = -1;
                                } else {
                                    R(4) = gm_u32(R(4) + 156);
                                }
                                R(5) = R(1) + 56;
                                BL(0x801981F8u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
                                R(4) = gm_u32(R(1) + 12);
                                if (CMPS(R(4), 0) >= 0) {
                                    R(3) = gm_u32(R(30) + 0);
                                    R(4) = gm_u32(R(1) + 68);
                                    if (CMPS(R(3), 0) != 0) {
                                        BL(0x80198234u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                                    }
                                } else {
                                    R(3) = gm_u32(R(30) + 0);
                                    R(0) = gm_u32(R(1) + 68);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    R(4) = R(0) + R(4);
                                    if (!CR_BIT(ctx, 2)) {
                                        BL(0x8019821Cu, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                                    }
                                }
                            }
                            R(0) = R(27) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(30) + 0);
                                LFS(1, R(1) + 20);
                                if (CMPS(R(3), 0) != 0) {
                                    BL(0x80198250u, hle_SetPan__Q44nw4r3snd6detail10BasicSoundFf);
                                }
                            }
                        }
                    }
                    R(3) = R(25);
                    R(4) = R(30);
                    R(5) = R(26);
                    R(6) = R(28);
                    BL(0x80198264u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
                } else {
                    NV_R(30, 0);
                }
            }
        } else {
            NV_R(30, 0);
        }
    } else {
        NV_R(30, 0);
    }
    R(11) = R(1) + 128;
    R(3) = R(30);
    BL(0x80198278u, __restore_gpr_entry_802DCDB8);
}

/* 0x80198290: calls fn_8019DC90, fn_80275760, nw4r::snd::SoundArchive::ReadSoundInfo,
 * nw4r::snd::detail::BasicSound::Stop, nw4r::snd::SoundStartable::detail_StartSound,
 * Snd2DCalc::fn_8019ee20, SndAudioMgr::get3DCtrlFlag, nw4r::snd::detail::BasicSound::SetVolume,
 * nw4r::snd::detail::BasicSound::SetPlayerPriority, nw4r::snd::detail::BasicSound::SetPan,
 * NMSndObjectBase::sendRemote, nw4r::snd::SoundArchive::GetSoundType,
 * nw4r::snd::SeqSoundHandle::__ct, nw4r::snd::detail::SeqSound::WriteVariable,
 * nw4r::snd::SeqSoundHandle::DetachSound; a 128-byte frame */
static void snd_98290(GM_CTX) {
    I2_FN(0x80198290u);
    NV_R(24, R(3));
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    BL(0x801982C0u, hle_fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = R(25);
        R(3) = gm_u32(R(3) + 256);
        BL(0x801982E0u, hle_fn_80275760);
        R(5) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        NV_R(31, R(3) & 0xFu);
        R(4) = R(25);
        R(3) = gm_u32(R(5) + 256);
        BL(0x801982F4u, hle_fn_80275760);
        R(5) = R(3) & 0xF0u;
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(0) = (uint32_t)-(int32_t)R(5);
        R(4) = R(25);
        R(0) = R(0) |R(5);
        R(3) = gm_u32(R(3) + 256);
        NV_R(29, rotl32(R(0), 1) & 0x1u);
        R(5) = R(1) + 32;
        BL(0x80198318u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
        if (CMPS(R(31), 0) == 0) {
            NV_R(31, 2);
        }
        R(6) = gm_u32(R(1) + 44);
        R(8) = R(24);
        R(4) = 0;
        NV_R(30, -1);
        R(5) = -1;
        R(7) = 0;
        for (;;) {
            R(0) = gm_u32(R(24) + 84);
            R(3) = (uint32_t)(int16_t)R(7);
            if (CMPU(R(3), R(0)) < 0) {
                GM_LOOP();
                do {
                    R(3) = gm_u32(R(8) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(0) = -1;
                        } else {
                            R(0) = gm_u32(R(3) + 156);
                        }
                        if (CMPU(R(25), R(0)) == 0) {
                            R(3) = gm_u32(R(8) + 116);
                            R(4) = R(4) + 1;
                            R(0) = R(3) - 1;
                            gm_set_u32(R(8) + 116, R(0));
                            if (CMPS(R(6), R(0)) <= 0) {
                                break;
                            } else {
                                R(6) = R(0);
                                NV_R(30, R(7));
                                break;
                            }
                        }
                    }
                    R(0) = (uint32_t)(int16_t)R(5);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(3), 0) == 0) {
                            R(5) = R(7);
                        }
                    }
                } while (0);
                R(8) = R(8) + 20;
                R(7) = R(7) + 1;
            } else {
                break;
            }
        }
        R(3) = R(4) & 0xFFFFu;
        R(0) = R(31) & 0xFFu;
        if (CMPS(R(3), R(0)) < 0) {
            NV_R(30, (uint32_t)(int16_t)R(5));
        } else {
            if (CMPS(R(29), 0) == 0) {
                R(0) = (uint32_t)(int16_t)R(30);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = (int32_t)R(0) * 20;
                    R(3) = R(24) + R(0);
                    R(3) = gm_u32(R(3) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0;
                        BL(0x801983F8u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                }
                NV_R(30, (uint32_t)(int16_t)R(30));
            } else {
                NV_R(30, -1);
            }
        }
        do {
            if (CMPS(R(30), 0) >= 0) {
                R(0) = gm_u32(R(24) + 84);
                if (CMPU(R(30), R(0)) < 0) {
                    R(0) = (int32_t)R(30) * 20;
                    LFS(0, F_1_DDC8);
                    R(3) = R(24) + R(0);
                    STFS(R(3) + 112, 0);
                    R(0) = gm_u32(R(1) + 44);
                    gm_set_u32(R(3) + 116, R(0));
                    break;
                }
            }
            NV_R(30, -1);
        } while (0);
        if (CMPS(R(30), 0) >= 0) {
            NV_R(31, (int32_t)R(30) * 20);
            R(0) = R(24) + R(31);
            { uint32_t a_ = R(0); R(29) = a_ + 0x64u; ctx->xer_ca = R(29) < a_; }
            CR0(ctx, R(29));
            if (CR_BIT(ctx, 2)) {
                NV_R(29, 0);
            } else {
                R(3) = R(24);
                R(4) = R(29);
                R(5) = R(25);
                R(6) = 0;
                BL(0x8019846Cu, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
                R(0) = gm_u32(R(29) + 0);
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, F_1_DDC8);
                    R(0) = 0;
                    LFS(0, F_0_DDCC);
                    R(5) = R(26);
                    STFS(R(1) + 16, 1);
                    R(4) = R(1) + 16;
                    R(6) = 0;
                    gm_set_u32(R(1) + 20, R(0));
                    STFS(R(1) + 24, 1);
                    STFS(R(1) + 28, 0);
                    R(3) = gm_u32(R(24) + 92);
                    BL(0x801984B0u, hle_fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul);
                    if (CMPS(R(30), 0) >= 0) {
                        R(4) = gm_u32(R(29) + 0);
                        if (CMPS(R(4), 0) != 0) {
                            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                            if (CR_BIT(ctx, 2)) {
                                R(4) = -1;
                            } else {
                                R(4) = gm_u32(R(4) + 156);
                            }
                            do {
                                BL(0x801984DCu, hle_get3DCtrlFlag__11SndAudioMgrFUl);
                                NV_R(26, ~(R(3) | R(3)));
                                R(0) = R(26) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                                    R(0) = gm_u32(R(3) + 20);
                                    if (CMPS(R(0), 3) != 0) {
                                        if (CMPS(R(0), 2) != 0) {
                                            break;
                                        } else {
                                            R(0) = gm_u32(R(3) + 16);
                                            if (CMPS(R(0), 3) != 0) {
                                                break;
                                            }
                                        }
                                    }
                                    R(3) = R(24) + R(31);
                                    LFS(0, R(1) + 16);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(29) + 0);
                                    LFS(1, R(1) + 16);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x80198558u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                                    }
                                } else {
                                    R(3) = R(24) + R(31);
                                    LFS(0, R(1) + 16);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(29) + 0);
                                    LFS(1, R(1) + 16);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x8019850Cu, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                                    }
                                }
                            } while (0);
                            R(0) = R(26) & 0x8u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = gm_u32(R(29) + 0);
                                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                R(3) = gm_u32(R(3) + 256);
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = -1;
                                } else {
                                    R(4) = gm_u32(R(4) + 156);
                                }
                                R(5) = R(1) + 64;
                                BL(0x80198588u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
                                R(4) = gm_u32(R(1) + 20);
                                if (CMPS(R(4), 0) >= 0) {
                                    R(3) = gm_u32(R(29) + 0);
                                    R(4) = gm_u32(R(1) + 76);
                                    if (CMPS(R(3), 0) != 0) {
                                        BL(0x801985C4u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                                    }
                                } else {
                                    R(3) = gm_u32(R(29) + 0);
                                    R(0) = gm_u32(R(1) + 76);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    R(4) = R(0) + R(4);
                                    if (!CR_BIT(ctx, 2)) {
                                        BL(0x801985ACu, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                                    }
                                }
                            }
                            R(0) = R(26) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(29) + 0);
                                LFS(1, R(1) + 28);
                                if (CMPS(R(3), 0) != 0) {
                                    BL(0x801985E0u, hle_SetPan__Q44nw4r3snd6detail10BasicSoundFf);
                                }
                            }
                        }
                    }
                    R(3) = R(24);
                    R(4) = R(29);
                    R(5) = R(25);
                    R(6) = R(28);
                    BL(0x801985F4u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = R(25);
                    R(3) = gm_u32(R(3) + 256);
                    BL(0x80198604u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                    if (CMPS(R(3), 1) == 0) {
                        R(4) = R(29);
                        R(3) = R(1) + 8;
                        BL(0x80198618u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                        R(3) = gm_u32(R(1) + 8);
                        if (CMPS(R(3), 0) != 0) {
                            R(5) = R(27);
                            R(4) = 0;
                            BL(0x80198630u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                        }
                        R(3) = R(1) + 8;
                        BL(0x80198638u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                    }
                } else {
                    NV_R(29, 0);
                }
            }
        } else {
            NV_R(29, 0);
        }
    } else {
        NV_R(29, 0);
    }
    R(11) = R(1) + 128;
    R(3) = R(29);
    BL(0x8019864Cu, __restore_gpr_entry_802DCDB4);
}

/* 0x80198660: calls fn_8019DC90, fn_80275760, nw4r::snd::SoundStartable::detail_HoldSound,
 * SndAudioMgr::setSoundPosition, NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_98660(GM_CTX) {
    I2_FN(0x80198660u);
    int brk_80198710 = 0;
    int brk_801987f0 = 0;
    NV_R(27, R(3));
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    BL(0x80198690u, hle_fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        do {
            R(0) = gm_u32(R(27) + 84);
            R(4) = R(27);
            R(3) = 0;
            ctx->ctr = R(0);
            if (CMPU(R(0), 0x0u) > 0) {
                for (;;) {
                    R(5) = gm_u32(R(4) + 100);
                    if (CMPS(R(5), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(0) = -1;
                        } else {
                            R(0) = gm_u32(R(5) + 156);
                        }
                        if (CMPU(R(28), R(0)) == 0) {
                            if (CMPS(R(29), 0) != 0) {
                                R(0) = gm_u32(R(4) + 104);
                                if (CMPS(R(29), R(0)) == 0) {
                                    R(0) = (int32_t)R(3) * 20;
                                    R(3) = R(27) + R(0);
                                    NV_R(26, R(3) + 100);
                                    brk_80198710 = 1;
                                    break;
                                }
                            }
                        }
                    }
                    R(4) = R(4) + 20;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                }
                if (brk_80198710) break;
            }
            NV_R(26, 0);
        } while (0);
        brk_80198710 = 0;
        do {
            if (CMPS(R(26), 0) == 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(28);
                R(3) = gm_u32(R(3) + 256);
                BL(0x80198728u, hle_fn_80275760);
                R(0) = R(3) & 0xFu;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 4;
                }
                R(6) = gm_u32(R(27) + 84);
                R(5) = R(27);
                R(0) = R(0) & 0xFFu;
                R(4) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    for (;;) {
                        R(3) = gm_u32(R(5) + 100);
                        if (CMPS(R(3), 0) != 0) {
                            if (CR_BIT(ctx, 2)) {
                                R(3) = -1;
                            } else {
                                R(3) = gm_u32(R(3) + 156);
                            }
                            if (CMPU(R(28), R(3)) == 0) {
                                R(4) = R(4) + 1;
                                if (CMPS(R(4), R(0)) >= 0) {
                                    NV_R(26, 0);
                                    brk_801987f0 = 1;
                                    break;
                                }
                            }
                        }
                        R(5) = R(5) + 20;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                    if (brk_801987f0) break;
                }
                R(3) = R(27);
                R(4) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(3) + 100);
                        if (CMPS(R(0), 0) != 0) {
                            R(3) = R(3) + 20;
                            R(4) = R(4) + 1;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        } else {
                            if (CMPS(R(29), 0) != 0) {
                                R(0) = (int32_t)R(4) * 20;
                                R(3) = R(27) + R(0);
                                gm_set_u32(R(3) + 104, R(29));
                            }
                            R(0) = (int32_t)R(4) * 20;
                            LFS(0, F_1_DDC8);
                            R(3) = R(27) + R(0);
                            STFS(R(3) + 112, 0);
                            NV_R(26, R(3) + 100);
                            brk_801987f0 = 1;
                            break;
                        }
                    }
                    if (brk_801987f0) break;
                }
                NV_R(26, 0);
            }
        } while (0);
        brk_801987f0 = 0;
        if (CMPS(R(26), 0) == 0) {
            NV_R(26, 0);
        } else {
            R(3) = R(27);
            R(4) = R(26);
            R(5) = R(28);
            R(6) = 0;
            BL(0x8019880Cu, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
            R(0) = gm_u32(R(26) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(26);
                R(5) = R(30);
                BL(0x80198830u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
                R(3) = R(27);
                R(4) = R(26);
                R(5) = R(28);
                R(6) = R(31);
                BL(0x80198844u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
            } else {
                NV_R(26, 0);
            }
        }
    } else {
        NV_R(26, 0);
    }
    R(11) = R(1) + 32;
    R(3) = R(26);
    BL(0x80198858u, __restore_gpr_entry_802DCDBC);
}

/* 0x80198870: calls fn_8019DC90, fn_80275760, nw4r::snd::SoundStartable::detail_HoldSound,
 * SndAudioMgr::setSoundPosition, nw4r::snd::SoundArchive::GetSoundType,
 * nw4r::snd::SeqSoundHandle::__ct, nw4r::snd::detail::SeqSound::WriteVariable,
 * nw4r::snd::SeqSoundHandle::DetachSound, NMSndObjectBase::sendRemote; a 48-byte frame */
static void snd_98870(GM_CTX) {
    I2_FN(0x80198870u);
    int brk_80198928 = 0;
    int brk_80198a08 = 0;
    NV_R(26, R(3));
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    BL(0x801988A4u, hle_fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        do {
            R(0) = gm_u32(R(26) + 84);
            R(4) = R(26);
            R(3) = 0;
            ctx->ctr = R(0);
            if (CMPU(R(0), 0x0u) > 0) {
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(5) = gm_u32(R(4) + 100);
                    if (CMPS(R(5), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(0) = -1;
                        } else {
                            R(0) = gm_u32(R(5) + 156);
                        }
                        if (CMPU(R(27), R(0)) == 0) {
                            if (CMPS(R(28), 0) != 0) {
                                R(0) = gm_u32(R(4) + 104);
                                if (CMPS(R(28), R(0)) == 0) {
                                    R(0) = (int32_t)R(3) * 20;
                                    R(3) = R(26) + R(0);
                                    NV_R(25, R(3) + 100);
                                    brk_80198928 = 1;
                                    break;
                                }
                            }
                        }
                    }
                    R(4) = R(4) + 20;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                }
                if (brk_80198928) break;
            }
            NV_R(25, 0);
        } while (0);
        brk_80198928 = 0;
        do {
            if (CMPS(R(25), 0) == 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(27);
                R(3) = gm_u32(R(3) + 256);
                BL(0x80198940u, hle_fn_80275760);
                R(0) = R(3) & 0xFu;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 4;
                }
                R(6) = gm_u32(R(26) + 84);
                R(5) = R(26);
                R(0) = R(0) & 0xFFu;
                R(4) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    for (;;) {
                        R(3) = gm_u32(R(5) + 100);
                        if (CMPS(R(3), 0) != 0) {
                            if (CR_BIT(ctx, 2)) {
                                R(3) = -1;
                            } else {
                                R(3) = gm_u32(R(3) + 156);
                            }
                            if (CMPU(R(27), R(3)) == 0) {
                                R(4) = R(4) + 1;
                                if (CMPS(R(4), R(0)) >= 0) {
                                    NV_R(25, 0);
                                    brk_80198a08 = 1;
                                    break;
                                }
                            }
                        }
                        R(5) = R(5) + 20;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                    if (brk_80198a08) break;
                }
                R(3) = R(26);
                R(4) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(3) + 100);
                        if (CMPS(R(0), 0) != 0) {
                            R(3) = R(3) + 20;
                            R(4) = R(4) + 1;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        } else {
                            if (CMPS(R(28), 0) != 0) {
                                R(0) = (int32_t)R(4) * 20;
                                R(3) = R(26) + R(0);
                                gm_set_u32(R(3) + 104, R(28));
                            }
                            R(0) = (int32_t)R(4) * 20;
                            LFS(0, F_1_DDC8);
                            R(3) = R(26) + R(0);
                            STFS(R(3) + 112, 0);
                            NV_R(25, R(3) + 100);
                            brk_80198a08 = 1;
                            break;
                        }
                    }
                    if (brk_80198a08) break;
                }
                NV_R(25, 0);
            }
        } while (0);
        brk_80198a08 = 0;
        if (CMPS(R(25), 0) == 0) {
            NV_R(25, 0);
        } else {
            R(3) = R(26);
            R(4) = R(25);
            R(5) = R(27);
            R(6) = 0;
            BL(0x80198A24u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
            R(0) = gm_u32(R(25) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(25);
                R(5) = R(29);
                BL(0x80198A48u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(27);
                R(3) = gm_u32(R(3) + 256);
                BL(0x80198A58u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                if (CMPS(R(3), 1) == 0) {
                    R(4) = R(25);
                    R(3) = R(1) + 8;
                    BL(0x80198A6Cu, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                    R(3) = gm_u32(R(1) + 8);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = R(30);
                        R(4) = 0;
                        BL(0x80198A84u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                    }
                    R(3) = gm_u32(R(1) + 8);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = (uint32_t)(int16_t)R(28);
                        R(4) = 1;
                        BL(0x80198A9Cu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                    }
                    R(3) = R(1) + 8;
                    BL(0x80198AA4u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                }
                R(3) = R(26);
                R(4) = R(25);
                R(5) = R(27);
                R(6) = R(31);
                BL(0x80198AB8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
            } else {
                NV_R(25, 0);
            }
        }
    } else {
        NV_R(25, 0);
    }
    R(11) = R(1) + 48;
    R(3) = R(25);
    BL(0x80198ACCu, __restore_gpr_entry_802DCDB8);
}

/* 0x80198AE0: calls fn_8027A160, nw4r::snd::detail::BasicSound::Stop,
 * nw4r::snd::SoundHandle::DetachSound; a 48-byte frame */
static void snd_98ae0(GM_CTX) {
    I2_FN(0x80198AE0u);
    R(0) = 10;
    gm_set_u32(D_8042A490, R(4));
    NV_R(27, R(3));
    NV_R(26, R(3) + 8);
    gm_set_u32(D_8042A494, R(0));
    NV_R(28, 0);
    NV_R(29, 0);
    for (;;) {
        NV_R(31, gm_u32(R(27) + 12));
        NV_R(30, R(26) + 4);
        for (;;) {
            if (CMPU(R(31), R(30)) != 0) {
                GM_LOOP();
                R(4) = R(31);
                NV_R(31, gm_u32(R(31) + 0));
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(29));
                R(4) = R(4) - 264;
                BL(0x80198B34u, hle_fn_8027A160);
                R(3) = gm_u32(R(1) + 8);
                R(5) = gm_u32(D_8042A490);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = -1;
                } else {
                    R(4) = gm_u32(R(1) + 8);
                    R(0) = gm_u32(R(4) + 156);
                }
                if (CMPU(R(5), R(0)) == 0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = gm_u32(D_8042A494);
                    if (!CR_BIT(ctx, 2)) {
                        BL(0x80198B6Cu, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                }
                R(3) = R(1) + 8;
                BL(0x80198B74u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
            } else {
                break;
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(26, R(26) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(27, R(27) + 16);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            R(11) = R(1) + 48;
            return;
        }
    }
}

/* 0x80198BB0: calls __destroy_arr, NMSndObjectBase::__dt, __dl__FPv; a 16-byte frame */
static void snd_98bb0(GM_CTX) {
    I2_FN(0x80198BB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = GM_HA(FN_80069A00);
            R(5) = 20;
            R(4) = FN_80069A00;
            R(6) = 14;
            R(3) = R(3) + 100;
            BL(0x80198BF0u, __destroy_arr_802DCA98);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80198BFCu, hle___dt__15NMSndObjectBaseFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80198C0Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80198C30 SndObjctCmnMap::startSound: calls fn_8019DC90, fn_80275760,
 * nw4r::snd::SoundArchive::ReadSoundInfo, nw4r::snd::detail::BasicSound::Stop,
 * nw4r::snd::SoundStartable::detail_StartSound, Snd2DCalc::fn_8019ee20, SndAudioMgr::get3DCtrlFlag,
 * nw4r::snd::detail::BasicSound::SetVolume, nw4r::snd::detail::BasicSound::SetPlayerPriority,
 * nw4r::snd::detail::BasicSound::SetPan, NMSndObjectBase::sendRemote; a 128-byte frame */
static void snd_SndObjctCmnMap_startSound(GM_CTX) {
    I2_FN(0x80198C30u);
    NV_R(25, R(3));
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    BL(0x80198C5Cu, hle_fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = R(26);
        R(3) = gm_u32(R(3) + 256);
        BL(0x80198C7Cu, hle_fn_80275760);
        R(5) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        NV_R(31, R(3) & 0xFu);
        R(4) = R(26);
        R(3) = gm_u32(R(5) + 256);
        BL(0x80198C90u, hle_fn_80275760);
        R(5) = R(3) & 0xF0u;
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(0) = (uint32_t)-(int32_t)R(5);
        R(4) = R(26);
        R(0) = R(0) |R(5);
        R(3) = gm_u32(R(3) + 256);
        NV_R(29, rotl32(R(0), 1) & 0x1u);
        R(5) = R(1) + 24;
        BL(0x80198CB4u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
        if (CMPS(R(31), 0) == 0) {
            NV_R(31, 2);
        }
        R(6) = gm_u32(R(1) + 36);
        R(8) = R(25);
        R(4) = 0;
        NV_R(30, -1);
        R(5) = -1;
        R(7) = 0;
        for (;;) {
            R(0) = gm_u32(R(25) + 84);
            R(3) = (uint32_t)(int16_t)R(7);
            if (CMPU(R(3), R(0)) < 0) {
                GM_LOOP();
                do {
                    R(3) = gm_u32(R(8) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(0) = -1;
                        } else {
                            R(0) = gm_u32(R(3) + 156);
                        }
                        if (CMPU(R(26), R(0)) == 0) {
                            R(3) = gm_u32(R(8) + 116);
                            R(4) = R(4) + 1;
                            R(0) = R(3) - 1;
                            gm_set_u32(R(8) + 116, R(0));
                            if (CMPS(R(6), R(0)) <= 0) {
                                break;
                            } else {
                                R(6) = R(0);
                                NV_R(30, R(7));
                                break;
                            }
                        }
                    }
                    R(0) = (uint32_t)(int16_t)R(5);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(3), 0) == 0) {
                            R(5) = R(7);
                        }
                    }
                } while (0);
                R(8) = R(8) + 20;
                R(7) = R(7) + 1;
            } else {
                break;
            }
        }
        R(3) = R(4) & 0xFFFFu;
        R(0) = R(31) & 0xFFu;
        if (CMPS(R(3), R(0)) < 0) {
            NV_R(29, (uint32_t)(int16_t)R(5));
        } else {
            if (CMPS(R(29), 0) == 0) {
                R(0) = (uint32_t)(int16_t)R(30);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = (int32_t)R(0) * 20;
                    R(3) = R(25) + R(0);
                    R(3) = gm_u32(R(3) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0;
                        BL(0x80198D98u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                }
                NV_R(29, (uint32_t)(int16_t)R(30));
            } else {
                NV_R(29, -1);
            }
        }
        do {
            if (CMPS(R(29), 0) >= 0) {
                R(0) = gm_u32(R(25) + 84);
                if (CMPU(R(29), R(0)) < 0) {
                    R(0) = (int32_t)R(29) * 20;
                    LFS(0, F_1_DDD0);
                    R(3) = R(25) + R(0);
                    STFS(R(3) + 112, 0);
                    R(0) = gm_u32(R(1) + 36);
                    gm_set_u32(R(3) + 116, R(0));
                    break;
                }
            }
            NV_R(29, -1);
        } while (0);
        if (CMPS(R(29), 0) >= 0) {
            NV_R(31, (int32_t)R(29) * 20);
            R(0) = R(25) + R(31);
            { uint32_t a_ = R(0); R(30) = a_ + 0x64u; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            if (CR_BIT(ctx, 2)) {
                NV_R(30, 0);
            } else {
                R(3) = R(25);
                R(4) = R(30);
                R(5) = R(26);
                R(6) = 0;
                BL(0x80198E0Cu, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
                R(0) = gm_u32(R(30) + 0);
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, F_1_DDD0);
                    R(0) = 0;
                    LFS(0, F_0_DDD4);
                    R(5) = R(27);
                    STFS(R(1) + 8, 1);
                    R(4) = R(1) + 8;
                    R(6) = 0;
                    gm_set_u32(R(1) + 12, R(0));
                    STFS(R(1) + 16, 1);
                    STFS(R(1) + 20, 0);
                    R(3) = gm_u32(R(25) + 92);
                    BL(0x80198E50u, hle_fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul);
                    if (CMPS(R(29), 0) >= 0) {
                        R(4) = gm_u32(R(30) + 0);
                        if (CMPS(R(4), 0) != 0) {
                            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                            if (CR_BIT(ctx, 2)) {
                                R(4) = -1;
                            } else {
                                R(4) = gm_u32(R(4) + 156);
                            }
                            do {
                                BL(0x80198E7Cu, hle_get3DCtrlFlag__11SndAudioMgrFUl);
                                NV_R(27, ~(R(3) | R(3)));
                                R(0) = R(27) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                                    R(0) = gm_u32(R(3) + 20);
                                    if (CMPS(R(0), 3) != 0) {
                                        if (CMPS(R(0), 2) != 0) {
                                            break;
                                        } else {
                                            R(0) = gm_u32(R(3) + 16);
                                            if (CMPS(R(0), 3) != 0) {
                                                break;
                                            }
                                        }
                                    }
                                    R(3) = R(25) + R(31);
                                    LFS(0, R(1) + 8);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(30) + 0);
                                    LFS(1, R(1) + 8);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x80198EF8u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                                    }
                                } else {
                                    R(3) = R(25) + R(31);
                                    LFS(0, R(1) + 8);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(30) + 0);
                                    LFS(1, R(1) + 8);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x80198EACu, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                                    }
                                }
                            } while (0);
                            R(0) = R(27) & 0x8u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = gm_u32(R(30) + 0);
                                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                R(3) = gm_u32(R(3) + 256);
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = -1;
                                } else {
                                    R(4) = gm_u32(R(4) + 156);
                                }
                                R(5) = R(1) + 56;
                                BL(0x80198F28u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
                                R(4) = gm_u32(R(1) + 12);
                                if (CMPS(R(4), 0) >= 0) {
                                    R(3) = gm_u32(R(30) + 0);
                                    R(4) = gm_u32(R(1) + 68);
                                    if (CMPS(R(3), 0) != 0) {
                                        BL(0x80198F64u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                                    }
                                } else {
                                    R(3) = gm_u32(R(30) + 0);
                                    R(0) = gm_u32(R(1) + 68);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    R(4) = R(0) + R(4);
                                    if (!CR_BIT(ctx, 2)) {
                                        BL(0x80198F4Cu, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                                    }
                                }
                            }
                            R(0) = R(27) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(30) + 0);
                                LFS(1, R(1) + 20);
                                if (CMPS(R(3), 0) != 0) {
                                    BL(0x80198F80u, hle_SetPan__Q44nw4r3snd6detail10BasicSoundFf);
                                }
                            }
                        }
                    }
                    R(3) = R(25);
                    R(4) = R(30);
                    R(5) = R(26);
                    R(6) = R(28);
                    BL(0x80198F94u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
                } else {
                    NV_R(30, 0);
                }
            }
        } else {
            NV_R(30, 0);
        }
    } else {
        NV_R(30, 0);
    }
    R(11) = R(1) + 128;
    R(3) = R(30);
    BL(0x80198FA8u, __restore_gpr_entry_802DCDB8);
}

/* 0x80198FC0 YetAnotherSoundPlayer: calls fn_8019DC90, fn_80275760,
 * nw4r::snd::SoundArchive::ReadSoundInfo, nw4r::snd::detail::BasicSound::Stop,
 * nw4r::snd::SoundStartable::detail_StartSound, Snd2DCalc::fn_8019ee20, SndAudioMgr::get3DCtrlFlag,
 * nw4r::snd::detail::BasicSound::SetVolume, nw4r::snd::detail::BasicSound::SetPlayerPriority,
 * nw4r::snd::detail::BasicSound::SetPan, NMSndObjectBase::sendRemote,
 * nw4r::snd::SoundArchive::GetSoundType, nw4r::snd::SeqSoundHandle::__ct,
 * nw4r::snd::detail::SeqSound::WriteVariable, nw4r::snd::SeqSoundHandle::DetachSound; a 128-byte
 * frame */
static void snd_YetAnotherSoundPlayer(GM_CTX) {
    I2_FN(0x80198FC0u);
    NV_R(24, R(3));
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    BL(0x80198FF0u, hle_fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = R(25);
        R(3) = gm_u32(R(3) + 256);
        BL(0x80199010u, hle_fn_80275760);
        R(5) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        NV_R(31, R(3) & 0xFu);
        R(4) = R(25);
        R(3) = gm_u32(R(5) + 256);
        BL(0x80199024u, hle_fn_80275760);
        R(5) = R(3) & 0xF0u;
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(0) = (uint32_t)-(int32_t)R(5);
        R(4) = R(25);
        R(0) = R(0) |R(5);
        R(3) = gm_u32(R(3) + 256);
        NV_R(29, rotl32(R(0), 1) & 0x1u);
        R(5) = R(1) + 32;
        BL(0x80199048u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
        if (CMPS(R(31), 0) == 0) {
            NV_R(31, 2);
        }
        R(6) = gm_u32(R(1) + 44);
        R(8) = R(24);
        R(4) = 0;
        NV_R(30, -1);
        R(5) = -1;
        R(7) = 0;
        for (;;) {
            R(0) = gm_u32(R(24) + 84);
            R(3) = (uint32_t)(int16_t)R(7);
            if (CMPU(R(3), R(0)) < 0) {
                GM_LOOP();
                do {
                    R(3) = gm_u32(R(8) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(0) = -1;
                        } else {
                            R(0) = gm_u32(R(3) + 156);
                        }
                        if (CMPU(R(25), R(0)) == 0) {
                            R(3) = gm_u32(R(8) + 116);
                            R(4) = R(4) + 1;
                            R(0) = R(3) - 1;
                            gm_set_u32(R(8) + 116, R(0));
                            if (CMPS(R(6), R(0)) <= 0) {
                                break;
                            } else {
                                R(6) = R(0);
                                NV_R(30, R(7));
                                break;
                            }
                        }
                    }
                    R(0) = (uint32_t)(int16_t)R(5);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(3), 0) == 0) {
                            R(5) = R(7);
                        }
                    }
                } while (0);
                R(8) = R(8) + 20;
                R(7) = R(7) + 1;
            } else {
                break;
            }
        }
        R(3) = R(4) & 0xFFFFu;
        R(0) = R(31) & 0xFFu;
        if (CMPS(R(3), R(0)) < 0) {
            NV_R(30, (uint32_t)(int16_t)R(5));
        } else {
            if (CMPS(R(29), 0) == 0) {
                R(0) = (uint32_t)(int16_t)R(30);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = (int32_t)R(0) * 20;
                    R(3) = R(24) + R(0);
                    R(3) = gm_u32(R(3) + 100);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0;
                        BL(0x80199128u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                }
                NV_R(30, (uint32_t)(int16_t)R(30));
            } else {
                NV_R(30, -1);
            }
        }
        do {
            if (CMPS(R(30), 0) >= 0) {
                R(0) = gm_u32(R(24) + 84);
                if (CMPU(R(30), R(0)) < 0) {
                    R(0) = (int32_t)R(30) * 20;
                    LFS(0, F_1_DDD0);
                    R(3) = R(24) + R(0);
                    STFS(R(3) + 112, 0);
                    R(0) = gm_u32(R(1) + 44);
                    gm_set_u32(R(3) + 116, R(0));
                    break;
                }
            }
            NV_R(30, -1);
        } while (0);
        if (CMPS(R(30), 0) >= 0) {
            NV_R(31, (int32_t)R(30) * 20);
            R(0) = R(24) + R(31);
            { uint32_t a_ = R(0); R(29) = a_ + 0x64u; ctx->xer_ca = R(29) < a_; }
            CR0(ctx, R(29));
            if (CR_BIT(ctx, 2)) {
                NV_R(29, 0);
            } else {
                R(3) = R(24);
                R(4) = R(29);
                R(5) = R(25);
                R(6) = 0;
                BL(0x8019919Cu, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
                R(0) = gm_u32(R(29) + 0);
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, F_1_DDD0);
                    R(0) = 0;
                    LFS(0, F_0_DDD4);
                    R(5) = R(26);
                    STFS(R(1) + 16, 1);
                    R(4) = R(1) + 16;
                    R(6) = 0;
                    gm_set_u32(R(1) + 20, R(0));
                    STFS(R(1) + 24, 1);
                    STFS(R(1) + 28, 0);
                    R(3) = gm_u32(R(24) + 92);
                    BL(0x801991E0u, hle_fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul);
                    if (CMPS(R(30), 0) >= 0) {
                        R(4) = gm_u32(R(29) + 0);
                        if (CMPS(R(4), 0) != 0) {
                            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                            if (CR_BIT(ctx, 2)) {
                                R(4) = -1;
                            } else {
                                R(4) = gm_u32(R(4) + 156);
                            }
                            do {
                                BL(0x8019920Cu, hle_get3DCtrlFlag__11SndAudioMgrFUl);
                                NV_R(26, ~(R(3) | R(3)));
                                R(0) = R(26) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                                    R(0) = gm_u32(R(3) + 20);
                                    if (CMPS(R(0), 3) != 0) {
                                        if (CMPS(R(0), 2) != 0) {
                                            break;
                                        } else {
                                            R(0) = gm_u32(R(3) + 16);
                                            if (CMPS(R(0), 3) != 0) {
                                                break;
                                            }
                                        }
                                    }
                                    R(3) = R(24) + R(31);
                                    LFS(0, R(1) + 16);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(29) + 0);
                                    LFS(1, R(1) + 16);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x80199288u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                                    }
                                } else {
                                    R(3) = R(24) + R(31);
                                    LFS(0, R(1) + 16);
                                    STFS(R(3) + 108, 0);
                                    R(3) = gm_u32(R(29) + 0);
                                    LFS(1, R(1) + 16);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(4) = 0;
                                        BL(0x8019923Cu, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                                    }
                                }
                            } while (0);
                            R(0) = R(26) & 0x8u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = gm_u32(R(29) + 0);
                                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                R(3) = gm_u32(R(3) + 256);
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = -1;
                                } else {
                                    R(4) = gm_u32(R(4) + 156);
                                }
                                R(5) = R(1) + 64;
                                BL(0x801992B8u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
                                R(4) = gm_u32(R(1) + 20);
                                if (CMPS(R(4), 0) >= 0) {
                                    R(3) = gm_u32(R(29) + 0);
                                    R(4) = gm_u32(R(1) + 76);
                                    if (CMPS(R(3), 0) != 0) {
                                        BL(0x801992F4u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                                    }
                                } else {
                                    R(3) = gm_u32(R(29) + 0);
                                    R(0) = gm_u32(R(1) + 76);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    R(4) = R(0) + R(4);
                                    if (!CR_BIT(ctx, 2)) {
                                        BL(0x801992DCu, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                                    }
                                }
                            }
                            R(0) = R(26) & 0x2u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(29) + 0);
                                LFS(1, R(1) + 28);
                                if (CMPS(R(3), 0) != 0) {
                                    BL(0x80199310u, hle_SetPan__Q44nw4r3snd6detail10BasicSoundFf);
                                }
                            }
                        }
                    }
                    R(3) = R(24);
                    R(4) = R(29);
                    R(5) = R(25);
                    R(6) = R(28);
                    BL(0x80199324u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = R(25);
                    R(3) = gm_u32(R(3) + 256);
                    BL(0x80199334u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                    if (CMPS(R(3), 1) == 0) {
                        R(4) = R(29);
                        R(3) = R(1) + 8;
                        BL(0x80199348u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                        R(3) = gm_u32(R(1) + 8);
                        if (CMPS(R(3), 0) != 0) {
                            R(5) = R(27);
                            R(4) = 0;
                            BL(0x80199360u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                        }
                        R(3) = R(1) + 8;
                        BL(0x80199368u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                    }
                } else {
                    NV_R(29, 0);
                }
            }
        } else {
            NV_R(29, 0);
        }
    } else {
        NV_R(29, 0);
    }
    R(11) = R(1) + 128;
    R(3) = R(29);
    BL(0x8019937Cu, __restore_gpr_entry_802DCDB4);
}

/* 0x80199390: calls fn_8019DC90, fn_80275760, nw4r::snd::SoundStartable::detail_HoldSound,
 * SndAudioMgr::setSoundPosition, NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_99390(GM_CTX) {
    I2_FN(0x80199390u);
    int brk_80199440 = 0;
    int brk_80199520 = 0;
    NV_R(27, R(3));
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    BL(0x801993C0u, hle_fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        do {
            R(0) = gm_u32(R(27) + 84);
            R(4) = R(27);
            R(3) = 0;
            ctx->ctr = R(0);
            if (CMPU(R(0), 0x0u) > 0) {
                for (;;) {
                    R(5) = gm_u32(R(4) + 100);
                    if (CMPS(R(5), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(0) = -1;
                        } else {
                            R(0) = gm_u32(R(5) + 156);
                        }
                        if (CMPU(R(28), R(0)) == 0) {
                            if (CMPS(R(29), 0) != 0) {
                                R(0) = gm_u32(R(4) + 104);
                                if (CMPS(R(29), R(0)) == 0) {
                                    R(0) = (int32_t)R(3) * 20;
                                    R(3) = R(27) + R(0);
                                    NV_R(26, R(3) + 100);
                                    brk_80199440 = 1;
                                    break;
                                }
                            }
                        }
                    }
                    R(4) = R(4) + 20;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                }
                if (brk_80199440) break;
            }
            NV_R(26, 0);
        } while (0);
        brk_80199440 = 0;
        do {
            if (CMPS(R(26), 0) == 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(28);
                R(3) = gm_u32(R(3) + 256);
                BL(0x80199458u, hle_fn_80275760);
                R(0) = R(3) & 0xFu;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 4;
                }
                R(6) = gm_u32(R(27) + 84);
                R(5) = R(27);
                R(0) = R(0) & 0xFFu;
                R(4) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    for (;;) {
                        R(3) = gm_u32(R(5) + 100);
                        if (CMPS(R(3), 0) != 0) {
                            if (CR_BIT(ctx, 2)) {
                                R(3) = -1;
                            } else {
                                R(3) = gm_u32(R(3) + 156);
                            }
                            if (CMPU(R(28), R(3)) == 0) {
                                R(4) = R(4) + 1;
                                if (CMPS(R(4), R(0)) >= 0) {
                                    NV_R(26, 0);
                                    brk_80199520 = 1;
                                    break;
                                }
                            }
                        }
                        R(5) = R(5) + 20;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                    if (brk_80199520) break;
                }
                R(3) = R(27);
                R(4) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(3) + 100);
                        if (CMPS(R(0), 0) != 0) {
                            R(3) = R(3) + 20;
                            R(4) = R(4) + 1;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        } else {
                            if (CMPS(R(29), 0) != 0) {
                                R(0) = (int32_t)R(4) * 20;
                                R(3) = R(27) + R(0);
                                gm_set_u32(R(3) + 104, R(29));
                            }
                            R(0) = (int32_t)R(4) * 20;
                            LFS(0, F_1_DDD0);
                            R(3) = R(27) + R(0);
                            STFS(R(3) + 112, 0);
                            NV_R(26, R(3) + 100);
                            brk_80199520 = 1;
                            break;
                        }
                    }
                    if (brk_80199520) break;
                }
                NV_R(26, 0);
            }
        } while (0);
        brk_80199520 = 0;
        if (CMPS(R(26), 0) == 0) {
            NV_R(26, 0);
        } else {
            R(3) = R(27);
            R(4) = R(26);
            R(5) = R(28);
            R(6) = 0;
            BL(0x8019953Cu, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
            R(0) = gm_u32(R(26) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(26);
                R(5) = R(30);
                BL(0x80199560u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
                R(3) = R(27);
                R(4) = R(26);
                R(5) = R(28);
                R(6) = R(31);
                BL(0x80199574u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
            } else {
                NV_R(26, 0);
            }
        }
    } else {
        NV_R(26, 0);
    }
    R(11) = R(1) + 32;
    R(3) = R(26);
    BL(0x80199588u, __restore_gpr_entry_802DCDBC);
}

/* 0x801995A0: calls fn_8019DC90, fn_80275760, nw4r::snd::SoundStartable::detail_HoldSound,
 * SndAudioMgr::setSoundPosition, nw4r::snd::SoundArchive::GetSoundType,
 * nw4r::snd::SeqSoundHandle::__ct, nw4r::snd::detail::SeqSound::WriteVariable,
 * nw4r::snd::SeqSoundHandle::DetachSound, NMSndObjectBase::sendRemote; a 48-byte frame */
static void snd_995a0(GM_CTX) {
    I2_FN(0x801995A0u);
    int brk_80199658 = 0;
    int brk_80199738 = 0;
    NV_R(26, R(3));
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    BL(0x801995D4u, hle_fn_8019DC90);
    if (CMPS(R(3), 0) == 0) {
        do {
            R(0) = gm_u32(R(26) + 84);
            R(4) = R(26);
            R(3) = 0;
            ctx->ctr = R(0);
            if (CMPU(R(0), 0x0u) > 0) {
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(5) = gm_u32(R(4) + 100);
                    if (CMPS(R(5), 0) != 0) {
                        if (CR_BIT(ctx, 2)) {
                            R(0) = -1;
                        } else {
                            R(0) = gm_u32(R(5) + 156);
                        }
                        if (CMPU(R(27), R(0)) == 0) {
                            if (CMPS(R(28), 0) != 0) {
                                R(0) = gm_u32(R(4) + 104);
                                if (CMPS(R(28), R(0)) == 0) {
                                    R(0) = (int32_t)R(3) * 20;
                                    R(3) = R(26) + R(0);
                                    NV_R(25, R(3) + 100);
                                    brk_80199658 = 1;
                                    break;
                                }
                            }
                        }
                    }
                    R(4) = R(4) + 20;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                }
                if (brk_80199658) break;
            }
            NV_R(25, 0);
        } while (0);
        brk_80199658 = 0;
        do {
            if (CMPS(R(25), 0) == 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(27);
                R(3) = gm_u32(R(3) + 256);
                BL(0x80199670u, hle_fn_80275760);
                R(0) = R(3) & 0xFu;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 4;
                }
                R(6) = gm_u32(R(26) + 84);
                R(5) = R(26);
                R(0) = R(0) & 0xFFu;
                R(4) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    for (;;) {
                        R(3) = gm_u32(R(5) + 100);
                        if (CMPS(R(3), 0) != 0) {
                            if (CR_BIT(ctx, 2)) {
                                R(3) = -1;
                            } else {
                                R(3) = gm_u32(R(3) + 156);
                            }
                            if (CMPU(R(27), R(3)) == 0) {
                                R(4) = R(4) + 1;
                                if (CMPS(R(4), R(0)) >= 0) {
                                    NV_R(25, 0);
                                    brk_80199738 = 1;
                                    break;
                                }
                            }
                        }
                        R(5) = R(5) + 20;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                    if (brk_80199738) break;
                }
                R(3) = R(26);
                R(4) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(3) + 100);
                        if (CMPS(R(0), 0) != 0) {
                            R(3) = R(3) + 20;
                            R(4) = R(4) + 1;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        } else {
                            if (CMPS(R(28), 0) != 0) {
                                R(0) = (int32_t)R(4) * 20;
                                R(3) = R(26) + R(0);
                                gm_set_u32(R(3) + 104, R(28));
                            }
                            R(0) = (int32_t)R(4) * 20;
                            LFS(0, F_1_DDD0);
                            R(3) = R(26) + R(0);
                            STFS(R(3) + 112, 0);
                            NV_R(25, R(3) + 100);
                            brk_80199738 = 1;
                            break;
                        }
                    }
                    if (brk_80199738) break;
                }
                NV_R(25, 0);
            }
        } while (0);
        brk_80199738 = 0;
        if (CMPS(R(25), 0) == 0) {
            NV_R(25, 0);
        } else {
            R(3) = R(26);
            R(4) = R(25);
            R(5) = R(27);
            R(6) = 0;
            BL(0x80199754u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
            R(0) = gm_u32(R(25) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(25);
                R(5) = R(29);
                BL(0x80199778u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(27);
                R(3) = gm_u32(R(3) + 256);
                BL(0x80199788u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                if (CMPS(R(3), 1) == 0) {
                    R(4) = R(25);
                    R(3) = R(1) + 8;
                    BL(0x8019979Cu, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                    R(3) = gm_u32(R(1) + 8);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = R(30);
                        R(4) = 0;
                        BL(0x801997B4u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                    }
                    R(3) = gm_u32(R(1) + 8);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = (uint32_t)(int16_t)R(28);
                        R(4) = 1;
                        BL(0x801997CCu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                    }
                    R(3) = R(1) + 8;
                    BL(0x801997D4u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                }
                R(3) = R(26);
                R(4) = R(25);
                R(5) = R(27);
                R(6) = R(31);
                BL(0x801997E8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
            } else {
                NV_R(25, 0);
            }
        }
    } else {
        NV_R(25, 0);
    }
    R(11) = R(1) + 48;
    R(3) = R(25);
    BL(0x801997FCu, __restore_gpr_entry_802DCDB8);
}

/* 0x80199810: calls fn_8027A160, nw4r::snd::detail::BasicSound::Stop,
 * nw4r::snd::SoundHandle::DetachSound; a 48-byte frame */
static void snd_99810(GM_CTX) {
    I2_FN(0x80199810u);
    R(0) = 10;
    gm_set_u32(D_8042A498, R(4));
    NV_R(27, R(3));
    NV_R(26, R(3) + 8);
    gm_set_u32(D_8042A49C, R(0));
    NV_R(28, 0);
    NV_R(29, 0);
    for (;;) {
        NV_R(31, gm_u32(R(27) + 12));
        NV_R(30, R(26) + 4);
        for (;;) {
            if (CMPU(R(31), R(30)) != 0) {
                GM_LOOP();
                R(4) = R(31);
                NV_R(31, gm_u32(R(31) + 0));
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(29));
                R(4) = R(4) - 264;
                BL(0x80199864u, hle_fn_8027A160);
                R(3) = gm_u32(R(1) + 8);
                R(5) = gm_u32(D_8042A498);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = -1;
                } else {
                    R(4) = gm_u32(R(1) + 8);
                    R(0) = gm_u32(R(4) + 156);
                }
                if (CMPU(R(5), R(0)) == 0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = gm_u32(D_8042A49C);
                    if (!CR_BIT(ctx, 2)) {
                        BL(0x8019989Cu, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
                    }
                }
                R(3) = R(1) + 8;
                BL(0x801998A4u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
            } else {
                break;
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(26, R(26) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(27, R(27) + 16);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            R(11) = R(1) + 48;
            return;
        }
    }
}

/* 0x801998E0: calls fn_80199E60, fn_8019DC90, nw4r::snd::SoundStartable::detail_StartSound,
 * NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_998e0(GM_CTX) {
    I2_FN(0x801998E0u);
    int brk_8019997c = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x8019990Cu, hle_fn_80199E60);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
        R(4) = R(29);
        BL(0x80199928u, hle_fn_8019DC90);
        if (CMPS(R(3), 0) == 0) {
            do {
                R(0) = gm_u32(R(28) + 84);
                R(4) = R(28);
                R(3) = 0;
                ctx->ctr = R(0);
                if (CMPU(R(0), 0x0u) > 0) {
                    for (;;) {
                        R(0) = gm_u32(R(4) + 100);
                        if (CMPS(R(0), 0) != 0) {
                            R(4) = R(4) + 4;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        } else {
                            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(3) = R(28) + R(0);
                            NV_R(31, R(3) + 100);
                            brk_8019997c = 1;
                            break;
                        }
                    }
                    if (brk_8019997c) break;
                }
                NV_R(31, 0);
            } while (0);
            brk_8019997c = 0;
            if (CMPS(R(31), 0) == 0) {
                NV_R(31, 0);
            } else {
                R(3) = R(28);
                R(4) = R(31);
                R(5) = R(29);
                R(6) = 0;
                BL(0x80199998u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
                R(0) = gm_u32(R(31) + 0);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(28);
                    R(4) = R(31);
                    R(5) = R(29);
                    R(6) = R(30);
                    BL(0x801999C0u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
                } else {
                    NV_R(31, 0);
                }
            }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x801999F0: calls fn_80199E60, fn_8019DC90, nw4r::snd::SoundStartable::detail_StartSound,
 * NMSndObjectBase::sendRemote, nw4r::snd::SoundArchive::GetSoundType,
 * nw4r::snd::SeqSoundHandle::__ct, nw4r::snd::detail::SeqSound::WriteVariable,
 * nw4r::snd::SeqSoundHandle::DetachSound; a 48-byte frame */
static void snd_999f0(GM_CTX) {
    I2_FN(0x801999F0u);
    int brk_80199a8c = 0;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    BL(0x80199A18u, hle_fn_80199E60);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
        R(4) = R(28);
        BL(0x80199A34u, hle_fn_8019DC90);
        if (CMPS(R(3), 0) == 0) {
            do {
                R(0) = gm_u32(R(27) + 84);
                R(4) = R(27);
                R(3) = 0;
                ctx->ctr = R(0);
                if (CMPU(R(0), 0x0u) > 0) {
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(4) + 100);
                        if (CMPS(R(0), 0) != 0) {
                            R(4) = R(4) + 4;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        } else {
                            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(3) = R(27) + R(0);
                            NV_R(31, R(3) + 100);
                            brk_80199a8c = 1;
                            break;
                        }
                    }
                    if (brk_80199a8c) break;
                }
                NV_R(31, 0);
            } while (0);
            brk_80199a8c = 0;
            if (CMPS(R(31), 0) == 0) {
                NV_R(31, 0);
            } else {
                R(3) = R(27);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = 0;
                BL(0x80199AA8u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
                R(0) = gm_u32(R(31) + 0);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(27);
                    R(4) = R(31);
                    R(5) = R(28);
                    R(6) = R(30);
                    BL(0x80199AD0u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = R(28);
                    R(3) = gm_u32(R(3) + 256);
                    BL(0x80199AE0u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                    if (CMPS(R(3), 1) == 0) {
                        R(4) = R(31);
                        R(3) = R(1) + 8;
                        BL(0x80199AF4u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                        R(3) = gm_u32(R(1) + 8);
                        if (CMPS(R(3), 0) != 0) {
                            R(5) = R(29);
                            R(4) = 0;
                            BL(0x80199B0Cu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                        }
                        R(3) = R(1) + 8;
                        BL(0x80199B14u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                    }
                } else {
                    NV_R(31, 0);
                }
            }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 48;
}

/* 0x80199B40: calls fn_80199E60, fn_8019DC90, nw4r::snd::SoundStartable::detail_HoldSound,
 * NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_99b40(GM_CTX) {
    I2_FN(0x80199B40u);
    int brk_80199bf4 = 0;
    int brk_80199c3c = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80199B6Cu, hle_fn_80199E60);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
        R(4) = R(29);
        BL(0x80199B88u, hle_fn_8019DC90);
        if (CMPS(R(3), 0) == 0) {
            do {
                R(6) = gm_u32(R(28) + 84);
                R(4) = R(28);
                R(3) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    for (;;) {
                        R(5) = gm_u32(R(4) + 100);
                        if (CMPS(R(5), 0) != 0) {
                            if (CR_BIT(ctx, 2)) {
                                R(0) = -1;
                            } else {
                                R(0) = gm_u32(R(5) + 156);
                            }
                            if (CMPU(R(29), R(0)) == 0) {
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(28) + R(0);
                                NV_R(31, R(3) + 100);
                                brk_80199bf4 = 1;
                                break;
                            }
                        }
                        R(4) = R(4) + 4;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                    if (brk_80199bf4) break;
                }
                NV_R(31, 0);
            } while (0);
            brk_80199bf4 = 0;
            do {
                if (CMPS(R(31), 0) == 0) {
                    R(4) = R(28);
                    R(3) = 0;
                    ctx->ctr = R(6);
                    if (CMPU(R(6), 0x0u) > 0) {
                        for (;;) {
                            R(0) = gm_u32(R(4) + 100);
                            if (CMPS(R(0), 0) != 0) {
                                R(4) = R(4) + 4;
                                R(3) = R(3) + 1;
                                ctx->ctr--;
                                if (ctx->ctr != 0) {
                                    GM_LOOP();
                                } else {
                                    break;
                                }
                            } else {
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(28) + R(0);
                                NV_R(31, R(3) + 100);
                                brk_80199c3c = 1;
                                break;
                            }
                        }
                        if (brk_80199c3c) break;
                    }
                    NV_R(31, 0);
                }
            } while (0);
            brk_80199c3c = 0;
            if (CMPS(R(31), 0) == 0) {
                NV_R(31, 0);
            } else {
                R(3) = R(28);
                R(4) = R(31);
                R(5) = R(29);
                R(6) = 0;
                BL(0x80199C58u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
                R(0) = gm_u32(R(31) + 0);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(28);
                    R(4) = R(31);
                    R(5) = R(29);
                    R(6) = R(30);
                    BL(0x80199C80u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
                } else {
                    NV_R(31, 0);
                }
            }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80199CB0: calls fn_80199E60, fn_8019DC90, nw4r::snd::SoundStartable::detail_HoldSound,
 * nw4r::snd::SoundArchive::GetSoundType, nw4r::snd::SeqSoundHandle::__ct,
 * nw4r::snd::detail::SeqSound::WriteVariable, nw4r::snd::SeqSoundHandle::DetachSound,
 * NMSndObjectBase::sendRemote; a 48-byte frame */
static void snd_99cb0(GM_CTX) {
    I2_FN(0x80199CB0u);
    int brk_80199d64 = 0;
    int brk_80199dac = 0;
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(5));
    NV_R(31, R(6));
    BL(0x80199CD8u, hle_fn_80199E60);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
        R(4) = R(29);
        BL(0x80199CF4u, hle_fn_8019DC90);
        if (CMPS(R(3), 0) == 0) {
            do {
                R(6) = gm_u32(R(28) + 84);
                R(4) = R(28);
                R(3) = 0;
                ctx->ctr = R(6);
                if (CMPU(R(6), 0x0u) > 0) {
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(5) = gm_u32(R(4) + 100);
                        if (CMPS(R(5), 0) != 0) {
                            if (CR_BIT(ctx, 2)) {
                                R(0) = -1;
                            } else {
                                R(0) = gm_u32(R(5) + 156);
                            }
                            if (CMPU(R(29), R(0)) == 0) {
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(28) + R(0);
                                NV_R(27, R(3) + 100);
                                brk_80199d64 = 1;
                                break;
                            }
                        }
                        R(4) = R(4) + 4;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                    if (brk_80199d64) break;
                }
                NV_R(27, 0);
            } while (0);
            brk_80199d64 = 0;
            do {
                if (CMPS(R(27), 0) == 0) {
                    R(4) = R(28);
                    R(3) = 0;
                    ctx->ctr = R(6);
                    if (CMPU(R(6), 0x0u) > 0) {
                        for (;;) {
                            R(0) = gm_u32(R(4) + 100);
                            if (CMPS(R(0), 0) != 0) {
                                R(4) = R(4) + 4;
                                R(3) = R(3) + 1;
                                ctx->ctr--;
                                if (ctx->ctr != 0) {
                                    GM_LOOP();
                                } else {
                                    break;
                                }
                            } else {
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(28) + R(0);
                                NV_R(27, R(3) + 100);
                                brk_80199dac = 1;
                                break;
                            }
                        }
                        if (brk_80199dac) break;
                    }
                    NV_R(27, 0);
                }
            } while (0);
            brk_80199dac = 0;
            if (CMPS(R(27), 0) == 0) {
                NV_R(27, 0);
            } else {
                R(3) = R(28);
                R(4) = R(27);
                R(5) = R(29);
                R(6) = 0;
                BL(0x80199DC8u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
                R(0) = gm_u32(R(27) + 0);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = R(29);
                    R(3) = gm_u32(R(3) + 256);
                    BL(0x80199DECu, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
                    if (CMPS(R(3), 1) == 0) {
                        R(4) = R(27);
                        R(3) = R(1) + 8;
                        BL(0x80199E00u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                        R(3) = gm_u32(R(1) + 8);
                        if (CMPS(R(3), 0) != 0) {
                            R(5) = R(30);
                            R(4) = 0;
                            BL(0x80199E18u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                        }
                        R(3) = R(1) + 8;
                        BL(0x80199E20u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
                    }
                    R(3) = R(28);
                    R(4) = R(27);
                    R(5) = R(29);
                    R(6) = R(31);
                    BL(0x80199E34u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
                } else {
                    NV_R(27, 0);
                }
            }
            R(3) = R(27);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 48;
}

/* 0x80199E60: a leaf */
static void snd_99e60(GM_CTX) {
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 8) >= 0) {
        if (CMPS(R(0), 17) <= 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80199E90: calls nw4r::snd::SoundStartable::detail_StartSound, fn_80275760, fn_8019B220; a
 * 32-byte frame */
static void snd_99e90(GM_CTX) {
    I2_FN(0x80199E90u);
    int brk_80199efc = 0;
    do {
        NV_R(30, R(5));
        NV_R(29, R(4));
        R(4) = 0;
        NV_R(28, R(3));
        R(5) = R(28);
        R(0) = gm_u32(R(3) + 84);
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 100);
                if (CMPS(R(0), 0) != 0) {
                    R(5) = R(5) + 4;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    NV_R(31, R(3) + 100);
                    brk_80199efc = 1;
                    break;
                }
            }
            if (brk_80199efc) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_80199efc = 0;
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x80199F18u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(30), 0) == 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(29);
                R(3) = gm_u32(R(3) + 256);
                BL(0x80199F6Cu, hle_fn_80275760);
                R(6) = R(3);
                R(3) = gm_u32(D_8042A4A0);
                R(5) = gm_u32(R(28) + 88);
                R(4) = R(31);
                BL(0x80199F80u, hle_fn_8019B220);
            } else {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = R(29);
                R(3) = gm_u32(R(3) + 256);
                BL(0x80199F44u, hle_fn_80275760);
                R(6) = R(3);
                R(3) = gm_u32(D_8042A4A0);
                R(4) = R(31);
                R(5) = R(30);
                BL(0x80199F58u, hle_fn_8019B220);
            }
            R(3) = R(31);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x80199FB0 SndObjctPly::startSound: calls nw4r::snd::SoundStartable::detail_StartSound,
 * NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_SndObjctPly_startSound(GM_CTX) {
    I2_FN(0x80199FB0u);
    int brk_8019a024 = 0;
    do {
        NV_R(30, R(5));
        NV_R(29, R(4));
        R(4) = 0;
        NV_R(28, R(3));
        R(5) = R(28);
        R(0) = gm_u32(R(3) + 84);
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(5) = R(5) + 8;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    LFS(0, F_1_DDD8);
                    R(3) = R(3) + R(0);
                    STFS(R(3) + 120, 0);
                    NV_R(31, R(3) + 116);
                    brk_8019a024 = 1;
                    break;
                }
            }
            if (brk_8019a024) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_8019a024 = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8019A040u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x8019A068u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x8019A0A0 SndObjctPly::holdSound: calls nw4r::snd::SoundStartable::detail_HoldSound,
 * NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_SndObjctPly_holdSound(GM_CTX) {
    I2_FN(0x8019A0A0u);
    int brk_8019a124 = 0;
    int brk_8019a174 = 0;
    do {
        NV_R(30, R(5));
        R(5) = 0;
        NV_R(29, R(4));
        NV_R(28, R(3));
        R(6) = R(28);
        R(8) = gm_u32(R(3) + 84);
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(7) = gm_u32(R(6) + 116);
                if (CMPS(R(7), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(7) + 156);
                    }
                    if (CMPU(R(4), R(0)) == 0) {
                        R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                        R(4) = R(3) + R(0);
                        NV_R(31, R(4) + 116);
                        brk_8019a124 = 1;
                        break;
                    }
                }
                R(6) = R(6) + 8;
                R(5) = R(5) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            if (brk_8019a124) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_8019a124 = 0;
    do {
        if (CMPS(R(31), 0) == 0) {
            R(5) = R(28);
            R(4) = 0;
            ctx->ctr = R(8);
            if (CMPU(R(8), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(5) + 116);
                    if (CMPS(R(0), 0) != 0) {
                        R(5) = R(5) + 8;
                        R(4) = R(4) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                        LFS(0, F_1_DDD8);
                        R(3) = R(3) + R(0);
                        STFS(R(3) + 120, 0);
                        NV_R(31, R(3) + 116);
                        brk_8019a174 = 1;
                        break;
                    }
                }
                if (brk_8019a174) break;
            }
            NV_R(31, 0);
        }
    } while (0);
    brk_8019a174 = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8019A190u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x8019A1B8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x8019A1F0 SndObjctPly::startSound: calls nw4r::snd::SoundStartable::detail_StartSound,
 * NMSndObjectBase::sendRemote, nw4r::snd::SoundArchive::GetSoundType,
 * nw4r::snd::SeqSoundHandle::__ct, nw4r::snd::detail::SeqSound::WriteVariable,
 * nw4r::snd::SeqSoundHandle::DetachSound; a 48-byte frame */
static void snd_SndObjctPly_startSound_2(GM_CTX) {
    I2_FN(0x8019A1F0u);
    int brk_8019a264 = 0;
    do {
        R(0) = gm_u32(R(3) + 84);
        NV_R(28, R(4));
        NV_R(27, R(3));
        NV_R(29, R(5));
        NV_R(30, R(6));
        R(4) = 0;
        R(5) = R(27);
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(5) = R(5) + 8;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    LFS(0, F_1_DDD8);
                    R(3) = R(3) + R(0);
                    STFS(R(3) + 120, 0);
                    NV_R(31, R(3) + 116);
                    brk_8019a264 = 1;
                    break;
                }
            }
            if (brk_8019a264) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_8019a264 = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x8019A280u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(27);
            R(4) = R(31);
            R(5) = R(28);
            R(6) = R(30);
            BL(0x8019A2A8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(28);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8019A2B8u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(31);
                R(3) = R(1) + 8;
                BL(0x8019A2CCu, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(29);
                    R(4) = 0;
                    BL(0x8019A2E4u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x8019A2ECu, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
        } else {
            NV_R(31, 0);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(31);
    BL(0x8019A300u, __restore_gpr_entry_802DCDC0);
}

/* 0x8019A310 SndObjctPly::holdSound: calls nw4r::snd::SoundStartable::detail_HoldSound,
 * NMSndObjectBase::sendRemote, nw4r::snd::SoundArchive::GetSoundType,
 * nw4r::snd::SeqSoundHandle::__ct, nw4r::snd::detail::SeqSound::WriteVariable,
 * nw4r::snd::SeqSoundHandle::DetachSound; a 48-byte frame */
static void snd_SndObjctPly_holdSound_2(GM_CTX) {
    I2_FN(0x8019A310u);
    int brk_8019a394 = 0;
    int brk_8019a3e4 = 0;
    do {
        R(8) = gm_u32(R(3) + 84);
        NV_R(30, R(5));
        NV_R(28, R(3));
        NV_R(31, R(6));
        NV_R(29, R(4));
        R(5) = 0;
        R(6) = R(28);
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(7) = gm_u32(R(6) + 116);
                if (CMPS(R(7), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(7) + 156);
                    }
                    if (CMPU(R(4), R(0)) == 0) {
                        R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                        R(4) = R(3) + R(0);
                        NV_R(27, R(4) + 116);
                        brk_8019a394 = 1;
                        break;
                    }
                }
                R(6) = R(6) + 8;
                R(5) = R(5) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            if (brk_8019a394) break;
        }
        NV_R(27, 0);
    } while (0);
    brk_8019a394 = 0;
    do {
        if (CMPS(R(27), 0) == 0) {
            R(5) = R(28);
            R(4) = 0;
            ctx->ctr = R(8);
            if (CMPU(R(8), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(5) + 116);
                    if (CMPS(R(0), 0) != 0) {
                        R(5) = R(5) + 8;
                        R(4) = R(4) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                        LFS(0, F_1_DDD8);
                        R(3) = R(3) + R(0);
                        STFS(R(3) + 120, 0);
                        NV_R(27, R(3) + 116);
                        brk_8019a3e4 = 1;
                        break;
                    }
                }
                if (brk_8019a3e4) break;
            }
            NV_R(27, 0);
        }
    } while (0);
    brk_8019a3e4 = 0;
    if (CMPS(R(27), 0) == 0) {
        NV_R(27, 0);
    } else {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8019A400u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(27);
            R(5) = R(29);
            R(6) = R(31);
            BL(0x8019A428u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(29);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8019A438u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(27);
                R(3) = R(1) + 8;
                BL(0x8019A44Cu, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(30);
                    R(4) = 0;
                    BL(0x8019A464u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x8019A46Cu, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
        } else {
            NV_R(27, 0);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(27);
    BL(0x8019A480u, __restore_gpr_entry_802DCDC0);
}

/* 0x8019A490 SndObjctPly::startSound: calls nw4r::snd::SoundStartable::detail_StartSound,
 * SndAudioMgr::setSoundPosition, NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_SndObjctPly_startSound_3(GM_CTX) {
    I2_FN(0x8019A490u);
    int brk_8019a504 = 0;
    do {
        R(0) = gm_u32(R(3) + 84);
        NV_R(28, R(4));
        NV_R(27, R(3));
        NV_R(29, R(5));
        NV_R(30, R(6));
        R(4) = 0;
        R(5) = R(27);
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(5) = R(5) + 8;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    LFS(0, F_1_DDD8);
                    R(3) = R(3) + R(0);
                    STFS(R(3) + 120, 0);
                    NV_R(31, R(3) + 116);
                    brk_8019a504 = 1;
                    break;
                }
            }
            if (brk_8019a504) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_8019a504 = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x8019A520u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(31);
            R(5) = R(29);
            BL(0x8019A544u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
            R(3) = R(27);
            R(4) = R(31);
            R(5) = R(28);
            R(6) = R(30);
            BL(0x8019A558u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(31, 0);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(31);
    BL(0x8019A56Cu, __restore_gpr_entry_802DCDC0);
}

/* 0x8019A580 SndObjctPly::holdSound: calls nw4r::snd::SoundStartable::detail_HoldSound,
 * SndAudioMgr::setSoundPosition, NMSndObjectBase::sendRemote; a 32-byte frame */
static void snd_SndObjctPly_holdSound_3(GM_CTX) {
    I2_FN(0x8019A580u);
    int brk_8019a604 = 0;
    int brk_8019a654 = 0;
    do {
        R(8) = gm_u32(R(3) + 84);
        NV_R(30, R(5));
        NV_R(28, R(3));
        NV_R(31, R(6));
        NV_R(29, R(4));
        R(5) = 0;
        R(6) = R(28);
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(7) = gm_u32(R(6) + 116);
                if (CMPS(R(7), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(7) + 156);
                    }
                    if (CMPU(R(4), R(0)) == 0) {
                        R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                        R(4) = R(3) + R(0);
                        NV_R(27, R(4) + 116);
                        brk_8019a604 = 1;
                        break;
                    }
                }
                R(6) = R(6) + 8;
                R(5) = R(5) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            if (brk_8019a604) break;
        }
        NV_R(27, 0);
    } while (0);
    brk_8019a604 = 0;
    do {
        if (CMPS(R(27), 0) == 0) {
            R(5) = R(28);
            R(4) = 0;
            ctx->ctr = R(8);
            if (CMPU(R(8), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(5) + 116);
                    if (CMPS(R(0), 0) != 0) {
                        R(5) = R(5) + 8;
                        R(4) = R(4) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                        LFS(0, F_1_DDD8);
                        R(3) = R(3) + R(0);
                        STFS(R(3) + 120, 0);
                        NV_R(27, R(3) + 116);
                        brk_8019a654 = 1;
                        break;
                    }
                }
                if (brk_8019a654) break;
            }
            NV_R(27, 0);
        }
    } while (0);
    brk_8019a654 = 0;
    if (CMPS(R(27), 0) == 0) {
        NV_R(27, 0);
    } else {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8019A670u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(27);
            R(5) = R(30);
            BL(0x8019A694u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
            R(3) = R(28);
            R(4) = R(27);
            R(5) = R(29);
            R(6) = R(31);
            BL(0x8019A6A8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(27, 0);
        }
    }
    R(11) = R(1) + 32;
    R(3) = R(27);
    BL(0x8019A6BCu, __restore_gpr_entry_802DCDC0);
}

/* 0x8019A6D0 SndObjctPly::startFootSound: calls fn_80275720,
 * nw4r::snd::SoundStartable::detail_StartSound, fn_8019F050, fn_802D6F20,
 * nw4r::snd::detail::BasicSound::SetPitch, nw4r::snd::detail::BasicSound::SetVolume; a 80-byte
 * frame */
static void snd_SndObjctPly_startFootSound(GM_CTX) {
    I2_FN(0x8019A6D0u);
    int brk_8019a7ec = 0;
    ctx->f[29].u = ctx->f[1].u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 172);
    if (CMPU(R(0), 0x4u) <= 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(5) = 0;
        R(3) = gm_u32(R(3) + 256);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8019A738u, hle_fn_80275720);
            R(5) = R(3);
        }
        R(0) = gm_u8(R(5) + 7);
        if (CMPS(R(0), 70) == 0) {
            R(0) = gm_u8(R(5) + 8);
            if (CMPS(R(0), 79) == 0) {
                R(0) = gm_u8(R(5) + 9);
                if (CMPS(R(0), 79) == 0) {
                    R(0) = gm_u8(R(5) + 10);
                    if (CMPS(R(0), 84) == 0) {
                        R(0) = gm_u32(R(30) + 172);
                        if (CMPS(R(0), 4) == 0) {
                            NV_R(31, 227);
                        }
                        R(0) = gm_u8(R(30) + 180);
                        if (CMPS(R(0), 0) == 0) {
                            R(0) = 1;
                            gm_set_u8(R(30) + 180, R(0));
                            NV_R(31, R(31) + 1);
                        } else {
                            R(0) = 0;
                            gm_set_u8(R(30) + 180, R(0));
                        }
                    }
                }
            }
        }
        do {
            R(0) = gm_u32(R(30) + 84);
            R(4) = R(30);
            R(3) = 0;
            ctx->ctr = R(0);
            if (CMPU(R(0), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(4) + 116);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = R(4) + 8;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        R(0) = rotl32(R(3), 3) & 0xFFFFFFF8u;
                        LFS(0, F_1_DDD8);
                        R(3) = R(30) + R(0);
                        STFS(R(3) + 120, 0);
                        NV_R(29, R(3) + 116);
                        brk_8019a7ec = 1;
                        break;
                    }
                }
                if (brk_8019a7ec) break;
            }
            NV_R(29, 0);
        } while (0);
        brk_8019a7ec = 0;
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(30);
            R(4) = R(29);
            R(5) = R(31);
            R(6) = 0;
            BL(0x8019A808u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
            R(0) = gm_u32(R(29) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                LFS(31, F_1_DDD8);
                R(0) = gm_u32(R(3) + 20);
                ctx->f[30].u = ctx->f[31].u;
                if (CMPS(R(0), 17) == 0) {
                    ctx->f[1].u = ctx->f[29].u;
                    LFS(2, F_0_DDDC);
                    ctx->f[4].u = ctx->f[31].u;
                    LFS(3, F_3_DDE0);
                    LFS(5, F_1_5_DDE4);
                    BL(0x8019A84Cu, hle_fn_8019F050);
                    ctx->f[31].u = ctx->f[1].u;
                    LFS(2, F_0_DDDC);
                    ctx->f[1].u = ctx->f[29].u;
                    LFS(3, F_3_DDE0);
                    LFS(4, F_0_4_DDE8);
                    LFS(5, F_1_DDD8);
                    BL(0x8019A868u, hle_fn_8019F050);
                    ctx->f[30].u = ctx->f[1].u;
                }
                R(0) = gm_u32(R(30) + 176);
                R(3) = 0;
                if (CMPS(R(0), 0) == 0) {
                    R(3) = 5;
                } else {
                    if (CMPS(R(0), 3) == 0) {
                        R(3) = 10;
                    }
                }
                BL(0x8019A898u, hle_fn_802D6F20);
                R(3) = gm_u32(R(29) + 0);
                FS(1, F(31) * F(1));
                if (CMPS(R(3), 0) != 0) {
                    BL(0x8019A8ACu, hle_SetPitch__Q44nw4r3snd6detail10BasicSoundFf);
                }
                R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                R(0) = gm_u32(R(3) + 20);
                if (CMPS(R(0), 17) == 0) {
                    R(0) = gm_u32(R(30) + 84);
                    R(4) = R(30);
                    R(5) = R(30) + 116;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    if (CMPU(R(0), 0x0u) > 0) {
                        for (;;) {
                            R(0) = gm_u32(R(4) + 116);
                            if (CMPS(R(0), 0) != 0) {
                                if (CMPU(R(5), R(29)) == 0) {
                                    R(0) = rotl32(R(3), 3) & 0xFFFFFFF8u;
                                    F(0) = frsp(F(30));
                                    R(3) = R(30) + R(0);
                                    STFS(R(3) + 120, 30);
                                    LFS(1, R(30) + 100);
                                    R(3) = gm_u32(R(29) + 0);
                                    FS(1, F(1) * F(0));
                                    if (CMPS(R(3), 0) == 0) {
                                        R(3) = R(29);
                                        return;
                                    } else {
                                        R(4) = 0;
                                        BL(0x8019A918u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                                        R(3) = R(29);
                                        return;
                                    }
                                }
                            }
                            R(4) = R(4) + 8;
                            R(5) = R(5) + 8;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr != 0) {
                                GM_LOOP();
                            } else {
                                R(3) = R(29);
                                return;
                            }
                        }
                    }
                }
            } else {
                R(3) = 0;
                return;
            }
        }
        R(3) = R(29);
    } else {
        R(3) = 0;
    }
}

/* 0x8019A970: calls nw4r::snd::SoundActor::GetPlayingSoundCount,
 * nw4r::snd::detail::BasicSound::SetPitch; virtual calls; a 32-byte frame */
static void snd_SndObjctPly_fn_8019AAB0(GM_CTX) {
    I2_FN(0x8019A970u);
    cr_cmp_u(ctx, 0, R(4), 0x46u);
    NV_R(30, R(5));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(3) + 172);
        if (CMPU(R(0), 0x3u) <= 0) {
            R(0) = (int32_t)R(0) * 284;
            R(6) = GM_HA(D_802F5FA0);
            R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(6) = D_802F5FA0;
            R(0) = R(6) + R(0);
            R(4) = 1;
            NV_R(31, gm_u32(R(5) + R(0)));
            BL(0x8019A9CCu, hle_GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi);
            if (CMPS(R(3), 0) > 0) {
                R(12) = gm_u32(R(29) + 0);
                R(3) = R(29);
                R(4) = R(31);
                R(5) = 1;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                ctx->lr = 0x8019A9F0u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = R(3) & 0xFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
            }
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(4) = R(31);
            R(5) = R(30);
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            ctx->lr = 0x8019AA1Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = gm_u32(R(29) + 176);
            NV_R(31, R(3));
            if (CMPS(R(0), 3) != 0) {
                LFS(1, F_1_DDD8);
            } else {
                LFS(1, F_1_5_DDE4);
            }
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(3) + 0);
                if (CMPS(R(3), 0) != 0) {
                    BL(0x8019AA50u, hle_SetPitch__Q44nw4r3snd6detail10BasicSoundFf);
                }
            }
            R(3) = R(31);
            return;
        }
    }
    R(3) = 0;
}

/* 0x8019AA70: calls nw4r::snd::detail::BasicSound::SetPitch; virtual calls; a 16-byte frame */
static void snd_SndObjctPly_fn_8019ABB0(GM_CTX) {
    I2_FN(0x8019AA70u);
    cr_cmp_u(ctx, 0, R(4), 0x46u);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(3) + 172);
        if (CMPU(R(0), 0x3u) <= 0) {
            R(12) = gm_u32(R(3) + 0);
            R(0) = (int32_t)R(0) * 284;
            R(6) = GM_HA(D_802F5FA0);
            R(12) = gm_u32(R(12) + 40);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(6) = D_802F5FA0;
            R(0) = R(6) + R(0);
            R(4) = gm_u32(R(4) + R(0));
            ctx->ctr = R(12);
            ctx->lr = 0x8019AAC8u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = gm_u32(R(31) + 176);
            NV_R(31, R(3));
            if (CMPS(R(0), 3) != 0) {
                LFS(1, F_1_DDD8);
            } else {
                LFS(1, F_1_5_DDE4);
            }
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(3) + 0);
                if (CMPS(R(3), 0) != 0) {
                    BL(0x8019AAFCu, hle_SetPitch__Q44nw4r3snd6detail10BasicSoundFf);
                }
            }
            R(3) = R(31);
            return;
        }
    }
    R(3) = 0;
}

/* 0x8019AB20: calls nw4r::snd::SoundArchive::ReadSoundInfo, fn_80275740,
 * nw4r::snd::detail::BasicSound::Stop; a 48-byte frame */
static void snd_9ab20(GM_CTX) {
    I2_FN(0x8019AB20u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 0);
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(3) = gm_u32(R(3) + 256);
    if (CR_BIT(ctx, 2)) {
        R(4) = -1;
    } else {
        R(4) = gm_u32(R(4) + 156);
    }
    R(5) = R(1) + 8;
    BL(0x8019AB5Cu, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = GM_HA(STR_8032E0B0);
    R(4) = STR_8032E0B0;
    R(3) = gm_u32(R(3) + 256);
    BL(0x8019AB70u, hle_fn_80275740);
    R(0) = gm_u32(R(1) + 12);
    if (CMPU(R(0), R(3)) == 0) {
        R(3) = gm_u32(R(31) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 7;
            BL(0x8019AB90u, hle_Stop__Q44nw4r3snd6detail10BasicSoundFi);
        }
    }
}

/* 0x8019ABB0 SndObjctPly::stopPlyJumpSound: calls fn_8027A160, fn_8019AB20,
 * nw4r::snd::SoundHandle::DetachSound; a 48-byte frame */
static void snd_SndObjctPly_stopPlyJumpSound(GM_CTX) {
    I2_FN(0x8019ABB0u);
    NV_R(27, R(3));
    NV_R(26, R(3) + 8);
    NV_R(28, 0);
    NV_R(29, 0);
    for (;;) {
        NV_R(31, gm_u32(R(27) + 12));
        NV_R(30, R(26) + 4);
        for (;;) {
            if (CMPU(R(31), R(30)) != 0) {
                GM_LOOP();
                R(4) = R(31);
                NV_R(31, gm_u32(R(31) + 0));
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(29));
                R(4) = R(4) - 264;
                BL(0x8019ABF8u, hle_fn_8027A160);
                R(3) = R(1) + 8;
                BL(0x8019AC00u, hle_fn_8019AB20);
                R(3) = R(1) + 8;
                BL(0x8019AC08u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
            } else {
                break;
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(26, R(26) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(27, R(27) + 16);
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
        } else {
            R(11) = R(1) + 48;
            return;
        }
    }
}

/* 0x8019AC40: calls nw4r::snd::SoundStartable::detail_StartSound, NMSndObjectBase::sendRemote; a
 * 32-byte frame */
static void snd_9ac40(GM_CTX) {
    I2_FN(0x8019AC40u);
    int brk_8019acac = 0;
    do {
        NV_R(30, R(5));
        NV_R(29, R(4));
        R(4) = 0;
        NV_R(28, R(3));
        R(5) = R(28);
        R(0) = gm_u32(R(3) + 84);
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 100);
                if (CMPS(R(0), 0) != 0) {
                    R(5) = R(5) + 4;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    NV_R(31, R(3) + 100);
                    brk_8019acac = 1;
                    break;
                }
            }
            if (brk_8019acac) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_8019acac = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8019ACC8u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x8019ACF0u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x8019AD20: calls nw4r::snd::SoundStartable::detail_StartSound, NMSndObjectBase::sendRemote,
 * nw4r::snd::SoundArchive::GetSoundType, nw4r::snd::SeqSoundHandle::__ct,
 * nw4r::snd::detail::SeqSound::WriteVariable, nw4r::snd::SeqSoundHandle::DetachSound; a 48-byte
 * frame */
static void snd_9ad20(GM_CTX) {
    I2_FN(0x8019AD20u);
    int brk_8019ad8c = 0;
    do {
        R(0) = gm_u32(R(3) + 84);
        NV_R(28, R(4));
        NV_R(27, R(3));
        NV_R(29, R(5));
        NV_R(30, R(6));
        R(4) = 0;
        R(5) = R(27);
        ctx->ctr = R(0);
        if (CMPU(R(0), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(5) + 100);
                if (CMPS(R(0), 0) != 0) {
                    R(5) = R(5) + 4;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    NV_R(31, R(3) + 100);
                    brk_8019ad8c = 1;
                    break;
                }
            }
            if (brk_8019ad8c) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_8019ad8c = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x8019ADA8u, detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B160);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(27);
            R(4) = R(31);
            R(5) = R(28);
            R(6) = R(30);
            BL(0x8019ADD0u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(28);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8019ADE0u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(31);
                R(3) = R(1) + 8;
                BL(0x8019ADF4u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(29);
                    R(4) = 0;
                    BL(0x8019AE0Cu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x8019AE14u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
        } else {
            NV_R(31, 0);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(31);
    BL(0x8019AE28u, __restore_gpr_entry_802DCDC0);
}

/* 0x8019AE40: calls nw4r::snd::SoundStartable::detail_HoldSound, NMSndObjectBase::sendRemote; a
 * 32-byte frame */
static void snd_9ae40(GM_CTX) {
    I2_FN(0x8019AE40u);
    int brk_8019aec4 = 0;
    int brk_8019af0c = 0;
    do {
        NV_R(30, R(5));
        R(5) = 0;
        NV_R(29, R(4));
        NV_R(28, R(3));
        R(6) = R(28);
        R(8) = gm_u32(R(3) + 84);
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(7) = gm_u32(R(6) + 100);
                if (CMPS(R(7), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(7) + 156);
                    }
                    if (CMPU(R(4), R(0)) == 0) {
                        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                        R(4) = R(3) + R(0);
                        NV_R(31, R(4) + 100);
                        brk_8019aec4 = 1;
                        break;
                    }
                }
                R(6) = R(6) + 4;
                R(5) = R(5) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            if (brk_8019aec4) break;
        }
        NV_R(31, 0);
    } while (0);
    brk_8019aec4 = 0;
    do {
        if (CMPS(R(31), 0) == 0) {
            R(5) = R(28);
            R(4) = 0;
            ctx->ctr = R(8);
            if (CMPU(R(8), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(5) + 100);
                    if (CMPS(R(0), 0) != 0) {
                        R(5) = R(5) + 4;
                        R(4) = R(4) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(3) = R(3) + R(0);
                        NV_R(31, R(3) + 100);
                        brk_8019af0c = 1;
                        break;
                    }
                }
                if (brk_8019af0c) break;
            }
            NV_R(31, 0);
        }
    } while (0);
    brk_8019af0c = 0;
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 0);
    } else {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8019AF28u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(30);
            BL(0x8019AF50u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x8019AF80: calls nw4r::snd::SoundStartable::detail_HoldSound,
 * nw4r::snd::SoundArchive::GetSoundType, nw4r::snd::SeqSoundHandle::__ct,
 * nw4r::snd::detail::SeqSound::WriteVariable, nw4r::snd::SeqSoundHandle::DetachSound,
 * NMSndObjectBase::sendRemote; a 48-byte frame */
static void snd_9af80(GM_CTX) {
    I2_FN(0x8019AF80u);
    int brk_8019b004 = 0;
    int brk_8019b04c = 0;
    do {
        R(8) = gm_u32(R(3) + 84);
        NV_R(30, R(5));
        NV_R(28, R(3));
        NV_R(31, R(6));
        NV_R(29, R(4));
        R(5) = 0;
        R(6) = R(28);
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(7) = gm_u32(R(6) + 100);
                if (CMPS(R(7), 0) != 0) {
                    if (CR_BIT(ctx, 2)) {
                        R(0) = -1;
                    } else {
                        R(0) = gm_u32(R(7) + 156);
                    }
                    if (CMPU(R(4), R(0)) == 0) {
                        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                        R(4) = R(3) + R(0);
                        NV_R(27, R(4) + 100);
                        brk_8019b004 = 1;
                        break;
                    }
                }
                R(6) = R(6) + 4;
                R(5) = R(5) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
            if (brk_8019b004) break;
        }
        NV_R(27, 0);
    } while (0);
    brk_8019b004 = 0;
    do {
        if (CMPS(R(27), 0) == 0) {
            R(5) = R(28);
            R(4) = 0;
            ctx->ctr = R(8);
            if (CMPU(R(8), 0x0u) > 0) {
                for (;;) {
                    R(0) = gm_u32(R(5) + 100);
                    if (CMPS(R(0), 0) != 0) {
                        R(5) = R(5) + 4;
                        R(4) = R(4) + 1;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    } else {
                        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(3) = R(3) + R(0);
                        NV_R(27, R(3) + 100);
                        brk_8019b04c = 1;
                        break;
                    }
                }
                if (brk_8019b04c) break;
            }
            NV_R(27, 0);
        }
    } while (0);
    brk_8019b04c = 0;
    if (CMPS(R(27), 0) == 0) {
        NV_R(27, 0);
    } else {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x8019B068u, detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo_8027B1C0);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = R(29);
            R(3) = gm_u32(R(3) + 256);
            BL(0x8019B08Cu, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
            if (CMPS(R(3), 1) == 0) {
                R(4) = R(27);
                R(3) = R(1) + 8;
                BL(0x8019B0A0u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = R(30);
                    R(4) = 0;
                    BL(0x8019B0B8u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
                }
                R(3) = R(1) + 8;
                BL(0x8019B0C0u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
            }
            R(3) = R(28);
            R(4) = R(27);
            R(5) = R(29);
            R(6) = R(31);
            BL(0x8019B0D4u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        } else {
            NV_R(27, 0);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(27);
    BL(0x8019B0E8u, __restore_gpr_entry_802DCDC0);
}

/* 0x8019B100: calls fn_8019B1D0, fn_802BA330, __dl__FPv; a 16-byte frame */
static void snd_9b100(GM_CTX) {
    I2_FN(0x8019B100u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8032E0C8);
        R(4) = VT_8032E0C8;
        gm_set_u32(R(3) + 0, R(4));
        R(0) = gm_u32(D_8042A4A4);
        if (CMPU(R(3), R(0)) == 0) {
            BL(0x8019B140u, hle_fn_8019B1D0);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x8019B14Cu, hle_fn_802BA330);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8019B15Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8019B180: calls __nw__FUl, fn_8019B1E0; a 16-byte frame */
static void snd_9b180(GM_CTX) {
    I2_FN(0x8019B180u);
    R(0) = gm_u32(D_8042A4A0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 16;
        BL(0x8019B1A0u, hle___nw__FUl);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8019B1ACu, hle_fn_8019B1E0);
        }
        gm_set_u32(D_8042A4A0, R(3));
        gm_set_u32(D_8042A4A4, R(3));
    }
    R(3) = gm_u32(D_8042A4A0);
}

/* 0x8019B1D0: a leaf */
static void snd_9b1d0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(D_8042A4A0, R(0));
    gm_set_u32(D_8042A4A4, R(0));
}

/* 0x8019B1E0: calls fn_802BA2D0, fn_802D6C30; a 16-byte frame */
static void snd_9b1e0(GM_CTX) {
    I2_FN(0x8019B1E0u);
    NV_R(31, R(3));
    BL(0x8019B1F8u, hle_fn_802BA2D0);
    R(3) = GM_HA(VT_8032E0C8);
    R(3) = VT_8032E0C8;
    gm_set_u32(R(31) + 0, R(3));
    BL(0x8019B208u, hle_fn_802D6C30);
    R(3) = R(31);
}

/* 0x8019B220: calls fn_802D6C70, fn_802674E0, fn_802674F0, fn_80267510, fn_802674D0; a 80-byte
 * frame */
static void snd_9b220(GM_CTX) {
    I2_FN(0x8019B220u);
    do {
        R(0) = R(6) & 0xFFFFFF00u;
        CR0(ctx, R(0));
        NV_R(25, R(4));
        NV_R(26, R(5));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 0) != 0) {
                cr_cmp_u(ctx, 0, R(5), 0x1u);
                NV_R(29, rotl32(R(6), 8) & 0x7Fu);
                NV_R(30, rotl32(R(6), 16) & 0x7Fu);
                NV_R(31, rotl32(R(6), 24) & 0x7Fu);
                if (CR_BIT(ctx, 2)) {
                    if (CMPS(R(29), 0) == 0) {
                        break;
                    } else {
                        NV_R(29, 0);
                    }
                }
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(0) = gm_u8(R(3) + 2404);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(29, 0);
                }
                BL(0x8019B294u, hle_fn_802D6C70);
                R(0) = R(3) & 0xFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(29), 0) != 0) {
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                        NV_R(28, R(26));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(25) + 0);
                            NV_R(28, R(26) | 0x1u);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = 0x43300000u;
                                gm_set_u32(R(1) + 12, R(30));
                                { uint32_t ea_ = STR_8042DDF8; ctx->f[2].u = ld64(base, ea_); }
                                gm_set_u32(R(1) + 8, R(0));
                                LFS(0, F_127_DDF0);
                                { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                                FS(1, F(1) - F(2));
                                FS(1, F(1) / F(0));
                                BL(0x8019B328u, hle_fn_802674F0);
                            }
                        }
                        { uint32_t ea_ = STR_8042DDF8; ctx->f[30].u = ld64(base, ea_); }
                        NV_R(27, 0);
                        LFS(31, F_127_DDF0);
                        NV_R(31, 0x43300000u);
                        NV_R(30, 1);
                        for (;;) {
                            R(0) = R(27) + 1;
                            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
                            R(0) = R(26) &R(0);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(25) + 0);
                                if (CMPS(R(3), 0) != 0) {
                                    gm_set_u32(R(1) + 12, R(29));
                                    R(4) = R(27);
                                    gm_set_u32(R(1) + 8, R(31));
                                    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                                    FS(0, F(0) - F(30));
                                    FS(1, F(0) / F(31));
                                    BL(0x8019B374u, hle_fn_80267510);
                                }
                            }
                            NV_R(27, R(27) + 1);
                            if (CMPS(R(27), 4) < 0) {
                                GM_LOOP();
                            } else {
                                break;
                            }
                        }
                        R(3) = gm_u32(R(25) + 0);
                        if (CMPS(R(3), 0) == 0) {
                            break;
                        } else {
                            R(4) = R(28);
                            BL(0x8019B394u, hle_fn_802674D0);
                            break;
                        }
                    }
                }
                R(3) = gm_u32(R(25) + 0);
                if (CMPS(R(3), 0) != 0) {
                    BL(0x8019B2B4u, hle_fn_802674E0);
                }
                R(3) = gm_u32(R(25) + 0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 0x43300000u;
                    gm_set_u32(R(1) + 12, R(31));
                    { uint32_t ea_ = STR_8042DDF8; ctx->f[2].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 8, R(0));
                    LFS(0, F_127_DDF0);
                    { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                    FS(1, F(1) - F(2));
                    FS(1, F(1) / F(0));
                    BL(0x8019B2E4u, hle_fn_802674F0);
                }
            }
        }
    } while (0);
    R(11) = R(1) + 48;
    BL(0x8019B3ACu, __restore_gpr_entry_802DCDB8);
}

/* 0x8019B3C0: calls fn_8019B490, fn_802BA330, __dl__FPv; a 16-byte frame */
static void snd_9b3c0(GM_CTX) {
    I2_FN(0x8019B3C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8032E27C);
        R(4) = VT_8032E27C;
        gm_set_u32(R(3) + 0, R(4));
        R(0) = gm_u32(D_8042A4AC);
        if (CMPU(R(3), R(0)) == 0) {
            BL(0x8019B400u, hle_fn_8019B490);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x8019B40Cu, hle_fn_802BA330);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8019B41Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8019B440: calls __nw__FUl, fn_8019B4A0; a 16-byte frame */
static void snd_9b440(GM_CTX) {
    I2_FN(0x8019B440u);
    R(0) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 88;
        BL(0x8019B460u, hle___nw__FUl);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8019B46Cu, hle_fn_8019B4A0);
        }
        gm_set_u32(SND_SCENE_MGR_S_INSTANCE, R(3));
        gm_set_u32(D_8042A4AC, R(3));
    }
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
}

/* 0x8019B490: a leaf */
static void snd_9b490(GM_CTX) {
    R(0) = 0;
    gm_set_u32(SND_SCENE_MGR_S_INSTANCE, R(0));
    gm_set_u32(D_8042A4AC, R(0));
}

/* 0x8019B4A0: calls fn_802BA2D0, fn_8019B4F0; a 16-byte frame */
static void snd_9b4a0(GM_CTX) {
    I2_FN(0x8019B4A0u);
    NV_R(31, R(3));
    BL(0x8019B4B8u, hle_fn_802BA2D0);
    R(4) = GM_HA(VT_8032E27C);
    R(3) = R(31);
    R(4) = VT_8032E27C;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x8019B4CCu, hle_fn_8019B4F0);
    R(3) = R(31);
}

/* 0x8019B4F0: calls fn_80228DD0 */
static void snd_9b4f0(GM_CTX) {
    R(5) = 0;
    R(0) = -1;
    gm_set_u32(R(3) + 16, R(5));
    R(4) = 4;
    gm_set_u32(R(3) + 20, R(5));
    gm_set_u32(R(3) + 24, R(5));
    gm_set_u8(R(3) + 57, R(5));
    gm_set_u8(R(3) + 58, R(5));
    gm_set_u16(R(3) + 28, R(5));
    gm_set_u8(R(3) + 31, R(5));
    gm_set_u8(R(3) + 30, R(0));
    gm_set_u8(R(3) + 32, R(5));
    gm_set_u32(R(3) + 36, R(5));
    gm_set_u32(R(3) + 40, R(5));
    gm_set_u32(R(3) + 44, R(5));
    gm_set_u8(R(3) + 48, R(5));
    gm_set_u32(R(3) + 52, R(5));
    gm_set_u8(R(3) + 56, R(5));
    gm_set_u8(R(3) + 59, R(5));
    gm_set_u8(R(3) + 60, R(5));
    gm_set_u8(R(3) + 61, R(5));
    gm_set_u8(R(3) + 62, R(5));
    gm_set_u8(R(3) + 63, R(5));
    gm_set_u32(R(3) + 64, R(5));
    gm_set_u8(R(3) + 68, R(5));
    R(3) = R(3) + 72;
    hle_fn_80228DD0(ctx, base);
}

/* 0x8019B560: calls fn_8019D480, StopSoundRelated, fn_8019E2E0, fn_8019BAF0, fn_8019DF50,
 * StopSoundBasic; a 16-byte frame */
static void snd_9b560(GM_CTX) {
    I2_FN(0x8019B560u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 57, R(0));
    gm_set_u8(R(3) + 58, R(0));
    gm_set_u8(R(3) + 48, R(0));
    gm_set_u8(R(3) + 61, R(0));
    gm_set_u8(R(3) + 62, R(0));
    gm_set_u8(R(3) + 63, R(0));
    gm_set_u32(R(3) + 40, R(0));
    gm_set_u32(R(3) + 64, R(0));
    BL(0x8019B59Cu, hle_fn_8019D480);
    R(0) = gm_u32(R(31) + 20);
    if (CMPU(R(0), 0x14u) <= 0) {
        R(3) = GM_HA(JT_8032E0D8);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = JT_8032E0D8;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x8019B5C0u: {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 0;
            BL(0x8019B5CCu, hle_StopSoundRelated);
            return;
        }
        case 0x8019B5D0u: {
            R(3) = gm_u32(D_8042A4B0);
            BL(0x8019B5D8u, hle_fn_8019E2E0);
            R(3) = R(31);
            R(4) = 0;
            R(5) = -1;
            BL(0x8019B5E8u, hle_fn_8019BAF0);
            return;
        }
        case 0x8019B5ECu: {
            R(3) = gm_u32(D_8042A4B0);
            BL(0x8019B5F4u, hle_fn_8019DF50);
            return;
        }
        case 0x8019B5F8u: {
            break;
        }
        case 0x8019B60Cu: {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 1;
            BL(0x8019B618u, hle_StopSoundRelated);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 1871;
            BL(0x8019B624u, hle_StopSoundBasic);
            return;
        }
        case 0x8019B628u: {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 1;
            BL(0x8019B634u, hle_StopSoundRelated);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 1928;
            BL(0x8019B640u, hle_StopSoundBasic);
            return;
        }
        case 0x8019B640u: {
            return;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = gm_u32(D_8042A4B0);
    BL(0x8019B600u, hle_fn_8019DF50);
    R(3) = gm_u32(D_8042A4B0);
    BL(0x8019B608u, hle_fn_8019E2E0);
}

/* 0x8019B660: calls fn_8019B4F0, fn_80277A90, fn_80278780, hle_fn_8027A7D0, CheckIfPlayingSound,
 * fn_80195CB0, fn_8019BAF0, StopSoundRelated, fn_8019E080; virtual calls; a 32-byte frame */
static void snd_9b660(GM_CTX) {
    I2_FN(0x8019B660u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = 0;
    R(0) = 1;
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u8(R(3) + 48, R(5));
    gm_set_u8(R(3) + 61, R(0));
    gm_set_u8(R(3) + 63, R(5));
    gm_set_u32(R(3) + 64, R(5));
    gm_set_u8(R(3) + 68, R(5));
    gm_set_u32(R(3) + 52, R(5));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 1) != 0) {
            R(0) = gm_u32(R(3) + 20);
            if (CMPS(R(4), R(0)) != 0) {
                gm_set_u32(R(3) + 16, R(0));
                NV_R(31, 0);
                gm_set_u32(R(3) + 20, R(4));
                gm_set_u16(R(3) + 28, R(5));
                for (;;) {
                    R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(3) = gm_u32(R(4) + 1468);
                    R(0) = gm_u32(R(3) + 60);
                    if (CMPU(R(31), R(0)) < 0) {
                        GM_LOOP();
                        do {
                            if (CMPU(R(31), 0x10u) >= 0) {
                                if (CMPU(R(31), 0x12u) <= 0) {
                                    break;
                                }
                            }
                            if (CMPS(R(31), 0) != 0) {
                                if (CMPU(R(31), 0x15u) != 0) {
                                    R(4) = R(31);
                                    BL(0x8019B770u, hle_fn_80278780);
                                    R(4) = 50;
                                    BL(0x8019B778u, hle_fn_8027A7D0);
                                }
                            }
                        } while (0);
                        NV_R(31, R(31) + 1);
                    } else {
                        break;
                    }
                }
                R(3) = R(4);
                R(4) = 175;
                BL(0x8019B79Cu, hle_CheckIfPlayingSound);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 50;
                    BL(0x8019B7B0u, hle_fn_80195CB0);
                }
                if (CMPS(R(30), 6) == 0) {
                    R(0) = gm_u32(R(29) + 16);
                    if (CMPS(R(0), 5) != 0) {
                        R(0) = 7;
                        gm_set_u32(R(29) + 20, R(0));
                        R(3) = R(29);
                        R(4) = 300;
                        R(5) = 60;
                        BL(0x8019B7F0u, hle_fn_8019BAF0);
                    } else {
                        R(3) = R(29);
                        R(4) = 240;
                        R(5) = -1;
                        BL(0x8019B7D4u, hle_fn_8019BAF0);
                    }
                }
                if (CMPS(R(30), 5) != 0) {
                    if (CMPS(R(30), 17) == 0) {
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(4) = 50;
                        BL(0x8019B830u, hle_StopSoundRelated);
                    }
                } else {
                    R(3) = gm_u32(R(29) + 16);
                    R(0) = R(3) - 6;
                    if (CMPU(R(0), 0x1u) <= 0) {
                        R(3) = R(29);
                        R(4) = 120;
                        R(5) = -1;
                        BL(0x8019B818u, hle_fn_8019BAF0);
                    }
                }
                R(0) = gm_u32(R(29) + 20);
                if (CMPS(R(0), 17) != 0) {
                    R(3) = gm_u32(D_8042A4B0);
                    R(4) = R(30);
                    R(5) = 0;
                    BL(0x8019B85Cu, hle_fn_8019E080);
                    return;
                } else {
                    R(0) = 0;
                    gm_set_u8(R(29) + 56, R(0));
                    R(3) = 1;
                    return;
                }
            } else {
                if (CMPS(R(4), 3) == 0) {
                    gm_set_u8(R(3) + 61, R(5));
                }
                R(3) = 1;
                return;
            }
        } else {
            R(0) = gm_u32(R(3) + 20);
            gm_set_u32(R(3) + 16, R(0));
            gm_set_u32(R(3) + 20, R(4));
        }
    } else {
        BL(0x8019B6ACu, hle_fn_8019B4F0);
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = GM_HA(STR_8032E12C);
        R(4) = STR_8032E12C;
        R(5) = 0;
        R(12) = gm_u32(R(3) + 0);
        R(6) = 1;
        R(12) = gm_u32(R(12) + 164);
        ctx->ctr = R(12);
        ctx->lr = 0x8019B6D0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019B6ECu, hle_fn_80277A90);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
                return;
            }
        } else {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x8019B880: calls fn_801965B0, fn_80278780, hle_fn_8027A7D0, fn_8019E080; a 32-byte frame */
static void snd_9b880(GM_CTX) {
    I2_FN(0x8019B880u);
    int brk_8019b8fc = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        BL(0x8019B8C4u, hle_fn_801965B0);
        NV_R(31, 0);
        for (;;) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(3) = gm_u32(R(3) + 1468);
            R(0) = gm_u32(R(3) + 60);
            if (CMPU(R(31), R(0)) < 0) {
                GM_LOOP();
                do {
                    do {
                        if (CMPU(R(31), 0x3u) >= 0) {
                            if (CMPU(R(31), 0x8u) <= 0) {
                                break;
                            }
                        }
                        if (CMPU(R(31), 0xDu) < 0) {
                            brk_8019b8fc = 1;
                            break;
                        } else {
                            if (CMPU(R(31), 0xEu) > 0) {
                                brk_8019b8fc = 1;
                                break;
                            }
                        }
                    } while (0);
                    if (brk_8019b8fc) break;
                    if (brk_8019b8fc) break;
                    R(4) = R(31);
                    BL(0x8019B8F4u, hle_fn_80278780);
                    R(4) = 50;
                    BL(0x8019B8FCu, hle_fn_8027A7D0);
                } while (0);
                brk_8019b8fc = 0;
                NV_R(31, R(31) + 1);
            } else {
                break;
            }
        }
        cr_cmp_u(ctx, 0, R(29), 0x1Bu);
        R(5) = 1;
        R(4) = 0;
        gm_set_u8(R(28) + 61, R(5));
        gm_set_u8(R(28) + 62, R(4));
        if (!CR_BIT(ctx, 1)) {
            R(0) = R(29) - 13;
            gm_set_u8(R(28) + 68, R(30));
            cr_cmp_u(ctx, 0, R(0), 0xEu);
            gm_set_u8(R(28) + 59, R(4));
            gm_set_u8(R(28) + 60, R(4));
            if (!CR_BIT(ctx, 1)) {
                R(3) = GM_HA(JT_8032E148);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = JT_8032E148;
                R(3) = gm_u32(R(3) + R(0));
                ctx->ctr = R(3);
                switch (ctx->ctr) {
                case 0x8019B970u: {
                    gm_set_u8(R(28) + 59, R(5));
                    gm_set_u8(R(28) + 60, R(5));
                    break;
                }
                case 0x8019B97Cu: {
                    gm_set_u8(R(28) + 61, R(4));
                    gm_set_u8(R(28) + 60, R(5));
                    break;
                }
                case 0x8019B988u: {
                    gm_set_u8(R(28) + 60, R(5));
                    break;
                }
                case 0x8019B98Cu: {
                    break;
                }
                default: ppc_call_indirect(ctx, base, ctx->ctr); return;
                }
            }
            R(3) = gm_u32(D_8042A4B0);
            R(5) = R(29);
            R(4) = 17;
            BL(0x8019B99Cu, hle_fn_8019E080);
        } else {
            R(3) = gm_u32(D_8042A4B0);
            R(4) = 17;
            R(5) = 0;
            BL(0x8019B93Cu, hle_fn_8019E080);
        }
    } else {
        R(3) = 0;
    }
}

/* 0x8019B9C0: calls fn_8019BBA0; a 16-byte frame */
static void snd_9b9c0(GM_CTX) {
    I2_FN(0x8019B9C0u);
    if (CMPS(R(4), 1) == 0) {
        BL(0x8019B9D8u, hle_fn_8019BBA0);
    }
    R(3) = 1;
}

/* 0x8019B9F0: a leaf */
static void snd_9b9f0(GM_CTX) {
    R(3) = 1;
}

/* 0x8019BA00: a leaf */
static void snd_9ba00(GM_CTX) {
    { uint32_t a_ = R(4); R(0) = 0x1Du - a_; ctx->xer_ca = 0x1Du >= a_; }
    R(3) = 29;
    R(3) = R(3) | ~R(4);
    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
    R(0) = R(3) - R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8019BA20: calls fn_8019E7E0; a 16-byte frame */
static void snd_9ba20(GM_CTX) {
    I2_FN(0x8019BA20u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 5) == 0) {
        R(0) = gm_u32(R(3) + 40);
        R(5) = 40;
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(D_8042A4B0);
            R(4) = 0;
            R(5) = 40;
            R(6) = 0;
            BL(0x8019BA6Cu, hle_fn_8019E7E0);
            R(5) = 0;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
        gm_set_u32(R(30) + 40, R(31));
        if (CR_BIT(ctx, 2)) {
            R(5) = 40;
            R(4) = 2;
        } else {
            if (CMPS(R(31), 2) == 0) {
                R(5) = 20;
                R(4) = 4;
            } else {
                if (CMPS(R(31), 3) == 0) {
                    R(5) = 140;
                    R(4) = 8;
                } else {
                    R(3) = gm_u32(R(30) + 16);
                    R(0) = R(3) - 6;
                    if (CMPU(R(0), 0x1u) <= 0) {
                        R(5) = 120;
                    }
                    R(4) = 1;
                }
            }
        }
        R(3) = gm_u32(D_8042A4B0);
        R(6) = 0;
        BL(0x8019BAD4u, hle_fn_8019E7E0);
    }
}

/* 0x8019BAF0: calls fn_8019E9A0, fn_8019E7E0; a 32-byte frame */
static void snd_9baf0(GM_CTX) {
    I2_FN(0x8019BAF0u);
    LFS(1, F_1_DE00);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 5) == 0) {
        NV_R(31, 1);
    } else {
        if (CMPS(R(0), 20) == 0) {
            NV_R(31, 4);
        } else {
            if (CMPS(R(0), 6) == 0) {
                LFS(1, F_0_7_DE04);
                NV_R(31, 8);
            } else {
                if (CMPS(R(0), 7) == 0) {
                    NV_R(31, 1);
                } else {
                    return;
                }
            }
        }
    }
    R(3) = gm_u32(D_8042A4B0);
    R(4) = R(29);
    BL(0x8019BB70u, hle_fn_8019E9A0);
    R(3) = gm_u32(D_8042A4B0);
    R(4) = R(31);
    R(5) = R(29);
    R(6) = R(30);
    BL(0x8019BB84u, hle_fn_8019E7E0);
}

/* 0x8019BBA0: calls fn_80279D50, hle_fn_8027A410; virtual calls; a 16-byte frame */
static void snd_9bba0(GM_CTX) {
    I2_FN(0x8019BBA0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = gm_u32(R(5) + 1468);
    BL(0x8019BBC4u, hle_fn_80279D50);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 58, R(0));
        R(4) = 0;
        R(5) = 0;
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(6) = 0;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 148);
        ctx->ctr = R(12);
        ctx->lr = 0x8019BBF4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(3) = R(3) + 12;
        BL(0x8019BC00u, hle_fn_8027A410);
        gm_set_u32(D_80429498, R(3));
    }
}

/* 0x8019BC20: calls fn_8019E2E0 */
static void snd_9bc20(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 63, R(0));
    R(3) = gm_u32(D_8042A4B0);
    hle_fn_8019E2E0(ctx, base);
}

/* 0x8019BC30: calls StopSoundRelated */
static void snd_9bc30(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 63, R(0));
    R(4) = 0;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    hle_StopSoundRelated(ctx, base);
}

/* 0x8019BC50: calls fn_8019BDA0, fn_8019E8E0, fn_8019BE70; a 16-byte frame */
static void snd_SndSceneMgr_fn_8019bd90(GM_CTX) {
    I2_FN(0x8019BC50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        if (CMPU(R(4), 0x8001u) <= 0) {
            do {
                R(3) = gm_u32(D_8042A4B0);
                R(0) = gm_u32(R(3) + 16);
                if (CMPS(R(0), 22) != 0) {
                    if (CMPS(R(0), 16) != 0) {
                        if (CMPS(R(0), 19) != 0) {
                            break;
                        }
                    }
                }
                if (CMPS(R(4), 1) != 0) {
                    return;
                }
            } while (0);
            R(3) = R(30);
            R(4) = R(31);
            R(5) = 1;
            BL(0x8019BCB8u, hle_fn_8019BDA0);
            if (CMPS(R(31), 1) == 0) {
                R(0) = 0;
                gm_set_u8(R(30) + 68, R(0));
            }
            if (CMPS(R(31), 16) != 0) {
                if (CMPS(R(31), 1) == 0) {
                    R(0) = gm_u8(R(30) + 31);
                    if (CMPU(R(0), 0x1u) == 0) {
                        R(0) = -1;
                        gm_set_u8(R(30) + 30, R(0));
                    }
                }
            } else {
                R(0) = 1;
                gm_set_u8(R(30) + 56, R(0));
                R(3) = gm_u32(D_8042A4B0);
                BL(0x8019BCE0u, hle_fn_8019E8E0);
            }
            R(3) = R(30);
            BL(0x8019BD08u, hle_fn_8019BE70);
        }
    }
}

/* 0x8019BD20: calls fn_8019BDA0, fn_8019BE70; a 16-byte frame */
static void snd_SndSceneMgr_fn_8019be60(GM_CTX) {
    I2_FN(0x8019BD20u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        if (CMPU(R(4), 0x8001u) <= 0) {
            do {
                R(3) = gm_u32(D_8042A4B0);
                R(0) = gm_u32(R(3) + 16);
                if (CMPS(R(0), 22) != 0) {
                    if (CMPS(R(0), 16) != 0) {
                        if (CMPS(R(0), 19) != 0) {
                            break;
                        }
                    }
                }
                if (CMPS(R(4), 1) != 0) {
                    return;
                }
            } while (0);
            R(3) = R(31);
            R(5) = 0;
            BL(0x8019BD7Cu, hle_fn_8019BDA0);
            R(3) = R(31);
            BL(0x8019BD84u, hle_fn_8019BE70);
        }
    }
}

/* 0x8019BDA0: a leaf */
static void snd_9bda0(GM_CTX) {
    R(6) = gm_u16(R(3) + 28);
    cr_cmp_s(ctx, 1, (int32_t)R(5), 0);
    R(7) = R(6) & 0xEFu;
    CR0(ctx, R(7));
    if (CR_BIT(ctx, 6)) {
        R(0) = ~(R(4) | R(4));
        R(0) = R(0) & 0xFFFFu;
        R(0) = R(6) &R(0);
        gm_set_u16(R(3) + 28, R(0));
    } else {
        R(0) = R(4) & 0xFFFFu;
        R(0) = R(6) |R(0);
        gm_set_u16(R(3) + 28, R(0));
    }
    R(6) = gm_u16(R(3) + 28);
    R(0) = R(6) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(0) = -1;
        gm_set_u16(R(3) + 28, R(4));
        gm_set_u8(R(3) + 31, R(4));
        gm_set_u8(R(3) + 30, R(0));
        gm_set_u8(R(3) + 32, R(4));
    } else {
        R(8) = R(6) & 0xEFu;
        CR0(ctx, R(8));
        R(0) = rotl32(R(6), 28) & 0x1u;
        gm_set_u8(R(3) + 56, R(0));
        R(6) = rotl32(R(6), 24) & 0xFFu;
        if (CMPU(R(7), R(8)) != 0) {
            R(0) = 8;
            R(7) = 7;
            ctx->ctr = R(0);
            for (;;) {
                { uint32_t s_ = R(7) & 63; int32_t v_ = (int32_t)R(8); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
                if (CMPS(R(0), 1) != 0) {
                    R(7) = R(7) - 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                    } else {
                        break;
                    }
                } else {
                    R(0) = 1;
                    { uint32_t s_ = R(7) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
                    gm_set_u8(R(3) + 31, R(0));
                    break;
                }
            }
            if (CMPS(R(4), 4) == 0) {
                if (CMPU(R(5), 0x1u) == 0) {
                    R(0) = gm_u8(R(3) + 31);
                    if (CMPU(R(0), 0x8u) == 0) {
                        R(0) = 4;
                        gm_set_u8(R(3) + 31, R(0));
                    }
                }
            }
        }
        R(0) = R(6) | 0x1u;
        gm_set_u8(R(3) + 32, R(0));
    }
}

/* 0x8019BE70: calls fn_8019E4C0, fn_8019E6F0; a 16-byte frame */
static void snd_9be70(GM_CTX) {
    I2_FN(0x8019BE70u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 30);
    R(0) = gm_u8(R(3) + 31);
    R(3) = (uint32_t)(int8_t)R(4);
    if (CMPS(R(3), R(0)) != 0) {
        R(3) = gm_u32(D_8042A4B0);
        BL(0x8019BEA0u, hle_fn_8019E4C0);
        R(0) = gm_u8(R(31) + 31);
        gm_set_u8(R(31) + 30, R(0));
    }
    R(0) = gm_u16(R(31) + 28);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(D_8042A4B0);
        BL(0x8019BEBCu, hle_fn_8019E6F0);
    }
}

/* 0x8019BED0: calls fn_8019E9A0, fn_80195510, fn_8019E7E0, fn_801962D0; a 48-byte frame */
static void snd_9bed0(GM_CTX) {
    I2_FN(0x8019BED0u);
    int brk_8019c10c = 0;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 59);
    if (CMPS(R(0), 0) != 0) {
        do {
            cr_cmp_u(ctx, 0, R(4), 0xFu);
            gm_set_u32(R(3) + 44, R(4));
            LFS(31, F_1_DE00);
            NV_R(30, 15);
            if (!CR_BIT(ctx, 1)) {
                R(3) = GM_HA(JT_8032E184);
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = JT_8032E184;
                R(3) = gm_u32(R(3) + R(0));
                ctx->ctr = R(3);
                switch (ctx->ctr) {
                case 0x8019BF2Cu: {
                    break;
                }
                case 0x8019BF44u: {
                    LFS(1, F_0_9);
                    NV_R(31, 1);
                    R(3) = gm_u32(D_8042A4B0);
                    NV_R(30, 0);
                    R(4) = 0;
                    BL(0x8019BF5Cu, hle_fn_8019E9A0);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019BF60u: {
                    LFS(1, F_0_3_DE0C);
                    NV_R(31, 1);
                    R(3) = gm_u32(D_8042A4B0);
                    R(4) = 15;
                    BL(0x8019BF74u, hle_fn_8019E9A0);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019BF78u: {
                    ctx->f[1].u = ctx->f[31].u;
                    R(3) = gm_u32(D_8042A4B0);
                    NV_R(31, 3);
                    R(4) = 15;
                    BL(0x8019BF8Cu, hle_fn_8019E9A0);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019BF90u: {
                    LFS(31, F_1_12246);
                    NV_R(31, 3);
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 1517;
                    LFS(1, F_0_2_DE14);
                    R(5) = 5;
                    LFS(2, F_1_DE00);
                    R(6) = 40;
                    R(7) = 0;
                    R(8) = 1000;
                    BL(0x8019BFBCu, hle_fn_80195510);
                    R(0) = 12;
                    gm_set_u32(R(29) + 44, R(0));
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019BFC8u: {
                    LFS(31, F_1_25992);
                    NV_R(31, 3);
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 1517;
                    LFS(1, F_0_2_DE14);
                    R(5) = 5;
                    LFS(2, F_1_DE00);
                    R(6) = 40;
                    R(7) = 0;
                    R(8) = 1000;
                    BL(0x8019BFF4u, hle_fn_80195510);
                    R(0) = 13;
                    gm_set_u32(R(29) + 44, R(0));
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C000u: {
                    LFS(31, F_1_12246);
                    NV_R(31, 3);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C00Cu: {
                    LFS(31, F_1_25992);
                    NV_R(31, 3);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C018u: {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    NV_R(31, 3);
                    LFS(1, F_0_1);
                    R(4) = 1888;
                    LFS(2, F_0_4_DE20);
                    R(5) = 5;
                    R(6) = 30;
                    R(7) = 0;
                    R(8) = 1800;
                    BL(0x8019C040u, hle_fn_80195510);
                    R(0) = 15;
                    gm_set_u32(R(29) + 44, R(0));
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C04Cu: {
                    NV_R(31, 3);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C054u: {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    NV_R(31, 3);
                    LFS(1, F_0_1);
                    R(4) = 1887;
                    LFS(2, F_0_4_DE20);
                    R(5) = 5;
                    R(6) = 30;
                    R(7) = 0;
                    R(8) = 2300;
                    BL(0x8019C07Cu, hle_fn_80195510);
                    R(0) = 14;
                    gm_set_u32(R(29) + 44, R(0));
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C088u: {
                    NV_R(31, 3);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C090u: {
                    LFS(1, F_0_4_DE20);
                    NV_R(31, 3);
                    R(3) = gm_u32(D_8042A4B0);
                    NV_R(30, 30);
                    R(4) = 30;
                    BL(0x8019C0A8u, hle_fn_8019E9A0);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C0ACu: {
                    LFS(1, F_0_4_DE20);
                    NV_R(31, 2);
                    R(3) = gm_u32(D_8042A4B0);
                    NV_R(30, 30);
                    R(4) = 30;
                    BL(0x8019C0C4u, hle_fn_8019E9A0);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C0C8u: {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    NV_R(31, 3);
                    LFS(1, F_0_1);
                    R(4) = 1888;
                    LFS(2, F_0_4_DE20);
                    R(5) = 5;
                    R(6) = 30;
                    R(7) = 0;
                    R(8) = 1800;
                    BL(0x8019C0F0u, hle_fn_80195510);
                    brk_8019c10c = 1;
                    break;
                }
                case 0x8019C0F4u: {
                    LFS(1, F_0_4_DE20);
                    NV_R(31, 2);
                    R(3) = gm_u32(D_8042A4B0);
                    NV_R(30, 30);
                    R(4) = 30;
                    BL(0x8019C10Cu, hle_fn_8019E9A0);
                    brk_8019c10c = 1;
                    break;
                }
                default: ppc_call_indirect(ctx, base, ctx->ctr); return;
                }
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
                if (brk_8019c10c) break;
            }
            LFS(1, F_1_DE00);
            NV_R(31, 2);
            R(3) = gm_u32(D_8042A4B0);
            R(4) = 15;
            BL(0x8019BF40u, hle_fn_8019E9A0);
        } while (0);
        brk_8019c10c = 0;
        R(3) = gm_u32(D_8042A4B0);
        R(4) = R(31);
        R(5) = R(30);
        R(6) = 0;
        BL(0x8019C120u, hle_fn_8019E7E0);
        ctx->f[1].u = ctx->f[31].u;
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        BL(0x8019C12Cu, hle_fn_801962D0);
    }
}

/* 0x8019C150: calls StopSoundRelated, SndSceneMgr::fn_8019be60, StopSoundBasic; a 16-byte frame */
static void snd_9c150(GM_CTX) {
    I2_FN(0x8019C150u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        if (CMPS(R(4), 1) == 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 1;
            BL(0x8019C198u, hle_StopSoundRelated);
            R(3) = R(31);
            R(4) = 1;
            BL(0x8019C1A4u, hle_fn_8019be60__11SndSceneMgrFi);
        } else {
            if (CMPS(R(4), 2) == 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = 1923;
                BL(0x8019C1B4u, hle_StopSoundBasic);
            } else {
                if (CMPS(R(4), 3) == 0) {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 1930;
                    BL(0x8019C1C4u, hle_StopSoundBasic);
                }
            }
        }
    }
}

/* 0x8019C1E0: calls StopSoundRelated, StopSoundBasic; a 16-byte frame */
static void snd_9c1e0(GM_CTX) {
    I2_FN(0x8019C1E0u);
    NV_R(31, R(4));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = 1;
        BL(0x8019C20Cu, hle_StopSoundRelated);
        if (CMPS(R(31), 0) == 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 1872;
            BL(0x8019C230u, hle_StopSoundBasic);
        } else {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 1873;
            BL(0x8019C220u, hle_StopSoundBasic);
        }
    }
}

/* 0x8019C250 sub_8019C390: calls StopSoundRelated, StopSoundBasic; a 16-byte frame */
static void snd_sub_8019C390(GM_CTX) {
    I2_FN(0x8019C250u);
    NV_R(31, R(4));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = 1;
        BL(0x8019C27Cu, hle_StopSoundRelated);
        if (CMPS(R(31), 1) == 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 1882;
            BL(0x8019C2C8u, hle_StopSoundBasic);
        } else {
            if (CMPS(R(31), 2) == 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = 1885;
                BL(0x8019C2D8u, hle_StopSoundBasic);
            } else {
                if (CMPS(R(31), 3) == 0) {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 1904;
                    BL(0x8019C2E8u, hle_StopSoundBasic);
                } else {
                    if (CMPS(R(31), 4) == 0) {
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(4) = 1908;
                        BL(0x8019C2F8u, hle_StopSoundBasic);
                    } else {
                        if (CMPS(R(31), 5) == 0) {
                            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                            R(4) = 1905;
                            BL(0x8019C308u, hle_StopSoundBasic);
                        } else {
                            if (CMPS(R(31), 6) == 0) {
                                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                                R(4) = 1909;
                                BL(0x8019C318u, hle_StopSoundBasic);
                            } else {
                                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                                R(4) = 1910;
                                BL(0x8019C2B8u, hle_StopSoundBasic);
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x8019C330: calls StopSoundRelated, StopSoundBasic; a 16-byte frame */
static void snd_9c330(GM_CTX) {
    I2_FN(0x8019C330u);
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = 1;
        BL(0x8019C354u, hle_StopSoundRelated);
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = 1870;
        BL(0x8019C360u, hle_StopSoundBasic);
    }
}

/* 0x8019C370 SndSceneMgr::moveMissFin: calls fn_8019F050, fn_801962D0, fn_8019E9A0,
 * SndSceneMgr::fn_8019be60, StopSoundBasic; a 48-byte frame */
static void snd_SndSceneMgr_moveMissFin(GM_CTX) {
    I2_FN(0x8019C370u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        R(4) = gm_u32(R(3) + 64);
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 64, R(0));
        cr_cmp_s(ctx, 1, (int32_t)R(0), 120);
        if (!CR_BIT(ctx, 4)) {
            if (!CR_BIT(ctx, 6)) {
                if (CMPS(R(0), 135) == 0) {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 1867;
                    BL(0x8019C4ACu, hle_StopSoundBasic);
                }
            } else {
                R(4) = 1;
                BL(0x8019C494u, hle_fn_8019be60__11SndSceneMgrFi);
            }
        } else {
            if (CMPS(R(0), 35) >= 0) {
                if (CR_BIT(ctx, 4)) {
                    R(0) = R(0) ^ 0x80000000u;
                    NV_R(31, 0x43300000u);
                    gm_set_u32(R(1) + 12, R(0));
                    { uint32_t ea_ = STR_8042DE38; ctx->f[1].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 8, R(31));
                    LFS(2, F_35);
                    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                    LFS(3, F_110);
                    FS(1, F(0) - F(1));
                    LFS(4, F_1_DE00);
                    LFS(5, F_0_75);
                    BL(0x8019C3ECu, hle_fn_8019F050);
                    R(0) = gm_u32(R(30) + 64);
                    ctx->f[31].u = ctx->f[1].u;
                    gm_set_u32(R(1) + 16, R(31));
                    R(0) = R(0) ^ 0x80000000u;
                    { uint32_t ea_ = STR_8042DE38; ctx->f[1].u = ld64(base, ea_); }
                    gm_set_u32(R(1) + 20, R(0));
                    LFS(2, F_35);
                    { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    LFS(3, F_110);
                    FS(1, F(0) - F(1));
                    LFS(4, F_1_DE00);
                    LFS(5, F_0_DE30);
                    BL(0x8019C420u, hle_fn_8019F050);
                    LFS(0, F_1_DE00);
                    cr_fcmp(ctx, 0, F(31), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        LFS(0, F_0_75);
                        cr_fcmp(ctx, 0, F(31), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            ctx->f[0].u = ctx->f[31].u;
                        }
                    }
                    LFS(31, F_1_DE00);
                    cr_fcmp(ctx, 0, F(1), F(31));
                    if (!CR_BIT(ctx, 1)) {
                        LFS(31, F_0_DE30);
                        cr_fcmp(ctx, 0, F(1), F(31));
                        if (!CR_BIT(ctx, 0)) {
                            ctx->f[31].u = ctx->f[1].u;
                        }
                    }
                    ctx->f[1].u = ctx->f[0].u;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    BL(0x8019C474u, hle_fn_801962D0);
                    ctx->f[1].u = ctx->f[31].u;
                    R(3) = gm_u32(D_8042A4B0);
                    R(4) = 10;
                    BL(0x8019C484u, hle_fn_8019E9A0);
                }
            }
        }
    }
}

/* 0x8019C4D0: a leaf */
static void snd_9c4d0(GM_CTX) {

}

/* 0x8019C4E0: calls fn_80196550 */
static void snd_9c4e0(GM_CTX) {
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(5) = 35;
        R(6) = 35;
        R(4) = R(3) + 2320;
        hle_fn_80196550(ctx, base);
    }
}

/* 0x8019C510: calls fn_8027FC50, fn_8019F050, fn_8019E9A0, StrmSound_SetTrackVolume, fn_8027FD50; a
 * 48-byte frame */
static void snd_9c510(GM_CTX) {
    I2_FN(0x8019C510u);
    NV_R(31, R(4));
    R(5) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(0) = gm_u32(R(5) + 2312);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(1) + 8;
        R(4) = R(5) + 2320;
        BL(0x8019C548u, hle_fn_8027FC50);
        R(4) = R(31) ^ 0x80000000u;
        R(3) = gm_u32(D_8042A4B0);
        R(0) = 0x43300000u;
        gm_set_u32(R(1) + 20, R(4));
        R(3) = gm_u32(R(3) + 16);
        gm_set_u32(R(1) + 16, R(0));
        { uint32_t ea_ = STR_8042DE38; ctx->f[1].u = ld64(base, ea_); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 13);
        { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 26) != 0) {
                R(3) = R(1) + 8;
                BL(0x8019C648u, hle_fn_8027FD50);
                return;
            } else {
                LFS(3, F_0_DE30);
                LFS(2, F_127_DE40);
                ctx->f[5].u = ctx->f[3].u;
                LFS(4, F_1_DE00);
                BL(0x8019C5DCu, hle_fn_8019F050);
                LFS(31, F_1_DE00);
                cr_fcmp(ctx, 0, F(1), F(31));
                if (!CR_BIT(ctx, 1)) {
                    LFS(31, F_0_DE30);
                    cr_fcmp(ctx, 0, F(1), F(31));
                    if (!CR_BIT(ctx, 0)) {
                        ctx->f[31].u = ctx->f[1].u;
                    }
                }
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    ctx->f[1].u = ctx->f[31].u;
                    R(4) = 1;
                    R(5) = 5;
                    BL(0x8019C61Cu, hle_StrmSound_SetTrackVolume);
                }
                R(3) = gm_u32(R(1) + 8);
                if (CMPS(R(3), 0) != 0) {
                    LFS(0, F_1_DE00);
                    R(4) = 2;
                    R(5) = 5;
                    FS(1, F(0) - F(31));
                    BL(0x8019C63Cu, hle_StrmSound_SetTrackVolume);
                }
            }
        } else {
            LFS(3, F_0_DE30);
            LFS(2, F_127_DE40);
            ctx->f[5].u = ctx->f[3].u;
            LFS(4, F_1_DE00);
            BL(0x8019C588u, hle_fn_8019F050);
            LFS(0, F_1_DE00);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                LFS(0, F_0_DE30);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    ctx->f[0].u = ctx->f[1].u;
                }
            }
            ctx->f[1].u = ctx->f[0].u;
            R(3) = gm_u32(D_8042A4B0);
            R(4) = 5;
            BL(0x8019C5BCu, hle_fn_8019E9A0);
        }
        R(3) = R(1) + 8;
        BL(0x8019C654u, hle_fn_8027FD50);
    }
}

/* 0x8019C670: calls fn_80278780, hle_fn_8027A850; a 16-byte frame */
static void snd_9c670(GM_CTX) {
    I2_FN(0x8019C670u);
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        R(0) = gm_u16(R(3) + 28);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 3;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C6A4u, hle_fn_80278780);
            R(4) = 1;
            R(5) = 10;
            BL(0x8019C6B0u, hle_fn_8027A850);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 5;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C6C0u, hle_fn_80278780);
            R(4) = 1;
            R(5) = 10;
            BL(0x8019C6CCu, hle_fn_8027A850);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 8;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C6DCu, hle_fn_80278780);
            R(4) = 1;
            R(5) = 10;
            BL(0x8019C6E8u, hle_fn_8027A850);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 4;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C6F8u, hle_fn_80278780);
            R(4) = 1;
            R(5) = 10;
            BL(0x8019C704u, hle_fn_8027A850);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 4;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C714u, hle_fn_80278780);
            R(4) = 1;
            R(5) = 10;
            BL(0x8019C720u, hle_fn_8027A850);
        }
    }
}

/* 0x8019C730: calls fn_80278780, hle_fn_8027A850; a 16-byte frame */
static void snd_9c730(GM_CTX) {
    I2_FN(0x8019C730u);
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        R(0) = gm_u16(R(3) + 28);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 3;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C764u, hle_fn_80278780);
            R(4) = 0;
            R(5) = 10;
            BL(0x8019C770u, hle_fn_8027A850);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 5;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C780u, hle_fn_80278780);
            R(4) = 0;
            R(5) = 10;
            BL(0x8019C78Cu, hle_fn_8027A850);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 8;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C79Cu, hle_fn_80278780);
            R(4) = 0;
            R(5) = 10;
            BL(0x8019C7A8u, hle_fn_8027A850);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 4;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C7B8u, hle_fn_80278780);
            R(4) = 0;
            R(5) = 10;
            BL(0x8019C7C4u, hle_fn_8027A850);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 4;
            R(3) = gm_u32(R(3) + 1468);
            BL(0x8019C7D4u, hle_fn_80278780);
            R(4) = 0;
            R(5) = 10;
            BL(0x8019C7E0u, hle_fn_8027A850);
        }
    }
}

/* 0x8019C7F0: calls fn_8019D1C0, fn_80278780, hle_fn_8027A850; a 16-byte frame */
static void snd_9c7f0(GM_CTX) {
    I2_FN(0x8019C7F0u);
    NV_R(30, R(3));
    BL(0x8019C80Cu, hle_fn_8019D1C0);
    NV_R(31, 0);
    for (;;) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(3) = gm_u32(R(3) + 1468);
        R(0) = gm_u32(R(3) + 60);
        if (CMPU(R(31), R(0)) < 0) {
            GM_LOOP();
            if (CMPS(R(31), 0) != 0) {
                if (CMPU(R(31), 0x12u) != 0) {
                    R(4) = R(31);
                    BL(0x8019C82Cu, hle_fn_80278780);
                    R(4) = 1;
                    R(5) = 10;
                    BL(0x8019C838u, hle_fn_8027A850);
                }
            }
            NV_R(31, R(31) + 1);
        } else {
            R(0) = gm_u8(R(30) + 48);
            R(0) = R(0) | 0x4u;
            gm_set_u8(R(30) + 48, R(0));
            return;
        }
    }
}

/* 0x8019C880: calls fn_80278780, hle_fn_8027A850, fn_8019D2D0, fn_8019D480, fn_8019CA00; a 16-byte
 * frame */
static void snd_9c880(GM_CTX) {
    I2_FN(0x8019C880u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 48);
    R(0) = R(0) & 0xFBu;
    CR0(ctx, R(0));
    gm_set_u8(R(3) + 48, R(0));
    for (;;) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(3) = gm_u32(R(3) + 1468);
        R(0) = gm_u32(R(3) + 60);
        if (CMPU(R(31), R(0)) < 0) {
            GM_LOOP();
            R(4) = R(31);
            BL(0x8019C8B4u, hle_fn_80278780);
            R(4) = 0;
            R(5) = 10;
            BL(0x8019C8C0u, hle_fn_8027A850);
            NV_R(31, R(31) + 1);
        } else {
            break;
        }
    }
    R(3) = R(30);
    BL(0x8019C8E0u, hle_fn_8019D2D0);
    R(3) = R(30);
    BL(0x8019C8E8u, hle_fn_8019D480);
    R(0) = gm_u8(R(30) + 48);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(30) + 52);
        R(3) = R(30);
        BL(0x8019C900u, hle_fn_8019CA00);
    }
}

/* 0x8019C920: calls StopSoundRelated, fn_80278780, hle_fn_8027A7D0, fn_8019D480; a 16-byte frame */
static void snd_9c920(GM_CTX) {
    I2_FN(0x8019C920u);
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    BL(0x8019C944u, hle_StopSoundRelated);
    NV_R(31, 0);
    for (;;) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(3) = gm_u32(R(3) + 1468);
        R(0) = gm_u32(R(3) + 60);
        if (CMPU(R(31), R(0)) < 0) {
            GM_LOOP();
            if (CMPS(R(31), 0) != 0) {
                R(4) = R(31);
                BL(0x8019C95Cu, hle_fn_80278780);
                R(4) = 0;
                BL(0x8019C964u, hle_fn_8027A7D0);
            }
            NV_R(31, R(31) + 1);
        } else {
            break;
        }
    }
    R(3) = R(30);
    BL(0x8019C984u, hle_fn_8019D480);
    R(0) = gm_u8(R(30) + 48);
    R(3) = 1;
    gm_set_u8(R(30) + 61, R(3));
    R(0) = R(0) & 0xFBu;
    CR0(ctx, R(0));
    gm_set_u8(R(30) + 62, R(3));
    gm_set_u8(R(30) + 48, R(0));
}

/* 0x8019C9C0: a leaf */
static void snd_9c9c0(GM_CTX) {
    R(0) = gm_u8(R(3) + 48);
    R(3) = R(0) & 0xFFFFFFFEu;
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) & ~R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8019C9E0: calls fn_8019CA00 */
static void snd_9c9e0(GM_CTX) {
    R(4) = 3;
    hle_fn_8019CA00(ctx, base);
}

/* 0x8019C9F0 somethingAboutSound__FPv: calls fn_8019CC70 */
static void snd_somethingAboutSound__FPv(GM_CTX) {
    hle_fn_8019CC70(ctx, base);
}

/* 0x8019CA00: calls fn_80278780, hle_fn_8027A850, CheckIfPlayingSound, fn_80196150, fn_8019E9A0; a
 * 32-byte frame */
static void snd_9ca00(GM_CTX) {
    I2_FN(0x8019CA00u);
    cr_cmp_u(ctx, 0, R(4), 0x9u);
    LFS(31, F_0_2_DE14);
    NV_R(31, 20);
    R(0) = gm_u8(R(3) + 48);
    gm_set_u32(R(3) + 52, R(4));
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 48, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = GM_HA(JT_8032E1C4);
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = JT_8032E1C4;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x8019CA54u: {
            NV_R(31, 0);
            for (;;) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(3) = gm_u32(R(3) + 1468);
                R(0) = gm_u32(R(3) + 60);
                if (CMPU(R(31), R(0)) < 0) {
                    GM_LOOP();
                    if (CMPS(R(31), 0) != 0) {
                        if (CMPU(R(31), 0x12u) != 0) {
                            if (CMPU(R(31), 0x15u) != 0) {
                                R(4) = R(31);
                                BL(0x8019CA7Cu, hle_fn_80278780);
                                R(4) = 1;
                                R(5) = 10;
                                BL(0x8019CA88u, hle_fn_8027A850);
                            }
                        }
                    }
                    NV_R(31, R(31) + 1);
                } else {
                    break;
                }
            }
            LFS(31, F_0_3_DE0C);
            NV_R(31, 20);
            break;
        }
        case 0x8019CAACu: {
            NV_R(31, 0);
            for (;;) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(3) = gm_u32(R(3) + 1468);
                R(0) = gm_u32(R(3) + 60);
                if (CMPU(R(31), R(0)) < 0) {
                    GM_LOOP();
                    if (CMPS(R(31), 0) != 0) {
                        if (CMPU(R(31), 0x12u) != 0) {
                            if (CMPU(R(31), 0x15u) != 0) {
                                R(4) = R(31);
                                BL(0x8019CAD4u, hle_fn_80278780);
                                R(4) = 1;
                                R(5) = 10;
                                BL(0x8019CAE0u, hle_fn_8027A850);
                            }
                        }
                    }
                    NV_R(31, R(31) + 1);
                } else {
                    break;
                }
            }
            LFS(31, F_0_2_DE14);
            NV_R(31, 30);
            break;
        }
        case 0x8019CB04u: {
            NV_R(31, 0);
            for (;;) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(3) = gm_u32(R(3) + 1468);
                R(0) = gm_u32(R(3) + 60);
                if (CMPU(R(31), R(0)) < 0) {
                    GM_LOOP();
                    if (CMPS(R(31), 0) != 0) {
                        if (CMPU(R(31), 0x12u) != 0) {
                            if (CMPU(R(31), 0x13u) != 0) {
                                if (CMPU(R(31), 0x15u) != 0) {
                                    R(4) = R(31);
                                    BL(0x8019CB34u, hle_fn_80278780);
                                    R(4) = 1;
                                    R(5) = 10;
                                    BL(0x8019CB40u, hle_fn_8027A850);
                                }
                            }
                        }
                    }
                    NV_R(31, R(31) + 1);
                } else {
                    break;
                }
            }
            LFS(31, F_0_3_DE0C);
            NV_R(31, 30);
            break;
        }
        case 0x8019CB64u: {
            NV_R(30, 0);
            for (;;) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(3) = gm_u32(R(3) + 1468);
                R(0) = gm_u32(R(3) + 60);
                if (CMPU(R(30), R(0)) < 0) {
                    GM_LOOP();
                    if (CMPU(R(30), 0x1u) > 0) {
                        R(4) = R(30);
                        BL(0x8019CB7Cu, hle_fn_80278780);
                        R(4) = 1;
                        R(5) = 10;
                        BL(0x8019CB88u, hle_fn_8027A850);
                    }
                    NV_R(30, R(30) + 1);
                } else {
                    break;
                }
            }
            break;
        }
        case 0x8019CBA4u: {
            LFS(31, F_0_5_DE44);
            NV_R(31, 30);
            break;
        }
        case 0x8019CBB0u: {
            LFS(31, F_0_4_DE20);
            NV_R(31, 30);
            break;
        }
        case 0x8019CBBCu: {
            NV_R(30, 0);
            for (;;) {
                R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(3) = gm_u32(R(4) + 1468);
                R(0) = gm_u32(R(3) + 60);
                if (CMPU(R(30), R(0)) < 0) {
                    GM_LOOP();
                    do {
                        if (CMPU(R(30), 0x10u) >= 0) {
                            if (CMPU(R(30), 0x12u) <= 0) {
                                break;
                            }
                        }
                        if (CMPS(R(30), 0) != 0) {
                            if (CMPU(R(30), 0x15u) != 0) {
                                R(4) = R(30);
                                BL(0x8019CBECu, hle_fn_80278780);
                                R(4) = 1;
                                R(5) = 10;
                                BL(0x8019CBF8u, hle_fn_8027A850);
                            }
                        }
                    } while (0);
                    NV_R(30, R(30) + 1);
                } else {
                    break;
                }
            }
            LFS(31, F_0_3_DE0C);
            R(3) = R(4);
            NV_R(31, 15);
            R(4) = 175;
            BL(0x8019CC24u, hle_CheckIfPlayingSound);
            if (CMPS(R(3), 0) == 0) {
                break;
            } else {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = 30;
                LFS(1, F_0_3_DE0C);
                BL(0x8019CC3Cu, hle_fn_80196150);
                break;
            }
        }
        case 0x8019CC3Cu: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    ctx->f[1].u = ctx->f[31].u;
    R(3) = gm_u32(D_8042A4B0);
    R(4) = R(31);
    BL(0x8019CC4Cu, hle_fn_8019E9A0);
}

/* 0x8019CD30: calls fn_802D6CD0, fn_8019D1C0; a 16-byte frame */
static void snd_9cd30(GM_CTX) {
    I2_FN(0x8019CD30u);
    NV_R(31, R(3));
    BL(0x8019CD48u, hle_fn_802D6CD0);
    R(3) = R(31);
    BL(0x8019CD50u, hle_fn_8019D1C0);
    R(0) = gm_u8(R(31) + 48);
    R(0) = R(0) | 0x8u;
    gm_set_u8(R(31) + 48, R(0));
}

/* 0x8019CD70: calls fn_802D6E00, fn_8019D2D0, fn_8019D480, fn_8019CA00; a 16-byte frame */
static void snd_9cd70(GM_CTX) {
    I2_FN(0x8019CD70u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 48);
    R(4) = R(0) & 0xF7u;
    CR0(ctx, R(4));
    gm_set_u8(R(3) + 48, R(4));
    R(0) = R(4) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x20u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(4) & 0x4u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                BL(0x8019CDBCu, hle_fn_802D6E00);
                R(3) = R(31);
                BL(0x8019CDC4u, hle_fn_8019D2D0);
                R(3) = R(31);
                BL(0x8019CDCCu, hle_fn_8019D480);
                R(0) = gm_u8(R(31) + 48);
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    return;
                } else {
                    R(4) = gm_u32(R(31) + 52);
                    R(3) = R(31);
                    BL(0x8019CDE4u, hle_fn_8019CA00);
                    return;
                }
            }
        }
    }
    R(3) = 0;
    BL(0x8019CDB0u, hle_fn_802D6E00);
}

/* 0x8019CE00: calls fn_802D6E00, hle_fn_802D4250, fn_80260860, fn_802610C0; a 16-byte frame */
static void snd_9ce00(GM_CTX) {
    I2_FN(0x8019CE00u);
    NV_R(31, R(3));
    R(3) = 0;
    BL(0x8019CE1Cu, hle_fn_802D6E00);
    R(3) = 0;
    R(0) = 1;
    gm_set_u8(R(31) + 57, R(3));
    R(4) = 0;
    gm_set_u8(R(31) + 58, R(3));
    gm_set_u16(R(31) + 28, R(3));
    gm_set_u8(R(31) + 48, R(3));
    gm_set_u8(R(31) + 61, R(0));
    gm_set_u8(R(31) + 62, R(0));
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = R(3) + 248;
    BL(0x8019CE4Cu, hle_fn_802D4250);
    BL(0x8019CE50u, hle_fn_80260860);
    LFS(1, F_0_DE30);
    R(4) = 0;
    BL(0x8019CE5Cu, hle_fn_802610C0);
}

/* 0x8019CE70: calls fn_80278780, hle_fn_8027A850; a 16-byte frame */
static void snd_9ce70(GM_CTX) {
    I2_FN(0x8019CE70u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(3) = gm_u32(R(3) + 1468);
        R(0) = gm_u32(R(3) + 60);
        if (CMPU(R(31), R(0)) < 0) {
            GM_LOOP();
            R(4) = R(31);
            BL(0x8019CE98u, hle_fn_80278780);
            R(4) = 1;
            R(5) = 0;
            BL(0x8019CEA4u, hle_fn_8027A850);
            NV_R(31, R(31) + 1);
        } else {
            break;
        }
    }
    R(3) = gm_u8(R(30) + 48);
    R(0) = 0;
    R(3) = R(3) | 0x10u;
    gm_set_u8(R(30) + 48, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    gm_set_u8(R(3) + 2370, R(0));
}

/* 0x8019CEF0: calls fn_80278780, hle_fn_8027A850, fn_8019D480, fn_8019CA00; a 16-byte frame */
static void snd_9cef0(GM_CTX) {
    I2_FN(0x8019CEF0u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 48);
    R(4) = R(0) & 0xEFu;
    CR0(ctx, R(4));
    gm_set_u8(R(3) + 48, R(4));
    R(0) = R(4) & 0x20u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x4u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(4) & 0x8u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                NV_R(31, 0);
                for (;;) {
                    R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(3) = gm_u32(R(4) + 1468);
                    R(0) = gm_u32(R(3) + 60);
                    if (CMPU(R(31), R(0)) < 0) {
                        GM_LOOP();
                        R(4) = R(31);
                        BL(0x8019CF40u, hle_fn_80278780);
                        R(4) = 0;
                        R(5) = 10;
                        BL(0x8019CF4Cu, hle_fn_8027A850);
                        NV_R(31, R(31) + 1);
                    } else {
                        break;
                    }
                }
                R(0) = 1;
                gm_set_u8(R(4) + 2370, R(0));
                R(3) = R(30);
                BL(0x8019CF74u, hle_fn_8019D480);
                R(0) = gm_u8(R(30) + 48);
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = gm_u32(R(30) + 52);
                    R(3) = R(30);
                    BL(0x8019CF8Cu, hle_fn_8019CA00);
                }
            }
        }
    }
}

/* 0x8019CFB0: calls fn_8019D1C0, fn_80278780, hle_fn_8027A850; a 16-byte frame */
static void snd_9cfb0(GM_CTX) {
    I2_FN(0x8019CFB0u);
    NV_R(30, R(3));
    BL(0x8019CFCCu, hle_fn_8019D1C0);
    NV_R(31, 0);
    for (;;) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(3) = gm_u32(R(3) + 1468);
        R(0) = gm_u32(R(3) + 60);
        if (CMPU(R(31), R(0)) < 0) {
            GM_LOOP();
            if (CMPS(R(31), 0) != 0) {
                if (CMPU(R(31), 0x12u) != 0) {
                    R(4) = R(31);
                    BL(0x8019CFECu, hle_fn_80278780);
                    R(4) = 1;
                    R(5) = 10;
                    BL(0x8019CFF8u, hle_fn_8027A850);
                }
            }
            NV_R(31, R(31) + 1);
        } else {
            R(0) = gm_u8(R(30) + 48);
            R(0) = R(0) | 0x20u;
            gm_set_u8(R(30) + 48, R(0));
            return;
        }
    }
}

/* 0x8019D040: calls fn_80278780, hle_fn_8027A850, fn_8019D2D0, fn_8019D480, fn_8019CA00; a 16-byte
 * frame */
static void snd_9d040(GM_CTX) {
    I2_FN(0x8019D040u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 48);
    R(4) = R(0) & 0xDFu;
    CR0(ctx, R(4));
    gm_set_u8(R(3) + 48, R(4));
    R(0) = R(4) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x4u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
            for (;;) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(3) = gm_u32(R(3) + 1468);
                R(0) = gm_u32(R(3) + 60);
                if (CMPU(R(31), R(0)) < 0) {
                    GM_LOOP();
                    R(4) = R(31);
                    BL(0x8019D084u, hle_fn_80278780);
                    R(4) = 0;
                    R(5) = 10;
                    BL(0x8019D090u, hle_fn_8027A850);
                    NV_R(31, R(31) + 1);
                } else {
                    break;
                }
            }
            R(3) = R(30);
            BL(0x8019D0B0u, hle_fn_8019D2D0);
            R(3) = R(30);
            BL(0x8019D0B8u, hle_fn_8019D480);
            R(0) = gm_u8(R(30) + 48);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(30) + 52);
                R(3) = R(30);
                BL(0x8019D0D0u, hle_fn_8019CA00);
            }
        }
    }
}

/* 0x8019D0F0: calls fn_80195FB0; a 16-byte frame */
static void snd_9d0f0(GM_CTX) {
    I2_FN(0x8019D0F0u);
    R(0) = gm_u8(R(3) + 48);
    if (CMPU(R(0), 0x4u) < 0) {
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(3) + 48, R(0));
        R(4) = 1;
        R(5) = 0;
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        BL(0x8019D120u, hle_fn_80195FB0);
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(0) = 0;
        gm_set_u8(R(3) + 2370, R(0));
    }
}

/* 0x8019D140: calls fn_80195FB0, fn_8019CA00; a 16-byte frame */
static void snd_9d140(GM_CTX) {
    I2_FN(0x8019D140u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 48);
    if (CMPU(R(0), 0x4u) < 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = 0;
        R(5) = 0;
        BL(0x8019D170u, hle_fn_80195FB0);
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(0) = 1;
        gm_set_u8(R(3) + 2370, R(0));
        R(0) = gm_u8(R(31) + 48);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(31) + 52);
            R(3) = R(31);
            BL(0x8019D194u, hle_fn_8019CA00);
        }
    }
    R(0) = gm_u8(R(31) + 48);
    R(0) = R(0) & 0xFDu;
    CR0(ctx, R(0));
    gm_set_u8(R(31) + 48, R(0));
}

/* 0x8019D1C0: calls fn_80196BD0, fn_80195E80, fn_80195820; a 48-byte frame */
static void snd_9d1c0(GM_CTX) {
    I2_FN(0x8019D1C0u);
    NV_R(29, R(3));
    R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = gm_u32(R(4) + 2320);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, -1);
    } else {
        NV_R(31, gm_u32(R(3) + 156));
    }
    R(3) = gm_u32(R(4) + 2316);
    if (CMPS(R(3), 0) == 0) {
        NV_R(30, -1);
    } else {
        NV_R(30, gm_u32(R(3) + 156));
    }
    R(3) = R(4);
    BL(0x8019D218u, hle_fn_80196BD0);
    R(0) = gm_u8(R(29) + 62);
    NV_R(29, R(3));
    if (CMPS(R(0), 0) != 0) {
        LFS(0, F_1_DE00);
        R(3) = 118;
        R(0) = 1;
        gm_set_u32(R(1) + 8, R(3));
        NV_R(31, 118);
        NV_R(30, 118);
        gm_set_u32(R(1) + 12, R(3));
        STFS(R(1) + 16, 0);
        STFS(R(1) + 20, 0);
        gm_set_u8(R(1) + 24, R(0));
    }
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = 10;
    R(5) = 1;
    BL(0x8019D260u, hle_fn_80195E80);
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31);
    R(5) = R(30);
    R(6) = R(29);
    BL(0x8019D274u, hle_fn_80195820);
}

/* 0x8019D290: calls nw4r::snd::detail::BasicSound::Stop */
static void snd_9d290(GM_CTX) {
    R(3) = gm_u32(R(3) + 0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = -1;
    } else {
        R(0) = gm_u32(R(3) + 156);
    }
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            hle_Stop__Q44nw4r3snd6detail10BasicSoundFi(ctx, base);
        }
    }
}

/* 0x8019D2D0: calls fn_80278780, fn_8027A160, fn_8019D290, nw4r::snd::SoundHandle::DetachSound,
 * StopSoundRelated, fn_8019E2E0, fn_8019E940, fn_80196010, fn_80196050, fn_8019C9C0, fn_8019D1C0; a
 * 32-byte frame */
static void snd_9d2d0(GM_CTX) {
    I2_FN(0x8019D2D0u);
    R(4) = 18;
    NV_R(28, R(3));
    R(5) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = gm_u32(R(5) + 1468);
    BL(0x8019D300u, hle_fn_80278780);
    NV_R(31, gm_u32(R(3) + 4));
    NV_R(30, R(3) + 4);
    NV_R(29, 0);
    for (;;) {
        if (CMPU(R(31), R(30)) != 0) {
            GM_LOOP();
            R(4) = R(31);
            NV_R(31, gm_u32(R(31) + 0));
            R(3) = R(1) + 8;
            gm_set_u32(R(1) + 8, R(29));
            R(4) = R(4) - 248;
            BL(0x8019D328u, hle_fn_8027A160);
            R(3) = R(1) + 8;
            BL(0x8019D330u, hle_fn_8019D290);
            R(3) = R(1) + 8;
            BL(0x8019D338u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        } else {
            break;
        }
    }
    R(0) = gm_u8(R(28) + 62);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(28) + 20);
        R(0) = R(3) - 8;
        if (CMPU(R(0), 0x8u) <= 0) {
            R(0) = gm_u8(R(28) + 63);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(D_8042A4B0);
                BL(0x8019D3B0u, hle_fn_8019E2E0);
            }
        } else {
            if (CMPS(R(3), 17) != 0) {
                R(3) = gm_u32(D_8042A4B0);
                BL(0x8019D3BCu, hle_fn_8019E2E0);
            } else {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(0) = gm_u32(R(3) + 2312);
                if (CMPS(R(0), 0) != 0) {
                    return;
                } else {
                    R(0) = gm_u16(R(28) + 28);
                    R(0) = R(0) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(D_8042A4B0);
                        BL(0x8019D398u, hle_fn_8019E2E0);
                    }
                }
            }
        }
        R(3) = gm_u32(D_8042A4B0);
        BL(0x8019D3C4u, hle_fn_8019E940);
        R(0) = gm_u8(R(28) + 61);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 30;
            BL(0x8019D3DCu, hle_fn_80196010);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 30;
            BL(0x8019D3E8u, hle_fn_80196050);
        }
        R(3) = R(28);
        BL(0x8019D3F0u, hle_fn_8019C9C0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(28);
            BL(0x8019D400u, hle_fn_8019D1C0);
        }
    } else {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = 0;
        BL(0x8019D358u, hle_StopSoundRelated);
    }
}

/* 0x8019D420: calls fn_801963B0; a 16-byte frame */
static void snd_9d420(GM_CTX) {
    I2_FN(0x8019D420u);
    R(0) = gm_u8(R(3) + 48);
    R(0) = R(0) & 0xFEu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        BL(0x8019D440u, hle_fn_801963B0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8019D470 SndSceneMgr::FUN_8019d5b0: a leaf */
static void snd_SndSceneMgr_FUN_8019d5b0(GM_CTX) {
    gm_set_u32(R(3) + 36, R(4));
}

/* 0x8019D480: calls fn_802D5080, fn_802D5090, fn_802D50A0, fn_801964F0; a 256-byte frame */
static void snd_9d480(GM_CTX) {
    I2_FN(0x8019D480u);
    int brk_8019db68 = 0;
    do {
        LFS(4, F_1_DE00);
        R(4) = 5;
        R(0) = 0;
        LFS(3, F_0_DE30);
        LFS(1, F_10);
        LFS(0, F_0_5_DE44);
        LFS(9, F_0_02);
        LFS(6, F_0_4_DE20);
        LFS(2, F_160);
        LFS(8, F_3_DE4C);
        LFS(7, F_0_6_DE50);
        LFS(5, F_0_1);
        NV_R(31, GM_HA(JT_8032E0D8));
        NV_R(31, JT_8032E0D8);
        STFS(R(1) + 128, 9);
        STFS(R(1) + 132, 8);
        STFS(R(1) + 136, 7);
        STFS(R(1) + 140, 6);
        STFS(R(1) + 144, 5);
        STFS(R(1) + 148, 4);
        gm_set_u32(R(1) + 152, R(4));
        STFS(R(1) + 156, 9);
        gm_set_u32(R(1) + 160, R(0));
        STFS(R(1) + 164, 3);
        STFS(R(1) + 168, 4);
        STFS(R(1) + 108, 2);
        STFS(R(1) + 112, 6);
        STFS(R(1) + 116, 4);
        STFS(R(1) + 120, 2);
        STFS(R(1) + 124, 4);
        R(0) = gm_u32(R(3) + 20);
        STFS(R(1) + 88, 1);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
        STFS(R(1) + 12, 0);
        STFS(R(1) + 36, 4);
        STFS(R(1) + 60, 3);
        STFS(R(1) + 84, 4);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 36);
            if (CMPU(R(0), 0xEu) <= 0) {
                R(3) = GM_HA(JT_8032E240);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = JT_8032E240;
                R(3) = gm_u32(R(3) + R(0));
                ctx->ctr = R(3);
                switch (ctx->ctr) {
                case 0x8019D5D0u: {
                    break;
                }
                case 0x8019D638u: {
                    LFS(0, F_5);
                    R(5) = R(1) + 128;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    gm_set_u32(R(1) + 160, R(4));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 0);
                    BL(0x8019D658u, hle_fn_802D5080);
                    LFS(1, F_180);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_5_DE44);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D680u, hle_fn_802D5090);
                    LFS(31, F_0_04);
                    LFS(30, F_0_1);
                    LFS(29, F_0_03);
                    LFS(28, F_0_05);
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D694u: {
                    LFS(0, F_5);
                    R(5) = R(1) + 128;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    gm_set_u32(R(1) + 160, R(4));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 0);
                    BL(0x8019D6B4u, hle_fn_802D5080);
                    LFS(1, F_180);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_5_DE44);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D6DCu, hle_fn_802D5090);
                    LFS(31, F_0_04);
                    LFS(30, F_0_1);
                    LFS(29, F_0_03);
                    LFS(28, F_0_05);
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D6F0u: {
                    LFS(0, F_5);
                    R(5) = R(1) + 128;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    gm_set_u32(R(1) + 160, R(4));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 0);
                    BL(0x8019D710u, hle_fn_802D5080);
                    LFS(1, F_180);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_5_DE44);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D738u, hle_fn_802D5090);
                    LFS(31, F_0_04);
                    LFS(30, F_0_08);
                    ctx->f[29].u = ctx->f[31].u;
                    ctx->f[28].u = ctx->f[30].u;
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D74Cu: {
                    LFS(0, F_3_5);
                    R(5) = R(1) + 128;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    gm_set_u32(R(1) + 160, R(4));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 0);
                    BL(0x8019D76Cu, hle_fn_802D5080);
                    LFS(1, F_180);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_4_DE20);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D794u, hle_fn_802D5090);
                    LFS(31, F_0_07);
                    LFS(30, F_0_15);
                    LFS(29, F_0_05);
                    LFS(28, F_0_1);
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D7A8u: {
                    LFS(1, F_1_2_DE8C);
                    R(0) = 2;
                    LFS(0, F_0_9);
                    R(5) = R(1) + 128;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 0;
                    gm_set_u32(R(1) + 160, R(0));
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 1);
                    STFS(R(1) + 140, 0);
                    BL(0x8019D7D4u, hle_fn_802D5080);
                    LFS(1, F_100);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_1);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D7FCu, hle_fn_802D5090);
                    LFS(31, F_0_07);
                    ctx->f[30].u = ctx->f[31].u;
                    ctx->f[29].u = ctx->f[31].u;
                    ctx->f[28].u = ctx->f[31].u;
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D810u: {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(0) = 2;
                    gm_set_u32(R(1) + 160, R(0));
                    R(5) = R(1) + 128;
                    R(3) = R(3) + 2220;
                    R(4) = 0;
                    STFS(R(1) + 132, 8);
                    BL(0x8019D830u, hle_fn_802D5080);
                    LFS(1, F_180);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_3_DE0C);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D858u, hle_fn_802D5090);
                    LFS(31, F_0_1);
                    LFS(29, F_0_03);
                    ctx->f[30].u = ctx->f[31].u;
                    ctx->f[28].u = ctx->f[31].u;
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D86Cu: {
                    LFS(0, F_0_9);
                    R(0) = 3;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(5) = R(1) + 128;
                    gm_set_u32(R(1) + 160, R(0));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 140, 0);
                    BL(0x8019D890u, hle_fn_802D5080);
                    LFS(1, F_190);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_4_DE20);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D8B8u, hle_fn_802D5090);
                    LFS(31, F_0_05);
                    LFS(30, F_0_12);
                    ctx->f[29].u = ctx->f[31].u;
                    LFS(28, F_0_07);
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D8CCu: {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(0) = 4;
                    gm_set_u32(R(1) + 160, R(0));
                    R(5) = R(1) + 128;
                    R(3) = R(3) + 2220;
                    R(4) = 0;
                    STFS(R(1) + 140, 5);
                    BL(0x8019D8ECu, hle_fn_802D5080);
                    LFS(1, F_190);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_3_DE0C);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D914u, hle_fn_802D5090);
                    LFS(31, F_0_1);
                    LFS(30, F_0_13);
                    ctx->f[29].u = ctx->f[31].u;
                    LFS(28, F_0_08);
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D928u: {
                    LFS(0, F_0_2_DE14);
                    R(0) = 3;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(5) = R(1) + 128;
                    gm_set_u32(R(1) + 160, R(0));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 140, 0);
                    BL(0x8019D94Cu, hle_fn_802D5080);
                    LFS(1, F_200);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_38);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D974u, hle_fn_802D5090);
                    LFS(31, F_0_07);
                    LFS(30, F_0_08);
                    ctx->f[29].u = ctx->f[31].u;
                    LFS(28, F_0_04);
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D988u: {
                    LFS(0, F_1_8);
                    R(0) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(5) = R(1) + 128;
                    gm_set_u32(R(1) + 160, R(0));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 0);
                    STFS(R(1) + 136, 6);
                    BL(0x8019D9B0u, hle_fn_802D5080);
                    LFS(2, F_100);
                    R(5) = R(1) + 108;
                    LFS(1, F_32_DEAC);
                    R(4) = 1;
                    LFS(0, F_0_83);
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 2);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019D9DCu, hle_fn_802D5090);
                    LFS(31, F_0_04);
                    LFS(30, F_0_08);
                    ctx->f[29].u = ctx->f[31].u;
                    LFS(28, F_0_1);
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019D9F0u: {
                    LFS(0, F_2_5);
                    R(0) = 2;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(5) = R(1) + 128;
                    gm_set_u32(R(1) + 160, R(0));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 0);
                    BL(0x8019DA14u, hle_fn_802D5080);
                    LFS(1, F_94);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_13);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019DA3Cu, hle_fn_802D5090);
                    LFS(31, F_0_06);
                    LFS(30, F_0_17);
                    ctx->f[29].u = ctx->f[31].u;
                    ctx->f[28].u = ctx->f[30].u;
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019DA50u: {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(5) = R(1) + 128;
                    gm_set_u32(R(1) + 160, R(4));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 4);
                    BL(0x8019DA6Cu, hle_fn_802D5080);
                    LFS(1, F_350);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_1);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019DA94u, hle_fn_802D5090);
                    LFS(31, F_0_01);
                    LFS(30, F_0_02);
                    ctx->f[29].u = ctx->f[31].u;
                    ctx->f[28].u = ctx->f[30].u;
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019DAA8u: {
                    LFS(0, F_0_3_DE0C);
                    R(0) = 2;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(5) = R(1) + 128;
                    gm_set_u32(R(1) + 160, R(0));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 0);
                    BL(0x8019DACCu, hle_fn_802D5080);
                    LFS(2, F_60);
                    R(5) = R(1) + 108;
                    LFS(1, F_22);
                    R(4) = 1;
                    LFS(0, F_0_4_DE20);
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 2);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019DAF8u, hle_fn_802D5090);
                    LFS(31, F_0_1);
                    LFS(30, F_0_15);
                    ctx->f[29].u = ctx->f[31].u;
                    ctx->f[28].u = ctx->f[30].u;
                    brk_8019db68 = 1;
                    break;
                }
                case 0x8019DB0Cu: {
                    LFS(0, F_0_8_DED0);
                    R(0) = 2;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(5) = R(1) + 128;
                    gm_set_u32(R(1) + 160, R(0));
                    R(4) = 0;
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 132, 0);
                    BL(0x8019DB30u, hle_fn_802D5080);
                    LFS(1, F_39);
                    R(5) = R(1) + 108;
                    LFS(0, F_0_3_DE0C);
                    R(4) = 1;
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    STFS(R(1) + 120, 1);
                    R(3) = R(3) + 2220;
                    STFS(R(1) + 108, 1);
                    STFS(R(1) + 112, 0);
                    BL(0x8019DB58u, hle_fn_802D5090);
                    LFS(31, F_0_07);
                    LFS(30, F_0_15);
                    ctx->f[29].u = ctx->f[31].u;
                    ctx->f[28].u = ctx->f[30].u;
                    brk_8019db68 = 1;
                    break;
                }
                default: ppc_call_indirect(ctx, base, ctx->ctr); return;
                }
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
                if (brk_8019db68) break;
            }
            LFS(1, F_4);
            R(0) = 5;
            LFS(0, F_0_DE30);
            R(5) = R(1) + 128;
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 0;
            gm_set_u32(R(1) + 160, R(0));
            R(3) = R(3) + 2220;
            STFS(R(1) + 132, 1);
            STFS(R(1) + 140, 0);
            BL(0x8019D5FCu, hle_fn_802D5080);
            LFS(1, F_120);
            R(5) = R(1) + 108;
            LFS(0, F_0_1);
            R(4) = 1;
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            STFS(R(1) + 120, 1);
            R(3) = R(3) + 2220;
            STFS(R(1) + 108, 1);
            STFS(R(1) + 112, 0);
            BL(0x8019D624u, hle_fn_802D5090);
            LFS(29, F_0_04);
            LFS(31, F_0_03);
            ctx->f[28].u = ctx->f[29].u;
            LFS(30, F_0_01);
        } else {
            LFS(0, F_4);
            R(5) = R(1) + 128;
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            gm_set_u32(R(1) + 160, R(4));
            R(4) = 0;
            R(3) = R(3) + 2220;
            STFS(R(1) + 132, 0);
            STFS(R(1) + 140, 3);
            BL(0x8019D570u, hle_fn_802D5080);
            LFS(1, F_120);
            R(5) = R(1) + 108;
            LFS(0, F_0_1);
            R(4) = 1;
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            STFS(R(1) + 120, 1);
            R(3) = R(3) + 2220;
            STFS(R(1) + 108, 1);
            STFS(R(1) + 112, 0);
            BL(0x8019D598u, hle_fn_802D5090);
            LFS(29, F_0_04);
            LFS(31, F_0_03);
            ctx->f[28].u = ctx->f[29].u;
            LFS(30, F_0_01);
        }
    } while (0);
    brk_8019db68 = 0;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    NV_R(30, R(3) + 2220);
    BL(0x8019DB74u, hle_fn_802D50A0);
    R(5) = R(3);
    R(3) = R(30);
    R(4) = 2;
    BL(0x8019DB84u, hle_fn_802D5080);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 276;
    R(5) = 0;
    BL(0x8019DB98u, hle_fn_801964F0);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 276;
    R(5) = 1;
    BL(0x8019DBACu, hle_fn_801964F0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 292;
    R(5) = 0;
    BL(0x8019DBC0u, hle_fn_801964F0);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 292;
    R(5) = 1;
    BL(0x8019DBD4u, hle_fn_801964F0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 308;
    R(5) = 0;
    BL(0x8019DBE8u, hle_fn_801964F0);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 308;
    R(5) = 1;
    BL(0x8019DBFCu, hle_fn_801964F0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 324;
    R(5) = 0;
    BL(0x8019DC10u, hle_fn_801964F0);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 324;
    R(5) = 1;
    BL(0x8019DC24u, hle_fn_801964F0);
    ctx->f[1].u = ctx->f[29].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 340;
    R(5) = 0;
    BL(0x8019DC38u, hle_fn_801964F0);
    ctx->f[1].u = ctx->f[28].u;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(31) + 340;
    R(5) = 1;
    BL(0x8019DC4Cu, hle_fn_801964F0);
}

/* 0x8019DC90: calls nw4r::snd::SoundArchive::ReadSoundInfo; a 48-byte frame */
static void snd_9dc90(GM_CTX) {
    I2_FN(0x8019DC90u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 17) == 0) {
        R(0) = gm_u16(R(3) + 28);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 60);
            R(0) = cntlzw(R(0));
            NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
        } else {
            NV_R(31, 0);
        }
    }
    do {
        if (CMPS(R(31), 0) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(5) = R(1) + 8;
            R(3) = gm_u32(R(3) + 256);
            BL(0x8019DCF0u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
            R(0) = gm_u32(R(1) + 12);
            if (CMPU(R(0), 0x4u) != 0) {
                if (CMPU(R(0), 0x6u) != 0) {
                    if (CMPU(R(0), 0x1u) != 0) {
                        if (CMPU(R(0), 0x9u) != 0) {
                            break;
                        }
                    }
                }
            }
            NV_R(31, 0);
        }
    } while (0);
    R(0) = gm_u8(R(30) + 61);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x8019DD50: calls fn_8019DE20, fn_802BA330, __dl__FPv; a 16-byte frame */
static void snd_9dd50(GM_CTX) {
    I2_FN(0x8019DD50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_8032E288);
        R(4) = VT_8032E288;
        gm_set_u32(R(3) + 0, R(4));
        R(0) = gm_u32(D_8042A4B4);
        if (CMPU(R(3), R(0)) == 0) {
            BL(0x8019DD90u, hle_fn_8019DE20);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x8019DD9Cu, hle_fn_802BA330);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8019DDACu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8019DDD0: calls __nw__FUl, fn_8019DE30; a 16-byte frame */
static void snd_9ddd0(GM_CTX) {
    I2_FN(0x8019DDD0u);
    R(0) = gm_u32(D_8042A4B0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 108;
        BL(0x8019DDF0u, hle___nw__FUl);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8019DDFCu, hle_fn_8019DE30);
        }
        gm_set_u32(D_8042A4B0, R(3));
        gm_set_u32(D_8042A4B4, R(3));
    }
    R(3) = gm_u32(D_8042A4B0);
}

/* 0x8019DE20: a leaf */
static void snd_9de20(GM_CTX) {
    R(0) = 0;
    gm_set_u32(D_8042A4B0, R(0));
    gm_set_u32(D_8042A4B4, R(0));
}

/* 0x8019DE30: calls fn_802BA2D0; a 16-byte frame */
static void snd_9de30(GM_CTX) {
    I2_FN(0x8019DE30u);
    NV_R(31, R(3));
    BL(0x8019DE48u, hle_fn_802BA2D0);
    LFS(0, F_1_DED8);
    R(3) = GM_HA(VT_8032E288);
    R(4) = 0;
    R(5) = 118;
    R(3) = VT_8032E288;
    R(6) = -1;
    R(0) = 1;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 16, R(6));
    gm_set_u32(R(31) + 20, R(5));
    gm_set_u32(R(31) + 24, R(5));
    gm_set_u32(R(31) + 28, R(4));
    gm_set_u32(R(31) + 32, R(4));
    gm_set_u32(R(31) + 36, R(4));
    gm_set_u32(R(31) + 40, R(4));
    gm_set_u32(R(31) + 44, R(4));
    gm_set_u32(R(31) + 48, R(4));
    gm_set_u32(R(31) + 52, R(4));
    gm_set_u32(R(31) + 56, R(5));
    gm_set_u32(R(31) + 60, R(5));
    STFS(R(31) + 64, 0);
    STFS(R(31) + 68, 0);
    gm_set_u8(R(31) + 72, R(0));
}

/* 0x8019DEC0: a leaf */
static void snd_9dec0(GM_CTX) {
    LFS(0, F_1_DED8);
    R(6) = 0;
    R(7) = 118;
    R(5) = 1;
    R(8) = -1;
    R(4) = 117;
    R(0) = 15;
    gm_set_u32(R(3) + 16, R(8));
    gm_set_u32(R(3) + 20, R(7));
    gm_set_u32(R(3) + 24, R(7));
    gm_set_u32(R(3) + 28, R(6));
    gm_set_u32(R(3) + 32, R(6));
    gm_set_u32(R(3) + 36, R(6));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(6));
    gm_set_u32(R(3) + 48, R(6));
    gm_set_u32(R(3) + 52, R(6));
    gm_set_u32(R(3) + 56, R(7));
    gm_set_u32(R(3) + 60, R(7));
    STFS(R(3) + 64, 0);
    STFS(R(3) + 68, 0);
    gm_set_u8(R(3) + 72, R(5));
    gm_set_u32(R(3) + 76, R(6));
    gm_set_u32(R(3) + 80, R(6));
    gm_set_u32(R(3) + 84, R(6));
    gm_set_u32(R(3) + 88, R(4));
    gm_set_u8(R(3) + 92, R(5));
    gm_set_u32(R(3) + 96, R(8));
    gm_set_u8(R(3) + 100, R(5));
    gm_set_u32(R(3) + 104, R(0));
}

/* 0x8019DF40: calls fn_8019E800 */
static void snd_9df40(GM_CTX) {
    hle_fn_8019E800(ctx, base);
}

/* 0x8019DF50: a leaf */
static void snd_9df50(GM_CTX) {
    LFS(0, F_1_DED8);
    R(4) = 118;
    R(0) = 1;
    gm_set_u32(R(3) + 56, R(4));
    gm_set_u32(R(3) + 60, R(4));
    STFS(R(3) + 64, 0);
    STFS(R(3) + 68, 0);
    gm_set_u8(R(3) + 72, R(0));
}

/* 0x8019DF80: a leaf */
static void snd_9df80(GM_CTX) {
    if (CMPU(R(4), 0x1Bu) > 0) {
        R(3) = 0;
    } else {
        R(3) = GM_HA(D_802F6530);
        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
        R(3) = D_802F6530;
        R(3) = gm_u32(R(3) + R(0));
    }
}

/* 0x8019DFB0: a leaf */
static void snd_9dfb0(GM_CTX) {
    if (CMPU(R(4), 0x1Bu) > 0) {
        R(3) = 0;
    } else {
        R(3) = GM_HA(D_802F6610);
        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
        R(3) = D_802F6610;
        R(3) = gm_u32(R(3) + R(0));
    }
}

/* 0x8019DFE0: a leaf */
static void snd_9dfe0(GM_CTX) {
    if (CMPU(R(4), 0x1Bu) <= 0) {
        R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
        R(0) = gm_u8(R(3) + 56);
        if (CMPS(R(0), 0) == 0) {
            R(3) = GM_HA(D_802F66F0);
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            R(3) = D_802F66F0;
            R(3) = gm_u32(R(3) + R(0));
        } else {
            R(3) = GM_HA(D_802F67D8);
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            R(3) = D_802F67D8;
            R(3) = gm_u32(R(3) + R(0));
        }
    } else {
        R(3) = 0;
    }
}

/* 0x8019E030: a leaf */
static void snd_9e030(GM_CTX) {
    if (CMPU(R(4), 0x1Bu) <= 0) {
        R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
        R(0) = gm_u8(R(3) + 56);
        if (CMPS(R(0), 0) == 0) {
            R(3) = GM_HA(D_802F68C0);
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            R(3) = D_802F68C0;
            R(3) = gm_u32(R(3) + R(0));
        } else {
            R(3) = GM_HA(D_802F69A8);
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            R(3) = D_802F69A8;
            R(3) = gm_u32(R(3) + R(0));
        }
    } else {
        R(3) = 0;
    }
}

/* 0x8019E080: calls fn_8019DFE0, fn_8019E030, StopSoundRelated, fn_80195BF0, fn_80195E80,
 * fn_8019DF80, fn_8019DFB0, nw4r::snd::SoundArchive::GetSoundType, fn_80275760, fn_8019F090,
 * nw4r::snd::SoundHandle::DetachSound, fn_80195820; a 32-byte frame */
static void snd_9e080(GM_CTX) {
    I2_FN(0x8019E080u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 17);
    NV_R(31, gm_u32(R(3) + 20));
    NV_R(30, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) + 29;
        gm_set_u32(R(3) + 16, R(0));
        BL(0x8019E16Cu, hle_fn_8019DF80);
        NV_R(29, R(3));
        R(3) = R(30);
        R(4) = R(27);
        BL(0x8019E17Cu, hle_fn_8019DFB0);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        NV_R(28, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(31), 0) != 0) {
                if (CMPU(R(31), R(29)) != 0) {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 50;
                    BL(0x8019E1ECu, hle_StopSoundRelated);
                } else {
                    R(3) = 1;
                    R(11) = R(1) + 32;
                    return;
                }
            } else {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = 50;
                BL(0x8019E1CCu, hle_StopSoundRelated);
            }
            R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
            R(0) = 1;
            gm_set_u8(R(3) + 62, R(0));
        } else {
            R(0) = 0;
            gm_set_u32(R(30) + 20, R(0));
            R(4) = 50;
            gm_set_u32(R(30) + 24, R(0));
            gm_set_u32(R(30) + 28, R(0));
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            BL(0x8019E1A4u, hle_StopSoundRelated);
            R(4) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
            R(0) = 1;
            R(3) = 1;
            gm_set_u8(R(4) + 62, R(0));
            R(11) = R(1) + 32;
            return;
        }
    } else {
        gm_set_u32(R(3) + 16, R(5));
        R(4) = R(28);
        BL(0x8019E0B8u, hle_fn_8019DFE0);
        NV_R(29, R(3));
        R(3) = R(30);
        R(4) = R(28);
        BL(0x8019E0C8u, hle_fn_8019E030);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        NV_R(28, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(31), 0) != 0) {
                if (CMPU(R(31), R(29)) != 0) {
                    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                    R(0) = gm_u16(R(3) + 28);
                    R(0) = R(0) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(4) = 50;
                        BL(0x8019E15Cu, hle_StopSoundRelated);
                    } else {
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(4) = 50;
                        BL(0x8019E13Cu, hle_fn_80195BF0);
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(4) = 50;
                        R(5) = 0;
                        BL(0x8019E14Cu, hle_fn_80195E80);
                    }
                } else {
                    R(3) = 1;
                    R(11) = R(1) + 32;
                    return;
                }
            } else {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = 50;
                BL(0x8019E10Cu, hle_StopSoundRelated);
            }
        } else {
            R(0) = 0;
            gm_set_u32(R(30) + 20, R(0));
            R(4) = 50;
            gm_set_u32(R(30) + 24, R(0));
            gm_set_u32(R(30) + 28, R(0));
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            BL(0x8019E0F0u, hle_StopSoundRelated);
            R(3) = 1;
            R(11) = R(1) + 32;
            return;
        }
    }
    gm_set_u32(R(30) + 20, R(29));
    R(4) = R(29);
    gm_set_u32(R(30) + 24, R(28));
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = gm_u32(R(3) + 256);
    BL(0x8019E210u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
    cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
    gm_set_u32(R(30) + 28, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(30) + 32, R(0));
    } else {
        R(0) = 10500;
        gm_set_u32(R(30) + 32, R(0));
    }
    R(0) = gm_u32(R(30) + 32);
    R(4) = R(29);
    gm_set_u32(R(30) + 76, R(0));
    gm_set_u32(R(30) + 80, R(0));
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = gm_u32(R(3) + 256);
    BL(0x8019E24Cu, hle_fn_80275760);
    R(3) = R(3) & 0x3FFu;
    BL(0x8019E254u, hle_fn_8019F090);
    R(0) = gm_u32(R(30) + 28);
    gm_set_u32(R(30) + 36, R(3));
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(30) + 20);
        if (CMPU(R(0), 0x749u) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(3) = R(3) + 2320;
            BL(0x8019E290u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
            if (CMPU(R(31), 0x749u) != 0) {
                R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                R(0) = 1;
                R(6) = 0;
                gm_set_u8(R(3) + 57, R(0));
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = gm_u32(R(30) + 20);
                R(5) = gm_u32(R(30) + 24);
                BL(0x8019E2C0u, hle_fn_80195820);
            } else {
                R(3) = 1;
                R(11) = R(1) + 32;
                return;
            }
        } else {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(3) = R(3) + 2320;
            BL(0x8019E27Cu, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
            R(3) = 1;
            R(11) = R(1) + 32;
            return;
        }
    }
    R(3) = 1;
    R(11) = R(1) + 32;
}

/* 0x8019E2E0: calls fn_802667D0, fn_80195960, fn_80195490, fn_8027FC50, hle_fn_8027D440, fn_8019C9C0,
 * fn_8019D1C0, fn_8027FD50; a 32-byte frame */
static void snd_9e2e0(GM_CTX) {
    I2_FN(0x8019E2E0u);
    do {
        NV_R(31, R(3));
        R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(3) = gm_u32(R(4) + 2308);
        cr_cmp_s(ctx, 1, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 6)) {
            R(0) = gm_u8(R(4) + 2289);
            if (CMPS(R(0), 0) != 0) {
                NV_R(30, 0);
                if (!CR_BIT(ctx, 6)) {
                    BL(0x8019E320u, hle_fn_802667D0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(30, 1);
                    }
                }
                if (CMPS(R(30), 0) == 0) {
                    R(0) = 1;
                    break;
                }
            }
        }
        R(0) = 0;
    } while (0);
    if (CMPS(R(0), 0) == 0) {
        do {
            R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(3) = gm_u32(R(4) + 2320);
            cr_cmp_s(ctx, 1, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 6)) {
                R(0) = gm_u8(R(4) + 2290);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(30, 0);
                    if (!CR_BIT(ctx, 6)) {
                        BL(0x8019E370u, hle_fn_802667D0);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(30, 1);
                        }
                    }
                    if (CMPS(R(30), 0) == 0) {
                        R(0) = 1;
                        break;
                    }
                }
            }
            R(0) = 0;
        } while (0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
            R(0) = gm_u8(R(3) + 68);
            if (CMPS(R(0), 0) == 0) {
                do {
                    R(0) = gm_u32(R(31) + 28);
                    NV_R(30, 1);
                    if (CMPS(R(0), 2) == 0) {
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        BL(0x8019E3F4u, hle_fn_80195960);
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                            R(4) = gm_u32(R(31) + 20);
                            R(5) = gm_u32(R(31) + 24);
                            BL(0x8019E40Cu, hle_fn_80195490);
                        }
                        R(4) = gm_u32(R(31) + 20);
                        NV_R(30, R(3));
                        R(0) = gm_u32(R(31) + 24);
                        gm_set_u32(R(31) + 88, R(4));
                        gm_set_u32(R(31) + 56, R(4));
                        gm_set_u32(R(31) + 60, R(0));
                    } else {
                        if (CMPS(R(0), 1) != 0) {
                            if (CMPS(R(0), 3) != 0) {
                                R(0) = 0;
                                gm_set_u32(R(31) + 88, R(0));
                                gm_set_u32(R(31) + 56, R(0));
                                gm_set_u32(R(31) + 60, R(0));
                                break;
                            }
                        }
                        R(3) = gm_u32(R(31) + 20);
                        R(0) = 0;
                        gm_set_u32(R(31) + 88, R(3));
                        gm_set_u32(R(31) + 56, R(3));
                        gm_set_u32(R(31) + 60, R(0));
                    }
                } while (0);
                R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(3) = R(1) + 8;
                R(4) = R(4) + 2320;
                BL(0x8019E44Cu, hle_fn_8027FC50);
                R(0) = gm_u32(R(1) + 8);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(1) + 8);
                    R(3) = R(3) + 272;
                    BL(0x8019E46Cu, hle_fn_8027D440);
                } else {
                    R(3) = -1;
                }
                if (CMPS(R(3), 0) == 0) {
                    R(0) = gm_u32(R(31) + 32);
                    gm_set_u32(R(31) + 80, R(0));
                    gm_set_u32(R(31) + 76, R(0));
                }
                R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                BL(0x8019E488u, hle_fn_8019C9C0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                    BL(0x8019E498u, hle_fn_8019D1C0);
                }
                R(3) = R(1) + 8;
                BL(0x8019E4A0u, hle_fn_8027FD50);
                R(3) = R(30);
                return;
            } else {
                R(3) = 0;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x8019E4C0: calls StopSoundRelated, CheckIfPlayingSound, fn_80195CB0, fn_80195C50,
 * nw4r::snd::SoundHandle::DetachSound, fn_8019E2E0, fn_8019E6F0, fn_801953B0, fn_80195420,
 * fn_80275760, fn_8019F090, fn_8019C9C0, fn_8019D1C0; a 16-byte frame */
static void snd_9e4c0(GM_CTX) {
    I2_FN(0x8019E4C0u);
    NV_R(31, R(3));
    R(4) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    R(0) = gm_u8(R(4) + 31);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = 1;
        BL(0x8019E514u, hle_StopSoundRelated);
        R(0) = gm_u32(R(31) + 16);
        if (CMPS(R(0), 13) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 175;
            BL(0x8019E52Cu, hle_CheckIfPlayingSound);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = 1;
                BL(0x8019E540u, hle_fn_80195CB0);
            }
        }
        R(0) = 118;
        R(3) = 0;
        gm_set_u32(R(31) + 88, R(3));
        gm_set_u32(R(31) + 56, R(0));
        gm_set_u32(R(31) + 60, R(0));
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(4) = 15;
            BL(0x8019E564u, hle_fn_80195C50);
            R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(3) = R(3) + 2312;
            BL(0x8019E570u, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
            R(3) = R(31);
            BL(0x8019E578u, hle_fn_8019E2E0);
            R(3) = R(31);
            BL(0x8019E580u, hle_fn_8019E6F0);
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = 0;
                BL(0x8019E590u, hle_StopSoundRelated);
                R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                R(4) = 117;
                BL(0x8019E59Cu, hle_fn_801953B0);
                R(0) = 118;
                R(3) = 117;
                gm_set_u32(R(31) + 88, R(3));
                gm_set_u32(R(31) + 56, R(0));
                gm_set_u32(R(31) + 60, R(0));
            } else {
                if (CMPS(R(0), 4) == 0) {
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 15;
                    BL(0x8019E5C0u, hle_StopSoundRelated);
                    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                    R(4) = 1895;
                    BL(0x8019E5CCu, hle_fn_80195420);
                    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
                    R(0) = gm_u8(R(3) + 56);
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(4) = 1895;
                        BL(0x8019E628u, hle_fn_80195420);
                        R(3) = 1895;
                        R(0) = 0;
                        gm_set_u32(R(31) + 88, R(3));
                        R(4) = 1895;
                        gm_set_u32(R(31) + 56, R(3));
                        gm_set_u32(R(31) + 40, R(0));
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(3) = gm_u32(R(3) + 256);
                        BL(0x8019E64Cu, hle_fn_80275760);
                        R(3) = R(3) & 0x3FFu;
                        BL(0x8019E654u, hle_fn_8019F090);
                        gm_set_u32(R(31) + 44, R(3));
                    } else {
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(4) = 1896;
                        BL(0x8019E5E8u, hle_fn_80195420);
                        R(3) = 1896;
                        R(0) = 0;
                        gm_set_u32(R(31) + 88, R(3));
                        R(4) = 1896;
                        gm_set_u32(R(31) + 56, R(3));
                        gm_set_u32(R(31) + 40, R(0));
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(3) = gm_u32(R(3) + 256);
                        BL(0x8019E60Cu, hle_fn_80275760);
                        R(3) = R(3) & 0x3FFu;
                        BL(0x8019E614u, hle_fn_8019F090);
                        gm_set_u32(R(31) + 44, R(3));
                    }
                    R(0) = 118;
                    gm_set_u32(R(31) + 60, R(0));
                    R(3) = R(31);
                    BL(0x8019E668u, hle_fn_8019E6F0);
                } else {
                    if (CMPS(R(0), 8) == 0) {
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(4) = 15;
                        BL(0x8019E678u, hle_StopSoundRelated);
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(4) = 1866;
                        BL(0x8019E684u, hle_fn_80195420);
                        R(5) = 1866;
                        R(3) = 118;
                        R(0) = 0;
                        gm_set_u32(R(31) + 88, R(5));
                        R(4) = 1866;
                        gm_set_u32(R(31) + 56, R(5));
                        gm_set_u32(R(31) + 60, R(3));
                        gm_set_u32(R(31) + 40, R(0));
                        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
                        R(3) = gm_u32(R(3) + 256);
                        BL(0x8019E6B0u, hle_fn_80275760);
                        R(3) = R(3) & 0x3FFu;
                        BL(0x8019E6B8u, hle_fn_8019F090);
                        gm_set_u32(R(31) + 44, R(3));
                    }
                }
            }
        }
    }
    R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    BL(0x8019E6C4u, hle_fn_8019C9C0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
        BL(0x8019E6D4u, hle_fn_8019D1C0);
    }
}

/* 0x8019E6F0: calls fn_80196BD0, fn_8027FC50, StrmSound_SetTrackVolume, fn_8027FD50; a 32-byte
 * frame */
static void snd_9e6f0(GM_CTX) {
    I2_FN(0x8019E6F0u);
    NV_R(30, 5);
    NV_R(29, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    BL(0x8019E718u, hle_fn_80196BD0);
    if (CMPU(R(3), 0x5u) < 0) {
        NV_R(30, 0);
    }
    R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = R(1) + 12;
    R(4) = R(4) + 2320;
    BL(0x8019E734u, hle_fn_8027FC50);
    R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = R(1) + 8;
    R(4) = R(4) + 2312;
    BL(0x8019E744u, hle_fn_8027FC50);
    R(0) = gm_u32(R(1) + 8);
    NV_R(31, R(1) + 12);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, R(1) + 8);
    }
    R(3) = gm_u32(R(31) + 0);
    R(4) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = gm_u8(R(4) + 32);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, F_1_DED8);
        R(5) = R(30);
        BL(0x8019E778u, hle_StrmSound_SetTrackVolume);
    }
    R(4) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    R(3) = gm_u32(R(31) + 0);
    R(0) = gm_u8(R(4) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = ~(R(0) | R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, F_0_DEDC);
        R(5) = R(30);
        BL(0x8019E79Cu, hle_StrmSound_SetTrackVolume);
    }
    R(4) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    R(3) = R(1) + 8;
    R(0) = gm_u8(R(4) + 32);
    gm_set_u8(R(29) + 72, R(0));
    BL(0x8019E7B0u, hle_fn_8027FD50);
    R(3) = R(1) + 12;
    BL(0x8019E7B8u, hle_fn_8027FD50);
}

/* 0x8019E7E0: a leaf */
static void snd_9e7e0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    gm_set_u32(R(3) + 96, R(6));
    gm_set_u8(R(3) + 100, R(4));
    gm_set_u32(R(3) + 104, R(5));
    if (!CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u32(R(3) + 96, R(0));
    }
}

/* 0x8019E800: calls fn_8027FC50, StrmSound_SetTrackVolume, fn_8027FD50; a 32-byte frame */
static void snd_9e800(GM_CTX) {
    I2_FN(0x8019E800u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 96);
    if (CMPS(R(4), 0) >= 0) {
        { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 96, R(0));
        if (CR_BIT(ctx, 0)) {
            R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(3) = R(1) + 12;
            R(4) = R(4) + 2320;
            BL(0x8019E840u, hle_fn_8027FC50);
            R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
            R(3) = R(1) + 8;
            R(4) = R(4) + 2312;
            BL(0x8019E850u, hle_fn_8027FC50);
            R(0) = gm_u32(R(1) + 8);
            NV_R(31, R(1) + 12);
            if (CMPS(R(0), 0) != 0) {
                NV_R(31, R(1) + 8);
            }
            R(3) = gm_u32(R(31) + 0);
            R(5) = gm_u32(R(30) + 104);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = gm_u8(R(30) + 100);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, F_1_DED8);
                BL(0x8019E880u, hle_StrmSound_SetTrackVolume);
            }
            R(3) = gm_u32(R(31) + 0);
            R(0) = gm_u8(R(30) + 100);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(5) = gm_u32(R(30) + 104);
            R(4) = ~(R(0) | R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, F_0_DEDC);
                BL(0x8019E8A0u, hle_StrmSound_SetTrackVolume);
            }
            R(3) = gm_u8(R(30) + 100);
            R(0) = -1;
            gm_set_u8(R(30) + 72, R(3));
            R(3) = R(1) + 8;
            gm_set_u32(R(30) + 96, R(0));
            BL(0x8019E8B8u, hle_fn_8027FD50);
            R(3) = R(1) + 12;
            BL(0x8019E8C0u, hle_fn_8027FD50);
        }
    }
}

/* 0x8019E8E0: calls fn_80195510, fn_8019E080; a 16-byte frame */
static void snd_9e8e0(GM_CTX) {
    I2_FN(0x8019E8E0u);
    LFS(1, F_0_DEDC);
    R(4) = 175;
    R(5) = 5;
    LFS(2, F_1_DED8);
    R(6) = 20;
    NV_R(31, R(3));
    R(7) = 1;
    R(8) = 0;
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    BL(0x8019E918u, hle_fn_80195510);
    R(5) = gm_u32(R(31) + 16);
    R(3) = R(31);
    R(4) = 17;
    BL(0x8019E928u, hle_fn_8019E080);
}

/* 0x8019E940: calls fn_8019E9A0, fn_801962D0, fn_8019E7E0; a 16-byte frame */
static void snd_9e940(GM_CTX) {
    I2_FN(0x8019E940u);
    R(4) = 0;
    NV_R(31, R(3));
    LFS(1, R(3) + 64);
    BL(0x8019E960u, hle_fn_8019E9A0);
    R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    LFS(1, R(31) + 68);
    BL(0x8019E96Cu, hle_fn_801962D0);
    R(4) = gm_u8(R(31) + 72);
    R(3) = R(31);
    R(5) = 0;
    R(6) = 0;
    BL(0x8019E980u, hle_fn_8019E7E0);
}

/* 0x8019E9A0: calls fn_80196110, fn_80196090, fn_801960D0; a 32-byte frame */
static void snd_9e9a0(GM_CTX) {
    I2_FN(0x8019E9A0u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(0) = gm_u32(R(5) + 2312);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(5);
        BL(0x8019E9E8u, hle_fn_80196090);
        ctx->f[1].u = ctx->f[31].u;
        R(3) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
        R(4) = R(31);
        BL(0x8019E9F8u, hle_fn_801960D0);
    } else {
        R(3) = R(5);
        BL(0x8019E9DCu, hle_fn_80196110);
    }
    STFS(R(30) + 64, 31);
}

/* 0x8019EA20: calls fn_8027FC50, hle_fn_8027D3A0, hle_fn_8027D440, fn_8027FD50; a 48-byte frame */
static void snd_9ea20(GM_CTX) {
    I2_FN(0x8019EA20u);
    NV_R(31, R(3));
    R(3) = R(1) + 12;
    R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(4) = R(4) + 2320;
    BL(0x8019EA48u, hle_fn_8027FC50);
    R(4) = gm_u32(SND_AUDIO_MGR_S_INSTANCE);
    R(3) = R(1) + 8;
    R(4) = R(4) + 2312;
    BL(0x8019EA58u, hle_fn_8027FC50);
    R(0) = gm_u32(R(1) + 8);
    NV_R(30, R(1) + 12);
    if (CMPS(R(0), 0) != 0) {
        NV_R(30, R(1) + 8);
    }
    R(3) = gm_u32(R(30) + 0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(3) + 272;
        R(4) = R(1) + 16;
        BL(0x8019EA84u, hle_fn_8027D3A0);
    }
    R(3) = gm_u32(R(30) + 0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(3) + 272;
        BL(0x8019EAA0u, hle_fn_8027D440);
    } else {
        R(3) = -1;
    }
    R(4) = gm_u32(R(1) + 8);
    R(8) = R(3);
    R(0) = gm_u32(R(31) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(9) = gm_u32(R(31) + 36);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 40);
        R(9) = gm_u32(R(31) + 44);
    }
    R(5) = gm_u32(R(31) + 76);
    R(4) = gm_u32(R(31) + 80);
    cr_cmp_u(ctx, 0, R(5), R(0));
    R(10) = R(4) + R(9);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 1;
        gm_set_u8(R(31) + 92, R(4));
        R(4) = R(5) ^R(3);
        R(6) = gm_u32(R(1) + 28);
        R(4) = cntlzw(R(4));
        { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(5) << s_; }
        cr_cmp_u(ctx, 0, R(10), R(6));
        R(11) = rotl32(R(4), 1) & 0x1u;
        if (!CR_BIT(ctx, 1)) {
            R(4) = R(6) - R(9);
            if (CMPU(R(10), R(4)) > 0) {
                if (CMPS(R(11), 0) == 0) {
                    R(8) = R(3);
                } else {
                    R(4) = gm_u32(R(1) + 24);
                    R(4) = R(3) - R(4);
                    R(8) = R(6) + R(4);
                }
            }
        } else {
            R(7) = gm_u32(R(1) + 24);
            R(4) = R(0);
            for (;;) {
                if (CMPU(R(4), R(7)) < 0) {
                    GM_LOOP();
                    R(10) = R(4) + R(9);
                    if (CMPU(R(10), R(7)) > 0) {
                        break;
                    } else {
                        R(4) = R(10);
                    }
                } else {
                    break;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
            R(10) = R(4) + R(9);
            if (!CR_BIT(ctx, 2)) {
                R(6) = R(6) - R(5);
                { uint64_t t_ = (uint64_t)(uint32_t)(~R(7)) + (uint32_t)(R(6)) + 1; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                { uint64_t t_ = (uint64_t)(uint32_t)(~R(4)) + (uint32_t)(R(4)) + ctx->xer_ca; R(5) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                R(4) = R(7) - R(6);
                R(4) = R(4) &R(5);
                gm_set_u32(R(31) + 76, R(4));
            }
        }
        R(5) = gm_u32(R(31) + 76);
        NV_R(30, 0);
        if (CMPU(R(5), R(10)) < 0) {
            if (CMPU(R(10), R(8)) <= 0) {
                NV_R(30, 1);
            }
        }
        do {
            if (CMPS(R(30), 0) == 0) {
                R(6) = gm_u32(R(1) + 28);
                R(4) = R(6) + R(9);
                if (CMPU(R(5), R(4)) <= 0) {
                    R(4) = gm_u32(R(31) + 80);
                    if (CMPU(R(5), R(4)) >= 0) {
                        if (CMPU(R(5), R(10)) <= 0) {
                            break;
                        }
                    }
                    for (;;) {
                        if (CMPU(R(0), R(5)) < 0) {
                            GM_LOOP();
                            R(0) = R(0) + R(9);
                            if (CMPU(R(0), R(5)) > 0) {
                                break;
                            } else {
                                if (CMPU(R(0), R(6)) > 0) {
                                    break;
                                }
                            }
                        } else {
                            break;
                        }
                    }
                    if (CMPU(R(0), R(6)) > 0) {
                        R(4) = gm_u32(R(1) + 24);
                        R(0) = R(0) - R(6);
                        R(0) = R(4) + R(0);
                    }
                    gm_set_u32(R(31) + 80, R(0));
                } else {
                    gm_set_u32(R(31) + 76, R(3));
                }
            }
        } while (0);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        gm_set_u32(R(31) + 76, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(11), 0) != 0) {
                R(10) = gm_u32(R(1) + 24);
            }
            gm_set_u32(R(31) + 80, R(10));
        }
        R(3) = R(1) + 8;
        BL(0x8019EC6Cu, hle_fn_8027FD50);
        R(3) = R(1) + 12;
        BL(0x8019EC74u, hle_fn_8027FD50);
        R(3) = R(30);
    } else {
        R(0) = gm_u8(R(31) + 92);
        gm_set_u32(R(31) + 80, R(5));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u32(R(31) + 76, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(1) + 8;
            BL(0x8019EB10u, hle_fn_8027FD50);
            R(3) = R(1) + 12;
            BL(0x8019EB18u, hle_fn_8027FD50);
            R(3) = 0;
        } else {
            R(0) = 0;
            gm_set_u8(R(31) + 92, R(0));
            R(3) = R(1) + 8;
            BL(0x8019EAF8u, hle_fn_8027FD50);
            R(3) = R(1) + 12;
            BL(0x8019EB00u, hle_fn_8027FD50);
            R(3) = 1;
        }
    }
}

/* 0x8019EC90: a leaf */
static void snd_9ec90(GM_CTX) {

}

/* 0x8019ECA0: calls __dl__FPv; a 16-byte frame */
static void snd_9eca0(GM_CTX) {
    I2_FN(0x8019ECA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8019ECC8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8019ECE0: calls fn_8019EDB0, fn_8019EF90; a 32-byte frame */
static void snd_Snd2DCalc_fn_8019ee20(GM_CTX) {
    I2_FN(0x8019ECE0u);
    NV_R(31, ~(R(6) | R(6)));
    R(0) = R(31) & 0x9u;
    CR0(ctx, R(0));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(6) = R(30);
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        BL(0x8019ED24u, hle_fn_8019EDB0);
        R(0) = R(31) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(1) + 12);
            STFS(R(29) + 0, 0);
        }
        R(0) = R(31) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(1) + 8);
            gm_set_u32(R(29) + 4, R(0));
        }
    }
    do {
        R(3) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
        R(0) = gm_u32(R(3) + 20);
        if (CMPS(R(0), 3) != 0) {
            if (CMPS(R(0), 2) != 0) {
                break;
            } else {
                R(0) = gm_u32(R(3) + 16);
                if (CMPS(R(0), 3) != 0) {
                    break;
                }
            }
        }
        LFS(1, F_0_42);
        LFS(0, R(29) + 0);
        FS(0, F(1) * F(0));
        STFS(R(29) + 0, 0);
    } while (0);
    R(0) = R(31) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(5) = R(30);
        R(4) = R(29) + 12;
        BL(0x8019ED90u, hle_fn_8019EF90);
    }
}

/* 0x8019EDB0: calls fn_8019F010; a 80-byte frame */
static void snd_9edb0(GM_CTX) {
    I2_FN(0x8019EDB0u);
    LFS(0, R(6) + 0);
    LFS(1, R(6) + 4);
    ctx->f[31].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[30].u = ctx->f[1].u & ~0x8000000000000000ull;
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(6) = gm_u32(SND_SCENE_MGR_S_INSTANCE);
    R(0) = gm_u32(R(6) + 20);
    if (CMPS(R(0), 8) >= 0) {
        if (CMPS(R(0), 16) <= 0) {
            if (CMPS(R(0), 13) > 0) {
                LFS(0, F_0_DEE8);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, F_1_5_DEEC);
                    FS(30, F(0) * F(30));
                }
            } else {
                LFS(0, F_0_DEE8);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(0, F_1_2_DEE4);
                    FS(30, F(0) * F(30));
                }
            }
        }
    }
    LFS(0, F_0_8_DEF0);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, F_1_DEF4);
        cr_fcmp(ctx, 0, F(30), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(4) + 0, 0);
            R(0) = 0;
            gm_set_u32(R(5) + 0, R(0));
            return;
        }
    }
    cr_fcmp(ctx, 0, F(31), F(30));
    if (!CR_BIT(ctx, 0)) {
        ctx->f[1].u = ctx->f[31].u;
    } else {
        ctx->f[1].u = ctx->f[30].u;
    }
    LFS(4, F_1_DEF4);
    cr_fcmp(ctx, 0, F(1), F(4));
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(0), 17) < 0) {
            ctx->f[2].u = ctx->f[4].u;
            LFS(3, F_2_3);
            LFS(4, F_0_8_DEF0);
            LFS(5, F_0_DEE8);
            BL(0x8019EEC8u, hle_fn_8019F010);
        } else {
            ctx->f[2].u = ctx->f[4].u;
            LFS(3, F_2_3);
            LFS(4, F_0_7_DEFC);
            LFS(5, F_0_DEE8);
            BL(0x8019EEB0u, hle_fn_8019F010);
        }
    } else {
        LFS(2, F_0_8_DEF0);
        ctx->f[3].u = ctx->f[4].u;
        ctx->f[5].u = ctx->f[2].u;
        BL(0x8019EE90u, hle_fn_8019F010);
    }
    LFS(2, F_1_DEF4);
    cr_fcmp(ctx, 0, F(1), F(2));
    if (!CR_BIT(ctx, 1)) {
        LFS(2, F_0_DEE8);
        cr_fcmp(ctx, 0, F(1), F(2));
        if (!CR_BIT(ctx, 0)) {
            ctx->f[2].u = ctx->f[1].u;
        }
    }
    LFS(0, F_1_DEF4);
    STFS(R(30) + 0, 2);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(30), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u32(R(31) + 0, R(0));
            return;
        }
    }
    LFS(1, F_1_DEF4);
    LFS(0, F_32_DF00);
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 8); st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(R(1) + 12);
    if (CMPS(R(0), 32) <= 0) {
        { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 20);
        if (CMPS(R(0), 0) >= 0) {
            { uint32_t ea_ = (R(1) + 24); st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(R(1) + 28);
        } else {
            R(0) = 0;
        }
    } else {
        R(0) = 32;
    }
    R(0) = (uint32_t)-(int32_t)R(0);
    gm_set_u32(R(31) + 0, R(0));
}

/* 0x8019EF90: calls fn_80260860, fn_802610B0; a 16-byte frame */
static void snd_9ef90(GM_CTX) {
    I2_FN(0x8019EF90u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    BL(0x8019EFB0u, hle_fn_80260860);
    BL(0x8019EFB4u, hle_fn_802610B0);
    if (CMPU(R(3), 0x2u) > 0) {
        LFS(0, F_0_DEE8);
        STFS(R(30) + 0, 0);
    } else {
        LFS(1, R(31) + 0);
        LFS(0, F_1_DEF4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(0, F_M1);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                ctx->f[0].u = ctx->f[1].u;
            }
        }
        STFS(R(30) + 0, 0);
    }
}

/* 0x8019F010: a leaf */
static void snd_9f010(GM_CTX) {
    cr_fcmp(ctx, 0, F(2), F(3));
    if (!CR_BIT(ctx, 2)) {
        FS(6, F(4) - F(5));
        FS(5, F(2) * F(5));
        FS(0, F(3) * F(4));
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(6));
        FS(0, F(5) - F(0));
        FS(1, F(1) / F(2));
        FS(0, F(0) / F(2));
        FS(1, F(1) + F(0));
    } else {
        FS(1, F(4) + F(5));
        LFS(0, F_0_5_DF08);
        FS(1, F(1) * F(0));
    }
}

/* 0x8019F050: a leaf */
static void snd_9f050(GM_CTX) {
    cr_fcmp(ctx, 0, F(2), F(3));
    if (!CR_BIT(ctx, 2)) {
        FS(6, F(4) - F(5));
        FS(5, F(2) * F(5));
        FS(0, F(3) * F(4));
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(6));
        FS(0, F(5) - F(0));
        FS(1, F(1) / F(2));
        FS(0, F(0) / F(2));
        FS(1, F(1) + F(0));
    } else {
        FS(1, F(4) + F(5));
        LFS(0, F_0_5_DF08);
        FS(1, F(1) * F(0));
    }
}

/* 0x8019F090: a leaf */
static void snd_9f090(GM_CTX) {
    if (CMPS(R(3), 0) == 0) {
        R(3) = -1;
    } else {
        R(4) = 0x1D0000u;
        R(0) = R(4) + 19456;
        R(3) = divw((int32_t)R(0), (int32_t)R(3));
    }
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void snd_selftest(GM_CTX);
GM_HLE_INT (fn_80194950, A(0), 4, 0x8042A488u, 4, 0x8042A48Cu, 4) { snd_94950(GM_PASS); }
GM_HLE_INT (fn_801949A0, A(0), 4, 0x8042A488u, 4, 0x8042A48Cu, 4) { snd_949a0(GM_PASS); }
GM_HLE_INT (fn_801949B0, A(0), 2413) { snd_949b0(GM_PASS); }
GM_HLE_INT (fn_80194AB0, A(0), 252) { snd_94ab0(GM_PASS); }
GM_HLE_INT (fn_80194B90, A(0), 2384) { snd_94b90(GM_PASS); }
GM_HLE_INT (fn_80194C50, A(0), 2365) { snd_94c50(GM_PASS); }
GM_HLE_INT (fn_80194D40, A(0), 4) { snd_94d40(GM_PASS); }
GM_HLE_INT (fn_80194DA0, A(0), 4) { snd_94da0(GM_PASS); }
GM_HLE_INT (fn_80194DF0, A(0), 4) { snd_94df0(GM_PASS); }
GM_HLE_INT (fn_80194E30, A(0), 4) { snd_94e30(GM_PASS); }
GM_HLE_INT (fn_80194E70, A(0), 4) { snd_94e70(GM_PASS); }
GM_HLE_INT (fn_80194EB0, A(0), 4) { snd_94eb0(GM_PASS); }
GM_HLE_INT (fn_80194F20, A(0), 4) { snd_94f20(GM_PASS); }
GM_HLE_INT (fn_80194F60, A(0), 4) { snd_94f60(GM_PASS); }
GM_HLE_INT (fn_80194FA0, A(0), 4) { snd_94fa0(GM_PASS); }
GM_HLE_INT (fn_80195010, A(0), 4) { snd_95010(GM_PASS); }
GM_HLE_INT (PlaySoundWithFunctionB4, A(0), 4) { snd_PlaySoundWithFunctionB4(GM_PASS); }
GM_HLE_INT (fn_80195110, A(0), 4) { snd_95110(GM_PASS); }
GM_HLE_INT (fn_80195190, A(0), 4) { snd_95190(GM_PASS); }
GM_HLE_INT (fn_80195210, A(0), 4) { snd_95210(GM_PASS); }
GM_HLE_INT (fn_80195250, A(0), 4) { snd_95250(GM_PASS); }
GM_HLE_INT (fn_80195290, A(0), 4) { snd_95290(GM_PASS); }
GM_HLE_INT (fn_80195300, A(0), 4) { snd_95300(GM_PASS); }
GM_HLE_INT (fn_80195370, A(0), 4) { snd_95370(GM_PASS); }
GM_HLE_INT (fn_80195390, A(0), 4) { snd_95390(GM_PASS); }
GM_HLE_INT (fn_801953A0, A(0), 4) { snd_953a0(GM_PASS); }
GM_HLE_INT (fn_801953B0, A(0), 2290) { snd_953b0(GM_PASS); }
GM_HLE_INT (fn_80195420, A(0), 2292) { snd_95420(GM_PASS); }
GM_HLE_INT (fn_80195490, A(0), 2293) { snd_95490(GM_PASS); }
GM_HLE_INT (StopSoundBasic, A(0), 4) { snd_StopSoundBasic(GM_PASS); }
GM_HLE_INT (fn_80195510, A(0), 4) { snd_95510(GM_PASS); }
GM_HLE_INT (fn_801955F0, A(0), 2349) { snd_955f0(GM_PASS); }
GM_HLE_INT (fn_80195760, A(0), 4) { snd_95760(GM_PASS); }
GM_HLE_INT (fn_801957C0, A(0), 4) { snd_957c0(GM_PASS); }
GM_HLE_INT (fn_80195820, A(0), 4) { snd_95820(GM_PASS); }
GM_HLE_INT (fn_80195890, A(0), 2371) { snd_95890(GM_PASS); }
GM_HLE_INT (fn_80195900, A(0), 2369) { snd_95900(GM_PASS); }
GM_HLE_INT (fn_80195960, A(0), 2293) { snd_95960(GM_PASS); }
GM_HLE_INT (fn_80195990, A(0), 2293) { snd_95990(GM_PASS); }
GM_HLE_INT (fn_80195A20, A(0), 2364) { snd_95a20(GM_PASS); }
GM_HLE_INT (fn_80195BF0, A(0), 2290) { snd_95bf0(GM_PASS); }
GM_HLE_INT (fn_80195C50, A(0), 2292) { snd_95c50(GM_PASS); }
GM_HLE_INT (fn_80195CB0, A(0), 2349) { snd_95cb0(GM_PASS); }
GM_HLE_INT (fn_80195D30, A(0), 2371) { snd_95d30(GM_PASS); }
GM_HLE_INT (fn_80195D90, A(0), 2371) { snd_95d90(GM_PASS); }
GM_HLE_INT (fn_80195E20, A(0), 2369) { snd_95e20(GM_PASS); }
GM_HLE_INT (fn_80195E80, A(0), 2371) { snd_95e80(GM_PASS); }
GM_HLE_INT (StopSoundRelated, A(0), 2293) { snd_StopSoundRelated(GM_PASS); }
GM_HLE_INT (fn_80195F90, A(0), 4) { snd_95f90(GM_PASS); }
GM_HLE_INT (fn_80195FB0, A(0), 4) { snd_95fb0(GM_PASS); }
GM_HLE_INT (fn_80196010, A(0), 4) { snd_96010(GM_PASS); }
GM_HLE_INT (fn_80196050, A(0), 4) { snd_96050(GM_PASS); }
GM_HLE_INT (fn_80196090, A(0), 4) { snd_96090(GM_PASS); }
GM_HLE_INT (fn_801960D0, A(0), 4) { snd_960d0(GM_PASS); }
GM_HLE_INT (fn_80196110, A(0), 4) { snd_96110(GM_PASS); }
GM_HLE_INT (fn_80196150, A(0), 4) { snd_96150(GM_PASS); }
GM_HLE_INT (setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2, A(0), 4) { snd_SndAudioMgr_setSoundPosition(GM_PASS); }
GM_HLE_INT (fn_801962D0, A(0), 4) { snd_962d0(GM_PASS); }
GM_HLE_INT (fn_80196350, A(0), 4) { snd_96350(GM_PASS); }
GM_HLE_INT (fn_801963B0, A(0), 4) { snd_963b0(GM_PASS); }
GM_HLE_INT (fn_80196410, A(0), 4) { snd_96410(GM_PASS); }
GM_HLE_INT (fn_80196470, A(0), 2413) { snd_96470(GM_PASS); }
GM_HLE_INT (fn_801964F0, A(0), 4) { snd_964f0(GM_PASS); }
GM_HLE_INT (fn_80196550, A(0), 2404) { snd_96550(GM_PASS); }
GM_HLE_INT (fn_80196580, A(0), 2388) { snd_96580(GM_PASS); }
GM_HLE_INT (fn_801965B0, A(0), 2397) { snd_965b0(GM_PASS); }
GM_HLE_INT (fn_801965D0, A(0), 4) { snd_965d0(GM_PASS); }
GM_HLE_INT (CheckIfPlayingSound, A(0), 4) { snd_CheckIfPlayingSound(GM_PASS); }
GM_HLE_INT (get3DCtrlFlag__11SndAudioMgrFUl, A(0), 4) { snd_SndAudioMgr_get3DCtrlFlag(GM_PASS); }
GM_HLE_INT (fn_80196690, A(0), 4) { snd_selftest(GM_PASS); snd_96690(GM_PASS); }
GM_HLE_INT (fn_801967A0, A(0), 4) { snd_967a0(GM_PASS); }
GM_HLE_INT (fn_80196820, A(0), 4) { snd_96820(GM_PASS); }
GM_HLE_INT (fn_80196830, A(0), 4) { snd_96830(GM_PASS); }
GM_HLE_INT (fn_801969B0, A(0), 4) { snd_969b0(GM_PASS); }
GM_HLE_INT (fn_80196AF0, A(0), 2370) { snd_96af0(GM_PASS); }
GM_HLE_INT (fn_80196B30, A(0), 4) { snd_96b30(GM_PASS); }
GM_HLE_INT (fn_80196B90, A(0), 2380) { snd_96b90(GM_PASS); }
GM_HLE_INT (fn_80196BD0, A(0), 2380) { snd_96bd0(GM_PASS); }
GM_HLE_INT (fn_80196E90, A(0), 2405) { snd_96e90(GM_PASS); }
GM_HLE_INT (fn_80196EA0, A(0), 4) { snd_96ea0(GM_PASS); }
GM_HLE_INT (fn_80196EB0, A(0), 4) { snd_96eb0(GM_PASS); }
GM_HLE_INT (fn_80196F30, A(0), 4) { snd_96f30(GM_PASS); }
GM_HLE_INT (fn_80196F40, A(0), 4) { snd_96f40(GM_PASS); }
GM_HLE_INT (fn_80196FD0, A(0), 4) { snd_96fd0(GM_PASS); }
GM_HLE_INT (fn_80197060, A(0), 4) { snd_97060(GM_PASS); }
GM_HLE_INT (fn_80197140, A(0), 4) { snd_97140(GM_PASS); }
GM_HLE_INT (fn_801971A0, A(0), 4) { snd_971a0(GM_PASS); }
GM_HLE_INT (fn_801971B0, A(0), 4) { snd_971b0(GM_PASS); }
GM_HLE_INT (fn_801971C0, A(0), 4) { snd_971c0(GM_PASS); }
GM_HLE_INT (fn_801971D0, A(0), 4) { snd_971d0(GM_PASS); }
GM_HLE_INT (fn_801971E0, A(0), 4) { snd_971e0(GM_PASS); }
GM_HLE_INT (fn_801971F0, A(0), 4) { snd_971f0(GM_PASS); }
GM_HLE_INT (fn_80197200, A(0), 4) { snd_97200(GM_PASS); }
GM_HLE_INT (fn_80197210, A(0), 4) { snd_97210(GM_PASS); }
GM_HLE_INT (fn_80197220, A(0), 4) { snd_97220(GM_PASS); }
GM_HLE_INT (fn_80197230, A(0), 4) { snd_97230(GM_PASS); }
GM_HLE_INT (fn_80197240, A(0), 4) { snd_97240(GM_PASS); }
GM_HLE_INT (fn_80197250, A(0), 4) { snd_97250(GM_PASS); }
GM_HLE_INT (fn_80197260, A(0), 4) { snd_97260(GM_PASS); }
GM_HLE_INT (fn_80197270, A(0), 4) { snd_97270(GM_PASS); }
GM_HLE_INT (fn_80197280, A(0), 4) { snd_97280(GM_PASS); }
GM_HLE_INT (fn_80197290, A(0), 4) { snd_97290(GM_PASS); }
GM_HLE_INT (fn_801972A0, A(0), 4) { snd_972a0(GM_PASS); }
GM_HLE_INT (fn_801972B0, A(0), 4) { snd_972b0(GM_PASS); }
GM_HLE_INT (fn_801972C0, A(0), 4) { snd_972c0(GM_PASS); }
GM_HLE_INT (fn_801972D0, A(0), 4) { snd_972d0(GM_PASS); }
GM_HLE_INT (fn_801972E0, A(0), 4) { snd_972e0(GM_PASS); }
GM_HLE_INT (fn_801972F0, A(0), 4) { snd_972f0(GM_PASS); }
GM_HLE_INT (__ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer, A(0), 100) { snd_NMSndObjectBase___ct(GM_PASS); }
GM_HLE_INT (__dt__15NMSndObjectBaseFv, A(0), 4) { snd_NMSndObjectBase___dt(GM_PASS); }
GM_HLE_INT (sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl, A(0), 4) { snd_NMSndObjectBase_sendRemote(GM_PASS); }
GM_HLE_INT (fn_801974A0, A(0), 4) { snd_974a0(GM_PASS); }
GM_HLE_INT (vf1C__15NMSndObjectBaseFUli, A(0), 4) { snd_NMSndObjectBase_vf1C(GM_PASS); }
GM_HLE_INT (startSound__11SndObjctEmyFUlUl, A(0), 4) { snd_SndObjctEmy_startSound(GM_PASS); }
GM_HLE_INT (holdSound__11SndObjctEmyFUlUl, A(0), 4) { snd_SndObjctEmy_holdSound(GM_PASS); }
GM_HLE_INT (startSound__11SndObjctEmyFUlsUl, A(0), 4) { snd_SndObjctEmy_startSound_2(GM_PASS); }
GM_HLE_INT (holdSound__11SndObjctEmyFUlsUl, A(0), 4) { snd_SndObjctEmy_holdSound_2(GM_PASS); }
GM_HLE_INT (startSound__11SndObjctEmyFUlRCQ34nw4r4math4VEC2Ul, A(0), 4) { snd_SndObjctEmy_startSound_3(GM_PASS); }
GM_HLE_INT (holdSound__11SndObjctEmyFUlRCQ34nw4r4math4VEC2Ul, A(0), 4) { snd_SndObjctEmy_holdSound_3(GM_PASS); }
GM_HLE_INT (fn_80197E30, A(0), 4, 0x8042A490u, 4, 0x8042A494u, 4) { snd_97e30(GM_PASS); }
GM_HLE_INT (startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul, A(0), 4) { snd_SndObjctCmnEmy_startSound(GM_PASS); }
GM_HLE_INT (fn_80198290, A(0), 4) { snd_98290(GM_PASS); }
GM_HLE_INT (fn_80198660, A(0), 4) { snd_98660(GM_PASS); }
GM_HLE_INT (fn_80198870, A(0), 4) { snd_98870(GM_PASS); }
GM_HLE_INT (fn_80198AE0, A(0), 4, 0x8042A490u, 4, 0x8042A494u, 4) { snd_98ae0(GM_PASS); }
GM_HLE_INT (fn_80198BB0, A(0), 4) { snd_98bb0(GM_PASS); }
GM_HLE_INT (startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, A(0), 4) { snd_SndObjctCmnMap_startSound(GM_PASS); }
GM_HLE_INT (YetAnotherSoundPlayer, A(0), 4) { snd_YetAnotherSoundPlayer(GM_PASS); }
GM_HLE_INT (fn_80199390, A(0), 4) { snd_99390(GM_PASS); }
GM_HLE_INT (fn_801995A0, A(0), 4) { snd_995a0(GM_PASS); }
GM_HLE_INT (fn_80199810, A(0), 4, 0x8042A498u, 4, 0x8042A49Cu, 4) { snd_99810(GM_PASS); }
GM_HLE_INT (fn_801998E0, A(0), 4) { snd_998e0(GM_PASS); }
GM_HLE_INT (fn_801999F0, A(0), 4) { snd_999f0(GM_PASS); }
GM_HLE_INT (fn_80199B40, A(0), 4) { snd_99b40(GM_PASS); }
GM_HLE_INT (fn_80199CB0, A(0), 4) { snd_99cb0(GM_PASS); }
GM_HLE_INT (fn_80199E60, A(0), 4) { snd_99e60(GM_PASS); }
GM_HLE_INT (fn_80199E90, A(0), 4) { snd_99e90(GM_PASS); }
GM_HLE_INT (startSound__11SndObjctPlyFUlUl, A(0), 4) { snd_SndObjctPly_startSound(GM_PASS); }
GM_HLE_INT (holdSound__11SndObjctPlyFUlUl, A(0), 4) { snd_SndObjctPly_holdSound(GM_PASS); }
GM_HLE_INT (startSound__11SndObjctPlyFUlsUl, A(0), 4) { snd_SndObjctPly_startSound_2(GM_PASS); }
GM_HLE_INT (holdSound__11SndObjctPlyFUlsUl, A(0), 4) { snd_SndObjctPly_holdSound_2(GM_PASS); }
GM_HLE_INT (startSound__11SndObjctPlyFUlRCQ34nw4r4math4VEC2Ul, A(0), 4) { snd_SndObjctPly_startSound_3(GM_PASS); }
GM_HLE_INT (holdSound__11SndObjctPlyFUlRCQ34nw4r4math4VEC2Ul, A(0), 4) { snd_SndObjctPly_holdSound_3(GM_PASS); }
GM_HLE_INT (startFootSound__11SndObjctPlyFUlfUl, A(0), 181) { snd_SndObjctPly_startFootSound(GM_PASS); }
GM_HLE_INT (fn_8019AAB0__11SndObjctPlyFUli, A(0), 4) { snd_SndObjctPly_fn_8019AAB0(GM_PASS); }
GM_HLE_INT (fn_8019ABB0__11SndObjctPlyFUli, A(0), 4) { snd_SndObjctPly_fn_8019ABB0(GM_PASS); }
GM_HLE_INT (fn_8019AB20, A(0), 4) { snd_9ab20(GM_PASS); }
GM_HLE_INT (stopPlyJumpSound__11SndObjctPlyFv, A(0), 4) { snd_SndObjctPly_stopPlyJumpSound(GM_PASS); }
GM_HLE_INT (fn_8019AC40, A(0), 4) { snd_9ac40(GM_PASS); }
GM_HLE_INT (fn_8019AD20, A(0), 4) { snd_9ad20(GM_PASS); }
GM_HLE_INT (fn_8019AE40, A(0), 4) { snd_9ae40(GM_PASS); }
GM_HLE_INT (fn_8019AF80, A(0), 4) { snd_9af80(GM_PASS); }
GM_HLE_INT (fn_8019B100, A(0), 4) { snd_9b100(GM_PASS); }
GM_HLE_INT (fn_8019B180, A(0), 4, 0x8042A4A0u, 4, 0x8042A4A4u, 4) { snd_9b180(GM_PASS); }
GM_HLE_INT (fn_8019B1D0, A(0), 4, 0x8042A4A0u, 4, 0x8042A4A4u, 4) { snd_9b1d0(GM_PASS); }
GM_HLE_INT (fn_8019B1E0, A(0), 4) { snd_9b1e0(GM_PASS); }
GM_HLE_INT (fn_8019B220, A(0), 4) { snd_9b220(GM_PASS); }
GM_HLE_INT (fn_8019B3C0, A(0), 4) { snd_9b3c0(GM_PASS); }
GM_HLE_INT (fn_8019B440, A(0), 4, 0x8042A4A8u, 4, 0x8042A4ACu, 4) { snd_9b440(GM_PASS); }
GM_HLE_INT (fn_8019B490, A(0), 4, 0x8042A4A8u, 4, 0x8042A4ACu, 4) { snd_9b490(GM_PASS); }
GM_HLE_INT (fn_8019B4A0, A(0), 4) { snd_9b4a0(GM_PASS); }
GM_HLE_INT (fn_8019B4F0, A(0), 69) { snd_9b4f0(GM_PASS); }
GM_HLE_INT (fn_8019B560, A(0), 68) { snd_9b560(GM_PASS); }
GM_HLE_INT (fn_8019B660, A(0), 69) { snd_9b660(GM_PASS); }
GM_HLE_INT (fn_8019B880, A(0), 69) { snd_9b880(GM_PASS); }
GM_HLE_INT (fn_8019B9C0, A(0), 4) { snd_9b9c0(GM_PASS); }
GM_HLE_INT (fn_8019B9F0, A(0), 4) { snd_9b9f0(GM_PASS); }
GM_HLE_INT (fn_8019BA00, A(0), 4) { snd_9ba00(GM_PASS); }
GM_HLE_INT (fn_8019BA20, A(0), 44) { snd_9ba20(GM_PASS); }
GM_HLE_INT (fn_8019BAF0, A(0), 4) { snd_9baf0(GM_PASS); }
GM_HLE_INT (fn_8019BBA0, A(0), 59, 0x80429498u, 4) { snd_9bba0(GM_PASS); }
GM_HLE_INT (fn_8019BC20, A(0), 64) { snd_9bc20(GM_PASS); }
GM_HLE_INT (fn_8019BC30, A(0), 64) { snd_9bc30(GM_PASS); }
GM_HLE_INT (fn_8019bd90__11SndSceneMgrFi, A(0), 69) { snd_SndSceneMgr_fn_8019bd90(GM_PASS); }
GM_HLE_INT (fn_8019be60__11SndSceneMgrFi, A(0), 4) { snd_SndSceneMgr_fn_8019be60(GM_PASS); }
GM_HLE_INT (fn_8019BDA0, A(0), 57) { snd_9bda0(GM_PASS); }
GM_HLE_INT (fn_8019BE70, A(0), 31) { snd_9be70(GM_PASS); }
GM_HLE_INT (fn_8019BED0, A(0), 48) { snd_9bed0(GM_PASS); }
GM_HLE_INT (fn_8019C150, A(0), 4) { snd_9c150(GM_PASS); }
GM_HLE_INT (fn_8019C1E0, A(0), 4) { snd_9c1e0(GM_PASS); }
GM_HLE_INT (sub_8019C390, A(0), 4) { snd_sub_8019C390(GM_PASS); }
GM_HLE_INT (fn_8019C330, A(0), 4) { snd_9c330(GM_PASS); }
GM_HLE_INT (moveMissFin__11SndSceneMgrFv, A(0), 68) { snd_SndSceneMgr_moveMissFin(GM_PASS); }
GM_HLE_INT (fn_8019C4D0, A(0), 4) { snd_9c4d0(GM_PASS); }
GM_HLE_INT (fn_8019C4E0, A(0), 4) { snd_9c4e0(GM_PASS); }
GM_HLE_INT (fn_8019C510, A(0), 4) { snd_9c510(GM_PASS); }
GM_HLE_INT (fn_8019C670, A(0), 4) { snd_9c670(GM_PASS); }
GM_HLE_INT (fn_8019C730, A(0), 4) { snd_9c730(GM_PASS); }
GM_HLE_INT (fn_8019C7F0, A(0), 49) { snd_9c7f0(GM_PASS); }
GM_HLE_INT (fn_8019C880, A(0), 49) { snd_9c880(GM_PASS); }
GM_HLE_INT (fn_8019C920, A(0), 63) { snd_9c920(GM_PASS); }
GM_HLE_INT (fn_8019C9C0, A(0), 4) { snd_9c9c0(GM_PASS); }
GM_HLE_INT (fn_8019C9E0, A(0), 4) { snd_9c9e0(GM_PASS); }
GM_HLE_INT (somethingAboutSound__FPv, A(0), 4) { snd_somethingAboutSound__FPv(GM_PASS); }
GM_HLE_INT (fn_8019CA00, A(0), 56) { snd_9ca00(GM_PASS); }
GM_HLE_INT (fn_8019CD30, A(0), 49) { snd_9cd30(GM_PASS); }
GM_HLE_INT (fn_8019CD70, A(0), 49) { snd_9cd70(GM_PASS); }
GM_HLE_INT (fn_8019CE00, A(0), 63) { snd_9ce00(GM_PASS); }
GM_HLE_INT (fn_8019CE70, A(0), 49) { snd_9ce70(GM_PASS); }
GM_HLE_INT (fn_8019CEF0, A(0), 49) { snd_9cef0(GM_PASS); }
GM_HLE_INT (fn_8019CFB0, A(0), 49) { snd_9cfb0(GM_PASS); }
GM_HLE_INT (fn_8019D040, A(0), 49) { snd_9d040(GM_PASS); }
GM_HLE_INT (fn_8019D0F0, A(0), 49) { snd_9d0f0(GM_PASS); }
GM_HLE_INT (fn_8019D140, A(0), 49) { snd_9d140(GM_PASS); }
GM_HLE_INT (fn_8019D1C0, A(0), 4) { snd_9d1c0(GM_PASS); }
GM_HLE_INT (fn_8019D290, A(0), 4) { snd_9d290(GM_PASS); }
GM_HLE_INT (fn_8019D2D0, A(0), 4) { snd_9d2d0(GM_PASS); }
GM_HLE_INT (fn_8019D420, A(0), 4) { snd_9d420(GM_PASS); }
GM_HLE_INT (FUN_8019d5b0__11SndSceneMgrFUc, A(0), 40) { snd_SndSceneMgr_FUN_8019d5b0(GM_PASS); }
GM_HLE_INT (fn_8019D480, A(0), 4) { snd_9d480(GM_PASS); }
GM_HLE_INT (fn_8019DC90, A(0), 4) { snd_9dc90(GM_PASS); }
GM_HLE_INT (fn_8019DD50, A(0), 4) { snd_9dd50(GM_PASS); }
GM_HLE_INT (fn_8019DDD0, A(0), 4, 0x8042A4B0u, 4, 0x8042A4B4u, 4) { snd_9ddd0(GM_PASS); }
GM_HLE_INT (fn_8019DE20, A(0), 4, 0x8042A4B0u, 4, 0x8042A4B4u, 4) { snd_9de20(GM_PASS); }
GM_HLE_INT (fn_8019DE30, A(0), 73) { snd_9de30(GM_PASS); }
GM_HLE_INT (fn_8019DEC0, A(0), 108) { snd_9dec0(GM_PASS); }
GM_HLE_INT (fn_8019DF40, A(0), 4) { snd_9df40(GM_PASS); }
GM_HLE_INT (fn_8019DF50, A(0), 73) { snd_9df50(GM_PASS); }
GM_HLE_INT (fn_8019DF80, A(0), 4) { snd_9df80(GM_PASS); }
GM_HLE_INT (fn_8019DFB0, A(0), 4) { snd_9dfb0(GM_PASS); }
GM_HLE_INT (fn_8019DFE0, A(0), 4) { snd_9dfe0(GM_PASS); }
GM_HLE_INT (fn_8019E030, A(0), 4) { snd_9e030(GM_PASS); }
GM_HLE_INT (fn_8019E080, A(0), 4) { snd_9e080(GM_PASS); }
GM_HLE_INT (fn_8019E2E0, A(0), 92) { snd_9e2e0(GM_PASS); }
GM_HLE_INT (fn_8019E4C0, A(0), 92) { snd_9e4c0(GM_PASS); }
GM_HLE_INT (fn_8019E6F0, A(0), 73) { snd_9e6f0(GM_PASS); }
GM_HLE_INT (fn_8019E7E0, A(0), 108) { snd_9e7e0(GM_PASS); }
GM_HLE_INT (fn_8019E800, A(0), 100) { snd_9e800(GM_PASS); }
GM_HLE_INT (fn_8019E8E0, A(0), 4) { snd_9e8e0(GM_PASS); }
GM_HLE_INT (fn_8019E940, A(0), 4) { snd_9e940(GM_PASS); }
GM_HLE_INT (fn_8019E9A0, A(0), 68) { snd_9e9a0(GM_PASS); }
GM_HLE_INT (fn_8019EA20, A(0), 93) { snd_9ea20(GM_PASS); }
GM_HLE_INT (fn_8019EC90, A(0), 4) { snd_9ec90(GM_PASS); }
GM_HLE_INT (fn_8019ECA0, A(0), 4) { snd_9eca0(GM_PASS); }
GM_HLE_INT (fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul, A(0), 4) { snd_Snd2DCalc_fn_8019ee20(GM_PASS); }
GM_HLE_INT (fn_8019EDB0, A(0), 4) { snd_9edb0(GM_PASS); }
GM_HLE_INT (fn_8019EF90, A(0), 4) { snd_9ef90(GM_PASS); }
GM_HLE_INT (fn_8019F010, A(0), 4) { snd_9f010(GM_PASS); }
GM_HLE_INT (fn_8019F050, A(0), 4) { snd_9f050(GM_PASS); }
GM_HLE_INT (fn_8019F090, A(0), 4) { snd_9f090(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=dolsnd)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses stored, no
   float arguments) over a scratch object whose words are small numbers or pointers into the scratch
   (the low 128 KB, where a small number used as a pointer lands, compared and put back too); run once,
   from fn_80196690. */
#define SND_SCRATCH          0x80380000u
#define SND_SCRATCH_LEN      0x2000
#define SND_S_PTR            (SND_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define SND_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define SND_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define SND_LOWMEM_LEN       0x20000
static const gm_test_t snd_tests[] = {
    GM_TEST(fn_80195960, 0, ""), GM_TEST(fn_801965B0, 0, "!i"), GM_TEST(fn_801965D0, 0, "i"),
    GM_TEST(fn_80196820, 0, ""), GM_TEST(fn_80196AF0, 0, ""), GM_TEST(fn_80196B90, 0, "i"),
    GM_TEST(fn_80196E90, 0, "!ii"), GM_TEST(fn_80196EA0, 0, "!"), GM_TEST(fn_80199E60, 0, ""),
    GM_TEST(fn_8019B9F0, 0, "!"), GM_TEST(fn_8019BA00, 0, "!ii"), GM_TEST(fn_8019C4D0, 0, "!"),
    GM_TEST(fn_8019C9C0, 0, ""), GM_TEST(FUN_8019d5b0__11SndSceneMgrFUc, 0, "!ii"),
    GM_TEST(fn_8019DEC0, 0, "!i"), GM_TEST(fn_8019DF50, 0, "!i"), GM_TEST(fn_8019DF80, 0, "!ii"),
    GM_TEST(fn_8019DFB0, 0, "!ii"), GM_TEST(fn_8019DFE0, 0, "i"), GM_TEST(fn_8019E030, 0, "i"),
    GM_TEST(fn_8019E7E0, 0, "!iiii"), GM_TEST(fn_8019EC90, 0, "!"), GM_TEST(fn_8019F090, 0, "!i"),
};
static void snd_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < SND_SCRATCH_LEN; a += 4)
        gm_set_u32(SND_SCRATCH + a, gm_rand() % 2 ? SND_SCRATCH + (gm_rand() % SND_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t snd_arg(char k) {
    if (k == 'P') return SND_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void snd_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("dolsnd")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { SND_S_PTR, SND_SCRATCH_LEN - 0x1000, SND_SCRATCH, 0x1000, SND_LOWMEM, SND_LOWMEM_LEN };
    const gm_selftest_t t = { "dolsnd", snd_tests, (int)(sizeof snd_tests / sizeof *snd_tests), 300, r, 3, snd_randomize, snd_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
