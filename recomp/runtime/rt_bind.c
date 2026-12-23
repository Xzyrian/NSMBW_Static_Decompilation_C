/* rt_bind.c - what each key and each controller button does (Options > Controls > Change Buttons,
 * docs/CONTROLLERS.md).
 *
 * The game is played with the Wii Remote held sideways; an *action* is one of its buttons, or a
 * shake or tilt. Every action has up to two keys and any number of controller inputs. settings.ini
 * keeps the ones that were changed: key_<action> = key 1 + 256 * key 2 (Windows virtual key codes),
 * pad_<action> = the controller inputs (one bit each, PAD_* in rt.h). */
#include "rt.h"

typedef struct { const char *name, *key; uint32_t button; int vk, vk2; uint32_t pad; } action_t;
#define P(x) (1u << PAD_##x)
/* (virtual key codes, as Windows numbers them: rt_plat_win.c hands them over) */
enum { K_ENTER = 0x0D, K_SHIFT = 0x10, K_ESC = 0x1B, K_HOME = 0x24, K_LEFT = 0x25, K_UP = 0x26, K_RIGHT = 0x27, K_DOWN = 0x28 };
static const action_t ACT[ACT_COUNT] = {
    /* the sideways remote: its d-pad's right is up on the screen, 2 = jump, 1 = run */
    [ACT_UP]         = {"Up",               "up",         0x0002, K_UP,    0,      P(UP) | P(LS_UP)},
    [ACT_DOWN]       = {"Down",             "down",       0x0001, K_DOWN,  0,      P(DOWN) | P(LS_DOWN)},
    [ACT_LEFT]       = {"Left",             "left",       0x0008, K_LEFT,  0,      P(LEFT) | P(LS_LEFT)},
    [ACT_RIGHT]      = {"Right",            "right",      0x0004, K_RIGHT, 0,      P(RIGHT) | P(LS_RIGHT)},
    [ACT_JUMP]       = {"Jump (2)",         "jump",       0x0100, 'X',     0,      P(SOUTH)},
    [ACT_RUN]        = {"Run / Fire (1)",   "run",        0x0200, 'Z',     0,      P(WEST) | P(EAST)},
    [ACT_SHAKE]      = {"Shake (spin)",     "shake",      INPUT_SHAKE, 'C', 0,     P(R1) | P(R2) | P(NORTH)},
    [ACT_A]          = {"A (bubble)",       "a",          0x0800, 'A',     0,      P(L1)},
    [ACT_B]          = {"B",                "b",          0x0400, 'S',     0,      P(L2)},
    [ACT_PLUS]       = {"+ (pause)",        "plus",       0x0010, K_ENTER, 0,      P(START)},
    [ACT_MINUS]      = {"-",                "minus",      0x1000, K_SHIFT, 0,      P(BACK) | P(TOUCHPAD)},
    [ACT_HOME]       = {"HOME",             "home",       0x8000, K_HOME,  'H',    P(GUIDE)},
    [ACT_TILT_LEFT]  = {"Tilt left",        "tilt_left",  INPUT_TILT_LEFT,  'Q', 0, P(RS_LEFT)},
    [ACT_TILT_RIGHT] = {"Tilt right",       "tilt_right", INPUT_TILT_RIGHT, 'W', 0, P(RS_RIGHT)},
};
#undef P
#define KEYS 256
static int loaded;
static int kb[ACT_COUNT][2]; static uint32_t pad[ACT_COUNT];
static volatile uint32_t key_map[KEYS];                  /* what each key presses (read by the input thread) */

