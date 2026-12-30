/* rt_menu.c - the port's own screens, drawn over the game (never on the game's own screens).
 *
 * The Options menu: F1, or - and + together on a controller or Wii Remote, from anywhere. It
 * pauses the game: the game thread stands still at the next video field (menu_pause_field, from
 * rt_hw.c) with the last frame on the screen under the menu (rt_gxrender.c gx_pause_*), and the
 * emulated clock stands still with it (rt_core.c rt_clock_pause). Rows: display, window,
 * resolution, texture filtering, aspect ratio, volumes, Controls (the four player slots, pairing
 * Wii Remotes, Change Buttons); Cancel | Save, saved to settings.ini; "Save & Restart" when a
 * change needs a restart. Closing it (Cancel / Save, 1 / B, F1 again) lets the game go on.
 * Under Controls: a row for each screen a mod adds (mod_api.h add_screen: the Mods menu is one).
 * Not in deterministic runs (recordings, the A/B tests): the game never stops there.
 * Also here: the boot's update screen (rt_update.c) and the keyboard boot screen's input
 * (rt_bootscreen.c), and Discord's status (discord_frame).
 * Input: player 1's remote held sideways or the keyboard (d-pad moves, 2/A chooses, 1/B goes
 * back), as the game's own menus. While a screen of ours is up the game sees no buttons. Drawn
 * as an overlay (menu_draw) on a 640x480 virtual screen, in the game's own font. */
#include "rt.h"
#include "rt_mods.h"
#include <math.h>
RT_STATE_FILE                                   /* (this file's variables are part of a save state: rt_state.c) */
extern uint64_t g_frames_presented;

/* Wii Remote core buttons; held sideways the d-pad's right is "up" on screen */
enum { B_LEFT = 0x0001, B_RIGHT = 0x0002, B_DOWN = 0x0004, B_UP = 0x0008, B_PLUS = 0x0010, B_2 = 0x0100, B_1 = 0x0200,
       B_B = 0x0400, B_A = 0x0800, B_MINUS = 0x1000, B_HOME = 0x8000 };
#define NAV_UP B_RIGHT
#define NAV_DOWN B_LEFT
#define NAV_LEFT B_UP
#define NAV_RIGHT B_DOWN
#define OPEN_COMBO (B_MINUS | B_PLUS)                   /* held together on a controller: the Options menu */

static double now_s(void) { return rt_now_ns() / 1e9; }   /* (the menus' own fades: the PC's clock - the game's stands still under them) */
static double now_wall(void) { return rt_now_ns() / 1e9; }

/* ================================================================== the game's font
 * nw4r::ut::ResFont: FINF (the font's info) and in it TGLP (the glyph sheets), pointers relocated
 * once the font has loaded.
 *
 * The atlas is built on the thread that draws the menus (menu_draw: the render thread with
 * rt_gxthread.c, which holds the GL context) - never on the game thread, where the GL calls of
 * ui_register_texture do nothing (issue #2: the text was drawn as black blocks, sampled from a
 * texture that was never made). It is built from the font object "Press 2 to Start" uses, as
 * soon as that font has loaded - by itself: no update screen (4beee77) or title layout needed. */
#define G_FONT_PRESS        0x80358848u           /* the font object the title's "Press 2 to Start" uses (its text box's font) */
#define TEXTBOX_FONT        0xE4u                 /* nw4r::lyt::TextBox: its font (logged: G_FONT_PRESS on this disc) */
#define RESFONT_FINF        0x14u                 /* ResFont: FINF pointer */
#define FINF_DEF_LEFT       0x4u                  /* FINF: default glyph widths (left, glyph, advance) */
#define FINF_DEF_GLYPH      0x5u
#define FINF_DEF_CHAR       0x6u
#define FINF_TGLP           0x8u                  /* FINF: the glyph sheets (TGLP) */
#define FINF_CWDH           0xCu                  /* FINF: the widths (CWDH list) */
#define FINF_CMAP           0x10u                 /* FINF: the character map (CMAP list) */
#define FINF_HEIGHT         0x14u
#define TGLP_CELL_W         0x0u
#define TGLP_CELL_H         0x1u
#define TGLP_SHEET_SIZE     0x4u
#define TGLP_NSHEETS        0x8u
#define TGLP_FORMAT         0xAu
#define TGLP_FORMAT_MASK    0x7FFFu               /* (the top bit: the sheets are compressed - not on this disc) */
#define TGLP_ROW            0xCu                  /* cells per sheet row */
#define TGLP_LINE           0xEu                  /* cell rows per sheet */
#define TGLP_SHEET_W        0x10u
#define TGLP_SHEET_H        0x12u
#define TGLP_IMAGE          0x14u
#define FONT_MAX_SHEETS     64                    /* sanity limits of the glyph info */
#define FONT_MAX_SHEET_DIM  1024
#define FONT_ATLAS_MAX_W    8192                  /* the sheets side by side, wrapping at this width */
#define FONT_TRIES          3                     /* builds attempted from a loaded font before giving up */
static struct {
    int ok, tex;
    int cell_w, cell_h, row, line, sheet_w, sheet_h, nsheets, height;
    int def_left, def_glyph, def_char;
    uint32_t widths, cmap;
    float atlas_w, atlas_h; int per_row;
} gf RT_LOCAL;                                    /* (its texture is the renderer's: built and read on the drawing thread only) */
static int valid_ptr(uint32_t p) { return (p >= 0x80000000u && p < 0x81900000u) || (p >= 0x90000000u && p < 0x94000000u); }
static void font_load_obj(uint32_t font) {
    uint32_t finf = valid_ptr(font) ? R32(font + RESFONT_FINF) : 0, tglp = valid_ptr(finf) ? R32(finf + FINF_TGLP) : 0;
    rt_log("menu", "font object %08X FINF %08X TGLP %08X", font, finf, tglp);
    if (!valid_ptr(tglp)) return;
    gf.def_left = (int8_t)R8(finf + FINF_DEF_LEFT); gf.def_glyph = R8(finf + FINF_DEF_GLYPH); gf.def_char = (int8_t)R8(finf + FINF_DEF_CHAR);
    gf.widths = R32(finf + FINF_CWDH); gf.cmap = R32(finf + FINF_CMAP); gf.height = R8(finf + FINF_HEIGHT);
    gf.cell_w = R8(tglp + TGLP_CELL_W); gf.cell_h = R8(tglp + TGLP_CELL_H);
    uint32_t sheet_size = R32(tglp + TGLP_SHEET_SIZE);
    gf.nsheets = R16(tglp + TGLP_NSHEETS); int fmt = R16(tglp + TGLP_FORMAT) & TGLP_FORMAT_MASK;
    gf.row = R16(tglp + TGLP_ROW); gf.line = R16(tglp + TGLP_LINE); gf.sheet_w = R16(tglp + TGLP_SHEET_W); gf.sheet_h = R16(tglp + TGLP_SHEET_H);
    uint32_t img = R32(tglp + TGLP_IMAGE);
    if (!gf.height) gf.height = gf.cell_h;
    if (!valid_ptr(img) || gf.nsheets < 1 || gf.nsheets > FONT_MAX_SHEETS || gf.sheet_w > FONT_MAX_SHEET_DIM || gf.sheet_h > FONT_MAX_SHEET_DIM || !gf.row || !gf.line) {
        rt_log("menu", "font: unexpected glyph info (img %08X sheets %d %dx%d row %d line %d)", img, gf.nsheets, gf.sheet_w, gf.sheet_h, gf.row, gf.line); return; }
    /* sheets side by side (wrapping at FONT_ATLAS_MAX_W pixels) in one atlas */
    gf.per_row = FONT_ATLAS_MAX_W / gf.sheet_w; if (gf.per_row < 1) gf.per_row = 1; if (gf.per_row > gf.nsheets) gf.per_row = gf.nsheets;
    int rows = (gf.nsheets + gf.per_row - 1) / gf.per_row, aw = gf.per_row * gf.sheet_w, ah = rows * gf.sheet_h;
    uint32_t *atlas = calloc((size_t)aw * ah, 4);
    for (int i = 0; i < gf.nsheets; i++) {
        uint32_t *px = gx_decode_rgba(img + (uint32_t)i * sheet_size, gf.sheet_w, gf.sheet_h, fmt);
        if (!px) continue;
        int ox = (i % gf.per_row) * gf.sheet_w, oy = (i / gf.per_row) * gf.sheet_h;
        for (int y = 0; y < gf.sheet_h; y++) memcpy(atlas + (size_t)(oy + y) * aw + ox, px + (size_t)y * gf.sheet_w, (size_t)gf.sheet_w * 4);
        free(px);
    }
    gf.tex = ui_register_texture(atlas, aw, ah);
    free(atlas);
    gf.atlas_w = (float)aw; gf.atlas_h = (float)ah;
    gf.ok = gf.tex != 0;
    rt_log("menu", "game font: %d sheets %dx%d (format %d), cells %dx%d, height %d%s", gf.nsheets, gf.sheet_w, gf.sheet_h, fmt, gf.cell_w, gf.cell_h, gf.height,
           gf.ok ? "" : " - no texture (the menus use the built-in font)");
}
/* the atlas, once the font has loaded (from menu_draw, every frame until it is built) */
static void font_ensure(void) {
    static int tries RT_LOCAL;
    if (gf.ok || tries >= FONT_TRIES) return;
    uint32_t finf = R32(G_FONT_PRESS + RESFONT_FINF);
    if (!valid_ptr(finf) || !valid_ptr(R32(finf + FINF_TGLP))) return;   /* (not loaded yet) */
    tries++; font_load_obj(G_FONT_PRESS);
}
static int glyph_index(uint32_t code) {
    uint32_t m = gf.cmap;
    for (int guard = 0; valid_ptr(m) && guard < 256; guard++) {
        uint32_t b = R16(m), e = R16(m + 2), method = R16(m + 4), next = R32(m + 8), info = m + 0xC;
        if (code >= b && code <= e) {
            if (method == 0) return R16(info) + (int)(code - b);
            if (method == 1) { int i = R16(info + 2 * (code - b)); return i == 0xFFFF ? -1 : i; }
            int n = R16(info);
            for (int k = 0; k < n; k++) if (R16(info + 2 + 4 * k) == code) return R16(info + 4 + 4 * k);
            return -1;
        }
        m = next;
    }
    return -1;
}
static void glyph_width(int idx, int *left, int *glyph, int *adv) {
    uint32_t w = gf.widths;
    for (int guard = 0; valid_ptr(w) && guard < 256; guard++) {
        int b = R16(w), e = R16(w + 2);
        if (idx >= b && idx <= e) { uint32_t t = w + 8 + 3 * (uint32_t)(idx - b); *left = (int8_t)R8(t); *glyph = R8(t + 1); *adv = (int8_t)R8(t + 2); return; }
        w = R32(w + 4);
    }
    *left = gf.def_left; *glyph = gf.def_glyph; *adv = gf.def_char;
}
/* width of a string in virtual pixels at this height */
static float gtext_width(const char *s, float size) {
    if (!gf.ok) return (float)strlen(s) * size;
    float sc = size / gf.height, w = 0;
    for (; *s; s++) { int idx = glyph_index((uint8_t)*s), l, g, a; if (idx < 0) idx = glyph_index('?'); glyph_width(idx < 0 ? 0 : idx, &l, &g, &a); w += a * sc; }
    return w;
}
/* draw a string with the game's font; size = line height in virtual pixels */
static void gtext(float x, float y, float size, const char *s, uint32_t rgba) {
    if (!gf.ok) { ui_text(x, y + size * 0.15f, size / 10.0f, s, rgba); return; }
    float sc = size / gf.height;
    int per = gf.row * gf.line;
    for (; *s; s++) {
        int idx = glyph_index((uint8_t)*s);
        if (idx < 0) idx = glyph_index('?');
        if (idx < 0) continue;
        int l, g, a; glyph_width(idx, &l, &g, &a);
        int sheet = idx / per, cell = idx % per;
        float cx = (float)((cell % gf.row) * (gf.cell_w + 1) + (sheet % gf.per_row) * gf.sheet_w);
        float cy = (float)((cell / gf.row) * (gf.cell_h + 1) + (sheet / gf.per_row) * gf.sheet_h);
        if (*s != ' ')
            ui_image(gf.tex, x + l * sc, y, g * sc, gf.cell_h * sc,
                     cx / gf.atlas_w, cy / gf.atlas_h, (cx + g) / gf.atlas_w, (cy + gf.cell_h) / gf.atlas_h, rgba);
        x += a * sc;
    }
}
static void gtext_centered(float cx, float y, float size, const char *s, uint32_t rgba) { gtext(cx - gtext_width(s, size) / 2, y, size, s, rgba); }

