/* rt_gxgl.inc - OpenGL 3.3 backend for the GX renderer (included at the end of rt_gxrender.c).
 *
 * Shared with the software renderer: vertex decode, transform, lighting and texgen (CPU),
 * texture decoding + cache, EFB copy encoders. On the GPU: rasterization, TEV (one generated
 * GLSL program per TEV configuration, integer math mirroring the software path exactly),
 * alpha test, depth, blending, culling, scissor, EFB clears. The EFB is an offscreen
 * framebuffer (640x528, top row = EFB row 0 is at the top after a y flip in the vertex
 * transform); EFB copies read back only the copied rectangle. */
#include "rt_gl.h"
#include "rt_hdtex.h"

#define RT_GL_DEF(ret, name, args) PFN_##name name;
RT_GL_FUNCS(RT_GL_DEF)
#undef RT_GL_DEF

static GLuint gl_fbo, gl_color, gl_depth, tw_fbo, tw_color, tw_depth, gl_vao, gl_vbo, gl_ibo, gl_samplers[3][3][2], gl_samplers_hd[3][3];
static int gl_scale = 1;                 /* internal resolution multiplier (settings.ini render_scale) */
#define SW (EFB_W * gl_scale)
#define SH (EFB_H * gl_scale)
#define GL_VBO_SIZE (32u << 20)         /* the vertex and index ring buffers (ring_write) */
#define GL_IBO_SIZE (8u << 20)
static uint32_t efb_rb[EFB_W * EFB_H];    /* readback staging in EFB layout (0xAARRGGBB) */

static void GLAPIENTRY no_draw(GLenum m, GLsizei n, GLenum t, const void *i) { (void)m; (void)n; (void)t; (void)i; }
static void GLAPIENTRY no_draw_bv(GLenum m, GLsizei n, GLenum t, const void *i, GLint b) { (void)m; (void)n; (void)t; (void)i; (void)b; }
static void GLAPIENTRY no_arrays(GLenum m, GLint f, GLsizei n) { (void)m; (void)f; (void)n; }
static void GLAPIENTRY no_blit(GLint a, GLint b, GLint c, GLint d, GLint e, GLint f, GLint g, GLint h, GLbitfield m, GLenum x) { (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; (void)h; (void)m; (void)x; }
static void GLAPIENTRY no_clear(GLbitfield m) { (void)m; }
static int gl_load(void) {
#define RT_GL_LOAD(ret, name, args) name = (PFN_##name)plat_gl_proc(#name); if (!name) { rt_log("gl", "missing %s", #name); return 0; }
    RT_GL_FUNCS(RT_GL_LOAD)
#undef RT_GL_LOAD
    if (rt_env_on("RT_GL_NODRAW")) { glDrawElements = no_draw; glDrawElementsBaseVertex = no_draw_bv; glDrawArrays = no_arrays; glBlitFramebuffer = no_blit; glClear = no_clear; }   /* (testing: the render thread's own cost without a GPU to draw) */
    return 1;
}

/* ------------------------------------------------------------------ shader generation */
#define LT_COUNT_MASK 7               /* tevkey.nind: the indirect stage count ... */
#define LT_KEY_SHIFT 8                /* ... and per indirect map a 4-bit lt_key (0: not EGG's normal map at the internal resolution) */
#define LT_KEY_BITS 4
#define LT_KEY_MASK 15
#define LT_WRAP_MODES 3               /* GX wrap: clamp, repeat, mirror */
typedef struct {
    uint32_t nst;                 /* stage count | ntex << 8 */
    uint32_t c[16], a[16];        /* TEV color/alpha combiner registers */
    uint8_t texen[16], coord[16], chan[16];
    uint32_t ksel[8];             /* konst selects + swap tables */
    uint32_t acmp;                /* alpha compare functions/op (refs are uniforms) */
    uint32_t nind, iref, ss0, ss1; /* indirect stages: count (bits 0-2; per indirect map i, bits 8 + 4i: lt_key), map/coord refs, coordinate scales */
    uint32_t ind[16];             /* per TEV stage indirect command (BP 0x10+n) */
} tevkey;

/* uniform values of one draw (compared bytewise, so always memset before filling) */
typedef struct { GLint regs[16], kon[16], aref[2], cs[16], im[24], inddim[8], mapdim[32], lts[1]; } gluni;

/* a program on the GPU, and the uniform values it holds. Several TEV configurations often come down
   to the same shader source (a third of them are different, as a rule): they share one */
typedef struct glprog { uint64_t src; gluni ucache; int ucache_ok; GLuint prog; GLint u_reg, u_konst, u_aref, u_indmtx, u_cscale, u_mapdim, u_inddim, u_lts, u_key, u_reg8, u_konst8;
                        struct glprog *shared; GLint *ukey; uint32_t slot; int flt; } glprog;   /* (shared, ukey, slot: drawn with the uber shader - see uber_get) */
#define NPROG 4096
static struct { tevkey key; glprog *prog; } progs[NPROG];   /* configuration -> program (NULL: free) */
static glprog *progobj[NPROG]; static int nprogobj;
static GLuint gl_bound_prog;           /* program currently bound with glUseProgram */
static int nprogs;

static const char *VS =
    "#version 330 core\n"
    "layout(location=0) in vec4 aPos; layout(location=1) in vec4 aC0; layout(location=2) in vec4 aC1;\n"
    "layout(location=3) in vec3 aT0; layout(location=4) in vec3 aT1; layout(location=5) in vec3 aT2; layout(location=6) in vec3 aT3;\n"
    "layout(location=7) in vec3 aT4; layout(location=8) in vec3 aT5; layout(location=9) in vec3 aT6; layout(location=10) in vec3 aT7;\n"
    "out vec4 vC0; out vec4 vC1; out vec3 vT[8];\n"
    "void main() { gl_Position = aPos; vC0 = aC0; vC1 = aC1;\n"
    "  vT[0] = aT0; vT[1] = aT1; vT[2] = aT2; vT[3] = aT3; vT[4] = aT4; vT[5] = aT5; vT[6] = aT6; vT[7] = aT7; }\n";

typedef struct { char *s; size_t n, cap; } sbuf;
static void sb(sbuf *b, const char *fmt, ...) {          /* (any length: written straight into the buffer) */
    va_list ap, ap2; va_start(ap, fmt); va_copy(ap2, ap);
    int n = vsnprintf(NULL, 0, fmt, ap); va_end(ap);
    if (n < 0) { va_end(ap2); return; }
    if (b->n + (size_t)n + 1 > b->cap) { b->cap = (b->cap + (size_t)n + 1) * 2; b->s = realloc(b->s, b->cap); }
    vsnprintf(b->s + b->n, (size_t)n + 1, fmt, ap2); va_end(ap2); b->n += (size_t)n;
}

static const char *ccin(int sel) {          /* color combiner inputs (ivec3) */
    static const char *t[16] = {"R[0].rgb", "ivec3(R[0].a)", "R[1].rgb", "ivec3(R[1].a)", "R[2].rgb", "ivec3(R[2].a)",
                                "R[3].rgb", "ivec3(R[3].a)", "tex.rgb", "ivec3(tex.a)", "ras.rgb", "ivec3(ras.a)",
                                "ivec3(255)", "ivec3(128)", "kc.rgb", "ivec3(0)"};
    return t[sel & 15];
}
static const char *acin(int sel) {
    static const char *t[8] = {"R[0].a", "R[1].a", "R[2].a", "R[3].a", "tex.a", "ras.a", "ka", "0"};
    return t[sel & 7];
}
static void konst_expr(char *out, size_t n, int sel, int alpha) {
    static const int v[8] = {255, 223, 191, 159, 128, 96, 64, 32};
    static const char comp[4] = {'r', 'g', 'b', 'a'};
    if (sel < 8) { snprintf(out, n, alpha ? "%d" : "ivec4(%d)", v[sel]); return; }
    if (!alpha && sel >= 0x0C && sel <= 0x0F) { snprintf(out, n, "uKonst[%d]", sel - 0x0C); return; }
    if (sel < 0x10) { snprintf(out, n, alpha ? "0" : "ivec4(0)"); return; }
    int k = sel & 3, c = (sel - 0x10) >> 2;
    snprintf(out, n, alpha ? "uKonst[%d].%c" : "ivec4(uKonst[%d].%c)", k, comp[c]);
}
static const char *cmpexpr(int f) {          /* alpha compare against ref (%s placeholders filled by caller) */
    static const char *t[8] = {"false", "(a < %s)", "(a == %s)", "(a <= %s)", "(a > %s)", "(a != %s)", "(a >= %s)", "true"};
    return t[f & 7];
}

static GLuint gl_compile(GLenum type, const char *src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL); glCompileShader(s);
    GLint ok = 0; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[2048]; glGetShaderInfoLog(s, sizeof log, NULL, log); rt_log("gl", "shader compile failed:\n%s\n%s", log, src); }
    return s;
}

/* ---- shader cache (game/shadercache.bin): linked programs saved as driver binaries, so a TEV
   configuration is compiled once ever instead of causing a hitch the first time it shows up in
   each session. Keyed by a hash of the generated shader sources; dropped when the driver
   changes. Needs GL_ARB_get_program_binary (optional). */
typedef void (GLAPIENTRY *PFN_glProgramBinary_)(GLuint, GLenum, const void *, GLsizei);
typedef void (GLAPIENTRY *PFN_glGetProgramBinary_)(GLuint, GLsizei, GLsizei *, GLenum *, void *);
typedef void (GLAPIENTRY *PFN_glProgramParameteri_)(GLuint, GLenum, GLint);
static PFN_glProgramBinary_ p_glProgramBinary; static PFN_glGetProgramBinary_ p_glGetProgramBinary; static PFN_glProgramParameteri_ p_glProgramParameteri;
typedef struct { uint64_t h; uint32_t fmt, len; uint8_t *data; } pcent;
static pcent *pcache; static int npcache, cappcache, pcache_state;   /* state: 0 not loaded, 1 on, -1 off */
static char pcache_path[1200];
static uint64_t pcache_driver;
static uint64_t fnv64(const char *s, uint64_t h) { for (; *s; s++) h = (h ^ (uint8_t)*s) * 0x100000001B3ull; return h; }
static void pcache_load(void) {
    pcache_state = -1;
    p_glProgramBinary = (PFN_glProgramBinary_)plat_gl_proc("glProgramBinary");
    p_glGetProgramBinary = (PFN_glGetProgramBinary_)plat_gl_proc("glGetProgramBinary");
    p_glProgramParameteri = (PFN_glProgramParameteri_)plat_gl_proc("glProgramParameteri");
    if (!p_glProgramBinary || !p_glGetProgramBinary || !p_glProgramParameteri || rt_env_on("RT_NOSHADERCACHE")) return;
    pcache_driver = fnv64((const char *)glGetString(GL_RENDERER), fnv64((const char *)glGetString(GL_VERSION), 0xCBF29CE484222325ull));
    snprintf(pcache_path, sizeof pcache_path, "%s/shadercache.bin", g_root);
    pcache_state = 1;
    FILE *f = fopen(pcache_path, "rb");
    if (!f) return;
    char magic[8]; uint64_t drv;
    if (fread(magic, 1, 8, f) == 8 && !memcmp(magic, "NSPCACH2", 8) && fread(&drv, 8, 1, f) == 1 && drv == pcache_driver) {
        for (;;) {
            pcent e; if (fread(&e.h, 8, 1, f) != 1 || fread(&e.fmt, 4, 1, f) != 1 || fread(&e.len, 4, 1, f) != 1 || e.len > (16u << 20)) break;
            e.data = malloc(e.len); if (fread(e.data, 1, e.len, f) != e.len) { free(e.data); break; }
            if (npcache == cappcache) { cappcache = cappcache ? cappcache * 2 : 256; pcache = realloc(pcache, sizeof *pcache * cappcache); }
            pcache[npcache++] = e;
        }
        rt_log("gl", "shader cache: %d programs", npcache);
    } else { fclose(f); f = NULL; remove(pcache_path); rt_log("gl", "shader cache: new (driver changed or first run)"); }
    if (f) fclose(f);
}
/* (the shader precompiler's thread adds entries too: pcache / the file under this lock) */
static volatile char pc_lock_;
static void pc_lock(void) { while (__atomic_test_and_set(&pc_lock_, __ATOMIC_ACQUIRE)) { } }
static void pc_unlock(void) { __atomic_clear(&pc_lock_, __ATOMIC_RELEASE); }
static int pcache_has(uint64_t h) {
    pc_lock(); int f = 0; for (int i = 0; i < npcache && !f; i++) f = pcache[i].h == h; pc_unlock(); return f;
}
static GLuint pcache_get(uint64_t h) {
    pc_lock();
    pcent e = {0}; int found = 0;
    for (int i = 0; i < npcache; i++) if (pcache[i].h == h) { e = pcache[i]; found = 1; break; }
    pc_unlock();
    if (found) {
        GLuint pr = glCreateProgram();
        p_glProgramBinary(pr, e.fmt, e.data, (GLsizei)e.len);
        GLint ok = 0; glGetProgramiv(pr, GL_LINK_STATUS, &ok);
        if (ok) return pr;
        glDeleteProgram(pr); return 0;                       /* (rejected by the driver: compile again) */
    }
    return 0;
}
static void pcache_put(uint64_t h, GLuint pr) {
    GLint len = 0; glGetProgramiv(pr, 0x8741 /* GL_PROGRAM_BINARY_LENGTH */, &len);
    if (len <= 0 || len > (16 << 20)) return;
    pcent e; e.h = h; e.data = malloc((size_t)len); GLsizei got = 0; GLenum fmt = 0;
    p_glGetProgramBinary(pr, len, &got, &fmt, e.data);
    if (got <= 0) { free(e.data); while (glGetError()) {} return; }
    e.fmt = fmt; e.len = (uint32_t)got;
    pc_lock();
    for (int i = 0; i < npcache; i++) if (pcache[i].h == h) { pc_unlock(); free(e.data); return; }   /* (the other thread was first) */
    if (npcache == cappcache) { cappcache = cappcache ? cappcache * 2 : 256; pcache = realloc(pcache, sizeof *pcache * cappcache); }
    pcache[npcache++] = e;
    pc_unlock();
    uint8_t head[16], *rec = malloc(16 + (size_t)e.len); if (!rec) return;
    memcpy(head, "NSPCACH2", 8); memcpy(head + 8, &pcache_driver, 8);
    memcpy(rec, &e.h, 8); memcpy(rec + 8, &e.fmt, 4); memcpy(rec + 12, &e.len, 4); memcpy(rec + 16, e.data, e.len);
    plat_file_append(pcache_path, head, sizeof head, rec, 16 + (size_t)e.len);   /* (on a thread of its own: not in the middle of a frame) */
}

/* the fragment shader for a TEV configuration (depends on the key only: the background
   precompiler builds the same source) */
static void tev_fs_coords(sbuf *out, const tevkey *k, int nind, int ntexk) {
    /* texture coordinates in fixed point (1/128 texel of the coordinate's scale), as the hardware does */
    for (int c = 0; c < ntexk; c++)
        sb(out, "  ivec2 fx%d = ivec2((vT[%d].z != 0.0 ? vT[%d].xy / vT[%d].z : vT[%d].xy) * vec2(uCScale[%d]));\n", c, c, c, c, c, c);
    for (int i = 0; i < nind; i++) {
        int coord = (k->iref >> (6 * i + 3)) & 7; if (coord >= ntexk) coord = 0;
        uint32_t ss = i < 2 ? k->ss0 >> (8 * i) : k->ss1 >> (8 * (i - 2));
        if (ntexk == 0) { sb(out, "  ivec3 iind%d = ivec3(0);\n", i); continue; }
        int lt = (int)(k->nind >> (LT_KEY_SHIFT + LT_KEY_BITS * i)) & LT_KEY_MASK;
        if (lt) {   /* EGG's normal map at the internal resolution (lt_hires): the pixels the 1x read-back takes fetch the game's texel, as without it */
            static const char *wrapx[LT_WRAP_MODES] = {"clamp(k.x, 0, n.x - 1)", "k.x & (n.x - 1)", "((k.x & (2 * n.x - 1)) < n.x ? (k.x & (2 * n.x - 1)) : 2 * n.x - 1 - (k.x & (2 * n.x - 1)))"};
            static const char *wrapy[LT_WRAP_MODES] = {"clamp(k.y, 0, n.y - 1)", "k.y & (n.y - 1)", "((k.y & (2 * n.y - 1)) < n.y ? (k.y & (2 * n.y - 1)) : 2 * n.y - 1 - (k.y & (2 * n.y - 1)))"};
            int wsx = (lt - 1) % LT_WRAP_MODES, wty = (lt - 1) / LT_WRAP_MODES;
            sb(out, "  ivec3 iind%d; { ivec2 tc = ivec2(fx%d.x >> %d, fx%d.y >> %d);\n", i, coord, ss & 15, coord, (ss >> 4) & 15);
            sb(out, "    ivec4 ti; ivec2 P = ivec2(gl_FragCoord.xy); P.y = uLtS * %d - 1 - P.y;   // (EFB rows from the top)\n"
                   "    if (P.x %% uLtS == uLtS / 2 && P.y %% uLtS == uLtS / 2) { ivec2 n = uIndDim[%d], k = tc >> 7; k = ivec2(%s, %s);\n"
                   "      ti = ivec4(texelFetch(uI%d, k * uLtS + uLtS / 2, 0) * 255.0 + 0.5); }\n"
                   "    else ti = ivec4(texture(uI%d, vec2(tc) / vec2(uIndDim[%d] * 128)) * 255.0 + 0.5);\n"
                   "    iind%d = ivec3(ti.a, ti.b, ti.g); }\n",
               EFB_H, i, wrapx[wsx], wrapy[wty], i, i, i, i);
            continue;
        }
        sb(out, "  ivec3 iind%d; { ivec2 tc = ivec2(fx%d.x >> %d, fx%d.y >> %d);\n"
               "    ivec4 ti = ivec4(texture(uI%d, vec2(tc) / vec2(uIndDim[%d] * 128)) * 255.0 + 0.5); iind%d = ivec3(ti.a, ti.b, ti.g); }\n",
           i, coord, ss & 15, coord, (ss >> 4) & 15, i, i, i);
    }
}
/* (tex: whole numbers 0..255, in ints or - flt - in floats) */
static void tev_fs_texture(sbuf *out, const tevkey *k, int s, int nind, int ntexk, const int *ts, int flt) {
        static const char sw[4] = {'r', 'g', 'b', 'a'};
        uint32_t ind = k->ind[s];
        int crd = k->coord[s];
        if (ind && ntexk) {
            /* indirect texturing (Dolphin PixelShaderGen semantics) */
            int bt = ind & 3, fmt = (ind >> 2) & 3, bias = (ind >> 4) & 7, bs = (ind >> 7) & 3, mid = (ind >> 9) & 15;
            int wsw = (ind >> 13) & 7, wtw = (ind >> 16) & 7, addprev = (ind >> 20) & 1;
            static const int fmask[4] = {255, 31, 15, 7};
            sb(out, "    { ivec2 tr = ivec2(0);\n");
            if (bt < nind && (mid != 0 || bs != 0)) {
                sb(out, "      ivec3 crd = iind%d & %d;\n", bt, fmask[fmt]);
                const char *badd = fmt == 0 ? "-128" : "1";
                if (bias & 1) sb(out, "      crd.x += %s;\n", badd);
                if (bias & 2) sb(out, "      crd.y += %s;\n", badd);
                if (bias & 4) sb(out, "      crd.z += %s;\n", badd);
                int m = -1;
                if (mid >= 1 && mid <= 3) { m = mid - 1;
                    sb(out, "      tr = ivec2(uIndMtx[%d].x * crd.x + uIndMtx[%d].y * crd.y + uIndMtx[%d].z * crd.z,"
                           " uIndMtx[%d].x * crd.x + uIndMtx[%d].y * crd.y + uIndMtx[%d].z * crd.z) >> 3;\n", 2 * m, 2 * m, 2 * m, 2 * m + 1, 2 * m + 1, 2 * m + 1); }
                else if (mid >= 5 && mid <= 7) { m = mid - 5; sb(out, "      tr = (fx%d * crd.xx) >> 8;\n", crd); }
                else if (mid >= 9 && mid <= 11) { m = mid - 9; sb(out, "      tr = (fx%d * crd.yy) >> 8;\n", crd); }
                if (m >= 0) sb(out, "      { int sh = uIndMtx[%d].w; tr = sh >= 0 ? (tr >> sh) : (tr << (-sh)); }\n", 2 * m);
            }
            sb(out, "      ivec2 wc = fx%d;\n", crd);
            if (wsw == 6) sb(out, "      wc.x = 0;\n"); else if (wsw) sb(out, "      wc.x &= %d;\n", ((256 >> (wsw - 1)) << 7) - 1);
            if (wtw == 6) sb(out, "      wc.y = 0;\n"); else if (wtw) sb(out, "      wc.y &= %d;\n", ((256 >> (wtw - 1)) << 7) - 1);
            sb(out, addprev ? "      tevcoord = tevcoord + wc + tr; }\n" : "      tevcoord = wc + tr; }\n");
            if (k->texen[s])
                sb(out, flt ? "    { vec4 tv = floor(texture(uT%d, vec2(tevcoord) / vec2(uMapDim[%d] * 128)) * 255.0 + 0.5); tex = vec4(tv.%c, tv.%c, tv.%c, tv.%c); }\n"
                       : "    { ivec4 tv = ivec4(texture(uT%d, vec2(tevcoord) / vec2(uMapDim[%d] * 128)) * 255.0 + 0.5); tex = ivec4(tv.%c, tv.%c, tv.%c, tv.%c); }\n",
                   s, s, sw[ts[0]], sw[ts[1]], sw[ts[2]], sw[ts[3]]);
        } else if (k->texen[s]) {
            if (crd < ntexk) sb(out, "    tevcoord = fx%d;\n", crd);
            sb(out, flt ? "    { vec3 t3 = vT[%d]; vec2 st = t3.z != 0.0 ? t3.xy / t3.z : t3.xy;\n"
                   "      vec4 tv = floor(texture(uT%d, st) * 255.0 + 0.5); tex = vec4(tv.%c, tv.%c, tv.%c, tv.%c); }\n"
                       : "    { vec3 t3 = vT[%d]; vec2 st = t3.z != 0.0 ? t3.xy / t3.z : t3.xy;\n"
                   "      ivec4 tv = ivec4(texture(uT%d, st) * 255.0 + 0.5); tex = ivec4(tv.%c, tv.%c, tv.%c, tv.%c); }\n",
               crd, s, sw[ts[0]], sw[ts[1]], sw[ts[2]], sw[ts[3]]);
        }
}
static char *tev_fs_source_i(const tevkey *k) {
    int nst = k->nst & 255;
    sbuf b = {0};
    sb(&b, "#version 330 core\nin vec4 vC0; in vec4 vC1; in vec3 vT[8];\nout vec4 oColor;\n"
           "uniform ivec4 uReg[4]; uniform ivec4 uKonst[4]; uniform ivec2 uAref;\n");
    for (int s = 0; s < nst; s++) if (k->texen[s]) sb(&b, "uniform sampler2D uT%d;\n", s);
    int nind = k->nind & LT_COUNT_MASK, ntexk = (k->nst >> 8) & 15;
    for (int i = 0; i < nind; i++) sb(&b, "uniform sampler2D uI%d;\n", i);
    if (k->nind >> LT_KEY_SHIFT) sb(&b, "uniform int uLtS;\n");
    sb(&b, "uniform ivec4 uIndMtx[6]; uniform ivec2 uCScale[8]; uniform ivec2 uMapDim[16]; uniform ivec2 uIndDim[4];\n");
    sb(&b, "int tclamp(int v, bool c) { return c ? clamp(v, 0, 255) : clamp(v, -1024, 1023); }\n"
           "ivec3 tclamp3(ivec3 v, bool c) { return c ? clamp(v, ivec3(0), ivec3(255)) : clamp(v, ivec3(-1024), ivec3(1023)); }\n"
           "int half_(int v) { return v < 0 ? -((-v) >> 1) : (v >> 1); }\n"
           "ivec3 half3(ivec3 v) { return ivec3(half_(v.x), half_(v.y), half_(v.z)); }\n"
           "void main() {\n  ivec4 R[4] = ivec4[4](uReg[0], uReg[1], uReg[2], uReg[3]);\n"
           "  ivec4 col0 = clamp(ivec4(vC0 * 255.0 + 0.5), 0, 255); ivec4 col1 = clamp(ivec4(vC1 * 255.0 + 0.5), 0, 255);\n  ivec2 tevcoord = ivec2(0);\n");
    tev_fs_coords(&b, k, nind, ntexk);
    for (int s = 0; s < nst; s++) {
        uint32_t c = k->c[s], a = k->a[s];
        int cd = c & 15, cc = (c >> 4) & 15, cb = (c >> 8) & 15, ca = (c >> 12) & 15;
        int cbias = (c >> 16) & 3, cop = (c >> 18) & 1, cclamp = (c >> 19) & 1, cscale = (c >> 20) & 3, cdst = (c >> 22) & 3;
        int ad = (a >> 4) & 7, ac = (a >> 7) & 7, ab = (a >> 10) & 7, aa = (a >> 13) & 7;
        int abias = (a >> 16) & 3, aop = (a >> 18) & 1, aclamp = (a >> 19) & 1, ascale = (a >> 20) & 3, adst = (a >> 22) & 3;
        int rsw = a & 3, tsw = (a >> 2) & 3;
        uint32_t r0 = k->ksel[rsw * 2], r1 = k->ksel[rsw * 2 + 1], t0 = k->ksel[tsw * 2], t1 = k->ksel[tsw * 2 + 1];
        int rs[4] = {(int)(r0 & 3), (int)((r0 >> 2) & 3), (int)(r1 & 3), (int)((r1 >> 2) & 3)};
        int ts[4] = {(int)(t0 & 3), (int)((t0 >> 2) & 3), (int)(t1 & 3), (int)((t1 >> 2) & 3)};
        static const char sw[4] = {'r', 'g', 'b', 'a'};
        uint32_t ksel = k->ksel[s / 2] >> ((s & 1) ? 14 : 4);
        char kce[64], kae[64];
        konst_expr(kce, sizeof kce, ksel & 31, 0); konst_expr(kae, sizeof kae, (ksel >> 5) & 31, 1);
        sb(&b, "  { // stage %d\n    ivec4 tex = ivec4(255); ivec4 ras = ivec4(0);\n", s);
        tev_fs_texture(&b, k, s, nind, ntexk, ts, 0);
        if (k->chan[s] <= 1)
            sb(&b, "    ras = ivec4(col%d.%c, col%d.%c, col%d.%c, col%d.%c);\n",
               k->chan[s], sw[rs[0]], k->chan[s], sw[rs[1]], k->chan[s], sw[rs[2]], k->chan[s], sw[rs[3]]);
        sb(&b, "    ivec4 kc = %s; int ka = %s;\n", kce, kae);
        sb(&b, "    ivec3 A = %s, B = %s, C = %s, D = %s;\n", ccin(ca), ccin(cb), ccin(cc), ccin(cd));
        sb(&b, "    int aA = %s, aB = %s, aC = %s, aD = %s;\n", acin(aa), acin(ab), acin(ac), acin(ad));
        if (cbias != 3) {
            sb(&b, "    ivec3 a3 = A & 255, b3 = B & 255, c3 = C & 255; ivec3 cc3 = c3 + (c3 >> 7);\n"
                   "    ivec3 v = D %c ((a3 * (256 - cc3) + b3 * cc3) >> 8);\n", cop ? '-' : '+');
            if (cbias == 1) sb(&b, "    v += 128;\n"); else if (cbias == 2) sb(&b, "    v -= 128;\n");
            if (cscale == 1) sb(&b, "    v *= 2;\n"); else if (cscale == 2) sb(&b, "    v *= 4;\n"); else if (cscale == 3) sb(&b, "    v = half3(v);\n");
            sb(&b, "    R[%d].rgb = tclamp3(v, %s);\n", cdst, cclamp ? "true" : "false");
        } else {
            sb(&b, "    ivec3 a3 = A & 255, b3 = B & 255, c3 = C & 255; bvec3 g;\n");
            const char *rel = cop ? "==" : ">";
            switch (cscale) {
            case 0: sb(&b, "    g = bvec3(a3.r %s b3.r);\n", rel); break;
            case 1: sb(&b, "    g = bvec3((a3.r | (a3.g << 8)) %s (b3.r | (b3.g << 8)));\n", rel); break;
            case 2: sb(&b, "    g = bvec3((a3.r | (a3.g << 8) | (a3.b << 16)) %s (b3.r | (b3.g << 8) | (b3.b << 16)));\n", rel); break;
            default: sb(&b, cop ? "    g = equal(a3, b3);\n" : "    g = greaterThan(a3, b3);\n"); break;
            }
            sb(&b, "    R[%d].rgb = tclamp3(D + ivec3(g) * c3, %s);\n", cdst, cclamp ? "true" : "false");
        }
        if (abias != 3) {
            sb(&b, "    { int a1 = aA & 255, b1 = aB & 255, c1 = aC & 255; int cc1 = c1 + (c1 >> 7);\n"
                   "      int v = aD %c ((a1 * (256 - cc1) + b1 * cc1) >> 8);\n", aop ? '-' : '+');
            if (abias == 1) sb(&b, "      v += 128;\n"); else if (abias == 2) sb(&b, "      v -= 128;\n");
            if (ascale == 1) sb(&b, "      v *= 2;\n"); else if (ascale == 2) sb(&b, "      v *= 4;\n"); else if (ascale == 3) sb(&b, "      v = half_(v);\n");
            sb(&b, "      R[%d].a = tclamp(v, %s); }\n", adst, aclamp ? "true" : "false");
        } else {
            const char *rel = aop ? "==" : ">";
            sb(&b, "    { ivec3 a3 = A & 255, b3 = B & 255; bool g;\n");
            switch (ascale) {
            case 0: sb(&b, "      g = a3.r %s b3.r;\n", rel); break;
            case 1: sb(&b, "      g = (a3.r | (a3.g << 8)) %s (b3.r | (b3.g << 8));\n", rel); break;
            case 2: sb(&b, "      g = (a3.r | (a3.g << 8) | (a3.b << 16)) %s (b3.r | (b3.g << 8) | (b3.b << 16));\n", rel); break;
            default: sb(&b, "      g = (aA & 255) %s (aB & 255);\n", rel); break;
            }
            sb(&b, "      R[%d].a = tclamp(aD + (g ? (aC & 255) : 0), %s); }\n", adst, aclamp ? "true" : "false");
        }
        sb(&b, "  }\n");
    }
    sb(&b, "  ivec4 o = clamp(R[0], ivec4(0), ivec4(255)); int a = o.a;\n");
    int f0 = (k->acmp >> 16) & 7, f1 = (k->acmp >> 19) & 7, op = (k->acmp >> 22) & 3;
    int always = (op == 0 && f0 == 7 && f1 == 7) || (op == 1 && (f0 == 7 || f1 == 7));
    if (!always) {
        char e0[64], e1[64];
        snprintf(e0, sizeof e0, cmpexpr(f0), "uAref.x"); snprintf(e1, sizeof e1, cmpexpr(f1), "uAref.y");
        static const char *ops[4] = {"(%s && %s)", "(%s || %s)", "(%s != %s)", "(%s == %s)"};
        char pass[160]; snprintf(pass, sizeof pass, ops[op], e0, e1);
        sb(&b, "  if (!%s) discard;\n", pass);
    }
    sb(&b, "  oColor = vec4(o) / 255.0;\n}\n");
    return b.s;
}


