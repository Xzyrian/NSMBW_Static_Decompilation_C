/* gm_wm_effect.c - dWmEffectManager_c, the world map's effects, and the two small helper classes
 * after it in the DOL (a timed sine wave and a path follower, by use): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6). Most were in gm_wmc_worldmap.c (the
 * transliteration) and moved here.
 *
 * The manager (28,564 bytes, made by the world map scene) holds 85 effect entries (a
 * mEf::levelEffect_c each, with the effect, its position from two sources or a vector followed,
 * and two arguments) and plays the active ones each frame; an effect is an index (0-46) into a
 * table of names ("Wm_cs_footsmoke", ...). playEffect / endEffect from NSMBW-Decomp, the rest
 * "(by use)". Calls into dWmLib's functions that have no hle entry yet go by address.
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dWmEffectManager_c */
#define EF_P                0x8042A26Cu /* dWmEffectManager_c::m_pInstance */
#define EF_SIZE             28564
#define EF_VTABLE           0x80321880u
#define EF_ENT              4           /* entries [85] x 336 (each: a levelEffect_c at + 36) */
#define EF_ENTRIES          85
#define EF_ENT_SIZE         336
#define EF_ENT_CTOR         0x80102F90u
#define EF_ENT_DTOR         0x80103000u
/* an entry (offsets from the manager + 336 x index) */
#define E_ID                4           /* the effect (EF_NONE: free) */
#define E_SRC_A             8           /* fn_800FC4F0's arguments: the position from them */
#define E_SRC_B             12
#define E_ARG_A             16          /* (the effect's call's arguments) */
#define E_ARG_B             20
#define E_FOLLOW            24          /* mVec3_c *: or the position followed */
#define E_POS               28          /* mVec3_c */
#define E_EFFECT            40          /* mEf::levelEffect_c */
#define E_ACTIVE            336         /* u8 (the entry's last byte) */
#define EF_NONE             47
#define EF_NAMES            0x803214C0u /* the unit's static object, then the effects' names */
#define EF_NAME_JUMP        0x803217C4u /* the switch's table */
#define EF_NO_NAME          0x80429070u /* "" (r13 - 26128) */
#define EF_STATIC_P         0x8042A268u
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c */
#define LE_276              276
#define LE_280              280
#define LE_284              284
#define LE_285              285
#define LE_288              288
#define LE_292              292
#define VT_LE_FOLLOW        160         /* (the levelEffect_c's: create or follow at a position) */
#define VEC_ZERO            0x80377DC8u /* mVec3_c::Zero (bss) */
/* ---- the sine wave (by use: 64 bytes in its owner) */
#define SW_ANGLE            4           /* s16 */
#define SW_AMP              8           /* f32 */
#define SW_VALUE            12          /* f32 */
#define SW_PREV             16          /* f32 */
#define SW_WRAPPED          20          /* u8 */
#define SW_ROUNDS           24          /* s32 */
#define SW_STEP             28          /* s16 */
#define SW_TIMER            32          /* s32 */
#define SW_PERIOD           36          /* s32 */
#define SW_FOREVER          40          /* u8 */
#define SW_OFFSET           44          /* f32 */
#define SW_FRAMES           48          /* f32 */
#define SW_DEG_STEP         52          /* f32 */
#define SW_DEG              56          /* f32 */
#define SW_PARAMS           60          /* -> + 0 f32 the amplitude, + 4 s16 the frames, + 6 s16 the rounds */
#define SW_STATIC           0x80321890u
#define SW_STATIC_P         0x8042A270u
/* ---- the path follower (by use) */
#define PF_VTABLE           0x803218B8u
#define PF_PATH             4           /* -> the path (+ 8 its points) */
#define PF_PARAMS           4           /* (+ 4 .. + 36: a copy of the parameters) */
#define PF_SPEED_UP         12          /* f32 */
#define PF_MAX_SPEED        16          /* f32 */
#define PF_DECEL_N          20          /* s32 */
#define PF_DECEL_AT         24          /* f32 */
#define PF_POS              28          /* mVec3_c */
#define PF_SPEED            40          /* f32 */
#define PF_DIST             44          /* f32 */
#define PF_ACCEL            48          /* u8 */
#define PF_DECEL            52          /* f32 */
/* ---- constants */
#define F_360               0x8042D1A0u
#define F_DEG2IDX           0x8042D1A4u /* 256 / 360 */
#define F_ZERO_W            0x8042D1A8u
#define D_S2F_W             0x8042D1B0u
#define F_ZERO_P            0x8042D1C8u
#define F_M2                0x8042D1CCu
#define F_2                 0x8042D1D0u
#define F_MIN_SPEED         0x8042D1D4u /* 0.05 */
#define F_END_EPS           0x8042D1D8u /* 0.01 */
#define F_FAR               0x8042D1DCu /* 9999 */
#define D_S2F_P             0x8042D1E0u
#define F_AHEAD             0x8042D1E8u /* 0.1 */
/* the path's (outside: 0x80106B10 ..; by address, they may get an hle entry) */
#define PATH_POINT          0x80106B10u /* (by use) the point i */
#define PATH_AT             0x80106B40u /* (by use) the point at a distance */
#define PATH_DIST           0x80106C70u /* (by use) the distance of a position */
/* dWmLib's (called by address: it may get an hle entry) */
#define WL_POS              0x800FC4F0u

