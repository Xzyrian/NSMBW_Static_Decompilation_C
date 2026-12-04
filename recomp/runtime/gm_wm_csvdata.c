/* gm_wm_csvdata.c - dCsvData_c, the world map's point / route data read from the RouteInfo
 * archive's CSV files (d_wm_csvdata.cpp, 0x800F3460-0x800F5FCC): the game's own class (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 6). Its functions were in gm_wmc_worldmap.c (the
 * transliteration) and gm_d_wm.c (part 57's getters) and moved here.
 *
 * The object (0x10000 + 25880 bytes, made by the world map): the world and sub-world, the
 * counts of points / sub-routes / routes, 192 points (448 bytes: the name, the points and routes
 * a regular / secret exit opens, the route animations ("flag data"), the type flags, the anchor
 * parameter, the enemy flags), 160 sub-routes (24 bytes: the name, the action, the flags) and
 * 64 routes (24 bytes: the name, the child points - an array of 5-byte names on the heap -, their
 * count, the number of sub-routes). ReadCsvData reads W<n>/pointW<n>[a].csv and routeW<n>[a].csv
 * field by field; SetRouteInfo / addKeyPoint read the map model's nodes ("R..." routes, "K..."
 * key points) and find each route's sub-routes by a depth-limited search.
 * Names from NSMBW-Decomp (d_wm_csvdata.cpp / .hpp), otherwise "(by use)".
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_unit.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dCsvData_c */
#define CV_SIZE             (0x10000 + 25880)
#define CV_VTABLE           0x8031BE20u
#define CV_WORLD            4
#define CV_SUBWORLD         8
#define CV_POINT_NUM        12
#define CV_SUBROUTE_NUM     16
#define CV_ROUTE_NUM        20
#define CV_POINTS           192         /* Point_s [192] from + 24 (offsets below: + 448 x i) */
#define CV_PT_SIZE          448
#define PT_NAME             24          /* char [5] */
#define PT_OPEN_REG         29          /* char [4][5]: the points a regular exit opens */
#define PT_ROUTE_REG        49          /* char [16][10]: the routes it opens */
#define PT_OPEN_SEC         209         /* (the secret exit's) */
#define PT_ROUTE_SEC        229
#define PT_OPEN_NUM_REG     392
#define PT_ROUTE_NUM_REG    396
#define PT_ROUTE_NUM_SEC    400
#define PT_OPEN_NUM_SEC     404
#define PT_FLAG_REG         408         /* char [2][10]: the route animations (flag data) */
#define PT_FLAG_SEC         428
#define PT_FLAG_NUM_REG     448
#define PT_FLAG_NUM_SEC     452
#define PT_FLAGS            456         /* PointFlag_e bits */
#define PT_PARAM            460         /* u8 (anchor<n>) */
#define PT_ENEMY            464         /* EnemyFlag_e bits */
#define PT_1BC              468         /* u8 */
#define PT_OPEN_LEN         5
#define PT_ROUTE_LEN        10
#define PT_FLAG_LEN         10
#define PT_ROUTE_CLEAR      64          /* (RouteInfoInit clears 64 route names, not 16: upstream's "Bug") */
#define CV_HI               0x10000u    /* (addis: the sub-routes and routes are past 64 KB) */
#define CV_SUBROUTES        160         /* SubRoute_s [160] from + 0x10000 + 20504 (24 bytes) */
#define CV_SUB_SIZE         24
#define SUB_NAME            20504       /* char [10] */
#define SUB_ACTION          20516       /* ActionType_e */
#define SUB_10              20520
#define SUB_FLAGS           20524       /* u8 */
#define CV_ROUTES           64          /* Route_s [64] from + 0x10000 + 24344 (24 bytes) */
#define CV_ROUTE_SIZE       24
#define ROUTE_NAME          24344       /* char [10] */
#define ROUTE_CHILD         24356       /* char (*)[5]: the child points (heap) */
#define ROUTE_CHILD_NUM     24360
#define ROUTE_NSUB          24364       /* (99999: none found yet) */
#define RT_CHILD            12          /* (the same, from a Route_s *) */
#define RT_CHILD_NUM        16
#define RT_NSUB             20
#define ROUTE_NSUB_NONE     99999
#define ACTION_TYPE_NONE    0xFFFFFFFFu
#define CH_QUOTE            34          /* '"' */
#define CH_COMMA            44          /* ',' */
#define CH_CR               13
#define CH_LF               10
#define CH_SPACE            32
#define CH_ZERO             48          /* '0': a sub-route line that isn't one */
#define CH_K                75          /* 'K': a key point node */
#define CH_R                82          /* 'R': a route node */
#define CH_X                120
#define CH_Y                121
#define CH_1                49
#define CH_9                57
#define RNODE_NAME_LEN      9           /* "Rnnnnmmmm" */
#define RNODE_DIGIT_A       4
#define RNODE_DIGIT_B       8
#define NAME_CMP            4           /* (point names compare over 4 characters) */
#define POINT_NAME_FIELD    5           /* (read()'s buffer sizes) */
#define ROUTE_NAME_FIELD    10
#define ACTION_FIELD        20
#define FMT_BUF             32
/* the CSV files */
#define SDA                 0x8042F680u
#define RES_MNG_P           0x8042A038u /* dResMng_c::m_instance (r13 - 22088) */
#define RES_MNG_RES         4           /* (its dRes_c) */
#define ARC_NAME_P          0x80428918u /* l_routeInfoArcName (r13 - 28008): "RouteInfo" */
#define CV_DATA             0x8031BCE8u /* (the unit's static object, then the format strings) */
#define FMT_POINT           48          /* "W%X/pointW%X.csv" */
#define FMT_POINT_SUB       68          /* "W%X/pointW%Xa.csv" */
#define FMT_ROUTE           88          /* "W%X/routeW%X.csv" */
#define FMT_ROUTE_SUB       108         /* "W%X/routeW%Xa.csv" */
#define FMT_SUB_CHAR        10          /* (the 'a' of "Wx/pointWxa.csv": + the sub-world) */
#define F_GET_RES_SILENTLY  0x800DF440u /* dRes_c::getRes (silently), by use */
#define ACTION_NAMES        0x8031BDD0u /* const char *[]: the actions' names (Shift-JIS), 0-terminated */
#define ACTION_VALUES       0x802F3370u /* ActionType_e [] */
#define DEPTH_APPEND        0x8042A13Cu /* (r13 - 21828) appendChildFromSubRoute's depth */
#define DEPTH_FIND          0x8042A140u /* (r13 - 21824) findSubRoutesForRoute's depth */
#define SWAP_BUF            0x8042A144u /* (r13 - 21820) adjustChildInfo's 5 bytes */
#define NODE_NAME           8           /* ResNode: the name's offset */
#define NODE_NEXT           96          /* (the next sibling's offset) */
/* the unit's static object */
#define CV_STATIC           CV_DATA
#define CV_STATIC_REC       0x80373CD0u
#define CV_STATIC_P         0x8042A138u /* (r13 - 21832) */
#define CV_STATIC_DTOR      0x800F5FB0u
#define CV_STATIC_WORD      23          /* (the others load these from .sdata2: here they are literals) */
#define CV_STATIC_WORD2     38
static const uint32_t cv_static_f[3] = { 0x8042CF8Cu, 0x8042CF90u, 0x8042CF94u };   /* (r2 - 24820 ..) */

#define CRCLR6() CR_SETBIT(ctx, 6, 0)   /* crclr 6: no float arguments to a variadic call */
#define LSL2(v)  (i2_rotl((v), 2) & 0xFFFFFFFCu)
#define PTOFF(o) ((uint32_t)((int32_t)(o) * CV_PT_SIZE))

/* ================================================================== the CSV fields */
/* 0x800F3460 read(buffer, csv, size): one field into the buffer (to ',', '"' or CR LF), its length */
static void cv_read(GM_CTX) {
    R(5) = gm_u8(R(4)); R(7) = 0;
    if (CMPS(R(5), CH_QUOTE) == 0) {
        R(4) += 1; R(5) = gm_u8(R(4));
        if (CMPS(R(5), CH_QUOTE) == 0) { R(3) = 0; return; }
    }
    R(0) = (uint32_t)(int8_t)R(5);
    if (CMPS(R(0), CH_COMMA) == 0) { R(3) = 0; return; }
    R(5) = R(3);
    for (;;) {
        R(6) = gm_u8(R(4)); R(0) = (uint32_t)(int8_t)R(6);
        if (CMPS(R(0), CH_COMMA) == 0 || CMPS(R(0), CH_QUOTE) == 0 ||
            (CMPS(R(0), CH_CR) == 0 && (R(0) = gm_u8(R(4) + 1), CMPS(R(0), CH_LF) == 0))) {
            R(0) = 0; gm_set_u8(R(3) + R(7), 0);
            break;
        }
        gm_set_u8(R(5), (uint8_t)R(6)); R(7) += 1; R(5) += 1; R(4) += 1;
        GM_LOOP();
    }
    R(3) = R(7);
}
/* 0x800F5F10 isLineEnd(csv, pos): CR LF there */
static void cv_isLineEnd(GM_CTX) {
    R(0) = (uint32_t)(int8_t)gm_u8(R(4) + R(5)); R(3) = 0;
    if (CMPS(R(0), CH_CR) != 0) return;
    R(4) = R(5) + R(4); R(0) = gm_u8(R(4) + 1);
    if (CMPS(R(0), CH_LF) != 0) return;
    R(3) = 1;
}

/* ================================================================== create / destroy */
/* 0x800F3500 ~dCsvData_c() (deleting): the routes' child points freed */
static void cv_dtor(GM_CTX) {
    I2_FN(0x800F3500u);
    gptr sp = gm_frame_sp;
    const int none = CMPS(R(3), 0) == 0;
    NV_R(27, R(3)); NV_R(28, R(4));
    if (!none) {
        R(4) = CV_VTABLE; NV_R(30, R(3) + CV_HI); gm_set_u32(R(3), R(4)); NV_R(31, R(27)); NV_R(29, 0);
        NV_R(30, R(30) + ROUTE_NAME);
        for (;;) {
            R(3) = R(31) + CV_HI; R(0) = gm_u32(R(3) + ROUTE_CHILD);
            if (CMPS(R(0), 0) != 0) { R(3) = R(30); BL(0x800F3558u, hle_fn_800F5A80); }
            NV_R(29, R(29) + 1); NV_R(30, R(30) + CV_ROUTE_SIZE);
            const int more = CMPS(R(29), CV_ROUTES) < 0;
            NV_R(31, R(31) + CV_ROUTE_SIZE);
            if (more) { GM_LOOP(); continue; }
            break;
        }
        if (CMPS(R(28), 0) > 0) { R(3) = R(27); BL(0x800F357Cu, __dl__FPv_802B9280); }
    }
    R(11) = sp + 32; R(3) = R(27);
}
/* 0x800F35A0 initialize(world, subworld) */
static void cv_initialize(GM_CTX) {
    I2_FN(0x800F35A0u);
    NV_R(31, R(3)); gm_set_u32(R(3) + CV_WORLD, R(4)); gm_set_u32(R(3) + CV_SUBWORLD, R(5));
    BL(0x800F35C0u, hle_fn_800F35E0);
    R(3) = R(31); BL(0x800F35C8u, hle_fn_800F39D0);
}
/* 0x800F35E0 RouteInfoInit(): every point, sub-route and route cleared (as the unrolled code
   leaves the registers) */
