/* rt_disc.c - serve reads of the game's (decrypted) data partition from the extracted files.
 * Partition-space layout: boot.bin @0, bi2.bin @0x440, apploader @0x2440, main.dol and
 * fst.bin at the offsets in boot.bin, and every FST file at its FST offset (<<2 on Wii).
 * The files of the mods in game/mods (rt_mods.c) go on top: overlay() below. */
#include "rt.h"
#include "rt_mods.h"
#include "rt_perf.h"
RT_STATE_FILE                                   /* (this file's variables are part of a save state: rt_state.c) */

typedef struct { uint64_t off; uint32_t size; char path[512]; FILE *fp; uint8_t *volatile mem; int stream, made; } disc_file;   /* made: only in memory (path: where it is from) */
static disc_file *files RT_LOCAL; static int nfiles RT_LOCAL;

static int cmp_off(const void *a, const void *b) {
    const disc_file *x = a, *y = b; return x->off < y->off ? -1 : x->off > y->off;
}
static void add(uint64_t off, uint32_t size, const char *path) {
    files = realloc(files, sizeof *files * (nfiles + 1));
    disc_file *f = &files[nfiles++]; memset(f, 0, sizeof *f);
    f->off = off; f->size = size; snprintf(f->path, sizeof f->path, "%s", path);
    size_t n = strlen(f->path); f->stream = n > 6 && !strcmp(f->path + n - 6, ".brstm");   /* (streamed music: read a little at a time) */
}
static uint32_t be32(const uint8_t *p) { return ((uint32_t)p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }

static int walk(const uint8_t *fst, const char *names, uint32_t idx, uint32_t end, const char *dir) {
    while (idx < end) {
        const uint8_t *e = fst + idx * 12;
        const char *name = names + (be32(e) & 0xFFFFFF);
        char path[512]; snprintf(path, sizeof path, "%s/%s", dir, name);
        if (e[0]) { walk(fst, names, idx + 1, be32(e + 8), path); idx = be32(e + 8); }
        else { add((uint64_t)be32(e + 4) << 2, be32(e + 8), path); idx++; }
    }
    return 0;
}

/* The whole disc (a few hundred MB) is read into RAM by a background thread at startup, so the
   game's disc reads - which on the Wii run in the background while the game keeps going - are
   memory copies here instead of file reads that stall the emulated CPU. Until a file is in RAM
   it is read from disk as before. RT_NODISCRAM=1 turns it off.
   The game's own reads come first: with the files not in the OS's cache yet (the first run after
   a reboot) the background copy and the game's reads fought over the drive - a world map load
   took 2.8 s on a PC whose copy took 32 s. So a read of a file not in RAM yet reads the whole file
   at once (one sequential read, then it is in RAM like the others; up to DISC_WHOLE_MAX, not the
   streamed music, which the game reads a little at a time while it plays), and the background
   copy pauses while the game has done that in the last DISC_YIELD_NS. */
#define DISC_WHOLE_MAX  (4u << 20)             /* (the level / world map archives are under 3 MB; the sound archive, 15 MB, is read in pieces) */
#define DISC_CHUNK      (1u << 20)             /* the background copy reads this much at a time */
#define DISC_YIELD_NS   300000000ull           /* (300 ms) */
uint64_t g_disc_ns RT_LOCAL;                                          /* time spent in disc reads (perf) */
static uint64_t disc_game_read_at RT_LOCAL;   /* rt_now_ns() of the game's last read from disk */
static void disc_sleep_ms(int ms);
/* a file into a new buffer: NULL if it can't be read whole */
static uint8_t *read_whole(const char *path, uint32_t size, int background) {
    FILE *fp = fopen(path, "rb"); if (!fp) return NULL;
    uint8_t *m = malloc(size ? size : 1); uint32_t done = 0;
    while (m && done < size) {
        if (background) while (rt_now_ns() - __atomic_load_n(&disc_game_read_at, __ATOMIC_RELAXED) < DISC_YIELD_NS) disc_sleep_ms(20);
        uint32_t want = size - done < DISC_CHUNK ? size - done : DISC_CHUNK;
        size_t got = fread(m + done, 1, want, fp); done += (uint32_t)got;
        if (got < want) break;
    }
    fclose(fp);
    if (m && done != size) { free(m); m = NULL; }
    return m;
}
/* publish a file's buffer: whoever reads it first (the game or the background copy) wins */
static uint8_t *publish(disc_file *f, uint8_t *m) {
    uint8_t *none = NULL;
    if (__atomic_compare_exchange_n(&f->mem, &none, m, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) return m;
    free(m); return none;                       /* (the other one's) */
}
#ifdef _WIN32
#include <windows.h>
static void disc_sleep_ms(int ms) { Sleep((DWORD)ms); }
static DWORD WINAPI preload_thread(LPVOID a)
#else
#include <pthread.h>
#include <time.h>
static void disc_sleep_ms(int ms) { struct timespec t = { 0, ms * 1000000L }; nanosleep(&t, NULL); }
static void *preload_thread(void *a)
#endif
{
    (void)a;
    uint64_t t0 = rt_now_ns(), total = 0;
    for (int i = 0; i < nfiles; i++) {
        disc_file *f = &files[i];
        if (__atomic_load_n(&f->mem, __ATOMIC_ACQUIRE)) continue;
        uint8_t *m = read_whole(f->path, f->size, 1);
        if (!m) continue;
        publish(f, m);
        total += f->size;
    }
    rt_log("disc", "disc in RAM: %.0f MB in %.1f s", total / 1048576.0, (rt_now_ns() - t0) / 1e9);
    return 0;
}
static void disc_preload_start(void) {
    if (getenv("RT_NODISCRAM")) return;
#ifdef _WIN32
    HANDLE h = CreateThread(NULL, 0, preload_thread, NULL, 0, NULL);
    if (h) { SetThreadPriority(h, THREAD_PRIORITY_BELOW_NORMAL); CloseHandle(h); }
#else
    pthread_t t; if (!pthread_create(&t, NULL, preload_thread, NULL)) pthread_detach(t);
#endif
}

/* ---- the mods' files ----
   The FST becomes a tree, the mods' files go into it (the disc's own file replaced, or a new one),
   and a new FST is written from it: replaced and new files are at offsets past the end of the disc,
   so that any size fits, and the rest stay where they were. Paths are compared as the game does
   (DVDConvertPathToEntrynum: case-blind). With no such file the disc's FST is used untouched. */
#define MOD_FILE_ALIGN 64u                      /* (the game reads up to 31 bytes past a file's end: zeros there) */
typedef struct fst_node {
    const char *name; int dir; uint32_t words, size;    /* words: the offset in 4-byte words */
    int mod;                                    /* the mod it is from, -1 the disc's */
    struct ov_part *parts, *last_part;          /* an archive's: the mods' files inside it */
    const uint8_t *data; const char *host;      /* (arc_build) where a mod's file in an archive is */
    struct fst_node *kids, *last, *next;
    uint32_t index, end;                        /* (when written) */
} fst_node;
static fst_node *ov_root RT_LOCAL; static uint64_t ov_end RT_LOCAL;
static int ov_replaced RT_LOCAL, ov_added RT_LOCAL; static int *ov_overlaps RT_LOCAL;   /* [mod * mods + the more important one] */
static fst_node *node_new(fst_node *dir, const char *name, int is_dir) {
    fst_node *n = calloc(1, sizeof *n); if (!n) rt_fatal("out of memory (mods)");
    n->name = name; n->dir = is_dir; n->mod = -1;
    if (dir) { if (dir->last) dir->last->next = n; else dir->kids = n; dir->last = n; }
    return n;
}
static void tree_read(const uint8_t *fst, const char *names, uint32_t idx, uint32_t end, fst_node *dir) {
    while (idx < end) {
        const uint8_t *e = fst + idx * 12;
        fst_node *n = node_new(dir, names + (be32(e) & 0xFFFFFF), e[0] != 0);
        if (e[0]) { tree_read(fst, names, idx + 1, be32(e + 8), n); idx = be32(e + 8); }
        else { n->words = be32(e + 4); n->size = be32(e + 8); idx++; }
    }
}
static int same_name(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        int x = (uint8_t)a[i], y = (uint8_t)b[i];
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y || !x) return 0;
    }
    return a[n] == 0;
}
/* ---- files inside the disc's archives (.arc, "U8": the same tree as the FST, offsets in bytes) ----
   A folder named like an archive (files/Layout/stockItem/stockItem.arc/arc/timg/new.tpl) doesn't
   replace it: its files go into it. The archive is made again in memory, at the start. */
