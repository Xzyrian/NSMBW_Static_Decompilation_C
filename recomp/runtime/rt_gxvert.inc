/* The queued draws' vertices, straight from the game's format into the batch's (rt_gxgl.inc run_pdraw):
 * xform_draw + pack_verts in one pass with 4-wide vectors, for the formats the game draws with. The map
 * has 80,000 vertices a frame, nearly all of them models': every attribute indexed, one texture
 * coordinate, and two or three more made from the normal (EGG's light maps), 7 vertices to a strip.
 * What a vertex doesn't use (the normal of an unlit draw without light maps) isn't fetched.
 *
 * The same operations in the same order as there, so the same bits: RT_CHECKXFORM=1 does every draw both
 * ways and reports the first differences. vf_setup says which draws it can do (the others: the old way). */
#include <immintrin.h>
typedef struct { __m128i shuf, sra; __m128 sc; int off, idx, isf, bytes, arr; } vattr;      /* idx: 0 in the vertex, 1 / 2 bytes of index */
typedef struct {
    __m128 m[4], post[4];                        /* (columns) */
    int off, src, zone, proj, norm, post_on, same;   /* off: of its matrix index, -1 none; src: 0 position, 1 normal, 2.. texture coordinate, -1 none; same: as the one before, up to post */
} vtg;
typedef struct {
    int step, pn, ortho, need_n, ntex, ntc, lit;
    vattr pos, nrm, tc[8]; int tcn[8];
    __m128 pm[4], pa, pb;                        /* position matrix; projection: xyz * pa + (ortho: 1, else z of it) * pb */
    float nm[9];
    struct { int off, idx, fmt; } col[2];
    struct { int mode; uint32_t vm, k, mvm, mk, avm, ak; __m128 lm; } ch[2];   /* mode 0: (vertex colour & vm) | k; 1: material * ambient / 255 where lm; 2: lights */
    vtg tg[8];
} vfast;
#define VF_CROSS(q) (((uintptr_t)(q) & 4095) > 4080)       /* 16 bytes from here would reach the next page: maybe not there */
static inline __m128i vf_load(const uint8_t *q, int bytes) {
    if (__builtin_expect(!VF_CROSS(q), 1)) return _mm_loadu_si128((const __m128i *)q);
    uint8_t t[16] = {0}; memcpy(t, q, (size_t)bytes); return _mm_loadu_si128((const __m128i *)t);
}
static inline const uint8_t *vf_at(const uint8_t *v, int off, int idx, int arr, const xfview *V) {
    const uint8_t *q = v + off;
    if (!idx) return q;
    uint32_t i = idx == 1 ? q[0] : (uint32_t)(q[0] << 8 | q[1]);
    return g_base + ((V->abase[arr] + i * V->astride[arr]) & 0x3FFFFFFF);
}
static inline __m128 vf_fetch(const vattr *a, const uint8_t *v, const xfview *V) {
    __m128i x = _mm_shuffle_epi8(vf_load(vf_at(v, a->off, a->idx, a->arr, V), a->bytes), a->shuf);
    if (a->isf) return _mm_castsi128_ps(x);
    return _mm_mul_ps(_mm_cvtepi32_ps(_mm_sra_epi32(x, a->sra)), a->sc);
}
static inline uint32_t vf_color(const uint8_t *q, int fmt) {
    uint32_t c;
    if (fmt >= 5) { memcpy(&c, q, 4); return c; }
    float f[4]; read_color(&q, fmt, f); uint8_t b[4]; for (int i = 0; i < 4; i++) b[i] = (uint8_t)f[i]; memcpy(&c, b, 4); return c;
}
#define VF_SPLAT(v, i) _mm_shuffle_ps(v, v, _MM_SHUFFLE(i, i, i, i))
static inline __m128 vf_mul34(const __m128 m[4], __m128 v) {       /* ((x + y) + z) + w, as the scalar code */
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(m[0], VF_SPLAT(v, 0)), _mm_mul_ps(m[1], VF_SPLAT(v, 1))), _mm_mul_ps(m[2], VF_SPLAT(v, 2))), m[3]);
}
static inline void vf_cols(__m128 m[4], const void *rows) {
    const float *r = (const float *)rows;
    m[0] = _mm_loadu_ps(r); m[1] = _mm_loadu_ps(r + 4); m[2] = _mm_loadu_ps(r + 8); m[3] = _mm_setzero_ps();
    _MM_TRANSPOSE4_PS(m[0], m[1], m[2], m[3]);
}
static int vf_attr(vattr *a, int type, int cnt, int fmt, float sc, int arr, int *off) {
    static const uint8_t size[8] = {1, 1, 2, 2, 4, 4, 4, 4};
    static uint8_t shuf[4][8][16]; static int made;             /* [numbers][format]: big-endian to one a lane */
    if (!made) {
        memset(shuf, 0x80, sizeof shuf); made = 1;
        for (int c = 1; c < 4; c++) for (int f = 0; f < 8; f++) for (int i = 0; i < c; i++) for (int b = 0; b < size[f]; b++)
            shuf[c][f][4 * i + (f == 1 || f == 3 ? 3 - b : size[f] - 1 - b)] = (uint8_t)(i * size[f] + b);   /* (signed ones at the top, shifted down) */
    }
    int sz = size[fmt];
    a->shuf = _mm_loadu_si128((const __m128i *)shuf[cnt][fmt]); a->sra = _mm_cvtsi32_si128(fmt == 1 ? 24 : fmt == 3 ? 16 : 0); a->sc = _mm_set1_ps(sc);
    a->isf = fmt >= 4; a->bytes = cnt * sz; a->arr = arr; a->idx = type - 1; a->off = *off;
    return *off += type == 1 ? cnt * sz : type - 1;
}
/* what P's draws need, from the XF registers of now (P was just made from them); 0: not a format for this */
static int vf_setup(vfast *F, const xfplan *P) {
    static const uint8_t csize[8] = {2, 3, 4, 2, 3, 4, 4, 4};
    if (P->nt && P->nbt) return 0;
    if (!P->pt) return 0;
    for (int t = 0; t < P->ntex; t++) if (P->tg[t].type != 0 || P->tg[t].row == 3 || P->tg[t].row == 4) return 0;
    memset(F, 0, sizeof *F);
    int off = 0, tmoff[8];
    F->pn = P->pn_vtx; off += F->pn;
    for (int i = 0; i < 8; i++) { tmoff[i] = P->tm_vtx[i] ? off : -1; off += P->tm_vtx[i]; }
    vf_attr(&F->pos, P->pt, P->pcnt, P->pfmt, P->psc, 0, &off);
    if (P->nt) vf_attr(&F->nrm, P->nt, 3, P->nfmt, P->nsc, 1, &off);
    for (int c = 0; c < 2; c++) {
        F->col[c].off = P->ct[c] ? off : -1; F->col[c].idx = P->ct[c] - 1; F->col[c].fmt = P->cfmt[c];
        off += P->ct[c] == 1 ? csize[P->cfmt[c]] : P->ct[c] ? P->ct[c] - 1 : 0;
    }
    vattr tc[8]; for (int t = 0; t < 8; t++) if (P->tt[t]) vf_attr(&tc[t], P->tt[t], 1 + P->tcnt[t], P->tfmt[t], P->tsc[t], 4 + t, &off);
    F->step = off; F->ortho = P->ortho; F->ntex = P->ntex;
    if (!F->pn) vf_cols(F->pm, P->pm);
    memcpy(F->nm, P->nm, sizeof F->nm);
    F->pa = _mm_setr_ps(P->proj[0], P->proj[2], P->proj[4], 0); F->pb = _mm_setr_ps(P->proj[1], P->proj[3], P->proj[5], 0);
    for (int c = 0; c < 2; c++) {
        F->ch[c].vm = 0xFFFFFFFFu;
        if (c >= P->nchan) continue;
        uint32_t mat = BSWAP32(gx.xf_regs[0x0C + c]), amb = BSWAP32(gx.xf_regs[0x0A + c]), lm = 0;   /* (in memory order: r first) */
        F->ch[c].vm = 0;
        for (int comp = 0; comp < 2; comp++) {
            uint32_t ctl = gx.xf_regs[0x0E + c + 2 * comp], b = comp ? 0xFF000000u : 0x00FFFFFFu;
            if (ctl & 1) F->ch[c].mvm |= b; else F->ch[c].mk |= mat & b;
            if (ctl & 0x40) F->ch[c].avm |= b; else F->ch[c].ak |= amb & b;
            if (ctl & 2) { lm |= b; if (((ctl >> 2) & 15) | ((ctl >> 11) & 15)) F->ch[c].mode = 2; }
        }
        if (F->ch[c].mode == 2) F->lit = 1;
        else if (lm) { F->ch[c].mode = 1; F->ch[c].lm = _mm_castsi128_ps(_mm_cvtepi8_epi32(_mm_cvtsi32_si128((int)lm))); }
        else { F->ch[c].vm = F->ch[c].mvm; F->ch[c].k = F->ch[c].mk; }
    }
    F->need_n = F->lit && P->nt;
    int tcat[8]; for (int t = 0; t < 8; t++) tcat[t] = -1;
    for (int t = 0; t < P->ntex; t++) {
        vtg *g = &F->tg[t]; int row = P->tg[t].row;
        g->src = -1;
        if (row == 0) g->src = 0;
        else if (row == 1) { if (P->nt) { g->src = 1; F->need_n = 1; } }
        else if (row >= 5 && row <= 12 && P->tt[row - 5]) {
            if (tcat[row - 5] < 0) { tcat[row - 5] = F->ntc; F->tc[F->ntc++] = tc[row - 5]; }
            g->src = 2 + tcat[row - 5];
        }
        g->zone = !P->tg[t].form || !(row == 0 || row == 1);          /* (its third number is 1) */
        g->off = P->tg[t].tm_const ? -1 : tmoff[t]; if (g->off < 0) vf_cols(g->m, P->tg[t].tm);
        g->proj = P->tg[t].proj;
        g->post_on = P->dual && !P->tg[t].post_none; g->norm = g->post_on && P->tg[t].postnorm;
        if (g->post_on) vf_cols(g->post, P->tg[t].post_m);
        const vtg *q = g - 1;                                       /* (two light maps: one matrix, as a rule) */
        g->same = t && q->src == g->src && q->zone == g->zone && q->proj == g->proj && q->norm == g->norm && q->off < 0 && g->off < 0 && !memcmp(q->m, g->m, sizeof g->m);
    }
    return 1;
}
static void vf_run(const vfast *F, const xfview *V, uint32_t count, const uint8_t *v, uint8_t *o, size_t stride, const float vp[6]) {
    const __m128 one = _mm_set1_ps(1.0f), c255 = _mm_set1_ps(255.0f);
    const __m128 vs = _mm_setr_ps(vp[0], vp[1], vp[2], 0), vb = _mm_setr_ps(vp[4], vp[5], vp[3], 0);
    const __m128 vk = _mm_setr_ps(2.0f / EFB_W, 2.0f / EFB_H, 2.0f / 16777215.0f, 0);
    const __m128 negy = _mm_setr_ps(0.0f, -0.0f, 0.0f, 0.0f), negxz = _mm_setr_ps(-0.0f, 0.0f, -0.0f, 0.0f), neg = _mm_set1_ps(-0.0f);
    __m128 pmv[4], tmv[8][4]; int pnl = -1, tml[8]; const __m128 *pm = F->pm;
    if (F->pn) pm = pmv;
    for (int t = 0; t < F->ntex; t++) tml[t] = -1;
    for (uint32_t n = 0; n < count; n++, v += F->step, o += stride) {
        if (F->pn) { int i = v[0] & 63; if (i != pnl) { pnl = i; vf_cols(pmv, V->mtx + i * 4); } }
        __m128 src[10];
        src[0] = vf_fetch(&F->pos, v, V);
        if (F->need_n) src[1] = vf_fetch(&F->nrm, v, V);
        for (int k = 0; k < F->ntc; k++) src[2 + k] = vf_fetch(&F->tc[k], v, V);
        /* ---- position: eye space, clip space, GL's clip space */
        __m128 mv = vf_mul34(pm, src[0]), c, w;
        if (F->ortho) { c = _mm_add_ps(_mm_mul_ps(F->pa, mv), F->pb); w = one; }
        else {
            __m128 z = VF_SPLAT(mv, 2);
            c = _mm_add_ps(_mm_mul_ps(F->pa, mv), _mm_blend_ps(_mm_mul_ps(F->pb, z), F->pb, 4)); w = _mm_xor_ps(z, neg);
        }
        __m128 p = _mm_mul_ps(_mm_add_ps(_mm_mul_ps(c, vs), _mm_mul_ps(vb, w)), vk);
        p = _mm_add_ps(_mm_xor_ps(p, negy), _mm_xor_ps(w, negxz));      /* x - w, w - y, z - w */
        _mm_storeu_ps((float *)o, _mm_blend_ps(p, w, 8));
        /* ---- colours */
        uint32_t cv[2];
        for (int ch = 0; ch < 2; ch++) {
            uint32_t vc = 0xFFFFFFFFu;
            if (F->col[ch].off >= 0) vc = vf_color(vf_at(v, F->col[ch].off, F->col[ch].idx, 2 + ch, V), F->col[ch].fmt);
            cv[ch] = (vc & F->ch[ch].vm) | F->ch[ch].k;
            if (__builtin_expect(F->ch[ch].mode == 0, 1)) continue;
            if (F->ch[ch].mode == 1) {
                __m128 m = _mm_cvtepi32_ps(_mm_cvtepu8_epi32(_mm_cvtsi32_si128((int)((vc & F->ch[ch].mvm) | F->ch[ch].mk))));
                __m128 a = _mm_cvtepi32_ps(_mm_cvtepu8_epi32(_mm_cvtsi32_si128((int)((vc & F->ch[ch].avm) | F->ch[ch].ak))));
                __m128i r = _mm_cvttps_epi32(_mm_blendv_ps(m, _mm_div_ps(_mm_mul_ps(m, a), c255), F->ch[ch].lm));
                r = _mm_packus_epi32(r, r); cv[ch] = (uint32_t)_mm_cvtsi128_si32(_mm_packus_epi16(r, r)); continue;
            }
            float mf[4], nf[4] = {0}, nv[3] = {0, 0, 0}, vf[4], out[4]; uint8_t b[4]; _mm_storeu_ps(mf, mv);
            if (F->need_n) {
                _mm_storeu_ps(nf, src[1]);
                const float *NM = F->pn ? (const float *)(V->nrm + (v[0] & 63) * 3) : F->nm;
                for (int i = 0; i < 3; i++) nv[i] = NM[i * 3] * nf[0] + NM[i * 3 + 1] * nf[1] + NM[i * 3 + 2] * nf[2];
                float nl = sqrtf(nv[0] * nv[0] + nv[1] * nv[1] + nv[2] * nv[2]); if (nl > 0) { nv[0] /= nl; nv[1] /= nl; nv[2] /= nl; }
            }
            memcpy(b, &vc, 4); for (int i = 0; i < 4; i++) vf[i] = b[i];
            light_channel(V->regs, V->lmem, ch, mf, nv, vf, out);
            for (int i = 0; i < 4; i++) b[i] = out[i] <= 0 ? 0 : out[i] >= 255 ? 255 : (uint8_t)out[i];
            memcpy(&cv[ch], b, 4);
        }
        memcpy(o + 16, cv, 8);
        /* ---- texture coordinates */
        __m128 r = one; uint8_t *to = o + 24;
        for (int t = 0; t < F->ntex; t++, to += 12) {
            const vtg *g = &F->tg[t];
            if (!g->same) {
                __m128 s = g->src >= 0 ? src[g->src] : _mm_setzero_ps();
                if (g->zone) s = _mm_blend_ps(s, one, 4);
                const __m128 *M = g->m;
                if (g->off >= 0) { int i = v[g->off] & 63; if (i != tml[t]) { tml[t] = i; vf_cols(tmv[t], V->mtx + i * 4); } M = tmv[t]; }
                r = vf_mul34(M, s);
                if (!g->proj) r = _mm_blend_ps(r, one, 4);
                if (g->norm) {
                    __m128 q = _mm_mul_ps(r, r), l = _mm_sqrt_ss(_mm_add_ss(_mm_add_ss(q, VF_SPLAT(q, 1)), VF_SPLAT(q, 2)));
                    if (_mm_comigt_ss(l, _mm_setzero_ps())) r = _mm_div_ps(r, VF_SPLAT(l, 0));
                }
            }
            __m128 u = g->post_on ? vf_mul34(g->post, r) : r;
            if (t + 1 < F->ntex) _mm_storeu_ps((float *)to, u);           /* (the fourth number: written over by the next) */
            else { _mm_storel_pi((__m64 *)to, u); _mm_store_ss((float *)(to + 8), _mm_movehl_ps(u, u)); }
        }
    }
}