static void build(void) {
    uint32_t m[KEYS] = {0};
    for (int a = 0; a < ACT_COUNT; a++) for (int k = 0; k < 2; k++) if (kb[a][k] > 0 && kb[a][k] < KEYS) m[kb[a][k]] |= ACT[a].button;
    for (int i = 0; i < KEYS; i++) key_map[i] = m[i];
}
static void key_of(char *s, size_t n, const char *dev, int a) { snprintf(s, n, "%s_%s", dev, ACT[a].key); }
void bind_load(void) {                                   /* (at start, on the game thread: settings.ini) */
    if (loaded) return;
    for (int a = 0; a < ACT_COUNT; a++) {
        char s[32];
        key_of(s, sizeof s, "key", a); int v = rt_setting(s, ACT[a].vk | ACT[a].vk2 << 8);
        kb[a][0] = v & 0xFF; kb[a][1] = v >> 8 & 0xFF;
        key_of(s, sizeof s, "pad", a); pad[a] = (uint32_t)rt_setting(s, (int)ACT[a].pad);
    }
    build(); loaded = 1;
}
static void save(int dev, int a) {
    char s[32]; key_of(s, sizeof s, dev == BIND_KEYBOARD ? "key" : "pad", a);
    rt_setting_set(s, dev == BIND_KEYBOARD ? kb[a][0] | kb[a][1] << 8 : (int)pad[a]);
}

/* ---- used by the devices (any thread) ---- */
uint32_t bind_key(int vk) { return vk > 0 && vk < KEYS ? key_map[vk] : 0; }
uint32_t bind_pad(uint32_t inputs) {                     /* the actions' buttons these controller inputs press */
    uint32_t b = 0;
    for (int a = 0; a < ACT_COUNT; a++) if (inputs & pad[a]) b |= ACT[a].button;
    return b;
}
uint32_t bind_pad_inputs(int action) { return pad[action]; }

/* ---- the keyboard, from the platform: key vk went down / up at time t ---- */
static volatile uint32_t vk_down[KEYS / 32], vk_swallow[KEYS / 32];   /* held now; held, but taken by the Controls screen */
static int bit(volatile uint32_t *m, int vk) { return m[vk >> 5] >> (vk & 31) & 1; }
static void bit_set(volatile uint32_t *m, int vk, int on) { if (on) m[vk >> 5] |= 1u << (vk & 31); else m[vk >> 5] &= ~(1u << (vk & 31)); }
static volatile uint32_t vk_presses[KEYS];
int bind_key_held(int vk, uint32_t *presses) {           /* (mods: rt_mods.c) */
    if (vk <= 0 || vk >= KEYS) return 0;
    if (presses) *presses = vk_presses[vk];
    return bit(vk_down, vk) && !bit(vk_swallow, vk);
}
static volatile int capturing = -1, captured;            /* the Controls screen waits for a key (BIND_KEYBOARD) or a controller input */
void bind_key_event(int vk, int down, uint64_t t) {
    if (vk <= 0 || vk >= KEYS) return;
    if (down && capturing == BIND_KEYBOARD && !bit(vk_down, vk)) { bit_set(vk_down, vk, 1); bit_set(vk_swallow, vk, 1); captured = vk; capturing = -1; return; }
    uint32_t mask = bit(vk_swallow, vk) ? 0 : bind_key(vk);
    if (down && !bit(vk_down, vk)) vk_presses[vk]++;
    bit_set(vk_down, vk, down);
    if (!down) {
        bit_set(vk_swallow, vk, 0);
        for (int k = 1; k < KEYS && mask; k++) if (bit(vk_down, k) && !bit(vk_swallow, k)) mask &= ~bind_key(k);   /* (another key still holds it) */
    }
    input_source_change(INPUT_KEYS, mask, down, t);
}
void bind_keys_release(void) {                           /* the window lost the focus: nothing is held any more */
    for (int i = 0; i < KEYS / 32; i++) vk_down[i] = vk_swallow[i] = 0;
    input_source_set(INPUT_KEYS, 0);
}

