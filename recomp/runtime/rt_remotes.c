/* rt_remotes.c - the four player slots and what plays in each: a real Wii Remote, the keyboard,
 * a controller (rt_pads.c), or nothing.
 *
 * The slots are the game's four Wii Remotes (WPAD channels, rt_wiimote.c: a real remote's reports
 * pass straight through, the keyboard and controllers drive an emulated one).
 *
 * A remote that connects takes the next free slot (the lowest one without the keyboard or another
 * remote); when it disconnects, its slot is free again. Remote positions aren't remembered - only
 * which remotes we know (paired; they reconnect with any button). Options > Controls (rt_menu.c)
 * can move things around for the session: Left/Right on a slot picks the keyboard, a remote or
 * none (swapping with the slot that had it); a remote set to none sits out (no light) until it
 * disconnects or is picked again. wiimotes.ini (next to settings.ini) keeps "keyboard = N" (the
 * keyboard's slot, which is remembered) and "known = <address>" per known remote. The keyboard
 * is always in exactly one slot (player 1 at first), so keyboard + 3 remotes works. While player
 * 1's slot has nothing connected, the keyboard drives player 1 too (the game's own menus listen
 * to player 1 only).
 *
 * A controller works like a remote, with one difference: the first one plays together with the
 * keyboard, in the keyboard's slot (kb_pad) - plugged in, it plays player 1 at once. The next ones
 * take free slots. Controls can give it a slot of its own, or put it back with the keyboard; which
 * of the two is remembered ("controller = keyboard" / "own" in wiimotes.ini).
 *
 * Our menus (title list, Options, Controls) read player 1's device and the keyboard together;
 * the game gets each slot's own buttons, and players 2-4 nothing while our menus are up.
 *
 * Player lights: a remote shows its player's number (the game's dRemoconMng_c keeps player ->
 * channel), one light each (1000, 0100, 0010, 0001). */
#include "rt.h"

#define NSLOT RT_PLAYERS
enum { A_NONE, A_KEYBOARD, A_REMOTE, A_NET, A_PAD };   /* A_NET: a player online (rt_net.c), on the host */
typedef struct { int kind; uint64_t addr; } assign_t;
static assign_t A[NSLOT];                     /* (addr: the remote's address, or the controller's key) */
static int same_dev(const assign_t *a, int kind, uint64_t addr) { return a->kind == kind && ((kind != A_REMOTE && kind != A_PAD) || a->addr == addr); }
void remotes_state_loaded(void) {}            /* what belongs in each slot */
#define NKNOWN 16
static uint64_t K[NKNOWN];           /* every remote we know (paired or put in a slot) until it's forgotten */
static int nknown;
static void know(uint64_t a) {
    if (!a) return;
    for (int i = 0; i < nknown; i++) if (K[i] == a) return;
    if (nknown < NKNOWN) K[nknown++] = a;
}
static void unknow(uint64_t a) { for (int i = 0; i < nknown; i++) if (K[i] == a) { K[i] = K[--nknown]; return; } }

typedef struct {
    int dev;                         /* platform device id in this slot now, -1 = none */
    uint64_t addr;                   /* its Bluetooth address (0 = unknown) */
    int temp;                        /* a remote with no address, here for now (not saved) */
    int pad;                         /* a controller: its source in rt_input.c (0: a real remote) */
    uint8_t led_sent, rumble;        /* lights last sent (0xFF: none yet), rumble bit of its last output */
    uint8_t ax, ay, az, have_accel;  /* online game: last accelerometer reading */
    int shake;                       /* online game: polls of shake left */
} slot_t;
static slot_t S[NSLOT];

#define NFREE 8
typedef struct { int dev; uint64_t addr; uint8_t led_sent; int pad; } free_t;
static free_t F[NFREE];              /* connected remotes with no slot (set to none, or no slot free) */
static int nfree;
static int parked[NFREE], nparked;   /* devices set to none in Controls: they stay out until they disconnect */
static int is_parked(int dev) { for (int i = 0; i < nparked; i++) if (parked[i] == dev) return 1; return 0; }
static void park(int dev) { if (dev >= 0 && !is_parked(dev) && nparked < NFREE) parked[nparked++] = dev; }
static void unpark(int dev) { for (int i = 0; i < nparked; i++) if (parked[i] == dev) { parked[i] = parked[--nparked]; return; } }
static int inited;
/* the controller that plays together with the keyboard, in its slot */
static uint64_t kb_pad; static int kb_pad_src;               /* its key (0: none), its source */
static int kb_share = 1;                                    /* the first one that connects does */

