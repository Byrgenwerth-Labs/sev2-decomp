/* SDK header scanner for `pdbx.exe header --bank`: scans the VC9, Windows SDK v6.0A and DirectX SDK (June 2010)
 * include folders (config/local.json keys `vc9`, `winsdk`, `dxsdk`) to identify SDK types and map each to the
 * `#include <...>` header that defines it (or "" when already pulled in by Sniper2_PC_PCH.h via <windows.h> and
 * the CRT headers of Asura_PlatformBasics.h). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bank_int.h"
#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/str.h"

static u32 intern_header(SdkIndex *sdk, const char *hdr) {
    u64 *v = smap_get(&sdk->header_id, hdr);
    if (v) return (u32)*v;
    u32 id = (u32)sdk->headers.len;
    vec_push(&sdk->headers, xstrdup(hdr));
    smap_set(&sdk->header_id, hdr, id);
    return id;
}

static void record_sdk_type(SdkIndex *sdk, const char *name, const char *hdr, u32 rank) {
    if (!name || !*name) return;
    u64 *prev_rank = smap_get(&sdk->type_rank, name);
    if (prev_rank && *prev_rank <= rank) return;
    u32 hid = intern_header(sdk, hdr);
    smap_set(&sdk->type_header, name, (u64)hid + 1);
    smap_set(&sdk->type_rank, name, rank);
}

/* Prefer a public umbrella header over an internal sub-header when both are in the SDK. */
static const char *canonical_sdk_header(const char *rel_lower) {
    static const struct {
        const char *sub;
        const char *pub;
    } MAP[] = {
        {"d3d9types.h", "d3d9.h"},
        {"d3d9caps.h", "d3d9.h"},
        {"d3dx9core.h", "d3dx9.h"},
        {"d3dx9math.h", "d3dx9.h"},
        {"d3dx9math.inl", "d3dx9.h"},
        {"d3dx9mesh.h", "d3dx9.h"},
        {"d3dx9shader.h", "d3dx9.h"},
        {"d3dx9tex.h", "d3dx9.h"},
        {"d3dx9anim.h", "d3dx9.h"},
        {"d3dx9effect.h", "d3dx9.h"},
        {"d3dx9shape.h", "d3dx9.h"},
        {"d3dx9xof.h", "d3dx9.h"},
        {"d3d10_1.h", "d3d10_1.h"},
        {"xstring", "string"},
        {"xtree", "map"},
        {"xhash", "hash_map"},
        {"xmemory", "memory"},
        {"xutility", "utility"},
        {"xstddef", "cstddef"},
        {"xiosbase", "ios"},
        {"xlocnum", "locale"},
        {"xlocale", "locale"},
        {"xlocinfo", "locale"},
        {"xlocinfo.h", "locale"},
        {"xlocmes", "locale"},
        {"xlocmon", "locale"},
        {"xloctime", "locale"},
        {"eh.h", "exception"},
        {"crtdefs.h", "stdlib.h"},
        {"vadefs.h", "stdarg.h"},
        {"ws2def.h", "winsock2.h"},
        {"inaddr.h", "winsock2.h"},
        {"in6addr.h", "ws2tcpip.h"},
        {"qos.h", "winsock2.h"},
        {"mmintrin.h", "xmmintrin.h"},
        {"xmmintrin.h", "xmmintrin.h"},
        {"emmintrin.h", "emmintrin.h"},
        {"intrin.h", "intrin.h"},
    };
    for (size_t i = 0; i < COUNTOF(MAP); i++) {
        if (strcmp(rel_lower, MAP[i].sub) == 0) return MAP[i].pub;
    }
    return rel_lower;
}

static bool is_sdk_header_file(const char *rel, bool allow_extless) {
    const char *base = path_basename(rel);
    const char *ext = path_ext(base);
    if (str_ieq(ext, ".h") || str_ieq(ext, ".hpp") || str_ieq(ext, ".inl")) return true;
    if (allow_extless && !*ext) {
        /* Standard C++ headers in VC\include have no extension and lowercase/alnum names. */
        if (!*base || base[0] == '_') return false;
        for (const char *p = base; *p; p++) {
            if (!isalnum((unsigned char)*p) && *p != '_') return false;
        }
        return true;
    }
    return false;
}

