/* rt_gx.h - GX state shared between the command processor and the renderer */
#pragma once
#include <stdint.h>

typedef struct {
    /* CP */
    uint32_t cp_matidx_a, cp_matidx_b, cp_vcd_lo, cp_vcd_hi;
    uint32_t cp_vat_a[8], cp_vat_b[8], cp_vat_c[8];
    uint32_t cp_array_base[16], cp_array_stride[16];
    /* XF: 0x000-0x7FF matrix/light memory, 0x1000+ registers */
    uint32_t xf_mem[0x800];
    uint32_t xf_regs[0x100];
    /* BP */
    uint32_t bp[256];
    uint32_t bp_mask;
} gx_state;

extern gx_state gx;
int gx_vertex_size(int vat);

/* renderer (rt_gxrender.c) */
void gx_render_init(void);
void gx_render_draw(int prim, int vat, uint32_t count, const uint8_t *data);
void gx_render_efb_copy(uint32_t bp52);
void gx_render_flush(void);
void gx_render_tlut_load(int reg, uint32_t val);
void gx_render_tex_invalidate(void);
void gx_render_tev_reg(int reg, uint32_t v);
void gx_filter_end(void);                          /* another shader: no mod's filter from here on */

/* the render thread (rt_gxthread.c) */
extern int g_gxt_on;
enum { GXE_FINISH = 1, GXE_TOKEN = 2 };                     /* PE events, render thread -> game */
enum { GXT_DIRTY = 2, GXT_SCALE = 3, GXT_FILTER = 4, GXT_ABORT = 5, GXT_REPAINT = 7 };   /* (its record types) */
int gxt_wanted(void);
void gxt_fifo(const uint8_t *p, uint32_t n);
void gxt_cmd(int type, uint32_t a, uint32_t b);
void gxt_event(uint32_t e);
void gxt_sync(void);
void gxt_frame_issued(void);
void gxt_frame_done(void);
void gx_pe_event(uint32_t e);
void gxt_kick(void);                                        /* the render thread: look at what is in the ring now */
void gx_fifo_thread_changed(void);                          /* (rt_gx.c) the render thread started or stopped */
void gx_fifo_going_idle(void);                              /* (rt_gx.c) the game thread is about to wait */
int gx_render_warm_up(void);                                /* load one more shader ahead of time (1: there may be more) */
void gx_render_swap(void);                                  /* a frame copied to the window: show it (SwapBuffers) */
uint64_t gx_render_untimed_ns(void);                        /* time counted as something else than draws (copies, presenting, syncs) */
void gx_render_draws_took(uint64_t ns);
void gx_mark_dirty(uint32_t addr, uint32_t len);