static void cv_RouteInfoInit(GM_CTX) {
    R(4) = 0;
    gm_set_u32(R(3) + CV_POINT_NUM, R(4)); R(5) = R(3); R(7) = 0;
    gm_set_u32(R(3) + CV_SUBROUTE_NUM, R(4)); R(0) = PT_ROUTE_CLEAR / 2; gm_set_u32(R(3) + CV_ROUTE_NUM, R(4));
    for (;;) {                                  /* (each point) */
        for (uint32_t j = 0; j < PT_OPEN_LEN; j++) gm_set_u8(R(5) + PT_NAME + j, 0);
        R(6) = R(5); R(8) = 0;
        for (uint32_t j = 0; j < 4 * PT_OPEN_LEN; j++) { gm_set_u8(R(5) + PT_OPEN_REG + j, 0); gm_set_u8(R(5) + PT_OPEN_SEC + j, 0); }
        ctx->ctr = R(0);
        for (;;) {                              /* (two route names a round) */
            for (uint32_t j = 0; j < 2 * PT_ROUTE_LEN; j++) { gm_set_u8(R(6) + PT_ROUTE_REG + j, 0); gm_set_u8(R(6) + PT_ROUTE_SEC + j, 0); }
            R(8) += 1; R(6) += 2 * PT_ROUTE_LEN;
            if (--ctx->ctr != 0) { GM_LOOP(); continue; }
            break;
        }
        R(7) += 1;
        const int more = CMPS(R(7), CV_POINTS) < 0;
        for (uint32_t j = 0; j < 2 * PT_FLAG_LEN; j++) { gm_set_u8(R(5) + PT_FLAG_REG + j, 0); gm_set_u8(R(5) + PT_FLAG_SEC + j, 0); }
        gm_set_u32(R(5) + PT_FLAG_NUM_REG, R(4)); gm_set_u32(R(5) + PT_FLAG_NUM_SEC, R(4)); gm_set_u32(R(5) + PT_FLAGS, R(4));
        gm_set_u8(R(5) + PT_PARAM, 0); gm_set_u32(R(5) + PT_ENEMY, R(4)); gm_set_u8(R(5) + PT_1BC, 0);
        R(5) += CV_PT_SIZE;
        if (more) { GM_LOOP(); continue; }
        break;
    }
    /* the sub-routes, two a round (the name in two 5-byte halves) */
    R(0) = CV_SUBROUTES / 2; R(8) = R(3); R(10) = 0; R(6) = 0; R(5) = ACTION_TYPE_NONE; ctx->ctr = R(0);
    for (;;) {
        R(11) = 0; R(4) = R(8) + CV_HI; R(7) = R(11) + CV_HI; R(10) += 1; R(9) = R(7) + SUB_NAME;
        R(9) += R(8); for (uint32_t j = 0; j < 5; j++) gm_set_u8(R(9) + j, 0);
        R(11) = 5; R(7) = R(11) + CV_HI; R(11) = 0;
        R(9) = R(7) + SUB_NAME; R(7) = R(11) + CV_HI; R(11) = 5;
        R(9) += R(8); R(8) += CV_SUB_SIZE; for (uint32_t j = 0; j < 5; j++) gm_set_u8(R(9) + j, 0);
        R(9) = R(7) + SUB_NAME; R(7) = R(11) + CV_HI;
        gm_set_u32(R(4) + SUB_ACTION, R(5)); gm_set_u32(R(4) + SUB_10, R(6)); gm_set_u8(R(4) + SUB_FLAGS, 0);
        R(4) = R(8) + CV_HI;
        R(9) += R(8); for (uint32_t j = 0; j < 5; j++) gm_set_u8(R(9) + j, 0);
        R(9) = R(7) + SUB_NAME;
        R(9) += R(8); R(8) += CV_SUB_SIZE; for (uint32_t j = 0; j < 5; j++) gm_set_u8(R(9) + j, 0);
        gm_set_u32(R(4) + SUB_ACTION, R(5)); gm_set_u32(R(4) + SUB_10, R(6)); gm_set_u8(R(4) + SUB_FLAGS, 0);
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
    /* the routes, two a round */
    R(4) = ROUTE_NSUB_NONE; R(0) = CV_ROUTES / 2; R(9) = 0; R(6) = 0; ctx->ctr = R(0);
    for (;;) {
        R(10) = 0; R(5) = R(3) + CV_HI; R(7) = R(10) + CV_HI; R(9) += 1; R(8) = R(7) + ROUTE_NAME;
        R(8) += R(3); for (uint32_t j = 0; j < 5; j++) gm_set_u8(R(8) + j, 0);
        R(10) = 5; R(7) = R(10) + CV_HI; R(10) = 0;
        R(8) = R(7) + ROUTE_NAME; R(7) = R(10) + CV_HI; R(10) = 5;
        R(8) += R(3); R(3) += CV_ROUTE_SIZE; for (uint32_t j = 0; j < 5; j++) gm_set_u8(R(8) + j, 0);
        R(8) = R(7) + ROUTE_NAME; R(7) = R(10) + CV_HI;
        gm_set_u32(R(5) + ROUTE_CHILD, R(6)); gm_set_u32(R(5) + ROUTE_NSUB, R(4)); gm_set_u32(R(5) + ROUTE_CHILD_NUM, R(6));
        R(5) = R(3) + CV_HI;
        R(8) += R(3); for (uint32_t j = 0; j < 5; j++) gm_set_u8(R(8) + j, 0);
        R(8) = R(7) + ROUTE_NAME;
        R(8) += R(3); R(3) += CV_ROUTE_SIZE; for (uint32_t j = 0; j < 5; j++) gm_set_u8(R(8) + j, 0);
        gm_set_u32(R(5) + ROUTE_CHILD, R(6)); gm_set_u32(R(5) + ROUTE_NSUB, R(4)); gm_set_u32(R(5) + ROUTE_CHILD_NUM, R(6));
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
}

/* ================================================================== ReadCsvData */
/* a CSV file of the archive: "W<n>/<kind>W<n>.csv", else the sub-world's "...W<n>a.csv" (+ the
   sub-world); r3 = the data, the size at sp + 12. ra: snprintf, getRes silently, snprintf, getRes.
   keep: the register that takes the first result (28) or none (0) */
static void cv_open_csv(GM_CTX, gptr sp, uint32_t fmt, uint32_t fmt_sub, const uint32_t ra[4], int keep) {
    R(6) = gm_u32(R(29) + CV_WORLD); R(3) = sp + 16; R(5) = R(31) + fmt; R(4) = FMT_BUF; R(6) += 1; R(7) = R(6);
    CRCLR6(); BL(ra[0], snprintf_802E16E8);
    R(4) = gm_u32(ARC_NAME_P); R(3) = R(30) + RES_MNG_RES; R(5) = sp + 16; R(6) = sp + 12;
    BL(ra[1], hle_fn_800DF440);
    const int found = CMPS(R(3), 0) != 0;
    if (keep) NV_R(keep, R(3));
    if (found) return;
    R(6) = gm_u32(R(29) + CV_WORLD); R(3) = sp + 16; R(5) = R(31) + fmt_sub; R(4) = FMT_BUF; R(6) += 1; R(7) = R(6);
    CRCLR6(); BL(ra[2], snprintf_802E16E8);
    R(0) = gm_u32(R(29) + CV_SUBWORLD); R(3) = R(30) + RES_MNG_RES; R(6) = gm_u8(sp + 16 + FMT_SUB_CHAR); R(5) = sp + 16;
    R(0) = (uint32_t)(int8_t)R(0); R(4) = gm_u32(ARC_NAME_P); R(0) = R(6) + R(0);
    gm_set_u8(sp + 16 + FMT_SUB_CHAR, (uint8_t)R(0)); R(6) = sp + 12;
    BL(ra[3], hle_DVD_GetFile__FPvPCcPCcPUi);
    if (keep) NV_R(keep, R(3));
}
/* the point line's steps: a field reader (with its bool, -1: none) or an isLineEnd check (with or
   without pos++ first), each call's return address */
enum { CS_READ, CS_END, CS_END_INC };
typedef struct { uint8_t kind; int8_t b; uint32_t fn, ra; } cv_step_t;
static const cv_step_t cv_point_line[] = {
    { CS_READ, -1, 0x800F3E20u, 0x800F3AC4u }, { CS_END, 0, 0, 0x800F3AD4u }, { CS_END_INC, 0, 0, 0x800F3AF4u },
    { CS_READ, -1, 0x800F3E80u, 0x800F3B0Cu }, { CS_END, 0, 0, 0x800F3B1Cu }, { CS_END, 0, 0, 0x800F3B34u },
    { CS_READ, 1, 0x800F4870u, 0x800F3B50u },  { CS_END, 0, 0, 0x800F3B60u }, { CS_END_INC, 0, 0, 0x800F3B80u },
    { CS_READ, 1, 0x800F4B50u, 0x800F3B9Cu },  { CS_END, 0, 0, 0x800F3BACu }, { CS_END_INC, 0, 0, 0x800F3BCCu },
    { CS_READ, 1, 0x800F4DA0u, 0x800F3BE8u },  { CS_END, 0, 0, 0x800F3BF8u }, { CS_END, 0, 0, 0x800F3C10u },
    { CS_READ, 0, 0x800F4870u, 0x800F3C2Cu },  { CS_END, 0, 0, 0x800F3C3Cu }, { CS_END_INC, 0, 0, 0x800F3C5Cu },
    { CS_READ, 0, 0x800F4B50u, 0x800F3C78u },  { CS_END, 0, 0, 0x800F3C88u }, { CS_END_INC, 0, 0, 0x800F3CA8u },
    { CS_READ, 0, 0x800F4DA0u, 0x800F3CC4u },
};
static void cv_reader(GM_CTX, uint32_t fn) {
    switch (fn) {
    case 0x800F3E20u: hle_fn_800F3E20(ctx, base); break;
    case 0x800F3E80u: hle_fn_800F3E80(ctx, base); break;
    case 0x800F4870u: hle_fn_800F4870(ctx, base); break;
    case 0x800F4B50u: hle_fn_800F4B50(ctx, base); break;
    default:          hle_fn_800F4DA0(ctx, base); break;
    }
}
/* 0x800F39D0 ReadCsvData(): the points' file, line by line, then the routes' */
static void cv_ReadCsvData(GM_CTX) {
    I2_FN(0x800F39D0u);
    gptr sp = gm_frame_sp;
    static const uint32_t ra_point[4] = { 0x800F3A1Cu, 0x800F3A30u, 0x800F3A5Cu, 0x800F3A84u };
    static const uint32_t ra_route[4] = { 0x800F3D08u, 0x800F3D1Cu, 0x800F3D44u, 0x800F3D6Cu };
    NV_R(31, CV_DATA); NV_R(29, R(3)); NV_R(30, gm_u32(RES_MNG_P));
    cv_open_csv(GM_PASS, sp, FMT_POINT, FMT_POINT_SUB, ra_point, 28);
    R(6) = 0; gm_set_u32(sp + 8, R(6));
    for (;;) {                                  /* (a line: from its first comma) */
        for (;;) {
            R(0) = (uint32_t)(int8_t)gm_u8(R(28) + R(6));
            if (CMPS(R(0), CH_COMMA) == 0) break;
            GM_LOOP(); R(6) += 1; gm_set_u32(sp + 8, R(6));
        }
        R(6) += 1; gm_set_u32(sp + 8, R(6));
        for (size_t k = 0; k < sizeof cv_point_line / sizeof *cv_point_line; k++) {
            const cv_step_t *s = &cv_point_line[k];
            if (s->kind == CS_READ) {
                R(3) = R(29); R(4) = R(28); R(5) = sp + 8;
                if (s->b >= 0) R(6) = (uint32_t)s->b;
                ctx->lr = s->ra; cv_reader(GM_PASS, s->fn);
                continue;
            }
            R(5) = gm_u32(sp + 8); R(3) = R(29); R(4) = R(28);
            if (s->kind == CS_END_INC) { R(5) += 1; gm_set_u32(sp + 8, R(5)); }
            BL(s->ra, hle_fn_800F5F10);
            if (CMPS(R(3), 0) != 0) break;
        }
        R(3) = gm_u32(R(29) + CV_POINT_NUM); R(0) = R(3) + 1; gm_set_u32(R(29) + CV_POINT_NUM, R(0));
        R(3) = gm_u32(sp + 8); R(0) = gm_u32(sp + 12); R(6) = R(3) + 2; gm_set_u32(sp + 8, R(6));
        if (CMPU(R(6), R(0)) != 0) { GM_LOOP(); continue; }
        break;
    }
    cv_open_csv(GM_PASS, sp, FMT_ROUTE, FMT_ROUTE_SUB, ra_route, 0);
    R(6) = 0; gm_set_u32(sp + 8, R(6)); NV_R(30, R(3));
    for (;;) {                                  /* (a route line) */
        R(3) = R(29); R(4) = R(30); R(5) = sp + 8;
        BL(0x800F3D88u, hle_fn_800F4F80);
        R(6) = gm_u32(sp + 8); R(3) = R(29); R(4) = R(30); R(5) = sp + 8; R(6) += 1; gm_set_u32(sp + 8, R(6));
        BL(0x800F3DA4u, hle_fn_800F5050);
        R(6) = gm_u32(sp + 8); R(3) = R(29); R(4) = R(30); R(5) = sp + 8; R(6) += 1; gm_set_u32(sp + 8, R(6));
        BL(0x800F3DC0u, hle_fn_800F5130);
        R(4) = gm_u32(R(29) + CV_SUBROUTE_NUM); R(3) = (uint32_t)((int32_t)R(4) * CV_SUB_SIZE); R(3) += CV_HI;
        R(0) = R(3) + SUB_NAME; R(0) = (uint32_t)(int8_t)gm_u8(R(29) + R(0));
        if (CMPS(R(0), CH_ZERO) != 0) { R(0) = R(4) + 1; gm_set_u32(R(29) + CV_SUBROUTE_NUM, R(0)); }
        R(3) = gm_u32(sp + 8); R(0) = gm_u32(sp + 12); R(3) += 2; gm_set_u32(sp + 8, R(3));
        if (CMPU(R(3), R(0)) != 0) { GM_LOOP(); continue; }
        break;
    }
}
/* 0x800F3E20 ReadPointName(csv, pos) */
static void cv_ReadPointName(GM_CTX) {
    I2_FN(0x800F3E20u);
    NV_R(31, R(5)); R(6) = gm_u32(R(3) + CV_POINT_NUM); R(0) = gm_u32(R(5)); R(5) = POINT_NAME_FIELD;
    R(6) = PTOFF(R(6)); R(4) += R(0); R(3) += R(6); R(3) += PT_NAME;
    BL(0x800F3E54u, hle_fn_800F3460);
    R(0) = gm_u32(R(31)); R(0) += R(3); gm_set_u32(R(31), R(0));
}

/* ================================================================== ReadPointType */
/* the type names: strcmp (or strncmp of n) and the bit it sets in the flags (+ 456) or the enemy
   flags (+ 464); "anchor" has its own code */
typedef struct { uint32_t str, bit, ra; uint8_t n; } cv_type_t;
#define TYPE_ANCHOR         0xFFFFFFFFu
static const cv_type_t cv_types[] = {
    { 0x8042891Cu, 0x1, 0x800F3F8Cu },          /* "ura" (r13 - 28004 ...) */
    { 0x80428920u, 0x2, 0x800F3FBCu },          /* "stop" */
    { 0x80428928u, 0x4, 0x800F3FECu },          /* "link1" */
    { 0x80428930u, 0x8, 0x800F401Cu },          /* "link2" */
    { 0x80428938u, 0x10, 0x800F404Cu },         /* "link3" */
    { 0x80428940u, 0x20, 0x800F407Cu },         /* "link4" */
    { 0x80428948u, 0x40, 0x800F40ACu },         /* "link5" */
    { 0x80428950u, 0x80, 0x800F40DCu },         /* "scroll" */
    { 0x80428958u, 0x100, 0x800F410Cu },        /* "scale" */
    { 0x80428960u, 0x400, 0x800F413Cu },        /* "dokan" */
    { 0x80428968u, 0x800, 0x800F416Cu },        /* "switch" */
    { 0x8031BD68u, 0x40000, 0x800F419Cu },      /* "crossroad" (.data) */
    { 0x80428970u, 0x80000, 0x800F41CCu },      /* "focus" */
    { 0x80428978u, TYPE_ANCHOR, 0x800F4200u, 6 },   /* "anchor" (strncmp 6) */
    { 0x80428980u, 0x4000, 0x800F4310u },       /* "tilt" */
    { 0x80428988u, 0x8000, 0x800F4340u },       /* "demo1" */
    { 0x80428990u, 0x10000, 0x800F4370u },      /* "demo2" */
    { 0x80428998u, 0x20000, 0x800F43A0u },      /* "demo3" */
    { 0x804289A0u, 0x2000000, 0x800F43D0u },    /* "demo4" */
    { 0x804289A8u, 0x4000000, 0x800F4400u },    /* "demo5" */
    { 0x804289B0u, 0x8000000, 0x800F4430u },    /* "demo6" */
    { 0x804289B8u, 0x10000000, 0x800F4460u },   /* "demo7" */
    { 0x804289C0u, 0x20000000, 0x800F4490u },   /* "camstop" */
    { 0x804289C8u, 0x40000000, 0x800F44C0u },   /* "noshift" */
    { 0x804289D0u, 0x100000, 0x800F44F4u, 5 },  /* "board" (strncmp 5) */
    { 0x8031BD74u, 0x200000, 0x800F4524u },     /* "demostop" (.data) */
    { 0x804289D8u, 0x400000, 0x800F4554u },     /* "scrollY" */
    { 0x804289E0u, 0x800000, 0x800F4584u },     /* "sand" */
    { 0x804289E8u, 0x1000000, 0x800F45B4u },    /* "ice" */
    { 0x804289F0u, 0x80000000u, 0x800F45E4u },  /* "scrollA" */
};
static const cv_type_t cv_enemy_types[] = {
    { 0x804289F8u, 0x2, 0x800F4610u },          /* "kuribo1" */
    { 0x80428A00u, 0x4, 0x800F4640u },          /* "kuribo2" */
    { 0x80428A08u, 0x8, 0x800F4670u },          /* "Puku1" */
    { 0x80428A10u, 0x10, 0x800F46A0u },         /* "Puku2" */
    { 0x80428A18u, 0x20, 0x800F46D0u },         /* "Pak1" */
    { 0x80428A20u, 0x40, 0x800F4700u },         /* "Pak2" */
    { 0x80428A28u, 0x80, 0x800F4730u },         /* "Pak3" */
    { 0x80428A30u, 0x100, 0x800F4760u },        /* "Hbros1" */
    { 0x80428A38u, 0x400, 0x800F4790u },        /* "trap1" */
    { 0x80428A40u, 0x800, 0x800F47C0u },        /* "trap2" */
};
#define PT_ANCHOR_X         0x1000u
#define PT_ANCHOR_Y         0x2000u
#define ANCHOR_LEN          6
#define TYPE_BUF            8           /* (sp + 8: the type name) */
/* the current point's word at off |= bit (r24 the object) */
static void cv_point_or(GM_CTX, uint32_t off, uint32_t bit) {
    R(0) = gm_u32(R(24) + CV_POINT_NUM); R(0) = PTOFF(R(0)); R(3) = R(24) + R(0);
    R(0) = gm_u32(R(3) + off); R(0) |= bit; gm_set_u32(R(3) + off, R(0));
}
/* "anchor<n>" / "anchorx<n>" / "anchory<n>": an anchor digit at sp + a -> the point's parameter */
static void cv_anchor_digit(GM_CTX, gptr sp, uint32_t a, uint32_t ra) {
    R(3) = sp + a; BL(ra, atoi_802E2108);
    R(0) = gm_u32(R(24) + CV_POINT_NUM); R(0) = PTOFF(R(0)); R(4) = R(24) + R(0);
    gm_set_u8(R(4) + PT_PARAM, (uint8_t)R(3));
}
static int cv_is_digit(GM_CTX) { return CMPS(R(0), CH_1) >= 0 && CMPS(R(0), CH_9) <= 0; }
/* 0x800F3E80 ReadPointType(csv, pos): the point's type names (one, or several in quotes) */
static void cv_ReadPointType(GM_CTX) {
    I2_FN(0x800F3E80u);
    gptr sp = gm_frame_sp;
    NV_R(25, R(4)); R(4) = gm_u32(R(3) + CV_POINT_NUM); NV_R(24, R(3)); NV_R(26, R(5));
    BL(0x800F3EA8u, hle_fn_800F56B0);
    R(4) = gm_u32(R(26)); R(5) = gm_u8(R(25) + R(4)); R(0) = (uint32_t)(int8_t)R(5);
    if (CMPS(R(0), CH_QUOTE) == 0) {
        R(3) = R(4) + R(25); R(0) = gm_u8(R(3) + 1);
        if (CMPS(R(0), CH_QUOTE) == 0) { R(0) = R(4) + 3; gm_set_u32(R(26), R(0)); R(11) = sp + 80; return; }
    }
    R(0) = (uint32_t)(int8_t)R(5);
    if (CMPS(R(0), CH_COMMA) == 0) { R(3) = gm_u32(R(26)); R(0) = R(3) + 1; gm_set_u32(R(26), R(0)); R(11) = sp + 80; return; }
    const int quoted = CMPS(R(0), CH_QUOTE) == 0;
    NV_R(27, 0);
    if (quoted) { R(3) = gm_u32(R(26)); NV_R(27, 1); R(0) = R(3) + 1; gm_set_u32(R(26), R(0)); }
    NV_R(29, sp + TYPE_BUF); NV_R(28, 0); NV_R(30, 0x80320000u); NV_R(31, 0x80320000u);
    for (;;) {                                  /* (each name) */
        NV_R(23, sp + TYPE_BUF); NV_R(22, 0);
        for (;;) {
            R(5) = gm_u32(R(26)); R(0) = (uint32_t)(int8_t)gm_u8(R(25) + R(5));
            int end = CMPS(R(0), CH_COMMA) == 0 || CMPS(R(0), CH_QUOTE) == 0;
            if (!end) { R(3) = R(24); R(4) = R(25); BL(0x800F3F50u, hle_fn_800F5F10); end = CMPS(R(3), 0) != 0; }
            if (end) { gm_set_u8(R(29) + R(22), (uint8_t)R(28)); break; }
            R(4) = gm_u32(R(26)); NV_R(22, R(22) + 1); R(3) = gm_u8(R(25) + R(4)); R(0) = R(4) + 1;
            gm_set_u8(R(23), (uint8_t)R(3)); NV_R(23, R(23) + 1); gm_set_u32(R(26), R(0));
            GM_LOOP();
        }
        for (size_t k = 0; k < sizeof cv_types / sizeof *cv_types; k++) {
            const cv_type_t *t = &cv_types[k];
            R(3) = R(29); R(4) = t->str;
            if (t->n) { R(5) = t->n; BL(t->ra, hle_strncmp); } else BL(t->ra, hle_strcmp);
            if (CMPS(R(3), 0) != 0) continue;
            if (t->bit != TYPE_ANCHOR) { cv_point_or(GM_PASS, PT_FLAGS, t->bit); break; }
            R(3) = R(29); BL(0x800F4210u, strlen_802DC69C);
            if (CMPS(R(3), ANCHOR_LEN) == 0) { cv_point_or(GM_PASS, PT_FLAGS, PT_ANCHOR_X); cv_point_or(GM_PASS, PT_FLAGS, PT_ANCHOR_Y); break; }
            R(0) = R(3) - (ANCHOR_LEN + 1);
            if (CMPU(R(0), 1) > 0) break;
            R(0) = (uint32_t)(int8_t)gm_u8(sp + TYPE_BUF + ANCHOR_LEN);
            if (CMPS(R(0), CH_X) == 0) cv_point_or(GM_PASS, PT_FLAGS, PT_ANCHOR_X);
            else if (CMPS(R(0), CH_Y) == 0) cv_point_or(GM_PASS, PT_FLAGS, PT_ANCHOR_Y);
            else if (cv_is_digit(GM_PASS)) cv_anchor_digit(GM_PASS, sp, TYPE_BUF + ANCHOR_LEN, 0x800F42C0u);
            R(0) = (uint32_t)(int8_t)gm_u8(sp + TYPE_BUF + ANCHOR_LEN + 1);
            if (cv_is_digit(GM_PASS)) cv_anchor_digit(GM_PASS, sp, TYPE_BUF + ANCHOR_LEN + 1, 0x800F42F0u);
            break;
        }
        for (size_t k = 0; k < sizeof cv_enemy_types / sizeof *cv_enemy_types; k++) {
            const cv_type_t *t = &cv_enemy_types[k];
            R(3) = R(29); R(4) = t->str; BL(t->ra, hle_strcmp);
            if (CMPS(R(3), 0) == 0) { cv_point_or(GM_PASS, PT_ENEMY, t->bit); break; }
        }
        R(5) = gm_u32(R(26)); R(0) = (uint32_t)(int8_t)gm_u8(R(25) + R(5));
        if (CMPS(R(0), CH_QUOTE) == 0) { R(0) = R(5) + 1; gm_set_u32(R(26), R(0)); break; }
        if (CMPS(R(27), 0) == 0 && CMPS(R(0), CH_COMMA) == 0) break;
        R(3) = R(24); R(4) = R(25); BL(0x800F481Cu, hle_fn_800F5F10);
        if (CMPS(R(3), 0) != 0) break;
        R(3) = gm_u32(R(26)); R(0) = R(3) + 1; gm_set_u32(R(26), R(0));
        GM_LOOP();
    }
    R(5) = gm_u32(R(26)); R(3) = R(24); R(4) = R(25); BL(0x800F4844u, hle_fn_800F5F10);
    if (CMPS(R(3), 0) == 0) { R(3) = gm_u32(R(26)); R(0) = R(3) + 1; gm_set_u32(R(26), R(0)); }
    R(11) = sp + 80;
}

/* ================================================================== the exits' points / routes */
/* ReadOpenPointName / ReadOpenRouteName (csv, pos, regularExit): the names a field lists (in
   quotes: several, comma separated), each into the next slot; the count. A route name skips '"'
   and drops spaces; a point name's loop is unrolled by two. */
typedef struct {
    uint32_t iters, unroll, route, step, reg, sec, num_reg, num_sec, ra_a, ra_b;
} cv_open_t;
static const cv_open_t cv_open_point = { 2, 2, 0, PT_OPEN_LEN, PT_OPEN_REG, PT_OPEN_SEC, PT_OPEN_NUM_REG, PT_OPEN_NUM_SEC, 0x800F4ABCu, 0x800F4B04u };
static const cv_open_t cv_open_route = { 9, 1, 1, PT_ROUTE_LEN, PT_ROUTE_REG, PT_ROUTE_SEC, PT_ROUTE_NUM_REG, PT_ROUTE_NUM_SEC, 0x800F4D0Cu, 0x800F4D54u };
/* the character test: 0 store it, 1 skip it, 2 drop it (pos++ only) */
static int cv_open_char(GM_CTX, const cv_open_t *k, uint32_t c) {
    if (CMPS(c, CH_COMMA) == 0) return 1;
    if (k->route && CMPS(c, CH_QUOTE) == 0) return 1;
    if (k->route && CMPS(c, CH_SPACE) == 0) return 2;
    return 0;
}
/* the count of names read (r30) into the point's regular / secret exit count; the end */
static void cv_open_count(GM_CTX, gptr sp, const cv_open_t *k) {
    const int sec = CMPS(R(29), 0) == 0;
    R(0) = gm_u32(R(26) + CV_POINT_NUM); R(0) = PTOFF(R(0)); R(3) = R(26) + R(0);
    gm_set_u32(R(3) + (sec ? k->num_sec : k->num_reg), R(30));
    R(11) = sp + 48;
}
static void cv_read_open(GM_CTX, gptr sp, const cv_open_t *k) {
    R(8) = gm_u32(R(5)); NV_R(26, R(3)); NV_R(27, R(4)); NV_R(28, R(5)); R(9) = gm_u8(R(4) + R(8)); NV_R(29, R(6)); NV_R(30, 0);
    R(0) = (uint32_t)(int8_t)R(9);
    if (CMPS(R(0), CH_QUOTE) == 0) {
        R(7) = R(8) + R(4); R(0) = gm_u8(R(7) + 1);
        if (CMPS(R(0), CH_QUOTE) == 0) { R(0) = R(8) + 2; gm_set_u32(R(5), R(0)); cv_open_count(GM_PASS, sp, k); return; }
    }
    R(0) = (uint32_t)(int8_t)R(9);
    if (CMPS(R(0), CH_QUOTE) == 0) {           /* (in quotes: leaf code in the volatile registers) */
        R(8) = gm_u32(R(5)); R(7) = 0; R(0) = k->iters; R(8) += 1; gm_set_u32(R(5), R(8));
        for (;;) {
            R(10) = R(3) + R(7); R(12) = 0; ctx->ctr = R(0);
            for (;;) {
                for (uint32_t u = 0; u < k->unroll; u++) {
                    if (u) R(12) += 1;
                    R(8) = gm_u32(R(5)); R(11) = gm_u8(R(4) + R(8)); R(8) = (uint32_t)(int8_t)R(11);
                    const int t = cv_open_char(GM_PASS, k, R(8));
                    if (t == 1) continue;
                    if (t == 0) {
                        const int sec = CMPS(R(6), 0) == 0;
                        R(9) = gm_u32(R(3) + CV_POINT_NUM); R(8) = R(12) + R(10); R(9) = PTOFF(R(9)); R(8) = R(9) + R(8);
                        gm_set_u8(R(8) + (sec ? k->sec : k->reg), (uint8_t)R(11));
                    }
                    R(8) = gm_u32(R(5)); R(8) += 1; gm_set_u32(R(5), R(8));
                }
                R(12) += 1;
                if (--ctx->ctr != 0) { GM_LOOP(); continue; }
                break;
            }
            R(9) = gm_u32(R(5)); R(7) += k->step; NV_R(30, R(30) + 1); R(8) = R(9) + 1; gm_set_u32(R(5), R(8));
            R(8) = (uint32_t)(int8_t)gm_u8(R(4) + R(9));
            if (CMPS(R(8), CH_QUOTE) != 0) { GM_LOOP(); continue; }
            break;
        }
        cv_open_count(GM_PASS, sp, k);
        return;
    }
    if (CMPS(R(0), CH_COMMA) == 0) { cv_open_count(GM_PASS, sp, k); return; }
    NV_R(31, 0); NV_R(25, k->iters);
    for (;;) {                                  /* (one name; then to the next comma) */
        R(4) = R(26) + R(31); R(6) = 0; ctx->ctr = R(25);
        for (;;) {
            for (uint32_t u = 0; u < k->unroll; u++) {
                if (u) R(6) += 1;
                R(0) = gm_u32(R(28)); R(5) = gm_u8(R(27) + R(0)); R(0) = (uint32_t)(int8_t)R(5);
                const int t = cv_open_char(GM_PASS, k, R(0));
                if (t == 1) continue;
                if (t == 0) {
                    const int sec = CMPS(R(29), 0) == 0;
                    R(3) = gm_u32(R(26) + CV_POINT_NUM); R(0) = R(6) + R(4); R(3) = PTOFF(R(3)); R(3) += R(0);
                    gm_set_u8(R(3) + (sec ? k->sec : k->reg), (uint8_t)R(5));
                }
                R(3) = gm_u32(R(28)); R(0) = R(3) + 1; gm_set_u32(R(28), R(0));
            }
            R(6) += 1;
            if (--ctx->ctr != 0) { GM_LOOP(); continue; }
            break;
        }
        NV_R(31, R(31) + k->step); NV_R(30, R(30) + 1);
        for (;;) {
            R(5) = gm_u32(R(28)); R(0) = (uint32_t)(int8_t)gm_u8(R(27) + R(5));
            if (CMPS(R(0), CH_COMMA) == 0) break;
            GM_LOOP();
            R(3) = R(26); R(4) = R(27); BL(k->ra_a, hle_fn_800F5F10);
            if (CMPS(R(3), 0) != 0) break;
            R(3) = gm_u32(R(28)); R(0) = R(3) + 1; gm_set_u32(R(28), R(0));
        }
        R(5) = gm_u32(R(28)); R(0) = (uint32_t)(int8_t)gm_u8(R(27) + R(5));
        if (CMPS(R(0), CH_COMMA) == 0) break;
        R(3) = R(26); R(4) = R(27); BL(k->ra_b, hle_fn_800F5F10);
        if (CMPS(R(3), 0) == 0) { GM_LOOP(); continue; }
        break;
    }
    cv_open_count(GM_PASS, sp, k);
}
/* 0x800F4870 ReadOpenPointName(csv, pos, regularExit) */
static void cv_ReadOpenPointName(GM_CTX) { I2_FN(0x800F4870u); cv_read_open(GM_PASS, gm_frame_sp, &cv_open_point); }
/* 0x800F4B50 ReadOpenRouteName(csv, pos, regularExit) */
static void cv_ReadOpenRouteName(GM_CTX) { I2_FN(0x800F4B50u); cv_read_open(GM_PASS, gm_frame_sp, &cv_open_route); }

/* the end of a field: ',', '"' or CR LF (r10 the character; CR reads the next one into r10) */
static int cv_field_end(GM_CTX, gptr at) {
    return CMPS(R(10), CH_COMMA) == 0 || CMPS(R(10), CH_QUOTE) == 0 ||
           (CMPS(R(10), CH_CR) == 0 && (R(10) = gm_u8(at + 1), CMPS(R(10), CH_LF) == 0));
}
/* 0x800F4DA0 ReadFlagData(csv, pos, regularExit): up to two route animation names (+ their count) */
static void cv_ReadFlagData(GM_CTX) {
    GM_FN(0x800F4DA0u); GM_NV_KEEP;
    R(9) = 0; R(7) = gm_u32(R(5)); R(0) = (uint32_t)(int8_t)gm_u8(R(4) + R(7));
    if (CMPS(R(0), CH_QUOTE) == 0) { R(0) = R(7) + 1; gm_set_u32(R(5), R(0)); R(9) = 1; }
    R(7) = 0; R(0) = 0;
    for (;;) {                                  /* (one name) */
        R(12) = R(3) + R(7); R(8) = 0;
        for (;;) {
            R(10) = gm_u32(R(5)); NV_R(31, gm_u8(R(4) + R(10))); R(11) = R(4) + R(10); R(10) = (uint32_t)(int8_t)R(31);
            if (cv_field_end(GM_PASS, R(11))) {
                int sec = CMPS(R(6), 0) == 0;
                R(10) = gm_u32(R(3) + CV_POINT_NUM); R(11) = R(7) + R(3); R(10) = PTOFF(R(10)); R(10) = R(8) + R(10); R(10) = R(11) + R(10);
                gm_set_u8(R(10) + (sec ? PT_FLAG_SEC : PT_FLAG_REG), (uint8_t)R(0));
                if (CMPS(R(8), 0) > 0) {
                    sec = CMPS(R(6), 0) == 0;
                    const uint32_t off = sec ? PT_FLAG_NUM_SEC : PT_FLAG_NUM_REG;
                    R(10) = gm_u32(R(3) + CV_POINT_NUM); R(10) = PTOFF(R(10)); R(11) = R(3) + R(10);
                    R(10) = gm_u32(R(11) + off); R(10) += 1; gm_set_u32(R(11) + off, R(10));
                }
                break;
            }
            const int sec = CMPS(R(6), 0) == 0;
            R(11) = gm_u32(R(3) + CV_POINT_NUM); R(10) = R(8) + R(12); R(11) = PTOFF(R(11)); R(10) = R(11) + R(10);
            gm_set_u8(R(10) + (sec ? PT_FLAG_SEC : PT_FLAG_REG), (uint8_t)R(31));
            R(10) = gm_u32(R(5)); R(8) += 1; R(10) += 1; gm_set_u32(R(5), R(10));
            GM_LOOP();
        }
        R(11) = gm_u32(R(5)); NV_R(31, gm_u8(R(4) + R(11))); R(12) = R(4) + R(11); R(10) = (uint32_t)(int8_t)R(31);
        if (CMPS(R(10), CH_QUOTE) == 0) { R(0) = R(11) + 1; gm_set_u32(R(5), R(0)); return; }
        if ((CMPS(R(9), 0) == 0 && CMPS(R(10), CH_COMMA) == 0) ||
            (R(10) = (uint32_t)(int8_t)R(31), CMPS(R(10), CH_CR) == 0 && (R(10) = gm_u8(R(12) + 1), CMPS(R(10), CH_LF) == 0))) {
            if (CMPS(R(8), 0) == 0) {           /* (an empty field: past its comma) */
                R(0) = (uint32_t)(int8_t)gm_u8(R(4) + R(11));
                if (CMPS(R(0), CH_COMMA) == 0) { R(3) = gm_u32(R(5)); R(0) = R(3) + 1; gm_set_u32(R(5), R(0)); }
            }
            return;
        }
        R(8) = gm_u32(R(5)); R(7) += PT_FLAG_LEN; R(8) += 1; gm_set_u32(R(5), R(8));
        GM_LOOP();
    }
}

/* ================================================================== the routes' file */
/* 0x800F4F80 ReadAnimeRouteName(csv, pos): the sub-route's name (kept only if no earlier one has it) */
static void cv_ReadAnimeRouteName(GM_CTX) {
    I2_FN(0x800F4F80u);
    gptr sp = gm_frame_sp;
    R(6) = gm_u32(R(3) + CV_SUBROUTE_NUM); R(7) = R(3) + CV_HI; R(0) = gm_u32(R(5)); NV_R(26, R(3));
    R(6) = (uint32_t)((int32_t)R(6) * CV_SUB_SIZE); NV_R(25, R(5)); R(3) = sp + 8; R(4) += R(0); R(6) = R(7) + R(6);
    R(5) = ROUTE_NAME_FIELD; NV_R(28, R(6) + SUB_NAME);
    BL(0x800F4FC4u, hle_fn_800F3460);
    R(4) = gm_u32(R(26) + CV_SUBROUTE_NUM); NV_R(30, R(26) + CV_HI); NV_R(31, R(3)); NV_R(27, 0);
    NV_R(29, R(4) - 1); NV_R(26, 0); NV_R(30, R(30) + SUB_NAME);
    while (CMPS(R(26), R(29)) < 0) {
        GM_LOOP();
        R(3) = R(30); R(4) = sp + 8; R(5) = ROUTE_NAME_FIELD;
        BL(0x800F4FF4u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) NV_R(27, 1);
        NV_R(30, R(30) + CV_SUB_SIZE); NV_R(26, R(26) + 1);
    }
    if (CMPS(R(27), 0) == 0) { R(3) = R(28); R(4) = sp + 8; R(5) = ROUTE_NAME_FIELD; BL(0x800F5028u, strncpy_802E19F8); }
    R(0) = gm_u32(R(25)); R(11) = sp + 64; R(0) += R(31); gm_set_u32(R(25), R(0));
}
/* 0x800F5050 ReadAction(csv, pos): the sub-route's action by its (Shift-JIS) name */
static void cv_ReadAction(GM_CTX) {
    I2_FN(0x800F5050u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(5)); NV_R(28, R(3)); R(3) = sp + 8; R(0) = gm_u32(R(5)); R(5) = ACTION_FIELD; R(4) += R(0);
    BL(0x800F5088u, hle_fn_800F3460);
    R(4) = gm_u32(R(29)); R(0) = R(28) + CV_HI; R(3) = R(4) + R(3); gm_set_u32(R(29), R(3));
    R(3) = gm_u32(R(28) + CV_SUBROUTE_NUM); NV_R(30, (uint32_t)((int32_t)R(3) * CV_SUB_SIZE)); R(3) = R(0) + R(30);
    R(0) = gm_u8(R(3) + SUB_NAME);
    if (CMPS(R(0), CH_ZERO) == 0) return;
    NV_R(31, ACTION_NAMES); NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(31));
        if (CMPS(R(3), 0) == 0) return;
        GM_LOOP();
        R(4) = sp + 8; BL(0x800F50C8u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(4) = ACTION_VALUES; R(0) = R(28) + CV_HI; R(5) = LSL2(R(29)); R(3) = R(0) + R(30);
            R(0) = gm_u32(R(4) + R(5)); gm_set_u32(R(3) + SUB_ACTION, R(0));
            return;
        }
        NV_R(31, R(31) + 4); NV_R(29, R(29) + 1);
    }
}
/* the route flags: "A" / "B" / "C" -> bits 1 / 2 / 4 */
static const cv_type_t cv_route_flags[] = {
    { 0x80428A8Cu, 0x1, 0x800F5228u }, { 0x80428A90u, 0x2, 0x800F5250u }, { 0x80428A94u, 0x4, 0x800F5278u },
};
/* 0x800F5130 ReadRouteFlag(csv, pos): the sub-route's flags (one, or several in quotes) */
static void cv_ReadRouteFlag(GM_CTX) {
    I2_FN(0x800F5130u);
    gptr sp = gm_frame_sp;
    R(6) = gm_u32(R(5)); NV_R(26, R(3)); NV_R(27, R(4)); NV_R(28, R(5)); R(7) = gm_u8(R(4) + R(6)); R(0) = (uint32_t)(int8_t)R(7);
    if (CMPS(R(0), CH_CR) == 0) {
        R(3) = R(6) + R(4); R(0) = gm_u8(R(3) + 1);
        if (CMPS(R(0), CH_LF) == 0) { R(11) = sp + 80; return; }
    }
    R(0) = (uint32_t)(int8_t)R(7); NV_R(29, 0);
    if (CMPS(R(0), CH_QUOTE) == 0) { R(3) = gm_u32(R(5)); NV_R(29, 1); R(0) = R(3) + 1; gm_set_u32(R(5), R(0)); }
    NV_R(31, sp + TYPE_BUF); NV_R(30, 0);
    for (;;) {                                  /* (each flag) */
        R(4) = sp + TYPE_BUF; R(6) = 0;
        for (;;) {
            R(0) = gm_u32(R(28)); R(5) = gm_u8(R(27) + R(0)); R(3) = R(27) + R(0); R(0) = (uint32_t)(int8_t)R(5);
            if (CMPS(R(0), CH_COMMA) == 0 || CMPS(R(0), CH_QUOTE) == 0 ||
                (CMPS(R(0), CH_CR) == 0 && (R(0) = gm_u8(R(3) + 1), CMPS(R(0), CH_LF) == 0))) {
                gm_set_u8(R(31) + R(6), (uint8_t)R(30)); break;
            }
            gm_set_u8(R(4), (uint8_t)R(5)); R(4) += 1; R(6) += 1;
            R(3) = gm_u32(R(28)); R(0) = R(3) + 1; gm_set_u32(R(28), R(0));
            GM_LOOP();
        }
        R(0) = gm_u32(R(26) + CV_SUBROUTE_NUM); R(0) = (uint32_t)((int32_t)R(0) * CV_SUB_SIZE); NV_R(25, R(26) + R(0));
        R(3) = R(25) + CV_HI; R(0) = gm_u8(R(3) + SUB_NAME);
        if (CMPS(R(0), CH_ZERO) != 0) {
            for (size_t k = 0; k < sizeof cv_route_flags / sizeof *cv_route_flags; k++) {
                R(3) = R(31); R(4) = cv_route_flags[k].str; BL(cv_route_flags[k].ra, hle_strcmp);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(25) + CV_HI; R(0) = gm_u8(R(3) + SUB_FLAGS); R(0) |= cv_route_flags[k].bit;
                    gm_set_u8(R(3) + SUB_FLAGS, (uint8_t)R(0)); break;
                }
            }
        }
        R(3) = gm_u32(R(28)); R(5) = gm_u8(R(27) + R(3)); R(4) = R(27) + R(3); R(0) = (uint32_t)(int8_t)R(5);
        if (CMPS(R(0), CH_QUOTE) == 0) { R(0) = R(3) + 1; gm_set_u32(R(28), R(0)); break; }
        if (CMPS(R(29), 0) == 0 && CMPS(R(0), CH_COMMA) == 0) break;
        R(0) = (uint32_t)(int8_t)R(5);
        if (CMPS(R(0), CH_CR) == 0 && (R(0) = gm_u8(R(4) + 1), CMPS(R(0), CH_LF) == 0)) break;
        R(3) = gm_u32(R(28)); R(0) = R(3) + 1; gm_set_u32(R(28), R(0));
        GM_LOOP();
    }
    R(11) = sp + 80;
}
/* 0x800F5310 GetActionLabel(route): a sub-route's action by name, -1 */
static void cv_GetActionLabel(GM_CTX) {
    I2_FN(0x800F5310u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + CV_HI); NV_R(30, gm_u32(R(3) + CV_SUBROUTE_NUM)); NV_R(27, R(3)); NV_R(28, R(4)); NV_R(29, 0);
    NV_R(31, R(31) + SUB_NAME);
    while (CMPS(R(29), R(30)) < 0) {
        GM_LOOP();
        R(3) = R(31); R(4) = R(28); BL(0x800F534Cu, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(0) = (uint32_t)((int32_t)R(29) * CV_SUB_SIZE); R(3) = R(27) + CV_HI; R(3) += R(0);
            R(3) = gm_u32(R(3) + SUB_ACTION); R(11) = sp + 32; return;
        }
        NV_R(31, R(31) + CV_SUB_SIZE); NV_R(29, R(29) + 1);
    }
    R(3) = 0xFFFFFFFFu; R(11) = sp + 32;
}
/* 0x800F53A0 GetIndexFromPointName(name): -1 */
static void cv_GetIndexFromPointName(GM_CTX) {
    I2_FN(0x800F53A0u);
    NV_R(31, R(3) + PT_NAME); NV_R(29, 0); NV_R(28, R(4)); NV_R(30, gm_u32(R(3) + CV_POINT_NUM));
    while (CMPS(R(29), R(30)) < 0) {
        GM_LOOP();
        R(3) = R(31); R(4) = R(28); BL(0x800F53DCu, hle_strcmp);
        if (CMPS(R(3), 0) == 0) { R(3) = R(29); return; }
        NV_R(31, R(31) + CV_PT_SIZE); NV_R(29, R(29) + 1);
    }
    R(3) = 0xFFFFFFFFu;
}

