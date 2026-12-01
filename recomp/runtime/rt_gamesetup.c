/* rt_gamesetup.c - the game setup scene (dScGameSetup_c), native.
 *
 * Flow from the title menu (Singleplayer / Multiplayer):
 *     File Select -> character select -> game
 * Back (1) goes the other way: character select -> File Select -> title.
 * Singleplayer character select: Start Game (alone, centred) shows only once the character is
 * chosen; 1 then takes the character back (the card returns on it), and 1 again goes back.
 *
 * File Select is the game's file select screen (dFileSelect_c). (A "Game Select" screen in
 * front of it - the same screen with one "NSMBW" card - was removed 2026-12-01: there is only
 * the one game.) The "Select Players" screen (dSelectPlayer_c) is gone: the character
 * select (dNumberOfPeopleChange_c) opens with 1 player (Singleplayer) or 8 (Multiplayer).
 * Every change of screen goes through black: the screen fades out with everything in place,
 * the next screen is set up while it is black, and it fades in already in place.
 *
 * This is also the first part of the 8-player module (MPL-2.0, THIRD_PARTY_NOTICES.md) moved to native
 * C: all of dScGameSetup_c, and the parts of the character select the menus need. The
 * recompiled originals stay available as orig_<name>() (see NATIVE_PORT.md).
 *
 * Guest functions are called with gcall(); state machines are driven through the state
 * manager's vtable (sStateMgr: +0x18 changeState, +0x28 getStateID). */
#include "rt.h"
#include <math.h>
RT_STATE_FILE                                   /* (this file's variables are part of a save state: rt_state.c) */
extern uint64_t g_frames_presented;
int menu_singleplayer(void);                    /* rt_menu.c: 1 Singleplayer, 0 Multiplayer */
void menu_controls_open(void);                  /* rt_menu.c: the Controls screen (overlay) */
int menu_controls_is_open(void);

/* ---- guest addresses (USA rev 2) ---- */
#define G_NOW_SCENE       0x80428732u   /* dScene_c::m_nowScene */
#define SCENE_WORLD_MAP   3
#define SCENE_GAME_SETUP  10
#define G_FADER           0x8042A440u   /* dFader_c::mFader (vtable +0x10 getStatus) */
enum { FADER_OPAQUE = 0, FADER_HIDDEN = 1 };
#define A_SET_FADER       0x800B0DB0u   /* dFader_c::setFader(type) */
#define A_FADE_IN         0x800B0A20u   /* dFader_c::startFadeIn(frames) */
#define A_FADE_OUT        0x800B0A90u   /* dFader_c::startFadeOut(frames) */
#define A_START_TITLE     0x801017D0u   /* dScRestartCrsin_c::startTitle(u8, bool) */
#define A_INIT_LOAD_GAME  0x800E1840u   /* dSaveMng_c::initLoadGame(s8) */
#define A_LOAD_QUICK_SAVE 0x800E1940u   /* dSaveMng_c::loadQuickSaveData(u8) */
#define A_GET_SAVE_GAME   0x800E0380u   /* dSaveMng_c::getSaveGame(s8) */
#define G_SAVE_MNG        0x8042A040u   /* dSaveMng_c::m_instance */
#define SM_LAST_FILE      38            /* (s8) last save file played */
#define A_CHECK_BONUS_NOCAP 0x80060EF0u /* daPyMng_c::checkBonusNoCap() */
#define G_INFO            0x80429F7Cu   /* dInfo_c::m_instance */
#define G_GAME_FLAG       0x80429F80u   /* dInfo_c::mGameFlag */
enum { GF_MULTI_MODE = 0x10, GF_FREE_FOR_ALL = 0x20, GF_COIN_BATTLE = 0x40 };
#define G_SND_AUDIO_MGR   0x8042A488u   /* SndAudioMgr::sInstance */
#define A_START_SYSTEM_SE 0x80195380u   /* SndAudioMgr::startSystemSe(id, count) */
enum { SE_SYS_DECIDE = 121, SE_SYS_BACK = 122 };
#define G_SND_SCENE_MGR   0x8042A4A8u   /* SndSceneMgr::sInstance */
#define A_SET_SETUP_TRACK 0x8019BA20u   /* SndSceneMgr::setGameSetupTrack(track) */
#define A_CHK_CANCEL      0x800B53A0u   /* dGameCom::chkCancelButton(player) */
#define A_IS_ANIM_ON      0x800C9610u   /* m2d::EmbedLayout_c::isAnimOn(group; -1 any) */
#define A_CREATE_CHILD    0x80162B00u   /* fBase_c::createChild(profile, parent, param, group) */
#define A_CONSTRUCT_ACTOR 0x8006CBA0u   /* dBaseActor_c::construct(profile, parent, param, pos, angle) */
#define A_DO_SCENE_CHANGE 0x800E1E60u   /* dScene_c::setNextScene(profile, param, force) */
#define A_WMAP_BOOT_PARAM 0x80102A40u   /* dScWMap_c::CreateBootParam() */
#define A_DATEFILE_ANIME_OUT 0x80918460u /* dScGameSetup_c::executeDateFileAnimeOut() */
#define G_REMOCON_MNG     0x8042A028u   /* dRemoconMng_c::m_instance */
#define G_GAME_KEY        0x80429F50u   /* dGameKey_c::m_instance */
#define G_CUR_CORE        0x8042A464u   /* the player whose remote drives the menus */
#define G_SETUP_STATE_ID  0x80371870u   /* dRemoconMng_c::dConnect_c::StateID_Setup */
#define G_DISABLE_OPENING_MOVIE 0x8000678Au   /* fFeat::disable_opening_movie (settings.ini skip_opening_movie) */
/* data the 8-player module moved to its own area (8 players instead of 4) */
#define MOD_PY_TYPE       0x8185E93Cu   /* daPyMng_c::mPlayerType[8] */
#define MOD_PY_MODE       0x8185E95Cu   /* daPyMng_c::mPlayerMode[8] */
#define MOD_PY_CREATE_ITEM 0x8185E97Cu  /* daPyMng_c::mCreateItem[8] */
#define MOD_PY_REST       0x81851D8Cu   /* daPyMng_c::mRest[8] */
#define MOD_DEFAULT_TYPES 0x81849BE4u   /* dMj2dGame_c::scDefaultPlayerTypes[8] */
#define MOD_OVERLAY_RES   0x8185FA14u   /* mDvd overlay resource flag (setOverlayRes) */
#define MOD_GAME_VERSION  0x8185ED00u   /* region/revision: the profile table differs */
#define MFN_SET_EASY_PAIRING_WAIT 0x8181CCACu /* dNumberOfPeopleChange_c::setEasyPairingWait(bool) */
#define MFN_SPLIT_EXTENSION 0x81812EC4u /* dRemoconMng_c::dConnect_c::splitExtension() */