#define LF(n, a)  (ctx->f[n].d = ctx->ps1[n] = ldfs(base, (a)))
#define FS(n, v)  (ctx->f[n].d = ctx->ps1[n] = frsp(v))
#define F(n)      ctx->f[n].d
#define STF(a, n) stfs(base, (a), ctx->f[n].d)
#define BLA(ra, fn) (ctx->lr = (ra), ppc_call_indirect(ctx, base, (fn)))
void gmb_sinit36(GM_CTX, uint32_t fn, gptr obj, gptr flt, uint32_t dtor, uint32_t rec, gptr dst);   /* (gm_sc_stage.c) */
void gmb_sdtor36(GM_CTX, gptr obj);

/* the effects' names: the offset of each one's from EF_NAMES */
static const uint16_t ef_names[47] = {
     36,  56,  80,  96, 116,  80,  80,  80, 136, 152, 168, 180,  36, 200, 216, 240,
    256, 272, 296, 312, 332, 352, 368,  36,  36, 396, 416, 432, 480, 500, 448, 464,
    520, 540, 560, 580, 600, 616, 636, 656, 676, 696, 716, 728, 744, 760, 168,
};

/* ================================================================== dWmEffectManager_c */
static void ef_create(GM_CTX) {
    I2_FN(0x80102F10u);
    R(3) = EF_SIZE; BL(0x80102F28u, __nw__FUl_802B9210);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none) {
        R(5) = 0x80320000u; R(4) = 0x80100000u; R(5) = EF_VTABLE; gm_set_u32(R(3), R(5));
        R(5) = 0x80100000u; R(4) = EF_ENT_CTOR; R(5) = EF_ENT_DTOR; R(6) = EF_ENT_SIZE; R(7) = EF_ENTRIES; R(3) += EF_ENT;
        BL(0x80102F60u, __construct_array_802DC9A0);
    }
    R(3) = R(31); BL(0x80102F68u, hle_fn_80103150);
    gm_set_u32(EF_P, R(31)); R(3) = R(31);
}
/* an entry's constructor: the levelEffect_c */
static void ef_ent_ctor(GM_CTX) {
    I2_FN(0x80102F90u);
    NV_R(31, R(3) + 36); NV_R(30, R(3)); R(3) = R(31);
    BL(0x80102FB4u, hle___ct__Q23EGG6EffectFv);
    R(3) = 0x80330000u; R(0) = 0; R(3) = LEVEL_EFFECT_VT; gm_set_u32(R(31), R(3)); R(3) = R(30);
    gm_set_u32(R(31) + LE_276, 0); gm_set_u32(R(31) + LE_280, 0); gm_set_u8(R(31) + LE_284, 0);
    gm_set_u8(R(31) + LE_285, 0); gm_set_u32(R(31) + LE_288, 0); gm_set_u32(R(31) + LE_292, 0);
}
/* its destructor */
static void ef_ent_dtor(GM_CTX) {
    I2_FN(0x80103000u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(30, R(4)); NV_R(29, R(3));
    if (none) { R(3) = R(29); return; }
    { const uint32_t a = R(3); NV_R(31, a + 36); ctx->xer_ca = R(31) < a; }   /* (addic.) */
    CR0(ctx, R(31));
    if (R(31) != 0) {
        R(4) = 0x80330000u; R(3) = R(31); R(4) = LEVEL_EFFECT_VT; gm_set_u32(R(31), R(4));
        BL(0x80103044u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) { R(3) = R(31); R(4) = 0; BL(0x80103058u, hle___dt__Q23EGG6EffectFv); }
    }
    if (CMPS(R(30), 0) > 0) { R(3) = R(29); BL(0x80103068u, __dl__FPv_802B9280); }
    R(3) = R(29);
}
/* 0x80103090 (by use): delete the manager */
static void ef_destroy(GM_CTX) {
    I2_FN(0x80103090u);
    R(3) = gm_u32(EF_P);
    if (CMPS(R(3), 0) == 0) return;
    R(12) = gm_u32(R(3)); R(4) = 1; R(12) = gm_u32(R(12) + 8); ctx->ctr = R(12);
    ctx->lr = 0x801030C0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = 0; gm_set_u32(EF_P, 0);
}
/* the manager's deleting destructor */
static void ef_dtor(GM_CTX) {
    I2_FN(0x801030E0u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(4) = EF_ENT_DTOR; R(5) = EF_ENT_SIZE; R(6) = EF_ENTRIES; R(3) += EF_ENT;
        BL(0x8010311Cu, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x8010312Cu, __dl__FPv_802B9280); }
    }
    R(3) = R(30);
}
/* 0x80103150 (by use: init): every entry free */
static void ef_init(GM_CTX) {
    R(5) = 0x80370000u; R(0) = EF_ENTRIES; R(4) = VEC_ZERO; R(7) = EF_NONE; R(6) = 0; ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(3) + E_ID, R(7)); gm_set_u32(R(3) + E_SRC_A, 0); gm_set_u32(R(3) + E_SRC_B, 0);
        gm_set_u32(R(3) + E_ARG_A, 0); gm_set_u32(R(3) + E_ARG_B, 0); gm_set_u32(R(3) + E_FOLLOW, 0);
        LF(0, VEC_ZERO); STF(R(3) + E_POS, 0); LF(0, R(4) + 4); STF(R(3) + E_POS + 4, 0); LF(0, R(4) + 8); STF(R(3) + E_POS + 8, 0);
        R(3) += EF_ENT_SIZE; gm_set_u8(R(3), 0);   /* (stbu: the entry's active byte) */
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
}
/* 0x801031B0 (by use: execute): the active entries */
static void ef_execute(GM_CTX) {
    I2_FN(0x801031B0u);
    NV_R(30, 0); NV_R(29, R(3)); NV_R(31, R(29));
    for (;;) {
        R(0) = gm_u8(R(31) + E_ACTIVE);
        if (CMPS(R(0), 0) != 0) { R(3) = R(29); R(4) = R(30); BL(0x801031ECu, hle_fn_80103220); }
        NV_R(30, R(30) + 1); NV_R(31, R(31) + EF_ENT_SIZE);
        if (CMPS(R(30), EF_ENTRIES) < 0) { GM_LOOP(); continue; }
        break;
    }
}
/* 0x80103220 (by use): an entry's frame - its position, then the effect there */
static void ef_entry(GM_CTX) {
    I2_FN(0x80103220u);
    gptr sp = gm_frame_sp;
    R(0) = (uint32_t)((int32_t)R(4) * EF_ENT_SIZE); NV_R(31, R(3) + R(0)); NV_R(30, R(3));
    R(4) = gm_u32(R(31) + E_SRC_A);
    if (CMPS(R(4), 0) != 0 && (R(5) = gm_u32(R(31) + E_SRC_B), CMPS(R(5), 0) != 0)) {
        R(3) = sp + 8; BLA(0x80103260u, WL_POS);
        LF(0, sp + 8); STF(R(31) + E_POS, 0); LF(0, sp + 12); STF(R(31) + E_POS + 4, 0); LF(0, sp + 16); STF(R(31) + E_POS + 8, 0);
    } else if (R(3) = gm_u32(R(31) + E_FOLLOW), CMPS(R(3), 0) != 0) {
        LF(0, R(3)); STF(R(31) + E_POS, 0); LF(0, R(3) + 4); STF(R(31) + E_POS + 4, 0); LF(0, R(3) + 8); STF(R(31) + E_POS + 8, 0);
    }
    R(4) = gm_u32(R(31) + E_ID); R(3) = R(30); BL(0x801032ACu, hle_fn_80103580);
    NV_R(30, R(3)); R(4) = EF_NO_NAME; R(5) = 1; BL(0x801032BCu, hle_strncmp);
    if (CMPS(R(3), 0) == 0) return;
    R(12) = gm_u32(R(31) + E_EFFECT); R(3) = R(31) + E_EFFECT; R(4) = R(30); R(6) = R(31) + E_POS;
    R(12) = gm_u32(R(12) + VT_LE_FOLLOW); R(5) = 0; R(7) = gm_u32(R(31) + E_ARG_A); R(8) = gm_u32(R(31) + E_ARG_B);
    ctx->ctr = R(12); ctx->lr = 0x801032ECu; ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80103310 (by use): playEffect at fn_800FC4F0(r5, r6)'s position */
static void ef_play_at(GM_CTX) {
    I2_FN(0x80103310u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(8)); NV_R(30, R(7)); NV_R(29, R(4)); R(4) = R(5); R(5) = R(6); NV_R(28, R(3)); R(3) = sp + 8;
    BLA(0x8010334Cu, WL_POS);
    R(3) = R(28); R(4) = R(29); R(6) = R(30); R(7) = R(31); R(5) = sp + 8;
    BL(0x80103364u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}
/* playEffect(id, pos, ang, scale): a one-shot effect (none for an effect without a name) */
static void ef_playEffect(GM_CTX) {
    I2_FN(0x80103390u);
    NV_R(30, R(7)); NV_R(29, R(6)); NV_R(28, R(5));
    BL(0x801033BCu, hle_fn_80103580);
    NV_R(31, R(3)); R(4) = EF_NO_NAME; R(5) = 1; BL(0x801033CCu, hle_strncmp);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = R(31); R(5) = R(28); R(6) = R(29); R(7) = R(30); R(4) = 0;
    BL(0x801033ECu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}
/* 0x80103440 (by use): take an entry - the index, -1 if none is free or no effect (r3 the
   manager, r4 the effect, r5 / r6 the sources, r7 the vector followed, r8 / r9 the arguments) */
static void ef_entry_add(GM_CTX) {
    I2_FN(0x80103440u);
    gptr sp = gm_frame_sp;
    NV_R(25, R(3)); NV_R(26, R(4)); NV_R(27, R(5)); NV_R(28, R(6)); NV_R(29, R(7)); NV_R(30, R(8)); NV_R(31, R(9));
    BL(0x80103474u, hle_fn_80103500);
    if (CMPS(R(3), 0) < 0) R(3) = 0xFFFFFFFFu;
    else if (CMPS(R(26), EF_NONE) == 0) R(3) = 0xFFFFFFFFu;
    else {
        R(4) = (uint32_t)((int32_t)R(3) * EF_ENT_SIZE); R(0) = 1; R(4) = R(25) + R(4);
        gm_set_u32(R(4) + E_ID, R(26)); gm_set_u32(R(4) + E_SRC_A, R(27)); gm_set_u32(R(4) + E_SRC_B, R(28));
        gm_set_u32(R(4) + E_ARG_A, R(30)); gm_set_u32(R(4) + E_ARG_B, R(31)); gm_set_u32(R(4) + E_FOLLOW, R(29));
        gm_set_u8(R(4) + E_ACTIVE, (uint8_t)R(0));
    }
    R(11) = sp + 48;
}
/* 0x80103500 (by use): the first free entry, -1 if all 85 are used (five a round) */
static void ef_free_entry(GM_CTX) {
    R(0) = 17; R(4) = 0; ctx->ctr = R(0);
    for (;;) {
        for (uint32_t k = 0; k < 5; k++) {
            if (k) R(4) += 1;
            R(0) = gm_u8(R(3) + E_ACTIVE + EF_ENT_SIZE * k);
            if (CMPS(R(0), 0) == 0) goto found;
        }
        R(3) += 5 * EF_ENT_SIZE; R(4) += 1;
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
found:
    if (CMPS(R(4), EF_ENTRIES) == 0) { R(3) = 0xFFFFFFFFu; return; }
    R(3) = R(4);
}
/* 0x80103580 (by use): an effect's name ("" past the table) */
static void ef_name(GM_CTX) {
    const int over = CMPU(R(4), 46) > 0;
    R(5) = 0x80320000u; R(5) = EF_NAMES;
    if (over) { R(3) = EF_NO_NAME; return; }
    R(3) = 0x80320000u; R(0) = i2_rotl(R(4), 2) & 0xFFFFFFFCu; R(3) = EF_NAME_JUMP; R(3) = gm_u32(R(3) + R(0)); ctx->ctr = R(3);
    R(3) = R(5) + ef_names[R(4)];
}

/* ================================================================== the sine wave (by use) */
/* 0x801037C0: the frame - 1 when the rounds are done */
static void sw_execute(GM_CTX) {
    I2_FN(0x801037C0u);
    R(0) = gm_u32(R(3) + SW_ROUNDS);
    if (CMPS(R(0), 0) <= 0) {
        R(0) = gm_u8(R(3) + SW_FOREVER);
        if (CMPS(R(0), 0) == 0) { R(3) = 1; return; }
    }
    R(0) = gm_u32(R(3) + SW_TIMER);
    if (CMPS(R(0), 0) <= 0) { R(3) = 0; return; }
    { const uint32_t a = R(0); R(0) = a - 1; ctx->xer_ca = a != 0; }   /* (addic.) */
    CR0(ctx, R(0)); gm_set_u32(R(3) + SW_TIMER, R(0));
    if (R(0) == 0) {
        R(0) = gm_u8(R(3) + SW_FOREVER);
        if (CMPS(R(0), 0) == 0) { R(4) = gm_u32(R(3) + SW_ROUNDS); R(0) = R(4) - 1; gm_set_u32(R(3) + SW_ROUNDS, R(0)); }
        R(0) = gm_u32(R(3) + SW_PERIOD); gm_set_u32(R(3) + SW_TIMER, R(0));
    }
    BL(0x80103820u, hle_fn_80103840);
    R(3) = 0;
}
/* 0x80103840: a step - the angle, the degrees (wrapped at 360), the value */
static void sw_step(GM_CTX) {
    I2_FN(0x80103840u);
    R(4) = 0x10000u; R(0) = R(4) - 1; NV_R(31, R(3));
    R(6) = (uint32_t)(int32_t)(int16_t)gm_u16(R(3) + SW_STEP); R(5) = (uint32_t)(int32_t)(int16_t)gm_u16(R(3) + SW_ANGLE);
    LF(0, R(3) + SW_VALUE); R(4) = R(6) + R(5); STF(R(3) + SW_PREV, 0);
    if (CMPS(R(4), R(0)) > 0) R(4) = 0;
    LF(2, R(3) + SW_DEG); R(0) = 0; LF(1, R(3) + SW_DEG_STEP); LF(0, F_360); FS(1, F(2) + F(1));
    gm_set_u16(R(3) + SW_ANGLE, (uint16_t)R(4)); STF(R(3) + SW_DEG, 1);
    cr_fcmp(ctx, 0, F(1), F(0)); gm_set_u8(R(3) + SW_WRAPPED, 0);
    if (CR_BIT(ctx, 1)) { FS(0, F(1) - F(0)); R(0) = 1; gm_set_u8(R(3) + SW_WRAPPED, 1); STF(R(3) + SW_DEG, 0); }
    LF(1, R(3) + SW_DEG); LF(0, F_DEG2IDX); FS(1, F(0) * F(1));
    BL(0x801038C4u, hle_SinFIdx__Q24nw4r4mathFf);
    LF(2, R(31) + SW_AMP); LF(0, R(31) + SW_OFFSET); FS(1, F(2) * F(1)); FS(1, F(0) + F(1)); STF(R(31) + SW_VALUE, 1);
}
/* 0x801038F0: start (kind r4: 0 forever, 1 the parameters' rounds, 2 r5 rounds; f1 the frames,
   0: the parameters') */
static void sw_start(GM_CTX) {
    GM_FN(0x801038F0u); GM_NV_KEEP;             /* (a frame, no LR saved: r0 is its own) */
    gptr sp = gm_frame_sp;
    R(0) = 0;
    int k = CMPS(R(4), 0) == 0 ? 0 : -1;        /* (the compare, then the store, then the branch) */
    gm_set_u8(R(3) + SW_FOREVER, 0);
    if (k < 0) { if (CMPS(R(4), 1) == 0) k = 1; else if (CMPS(R(4), 2) == 0) k = 2; }
    if (k == 0) { R(0) = 1; gm_set_u8(R(3) + SW_FOREVER, 1); }
    else if (k == 1) { R(4) = gm_u32(R(3) + SW_PARAMS); R(0) = (uint32_t)(int32_t)(int16_t)gm_u16(R(4) + 6); gm_set_u32(R(3) + SW_ROUNDS, R(0)); }
    else if (k == 2) gm_set_u32(R(3) + SW_ROUNDS, R(5));
    LF(0, F_ZERO_W); cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + SW_PARAMS); R(0) = 0x43300000u; gm_set_u32(sp + 8, R(0));
        R(0) = (uint32_t)(int32_t)(int16_t)gm_u16(R(4) + 4); ctx->f[2].u = ld64(base, D_S2F_W); R(0) ^= 0x80000000u;
        gm_set_u32(sp + 12, R(0)); ctx->f[0].u = ld64(base, sp + 8); FS(2, F(0) - F(2));
    } else ctx->f[2].u = ctx->f[1].u;
    LF(0, F_ZERO_W); STF(R(3) + SW_FRAMES, 2); cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + SW_PARAMS); R(0) = 0x43300000u; gm_set_u32(sp + 16, R(0));
        R(0) = (uint32_t)(int32_t)(int16_t)gm_u16(R(4) + 4); ctx->f[1].u = ld64(base, D_S2F_W); R(0) ^= 0x80000000u;
        gm_set_u32(sp + 20, R(0)); ctx->f[0].u = ld64(base, sp + 16); FS(1, F(0) - F(1));
    }
    ctx->f[1].u = fctiw_bits(F(1), 1); LF(0, F_ZERO_W); R(4) = 0x10000u; R(0) = 0; st64(base, sp + 24, ctx->f[1].u);
    R(4) = R(4) - 1; R(6) = gm_u32(sp + 28); LF(2, F_360); R(5) = divw((int32_t)R(4), (int32_t)R(6)); LF(1, R(3) + SW_FRAMES);
    gm_set_u32(R(3) + SW_TIMER, R(6)); FS(1, F(2) / F(1)); R(4) = gm_u32(R(3) + SW_PARAMS); gm_set_u32(R(3) + SW_PERIOD, R(6));
    gm_set_u16(R(3) + SW_STEP, (uint16_t)R(5)); STF(R(3) + SW_DEG_STEP, 1); gm_set_u16(R(3) + SW_ANGLE, 0);
    STF(R(3) + SW_DEG, 0); STF(R(3) + SW_VALUE, 0); STF(R(3) + SW_OFFSET, 0); LF(0, R(4)); STF(R(3) + SW_AMP, 0);
}

