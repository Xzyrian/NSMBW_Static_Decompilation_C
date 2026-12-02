/* rt_chars.c - the character list and the character select (docs/CHARACTERS.md).
 *
 * Characters are data here, separate from the game's four player slots: the roster can grow.
 * Each character has a *model* (how it is drawn: rt_charmdl.c) and a *style* (normal, or a
 * retro movement + sprite look, rt_retro.c).
 *
 * Player N is always the game's player type N (lives, coins and power-up per player - user,
 * 2026-12-01; singleplayer's follow the save file as the game's type 0 does). The character a
 * player picks is how that player looks: its model on the player's type (rt_charmdl.c). So any
 * player can be any character; for now a character one player has is taken for the others
 * (alternate textures for the same character, Smash-style, are for later - CHARACTERS.md).
 *
 * The character select is the game's own (dNumberOfPeopleChange_c with one card per player,
 * dCharacterChangeSelectBase_c / Contents / Arrow) with these natives on its functions:
 *   fn_2_3170  Base::executeState_SelectWait  left/right walks the whole roster
 *   fn_2_2600  Base::calcContentsIcon         the card gets 100 + 2 * character + locked
 *   fn_2_2510  Base::isCharacterLocked
 *   fn_2_26D0  Base::initDecidedCharacter     the player's own type; remembers the character
 *   fn_2_26F0  Base::initOption               the card starts on the player's character
 *   fn_2_2770  Base::readyContents            (+ the card picture in our encoding)
 *   fn_2_E90, fn_2_1290  the arrows           (they see the game's options: 3 / 2 / 1)
 *   fn_2_5AB0  Contents::dispNextConPicture   the card's portrait
 * Each card's place in the roster is ours (card_idx); the game's mOption only ever holds 3 (at
 * the roster's start), 2 or 1 (at its end) - the game's own range, so its arrows and animations
 * work unchanged.
 * Portraits: the stock card has pictures for Luigi and the two Toads; every other character
 * (and any of those with ui/characters/<id>/portrait.png) shows that PNG, swapped into the card's
 * Luigi picture pane (its TexMap points at our texture). */
#include "rt.h"
RT_STATE_FILE                                   /* (this file's variables are part of a save state: rt_state.c) */

/* ---- the roster (user, 2026-11: these, in this order; the first five on the title screen) ---- */
enum { STYLE_NORMAL, STYLE_SMB1, STYLE_SMW, STYLE_SM64 };
typedef struct {
    const char *id, *name;
    int model;           /* CM_* (rt_charmdl.c) */
    int layout_pic;      /* the stock card picture (Contents' picture index), 0: our portrait */
    int style;
} chara_t;
static const chara_t ROSTER[] = {
    {"mario",       "Mario",              CM_MARIO,       0, STYLE_NORMAL},
    {"luigi",       "Luigi",              CM_LUIGI,       2, STYLE_NORMAL},
    {"ala_gold",    "Ala Gold",           CM_YELLOW_TOAD, 6, STYLE_NORMAL},
    {"buckenberry", "Buckenberry",        CM_BLUE_TOAD,   4, STYLE_NORMAL},
    {"toadette",    "Toadette",           CM_TOADETTE,    0, STYLE_NORMAL},
    {"toadsworth",  "Toadsworth",         CM_TOADSWORTH,  0, STYLE_NORMAL},
    {"daisy",       "Daisy",              CM_DAISY,       0, STYLE_NORMAL},
    {"rosalina",    "Rosalina",           CM_ROSALINA,    0, STYLE_NORMAL},
    {"goomba",      "Goomba",             CM_GOOMBA,      0, STYLE_NORMAL},
    {"retro_smb1",  "Retro Mario (SMB1)", CM_MARIO,       0, STYLE_SMB1},
    {"retro_smw",   "Retro Mario (SMW)",  CM_MARIO,       0, STYLE_SMW},     /* (style: to make) */
    {"retro_sm64",  "Retro Mario (SM64)", CM_MARIO,       0, STYLE_SM64},    /* (style: to make) */
};
#define CHAR_COUNT ((int)(sizeof ROSTER / sizeof ROSTER[0]))
#define TITLE_CHARS 5

