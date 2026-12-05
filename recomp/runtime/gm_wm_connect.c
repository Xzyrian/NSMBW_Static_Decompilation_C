/* gm_wm_connect.c - the world map's point graph dWmConnect_c (d_wm_connect.cpp, 0x800F2AF0-0x800F345C,
 * and d_wm_actor.cpp's static destroy 0x800F2AD0 before it) and the enemies' path along it
 * dWmEnPath_c (d_wm_en_path.cpp, 0x800F6F40-0x800F7400): the
 * game's own classes (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6). Their functions were in
 * gm_wmc_worldmap.c (the transliteration) and moved here.
 *
 * dWmConnect_c (0x3F08 bytes, the map's model data read into points): 192 points of 84 bytes
 * from + 4; a point has its name, its six neighbours (point pointers, 0: none) and its index.
 * Built from the map's dCsvData_c and model (create): the points by name and position, linked to
 * their neighbours by the sub-routes (the slot by the direction), each link's route action, each
 * point's course number and whether the walk stops there. (The construction, 0x800F2AF0-0x800F32E0,
 * came in wm-connect-2; it was mechanically converted from the recompiled bodies by a script
 * and then named; wm-restructure turned its branches into loops / if-else - no gotos remain.)
 *
 * dWmEnPath_c (1,300 bytes, a world-map enemy's path, dWmEnemy_c + 0x...): up to 64 path points
 * of 20 bytes (a name, its index on the path, its point's index in dWmConnect_c, the next and the
 * previous path point), the current one, the direction (twice) and "advance".
 * Names from NSMBW-Decomp (d_wm_en_path.cpp, d_wm_connect.hpp), otherwise "(by use)".
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_unit.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dWmConnect_c */
#define CN_SIZE             0x3F08
#define CN_POINTS           192
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))
#define STFS(a, n)  stfs(base, (a), F(n))
#define F(n)        ctx->f[n].d
#define FU(n)       ctx->f[n].u
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))
#define CN_PT_SIZE          84
#define CN_PT_FIRST         4           /* the first point (Point_s *) */
#define CN_PT_INDEX         80          /* s32: the point's index (from the object + 84 x k) */
#define PT_NAME             4           /* (from the Point_s *: the name) */
#define PT_LINK             24          /* Point_s * [6]: the neighbours (by use) */
#define PT_LINKS            6
#define CN_PT_ACTION        52          /* (from the entry: the links' route actions [6], -1) */
#define CN_PT_COURSE        76          /* (from the entry: the course number) */
#define CN_PT_STOP          84          /* (from the entry: whether the walk stops at it) */
#define CN_PT_NAME          8           /* (from the entry: the name) */
#define CN_E_POS            16          /* (from the entry: the position) */
#define CN_E_LINK           28          /* (from the entry: the neighbours) */
#define CN_WORLD            16132       /* (the world, from the CSV data) */
#define PT_NAME_LEN         5
#define PT_POS              12          /* (from the Point_s *) */
#define PT_ACTION           48
#define PT_COURSE           72
#define PT_INDEX            76
#define F_LINK_AXIS         0x8042CF48u /* 3.0f (r2 - 24888): the axis tolerance of a link */
#define F_ZERO              0x8042CF4Cu /* 0.0f */
#define CV_WORLD            4           /* (dCsvData_c) */
#define CV_POINT_NUM        12
#define CV_SUBROUTE_NUM     16
#define CH_K                75          /* 'K': a key point */
#define COURSE_TYPE_2       2           /* (dWmLib's course type of a point that never stops the walk) */
#define PF_STOP             0x2u        /* dCsvData_c::PointFlag_e */
#define PF_DOKAN            0x400u
#define PF_SWITCH           0x800u
#define EF_TRAP1            0x400u      /* dCsvData_c::EnemyFlag_e */
#define EF_TRAP2            0x800u
/* d_wm_actor.cpp's static object (its destroy is in this range) */
#define WA_STATIC           0x8031BC38u
/* the unit's static object */
#define CN_STATIC           0x8031BCC0u
#define CN_STATIC_REC       0x80373CC0u
#define CN_STATIC_P         0x8042A130u /* (r13 - 21840) */
#define CN_STATIC_DTOR      0x800F3440u
#define OBJ_INIT_12         0x8042CF6Cu /* (r2 - 24852) */
#define OBJ_INIT_G          0x8042CF84u /* (r2 - 24828) */
static const uint32_t cn_static_f[3] = { 0x8042CF50u, 0x8042CF54u, 0x8042CF58u };   /* (r2 - 24880 ..) */

/* ---- dWmEnPath_c */
#define EP_SIZE             1300
#define EP_VTABLE           0x8031BEC8u
#define EP_POINTS           4           /* dWmPathPoint_s [64] */
#define EP_POINT_MAX        64
#define EP_PT_SIZE          20
#define PP_NAME             0           /* const char *mpName */
#define PP_INDEX            4           /* int mIndex (on the path) */
#define PP_POINT            8           /* int mPointIndex (dWmConnect_c's) */
#define PP_NEXT             12          /* dWmPathPoint_s *mpNext */
#define PP_PREV             16          /* dWmPathPoint_s *mpPrev */
#define EP_CURRENT          1284        /* dWmPathPoint_s *mpCurrentPoint */
#define EP_DIR1             1288        /* PATH_DIRECTION_e mDir1 (0 normal, 1 reverse) */
#define EP_DIR2             1292
#define EP_ADVANCE          1296        /* bool mAdvancePoint */
#define PATH_DIR_NORMAL     0
#define PATH_DIR_REVERSE    1
#define EP_CTOR_ROUND       8           /* (the constructor's loop: 8 points a round) */
#define EP_IN_ROUND         8           /* (isPointIn's: 8 a round, r5 += 7) */