/* dScGameSetup_c */
#define GS_STATE        0x74
#define GS_2DPLAYER     0xC0            /* [4] */
#define GS_NUMPY        0xB8
#define GS_SELPLY       0xD0
#define GS_EASY_PAIRING 0xD4
#define GS_SEQUENCE_BG  0xD8
#define GS_DATEFILE     0xDC            /* [3] */
#define GS_FSEL         0xE8
#define GS_INFO_WINDOW  0xEC
#define GS_CREATE_IDX   0xF8
#define GS_IN_PLAYER_SELECT 0x108
#define ST_GS_FILE_SELECT    0x809A1548u
#define ST_GS_FADE_OUT       0x809A1588u
#define ST_GS_FADE_IN        0x809A15C8u
#define ST_GS_CONNECTION_CHECK 0x809A1648u
#define ST_GS_EASY_PAIRING_WAIT 0x809A1688u
#define ST_GS_LOW_BATTERY_CHECK 0x809A16C8u
#define ST_GS_NEXT_SCENE_WAIT 0x809A1788u
/* dFileSelect_c */
#define FS_STATE        0x20C
#define ST_FS_START_WAIT 0x80991F58u
#define FS_DATEFILE     0x24C           /* [3] */
#define FS_INFO_WINDOW  0x258
#define FS_CHOICE       0x2A4           /* 0-2 file, 3 Free-for-All, 4 Coin Battle */
#define FS_LAST_CHOICE  0x2CC
#define FS_ACTIVE       0x2D9
#define FS_CHOICE_DONE  0x2DB
#define FS_CHOICE_BACK  0x2DC
#define FS_CHOICE_TEMP  0x2DD
/* dDateFile_c (the file cards) */
#define DF_STATE        0xD9C
#define DF_REQUEST      0xDD8           /* 1 on, 2 picked, 5 reset, ... */
#define DF_ACTIVE       0xE49
#define ST_DF_INITIAL_SETUP 0x80991880u
/* dSelectPlayer_c */
#define SP_DECIDED      0x26B
#define SP_BUTTON       0x26C
#define SP_DIRECTION    0x270
#define SP_EASY_PAIRING_FLAG 0x279      /* (on dEasyPairing_c) */
/* dNumberOfPeopleChange_c (the character select) */
#define NP_LAYOUT       0x404
#define NP_STATE        0x59C
#define NP_ROOT         0x5D8
#define NP_ACTIVE       0x67E
#define NP_CANCEL_OK    0x680
#define NP_PLAYER_COUNT 0x6C4
#define NP_ON_BUTTON    0x6C8           /* 0 Start Game, 1 Back */
#define NP_CC_COUNT     0x710
#define NP_CC_BASE      0x714           /* [8] dCharacterChangeSelectBase_c */
#define NP_CC_CONTENTS  0x734
#define NP_CC_ARROW     0x754
#define NP_CC_INDICATOR 0x774
#define NP_2DPLAYER     0x794           /* [8] by player type */
#define ST_NP_NOW_ENTRANT_RECRUIT   0x809945B0u
#define ST_NP_INFO_WINDOW_EXIT_WAIT 0x80994630u
#define ST_NP_EXIT_ANIME_END_CHECK  0x80994770u
/* dCharacterChangeSelectBase_c */
#define CB_STATE        0x228
#define CB_BUSY         0x296
#define CB_DECIDED      0x29A
#define CB_EXIT         0x29B
#define CB_ENTER_COUNT  0x288           /* int*: how many players have chosen */
#define ST_CB_PLAYER_EXIT_WAIT 0x80990D80u
#define A_ANIM_RESET    0x800C93D0u     /* m2d::EmbedLayout_c::resetAnim(group, at the end) */
/* the character select layout's animation groups (createLayout): 2-5 inYesNoButtons (yes, no,
   guide, guide), 6-7 onYesNoButtons (yes, no) */
enum { NPA_IN_FIRST = 2, NPA_ON_LAST = 7 };
#define ST_CB_SELECT_START_WAIT    0x80990A80u
#define ST_CB_BUTTON_EXIT_ANIME    0x80990AC0u   /* (what 2 starts in SelectStartWait: the card comes back) */
#define NP_IND_PANES    0x21C           /* (on each indicator) two panes the buttons hide: +0x21C, +0x220 */
#define TDP_FLAG        0x266           /* (on each 2D player) set while the buttons show */
#define NP_BUTTONS_FLAG 0x688

/* ---- guest calls (rt_gcall in rt.h) ---- */
uint32_t rt_gcall_(const char *file, int line, ppc_context *ctx, uint8_t *base, uint32_t fn, int n, ...) {
    uint32_t saved[13], lr = ctx->lr, ctr = ctx->ctr;
    if (fn < 0x80000000u) { static int bad; if (bad++ < 8) rt_log("gcall", "%s:%d: no function to call (%08X)", file, line, fn); return 0; }
    memcpy(saved, ctx->r, sizeof saved);
    va_list ap; va_start(ap, n);
    for (int i = 0; i < n && i < 8; i++) ctx->r[3 + i] = va_arg(ap, uint32_t);
    va_end(ap);
    ctx->lr = 0;
    ppc_call_indirect(ctx, base, fn);
    uint32_t ret = ctx->r[3];
    memcpy(ctx->r, saved, sizeof saved); ctx->lr = lr; ctx->ctr = ctr;
    return ret;
}
#define gcall rt_gcall
#define VFN(obj, off) R32(R32(obj) + (off))
static void change_state(ppc_context *ctx, uint8_t *base, uint32_t mgr, uint32_t state) { gcall(ctx, base, VFN(mgr, 0x18), 2, mgr, state); }
static uint32_t state_id(ppc_context *ctx, uint8_t *base, uint32_t mgr) { return gcall(ctx, base, VFN(mgr, 0x28), 1, mgr); }
/* a state object is [vtable][name][number]...; the name is "Class::StateID_Name" */
static int state_is(ppc_context *ctx, uint8_t *base, uint32_t mgr, const char *name) {
    uint32_t st = state_id(ctx, base, mgr), np = st ? R32(st + 4) : 0;
    if (np < 0x80000000u || np >= 0x81800000u) return 0;
    char s[96]; int i;
    for (i = 0; i < 95 && R8(np + i); i++) s[i] = (char)R8(np + i);
    s[i] = 0;
    const char *u = strstr(s, "StateID_");
    return u && !strcmp(u + 8, name);
}
static int fader_seen = FADER_HIDDEN;     /* last status read (input is held while the screen isn't fully shown) */
static int fader_status(ppc_context *ctx, uint8_t *base) { uint32_t f = R32(G_FADER); return fader_seen = f ? (int)gcall(ctx, base, VFN(f, 0x10), 1, f) : FADER_HIDDEN; }
static void fade_out(ppc_context *ctx, uint8_t *base) { gcall(ctx, base, A_SET_FADER, 1, 0); gcall(ctx, base, A_FADE_OUT, 1, 30); }
/* fading to black: 1 once black. The fader only starts a fade-out from fully shown, so one
   asked for during a fade-in doesn't happen: ask again once the fade-in is over. (Before,
   pressing a button during a fade-in left the screen waiting for black forever, input off.) */
