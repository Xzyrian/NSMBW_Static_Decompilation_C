/* rt_update.c - updates from GitHub: the update screen at start, then pull and rebuild.
 *
 * At start a background thread asks git whether the branch the game was built from has newer
 * commits on GitHub (git fetch, then: is this build's commit - rt_version - in origin/<branch>'s
 * history, and behind it?). Meanwhile the boot waits on the update screen (rt_menu.c draws it)
 * after "hold the Wii Remote sideways": "Checking for updates", then either "You have the latest
 * version" for a moment, or "Update to <commit>?" with what changed (the new commits' titles) and
 * Yes / No. No starts the game as it is and is remembered for that commit (update_declined.txt
 * in the game folder): later starts show "<commit> skipped" for a moment, with 2 to update after
 * all, and don't ask again until there is a newer commit. Yes closes the game and starts
 * build_windows.bat in a window of its own (NSMBW_AFTER_UPDATE set): it pulls (fast-forward only:
 * local changes are never overwritten), rebuilds and starts the game again.
 *
 * Where the code is: the build writes source.txt into the game folder (build.py: the recomp
 * folder the game was built from). Needs git on PATH and the build's tools (as for any build).
 * Off - no screen - in deterministic runs, with settings.ini update_check = 0 or RT_UPDATE=0, in
 * a build that isn't from a git checkout (version "unknown": a downloaded zip), and outside
 * Windows (the rebuild is build_windows.bat). A build of a commit that isn't on GitHub's branch
 * (local work, another branch) never offers an update. */
#include "rt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define SRC_FILE         "source.txt"             /* (the game folder: written by build.py) */
#define DECLINED_FILE    "update_declined.txt"    /* (the game folder: the commit the player said No to) */
#define COMMIT_LEN       7                        /* (git rev-parse --short=7, as rt_version) */
#define CMD_MAX          1400
#define OUT_MAX          1024
#define NOTES_MAX        4096                     /* what changed, as shown (the commits' titles) */
#define NOTES_COMMITS    60                       /* at most this many commits listed */
#define ANSWER_POLL_MS   50                       /* the worker waits for the player's Yes / No */
#define CHECK_WAIT_S     8.0                      /* the boot waits this long for git at most, then goes on to the title */
#define LATEST_SHOW_S    0.8                      /* "You have the latest version" stays this long (the screen at least SHOWN_MIN_S) */
#define SHOWN_MIN_S      1.4
#define NO_SERVER_SHOW_S 1.6
#define FAILED_SHOW_S    3.5
#define DECLINED_SHOW_S  3.0                      /* "<commit> skipped" stays this long (2: update after all) */
#define RESTART_SHOW_S   1.2                      /* "Closing the game to update", then build_windows.bat */
#ifdef _WIN32
#define ON_WINDOWS 1
#else
#define ON_WINDOWS 0                              /* (the check and the screen: Windows only - the rebuild is build_windows.bat) */
#endif

static volatile int st = UPD_IDLE, started, answer;   /* answer: the player's Yes (1) / No (-1); 0 = not yet */
static char st_msg[256], new_ver[COMMIT_LEN + 1], new_notes[NOTES_MAX];
static volatile int64_t n_commits;
static char src[700];                             /* the recomp folder the game was built from */
static char top[700];                             /* the repository's top folder (git -C) */
static char branch[128];
static int screen_on; static volatile int screen_finished;

static void set_state(int s, const char *fmt, ...) {
    char m[256]; va_list ap; va_start(ap, fmt); vsnprintf(m, sizeof m, fmt, ap); va_end(ap);
    snprintf(st_msg, sizeof st_msg, "%s", m);
    __atomic_store_n(&st, s, __ATOMIC_RELEASE);
    rt_log("update", "%s", m);
}
int update_status(char *msg, int cap, int64_t *got, int64_t *total, double *bps, char *ver, int vcap) {
    int s = __atomic_load_n(&st, __ATOMIC_ACQUIRE);
    if (msg) snprintf(msg, cap, "%s", st_msg);
    if (ver) snprintf(ver, vcap, "%s", new_ver);
    if (got) *got = 0;
    if (total) *total = n_commits;                /* (the screen's count: commits, not bytes) */
    if (bps) *bps = 0;
    return s;
}
void update_skip(void) {}                         /* (nothing is downloaded in the game) */
/* (the game thread, while the screen is up) */
void update_answer(int yes) {
    if (answer || screen_finished) return;
    int s = __atomic_load_n(&st, __ATOMIC_ACQUIRE);
    if (s == UPD_ASK) { answer = yes ? 1 : -1; rt_log("update", "the player says %s to %s (frame %llu)", yes ? "yes" : "no", new_ver, (unsigned long long)g_frames_presented); }
    else if (s == UPD_DECLINED && yes) { answer = 1; rt_log("update", "the player updates to %s after all", new_ver); }
}
const char *update_notes(void) { return new_notes; }