/* ================================================================== the game's plain font
 * mj2d00_MessageFont (the message windows' text: no thick outline), for the update screen's
 * changelog and small text. The PC reads it from the disc folder itself - not from guest memory -
 * so it is there before the game has loaded anything, and the game never sees it. A BRFNT file is
 * the same ResFont as in memory (gf above), with file offsets where memory has pointers. Without
 * it (another disc layout) the outlined game font is used. */
static const char *const MSG_FONT_FILES[] = {"US/EngUS", "EU/EngEU", "JP", NULL};   /* (files/<dir>/Font/...) */
#define MSG_FONT_NAME "mj2d00_MessageFont_32_I4.brfnt"
#define MSG_FONT_MAX_SHEETS 64
enum { GX_I4 = 0, GX_I8 = 1, GX_IA4 = 2 };                 /* (the glyph sheets' texture formats read here) */
static struct {
    int ok, tried, tex, cell_w, cell_h, row, line, sheet_w, sheet_h, nsheets, height, per_row;
    int def_left, def_glyph, def_char;
    uint8_t *f; uint32_t len, widths, cmap; float atlas_w, atlas_h;
} mf RT_LOCAL;                                               /* (the PC's own: a texture of the renderer) */
static uint32_t mf8(uint32_t o) { return o < mf.len ? mf.f[o] : 0; }
static uint32_t mf16(uint32_t o) { return (mf8(o) << 8) | mf8(o + 1); }
static uint32_t mf32(uint32_t o) { return (mf16(o) << 16) | mf16(o + 2); }
/* one glyph sheet (GX tiles) -> 0xAARRGGBB, white with the font's alpha / intensity */
static void mf_sheet(uint32_t img, int fmt, uint32_t *out, int aw, int ox) {
    int tw = 8, th = fmt == GX_I4 ? 8 : 4, bits = fmt == GX_I4 ? 4 : 8;   /* (GX tiles: 8x8 at 4 bits, 8x4 at 8) */
    int tiles_x = (mf.sheet_w + tw - 1) / tw;
    for (int py = 0; py < mf.sheet_h; py++) for (int px = 0; px < mf.sheet_w; px++) {
        uint32_t tile = (uint32_t)((py / th) * tiles_x + px / tw), k = (uint32_t)((py % th) * tw + px % tw);
        uint32_t at = img + tile * (uint32_t)(tw * th * bits / 8) + k * (uint32_t)bits / 8, b = mf8(at), a, i;
        if (bits == 4) { i = ((k & 1) ? b & 15 : b >> 4) * 17; a = i; }
        else if (fmt == GX_IA4) { a = (b >> 4) * 17; i = (b & 15) * 17; }
        else a = i = b;
        a = a * i / 255;                                   /* (the letters' fill only: no outline - the font's edge is its dark part) */
        out[(size_t)py * aw + ox + px] = a << 24 | 0xFFFFFFu;
    }
}
static void msgfont_load(void) {
    if (mf.tried) return;
    mf.tried = 1;
    for (int k = 0; MSG_FONT_FILES[k] && !mf.f; k++) {
        char path[1300]; char on_disc[200]; snprintf(on_disc, sizeof on_disc, "%s/Font/%s", MSG_FONT_FILES[k], MSG_FONT_NAME);
        disc_host_path(on_disc, path, sizeof path);
        FILE *fp = fopen(path, "rb"); if (!fp) continue;
        fseek(fp, 0, SEEK_END); long n = ftell(fp); fseek(fp, 0, SEEK_SET);
        if (n > 16 && n < (16 << 20) && (mf.f = malloc((size_t)n)) && fread(mf.f, 1, (size_t)n, fp) == (size_t)n) mf.len = (uint32_t)n;
        else { free(mf.f); mf.f = NULL; }
        fclose(fp);
    }
    if (!mf.f || memcmp(mf.f, "RFNT", 4)) { rt_log("menu", "message font: not found - the game font instead"); return; }
    uint32_t finf = mf16(12) + 8, tglp = mf32(finf + 8);          /* (the header's size: FINF follows; +8: its data) */
    mf.def_left = (int8_t)mf8(finf + 4); mf.def_glyph = mf8(finf + 5); mf.def_char = (int8_t)mf8(finf + 6);
    mf.widths = mf32(finf + 0xC); mf.cmap = mf32(finf + 0x10); mf.height = mf8(finf + 0x14);
    mf.cell_w = mf8(tglp); mf.cell_h = mf8(tglp + 1);
    uint32_t sheet_size = mf32(tglp + 4), img = mf32(tglp + 0x14);
    mf.nsheets = mf16(tglp + 8); int fmt = mf16(tglp + 0xA) & 0x7FFF;
    mf.row = mf16(tglp + 0xC); mf.line = mf16(tglp + 0xE); mf.sheet_w = mf16(tglp + 0x10); mf.sheet_h = mf16(tglp + 0x12);
    if (!mf.height) mf.height = mf.cell_h;
    if ((fmt != GX_I4 && fmt != GX_I8 && fmt != GX_IA4) || mf.nsheets < 1 || mf.nsheets > MSG_FONT_MAX_SHEETS || !mf.sheet_w || mf.sheet_w > 1024 ||
        !mf.sheet_h || mf.sheet_h > 1024 || !mf.row || !mf.line || img + (uint64_t)sheet_size * mf.nsheets > mf.len) {
        rt_log("menu", "message font: unexpected glyph info (format %d, %d sheets %dx%d)", fmt, mf.nsheets, mf.sheet_w, mf.sheet_h); return; }
    mf.per_row = 8192 / mf.sheet_w; if (mf.per_row > mf.nsheets) mf.per_row = mf.nsheets;
    int rows = (mf.nsheets + mf.per_row - 1) / mf.per_row, aw = mf.per_row * mf.sheet_w, ah = rows * mf.sheet_h;
    uint32_t *atlas = calloc((size_t)aw * ah, 4);
    for (int i = 0; i < mf.nsheets; i++)
        mf_sheet(img + (uint32_t)i * sheet_size, fmt, atlas + (size_t)(i / mf.per_row) * mf.sheet_h * aw, aw, (i % mf.per_row) * mf.sheet_w);
    mf.tex = ui_register_texture(atlas, aw, ah);
    free(atlas);
    mf.atlas_w = (float)aw; mf.atlas_h = (float)ah;
    mf.ok = mf.tex != 0;
    rt_log("menu", "message font: %d sheets %dx%d (format %d), cells %dx%d, height %d", mf.nsheets, mf.sheet_w, mf.sheet_h, fmt, mf.cell_w, mf.cell_h, mf.height);
}
static int mf_glyph(uint32_t code) {
    uint32_t m = mf.cmap;
    for (int guard = 0; m && m < mf.len && guard < 256; guard++) {
        uint32_t b = mf16(m), e = mf16(m + 2), method = mf16(m + 4), next = mf32(m + 8), info = m + 0xC;
        if (code >= b && code <= e) {
            if (method == 0) return (int)(mf16(info) + (code - b));
            if (method == 1) { uint32_t i = mf16(info + 2 * (code - b)); return i == 0xFFFF ? -1 : (int)i; }
            uint32_t n = mf16(info);
            for (uint32_t k = 0; k < n; k++) if (mf16(info + 2 + 4 * k) == code) return (int)mf16(info + 4 + 4 * k);
            return -1;
        }
        m = next;
    }
    return -1;
}
static void mf_width(int idx, int *left, int *glyph, int *adv) {
    uint32_t w = mf.widths;
    for (int guard = 0; w && w < mf.len && guard < 256; guard++) {
        int b = (int)mf16(w), e = (int)mf16(w + 2);
        if (idx >= b && idx <= e) { uint32_t t = w + 8 + 3 * (uint32_t)(idx - b); *left = (int8_t)mf8(t); *glyph = (int)mf8(t + 1); *adv = (int8_t)mf8(t + 2); return; }
        w = mf32(w + 4);
    }
    *left = mf.def_left; *glyph = mf.def_glyph; *adv = mf.def_char;
}
/* the plain font when it loaded, else the game's outlined one */
static float ptext_width(const char *s, float size) {
    if (!mf.ok) return gtext_width(s, size);
    float sc = size / mf.height, w = 0;
    for (; *s; s++) { int idx = mf_glyph((uint8_t)*s), l, g, a; if (idx < 0) idx = mf_glyph('?'); mf_width(idx < 0 ? 0 : idx, &l, &g, &a); w += a * sc; }
    return w;
}
static void ptext(float x, float y, float size, const char *s, uint32_t rgba) {
    if (!mf.ok) { gtext(x, y, size, s, rgba); return; }
    float sc = size / mf.height;
    int per = mf.row * mf.line;
    for (; *s; s++) {
        int idx = mf_glyph((uint8_t)*s);
        if (idx < 0) idx = mf_glyph('?');
        if (idx < 0) continue;
        int l, g, a; mf_width(idx, &l, &g, &a);
        int sheet = idx / per, cell = idx % per;
        float cx = (float)((cell % mf.row) * (mf.cell_w + 1) + (sheet % mf.per_row) * mf.sheet_w);
        float cy = (float)((cell / mf.row) * (mf.cell_h + 1) + (sheet / mf.per_row) * mf.sheet_h);
        if (*s != ' ')
            ui_image(mf.tex, x + l * sc, y, g * sc, mf.cell_h * sc, cx / mf.atlas_w, cy / mf.atlas_h, (cx + g) / mf.atlas_w, (cy + mf.cell_h) / mf.atlas_h, rgba);
        x += a * sc;
    }
}