/* ---- the same in float arithmetic (GPUs multiply whole numbers up to four times slower than floats).
   Every value is a whole number below 2^24 or such a number / 256, so nothing is ever rounded:
   the results are the integer ones to the bit. What is known to lie in 0..255 needs no masking. */
typedef struct { char s[48], m[48]; int in8, k; } fin;    /* an input: its expression, its low 8 bits' if there is one ready, known to be in 0..255, a constant (-1: no) */
static fin fin_set(const char *s, int in8, int k) { fin f; snprintf(f.s, sizeof f.s, "%s", s); f.m[0] = 0; f.in8 = in8; f.k = k; return f; }
/* (a uniform: the low 8 bits come ready made, in uReg8 / uKonst8. rc / ra: 1 in 0..255, 2 the uniform still) */
static fin fin_uni(const char *s, const char *m) { fin f = fin_set(s, 0, -1); snprintf(f.m, sizeof f.m, "%s", m); return f; }
static fin fin_c(int sel, const int *rc, const int *ra, uint32_t ks) {
    static const int kv[8] = {255, 223, 191, 159, 128, 96, 64, 32}; char t[48], u[48];
    if (sel < 8) { int in = sel & 1 ? ra[sel >> 1] : rc[sel >> 1]; snprintf(t, sizeof t, sel & 1 ? "vec3(r%d.a)" : "r%d.rgb", sel >> 1); if (in < 2) return fin_set(t, in, -1);
                   snprintf(u, sizeof u, sel & 1 ? "vec3(uReg8[%d].a)" : "uReg8[%d].rgb", sel >> 1); return fin_uni(t, u); }
    switch (sel) { case 8: return fin_set("tex.rgb", 1, -1); case 9: return fin_set("vec3(tex.a)", 1, -1); case 10: return fin_set("ras.rgb", 1, -1); case 11: return fin_set("vec3(ras.a)", 1, -1);
                   case 12: return fin_set("vec3(255.0)", 1, 255); case 13: return fin_set("vec3(128.0)", 1, 128);
                   case 14: if (ks < 8) { snprintf(t, sizeof t, "vec3(%d.0)", kv[ks]); return fin_set(t, 1, kv[ks]); }
                            if (ks < 12) return fin_set("vec3(0.0)", 1, 0);
                            if (ks < 16) { snprintf(t, sizeof t, "uKonst[%d].rgb", (int)ks - 12); snprintf(u, sizeof u, "uKonst8[%d].rgb", (int)ks - 12); }
                            else { snprintf(t, sizeof t, "vec3(uKonst[%d].%c)", (int)ks & 3, "rgba"[(ks - 16) >> 2]); snprintf(u, sizeof u, "vec3(uKonst8[%d].%c)", (int)ks & 3, "rgba"[(ks - 16) >> 2]); }
                            return fin_uni(t, u);
                   default: return fin_set("vec3(0.0)", 1, 0); }
}
static fin fin_a(int sel, const int *ra, uint32_t ks) {
    static const int kv[8] = {255, 223, 191, 159, 128, 96, 64, 32}; char t[48], u[48];
    if (sel < 4) { snprintf(t, sizeof t, "r%d.a", sel); if (ra[sel] < 2) return fin_set(t, ra[sel], -1); snprintf(u, sizeof u, "uReg8[%d].a", sel); return fin_uni(t, u); }
    if (sel == 4) return fin_set("tex.a", 1, -1); if (sel == 5) return fin_set("ras.a", 1, -1);
    if (sel == 6) { if (ks < 8) { snprintf(t, sizeof t, "%d.0", kv[ks]); return fin_set(t, 1, kv[ks]); } if (ks < 16) return fin_set("0.0", 1, 0);
                    snprintf(t, sizeof t, "uKonst[%d].%c", (int)ks & 3, "rgba"[(ks - 16) >> 2]); snprintf(u, sizeof u, "uKonst8[%d].%c", (int)ks & 3, "rgba"[(ks - 16) >> 2]); return fin_uni(t, u); }
    return fin_set("0.0", 1, 0);
}
static void fin_8(sbuf *b, const char *type, const char *name, const fin *f) { sb(b, f->in8 || f->m[0] ? "    %s %s = %s;\n" : "    %s %s = low8(%s);\n", type, name, f->m[0] ? f->m : f->s); }
/* D op ((a * (256 - cc) + b * cc) >> 8), bias, scale, clamp */
static void fin_lerp(sbuf *b, const char *ty, const fin *A, const fin *B, const fin *C, const fin *D, int op, int bias, int scale, int clamp, const char *dst) {
    const char *z = ty[0] == 'v' ? "vec3(0.0)" : "0.0"; int same = !strcmp(A->s, B->s), zero = 0;
    sb(b, "    { ");
    if (C->k == 0 || same) { sb(b, "\n"); fin_8(b, ty, "m", A); zero = A->k == 0; }
    else if (C->k == 255) { sb(b, "\n"); fin_8(b, ty, "m", B); zero = B->k == 0; }
    else {
        sb(b, "\n"); fin_8(b, ty, "c", C);
        if (C->k >= 0) sb(b, "    c = %s;\n", C->k == 128 ? ty[0] == 'v' ? "vec3(129.0)" : "129.0" : "floor(c * 1.0078125)"); else sb(b, "    c = floor(c * 1.0078125);\n");    /* (c + (c >> 7)) */
        if (A->k == 0 && B->k == 0) { sb(b, "    %s m = %s;\n", ty, z); zero = 1; }
        else if (A->k == 0) { fin_8(b, ty, "b", B); sb(b, "    %s m = floor(b * c * 0.00390625);\n", ty); }
        else if (B->k == 0) { fin_8(b, ty, "a", A); sb(b, "    %s m = floor(a - a * c * 0.00390625);\n", ty); }
        else { fin_8(b, ty, "a", A); fin_8(b, ty, "b", B); sb(b, "    %s m = floor((b - a) * c * 0.00390625 + a);\n", ty); }
    }
    int plain = 0;
    if (D->k == 0 && !op) { sb(b, "    %s v = m;\n", ty); plain = 1; }
    else if (zero) { sb(b, "    %s v = %s;\n", ty, D->s); plain = D->in8; }
    else sb(b, "    %s v = %s %c m;\n", ty, D->s, op ? '-' : '+');
    if (bias) { sb(b, "    v %s 128.0;\n", bias == 1 ? "+=" : "-="); plain = 0; }
    if (scale == 3) sb(b, "    v = trunc(v * 0.5);\n"); else if (scale) { sb(b, "    v *= %d.0;\n", 1 << scale); plain = 0; }
    if (plain) sb(b, "    %s = v; }\n", dst);
    else sb(b, clamp ? "    %s = clamp(v, 0.0, 255.0); }\n" : "    %s = clamp(v, -1024.0, 1023.0); }\n", dst);
}
static void fin_cmp(sbuf *b, const char *A, const char *B, int n, int eq) {     /* the first n + 1 channels as one number */
    static const char *w[3] = {"%s.r", "(%s.r + %s.g * 256.0)", "(%s.r + %s.g * 256.0 + %s.b * 65536.0)"};
    sb(b, w[n], A, A, A); sb(b, eq ? " == " : " > "); sb(b, w[n], B, B, B);
}
static int tev_float(void) { static int on = -1; if (on < 0) { const char *e = getenv("RT_TEVFLOAT"); on = !e || atoi(e); } return on; }
static char *tev_fs_source(const tevkey *k) {
    if (!tev_float()) return tev_fs_source_i(k);
    int nst = k->nst & 255, nind = k->nind & LT_COUNT_MASK, ntexk = (k->nst >> 8) & 15, rc[4] = {2, 2, 2, 2}, ra[4] = {2, 2, 2, 2};
    sbuf b = {0};
    sb(&b, "#version 330 core\nin vec4 vC0; in vec4 vC1; in vec3 vT[8];\nout vec4 oColor;\n"
           "uniform vec4 uReg[4], uReg8[4]; uniform vec4 uKonst[4], uKonst8[4]; uniform vec2 uAref;\n");
    for (int s = 0; s < nst; s++) if (k->texen[s]) sb(&b, "uniform sampler2D uT%d;\n", s);
    for (int i = 0; i < nind; i++) sb(&b, "uniform sampler2D uI%d;\n", i);
    if (k->nind >> LT_KEY_SHIFT) sb(&b, "uniform int uLtS;\n");
    sb(&b, "uniform ivec4 uIndMtx[6]; uniform ivec2 uCScale[8]; uniform ivec2 uMapDim[16]; uniform ivec2 uIndDim[4];\n"
           "float low8(float v) { return v - 256.0 * floor(v * 0.00390625); }\nvec3 low8(vec3 v) { return v - 256.0 * floor(v * 0.00390625); }\n"
           "void main() {\n  vec4 r0 = uReg[0], r1 = uReg[1], r2 = uReg[2], r3 = uReg[3];\n"
           "  vec4 col0 = floor(clamp(vC0 * 255.0 + 0.5, 0.0, 255.0)); vec4 col1 = floor(clamp(vC1 * 255.0 + 0.5, 0.0, 255.0));\n  ivec2 tevcoord = ivec2(0);\n");
    tev_fs_coords(&b, k, nind, ntexk);
    for (int s = 0; s < nst; s++) {
        uint32_t c = k->c[s], a = k->a[s];
        int cd = c & 15, cc = (c >> 4) & 15, cb = (c >> 8) & 15, ca = (c >> 12) & 15;
        int cbias = (c >> 16) & 3, cop = (c >> 18) & 1, cclamp = (c >> 19) & 1, cscale = (c >> 20) & 3, cdst = (c >> 22) & 3;
        int ad = (a >> 4) & 7, ac = (a >> 7) & 7, ab = (a >> 10) & 7, aa = (a >> 13) & 7;
        int abias = (a >> 16) & 3, aop = (a >> 18) & 1, aclamp = (a >> 19) & 1, ascale = (a >> 20) & 3, adst = (a >> 22) & 3;
        int rsw = a & 3, tsw = (a >> 2) & 3;
        uint32_t w0 = k->ksel[rsw * 2], w1 = k->ksel[rsw * 2 + 1], t0 = k->ksel[tsw * 2], t1 = k->ksel[tsw * 2 + 1];
        int rs[4] = {(int)(w0 & 3), (int)((w0 >> 2) & 3), (int)(w1 & 3), (int)((w1 >> 2) & 3)};
        int ts[4] = {(int)(t0 & 3), (int)((t0 >> 2) & 3), (int)(t1 & 3), (int)((t1 >> 2) & 3)};
        static const char sw[4] = {'r', 'g', 'b', 'a'};
        uint32_t ksel = k->ksel[s / 2] >> ((s & 1) ? 14 : 4);
        sb(&b, "  { // stage %d\n    vec4 tex = vec4(255.0); vec4 ras = vec4(0.0);\n", s);
        tev_fs_texture(&b, k, s, nind, ntexk, ts, 1);
        if (k->chan[s] <= 1) sb(&b, "    ras = col%d.%c%c%c%c;\n", k->chan[s], sw[rs[0]], sw[rs[1]], sw[rs[2]], sw[rs[3]]);
        fin A = fin_c(ca, rc, ra, ksel & 31), B = fin_c(cb, rc, ra, ksel & 31), C = fin_c(cc, rc, ra, ksel & 31), D = fin_c(cd, rc, ra, ksel & 31);
        fin aA = fin_a(aa, ra, (ksel >> 5) & 31), aB = fin_a(ab, ra, (ksel >> 5) & 31), aC = fin_a(ac, ra, (ksel >> 5) & 31), aD = fin_a(ad, ra, (ksel >> 5) & 31);
        sb(&b, "    vec3 nc; float na;\n");
        if (cbias != 3) fin_lerp(&b, "vec3", &A, &B, &C, &D, cop, cbias, cscale, cclamp, "nc");
        else {
            sb(&b, "    {\n"); fin_8(&b, "vec3", "a", &A); fin_8(&b, "vec3", "b", &B); fin_8(&b, "vec3", "c", &C);
            if (cscale == 3) sb(&b, "    vec3 v = %s + mix(vec3(0.0), c, %s(a, b));\n", D.s, cop ? "equal" : "greaterThan");
            else { sb(&b, "    vec3 v = %s + (", D.s); fin_cmp(&b, "a", "b", cscale, cop); sb(&b, " ? c : vec3(0.0));\n"); }
            sb(&b, cclamp ? "    nc = clamp(v, 0.0, 255.0); }\n" : "    nc = clamp(v, -1024.0, 1023.0); }\n");
        }
        if (abias != 3) fin_lerp(&b, "float", &aA, &aB, &aC, &aD, aop, abias, ascale, aclamp, "na");
        else {
            sb(&b, "    {\n"); fin_8(&b, "float", "c", &aC);
            if (ascale == 3) { fin_8(&b, "float", "a", &aA); fin_8(&b, "float", "b", &aB); sb(&b, "    bool g = a %s b;\n", aop ? "==" : ">"); }
            else { fin_8(&b, "vec3", "a", &A); fin_8(&b, "vec3", "b", &B); sb(&b, "    bool g = "); fin_cmp(&b, "a", "b", ascale, aop); sb(&b, ";\n"); }
            sb(&b, aclamp ? "    na = clamp(%s + (g ? c : 0.0), 0.0, 255.0); }\n" : "    na = clamp(%s + (g ? c : 0.0), -1024.0, 1023.0); }\n", aD.s);
        }
        sb(&b, "    r%d.rgb = nc; r%d.a = na;\n  }\n", cdst, adst);
        rc[cdst] = cclamp; ra[adst] = aclamp;     /* (a result that needed no clamp was in 0..255 as well) */
    }
    sb(&b, rc[0] == 1 && ra[0] == 1 ? "  vec4 o = r0; float a = o.a;\n" : "  vec4 o = clamp(r0, 0.0, 255.0); float a = o.a;\n");
    int f0 = (k->acmp >> 16) & 7, f1 = (k->acmp >> 19) & 7, op = (k->acmp >> 22) & 3;
    int always = (op == 0 && f0 == 7 && f1 == 7) || (op == 1 && (f0 == 7 || f1 == 7));
    if (!always) {
        char e0[64], e1[64];
        snprintf(e0, sizeof e0, cmpexpr(f0), "uAref.x"); snprintf(e1, sizeof e1, cmpexpr(f1), "uAref.y");
        static const char *ops[4] = {"(%s && %s)", "(%s || %s)", "(%s != %s)", "(%s == %s)"};
        char pass[160]; snprintf(pass, sizeof pass, ops[op], e0, e1);
        sb(&b, "  if (!%s) discard;\n", pass);
    }
    sb(&b, "  oColor = o / 255.0;\n}\n");
    return b.s;
}

/* ---- the uber shader: one program that reads the TEV configuration from a uniform (uKey: the
   tevkey's words) and does at run time what tev_fs_source writes out for one configuration - the
   same expressions in the same order, so it draws exactly what that configuration's own program
   draws. A configuration whose program isn't made yet is drawn with it while the precompiler's
   thread makes the program (gl_program); nothing waits for a compile. Dolphin's design. */
#define UBER_KEY_INTS ((int)((sizeof(tevkey) + 15) / 16) * 4)   /* uKey: the key's 32-bit words, as ivec4s */
#define UBER_KEY_VECS (UBER_KEY_INTS / 4)
_Static_assert(sizeof(tevkey) % 4 == 0, "tevkey is read as 32-bit words");
/* where tev_uber_source finds each field (in 32-bit words; the byte arrays: 4 per word, little-endian) */
#define UK_NST (offsetof(tevkey, nst) / 4)
#define UK_C (offsetof(tevkey, c) / 4)
#define UK_A (offsetof(tevkey, a) / 4)
#define UK_TEXEN (offsetof(tevkey, texen) / 4)
#define UK_COORD (offsetof(tevkey, coord) / 4)
#define UK_CHAN (offsetof(tevkey, chan) / 4)
#define UK_KSEL (offsetof(tevkey, ksel) / 4)
#define UK_ACMP (offsetof(tevkey, acmp) / 4)
#define UK_NIND (offsetof(tevkey, nind) / 4)
#define UK_IREF (offsetof(tevkey, iref) / 4)
#define UK_SS0 (offsetof(tevkey, ss0) / 4)
#define UK_SS1 (offsetof(tevkey, ss1) / 4)
#define UK_IND (offsetof(tevkey, ind) / 4)
_Static_assert(offsetof(tevkey, texen) % 4 == 0 && offsetof(tevkey, coord) % 4 == 0 && offsetof(tevkey, chan) % 4 == 0 && offsetof(tevkey, ksel) % 4 == 0, "byte arrays start on a word");
static char *tev_uber_source(void) {
    sbuf b = {0};
    sb(&b, "#version 330 core\nin vec4 vC0; in vec4 vC1; in vec3 vT[8];\nout vec4 oColor;\n"
           "uniform ivec4 uReg[4]; uniform ivec4 uKonst[4]; uniform ivec2 uAref; uniform int uLtS;\n"
           "uniform sampler2D uT0, uT1, uT2, uT3, uT4, uT5, uT6, uT7; uniform sampler2D uI0, uI1, uI2, uI3;\n"
           "uniform ivec4 uIndMtx[6]; uniform ivec2 uCScale[8]; uniform ivec2 uMapDim[16]; uniform ivec2 uIndDim[4];\n");
    sb(&b, "uniform ivec4 uKey[%d];\n", UBER_KEY_VECS);
    sb(&b, "int K(int i) { return uKey[i >> 2][i & 3]; }\n"
           "int KB(int w, int s) { return (K(w + (s >> 2)) >> (8 * (s & 3))) & 255; }\n");
    sb(&b, "int tclamp(int v, bool c) { return c ? clamp(v, 0, 255) : clamp(v, -1024, 1023); }\n"
           "ivec3 tclamp3(ivec3 v, bool c) { return c ? clamp(v, ivec3(0), ivec3(255)) : clamp(v, ivec3(-1024), ivec3(1023)); }\n"
           "int half_(int v) { return v < 0 ? -((-v) >> 1) : (v >> 1); }\n"
           "ivec3 half3(ivec3 v) { return ivec3(half_(v.x), half_(v.y), half_(v.z)); }\n");
    /* (GLSL 3.30 indexes samplers with constants only) */
    sb(&b, "vec4 sampT(int s, vec2 c) { switch (s) { case 0: return texture(uT0, c); case 1: return texture(uT1, c); case 2: return texture(uT2, c);"
           " case 3: return texture(uT3, c); case 4: return texture(uT4, c); case 5: return texture(uT5, c); case 6: return texture(uT6, c); default: return texture(uT7, c); } }\n"
           "vec4 sampI(int i, vec2 c) { switch (i) { case 0: return texture(uI0, c); case 1: return texture(uI1, c); case 2: return texture(uI2, c); default: return texture(uI3, c); } }\n"
           "vec4 fetchI(int i, ivec2 p) { switch (i) { case 0: return texelFetch(uI0, p, 0); case 1: return texelFetch(uI1, p, 0); case 2: return texelFetch(uI2, p, 0); default: return texelFetch(uI3, p, 0); } }\n");
    sb(&b, "int ltwrap(int k, int n, int m) { if (m == 0) return clamp(k, 0, n - 1); if (m == 1) return k & (n - 1);\n"
           "  int q = k & (2 * n - 1); return q < n ? q : 2 * n - 1 - q; }\n");
    sb(&b, "ivec4 konstc(int sel) { const int v[8] = int[8](255, 223, 191, 159, 128, 96, 64, 32);\n"
           "  if (sel < 8) return ivec4(v[sel]); if (sel >= 12 && sel <= 15) return uKonst[sel - 12]; if (sel < 16) return ivec4(0);\n"
           "  return ivec4(uKonst[sel & 3][(sel - 16) >> 2]); }\n"
           "int konsta(int sel) { const int v[8] = int[8](255, 223, 191, 159, 128, 96, 64, 32);\n"
           "  if (sel < 8) return v[sel]; if (sel < 16) return 0; return uKonst[sel & 3][(sel - 16) >> 2]; }\n");
    sb(&b, "ivec3 ccin(int sel, ivec4 R[4], ivec4 tex, ivec4 ras, ivec4 kc) {\n"
           "  ivec4 v; if (sel < 8) v = R[sel >> 1]; else if (sel < 10) v = tex; else if (sel < 12) v = ras;\n"
           "  else if (sel == 12) return ivec3(255); else if (sel == 13) return ivec3(128); else if (sel == 14) return kc.rgb; else return ivec3(0);\n"
           "  return (sel & 1) != 0 ? ivec3(v.a) : v.rgb; }\n"
           "int acin(int sel, ivec4 R[4], ivec4 tex, ivec4 ras, int ka) {\n"
           "  if (sel < 4) return R[sel].a; if (sel == 4) return tex.a; if (sel == 5) return ras.a; if (sel == 6) return ka; return 0; }\n"
           "bool acmp(int f, int a, int r) { if (f == 0) return false; if (f == 1) return a < r; if (f == 2) return a == r; if (f == 3) return a <= r;\n"
           "  if (f == 4) return a > r; if (f == 5) return a != r; if (f == 6) return a >= r; return true; }\n");
    sb(&b, "void main() {\n  ivec4 R[4] = ivec4[4](uReg[0], uReg[1], uReg[2], uReg[3]);\n"
           "  ivec4 col0 = clamp(ivec4(vC0 * 255.0 + 0.5), 0, 255); ivec4 col1 = clamp(ivec4(vC1 * 255.0 + 0.5), 0, 255);\n  ivec2 tevcoord = ivec2(0);\n");
    sb(&b, "  int nst = K(%d) & 255, ntexk = (K(%d) >> 8) & 15, nindw = K(%d), nind = nindw & %d, iref = K(%d);\n",
       (int)UK_NST, (int)UK_NST, (int)UK_NIND, LT_COUNT_MASK, (int)UK_IREF);
    sb(&b, "  ivec2 fx[8];\n"
           "  for (int c = 0; c < 8; c++) { fx[c] = ivec2(0); if (c < ntexk) fx[c] = ivec2((vT[c].z != 0.0 ? vT[c].xy / vT[c].z : vT[c].xy) * vec2(uCScale[c])); }\n");
    sb(&b, "  ivec3 iind[4];\n"
           "  for (int i = 0; i < 4; i++) {\n"
           "    iind[i] = ivec3(0); if (i >= nind || ntexk == 0) continue;\n"
           "    int coord = (iref >> (6 * i + 3)) & 7; if (coord >= ntexk) coord = 0;\n"
           "    int ss = i < 2 ? K(%d) >> (8 * i) : K(%d) >> (8 * (i - 2));\n"
           "    int lt = (nindw >> (%d + %d * i)) & %d;\n"
           "    ivec2 tc = ivec2(fx[coord].x >> (ss & 15), fx[coord].y >> ((ss >> 4) & 15)); ivec4 ti;\n"
           "    if (lt != 0) {\n"
           "      ivec2 P = ivec2(gl_FragCoord.xy); P.y = uLtS * %d - 1 - P.y;\n"
           "      if (P.x %% uLtS == uLtS / 2 && P.y %% uLtS == uLtS / 2) { ivec2 n = uIndDim[i], k = tc >> 7; k = ivec2(ltwrap(k.x, n.x, (lt - 1) %% %d), ltwrap(k.y, n.y, (lt - 1) / %d));\n"
           "        ti = ivec4(fetchI(i, k * uLtS + uLtS / 2) * 255.0 + 0.5); }\n"
           "      else ti = ivec4(sampI(i, vec2(tc) / vec2(uIndDim[i] * 128)) * 255.0 + 0.5);\n"
           "    } else ti = ivec4(sampI(i, vec2(tc) / vec2(uIndDim[i] * 128)) * 255.0 + 0.5);\n"
           "    iind[i] = ivec3(ti.a, ti.b, ti.g);\n  }\n",
       (int)UK_SS0, (int)UK_SS1, LT_KEY_SHIFT, LT_KEY_BITS, LT_KEY_MASK, EFB_H, LT_WRAP_MODES, LT_WRAP_MODES);
    sb(&b, "  for (int s = 0; s < 16; s++) {\n    if (s >= nst) break;\n"
           "    int c = K(%d + s), a = K(%d + s);\n", (int)UK_C, (int)UK_A);
    sb(&b, "    int cd = c & 15, cc = (c >> 4) & 15, cb = (c >> 8) & 15, ca = (c >> 12) & 15;\n"
           "    int cbias = (c >> 16) & 3, cop = (c >> 18) & 1, cclamp = (c >> 19) & 1, cscale = (c >> 20) & 3, cdst = (c >> 22) & 3;\n"
           "    int ad = (a >> 4) & 7, ac = (a >> 7) & 7, ab = (a >> 10) & 7, aa = (a >> 13) & 7;\n"
           "    int abias = (a >> 16) & 3, aop = (a >> 18) & 1, aclamp = (a >> 19) & 1, ascale = (a >> 20) & 3, adst = (a >> 22) & 3;\n"
           "    int rsw = a & 3, tsw = (a >> 2) & 3;\n");
    sb(&b, "    int r0 = K(%d + rsw * 2), r1 = K(%d + rsw * 2 + 1), t0 = K(%d + tsw * 2), t1 = K(%d + tsw * 2 + 1);\n"
           "    ivec4 rs = ivec4(r0 & 3, (r0 >> 2) & 3, r1 & 3, (r1 >> 2) & 3), ts = ivec4(t0 & 3, (t0 >> 2) & 3, t1 & 3, (t1 >> 2) & 3);\n"
           "    int kw = K(%d + s / 2) >> ((s & 1) != 0 ? 14 : 4);\n"
           "    ivec4 kc = konstc(kw & 31); int ka = konsta((kw >> 5) & 31);\n"
           "    ivec4 tex = ivec4(255); ivec4 ras = ivec4(0);\n"
           "    int ind = K(%d + s), crd = KB(%d, s), texen = KB(%d, s), chan = KB(%d, s);\n",
       (int)UK_KSEL, (int)UK_KSEL, (int)UK_KSEL, (int)UK_KSEL, (int)UK_KSEL, (int)UK_IND, (int)UK_COORD, (int)UK_TEXEN, (int)UK_CHAN);
    sb(&b, "    if (ind != 0 && ntexk != 0) {\n"
           "      int bt = ind & 3, fmt = (ind >> 2) & 3, bias = (ind >> 4) & 7, bs = (ind >> 7) & 3, mid = (ind >> 9) & 15;\n"
           "      int wsw = (ind >> 13) & 7, wtw = (ind >> 16) & 7, addprev = (ind >> 20) & 1;\n"
           "      ivec2 tr = ivec2(0);\n"
           "      if (bt < nind && (mid != 0 || bs != 0)) {\n"
           "        ivec3 cr = iind[bt] & (fmt == 0 ? 255 : fmt == 1 ? 31 : fmt == 2 ? 15 : 7);\n"
           "        int badd = fmt == 0 ? -128 : 1;\n"
           "        if ((bias & 1) != 0) cr.x += badd;\n        if ((bias & 2) != 0) cr.y += badd;\n        if ((bias & 4) != 0) cr.z += badd;\n"
           "        int m = -1;\n"
           "        if (mid >= 1 && mid <= 3) { m = mid - 1;\n"
           "          tr = ivec2(uIndMtx[2 * m].x * cr.x + uIndMtx[2 * m].y * cr.y + uIndMtx[2 * m].z * cr.z,"
           " uIndMtx[2 * m + 1].x * cr.x + uIndMtx[2 * m + 1].y * cr.y + uIndMtx[2 * m + 1].z * cr.z) >> 3; }\n"
           "        else if (mid >= 5 && mid <= 7) { m = mid - 5; tr = (fx[crd] * cr.xx) >> 8; }\n"
           "        else if (mid >= 9 && mid <= 11) { m = mid - 9; tr = (fx[crd] * cr.yy) >> 8; }\n"
           "        if (m >= 0) { int sh = uIndMtx[2 * m].w; tr = sh >= 0 ? (tr >> sh) : (tr << (-sh)); }\n"
           "      }\n"
           "      ivec2 wc = fx[crd];\n"
           "      if (wsw == 6) wc.x = 0; else if (wsw != 0) wc.x &= ((256 >> (wsw - 1)) << 7) - 1;\n"
           "      if (wtw == 6) wc.y = 0; else if (wtw != 0) wc.y &= ((256 >> (wtw - 1)) << 7) - 1;\n"
           "      tevcoord = addprev != 0 ? tevcoord + wc + tr : wc + tr;\n"
           "      if (texen != 0) { ivec4 tv = ivec4(sampT(s, vec2(tevcoord) / vec2(uMapDim[s] * 128)) * 255.0 + 0.5); tex = ivec4(tv[ts.x], tv[ts.y], tv[ts.z], tv[ts.w]); }\n"
           "    } else if (texen != 0) {\n"
           "      if (crd < ntexk) tevcoord = fx[crd];\n"
           "      vec3 t3 = vT[crd]; vec2 st = t3.z != 0.0 ? t3.xy / t3.z : t3.xy;\n"
           "      ivec4 tv = ivec4(sampT(s, st) * 255.0 + 0.5); tex = ivec4(tv[ts.x], tv[ts.y], tv[ts.z], tv[ts.w]);\n"
           "    }\n"
           "    if (chan == 0) ras = ivec4(col0[rs.x], col0[rs.y], col0[rs.z], col0[rs.w]);\n"
           "    else if (chan == 1) ras = ivec4(col1[rs.x], col1[rs.y], col1[rs.z], col1[rs.w]);\n");
    sb(&b, "    ivec3 A = ccin(ca, R, tex, ras, kc), B = ccin(cb, R, tex, ras, kc), C = ccin(cc, R, tex, ras, kc), D = ccin(cd, R, tex, ras, kc);\n"
           "    int aA = acin(aa, R, tex, ras, ka), aB = acin(ab, R, tex, ras, ka), aC = acin(ac, R, tex, ras, ka), aD = acin(ad, R, tex, ras, ka);\n"
           "    if (cbias != 3) {\n"
           "      ivec3 a3 = A & 255, b3 = B & 255, c3 = C & 255; ivec3 cc3 = c3 + (c3 >> 7);\n"
           "      ivec3 v = cop != 0 ? D - ((a3 * (256 - cc3) + b3 * cc3) >> 8) : D + ((a3 * (256 - cc3) + b3 * cc3) >> 8);\n"
           "      if (cbias == 1) v += 128; else if (cbias == 2) v -= 128;\n"
           "      if (cscale == 1) v *= 2; else if (cscale == 2) v *= 4; else if (cscale == 3) v = half3(v);\n"
           "      R[cdst].rgb = tclamp3(v, cclamp != 0);\n"
           "    } else {\n"
           "      ivec3 a3 = A & 255, b3 = B & 255, c3 = C & 255; bvec3 g;\n"
           "      if (cscale == 0) g = bvec3(cop != 0 ? a3.r == b3.r : a3.r > b3.r);\n"
           "      else if (cscale == 1) { int x = a3.r | (a3.g << 8), y = b3.r | (b3.g << 8); g = bvec3(cop != 0 ? x == y : x > y); }\n"
           "      else if (cscale == 2) { int x = a3.r | (a3.g << 8) | (a3.b << 16), y = b3.r | (b3.g << 8) | (b3.b << 16); g = bvec3(cop != 0 ? x == y : x > y); }\n"
           "      else g = cop != 0 ? equal(a3, b3) : greaterThan(a3, b3);\n"
           "      R[cdst].rgb = tclamp3(D + ivec3(g) * c3, cclamp != 0);\n"
           "    }\n"
           "    if (abias != 3) {\n"
           "      int a1 = aA & 255, b1 = aB & 255, c1 = aC & 255; int cc1 = c1 + (c1 >> 7);\n"
           "      int v = aop != 0 ? aD - ((a1 * (256 - cc1) + b1 * cc1) >> 8) : aD + ((a1 * (256 - cc1) + b1 * cc1) >> 8);\n"
           "      if (abias == 1) v += 128; else if (abias == 2) v -= 128;\n"
           "      if (ascale == 1) v *= 2; else if (ascale == 2) v *= 4; else if (ascale == 3) v = half_(v);\n"
           "      R[adst].a = tclamp(v, aclamp != 0);\n"
           "    } else {\n"
           "      ivec3 a3 = A & 255, b3 = B & 255; bool g;\n"
           "      if (ascale == 0) g = aop != 0 ? a3.r == b3.r : a3.r > b3.r;\n"
           "      else if (ascale == 1) { int x = a3.r | (a3.g << 8), y = b3.r | (b3.g << 8); g = aop != 0 ? x == y : x > y; }\n"
           "      else if (ascale == 2) { int x = a3.r | (a3.g << 8) | (a3.b << 16), y = b3.r | (b3.g << 8) | (b3.b << 16); g = aop != 0 ? x == y : x > y; }\n"
           "      else g = aop != 0 ? (aA & 255) == (aB & 255) : (aA & 255) > (aB & 255);\n"
           "      R[adst].a = tclamp(aD + (g ? (aC & 255) : 0), aclamp != 0);\n"
           "    }\n  }\n");
    sb(&b, "  ivec4 o = clamp(R[0], ivec4(0), ivec4(255)); int a = o.a;\n"
           "  int ac = K(%d), f0 = (ac >> 16) & 7, f1 = (ac >> 19) & 7, op = (ac >> 22) & 3;\n"
           "  bool p0 = acmp(f0, a, uAref.x), p1 = acmp(f1, a, uAref.y);\n"
           "  bool pass = op == 0 ? (p0 && p1) : op == 1 ? (p0 || p1) : op == 2 ? (p0 != p1) : (p0 == p1);\n"
           "  if (!pass) discard;\n"
           "  oColor = vec4(o) / 255.0;\n}\n", (int)UK_ACMP);
    return b.s;
}

