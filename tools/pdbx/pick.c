/* The pick command: which modules to reconstruct next (docs/pdbx.md has the score). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pdbx.h"
#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/pathmap.h"

#define ROOT_PREFIX "c:\\sourcecode\\asura_root\\"

enum { CAT_ASURA, CAT_GAME, CAT_AXON, CAT_MIDDLEWARE, CAT_OTHER, CAT_COUNT };
static const char *const CAT_NAMES[CAT_COUNT] = {"asura", "game", "axon", "middleware", "other"};
static const char *const CAT_PREFIX[CAT_COUNT] = {"asura\\", "project\\sniperv2\\", "project\\axon\\", "middleware\\",
                                                  ""};

/* a project file some unit read */
typedef struct {
    char *lower;   /* the path as the PDB stores it */
    char *shown;   /* repository-relative path, with the case of the folders that some module's source shows */
    bool exists;   /* under src/ */
    bool pch;      /* read by the module that builds the precompiled header: every unit needs it */
    bool busy;     /* written by a lane already running (--busy) */
    u32 nunits;    /* units that read it (and are listed, see Pick.listed) */
} HFile;
typedef VEC(HFile) HFileVec;

typedef struct {
    u32 mod;
    const char *object, *source;
    int cat;
    u32 procs, code, inlines, globals;
    U32Vec files; /* indices into Pick.files: the project files it read, but its own source */
    u32 have, miss; /* of those that are not in the precompiled header */
    bool exists;
    char *unit; /* repository-relative path of the unit */
    double effort, score;
    bool builds_pch; /* compiled with -Yc */
    bool busy;       /* held by a lane already running (--busy) */
} Mod;
typedef VEC(Mod) ModVec;

typedef struct {
    HFileVec files;
    ModVec mods;
    StrMap file_ids; /* lower path -> index in files */
    StrMap dir_case; /* lower directory -> original case */
    char *repo;      /* the repository root, with a trailing separator */
} Pick;

static u32 num(const char *s) {
    u32 v = 0;
    if (*s && !str_parse_u32(s, &v)) v = 0;
    return v;
}

static bool is_source_ext(const char *path) {
    const char *e = path_ext(path);
    return str_ieq(e, ".c") || str_ieq(e, ".cpp");
}

static bool is_header_ext(const char *path) {
    const char *e = path_ext(path);
    return str_ieq(e, ".h") || str_ieq(e, ".hpp") || str_ieq(e, ".inl");
}

/* ---- paths ------------------------------------------------------------------------------------------------------ */

/* Remember the case of every folder above a module's source, so that a header's folders print as the original has them. */
static void learn_case(Pick *pk, const char *source) {
    size_t len = strlen(source);
    for (size_t i = 0; i < len; i++) {
        if (source[i] != '\\' || i == 0) continue;
        char *orig = xstrndup(source, i), *low = xstrdup(orig);
        str_lower(low);
        if (!smap_get(&pk->dir_case, low)) smap_set(&pk->dir_case, low, (u64)(uintptr_t)orig);
        else free(orig);
        free(low);
    }
}

/* lower with the longest known folder prefix in its original case */
static char *with_case(const Pick *pk, const char *lower) {
    char *dir = path_dirname(lower);
    char *work = xstrdup(dir);
    size_t cut = strlen(work);
    char *result = NULL;
    for (;;) {
        u64 *v = smap_get(&pk->dir_case, work);
        if (v) {
            result = xprintf("%s%s", (const char *)(uintptr_t)*v, lower + cut);
            break;
        }
        char *slash = strrchr(work, '\\');
        if (!slash) break;
        *slash = 0;
        cut = (size_t)(slash - work);
    }
    free(work);
    free(dir);
    return result ? result : xstrdup(lower);
}

/* the path relative to the repository */
static char *relative_to_repo(const Pick *pk, const char *local) {
    if (local && str_iprefix(local, pk->repo)) return xstrdup(local + strlen(pk->repo));
    return xstrdup(local ? local : "");
}

