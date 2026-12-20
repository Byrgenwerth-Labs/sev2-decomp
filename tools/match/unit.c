/* Units, their original command lines and the compile, the precompiled header first (match.h, docs/match.md).
 * unit_compile runs on several threads at once: what it shares (the scratch counter, the precompiled headers, the
 * output) is guarded or kept per unit. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "match.h"
#include "sev2/cmdline.h"
#include "sev2/fs.h"
#include "sev2/proc.h"
#include "sev2/win.h"

enum { COMPILE_TIMEOUT_MS = 30 * 60 * 1000, LOCK_TIMEOUT_MS = 20 * 60 * 1000 };

/* The compiler's own files, in <vc9>\bin: a deps record lists them, so that another compiler (the hotfix's front
 * end, say) compiles everything again. */
static const char *const COMPILER_FILES[] = {"cl.exe", "c1.dll", "c1xx.dll", "c2.dll"};

/* Path options whose value (or, when it is empty, the next argument) is a path the PathMap rewrites. Longest
 * first among those that share a first letter; case-sensitive, as cl reads them. */
static const char *const PATH_OPTS[] = {"FI", "AI", "FU", "Fe", "Fa", "FR", "Fr", "Fm", "Tp", "Tc", "I"};
static const char *const SPACED_OPTS[] = {"FI", "AI", "FU", "I"}; /* cl also takes "-I <dir>" */

static bool is_opt(const char *a) { return a[0] == '-' || a[0] == '/'; }

static char *rewrite_path(const PathMap *paths, const char *p) {
    char *r = pathmap_apply(paths, p);
    return r ? r : xstrdup(p);
}

bool cmdline_parse(const PathMap *paths, const char *cmd, const char *cwd, const char *source, CmdLine *out) {
    memset(out, 0, sizeof *out);
    out->i_fo = out->i_fd = out->i_fp = -1;
    cmdline_split(cmd, &out->args);
    for (size_t i = 0; i < out->args.len; i++) {
        char *a = out->args.data[i];
        if (!is_opt(a)) {
            char *r = rewrite_path(paths, a); /* a stray file argument */
            free(out->args.data[i]);
            out->args.data[i] = r;
            continue;
        }
        const char *o = a + 1;
        if (str_prefix(o, "Fo")) {
            out->i_fo = (int)i;
        } else if (str_prefix(o, "Fd")) {
            out->i_fd = (int)i;
            free(out->orig_fd);
            out->orig_fd = xstrdup(o + 2);
        } else if (str_prefix(o, "Fp")) {
            out->i_fp = (int)i;
            free(out->orig_fp);
            out->orig_fp = xstrdup(o + 2);
        } else if (str_prefix(o, "Yc") || str_prefix(o, "Yu")) {
            if (o[1] == 'c') {
                out->yc = true;
            } else {
                out->yu = true;
            }
            free(out->pch_header);
            out->pch_header = xstrdup(o + 2);
        } else if (strcmp(o, "TC") == 0) {
            out->is_c = true;
        } else {
            for (size_t k = 0; k < COUNTOF(PATH_OPTS); k++) {
                size_t n = strlen(PATH_OPTS[k]);
                if (strncmp(o, PATH_OPTS[k], n) != 0) continue;
                const char *value = o + n;
                if (!*value) {
                    for (size_t s = 0; s < COUNTOF(SPACED_OPTS); s++) {
                        if (strcmp(PATH_OPTS[k], SPACED_OPTS[s]) == 0 && i + 1 < out->args.len) {
                            char *r = rewrite_path(paths, out->args.data[i + 1]);
                            free(out->args.data[i + 1]);
                            out->args.data[i + 1] = r;
                            i++;
                            break;
                        }
                    }
                } else {
                    char *r = rewrite_path(paths, value);
                    char *na = xprintf("%c%s%s", a[0], PATH_OPTS[k], r);
                    free(r);
                    free(out->args.data[i]);
                    out->args.data[i] = na;
                }
                if (strcmp(PATH_OPTS[k], "Tc") == 0) out->is_c = true;
                break;
            }
        }
    }
    out->cwd = rewrite_path(paths, cwd);
    out->source = rewrite_path(paths, source);
    if (str_isuffix(source, ".c")) {
        bool tp = false;
        for (size_t i = 0; i < out->args.len; i++) {
            if (is_opt(out->args.data[i]) && strcmp(out->args.data[i] + 1, "TP") == 0) tp = true;
        }
        if (!tp) out->is_c = true;
    }
    return true;
}

static void set_opt(CmdLine *c, int *index, const char *opt, const char *value) {
    if (!value) return;
    char *a = xprintf("-%s%s", opt, value);
    if (*index >= 0) {
        char prefix = c->args.data[*index][0];
        a[0] = prefix;
        free(c->args.data[*index]);
        c->args.data[*index] = a;
    } else {
        *index = (int)c->args.len;
        vec_push(&c->args, a);
    }
}

void cmdline_set_outputs(CmdLine *c, const char *fo, const char *fd, const char *fp) {
    set_opt(c, &c->i_fo, "Fo", fo);
    set_opt(c, &c->i_fd, "Fd", fd);
    if (c->i_fp >= 0) set_opt(c, &c->i_fp, "Fp", fp);
}

void cmdline_final(const CmdLine *c, const char *const *extra, size_t nextra, StrList *out) {
    for (size_t i = 0; i < c->args.len; i++) vec_push(out, xstrdup(c->args.data[i]));
    for (size_t i = 0; i < nextra; i++) vec_push(out, xstrdup(extra[i]));
    vec_push(out, xstrdup(c->source));
}

