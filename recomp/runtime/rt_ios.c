/* rt_ios.c - the IOS services the game uses, native: /dev/di (disc), /dev/fs + NAND files (host
 * folder nand/), /dev/es, /dev/stm. The SDK's IOS client functions (IOS_Open / IOS_Ioctl / ...)
 * are native too and call them directly (track A3) - no IPC registers, no Starlet. */
#include "rt.h"
#include "rt_perf.h"
#include <sys/stat.h>
#include <dirent.h>
#ifdef _WIN32
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#define RMDIR(p) _rmdir(p)
#else
#define MKDIR(p) mkdir(p, 0755)
#include <unistd.h>
#define RMDIR(p) rmdir(p)
#endif
RT_STATE_FILE                                   /* (this file's variables are part of a save state: rt_state.c) */

enum { IPC_OPEN = 1, IPC_CLOSE, IPC_READ, IPC_WRITE, IPC_SEEK, IPC_IOCTL, IPC_IOCTLV, IPC_REPLY };
enum { IOS_ENOENT = -6, IOS_EINVAL = -4, FS_ENOENT = -106, FS_EEXIST = -105 };

/* (no IPC registers: the IOS client is native - see "the IOS client, native" below - and talks
   to the devices here directly) */
static void execute(uint32_t req);
void ios_update(void) { void wiimote_update(void); wiimote_update(); }   /* (the remotes: rt_wiimote.c) */
static int native_reply(uint32_t req, int32_t result);
void ios_reply(uint32_t req, int32_t result) {
    if (native_reply(req, result)) return;
    rt_log("ios", "reply %d for request %08X that no client sent", result, req);
}
static void reply(uint32_t req, int32_t result) { ios_reply(req, result); }

/* ------------------------------------------------------------------ devices */
enum { DEV_NONE, DEV_DI, DEV_FS, DEV_ES, DEV_STM_IMM, DEV_STM_EVENT, DEV_FILE, DEV_STUB, DEV_BT };
typedef struct { int type; int has_fp; uint32_t oid; char path[600]; uint32_t pos; int mode; } fdent;
static fdent fds[32];
/* The open files' host handles are this process's own (a save state from another PC has the
   same descriptors but not our FILE*s): each open file gets an id, and the handle is (re)opened
   here when the id it was opened for isn't the descriptor's (rt_state.c loads). */
static FILE *lfp[32] RT_LOCAL; static uint32_t lfp_oid[32] RT_LOCAL;
static uint32_t next_oid;
static void nand_host_path(const char *nand, char *out, size_t n);
static FILE *efp(fdent *e) {
    int i = (int)(e - fds);
    if (e->type != DEV_FILE || !e->has_fp) return NULL;
    if (lfp[i] && lfp_oid[i] == e->oid) return lfp[i];
    if (lfp[i]) { fclose(lfp[i]); lfp[i] = NULL; }
    char hp[700]; nand_host_path(e->path, hp, sizeof hp);
    lfp[i] = fopen(hp, (e->mode & 2) ? "r+b" : "rb"); lfp_oid[i] = e->oid;
    return lfp[i];
}
static void eclose(fdent *e) { int i = (int)(e - fds); if (lfp[i]) { fclose(lfp[i]); lfp[i] = NULL; } e->has_fp = 0; }
const char *rt_nand_root(void) { static char p[1200] RT_LOCAL; if (session_nand()) return session_nand(); snprintf(p, sizeof p, "%s/nand", g_root); return p; }   /* <game>/nand */
void ios_state_loaded(void) { for (int i = 0; i < 32; i++) if (lfp[i]) { fclose(lfp[i]); lfp[i] = NULL; } }