/* ================================================================== from the map model */
/* a node's name (0 if none: offset 0) - r0 the offset, into register d */
static void cv_node_name(GM_CTX, int d) {
    R(0) = gm_u32(R(3) + NODE_NAME);
    if (CMPS(R(0), 0) != 0) R(d) = R(3) + R(0); else R(d) = 0;
}
/* 0x800F5420 addKeyPoint(model): each "K..." node a point */
static void cv_addKeyPoint(GM_CTX) {
    I2_FN(0x800F5420u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3)); R(3) = R(4); BL(0x800F5440u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3)); NV_R(31, 0);
    for (;;) {
        R(3) = sp + 8; BL(0x800F54ACu, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(31); R(3) = sp + 8; BL(0x800F5458u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        cv_node_name(GM_PASS, 4);
        R(0) = gm_u8(R(4));
        if (CMPS(R(0), CH_K) == 0) {
            R(0) = gm_u32(R(30) + CV_POINT_NUM); R(5) = POINT_NAME_FIELD; R(0) = PTOFF(R(0)); R(3) = R(30) + R(0); R(3) += PT_NAME;
            BL(0x800F5494u, strncpy_802E19F8);
            R(3) = gm_u32(R(30) + CV_POINT_NUM); R(0) = R(3) + 1; gm_set_u32(R(30) + CV_POINT_NUM, R(0));
        }
        NV_R(31, R(31) + 1);
    }
}
/* the current route (+ 20's): r3 = its address */
static void cv_cur_route(GM_CTX, int d) {
    R(0) = gm_u32(R(30) + CV_ROUTE_NUM); R(d) = R(30) + CV_HI; R(0) = (uint32_t)((int32_t)R(0) * CV_ROUTE_SIZE);
}
/* 0x800F54D0 SetRouteInfo(model): each "Rnnnnmmmm" node a route - its child points from the
   sub-routes (counted, then appended), reversed, then the node's own children */
static void cv_SetRouteInfo(GM_CTX) {
    I2_FN(0x800F54D0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3)); R(3) = R(4); BL(0x800F54F4u, hle_fn_80168400);
    gm_set_u32(sp + 12, R(3)); NV_R(31, 0);
    for (;;) {
        R(3) = sp + 12; BL(0x800F5680u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(31), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(31); R(3) = sp + 12; BL(0x800F550Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        gm_set_u32(sp + 8, R(3));
        R(0) = gm_u32(R(3) + NODE_NAME);
        NV_R(29, CMPS(R(0), 0) != 0 ? R(3) + R(0) : 0);
        R(3) = R(29); BL(0x800F5530u, strlen_802DC69C);
        int ok = CMPU(R(3), RNODE_NAME_LEN) == 0;
        if (ok) { R(0) = gm_u8(R(29)); ok = CMPS(R(0), CH_R) == 0; }
        if (ok) { R(3) = gm_u8(R(29) + RNODE_DIGIT_A); R(0) = (R(3) - CH_ZERO) & 0xFF; ok = CMPU(R(0), 9) <= 0; }
        if (ok) { R(3) = gm_u8(R(29) + RNODE_DIGIT_B); R(0) = (R(3) - CH_ZERO) & 0xFF; ok = CMPU(R(0), 9) <= 0; }
        if (ok) {
            cv_cur_route(GM_PASS, 3); R(4) = R(29); R(5) = ROUTE_NAME_FIELD; R(3) += R(0); R(3) += ROUTE_NAME;
            BL(0x800F558Cu, strncpy_802E19F8);
            cv_cur_route(GM_PASS, 3); R(4) = sp + 24; R(3) += R(0); R(3) += ROUTE_NAME;
            BL(0x800F55A8u, hle_GetStartPointNameFromRouteName__6dWmLibFPCcPc);
            cv_cur_route(GM_PASS, 3); R(4) = sp + 16; R(3) += R(0); R(3) += ROUTE_NAME;
            BL(0x800F55C4u, hle_GetEndPointNameFromRouteName__6dWmLibFPCcPc);
            cv_cur_route(GM_PASS, 3); R(4) = 20; R(3) += R(0); R(3) += ROUTE_NAME;
            BL(0x800F55E0u, hle_fn_800F59E0);
            cv_cur_route(GM_PASS, 6); R(3) = R(30); R(4) = sp + 24; R(5) = sp + 16; R(7) = 20; R(8) = 1;
            R(6) += R(0); R(6) += ROUTE_NAME;
            BL(0x800F560Cu, hle_fn_800F5C10);
            cv_cur_route(GM_PASS, 6); R(3) = R(30); R(4) = sp + 24; R(5) = sp + 16; R(7) = 20; R(8) = 1;
            R(6) += R(0); R(6) += ROUTE_NAME;
            BL(0x800F5638u, hle_fn_800F5A90);
            R(5) = gm_u32(R(30) + CV_ROUTE_NUM); R(4) = R(30) + CV_HI; R(3) = R(30); R(5) += 1; gm_set_u32(R(30) + CV_ROUTE_NUM, R(5));
            R(0) = R(5) - 1; R(0) = (uint32_t)((int32_t)R(0) * CV_ROUTE_SIZE); R(4) += R(0); R(4) += ROUTE_NAME;
            BL(0x800F5660u, hle_fn_800F5E60);
            R(5) = gm_u32(R(30) + CV_ROUTE_NUM); R(3) = R(30); R(4) = sp + 8; R(5) -= 1;
            BL(0x800F5674u, hle_fn_800F5D40);
        }
        NV_R(31, R(31) + 1);
    }
}

/* ================================================================== the getters */
/* 0x800F56B0 GetPointName(idx) */
static void cv_GetPointName(GM_CTX) { R(0) = PTOFF(R(4)); R(3) += R(0); R(3) += PT_NAME; }
/* name arrays by exit: (regularExit, idx, i) -> + idx x 448 + i x len + (reg / sec) */
static void cv_exit_name(GM_CTX, uint32_t len, uint32_t reg, uint32_t sec) {
    const int s = CMPS(R(4), 0) == 0;
    R(4) = PTOFF(R(5));
    if (len == PT_OPEN_LEN) { R(0) = LSL2(R(6)); R(0) += R(6); } else R(0) = (uint32_t)((int32_t)R(6) * (int32_t)len);
    R(3) += R(4); R(3) += R(0); R(3) += s ? sec : reg;
}
/* counts by exit: (regularExit, idx) -> the word at reg / sec */
static void cv_exit_word(GM_CTX, uint32_t reg, uint32_t sec) {
    const int s = CMPS(R(4), 0) == 0;
    R(0) = PTOFF(R(5)); R(3) += R(0); R(3) = gm_u32(R(3) + (s ? sec : reg));
}
static void cv_point_and(GM_CTX, uint32_t off) { R(0) = PTOFF(R(4)); R(3) += R(0); R(0) = gm_u32(R(3) + off); R(3) = R(5) & R(0); }
static void cv_sub(GM_CTX, uint32_t size) { R(0) = (uint32_t)((int32_t)R(4) * (int32_t)size); R(3) += CV_HI; R(3) += R(0); }
/* 0x800F5810 GetChildPointName(idx, childIdx) */
static void cv_GetChildPointName(GM_CTX) {
    R(4) = (uint32_t)((int32_t)R(4) * CV_ROUTE_SIZE); R(3) += CV_HI; R(0) = LSL2(R(5)); R(3) += R(4); R(0) += R(5);
    R(3) = gm_u32(R(3) + ROUTE_CHILD); R(3) += R(0);
}
/* 0x800F5850 GetSubRouteIdx(pointA, pointB): the sub-route between two points (either way), -1 */
static void cv_GetSubRouteIdx(GM_CTX) {
    I2_FN(0x800F5850u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3)); NV_R(27, R(4)); NV_R(28, R(5)); NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(26) + CV_SUBROUTE_NUM);
        if (CMPS(R(31), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(26); R(4) = R(31); BL(0x800F5884u, hle_fn_800F5830);
        NV_R(30, R(3) + 1);
        R(3) = R(26); R(4) = R(31); BL(0x800F5894u, hle_fn_800F5830);
        NV_R(29, R(3) + 5);
        R(3) = R(30); R(4) = R(27); R(5) = NAME_CMP; BL(0x800F58A8u, hle_strncmp);
        int hit = 0;
        if (CMPS(R(3), 0) == 0) { R(3) = R(29); R(4) = R(28); R(5) = NAME_CMP; BL(0x800F58C0u, hle_strncmp); hit = CMPS(R(3), 0) == 0; }
        if (!hit) {
            R(3) = R(29); R(4) = R(27); R(5) = NAME_CMP; BL(0x800F58D8u, hle_strncmp);
            if (CMPS(R(3), 0) == 0) { R(3) = R(30); R(4) = R(28); R(5) = NAME_CMP; BL(0x800F58F0u, hle_strncmp); hit = CMPS(R(3), 0) == 0; }
        }
        if (hit) { R(3) = R(31); R(11) = sp + 32; return; }
        NV_R(31, R(31) + 1);
    }
    R(3) = 0xFFFFFFFFu; R(11) = sp + 32;
}

/* ================================================================== the routes' child points */
/* 0x800F59E0 initRouteStruct(route, count): count names of 5 bytes on the heap, cleared */
static void cv_initRouteStruct(GM_CTX) {
    I2_FN(0x800F59E0u);
    R(0) = LSL2(R(4)); NV_R(29, R(4)); NV_R(28, R(3)); R(3) = R(0) + R(4);
    BL(0x800F5A10u, __nwa__FUl_802B9250);
    gm_set_u32(R(28) + RT_CHILD, R(3)); NV_R(30, 0); NV_R(31, 0);
    while (CMPS(R(30), R(29)) < 0) {
        GM_LOOP();
        R(0) = gm_u32(R(28) + RT_CHILD); R(4) = 0; R(5) = PT_OPEN_LEN; R(3) = R(0) + R(31);
        BL(0x800F5A34u, memset_800046B4);
        NV_R(31, R(31) + PT_OPEN_LEN); NV_R(30, R(30) + 1);
    }
    R(3) = 0x20000u; R(4) = 0; R(0) = ROUTE_NSUB_NONE;
    gm_set_u32(R(28) + RT_CHILD_NUM, R(4)); gm_set_u32(R(28) + RT_NSUB, R(0));
}
/* the start / end point names of the sub-route at r (into sp + a), compared with a name over 4 */
static int cv_route_end(GM_CTX, gptr sp, int r, uint32_t a, int end, int name, const uint32_t ra[2]) {
    R(3) = R(r); R(4) = sp + a;
    if (end) BL(ra[0], hle_GetEndPointNameFromRouteName__6dWmLibFPCcPc);
    else BL(ra[0], hle_GetStartPointNameFromRouteName__6dWmLibFPCcPc);
    R(4) = R(name); R(3) = sp + a; R(5) = NAME_CMP; BL(ra[1], hle_strncmp);
    return CMPS(R(3), 0) == 0;
}
/* 0x800F5A90 appendChildFromSubRoute(start, end, route, maxLevel, resetLevel): the path's points
   appended (the length found by findSubRoutesForRoute first) */
static void cv_appendChildFromSubRoute(GM_CTX) {
    I2_FN(0x800F5A90u);
    gptr sp = gm_frame_sp;
    const int reset = CMPS(R(8), 0) != 0;
    NV_R(24, R(3)); NV_R(25, R(4)); NV_R(26, R(5)); NV_R(30, R(6)); NV_R(27, R(7)); NV_R(31, 0);
    if (reset) { R(0) = 0; gm_set_u32(DEPTH_APPEND, R(0)); }
    R(4) = gm_u32(DEPTH_APPEND); R(4) += 1; gm_set_u32(DEPTH_APPEND, R(4));
    if (CMPS(R(4), R(7)) >= 0) { R(0) = R(4) - 1; gm_set_u32(DEPTH_APPEND, R(0)); R(3) = 0; R(11) = sp + 64; return; }
    NV_R(29, R(3) + CV_HI); NV_R(28, 0); NV_R(29, R(29) + SUB_NAME);
    for (;;) {
        R(0) = gm_u32(R(24) + CV_SUBROUTE_NUM);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        static const uint32_t ra_s[2] = { 0x800F5B0Cu, 0x800F5B1Cu }, ra_e[2] = { 0x800F5B30u, 0x800F5B40u };
        if (cv_route_end(GM_PASS, sp, 29, 16, 0, 25, ra_s)) {
            if (cv_route_end(GM_PASS, sp, 29, 8, 1, 26, ra_e)) {
                R(3) = gm_u32(R(30) + RT_NSUB); R(0) = gm_u32(DEPTH_APPEND);
                if (CMPS(R(3), R(0)) == 0) NV_R(31, 1);
                break;
            }
            R(3) = R(24); R(5) = R(26); R(6) = R(30); R(7) = R(27); R(4) = sp + 8; R(8) = 0;
            BL(0x800F5B7Cu, hle_fn_800F5A90);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(30) + RT_CHILD_NUM); R(4) = sp + 8; R(6) = gm_u32(R(30) + RT_CHILD); R(5) = NAME_CMP;
                R(0) = LSL2(R(3)); R(0) += R(3); R(3) = R(6) + R(0);
                BL(0x800F5BA4u, strncpy_802E19F8);
                R(3) = gm_u32(R(30) + RT_CHILD_NUM); R(5) = CH_ZERO; R(4) = gm_u32(R(30) + RT_CHILD); NV_R(31, 1);
                R(0) = LSL2(R(3)); R(0) += R(3); R(3) = R(4) + R(0); gm_set_u8(R(3) + PT_OPEN_LEN, (uint8_t)R(5));   /* ('0' at the next name) */
                R(3) = gm_u32(R(30) + RT_CHILD_NUM); R(0) = R(3) + 1; gm_set_u32(R(30) + RT_CHILD_NUM, R(0));
                break;
            }
        }
        NV_R(29, R(29) + CV_SUB_SIZE); NV_R(28, R(28) + 1);
    }
    R(4) = gm_u32(DEPTH_APPEND); R(3) = R(31); R(0) = R(4) - 1; gm_set_u32(DEPTH_APPEND, R(0));
    R(11) = sp + 64;
}
/* 0x800F5C10 findSubRoutesForRoute(start, end, route, maxLevel, resetLevel): the shortest path's
   length into the route (+ 20) */
