/* rt_charmdl.c - the player models: each player shows its character (docs/CHARACTERS.md).
 *
 * Player n is the game's player type n (Mario, Luigi, blue Toad, yellow Toad: its physics, lives
 * and power-up); the character it picked (rt_chars.c) is its look. When a type's model is built
 * (dPyMdlMng_c::construct), the character's model is built instead:
 *
 *   Mario, retro Mario   Mario's model          Luigi          Luigi's model
 *   Buckenberry          blue Toad              Ala Gold       yellow Toad
 *                        (both: the Toad addon's model when game/mod/characters/toad/ has it)
 *   Toadsworth           Toad addon model, the Black Toad's texture frames (+7)
 *   Daisy, Rosalina      the Rosalina and Daisy mod's Toad-rig model with its own animations,
 *                        in the blue / yellow Toad's frames
 *   Goomba               the Playable Goombas mod's Toad-rig model, the yellow Toad's frames
 *                        (its brown Goomba, as on its portrait)
 *   Toadette             her model from the 8-player mod, made a Toad-rig model by
 *                        tools/import_char_mods.py (her parts and animations renamed to the
 *                        Toad's names: tools/brres_rename.py), with her own animations
 *
 * A character whose files are missing falls back to the plain Toad of the same frames
 * (Toadsworth: the red Toad).
 *
 * Hooks:
 *   fn_800D6D10  dPyMdlMng_c::construct(type)  - the character's model type
 *   fn_800D32F0  dPlayerMdl_c::loadResources   - its ResFiles pointed at the mod's files
 *   fn_800BCEE0  dKinopioMdl_c::setColorType   - Toadsworth's texture frames
 * The brres files are loaded once (when first needed) into guest memory at the top of MEM2,
 * which the game leaves to IOS (emulated here; inside the renderer's texture range), and set
 * up like the game's (ResFile::Init + Bind). */
#include "rt.h"
RT_STATE_FILE                                   /* (this file's variables are part of a save state: rt_state.c) */

#define MDL_MEM          0x93800000u
#define MDL_MEM_END      0x94000000u
#define MM_SCRATCH       (MDL_MEM_END - 0x100)
#define A_RESFILE_INIT   0x8023A590u   /* nw4r::g3d::ResFile::Init() */
#define A_RESFILE_BIND   0x8023A350u   /* nw4r::g3d::ResFile::Bind(ResFile) */
#define A_HEAD_TEXANM    0x800D3CB0u   /* dPlayerMdl_c::getHeadTexAnm() */
#define A_BODY_TEXANM    0x800BD1E0u   /* dKinopioMdl_c::getBodyTexAnm() */
/* model types (dPyMdlMng_c::ModelType_e) */
enum { MT_MARIO, MT_LUIGI, MT_TOAD_BLUE, MT_TOAD_YELLOW, MT_TOAD_RED, MT_YOSHI };
/* dPyMdlMng_c / dPlayerMdl_c */
#define MNG_MODEL        0x004
#define PM_CHARA_ID      0x151
#define PM_RES_MODEL     0x20C
#define PM_RES_COMMON    0x210         /* P_rcha */
#define PM_RES_ANIM      0x214         /* K_rcha (Toads) */
#define PM_MODEL_IDX     0x770         /* 0 normal, 1 small, 2 propeller, 3 penguin */
#define PM_FACE_JOINT    0x77C

#define gcall rt_gcall

typedef struct { const char *file; int state; uint32_t addr; } brres_t;   /* state 0 untried, 1 ok, -1 none */
enum { F_TOAD, F_RD_MODEL, F_RD_PRCHA, F_RD_KRCHA, F_GOOMBA, F_TT_MODEL, F_TT_KRCHA, F_COUNT };
static brres_t files[F_COUNT] = {
    {"toad/model.brres"}, {"rosalina_daisy/model.brres"}, {"rosalina_daisy/P_rcha.brres"},
    {"rosalina_daisy/K_rcha.brres"}, {"goomba/model.brres"}, {"toadette/model.brres"}, {"toadette/K_rcha.brres"},
};
static uint32_t mem_next = MDL_MEM;