static int screen_black(ppc_context *ctx, uint8_t *base) {
    int st = fader_status(ctx, base);
    if (st == FADER_OPAQUE) return 1;
    if (st == FADER_HIDDEN) fade_out(ctx, base);
    return 0;
}
static void fade_in(ppc_context *ctx, uint8_t *base) { gcall(ctx, base, A_SET_FADER, 1, 0); gcall(ctx, base, A_FADE_IN, 1, 30); }
static void play_se(ppc_context *ctx, uint8_t *base, uint32_t id) { gcall(ctx, base, A_START_SYSTEM_SE, 3, R32(G_SND_AUDIO_MGR), id, 1); }
/* dInfo_c::setPlyConnectStage: the first four players' entries are where the game had them */
static uint32_t connect_stage_addr(uint32_t player) { uint32_t info = R32(G_INFO); return player < 4 ? info + 900 + 4 * player : info + 2892 + 4 * player; }

/* ---- what the setup scene is showing ---- */
enum { PH_FILE, PH_CHAR };
static const char *ph_name[] = {"File Select", "character select"};
static int phase = PH_FILE;              /* the screen in use */
static int pending = -1;                 /* the screen to set up once the screen is black */
static int fs_fade_in_wait;              /* file select set up behind black: fade in when it's ready */
static int char_fade_in_wait;            /* character select set up behind black: fade in when it's in place */
static uint64_t wait_start;
static int np_exit_wait;                 /* character select: leaving, fading out first */
static int np_back_wait;                 /* character select: 1 pressed, fading out first */
static uint32_t np_buttons;              /* singleplayer: the select whose Start Game button shows (0: none) */
static struct { uint8_t ind[8][2], tdp[8], flag; } np_snap;   /* what showing the button changed */
static uint32_t cb_rejoin;               /* singleplayer: the card whose character was taken back */
static uint32_t gs_scene;                /* the dScGameSetup_c, while the scene runs */

static int in_setup(void) { return R16(G_NOW_SCENE) == SCENE_GAME_SETUP; }
static int is_multi(void) { return !menu_singleplayer(); }
static void set_phase(int p) {
    if (p != phase) rt_log("setup", "%s", ph_name[p]);
    phase = p;
}
static void reset_if_left(void) {
    if (!in_setup() && (gs_scene || phase != PH_FILE || pending >= 0)) {
        gs_scene = 0; phase = PH_FILE; pending = -1; fs_fade_in_wait = char_fade_in_wait = np_exit_wait = np_back_wait = 0;
        np_buttons = 0; cb_rejoin = 0;
    }
}

/* ======================================================= dScGameSetup_c (8-player version, native) */

/* Phase_CreateLayoutManagers: the screens. Profile numbers differ between game revisions. */
void hle_mod_fn_2_1AA4E0(ppc_context *ctx, uint8_t *base) {
    uint32_t self = ctx->r[3];
    gs_scene = self; phase = PH_FILE; pending = -1;                       /* a new setup scene starts at File Select */
    fs_fade_in_wait = char_fade_in_wait = np_exit_wait = np_back_wait = 0;
    rt_log("setup", "scene %08X: File Select (%s)", self, is_multi() ? "multiplayer" : "singleplayer");
    int ver = (int)R32(MOD_GAME_VERSION), lt6 = ver < 6, lt8 = ver < 8, off = lt6 ? 0 : lt8 ? 2 : 4;
    uint32_t np = gcall(ctx, base, A_CREATE_CHILD, 4, lt8 ? 694u : 696u, self, 0, 0);
    W32(self + GS_NUMPY, np);
    for (uint32_t cc = 0; cc < R32(np + NP_CC_COUNT); cc++) {
        W32(np + NP_CC_BASE + 4 * cc, gcall(ctx, base, A_CREATE_CHILD, 4, 735u + off, self, cc, 0));
        W32(np + NP_CC_CONTENTS + 4 * cc, gcall(ctx, base, A_CREATE_CHILD, 4, 736u + off, self, cc, 0));
        W32(np + NP_CC_ARROW + 4 * cc, gcall(ctx, base, A_CREATE_CHILD, 4, 737u + off, self, cc, 0));
        W32(np + NP_CC_INDICATOR + 4 * cc, gcall(ctx, base, A_CREATE_CHILD, 4, 738u + off, self, cc, 0));
    }
    W32(self + GS_SELPLY, gcall(ctx, base, A_CREATE_CHILD, 4, lt8 ? 700u : 702u, self, 0, 0));
    W32(self + GS_EASY_PAIRING, gcall(ctx, base, A_CREATE_CHILD, 4, lt8 ? 697u : 699u, self, 0, 0));
    W32(self + GS_SEQUENCE_BG, gcall(ctx, base, A_CREATE_CHILD, 4, 721u + off, self, 0, 0));
    uint32_t fs = gcall(ctx, base, A_CREATE_CHILD, 4, 725u + off, self, R32(self + 4), 0);
    W32(self + GS_FSEL, fs);
    for (uint32_t i = 0; i < 3; i++) {
        uint32_t df = gcall(ctx, base, A_CREATE_CHILD, 4, 724u + off, self, i, 0);
        W32(self + GS_DATEFILE + 4 * i, df); W32(fs + FS_DATEFILE + 4 * i, df);
    }
    uint32_t iw = gcall(ctx, base, A_CREATE_CHILD, 4, 718u + off, self, 0, 0);
    W32(self + GS_INFO_WINDOW, iw); W32(fs + FS_INFO_WINDOW, iw);
    ctx->r[3] = 1;
}

/* Phase_Create2DPlayer: one character model per call, all eight */
void hle_mod_fn_2_1AA710(ppc_context *ctx, uint8_t *base) {
    uint32_t self = ctx->r[3], idx = R32(self + GS_CREATE_IDX);
    uint32_t pl = gcall(ctx, base, A_CONSTRUCT_ACTOR, 5, (int)R32(MOD_GAME_VERSION) < 8 ? 698u : 700u, self, idx, 0, 0);
    if (!pl) { ctx->r[3] = 0; return; }
    if (idx < 4) W32(self + GS_2DPLAYER + 4 * idx, pl);
    W32(R32(self + GS_NUMPY) + NP_2DPLAYER + 4 * idx, pl);
    if (++idx < 8) { W32(self + GS_CREATE_IDX, idx); ctx->r[3] = 0; return; }
    W32(self + GS_CREATE_IDX, 0); ctx->r[3] = 1;
}

