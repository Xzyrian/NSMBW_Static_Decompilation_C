/* rt_plat_win.c - Windows platform: Win32 window (GDI blit), fibers, keyboard. */
#include "rt.h"
#include "rt_mods.h"
#include "rt_gx.h"
#include "rt_perf.h"
#include "rt_threads.h"
#include <windows.h>

/* Laptops with two GPUs (Intel/AMD integrated + NVIDIA/AMD dedicated) run programs on the weak
   integrated GPU unless the exe asks for the fast one. The drivers look for these two exported
   variables in the .exe (NVIDIA Optimus / AMD PowerXpress) - the same thing Dolphin and most
   games do. Without them the game "doesn't use the GPU" on those machines. */
__declspec(dllexport) DWORD NvOptimusEnablement = 1;
__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;

static HWND hwnd;
static BITMAPINFO bmi;
static const uint32_t *frame_px; static int frame_w = 640, frame_h = 456;
static volatile int quit_requested;
/* typed characters, for text fields (none use them now; the window thread adds, the game thread takes) */
static volatile int text_q[64], text_h, text_t;
static void text_push(int c) { if (text_h - text_t < 64) text_q[text_h++ % 64] = c; }
int plat_text_char(void) { return text_t != text_h ? text_q[text_t++ % 64] : 0; }
static HDC gl_dc; static int gl_window;      /* GL renders straight into the game window */

/* (guest thread fibers: rt_state.c) */

/* ---- window modes: fixed-size window (settings window_width/height, fixed_window_size) and
   borderless fullscreen (settings fullscreen; F11 or Alt+Enter toggles, Esc leaves it) ---- */
/* the pointer: hidden in fullscreen unless a mod wants it. ShowCursor counts, and belongs to the window's thread */
static int cursor_wanted, cursor_shown = 1;
static void cursor_update(int full) { int on = !full || cursor_wanted; if (on != cursor_shown) { cursor_shown = on; ShowCursor(on); } }
static int fullscreen; static RECT saved_rect; static LONG saved_style;
static DWORD window_style(void) { return rt_setting("fixed_window_size", 1) ? (WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX)) : WS_OVERLAPPEDWINDOW; }
static void set_fullscreen(int on) {
    if (on == fullscreen || !hwnd) return;
    if (on) {
        GetWindowRect(hwnd, &saved_rect); saved_style = GetWindowLongA(hwnd, GWL_STYLE);
        MONITORINFO mi; mi.cbSize = sizeof mi; GetMonitorInfoA(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi);
        SetWindowLongA(hwnd, GWL_STYLE, (saved_style & ~WS_OVERLAPPEDWINDOW) | WS_POPUP);
        SetWindowPos(hwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
        cursor_update(1);
    } else {
        SetWindowLongA(hwnd, GWL_STYLE, saved_style);
        SetWindowPos(hwnd, NULL, saved_rect.left, saved_rect.top, saved_rect.right - saved_rect.left, saved_rect.bottom - saved_rect.top, SWP_FRAMECHANGED | SWP_NOZORDER | SWP_SHOWWINDOW);
        cursor_update(0);
    }
    fullscreen = on;
}
/* live changes from the in-game options menu: made by the window's own thread (window_thread) -
   the cursor shown / hidden is that thread's - which the game thread asks with SendMessage (it
   answers in Windows' move / size loop too, and never waits for the game thread) */
#define WM_APP_FULLSCREEN (WM_APP + 1)               /* wParam: on */
#define WM_APP_WINDOW     (WM_APP + 2)               /* wParam: fixed, lParam: width, height */
#define WM_APP_CURSOR     (WM_APP + 3)               /* wParam: a mod wants the pointer */
static DWORD win_tid;                                /* the thread the window belongs to */
static int on_window_thread(void) { return !hwnd || GetCurrentThreadId() == win_tid; }
static void set_window(int w, int h, int fixed);
void plat_set_fullscreen(int on) { if (on_window_thread()) set_fullscreen(on); else SendMessageA(hwnd, WM_APP_FULLSCREEN, (WPARAM)on, 0); }
int plat_get_fullscreen(void) { return fullscreen; }
void plat_set_window(int w, int h, int fixed) {
    if (on_window_thread()) set_window(w, h, fixed); else SendMessageA(hwnd, WM_APP_WINDOW, (WPARAM)fixed, MAKELPARAM(w, h));
}
static void set_window(int w, int h, int fixed) {
    if (!hwnd) return;
    LONG st = (GetWindowLongA(hwnd, GWL_STYLE) & ~WS_OVERLAPPEDWINDOW) | (fixed ? (WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX)) : WS_OVERLAPPEDWINDOW);
    if (fullscreen) { saved_style = st; RECT r = {0, 0, w, h}; AdjustWindowRect(&r, st, FALSE);
                      saved_rect.right = saved_rect.left + (r.right - r.left); saved_rect.bottom = saved_rect.top + (r.bottom - r.top); return; }
    SetWindowLongA(hwnd, GWL_STYLE, st);
    RECT r = {0, 0, w, h}; AdjustWindowRect(&r, st, FALSE);
    SetWindowPos(hwnd, NULL, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
}
/* "Auto" (window_width / window_height = 0), at startup and in the Options menu alike: one size down
   from the largest of the Options menu's sizes whose window (with its frame) fits the work area, so
   it doesn't fill the screen; the smallest if none fits. The player can pick another in Options. */
void plat_auto_window(int *w, int *h) {
    static const int s43[5][2] = {{1920, 1440}, {1600, 1200}, {1280, 960}, {960, 720}, {640, 480}};
    static const int s169[5][2] = {{2560, 1440}, {1920, 1080}, {1600, 900}, {1280, 720}, {854, 480}};
    const int (*sizes)[2] = rt_widescreen() ? s169 : s43;
    RECT wa; SystemParametersInfoA(SPI_GETWORKAREA, 0, &wa, 0);
    if (hwnd) { MONITORINFO mi; mi.cbSize = sizeof mi;                 /* (the window's monitor, once there is one) */
                if (GetMonitorInfoA(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi)) wa = mi.rcWork; }
    int i = 0;
    for (; i < 4; i++) { RECT t = {0, 0, sizes[i][0], sizes[i][1]}; AdjustWindowRect(&t, window_style(), FALSE);
                         if (t.right - t.left <= wa.right - wa.left && t.bottom - t.top <= wa.bottom - wa.top) break; }
    if (i < 4) i++;                                                       /* one size down */
    *w = sizes[i][0]; *h = sizes[i][1];
}
/* where the 4:3 (or 16:9) picture goes inside the client area: the largest that fits, black bars
   around it if the shapes differ */
static void picture_rect(int cw, int ch, int *x, int *y, int *w, int *h) {
    int ax = rt_widescreen() ? 16 : 4, ay = rt_widescreen() ? 9 : 3;
    int pw = cw, ph = cw * ay / ax;
    if (ph > ch) { ph = ch; pw = ch * ax / ay; }
    *x = (cw - pw) / 2; *y = (ch - ph) / 2; *w = pw; *h = ph;
}

/* ------------------------------------------------------------------ the mouse, for mods (rt_mods.c)
 * The window's messages leave it here; whoever wants it (any thread) works out where on the picture it is. */
int plat_window_focused(void) { return hwnd && GetForegroundWindow() == hwnd; }
static volatile LONG mouse_x, mouse_y, mouse_down, mouse_presses[3], mouse_wheel; static int wheel_part;
static void mouse_at(LPARAM lp) { mouse_x = (short)LOWORD(lp); mouse_y = (short)HIWORD(lp); }
static void mouse_button(int b, int down, LPARAM lp) {
    mouse_at(lp);
    if (down) { if (!mouse_down) SetCapture(hwnd); InterlockedOr(&mouse_down, 1 << b); InterlockedIncrement(&mouse_presses[b]); }
    else { InterlockedAnd(&mouse_down, ~(1 << b)); if (!mouse_down) ReleaseCapture(); }
}
static void mouse_turned(int d) { wheel_part += d; int n = wheel_part / WHEEL_DELTA; wheel_part -= n * WHEEL_DELTA; if (n) InterlockedExchangeAdd(&mouse_wheel, n); }
void plat_mouse(plat_mouse_state *o) {
    memset(o, 0, sizeof *o); if (!hwnd) return;
    RECT rc; GetClientRect(hwnd, &rc); int x, y, w, h; picture_rect(rc.right, rc.bottom, &x, &y, &w, &h);
    if (w < 1 || h < 1) return;
    float side = rt_widescreen() ? 320.0f / 3 : 0;
    o->x = ((float)mouse_x + 0.5f - (float)x) / (float)w * (640 + 2 * side) - side; o->y = ((float)mouse_y + 0.5f - (float)y) / (float)h * 480;
    o->inside = plat_window_focused() && o->x >= -side && o->x < 640 + side && o->y >= 0 && o->y < 480;
    o->down = (uint32_t)mouse_down; o->wheel = mouse_wheel;
    for (int b = 0; b < 3; b++) o->presses[b] = (uint32_t)mouse_presses[b];
}
void plat_mouse_show(int on) { if (hwnd) PostMessageA(hwnd, WM_APP_CURSOR, (WPARAM)on, 0); }

/* ------------------------------------------------------------------ the keyboard
 * Windows' raw input, on a thread of its own (highest priority, it only waits for keys): a key
 * reaches rt_input.c the moment it goes down or up, with that time, whatever the game thread is
 * doing. The window's own key messages (WM_KEYDOWN / WM_KEYUP, handled on the window's thread) come
 * with that thread's timing: a stall inside Windows' message handling (1.5 s in a user's log,
 * 2026-12-15) held every key back. They still do F11, Esc and typed text, and take over the
 * buttons when raw input isn't there (settings.ini raw_input = 0, or it never delivers a key).
 * Only while the game's window is in front; losing the focus lets go of everything - the key
 * releases go to another window then. rt_bind.c says what a key does. */
#define RAW_USAGE_PAGE_GENERIC 1
#define RAW_USAGE_KEYBOARD     6
#define VK_NONE_FAKE           0xFF                  /* (raw input: part of an escaped sequence, not a key) */
#define RAW_MISSING_KEYS       4                     /* key messages with no raw key at all: raw input doesn't work here */
#define KEY_WAS_DOWN           (1l << 30)            /* WM_KEYDOWN lParam: an auto-repeat */
static volatile LONG raw_on, raw_keys;               /* raw input does the buttons; keys it has delivered */
static int msg_keys;
static LRESULT CALLBACK raw_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_INPUT) {
        RAWINPUT ri; UINT n = sizeof ri;
        if (GetRawInputData((HRAWINPUT)lp, RID_INPUT, &ri, &n, sizeof ri.header) != (UINT)-1 && ri.header.dwType == RIM_TYPEKEYBOARD && ri.data.keyboard.VKey != VK_NONE_FAKE) {
            int vk = ri.data.keyboard.VKey, down = !(ri.data.keyboard.Flags & RI_KEY_BREAK);
            if (!down || (plat_window_focused() && !(GetAsyncKeyState(VK_MENU) & 0x8000))) {   /* (Alt+key: a window command) */
                InterlockedIncrement(&raw_keys);
                if (raw_on) bind_key_event(vk, down, rt_now_ns());
            }
        }
    }
    return DefWindowProcA(h, msg, wp, lp);            /* (WM_INPUT too: it frees the report) */
}
void plat_prof_thread(const char *name);
static DWORD WINAPI raw_thread(LPVOID unused) {
    plat_prof_thread("keyboard");
    (void)unused;
    plat_thread_urgent();
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = raw_proc; wc.hInstance = GetModuleHandleA(NULL); wc.lpszClassName = "nsmbw_input";
    RegisterClassA(&wc);
    HWND w = CreateWindowA("nsmbw_input", "input", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, wc.hInstance, NULL);
    RAWINPUTDEVICE d = {RAW_USAGE_PAGE_GENERIC, RAW_USAGE_KEYBOARD, RIDEV_INPUTSINK, w};   /* (INPUTSINK: the target isn't the focused window) */
    if (!w || !RegisterRawInputDevices(&d, 1, sizeof d)) {
        rt_log("win", "keyboard: no raw input (error %lu) - the window's key messages instead", GetLastError());
        return 0;
    }
    InterlockedExchange(&raw_on, 1);
    rt_log("win", "keyboard: raw input on its own thread");
    MSG m;
    while (GetMessageA(&m, NULL, 0, 0) > 0) DispatchMessageA(&m);
    return 0;
}
static void keyboard_start(void) {
    bind_load();
    if (plat_hidden()) return;
    if (!rt_setting("raw_input", 1)) { rt_log("win", "keyboard: the window's key messages (raw_input = 0)"); return; }
    CreateThread(NULL, 0, raw_thread, NULL, 0, NULL);
}
/* a key message of the window (the window's thread) */
static void key_message(int vk, int down, int repeat) {
    if (raw_on) {
        if (!down || repeat || raw_keys || ++msg_keys < RAW_MISSING_KEYS) return;
        InterlockedExchange(&raw_on, 0);
        rt_log("win", "keyboard: raw input delivers nothing here - the window's key messages instead");
    }
    if (repeat) return;
    bind_key_event(vk, down, rt_now_ns() - (uint64_t)(GetTickCount() - (DWORD)GetMessageTime()) * 1000000ull);
}

