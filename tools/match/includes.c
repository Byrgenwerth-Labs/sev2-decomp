/* match.exe <unit> --includes (match.h, docs/match.md): compares the headers the original object read (the PDB's
 * files.tsv and MD5 checksums for the module) against the headers our compile read (the deps record). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "match.h"
#include "sev2/fs.h"
#include "sev2/hash.h"

typedef struct {
    char *orig_file;     /* path as stored in files.tsv */
    char *our_path;      /* mapped local path, or NULL if unmapped */
    char *key;           /* normalised lower-case comparison key */
    char *checksum_kind; /* "md5", "none", ... */
    char *checksum_hex;  /* lower-case hex from PDB */
    u32 lines;           /* C13 line entries for this module */
    bool in_ours;
    bool exists;
    bool has_md5;
    bool md5_same;
    char our_md5[33];
} OrigInc;
typedef VEC(OrigInc) OrigIncVec;

typedef struct {
    char *path; /* normalised path */
    char *key;  /* lower-case key */
} OurInc;
typedef VEC(OurInc) OurIncVec;

static int find_col(const char *hdr, const char *hdr_end, const char *want) {
    size_t wlen = strlen(want);
    const char *p = hdr;
    if (p + 2 <= hdr_end && p[0] == '#' && p[1] == ' ') p += 2;
    int col = 0;
    while (p < hdr_end) {
        const char *tab = memchr(p, '\t', (size_t)(hdr_end - p));
        const char *ce = tab ? tab : hdr_end;
        size_t clen = (size_t)(ce - p);
        if (clen && p[clen - 1] == '\r') clen--;
        if (clen == wlen && memcmp(p, want, wlen) == 0) return col;
        col++;
        if (!tab) break;
        p = tab + 1;
    }
    return -1;
}

static char *unescape_cell(const char *s, size_t n) {
    char *out = xmalloc(n + 1);
    size_t w = 0;
    for (size_t i = 0; i < n; i++) {
        if (s[i] == '\\' && i + 1 < n) {
            char c = s[++i];
            if (c == '\\') out[w++] = '\\';
            else if (c == 't') out[w++] = '\t';
            else if (c == 'n') out[w++] = '\n';
            else if (c == 'r') out[w++] = '\r';
            else {
                out[w++] = '\\';
                out[w++] = c;
            }
        } else {
            out[w++] = s[i];
        }
    }
    out[w] = 0;
    return out;
}

static bool is_compiler_binary(const Ctx *c, const char *path_lower) {
    if (!c->vc9 || !*c->vc9) return false;
    char *bin = xprintf("%s\\bin\\", c->vc9);
    str_lower(bin);
    bool yes = str_prefix(path_lower, bin);
    free(bin);
    return yes;
}

static const char *display_path(const Ctx *c, const char *path) {
    if (path && c->root) {
        size_t n = strlen(c->root);
        if (str_iprefix(path, c->root) && path[n] == '\\') return path + n + 1;
    }
    return path;
}

static const PdbModule *find_pch_mod(Ctx *c, const PdbModule *mod) {
    if (!mod || !*mod->cmd || !strstr(mod->cmd, "Yu")) return NULL;
    CmdLine ul;
    cmdline_parse(&c->paths, mod->cmd, mod->cwd, mod->source, &ul);
    const PdbModule *found = NULL;
    if (ul.yu && ul.pch_header) {
        for (size_t i = 0; i < c->tabs.nmodules; i++) {
            const PdbModule *m = &c->tabs.modules[i];
            if (!*m->cmd || !strstr(m->cmd, "Yc")) continue;
            CmdLine l;
            cmdline_parse(&c->paths, m->cmd, m->cwd, m->source, &l);
            bool same = l.yc && l.pch_header && str_ieq(l.pch_header, ul.pch_header) &&
                        str_ieq(l.orig_fp ? l.orig_fp : "", ul.orig_fp ? ul.orig_fp : "");
            cmdline_free(&l);
            if (same) {
                found = m;
                break;
            }
        }
    }
    cmdline_free(&ul);
    return found;
}