/* the character select comes up behind black: as the module's "Select Players" answer did,
   minus that screen (1 player in Singleplayer, 8 in Multiplayer) */
static void char_select_open(ppc_context *ctx, uint8_t *base, uint32_t self) {
    uint32_t np = R32(self + GS_NUMPY);
    for (uint32_t i = 0; i < 8; i++) W32(connect_stage_addr(i), 0);       /* PlyConnectStage OFF */
    W8(np + NP_ACTIVE, 1);
    W32(np + NP_PLAYER_COUNT, is_multi() ? 8 : 1);
    change_state(ctx, base, self + GS_STATE, ST_GS_CONNECTION_CHECK);
    char_fade_in_wait = 1; wait_start = g_frames_presented;
}
/* the file select comes up behind black (back from the character select) */
static void file_select_open(ppc_context *ctx, uint8_t *base, uint32_t self) {
    uint32_t fs = R32(self + GS_FSEL);
    W8(self + GS_IN_PLAYER_SELECT, 0);
    change_state(ctx, base, self + GS_STATE, ST_GS_FILE_SELECT);          /* (switches it on again) */
    /* the cards start over (what their "reset" request does - asked for by the fade-out's end,
       but they only act on it while shown, which they no longer are) */
    for (int i = 0; i < 3; i++) {
        uint32_t df = R32(fs + FS_DATEFILE + 4 * i);
        change_state(ctx, base, df + DF_STATE, ST_DF_INITIAL_SETUP);
        W8(df + DF_ACTIVE, 0); W32(df + DF_REQUEST, 0);
    }
    change_state(ctx, base, fs + FS_STATE, ST_FS_START_WAIT);             /* (what its GameStartWait does after a fade; clears the choice) */
    int last = (int8_t)R8(R32(G_SAVE_MNG) + SM_LAST_FILE);               /* the cursor starts on the last file played */
    int cur = (last >= 0 && last < 3) ? last : 0;
    W32(fs + FS_CHOICE, (uint32_t)cur); W32(fs + FS_LAST_CHOICE, (uint32_t)cur);
    fs_fade_in_wait = 1; wait_start = g_frames_presented;
}

/* executeState_FileSelect */
void hle_mod_fn_2_1AAFE0(ppc_context *ctx, uint8_t *base) {
    uint32_t self = ctx->r[3], fs = R32(self + GS_FSEL);
    gs_scene = self;
    fader_status(ctx, base);
    gcall(ctx, base, A_DATEFILE_ANIME_OUT, 1, self);
    if (fs_fade_in_wait) {                                                /* set up behind black: show it once it's ready */
        if (state_is(ctx, base, fs + FS_STATE, "SelectWait") || g_frames_presented - wait_start > 120) {
            rt_log("setup", "%s ready after %llu frames (frame %llu)", ph_name[phase], (unsigned long long)(g_frames_presented - wait_start), (unsigned long long)g_frames_presented);
            fade_in(ctx, base); fs_fade_in_wait = 0;
        }
    }
    if (!R8(fs + FS_CHOICE_DONE)) return;
    if (R8(fs + FS_CHOICE_BACK)) {                                        /* File Select -> title */
        gcall(ctx, base, A_START_TITLE, 2, 0, 0);
        change_state(ctx, base, self + GS_STATE, ST_GS_NEXT_SCENE_WAIT);
        return;
    }
    W32(R32(self + GS_SELPLY) + SP_BUTTON, 0);
    W8(self + GS_IN_PLAYER_SELECT, 1);
    int choice = (int)R32(fs + FS_CHOICE);
    if (choice < 3) {                                                     /* a save file */
        if (R8(fs + FS_CHOICE_TEMP)) gcall(ctx, base, A_LOAD_QUICK_SAVE, 2, R32(G_SAVE_MNG), (uint32_t)choice & 0xFF);
        gcall(ctx, base, A_INIT_LOAD_GAME, 2, R32(G_SAVE_MNG), (uint32_t)(int8_t)choice);
    } else {                                                              /* Free-for-All / Coin Battle */
        for (int i = 0; i < 8; i++) W32(MOD_PY_REST + 4 * i, 5);
        gcall(ctx, base, A_CHECK_BONUS_NOCAP, 0);
        uint32_t f = R32(G_GAME_FLAG) & ~(uint32_t)(GF_MULTI_MODE | GF_FREE_FOR_ALL | GF_COIN_BATTLE);
        W32(G_GAME_FLAG, f | GF_MULTI_MODE | (choice == 3 ? GF_FREE_FOR_ALL : GF_COIN_BATTLE));
        W8(MOD_OVERLAY_RES, 0);
    }
    pending = PH_CHAR;
    change_state(ctx, base, self + GS_STATE, ST_GS_FADE_OUT);
}

/* finalizeState_FileSelect: default characters */
void hle_mod_fn_2_1AB140(ppc_context *ctx, uint8_t *base) {
    (void)ctx; (void)base;
    for (int i = 0; i < 8; i++) W32(MOD_PY_TYPE + 4 * i, R32(MOD_DEFAULT_TYPES + 4 * i));
}

/* executeState_FadeOut: once black, set up the next screen */
void hle_fn_2_1AB1B0(ppc_context *ctx, uint8_t *base) {
    uint32_t self = ctx->r[3];
    gs_scene = self;
    if (!screen_black(ctx, base)) return;
    if (pending == PH_CHAR || (pending < 0 && R8(self + GS_IN_PLAYER_SELECT))) {
        pending = -1; set_phase(PH_CHAR);
        char_select_open(ctx, base, self);
        return;
    }
    if (pending >= 0) { set_phase(pending); pending = -1; }
    file_select_open(ctx, base, self);
}

/* executeState_FadeIn (no longer used by the flow above; kept equivalent) */
void hle_fn_2_1AB280(ppc_context *ctx, uint8_t *base) {
    uint32_t self = ctx->r[3];
    gs_scene = self;
    if (fader_status(ctx, base) != FADER_HIDDEN) return;
    if (R8(self + GS_IN_PLAYER_SELECT)) char_select_open(ctx, base, self);
    else change_state(ctx, base, self + GS_STATE, ST_GS_FILE_SELECT);
}