/* ---- shader precompile (first in the old line's CHANGELOG 201; ported 2026-12-02): every TEV configuration ever used is remembered in
   game/shaderkeys.bin (plus a shipped game/shaderkeys_base.bin, if there is one). At start-up the
   ones whose program isn't in shadercache.bin are compiled on a background thread with its own GL
   context, and their binaries go into the cache: when the game first needs one, it's loaded
   from the cache (fast) instead of compiled on the spot (22-71 ms on an RTX 4080's driver, up to a
   second on an AMD iGPU's). Needs the binary cache (GL_ARB_get_program_binary). RT_NOPRECOMPILE=1: off. */
#define SK_MAGIC "NSKEYS01"
static tevkey *warm_key; static int nwarm, warm_at, warm_left, warm_seen;   /* (gx_render_warm_up: the list, where it is, how many it left for later, npcache then) */
static char sk_path[1200]; static int sk_state;      /* 0 not loaded, 1 on, -1 off */
static uint64_t *sk_set; static uint32_t sk_cap, sk_n;   /* hashes of the keys in the file (open addressing) */
static uint64_t key_hash(const tevkey *k) { uint64_t h = 0xCBF29CE484222325ull; const uint8_t *p = (const uint8_t *)k; for (size_t i = 0; i < sizeof *k; i++) h = (h ^ p[i]) * 0x100000001B3ull; return h ? h : 1; }
static int sk_add(uint64_t h) {                       /* 1 = new */
    if ((sk_n + 1) * 2 > sk_cap) {
        uint32_t oc = sk_cap; uint64_t *old = sk_set; sk_cap = sk_cap ? sk_cap * 2 : 1024; sk_set = calloc(sk_cap, 8); sk_n = 0;
        for (uint32_t i = 0; i < oc; i++) if (old[i]) sk_add(old[i]);
        free(old);
    }
    for (uint32_t i = (uint32_t)h & (sk_cap - 1);; i = (i + 1) & (sk_cap - 1)) { if (sk_set[i] == h) return 0; if (!sk_set[i]) { sk_set[i] = h; sk_n++; return 1; } }
}
static tevkey *sk_read(const char *path, int *n) {    /* the keys in one file (NULL: none / another format) */
    *n = 0; FILE *f = fopen(path, "rb"); if (!f) return NULL;
    char m[8]; uint32_t sz; tevkey *ks = NULL; int cap = 0;
    if (fread(m, 1, 8, f) == 8 && !memcmp(m, SK_MAGIC, 8) && fread(&sz, 4, 1, f) == 1 && sz == sizeof(tevkey)) {
        tevkey k; while (fread(&k, sizeof k, 1, f) == 1) { if (*n == cap) { cap = cap ? cap * 2 : 256; ks = realloc(ks, sizeof *ks * (size_t)cap); } ks[(*n)++] = k; }
    }
    fclose(f); return ks;
}
static void shaderkey_record(const tevkey *k) {
    if (sk_state <= 0) return;
    if (!sk_add(key_hash(k))) return;
    uint8_t head[12]; uint32_t sz = sizeof(tevkey); memcpy(head, SK_MAGIC, 8); memcpy(head + 8, &sz, 4);
    tevkey *rec = malloc(sizeof *k); if (!rec) return;
    *rec = *k; plat_file_append(sk_path, head, sizeof head, rec, sizeof *rec);
}
/* The precompiler's thread (its own GL context; it only hands back program binaries, through the
   cache) runs for the whole session: first the uber shader, then whatever the game asked for since
   (a configuration drawn for the first time: the game's own requests go first), then the known
   configurations missing from the cache. RT_SYNC_SHADERS=1: the thread does only the known
   configurations, and a new one's program is compiled where it is first drawn, while the frame
   waits (to compare). */
#define PC_IDLE_SLEEP_US 2000          /* the thread's nap while it has nothing to compile */
typedef struct { tevkey *keys; uint64_t *ph; int n; void *ctx; } pc_job;
typedef struct { uint64_t ph; tevkey key; } pcreq;
static volatile int pc_done_n, pc_total_n;
static pcreq *pc_req; static int pc_nreq, pc_capreq, pc_req_at;   /* the game's requests (under pc_lock): pc_req_at .. pc_nreq - 1 waiting */
static volatile uint32_t pc_ready_gen;  /* bumped for every binary the thread adds to the cache */
static int pc_async;                    /* 1: the thread is there to compile for the game */
static uint64_t uber_ph;                /* the uber shader's place in the cache */
static int uber_all = -1;               /* RT_UBER_ALL=1 (testing): every configuration drawn with the uber shader */
static uint64_t prog_hash(const char *fs) { return fnv64(fs, fnv64(VS, 0xCBF29CE484222325ull)); }
static GLuint pc_link(GLuint vs, const char *fs_src) {   /* a program on this thread's context, its binary retrievable; 0: failed */
    GLuint fs = gl_compile(GL_FRAGMENT_SHADER, fs_src), pr = glCreateProgram();
    p_glProgramParameteri(pr, 0x8257 /* GL_PROGRAM_BINARY_RETRIEVABLE_HINT */, 1);
    glAttachShader(pr, vs); glAttachShader(pr, fs); glLinkProgram(pr);
    GLint ok = 0; glGetProgramiv(pr, GL_LINK_STATUS, &ok);
    glDeleteShader(fs);
    if (!ok) { char log[2048]; glGetProgramInfoLog(pr, sizeof log, NULL, log); rt_log("gl", "link failed: %s", log); glDeleteProgram(pr); return 0; }
    return pr;
}
/* A driver may finish a program only when something is drawn with it, and once for each way the pixels
   are written: with the alpha or without, blended or not (AMD's; it keeps the result, for the next
   start too). On a first start the frames that drew much for the first time waited for that: 0.06 s
   at the title screen, 0.2 s in the opening movie, 0.1 s on the map. So each new program is drawn
   with in those ways into a small picture of its own, on the precompiler's thread. ways 0: only the
   plain one (the render thread's few programs). RT_WARMDRAW=0: none of it. */
static int warm_draw_on(void) { static int on = -1; if (on < 0) { const char *e = getenv("RT_WARMDRAW"); on = !e || atoi(e); } return on; }
static void warm_draws(GLuint pr, int ways) {         /* (changes GL's state; vertex arrays and framebuffers belong to one context) */
    static _Thread_local GLuint vao, vbo, fbo, tex, depth; enum { SIDE = 16, STRIDE = 24 + 12 * 8 };   /* (a vertex as gl_submit's, with all coordinates) */
    if (!vao) {
        uint8_t v[3 * STRIDE]; memset(v, 0, sizeof v);
        for (int i = 0; i < 3; i++) {
            float *f = (float *)(v + i * STRIDE); f[0] = i == 1 ? 3.0f : -1.0f; f[1] = i == 2 ? 3.0f : -1.0f; f[3] = 1.0f;   /* (over the whole picture) */
            memset(f + 4, 128, 8); for (int t = 0; t < 8; t++) f[8 + 3 * t] = 1.0f;
        }
        glGenVertexArrays(1, &vao); glBindVertexArray(vao); glGenBuffers(1, &vbo); glBindBuffer(GL_ARRAY_BUFFER, vbo); glBufferData(GL_ARRAY_BUFFER, sizeof v, v, GL_STREAM_DRAW);
        glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, STRIDE, (void *)0); glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, STRIDE, (void *)16); glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, STRIDE, (void *)20);
        for (int t = 0; t < 8; t++) glVertexAttribPointer(3 + t, 3, GL_FLOAT, GL_FALSE, STRIDE, (void *)(uintptr_t)(24 + 12 * t));
        for (int i = 0; i < 11; i++) glEnableVertexAttribArray(i);
        glGenTextures(1, &tex); glBindTexture(GL_TEXTURE_2D, tex); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, SIDE, SIDE, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0); glBindTexture(GL_TEXTURE_2D, 0);
        glGenRenderbuffers(1, &depth); glBindRenderbuffer(GL_RENDERBUFFER, depth); glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, SIDE, SIDE);
        glGenFramebuffers(1, &fbo); glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth);
    }
    glBindVertexArray(vao); glBindFramebuffer(GL_FRAMEBUFFER, fbo); glUseProgram(pr);
    glViewport(0, 0, SIDE, SIDE); glDisable(GL_SCISSOR_TEST); glDisable(GL_CULL_FACE); glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LEQUAL); glDepthMask(1); glBlendEquation(GL_FUNC_ADD);
    for (int alpha = 1; alpha >= !ways; alpha--) for (int blend = 0; blend <= (ways ? 2 : 0); blend++) {      /* 0: no, 1: by the alpha, 2: added */
        glColorMask(1, 1, 1, alpha);
        if (blend) glEnable(GL_BLEND); else glDisable(GL_BLEND);
        if (blend) { GLenum s = blend == 1 ? GL_SRC_ALPHA : GL_ONE, d = blend == 1 ? GL_ONE_MINUS_SRC_ALPHA : GL_ONE; glBlendFuncSeparate(s, d, s, d); }
        glDrawArrays(GL_TRIANGLES, 0, 3);
    }
}
static void pc_made(uint64_t ph, GLuint vs, const char *src, int warm) {
    GLuint pr = pc_link(vs, src);
    if (pr) { pcache_put(ph, pr); glDeleteProgram(pr); }
    glFinish();
    __atomic_add_fetch(&pc_ready_gen, 1, __ATOMIC_RELEASE);
    if (!warm || !warm_draw_on() || !(pr = pcache_get(ph))) return;     /* (from its binary, as the render thread has it) */
    warm_draws(pr, 1); glUseProgram(0); glDeleteProgram(pr); glFinish();
}
static void pc_worker(void *arg) {
    pc_job *j = arg;
    if (!plat_gl_worker_bind(j->ctx)) { rt_log("gl", "shader precompile: no GL context on the worker thread"); __atomic_store_n(&pc_async, 0, __ATOMIC_RELEASE); return; }
    uint64_t t0 = rt_now_ns(); int made = 0, skipped = 0, asked = 0, at = 0, logged = 0;
    GLuint vs = gl_compile(GL_VERTEX_SHADER, VS);
    if (!pcache_has(uber_ph)) {
        char *src = tev_uber_source(); uint64_t tu = rt_now_ns();
        pc_made(uber_ph, vs, src, 0); free(src);
        rt_log("gl", "uber shader compiled in %.0f ms", (rt_now_ns() - tu) / 1e6);
    } else __atomic_add_fetch(&pc_ready_gen, 1, __ATOMIC_RELEASE);
    for (;;) {
        pcreq r; int have = 0;
        pc_lock(); if (pc_req_at < pc_nreq) { r = pc_req[pc_req_at++]; have = 1; if (pc_req_at == pc_nreq) pc_req_at = pc_nreq = 0; } pc_unlock();
        if (!have && at < j->n) { r.key = j->keys[at]; r.ph = j->ph[at]; at++; have = 2; }
        if (!have) {
            if (!__atomic_load_n(&pc_async, __ATOMIC_ACQUIRE)) break;   /* (RT_SYNC_SHADERS: only the known ones) */
            if (!logged && j->n) {
                logged = 1;
                rt_log("gl", "shader precompile: %d programs compiled in the background in %.1f s (%d already there: the same shader as another configuration, or the game needed it first), %d asked for by the game",
                       made, (rt_now_ns() - t0) / 1e9, skipped, asked);
            }
            plat_thread_sleep_us(PC_IDLE_SLEEP_US); continue;
        }
        if (pcache_has(r.ph)) { if (have == 2) { skipped++; __atomic_add_fetch(&pc_done_n, 1, __ATOMIC_RELAXED); } else __atomic_add_fetch(&pc_ready_gen, 1, __ATOMIC_RELEASE); continue; }
        char *src = tev_fs_source(&r.key);
        pc_made(r.ph, vs, src, 1); free(src);
        if (have == 2) { made++; __atomic_add_fetch(&pc_done_n, 1, __ATOMIC_RELAXED); } else asked++;
    }
    glDeleteShader(vs);
    rt_log("gl", "shader precompile: %d programs compiled in the background in %.1f s (%d already there)", made, (rt_now_ns() - t0) / 1e9, skipped);
    free(j->keys); free(j->ph); free(j);
}
static void pc_ask(uint64_t ph, const tevkey *k) {      /* (render thread) compile this one next */
    pc_lock();
    if (pc_nreq == pc_capreq) { pc_capreq = pc_capreq ? pc_capreq * 2 : 64; pc_req = realloc(pc_req, sizeof *pc_req * (size_t)pc_capreq); }
    pc_req[pc_nreq].ph = ph; pc_req[pc_nreq].key = *k; pc_nreq++;
    pc_unlock();
}
static void shader_precompile_start(void) {
    if (!pcache_state) pcache_load();
    if (uber_all < 0) uber_all = rt_env_on("RT_UBER_ALL");
    { char *u = tev_uber_source(); uber_ph = prog_hash(u); free(u); }
    if (pcache_state <= 0) { sk_state = -1; return; }
    snprintf(sk_path, sizeof sk_path, "%s/shaderkeys.bin", g_root);
    sk_state = 1;
    char base_path[1200]; snprintf(base_path, sizeof base_path, "%s/shaderkeys_base.bin", g_root);
    int n1 = 0, n2 = 0; tevkey *k1 = sk_read(sk_path, &n1), *k2 = sk_read(base_path, &n2);
    if (!k1 && n1 == 0) { FILE *f = fopen(sk_path, "rb"); if (f) { fclose(f); remove(sk_path); rt_log("gl", "shaderkeys.bin: another format, started over"); } }
    pc_job *j = calloc(1, sizeof *j);
    j->keys = malloc(sizeof(tevkey) * (size_t)(n1 + n2 + 1)); j->ph = malloc(8 * (size_t)(n1 + n2 + 1));
    int known = 0, cached = 0;
    for (int f = 0; f < 2; f++) {
        tevkey *ks = f ? k2 : k1; int n = f ? n2 : n1;
        for (int i = 0; i < n; i++) {
            int fresh = sk_add(key_hash(&ks[i]));
            if (!fresh) continue;
            known++;
            char *src = tev_fs_source(&ks[i]);
            uint64_t ph = prog_hash(src); free(src);
            if (pcache_has(ph)) { cached++; continue; }
            j->keys[j->n] = ks[i]; j->ph[j->n] = ph; j->n++;
        }
    }
    if (!rt_env_on("RT_NOPRECOMPILE") && n1 + n2) {             /* (gx_render_warm_up: all of them, the player's own first) */
        warm_key = malloc(sizeof(tevkey) * (size_t)(n1 + n2));
        memcpy(warm_key, k1, sizeof(tevkey) * (size_t)n1); memcpy(warm_key + n1, k2, sizeof(tevkey) * (size_t)n2); nwarm = n1 + n2;
    }
    free(k1); free(k2);
    rt_log("gl", "shader precompile: %d known TEV configurations (%d of them shipped), %d already in shadercache.bin, %d to compile", known, n2, cached, j->n);
    if (rt_env_on("RT_NOPRECOMPILE")) j->n = 0;
    int sync = rt_env_on("RT_SYNC_SHADERS");
    if (sync) rt_log("gl", "RT_SYNC_SHADERS: a new configuration's program is compiled where it is first drawn");
    if (!j->n && sync) { free(j->keys); free(j->ph); free(j); return; }
    j->ctx = plat_gl_worker_create();
    if (!j->ctx) { rt_log("gl", "shader precompile: couldn't make a second GL context - compiled when first needed, as before"); free(j->keys); free(j->ph); free(j); return; }
    pc_total_n = j->n; pc_async = !sync;
    plat_thread_start(pc_worker, j);
}

static void program_locations(glprog *g, GLuint pr) {
    g->u_reg = glGetUniformLocation(pr, "uReg"); g->u_konst = glGetUniformLocation(pr, "uKonst"); g->u_aref = glGetUniformLocation(pr, "uAref");
    g->u_reg8 = glGetUniformLocation(pr, "uReg8"); g->u_konst8 = glGetUniformLocation(pr, "uKonst8");
    g->u_indmtx = glGetUniformLocation(pr, "uIndMtx"); g->u_cscale = glGetUniformLocation(pr, "uCScale");
    g->u_mapdim = glGetUniformLocation(pr, "uMapDim"); g->u_inddim = glGetUniformLocation(pr, "uIndDim"); g->u_lts = glGetUniformLocation(pr, "uLtS");
}
static glprog *program_make(const tevkey *k, const char *src, uint64_t ph) {
    GLuint pr = pcache_state > 0 ? pcache_get(ph) : 0;
    if (!pr) {
        static GLuint vs;
        if (!vs) vs = gl_compile(GL_VERTEX_SHADER, VS);
        GLuint fs = gl_compile(GL_FRAGMENT_SHADER, src);
        pr = glCreateProgram();
        if (pcache_state > 0) p_glProgramParameteri(pr, 0x8257 /* GL_PROGRAM_BINARY_RETRIEVABLE_HINT */, 1);
        glAttachShader(pr, vs); glAttachShader(pr, fs); glLinkProgram(pr);
        GLint ok = 0; glGetProgramiv(pr, GL_LINK_STATUS, &ok);
        if (!ok) { char log[2048]; glGetProgramInfoLog(pr, sizeof log, NULL, log); rt_log("gl", "link failed: %s", log); }
        glDeleteShader(fs);
        if (ok && pcache_state > 0) pcache_put(ph, pr);
    }
    glprog *g = calloc(1, sizeof *g);
    g->src = ph; g->prog = pr; g->flt = tev_float();
    glUseProgram(pr); gl_bound_prog = pr;
    program_locations(g, pr);
    int nst = k->nst & 255, nind = k->nind & LT_COUNT_MASK;
    for (int i = 0; i < nind; i++) { char nm[8]; snprintf(nm, sizeof nm, "uI%d", i); glUniform1i(glGetUniformLocation(pr, nm), 8 + i); }
    for (int s = 0; s < nst; s++) if (k->texen[s]) { char nm[8]; snprintf(nm, sizeof nm, "uT%d", s); glUniform1i(glGetUniformLocation(pr, nm), s); }
    progobj[nprogobj++] = g;
    if (nprogobj % 50 == 0) LOG("gl", "%d TEV programs", nprogobj);
    return g;
}
static uint32_t program_slot(const tevkey *k) {       /* where the configuration is, or would go */
    uint32_t h = (uint32_t)hash_bytes((const uint8_t *)k, sizeof *k);
    for (h %= NPROG; progs[h].prog && memcmp(&progs[h].key, k, sizeof *k); h = (h + 1) % NPROG) {}
    return h;
}
static glprog *program_by_src(uint64_t ph) { for (int i = 0; i < nprogobj; i++) if (progobj[i]->src == ph) return progobj[i]; return NULL; }
static glprog *program_add(uint32_t slot, const tevkey *k, const char *src, uint64_t ph) {
    glprog *g = program_by_src(ph);
    if (!g) g = program_make(k, src, ph);
    progs[slot].key = *k; progs[slot].prog = g; nprogs++;
    return g;
}

/* The uber shader (made once: from the cache, or compiled by the precompiler's thread) and the
   configurations drawn with it until their own program is in the cache: each has a glprog of its
   own (so batches tell them apart) that points at the uber one (whose GL program and uniform
   values it uses) and holds its key as uKey's values. */
static int gl_cur_ok;                  /* (the batching's: the current draw state is up to date) */
static glprog *uber_prog;
static glprog **pend; static int npend, cappend;
static uint32_t pend_seen;             /* pc_ready_gen when the pending ones were last looked at */
static const glprog *uber_key_in;      /* whose key the uber program's uKey holds */
static glprog *uber_get(void) {
    if (uber_prog || pcache_state <= 0) return uber_prog;
    GLuint pr = 0;
    if (pc_async && pcache_has(uber_ph)) pr = pcache_get(uber_ph);
    if (!pr && uber_all > 0) {                                  /* (testing: no waiting for the thread) */
        static GLuint vs; if (!vs) vs = gl_compile(GL_VERTEX_SHADER, VS);
        char *src = tev_uber_source(); GLuint fs = gl_compile(GL_FRAGMENT_SHADER, src); free(src);
        pr = glCreateProgram(); glAttachShader(pr, vs); glAttachShader(pr, fs); glLinkProgram(pr); glDeleteShader(fs);
        GLint ok = 0; glGetProgramiv(pr, GL_LINK_STATUS, &ok); if (!ok) { glDeleteProgram(pr); pr = 0; }
    }
    if (!pr) return NULL;
    glprog *g = calloc(1, sizeof *g);
    g->src = uber_ph; g->prog = pr; g->ukey = calloc(UBER_KEY_INTS, sizeof(GLint));
    glUseProgram(pr); gl_bound_prog = pr;
    program_locations(g, pr);
    g->u_key = glGetUniformLocation(pr, "uKey");
    for (int s = 0; s < 8; s++) { char nm[8]; snprintf(nm, sizeof nm, "uT%d", s); glUniform1i(glGetUniformLocation(pr, nm), s); }
    for (int i = 0; i < 4; i++) { char nm[8]; snprintf(nm, sizeof nm, "uI%d", i); glUniform1i(glGetUniformLocation(pr, nm), 8 + i); }
    uber_prog = g;
    rt_log("gl", "uber shader ready: configurations without a program yet are drawn with it");
    return g;
}
static glprog *pend_make(uint32_t slot, const tevkey *k, uint64_t ph, glprog *u) {
    glprog *g = calloc(1, sizeof *g);
    *g = *u; g->shared = u; g->src = ph; g->slot = slot; g->ucache_ok = 0;
    g->ukey = calloc(UBER_KEY_INTS, sizeof(GLint)); memcpy(g->ukey, k, sizeof *k);
    progs[slot].key = *k; progs[slot].prog = g; nprogs++;
    if (npend == cappend) { cappend = cappend ? cappend * 2 : 64; pend = realloc(pend, sizeof *pend * (size_t)cappend); }
    pend[npend++] = g;
    return g;
}
/* the pending configurations whose program the thread has made since: their own program from now on
   (the glprog drawn with until now stays: queued batches may still point at it) */
static void pend_update(void) {
    uint32_t gen = __atomic_load_n(&pc_ready_gen, __ATOMIC_ACQUIRE);
    if (gen == pend_seen || uber_all > 0) return;
    pend_seen = gen;
    for (int i = 0; i < npend; i++) {
        glprog *p = pend[i];
        if (!program_by_src(p->src) && !pcache_has(p->src)) continue;
        uint64_t t0 = rt_now_ns();
        tevkey k = progs[p->slot].key;
        char *src = tev_fs_source(&k);
        glprog *g = program_by_src(p->src); if (!g) g = program_make(&k, src, p->src);
        free(src);
        progs[p->slot].prog = g;
        pend[i--] = pend[--npend];
        gl_cur_ok = 0;                                          /* (the current state may hold it) */
        g_compile_ns += rt_now_ns() - t0; g_render_total_ns += rt_now_ns() - t0; perf_span_done(PS_SHADER, t0, "its own program, made in the background");
    }
}
static glprog *gl_program(const tevkey *k) {
    uint32_t slot = program_slot(k);
    if (progs[slot].prog) return progs[slot].prog;
    if (nprogs >= NPROG - 1) return NULL;
    shaderkey_record(k);
    uint64_t t0 = rt_now_ns();
    if (!pcache_state) pcache_load();
    char *src = tev_fs_source(k);
    uint64_t ph = prog_hash(src);
    glprog *g = NULL;
    if ((pc_async || uber_all > 0) && (uber_all > 0 || (!program_by_src(ph) && !pcache_has(ph)))) {   /* not made yet: drawn with the uber shader meanwhile */
        glprog *u = uber_get();
        if (u) {
            g = pend_make(slot, k, ph, u);
            if (uber_all <= 0) pc_ask(ph, k);
            free(src);
            g_render_total_ns += rt_now_ns() - t0; perf_span_done(PS_SHADER, t0, "a new TEV configuration: drawn with the uber shader while its program compiles");
            return g;
        }
    }
    g = program_add(slot, k, src, ph);
    free(src);
    g_compile_ns += rt_now_ns() - t0; g_render_total_ns += rt_now_ns() - t0; perf_span_done(PS_SHADER, t0, "a TEV program used for the first time");
    return g;
}
/* The known configurations' programs, made while the render thread has nothing else to do (it calls
   this before it sleeps: one program a call, well under a millisecond from the cache). Until 0.1.108
   each was loaded from the cache when a frame first drew with it - a scene's first frame needs ten
   or twenty new ones at once. One whose binary isn't in the cache yet (the precompiler is at it) is
   left for later. 1: there may be more to do. */
static int tile_spare_make(void);
static int copies_warm_up(void);
int gx_render_warm_up(void) {
    if (tile_spare_make()) return 1;
    if (copies_warm_up()) return 1;
    { static int uber_tried; if (!uber_tried && pc_async && pcache_has(uber_ph)) { uber_tried = 1; uber_get(); return 1; } }   /* (ready before a frame needs it) */
    if (!warm_key) return 0;
    if (warm_at == nwarm) {                                   /* through the list: again once the precompiler has added some */
        if (!warm_left) { rt_log("gl", "shaders loaded ahead: %d programs for %d configurations", nprogobj, nprogs); free(warm_key); warm_key = NULL; return 0; }
        if (npcache == warm_seen) return 0;
        nwarm = warm_left; warm_at = warm_left = 0;
    }
    if (!warm_at) warm_seen = npcache;
    tevkey k = warm_key[warm_at++];
    uint32_t slot = program_slot(&k);
    if (progs[slot].prog || nprogs >= NPROG - 1) return 1;
    uint64_t t0 = perf_now();
    char *src = tev_fs_source(&k); uint64_t ph = fnv64(src, fnv64(VS, 0xCBF29CE484222325ull));
    if (pcache_has(ph)) program_add(slot, &k, src, ph); else warm_key[warm_left++] = k;
    free(src);
    perf_span_done(PS_SHADER, t0, "loaded ahead");
    return 1;
}


/* ------------------------------------------------------------------ batching
 * Each draw's complete GL state (program, uniforms, textures, raster state) is captured in a
 * plain struct. Consecutive draws with identical state are appended to one CPU-side vertex +
 * index buffer and submitted with a single glDrawElements. The state is only recomputed when a
 * BP register changed since the previous draw (g_gx_state_gen). A batch is flushed on a state
 * change, before EFB reads/clears/copies, before a texture it might use is re-uploaded, and
 * when the buffers fill up. */
typedef struct {
    glprog *pg;
    int ntex;
    gluni u;
    GLuint tex[12], smp[12];       /* units 0-7: TEV stages, 8-11: indirect maps */
    int blend, eq; GLenum sf, df, sfa, dfa; int bconst, dstconst_en; int cmask; int zen, zfn, zupd; int cull; int sc[4];
    int filter;                    /* a mod's (filters[] + 1), 0 none */
    int alpha;                     /* what the source alpha is known to be: AL_... (state_alpha) */
} glstate;