/* NAND paths live under nand/ on the host (the game's save: title/00010000/534d4e45/data/wiimj2d.sav). */
static void nand_host_path(const char *nand, char *out, size_t n) {
    snprintf(out, n, "%s%s", rt_nand_root(), nand);
}
static void mkdirs_for(const char *path) {
    char tmp[700]; snprintf(tmp, sizeof tmp, "%s", path);
    for (char *p = tmp + 1; *p; p++) if (*p == '/') { *p = 0; MKDIR(tmp); *p = '/'; }
}
static int file_exists(const char *p) { struct stat st; return stat(p, &st) == 0; }
static int is_dir(const char *p) { struct stat st; return stat(p, &st) == 0 && (st.st_mode & S_IFDIR); }
static void remove_tree(const char *p) {                 /* FS Delete removes directories recursively */
    if (is_dir(p)) {
        DIR *d = opendir(p); struct dirent *de;
        while (d && (de = readdir(d))) {
            if (!strcmp(de->d_name, ".") || !strcmp(de->d_name, "..")) continue;
            char c[900]; snprintf(c, sizeof c, "%s/%s", p, de->d_name); remove_tree(c);
        }
        if (d) closedir(d);
        RMDIR(p);
    } else remove(p);
}
/* ---- going back over changes to the NAND ----
 * The save file is on the PC's disk, not in a rollback state (rt_state.c): what the game changed there
 * is put back by hand, or the same fields run again would find the file they are about to make.
 * Before each change, what is at that path is kept, with the newest kept state's field. */
typedef struct nand_old { struct nand_old *next; int dir; size_t n; uint8_t *b; char path[]; } nand_old;
typedef struct nand_undo { struct nand_undo *prev; uint32_t field; char path[900]; nand_old *was; } nand_undo;
static nand_undo *undo_last RT_LOCAL;
#define NAND_UNDO_FIELDS 256                                /* (more than rt_state.c keeps states for) */
static nand_old *nand_keep(const char *p, nand_old *list) {  /* (parents before what is in them, once turned round) */
    if (!file_exists(p)) return list;
    nand_old *o = calloc(1, sizeof *o + strlen(p) + 1); strcpy(o->path, p); o->next = list; list = o;
    if ((o->dir = is_dir(p))) {
        DIR *d = opendir(p); struct dirent *de;
        while (d && (de = readdir(d))) if (strcmp(de->d_name, ".") && strcmp(de->d_name, "..")) { char c[900]; snprintf(c, sizeof c, "%s/%s", p, de->d_name); list = nand_keep(c, list); }
        if (d) closedir(d);
        return list;
    }
    FILE *f = fopen(p, "rb"); if (!f) { rt_log("ios", "can't keep %s for a rollback", p); return list; }
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    o->b = malloc(n > 0 ? (size_t)n : 1); o->n = fread(o->b, 1, n > 0 ? (size_t)n : 0, f); fclose(f);
    return list;
}
static void nand_undo_free(nand_undo *u) { for (nand_old *o = u->was, *n; o; o = n) { n = o->next; free(o->b); free(o); } free(u); }
/* the game is about to change host path hp */
static void nand_change(const char *hp) {
    if (!rb_active()) return;
    for (int i = 0; i < 32; i++) if (lfp[i]) fflush(lfp[i]);
    nand_undo *u = calloc(1, sizeof *u); u->field = rb_newest();
    snprintf(u->path, sizeof u->path, "%s", hp);
    for (size_t root = strlen(rt_nand_root()); ; ) {         /* (folders on the way that aren't there yet are made too) */
        char up[900]; snprintf(up, sizeof up, "%s", u->path); char *sl = strrchr(up, '/');
        if (!sl || (size_t)(sl - up) <= root) break;
        *sl = 0; if (file_exists(up)) break;
        snprintf(u->path, sizeof u->path, "%s", up);
    }
    nand_old *l = nand_keep(u->path, NULL);
    while (l) { nand_old *n = l->next; l->next = u->was; u->was = l; l = n; }
    u->prev = undo_last; undo_last = u;
    for (nand_undo **p = &u->prev; *p; p = &(*p)->prev) if (u->field - (*p)->field > NAND_UNDO_FIELDS) {   /* (too old to go back to) */
        nand_undo *o = *p; *p = NULL; while (o) { nand_undo *n = o->prev; nand_undo_free(o); o = n; } break; }
}
/* a rollback to that field's state (rt_state.c) */
void ios_rollback(uint32_t field) {
    ios_state_loaded();                                      /* (the open files' handles: closed, written out) */
    while (undo_last && (int32_t)(undo_last->field - field) >= 0) {
        nand_undo *u = undo_last; undo_last = u->prev;
        if (file_exists(u->path)) remove_tree(u->path);
        for (nand_old *o = u->was; o; o = o->next) {
            if (o->dir) { MKDIR(o->path); continue; }
            FILE *f = fopen(o->path, "wb"); if (!f) { rt_log("ios", "can't put %s back after a rollback", o->path); continue; }
            fwrite(o->b, 1, o->n, f); fclose(f);
        }
        nand_undo_free(u);
    }
}
void ios_rollback_forget(void) { while (undo_last) { nand_undo *u = undo_last; undo_last = u->prev; nand_undo_free(u); } }   /* (states start anew) */
/* list a NAND directory: names separated by NULs, returns count (host junk files skipped) */
static int list_dir(const char *hp, char *names, size_t cap, int max) {
    DIR *d = opendir(hp); struct dirent *de; int n = 0; size_t o = 0;
    while (d && (de = readdir(d)) && n < max) {
        if (de->d_name[0] == '.') continue;                  /* ., .., .fuse_hidden* */
        size_t l = strlen(de->d_name); if (l > 12) continue; /* NAND names are at most 12 chars */
        if (names) { if (o + l + 1 > cap) break; memcpy(names + o, de->d_name, l + 1); o += l + 1; }
        n++;
    }
    if (d) closedir(d);
    return n;
}