static u32 file_id(Pick *pk, const PathMap *map, const char *lower) {
    u64 *v = smap_get(&pk->file_ids, lower);
    if (v) return (u32)*v;
    HFile f;
    memset(&f, 0, sizeof f);
    f.lower = xstrdup(lower);
    char *local = pathmap_apply(map, lower);
    f.exists = local && fs_is_file(local);
    char *cased = with_case(pk, lower);
    char *cased_local = pathmap_apply(map, cased);
    f.shown = relative_to_repo(pk, cased_local ? cased_local : local);
    free(cased_local);
    free(cased);
    free(local);
    u32 id = (u32)pk->files.len;
    vec_push(&pk->files, f);
    smap_set(&pk->file_ids, lower, id);
    return id;
}

/* ---- loading ---------------------------------------------------------------------------------------------------- */

static int category_of(const char *source) {
    char *low = xstrdup(source);
    str_lower(low);
    const char *rel = low + strlen(ROOT_PREFIX);
    int cat = CAT_OTHER;
    for (int c = 0; c < CAT_OTHER; c++)
        if (str_prefix(rel, CAT_PREFIX[c])) {
            cat = c;
            break;
        }
    free(low);
    return cat;
}

static void load(Pick *pk, Tables *ts, const PathMap *map) {
    const Tsv *m = tables_get(ts, T_MODULES), *f = tables_get(ts, T_FUNCTIONS), *g = tables_get(ts, T_GLOBALS);
    const Tsv *c = tables_get(ts, T_CONTRIBS), *fl = tables_get(ts, T_FILES);
    int m_mod = tcol(m, "mod"), m_obj = tcol(m, "object"), m_lib = tcol(m, "library"), m_src = tcol(m, "source"),
        m_cmd = tcol(m, "cmd");
    u32 max_mod = 0;
    for (size_t r = 0; r < m->nrows; r++) {
        u32 mod = num(tsv_cell(m, r, (size_t)m_mod));
        if (mod > max_mod) max_mod = mod;
        const char *src = tsv_cell(m, r, (size_t)m_src);
        if (*src) learn_case(pk, src);
    }
    i32 *slot = xcalloc((size_t)max_mod + 1, sizeof *slot); /* module number -> index in pk->mods, or -1 */
    for (u32 i = 0; i <= max_mod; i++) slot[i] = -1;
    for (size_t r = 0; r < m->nrows; r++) {
        const char *src = tsv_cell(m, r, (size_t)m_src);
        if (*tsv_cell(m, r, (size_t)m_lib) || !*tsv_cell(m, r, (size_t)m_cmd) || !str_iprefix(src, ROOT_PREFIX) ||
            !is_source_ext(src))
            continue;
        Mod x;
        memset(&x, 0, sizeof x);
        x.mod = num(tsv_cell(m, r, (size_t)m_mod));
        x.object = tsv_cell(m, r, (size_t)m_obj);
        x.builds_pch = strstr(tsv_cell(m, r, (size_t)m_cmd), " -Yc") != NULL;
        x.source = src;
        x.cat = category_of(src);
        char *local = pathmap_apply(map, src);
        x.exists = local && fs_is_file(local);
        x.unit = relative_to_repo(pk, local);
        free(local);
        slot[x.mod] = (i32)pk->mods.len;
        vec_push(&pk->mods, x);
    }

    /* procedures and the inline functions of headers */
    int f_mod = tcol(f, "mod"), f_kind = tcol(f, "kind"), f_file = tcol(f, "file");
    for (size_t r = 0; r < f->nrows; r++) {
        if (strcmp(tsv_cell(f, r, (size_t)f_kind), "thunk") == 0) continue;
        u32 mod = num(tsv_cell(f, r, (size_t)f_mod));
        if (mod > max_mod || slot[mod] < 0) continue;
        Mod *x = &pk->mods.data[slot[mod]];
        x->procs++;
        if (is_header_ext(tsv_cell(f, r, (size_t)f_file))) x->inlines++;
    }
    /* code bytes: the contributions in code sections */
    int c_mod = tcol(c, "mod"), c_size = tcol(c, "size"), c_chr = tcol(c, "characteristics_hex");
    for (size_t r = 0; r < c->nrows; r++) {
        u32 mod = num(tsv_cell(c, r, (size_t)c_mod)), chr = num(tsv_cell(c, r, (size_t)c_chr));
        if (mod > max_mod || slot[mod] < 0 || !(chr & 0x20)) continue;
        pk->mods.data[slot[mod]].code += num(tsv_cell(c, r, (size_t)c_size));
    }
    /* globals: not function-local, with a name, defined in the module or only in the global stream with the module's
     * contribution */
    int g_mod = tcol(g, "mod"), g_cmod = tcol(g, "contrib_mod"), g_func = tcol(g, "func_va"), g_name = tcol(g, "name");
    for (size_t r = 0; r < g->nrows; r++) {
        if (*tsv_cell(g, r, (size_t)g_func) || !*tsv_cell(g, r, (size_t)g_name)) continue;
        const char *gm = tsv_cell(g, r, (size_t)g_mod);
        u32 mod = strcmp(gm, "-1") == 0 ? num(tsv_cell(g, r, (size_t)g_cmod)) : num(gm);
        if (strcmp(gm, "-1") == 0 && !*tsv_cell(g, r, (size_t)g_cmod)) continue;
        if (mod > max_mod || slot[mod] < 0) continue;
        pk->mods.data[slot[mod]].globals++;
    }
    /* the project files each unit read, and the precompiled header's closure */
    int l_mod = tcol(fl, "mod"), l_file = tcol(fl, "file");
    for (size_t r = 0; r < fl->nrows; r++) {
        u32 mod = num(tsv_cell(fl, r, (size_t)l_mod));
        if (mod > max_mod || slot[mod] < 0) continue;
        Mod *x = &pk->mods.data[slot[mod]];
        const char *file = tsv_cell(fl, r, (size_t)l_file);
        if (!str_iprefix(file, ROOT_PREFIX) || str_ieq(file, x->source) || is_source_ext(file) || str_isuffix(file, ".pch")) continue;
        vec_push(&x->files, file_id(pk, map, file));
    }
    for (size_t i = 0; i < pk->mods.len; i++)
        if (pk->mods.data[i].builds_pch)
            for (size_t k = 0; k < pk->mods.data[i].files.len; k++) pk->files.data[pk->mods.data[i].files.data[k]].pch = true;
    free(slot);
}