static glstate gl_cur, gl_bst;          /* current draw state / state of the pending batch */
static uint32_t gl_cur_gen = 0xFFFFFFFFu; static int gl_cur_ok;
static int bpending;
static uint8_t *bvbuf; static size_t bvlen, bvcap; static uint32_t bvcount;
static uint32_t *bibuf; static size_t bilen, bicap;
static GLuint bound_tex[16], bound_smp[16]; static int active_unit = -1;
static int enabled_tex = -1;
extern uint32_t g_gx_state_gen;
uint64_t g_perf_flush_ns; uint32_t g_perf_batches;
static void gl_flush(void);
static int gl_pending(void);
static int gl_queued(GLuint tex);
static GLuint gc_lookup(int map, uint32_t *w, uint32_t *h);
static int gl_tile_hd;
static GLuint tile_hires(int i);

/* ------------------------------------------------------------------ textures */
/* texture filtering (options menu): 0 nearest, 1 bilinear (as the game asks), 2..5 anisotropic
   2x/4x/8x/16x (game textures get mipmaps) */
static int gl_filter = 1;
static void gl_apply_filter(void);
typedef struct { GLuint tex; uint64_t ver, pver; } gltexslot;
static gltexslot gltex[TEXCACHE];
static void gl_unit(int u) { if (active_unit != u) { glActiveTexture(GL_TEXTURE0 + u); active_unit = u; } }
/* upload a loaded custom texture (all its mip levels, or generated ones) */
static GLuint hd_upload(hdtex *e) {
    GLuint t; glGenTextures(1, &t);
    gl_unit(15); glBindTexture(GL_TEXTURE_2D, t); bound_tex[15] = t;
    while (glGetError()) {}
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    int compressed = e->fmt >= HD_BC1;
    for (int l = 0; l < e->nlev; l++) {
        const uint8_t *d = e->data + e->lev[l].off;
        if (!compressed) glTexImage2D(GL_TEXTURE_2D, l, GL_RGBA8, e->lev[l].w, e->lev[l].h, 0, e->fmt == HD_RGBA8 ? GL_RGBA : GL_BGRA, GL_UNSIGNED_BYTE, d);
        else {
            static const GLenum cf[] = {0, 0, 0, 0x83F1, 0x83F2, 0x83F3, 0x8E8C};
            glCompressedTexImage2D(GL_TEXTURE_2D, l, cf[e->fmt], e->lev[l].w, e->lev[l].h, 0, (GLsizei)e->lev[l].size, d);
        }
    }
    if (e->nlev == 1 && !compressed) glGenerateMipmap(GL_TEXTURE_2D);
    else glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, e->nlev - 1);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    free(e->data); e->data = NULL;
    if (glGetError()) { glDeleteTextures(1, &t); bound_tex[15] = 0; e->state = HD_FAILED; rt_log("hdtex", "GPU rejected %s", e->path); return 0; }
    e->gltex = t; e->state = HD_UPLOADED;
    return t;
}
static GLuint gl_texture(texent *t, int *is_hd) {
    *is_hd = 0;
    if (t->hd) {                              /* custom texture from a pack */
        hdtex *e = t->hd;
        if (e->state == HD_UPLOADED) { *is_hd = 1; return e->gltex; }
        if (e->state == HD_READY) { GLuint h = hd_upload(e); if (h) { *is_hd = 1; return h; } }
        else if (e->state == HD_IDLE) hd_request(e);
    }
    gltexslot *g = &gltex[t - texcache];
    if (!g->tex) glGenTextures(1, &g->tex);
    if (g->ver != t->ver) {                   /* (re)decoded since last upload */
        if (gl_queued(g->tex)) gl_flush();    /* queued batches still sample the old contents */
        gl_unit(15); glBindTexture(GL_TEXTURE_2D, g->tex); bound_tex[15] = g->tex;
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, t->w, t->h, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, t->px);
        if (gl_filter >= 2) { glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 1000); glGenerateMipmap(GL_TEXTURE_2D); }
        else glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
        g->ver = t->ver; g->pver = t->pver; t->upd_y0 = t->upd_y1 = 0;
    } else if (g->pver != t->pver && t->upd_y1 > t->upd_y0) {   /* some rows changed in place */
        if (gl_queued(g->tex)) gl_flush();
        gl_unit(15); glBindTexture(GL_TEXTURE_2D, g->tex); bound_tex[15] = g->tex;
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, (GLint)t->upd_y0, (GLsizei)t->w, (GLsizei)(t->upd_y1 - t->upd_y0), GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, t->px + (size_t)t->upd_y0 * t->w);
        if (gl_filter >= 2) glGenerateMipmap(GL_TEXTURE_2D);
        g->pver = t->pver; t->upd_y0 = t->upd_y1 = 0;
    }
    return g->tex;
}

/* ------------------------------------------------------------------ light textures at the internal resolution
 * Models are shaded with EGG's light textures: each frame EGG::LightTextureManager::
 * drawAndCaptureTexture draws every light texture (size x size, 32 x 32 in NSMBW) into the EFB -
 * per light a quad that reads the sphere normal map EGG::LightTexture::initialize built on the
 * CPU (size x size RGBA8, GX_NEAR, repeat: texel (x, y) holds the unit normal of a sphere of
 * radius size/2 at (x - size/2, size/2 - y), each component as 127 + 128 n in A (and R), B and G)
 * as an indirect texture and looks the result up in gradients - and copies it out; the models
 * then sample the copies with coordinates from their normals. At render_scale N the quad covers
 * size * N pixels and the copy is kept at that size (gl_copy_to_texture), but the normal map
 * still has size texels sampled nearest, so every normal fills an N x N block: the light texture
 * is made of N x N blocks and the models magnify them into the blocky shading. On a Wii (N = 1)
 * each pixel of the light texture had its own normal.
 * With settings.ini light_texture_hd = 1 (the default) a texture recognised as that normal map
 * by its content is replaced, on the GPU only, by the same map computed at size * N (each texel
 * the normal at its centre), so every pixel of the light texture gets its own normal again.
 * Nothing read back changes: the 1x read-backs (gl_read_efb, gc_materialize) take pixel (N/2, N/2)
 * of each N x N block, and those pixels (the program's lt_key part) fetch the game's own texel
 * the 1x lookup would - the map keeps it at texel (N/2, N/2) of each block - so every byte that
 * reaches RAM is what it was without this. 0 = the game's map. */
#define LT_NRM_BIAS 127.0f            /* the encoding of EGG's normal map (0x802C7D30): byte = 127 + 128 n, clamped */
#define LT_NRM_SCALE 128.0f
#define LT_NRM_TOLERANCE 2            /* recognising the map: largest difference per component (the game normalises with frsqrte) */
#define LT_MIN_SIZE 4                 /* the sizes LightTexture::initialize accepts: 4 .. 256 */
#define LT_MAX_SIZE 256
#define LT_NCACHE 4                   /* high-resolution maps kept (one per size in use) */
static int gl_lt_hd = 1;              /* settings.ini light_texture_hd */
typedef struct { uint32_t size; int scale; GLuint tex; } ltmap;
static ltmap lt_maps[LT_NCACHE]; static int lt_nmaps;
static uint64_t lt_checked[TEXCACHE];  /* texture version + 1 that lt_is_map describes */
static uint8_t lt_is_map[TEXCACHE];
/* the program key of an indirect map read through lt_hires's map: its wrap modes (1 .. 9; 0 = none) */
static int lt_key(int ws, int wt) { return 1 + ws + LT_WRAP_MODES * wt; }
static uint8_t lt_encode(float n) { float v = LT_NRM_BIAS + LT_NRM_SCALE * n; return v < 0 ? 0 : v > 255 ? 255 : (uint8_t)v; }
/* the normal map's value at (u, v) in texels of a size x size map, as 0xAARRGGBB (A = R = x, B = y, G = z) */
static uint32_t lt_normal_texel(uint32_t size, float u, float v) {
    float r = (float)(size / 2), dx = u - r, dy = r - v, d2 = dx * dx + dy * dy;
    float dz = d2 < r * r ? sqrtf(r * r - d2) : 0.0f, len = sqrtf(d2 + dz * dz);
    if (len > 0) { dx /= len; dy /= len; dz /= len; }
    uint8_t x = lt_encode(dx), y = lt_encode(dy), z = lt_encode(dz);
    return (uint32_t)x << 24 | (uint32_t)x << 16 | (uint32_t)z << 8 | y;
}
static int lt_recognise(texent *t) {
    int i = (int)(t - texcache);
    if (lt_checked[i] == t->ver + 1) return lt_is_map[i];
    int ok = t->fmt == 6 && t->w == t->h && t->w >= LT_MIN_SIZE && t->w <= LT_MAX_SIZE && !(t->w & (t->w - 1)) && t->px;
    for (uint32_t y = 0; ok && y < t->h; y++) for (uint32_t x = 0; ok && x < t->w; x++) {
        uint32_t a = t->px[y * t->w + x], b = lt_normal_texel(t->w, (float)x, (float)y);
        for (int sh = 0; sh < 32 && ok; sh += 8) ok = abs((int)(a >> sh & 255) - (int)(b >> sh & 255)) <= LT_NRM_TOLERANCE;
    }
    lt_checked[i] = t->ver + 1; lt_is_map[i] = (uint8_t)ok;
    if (ok) { static int logged; if (logged++ < 4) rt_log("gl", "light texture normal map %ux%u at %08X: drawn at %dx", t->w, t->h, t->addr, gl_scale); }
    return ok;
}
/* the GL texture to bind for indirect map t sampled with the game's filter (lin): its
   high-resolution normal map when it is EGG's, else gt */
static GLuint lt_hires(texent *t, int lin, GLuint gt) {
    if (!gl_lt_hd || gl_scale <= 1 || lin || gl_cmp || t->fmt != 6 || !lt_recognise(t)) return gt;
    uint32_t n = t->w; int S = gl_scale;
    for (int k = 0; k < lt_nmaps; k++) if (lt_maps[k].size == n && lt_maps[k].scale == S) return lt_maps[k].tex;
    ltmap *m = NULL;
    for (int k = 0; k < lt_nmaps && !m; k++) if (lt_maps[k].size == n) m = &lt_maps[k];   /* (that size at another scale: redone) */
    if (!m) { if (lt_nmaps == LT_NCACHE) return gt; m = &lt_maps[lt_nmaps++]; m->tex = 0; }
    size_t N = (size_t)n * S;
    uint32_t *px = malloc(N * N * 4); if (!px) return gt;
    for (size_t Y = 0; Y < N; Y++) for (size_t X = 0; X < N; X++)   /* (texel x of the game's map is the normal at x: texel X here, at (X + 0.5) / S - 0.5) */
        px[Y * N + X] = (X % S == (size_t)S / 2 && Y % S == (size_t)S / 2) ? t->px[(Y / S) * n + X / S]     /* (what the read-back's pixels fetch) */
                      : lt_normal_texel(n, ((float)X + 0.5f) / S - 0.5f, ((float)Y + 0.5f) / S - 0.5f);
    if (gl_pending()) gl_flush();
    if (!m->tex) glGenTextures(1, &m->tex);
    gl_unit(15); glBindTexture(GL_TEXTURE_2D, m->tex); bound_tex[15] = m->tex;
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, (GLsizei)N, (GLsizei)N, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, px);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);             /* (no mipmaps: complete under any filter) */
    free(px);
    m->size = n; m->scale = S;
    return m->tex;
}

/* ------------------------------------------------------------------ init */
static void rings_init(void);
static void tev_check(void);
static void tw_init(void);
static int gl_init(void) {
    if (!plat_gl_create() || !gl_load()) return 0;
    gl_scale = rt_setting("render_scale", 2); if (gl_scale < 1) gl_scale = 1; if (gl_scale > 8) gl_scale = 8;
    rt_log("gl", "OpenGL renderer: %s | %s", (const char *)glGetString(GL_RENDERER), (const char *)glGetString(GL_VERSION));
    glGenTextures(1, &gl_color); glBindTexture(GL_TEXTURE_2D, gl_color);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, SW, SH, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);
    glGenRenderbuffers(1, &gl_depth); glBindRenderbuffer(GL_RENDERBUFFER, gl_depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, SW, SH);
    glGenFramebuffers(1, &gl_fbo); glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, gl_color, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, gl_depth);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) { rt_log("gl", "framebuffer incomplete"); return 0; }
    glViewport(0, 0, SW, SH);
    rt_log("gl", "internal resolution %dx%d (%dx)", SW, SH, gl_scale);
    glClearColor(0, 0, 0, 0); glClearDepth(1.0); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    tw_init();
    glEnable(GL_DEPTH_CLAMP); glEnable(GL_SCISSOR_TEST); glFrontFace(GL_CW);
    glGenVertexArrays(1, &gl_vao); glBindVertexArray(gl_vao);
    glGenBuffers(1, &gl_vbo); glBindBuffer(GL_ARRAY_BUFFER, gl_vbo);
    glGenBuffers(1, &gl_ibo); glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gl_ibo);
    rings_init();
    for (int i = 3; i <= 10; i++) glVertexAttrib4f(i, 0, 0, 1, 1);
    glEnableVertexAttribArray(0); glEnableVertexAttribArray(1); glEnableVertexAttribArray(2);
    static const GLint wrap[3] = {GL_CLAMP_TO_EDGE, GL_REPEAT, GL_MIRRORED_REPEAT};
    for (int s = 0; s < 3; s++) for (int t = 0; t < 3; t++) for (int l = 0; l < 2; l++) {
        GLuint sm; glGenSamplers(1, &sm);
        glSamplerParameteri(sm, GL_TEXTURE_WRAP_S, wrap[s]); glSamplerParameteri(sm, GL_TEXTURE_WRAP_T, wrap[t]);
        glSamplerParameteri(sm, GL_TEXTURE_MIN_FILTER, l ? GL_LINEAR : GL_NEAREST); glSamplerParameteri(sm, GL_TEXTURE_MAG_FILTER, l ? GL_LINEAR : GL_NEAREST);
        gl_samplers[s][t][l] = sm;
    }
    for (int s = 0; s < 3; s++) for (int t = 0; t < 3; t++) {        /* custom textures: trilinear */
        GLuint sm; glGenSamplers(1, &sm);
        glSamplerParameteri(sm, GL_TEXTURE_WRAP_S, wrap[s]); glSamplerParameteri(sm, GL_TEXTURE_WRAP_T, wrap[t]);
        glSamplerParameteri(sm, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); glSamplerParameteri(sm, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        gl_samplers_hd[s][t] = sm;
    }
    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    gl_filter = rt_setting("texture_filter", 1); if (gl_filter < 0 || gl_filter > 5) gl_filter = 1;
    gl_apply_filter();
    gl_lt_hd = rt_setting("light_texture_hd", 1) != 0;
    gl_tile_hd = rt_setting("animated_tiles_hd", 1) != 0;
    tev_check();
    shader_precompile_start();
    return 1;
}
static void gl_apply_filter(void) {
    static const float aniso[6] = {1, 1, 2, 4, 8, 16};
    float an = aniso[gl_filter];
    for (int s = 0; s < 3; s++) for (int t = 0; t < 3; t++) {
        for (int l = 0; l < 2; l++) {
            GLuint sm = gl_samplers[s][t][l];
            int lin = gl_filter != 0 && l;
            glSamplerParameteri(sm, GL_TEXTURE_MIN_FILTER, !lin ? GL_NEAREST : gl_filter >= 2 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
            glSamplerParameteri(sm, GL_TEXTURE_MAG_FILTER, lin ? GL_LINEAR : GL_NEAREST);
            glSamplerParameterf(sm, 0x84FE, lin ? an : 1.0f);         /* GL_TEXTURE_MAX_ANISOTROPY */
        }
        GLuint sm = gl_samplers_hd[s][t];
        glSamplerParameteri(sm, GL_TEXTURE_MIN_FILTER, gl_filter == 0 ? GL_NEAREST_MIPMAP_NEAREST : GL_LINEAR_MIPMAP_LINEAR);
        glSamplerParameteri(sm, GL_TEXTURE_MAG_FILTER, gl_filter == 0 ? GL_NEAREST : GL_LINEAR);
        glSamplerParameterf(sm, 0x84FE, an);
    }
    while (glGetError()) {}                                   /* (anisotropy unsupported: ignored) */
}
static void gl_set_filter(int mode) {
    if (mode < 0 || mode > 5 || mode == gl_filter) return;
    gl_flush();
    int remip = (mode >= 2) != (gl_filter >= 2);
    gl_filter = mode; gl_apply_filter();
    if (remip) for (int i = 0; i < TEXCACHE; i++) gltex[i].ver = 0;   /* re-upload with / without mipmaps */
    rt_log("gl", "texture filtering %d", mode);
}

/* ------------------------------------------------------------------ state */
static const GLenum gl_cmpfn[8] = {GL_NEVER, GL_LESS, GL_EQUAL, GL_LEQUAL, GL_GREATER, GL_NOTEQUAL, GL_GEQUAL, GL_ALWAYS};
static GLenum blend_factor(int f, int src, int has_alpha) {
    switch (f) {
    case 0: return GL_ZERO; case 1: return GL_ONE;
    case 2: return src ? GL_DST_COLOR : GL_SRC_COLOR; case 3: return src ? GL_ONE_MINUS_DST_COLOR : GL_ONE_MINUS_SRC_COLOR;
    case 4: return GL_SRC_ALPHA; case 5: return GL_ONE_MINUS_SRC_ALPHA;
    case 6: return has_alpha ? GL_DST_ALPHA : GL_ONE; default: return has_alpha ? GL_ONE_MINUS_DST_ALPHA : GL_ZERO;
    }
}
static struct { int valid; int blend, eq; GLenum sf, df, sfa, dfa; int bconst; int cmask; int zen, zfn, zupd; int cull; int sc[4]; } gls;
static int dbg_nodepth = -1, dbg_nocull, dbg_noblend, dbg_nobatch;

/* raster state (blend, masks, depth, cull, scissor) from the BP registers */
static void gl_state_raster(glstate *st) {
    uint32_t cm = bp(0x41), zm = bp(0x40);
    if (dbg_nodepth < 0) { dbg_nodepth = getenv("RT_GLNODEPTH") != NULL; dbg_nocull = getenv("RT_GLNOCULL") != NULL; dbg_noblend = getenv("RT_GLNOBLEND") != NULL;
                           dbg_nobatch = getenv("RT_GLNOBATCH") != NULL; }
    if (dbg_nodepth) zm &= ~1u; if (dbg_noblend) cm &= ~1u;
    int has_alpha = (bp(0x43) & 7) == 1;
    int blend = cm & 1, bsub = (cm >> 11) & 1, sf = (cm >> 8) & 7, df = (cm >> 5) & 7;
    int dstconst_en = (bp(0x42) >> 8) & 1, dstconst = bp(0x42) & 255;
    int en = 0, eq = GL_FUNC_ADD; GLenum s = GL_ONE, d = GL_ZERO, sa, da;
    if (blend && bsub) { en = 1; eq = GL_FUNC_REVERSE_SUBTRACT; s = GL_ONE; d = GL_ONE; }
    else if (blend) { en = 1; s = blend_factor(sf, 1, has_alpha); d = blend_factor(df, 0, has_alpha); }
    sa = s; da = d;
    if (dstconst_en) { en = 1; sa = GL_CONSTANT_ALPHA; da = GL_ZERO; if (eq == GL_FUNC_REVERSE_SUBTRACT) { eq = GL_FUNC_ADD; s = GL_ONE; d = GL_ZERO; } }
    st->blend = en;
    if (en) { st->eq = eq; st->sf = s; st->df = d; st->sfa = sa; st->dfa = da; }
    st->dstconst_en = dstconst_en; if (dstconst_en) st->bconst = dstconst;
    st->cmask = ((cm >> 3) & 1) | (((cm >> 4) & 1) << 1);
    st->zen = zm & 1; st->zfn = st->zen ? (zm >> 1) & 7 : 0; st->zupd = (zm >> 4) & 1;
    /* GX "front" = clockwise as seen on screen; the y flip keeps the picture upright, so it is clockwise in GL too */
    st->cull = dbg_nocull ? 0 : (bp(0x00) >> 14) & 3;
    setup_scissor();
    st->sc[0] = scissor_l; st->sc[1] = EFB_H - 1 - scissor_b; st->sc[2] = scissor_r - scissor_l + 1; st->sc[3] = scissor_b - scissor_t + 1;
    if (st->sc[2] < 0) st->sc[2] = 0; if (st->sc[3] < 0) st->sc[3] = 0;
    st->filter = st->zen ? filter_now : 0;                      /* (it goes by depth what is covered) */
}
/* EFB coordinates in the framebuffer drawn into: the EFB's own, or a filter's (FLT_SAMPLES to one of its pixels) */
#define FLT_SAMPLES 4
static int flt_px;                                              /* the filter's pixel size (hundredths) while its models are drawn, else 0 */
static int fbx(int v) { return flt_px ? (v * FLT_SAMPLES * 100 + flt_px / 2) / flt_px : v * gl_scale; }

static void gl_apply_raster(const glstate *st) {
    if (!gls.valid || st->blend != gls.blend) { if (st->blend) glEnable(GL_BLEND); else glDisable(GL_BLEND); gls.blend = st->blend; }
    if (st->blend && (!gls.valid || st->eq != gls.eq || st->sf != gls.sf || st->df != gls.df || st->sfa != gls.sfa || st->dfa != gls.dfa)) {
        glBlendEquation(st->eq); glBlendFuncSeparate(st->sf, st->df, st->sfa, st->dfa);
        gls.eq = st->eq; gls.sf = st->sf; gls.df = st->df; gls.sfa = st->sfa; gls.dfa = st->dfa;
    }
    if (st->dstconst_en && (!gls.valid || gls.bconst != st->bconst)) { glBlendColor(0, 0, 0, st->bconst / 255.0f); gls.bconst = st->bconst; }
    if (!gls.valid || st->cmask != gls.cmask) { glColorMask(st->cmask & 1, st->cmask & 1, st->cmask & 1, (st->cmask >> 1) & 1); gls.cmask = st->cmask; }
    if (!gls.valid || st->zen != gls.zen) { if (st->zen) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST); gls.zen = st->zen; }
    if (st->zen && (!gls.valid || st->zfn != gls.zfn)) { glDepthFunc(gl_cmpfn[st->zfn]); gls.zfn = st->zfn; }
    if (!gls.valid || st->zupd != gls.zupd) { glDepthMask(st->zupd); gls.zupd = st->zupd; }
    if (!gls.valid || st->cull != gls.cull) {
        if (!st->cull) glDisable(GL_CULL_FACE);
        else { glEnable(GL_CULL_FACE); glCullFace(st->cull == 1 ? GL_BACK : st->cull == 2 ? GL_FRONT : GL_FRONT_AND_BACK); }
        gls.cull = st->cull;
    }
    if (!gls.valid || memcmp(st->sc, gls.sc, sizeof st->sc)) { { int sx = fbx(st->sc[0]), sy = fbx(st->sc[1]); glScissor(sx, sy, fbx(st->sc[0] + st->sc[2]) - sx, fbx(st->sc[1] + st->sc[3]) - sy); } memcpy(gls.sc, st->sc, sizeof st->sc); }
    gls.valid = 1;
}

/* What a draw blended by the source alpha needn't do: where that alpha is 0 it changes nothing, and if it is 255
   everywhere there is nothing to blend with (reading the picture back costs a GPU about as much as writing
   it). Known from the alpha's way through the TEV stages, as the range it can be in (lo, hi), with the textures'
   ranges and the vertices' first colour at 0, at 255, or anything. */
enum { AL_NONE = 1, AL_NONE_AT_0 = 2, AL_FULL = 4, AL_FULL_AT_255 = 8 };
typedef struct { int lo, hi; } arange;
static arange ar_low8(arange a) { if (a.lo >= 0 && a.hi <= 255) return a; if (a.lo == a.hi) return (arange){a.lo & 255, a.lo & 255}; return (arange){0, 255}; }
static arange alpha_range(const tevkey *k, arange ras, const arange *tex) {
    arange r[4]; for (int i = 0; i < 4; i++) r[i].lo = r[i].hi = tev_reg[i].a;
    for (int s = 0; s < (int)(k->nst & 255); s++) {
        uint32_t a = k->a[s], ksel = (k->ksel[s / 2] >> ((s & 1) ? 14 : 4) >> 5) & 31;
        int bias = (a >> 16) & 3, op = (a >> 18) & 1, clamp = (a >> 19) & 1, scale = (a >> 20) & 3, dst = (a >> 22) & 3, swap_a = (int)(k->ksel[(a & 3) * 2 + 1] >> 2) & 3;
        arange in[4];                                       /* a, b, c, d */
        for (int i = 0; i < 4; i++) {
            int sel = (int)(a >> (13 - 3 * i)) & 7; arange *v = &in[i];
            if (sel < 4) *v = r[sel];
            else if (sel == 4) *v = !k->texen[s] ? (arange){255, 255} : ((int)(k->ksel[((a >> 2) & 3) * 2 + 1] >> 2) & 3) == 3 ? tex[s] : (arange){0, 255};
            else if (sel == 5) *v = k->chan[s] > 1 ? (arange){0, 0} : k->chan[s] == 0 && swap_a == 3 ? ras : (arange){0, 255};
            else if (sel == 6) { static const int kv[8] = {255, 223, 191, 159, 128, 96, 64, 32}; int q = (int)ksel & 3, c = (int)(ksel - 16) >> 2;
                                 int x = ksel < 8 ? kv[ksel] : ksel < 16 ? 0 : c == 0 ? tev_konst[q].r : c == 1 ? tev_konst[q].g : c == 2 ? tev_konst[q].b : tev_konst[q].a; *v = (arange){x, x}; }
            else *v = (arange){0, 0};
        }
        arange C = ar_low8(in[2]), v;
        if (bias == 3) v = (arange){in[3].lo, in[3].hi + C.hi};     /* (a comparison: d, or d + c) */
        else {
            arange A = ar_low8(in[0]), B = ar_low8(in[1]); int c0 = C.lo + (C.lo >> 7), c1 = C.hi + (C.hi >> 7);
#define MIX(x, y, c) (((x) * (256 - (c)) + (y) * (c)) >> 8)
            int l0 = MIX(A.lo, B.lo, c0), l1 = MIX(A.lo, B.lo, c1), h0 = MIX(A.hi, B.hi, c0), h1 = MIX(A.hi, B.hi, c1);
#undef MIX
            int lo = l0 < l1 ? l0 : l1, hi = h0 > h1 ? h0 : h1, add = bias == 1 ? 128 : bias == 2 ? -128 : 0;
            v = op ? (arange){in[3].lo - hi + add, in[3].hi - lo + add} : (arange){in[3].lo + lo + add, in[3].hi + hi + add};
            if (scale == 3) { v.lo /= 2; v.hi /= 2; } else { v.lo *= 1 << scale; v.hi *= 1 << scale; }
        }
        int l = clamp ? 0 : -1024, h = clamp ? 255 : 1023;
        r[dst].lo = v.lo < l ? l : v.lo > h ? h : v.lo; r[dst].hi = v.hi < l ? l : v.hi > h ? h : v.hi;
    }
    r[0].lo = r[0].lo < 0 ? 0 : r[0].lo > 255 ? 255 : r[0].lo; r[0].hi = r[0].hi < 0 ? 0 : r[0].hi > 255 ? 255 : r[0].hi;
    return r[0];
}
/* the range of a decoded texture's alpha; not for one that EFB copies went into (those are on the GPU only) */
static struct { uint64_t ver, pver, copied; int lo, hi; } tex_al[TEXCACHE];
#define TEX_AL_MAX (1u << 18)                      /* bigger ones aren't looked at: tilesets, 0..255 as a rule */
static arange tex_alpha(const texent *t) {
    int i = (int)(t - texcache);
    if (!t->px || t->hd || t->w * t->h > TEX_AL_MAX || tex_al[i].copied == t->ver) return (arange){0, 255};
    if (tex_al[i].ver != t->ver || tex_al[i].pver != t->pver) {
        uint32_t lo = 0xFFFFFFFFu, hi = 0; for (uint32_t n = 0; n < t->w * t->h; n++) { uint32_t c = t->px[n]; lo = c < lo ? c : lo; hi = c > hi ? c : hi; }
        tex_al[i].ver = t->ver; tex_al[i].pver = t->pver; tex_al[i].lo = (int)(lo >> 24); tex_al[i].hi = (int)(hi >> 24);
    }
    return (arange){tex_al[i].lo, tex_al[i].hi};
}
static int alpha_blended(const glstate *st) {      /* source alpha and its rest (or 1); the alpha too, if it is written */
    static int off = -1; if (off < 0) off = rt_env_on("RT_GLBLENDALL");
    return !off && !st->filter && st->blend && st->eq == GL_FUNC_ADD && st->sf == GL_SRC_ALPHA && (st->df == GL_ONE_MINUS_SRC_ALPHA || st->df == GL_ONE)
        && (!(st->cmask & 2) || (st->sfa == st->sf && st->dfa == st->df));
}
static int state_alpha(const tevkey *k, const glstate *st, const arange *tex) {
    int none = !(st->zen && st->zupd), full = st->df == GL_ONE_MINUS_SRC_ALPHA;       /* (none: the depth would still be written) */
    arange any = alpha_range(k, (arange){0, 255}, tex);
    if (any.hi == 0) return none ? AL_NONE : 0;
    if (any.lo == 255) return full ? AL_FULL : 0;
    return (none && alpha_range(k, (arange){0, 0}, tex).hi == 0 ? AL_NONE_AT_0 : 0) | (full && alpha_range(k, (arange){255, 255}, tex).lo == 255 ? AL_FULL_AT_255 : 0);
}