static char *strip_ext_str(const char *path) {
    const char *ext = path_ext(path);
    return xstrndup(path, strlen(path) - strlen(ext));
}

static bool load_files_tsv_for_mods(const Ctx *c, i32 mod, i32 pch_mod, const char *mod_source, const char *pch_source,
                                    OrigIncVec *orig_out, StrMap *orig_pch_set) {
    char *path = path_join(c->tabs.dir, "files.tsv");
    u8 *data = NULL;
    size_t size = 0;
    if (!fs_is_file(path) || !fs_read(path, &data, &size)) {
        err_set("%s: missing or unreadable (run pdbx.exe extract)", path);
        free(path);
        return false;
    }
    free(path);

    const char *p = (const char *)data, *end = p + size;
    const char *nl = memchr(p, '\n', (size_t)(end - p));
    if (!nl) {
        free(data);
        return err_set("files.tsv: empty file");
    }
    int c_mod = find_col(p, nl, "mod");
    int c_file = find_col(p, nl, "file");
    int c_ck = find_col(p, nl, "checksum_kind");
    int c_ch = find_col(p, nl, "checksum_hex");
    int c_lines = find_col(p, nl, "lines");
    if (c_mod < 0 || c_file < 0 || c_ck < 0 || c_ch < 0 || c_lines < 0) {
        free(data);
        return err_set("files.tsv: missing required columns");
    }
    int max_col = c_mod;
    if (c_file > max_col) max_col = c_file;
    if (c_ck > max_col) max_col = c_ck;
    if (c_ch > max_col) max_col = c_ch;
    if (c_lines > max_col) max_col = c_lines;

    char mod_s[32], pch_s[32];
    int mod_n = snprintf(mod_s, sizeof mod_s, "%d", mod);
    int pch_n = pch_mod >= 0 ? snprintf(pch_s, sizeof pch_s, "%d", pch_mod) : 0;
    StrMap seen_orig = {0};

    p = nl + 1;
    while (p < end) {
        nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        if (le > p && le[-1] == '\r') le--;
        bool is_mod = false, is_pch = false;
        if (c_mod == 0) {
            if ((size_t)(le - p) > (size_t)mod_n && memcmp(p, mod_s, (size_t)mod_n) == 0 && p[mod_n] == '\t') {
                is_mod = true;
            } else if (pch_mod >= 0 && (size_t)(le - p) > (size_t)pch_n && memcmp(p, pch_s, (size_t)pch_n) == 0 &&
                       p[pch_n] == '\t') {
                is_pch = true;
            } else {
                p = nl ? nl + 1 : end;
                continue;
            }
        }
        const char *mp = NULL, *fp = NULL, *ckp = NULL, *chp = NULL, *lp = NULL;
        size_t mn = 0, fn = 0, ckn = 0, chn = 0, ln = 0;
        const char *cur = p;
        for (int ci = 0; ci <= max_col && cur <= le; ci++) {
            const char *tab = memchr(cur, '\t', (size_t)(le - cur));
            const char *ce = tab ? tab : le;
            size_t clen = (size_t)(ce - cur);
            if (ci == c_mod) { mp = cur; mn = clen; }
            if (ci == c_file) { fp = cur; fn = clen; }
            if (ci == c_ck) { ckp = cur; ckn = clen; }
            if (ci == c_ch) { chp = cur; chn = clen; }
            if (ci == c_lines) { lp = cur; ln = clen; }
            if (!tab) break;
            cur = tab + 1;
        }
        if (c_mod != 0) {
            is_mod = mn == (size_t)mod_n && memcmp(mp, mod_s, mn) == 0;
            is_pch = pch_mod >= 0 && mn == (size_t)pch_n && memcmp(mp, pch_s, mn) == 0;
        }
        if ((is_mod || is_pch) && fn > 0) {
            char *f = unescape_cell(fp, fn);
            bool skip = str_isuffix(f, ".pch") || (mod_source && str_ieq(f, mod_source)) ||
                        (pch_source && str_ieq(f, pch_source));
            if (!skip) {
                char *mapped = pathmap_apply(&c->paths, f);
                char *norm = mapped ? path_normalise(mapped) : NULL;
                free(mapped);
                char *key = norm ? xstrdup(norm) : path_normalise(f);
                str_lower(key);
                if (is_pch && orig_pch_set) smap_set(orig_pch_set, key, 1);
                if (is_mod) {
                    bool ins = false;
                    smap_put(&seen_orig, key, &ins);
                    if (ins) {
                        OrigInc *oi = vec_push_zero(orig_out);
                        oi->orig_file = f;
                        oi->our_path = norm;
                        oi->key = key;
                        oi->checksum_kind = unescape_cell(ckp, ckn);
                        oi->checksum_hex = unescape_cell(chp, chn);
                        str_lower(oi->checksum_hex);
                        if (ln > 0 && ln < 24) {
                            char lbuf[24];
                            memcpy(lbuf, lp, ln);
                            lbuf[ln] = 0;
                            str_parse_u32(lbuf, &oi->lines);
                        }
                        f = NULL;
                        norm = NULL;
                        key = NULL;
                    }
                }
                free(key);
                free(norm);
            }
            free(f);
        }
        p = nl ? nl + 1 : end;
    }
    smap_free(&seen_orig);
    free(data);
    return true;
}

