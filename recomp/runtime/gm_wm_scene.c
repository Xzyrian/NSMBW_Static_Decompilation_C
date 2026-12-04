/* gm_wm_scene.c - the world map scene's small classes in the DOL: dCsSeqMng_c (the cutscene
 * sequence manager's requests and cut table), dScWMap_c's DOL functions (the next world-map
 * scene, the course types, the world map's state from the save game, the "all cleared" flags)
 * and dWmBgmSync_c (the world map's animations kept in step with the music): the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6). Most were in gm_wmc_worldmap.c (the
 * transliteration) and moved here.
 *
 * One file for the three: each is a few functions (d_cs_seq_manager, d_s_world_map's DOL part,
 * d_wm_bgm_sync), all of the world map scene. Names from NSMBW-Decomp where they exist
 * (GetCutName, setNextWorldScene, IsCourseType, getAnmRate; dCsSeqMng_c's FUN_801017c0 is the
 * symbol map's), otherwise "(by use)". Also here: each unit's static object and its destructor.
 * Calls into dWmLib's functions that have no hle entry yet go by address (they may get one).
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dCsSeqMng_c */
#define CS_CUT              344         /* s32: the cut in the sequence */
#define CS_SEQ              424         /* s32: the sequence (< 0: none) */
#define CS_SKIP             357         /* u8 */
#define CS_REQ              360         /* the requests [4] x 16: kind (< 0 free), + 4, + 8, + 12 */
#define CS_REQS             4
#define CS_TABLES           0x8031D8B4u /* the sequences' cut tables [seq] -> [cut] x 8: + 0 the name, + 4 */
#define CS_STATIC           0x8031D890u /* (the unit's static object) */
#define CS_STATIC_P         0x8042A1A8u
/* ---- dScWMap_c */
#define WM_WORDS            0x8042A238u /* (by use) a static word array (r13 - 21576) */
#define WM_NAME_FMT         0x80429048u /* "CS_W%X" */
#define WM_EDIT             0x8042A24Fu /* u8 (by use: set, the course types aren't changed) */
#define COURSE_TYPES        0x803741F0u /* u32 [10 worlds][42]: the course types' flags */
#define COURSES             42
#define COURSE_TYPE_BYTES   168
#define WM_WORDS_2          0x80374880u /* (by use) [i] */
#define WM_B_45             0x80429045u /* u8s (by use: reset together) */
#define WM_B_46             0x80429046u
#define WM_B_58             0x8042A258u
#define WM_B_5A             0x8042A25Au
#define WM_B_5B             0x8042A25Bu
#define WM_B_5C             0x8042A25Cu
#define WM_B_5D             0x8042A25Du
#define WM_STAR_FLAG_A      0x8042A19Du /* u8 (by use: the 0x10 flag just set) */
#define WM_STAR_FLAG_B      0x8042A19Cu /* u8 (by use: the 0x20 flag just set) */
#define WM_STATIC           0x80321460u
#define WM_STATIC_P         0x8042A230u
#define SAVE_FLAGS          2           /* u8 (the save game's): 2, 4, 8, 0x10, 0x20 all cleared ... */
#define SAVE_WORLD          3           /* u8 */
#define SAVE_SCENE          4
#define SAVE_5              5
#define SAVE_7              7
#define SCENE_PACK_X        5           /* (fn_80102A60's third argument) */
/* ---- dWmBgmSync_c */
#define BS_BEAT             4           /* s32 */
#define BS_COUNT            8           /* s32 */
#define BS_TICK             12          /* u8 */
#define BS_PLAYING          13          /* u8 */
#define BS_OFF              14          /* u8 */
#define BS_FRAME            16          /* f32 */
#define BS_LEFT             20          /* f32 */
#define BS_SONG             24          /* -> s16 the beats */
#define BS_STATIC           0x80321488u
#define BS_STATIC_P         0x8042A260u
/* ---- other classes */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define INFO_WORLD          60
#define INFO_SCENE          64
#define INFO_68             68
#define INFO_72             72
#define INFO_896            896         /* u8 */
#define INFO_917            917         /* u8 [10] (by world) */
#define INFO_927            927
#define INFO_937            937
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SC_WORLD_MAP        3
#define F_ZERO              0x8042D160u
#define F_ONE               0x8042D164u
#define F_3600              0x8042D168u
#define D_U2F_A             0x8042D170u /* 0x4330000000000000 */
#define D_S2F               0x8042D178u /* 0x4330000080000000 */
/* dWmLib's (called by address: they may get an hle entry) */
#define WL_FC400            0x800FC400u
#define WL_FC970            0x800FC970u
#define WL_FCDB0            0x800FCDB0u
#define WL_FD3B0            0x800FD3B0u

