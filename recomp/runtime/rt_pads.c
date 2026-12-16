/* rt_pads.c - controllers: Xbox, PlayStation, Switch Pro and generic USB / Bluetooth gamepads
 * (docs/CONTROLLERS.md).
 *
 * SDL2's GameController API does the devices (zlib licence, THIRD_PARTY_NOTICES.md): it knows the
 * layout of nearly every pad, hot-plugs, and reads PlayStation / Nintendo ones itself over USB and
 * Bluetooth. SDL2.dll lies beside the game and is loaded at run time; without it the game runs as
 * before, with the keyboard and Wii Remotes. On Linux: the system's libSDL2.
 *
 * Everything SDL runs on a thread of its own here. It hands each change to rt_input.c at once (a
 * source per controller), so a press isn't lost or late whatever the game thread is doing.
 * rt_bind.c says which action an input is; rt_remotes.c which player a controller belongs to - to
 * the game it is an emulated Wii Remote, like the keyboard.
 *
 * RT_FAKE_PAD="n" (testing): n virtual controllers (SDL's own virtual joysticks, so through all of
 * this), RT_FAKE_PAD_SCRIPT="pad:frame:input:frames[:value %],..." uses them (input = PAD_*),
 * RT_FAKE_PAD_AT=frame plugs them in then, RT_FAKE_PAD_GONE="pad:frame,..." pulls one out. */
#include "rt.h"
#include <math.h>
#ifdef _WIN32
#include <windows.h>
#define SDLCALL __cdecl
static void *lib_open(void) { return (void *)LoadLibraryA("SDL2.dll"); }
static void *lib_sym(void *l, const char *n) { return (void *)GetProcAddress((HMODULE)l, n); }
#define SDL_LIB "SDL2.dll"
#define SDL_PLATFORM "Windows"
#else
#include <dlfcn.h>
#define SDLCALL
static void *lib_open(void) { return dlopen("libSDL2-2.0.so.0", RTLD_NOW); }
static void *lib_sym(void *l, const char *n) { return dlsym(l, n); }
#define SDL_LIB "libSDL2-2.0.so.0"
#define SDL_PLATFORM "Linux"
#endif

/* ---- the part of SDL2's interface used here (SDL 2.0.14+; its ABI is fixed) ---- */
typedef struct { uint8_t data[16]; } sdl_guid;
typedef union {
    uint32_t type;
    struct { uint32_t type, timestamp; int32_t which; uint8_t axis, p1, p2, p3; int16_t value; } axis;
    struct { uint32_t type, timestamp; int32_t which; uint8_t button, state; } button;
    struct { uint32_t type, timestamp; int32_t which; } device;
    uint8_t room[128];
} sdl_event;
enum { SDL_INIT_GAMECONTROLLER_ = 0x2000, EV_AXIS = 0x650, EV_DOWN, EV_UP, EV_ADDED, EV_REMOVED, EV_JOY_ADDED = 0x605 };
enum { JOY_WHEEL = 2, JOY_FLIGHT_STICK = 4, JOY_THROTTLE = 9 };       /* SDL_JoystickType: not gamepads */
enum { GC_PS3 = 3, GC_PS4 = 4, GC_SWITCH_PRO = 5, GC_PS5 = 7, GC_JOYCON_FIRST = 11, GC_JOYCON_LAST = 13 };   /* SDL_GameControllerType */
#define SDL_FUNCS(X) \
    X(void, SetMainReady, (void)) X(int, Init, (uint32_t)) X(const char *, GetError, (void)) X(int, SetHint, (const char *, const char *)) \
    X(int, PollEvent, (sdl_event *)) X(int, NumJoysticks, (void)) X(int, IsGameController, (int)) X(int, JoystickGetDeviceType, (int)) \
    X(uint16_t, JoystickGetDeviceVendor, (int)) X(uint16_t, JoystickGetDeviceProduct, (int)) X(sdl_guid, JoystickGetDeviceGUID, (int)) \
    X(void, JoystickGetGUIDString, (sdl_guid, char *, int)) X(int32_t, JoystickGetDeviceInstanceID, (int)) \
    X(const char *, JoystickNameForIndex, (int)) X(const char *, GameControllerNameForIndex, (int)) \
    X(void *, GameControllerOpen, (int)) X(void, GameControllerClose, (void *)) X(void *, GameControllerGetJoystick, (void *)) \
    X(const char *, JoystickGetSerial, (void *)) X(int, GameControllerGetType, (void *)) X(void, GameControllerSetPlayerIndex, (void *, int)) \
    X(int, GameControllerRumble, (void *, uint16_t, uint16_t, uint32_t)) X(int, GameControllerAddMapping, (const char *)) \
    X(void *, RWFromFile, (const char *, const char *)) X(int, GameControllerAddMappingsFromRW, (void *, int))