/* release host handles on a NAND path (and anything under it) before deleting/replacing it:
   Windows can't delete open files, and other hosts leave hidden placeholder files behind */
static void release_handles(const char *nand) {
    size_t n = strlen(nand);
    for (int i = 0; i < 32; i++)
        if (fds[i].type == DEV_FILE && fds[i].has_fp && !strncmp(fds[i].path, nand, n) && (fds[i].path[n] == 0 || fds[i].path[n] == '/'))
            eclose(&fds[i]);
}
static int32_t dev_open(const char *path, int mode) {
    int fd = -1;
    for (int i = 0; i < 32; i++) if (!fds[i].type) { fd = i; break; }
    if (fd < 0) return -22;
    fdent *e = &fds[fd]; memset(e, 0, sizeof *e); e->mode = mode;
    snprintf(e->path, sizeof e->path, "%s", path);
    if (!strcmp(path, "/dev/di")) e->type = DEV_DI;
    else if (!strcmp(path, "/dev/fs")) e->type = DEV_FS;
    else if (!strcmp(path, "/dev/es")) e->type = DEV_ES;
    else if (!strcmp(path, "/dev/stm/immediate")) e->type = DEV_STM_IMM;
    else if (!strcmp(path, "/dev/stm/eventhook")) e->type = DEV_STM_EVENT;
    else if (!strcmp(path, "/dev/usb/oh1/57e/305")) e->type = DEV_BT;
    else if (!strncmp(path, "/dev/", 5)) {
        rt_log("ios", "open %s -> not available", path);
        return IOS_ENOENT;
    } else {
        char hp[700]; nand_host_path(path, hp, sizeof hp);
        if (!file_exists(hp)) { LOG("ios", "open NAND %s -> ENOENT", path); return FS_ENOENT; }
        e->type = DEV_FILE; e->has_fp = 1; e->oid = ++next_oid;
        if (!efp(e)) { memset(e, 0, sizeof *e); return FS_ENOENT; }
    }
    LOG("ios", "open %s mode %d -> fd %d", path, mode, fd);
    return fd;
}

static uint32_t di_last_error;
static int32_t di_ioctl(uint32_t cmd, uint32_t in, uint32_t in_len, uint32_t out, uint32_t out_len, uint32_t req, int *pending) {
    (void)in_len; (void)req; (void)pending;
    LOG("di", "ioctl %02X in=%08X(%X) out=%08X(%X) args %08X %08X %08X", cmd, in, in_len, out, out_len,
        in_len >= 8 ? R32(in + 4) : 0, in_len >= 12 ? R32(in + 8) : 0, in_len >= 16 ? R32(in + 12) : 0);
    switch (cmd) {
    case 0x70: memcpy(G(out), G(0x80000000), 0x20); return 1;               /* ReadDiskID */
    case 0x71: {                                                             /* Read */
        uint32_t len = R32(in + 4), pos = R32(in + 8);
        if (out_len < len) return 0x20;
        disc_read((uint64_t)pos << 2, out, len);
        return 1;
    }
    case 0x88: if (out_len >= 4) W32(out, 2); return 1;                     /* cover: disc inside */
    case 0x7A: case 0x95: case 0x96: if (out_len >= 4) W32(out, 0); return 1;
    case 0x8D: {                                                             /* UnencryptedRead */
        uint32_t len = R32(in + 4), pos = R32(in + 8);
        /* error-001 check: the SDK reads past the end of a single-layer disc and expects
           a genuine drive to fail with "LBA out of range" */
        if (pos >= 0x46090000u) { di_last_error = 0x00052100; return 2; }
        memset(G(out), 0, len);
        if (pos == 0) memcpy(G(out), G(0x80000000), len < 0x20 ? len : 0x20);
        return 1;
    }
    case 0x12: if (out_len >= 8) { W32(out, 0x00000002); W32(out + 4, 0x20060526); } if (out_len >= 12) W32(out + 8, 0x41000000); return 1;
    case 0xDA: memset(G(out), 0, 0x40); W8(out + 0x33, 1); return 1;   /* BCA: NSMBW wants 0x33 zeros then 1 */
    case 0xA4: di_last_error = 0x00052000; return 2;   /* ReportKey: retail drives reject it */
    case 0xE0: if (out_len >= 4) W32(out, di_last_error); di_last_error = 0; return 1;   /* RequestError */
    case 0x79: *pending = 1; return 0;                                       /* WaitForCoverClose */
    default:
        LOG("ios", "di ioctl %02X (ok)", cmd);
        if (out && out_len) memset(G(out), 0, out_len);
        return 1;
    }
}