static char *find_in_dirs(const StrList *dirs, const char *inc) {
    for (size_t i = 0; i < dirs->len; i++) {
        char *p = path_join(dirs->data[i], inc);
        if (fs_is_file(p)) return p;
        free(p);
    }
    return NULL;
}

/* Follows #include lines from the headers Sniper2_PC_PCH.h pulls in (windows.h, stdlib.h, stdarg.h, limits.h)
 * so types already defined in the PCH map to "" (no extra #include needed). */
static void collect_pch_sdk_headers(const StrList *dirs, StrMap *pch_hdrs) {
    static const char *const SEEDS[] = {"windows.h", "stdlib.h", "stdarg.h", "limits.h"};
    StrList queue = {0};
    for (size_t i = 0; i < COUNTOF(SEEDS); i++) {
        smap_set(pch_hdrs, SEEDS[i], 1);
        vec_push(&queue, xstrdup(SEEDS[i]));
    }
    for (size_t q = 0; q < queue.len; q++) {
        char *path = find_in_dirs(dirs, queue.data[q]);
        if (!path) continue;
        u8 *data = NULL;
        size_t size = 0;
        if (!fs_read(path, &data, &size)) {
            free(path);
            continue;
        }
        free(path);
        const char *p = (const char *)data, *end = p + size;
        while (p < end) {
            const char *nl = memchr(p, '\n', (size_t)(end - p));
            const char *le = nl ? nl : end;
            const char *s = p;
            while (s < le && (*s == ' ' || *s == '\t')) s++;
            if (s < le && *s == '#') {
                s++;
                while (s < le && (*s == ' ' || *s == '\t')) s++;
                if ((size_t)(le - s) > 7 && strncmp(s, "include", 7) == 0 && (s[7] == ' ' || s[7] == '\t' || s[7] == '<' || s[7] == '"')) {
                    s += 7;
                    while (s < le && (*s == ' ' || *s == '\t')) s++;
                    if (s < le && (*s == '<' || *s == '"')) {
                        char close = *s == '<' ? '>' : '"';
                        s++;
                        const char *e = s;
                        while (e < le && *e != close) e++;
                        if (e < le && e > s) {
                            char *inc = xstrndup(s, (size_t)(e - s));
                            for (char *c = inc; *c; c++)
                                if (*c == '\\') *c = '/';
                            str_lower(inc);
                            /* windows.h conditionally includes winsock.h, never winsock2.h unless requested */
                            if (strcmp(inc, "winsock2.h") != 0 && !smap_get(pch_hdrs, inc)) {
                                smap_set(pch_hdrs, inc, 1);
                                vec_push(&queue, inc);
                            } else {
                                free(inc);
                            }
                        }
                    }
                }
            }
            p = nl ? nl + 1 : end;
        }
        free(data);
    }
    strlist_free(&queue);
}

/* ---- lightweight C/C++ scanner for SDK headers ----------------------------------------------------------------- */

typedef struct {
    const char *p, *end;
} Scan;

static bool is_id_start(char c) { return isalpha((unsigned char)c) || c == '_'; }
static bool is_id_char(char c) { return isalnum((unsigned char)c) || c == '_'; }