static void wm_shutdown(void);                          /* (below: the Wii Remotes off) */
static BOOL WINAPI console_ctrl(DWORD ev);
static void wm_shutdown_at_exit(void);
static LRESULT CALLBACK wndproc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_APP_FULLSCREEN: set_fullscreen((int)wp); return 0;
    case WM_APP_WINDOW: set_window(LOWORD(lp), HIWORD(lp), (int)wp); return 0;
    case WM_APP_CURSOR: cursor_wanted = (int)wp; cursor_update(fullscreen); return 0;
    case WM_MOUSEMOVE: mouse_at(lp); break;
    case WM_LBUTTONDOWN: mouse_button(0, 1, lp); return 0;
    case WM_LBUTTONUP: mouse_button(0, 0, lp); return 0;
    case WM_RBUTTONDOWN: mouse_button(1, 1, lp); return 0;
    case WM_RBUTTONUP: mouse_button(1, 0, lp); return 0;
    case WM_MBUTTONDOWN: mouse_button(2, 1, lp); return 0;
    case WM_MBUTTONUP: mouse_button(2, 0, lp); return 0;
    case WM_CAPTURECHANGED: InterlockedExchange(&mouse_down, 0); break;      /* (taken away: nothing is held any more) */
    case WM_MOUSEWHEEL: mouse_turned((short)HIWORD(wp)); return 0;
    case WM_CLOSE: quit_requested = 1; return 0;                        /* (the X, Alt+F4: the game thread's plat_pump closes the game - the window stays until then: the render thread draws into it) */
    case WM_DESTROY: PostQuitMessage(0); return 0;
    case WM_QUERYENDSESSION: return TRUE;
    case WM_ENDSESSION: if (wp) { rt_log("win", "closing: Windows is logging off / shutting down"); wm_shutdown(); } return 0;   /* (the process ends after this) */
    case WM_SYSKEYDOWN: if (wp == VK_RETURN) { set_fullscreen(!fullscreen); return 0; } break;   /* Alt+Enter */
    case WM_SYSCHAR: if (wp == '\r') return 0; break;                                            /* (no beep) */
    case WM_CHAR: text_push((int)wp); return 0;                                                   /* (typed text: plat_text_char) */
    case WM_KEYDOWN:
        if (wp == VK_F11) { set_fullscreen(!fullscreen); return 0; }
        if (wp == VK_F1) { if (!(lp & KEY_WAS_DOWN)) menu_options_key(); return 0; }   /* the Options menu (rt_menu.c) */
        if (wp == VK_ESCAPE) { if (fullscreen) set_fullscreen(0); return 0; }   /* (Esc no longer quits) */
        key_message((int)wp, 1, (lp & KEY_WAS_DOWN) != 0); return 0;
    case WM_KEYUP: key_message((int)wp, 0, 0); return 0;
    case WM_SYSKEYUP: key_message((int)wp, 0, 0); break;          /* (let go with Alt down) */
    case WM_KILLFOCUS: bind_keys_release(); return 0;
    case WM_ACTIVATEAPP: if (!wp) bind_keys_release(); break;
    case WM_ERASEBKGND: if (gl_window) return 1; break;
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps);
        if (frame_px) {
            RECT rc; GetClientRect(h, &rc);
            int x, y, w, hh; picture_rect(rc.right, rc.bottom, &x, &y, &w, &hh);
            if (w != rc.right || hh != rc.bottom) FillRect(dc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
            bmi.bmiHeader.biWidth = frame_w; bmi.bmiHeader.biHeight = -frame_h;
            SetStretchBltMode(dc, COLORONCOLOR);
            StretchDIBits(dc, x, y, w, hh, 0, 0, frame_w, frame_h, frame_px, &bmi, DIB_RGB_COLORS, SRCCOPY);
        }
        EndPaint(h, &ps);
        return 0;
    }
    }
    return DefWindowProcA(h, msg, wp, lp);
}


/* ------------------------------------------------------------------ sampling profiler
 * A helper thread samples the game thread, the render thread, the audio thread and the input
 * threads (each on its own: plat_prof_thread) several hundred times a second (suspend, read RIP,
 * resume) and counts where each is: the innermost frame inside nsmbw.exe (frames in Windows / driver DLLs are
 * unwound and counted at their caller in the exe) plus its caller. Written to nsmbw_profile.txt
 * every 20 s and at exit. On with "profile = 1" in settings.ini (or NSMBW_PROFILE=1).
 *
 * The file reads on its own (no matching exe needed): a header (version, samples, slow frames),
 * then the time by function - game functions by address and name (the function table read
 * backwards: rt_guest_of_host), runtime functions by name where known, else by image offset -
 * - by the names in game\nsmbw.syms when it belongs to this exe (build.py makes it from the PDB) -
 * for all frames and separately for SLOW frames only: the samples of each game frame (between
 * two GXCopyDisp) are held back until the frame ends and also counted in the slow table when it
 * took over PROF_SLOW_NS. Then the raw "count leaf caller in_dll" lines as before.
 * The samples are taken at random moments. Until 0.1.108 the sampler slept 1 ms at a time, and
 * Windows wakes everything that waits for a timer at the same tick: it looked right when the game
 * thread had just woken too, so what runs then (the remotes, audio, the clock) counted several
 * times over and the idle time far too little (84 % idle measured on the clock, 58 % in the profile).
 * Each slow frame is also listed on its own, with what the game thread ran in it.
 * The sampler thread runs at time-critical priority: descheduled while the game thread is
 * suspended, it would stall the game for a scheduler slice (~15 ms) - a hitch of its own. */
#define PROF_N 65536
#define PROF_SLOW_NS 20000000ull                   /* a game frame longer than this is "slow" */
#define PROF_FRAME_MAX 1024                        /* samples held per frame (1 s at 1 kHz) */
#define PROF_TOP 60                                /* functions listed per table */
typedef struct { uint32_t leaf, caller; uint32_t ext, count; } prof_ent;
#define PROF_THREADS_MAX 8
#define PROF_TICK_NS 1000000ull                    /* Windows' timer tick at timeBeginPeriod(1): the random part of a pause covers it */
#define PROF_LIST_MAX 300                          /* slow frames listed */
#define PROF_LIST_TOP 8                            /* ... with this many functions each */
typedef struct {                                   /* a sampled thread */
    const char *name; HANDLE h; NT_TIB *tib;       /* (its TEB: the stack's bounds) */
    prof_ent *all, *slow; uint64_t samples, slow_samples, lost, unwind_off;
    prof_ent held[PROF_FRAME_MAX]; int nheld;      /* this frame's samples */
} prof_thr;
static prof_thr *prof_t[PROF_THREADS_MAX]; static volatile LONG prof_nt;   /* [0]: the game thread */
static volatile LONG prof_lock;
static uint64_t prof_slow_frames, prof_frames;
static int prof_on; static uintptr_t img_base, img_end;
static int in_image(DWORD64 a) { return a >= img_base && a < img_end; }
/* clang (-march=x86_64_v3) ends its frame-pointer functions with "pop rbp; vzeroupper; ret" (or
   jmp, a tail call): 12,257 of them in 0.1.102. Windows' unwinder knows an epilogue only as pops
   followed by ret / jmp, so at that vzeroupper it takes the function as still in its body and
   rebuilds the frame from rbp - which pop rbp has already made the caller's. Its reads then go to
   the caller's rbp + this function's save offsets: past the top of a fiber's stack (the arena
   above it is reserved, not committed) they crashed the sampler, and so the game (2026-12-12,
   HANDOFF_fix-profiler-crash.md); elsewhere they gave a wrong caller. At that instruction the
   frame is gone and the return address is at rsp. */
#define X86_VZEROUPPER_0 0xC5
#define X86_VZEROUPPER_1 0xF8
#define X86_VZEROUPPER_2 0x77
#define X86_VZEROUPPER_LEN 3
#define X86_RET          0xC3
#define X86_JMP_REL32    0xE9
#define X86_JMP_REL8     0xEB
static int prof_at_return(DWORD64 rip, DWORD64 ib, const RUNTIME_FUNCTION *rf) {
    const uint8_t *p = (const uint8_t *)rip;
    if (p[0] != X86_VZEROUPPER_0 || p[1] != X86_VZEROUPPER_1 || p[2] != X86_VZEROUPPER_2) return 0;
    const uint8_t *j = p + X86_VZEROUPPER_LEN;
    DWORD64 target;
    if (j[0] == X86_RET) return 1;
    if (j[0] == X86_JMP_REL32) { int32_t d; memcpy(&d, j + 1, sizeof d); target = (DWORD64)(j + 5) + (DWORD64)(int64_t)d; }
    else if (j[0] == X86_JMP_REL8) target = (DWORD64)(j + 2) + (DWORD64)(int64_t)(int8_t)j[1];
    else return 0;
    return target < ib + rf->BeginAddress || target >= ib + rf->EndAddress;   /* a jump out: a tail call */
}
/* The sampler reads the suspended thread's stack (RtlVirtualUnwind, and *rsp for a function
   with no unwind entry) from the registers GetThreadContext gave it. Under Wine with an x86
   emulator (an Android phone, 2026-12-13, HANDOFF_fix-profiler-stack-bounds.md) those can be
   nonsense - it unwound from a frame near address 0 and crashed. So every unwind step first
   checks that the stack pointer, and the frame register when the function's body uses one,
   are inside the thread's stack: StackLimit .. StackBase of its TEB, which rt_state.c's
   tib_set keeps on the running fiber. Outside it, the sample keeps what it has so far. */
#define UNWIND_INFO_PROLOG_SIZE 1                  /* UNWIND_INFO: byte 1 = SizeOfProlog */
#define UNWIND_INFO_FRAME       3                  /* byte 3 = FrameRegister (low 4 bits) | FrameOffset */
#define UNWIND_FRAME_REG_MASK   0x0F
#define RUNTIME_FUNCTION_INDIRECT 1               /* UnwindData pointing to another entry, not to UNWIND_INFO */
#define PROF_STACK_SLACK        8                  /* a read at rsp needs 8 bytes below the top */
static int prof_on_stack(const NT_TIB *tib, DWORD64 a) {
    DWORD64 lo = (DWORD64)tib->StackLimit, hi = (DWORD64)tib->StackBase;
    return a >= lo && a + PROF_STACK_SLACK <= hi;
}
static int prof_can_unwind(const NT_TIB *tib, const CONTEXT *c, DWORD64 ib, const RUNTIME_FUNCTION *rf) {
    if (!prof_on_stack(tib, c->Rsp)) return 0;
    if (!rf || (rf->UnwindData & RUNTIME_FUNCTION_INDIRECT)) return 1;
    const uint8_t *ui = (const uint8_t *)(ib + rf->UnwindData);
    unsigned reg = ui[UNWIND_INFO_FRAME] & UNWIND_FRAME_REG_MASK;
    if (reg && c->Rip - (ib + rf->BeginAddress) >= ui[UNWIND_INFO_PROLOG_SIZE]) {
        const DWORD64 *gpr = &c->Rax;              /* CONTEXT: Rax Rcx Rdx Rbx Rsp Rbp Rsi Rdi R8..R15, the x64 register numbers */
        if (!prof_on_stack(tib, gpr[reg])) return 0;
    }
    return 1;
}
static int prof_add(prof_ent *t, uint32_t leaf, uint32_t caller, uint32_t ext) {     /* 0: no room */
    uint32_t h = (leaf * 2654435761u) ^ (caller * 40503u) ^ ext;
    for (int k = 0; k < 64; k++) {
        prof_ent *e = &t[(h + k) & (PROF_N - 1)];
        if (e->count && e->leaf == leaf && e->caller == caller && e->ext == ext) { e->count++; return 1; }
        if (!e->count) { e->leaf = leaf; e->caller = caller; e->ext = ext; e->count = 1; return 1; }
    }
    return 0;
}
/* a name for the function containing image offset rva (buf), and its start */
typedef struct { const void *fn; const char *name; } prof_known;
static const prof_known *prof_known_list(int *n) {
    static const prof_known k[] = {
        {(const void *)plat_idle_wait, "plat_idle_wait (idle: sleeping)"}, {(const void *)plat_yield, "plat_yield (idle)"},
        {(const void *)rt_now_ns, "rt_now_ns"}, {(const void *)rt_emu_ns, "rt_emu_ns"}, {(const void *)ppc_call_indirect, "ppc_call_indirect"},
        {(const void *)ppc_poll, "ppc_poll"}, {(const void *)hw_update, "hw_update"}, {(const void *)mmio_read, "mmio_read"},
        {(const void *)mmio_write, "mmio_write"}, {(const void *)plat_audio_push, "plat_audio_push"}, {(const void *)gx_fifo_write, "gx_fifo_write"},
        {(const void *)plat_present, "plat_present"}, {(const void *)gxt_sync, "gxt_sync (waiting for the render thread)"},
        {(const void *)gxt_frame_issued, "gxt_frame_issued (frame lag cap)"},
    };
    *n = (int)(sizeof k / sizeof *k); return k;
}
/* runtime function names: game\nsmbw.syms (build.py: tools/pdb_syms.py from the link's PDB),
   used only when its header names this exe (TimeDateStamp, entry point, SizeOfImage) */
