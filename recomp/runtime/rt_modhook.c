/* rt_modhook.c - mods' hooks on the game's functions (mod_api.h hook, rt_mods.c).
 *
 * Every game function is a C function in the exe, and calls between them are plain calls. Each one
 * starts with a 5-byte instruction that does nothing (ppc_context.h PPC_HOOKABLE). A hook puts a jump
 * there, to a few bytes of code of its own that hand the call to dispatch(); the original is the
 * same function entered after those 5 bytes. So functions nobody hooks cost next to nothing, and
 * every call is caught, through a vtable or not.
 *
 * Not caught: a native file's own static helper called directly instead of through its hle_ name.
 *
 * Hooks are only written while the mods load, before the game's first instruction. */
#include "rt.h"
#include "rt_mods.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#endif

#define HOOKED_MAX  2048                /* functions with hooks */
#define CHAIN_MAX   16                  /* hooks on one function */
#define STUB_BYTES  32
#define ENTRY_BYTES 5                   /* PPC_HOOKABLE's */
#define ARGS_MAX    8

typedef struct {
    uint32_t addr; uint8_t *fn;
    int n, kept;                        /* (kept: as of modhook_mark) */
    struct { mod_hook_fn fn; void *user; } chain[CHAIN_MAX];
} hooked;
static hooked *hooks[HOOKED_MAX]; static int nhooks;
struct mod_call { ppc_context *ctx; uint8_t *base; const hooked *h; int at; };
static int loading;
static const char *(*id_of)(const mod_self *);

static void run_chain(mod_call *c) {
    if (c->at >= c->h->n) { ((ppc_func)(void *)(c->h->fn + ENTRY_BYTES))(c->ctx, c->base); return; }
    mod_call mine = *c; mine.at++;      /* (its own: a hook may run the original twice, or not at all) */
    c->h->chain[c->at].fn(c->h->chain[c->at].user, &mine);
}
/* how many hooks the game is inside of, on all its threads, and the function of the newest. Part of a state: going back jumps
   past the end of dispatch() */
static int depth RT_STATE; static uint32_t inside RT_STATE;
int modhook_depth(uint32_t *fn) { *fn = inside; return depth; }
/* a mod's own code runs, other than in a hook (rt_mods.c on_frame): no whole state in it either, should it get that far */
void modhook_inside(int in) { depth += in ? 1 : -1; if (in) inside = 0; }
static void dispatch(ppc_context *ctx, uint8_t *base, const hooked *h) {
    mod_call c = {ctx, base, h, 0}; uint32_t was = inside;
    depth++; inside = h->addr;
    run_chain(&c);
    depth--; inside = was;
}