typedef struct ov_part { const char *path, *host; const uint8_t *data; uint32_t size; int mod; struct ov_part *next; } ov_part;
#define ARC_MAGIC 0x55AA382Du
#define ARC_ALIGN 32u
uint32_t arc_entries(const uint8_t *d, size_t size) {
    if (size < 0x20 + 12 || be32(d) != ARC_MAGIC) return 0;
    uint64_t root = be32(d + 4); if (root + 12 > size || !d[root]) return 0;
    uint64_t n = be32(d + root + 8), names = root + n * 12; if (!n || names >= size) return 0;
    uint32_t end[64]; int depth = 0; end[0] = (uint32_t)n;
    for (uint64_t i = 0; i < n; i++) {
        const uint8_t *e = d + root + i * 12; uint64_t name = names + (be32(e) & 0xFFFFFF), a = be32(e + 4), b = be32(e + 8);
        if (name >= size || !memchr(d + name, 0, size - name)) return 0;
        while (i && i >= end[depth]) depth--;
        if (e[0]) { if (b <= i || b > end[depth] || depth >= 63) return 0; if (i) end[++depth] = (uint32_t)b; }
        else if (a + b > size) return 0;
    }
    return (uint32_t)n;
}
static char *copy_text(const char *s, size_t n) { char *c = malloc(n + 1); if (!c) rt_fatal("out of memory (mods)"); memcpy(c, s, n); c[n] = 0; return c; }
static int is_arc_name(const char *s, size_t n) { return n > 4 && same_name(".arc", s + n - 4, 4); }
static void add_part(fst_node *arc, const char *inner, const char *host, const uint8_t *data, uint32_t size, int mod) {
    ov_part *p = calloc(1, sizeof *p); if (!p) rt_fatal("out of memory (mods)");
    *p = (ov_part){ copy_text(inner, strlen(inner)), copy_text(host, strlen(host)), data, size, mod, NULL };
    if (arc->last_part) arc->last_part->next = p; else arc->parts = p;
    arc->last_part = p;
}
static void overlay_file(const char *path, const char *host, const uint8_t *data, uint32_t size, int mod) {
    fst_node *dir = ov_root, *n = NULL;
    if (same_name("rels/", path, 5)) {          /* (the game's code is in the exe: other code's data would not fit it) */
        static int said RT_LOCAL; if (!said++) rt_log("mods", "%s: left out - the game's code can't be replaced as a file", host);
        return;
    }
    if (strlen(host) >= sizeof files->path) { rt_log("mods", "%s: left out - the path is too long", host); return; }
    for (const char *p = path; ; ) {
        size_t len = strcspn(p, "/"); int is_dir = p[len] == '/';
        for (n = dir->kids; n && !same_name(n->name, p, len); n = n->next) {}
        if (is_dir && is_arc_name(p, len) && (!n || !n->dir)) {
            if (!n) { n = node_new(dir, copy_text(p, len), 0); n->mod = mod; ov_added++; }      /* (an archive the disc doesn't have) */
            add_part(n, p + len + 1, host, data, size, mod);
            return;
        }
        if (n && n->dir != is_dir) { rt_log("mods", "%s: left out - the disc has a %s of that name", host, n->dir ? "folder" : "file"); return; }
        if (!n) {
            n = node_new(dir, copy_text(p, len), is_dir);
            if (!is_dir) ov_added++;
        } else if (!is_dir) {
            if (n->mod >= 0 && (n->size || n->words)) { if (n->mod != mod) ov_overlaps[mod * mods_running() + n->mod]++; return; }   /* (a more important mod's) */
            ov_replaced++;
        }
        if (!is_dir) break;
        dir = n; p += len + 1;
    }
    n->mod = mod; n->words = (uint32_t)(ov_end >> 2); n->size = size;
    add(ov_end, size, host); files[nfiles - 1].mem = (uint8_t *)data; files[nfiles - 1].made = data != NULL;
    ov_end = (ov_end + size + 2 * MOD_FILE_ALIGN - 1) & ~(uint64_t)(MOD_FILE_ALIGN - 1);
}
static void put32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static void tree_count(fst_node *n, uint32_t *entries, uint32_t *chars) {
    n->index = (*entries)++; *chars += (uint32_t)strlen(n->name) + 1;
    for (fst_node *k = n->kids; k; k = k->next) tree_count(k, entries, chars);
    n->end = *entries;
}
static void tree_write(const fst_node *n, uint32_t parent, uint8_t *fst, char *names, uint32_t *at) {
    uint8_t *e = fst + n->index * 12; size_t l = strlen(n->name) + 1;
    put32(e, *at | (n->dir ? 0x01000000u : 0)); memcpy(names + *at, n->name, l); *at += (uint32_t)l;
    put32(e + 4, n->dir ? parent : n->words); put32(e + 8, n->dir ? n->end : n->size);
    for (const fst_node *k = n->kids; k; k = k->next) tree_write(k, n->index, fst, names, at);
}
/* an archive with the mods' files in it. The mods' order counts as for whole files: `n` can be another mod's archive */
static void arc_put(fst_node *root, const ov_part *part, const fst_node *arc) {
    fst_node *dir = root, *n = NULL;
    if (root->kids && !root->kids->next && root->kids->dir && !strcmp(root->kids->name, ".")) dir = root->kids;
    const char *p = part->path; if (p[0] == '.' && p[1] == '/') p += 2;
    for (;;) {
        size_t len = strcspn(p, "/"); int is_dir = p[len] == '/';
        for (n = dir->kids; n && !same_name(n->name, p, len); n = n->next) {}
        if (n && n->dir != is_dir) { rt_log("mods", "%s: left out - %s has a %s of that name", part->host, arc->name, n->dir ? "folder" : "file"); return; }
        if (!n) n = node_new(dir, copy_text(p, len), is_dir);
        else if (!is_dir) {
            int from = n->mod >= 0 ? n->mod : arc->mod;
            if (from >= 0 && from <= part->mod) { if (from != part->mod) { ov_overlaps[part->mod * mods_running() + from]++; return; } if (n->mod >= 0) return; }
        }
        if (!is_dir) break;
        dir = n; p += len + 1;
    }
    n->mod = part->mod; n->data = part->data; n->host = part->host; n->size = part->size;
}
static void arc_place(fst_node *n, const uint8_t *old, uint64_t *at) {
    if (!n->dir) { if (n->mod < 0) n->data = old + n->words; *at = (*at + ARC_ALIGN - 1) & ~(uint64_t)(ARC_ALIGN - 1); n->words = (uint32_t)*at; *at += n->size; }
    for (fst_node *k = n->kids; k; k = k->next) arc_place(k, old, at);
}
static void arc_fill(const fst_node *n, uint8_t *out) {
    if (!n->dir) {
        uint8_t *m = n->data ? NULL : read_whole(n->host, n->size, 0);
        if (n->data || m) memcpy(out + n->words, n->data ? n->data : m, n->size);
        else rt_log("mods", "%s can't be read", n->host);
        free(m);
    }
    for (const fst_node *k = n->kids; k; k = k->next) arc_fill(k, out);
}
static void tree_free(fst_node *n) { for (fst_node *k = n->kids, *next; k; k = next) { next = k->next; tree_free(k); } free(n); }   /* (not the names: some are the archive's) */
static void arc_build(fst_node *n) {
    disc_file *f = NULL; uint8_t *old = NULL; const uint8_t *base = NULL;
    if (n->words || n->size) {
        for (int i = 0; i < nfiles && !f; i++) if (files[i].off == (uint64_t)n->words << 2 && files[i].size == n->size) f = &files[i];
        base = f ? f->mem : NULL; if (f && !base) base = old = read_whole(f->path, f->size, 0);
        if (!base || !arc_entries(base, n->size)) { rt_log("mods", "%s: the mods' files for it are left out - it can't be read as an archive", n->name); free(old); return; }
    }
    fst_node *root = node_new(NULL, "", 1); int count = 0;
    if (base) { const uint8_t *t = base + be32(base + 4); uint32_t e = be32(t + 8); tree_read(t, (const char *)t + e * 12, 1, e, root); }
    for (const ov_part *p = n->parts; p; p = p->next, count++) arc_put(root, p, n);
    uint32_t entries = 0, chars = 0, at = 0; tree_count(root, &entries, &chars);
    uint32_t head = entries * 12 + chars; uint64_t start = (0x20 + (uint64_t)head + ARC_ALIGN - 1) & ~(uint64_t)(ARC_ALIGN - 1), end = start;
    arc_place(root, base, &end);
    uint8_t *out = end < 0x7FFFFFFF ? calloc(1, (size_t)end) : NULL; if (!out) rt_fatal("out of memory (mods)");
    put32(out, ARC_MAGIC); put32(out + 4, 0x20); put32(out + 8, head); put32(out + 12, (uint32_t)start);
    tree_write(root, 0, out + 0x20, (char *)out + 0x20 + entries * 12, &at);
    arc_fill(root, out);
    rt_log("mods", "%s: %d file(s) of mods go into it (%u -> %u bytes)", n->name, count, n->size, (uint32_t)end);
    if (base && n->mod < 0) ov_replaced++;
    n->mod = n->parts->mod; n->words = (uint32_t)(ov_end >> 2); n->size = (uint32_t)end;
    add(ov_end, n->size, n->name); files[nfiles - 1].mem = out; files[nfiles - 1].made = 1;
    ov_end = (ov_end + end + 2 * MOD_FILE_ALIGN - 1) & ~(uint64_t)(MOD_FILE_ALIGN - 1);
    tree_free(root); free(old);
}
static void arcs_build(fst_node *n) { if (n->parts) arc_build(n); for (fst_node *k = n->kids; k; k = k->next) arcs_build(k); }
/* the FST with the mods' files (their files in the table), or fst itself when they have none */
static uint8_t *overlay(uint8_t *fst, uint32_t *len) {
    int mods = mods_running(); if (!mods) return fst;
    uint32_t count = be32(fst + 8);
    ov_root = node_new(NULL, "", 1);
    tree_read(fst, (const char *)fst + count * 12, 1, count, ov_root);
    for (int i = 0; i < nfiles; i++) if (files[i].off + files[i].size > ov_end) ov_end = files[i].off + files[i].size;
    ov_end = (ov_end + 2 * MOD_FILE_ALIGN - 1) & ~(uint64_t)(MOD_FILE_ALIGN - 1);
    ov_overlaps = calloc((size_t)mods * mods, sizeof *ov_overlaps); if (!ov_overlaps) rt_fatal("out of memory (mods)");
    mods_each_file(overlay_file);
    arcs_build(ov_root);
    for (int m = 0; m < mods; m++) for (int f = 0; f < mods; f++) if (ov_overlaps[m * mods + f]) mods_overlap(m, f, ov_overlaps[m * mods + f]);
    if (!ov_replaced && !ov_added) return fst;
    uint32_t entries = 0, chars = 0, at = 0;
    tree_count(ov_root, &entries, &chars);
    *len = (entries * 12 + chars + 3) & ~3u;
    uint8_t *out = calloc(1, *len); if (!out) rt_fatal("out of memory (mods)");
    tree_write(ov_root, 0, out, (char *)out + entries * 12, &at);
    rt_log("mods", "%d of the disc's files replaced, %d added", ov_replaced, ov_added);
    return out;
}
/* a file of the disc, as the game gets it (a mod's, an archive with mods' parts in it, or the disc's own) */
void *disc_copy(const char *path, uint32_t *size) {
    const fst_node *n = ov_root;
    for (const char *p = path; n; ) {
        size_t len = strcspn(p, "/"); const fst_node *k = n->kids;
        while (k && !same_name(k->name, p, len)) k = k->next;
        n = k; if (!p[len]) break;
        p += len + 1;
    }
    char host[1200]; const uint8_t *mem = NULL; uint32_t bytes = 0; host[0] = 0;
    if (n && !n->dir) for (int i = 0; i < nfiles; i++) if (files[i].off == (uint64_t)n->words << 2 && files[i].size == n->size) {
        mem = __atomic_load_n(&files[i].mem, __ATOMIC_ACQUIRE); bytes = files[i].size; snprintf(host, sizeof host, "%s", files[i].path); break; }
    if (mem) { uint8_t *c = malloc(bytes ? bytes : 1); if (!c) return NULL; memcpy(c, mem, bytes); if (size) *size = bytes; return c; }
    if (!host[0]) snprintf(host, sizeof host, "%s/files/%s", g_disc, path);
    FILE *f = fopen(host, "rb"); if (!f) return NULL;
    fseek(f, 0, SEEK_END); long len = ftell(f); fclose(f);
    if (len < 0) return NULL;
    uint8_t *c = read_whole(host, (uint32_t)len, 0);
    if (c && size) *size = (uint32_t)len;
    return c;
}
/* where a file of the disc is on the PC (rt_menu.c's font): a mod's, or the disc's own */
void disc_host_path(const char *path, char *out, size_t cap) {
    const fst_node *n = ov_root;
    for (const char *p = path; n; ) {
        size_t len = strcspn(p, "/"); const fst_node *k = n->kids;
        while (k && !same_name(k->name, p, len)) k = k->next;
        n = k; if (!p[len]) break;
        p += len + 1;
    }
    if (n && n->mod >= 0) for (int i = 0; i < nfiles; i++) if (files[i].off == (uint64_t)n->words << 2 && files[i].size == n->size && !files[i].made) { snprintf(out, cap, "%s", files[i].path); return; }
    snprintf(out, cap, "%s/files/%s", g_disc, path);
}