/* ---- wiimotes.ini ---- */
static void ini_path(char *p, size_t n) { snprintf(p, n, "%s/wiimotes.ini", g_root); }
static int keyboard_slot(void) { for (int i = 0; i < NSLOT; i++) if (A[i].kind == A_KEYBOARD) return i; return -1; }
static void save_memory(void) {
    char p[1200]; ini_path(p, sizeof p);
    FILE *f = fopen(p, "w"); if (!f) { rt_log("remotes", "can't write %s", p); return; }
    fprintf(f, "# Controllers (Options > Controls). keyboard = the keyboard's player slot; known = the Wii\n"
               "# Remotes paired with this PC (a remote takes the next free slot when it connects).\n"
               "# controller = keyboard: the first controller plays together with the keyboard; own: in a\n"
               "# slot of its own. Written by the game.\n");
    fprintf(f, "keyboard = %d\ncontroller = %s\n", keyboard_slot() + 1, kb_share ? "keyboard" : "own");
    for (int i = 0; i < nknown; i++) fprintf(f, "known = %012llX\n", (unsigned long long)K[i]);
    fclose(f);
}
static void load_memory(void) {
    char p[1200]; ini_path(p, sizeof p);
    FILE *f = fopen(p, "r");
    int resave = 0;
    if (f) {
        char line[256];
        while (fgets(line, sizeof line, f)) {
            int slot; char v[64];
            if (sscanf(line, " known = %63s", v) == 1) { know(strtoull(v, NULL, 16)); continue; }
            if (sscanf(line, " controller = %63s", v) == 1) { kb_share = strcmp(v, "own") != 0; continue; }
            if (sscanf(line, " keyboard = %d", &slot) == 1) { if (slot >= 1 && slot <= NSLOT && keyboard_slot() < 0) A[slot - 1].kind = A_KEYBOARD; continue; }
            if (sscanf(line, " slot%d = %63s", &slot, v) != 2 || slot < 1 || slot > NSLOT) continue;   /* (older files: slots) */
            resave = 1;
            if (!strcmp(v, "keyboard")) { if (keyboard_slot() < 0) A[slot - 1].kind = A_KEYBOARD; }
            else if (strcmp(v, "none")) know(strtoull(v, NULL, 16));
        }
        fclose(f);
    }
    if (keyboard_slot() < 0) { A[0].kind = A_KEYBOARD; resave = f != NULL; }
    if (resave) save_memory();
    rt_log("remotes", "keyboard: player slot %d; %d known Wii Remote%s", keyboard_slot() + 1, nknown, nknown == 1 ? "" : "s");
}
static void init(void) {
    if (inited) return;
    inited = 1;
    for (int i = 0; i < NSLOT; i++) { S[i].dev = -1; S[i].led_sent = 0xFF; }
    load_memory();
}

/* ---- players and lights ---- */
/* the game's player number (0-3) of the controller in slot s, -1 = not registered (yet) */
static int game_player(int s) {
    uint32_t rm = R32(0x8042A028u);                         /* dRemoconMng_c::m_instance: +4 connection per player */
    if (!rm) return -1;
    for (int p = 0; p < RT_PLAYERS; p++) { uint32_t con = R32(rm + 4 + 4 * p); if (con && R32(con + 4) == (uint32_t)s) return p; }   /* (dConnect_c +4: its channel) */
    return -1;
}
int remotes_player_of_slot(int s) { return s >= 0 && s < NSLOT ? game_player(s) : -1; }
uint8_t remotes_lights_for(int player) {                    /* bit 0 = light 1 */
    static const uint8_t pat[RT_PLAYERS] = {0x1, 0x2, 0x4, 0x8};
    return pat[player & (RT_PLAYERS - 1)];
}
static uint8_t slot_lights(int s) { int p = game_player(s); return remotes_lights_for(p >= 0 ? p : s); }
static void send_lights_to(int dev, uint8_t *sent, uint8_t rumble, uint8_t l) {
    if (l == *sent) return;
    uint8_t r[2] = {0x11, (uint8_t)((l << 4) | rumble)};
    plat_wm_write(dev, r, 2);
    *sent = l;
}