static void cv_findSubRoutesForRoute(GM_CTX) {
    I2_FN(0x800F5C10u);
    gptr sp = gm_frame_sp;
    const int reset = CMPS(R(8), 0) != 0;
    NV_R(24, R(3)); NV_R(25, R(4)); NV_R(26, R(5)); NV_R(27, R(6)); NV_R(28, R(7));
    if (reset) { R(0) = 0; gm_set_u32(DEPTH_FIND, R(0)); }
    R(4) = gm_u32(DEPTH_FIND); NV_R(30, 0); R(4) += 1; gm_set_u32(DEPTH_FIND, R(4));
    if (CMPS(R(4), R(7)) >= 0) { R(0) = R(4) - 1; gm_set_u32(DEPTH_FIND, R(0)); R(3) = 0; R(11) = sp + 64; return; }
    NV_R(31, R(3) + CV_HI); NV_R(29, 0); NV_R(31, R(31) + SUB_NAME);
    for (;;) {
        R(0) = gm_u32(R(24) + CV_SUBROUTE_NUM);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        static const uint32_t ra_s[2] = { 0x800F5C8Cu, 0x800F5C9Cu }, ra_e[2] = { 0x800F5CB0u, 0x800F5CC0u };
        if (cv_route_end(GM_PASS, sp, 31, 16, 0, 25, ra_s)) {
            if (cv_route_end(GM_PASS, sp, 31, 8, 1, 26, ra_e)) {
                R(3) = gm_u32(DEPTH_FIND); R(0) = gm_u32(R(27) + RT_NSUB);
                if (CMPS(R(0), R(3)) > 0) gm_set_u32(R(27) + RT_NSUB, R(3));
                NV_R(30, 1);
                break;
            }
            R(3) = R(24); R(5) = R(26); R(6) = R(27); R(7) = R(28); R(4) = sp + 8; R(8) = 0;
            BL(0x800F5D00u, hle_fn_800F5C10);
        }
        NV_R(31, R(31) + CV_SUB_SIZE); NV_R(29, R(29) + 1);
    }
    R(4) = gm_u32(DEPTH_FIND); R(3) = R(30); R(0) = R(4) - 1; gm_set_u32(DEPTH_FIND, R(0));
    R(11) = sp + 64;
}
/* the next sibling node (0: none), from register s into d */
static void cv_node_next(GM_CTX, int s, int d) {
    R(0) = gm_u32(R(s) + NODE_NEXT);
    if (CMPS(R(0), 0) != 0) R(d) = R(s) + R(0); else R(d) = 0;
}
/* 0x800F5D40 appendChildFromModel(node, routeIdx): the route node's children (when there are at
   least as many as the sub-route path gave) become its child points */