static void skip_ws_comments(Scan *sc) {
    while (sc->p < sc->end) {
        char c = *sc->p;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            sc->p++;
        } else if (c == '/' && sc->p + 1 < sc->end && sc->p[1] == '/') {
            sc->p += 2;
            while (sc->p < sc->end && *sc->p != '\n') sc->p++;
        } else if (c == '/' && sc->p + 1 < sc->end && sc->p[1] == '*') {
            sc->p += 2;
            while (sc->p + 1 < sc->end && !(sc->p[0] == '*' && sc->p[1] == '/')) sc->p++;
            sc->p = sc->p + 1 < sc->end ? sc->p + 2 : sc->end;
        } else if (c == '"' || c == '\'') {
            char q = c;
            sc->p++;
            while (sc->p < sc->end && *sc->p != q) {
                if (*sc->p == '\\' && sc->p + 1 < sc->end) sc->p++;
                sc->p++;
            }
            if (sc->p < sc->end) sc->p++;
        } else {
            break;
        }
    }
}

static bool read_ident(Scan *sc, char *buf, size_t cap) {
    skip_ws_comments(sc);
    if (sc->p >= sc->end || !is_id_start(*sc->p)) return false;
    const char *s = sc->p;
    while (sc->p < sc->end && is_id_char(*sc->p)) sc->p++;
    size_t n = (size_t)(sc->p - s);
    if (n >= cap) n = cap - 1;
    memcpy(buf, s, n);
    buf[n] = 0;
    return true;
}

static void skip_balanced(Scan *sc, char open, char close) {
    int depth = 0;
    while (sc->p < sc->end) {
        skip_ws_comments(sc);
        if (sc->p >= sc->end) break;
        if (*sc->p == open) depth++, sc->p++;
        else if (*sc->p == close) {
            sc->p++;
            if (--depth <= 0) break;
        } else {
            sc->p++;
        }
    }
}

static bool is_sdk_attr_macro(const char *id) {
    if (strcmp(id, "__declspec") == 0 || strcmp(id, "__unaligned") == 0 || strcmp(id, "DECLSPEC_ALIGN") == 0 ||
        strcmp(id, "DECLSPEC_UUID") == 0 || strcmp(id, "DECLSPEC_NOVTABLE") == 0 || strcmp(id, "MIDL_INTERFACE") == 0 ||
        strcmp(id, "_CRTIMP") == 0 || strcmp(id, "_CRTIMP2") == 0 || strcmp(id, "_CRTIMP2_PURE") == 0 ||
        strcmp(id, "_MRTIMP2") == 0 || strcmp(id, "WINBASEAPI") == 0 || strcmp(id, "WINUSERAPI") == 0 ||
        strcmp(id, "WINGDIAPI") == 0 || strcmp(id, "WINAPI") == 0 || strcmp(id, "STDAPI") == 0 ||
        strcmp(id, "far") == 0 || strcmp(id, "FAR") == 0 || strcmp(id, "near") == 0 || strcmp(id, "NEAR") == 0 ||
        strcmp(id, "const") == 0 || strcmp(id, "volatile") == 0)
        return true;
    /* All-caps macro of length >= 4 ending in API or SPEC or EXPORT (e.g. D3DXAPI, ATL_NO_VTABLE) */
    size_t n = strlen(id);
    if (n >= 4 && str_suffix(id, "_NO_VTABLE")) return true;
    return false;
}

static void record_qualified(SdkIndex *sdk, const StrList *ns, const char *name, const char *hdr, u32 rank) {
    if (!name || !*name) return;
    if (!ns->len) {
        record_sdk_type(sdk, name, hdr, rank);
        return;
    }
    StrBuf sb = {0};
    for (size_t i = 0; i < ns->len; i++) sb_printf(&sb, "%s::", ns->data[i]);
    sb_puts(&sb, name);
    record_sdk_type(sdk, sb_cstr(&sb), hdr, rank);
    sb_free(&sb);
}