static int cmp_orig_inc(const void *a, const void *b) {
    const OrigInc *x = a, *y = b;
    const char *px = x->our_path ? x->our_path : x->orig_file;
    const char *py = y->our_path ? y->our_path : y->orig_file;
    return str_icmp(px, py);
}

static int cmp_our_inc(const void *a, const void *b) {
    const OurInc *x = a, *y = b;
    return str_icmp(x->path, y->path);
}

bool run_unit_includes(Ctx *c, const Unit *u, FILE *out) {
    if (!c->have_tabs || !c->tabs.dir) return err_set("PDB tables are not loaded");

    const PdbModule *pch_mod = find_pch_mod(c, u->mod);
    OrigIncVec orig = {0};
    StrMap orig_pch_set = {0};
    if (!load_files_tsv_for_mods(c, u->mod->mod, pch_mod ? pch_mod->mod : -1, u->mod->source,
                                 pch_mod ? pch_mod->source : NULL, &orig, pch_mod ? &orig_pch_set : NULL)) {
        smap_free(&orig_pch_set);
        return false;
    }

    /* Load our PCH deps (for -Yu units) so we can separate headers pulled in by the PCH from unit-level includes. */
    StrMap our_pch_set = {0};
    char *pch_rel = NULL;
    if (pch_mod) {
        char *stem = strip_ext_str(pch_mod->object);
        char *rel = xprintf("pch\\%s\\pch.deps", stem);
        char *pch_deps_path = path_join(c->build_dir, rel);
        free(rel);
        free(stem);
        Deps pd;
        if (deps_read(pch_deps_path, &pd)) {
            for (size_t i = 0; i < pd.files.len; i++) smap_set(&our_pch_set, pd.files.data[i].path, 1);
            deps_free(&pd);
        }
        free(pch_deps_path);
        char *mapped_pch = pathmap_apply(&c->paths, pch_mod->source);
        if (mapped_pch) {
            pch_rel = xstrdup(display_path(c, mapped_pch));
            free(mapped_pch);
        }
    }

    /* Build our header map from u->read_files (excluding unit source, PCH source, .pch, and compiler binaries). */
    char *unit_low = path_normalise(u->path);
    str_lower(unit_low);
    char *pch_src_low = NULL;
    if (pch_mod && *pch_mod->source) {
        char *mp = pathmap_apply(&c->paths, pch_mod->source);
        if (mp) {
            pch_src_low = path_normalise(mp);
            str_lower(pch_src_low);
            free(mp);
        }
    }

    StrMap our_all_map = {0};
    OurIncVec our_hdrs = {0};
    for (size_t i = 0; i < u->read_files.len; i++) {
        const char *f = u->read_files.data[i];
        if (str_isuffix(f, ".pch") || strcmp(f, unit_low) == 0 || (pch_src_low && strcmp(f, pch_src_low) == 0) ||
            is_compiler_binary(c, f)) {
            continue;
        }
        bool ins = false;
        smap_put(&our_all_map, f, &ins);
        if (ins) {
            OurInc oi = {xstrdup(f), xstrdup(f)};
            vec_push(&our_hdrs, oi);
        }
    }

    /* Index original headers by normalised key and compute MD5s where a local file exists. */
    StrMap orig_map = {0};
    size_t n_missing = 0, n_both = 0;
    size_t n_md5_total = 0, n_md5_same = 0, n_md5_diff = 0, n_md5_missing = 0;
    size_t n_both_same = 0, n_both_diff = 0, n_both_nomd5 = 0;
    for (size_t i = 0; i < orig.len; i++) {
        OrigInc *oi = &orig.data[i];
        smap_set(&orig_map, oi->key, 1);
        oi->in_ours = smap_get(&our_all_map, oi->key) != NULL;
        if (oi->in_ours) n_both++;
        else n_missing++;
        oi->exists = oi->our_path && fs_is_file(oi->our_path);
        if (strcmp(oi->checksum_kind, "md5") == 0 && *oi->checksum_hex) {
            oi->has_md5 = true;
            n_md5_total++;
            if (oi->exists) {
                u8 *buf = NULL;
                size_t sz = 0;
                if (fs_read(oi->our_path, &buf, &sz)) {
                    md5_hex(buf, sz, oi->our_md5);
                    free(buf);
                    oi->md5_same = str_ieq(oi->our_md5, oi->checksum_hex);
                    if (oi->md5_same) n_md5_same++;
                    else n_md5_diff++;
                } else {
                    n_md5_missing++;
                }
            } else {
                n_md5_missing++;
            }
        }
        if (oi->in_ours) {
            if (!oi->has_md5) n_both_nomd5++;
            else if (oi->md5_same) n_both_same++;
            else n_both_diff++;
        }
    }

    /* Partition our extra headers: unit-level extras vs PCH-only extras (for -Yu units). */
    OurIncVec extra_unit = {0};
    size_t n_extra_pch = 0;
    for (size_t i = 0; i < our_hdrs.len; i++) {
        const OurInc *hi = &our_hdrs.data[i];
        if (smap_get(&orig_map, hi->key)) continue;
        if (pch_mod) {
            if (smap_get(&orig_pch_set, hi->key)) continue;
            if (smap_get(&our_pch_set, hi->key)) {
                n_extra_pch++;
                continue;
            }
        }
        OurInc copy = {xstrdup(hi->path), xstrdup(hi->key)};
        vec_push(&extra_unit, copy);
    }

    if (orig.len > 1) qsort(orig.data, orig.len, sizeof *orig.data, cmp_orig_inc);
    if (extra_unit.len > 1) qsort(extra_unit.data, extra_unit.len, sizeof *extra_unit.data, cmp_our_inc);

    fprintf(out, "%s  %s  mod %d  (orig %zu header%s, ours %zu header%s)\n", u->rel, u->mod->object, u->mod->mod,
            orig.len, orig.len == 1 ? "" : "s", our_hdrs.len, our_hdrs.len == 1 ? "" : "s");

    fprintf(out, "original headers not included by ours (%zu):\n", n_missing);
    for (size_t i = 0; i < orig.len; i++) {
        const OrigInc *oi = &orig.data[i];
        if (oi->in_ours) continue;
        const char *disp = oi->our_path ? display_path(c, oi->our_path) : oi->orig_file;
        StrBuf note = {0};
        if (!oi->exists) {
            sb_puts(&note, "missing on disk");
            if (oi->has_md5) sb_printf(&note, "; orig md5:%.8s", oi->checksum_hex);
        } else if (oi->has_md5 && oi->md5_same) {
            sb_printf(&note, "on disk, md5 same (%.8s)", oi->checksum_hex);
        } else if (oi->has_md5) {
            sb_printf(&note, "on disk, md5 differs (ours %.8s vs orig %.8s)", oi->our_md5, oi->checksum_hex);
        } else {
            sb_puts(&note, "on disk, no md5");
        }
        if (oi->lines) sb_printf(&note, "; %u line%s", oi->lines, oi->lines == 1 ? "" : "s");
        fprintf(out, "  %s  [%s]\n", disp, sb_cstr(&note));
        sb_free(&note);
    }

    fprintf(out, "our headers not read by original (%zu):\n", extra_unit.len);
    for (size_t i = 0; i < extra_unit.len; i++) {
        fprintf(out, "  %s\n", display_path(c, extra_unit.data[i].path));
    }
    if (n_extra_pch) {
        fprintf(out, "  (%zu additional header%s came from the precompiled header; run --includes on %s to inspect)\n",
                n_extra_pch, n_extra_pch == 1 ? "" : "s", pch_rel ? pch_rel : "the PCH unit");
    }

    fprintf(out, "included in both (%zu: %zu md5 same, %zu md5 differs%s):\n", n_both, n_both_same, n_both_diff,
            n_both_nomd5 ? ", some without md5" : "");
    for (size_t i = 0; i < orig.len; i++) {
        const OrigInc *oi = &orig.data[i];
        if (!oi->in_ours) continue;
        const char *disp = oi->our_path ? display_path(c, oi->our_path) : oi->orig_file;
        if (!oi->has_md5) {
            fprintf(out, "  %s  [no md5%s]\n", disp, oi->lines ? "; has lines" : "");
        } else if (oi->md5_same) {
            fprintf(out, "  %s  [md5 same (%.8s)]\n", disp, oi->checksum_hex);
        } else {
            fprintf(out, "  %s  [md5 differs: ours %.8s vs orig %.8s%s]\n", disp, oi->our_md5, oi->checksum_hex,
                    oi->lines ? "; has lines" : "");
        }
    }

    fprintf(out,
            "summary: orig %zu, ours %zu; %zu missing from ours, %zu extra in ours, %zu in both; "
            "md5 (%zu recorded): %zu same, %zu differs, %zu missing on disk\n",
            orig.len, our_hdrs.len, n_missing, extra_unit.len, n_both, n_md5_total, n_md5_same, n_md5_diff,
            n_md5_missing);

    for (size_t i = 0; i < extra_unit.len; i++) {
        free(extra_unit.data[i].path);
        free(extra_unit.data[i].key);
    }
    vec_free(&extra_unit);
    for (size_t i = 0; i < our_hdrs.len; i++) {
        free(our_hdrs.data[i].path);
        free(our_hdrs.data[i].key);
    }
    vec_free(&our_hdrs);
    for (size_t i = 0; i < orig.len; i++) {
        free(orig.data[i].orig_file);
        free(orig.data[i].our_path);
        free(orig.data[i].key);
        free(orig.data[i].checksum_kind);
        free(orig.data[i].checksum_hex);
    }
    vec_free(&orig);
    smap_free(&orig_map);
    smap_free(&our_all_map);
    smap_free(&our_pch_set);
    smap_free(&orig_pch_set);
    free(pch_rel);
    free(unit_low);
    free(pch_src_low);
    return true;
}
