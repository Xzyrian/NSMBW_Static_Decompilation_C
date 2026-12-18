/* The update from GitHub: at start, in the background, the game asks git whether the branch it
 * was built from has a newer commit on GitHub. If it has, the title's list shows "Update"; choosing
 * it closes the game and starts build_windows.bat in a window of its own, which pulls the code
 * (fast-forward only: local changes are never overwritten), rebuilds, and starts the game again.
 *
 * Where the code is: the build writes source.txt into the game folder (build.py: the recomp folder
 * the game was built from). Needs git on PATH and the build's tools (as for any build). Off in
 * deterministic runs, with settings.ini update_check = 0 or RT_UPDATE=0, and outside Windows
 * (there it only logs what it found).
 *
 * "Newer" = the branch on GitHub has this build's commit in its history and is past it. A build of
 * a commit that isn't on GitHub (local work, another branch) never offers an update. */
#include "rt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SRC_FILE        "source.txt"              /* (the game folder: written by build.py) */
#define COMMIT_LEN      7                         /* (git rev-parse --short=7, as rt_version) */
#define CMD_MAX         1400
#define OUT_MAX         1024

enum { SU_OFF, SU_LOOKING, SU_NONE, SU_FOUND };
static volatile int su_state = SU_OFF;
static char su_src[700];                          /* the recomp folder the game was built from */
static char su_top[700];                          /* the repository's top folder (git -C) */
static char su_branch[128], su_to[COMMIT_LEN + 1];

static void trim(char *s) { size_t n = strlen(s); while (n && (s[n - 1] == '\n' || s[n - 1] == '\r' || s[n - 1] == ' ')) s[--n] = 0; }

static int git(char *out, const char *fmt, const char *a, const char *b) {     /* git -C "<top>" <fmt(a, b)> */
    char args[CMD_MAX - 760], cmd[CMD_MAX];
    snprintf(args, sizeof args, fmt, a ? a : "", b ? b : "");
    snprintf(cmd, sizeof cmd, "git -C \"%s\" %s", su_top, args);
    char tmp[OUT_MAX]; int r = plat_run_hidden(cmd, out ? out : tmp, OUT_MAX);
    if (out) trim(out);
    return r;
}

static void su_look(void *unused) {
    (void)unused;
    char out[OUT_MAX];
    if (git(out, "rev-parse --abbrev-ref HEAD", 0, 0) != 0 || !out[0] || !strcmp(out, "HEAD")) {
        rt_log("update", "not looking: %s is not on a branch, or git isn't on PATH (%s)", su_top, out);
        __atomic_store_n(&su_state, SU_NONE, __ATOMIC_RELEASE); return;
    }
    snprintf(su_branch, sizeof su_branch, "%s", out);
    if (git(out, "fetch --quiet origin %s", su_branch, 0) != 0) {
        rt_log("update", "git fetch failed (offline?): %s", out);
        __atomic_store_n(&su_state, SU_NONE, __ATOMIC_RELEASE); return;
    }
    if (git(out, "rev-parse --short=7 origin/%s", su_branch, 0) != 0 || strlen(out) != COMMIT_LEN) {
        rt_log("update", "no origin/%s (%s)", su_branch, out);
        __atomic_store_n(&su_state, SU_NONE, __ATOMIC_RELEASE); return;
    }
    char to[COMMIT_LEN + 1]; snprintf(to, sizeof to, "%s", out);
    const char *me = rt_version();
    if (!strcmp(to, me)) { rt_log("update", "up to date (%s, %s)", me, su_branch); __atomic_store_n(&su_state, SU_NONE, __ATOMIC_RELEASE); return; }
    if (git(out, "merge-base --is-ancestor %s origin/%s", me, su_branch) != 0) {   /* (this build's commit isn't behind GitHub's) */
        rt_log("update", "no update offered: %s is not in origin/%s's history (local work?)", me, su_branch);
        __atomic_store_n(&su_state, SU_NONE, __ATOMIC_RELEASE); return;
    }
    snprintf(su_to, sizeof su_to, "%s", to);
    rt_log("update", "newer on GitHub: %s -> %s (%s)", me, su_to, su_branch);
    __atomic_store_n(&su_state, SU_FOUND, __ATOMIC_RELEASE);
}

void selfupdate_start(void) {
    if (g_det || !rt_setting("update_check", 1)) return;
    { const char *e = getenv("RT_UPDATE"); if (e && *e == '0') return; }
    if (!strcmp(rt_version(), "unknown")) { rt_log("update", "off: this build isn't from a git checkout"); return; }
    FILE *f = fopen(SRC_FILE, "r");
    if (!f) { rt_log("update", "off: no %s in the game folder (built before the updater?)", SRC_FILE); return; }
    if (!fgets(su_src, sizeof su_src, f)) su_src[0] = 0;
    fclose(f); trim(su_src);
    snprintf(su_top, sizeof su_top, "%s", su_src);
    char *slash = strrchr(su_top, '/'), *bs = strrchr(su_top, '\\');
    if (bs > slash) slash = bs;
    if (!su_src[0] || !slash) { rt_log("update", "off: %s holds no folder", SRC_FILE); return; }
    *slash = 0;                                                   /* (recomp's parent: the repository) */
    su_state = SU_LOOKING;
    plat_thread_start(su_look, NULL);
}

int selfupdate_available(const char **from, const char **to) {
    if (__atomic_load_n(&su_state, __ATOMIC_ACQUIRE) != SU_FOUND) return 0;
#ifndef _WIN32
    return 0;                                                     /* (the rebuild is build_windows.bat) */
#endif
    if (from) *from = rt_version();
    if (to) *to = su_to;
    return 1;
}

void selfupdate_run(void) {
    char cmd[CMD_MAX];
    snprintf(cmd, sizeof cmd, "cmd.exe /c \"\"%s\\build_windows.bat\"\"", su_src);
    plat_env_set("NSMBW_AFTER_UPDATE", "1");                     /* (the script starts the game when the build is done: the child inherits it) */
    rt_log("update", "updating %s -> %s: %s", rt_version(), su_to, cmd);
    if (plat_launch_console(cmd, su_src) != 0) return;            /* (couldn't start it: the game goes on) */
    plat_quit("closing for the update (build_windows.bat)");
}