static void scan_sdk_file(SdkIndex *sdk, const char *path, const char *hdr, u32 rank) {
    u8 *data = NULL;
    size_t size = 0;
    if (!fs_read(path, &data, &size)) return;
    Scan sc = {(const char *)data, (const char *)data + size};
    StrList ns = {0};
    U32Vec ns_depth = {0};
    int depth = 0;
    bool line_start = true;
    char tok[128];

    while (sc.p < sc.end) {
        /* Skip whitespace while tracking newlines for preprocessor directives. */
        while (sc.p < sc.end) {
            char c = *sc.p;
            if (c == '\n') {
                line_start = true;
                sc.p++;
            } else if (c == ' ' || c == '\t' || c == '\r') {
                sc.p++;
            } else if (c == '/' && sc.p + 1 < sc.end && sc.p[1] == '/') {
                sc.p += 2;
                while (sc.p < sc.end && *sc.p != '\n') sc.p++;
            } else if (c == '/' && sc.p + 1 < sc.end && sc.p[1] == '*') {
                sc.p += 2;
                while (sc.p + 1 < sc.end && !(sc.p[0] == '*' && sc.p[1] == '/')) sc.p++;
                sc.p = sc.p + 1 < sc.end ? sc.p + 2 : sc.end;
            } else {
                break;
            }
        }
        if (sc.p >= sc.end) break;

        /* Preprocessor line: skip (respecting line continuations). */
        if (line_start && *sc.p == '#') {
            while (sc.p < sc.end) {
                if (*sc.p == '\\' && sc.p + 1 < sc.end) {
                    sc.p++;
                    if (*sc.p == '\r' && sc.p + 1 < sc.end && sc.p[1] == '\n') sc.p += 2;
                    else sc.p++;
                } else if (*sc.p == '\n') {
                    sc.p++;
                    break;
                } else {
                    sc.p++;
                }
            }
            line_start = true;
            continue;
        }
        line_start = false;

        char c = *sc.p;
        if (c == '"' || c == '\'') {
            skip_ws_comments(&sc);
            continue;
        }
        if (c == '{') {
            depth++;
            sc.p++;
            continue;
        }
        if (c == '}') {
            if (depth > 0) depth--;
            while (ns_depth.len && (int)ns_depth.data[ns_depth.len - 1] >= depth) {
                ns_depth.len--;
                free(ns.data[--ns.len]);
            }
            sc.p++;
            continue;
        }
        if (!is_id_start(c)) {
            sc.p++;
            continue;
        }

        read_ident(&sc, tok, sizeof tok);

        if (strcmp(tok, "namespace") == 0) {
            char name[128];
            if (read_ident(&sc, name, sizeof name)) {
                skip_ws_comments(&sc);
                if (sc.p < sc.end && *sc.p == '{') {
                    vec_push(&ns, xstrdup(name));
                    vec_push(&ns_depth, (u32)depth);
                    depth++;
                    sc.p++;
                }
            }
            continue;
        }
        /* VC9 STL macros _STD_BEGIN / _STDEXT_BEGIN / _STD_END */
        if (strcmp(tok, "_STD_BEGIN") == 0) {
            vec_push(&ns, xstrdup("std"));
            vec_push(&ns_depth, (u32)depth);
            depth++;
            continue;
        }
        if (strcmp(tok, "_STDEXT_BEGIN") == 0) {
            vec_push(&ns, xstrdup("stdext"));
            vec_push(&ns_depth, (u32)depth);
            depth++;
            continue;
        }
        if (strcmp(tok, "_STD_END") == 0 || strcmp(tok, "_STDEXT_END") == 0) {
            if (depth > 0) depth--;
            while (ns_depth.len && (int)ns_depth.data[ns_depth.len - 1] >= depth) {
                ns_depth.len--;
                free(ns.data[--ns.len]);
            }
            continue;
        }

        if (strcmp(tok, "DECLARE_HANDLE") == 0) {
            skip_ws_comments(&sc);
            if (sc.p < sc.end && *sc.p == '(') {
                sc.p++;
                char hname[128];
                if (read_ident(&sc, hname, sizeof hname)) {
                    record_qualified(sdk, &ns, hname, hdr, rank);
                    char *tag = xprintf("%s__", hname);
                    record_qualified(sdk, &ns, tag, hdr, rank);
                    free(tag);
                }
            }
            continue;
        }

        if (strcmp(tok, "DECLARE_INTERFACE_") == 0 || strcmp(tok, "DECLARE_INTERFACE") == 0) {
            skip_ws_comments(&sc);
            if (sc.p < sc.end && *sc.p == '(') {
                sc.p++;
                char iname[128];
                if (read_ident(&sc, iname, sizeof iname)) record_qualified(sdk, &ns, iname, hdr, rank);
            }
            continue;
        }

        if (strcmp(tok, "MIDL_INTERFACE") == 0) {
            skip_ws_comments(&sc);
            if (sc.p < sc.end && *sc.p == '(') skip_balanced(&sc, '(', ')');
            char iname[128];
            if (read_ident(&sc, iname, sizeof iname)) record_qualified(sdk, &ns, iname, hdr, rank);
            continue;
        }

        bool is_typedef = strcmp(tok, "typedef") == 0;
        bool is_udt = strcmp(tok, "struct") == 0 || strcmp(tok, "class") == 0 || strcmp(tok, "union") == 0 ||
                      strcmp(tok, "enum") == 0 || strcmp(tok, "interface") == 0;
        if (!is_typedef && !is_udt) continue;

        if (is_typedef) {
            const char *save = sc.p;
            char kw[128];
            if (read_ident(&sc, kw, sizeof kw) &&
                (strcmp(kw, "struct") == 0 || strcmp(kw, "class") == 0 || strcmp(kw, "union") == 0 ||
                 strcmp(kw, "enum") == 0 || strcmp(kw, "interface") == 0)) {
                is_udt = true;
                strcpy(tok, kw);
            } else {
                sc.p = save;
            }
        }

        if (is_udt) {
            /* Skip __declspec(...) / macros before the tag name. */
            char name[128] = "";
            for (int tries = 0; tries < 6; tries++) {
                const char *before = sc.p;
                if (!read_ident(&sc, name, sizeof name)) {
                    name[0] = 0;
                    sc.p = before;
                    break;
                }
                if (is_sdk_attr_macro(name)) {
                    skip_ws_comments(&sc);
                    if (sc.p < sc.end && *sc.p == '(') skip_balanced(&sc, '(', ')');
                    name[0] = 0;
                    continue;
                }
                break;
            }
            skip_ws_comments(&sc);
            if (name[0] && sc.p < sc.end && (*sc.p == '{' || *sc.p == ':')) {
                record_qualified(sdk, &ns, name, hdr, rank);
            }
            if (is_typedef) {
                /* Skip body if present (watching for preprocessor lines so #if/{/#else/{ doesn't desync),
                 * then grab trailing typedef alias names up to ';'. */
                const char *body_start = sc.p;
                if (sc.p < sc.end && *sc.p == ':') {
                    while (sc.p < sc.end && *sc.p != '{' && *sc.p != ';') sc.p++;
                }
                if (sc.p < sc.end && *sc.p == '{') {
                    int bdepth = 0;
                    const char *q = sc.p;
                    bool bfail = false;
                    while (q < sc.end) {
                        if (*q == '{') bdepth++, q++;
                        else if (*q == '}') {
                            q++;
                            if (--bdepth <= 0) break;
                        } else if (*q == '/' && q + 1 < sc.end && q[1] == '/') {
                            while (q < sc.end && *q != '\n') q++;
                        } else if (*q == '/' && q + 1 < sc.end && q[1] == '*') {
                            q += 2;
                            while (q + 1 < sc.end && !(q[0] == '*' && q[1] == '/')) q++;
                            q = q + 1 < sc.end ? q + 2 : sc.end;
                        } else if (*q == '"' || *q == '\'') {
                            char ch = *q++;
                            while (q < sc.end && *q != ch) {
                                if (*q == '\\' && q + 1 < sc.end) q++;
                                q++;
                            }
                            if (q < sc.end) q++;
                        } else {
                            q++;
                        }
                        if (q - body_start > 16384) {
                            bfail = true;
                            break;
                        }
                    }
                    if (!bfail) sc.p = q;
                    else {
                        /* Unbalanced braces (e.g. #if/#else inside struct): leave sc.p at '{' and continue. */
                        sc.p = body_start;
                        continue;
                    }
                }
                /* Parse comma-separated declarators before ';' */
                while (sc.p < sc.end && *sc.p != ';') {
                    skip_ws_comments(&sc);
                    if (sc.p >= sc.end || *sc.p == ';') break;
                    if (*sc.p == ',' || *sc.p == '*') {
                        sc.p++;
                        continue;
                    }
                    char alias[128];
                    if (read_ident(&sc, alias, sizeof alias)) {
                        if (!is_sdk_attr_macro(alias)) record_qualified(sdk, &ns, alias, hdr, rank);
                    } else {
                        sc.p++;
                    }
                }
                if (sc.p < sc.end && *sc.p == ';') sc.p++;
            }
        } else if (is_typedef && depth == (int)ns.len) {
            /* Simple top-level typedef: find the last identifier before ';' (outside parens/brackets). */
            char last[128] = "";
            int pdepth = 0;
            while (sc.p < sc.end && *sc.p != ';' && *sc.p != '{') {
                skip_ws_comments(&sc);
                if (sc.p >= sc.end || *sc.p == ';' || *sc.p == '{') break;
                if (*sc.p == '(') {
                    pdepth++;
                    sc.p++;
                } else if (*sc.p == ')') {
                    if (pdepth > 0) pdepth--;
                    sc.p++;
                } else if (*sc.p == '[') {
                    skip_balanced(&sc, '[', ']');
                } else if (is_id_start(*sc.p)) {
                    char id[128];
                    read_ident(&sc, id, sizeof id);
                    if (pdepth == 0 && !is_sdk_attr_macro(id)) strcpy(last, id);
                } else {
                    sc.p++;
                }
            }
            if (last[0]) record_qualified(sdk, &ns, last, hdr, rank + 20);
        }
    }
    strlist_free(&ns);
    vec_free(&ns_depth);
    free(data);
}