static int32_t fs_ioctl(uint32_t cmd, uint32_t in, uint32_t out, uint32_t out_len) {
    char hp[700];
    switch (cmd) {
    case 2:                                                                  /* GetStats */
        if (out_len >= 0x1C) { W32(out, 0x4000); W32(out + 4, 0x5DEC); W32(out + 8, 0x1DD4); W32(out + 12, 0x10);
                               W32(out + 16, 0x146B); W32(out + 20, 0x6C); W32(out + 24, 0x10); }
        return 0;
    case 3: case 9: {                                                        /* CreateDir / CreateFile */
        const char *p = (const char *)G(in + 6);
        nand_host_path(p, hp, sizeof hp);
        if (!file_exists(hp)) nand_change(hp);
        mkdirs_for(hp);
        if (file_exists(hp)) { LOG("ios", "fs create %s: exists", p); return FS_EEXIST; }
        if (cmd == 3) MKDIR(hp); else { FILE *f = fopen(hp, "wb"); if (f) fclose(f); }
        LOG("ios", "fs create %s %s", cmd == 3 ? "dir" : "file", p);
        return 0;
    }
    case 5: return 0;                                                        /* SetAttr */
    case 6: {                                                                /* GetAttr */
        const char *p = (const char *)G(in);
        nand_host_path(p, hp, sizeof hp);
        if (!file_exists(hp)) return FS_ENOENT;
        if (out_len >= 0x4C && is_dir(hp)) { memset(G(out), 0, 0x4C); W32(out, 0x1000); W16(out + 4, 1); W8(out + 0x46, 3); W8(out + 0x47, 3); W8(out + 0x48, 3); return 0; }
        if (out_len >= 0x4C) { memset(G(out), 0, 0x4C); W32(out, 0x1000); W16(out + 4, 1); memcpy(G(out + 6), p, strlen(p) < 63 ? strlen(p) : 63);
                               W8(out + 0x46, 3); W8(out + 0x47, 3); W8(out + 0x48, 3); }
        return 0;
    }
    case 7: {                                                                /* Delete */
        const char *p = (const char *)G(in); nand_host_path(p, hp, sizeof hp);
        if (!file_exists(hp)) return FS_ENOENT;
        nand_change(hp);
        release_handles(p); remove_tree(hp); LOG("ios", "fs delete %s", p); return 0;
    }
    case 8: {
        char hp2[700]; nand_host_path((const char *)G(in), hp, sizeof hp); nand_host_path((const char *)G(in + 0x40), hp2, sizeof hp2);
        if (!file_exists(hp)) return FS_ENOENT;
        nand_change(hp); nand_change(hp2);
        release_handles((const char *)G(in)); release_handles((const char *)G(in + 0x40));
        mkdirs_for(hp2); remove_tree(hp2);
        LOG("ios", "fs rename %s -> %s", (const char *)G(in), (const char *)G(in + 0x40));
        return rename(hp, hp2) ? FS_ENOENT : 0;
    }
    }
    LOG("ios", "fs ioctl %u (ok) %s", cmd, (const char *)G(in));
    return 0;
}