/* ---- running lanes ---------------------------------------------------------------------------------------------- */

/* Mark what running lanes hold. A busy file is a saved `pick --lanes` output (or any text in that form): every
 * whitespace-separated word ending in ".obj" names a module, and every line "writes <path>" a header; both are
 * compared case-insensitively, a header with its repository-relative path, src-relative path, or PDB path. */
void pick_parse_busy_text(const char *text, size_t len, const char *repo, StrMap *objs, StrMap *hdrs) {
    char *repo_low = repo ? xstrdup(repo) : NULL;
    if (repo_low) {
        for (char *q = repo_low; *q; q++)
            if (*q == '/') *q = '\\';
        str_lower(repo_low);
    }
    StrList lines = str_split_lines(text, len);
    for (size_t i = 0; i < lines.len; i++) {
        char *line = str_trim(lines.data[i]);
        str_lower(line);
        if (str_prefix(line, "deferred") || str_prefix(line, "held")) continue; /* not given to any lane */
        if (str_prefix(line, "writes") && (line[6] == ' ' || line[6] == '\t')) {
            char *p = str_trim(line + 6);
            if (*p && !str_prefix(p, "...")) {
                for (char *q = p; *q; q++)
                    if (*q == '/') *q = '\\';
                while (str_prefix(p, ".\\")) p += 2;
                if (repo_low && *repo_low && str_prefix(p, repo_low)) p += strlen(repo_low);
                if (*p) smap_set(hdrs, p, 1);
            }
            continue;
        }
        for (char *w = strtok(line, " \t,;"); w; w = strtok(NULL, " \t,;"))
            if (str_suffix(w, ".obj")) smap_set(objs, w, 1);
    }
    strlist_free(&lines);
    free(repo_low);
}