static void cv_appendChildFromModel(GM_CTX) {
    I2_FN(0x800F5D40u);
    R(6) = gm_u32(R(4));
    cv_node_next(GM_PASS, 6, 4);
    R(7) = 0;
    while (CMPS(R(4), 0) != 0) {                /* (count the children) */
        GM_LOOP();
        R(0) = gm_u32(R(4) + NODE_NEXT); R(7) += 1;
        if (CMPS(R(0), 0) != 0) R(4) += R(0); else R(4) = 0;
    }
    R(5) = (uint32_t)((int32_t)R(5) * CV_ROUTE_SIZE); R(0) = R(3) + CV_HI; R(4) = R(0) + R(5);
    R(0) = gm_u32(R(4) + ROUTE_CHILD_NUM);
    if (CMPS(R(7), R(0)) < 0) return;
    cv_node_next(GM_PASS, 6, 30);
    R(3) += R(5); R(0) = 0; gm_set_u32(R(4) + ROUTE_CHILD_NUM, R(0)); NV_R(31, R(3) + CV_HI);
    while (CMPS(R(30), 0) != 0) {
        GM_LOOP();
        R(5) = gm_u32(R(30) + NODE_NAME); R(3) = gm_u32(R(31) + ROUTE_CHILD_NUM);
        const int has = CMPS(R(5), 0) != 0;
        R(4) = gm_u32(R(31) + ROUTE_CHILD); R(0) = LSL2(R(3)); R(0) += R(3); R(3) = R(4) + R(0);
        R(4) = has ? R(30) + R(5) : 0;
        R(5) = PT_OPEN_LEN; BL(0x800F5E14u, strncpy_802E19F8);
        R(3) = gm_u32(R(31) + ROUTE_CHILD_NUM); R(0) = R(3) + 1; gm_set_u32(R(31) + ROUTE_CHILD_NUM, R(0));
        cv_node_next(GM_PASS, 30, 30);
    }
}
/* 0x800F5E60 adjustChildInfo(route): its child points reversed */
static void cv_adjustChildInfo(GM_CTX) {
    I2_FN(0x800F5E60u);
    gptr sp = gm_frame_sp;
    NV_R(28, gm_u32(R(4) + RT_CHILD_NUM)); NV_R(26, R(4));
    if (CMPS(R(28), 1) > 0) {
        R(0) = i2_rotl(R(28), 1) & 1; NV_R(27, 0); R(0) += R(28); NV_R(31, 0);
        ctx->xer_ca = (int32_t)R(0) < 0 && (R(0) & 1); NV_R(30, (uint32_t)((int32_t)R(0) >> 1));
        while (CMPS(R(27), R(30)) < 0) {
            GM_LOOP();
            R(0) = gm_u32(R(26) + RT_CHILD); R(3) = SWAP_BUF; R(5) = PT_OPEN_LEN; R(4) = R(0) + R(31);
            BL(0x800F5EB0u, strncpy_802E19F8);
            R(3) = R(28) - R(27); R(6) = gm_u32(R(26) + RT_CHILD); R(4) = R(3) - 1; R(5) = PT_OPEN_LEN;
            R(0) = LSL2(R(4)); R(3) = R(6) + R(31); NV_R(29, R(0) + R(4)); R(4) = R(6) + R(29);
            BL(0x800F5ED4u, strncpy_802E19F8);
            R(0) = gm_u32(R(26) + RT_CHILD); R(4) = SWAP_BUF; R(5) = PT_OPEN_LEN; R(3) = R(0) + R(29);
            BL(0x800F5EE8u, strncpy_802E19F8);
            NV_R(31, R(31) + PT_OPEN_LEN); NV_R(27, R(27) + 1);
        }
    }
    R(11) = sp + 32;
}
/* 0x800F5F40: the unit's static object */
static void cv_sinit(GM_CTX) {
    I2_FN(0x800F5F40u);
    wmu_sinit(ctx, base, gm_frame_sp, CV_STATIC, CV_STATIC_WORD, cv_static_f, CV_STATIC_DTOR,
              CV_STATIC_REC, 0x800F5F98u, CV_STATIC_WORD2, CV_STATIC_P);
}