/* executeState_StartMember: answer of the old "Select Players" screen (not shown any more) */
void hle_mod_fn_2_1AB360(ppc_context *ctx, uint8_t *base) {
    uint32_t self = ctx->r[3], sp = R32(self + GS_SELPLY);
    if (!R8(sp + SP_DECIDED)) return;
    int dir = (int)R32(sp + SP_DIRECTION);
    if (dir == -1) { W8(self + GS_IN_PLAYER_SELECT, 0); change_state(ctx, base, self + GS_STATE, ST_GS_FADE_OUT); return; }
    if (dir != 1) return;
    uint32_t np = R32(self + GS_NUMPY);
    for (uint32_t i = 0; i < 8; i++) W32(connect_stage_addr(i), 0);
    W8(np + NP_ACTIVE, 1);
    W32(np + NP_PLAYER_COUNT, R32(sp + SP_BUTTON) + 1);
    change_state(ctx, base, self + GS_STATE, ST_GS_CONNECTION_CHECK);
}

/* initializeState_ConnectionCheck: no star power left over from a versus game; music */
void hle_mod_fn_2_1AB470(ppc_context *ctx, uint8_t *base) {
    uint32_t self = ctx->r[3];
    if (R32(G_GAME_FLAG) & GF_MULTI_MODE) {
        uint32_t np = R32(self + GS_NUMPY);
        for (int i = 0; i < 8; i++) {
            uint32_t type = R32(MOD_PY_TYPE + 4 * i);
            W32(MOD_PY_MODE + 4 * type, 0);
            uint32_t mdl = R32(R32(R32(np + NP_2DPLAYER + 4 * type) + 296) + 4);   /* mp2DPlayer[type]->mModelMng->mModel */
            if (R32(mdl + 380) & 0x100) gcall(ctx, base, VFN(mdl, 68), 1, mdl);   /* offStarAnm */
            if (R32(mdl + 380) & 0x200) gcall(ctx, base, VFN(mdl, 76), 1, mdl);   /* offStarEffect */
            uint32_t ci = MOD_PY_CREATE_ITEM + 4 * type;
            if (R32(ci) & 1) W32(ci, R32(ci) & ~1u);                     /* no STAR_POWER */
        }
    }
    gcall(ctx, base, A_SET_SETUP_TRACK, 2, R32(G_SND_SCENE_MGR), 2);
}

/* the character select is up and settled (it came in behind black) */
static int char_select_settled(uint32_t np) {
    if (!R8(np + NP_CANCEL_OK)) return 0;
    for (uint32_t cc = 0; cc < R32(np + NP_PLAYER_COUNT) && cc < 8; cc++) if (R8(R32(np + NP_CC_BASE + 4 * cc) + CB_BUSY)) return 0;
    return 1;
}
static int plus_pressed(void) {
    uint32_t core = R32(R32(G_GAME_KEY) + 4 + 4 * R32(G_CUR_CORE));
    return core && (R32(core + 28) & 0x10);
}

/* executeState_ConnectionCheck: the character select is open */
void hle_fn_2_1AB570(ppc_context *ctx, uint8_t *base) {
    uint32_t self = ctx->r[3], np = R32(self + GS_NUMPY);
    gs_scene = self;
    fader_status(ctx, base);
    if (char_fade_in_wait) {
        if (char_select_settled(np) || g_frames_presented - wait_start > 240) {
            rt_log("setup", "character select (%u players) ready after %llu frames (frame %llu)", R32(np + NP_PLAYER_COUNT), (unsigned long long)(g_frames_presented - wait_start), (unsigned long long)g_frames_presented);
            fade_in(ctx, base); char_fade_in_wait = 0;
        }
        return;
    }
    if (R8(np + NP_CANCEL_OK)) {
        if (plus_pressed() && !menu_controls_is_open()) {                /* "Settings +": the Controls screen (was: pair a remote) */
            play_se(ctx, base, SE_SYS_DECIDE);
            menu_controls_open();
        }
        return;
    }
    if (R8(np + NP_ACTIVE)) return;
    if (R32(np + NP_ON_BUTTON) == 0) { change_state(ctx, base, self + GS_STATE, ST_GS_LOW_BATTERY_CHECK); return; }   /* Start Game */
    set_phase(PH_FILE);                                                   /* Back: the character select has gone (behind black) */
    file_select_open(ctx, base, self);
}

/* initializeState_EasyPairingWait / finalizeState_EasyPairingWait (pairing a remote; not reached from the menus now) */
void hle_mod_fn_2_1AB620(ppc_context *ctx, uint8_t *base) {
    uint32_t self = ctx->r[3];
    gcall(ctx, base, MFN_SET_EASY_PAIRING_WAIT, 2, R32(self + GS_NUMPY), 1);
    W8(R32(self + GS_EASY_PAIRING) + SP_EASY_PAIRING_FLAG, 1);
}
void hle_mod_fn_2_1AB6D0(ppc_context *ctx, uint8_t *base) {
    gcall(ctx, base, MFN_SET_EASY_PAIRING_WAIT, 2, R32(ctx->r[3] + GS_NUMPY), 0);
}

/* finalizeState_VoiceEndWait: on to the world map (or the opening movie for a new save) */
void hle_mod_fn_2_1AB9F0(ppc_context *ctx, uint8_t *base) {
    uint32_t save = gcall(ctx, base, A_GET_SAVE_GAME, 2, R32(G_SAVE_MNG), (uint32_t)-1);
    if ((R8(save + 2) & 1) && !R8(G_DISABLE_OPENING_MOVIE)) gcall(ctx, base, A_DO_SCENE_CHANGE, 3, 8, 0, 0);   /* MOVIE */
    else gcall(ctx, base, A_DO_SCENE_CHANGE, 3, 3, gcall(ctx, base, A_WMAP_BOOT_PARAM, 0), 0);                /* WORLD_MAP */
}

/* ======================================================= dNumberOfPeopleChange_c (in part) */

/* checkCancel (module version, unchanged) */
static int np_check_cancel(ppc_context *ctx, uint8_t *base, uint32_t np) {
    int p1 = R8(R32(np + NP_CC_BASE) + CB_DECIDED);
    if (R16(G_NOW_SCENE) == SCENE_WORLD_MAP) {
        if (!p1) return 0;
        uint32_t core = R32(R32(G_GAME_KEY) + 4 + 4 * R32(G_CUR_CORE));
        return gcall(ctx, base, VFN(core, 32), 2, core, 0x900) != 0;    /* checkMenuConfirm */
    }
    if (p1) return 0;                                                     /* 1 first takes back player 1's choice */
    return gcall(ctx, base, A_CHK_CANCEL, 1, 0) != 0;
}
static int base_joined(ppc_context *ctx, uint8_t *base, uint32_t b) { return !state_is(ctx, base, b + CB_STATE, "ConnectWait"); }
/* leave the character select: in the setup scene the screen fades out first, everything in place */
static int np_leave(ppc_context *ctx, uint8_t *base, uint32_t np, int on_button, uint32_t state) {
    if (in_setup()) {
        if (!np_exit_wait) { np_exit_wait = 1; fade_out(ctx, base); return 0; }
        if (!screen_black(ctx, base)) return 0;
        np_exit_wait = 0;
    }
    if (on_button >= 0) W32(np + NP_ON_BUTTON, (uint32_t)on_button);
    for (uint32_t cc = 0; cc < R32(np + NP_PLAYER_COUNT) && cc < 8; cc++) W8(R32(np + NP_CC_BASE + 4 * cc) + CB_EXIT, 1);
    change_state(ctx, base, np + NP_STATE, state);
    return 1;
}

