/* RT_TEVCHECK=<rounds> (testing): the programs of every known TEV configuration (shaderkeys_base.bin) draw
   the same random picture in whole numbers (tev_fs_source_i) and in floats (tev_fs_source): both must be
   the same to the bit. Then the game ends. To run after a change to either, on each kind of GPU there is. */
enum { TT_SIDE = 64, TT_TEX = 256, TT_STRIDE = 24 + 12 * 8 };
static uint32_t tt_seed = 1;
static uint32_t tt_rand(void) { tt_seed ^= tt_seed << 13; tt_seed ^= tt_seed >> 17; tt_seed ^= tt_seed << 5; return tt_seed; }
static int tt_reg(void) { return (int)(tt_rand() % 2048) - 1024; }          /* a TEV register: 11 bits, signed */
static GLuint tt_program(GLuint vs, char *src) {
    GLuint f = gl_compile(GL_FRAGMENT_SHADER, src), p = glCreateProgram();
    glAttachShader(p, vs); glAttachShader(p, f); glLinkProgram(p); glDeleteShader(f); free(src);
    GLint ok = 0; glGetProgramiv(p, GL_LINK_STATUS, &ok); if (!ok) rt_log("tevcheck", "a program doesn't link");
    return p;
}
static void tt_uniforms(GLuint p, int flt, const gluni *u) {
#define L(n) glGetUniformLocation(p, n)
    glUseProgram(p);
    if (flt) { uni4f(L("uReg"), 4, u->regs); uni4f8(L("uReg8"), 4, u->regs); uni4f(L("uKonst"), 4, u->kon); uni4f8(L("uKonst8"), 4, u->kon); uni2f(L("uAref"), 1, u->aref); }
    else { glUniform4iv(L("uReg"), 4, u->regs); glUniform4iv(L("uKonst"), 4, u->kon); glUniform2iv(L("uAref"), 1, u->aref); }
    glUniform2iv(L("uCScale"), 8, u->cs); glUniform4iv(L("uIndMtx"), 6, u->im); glUniform2iv(L("uIndDim"), 4, u->inddim); glUniform2iv(L("uMapDim"), 16, u->mapdim); glUniform1i(L("uLtS"), 1);
    for (int i = 0; i < 12; i++) { char n[8]; snprintf(n, sizeof n, i < 8 ? "uT%d" : "uI%d", i & 7); glUniform1i(L(n), i); }
#undef L
}
static void tt_random(gluni *u) {
    memset(u, 0, sizeof *u);
    for (int i = 0; i < 16; i++) { u->regs[i] = tt_rand() & 3 ? tt_reg() : (int)(tt_rand() & 255); u->kon[i] = tt_reg(); u->cs[i] = TT_TEX * 128; }
    if (tt_rand() & 1) { u->aref[0] = (int)(tt_rand() & 255); u->aref[1] = (int)(tt_rand() & 255); }
    for (int i = 0; i < 24; i++) u->im[i] = i % 4 == 3 ? 10 + (int)(tt_rand() % 6) : tt_reg();
    for (int i = 0; i < 8; i++) u->inddim[i] = TT_TEX;
    for (int i = 0; i < 32; i++) u->mapdim[i] = TT_TEX;
}
static void tt_square(void) {                         /* over the whole picture; random colours and coordinates in its corners */
    static const float at[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}}; static const int corner[6] = {0, 1, 2, 0, 2, 3};
    uint8_t v[4][TT_STRIDE], o[6][TT_STRIDE]; memset(v, 0, sizeof v);
    for (int k = 0; k < 4; k++) {
        float *f = (float *)v[k]; f[0] = at[k][0]; f[1] = at[k][1]; f[3] = 1;
        uint32_t c[2] = {tt_rand(), tt_rand()}; memcpy(f + 4, c, 8);
        for (int i = 0; i < 8; i++) { f[6 + 3 * i] = (float)(tt_rand() % 4000) / 1000.0f - 1; f[7 + 3 * i] = (float)(tt_rand() % 4000) / 1000.0f - 1; f[8 + 3 * i] = 1; }
    }
    for (int i = 0; i < 6; i++) memcpy(o[i], v[corner[i]], TT_STRIDE);
    glBufferData(GL_ARRAY_BUFFER, sizeof o, o, GL_STREAM_DRAW);
}
static void tev_check(void) {
    const char *e = getenv("RT_TEVCHECK"); if (!e) return;
    static uint32_t want[TT_SIDE * TT_SIDE], got[TT_SIDE * TT_SIDE], px[TT_TEX * TT_TEX];
    GLuint vs = gl_compile(GL_VERTEX_SHADER, VS), fbo, target, vao, vbo; int n = 0, programs = 0, bad = 0;
    char path[1200]; snprintf(path, sizeof path, "%s/shaderkeys_base.bin", g_root); tevkey *ks = sk_read(path, &n);
    glActiveTexture(GL_TEXTURE0 + 15); glGenTextures(1, &target); glBindTexture(GL_TEXTURE_2D, target);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, TT_SIDE, TT_SIDE, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    glGenFramebuffers(1, &fbo); glBindFramebuffer(GL_FRAMEBUFFER, fbo); glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, target, 0);
    glViewport(0, 0, TT_SIDE, TT_SIDE); glDisable(GL_SCISSOR_TEST); glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glDisable(GL_BLEND); glColorMask(1, 1, 1, 1); glClearColor(0.2f, 0.4f, 0.6f, 0.8f);
    for (GLuint u = 0; u < 12; u++) {
        for (int i = 0; i < TT_TEX * TT_TEX; i++) px[i] = tt_rand();
        GLuint t; glActiveTexture(GL_TEXTURE0 + u); glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t); glBindSampler(u, gl_samplers[1][1][1]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, TT_TEX, TT_TEX, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, px); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    }
    glGenVertexArrays(1, &vao); glBindVertexArray(vao); glGenBuffers(1, &vbo); glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, TT_STRIDE, (void *)0);
    for (GLuint i = 0; i < 2; i++) glVertexAttribPointer(1 + i, 4, GL_UNSIGNED_BYTE, GL_TRUE, TT_STRIDE, (void *)(uintptr_t)(16 + 4 * i));
    for (GLuint i = 0; i < 8; i++) glVertexAttribPointer(3 + i, 3, GL_FLOAT, GL_FALSE, TT_STRIDE, (void *)(uintptr_t)(24 + 12 * i));
    for (GLuint i = 0; i < 11; i++) glEnableVertexAttribArray(i);
    for (int k = 0; k < n; k++) {
        char *src = tev_fs_source_i(&ks[k]); if (!sk_add(prog_hash(src))) { free(src); continue; }      /* (the same program as another's) */
        GLuint p[2] = {tt_program(vs, src), tt_program(vs, tev_fs_source(&ks[k]))}; int diff = 0; programs++;
        for (int r = 0; r < atoi(e) && !diff; r++) {
            gluni u; tt_random(&u); tt_square();
            for (int i = 0; i < 2; i++) {
                uint32_t *to = i ? got : want;
                glClear(GL_COLOR_BUFFER_BIT); tt_uniforms(p[i], i > 0, &u); glDrawArrays(GL_TRIANGLES, 0, 6);
                glReadPixels(0, 0, TT_SIDE, TT_SIDE, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, to);
                if (i) for (int j = 0; j < TT_SIDE * TT_SIDE; j++) if (want[j] != got[j]) { if (!diff++) rt_log("tevcheck", "configuration %d: %08X is %08X at %d,%d", k, want[j], got[j], j % TT_SIDE, j / TT_SIDE); }
            }
        }
        bad += diff > 0;
        for (int i = 0; i < 2; i++) glDeleteProgram(p[i]);
    }
    rt_log("tevcheck", "%d programs of %d configurations: %d draw something else in floats", programs, n, bad);
    fflush(NULL); _Exit(bad != 0);
}