/* ================================================================== the Options menu's state */
enum { OV_CLOSED, OV_OPTIONS, OV_CONTROLS, OV_MOD };
static const mod_screen *ov_mod RT_LOCAL;               /* (OV_MOD) the mod's screen that is up */
#define FADE 0.25
static int ov RT_LOCAL, opt_sel RT_LOCAL;               /* (the menu is the PC's, not the game's: not in a save state) */
static double ov_t RT_LOCAL;                            /* when the current screen opened */
static volatile int ov_key RT_LOCAL;                    /* F1 (any thread: the window's messages) */
static int ov_combo RT_LOCAL;                           /* - and + seen together (the controllers' filter) */
static void set_screen(int s) { ov = s; ov_t = now_s(); }
static float fade_t(void) { double t = (now_s() - ov_t) / FADE; return t < 0 ? 0 : t > 1 ? 1 : (float)t; }
void menu_options_key(void) { __atomic_store_n(&ov_key, 1, __ATOMIC_SEQ_CST); }   /* F1 (rt_plat_win.c / rt_plat_linux.c) */
int menu_owns_input(void) { return ov != OV_CLOSED; }

/* ================================================================== options
 * Changes apply live where they can (display, window, resolution); nothing is written until
 * Save. Entering takes a snapshot; Cancel (or 1/B) puts everything back. A change that needs a
 * restart (aspect ratio) turns Save into a golden "Save & Restart". */
static const int win_sizes43[][2] = {{0, 0}, {640, 480}, {960, 720}, {1280, 960}, {1600, 1200}, {1920, 1440}};
static const int win_sizes169[][2] = {{0, 0}, {854, 480}, {1280, 720}, {1600, 900}, {1920, 1080}, {2560, 1440}};
#define NWIN (int)(sizeof win_sizes43 / sizeof *win_sizes43)
typedef struct { int fullscreen, win, lock, scale, aspect, filter, vol[VOL_COUNT]; } optset;
#define OPT_LABEL 64                                          /* a row's label, with its 0 */
#define VOL_STEP 10                                           /* a volume slider's step (percent) */
/* the Options panel (menu_draw), in the overlay's 640 x 480 */
#define OPT_PANEL_Y   92.0f                                   /* its top (under the title band, as the Controls screen) */
#define OPT_PAD_TOP   10.0f                                   /* above the first row */
#define OPT_ROW_H     22.0f
#define OPT_TEXT      19.0f
#define OPT_BUTTONS_H 52.0f                                   /* the Cancel | Save row, with the gap above it */
#define VOL_BAR_W     110.0f                                  /* a volume row's slider */
#define VOL_BAR_H     8.0f
#define VOL_BAR_GAP   10.0f
static optset snap, cur;
#define win_sizes (cur.aspect ? win_sizes43 : win_sizes169)     /* sizes for the chosen aspect */
static int win_index_of(int w, int h) { for (int i = 0; i < NWIN; i++) if ((win_sizes43[i][0] == w && win_sizes43[i][1] == h) || (win_sizes169[i][0] == w && win_sizes169[i][1] == h)) return i; return 0; }
static optset read_settings(void) {
    optset o;
    o.fullscreen = plat_get_fullscreen();
    o.win = win_index_of(rt_setting("window_width", 0), rt_setting("window_height", 0));
    o.lock = rt_setting("fixed_window_size", 1);
    o.scale = rt_setting("render_scale", 2);
    o.aspect = rt_setting("aspect_4_3", 0);
    o.filter = rt_setting("texture_filter", 1);
    for (int i = 0; i < VOL_COUNT; i++) o.vol[i] = audio_volume(i);   /* (rt_audio.c: settings.ini's, or what is playing) */
    return o;
}
static void apply_live(const optset *o) {             /* what can change without a restart */
    if (plat_get_fullscreen() != o->fullscreen) plat_set_fullscreen(o->fullscreen);
    int w = (o->aspect ? win_sizes43 : win_sizes169)[o->win][0], h = (o->aspect ? win_sizes43 : win_sizes169)[o->win][1];
    if (!w) {                                         /* Auto, or a size from settings.ini that isn't in the list: */
        w = rt_setting("window_width", 0); h = rt_setting("window_height", 0);   /* keep that one */
        if (w <= 0 || h <= 0) plat_auto_window(&w, &h);                         /* (Auto: as at startup) */
    }
    plat_set_window(w, h, o->lock);
    gx_set_render_scale(o->scale);
    gx_set_filter(o->filter);
    for (int i = 0; i < VOL_COUNT; i++) audio_volume_set(i, o->vol[i]);
}
static int needs_restart(void) { return cur.aspect != snap.aspect; }
enum { O_DISPLAY, O_WINDOW, O_LOCK, O_RES, O_FILTER, O_ASPECT, O_VOL_MASTER, O_VOL_MUSIC, O_VOL_SFX, O_CONTROLS, O_ITEMS,
       O_MODS = O_ITEMS,                /* the mods' screens: O_MODS + mods_screens() */
       O_CANCEL = 100, O_SAVE };        /* last row: Cancel | Save */
static int opt_rows(void) { return O_ITEMS + mods_screens(); }
static int option_volume(int i) { return i >= O_VOL_MASTER && i <= O_VOL_SFX ? VOL_MASTER + (i - O_VOL_MASTER) : -1; }   /* (its VOL_*, or -1) */
static const char *filter_names[6] = {"Nearest", "Bilinear", "Anisotropic 2x", "Anisotropic 4x", "Anisotropic 8x", "Anisotropic 16x"};
static void option_text(int i, char *label, char *value) {
    value[0] = 0;
    switch (i) {
    case O_DISPLAY: strcpy(label, "Display"); strcpy(value, cur.fullscreen ? "Fullscreen" : "Window"); break;
    case O_WINDOW: strcpy(label, "Window Size");
        if (cur.win == 0) strcpy(value, "Auto"); else sprintf(value, "%dx%d", win_sizes[cur.win][0], win_sizes[cur.win][1]); break;
    case O_LOCK: strcpy(label, "Lock Window Size"); strcpy(value, cur.lock ? "On" : "Off"); break;
    case O_RES: strcpy(label, "Resolution"); sprintf(value, "%dx  %dx%d", cur.scale, 640 * cur.scale, 528 * cur.scale); break;
    case O_ASPECT: strcpy(label, "Aspect Ratio"); strcpy(value, cur.aspect ? "4:3" : "16:9"); break;
    case O_FILTER: strcpy(label, "Texture Filtering"); strcpy(value, filter_names[cur.filter < 0 || cur.filter > 5 ? 1 : cur.filter]); break;
    case O_VOL_MASTER: strcpy(label, "Master Volume"); sprintf(value, "%d%%", cur.vol[VOL_MASTER]); break;
    case O_VOL_MUSIC: strcpy(label, "Music Volume"); sprintf(value, "%d%%", cur.vol[VOL_MUSIC]); break;
    case O_VOL_SFX: strcpy(label, "Sound Effects Volume"); sprintf(value, "%d%%", cur.vol[VOL_SFX]); break;
    case O_CONTROLS: strcpy(label, "Controls"); break;
    default: snprintf(label, OPT_LABEL, "%s", mods_screen(i - O_MODS)->title); break;
    }
}
#define OPT_CYCLE 2                                           /* option_change's dir for 2 / A: the next value, round */
static void option_change(int i, int dir) {
    int cycle = dir == OPT_CYCLE;
    if (cycle) dir = 1;                                       /* (the other rows: 2 is the next value, as Right) */
    switch (i) {
    case O_DISPLAY: cur.fullscreen = !cur.fullscreen; break;
    case O_WINDOW: cur.win = (cur.win + dir + NWIN) % NWIN; break;
    case O_LOCK: cur.lock = !cur.lock; break;
    case O_RES: cur.scale += dir; if (cur.scale < 1) cur.scale = 4; if (cur.scale > 4) cur.scale = 1; break;
    case O_ASPECT: cur.aspect = !cur.aspect; break;
    case O_FILTER: cur.filter = (cur.filter + dir + 6) % 6; break;
    case O_VOL_MASTER: case O_VOL_MUSIC: case O_VOL_SFX: {   /* Left / Right: a step, stopping at 0 and 100; 2 steps up, round to 0 */
        int *v = &cur.vol[option_volume(i)];
        if (cycle) *v = *v >= VOL_MAX ? 0 : *v + VOL_STEP;
        else *v += dir * VOL_STEP;
        if (*v < 0) *v = 0;
        if (*v > VOL_MAX) *v = VOL_MAX;
        audio_volume_set(option_volume(i), *v);               /* (only the sound: heard when the game goes on) */
        return; }
    default: return;
    }
    apply_live(&cur);
}
static void options_enter(void) { snap = cur = read_settings(); opt_sel = 0; }
static void options_cancel(void) { cur = snap; apply_live(&cur); rt_log("menu", "options: cancelled"); }
static void options_save(void) {
    rt_setting_set("fullscreen", cur.fullscreen);
    rt_setting_set("window_width", win_sizes[cur.win][0]); rt_setting_set("window_height", win_sizes[cur.win][1]);
    rt_setting_set("fixed_window_size", cur.lock);
    rt_setting_set("render_scale", cur.scale);
    rt_setting_set("aspect_4_3", cur.aspect);
    rt_setting_set("texture_filter", cur.filter);
    for (int i = 0; i < VOL_COUNT; i++) rt_setting_set(audio_volume_key(i), cur.vol[i]);
    rt_log("menu", "options: saved%s", needs_restart() ? ", restarting" : "");
    if (needs_restart()) plat_restart();
}


