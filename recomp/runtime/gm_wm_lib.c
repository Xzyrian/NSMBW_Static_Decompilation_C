/* gm_wm_lib.c - dWmLib, the world map's library: the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6). Functions that were in gm_wmc_worldmap.c (the
 * transliteration) moved here.
 *
 * Static functions over the world map and the save data: route and point names ("W1 01",
 * "R" + start + end), the course number of a point name and its type (normal, ghost house,
 * tower, castle, Toad house, enemy, cannon, airship, start ...), the courses' open / clear /
 * failed status in the save file, the Toad houses at the start point, the enemies' revival, the
 * directions between points, model nodes, the box around the map player, the random course of
 * each world (kept in dInfo_c), the save file's continue point, the unit's static object. Names
 * from NSMBW-Decomp where they exist, otherwise "(by use)". The unit: 0x800F9270-0x800FD570
 * (121 functions; 0x800F9250 before it is the previous unit's static destructor).
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- the course numbers (the r2 constants) */
#define CRS_0               0x8042CF60u /* 0 */
#define CRS_GHOST           0x8042CF64u /* 20: the ghost house ('G'; + 1: the towers 'T') */
#define CRS_TOWER           0x8042CF68u /* 21 */
#define CRS_CASTLE          0x8042CF6Cu /* 23 ('C') */
#define CRS_KINOKO          0x8042CF70u /* 25: the Toad houses ('K') */
#define CRS_ENEMY           0x8042CF74u /* 32: the enemies on the map ('E') */
#define CRS_CANNON          0x8042CF78u /* 35 ('W') */
#define CRS_36              0x8042CF7Cu /* 36 (no point name) */
#define CRS_AIRSHIP         0x8042CF80u /* 37 ('A') */
#define CRS_START           0x8042CF84u /* 38 ('S') */
#define CRS_X               0x8042CF88u /* 40 ('X') */
/* the course types (GetCourseTypeFromCourseNo) */
#define CT_NONE             11
/* ---- tables */
#define POINT_JUMP          0x8031C0C0u /* the switch's table by course type (the point name) */
#define NAME_JUMP           0x8031C0ECu /* the switch's table by the name's third letter - '0' */
#define KINOKO_NAMES        0x8031C090u /* "cobKinokoRed", "cobKinoko1up", "cobKinokoStar" */
/* ---- other classes */
#define WM_MAP_P            0x8042A18Cu /* daWmMap_c::m_instance */
#define WM_WORLD            0x8042A24Du /* dScWMap_c::m_WorldNo */
#define WM_MAP_CSV          13196       /* (by use: the map's point data) */

#define LF(n, a)  (ctx->f[n].d = ctx->ps1[n] = ldfs(base, (a)))
#define F(n)      ctx->f[n].d
#define STF(a, n) stfs(base, (a), ctx->f[n].d)
#define LSL2(v)   (i2_rotl((v), 2) & 0xFFFFFFFCu)
#define EXTSB(v)  ((uint32_t)(int32_t)(int8_t)(v))
/* the offset pointer of a resource (+ off: 0 -> none) */
#define OFS_PTR(p, o) (R(0) = gm_u32((p) + (o)), CMPS(R(0), 0) != 0 ? (p) + R(0) : 0)

/* ================================================================== names */
/* GetStartPointNameFromRouteName / GetEndPointNameFromRouteName: "Rssss eeee" -> the 4 letters */
static void wl_routePoint(GM_CTX, uint32_t fn, uint32_t off) {
    I2_FN(fn); /* FNADDR 0x800F9270 0x800F92C0 */
    R(6) = R(3); R(5) = 4; NV_R(31, R(4)); R(3) = R(31); R(4) = R(6) + off;
    BL(fn + 0x28, strncpy_802E19F8);
    R(0) = 0; gm_set_u8(R(31) + 4, 0);
}
/* 0x800F9310 (by use): the route name "R" + start + end */
static void wl_routeName(GM_CTX) {
    I2_FN(0x800F9310u);
    R(0) = 'R'; NV_R(31, R(5)); R(5) = 4; NV_R(30, R(3)); gm_set_u8(R(3), (uint8_t)R(0)); R(3) += 1;
    BL(0x800F9340u, strncpy_802E19F8);
    R(4) = R(31); R(3) = R(30) + 5; R(5) = 4; BL(0x800F9350u, strncpy_802E19F8);
    R(0) = 0; gm_set_u8(R(30) + 9, 0);
}
/* 0x800F9370 (by use): the point name of world r3's course r4 into r5 ("W1 01", "W1G0", ...);
   1, 0 when the course has none */
