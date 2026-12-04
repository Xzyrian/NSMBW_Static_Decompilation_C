/* gm_wm_actors.h - the helpers of the world map's last DOL units (gm_wm_obj_actor.c, gm_wm_path.c,
 * gm_wm_model.c, gm_wm_map.c, gm_wm_player.c; HANDOFF_wm-dol-actors.md): the float registers as the
 * recompiled code writes them, and the compare chains the compiler emits for switches and float
 * ranges, register-exact (CR0 as the PowerPC code leaves it). */
#pragma once
#include "gm_wm_unit.h"

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))
#define STFS(a, n)  stfs(base, (a), F(n))
#define FU(n)       ctx->f[n].u
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))

/* cmpwi against each value in turn, as the compiler's chain of compares does (CR0 the last one);
   the index of the first equal one, or -1 */
static inline int wm_chain(GM_CTX, uint32_t v, const int *c, int n) {
    for (int i = 0; i < n; i++) if (CMPS(v, c[i]) == 0) return i;
    return -1;
}
/* fcmpu cr0, fa, fb; cror eq, lt, eq: fa <= fb (unordered: false) */
static inline int wm_fle(GM_CTX, int a, int b) {
    cr_fcmp(ctx, 0, F(a), F(b)); CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))); return CR_BIT(ctx, 2);
}
/* fcmpu cr0, fa, fb; cror eq, gt, eq: fa >= fb */
static inline int wm_fge(GM_CTX, int a, int b) {
    cr_fcmp(ctx, 0, F(a), F(b)); CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))); return CR_BIT(ctx, 2);
}
/* f0 = the float at k; f1 < f0 && f2 >= f0 (as the compiler tests it: the second only if the first) */
static inline int wm_fband(GM_CTX, uint32_t k) {
    LFS(0, k);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) return 0;
    return wm_fge(GM_PASS, 2, 0);
}

/* the self-tests (RT_GM_SELFTEST=wmobj / wmpath / yoshimdl / wmmap; gm_wm_player.c runs them with
   its own, wmplayer, from daWmPlayer_c::checkWalkPlayers' first call) */
void gm_wmobj_selftest(GM_CTX);
void gm_wmpath_selftest(GM_CTX);
void gm_yoshimdl_selftest(GM_CTX);
void gm_wmmap_selftest(GM_CTX);
/* (gm_da_wm_subplayer.c's: run from gm_da_wm_map.c's hook, RT_GM_SELFTEST=wmsub) */
void gm_wmsub_selftest(GM_CTX);