/* executeState_NowEntrantRecruit: players pick their characters */
void hle_mod_fn_2_33DA0(ppc_context *ctx, uint8_t *base) {
    uint32_t np = ctx->r[3];
    /* a Classic Controller can be split from its remote with - (module feature) */
    uint32_t rm = R32(G_REMOCON_MNG);
    for (uint32_t plr = 0; plr < 8; plr++) {
        uint32_t con = R32(rm + 4 + 4 * plr), sm = R32(con + 144);
        if (!gcall(ctx, base, VFN(sm, 16), 2, sm, G_SETUP_STATE_ID)) continue;          /* isSetup */
        if ((R32(con + 12) & ~3u) == 8 || R32(con + 16) != 4) continue;                  /* split already / not Classic */
        uint32_t core = R32(R32(G_GAME_KEY) + 4 + 4 * plr);
        if (R8(core + 30) & 0x10) gcall(ctx, base, MFN_SPLIT_EXTENSION, 1, con);         /* - pressed */
    }
    if (np_back_wait) {                                                   /* Back pressed: fading out */
        if (np_leave(ctx, base, np, 1, ST_NP_EXIT_ANIME_END_CHECK)) np_back_wait = 0;
        return;
    }
    uint32_t count = R32(np + NP_PLAYER_COUNT); if (count > 8) count = 8;
    for (uint32_t cc = 0; cc < count; cc++) if (R8(R32(np + NP_CC_BASE + 4 * cc) + CB_BUSY)) return;
    int wmap = R16(G_NOW_SCENE) == SCENE_WORLD_MAP;
    if (np_check_cancel(ctx, base, np)) {
        play_se(ctx, base, wmap ? SE_SYS_DECIDE : SE_SYS_BACK);
        if (wmap) { np_leave(ctx, base, np, 0, ST_NP_EXIT_ANIME_END_CHECK); return; }
        np_back_wait = 1;
        if (np_leave(ctx, base, np, 1, ST_NP_EXIT_ANIME_END_CHECK)) np_back_wait = 0;
        return;
    }
    if (wmap) return;
    if (in_setup() && is_multi() && count == 8) {
        /* Multiplayer: Start Game once players 1 and 2 have chosen and nobody who joined is still choosing */
        for (uint32_t cc = 0; cc < count; cc++) {
            uint32_t b = R32(np + NP_CC_BASE + 4 * cc);
            if (R8(b + CB_DECIDED)) continue;
            if (cc < 2 || base_joined(ctx, base, b)) return;
        }
    } else {
        for (uint32_t cc = 0; cc < count; cc++) if (!R8(R32(np + NP_CC_BASE + 4 * cc) + CB_DECIDED)) return;
    }
    /* everyone chose: the Start Game button comes (remember what that changes, for taking a
       choice back - singleplayer, below) */
    for (uint32_t i = 0; i < 8; i++) {
        uint32_t ind = R32(np + NP_CC_INDICATOR + 4 * i), tdp = R32(np + NP_2DPLAYER + 4 * i);
        for (int k = 0; k < 2; k++) np_snap.ind[i][k] = ind && R32(ind + NP_IND_PANES + 4 * k) ? R8(R32(ind + NP_IND_PANES + 4 * k) + 0xBB) : 0;
        np_snap.tdp[i] = tdp ? R8(tdp + TDP_FLAG) : 0;
    }
    np_snap.flag = R8(np + NP_BUTTONS_FLAG);
    np_buttons = in_setup() && !is_multi() ? np : 0;
    for (uint32_t cc = 0; cc < count; cc++) W8(R32(np + NP_CC_BASE + 4 * cc) + CB_EXIT, 1);
    change_state(ctx, base, np + NP_STATE, ST_NP_INFO_WINDOW_EXIT_WAIT);
}

/* dCharacterChangeSelectBase_c::executeState_SelectStartWait ("Join": 2 brings the card): a
   card whose character was taken back (singleplayer, above) comes back by itself */
void hle_fn_2_2DF0(ppc_context *ctx, uint8_t *base) {
    uint32_t b = ctx->r[3];
    if (b == cb_rejoin && in_setup() && !is_multi()) {
        cb_rejoin = 0;
        change_state(ctx, base, b + CB_STATE, ST_CB_BUTTON_EXIT_ANIME);
        return;
    }
    orig_fn_2_2DF0(ctx, base);
}

/* executeState_ButtonSelect. Singleplayer: only Start Game (centred; the Back button is gone -
   "Back 1" shows instead, see gs_layout_draw), and 1 takes the character back: the select goes
   back to choosing (1 again: back to the File Select, NowEntrantRecruit). Multiplayer: the
   module's (Start Game / Back). */