static int g_player_char[RT_PLAYERS] = {-1, -1, -1, -1};   /* what each player picked (-1: nothing yet) */

/* ---- guest addresses (USA rev 2) ---- */
#define PY_TYPE           0x80354E60u   /* daPyMng_c::mPlayerType[4] (by player) */
#define PY_REST           0x80354E90u   /* daPyMng_c::mRest[4] (by type) */
#define G_GAME_KEY        0x80429F50u   /* dGameKey_c::m_instance (+4: cores[4]) */
#define G_REMOCON_MNG     0x8042A028u   /* dRemoconMng_c::m_instance (+4: connections[4]) */
#define G_PAD_CORES       0x80377C88u   /* mPad::g_core[4] (vtable +0x20: trig(mask)) */
#define G_NOW_SCENE       0x80428732u   /* dScene_c::m_nowScene (u16) */
#define SCENE_WORLD_MAP   3
#define G_SND_SCENE_MGR   0x8042A4A8u
#define A_SET_SETUP_TRACK 0x8019BA20u   /* SndSceneMgr::setGameSetupTrack(track) */
#define A_UPDATE_REMOCON  0x8076FB20u   /* dCharacterChangeSelectBase_c::updateRemocon() */
#define A_LAYOUT_DISP_NUM 0x800B3B60u   /* dGameCom::LayoutDispNumber(const int&, const int&, LytTextBox_c*, bool) */
#define ST_CB_BUTTON_EXIT 0x80990AC0u   /* StateID_ButtonExitAnimeEndWait */
#define ST_CB_HIT_ANIME   0x80990C40u   /* StateID_HitAnimeEndWait */
#define ST_CB_MOVE_ANIME  0x80990C00u   /* StateID_MoveAnimeEndWait */
/* dCharacterChangeSelectBase_c (the game's layout) */
#define CB_CONTENTS     0x074
#define CB_ARROW        0x078
#define CB_STATE        0x228
#define CB_CONNECT      0x280           /* PlyConnectStage_e* (by player): 3 = ENTER */
#define CB_ENTER_COUNT  0x288           /* int* */
#define CB_PLY_DECIDED  0x28C           /* PLAYER_TYPE_e* (by player) */
#define CB_MOVE_KIND    0x2A0           /* 4 right, 5 left, else: the option decided */
#define CB_DECIDED_CHAR 0x2D4           /* PLAYER_TYPE_e mDecidedCharacter */
#define CB_PLAYER_NO    0x2D8
#define CB_OPTION       0x2E0
#define CB_PLAYER_COUNT 0x2E8
#define CONNECT_ENTER   3
/* the game's options: 3 at the left end, 1 at the right end */
enum { OPT_LEFT_END = 3, OPT_MIDDLE = 2, OPT_RIGHT_END = 1 };
/* dCharacterChangeSelectArrow_c */
#define AR_MOVE_DIR     0x258
#define AR_PREV_OPTION  0x260
#define AR_OPTION       0x264
/* dCharacterChangeSelectContents_c */
#define CC_PICTURES     0x254           /* Picture*[8]: shadow 0/1, Luigi 2/3, blue Toad 4/5, yellow Toad 6/7 */
#define CC_TEXTBOXES    0x274           /* LytTextBox_c*[4]: lives 0/1, "x" 2/3 */
#define CC_ICON_NOW     0x290           /* side 0 */
#define CC_ICON_NEXT    0x298           /* side 1 */
#define ICON_BASE       100             /* our encoding: 100 + 2 * character + locked */
#define PIC_LUIGI       2               /* the pane our portraits go into (+ side) */