char *cmdline_join(const char *program, const StrList *args) {
    StrBuf sb = {0};
    proc_quote(&sb, program);
    for (size_t i = 0; i < args->len; i++) proc_quote(&sb, args->data[i]);
    return sb_detach(&sb);
}

void cmdline_free(CmdLine *c) {
    strlist_free(&c->args);
    free(c->cwd);
    free(c->source);
    free(c->pch_header);
    free(c->orig_fp);
    free(c->orig_fd);
    memset(c, 0, sizeof *c);
}

/* ---- units ----------------------------------------------------------------------------------------------------- */

static char *strip_ext(const char *path) {
    const char *ext = path_ext(path);
    return xstrndup(path, strlen(path) - strlen(ext));
}

static bool module_source_is(Ctx *c, const PdbModule *m, const char *abs_lower) {
    /* the rewrites replace folders: another file name is another file (and the check is cheap, for --all) */
    if (!*m->source || !str_ieq(path_basename(m->source), path_basename(abs_lower))) return false;
    char *r = pathmap_apply(&c->paths, m->source);
    if (!r) return false;
    char *n = path_normalise(r);
    str_lower(n);
    bool yes = strcmp(n, abs_lower) == 0;
    free(r);
    free(n);
    return yes;
}

bool unit_exists_for_module(Ctx *c, const PdbModule *m) {
    if (!m || m->mod < 0 || !*m->source || !c->src_dir) return false;
    const u64 *cached = umap_get(&c->mod_has_unit, (u32)m->mod);
    if (cached) return *cached == 2;
    char *mapped = pathmap_apply(&c->paths, m->source);
    bool yes = false;
    if (mapped) {
        char *norm = path_normalise(mapped);
        free(mapped);
        char *src_prefix = xprintf("%s\\", c->src_dir);
        yes = str_iprefix(norm, src_prefix) && fs_is_file(norm);
        free(src_prefix);
        free(norm);
    }
    umap_set(&c->mod_has_unit, (u32)m->mod, yes ? 2 : 1);
    return yes;
}

bool unit_resolve(Ctx *c, const char *unit_arg, Unit *out) {
    memset(out, 0, sizeof *out);
    char *abs = fs_abspath(unit_arg);
    if (!fs_is_file(abs)) {
        err_set("%s: no such file", abs);
        free(abs);
        return false;
    }
    char *src_prefix = xprintf("%s\\", c->src_dir);
    if (!str_iprefix(abs, src_prefix)) {
        err_set("%s is not under %s", abs, src_prefix);
        free(src_prefix);
        free(abs);
        return false;
    }
    char *lower = xstrdup(abs);
    str_lower(lower);
    const PdbModule *found = NULL;
    StrBuf all = {0};
    size_t n = 0;
    for (size_t i = 0; i < c->tabs.nmodules; i++) {
        const PdbModule *m = &c->tabs.modules[i];
        if (!module_source_is(c, m, lower)) continue;
        if (!found) found = m;
        sb_printf(&all, "%s%s (mod %d)", n ? ", " : "", m->object, m->mod);
        n++;
    }
    free(lower);
    if (n != 1) {
        char *orig = pathmap_unapply(&c->paths, abs);
        if (!n) {
            err_set("no module of the PDB has the source %s (the unit's original path)", orig ? orig : abs);
        } else {
            err_set("%zu modules have the source %s: %s", n, orig ? orig : abs, sb_cstr(&all));
        }
        free(orig);
        sb_free(&all);
        free(src_prefix);
        free(abs);
        return false;
    }
    sb_free(&all);
    out->path = abs;
    out->rel = xstrdup(abs + strlen(src_prefix));
    out->mod = found;
    char *stem = strip_ext(out->rel);
    char *obj_rel = xprintf("obj\\%s.obj", stem);
    out->obj_path = path_join(c->build_dir, obj_rel);
    free(obj_rel);
    free(stem);
    free(src_prefix);
    return true;
}