/* ---- devices coming and going ---- */
static int slot_of_dev(int dev) { for (int i = 0; i < NSLOT; i++) if (S[i].dev == dev) return i; return -1; }
static int slot_of_addr(int kind, uint64_t a) { for (int i = 0; i < NSLOT; i++) if (A[i].kind == kind && A[i].addr == a) return i; return -1; }
static int free_slot(void) { for (int i = 0; i < NSLOT; i++) if (A[i].kind == A_NONE && S[i].dev < 0) return i; return -1; }
static int known(uint64_t a) { for (int i = 0; i < nknown; i++) if (K[i] == a) return 1; return 0; }
static const char *pad_name(uint64_t key) {                 /* a connected controller's name (NULL: gone) */
    static pad_info p[INPUT_MAX_PADS]; int n = pads_list(p, INPUT_MAX_PADS);
    for (int i = 0; i < n; i++) if (p[i].key == key) return p[i].name;
    return NULL;
}
static void put_in_slot(int s, int dev, uint64_t addr, int temp, int pad) {
    memset(&S[s], 0, sizeof S[s]);
    S[s].dev = dev; S[s].addr = addr; S[s].temp = temp; S[s].led_sent = 0xFF; S[s].ax = S[s].ay = 0x80; S[s].az = 0x9A; S[s].pad = pad;
    if (pad) { const char *nm = pad_name(addr); rt_log("remotes", "%s -> player slot %d", nm ? nm : "controller", s + 1); return; }
    rt_log("remotes", "Wii Remote %012llX -> player slot %d", (unsigned long long)addr, s + 1);
    if (session_on()) { uint8_t r[3] = {0x12, 0x04, 0x31}; plat_wm_write(dev, r, 3); }   /* ours to drive: buttons + motion, continuous */
}
static void take_out(int s, const char *why) {
    rt_log("remotes", "%s %012llX out of player slot %d (%s)", S[s].pad ? "controller" : "Wii Remote", (unsigned long long)S[s].addr, s + 1, why);
    if (!strcmp(why, "disconnected") && same_dev(&A[s], S[s].pad ? A_PAD : A_REMOTE, S[s].addr)) { A[s].kind = A_NONE; A[s].addr = 0; }   /* (its slot is free again) */
    S[s].dev = -1; S[s].temp = 0; S[s].shake = 0; S[s].pad = 0;
}

/* online game: the remote's reports -> shake (its buttons: remotes_dev_buttons) */
static void pump_own(int s) {
    uint8_t r[23]; int n;
    while ((n = plat_wm_read(S[s].dev, r, sizeof r)) > 0) {
        if (r[0] == 0x20) { uint8_t q[3] = {0x12, 0x04, 0x31}; plat_wm_write(S[s].dev, q, 3); S[s].led_sent = 0xFF; }   /* (a status report resets the mode) */
        if ((r[0] == 0x31 || r[0] == 0x33 || r[0] == 0x35 || r[0] == 0x37) && n >= 6) {
            int d = abs(r[3] - S[s].ax) + abs(r[4] - S[s].ay) + abs(r[5] - S[s].az);
            if (S[s].have_accel && d > 90) S[s].shake = 12;  /* a sharp swing: a shake */
            S[s].ax = r[3]; S[s].ay = r[4]; S[s].az = r[5]; S[s].have_accel = 1;
        }
    }
}

/* a remote paired from the Controls screen: known from now on (it takes a slot when it connects) */
static void adopt_paired(void) {
    static unsigned seen;
    unsigned gen = 0; uint64_t a = plat_wm_pair_last(&gen);
    if (gen == seen) return;
    seen = gen;
    if (a && !known(a)) { know(a); save_memory(); rt_log("remotes", "paired %012llX: known", (unsigned long long)a); }
}