static bool is_unused_sdk_noise(const char *rel) {
    return str_prefix(rel, "steam") || str_prefix(rel, "isteam") || str_prefix(rel, "gdiplus") ||
           str_prefix(rel, "mmc") || str_prefix(rel, "ado") || str_prefix(rel, "mshtml") ||
           str_prefix(rel, "dhtmled") || str_prefix(rel, "exdisp") || str_prefix(rel, "shobjidl");
}

void sdk_index_build(SdkIndex *sdk, const StrMap *used_sdk_files) {
    memset(sdk, 0, sizeof *sdk);
    intern_header(sdk, ""); /* id 0 = provided by PCH */

    Config local = {0};
    if (!config_load(&local, "local.json")) return;
    const char *vc9 = config_str(&local, "vc9");
    const char *winsdk = config_str(&local, "winsdk");
    const char *dxsdk = config_str(&local, "dxsdk");

    StrList dirs = {0};
    U32Vec base_rank = {0};
    bool allow_extless[4] = {true, false, false, false};
    if (vc9) {
        char *d1 = path_join(vc9, "include");
        if (fs_is_dir(d1)) vec_push(&dirs, d1), vec_push(&base_rank, 10);
        else free(d1);
        char *d2 = path_join(vc9, "atlmfc\\include");
        if (fs_is_dir(d2)) vec_push(&dirs, d2), vec_push(&base_rank, 40);
        else free(d2);
    }
    if (winsdk) {
        char *d = path_join(winsdk, "Include");
        if (fs_is_dir(d)) vec_push(&dirs, d), vec_push(&base_rank, 20);
        else free(d);
    }
    if (dxsdk) {
        char *d = path_join(dxsdk, "Include");
        if (fs_is_dir(d)) vec_push(&dirs, d), vec_push(&base_rank, 30);
        else free(d);
    }

    StrMap pch_hdrs = {0};
    collect_pch_sdk_headers(&dirs, &pch_hdrs);

    bool filter_used = used_sdk_files && used_sdk_files->len > 0;
    for (size_t di = 0; di < dirs.len; di++) {
        StrList files = {0};
        if (!fs_list_files(dirs.data[di], &files)) continue;
        size_t dlen = strlen(dirs.data[di]);
        bool extless = di < COUNTOF(allow_extless) && allow_extless[di] && base_rank.data[di] == 10;
        for (size_t i = 0; i < files.len; i++) {
            const char *f = files.data[i];
            if (strlen(f) <= dlen + 1) continue;
            char *rel = xstrdup(f + dlen + 1);
            for (char *c = rel; *c; c++)
                if (*c == '\\') *c = '/';
            str_lower(rel);
            if (!is_sdk_header_file(rel, extless) || is_unused_sdk_noise(rel)) {
                free(rel);
                continue;
            }
            bool in_pch = smap_get(&pch_hdrs, rel) != NULL;
            if (!in_pch && filter_used) {
                const char *base = path_basename(rel);
                bool in_used = smap_get(used_sdk_files, rel) != NULL || smap_get(used_sdk_files, base) != NULL;
                /* Always allow standard DX9/XInput/SIMD headers as well */
                bool std_dx = str_prefix(rel, "d3d9") || str_prefix(rel, "d3dx9") || str_prefix(rel, "dsound") ||
                              str_prefix(rel, "dinput") || str_prefix(rel, "xinput") || str_prefix(rel, "xmmintrin") ||
                              str_prefix(rel, "emmintrin");
                if (!in_used && !std_dx) {
                    free(rel);
                    continue;
                }
            }
            const char *canon = in_pch ? "" : canonical_sdk_header(rel);
            u32 rank = in_pch ? 0 : base_rank.data[di];
            if (!in_pch) {
                if (strchr(canon, '/')) rank += 5;
                if (canon[0] == '_' || str_prefix(canon, "x")) rank += 4;
                if (strcmp(canon, rel) != 0) rank += 2;
            }
            scan_sdk_file(sdk, f, canon, rank);
            free(rel);
        }
        strlist_free(&files);
    }

    /* Built-in SIMD/CRT types that VC9 defines via intrinsics or compiler internals. */
    record_sdk_type(sdk, "__m128", "xmmintrin.h", 1);
    record_sdk_type(sdk, "__m128i", "emmintrin.h", 1);
    record_sdk_type(sdk, "__m128d", "emmintrin.h", 1);
    record_sdk_type(sdk, "__m64", "xmmintrin.h", 1);

    smap_free(&pch_hdrs);
    vec_free(&base_rank);
    strlist_free(&dirs);
    config_free(&local);
}