/* The FST as the game sees it (kept in memory: rt_dvd.c serves it) */
static uint8_t *g_fst RT_LOCAL; static uint32_t g_fst_len RT_LOCAL;
const uint8_t *disc_fst(uint32_t *len) { *len = g_fst_len; return g_fst; }

int disc_init(void) {
    char p[1200];
    snprintf(p, sizeof p, "%s/sys/boot.bin", g_disc);
    FILE *f = fopen(p, "rb"); if (!f) return 1;
    uint8_t boot[0x440]; if (fread(boot, 1, sizeof boot, f) != sizeof boot) { fclose(f); return 1; } fclose(f);
    snprintf(p, sizeof p, "%s/sys/fst.bin", g_disc);
    f = fopen(p, "rb"); if (!f) return 1;
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *fst = malloc(n); if (fread(fst, 1, n, f) != (size_t)n) { fclose(f); return 1; } fclose(f);
    uint32_t flen = (uint32_t)n;
    char sys[1100];
    snprintf(sys, sizeof sys, "%s/sys/boot.bin", g_disc); add(0, 0x440, sys);
    snprintf(sys, sizeof sys, "%s/sys/bi2.bin", g_disc); add(0x440, 0x2000, sys);
    snprintf(sys, sizeof sys, "%s/sys/apploader.img", g_disc); add(0x2440, 0x40000, sys);
    snprintf(sys, sizeof sys, "%s/sys/main.dol", g_disc); add((uint64_t)be32(boot + 0x420) << 2, 0x400000, sys);
    snprintf(sys, sizeof sys, "%s/sys/fst.bin", g_disc); add((uint64_t)be32(boot + 0x424) << 2, (uint32_t)n, sys);
    files[nfiles - 1].mem = fst;                  /* served from memory */
    uint32_t count = be32(fst + 8);
    char root[1100]; snprintf(root, sizeof root, "%s/files", g_disc);
    walk(fst, (const char *)fst + count * 12, 1, count, root);
    fst = overlay(fst, &flen);
    g_fst = fst; g_fst_len = flen;
    qsort(files, nfiles, sizeof *files, cmp_off);
    rt_log("disc", "%d files indexed", nfiles);
    disc_preload_start();
    return 0;
}