/* ================================================================== hle entry points
   Verified memory: the object (and the depth counters / the swap buffer for the searches).
   Left out of RT_GM_VERIFY: the static init / destroy, the deleting destructor and
   initRouteStruct (they allocate / free), SetRouteInfo (it allocates through initRouteStruct),
   and the two recursive searches (a verified call verifies each nested one: 2^depth runs) - the
   strict A/B covers them. */
#define A(i) GM_ARG(i)
#define CV_MEM A(0), CV_SIZE
static void cv_selftest(GM_CTX);
GM_HLE_INT (fn_800F3460, A(0), 0x400)                   { cv_read(GM_PASS); }
GM_HLE_INT (fn_800F3500, 0, 0)                          { cv_dtor(GM_PASS); }
GM_HLE_VOID(fn_800F35A0, CV_MEM)                        { cv_initialize(GM_PASS); }
GM_HLE_VOID(fn_800F35E0, CV_MEM)                        { cv_RouteInfoInit(GM_PASS); }
GM_HLE_VOID(fn_800F39D0, CV_MEM)                        { cv_ReadCsvData(GM_PASS); }
GM_HLE_VOID(fn_800F3E20, CV_MEM, A(2), 4)               { cv_ReadPointName(GM_PASS); }
GM_HLE_VOID(fn_800F3E80, CV_MEM, A(2), 4)               { cv_ReadPointType(GM_PASS); }
GM_HLE_VOID(fn_800F4870, CV_MEM, A(2), 4)               { cv_ReadOpenPointName(GM_PASS); }
GM_HLE_VOID(fn_800F4B50, CV_MEM, A(2), 4)               { cv_ReadOpenRouteName(GM_PASS); }
GM_HLE_VOID(fn_800F4DA0, CV_MEM, A(2), 4)               { cv_ReadFlagData(GM_PASS); }
GM_HLE_VOID(fn_800F4F80, CV_MEM, A(2), 4)               { cv_ReadAnimeRouteName(GM_PASS); }
GM_HLE_VOID(fn_800F5050, CV_MEM, A(2), 4)               { cv_ReadAction(GM_PASS); }
GM_HLE_VOID(fn_800F5130, CV_MEM, A(2), 4)               { cv_ReadRouteFlag(GM_PASS); }
GM_HLE_INT (fn_800F5310, 0, 0)                          { cv_GetActionLabel(GM_PASS); }
GM_HLE_INT (fn_800F53A0, 0, 0)                          { cv_GetIndexFromPointName(GM_PASS); }
GM_HLE_VOID(fn_800F5420, CV_MEM)                        { cv_addKeyPoint(GM_PASS); }
GM_HLE_VOID(fn_800F54D0, 0, 0)                          { cv_SetRouteInfo(GM_PASS); }
GM_HLE_INT (fn_800F56B0, 0, 0)                          { cv_GetPointName(GM_PASS); }
GM_HLE_INT (fn_800F56C0, 0, 0)                          { cv_exit_name(GM_PASS, PT_OPEN_LEN, PT_OPEN_REG, PT_OPEN_SEC); }
GM_HLE_INT (fn_800F5700, 0, 0)                          { cv_exit_word(GM_PASS, PT_OPEN_NUM_REG, PT_OPEN_NUM_SEC); }
GM_HLE_INT (fn_800F5730, 0, 0)                          { cv_exit_name(GM_PASS, PT_ROUTE_LEN, PT_ROUTE_REG, PT_ROUTE_SEC); }
GM_HLE_INT (fn_800F5770, 0, 0)                          { cv_exit_word(GM_PASS, PT_ROUTE_NUM_REG, PT_ROUTE_NUM_SEC); }
GM_HLE_INT (fn_800F57A0, 0, 0)                          { cv_point_and(GM_PASS, PT_FLAGS); }
GM_HLE_INT (fn_800F57C0, 0, 0)                          { cv_point_and(GM_PASS, PT_ENEMY); }
GM_HLE_INT (fn_800F57E0, 0, 0)                          { R(0) = PTOFF(R(4)); R(3) += R(0); R(3) = gm_u8(R(3) + PT_PARAM); }
GM_HLE_INT (fn_800F57F0, 0, 0)                          { cv_sub(GM_PASS, CV_ROUTE_SIZE); R(3) += ROUTE_NAME; }
GM_HLE_INT (fn_800F5810, 0, 0)                          { cv_GetChildPointName(GM_PASS); }
GM_HLE_INT (fn_800F5830, 0, 0)                          { cv_sub(GM_PASS, CV_SUB_SIZE); R(3) += SUB_NAME; }
GM_HLE_INT (fn_800F5850, 0, 0)                          { cv_GetSubRouteIdx(GM_PASS); }
GM_HLE_INT (fn_800F5930, 0, 0)                          { cv_sub(GM_PASS, CV_ROUTE_SIZE); R(3) = gm_u32(R(3) + ROUTE_CHILD_NUM); }
GM_HLE_INT (fn_800F5950, 0, 0)                          { cv_sub(GM_PASS, CV_SUB_SIZE); R(3) = gm_u8(R(3) + SUB_FLAGS); }
GM_HLE_INT (fn_800F5970, 0, 0)                          { cv_exit_word(GM_PASS, PT_FLAG_NUM_REG, PT_FLAG_NUM_SEC); }
GM_HLE_INT (fn_800F59A0, 0, 0)                          { cv_exit_name(GM_PASS, PT_FLAG_LEN, PT_FLAG_REG, PT_FLAG_SEC); }
GM_HLE_VOID(fn_800F59E0, 0, 0)                          { cv_initRouteStruct(GM_PASS); }
GM_HLE_VOID(fn_800F5A80, 0, 0)                          { R(3) = gm_u32(R(3) + RT_CHILD); hle___dla__FPv(ctx, base); }   /* destroyRouteStruct */
GM_HLE_INT (fn_800F5A90, CV_MEM, DEPTH_APPEND, 4, A(3), CV_ROUTE_SIZE, gm_u32(A(3) + RT_CHILD), 0x400) { cv_appendChildFromSubRoute(GM_PASS); }
GM_HLE_INT (fn_800F5C10, DEPTH_FIND, 4, A(3), CV_ROUTE_SIZE) { cv_findSubRoutesForRoute(GM_PASS); }
GM_HLE_VOID(fn_800F5D40, CV_MEM, gm_u32(A(0) + CV_HI + ROUTE_CHILD + CV_ROUTE_SIZE * A(2)), 0x400) { cv_appendChildFromModel(GM_PASS); }
GM_HLE_VOID(fn_800F5E60, SWAP_BUF, 8, gm_u32(A(1) + RT_CHILD), 0x400) { cv_adjustChildInfo(GM_PASS); }
GM_HLE_INT (fn_800F5F10, 0, 0)                          { cv_isLineEnd(GM_PASS); }
GM_HLE_VOID(fn_800F5F40, 0, 0)                          { cv_selftest(GM_PASS); cv_sinit(GM_PASS); }   /* (RT_GM_SELFTEST=wmcsv) */
GM_HLE_VOID(fn_800F5FB0, 0, 0)                          { wmu_destroy(ctx, base, CV_STATIC); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmcsv)
   The getters and the field readers over a scratch object (points / sub-routes / routes at
   random, counts in range) and a scratch CSV text of random fields (names, quoted lists, the type
   and flag names, commas, CR LF). */