#define PAD_DEV  0x10000                                    /* a controller's device id: this + SDL's (a remote's are small) */
#define MAX_DEVS (INPUT_MAX_REMOTES + INPUT_MAX_PADS)
static uint64_t last_scan;
void remotes_update(void) {
    init();
    net_update();                                           /* (online play: rt_net.c) */
    uint64_t now = rt_now_ns();
    if (!last_scan || now - last_scan >= 100000000ull) {    /* 10 times a second */
        last_scan = now;
        adopt_paired();
        struct { int id; uint64_t addr; int pad; } devs[MAX_DEVS]; int n = 0;
        {   plat_wm_dev wm[INPUT_MAX_REMOTES]; int k = plat_wm_list(wm, INPUT_MAX_REMOTES);
            for (int i = 0; i < k; i++, n++) { devs[n].id = wm[i].id; devs[n].addr = wm[i].addr; devs[n].pad = 0; }
            pad_info p[INPUT_MAX_PADS]; k = pads_list(p, INPUT_MAX_PADS);
            for (int i = 0; i < k; i++, n++) { devs[n].id = PAD_DEV + p[i].id; devs[n].addr = p[i].key; devs[n].pad = p[i].source; } }
        for (int s = 0; s < NSLOT; s++) if (S[s].dev >= 0) {
            int still = 0; for (int k = 0; k < n; k++) if (devs[k].id == S[s].dev) still = 1;
            if (!still) take_out(s, "disconnected");
            else if (S[s].temp ? A[s].kind != A_NONE : !same_dev(&A[s], S[s].pad ? A_PAD : A_REMOTE, S[s].addr)) take_out(s, "moved");
        }
        for (int i = 0; i < nparked; i++) {                 /* (parked ones that left: forget the parking) */
            int still = 0; for (int k = 0; k < n; k++) if (devs[k].id == parked[i]) still = 1;
            if (!still) { parked[i] = parked[--nparked]; i--; }
        }
        {   int src = 0;                                    /* the keyboard's controller: still there? */
            for (int k = 0; k < n; k++) if (kb_pad && devs[k].pad && devs[k].addr == kb_pad) src = devs[k].pad;
            if (kb_pad && !src) { rt_log("remotes", "the keyboard's controller is gone"); kb_pad = 0; }
            kb_pad_src = src; }
        free_t old[NFREE]; int nold = nfree; memcpy(old, F, sizeof F);
        nfree = 0;
        for (int k = 0; k < n; k++) {
            int pad = devs[k].pad;
            if (slot_of_dev(devs[k].id) >= 0 || (pad && kb_pad == devs[k].addr)) continue;
            int s = devs[k].addr ? slot_of_addr(pad ? A_PAD : A_REMOTE, devs[k].addr) : -1;
            if (s >= 0 && S[s].dev < 0) { put_in_slot(s, devs[k].id, devs[k].addr, 0, pad); continue; }   /* (put there in Controls) */
            if (s < 0 && pad && kb_share && !kb_pad && !is_parked(devs[k].id)) {      /* the first controller: with the keyboard */
                kb_pad = devs[k].addr; kb_pad_src = pad;
                const char *nm = pad_name(kb_pad); rt_log("remotes", "%s -> player slot %d, with the keyboard", nm ? nm : "controller", keyboard_slot() + 1);
                continue;
            }
            if (s < 0 && !is_parked(devs[k].id) && (s = free_slot()) >= 0) {      /* the next free slot */
                if (pad) { A[s].kind = A_PAD; A[s].addr = devs[k].addr; put_in_slot(s, devs[k].id, devs[k].addr, 0, pad); }
                else if (devs[k].addr) {
                    A[s].kind = A_REMOTE; A[s].addr = devs[k].addr;
                    if (!known(devs[k].addr)) { know(devs[k].addr); save_memory(); }
                    put_in_slot(s, devs[k].id, devs[k].addr, 0, 0);
                } else put_in_slot(s, devs[k].id, 0, 1, 0); /* (no address: can't be known) */
                continue;
            }
            if (nfree < NFREE) {                            /* connected, but no slot: not used */
                uint8_t led = 0xFF;
                for (int j = 0; j < nold; j++) if (old[j].dev == devs[k].id) led = old[j].led_sent;
                if (led == 0xFF) rt_log("remotes", "%s %012llX connected, no player slot (%s)", pad ? "controller" : "Wii Remote", (unsigned long long)devs[k].addr, is_parked(devs[k].id) ? "set to none" : "all taken");
                F[nfree].dev = devs[k].id; F[nfree].addr = devs[k].addr; F[nfree].led_sent = led; F[nfree].pad = pad;
                nfree++;
            }
        }
        for (int s = 0; s < NSLOT; s++) if (S[s].dev >= 0) {
            if (S[s].pad) { int p = game_player(s); pads_set_player(S[s].pad, p >= 0 ? p : s); }
            else send_lights_to(S[s].dev, &S[s].led_sent, S[s].rumble, slot_lights(s)); }
        if (kb_pad_src) { int s = keyboard_slot(), p = game_player(s); pads_set_player(kb_pad_src, p >= 0 ? p : s); }
        for (int k = 0; k < nfree; k++) {                   /* no slot: no light (and keep its reports from piling up) */
            if (F[k].pad) { pads_set_player(F[k].pad, -1); F[k].led_sent = 0; continue; }
            send_lights_to(F[k].dev, &F[k].led_sent, 0, 0);
            uint8_t r[23]; while (plat_wm_read(F[k].dev, r, sizeof r) > 0) {}
        }
    }
    if (session_on()) for (int s = 0; s < NSLOT; s++) if (S[s].dev >= 0 && !S[s].pad) pump_own(s);   /* (online game: their buttons go online) */
}