static void wl_pointName(GM_CTX) {
    I2_FN(0x800F9370u);
    static const uint32_t bases[11] = { 0, CRS_GHOST, CRS_GHOST, CRS_CASTLE, 0, CRS_ENEMY, CRS_CANNON, 0, CRS_AIRSHIP, CRS_START, 0 };
    static const char letters[11] = { 0, 'G', 'T', 'C', 0, 'E', 'W', 0, 'A', 'S', 'X' };
    const int w9 = CMPS(R(3), 9) == 0;
    R(0) = 'W'; NV_R(31, R(5)); NV_R(30, R(4)); gm_set_u8(R(5), (uint8_t)R(0));
    R(0) = R(3) + (w9 ? 56 : 49); gm_set_u8(R(5) + 1, (uint8_t)R(0));   /* (world 10: 'A') */
    R(3) = R(30); BL(0x800F93B8u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    if (CMPU(R(3), 10) > 0) { R(3) = 0; return; }
    const uint32_t t = R(3);
    R(4) = 0x80320000u; R(0) = LSL2(R(3)); R(4) = POINT_JUMP; R(4) = gm_u32(R(4) + R(0)); ctx->ctr = R(4);
    switch (t) {
    case 0: {                                   /* "01".. by the course number */
        R(3) = 0x66660000u; R(4) = '0'; R(0) = 0x66666667u; gm_set_u8(R(31) + 2, (uint8_t)R(4));
        R(0) = (uint32_t)(((int64_t)(int32_t)R(0) * (int32_t)R(30)) >> 32);
        { const int32_t v = (int32_t)R(0); ctx->xer_ca = v < 0 && (v & 3) != 0; R(0) = (uint32_t)(v >> 2); }
        R(3) = R(0) >> 31; R(0) += R(3); R(0) = (uint32_t)((int32_t)R(0) * 10); R(3) = R(30) - R(0);
        R(0) = R(3) + 49; gm_set_u8(R(31) + 3, (uint8_t)R(0));
        break;
    }
    case 2:                                     /* the towers: from the ghost house's + 1 */
        R(3) = gm_u32(CRS_GHOST); R(4) = 'T'; R(0) = R(30) + 48; gm_set_u8(R(31) + 2, (uint8_t)R(4));
        R(3) += 1; R(0) -= R(3); gm_set_u8(R(31) + 3, (uint8_t)R(0));
        break;
    case 4:                                     /* a Toad house: by its kind */
        R(3) = R(30); R(4) = R(31); BL(0x800F9470u, hle_fn_800F9620);
        break;
    case 7: R(3) = 0; return;
    case 10: R(3) = 'X'; R(0) = '0'; gm_set_u8(R(31) + 2, (uint8_t)R(3)); gm_set_u8(R(31) + 3, (uint8_t)R(0)); break;
    default:                                    /* a letter and the number from the type's first */
        R(3) = gm_u32(bases[t]); R(0) = R(30) + 48; R(4) = (uint32_t)letters[t]; gm_set_u8(R(31) + 2, (uint8_t)R(4));
        R(0) -= R(3); gm_set_u8(R(31) + 3, (uint8_t)R(0));
        break;
    }
    R(0) = 0; gm_set_u8(R(31) + 4, 0); R(3) = 1;
}
/* GetCourseNoFromPointName: "W1 01" -> 0, "W1T1" -> 21, ... (-1: not a course) */
static void wl_GetCourseNoFromPointName(GM_CTX) {
    I2_FN(0x800F9530u);
    R(0) = gm_u8(R(3)); NV_R(31, 0xFFFFFFFFu);
    const int w = CMPS(R(0), 'W') == 0;
    NV_R(30, R(3));
    if (w) {
        R(3) = R(30) + 3; BL(0x800F9560u, atoi_802E2108);
        R(0) = gm_u8(R(30) + 2); R(4) = EXTSB(R(0)); R(0) = R(4) - '0';
        if (CMPU(R(0), 40) <= 0) {
            const uint32_t c = R(0) + '0';
            R(4) = 0x80320000u; R(0) = LSL2(R(0)); R(4) = NAME_JUMP; R(4) = gm_u32(R(4) + R(0)); ctx->ctr = R(4);
            if (c <= '9') {
                R(3) = R(30) + 3; BL(0x800F9594u, atoi_802E2108);
                R(0) = gm_u32(CRS_0); R(3) += R(0); NV_R(31, R(3) - 1);
            } else switch (c) {
            case 'T': R(0) = gm_u32(CRS_TOWER); NV_R(31, R(3) + R(0)); break;
            case 'C': R(0) = gm_u32(CRS_CASTLE); NV_R(31, R(3) + R(0)); break;
            case 'K': R(3) = R(30); BL(0x800F95C4u, hle_fn_800F9730); NV_R(31, R(3)); break;
            case 'W': R(0) = gm_u32(CRS_CANNON); NV_R(31, R(3) + R(0)); break;
            case 'A': R(0) = gm_u32(CRS_AIRSHIP); NV_R(31, R(3) + R(0)); break;
            case 'S': NV_R(31, gm_u32(CRS_START)); break;
            case 'X': NV_R(31, gm_u32(CRS_X)); break;
            case 'G': R(0) = gm_u32(CRS_GHOST); NV_R(31, R(3) + R(0)); break;
            }
        }
    }
    R(3) = R(31);
}
/* 0x800F9620 (by use): the point name of the Toad house course r3 into r4 - the map's points
   named after the three houses, the one whose last digit is the kind */
static void wl_kinokoPointName(GM_CTX) {
    I2_FN(0x800F9620u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80320000u); NV_R(28, gm_u32(WM_MAP_P)); NV_R(26, R(4)); NV_R(29, R(3) - 25);
    NV_R(30, KINOKO_NAMES); NV_R(27, 0);
    for (;;) {
        R(4) = gm_u32(R(30)); R(3) = R(28); R(5) = gm_u32(R(28) + WM_MAP_CSV); R(6) = 0;
        BL(0x800F9660u, hle_fn_801005C0); gm_set_u32(sp + 8, R(3));
        for (;;) {
            if (CMPS(R(3), 0) == 0) break;
            GM_LOOP();
            NV_R(31, OFS_PTR(R(3), 8));
            R(3) = R(31); BL(0x800F9688u, strlen_802DC69C);
            R(3) = R(31) + R(3); R(0) = gm_u8(R(3) - 1); R(3) = EXTSB(R(0)); R(0) = R(3) - '0';
            if (CMPS(R(0), R(29)) == 0) {
                R(3) = gm_u32(sp + 8); R(4) = OFS_PTR(R(3), 92);
                R(0) = gm_u32(R(4) + 8); R(3) = R(26); R(4) = CMPS(R(0), 0) != 0 ? R(4) + R(0) : 0;
                R(5) = 4; BL(0x800F96E0u, strncpy_802E19F8);
                R(11) = sp + 48; return;
            }
            R(4) = gm_u32(R(30)); R(3) = R(28); R(5) = gm_u32(R(28) + WM_MAP_CSV); R(6) = sp + 8;
            BL(0x800F96F8u, hle_fn_801005C0); gm_set_u32(sp + 8, R(3));
        }
        NV_R(27, R(27) + 1); NV_R(30, R(30) + 4);
        if (CMPS(R(27), 3) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(11) = sp + 48;
}
/* 0x800F9730 (by use): the course number of a Toad house point (r3: its name) - 25 + the kind of
   the house named in its last point */
static void wl_kinokoCourseNo(GM_CTX) {
    I2_FN(0x800F9730u);
    gptr sp = gm_frame_sp;
    R(4) = R(3); R(3) = gm_u32(WM_MAP_P); R(5) = 0; BL(0x800F9754u, hle_fn_80100530); gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8; BL(0x800F9760u, hle_fn_800DFD20);
    NV_R(28, R(3)); NV_R(25, 25); NV_R(24, 0); NV_R(29, 0x80320000u); NV_R(30, 31); NV_R(31, 0);
    for (;;) {
        if (CMPS(R(24), R(28)) >= 0) break;
        GM_LOOP();
        R(4) = R(24); R(3) = sp + 8; BL(0x800F9788u, hle_fn_800DFDD0);
        NV_R(23, OFS_PTR(R(3), 8));
        NV_R(27, KINOKO_NAMES); NV_R(22, 0);
        for (;;) {
            NV_R(26, gm_u32(R(27))); R(3) = R(26); BL(0x800F97B4u, strlen_802DC69C);
            R(5) = R(3); R(3) = R(26); R(4) = R(23); BL(0x800F97C4u, hle_strncmp);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(23); BL(0x800F97D4u, strlen_802DC69C);
                R(3) = R(23) + R(3); R(0) = gm_u8(R(3) - 1); R(3) = EXTSB(R(0)); R(3) -= '0';
                { const uint64_t t = (uint64_t)(uint32_t)~R(3) + R(30) + 1; R(0) = (uint32_t)t; ctx->xer_ca = (uint32_t)(t >> 32); }
                R(0) = R(3) >> 31;
                { const uint64_t t = (uint64_t)(uint32_t)~R(31) + R(0) + ctx->xer_ca; R(0) = (uint32_t)t; ctx->xer_ca = (uint32_t)(t >> 32); }
                R(0) = R(3) & ~R(0); NV_R(25, R(25) + R(0));
                break;
            }
            NV_R(22, R(22) + 1); NV_R(27, R(27) + 4);
            if (CMPS(R(22), 3) < 0) { GM_LOOP(); continue; }
            break;
        }
        NV_R(24, R(24) + 1);
    }
    R(11) = sp + 64; R(3) = R(25);
}
/* GetCourseTypeFromCourseNo: 0 a course, 1 the ghost house, 2 a tower, 3 a castle, 4 a Toad
   house, 5 an enemy, 6 the cannon, 7 (36), 8 the airship, 9 the start, 10 (40), 11 none */
static void wl_GetCourseTypeFromCourseNo(GM_CTX) {
    if (CMPS(R(3), 0) < 0) { R(3) = CT_NONE; return; }
    R(0) = gm_u32(CRS_GHOST); int c = CMPS(R(3), R(0));
    if (c < 0) { R(3) = 0; return; }
    if (c == 0) { R(3) = 1; return; }
    R(0) = gm_u32(CRS_CASTLE); if (CMPS(R(3), R(0)) < 0) { R(3) = 2; return; }
    R(0) = gm_u32(CRS_KINOKO); if (CMPS(R(3), R(0)) < 0) { R(3) = 3; return; }
    R(0) = gm_u32(CRS_ENEMY); if (CMPS(R(3), R(0)) < 0) { R(3) = 4; return; }
    R(0) = gm_u32(CRS_CANNON); c = CMPS(R(3), R(0));
    if (c < 0) { R(3) = 5; return; }
    if (c == 0) { R(3) = 6; return; }
    R(0) = gm_u32(CRS_36); if (CMPS(R(3), R(0)) == 0) { R(3) = 7; return; }
    R(0) = gm_u32(CRS_AIRSHIP); if (CMPS(R(3), R(0)) == 0) { R(3) = 8; return; }
    R(0) = gm_u32(CRS_START); if (CMPS(R(3), R(0)) == 0) { R(3) = 9; return; }
    R(0) = gm_u32(CRS_X); R(4) = CT_NONE;
    if (CMPS(R(3), R(0)) == 0) R(4) = 10;
    R(3) = R(4);
}
/* 0x800F9930 (by use): a course or the ghost house (types 0, 1) */
static void wl_isCourse(GM_CTX) {
    I2_FN(0x800F9930u);
    BL(0x800F9940u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    const int z = CMPS(R(3), 0) == 0;
    R(0) = 0;
    if (z || CMPS(R(3), 1) == 0) R(0) = 1;
    R(3) = R(0);
}
/* 0x800F9970 (by use): a point name's kind - 'F' 0, 'K' 1, "W?S" 2, another "W?" (not X / K / W) 3,
   else 4 */
static void wl_pointKind(GM_CTX) {
    R(4) = gm_u8(R(3)); R(0) = EXTSB(R(4));
    if (CMPS(R(0), 'F') == 0) { R(3) = 0; return; }
    if (CMPS(R(0), 'K') == 0) { R(3) = 1; return; }
    if (CMPS(R(0), 'W') == 0) { R(0) = gm_u8(R(3) + 2); if (CMPS(R(0), 'S') == 0) { R(3) = 2; return; } }
    R(0) = EXTSB(R(4));
    if (CMPS(R(0), 'W') == 0) {
        R(0) = EXTSB(gm_u8(R(3) + 2));
        if (CMPS(R(0), 'X') != 0 && CMPS(R(0), 'K') != 0 && CMPS(R(0), 'W') != 0) { R(3) = 3; return; }
    }
    R(3) = 4;
}
/* 0x800F99F0 / 0x800F9BE0 (by use): the first actor of profile r3 whose parameter's byte (the low
   one / the second) is r4 */
static void wl_findActor(GM_CTX, uint32_t fn, uint32_t shift) {
    I2_FN(fn); /* FNADDR 0x800F99F0 0x800F9BE0 */
    NV_R(31, R(4)); R(4) = 0; NV_R(30, R(3));
    for (;;) {
        R(3) = R(30); BL(fn + 0x28, hle_search__7fBase_cF6ActorsP7fBase_c);
        const int none = CMPS(R(3), 0) == 0;
        R(4) = R(3);
        if (none) { R(3) = 0; return; }
        R(0) = gm_u32(R(3) + 4); R(0) = (shift ? i2_rotl(R(0), 24) : R(0)) & 0xFFu;
        if (CMPS(R(31), R(0)) != 0) { GM_LOOP(); continue; }
        return;
    }
}
#define PROF_NONE3          0x8042CFF8u /* u16 [3] 750 (no actor) */
/* 0x800F9A60 (by use): the map actor at a point (r3: its name; by the third letter's profiles) */
static void wl_pointActor(GM_CTX) {
    I2_FN(0x800F9A60u);
    gptr sp = gm_frame_sp;
    static const int letters[7] = { 'K', 'T', 'C', 'A', 'G', 'S', 'X' };
    static const uint16_t prof[7][2] = { {635, 636}, {640, 627}, {626, 670}, {643, 0}, {641, 631}, {633, 0}, {628, 0} };
    R(5) = gm_u32(PROF_NONE3); R(0) = EXTSB(gm_u8(R(3) + 2)); R(4) = gm_u16(PROF_NONE3 + 4);
    gm_set_u32(sp + 8, R(5)); gm_set_u16(sp + 12, (uint16_t)R(4));
    int k = -1;
    for (int i = 0; i < 7; i++) if (CMPS(R(0), letters[i]) == 0) { k = i; break; }
    if (k < 0) { R(3) = 0; return; }
    if (prof[k][1]) { R(4) = prof[k][0]; R(0) = prof[k][1]; gm_set_u16(sp + 8, (uint16_t)R(4)); gm_set_u16(sp + 10, (uint16_t)R(0)); }
    else { R(0) = prof[k][0]; gm_set_u16(sp + 8, (uint16_t)R(0)); }
    BL(0x800F9B4Cu, hle_GetCourseNoFromPointName__6dWmLibFPCc);
    NV_R(30, R(3)); NV_R(31, sp + 8); NV_R(29, 0);
    for (;;) {
        R(3) = gm_u16(R(31)); R(4) = R(30); BL(0x800F9B64u, hle_fn_800F99F0);
        if (CMPS(R(3), 0) != 0) return;
        NV_R(29, R(29) + 1); NV_R(31, R(31) + 2);
        if (CMPS(R(29), 3) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(3) = 0;
}
/* 0x800F9BA0 (by use): the map actor of world r3's course r4 */
static void wl_courseActor(GM_CTX) {
    I2_FN(0x800F9BA0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 8; BL(0x800F9BB4u, hle_fn_800F9370);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return; }
    R(3) = sp + 8; BL(0x800F9BC4u, hle_fn_800F9A60);
}
/* 0x800F9C50 (by use): the first actor of profile r3 whose virtual (+ 112) returns r4 */
static void wl_findActorBy(GM_CTX) {
    I2_FN(0x800F9C50u);
    NV_R(31, 0); NV_R(30, R(4)); NV_R(29, R(3));
    for (;;) {
        R(3) = R(29); R(4) = R(31); BL(0x800F9C80u, hle_search__7fBase_cF6ActorsP7fBase_c);
        const int none = CMPS(R(3), 0) == 0;
        NV_R(31, R(3));
        if (none) { R(3) = 0; return; }
        i2_vcall(ctx, base, 0x800F9C9Cu, R(3), 112, 12);
        if (CMPS(R(30), R(3)) != 0) { GM_LOOP(); continue; }
        R(3) = R(31); return;
    }
}
#define RENDER_P            0x8042A480u /* (by use: -> + 4 / + 6 u16 the frame buffer's size) */
#define D_U2F               0x8042D008u /* 0x4330000000000000 */
#define F_HALF              0x8042D000u
#define F_M1                0x8042D010u
#define F_ONE               0x8042D014u
#define FS(n, v)  (ctx->f[n].d = ctx->ps1[n] = frsp(v))
#define FNEG(d, s) (ctx->f[d].u = ctx->f[s].u ^ 0x8000000000000000ull)
/* 0x800F9CD0 (by use): r3 <- camera 0's screen position of the vector r4 (fn_80253ED0); 1 */
static void wl_screenPos(GM_CTX) {
    I2_FN(0x800F9CD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4)); NV_R(30, R(3)); R(3) = 0; BL(0x800F9CF4u, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 8, R(3)); R(4) = R(30); R(5) = R(31); R(3) = sp + 8; BL(0x800F9D08u, hle_fn_80253ED0);
    R(3) = 1;
}
/* 0x800F9D30 (by use): a screen position (r3, in place) from the frame buffer's to the centred one */
static void wl_screenCentre(GM_CTX) {
    GM_FN(0x800F9D30u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u; ctx->f[4].u = ld64(base, D_U2F); R(4) = gm_u32(RENDER_P); LF(0, R(3) + 4);
    R(4) = gm_u32(R(4)); gm_set_u32(sp + 8, R(0)); FNEG(1, 0); R(4) = gm_u16(R(4) + 4); gm_set_u32(sp + 12, R(4));
    LF(3, F_HALF); ctx->f[0].u = ld64(base, sp + 8); gm_set_u32(sp + 16, R(0));
    FS(2, F(0) - F(4)); LF(0, R(3)); FS(2, F(3) * F(2)); FS(0, F(0) - F(2)); STF(R(3), 0);
    R(4) = gm_u32(RENDER_P); R(4) = gm_u32(R(4)); R(0) = gm_u16(R(4) + 6); gm_set_u32(sp + 20, R(0));
    ctx->f[0].u = ld64(base, sp + 16); FS(0, F(0) - F(4)); FS(0, F(3) * F(0)); FS(0, F(1) + F(0)); STF(R(3) + 4, 0);
}
/* 0x800F9DB0 (by use): r3 <- the screen position r4 mapped into the rectangle r5 .. r6 */
static void wl_screenToRect(GM_CTX) {
    GM_FN(0x800F9DB0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u; LF(6, F_M1); R(7) = gm_u32(RENDER_P); LF(5, F_ONE); R(7) = gm_u32(R(7));
    gm_set_u32(sp + 24, R(0)); FS(3, F(5) - F(6)); R(7) = gm_u16(R(7) + 4); gm_set_u32(sp + 28, R(7));
    ctx->f[11].u = ld64(base, D_U2F); ctx->f[0].u = ld64(base, sp + 24); gm_set_u32(sp + 32, R(0));
    FS(2, F(0) - F(11)); LF(10, F_HALF); gm_set_u32(sp + 36, R(7)); LF(1, R(4)); FS(9, F(10) * F(2));
    ctx->f[0].u = ld64(base, sp + 32); LF(2, R(6)); FS(8, F(0) - F(11)); LF(4, R(5)); FS(9, F(1) - F(9));
    FS(2, F(2) - F(4)); STF(sp + 8, 5); FS(8, F(10) * F(8)); STF(sp + 12, 5); LF(7, R(4) + 4);
    FS(8, F(9) / F(8)); LF(0, R(6) + 4); LF(1, R(5) + 4); STF(sp + 16, 6); STF(sp + 20, 6); STF(R(3), 8);
    FS(5, F(8) - F(6)); R(4) = gm_u32(RENDER_P); FS(0, F(0) - F(1)); R(4) = gm_u32(R(4)); FS(2, F(5) * F(2));
    R(0) = gm_u16(R(4) + 6); gm_set_u32(sp + 28, R(0)); FS(2, F(2) / F(3)); ctx->f[8].u = ld64(base, sp + 24);
    gm_set_u32(sp + 36, R(0)); ctx->f[5].u = ld64(base, sp + 32); FS(8, F(8) - F(11)); FS(2, F(4) + F(2));
    FS(5, F(5) - F(11)); FS(8, F(10) * F(8)); STF(R(3), 2); FS(4, F(10) * F(5)); FS(2, F(7) - F(8));
    FS(2, F(2) / F(4)); FS(2, F(2) - F(6)); FS(0, F(2) * F(0)); FS(0, F(0) / F(3)); FS(0, F(1) + F(0));
    STF(R(3) + 4, 0);
}
/* 0x800F9EA0 (by use): r3 <- the vector r4's screen position mapped into the rectangle r5 .. r6 */
static void wl_projToRect(GM_CTX) {
    I2_FN(0x800F9EA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(6)); NV_R(30, R(5)); NV_R(29, R(3)); R(3) = sp + 16; BL(0x800F9ECCu, hle_fn_800F9CD0);
    LF(1, sp + 20); R(3) = R(29); LF(0, sp + 16); R(5) = R(30); STF(sp + 8, 0); R(6) = R(31); R(4) = sp + 8;
    STF(sp + 12, 1); BL(0x800F9EF0u, hle_fn_800F9DB0);
}
#define F_QUARTER           0x8042D018u
#define F_3QUARTERS         0x8042D01Cu
#define F_20                0x8042D020u
/* the frame buffer's width (+ 4) / height (+ 6) as a double, through the stack (sp + o) */
static void wl_fbDim(GM_CTX, gptr sp, uint32_t o, uint32_t dim, int f, int r) {
    R(r) = gm_u32(RENDER_P); R(r) = gm_u32(R(r)); R(0) = gm_u16(R(r) + dim); gm_set_u32(sp + o + 4, R(0));
    ctx->f[f].u = ld64(base, sp + o);
}
/* 0x800F9F10 (by use): r3 <- a quarter of the frame buffer, r4 <- three quarters */
static void wl_screenQuarters(GM_CTX) {
    GM_FN(0x800F9F10u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x43300000u; ctx->f[3].u = ld64(base, D_U2F); R(5) = gm_u32(RENDER_P); gm_set_u32(sp + 8, R(6));
    R(5) = gm_u32(R(5)); LF(2, F_QUARTER); R(0) = gm_u16(R(5) + 4); gm_set_u32(sp + 12, R(0)); LF(1, F_3QUARTERS);
    ctx->f[0].u = ld64(base, sp + 8); gm_set_u32(sp + 16, R(6)); FS(0, F(0) - F(3)); FS(0, F(2) * F(0)); STF(R(3), 0);
    wl_fbDim(GM_PASS, sp, 16, 4, 0, 5); FS(0, F(0) - F(3)); FS(0, F(1) * F(0)); STF(R(4), 0);
    wl_fbDim(GM_PASS, sp, 8, 6, 0, 5); FS(0, F(0) - F(3)); FS(0, F(2) * F(0)); STF(R(3) + 4, 0);
    wl_fbDim(GM_PASS, sp, 16, 6, 0, 3); FS(0, F(0) - F(3)); FS(0, F(1) * F(0)); STF(R(4) + 4, 0);
}
/* 0x800F9FC0 (by use): r3 <- (1 - f1) x the frame buffer, r4 <- f1 x it */
static void wl_screenSplit(GM_CTX) {
    GM_FN(0x800F9FC0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x43300000u; LF(0, F_ONE); R(5) = gm_u32(RENDER_P); gm_set_u32(sp + 8, R(6)); FS(3, F(0) - F(1));
    R(5) = gm_u32(R(5)); ctx->f[2].u = ld64(base, D_U2F); R(0) = gm_u16(R(5) + 4); gm_set_u32(sp + 12, R(0));
    ctx->f[0].u = ld64(base, sp + 8); gm_set_u32(sp + 16, R(6)); FS(0, F(0) - F(2)); FS(0, F(3) * F(0)); STF(R(3), 0);
    wl_fbDim(GM_PASS, sp, 16, 4, 0, 5); FS(0, F(0) - F(2)); FS(0, F(1) * F(0)); STF(R(4), 0);
    wl_fbDim(GM_PASS, sp, 8, 6, 0, 5); FS(0, F(0) - F(2)); FS(0, F(3) * F(0)); STF(R(3) + 4, 0);
    wl_fbDim(GM_PASS, sp, 16, 6, 0, 3); FS(0, F(0) - F(2)); FS(0, F(1) * F(0)); STF(R(4) + 4, 0);
}
/* 0x800FA070 / 0x800FA0E0 (by use): the vector r3 on screen within the middle half, across (o 0) /
   down (o 4) */
static void wl_inMiddle(GM_CTX, uint32_t fn, uint32_t o) {
    I2_FN(fn); /* FNADDR 0x800FA070 0x800FA0E0 */
    gptr sp = gm_frame_sp;
    R(4) = sp + 20; NV_R(31, R(3)); R(3) = sp + 32; BL(fn + 0x20, hle_fn_800F9F10);
    R(4) = R(31); R(3) = sp + 8; BL(fn + 0x2C, hle_fn_800F9CD0);
    LF(0, sp + 32 + o); LF(1, sp + 8 + o);
    cr_fcmp(ctx, 0, F(0), F(1)); CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LF(0, sp + 20 + o);
        cr_fcmp(ctx, 0, F(1), F(0)); CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) { R(3) = 1; return; }
    }
    R(3) = 0;
}
/* 0x800FA150 / 0x800FA1D0 (by use): the vector r3 on screen within 20 of the centre, across / down */
static void wl_nearCentre(GM_CTX, uint32_t fn, uint32_t o) {
    I2_FN(fn); /* FNADDR 0x800FA150 0x800FA1D0 */
    gptr sp = gm_frame_sp;
    R(4) = R(3); R(3) = sp + 8; BL(fn + 0x18, hle_fn_800F9CD0);
    R(3) = gm_u32(RENDER_P); R(0) = 0x43300000u; gm_set_u32(sp + 24, R(0)); R(3) = gm_u32(R(3));
    ctx->f[3].u = ld64(base, D_U2F); R(0) = gm_u16(R(3) + 4 + (o >> 1)); gm_set_u32(sp + 28, R(0));
    LF(2, F_HALF); ctx->f[0].u = ld64(base, sp + 24); LF(1, sp + 8 + o); FS(3, F(0) - F(3)); LF(0, F_20);
    FS(2, F(2) * F(3)); FS(1, F(1) - F(2)); ctx->f[1].u &= ~0x8000000000000000ull; F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr; R(3) = i2_rotl(R(3), 1) & 1u;
}
/* 0x800FA250 (by use): set (r4) / clear the flag 0x100 (+ 20) of every node under the tree node
   *r3 (+ 96 the first child, + 104 / + 100 the siblings), deepest first */
static void wl_treeFlag(GM_CTX) {
    I2_FN(0x800FA250u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4)); R(3) = gm_u32(R(3)); R(4) = OFS_PTR(R(3), 96);
    if (CMPS(R(4), 0) == 0) return;
    for (;;) {                                  /* (to the last sibling) */
        gm_set_u32(sp + 8, R(4)); R(0) = R(4); R(3) = gm_u32(R(4) + 104);
        R(4) = CMPS(R(3), 0) != 0 ? R(4) + R(3) : 0;
        if (CMPS(R(4), 0) != 0) { GM_LOOP(); continue; }
        break;
    }
    for (;;) {
        if (CMPS(R(0), 0) == 0) break;
        GM_LOOP();
        R(4) = R(31); R(3) = sp + 8; BL(0x800FA2C0u, hle_fn_800FA250);
        R(3) = gm_u32(sp + 8);
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(31), 0) != 0) { R(0) = gm_u32(R(3) + 20) | 0x100u; gm_set_u32(R(3) + 20, R(0)); }
            else { R(0) = gm_u32(R(3) + 20) & 0xFFFFFEFFu; gm_set_u32(R(3) + 20, R(0)); }
        }
        R(3) = gm_u32(sp + 8); R(0) = OFS_PTR(R(3), 100); gm_set_u32(sp + 8, R(0));
    }
}
/* ================================================================== the courses' status */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define WM_POINTS_SIZE      91416       /* (by use: the map's point data per map) */
#define WM_POINTS           13204
/* GetOpenStatus(world, course): the status of the map's points (fn_800FA350) */
static void wl_GetOpenStatus(GM_CTX) {
    R(6) = gm_u32(WM_MAP_P); R(5) = 0x10000u; R(0) = WM_POINTS_SIZE; R(5) = gm_u32(R(6) + WM_MAP_CSV);
    R(0) = (uint32_t)((int32_t)R(5) * (int32_t)R(0)); R(5) = R(6) + R(0); R(5) += WM_POINTS;
    hle_fn_800FA350(ctx, base);
}
/* 0x800FA350 (by use): a point's open status from the courses around it (r3 the world, r4 the
   course, r5 the points): the bits of fn_800FA5E0 - 1 open, 2 (?), 3 cleared (by the two
   directions, 0 the normal exit, 1 the secret one) */
static void wl_openStatus(GM_CTX) {
    I2_FN(0x800FA350u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3) & 0xFFu); NV_R(18, R(3)); NV_R(19, R(5)); NV_R(20, R(4));
    R(3) = R(28); R(5) = sp + 8; BL(0x800FA380u, hle_fn_800F9370);
    R(3) = gm_u32(SAVE_MNG_P); R(4) = 0xFFFFFFFFu; BL(0x800FA38Cu, hle_getSaveGame__10dSaveMng_cFSc);
    const int gt = CMPS(R(20), 0) > 0;
    NV_R(27, R(3)); NV_R(26, 0);
    if (!gt) {
        R(3) = 0; R(4) = 2; BL(0x800FA3A8u, hle_fn_800FA5E0); NV_R(26, R(3));
        R(11) = sp + 80; R(3) = R(26); return;
    }
    NV_R(25, 0); NV_R(24, 0); NV_R(23, 0);
    for (;;) {
        R(4) = R(23); R(5) = R(19); R(3) = sp + 8; BL(0x800FA3CCu, hle_fn_800FA630);
        const int some = CMPS(R(3), 0) > 0;
        NV_R(29, R(3));
        if (some) NV_R(24, 1);
        NV_R(22, 0); NV_R(21, 0);
        for (;;) {
            if (CMPS(R(21), R(29)) >= 0) break;
            GM_LOOP();
            R(4) = R(23); R(5) = R(22); R(6) = R(19); R(3) = sp + 8; BL(0x800FA3FCu, hle_fn_800FA6C0);
            const int c = CMPS(R(3), 0);
            NV_R(22, R(3)); NV_R(30, 0);
            if (c == 0) {
                R(3) = R(19); R(4) = R(22); BL(0x800FA418u, hle_fn_800F56B0);
                BL(0x800FA41Cu, hle_GetCourseNoFromPointName__6dWmLibFPCc);
                if (CMPS(R(3), 38) != 0) NV_R(30, 1);
                else { R(3) = R(26); R(4) = 2; BL(0x800FA438u, hle_fn_800FA5E0); NV_R(26, R(3)); }
            } else if (c > 0) NV_R(30, 1);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(19); R(4) = R(22); BL(0x800FA45Cu, hle_fn_800F56B0);
                BL(0x800FA460u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
                NV_R(20, R(3)); R(3) = R(28); R(4) = R(20); BL(0x800FA470u, hle_GetClearStatus__6dWmLibFii);
                NV_R(30, R(3)); R(3) = R(28); R(4) = R(20); R(5) = R(22);
                BL(0x800FA484u, hle_GetCurrentPlayResultStatus__6dWmLibFiii);
                NV_R(31, R(3)); R(3) = R(27); R(4) = R(28); R(5) = R(20);
                BL(0x800FA498u, hle__ZN9SaveBlock17GetLevelConditionEii);
                R(0) = R(30) - 1;
                if (CMPU(R(0), 3) <= 0) {
                    if (CMPS(R(23), 0) == 0) {
                        int a = 0;
                        if (CMPS(R(31), 2) == 0) {
                            R(3) = R(18); R(4) = R(20); BL(0x800FA4C0u, hle_IsCourseOtasukeClearSimple__6dWmLibFii);
                            if (CMPS(R(3), 0) == 0) a = 1;
                        }
                        if (!a && CMPS(R(31), 4) == 0) a = 1;
                        if (a) { R(3) = R(26); R(4) = 1; BL(0x800FA4DCu, hle_fn_800FA5E0); NV_R(26, R(3)); }
                        else {
                            R(3) = R(18); R(4) = R(20); BL(0x800FA4F0u, hle_IsCourseOmoteClearSimple__6dWmLibFii);
                            int b = CMPS(R(3), 0) != 0;
                            if (!b) { R(3) = R(18); R(4) = R(20); BL(0x800FA504u, hle_IsCourseOtasukeClearSimple__6dWmLibFii); b = CMPS(R(3), 0) != 0; }
                            if (b) { R(3) = R(26); R(4) = 3; BL(0x800FA518u, hle_fn_800FA5E0); NV_R(26, R(3)); }
                        }
                    } else if (CMPS(R(23), 1) == 0) {
                        if (CMPS(R(31), 3) == 0) { R(3) = R(26); R(4) = 1; BL(0x800FA53Cu, hle_fn_800FA5E0); NV_R(26, R(3)); }
                        else {
                            R(3) = R(18); R(4) = R(20); BL(0x800FA550u, hle_IsCourseUraClearSimple__6dWmLibFii);
                            int b = CMPS(R(3), 0) != 0;
                            if (!b) { R(3) = R(18); R(4) = R(20); BL(0x800FA564u, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii); b = CMPS(R(3), 0) != 0; }
                            if (b) { R(3) = R(26); R(4) = 3; BL(0x800FA578u, hle_fn_800FA5E0); NV_R(26, R(3)); }
                        }
                    }
                    NV_R(25, 1);
                }
            }
            NV_R(22, R(22) + 1); NV_R(21, R(21) + 1);
        }
        NV_R(23, R(23) + 1);
        if (CMPS(R(23), 2) < 0) { GM_LOOP(); continue; }
        break;
    }
    if (CMPS(R(25), 0) == 0 && CMPS(R(24), 0) == 0) { R(3) = R(26); R(4) = 2; BL(0x800FA5B8u, hle_fn_800FA5E0); NV_R(26, R(3)); }
    R(11) = sp + 80; R(3) = R(26);
}
/* 0x800FA5E0 (by use): a status combined with r4 - none takes it, 1 takes a higher one */
static void wl_statusMerge(GM_CTX) {
    if (CMPS(R(3), 0) == 0) { R(3) = R(4); return; }
    if (CMPS(R(3), 1) == 0) { if (CMPS(R(4), 1) > 0) R(3) = R(4); return; }
    if (CMPS(R(3), 2) == 0) return;
    CMPS(R(3), 3);
}
/* 0x800FA630 (by use): how many routes from the point r3 in direction r4 (fn_800FA6C0 over r5) */
static void wl_routeCount(GM_CTX) {
    I2_FN(0x800FA630u);
    NV_R(31, 0); NV_R(30, R(5)); R(6) = R(30); R(5) = 0; NV_R(29, R(4)); NV_R(28, R(3));
    BL(0x800FA668u, hle_fn_800FA6C0); R(5) = R(3);
    for (;;) {
        if (CMPS(R(5), 0) < 0) break;
        GM_LOOP();
        R(3) = R(28); R(4) = R(29); R(6) = R(30); R(5) += 1; NV_R(31, R(31) + 1);
        BL(0x800FA688u, hle_fn_800FA6C0); R(5) = R(3);
    }
    R(3) = R(31);
}
/* 0x800FA6C0 (by use): the first route from r5 on in the points r6 that starts (or, failing that,
   ends) at the point r3, in direction r4 (0: the other table); -1 none */
static void wl_routeFind(GM_CTX) {
    I2_FN(0x800FA6C0u);
    gptr sp = gm_frame_sp;
    R(0) = cntlzw(R(4)); NV_R(26, R(3)); NV_R(29, R(5)); NV_R(27, R(6)); NV_R(31, R(0) >> 5); NV_R(30, 0xFFFFFFFFu);
    for (;;) {
        R(0) = gm_u32(R(27) + 12);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(28, 0);
        for (;;) {
            R(3) = R(27); R(4) = R(31); R(5) = R(29); BL(0x800FA73Cu, hle_fn_800F5700);
            if (CMPS(R(28), R(3)) >= 0) break;
            GM_LOOP();
            R(3) = R(27); R(4) = R(31); R(5) = R(29); R(6) = R(28); BL(0x800FA70Cu, hle_fn_800F56C0);
            R(4) = R(26); R(5) = 4; BL(0x800FA718u, hle_strncmp);
            if (CMPS(R(3), 0) == 0) { NV_R(30, R(29)); break; }
            NV_R(28, R(28) + 1);
        }
        if (CMPS(R(30), 0) < 0) {
            NV_R(28, 0);
            for (;;) {
                R(3) = R(27); R(4) = R(31); R(5) = R(29); BL(0x800FA79Cu, hle_fn_800F5770);
                if (CMPS(R(28), R(3)) >= 0) break;
                GM_LOOP();
                R(3) = R(27); R(4) = R(31); R(5) = R(29); R(6) = R(28); BL(0x800FA768u, hle_fn_800F5730);
                R(4) = R(26); R(5) = 4; R(3) += 5; BL(0x800FA778u, hle_strncmp);
                if (CMPS(R(3), 0) == 0) { NV_R(30, R(29)); break; }
                NV_R(28, R(28) + 1);
            }
        }
        if (CMPS(R(30), 0) >= 0) break;
        NV_R(29, R(29) + 1);
    }
    R(11) = sp + 32; R(3) = R(30);
}
/* 0x800FA7E0 (by use): the direction table (0 / 1) holding the route named r3, 2 for none */
static void wl_routeDir(GM_CTX) {
    I2_FN(0x800FA7E0u);
    gptr sp = gm_frame_sp;
    R(5) = gm_u32(WM_MAP_P); R(4) = 0x10000u; NV_R(26, R(3)); NV_R(30, 0); R(3) = gm_u32(R(5) + WM_MAP_CSV);
    R(0) = WM_POINTS_SIZE; R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0)); R(3) = R(5) + R(0); NV_R(31, R(3) + WM_POINTS);
    for (;;) {
        R(0) = cntlzw(R(30)); NV_R(28, 0); NV_R(29, R(0) >> 5);
        for (;;) {
            R(0) = gm_u32(R(31) + 12);
            if (CMPS(R(28), R(0)) >= 0) break;
            GM_LOOP();
            NV_R(27, 0);
            for (;;) {
                R(3) = R(31); R(4) = R(29); R(5) = R(28); BL(0x800FA874u, hle_fn_800F5770);
                if (CMPS(R(27), R(3)) >= 0) break;
                GM_LOOP();
                R(3) = R(31); R(4) = R(29); R(5) = R(28); R(6) = R(27); BL(0x800FA844u, hle_fn_800F5730);
                R(4) = R(26); R(5) = 10; BL(0x800FA850u, hle_strncmp);
                if (CMPS(R(3), 0) == 0) { R(3) = R(30); R(11) = sp + 32; return; }
                NV_R(27, R(27) + 1);
            }
            NV_R(28, R(28) + 1);
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 2) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(3) = 2; R(11) = sp + 32;
}
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define INFO_WORLD          68          /* the course played: its world, */
#define INFO_COURSE         84          /*   its number */
#define INFO_RESULT         96          /*   how it ended (0: not cleared, 1 / 2 / 3 / 4 / 5 the exits ...) */
/* the course condition bits (SaveBlock::GetLevelCondition) */
#define LC_OMOTE(c)         (i2_rotl((c), 28) & 1u)   /* 0x10 the normal goal */
#define LC_URA(c)           (i2_rotl((c), 27) & 1u)   /* 0x20 the secret goal */
#define LC_OTASUKE(c)       (i2_rotl((c), 25) & 1u)   /* 0x80 by the Super Guide */
/* GetClearStatus(world, course): 0 not cleared, 1 the secret goal, 2 the normal goal only, 3 the
   secret goal by the Super Guide only, 4 the Super Guide only */