/* ================================================================== dWmConnect_c */
/* 0x800F2AF0 (by use): a point set - its name (5), position and index */
static void pt_set(GM_CTX) {
    I2_FN(0x800F2AF0u);
    gptr sp = gm_frame_sp;
    R(31) = R(6);
    R(30) = R(5);
    R(5) = PT_NAME_LEN;
    R(29) = R(3);
    R(3) = R(3) + PT_NAME;
    BL(0x800F2B20u, strncpy_802E19F8);
    LFS(0, R(30) + 0);
    STFS(R(29) + PT_POS, 0);
    LFS(0, R(30) + 4);
    STFS(R(29) + PT_POS + 4, 0);
    LFS(0, R(30) + 8);
    STFS(R(29) + PT_POS + 8, 0);
    gm_set_u32(R(29) + PT_INDEX, R(31));
    return;
}
/* 0x800F2B60 (by use): a point cleared - no name, no neighbours, no actions (-1), no course, no index */
static void pt_clear(GM_CTX) {
    R(4) = 0;
    R(0) = -1;
    gm_set_u8(R(3) + 4, (uint8_t)R(4));
    gm_set_u8(R(3) + 5, (uint8_t)R(4));
    gm_set_u8(R(3) + 6, (uint8_t)R(4));
    gm_set_u8(R(3) + 7, (uint8_t)R(4));
    gm_set_u8(R(3) + 8, (uint8_t)R(4));
    gm_set_u32(R(3) + PT_LINK, R(4));
    gm_set_u32(R(3) + PT_ACTION, R(0));
    gm_set_u32(R(3) + 28, R(4));
    gm_set_u32(R(3) + 52, R(0));
    gm_set_u32(R(3) + 32, R(4));
    gm_set_u32(R(3) + 56, R(0));
    gm_set_u32(R(3) + 36, R(4));
    gm_set_u32(R(3) + 60, R(0));
    gm_set_u32(R(3) + 40, R(4));
    gm_set_u32(R(3) + 64, R(0));
    gm_set_u32(R(3) + 44, R(4));
    gm_set_u32(R(3) + 68, R(0));
    gm_set_u32(R(3) + PT_COURSE, R(0));
    gm_set_u32(R(3) + PT_INDEX, R(0));
    return;
}
/* 0x800F2BC0 (by use): the points from the CSV data and the map model: each one's name, its node's position, its index, and whether the walk stops there (+ 80: a 'K' key point, or by its course type / point flags) */
static void cn_readPoints(GM_CTX) {
    I2_FN(0x800F2BC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(25) = R(5);
    R(23) = R(3);
    R(24) = R(4);
    R(3) = R(25);
    BL(0x800F2BE8u, hle_fn_80168400);
    R(29) = R(3);
    R(28) = R(23) + CN_PT_FIRST;
    R(27) = 0;
    R(31) = 1;
    R(30) = 0;
    for (;;) {
        R(0) = gm_u32(R(24) + CV_POINT_NUM);
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        gm_set_u32(sp + 8, R(29));                  /* (the model, a local the node lookup takes by address) */
        R(3) = R(24);
        R(4) = R(27);
        BL(0x800F2C10u, hle_fn_800F56B0);
        R(4) = R(3);
        R(3) = sp + 8;
        BL(0x800F2C1Cu, hle_fn_80164F00);
        R(4) = R(3);
        R(3) = R(25);
        R(5) = sp + 12;
        BL(0x800F2C2Cu, hle_fn_80168230);
        R(3) = R(24);
        R(4) = R(27);
        BL(0x800F2C38u, hle_fn_800F56B0);
        R(26) = R(3);
        R(3) = R(28);
        R(4) = R(26);
        R(6) = R(27);
        R(5) = sp + 12;
        BL(0x800F2C50u, hle_fn_800F2AF0);
        R(0) = gm_u8(R(26) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), CH_K);
        int skip_2 = 0;
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(23) + CN_PT_STOP, R(31));
            skip_2 = 1;
        }
        if (!skip_2) {
            R(3) = R(26);
            BL(0x800F2C6Cu, hle_fn_800F9970);
            cr_cmp_s(ctx, 0, (int32_t)R(3), COURSE_TYPE_2);
            int skip_1 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26);
                BL(0x800F2C7Cu, hle_GetCourseNoFromPointName__6dWmLibFPCc);
                if (CMPS(R(3), 0) < 0) {
                    R(3) = R(24);
                    R(4) = R(27);
                    R(5) = PF_STOP;
                    BL(0x800F2C94u, hle_fn_800F57A0);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(24);
                        R(4) = R(27);
                        R(5) = PF_DOKAN;
                        BL(0x800F2CACu, hle_fn_800F57A0);
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(24);
                            R(4) = R(27);
                            R(5) = EF_TRAP1;
                            BL(0x800F2CC4u, hle_fn_800F57C0);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = R(24);
                                R(4) = R(27);
                                R(5) = EF_TRAP2;
                                BL(0x800F2CDCu, hle_fn_800F57C0);
                                if (CMPS(R(3), 0) == 0) {
                                    R(3) = R(24);
                                    R(4) = R(27);
                                    R(5) = PF_SWITCH;
                                    BL(0x800F2CF4u, hle_fn_800F57A0);
                                    if (CMPS(R(3), 0) == 0) skip_1 = 1;
                                }
                            }
                        }
                    }
                }
            }
            if (!skip_1) {
                gm_set_u32(R(23) + CN_PT_STOP, R(30));
                skip_2 = 1;
            }
            if (!skip_2) {
                gm_set_u32(R(23) + CN_PT_STOP, R(31));
            }
        }
        R(28) = R(28) + CN_PT_SIZE;
        R(23) = R(23) + CN_PT_SIZE;
        R(27) = R(27) + 1;
    }
    R(11) = sp + 64;
    return;
}
/* 0x800F2D40 (by use): create(csv, model) - the world, the points cleared, read, their courses, linked by the routes, the links' actions */
static void cn_create(GM_CTX) {
    I2_FN(0x800F2D40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(4) + CV_WORLD);
    R(27) = R(3);
    gm_set_u32(R(3) + CN_WORLD, R(0));
    R(28) = R(4);
    R(29) = R(5);
    R(31) = R(3) + CN_PT_FIRST;
    R(30) = 0;
    for (;;) {
        R(3) = R(31);
        BL(0x800F2D78u, hle_fn_800F2B60);
        R(30) = R(30) + 1;
        R(31) = R(31) + CN_PT_SIZE;
        if (CMPS(R(30), CN_POINTS) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    BL(0x800F2D98u, hle_fn_800F2BC0);
    R(30) = 0;
    for (;;) {
        R(3) = R(27);
        R(4) = R(30);
        BL(0x800F2DA8u, hle_fn_800F3190);
        R(30) = R(30) + 1;
        if (CMPS(R(30), CN_POINTS) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(27);
    R(4) = R(28);
    BL(0x800F2DC0u, hle_fn_800F2DF0);
    R(3) = R(27);
    R(4) = R(28);
    BL(0x800F2DCCu, hle_fn_800F30C0);
    R(11) = sp + 32;
    return;
}
/* 0x800F2DF0 (by use): each sub-route links its start and end points */
static void cn_linkRoutes(GM_CTX) {
    I2_FN(0x800F2DF0u);
    gptr sp = gm_frame_sp;
    R(30) = 0;
    R(29) = R(4);
    R(28) = R(3);
    for (;;) {
        R(0) = gm_u32(R(29) + CV_SUBROUTE_NUM);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(30);
        BL(0x800F2E28u, hle_fn_800F5830);
        R(4) = sp + 16;
        BL(0x800F2E30u, hle_GetStartPointNameFromRouteName__6dWmLibFPCcPc);
        R(3) = R(29);
        R(4) = R(30);
        BL(0x800F2E3Cu, hle_fn_800F5830);
        R(4) = sp + 8;
        BL(0x800F2E44u, hle_GetEndPointNameFromRouteName__6dWmLibFPCcPc);
        R(0) = gm_u8(sp + 16);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(4) = sp + 8;
            BL(0x800F2E5Cu, hle_fn_800F2EB0);
            R(31) = R(3);
            R(3) = R(28);
            R(4) = sp + 16;
            BL(0x800F2E6Cu, hle_fn_800F2EB0);
            R(4) = R(3);
            R(3) = R(28);
            R(5) = R(31);
            BL(0x800F2E7Cu, hle_fn_800F2F20);
        }
        R(30) = R(30) + 1;
    }
    return;
}
/* 0x800F2EB0 (by use): a point's index by name, -1 */
static void cn_GetIndexFromName(GM_CTX) {
    I2_FN(0x800F2EB0u);
    gptr sp = gm_frame_sp;
    R(31) = R(3) + CN_PT_FIRST;
    R(30) = 0;
    R(29) = R(4);
    for (;;) {
        R(4) = R(29);
        R(3) = R(31) + PT_NAME;
        BL(0x800F2EE0u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
        } else {
            R(30) = R(30) + 1;
            R(31) = R(31) + CN_PT_SIZE;
            if (CMPS(R(30), CN_POINTS) < 0) { GM_LOOP(); continue; }
            R(3) = -1;
        }
        return;
    }
}
/* 0x800F2F20 (by use): link points a and b (indices) as neighbours, the slot by their relative direction: the axis along which they differ (the others within 3), which way */
static void cn_linkPoints(GM_CTX) {
    R(8) = ((int32_t)R(5) * CN_PT_SIZE);
    LFS(0, F_LINK_AXIS);
    R(5) = R(3) + R(8);
    R(0) = ((int32_t)R(4) * CN_PT_SIZE);
    LFS(3, R(5) + CN_E_POS);
    LFS(1, R(5) + CN_E_POS + 8);
    R(6) = R(5) + CN_PT_FIRST;
    R(4) = R(3) + R(0);
    LFS(4, R(4) + CN_E_POS);
    R(7) = R(4) + CN_PT_FIRST;
    LFS(2, R(4) + CN_E_POS + 8);
    FS(5, F(4) - F(3));
    LFS(4, R(4) + CN_E_POS + 4);
    FS(6, F(2) - F(1));
    LFS(3, R(5) + CN_E_POS + 4);
    FU(1) = FU(5) & ~0x8000000000000000ull;
    FS(2, F(4) - F(3));
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(9) = ctx->cr;
    FU(1) = FU(6) & ~0x8000000000000000ull;
    R(9) = rotl32(R(9), 1) & 0x1u;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(10) = ctx->cr;
    cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
    R(10) = rotl32(R(10), 1) & 0x1u;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(10), 0) != 0) {
            LFS(0, F_ZERO);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 1)) {
                gm_set_u32(R(4) + CN_E_LINK + 4, R(6));
                gm_set_u32(R(5) + CN_E_LINK + 0, R(7));
                R(3) = 1;
                return;
            }
            gm_set_u32(R(5) + CN_E_LINK + 4, R(7));
            gm_set_u32(R(4) + CN_E_LINK + 0, R(6));
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(9), 0) != 0) {
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(6), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = R(3) + R(0);
            R(3) = R(3) + R(8);
            gm_set_u32(R(4) + CN_E_LINK + 12, R(6));
            gm_set_u32(R(3) + CN_E_LINK + 8, R(7));
            R(3) = 1;
            return;
        }
        R(4) = R(3) + R(8);
        R(3) = R(3) + R(0);
        gm_set_u32(R(4) + CN_E_LINK + 12, R(7));
        gm_set_u32(R(3) + CN_E_LINK + 8, R(6));
        R(3) = 1;
        return;
    }
    if (CMPS(R(10), 0) != 0) {
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(5), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = R(3) + R(0);
            R(3) = R(3) + R(8);
            gm_set_u32(R(4) + CN_E_LINK + 16, R(6));
            gm_set_u32(R(3) + CN_E_LINK + 20, R(7));
            R(3) = 1;
            return;
        }
        R(4) = R(3) + R(8);
        R(3) = R(3) + R(0);
        gm_set_u32(R(4) + CN_E_LINK + 16, R(7));
        gm_set_u32(R(3) + CN_E_LINK + 20, R(6));
        R(3) = 1;
        return;
    }
    FU(1) = FU(6) & ~0x8000000000000000ull;
    LFS(0, F_LINK_AXIS);
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(6), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = R(3) + R(0);
            R(3) = R(3) + R(8);
            gm_set_u32(R(4) + CN_E_LINK + 12, R(6));
            gm_set_u32(R(3) + CN_E_LINK + 8, R(7));
            R(3) = 1;
            return;
        }
        R(4) = R(3) + R(8);
        R(3) = R(3) + R(0);
        gm_set_u32(R(4) + CN_E_LINK + 12, R(7));
        gm_set_u32(R(3) + CN_E_LINK + 8, R(6));
        R(3) = 1;
        return;
    }
    LFS(0, F_ZERO);
    cr_fcmp(ctx, 0, F(5), F(0));
    if (CR_BIT(ctx, 1)) {
        R(4) = R(3) + R(0);
        R(3) = R(3) + R(8);
        gm_set_u32(R(4) + CN_E_LINK + 16, R(6));
        gm_set_u32(R(3) + CN_E_LINK + 20, R(7));
        R(3) = 1;
        return;
    }
    R(4) = R(3) + R(8);
    R(3) = R(3) + R(0);
    gm_set_u32(R(4) + CN_E_LINK + 16, R(7));
    gm_set_u32(R(3) + CN_E_LINK + 20, R(6));
    R(3) = 1;
    return;
}
/* 0x800F30C0 (by use): each link's action - the route between the two points (either way) by name */
static void cn_setLinkActions(GM_CTX) {
    I2_FN(0x800F30C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(28) = R(3);
    R(24) = R(4);
    R(29) = R(3) + CN_PT_FIRST;
    R(26) = 0;
    for (;;) {
        R(27) = R(28);
        R(25) = 0;
        for (;;) {
            R(3) = R(29);
            R(4) = R(25);
            BL(0x800F30F8u, hle_fn_800F33C0);
            if (CMPS(R(3), 0) != 0) {
                R(30) = R(3) + PT_NAME;
                R(31) = R(29) + PT_NAME;
                R(4) = R(31);
                R(3) = sp + 8;
                R(5) = R(30);
                BL(0x800F3118u, hle_fn_800F9310);
                R(3) = R(24);
                R(4) = sp + 8;
                BL(0x800F3124u, hle_fn_800F5310);
                if (CMPS(R(3), -1) == 0) {
                    R(4) = R(30);
                    R(5) = R(31);
                    R(3) = sp + 8;
                    BL(0x800F313Cu, hle_fn_800F9310);
                    R(3) = R(24);
                    R(4) = sp + 8;
                    BL(0x800F3148u, hle_fn_800F5310);
                }
                gm_set_u32(R(27) + CN_PT_ACTION, R(3));
            }
            R(25) = R(25) + 1;
            R(27) = R(27) + 4;
            if (CMPS(R(25), 6) >= 0) break;
            GM_LOOP();
        }
        R(26) = R(26) + 1;
        R(28) = R(28) + CN_PT_SIZE;
        cr_cmp_s(ctx, 0, (int32_t)R(26), CN_POINTS);
        R(29) = R(29) + CN_PT_SIZE;
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 80;
    return;
}
/* 0x800F3190 (by use): point i's course number from its name */
static void cn_setCourseNo(GM_CTX) {
    I2_FN(0x800F3190u);
    gptr sp = gm_frame_sp;
    R(31) = ((int32_t)R(4) * CN_PT_SIZE);
    R(30) = R(3);
    R(3) = R(3) + R(31);
    R(3) = R(3) + CN_PT_NAME;
    BL(0x800F31B8u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
    R(4) = R(30) + R(31);
    gm_set_u32(R(4) + CN_PT_COURSE, R(3));
    return;
}
/* 0x800F31E0 (by use): a point's course number by name, -1 */
static void cn_GetCourseNoFromName(GM_CTX) {
    I2_FN(0x800F31E0u);
    gptr sp = gm_frame_sp;
    R(31) = R(3) + CN_PT_FIRST;
    R(30) = 0;
    R(29) = R(4);
    R(28) = R(3);
    for (;;) {
        R(4) = R(29);
        R(3) = R(31) + PT_NAME;
        BL(0x800F3218u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(0) = ((int32_t)R(30) * CN_PT_SIZE);
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + CN_PT_COURSE);
        } else {
            R(30) = R(30) + 1;
            R(31) = R(31) + CN_PT_SIZE;
            if (CMPS(R(30), CN_POINTS) < 0) { GM_LOOP(); continue; }
            R(3) = -1;
        }
        return;
    }
}
/* 0x800F3270 (by use): a named point's neighbour k, 0 */
static void cn_GetLink(GM_CTX) {
    I2_FN(0x800F3270u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(27) = R(3);
    R(28) = R(4);
    R(29) = R(5);
    R(31) = R(3) + CN_PT_FIRST;
    R(30) = 0;
    for (;;) {
        R(4) = R(28);
        R(3) = R(31) + PT_NAME;
        BL(0x800F32A4u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(0) = ((int32_t)R(30) * CN_PT_SIZE);
            R(4) = R(29);
            R(3) = R(27) + R(0);
            R(3) = R(3) + CN_PT_FIRST;
            BL(0x800F32C0u, hle_fn_800F33C0);
        } else {
            R(30) = R(30) + 1;
            R(31) = R(31) + CN_PT_SIZE;
            if (CMPS(R(30), CN_POINTS) < 0) { GM_LOOP(); continue; }
            R(3) = 0;
        }
        R(11) = sp + 32;
        return;
    }
}
/* 0x800F32F0 GetPointFromIndex(int): the point whose index is i, 0 if none */
static void cn_GetPointFromIndex(GM_CTX) {
    R(0) = CN_POINTS; R(5) = R(3); R(6) = 0; ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + CN_PT_INDEX);
        if (CMPS(R(4), R(0)) == 0) {
            R(0) = (uint32_t)((int32_t)R(6) * CN_PT_SIZE); R(3) += R(0); R(3) += CN_PT_FIRST;
            return;
        }
        R(5) += CN_PT_SIZE; R(6) += 1;
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
    R(3) = 0;
}
/* 0x800F33C0 (by use): a point's neighbour k */
static void cn_link(GM_CTX) {
    R(0) = i2_rotl(R(4), 2) & 0xFFFFFFFCu; R(3) += R(0); R(3) = gm_u32(R(3) + PT_LINK);
}
/* 0x800F3330 (by use): which neighbour of point a point b is (0-5; 6: none) */
static void cn_link_to(GM_CTX) {
    I2_FN(0x800F3330u);
    NV_R(31, R(3)); NV_R(29, R(5));
    BL(0x800F3354u, hle_GetPointFromIndex__12dWmConnect_cFi);
    NV_R(30, R(3)); R(3) = R(31); R(4) = R(29);
    BL(0x800F3364u, hle_GetPointFromIndex__12dWmConnect_cFi);
    NV_R(31, R(3)); NV_R(29, 0);
    for (;;) {
        R(3) = R(30); R(4) = R(29);
        BL(0x800F3378u, hle_fn_800F33C0);
        if (CMPS(R(3), 0) != 0 && CMPU(R(3), R(31)) == 0) { R(3) = R(29); return; }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), PT_LINKS) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(3) = PT_LINKS;
}
/* 0x800F33D0: the unit's static object */
static void cn_sinit(GM_CTX) {
    I2_FN(0x800F33D0u);
    wmu_sinit(ctx, base, gm_frame_sp, CN_STATIC, gm_u32(OBJ_INIT_12), cn_static_f, CN_STATIC_DTOR,
              CN_STATIC_REC, 0x800F3428u, gm_u32(OBJ_INIT_G), CN_STATIC_P);
}

/* ================================================================== dWmEnPath_c */
/* 0x800F6F40 dWmEnPath_c(): no path (64 points, eight a round), advance */
static void ep_ctor(GM_CTX) {
    R(4) = EP_VTABLE; R(0) = EP_POINT_MAX / EP_CTOR_ROUND; R(5) = 0;
    gm_set_u32(R(3), R(4)); R(6) = R(3); R(4) = 0xFFFFFFFFu;
    gm_set_u32(R(3) + EP_CURRENT, R(5)); ctx->ctr = R(0);
    for (;;) {
        for (uint32_t k = 0; k < EP_CTOR_ROUND; k++) {
            const gptr p = R(6) + EP_POINTS + EP_PT_SIZE * k;
            gm_set_u32(p + PP_NAME, R(5)); gm_set_u32(p + PP_POINT, R(4)); gm_set_u32(p + PP_INDEX, R(4));
            gm_set_u32(p + PP_PREV, R(5)); gm_set_u32(p + PP_NEXT, R(5));
        }
        R(6) += EP_CTOR_ROUND * EP_PT_SIZE;
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
    R(0) = 1; gm_set_u8(R(3) + EP_ADVANCE, (uint8_t)R(0));
}
/* 0x800F7020 ~dWmEnPath_c() (deleting) */
static void ep_dtor(GM_CTX) {
    I2_FN(0x800F7020u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none && CMPS(R(4), 0) > 0) BL(0x800F7048u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x800F7060 init(names, count, connect, cyclic, dir): the path's points linked (in a ring if
   cyclic), each found by name among the connect's points, the first one current */
static void ep_init(GM_CTX) {
    I2_FN(0x800F7060u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5) - 1); NV_R(21, R(3)); R(0) = (uint32_t)((int32_t)R(30) * EP_PT_SIZE);
    NV_R(29, R(4)); NV_R(22, R(5)); NV_R(23, R(6)); R(3) += R(0); NV_R(24, R(7)); NV_R(25, R(8));
    NV_R(28, R(21)); NV_R(27, R(3) + EP_POINTS); NV_R(26, 0); NV_R(31, 0);
    while (CMPS(R(26), R(22)) < 0) {            /* (each name; r28 the path point) */
        GM_LOOP();
        R(0) = gm_u32(R(29));
        const int first = CMPS(R(26), 0) == 0;
        gm_set_u32(R(28) + EP_POINTS + PP_NAME, R(0)); gm_set_u32(R(28) + EP_POINTS + PP_INDEX, R(26));
        if (first) {                            /* (the previous: the last one if cyclic) */
            gm_set_u32(R(28) + EP_POINTS + PP_PREV, CMPS(R(24), 0) != 0 ? R(27) : R(31));
        } else {
            R(0) = R(26) - 1; R(0) = (uint32_t)((int32_t)R(0) * EP_PT_SIZE); R(3) = R(21) + R(0);
            R(0) = R(3) + EP_POINTS; gm_set_u32(R(28) + EP_POINTS + PP_PREV, R(0));
        }
        if (CMPS(R(26), R(30)) == 0) {          /* (the next: the first one if cyclic) */
            if (CMPS(R(24), 0) != 0) { R(0) = R(21) + EP_POINTS; gm_set_u32(R(28) + EP_POINTS + PP_NEXT, R(0)); }
            else gm_set_u32(R(28) + EP_POINTS + PP_NEXT, R(31));
        } else {
            R(0) = R(26) + 1; R(0) = (uint32_t)((int32_t)R(0) * EP_PT_SIZE); R(3) = R(21) + R(0);
            R(0) = R(3) + EP_POINTS; gm_set_u32(R(28) + EP_POINTS + PP_NEXT, R(0));
        }
        NV_R(20, 0);
        for (;;) {                              /* (the point by its name: no end test) */
            R(3) = R(23); R(4) = R(20);
            BL(0x800F7134u, hle_GetPointFromIndex__12dWmConnect_cFi);
            R(4) = R(3); R(3) = gm_u32(R(29)); R(4) += PT_NAME;
            BL(0x800F7144u, hle_strcmp);
            if (CMPS(R(3), 0) == 0) { gm_set_u32(R(28) + EP_POINTS + PP_POINT, R(20)); break; }
            NV_R(20, R(20) + 1);
            GM_LOOP();
        }
        NV_R(29, R(29) + 4); NV_R(28, R(28) + EP_PT_SIZE); NV_R(26, R(26) + 1);
    }
    R(3) = R(21); R(4) = 0;
    BL(0x800F717Cu, hle_fn_800F71A0);
    gm_set_u32(R(21) + EP_DIR1, R(25));
    R(11) = sp + 64;                            /* (the epilogue's _restgpr) */
    R(3) = 1;
    gm_set_u32(R(21) + EP_DIR2, R(25));
}
/* 0x800F71A0 SetStartPoint(int) */
static void ep_SetStartPoint(GM_CTX) {
    R(0) = (uint32_t)((int32_t)R(4) * EP_PT_SIZE); R(4) = R(3) + R(0); R(0) = R(4) + EP_POINTS;
    gm_set_u32(R(3) + EP_CURRENT, R(0));
}
/* 0x800F71C0 GetNextPointIdx(): the next point's dWmConnect_c index */
static void ep_GetNextPointIdx(GM_CTX) {
    I2_FN(0x800F71C0u);
    R(4) = 0;
    BL(0x800F71D4u, hle_fn_800F7270);
    R(3) = gm_u32(R(3) + PP_POINT);
}
/* 0x800F71F0 GetPathPointNo(const char *): a name's place on the path, -1 */
static void ep_GetPathPointNo(GM_CTX) {
    I2_FN(0x800F71F0u);
    NV_R(31, R(3)); NV_R(30, 0); NV_R(29, R(4));
    for (;;) {
        R(3) = gm_u32(R(31) + EP_POINTS + PP_NAME); R(4) = R(29);
        BL(0x800F7220u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) { R(3) = R(30); return; }
        R(0) = gm_u32(R(31) + EP_POINTS + PP_NEXT);
        if (CMPS(R(0), 0) == 0) break;
        NV_R(30, R(30) + 1); NV_R(31, R(31) + EP_PT_SIZE);
        if (CMPS(R(30), EP_POINT_MAX) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(3) = 0xFFFFFFFFu;
}
/* 0x800F7270 GetNextPointInfo(bool updateDirection): the next path point (turning at an end) */
static void ep_GetNextPointInfo(GM_CTX) {
    R(0) = gm_u8(R(3) + EP_ADVANCE);
    if (CMPS(R(0), 0) == 0) { R(3) = gm_u32(R(3) + EP_CURRENT); return; }
    R(0) = gm_u32(R(3) + EP_DIR1); R(6) = 0;
    if (CMPS(R(0), PATH_DIR_NORMAL) == 0) {
        R(5) = gm_u32(R(3) + EP_CURRENT); R(6) = gm_u32(R(5) + PP_NEXT);
        if (CMPS(R(6), 0) == 0) {
            const int upd = CMPS(R(4), 0) != 0;
            R(6) = gm_u32(R(5) + PP_PREV);
            if (upd) { R(0) = PATH_DIR_REVERSE; gm_set_u32(R(3) + EP_DIR1, R(0)); }
        }
    } else if (CMPS(R(0), PATH_DIR_REVERSE) == 0) {
        R(5) = gm_u32(R(3) + EP_CURRENT); R(6) = gm_u32(R(5) + PP_PREV);
        if (CMPS(R(6), 0) == 0) {
            const int upd = CMPS(R(4), 0) != 0;
            R(6) = gm_u32(R(5) + PP_NEXT);
            if (upd) { R(0) = PATH_DIR_NORMAL; gm_set_u32(R(3) + EP_DIR1, R(0)); }
        }
    }
    R(3) = R(6);
}
/* 0x800F72F0 UpdatePoint(): the next point current */
static void ep_UpdatePoint(GM_CTX) {
    I2_FN(0x800F72F0u);
    R(4) = 1; NV_R(31, R(3));
    BL(0x800F730Cu, hle_fn_800F7270);
    gm_set_u32(R(31) + EP_CURRENT, R(3));
}
/* 0x800F7330 isPointIn(int): whether a dWmConnect_c point is on the path (eight a round) */
static void ep_isPointIn(GM_CTX) {
    R(0) = EP_POINT_MAX / EP_IN_ROUND; R(5) = 0; ctx->ctr = R(0);
    for (;;) {
        for (uint32_t k = 0; k < EP_IN_ROUND; k++) {
            R(0) = gm_u32(R(3) + EP_POINTS + PP_POINT + EP_PT_SIZE * k);
            if (CMPS(R(4), R(0)) == 0) { R(3) = 1; return; }
        }
        R(3) += EP_IN_ROUND * EP_PT_SIZE; R(5) += EP_IN_ROUND - 1;
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
    R(3) = 0;
}

/* ================================================================== hle entry points
   Left out of RT_GM_VERIFY: the static init / destroy (they register / free) and the deleting
   destructor. */
#define A(i) GM_ARG(i)
static void cn_selftest(GM_CTX);
GM_HLE_VOID(fn_800F2AD0, 0, 0)          { wmu_destroy(ctx, base, WA_STATIC); }   /* (d_wm_actor.cpp's static destroy) */
GM_HLE_VOID(fn_800F2AF0, A(0), 84)      { pt_set(GM_PASS); }
GM_HLE_VOID(fn_800F2B60, A(0), 84)      { pt_clear(GM_PASS); }
GM_HLE_VOID(fn_800F2BC0, A(0), CN_SIZE) { cn_readPoints(GM_PASS); }
GM_HLE_VOID(fn_800F2D40, A(0), CN_SIZE) { cn_create(GM_PASS); }
GM_HLE_VOID(fn_800F2DF0, A(0), CN_SIZE) { cn_linkRoutes(GM_PASS); }
GM_HLE_INT (fn_800F2EB0, 0, 0)          { cn_GetIndexFromName(GM_PASS); }
GM_HLE_INT (fn_800F2F20, A(0), CN_SIZE) { cn_linkPoints(GM_PASS); }
GM_HLE_VOID(fn_800F30C0, A(0), CN_SIZE) { cn_setLinkActions(GM_PASS); }
GM_HLE_VOID(fn_800F3190, A(0), CN_SIZE) { cn_setCourseNo(GM_PASS); }
GM_HLE_INT (fn_800F31E0, 0, 0)          { cn_GetCourseNoFromName(GM_PASS); }
GM_HLE_INT (fn_800F3270, 0, 0)          { cn_GetLink(GM_PASS); }
GM_HLE_INT (GetPointFromIndex__12dWmConnect_cFi, 0, 0) { cn_GetPointFromIndex(GM_PASS); }
GM_HLE_INT (fn_800F3330, 0, 0)          { cn_link_to(GM_PASS); }
GM_HLE_INT (fn_800F33C0, 0, 0)          { cn_link(GM_PASS); }
GM_HLE_VOID(fn_800F33D0, 0, 0)          { cn_selftest(GM_PASS); cn_sinit(GM_PASS); }   /* (RT_GM_SELFTEST=wmconnect / wmenpath) */
GM_HLE_VOID(fn_800F3440, 0, 0)          { wmu_destroy(ctx, base, CN_STATIC); }
GM_HLE_INT (fn_800F6F40, A(0), EP_SIZE) { ep_ctor(GM_PASS); }
GM_HLE_INT (fn_800F7020, 0, 0)          { ep_dtor(GM_PASS); }
GM_HLE_INT (fn_800F7060, A(0), EP_SIZE) { ep_init(GM_PASS); }
GM_HLE_VOID(fn_800F71A0, A(0), EP_SIZE) { ep_SetStartPoint(GM_PASS); }
GM_HLE_INT (fn_800F71C0, 0, 0)          { ep_GetNextPointIdx(GM_PASS); }
GM_HLE_INT (fn_800F71F0, 0, 0)          { ep_GetPathPointNo(GM_PASS); }
GM_HLE_INT (fn_800F7270, A(0), EP_SIZE) { ep_GetNextPointInfo(GM_PASS); }
GM_HLE_VOID(fn_800F72F0, A(0), EP_SIZE) { ep_UpdatePoint(GM_PASS); }
GM_HLE_INT (fn_800F7330, 0, 0)          { ep_isPointIn(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmconnect, wmenpath)
   A scratch dWmConnect_c (192 points, their indices a permutation, names "Pnnn", neighbours
   at random among the points or 0) and a scratch path over it: the lookups, the path's
   constructor / init (cyclic or not, either direction) / stepping / searches over random
   arguments. */
#define CN_SCRATCH          0x80380000u
#define EP_SCRATCH          (CN_SCRATCH + CN_SIZE + 0xF8)
#define NAMES_SCRATCH       (EP_SCRATCH + EP_SIZE + 0x14)   /* const char *[64] */
#define STR_SCRATCH         (NAMES_SCRATCH + 4 * EP_POINT_MAX)
#define CN_SCRATCH_LEN      (STR_SCRATCH + 8 * EP_POINT_MAX - CN_SCRATCH)
static const gm_test_t cn_tests[] = {
    GM_TEST(GetPointFromIndex__12dWmConnect_cFi, 0, "i"), GM_TEST(fn_800F33C0, 0, "k"),
    GM_TEST(fn_800F3330, 0, "ii"), GM_TEST(fn_800F2EB0, 0, "S"), GM_TEST(fn_800F31E0, 0, "S"),
    GM_TEST(fn_800F3270, 0, "Sk"), GM_TEST(fn_800F2F20, 0, "jj"), GM_TEST(fn_800F2B60, 0, "!P"),
};
static const gm_test_t ep_tests[] = {
    GM_TEST(fn_800F6F40, 0, ""), GM_TEST(fn_800F7060, 0, "NnCbd"), GM_TEST(fn_800F71A0, 0, "p"),
    GM_TEST(fn_800F71C0, 0, ""), GM_TEST(fn_800F71F0, 0, "S"), GM_TEST(fn_800F7270, 0, "b"),
    GM_TEST(fn_800F72F0, 0, ""), GM_TEST(fn_800F7330, 0, "i"),
};
static uint32_t cn_name(uint32_t i) { return 'P' << 24 | ('0' + i / 100 % 10) << 16 | ('0' + i / 10 % 10) << 8 | ('0' + i % 10); }
static void cn_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < CN_SCRATCH_LEN; a += 4) gm_set_u32(CN_SCRATCH + a, gm_rand());
    for (uint32_t k = 0; k < CN_POINTS; k++) {
        const gptr e = CN_SCRATCH + CN_PT_SIZE * k;  /* (the entry: + 4 the point) */
        gm_set_u32(e + CN_PT_INDEX, (k * 5 + 3) % CN_POINTS);   /* (a permutation: init's search has no end test) */
        gm_set_u32(e + CN_PT_FIRST + PT_NAME, cn_name(k)); gm_set_u32(e + CN_PT_FIRST + PT_NAME + 4, 0);
        for (uint32_t l = 0; l < PT_LINKS; l++)
            gm_set_u32(e + CN_PT_FIRST + PT_LINK + 4 * l, gm_rand() % 3 ? CN_SCRATCH + CN_PT_FIRST + CN_PT_SIZE * (gm_rand() % CN_POINTS) : 0);
    }
    for (uint32_t i = 0; i < EP_POINT_MAX; i++) {   /* (the path's names: points' names) */
        const uint32_t k = gm_rand() % CN_POINTS;
        gm_set_u32(STR_SCRATCH + 8 * i, cn_name(k)); gm_set_u32(STR_SCRATCH + 8 * i + 4, 0);
        gm_set_u32(NAMES_SCRATCH + 4 * i, STR_SCRATCH + 8 * i);
    }
}
static uint32_t cn_arg(char k) {
    if (k == 'i') return gm_rand() % 4 ? gm_rand() % CN_POINTS : gm_rand() % 256;   /* a point index (some past the last) */
    if (k == 'k') return gm_rand() % PT_LINKS;
    if (k == 'N') return NAMES_SCRATCH;
    if (k == 'n') return 1 + gm_rand() % EP_POINT_MAX;
    if (k == 'C') return CN_SCRATCH;
    if (k == 'b') return gm_rand() % 2;
    if (k == 'd') return gm_rand() % 3;            /* (2: neither direction) */
    if (k == 'p') return gm_rand() % EP_POINT_MAX;
    if (k == 'j') return gm_rand() % CN_POINTS;
    if (k == 'P') return CN_SCRATCH + CN_PT_FIRST + CN_PT_SIZE * (gm_rand() % CN_POINTS);
    if (k == 'S') return gm_rand() % 4 ? STR_SCRATCH + 8 * (gm_rand() % EP_POINT_MAX) : CN_SCRATCH + CN_PT_FIRST + PT_NAME;
    return 0xDEADBEEFu;
}
/* the path: a scratch dWmEnPath_c built by the PowerPC constructor and init each round */
static void ep_randomize(GM_CTX, int round) {
    cn_randomize(GM_PASS, round);
    const ppc_context keep = *ctx;
    GM_CALL(0x800F6F40u, 1, EP_SCRATCH);
    GM_CALL(0x800F7060u, 6, EP_SCRATCH, NAMES_SCRATCH, 1 + gm_rand() % EP_POINT_MAX, CN_SCRATCH, gm_rand() % 2, gm_rand() % 2);
    gm_set_u8(EP_SCRATCH + EP_ADVANCE, (uint8_t)(gm_rand() % 4 != 0));
    *ctx = keep;
}
static void cn_selftest(GM_CTX) {
    const gptr r[] = { CN_SCRATCH, CN_SCRATCH_LEN };
    const gm_selftest_t t = { "wmconnect", cn_tests, (int)(sizeof cn_tests / sizeof *cn_tests), 300, r, 1, cn_randomize, cn_arg };
    if (gm_selftest_wanted("wmconnect")) gm_selftest(GM_PASS, &t);
    const gptr r2[] = { EP_SCRATCH, EP_SIZE, CN_SCRATCH, CN_SCRATCH_LEN };
    const gm_selftest_t t2 = { "wmenpath", ep_tests, (int)(sizeof ep_tests / sizeof *ep_tests), 300, r2, 2, ep_randomize, cn_arg };
    if (gm_selftest_wanted("wmenpath")) gm_selftest(GM_PASS, &t2);
}