static void trim(char *s) { size_t n = strlen(s); while (n && (s[n - 1] == '\n' || s[n - 1] == '\r' || s[n - 1] == ' ')) s[--n] = 0; }
static int git(char *out, int cap, const char *fmt, ...) {         /* git -C "<top>" <args>: its exit code, its output in out */
    char args[CMD_MAX - 760], cmd[CMD_MAX], tmp[OUT_MAX];
    va_list ap; va_start(ap, fmt); vsnprintf(args, sizeof args, fmt, ap); va_end(ap);
    snprintf(cmd, sizeof cmd, "git -C \"%s\" %s", top, args);
    if (!out) { out = tmp; cap = sizeof tmp; }
    int r = plat_run_hidden(cmd, out, cap);
    trim(out);
    return r;
}
static void game_file(char *p, size_t cap, const char *name) { snprintf(p, cap, "%s/%s", g_root, name); }
static int declined_is(const char *ver) {
    char p[1200], v[COMMIT_LEN + 2] = ""; game_file(p, sizeof p, DECLINED_FILE);
    FILE *f = fopen(p, "r"); if (!f) return 0;
    if (!fgets(v, sizeof v, f)) v[0] = 0;
    fclose(f); trim(v);
    return !strcmp(v, ver);
}
static void declined_write(const char *ver) { char p[1200]; game_file(p, sizeof p, DECLINED_FILE); FILE *f = fopen(p, "w"); if (f) { fprintf(f, "%s\n", ver); fclose(f); } }
static void declined_clear(void) { char p[1200]; game_file(p, sizeof p, DECLINED_FILE); remove(p); }
static void nap_ms(int ms) { plat_thread_sleep_us((unsigned)ms * 1000u); }

/* the commits' titles, newest first, one per line: what the screen's window lists */
static void read_notes(const char *me) {
    static char out[NOTES_MAX];
    if (git(out, sizeof out, "log --no-merges --format=%%s -n %d %s..origin/%s", NOTES_COMMITS, me, branch) != 0) out[0] = 0;
    for (char *c = out; *c; c++) if ((unsigned char)*c >= 0x80 || (*c < ' ' && *c != '\n')) *c = '?';   /* (the plain font: ASCII) */
    snprintf(new_notes, sizeof new_notes, "%s", out);
}

static void run(void *unused) {
    (void)unused;
    char out[OUT_MAX], to[COMMIT_LEN + 1];
    const char *me = rt_version();
    set_state(UPD_CHECKING, "Checking for updates...");
    if (git(out, sizeof out, "rev-parse --abbrev-ref HEAD") != 0 || !out[0] || !strcmp(out, "HEAD")) {
        rt_log("update", "%s is not on a branch, or git isn't on PATH (%s)", top, out);
        set_state(UPD_FAILED, "Update check failed: git couldn't read the game's code folder"); return;
    }
    snprintf(branch, sizeof branch, "%s", out);
    if (git(out, sizeof out, "fetch --quiet origin %s", branch) != 0) {
        rt_log("update", "git fetch: %s", out);
        set_state(UPD_NO_SERVER, "Couldn't reach GitHub"); return;
    }
    if (git(out, sizeof out, "rev-parse --short=%d origin/%s", COMMIT_LEN, branch) != 0 || strlen(out) != COMMIT_LEN) {
        rt_log("update", "no origin/%s (%s)", branch, out);
        set_state(UPD_FAILED, "Update check failed: GitHub has no branch %s", branch); return;
    }
    snprintf(to, sizeof to, "%s", out);
    snprintf(new_ver, sizeof new_ver, "%s", to);
    if (!strcmp(to, me)) { set_state(UPD_LATEST, "You have the latest version"); return; }
    if (git(out, sizeof out, "merge-base --is-ancestor %s origin/%s", me, branch) != 0) {   /* (this build's commit isn't behind GitHub's) */
        rt_log("update", "%s is not in origin/%s's history (local work?)", me, branch);
        set_state(UPD_LATEST, "No update: this build has changes GitHub doesn't"); return;
    }
    if (git(out, sizeof out, "rev-list --count %s..origin/%s", me, branch) == 0) n_commits = atoi(out);
    read_notes(me);
    rt_log("update", "newer on GitHub: %s -> %s (%s, %lld commits)", me, to, branch, (long long)n_commits);
    if (declined_is(to)) set_state(UPD_DECLINED, "%s skipped", to);
    else set_state(UPD_ASK, "Update to %s?", to);
    while (!answer && !screen_finished) nap_ms(ANSWER_POLL_MS);
    if (answer > 0) { declined_clear(); set_state(UPD_RESTART, "Closing the game to update"); return; }
    if (answer < 0) { declined_write(to); set_state(UPD_REFUSED, "Not updating: %s stays", me); }
    else rt_log("update", "%s skipped (the player said no before)", to);
}