/* ================================================================== the path follower (by use) */
static void pf_ctor(GM_CTX) {
    I2_FN(0x80103AC0u);
    R(4) = 0x80320000u; R(4) = PF_VTABLE; NV_R(31, R(3)); gm_set_u32(R(3), R(4));
    BL(0x80103AE4u, hle_fn_80103E20);
    R(3) = R(31);
}
static void pf_dtor(GM_CTX) {
    I2_FN(0x80103B00u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none && CMPS(R(4), 0) > 0) BL(0x80103B28u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80103B40: a step along the path - speed up to the top speed, slow down near the end (an
   even deceleration over the last stretch), 1 at the end */
static void pf_move(GM_CTX) {
    I2_FN(0x80103B40u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + PF_POS; NV_R(31, R(3));
    BL(0x80103B5Cu, hle_fn_80103D30);           /* (f1: the path's length from the position) */
    LF(0, R(31) + PF_DIST); LF(3, R(31) + PF_DECEL_AT); FS(0, F(1) - F(0)); cr_fcmp(ctx, 0, F(0), F(3));
    if (CR_BIT(ctx, 1)) {                       /* (far from the end: speed up) */
        LF(3, R(31) + PF_SPEED); LF(2, R(31) + PF_SPEED_UP); LF(0, R(31) + PF_MAX_SPEED); FS(2, F(3) + F(2));
        STF(R(31) + PF_SPEED, 2); cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) STF(R(31) + PF_SPEED, 0);
        R(0) = 0; gm_set_u8(R(31) + PF_ACCEL, 0);
    } else {
        LF(2, R(31) + PF_DECEL); LF(0, F_ZERO_P); cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {                   /* (the deceleration, once) */
            R(4) = gm_u32(R(31) + PF_DECEL_N); R(3) = 0x43300000u; LF(0, F_M2); R(0) = R(4) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0)); FS(5, F(0) * F(3));
            { const uint32_t a = R(4); R(0) = 1u - a; ctx->xer_ca = 1u >= a; }   /* (subfic) */
            gm_set_u32(sp + 8, R(3)); R(0) = (uint32_t)((int32_t)R(4) * (int32_t)R(0)); LF(2, F_2); LF(4, R(31) + PF_SPEED);
            ctx->f[3].u = ld64(base, D_S2F_P); ctx->f[0].u = ld64(base, sp + 8); FS(2, F(2) * F(4)); FS(0, F(0) - F(3));
            R(0) ^= 0x80000000u; gm_set_u32(sp + 20, R(0)); FS(2, F(2) * F(0)); gm_set_u32(sp + 16, R(3));
            ctx->f[0].u = ld64(base, sp + 16); FS(2, F(5) + F(2)); FS(0, F(0) - F(3)); FS(2, F(2) - F(4)); FS(0, F(2) / F(0));
            STF(R(31) + PF_DECEL, 0);
        }
        LF(3, R(31) + PF_SPEED); LF(2, R(31) + PF_DECEL); LF(0, F_MIN_SPEED); FS(2, F(3) + F(2));
        STF(R(31) + PF_SPEED, 2); cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) STF(R(31) + PF_SPEED, 0);
        R(0) = 1; gm_set_u8(R(31) + PF_ACCEL, 1);
    }
    LF(0, F_END_EPS); R(3) = 0; LF(3, R(31) + PF_DIST); LF(2, R(31) + PF_SPEED); FS(1, F(1) - F(0)); FS(0, F(3) + F(2));
    STF(R(31) + PF_DIST, 0); cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) { LF(0, F_FAR); R(3) = 1; STF(R(31) + PF_DIST, 1); STF(R(31) + PF_DECEL, 0); }
}
/* 0x80103CA0: the direction ahead (a point 0.1 on minus the start) */
static void pf_dir(GM_CTX) {
    I2_FN(0x80103CA0u);
    gptr sp = gm_frame_sp;
    LF(1, F_AHEAD); NV_R(31, R(4)); NV_R(30, R(3)); R(3) = sp + 20; R(4) = gm_u32(R(4) + PF_PATH);
    BLA(0x80103CCCu, PATH_AT);
    R(4) = gm_u32(R(31) + PF_PATH); R(3) = sp + 8; LF(1, F_ZERO_P);
    BLA(0x80103CDCu, PATH_AT);
    LF(1, sp + 28); LF(0, sp + 16); LF(3, sp + 24); FS(4, F(1) - F(0)); LF(2, sp + 12); LF(1, sp + 20); LF(0, sp + 8);
    FS(2, F(3) - F(2)); FS(0, F(1) - F(0)); STF(R(30) + 4, 2); STF(R(30), 0); STF(R(30) + 8, 4);
}
/* 0x80103D40: the parameters (nine words) */
static void pf_params(GM_CTX) {
    R(0) = gm_u32(R(4)); gm_set_u32(R(3) + 4, R(0));
    for (uint32_t o = 4; o <= 12; o += 4) { LF(0, R(4) + o); STF(R(3) + 4 + o, 0); }
    R(0) = gm_u32(R(4) + 16); gm_set_u32(R(3) + 20, R(0));
    for (uint32_t o = 20; o <= 32; o += 4) { LF(0, R(4) + o); STF(R(3) + 4 + o, 0); }
}
static void pf_setPos(GM_CTX) {
    LF(2, R(4)); LF(1, R(4) + 4); LF(0, R(4) + 8);
    STF(R(3) + PF_POS, 2); STF(R(3) + PF_POS + 4, 1); STF(R(3) + PF_POS + 8, 0);
}
/* 0x80103DB0: at the path's point r4 (< 0: the last) */
static void pf_toPoint(GM_CTX) {
    I2_FN(0x80103DB0u);
    gptr sp = gm_frame_sp;
    const int last = CMPS(R(4), 0) < 0;
    R(5) = R(4); NV_R(31, R(3));
    if (last) {
        R(4) = gm_u32(R(3) + PF_PATH); R(3) = sp + 20; R(5) = gm_u32(R(4) + 8); R(5) -= 1;
        BLA(0x80103DE4u, PATH_POINT);
        R(3) = R(31); R(4) = sp + 20; BL(0x80103DF0u, hle_fn_80103D90);
    } else {
        R(4) = gm_u32(R(31) + PF_PATH); R(3) = sp + 8;
        BLA(0x80103E00u, PATH_POINT);
        R(3) = R(31); R(4) = sp + 8; BL(0x80103E0Cu, hle_fn_80103D90);
    }
}
static void pf_init(GM_CTX) {
    LF(1, F_ZERO_P); LF(0, F_FAR); STF(R(3) + PF_SPEED, 1); STF(R(3) + PF_DIST, 1); STF(R(3) + PF_DECEL, 0);
}