/* everything a draw needs, from the current BP state; returns 0 if the draw can't be rendered */
static int gl_build_state(glstate *st) {
    memset(st, 0, sizeof *st);
    uint32_t gen = bp(0x00);
    int nst = ((gen >> 10) & 15) + 1, ntex = gen & 15; if (ntex > 8) ntex = 8;
    tevkey k; memset(&k, 0, sizeof k);
    k.nst = (uint32_t)nst;
    for (int s = 0; s < nst; s++) {
        uint32_t tref = bp(0x28 + s / 2) >> ((s & 1) * 12);
        k.c[s] = bp(0xC0 + 2 * s) & 0xFFFFFF; k.a[s] = bp(0xC1 + 2 * s) & 0xFFFFFF;
        k.texen[s] = (tref >> 6) & 1; k.coord[s] = (tref >> 3) & 7; k.chan[s] = (tref >> 7) & 7;
        if ((int)k.coord[s] >= ntex) k.coord[s] = 0;
    }
    for (int i = 0; i < 8; i++) k.ksel[i] = bp(0xF6 + i) & 0xFFFFFF;
    k.acmp = bp(0xF3) & 0xFF0000;
    k.nst |= (uint32_t)ntex << 8;
    int nind = (gen >> 16) & 7; if (nind > 4) nind = 4;
    k.nind = (uint32_t)nind;
    if (nind) { k.iref = bp(0x27) & 0xFFFFFF; k.ss0 = bp(0x25) & 0xFFFF; k.ss1 = bp(0x26) & 0xFFFF; }
    for (int s = 0; s < nst; s++) k.ind[s] = bp(0x10 + s) & 0x1FFFFF;
    /* indirect maps (on units 8..): first, as EGG's normal map changes the program (lt_hires) */
    GLuint itex[4], ismp[4]; uint32_t idim[4][2];
    for (int i = 0; i < nind; i++) {
        int map = (k.iref >> (6 * i)) & 7;
        int g = map >> 2, j = map & 3; uint32_t mode0 = bp((g ? 0xA0 : 0x80) + j);
        int ws = mode0 & 3, wt = (mode0 >> 2) & 3, lin = (mode0 >> 4) & 1; if (ws > 2) ws = 0; if (wt > 2) wt = 0;
        uint32_t tw, th; GLuint gt = gc_lookup(map, &tw, &th);
        int hd = 0, lt = 0;
        if (!gt) { texent *t = get_texture(map); gt = gl_texture(t, &hd); tw = t->w; th = t->h; if (!hd) { GLuint h = lt_hires(t, lin, gt); if (h != gt) { gt = h; lt = lt_key(ws, wt); } } }
        itex[i] = gt; ismp[i] = hd ? gl_samplers_hd[ws][wt] : gl_samplers[ws][wt][lin]; idim[i][0] = tw; idim[i][1] = th;
        k.nind |= (uint32_t)lt << (LT_KEY_SHIFT + LT_KEY_BITS * i);
    }
    extern uint64_t g_perf_key_ns; uint64_t tk1 = rt_now_ns();
    glprog *pg = gl_program(&k);
    g_perf_key_ns += rt_now_ns() - tk1;
    if (!pg) return 0;
    st->pg = pg; st->ntex = ntex;
    gl_state_raster(st);
    int blended = alpha_blended(st); arange tal[16]; for (int s = 0; s < 16; s++) tal[s] = (arange){0, 255};
    gluni *u = &st->u;
    for (int i = 0; i < 4; i++) {
        u->regs[i * 4] = tev_reg[i].r; u->regs[i * 4 + 1] = tev_reg[i].g; u->regs[i * 4 + 2] = tev_reg[i].b; u->regs[i * 4 + 3] = tev_reg[i].a;
        u->kon[i * 4] = tev_konst[i].r; u->kon[i * 4 + 1] = tev_konst[i].g; u->kon[i * 4 + 2] = tev_konst[i].b; u->kon[i * 4 + 3] = tev_konst[i].a;
    }
    u->aref[0] = (GLint)(bp(0xF3) & 255); u->aref[1] = (GLint)((bp(0xF3) >> 8) & 255);
    if (pg->u_cscale >= 0)
        for (int c = 0; c < 8; c++) { u->cs[c * 2] = (GLint)(((bp(0x30 + 2 * c) & 0xFFFF) + 1) * 128); u->cs[c * 2 + 1] = (GLint)(((bp(0x31 + 2 * c) & 0xFFFF) + 1) * 128); }
    if (pg->u_indmtx >= 0)
        for (int m = 0; m < 3; m++) {
            uint32_t col[3] = {bp(0x06 + 3 * m), bp(0x07 + 3 * m), bp(0x08 + 3 * m)};
            int scale = (int)(((col[0] >> 22) & 3) | (((col[1] >> 22) & 3) << 2) | (((col[2] >> 22) & 3) << 4));
            for (int j = 0; j < 3; j++) {
                int ma = (int)(col[j] & 0x7FF), mb = (int)((col[j] >> 11) & 0x7FF);
                if (ma & 0x400) ma -= 0x800; if (mb & 0x400) mb -= 0x800;
                u->im[(2 * m) * 4 + j] = ma; u->im[(2 * m + 1) * 4 + j] = mb;
            }
            u->im[(2 * m) * 4 + 3] = u->im[(2 * m + 1) * 4 + 3] = 17 - scale;
        }
    for (int i = 0; i < 8; i++) u->inddim[i] = 1;
    for (int i = 0; i < 32; i++) u->mapdim[i] = 1;
    u->lts[0] = gl_scale;
    /* indirect maps on units 8.., stage textures on unit s */
    for (int i = 0; i < nind; i++) {
        st->tex[8 + i] = itex[i]; st->smp[8 + i] = ismp[i];
        u->inddim[i * 2] = (GLint)idim[i][0]; u->inddim[i * 2 + 1] = (GLint)idim[i][1];
    }
    for (int s = 0; s < nst; s++) if (k.texen[s]) {
        uint32_t tref = bp(0x28 + s / 2) >> ((s & 1) * 12);
        int map = tref & 7;
        int g = map >> 2, i = map & 3; uint32_t mode0 = bp((g ? 0xA0 : 0x80) + i);
        int ws = mode0 & 3, wt = (mode0 >> 2) & 3, lin = (mode0 >> 4) & 1;
        if (ws > 2) ws = 0; if (wt > 2) wt = 0;
        uint32_t tw, th; GLuint gt = gc_lookup(map, &tw, &th);
        int hd = 0;
        if (!gt) { texent *t = get_texture(map); gt = gl_texture(t, &hd); tw = t->w; th = t->h;
                   if (!hd) { GLuint hr = tile_hires((int)(t - texcache)); if (hr) gt = hr; else if (blended) tal[s] = tex_alpha(t); } }   /* (with its EFB copies at the internal resolution) */
        st->tex[s] = gt; st->smp[s] = hd ? gl_samplers_hd[ws][wt] : gl_samplers[ws][wt][lin];
        u->mapdim[s * 2] = (GLint)tw; u->mapdim[s * 2 + 1] = (GLint)th;
    }
    if (blended) st->alpha = state_alpha(&k, st, tal);
    return 1;
}

/* ------------------------------------------------------------------ batch submission
 * Draws are queued, not drawn: a draw's vertex work (decode, transform, lighting, texgen) and
 * its batch's GL calls wait for the next sync - anything that needs the picture or changes GL
 * state the queued batches use: an EFB copy, read or clear, present, a texture re-upload,
 * GXDrawDone, full buffers (all of them call gl_flush). Then the vertex work of every queued draw
 * runs at once on every core (rt_threads.c), the vertices and indices go up in one upload each,
 * and the batches are drawn in order. Like the real GPU, a draw's indexed vertex data is read
 * then, not when it was issued; its inline data (in the reused command buffer or a display
 * list) is copied when queued, and so is the XF / CP state its transform reads (xfview) - the
 * vertex results are the same as transforming at once. RT_GLDEFER=0: transform at once. */
/* ---- the EFB's last 72 rows, below the picture, are the workshop where the game draws its animated tiles before
   copying them. They have a framebuffer of their own (tw_fbo: only as high as they are, in the same place; those rows
   of gl_fbo hold nothing then), so clearing the picture is clearing all of gl_fbo, and that a GPU does without
   touching the pixels: 0.02 ms instead of 0.77 for the colour at 4x on a weak card, once or twice a frame. What
   lies across both - a draw or a clear is made in both - and is more than that, a copy, puts them together again
   for good (efb_join). RT_GLONEEFB=1: one from the start. gl_flush is the only place where tw_fbo is bound. */
enum { TW_ROWS = EFB_H - 456 };
static int efb_split, efb_at;                    /* (efb_at: 1 while tw_fbo is bound) */
static void efb_bind(int tw) { if (efb_at != tw) { glBindFramebuffer(GL_FRAMEBUFFER, tw ? tw_fbo : gl_fbo); efb_at = tw; } }
static int efb_where(const int *sc) { return !efb_split || sc[1] >= TW_ROWS ? 1 : sc[1] + sc[3] <= TW_ROWS ? 2 : 3; }   /* a rectangle from the bottom left. 1: in gl_fbo, 2: in tw_fbo, 3: both */
static int efb_part(int sy, int h) { int r[4] = {0, EFB_H - (sy + h), 1, h}; return efb_where(r); }                      /* the same for rows from the top */
static void tw_storage(void) {
    glBindTexture(GL_TEXTURE_2D, tw_color); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, SW, TW_ROWS * gl_scale, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindRenderbuffer(GL_RENDERBUFFER, tw_depth); glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, SW, TW_ROWS * gl_scale);
}
static void tw_init(void) {
    if (rt_env_on("RT_GLONEEFB")) return;
    glGenTextures(1, &tw_color); glGenRenderbuffers(1, &tw_depth); tw_storage(); glBindTexture(GL_TEXTURE_2D, 0);
    glGenFramebuffers(1, &tw_fbo); glBindFramebuffer(GL_FRAMEBUFFER, tw_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tw_color, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, tw_depth);
    efb_split = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    if (efb_split) glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);      /* (as gl_init did in gl_fbo) */
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
}
static void efb_join(void) {                       /* (between two gl_flushes, or in one: any batch may follow) */
    if (!efb_split) return;
    efb_split = 0;
    glBindFramebuffer(GL_READ_FRAMEBUFFER, tw_fbo); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, gl_fbo);
    glDisable(GL_SCISSOR_TEST); glColorMask(1, 1, 1, 1); glDepthMask(1);
    glBlitFramebuffer(0, 0, SW, TW_ROWS * gl_scale, 0, 0, SW, TW_ROWS * gl_scale, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    glEnable(GL_SCISSOR_TEST); glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo); efb_at = 0; gls.valid = 0;
    rt_log("gl", "the EFB's last %d rows are used with the picture: one framebuffer for both from now on", TW_ROWS);
}
typedef struct { int kind, sc[4]; union { struct { int rect[4], prog, fmt, w, h; GLuint fbo, tex; } copy; struct { GLbitfield m; int cmask, amask; float c[4]; double z; } clear; }; } qop;
typedef struct { glstate st; size_t voff, ioff, icount; uint32_t nv; int pd0, pd1, op, want, unseen; float box[4]; } qbatch;
/* (nv: vertices; pd0, pd1: its draws in pd; op: 0, or 1 + a copy's or clear's place in qops; want, box: clean_plan; unseen: it changes nothing) */
static qop *qops; static int nqop, capqop;
enum { QOP_COPY = 1, QOP_CLEAR };
static qbatch *qb; static int nqb, capqb;
static int batch_pd0;
static size_t batch_voff, batch_ioff;            /* where the open batch's vertices / indices begin */
#include "rt_gxvert.inc"
typedef struct {
    const xfplan *P; const vfast *F; xfview V; const uint8_t *data;
    uint32_t count, ntex; size_t dst, stride;
    float vp[6];                                 /* viewport -> clip space: sx sy sz oz bx by */
    int want; float box[4]; int amin, amax;      /* what is wanted of its vertices: W_BOX bounds (box_*), W_ALPHA the first colour's least and greatest alpha */
} pdraw;
static pdraw *pd; static int npd, cappd;
static uint64_t pd_verts;
/* per-sync arena for what queued draws keep (plans, state copies, inline vertex data) */
typedef struct ablk { struct ablk *next; size_t used, cap; uint8_t *d; } ablk;
static ablk *arena_first, *arena_cur;
static void *arena_alloc(size_t n) {
    n = (n + 15) & ~(size_t)15;
    while (!arena_cur || arena_cur->used + n > arena_cur->cap) {
        if (arena_cur && arena_cur->next) { arena_cur = arena_cur->next; arena_cur->used = 0; continue; }
        ablk *k = calloc(1, sizeof *k); k->cap = n > (4u << 20) ? n : (4u << 20); k->d = malloc(k->cap);
        if (arena_cur) arena_cur->next = k; else arena_first = k;
        arena_cur = k;
    }
    void *r = arena_cur->d + arena_cur->used; arena_cur->used += n; return r;
}
static uint32_t arena_epoch = 1;                  /* (snapshots shared within one sync window only) */
static void arena_reset(void) { arena_cur = arena_first; if (arena_cur) arena_cur->used = 0; arena_epoch++; }
static void arena_trim(void *last, size_t n) {     /* the last allocation keeps only its first n bytes */
    n = (n + 15) & ~(size_t)15;
    if (arena_cur && (uint8_t *)last + n <= arena_cur->d + arena_cur->used && (uint8_t *)last >= arena_cur->d) arena_cur->used = (size_t)((uint8_t *)last - arena_cur->d) + n;
}
static void *arena_copy(const void *src, size_t n) { void *d = arena_alloc(n); memcpy(d, src, n); return d; }
/* a copy of some GX state shared by the queued draws until it is written (rt_gx.c generations) */
typedef struct { const void *p; uint32_t gen, epoch; } snapcache;
static const void *snap_shared(snapcache *c, uint32_t gen, const void *src, size_t n) {
    if (!c->p || c->gen != gen || c->epoch != arena_epoch) { c->p = arena_copy(src, n); c->gen = gen; c->epoch = arena_epoch; }
    return c->p;
}


static int gl_pending(void) { return bpending || nqb; }
/* does a queued draw sample this texture? A scene's first frames upload dozens of new ones: a sync for each (its vertex
   work, its own piece of the ring buffers, a fence) made up most of those frames, and nothing queued used the texture */
static int gl_state_uses(const glstate *s, GLuint tex) { for (int i = 0; i < 12; i++) if (s->tex[i] == tex) return 1; return 0; }
static int gl_queued(GLuint tex) {
    if (bpending && gl_state_uses(&gl_bst, tex)) return 1;
    for (int i = 0; i < nqb; i++) if (gl_state_uses(&qb[i].st, tex)) return 1;
    return 0;
}
static void gl_batch_close(void) {                 /* the open batch joins the queue */
    if (!bpending) return;
    bpending = 0;
    if (bilen == batch_ioff) return;
    if (nqb == capqb) { capqb = capqb ? capqb * 2 : 256; qb = realloc(qb, sizeof *qb * (size_t)capqb); }
    qbatch *q = &qb[nqb++]; q->st = gl_bst; q->voff = batch_voff; q->ioff = batch_ioff; q->icount = bilen - batch_ioff; q->nv = bvcount; q->pd0 = batch_pd0; q->pd1 = npd; q->op = q->want = q->unseen = 0;
}
/* clip-space vertices into the batch's interleaved layout (position, 2 colors, ntex x stq) */
static void pack_verts(const vtx *v, uint32_t count, uint8_t *o, size_t stride, int ntex, const float vp[6]) {
    float sx = vp[0], sy = vp[1], sz = vp[2], oz = vp[3], bx = vp[4], by = vp[5];
    for (uint32_t n = 0; n < count; n++, o += stride) {
        const vtx *s = &v[n];
        float *f = (float *)o;
        float wx = s->x * sx + bx * s->w, wy = s->y * sy + by * s->w, wz = s->z * sz + oz * s->w;
        f[0] = wx * (2.0f / EFB_W) - s->w;
        f[1] = s->w - wy * (2.0f / EFB_H);
        f[2] = wz * (2.0f / 16777215.0f) - s->w;
        f[3] = s->w;
        uint8_t *c = o + 16;
        for (int ch = 0; ch < 2; ch++) for (int q = 0; q < 4; q++) { float cv = s->col[ch][q]; c[ch * 4 + q] = cv <= 0 ? 0 : cv >= 255 ? 255 : (uint8_t)cv; }
        float *t = (float *)(o + 24);
        for (int tc = 0; tc < ntex; tc++) { t[tc * 3] = s->tex[tc][0]; t[tc * 3 + 1] = s->tex[tc][1]; t[tc * 3 + 2] = s->tex[tc][2]; }
    }
}
static int check_xform;                            /* RT_CHECKXFORM */
static uint8_t *bv_out;                            /* where this sync's vertices go: bvbuf, or the mapped vertex buffer */
static int bv_now;                                 /* some are in bvbuf already */
enum { W_BOX = 1, W_ALPHA = 2 };
static void verts_alpha(const uint8_t *o, uint32_t count, size_t stride, int *lo, int *hi) { for (uint32_t i = 0; i < count; i++) { int a = o[i * stride + 19]; if (a < *lo) *lo = a; if (a > *hi) *hi = a; } }
/* bounds in EFB pixels, from the bottom left: x0 y0 x1 y1 */
static void box_none(float *b) { b[0] = b[1] = 1e9f; b[2] = b[3] = -1e9f; }
static void box_all(float *b) { b[0] = b[1] = -1e9f; b[2] = b[3] = 1e9f; }
static void box_add(float *b, const float *a) { if (a[0] < b[0]) b[0] = a[0]; if (a[1] < b[1]) b[1] = a[1]; if (a[2] > b[2]) b[2] = a[2]; if (a[3] > b[3]) b[3] = a[3]; }
static void box_verts(float *b, const uint8_t *o, uint32_t count, size_t stride) {
    box_none(b);
    for (uint32_t i = 0; i < count; i++, o += stride) {
        const float *f = (const float *)o; float w = f[3], x = f[0] / w, y = f[1] / w;
        if (!(w > 0) || !(x > -1e6f && x < 1e6f && y > -1e6f && y < 1e6f)) { box_all(b); return; }      /* (behind the eye: anywhere) */
        x = (x + 1) * (EFB_W / 2.0f); y = (y + 1) * (EFB_H / 2.0f);
        float a[4] = {x - 1, y - 1, x + 1, y + 1}; box_add(b, a);
    }
}
static void run_pdraw(pdraw *d) {
    if (d->want) {                                 /* (not from the GPU's buffer: that is slow to read) */
        static _Thread_local uint8_t *o; static _Thread_local size_t ocap; size_t n = d->count * d->stride;
        if (n > ocap) { ocap = n * 2; o = realloc(o, ocap); }
        if (d->F) vf_run(d->F, &d->V, d->count, d->data, o, d->stride, d->vp);
        else { vtx *v = malloc(sizeof *v * (d->count + 1)); xform_draw(d->P, &d->V, d->count, d->data, v); pack_verts(v, d->count, o, d->stride, (int)d->ntex, d->vp); free(v); }
        if (d->want & W_BOX) box_verts(d->box, o, d->count, d->stride);
        if (d->want & W_ALPHA) { d->amin = 255; d->amax = 0; verts_alpha(o, d->count, d->stride, &d->amin, &d->amax); }
        memcpy(bv_out + d->dst, o, n); return;
    }
    if (d->F) { vf_run(d->F, &d->V, d->count, d->data, bv_out + d->dst, d->stride, d->vp); if (!check_xform) return; }
    static _Thread_local vtx *v; static _Thread_local uint32_t vcap;
    if (d->count > vcap) { vcap = d->count * 2; v = realloc(v, sizeof(vtx) * vcap); }
    xform_draw(d->P, &d->V, d->count, d->data, v);
    if (d->F) {
        static uint64_t ok, bad; uint8_t *o = malloc(d->count * d->stride); pack_verts(v, d->count, o, d->stride, (int)d->ntex, d->vp);
        int same = !memcmp(o, bv_out + d->dst, d->count * d->stride); uint64_t n = __atomic_add_fetch(same ? &ok : &bad, 1, __ATOMIC_RELAXED);
        if (!same && n <= 20) for (size_t i = 0; i < d->count * d->stride; i += 4) if (memcmp(o + i, bv_out + d->dst + i, 4)) {
            float a, b; memcpy(&a, o + i, 4); memcpy(&b, bv_out + d->dst + i, 4);
            rt_log("gl", "CHECKXFORM: vertex %u of %u, byte %u: %g is %g", (unsigned)(i / d->stride), d->count, (unsigned)(i % d->stride), a, b); break; }
        if (same && n % 2000000 == 0) rt_log("gl", "CHECKXFORM: %llu queued draws the same, %llu not", (unsigned long long)n, (unsigned long long)bad);
        free(o); return;
    }
    pack_verts(v, d->count, bv_out + d->dst, d->stride, (int)d->ntex, d->vp);
}
#define PD_CHUNK_VERTS 2048                        /* vertex work per parallel task (about 40 us) */
#define PD_HELPERS 3                               /* ... shared with so many other cores at most: a sync has 2 to 20 such tasks, and waking a
                                                      thread takes about as long as one (RT_THREADS=1: none) */
static int *pd_split; static int npd_split, cappd_split;
static void pd_task(int i, void *arg) { (void)arg; for (int k = pd_split[i]; k < pd_split[i + 1]; k++) run_pdraw(&pd[k]); }
static void run_pdraws(void) {
    if (!npd) return;
    if (pd_verts < 2 * PD_CHUNK_VERTS) { for (int k = 0; k < npd; k++) run_pdraw(&pd[k]); }
    else {
        int maxt = npd + 1;
        if (maxt + 1 > cappd_split) { cappd_split = maxt * 2 + 2; pd_split = realloc(pd_split, sizeof *pd_split * (size_t)cappd_split); }
        npd_split = 0; pd_split[0] = 0; uint64_t acc = 0;
        for (int k = 0; k < npd; k++) { acc += pd[k].count + 8; if (acc >= PD_CHUNK_VERTS) { pd_split[++npd_split] = k + 1; acc = 0; } }
        if (pd_split[npd_split] != npd) pd_split[++npd_split] = npd;
        plat_parallel_for_n(npd_split, PD_HELPERS, pd_task, NULL);
    }
    npd = 0; pd_verts = 0;
}
static void uni4f(GLint loc, GLsizei n, const GLint *v) { GLfloat f[16]; for (int i = 0; i < 4 * n; i++) f[i] = (GLfloat)v[i]; glUniform4fv(loc, n, f); }
static void uni4f8(GLint loc, GLsizei n, const GLint *v) { GLfloat f[16]; for (int i = 0; i < 4 * n; i++) f[i] = (GLfloat)(v[i] & 255); glUniform4fv(loc, n, f); }
static void uni2f(GLint loc, GLsizei n, const GLint *v) { (void)n; GLfloat f[2] = {(GLfloat)v[0], (GLfloat)v[1]}; glUniform2fv(loc, 1, f); }
static void gl_uniform1iv(GLint loc, GLsizei n, const GLint *v) { (void)n; glUniform1i(loc, v[0]); }   /* (one int: lts) */
static void gl_submit(const qbatch *q, size_t vbase, size_t ibase) {
    const glstate *st = &q->st;
    glprog *own = st->pg, *pg = own->shared ? own->shared : own;   /* (drawn with the uber shader: its program and uniform values) */
    gl_apply_raster(st);
    if (gl_bound_prog != pg->prog) { glUseProgram(pg->prog); gl_bound_prog = pg->prog; }
    if (own->shared && uber_key_in != own) { glUniform4iv(pg->u_key, UBER_KEY_VECS, own->ukey); uber_key_in = own; }
    const gluni *u = &st->u, *c = &pg->ucache; int ok = pg->ucache_ok;
#define UPD(field, loc, fn, n) if (loc >= 0 && (!ok || memcmp(u->field, c->field, sizeof u->field))) fn(loc, n, u->field)
    if (pg->flt) { UPD(regs, pg->u_reg, uni4f, 4); UPD(regs, pg->u_reg8, uni4f8, 4); UPD(kon, pg->u_konst, uni4f, 4); UPD(kon, pg->u_konst8, uni4f8, 4); UPD(aref, pg->u_aref, uni2f, 1); }
    else { UPD(regs, pg->u_reg, glUniform4iv, 4); UPD(kon, pg->u_konst, glUniform4iv, 4); UPD(aref, pg->u_aref, glUniform2iv, 1); }
    UPD(cs, pg->u_cscale, glUniform2iv, 8);
    UPD(im, pg->u_indmtx, glUniform4iv, 6);
    UPD(inddim, pg->u_inddim, glUniform2iv, 4);
    UPD(mapdim, pg->u_mapdim, glUniform2iv, 16);
    UPD(lts, pg->u_lts, gl_uniform1iv, 1);
#undef UPD
    pg->ucache = *u; pg->ucache_ok = 1;
    for (int unit = 0; unit < 12; unit++) {
        if (!st->tex[unit]) continue;
        if (bound_tex[unit] != st->tex[unit]) { gl_unit(unit); glBindTexture(GL_TEXTURE_2D, st->tex[unit]); bound_tex[unit] = st->tex[unit]; }
        if (bound_smp[unit] != st->smp[unit]) { glBindSampler(unit, st->smp[unit]); bound_smp[unit] = st->smp[unit]; }
    }
    /* the vertex layout: the same for the whole sync but for the number of texture coordinates */
    int ntex = st->ntex; GLsizei stride = (GLsizei)(24 + 12 * ntex);
    static size_t set_base = ~(size_t)0;
    if (enabled_tex != ntex || set_base != vbase) {
        const char *base = (const char *)(uintptr_t)vbase;
        glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, stride, base);
        glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, stride, base + 16);
        glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, stride, base + 20);
        for (int tc = 0; tc < ntex; tc++) {
            if (tc >= enabled_tex) glEnableVertexAttribArray(3 + tc);
            glVertexAttribPointer(3 + tc, 3, GL_FLOAT, GL_FALSE, stride, base + 24 + 12 * tc);
        }
        if (enabled_tex > ntex) for (int tc = ntex; tc < enabled_tex; tc++) glDisableVertexAttribArray(3 + tc);
        enabled_tex = ntex; set_base = vbase;
    }
    glDrawElementsBaseVertex(GL_TRIANGLES, (GLsizei)q->icount, GL_UNSIGNED_INT, (const void *)(uintptr_t)(ibase + q->ioff * 4), (GLint)(q->voff / (size_t)stride));
}
/* ---- mods' filters: the models are drawn into a picture of their own, FLT_SAMPLES x FLT_SAMPLES samples
 * to one of the filter's pixels; then those go into the EFB, each with the average colour and the nearest
 * depth of its samples if the model covers half of it. So what is in front of the model stays in front */
static GLuint flt_fbo, flt_color, flt_depth, flt_prog; static GLint flt_u_px, flt_u_dark, flt_u_light, flt_u_weight, flt_u_tone; static int flt_state;
#define FLT_W (EFB_W * FLT_SAMPLES)
#define FLT_H (EFB_H * FLT_SAMPLES)
static int flt_init(void) {
    static const char *vs = "#version 330 core\nvoid main() { gl_Position = vec4(gl_VertexID == 1 ? 3.0 : -1.0, gl_VertexID == 2 ? 3.0 : -1.0, 0.0, 1.0); }\n";
    static const char *fs = "#version 330 core\nuniform sampler2D uC, uZ; uniform ivec4 uPx, uDark, uLight, uWeight, uTone[8]; out vec4 o;\n"
        "void main() {\n"
        "  ivec2 b = ivec2(gl_FragCoord.xy * 100.0 / float(uPx.x)) * 4; vec4 s = vec4(0.0); float z = 1.0; int n = 0;\n"
        "  for (int i = 0; i < 16; i++) { ivec2 p = b + ivec2(i & 3, i >> 2); float d = texelFetch(uZ, p, 0).r; if (d < 1.0) { s += texelFetch(uC, p, 0); z = min(z, d); n++; } }\n"
        "  if (n < 8) discard;\n"
        "  s /= float(n);\n"
        "  vec3 c = mix(vec3(uDark.rgb), vec3(uLight.rgb), dot(s.rgb, vec3(0.299, 0.587, 0.114))) / 255.0;\n"
        "  c = mix(s.rgb, c, float(uDark.a) / 255.0);\n"
        "  if (uWeight.a > 0) {\n"                                 /* a palette */
        "    float l = dot(s.rgb, vec3(uWeight.rgb)) / float(uWeight.r + uWeight.g + uWeight.b) * 255.0; int t = 0;\n"
        "    for (int i = 1; i < uWeight.a; i++) if (l >= float(uTone[i].x)) t = i;\n"
        "    c = vec3(uTone[t].yzw) / 255.0;\n"
        "  }\n"
        "  o = vec4(c, s.a); gl_FragDepth = z;\n}\n";
    GLuint v = gl_compile(GL_VERTEX_SHADER, vs), f = gl_compile(GL_FRAGMENT_SHADER, fs); GLint ok = 0;
    if (!v || !f) return 0;
    flt_prog = glCreateProgram(); glAttachShader(flt_prog, v); glAttachShader(flt_prog, f); glLinkProgram(flt_prog);
    glGetProgramiv(flt_prog, GL_LINK_STATUS, &ok); if (!ok) return 0;
    glUseProgram(flt_prog); gl_bound_prog = flt_prog;
    glUniform1i(glGetUniformLocation(flt_prog, "uC"), 13); glUniform1i(glGetUniformLocation(flt_prog, "uZ"), 12);
    flt_u_px = glGetUniformLocation(flt_prog, "uPx"); flt_u_dark = glGetUniformLocation(flt_prog, "uDark"); flt_u_light = glGetUniformLocation(flt_prog, "uLight");
    flt_u_weight = glGetUniformLocation(flt_prog, "uWeight"); flt_u_tone = glGetUniformLocation(flt_prog, "uTone");
    glGenTextures(1, &flt_color); glGenTextures(1, &flt_depth);
    for (int i = 0; i < 2; i++) {
        gl_unit(12 + i); glBindTexture(GL_TEXTURE_2D, i ? flt_color : flt_depth); bound_tex[12 + i] = i ? flt_color : flt_depth;
        if (i) glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, FLT_W / 2, FLT_H / 2, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);
        else glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, FLT_W / 2, FLT_H / 2, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    }
    glGenFramebuffers(1, &flt_fbo); glBindFramebuffer(GL_FRAMEBUFFER, flt_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, flt_color, 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, flt_depth, 0);
    ok = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo); gls.valid = 0;
    return ok;
}
/* the queued batches i .. n-1 (one filter), their vertices at v and indices at x in the ring buffers */
static void flt_draw(int i, int n, size_t v, size_t x) {
    const mod_filter *f = &filters[qb[i].st.filter - 1].f; const mod_palette *pal = &filters[qb[i].st.filter - 1].p; int cmask = qb[i].st.cmask;
    float px = (float)f->pixel / 100;                           /* (2 or more: the picture has room for that) */
    /* where they are on the screen, in EFB pixels: only that much is cleared and looked at */
    float x0 = EFB_W, y0 = EFB_H, x1 = 0, y1 = 0;
    for (int k = i; k < n; k++) {
        size_t stride = 24 + 12 * (size_t)qb[k].st.ntex;
        for (size_t j = 0; j < qb[k].icount; j++) {
            float p[4]; memcpy(p, bvbuf + qb[k].voff + bibuf[qb[k].ioff + j] * stride, sizeof p);
            if (p[3] <= 0) { x0 = y0 = 0; x1 = EFB_W; y1 = EFB_H; continue; }
            float a = (p[0] / p[3] + 1) * (EFB_W / 2.0f), b = (p[1] / p[3] + 1) * (EFB_H / 2.0f);
            if (a < x0) x0 = a; if (a > x1) x1 = a; if (b < y0) y0 = b; if (b > y1) y1 = b;
        }
    }
    if (!(x1 > 0 && y1 > 0 && x0 < EFB_W && y0 < EFB_H)) return;
    /* (in the filter's pixels, one more on each side: they needn't end where the screen's do) */
    int l = x0 <= px ? 0 : (int)(x0 / px) - 1, t = y0 <= px ? 0 : (int)(y0 / px) - 1;
    int r = (int)((x1 >= EFB_W ? EFB_W : x1) / px) + 2, b = (int)((y1 >= EFB_H ? EFB_H : y1) / px) + 2;
    glBindFramebuffer(GL_FRAMEBUFFER, flt_fbo); flt_px = f->pixel; gls.valid = 0;
    glViewport(0, 0, fbx(EFB_W), fbx(EFB_H)); glScissor(l * FLT_SAMPLES, t * FLT_SAMPLES, (r - l) * FLT_SAMPLES, (b - t) * FLT_SAMPLES);
    glColorMask(1, 1, 1, 1); glDepthMask(1); glClearColor(0, 0, 0, 0); glClearDepth(1.0); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    for (int k = i; k < n; k++) gl_submit(&qb[k], v, x);
    flt_px = 0; gls.valid = 0;
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo); glViewport(0, 0, SW, SH); {
        int x = (int)((float)l * px * (float)gl_scale) + (l > 0), y = (int)((float)t * px * (float)gl_scale) + (t > 0);
        glScissor(x, y, (int)((float)r * px * (float)gl_scale) - x, (int)((float)b * px * (float)gl_scale) - y);
    }
    glDisable(GL_BLEND); glDisable(GL_CULL_FACE); glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LEQUAL); glDepthMask(1);
    glColorMask(cmask & 1, cmask & 1, cmask & 1, (cmask >> 1) & 1);
    glUseProgram(flt_prog); gl_bound_prog = flt_prog;
    if (bound_tex[12] != flt_depth) { gl_unit(12); glBindTexture(GL_TEXTURE_2D, flt_depth); bound_tex[12] = flt_depth; }
    if (bound_tex[13] != flt_color) { gl_unit(13); glBindTexture(GL_TEXTURE_2D, flt_color); bound_tex[13] = flt_color; }
    GLint p[4] = {f->pixel * gl_scale}, dark[4] = {f->dark[0], f->dark[1], f->dark[2], f->strength}, light[4] = {f->light[0], f->light[1], f->light[2]};
    glUniform4iv(flt_u_px, 1, p); glUniform4iv(flt_u_dark, 1, dark); glUniform4iv(flt_u_light, 1, light);
    GLint weight[4] = {pal->weight[0], pal->weight[1], pal->weight[2], pal->count}, tone[32];
    for (int k = 0; k < 8; k++) { tone[4 * k] = pal->tone[k].from; for (int j = 0; j < 3; j++) tone[4 * k + 1 + j] = pal->tone[k].color[j]; }
    glUniform4iv(flt_u_weight, 1, weight); glUniform4iv(flt_u_tone, 8, tone);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