static int cmp_strp(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

bool unit_list_all(Ctx *c, StrList *units, StrList *unmapped) {
    StrMap by_source = {0};
    for (size_t i = 0; i < c->tabs.nmodules; i++) {
        const PdbModule *m = &c->tabs.modules[i];
        if (!*m->source) continue;
        char *r = pathmap_apply(&c->paths, m->source);
        if (!r) continue;
        char *n = path_normalise(r);
        str_lower(n);
        u64 *v = smap_put(&by_source, n, NULL);
        (*v)++;
        free(n);
        free(r);
    }
    StrList files = {0};
    if (fs_is_dir(c->src_dir) && !fs_list_files(c->src_dir, &files)) {
        smap_free(&by_source);
        return false;
    }
    for (size_t i = 0; i < files.len; i++) {
        const char *f = files.data[i];
        const char *ext = path_ext(f);
        if (!str_ieq(ext, ".cpp") && !str_ieq(ext, ".c")) continue;
        char *abs = fs_abspath(f);
        char *lower = xstrdup(abs);
        str_lower(lower);
        if (smap_get(&by_source, lower)) {
            vec_push(units, abs);
        } else {
            vec_push(unmapped, abs);
        }
        free(lower);
    }
    strlist_free(&files);
    smap_free(&by_source);
    if (units->len) qsort(units->data, units->len, sizeof *units->data, cmp_strp);
    return true;
}

void unit_free(Unit *u) {
    free(u->path);
    free(u->rel);
    free(u->obj_path);
    strlist_free(&u->read_files);
    for (size_t i = 0; i < u->log.chunks.len; i++) free(u->log.chunks.data[i].text);
    vec_free(&u->log.chunks);
    memset(u, 0, sizeof *u);
}

/* ---- what a compile prints ------------------------------------------------------------------------------------- */

static void say(UnitLog *log, bool err, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    StrBuf sb = {0};
    sb_vprintf(&sb, fmt, ap);
    va_end(ap);
    if (log->live) {
        fputs(sb_cstr(&sb), err ? stderr : stdout);
        sb_free(&sb);
        return;
    }
    LogChunk chunk = {err, sb_detach(&sb)};
    vec_push(&log->chunks, chunk);
}

void unit_log_print(Unit *u) {
    for (size_t i = 0; i < u->log.chunks.len; i++) {
        LogChunk *chunk = &u->log.chunks.data[i];
        fputs(chunk->text, chunk->err ? stderr : stdout);
        free(chunk->text);
    }
    vec_free(&u->log.chunks);
}

/* ---- running cl ------------------------------------------------------------------------------------------------ */

static char *system_root(void) {
    wchar_t buf[512];
    DWORD n = GetEnvironmentVariableW(L"SystemRoot", buf, (DWORD)COUNTOF(buf));
    if (!n || n >= COUNTOF(buf)) return xstrdup("C:\\Windows");
    return wide_to_utf8(buf);
}

/* The compiler's whole environment (docs/match.md). */
static void compile_env(Ctx *c, StrList *env) {
    char *sysroot = system_root();
    char *tmp = path_join(c->build_dir, "tmp");
    vec_push(env, xprintf("PATH=%s\\bin;%s\\System32", c->vc9, sysroot));
    vec_push(env, xstrdup("INCLUDE="));
    vec_push(env, xstrdup("LIB="));
    vec_push(env, xstrdup("LIBPATH="));
    vec_push(env, xstrdup("CL="));
    vec_push(env, xstrdup("_CL_="));
    vec_push(env, xprintf("TMP=%s", tmp));
    vec_push(env, xprintf("TEMP=%s", tmp));
    vec_push(env, xprintf("SystemRoot=%s", sysroot));
    /* a PDB server of our own: VC8's mspdbsrv.exe answers to the same default endpoint */
    vec_push(env, xstrdup("_MSPDBSRV_ENDPOINT_=sev2-vc9sp1"));
    vec_push(env, NULL);
    free(tmp);
    free(sysroot);
}

typedef struct {
    bool ok;          /* exit code 0 */
    char *output;     /* the compiler's output without the -showIncludes notes */
    StrList includes; /* the files of the notes */
} ClRun;

static const char INCLUDE_NOTE[] = "Note: including file:";

static bool run_cl(Ctx *c, const char *cwd, const StrList *args, ClRun *out) {
    memset(out, 0, sizeof *out);
    char *program = xprintf("%s\\bin\\cl.exe", c->vc9);
    if (!fs_is_file(program)) {
        err_set("%s is missing (config/local.json \"vc9\")", program);
        free(program);
        return false;
    }
    char *tmp = path_join(c->build_dir, "tmp");
    if (!fs_mkdirs(tmp) || !fs_mkdirs(cwd)) {
        free(tmp);
        free(program);
        return false;
    }
    free(tmp);
    char *cmdline = cmdline_join(program, args);
    StrList env = {0};
    compile_env(c, &env);
    ProcSpec spec = {program, cmdline, cwd, (const char *const *)env.data, COMPILE_TIMEOUT_MS};
    ProcResult res = {0};
    bool started = proc_run(&spec, &res);
    env.len--; /* the NULL terminator */
    strlist_free(&env);
    free(cmdline);
    free(program);
    if (!started) return false;
    StrBuf kept = {0};
    StrList lines = str_split(res.output, '\n');
    for (size_t i = 0; i < lines.len; i++) {
        char *line = lines.data[i];
        size_t n = strlen(line);
        if (n && line[n - 1] == '\r') line[n - 1] = 0;
        if (str_prefix(line, INCLUDE_NOTE)) {
            char *p = str_trim(line + sizeof INCLUDE_NOTE - 1);
            char *abs = path_normalise(p);
            vec_push(&out->includes, abs);
        } else if (*line || i + 1 < lines.len) {
            sb_printf(&kept, "%s\n", line);
        }
    }
    strlist_free(&lines);
    out->output = sb_detach(&kept);
    if (res.timed_out) {
        proc_result_free(&res);
        return err_set("cl.exe did not finish in %u minutes", COMPILE_TIMEOUT_MS / 60000);
    }
    out->ok = res.exit_code == 0;
    proc_result_free(&res);
    return true;
}

static void clrun_free(ClRun *r) {
    free(r->output);
    strlist_free(&r->includes);
    memset(r, 0, sizeof *r);
}

/* ---- scratch folders and file helpers -------------------------------------------------------------------------- */

static bool remove_tree(const char *dir) {
    StrList files = {0};
    if (!fs_is_dir(dir)) return true;
    if (!fs_list_files(dir, &files)) return false;
    for (size_t i = 0; i < files.len; i++) fs_remove(files.data[i]);
    strlist_free(&files);
    /* folders, deepest first: remove until nothing more goes */
    for (int pass = 0; pass < 64; pass++) {
        wchar_t *w = win_long_path(dir);
        BOOL gone = RemoveDirectoryW(w);
        free(w);
        if (gone || !fs_exists(dir)) return true;
        /* a non-empty folder: remove its subfolders */
        char *pattern = path_join(dir, "*");
        wchar_t *wp = win_long_path(pattern);
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileW(wp, &fd);
        free(wp);
        free(pattern);
        if (h == INVALID_HANDLE_VALUE) break;
        do {
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && wcscmp(fd.cFileName, L".") != 0 &&
                wcscmp(fd.cFileName, L"..") != 0) {
                char *name = wide_to_utf8(fd.cFileName);
                char *sub = path_join(dir, name);
                remove_tree(sub);
                free(sub);
                free(name);
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    return true;
}

static bool copy_file(const char *from, const char *to) {
    wchar_t *wf = win_long_path(from), *wt = win_long_path(to);
    BOOL ok = CopyFileW(wf, wt, FALSE);
    DWORD e = GetLastError();
    free(wf);
    free(wt);
    if (!ok) return err_set("copying %s to %s: %s", from, to, win_error_text(e));
    return true;
}

static bool move_file(const char *from, const char *to) {
    char *dir = path_dirname(to);
    bool ok = fs_mkdirs(dir);
    free(dir);
    if (!ok) return false;
    wchar_t *wf = win_long_path(from), *wt = win_long_path(to);
    BOOL moved = MoveFileExW(wf, wt, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED);
    DWORD e = GetLastError();
    free(wf);
    free(wt);
    if (!moved) return err_set("moving %s to %s: %s", from, to, win_error_text(e));
    return true;
}

/* The scratch folder of the shown command lines (--cmd, the deps records): the real one's name varies. */
static const char SCRATCH_SHOWN[] = "tmp\\match-<pid>-<n>";

static char *scratch_dir(Ctx *c) {
    static volatile LONG counter;
    unsigned n = (unsigned)InterlockedIncrement(&counter) - 1;
    char *rel = xprintf("tmp\\match-%lu-%u", (unsigned long)GetCurrentProcessId(), n);
    char *dir = path_join(c->build_dir, rel);
    free(rel);
    return dir;
}

/* The threads of this process take the precompiled headers' locks one at a time, in a queue: between threads the
 * file lock would only be polled. It also guards the PchSeen list below. */
static SRWLOCK g_pch_mutex = SRWLOCK_INIT;

/* An exclusive lock: a file opened with no sharing. The system releases it when the process ends. */
static HANDLE lock_acquire(const char *path, UnitLog *log) {
    AcquireSRWLockExclusive(&g_pch_mutex);
    char *dir = path_dirname(path);
    fs_mkdirs(dir);
    free(dir);
    wchar_t *w = win_long_path(path);
    bool told = false;
    for (DWORD waited = 0;; waited += 250) {
        HANDLE h = CreateFileW(w, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (h != INVALID_HANDLE_VALUE) {
            free(w);
            return h;
        }
        DWORD e = GetLastError();
        if ((e != ERROR_SHARING_VIOLATION && e != ERROR_ACCESS_DENIED) || waited >= LOCK_TIMEOUT_MS) {
            err_set("%s: %s", path, waited >= LOCK_TIMEOUT_MS ? "still locked after 20 minutes" : win_error_text(e));
            free(w);
            ReleaseSRWLockExclusive(&g_pch_mutex);
            return INVALID_HANDLE_VALUE;
        }
        if (!told) {
            say(log, true, "match: waiting for %s (another match.exe builds the precompiled header)\n", path);
            told = true;
        }
        Sleep(250);
    }
}

static void lock_release(HANDLE h) {
    if (h == INVALID_HANDLE_VALUE) return;
    CloseHandle(h);
    ReleaseSRWLockExclusive(&g_pch_mutex);
}

/* ---- the precompiled header ------------------------------------------------------------------------------------ */

typedef struct {
    const PdbModule *mod; /* the module whose line has -Yc */
    CmdLine line;
    char *dir;            /* build\pch\<object stem> */
    char *pch, *pdb, *idb, *obj, *deps, *lock;
    char *fd_base;        /* basename of the -Fd of the PCH's line: the unit's -Fd must have it too (C2858) */
    char *cmdline;        /* the final command line, recorded in deps */
    StrList args;
} Pch;

static void pch_free(Pch *p) {
    cmdline_free(&p->line);
    free(p->dir);
    free(p->pch);
    free(p->pdb);
    free(p->idb);
    free(p->obj);
    free(p->deps);
    free(p->lock);
    free(p->fd_base);
    free(p->cmdline);
    strlist_free(&p->args);
    memset(p, 0, sizeof *p);
}

static const char *const SHOW_INCLUDES[] = {"-showIncludes"};

static bool pch_setup(Ctx *c, const PdbModule *m, Pch *p) {
    memset(p, 0, sizeof *p);
    p->mod = m;
    cmdline_parse(&c->paths, m->cmd, m->cwd, m->source, &p->line);
    char *stem = strip_ext(m->object);
    char *rel = xprintf("pch\\%s", stem);
    p->dir = path_join(c->build_dir, rel);
    free(rel);
    rel = xprintf("pch\\%s.lock", stem);
    p->lock = path_join(c->build_dir, rel);
    free(rel);
    free(stem);
    const char *fp_base = p->line.orig_fp && *p->line.orig_fp ? path_basename(p->line.orig_fp) : "pch.pch";
    p->fd_base = xstrdup(p->line.orig_fd && *p->line.orig_fd && !str_suffix(p->line.orig_fd, "\\")
                             ? path_basename(p->line.orig_fd)
                             : "vc90.pdb");
    p->pch = path_join(p->dir, fp_base);
    p->pdb = path_join(p->dir, p->fd_base);
    char *idb_name = xstrdup(p->fd_base);
    size_t n = strlen(idb_name);
    if (n > 4 && str_isuffix(idb_name, ".pdb")) memcpy(idb_name + n - 4, ".idb", 4);
    p->idb = path_join(p->dir, idb_name);
    free(idb_name);
    p->obj = path_join(p->dir, m->object);
    p->deps = path_join(p->dir, "pch.deps");
    cmdline_set_outputs(&p->line, p->obj, p->pdb, p->pch);
    cmdline_final(&p->line, SHOW_INCLUDES, COUNTOF(SHOW_INCLUDES), &p->args);
    char *program = xprintf("%s\\bin\\cl.exe", c->vc9);
    p->cmdline = cmdline_join(program, &p->args);
    free(program);
    return true;
}

/* The module whose line has -Yc<the unit's -Yu header> and the same -Fp. */
static bool pch_find(Ctx *c, const CmdLine *unit, Pch *p) {
    const PdbModule *found = NULL;
    for (size_t i = 0; i < c->tabs.nmodules; i++) {
        const PdbModule *m = &c->tabs.modules[i];
        if (!strstr(m->cmd, "Yc")) continue;
        CmdLine l;
        cmdline_parse(&c->paths, m->cmd, m->cwd, m->source, &l);
        bool same = l.yc && l.pch_header && str_ieq(l.pch_header, unit->pch_header) &&
                    str_ieq(l.orig_fp ? l.orig_fp : "", unit->orig_fp ? unit->orig_fp : "");
        cmdline_free(&l);
        if (same) {
            found = m;
            break;
        }
    }
    if (!found) {
        return err_set("no module creates the precompiled header %s (-Yc%s with -Fp%s)", unit->pch_header,
                       unit->pch_header, unit->orig_fp ? unit->orig_fp : "");
    }
    return pch_setup(c, found, p);
}

static void add_compiler_files(Ctx *c, Deps *d, u64 since) {
    for (size_t i = 0; i < COUNTOF(COMPILER_FILES); i++) {
        char *f = xprintf("%s\\bin\\%s", c->vc9, COMPILER_FILES[i]);
        if (fs_is_file(f)) deps_add(d, f, since);
        free(f);
    }
}

/* Reads pch.deps: true when the PCH's outputs exist and the record is current for its command line. */
static bool pch_current(const Pch *p, StrList *files) {
    if (!fs_is_file(p->pch) || !fs_is_file(p->pdb) || !fs_is_file(p->obj)) return false;
    Deps d;
    if (!deps_read(p->deps, &d)) return false;
    bool ok = deps_current(&d, p->cmdline, p->line.cwd);
    for (size_t i = 0; ok && i < d.files.len; i++) vec_push(files, xstrdup(d.files.data[i].path));
    deps_free(&d);
    return ok;
}

static bool pch_build(Ctx *c, Pch *p, StrList *files, UnitLog *log) {
    say(log, true, "match: building the precompiled header %s (%s)\n", path_basename(p->pch), p->mod->object);
    if (!fs_mkdirs(p->dir)) return false;
    fs_remove(p->pch);
    fs_remove(p->pdb);
    fs_remove(p->idb);
    fs_remove(p->obj);
    fs_remove(p->deps);
    u64 since = fs_now();
    ClRun run;
    if (!run_cl(c, p->line.cwd, &p->args, &run)) return false;
    if (!run.ok) {
        say(log, false, "%s", run.output);
        clrun_free(&run);
        return err_set("the precompiled header did not compile (%s)", p->mod->object);
    }
    Deps d;
    deps_init(&d, p->cmdline, p->line.cwd);
    deps_add(&d, p->line.source, since);
    for (size_t i = 0; i < run.includes.len; i++) deps_add(&d, run.includes.data[i], since);
    add_compiler_files(c, &d, since);
    for (size_t i = 0; i < d.files.len; i++) vec_push(files, xstrdup(d.files.data[i].path));
    bool ok = deps_write(&d, p->deps);
    deps_free(&d);
    clrun_free(&run);
    return ok;
}

/* The precompiled headers this process has found current or built, or failed to build (under g_pch_mutex). A run
 * checks each one once: later, a unit only compares the .pch's size and time with those seen then (they change when
 * another match.exe builds it again). */
typedef struct {
    char *pch;       /* its path */
    bool current;    /* found current or built: size, mtime and files are known */
    u64 size, mtime; /* of the .pch then */
    StrList files;   /* the files its build read (pch.deps) */
    char *error;     /* it did not build: why */
} PchSeen;

static VEC(PchSeen) g_pch_seen;

static PchSeen *pch_seen(const char *pch) {
    for (size_t i = 0; i < g_pch_seen.len; i++) {
        if (strcmp(g_pch_seen.data[i].pch, pch) == 0) return &g_pch_seen.data[i];
    }
    PchSeen *s = vec_push_zero(&g_pch_seen);
    s->pch = xstrdup(pch);
    return s;
}

static bool pch_unchanged(const PchSeen *s, const Pch *p) {
    u64 size = 0, mtime = 0;
    return s->current && fs_stat(p->pch, &size, &mtime) && size == s->size && mtime == s->mtime &&
           fs_is_file(p->pdb) && fs_is_file(p->obj);
}

/* Under the lock: the PCH current (built when needed; --rebuild builds it once per run); its files appended to
 * `files` (may be NULL); then, when copy_to_dir is given, the copies of its PDB and IDB, still under the lock. */
static bool pch_ensure(Ctx *c, Pch *p, StrList *files, const char *copy_to_dir, UnitLog *log) {
    HANDLE lock = lock_acquire(p->lock, log);
    if (lock == INVALID_HANDLE_VALUE) return false;
    PchSeen *s = pch_seen(p->pch);
    bool ok = true;
    if (s->error) {
        ok = err_set("%s", s->error);
    } else if (!pch_unchanged(s, p)) {
        bool rebuild = c->rebuild && !s->current;
        s->current = false;
        strlist_free(&s->files);
        if (!fs_is_file(p->line.source)) {
            ok = err_set("the precompiled header's source %s is missing", p->line.source);
        } else if (rebuild || !pch_current(p, &s->files)) {
            strlist_free(&s->files);
            ok = pch_build(c, p, &s->files, log);
            if (!ok) s->error = xstrdup(err_msg());
        }
        s->current = ok && fs_stat(p->pch, &s->size, &s->mtime);
    }
    if (ok && copy_to_dir) {
        char *pdb = path_join(copy_to_dir, path_basename(p->pdb));
        ok = copy_file(p->pdb, pdb);
        free(pdb);
        if (ok && fs_is_file(p->idb)) {
            char *idb = path_join(copy_to_dir, path_basename(p->idb));
            ok = copy_file(p->idb, idb);
            free(idb);
        }
    }
    for (size_t i = 0; ok && files && i < s->files.len; i++) vec_push(files, xstrdup(s->files.data[i]));
    lock_release(lock);
    return ok;
}

/* ---- the compile ----------------------------------------------------------------------------------------------- */

static void add_read_files(Unit *u, StrList *files) {
    for (size_t i = 0; i < files->len; i++) {
        char *f = path_normalise(files->data[i]);
        str_lower(f);
        vec_push(&u->read_files, f);
    }
}

/* Points the line's outputs into `scratch`: the object, the -Fd PDB (with the PCH's base name when the line uses one,
 * p) and the -Fp (the PCH's, else the line's own in scratch); the final arguments in args. Returns the object's
 * path. */
static char *set_outputs(CmdLine *line, const Pch *p, const Unit *u, const char *scratch, StrList *args) {
    char *fd = NULL, *fp = NULL;
    if (p) {
        fd = path_join(scratch, p->fd_base);
        fp = xstrdup(p->pch);
    } else {
        const char *base = line->orig_fd && *line->orig_fd && !str_suffix(line->orig_fd, "\\")
                               ? path_basename(line->orig_fd)
                               : "vc90.pdb";
        fd = path_join(scratch, base);
        if (line->i_fp >= 0) fp = path_join(scratch, line->orig_fp && *line->orig_fp ? path_basename(line->orig_fp)
                                                                                    : "unit.pch");
    }
    char *fo = path_join(scratch, path_basename(u->obj_path));
    cmdline_set_outputs(line, fo, fd, fp);
    cmdline_final(line, SHOW_INCLUDES, COUNTOF(SHOW_INCLUDES), args);
    free(fd);
    free(fp);
    return fo;
}

/* The unit's command line as --cmd shows it and its deps record keeps it: the scratch folder is SCRATCH_SHOWN. */
static char *shown_cmdline(Ctx *c, CmdLine *line, const Pch *p, const Unit *u) {
    char *scratch = path_join(c->build_dir, SCRATCH_SHOWN);
    StrList args = {0};
    char *fo = set_outputs(line, p, u, scratch, &args);
    char *program = xprintf("%s\\bin\\cl.exe", c->vc9);
    char *cmd = cmdline_join(program, &args);
    free(program);
    strlist_free(&args);
    free(fo);
    free(scratch);
    return cmd;
}

/* The object of an earlier compile, when its deps record is current (never with --rebuild, nor with --keep: that one
 * asks for the scratch folder). */
static bool reuse(Ctx *c, Unit *u, const char *deps_path, const char *cmd, const char *cwd) {
    if (c->rebuild || c->keep) return false;
    bool current = false;
    Deps d;
    if (!fs_is_file(u->obj_path)) {
        err_set("%s is missing", u->obj_path);
    } else if (deps_read(deps_path, &d)) {
        current = deps_current(&d, cmd, cwd);
        for (size_t i = 0; current && i < d.files.len; i++) vec_push(&u->read_files, xstrdup(d.files.data[i].path));
        deps_free(&d);
    }
    if (c->verbose && current) {
        say(&u->log, true, "match: reused %s\n", u->obj_path);
    } else if (c->verbose) {
        say(&u->log, true, "match: compiling %s: %s\n", u->rel, err_msg());
    }
    return current;
}

bool unit_prepare(Ctx *c, Unit *u) {
    CmdLine line;
    cmdline_parse(&c->paths, u->mod->cmd, u->mod->cwd, u->mod->source, &line);
    bool ok = true;
    if (line.yc || line.yu) {
        Pch p = {0};
        ok = (line.yc ? pch_setup(c, u->mod, &p) : pch_find(c, &line, &p)) &&
             pch_ensure(c, &p, NULL, NULL, &u->log);
        pch_free(&p);
    }
    cmdline_free(&line);
    return ok;
}

bool unit_compile(Ctx *c, Unit *u) {
    CmdLine line;
    cmdline_parse(&c->paths, u->mod->cmd, u->mod->cwd, u->mod->source, &line);
    StrList read = {0};
    bool ok = true;
    if (line.yc) {
        /* the unit is the precompiled header's own source: its object is the PCH build's */
        Pch p;
        ok = pch_setup(c, u->mod, &p) && pch_ensure(c, &p, &read, NULL, &u->log);
        if (ok) {
            char *dir = path_dirname(u->obj_path);
            ok = fs_mkdirs(dir) && copy_file(p.obj, u->obj_path);
            free(dir);
        }
        pch_free(&p);
        cmdline_free(&line);
        if (ok) add_read_files(u, &read);
        strlist_free(&read);
        return ok;
    }
    Pch p = {0};
    if (line.yu) ok = pch_find(c, &line, &p) && pch_ensure(c, &p, NULL, NULL, &u->log);
    const Pch *pch = line.yu ? &p : NULL;
    char *cmd = ok ? shown_cmdline(c, &line, pch, u) : NULL;
    char *stem = strip_ext(u->obj_path);
    char *deps_path = xprintf("%s.deps", stem);
    free(stem);
    if (ok && reuse(c, u, deps_path, cmd, line.cwd)) {
        free(deps_path);
        free(cmd);
        pch_free(&p);
        cmdline_free(&line);
        return true;
    }
    char *scratch = NULL, *fo = NULL;
    u64 since = 0;
    if (ok) {
        fs_remove(deps_path); /* a compile that fails leaves no record */
        scratch = scratch_dir(c);
        remove_tree(scratch);
        ok = fs_mkdirs(scratch);
    }
    if (ok && pch) ok = pch_ensure(c, &p, &read, scratch, &u->log); /* its files, and copies of its PDB */
    if (ok) {
        since = fs_now();
        StrList args = {0};
        fo = set_outputs(&line, pch, u, scratch, &args);
        ClRun run;
        ok = run_cl(c, line.cwd, &args, &run);
        strlist_free(&args);
        if (ok) {
            if (!run.ok) {
                say(&u->log, false, "%s", run.output);
                ok = err_set("compile failed: %s", u->rel);
            } else {
                if (c->verbose) say(&u->log, false, "%s", run.output);
                for (size_t i = 0; i < run.includes.len; i++) vec_push(&read, xstrdup(run.includes.data[i]));
                ok = move_file(fo, u->obj_path);
            }
            clrun_free(&run);
        }
    }
    if (ok) {
        vec_push(&read, xstrdup(u->path));
        Deps d;
        deps_init(&d, cmd, line.cwd);
        for (size_t i = 0; i < read.len; i++) deps_add(&d, read.data[i], since);
        if (pch) deps_add(&d, p.pch, since);
        add_compiler_files(c, &d, since);
        for (size_t i = 0; i < d.files.len; i++) vec_push(&u->read_files, xstrdup(d.files.data[i].path));
        ok = deps_write(&d, deps_path);
        deps_free(&d);
    }
    strlist_free(&read);
    if (scratch && !c->keep) {
        remove_tree(scratch);
    } else if (scratch) {
        say(&u->log, true, "match: scratch kept in %s\n", scratch);
    }
    free(fo);
    free(scratch);
    free(deps_path);
    free(cmd);
    pch_free(&p);
    cmdline_free(&line);
    return ok;
}

bool unit_print_cmd(Ctx *c, const Unit *u) {
    CmdLine line;
    cmdline_parse(&c->paths, u->mod->cmd, u->mod->cwd, u->mod->source, &line);
    Pch p = {0};
    if (line.yc || line.yu) {
        bool ok = line.yc ? pch_setup(c, u->mod, &p) : pch_find(c, &line, &p);
        if (!ok) {
            cmdline_free(&line);
            return false;
        }
        printf("precompiled header: %s (mod %d) -> %s\n", p.mod->object, p.mod->mod, p.pch);
        printf("  cwd: %s\n  %s\n", p.line.cwd, p.cmdline);
        if (line.yu) {
            printf("  then its %s (and .idb) are copied into the unit's scratch folder (the -Fd basename must "
                   "be the PCH's)\n",
                   p.fd_base);
        }
        if (line.yc) {
            pch_free(&p);
            cmdline_free(&line);
            return true;
        }
    }
    char *cmd = shown_cmdline(c, &line, line.yu ? &p : NULL, u);
    printf("unit: %s (mod %d) -> %s\n", u->mod->object, u->mod->mod, u->obj_path);
    printf("  cwd: %s\n  %s\n", line.cwd, cmd);
    StrList env = {0};
    compile_env(c, &env);
    printf("environment (the whole of it):\n");
    for (size_t i = 0; env.data[i]; i++) printf("  %s\n", env.data[i]);
    env.len--;
    strlist_free(&env);
    free(cmd);
    pch_free(&p);
    cmdline_free(&line);
    return true;
}

char *unit_scratch_dir(Ctx *c) { return scratch_dir(c); }
bool unit_remove_tree(const char *dir) { return remove_tree(dir); }

bool unit_compile_scratch(Ctx *c, const Unit *u, const char *source_path, const char *scratch,
                          const char *obj_out_path, const char *asm_out_path, char **compile_err_out) {
    if (compile_err_out) *compile_err_out = NULL;
    CmdLine line;
    cmdline_parse(&c->paths, u->mod->cmd, u->mod->cwd, u->mod->source, &line);
    if (line.yc) {
        cmdline_free(&line);
        return err_set("%s is a precompiled header source (-Yc)", u->rel);
    }
    Pch p = {0};
    UnitLog log = {0};
    bool ok = true;
    if (line.yu) ok = pch_find(c, &line, &p);
    if (ok) ok = fs_mkdirs(scratch);
    if (ok && line.yu) ok = pch_ensure(c, &p, NULL, scratch, &log);
    if (ok) {
        free(line.source);
        line.source = xstrdup(source_path);
        char *fd = line.yu ? path_join(scratch, p.fd_base)
                           : path_join(scratch, line.orig_fd && *line.orig_fd && !str_suffix(line.orig_fd, "\\")
                                                    ? path_basename(line.orig_fd)
                                                    : "vc90.pdb");
        char *fp = line.yu ? xstrdup(p.pch) : NULL;
        cmdline_set_outputs(&line, obj_out_path, fd, fp);
        StrList extras = {0};
        char *unit_dir = path_dirname(u->path);
        vec_push(&extras, xprintf("-I%s", unit_dir));
        free(unit_dir);
        if (asm_out_path) {
            vec_push(&extras, xstrdup("-FAs"));
            vec_push(&extras, xprintf("-Fa%s", asm_out_path));
        }
        StrList args = {0};
        cmdline_final(&line, (const char *const *)extras.data, extras.len, &args);
        strlist_free(&extras);
        ClRun run;
        ok = run_cl(c, line.cwd, &args, &run);
        if (ok) {
            if (!run.ok) {
                if (compile_err_out) *compile_err_out = xstrdup(run.output);
                ok = err_set("scratch compile failed for %s", u->rel);
            }
            clrun_free(&run);
        }
        strlist_free(&args);
        free(fd);
        free(fp);
    }
    for (size_t i = 0; i < log.chunks.len; i++) free(log.chunks.data[i].text);
    vec_free(&log.chunks);
    pch_free(&p);
    cmdline_free(&line);
    return ok;
}

const PdbModule *verify_pick_module(Ctx *c) {
    for (size_t i = 0; i < c->tabs.nmodules; i++) {
        const PdbModule *m = &c->tabs.modules[i];
        if (*m->library || !*m->cmd || !*m->source || !strstr(m->cmd, "-Yu")) continue;
        if (str_isuffix(m->source, ".cpp")) return m;
    }
    err_set("no C++ module with a precompiled header (-Yu) found in modules.tsv");
    return NULL;
}

bool verify_prepare_pch(Ctx *c, const PdbModule *mod, char **error_out) {
    if (error_out) *error_out = NULL;
    CmdLine line;
    cmdline_parse(&c->paths, mod->cmd, mod->cwd, mod->source, &line);
    UnitLog log = {0};
    bool ok = true;
    if (line.yu) {
        Pch p = {0};
        ok = pch_find(c, &line, &p) && pch_ensure(c, &p, NULL, NULL, &log);
        pch_free(&p);
    }
    if (!ok && error_out) {
        StrBuf sb = {0};
        for (size_t i = 0; i < log.chunks.len; i++) sb_puts(&sb, log.chunks.data[i].text);
        if (!sb.len) sb_puts(&sb, err_msg());
        *error_out = sb_detach(&sb);
    }
    for (size_t i = 0; i < log.chunks.len; i++) free(log.chunks.data[i].text);
    vec_free(&log.chunks);
    cmdline_free(&line);
    return ok;
}

bool verify_compile_snippet(Ctx *c, const PdbModule *mod, const char *const *extra_includes, size_t nextra,
                            const char *source_text, bool *ok_out, char **output_out) {
    *ok_out = false;
    *output_out = NULL;
    CmdLine line;
    cmdline_parse(&c->paths, mod->cmd, mod->cwd, mod->source, &line);
    Pch p = {0};
    UnitLog log = {0};
    bool ok = true;
    if (line.yu) ok = pch_find(c, &line, &p);
    char *scratch = NULL;
    if (ok) {
        scratch = scratch_dir(c);
        remove_tree(scratch);
        ok = fs_mkdirs(scratch);
    }
    if (ok && line.yu) ok = pch_ensure(c, &p, NULL, scratch, &log);
    if (ok) {
        char *src_path = path_join(scratch, "verify.cpp");
        ok = fs_write_atomic(src_path, source_text, strlen(source_text));
        if (ok) {
            free(line.source);
            line.source = src_path;
            char *fo = path_join(scratch, "verify.obj");
            char *fd = line.yu ? path_join(scratch, p.fd_base) : path_join(scratch, "vc90.pdb");
            char *fp = line.yu ? xstrdup(p.pch) : NULL;
            cmdline_set_outputs(&line, fo, fd, fp);
            /* Build final args with extra_includes prepended before the module's -I options. */
            StrList args = {0};
            bool inserted = false;
            for (size_t i = 0; i < line.args.len; i++) {
                if (!inserted && nextra && is_opt(line.args.data[i]) && line.args.data[i][1] == 'I') {
                    for (size_t k = 0; k < nextra; k++) vec_push(&args, xprintf("-I%s", extra_includes[k]));
                    inserted = true;
                }
                vec_push(&args, xstrdup(line.args.data[i]));
            }
            if (!inserted) {
                for (size_t k = 0; k < nextra; k++) vec_push(&args, xprintf("-I%s", extra_includes[k]));
            }
            vec_push(&args, xstrdup(line.source));
            ClRun run;
            ok = run_cl(c, line.cwd, &args, &run);
            if (ok) {
                *ok_out = run.ok;
                if (!run.ok) *output_out = xstrdup(run.output);
                clrun_free(&run);
            }
            strlist_free(&args);
            free(fo);
            free(fd);
            free(fp);
        } else {
            free(src_path);
        }
    }
    if (!ok && !*output_out) *output_out = xstrdup(err_msg());
    if (scratch) {
        remove_tree(scratch);
        free(scratch);
    }
    for (size_t i = 0; i < log.chunks.len; i++) free(log.chunks.data[i].text);
    vec_free(&log.chunks);
    pch_free(&p);
    cmdline_free(&line);
    return ok;
}