#define LF(n, a)  (ctx->f[n].d = ctx->ps1[n] = ldfs(base, (a)))
#define FS(n, v)  (ctx->f[n].d = ctx->ps1[n] = frsp(v))
#define F(n)      ctx->f[n].d
#define STF(a, n) stfs(base, (a), ctx->f[n].d)
#define LSL2(v)   (i2_rotl((v), 2) & 0xFFFFFFFCu)
#define BLA(ra, fn) (ctx->lr = (ra), ppc_call_indirect(ctx, base, (fn)))
void gmb_sinit36(GM_CTX, uint32_t fn, gptr obj, gptr flt, uint32_t dtor, uint32_t rec, gptr dst);   /* (gm_sc_stage.c) */
void gmb_sdtor36(GM_CTX, gptr obj);

/* ================================================================== dCsSeqMng_c */
/* 0x801015A0 (by use): the current cut's entry, 0 without a sequence (< 0) */
static void cs_cut(GM_CTX) {
    R(5) = gm_u32(R(3) + CS_SEQ);
    if (CMPS(R(5), 0) < 0) { R(3) = 0; return; }
    R(4) = 0x80320000u; R(0) = gm_u32(R(3) + CS_CUT); R(3) = LSL2(R(5)); R(4) = CS_TABLES;
    R(0) = i2_rotl(R(0), 3) & 0xFFFFFFF8u; R(3) = gm_u32(R(4) + R(3)); R(3) = R(3) + R(0);
}
static void cs_GetCutName(GM_CTX) {
    I2_FN(0x801015E0u);
    NV_R(31, R(3));
    BL(0x801015F8u, hle_fn_801015A0);
    R(0) = gm_u8(R(31) + CS_SKIP);
    if (CMPS(R(0), 0) == 0 || CMPS(R(3), 0) == 0) R(3) = 0xFFFFFFFFu;
    else R(3) = gm_u32(R(3));
}
/* 0x80101630 (by use): the current cut's second word, -1 */
static void cs_cut_arg(GM_CTX) {
    I2_FN(0x80101630u);
    BL(0x80101640u, hle_fn_801015A0);
    if (CMPS(R(3), 0) == 0) R(3) = 0xFFFFFFFFu;
    else R(3) = gm_u32(R(3) + 4);
}
static void cs_req_clear(GM_CTX) {
    R(0) = 0; R(4) = 0xFFFFFFFFu;
    gm_set_u32(R(3), R(4)); gm_set_u32(R(3) + 4, 0); gm_set_u32(R(3) + 8, 0); gm_set_u32(R(3) + 12, 0);
}
static void cs_req_set(GM_CTX) {
    gm_set_u32(R(3), R(4)); gm_set_u32(R(3) + 4, R(7)); gm_set_u32(R(3) + 8, R(5)); gm_set_u32(R(3) + 12, R(6));
}
/* FUN_801017c0 (the symbol map's; by use: request a cutscene in the first free slot, 1 if taken) */
static void cs_request(GM_CTX) {
    I2_FN(0x801016B0u);
    R(8) = R(3); R(9) = 0; R(0) = CS_REQS; ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(8) + CS_REQ);
        if (CMPS(R(0), 0) < 0) {
            R(0) = i2_rotl(R(9), 4) & 0xFFFFFFF0u; R(3) += R(0); R(3) += CS_REQ;
            BL(0x801016ECu, hle_fn_80101690);
            R(3) = 1; return;
        }
        R(8) += 16; R(9) += 1;
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
    R(3) = 0;
}