uint64_t g_perf_sync_ns;                           /* sync time (counted as draws; enclosing timers leave it out) */
uint32_t g_perf_syncs;
/* The vertices and the indices go through a ring buffer each. A part of one is written again only
   once the GPU is done with it (a fence per part; after a whole round it always is, as a rule).
   Until 0.1.108 a full ring was given a new 32 MB buffer instead: every few frames in a busy
   scene, for as long as the driver takes to find one (15 ms with Mesa's llvmpipe). Without
   glFenceSync: still so. */
#define RING_PARTS 4
#define RING_WAIT_NS 1000000000ull                /* (a GPU that far behind is hung; go on) */
#define GL_SYNC_GPU_COMMANDS_COMPLETE_ 0x9117u
#define GL_SYNC_FLUSH_COMMANDS_BIT_ 1u
typedef struct { GLenum target; size_t size, off; void *fence[RING_PARTS]; int at; uint8_t *map; } glring;   /* at: the part being written; map: where it is in memory (rings_init) */
static glring vring = {GL_ARRAY_BUFFER, GL_VBO_SIZE}, iring = {GL_ELEMENT_ARRAY_BUFFER, GL_IBO_SIZE};
static struct {
    int state;                                    /* 1: on, -1: off */
    void *(GLAPIENTRY *fence)(GLenum, GLbitfield); GLenum (GLAPIENTRY *wait)(void *, GLbitfield, uint64_t); void (GLAPIENTRY *del)(void *);
} gsync;
static size_t ring_room(glring *r, size_t n) {    /* -> where the next n bytes go (the GPU is done with what was there) */
    size_t part = r->size / RING_PARTS;
    if (r->off + n > r->size) { if (gsync.state < 0) glBufferData(r->target, r->size, NULL, GL_STREAM_DRAW); r->off = 0; r->at = -1; }
    if (gsync.state > 0 && n) for (int last = (int)((r->off + n - 1) / part); r->at < last; ) {
        void **f = &r->fence[++r->at];
        if (*f) { gsync.wait(*f, GL_SYNC_FLUSH_COMMANDS_BIT_, RING_WAIT_NS); gsync.del(*f); *f = NULL; }
    }
    return r->off;
}
static void ring_put(glring *r, const void *data, size_t n) {      /* n bytes to where ring_room said */
    if (r->map) memcpy(r->map + r->off, data, n); else glBufferSubData(r->target, r->off, n, data);
}
/* With glBufferStorage (OpenGL 4.4, or its extension) the rings stay mapped, and the vertices go
   straight into the GPU's buffer from every core: 3 to 5 MB a frame on the world map, which were
   first written to a buffer here and then handed to the driver by one thread. RT_GLNOMAP=1: not so. */
#define GL_MAP_PERSISTENT_COHERENT_WRITE_ 0xC2u
static void *ring_map(GLenum target, size_t size) {
    static void (GLAPIENTRY *storage)(GLenum, GLsizeiptr, const void *, GLbitfield); static void *(GLAPIENTRY *map)(GLenum, GLintptr, GLsizeiptr, GLbitfield);
    if (!storage) { *(void **)&storage = plat_gl_proc("glBufferStorage"); *(void **)&map = plat_gl_proc("glMapBufferRange"); }
    if (!storage || !map) return NULL;
    storage(target, (GLsizeiptr)size, NULL, GL_MAP_PERSISTENT_COHERENT_WRITE_);
    return map(target, 0, (GLsizeiptr)size, GL_MAP_PERSISTENT_COHERENT_WRITE_);
}
static int gl_has_storage(void) {
    const char *v = (const char *)glGetString(GL_VERSION); int a = 0, b = 0; if (v) sscanf(v, "%d.%d", &a, &b);
    if (a > 4 || (a == 4 && b >= 4)) return 1;
    const GLubyte *(GLAPIENTRY *stri)(GLenum, GLuint); *(void **)&stri = plat_gl_proc("glGetStringi");
    GLint n = 0; glGetIntegerv(0x821D /* GL_NUM_EXTENSIONS */, &n);
    for (GLint i = 0; stri && i < n; i++) { const char *e = (const char *)stri(0x1F03 /* GL_EXTENSIONS */, (GLuint)i); if (e && !strcmp(e, "GL_ARB_buffer_storage")) return 1; }
    return 0;
}
static void rings_init(void) {                     /* (both buffers bound) */
    *(void **)&gsync.fence = plat_gl_proc("glFenceSync"); *(void **)&gsync.wait = plat_gl_proc("glClientWaitSync"); *(void **)&gsync.del = plat_gl_proc("glDeleteSync");
    gsync.state = gsync.fence && gsync.wait && gsync.del ? 1 : -1;
    int st = gsync.state > 0 && !getenv("RT_GLNOMAP") && gl_has_storage();
    glring *rs[2] = {&vring, &iring}; GLuint *bo[2] = {&gl_vbo, &gl_ibo};
    for (int i = 0; i < 2; i++) {
        rs[i]->map = st ? ring_map(rs[i]->target, rs[i]->size) : NULL;
        if (rs[i]->map) continue;
        if (st) { glDeleteBuffers(1, bo[i]); glGenBuffers(1, bo[i]); glBindBuffer(rs[i]->target, *bo[i]); }   /* (its storage can't be changed any more) */
        glBufferData(rs[i]->target, (GLsizeiptr)rs[i]->size, NULL, GL_STREAM_DRAW);
    }
    rt_log("gl", vring.map && iring.map ? "vertex buffers mapped" : "vertex buffers uploaded");
}
static void ring_drawn(glring *r, size_t n) {     /* what was written last has been drawn with */
    size_t part = r->size / RING_PARTS;
    if (gsync.state > 0 && n) for (size_t p = r->off / part; p <= (r->off + n - 1) / part; p++) {
        if (r->fence[p]) gsync.del(r->fence[p]);
        r->fence[p] = gsync.fence(GL_SYNC_GPU_COMMANDS_COMPLETE_, 0);
    }
    r->off += (n + 255) & ~(size_t)255;
}
static void gpu_frame_begin(void);
/* ---- copies of the EFB into textures, and clears, wait in the queue as well, in their order with the
   draws. The game makes its animated tiles 20 to 30 times a frame like this: a tile drawn into a corner
   of the EFB, copied into its texture, the corner cleared, the next one beside it. Each change of the
   drawing target costs the GPU a little (and a sync of the queue cost the render thread some), so the copies
   of one row of tiles are made together, after their draws, and their clears after them - unless something
   in between needs a result: a draw into the same corner or with the copy's texture, a copy of what was cleared.
   RT_GLCOPYNOW=1: each at once, as before. */
static void copy_submit(const qop *o); static void clear_submit(const qop *o);
static int qop_now(void) { static int on = -1; if (on < 0) on = rt_env_on("RT_GLCOPYNOW"); return on; }
static int sc_meet(const int *a, const int *b) { return a[0] < b[0] + b[2] && b[0] < a[0] + a[2] && a[1] < b[1] + b[3] && b[1] < a[1] + a[3]; }
#define QWAIT 64
static const qop *qwait[QWAIT]; static int nqwait;
static void qwait_run(void) {
    if (!nqwait) return;
    for (int i = 0; i < nqwait; i++) if (qwait[i]->kind == QOP_COPY) copy_submit(qwait[i]);
    for (int i = 0; i < nqwait; i++) if (qwait[i]->kind == QOP_CLEAR) clear_submit(qwait[i]);
    nqwait = 0;
}
static void qwait_draw(const glstate *st) {        /* before a draw: what it needs or would change */
    for (int i = 0; i < nqwait; i++) if (sc_meet(st->sc, qwait[i]->sc) || (qwait[i]->kind == QOP_COPY && gl_state_uses(st, qwait[i]->copy.tex))) { qwait_run(); return; }
}
static void qwait_op(const qop *o) {
    if (o->kind == QOP_COPY) for (int i = 0; i < nqwait; i++) if (qwait[i]->kind == QOP_CLEAR && sc_meet(o->sc, qwait[i]->sc)) { qwait_run(); break; }
    if (nqwait == QWAIT) qwait_run();
    qwait[nqwait++] = o;
}
/* Blended draws whose alpha is the same all over (state_alpha). 0: left out - the game goes on drawing what has been
   faded out, two of the map's four and a half layers of the whole picture. 255: drawn without blending.
   RT_GLBLENDALL=1: all as the game has them. */
#define AL_VERTS (AL_NONE_AT_0 | AL_FULL_AT_255)
static void alpha_plan(void) { for (int i = 0; i < nqb; i++) if (!qb[i].op && (qb[i].st.alpha & AL_VERTS)) for (int n = qb[i].pd0; n < qb[i].pd1; n++) pd[n].want |= W_ALPHA; }
static void alpha_find(void) {
    for (int i = 0; i < nqb; i++) {
        qbatch *q = &qb[i]; int al = q->op ? 0 : q->st.alpha; if (!al) continue;
        if (al & AL_VERTS) {
            int lo = 255, hi = 0;
            if (bv_now) verts_alpha(bvbuf + q->voff, q->nv, 24 + 12 * (size_t)q->st.ntex, &lo, &hi);
            else for (int n = q->pd0; n < q->pd1; n++) { if (pd[n].amin < lo) lo = pd[n].amin; if (pd[n].amax > hi) hi = pd[n].amax; }
            if (!hi && (al & AL_NONE_AT_0)) al |= AL_NONE;
            if (lo == 255 && (al & AL_FULL_AT_255)) al |= AL_FULL;
        }
        if (al & AL_NONE) q->unseen = 1; else if (al & AL_FULL) q->st.blend = 0;
    }
}
/* A copy of a picture that was cleared and then had little drawn into it (in a level two a frame: a few
   small models each, for an effect; 1.5 ms a copy at 4x on a weak card) is made by clearing the copy and copying only where something was
   drawn since; the clear that follows clears only there as well. efb_clean: the last large clear, and the
   bounds of what came after it; given up after CLEAN_VERTS vertices (that is the scene). RT_GLCOPYALL=1:
   always the whole picture. */
#define CLEAN_VERTS 6000
static struct { int on, zon; int sc[4]; float c[4], box[4], zbox[4]; double z; uint32_t verts; } efb_clean;    /* (zon, z, zbox: the same of the depth) */
static int box_meets(const float *b, const int *sc) { return b[0] < sc[0] + sc[2] && b[2] > sc[0] && b[1] < sc[1] + sc[3] && b[3] > sc[1]; }
static int sc_inside(const int *a, const int *b) { return a[0] >= b[0] && a[1] >= b[1] && a[0] + a[2] <= b[0] + b[2] && a[1] + a[3] <= b[1] + b[3]; }
static int clear_large(const qop *o) { return (o->clear.m & GL_COLOR_BUFFER_BIT) && o->clear.cmask && o->clear.amask && o->sc[2] >= 256 && o->sc[3] >= 256; }
static void clean_plan(void) {                     /* before the vertex work: whose bounds will be needed */
    static int off = -1; if (off < 0) off = rt_env_on("RT_GLCOPYALL") || check_xform;
    if (off || bv_now) { efb_clean.on = 0; for (int i = 0; i < nqb; i++) qb[i].want = 0; return; }
    int on = efb_clean.on, sc[4]; uint32_t verts = efb_clean.verts; memcpy(sc, efb_clean.sc, sizeof sc);
    for (int i = 0; i < nqb; i++) {
        qbatch *q = &qb[i];
        if (q->op) { const qop *o = &qops[q->op - 1]; if (o->kind == QOP_CLEAR && clear_large(o)) { on = 1; verts = 0; memcpy(sc, o->sc, sizeof sc); } continue; }
        q->want = on && sc_meet(q->st.sc, sc) && !q->st.filter;
        if (q->want && (verts += q->nv) > CLEAN_VERTS) on = q->want = 0;
        if (q->want) for (int n = q->pd0; n < q->pd1; n++) pd[n].want |= W_BOX;
    }
}
static void clean_boxes(void) {                    /* after it: the draws' bounds into their batches */
    for (int i = 0; i < nqb; i++) if (!qb[i].op && qb[i].want) { box_none(qb[i].box); for (int n = qb[i].pd0; n < qb[i].pd1; n++) box_add(qb[i].box, pd[n].box); }
}
static void clean_draw(const qbatch *q) {
    if (!efb_clean.on || !sc_meet(q->st.sc, efb_clean.sc)) return;
    if (!q->want) { efb_clean.on = 0; return; }
    efb_clean.verts += q->nv;
    if (box_meets(q->box, q->st.sc)) { box_add(efb_clean.box, q->box); box_add(efb_clean.zbox, q->box); }
}
/* a clear: sc becomes the part of it that isn't so already (0: all of it is) */
static int clean_clear(const qop *o, int *sc) {
    int col = (o->clear.m & GL_COLOR_BUFFER_BIT) != 0, dep = (o->clear.m & GL_DEPTH_BUFFER_BIT) != 0, all = col && o->clear.cmask && o->clear.amask, need = 1;
    memcpy(sc, o->sc, sizeof o->sc);
    if (efb_clean.on && sc_inside(o->sc, efb_clean.sc)) {
        float b[4]; box_none(b);
        if (col) { if (all && !memcmp(o->clear.c, efb_clean.c, sizeof efb_clean.c)) box_add(b, efb_clean.box); else box_all(b); }
        if (dep) { if (efb_clean.zon && o->clear.z == efb_clean.z) box_add(b, efb_clean.zbox); else box_all(b); }
        for (int i = 0; i < 2; i++) {
            float lo = (float)o->sc[i], hi = (float)(o->sc[i] + o->sc[i + 2]), a = b[i] > lo ? b[i] < hi ? floorf(b[i]) : hi : lo, e = b[i + 2] < hi ? b[i + 2] > lo ? ceilf(b[i + 2]) : lo : hi;
            sc[i] = (int)a; sc[i + 2] = e > a ? (int)e - (int)a : 0; if (sc[i + 2] <= 0) need = 0;
        }
    }
    float r[4] = {(float)o->sc[0], (float)o->sc[1], (float)(o->sc[0] + o->sc[2]), (float)(o->sc[1] + o->sc[3])};
    if (clear_large(o)) {
        if (dep) { efb_clean.zon = 1; efb_clean.z = o->clear.z; box_none(efb_clean.zbox); }
        else if (!efb_clean.on || memcmp(efb_clean.sc, o->sc, sizeof o->sc)) efb_clean.zon = 0;
        efb_clean.on = 1; efb_clean.verts = 0; memcpy(efb_clean.sc, o->sc, sizeof o->sc); memcpy(efb_clean.c, o->clear.c, sizeof efb_clean.c); box_none(efb_clean.box);
    } else if (efb_clean.on && sc_meet(o->sc, efb_clean.sc)) { if (col) box_add(efb_clean.box, r); if (dep) box_add(efb_clean.zbox, r); }
    return need;
}
static void gl_flush(void) {
    gl_batch_close();
    if (!nqb) { bvlen = 0; bilen = 0; bvcount = 0; npd = 0; pd_verts = 0; arena_reset(); return; }
    uint64_t t0 = rt_now_ns();
    size_t ilen = bilen * 4, voff = ring_room(&vring, bvlen), ioff = ring_room(&iring, ilen);
    int direct = vring.map && !bv_now && !check_xform;
    for (int i = 0; i < nqb; i++) if (qb[i].st.filter) direct = 0;      /* (flt_draw reads the vertices) */
    bv_out = direct ? vring.map + voff : bvbuf;
    clean_plan(); alpha_plan();
    run_pdraws();                                 /* the queued vertex work, on every core */
    clean_boxes(); alpha_find();
    uint64_t t1 = rt_now_ns();
    if (g_perf_on) gpu_frame_begin();
    extern uint64_t g_perf_xform_ns; g_perf_xform_ns += t1 - t0;
    if (!direct) ring_put(&vring, bvbuf, bvlen);
    ring_put(&iring, bibuf, ilen);
    for (int i = 0; i < nqb; i++) {
        if (qb[i].op) { qwait_op(&qops[qb[i].op - 1]); continue; }
        if (qb[i].unseen) continue;
        if (nqwait) qwait_draw(&qb[i].st);
        clean_draw(&qb[i]);
        int fl = qb[i].st.filter, n = i + 1;
        if (fl && !flt_state) { flt_state = flt_init() ? 1 : -1; if (flt_state < 0) rt_log("gl", "mods' filters don't work with this driver"); }
        if (!fl || flt_state < 0) {
            int at = efb_where(qb[i].st.sc);
            if (at & 1) { efb_bind(0); gl_submit(&qb[i], voff, ioff); }
            if (at & 2) { efb_bind(1); gl_submit(&qb[i], voff, ioff); }
            continue;
        }
        efb_join();
        while (n < nqb && !qb[n].op && qb[n].st.filter == fl) n++;
        if (nqwait) qwait_run();
        efb_clean.on = 0;
        flt_draw(i, n, voff, ioff); i = n - 1;
    }
    qwait_run(); nqop = 0; efb_bind(0);
    ring_drawn(&vring, bvlen); ring_drawn(&iring, ilen);
    g_perf_batches += (uint32_t)nqb; g_perf_syncs++;
    nqb = 0; bvlen = 0; bilen = 0; bvcount = 0; bv_now = 0; arena_reset();
    uint64_t t2 = rt_now_ns();
    g_perf_flush_ns += t2 - t1;
    g_perf_sync_ns += t2 - t0; g_render_total_ns += t2 - t0; perf_span_done(PS_SYNC, t0, NULL);
}

/* ------------------------------------------------------------------ draws */
static size_t prim_tris(int prim, uint32_t count) { return prim <= 0x08 ? (size_t)(count / 4) * 2 : prim == 0x10 ? count / 3 : count >= 3 ? count - 2 : 0; }
static inline uint32_t *prim_indices(int prim, uint32_t count, uint32_t b0, uint32_t *ix) {     /* its triangles; its vertices: b0, b0 + 1, ... */
    switch (prim) {
    case 0x00: case 0x08:
        for (uint32_t i = 0; i + 3 < count; i += 4) { uint32_t q = b0 + i; *ix++ = q; *ix++ = q + 1; *ix++ = q + 2; *ix++ = q; *ix++ = q + 2; *ix++ = q + 3; }
        break;
    case 0x10: for (uint32_t i = 0; i + 2 < count; i += 3) { *ix++ = b0 + i; *ix++ = b0 + i + 1; *ix++ = b0 + i + 2; } break;
    case 0x18: for (uint32_t i = 0; i + 2 < count; i++) {
                   if (i & 1) { *ix++ = b0 + i + 1; *ix++ = b0 + i; } else { *ix++ = b0 + i; *ix++ = b0 + i + 1; }
                   *ix++ = b0 + i + 2; } break;
    default:   for (uint32_t i = 1; i + 1 < count; i++) { *ix++ = b0; *ix++ = b0 + i; *ix++ = b0 + i + 1; } break;
    }
    return ix;
}
/* The last draw queued, while nothing it was made from has changed since (the registers' and memory's
   generations): the next one is more of the same. A model's display list is a few state changes and
   then its strips, one draw each - 10,000 a frame on the world map, 7 vertices on average. */
static struct { int on, vat, vsize; uint32_t state, regs, mtx, light, vtx, arr, epoch; } more;
extern uint32_t g_gen_xfmtx, g_gen_xflight, g_gen_xfregs, g_gen_cparr, g_gen_cpvtx;
static int gl_draw_more(int prim, int vat, uint32_t count, const uint8_t *data) {
    if (!more.on || more.vat != vat || more.state != g_gx_state_gen || more.regs != g_gen_xfregs || more.mtx != g_gen_xfmtx || more.light != g_gen_xflight
        || more.vtx != g_gen_cpvtx || more.arr != g_gen_cparr || more.epoch != arena_epoch || !bpending || !npd || npend) return 0;
    size_t ntri = prim_tris(prim, count); if (!ntri) return 1;
    pdraw *d = &pd[npd - 1]; size_t stride = d->stride, old = (size_t)d->count * (size_t)more.vsize, len = (size_t)count * (size_t)more.vsize;
    if (d->count >= PD_CHUNK_VERTS / 4 || d->dst + d->count * stride != bvlen || bvlen + 256 + count * stride > (24u << 20) || bvlen + count * stride > bvcap
        || bilen + ntri * 3 > (1536u << 10) || bilen + ntri * 3 > bicap) return 0;
    size_t at = (size_t)(d->data - arena_cur->d);                    /* its data is the arena's last piece: it grows */
    if (d->data < arena_cur->d || at + ((old + 15) & ~(size_t)15) != arena_cur->used || at + old + len + 16 > arena_cur->cap) return 0;
    memcpy(arena_cur->d + at + old, data, len);
    arena_cur->used = at + ((old + len + 15) & ~(size_t)15);
    bilen = (size_t)(prim_indices(prim, count, bvcount, bibuf + bilen) - bibuf);
    d->count += count; pd_verts += count; bvlen += count * stride; bvcount += count;
    return 1;
}
static void gl_draw(int prim, int vat, uint32_t count, const uint8_t *data) {
    if (prim != 0x00 && prim != 0x08 && prim != 0x10 && prim != 0x18 && prim != 0x20) return;   /* lines/points: not yet */
    frame_draws++;
    /* state: rebuilt only when a register changed since the last draw */
    static uint32_t hd_seen;
    if (hd_seen != g_hd_ready) { hd_seen = g_hd_ready; gl_cur_ok = 0; more.on = 0; }
    if (gl_draw_more(prim, vat, count, data)) return;
    more.on = 0;
    if (npend) pend_update();                               /* (programs made in the background since) */
    static uint32_t cur_seq, bst_seq;                   /* gl_cur rebuilds; the one the batch was started from */
    if (gl_cur_gen != g_gx_state_gen || !gl_cur_ok) {
        gl_cur_ok = gl_build_state(&gl_cur);
        gl_cur_gen = g_gx_state_gen; cur_seq++;
    }
    if (!gl_cur_ok) return;
    /* (unchanged since the batch began: no need to compare the whole state) */
    if (bpending && (dbg_nobatch || (cur_seq != bst_seq && memcmp(&gl_bst, &gl_cur, sizeof gl_cur)))) gl_batch_close();
    bst_seq = cur_seq;
    /* triangle indices */
    size_t ntri = prim_tris(prim, count);
    if (!ntri) return;
    int ntex = gl_cur.ntex;
    size_t stride = 24 + 12 * (size_t)ntex;
    if (bvlen + 256 + count * stride > (24u << 20) || bilen + ntri * 3 > (1536u << 10)) gl_flush();   /* (the GL ring buffers: 32 / 8 MB) */
    if (!bpending) {                                    /* a new batch: its vertices start at a whole number of them (gl_submit: the base vertex) */
        gl_bst = gl_cur; bpending = 1;
        bvlen = (bvlen + stride - 1) / stride * stride; batch_voff = bvlen; batch_ioff = bilen; batch_pd0 = npd; bvcount = 0;
    }
    if (bvlen + count * stride > bvcap) { bvcap = (bvlen + count * stride) * 2; bvbuf = realloc(bvbuf, bvcap); }
    if (bilen + ntri * 3 > bicap) { bicap = (bilen + ntri * 3) * 2; bibuf = realloc(bibuf, bicap * 4); }
    bilen = (size_t)(prim_indices(prim, count, bvcount, bibuf + bilen) - bibuf);
    /* vertices: CPU transform, then GX viewport -> GL clip space (queued: gl_flush) */
    float vp[6] = {xf_f(0x101A), xf_f(0x101B), xf_f(0x101C), xf_f(0x101F), 0, 0};
    {   float ox = xf_f(0x101D), oy = xf_f(0x101E);
        float so_x = (float)((bp(0x59) & 0x3FF) * 2) - 342.0f, so_y = (float)(((bp(0x59) >> 10) & 0x3FF) * 2) - 342.0f;
        vp[4] = ox - 342.0f - so_x; vp[5] = oy - 342.0f - so_y; }
    static int pt_init, pt_frame = -1, pt_x, pt_y; static uint32_t pt_last;
    if (!pt_init) { pt_init = 1; const char *e = getenv("RT_PIXTRACE"); if (e) sscanf(e, "%d,%d,%d", &pt_frame, &pt_x, &pt_y); }
    static int defer = -1, slow = -1, fast;
    if (defer < 0) { fast = !getenv("RT_OLDXFORM"); check_xform = getenv("RT_CHECKXFORM") != NULL; const char *e = getenv("RT_GLDEFER"); slow = getenv("RT_SLOWXFORM") != NULL;   /* (testing: the per-vertex path) */
                     defer = e ? *e != '0' : plat_parallel_threads() >= 2;           /* (one core: nothing to gain) */
                     rt_log("gl", defer ? "vertex work queued to the next sync, on %d threads" : "vertex work at once", plat_parallel_threads()); }
    extern uint64_t g_perf_xform_ns;
    static vtx *v; static uint32_t vcap;
    int now_ = !defer || slow || pt_frame >= 0;
    if (now_) {
        uint64_t tx0 = rt_now_ns(); bv_now = 1;
        if (count > vcap) { vcap = count * 2; v = realloc(v, sizeof(vtx) * vcap); }
        const uint8_t *p = data;
        if (slow) for (uint32_t i = 0; i < count; i++) { rawv r; decode_vertex(vat, &p, &r); transform_vertex(&r, &v[i]); }
        else xform_batch(vat, count, data, v);
        pack_verts(v, count, bvbuf + bvlen, stride, ntex, vp);
        g_perf_xform_ns += rt_now_ns() - tx0;
    } else {                                            /* queued: plan + copies of what it reads */
        /* the plan depends on the vertex format, the XF registers and matrices: the last one is
           reused while none of them was written (most runs of draws: tiles, backgrounds) */
        static struct { const xfplan *P; const vfast *F; uint32_t regs, mtx, vtx, epoch; int vat, vsize; } pc;
        const xfplan *P; const vfast *F; int vsize;
        if (pc.P && pc.vat == vat && pc.regs == g_gen_xfregs && pc.mtx == g_gen_xfmtx && pc.vtx == g_gen_cpvtx && pc.epoch == arena_epoch) { P = pc.P; F = pc.F; vsize = pc.vsize; }
        else {
            xfplan *np = arena_alloc(sizeof *np); xfplan_setup(np, vat);
            arena_trim(np, offsetof(xfplan, tg) + sizeof np->tg[0] * (size_t)np->ntex);   /* (only the texgens it uses) */
            P = np; vsize = gx_vertex_size(vat); F = NULL;
            vfast *nf = arena_alloc(sizeof *nf);
            if (fast && vf_setup(nf, np)) { arena_trim(nf, offsetof(vfast, tg) + sizeof nf->tg[0] * (size_t)np->ntex); F = nf; } else arena_trim(nf, 0);
            pc.P = P; pc.F = F; pc.vat = vat; pc.regs = g_gen_xfregs; pc.mtx = g_gen_xfmtx; pc.vtx = g_gen_cpvtx; pc.epoch = arena_epoch; pc.vsize = vsize;
        }
        if (npd == cappd) { cappd = cappd ? cappd * 2 : 1024; pd = realloc(pd, sizeof *pd * (size_t)cappd); }
        pdraw *d = &pd[npd++];
        d->P = P; d->F = F; d->ntex = (uint32_t)ntex; d->dst = bvlen; d->stride = stride; memcpy(d->vp, vp, sizeof vp);
        d->data = arena_copy(data, (size_t)count * (size_t)vsize);
        d->count = count; d->want = 0;
        memset(&d->V, 0, sizeof d->V);
        int idx = P->pt > 1 || P->nt > 1 || P->ct[0] > 1 || P->ct[1] > 1;
        for (int t = 0; t < 8; t++) idx |= P->tt[t] > 1;
        static snapcache c_ab, c_as, c_mtx, c_nrm, c_regs, c_lmem;
        if (idx) { d->V.abase = snap_shared(&c_ab, g_gen_cparr, gx.cp_array_base, sizeof gx.cp_array_base);
                   d->V.astride = snap_shared(&c_as, g_gen_cparr, gx.cp_array_stride, sizeof gx.cp_array_stride); }
        int tmv = 0; for (int t = 0; t < P->ntex; t++) tmv |= !P->tg[t].tm_const;
        if (P->pn_vtx || tmv) d->V.mtx = snap_shared(&c_mtx, g_gen_xfmtx, gx.xf_mem, 0x140 * 4);   /* matrices by per-vertex index */
        if (P->pn_vtx && P->nchan) d->V.nrm = snap_shared(&c_nrm, g_gen_xfmtx, gx.xf_mem + 0x400, 0x100 * 4);
        if (P->nchan) {
            d->V.regs = snap_shared(&c_regs, g_gen_xfregs, gx.xf_regs, 0x12 * 4);
            int lit = 0; for (int c = 0; c < P->nchan; c++) lit |= ((gx.xf_regs[0x0E + c] | gx.xf_regs[0x10 + c]) & 2) != 0;
            if (lit) d->V.lmem = snap_shared(&c_lmem, g_gen_xflight, gx.xf_mem + 0x600, 0x80 * 4);
        }
        pd_verts += count;
        if (!dbg_nobatch) { more.on = 1; more.vat = vat; more.vsize = vsize; more.state = g_gx_state_gen; more.regs = g_gen_xfregs; more.mtx = g_gen_xfmtx; more.light = g_gen_xflight;
                            more.vtx = g_gen_cpvtx; more.arr = g_gen_cparr; more.epoch = arena_epoch; }
    }
    bvlen += count * stride; bvcount += count;
    /* RT_PIXTRACE="frame,x,y": log every draw that changes EFB pixel (x,y) in that frame */
    if (pt_frame >= 0 && RFRAMES == (uint64_t)pt_frame) {
        gl_flush();
        uint32_t px; glReadPixels(pt_x * gl_scale, (EFB_H - 1 - pt_y) * gl_scale, 1, 1, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, &px);
        if (px != pt_last) {
            int nst = ((bp(0x00) >> 10) & 15) + 1;
            rt_log("pix", "draw %u: %08X -> %08X prim %02X n %u vat %d vcd %08X/%08X VAT %08X/%08X/%08X", frame_draws, pt_last, px, prim, count, vat,
                   gx.cp_vcd_lo, gx.cp_vcd_hi, gx.cp_vat_a[vat], gx.cp_vat_b[vat], gx.cp_vat_c[vat]);
            rt_log("pix", "  gen %06X nchan %u chan0 c/a %08X/%08X chan1 %08X/%08X mat0 %08X amb0 %08X mat1 %08X amb1 %08X",
                   bp(0x00), xf_r(0x09), xf_r(0x0E), xf_r(0x10), xf_r(0x0F), xf_r(0x11), xf_r(0x0C), xf_r(0x0A), xf_r(0x0D), xf_r(0x0B));
            for (int t = 0; t < ntex; t++) rt_log("pix", "  texgen %d: info %08X post %08X (dual %u)", t, xf_r(0x40 + t), xf_r(0x50 + t), xf_r(0x12));
            for (int s2 = 0; s2 < nst; s2++) {
                uint32_t tref = bp(0x28 + s2 / 2) >> ((s2 & 1) * 12);
                rt_log("pix", "  stage %d: tref map %u coord %u texen %u chan %u | c %06X a %06X ksel %06X", s2, tref & 7, (tref >> 3) & 7, (tref >> 6) & 1, (tref >> 7) & 7,
                       bp(0xC0 + 2 * s2), bp(0xC1 + 2 * s2), bp(0xF6 + s2 / 2));
            }
            for (int i = 0; i < 3 && i < (int)count; i++)
                rt_log("pix", "  v%d col0 %.0f %.0f %.0f %.0f col1 %.0f %.0f %.0f %.0f tex0 %g %g %g", i, v[i].col[0][0], v[i].col[0][1], v[i].col[0][2], v[i].col[0][3],
                       v[i].col[1][0], v[i].col[1][1], v[i].col[1][2], v[i].col[1][3], v[i].tex[0][0], v[i].tex[0][1], v[i].tex[0][2]);
            pt_last = px;
        }
    }
}