void hle_mod_fn_2_343F0(ppc_context *ctx, uint8_t *base) {
    uint32_t np = ctx->r[3];
    if (!in_setup() || is_multi() || np != np_buttons) { orig_mod_fn_2_343F0(ctx, base); return; }
    if (gcall(ctx, base, A_CHK_CANCEL, 1, 0)) {
        uint32_t count = R32(np + NP_PLAYER_COUNT); if (count > 8) count = 8;
        /* the button goes (its animations back to their first frame, as before it came in);
           what it hid comes back */
        for (uint32_t g = NPA_IN_FIRST; g <= NPA_ON_LAST; g++) gcall(ctx, base, A_ANIM_RESET, 3, np + NP_LAYOUT, g, 0);
        for (uint32_t i = 0; i < 8; i++) {
            uint32_t ind = R32(np + NP_CC_INDICATOR + 4 * i), tdp = R32(np + NP_2DPLAYER + 4 * i);
            for (int k = 0; k < 2; k++) if (ind && R32(ind + NP_IND_PANES + 4 * k)) W8(R32(ind + NP_IND_PANES + 4 * k) + 0xBB, np_snap.ind[i][k]);
            if (tdp) W8(tdp + TDP_FLAG, np_snap.tdp[i]);
        }
        W8(np + NP_BUTTONS_FLAG, np_snap.flag);
        /* player 1 takes the choice back, as the card does when 1 is pressed on it (PlayerDisp) */
        for (uint32_t cc = 0; cc < count; cc++) W8(R32(np + NP_CC_BASE + 4 * cc) + CB_EXIT, 0);
        uint32_t b = R32(np + NP_CC_BASE), ec = R32(b + CB_ENTER_COUNT);
        play_se(ctx, base, SE_SYS_BACK);
        if (ec) W32(ec, (int)R32(ec) > 1 ? R32(ec) - 1 : 0);
        chars_keep_choice(0);                                             /* the card comes back with it */
        cb_rejoin = b;
        change_state(ctx, base, b + CB_STATE, ST_CB_PLAYER_EXIT_WAIT);
        np_buttons = 0;
        change_state(ctx, base, np + NP_STATE, ST_NP_NOW_ENTRANT_RECRUIT);
        rt_log("setup", "character select: player 1 takes the character back");
        return;
    }
    /* left / right: nothing to move to */
    W32(np + NP_ON_BUTTON, 0);
    uint32_t core = R32(R32(G_GAME_KEY) + 4 + 4 * R32(G_CUR_CORE)), trig = core ? R32(core + 28) : 0;
    if (core) W32(core + 28, trig & ~0xCu);
    orig_mod_fn_2_343F0(ctx, base);
    if (core) W32(core + 28, R32(core + 28) | (trig & 0xCu));
}

/* executeState_ButtonDecision: Start Game / Back was pressed; after its animation the screen goes */
void hle_mod_fn_2_345C0(ppc_context *ctx, uint8_t *base) {
    uint32_t np = ctx->r[3];
    if (gcall(ctx, base, A_IS_ANIM_ON, 2, np + NP_LAYOUT, (uint32_t)-1)) return;
    if (in_setup()) {                                                     /* fade out with the screen in place */
        if (!np_exit_wait) { np_exit_wait = 1; fade_out(ctx, base); return; }
        if (!screen_black(ctx, base)) return;
        np_exit_wait = 0;
    }
    change_state(ctx, base, np + NP_STATE, ST_NP_EXIT_ANIME_END_CHECK);
}

/* ======================================================= input */
/* game input while the setup scene changes screens is dropped */
enum { B_LEFT = 0x0001, B_RIGHT = 0x0002, B_DOWN = 0x0004, B_UP = 0x0008, B_PLUS = 0x0010, B_MINUS = 0x1000 };
static int fs_screen_live;               /* the file select layout was drawn lately */
static uint64_t fs_drawn_frame;
uint32_t gs_filter_buttons(uint32_t b) {
    reset_if_left();
    if (!in_setup() || !gs_scene) return b;
    if (pending >= 0 || fs_fade_in_wait || char_fade_in_wait || np_exit_wait || np_back_wait || fader_seen != FADER_HIDDEN) return b & ~0xFFFFu;
    fs_screen_live = g_frames_presented - fs_drawn_frame <= 3;
    if (phase == PH_FILE && fs_screen_live && menu_singleplayer()) b &= ~(uint32_t)B_LEFT;   /* (down, sideways: the hidden versus buttons) */
    return b;
}
/* the character select is up and settled (rt_menu.c: the host starts an online game here) */
int gs_char_select_ready(void) { return in_setup() && gs_scene && phase == PH_CHAR && pending < 0 && !char_fade_in_wait && !np_exit_wait && !np_back_wait; }
int gs_busy(void) { return in_setup() && (pending >= 0 || fs_fade_in_wait || char_fade_in_wait || np_exit_wait || np_back_wait); }

/* ======================================================= layouts */
static float rdf(uint32_t a) { uint32_t u = R32(a); float f; memcpy(&f, &u, 4); return f; }
static void wrf(uint32_t a, float f) { uint32_t u; memcpy(&u, &f, 4); W32(a, u); }

/* text boxes: +0xD8 buffer (UTF-16BE), +0xFC buffer bytes, +0xFE length. The game's text is
   kept so it can be put back. */
#define MAXSAVE 24
static struct { uint32_t tb; uint16_t text[80]; int n; uint32_t size[2]; } saved[MAXSAVE]; static int nsaved; static uint32_t saved_scene;
static int text_read(uint32_t tb, uint16_t *out, int max) {
    uint32_t buf = R32(tb + 0xD8); int n = R16(tb + 0xFE);
    if (!buf || n > max) n = buf ? max : 0;
    for (int i = 0; i < n; i++) out[i] = R16(buf + 2 * i);
    return n;
}
static void text_write(uint32_t tb, const uint16_t *s, int n) {
    uint32_t buf = R32(tb + 0xD8); int cap = R16(tb + 0xFC) / 2 - 1;
    if (!buf || cap <= 0) return;
    if (n > cap) n = cap;
    for (int i = 0; i < n; i++) W16(buf + 2 * i, s[i]);
    W16(buf + 2 * n, 0); W16(tb + 0xFE, (uint16_t)n);
}
static void saves_check_scene(void) { if (saved_scene != gs_scene) { nsaved = 0; saved_scene = gs_scene; } }
/* show s in the text box; keep_tail keeps the game's text from its first button glyph on;
   scale (if not 0) changes the font size from the game's */