/* RT_TEST_NAND_ERR=<op><n>[:<code>[:<count>]] (a test, inert without the variable): the n-th NAND
   file request of the kind op - o (open), r (read), w (write), s (seek), c (close), a (any of
   them) - and the count - 1 after it (default 1) fail with code (default -102, access denied)
   instead of reaching the host folder; the save code's error paths, on demand */
static int nand_err_test(uint32_t cmd, uint32_t req, const fdent *e, int32_t *res) {
    static const char *v RT_LOCAL; static int init RT_LOCAL;
    static char op RT_LOCAL; static int at RT_LOCAL, code RT_LOCAL, count RT_LOCAL, seen RT_LOCAL;
    if (!init) {
        init = 1; v = getenv("RT_TEST_NAND_ERR");
        if (v && *v) {
            op = v[0]; char *q; at = (int)strtol(v + 1, &q, 10); code = -102; count = 1;
            if (*q == ':') code = (int)strtol(q + 1, &q, 0);
            if (*q == ':') count = (int)strtol(q + 1, &q, 0);
            rt_log("test", "RT_TEST_NAND_ERR: %c request %d (+%d) fails with %d", op, at, count - 1, code);
        } else v = NULL;
    }
    if (!v) return 0;
    char k;
    if (cmd == IPC_OPEN) {
        const char *path = (const char *)G(R32(req + 12));
        if (!strncmp(path, "/dev/", 5)) return 0;
        k = 'o';
    } else {
        if (!e || e->type != DEV_FILE) return 0;
        k = cmd == IPC_READ ? 'r' : cmd == IPC_WRITE ? 'w' : cmd == IPC_SEEK ? 's' : cmd == IPC_CLOSE ? 'c' : 0;
        if (!k) return 0;
    }
    if (op != 'a' && op != k) return 0;
    const int n = ++seen;
    if (n < at || n >= at + count) return 0;
    rt_log("test", "RT_TEST_NAND_ERR: %c request %d (%s) -> %d", k, n,
           cmd == IPC_OPEN ? (const char *)G(R32(req + 12)) : e->path, code);
    *res = code;
    return 1;
}

