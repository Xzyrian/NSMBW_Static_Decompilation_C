#include "rt.h"
#include <stdlib.h>
#include <string.h>

/* rt_fakewm.c - pretend Wii Remotes for tests (rt_plat_linux.c and rt_plat_win.c take them before
   real ones): RT_FAKE_WM="n" connects n pretend remotes
   (addresses AABBCC00000i) that answer like real ones (status, memory reads, acks, reporting
   modes), with buttons from RT_FAKE_WM_SCRIPT="remote:frame:buttons hex:frames,..." (remote
   0-7; buttons in report order: 0x0100 2, 0x0200 1, 0x0800 A, 0x0010 +, 0x0008 up...) and
   RT_FAKE_WM_GONE="remote:frame,..." taking one away; RT_FAKE_WM_AT=frame connects them only
   from that frame on (a remote found after the boot). Their LED reports are logged. */
#define FWM 8
static struct { int on; uint8_t mode, cont, leds; uint8_t q[64][23]; int qn[64], nq; uint64_t last_frame; uint16_t last_btn; } fwm[FWM];
static int fwm_n = -1;
static void fwm_push(int i, const uint8_t *r, int n) { input_source_report(INPUT_REMOTE0 + i, r, n); if (fwm[i].nq < 64) { memcpy(fwm[i].q[fwm[i].nq], r, n); fwm[i].qn[fwm[i].nq++] = n; } }
static uint16_t fwm_held;                                       /* (pressed by the simulated keyboard: RT_KEY_SIM_WM) */
static uint16_t fwm_buttons(int i) {
    const char *sp = getenv("RT_FAKE_WM_SCRIPT"); if (!sp) return i == 0 ? fwm_held : 0;
    uint16_t b = 0; const char *p = sp;
    while (*p) {
        long who = strtol(p, (char **)&p, 10); if (*p != ':') break; p++;
        long at = strtol(p, (char **)&p, 10); if (*p != ':') break; p++;
        uint32_t m = (uint32_t)strtoul(p, (char **)&p, 16); long dur = 10;
        if (*p == ':') { p++; dur = strtol(p, (char **)&p, 10); }
        if (who == i && (long)g_frames_presented >= at && (long)g_frames_presented < at + dur) b |= (uint16_t)m;
        if (*p == ',') p++; else break;
    }
    return b;
}
void fwm_sim(uint32_t mask, int down, uint64_t t) {    /* a report per change, as a real remote sends them */
    if (fwm_n <= 0 || !fwm[0].on) return;
    if (down) fwm_held |= (uint16_t)mask; else fwm_held &= (uint16_t)~mask;
    uint8_t q[6] = {0x30, fwm_held & 0x1F, (fwm_held >> 8) & 0x9F, 0x80, 0x80, 0x9A};
    if (fwm[0].mode == 0x31) q[0] = 0x31;
    fwm_push(0, q, q[0] == 0x31 ? 6 : 3);
    fwm[0].last_btn = fwm_held; (void)t;
}
static void fwm_init(void) {
    if (fwm_n >= 0) return;
    const char *e = getenv("RT_FAKE_WM"); fwm_n = e ? atoi(e) : 0; if (fwm_n > FWM) fwm_n = FWM;
    for (int i = 0; i < fwm_n; i++) { fwm[i].on = 1; fwm[i].mode = 0x30; }
}
int fwm_list(plat_wm_dev *out, int max) {
    fwm_init();
    { static const char *at_ = (const char *)1; if (at_ == (const char *)1) { at_ = getenv("RT_FAKE_WM_AT"); if (at_) for (int i = 0; i < fwm_n; i++) fwm[i].on = 0; }
      if (at_ && (long)g_frames_presented >= atol(at_)) { for (int i = 0; i < fwm_n; i++) if (!fwm[i].on) { fwm[i].on = 1; fwm[i].mode = 0x30; rt_log("fakewm", "remote %d appears", i); } at_ = NULL; } }   /* RT_FAKE_WM_AT=frame: they connect late (testing) */
    const char *gone = getenv("RT_FAKE_WM_GONE");
    for (const char *p = gone; p && *p; ) {
        long who = strtol(p, (char **)&p, 10); if (*p != ':') break; p++;
        long at = strtol(p, (char **)&p, 10);
        if (who >= 0 && who < fwm_n && (long)g_frames_presented >= at && fwm[who].on) { fwm[who].on = 0; rt_log("fakewm", "remote %ld goes away", who); }
        if (*p == ',') p++; else break;
    }
    int n = 0;
    for (int i = 0; i < fwm_n && n < max; i++) if (fwm[i].on) { out[n].id = 100 + i; out[n].addr = 0xAABBCC000000ull + (uint64_t)i; n++; }
    return n;
}
void fwm_write(int id, const uint8_t *r, int len) {
    int i = id - 100; if (i < 0 || i >= fwm_n || !fwm[i].on || len < 2) return;
    uint16_t b = fwm_buttons(i); uint8_t b1 = b & 0x1F, b2 = (b >> 8) & 0x9F;
    int ack = r[1] & 0x02;
    switch (r[0]) {
    case 0x11: if (fwm[i].leds != (r[1] >> 4)) rt_log("fakewm", "remote %d lights %c%c%c%c", i, r[1] & 0x10 ? '1' : '0', r[1] & 0x20 ? '1' : '0', r[1] & 0x40 ? '1' : '0', r[1] & 0x80 ? '1' : '0');
        fwm[i].leds = r[1] >> 4; break;
    case 0x12: fwm[i].cont = (r[1] & 4) != 0; fwm[i].mode = len > 2 ? r[2] : 0x30; break;
    case 0x15: { uint8_t q[7] = {0x20, b1, b2, (uint8_t)(fwm[i].leds << 4), 0, 0, 0xC0}; fwm_push(i, q, 7); return; }
    case 0x16: { uint8_t q[5] = {0x22, b1, b2, 0x16, 0}; fwm_push(i, q, 5); return; }
    case 0x17: {
        int left = (r[5] << 8) | r[6]; uint32_t addr = (r[2] << 16) | (r[3] << 8) | r[4];
        int reg = (r[1] & 4) != 0, err = reg && ((addr >> 16) & 0xFE) == 0xA4 ? 7 : 0;
        while (left > 0) { int k = left > 16 ? 16 : left; uint8_t q[22] = {0x21, b1, b2, (uint8_t)(((k - 1) << 4) | err), (uint8_t)(addr >> 8), (uint8_t)addr};
            if (!reg && addr < 0x30) { static const uint8_t cal[0x30] = {0x66,0x6E,0x77,0xB8,0x83,0x71,0x89,0x88,0x30,0,0,0x66,0x6E,0x77,0xB8,0x83,0x71,0x89,0x88,0x30,0,0,0x80,0x80,0x80,0,0x9A,0x9A,0x9A,0,0x40,0xE3,0x80,0x80,0x80,0,0x9A,0x9A,0x9A,0,0x40,0xE3};
                for (int j = 0; j < k && addr + j < 0x30; j++) q[6 + j] = cal[addr + j]; }
            fwm_push(i, q, 22); if (err) break; addr += k; left -= k; }
        return;
    }
    }
    if (ack) { uint8_t q[5] = {0x22, b1, b2, r[0], 0}; fwm_push(i, q, 5); }
    if (r[0] == 0x12) fwm[i].last_btn = 0xFFFF;                 /* report in the new mode */
}
int fwm_read(int id, uint8_t *r, int max) {
    int i = id - 100; if (i < 0 || i >= fwm_n || !fwm[i].on) return 0;
    if (!fwm[i].nq) {                                           /* a data report when buttons change / continuous */
        uint16_t b = fwm_buttons(i);
        if (b != fwm[i].last_btn || (fwm[i].cont && g_frames_presented != fwm[i].last_frame)) {
            uint8_t q[22]; memset(q, 0, sizeof q); q[0] = fwm[i].mode; q[1] = b & 0x1F; q[2] = (b >> 8) & 0x9F;
            int n = fwm[i].mode == 0x30 ? 3 : fwm[i].mode == 0x31 ? 6 : fwm[i].mode == 0x33 ? 18 : 22;
            if (n > 3) { q[3] = 0x80; q[4] = 0x80; q[5] = 0x9A; }
            if (n > 6) memset(q + 6, 0xFF, n - 6);
            fwm_push(i, q, n); fwm[i].last_btn = b; fwm[i].last_frame = g_frames_presented;
        }
    }
    if (!fwm[i].nq) return 0;
    int n = fwm[i].qn[0] < max ? fwm[i].qn[0] : max; memcpy(r, fwm[i].q[0], n);
    memmove(fwm[i].q, fwm[i].q + 1, sizeof fwm[i].q[0] * (fwm[i].nq - 1)); memmove(fwm[i].qn, fwm[i].qn + 1, sizeof fwm[i].qn[0] * (fwm[i].nq - 1)); fwm[i].nq--;
    return n;
}
int fwm_source(int id) { int i = id - 100; return i >= 0 && i < fwm_n && fwm[i].on ? INPUT_REMOTE0 + i : -1; }
int fwm_count(void) { fwm_init(); return fwm_n; }
/* RT_FAKE_WM_PAIRED="frame:remote,...": pretend that fake remote was just paired then */
uint64_t fwm_pair_last(unsigned *gen) {
    static const char *spec; static int init; static unsigned g; static uint64_t last;
    if (!init) { init = 1; spec = getenv("RT_FAKE_WM_PAIRED"); }
    for (const char *p = spec; p && *p; ) {
        long at = strtol(p, (char **)&p, 10); if (*p != ':') break; p++;
        long r = strtol(p, (char **)&p, 10);
        if ((long)g_frames_presented >= at && (unsigned)(r + 1) > g) { g = (unsigned)(r + 1); last = 0xAABBCC000000ull + (uint64_t)r; }
        if (*p == ',') p++; else break;
    }
    *gen = g; return last;
}