/* Yes: build_windows.bat in a window of its own (it pulls, rebuilds, starts the game), and close */
static void launch_build(void) {
    char cmd[CMD_MAX];
    snprintf(cmd, sizeof cmd, "cmd.exe /c \"\"%s\\build_windows.bat\"\"", src);
    plat_env_set("NSMBW_AFTER_UPDATE", "1");                     /* (the script starts the game when the build is done: the child inherits it) */
    rt_log("update", "updating %s -> %s: %s", rt_version(), new_ver, cmd);
    if (plat_launch_console(cmd, src) != 0) { set_state(UPD_FAILED, "Update failed: couldn't start build_windows.bat"); return; }
    plat_quit("closing for the update (build_windows.bat)");
}

/* called every frame while the boot asks for the title (rt_lyt.c): 1 = not yet. The screen
   (rt_menu.c draws it) stays up while checking and asking; a result stays a moment. */
static double scr_t0, scr_tstate, scr_tend; static int scr_last = -1;
int update_boot_hold(void) {
    if (screen_finished) return 0;
    int s = __atomic_load_n(&st, __ATOMIC_ACQUIRE);
    if (s == UPD_OFF) { screen_finished = 1; return 0; }
    double now = rt_now_ns() / 1e9;
    if (!screen_on) { screen_on = 1; scr_t0 = now; rt_log("update", "boot waits on the update screen"); }
    if (s != scr_last) { scr_last = s; scr_tstate = now; }
    double in_state = now - scr_tstate, shown = now - scr_t0;
    int end = 0;
    switch (s) {
    case UPD_IDLE: case UPD_CHECKING: end = shown > CHECK_WAIT_S; break;      /* (git too slow: on to the title; it goes on in the log) */
    case UPD_LATEST: end = shown > SHOWN_MIN_S && in_state > LATEST_SHOW_S; break;
    case UPD_NO_SERVER: end = shown > SHOWN_MIN_S && in_state > NO_SERVER_SHOW_S; break;
    case UPD_FAILED: end = in_state > FAILED_SHOW_S; break;
    case UPD_SKIPPED: case UPD_REFUSED: end = 1; break;
    case UPD_DECLINED: end = in_state > DECLINED_SHOW_S && !answer; break;  /* (2 pressed: the update comes next) */
    case UPD_ASK: break;                                                    /* (waits for Yes / No) */
    case UPD_RESTART: if (in_state > RESTART_SHOW_S) launch_build(); break;
    default: break;
    }
    if (end) { screen_finished = 1; scr_tend = now; rt_log("update", "update screen done: on to the title"); return 0; }
    return 1;
}
int update_screen_active(void) { return screen_on && !screen_finished; }
void update_screen_times(double *t0, double *t_end) { *t0 = scr_t0; *t_end = scr_tend; }

void update_begin(void) {
    if (started) return;
    started = 1;
    const char *e = getenv("RT_UPDATE"), *off = NULL;
    FILE *f = NULL;
    if (e && *e == '0') off = "RT_UPDATE=0";
    else if (g_det) off = "deterministic test run";
    else if (!rt_setting("update_check", 1)) off = "update_check = 0 in settings.ini";
    else if (!strcmp(rt_version(), "unknown")) off = "this build isn't from a git checkout";
    else if (!ON_WINDOWS) off = "the rebuild is build_windows.bat (Windows only for now)";
    else {
        char p[1200]; game_file(p, sizeof p, SRC_FILE);
        if (!(f = fopen(p, "r"))) off = "no " SRC_FILE " in the game folder (built before the updater?)";
    }
    if (f) {
        if (!fgets(src, sizeof src, f)) src[0] = 0;
        fclose(f); trim(src);
        snprintf(top, sizeof top, "%s", src);
        char *slash = strrchr(top, '/'), *bs = strrchr(top, '\\');
        if (bs > slash) slash = bs;
        if (!src[0] || !slash) off = SRC_FILE " holds no folder";
        else *slash = 0;                                          /* (recomp's parent: the repository) */
    }
    if (off) { st = UPD_OFF; rt_log("update", "%s; no update check: %s", rt_version(), off); return; }
    rt_log("update", "%s; looking for updates in %s", rt_version(), top);
    plat_thread_start(run, NULL);
}