static void load_busy(Pick *pk, const StrList *busy) {
    StrMap objs = {0}, hdrs = {0};
    for (size_t b = 0; b < busy->len; b++) {
        char *text = NULL;
        size_t size = 0;
        if (!fs_read_text(busy->data[b], &text, &size, NULL)) fatal("%s", err_msg());
        pick_parse_busy_text(text, size, pk->repo, &objs, &hdrs);
        free(text);
    }
    for (size_t i = 0; i < pk->mods.len; i++) {
        char *low = xstrdup(pk->mods.data[i].object);
        str_lower(low);
        if (smap_get(&objs, low)) pk->mods.data[i].busy = true;
        free(low);
    }
    for (size_t i = 0; i < pk->files.len; i++) {
        HFile *h = &pk->files.data[i];
        char *low = xstrdup(h->shown);
        str_lower(low);
        const char *no_src = str_prefix(low, "src\\") ? low + 4 : NULL;
        if (smap_get(&hdrs, low) || smap_get(&hdrs, h->lower) || (no_src && smap_get(&hdrs, no_src))) h->busy = true;
        free(low);
    }
    smap_free(&objs);
    smap_free(&hdrs);
}

/* ---- ranking ---------------------------------------------------------------------------------------------------- */

static int cmp_mod_ptr(const void *a, const void *b) {
    const Mod *x = *(const Mod *const *)a, *y = *(const Mod *const *)b;
    if (x->score != y->score) return x->score > y->score ? -1 : 1;
    if (x->effort != y->effort) return x->effort < y->effort ? -1 : 1;
    return x->mod < y->mod ? -1 : x->mod > y->mod;
}

typedef struct {
    u32 top, max_procs;
    bool has_max_procs, include_existing, include_empty, missing_headers;
    int cat;
    u32 lanes;
    StrList busy; /* files listing the modules and headers of running lanes */
} Opts;

static int pick_usage(void) {
    fprintf(stderr, "usage: pdbx.exe pick [--top N] [--max-procs N] [--category asura|game|axon|middleware]\n"
                    "                     [--include-existing] [--include-empty] [--lanes K] [--busy FILE]...\n"
                    "       pdbx.exe pick --missing-headers [--top N] [--category ...] [--include-existing]\n");
    return 2;
}

static void score_mods(Pick *pk) {
    for (size_t i = 0; i < pk->mods.len; i++) {
        Mod *x = &pk->mods.data[i];
        x->have = x->miss = 0;
        for (size_t k = 0; k < x->files.len; k++) {
            const HFile *h = &pk->files.data[x->files.data[k]];
            if (h->pch) continue;
            if (h->exists) x->have++;
            else x->miss++;
        }
        double hfrac = x->have + x->miss ? (double)x->have / (double)(x->have + x->miss) : 1.0;
        x->effort = x->procs + x->code / 128.0 + x->globals / 2.0 + 4.0 * x->miss;
        x->score = 1000.0 * (1.0 + hfrac) / (2.0 + x->effort);
    }
}

static bool wanted(const Opts *o, const Mod *x) {
    if (x->busy) return false;
    if (x->exists && !o->include_existing) return false;
    if (!x->procs && !x->globals && !o->include_empty) return false; /* an empty source: nothing to match */
    if (o->cat >= 0 && x->cat != o->cat) return false;
    if (o->has_max_procs && x->procs > o->max_procs) return false;
    return true;
}

static void print_picks(const Pick *pk, Mod **picks, size_t n) {
    printf("%4s %5s  %-44s %5s %7s %5s %5s %9s %7s  %s\n", "rank", "mod", "object", "procs", "code", "inl", "glob",
           "hdr ok/no", "score", "unit");
    for (size_t i = 0; i < n; i++) {
        const Mod *x = picks[i];
        char hdr[24];
        snprintf(hdr, sizeof hdr, "%u/%u", x->have, x->miss);
        printf("%4zu %5u  %-44s %5u %7u %5u %5u %9s %7.1f  %s%s\n", i + 1, x->mod, x->object, x->procs, x->code,
               x->inlines, x->globals, hdr, x->score, x->unit, x->exists ? "  (exists)" : "");
    }
    (void)pk;
}

/* ---- lanes ------------------------------------------------------------------------------------------------------ */

typedef struct {
    VEC(Mod *) mods;
    U32Vec owned; /* the missing headers this lane writes: indices into Pick.files */
    double load;
} Lane;