/* ---- the Controls screen ---- */
const char *bind_action_name(int a) { return ACT[a].name; }
void bind_capture(int dev) { captured = 0; capturing = dev; }       /* the next key / controller input is taken (dev -1: no more) */
int bind_capturing(void) { return capturing; }
int bind_captured(void) { int c = captured; captured = 0; return c; }   /* a key, or a PAD_* + 1; 0 = nothing yet */
int bind_pad_captured(int input) {                       /* rt_pads.c: an input went down - is it the screen's? */
    if (capturing != BIND_PAD) return 0;
    captured = input + 1; capturing = -1;
    return 1;
}
static const struct { int vk; const char *name; } KEY_NAMES[] = {
    {0x08, "Backspace"}, {0x09, "Tab"}, {K_ENTER, "Enter"}, {K_SHIFT, "Shift"}, {0x11, "Ctrl"}, {0x13, "Pause"}, {0x14, "Caps Lock"}, {0x20, "Space"},
    {0x21, "Page Up"}, {0x22, "Page Down"}, {0x23, "End"}, {K_HOME, "Home"}, {K_LEFT, "Left"}, {K_UP, "Up"}, {K_RIGHT, "Right"}, {K_DOWN, "Down"},
    {0x2D, "Insert"}, {0x2E, "Delete"}, {0x6A, "Num *"}, {0x6B, "Num +"}, {0x6D, "Num -"}, {0x6E, "Num ."}, {0x6F, "Num /"},
    {0xBA, ";"}, {0xBB, "="}, {0xBC, ","}, {0xBD, "-"}, {0xBE, "."}, {0xBF, "/"}, {0xC0, "`"}, {0xDB, "["}, {0xDC, "\\"}, {0xDD, "]"}, {0xDE, "'"},
};
static void key_name(int vk, char *s, size_t n) {
    for (size_t i = 0; i < sizeof KEY_NAMES / sizeof *KEY_NAMES; i++) if (KEY_NAMES[i].vk == vk) { snprintf(s, n, "%s", KEY_NAMES[i].name); return; }
    if ((vk >= '0' && vk <= '9') || (vk >= 'A' && vk <= 'Z')) snprintf(s, n, "%c", vk);
    else if (vk >= 0x60 && vk <= 0x69) snprintf(s, n, "Num %d", vk - 0x60);
    else if (vk >= 0x70 && vk <= 0x87) snprintf(s, n, "F%d", vk - 0x6F);
    else snprintf(s, n, "Key %02X", vk);
}
/* what action a is on: "X", "Home, H", "A, R-stick left" ... */
void bind_text(int dev, int a, char *s, size_t n) {
    s[0] = 0;
    for (int i = 0, any = 0; i < (dev == BIND_KEYBOARD ? 2 : PAD_INPUTS); i++) {
        char t[32];
        if (dev == BIND_KEYBOARD) { if (!kb[a][i]) continue; key_name(kb[a][i], t, sizeof t); }
        else { if (!(pad[a] >> i & 1)) continue; snprintf(t, sizeof t, "%s", pads_input_name(i)); }
        size_t l = strlen(s); snprintf(s + l, n - l, "%s%s", any ? ", " : "", t); any = 1;
    }
    if (!s[0]) snprintf(s, n, "-");
}
/* action a is on this key / input now, and only on it. Whatever had it loses it; an action left
   with nothing that way takes what a had (so every action always stays on something). */
void bind_set(int dev, int a, int code) {
    if (dev == BIND_KEYBOARD) {
        int old0 = kb[a][0], old1 = kb[a][1];
        kb[a][0] = code; kb[a][1] = 0;
        for (int o = 0; o < ACT_COUNT; o++) if (o != a && (kb[o][0] == code || kb[o][1] == code)) {
            if (kb[o][0] == code) kb[o][0] = kb[o][1];
            kb[o][1] = 0;
            if (!kb[o][0]) { kb[o][0] = old0; kb[o][1] = old1; }
            save(dev, o);
        }
        build();
    } else {
        uint32_t m = 1u << code, old = pad[a];
        pad[a] = m;
        for (int o = 0; o < ACT_COUNT; o++) if (o != a && (pad[o] & m)) { pad[o] &= ~m; if (!pad[o]) pad[o] = old & ~m; save(dev, o); }
    }
    save(dev, a);
    char t[96]; bind_text(dev, a, t, sizeof t);
    rt_log("input", "%s: %s is %s now", dev == BIND_KEYBOARD ? "keyboard" : "controllers", ACT[a].name, t);
}
void bind_defaults(int dev) {
    for (int a = 0; a < ACT_COUNT; a++) {
        if (dev == BIND_KEYBOARD) { kb[a][0] = ACT[a].vk; kb[a][1] = ACT[a].vk2; } else pad[a] = ACT[a].pad;
        save(dev, a);
    }
    build();
    rt_log("input", "%s: the default buttons", dev == BIND_KEYBOARD ? "keyboard" : "controllers");
}