/* ================================================================== dScWMap_c */
static void wm_word_set(GM_CTX) { R(0) = LSL2(R(4)); R(3) = WM_WORDS; gm_set_u32(R(3) + R(0), R(5)); }
/* 0x80102670 (by use): the world's cutscene file name, snprintf(r4, 6, "CS_W%X", r3 + 1) */
static void wm_cs_name(GM_CTX) {
    R(5) = R(3); R(3) = R(4); R(6) = R(5) + 1; R(4) = 6; R(5) = WM_NAME_FMT;
    CR_SETBIT(ctx, 6, 0);
    snprintf_802E16E8(ctx, base);
}
/* setNextWorldScene(world, scene, ?): the world map */
static void wm_setNextWorldScene(GM_CTX) {
    I2_FN(0x80102690u);
    R(5) = SCENE_PACK_X; BL(0x801026A4u, hle_fn_80102A60);
    R(4) = R(3); R(3) = SC_WORLD_MAP; R(5) = 0;
    BL(0x801026B4u, hle_DoSceneChange__FUsUiUi);
}
/* SetSomeConditionShit (the symbol map's; by use: or flags into a course's type, unless 0x8042A24F) */
static void wm_type_or(GM_CTX, int check) {
    if (check) { R(0) = gm_u8(WM_EDIT); if (CMPS(R(0), 0) != 0) return; }
    R(0) = (uint32_t)((int32_t)R(3) * COURSE_TYPE_BYTES); R(3) = 0x80370000u; R(4) = LSL2(R(4)); R(3) = COURSE_TYPES;
    R(3) = R(3) + R(0); R(0) = gm_u32(R(4) + R(3)); R(0) |= R(5); gm_set_u32(R(4) + R(3), R(0));
}
static void wm_word2_set(GM_CTX) {
    R(0) = gm_u8(WM_EDIT);
    if (CMPS(R(0), 0) != 0) return;
    R(5) = 0x80370000u; R(0) = LSL2(R(3)); R(5) = WM_WORDS_2; gm_set_u32(R(5) + R(0), R(4));
}
static void wm_IsCourseType(GM_CTX) {
    if (CMPU(R(4), COURSES - 1) > 0) { R(3) = 0; return; }
    R(0) = (uint32_t)((int32_t)R(3) * COURSE_TYPE_BYTES); R(6) = 0x80370000u; R(3) = LSL2(R(4)); R(6) = COURSE_TYPES;
    R(0) = R(6) + R(0); R(0) = gm_u32(R(3) + R(0)); R(3) = R(5) & R(0);
    R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = R(0) >> 31;
}
/* 0x80102790 (by use): reset the world map's bytes (two kept as their previous) */
static void wm_reset(GM_CTX) {
    R(3) = gm_u8(WM_B_5A); R(4) = 0; R(0) = gm_u8(WM_B_5C); R(5) = 255;
    gm_set_u8(WM_B_45, 255); gm_set_u8(WM_B_46, 0); gm_set_u8(WM_B_58, 0); gm_set_u8(WM_B_5B, (uint8_t)R(3));
    gm_set_u8(WM_B_5D, (uint8_t)R(0)); gm_set_u8(WM_B_5A, 0); gm_set_u8(WM_B_5C, 0);
}
/* set a save flag, (or the "just set" byte when it was clear before) */
static void wm_flag_set(GM_CTX, uint32_t bit) {
    R(0) = gm_u8(R(31) + SAVE_FLAGS); R(0) |= bit; gm_set_u8(R(31) + SAVE_FLAGS, (uint8_t)R(0));
}
/* 0x801027C0 (by use): the save game's "all cleared" flags (the title screen's stars) */
static void wm_clear_flags(GM_CTX) {
    I2_FN(0x801027C0u);
    gptr sp = gm_frame_sp;
    R(3) = gm_u32(SAVE_MNG_P); R(4) = 0xFFFFFFFFu; BL(0x801027E0u, hle_getSaveGame__10dSaveMng_cFSc);
    R(0) = gm_u8(R(3) + SAVE_FLAGS); NV_R(31, R(3)); R(0) &= 2; CR0(ctx, R(0));
    if (R(0) == 0) {                            /* 2: (by use) dWmLib's fn_800FC970(7) */
        NV_R(29, 0); R(3) = 7; BLA(0x801027FCu, WL_FC970);
        if (CMPS(R(3), 0) != 0) NV_R(29, 1);
        if (CMPU(R(29), 1) == 0) wm_flag_set(GM_PASS, 2);
    }
    R(0) = gm_u8(R(31) + SAVE_FLAGS) & 4; CR0(ctx, R(0));
    if (R(0) == 0) {                            /* 4: every course of type 2 cleared (either exit) */
        NV_R(29, 1); NV_R(30, 0);
        for (;;) {
            NV_R(28, 0);
            for (;;) {
                R(3) = R(30); R(4) = R(28); R(5) = 2; BL(0x80102844u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(30); R(4) = R(28); BL(0x80102858u, hle_IsCourseOmoteClearSimple__6dWmLibFii);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(30); R(4) = R(28); BL(0x8010286Cu, hle_IsCourseUraClearSimple__6dWmLibFii);
                        if (CMPS(R(3), 0) == 0) NV_R(29, 0);
                    }
                }
                NV_R(28, R(28) + 1);
                if (CMPS(R(28), COURSES) < 0) { GM_LOOP(); continue; }
                break;
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 7) <= 0) { GM_LOOP(); continue; }
            break;
        }
        if (CMPU(R(29), 1) == 0) wm_flag_set(GM_PASS, 4);
    }
    R(0) = gm_u8(R(31) + SAVE_FLAGS); NV_R(30, 1); R(0) &= 8; CR0(ctx, R(0));
    if (R(0) == 0) {                            /* 8: fn_800FC400 for worlds 1-8 */
        NV_R(28, 1); NV_R(29, 0);
        for (;;) {
            R(3) = R(29); BLA(0x801028C4u, WL_FC400);
            if (CMPS(R(3), 0) == 0) { NV_R(28, 0); NV_R(30, 0); }
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 7) <= 0) { GM_LOOP(); continue; }
            break;
        }
        if (CMPU(R(28), 1) == 0) wm_flag_set(GM_PASS, 8);
    }
    /* 0x10: world 9 too (checked anew each time) */
    R(0) = 0; gm_set_u8(WM_STAR_FLAG_A, 0); R(0) = gm_u8(R(31) + SAVE_FLAGS); R(3) = gm_u8(R(31) + SAVE_FLAGS);
    R(0) &= 0xEF; CR0(ctx, R(0)); NV_R(29, i2_rotl(R(3), 28) & 1); gm_set_u8(R(31) + SAVE_FLAGS, (uint8_t)R(0));
    R(0) &= 0x10; CR0(ctx, R(0));
    if (R(0) == 0) {
        NV_R(28, 1); R(3) = 8; BLA(0x80102924u, WL_FC400);
        if (CMPS(R(3), 0) == 0) { NV_R(28, 0); NV_R(30, 0); }
        if (CMPU(R(28), 1) == 0) {
            if (CMPS(R(29), 0) == 0) { R(0) = 1; gm_set_u8(WM_STAR_FLAG_A, 1); }
            wm_flag_set(GM_PASS, 0x10);
        }
    }
    /* 0x20: all the above, fn_800FD3B0 for every course of worlds 1-9, every type-64 course 35 cleared */
    R(0) = 0; gm_set_u8(WM_STAR_FLAG_B, 0); R(0) = gm_u8(R(31) + SAVE_FLAGS); R(3) = gm_u8(R(31) + SAVE_FLAGS);
    R(0) &= 0xDF; CR0(ctx, R(0)); NV_R(29, i2_rotl(R(3), 27) & 1); gm_set_u8(R(31) + SAVE_FLAGS, (uint8_t)R(0));
    R(0) &= 0x20; CR0(ctx, R(0));
    if (R(0) == 0) {
        const int all = CMPS(R(30), 0) != 0;
        NV_R(28, 1);
        if (!all) NV_R(28, 0);
        NV_R(30, 0);
        for (;;) {
            NV_R(27, 0);
            for (;;) {
                R(3) = R(30); R(4) = R(27); BLA(0x801029A0u, WL_FD3B0);
                if (CMPS(R(3), 0) == 0) NV_R(28, 0);
                NV_R(27, R(27) + 1);
                if (CMPS(R(27), COURSES) < 0) { GM_LOOP(); continue; }
                break;
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 8) <= 0) { GM_LOOP(); continue; }
            break;
        }
        NV_R(27, 0);
        for (;;) {
            R(3) = R(27); R(4) = 35; R(5) = 64; BL(0x801029D8u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(27); R(4) = 35; BL(0x801029ECu, hle_IsCourseClear__6dWmLibFii);
                if (CMPS(R(3), 0) == 0) NV_R(28, 0);
            }
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 7) <= 0) { GM_LOOP(); continue; }
            break;
        }
        if (CMPU(R(28), 1) == 0) {
            if (CMPS(R(29), 0) == 0) { R(0) = 1; gm_set_u8(WM_STAR_FLAG_B, 1); }
            wm_flag_set(GM_PASS, 0x20);
        }
    }
    R(11) = sp + 32;
}
/* 0x80102A60 (by use): a world-map scene's parameter - world | scene << 4 | x << 8 */
static void wm_pack(GM_CTX) {
    R(5) = i2_rotl(R(5), 8) & 0xFFFFFF00u; R(0) = i2_rotl(R(4), 4) & 0xFFFFFFF0u;
    R(5) = (R(3) & 0xFFu) | (R(5) & ~0xFFu); R(3) = R(5) | R(0);
}
/* 0x80102A80 (by use): the world map's state from the save game into dInfo_c */
static void wm_load(GM_CTX) {
    I2_FN(0x80102A80u);
    gptr sp = gm_frame_sp;
    R(3) = gm_u32(SAVE_MNG_P); R(4) = 0xFFFFFFFFu; BL(0x80102AA0u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = gm_u32(INFO_P); R(0) = 0xFFFFFFFFu; R(5) = gm_u8(R(3) + SAVE_WORLD); NV_R(31, R(3)); gm_set_u32(R(4) + INFO_WORLD, R(5));
    R(4) = gm_u32(INFO_P); R(5) = gm_u8(R(3) + SAVE_SCENE); gm_set_u32(R(4) + INFO_SCENE, R(5));
    R(4) = gm_u32(INFO_P); R(5) = gm_u8(R(3) + SAVE_5); gm_set_u32(R(4) + INFO_68, R(5));
    R(4) = gm_u32(INFO_P); gm_set_u32(R(4) + INFO_72, R(0));
    NV_R(28, gm_u32(INFO_P)); BL(0x80102ADCu, hle_fn_800CE560);
    R(5) = R(3); R(3) = R(28); R(4) = 4; BL(0x80102AECu, hle_fn_800BBC50);
    NV_R(28, gm_u32(INFO_P)); R(3) = R(31); BL(0x80102AF8u, hle_fn_800CE560);
    R(5) = R(3); R(3) = R(28); R(4) = 4; BL(0x80102B08u, hle_fn_800BBC60);
    R(4) = gm_u8(R(31) + SAVE_7); NV_R(25, 0); R(3) = gm_u32(INFO_P); NV_R(29, 0); R(0) = (uint32_t)-(int32_t)R(4);
    NV_R(28, 1); R(0) |= R(4); NV_R(30, COURSES); R(0) >>= 31; gm_set_u8(R(3) + INFO_896, (uint8_t)R(0));
    NV_R(26, gm_u32(INFO_P));
    for (;;) {                                  /* the ten worlds */
        NV_R(27, 0);
        for (;;) {                              /* the four ... per world (by use) */
            R(3) = R(31); R(4) = R(25); R(5) = R(27); BL(0x80102B48u, hle_fn_800CE490);
            R(0) = R(3) & 0xFFu; gm_set_u32(sp + 8, R(0));
            R(3) = R(31); R(4) = R(25); R(5) = R(27); BL(0x80102B60u, hle_fn_800CE4D0);
            R(0) = (uint32_t)(int32_t)(int8_t)R(3); gm_set_u32(sp + 12, R(0));
            R(3) = R(31); R(4) = R(25); R(5) = R(27); BL(0x80102B78u, hle_fn_800CE510);
            R(0) = R(3) & 0xFFu; gm_set_u32(sp + 16, R(0));
            R(3) = R(26); R(4) = R(25); R(5) = R(27); R(6) = sp + 8; BL(0x80102B94u, hle_fn_800BBB70);
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 4) < 0) { GM_LOOP(); continue; }
            break;
        }
        R(3) = R(31); R(4) = R(25); BL(0x80102BACu, hle_fn_800CE540);
        R(0) = R(25) & 0xFFu; R(4) = R(25); NV_R(27, R(26) + R(0)); gm_set_u8(R(27) + INFO_917, (uint8_t)R(3));
        R(3) = R(31); BL(0x80102BC4u, hle_fn_800CE540);
        R(0) = R(3) & 0xFFu;
        gm_set_u8(R(27) + INFO_937, (uint8_t)(CMPU(R(0), COURSES) == 0 ? R(28) : R(29)));
        NV_R(25, R(25) + 1); gm_set_u8(R(27) + INFO_927, (uint8_t)R(30));
        if (CMPS(R(25), 10) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(0) = 0; gm_set_u8(WM_B_58, 0);
    BLA(0x80102BF8u, WL_FCDB0);
    R(11) = sp + 64;
}

/* ================================================================== dWmBgmSync_c */
/* 0x80102CA0 (by use): the frame - the beat count from the music, the frames left to the next */
static void bs_execute(GM_CTX) {
    I2_FN(0x80102CA0u);
    NV_R(31, R(3)); R(0) = gm_u32(R(3) + BS_SONG);
    if (CMPS(R(0), 0) == 0) { R(3) = 0; return; }
    R(0) = gm_u8(R(3) + BS_OFF); R(4) = 0; gm_set_u8(R(3) + BS_TICK, 0);
    if (CMPS(R(0), 0) != 0) { R(3) = 1; return; }
    BL(0x80102CE0u, fn_8006A1C0);
    R(0) = R(3) & 0xFFu; CR0(ctx, R(0));
    if (R(0) != 0) {
        R(3) = gm_u32(R(31) + BS_COUNT);
        if (CMPS(R(3), 0) > 0) { R(0) = R(3) - 1; gm_set_u32(R(31) + BS_COUNT, R(0)); }
        R(0) = gm_u32(R(31) + BS_COUNT);
        if (CMPS(R(0), 0) == 0) { R(3) = gm_u32(R(31) + BS_BEAT); R(0) = R(3) + 1; gm_set_u32(R(31) + BS_BEAT, R(0)); }
    }
    R(3) = gm_u32(R(31) + BS_SONG); R(4) = gm_u32(R(31) + BS_BEAT); R(0) = (uint32_t)(int32_t)(int16_t)gm_u16(R(3));
    if (CMPS(R(4), R(0)) == 0) {               /* (the last beat: round again) */
        LF(0, F_ZERO); R(3) = 1; R(0) = 0; gm_set_u8(R(31) + BS_TICK, 1); R(3) = R(31); gm_set_u32(R(31) + BS_BEAT, 0);
        STF(R(31) + BS_FRAME, 0);
        BL(0x80102D48u, hle_fn_80102E00);
        STF(R(31) + BS_LEFT, 1);
    } else {
        LF(1, R(31) + BS_FRAME); R(3) = R(31); LF(0, F_ONE); FS(0, F(1) + F(0)); STF(R(31) + BS_FRAME, 0);
        BL(0x80102D68u, hle_fn_80102E00);
        LF(0, R(31) + BS_FRAME); FS(0, F(1) - F(0)); STF(R(31) + BS_LEFT, 0);
    }
    BL(0x80102D78u, fn_8006A1F0);
    R(0) = R(3) & 0xFFu; CR0(ctx, R(0));
    R(0) = R(0) != 0; gm_set_u8(R(31) + BS_PLAYING, (uint8_t)R(0));
    R(3) = 1;
}
/* getAnmRate(f1 frames): f1 / the frames per beat */
static void bs_getAnmRate(GM_CTX) {
    I2_FN(0x80102DB0u);
    ctx->f[31].u = ctx->f[1].u; NV_R(31, R(3));
    BL(0x80102DD4u, __CARDGetFontEncode_8006A230);     /* (the symbol map's name; by use the music's tempo) */
    R(3) = R(31); BL(0x80102DDCu, hle_fn_80102E00);
    FS(1, F(31) / F(1));
}
/* 0x80102E00 (by use): the frames per beat - 3600 x the song's beats / the tempo */
static void bs_frames(GM_CTX) {
    I2_FN(0x80102E00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3)); BL(0x80102E18u, __CARDGetFontEncode_8006A230);
    R(4) = gm_u32(R(31) + BS_SONG); R(5) = 0x43300000u; R(3) &= 0xFFFFu; gm_set_u32(sp + 16, R(5));
    R(0) = (uint32_t)(int32_t)(int16_t)gm_u16(R(4)); ctx->f[1].u = ld64(base, D_S2F); R(0) ^= 0x80000000u;
    gm_set_u32(sp + 20, R(0)); ctx->f[0].u = ld64(base, sp + 16); gm_set_u32(sp + 12, R(3));
    FS(1, F(0) - F(1)); LF(0, F_3600); gm_set_u32(sp + 8, R(5)); ctx->f[3].u = ld64(base, D_U2F_A);
    ctx->f[2].u = ld64(base, sp + 8); FS(0, F(0) * F(1)); FS(1, F(2) - F(3)); FS(1, F(0) / F(1));
}