/* our guest memory: scratch + portrait textures (below the renderer's texture limit) */
#define CHAR_MEM        0x81A00000u
#define CM_SCRATCH      (CHAR_MEM + 0x0000)
#define CM_TEX          (CHAR_MEM + 0x1000)
#define CM_TEX_END      (CHAR_MEM + 0x200000)

#define gcall rt_gcall
#define VFN(obj, off) R32(R32(obj) + (off))
static void change_state(ppc_context *ctx, uint8_t *base, uint32_t mgr, uint32_t state) { gcall(ctx, base, VFN(mgr, 0x18), 2, mgr, state); }
static void vis(uint32_t pane, int on) { if (pane) W8(pane + 0xBB, (R8(pane + 0xBB) & ~1) | (on ? 1 : 0)); }

/* ---- profiles (rt_profiles.c): per controller slot, the player's username and preferred
   character. Part of the save state: an online game has everyone's, the same on every PC. ---- */
static char slot_tag[RT_PLAYERS][5];
static int slot_pref[RT_PLAYERS] = {-1, -1, -1, -1};
const char *chars_id(int c) { return c >= 0 && c < CHAR_COUNT ? ROSTER[c].id : ""; }
int chars_index(const char *id) { if (id) for (int i = 0; i < CHAR_COUNT; i++) if (!strcmp(ROSTER[i].id, id)) return i; return -1; }
void chars_set_slot_profile(int s, const char *name, int pref) {
    if (s < 0 || s >= RT_PLAYERS) return;
    snprintf(slot_tag[s], sizeof slot_tag[s], "%s", name ? name : "");
    slot_pref[s] = pref >= 0 && pref < CHAR_COUNT ? pref : -1;
}
static int slot_of_player(int n) {                 /* the controller channel of the game's player n (-1) */
    uint32_t rm = R32(G_REMOCON_MNG); if (!rm || n < 0 || n >= RT_PLAYERS) return -1;
    uint32_t con = R32(rm + 4 + 4 * n); return con ? (int)R32(con + 4) : -1;   /* (dConnect_c +4: its channel) */
}
const char *chars_tag_of_player(int n) { int s = slot_of_player(n); return s >= 0 && s < RT_PLAYERS ? slot_tag[s] : ""; }
const char *chars_tag_of_slot(int s) { return s >= 0 && s < RT_PLAYERS ? slot_tag[s] : ""; }

/* ======================================================= the roster, for the rest of the runtime */
int chars_count(void) { return CHAR_COUNT; }
const char *chars_name(int c) { return c >= 0 && c < CHAR_COUNT ? ROSTER[c].name : "?"; }
/* the default character of player n: the one with that player's own type's look */
static int default_char(int n) { static const int d[RT_PLAYERS] = {0, 1, 3, 2}; return n >= 0 && n < RT_PLAYERS ? d[n] : 0; }
/* the character of player n (what it picked, else its type's default) */
int chars_of_player(int n) {
    if (n < 0 || n >= RT_PLAYERS) return -1;
    if (g_player_char[n] >= 0) return g_player_char[n];
    int type = (int)R32(PY_TYPE + 4 * n);
    for (int i = 0; i < CHAR_COUNT; i++) if (ROSTER[i].style == STYLE_NORMAL && ROSTER[i].model == type) return i;   /* (CM_MARIO..CM_YELLOW_TOAD = the types) */
    return default_char(n);
}
/* the model of player type t (rt_charmdl.c): player t's character (player n is type n once the
   character select has run: initDecidedCharacter); before anyone chose, the type's own look */
int chars_model_of_type(int t) {
    if (t < 0 || t >= RT_PLAYERS) return t;
    int c = g_player_char[t];
    return c >= 0 && c < CHAR_COUNT ? ROSTER[c].model : t;
}
int chars_style_of_player(int n) { int c = chars_of_player(n); return c >= 0 ? ROSTER[c].style : STYLE_NORMAL; }
int chars_is_smb1(int n) { return chars_style_of_player(n) == STYLE_SMB1; }
/* the title screen's figures: the first characters (rt_charmdl.c draws them) */
int chars_title_char(int n) { return n >= 0 && n < RT_PLAYERS && n < TITLE_CHARS ? n : -1; }