/* ================================================================== hle entry points
   Verified memory: the entries / objects each one writes. Left out of RT_GM_VERIFY: create,
   the destructors and constructors, the static inits, and the ones that play effects (they can't
   run twice the same way). */
#define A(i) GM_ARG(i)
static void ef_selftest(GM_CTX);
GM_HLE_INT (fn_80102F10, 0, 0)                  { ef_selftest(GM_PASS); ef_create(GM_PASS); }
GM_HLE_INT (fn_80102F90, 0, 0)                  { ef_ent_ctor(GM_PASS); }
GM_HLE_INT (fn_80103000, 0, 0)                  { ef_ent_dtor(GM_PASS); }
GM_HLE_VOID(fn_80103090, 0, 0)                  { ef_destroy(GM_PASS); }
GM_HLE_INT (fn_801030E0, 0, 0)                  { ef_dtor(GM_PASS); }
GM_HLE_VOID(fn_80103150, A(0), EF_SIZE)         { ef_init(GM_PASS); }
GM_HLE_VOID(fn_801031B0, 0, 0)                  { ef_execute(GM_PASS); }
GM_HLE_VOID(fn_80103220, 0, 0)                  { ef_entry(GM_PASS); }
GM_HLE_VOID(fn_80103310, 0, 0)                  { ef_play_at(GM_PASS); }
GM_HLE_VOID(playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c, 0, 0) { ef_playEffect(GM_PASS); }
GM_HLE_INT (fn_80103410, A(0), EF_SIZE)         { R(9) = R(8); R(8) = R(7); R(7) = 0; hle_fn_80103440(ctx, base); }
GM_HLE_INT (fn_80103420, A(0), EF_SIZE)         {
    R(0) = R(5); R(8) = R(6); R(9) = R(7); R(5) = 0; R(7) = R(0); R(6) = 0; hle_fn_80103440(ctx, base);
}
GM_HLE_INT (fn_80103440, A(0), EF_SIZE)         { ef_entry_add(GM_PASS); }
GM_HLE_VOID(endEffect__18dWmEffectManager_cFi, A(0), EF_SIZE) {
    R(0) = (uint32_t)((int32_t)R(4) * EF_ENT_SIZE); R(4) = 0; R(3) += R(0); gm_set_u8(R(3) + E_ACTIVE, 0);
}
GM_HLE_INT (fn_80103500, 0, 0)                  { ef_free_entry(GM_PASS); }
GM_HLE_INT (fn_80103580, 0, 0)                  { ef_name(GM_PASS); }
GM_HLE_VOID(fn_80103730, 0, 0) { gmb_sinit36(GM_PASS, 0x80103730u, EF_NAMES, 0x8042D190u, 0x801037A0u, 0x803748E0u, EF_STATIC_P); }
GM_HLE_VOID(fn_801037A0, 0, 0) { gmb_sdtor36(GM_PASS, EF_NAMES); }
GM_HLE_INT (fn_801037C0, A(0), 64)              { sw_execute(GM_PASS); }
GM_HLE_VOID(fn_80103840, A(0), 64)              { sw_step(GM_PASS); }
GM_HLE_VOID(fn_801038F0, A(0), 64)              { sw_start(GM_PASS); }
GM_HLE_VOID(fn_80103A10, A(0) + SW_AMP, 4)      { stfs(base, R(3) + SW_AMP, F(1)); }
GM_HLE_VOID(fn_80103A20, A(0) + SW_OFFSET, 4)   { stfs(base, R(3) + SW_OFFSET, F(1)); }
GM_HLE_VOID(fn_80103A30, 0, 0) { gmb_sinit36(GM_PASS, 0x80103A30u, SW_STATIC, 0x8042D1B8u, 0x80103AA0u, 0x803748F0u, SW_STATIC_P); }
GM_HLE_VOID(fn_80103AA0, 0, 0) { gmb_sdtor36(GM_PASS, SW_STATIC); }
GM_HLE_INT (fn_80103AC0, 0, 0)                  { pf_ctor(GM_PASS); }
GM_HLE_INT (fn_80103B00, 0, 0)                  { pf_dtor(GM_PASS); }
GM_HLE_INT (fn_80103B40, A(0), 56)              { pf_move(GM_PASS); }
GM_HLE_VOID(fn_80103C80, 0, 0)                  { R(5) = R(4); R(4) = gm_u32(R(4) + PF_PATH); LF(1, R(5) + PF_DIST); ppc_call_indirect(ctx, base, PATH_AT); }
GM_HLE_VOID(fn_80103C90, 0, 0)                  { R(4) = gm_u32(R(4) + PF_PATH); LF(1, F_ZERO_P); ppc_call_indirect(ctx, base, PATH_AT); }
GM_HLE_VOID(fn_80103CA0, A(0), 12)              { pf_dir(GM_PASS); }
GM_HLE_VOID(fn_80103D30, 0, 0)                  { R(3) = gm_u32(R(3) + PF_PATH); ppc_call_indirect(ctx, base, PATH_DIST); }
GM_HLE_VOID(fn_80103D40, A(0), 40)              { pf_params(GM_PASS); }
GM_HLE_VOID(fn_80103D90, A(0) + PF_POS, 12)     { pf_setPos(GM_PASS); }
GM_HLE_VOID(fn_80103DB0, A(0) + PF_POS, 12)     { pf_toPoint(GM_PASS); }
GM_HLE_VOID(fn_80103E20, A(0) + PF_SPEED, 16)   { pf_init(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmeffect)
   The effects' names over every index, the entries' allocation / end / search on a scratch
   manager (entries active at random, sometimes all of them), the sine wave's start / step /
   frame on a scratch wave (its parameters in the scratch). */
#define EF_SCRATCH 0x80380000u
#define SW_SCRATCH (EF_SCRATCH + EF_SIZE + 64)
static const gm_test_t ef_tests[] = {
    GM_TEST(fn_80103580, 0, "e"), GM_TEST(fn_80103500, 0, ""), GM_TEST(fn_80103440, 0, "errrrr"),
    GM_TEST(fn_80103410, 0, "errrr"), GM_TEST(fn_80103420, 0, "errrr"), GM_TEST(endEffect__18dWmEffectManager_cFi, 0, "i"),
    GM_TEST(fn_80103D40, 0, "!SP"), GM_TEST(fn_80103D90, 0, "!SP"), GM_TEST(fn_80103E20, 0, "!S"),
    GM_TEST(fn_80103A10, 0, "!W"), GM_TEST(fn_80103A20, 0, "!W"), GM_TEST(fn_801038F0, 0, "!Wkn"),
    GM_TEST(fn_80103840, 0, "!W"), GM_TEST(fn_801037C0, 0, "!W"),
};
static void ef_randomize(GM_CTX, int round) {
    for (uint32_t a = 0; a < EF_SIZE + 64 + 128; a += 4) gm_set_u32(EF_SCRATCH + a, gm_rand());
    const uint32_t full = round % 4 == 0;
    for (uint32_t i = 0; i < EF_ENTRIES; i++) gm_set_u8(EF_SCRATCH + E_ACTIVE + EF_ENT_SIZE * i, (uint8_t)(full || gm_rand() % 8 != 0));
    /* the wave: sane numbers, its parameters at + 64 */
    const gptr w = SW_SCRATCH;
    float fv[] = { 2.0f + (float)(gm_rand() % 8), (float)(gm_rand() % 360), (float)(gm_rand() % 30), 0.5f + (float)(gm_rand() % 4) };
    uint32_t u; memcpy(&u, &fv[0], 4); gm_set_u32(w + SW_AMP, u); gm_set_u32(w + 64, u);
    memcpy(&u, &fv[1], 4); gm_set_u32(w + SW_DEG, u); memcpy(&u, &fv[2], 4); gm_set_u32(w + SW_DEG_STEP, u);
    memcpy(&u, &fv[3], 4); gm_set_u32(w + SW_OFFSET, u); gm_set_u32(w + SW_VALUE, u);
    gm_set_u16(w + 64 + 4, (uint16_t)(8 + gm_rand() % 60)); gm_set_u16(w + 64 + 6, (uint16_t)(gm_rand() % 4));
    gm_set_u32(w + SW_PARAMS, w + 64); gm_set_u32(w + SW_ROUNDS, gm_rand() % 3); gm_set_u32(w + SW_TIMER, gm_rand() % 3);
    gm_set_u32(w + SW_PERIOD, 1 + gm_rand() % 30); gm_set_u8(w + SW_FOREVER, (uint8_t)(gm_rand() % 2));
    gm_set_u16(w + SW_STEP, (uint16_t)(gm_rand() % 4000)); gm_set_u16(w + SW_ANGLE, (uint16_t)gm_rand());
}
static uint32_t ef_arg(char k) {
    if (k == 'e') return gm_rand() % 50;        /* an effect (also past 46, 47) */
    if (k == 'i') return gm_rand() % EF_ENTRIES;
    if (k == 'r') return gm_rand();
    if (k == 'S') return EF_SCRATCH + 64;       /* (a scratch path follower) */
    if (k == 'P') return EF_SCRATCH + 256;      /* (its parameters: random words) */
    if (k == 'W') return SW_SCRATCH;
    if (k == 'k') return gm_rand() % 4;
    if (k == 'n') return gm_rand() % 5;
    return 0xDEADBEEFu;
}
static void ef_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmeffect")) return;
    const gptr r[] = { EF_SCRATCH, EF_SIZE + 64 + 128 };
    const gm_selftest_t t = { "wmeffect", ef_tests, (int)(sizeof ef_tests / sizeof *ef_tests), 300, r, 1, ef_randomize, ef_arg };
    static uint8_t stack[0x4000];               /* (the dead stack below too: the game reads old locals) */
    const gptr lo = R(1) - sizeof stack;
    memcpy(stack, G(lo), sizeof stack);
    gm_selftest(GM_PASS, &t);
    memcpy(G(lo), stack, sizeof stack);
}