static uint32_t *syms_rva; static char **syms_name; static int syms_n, syms_state;   /* state: 0 not loaded, 1 on, -1 none */
static void syms_load(void) {
    syms_state = -1;
    char p[1200]; snprintf(p, sizeof p, "%s/nsmbw.syms", g_root);
    FILE *f = fopen(p, "r"); if (!f) return;
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)img_base; IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(img_base + dos->e_lfanew);
    char line[512]; unsigned st = 0, en = 0, sz = 0;
    if (!fgets(line, sizeof line, f) || sscanf(line, "# nsmbw.syms %x %x %x", &st, &en, &sz) != 3 ||
        st != nt->FileHeader.TimeDateStamp || en != nt->OptionalHeader.AddressOfEntryPoint || sz != nt->OptionalHeader.SizeOfImage) {
        fclose(f); rt_log("profile", "nsmbw.syms is from another build: runtime functions by offset only"); return;
    }
    int cap = 0;
    while (fgets(line, sizeof line, f)) {
        unsigned r; char nm[400]; if (sscanf(line, "%x %399s", &r, nm) != 2) continue;
        if (syms_n == cap) { cap = cap ? cap * 2 : 65536; syms_rva = realloc(syms_rva, sizeof *syms_rva * cap); syms_name = realloc(syms_name, sizeof *syms_name * cap); }
        syms_rva[syms_n] = r; syms_name[syms_n] = _strdup(nm); syms_n++;
    }
    fclose(f); syms_state = 1;
}
static const char *syms_find(uint32_t rva) {            /* the name of the function starting at or below rva */
    if (!syms_state) syms_load();
    if (syms_state < 0 || !syms_n) return NULL;
    int lo = 0, hi = syms_n;
    while (lo < hi) { int m = (lo + hi) / 2; if (syms_rva[m] <= rva) lo = m + 1; else hi = m; }
    return lo ? syms_name[lo - 1] : NULL;
}
static uint32_t prof_func(uint32_t rva, char *buf, size_t n) {
    if (!rva) { snprintf(buf, n, "(outside nsmbw.exe)"); return 0; }
    DWORD64 ib; RUNTIME_FUNCTION *rf = RtlLookupFunctionEntry(img_base + rva, &ib, NULL);
    uint32_t start = rf ? rf->BeginAddress : rva;
    uint32_t g = rf ? rt_guest_of_host(img_base + start) : 0;
    if (g) { uint32_t off = 0; const char *nm = rt_func_name(g, &off); snprintf(buf, n, "game %08X %s", g, nm ? nm : "?"); return start; }
    int nk; const prof_known *k = prof_known_list(&nk);
    for (int i = 0; i < nk; i++) if ((uintptr_t)k[i].fn == img_base + start) { snprintf(buf, n, "runtime %s", k[i].name); return start; }
    const char *nm = syms_find(start);
    if (nm) { snprintf(buf, n, "runtime %s", nm); return start; }
    snprintf(buf, n, "runtime +%X", start); return start;
}
typedef struct { uint32_t start; uint32_t self, dll; char name[96]; } prof_fn;
static int prof_fn_cmp(const void *a, const void *b) { const prof_fn *x = a, *y = b; return (y->self > x->self) - (y->self < x->self); }
static int prof_sum(const prof_ent *t, int n, prof_fn *fns, int max) {   /* samples -> functions, the most first */
    int nf = 0;
    for (int i = 0; i < n; i++) if (t[i].count) {
        char nm[96]; uint32_t st = prof_func(t[i].leaf, nm, sizeof nm);
        int j; for (j = 0; j < nf && !(fns[j].start == st && !strcmp(fns[j].name, nm)); j++) {}
        if (j == nf) { if (nf == max) continue; fns[nf].start = st; fns[nf].self = fns[nf].dll = 0; snprintf(fns[nf].name, sizeof fns[nf].name, "%s", nm); nf++; }
        fns[j].self += t[i].count; if (t[i].ext) fns[j].dll += t[i].count;
    }
    qsort(fns, (size_t)nf, sizeof *fns, prof_fn_cmp);
    return nf;
}
static void prof_table(FILE *f, const char *thread, const prof_ent *t, uint64_t total, const char *title) {
    static prof_fn fns[8192]; int nf = prof_sum(t, PROF_N, fns, (int)(sizeof fns / sizeof *fns));
    fprintf(f, "#\n# %s thread, %s: %llu samples\n#   share  samples (in Windows/driver calls)  function\n", thread, title, (unsigned long long)total);
    for (int i = 0; i < nf && i < PROF_TOP; i++)
        fprintf(f, "# %6.2f%% %7u (%u)  %s\n", total ? 100.0 * fns[i].self / (double)total : 0.0, fns[i].self, fns[i].dll, fns[i].name);
}
static char *prof_list; static size_t prof_list_len; static int prof_listed;   /* the slow frames one by one (text) */
static void prof_write(void) {
    char p[1200]; snprintf(p, sizeof p, "%s/nsmbw_profile.txt", g_root);
    FILE *f = fopen(p, "w"); if (!f) return;
    while (InterlockedExchange(&prof_lock, 1)) Sleep(0);
    int nt = (int)prof_nt;
    fprintf(f, "# nsmbw %s profile, samples at random moments, %d threads\n", rt_version(), nt);
    fprintf(f, "# frames %llu, slow (over %llu ms) %llu\n", (unsigned long long)prof_frames, (unsigned long long)(PROF_SLOW_NS / 1000000), (unsigned long long)prof_slow_frames);
    for (int k = 0; k < nt; k++) { const prof_thr *t = prof_t[k];
        fprintf(f, "# %s thread: samples %llu lost %llu (callers not followed: %llu, registers off the stack), %llu in slow frames\n", t->name,
                (unsigned long long)t->samples, (unsigned long long)t->lost, (unsigned long long)t->unwind_off, (unsigned long long)t->slow_samples); }
    for (int k = 0; k < nt; k++) { const prof_thr *t = prof_t[k];
        prof_table(f, t->name, t->all, t->samples, "all frames, by function (time in a Windows or driver call counts at the function that made it)");
        if (t->slow_samples) prof_table(f, t->name, t->slow, t->slow_samples, "SLOW frames only, by function"); }
    if (prof_list_len) { fprintf(f, "#\n# the slow frames one by one (the first %d): the game thread's samples in each\n", PROF_LIST_MAX); fwrite(prof_list, 1, prof_list_len, f); }
    for (int k = 0; k < nt; k++) {
        fprintf(f, "#\n# raw, %s thread | columns: count leaf_offset caller_offset in_windows_dll\n", prof_t[k]->name);
        for (int i = 0; i < PROF_N; i++) { const prof_ent *e = &prof_t[k]->all[i]; if (e->count >= 2) fprintf(f, "%u %X %X %u\n", e->count, e->leaf, e->caller, e->ext); } }
    InterlockedExchange(&prof_lock, 0);
    fclose(f);
}
static void prof_list_frame(const prof_thr *t, uint64_t frame, double ms) {
    static prof_fn fns[PROF_FRAME_MAX]; char line[1024]; int n;
    if (prof_listed >= PROF_LIST_MAX) return;
    prof_listed++;
    n = snprintf(line, sizeof line, "# frame %llu, %.1f ms, %d samples:", (unsigned long long)frame, ms, t->nheld);
    int nf = prof_sum(t->held, t->nheld, fns, PROF_FRAME_MAX);
    for (int i = 0; i < nf && i < PROF_LIST_TOP && n < (int)sizeof line - 120; i++) n += snprintf(line + n, sizeof line - (size_t)n, "%s %u %s", i ? "," : "", fns[i].self, fns[i].name);
    char *g = realloc(prof_list, prof_list_len + (size_t)n + 2); if (!g) return;
    prof_list = g; memcpy(g + prof_list_len, line, (size_t)n); prof_list_len += (size_t)n; g[prof_list_len++] = '\n';
}
static void prof_sample(prof_thr *t) {
    if (SuspendThread(t->h) == (DWORD)-1) return;
    CONTEXT c; memset(&c, 0, sizeof c); c.ContextFlags = CONTEXT_FULL;
    if (!GetThreadContext(t->h, &c)) { ResumeThread(t->h); return; }
    uint32_t ext = 0;
    for (int i = 0; i < 32 && c.Rip && !in_image(c.Rip); i++) {     /* unwind out of system DLLs */
        ext = 1;
        DWORD64 ib; RUNTIME_FUNCTION *rf = RtlLookupFunctionEntry(c.Rip, &ib, NULL);
        if (!prof_can_unwind(t->tib, &c, ib, rf)) { c.Rip = 0; t->unwind_off++; break; }
        if (!rf) { c.Rip = *(DWORD64 *)c.Rsp; c.Rsp += 8; continue; }
        void *hd; DWORD64 ef; RtlVirtualUnwind(UNW_FLAG_NHANDLER, ib, c.Rip, rf, &c, &hd, &ef, NULL);
    }
    uint32_t leaf = in_image(c.Rip) ? (uint32_t)(c.Rip - img_base) : 0, caller = 0;
    if (leaf) {
        DWORD64 ib; RUNTIME_FUNCTION *rf = RtlLookupFunctionEntry(c.Rip, &ib, NULL);
        if (!prof_can_unwind(t->tib, &c, ib, rf)) { c.Rip = 0; t->unwind_off++; }
        else if (rf && !prof_at_return(c.Rip, ib, rf)) { void *hd; DWORD64 ef; RtlVirtualUnwind(UNW_FLAG_NHANDLER, ib, c.Rip, rf, &c, &hd, &ef, NULL); }
        else { c.Rip = *(DWORD64 *)c.Rsp; }
        if (in_image(c.Rip)) caller = (uint32_t)(c.Rip - img_base);
    }
    ResumeThread(t->h);
    while (InterlockedExchange(&prof_lock, 1)) Sleep(0);
    if (!prof_add(t->all, leaf, caller, ext)) t->lost++;
    t->samples++;
    InterlockedExchange(&prof_lock, 0);
    if (t->nheld < PROF_FRAME_MAX) t->held[t->nheld++] = (prof_ent){leaf, caller, ext, 1};
}
static DWORD WINAPI prof_main(LPVOID arg) {
    (void)arg;
    timeBeginPeriod(1);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    uint64_t last_write = GetTickCount64();
    uint64_t frame_seen = g_frames_presented, frame_t0 = rt_now_ns();
    uint32_t rnd = 2463534242u;
    for (;;) {
        Sleep(1);                                                /* ... until a tick, then on to a random moment before the next */
        rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5;
        uint64_t until = rt_now_ns() + (uint64_t)rnd * PROF_TICK_NS / 0xFFFFFFFFull;
        while (rt_now_ns() < until) __builtin_ia32_pause();
        uint64_t fr = g_frames_presented;
        int nt = (int)prof_nt;
        if (fr != frame_seen) {                                  /* a game frame ended: was it slow? */
            uint64_t now = rt_now_ns(); int slow = now - frame_t0 > PROF_SLOW_NS * (fr - frame_seen);
            while (InterlockedExchange(&prof_lock, 1)) Sleep(0);
            prof_frames += fr - frame_seen; prof_slow_frames += (uint64_t)slow;
            if (slow) prof_list_frame(prof_t[0], fr, (double)(now - frame_t0) / 1e6);
            for (int k = 0; k < nt; k++) { prof_thr *t = prof_t[k];
                for (int i = 0; slow && i < t->nheld; i++) { prof_add(t->slow, t->held[i].leaf, t->held[i].caller, t->held[i].ext); t->slow_samples++; }
                t->nheld = 0; }
            InterlockedExchange(&prof_lock, 0);
            frame_seen = fr; frame_t0 = now;
        }
        for (int k = 0; k < nt; k++) prof_sample(prof_t[k]);
        if (GetTickCount64() - last_write > 20000) { prof_write(); last_write = GetTickCount64(); }
    }
    return 0;
}
/* this thread is sampled too, under that name (no effect without the profiler) */
void plat_prof_thread(const char *name) {
    if (!prof_on) return;
    prof_thr *t = calloc(1, sizeof *t); if (!t) return;
    t->name = name; t->tib = (NT_TIB *)NtCurrentTeb();
    t->all = calloc(PROF_N, sizeof *t->all); t->slow = calloc(PROF_N, sizeof *t->slow);
    if (!t->all || !t->slow) return;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &t->h, 0, FALSE, DUPLICATE_SAME_ACCESS);
    while (InterlockedExchange(&prof_lock, 1)) Sleep(0);
    if (prof_nt < PROF_THREADS_MAX) { prof_t[prof_nt] = t; InterlockedIncrement(&prof_nt); }
    InterlockedExchange(&prof_lock, 0);
}
static void prof_start(void) {
    /* Off unless asked for: suspending the game thread several hundred times a second costs it
       time on every sample. */
    if (!rt_env_on("NSMBW_PROFILE") && !rt_setting("profile", 0)) return;   /* env var, or "profile = 1" in settings.ini */
    rt_log("profile", "sampler on: writing %s/nsmbw_profile.txt every 20 s and at exit", g_root);
    img_base = (uintptr_t)GetModuleHandleA(NULL);
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)img_base; IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(img_base + dos->e_lfanew);
    img_end = img_base + nt->OptionalHeader.SizeOfImage;
    prof_on = 1;
    plat_prof_thread("game");                      /* (the first: slow frames are its) */
    CreateThread(NULL, 0, prof_main, NULL, 0, NULL);
}

extern void rt_dump_threads(void);
/* The crash report's code check: the bytes at the faulting instruction in memory, and whether
   they are the exe file's own. A crash whose address the instruction can't produce (2026-12-11,
   HANDOFF_fix-idle-crash.md: a rip-relative load that read 0x40000000 past its target) is the
   machine's, not the game's: with the bytes the same as the file's, the CPU computed it wrongly;
   with them different, the code's memory changed under it. (Only reads; no allocation.) */
#define CRASH_CODE_BYTES 16
static void crash_code_check(uintptr_t rip, uintptr_t base) {
    const uint8_t *mem = (const uint8_t *)rip;
    fprintf(stderr, "\ncode at the crash:");
    for (int i = 0; i < CRASH_CODE_BYTES; i++) fprintf(stderr, " %02X", mem[i]);
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    uintptr_t rva = rip - base;
    if (rip < base || rva + CRASH_CODE_BYTES > nt->OptionalHeader.SizeOfImage) { fprintf(stderr, " (outside the exe)"); return; }
    IMAGE_SECTION_HEADER *sh = IMAGE_FIRST_SECTION(nt);
    for (int s = 0; s < nt->FileHeader.NumberOfSections; s++, sh++) {
        if (rva < sh->VirtualAddress || rva + CRASH_CODE_BYTES > sh->VirtualAddress + sh->SizeOfRawData) continue;
        char path[MAX_PATH]; uint8_t disk[CRASH_CODE_BYTES]; FILE *f;
        if (!GetModuleFileNameA(NULL, path, sizeof path) || !(f = fopen(path, "rb"))) { fprintf(stderr, " (the exe file can't be read)"); return; }
        int ok = fseek(f, (long)(sh->PointerToRawData + (rva - sh->VirtualAddress)), SEEK_SET) == 0 && fread(disk, 1, sizeof disk, f) == sizeof disk;
        fclose(f);
        if (!ok) { fprintf(stderr, " (the exe file can't be read)"); return; }
        if (!memcmp(disk, mem, sizeof disk)) { fprintf(stderr, " (the same as the exe file)"); return; }
        fprintf(stderr, " - DIFFERENT from the exe file:");
        for (int i = 0; i < CRASH_CODE_BYTES; i++) fprintf(stderr, " %02X", disk[i]);
        return;
    }
    fprintf(stderr, " (not in a section of the file)");
}
static LONG WINAPI crash_filter(EXCEPTION_POINTERS *ep) {
    static int in_crash; if (in_crash++) return EXCEPTION_EXECUTE_HANDLER;
    EXCEPTION_RECORD *er = ep->ExceptionRecord; CONTEXT c = *ep->ContextRecord;
    uintptr_t base = (uintptr_t)GetModuleHandleA(NULL);
    fprintf(stderr, "\n*** CRASH: exception %08lX at %p (image+0x%llX)", er->ExceptionCode, er->ExceptionAddress,
            (unsigned long long)((uintptr_t)er->ExceptionAddress - base));
    if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2)
        fprintf(stderr, " %s address %p", er->ExceptionInformation[0] ? "writing" : "reading", (void *)er->ExceptionInformation[1]);
    fprintf(stderr, "\nregisters: rax %llX rbx %llX rcx %llX rdx %llX rsi %llX rdi %llX rbp %llX rsp %llX"
                    "\n           r8 %llX r9 %llX r10 %llX r11 %llX r12 %llX r13 %llX r14 %llX r15 %llX",
            c.Rax, c.Rbx, c.Rcx, c.Rdx, c.Rsi, c.Rdi, c.Rbp, c.Rsp, c.R8, c.R9, c.R10, c.R11, c.R12, c.R13, c.R14, c.R15);
    crash_code_check((uintptr_t)er->ExceptionAddress, base);
    fprintf(stderr, "\nnative stack (image offsets):");
    for (int i = 0; i < 48 && c.Rip; i++) {
        fprintf(stderr, " %llX", (unsigned long long)(c.Rip - base));
        DWORD64 ib; RUNTIME_FUNCTION *rf = RtlLookupFunctionEntry(c.Rip, &ib, NULL);
        if (!rf) { c.Rip = *(DWORD64 *)c.Rsp; c.Rsp += 8; continue; }
        void *hd; DWORD64 ef;
        RtlVirtualUnwind(UNW_FLAG_NHANDLER, ib, c.Rip, rf, &c, &hd, &ef, NULL);
    }
    fprintf(stderr, "\n");
    rt_dump_trace();
    fflush(stderr);
    if (!plat_hidden()) MessageBoxA(NULL, "The game crashed. Details were written to recomp\\nsmbw_log.txt", "nsmbw", MB_OK | MB_ICONERROR);
    { extern void wm_shutdown_crash(void); wm_shutdown_crash(); }   /* (the remotes off here too) */
    return EXCEPTION_EXECUTE_HANDLER;
}

