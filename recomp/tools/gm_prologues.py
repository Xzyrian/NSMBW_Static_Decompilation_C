#!/usr/bin/env python3
"""Generate runtime/gm_prologue.c: the stack prologue of each PowerPC function named in a GM_FN
(runtime/gm_*.c) in the given address ranges (frame size, saved LR, saved GPRs / FPRs / paired singles), read from the
recompiled code in out/. A decompiled function replays it with GM_FN(address) (gm.h), so the
stack ends up as the PowerPC code leaves it (the game copies stale stack words around)."""
import re, glob, sys
RANGES = [(0x80228000, 0x802DC000),
          # (stage 7 s7-hbm-2: the HOME Menu library - gm_hbm_2.c)
          (0x80180020, 0x80194950),
          # (stage 7 s7-hbm-1: the HOME Menu library - gm_hbm_1.c)
          (0x80171400, 0x80180020),
          # (stage 7 s7-msl: .init and MSL - gm_msl.c)
          (0x80004000, 0x80006780), (0x802DC69C, 0x802E890C),
          # (stage 7 s7-nand-ipc: CX / NAND / SC and IPC / IOS / ISFS - gm_sdk_nand.c, gm_sdk_ios.c ...)
          (0x801D6F20, 0x801DFB20), (0x802242A0, 0x80228000),
          # (stage 7 s7-gx-mtx: MTX / VEC / QUAT and GX - gm_sdk_gx_mtx.c)
          (0x801C04D0, 0x801CA680),
          # (stage 6 dol-boot: m3d::anmChr_c's unit, dWmActor_c (rest), dReset / dDvdErr_c / dRomFontMgr_c, dHbm::Manage_c - gm_d_boot.c)
          (0x800F1920, 0x800F2AF0), (0x80106DD0, 0x8010AF40),   # (nw4r / EGG: every GM_FN of gm_nw4r_g3d.c - the single ranges below predate this)
          (0x809A2000, 0x80ACE000),   # (the enemy module d_enemiesNP, linked: instance 1's gm_en_*.c)
          (0x80064000, 0x80066100), (0x8006C400, 0x8006D000), (0x80070B00, 0x80070D00), (0x80077400, 0x80077800), (0x80081800, 0x80081B00),
          (0x80083B00, 0x80084000), (0x80094E80, 0x800A2900), (0x800A7D00, 0x800A8300), (0x80167F00, 0x8016A600),
          (0x8015F700, 0x80163200), (0x80160F00, 0x80161800), (0x80164500, 0x80168060), (0x8016E4B0, 0x8016F200), (0x80170980, 0x80170C50), (0x8016A460, 0x8016AA70), (0x8016AB90, 0x8016AD30), (0x8016DAA0, 0x8016DE00), (0x8008C200, 0x8008CF80), (0x80163170, 0x80164500), (0x8016E230, 0x8016E4B0), (0x8015F100, 0x8015F740), (0x8015FE40, 0x8015FE50), (0x80160AD0, 0x80160F10), (0x80161060, 0x80161530), (0x80161740, 0x80161920), (0x8016DE00, 0x8016E230), (0x8016AA70, 0x8016AB90), (0x8008E300, 0x8008EB20), (0x800D9100, 0x800D9720), (0x80068040, 0x80069020), (0x8001B3A0, 0x8001CBB0), (0x80015D60, 0x8001B3A0), (0x8010CE00, 0x8010F860), (0x80170C50, 0x80170F40), (0x80014330, 0x80015D00), (0x8010C380, 0x8010CE00), (0x800E45F0, 0x800E4FB0), (0x800E19B0, 0x800E1F80), (0x800CFBF0, 0x800D0270), (0x800C9270, 0x800C9680), (0x800F2700, 0x800F2A60), (0x80101AA0, 0x80101BC0), (0x800067A0, 0x80007610), (0x800DE940, 0x800DF840), (0x800C8950, 0x800C9270), (0x800C9680, 0x800C9A10), (0x800C9A60, 0x800C9F10), (0x800CDA70, 0x800CDE70), (0x800CE700, 0x800CE800), (0x8010C020, 0x8010C380), (0x800E8130, 0x800E8300), (0x8008F110, 0x8008F2B0), (0x80228E60, 0x80229240), (0x802BB030, 0x802BB540), (0x80237BD0, 0x80237C40), (0x8025F0C0, 0x8025F1C0), (0x8024A150, 0x8024A3A0), (0x802492E0, 0x80249360), (0x8024D0B0, 0x8024D140), (0x80260860, 0x802608D0), (0x8024D220, 0x8024D2C0), (0x8024C8D0, 0x8024C960), (0x8024D3C0, 0x8024D420), (0x8024B6B0, 0x8024B720), (0x8022BE10, 0x8022BE60), (0x802540B0, 0x80254110), (0x802542C0, 0x80254340), (0x8027B5F0, 0x8027B6B0), (0x802BE470, 0x802BE4A0), (0x802413E0, 0x80241490), (0x802ABD60, 0x802ABF50), (0x802CC9F0, 0x802CCAB0), (0x8024D2C0, 0x8024D380), (0x802BA5C0, 0x802BA630), (0x802B4960, 0x802B49E0), (0x802D2F20, 0x802D3260), (0x802C0B60, 0x802C0C20), (0x8022B380, 0x8022B3C0), (0x8026C210, 0x8026C270), (0x80277870, 0x802778D0), (0x802BE6B0, 0x802BE740), (0x802C0240, 0x802C02C0), (0x802D32F0, 0x802D3370), (0x802D3700, 0x802D37A0), (0x8022BF80, 0x8022C040), (0x802BA710, 0x802BA800), (0x80257900, 0x802579F0), (0x802D35C0, 0x802D36F0), (0x8022BE60, 0x8022BF80), (0x802D3040, 0x802D308C), (0x8022C980, 0x8022C9C0), (0x802308D0, 0x8023094C), (0x802D3270, 0x802D329C), (0x802C02C0, 0x802C0444), (0x80254A70, 0x80254BD8), (0x8024B990, 0x8024BADC), (0x8024CC10, 0x8024CDB4), (0x8023EE90, 0x8023EFF8), (0x80255750, 0x802558E4), (0x802D1B90, 0x802D1CDC), (0x802CA290, 0x802CA3D4), (0x802CA140, 0x802CA290), (0x802C6E50, 0x802C6E7C), (0x802BD370, 0x802BD3E4), (0x802C7A90, 0x802C7B0C), (0x802957D0, 0x80295854), (0x8023D3C0, 0x8023D454), (0x80258BD0, 0x80258C2C), (0x802E7FBC, 0x802E8090), (0x802E84C4, 0x802E8610), (0x8024D420, 0x8024D4D0), (0x80254110, 0x802542C0), (0x802D19F0, 0x802D1AA0), (0x802585C0, 0x80258680), (0x802D17C0, 0x802D1820), (0x8023C950, 0x8023C9B0), (0x80262840, 0x802628A0), (0x80258C80, 0x80258CE0), (0x802574E0, 0x80257570), (0x8022B310, 0x8022B380), (0x80249BF0, 0x80249C60),
          # (instance 2: the game's daPlBase_c and dAcPy_c, E2)
          (0x800460D0, 0x8005B3A0), (0x80126510, 0x8014A6F0),
          # (instance 2: dBg_c / dBg_ctr_c / dBgParameter_c - camera and scroll)
          (0x80076800, 0x80084000),
          # (stage 6 dol-enemy-boss-effects: the effects, dEnJrClownBase_c - gm_d_enemy_boss_effects.c)
          (0x8008F920, 0x80094E80), (0x800A2870, 0x800A70B0),
          # (stage 6 dol-layout-1: the DOL's 2D, gm_d_layout_1.c)
          (0x80006780, 0x80015D60),
          # (instance 2: the stage-objects module d_basesNP, linked: gm_bs_*.c)
          (0x8076D8C0, 0x80933800),
          # (stage 6 profile: d_profileNP's game code, linked - gm_profile.c)
          (0x807686D0, 0x8076A598),
          # (instance 2: the boss module d_en_bossNP, linked: gm_eb_boss.c)
          (0x80B1CA50, 0x80B74000),
          # (instance 2: the player family and the world map in the DOL: gm_pf_family.c, gm_wmc_worldmap.c)
          (0x8014A6F0, 0x8015F4F0), (0x800D1500, 0x800D8400), (0x800CAA10, 0x800CCA40), (0x800F32F0, 0x80106DF0),
          # (stage 7 s7-dvd-mem: DVD, MEM, DSP, ES - gm_sdk_dvd_mem.c)
          (0x801CA680, 0x801D6850),
          # (stage 7 s7-wpad: WPAD / KPAD / WUD above the port's boundary - gm_sdk_wpad.c)
          (0x801DFB20, 0x801F6A00),
          # (track A: the OS library's functions that stay, gm_os.c)
          (0x801A9000, 0x801BB000),
          # (stage 7 s7-audio-video: AI / ARC / AX / AXFX and SI / DB / VI - gm_sdk_av.c)
          (0x8019F0B0, 0x801A9000), (0x801BB000, 0x801C04D0),
          # (stage 6: daPyMng_c, the game's player manager - gm_py_mng.c)
          (0x8005E9A0, 0x80061420),
          # (stage 6: dMj2dGame_c / dMj2dHeader_c, the save data - gm_mj2d.c)
          (0x800CDED0, 0x800CE700),
          # (stage 6: dInfo_c, the session info - gm_info.c)
          (0x800BB090, 0x800BBC90),
          # (stage 6: dSaveMng_c, the save manager - gm_save_mng.c; its four aligned frames are built by hand)
          (0x800E0180, 0x800E19B0),
          # (stage 6: dNandThread_c, the save file's thread - gm_nand.c; its constructor's aligned frame is built by hand)
          (0x800CEC10, 0x800CFBF0), (0x8005B3A0, 0x8005D7E0), (0x800B14E0, 0x800B2C30),
          # (stage 6: dWmConnect_c's construction - gm_wm_connect.c)
          (0x800F2A60, 0x800F32F0),
          # (stage 6 dol-player-parts: the player's parts not covered above - gm_d_player_parts.c)
          (0x8005D7E0, 0x8005E9A0), (0x800CA060, 0x800CAA10), (0x800CCA40, 0x800CD1A0), (0x800D0910, 0x800D1500), (0x800D8400, 0x800D90C0),
          # (stage 6 dol-course-flow: gm_d_course_flow.c)
          (0x800B2C30, 0x800B58C0), (0x800BAAC0, 0x800BBD10), (0x800CFBF0, 0x800D0610), (0x800DD770, 0x800DE940), (0x800E19B0, 0x800E45F0), (0x8010AF40, 0x8010C020),
          # (stage 6 dol-bg-collision: gm_d_bg_collision.c)
          (0x80043430, 0x80044940), (0x8006CF40, 0x80076BB0), (0x80084690, 0x8008DED0), (0x800D90C0, 0x800D9760),
          # (stage 6 dol-yoshi: gm_d_yoshi.c)
          (0x80040920, 0x80041860), (0x8011A410, 0x8011B500), (0x801232B0, 0x80124C00),
          # (stage 6: dol-actor-core - the actor core, gm_actor_core.c)
          (0x800613B0, 0x8006CF40), (0x8008DED0, 0x8008F920),
          # (stage 6 dol-enemy-core: dEn_c / dEnBoss_c / dEnemyCarry_c / dEnCombo_c / dEnemyMng_c - gm_d_enemy_core.c)
          (0x80094E80, 0x8009ACA0), (0x8009E670, 0x800A2870), (0x800A70B0, 0x800A8710),
          # (stage 6: dol-en-base-1, the enemy base classes 1/3 - gm_en_base_1.c)
          (0x8001CBB0, 0x800281C0),
          # (stage 6: dol-en-base-2, the enemy base classes 2/3 - gm_en_base_2.c)
          (0x800281C0, 0x80035320),
          # (stage 6: dol-en-base-3, the enemy and object base classes 3/3 - gm_en_base_3.c)
          (0x80035320, 0x80040920), (0x80041860, 0x80043430), (0x80044940, 0x800460D0),
          # (stage 6: dol-lib, EAD's libraries - gm_ead_lib.c)
          (0x8015F130, 0x80171400),
          # (stage 6: dol-sound, the game's sound - gm_snd.c)
          (0x80194950, 0x8019F0B0),
          # (stage 6 dol-sys: the systems - gm_d_sys.c)
          (0x800B03E0, 0x800B14E0), (0x800B58C0, 0x800B8440), (0x800C8950, 0x800CA060), (0x800CD1A0, 0x800CEC10),
          (0x800D0610, 0x800D0910), (0x800D9760, 0x800DD770), (0x800DE940, 0x800E19B0), (0x800E45F0, 0x800E8300),
          # (stage 6 lib-egg: EGG's tail past the library range above - gm_egg_core.c)
          (0x802DC000, 0x802DC6A0),
          # (stage 6 dol-actors-ice: the ice and stage actors - gm_d_actors_ice.c)
          (0x800B8440, 0x800B9050), (0x8010F860, 0x8011A410), (0x8011B500, 0x801232B0), (0x80124C00, 0x80126510),
          # (stage 6 dol-koopalings: gm_d_koopalings.c)
          (0x800A8710, 0x800B03E0), (0x800B9050, 0x800BAAC0), (0x800E8300, 0x800EA540),
          # (stage 6 dol-level-mech: the lifts' models, dLineMng_c, the water, the map's music sync - gm_d_level_mech.c)
          (0x800BBD10, 0x800C8950), (0x800EA540, 0x800F1920)]