/* read an EFB rectangle into efb_rb (EFB layout, rows top-down) */
static const uint32_t *gl_read_efb(int sx, int sy, int w, int h) {
    gl_flush();
    static uint32_t *tmp; static size_t tcap;
    int S = gl_scale; size_t sw = (size_t)w * S, sh = (size_t)h * S;
    if (sw * sh > tcap) { tcap = sw * sh; tmp = realloc(tmp, tcap * 4); }
    if (efb_part(sy, h) == 3) efb_join();
    int tw = efb_part(sy, h) == 2; if (tw) glBindFramebuffer(GL_FRAMEBUFFER, tw_fbo);
    glReadPixels(sx * S, (EFB_H - (sy + h)) * S, (GLsizei)sw, (GLsizei)sh, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, tmp);
    if (tw) glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
    for (int y = 0; y < h; y++) {                 /* one sample per EFB pixel (rows are bottom-up in GL) */
        const uint32_t *row = &tmp[(sh - 1 - (size_t)y * S - S / 2) * sw];
        for (int x = 0; x < w; x++) efb_rb[(sy + y) * EFB_W + sx + x] = row[(size_t)x * S + S / 2];
    }
    return efb_rb;
}
static qop *qop_add(int kind, int sx, int sy, int w, int h) {
    gl_batch_close(); more.on = 0;
    if (nqb == capqb) { capqb = capqb ? capqb * 2 : 256; qb = realloc(qb, sizeof *qb * (size_t)capqb); }
    if (nqop == capqop) { capqop = capqop ? capqop * 2 : 64; qops = realloc(qops, sizeof *qops * (size_t)capqop); }
    qbatch *q = &qb[nqb++]; memset(q, 0, sizeof *q); q->op = ++nqop;
    qop *o = &qops[nqop - 1]; memset(o, 0, sizeof *o); o->kind = kind;
    o->sc[0] = sx; o->sc[1] = EFB_H - (sy + h); o->sc[2] = w; o->sc[3] = h;      /* (as a draw's scissor: from the bottom) */
    return o;
}
static void gl_clear(int sx, int sy, int w, int h) {
    uint32_t ar = bp(0x4F), gb = bp(0x50), z = bp(0x51) & 0xFFFFFF;
    uint32_t cm = bp(0x41), zm = bp(0x40);
    int cmask = (cm >> 3) & 1, amask = (cm >> 4) & 1;
    GLbitfield m = (cmask || amask ? GL_COLOR_BUFFER_BIT : 0) | (zm & 16 ? GL_DEPTH_BUFFER_BIT : 0);
    if (!m) return;
    qop *o = qop_add(QOP_CLEAR, sx, sy, w, h);
    o->clear.m = m; o->clear.cmask = cmask; o->clear.amask = amask; o->clear.z = z / 16777215.0;
    o->clear.c[0] = (ar & 255) / 255.0f; o->clear.c[1] = ((gb >> 8) & 255) / 255.0f; o->clear.c[2] = (gb & 255) / 255.0f; o->clear.c[3] = ((ar >> 8) & 255) / 255.0f;
    if (qop_now()) gl_flush();
}
static void clear_submit(const qop *o) {
    int sc[4]; int need = clean_clear(o, sc);
    if (!need) return;
    if (o->clear.m & GL_COLOR_BUFFER_BIT) { glColorMask(o->clear.cmask, o->clear.cmask, o->clear.cmask, o->clear.amask); glClearColor(o->clear.c[0], o->clear.c[1], o->clear.c[2], o->clear.c[3]); }
    if (o->clear.m & GL_DEPTH_BUFFER_BIT) { glDepthMask(1); glClearDepth(o->clear.z); }
    int at = efb_where(sc), all = efb_split && !sc[0] && sc[2] == EFB_W && sc[1] <= TW_ROWS && sc[1] + sc[3] == EFB_H;      /* (all: the whole picture) */
    glScissor(sc[0] * gl_scale, sc[1] * gl_scale, sc[2] * gl_scale, sc[3] * gl_scale);
    if (at & 1) { efb_bind(0); if (all) glDisable(GL_SCISSOR_TEST); glClear(o->clear.m); if (all) glEnable(GL_SCISSOR_TEST); }
    if (at & 2) { efb_bind(1); glClear(o->clear.m); }
    gls.valid = 0;                            /* masks/scissor changed */
}

/* ------------------------------------------------------------------ EFB copies to textures, kept on the GPU
 * An EFB->texture copy renders the copied rectangle, converted to the destination format
 * (quantized exactly like the CPU encoder + texture decoder would), straight into a GL texture.
 * Nothing is read back or written to RAM except a small tag at the destination; draws that later
 * sample that address in the matching format/size use the GL texture directly. If the address
 * is read any other way (different format/size) the copy is "materialized" into RAM then, and if
 * the tag was overwritten (memory reused) the copy is dropped. */
typedef struct { uint32_t addr, size, w, h; int nat; GLuint tex, fbo; uint32_t tag; } gpucopy;
#define NGC 128
static gpucopy gcs[NGC]; static int ngc;
static GLuint gc_fbo, gc_prog[3]; static GLint gc_u_rect[3], gc_u_fmt, gc_u_h[3];   /* programs: any format, RGBA8, the alpha alone */ static uint32_t gc_seq;
static int gc_mode = -1;                  /* 1 = GPU copies on (RT_GLCPUCOPY=1 turns them off) */
static void write_tex_texel(uint8_t *dst, int fmt, int x, int y, int w, uint32_t c, int intensity);

static int gl_gpucopy_on(void) {
    if (gc_mode < 0) {
        gc_mode = !getenv("RT_GLCPUCOPY");
        if (gc_mode) {
            static const char *vs = "#version 330 core\nvoid main() { gl_Position = vec4(float((gl_VertexID & 1) * 4 - 1), float((gl_VertexID & 2) * 2 - 1), 0.0, 1.0); }\n";
            static const char *fs =
                "#version 330 core\nuniform sampler2D uE; uniform ivec4 uRect; uniform int uFmt; uniform int uH; out vec4 o;\n"
                "ivec4 E(int x, int y) { return ivec4(texelFetch(uE, ivec2(x, uH - 1 - y), 0) * 255.0 + 0.5); }\n"
                "void main() {\n"
                "  ivec2 d = ivec2(gl_FragCoord.xy); int sx = uRect.x, sy = uRect.y; ivec4 c;   // (scaled EFB coordinates)\n"
                "  if (uRect.z != 0) c = (E(sx + 2 * d.x, sy + 2 * d.y) + E(sx + 2 * d.x + 1, sy + 2 * d.y) + E(sx + 2 * d.x, sy + 2 * d.y + 1) + E(sx + 2 * d.x + 1, sy + 2 * d.y + 1)) / 4;\n"
                "  else c = E(sx + d.x, sy + d.y);\n"
                "  int r = c.r, g = c.g, b = c.b, a = c.a;\n"
                "  int lum = uRect.w != 0 ? (r * 66 + g * 129 + b * 25 + 128) / 256 + 16 : r;\n"
                "  ivec4 res = c;\n"
                "  if (uFmt == 0) res = ivec4((lum >> 4) * 17);\n"
                "  else if (uFmt == 1) res = ivec4(lum);\n"
                "  else if (uFmt == 2) { int i = (lum >> 4) * 17; res = ivec4(i, i, i, (a >> 4) * 17); }\n"
                "  else if (uFmt == 3) res = ivec4(lum, lum, lum, a);\n"
                "  else if (uFmt == 4) { int R = r >> 3, G = g >> 2, B = b >> 3; res = ivec4((R << 3) | (R >> 2), (G << 2) | (G >> 4), (B << 3) | (B >> 2), 255); }\n"
                "  else if (uFmt == 5) {\n"
                "    if (a >= 224) { int R = r >> 3, G = g >> 3, B = b >> 3; res = ivec4((R << 3) | (R >> 2), (G << 3) | (G >> 2), (B << 3) | (B >> 2), 255); }\n"
                "    else { int A = a >> 5; res = ivec4((r >> 4) * 17, (g >> 4) * 17, (b >> 4) * 17, (A << 5) | (A << 2) | (A >> 1)); } }\n"
                "  else if (uFmt == 7) res = ivec4(a);\n"
                "  else if (uFmt == 8) res = ivec4(r);\n"
                "  else if (uFmt == 9) res = ivec4(g);\n"
                "  else if (uFmt == 10) res = ivec4(b);\n"
                "  else if (uFmt == 11) res = ivec4(r, r, r, g);\n"
                "  else if (uFmt == 12) res = ivec4(g, g, g, b);\n"
                "  o = vec4(res) / 255.0;\n}\n";
            /* (the two that copy whole pictures, as they are: without the arithmetic) */
            static const char *plain[2] = {
                "#version 330 core\nuniform sampler2D uE; uniform ivec4 uRect; uniform int uH; out vec4 o;\nvoid main() { ivec2 d = ivec2(gl_FragCoord.xy) + uRect.xy; o = texelFetch(uE, ivec2(d.x, uH - 1 - d.y), 0); }\n",
                "#version 330 core\nuniform sampler2D uE; uniform ivec4 uRect; uniform int uH; out vec4 o;\nvoid main() { ivec2 d = ivec2(gl_FragCoord.xy) + uRect.xy; o = texelFetch(uE, ivec2(d.x, uH - 1 - d.y), 0).aaaa; }\n"};
            GLuint v = gl_compile(GL_VERTEX_SHADER, vs);
            for (int i = 0; i < 3; i++) {
                GLuint f = gl_compile(GL_FRAGMENT_SHADER, i ? plain[i - 1] : fs), p = gc_prog[i] = glCreateProgram();
                glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p);
                GLint ok = 0; glGetProgramiv(p, GL_LINK_STATUS, &ok);
                if (!ok) { rt_log("gl", "copy shader failed; EFB copies go through the CPU"); gc_mode = 0; return 0; }
                glUseProgram(p); gl_bound_prog = p;
                glUniform1i(glGetUniformLocation(p, "uE"), 14);
                gc_u_rect[i] = glGetUniformLocation(p, "uRect"); gc_u_h[i] = glGetUniformLocation(p, "uH"); glUniform1i(gc_u_h[i], SH);
            }
            gc_u_fmt = glGetUniformLocation(gc_prog[0], "uFmt");
            glGenFramebuffers(1, &gc_fbo);
        }
    }
    return gc_mode;
}

static int natural_fmt(int fmt) { return fmt <= 6 ? fmt : fmt <= 10 ? 1 : 3; }
static void gc_remove(int i) { if (gl_pending()) gl_flush();   /* (queued batches may sample it) */
    glDeleteFramebuffers(1, &gcs[i].fbo); glDeleteTextures(1, &gcs[i].tex); for (int u = 0; u < 16; u++) if (bound_tex[u] == gcs[i].tex) bound_tex[u] = 0; gcs[i] = gcs[--ngc]; }
static int gc_tag_ok(const gpucopy *e) {
    const uint8_t *m = g_base + (e->addr & 0x3FFFFFFF);
    return m[0] == 'G' && m[1] == 'L' && m[2] == 'C' && m[3] == 'P' && (((uint32_t)m[4] << 24) | (m[5] << 16) | (m[6] << 8) | m[7]) == e->tag;
}

static void copy_submit(const qop *o) {
    if (efb_where(o->sc) == 3) efb_join();
    GLuint from = efb_where(o->sc) == 2 ? tw_color : gl_color;
    glBindFramebuffer(GL_FRAMEBUFFER, o->copy.fbo);
    glViewport(0, 0, o->copy.w, o->copy.h); glScissor(0, 0, o->copy.w, o->copy.h);
    glDisable(GL_BLEND); glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glColorMask(1, 1, 1, 1);
    int p = o->copy.prog;
    if (gl_bound_prog != gc_prog[p]) { glUseProgram(gc_prog[p]); gl_bound_prog = gc_prog[p]; }
    glUniform4iv(gc_u_rect[p], 1, o->copy.rect); if (!p) glUniform1i(gc_u_fmt, o->copy.fmt);
    if (bound_tex[14] != from) { gl_unit(14); glBindTexture(GL_TEXTURE_2D, from); bound_tex[14] = from; }
    int draw = 1;
    if (p && efb_clean.on && sc_inside(o->sc, efb_clean.sc)) {      /* only where something was drawn (rows: the copy's from the top) */
        const float *c = efb_clean.c, *b = efb_clean.box; int S = gl_scale, W = o->copy.w, H = o->copy.h;
        if (p == 2) glClearColor(c[3], c[3], c[3], c[3]); else glClearColor(c[0], c[1], c[2], c[3]);
        glClear(GL_COLOR_BUFFER_BIT);
        float bx0 = (b[0] - (float)o->sc[0]) * (float)S, bx1 = (b[2] - (float)o->sc[0]) * (float)S, by0 = ((float)(o->sc[1] + o->sc[3]) - b[3]) * (float)S, by1 = ((float)(o->sc[1] + o->sc[3]) - b[1]) * (float)S;
        int x0 = bx0 > 0 ? bx0 < (float)W ? (int)bx0 : W : 0, y0 = by0 > 0 ? by0 < (float)H ? (int)by0 : H : 0;
        int x1 = bx1 > 0 ? bx1 < (float)W ? (int)bx1 + 1 : W : 0, y1 = by1 > 0 ? by1 < (float)H ? (int)by1 + 1 : H : 0;
        draw = x1 > x0 && y1 > y0;
        if (draw) glScissor(x0, y0, x1 - x0, y1 - y0);
    }
    if (draw) glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo); efb_at = 0;
    glViewport(0, 0, SW, SH);
    gls.valid = 0;
}
static void gl_copy_to_texture(int sx, int sy, int w, int h, uint32_t dest, int fmt, int intensity, int half) {
    int dw = half ? w / 2 : w, dh = half ? h / 2 : h, nat = natural_fmt(fmt);
    if (dw <= 0 || dh <= 0) return;
    static const int bw[7] = {8, 8, 8, 4, 4, 4, 4}, bh[7] = {8, 4, 4, 4, 4, 4, 4};
    uint32_t size = (uint32_t)(((dw + bw[nat] - 1) / bw[nat]) * ((dh + bh[nat] - 1) / bh[nat]) * (nat == 6 ? 64 : 32));
    gpucopy *e = NULL;
    for (int i = 0; i < ngc; i++) {
        gpucopy *o = &gcs[i];
        if (o->addr == dest && o->w == (uint32_t)dw && o->h == (uint32_t)dh) { e = o; continue; }
        if (o->addr < dest + size && dest < o->addr + o->size) { gc_remove(i); i--; }   /* overwritten */
    }
    int fresh = !e;
    if (!e) {
        if (ngc == NGC) gc_remove(0);
        e = &gcs[ngc++]; memset(e, 0, sizeof *e);
        glGenTextures(1, &e->tex);
        gl_unit(15); glBindTexture(GL_TEXTURE_2D, e->tex); bound_tex[15] = e->tex;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, dw * gl_scale, dh * gl_scale, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);   /* at internal resolution */
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);       /* (no mipmaps: complete under any filter) */
        glGenFramebuffers(1, &e->fbo); glBindFramebuffer(GL_FRAMEBUFFER, e->fbo);   /* one FBO per copy target: no re-attaching */
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, e->tex, 0);
    }
    e->addr = dest; e->size = size; e->w = (uint32_t)dw; e->h = (uint32_t)dh; e->nat = nat;
    if (fresh) glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
    qop *o = qop_add(QOP_COPY, sx, sy, w, h);
    o->copy.rect[0] = sx * gl_scale; o->copy.rect[1] = sy * gl_scale; o->copy.rect[2] = half; o->copy.rect[3] = intensity;
    o->copy.prog = !half && fmt == 6 ? 1 : !half && fmt == 7 ? 2 : 0; o->copy.fmt = fmt;
    o->copy.w = dw * gl_scale; o->copy.h = dh * gl_scale; o->copy.fbo = e->fbo; o->copy.tex = e->tex;
    if (qop_now()) gl_flush();
    /* tag the destination so reuse of that memory is noticed */
    uint8_t *m = g_base + (dest & 0x3FFFFFFF); e->tag = ++gc_seq;
    m[0] = 'G'; m[1] = 'L'; m[2] = 'C'; m[3] = 'P'; m[4] = e->tag >> 24; m[5] = e->tag >> 16; m[6] = e->tag >> 8; m[7] = e->tag;
}

/* ------------------------------------------------------------------ textures with EFB copies at the internal resolution
 * Some EFB copies go into part of a bigger texture (animated tiles: NSMBW draws each frame of the
 * coin, ... into the EFB and copies it into its place in the tileset, with the tileset's row
 * stride). gl_copy_into_texture blits those into the tileset's GL texture. That texture has the
 * game's size, so at render_scale N the copy (N times the size in the EFB) was shrunk to 1x and
 * the tile then magnified N times on screen: blurry coins. With settings.ini animated_tiles_hd = 1
 * (the default) a texture that receives such a copy gets a second GL texture at N times its size
 * (at most TILE_HD_MAX_SIZE a side): first the 1x texture enlarged with the filter it is drawn
 * with - bilinear (nearest with texture_filter 0), so its other tiles look as before - then every
 * copy blitted into it 1:1; draws of that texture use it. GPU only: RAM keeps the tileset's own
 * bytes, as before. New bytes in RAM - the texture decoded again, or rows of it changed in place
 * (pver: a new course's tileset loaded where the last one was) - or another render_scale or
 * texture_filter drops it until the next copy. 0 = copies at the game's size (the old picture). */
#define TILE_HD_MAX_SIZE 4096         /* largest side of a texture at the internal resolution (64 MB in RGBA8) */
static int gl_tile_hd = 1;            /* settings.ini animated_tiles_hd */
typedef struct { GLuint tex; uint64_t ver, pver; int for_scale, scale, nearest, mips, mipdirty; uint32_t aw, ah; } gltexhi;   /* (aw x ah: tex's storage) */
static gltexhi gltexhis[TEXCACHE];    /* (per texcache slot; ver / pver = the texture version and band version it was made from, ver 0 = none) */
/* the internal-resolution texture of texcache slot i, if there is a current one (and its mipmaps
   brought up to date), else 0 */
static GLuint tile_hires(int i) {
    gltexhi *h = &gltexhis[i]; texent *t = &texcache[i];
    /* pver: rows the CPU changed in place since (band_hashes) - a new course's tileset loaded at the
       same address changes only pver, and the old texture would go on being drawn (fix/tile-hd-stale) */
    if (!gl_tile_hd || !h->ver || h->ver != t->ver || h->pver != t->pver || h->for_scale != gl_scale || h->nearest != (gl_filter == 0)) return 0;
    int want = gl_filter >= 2;
    if (want != h->mips || (want && h->mipdirty)) {
        gl_unit(15); glBindTexture(GL_TEXTURE_2D, h->tex); bound_tex[15] = h->tex;
        if (want != h->mips) { glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, want ? 1000 : 0); h->mips = want; }
        if (want) glGenerateMipmap(GL_TEXTURE_2D);
        h->mipdirty = 0;
    }
    return h->tex;
}
/* The first texture to get one (a course's tileset, TILE_HD_SPARE_SIDE a side) had its 2048x2048
   texture made in the middle of a frame: allocating it cost that frame 5 ms here and up to 84 ms
   on an integrated GPU. One of that size is made ahead, while the render thread has nothing to
   do (gx_render_warm_up), and cleared so the driver gives it its memory then; a texture of that
   size then takes it. A slot's texture keeps its storage when it is remade at the same size (the
   next course's tileset).
   With texture_filter 2 and up it gets its mipmaps ahead too: their storage made a course's first
   picture take 150 to 180 ms (4096x4096, on a fast GPU; 33 to 50 without mipmaps). And once it is
   taken, the next one waits for a picture with next to nothing in it (a course being loaded):
   making it right away fell into the same first pictures. */
#define TILE_HD_SPARE_SIDE 1024
#define TILE_SPARE_QUIET 60                                  /* draws in a picture where a hitch doesn't show */
static GLuint tile_spare; static uint32_t tile_spare_side;   /* (side: at the internal resolution; 0 = not made) */
static int tile_spare_mips; static uint64_t tile_spare_taken;   /* (it has its mipmaps; the frame the last one was taken in, 0 = none yet) */
static int tile_hd_scale(uint32_t w, uint32_t h) {          /* the scale slot textures of w x h are kept at, 1 = none */
    int H = gl_scale; while (H > 1 && (w * H > TILE_HD_MAX_SIZE || h * H > TILE_HD_MAX_SIZE)) H--;
    return H;
}
static int tile_spare_make(void) {                         /* 1 = made it now */
    if (!gl_tile_hd || gl_scale <= 1) return 0;
    if (tile_spare) {
        if (gl_filter < 2 || tile_spare_mips) return 0;
        gl_unit(15); glBindTexture(GL_TEXTURE_2D, tile_spare); bound_tex[15] = tile_spare;   /* (the filter was changed) */
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 1000); glGenerateMipmap(GL_TEXTURE_2D); tile_spare_mips = 1;
        return 1;
    }
    if (tile_spare_taken && (RFRAMES < tile_spare_taken + 3 || last_frame_draws > TILE_SPARE_QUIET)) return 0;
    int H = tile_hd_scale(TILE_HD_SPARE_SIDE, TILE_HD_SPARE_SIDE);
    if (H <= 1) return 0;
    uint32_t side = TILE_HD_SPARE_SIDE * (uint32_t)H; uint64_t t0 = rt_now_ns();
    while (glGetError()) {}
    glGenTextures(1, &tile_spare);
    gl_unit(15); glBindTexture(GL_TEXTURE_2D, tile_spare); bound_tex[15] = tile_spare;
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, (GLsizei)side, (GLsizei)side, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    if (glGetError()) { glDeleteTextures(1, &tile_spare); bound_tex[15] = 0; tile_spare = 0; tile_spare_side = 0; return 0; }
    static GLuint fbo; if (!fbo) glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tile_spare, 0);
    glDisable(GL_SCISSOR_TEST); glColorMask(1, 1, 1, 1);
    glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_SCISSOR_TEST);
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
    gls.valid = 0;
    tile_spare_side = side; tile_spare_mips = gl_filter >= 2;
    if (tile_spare_mips) { glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 1000); glGenerateMipmap(GL_TEXTURE_2D); }
    { static int logged; if (logged++ < 8) rt_log("gl", "a %ux%u texture made ahead%s in %.1f ms (frame %llu)", side, side, tile_spare_mips ? " with its mipmaps" : "", (rt_now_ns() - t0) / 1e6, (unsigned long long)RFRAMES); }
    return 1;
}
/* make (or remake) slot i's internal-resolution texture from its 1x GL texture g; 0 = can't */
static int tile_hires_make(int i, GLuint g) {
    gltexhi *h = &gltexhis[i]; texent *t = &texcache[i];
    int H = tile_hd_scale(t->w, t->h);
    if (H <= 1) return 0;
    gl_flush();
    while (glGetError()) {}
    uint32_t aw = t->w * (uint32_t)H, ah = t->h * (uint32_t)H;
    if (!h->tex && tile_spare && tile_spare_side == aw && tile_spare_side == ah) { h->tex = tile_spare; h->aw = aw; h->ah = ah; h->mips = tile_spare_mips; tile_spare = 0; tile_spare_taken = RFRAMES + 1; }
    if (!h->tex) glGenTextures(1, &h->tex);
    gl_unit(15); glBindTexture(GL_TEXTURE_2D, h->tex); bound_tex[15] = h->tex;
    if (h->aw != aw || h->ah != ah) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, (GLsizei)aw, (GLsizei)ah, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, NULL);
        h->aw = aw; h->ah = ah; h->mips = 0;
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, h->mips ? 1000 : 0);   /* (mipmaps it has keep their storage; tile_hires brings them up to date) */
    if (glGetError()) { h->ver = 0; h->aw = h->ah = 0; static int logged; if (logged++ < 4) rt_log("gl", "no room for %08X at %dx: its EFB copies stay at 1x", t->addr, H); return 0; }
    static GLuint rfbo, dfbo; if (!rfbo) { glGenFramebuffers(1, &rfbo); glGenFramebuffers(1, &dfbo); }
    glBindFramebuffer(GL_READ_FRAMEBUFFER, rfbo); glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g, 0);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, dfbo); glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, h->tex, 0);
    glDisable(GL_SCISSOR_TEST);
    glBlitFramebuffer(0, 0, (GLint)t->w, (GLint)t->h, 0, 0, (GLint)(t->w * H), (GLint)(t->h * H), GL_COLOR_BUFFER_BIT, gl_filter == 0 ? GL_NEAREST : GL_LINEAR);
    glEnable(GL_SCISSOR_TEST);
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
    gls.valid = 0;
    h->ver = t->ver; h->pver = t->pver; h->for_scale = gl_scale; h->scale = H; h->nearest = gl_filter == 0; h->mipdirty = 1;
    { static int logged; if (logged++ < 8) rt_log("gl", "texture %08X %ux%u receives EFB copies: kept at %dx (%ux%u)", t->addr, t->w, t->h, H, t->w * H, t->h * H); }
    return 1;
}

/* An EFB copy into part of a texture we already have on the GPU (animated tiles: each frame of
   an animation is drawn into the EFB and copied into its place in the tileset, with the
   tileset's row stride): blit it straight into that GL texture (or its internal-resolution one,
   above). No read-back, so no stall.
   RAM keeps the tileset's original bytes, which the band check then sees as unchanged.
   Returns 0 when there is no such texture (the caller copies through RAM). */
/* the same for what the EFB copies use: their shader, and the blits (a program of the driver's own);
   one a call; 1: there was one to do */