static void execute_(uint32_t req);
static void execute(uint32_t req) { uint64_t t0 = perf_now(); execute_(req); perf_span_done(PS_FILE, t0, "NAND / IOS request"); }
static void execute_(uint32_t req) {
    uint32_t cmd = R32(req); int32_t fd = (int32_t)R32(req + 8);
    int32_t res = IOS_EINVAL; int pending = 0;
    fdent *e = (fd >= 0 && fd < 32) ? &fds[fd] : NULL;
    if (nand_err_test(cmd, req, e, &res)) goto done;
    switch (cmd) {
    case IPC_OPEN: res = dev_open((const char *)G(R32(req + 12)), (int)R32(req + 16)); break;
    case IPC_CLOSE:
        if (e && e->type) { eclose(e); memset(e, 0, sizeof *e); res = 0; }
        break;
    case IPC_READ: case IPC_WRITE: {
        uint32_t buf = R32(req + 12), len = R32(req + 16);
        FILE *fp = e ? efp(e) : NULL;
        if (e && e->type == DEV_FILE && !fp) res = -101;              /* file was deleted/replaced */
        else if (e && e->type == DEV_FILE) {
            if (cmd == IPC_WRITE) { char hp[700]; nand_host_path(e->path, hp, sizeof hp); nand_change(hp); }
            fseek(fp, e->pos, SEEK_SET);
            size_t n = cmd == IPC_READ ? rt_fread_guest(G(buf), len, fp) : fwrite(G(buf), 1, len, fp);
            LOG("ios", "%s %s pos %u len %u -> %u", cmd == IPC_READ ? "read" : "write", e->path, e->pos, len, (unsigned)n);
            e->pos += (uint32_t)n; res = (int32_t)n;
            if (cmd == IPC_WRITE) fflush(fp);
        } else res = IOS_EINVAL;
        break;
    }
    case IPC_SEEK:
        if (e && e->type == DEV_FILE && efp(e)) {
            int32_t off = (int32_t)R32(req + 12); uint32_t whence = R32(req + 16);
            fseek(efp(e), 0, SEEK_END); long size = ftell(efp(e));
            int64_t np = whence == 0 ? off : whence == 1 ? (int64_t)e->pos + off : size + off;
            if (np < 0 || np > size) res = -101; else { e->pos = (uint32_t)np; res = (int32_t)np; }
        }
        break;
    case IPC_IOCTL: {
        uint32_t ioc = R32(req + 12), in = R32(req + 16), in_len = R32(req + 20), out = R32(req + 24), out_len = R32(req + 28);
        if (!e || !e->type) break;
        if (e->type == DEV_DI) res = di_ioctl(ioc, in, in_len, out, out_len, req, &pending);
        else if (e->type == DEV_FS) res = fs_ioctl(ioc, in, out, out_len);
        else if (e->type == DEV_STM_EVENT) pending = 1;                     /* power/reset events: never */
        else if (e->type == DEV_FILE && ioc == 11 && efp(e)) {                       /* GetFileStats */
            fseek(efp(e), 0, SEEK_END); W32(out, (uint32_t)ftell(efp(e))); W32(out + 4, e->pos); res = 0;
        } else { LOG("ios", "ioctl %08X on %s (ok)", ioc, e->path); res = 0; }
        break;
    }
    case IPC_IOCTLV: {
        uint32_t ioc = R32(req + 12), nin = R32(req + 16), nout = R32(req + 20), vec = R32(req + 24);
        if (!e || !e->type) break;
        res = 0;
        if (e->type == DEV_FS) LOG("ios", "fs ioctlv %u nin %u nout %u path %s", ioc, nin, nout, nin ? (const char *)G(R32(vec)) : "-");
        if (e->type == DEV_BT) { res = -4; rt_log("ios", "Bluetooth USB device used - but WUD is native (rt_wiimote.c)"); }
        else if (e->type == DEV_ES) {
            if (ioc == 0x20 && nout >= 1) { uint32_t o = R32(vec + 8 * nin); W32(o, 0x00010000); W32(o + 4, 0x534D4E45); }  /* GetTitleID */
            else if (ioc == 0x1D && nin >= 1 && nout >= 1) {        /* GetTitleDir: the save folder ("home dir") */
                uint32_t ti = R32(vec), o = R32(vec + 8 * nin);
                char dir[64]; snprintf(dir, sizeof dir, "/title/%08x/%08x/data", R32(ti), R32(ti + 4));
                memcpy(G(o), dir, strlen(dir) + 1);
                char hp[700]; nand_host_path(dir, hp, sizeof hp); mkdirs_for(hp); MKDIR(hp);
                LOG("ios", "es title dir %s", dir);
            }
            else LOG("ios", "es ioctlv %02X (ok)", ioc);
        } else if (e->type == DEV_DI) {
            LOG("di", "ioctlv %02X nin=%u nout=%u", ioc, nin, nout);
            if (ioc == 0x8B) { res = 1; if (nout >= 2) W32(R32(vec + 8 * (nin + 1)), 0); }   /* OpenPartition */
            else res = 1;
        } else if (e->type == DEV_FS && ioc == 4) {                        /* ReadDir */
            char hp[700]; nand_host_path((const char *)G(R32(vec)), hp, sizeof hp);
            if (!file_exists(hp)) res = FS_ENOENT;
            else if (!is_dir(hp)) res = -101;                         /* a file: NANDGetType relies on this */
            else if (nin == 1 && nout >= 1) W32(R32(vec + 8), (uint32_t)list_dir(hp, NULL, 0, 1 << 20));   /* count only */
            else if (nin >= 2 && nout >= 2) {
                int max = (int)R32(R32(vec + 8)); uint32_t nb = R32(vec + 8 * nin), nl = R32(vec + 8 * nin + 4);
                W32(R32(vec + 8 * (nin + 1)), (uint32_t)list_dir(hp, (char *)G(nb), nl, max));
            }
        } else if (e->type == DEV_FS && ioc == 12) {                       /* GetUsage */
            if (nout >= 2) { W32(R32(vec + 8 * nin), 0); W32(R32(vec + 8 * (nin + 1)), 0); }
        } else LOG("ios", "ioctlv %08X on %s (ok)", ioc, e->path);
        break;
    }
    default: rt_log("ios", "unknown IPC command %u", cmd);
    }
done:
    if (cmd != IPC_IOCTLV || !e || e->type != DEV_BT)
        LOG("ipc", "req %08X cmd %u fd %d (%s) -> %d%s", req, cmd, fd, e && e->type ? e->path : "-", res, pending ? " (pending)" : "");
    if (!pending) reply(req, res);
}