/* ---- what a mod calls ---- */
static uint32_t find(const char *name) {
    for (uint32_t i = 0; i < ppc_func_count; i++) if (!strcmp(ppc_func_names[i].name, name)) return ppc_func_names[i].addr;
    return 0;
}
static int hook(mod_self *self, uint32_t addr, mod_hook_fn fn, void *user) {
    const char *id = id_of(self);
    if (!loading) { rt_log("mods", "%s: hooks can only be added in nsmbw_mod_init", id); return 0; }
    hooked *h = NULL;
    for (int i = 0; i < nhooks; i++) if (hooks[i]->addr == addr) h = hooks[i];
    if (!h) {
        uint8_t *f = NULL; int same = 0;
        for (uint32_t i = 0; i < ppc_func_count; i++) if (ppc_func_table[i].addr == addr) f = (uint8_t *)(void *)ppc_func_table[i].fn;
        if (!f || !fn) { rt_log("mods", "%s: no game function at %08X to hook", id, addr); return 0; }
        for (uint32_t i = 0; i < ppc_func_count; i++) same += (uint8_t *)(void *)ppc_func_table[i].fn == f;
        if (same > 1) { rt_log("mods", "%s: %08X can't be hooked: the build merged it with another function", id, addr); return 0; }
        if (f[0] != 0x0F || f[1] != 0x1F || f[2] != 0x44 || f[3] != 0x00) { rt_log("mods", "%s: %08X can't be hooked: no room at its start in this build", id, addr); return 0; }
        if (nhooks >= HOOKED_MAX || !(h = calloc(1, sizeof *h))) { rt_log("mods", "%s: too many hooked functions", id); return 0; }
        h->addr = addr; h->fn = f; hooks[nhooks++] = h;
    }
    if (h->n >= CHAIN_MAX) { rt_log("mods", "%s: too many hooks on %08X", id, addr); return 0; }
    h->chain[h->n].fn = fn; h->chain[h->n++].user = user;
    return 1;
}
static uint32_t arg(mod_call *c, int i) { return i >= 0 && i < ARGS_MAX ? c->ctx->r[3 + i] : 0; }
static void set_arg(mod_call *c, int i, uint32_t v) { if (i >= 0 && i < ARGS_MAX) c->ctx->r[3 + i] = v; }
static float arg_f(mod_call *c, int i) { return i >= 0 && i < ARGS_MAX ? (float)c->ctx->f[1 + i].d : 0; }
static void set_arg_f(mod_call *c, int i, float v) { if (i >= 0 && i < ARGS_MAX) c->ctx->f[1 + i].d = c->ctx->ps1[1 + i] = v; }
static uint32_t result(mod_call *c) { return c->ctx->r[3]; }
static void set_result(mod_call *c, uint32_t v) { c->ctx->r[3] = v; }
static float result_f(mod_call *c) { return (float)c->ctx->f[1].d; }
static void set_result_f(mod_call *c, float v) { set_arg_f(c, 0, v); }
static uint32_t call_f(mod_call *c, uint32_t fn, int n, const uint32_t *a, int nf, const float *fa, float *fr) {
    ppc_context *ctx = c->ctx;
    /* everything a function may change, but for the memory: the hooked call goes on as if nothing had happened */
    struct { uint32_t r[13], cr, lr, ctr; ppc_fpr f[14]; double ps1[14]; } saved;
    memcpy(saved.r, ctx->r, sizeof saved.r); memcpy(saved.f, ctx->f, sizeof saved.f); memcpy(saved.ps1, ctx->ps1, sizeof saved.ps1);
    saved.cr = ctx->cr; saved.lr = ctx->lr; saved.ctr = ctx->ctr;
    for (int i = 0; i < n && i < ARGS_MAX; i++) ctx->r[3 + i] = a[i];
    for (int i = 0; i < nf && i < ARGS_MAX; i++) ctx->f[1 + i].d = ctx->ps1[1 + i] = fa[i];
    if (nf) ctx->cr |= 1u << 25; else ctx->cr &= ~(1u << 25);              /* (cr6: float arguments, which printf-like functions look at) */
    ctx->lr = 0;
    ppc_call_indirect(ctx, c->base, fn);
    uint32_t r = ctx->r[3]; if (fr) *fr = (float)ctx->f[1].d;
    memcpy(ctx->r, saved.r, sizeof saved.r); memcpy(ctx->f, saved.f, sizeof saved.f); memcpy(ctx->ps1, saved.ps1, sizeof saved.ps1);
    ctx->cr = saved.cr; ctx->lr = saved.lr; ctx->ctr = saved.ctr;
    return r;
}
static uint32_t call(mod_call *c, uint32_t fn, int n, const uint32_t *a) { return call_f(c, fn, n, a, 0, NULL, NULL); }
void modhook_host(mod_host *h, const char *(*ids)(const mod_self *)) {
    id_of = ids; loading = 1;
    h->find = find; h->hook = hook; h->original = run_chain; h->arg = arg; h->set_arg = set_arg; h->arg_f = arg_f; h->set_arg_f = set_arg_f;
    h->result = result; h->set_result = set_result; h->result_f = result_f; h->set_result_f = set_result_f; h->call = call; h->call_f = call_f;
}
void modhook_mark(void) { for (int i = 0; i < nhooks; i++) hooks[i]->kept = hooks[i]->n; }
int modhook_count(void) { int n = 0; for (int i = 0; i < nhooks; i++) n += hooks[i]->n; return n; }
void modhook_undo(void) { for (int i = 0; i < nhooks; i++) hooks[i]->n = hooks[i]->kept; }   /* (kept 0: a function first hooked since) */