static int copies_warm_up(void) {
    static int step; static GLuint tex[2], fbo[2];
    if (step >= 3) return 0;
    if (step == 0) {
        step = 3; if (!warm_draw_on() || !gl_gpucopy_on()) return 0;
        gl_unit(15); for (int i = 2; i >= 0; i--) { warm_draws(gc_prog[i], 0); gl_bound_prog = gc_prog[i]; } bound_tex[15] = 0; step = 1;
        glEnable(GL_SCISSOR_TEST); glBindVertexArray(gl_vao); glBindBuffer(GL_ARRAY_BUFFER, gl_vbo); glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo); glViewport(0, 0, SW, SH); gls.valid = 0;
        return 1;
    }
    if (step == 1) {
        glGenTextures(2, tex); glGenFramebuffers(2, fbo); gl_unit(15);
        for (int i = 0; i < 2; i++) {
            glBindTexture(GL_TEXTURE_2D, tex[i]); glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 64, 64, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, NULL);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
            glBindFramebuffer(GL_FRAMEBUFFER, fbo[i]); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex[i], 0);
        }
        glBindTexture(GL_TEXTURE_2D, 0); bound_tex[15] = 0;
    }
    glDisable(GL_SCISSOR_TEST);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo[0]); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo[1]);
    if (step == 1) glBlitFramebuffer(0, 0, 32, 32, 0, 32, 32, 0, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    else glBlitFramebuffer(0, 0, 64, 64, 0, 32, 32, 0, GL_COLOR_BUFFER_BIT, GL_LINEAR);
    glEnable(GL_SCISSOR_TEST); glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo); gls.valid = 0;
    if (step++ == 2) { glDeleteFramebuffers(2, fbo); glDeleteTextures(2, tex); }
    return 1;
}
static int gl_copy_into_texture(int sx, int sy, int w, int h, uint32_t dest, int fmt, int stride_bytes) {
    static const int cbw[16] = {8, 8, 8, 4, 4, 4, 4, 8, 8, 8, 4, 4, 4, 0, 0, 0}, cbh[16] = {8, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0, 0, 0};
    int tw = cbw[fmt & 15], th = cbh[fmt & 15], bpb = fmt == 6 ? 64 : 32;
    if (!tw || fmt > 6) return 0;
    uint32_t d = dest & 0x3FFFFFFF;
    for (int i = 0; i < TEXCACHE; i++) {
        texent *t = &texcache[i];
        if (!t->px || t->hd || t->fmt != (uint32_t)fmt || ((t->addr ^ dest) & WORLD_BIT)) continue;
        uint32_t a = t->addr & 0x3FFFFFFF;
        if (d < a || d >= a + tex_bytes(t->w, t->h, t->fmt)) continue;
        int bpr = (int)((t->w + tw - 1) / tw);
        if (bpr * bpb != stride_bytes) continue;
        gltexslot *g = &gltex[i];
        if (!g->tex || g->ver != t->ver) return 0;            /* (not uploaded yet: through RAM) */
        if (g->pver != t->pver) { int is_hd; gl_texture(t, &is_hd); }   /* rows changed in place: upload them first, so an internal-resolution texture is made from the current one */
        uint32_t blk = (d - a) / bpb; int x = (int)(blk % bpr) * tw, y = (int)(blk / bpr) * th;
        if (x + w > (int)t->w || y + h > (int)t->h) return 0;
        gl_flush();
        GLuint dtex = g->tex; int H = 1;
        if (gl_tile_hd && gl_scale > 1 && (tile_hires(i) || tile_hires_make(i, g->tex))) { dtex = gltexhis[i].tex; H = gltexhis[i].scale; gltexhis[i].mipdirty = 1; }
        static GLuint fbo; if (!fbo) glGenFramebuffers(1, &fbo);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo);
        glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, dtex, 0);
        tex_al[i].copied = t->ver; gl_cur_ok = 0;
        if (efb_part(sy, h) == 3) { efb_join(); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo); }
        glBindFramebuffer(GL_READ_FRAMEBUFFER, efb_part(sy, h) == 2 ? tw_fbo : gl_fbo);
        glDisable(GL_SCISSOR_TEST);
        glBlitFramebuffer(sx * gl_scale, (EFB_H - (sy + h)) * gl_scale, (sx + w) * gl_scale, (EFB_H - sy) * gl_scale,
                          x * H, (y + h) * H, (x + w) * H, y * H, GL_COLOR_BUFFER_BIT, H == gl_scale ? GL_NEAREST : GL_LINEAR);   /* (rows flipped: texture row 0 = top) */
        glEnable(GL_SCISSOR_TEST);
        glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
        if (H == 1 && gl_filter >= 2) { gl_unit(15); glBindTexture(GL_TEXTURE_2D, g->tex); bound_tex[15] = g->tex; glGenerateMipmap(GL_TEXTURE_2D); }
        gls.valid = 0;
        return 1;
    }
    return 0;
}

/* write a GPU copy into RAM in its format (when it's read in a way the GL texture can't serve) */
static void gc_materialize(int i) {
    gpucopy *e = &gcs[i];
    static uint32_t *px; static size_t cap;
    int S = gl_scale; size_t W = (size_t)e->w * S;
    if (W * e->h * S > cap) { cap = W * e->h * S; px = realloc(px, cap * 4); }
    gl_flush();
    glBindFramebuffer(GL_FRAMEBUFFER, e->fbo);
    glReadPixels(0, 0, (GLsizei)W, (GLsizei)(e->h * S), GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, px);
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
    uint8_t *dst = g_base + (e->addr & 0x3FFFFFFF);
    for (uint32_t y = 0; y < e->h; y++) for (uint32_t x = 0; x < e->w; x++) write_tex_texel(dst, e->nat, x, y, e->w, px[((size_t)y * S + S / 2) * W + (size_t)x * S + S / 2], 0);
    for (int k = 0; k < TEXCACHE; k++) if (texcache[k].addr == e->addr) texcache[k].addr = 0xFFFFFFFF;
    static int logged; if (logged++ < 8) rt_log("gl", "EFB copy at %08X read back to RAM (used as a different format/size)", e->addr);
    gc_remove(i);
}

/* GL texture for a texture map if it is a GPU-side EFB copy in the matching format, else 0 */
static GLuint gc_lookup(int map, uint32_t *w, uint32_t *h) {
    if (!ngc) return 0;
    int g = map >> 2, i = map & 3;
    uint32_t img0 = bp((g ? 0xA8 : 0x88) + i), img3 = bp((g ? 0xB4 : 0x94) + i);
    uint32_t tw = (img0 & 0x3FF) + 1, th = ((img0 >> 10) & 0x3FF) + 1, fmt = (img0 >> 20) & 15, addr = world_addr((img3 & 0xFFFFFF) << 5);
    for (int k = 0; k < ngc; k++) {
        gpucopy *e = &gcs[k];
        if (addr < e->addr || addr >= e->addr + e->size) continue;
        if (!gc_tag_ok(e)) { gc_remove(k); return 0; }               /* memory reused for something else */
        if (addr == e->addr && fmt == (uint32_t)e->nat && tw == e->w && th == e->h) { *w = tw; *h = th; return e->tex; }
        gc_materialize(k); return 0;
    }
    return 0;
}

/* ------------------------------------------------------------------ presenting (EFB -> XFB copy)
 * When the platform renders into the game window, the copied rectangle is scaled straight from
 * the EFB framebuffer into the window and swapped: no readback. */
/* ------------------------------------------------------------------ overlay UI (in-game menus)
 * Flat rectangles and 8x8 bitmap text (public-domain font8x8) drawn on the window after the
 * game's picture, in a 640x480 virtual space mapped onto the picture. */
#include "font8x8_basic.h"
static GLuint ui_prog, ui_vao, ui_vbo, ui_tex;
#define UI_QUADS 16384
#define UI_SEGS  2048
#define UI_TEXTURES 64
static float ui_v[6 * 8 * UI_QUADS]; static int ui_nv;
static GLuint ui_texs[UI_TEXTURES]; static int ui_ntex = 1;           /* 0 = built-in font, 1.. = registered (game font) */
static struct { int first, count, tex; } ui_seg[UI_SEGS]; static int ui_nseg;
static int ui_px, ui_py, ui_pw, ui_ph, ui_cw, ui_ch;
static void ui_init(void) {
    static const char *vs = "#version 330 core\nlayout(location=0) in vec2 aP; layout(location=1) in vec2 aT; layout(location=2) in vec4 aC;\n"
                            "out vec2 vT; out vec4 vC; void main() { gl_Position = vec4(aP, 0.0, 1.0); vT = aT; vC = aC; }\n";
    static const char *fs = "#version 330 core\nin vec2 vT; in vec4 vC; uniform sampler2D uT; out vec4 o;\n"
                            "void main() { vec4 t = texture(uT, vT); o = vec4(vC.rgb * t.rgb, vC.a * t.a); }\n";
    GLuint v = gl_compile(GL_VERTEX_SHADER, vs), f = gl_compile(GL_FRAGMENT_SHADER, fs);
    ui_prog = glCreateProgram(); glAttachShader(ui_prog, v); glAttachShader(ui_prog, f); glLinkProgram(ui_prog);
    glUseProgram(ui_prog); gl_bound_prog = ui_prog; glUniform1i(glGetUniformLocation(ui_prog, "uT"), 0);
    static uint8_t px[72][128][4];                     /* 16x8 glyph cells + a solid strip at the bottom */
    memset(px, 0, sizeof px);
    for (int c = 0; c < 128; c++) for (int y = 0; y < 8; y++) for (int x = 0; x < 8; x++)
        if ((uint8_t)font8x8_basic[c][y] & (1 << x)) { uint8_t *p = px[(c / 16) * 8 + y][(c % 16) * 8 + x]; p[0] = p[1] = p[2] = p[3] = 255; }
    for (int y = 64; y < 72; y++) for (int x = 0; x < 128; x++) { uint8_t *p = px[y][x]; p[0] = p[1] = p[2] = p[3] = 255; }
    glGenTextures(1, &ui_tex); gl_unit(15); glBindTexture(GL_TEXTURE_2D, ui_tex); bound_tex[15] = ui_tex;
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 128, 72, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    glGenVertexArrays(1, &ui_vao); glBindVertexArray(ui_vao);
    glGenBuffers(1, &ui_vbo); glBindBuffer(GL_ARRAY_BUFFER, ui_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof ui_v, NULL, GL_STREAM_DRAW);
    glEnableVertexAttribArray(0); glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 32, (void *)0);
    glEnableVertexAttribArray(1); glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 32, (void *)8);
    glEnableVertexAttribArray(2); glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 32, (void *)16);
    glBindVertexArray(gl_vao); glBindBuffer(GL_ARRAY_BUFFER, gl_vbo);
}
static void ui_begin(int px, int py, int pw, int ph, int cw, int ch) {
    if (rt_widescreen()) { int w43 = pw * 3 / 4; px += (pw - w43) / 2; pw = w43; }   /* menus keep 4:3 proportions in the middle */
    ui_px = px; ui_py = py; ui_pw = pw; ui_ph = ph; ui_cw = cw; ui_ch = ch; ui_nv = 0; ui_nseg = 0; }
static int ui_cur_tex;
static void ui_quad(float x, float y, float w, float h, float u0, float v0, float u1, float v1, uint32_t c) {
    if (ui_nv + 6 > (int)(sizeof ui_v / sizeof *ui_v / 8)) return;
    if (!ui_nseg || ui_seg[ui_nseg - 1].tex != ui_cur_tex) {
        if (ui_nseg == UI_SEGS) return;
        ui_seg[ui_nseg].first = ui_nv; ui_seg[ui_nseg].count = 0; ui_seg[ui_nseg].tex = ui_cur_tex; ui_nseg++;
    }
    ui_seg[ui_nseg - 1].count += 6;
    float X0 = ui_px + x / 640.0f * ui_pw, X1 = ui_px + (x + w) / 640.0f * ui_pw;
    float Y0 = ui_py + ui_ph - y / 480.0f * ui_ph, Y1 = ui_py + ui_ph - (y + h) / 480.0f * ui_ph;
    X0 = X0 / ui_cw * 2 - 1; X1 = X1 / ui_cw * 2 - 1; Y0 = Y0 / ui_ch * 2 - 1; Y1 = Y1 / ui_ch * 2 - 1;
    float r = (c >> 24) / 255.0f, g = ((c >> 16) & 255) / 255.0f, b = ((c >> 8) & 255) / 255.0f, a = (c & 255) / 255.0f;
    const float q[6][4] = {{X0, Y0, u0, v0}, {X1, Y0, u1, v0}, {X1, Y1, u1, v1}, {X0, Y0, u0, v0}, {X1, Y1, u1, v1}, {X0, Y1, u0, v1}};
    for (int i = 0; i < 6; i++) { float *o = &ui_v[ui_nv++ * 8]; o[0] = q[i][0]; o[1] = q[i][1]; o[2] = q[i][2]; o[3] = q[i][3]; o[4] = r; o[5] = g; o[6] = b; o[7] = a; }
}
void ui_rect(float x, float y, float w, float h, uint32_t rgba) { ui_cur_tex = 0; ui_quad(x, y, w, h, 4 / 128.0f, 66 / 72.0f, 5 / 128.0f, 67 / 72.0f, rgba); }
void ui_text(float x, float y, float scale, const char *s, uint32_t rgba) {
    ui_cur_tex = 0;
    for (; *s; s++, x += 8 * scale) {
        int c = (uint8_t)*s & 127; float u = (c % 16) * 8 / 128.0f, v = (c / 16) * 8 / 72.0f;
        if (c != ' ') ui_quad(x + scale, y + scale, 8 * scale, 8 * scale, u, v, u + 8 / 128.0f, v + 8 / 72.0f, 0x000000A0u);   /* shadow */
        ui_quad(x, y, 8 * scale, 8 * scale, u, v, u + 8 / 128.0f, v + 8 / 72.0f, rgba);
    }
}
/* textured quad from a registered texture (normalized uv) */
void ui_image(int tex, float x, float y, float w, float h, float u0, float v0, float u1, float v1, uint32_t rgba) {
    ui_cur_tex = tex; ui_quad(x, y, w, h, u0, v0, u1, v1, rgba);
}
/* register a 0xAARRGGBB image for ui_image; returns its id (0 on failure) */
int ui_register_texture(const uint32_t *argb, int w, int h) { return ui_register_pixels(argb, w, h, 1); }
/* (an id dropped is given again, but not in the same picture: what is drawn already keeps its texture) */
static int ui_free[UI_TEXTURES], ui_nfree, ui_gone[UI_TEXTURES], ui_ngone;
void ui_drop_texture(int id) { if (id > 0 && id < ui_ntex && ui_texs[id] && ui_ngone < UI_TEXTURES) { for (int i = 0; i < ui_ngone; i++) if (ui_gone[i] == id) return; ui_gone[ui_ngone++] = id; } }
static void ui_drop_now(void) {
    for (int i = 0; i < ui_ngone; i++) { int id = ui_gone[i]; for (int u = 0; u < 16; u++) if (bound_tex[u] == ui_texs[id]) bound_tex[u] = 0;
                                         glDeleteTextures(1, &ui_texs[id]); ui_texs[id] = 0; ui_free[ui_nfree++] = id; }
    ui_ngone = 0;
}
int ui_register_pixels(const uint32_t *argb, int w, int h, int smooth) {
    if (!gl_on || (ui_ntex >= UI_TEXTURES && !ui_nfree)) return 0;              /* (software renderer: no GL; the menus aren't drawn there) */
    GLuint t = 0; glGenTextures(1, &t);
    if (!t) { rt_log("gl", "ui_register_texture: no texture made (no GL context on this thread?)"); return 0; }   /* (issue #2) */
    gl_unit(15); glBindTexture(GL_TEXTURE_2D, t); bound_tex[15] = t;
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, argb);
    glGenerateMipmap(GL_TEXTURE_2D);                    /* text is drawn smaller than the 64px glyphs */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, smooth ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 4);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    int id = ui_nfree ? ui_free[--ui_nfree] : ui_ntex++;
    ui_texs[id] = t;
    return id;
}
static void ui_end(void) {
    if (!ui_nv) { ui_drop_now(); return; }
    if (!ui_prog) ui_init();
    glViewport(0, 0, ui_cw, ui_ch);
    glEnable(GL_BLEND); glBlendEquation(GL_FUNC_ADD); glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE);
    glUseProgram(ui_prog); gl_bound_prog = ui_prog;
    gl_unit(0); glBindSampler(0, 0); bound_smp[0] = 0;
    ui_texs[0] = ui_tex;
    glBindVertexArray(ui_vao); glBindBuffer(GL_ARRAY_BUFFER, ui_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof ui_v, NULL, GL_STREAM_DRAW);
    glBufferSubData(GL_ARRAY_BUFFER, 0, (GLsizeiptr)ui_nv * 32, ui_v);
    for (int i = 0; i < ui_nseg; i++) {
        glBindTexture(GL_TEXTURE_2D, ui_texs[ui_seg[i].tex]);
        glDrawArrays(GL_TRIANGLES, ui_seg[i].first, ui_seg[i].count);
    }
    bound_tex[0] = ui_texs[ui_nseg ? ui_seg[ui_nseg - 1].tex : 0];
    glBindVertexArray(gl_vao); glBindBuffer(GL_ARRAY_BUFFER, gl_vbo);
    glViewport(0, 0, SW, SH);
    gls.valid = 0; ui_nv = 0; ui_drop_now();
}

/* menus drawn into the EFB itself (when the frame is read back instead of shown by GL) */
static void gl_overlay_efb(int sx, int sy, int w, int h) {
    gl_flush(); efb_clean.on = 0; if (efb_part(sy, h) != 1) efb_join();
    glDisable(GL_SCISSOR_TEST); glColorMask(1, 1, 1, 1);
    ui_begin(sx * gl_scale, (EFB_H - (sy + h)) * gl_scale, w * gl_scale, h * gl_scale, SW, SH); menu_draw(); ui_end();
    glEnable(GL_SCISSOR_TEST);
}

/* two worlds (rt_state.c): each has its own EFB. The game takes a finished picture out of it only at the start of its next field, when the other world
   has drawn already. Everything queued is drawn first: it reads the memory of the world that ends its turn */
static void gl_world_turn(void) {
    static struct { GLuint fbo, color, depth; int scale; } o; gl_flush(); efb_clean.on = 0;
    int fresh = !o.fbo; if (fresh) { glGenFramebuffers(1, &o.fbo); glGenTextures(1, &o.color); glGenRenderbuffers(1, &o.depth); }
    if (fresh || o.scale != gl_scale) {
        o.scale = gl_scale; gl_unit(15); glBindTexture(GL_TEXTURE_2D, o.color); bound_tex[15] = o.color;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, SW, SH, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glBindRenderbuffer(GL_RENDERBUFFER, o.depth); glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, SW, SH);
        glBindFramebuffer(GL_FRAMEBUFFER, o.fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, o.color, 0); glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, o.depth);
        glDisable(GL_SCISSOR_TEST); glColorMask(1, 1, 1, 1); glDepthMask(1); glClearColor(0, 0, 0, 0); glClearDepth(1.0); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); glEnable(GL_SCISSOR_TEST);
    }
#define SWAP_(a, b) do { __typeof__(a) t_ = a; a = b; b = t_; } while (0)
    SWAP_(gl_fbo, o.fbo); SWAP_(gl_color, o.color); SWAP_(gl_depth, o.depth);      /* (the workshop rows, tw_fbo, are used up within a field: one for both) */
#undef SWAP_
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo); glViewport(0, 0, SW, SH); efb_at = 0; gls.valid = 0; gl_cur_ok = 0;
}

/* change the internal resolution while running (options menu) */
static void gl_set_scale(int s) {
    if (s < 1) s = 1; if (s > 8) s = 8;
    s = filter_scale(s);
    if (s == gl_scale) return;
    gl_flush(); efb_clean.on = 0;
    gl_scale = s;
    gl_unit(15); glBindTexture(GL_TEXTURE_2D, gl_color); bound_tex[15] = gl_color;
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, SW, SH, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);
    glBindRenderbuffer(GL_RENDERBUFFER, gl_depth); glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, SW, SH);
    if (efb_split) { tw_storage(); glBindTexture(GL_TEXTURE_2D, gl_color); }
    /* (new memory: as at the start, nothing in it) */
    glDisable(GL_SCISSOR_TEST); glColorMask(1, 1, 1, 1); glDepthMask(1); glClearColor(0, 0, 0, 0); glClearDepth(1.0);
    if (efb_split) { glBindFramebuffer(GL_FRAMEBUFFER, tw_fbo); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); }
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo); glViewport(0, 0, SW, SH);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); glEnable(GL_SCISSOR_TEST);
    while (ngc) gc_remove(0);                          /* EFB copy textures are sized by the scale */
    if (gc_prog[0]) for (int i = 0; i < 3; i++) { glUseProgram(gc_prog[i]); gl_bound_prog = gc_prog[i]; glUniform1i(gc_u_h[i], SH); }
    gls.valid = 0; gl_cur_ok = 0;
    rt_log("gl", "internal resolution %dx%d (%dx)", SW, SH, gl_scale);
}

/* the GPU's time for each frame (perf_log): a timer query from the frame's first draws to its
   present (begun right after the last present it would count the GPU's idle time too), read once it
   is known (GPU_FRAMES later at most; not waited for). AMD's driver counts waits in it all the same:
   15 ms for a black screen, less at a higher render_scale. The GPU's load: Windows' "GPU Engine"
   counters (Task Manager), not this. */
#define GPU_FRAMES 8
#define GL_TIME_ELAPSED_ 0x88BFu
#define GL_QUERY_RESULT_ 0x8866u
#define GL_QUERY_RESULT_AVAILABLE_ 0x8867u
static struct {
    int state, running;                         /* 0: not looked, 1: on, -1: off */
    GLuint q[GPU_FRAMES]; uint64_t frame[GPU_FRAMES]; uint32_t w, r;
    void (GLAPIENTRY *gen)(GLsizei, GLuint *), (GLAPIENTRY *begin)(GLenum, GLuint), (GLAPIENTRY *end)(GLenum);
    void (GLAPIENTRY *get)(GLuint, GLenum, GLuint *), (GLAPIENTRY *get64)(GLuint, GLenum, uint64_t *);
} gpu;
static void gpu_frame_begin(void) {
    if (gpu.running || gpu.state < 0) return;
    if (!gpu.state) {
        *(void **)&gpu.gen = plat_gl_proc("glGenQueries"); *(void **)&gpu.begin = plat_gl_proc("glBeginQuery"); *(void **)&gpu.end = plat_gl_proc("glEndQuery");
        *(void **)&gpu.get = plat_gl_proc("glGetQueryObjectuiv"); *(void **)&gpu.get64 = plat_gl_proc("glGetQueryObjectui64v");
        gpu.state = gpu.gen && gpu.begin && gpu.end && gpu.get && gpu.get64 ? 1 : -1;
        if (gpu.state < 0) return;
        gpu.gen(GPU_FRAMES, gpu.q);
    }
    while (gpu.r != gpu.w) {
        GLuint ready = 0; gpu.get(gpu.q[gpu.r % GPU_FRAMES], GL_QUERY_RESULT_AVAILABLE_, &ready); if (!ready) break;
        uint64_t ns = 0; gpu.get64(gpu.q[gpu.r % GPU_FRAMES], GL_QUERY_RESULT_, &ns); perf_gpu(gpu.frame[gpu.r % GPU_FRAMES], ns); gpu.r++;
    }
    if (gpu.w - gpu.r >= GPU_FRAMES) return;        /* (the GPU is that far behind: this frame isn't timed) */
    gpu.begin(GL_TIME_ELAPSED_, gpu.q[gpu.w % GPU_FRAMES]); gpu.frame[gpu.w % GPU_FRAMES] = perf_frames(PERF_RENDER) + 1; gpu.running = 1;
}
static void gpu_frame_end(void) { if (gpu.running) { gpu.end(GL_TIME_ELAPSED_); gpu.running = 0; gpu.w++; } }

/* The Options menu pauses the game (rt_menu.c): the last frame shown is kept (gl_pause_grab, at
   that frame's present) and shown again under the menu while the game stands still
   (gl_pause_repaint: a present of its own, outside the game's frames - not counted as one). */
#define LDS_PAUSE(x) __atomic_load_n(&(x), __ATOMIC_SEQ_CST)
static GLuint pause_fbo, pause_tex; static int pause_w, pause_h;
static void gl_pause_grab(int sx, int sy, int w, int h, int to_window) {   /* (to_window: gl_present's bindings, scissor off; else the EFB's, scissor on) */
    if (!to_window) { gl_flush(); if (efb_part(sy, h) != 1) efb_join(); }
    int pw = w * gl_scale, ph = h * gl_scale;
    if (!to_window) { gl_flush(); glDisable(GL_SCISSOR_TEST); }
    if (!pause_fbo) { glGenFramebuffers(1, &pause_fbo); glGenTextures(1, &pause_tex); }
    if (pw != pause_w || ph != pause_h) {
        gl_unit(15); glBindTexture(GL_TEXTURE_2D, pause_tex); bound_tex[15] = pause_tex;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, pw, ph, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, pause_fbo);
        glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, pause_tex, 0);
        pause_w = pw; pause_h = ph;
    }
    glBindFramebuffer(GL_READ_FRAMEBUFFER, gl_fbo); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, pause_fbo);
    glBlitFramebuffer(sx * gl_scale, (EFB_H - (sy + h)) * gl_scale, (sx + w) * gl_scale, (EFB_H - sy) * gl_scale, 0, 0, pw, ph, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    if (to_window) { glBindFramebuffer(GL_READ_FRAMEBUFFER, gl_fbo); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0); }
    else { glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo); glEnable(GL_SCISSOR_TEST); gls.valid = 0; }
    __atomic_store_n(&pause_have, 1, __ATOMIC_SEQ_CST); __atomic_store_n(&pause_grab, 0, __ATOMIC_SEQ_CST);
}
/* without a window to show it in (frames read back: the Linux tests), the picture with the menu
   over it is made in a framebuffer of its own and handed over as a frame (plat_present) */
static void gl_pause_repaint_readback(void) {
    static GLuint out_fbo, out_tex; static int out_w, out_h; static uint32_t *px; static size_t cap;
    int w = pause_w, h = pause_h;
    if (!out_fbo) { glGenFramebuffers(1, &out_fbo); glGenTextures(1, &out_tex); }
    if (w != out_w || h != out_h) {
        gl_unit(15); glBindTexture(GL_TEXTURE_2D, out_tex); bound_tex[15] = out_tex;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);
        glBindFramebuffer(GL_FRAMEBUFFER, out_fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, out_tex, 0);
        out_w = w; out_h = h;
    }
    glDisable(GL_SCISSOR_TEST); glColorMask(1, 1, 1, 1);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, pause_fbo); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, out_fbo);
    glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, out_fbo);
    ui_begin(0, 0, w, h, w, h); menu_draw(); ui_end();
    if ((size_t)w * h > cap) { cap = (size_t)w * h; px = realloc(px, cap * 4); }
    glReadPixels(0, 0, w, h, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, px);
    for (int y = 0; y < h / 2; y++) for (int x = 0; x < w; x++) {   /* (GL's rows are bottom-up) */
        uint32_t t = px[(size_t)y * w + x]; px[(size_t)y * w + x] = px[(size_t)(h - 1 - y) * w + x]; px[(size_t)(h - 1 - y) * w + x] = t; }
    glEnable(GL_SCISSOR_TEST);
    glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
    gls.valid = 0;
    plat_present(px, w, h);
}
static void gl_pause_repaint(void) {
    int px, py, pw, ph, cw, ch;
    if (!pause_have) return;
    if (!plat_gl_present_begin(&px, &py, &pw, &ph, &cw, &ch)) { gl_flush(); gl_pause_repaint_readback(); return; }
    gl_flush();
    if (cw > 0 && ch > 0) {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, pause_fbo); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        glDisable(GL_SCISSOR_TEST); glColorMask(1, 1, 1, 1);
        if (pw != cw || ph != ch) { glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); }   /* bars */
        glBlitFramebuffer(0, 0, pause_w, pause_h, px, py, px + pw, py + ph, GL_COLOR_BUFFER_BIT, GL_LINEAR);
        ui_begin(px, py, pw, ph, cw, ch); menu_draw(); ui_end();
        glEnable(GL_SCISSOR_TEST);
        glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
        gls.valid = 0;
    }
    plat_gl_present_end();                              /* (now: not a frame of the game's - no swap_waits, no frame counted) */
}
/* RT_GL_DUMP=<folder> (testing): every RT_DUMP_EVERY-th frame shown (60; from RT_DUMP_FROM on) as
   the EFB holds it at the internal resolution, frame_NNNNN.ppm - before / after pictures of the GPU's
   own path (the read-back frames have the Linux tests' dumps) */
static void gl_dump_frame(int sx, int sy, int w, int h) {
    static int init, every, from, n; static const char *dir; static uint32_t *px; static size_t cap;
    if (!init) { init = 1; dir = getenv("RT_GL_DUMP"); const char *e = getenv("RT_DUMP_EVERY"), *f = getenv("RT_DUMP_FROM"); every = e ? atoi(e) : 60; from = f ? atoi(f) : 0; }
    n++;
    if (!dir || every <= 0 || n % every || n < from) return;
    int S = gl_scale, W = w * S, H = h * S;
    if ((size_t)W * H > cap) { cap = (size_t)W * H; px = realloc(px, cap * 4); }
    glReadPixels(sx * S, (EFB_H - (sy + h)) * S, W, H, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, px);
    char p[1200]; snprintf(p, sizeof p, "%s/frame_%05d.ppm", dir, n);
    FILE *f = fopen(p, "wb"); if (!f) return;
    fprintf(f, "P6\n%d %d\n255\n", W, H);
    for (int y = H - 1; y >= 0; y--) for (int x = 0; x < W; x++) { uint32_t c = px[(size_t)y * W + x]; fputc(c >> 16 & 255, f); fputc(c >> 8 & 255, f); fputc(c & 255, f); }
    fclose(f);
}
static int gl_present(int sx, int sy, int w, int h) {
    int px, py, pw, ph, cw, ch;
    if (!plat_gl_present_begin(&px, &py, &pw, &ph, &cw, &ch)) return 0;
    gl_flush(); if (efb_part(sy, h) != 1) efb_join();
    if (cw > 0 && ch > 0) {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, gl_fbo); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        glDisable(GL_SCISSOR_TEST); glColorMask(1, 1, 1, 1);
        if (pw != cw || ph != ch) { glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT); }   /* bars */
        glBlitFramebuffer(sx * gl_scale, (EFB_H - (sy + h)) * gl_scale, (sx + w) * gl_scale, (EFB_H - sy) * gl_scale, px, py, px + pw, py + ph, GL_COLOR_BUFFER_BIT, GL_LINEAR);
        gl_dump_frame(sx, sy, w, h);
        if (LDS_PAUSE(pause_grab)) gl_pause_grab(sx, sy, w, h, 1);    /* (the Options menu opens: this picture stays up under it) */
        ui_begin(px, py, pw, ph, cw, ch); menu_draw(); ui_end();     /* in-game menus on top */
        glEnable(GL_SCISSOR_TEST);
        glBindFramebuffer(GL_FRAMEBUFFER, gl_fbo);
        gls.valid = 0;
    }
    gpu_frame_end();
    if (!g_gxt_on) tile_spare_make();                              /* (no render thread to make it in its idle time) */
    if (g_gxt_on) swap_waits = 1; else plat_gl_present_end();   /* (gx_render_swap) */
    return 1;
}
#include "rt_tevtest.inc"