static void print_lanes(const Pick *pk, Mod **picks, size_t n, u32 nlanes) {
    Lane *lane = xcalloc(nlanes, sizeof *lane);
    i32 *owner = xcalloc(pk->files.len + 1, sizeof *owner); /* per file: lane + 1, 0 when nobody owns it */
    VEC(Mod *) deferred = {0};
    VEC(Mod *) held = {0};
    for (size_t i = 0; i < n; i++) {
        Mod *x = picks[i];
        i32 want = -1;
        bool conflict = false, needs_busy = false;
        for (size_t k = 0; k < x->files.len; k++) {
            const HFile *h = &pk->files.data[x->files.data[k]];
            i32 o = owner[x->files.data[k]];
            if (h->pch || h->exists) continue;
            if (h->busy) needs_busy = true;
            if (!o) continue;
            if (want >= 0 && want != o - 1) conflict = true;
            want = o - 1;
        }
        if (needs_busy) {
            vec_push(&held, x);
            continue;
        }
        if (conflict) {
            vec_push(&deferred, x);
            continue;
        }
        if (want < 0) {
            want = 0;
            for (u32 l = 1; l < nlanes; l++)
                if (lane[l].load < lane[want].load) want = (i32)l;
        }
        Lane *ln = &lane[want];
        vec_push(&ln->mods, x);
        ln->load += x->effort;
        for (size_t k = 0; k < x->files.len; k++) {
            u32 id = x->files.data[k];
            const HFile *h = &pk->files.data[id];
            if (h->pch || h->exists || h->busy || owner[id]) continue;
            owner[id] = want + 1;
            vec_push(&ln->owned, id);
        }
    }
    for (u32 l = 0; l < nlanes; l++) {
        const Lane *ln = &lane[l];
        printf("lane %u: %zu modules, effort %.0f, %zu missing headers to write\n", l + 1, ln->mods.len, ln->load,
               ln->owned.len);
        for (size_t i = 0; i < ln->mods.len; i++) {
            const Mod *x = ln->mods.data[i];
            printf("  %5u  %-44s %5u procs %7u bytes  score %6.1f\n", x->mod, x->object, x->procs, x->code, x->score);
        }
        for (size_t i = 0; i < ln->owned.len; i++) printf("    writes  %s\n", pk->files.data[ln->owned.data[i]].shown);
    }
    if (deferred.len) {
        printf("deferred (their missing headers belong to more than one lane): %zu modules:", deferred.len);
        for (size_t i = 0; i < deferred.len; i++) printf("%s %s", i ? "," : "", deferred.data[i]->object);
        printf("\n");
    }
    if (held.len) {
        printf("held (they need a header a running lane writes): %zu modules:", held.len);
        for (size_t i = 0; i < held.len; i++) printf("%s %s", i ? "," : "", held.data[i]->object);
        printf("\n");
    }
    vec_free(&held);
    for (u32 l = 0; l < nlanes; l++) {
        vec_free(&lane[l].mods);
        vec_free(&lane[l].owned);
    }
    vec_free(&deferred);
    free(lane);
    free(owner);
}

/* ---- missing headers -------------------------------------------------------------------------------------------- */

static int cmp_hfile(const void *a, const void *b) {
    const HFile *x = *(const HFile *const *)a, *y = *(const HFile *const *)b;
    if (x->nunits != y->nunits) return x->nunits > y->nunits ? -1 : 1;
    return strcmp(x->lower, y->lower);
}

static void print_missing(Pick *pk, const Opts *o) {
    for (size_t i = 0; i < pk->files.len; i++) pk->files.data[i].nunits = 0;
    size_t nunits = 0;
    for (size_t i = 0; i < pk->mods.len; i++) {
        const Mod *x = &pk->mods.data[i];
        if (!wanted(o, x)) continue;
        nunits++;
        for (size_t k = 0; k < x->files.len; k++) pk->files.data[x->files.data[k]].nunits++;
    }
    VEC(HFile *) list = {0};
    size_t total_missing = 0;
    for (size_t i = 0; i < pk->files.len; i++)
        if (!pk->files.data[i].exists) {
            total_missing++;
            if (pk->files.data[i].nunits) vec_push(&list, &pk->files.data[i]);
        }
    qsort(list.data, list.len, sizeof *list.data, cmp_hfile);
    printf("%zu units considered; %zu project files read by them do not exist under src/ (of %zu project files read "
           "by any unit)\n",
           nunits, list.len, pk->files.len);
    (void)total_missing;
    printf("%6s  %-3s  %s\n", "units", "pch", "header");
    for (size_t i = 0; i < list.len && i < o->top; i++)
        printf("%6u  %-3s  %s\n", list.data[i]->nunits, list.data[i]->pch ? "pch" : "", list.data[i]->shown);
    if (list.len > o->top) printf("... %zu more\n", list.len - o->top);
    vec_free(&list);
}