/* An online game (rt_net.c session): the game's players are the session's (its player map), all
   played through emulated remotes with the buttons everyone agreed on for the field; this PC's own
   remotes and keyboard only feed this PC's players' buttons into the session. */
int remotes_slot_dev(int s) { init(); return s >= 0 && s < NSLOT && !session_on() && !S[s].pad ? S[s].dev : -1; }
/* the controller playing in slot s (its source in rt_input.c, 0 = none), and its buttons this field */
static int slot_pad(int s) { return S[s].pad ? S[s].pad : A[s].kind == A_KEYBOARD ? kb_pad_src : 0; }
static uint32_t pad_buttons(int s) { int p = slot_pad(s); return p ? input_buttons(p) : 0; }
int remotes_slot_keyboard(int s) { init(); return s >= 0 && s < NSLOT && A[s].kind == A_KEYBOARD; }
/* the slot is played without a real remote of its own: the keyboard, a controller, or an online player */
int remotes_slot_emulated(int s) { init(); if (session_on()) return session_slot_active(s); return s >= 0 && s < NSLOT && (A[s].kind == A_KEYBOARD || A[s].kind == A_NET || S[s].pad); }

/* ---- online (rt_net.c) ---- */
static uint32_t dev_btn[NSLOT];      /* the last buttons of each slot's own remote (for sending them online) */
/* host: free player slots for an online player's controllers; returns how many it got */
int remotes_net_take(int count, int *slots) {
    init();
    int got = 0;
    for (int i = 0; i < NSLOT && got < count; i++)
        if (A[i].kind == A_NONE && S[i].dev < 0) { A[i].kind = A_NET; A[i].addr = 0; slots[got++] = i; rt_log("remotes", "player slot %d: online", i + 1); }
    for (int k = got; k < count; k++) slots[k] = -1;
    return got;
}
void remotes_net_release(int s) { init(); if (s >= 0 && s < NSLOT && A[s].kind == A_NET) { A[s].kind = A_NONE; rt_log("remotes", "player slot %d: free again", s + 1); } }
/* client: this PC's players (the keyboard and its connected remotes, in slot order) */
static int local_slot(int p) {
    int k = 0;
    for (int i = 0; i < NSLOT; i++) if (A[i].kind == A_KEYBOARD || S[i].dev >= 0) { if (k == p) return i; k++; }
    return -1;
}
int remotes_local_slot(int p) { init(); return local_slot(p); }
/* the buttons of slot s's own controller now (menus that each controller drives: Who's playing?) */
uint32_t remotes_slot_raw(int s) {
    init();
    if (s < 0 || s >= NSLOT) return 0;
    uint32_t b = 0;
    if (A[s].kind == A_KEYBOARD || (s == 0 && S[0].dev < 0 && keyboard_slot() < 0)) b |= plat_buttons();
    if (S[s].dev >= 0) b |= dev_btn[s];
    return (b | pad_buttons(s)) & INPUT_BUTTONS;
}
int remotes_local_players(void) { init(); int n = 0; while (local_slot(n) >= 0) n++; return n ? n : 1; }
uint32_t remotes_local_buttons(int p) {
    init();
    int s = local_slot(p);
    if (s < 0) return p == 0 ? plat_buttons() : 0;            /* (nothing set up: the keyboard plays player 1) */
    if (session_on()) {                                     /* (online game: its remotes are pumped here) */
        uint32_t b = input_merge(pad_buttons(s), A[s].kind == A_KEYBOARD ? plat_buttons() : 0);
        if (S[s].dev >= 0 && !S[s].pad) b |= remotes_dev_buttons(S[s].dev) | (S[s].shake > 0 ? INPUT_SHAKE : 0);
        if (S[s].shake > 0) S[s].shake--;
        return b;
    }
    uint32_t b = input_merge(pad_buttons(s), A[s].kind == A_KEYBOARD ? plat_buttons() : 0);
    return S[s].dev >= 0 && !S[s].pad ? input_merge(b, dev_btn[s]) : b;
}
int remotes_read(int dev, uint8_t *r, int max) { return plat_wm_read(dev, r, max); }
uint32_t remotes_dev_buttons(int dev) { return input_buttons(plat_wm_source(dev)); }
void remotes_write(int dev, const uint8_t *r, int len) {
    int s = slot_of_dev(dev);
    uint8_t b[23]; if (len > 23) len = 23; memcpy(b, r, len);
    if (s >= 0 && len >= 2) {
        S[s].rumble = b[1] & 1;
        if (b[0] == 0x11) { uint8_t l = slot_lights(s); b[1] = (uint8_t)((b[1] & 0x0F) | (l << 4)); S[s].led_sent = l; }   /* our player lights */
    }
    plat_wm_write(dev, b, len);
}

