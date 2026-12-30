/* rt_mods.c - the mod loader's core: finds the mods in game/mods, puts their files on the disc and
 * loads their code. There is no menu here: the Mods menu is a mod like any other (mod_api.h, a
 * project of its own). docs/MODS.md is the guide for players and mod authors.
 *
 *   game/mods/mods.toml        the order (first = most important) and which are off; written by a mod manager
 *   game/mods/<folder>/
 *     mod.toml                 id, name, version, authors, description, api, requires, conflicts, safe_start (all optional)
 *     files/...                the disc's files/ again: a file replaces the disc's or is added (rt_disc.c)
 *     textures/...             HD textures (rt_hdtex.c)
 *     plugin.dll / plugin.so   code (mod_api.h)
 *
 * Off switches: mods = 0 in settings.ini, RT_MODS=0. A deterministic run (recordings, the A/B tests)
 * has no mods unless RT_MODS=1 says so.
 *
 * Safe start: mods/.starting exists while the game starts with mods. If the game never got further
 * (a mod crashed it), the next start finds the file and runs only the mods marked safe_start (the
 * Mods menu, so the player can turn the bad one off); if that fails too, none.
 *
 * Nothing here is part of a save state: which mods run is this process's own. */
#include "rt.h"
#include "rt_mods.h"
#include <dirent.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <windows.h>
#define PLUGIN_FILE "plugin.dll"
#else
#include <dlfcn.h>
#include <unistd.h>
#define PLUGIN_FILE "plugin.so"
#endif

extern uint64_t g_frames_presented;
#define MODS_MAX        256
#define MOD_LIST_MAX    16              /* requires / conflicts */
#define MOD_PATH        1100
#define SCREENS_MAX     3               /* (rows the Options panel has room for) */
#define FRAME_FNS_MAX   64
#define OVERLAYS_MAX    16
#define MOD_MEMORY      0x94000000u     /* game_memory: guest addresses past the Wii's 64 MB of MEM2 ... */
#define MOD_MEMORY_END  0x9C000000u     /* ... up to well before the locked cache's place (ppc_context.h) */
#define DEPTH_MAX       16              /* folders in folders under files/ */
#define TOML_MAX        (256 << 10)
#define SHARES_MAX  256
#define ARC_MOD_MAX (512 << 20)         /* bytes */
#define START_OK_FRAMES 600             /* this many frames shown: the start went well */

typedef struct { char s[MOD_LIST_MAX][64]; int n; } id_list;
struct mod_self {
    uint32_t mouse_seen[3]; int wheel_seen; uint32_t key_seen[256];      /* (API 8: what this mod has looked at) */
    int takes_input, shows_mouse;
    int keeps_state; uint64_t print;    /* (API 9) */
    char folder[128], path[MOD_PATH];
    char id[64], name[96], version[32], authors[128], description[512];
    char problem[256];
    int broken;                         /* the problem keeps it from running */
    char own_problem[256]; int own_broken;   /* the same without what the other mods have to do with it (check_mods) */
    char note[256];                     /* of this run: files another mod has too */
    int api, safe_start;
    int personal, hooks;                /* personal: it says it is this player's own business; hooks: its code hooks the game */
    id_list requires, conflicts;
    int has_files, has_textures, has_code;
    uint8_t *arc; uint32_t arc_size;    /* a .arc mod: the file (`path`), read when it runs */
    int on, running;
};
static struct mod_self *list[MODS_MAX]; static int nlist;       /* as a mod manager sees and changes it */
static struct mod_self *run[MODS_MAX]; static int nrun;         /* the mods of this run, in order: never changed after the start (plugins keep pointers to theirs) */
static char *run_order;                                         /* ids and on / off at the start as one text, to compare */
static char mods_dir[MOD_PATH];
static char notice[256];
static int marker_up, left_out;                                 /* left_out: mods a safe start didn't run */

/* ------------------------------------------------------------------ mod.toml, mods.toml
 * The part of TOML these files need: key = "text", key = 'text', key = 12, key = true and
 * key = ["a", "b"] (over several lines too), # comments. Keys under a [table] are passed over. */
