/* Units, their original command lines and the compile, the precompiled header first (match.h, docs/match.md). */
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
    if (!*m->source) return false;
    char *r = pathmap_apply(&c->paths, m->source);
    if (!r) return false;
    char *n = path_normalise(r);
    str_lower(n);
    bool yes = strcmp(n, abs_lower) == 0;
    free(r);
    free(n);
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
    memset(u, 0, sizeof *u);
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

static char *scratch_dir(Ctx *c) {
    static unsigned counter;
    char *rel = xprintf("tmp\\match-%lu-%u", (unsigned long)GetCurrentProcessId(), counter++);
    char *dir = path_join(c->build_dir, rel);
    free(rel);
    return dir;
}

/* An exclusive lock: a file opened with no sharing. The system releases it when the process ends. */
static HANDLE lock_acquire(const char *path) {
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
            return INVALID_HANDLE_VALUE;
        }
        if (!told) {
            fprintf(stderr, "match: waiting for %s (another match.exe builds the precompiled header)\n", path);
            told = true;
        }
        Sleep(250);
    }
}

static void lock_release(HANDLE h) {
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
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

/* Reads pch.deps: true when it records this command line, and every file it lists (and the PCH's outputs)
 * exists and is not newer than the PCH. */
static bool pch_current(const Pch *p, StrList *files) {
    u64 pch_time = 0;
    if (!fs_mtime(p->pch, &pch_time) || !fs_is_file(p->pdb) || !fs_is_file(p->obj)) return false;
    u8 *text = NULL;
    size_t size = 0;
    if (!fs_read(p->deps, &text, &size)) return false;
    StrList lines = str_split((const char *)text, '\n');
    free(text);
    bool ok = lines.len > 0 && str_prefix(lines.data[0], "cmd\t") && strcmp(lines.data[0] + 4, p->cmdline) == 0;
    for (size_t i = 1; ok && i < lines.len; i++) {
        if (!*lines.data[i]) continue;
        if (!str_prefix(lines.data[i], "file\t")) {
            ok = false;
            break;
        }
        const char *f = lines.data[i] + 5;
        u64 t = 0;
        if (!fs_mtime(f, &t) || t > pch_time) {
            ok = false;
            break;
        }
        vec_push(files, xstrdup(f));
    }
    strlist_free(&lines);
    return ok;
}

static bool pch_build(Ctx *c, Pch *p, StrList *files) {
    fprintf(stderr, "match: building the precompiled header %s (%s)\n", path_basename(p->pch), p->mod->object);
    if (!fs_mkdirs(p->dir)) return false;
    fs_remove(p->pch);
    fs_remove(p->pdb);
    fs_remove(p->idb);
    fs_remove(p->obj);
    fs_remove(p->deps);
    ClRun run;
    if (!run_cl(c, p->line.cwd, &p->args, &run)) return false;
    if (!run.ok) {
        fputs(run.output, stdout);
        clrun_free(&run);
        return err_set("the precompiled header did not compile (%s)", p->mod->object);
    }
    StrBuf deps = {0};
    sb_printf(&deps, "cmd\t%s\n", p->cmdline);
    sb_printf(&deps, "file\t%s\n", p->line.source);
    vec_push(files, xstrdup(p->line.source));
    for (size_t i = 0; i < run.includes.len; i++) {
        sb_printf(&deps, "file\t%s\n", run.includes.data[i]);
        vec_push(files, xstrdup(run.includes.data[i]));
    }
    bool ok = fs_write_atomic(p->deps, deps.data, deps.len);
    sb_free(&deps);
    clrun_free(&run);
    return ok;
}

/* Under the lock: the PCH current (built when needed); then `then` (copies of its PDB) still under the lock. */
static bool pch_ensure(Ctx *c, Pch *p, StrList *files, const char *copy_to_dir) {
    HANDLE lock = lock_acquire(p->lock);
    if (lock == INVALID_HANDLE_VALUE) return false;
    StrList deps = {0};
    bool ok = true;
    if (!fs_is_file(p->line.source)) {
        ok = err_set("the precompiled header's source %s is missing", p->line.source);
    } else if (!pch_current(p, &deps)) {
        strlist_free(&deps);
        ok = pch_build(c, p, &deps);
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
    lock_release(lock);
    for (size_t i = 0; i < deps.len; i++) vec_push(files, deps.data[i]);
    free(deps.data);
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

bool unit_compile(Ctx *c, Unit *u) {
    CmdLine line;
    cmdline_parse(&c->paths, u->mod->cmd, u->mod->cwd, u->mod->source, &line);
    StrList read = {0};
    bool ok = true;
    if (line.yc) {
        /* the unit is the precompiled header's own source: its object is the PCH build's */
        Pch p;
        ok = pch_setup(c, u->mod, &p) && pch_ensure(c, &p, &read, NULL);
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
    char *scratch = scratch_dir(c);
    remove_tree(scratch);
    if (!fs_mkdirs(scratch)) {
        free(scratch);
        cmdline_free(&line);
        return false;
    }
    char *fd = NULL, *fp = NULL;
    if (line.yu) {
        Pch p;
        ok = pch_find(c, &line, &p) && pch_ensure(c, &p, &read, scratch);
        if (ok) {
            fd = path_join(scratch, p.fd_base);
            fp = xstrdup(p.pch);
        }
        pch_free(&p);
    } else {
        const char *base = line.orig_fd && *line.orig_fd && !str_suffix(line.orig_fd, "\\")
                               ? path_basename(line.orig_fd)
                               : "vc90.pdb";
        fd = path_join(scratch, base);
        if (line.i_fp >= 0) fp = path_join(scratch, line.orig_fp && *line.orig_fp ? path_basename(line.orig_fp)
                                                                                  : "unit.pch");
    }
    char *fo = path_join(scratch, path_basename(u->obj_path));
    if (ok) {
        cmdline_set_outputs(&line, fo, fd, fp);
        StrList args = {0};
        cmdline_final(&line, SHOW_INCLUDES, COUNTOF(SHOW_INCLUDES), &args);
        ClRun run;
        ok = run_cl(c, line.cwd, &args, &run);
        strlist_free(&args);
        if (ok) {
            if (!run.ok) {
                fputs(run.output, stdout);
                ok = err_set("compile failed: %s", u->rel);
            } else {
                if (c->verbose) fputs(run.output, stdout);
                for (size_t i = 0; i < run.includes.len; i++) vec_push(&read, xstrdup(run.includes.data[i]));
                ok = move_file(fo, u->obj_path);
            }
            clrun_free(&run);
        }
    }
    vec_push(&read, xstrdup(u->path));
    if (ok) add_read_files(u, &read);
    strlist_free(&read);
    if (!c->keep) {
        remove_tree(scratch);
    } else {
        fprintf(stderr, "match: scratch kept in %s\n", scratch);
    }
    free(fo);
    free(fd);
    free(fp);
    free(scratch);
    cmdline_free(&line);
    return ok;
}

bool unit_print_cmd(Ctx *c, const Unit *u) {
    CmdLine line;
    cmdline_parse(&c->paths, u->mod->cmd, u->mod->cwd, u->mod->source, &line);
    char *scratch = path_join(c->build_dir, "tmp\\match-<pid>-<n>");
    char *fd = NULL, *fp = NULL;
    if (line.yc || line.yu) {
        Pch p;
        bool ok = line.yc ? pch_setup(c, u->mod, &p) : pch_find(c, &line, &p);
        if (!ok) {
            free(scratch);
            cmdline_free(&line);
            return false;
        }
        printf("precompiled header: %s (mod %d) -> %s\n", p.mod->object, p.mod->mod, p.pch);
        printf("  cwd: %s\n  %s\n", p.line.cwd, p.cmdline);
        if (line.yu) {
            printf("  then its %s (and .idb) are copied into the unit's scratch folder (the -Fd basename must "
                   "be the PCH's)\n",
                   p.fd_base);
            fd = path_join(scratch, p.fd_base);
            fp = xstrdup(p.pch);
        }
        pch_free(&p);
        if (line.yc) {
            free(scratch);
            cmdline_free(&line);
            return true;
        }
    } else {
        fd = path_join(scratch, line.orig_fd && *line.orig_fd && !str_suffix(line.orig_fd, "\\")
                                    ? path_basename(line.orig_fd)
                                    : "vc90.pdb");
    }
    char *fo = path_join(scratch, path_basename(u->obj_path));
    cmdline_set_outputs(&line, fo, fd, fp);
    StrList args = {0};
    cmdline_final(&line, SHOW_INCLUDES, COUNTOF(SHOW_INCLUDES), &args);
    char *program = xprintf("%s\\bin\\cl.exe", c->vc9);
    char *cmd = cmdline_join(program, &args);
    printf("unit: %s (mod %d) -> %s\n", u->mod->object, u->mod->mod, u->obj_path);
    printf("  cwd: %s\n  %s\n", line.cwd, cmd);
    StrList env = {0};
    compile_env(c, &env);
    printf("environment (the whole of it):\n");
    for (size_t i = 0; env.data[i]; i++) printf("  %s\n", env.data[i]);
    env.len--;
    strlist_free(&env);
    free(cmd);
    free(program);
    strlist_free(&args);
    free(fo);
    free(fd);
    free(fp);
    free(scratch);
    cmdline_free(&line);
    return true;
}