int disc_read(uint64_t off, uint32_t dst, uint32_t len) {
    uint64_t t0 = rt_now_ns();
    uint32_t done = 0;
    while (done < len) {
        uint64_t o = off + done;
        int lo = 0, hi = nfiles;
        while (lo < hi) { int m = (lo + hi) / 2; if (files[m].off <= o) lo = m + 1; else hi = m; }
        disc_file *f = lo ? &files[lo - 1] : NULL;
        uint32_t chunk;
        if (f && o < f->off + f->size) {
            uint64_t rel = o - f->off;
            chunk = (uint32_t)((f->off + f->size) - o); if (chunk > len - done) chunk = len - done;
            uint8_t *m = __atomic_load_n(&f->mem, __ATOMIC_ACQUIRE);
            uint32_t got = 0;
            static int nodr = -1; if (nodr < 0) nodr = getenv("RT_NODISCRAM") != NULL;
            if (!m && !nodr && !f->stream && f->size <= DISC_WHOLE_MAX) {
                __atomic_store_n(&disc_game_read_at, rt_now_ns(), __ATOMIC_RELAXED);
                uint8_t *w = read_whole(f->path, f->size, 0); if (w) m = publish(f, w);
            }
            if (m) { memcpy(G(dst + done), m + rel, chunk); got = chunk; }
            else {
                if (!f->fp) f->fp = fopen(f->path, "rb");
                if (f->fp) { fseek(f->fp, (long)rel, SEEK_SET); got = (uint32_t)rt_fread_guest(G(dst + done), chunk, f->fp); }
            }
            if (got < chunk) memset(G(dst + done + got), 0, chunk - got);
        } else {
            uint64_t next = lo < nfiles ? files[lo].off : o + (len - done);
            chunk = (uint32_t)(next - o); if (chunk > len - done) chunk = len - done; if (!chunk) chunk = len - done;
            memset(G(dst + done), 0, chunk);
        }
        done += chunk;
    }
    LOG("disc", "read %08llX +%X -> %08X", (unsigned long long)off, len, dst);
    g_disc_ns += rt_now_ns() - t0; perf_span_done(PS_FILE, t0, "disc read");
    return 0;
}