/* ================================================================== input */
static void update_input(uint32_t pressed);
static int controls_input(uint32_t pressed);
static void controls_reset(void);
static void mod_screen_close(void) { if (ov_mod && ov_mod->close) ov_mod->close(ov_mod->user); ov_mod = NULL; }
static uint32_t mod_buttons(uint32_t b) {                   /* the remote held sideways -> mod_api.h's */
    return (b & NAV_UP ? MOD_UP : 0) | (b & NAV_DOWN ? MOD_DOWN : 0) | (b & NAV_LEFT ? MOD_LEFT : 0) | (b & NAV_RIGHT ? MOD_RIGHT : 0) | (b & (B_2 | B_A) ? MOD_CHOOSE : 0) |
           (b & (B_1 | B_B) ? MOD_BACK : 0) | (b & B_PLUS ? MOD_PLUS : 0) | (b & B_MINUS ? MOD_MINUS : 0);
}
/* the Options menu's buttons: returns 1 when it closes */
static int options_input(uint32_t pressed) {
    if (fade_t() < 0.6f) return 0;
    if (ov == OV_CONTROLS) { if (controls_input(pressed)) { set_screen(OV_OPTIONS); ov_t -= FADE; } return 0; }
    if (ov == OV_MOD) { if (ov_mod->input(ov_mod->user, mod_buttons(pressed))) { mod_screen_close(); set_screen(OV_OPTIONS); ov_t -= FADE; } return 0; }
    if (opt_sel < opt_rows()) {
        if (pressed & NAV_UP) opt_sel = opt_sel == 0 ? O_SAVE : opt_sel - 1;
        if (pressed & NAV_DOWN) opt_sel = opt_sel == opt_rows() - 1 ? O_SAVE : opt_sel + 1;
        if (opt_sel == O_CONTROLS) { if (pressed & (B_2 | B_A | NAV_RIGHT)) { set_screen(OV_CONTROLS); return 0; } }
        else if (opt_sel >= O_MODS && opt_sel < opt_rows()) {
            if (pressed & (B_2 | B_A | NAV_RIGHT)) { ov_mod = mods_screen(opt_sel - O_MODS); if (ov_mod->open) ov_mod->open(ov_mod->user); set_screen(OV_MOD); return 0; }
        }
        else if (pressed & (NAV_LEFT | NAV_RIGHT)) option_change(opt_sel, (pressed & NAV_LEFT) ? -1 : 1);
        else if (pressed & (B_2 | B_A)) option_change(opt_sel, OPT_CYCLE);
    } else {                                                /* Cancel | Save row */
        if (pressed & NAV_UP) opt_sel = opt_rows() - 1;
        if (pressed & NAV_DOWN) opt_sel = 0;
        if (pressed & NAV_LEFT) opt_sel = O_CANCEL;
        if (pressed & NAV_RIGHT) opt_sel = O_SAVE;
        if (pressed & (B_2 | B_A)) { if (opt_sel == O_SAVE) options_save(); else options_cancel(); return 1; }
    }
    if (pressed & (B_1 | B_B)) { options_cancel(); return 1; }
    return 0;
}
/* A button the game didn't get when it was pressed (our screens had it, or input was held during
   a screen change) stays hidden from the game until it is let go - otherwise a press that lasts
   past the end of a menu reaches the game as a new press (closing the Options menu with 2 would
   be a jump). */
static uint32_t filter_buttons(uint32_t b);
static int boot_or_update(void) { int boot_kb_active(void); return boot_kb_active() || update_screen_active(); }   /* a screen of ours before the title */
void menu_pad_buttons(int player, uint32_t b) {         /* (any player's: with a keyboard, the first controller is player 2) */
    static uint32_t of[RT_PLAYERS] RT_LOCAL; uint32_t all = 0; of[player] = b; for (int i = 0; i < RT_PLAYERS; i++) all |= of[i];
    mods_buttons_seen(0, ov == OV_CLOSED && !boot_or_update() ? mod_buttons(all) : 0);
}
uint32_t menu_filter_buttons(uint32_t b) {
    static uint32_t hidden;
    uint32_t out = filter_buttons(b);
    mods_buttons_seen(1, ov == OV_CLOSED && !boot_or_update() ? mod_buttons(b) : 0);
    hidden = (hidden & b) | (b & ~out);
    return out & ~hidden;
}
static uint32_t prev_btn RT_LOCAL;
static uint32_t ov_test_btn RT_LOCAL;                   /* (RT_OPTIONS_SCRIPT's buttons, while the menu is up) */
static uint32_t filter_buttons(uint32_t b) {
    if (ov != OV_CLOSED) b |= ov_test_btn;
    uint32_t pressed = b & ~prev_btn; prev_btn = b;
    {   int boot_kb_active(void); void boot_kb_press(void);              /* the boot's keyboard screen (rt_bootscreen.c): 2 goes on */
        if (boot_kb_active()) { if (pressed & (B_2 | B_A)) boot_kb_press(); return 0; } }
    if (update_screen_active()) { update_input(pressed); return 0; }   /* the update screen (boot): Yes / No, skip */
    if ((!g_det || session_on()) && (b & OPEN_COMBO) == OPEN_COMBO && (pressed & OPEN_COMBO)) { ov_combo = 1; return 0; }   /* - and +: the Options menu (or out of it; never in a deterministic run that isn't a session's) */
    if (ov == OV_CLOSED) return mods_take_input() ? 0 : b;           /* (a mod's own interface has the buttons: mod_api.h take_input) */
    if (options_input(pressed)) { if (ov == OV_CONTROLS) controls_reset(); set_screen(OV_CLOSED); rt_log("menu", "options: closed"); }
    return 0;
}
/* the controllers that aren't player 1's (rt_input.c's sources): - and + together open it too */
static int combo_anywhere(void) {
    static uint32_t prev[INPUT_SOURCES];
    int hit = 0;
    for (int s = INPUT_REMOTE0; s < INPUT_SOURCES; s++) {
        uint32_t b = input_source_down(s) & INPUT_BUTTONS;
        if ((b & OPEN_COMBO) == OPEN_COMBO && (b & ~prev[s] & OPEN_COMBO)) hit = 1;
        prev[s] = b;
    }
    return hit;
}

/* ================================================================== the pause
 * At each video field (game thread, rt_hw.c), between the game's own work: F1 or the combo asks
 * for the menu; the next frame shown is kept (the renderer), then the game thread stays here -
 * window messages, controllers and Wii Remotes still looked at, the kept frame shown again with
 * the menu over it - until the menu closes. The emulated clock doesn't count that time. */
#define PAUSE_REPAINT_NS 16000000ull                   /* the menu redrawn about 60 times a second */
#define PAUSE_INPUT_NS    4000000ull
void ios_update(void);
int  gx_pause_supported(void); void gx_pause_request(void); int gx_pause_ready(void); void gx_pause_end(void); void gx_pause_repaint(void);
void gxt_sync(void);
void rt_clock_pause(uint64_t ns);                       /* rt_core.c: the emulated clock stands still for that long */
static int pause_wanted RT_LOCAL;
static void options_open(void) {
    options_enter(); set_screen(OV_OPTIONS);
    rt_log("menu", "options: open (frame %llu) - the game is paused", (unsigned long long)g_frames_presented);
}
static void options_close(void) { options_cancel(); if (ov == OV_CONTROLS) controls_reset(); if (ov == OV_MOD) mod_screen_close(); set_screen(OV_CLOSED); rt_log("menu", "options: closed (F1 / - and +)"); }
/* a mod's session (rt_session.c: online play): the others wouldn't wait, so the game goes on behind the menu. It is only this PC's:
   the game's buttons come from the session, and this PC's players press nothing meanwhile (rt_remotes.c) */
static void menu_session_field(void) {
    if (g_resim) return;
    remotes_session_menu();                         /* (this moment's buttons through the menu's filter) */
    int ask = __atomic_exchange_n(&ov_key, 0, __ATOMIC_SEQ_CST) | ov_combo | combo_anywhere(); ov_combo = 0;
    if (!ask) return;
    if (ov == OV_CLOSED) { options_enter(); set_screen(OV_OPTIONS); rt_log("menu", "options: open, the game goes on"); }
    else if (fade_t() >= 0.6f) options_close();
}
void menu_pause_field(void) {
    static int in_session RT_LOCAL;
    if (session_on()) { in_session = 1; menu_session_field(); return; }
    if (in_session) { in_session = 0; if (ov != OV_CLOSED) options_close(); }
    {   static long at = -2; if (at == -2) { const char *e = getenv("RT_OPTIONS_AT"); at = e ? atol(e) : -1; }   /* testing: open it at that frame */
        if (at >= 0 && (long)g_frames_presented >= at) { at = -1; menu_options_key(); } }
    int key = __atomic_exchange_n(&ov_key, 0, __ATOMIC_SEQ_CST), combo = ov_combo | combo_anywhere(); ov_combo = 0;
    if ((key || combo) && !pause_wanted && ov == OV_CLOSED) {
        if (g_det || !gx_pause_supported()) { static int said; if (!said++) rt_log("menu", "options: not here (%s)", g_det ? "a deterministic run" : "no OpenGL"); return; }
        pause_wanted = 1; gx_pause_request();             /* (the next frame shown stays up under the menu) */
    }
    if (!pause_wanted || !gx_pause_ready()) return;
    pause_wanted = 0;
    gxt_sync();                                         /* (everything the game issued drawn: the renderer is idle) */
    options_open();
    uint64_t t0 = rt_now_ns(), next_draw = 0;
    const char *script = getenv("RT_OPTIONS_SCRIPT");     /* testing: "seconds:mask:ms,..." pressed after it opened (wall clock) */
    while (ov != OV_CLOSED) {
        uint64_t now = rt_now_ns();
        if (script) {
            double t = (now - t0) / 1e9, at, ms; unsigned m; ov_test_btn = 0;
            for (const char *p = script; p && sscanf(p, "%lf:%x:%lf", &at, &m, &ms) == 3; p = strchr(p, ',') ? strchr(p, ',') + 1 : NULL)
                if (t >= at && t < at + ms / 1000) ov_test_btn |= m;
        }
        if (!plat_pump()) plat_quit("the window was closed");
        input_field();                                  /* (this moment's buttons: rt_input.c) */
        ios_update();                                   /* (player 1's: the menu's filter; the Wii Remotes kept connected) */
        int again = __atomic_exchange_n(&ov_key, 0, __ATOMIC_SEQ_CST) | ov_combo | combo_anywhere(); ov_combo = 0;
        if (again && fade_t() >= 0.6f) {                /* F1 or - and + again: as Cancel */
            options_close(); }
        if (now >= next_draw) { gx_pause_repaint(); next_draw = now + PAUSE_REPAINT_NS; }
        plat_idle_wait(PAUSE_INPUT_NS);
    }
    gx_pause_end(); ov_test_btn = 0;
    uint64_t paused = rt_now_ns() - t0;
    rt_clock_pause(paused);
    rt_log("menu", "options: the game goes on (paused %.1f s)", paused / 1e9);
}