#define X(r, n, a) static r (SDLCALL *p_##n) a;
SDL_FUNCS(X)
#undef X
/* (tests only, SDL 2.24+: virtual controllers) */
static int (SDLCALL *p_JoystickAttachVirtual)(int, int, int, int);
static int (SDLCALL *p_JoystickDetachVirtual)(int);
static void *(SDLCALL *p_JoystickFromInstanceID)(int32_t);
static int (SDLCALL *p_JoystickSetVirtualButton)(void *, int, uint8_t);
static int (SDLCALL *p_JoystickSetVirtualAxis)(void *, int, int16_t);

/* ---- the controllers ---- */
#define AXES 6                                           /* left x y, right x y, triggers */
enum { AX_LX, AX_LY, AX_RX, AX_RY, AX_LT, AX_RT };
#define AXIS_MAX         32767
#define STICK_LET_GO     0.75f                           /* a direction held lets go at this part of the threshold (no flicker at the edge) */
#define STICK_SIDE_SLOPE 0.414f                          /* tan 22.5: left / right count in three of the eight directions each ... */
#define STICK_UP_SLOPE   0.7f                            /* ... up / down only well off the horizontal (running doesn't duck) */
#define TRIGGER_ON       (AXIS_MAX * 3 / 10)
#define TILT_DEADZONE    0.12f
#define VID_NINTENDO     0x057E
#define PID_WIIMOTE      0x0306
#define PID_WIIMOTE_PLUS 0x0330
#define POLL_US          1000                            /* with a controller: every millisecond */
#define POLL_IDLE_US     50000                           /* without one: only looking for new ones */
#define RUMBLE_MS        1000                            /* (renewed while the game keeps it on) */
typedef struct {
    int used; void *gc; int32_t which; uint64_t key; int type, player; char name[48];
    int16_t ax[AXES]; uint32_t btn;                      /* as SDL has them */
    uint32_t in, swallow;                                /* PAD_* held; held but taken by the Controls screen */
    volatile int tilt;                                   /* analog tilt, -INPUT_TILT_MAX .. INPUT_TILT_MAX */
    volatile int want_player, rumble; int rumbling; uint64_t rumble_t;
} pad_t;
static pad_t PD[INPUT_MAX_PADS];
static int on, deadzone, in_background, rumble_on;
static volatile int list_lock, menu_type;                /* (menu_type: whose button names the Controls screen shows) */
static void lock(void) { while (__atomic_exchange_n(&list_lock, 1, __ATOMIC_ACQUIRE)) plat_yield(); }
static void unlock(void) { __atomic_store_n(&list_lock, 0, __ATOMIC_RELEASE); }