/* the game's rumble for an emulated remote: the controller in that slot */
void remotes_rumble(int s, int on) {
    if (g_resim || s < 0 || s >= NSLOT) return;
    if (session_on()) { int l = session_slot_local(s); if (l < 0 || (s = local_slot(l)) < 0) return; }   /* (online: this PC's player in it) */
    int p = slot_pad(s); if (p) pads_rumble(p, on);
}

/* ---- buttons for the game ---- */
static uint32_t menu_out RT_STATE;   /* player 1 + keyboard, through our menus' filter (the game sees it: in a save state) */
/* the buttons slot s's game controller sends: its device's (`device`: a real remote's core
   buttons, 0 if none) plus the keyboard's if the keyboard is in this slot. Slot 0 (asked every
   update) runs our menus' filter on player 1's buttons together with the keyboard's. */
static uint32_t game_buttons(int s, uint32_t device);
uint32_t remotes_game_buttons(int s, uint32_t device) {   /* (RT_BTN_TRACE: logs each slot's buttons when they change) */
    static int tr = -1; static uint32_t last[NSLOT];
    if (s >= 0 && s < NSLOT) dev_btn[s] = device;
    if (tr < 0) tr = getenv("RT_BTN_TRACE") != NULL;
    uint32_t b = game_buttons(s, device);
    if (tr && s >= 0 && s < NSLOT && b != last[s]) { rt_log("remotes", "slot %d buttons %05X (frame %llu)", s + 1, b, (unsigned long long)g_frames_presented); last[s] = b; }
    return b;
}
static uint32_t game_buttons(int s, uint32_t device) {
    init();
    if (s < 0 || s >= NSLOT) return 0;
    if (session_on()) {                                     /* online game: everyone's agreed buttons; our menus run on */
        uint32_t b = session_slot_buttons(s);               /* player 1's on every PC alike, so they stay the same too */
        if (s == 0) { menu_out = menu_filter_buttons(b & INPUT_BUTTONS); return menu_owns_input() ? menu_out : menu_out | (b & INPUT_TILT_MASK); }
        return menu_owns_input() ? 0 : b;
    }
    uint32_t kb = g_det ? det_keyboard() : plat_buttons();   /* (deterministic: as latched for this field) */
    int kb_here = A[s].kind == A_KEYBOARD || (s == 0 && S[0].dev < 0);   /* (player 1 with nothing connected: the keyboard) */
    if (!g_det) device = input_merge(device, pad_buttons(s));   /* (a recording is the keyboard's buttons only) */
    uint32_t tilt = input_merge(device, kb_here ? kb : 0) & INPUT_TILT_MASK;   /* (apart: it isn't a button for the menus) */
    device &= INPUT_BUTTONS; kb &= INPUT_BUTTONS;
    uint32_t mine = device | (kb_here ? kb : 0);
    if (s == 0) {
        menu_out = menu_filter_buttons(mine | kb);
        return (menu_out & ~(kb & ~mine)) | (menu_owns_input() ? 0 : tilt);   /* (our menus' own presses, e.g. the title's "2", go to player 1) */
    }
    if (menu_owns_input()) return 0;
    if (A[s].kind == A_NET) return net_slot_buttons(s);
    return (kb_here ? (menu_out & kb) | device : device) | tilt;   /* (the keyboard: the same "held since the menu" filter) */
}