static uint32_t brres(ppc_context *ctx, uint8_t *base, int i) {
    brres_t *f = &files[i];
    if (f->state) return f->state > 0 ? f->addr : 0;
    f->state = -1;
    char path[1200]; snprintf(path, sizeof path, "%s/mod/characters/%s", g_root, f->file);
    FILE *fp = fopen(path, "rb");
    if (!fp) { rt_log("chars", "no %s (the character shows a plain Toad)", path); return 0; }
    fseek(fp, 0, SEEK_END); long n = ftell(fp); fseek(fp, 0, SEEK_SET);
    uint32_t at = (mem_next + 31) & ~31u;
    if (n <= 16 || at + (uint32_t)n > MM_SCRATCH) { fclose(fp); rt_log("chars", "%s: no room", path); return 0; }
    size_t got = rt_fread_guest(G(at), (size_t)n, fp); fclose(fp);
    if (got != (size_t)n || memcmp(G(at), "bres", 4)) { rt_log("chars", "%s: not a brres", path); return 0; }
    mem_next = at + (uint32_t)n;
    /* as the game's resource loader does: ResFile::Init(), then Bind() to itself */
    W32(MM_SCRATCH, at); W32(MM_SCRATCH + 4, at);
    gcall(ctx, base, A_RESFILE_INIT, 1, MM_SCRATCH);
    gcall(ctx, base, A_RESFILE_BIND, 2, MM_SCRATCH, MM_SCRATCH + 4);
    f->addr = at; f->state = 1;
    rt_log("chars", "model file %s: %ld KB at %08X", f->file, n / 1024, at);
    return at;
}

/* the model, common animation and Toad animation files a character uses (0: the game's) */
typedef struct { int mt; int model, common, anim; } look_t;
static look_t look_of(ppc_context *ctx, uint8_t *base, int cm) {
    look_t l = { MT_MARIO, -1, -1, -1 };
    switch (cm) {
    case CM_LUIGI: l.mt = MT_LUIGI; break;
    case CM_BLUE_TOAD: case CM_YELLOW_TOAD: case CM_TOADSWORTH:
        l.mt = cm == CM_YELLOW_TOAD ? MT_TOAD_YELLOW : MT_TOAD_BLUE;
        if (brres(ctx, base, F_TOAD)) l.model = F_TOAD;
        else if (cm == CM_TOADSWORTH) l.mt = MT_TOAD_RED;
        break;
    case CM_DAISY: case CM_ROSALINA:
        l.mt = cm == CM_DAISY ? MT_TOAD_BLUE : MT_TOAD_YELLOW;
        if (brres(ctx, base, F_RD_MODEL) && brres(ctx, base, F_RD_PRCHA) && brres(ctx, base, F_RD_KRCHA)) {
            l.model = F_RD_MODEL; l.common = F_RD_PRCHA; l.anim = F_RD_KRCHA; }
        break;
    case CM_GOOMBA:
        l.mt = MT_TOAD_YELLOW;                     /* (the mod's brown Goomba: its portrait) */
        if (brres(ctx, base, F_GOOMBA)) l.model = F_GOOMBA;
        break;
    case CM_TOADETTE:
        l.mt = MT_TOAD_BLUE;
        if (brres(ctx, base, F_TT_MODEL) && brres(ctx, base, F_TT_KRCHA)) { l.model = F_TT_MODEL; l.anim = F_TT_KRCHA; }
        break;
    default: break;
    }
    return l;
}

/* which character each built model shows (by the model's address) */
#define SHOWS_MAX 32
static struct { uint32_t mdl; int cm; } shows[SHOWS_MAX];
static int pending_cm = -1;                        /* the one being built (until it's recorded) */
static void shows_set(uint32_t mdl, int cm) {
    int free_i = -1;
    for (int i = 0; i < SHOWS_MAX; i++) {
        if (shows[i].mdl == mdl) { shows[i].cm = cm; return; }
        if (free_i < 0 && !shows[i].mdl) free_i = i;
    }
    static int next; if (free_i < 0) { free_i = next; next = (next + 1) % SHOWS_MAX; }
    shows[free_i].mdl = mdl; shows[free_i].cm = cm;
}
static int shows_get(uint32_t mdl) {
    for (int i = 0; i < SHOWS_MAX; i++) if (shows[i].mdl == mdl) return shows[i].cm;
    return pending_cm;
}

