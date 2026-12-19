/* The deps records of a compile: its command line and the files it read, with their sizes and times (match.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"

void deps_init(Deps *d, const char *cmd, const char *cwd) {
    memset(d, 0, sizeof *d);
    d->cmd = xstrdup(cmd);
    d->cwd = xstrdup(cwd);
}

static void add_record(Deps *d, const char *path, u64 size, u64 mtime) {
    char *p = path_normalise(path);
    str_lower(p);
    bool inserted = false;
    smap_put(&d->seen, p, &inserted);
    if (!inserted) {
        free(p);
        return;
    }
    DepFile f = {p, size, mtime};
    vec_push(&d->files, f);
}

void deps_add(Deps *d, const char *path, u64 since) {
    u64 size = 0, mtime = 0;
    if (!fs_stat(path, &size, &mtime) || mtime >= since) mtime = 0;
    add_record(d, path, size, mtime);
}

char *deps_format(const Deps *d) {
    StrBuf sb = {0};
    sb_printf(&sb, "cmd\t%s\ncwd\t%s\n", d->cmd ? d->cmd : "", d->cwd ? d->cwd : "");
    for (size_t i = 0; i < d->files.len; i++) {
        const DepFile *f = &d->files.data[i];
        sb_printf(&sb, "file\t%s\t%llu\t%llu\n", f->path, (unsigned long long)f->size, (unsigned long long)f->mtime);
    }
    return sb_detach(&sb);
}

bool deps_parse(const char *text, const char *source, Deps *out) {
    memset(out, 0, sizeof *out);
    StrList lines = str_split(text, '\n');
    bool ok = true;
    for (size_t i = 0; ok && i < lines.len; i++) {
        char *line = lines.data[i];
        size_t n = strlen(line);
        if (n && line[n - 1] == '\r') line[--n] = 0;
        if (!n) continue;
        StrList f = str_split(line, '\t');
        u64 size = 0, mtime = 0;
        if (strcmp(f.data[0], "cmd") == 0 && f.len == 2 && !out->cmd) {
            out->cmd = xstrdup(f.data[1]);
        } else if (strcmp(f.data[0], "cwd") == 0 && f.len == 2 && !out->cwd) {
            out->cwd = xstrdup(f.data[1]);
        } else if (strcmp(f.data[0], "file") == 0 && f.len == 4 && *f.data[1] && str_parse_u64(f.data[2], &size) &&
                   str_parse_u64(f.data[3], &mtime)) {
            add_record(out, f.data[1], size, mtime);
        } else {
            ok = err_set("%s:%zu: not a deps record", source, i + 1);
        }
        strlist_free(&f);
    }
    strlist_free(&lines);
    if (ok && (!out->cmd || !out->cwd)) ok = err_set("%s: no %s line", source, out->cmd ? "cwd" : "cmd");
    if (!ok) deps_free(out);
    return ok;
}

bool deps_read(const char *path, Deps *out) {
    u8 *text = NULL;
    size_t size = 0;
    if (!fs_read(path, &text, &size)) {
        memset(out, 0, sizeof *out);
        return false;
    }
    bool ok = deps_parse((const char *)text, path, out);
    free(text);
    return ok;
}

bool deps_write(const Deps *d, const char *path) {
    char *text = deps_format(d);
    bool ok = fs_write_atomic(path, text, strlen(text));
    free(text);
    return ok;
}

bool deps_current(const Deps *d, const char *cmd, const char *cwd) {
    if (strcmp(d->cmd, cmd) != 0) return err_set("the command line changed");
    if (strcmp(d->cwd, cwd) != 0) return err_set("the working directory changed");
    for (size_t i = 0; i < d->files.len; i++) {
        const DepFile *f = &d->files.data[i];
        u64 size = 0, mtime = 0;
        if (!fs_stat(f->path, &size, &mtime)) return err_set("%s is gone", f->path);
        if (!f->mtime || size != f->size || mtime != f->mtime) return err_set("%s changed", f->path);
    }
    return true;
}

void deps_free(Deps *d) {
    free(d->cmd);
    free(d->cwd);
    for (size_t i = 0; i < d->files.len; i++) free(d->files.data[i].path);
    vec_free(&d->files);
    smap_free(&d->seen);
    memset(d, 0, sizeof *d);
}