/* ---- for the Controls screen ---- */
/* what slot s holds: kind (REMOTES_NONE / _KEYBOARD / _REMOTE), the remote's address, whether
   it's connected now, the game's player number (-1: not in the game). For a controller (_PAD) the
   address is its key; for the keyboard, the key of the controller that plays with it (0: none) */
const char *remotes_pad_name(uint64_t key) { const char *n = key ? pad_name(key) : NULL; return n ? n : "Controller"; }
void remotes_slot_info(int s, int *kind, uint64_t *addr, int *connected, int *player) {
    init();
    *kind = S[s].temp ? A_REMOTE : A[s].kind;
    *addr = A[s].kind == A_KEYBOARD ? kb_pad : A[s].kind == A_REMOTE || A[s].kind == A_PAD ? A[s].addr : S[s].addr;
    *connected = S[s].dev >= 0 || A[s].kind == A_KEYBOARD || A[s].kind == A_NET;
    *player = game_player(s);
}
/* is a remote with this address connected now (in a slot or not)? */
int remotes_addr_connected(uint64_t a) {
    for (int s = 0; s < NSLOT; s++) if (S[s].dev >= 0 && S[s].addr == a) return 1;
    for (int k = 0; k < nfree; k++) if (F[k].addr == a) return 1;
    return 0;
}
/* connected remotes and controllers that have no slot */
int remotes_unassigned(uint64_t *addrs, int max) { init(); int n = 0; for (int k = 0; k < nfree && n < max; k++) addrs[n++] = F[k].addr; return n; }
/* the choices for a slot, in order: none, keyboard, the keyboard together with each controller,
   each controller, every known remote (in a slot, or connected without one) */
int remotes_choices(int *kinds, uint64_t *addrs, int max) {
    init();
    int n = 0;
    if (n < max) { kinds[n] = A_NONE; addrs[n++] = 0; }
    if (n < max) { kinds[n] = A_KEYBOARD; addrs[n++] = 0; }
    pad_info p[INPUT_MAX_PADS]; int np = pads_list(p, INPUT_MAX_PADS);
    for (int i = 0; i < np && n < max; i++) { kinds[n] = A_KEYBOARD; addrs[n++] = p[i].key; }
    for (int i = 0; i < np && n < max; i++) { kinds[n] = A_PAD; addrs[n++] = p[i].key; }
    int first = n;
    for (int i = 0; i < nknown && n < max; i++) { kinds[n] = A_REMOTE; addrs[n++] = K[i]; }
    for (int k = 0; k < nfree && n < max; k++) if (F[k].addr && !F[k].pad) {
        int dup = 0; for (int i = 0; i < nknown; i++) if (K[i] == F[k].addr) dup = 1;
        if (!dup) { kinds[n] = A_REMOTE; addrs[n++] = F[k].addr; }
    }
    for (int i = first + 1; i < n; i++)                             /* the remotes by address: the same order whatever slot they're in */
        for (int j = i; j > first && addrs[j - 1] > addrs[j]; j--) { uint64_t t = addrs[j]; addrs[j] = addrs[j - 1]; addrs[j - 1] = t; }
    return n;
}
/* put a device (kind/addr) in slot s; the slot that had it gets s's old device (a swap). The
   keyboard can't be left out: a slot holding it can only swap it away. 1 = changed */