/* dPyMdlMng_c::construct(model type): types 0-3 are players 1-4; their model is their character's */
void hle_fn_800D6D10(ppc_context *ctx, uint8_t *base) {
    uint32_t mng = ctx->r[3]; int type = (int)(ctx->r[4] & 0xFF);
    if (type < 0 || type > 3) { orig_fn_800D6D10(ctx, base); return; }
    int cm = chars_model_of_type(type);
    look_t l = look_of(ctx, base, cm);
    pending_cm = cm;
    ctx->r[3] = mng; ctx->r[4] = (uint32_t)l.mt;
    orig_fn_800D6D10(ctx, base);
    pending_cm = -1;
    uint32_t mdl = R32(mng + MNG_MODEL);
    if (!mdl) return;
    shows_set(mdl, cm);
    if (cm == CM_TOADETTE && l.model == F_TT_MODEL) W32(mdl + PM_FACE_JOINT, 15);   /* (her skeleton's face) */
    { static int said[CM_COUNT]; if (cm >= 0 && cm < CM_COUNT && !said[cm]) { said[cm] = 1;
        rt_log("chars", "type %d model: character model %d (game model type %d%s)", type, cm, l.mt, l.model >= 0 ? ", mod files" : ""); } }
}

/* dPlayerMdl_c::loadResources: the character's files */
void hle_fn_800D32F0(ppc_context *ctx, uint8_t *base) {
    uint32_t mdl = ctx->r[3];
    orig_fn_800D32F0(ctx, base);
    int cm = shows_get(mdl);
    if (cm < 0) return;
    look_t l = look_of(ctx, base, cm);
    if (l.model >= 0) W32(mdl + PM_RES_MODEL, files[l.model].addr);
    if (l.common >= 0) W32(mdl + PM_RES_COMMON, files[l.common].addr);
    if (l.anim >= 0) W32(mdl + PM_RES_ANIM, files[l.anim].addr);
}

/* a guest m3d::anmTexPat_c::setFrameForEntry(frame, 0) */
static void texanm_frame(ppc_context *ctx, uint8_t *base, uint32_t anm, float frame) {
    if (!anm) return;
    ppc_context save = *ctx;
    ctx->r[3] = anm; ctx->r[4] = 0; ctx->f[1].d = ctx->ps1[1] = frame; ctx->lr = 0;
    hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi(ctx, base);
    *ctx = save;
}

/* dKinopioMdl_c::setColorType(color): Toadsworth wears the Toad addon's Black Toad frames
   (the game knows blue, yellow and red only) */
void hle_fn_800BCEE0(ppc_context *ctx, uint8_t *base) {
    uint32_t mdl = ctx->r[3]; int color = (int)(ctx->r[4] & 0xFF);
    orig_fn_800BCEE0(ctx, base);
    if (shows_get(mdl) != CM_TOADSWORTH || R32(mdl + PM_RES_MODEL) != files[F_TOAD].addr || files[F_TOAD].state <= 0) return;
    int idx = (int)R32(mdl + PM_MODEL_IDX);
    float frame = idx == 2 || idx == 3 ? 2.0f : 7.0f + (color == 1 ? 1.0f : color == 2 ? 2.0f : 0.0f);
    texanm_frame(ctx, base, gcall(ctx, base, A_HEAD_TEXANM, 1, mdl), frame);
    texanm_frame(ctx, base, gcall(ctx, base, A_BODY_TEXANM, 1, mdl), frame);
}

/* the character select's figure of player type `type` (da2DPlayer_c): its model was built when
   the select opened; when the player picks another character it is built again, as the game
   builds it (da2DPlayer_c::loadPlayer) - now that player's character */
#define A_2D_LOAD_PLAYER 0x808C59A0u   /* da2DPlayer_c::loadPlayer() */
#define TDP_MODEL_MNG    0x128         /* da2DPlayer_c::mModelMng */
void charmdl_rebuild_2d(ppc_context *ctx, uint8_t *base, uint32_t tdp) {
    if (!tdp) return;
    uint32_t mng = R32(tdp + TDP_MODEL_MNG);
    int type = (int)(R32(tdp + 4) & 0xF);                            /* (fBase_c::mParam: its type) */
    if (mng) {
        uint32_t mdl = R32(mng + MNG_MODEL);
        if (mdl && type <= 3 && shows_get(mdl) == chars_model_of_type(type)) return;   /* (already) */
        for (int i = 0; i < SHOWS_MAX; i++) if (mdl && shows[i].mdl == mdl) shows[i].mdl = 0;
        gcall(ctx, base, R32(R32(mng) + 8), 2, mng, 1);                /* (deleting destructor) */
        W32(tdp + TDP_MODEL_MNG, 0);
    }
    gcall(ctx, base, A_2D_LOAD_PLAYER, 1, tdp);
}