/* ================================================================== drawing */
static uint32_t with_alpha(uint32_t rgb, float a) { int v = (int)(a * 255); if (v < 0) v = 0; if (v > 255) v = 255; return (rgb & 0xFFFFFF00u) | (uint32_t)v; }
/* ---- Controls screen (Options > Controls) ----
   The four player slots: each one's lights, its controller (the keyboard, the keyboard with a
   controller, a controller, a Wii Remote, or none - Left/Right changes it, swapping with the slot
   that had that controller; rt_remotes.c keeps the choice) and whether it's connected. "Pair Wii
   Remotes" looks for remotes whose red SYNC button was pressed and pairs them with the PC for good
   (plat_wm_pair); a newly paired remote takes the first free slot. 2 on a remote's slot forgets it
   (asks first). "Change Buttons" opens the page with what each key and controller button does. */
enum { CR_ROWS = RT_PLAYERS, CR_PAIR = RT_PLAYERS, CR_BIND, CR_LAST = CR_BIND };
static int ctl_sel, ctl_confirm = -1, ctl_pairing;
static int bind_open, bind_sel, bind_col; static double bind_t0;   /* the Change Buttons page: its row, its column (BIND_KEYBOARD / BIND_PAD) */
static void controls_reset(void) { ctl_sel = 0; ctl_confirm = -1; bind_open = 0; bind_capture(-1); if (ctl_pairing) { plat_wm_pair(0); ctl_pairing = 0; } }
/* ---- Change Buttons (rt_bind.c) ---- */
#define BIND_WAIT_S 5.0                                     /* how long it waits for the key or button */
enum { BR_DEFAULTS = ACT_COUNT, BR_ROWS };
static int bind_input(uint32_t pressed) {                   /* returns 1 when the page closes */
    if (bind_capturing() >= 0 || bind_t0) {                 /* waiting for one */
        int c = bind_captured();
        if (c) bind_set(bind_col, bind_sel, bind_col == BIND_KEYBOARD ? c : c - 1);
        if (c || now_s() - bind_t0 > BIND_WAIT_S) { bind_capture(-1); bind_t0 = 0; }
        return 0;
    }
    if (pressed & NAV_UP) bind_sel = (bind_sel + BR_ROWS - 1) % BR_ROWS;
    if (pressed & NAV_DOWN) bind_sel = (bind_sel + 1) % BR_ROWS;
    if (pressed & (NAV_LEFT | NAV_RIGHT)) bind_col = !bind_col;
    if (pressed & (B_2 | B_A)) {
        if (bind_sel == BR_DEFAULTS) bind_defaults(bind_col);
        else { bind_capture(bind_col); bind_t0 = now_s(); }
    }
    return (pressed & (B_1 | B_B)) != 0;
}
static void bind_draw(float a) {
    const uint32_t WHITE = 0xFFFFFFFFu, GOLD = 0xFFC830FFu, GREY = 0xA0A8B8FFu;
    float x = 40, y = 92, w = 560, rh = 20, size = 16, col[2] = {x + 170, x + 300}, colw[2] = {124, 252};
    double pulse = 0.5 + 0.5 * sin(now_s() * 5.0);
    gtext(x + 18, y + 8, 18, "Action", with_alpha(GOLD, a));
    gtext(col[0], y + 8, 18, "Keyboard", with_alpha(GOLD, a));
    gtext(col[1], y + 8, 18, "Controller", with_alpha(GOLD, a));
    float ry = y + 34;
    for (int i = 0; i < BR_ROWS; i++, ry += rh) {
        if (i == BR_DEFAULTS) ry += 6;
        gtext(x + 18, ry, size, i == BR_DEFAULTS ? "Default buttons" : bind_action_name(i), with_alpha(WHITE, a));
        for (int c = 0; c < 2; c++) {
            int sel = i == bind_sel && c == bind_col, waits = sel && bind_t0;
            if (sel) ui_rect(col[c] - 6, ry - 2, colw[c], rh - 1, with_alpha(0xFFC83000u, a * (0.3f + 0.2f * (float)pulse)));
            char t[96];
            if (waits) snprintf(t, sizeof t, c == BIND_KEYBOARD ? "Press a key..." : "Press a button...");
            else if (i == BR_DEFAULTS) snprintf(t, sizeof t, "Reset");
            else bind_text(c, i, t, sizeof t);
            float s = size; while (s > 9 && gtext_width(t, s) > colw[c] - 10) s -= 0.5f;   /* (a long list: smaller) */
            gtext(col[c], ry + (size - s) / 2, s, t, with_alpha(waits ? GOLD : sel ? WHITE : GREY, a));
        }
    }
    gtext_centered(320, 456, 20, bind_t0 ? "Press the new key or button" : bind_sel == BR_DEFAULTS ? "2: Reset   1: Back" : "2: Change   Left/Right: Keyboard / Controller   1: Back", with_alpha(WHITE, a));
}
/* the next (dir +1) or previous (-1) controller for slot s */
#define CTL_CHOICES 48
static void controls_cycle(int s, int dir) {
    int kinds[CTL_CHOICES]; uint64_t addrs[CTL_CHOICES];
    int n = remotes_choices(kinds, addrs, CTL_CHOICES);
    int kind, conn, player; uint64_t addr;
    remotes_slot_info(s, &kind, &addr, &conn, &player);
    int cur = 0;
    for (int i = 0; i < n; i++) if (kinds[i] == kind && (kind == REMOTES_NONE || addrs[i] == addr)) cur = i;
    for (int step = 1; step < n; step++) {
        int i = ((cur + dir * step) % n + n) % n;
        if (remotes_assign(s, kinds[i], addrs[i])) { rt_log("menu", "controls: player slot %d -> choice %d/%d", s + 1, i, n); return; }
    }
}
/* returns 1 when the screen closes */
static int controls_input(uint32_t pressed) {
    if (bind_open) { if (bind_input(pressed)) bind_open = 0; return 0; }
    if (ctl_confirm >= 0) {                                 /* "Forget this Wii Remote?" */
        if (pressed & (B_2 | B_A)) { remotes_forget(ctl_confirm); ctl_confirm = -1; }
        else if (pressed & (B_1 | B_B)) ctl_confirm = -1;
        return 0;
    }
    if (pressed & NAV_UP) ctl_sel = ctl_sel == 0 ? CR_LAST : ctl_sel - 1;
    if (pressed & NAV_DOWN) ctl_sel = ctl_sel == CR_LAST ? 0 : ctl_sel + 1;
    if (ctl_sel < CR_ROWS && (pressed & (NAV_LEFT | NAV_RIGHT))) controls_cycle(ctl_sel, (pressed & NAV_LEFT) ? -1 : 1);
    if (pressed & (B_2 | B_A)) {
        if (ctl_sel == CR_PAIR) {
            if (!plat_wm_pair_supported()) return 0;
            ctl_pairing = !ctl_pairing; plat_wm_pair(ctl_pairing);
            rt_log("menu", "controls: pairing %s", ctl_pairing ? "on" : "off");
        } else if (ctl_sel == CR_BIND) { bind_open = 1; bind_sel = 0; bind_t0 = 0; }
        else {
            int kind, conn, player; uint64_t addr;
            remotes_slot_info(ctl_sel, &kind, &addr, &conn, &player);
            if (kind == REMOTES_REMOTE) ctl_confirm = ctl_sel;
        }
    }
    if (pressed & (B_1 | B_B)) { controls_reset(); return 1; }
    return 0;
}
static void addr_str(uint64_t a, char *s) {
    sprintf(s, "%02X:%02X:%02X:%02X:%02X:%02X", (unsigned)(a >> 40) & 0xFF, (unsigned)(a >> 32) & 0xFF, (unsigned)(a >> 24) & 0xFF,
            (unsigned)(a >> 16) & 0xFF, (unsigned)(a >> 8) & 0xFF, (unsigned)a & 0xFF);
}
static int ctl_bg RT_LOCAL; static int ctl_bg_tried RT_LOCAL;
static void controls_draw(float a) {
    if (!ctl_bg_tried) {
        ctl_bg_tried = 1;
        char p[1200]; int w, h;
        snprintf(p, sizeof p, "%s/ui/%s", g_root, rt_widescreen() ? "controls_bg_169.png" : "controls_bg_43.png");
        uint32_t *px = ui_load_png(p, &w, &h);
        if (px) { ctl_bg = ui_register_texture(px, w, h); free(px); }
        else rt_log("menu", "controls: no background %s", p);
    }
    float fx = rt_widescreen() ? -320.0f / 3 : 0, fw = rt_widescreen() ? 640 + 640.0f / 3 : 640;   /* whole picture */
    if (ctl_bg) ui_image(ctl_bg, fx, 0, fw, 480, 0, 0, 1, 1, with_alpha(0xFFFFFFFFu, a));
    else ui_rect(fx, 0, fw, 480, with_alpha(0x6EC8F0FFu, a));
    ui_rect(fx, 22, fw, 56, with_alpha(0x10182800u, a * 0.55f));          /* title band */
    gtext_centered(320, 32, 34, "Controls", with_alpha(0xFFFFFFFFu, a));
    const uint32_t WHITE = 0xFFFFFFFFu, GOLD = 0xFFC830FFu, GREEN = 0x80FF80FFu, GREY = 0xA0A8B8FFu;
    float x = 40, y = 92, w = 560, h = 360;
    ui_rect(x - 3, y - 3, w + 6, h + 6, with_alpha(0xF0C03000u, a));
    ui_rect(x, y, w, h, with_alpha(0x101828D8u, a * 0.85f));
    if (bind_open) { bind_draw(a); return; }
    gtext(x + 18, y + 8, 22, "Players", with_alpha(GOLD, a));
    float ry = y + 38, rh = 25, size = 19;
    double pulse = 0.5 + 0.5 * sin(now_s() * 5.0);
    for (int i = 0; i < CR_ROWS; i++, ry += rh) {
        int kind, conn, player; uint64_t addr;
        remotes_slot_info(i, &kind, &addr, &conn, &player);
        int sel = i == ctl_sel;
        if (sel) ui_rect(x + 8, ry - 3, w - 16, rh - 1, with_alpha(0xFFC83000u, a * (0.25f + 0.15f * (float)pulse)));
        char t[64];
        int shown = conn && player >= 0 ? player : i;      /* the game's player number once it's in */
        snprintf(t, sizeof t, "Player %d", shown + 1);
        gtext(x + 22, ry, size, t, with_alpha(conn ? WHITE : GREY, a));
        uint8_t l = remotes_lights_for(shown);              /* its lights */
        for (int k = 0; k < 4; k++) {
            float lx = x + 122 + k * 15, ly = ry + 6;
            ui_rect(lx, ly, 10, 8, with_alpha(0x000000FFu, a * 0.6f));
            if (l & (1 << k)) ui_rect(lx + 1, ly + 1, 8, 6, with_alpha((kind == REMOTES_REMOTE || kind == REMOTES_PAD) && conn ? 0x40C8FFFFu : 0x406080FFu, a));
        }
        if (ctl_confirm == i) { gtext(x + 200, ry, size, "Forget this Wii Remote?  2: Yes   1: No", with_alpha(GOLD, a)); continue; }
        float dx = x + 206;
        if (sel) { gtext(x + 192, ry, size, "<", with_alpha(GOLD, a)); }
        char dev[80];
        snprintf(dev, sizeof dev, "%s%s%s", kind == REMOTES_KEYBOARD ? "Keyboard" : kind == REMOTES_REMOTE ? "Wii Remote" : kind == REMOTES_PAD ? remotes_pad_name(addr) : "None",
                 kind == REMOTES_KEYBOARD && addr ? " + " : "", kind == REMOTES_KEYBOARD && addr ? remotes_pad_name(addr) : "");
        float ds = size; while (ds > 11 && gtext_width(dev, ds) > 236) ds -= 0.5f;   /* (a controller's long name: smaller) */
        gtext(dx, ry + (size - ds) / 2, ds, dev, with_alpha(kind == REMOTES_NONE ? GREY : WHITE, a));
        float ex = dx + gtext_width(dev, ds);
        if (kind == REMOTES_REMOTE && addr) { addr_str(addr, t); gtext(ex + 8, ry + 3, 14, t, with_alpha(GREY, a)); ex += 8 + gtext_width(t, 14); }
        if (sel) gtext(ex + 6, ry, size, ">", with_alpha(GOLD, a));
        if (kind == REMOTES_REMOTE || kind == REMOTES_PAD) {
            const char *st = conn ? "Connected" : "Not connected";
            gtext(x + w - 22 - gtext_width(st, 16), ry + 2, 16, st, with_alpha(conn ? GREEN : GREY, a));
        }
    }
    /* Pair Wii Remotes */
    float by = ry + 6, bw = 260, bx = 320 - bw / 2;
    int on = ctl_sel == CR_PAIR;
    ui_rect(bx - 2, by - 2, bw + 4, 30, with_alpha(on ? 0xFFC830FFu : 0x506078FFu, a));
    ui_rect(bx, by, bw, 26, with_alpha(ctl_pairing ? 0x206030FFu : 0x203048FFu, a));
    gtext_centered(320, by + 3, 20, ctl_pairing ? "Stop Pairing" : "Pair Wii Remotes", with_alpha(WHITE, a));
    char msg[200] = "";
    if (!plat_wm_pair_supported()) snprintf(msg, sizeof msg, "Pairing needs this PC's Bluetooth (Windows)");
    else if (ctl_pairing) { int st = plat_wm_pair_state(msg, sizeof msg); if (!msg[0]) snprintf(msg, sizeof msg, st ? "Looking for Wii Remotes..." : "Starting..."); }
    else snprintf(msg, sizeof msg, "Pair once with the red SYNC button; after that any button reconnects");
    gtext_centered(320, by + 34, 15, msg, with_alpha(ctl_pairing ? GOLD : GREY, a));
    uint64_t un[8]; int nun = remotes_unassigned(un, 8);
    if (nun) {
        char u[120]; snprintf(u, sizeof u, "%d connected controller%s not in a player slot - choose with Left/Right", nun, nun > 1 ? "s" : "");
        gtext_centered(320, by + 54, 15, u, with_alpha(GOLD, a));
    }
    float ky = by + 82; on = ctl_sel == CR_BIND;            /* Change Buttons */
    ui_rect(bx - 2, ky - 2, bw + 4, 30, with_alpha(on ? 0xFFC830FFu : 0x506078FFu, a));
    ui_rect(bx, ky, bw, 26, with_alpha(0x203048FFu, a));
    gtext_centered(320, ky + 3, 20, "Change Buttons", with_alpha(WHITE, a));
    for (int d = 0; d < 2; d++) {                           /* the main ones, as they are now */
        char k[220] = "", v[48]; static const int show[] = {ACT_JUMP, ACT_RUN, ACT_SHAKE, ACT_PLUS, ACT_MINUS, ACT_HOME}; static const char *const nm[] = {"jump (2)", "run (1)", "shake", "+", "-", "HOME"};
        for (size_t i = 0; i < sizeof show / sizeof *show; i++) { bind_text(d, show[i], v, sizeof v); size_t l = strlen(k); snprintf(k + l, sizeof k - l, "%s%s %s", i ? "   " : d ? "Controller:  " : "Keyboard:  ", v, nm[i]); }
        float s = 14; while (s > 9 && gtext_width(k, s) > w - 24) s -= 0.5f;
        gtext_centered(320, y + h - 42 + d * 18, s, k, with_alpha(GREY, a));
    }
    const char *hint = ctl_confirm >= 0 ? "2: Yes   1: No" : ctl_sel >= CR_ROWS ? "2: Select   1: Back" : "Left/Right: Change   2: Forget   1: Back";
    gtext_centered(320, 456, 20, hint, with_alpha(WHITE, a));
}
/* ================================================================== the update screen
 * After "hold the Wii Remote sideways" the boot waits here (rt_update.c holds the title back).
 * It is that screen's own layout again (rt_bootscreen.c): the game's fader fades it back in, its
 * picture box and "2" button are hidden, and its text box is the headline - what is going on, in
 * the game's font, in the panel's top third (rt_bootscreen.c UPD_TEXT_Y). Drawn here, over it,
 * in three places that every state uses the same way, top to bottom:
 *   the content, under the headline: the spinner, the download bar, the question's details;
 *   Yes / No under that, when there is a question;
 *   the footer, where the "2" button was: a button that isn't on screen (left: 1 skips a download,
 *   2 updates after all), "Current version X" (right). Yes / No and the changelog's scrolling
 *   (Up / Down) need no hint.
 * A newer version asks "Update to version X?" - Yes (2 on Yes, the default) downloads it and
 * restarts, No (2 on No, or 1) starts the game as it is (rt_update.c remembers it). The result
 * stays up a moment; 1/B skips a download. Times are wall-clock.
 * Where things go: the layout is 608 x 456 units round the screen's middle, y up; this overlay
 * is 640 x 480 - the same scale (480 / 456) both ways, so a layout point (x, y) is
 * (320 + x * k, 240 - y * k) here. */