static void stick_dirs(const pad_t *p, int x, int y, int up, uint32_t *in) {    /* a stick as four directions; up = its PAD_*_UP */
    float fx = p->ax[x] / (float)AXIS_MAX, fy = p->ax[y] / (float)AXIS_MAX, on_at = deadzone / 100.0f;
    float ax = fabsf(fx), ay = fabsf(fy);
    uint32_t side = 3u << (up + 2), updown = 3u << up;
    float sx = p->in & side ? on_at * STICK_LET_GO : on_at, sy = p->in & updown ? on_at * STICK_LET_GO : on_at;
    if (ax >= sx && ax >= ay * STICK_SIDE_SLOPE) *in |= 1u << (up + (fx < 0 ? 2 : 3));
    if (ay >= sy && ay >= ax * STICK_UP_SLOPE) *in |= 1u << (up + (fy < 0 ? 0 : 1));
}
static float amount(const pad_t *p, uint32_t inputs) {   /* how far these inputs are pushed, 0 .. 1 (a stick or trigger: analog) */
    static const struct { int pad, axis, sign; } A[] = {
        {PAD_L2, AX_LT, 1}, {PAD_R2, AX_RT, 1}, {PAD_LS_UP, AX_LY, -1}, {PAD_LS_DOWN, AX_LY, 1}, {PAD_LS_LEFT, AX_LX, -1}, {PAD_LS_RIGHT, AX_LX, 1},
        {PAD_RS_UP, AX_RY, -1}, {PAD_RS_DOWN, AX_RY, 1}, {PAD_RS_LEFT, AX_RX, -1}, {PAD_RS_RIGHT, AX_RX, 1} };
    float m = 0; uint32_t analog = 0;
    for (size_t i = 0; i < sizeof A / sizeof *A; i++) if (inputs >> A[i].pad & 1) {
        analog |= 1u << A[i].pad;
        float v = (p->ax[A[i].axis] * A[i].sign / (float)AXIS_MAX - TILT_DEADZONE) / (1 - TILT_DEADZONE);
        if (v > m) m = v;
    }
    if (p->in & inputs & ~analog) m = m > 0.5f ? m : 0.5f;                     /* (a button: half way) */
    return m > 1 ? 1 : m;
}
static void pad_changed(pad_t *p) {                      /* its inputs -> its buttons */
    uint32_t in = p->btn;
    if (p->ax[AX_LT] > TRIGGER_ON) in |= 1u << PAD_L2;
    if (p->ax[AX_RT] > TRIGGER_ON) in |= 1u << PAD_R2;
    stick_dirs(p, AX_LX, AX_LY, PAD_LS_UP, &in); stick_dirs(p, AX_RX, AX_RY, PAD_RS_UP, &in);
    if (!in_background && !plat_window_focused()) in = 0;
    uint32_t went = in & ~p->in;
    p->in = in; p->swallow &= in;
    if (went) menu_type = p->type;
    for (int i = 0; went && i < PAD_INPUTS; i++) if ((went >> i & 1) && bind_pad_captured(i)) { p->swallow |= 1u << i; break; }
    in &= ~p->swallow;
    p->tilt = in_background || plat_window_focused()
            ? (int)lroundf((amount(p, bind_pad_inputs(ACT_TILT_RIGHT)) - amount(p, bind_pad_inputs(ACT_TILT_LEFT))) * INPUT_TILT_MAX) : 0;
    input_source_set(INPUT_PAD0 + (int)(p - PD), bind_pad(in) & INPUT_BUTTONS);      /* (the tilt goes by p->tilt) */
}
static pad_t *pad_of(int32_t which) { for (int i = 0; i < INPUT_MAX_PADS; i++) if (PD[i].used && PD[i].which == which) return &PD[i]; return NULL; }