/* ------------------------------------------------------------------ the IOS client, native (track A)
 * The SDK's IOS client (IOS_Open / IOS_Read / IOS_Ioctl / IOS_Ioctlv and their Async forms)
 * normally hands each request to Starlet through the IPC registers and finishes it from the IPC
 * interrupt. Here those functions are native: the request goes straight to the devices above
 * (execute()), a synchronous call returns the result, an asynchronous one gets its callback
 * "from an interrupt" (rt_post_callback) - at once if the device answered, or when it does
 * (Bluetooth, cover/STM events). No IPC registers, no IPC interrupt. docs/NATIVE_ROADMAP.md */
#define NREQ_BASE  0x82010000u                  /* request blocks in guest memory (the devices read them there) */
#define NREQ_COUNT 128
#define NREQ_SIZE  0x40
static struct { int used, async, done; uint32_t cb, arg; int32_t result; } nreq_s[NREQ_COUNT];
uint64_t g_ios_native_calls RT_LOCAL;
static int native_reply(uint32_t req, int32_t result) {
    if (req < NREQ_BASE || req >= NREQ_BASE + NREQ_COUNT * NREQ_SIZE) return 0;
    int i = (int)((req - NREQ_BASE) / NREQ_SIZE);
    W32(req + 4, (uint32_t)result);
    nreq_s[i].result = result; nreq_s[i].done = 1;
    if (nreq_s[i].async) { if (nreq_s[i].cb) rt_post_callback(nreq_s[i].cb, (uint32_t)result, nreq_s[i].arg); nreq_s[i].used = 0; }
    return 1;
}
static int32_t ios_native(int async, uint32_t cmd, uint32_t fd, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t cb, uint32_t arg) {
    int i; for (i = 0; i < NREQ_COUNT && nreq_s[i].used; i++) {}
    if (i == NREQ_COUNT) { rt_log("ios", "native IOS: out of request blocks"); return -22; }
    uint32_t req = NREQ_BASE + (uint32_t)i * NREQ_SIZE;
    memset(G(req), 0, NREQ_SIZE);
    W32(req, cmd); W32(req + 8, fd); W32(req + 12, a0); W32(req + 16, a1); W32(req + 20, a2); W32(req + 24, a3); W32(req + 28, a4);
    nreq_s[i].used = 1; nreq_s[i].async = async; nreq_s[i].done = 0; nreq_s[i].cb = cb; nreq_s[i].arg = arg;
    g_ios_native_calls++;
    execute(req);
    if (async) return 0;
    if (!nreq_s[i].done) { rt_log("ios", "native IOS: synchronous request %u on fd %d is still pending (not supported)", cmd, (int)fd); return -22; }
    nreq_s[i].used = 0;
    return nreq_s[i].result;
}
#define R(n) ctx->r[n]
void hle_IOS_Open(ppc_context *ctx, uint8_t *b)        { (void)b; R(3) = (uint32_t)ios_native(0, IPC_OPEN, 0, R(3), R(4), 0, 0, 0, 0, 0); }
void hle_IOS_OpenAsync(ppc_context *ctx, uint8_t *b)   { (void)b; R(3) = (uint32_t)ios_native(1, IPC_OPEN, 0, R(3), R(4), 0, 0, 0, R(5), R(6)); }
void hle_IOS_Close(ppc_context *ctx, uint8_t *b)       { (void)b; R(3) = (uint32_t)ios_native(0, IPC_CLOSE, R(3), 0, 0, 0, 0, 0, 0, 0); }
void hle_IOS_CloseAsync(ppc_context *ctx, uint8_t *b)  { (void)b; R(3) = (uint32_t)ios_native(1, IPC_CLOSE, R(3), 0, 0, 0, 0, 0, R(4), R(5)); }
void hle_IOS_Read(ppc_context *ctx, uint8_t *b)        { (void)b; R(3) = (uint32_t)ios_native(0, IPC_READ, R(3), R(4), R(5), 0, 0, 0, 0, 0); }
void hle_IOS_ReadAsync(ppc_context *ctx, uint8_t *b)   { (void)b; R(3) = (uint32_t)ios_native(1, IPC_READ, R(3), R(4), R(5), 0, 0, 0, R(6), R(7)); }
void hle_IOS_Write(ppc_context *ctx, uint8_t *b)       { (void)b; R(3) = (uint32_t)ios_native(0, IPC_WRITE, R(3), R(4), R(5), 0, 0, 0, 0, 0); }
void hle_IOS_WriteAsync(ppc_context *ctx, uint8_t *b)  { (void)b; R(3) = (uint32_t)ios_native(1, IPC_WRITE, R(3), R(4), R(5), 0, 0, 0, R(6), R(7)); }
void hle_IOS_Seek(ppc_context *ctx, uint8_t *b)        { (void)b; R(3) = (uint32_t)ios_native(0, IPC_SEEK, R(3), R(4), R(5), 0, 0, 0, 0, 0); }
void hle_IOS_SeekAsync(ppc_context *ctx, uint8_t *b)   { (void)b; R(3) = (uint32_t)ios_native(1, IPC_SEEK, R(3), R(4), R(5), 0, 0, 0, R(6), R(7)); }
void hle_fn_80225640(ppc_context *ctx, uint8_t *b)     { (void)b; R(3) = (uint32_t)ios_native(0, IPC_IOCTL, R(3), R(4), R(5), R(6), R(7), R(8), 0, 0); }   /* IOS_Ioctl */
void hle_IOS_IoctlAsync(ppc_context *ctx, uint8_t *b)  { (void)b; R(3) = (uint32_t)ios_native(1, IPC_IOCTL, R(3), R(4), R(5), R(6), R(7), R(8), R(9), R(10)); }
void hle_IOS_Ioctlv(ppc_context *ctx, uint8_t *b)      { (void)b; R(3) = (uint32_t)ios_native(0, IPC_IOCTLV, R(3), R(4), R(5), R(6), R(7), 0, 0, 0); }
void hle_IOS_IoctlvAsync(ppc_context *ctx, uint8_t *b) { (void)b; R(3) = (uint32_t)ios_native(1, IPC_IOCTLV, R(3), R(4), R(5), R(6), R(7), 0, R(8), R(9)); }
#undef R