/* the way player slot n last pressed left or right (-1 left, 1 right): a retro character's
   figure in the character select faces that way (rt_retro.c). Polled while the figure is drawn;
   SelectWait records the presses that walk the cards too. */
static int last_dir[RT_PLAYERS];
int chars_select_facing(int n) {
    if (n < 0 || n >= RT_PLAYERS) return 1;
    uint32_t core = R32(G_GAME_KEY) ? R32(R32(G_GAME_KEY) + 4 + 4 * n) : 0;
    uint32_t trig = core ? R32(core + 28) : 0;
    if (trig & 8) last_dir[n] = -1; else if (trig & 4) last_dir[n] = 1;
    return last_dir[n] ? last_dir[n] : 1;
}

/* ======================================================= character select: each card's place */
static struct { uint32_t cb; int idx; } cards[RT_PLAYERS];
static int *card_slot(uint32_t cb) {
    for (int i = 0; i < RT_PLAYERS; i++) if (cards[i].cb == cb) return &cards[i].idx;
    for (int i = 0; i < RT_PLAYERS; i++) if (!cards[i].cb) { cards[i].cb = cb; cards[i].idx = 0; return &cards[i].idx; }
    cards[0].cb = cb; cards[0].idx = 0; return &cards[0].idx;
}
static int card_char(uint32_t cb) { int c = *card_slot(cb); return c < 0 ? 0 : c >= CHAR_COUNT ? CHAR_COUNT - 1 : c; }
static int game_option(int c) { return c <= 0 ? OPT_LEFT_END : c >= CHAR_COUNT - 1 ? OPT_RIGHT_END : OPT_MIDDLE; }
static void card_set(uint32_t cb, int c) { *card_slot(cb) = c; W32(cb + CB_OPTION, (uint32_t)game_option(c)); }
/* a new select (scene): the cards start over (the next select's bases may reuse addresses) */
void chars_select_reset(void) { memset(cards, 0, sizeof cards); }

static int player_entered(uint32_t cb, int ply) { return R32(R32(cb + CB_CONNECT) + 4 * ply) == CONNECT_ENTER; }
/* another player who has decided already has this character */
static int char_locked(uint32_t cb, int c) {
    int me = (int)R32(cb + CB_PLAYER_NO);
    for (int ply = 0; ply < RT_PLAYERS; ply++) {
        if (ply == me || !player_entered(cb, ply)) continue;
        if (g_player_char[ply] == c) return 1;
    }
    return 0;
}
static uint32_t card_icon(uint32_t cb) {
    int c = card_char(cb);
    return (uint32_t)(ICON_BASE + 2 * c + (char_locked(cb, c) ? 1 : 0));
}

/* calcContentsIcon(swapIndex, baseIndex) */
void hle_fn_2_2600(ppc_context *ctx, uint8_t *base) {
    uint32_t cb = ctx->r[3];
    W32(R32(cb + CB_CONTENTS) + (ctx->r[4] ? CC_ICON_NEXT : CC_ICON_NOW), card_icon(cb));
}
/* isCharacterLocked(type): the card's character, whatever the type asked */
void hle_fn_2_2510(ppc_context *ctx, uint8_t *base) {
    uint32_t cb = ctx->r[3];
    ctx->r[3] = (uint32_t)char_locked(cb, card_char(cb));
}
static int kept_choice[RT_PLAYERS] = {-1, -1, -1, -1};
/* player slot n took its character back: its card comes back on that character */
void chars_keep_choice(int n) { if (n >= 0 && n < RT_PLAYERS) kept_choice[n] = chars_of_player(n); }
/* a player who hasn't picked yet this time: its profile's preferred character, if free (-1) */
static int profile_pick(uint32_t cb, int n) {
    if (n < 0 || n >= RT_PLAYERS || g_player_char[n] >= 0) return -1;
    int s = slot_of_player(n), pref = s >= 0 && s < RT_PLAYERS ? slot_pref[s] : -1;
    if (pref < 0 || char_locked(cb, pref)) return -1;
    static int logged[RT_PLAYERS]; if (logged[n] != pref + 1) { logged[n] = pref + 1; rt_log("chars", "player %d (%s): preferred %s", n + 1, slot_tag[s], ROSTER[pref].name); }
    return pref;
}
/* the character a card starts on for player n: kept, else the profile's, else its own, else the
   first free one */