static void wl_GetClearStatus(GM_CTX) {
    I2_FN(0x800FA8C0u);
    NV_R(31, R(3) & 0xFFu); NV_R(30, R(4) & 0xFFu); R(4) = 0xFFFFFFFFu; R(3) = gm_u32(SAVE_MNG_P);
    BL(0x800FA8ECu, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = R(31); R(5) = R(30); BL(0x800FA8F8u, hle__ZN9SaveBlock17GetLevelConditionEii);
    R(5) = LC_OMOTE(R(3)); CR0(ctx, R(5)); R(4) = LC_URA(R(3)); R(0) = LC_OTASUKE(R(3)); NV_R(29, 0);
    if (R(5) != 0 && CMPS(R(4), 0) == 0) NV_R(29, 2);
    else if (CMPS(R(4), 0) != 0 && (CMPS(R(5), 0) != 0 || CMPS(R(0), 0) != 0)) NV_R(29, 1);
    else if (CMPS(R(4), 0) != 0 && CMPS(R(5), 0) == 0 && CMPS(R(0), 0) == 0) NV_R(29, 3);
    else if (CMPS(R(0), 0) != 0 && CMPS(R(5), 0) == 0 && CMPS(R(4), 0) == 0) NV_R(29, 4);
    if (CMPS(R(29), 0) == 0) {
        R(3) = R(31); R(4) = R(30); BL(0x800FA98Cu, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii);
        if (CMPS(R(3), 0) != 0) NV_R(29, 3);
    }
    R(3) = R(29);
}
/* GetCurrentPlayResultStatus(world, course, r5): how the course just played (dInfo_c) changes it:
   8 another course, 9 nothing new, else the new clear (0-7) */
static void wl_GetCurrentPlayResultStatus(GM_CTX) {
    I2_FN(0x800FA9C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3) & 0xFFu); NV_R(31, gm_u32(INFO_P)); NV_R(29, R(4) & 0xFFu); R(3) = gm_u32(SAVE_MNG_P); NV_R(27, R(5));
    R(4) = 0xFFFFFFFFu; BL(0x800FA9F0u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = R(30); R(5) = R(29); BL(0x800FA9FCu, hle__ZN9SaveBlock17GetLevelConditionEii);
    R(0) = gm_u32(R(31) + INFO_WORLD); R(3) = R(27) & 0xFFu; NV_R(28, gm_u32(R(31) + INFO_RESULT)); NV_R(27, 9);
    if (CMPS(R(3), R(0)) != 0) { NV_R(27, 8); goto out; }
    R(0) = gm_u32(R(31) + INFO_COURSE);
    if (CMPS(R(29), R(0)) != 0) { NV_R(27, 8); goto out; }
    if (CMPS(R(28), 0) == 0) NV_R(27, 0);
    else {
        R(3) = R(30); R(4) = R(29); BL(0x800FAA3Cu, hle_IsCourseOmoteClearSimple__6dWmLibFii);
        int any = CMPS(R(3), 0) != 0;
        if (!any) { R(3) = R(30); R(4) = R(29); BL(0x800FAA50u, hle_IsCourseUraClearSimple__6dWmLibFii); any = CMPS(R(3), 0) != 0; }
        if (any) {
            if (CMPS(R(28), 2) == 0) NV_R(27, 2);
            else if (CMPS(R(28), 3) == 0) NV_R(27, 3);
            else { const int one = CMPS(R(28), 1) == 0; NV_R(27, one ? 6 : 5); }
        }
    }
    R(3) = R(30); R(4) = R(29); BL(0x800FAA94u, hle_IsCourseOtasukeClearSimple__6dWmLibFii);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30); R(4) = R(29); BL(0x800FAAA8u, hle_IsCourseOmoteClearSimple__6dWmLibFii);
        if (CMPS(R(3), 0) == 0) {
            static const int c[5] = { 2, 4, 1, 3, 5 }; static const uint8_t v[5] = { 4, 7, 6, 3, 5 };
            for (int i = 0; i < 5; i++) if (CMPS(R(28), c[i]) == 0) { NV_R(27, v[i]); break; }
        }
    }
    if (CMPS(R(27), 9) == 0) {
        R(3) = R(30); R(4) = R(29); BL(0x800FAB10u, hle_IsCourseUraClearSimple__6dWmLibFii);
        int three = 0;
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30); R(4) = R(29); BL(0x800FAB24u, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii);
            if (CMPS(R(3), 0) != 0 && CMPS(R(28), 3) == 0) three = 1;
        }
        NV_R(27, three ? 3 : 1);
    }
out:
    R(11) = sp + 32; R(3) = R(27);
}
#define INFO_STAGE          80          /* (by use: the course played's number, 255 none) */
/* GetCurrentPlayResultStatus(): the same for dInfo_c's course (+ 80): 9 none, 0 past 41 */
static void wl_GetCurrentPlayResultStatusV(GM_CTX) {
    I2_FN(0x800FAB70u);
    R(4) = 0xFFFFFFFFu; NV_R(31, gm_u32(INFO_P)); R(3) = gm_u32(SAVE_MNG_P); BL(0x800FAB98u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(30, gm_u32(R(31) + INFO_STAGE));
    if (CMPS(R(30), 255) == 0) { R(3) = 9; return; }
    if (CMPS(R(30), 42) >= 0) { R(3) = 0; return; }
    NV_R(31, gm_u32(R(31) + INFO_RESULT)); R(4) = R(30); R(5) = R(30); BL(0x800FABCCu, hle__ZN9SaveBlock17GetLevelConditionEii);
    const int z = CMPS(R(31), 0) == 0;
    NV_R(29, 9);
    if (z) NV_R(29, 0);
    else {
        R(3) = R(30); R(4) = R(30); BL(0x800FABECu, hle_IsCourseOmoteClearSimple__6dWmLibFii);
        int any = CMPS(R(3), 0) != 0;
        if (!any) { R(3) = R(30); R(4) = R(30); BL(0x800FAC00u, hle_IsCourseUraClearSimple__6dWmLibFii); any = CMPS(R(3), 0) != 0; }
        if (any) {
            if (CMPS(R(31), 2) == 0) NV_R(29, 2);
            else if (CMPS(R(31), 3) == 0) NV_R(29, 3);
            else { const int one = CMPS(R(31), 1) == 0; NV_R(29, one ? 6 : 5); }
        }
    }
    R(3) = R(30); R(4) = R(30); BL(0x800FAC44u, hle_IsCourseOtasukeClearSimple__6dWmLibFii);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30); R(4) = R(30); BL(0x800FAC58u, hle_IsCourseOmoteClearSimple__6dWmLibFii);
        if (CMPS(R(3), 0) == 0) {
            static const int c[5] = { 2, 4, 1, 3, 5 }; static const uint8_t v[5] = { 4, 7, 6, 3, 5 };
            for (int i = 0; i < 5; i++) if (CMPS(R(31), c[i]) == 0) { NV_R(29, v[i]); break; }
        }
    }
    if (CMPS(R(29), 9) == 0) {
        R(3) = R(30); R(4) = R(30); BL(0x800FACC0u, hle_IsCourseUraClearSimple__6dWmLibFii);
        int three = 0;
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30); R(4) = R(30); BL(0x800FACD4u, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii);
            if (CMPS(R(3), 0) != 0 && CMPS(R(31), 3) == 0) three = 1;
        }
        NV_R(29, three ? 3 : 1);
    }
    R(3) = R(29);
}
/* 0x800FAD40 (by use): an open status that counts as opened (1, 2) */
static void wl_isOpen(GM_CTX, uint32_t top) {
    R(4) = R(3) - 1; R(3) = top;
    R(0) = top - R(4); ctx->xer_ca = top >= R(4);
    R(3) = R(3) | ~R(4); R(0) = R(0) >> 1; R(0) = R(3) - R(0); R(3) = R(0) >> 31;
}
/* IsCourseOpened(world, course) */
static void wl_IsCourseOpened(GM_CTX) {
    I2_FN(0x800FAD10u);
    BL(0x800FAD20u, hle_GetOpenStatus__6dWmLibFii); BL(0x800FAD24u, hle_fn_800FAD40);
}
/* IsCourseOmoteClear: the normal goal (by any way) */
static void wl_IsCourseOmoteClear(GM_CTX) {
    I2_FN(0x800FAD60u);
    BL(0x800FAD70u, hle_GetClearStatus__6dWmLibFii);
    R(3) = (CMPS(R(3), 1) == 0 || CMPS(R(3), 2) == 0 || CMPS(R(3), 4) == 0) ? 1 : 0;
}
/* IsCourseUraClear: the secret goal */
static void wl_IsCourseUraClear(GM_CTX) {
    I2_FN(0x800FADB0u);
    NV_R(31, R(4)); NV_R(30, R(3)); BL(0x800FADD0u, hle_GetClearStatus__6dWmLibFii);
    if (CMPS(R(3), 1) == 0 || CMPS(R(3), 3) == 0) { R(3) = 1; return; }
    R(3) = R(30); R(4) = R(31); BL(0x800FADF4u, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii);
}
/* IsCourseOtasukeClear: by the Super Guide only */
static void wl_IsCourseOtasukeClear(GM_CTX) {
    I2_FN(0x800FAE10u);
    BL(0x800FAE20u, hle_GetClearStatus__6dWmLibFii);
    R(0) = R(3) - 4; R(0) = cntlzw(R(0)); R(3) = R(0) >> 5;
}
/* IsCourseClear: any clear (1-4) */
static void wl_IsCourseClear(GM_CTX) {
    I2_FN(0x800FAE40u);
    BL(0x800FAE50u, hle_GetClearStatus__6dWmLibFii);
    wl_isOpen(GM_PASS, 3);
}
/* IsCourseFirstOmoteClear(world, course, r5): the course just played cleared the normal goal for
   the first time */