void sysconf_register_remotes(const char *path);
void ios_init(void) {
    char p[1200];
    snprintf(p, sizeof p, "%s/shared2/sys/SYSCONF", rt_nand_root());
    if (!file_exists(p)) { rt_log("ios", "note: no SYSCONF at %s (settings will use defaults)", p); return; }
    sysconf_register_remotes(p);
}

/* SYSCONF BT.DINF: the Wii Remotes the console is paired with - the four emulated ones
   (rt_wiimote.c, addresses 00:00:79:19:02:11 + i reversed), registered and active in order so
   remote i is WPAD channel i. Older installs registered one. */
void sysconf_register_remotes(const char *path) {
    FILE *f = fopen(path, "rb"); if (!f) return;
    uint8_t b[0x4000]; size_t n = fread(b, 1, sizeof b, f); fclose(f);
    if (n != sizeof b || memcmp(b, "SCv0", 4)) return;
    int count = (b[4] << 8) | b[5];
    for (int i = 0; i < count; i++) {
        int off = (b[6 + 2 * i] << 8) | b[7 + 2 * i];
        if (off < 8 || off + 12 > (int)n) continue;
        int type = b[off] >> 5, nlen = (b[off] & 0x1F) + 1;
        if (type != 1 || nlen != 7 || memcmp(b + off + 1, "BT.DINF", 7)) continue;
        int dlen = ((b[off + 8] << 8) | b[off + 9]) + 1;
        uint8_t *d = b + off + 10;
        if (dlen < 1 + 15 * 0x46 || off + 10 + dlen > (int)n) return;
        uint8_t want[1 + 15 * 0x46]; memset(want, 0, sizeof want);
        want[0] = 4;
        for (int r = 0; r < 4; r++) {
            uint8_t pad[0x46]; memset(pad, 0, sizeof pad);
            const uint8_t addr[6] = {(uint8_t)r, 0x00, 0x79, 0x19, 0x02, 0x11};
            memcpy(pad, addr, 6); memcpy(pad + 6, "Nintendo RVL-CNT-01", 19);
            memcpy(want + 1 + r * 0x46, pad, 0x46);             /* registered[r] */
            memcpy(want + 1 + (10 + r) * 0x46, pad, 0x46);      /* active[r] */
        }
        if (!memcmp(d, want, sizeof want)) return;              /* already */
        memcpy(d, want, sizeof want);
        f = fopen(path, "wb"); if (!f) return;
        fwrite(b, 1, n, f); fclose(f);
        rt_log("ios", "SYSCONF: four Wii Remotes registered (BT.DINF)");
        return;
    }
}