#define LK (480.0f / 456.0f)
static float lx(float x) { return 320 + x * LK; }
static float ly(float y) { return 240 - y * LK; }
#define UPD_CONTENT_Y   -10.0f                    /* (layout units) the content's middle: under the headline (rt_bootscreen.c UPD_TEXT_Y) */
#define UPD_BUTTONS_Y  -112.0f                    /* Yes / No: under the content */
#define UPD_FOOTER_X    236.0f                    /* the footer: where the "2" button was */
#define UPD_FOOTER_Y   -140.0f                    /* (a little above the "2" button's place: inside the panel's frame) */
#define UPD_TEXT_W      470.0f                    /* (pixels) the widest content line */
#define UPD_FOOTER_SIZE  20.0f                    /* (the plain font: msgfont_load) */
#define UPD_LINE_SIZE    23.0f
#define UPD_LINE_GAP      4.0f
/* what's new (the update list's notes): a window under the headline, scrolled with Up / Down */
#define UPD_LOG_X        86.0f
#define UPD_LOG_Y       146.0f
#define UPD_LOG_W       468.0f
#define UPD_LOG_H       150.0f
#define UPD_LOG_PAD       9.0f
#define UPD_LOG_SIZE     22.0f
#define UPD_LOG_LINE     26.0f                    /* (a line's height) */
#define UPD_LOG_BAR_W     6.0f                    /* the scroll bar, at the right */
#define UPD_LOG_MAX_LINES 160
#define UPD_SIZE_Y      302.0f                    /* "6.0 MB to download, ..." under the window */
#define UPD_BTN_W       150.0f
#define UPD_BTN_H        34.0f
#define UPD_BTN_GAP      30.0f
#define UPD_INPUT_WAIT_S  1.0                     /* a question takes no button this soon (the boot's 2 may still be going) */
#define UPD_STATE_FADE_S  0.25                    /* a state's own things fade in */
enum { UPD_SEL_YES, UPD_SEL_NO };
static const uint32_t UPD_SOFT = 0xF0F4FF00u, UPD_BLUE = 0x46568C00u, UPD_GOLD = 0xF0B42800u, UPD_EDGE = 0x7E8CB000u,
                      UPD_TEXT = 0xFFFFFF00u,     /* the plain font's text: white, with a shadow on the light panel */
                      UPD_SHADOW = 0x10182800u, UPD_LOG_BG = 0xFFFFFF00u, UPD_LOG_TEXT = 0x20202000u;   /* (the changelog: dark on white) */