static void wl_IsCourseFirstOmoteClear(GM_CTX) {
    I2_FN(0x800FAE80u);
    NV_R(31, R(5)); NV_R(30, R(4)); R(4) = 0xFFFFFFFFu; NV_R(29, R(3)); R(3) = gm_u32(SAVE_MNG_P);
    BL(0x800FAEB0u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = gm_u32(INFO_P); R(0) = gm_u32(R(4) + INFO_STAGE);
    if (CMPS(R(29), R(0)) != 0) { R(3) = 0; return; }
    R(4) = R(29); R(5) = R(30); BL(0x800FAED4u, hle__ZN9SaveBlock17GetLevelConditionEii);
    R(0) = R(3) & 0x10u; CR0(ctx, R(0));
    if (R(0) != 0) { R(0) = R(3) & 0x80u; CR0(ctx, R(0)); if (R(0) != 0) { R(3) = 0; return; } }
    if (CMPS(R(31), 0) < 0) { R(3) = gm_u32(INFO_P); NV_R(31, gm_u32(R(3) + INFO_WORLD)); }
    R(3) = R(29); R(4) = R(30); R(5) = R(31); BL(0x800FAF0Cu, hle_GetCurrentPlayResultStatus__6dWmLibFiii);
    NV_R(31, R(3)); R(3) = R(29); R(4) = R(30); BL(0x800FAF1Cu, hle_IsCourseOmoteClearSimple__6dWmLibFii);
    if (CMPS(R(3), 0) != 0 && CMPS(R(31), 2) == 0) { R(3) = 1; return; }
    R(3) = R(29); R(4) = R(30); BL(0x800FAF38u, hle_IsCourseOtasukeClearSimple__6dWmLibFii);
    R(3) = (CMPS(R(3), 0) != 0 && CMPS(R(31), 4) == 0) ? 1 : 0;
}
/* IsCourseFirstUraClear(world, course, r5): the secret goal for the first time */
static void wl_IsCourseFirstUraClear(GM_CTX) {
    I2_FN(0x800FAF70u);
    NV_R(31, R(5)); NV_R(30, R(4)); NV_R(29, R(3)); R(6) = gm_u32(INFO_P); R(0) = gm_u32(R(6) + INFO_STAGE);
    if (CMPS(R(3), R(0)) != 0) { R(3) = 0; return; }
    BL(0x800FAFB0u, hle_IsCourseUraClear__6dWmLibFii);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return; }
    R(3) = R(29); R(4) = R(30); R(5) = R(31); BL(0x800FAFC8u, hle_GetCurrentPlayResultStatus__6dWmLibFiii);
    if (CMPS(R(3), 3) == 0) { R(3) = 1; return; }
    R(3) = R(29); R(4) = R(30); BL(0x800FAFE4u, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return; }
    R(3) = gm_u32(INFO_P);
    R(0) = gm_u32(R(3) + INFO_RESULT); if (CMPS(R(0), 3) != 0) { R(3) = 0; return; }
    R(0) = gm_u32(R(3) + INFO_COURSE); if (CMPS(R(0), 3) != 0) { R(3) = 0; return; }
    R(0) = gm_u32(R(3) + INFO_STAGE); if (CMPS(R(0), 2) != 0) { R(3) = 0; return; }
    R(3) = 1;
}
/* IsCourseFirstClear(world, course) */
static void wl_IsCourseFirstClear(GM_CTX) {
    I2_FN(0x800FB040u);
    NV_R(29, R(4)); NV_R(28, R(3)); R(5) = gm_u32(INFO_P); R(0) = gm_u32(R(5) + INFO_STAGE);
    if (CMPS(R(3), R(0)) != 0) { R(3) = 0; return; }
    R(3) = gm_u32(SAVE_MNG_P); R(4) = 0xFFFFFFFFu; BL(0x800FB088u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = R(28); R(5) = R(29); BL(0x800FB094u, hle__ZN9SaveBlock17GetLevelConditionEii);
    R(5) = gm_u32(INFO_P); NV_R(31, R(3)); R(3) = R(28); R(4) = R(29); R(5) = gm_u32(R(5) + INFO_WORLD);
    BL(0x800FB0ACu, hle_GetCurrentPlayResultStatus__6dWmLibFiii);
    const int two = CMPS(R(3), 2) == 0;
    NV_R(30, 0);
    if (two) {
        R(0) = R(31) & 0x80u; CR0(ctx, R(0));
        if (R(0) == 0) { R(3) = R(28); R(4) = R(29); BL(0x800FB0CCu, hle_IsCourseUraClear__6dWmLibFii); if (CMPS(R(3), 0) == 0) NV_R(30, 1); }
    } else if (CMPS(R(3), 3) == 0) {
        R(3) = R(28); R(4) = R(29); BL(0x800FB0F0u, hle_IsCourseOmoteClear__6dWmLibFii); if (CMPS(R(3), 0) == 0) NV_R(30, 1);
    } else if (CMPS(R(3), 4) == 0) {
        R(3) = R(28); R(4) = R(29); BL(0x800FB114u, hle_IsCourseOtasukeClear__6dWmLibFii); if (CMPS(R(3), 0) != 0) NV_R(30, 1);
    }
    R(3) = R(30);
}
/* Is...ClearSimple(world, course): the save file's condition bit */
static void wl_clearSimple(GM_CTX, uint32_t fn, uint32_t bit) {
    I2_FN(fn); /* FNADDR 0x800FB150 0x800FB1A0 0x800FB1F0 0x800FB240 */
    NV_R(31, R(4)); R(4) = 0xFFFFFFFFu; NV_R(30, R(3)); R(3) = gm_u32(SAVE_MNG_P);
    BL(fn + 0x28, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = R(30); R(5) = R(31); R(6) = bit; BL(fn + 0x38, hle_CheckLevelCondition__9SaveBlockFiii);
}
/* IsCourseFailed(world, course, r5) */
static void wl_IsCourseFailed(GM_CTX) {
    I2_FN(0x800FB290u);
    BL(0x800FB2A0u, hle_GetCurrentPlayResultStatus__6dWmLibFiii);
    R(3) = (CMPS(R(3), 1) == 0 || CMPS(R(3), 6) == 0) ? 1 : 0;
}
/* 0x800FB2D0 (by use): the save file's world flag r3 (fn_800CE350(r3, 1)) as 0 / 1 */
static void wl_worldFlag(GM_CTX) {
    I2_FN(0x800FB2D0u);
    R(4) = 0xFFFFFFFFu; NV_R(31, R(3)); R(3) = gm_u32(SAVE_MNG_P); BL(0x800FB2F0u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = R(31); R(5) = 1; BL(0x800FB2FCu, hle_fn_800CE350);
    R(3) &= 0xFFu; R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = R(0) >> 31;
}
/* the Toad house at the start point: its kind (the save file's, by world), and the three colours */
static void wl_getStartPointKinokoHouseKindNum(GM_CTX) {
    I2_FN(0x800FB350u);
    R(4) = 0xFFFFFFFFu; R(3) = gm_u32(SAVE_MNG_P); BL(0x800FB368u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = gm_u8(WM_WORLD); BL(0x800FB370u, hle_fn_800CE250);
}
/* 0x800FB380 (by use): set it (fn_800CE240(world, r3)) */
static void wl_setStartPointKinokoHouseKind(GM_CTX) {
    I2_FN(0x800FB380u);
    R(4) = 0xFFFFFFFFu; NV_R(31, R(3)); R(3) = gm_u32(SAVE_MNG_P); BL(0x800FB3A0u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = gm_u8(WM_WORLD); R(5) = R(31); BL(0x800FB3ACu, hle_fn_800CE240);
}
/* isStartPointKinokoHouseStar (1, 4) / 0x800FB410 the 1-up one (3, 6) / isStartPointKinokoHouseRed (2, 5) */
static void wl_kinokoKind(GM_CTX, uint32_t fn, uint32_t a, uint32_t b) {
    I2_FN(fn); /* FNADDR 0x800FB3C0 0x800FB410 0x800FB460 */
    NV_R(31, 0); BL(fn + 0x18, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
    R(0) = R(3) & 0xFFu;
    int yes = CMPU(R(0), a) == 0;
    if (!yes) { BL(fn + 0x28, hle_getStartPointKinokoHouseKindNum__6dWmLibFv); R(0) = R(3) & 0xFFu; yes = CMPU(R(0), b) == 0; }
    if (yes) NV_R(31, 1);
    R(3) = R(31);
}
#define WM_MAP_ROUTES       416         /* (by use: the routes, 3,064 bytes per map) */
#define WM_ROUTES_SIZE      3064
/* the map's routes (r3 <- the current map's) */
static void wl_routes(GM_CTX, int r) {
    R(0) = gm_u32(R(r) + WM_MAP_CSV); R(0) = (uint32_t)((int32_t)R(0) * WM_ROUTES_SIZE); R(3) = R(r) + R(0); R(3) += WM_MAP_ROUTES;
}
/* 0x800FB4B0 (by use): r5 <- the route ("mt" + r4 + "a" / + "a0" .. "a8") the map r3 takes from the
   route r4: the plain one if it exists, else the first numbered one whose course (+ 2004 the world)
   is cleared that way; 1, 0 none */
static void wl_nextRoute(GM_CTX) {
    I2_FN(0x800FB4B0u);
    gptr sp = gm_frame_sp;
    R(6) = 'm'; R(0) = 't'; NV_R(25, R(3)); NV_R(27, R(5)); gm_set_u8(sp + 36, (uint8_t)R(6)); NV_R(26, R(4));
    R(3) = sp + 38; R(5) = 9; gm_set_u8(sp + 37, (uint8_t)R(0)); BL(0x800FB4ECu, strncpy_802E19F8);
    R(0) = 'a'; NV_R(31, 0); gm_set_u8(sp + 47, (uint8_t)R(0)); R(3) = R(25); R(4) = sp + 36; gm_set_u8(sp + 48, (uint8_t)R(31));
    BL(0x800FB508u, hle_fn_800F11C0);
    if (CMPS(R(3), 0) != 0) { R(3) = R(27); R(4) = sp + 36; R(5) = 14; BL(0x800FB520u, strncpy_802E19F8); R(3) = 1; R(11) = sp + 96; return; }
    gm_set_u8(R(27), (uint8_t)R(31)); NV_R(29, 0); NV_R(30, '0');
    for (;;) {
        gm_set_u8(sp + 48, (uint8_t)R(30)); R(3) = R(25); R(4) = sp + 36; gm_set_u8(sp + 49, (uint8_t)R(31));
        BL(0x800FB548u, hle_fn_800F11C0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(26); R(4) = sp + 16; BL(0x800FB55Cu, hle_GetEndPointNameFromRouteName__6dWmLibFPCcPc);
            R(3) = R(26); R(4) = R(29); R(5) = sp + 24; BL(0x800FB56Cu, hle_fn_800FB6C0); NV_R(31, R(3));
            R(3) = sp + 24; R(4) = sp + 8; BL(0x800FB57Cu, hle_GetStartPointNameFromRouteName__6dWmLibFPCcPc);
            R(3) = sp + 8; BL(0x800FB584u, hle_GetCourseNoFromPointName__6dWmLibFPCc); NV_R(30, R(3));
            R(3) = gm_u32(R(25) + 2004); R(4) = R(30); BL(0x800FB594u, hle_GetClearStatus__6dWmLibFii);
            const int z = CMPS(R(31), 0) == 0;
            NV_R(28, 0);
            if (z) {
                R(3) = gm_u32(R(25) + 2004); R(4) = R(30); BL(0x800FB5ACu, hle_IsCourseOmoteClear__6dWmLibFii);
                if (CMPS(R(3), 0) != 0) { R(0) = gm_u8(sp + 47); R(5) = R(29); R(3) = sp + 24; R(4) = EXTSB(R(0)); BL(0x800FB5C8u, hle_fn_800FB900); NV_R(28, R(3)); }
            } else if (CMPS(R(31), 1) == 0) {
                R(3) = gm_u32(R(25) + 2004); R(4) = R(30); BL(0x800FB5E4u, hle_IsCourseUraClear__6dWmLibFii);
                if (CMPS(R(3), 0) != 0) { R(0) = gm_u8(sp + 47); R(5) = R(29); R(3) = sp + 24; R(4) = EXTSB(R(0)); BL(0x800FB600u, hle_fn_800FB900); NV_R(28, R(3)); }
            }
            if (CMPS(R(28), 0) == 0) { R(3) = R(27); R(4) = sp + 36; R(5) = 14; BL(0x800FB61Cu, strncpy_802E19F8); }   /* (this numbered route) */
            else { R(3) = R(26); R(4) = R(29); R(5) = R(27); BL(0x800FB634u, hle_fn_800FB7F0); }                     /* (the route on from it) */
            R(3) = 1; R(11) = sp + 96; return;
        }
        NV_R(29, R(29) + 1); NV_R(30, R(30) + 2);
        if (CMPS(R(29), 5) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(3) = 0; R(11) = sp + 96;
}
/* 0x800FB670 (by use): r4 <- the nine letters after a route name's first two */
static void wl_routeTail(GM_CTX) {
    I2_FN(0x800FB670u);
    R(6) = R(3); R(5) = 9; NV_R(31, R(4)); R(3) = R(31); R(4) = R(6) + 2; BL(0x800FB698u, strncpy_802E19F8);
    R(0) = 0; gm_set_u8(R(31) + 9, 0);
}
/* the last letter of a route name as its digit (r4: 1 when it is one), r3 = the name */
static void wl_lastDigit(GM_CTX, uint32_t ra, int r) {
    R(3) = R(r); BL(ra, strlen_802DC69C);
    R(3) = R(r) + R(3); R(4) = 0; R(0) = gm_u8(R(3) - 1); R(3) = EXTSB(R(0)); R(0) = (R(3) - '0') & 0xFFu;
    if (CMPU(R(0), 9) <= 0) R(4) = 1;
}
/* 0x800FB6C0 (by use): r5 <- the map's route numbered r4 that ends where the route r3 ends (another
   one); the direction table it is in (fn_800FA7E0) */
static void wl_routeSameEnd(GM_CTX) {
    I2_FN(0x800FB6C0u);
    gptr sp = gm_frame_sp;
    NV_R(27, gm_u32(WM_MAP_P)); NV_R(29, R(4)); NV_R(28, R(3)); NV_R(30, R(5)); R(4) = sp + 16;
    BL(0x800FB6ECu, hle_GetEndPointNameFromRouteName__6dWmLibFPCcPc);
    NV_R(31, 0);
    for (;;) {
        wl_routes(GM_PASS, 27); BL(0x800FB7C0u, hle_fn_800F11D0);
        if (CMPS(R(31), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(31); wl_routes(GM_PASS, 27); BL(0x800FB70Cu, hle_fn_800F11E0);
        NV_R(26, R(3)); R(4) = sp + 24; BL(0x800FB718u, hle_fn_800FB670);
        wl_lastDigit(GM_PASS, 0x800FB720u, 26);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(3) - '0';
            if (CMPS(R(0), R(29)) == 0) {
                R(3) = sp + 24; R(4) = sp + 8; BL(0x800FB764u, hle_GetEndPointNameFromRouteName__6dWmLibFPCcPc);
                R(3) = R(28); R(4) = sp + 24; R(5) = 10; BL(0x800FB774u, hle_strncmp);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = sp + 16; R(4) = sp + 8; R(5) = 5; BL(0x800FB78Cu, hle_strncmp);
                    if (CMPS(R(3), 0) == 0) { R(3) = R(30); R(4) = sp + 24; R(5) = 10; BL(0x800FB7A4u, strncpy_802E19F8); break; }
                }
            }
        }
        NV_R(31, R(31) + 1);
    }
    R(3) = sp + 24; BL(0x800FB7D0u, hle_fn_800FA7E0);
    R(11) = sp + 64;
}
/* 0x800FB7F0 (by use): r5 <- the map's route numbered r4 + 1 starting where the route r3 starts */
static void wl_routeSameStart(GM_CTX) {
    I2_FN(0x800FB7F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, gm_u32(WM_MAP_P)); NV_R(28, R(4) + 1); NV_R(31, R(5)); R(4) = sp + 16;
    BL(0x800FB818u, hle_GetStartPointNameFromRouteName__6dWmLibFPCcPc);
    NV_R(27, 0);
    for (;;) {
        wl_routes(GM_PASS, 30); BL(0x800FB8D4u, hle_fn_800F11D0);
        if (CMPS(R(27), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(27); wl_routes(GM_PASS, 30); BL(0x800FB838u, hle_fn_800F11E0);
        NV_R(29, R(3)); R(4) = sp + 24; BL(0x800FB844u, hle_fn_800FB670);
        wl_lastDigit(GM_PASS, 0x800FB84Cu, 29);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(3) - '0';
            if (CMPS(R(0), R(28)) == 0) {
                R(3) = sp + 24; R(4) = sp + 8; BL(0x800FB890u, hle_GetStartPointNameFromRouteName__6dWmLibFPCcPc);
                R(3) = sp + 8; R(4) = sp + 16; R(5) = 5; BL(0x800FB8A0u, hle_strncmp);
                if (CMPS(R(3), 0) == 0) { R(3) = R(31); R(4) = R(29); R(5) = 14; BL(0x800FB8B8u, strncpy_802E19F8); break; }
            }
        }
        NV_R(27, R(27) + 1);
    }
    R(11) = sp + 64;
}
/* 0x800FB900 (by use): the map's route "mt" + r3 (10) + r4 + ('0' + r5) (fn_800F0170) */
static void wl_findRoute(GM_CTX) {
    I2_FN(0x800FB900u);
    gptr sp = gm_frame_sp;
    R(6) = 'm'; R(0) = 't'; NV_R(30, R(5)); R(5) = 10; NV_R(29, R(4)); R(4) = R(3); R(3) = sp + 10;
    gm_set_u8(sp + 8, (uint8_t)R(6)); NV_R(31, gm_u32(WM_MAP_P)); gm_set_u8(sp + 9, (uint8_t)R(0));
    BL(0x800FB944u, strncpy_802E19F8);
    R(3) = R(30) + '0'; R(0) = 0; gm_set_u8(sp + 19, (uint8_t)R(29)); R(4) = sp + 8; gm_set_u8(sp + 20, (uint8_t)R(3));
    gm_set_u8(sp + 21, 0); wl_routes(GM_PASS, 31); BL(0x800FB970u, hle_fn_800F0170);
}
#define WM_PLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance */
#define WM_PLY_NEXT         388
#define WM_PLY_SHOWN        292
#define WM_PLY_STATE        464
/* 0x800FB990 (by use): every walker shown is in state 12 */
static void wl_walkersState12(GM_CTX) {
    R(4) = gm_u32(WM_PLAYER_P); R(3) = 1; R(5) = gm_u32(R(4) + WM_PLY_NEXT);
    for (;;) {
        if (CMPS(R(5), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(5) + WM_PLY_SHOWN);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(5) + WM_PLY_STATE); R(0) = R(4) - 12; R(0) = cntlzw(R(0)) >> 5; R(3) &= R(0);
            R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = R(0) >> 31;
        }
        R(5) = gm_u32(R(5) + WM_PLY_NEXT);
    }
}
/* a call by address (through the function table: to a native when the callee is one), for callees
   outside this file whose names other files may change */
#define BLX(ra, addr) (ctx->lr = (ra), ppc_call_indirect(ctx, base, (addr)))
#define SC_WMAP_INIT        0x801027C0u /* (dScWMap_c's, by use) */
#define CHECK_SINGLE        0x800FC9C0u /* CheckIfSinglePlayer */
#define SC_IS_COURSE_TYPE   0x80102750u /* dScWMap_c::IsCourseType */
#define INFO_FIRST_SECRET   109         /* u8 */
#define INFO_896            896
#define INFO_ENEMY          156
#define INFO_SINGLE_OFF     100         /* (by use: unset the start's flags 176 when ...) */
#define INFO_MULTI_OFF      104
/* the course condition: check / set */
static void wl_clearSet(GM_CTX, uint32_t ra1, uint32_t bit1, uint32_t ra2, uint32_t bit2, uint32_t vnew, uint32_t vold,
                        uint32_t ra3, uint32_t setbit) {
    R(3) = R(31); R(4) = R(29); R(5) = R(30); R(6) = bit1; BL(ra1, hle_CheckLevelCondition__9SaveBlockFiii);
    int had = CMPS(R(3), 0) != 0;
    if (!had && ra2) { R(3) = R(31); R(4) = R(29); R(5) = R(30); R(6) = bit2; BL(ra2, hle_CheckLevelCondition__9SaveBlockFiii); had = CMPS(R(3), 0) != 0; }
    R(3) = gm_u32(INFO_P); R(0) = had ? vold : vnew; gm_set_u32(R(3) + INFO_RESULT, R(0));
    R(3) = R(31); R(4) = R(29); R(5) = R(30); R(6) = setbit; BL(ra3, hle_SetLevelCondition__9SaveBlockFiii);
}
/* 0x800FB9E0 (by use): a course cleared (r3 the secret exit, r4 by the Super Guide, r5 the world,
   r6 the course) - dInfo_c's result (2 / 3 new, 4 / 5 again), the save file's condition bit, the
   enemies' revival, the Toad houses reset after 8-Castle (world 8 course 23), the start's flags,
   the airship's bits; then dScWMap_c's fn_801027C0 */
static void wl_setClear(GM_CTX) {
    I2_FN(0x800FB9E0u);
    gptr sp = gm_frame_sp;
    R(7) = gm_u32(INFO_P);
    const int w2 = CMPU(R(5), 2) == 0;
    NV_R(27, R(3)); NV_R(28, R(4)); gm_set_u8(R(7) + INFO_FIRST_SECRET, (uint8_t)R(4)); NV_R(29, R(5)); NV_R(30, R(6)); NV_R(31, 1);
    if (w2 && CMPU(R(6), 3) == 0) {             /* (3-Castle ... by the Super Guide: kept) */
        R(4) = gm_u32(INFO_P); R(0) = gm_u8(R(4) + INFO_896);
        if (CMPS(R(0), 0) != 0 && CMPS(R(3), 0) != 0) NV_R(31, 0);
    }
    R(3) = gm_u32(SAVE_MNG_P); R(4) = 0xFFFFFFFFu; BL(0x800FBA48u, hle_getSaveGame__10dSaveMng_cFSc);
    const int keep = CMPS(R(31), 0) == 0;
    NV_R(31, R(3));
    if (!keep) {
        R(3) = R(29); R(4) = R(30); BL(0x800FBA60u, hle_IsCourseOmoteClearSimple__6dWmLibFii);
        if (CMPS(R(28), 0) != 0) {
            if (CMPS(R(27), 0) == 0) wl_clearSet(GM_PASS, 0x800FBA84u, 0x10, 0x800FBAA0u, 0x80, 2, 4, 0x800FBAD8u, 0x80);
            else wl_clearSet(GM_PASS, 0x800FBAF0u, 0x20, 0x800FBB0Cu, 0x100, 3, 5, 0x800FBB44u, 0x100);
        } else {
            if (CMPS(R(27), 0) != 0) wl_clearSet(GM_PASS, 0x800FBB64u, 0x20, 0x800FBB80u, 0x100, 3, 5, 0x800FBBB8u, 0x20);
            else wl_clearSet(GM_PASS, 0x800FBBD0u, 0x10, 0, 0, 2, 4, 0x800FBC08u, 0x10);
        }
    }
    R(3) = R(30); BL(0x800FBC10u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    if (CMPS(R(3), 5) == 0) {                   /* an enemy: its revival count 4 */
        R(4) = gm_u32(INFO_P); R(3) = R(29); R(5) = 4; R(4) = gm_u32(R(4) + INFO_ENEMY); BL(0x800FBC2Cu, hle_fn_800FC190);
    }
    R(3) = 7; R(4) = 23; BL(0x800FBC38u, hle_IsCourseFirstClear__6dWmLibFii);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800FBC44u, hle_fn_800FBDA0);
        R(3) = gm_u32(INFO_P); R(0) = 0; gm_set_u32(R(3) + INFO_WORLD, 0);
        gm_set_u8(R(31) + 3, 0); gm_set_u8(R(31) + 4, 0); gm_set_u8(R(31) + 5, 0);
    } else if (CMPU(R(29), 7) == 0 && CMPU(R(30), 23) == 0) {
        R(3) = gm_u32(INFO_P); R(0) = 0; gm_set_u32(R(3) + 60, R(29));
        R(3) = gm_u32(INFO_P); gm_set_u32(R(3) + 64, R(0));
        R(3) = gm_u32(INFO_P); R(0) = gm_u32(R(3) + 72); gm_set_u32(R(3) + INFO_WORLD, R(0));
    }
    BLX(0x800FBC94u, CHECK_SINGLE);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(INFO_P); R(0) = gm_u32(R(3) + INFO_SINGLE_OFF);
        if (CMPS(R(0), 0) != 0) { R(3) = R(29); R(4) = 38; R(5) = 176; BL(0x800FBCBCu, hle_fn_800FBED0); }
    }
    BLX(0x800FBCC0u, CHECK_SINGLE);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(INFO_P); R(0) = gm_u32(R(3) + INFO_MULTI_OFF);
        if (CMPS(R(0), 0) != 0) { R(3) = R(29); R(4) = 38; R(5) = 176; BL(0x800FBCE8u, hle_fn_800FBED0); }
    }
    if (CMPU(R(30), 38) == 0) {                 /* the start: the airship's place */
        R(0) = gm_u32(INFO_P); R(5) = 42; R(4) = 3; R(3) = R(0) + R(29); gm_set_u8(R(3) + 917, (uint8_t)R(5));
        R(0) = gm_u32(INFO_P); R(3) = R(0) + R(29); gm_set_u8(R(3) + 937, (uint8_t)R(4));
    }
    BLX(0x800FBD14u, SC_WMAP_INIT);
    R(11) = sp + 32;
}
#define WM_25A              0x8042A25Au /* (dScWMap_c's bytes, by use: + 1 / + 3 copied to them) */
#define WM_258              0x8042A258u
#define WM_259              0x8042A259u
/* 0x800FBD30 (by use): back from a course not cleared (r3: also copy 0x8042A25B / D) */
static void wl_courseOut(GM_CTX) {
    I2_FN(0x800FBD30u);
    NV_R(31, R(3)); R(0) = gm_u8(WM_259);
    if (CMPS(R(0), 0) != 0) { R(0) = 1; gm_set_u8(WM_258, 1); }
    BL(0x800FBD5Cu, hle_fn_800FBDA0);
    R(3) = gm_u32(INFO_P); R(4) = 0;
    const int z = CMPS(R(31), 0) == 0;
    R(0) = 255; gm_set_u32(R(3) + INFO_RESULT, R(4)); R(3) = gm_u32(INFO_P); gm_set_u32(R(3) + INFO_COURSE, R(0));
    if (!z) { R(3) = gm_u8(WM_25A + 1); R(0) = gm_u8(WM_25A + 3); gm_set_u8(WM_25A, (uint8_t)R(3)); gm_set_u8(WM_25A + 2, (uint8_t)R(0)); }
}
/* 0x800FBDA0 (by use): reset every world's Toad houses */
static void wl_resetKinokoAll(GM_CTX) {
    I2_FN(0x800FBDA0u);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31); BL(0x800FBDBCu, hle_fn_800FBE60); NV_R(31, R(31) + 1);
        if (CMPS(R(31), 10) < 0) { GM_LOOP(); continue; }
        break;
    }
}
#define KINOKO_COURSES      0x802F3440u /* s32 [7]: 25 .. 31 */
/* 0x800FBDE0 (by use): a Toad house cleared in any world */
static void wl_anyKinokoClear(GM_CTX) {
    I2_FN(0x800FBDE0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0); NV_R(28, 0); NV_R(31, 0x802F0000u);
    for (;;) {
        NV_R(30, KINOKO_COURSES); NV_R(27, 0);
        for (;;) {
            R(4) = gm_u32(R(30)); R(3) = R(28); BL(0x800FBE14u, hle_IsCourseClear__6dWmLibFii);
            if (CMPS(R(3), 0) != 0) { NV_R(29, 1); break; }
            NV_R(27, R(27) + 1); NV_R(30, R(30) + 4);
            if (CMPU(R(27), 7) < 0) { GM_LOOP(); continue; }
            break;
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 10) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(11) = sp + 32; R(3) = R(29);
}
/* 0x800FBE60 (by use): reset world r3's Toad houses (their bits 0xB0) */
static void wl_resetKinoko(GM_CTX) {
    I2_FN(0x800FBE60u);
    R(4) = 0xFFFFFFFFu; NV_R(29, R(3)); R(3) = gm_u32(SAVE_MNG_P); BL(0x800FBE88u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(31, 0x802F0000u); NV_R(30, 0); NV_R(31, KINOKO_COURSES);
    for (;;) {
        R(4) = gm_u32(R(31)); R(3) = R(29); R(5) = 176; BL(0x800FBEA4u, hle_fn_800FBED0);
        NV_R(30, R(30) + 1); NV_R(31, R(31) + 4);
        if (CMPU(R(30), 7) < 0) { GM_LOOP(); continue; }
        break;
    }
}
/* 0x800FBED0 (by use): clear the course condition bits r5 of world r3's course r4 */
static void wl_unsetCondition(GM_CTX) {
    I2_FN(0x800FBED0u);
    NV_R(31, R(5)); NV_R(30, R(4)); R(4) = 0xFFFFFFFFu; NV_R(29, R(3)); R(3) = gm_u32(SAVE_MNG_P);
    BL(0x800FBF00u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = R(29); R(5) = R(30); R(6) = R(31); BL(0x800FBF10u, hle_UnsetLevelCondition__9SaveBlockFiii);
}
/* 0x800FBF30 (by use): the last world (0-7) whose flag 1 is set (fn_800CE350), 0 */
static void wl_lastWorldFlag(GM_CTX) {
    I2_FN(0x800FBF30u);
    R(4) = 0xFFFFFFFFu; R(3) = gm_u32(SAVE_MNG_P); BL(0x800FBF54u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(31, R(3)); NV_R(30, 0); NV_R(29, 0);
    for (;;) {
        R(3) = R(31); R(4) = R(29); R(5) = 1; BL(0x800FBF70u, hle_fn_800CE350);
        R(0) = R(3) & 0xFFu; CR0(ctx, R(0));
        if (R(0) != 0) NV_R(30, R(29));
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 8) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(3) = R(30);
}
/* 0x800FBFB0 (by use): the airship isn't past this world (or this is world 8) */
static void wl_shipHere(GM_CTX) {
    I2_FN(0x800FBFB0u);
    BL(0x800FBFC0u, hle_fn_800FBF30);
    R(4) = gm_u8(WM_WORLD); R(0) = 1;
    if (CMPS(R(3), R(4)) > 0 && CMPU(R(4), 7) != 0) R(0) = 0;
    R(3) = R(0);
}
/* isKoopaShipAnchor: the airship has moved on from this world (not world 8) */
static void wl_isKoopaShipAnchor(GM_CTX) {
    I2_FN(0x800FBFF0u);
    NV_R(31, 0); BL(0x800FC008u, hle_fn_800FBFB0);
    if (CMPS(R(3), 0) == 0) { R(0) = gm_u8(WM_WORLD); if (CMPU(R(0), 7) != 0) NV_R(31, 1); }
    R(3) = R(31);
}
/* 0x800FC040 (by use): the map's current route direction ('0' 1, '1' 0, none 1, else 2) */
static void wl_mapDir(GM_CTX) {
    I2_FN(0x800FC040u);
    R(3) = gm_u32(WM_MAP_P); BL(0x800FC054u, hle_fn_801002F0);
    const int none = CMPS(R(3), 0) == 0;
    R(4) = 2;
    if (none) R(4) = 1;
    else {
        R(3) = gm_u8(R(3) + 3);
        if (CMPS(R(3), '0') == 0) R(4) = 1;
        R(0) = EXTSB(R(3));
        if (CMPS(R(0), '1') == 0) R(4) = 0;
    }
    R(3) = R(4);
}
#define WM_POINT_COUNT      13216       /* (by use: the points' count) */
/* 0x800FC0A0 (by use): the map has an airship point */
static void wl_mapHasAirship(GM_CTX) {
    I2_FN(0x800FC0A0u);
    R(3) = 0x10000u; R(0) = WM_POINTS_SIZE; NV_R(29, 0); NV_R(28, 0); R(4) = gm_u32(WM_MAP_P);
    R(3) = gm_u32(R(4) + WM_MAP_CSV); R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0)); R(3) = R(4) + R(0);
    NV_R(30, gm_u32(R(3) + WM_POINT_COUNT)); NV_R(31, R(3) + WM_POINTS);
    for (;;) {
        if (CMPS(R(28), R(30)) >= 0) break;
        GM_LOOP();
        R(3) = R(31); R(4) = R(28); BL(0x800FC0F4u, hle_fn_800F56B0);
        BL(0x800FC0F8u, hle_GetCourseNoFromPointName__6dWmLibFPCc); BL(0x800FC0FCu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
        if (CMPS(R(3), 8) == 0) { NV_R(29, 1); break; }
        NV_R(28, R(28) + 1);
    }
    R(3) = R(29);
}
/* getEnemyRevivalCount(world, enemy) / 0x800FC190 its setter (r5) */
static void wl_getEnemyRevivalCount(GM_CTX) {
    I2_FN(0x800FC140u);
    NV_R(31, R(4)); R(4) = 0xFFFFFFFFu; NV_R(30, R(3)); R(3) = gm_u32(SAVE_MNG_P); BL(0x800FC168u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = R(30); R(5) = R(31); BL(0x800FC174u, hle_fn_800CE450); R(3) &= 0xFFu;
}
static void wl_setEnemyRevivalCount(GM_CTX) {
    I2_FN(0x800FC190u);
    NV_R(31, R(5)); NV_R(30, R(4)); R(4) = 0xFFFFFFFFu; NV_R(29, R(3)); R(3) = gm_u32(SAVE_MNG_P);
    BL(0x800FC1C0u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = R(29); R(5) = R(30); R(6) = R(31); BL(0x800FC1D0u, hle_fn_800CE430);
}
#define F_ZERO              0x8042D024u
#define F_DIR_MIN           0x8042D028u /* 3.0 */
#define FABS(d, s) (ctx->f[d].u = ctx->f[s].u & ~0x8000000000000000ull)
/* getPointDir(from, to): the main direction from a point to another - 0 / 1 along y, 2 / 3 along
   z, 4 / 5 along x (the larger of x / z when either differs by 3 or more), 6 none */
static void wl_getPointDir(GM_CTX) {
    LF(2, R(3)); R(0) = 6; LF(1, R(4)); LF(0, F_DIR_MIN); FS(6, F(2) - F(1)); LF(2, R(3) + 8); LF(1, R(4) + 8);
    LF(4, R(3) + 4); FABS(5, 6); LF(3, R(4) + 4); FS(2, F(2) - F(1)); FS(3, F(4) - F(3)); F(1) = frsp(F(5));
    cr_fcmp(ctx, 0, F(1), F(0)); CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int flat = CR_BIT(ctx, 2);
    if (!flat) { FABS(1, 2); F(1) = frsp(F(1)); cr_fcmp(ctx, 0, F(1), F(0)); CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))); flat = CR_BIT(ctx, 2); }
    if (flat) {
        FABS(0, 2); FABS(1, 6); F(0) = frsp(F(0)); F(1) = frsp(F(1)); cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) { LF(0, F_ZERO); cr_fcmp(ctx, 0, F(6), F(0)); R(0) = CR_BIT(ctx, 1) ? 4 : 5; }
        else { LF(0, F_ZERO); cr_fcmp(ctx, 0, F(2), F(0)); R(0) = CR_BIT(ctx, 1) ? 3 : 2; }
    } else {
        FABS(1, 3); F(1) = frsp(F(1)); cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) { LF(0, F_ZERO); cr_fcmp(ctx, 0, F(3), F(0)); R(0) = CR_BIT(ctx, 1) ? 1 : 0; }
    }
    R(3) = R(0);
}
/* 0x800FC2D0 (by use): r3 <- a direction's unit vector (5 +x, 4 -x, 2 +z, 3 -z, else +z) */
static void wl_dirVector(GM_CTX) {
    static const int c[4] = { 5, 4, 2, 3 };
    int k = -1;
    for (int i = 0; i < 4; i++) if (CMPS(R(4), c[i]) == 0) { k = i; break; }
    if (k == 0 || k == 1) {
        LF(0, F_ZERO); LF(1, k == 0 ? F_ONE : F_M1); STF(R(3), 1); STF(R(3) + 4, 0); STF(R(3) + 8, 0);
    } else {
        LF(1, F_ZERO); LF(0, k == 3 ? F_M1 : F_ONE); STF(R(3), 1); STF(R(3) + 4, 1); STF(R(3) + 8, 0);
    }
}
/* 0x800FC370 (by use): world 9 */
static void wl_isWorld9(GM_CTX) {
    R(3) = gm_u8(WM_WORLD); R(0) = R(3) - 8; R(0) = cntlzw(R(0)); R(3) = R(0) >> 5;
}
/* 0x800FC390 (by use): 3 x world r3's courses of type 2 (dScWMap_c::IsCourseType): its Star Coins */
static void wl_starCoinsMax(GM_CTX) {
    I2_FN(0x800FC390u);
    NV_R(31, 0); NV_R(30, 0); NV_R(29, R(3));
    for (;;) {
        R(3) = R(29); R(4) = R(30); R(5) = 2; BLX(0x800FC3C4u, SC_IS_COURSE_TYPE);
        if (CMPS(R(3), 0) != 0) NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 42) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(0) = LSL2(R(31)); R(3) = R(0) - R(31);
}
/* 0x800FC400 (by use): world r3's Star Coins all collected (fn_800CE190 >= the maximum) */
static void wl_starCoinsAll(GM_CTX) {
    I2_FN(0x800FC400u);
    R(4) = 0xFFFFFFFFu; NV_R(30, R(3)); R(3) = gm_u32(SAVE_MNG_P); BL(0x800FC424u, hle_getSaveGame__10dSaveMng_cFSc);
    if (CMPU(R(30), 9) > 0) { R(3) = 0; return; }
    R(4) = R(30); BL(0x800FC434u, hle_fn_800CE190); NV_R(31, R(3)); R(3) = R(30); BL(0x800FC440u, hle_fn_800FC390);
    R(5) = SRAWI31(R(31)); R(4) = R(3) >> 31;
    { const uint64_t t = (uint64_t)(uint32_t)~R(3) + R(31) + 1; R(0) = (uint32_t)t; ctx->xer_ca = (uint32_t)(t >> 32); }
    { const uint64_t t = (uint64_t)R(5) + R(4) + ctx->xer_ca; R(3) = (uint32_t)t; ctx->xer_ca = (uint32_t)(t >> 32); }
}
/* 0x800FC480 (by use): r3 <- the vector r4 moved by f1 in direction r5 */
static void wl_moveDir(GM_CTX) {
    LF(0, R(4) + 8);
    const int c5 = CMPS(R(5), 5) == 0;
    LF(2, R(4) + 4); LF(3, R(4)); STF(R(3), 3); STF(R(3) + 4, 2); STF(R(3) + 8, 0);
    if (c5) { FS(0, F(3) - F(1)); STF(R(3), 0); return; }
    if (CMPS(R(5), 4) == 0) { FS(0, F(3) + F(1)); STF(R(3), 0); return; }
    if (CMPS(R(5), 2) == 0) { FS(0, F(0) - F(1)); STF(R(3) + 8, 0); return; }
    if (CMPS(R(5), 3) == 0) { FS(0, F(0) + F(1)); STF(R(3) + 8, 0); return; }
}
/* 0x800FC4F0 (by use): r3 <- the position of the node named r5 of the model r4 */
static void wl_modelNodePosByName(GM_CTX) {
    I2_FN(0x800FC4F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5)); NV_R(30, R(4)); NV_R(29, R(3)); R(3) = R(30); BL(0x800FC51Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3)); R(4) = R(31); R(3) = sp + 8; BL(0x800FC52Cu, hle_fn_80164F00);
    R(4) = R(3); R(3) = R(30); R(5) = R(29); BL(0x800FC53Cu, hle_fn_80168230);
}
/* getModelNodePos(model, node, out) */
static void wl_getModelNodePos(GM_CTX) {
    I2_FN(0x800FC560u);
    NV_R(31, R(5)); NV_R(30, R(4)); NV_R(29, R(3)); R(3) = R(30); BL(0x800FC58Cu, hle_fn_80168400);
    R(3) = R(30); R(4) = R(31); R(5) = R(29); BL(0x800FC59Cu, hle_fn_80168230);
}

/* ================================================================== hle entry points
   Verified memory: the output buffers. Left out of RT_GM_VERIFY: the course-cleared update
   0x800FB9E0 (a second run finds the bit set: "again"), the others that write the save file are
   idempotent. */
/* ================================================================== the rest of the unit (0x800FC5C0-0x800FD570):
   the view box, the worlds, the last course, the random course of a world (the item / enemy point
   kept in dInfo_c, by use), the continue point, the airship, the courses' simple clears */
#define WM_PLY_POS          172         /* mVec3_c */
#define WM_PLY_DIR          576         /* (by use: 2 / 3 / 4 / 5 the direction it faces) */
#define WM_PLY_POINT        556         /* (by use: its point's index) */
#define WM_SCENE            0x8042A24Eu /* dScWMap_c::m_SceneNo */
#define WORLD_LAST_COURSE   0x802F3420u /* s32 [8]: 23 the castle, 37 the airship (worlds 4 / 6) */
#define CRS_NONE            42
#define CRS_START_NO        38
#define CRS_TOWER_NO        21
#define CRS_CASTLE_NO       23
#define INFO_RND_FLAG       36          /* u8 (by use) */
#define INFO_RND_SET_WORLD  32          /* u8: a world / course to set (by use) */
#define INFO_RND_SET_CRS    33
#define INFO_108            108         /* u8 (by use) */
#define INFO_RND_CRS        917         /* u8 [10] per world: its random course (42 none) */
#define INFO_RND_PREV       927         /* u8 [10]: the one before */
#define INFO_RND_WAIT       937         /* u8 [10]: the countdown */
#define RND_SEEN            0x8042A164u /* u8 (by use: the flag at + 36 last seen) */
#define CS_TYPE_1           1           /* (dScWMap_c::IsCourseType's) */
#define CS_TYPE_16          16
#define CS_TYPE_32          32
#define SAVE_GAME_ANY       0xFFFFFFFFu /* getSaveGame(-1): the current file */
#define SG_FLAGS            2           /* u8 */
#define SG_WORLD            3           /* u8: where to continue: the world, */
#define SG_SCENE            4           /*   the map, */
#define SG_POINT            5           /*   the point */
#define WORLD_8             7           /* (0-based) */
#define PT_NAME_A           0x80428BA0u /* "F101" (r13 - 27360) */
#define PT_NAME_B           0x80428BA8u /* "W8A0" (r13 - 27352) */
#define SND_MAP_IDS_JUMP    0x8031C190u
#define WM_STATIC2          0x8031C09Cu /* (the unit's static 36-byte object) */
#define WM_STATIC2_DT       0x80014200u
#define WM_STATIC2_REC      0x80373D00u
#define WM_STATIC2_P        0x8042A160u /* (r13 - 21792) */
#define OBJ_INIT_12         0x8042CF6Cu
#define OBJ_INIT_G          0x8042CF84u
#define F_2160              0x8042D02Cu
#define F_M30               0x8042D030u
#define F_M478              0x8042D034u
#define WM_FLAGS_P          0x80429F50u /* (by use: -> + 4 x n -> + 8) */

/* cmpwi against each value in turn (CR0 the last); the index of the first equal one, or -1 */
static int wl_chain(GM_CTX, uint32_t v, const int *c, int n) {
    for (int i = 0; i < n; i++) if (CMPS(v, c[i]) == 0) return i;
    return -1;
}
/* 0x800FC5C0 (by use): r3 <- the box (min x y z, max x y z) around the map player, f1 / f2 its
   width / depth, stretched ahead where it faces */
static void wl_viewBox(GM_CTX) {
    I2_FN(0x800FC5C0u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[2].u; ctx->f[30].u = ctx->f[1].u;
    NV_R(30, R(3)); NV_R(31, gm_u32(WM_PLAYER_P));
    BL(0x800FC5F8u, hle_fn_80100940);
    R(0) = gm_u32(R(31) + WM_PLY_DIR); LF(4, R(31) + WM_PLY_POS + 8); LF(2, R(31) + WM_PLY_POS + 4);
    LF(5, R(31) + WM_PLY_POS);
    STF(sp + 20, 5); STF(sp + 24, 2); STF(sp + 28, 4); STF(sp + 8, 5); STF(sp + 12, 2); STF(sp + 16, 4);
    static const int dirs[] = { 5, 4, 2, 3 };
    const int k = wl_chain(GM_PASS, R(0), dirs, 4);
    if (k == 0 || k == 1) {                     /* (along x: the box centred) */
        LF(0, F_HALF); STF(R(30) + 4, 2); FS(1, F(30) * F(0)); FS(0, F(31) * F(0)); STF(R(30) + 16, 2);
        FS(3, F(5) - F(1)); FS(2, F(4) - F(0)); FS(1, F(5) + F(1)); STF(R(30), 3); FS(0, F(4) + F(0));
        STF(R(30) + 8, 2); STF(R(30) + 12, 1); STF(R(30) + 20, 0);
    } else if (k == 2 || k == 3) {              /* (along z: from the two copies) */
        const uint32_t a = k == 2 ? 20 : 8, b = k == 2 ? 8 : 20;
        cr_fcmp(ctx, 0, F(5), F(5));
        STF(R(30), 5); STF(R(30) + 4, 2); STF(R(30) + 8, 4);
        LF(1, F_HALF); F(0) = frsp(F(5)); LF(2, sp + a); FS(5, F(30) * F(1)); LF(6, sp + b); FS(4, F(31) * F(1));
        LF(3, R(30) + 8); LF(1, sp + a + 4); cr_fcmp(ctx, 0, F(2), F(6)); FS(5, F(0) - F(5)); LF(0, sp + a + 8);
        FS(3, F(3) - F(4));
        STF(R(30) + 12, 2); STF(R(30), 5); STF(R(30) + 8, 3); STF(R(30) + 16, 1); STF(R(30) + 20, 0);
        if (!CR_BIT(ctx, 0)) ctx->f[6].u = ctx->f[2].u;
        LF(1, F_HALF); F(2) = frsp(F(6)); LF(0, R(30) + 20); FS(3, F(30) * F(1)); FS(1, F(31) * F(1));
        FS(2, F(2) + F(3)); FS(0, F(0) + F(1)); STF(R(30) + 12, 2); STF(R(30) + 20, 0);
    }
}
/* 0x800FC7F0 / 0x800FC810 / 0x800FC830 (by use): in world 2 / 6 / 8 */
static void wl_isWorld(GM_CTX, uint32_t w) {
    R(3) = gm_u8(WM_WORLD); R(0) = R(3) - w; R(0) = cntlzw(R(0)); R(3) = R(0) >> 5;
}
/* 0x800FC850 (by use): a player's slot for a mode (r3; r4 the player, r5 <- 1 in mode 6): the
   player itself where the mode marks it (all in mode 6, all but 0 and 3 in mode 0), else the
   mode's own */
static void wl_modeSlot(GM_CTX) {
    GM_FN(0x800FC850u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    static const int modes[] = { 6, 0, 1, 2, 4, 5, 3 };
    R(0) = 0;
    const int k = wl_chain(GM_PASS, R(3), modes, 7);
    R(6) = R(4); gm_set_u32(sp + 8, R(0)); gm_set_u16(sp + 12, 0); gm_set_u8(sp + 14, 0); gm_set_u8(R(5), 0);
    switch (k) {
    case 0:
        R(0) = 1; gm_set_u8(R(5), 1);
        for (uint32_t o = 8; o <= 14; o++) gm_set_u8(sp + o, 1);
        break;
    case 1:
        R(0) = 1; R(6) = 1;
        for (uint32_t o = 9; o <= 14; o++) if (o != 11) gm_set_u8(sp + o, 1);
        break;
    case 2: R(6) = 2; break;
    case 3: R(6) = 4; break;
    case 4: R(6) = 5; break;
    case 5: R(6) = 3; break;
    case 6: R(6) = 6; break;
    }
    R(3) = sp + 8; R(0) = gm_u8(R(3) + R(4));
    if (CMPU(R(0), 1) == 0) R(6) = R(4);
    R(3) = R(6);
}
/* 0x800FC940 (by use): a world's last course (42 past world 8; the index isn't checked below 0) */
static void wl_lastCourse(GM_CTX) {
    if (CMPS(R(3), 8) < 0) {
        R(4) = 0x802F0000u; R(0) = LSL2(R(3)); R(4) = WORLD_LAST_COURSE; R(3) = gm_u32(R(4) + R(0));
        return;
    }
    R(3) = CRS_NONE;
}
/* 0x800FC970 (by use): a world's last course cleared */
static void wl_lastCourseClear(GM_CTX) {
    I2_FN(0x800FC970u);
    NV_R(31, R(3));
    BL(0x800FC988u, hle_fn_800FC940);
    const int none = CMPS(R(3), CRS_NONE) == 0;
    R(4) = R(3);
    if (none) { R(3) = 0; return; }
    R(3) = R(31); BL(0x800FC9A4u, hle_IsCourseOmoteClear__6dWmLibFii);
}
/* 0x800FC9C0 CheckIfSinglePlayer */
static void wl_CheckIfSinglePlayer(GM_CTX) {
    I2_FN(0x800FC9C0u);
    BL(0x800FC9D0u, hle_getEntryNum__9daPyMng_cFv);
    R(0) = R(3) - 1; R(0) = cntlzw(R(0)); R(3) = R(0) >> 5;
}
/* 0x800FCA00 (by use): no random course in world 1 */
static void wl_rndReset1(GM_CTX) {
    R(4) = gm_u32(INFO_P); R(3) = 0; R(0) = CRS_NONE;
    gm_set_u8(R(4) + INFO_RND_CRS, (uint8_t)R(3)); gm_set_u8(R(4) + INFO_RND_PREV, (uint8_t)R(0));
    gm_set_u8(R(4) + INFO_RND_WAIT, (uint8_t)R(3));
}
/* 0x800FCA20 (by use): a world's start not cleared */
static void wl_startNotClear(GM_CTX) {
    I2_FN(0x800FCA20u);
    R(4) = CRS_START_NO; BL(0x800FCA34u, hle_IsCourseClear__6dWmLibFii);
    R(0) = cntlzw(R(3)); R(3) = R(0) >> 5;
}
/* 0x800FCA50 (by use): the random course may appear - 1-2 cleared, this world's start not, one
   player, the tower cleared */
static void wl_rndAllowed(GM_CTX) {
    I2_FN(0x800FCA50u);
    R(3) = 0; R(4) = 2; BL(0x800FCA74u, hle_IsCourseClear__6dWmLibFii);
    NV_R(29, R(3)); R(3) = gm_u8(WM_WORLD); BL(0x800FCA80u, hle_fn_800FCA20);
    NV_R(30, R(3)); BL(0x800FCA88u, hle_CheckIfSinglePlayer);
    NV_R(31, R(3)); BL(0x800FCA90u, hle_fn_800FCAF0);
    const int z29 = CMPS(R(29), 0) == 0;
    R(0) = 0;
    if (!z29 && CMPS(R(30), 0) == 0 && CMPS(R(31), 0) != 0 && CMPS(R(3), 0) != 0) R(0) = 1;
    R(3) = R(0);
}
/* 0x800FCAF0 / 0x800FCB50 (by use): this world's tower cleared / first cleared (worlds 1 and 9:
   1 / 0) */
static void wl_towerClear(GM_CTX, uint32_t fn, int first) {
    I2_FN(fn); /* FNADDR 0x800FCAF0 0x800FCB50 */
    R(4) = 0; R(3) = gm_u8(WM_WORLD); R(0) = R(3) - 1;
    if (CMPU(R(0), 6) <= 0) {
        R(4) = CRS_TOWER_NO;
        if (first) BL(fn + 0x40, hle_IsCourseFirstClear__6dWmLibFii);
        else BL(fn + 0x40, hle_IsCourseClear__6dWmLibFii);
        R(4) = R(3);
    } else if (CMPS(R(3), 0) == 0 || CMPS(R(3), 8) == 0) R(4) = first ? 0 : 1;
    R(3) = R(4);
}
/* 0x800FCBB0 (by use): this world's random course, per frame - 1 when it changed */
static void wl_rndUpdate(GM_CTX) {
    I2_FN(0x800FCBB0u);
    NV_R(29, 0); NV_R(28, gm_u8(WM_WORLD)); NV_R(30, gm_u32(INFO_P));
    BL(0x800FCBDCu, hle_fn_800FCA50);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30) + R(28); R(0) = CRS_NONE;
        gm_set_u8(R(3) + INFO_RND_PREV, (uint8_t)R(0)); gm_set_u8(R(3) + INFO_RND_CRS, (uint8_t)R(0));
    } else {
        NV_R(31, R(30) + R(28)); R(0) = gm_u8(R(31) + INFO_RND_WAIT);
        if (CMPS(R(0), 0) != 0) {
            BL(0x800FCBF8u, hle_fn_800FCDA0);
            if (CMPS(R(3), 0) != 0) { R(3) = gm_u8(R(31) + INFO_RND_WAIT); R(0) = R(3) - 1; gm_set_u8(R(31) + INFO_RND_WAIT, (uint8_t)R(0)); }
            R(0) = gm_u8(R(31) + INFO_RND_WAIT);
            if (CMPS(R(0), 0) == 0) { R(3) = R(28); BL(0x800FCC20u, hle_fn_800FCCA0); NV_R(29, R(3)); }
        } else {
            R(3) = R(28); BL(0x800FCC30u, hle_fn_800FCDC0);
            if (CMPS(R(3), 0) != 0) {
                BL(0x800FCC3Cu, hle_fn_800FCDB0);
                R(0) = 1; gm_set_u8(R(31) + INFO_RND_WAIT, 1); R(0) = CRS_NONE; NV_R(29, 1);
                R(3) = gm_u8(R(31) + INFO_RND_CRS); gm_set_u8(R(31) + INFO_RND_PREV, (uint8_t)R(3));
                gm_set_u8(R(31) + INFO_RND_CRS, (uint8_t)R(0));
            } else { R(3) = R(28); BL(0x800FCC64u, hle_fn_800FCCA0); NV_R(29, R(3)); }
        }
    }
    R(3) = R(29);
}
/* 0x800FCCA0 (by use): pick a world's random course (a cleared one of type 1, not the previous,
   not the one just played) - 1 when picked */
static void wl_rndPick(GM_CTX) {
    I2_FN(0x800FCCA0u);
    R(5) = 0; R(0) = R(3) & 0xFFu; NV_R(28, R(3)); NV_R(30, gm_u32(INFO_P)); R(4) = R(30) + R(0);
    R(0) = gm_u8(R(4) + INFO_RND_CRS);
    if (CMPU(R(0), CRS_NONE) == 0) {
        BL(0x800FCCE0u, hle_fn_800FCE60);
        R(0) = R(28) & 0xFFu; NV_R(29, R(3)); NV_R(31, R(30) + R(0));
        for (;;) {
            R(3) = R(29); BL(0x800FCCF4u, hle_rndInt__8dGameComFUl);
            R(4) = R(3); R(3) = R(28); BL(0x800FCD00u, hle_fn_800FCF30);
            R(0) = gm_u8(R(31) + INFO_RND_PREV);
            int again = CMPS(R(3), R(0)) == 0;
            if (!again) { R(0) = gm_u32(R(30) + INFO_COURSE); again = CMPS(R(3), R(0)) == 0; }
            if (again && CMPS(R(29), 1) > 0) { GM_LOOP(); continue; }
            break;
        }
        R(0) = gm_u32(R(30) + INFO_COURSE);
        if (CMPS(R(3), R(0)) == 0) {
            R(0) = R(28) & 0xFFu; R(4) = 0; R(3) = R(30) + R(0); gm_set_u8(R(3) + INFO_RND_WAIT, 0);
            R(0) = CRS_NONE; gm_set_u8(R(3) + INFO_RND_PREV, (uint8_t)R(0)); gm_set_u8(R(3) + INFO_RND_CRS, (uint8_t)R(0));
        } else {
            R(0) = R(28) & 0xFFu; R(5) = 0; R(4) = R(30) + R(0); gm_set_u8(R(4) + INFO_RND_WAIT, 0);
            R(0) = gm_u8(R(4) + INFO_RND_CRS); gm_set_u8(R(4) + INFO_RND_PREV, (uint8_t)R(0));
            gm_set_u8(R(4) + INFO_RND_CRS, (uint8_t)R(3));
        }
        BL(0x800FCD6Cu, hle_fn_800FCDB0);
        R(5) = 1;
    }
    R(3) = R(5);
}
/* 0x800FCDB0 (by use) */
static void wl_rndSeenClear(GM_CTX) { R(0) = 0; gm_set_u8(RND_SEEN, 0); }
/* 0x800FCDC0 (by use): the random course to change - the flag at + 36 newly set, or the course
   set and + 108 and the flag; the flag remembered */
static void wl_rndChange(GM_CTX) {
    I2_FN(0x800FCDC0u);
    NV_R(30, 0); NV_R(29, R(3)); R(0) = gm_u8(RND_SEEN); NV_R(31, gm_u32(INFO_P));
    int hit = 0;
    if (CMPU(R(0), 1) == 0) { BL(0x800FCDF4u, hle_fn_800FD0A0); if (CMPS(R(3), 0) == 0) { NV_R(30, 1); hit = 1; } }
    if (!hit) {
        R(0) = R(29) & 0xFFu; R(3) = R(31) + R(0); R(0) = gm_u8(R(3) + INFO_RND_CRS);
        if (CMPU(R(0), CRS_NONE) != 0) {
            R(0) = gm_u8(R(31) + INFO_108);
            if (CMPS(R(0), 0) != 0) { BL(0x800FCE28u, hle_fn_800FD0A0); if (CMPS(R(3), 0) == 0) NV_R(30, 1); }
        }
    }
    BL(0x800FCE38u, hle_fn_800FD0A0);
    gm_set_u8(RND_SEEN, (uint8_t)R(3)); R(3) = R(30);
}
/* 0x800FCE60 (by use): a world's courses of type 1 (cleared; world 9: those of fn_800FC470) */
static void wl_rndCount(GM_CTX) {
    I2_FN(0x800FCE60u);
    const int w9 = CMPS(R(3), 8) == 0;
    NV_R(31, 0); NV_R(29, R(3));
    NV_R(30, 0);
    if (w9) {
        for (;;) {
            R(3) = R(30); BL(0x800FCE94u, hle_fn_800FC470);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29); R(4) = R(30); R(5) = CS_TYPE_1; BL(0x800FCEACu, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
                if (CMPS(R(3), 0) != 0) NV_R(31, R(31) + 1);
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 7) <= 0) { GM_LOOP(); continue; }
            break;
        }
    } else {
        for (;;) {
            R(3) = R(29); R(4) = R(30); R(5) = CS_TYPE_1; BL(0x800FCEDCu, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29); R(4) = R(30); BL(0x800FCEF0u, hle_IsCourseClear__6dWmLibFii);
                if (CMPS(R(3), 0) != 0) NV_R(31, R(31) + 1);
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), CRS_NONE) < 0) { GM_LOOP(); continue; }
            break;
        }
    }
    R(3) = R(31);
}
/* 0x800FCF30 (by use): the r4-th of those (42 none) */
static void wl_rndNth(GM_CTX) {
    I2_FN(0x800FCF30u);
    const int w9 = CMPS(R(3), 8) == 0;
    NV_R(31, CRS_NONE); NV_R(30, R(4)); NV_R(28, R(3));
    NV_R(29, 0);
    if (w9) {
        for (;;) {
            R(3) = R(29); BL(0x800FCF6Cu, hle_fn_800FC470);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(28); R(4) = R(29); R(5) = CS_TYPE_1; BL(0x800FCF84u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPS(R(30), 0) == 0) { NV_R(31, R(29)); break; }
                    NV_R(30, R(30) - 1);
                }
            }
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 7) <= 0) { GM_LOOP(); continue; }
            break;
        }
    } else {
        for (;;) {
            R(3) = R(28); R(4) = R(29); R(5) = CS_TYPE_1; BL(0x800FCFC4u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(28); R(4) = R(29); BL(0x800FCFD8u, hle_IsCourseClear__6dWmLibFii);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPS(R(30), 0) == 0) { NV_R(31, R(29)); break; }
                    NV_R(30, R(30) - 1);
                }
            }
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), CRS_NONE) < 0) { GM_LOOP(); continue; }
            break;
        }
    }
    R(3) = R(31);
}
/* 0x800FD030 (by use): a world's random course is r4 (one player only) */
static void wl_rndIs(GM_CTX) {
    I2_FN(0x800FD030u);
    NV_R(31, R(4)); NV_R(30, R(3));
    BL(0x800FD050u, hle_CheckIfSinglePlayer);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return; }
    R(3) = gm_u32(INFO_P); R(0) = R(30) & 0xFFu; R(3) += R(0); R(0) = gm_u8(R(3) + INFO_RND_CRS);
    R(0) = R(0) - R(31); R(0) = cntlzw(R(0)); R(3) = R(0) >> 5;
}
/* 0x800FD0A0 (by use) */
static void wl_rndFlag(GM_CTX) { R(3) = gm_u32(INFO_P); R(3) = gm_u8(R(3) + INFO_RND_FLAG); }
/* 0x800FD0B0 (by use): set the random course asked for (+ 32 / + 33) while the flag is set */
static void wl_rndSet(GM_CTX) {
    I2_FN(0x800FD0B0u);
    NV_R(31, gm_u32(INFO_P)); NV_R(30, gm_u8(R(31) + INFO_RND_SET_WORLD)); NV_R(29, gm_u8(R(31) + INFO_RND_SET_CRS));
    if (CMPU(R(30), 9) > 0) return;
    if (CMPU(R(29), CRS_NONE - 1) > 0) return;
    BL(0x800FD0E8u, hle_fn_800FD0A0);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = R(31) + R(30); R(0) = 0; gm_set_u8(R(3) + INFO_RND_WAIT, 0); gm_set_u8(R(3) + INFO_RND_CRS, (uint8_t)R(29));
}
/* 0x800FD120 (by use): *r5 = r3, *r6 = r4, 1 */
static void wl_put2(GM_CTX) { gm_set_u8(R(5), (uint8_t)R(3)); R(3) = 1; gm_set_u8(R(6), (uint8_t)R(4)); }
/* 0x800FD130 (by use): a point's number (its name's fourth letter - 44, signed) */
static void wl_pointNo(GM_CTX) {
    I2_FN(0x800FD130u);
    R(4) = 0x10000u; R(0) = WM_POINTS_SIZE; R(4) = R(3); R(5) = gm_u32(WM_MAP_P); R(3) = gm_u32(R(5) + WM_MAP_CSV);
    R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0)); R(3) = R(5) + R(0); R(3) += WM_POINTS;
    BL(0x800FD160u, hle_fn_800F56B0);
    R(0) = gm_u8(R(3) + 3); R(3) = EXTSB(R(0)); R(3) -= 44;
}
/* 0x800FD180 (by use): a world's map actor (the profile of its map: 646-653, -1 past world 9) */
static void wl_worldMapProfile(GM_CTX) {
    static const uint16_t prof[9] = { 646, 647, 650, 648, 649, 651, 652, 653, 653 };
    if (CMPU(R(3), 8) > 0) { R(3) = 0xFFFFFFFFu; return; }
    const uint32_t w = R(3);
    R(4) = 0x80320000u; R(0) = LSL2(R(3)); R(4) = SND_MAP_IDS_JUMP; R(4) = gm_u32(R(4) + R(0)); ctx->ctr = R(4);
    R(3) = prof[w];
}
/* 0x800FD1F0 (by use): the save file's continue point - none after 8-castle's first clear, the
   castle's in world 8 (F101 / W8A0), else the map player's point */