int remotes_assign(int s, int kind, uint64_t addr) {
    init();
    if (s < 0 || s >= NSLOT) return 0;
    if (same_dev(&A[s], kind, addr) && (kind != A_KEYBOARD || addr == kb_pad)) return 0;
    if (A[s].kind == A_NET) return 0;                                   /* (an online player's slot) */
    if (kind == A_KEYBOARD) {                               /* alone, or together with a controller (addr) */
        if (addr) {                                         /* (which leaves its own slot) */
            int p = slot_of_addr(A_PAD, addr);
            if (p >= 0) { A[p].kind = A_NONE; A[p].addr = 0; }
            for (int k = 0; k < nfree; k++) if (F[k].pad && F[k].addr == addr) unpark(F[k].dev);
        }
        kb_pad = addr; kb_pad_src = 0; kb_share = addr != 0; last_scan = 0;   /* (one it had takes a slot of its own) */
        if (A[s].kind == A_KEYBOARD) {
            save_memory(); rt_log("remotes", "player slot %d: the keyboard%s%s", s + 1, addr ? " with " : "", addr ? remotes_pad_name(addr) : "");
            return 1;
        }
    }
    if (kind == A_PAD && addr == kb_pad) { kb_pad = 0; kb_pad_src = 0; kb_share = 0; }
    if (kind == A_NONE && A[s].kind == A_KEYBOARD) return 0;
    int from = -1;
    if (kind != A_NONE) for (int i = 0; i < NSLOT; i++) if (i != s && same_dev(&A[i], kind, addr)) from = i;
    if (from < 0 && A[s].kind == A_KEYBOARD)
        for (int i = 0; i < NSLOT; i++) if (i != s && A[i].kind == A_NONE && S[i].dev < 0) { from = i; break; }   /* (prefer a slot nothing's in) */
    if (from < 0 && A[s].kind == A_KEYBOARD) {              /* the keyboard gives way: to the first empty slot */
        for (int i = 0; i < NSLOT && from < 0; i++) if (i != s && A[i].kind == A_NONE) from = i;
        if (from < 0) return 0;
    }
    assign_t old = A[s];
    if ((old.kind == A_REMOTE || old.kind == A_PAD) && from < 0 && S[s].dev >= 0) park(S[s].dev);   /* (the remote it had sits out) */
    if (kind == A_NONE && S[s].temp) park(S[s].dev);
    if (kind == A_REMOTE || kind == A_PAD) for (int k = 0; k < nfree; k++) if (F[k].addr == addr) unpark(F[k].dev);
    A[s].kind = kind; A[s].addr = kind == A_REMOTE || kind == A_PAD ? addr : 0;
    if (kind == A_REMOTE) know(addr);
    if (from >= 0) A[from] = old;
    save_memory();
    rt_log("remotes", "player slot %d: %s%s", s + 1, kind == A_KEYBOARD ? "keyboard" : kind == A_REMOTE ? "Wii Remote" : kind == A_PAD ? remotes_pad_name(addr) : "none",
           from >= 0 ? " (swapped)" : "");
    last_scan = 0;                                          /* sort the remotes again now */
    return 1;
}
/* forget slot s's remote: its slot and the PC's pairing */
void remotes_forget(int s) {
    init();
    if (s < 0 || s >= NSLOT || (A[s].kind != A_REMOTE && !S[s].temp)) return;
    uint64_t a = A[s].kind == A_REMOTE ? A[s].addr : S[s].addr;
    A[s].kind = A_NONE; A[s].addr = 0; unknow(a); save_memory();
    if (a) plat_wm_forget(a);
    rt_log("remotes", "player slot %d: Wii Remote %012llX forgotten", s + 1, (unsigned long long)a);
    last_scan = 0;
}
