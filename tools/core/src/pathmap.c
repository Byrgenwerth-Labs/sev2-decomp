/* Path rewrites of config/paths.tsv (pathmap.h). */
#include <stdlib.h>
#include <string.h>

#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/pathmap.h"
#include "sev2/str.h"

static bool expand(const char *tmpl, const Json *local, const char *root, StrBuf *out, const char *source,
                   size_t lineno) {
    for (const char *p = tmpl; *p;) {
        if (p[0] == '$' && p[1] == '{') {
            const char *end = strchr(p + 2, '}');
            if (!end) return err_set("%s:%zu: unterminated ${ in \"%s\"", source, lineno, tmpl);
            char *name = xstrndup(p + 2, (size_t)(end - p - 2));
            const char *value = NULL;
            if (strcmp(name, "root") == 0) {
                value = root;
            } else if (local) {
                value = json_get_str(local, name);
            }
            if (!value) {
                err_set("%s:%zu: ${%s} is not known (no %s)", source, lineno, name,
                        strcmp(name, "root") == 0 ? "repository root" : "string member of config/local.json");
                free(name);
                return false;
            }
            free(name);
            sb_puts(out, value);
            p = end + 1;
        } else {
            sb_putc(out, *p++);
        }
    }
    return true;
}

static int by_length_desc(const void *a, const void *b) {
    size_t la = strlen(((const PathRule *)a)->from), lb = strlen(((const PathRule *)b)->from);
    return la < lb ? 1 : la > lb ? -1 : 0;
}

bool pathmap_parse(PathMap *m, const char *text, const char *source, const Json *local, const char *root) {
    memset(m, 0, sizeof *m);
    StrList lines = str_split(text, '\n');
    VEC(PathRule) rules = {0};
    bool ok = true;
    for (size_t i = 0; i < lines.len && ok; i++) {
        char *line = str_trim(lines.data[i]);
        if (!*line || *line == '#') continue;
        char *tab = strchr(line, '\t');
        if (!tab) {
            ok = err_set("%s:%zu: expected \"<original_prefix><TAB><replacement>\"", source, i + 1);
            break;
        }
        *tab = 0;
        char *from = str_trim(line), *to = str_trim(tab + 1);
        if (!*from || !*to) {
            ok = err_set("%s:%zu: an empty prefix or replacement", source, i + 1);
            break;
        }
        StrBuf sb = {0};
        if (!expand(to, local, root, &sb, source, i + 1)) {
            sb_free(&sb);
            ok = false;
            break;
        }
        /* a prefix that ends in a separator keeps one in its replacement */
        if (str_suffix(from, "\\") && !str_suffix(sb_cstr(&sb), "\\")) sb_putc(&sb, '\\');
        PathRule r = {xstrdup(from), sb_detach(&sb)};
        vec_push(&rules, r);
    }
    strlist_free(&lines);
    if (!ok) {
        for (size_t i = 0; i < rules.len; i++) {
            free(rules.data[i].from);
            free(rules.data[i].to);
        }
        vec_free(&rules);
        return false;
    }
    if (rules.len) qsort(rules.data, rules.len, sizeof *rules.data, by_length_desc);
    m->rules = rules.data;
    m->count = rules.len;
    return true;
}

bool pathmap_load_default(PathMap *m) {
    const char *root = sev2_root();
    if (!root) return false;
    Config local = {0};
    if (!config_load(&local, "local.json")) return false;
    char *path = sev2_path("config\\paths.tsv");
    u8 *text = NULL;
    size_t size = 0;
    bool ok = fs_read(path, &text, &size) && pathmap_parse(m, (const char *)text, path, local.json, root);
    free(text);
    free(path);
    config_free(&local);
    return ok;
}

char *pathmap_apply(const PathMap *m, const char *path) {
    for (size_t i = 0; i < m->count; i++) {
        char *r = str_replace_iprefix(path, m->rules[i].from, m->rules[i].to);
        if (r) return r;
    }
    return NULL;
}

char *pathmap_unapply(const PathMap *m, const char *path) {
    const PathRule *best = NULL;
    for (size_t i = 0; i < m->count; i++) {
        if (str_iprefix(path, m->rules[i].to) && (!best || strlen(m->rules[i].to) > strlen(best->to))) {
            best = &m->rules[i];
        }
    }
    return best ? str_replace_iprefix(path, best->to, best->from) : NULL;
}

void pathmap_free(PathMap *m) {
    for (size_t i = 0; i < m->count; i++) {
        free(m->rules[i].from);
        free(m->rules[i].to);
    }
    free(m->rules);
    memset(m, 0, sizeof *m);
}