fn_re = re.compile(r'/\* (\S+) @ ([0-9A-F]+) size 0x[0-9a-f]+ \*/\nvoid [^\n]*\{\n(.*?)\n}\n', re.S)
stwu = re.compile(r'\{ uint32_t ea_ = ctx->r\[1\] \+ -(\d+); st32\(base, ea_, ctx->r\[1\]\); ctx->r\[1\] = ea_; \}')
st32r1 = re.compile(r'st32\(base, \(uint32_t\)\(ctx->r\[1\] \+ (-?\d+)\), ctx->r\[(\d+)\]\);')
st64 = re.compile(r'\{ uint32_t ea_ = \(uint32_t\)\(ctx->r\[1\] \+ (-?\d+)\); st64\(base, ea_, ctx->f\[(\d+)\]\.u\); \}')
psqst = re.compile(r'\{ uint32_t ea_ = \(uint32_t\)\(ctx->r\[1\] \+ (-?\d+)\); psq_st\(ctx, base, (\d+), ea_, 0, 0\); \}')
r11 = re.compile(r'ctx->r\[11\] = \(uint32_t\)\(ctx->r\[1\] \+ (-?\d+)\);')
saveg = re.compile(r'__save_gpr(?:_entry)?_([0-9A-F]{8})\(ctx, base\);')   # (_savegpr_14 is the symbol itself, the others its entries)
assign = re.compile(r'ctx->r\[(\d+)\] = ')
# only the functions the decompiled code names in GM_FN / FN (the addresses in those lines)
USED = {0x8015F800, 0x8015F9F0}   # (gm_s_state.c: dtor_plain gets its address as a parameter)
for src in glob.glob('runtime/gm_*.c'):
    for line in open(src):
        if 'FNADDR' in line:          # (a line passing a function's address on to its GM_FN)
            for a in re.findall(r'0x(8[0-9A-Fa-f]{7})', line): USED.add(int(a, 16))
        elif 'FN(' in line and '#define' not in line:
            for a in re.findall(r'0x(8[0-9A-Fa-f]{7})', line[line.index('FN('):]): USED.add(int(a, 16))