static int start_char(uint32_t cb, int n) {
    int c = -1;
    if (n >= 0 && n < RT_PLAYERS && kept_choice[n] >= 0) { c = kept_choice[n]; kept_choice[n] = -1; }
    if (c < 0) c = profile_pick(cb, n);
    if (c < 0) c = n >= 0 && n < RT_PLAYERS && g_player_char[n] >= 0 ? g_player_char[n] : default_char(n);
    for (int k = 0; k < CHAR_COUNT && char_locked(cb, c); k++) c = (c + 1) % CHAR_COUNT;
    return c;
}
/* readyContents: the card shows the player's starting character */
void hle_fn_2_2770(ppc_context *ctx, uint8_t *base) {
    uint32_t cb = ctx->r[3];
    int n = (int)R32(cb + CB_PLAYER_NO);
    orig_fn_2_2770(ctx, base);
    card_set(cb, start_char(cb, n));
    W32(R32(cb + CB_CONTENTS) + CC_ICON_NOW, card_icon(cb));
}
/* initOption: the cursor starts on the player's character */
void hle_fn_2_26F0(ppc_context *ctx, uint8_t *base) {
    uint32_t cb = ctx->r[3];
    card_set(cb, start_char(cb, (int)R32(cb + CB_PLAYER_NO)));
}
/* initDecidedCharacter: the player keeps its own type; the character is remembered */
void hle_fn_2_26D0(ppc_context *ctx, uint8_t *base) {
    uint32_t cb = ctx->r[3];
    int c = card_char(cb), me = (int)R32(cb + CB_PLAYER_NO);
    W32(cb + CB_DECIDED_CHAR, (uint32_t)(me >= 0 && me < RT_PLAYERS ? me : 0));
    if (me >= 0 && me < RT_PLAYERS) {
        g_player_char[me] = c;
        charmdl_rebuild_2d(ctx, base, R32(cb + 0x80 + 4 * (uint32_t)me));   /* the figure that jumps in (player n is type n) */
    }
    rt_log("chars", "player %d: %s", me + 1, ROSTER[c].name);
}

/* testing: RT_SELECT_SCRIPT="R:6 :20 L:6 ..." buttons from the first frame the character select
   waits for a choice (R/L right/left, A = 2, 1 = 1; n frames each) */
static void select_script_step(void) {
    extern uint32_t g_retro_test_buttons;
    static int init, left; static char buf[1024], *save, *tok; static const char *spec;
    if (!init) { init = 1; spec = getenv("RT_SELECT_SCRIPT"); if (spec) { snprintf(buf, sizeof buf, "%s", spec); tok = strtok_r(buf, " ", &save); left = -1; } }
    if (!spec) return;
    while (tok && left == 0) { tok = strtok_r(NULL, " ", &save); left = -1; }
    if (!tok) { g_retro_test_buttons = 0; return; }
    if (left < 0) { const char *c = strchr(tok, ':'); left = c ? atoi(c + 1) : 1; }
    uint32_t b = 0;
    for (const char *k = tok; *k && *k != ':'; k++) b |= *k == 'R' ? 0x0004 : *k == 'L' ? 0x0008 : *k == 'A' ? 0x0100 : *k == '1' ? 0x0200 : 0;
    if (b && left > 0) rt_log("chars", "test: buttons %X", b);
    g_retro_test_buttons = b; left--;
}
static uint64_t select_seen_frame;
void chars_test_frame(void) { extern uint64_t g_frames_presented; if (select_seen_frame && g_frames_presented != select_seen_frame) { select_seen_frame = g_frames_presented; select_script_step(); } }