typedef void (*toml_fn)(void *user, const char *key, const char *val, int item);    /* item: 0, or 0.. in a list */
static char *read_text(const char *path) {
    FILE *f = fopen(path, "rb"); if (!f) return NULL;
    char *b = malloc(TOML_MAX + 1); size_t n = b ? fread(b, 1, TOML_MAX, f) : 0; fclose(f);
    if (b) b[n] = 0;
    return b;
}
static const char *toml_space(const char *p, int lines) {
    for (;;) {
        while (*p == ' ' || *p == '\t' || (lines && (*p == '\r' || *p == '\n'))) p++;
        if (*p != '#') return p;
        while (*p && *p != '\n') p++;
    }
}
static const char *toml_value(const char *p, char *out, size_t cap) {
    size_t n = 0;
#define PUT(c) do { if (n + 1 < cap) out[n++] = (c); } while (0)
    if (*p == '"' || *p == '\'') {
        char q = *p++;
        while (*p && *p != q && *p != '\n') {
            if (q == '"' && *p == '\\' && p[1] && p[1] != '\n') { p++; PUT(*p == 'n' ? '\n' : *p == 't' ? ' ' : *p); p++; }
            else { PUT(*p); p++; }
        }
        if (*p == q) p++;
    } else while (*p && !strchr(" \t\r\n,]#", *p)) { PUT(*p); p++; }
#undef PUT
    out[n] = 0;
    return p;
}
static void toml_read(const char *text, toml_fn fn, void *user) {
    const char *p = text; int in_table = 0; char key[64], val[1024];
    if (!strncmp(p, "\xEF\xBB\xBF", 3)) p += 3;             /* (Notepad's byte order mark) */
    while (*(p = toml_space(p, 1))) {
        const char *line = p;
        if (*p == '[') { in_table = 1; while (*p && *p != '\n') p++; continue; }
        size_t n = strcspn(p, " \t=\r\n");
        snprintf(key, sizeof key, "%.*s", (int)(n < sizeof key ? n : sizeof key - 1), p);
        p = toml_space(p + n, 0);
        if (*p == '=') {
            p = toml_space(p + 1, 0);
            if (*p == '[') {
                p = toml_space(p + 1, 1);
                for (int i = 0; *p && *p != ']'; ) {
                    const char *was = p;
                    if (*p == ',') { p = toml_space(p + 1, 1); continue; }
                    p = toml_value(p, val, sizeof val);
                    if (p == was) break;
                    if (!in_table) fn(user, key, val, i);
                    i++; p = toml_space(p, 1);
                }
                if (*p == ']') p++;
            } else { p = toml_value(p, val, sizeof val); if (!in_table) fn(user, key, val, 0); }
        }
        while (*p && *p != '\n') p++;                        /* (anything else on the line) */
        if (p == line) break;
    }
}
static int same_nocase(const char *a, const char *b) {
    for (;; a++, b++) {
        int x = (uint8_t)*a, y = (uint8_t)*b;
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y) return 0;
        if (!x) return 1;
    }
}
static void id_add(id_list *l, const char *id) { if (id[0] && l->n < MOD_LIST_MAX) snprintf(l->s[l->n++], sizeof l->s[0], "%s", id); }
static void manifest_key(void *user, const char *k, const char *v, int item) {
    struct mod_self *m = user;
    if (!strcmp(k, "id")) snprintf(m->id, sizeof m->id, "%s", v);
    else if (!strcmp(k, "name")) snprintf(m->name, sizeof m->name, "%s", v);
    else if (!strcmp(k, "version")) snprintf(m->version, sizeof m->version, "%s", v);
    else if (!strcmp(k, "description")) snprintf(m->description, sizeof m->description, "%s", v);
    else if (!strcmp(k, "authors")) { size_t l = item ? strlen(m->authors) : 0; snprintf(m->authors + l, sizeof m->authors - l, "%s%s", item ? ", " : "", v); }
    else if (!strcmp(k, "api")) m->api = atoi(v);
    else if (!strcmp(k, "safe_start")) m->safe_start = !strcmp(v, "true");
    else if (!strcmp(k, "personal")) m->personal = !strcmp(v, "true");
    else if (!strcmp(k, "requires")) id_add(&m->requires, v);
    else if (!strcmp(k, "conflicts")) id_add(&m->conflicts, v);
}