out = []
FN = r'''
uint32_t gm_psq_last_;
static const gm_prologue_t gm_no_prologue_;       /* (a lookup that found nothing: cached as this) */
static const gm_prologue_t *gm_prologue_find_(uint32_t addr) {
    int lo = 0, hi = gm_prologue_count - 1;
    while (lo <= hi) { int m = (lo + hi) / 2; if (gm_prologues[m].addr == addr) return &gm_prologues[m]; if (gm_prologues[m].addr < addr) lo = m + 1; else hi = m - 1; }
    static int bad; if (bad++ < 8) rt_log("gm", "GM_FN: no prologue for %08X", addr);
    return &gm_no_prologue_;
}
/* An entry as it is replayed. Nearly all are the LR and one run of GPRs rN - r31 in ascending words: those are stored
   directly, whatever else there is (FPRs, paired singles) goes through the general loop. This runs at the start of
   every decompiled function - a tenth of the game thread's work - so it is decoded once and holds no switch. */
typedef struct { uint32_t size; int16_t lr, gpr; uint8_t r0, nr, n, ready, pairs; const int16_t *e; } gm_replay_t;   /* lr: its offset, -1 none; gpr: r0's; pairs: e is stfd + psq_st of the same register, over and over */
#define GM_NPROLOGUES ((int)(sizeof gm_prologues / sizeof *gm_prologues))
static gm_replay_t gm_replays_[GM_NPROLOGUES + 1] RT_LOCAL;   /* (as gm_prologues; the last: no prologue) */
static const gm_replay_t *gm_replay_of_(const gm_prologue_t *p) {
    gm_replay_t *d = &gm_replays_[p == &gm_no_prologue_ ? GM_NPROLOGUES : p - gm_prologues];
    if (d->ready) return d;
    int off[32], run = 1, lo = 32, k = 0;
    for (int r = 0; r < 32; r++) off[r] = -1;
    d->size = p->size; d->lr = -1; d->nr = d->n = d->pairs = 0; d->e = NULL;
    for (int i = 0; i < p->n; i++) { uint32_t c = (uint16_t)p->e[2 * i + 1]; if ((c & 0xF00) == 0x100) { int r = c & 0xFF; if (off[r] >= 0) run = 0; off[r] = p->e[2 * i]; if (r < lo) lo = r; k++; } }
    for (int r = lo; r < lo + k; r++) if (r > 31 || off[r] != off[lo] + 4 * (r - lo)) { run = 0; break; }
    if (run && k) { d->r0 = (uint8_t)lo; d->nr = (uint8_t)k; d->gpr = (int16_t)off[lo]; }
    int16_t rest[128]; int n = 0;
    for (int i = 0; i < p->n; i++) {
        uint32_t c = (uint16_t)p->e[2 * i + 1];
        if (c == 0x400 && d->lr < 0) { d->lr = p->e[2 * i]; continue; }
        if ((c & 0xF00) == 0x100 && d->nr) continue;
        if (n < 64) { rest[2 * n] = p->e[2 * i]; rest[2 * n + 1] = p->e[2 * i + 1]; n++; }
    }
    if (n) { int16_t *e = malloc(sizeof *e * 2 * (size_t)n); memcpy(e, rest, sizeof *e * 2 * (size_t)n); d->e = e; d->n = (uint8_t)n;
        d->pairs = !(n & 1); for (int i = 0; i < n; i += 2) if ((e[2 * i + 1] & 0xF00) != 0x200 || e[2 * i + 3] != e[2 * i + 1] + 0x100) d->pairs = 0; }
    d->ready = 1;
    return d;
}
static __attribute__((noinline)) void gm_replay_rest_(ppc_context *ctx, uint8_t *base, const gm_replay_t *d, uint32_t n) {
    uint32_t psq = 0;
    if (d->pairs && (ctx->gqr[0] & 7) < 4) {                  /* (nearly always; psq_st through GQR0: two floats) */
        for (const int16_t *e = d->e, *end = e + 2 * d->n; e < end; e += 4) {
            uint32_t r = (uint32_t)e[1] & 0xFF, a = n + (uint32_t)(int32_t)e[2];
            st64(base, n + (uint32_t)(int32_t)e[0], ctx->f[r].u); stfs(base, a, ctx->f[r].d); stfs(base, a + 4, ctx->ps1[r]); psq |= 1u << r;
        }
        gm_psq_last_ = psq; return;
    }
    for (int i = 0; i < d->n; i++) {
        uint32_t a = n + (uint32_t)(int32_t)d->e[2 * i], c = (uint16_t)d->e[2 * i + 1], r = c & 0xFF;
        switch (c & 0xF00) {
        case 0x400: st32(base, a, ctx->lr); break;
        case 0x100: st32(base, a, ctx->r[r]); break;
        case 0x200: st64(base, a, ctx->f[r].u); break;
        case 0x300: psq_st(ctx, base, (int)r, a, 0, 0); psq |= 1u << r; break;
        }
    }
    gm_psq_last_ = psq;
}
static inline void gm_put32_(uint8_t *p, uint32_t v) { v = __builtin_bswap32(v); memcpy(p, &v, 4); }
static inline void gm_put4_(uint8_t *p, const uint32_t *r) {
    typedef uint8_t v16 __attribute__((vector_size(16))); v16 v; memcpy(&v, r, 16);
    v = __builtin_shufflevector(v, v, 3, 2, 1, 0, 7, 6, 5, 4, 11, 10, 9, 8, 15, 14, 13, 12); memcpy(p, &v, 16);
}
static inline uint32_t gm_prologue_replay_(ppc_context *ctx, uint8_t *base, const gm_replay_t *d) {
    gm_psq_last_ = 0;
    uint32_t size = d->size;
    if (!size) return 0;
    uint32_t sp = ctx->r[1], n = sp - size;
    uint8_t *f = base + PPC_PHYS(n);                        /* (a stack is in RAM) */
    if (d->lr >= 0) gm_put32_(f + d->lr, ctx->lr);
    const uint32_t *r = ctx->r + d->r0; uint8_t *g = f + d->gpr;
    uint32_t k = d->nr;                                     /* (4 or more: four at a time, the last four over again - a loop's end is a guess lost) */
    if (k >= 4) { for (uint32_t i = 4; i < k; i += 4) gm_put4_(g + 4 * i - 16, r + i - 4); gm_put4_(g + 4 * k - 16, r + k - 4); }
    else if (k) { gm_put32_(g, r[0]); gm_put32_(g + 4 * (k >> 1), r[k >> 1]); gm_put32_(g + 4 * (k - 1), r[k - 1]); }
    if (d->n) gm_replay_rest_(ctx, base, d, n);
    gm_put32_(f, sp);
    ctx->r[1] = n;
    return size;
}
uint32_t gm_prologue_(ppc_context *ctx, uint8_t *base, uint32_t addr) {
    return gm_prologue_replay_(ctx, base, gm_replay_of_(gm_prologue_find_(addr)));
}
/* (GM_FN's: the entry looked up once per call site - the binary search was 9 % of a profile) */
uint32_t gm_prologue_c_(ppc_context *ctx, uint8_t *base, uint32_t addr, const void **cache) {
    const gm_replay_t *d = *cache;
    if (__builtin_expect(!d, 0)) *cache = d = gm_replay_of_(gm_prologue_find_(addr));
    return gm_prologue_replay_(ctx, base, d);
}
'''
for f in sorted(glob.glob('out/recomp_*.c')):
    for m in fn_re.finditer(open(f).read()):
        name, addr = m.group(1), int(m.group(2), 16)
        if not any(lo <= addr < hi for lo, hi in RANGES) or addr not in USED: continue
        size, ents, lr_reg, dirty, k11 = 0, [], None, set(), None
        for line in m.group(3).split('\n'):
            l = line.strip()
            if l.startswith('PPC_ENTER'): continue
            if l.startswith('if') or l.startswith('L_') or 'goto' in l or 'return' in l: break
            if not size:
                s = stwu.search(l)
                if s: size = int(s.group(1)); continue
                if l == 'ctx->r[0] = ctx->lr;': lr_reg = 0; continue
                break                                       # (code before the frame: leave it)
            if l == 'ctx->r[0] = ctx->lr;': lr_reg = 0; continue
            s = st32r1.search(l)
            if s:
                k, r = int(s.group(1)), int(s.group(2))
                if r == 0 and lr_reg == 0: ents.append((k, 'L', 0))
                elif r >= 13 and r not in dirty: ents.append((k, 'G', r))
                continue
            s = st64.search(l)
            if s:                                           # (only f14-f31 are saved: a store of f0-f13 is the function's own -
                if int(s.group(2)) >= 14: ents.append((int(s.group(1)), 'F', int(s.group(2))))   #  an fctiw spill past the first call)
                continue
            s = psqst.search(l)
            if s:
                if int(s.group(2)) >= 14: ents.append((int(s.group(1)), 'P', int(s.group(2))))
                continue
            s = r11.search(l)
            if s: k11 = int(s.group(1)); continue
            s = saveg.search(l)
            if s and k11 is not None:
                first = 14 + (int(s.group(1), 16) - 0x802DCD40) // 4
                for r in range(first, 32):
                    if r not in dirty: ents.append((k11 - 4 * (32 - r), 'G', r))
                continue
            if l.startswith('ctx->lr = '): continue
            a = assign.match(l)
            if a:
                dirty.add(int(a.group(1)))
                if int(a.group(1)) == 0: lr_reg = None      # (r0 no longer holds LR: a later store of it is data)
            if 'ppc_call' in l or re.search(r'\w+_[0-9A-F]{8}\(ctx, base\)', l) or 'hle_' in l: break
        out.append((addr, name, size, ents))
out.sort()
code = {'L': 0x400, 'G': 0x100, 'F': 0x200, 'P': 0x300}
w = ['/* gm_prologue.c - generated by tools/gm_prologues.py from the recompiled code: each PowerPC',
     ' * function\'s stack prologue (frame size, saved LR / GPRs / FPRs / paired singles), for GM_FN. */',
     '#include "gm.h"', '#include "gm_prologue.h"', '']
for addr, name, size, ents in out:
    if ents: w.append('static const int16_t e_%08X[] = { %s };' % (addr, ', '.join('%d, 0x%X' % (k, code[t] | r) for k, t, r in ents)))
w.append('const gm_prologue_t gm_prologues[] = {')
for addr, name, size, ents in out:
    w.append('    { 0x%08Xu, %d, %d, %s },   /* %s */' % (addr, size, len(ents), ('e_%08X' % addr) if ents else '0', name))
w.append('};')
w.append('const int gm_prologue_count = %d;' % len(out))
open('runtime/gm_prologue.c', 'w').write('\n'.join(w) + '\n' + FN)
print(len(out), 'functions')