static void text_set_scaled(uint32_t tb, const char *s, int keep_tail, float scale) {
    if (!tb) return;
    saves_check_scene();
    int k; for (k = 0; k < nsaved && saved[k].tb != tb; k++) ;
    if (k == nsaved) { if (nsaved == MAXSAVE) return; saved[k].tb = tb; saved[k].n = text_read(tb, saved[k].text, 80);
                       saved[k].size[0] = R32(tb + 0xE8); saved[k].size[1] = R32(tb + 0xEC); nsaved++; }
    if (scale > 0) { float f; memcpy(&f, &saved[k].size[0], 4); wrf(tb + 0xE8, f * scale); memcpy(&f, &saved[k].size[1], 4); wrf(tb + 0xEC, f * scale); }
    uint16_t t[96]; int n = 0;
    for (; *s && n < 80; s++) t[n++] = (uint8_t)*s;
    if (keep_tail) {
        int i; for (i = 0; i < saved[k].n && saved[k].text[i] >= 0x20 && saved[k].text[i] < 0x7F; i++) ;
        for (; i < saved[k].n && n < 95; i++) t[n++] = saved[k].text[i];
    }
    uint16_t cur[96]; int cn = text_read(tb, cur, 96);
    if (cn != n || memcmp(cur, t, 2 * n)) text_write(tb, t, n);
}
static void text_set(uint32_t tb, const char *s, int keep_tail) { text_set_scaled(tb, s, keep_tail, 0); }
static void text_restore(uint32_t tb) {
    if (!tb || saved_scene != gs_scene) return;
    for (int k = 0; k < nsaved; k++) if (saved[k].tb == tb) {
        text_write(tb, saved[k].text, saved[k].n); W32(tb + 0xE8, saved[k].size[0]); W32(tb + 0xEC, saved[k].size[1]);
        saved[k] = saved[--nsaved]; return;
    }
}
/* visibility changed from what the game set; put back when no longer wanted */
#define MAXVIS 32
static struct { uint32_t pane; uint8_t flags; } vsaved[MAXVIS]; static int nvsaved; static uint32_t vsaved_scene;
static void vis_set(uint32_t pane, int v) {
    if (!pane) return;
    if (vsaved_scene != gs_scene) { nvsaved = 0; vsaved_scene = gs_scene; }
    int k; for (k = 0; k < nvsaved && vsaved[k].pane != pane; k++) ;
    if (k == nvsaved) { if (nvsaved == MAXVIS) return; vsaved[k].pane = pane; vsaved[k].flags = R8(pane + 0xBB); nvsaved++; }
    lyt_set_visible(pane, v);
}
static void vis_restore(uint32_t pane) {
    if (!pane || vsaved_scene != gs_scene) return;
    for (int k = 0; k < nvsaved; k++) if (vsaved[k].pane == pane) { W8(pane + 0xBB, vsaved[k].flags); vsaved[k] = vsaved[--nvsaved]; return; }
}
/* hide (or show) a pane while cond holds, as the game had it otherwise */
static void show_if(uint32_t root, const char *name, int cond, int v) { uint32_t p = lyt_find_pane(root, name); if (cond) vis_set(p, v); else vis_restore(p); }

/* a pane moved from where the game put it (the game may set it again: then that is the new base) */
#define MAXSHIFT 8
static struct { uint32_t pane; int axis; float base, written; } shifts[MAXSHIFT]; static int nshift; static uint32_t shift_scene;
static void pane_shift(uint32_t pane, int axis, float d) {
    if (!pane) return;
    if (shift_scene != gs_scene) { nshift = 0; shift_scene = gs_scene; }
    uint32_t a = pane + 0x2C + 4 * axis;                                  /* mTranslate.x / .y */
    int k; for (k = 0; k < nshift && (shifts[k].pane != pane || shifts[k].axis != axis); k++) ;
    float v = rdf(a);
    if (k == nshift) { if (nshift == MAXSHIFT) return; nshift++; shifts[k].pane = pane; shifts[k].axis = axis; shifts[k].base = v; }
    else if (v != shifts[k].written) shifts[k].base = v;
    shifts[k].written = shifts[k].base + d;
    wrf(a, shifts[k].written);
}


/* ======================================================= picture memory
 * 0x81870000-0x81900000 in guest memory is free (past the 8-player module's loader scratch,
 * before Retro Mario's sheets at 0x81900000). The boot's keyboard picture (rt_bootscreen.c)
 * keeps its texture there. (Game Select's game portraits used it too, until Game Select was
 * removed, 2026-12-01.) */
#define GP_MEM      0x81870000u
#define GP_MEM_END  0x81900000u
uint32_t gs_ui_mem_borrow(uint32_t bytes) { return bytes <= GP_MEM_END - GP_MEM ? GP_MEM : 0; }

/* which of the setup scene's layouts this is */
enum { L_OTHER, L_FILE_SELECT, L_DATE_FILE, L_CHAR_SELECT };
static int which_layout(uint32_t layout, uint32_t root, int menu_kind, int *slot) {
    if (!in_setup() || !gs_scene) return L_OTHER;
    if (menu_kind == 2) return L_FILE_SELECT;
    uint32_t np = R32(gs_scene + GS_NUMPY);
    if (np && root == R32(np + NP_ROOT)) return L_CHAR_SELECT;
    for (int i = 0; i < 3; i++) {
        uint32_t df = R32(gs_scene + GS_DATEFILE + 4 * i);
        if (df && layout > df && layout - df < 0x1000) { *slot = i; return L_DATE_FILE; }
    }
    return L_OTHER;
}

/* before the layout's matrices are computed: positions */
void gs_layout_calc(uint32_t layout, uint32_t root, int menu_kind) {
    int slot = -1, w = which_layout(layout, root, menu_kind, &slot);
    if (w == L_FILE_SELECT) {
        /* singleplayer: no versus buttons, so the cards and title sit lower (70), then
           everything 16 up */
        float dy = menu_singleplayer() ? -70.0f + 16.0f : 0.0f;
        pane_shift(lyt_find_pane(root, "N_fileSelect_00"), 1, dy);
        pane_shift(lyt_find_pane(root, "N_titlePos_00"), 1, dy);
    } else if (w == L_CHAR_SELECT && !is_multi()) {
        /* singleplayer: Start Game alone, in the middle */
        uint32_t yes = lyt_find_pane(root, "P_yesBase_00");
        if (yes) pane_shift(yes, 0, -110.0f);
        /* "Back 1" stays while it shows (the button's animation squashes it to height 0;
           set before the matrices) */
        if (np_buttons) { uint32_t back = lyt_find_pane(root, "N_back");
            if (back) { lyt_set_visible(back, 1); lyt_set_alpha(back, 255); wrf(back + 0x44, 1.0f); wrf(back + 0x48, 1.0f); } }
    }
}

/* before the layout is drawn: what's shown, and the texts */
void gs_layout_draw(uint32_t layout, uint32_t root, int menu_kind) {
    int slot = -1, w = which_layout(layout, root, menu_kind, &slot);
    if (w == L_FILE_SELECT) {
        fs_drawn_frame = g_frames_presented;
        int no_vs = menu_singleplayer();                                  /* singleplayer: no versus buttons */
        show_if(root, "N_Multi_00", no_vs, 0); show_if(root, "N_MultiCoin_00", no_vs, 0);
        uint32_t back = lyt_find_pane(root, "N_back");                   /* "Back 1", as on the character select */
        if (back) { lyt_set_visible(back, 1); lyt_set_alpha(back, 255); }
    } else if (w == L_CHAR_SELECT) {
        text_set(lyt_find_pane(root, "T_titleNinzu_00"), is_multi() ? "Multiplayer" : "Singleplayer", 0);
        lyt_set_visible(lyt_find_pane(root, "N_remo_00"), 0);           /* (the four remotes) */
        text_set(lyt_find_pane(root, "T_guide_01"), "Settings ", 1);       /* was "Add Wii Remote +" */
        /* singleplayer: no Back button (1 takes the character back); "Back 1" stays */
        int single = !is_multi();
        show_if(root, "P_noBase_00", single, 0);
        show_if(root, "P_yesBase_00", single && !np_buttons, 0);         /* Start Game: only once the character is chosen */

    }
}
