/* gm_aligned.h - a PowerPC function's stack frame aligned to 32 bytes, for the natives whose
 * frame GM_FN (gm.h, gm_prologue.c) can't replay: the save manager's save starts (gm_save_mng.c)
 * and dNandThread_c's constructor (gm_nand.c) put a 16 KB file image on the stack.
 *
 * The PowerPC code: r11 = sp & 31, r12 = sp, r11 = -16352 - r11 (subfic: CA), stwux sp, sp, r11
 * (the caller's sp at the new sp), r0 = LR, LR at the caller's sp + 4; then either _savegpr with
 * r11 = the caller's sp (the registers below it) or single stores at r12 - 4.... The epilogue
 * reloads the caller's sp from the new sp into r10 (r11 too for _restgpr), LR from r10 + 4. */
#pragma once
#include "gm_i2.h"
#define GM_ALIGNED_FRAME 0xFFFFC020u     /* (subfic: -16352) */
static inline gptr gm_aligned_enter(ppc_context *ctx, uint8_t *base) {
    ctx->r[11] = ctx->r[1] & 0x1Fu; ctx->r[12] = ctx->r[1];
    uint32_t a = ctx->r[11]; ctx->r[11] = GM_ALIGNED_FRAME - a; ctx->xer_ca = GM_ALIGNED_FRAME >= a;
    uint32_t n = ctx->r[1] + ctx->r[11]; W32(n, ctx->r[1]); ctx->r[1] = n;
    ctx->r[0] = ctx->lr;
    return ctx->r[1];
}
/* (with _savegpr: r11 = the caller's sp; the entry for the first register saved) */
static inline gptr gm_aligned_enter_gpr(ppc_context *ctx, uint8_t *base, uint32_t ra, void (*save)(ppc_context *, uint8_t *)) {
    gptr sp = gm_aligned_enter(ctx, base);
    ctx->r[11] = ctx->r[12]; W32(ctx->r[12] + 4, ctx->r[0]);
    ctx->lr = ra; save(ctx, base);
    return sp;
}
static inline void gm_aligned_leave_gpr(ppc_context *ctx, uint8_t *base, uint32_t ra, void (*restore)(ppc_context *, uint8_t *)) {
    ctx->r[10] = R32(ctx->r[1]); ctx->r[11] = ctx->r[10];
    ctx->lr = ra; restore(ctx, base);
    ctx->r[0] = R32(ctx->r[10] + 4); ctx->lr = ctx->r[0]; ctx->r[1] = ctx->r[10];
}