/* ================================================================== hle entry points
   Verified memory: what each one writes. Left out of RT_GM_VERIFY: the static inits,
   setNextWorldScene (a scene change), getSaveGame's users that call dInfo_c's setters
   (fn_80102A80 is idempotent, kept in). */
#define A(i) GM_ARG(i)
static void wb_selftest(GM_CTX);
GM_HLE_INT (fn_801015A0, 0, 0)                          { cs_cut(GM_PASS); }
GM_HLE_INT (GetCutName__11dCsSeqMng_cFv, 0, 0)          { cs_GetCutName(GM_PASS); }
GM_HLE_INT (fn_80101630, 0, 0)                          { cs_cut_arg(GM_PASS); }
GM_HLE_VOID(fn_80101670, A(0), 16)                      { cs_req_clear(GM_PASS); }
GM_HLE_VOID(fn_80101690, A(0), 16)                      { cs_req_set(GM_PASS); }
GM_HLE_INT (FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi, A(0) + CS_REQ, 64) { cs_request(GM_PASS); }
GM_HLE_VOID(fn_80101720, 0, 0) { gmb_sinit36(GM_PASS, 0x80101720u, CS_STATIC, 0x8042D110u, 0x80101790u, 0x80373D50u, CS_STATIC_P); }
GM_HLE_VOID(fn_80101790, 0, 0) { gmb_sdtor36(GM_PASS, CS_STATIC); }
GM_HLE_VOID(fn_80102660, WM_WORDS + 4 * A(1), 4)        { wm_word_set(GM_PASS); }
GM_HLE_VOID(fn_80102670, A(1), 6)                       { wm_cs_name(GM_PASS); }
GM_HLE_VOID(setNextWorldScene__9dScWMap_cFUcUcUc, 0, 0)  { wm_setNextWorldScene(GM_PASS); }
GM_HLE_VOID(_Z20SetSomeConditionShitiij, COURSE_TYPES, 1680) { wm_type_or(GM_PASS, 1); }
GM_HLE_VOID(fn_80102700, COURSE_TYPES, 1680)            { wm_type_or(GM_PASS, 0); }
GM_HLE_VOID(fn_80102730, WM_WORDS_2 + 4 * A(0), 4)      { wm_word2_set(GM_PASS); }
GM_HLE_INT (IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e, 0, 0) { wm_IsCourseType(GM_PASS); }
GM_HLE_VOID(fn_80102790, WM_B_58, 6, WM_B_45, 2)        { wm_reset(GM_PASS); }
GM_HLE_VOID(fn_801027C0, WM_STAR_FLAG_B, 2)             { wm_clear_flags(GM_PASS); }
GM_HLE_INT (fn_80102A40, 0, 0)                          {
    R(4) = gm_u32(INFO_P); R(5) = SCENE_PACK_X; R(3) = gm_u32(R(4) + INFO_WORLD); R(4) = gm_u32(R(4) + INFO_SCENE);
    hle_fn_80102A60(ctx, base);
}
GM_HLE_INT (fn_80102A60, 0, 0)                          { wm_pack(GM_PASS); }
GM_HLE_VOID(fn_80102A80, WM_B_58, 1)                    { wb_selftest(GM_PASS); wm_load(GM_PASS); }
GM_HLE_VOID(fn_80102C10, 0, 0) { gmb_sinit36(GM_PASS, 0x80102C10u, WM_STATIC, 0x8042D150u, 0x80102C80u, 0x803741E0u, WM_STATIC_P); }
GM_HLE_VOID(fn_80102C80, 0, 0) { gmb_sdtor36(GM_PASS, WM_STATIC); }
GM_HLE_INT (fn_80102CA0, A(0), 28)                      { bs_execute(GM_PASS); }
GM_HLE_VOID(getAnmRate__12dWmBgmSync_cFf, 0, 0)         { bs_getAnmRate(GM_PASS); }
GM_HLE_VOID(fn_80102E00, 0, 0)                          { bs_frames(GM_PASS); }
GM_HLE_VOID(fn_80102E80, 0, 0) { gmb_sinit36(GM_PASS, 0x80102E80u, BS_STATIC, 0x8042D180u, 0x80102EF0u, 0x803748D0u, BS_STATIC_P); }
GM_HLE_VOID(fn_80102EF0, 0, 0) { gmb_sdtor36(GM_PASS, BS_STATIC); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmscene)
   The cut table lookups and the requests on a scratch manager, the course types' queries and
   setters (the edit byte at random), the scene parameter's packing, the reset bytes. */