void sdk_index_free(SdkIndex *sdk) {
    smap_free(&sdk->type_header);
    smap_free(&sdk->type_rank);
    smap_free(&sdk->header_id);
    strlist_free(&sdk->headers);
    memset(sdk, 0, sizeof *sdk);
}

const char *sdk_index_lookup(const SdkIndex *sdk, const char *name) {
    if (!name || !*name) return NULL;
    u64 *v = smap_get(&sdk->type_header, name);
    if (v && *v > 0 && *v <= sdk->headers.len) return sdk->headers.data[*v - 1];
    /* Strip template arguments for STL / ATL template names (std::vector<int> -> std::vector). */
    const char *lt = strchr(name, '<');
    if (lt) {
        char *base = xstrndup(name, (size_t)(lt - name));
        v = smap_get(&sdk->type_header, base);
        free(base);
        if (v && *v > 0 && *v <= sdk->headers.len) return sdk->headers.data[*v - 1];
    }
    /* Compiler attribute and MIDL internal types are never project types. */
    if (str_prefix(name, "__vc_attributes::") || str_prefix(name, "vc_attributes::") ||
        str_prefix(name, "__MIDL_") || str_prefix(name, "_MIDL_") || str_prefix(name, "std::") ||
        str_prefix(name, "stdext::") || str_prefix(name, "ATL::"))
        return "";
    return NULL;
}