/* executeState_SelectWait: left / right walk the roster */
void hle_fn_2_3170(ppc_context *ctx, uint8_t *base) {
    uint32_t cb = ctx->r[3];
    { extern uint64_t g_frames_presented; if (!select_seen_frame) { select_seen_frame = g_frames_presented + 1; rt_log("chars", "select waits (frame %llu)", (unsigned long long)g_frames_presented); } }
    if (gcall(ctx, base, A_UPDATE_REMOCON, 1, cb)) {
        W32(cb + CB_PLAYER_NO, (uint32_t)-1);
        change_state(ctx, base, cb + CB_STATE, ST_CB_BUTTON_EXIT);
        return;
    }
    int c = card_char(cb), me = (int)R32(cb + CB_PLAYER_NO);
    W32(R32(cb + CB_CONTENTS) + CC_ICON_NOW, card_icon(cb));
    if (me < 0 || me >= RT_PLAYERS) return;
    uint32_t core = R32(R32(G_GAME_KEY) + 4 + 4 * (uint32_t)me);
    uint32_t rc = R32(G_PAD_CORES + 4 * R32(core + 4));
    if (gcall(ctx, base, VFN(rc, 0x20), 2, rc, 0x900)) {                 /* confirm (2 / A) */
        if (char_locked(cb, c)) return;
        uint32_t ec = R32(cb + CB_ENTER_COUNT);
        int n = (int)R32(ec) + 1, count = (int)R32(cb + CB_PLAYER_COUNT);
        W32(ec, (uint32_t)n);
        if (n >= count) {
            W32(ec, (uint32_t)count);
            if (R16(G_NOW_SCENE) != SCENE_WORLD_MAP) gcall(ctx, base, A_SET_SETUP_TRACK, 2, R32(G_SND_SCENE_MGR), 3);
        }
        W32(cb + CB_MOVE_KIND, R32(cb + CB_OPTION));
        change_state(ctx, base, cb + CB_STATE, ST_CB_HIT_ANIME);
        return;
    }
    uint32_t trig = R32(core + 28);
    if (trig & 12) last_dir[me] = trig & 8 ? -1 : 1;
    if (trig & 8) {                                                      /* left: the previous character */
        if (c <= 0) return;
        W32(R32(cb + CB_ARROW) + AR_MOVE_DIR, 1);
        W32(cb + CB_MOVE_KIND, 5); c--;
    } else if (trig & 4) {                                               /* right: the next one */
        if (c >= CHAR_COUNT - 1) return;
        W32(R32(cb + CB_ARROW) + AR_MOVE_DIR, 2);
        W32(cb + CB_MOVE_KIND, 4); c++;
    } else return;
    card_set(cb, c);
    change_state(ctx, base, cb + CB_STATE, ST_CB_MOVE_ANIME);
}

/* the arrows: the game's code hides one at an end of its range (3, 1) and flashes one on a change
   of option; inside the roster the option stays 2, so a change is shown as one */