/* a gamepad SDL has no layout for: a usual one, to be put right in Controls */
static void guess_mapping(int index) {
    char g[40], m[400]; const char *nm = p_JoystickNameForIndex(index);
    p_JoystickGetGUIDString(p_JoystickGetDeviceGUID(index), g, sizeof g);
    char name[48]; int n = 0;
    for (const char *c = nm ? nm : ""; *c && n < (int)sizeof name - 1; c++) if (*c != ',') name[n++] = *c;
    name[n] = 0;
    snprintf(m, sizeof m, "%s,%s,a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,back:b6,start:b7,leftx:a0,lefty:a1,"
             "dpup:h0.1,dpright:h0.2,dpdown:h0.4,dpleft:h0.8,platform:" SDL_PLATFORM ",", g, n ? name : "Gamepad");
    p_GameControllerAddMapping(m);
    rt_log("pads", "\"%s\" (%s): no known layout - guessing one (Options > Controls > Change Buttons, or gamecontrollerdb.txt)", name, g);
}
static uint64_t hash_text(uint64_t h, const char *s) { for (; s && *s; s++) h = (h ^ (uint8_t)*s) * 1099511628211ull; return h; }
static void added(int index) {
    int vid = p_JoystickGetDeviceVendor(index), pid = p_JoystickGetDeviceProduct(index), type = p_JoystickGetDeviceType(index);
    if (vid == VID_NINTENDO && (pid == PID_WIIMOTE || pid == PID_WIIMOTE_PLUS)) return;      /* (rt_plat_win.c's) */
    int32_t which = p_JoystickGetDeviceInstanceID(index);
    if (which < 0 || pad_of(which)) return;
    if (!p_IsGameController(index)) {
        if (type == JOY_WHEEL || type == JOY_FLIGHT_STICK || type == JOY_THROTTLE) return;
        guess_mapping(index);
        if (!p_IsGameController(index)) return;
    }
    int k = 0; while (k < INPUT_MAX_PADS && PD[k].used) k++;
    if (k == INPUT_MAX_PADS) { rt_log("pads", "more than %d controllers", INPUT_MAX_PADS); return; }
    void *gc = p_GameControllerOpen(index);
    if (!gc) { rt_log("pads", "can't open controller %d: %s", index, p_GetError()); return; }
    pad_t *p = &PD[k];
    char g[40]; p_JoystickGetGUIDString(p_JoystickGetDeviceGUID(index), g, sizeof g);
    uint64_t key = hash_text(hash_text(1469598103934665603ull, g), p_JoystickGetSerial(p_GameControllerGetJoystick(gc)));
    for (int i = 0; i < INPUT_MAX_PADS; i++) if (PD[i].used && PD[i].key == key) { key++; i = -1; }   /* (two alike without serial numbers) */
    const char *nm = p_GameControllerNameForIndex(index);
    input_source_reset(INPUT_PAD0 + k);
    lock();
    memset(p, 0, sizeof *p);
    p->gc = gc; p->which = which; p->key = key; p->type = p_GameControllerGetType(gc); p->player = p->want_player = -1;
    int alike = 1; for (int i = 0; i < INPUT_MAX_PADS; i++) if (PD[i].used && !strncmp(PD[i].name, nm && *nm ? nm : "Controller", strlen(nm && *nm ? nm : "Controller"))) alike++;
    snprintf(p->name, sizeof p->name, alike > 1 ? "%.40s %d" : "%.40s", nm && *nm ? nm : "Controller", alike);
    p->used = 1;
    unlock();
    rt_log("pads", "connected: %s (%04X:%04X)", p->name, vid, pid);
}
static void removed(int32_t which) {
    pad_t *p = pad_of(which); if (!p) return;
    rt_log("pads", "disconnected: %s", p->name);
    lock(); p->used = 0; unlock();
    input_source_set(INPUT_PAD0 + (int)(p - PD), 0);
    p_GameControllerClose(p->gc);
}
static void outputs(pad_t *p) {                          /* the player's light, rumble */
    if (p->want_player != p->player) { p->player = p->want_player; p_GameControllerSetPlayerIndex(p->gc, p->player); }
    int r = p->rumble && rumble_on; uint64_t now = rt_now_ns();
    if (r != p->rumbling || (r && now - p->rumble_t > (RUMBLE_MS / 2) * 1000000ull)) {
        p->rumbling = r; p->rumble_t = now;
        p_GameControllerRumble(p->gc, r ? 0x8000 : 0, r ? 0x8000 : 0, r ? RUMBLE_MS : 0);
    }
}

/* ---- testing: virtual controllers ---- */
static int fake_n, fake_id[INPUT_MAX_PADS]; static const char *fake_script;
static void fake_start(void *l) {
    const char *e = getenv("RT_FAKE_PAD"); if (!e) return;
    const char *at = getenv("RT_FAKE_PAD_AT"); if (at && (long)g_frames_presented < atol(at)) return;
    static int done; if (done) return; done = 1;
#define S(n) *(void **)&p_##n = lib_sym(l, "SDL_" #n);
    S(JoystickAttachVirtual) S(JoystickDetachVirtual) S(JoystickFromInstanceID) S(JoystickSetVirtualButton) S(JoystickSetVirtualAxis)
#undef S
    if (!p_JoystickAttachVirtual) { rt_log("pads", "RT_FAKE_PAD: this SDL has no virtual joysticks"); return; }
    fake_script = getenv("RT_FAKE_PAD_SCRIPT");
    for (fake_n = 0; fake_n < atoi(e) && fake_n < INPUT_MAX_PADS; fake_n++) {
        int i = p_JoystickAttachVirtual(1 /* a gamepad */, AXES, PAD_TOUCHPAD + 1, 0);
        fake_id[fake_n] = i < 0 ? -1 : p_JoystickGetDeviceInstanceID(i);
    }
}
static void fake_update(void) {
    static const struct { int pad, axis, v; } A[] = {
        {PAD_L2, 4, 100}, {PAD_R2, 5, 100}, {PAD_LS_UP, 1, -100}, {PAD_LS_DOWN, 1, 100}, {PAD_LS_LEFT, 0, -100}, {PAD_LS_RIGHT, 0, 100},
        {PAD_RS_UP, 3, -100}, {PAD_RS_DOWN, 3, 100}, {PAD_RS_LEFT, 2, -100}, {PAD_RS_RIGHT, 2, 100} };
    const char *gone = getenv("RT_FAKE_PAD_GONE");
    long who, at, input, frames, pct;
    for (const char *p = gone; p && sscanf(p, "%ld:%ld", &who, &at) == 2; p = strchr(p, ',') ? strchr(p, ',') + 1 : "")
        if (who >= 0 && who < fake_n && fake_id[who] >= 0 && (long)g_frames_presented >= at) {
            for (int i = 0; i < p_NumJoysticks(); i++) if (p_JoystickGetDeviceInstanceID(i) == fake_id[who]) { p_JoystickDetachVirtual(i); break; }
            fake_id[who] = -1; }
    for (int k = 0; k < fake_n; k++) {
        void *j = fake_id[k] >= 0 ? p_JoystickFromInstanceID(fake_id[k]) : NULL; if (!j) continue;
        uint32_t held = 0; int ax[AXES] = {0, 0, 0, 0, -100, -100};
        for (const char *p = fake_script; p && *p; p = strchr(p, ',') ? strchr(p, ',') + 1 : "") {
            pct = 100; if (sscanf(p, "%ld:%ld:%ld:%ld:%ld", &who, &at, &input, &frames, &pct) < 4) break;
            if (who != k || (long)g_frames_presented < at || (long)g_frames_presented >= at + frames) continue;
            if (input <= PAD_TOUCHPAD) held |= 1u << input;
            for (size_t i = 0; i < sizeof A / sizeof *A; i++) if (A[i].pad == input) ax[A[i].axis] = (int)(A[i].v * pct / 100);
        }
        for (int b = 0; b <= PAD_TOUCHPAD; b++) p_JoystickSetVirtualButton(j, b, held >> b & 1);
        for (int a = 0; a < AXES; a++) p_JoystickSetVirtualAxis(j, a, (int16_t)(ax[a] * AXIS_MAX / 100));
    }
}