static void wl_saveContinue(GM_CTX) {
    I2_FN(0x800FD1F0u);
    R(4) = SAVE_GAME_ANY; R(3) = gm_u32(SAVE_MNG_P); BL(0x800FD214u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(29, gm_u32(INFO_P)); NV_R(31, R(3)); NV_R(30, gm_u32(WM_MAP_P));
    R(3) = WORLD_8; R(5) = gm_u32(R(29) + INFO_WORLD); R(4) = CRS_CASTLE_NO;
    BL(0x800FD230u, hle_IsCourseFirstOmoteClear__6dWmLibFiii);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0; gm_set_u8(R(31) + SG_WORLD, 0); gm_set_u8(R(31) + SG_SCENE, 0); gm_set_u8(R(31) + SG_POINT, 0);
        return;
    }
    int castle = 0;
    if (CMPS(R(30), 0) != 0) {
        R(0) = gm_u8(WM_WORLD);
        if (CMPU(R(0), WORLD_8) == 0) {
            NV_R(29, gm_u32(R(29) + INFO_WORLD)); R(3) = R(30); R(4) = PT_NAME_A;
            BL(0x800FD270u, hle_fn_801002C0);
            castle = CMPS(R(3), R(29)) == 0;
        }
    }
    if (castle) {
        R(0) = WORLD_8; gm_set_u8(R(31) + SG_WORLD, (uint8_t)R(0)); R(3) = R(30); R(4) = PT_NAME_B;
        R(0) = gm_u8(WM_SCENE); gm_set_u8(R(31) + SG_SCENE, (uint8_t)R(0));
        BL(0x800FD294u, hle_fn_801002C0);
        gm_set_u8(R(31) + SG_POINT, (uint8_t)R(3));
    } else {
        R(0) = gm_u8(WM_WORLD); gm_set_u8(R(31) + SG_WORLD, (uint8_t)R(0));
        R(0) = gm_u8(WM_SCENE); gm_set_u8(R(31) + SG_SCENE, (uint8_t)R(0));
        R(3) = gm_u32(WM_PLAYER_P); R(0) = gm_u32(R(3) + WM_PLY_POINT); gm_set_u8(R(31) + SG_POINT, (uint8_t)R(0));
    }
}
/* 0x800FD2E0 (by use): the save file's flag 0x20 */
static void wl_saveFlag20(GM_CTX) {
    I2_FN(0x800FD2E0u);
    R(4) = SAVE_GAME_ANY; R(3) = gm_u32(SAVE_MNG_P); BL(0x800FD2F8u, hle_getSaveGame__10dSaveMng_cFSc);
    R(0) = gm_u8(R(3) + SG_FLAGS); R(3) = i2_rotl(R(0), 27) & 1u;
}
/* 0x800FD310 (by use): an airship course cleared with the airship on the map but not here */
static void wl_airshipGone(GM_CTX) {
    I2_FN(0x800FD310u);
    NV_R(31, R(4));
    BL(0x800FD32Cu, hle_IsCourseOmoteClear__6dWmLibFii);
    NV_R(30, R(3)); R(3) = R(31); NV_R(31, 0);
    BL(0x800FD33Cu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    if (CMPS(R(3), 3) != 0) { R(3) = R(31); return; }
    BL(0x800FD348u, hle_fn_800FC0A0);
    if (CMPS(R(3), 0) != 0 && CMPS(R(30), 0) != 0) {
        BL(0x800FD35Cu, hle_fn_800FBFB0);
        if (CMPS(R(3), 0) != 0) NV_R(31, 1);
    }
    R(3) = R(31);
}
/* 0x800FD390 (by use): flag r3's + 8 is 0 */
static void wl_flagZero(GM_CTX) {
    R(4) = gm_u32(WM_FLAGS_P); R(0) = LSL2(R(3)); R(3) = R(4) + R(0); R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8); R(0) = cntlzw(R(0)); R(3) = R(0) >> 5;
}
/* 0x800FD3B0 (by use): a course fully cleared by its types - with both exits (16 and 32):
   normal + secret, Super Guide + secret, or normal + secret by the Super Guide; one exit: that one */