/* ---- writing them ---- */
/* memory for the stubs, near enough for a 5-byte jump (2 GB) */
static uint8_t *near_memory(uint8_t *to, size_t bytes) {
    for (uintptr_t d = 1u << 20; d < 0x60000000u; d += 1u << 20) for (int side = 0; side < 2; side++) {
        uintptr_t at = (((uintptr_t)to & ~(uintptr_t)0xFFFFF) + (side ? d : -d));
#ifdef _WIN32
        uint8_t *p = VirtualAlloc((void *)at, bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        if (p) return p;
#else
        uint8_t *p = mmap((void *)at, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (p == (uint8_t *)at) return p;
        if (p != MAP_FAILED) munmap(p, bytes);
#endif
    }
    return NULL;
}
static int make_code(uint8_t *p, size_t n) {
#ifdef _WIN32
    DWORD old; return VirtualProtect(p, n, PAGE_EXECUTE_READ, &old) && FlushInstructionCache(GetCurrentProcess(), p, n);
#else
    return !mprotect(p, n, PROT_READ | PROT_EXEC);
#endif
}
static int write_jump(uint8_t *fn, const uint8_t *to) {
    int64_t d = to - (fn + ENTRY_BYTES); int32_t d32 = (int32_t)d; if (d != d32) return 0;
    uint8_t jmp[ENTRY_BYTES] = {0xE9}; memcpy(jmp + 1, &d32, 4);
#ifdef _WIN32
    DWORD old; if (!VirtualProtect(fn, sizeof jmp, PAGE_EXECUTE_READWRITE, &old)) return 0;
    memcpy(fn, jmp, sizeof jmp);
    VirtualProtect(fn, sizeof jmp, old, &old); FlushInstructionCache(GetCurrentProcess(), fn, sizeof jmp);
#else
    uintptr_t page = (uintptr_t)sysconf(_SC_PAGESIZE), lo = (uintptr_t)fn & ~(page - 1), hi = ((uintptr_t)fn + sizeof jmp + page - 1) & ~(page - 1);
    if (mprotect((void *)lo, hi - lo, PROT_READ | PROT_WRITE | PROT_EXEC)) return 0;
    memcpy(fn, jmp, sizeof jmp);
    mprotect((void *)lo, hi - lo, PROT_READ | PROT_EXEC);
#endif
    return 1;
}
void modhook_done(void) {
    loading = 0;
    int used = 0; for (int i = 0; i < nhooks; i++) used += hooks[i]->n > 0;
    if (!used) return;
    size_t bytes = ((size_t)nhooks * STUB_BYTES + 0xFFFF) & ~(size_t)0xFFFF;
    uint8_t *stubs = near_memory(hooks[0]->fn, bytes); if (!stubs) rt_fatal("no memory near the game's code for the mods' hooks");
    for (int i = 0; i < nhooks; i++) {
        uint8_t *p = stubs + (size_t)i * STUB_BYTES; uint64_t v = (uintptr_t)hooks[i], d = (uintptr_t)dispatch;
#ifdef _WIN32
        *p++ = 0x49; *p++ = 0xB8;       /* mov r8, the hooked function: dispatch's third argument (the first two are there) */
#else
        *p++ = 0x48; *p++ = 0xBA;       /* mov rdx, ... */
#endif
        memcpy(p, &v, 8); p += 8;
        *p++ = 0x48; *p++ = 0xB8; memcpy(p, &d, 8); p += 8;   /* mov rax, dispatch */
        *p++ = 0xFF; *p++ = 0xE0;       /* jmp rax */
    }
    if (!make_code(stubs, bytes)) rt_fatal("the mods' hooks can't be made (memory protection)");
    for (int i = 0; i < nhooks; i++)
        if (hooks[i]->n && !write_jump(hooks[i]->fn, stubs + (size_t)i * STUB_BYTES)) rt_fatal("the hook on %08X can't be written", hooks[i]->addr);
    rt_log("mods", "%d of the game's functions hooked", used);
}
