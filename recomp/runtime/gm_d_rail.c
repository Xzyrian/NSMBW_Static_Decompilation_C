/* gm_d_rail.c - dRail_c, an actor moving along a course rail (platforms, lifts, enemies on
 * paths): finding the rail. Track B (gm.h, docs/DECOMP.md), instance 1. The rest of the class (set,
 * calcNextPoint, calcTargetPos, calcSpeed, execute, checkArrive; 0x800D90C0-0x800D9714) is in
 * gm_d_bg_collision.c.
 *
 * Decompiled against NSMBW-Decomp (source/dol/bases/d_rail.cpp) and checked against the recompiled
 * USA rev 2 code. Register-exact (RT_GM_VERIFY_REGS=1): the counted rail search leaves CTR as bdnz
 * does.
 *
 * A rail (8 bytes): +0 ID, +2 first node, +4 node count, +6 flags. */
#include "gm.h"
#include "gm_nv.h"

#define SDA_STAGE  21688                 /* (r13 - 21688: dScStage_c::m_instance, +4622 the course file) */
#define SDA_CD     22504                 /* (r13 - 22504: dCd_c::m_instance, 944 bytes per course file) */

static inline int cmps(ppc_context *ctx, int32_t a, int32_t b) { cr_cmp_s(ctx, 0, a, b); return (a > b) - (a < b); }
static inline int cmpu(ppc_context *ctx, uint32_t a, uint32_t b) { cr_cmp_u(ctx, 0, a, b); return (a > b) - (a < b); }

/* the current course file (dCd_c::getFileP: null when it has no areas) into r4 */
static gptr cur_file(GM_CTX) {
    ctx->r[4] = gm_u32(ctx->r[13] - SDA_STAGE);
    ctx->r[5] = gm_u32(ctx->r[13] - SDA_CD);
    ctx->r[0] = gm_u8(ctx->r[4] + 4622) * 944u;
    ctx->r[4] = ctx->r[5] + ctx->r[0];
    ctx->r[0] = gm_u32(ctx->r[4] + 44);
    if (cmps(ctx, (int32_t)ctx->r[0], 0) == 0) ctx->r[4] = 0;
    return ctx->r[4];
}

/* getRailInfoP(id): the rail with that ID in the current course file */
static gptr rail_find(GM_CTX, uint32_t id) {
    gptr file = cur_file(GM_PASS);
    ctx->r[0] = gm_u32(file + 168);
    gptr p = ctx->r[4] = gm_ptr(file + 56);
    ctx->ctr = ctx->r[0];
    if (!(cmpu(ctx, ctx->r[0], 0) > 0)) return 0;
    for (;;) {
        ctx->r[0] = gm_u8(p);
        if (cmpu(ctx, ctx->r[0], id) == 0) return p;
        p = ctx->r[4] = p + 8;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    return 0;
}

/* ================================================================== hle entry points
   getRailInfoP only (register-exact verify: 0 differences); the rest of dRail_c (set, calcNextPoint,
   calcTargetPos, calcSpeed, execute, checkArrive) is in gm_d_bg_collision.c. */
#define A(i) GM_ARG(i)
GM_HLE_INT(GetRail, 0, 0) { GM_RET(rail_find(GM_PASS, A(0))); }                                     /* dRail_c::getRailInfoP */