#define CV_SCRATCH          0x80380000u
#define CSV_SCRATCH         (CV_SCRATCH + CV_SIZE + 0x100)
#define CSV_LEN             0x200
#define POS_SCRATCH         (CSV_SCRATCH + CSV_LEN + 0x40)
#define CV_SCRATCH_LEN      (POS_SCRATCH + 0x10 - CV_SCRATCH)
static const gm_test_t cv_tests[] = {
    GM_TEST(fn_800F56B0, 0, "p"), GM_TEST(fn_800F56C0, 0, "bpk"), GM_TEST(fn_800F5700, 0, "bp"),
    GM_TEST(fn_800F5730, 0, "bpk"), GM_TEST(fn_800F5770, 0, "bp"), GM_TEST(fn_800F57A0, 0, "pr"),
    GM_TEST(fn_800F57C0, 0, "pr"), GM_TEST(fn_800F57E0, 0, "p"), GM_TEST(fn_800F57F0, 0, "o"),
    GM_TEST(fn_800F5810, 0, "ok"), GM_TEST(fn_800F5830, 0, "s"), GM_TEST(fn_800F5930, 0, "o"),
    GM_TEST(fn_800F5950, 0, "s"), GM_TEST(fn_800F5970, 0, "bp"), GM_TEST(fn_800F59A0, 0, "bpk"),
    GM_TEST(fn_800F5F10, 0, "CP"), GM_TEST(fn_800F3460, 0, "!BCn"), GM_TEST(fn_800F35E0, 0, ""),
    GM_TEST(fn_800F5310, 0, "N"), GM_TEST(fn_800F53A0, 0, "N"), GM_TEST(fn_800F5850, 0, "NN"),
    GM_TEST(fn_800F3E20, 0, "CQ"), GM_TEST(fn_800F3E80, 0, "CQ"), GM_TEST(fn_800F4870, 0, "CQb"),
    GM_TEST(fn_800F4B50, 0, "CQb"), GM_TEST(fn_800F4DA0, 0, "CQb"), GM_TEST(fn_800F4F80, 0, "CQ"),
    GM_TEST(fn_800F5050, 0, "CQ"), GM_TEST(fn_800F5130, 0, "CQ"),
};
static const char *const cv_words[] = {
    "ura", "stop", "link3", "scroll", "anchor", "anchorx", "anchory2", "anchor7", "anchorx12", "board9",
    "demostop", "scrollA", "kuribo2", "Pak3", "trap1", "A", "B", "C", "W1", "R00010002", "0001", "0002",
    "\x93\xb9", "\x90\x85", "x y", "crossroad", "focus",
};
static void cv_put(uint32_t *at, const char *s) { while (*s && *at < CSV_SCRATCH + CSV_LEN - 8) gm_set_u8((*at)++, (uint8_t)*s++); }
static void cv_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < CV_SCRATCH_LEN; a += 4) gm_set_u32(CV_SCRATCH + a, gm_rand() & gm_rand());
    gm_set_u32(CV_SCRATCH + CV_POINT_NUM, gm_rand() % CV_POINTS); gm_set_u32(CV_SCRATCH + CV_SUBROUTE_NUM, gm_rand() % CV_SUBROUTES);
    gm_set_u32(CV_SCRATCH + CV_ROUTE_NUM, gm_rand() % CV_ROUTES);
    for (uint32_t i = 0; i < CV_POINTS; i++)    /* (names over 4 characters, terminated) */
        for (uint32_t j = 0; j < 5; j++) gm_set_u8(CV_SCRATCH + PTOFF(i) + PT_NAME + j, j < 4 ? (uint8_t)('0' + gm_rand() % 3) : 0);
    for (uint32_t i = 0; i < CV_SUBROUTES; i++)
        for (uint32_t j = 0; j < 10; j++) gm_set_u8(CV_SCRATCH + CV_HI + SUB_NAME + CV_SUB_SIZE * i + j, j < 9 ? (uint8_t)('0' + gm_rand() % 3) : 0);
    for (uint32_t i = 0; i < CV_ROUTES; i++) gm_set_u32(CV_SCRATCH + CV_HI + ROUTE_CHILD + CV_ROUTE_SIZE * i, CSV_SCRATCH);
    uint32_t at = CSV_SCRATCH;                  /* (the CSV: fields, lists, line ends) */
    while (at < CSV_SCRATCH + CSV_LEN - 40) {
        const int k = (int)(gm_rand() % 8);
        if (k == 0) cv_put(&at, ",");
        else if (k == 1) cv_put(&at, "\r\n");
        else if (k == 2) { cv_put(&at, "\""); cv_put(&at, cv_words[gm_rand() % (sizeof cv_words / sizeof *cv_words)]); cv_put(&at, ","); cv_put(&at, cv_words[gm_rand() % (sizeof cv_words / sizeof *cv_words)]); cv_put(&at, "\","); }
        else if (k == 3) cv_put(&at, "\"\",");
        else { cv_put(&at, cv_words[gm_rand() % (sizeof cv_words / sizeof *cv_words)]); cv_put(&at, gm_rand() % 2 ? "," : "\r\n"); }
    }
    while (at < CSV_SCRATCH + CSV_LEN) gm_set_u8(at++, ',');
    gm_set_u8(CSV_SCRATCH + CSV_LEN - 2, CH_CR); gm_set_u8(CSV_SCRATCH + CSV_LEN - 1, CH_LF);
    for (uint32_t i = 0; i < 0x40; i++) gm_set_u8(CSV_SCRATCH + CSV_LEN + i, CH_QUOTE);   /* (a quoted list left open ends here, inside the scratch) */
    gm_set_u32(POS_SCRATCH, gm_rand() % (CSV_LEN / 2));
}
static uint32_t cv_arg(char k) {
    if (k == 'p') return gm_rand() % CV_POINTS;
    if (k == 'o') return gm_rand() % CV_ROUTES;
    if (k == 's') return gm_rand() % CV_SUBROUTES;
    if (k == 'k') return gm_rand() % 4;
    if (k == 'b') return gm_rand() % 2;
    if (k == 'r') return gm_rand();
    if (k == 'C') return CSV_SCRATCH;
    if (k == 'B') return POS_SCRATCH + 4 - 0x40;    /* (a buffer before the position word) */
    if (k == 'n') return 0x30;
    if (k == 'P') return gm_rand() % (CSV_LEN - 2);
    if (k == 'Q') return POS_SCRATCH;
    if (k == 'N') return CV_SCRATCH + PTOFF(gm_rand() % CV_POINTS) + PT_NAME;
    return 0xDEADBEEFu;
}
static void cv_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmcsv")) return;
    const gptr r[] = { CV_SCRATCH, CV_SCRATCH_LEN };
    const gm_selftest_t t = { "wmcsv", cv_tests, (int)(sizeof cv_tests / sizeof *cv_tests), 200, r, 1, cv_randomize, cv_arg };
    gm_selftest(GM_PASS, &t);
}