static void wl_courseDone(GM_CTX) {
    I2_FN(0x800FD3B0u);
#define WL_CALL(ra, f) (R(3) = R(30), R(4) = R(31), BL((ra), f), CMPS(R(3), 0) != 0)
    R(5) = CS_TYPE_16; NV_R(31, R(4)); NV_R(30, R(3));
    BL(0x800FD3D4u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
    int both = 0;
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30); R(4) = R(31); R(5) = CS_TYPE_32;
        BL(0x800FD3ECu, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
        both = CMPS(R(3), 0) != 0;
    }
    if (both) {
        if (WL_CALL(0x800FD400u, hle_IsCourseOmoteClearSimple__6dWmLibFii) && WL_CALL(0x800FD414u, hle_IsCourseUraClearSimple__6dWmLibFii)) { R(3) = 1; return; }
        if (WL_CALL(0x800FD428u, hle_IsCourseOtasukeClearSimple__6dWmLibFii) && WL_CALL(0x800FD43Cu, hle_IsCourseUraClearSimple__6dWmLibFii)) { R(3) = 1; return; }
        if (WL_CALL(0x800FD450u, hle_IsCourseOmoteClearSimple__6dWmLibFii) && WL_CALL(0x800FD464u, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii)) { R(3) = 1; return; }
        R(3) = 0; return;
    }
    R(3) = R(30); R(4) = R(31); R(5) = CS_TYPE_16;
    BL(0x800FD484u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
    if (CMPS(R(3), 0) != 0) { R(3) = WL_CALL(0x800FD498u, hle_IsCourseOmoteClearSimple__6dWmLibFii) ? 1 : 0; return; }
    R(3) = R(30); R(4) = R(31); R(5) = CS_TYPE_32;
    BL(0x800FD4B8u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
    if (CMPS(R(3), 0) == 0) { R(3) = 1; return; }
    R(3) = WL_CALL(0x800FD4CCu, hle_IsCourseUraClearSimple__6dWmLibFii) ? 1 : 0;
#undef WL_CALL
}
/* 0x800FD500: the unit's static object (as every world-map unit's) */
static void wl_sinit(GM_CTX) {
    I2_FN(0x800FD500u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80320000u; LF(2, F_2160); R(6) = WM_STATIC2; LF(1, F_M30); R(4) = 0x80100000u; LF(0, F_M478);
    R(5) = 0x80370000u; R(0) = gm_u32(OBJ_INIT_12); R(4) = 0x800FD570u; gm_set_u32(R(6) + 12, R(0));
    R(5) = WM_STATIC2_REC; R(3) = 0;
    STF(sp + 8, 2); STF(sp + 12, 1); STF(sp + 16, 0); STF(R(6) + 24, 2); STF(R(6) + 28, 1); STF(R(6) + 32, 0);
    BL(0x800FD558u, __register_global_object_802DC780);
    R(0) = gm_u32(OBJ_INIT_G); gm_set_u32(WM_STATIC2_P, R(0));
}

#define A(i) GM_ARG(i)
static void wl_selftest(GM_CTX);
GM_HLE_VOID(GetStartPointNameFromRouteName__6dWmLibFPCcPc, A(1), 5) { wl_routePoint(GM_PASS, 0x800F9270u, 1); }
GM_HLE_VOID(GetEndPointNameFromRouteName__6dWmLibFPCcPc, A(1), 5)   { wl_routePoint(GM_PASS, 0x800F92C0u, 5); }
GM_HLE_VOID(fn_800F9310, A(0), 10)      { wl_routeName(GM_PASS); }
GM_HLE_INT (fn_800F9370, A(2), 5)       { wl_pointName(GM_PASS); }
GM_HLE_INT (GetCourseNoFromPointName__6dWmLibFPCc, 0, 0) { wl_GetCourseNoFromPointName(GM_PASS); }
GM_HLE_VOID(fn_800F9620, A(1), 4)       { wl_kinokoPointName(GM_PASS); }
GM_HLE_INT (fn_800F9730, 0, 0)          { wl_kinokoCourseNo(GM_PASS); }
GM_HLE_INT (GetCourseTypeFromCourseNo__6dWmLibFi, 0, 0) { wl_GetCourseTypeFromCourseNo(GM_PASS); }
GM_HLE_INT (fn_800F9930, 0, 0)          { wl_isCourse(GM_PASS); }
GM_HLE_INT (fn_800F9970, 0, 0)          { wl_pointKind(GM_PASS); }
GM_HLE_INT (fn_800F99F0, 0, 0)          { wl_findActor(GM_PASS, 0x800F99F0u, 0); }
GM_HLE_INT (fn_800F9A60, 0, 0)          { wl_pointActor(GM_PASS); }
GM_HLE_INT (fn_800F9BA0, 0, 0)          { wl_courseActor(GM_PASS); }
GM_HLE_INT (fn_800F9BE0, 0, 0)          { wl_findActor(GM_PASS, 0x800F9BE0u, 1); }
GM_HLE_INT (fn_800F9C50, 0, 0)          { wl_findActorBy(GM_PASS); }
GM_HLE_INT (fn_800F9CD0, A(0), 8)       { wl_screenPos(GM_PASS); }
GM_HLE_VOID(fn_800F9D30, A(0), 8)       { wl_screenCentre(GM_PASS); }
GM_HLE_VOID(fn_800F9DB0, A(0), 8)       { wl_screenToRect(GM_PASS); }
GM_HLE_VOID(fn_800F9EA0, A(0), 8)       { wl_projToRect(GM_PASS); }
GM_HLE_VOID(fn_800F9F10, A(0), 8, A(1), 8) { wl_screenQuarters(GM_PASS); }
GM_HLE_VOID(fn_800F9FC0, A(0), 8, A(1), 8) { wl_screenSplit(GM_PASS); }
GM_HLE_INT (fn_800FA070, 0, 0)          { wl_inMiddle(GM_PASS, 0x800FA070u, 0); }
GM_HLE_INT (fn_800FA0E0, 0, 0)          { wl_inMiddle(GM_PASS, 0x800FA0E0u, 4); }
GM_HLE_INT (fn_800FA150, 0, 0)          { wl_nearCentre(GM_PASS, 0x800FA150u, 0); }
GM_HLE_INT (fn_800FA1D0, 0, 0)          { wl_nearCentre(GM_PASS, 0x800FA1D0u, 4); }
GM_HLE_VOID(fn_800FA250, 0, 0)          { wl_treeFlag(GM_PASS); }
GM_HLE_INT (GetOpenStatus__6dWmLibFii, 0, 0) { wl_GetOpenStatus(GM_PASS); }
GM_HLE_INT (fn_800FA350, 0, 0)          { wl_openStatus(GM_PASS); }
GM_HLE_INT (fn_800FA5E0, 0, 0)          { wl_statusMerge(GM_PASS); }
GM_HLE_INT (fn_800FA630, 0, 0)          { wl_routeCount(GM_PASS); }
GM_HLE_INT (fn_800FA6C0, 0, 0)          { wl_routeFind(GM_PASS); }
GM_HLE_INT (fn_800FA7E0, 0, 0)          { wl_routeDir(GM_PASS); }
GM_HLE_INT (GetClearStatus__6dWmLibFii, 0, 0) { wl_selftest(GM_PASS); wl_GetClearStatus(GM_PASS); }
GM_HLE_INT (GetCurrentPlayResultStatus__6dWmLibFiii, 0, 0) { wl_GetCurrentPlayResultStatus(GM_PASS); }
GM_HLE_INT (GetCurrentPlayResultStatus__6dWmLibFv, 0, 0)   { wl_GetCurrentPlayResultStatusV(GM_PASS); }
GM_HLE_INT (IsCourseOpened__6dWmLibFii, 0, 0) { wl_IsCourseOpened(GM_PASS); }
GM_HLE_INT (fn_800FAD40, 0, 0)          { wl_isOpen(GM_PASS, 2); }
GM_HLE_INT (IsCourseOmoteClear__6dWmLibFii, 0, 0)   { wl_IsCourseOmoteClear(GM_PASS); }
GM_HLE_INT (IsCourseUraClear__6dWmLibFii, 0, 0)     { wl_IsCourseUraClear(GM_PASS); }
GM_HLE_INT (IsCourseOtasukeClear__6dWmLibFii, 0, 0) { wl_IsCourseOtasukeClear(GM_PASS); }
GM_HLE_INT (IsCourseClear__6dWmLibFii, 0, 0)        { wl_IsCourseClear(GM_PASS); }
GM_HLE_INT (IsCourseFirstOmoteClear__6dWmLibFiii, 0, 0) { wl_IsCourseFirstOmoteClear(GM_PASS); }
GM_HLE_INT (IsCourseFirstUraClear__6dWmLibFiii, 0, 0)   { wl_IsCourseFirstUraClear(GM_PASS); }
GM_HLE_INT (IsCourseFirstClear__6dWmLibFii, 0, 0)       { wl_IsCourseFirstClear(GM_PASS); }
GM_HLE_INT (IsCourseOtasukeClearSimple__6dWmLibFii, 0, 0)    { wl_clearSimple(GM_PASS, 0x800FB150u, 0x80); }
GM_HLE_INT (IsCourseUraOtasukeClearSimple__6dWmLibFii, 0, 0) { wl_clearSimple(GM_PASS, 0x800FB1A0u, 0x100); }
GM_HLE_INT (IsCourseOmoteClearSimple__6dWmLibFii, 0, 0)      { wl_clearSimple(GM_PASS, 0x800FB1F0u, 0x10); }
GM_HLE_INT (IsCourseUraClearSimple__6dWmLibFii, 0, 0)        { wl_clearSimple(GM_PASS, 0x800FB240u, 0x20); }
GM_HLE_INT (IsCourseFailed__6dWmLibFiii, 0, 0) { wl_IsCourseFailed(GM_PASS); }
GM_HLE_INT (fn_800FB2D0, 0, 0)          { wl_worldFlag(GM_PASS); }
GM_HLE_INT (fn_800FB320, 0, 0)          { R(4) = gm_u32(CRS_AIRSHIP); hle_IsCourseClear__6dWmLibFii(ctx, base); }
GM_HLE_INT (fn_800FB330, 0, 0)          { R(3) = gm_u32(INFO_P); R(3) = gm_u32(R(3) + INFO_SINGLE_OFF); }
GM_HLE_VOID(fn_800FB340, 0, 0)          { R(3) = gm_u32(INFO_P); R(0) = 0; gm_set_u32(R(3) + INFO_SINGLE_OFF, 0); }
GM_HLE_INT (getStartPointKinokoHouseKindNum__6dWmLibFv, 0, 0) { wl_getStartPointKinokoHouseKindNum(GM_PASS); }
GM_HLE_VOID(fn_800FB380, 0, 0)          { wl_setStartPointKinokoHouseKind(GM_PASS); }
GM_HLE_INT (isStartPointKinokoHouseStar__6dWmLibFv, 0, 0) { wl_kinokoKind(GM_PASS, 0x800FB3C0u, 1, 4); }
GM_HLE_INT (fn_800FB410, 0, 0)          { wl_kinokoKind(GM_PASS, 0x800FB410u, 3, 6); }
GM_HLE_INT (isStartPointKinokoHouseRed__6dWmLibFv, 0, 0) { wl_kinokoKind(GM_PASS, 0x800FB460u, 2, 5); }
GM_HLE_INT (fn_800FB4B0, A(2), 14)      { wl_nextRoute(GM_PASS); }
GM_HLE_VOID(fn_800FB670, A(1), 10)      { wl_routeTail(GM_PASS); }
GM_HLE_INT (fn_800FB6C0, A(2), 10)      { wl_routeSameEnd(GM_PASS); }
GM_HLE_VOID(fn_800FB7F0, A(2), 14)      { wl_routeSameStart(GM_PASS); }
GM_HLE_INT (fn_800FB900, 0, 0)          { wl_findRoute(GM_PASS); }
GM_HLE_INT (fn_800FB990, 0, 0)          { wl_walkersState12(GM_PASS); }
GM_HLE_VOID(fn_800FB9E0, 0, 0)          { wl_setClear(GM_PASS); }
GM_HLE_VOID(fn_800FBD30, 0, 0)          { wl_courseOut(GM_PASS); }
GM_HLE_VOID(fn_800FBDA0, 0, 0)          { wl_resetKinokoAll(GM_PASS); }
GM_HLE_INT (fn_800FBDE0, 0, 0)          { wl_anyKinokoClear(GM_PASS); }
GM_HLE_VOID(fn_800FBE60, 0, 0)          { wl_resetKinoko(GM_PASS); }
GM_HLE_VOID(fn_800FBED0, 0, 0)          { wl_unsetCondition(GM_PASS); }
GM_HLE_INT (fn_800FBF30, 0, 0)          { wl_lastWorldFlag(GM_PASS); }
GM_HLE_INT (fn_800FBFB0, 0, 0)          { wl_shipHere(GM_PASS); }
GM_HLE_INT (isKoopaShipAnchor__6dWmLibFv, 0, 0) { wl_isKoopaShipAnchor(GM_PASS); }
GM_HLE_INT (fn_800FC040, 0, 0)          { wl_mapDir(GM_PASS); }
GM_HLE_INT (fn_800FC0A0, 0, 0)          { wl_mapHasAirship(GM_PASS); }
GM_HLE_INT (getEnemyRevivalCount__6dWmLibFii, 0, 0) { wl_getEnemyRevivalCount(GM_PASS); }
GM_HLE_VOID(fn_800FC190, 0, 0)          { wl_setEnemyRevivalCount(GM_PASS); }
GM_HLE_INT (getPointDir__6dWmLibFRC7mVec3_cRC7mVec3_c, 0, 0) { wl_getPointDir(GM_PASS); }
GM_HLE_VOID(fn_800FC2D0, A(0), 12)      { wl_dirVector(GM_PASS); }
GM_HLE_INT (fn_800FC370, 0, 0)          { wl_isWorld9(GM_PASS); }
GM_HLE_INT (fn_800FC390, 0, 0)          { wl_starCoinsMax(GM_PASS); }
GM_HLE_INT (fn_800FC400, 0, 0)          { wl_starCoinsAll(GM_PASS); }
GM_HLE_INT (fn_800FC470, 0, 0)          { hle_fn_800FC400(ctx, base); }
GM_HLE_VOID(fn_800FC480, A(0), 12)      { wl_moveDir(GM_PASS); }
GM_HLE_VOID(fn_800FC4F0, A(0), 12)      { wl_modelNodePosByName(GM_PASS); }
GM_HLE_VOID(getModelNodePos__6dWmLibFPCQ23m3d6bmdl_ci, A(0), 12) { wl_getModelNodePos(GM_PASS); }
GM_HLE_VOID(fn_800FC5C0, A(0), 24)      { wl_viewBox(GM_PASS); }
GM_HLE_INT (fn_800FC7F0, 0, 0)          { wl_isWorld(GM_PASS, 1); }
GM_HLE_INT (fn_800FC810, 0, 0)          { wl_isWorld(GM_PASS, 5); }
GM_HLE_INT (fn_800FC830, 0, 0)          { wl_isWorld(GM_PASS, 7); }
GM_HLE_INT (fn_800FC850, A(2), 1)       { wl_modeSlot(GM_PASS); }
GM_HLE_INT (fn_800FC940, 0, 0)          { wl_lastCourse(GM_PASS); }
GM_HLE_INT (fn_800FC970, 0, 0)          { wl_lastCourseClear(GM_PASS); }
GM_HLE_INT (CheckIfSinglePlayer, 0, 0)  { wl_CheckIfSinglePlayer(GM_PASS); }
GM_HLE_INT (fn_800FC9F0, 0, 0)          { R(3) = 0; R(4) = 2; hle_IsCourseFirstClear__6dWmLibFii(ctx, base); }
GM_HLE_VOID(fn_800FCA00, 0, 0)          { wl_rndReset1(GM_PASS); }
GM_HLE_INT (fn_800FCA20, 0, 0)          { wl_startNotClear(GM_PASS); }
GM_HLE_INT (fn_800FCA50, 0, 0)          { wl_rndAllowed(GM_PASS); }
GM_HLE_INT (fn_800FCAE0, 0, 0)          { R(3) = 0; R(4) = 2; hle_IsCourseFirstClear__6dWmLibFii(ctx, base); }
GM_HLE_INT (fn_800FCAF0, 0, 0)          { wl_towerClear(GM_PASS, 0x800FCAF0u, 0); }
GM_HLE_INT (fn_800FCB50, 0, 0)          { wl_towerClear(GM_PASS, 0x800FCB50u, 1); }
GM_HLE_INT (fn_800FCBB0, 0, 0)          { wl_rndUpdate(GM_PASS); }
GM_HLE_INT (fn_800FCCA0, 0, 0)          { wl_rndPick(GM_PASS); }
GM_HLE_INT (fn_800FCDA0, 0, 0)          { hle_fn_800F7400(ctx, base); }
GM_HLE_VOID(fn_800FCDB0, 0, 0)          { wl_rndSeenClear(GM_PASS); }
GM_HLE_INT (fn_800FCDC0, 0, 0)          { wl_rndChange(GM_PASS); }
GM_HLE_INT (fn_800FCE60, 0, 0)          { wl_rndCount(GM_PASS); }
GM_HLE_INT (fn_800FCF30, 0, 0)          { wl_rndNth(GM_PASS); }
GM_HLE_INT (fn_800FD030, 0, 0)          { wl_rndIs(GM_PASS); }
GM_HLE_INT (fn_800FD0A0, 0, 0)          { wl_rndFlag(GM_PASS); }
GM_HLE_VOID(fn_800FD0B0, 0, 0)          { wl_rndSet(GM_PASS); }
GM_HLE_INT (fn_800FD120, A(2), 1, A(3), 1) { wl_put2(GM_PASS); }
GM_HLE_INT (fn_800FD130, 0, 0)          { wl_pointNo(GM_PASS); }
GM_HLE_INT (fn_800FD180, 0, 0)          { wl_worldMapProfile(GM_PASS); }
GM_HLE_VOID(fn_800FD1F0, 0, 0)          { wl_saveContinue(GM_PASS); }
GM_HLE_INT (fn_800FD2E0, 0, 0)          { wl_saveFlag20(GM_PASS); }
GM_HLE_INT (fn_800FD310, 0, 0)          { wl_airshipGone(GM_PASS); }
GM_HLE_INT (fn_800FD390, 0, 0)          { wl_flagZero(GM_PASS); }
GM_HLE_INT (fn_800FD3B0, 0, 0)          { wl_courseDone(GM_PASS); }
GM_HLE_VOID(fn_800FD500, 0, 0)          { wl_sinit(GM_PASS); }
GM_HLE_VOID(fn_800FD570, 0, 0)          {
    R(3) = 0x80320000u; R(4) = 0x80010000u; R(3) = WM_STATIC2; R(5) = 36; R(4) = WM_STATIC2_DT; R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* ================================================================== self-test (RT_GM_SELFTEST=wmlib)
   On the world map (its first GetClearStatus): the queries over random worlds / courses / point
   and route names / vectors / directions, on the real save file (read only), the world number
   random (put back). */
#define WL_SCRATCH 0x80380000u
#define WL_S       (WL_SCRATCH)         /* a point / route name */
#define WL_O       (WL_SCRATCH + 64)    /* an output buffer */
#define WL_V       (WL_SCRATCH + 128)   /* two vectors */
#define WL_U       (WL_SCRATCH + 144)
static const gm_test_t wl_tests[] = {
    GM_TEST(GetCourseTypeFromCourseNo__6dWmLibFi, 0, "!C"), GM_TEST(fn_800F9930, 0, "!C"), GM_TEST(fn_800F9970, 0, "!S"),
    GM_TEST(GetCourseNoFromPointName__6dWmLibFPCc, 0, "!S"), GM_TEST(GetStartPointNameFromRouteName__6dWmLibFPCcPc, 0, "!SO"),
    GM_TEST(GetEndPointNameFromRouteName__6dWmLibFPCcPc, 0, "!SO"), GM_TEST(fn_800F9310, 0, "!OSS"), GM_TEST(fn_800F9370, 0, "!wCO"),
    GM_TEST(GetClearStatus__6dWmLibFii, 0, "!wC"), GM_TEST(IsCourseOmoteClear__6dWmLibFii, 0, "!wC"),
    GM_TEST(IsCourseUraClear__6dWmLibFii, 0, "!wC"), GM_TEST(IsCourseOtasukeClear__6dWmLibFii, 0, "!wC"),
    GM_TEST(IsCourseClear__6dWmLibFii, 0, "!wC"), GM_TEST(IsCourseOtasukeClearSimple__6dWmLibFii, 0, "!wC"),
    GM_TEST(IsCourseUraOtasukeClearSimple__6dWmLibFii, 0, "!wC"), GM_TEST(IsCourseOmoteClearSimple__6dWmLibFii, 0, "!wC"),
    GM_TEST(IsCourseUraClearSimple__6dWmLibFii, 0, "!wC"), GM_TEST(IsCourseFirstClear__6dWmLibFii, 0, "!wC"),
    GM_TEST(IsCourseFirstOmoteClear__6dWmLibFiii, 0, "!wCR"), GM_TEST(IsCourseFirstUraClear__6dWmLibFiii, 0, "!wCR"),
    GM_TEST(GetCurrentPlayResultStatus__6dWmLibFiii, 0, "!wCw"), GM_TEST(GetCurrentPlayResultStatus__6dWmLibFv, 0, "!"),
    GM_TEST(IsCourseFailed__6dWmLibFiii, 0, "!wCw"), GM_TEST(GetOpenStatus__6dWmLibFii, 0, "!wC"),
    GM_TEST(IsCourseOpened__6dWmLibFii, 0, "!wC"), GM_TEST(fn_800FA5E0, 0, "!TT"), GM_TEST(fn_800FAD40, 0, "!T"),
    GM_TEST(fn_800FB2D0, 0, "!w"), GM_TEST(fn_800FB320, 0, "!w"), GM_TEST(getStartPointKinokoHouseKindNum__6dWmLibFv, 0, "!"),
    GM_TEST(isStartPointKinokoHouseStar__6dWmLibFv, 0, "!"), GM_TEST(fn_800FB410, 0, "!"), GM_TEST(isStartPointKinokoHouseRed__6dWmLibFv, 0, "!"),
    GM_TEST(fn_800FBDE0, 0, "!"), GM_TEST(fn_800FBF30, 0, "!"), GM_TEST(fn_800FBFB0, 0, "!"), GM_TEST(isKoopaShipAnchor__6dWmLibFv, 0, "!"),
    GM_TEST(fn_800FC040, 0, "!"), GM_TEST(fn_800FC0A0, 0, "!"), GM_TEST(getEnemyRevivalCount__6dWmLibFii, 0, "!wE"),
    GM_TEST(getPointDir__6dWmLibFRC7mVec3_cRC7mVec3_c, 0, "!VU"), GM_TEST(fn_800FC2D0, 0, "!OD"), GM_TEST(fn_800FC370, 0, "!"),
    GM_TEST(fn_800FC390, 0, "!w"), GM_TEST(fn_800FC400, 0, "!w"), GM_TEST(fn_800FC480, 0, "!OVD"), GM_TEST(fn_800FB990, 0, "!"),
    GM_TEST(fn_800FA7E0, 0, "!S"), GM_TEST(fn_800FB670, 0, "!SO"),
    GM_TEST(fn_800FC5C0, 0, "!O"), GM_TEST(fn_800FC7F0, 0, "!"), GM_TEST(fn_800FC810, 0, "!"), GM_TEST(fn_800FC830, 0, "!"),
    GM_TEST(fn_800FC850, 0, "!MYO"), GM_TEST(fn_800FC940, 0, "!w"), GM_TEST(fn_800FC970, 0, "!w"),
    GM_TEST(CheckIfSinglePlayer, 0, "!"), GM_TEST(fn_800FC9F0, 0, "!"), GM_TEST(fn_800FCAE0, 0, "!"),
    GM_TEST(fn_800FCA20, 0, "!w"), GM_TEST(fn_800FCA50, 0, "!"), GM_TEST(fn_800FCAF0, 0, "!"), GM_TEST(fn_800FCB50, 0, "!"),
    GM_TEST(fn_800FCE60, 0, "!w"), GM_TEST(fn_800FCF30, 0, "!wk"), GM_TEST(fn_800FD030, 0, "!ws"), GM_TEST(fn_800FD0A0, 0, "!"),
    GM_TEST(fn_800FD120, 0, "!bbOU"), GM_TEST(fn_800FD130, 0, "!k"), GM_TEST(fn_800FD180, 0, "!w"), GM_TEST(fn_800FD2E0, 0, "!"),
    GM_TEST(fn_800FD310, 0, "!ws"), GM_TEST(fn_800FD3B0, 0, "!ws"),
};
static void wl_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < 256; a += 4) gm_set_u32(WL_SCRATCH + a, gm_rand());
    static const char first[] = "WWWWFKRm", third[] = "0123456789TCKWASXGE ";
    gm_set_u8(WL_S, (uint8_t)first[gm_rand() % 8]); gm_set_u8(WL_S + 1, (uint8_t)('1' + gm_rand() % 9));
    gm_set_u8(WL_S + 2, (uint8_t)third[gm_rand() % 20]); gm_set_u8(WL_S + 3, (uint8_t)('0' + gm_rand() % 10));
    gm_set_u8(WL_S + 4, gm_rand() % 2 ? 0 : (uint8_t)('A' + gm_rand() % 26));
    for (uint32_t i = 5; i < 12; i++) gm_set_u8(WL_S + i, (uint8_t)('0' + gm_rand() % 40));
    gm_set_u8(WL_S + 12, 0);
    for (uint32_t i = 0; i < 6; i++) {               /* (small vectors, often 0 apart) */
        const float f = (float)((int)(gm_rand() % 41) - 20);
        uint32_t u; memcpy(&u, &f, 4); gm_set_u32(WL_V + 4 * i, gm_rand() % 3 ? u : 0);
    }
    gm_set_u8(WM_WORLD, (uint8_t)(gm_rand() % 10));
}
static uint32_t wl_arg(char k) {
    if (k == 'C') return (uint32_t)((int32_t)(gm_rand() % 48) - 3);    /* a course (also < 0, past 41) */
    if (k == 'S') return WL_S;
    if (k == 'O') return WL_O;
    if (k == 'V') return WL_V;
    if (k == 'U') return WL_U;
    if (k == 'D') return gm_rand() % 8;
    if (k == 'T') return (uint32_t)((int32_t)(gm_rand() % 7) - 1);
    if (k == 'E') return gm_rand() % 5;
    if (k == 'R') return (uint32_t)((int32_t)(gm_rand() % 12) - 1);
    if (k == 'M') return (uint32_t)((int32_t)(gm_rand() % 9) - 1);    /* a mode (fn_800FC850) */
    if (k == 'Y') return gm_rand() % 7;
    return 0xDEADBEEFu;
}
static void wl_selftest(GM_CTX) {
    if (gm_u32(WM_MAP_P) == 0 || !gm_selftest_wanted("wmlib")) return;
    const gptr r[] = { WL_SCRATCH, 256, WM_WORLD, 1 };
    const gm_selftest_t t = { "wmlib", wl_tests, (int)(sizeof wl_tests / sizeof *wl_tests), 200, r, 2, wl_randomize, wl_arg };
    gm_selftest(GM_PASS, &t);
}