/* ---- the thread ---- */
static int sdl_load(void **lib) {
    void *l = *lib = lib_open();
    if (!l) { rt_log("pads", "no controllers: " SDL_LIB " isn't there"); return 0; }
#define X(r, n, a) if (!(*(void **)&p_##n = lib_sym(l, "SDL_" #n))) { rt_log("pads", "no controllers: " SDL_LIB " is too old (no SDL_" #n ")"); return 0; }
    SDL_FUNCS(X)
#undef X
    p_SetMainReady();
    static const char *const hints[][2] = {
        {"SDL_NO_SIGNAL_HANDLERS", "1"},                 /* (Ctrl+C is the game's) */
        {"SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS", "1"},   /* (SDL has no window here: pad_changed looks at ours) */
        {"SDL_JOYSTICK_THREAD", "1"},                    /* (plugging in and out noticed without a window's messages) */
        {"SDL_JOYSTICK_RAWINPUT", "0"}, {"SDL_JOYSTICK_WGI", "0"},   /* (Xbox pads by XInput: the others want a focused SDL window) */
        {"SDL_JOYSTICK_HIDAPI_WII", "0"},                /* Wii Remotes are rt_plat_win.c's */
        {"SDL_JOYSTICK_HIDAPI_PS4_RUMBLE", "1"}, {"SDL_JOYSTICK_HIDAPI_PS5_RUMBLE", "1"},   /* (over Bluetooth too) */
        {"SDL_GAMECONTROLLER_USE_BUTTON_LABELS", "0"},   /* buttons by place, not by letter: jump is the lowest one everywhere */
    };
    for (size_t i = 0; i < sizeof hints / sizeof *hints; i++) p_SetHint(hints[i][0], hints[i][1]);
    if (p_Init(SDL_INIT_GAMECONTROLLER_) < 0) { rt_log("pads", "no controllers: SDL: %s", p_GetError()); return 0; }
    char db[1200]; snprintf(db, sizeof db, "%s/gamecontrollerdb.txt", g_root);   /* more layouts, if the player has the file */
    void *rw = p_RWFromFile(db, "rb");
    if (rw) rt_log("pads", "gamecontrollerdb.txt: %d layouts", p_GameControllerAddMappingsFromRW(rw, 1));
    return 1;
}
static void pads_main(void *unused) {
    (void)unused; void *lib;
    if (!sdl_load(&lib)) return;
    plat_thread_urgent();
    rt_log("pads", "controllers: SDL2, on a thread of its own");
    on = 1;
    int focused = 1;
    for (;;) {
        sdl_event e; pad_t *p; int n = 0;
        fake_start(lib); if (fake_n) fake_update();
        while (p_PollEvent(&e)) switch (e.type) {
        case EV_JOY_ADDED: added(e.device.which); break;     /* (EV_ADDED only comes for known layouts) */
        case EV_REMOVED: removed(e.device.which); break;
        case EV_AXIS: if ((p = pad_of(e.axis.which)) && e.axis.axis < AXES) { p->ax[e.axis.axis] = e.axis.value; pad_changed(p); } break;
        case EV_DOWN: case EV_UP:
            if ((p = pad_of(e.button.which)) && e.button.button <= PAD_TOUCHPAD) {
                if (e.type == EV_DOWN) p->btn |= 1u << e.button.button; else p->btn &= ~(1u << e.button.button);
                pad_changed(p); }
            break;
        }
        int f = in_background || plat_window_focused(), refocus = f != focused; focused = f;
        for (int i = 0; i < INPUT_MAX_PADS; i++) if (PD[i].used) { n++; outputs(&PD[i]); if (refocus) pad_changed(&PD[i]); }
        plat_thread_sleep_us(n || fake_n ? POLL_US : POLL_IDLE_US);
    }
}
void pads_start(void) {                                  /* (at start, on the game thread) */
    bind_load();
    if (plat_hidden()) return;                           /* (a test run on the user's PC: tools/ab_local) */
    if (!rt_setting("controllers", 1)) { rt_log("pads", "controllers: off (settings.ini controllers = 0)"); return; }
    deadzone = rt_setting("controller_deadzone", 45); if (deadzone < 5) deadzone = 5; if (deadzone > 95) deadzone = 95;
    in_background = rt_setting("controller_background", 0); rumble_on = rt_setting("controller_rumble", 1);
    plat_thread_start(pads_main, NULL);
}