static LONG WINAPI vectored(EXCEPTION_POINTERS *ep) {
    DWORD c = ep->ExceptionRecord->ExceptionCode;
    if (c == 0xC0000005 || c == 0xC00000FD || c == 0xC000001D || c == 0xC0000094 || c == 0xC0000409 || c == 0xC0000096 || c == 0x80000003)
        return crash_filter(ep);
    return EXCEPTION_CONTINUE_SEARCH;
}
/* Hang watchdog: if the game stops presenting frames for 8 s while the emulated hardware keeps
   running (audio, timers), write what every guest thread is waiting on to the log, once per hang.
   It only reads; the game keeps running (and a later "[hang] frames again" says it recovered). */
static DWORD WINAPI hang_watch(LPVOID a) {
    (void)a;
    extern uint64_t g_frames_presented, g_vi_fields;
    uint64_t last = 0; int still = 0, reported = 0; uint32_t waits = 0;
    for (;;) {
        Sleep(1000);
        uint64_t f = g_frames_presented;
        if (waits != g_session_waits) { waits = g_session_waits; still = 0; continue; }   /* (a session waits for its other players) */
        if (f != last || !f) { if (reported) rt_log("hang", "frames again (frame %llu)", (unsigned long long)f); still = 0; reported = 0; last = f; continue; }
        if (++still == 8 && !reported) {
            reported = 1;
            rt_log("hang", "no new frame for %d s (frame %llu, %llu VI fields) - guest state:", still, (unsigned long long)f, (unsigned long long)g_vi_fields);
            rt_dump_trace();
            fflush(stderr);
        }
    }
    return 0;
}

/* The game thread sleeps most of each frame and then has to run at once: above the normal priority
   (as the render thread), so that another program's work doesn't hold it up for a time slice. And
   Windows is told not to slow the process down or coarsen its timers to save power, which it
   otherwise does to a window that is covered or minimized. The whole process gets the high priority
   class too: with the thread alone above normal, Windows still woke it 3 to 30 ms late about 450
   times in 10,000 frames on a fast PC with other programs open (5 times with the class). The game
   works for about 2 ms a frame, so the others hardly wait for it. RT_THREAD_PRIO=0: none of it (to
   compare), 1: all of it, in a test run without a window too (RT_HIDDEN, which otherwise leaves the
   PC to its user). */
static void game_thread_first(void) {
    const char *e = getenv("RT_THREAD_PRIO");
    if (e && *e ? *e == '0' : rt_env_on("RT_HIDDEN")) return;
    if (!SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS)) rt_log("win", "no high priority (%lu)", GetLastError());
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    enum { POWER_THROTTLING = 4, EXECUTION_SPEED = 1, IGNORE_TIMER_RESOLUTION = 4 };   /* (winnt.h: ProcessPowerThrottling ...) */
    BOOL (WINAPI *set)(HANDLE, int, void *, DWORD) = (void *)GetProcAddress(GetModuleHandleA("kernel32.dll"), "SetProcessInformation");
    ULONG state[3] = {1, EXECUTION_SPEED | IGNORE_TIMER_RESOLUTION, 0};   /* version, what we decide, 0: don't */
    if (set && !set(GetCurrentProcess(), POWER_THROTTLING, state, sizeof state)) { state[1] = EXECUTION_SPEED; set(GetCurrentProcess(), POWER_THROTTLING, state, sizeof state); }   /* (Windows 10 doesn't know the second) */
}
/* Tell Windows the process draws at the screen's real pixels (DPI aware), before any window exists.
   Without it, at display scaling above 100% Windows stretches the window by the scale factor, so
   window_width x window_height = 1280x720 at 150% came up 1920x1080 on screen (issue #5) and the
   picture was scaled up blurry. Per-monitor aware (v2, Windows 10 1703+) where there is one, else
   system aware (Vista+). Looked up by name: older Windows and older import libraries lack it. */
static void dpi_aware(void) {
    HMODULE u = GetModuleHandleA("user32.dll");
    BOOL (WINAPI *ctx)(HANDLE) = u ? (void *)GetProcAddress(u, "SetProcessDpiAwarenessContext") : NULL;
    if (ctx && ctx((HANDLE)(intptr_t)-4)) return;         /* DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 */
    BOOL (WINAPI *sys)(void) = u ? (void *)GetProcAddress(u, "SetProcessDPIAware") : NULL;
    if (sys) sys();
}
/* The window belongs to a thread of its own, which does nothing but wait for its messages. While
   the window is dragged or resized (or its system menu is open) Windows runs a loop of its own inside
   that thread's message handling until the mouse button is let go: on the game thread the game and its sound would stand still meanwhile. The game
   thread takes what the window's messages leave for it (quit_requested, typed text, the keys:
   rt_bind.c, which the keyboard's raw-input thread calls too) in plat_pump. */
