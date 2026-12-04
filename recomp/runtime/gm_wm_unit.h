/* gm_wm_unit.h - the static object every world-map unit has (stage 6, gm_wm_connect.c,
 * gm_wm_csvdata.c, gm_wm_demo_actor.c, gm_wm_enemy.c; dWmSeManager_c's own is in gm_wm_se.c).
 *
 * Each translation unit of the world map's classes includes a header with a 36-byte static
 * object (by use: + 12 a word, + 24 three floats); the unit's static init (in .ctors) sets it up
 * and registers a destroy function, a one-element __destroy_arr of it, with
 * __register_global_object, then stores a second word in the small data. The values differ by
 * unit (the floats are its own .sdata2 constants), the code is the same. */
#pragma once
#include "gm_i2.h"

#define WMU_SIZE            36
#define WMU_WORD            12
#define WMU_VEC             24          /* f32 [3] */
#define WMU_ELEM_DTOR       0x80014200u /* (by use) the element's destructor */
#define WMU_SP_VEC          8           /* (the floats are also stored to the frame: sp + 8 ..) */

/* the static init's body inside its I2_FN frame: obj the object, w the word at + 12, f[3] the
   floats' .sdata2 addresses (loaded with lfs into f2, f1, f0), dtor the destroy function, rec the
   registration record, ra the call's return address, w2 the word stored to dst after it */
static inline void wmu_sinit(ppc_context *ctx, uint8_t *base, gptr sp, gptr obj, uint32_t w, const uint32_t f[3],
                             uint32_t dtor, uint32_t rec, uint32_t ra, uint32_t w2, gptr dst) {
    R(6) = obj; R(0) = w; R(4) = dtor; R(5) = rec; R(3) = 0;
    for (int i = 0; i < 3; i++) {
        ctx->f[2 - i].d = ctx->ps1[2 - i] = ldfs(base, f[i]);
        stfs(base, sp + WMU_SP_VEC + 4 * i, ctx->f[2 - i].d);
    }
    gm_set_u32(obj + WMU_WORD, R(0));
    for (int i = 0; i < 3; i++) stfs(base, obj + WMU_VEC + 4 * i, ctx->f[2 - i].d);
    BL(ra, __register_global_object_802DC780);
    R(0) = w2; gm_set_u32(dst, R(0));
}
/* the destroy function: __destroy_arr(obj, the element's destructor, 36, 1) as a tail call */
static inline void wmu_destroy(ppc_context *ctx, uint8_t *base, gptr obj) {
    R(3) = obj; R(4) = WMU_ELEM_DTOR; R(5) = WMU_SIZE; R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}