/* ---- for rt_remotes.c and the Controls screen (game thread) ---- */
int pads_list(pad_info *out, int max) {
    int n = 0;
    lock();
    for (int i = 0; i < INPUT_MAX_PADS && n < max; i++) if (PD[i].used) {
        out[n].source = INPUT_PAD0 + i; out[n].id = PD[i].which; out[n].key = PD[i].key; snprintf(out[n].name, sizeof out[n].name, "%s", PD[i].name); n++; }
    unlock();
    return n;
}
static pad_t *of_source(int s) { return s >= INPUT_PAD0 && s < INPUT_PAD0 + INPUT_MAX_PADS && PD[s - INPUT_PAD0].used ? &PD[s - INPUT_PAD0] : NULL; }
int  pads_tilt(int source) { pad_t *p = of_source(source); return p ? p->tilt : 0; }
void pads_set_player(int source, int player) { pad_t *p = of_source(source); if (p) p->want_player = player; }
void pads_rumble(int source, int r) { pad_t *p = of_source(source); if (p) p->rumble = r; }
int  pads_on(void) { return on; }
const char *pads_input_name(int i) {                     /* as printed on the controller used last */
    static const char *const xbox[PAD_INPUTS] = {"A", "B", "X", "Y", "View", "Xbox", "Menu", "L3", "R3", "LB", "RB", "D-pad up", "D-pad down", "D-pad left", "D-pad right",
        "Share", "Paddle 1", "Paddle 2", "Paddle 3", "Paddle 4", "Touchpad", "LT", "RT", "L-stick up", "L-stick down", "L-stick left", "L-stick right",
        "R-stick up", "R-stick down", "R-stick left", "R-stick right"};
    static const char *const ps[] = {"Cross", "Circle", "Square", "Triangle", "Share", "PS", "Options", "L3", "R3", "L1", "R1"};
    static const char *const sw[] = {"B", "A", "Y", "X", "-", "HOME", "+", "L3", "R3", "L", "R"};
    if (i < 0 || i >= PAD_INPUTS) return "?";
    int t = menu_type, is_ps = t == GC_PS3 || t == GC_PS4 || t == GC_PS5, is_sw = t == GC_SWITCH_PRO || (t >= GC_JOYCON_FIRST && t <= GC_JOYCON_LAST);
    if (is_ps) { if (i <= PAD_R1) return ps[i]; if (i == PAD_L2) return "L2"; if (i == PAD_R2) return "R2"; if (i == PAD_MISC) return "Mute"; }
    if (is_sw) { if (i <= PAD_R1) return sw[i]; if (i == PAD_L2) return "ZL"; if (i == PAD_R2) return "ZR"; if (i == PAD_MISC) return "Capture"; }
    return xbox[i];
}