static int win_w, win_h; static volatile LONG win_ready;
static void window_make(void) {
    hwnd = CreateWindowA("nsmbw_native", "New Super Mario Bros. Wii - native recompilation", window_style() | (plat_hidden() ? 0 : WS_VISIBLE) | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
                         CW_USEDEFAULT, CW_USEDEFAULT, win_w, win_h, NULL, NULL, GetModuleHandleA(NULL), NULL);
}
static DWORD WINAPI window_thread(LPVOID unused) {
    (void)unused;
    win_tid = GetCurrentThreadId();
    window_make();
    InterlockedExchange(&win_ready, 1);
    if (!hwnd) return 0;
    MSG m;
    while (GetMessageA(&m, NULL, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageA(&m); }
    return 0;
}
void plat_init(void) {
    dpi_aware();
    char lp[1300]; snprintf(lp, sizeof lp, "%s/nsmbw_log.txt", g_root);
    printf("NSMBW native: logging to %s\n", lp); fflush(stdout);
    if (freopen(lp, "w", stderr)) setvbuf(stderr, NULL, _IONBF, 0);
    SetUnhandledExceptionFilter(crash_filter);
    AddVectoredExceptionHandler(1, vectored);
    SetConsoleCtrlHandler(console_ctrl, TRUE);           /* (closing the console window: the remotes off too) */
    atexit(wm_shutdown_at_exit);                         /* (exit(): rt_fatal) */
    g_verbose = getenv("NSMBW_VERBOSE") != NULL;
    
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = wndproc; wc.hInstance = GetModuleHandleA(NULL); wc.lpszClassName = "nsmbw_native"; wc.style = CS_OWNDC;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIconA(GetModuleHandleA(NULL), MAKEINTRESOURCEA(1));   /* nsmbw.rc (game/icon.png) */
    RegisterClassA(&wc);
    /* window size: settings window_width x window_height; 0 = Auto (plat_auto_window, as the Options
       menu's Auto: before, the menu's Auto was a fixed 1280x720 and the window shrank once the menu
       was opened and closed, issue #5) */
    int ww = rt_setting("window_width", 0), wh = rt_setting("window_height", 0);
    if (ww <= 0 || wh <= 0) plat_auto_window(&ww, &wh);
    RECT r = {0, 0, ww, wh};
    AdjustWindowRect(&r, window_style(), FALSE);
    win_w = r.right - r.left; win_h = r.bottom - r.top;
    HANDLE wt = CreateThread(NULL, 0, window_thread, NULL, 0, NULL);
    if (wt) { while (!InterlockedCompareExchange(&win_ready, 0, 0)) Sleep(1); CloseHandle(wt); }
    if (!hwnd) { rt_log("win", "no window thread - the window is the game thread's"); win_tid = GetCurrentThreadId(); window_make(); }
    if (rt_setting("fullscreen", 0) && !plat_hidden()) plat_set_fullscreen(1);
    bmi.bmiHeader.biSize = sizeof bmi.bmiHeader; bmi.bmiHeader.biPlanes = 1; bmi.bmiHeader.biBitCount = 32; bmi.bmiHeader.biCompression = BI_RGB;
    timeBeginPeriod(1);
    prof_start(); perf_start(); game_thread_first();
    input_trace_on(); input_sim_start();
    keyboard_start();
    { const char *e = getenv("NSMBW_HANGWATCH"); if (!(e && *e == '0')) CreateThread(NULL, 0, hang_watch, NULL, 0, NULL); }
}

/* closing the game, whichever way: the window's X or Alt+F4 (WM_CLOSE, then plat_pump), the HOME
   Menu's "Wii Menu" (rt_os.c), the console window or Ctrl+C (console_ctrl), Windows logging off
   (WM_ENDSESSION), an exit() (rt_fatal: atexit), a crash (crash_filter). The remotes go off first. */
void plat_quit(const char *why) {
    rt_log("win", "%s", why);
    mods_started();                                      /* (closed on purpose: the next start needn't be a safe one) */
    wm_shutdown();
    if (prof_on) prof_write();
    perf_finish(); plat_file_append_finish();
    ExitProcess(0);
}
static BOOL WINAPI console_ctrl(DWORD ev) {               /* (its own thread; the process ends when it returns) */
    if (ev != CTRL_C_EVENT && ev != CTRL_BREAK_EVENT && ev != CTRL_CLOSE_EVENT && ev != CTRL_LOGOFF_EVENT && ev != CTRL_SHUTDOWN_EVENT) return FALSE;
    rt_log("win", "closing: the console window (event %lu)", (unsigned long)ev);
    mods_started();
    wm_shutdown();
    if (prof_on) prof_write();
    perf_finish(); plat_file_append_finish();
    ExitProcess(0);
    return TRUE;
}
static void wm_shutdown_at_exit(void) { wm_shutdown(); }
/* (the renderer only posts a repaint and leaves the title to the game thread's next pump: a
   SetWindowText waits for the window thread, which may be in Windows' move / size loop) */
static volatile int title_pending;
static void set_title(double fps); static double last_fps;
/* the simulated keyboard (rt_input.c RT_KEY_SIM): real key messages, posted from its thread's queue */
static void sim_messages(void) {
    uint32_t m; int down; uint64_t t;
    while (input_sim_next(&m, &down, &t)) input_source_change(INPUT_KEYS, m, down, t);
}
void plat_thread_urgent(void) { SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST); }
void plat_thread_sleep_us(unsigned us) { Sleep(us >= 1000 ? us / 1000 : 1); }
int plat_pump(void) {
    MSG m;
    input_test_stall(1); sim_messages();
    while (PeekMessageA(&m, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageA(&m); }   /* (the game thread's own: the shader thread's hidden window) */
    if (title_pending) { title_pending = 0; set_title(last_fps); }
    if (quit_requested) plat_quit("window closed");
    return 1;
}

static void fps_title(void);
static uint32_t present_copy[640 * 528];
void plat_present(const uint32_t *rgba, int w, int h) {
    if (w > 640) w = 640; if (h > 528) h = 528;
    memcpy(present_copy, rgba, (size_t)w * h * 4);
    frame_px = present_copy; frame_w = w; frame_h = h;
    InvalidateRect(hwnd, NULL, FALSE);
    if (!g_gxt_on) { UpdateWindow(hwnd); fps_title(); plat_pump(); }
    else fps_title();
}
typedef BOOL (WINAPI *PFN_wglSwapIntervalEXT)(int);
int plat_gl_present_begin(int *x, int *y, int *w, int *h, int *cw, int *ch) {
    if (!gl_window) return 0;
    RECT rc; GetClientRect(hwnd, &rc); *cw = rc.right; *ch = rc.bottom;
    picture_rect(rc.right, rc.bottom, x, y, w, h);
    *y = rc.bottom - (*y + *h);              /* GL: origin bottom-left */
    return 1;
}
void plat_gl_present_end(void) {
    SwapBuffers(gl_dc);
    ValidateRect(hwnd, NULL);
    fps_title();
    if (!g_gxt_on) plat_pump();
}
static char title_note[120];
static void set_title(double fps) {
    char title[300];
    extern int g_gx_software, g_null_render;
    const char *renderer_note = g_null_render ? "  |  NULL RENDERER (test mode - nothing is drawn)" :
                                g_gx_software ? "  |  SOFTWARE RENDERER (no OpenGL 3.3 GPU driver found - see nsmbw_log.txt)" : "";
    snprintf(title, sizeof title, "New Super Mario Bros. Wii - native recompilation  |  %.1f FPS%s%s%s", fps,
             renderer_note, title_note[0] ? "  |  " : "", title_note);
    if (hwnd) SetWindowTextA(hwnd, title);
}
void plat_title_note(const char *note) {
    if (!strcmp(title_note, note ? note : "")) return;
    snprintf(title_note, sizeof title_note, "%s", note ? note : "");
    set_title(last_fps);
}
static void fps_title(void) {
    /* FPS counter in the title bar: frames the game presented per second (game runs at 60) */
    static uint64_t t_last; static int nframes;
    uint64_t now = rt_now_ns(); nframes++;
    if (!t_last) t_last = now;
    if (now - t_last >= 500000000ull) {
        double fps = nframes * 1e9 / (double)(now - t_last);
        last_fps = fps; title_pending = 1;
        t_last = now; nframes = 0;
    }
}
/* RT_HIDDEN=1: a test run on a desktop PC (tools/ab_local): no window shown, no crash dialog, no
   sound device, no Wii Remote scanning, pairing or switching off, no keyboard - so test runs
   started side by side don't take the user's screen, speakers or remotes. */
int plat_hidden(void) {
    static int h = -1;
    if (h < 0) { const char *e = getenv("RT_HIDDEN"); h = e && *e && *e != '0'; }
    return h;
}
uint32_t plat_buttons(void) {             /* (+ RT_AUTOPRESS as on Linux: testing) */
    static uint64_t t0; static const char *spec; static int init;
    if (!init) { init = 1; t0 = rt_now_ns(); spec = getenv("RT_AUTOPRESS"); }
    if (!spec) return input_buttons(INPUT_KEYS);
    double t = (double)(rt_now_ns() - t0) / 1e9;
    { extern uint64_t g_frames_presented; static int fr = -1; if (fr < 0) fr = getenv("RT_AUTOPRESS_FRAMES") != NULL;
      if (fr) t = (double)g_frames_presented / 60.0; }   /* RT_AUTOPRESS_FRAMES=1: seconds of game frames (renderer speed doesn't matter) */
    uint32_t b = 0; const char *p = spec;
    while (*p) {
        double at = strtod(p, (char **)&p); if (*p != ':') break; p++;
        uint32_t m = (uint32_t)strtoul(p, (char **)&p, 16); double dur = 0.2;
        if (*p == ':') { p++; dur = strtod(p, (char **)&p) / 1000.0; }
        if (t >= at && t < at + dur) b |= m;
        if (*p == ',') p++; else break;
    }
    return plat_hidden() ? b : (b | input_buttons(INPUT_KEYS));
}

/* idle: sleep about ns nanoseconds (a high-resolution waitable timer where Windows has one,
   Windows 10 1803+; otherwise ~1 ms Sleep granularity thanks to timeBeginPeriod(1)) */
/* (an auto-reset event another thread sets to end the wait early: the render thread's PE
   interrupts, rt_gxthread.c) */
static HANDLE idle_wake_event(void) {
    static HANDLE ev;
    HANDLE e = (HANDLE)InterlockedCompareExchangePointer((PVOID *)&ev, NULL, NULL);
    if (e) return e;
    HANDLE n = CreateEventW(NULL, FALSE, FALSE, NULL);
    if (InterlockedCompareExchangePointer((PVOID *)&ev, n, NULL)) CloseHandle(n);
    return ev;
}
void plat_idle_wake(void) { SetEvent(idle_wake_event()); }
void plat_exe_path(char *p, size_t n) { if (!GetModuleFileNameA(NULL, p, (DWORD)n)) p[0] = 0; }
void plat_yield(void) { SwitchToThread(); }
void plat_idle_wait(uint64_t ns) {
    static HANDLE timer; static int tried;
    if (!tried) {
        tried = 1;
        timer = CreateWaitableTimerExW(NULL, NULL, 0x00000002 /* CREATE_WAITABLE_TIMER_HIGH_RESOLUTION */, 0x1F0003 /* TIMER_ALL_ACCESS */);
        if (!timer) timer = CreateWaitableTimerExW(NULL, NULL, 0, 0x1F0003);
    }
    HANDLE wake = idle_wake_event();
    if (timer) {
        LARGE_INTEGER due; due.QuadPart = -(LONGLONG)(ns / 100);
        if (SetWaitableTimer(timer, &due, 0, NULL, NULL, FALSE)) { HANDLE h[2] = {timer, wake}; WaitForMultipleObjects(2, h, FALSE, 20); return; }
    }
    WaitForSingleObject(wake, ns >= 1500000 ? 1 : 0);
}

/* ------------------------------------------------------------------ OpenGL context (WGL)
 * Rendering goes to an offscreen framebuffer (the EFB); finished frames are scaled into the game
 * window and shown with SwapBuffers, so they never leave the GPU. opengl32.dll is loaded at runtime (its exports would
 * clash with the GL function pointers of the same names). */
typedef HGLRC (WINAPI *PFN_wglCreateContext)(HDC);
typedef BOOL (WINAPI *PFN_wglMakeCurrent)(HDC, HGLRC);
typedef BOOL (WINAPI *PFN_wglDeleteContext)(HGLRC);
typedef PROC (WINAPI *PFN_wglGetProcAddress)(LPCSTR);
typedef HGLRC (WINAPI *PFN_wglCreateContextAttribsARB)(HDC, HGLRC, const int *);
static HMODULE gl_lib;
static PFN_wglGetProcAddress p_wglGetProcAddress;
void *plat_gl_proc(const char *name) {
    void *p = p_wglGetProcAddress ? (void *)p_wglGetProcAddress(name) : NULL;
    if (!p || p == (void *)1 || p == (void *)2 || p == (void *)3 || p == (void *)-1) p = (void *)GetProcAddress(gl_lib, name);
    return p;
}
/* the context moves to the render thread and back (rt_gxthread.c) */
static PFN_wglMakeCurrent gl_make; static HGLRC gl_ctx;
int plat_gl_acquire(void) { return gl_make && gl_ctx && gl_make(gl_dc, gl_ctx); }
void plat_gl_release(void) { if (gl_make) gl_make(NULL, NULL); }
int plat_gl_create(void) {
    gl_lib = LoadLibraryA("opengl32.dll");
    if (!gl_lib) return 0;
    PFN_wglCreateContext p_create = (PFN_wglCreateContext)GetProcAddress(gl_lib, "wglCreateContext");
    PFN_wglMakeCurrent p_make = (PFN_wglMakeCurrent)GetProcAddress(gl_lib, "wglMakeCurrent");
    PFN_wglDeleteContext p_delete = (PFN_wglDeleteContext)GetProcAddress(gl_lib, "wglDeleteContext");
    p_wglGetProcAddress = (PFN_wglGetProcAddress)GetProcAddress(gl_lib, "wglGetProcAddress");
    if (!p_create || !p_make || !p_wglGetProcAddress) return 0;
    /* render into the game window itself (presented with SwapBuffers); NSMBW_GLWINDOW=0 falls back
       to a hidden window + GDI presentation */
    HDC dc = NULL; const char *gw_env = getenv("NSMBW_GLWINDOW"); int in_window = 0;
    if (hwnd && !(gw_env && *gw_env == '0')) { dc = GetDC(hwnd); in_window = 1; }
    else {
        WNDCLASSA wc = {0};
        wc.style = CS_OWNDC; wc.lpfnWndProc = DefWindowProcA; wc.hInstance = GetModuleHandleA(NULL); wc.lpszClassName = "nsmbw_gl";
        RegisterClassA(&wc);
        HWND gw = CreateWindowA("nsmbw_gl", "gl", WS_POPUP, 0, 0, 16, 16, NULL, NULL, wc.hInstance, NULL);
        if (!gw) return 0;
        dc = GetDC(gw);
    }
    gl_dc = dc;
    PIXELFORMATDESCRIPTOR pfd = {0};
    pfd.nSize = sizeof pfd; pfd.nVersion = 1; pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA; pfd.cColorBits = 32; pfd.cDepthBits = 24;
    int pf = ChoosePixelFormat(dc, &pfd);
    /* ChoosePixelFormat may hand back one of Microsoft's software formats ("GDI Generic", no GPU)
       even when the driver has accelerated ones, e.g. when it can't match every requested bit.
       Prefer a hardware-accelerated format with the closest match. */
    {
        PIXELFORMATDESCRIPTOR d; int best = 0, best_score = -1;
        int n = DescribePixelFormat(dc, 1, sizeof d, &d);
        for (int i = 1; i <= n; i++) {
            if (!DescribePixelFormat(dc, i, sizeof d, &d)) continue;
            DWORD need = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
            if ((d.dwFlags & need) != need || d.iPixelType != PFD_TYPE_RGBA) continue;
            if ((d.dwFlags & PFD_GENERIC_FORMAT) && !(d.dwFlags & PFD_GENERIC_ACCELERATED)) continue;   /* software */
            int score = 100;
            if (d.cColorBits == 32 || d.cColorBits == 24) score += 40;
            if (d.cDepthBits == 24) score += 30; else if (d.cDepthBits >= 16) score += 10;
            if (d.cAlphaBits) score += 5;
            if (d.cAccumBits) score -= 5;
            if (score > best_score) { best_score = score; best = i; }
        }
        PIXELFORMATDESCRIPTOR cur;
        int cur_sw = pf && DescribePixelFormat(dc, pf, sizeof cur, &cur) && (cur.dwFlags & PFD_GENERIC_FORMAT) && !(cur.dwFlags & PFD_GENERIC_ACCELERATED);
        if (best && (!pf || cur_sw)) { rt_log("gl", "pixel format %d is software-only, using accelerated format %d", pf, best); pf = best; }
        if (pf) DescribePixelFormat(dc, pf, sizeof pfd, &pfd);
    }
    if (!pf || !SetPixelFormat(dc, pf, &pfd)) { rt_log("gl", "no usable OpenGL pixel format (error %lu)", GetLastError()); return 0; }
    HGLRC legacy = p_create(dc);
    if (!legacy || !p_make(dc, legacy)) { rt_log("gl", "wglCreateContext failed (error %lu) - is a graphics driver installed?", GetLastError()); return 0; }
    PFN_wglCreateContextAttribsARB p_attribs = (PFN_wglCreateContextAttribsARB)p_wglGetProcAddress("wglCreateContextAttribsARB");
    if (p_attribs) {
        /* 3.3 core first; some drivers only hand out 3.3+ as a compatibility context, so try that
           next, and finally the newest context the driver gives without a version (4.x on most) */
        static const int attrs[3][8] = {
            {0x2091, 3, 0x2092, 3, 0x9126, 1, 0},          /* major 3, minor 3, core profile */
            {0x2091, 3, 0x2092, 3, 0x9126, 2, 0},          /* ... compatibility profile */
            {0x2091, 4, 0x2092, 0, 0},
        };
        HGLRC ctx = NULL;
        for (int i = 0; i < 3 && !ctx; i++) ctx = p_attribs(dc, NULL, attrs[i]);
        if (ctx) { p_make(dc, ctx); p_delete(legacy); gl_ctx = ctx; }
        else { rt_log("gl", "wglCreateContextAttribsARB could not create a 3.3 context; keeping the default context"); gl_ctx = legacy; }
    } else gl_ctx = legacy;
    gl_make = p_make;
    {   /* the renderer needs OpenGL 3.3: say which GPU/driver we got, and why it won't work */
        typedef const unsigned char *(WINAPI *PFN_glGetString_)(unsigned);
        PFN_glGetString_ gs = (PFN_glGetString_)GetProcAddress(gl_lib, "glGetString");
        const char *ven = gs ? (const char *)gs(0x1F00) : NULL, *ren = gs ? (const char *)gs(0x1F01) : NULL, *ver = gs ? (const char *)gs(0x1F02) : NULL;
        rt_log("gl", "driver: %s | %s | %s", ven ? ven : "?", ren ? ren : "?", ver ? ver : "?");
        int major = ver ? atoi(ver) : 0, minor = 0;
        if (ver) { const char *dot = strchr(ver, '.'); if (dot) minor = atoi(dot + 1); }
        if (ren && strstr(ren, "GDI Generic")) {
            rt_log("gl", "this is Microsoft's software OpenGL (no GPU driver in use): install/update the graphics driver");
            return 0;
        }
        if (major < 3 || (major == 3 && minor < 3)) { rt_log("gl", "OpenGL %d.%d is too old (3.3 needed)", major, minor); return 0; }
    }
    PFN_wglSwapIntervalEXT p_swap = (PFN_wglSwapIntervalEXT)p_wglGetProcAddress("wglSwapIntervalEXT");
    if (p_swap) p_swap(0);                  /* the game paces itself off the emulated video timer */
    gl_window = in_window;
    return 1;
}

/* a second context for the shader precompiler's thread (rt_gxgl.inc): its own hidden window,
   made here on the window thread (gx_render_init runs before the render thread exists), with the
   game's pixel format; nothing shared - the worker only hands back program binaries */
typedef struct { HDC dc; HGLRC ctx; } glworker;
void *plat_gl_worker_create(void) {
    if (!gl_lib || !gl_dc || !p_wglGetProcAddress) return NULL;
    PFN_wglCreateContextAttribsARB p_attribs = (PFN_wglCreateContextAttribsARB)p_wglGetProcAddress("wglCreateContextAttribsARB");
    if (!p_attribs) return NULL;
    WNDCLASSA wc = {0};
    wc.style = CS_OWNDC; wc.lpfnWndProc = DefWindowProcA; wc.hInstance = GetModuleHandleA(NULL); wc.lpszClassName = "nsmbw_glworker";
    RegisterClassA(&wc);
    HWND w = CreateWindowA("nsmbw_glworker", "gl worker", WS_POPUP, 0, 0, 16, 16, NULL, NULL, wc.hInstance, NULL);
    if (!w) return NULL;
    HDC dc = GetDC(w);
    int pf = GetPixelFormat(gl_dc); PIXELFORMATDESCRIPTOR pfd;
    if (!pf || !DescribePixelFormat(gl_dc, pf, sizeof pfd, &pfd) || !SetPixelFormat(dc, pf, &pfd)) { DestroyWindow(w); return NULL; }
    static const int attrs[3][8] = { {0x2091, 3, 0x2092, 3, 0x9126, 1, 0}, {0x2091, 3, 0x2092, 3, 0x9126, 2, 0}, {0x2091, 4, 0x2092, 0, 0} };
    HGLRC ctx = NULL;
    for (int i = 0; i < 3 && !ctx; i++) ctx = p_attribs(dc, NULL, attrs[i]);
    if (!ctx) { DestroyWindow(w); return NULL; }
    glworker *g = calloc(1, sizeof *g); g->dc = dc; g->ctx = ctx;
    return g;
}
int plat_gl_worker_bind(void *h) {
    glworker *g = h; if (!g) return 0;
    PFN_wglMakeCurrent p_make = (PFN_wglMakeCurrent)GetProcAddress(gl_lib, "wglMakeCurrent");
    return p_make && p_make(g->dc, g->ctx);
}
/* running a program (rt_update.c): hidden, its output captured; or in a console window of its own */
#define RUN_TIMEOUT_MS 120000                               /* (git fetch on a slow connection) */
int plat_run_hidden(const char *cmdline, char *out, int n) {
    if (n > 0) out[0] = 0;
    SECURITY_ATTRIBUTES sa = {sizeof sa, NULL, TRUE};
    HANDLE rd = NULL, wr = NULL;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return -1;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOA si; PROCESS_INFORMATION pi; memset(&si, 0, sizeof si); si.cb = sizeof si; memset(&pi, 0, sizeof pi);
    si.dwFlags = STARTF_USESTDHANDLES; si.hStdOutput = wr; si.hStdError = wr; si.hStdInput = NULL;
    char *cmd = _strdup(cmdline);
    BOOL ok = cmd && CreateProcessA(NULL, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi);
    free(cmd); CloseHandle(wr);
    if (!ok) { CloseHandle(rd); return -1; }
    int got = 0; char tmp[512]; DWORD k;
    while (ReadFile(rd, tmp, sizeof tmp, &k, NULL) && k) {           /* (ends when the program closes its output) */
        for (DWORD i = 0; i < k && got < n - 1; i++) out[got++] = tmp[i];
    }
    if (n > 0) out[got < n ? got : n - 1] = 0;
    CloseHandle(rd);
    DWORD code = (DWORD)-1;
    if (WaitForSingleObject(pi.hProcess, RUN_TIMEOUT_MS) == WAIT_OBJECT_0) GetExitCodeProcess(pi.hProcess, &code);
    else TerminateProcess(pi.hProcess, 1);
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    return (int)code;
}
void plat_env_set(const char *name, const char *value) { SetEnvironmentVariableA(name, value); }
int plat_launch_console(const char *cmdline, const char *dir) {
    STARTUPINFOA si; PROCESS_INFORMATION pi; memset(&si, 0, sizeof si); si.cb = sizeof si; memset(&pi, 0, sizeof pi);
    char *cmd = _strdup(cmdline);
    BOOL ok = cmd && CreateProcessA(NULL, cmd, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, dir, &si, &pi);
    free(cmd);
    if (!ok) { rt_log("win", "could not start %s (%lu)", cmdline, GetLastError()); return -1; }
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    return 0;
}
typedef struct { void (*fn)(void *); void *arg; } thread_start_t;
static DWORD WINAPI thread_tramp(LPVOID p) { thread_start_t t = *(thread_start_t *)p; free(p); t.fn(t.arg); return 0; }
void plat_thread_start(void (*fn)(void *), void *arg) {     /* a background thread at low priority */
    thread_start_t *t = malloc(sizeof *t); t->fn = fn; t->arg = arg;
    HANDLE h = CreateThread(NULL, 0, thread_tramp, t, 0, NULL);
    if (h) { SetThreadPriority(h, THREAD_PRIORITY_BELOW_NORMAL); CloseHandle(h); } else free(t);
}

/* ------------------------------------------------------------------ audio (waveOut, 32 kHz stereo)
 * The game produces audio paced by the emulated clock; the sound card consumes it at its own
 * slightly different rate, and the game's output arrives in bursts when a frame runs long.
 * Like Dolphin's mixer, samples go into a ring buffer that is kept near a target fill level by
 * resampling the input very slightly (at most +-0.5 % speed, inaudible) instead of dropping or
 * starving. The device is fed from the ring in small blocks.
 * The game thread only writes the ring (plat_audio_push); the device belongs to an audio thread
 * of its own, which waits for the driver to hand a block back (CALLBACK_EVENT) and refills it.
 * (waveOutWrite on the game thread was 2.3% of its time in a laptop profile, in calls that now
 * and then take much longer than their average.) */
#define ABUFS 8
#define AFRAMES 256                         /* 8 ms per device block */
#define RING 16384                          /* frames */
#define TARGET 1600                         /* ~50 ms kept in the ring */
#define AUDIO_WAIT_MS 4                     /* the audio thread looks at least this often (re-priming after a starve) */
static HWAVEOUT wo; static HANDLE wo_event;
static volatile int wo_failed, wo_thread_on;
static int wo_started;                      /* (audio thread) */
static WAVEHDR whdr[ABUFS]; static int16_t wbuf[ABUFS][AFRAMES * 2];
static int16_t ring[RING * 2];
static uint32_t ring_rd, ring_wr;           /* frames consumed (audio thread) / written (game thread), ever */
static volatile int wo_queued;              /* blocks with the device, as the audio thread last saw (for the game thread's fill level) */
static double rs_pos; static int16_t rs_prev[2];
#define A_LD(x)    __atomic_load_n(&(x), __ATOMIC_ACQUIRE)
#define A_ST(x, v) __atomic_store_n(&(x), (v), __ATOMIC_RELEASE)
/* The block headers are prepared once, when the device opens, and reused: a block is queued
   from waveOutWrite until the driver sets WHDR_DONE. (Preparing and unpreparing every 8 ms
   block was 3% of a laptop's game thread in a profile.) */
static int wq[ABUFS];                       /* written and not yet done (audio thread) */
static int block_queued(int i) { return wq[i] && !(whdr[i].dwFlags & WHDR_DONE); }
static int queued_blocks(void) { int n = 0; for (int i = 0; i < ABUFS; i++) n += block_queued(i); return n; }
static void audio_feed(void) {              /* audio thread */
    uint32_t rd = ring_rd, wr = A_LD(ring_wr);
    int q = queued_blocks();
    if (!wo_started) { if (wr - rd < TARGET) { wo_queued = q; return; } wo_started = 1; }
    if (q == 0 && wr - rd < TARGET / 2) { wo_started = 0; wo_queued = 0; return; }   /* starved: re-prime */
    for (int i = 0; i < ABUFS && wr - rd >= AFRAMES; i++) {
        WAVEHDR *h = &whdr[i];
        if (block_queued(i)) continue;
        for (int k = 0; k < AFRAMES; k++, rd++) { wbuf[i][2 * k] = ring[(rd & (RING - 1)) * 2]; wbuf[i][2 * k + 1] = ring[(rd & (RING - 1)) * 2 + 1]; }
        A_ST(ring_rd, rd);                  /* (the space is the game thread's again) */
        h->dwFlags &= ~(DWORD)WHDR_DONE;
        wq[i] = waveOutWrite(wo, h, sizeof *h) == MMSYSERR_NOERROR;
    }
    wo_queued = queued_blocks();
}
static DWORD WINAPI audio_thread(LPVOID unused) {
    (void)unused; plat_prof_thread("audio");
    WAVEFORMATEX f = {0};
    f.wFormatTag = WAVE_FORMAT_PCM; f.nChannels = 2; f.nSamplesPerSec = 32000; f.wBitsPerSample = 16;
    f.nBlockAlign = 4; f.nAvgBytesPerSec = 32000 * 4;
    if (waveOutOpen(&wo, WAVE_MAPPER, &f, (DWORD_PTR)wo_event, 0, CALLBACK_EVENT) != MMSYSERR_NOERROR) { wo_failed = 1; rt_log("audio", "no audio output device"); return 0; }
    for (int i = 0; i < ABUFS; i++) {
        memset(&whdr[i], 0, sizeof whdr[i]); whdr[i].lpData = (LPSTR)wbuf[i]; whdr[i].dwBufferLength = AFRAMES * 4;
        if (waveOutPrepareHeader(wo, &whdr[i], sizeof whdr[i]) != MMSYSERR_NOERROR) { wo_failed = 1; rt_log("audio", "audio output: can't prepare buffers"); return 0; }
    }
    for (;;) { WaitForSingleObject(wo_event, AUDIO_WAIT_MS); audio_feed(); }
}
void plat_audio_push(const int16_t *lr, int frames) {   /* game thread */
    if (!wo_failed && plat_hidden()) { wo_failed = 1; rt_log("audio", "RT_HIDDEN: no audio output"); }
    if (wo_failed) return;
    if (!wo_thread_on) {
        wo_thread_on = 1;
        wo_event = CreateEventA(NULL, FALSE, FALSE, NULL);
        HANDLE h = wo_event ? CreateThread(NULL, 0, audio_thread, NULL, 0, NULL) : NULL;
        if (!h) { wo_failed = 1; rt_log("audio", "audio output: can't start its thread"); return; }
        SetThreadPriority(h, THREAD_PRIORITY_HIGHEST); CloseHandle(h);
    }
    if (frames <= 0) return;
    /* speed correction from the fill level (ring + what the device still has queued) */
    uint32_t wr = ring_wr, rd = A_LD(ring_rd);
    int fill = (int)(wr - rd) + wo_queued * AFRAMES;
    double err = (double)(fill - (TARGET + ABUFS / 2 * AFRAMES)) / TARGET;
    if (err > 1) err = 1; if (err < -1) err = -1;
    double step = 1.0 + 0.005 * err;        /* too full: consume input faster (fewer output samples) */
    if (fill > RING - 2048) step = 2.0;      /* way behind (long stall): catch up quickly */
    /* linear resampler; position 0 = previous chunk's last sample, k = lr[k-1] */
    double pos = rs_pos;
    while (pos < frames) {
        int i = (int)pos; double t = pos - i;
        if (wr - rd < RING) {
            for (int c = 0; c < 2; c++) {
                int a = i == 0 ? rs_prev[c] : lr[(i - 1) * 2 + c], b = lr[i * 2 + c];
                ring[(wr & (RING - 1)) * 2 + c] = (int16_t)(a + (b - a) * t);
            }
            wr++;
        }
        pos += step;
    }
    A_ST(ring_wr, wr);
    rs_pos = pos - frames;
    rs_prev[0] = lr[(frames - 1) * 2]; rs_prev[1] = lr[(frames - 1) * 2 + 1];
}

/* ------------------------------------------------------------------ real Wii Remotes (Bluetooth HID)
 * A Wii Remote connected to Windows shows up as a HID device (057E:0306, or 057E:0330 for the -TR
 * model). Like Dolphin's "Real Wii Remote" mode, its HID reports are passed straight through.
 * Up to eight at once: a scanner thread opens new ones every second; each has a reader and a
 * writer thread. Its Bluetooth address (to remember it by) is the HID serial number string the
 * Microsoft Bluetooth stack gives (12 hex digits). hid.dll / setupapi.dll load at runtime.
 *
 * Pairing for good (plat_wm_pair), the way Dolphin's "Sync" does it: Windows' Bluetooth API
 * (bthprops.cpl) looks for remotes in pairing mode and pairs each with PIN = the PC's Bluetooth
 * address - what a remote expects after its red SYNC button: it then stores the PC like a Wii and
 * reconnects by itself when any button is pressed, after reboots too. (1+2 pairing - PIN = the
 * remote's own address - is a guest pairing the remote doesn't keep; it's the fallback.) The PIN
 * goes to BluetoothAuthenticateDevice as six WCHARs, one address byte each (lowest byte first),
 * length 6 - 0 bytes included. Then BluetoothEnumerateInstalledServices (makes Windows keep the
 * pairing) and the HID service switched on, so the remote becomes a HID device. (The newer
 * BluetoothAuthenticateDeviceEx + authentication callback never called back here: it hung.) */
#include <setupapi.h>
#include <bluetoothapis.h>
typedef struct { ULONG Size; USHORT VendorID, ProductID, VersionNumber; } HIDATTR;
typedef struct { USHORT Usage, UsagePage, InputReportByteLength, OutputReportByteLength, FeatureReportByteLength, Reserved[17], pad[10]; } HIDCAPS;
static void (WINAPI *pHidD_GetHidGuid)(GUID *);
static BOOLEAN (WINAPI *pHidD_GetAttributes)(HANDLE, HIDATTR *);
static BOOLEAN (WINAPI *pHidD_SetOutputReport)(HANDLE, void *, ULONG);
static BOOLEAN (WINAPI *pHidD_GetPreparsedData)(HANDLE, void **);
static BOOLEAN (WINAPI *pHidD_FreePreparsedData)(void *);
static BOOLEAN (WINAPI *pHidD_GetSerialNumberString)(HANDLE, PVOID, ULONG);
static LONG (WINAPI *pHidP_GetCaps)(void *, HIDCAPS *);
static HDEVINFO (WINAPI *pSetupDiGetClassDevsA)(const GUID *, PCSTR, HWND, DWORD);
static BOOL (WINAPI *pSetupDiEnumDeviceInterfaces)(HDEVINFO, PSP_DEVINFO_DATA, const GUID *, DWORD, PSP_DEVICE_INTERFACE_DATA);
static BOOL (WINAPI *pSetupDiGetDeviceInterfaceDetailA)(HDEVINFO, PSP_DEVICE_INTERFACE_DATA, PSP_DEVICE_INTERFACE_DETAIL_DATA_A, DWORD, PDWORD, PSP_DEVINFO_DATA);
static BOOL (WINAPI *pSetupDiDestroyDeviceInfoList)(HDEVINFO);

#define WMDEV INPUT_MAX_REMOTES
#define WMQ 256
typedef struct {
    int used, id;                    /* used: slot taken (until its threads are done) */
    volatile LONG alive;             /* the handle is good */
    HANDLE h, wake;
    uint64_t addr;
    char path[512];
    int out_len, in_len;
    uint8_t in[WMQ][23]; int in_n[WMQ]; unsigned in_head, in_tail;     /* device -> game */
    uint8_t out[WMQ][23]; int out_n[WMQ]; unsigned out_head, out_tail; /* game -> device */
    int threads;                     /* running threads (2 while alive) */
} wmdev_t;
static wmdev_t WD[WMDEV];
static CRITICAL_SECTION wm_lock;
static int wm_next_id = 1;

static int hid_load(void) {
    static int done, ok;
    if (done) return ok;
    done = 1;
    InitializeCriticalSection(&wm_lock);
    HMODULE h = LoadLibraryA("hid.dll"), s = LoadLibraryA("setupapi.dll");
    if (!h || !s) return 0;
#define GP(m, n) if (!(*(void **)&p##n = (void *)GetProcAddress(m, #n))) return 0;
    GP(h, HidD_GetHidGuid) GP(h, HidD_GetAttributes) GP(h, HidD_SetOutputReport) GP(h, HidD_GetPreparsedData)
    GP(h, HidD_FreePreparsedData) GP(h, HidD_GetSerialNumberString) GP(h, HidP_GetCaps)
    GP(s, SetupDiGetClassDevsA) GP(s, SetupDiEnumDeviceInterfaces) GP(s, SetupDiGetDeviceInterfaceDetailA) GP(s, SetupDiDestroyDeviceInfoList)
#undef GP
    return ok = 1;
}

static wmdev_t *dev_by_id(int id) { for (int i = 0; i < WMDEV; i++) if (WD[i].used && WD[i].id == id) return &WD[i]; return NULL; }
static int path_open(const char *p) { for (int i = 0; i < WMDEV; i++) if (WD[i].used && !strcmp(WD[i].path, p)) return 1; return 0; }

static void dev_release(wmdev_t *d) {                       /* a thread leaves; the last one frees the slot */
    EnterCriticalSection(&wm_lock);
    if (--d->threads == 0) {
        CloseHandle(d->h); CloseHandle(d->wake);
        rt_log("wm", "Wii Remote %012llX disconnected", (unsigned long long)d->addr);
        d->used = 0;
    }
    LeaveCriticalSection(&wm_lock);
}
static DWORD WINAPI dev_reader(LPVOID a) {
    wmdev_t *d = a;
    OVERLAPPED ov; memset(&ov, 0, sizeof ov); ov.hEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
    uint8_t buf[64];
    while (d->alive) {
        ResetEvent(ov.hEvent);
        DWORD got = 0;
        if (!ReadFile(d->h, buf, d->in_len, &got, &ov)) {
            if (GetLastError() != ERROR_IO_PENDING) break;
            if (!GetOverlappedResult(d->h, &ov, &got, TRUE)) break;
        }
        if (got < 2) continue;
        input_source_report(INPUT_REMOTE0 + (int)(d - WD), buf, (int)got);   /* (its buttons, the moment they come) */
        EnterCriticalSection(&wm_lock);
        if (d->in_head - d->in_tail < WMQ) { int k = d->in_head++ % WMQ; memcpy(d->in[k], buf, got > 23 ? 23 : got); d->in_n[k] = got > 23 ? 23 : (int)got; }
        LeaveCriticalSection(&wm_lock);
    }
    InterlockedExchange(&d->alive, 0); SetEvent(d->wake);
    input_source_set(INPUT_REMOTE0 + (int)(d - WD), 0);
    CloseHandle(ov.hEvent);
    dev_release(d);
    return 0;
}
static DWORD WINAPI dev_writer(LPVOID a) {
    wmdev_t *d = a;
    OVERLAPPED ov; memset(&ov, 0, sizeof ov); ov.hEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
    while (d->alive) {
        EnterCriticalSection(&wm_lock);
        int have = d->out_head != d->out_tail;
        uint8_t buf[23]; memset(buf, 0, sizeof buf);
        if (have) { int k = d->out_tail++ % WMQ; memcpy(buf, d->out[k], d->out_n[k]); }
        LeaveCriticalSection(&wm_lock);
        if (!have) { WaitForSingleObject(d->wake, 500); continue; }
        /* Microsoft Bluetooth stack: WriteFile with a full-size report; other stacks: HidD_SetOutputReport */
        ResetEvent(ov.hEvent);
        DWORD wr = 0; BOOL ok = WriteFile(d->h, buf, d->out_len, &wr, &ov);
        if (!ok && GetLastError() == ERROR_IO_PENDING) {
            if (WaitForSingleObject(ov.hEvent, 200) != WAIT_OBJECT_0) { CancelIo(d->h); ok = FALSE; }
            else ok = GetOverlappedResult(d->h, &ov, &wr, FALSE);
        }
        if (!ok && !pHidD_SetOutputReport(d->h, buf, d->out_len)) {
            DWORD e = GetLastError();
            if (e == ERROR_DEVICE_NOT_CONNECTED || e == ERROR_INVALID_HANDLE) { InterlockedExchange(&d->alive, 0); CancelIoEx(d->h, NULL); }
        }
    }
    CancelIoEx(d->h, NULL);                                 /* (wakes the reader) */
    CloseHandle(ov.hEvent);
    dev_release(d);
    return 0;
}

/* the Bluetooth address from the HID serial number ("0017ab3c4d5e"); 0 = not given */
static uint64_t hid_bt_addr(HANDLE h) {
    WCHAR s[64]; memset(s, 0, sizeof s);
    if (!pHidD_GetSerialNumberString(h, s, sizeof s - 2)) return 0;
    uint64_t a = 0; int n = 0;
    for (int i = 0; s[i] && i < 63; i++) {
        WCHAR c = s[i]; int v = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
        if (v < 0) continue;                                /* (separators) */
        a = (a << 4) | (uint64_t)v; n++;
    }
    return n == 12 ? a : 0;
}

static void scan_once(void) {
    GUID g; pHidD_GetHidGuid(&g);
    HDEVINFO di = pSetupDiGetClassDevsA(&g, NULL, NULL, DIGCF_DEVICEINTERFACE | DIGCF_PRESENT);
    if (di == INVALID_HANDLE_VALUE) return;
    SP_DEVICE_INTERFACE_DATA ifd; ifd.cbSize = sizeof ifd;
    for (DWORD i = 0; pSetupDiEnumDeviceInterfaces(di, NULL, &g, i, &ifd); i++) {
        DWORD need = 0; pSetupDiGetDeviceInterfaceDetailA(di, &ifd, NULL, 0, &need, NULL);
        if (!need) continue;
        PSP_DEVICE_INTERFACE_DETAIL_DATA_A det = malloc(need); det->cbSize = sizeof *det;
        if (pSetupDiGetDeviceInterfaceDetailA(di, &ifd, det, need, NULL, NULL) && strlen(det->DevicePath) < 512) {
            EnterCriticalSection(&wm_lock); int open = path_open(det->DevicePath); LeaveCriticalSection(&wm_lock);
            HANDLE h = open ? INVALID_HANDLE_VALUE : CreateFileA(det->DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, NULL);
            if (h != INVALID_HANDLE_VALUE) {
                HIDATTR a; a.Size = sizeof a;
                wmdev_t *d = NULL;
                if (pHidD_GetAttributes(h, &a) && a.VendorID == 0x057E && (a.ProductID == 0x0306 || a.ProductID == 0x0330)) {
                    EnterCriticalSection(&wm_lock);
                    for (int k = 0; k < WMDEV && !d; k++) if (!WD[k].used) d = &WD[k];
                    if (d) { memset(d, 0, sizeof *d); d->used = 1; d->id = wm_next_id++; }
                    LeaveCriticalSection(&wm_lock);
                }
                if (d) {
                    void *pp; HIDCAPS caps; memset(&caps, 0, sizeof caps);
                    if (pHidD_GetPreparsedData(h, &pp)) { pHidP_GetCaps(pp, &caps); pHidD_FreePreparsedData(pp); }
                    d->out_len = caps.OutputReportByteLength ? caps.OutputReportByteLength : 22;
                    d->in_len = caps.InputReportByteLength ? caps.InputReportByteLength : 22;
                    if (d->out_len > 23) d->out_len = 23; if (d->in_len > 23) d->in_len = 23;
                    d->h = h; d->addr = hid_bt_addr(h); strcpy(d->path, det->DevicePath);
                    d->wake = CreateEventA(NULL, FALSE, FALSE, NULL);
                    d->threads = 2; d->alive = 1;
                    rt_log("wm", "Wii Remote %012llX connected (%s)", (unsigned long long)d->addr, a.ProductID == 0x0330 ? "RVL-CNT-01-TR" : "RVL-CNT-01");
                    CreateThread(NULL, 0, dev_reader, d, 0, NULL);
                    CreateThread(NULL, 0, dev_writer, d, 0, NULL);
                } else CloseHandle(h);
            }
        }
        free(det);
    }
    pSetupDiDestroyDeviceInfoList(di);
}
static DWORD WINAPI wm_scanner(LPVOID a) {
    (void)a;
    for (;;) {
        int n = 0; EnterCriticalSection(&wm_lock); for (int i = 0; i < WMDEV; i++) n += WD[i].used; LeaveCriticalSection(&wm_lock);
        if (n < WMDEV) scan_once();                     /* (opens HID devices to look: every 2 s) */
        Sleep(2000);
    }
    return 0;
}

int plat_wm_list(plat_wm_dev *out, int max) {
    if (fwm_count() > 0) return fwm_list(out, max);     /* RT_FAKE_WM (tests): pretend remotes instead */
    static int started;
    if (plat_hidden()) return 0;
    if (!started) { started = 1; if (hid_load()) CreateThread(NULL, 0, wm_scanner, NULL, 0, NULL); }
    if (!hid_load()) return 0;
    int n = 0;
    EnterCriticalSection(&wm_lock);
    for (int i = 0; i < WMDEV && n < max; i++) if (WD[i].used && WD[i].alive) { out[n].id = WD[i].id; out[n].addr = WD[i].addr; n++; }
    LeaveCriticalSection(&wm_lock);
    return n;
}
void plat_wm_write(int id, const uint8_t *r, int len) {
    if (fwm_count() > 0) { fwm_write(id, r, len); return; }
    if (!hid_load()) return;
    if (len > 23) len = 23;
    EnterCriticalSection(&wm_lock);
    wmdev_t *d = dev_by_id(id);
    if (d && d->alive && d->out_head - d->out_tail < WMQ) { int k = d->out_head++ % WMQ; memcpy(d->out[k], r, len); d->out_n[k] = len; SetEvent(d->wake); }
    LeaveCriticalSection(&wm_lock);
}
int plat_wm_read(int id, uint8_t *r, int max) {
    if (fwm_count() > 0) return fwm_read(id, r, max);
    if (!hid_load()) return 0;
    int n = 0;
    EnterCriticalSection(&wm_lock);
    wmdev_t *d = dev_by_id(id);
    if (d && d->in_head != d->in_tail) { int k = d->in_tail++ % WMQ; n = d->in_n[k] < max ? d->in_n[k] : max; memcpy(r, d->in[k], n); }
    LeaveCriticalSection(&wm_lock);
    return n;
}

int plat_wm_source(int id) {
    if (fwm_count() > 0) return fwm_source(id);
    if (!hid_load()) return -1;
    EnterCriticalSection(&wm_lock);
    wmdev_t *d = dev_by_id(id); int s = d && d->alive ? INPUT_REMOTE0 + (int)(d - WD) : -1;
    LeaveCriticalSection(&wm_lock);
    return s;
}

/* ---- pairing (bthprops.cpl) ---- */
static HBLUETOOTH_RADIO_FIND (WINAPI *pBluetoothFindFirstRadio)(const BLUETOOTH_FIND_RADIO_PARAMS *, HANDLE *);
static BOOL (WINAPI *pBluetoothFindRadioClose)(HBLUETOOTH_RADIO_FIND);
static BOOL (WINAPI *pBluetoothFindNextRadio)(HBLUETOOTH_RADIO_FIND, HANDLE *);
static DWORD (WINAPI *pBluetoothGetRadioInfo)(HANDLE, PBLUETOOTH_RADIO_INFO);
static HBLUETOOTH_DEVICE_FIND (WINAPI *pBluetoothFindFirstDevice)(const BLUETOOTH_DEVICE_SEARCH_PARAMS *, BLUETOOTH_DEVICE_INFO *);
static BOOL (WINAPI *pBluetoothFindNextDevice)(HBLUETOOTH_DEVICE_FIND, BLUETOOTH_DEVICE_INFO *);
static BOOL (WINAPI *pBluetoothFindDeviceClose)(HBLUETOOTH_DEVICE_FIND);
static DWORD (WINAPI *pBluetoothEnumerateInstalledServices)(HANDLE, const BLUETOOTH_DEVICE_INFO *, DWORD *, GUID *);
static DWORD (WINAPI *pBluetoothAuthenticateDevice)(HWND, HANDLE, BLUETOOTH_DEVICE_INFO *, PWSTR, ULONG);
static DWORD (WINAPI *pBluetoothSetServiceState)(HANDLE, const BLUETOOTH_DEVICE_INFO *, const GUID *, DWORD);
static DWORD (WINAPI *pBluetoothRemoveDevice)(const BLUETOOTH_ADDRESS *);
/* (optional) the binary-PIN way: a PIN with a 0 byte can't go through BluetoothAuthenticateDevice */
static DWORD (WINAPI *pBluetoothRegisterForAuthenticationEx)(const BLUETOOTH_DEVICE_INFO *, HBLUETOOTH_AUTHENTICATION_REGISTRATION *, PFN_AUTHENTICATION_CALLBACK_EX, PVOID);
static DWORD (WINAPI *pBluetoothAuthenticateDeviceEx)(HWND, HANDLE, BLUETOOTH_DEVICE_INFO *, PBLUETOOTH_OOB_DATA_INFO, AUTHENTICATION_REQUIREMENTS);
static DWORD (WINAPI *pBluetoothSendAuthenticationResponseEx)(HANDLE, PBLUETOOTH_AUTHENTICATE_RESPONSE);
static BOOL (WINAPI *pBluetoothUnregisterAuthentication)(HBLUETOOTH_AUTHENTICATION_REGISTRATION);
static int bt_load(void) {
    static int done, ok;
    if (done) return ok;
    done = 1;
    HMODULE b = LoadLibraryA("bthprops.cpl");
    if (!b) { rt_log("wm", "pairing: no Bluetooth API (bthprops.cpl)"); return 0; }
#define GP(n) if (!(*(void **)&p##n = (void *)GetProcAddress(b, #n))) { rt_log("wm", "pairing: no " #n); return 0; }
    GP(BluetoothFindFirstRadio) GP(BluetoothFindRadioClose) GP(BluetoothGetRadioInfo) GP(BluetoothFindFirstDevice)
    GP(BluetoothFindNextDevice) GP(BluetoothFindDeviceClose) GP(BluetoothEnumerateInstalledServices)
    GP(BluetoothAuthenticateDevice) GP(BluetoothSetServiceState) GP(BluetoothRemoveDevice)
#undef GP
#define GO(n) *(void **)&p##n = (void *)GetProcAddress(b, #n);
    GO(BluetoothFindNextRadio) GO(BluetoothRegisterForAuthenticationEx) GO(BluetoothAuthenticateDeviceEx) GO(BluetoothSendAuthenticationResponseEx) GO(BluetoothUnregisterAuthentication)
#undef GO
    return ok = 1;
}
/* HumanInterfaceDeviceServiceClass_UUID */
static const GUID hid_service = {0x00001124, 0x0000, 0x1000, {0x80, 0x00, 0x00, 0x80, 0x5F, 0x9B, 0x34, 0xFB}};

static volatile LONG pair_on, pair_running;
static volatile int pair_st;                     /* plat_wm_pair_state */
static char pair_msg[160];
static volatile uint64_t pair_last_addr;         /* plat_wm_pair_last */
static volatile unsigned pair_gen;
static void pair_set(int st, const char *fmt, ...) {
    EnterCriticalSection(&wm_lock);
    pair_st = st;
    va_list ap; va_start(ap, fmt); vsnprintf(pair_msg, sizeof pair_msg, fmt, ap); va_end(ap);
    LeaveCriticalSection(&wm_lock);
    rt_log("wm", "pairing: %s", pair_msg);
}
/* pair with a 6-byte PIN, one WCHAR per byte (Dolphin's AuthenticateWiimote). Windows takes the
   passkey as a string, so a PIN with a 0 byte is cut short there (the user's PC address ends in
   :00 -> the SYNC PIN starts with 0 -> ERROR_NOT_AUTHENTICATED 1244 every time). */
static DWORD pair_string_pin(HANDLE radio, BLUETOOTH_DEVICE_INFO *info, const uint8_t pin[6]) {
    WCHAR pass[6]; for (int i = 0; i < 6; i++) pass[i] = pin[i];
    return pBluetoothAuthenticateDevice(NULL, radio, info, pass, 6);
}
/* the binary way: BluetoothAuthenticateDeviceEx, answering Windows' PIN request from our
   callback with the 6 bytes as they are. Run on its own thread with a time limit (an earlier
   version of this hung on the user's PC). */
typedef struct {
    HANDLE radio; BLUETOOTH_DEVICE_INFO info; uint8_t pin[6];
    volatile LONG asked; DWORD answer, result; HANDLE done;
} binpin_t;
static BOOL CALLBACK binpin_cb(LPVOID pv, PBLUETOOTH_AUTHENTICATION_CALLBACK_PARAMS p) {
    binpin_t *c = (binpin_t *)pv;
    BLUETOOTH_AUTHENTICATE_RESPONSE r; memset(&r, 0, sizeof r);
    r.bthAddressRemote = p->deviceInfo.Address;
    r.authMethod = p->authenticationMethod;
    if (p->authenticationMethod == BLUETOOTH_AUTHENTICATION_METHOD_LEGACY) { memcpy(r.pinInfo.pin, c->pin, 6); r.pinInfo.pinLength = 6; }
    else if (p->authenticationMethod == BLUETOOTH_AUTHENTICATION_METHOD_PASSKEY) r.passkeyInfo.passkey = p->Passkey;
    else r.numericCompInfo.NumericValue = p->Numeric_Value;   /* (yes to numeric comparison / notification) */
    c->answer = pBluetoothSendAuthenticationResponseEx(NULL, &r);
    InterlockedIncrement(&c->asked);
    rt_log("wm", "pairing: Windows asked for the PIN (method %d) -> answered %lu", (int)p->authenticationMethod, c->answer);
    return TRUE;
}
static DWORD WINAPI binpin_thread(LPVOID pv) {
    binpin_t *c = (binpin_t *)pv;
    HBLUETOOTH_AUTHENTICATION_REGISTRATION reg = NULL;
    DWORD e = pBluetoothRegisterForAuthenticationEx(&c->info, &reg, binpin_cb, c);
    if (e != ERROR_SUCCESS) { rt_log("wm", "pairing: register for authentication -> %lu", e); c->result = e; SetEvent(c->done); return 0; }
    c->result = pBluetoothAuthenticateDeviceEx(NULL, c->radio, &c->info, NULL, MITMProtectionNotRequired);
    pBluetoothUnregisterAuthentication(reg);
    SetEvent(c->done);
    return 0;
}
static DWORD pair_binary_pin(HANDLE radio, BLUETOOTH_DEVICE_INFO *info, const uint8_t pin[6]) {
    if (!pBluetoothRegisterForAuthenticationEx || !pBluetoothAuthenticateDeviceEx || !pBluetoothSendAuthenticationResponseEx || !pBluetoothUnregisterAuthentication)
        return ERROR_NOT_SUPPORTED;
    binpin_t *c = (binpin_t *)calloc(1, sizeof *c);       /* (left behind if Windows never answers) */
    c->radio = radio; c->info = *info; memcpy(c->pin, pin, 6); c->done = CreateEventA(NULL, TRUE, FALSE, NULL);
    HANDLE t = CreateThread(NULL, 0, binpin_thread, c, 0, NULL);
    if (!t) { CloseHandle(c->done); free(c); return GetLastError(); }
    CloseHandle(t);
    if (WaitForSingleObject(c->done, 20000) != WAIT_OBJECT_0) {
        rt_log("wm", "pairing: no answer from Windows in 20 s (asked for the PIN: %ld)", c->asked);
        return WAIT_TIMEOUT;
    }
    DWORD r = c->result;
    if (r == ERROR_SUCCESS) *info = c->info;
    rt_log("wm", "pairing: binary PIN -> %lu (Windows asked for it: %ld)", r, c->asked);
    CloseHandle(c->done); free(c);
    return r;
}
/* SYNC button pairing: the PIN is the PC's address (as stored, reversed). 1 = paired */
static int pair_sync(HANDLE radio, BLUETOOTH_DEVICE_INFO *info, const uint8_t pin[6]) {
    int zero = 0; for (int i = 0; i < 6; i++) if (!pin[i]) zero = 1;
    DWORD e;
    if (!zero) {
        e = pair_string_pin(radio, info, pin);
        rt_log("wm", "pairing: authenticate (PIN as text) -> %lu", e);
        if (e == ERROR_SUCCESS) return 1;
    }
    e = pair_binary_pin(radio, info, pin);
    if (e == ERROR_SUCCESS) return 1;
    if (zero && e == ERROR_NOT_SUPPORTED) {                 /* (no Ex API: the text way is all there is) */
        e = pair_string_pin(radio, info, pin);
        rt_log("wm", "pairing: authenticate (PIN as text) -> %lu", e);
        if (e == ERROR_SUCCESS) return 1;
    }
    return 0;
}
static int is_wiimote_name(const WCHAR *n) { return !wcsncmp(n, L"Nintendo RVL-CNT-01", 19); }
static void addr_text(const BLUETOOTH_ADDRESS *a, char *s) {
    sprintf(s, "%02X:%02X:%02X:%02X:%02X:%02X", a->rgBytes[5], a->rgBytes[4], a->rgBytes[3], a->rgBytes[2], a->rgBytes[1], a->rgBytes[0]);
}
/* remotes Windows remembers but can't use (not connected, not authenticated): forget them, as
   Dolphin does - Windows can't reconnect them and they'd stand in the way of pairing */
static void remove_unusable(HANDLE radio) {
    BLUETOOTH_DEVICE_SEARCH_PARAMS sp; memset(&sp, 0, sizeof sp);
    sp.dwSize = sizeof sp; sp.fReturnAuthenticated = TRUE; sp.fReturnRemembered = TRUE; sp.fReturnUnknown = TRUE;
    sp.fReturnConnected = TRUE; sp.fIssueInquiry = FALSE; sp.hRadio = radio;
    BLUETOOTH_DEVICE_INFO info; memset(&info, 0, sizeof info); info.dwSize = sizeof info;
    HBLUETOOTH_DEVICE_FIND df = pBluetoothFindFirstDevice(&sp, &info);
    if (!df) return;
    do {
        if (!is_wiimote_name(info.szName) || !info.fRemembered || info.fConnected || info.fAuthenticated) continue;
        char a[20]; addr_text(&info.Address, a);
        rt_log("wm", "pairing: removing unusable pairing of %s -> %lu", a, pBluetoothRemoveDevice(&info.Address));
    } while (pBluetoothFindNextDevice(df, &info));
    pBluetoothFindDeviceClose(df);
}
static DWORD WINAPI pair_thread(LPVOID unused) {
    (void)unused;
    BLUETOOTH_FIND_RADIO_PARAMS rp = {sizeof rp};
    HANDLE radio = NULL;
    HBLUETOOTH_RADIO_FIND rf = pBluetoothFindFirstRadio(&rp, &radio);
    if (!rf) { pair_set(-1, "No Bluetooth on this PC (or it is switched off)"); InterlockedExchange(&pair_running, 0); return 0; }
    pBluetoothFindRadioClose(rf);
    BLUETOOTH_RADIO_INFO ri; memset(&ri, 0, sizeof ri); ri.dwSize = sizeof ri;
    if (pBluetoothGetRadioInfo(radio, &ri) != ERROR_SUCCESS) { pair_set(-1, "Can't read this PC's Bluetooth address"); CloseHandle(radio); InterlockedExchange(&pair_running, 0); return 0; }
    char host[20]; addr_text(&ri.address, host);
    rt_log("wm", "pairing: PC Bluetooth address %s", host);
    remove_unusable(radio);
    while (pair_on) {
        if (pair_st != 3) pair_set(1, "Press the red SYNC button on the Wii Remote (in the battery compartment)");
        BLUETOOTH_DEVICE_SEARCH_PARAMS sp; memset(&sp, 0, sizeof sp);
        sp.dwSize = sizeof sp; sp.fReturnAuthenticated = TRUE; sp.fReturnRemembered = TRUE; sp.fReturnUnknown = TRUE;
        sp.fReturnConnected = TRUE; sp.fIssueInquiry = TRUE; sp.cTimeoutMultiplier = 2; sp.hRadio = radio;
        BLUETOOTH_DEVICE_INFO info; memset(&info, 0, sizeof info); info.dwSize = sizeof info;
        HBLUETOOTH_DEVICE_FIND df = pBluetoothFindFirstDevice(&sp, &info);
        if (!df) { Sleep(200); continue; }
        do {
            if (!pair_on || !is_wiimote_name(info.szName) || info.fConnected) continue;   /* (connected: in use) */
            char a[20]; addr_text(&info.Address, a);
            rt_log("wm", "pairing: found %s (remembered %d, authenticated %d)", a, info.fRemembered, info.fAuthenticated);
            pair_set(2, "Pairing Wii Remote %s...", a);
            if (info.fRemembered) {                         /* an old pairing the remote may have lost: start over */
                pBluetoothRemoveDevice(&info.Address);
                info.fRemembered = info.fAuthenticated = FALSE;
            }
            /* SYNC button: PIN = the PC's address. (Only that: the remote's own address is for 1+2,
               and the wrong PIN makes Windows drop the remote.) */
            int ok = pair_sync(radio, &info, ri.address.rgBytes);
            if (ok) {                                       /* "must be done to make the remote remember the pairing" (Dolphin) */
                DWORD n = 0, e = pBluetoothEnumerateInstalledServices(radio, &info, &n, NULL);
                if (e != ERROR_SUCCESS && e != ERROR_MORE_DATA) rt_log("wm", "pairing: enumerate services -> %lu", e);
            }
            /* the HID service on either way, as Dolphin does: without pairing the remote still
               connects, for this session */
            DWORD e = pBluetoothSetServiceState(radio, &info, &hid_service, BLUETOOTH_SERVICE_ENABLE);
            rt_log("wm", "pairing: HID service -> %lu", e);
            if (!ok && e != ERROR_SUCCESS) { pair_set(-1, "Pairing %s failed - press SYNC again", a); Sleep(1500); continue; }
            EnterCriticalSection(&wm_lock); pair_last_addr = info.Address.ullLong; pair_gen++; LeaveCriticalSection(&wm_lock);
            pair_set(3, ok ? "Paired %s - it will reconnect with any button from now on" :
                             "Connected %s for this session only (pairing failed) - press SYNC to try again", a);
        } while (pair_on && pBluetoothFindNextDevice(df, &info));
        pBluetoothFindDeviceClose(df);
    }
    CloseHandle(radio);
    InterlockedExchange(&pair_running, 0);
    return 0;
}
int plat_wm_pair_supported(void) { hid_load(); return bt_load(); }
void plat_wm_pair(int on) {
    if (plat_hidden() || !plat_wm_pair_supported()) return;
    InterlockedExchange(&pair_on, on ? 1 : 0);
    if (on) {
        pair_st = 0;
        if (!InterlockedExchange(&pair_running, 1)) CreateThread(NULL, 0, pair_thread, NULL, 0, NULL);
    } else { pair_st = 0; pair_msg[0] = 0; }
}
int plat_wm_pair_state(char *msg, int n) {
    if (!plat_wm_pair_supported()) { if (msg && n) snprintf(msg, n, "Pairing isn't available on this PC"); return -1; }
    EnterCriticalSection(&wm_lock);
    int st = pair_on ? pair_st : 0;
    if (msg && n) snprintf(msg, n, "%s", pair_on ? pair_msg : "");
    LeaveCriticalSection(&wm_lock);
    return st;
}
uint64_t plat_wm_pair_last(unsigned *gen) {
    if (fwm_count() > 0) return fwm_pair_last(gen);
    *gen = 0;
    if (!hid_load()) return 0;                       /* (sets up wm_lock - this can be the first plat_wm call) */
    EnterCriticalSection(&wm_lock);
    uint64_t a = pair_last_addr; *gen = pair_gen;
    LeaveCriticalSection(&wm_lock);
    return a;
}
int plat_wm_forget(uint64_t addr) {
    if (!plat_wm_pair_supported() || !addr) return 0;
    BLUETOOTH_ADDRESS a; a.ullLong = addr;
    DWORD e = pBluetoothRemoveDevice(&a);
    rt_log("wm", "forget %012llX -> %lu", (unsigned long long)addr, e);
    return e == ERROR_SUCCESS;
}

/* closing the game: drop the Bluetooth link of every Wii Remote - a remote switches itself off
   when its link goes (it stays paired, and any button connects it again next time). Windows has
   no public call for it; IOCTL_BTH_DISCONNECT_DEVICE on the radio (as DS4Windows does for its
   controllers) takes the remote's address. The remotes: the ones we have open, plus any other
   connected "Nintendo RVL-CNT-01" Windows knows of. */
#define IOCTL_BTH_DISCONNECT_DEVICE_ 0x41000C   /* CTL_CODE(FILE_DEVICE_BLUETOOTH, 3, METHOD_BUFFERED, FILE_ANY_ACCESS) */
#define WM_MAX_ADDRS 32
#define WM_OFF_TIMEOUT_MS 3000                  /* a Bluetooth call that doesn't come back doesn't hold the closing */
#define WM_OFF_SETTLE_MS 100                    /* (let the disconnects go out) */
static DWORD WINAPI wm_off_thread(LPVOID unused) {
    (void)unused;
    uint64_t addrs[WM_MAX_ADDRS]; int n = 0;
    if (TryEnterCriticalSection(&wm_lock)) {                /* (after a crash it may be held: Windows' list below still has them) */
        for (int i = 0; i < WMDEV; i++) if (WD[i].alive && WD[i].addr && n < WM_MAX_ADDRS) addrs[n++] = WD[i].addr;
        LeaveCriticalSection(&wm_lock);
    }
    if (!bt_load()) { rt_log("wm", "closing: no Bluetooth API - %d Wii Remote%s left on", n, n == 1 ? "" : "s"); return 0; }
    BLUETOOTH_FIND_RADIO_PARAMS rp = {sizeof rp};
    HANDLE radio = NULL;
    HBLUETOOTH_RADIO_FIND rf = pBluetoothFindFirstRadio(&rp, &radio);
    if (!rf) { rt_log("wm", "closing: no Bluetooth radio - %d Wii Remote%s left on", n, n == 1 ? "" : "s"); return 0; }
    int off = 0, tried = 0;
    do {
        uint64_t mine[WM_MAX_ADDRS]; int m = n; memcpy(mine, addrs, sizeof(uint64_t) * n);
        BLUETOOTH_DEVICE_SEARCH_PARAMS sp; memset(&sp, 0, sizeof sp);   /* (no inquiry: what Windows knows now) */
        sp.dwSize = sizeof sp; sp.fReturnConnected = TRUE; sp.fReturnAuthenticated = TRUE; sp.fReturnRemembered = TRUE; sp.hRadio = radio;
        BLUETOOTH_DEVICE_INFO info; memset(&info, 0, sizeof info); info.dwSize = sizeof info;
        HBLUETOOTH_DEVICE_FIND df = pBluetoothFindFirstDevice(&sp, &info);
        if (df) {
            do {
                if (!info.fConnected || !is_wiimote_name(info.szName)) continue;
                int dup = 0; for (int k = 0; k < m; k++) if (mine[k] == info.Address.ullLong) dup = 1;
                if (!dup && m < WM_MAX_ADDRS) mine[m++] = info.Address.ullLong;
            } while (pBluetoothFindNextDevice(df, &info));
            pBluetoothFindDeviceClose(df);
        }
        rt_log("wm", "closing: %d Wii Remote%s on this radio (%d open in the game)", m, m == 1 ? "" : "s", n);
        for (int k = 0; k < m; k++) {
            ULONGLONG a = mine[k]; DWORD got = 0;
            BOOL ok = DeviceIoControl(radio, IOCTL_BTH_DISCONNECT_DEVICE_, &a, sizeof a, NULL, 0, &got, NULL);
            rt_log("wm", "closing: Wii Remote %012llX off -> %s", (unsigned long long)a, ok ? "ok" : "failed");
            if (!ok) rt_log("wm", "closing: (error %lu)", GetLastError());
            if (ok) off++;
            tried++;
        }
        CloseHandle(radio); radio = NULL;
    } while (pBluetoothFindNextRadio && pBluetoothFindNextRadio(rf, &radio));
    pBluetoothFindRadioClose(rf);
    if (!tried) rt_log("wm", "closing: no Wii Remote connected");
    if (off) Sleep(WM_OFF_SETTLE_MS);
    return 0;
}
/* the remotes off (once, from whichever way the game closes; any thread) */
static void wm_shutdown(void) {
    static volatile LONG done;
    if (plat_hidden() || !hid_load() || InterlockedExchange(&done, 1)) return;
    HANDLE t = CreateThread(NULL, 0, wm_off_thread, NULL, 0, NULL);
    if (!t) { wm_off_thread(NULL); return; }
    if (WaitForSingleObject(t, WM_OFF_TIMEOUT_MS) != WAIT_OBJECT_0) rt_log("wm", "closing: Bluetooth didn't answer in %d ms - closing anyway", WM_OFF_TIMEOUT_MS);
    CloseHandle(t);
}

void wm_shutdown_crash(void) { wm_shutdown(); }

/* start a fresh copy of the game (same exe, same folder) and quit this one */
void plat_restart(void) {
    mods_started();
    char exe[MAX_PATH]; GetModuleFileNameA(NULL, exe, sizeof exe);
    STARTUPINFOA si; PROCESS_INFORMATION pi; memset(&si, 0, sizeof si); si.cb = sizeof si; memset(&pi, 0, sizeof pi);
    char cmd[MAX_PATH + 4]; snprintf(cmd, sizeof cmd, "\"%s\"", exe);
    if (CreateProcessA(exe, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) { CloseHandle(pi.hThread); CloseHandle(pi.hProcess); }
    else rt_log("win", "restart failed (%lu)", GetLastError());
    if (prof_on) prof_write();
    ExitProcess(0);
}