#define WB_SCRATCH 0x80380000u
static const gm_test_t wb_tests[] = {
    GM_TEST(fn_801015A0, 0, ""), GM_TEST(GetCutName__11dCsSeqMng_cFv, 0, ""), GM_TEST(fn_80101630, 0, ""),
    GM_TEST(fn_80101670, 0, ""), GM_TEST(fn_80101690, 0, "rrrr"),
    GM_TEST(FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi, 0, "rrrr"),
    GM_TEST(IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e, 0, "!wcm"),
    GM_TEST(_Z20SetSomeConditionShitiij, 0, "!wCm"), GM_TEST(fn_80102700, 0, "!wCm"),
    GM_TEST(fn_80102A60, 0, "!wsv"), GM_TEST(fn_80102790, 0, "!"),
};
static void wb_randomize(GM_CTX, int round) {
    for (uint32_t a = 0; a < 512; a += 4) gm_set_u32(WB_SCRATCH + a, gm_rand());
    gm_set_u32(WB_SCRATCH + CS_SEQ, gm_rand() % 4 ? gm_rand() % 6 : 0xFFFFFFFFu);   /* (the sequences' tables: 0-5 in range) */
    gm_set_u32(WB_SCRATCH + CS_CUT, gm_rand() % 4);
    for (uint32_t i = 0; i < CS_REQS; i++) gm_set_u32(WB_SCRATCH + CS_REQ + 16 * i, gm_rand() % 3 ? gm_rand() % 8 : 0xFFFFFFFFu);
    gm_set_u8(WM_EDIT, (uint8_t)(gm_rand() % 2));
    (void)round;
}
static uint32_t wb_arg(char k) {
    if (k == 'w') return gm_rand() % 9;
    if (k == 'c') return gm_rand() % 48;        /* (also past the 42) */
    if (k == 'C') return gm_rand() % COURSES;
    if (k == 'm') return 1u << (gm_rand() % 8);
    if (k == 's') return gm_rand() % 16;
    if (k == 'v') return gm_rand() % 8;
    if (k == 'r') return gm_rand();
    return 0xDEADBEEFu;
}
static void wb_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmscene")) return;
    const gptr r[] = { WB_SCRATCH, 512, COURSE_TYPES, 1680, WM_EDIT, 1, WM_B_58, 6, WM_B_45, 2 };
    const gm_selftest_t t = { "wmscene", wb_tests, (int)(sizeof wb_tests / sizeof *wb_tests), 300, r, 5, wb_randomize, wb_arg };
    static uint8_t stack[0x4000];               /* (the dead stack below too: the game reads old locals) */
    const gptr lo = R(1) - sizeof stack;
    memcpy(stack, G(lo), sizeof stack);
    gm_selftest(GM_PASS, &t);
    memcpy(G(lo), stack, sizeof stack);
}