/* ------------------------------------------------------------------ the folder */
static int is_dir(const char *p) { struct stat st; return !stat(p, &st) && S_ISDIR(st.st_mode); }
static int is_file(const char *p) { struct stat st; return !stat(p, &st) && S_ISREG(st.st_mode); }
static void problem(struct mod_self *m, int broken, const char *fmt, ...) {
    if (m->problem[0] && (m->broken || !broken)) return;     /* (the first that matters) */
    va_list ap; va_start(ap, fmt); vsnprintf(m->problem, sizeof m->problem, fmt, ap); va_end(ap);
    m->broken |= broken;
}
static struct mod_self *read_mod(const char *folder) {
    struct mod_self *m = calloc(1, sizeof *m); if (!m) return NULL;
    char p[MOD_PATH + 32];
    snprintf(m->folder, sizeof m->folder, "%s", folder);
    if (snprintf(m->path, sizeof m->path, "%s/%s", mods_dir, folder) >= (int)sizeof m->path || strlen(folder) >= sizeof m->folder) problem(m, 1, "The folder's name is too long");
    snprintf(p, sizeof p, "%s/mod.toml", m->path);
    char *t = read_text(p); if (t) { toml_read(t, manifest_key, m); free(t); }
    if (!m->id[0]) snprintf(m->id, sizeof m->id, "%s", folder);
    for (char *c = m->id; *c; c++) if (*c == '"' || *c == '\\' || (uint8_t)*c < ' ') *c = '_';   /* (written back to mods.toml) */
    if (!m->name[0]) snprintf(m->name, sizeof m->name, "%s", folder);
    snprintf(p, sizeof p, "%s/files", m->path); m->has_files = is_dir(p);
    snprintf(p, sizeof p, "%s/textures", m->path); m->has_textures = is_dir(p);
    snprintf(p, sizeof p, "%s/" PLUGIN_FILE, m->path); m->has_code = is_file(p);
    if (m->api > MOD_API_VERSION) problem(m, 1, "Needs a newer version of the game (mod API %d, this one has %d)", m->api, MOD_API_VERSION);
    if (!m->has_files && !m->has_textures && !m->has_code) problem(m, 1, "Nothing to load: no files folder, textures folder or " PLUGIN_FILE);
    m->on = 1;                                /* (a mod that was just put there is on) */
    return m;
}
/* a mod in one .arc file, as mods for the Wii game have it: an archive whose top folders are the disc's */
static uint8_t *read_arc(const char *path, uint32_t *size) {
    struct stat st; if (stat(path, &st) || st.st_size <= 0 || st.st_size > ARC_MOD_MAX) return NULL;
    FILE *f = fopen(path, "rb"); if (!f) return NULL;
    uint8_t *d = malloc((size_t)st.st_size); size_t n = d ? fread(d, 1, (size_t)st.st_size, f) : 0; fclose(f);
    if (n != (size_t)st.st_size || !arc_entries(d, n)) { free(d); return NULL; }
    *size = (uint32_t)n; return d;
}
static uint32_t arc32(const uint8_t *p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static void walk_arc(const struct mod_self *m, uint32_t i, uint32_t end, const char *dir, int depth, int mod, mods_file_fn fn) {
    const uint8_t *t = m->arc + arc32(m->arc + 4); const char *names = (const char *)t + arc32(t + 8) * 12; char p[600];
    while (i < end) {
        const uint8_t *e = t + i * 12; const char *name = names + (arc32(e) & 0xFFFFFF); uint32_t next = e[0] ? arc32(e + 8) : i + 1;
        int dot = !strcmp(name, ".");
        if (!dot && (!name[0] || strchr(name, '/') || strchr(name, '\\') || !strcmp(name, "..") || snprintf(p, sizeof p, "%s/%s", dir, name) >= (int)sizeof p)) { rt_log("mods", "%s: left out, a name in it can't be used", m->id); i = next; continue; }
        if (e[0]) { if (depth < DEPTH_MAX) walk_arc(m, i + 1, next, dot ? dir : p, depth + 1, mod, fn); }
        else if (!dot) fn(p + 1, m->path, m->arc + arc32(e + 4), arc32(e + 8), mod);
        i = next;
    }
}
static int arc_code, arc_disc;
static void look_at_arc(const char *path, const char *host, const uint8_t *data, uint32_t size, int mod) {
    static const char *const top[] = { "Effect/", "Env/", "HomeButton2/", "Layout/", "MovieDemo/", "Object/", "Replay/", "Sound/", "Stage/", "WorldMap/", "US/", "EU/", "JP/", "KR/", "TW/" };
    (void)host; (void)data; (void)size; (void)mod;
    char s[16]; snprintf(s, sizeof s, "%.*s", (int)strcspn(path, "/") + 1, path);
    arc_code |= same_nocase(s, "rels/") || same_nocase(s, "code/");
    for (size_t i = 0; i < sizeof top / sizeof *top; i++) arc_disc |= same_nocase(s, top[i]);
}
static struct mod_self *read_arc_mod(const char *file) {
    struct mod_self *m = calloc(1, sizeof *m); if (!m) return NULL;
    snprintf(m->folder, sizeof m->folder, "%s", file); snprintf(m->id, sizeof m->id, "%s", file);
    for (char *c = m->id; *c; c++) if (*c == '"' || *c == '\\' || (uint8_t)*c < ' ') *c = '_';
    snprintf(m->name, sizeof m->name, "%.*s", (int)strlen(file) - 4, file);
    m->on = 1; m->has_files = 1;
    if (snprintf(m->path, sizeof m->path, "%s/%s", mods_dir, file) >= (int)sizeof m->path || strlen(file) >= sizeof m->id) { problem(m, 1, "The file's name is too long"); return m; }
    if (!(m->arc = read_arc(m->path, &m->arc_size))) { problem(m, 1, "Can't be read as a .arc archive"); return m; }
    arc_code = arc_disc = 0; const uint8_t *t = m->arc + arc32(m->arc + 4); walk_arc(m, 1, arc32(t + 8), "", 0, 0, look_at_arc);
    if (arc_code) problem(m, 1, "Has code made for the Wii game, which can't run in this version");
    else if (!arc_disc) problem(m, 1, "Not a mod but a file of the game: it goes into a mod's folder, such as my-mod/files/Object");
    free(m->arc); m->arc = NULL;                /* (mods_init reads it again if it runs) */
    return m;
}
static int by_folder(const void *a, const void *b) { return strcmp((*(struct mod_self *const *)a)->folder, (*(struct mod_self *const *)b)->folder); }
static int find_id(struct mod_self **l, int n, const char *id) { for (int i = 0; i < n; i++) if (same_nocase(l[i]->id, id)) return i; return -1; }
static void move_to(struct mod_self **l, int from, int to) {
    struct mod_self *m = l[from];
    if (to < from) memmove(l + to + 1, l + to, sizeof *l * (size_t)(from - to));
    else memmove(l + from, l + from + 1, sizeof *l * (size_t)(to - from));
    l[to] = m;
}
typedef struct { struct mod_self **l; int n, placed; } saved_ctx;
static void saved_key(void *user, const char *k, const char *v, int item) {
    (void)item; saved_ctx *c = user; int i = find_id(c->l, c->n, v);
    if (i < 0) return;                                      /* (deleted since) */
    if (!strcmp(k, "order") && i >= c->placed) move_to(c->l, i, c->placed++);
    else if (!strcmp(k, "off")) c->l[i]->on = 0;
}
/* game/mods as it is now: in the saved order, new ones after them by name */
static int read_folder(struct mod_self **l) {
    int n = 0; DIR *d = opendir(mods_dir); struct dirent *de; char p[MOD_PATH + 300];
    if (!d) return 0;
    while ((de = readdir(d)) && n < MODS_MAX) {
        if (de->d_name[0] == '.') continue;
        snprintf(p, sizeof p, "%s/%s", mods_dir, de->d_name);
        size_t len = strlen(de->d_name);
        if (is_dir(p)) { if ((l[n] = read_mod(de->d_name))) n++; }
        else if (len > 4 && same_nocase(de->d_name + len - 4, ".zip") && (l[n] = calloc(1, sizeof **l))) {
            struct mod_self *m = l[n++];
            snprintf(m->folder, sizeof m->folder, "%s", de->d_name); snprintf(m->id, sizeof m->id, "%s", de->d_name); snprintf(m->name, sizeof m->name, "%s", de->d_name);
            problem(m, 1, "A zip file: unpack it into a folder of its own in mods");
        }
        else if (len > 4 && same_nocase(de->d_name + len - 4, ".arc")) { if ((l[n] = read_arc_mod(de->d_name))) n++; }
        else if (!nrun && !run_order && strncmp(de->d_name, "mods.toml", 9)) rt_log("mods", "%s is not used: a mod is a folder of its own in mods", de->d_name);   /* (said once, at the start) */
    }
    closedir(d);
    qsort(l, (size_t)n, sizeof *l, by_folder);
    for (int i = 0; i < n; i++) { int j = find_id(l, n, l[i]->id); if (j < i) { problem(l[i], 1, "Has the same id as %s", l[j]->name); snprintf(l[i]->id, sizeof l[i]->id, "%s", l[i]->folder); } }
    for (int i = 0; i < n; i++) { memcpy(l[i]->own_problem, l[i]->problem, sizeof l[i]->problem); l[i]->own_broken = l[i]->broken; }
    snprintf(p, sizeof p, "%s/mods.toml", mods_dir);
    char *t = read_text(p); saved_ctx c = {l, n, 0};
    if (t) { toml_read(t, saved_key, &c); free(t); }
    return n;
}
/* what mods need of each other, for the ones that are on (again after every change) */
static void check_mods(struct mod_self **l, int n) {
    for (int i = 0; i < n; i++) { memcpy(l[i]->problem, l[i]->own_problem, sizeof l[i]->problem); l[i]->broken = l[i]->own_broken; }
    for (int again = 1; again; ) {                          /* (one that can't run can take others with it) */
        again = 0;
        for (int i = 0; i < n; i++) {
            struct mod_self *m = l[i]; if (!m->on || m->broken) continue;
            for (int k = 0; k < m->requires.n && !m->broken; k++) {
                int j = find_id(l, n, m->requires.s[k]);
                if (j < 0) problem(m, 1, "Needs the mod \"%s\", which isn't there", m->requires.s[k]);
                else if (!l[j]->on || l[j]->broken) problem(m, 1, "Needs %s, which %s", l[j]->name, l[j]->broken ? "can't run" : "is off");
            }
            for (int k = 0; k < m->conflicts.n && !m->broken; k++) {
                int j = find_id(l, n, m->conflicts.s[k]);
                if (j >= 0 && j != i && l[j]->on && !l[j]->broken) problem(m, 1, "Doesn't work together with %s", l[j]->name);
            }
            again |= m->broken;
        }
    }
}
/* the order and what is on, as one text */
static char *order_text(struct mod_self **l, int n) {
    char *s = malloc((size_t)n * 66 + 1); if (!s) return NULL;
    char *o = s; *o = 0;
    for (int i = 0; i < n; i++) o += sprintf(o, "%c%s\n", l[i]->on ? '+' : '-', l[i]->id);
    return s;
}

/* ------------------------------------------------------------------ the start */
static void marker_path(char *p, size_t cap) { snprintf(p, cap, "%s/.starting", mods_dir); }
static int marker_read(void) {                              /* 0 none, 1 with mods, 2 a safe start */
    char p[MOD_PATH + 16]; marker_path(p, sizeof p);
    FILE *f = fopen(p, "r"); if (!f) return 0;
    int c = fgetc(f); fclose(f);
    return c == '2' ? 2 : 1;
}
static void marker_set(int v) {
    char p[MOD_PATH + 16]; marker_path(p, sizeof p);
    if (!v) { remove(p); marker_up = 0; return; }
    FILE *f = fopen(p, "w"); if (!f) return;
    fprintf(f, "%d\nThe game is starting with mods. If this file is still here at the next start, that one runs without them.\n", v); fclose(f);
    marker_up = 1;
}
void mods_started(void) { if (marker_up) marker_set(0); }

/* new versions a mod updater got (mod_api.h mods_dir): in place before any mod is read. The version before goes to .old */
static void delete_tree(const char *p, int depth) {
    struct stat st;
#ifdef _WIN32
    DWORD a = GetFileAttributesA(p); if (a == INVALID_FILE_ATTRIBUTES) return;
    if (a & FILE_ATTRIBUTE_REPARSE_POINT) { if (a & FILE_ATTRIBUTE_DIRECTORY) RemoveDirectoryA(p); else DeleteFileA(p); return; }   /* (a link: not what it leads to) */
    if (a & FILE_ATTRIBUTE_READONLY) SetFileAttributesA(p, a & ~(DWORD)FILE_ATTRIBUTE_READONLY);
    if (stat(p, &st)) return;
#else
    if (lstat(p, &st)) return;
#endif
    if (!S_ISDIR(st.st_mode)) { remove(p); return; }
    DIR *d = opendir(p); struct dirent *de; char q[MOD_PATH + 600];
    while (d && depth < 2 * DEPTH_MAX && (de = readdir(d))) if (strcmp(de->d_name, ".") && strcmp(de->d_name, "..") && snprintf(q, sizeof q, "%s/%s", p, de->d_name) < (int)sizeof q) delete_tree(q, depth + 1);
    if (d) closedir(d);
#ifdef _WIN32
    RemoveDirectoryA(p);
#else
    rmdir(p);
#endif
}
static void take_new(void) {
    char dir[MOD_PATH + 16], ready[MOD_PATH + 300], from[MOD_PATH + 300], to[MOD_PATH + 300], old[MOD_PATH + 300], names[MODS_MAX][128]; int n = 0;
    snprintf(dir, sizeof dir, "%s/.new", mods_dir);
    DIR *d = opendir(dir); struct dirent *de; if (!d) return;
    while ((de = readdir(d)) && n < MODS_MAX) { size_t l = strlen(de->d_name); if (l > 6 && l < 128 && !strcmp(de->d_name + l - 6, ".ready")) snprintf(names[n++], 128, "%.*s", (int)l - 6, de->d_name); }
    closedir(d);
    for (int i = 0; i < n; i++) {
        snprintf(ready, sizeof ready, "%s/%s.ready", dir, names[i]); snprintf(from, sizeof from, "%s/%s", dir, names[i]);
        snprintf(to, sizeof to, "%s/%s", mods_dir, names[i]); snprintf(old, sizeof old, "%s/.old", mods_dir);
        remove(ready);                          /* (tried once: what can't be put there now is not tried at every start) */
        if (names[i][0] == '.' || !is_dir(from)) continue;
#ifdef _WIN32
        CreateDirectoryA(old, NULL);
#else
        mkdir(old, 0777);
#endif
        snprintf(old, sizeof old, "%s/.old/%s", mods_dir, names[i]); delete_tree(old, 0);
        int had = is_dir(to);
        if (had && rename(to, old)) { rt_log("mods", "%s: the new version can't take its place, the old one stays", names[i]); continue; }
        if (rename(from, to)) { rt_log("mods", "%s: the new version can't be put in its place", names[i]); if (had && rename(old, to)) rt_log("mods", "%s: its folder is now %s", names[i], old); continue; }
        rt_log("mods", "%s: the new version is in place", names[i]);
    }
}

void mods_init(void) {
    snprintf(mods_dir, sizeof mods_dir, "%s/mods", g_root);
    const char *e = getenv("RT_MODS");
    if (e ? *e == '0' : g_det || !rt_setting("mods", 1)) { rt_log("mods", "off (%s)", e ? "RT_MODS = 0" : g_det ? "a deterministic run" : "mods = 0 in settings.ini"); return; }
    if (!is_dir(mods_dir)) return;                          /* (nothing said, nothing changed) */
    take_new();
    nlist = read_folder(list); check_mods(list, nlist);
    run_order = order_text(list, nlist);
    int before = marker_read();
    static struct mod_self *all[MODS_MAX];
    int n = read_folder(all);                               /* (the run's own copy: the list can be read again) */
    if (before) for (int i = 0; i < n; i++) if (all[i]->on && (before == 2 || !all[i]->safe_start)) { all[i]->on = 0; left_out++; }
    check_mods(all, n);
    for (int i = 0; i < n; i++) {
        struct mod_self *m = all[i];
        if (m->problem[0]) rt_log("mods", "%s: %s", m->id, m->problem);
        if (!m->on || m->broken) continue;
        if (!m->has_textures && !m->has_code && same_nocase(m->path + strlen(m->path) - 4, ".arc") && !is_dir(m->path) && !(m->arc = read_arc(m->path, &m->arc_size))) continue;
        m->running = 1; run[nrun++] = m;
        rt_log("mods", "on: %s (%s %s)%s%s%s", m->id, m->name, m->version, m->has_files ? " files" : "", m->has_textures ? " textures" : "", m->has_code ? " code" : "");
    }
    if (left_out) {
        snprintf(notice, sizeof notice, "The game closed while it was starting, so %s off this time", before == 2 ? "all mods are" : "the other mods are");
        rt_log("mods", "%s", notice);
    }
    rt_log("mods", "%d of %d mods on", nrun, n);
    if (nrun) marker_set(before ? 2 : 1); else marker_set(0);
}
/* the disc (rt_disc.c): `mod` has `files` files that `first`, more important, has too */
void mods_overlap(int mod, int first, int files) {
    struct mod_self *m = run[mod];
    if (!m->note[0]) snprintf(m->note, sizeof m->note, "%d file%s taken from %s instead, which comes first", files, files == 1 ? " is" : "s are", run[first]->name);
    rt_log("mods", "%s: %d file(s) also in %s, which comes first", m->id, files, run[first]->id);
}
int mods_running(void) { return nrun; }

/* ------------------------------------------------------------------ files */
static int skip_name(const char *n) { return n[0] == '.' || same_nocase(n, "desktop.ini") || same_nocase(n, "thumbs.db"); }
static void walk_files(const char *host, const char *disc, int depth, int mod, mods_file_fn fn) {
    DIR *d = opendir(host); struct dirent *de; if (!d) return;
    while ((de = readdir(d))) {
        if (skip_name(de->d_name)) continue;
        char h[MOD_PATH + 600], p[600]; struct stat st;
        if (snprintf(h, sizeof h, "%s/%s", host, de->d_name) >= (int)sizeof h || snprintf(p, sizeof p, "%s/%s", disc, de->d_name) >= (int)sizeof p) { rt_log("mods", "%s: path too long: %s", run[mod]->id, de->d_name); continue; }
        if (stat(h, &st)) continue;
        if (S_ISDIR(st.st_mode)) { if (depth < DEPTH_MAX) walk_files(h, p, depth + 1, mod, fn); }
        else fn(p + 1, h, NULL, (uint32_t)st.st_size, mod);
    }
    closedir(d);
}
void mods_each_file(mods_file_fn fn) {
    char p[MOD_PATH + 16];
    for (int i = 0; i < nrun; i++) if (run[i]->arc) walk_arc(run[i], 1, arc32(run[i]->arc + arc32(run[i]->arc + 4) + 8), "", 0, i, fn);
        else if (run[i]->has_files) { snprintf(p, sizeof p, "%s/files", run[i]->path); walk_files(p, "", 0, i, fn); }
}
void mods_each_textures(void (*fn)(const char *dir)) {
    char p[MOD_PATH + 16];
    for (int i = 0; i < nrun; i++) if (run[i]->has_textures) { snprintf(p, sizeof p, "%s/textures", run[i]->path); fn(p); }
}

/* ------------------------------------------------------------------ code: what a plugin can call */
static const mod_screen *screens[SCREENS_MAX]; static int nscreens;
static int starting;                    /* the plugins' nsmbw_mod_init are running */
static struct { void (*fn)(void *); void *user; struct mod_self *mod; } frame_fns[FRAME_FNS_MAX]; static int nframe_fns;
int mods_screens(void) { return nscreens; }
const mod_screen *mods_screen(int i) { return screens[i]; }

static void host_log(mod_self *self, const char *fmt, ...) {
    char t[1024]; va_list ap; va_start(ap, fmt); vsnprintf(t, sizeof t, fmt, ap); va_end(ap);
    rt_log("mod", "%s: %s", self->id, t);
}
static const char *host_folder(mod_self *self) { return self->path; }
static uint32_t mod_memory_at = MOD_MEMORY;
static uint8_t *host_memory(uint32_t a) { return (a >= 0x80000000u && a < 0x81800000u) || (a >= 0x90000000u && a < mod_memory_at) ? G(a) : NULL; }
static void host_on_frame(mod_self *self, void (*fn)(void *), void *user) {
    if (nframe_fns >= FRAME_FNS_MAX) { rt_log("mods", "%s: too many on_frame functions", self->id); return; }
    frame_fns[nframe_fns].fn = fn; frame_fns[nframe_fns].mod = self; frame_fns[nframe_fns++].user = user;
}
static int host_add_screen(mod_self *self, const mod_screen *s) {
    if (nscreens >= SCREENS_MAX || !s || !s->title || !s->input || !s->draw) { rt_log("mods", "%s: its screen can't be added", self->id); return 0; }
    screens[nscreens++] = s; return 1;
}
/* ---- API 8: overlays, the mouse, the keys, memory, the disc's files ---- */
static struct { void (*fn)(void *); void *user; } overlays[OVERLAYS_MAX]; static int noverlays;
static volatile uint32_t buttons_now[2];
static int host_add_overlay(mod_self *self, void (*fn)(void *), void *user) {
    if (!starting || !fn || noverlays >= OVERLAYS_MAX) { rt_log("mods", "%s: its overlay can't be added", self->id); return 0; }
    overlays[noverlays].fn = fn; overlays[noverlays++].user = user; return 1;
}
void mods_draw(void) { for (int i = 0; i < noverlays; i++) overlays[i].fn(overlays[i].user); }
static void host_take_input(mod_self *self, int on) { self->takes_input = on != 0; }
int mods_take_input(void) { for (int i = 0; i < nrun; i++) if (run[i]->takes_input && run[i]->running) return 1; return 0; }
void mods_buttons_seen(int keyboard, uint32_t b) { buttons_now[keyboard != 0] = b; }
static uint32_t host_buttons(int keyboard) { return buttons_now[keyboard != 0]; }
static void host_mouse(mod_self *self, mod_mouse *o) {
    plat_mouse_state m; plat_mouse(&m);
    *o = (mod_mouse){ .x = m.x, .y = m.y, .inside = m.inside, .down = m.down, .wheel = m.wheel - self->wheel_seen };
    for (int b = 0; b < 3; b++) if (m.presses[b] != self->mouse_seen[b]) { o->pressed |= 1u << b; self->mouse_seen[b] = m.presses[b]; }
    self->wheel_seen = m.wheel;
}
static void host_show_mouse(mod_self *self, int on) {
    self->shows_mouse = on != 0; int any = 0;
    for (int i = 0; i < nrun; i++) any |= run[i]->shows_mouse;
    plat_mouse_show(any);
}
static int host_key(mod_self *self, int vk) {
    if (vk <= 0 || vk >= 256) return 0;
    uint32_t n = 0; int r = bind_key_held(vk, &n);
    if (n != self->key_seen[vk]) { r |= 2; self->key_seen[vk] = n; }
    return r;
}
static uint32_t host_game_memory(mod_self *self, uint32_t bytes) {
    uint32_t at = mod_memory_at; bytes = (bytes + 31) & ~31u;
    if (session_on()) { rt_log("mods", "%s: no new game memory while a session is on", self->id); return 0; }   /* (it wouldn't go back with the game) */
    if (!bytes || bytes > MOD_MEMORY_END - at) { rt_log("mods", "%s: no memory left (%u bytes)", self->id, bytes); return 0; }
    mod_memory_at += bytes; return at;
}
uint32_t mods_memory(uint32_t *at) { *at = MOD_MEMORY; return mod_memory_at - MOD_MEMORY; }
static int host_keep_state(mod_self *self, void *data, uint32_t bytes) {
    if (!starting || !rb_mod_block(data, bytes)) { rt_log("mods", "%s: can't keep %u bytes of its state", self->id, bytes); return 0; }
    self->keeps_state = 1; return 1;
}
static int host_world_split(mod_self *self) { (void)self; return session_world_split(); }
static void host_world_common(mod_self *self, uint32_t at, uint32_t n) { (void)self; uint32_t a, all = mods_memory(&a); if (at >= a && n <= all && at - a <= all - n) world_common(at, n); }
static const void *host_state_data(size_t *n) { return session_state_data(n); }
static int host_state_set(const void *p, size_t n) { return session_state_set(p, n); }
/* what a mod is, for comparing two PCs: its order (print's place), code and files */
static void print_file(const char *disc_path, const char *host_path, const uint8_t *data, uint32_t size, int mod) {
    if (data) return;                                       /* (a .arc: hashed whole) */
    uint64_t h = 1469598103934665603ull; for (const char *c = disc_path; *c; c++) h = (h ^ (uint8_t)*c) * 1099511628211ull;
    run[mod]->print += session_file_hash(host_path, h);     /* (a sum: the folder's order doesn't matter) */
}
/* a mod that changes nothing of the game (personal = true) can be on on one PC only. One with files for the disc, hooks
   or a state of its own is compared, whatever it says */
static int compared(const struct mod_self *m) { return m->running && !(m->personal && !m->has_files && !m->arc && !m->hooks && !m->keeps_state); }
static int host_session_print(int i, mod_print *o) {
    static int done;
    if (i == 0) { *o = (mod_print){"game", rt_version(), rt_exe_hash()}; return 1; }
    if (!done) {
        done = 1; mods_each_file(print_file);
        for (int k = 0; k < nrun; k++) {
            char p[MOD_PATH + 16];
            if (run[k]->arc) run[k]->print = session_file_hash(run[k]->path, 1);
            if (run[k]->has_code) { snprintf(p, sizeof p, "%s/" PLUGIN_FILE, run[k]->path); run[k]->print += session_file_hash(p, 2); }
        }
    }
    for (int k = 0; k < nrun; k++) if (compared(run[k]) && --i == 0) { *o = (mod_print){run[k]->id, run[k]->version, run[k]->print}; return 1; }
    if (--i == 0) { int w = rt_widescreen(); *o = (mod_print){"picture", w ? "16:9" : "4:3", w ? 1 : 2}; return 1; }     /* (the game booted with it, and objects keep it) */
    return 0;
}
static void *host_read_disc(const char *path, uint32_t *size) { return disc_copy(path, size); }
static void host_free_disc(void *p) { free(p); }
static void use_list(struct mod_self **now, int n) {
    for (int i = 0; i < nlist; i++) free(list[i]);
    memcpy(list, now, sizeof *list * (size_t)n); nlist = n;
    check_mods(list, nlist);
}
static void host_scan(void) {
    static struct mod_self *now[MODS_MAX];
    int n = read_folder(now);
    for (int i = 0, placed = 0; i < nlist; i++) {           /* the choices so far */
        int j = find_id(now, n, list[i]->id); if (j < 0) continue;
        now[j]->on = list[i]->on;
        if (j >= placed) move_to(now, j, placed++);
    }
    use_list(now, n);
}
static void host_discard(void) { static struct mod_self *now[MODS_MAX]; use_list(now, read_folder(now)); }
static int host_count(void) { return nlist; }
static int host_get(mod_self *self, int i, mod_entry *o) {
    if (i < 0 || i >= nlist) return 0;
    struct mod_self *m = list[i], *r = NULL;
    for (int k = 0; k < nrun; k++) if (!strcmp(run[k]->folder, m->folder)) r = run[k];
    o->flags = (m->on ? MOD_IS_ON : 0) | (r && r->running ? MOD_IS_RUNNING : 0) | (m->has_files ? MOD_HAS_FILES : 0) | (m->has_textures ? MOD_HAS_TEXTURES : 0)
             | (m->has_code ? MOD_HAS_CODE : 0) | (r && r == self ? MOD_IS_SELF : 0)
             | (m->broken || (r && r->broken) ? MOD_CANT_RUN : 0);
    o->id = m->id; o->name = m->name; o->version = m->version; o->authors = m->authors; o->description = m->description;
    o->problem = m->problem[0] || !r ? m->problem : r->problem[0] ? r->problem : r->note;
    return 1;
}
static void host_set_on(int i, int on) { if (i >= 0 && i < nlist) { list[i]->on = on != 0; check_mods(list, nlist); } }
static int host_move(int i, int to) {
    if (i < 0 || i >= nlist) return i;
    if (to < 0) to = 0;
    if (to >= nlist) to = nlist - 1;
    if (to != i) move_to(list, i, to);
    return to;
}
static int host_changed(void) {
    if (left_out) return 1;                                 /* (what is chosen isn't what runs) */
    char *t = order_text(list, nlist); int c = !t || !run_order || strcmp(t, run_order) != 0; free(t);
    return c;
}
static void write_ids(FILE *f, const char *key, int only_off) {
    fprintf(f, "%s = [", key);
    for (int i = 0, k = 0; i < nlist; i++) if (!only_off || !list[i]->on) fprintf(f, "%s\n    \"%s\"", k++ ? "," : "", list[i]->id);
    fprintf(f, "\n]\n");
}
static int host_save(void) {
    char p[MOD_PATH + 16], t[MOD_PATH + 16];
    snprintf(p, sizeof p, "%s/mods.toml", mods_dir); snprintf(t, sizeof t, "%s/mods.toml.new", mods_dir);
    FILE *f = fopen(t, "w"); if (!f) { rt_log("mods", "can't write %s", t); return 0; }
    fprintf(f, "# Which mods are on, and their order: where two have the same file, the first one's is used.\n");
    write_ids(f, "order", 0); write_ids(f, "off", 1);
    int bad = ferror(f); if (fclose(f)) bad = 1;
#ifdef _WIN32
    if (!bad && !MoveFileExA(t, p, MOVEFILE_REPLACE_EXISTING)) bad = 1;
#else
    if (!bad && rename(t, p)) bad = 1;
#endif
    if (bad) { remove(t); rt_log("mods", "can't write %s", p); }
    return !bad;
}
typedef struct { const char *key; char *out; int cap, found; } value_ctx;
static void value_key(void *user, const char *k, const char *v, int item) { value_ctx *c = user; if (!item && !strcmp(k, c->key)) { snprintf(c->out, (size_t)c->cap, "%s", v); c->found = 1; } }
static int host_value(int i, const char *key, char *out, int cap) {
    if (cap > 0) out[0] = 0;
    if (i < 0 || i >= nlist || cap <= 0) return 0;
    char p[MOD_PATH + 32]; snprintf(p, sizeof p, "%s/mod.toml", list[i]->path);
    char *t = read_text(p); if (!t) return 0;
    value_ctx c = {key, out, cap, 0}; toml_read(t, value_key, &c); free(t);
    return c.found;
}
static const char *host_mod_folder(int i) { return i >= 0 && i < nlist && is_dir(list[i]->path) ? list[i]->folder : ""; }
static const char *host_mods_dir(void) { return mods_dir; }
static const char *host_notice(void) { return notice; }
static void host_open_folder(void) {
#ifdef _WIN32
    /* (shell32 by hand: the game isn't linked with it) */
    typedef HINSTANCE (WINAPI *shell_fn)(HWND, LPCSTR, LPCSTR, LPCSTR, LPCSTR, INT);
    HMODULE h = LoadLibraryA("shell32.dll"); shell_fn f = h ? (shell_fn)(void *)GetProcAddress(h, "ShellExecuteA") : NULL;
    char p[MOD_PATH]; snprintf(p, sizeof p, "%s", mods_dir);
    for (char *c = p; *c; c++) if (*c == '/') *c = '\\';
    if (f) f(NULL, "open", p, NULL, NULL, SW_SHOWNORMAL);
#else
    rt_log("mods", "the mods folder: %s", mods_dir);
#endif
}
static void host_restart(void) { plat_restart(); }

/* ------------------------------------------------------------------ code: loading it */
static nsmbw_mod_init_fn plugin_open(const char *path, char *why, size_t cap) {
#ifdef _WIN32
    char p[MOD_PATH + 16], full[MOD_PATH + 16]; snprintf(p, sizeof p, "%s", path);
    for (char *c = p; *c; c++) if (*c == '/') *c = '\\';
    if (!GetFullPathNameA(p, sizeof full, full, NULL)) snprintf(full, sizeof full, "%s", p);
    HMODULE h = LoadLibraryExA(full, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);   /* (DLLs it needs: from its own folder) */
    if (!h) { snprintf(why, cap, PLUGIN_FILE " can't be loaded (Windows error %lu)", GetLastError()); return NULL; }
    nsmbw_mod_init_fn f = (nsmbw_mod_init_fn)(void *)GetProcAddress(h, "nsmbw_mod_init");
#else
    void *h = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!h) { snprintf(why, cap, PLUGIN_FILE " can't be loaded (%s)", dlerror()); return NULL; }
    nsmbw_mod_init_fn f = (nsmbw_mod_init_fn)dlsym(h, "nsmbw_mod_init");
#endif
    if (!f) snprintf(why, cap, PLUGIN_FILE " has no nsmbw_mod_init");
    return f;
}
static const char *mod_id(const mod_self *m) { return m->id; }
/* what mods share with each other: added in the mods' order, as they start in it */
static struct { char name[64]; const void *what; } shares[SHARES_MAX]; static int nshares;
static int host_share(mod_self *self, const char *name, const void *what) {
    if (!starting || !name || !what || strlen(name) >= sizeof shares->name || nshares >= SHARES_MAX) { rt_log("mods", "%s: can't share %s", self->id, name ? name : "(no name)"); return 0; }
    snprintf(shares[nshares].name, sizeof shares->name, "%s", name); shares[nshares++].what = what;
    return 1;
}
static const void *host_shared(const char *name, int i) {
    for (int k = 0; k < nshares; k++) if (!strcmp(shares[k].name, name) && i-- == 0) return shares[k].what;
    return NULL;
}
static uint32_t host_add_filter(mod_self *self, const mod_filter *f) {
    uint32_t c = starting ? gx_filter_add(f) : 0;
    if (!c) rt_log("mods", "%s: can't add a filter", self->id);
    return c;
}
static uint32_t host_add_palette_filter(mod_self *self, const mod_palette *p) {
    uint32_t c = starting ? gx_filter_add_palette(p) : 0;
    if (!c) rt_log("mods", "%s: can't add a palette filter", self->id);
    return c;
}
void mods_load_code(void) {
    static mod_host host;
    host = (mod_host){ .api = MOD_API_VERSION, .size = sizeof(mod_host),
        .log = host_log, .folder = host_folder, .game_version = rt_version, .memory = host_memory, .on_frame = host_on_frame, .add_screen = host_add_screen,
        .mods_scan = host_scan, .mods_count = host_count, .mods_get = host_get, .mods_set_on = host_set_on, .mods_move = host_move,
        .mods_changed = host_changed, .mods_save = host_save, .mods_discard = host_discard, .mods_notice = host_notice,
        .mods_open_folder = host_open_folder, .restart_game = host_restart,
        .share = host_share, .shared = host_shared,
        .mods_value = host_value, .mods_folder = host_mod_folder, .mods_dir = host_mods_dir,
        .add_filter = host_add_filter,
        .add_palette_filter = host_add_palette_filter,
        .add_overlay = host_add_overlay, .take_input = host_take_input, .buttons = host_buttons, .mouse = host_mouse, .show_mouse = host_show_mouse,
        .key = host_key, .typed = plat_text_char, .game_memory = host_game_memory, .read_disc = host_read_disc, .free_disc = host_free_disc,
        .session_start = session_start, .session_stop = session_stop, .session_state = session_state, .session_refused = session_refused, .keep_state = host_keep_state, .state_hash = session_hash,
        .state_data = host_state_data, .state_set = host_state_set, .local_players = remotes_local_players, .local_buttons = remotes_local_buttons,
        .session_print = host_session_print,
        .world_split = host_world_split, .worlds = world_count, .world = world_now, .world_show = world_show, .world_end = session_world_end, .world_alone = session_world_alone, .world_common = host_world_common };
    starting = 1;
    menu_mod_host(&host); modhook_host(&host, mod_id);
    for (int i = 0; i < nrun; i++) {
        struct mod_self *m = run[i]; if (!m->has_code) continue;
        char p[MOD_PATH + 16], why[200] = ""; snprintf(p, sizeof p, "%s/" PLUGIN_FILE, m->path);
        nsmbw_mod_init_fn f = plugin_open(p, why, sizeof why);
        if (f) {
            int b0 = rb_mod_blocks_n(); int s0 = nscreens, f0 = nframe_fns, h0 = nshares, o0 = noverlays, k0 = modhook_count(); modhook_mark();
            int r = f(&host, m);
            if (r == MOD_OK) { m->hooks = modhook_count() - k0; rt_log("mods", "%s: code loaded", m->id); continue; }
            nscreens = s0; nframe_fns = f0; nshares = h0; noverlays = o0; m->takes_input = 0; m->keeps_state = 0; rb_mod_undo(b0); modhook_undo();                 /* (nothing of it is called again) */
            if (r == MOD_TOO_NEW) snprintf(why, sizeof why, "Needs a newer version of the game");
            else snprintf(why, sizeof why, "Its code stopped at the start (%d)", r);
        }
        m->running = 0; problem(m, 1, "%s", why); rt_log("mods", "%s: %s", m->id, why);
    }
    modhook_done(); starting = 0;
}
void mods_field(void) {
    if (marker_up && g_frames_presented >= START_OK_FRAMES) mods_started();
    for (int i = 0; i < nframe_fns; i++) if (!g_resim || frame_fns[i].mod->keeps_state) { modhook_inside(1); frame_fns[i].fn(frame_fns[i].user); modhook_inside(0); }   /* (a field that runs again: only for those whose state went back too) */
}