#define UPD_SHADOW_OFS 1.5f
#define UPD_SHADOW_ALPHA 0.9f
static char upd_main[200];                                 /* the text box's line(s) (rt_bootscreen.c) */
static int upd_sel = UPD_SEL_YES;                          /* the question's choice */
static int upd_scroll;                                     /* what's new: the first line shown */
static int upd_state = -1; static double upd_state_t;      /* the state shown, and since when */
const char *menu_update_text(void) { return upd_main; }
static void black_over(float a) {                          /* over the whole picture (16:9: the sides too), as the game's own fade */
    float fx = rt_widescreen() ? -320.0f / 3 : 0, fw = rt_widescreen() ? 640 + 640.0f / 3 : 640;
    ui_rect(fx, 0, fw, 480, with_alpha(0x00000000u, a));
}
static void update_input(uint32_t pressed) {
    int s = update_status(NULL, 0, NULL, NULL, NULL, NULL, 0);
    if (s != upd_state || now_wall() - upd_state_t < UPD_INPUT_WAIT_S) return;   /* (not drawn yet, or just appeared) */
    switch (s) {
    case UPD_ASK:
        if (pressed & NAV_UP) upd_scroll--;                /* (what's new; kept in range when drawn) */
        if (pressed & NAV_DOWN) upd_scroll++;
        if (pressed & (NAV_LEFT | NAV_RIGHT)) {
            upd_sel = upd_sel == UPD_SEL_YES ? UPD_SEL_NO : UPD_SEL_YES;
            rt_log("update", "update screen: %s chosen (frame %llu)", upd_sel == UPD_SEL_YES ? "Yes" : "No", (unsigned long long)g_frames_presented);
        }
        if (pressed & (B_2 | B_A)) update_answer(upd_sel == UPD_SEL_YES);
        else if (pressed & (B_1 | B_B)) update_answer(0);
        break;
    case UPD_DECLINED: if (pressed & (B_2 | B_A)) update_answer(1); break;
    case UPD_DOWNLOADING: if (pressed & (B_1 | B_B)) update_skip(); break;
    default: break;
    }
}
static void update_spinner(float cx, float cy, float a) {
    double ph = now_wall() * 1.4; int n = 12;
    for (int i = 0; i < n; i++) {
        double ang = (double)i / n * 6.2831853, d = fmod(ph - (double)i / n + 2.0, 1.0);   /* (0 = the leading dot) */
        float x = cx + 22.0f * (float)cos(ang), y = cy + 22.0f * (float)sin(ang), k = (float)(1.0 - d) * 0.85f + 0.15f;
        ui_rect(x - 3.5f, y - 3.5f, 7, 7, with_alpha(UPD_BLUE, a * k));
    }
}
/* white text on the light panel: a dark shadow under it (a = alpha) */
static void update_ptext(float x, float y, float size, const char *t, float a) {
    ptext(x + UPD_SHADOW_OFS, y + UPD_SHADOW_OFS, size, t, with_alpha(UPD_SHADOW, a * UPD_SHADOW_ALPHA));
    ptext(x, y, size, t, with_alpha(UPD_TEXT, a));
}
static void update_text_fit(float y, float size, const char *t, float a) {
    while (size > 10 && ptext_width(t, size) > UPD_TEXT_W) size -= 1;
    update_ptext(320 - ptext_width(t, size) / 2, y, size, t, a);
}
/* text broken into lines of at most w pixels (at spaces; '\n' breaks too): the lines' starts and lengths */
static int update_wrap_lines(const char *t, float size, float w, const char **start, int *len, int max) {
    int n = 0;
    while (*t && n < max) {
        const char *e = t, *fit = t; char buf[512];
        for (;;) {                                         /* (grow word by word while it fits) */
            const char *ne = e; while (*ne == ' ') ne++;
            while (*ne && *ne != ' ' && *ne != '\n') ne++;
            int l = (int)(ne - t); if (l > (int)sizeof buf - 1) l = (int)sizeof buf - 1;
            memcpy(buf, t, (size_t)l); buf[l] = 0;
            if (fit != t && ptext_width(buf, size) > w) break;
            fit = e = ne;
            if (!*e || *e == '\n' || ptext_width(buf, size) > w) break;
        }
        if (fit == t && *t == '\n') { start[n] = t; len[n] = 0; n++; t++; continue; }   /* (an empty line) */
        if (fit == t) fit = t + 1;                         /* (nothing at all: one letter) */
        start[n] = t; len[n] = (int)(fit - t); n++;
        t = fit; while (*t == ' ') t++;
        if (*t == '\n') t++;
    }
    return n;
}
/* a text as up to two centred lines (a longer one is cut with "..."); the first line's top at y.
   The lines drawn */
#define UPD_WRAP_LINES 2
static int update_text_wrap(float y, float size, const char *t, float a) {
    const char *st[UPD_WRAP_LINES + 1]; int ln[UPD_WRAP_LINES + 1];
    int n = update_wrap_lines(t, size, UPD_TEXT_W, st, ln, UPD_WRAP_LINES + 1);
    for (int i = 0; i < n && i < UPD_WRAP_LINES; i++) {
        char buf[512]; int l = ln[i] < (int)sizeof buf - 4 ? ln[i] : (int)sizeof buf - 4;
        memcpy(buf, st[i], (size_t)l); buf[l] = 0;
        if (i == UPD_WRAP_LINES - 1 && n > UPD_WRAP_LINES) strcat(buf, "...");
        update_ptext(320 - ptext_width(buf, size) / 2, y + i * (size + UPD_LINE_GAP), size, buf, a);
    }
    return n < UPD_WRAP_LINES ? n : UPD_WRAP_LINES;
}
/* what's new: the notes in a window, wrapped, from line upd_scroll on, with a scroll bar when
   they don't all fit (Up / Down: update_input) */
static void update_log(const char *notes, float a) {
    static const char *st[UPD_LOG_MAX_LINES]; static int ln[UPD_LOG_MAX_LINES];
    float tw = UPD_LOG_W - 2 * UPD_LOG_PAD - UPD_LOG_BAR_W - UPD_LOG_PAD;
    int n = update_wrap_lines(notes, UPD_LOG_SIZE, tw, st, ln, UPD_LOG_MAX_LINES);
    int vis = (int)((UPD_LOG_H - 2 * UPD_LOG_PAD) / UPD_LOG_LINE), top_max = n > vis ? n - vis : 0;
    if (upd_scroll > top_max) upd_scroll = top_max;
    if (upd_scroll < 0) upd_scroll = 0;
    ui_rect(UPD_LOG_X - 2, UPD_LOG_Y - 2, UPD_LOG_W + 4, UPD_LOG_H + 4, with_alpha(UPD_EDGE, a));
    ui_rect(UPD_LOG_X, UPD_LOG_Y, UPD_LOG_W, UPD_LOG_H, with_alpha(UPD_LOG_BG, a * 0.95f));
    for (int i = 0; i < vis && upd_scroll + i < n; i++) {
        char buf[512]; int k = upd_scroll + i, l = ln[k] < (int)sizeof buf - 1 ? ln[k] : (int)sizeof buf - 1;
        memcpy(buf, st[k], (size_t)l); buf[l] = 0;
        ptext(UPD_LOG_X + UPD_LOG_PAD, UPD_LOG_Y + UPD_LOG_PAD + i * UPD_LOG_LINE, UPD_LOG_SIZE, buf, with_alpha(UPD_LOG_TEXT, a));
    }
    if (top_max) {                                         /* the scroll bar: where the lines shown are */
        float bx = UPD_LOG_X + UPD_LOG_W - UPD_LOG_PAD - UPD_LOG_BAR_W, by = UPD_LOG_Y + UPD_LOG_PAD, bh = UPD_LOG_H - 2 * UPD_LOG_PAD;
        float th = bh * vis / n, ty = by + (bh - th) * upd_scroll / top_max;
        ui_rect(bx, by, UPD_LOG_BAR_W, bh, with_alpha(0xDCDCDC00u, a));
        ui_rect(bx, ty, UPD_LOG_BAR_W, th, with_alpha(0x80808000u, a));
    }
}
static void update_bar(float cy, float f, float a) {        /* the download bar, its middle at cy */
    float w = 280, h = 20, x = 320 - w / 2, y = cy - h / 2;
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    ui_rect(x - 3, y - 3, w + 6, h + 6, with_alpha(UPD_EDGE, a));
    ui_rect(x, y, w, h, with_alpha(0xFFFFFF00u, a));
    ui_rect(x, y, w * f, h, with_alpha(UPD_GOLD, a));
    if (f > 0.01f) ui_rect(x, y + 2, w * f, h * 0.3f, with_alpha(0xFFE49000u, a * 0.7f));   /* (shine) */
}
static void update_button(float cx, float cy, const char *label, int on, float a) {
    float x = cx - UPD_BTN_W / 2, y = cy - UPD_BTN_H / 2;
    double pulse = on ? 0.5 + 0.5 * sin(now_wall() * 5.0) : 0;
    ui_rect(x - 3, y - 3, UPD_BTN_W + 6, UPD_BTN_H + 6, with_alpha(on ? 0xFFFFFF00u : UPD_EDGE, a));
    ui_rect(x, y, UPD_BTN_W, UPD_BTN_H, with_alpha(on ? UPD_GOLD : UPD_BLUE, a * (on ? 0.9f + 0.1f * (float)pulse : 0.85f)));
    float size = 26;
    gtext_centered(cx, cy - size / 2, size, label, with_alpha(UPD_SOFT, on ? a : a * 0.8f));
}
static void update_screen(void) {
    struct { double t0, t_end; } us; update_screen_times(&us.t0, &us.t_end);
    if (!us.t0) return;                                    /* (never shown) */
    double now = now_wall();
    char msg[256], ver[32], line[200]; int64_t got, total; double bps;
    int s = update_status(msg, sizeof msg, &got, &total, &bps, ver, sizeof ver);
    if (update_screen_active()) { font_ensure(); msgfont_load(); }
    static double fd = -1; if (fd < 0) { const char *e = getenv("RT_UPDATE_FADE"); fd = e ? atof(e) : 0.3; if (fd <= 0) fd = 0.3; }
    float a = (float)((now - us.t0 - fd / 2) / (fd / 2)); if (a < 0) a = 0; if (a > 1) a = 1;   /* (in: with the layout's new text, rt_bootscreen.c) */
    float dark = 0;                                        /* out: to black, as the game goes to the title */
    if (us.t_end) { double k = (now - us.t_end) / 0.45; if (k > 1.8) return; if (k >= 1) { black_over(1); return; } dark = (float)k; a = 1 - dark; }   /* (what is drawn here goes too: the game's fade darkens only what is under it) */
    int checking = s == UPD_IDLE || s == UPD_CHECKING || ((s == UPD_LATEST || s == UPD_NO_SERVER) && now - us.t0 < 0.7);
    int shown = checking ? UPD_CHECKING : s == UPD_REFUSED ? UPD_ASK : s;     /* (No: the question fades out as it is) */
    if (shown != upd_state) { upd_state = shown; upd_state_t = now; }
    float as = (float)((now - upd_state_t) / UPD_STATE_FADE_S); if (as > 1) as = 1; as *= a;   /* (this state's own things) */
    float cy = ly(UPD_CONTENT_Y), fy = ly(UPD_FOOTER_Y);
    const char *hint = "";                                 /* the footer's left: what the buttons do now */
    snprintf(line, sizeof line, "Current version %s", rt_version());
    update_ptext(lx(UPD_FOOTER_X) - ptext_width(line, UPD_FOOTER_SIZE), fy, UPD_FOOTER_SIZE, line, a);
    switch (shown) {
    case UPD_CHECKING:
        snprintf(upd_main, sizeof upd_main, "Checking for updates");
        update_spinner(320, cy, a);
        break;
    case UPD_ASK: {                                        /* "Update to X?": what changed on GitHub (the commits), Yes / No */
        snprintf(upd_main, sizeof upd_main, "Update to %s?", ver);
        const char *notes = update_notes();
        char size[96]; snprintf(size, sizeof size, "%d change%s on GitHub - the game rebuilds itself", (int)total, total == 1 ? "" : "s");
        if (notes[0]) {                                    /* what's new in its window, the size under it */
            update_log(notes, as);
            update_text_fit(UPD_SIZE_Y, UPD_FOOTER_SIZE, size, as);
        } else update_text_fit(cy - UPD_LINE_SIZE / 2, UPD_LINE_SIZE, size, as);
        float by = ly(UPD_BUTTONS_Y), off = (UPD_BTN_W + UPD_BTN_GAP) / 2;
        update_button(320 - off, by, "Yes", upd_sel == UPD_SEL_YES, as);
        update_button(320 + off, by, "No", upd_sel == UPD_SEL_NO, as);
        break; }
    case UPD_DECLINED:                                     /* said No before: a moment, 2 updates after all */
        snprintf(upd_main, sizeof upd_main, "%s skipped", ver);
        snprintf(line, sizeof line, "You chose to keep %s", rt_version());
        update_text_fit(cy - UPD_LINE_SIZE / 2, UPD_LINE_SIZE, line, as);
        hint = "2: Update now";
        break;
    case UPD_RESTART:                                      /* Yes: the game closes, the build's window takes over */
        snprintf(upd_main, sizeof upd_main, "%s", msg);
        update_text_wrap(cy - UPD_LINE_SIZE / 2, UPD_LINE_SIZE, "A window gets the new code and rebuilds the game, then starts it again", as);
        update_spinner(320, cy + 2 * (UPD_LINE_SIZE + UPD_LINE_GAP), a);
        break;
    case UPD_DOWNLOADING: case UPD_INSTALLING: {
        snprintf(upd_main, sizeof upd_main, "%s", msg);
        update_bar(cy - 12, s == UPD_DOWNLOADING ? (total > 0 ? (float)((double)got / (double)total) : 0) : 1, a);
        if (s == UPD_DOWNLOADING) {
            char sp[32] = "";
            if (bps >= 1e6) snprintf(sp, sizeof sp, "  -  %.1f MB/s", bps / 1e6); else if (bps > 1) snprintf(sp, sizeof sp, "  -  %.0f KB/s", bps / 1e3);
            snprintf(line, sizeof line, "%.1f of %.1f MB%s", got / 1e6, total / 1e6, sp);
            update_ptext(320 - ptext_width(line, UPD_LINE_SIZE) / 2, cy + 8, UPD_LINE_SIZE, line, a);
            hint = "1: Skip (download it next time)";
        }
        break; }
    case UPD_FAILED: {                                     /* "Update failed: why": the why in the content */
        const char *colon = strstr(msg, ": ");
        if (colon) {
            size_t l = (size_t)(colon - msg); if (l > sizeof upd_main - 1) l = sizeof upd_main - 1;
            memcpy(upd_main, msg, l); upd_main[l] = 0;
            update_text_wrap(cy - UPD_LINE_SIZE / 2, UPD_LINE_SIZE, colon + 2, as);
        } else snprintf(upd_main, sizeof upd_main, "%s", msg);
        break; }
    default:                                               /* the latest, no server, skipped: the headline says it */
        snprintf(upd_main, sizeof upd_main, "%s", s == UPD_SKIPPED ? "Update skipped" : msg);
        break;
    }
    if (hint[0]) update_ptext(lx(-UPD_FOOTER_X), fy, UPD_FOOTER_SIZE, hint, as);
    if (dark > 0) black_over(dark);
}