static uint32_t arrow_prev_char[RT_PLAYERS * 2], arrow_obj[RT_PLAYERS * 2];
static void arrow_call(ppc_context *ctx, uint8_t *base, void (*fn)(ppc_context *, uint8_t *)) {
    uint32_t ar = ctx->r[3];
    int now = (int)R32(ar + AR_OPTION), prev = (int)R32(ar + AR_PREV_OPTION);
    /* which card: the one whose arrow this is */
    int c = -1;
    for (int i = 0; i < RT_PLAYERS; i++) if (cards[i].cb && R32(cards[i].cb + CB_ARROW) == ar) c = cards[i].idx;
    int k; for (k = 0; k < RT_PLAYERS * 2 && arrow_obj[k] != ar && arrow_obj[k]; k++) ;
    if (k == RT_PLAYERS * 2) k = 0;
    if (arrow_obj[k] != ar) { arrow_obj[k] = ar; arrow_prev_char[k] = (uint32_t)c; }
    int changed = c >= 0 && (uint32_t)c != arrow_prev_char[k];
    if (prev == now && changed) W32(ar + AR_PREV_OPTION, (uint32_t)(now == OPT_MIDDLE ? 99 : prev));
    fn(ctx, base);
    if (R32(ar + AR_PREV_OPTION) == 99) W32(ar + AR_PREV_OPTION, (uint32_t)now);
    arrow_prev_char[k] = (uint32_t)c;
}
void hle_fn_2_E90(ppc_context *ctx, uint8_t *base) { arrow_call(ctx, base, orig_fn_2_E90); }
void hle_fn_2_1290(ppc_context *ctx, uint8_t *base) { arrow_call(ctx, base, orig_fn_2_1290); }

/* ======================================================= portraits */
typedef struct { int state; uint32_t tex; int w, h; } portrait_t;     /* state 0 untried, 1 ok, -1 none */
static portrait_t portraits[CHARS_MAX];
static uint32_t tex_next = CM_TEX;
static portrait_t *portrait(int c) {
    portrait_t *p = &portraits[c];
    if (p->state) return p->state > 0 ? p : NULL;
    p->state = -1;
    char path[1200]; snprintf(path, sizeof path, "%s/ui/characters/%s/portrait.png", g_root, ROSTER[c].id);
    int w, h; uint32_t *px = ui_load_png(path, &w, &h);
    if (!px) return NULL;
    int tw = (w + 3) & ~3, th = (h + 3) & ~3;
    uint32_t bytes = (uint32_t)tw * th * 4;
    if (w > 1024 || h > 1024 || tex_next + bytes > CM_TEX_END) { free(px); rt_log("chars", "%s: too big", path); return NULL; }
    uint8_t *dst = G(tex_next);                     /* GX RGBA8 (4x4 tiles: AR pairs, then GB pairs) */
    for (int ty = 0; ty < th; ty += 4) for (int tx = 0; tx < tw; tx += 4) {
        for (int i = 0; i < 16; i++) {
            int x = tx + (i & 3), y = ty + (i >> 2);
            uint32_t c32 = (x < w && y < h) ? px[y * w + x] : 0;
            dst[i * 2] = (uint8_t)(c32 >> 24); dst[i * 2 + 1] = (uint8_t)(c32 >> 16);
            dst[32 + i * 2] = (uint8_t)(c32 >> 8); dst[32 + i * 2 + 1] = (uint8_t)c32;
        }
        dst += 64;
    }
    free(px);
    p->tex = tex_next; p->w = w; p->h = h; p->state = 1;   /* (GX pads the tiles itself) */
    tex_next = (tex_next + bytes + 31) & ~31u;
    rt_log("chars", "portrait %s: %dx%d", ROSTER[c].id, w, h);
    return p;
}

/* nw4r::lyt::TexMap of a Picture pane's material: { image, palette, u16 w, h, f32 minLOD, maxLOD,
   u16 bias, palEntries, u32 bits (format in the top 4 bits) } - first in the material's GX memory */
#define PANE_MATERIAL 0x28
#define MAT_GXMEM     0x40          /* (seen: the TexMaps follow the material, at +0x6C) */
static uint32_t pane_texmap(uint32_t pane) {
    uint32_t mat = pane ? R32(pane + PANE_MATERIAL) : 0;
    uint32_t gx = mat ? R32(mat + MAT_GXMEM) : 0;
    return gx >= 0x80000000u && gx < 0x94000000u ? gx : 0;
}
/* the pane's own texture is kept to put back; refreshed whenever the TexMap doesn't point at one
   of ours (a new layout may reuse a pane address) */