/* ---- command ---------------------------------------------------------------------------------------------------- */

int cmd_pick(Tables *ts, int argc, char **argv) {
    Opts o;
    memset(&o, 0, sizeof o);
    o.top = 30;
    o.cat = -1;
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--top") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &o.top)) return pick_usage();
        } else if (strcmp(argv[i], "--max-procs") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &o.max_procs)) return pick_usage();
            o.has_max_procs = true;
        } else if (strcmp(argv[i], "--category") == 0 && i + 1 < argc) {
            i++;
            for (int c = 0; c < CAT_OTHER; c++)
                if (str_ieq(argv[i], CAT_NAMES[c])) o.cat = c;
            if (o.cat < 0) return pick_usage();
        } else if (strcmp(argv[i], "--lanes") == 0 && i + 1 < argc) {
            if (!str_parse_u32(argv[++i], &o.lanes) || !o.lanes || o.lanes > 64) return pick_usage();
        } else if (strcmp(argv[i], "--busy") == 0 && i + 1 < argc) {
            vec_push(&o.busy, xstrdup(argv[++i]));
        } else if (strcmp(argv[i], "--include-existing") == 0) {
            o.include_existing = true;
        } else if (strcmp(argv[i], "--include-empty") == 0) {
            o.include_empty = true;
        } else if (strcmp(argv[i], "--missing-headers") == 0) {
            o.missing_headers = true;
        } else {
            return pick_usage();
        }
    }
    if (o.missing_headers && o.lanes) return pick_usage();

    PathMap map = {0};
    if (!pathmap_load_default(&map)) fatal("%s", err_msg());
    Pick pk;
    memset(&pk, 0, sizeof pk);
    const char *root = sev2_root();
    if (!root) fatal("%s", err_msg());
    pk.repo = xprintf("%s\\", root);
    load(&pk, ts, &map);
    load_busy(&pk, &o.busy);
    score_mods(&pk);

    if (o.missing_headers) {
        print_missing(&pk, &o);
    } else {
        Mod **picks = xcalloc(pk.mods.len + 1, sizeof *picks);
        size_t n = 0;
        for (size_t i = 0; i < pk.mods.len; i++)
            if (wanted(&o, &pk.mods.data[i])) picks[n++] = &pk.mods.data[i];
        qsort(picks, n, sizeof *picks, cmp_mod_ptr);
        size_t shown = n < o.top ? n : o.top;
        printf("%zu of %zu units are candidates", n, pk.mods.len);
        if (o.cat >= 0) printf(" (%s)", CAT_NAMES[o.cat]);
        printf("; the top %zu:\n", shown);
        if (o.lanes) print_lanes(&pk, picks, shown, o.lanes);
        else print_picks(&pk, picks, shown);
        free(picks);
    }

    for (size_t i = 0; i < pk.mods.len; i++) {
        vec_free(&pk.mods.data[i].files);
        free(pk.mods.data[i].unit);
    }
    for (size_t i = 0; i < pk.files.len; i++) {
        free(pk.files.data[i].lower);
        free(pk.files.data[i].shown);
    }
    for (size_t i = 0; i < pk.dir_case.cap; i++)
        if (pk.dir_case.slots[i].key) free((char *)(uintptr_t)pk.dir_case.slots[i].value);
    vec_free(&pk.mods);
    vec_free(&pk.files);
    smap_free(&pk.file_ids);
    smap_free(&pk.dir_case);
    free(pk.repo);
    pathmap_free(&map);
    strlist_free(&o.busy);
    return 0;
}