/* The HOME Menu is a pause screen on the PC (gm_d_boot.c hbm_paused: its Wii Menu / Reset / Wii Remote Settings
   buttons hidden): "Paused" in the middle of the window while it is open. The game thread says so every frame the
   menu draws; the text goes when it has not said so for a few frames. Drawn only: the game never sees it. */
#define HBM_PAUSED_FRAMES   3                       /* frames without the menu: the text goes */
#define HBM_PAUSED_SIZE     56
static volatile uint64_t hbm_paused_at RT_LOCAL;    /* g_frames_presented when the menu last drew (0: never) */
void menu_hbm_paused(void) { hbm_paused_at = g_frames_presented + 1; }
static void hbm_paused_draw(void) {
    const uint64_t at = hbm_paused_at;
    if (!at || g_frames_presented + 1 - at > HBM_PAUSED_FRAMES) return;
    gtext_centered(320, 240 - HBM_PAUSED_SIZE / 2.0f, HBM_PAUSED_SIZE, "Paused", 0xFFFFFFFFu);
}

void menu_draw(void) {
    font_ensure();                                   /* (here: the thread with the GL context) */
    void discord_frame(void); discord_frame();       /* rt_discord.c: Discord rich presence */
    if (!boot_or_update()) mods_draw();              /* (the mods' overlays: under every screen of ours) */
    hbm_paused_draw();
    update_screen();
    if (update_screen_active() || ov == OV_CLOSED) return;
    float t = fade_t();
    if (ov == OV_CONTROLS) { controls_draw(t); return; }
    if (ov == OV_MOD) { const mod_screen *m = ov_mod; if (m) m->draw(m->user, t); return; }
    /* the Options menu over the paused game: the picture dimmed, a title band, the panel */
    float a = t;
    float fx = rt_widescreen() ? -320.0f / 3 : 0, fw = rt_widescreen() ? 640 + 640.0f / 3 : 640;
    ui_rect(fx, 0, fw, 480, with_alpha(0x00000000u, a * 0.55f));
    ui_rect(fx, 22, fw, 56, with_alpha(0x10182800u, a * 0.55f));
    gtext_centered(320, 32, 34, "Options", with_alpha(0xFFFFFFFFu, a));
    float x = 70, y = OPT_PANEL_Y, w = 500, row = OPT_ROW_H, size = OPT_TEXT;
    const int rows = opt_rows();
    float h = OPT_PAD_TOP + row * rows + OPT_BUTTONS_H;
    ui_rect(x - 3, y - 3, w + 6, h + 6, with_alpha(0xF0C03000u, a));
    ui_rect(x, y, w, h, with_alpha(0x101828D8u, a * 0.85f));
    float ty = y + OPT_PAD_TOP;
    for (int i = 0; i < rows; i++) {
        char label[OPT_LABEL], value[64]; option_text(i, label, value);
        int on = i == opt_sel;
        if (on) ui_rect(x + 10, ty - 3, w - 20, row - 2, with_alpha(0xE0402000u, a * 0.9f));
        uint32_t c = with_alpha(0xFFFFFFFFu, a);
        gtext(x + 24, ty, size, label, c);
        char v[80]; snprintf(v, sizeof v, on && i < O_CONTROLS ? "<  %s  >" : "%s", i >= O_CONTROLS ? ">" : value);
        float vw = gtext_width(v, size), vx = x + w - 24 - vw;
        int vol = option_volume(i);
        if (vol >= 0) {                                   /* a slider: the bar left of the value */
            float bx = x + w - 24 - gtext_width("<  100%  >", size) - VOL_BAR_GAP - VOL_BAR_W, byy = ty + (size - VOL_BAR_H) / 2;
            ui_rect(bx - 1, byy - 1, VOL_BAR_W + 2, VOL_BAR_H + 2, with_alpha(0x7E8CB000u, a));
            ui_rect(bx, byy, VOL_BAR_W, VOL_BAR_H, with_alpha(0x202838FFu, a));
            ui_rect(bx, byy, VOL_BAR_W * cur.vol[vol] / VOL_MAX, VOL_BAR_H, with_alpha(0xF0B42800u, a));
        }
        gtext(vx, ty, size, v, c);
        ty += row;
    }
    /* bottom row: Cancel (left), Save / Save & Restart (right) */
    float by = y + h - 44, bw = 200, bh = 34;
    const char *save = needs_restart() ? "Save & Restart" : "Save";
    uint32_t gold = 0xFFC830FFu;
    if (opt_sel == O_CANCEL) ui_rect(x + 14, by - 4, bw, bh, with_alpha(0xE0402000u, a * 0.9f));
    if (opt_sel == O_SAVE) ui_rect(x + w - 14 - bw, by - 4, bw, bh, with_alpha(needs_restart() ? 0xA07010FFu : 0xE04020FFu, a * 0.9f));
    { char vs[40]; snprintf(vs, sizeof vs, "Version %s", rt_version()); gtext(x + w - gtext_width(vs, 14), y + h + 5, 14, vs, with_alpha(0xC8D0E0FFu, a)); }
    gtext_centered(x + 14 + bw / 2, by, 26, "Cancel", with_alpha(0xFFFFFFFFu, a));
    gtext_centered(x + w - 14 - bw / 2, by, needs_restart() ? 23 : 26, save, with_alpha(needs_restart() ? gold : 0xFFFFFFFFu, a));
    gtext_centered(320, 456, 20, opt_sel >= O_CONTROLS ? "2: Choose   1: Back to the game" : "Left/Right: Change   1: Back to the game   F1: Close", with_alpha(0xFFFFFFFFu, a));
}

/* ---- what a mod's screen draws with (mod_api.h) ---- */
static void mod_picture_edges(float *l, float *r) { float side = rt_widescreen() ? 320.0f / 3 : 0; if (l) *l = -side; if (r) *r = 640 + side; }
static int mod_load_png(const char *path, int *w, int *h) {
    int pw = 0, ph = 0; uint32_t *px = ui_load_png(path, &pw, &ph); if (!px) return 0;
    int id = ui_register_texture(px, pw, ph); free(px);
    if (w) *w = pw;
    if (h) *h = ph;
    return id;
}
static void mod_image_part(int id, float x, float y, float w, float h, float u0, float v0, float u1, float v1, uint32_t tint) { if (id) ui_image(id, x, y, w, h, u0, v0, u1, v1, tint); }
static void mod_image(int id, float x, float y, float w, float h, uint32_t tint) { if (id) ui_image(id, x, y, w, h, 0, 0, 1, 1, tint); }
void menu_mod_host(mod_host *h) {
    h->picture_edges = mod_picture_edges; h->rect = ui_rect; h->text = gtext; h->text_width = gtext_width;
    h->load_png = mod_load_png; h->image = mod_image;
    h->plain_text = ptext; h->plain_text_width = ptext_width;
    h->make_image = ui_register_pixels; h->drop_image = ui_drop_texture; h->image_part = mod_image_part;
}