typedef struct { uint32_t pane, image, wh, bits; } saved_tex_t;
static saved_tex_t saved[32];
static int ours(uint32_t image) { return image >= CM_TEX && image < CM_TEX_END; }
static void pane_texture(uint32_t pane, portrait_t *p) {
    uint32_t tm = pane_texmap(pane);
    if (!tm) return;
    saved_tex_t *s = NULL;
    for (int i = 0; i < 32 && !s; i++) if (saved[i].pane == pane) s = &saved[i];
    for (int i = 0; i < 32 && !s; i++) if (!saved[i].pane) { s = &saved[i]; s->pane = pane; }
    if (!s) { s = &saved[0]; s->pane = pane; }
    if (!ours(R32(tm))) { s->image = R32(tm); s->wh = R32(tm + 8); s->bits = R32(tm + 0x18); }
    if (p) {
        W32(tm, p->tex); W16(tm + 8, (uint16_t)p->w); W16(tm + 10, (uint16_t)p->h);
        W32(tm + 0x18, (s->bits & 0x0FFFFFFFu) | (6u << 28));            /* RGBA8 */
    } else if (ours(R32(tm))) {
        W32(tm, s->image); W32(tm + 8, s->wh); W32(tm + 0x18, s->bits);
    }
}

/* dCharacterChangeSelectContents_c::dispNextConPicture(icon, side): the card's two faces slide
   past each other when the character changes; side 0 is the card's character, side 1 the one
   coming in. Each shows its character's picture. */
void hle_fn_2_5AB0(ppc_context *ctx, uint8_t *base) {
    uint32_t cc = ctx->r[3], icon = ctx->r[4], side = ctx->r[5];
    if (icon < ICON_BASE || icon >= ICON_BASE + 2u * CHAR_COUNT || side > 1) { orig_fn_2_5AB0(ctx, base); return; }
    int c = (int)(icon - ICON_BASE) / 2, locked = (icon - ICON_BASE) & 1;
    for (uint32_t i = side; i < 8; i += 2) vis(R32(cc + CC_PICTURES + 4 * i), 0);
    for (uint32_t i = side; i < 4; i += 2) vis(R32(cc + CC_TEXTBOXES + 4 * i), 0);
    /* lives: the player's own (its type) */
    int me = (int)R32(cc + 0x284);                                       /* (Contents mPlayerNo) */
    W32(CM_SCRATCH, R32(PY_REST + 4 * (uint32_t)(me >= 0 && me < RT_PLAYERS ? me : 0))); W32(CM_SCRATCH + 4, 2);
    gcall(ctx, base, A_LAYOUT_DISP_NUM, 4, CM_SCRATCH, CM_SCRATCH + 4, R32(cc + CC_TEXTBOXES + 4 * side), 0);
    /* picture: the layout's own for Luigi and the Toads (unless a portrait.png replaces it), else
       our portrait in the Luigi pane */
    uint32_t pane = R32(cc + CC_PICTURES + 4 * (PIC_LUIGI + side));
    portrait_t *p = portrait(c);
    int lp = ROSTER[c].layout_pic;
    if (p) { pane_texture(pane, p); vis(pane, 1); }
    else if (lp > 0) { pane_texture(pane, NULL); vis(R32(cc + CC_PICTURES + 4 * (lp + side)), 1); }
    else { static int said[CHARS_MAX]; if (!said[c]) { said[c] = 1; rt_log("chars", "%s: no ui/characters/%s/portrait.png", ROSTER[c].name, ROSTER[c].id); } }
    if (locked) vis(R32(cc + CC_PICTURES + 4 * side), 1);
    vis(R32(cc + CC_TEXTBOXES + 4 * side), 1);
    vis(R32(cc + CC_TEXTBOXES + 4 * (2 + side)), 1);
}
